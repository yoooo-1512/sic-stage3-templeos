"""
templeOS - jalur REAL-TIME (push) dashboard.

Tampilan TETAP dirender Python (Streamlit + Plotly) seperti semula. Yang diganti hanya PEMICU pembaruannya.

Masalah: Streamlit hanya bisa polling (browser bertanya ke server tiap N detik, tiap tanya = 1 rerun skrip),
sehingga angka selalu tertinggal dan berat. Solusi di sini:

  * Server kecil (thread di proses dashboard, port 8502+) mendorong data ke browser lewat SSE
    (Server-Sent Events): begitu paket ESP32 diterima, server langsung mengirimnya (tanpa rerun Streamlit).
  * Skrip kecil di browser mendengarkan aliran itu dan langsung memicu refresh fragmen Streamlit saat data baru ada.

Endpoint (hanya baca, tanpa data rahasia):  /stream (SSE)  dan  /riwayat?menit=60 (JSON).
"""
import json
import socket
import threading
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import parse_qs, urlparse

PORT_AWAL = 8502
MAKS_TITIK_RIWAYAT = 3700


def _payload(state, ambil_snapshot, data_segar, laporan_segar):
    snap = ambil_snapshot(state, False)
    d = data_segar(snap)
    lap = laporan_segar(snap)
    cfg = snap["config"]
    return {
        "d": None if d is None else {"gas": d["gas"], "suhu": d["suhu"], "rh": d["kelembapan"],
                                     "st": d["status"], "ts": d["ts"]},
        "lap": lap["kode"] if lap else None,
        "m": snap["metode"],
        "bw": cfg["batas_adc_waspada"],
        "bb": cfg["batas_adc_bahaya"],
        "now": time.time(),
    }


def _riwayat(state, menit):
    batas = time.time() - menit * 60
    with state["kunci"]:
        data = [(d["ts"], d["gas"], d["suhu"], d["kelembapan"]) for d in state["riwayat"] if d["ts"] >= batas]
    langkah = max(1, -(-len(data) // MAKS_TITIK_RIWAYAT))
    return [[round(t, 2), g, s, h] for t, g, s, h in data[::langkah]]


def mulai_server_live(state, ambil_snapshot, data_segar, laporan_segar):
    """Mulai server SSE; kembalikan nomor port yang terpakai (atau None bila semua port sibuk)."""
    kond = state["live"]

    class Handler(BaseHTTPRequestHandler):
        protocol_version = "HTTP/1.1"

        def log_message(self, *args):   # senyap
            pass

        def _kepala(self, tipe):
            self.send_response(200)
            self.send_header("Content-Type", tipe)
            self.send_header("Cache-Control", "no-store")
            self.send_header("Access-Control-Allow-Origin", "*")

        def do_GET(self):
            url = urlparse(self.path)
            if url.path == "/stream":
                self._kepala("text/event-stream")
                self.send_header("X-Accel-Buffering", "no")
                self.send_header("Connection", "keep-alive")
                self.end_headers()
                try:
                    while True:
                        isi = json.dumps(_payload(state, ambil_snapshot, data_segar, laporan_segar), separators=(",", ":"))
                        self.wfile.write(f"data: {isi}\n\n".encode())
                        self.wfile.flush()
                        with kond:
                            kond.wait(0.5)   # dibangunkan terima_data() begitu ada paket baru; maks 0,5 dtk
                except (BrokenPipeError, ConnectionResetError, ConnectionAbortedError, OSError):
                    return
            elif url.path == "/riwayat":
                try:
                    menit = max(1, min(120, int(parse_qs(url.query).get("menit", ["60"])[0])))
                except ValueError:
                    menit = 60
                badan = json.dumps(_riwayat(state, menit), separators=(",", ":")).encode()
                self._kepala("application/json")
                self.send_header("Content-Length", str(len(badan)))
                self.end_headers()
                self.wfile.write(badan)
            else:
                self.send_error(404)

    class Server(ThreadingHTTPServer):
        daemon_threads = True
        allow_reuse_address = False   # Windows: SO_REUSEADDR membolehkan DUA proses memakai port yang sama (data tertukar)

        def server_bind(self):
            if hasattr(socket, "SO_EXCLUSIVEADDRUSE"):   # Windows: port benar-benar eksklusif
                self.socket.setsockopt(socket.SOL_SOCKET, socket.SO_EXCLUSIVEADDRUSE, 1)
            super().server_bind()

    for port in range(PORT_AWAL, PORT_AWAL + 10):
        try:
            server = Server(("0.0.0.0", port), Handler)
        except OSError:
            continue
        threading.Thread(target=server.serve_forever, name="live-sse", daemon=True).start()
        return port
    return None


# =====================================================================
# Skrip browser (iframe tak terlihat, same-origin dengan halaman Streamlit):
#  1. mendengarkan SSE;
#  2. memperbarui LANGSUNG kotak data sensor (status, gauge, suhu/RH) dengan mengubah DOM halaman:
#     markup & kelas CSS identik dengan versi Python (html_kartu_status2, html_gauge, html_kondisi_lingkungan);
#  3. menekan tombol tersembunyi (st.button key "live_btn_*") agar fragmen Python (banner, GRAFIK Plotly, aktuator)
#     dirender ulang tepat saat data baru tiba.
# =====================================================================
TEMPLAT_PEMICU = r"""
<!DOCTYPE html><html><body style="margin:0"><script>
const PORT=__PORT__, W=__W__, PESAN=__PESAN__, IK=__ICONS__;
let host='localhost',P=null;
try{host=window.parent.location.hostname||host;P=window.parent.document}catch(e){}
const MIN_JEDA=300;
let terakhir=0,sig='',tunda=null,msg=null,tampil=null,tujuan=null;
const WARNA=[W.aman,W.waspada,W.bahaya];
const mix=(c,p)=>'color-mix(in srgb, '+c+' '+p+'%, transparent)';
const esc=t=>String(t).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
const el=id=>P?P.getElementById(id):null;

function klik(){
  terakhir=performance.now();tunda=null;
  if(!P)return;
  P.querySelectorAll('[class*="st-key-live_btn_"] button').forEach(b=>b.click());
}
function jadwalkan(){
  const sisa=MIN_JEDA-(performance.now()-terakhir);
  if(sisa<=0)klik();else if(!tunda)tunda=setTimeout(klik,sisa);
}

// ---- kartu status (padanan html_kartu_status2) ----
function kartuStatus(d,lap){
  let c,label,ik,ket,kecil;
  if(d){c=WARNA[d.st];const p=PESAN[d.st];label=p[0].toUpperCase();ik=p[1];ket=p[2];kecil=false}
  else if(lap){c=W.bahaya;label='Sensor Error';ik='segitiga';ket='ESP32 melaporkan kerusakan sensor. Kondisi gas tidak dapat dipastikan.';kecil=true}
  else{c=W.netral;label='Tidak Terdeteksi';ik='tanya';ket='Belum ada data segar dari ESP32. Ini bukan berarti aman: andalkan alarm fisik.';kecil=true}
  const latar='linear-gradient(135deg, '+mix(c,22)+' 0%, '+mix(c,6)+' 70%), var(--kartu)';
  return '<div class="t-st2'+(d&&d.st===2?' bahaya':'')+'" style="background:'+latar+';border-color:'+mix(c,45)+'">'
    +'<div class="kepala"><span style="color:'+c+';display:inline-flex">'+IK.perisai_cek+'</span>Status Gas LPG</div>'
    +'<div class="isi"><div class="bulat" style="background:radial-gradient(circle at 32% 26%, '+mix(c,60)+', '+c+' 66%)">'+(IK[ik]||'')+'</div>'
    +'<div><div class="label'+(kecil?' kecil':'')+'" style="color:'+c+'">'+esc(label)+'</div>'
    +'<div class="ket">'+esc(ket)+'</div></div></div></div>';
}

// ---- gauge (padanan html_gauge) ----
function gauge(v,d){
  const ada=!!d,f=Math.max(0,Math.min(4095,v))/4095,cx=120,cy=118,r=92;
  const mx=cx-r*Math.cos(Math.PI*f),my=cy-r*Math.sin(Math.PI*f);
  const marker=ada?'<circle cx="'+mx.toFixed(1)+'" cy="'+my.toFixed(1)+'" r="9" fill="#fff" stroke="'+WARNA[d.st]+'" stroke-width="5"/>':'';
  const teks=ada?'<text x="120" y="112" text-anchor="middle" font-size="46" font-weight="800" fill="'+W.teks+'">'+Math.round(v)+'</text>'
    :'<text x="120" y="112" text-anchor="middle" font-size="44" font-weight="800" fill="'+W.redup+'">–</text>';
  return '<div style="text-align:center"><svg viewBox="0 0 240 150" width="100%" style="max-width:300px" xmlns="http://www.w3.org/2000/svg" aria-label="Gauge nilai ADC gas">'
    +'<defs><linearGradient id="gg1" gradientUnits="userSpaceOnUse" x1="28" y1="0" x2="212" y2="0"><stop offset="0" stop-color="#16a34a"/><stop offset=".38" stop-color="#facc15"/><stop offset=".72" stop-color="#f97316"/><stop offset="1" stop-color="#ef4444"/></linearGradient></defs>'
    +'<path d="M'+(cx-r)+' '+cy+' A'+r+' '+r+' 0 0 1 '+(cx+r)+' '+cy+'" fill="none" stroke="url(#gg1)" stroke-width="20" stroke-linecap="round" opacity="'+(ada?1:.28)+'"/>'
    +marker+teks
    +'<text x="120" y="136" text-anchor="middle" font-size="14" fill="'+W.redup+'" font-weight="600">'+(ada?'ADC':'Tidak terdeteksi')+'</text>'
    +'<text x="28" y="146" text-anchor="middle" font-size="10" fill="'+W.redup+'">0</text>'
    +'<text x="212" y="146" text-anchor="middle" font-size="10" fill="'+W.redup+'">4095</text></svg></div>';
}

function setHTML(id,h){const e=el(id);if(e&&e.dataset.lv!==h){e.innerHTML=h;e.dataset.lv=h}}
function lukis(){
  if(!msg)return;
  const d=msg.d;
  setHTML('lv-status',kartuStatus(d,msg.lap));
  setHTML('lv-gauge',gauge(d?(tampil===null?d.gas:tampil):0,d));
  const env=el('lv-env');
  if(env){
    const n=env.querySelectorAll('.t-env .n');
    if(n.length>=2){
      const a=d?d.suhu.toFixed(1)+'°C':'–',b=d?Math.round(d.rh)+'%':'–';
      if(n[0].textContent!==a)n[0].textContent=a;
      if(n[1].textContent!==b)n[1].textContent=b;
    }
  }
}
// angka gauge bergerak halus menuju nilai baru
function tween(){
  if(msg&&msg.d&&tujuan!==null&&tampil!==tujuan){
    const s=tampil+(tujuan-tampil)*0.3;
    tampil=Math.abs(tujuan-s)<0.5?tujuan:s;
    lukis();
    if(tampil!==tujuan)requestAnimationFrame(tween);
  }
}

const es=new EventSource('http://'+host+':'+PORT+'/stream');
es.onmessage=e=>{
  const m=JSON.parse(e.data);msg=m;
  if(m.d){tujuan=m.d.gas;if(tampil===null)tampil=tujuan;}else{tampil=tujuan=null}
  lukis();requestAnimationFrame(tween);
  const s=(m.d?m.d.ts:'x')+'|'+(m.lap||'')+'|'+m.m;
  if(s!==sig){sig=s;jadwalkan()}
};
setInterval(lukis,250);   // pulihkan bila Streamlit menulis ulang kotak (mis. pindah halaman / ganti tema)
</script></body></html>
"""


def html_pemicu(port, w, pesan_status, ikon_html):
    """Skrip live: w = palet tema, pesan_status = {0:(label,ikon,ket),...}, ikon_html = {nama: svg}."""
    petak = {
        "__PORT__": str(int(port)),
        "__W__": json.dumps({k: w[k] for k in ("teks", "redup", "aman", "waspada", "bahaya", "netral")}),
        "__PESAN__": json.dumps({str(k): list(v) for k, v in pesan_status.items()}),
        "__ICONS__": json.dumps(ikon_html),
    }
    h = TEMPLAT_PEMICU
    for k, v in petak.items():
        h = h.replace(k, v)
    return h
