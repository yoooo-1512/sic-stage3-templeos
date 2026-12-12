// =====================================================================
//  templeOS - Smart Device Setup & Connection Manager
// =====================================================================

#ifndef PORTAL_HTML_H
#define PORTAL_HTML_H

const char PORTAL_HTML[] PROGMEM = R"rawliteral(<!doctype html>
<html lang="id" data-tema="gelap">
  <head>
    <meta charset="utf-8">
    <meta name="viewport" content="width=device-width,initial-scale=1">
    <meta name="color-scheme" content="dark light">
    <title>templeOS · Setup &amp; Koneksi</title>
    <style>
      :root {
        --bg: #09111F;
        --panel: #0F1B31;
        --panel2: #15264A;
        --line: rgba(148, 163, 184, .2);
        --tx: #EAF1FB;
        --mute: #93A4BD;
        --pri: #3DB2F5;
        --pri-ink: #04182B;
        --btn: #2F6FD6;
        --btn-tx: #fff;
        --ok: #34D399;
        --okbg: rgba(16, 185, 129, .2);
        --warn: #FBBF24;
        --bad: #F87171;
        --hero: linear-gradient(135deg, #1F4283 0%, #142B58 55%, #10224A 100%);
        --hill: #2C5AA8;
        --m-head: #EEF3FA;
        --m-edge: #B3C3DA;
        --m-ear: #5BB8EE;
        --r: 16px;
        --win: #0B1426
      }

      html[data-tema=terang] {
        --bg: #E9F0F9;
        --panel: #FFFFFF;
        --panel2: #EEF4FC;
        --line: #D3DEEC;
        --tx: #0B1D33;
        --mute: #52647D;
        --pri: #0B7FC0;
        --pri-ink: #FFFFFF;
        --btn: #1F63C9;
        --ok: #047857;
        --okbg: rgba(5, 150, 105, .14);
        --warn: #B45309;
        --bad: #B91C1C;
        --hero: linear-gradient(135deg, #D9E9FF 0%, #C4DBFA 60%, #B5D0F6 100%);
        --hill: #9DBFEF;
        --m-head: #FFFFFF;
        --m-edge: #AFC0D8;
        --m-ear: #38BDF8;
        --win: #FFFFFF
      }

      * {
        box-sizing: border-box
      }

      html,
      body {
        margin: 0
      }

      body {
        background: var(--bg);
        color: var(--tx);
        font: 15px/1.5 system-ui, -apple-system, "Segoe UI", Roboto, sans-serif;
        min-height: 100vh
      }

      .i {
        width: 20px;
        height: 20px;
        fill: none;
        stroke: currentColor;
        stroke-width: 2;
        stroke-linecap: round;
        stroke-linejoin: round;
        flex: none
      }

      button,
      input {
        font: inherit;
        color: inherit
      }

      button {
        cursor: pointer
      }

      :focus-visible {
        outline: 2px solid var(--pri);
        outline-offset: 2px
      }

      .app {
        display: grid;
        grid-template-columns: 240px 1fr;
        min-height: 100vh;
        max-width: 1240px;
        margin: 0 auto;
        background: var(--win)
      }

      .side {
        background: var(--win);
        border-right: 1px solid var(--line);
        padding: 26px 14px 22px;
        display: flex;
        flex-direction: column;
        gap: 6px;
        position: sticky;
        top: 0;
        height: 100vh
      }

      .brand {
        display: flex;
        align-items: center;
        gap: 10px;
        padding: 0 10px 34px;
        font-size: 24px;
        font-weight: 800;
        letter-spacing: -.02em
      }

      .brand .i {
        width: 34px;
        height: 34px;
        color: var(--pri)
      }

      .brand b {
        color: var(--pri)
      }

      .nav {
        display: flex;
        flex-direction: column;
        gap: 8px
      }

      .nav button {
        display: flex;
        align-items: center;
        gap: 14px;
        background: none;
        border: 0;
        border-radius: 14px;
        padding: 14px 16px;
        color: var(--mute);
        text-align: left;
        font-weight: 600;
        font-size: 15px
      }

      .nav button:hover {
        background: var(--panel2);
        color: var(--tx)
      }

      .nav button[aria-current=page] {
        background: var(--panel2);
        color: var(--tx);
        box-shadow: 0 0 0 1px var(--line)
      }

      .nav button[aria-current=page] .i {
        color: var(--tx);
        fill: currentColor;
        fill-opacity: .15
      }

      .foot {
        margin-top: auto;
        padding: 8px 10px;
        color: var(--mute);
        font-size: 13.5px;
        line-height: 1.5
      }

      .foot small {
        display: inline-block;
        margin-top: 18px;
        border: 1px solid var(--line);
        background: var(--panel);
        border-radius: 99px;
        padding: 5px 16px;
        font-size: 13px
      }

      main {
        padding: 14px 18px 34px;
        width: 100%;
        min-width: 0
      }

      .top {
        display: flex;
        align-items: center;
        justify-content: flex-end;
        gap: 12px;
        margin-bottom: 14px
      }

      .top h1 {
        font-size: 18px;
        margin: 0;
        margin-right: auto
      }

      .top h1 #jt {
        display: none
      }

      .seg {
        display: inline-flex;
        background: var(--panel);
        border: 1px solid var(--line);
        border-radius: 99px;
        padding: 3px;
        align-items: center
      }

      .seg button {
        background: none;
        border: 0;
        border-radius: 99px;
        padding: 6px 12px;
        color: var(--mute);
        font-weight: 600;
        font-size: 13px;
        display: flex;
        gap: 5px;
        align-items: center
      }

      .seg button[aria-pressed=true] {
        background: var(--btn);
        color: #fff
      }

      .seg button[data-t=terang][aria-pressed=false] .i {
        color: #FBBF24
      }

      .seg .i {
        width: 17px;
        height: 17px
      }

      .card {
        background: var(--panel);
        border: 1px solid var(--line);
        border-radius: var(--r);
        padding: 20px
      }

      .card h2 {
        font-size: 17px;
        margin: 0 0 2px
      }

      .sub {
        color: var(--mute);
        font-size: 13.5px;
        margin: 0
      }

      .view {
        display: none
      }

      .view.on {
        display: block
      }

      .hero {
        position: relative;
        overflow: hidden;
        background: var(--hero);
        border-radius: 20px;
        border: 1px solid var(--line);
        display: grid;
        grid-template-columns: 300px 1fr;
        gap: 10px;
        align-items: center;
        padding: 22px 24px 22px 8px;
        min-height: 330px
      }

      .hero::before {
        content: "";
        position: absolute;
        left: -90px;
        bottom: -150px;
        width: 520px;
        height: 300px;
        border-radius: 50%;
        background: var(--hill);
        opacity: .55
      }

      .hero::after {
        content: "";
        position: absolute;
        left: -40px;
        top: 70px;
        width: 90px;
        height: 90px;
        border-radius: 50%;
        background: var(--hill);
        opacity: .35
      }

      .hero>* {
        position: relative;
        z-index: 1
      }

      .ttl {
        display: flex;
        align-items: center;
        gap: 16px;
        margin-bottom: 8px
      }

      .ttl .ck {
        width: 64px;
        height: 64px;
        border-radius: 50%;
        background: #6EE7B7;
        color: #0B2A1F;
        display: grid;
        place-items: center;
        flex: none
      }

      .ttl .ck.bad {
        background: #FCA5A5;
        color: #3B0A0A
      }

      .ttl .ck.busy {
        background: var(--pri);
        color: var(--pri-ink)
      }

      .ttl .ck .i {
        width: 34px;
        height: 34px;
        stroke-width: 3.4
      }

      .hero h2 {
        font-size: clamp(28px, 4.6vw, 46px);
        line-height: 1.08;
        margin: 0;
        letter-spacing: -.025em;
        font-weight: 800
      }

      .hero h2 .a {
        color: #4ADE9A
      }

      .hero h2.bad .a {
        color: var(--bad)
      }

      .hero h2.pri .a {
        color: var(--pri)
      }

      .hero h2.warn .a {
        color: var(--warn)
      }

      html[data-tema=terang] .hero h2 .a {
        color: #059669
      }

      .hero p {
        margin: 0 0 14px;
        opacity: .92;
        font-size: 16px
      }

      .info {
        background: color-mix(in srgb, var(--panel) 72%, transparent);
        border: 1px solid var(--line);
        border-radius: 16px;
        padding: 16px 20px;
        margin: 14px 0;
        text-align: left;
        backdrop-filter: blur(2px)
      }

      .info .row {
        display: flex;
        align-items: center;
        gap: 16px
      }

      .info .row .i {
        width: 42px;
        height: 42px;
        color: var(--pri)
      }

      .info .row>div {
        flex: 1;
        min-width: 0
      }

      .info .lbl {
        font-size: 13px;
        color: var(--mute)
      }

      .info .val {
        font-size: 22px;
        font-weight: 700;
        word-break: break-all;
        line-height: 1.2
      }

      .info .ip {
        font-size: 12.5px;
        color: var(--mute);
        margin-top: 2px
      }

      .cols {
        display: grid;
        grid-template-columns: 1fr 1fr;
        margin-top: 14px;
        padding-top: 14px;
        border-top: 1px solid var(--line)
      }

      .cols>div {
        display: flex;
        align-items: center;
        gap: 12px
      }

      .cols>div+div {
        border-left: 1px solid var(--line);
        padding-left: 18px
      }

      .cols .i {
        width: 30px;
        height: 30px;
        color: var(--mute)
      }

      .cols .val {
        font-size: 15.5px;
        font-weight: 700
      }

      .cols .lbl {
        font-size: 13px
      }

      .badge {
        display: inline-flex;
        align-items: center;
        gap: 7px;
        border-radius: 99px;
        padding: 4px 12px;
        font-size: 12.5px;
        font-weight: 600;
        border: 1px solid var(--line);
        color: var(--mute);
        background: var(--panel2);
        white-space: nowrap
      }

      .badge.ok {
        color: var(--ok);
        background: var(--okbg);
        border-color: transparent
      }

      .badge.big {
        padding: 8px 18px;
        font-size: 15px;
        font-weight: 700
      }

      .badge.ok::before {
        content: "";
        width: 12px;
        height: 12px;
        border-radius: 50%;
        background: #22C55E
      }

      .btn {
        display: inline-flex;
        align-items: center;
        justify-content: center;
        gap: 9px;
        border-radius: 12px;
        border: 1px solid var(--line);
        background: var(--panel2);
        padding: 10px 18px;
        font-weight: 700
      }

      .btn:hover {
        border-color: var(--pri)
      }

      .btn.p {
        background: var(--btn);
        color: var(--btn-tx);
        border-color: color-mix(in srgb, var(--pri) 55%, transparent)
      }

      .btn.p:hover {
        filter: brightness(1.1)
      }

      .btn.wide {
        width: 100%;
        border-radius: 99px;
        padding: 14px 20px;
        font-size: 16px
      }

      .btn.d {
        color: var(--bad)
      }

      .btn.o {
        background: transparent;
        border-radius: 99px;
        padding: 8px 26px;
        font-weight: 600
      }

      .btn[disabled] {
        opacity: .45;
        cursor: not-allowed
      }

      .btn.sm {
        padding: 6px 12px;
        font-size: 13px;
        border-radius: 9px
      }

      .grid2 {
        display: grid;
        grid-template-columns: 1.7fr 1fr;
        gap: 14px;
        margin-top: 14px
      }

      .hd {
        display: flex;
        gap: 14px;
        align-items: center;
        margin-bottom: 6px
      }

      .hd .i {
        width: 38px;
        height: 38px;
        color: var(--pri)
      }

      .list {
        display: flex;
        flex-direction: column;
        margin-top: 8px
      }

      .item {
        display: flex;
        align-items: center;
        gap: 14px;
        padding: 12px 4px;
        border-top: 1px solid var(--line)
      }

      .item:first-child {
        border-top: 0
      }

      .item>.i {
        width: 30px;
        height: 30px;
        color: var(--pri)
      }

      .item .nm {
        font-weight: 700;
        overflow: hidden;
        text-overflow: ellipsis;
        white-space: nowrap;
        min-width: 0
      }

      .item .sp {
        flex: 1
      }

      .acts {
        display: flex;
        justify-content: space-between;
        align-items: center;
        gap: 10px;
        border-top: 1px solid var(--line);
        margin-top: 6px;
        padding-top: 12px;
        flex-wrap: wrap
      }

      .acts button {
        background: none;
        border: 0;
        display: flex;
        gap: 9px;
        align-items: center;
        font-size: 13.5px;
        font-weight: 600;
        padding: 4px 2px
      }

      .acts .i {
        width: 18px;
        height: 18px
      }

      .tips {
        display: flex;
        flex-direction: column;
        padding: 0;
        overflow: hidden
      }

      .tips .tb {
        padding: 20px 20px 8px
      }

      .tips .hd .i {
        color: #FBBF24;
        width: 32px;
        height: 32px
      }

      .tips svg.art {
        width: 100%;
        height: auto;
        display: block;
        margin-top: auto
      }

      .net {
        width: 100%;
        background: none;
        border: 1px solid transparent;
        border-radius: 12px;
        text-align: left;
        display: flex;
        align-items: center;
        gap: 12px;
        padding: 11px 10px
      }

      .net:hover {
        background: var(--panel2)
      }

      .net[aria-checked=true] {
        border-color: var(--pri);
        background: var(--panel2)
      }

      .net .nm {
        flex: 1;
        font-weight: 600;
        min-width: 0;
        overflow: hidden;
        text-overflow: ellipsis
      }

      .sig {
        display: inline-flex;
        gap: 2px;
        align-items: flex-end;
        height: 18px
      }

      .sig i {
        width: 4px;
        background: var(--line);
        border-radius: 1px
      }

      .sig i.on {
        background: var(--pri)
      }

      label {
        display: block;
        font-size: 13px;
        font-weight: 600;
        color: var(--mute);
        margin: 12px 0 5px
      }

      input[type=text],
      input[type=password],
      input[type=tel] {
        width: 100%;
        background: var(--panel2);
        border: 1px solid var(--line);
        border-radius: 11px;
        padding: 12px 13px
      }

      input:focus {
        border-color: var(--pri);
        outline: 0;
        box-shadow: 0 0 0 3px color-mix(in srgb, var(--pri) 25%, transparent)
      }

      .chk {
        display: flex;
        gap: 8px;
        align-items: center;
        margin: 8px 0;
        font-weight: 500
      }

      .msg {
        border-radius: 12px;
        padding: 11px 14px;
        font-size: 14px;
        margin: 12px 0;
        border: 1px solid var(--line);
        background: color-mix(in srgb, var(--panel) 70%, transparent);
        text-align: left
      }

      .msg.bad {
        border-color: var(--bad);
        color: var(--bad)
      }

      .msg.ok {
        border-color: var(--ok);
        color: var(--ok)
      }

      .msg.warn {
        border-color: var(--warn)
      }

      .lock {
        display: flex;
        gap: 10px;
        align-items: flex-end;
        flex-wrap: wrap
      }

      .lock>div {
        flex: 1;
        min-width: 160px
      }

      .lock label {
        margin-top: 0
      }

      .bar {
        height: 9px;
        background: rgba(0, 0, 0, .25);
        border-radius: 9px;
        overflow: hidden;
        margin: 6px 0 10px
      }

      .bar i {
        display: block;
        height: 100%;
        background: var(--pri);
        transition: width .9s linear
      }

      .kv {
        display: grid;
        grid-template-columns: repeat(2, 1fr);
        gap: 10px
      }

      .kv div {
        background: var(--panel2);
        border: 1px solid var(--line);
        border-radius: 12px;
        padding: 10px 14px
      }

      .kv span {
        display: block;
        font-size: 12px;
        color: var(--mute)
      }

      .kv b {
        font-size: 14px;
        word-break: break-all
      }

      .spin {
        width: 22px;
        height: 22px;
        border: 3px solid var(--line);
        border-top-color: var(--pri);
        border-radius: 50%;
        animation: putar 1s linear infinite;
        display: inline-block;
        vertical-align: middle
      }

      @keyframes putar {
        to {
          transform: rotate(360deg)
        }
      }

      .mascot {
        width: 100%;
        max-width: 300px;
        margin: 0 auto;
        display: block;
        overflow: visible
      }

      .mascot .float {
        animation: ambang 5s ease-in-out infinite
      }

      .mascot .eye {
        transform-box: fill-box;
        transform-origin: center;
        animation: kedip 5.5s infinite
      }

      .mascot .hr {
        transform-box: view-box;
        transform-origin: 200px 196px
      }

      .m-hi .hr,
      .m-ok .hr {
        animation: lambai 2.2s ease-in-out infinite
      }

      .mascot .happy,
      .mascot .flat,
      .mascot .dash,
      .mascot .wv,
      .mascot .arm-dn {
        display: none
      }

      .m-ok .happy,
      .m-ok .wv {
        display: block
      }

      .m-ok .eye,
      .m-ok .arm-dn {
        display: none
      }

      .m-hi .arm-dn,
      .m-busy .arm-up,
      .m-fail .arm-up {
        display: none
      }

      .m-busy .arm-dn,
      .m-fail .arm-dn {
        display: block
      }

      .m-busy .eyes {
        animation: lihat 2.4s ease-in-out infinite
      }

      .m-fail .eye {
        display: none
      }

      .m-fail .dash {
        display: block
      }

      .m-fail .smile {
        display: none
      }

      .m-fail .flat {
        display: block
      }

      .m-hi .arm-dn {
        display: none
      }

      .m-hi .wv {
        display: block
      }

      @keyframes ambang {
        50% {
          transform: translateY(-6px)
        }
      }

      @keyframes kedip {

        0%,
        94%,
        100% {
          transform: scaleY(1)
        }

        97% {
          transform: scaleY(.08)
        }
      }

      @keyframes lambai {

        0%,
        100% {
          transform: rotate(0)
        }

        30% {
          transform: rotate(-16deg)
        }

        60% {
          transform: rotate(6deg)
        }
      }

      @keyframes lihat {

        0%,
        100% {
          transform: translateX(-4px)
        }

        50% {
          transform: translateX(4px)
        }
      }

      @media (prefers-reduced-motion:reduce) {

        *,
        *::before,
        *::after {
          animation: none !important;
          transition: none !important
        }
      }

      @media (max-width:860px) {
        .app {
          display: block
        }

        .side {
          position: fixed;
          inset: auto 0 0 0;
          height: auto;
          flex-direction: row;
          padding: 6px;
          border: 0;
          border-top: 1px solid var(--line);
          z-index: 5;
          justify-content: center
        }

        .side .brand,
        .side .foot {
          display: none
        }

        .nav {
          flex-direction: row;
          width: 100%;
          justify-content: space-around;
          gap: 2px
        }

        .nav button {
          flex-direction: column;
          gap: 2px;
          font-size: 11px;
          padding: 7px 8px;
          text-align: center
        }

        main {
          padding: 12px 12px 92px
        }

        .hero {
          grid-template-columns: 1fr;
          text-align: center;
          padding: 20px 16px;
          min-height: 0
        }

        .mascot {
          max-width: 210px
        }

        .ttl {
          justify-content: center;
          flex-direction: column;
          gap: 8px
        }

        .ttl .ck {
          width: 52px;
          height: 52px
        }

        .grid2 {
          grid-template-columns: 1fr
        }

        .kv {
          grid-template-columns: 1fr
        }

        .top h1 #jt {
          display: inline
        }

        .mbrand {
          display: flex !important
        }

        .top h1 {
          display: flex;
          flex-direction: column;
          gap: 2px
        }
      }

      .mbrand {
        display: none;
        align-items: center;
        gap: 8px;
        font-weight: 800;
        font-size: 18px
      }

      .mbrand .i {
        color: var(--pri)
      }

      .mbrand b {
        color: var(--pri)
      }
    </style>
  </head>
  <body><svg width="0" height="0" style="position:absolute" aria-hidden="true">
      <defs>
        <symbol id="i-temple" viewBox="0 0 24 24">
          <path d="M3 9.5 12 4l9 5.5M5 9.5V19M9.5 9.5V19M14.5 9.5V19M19 9.5V19M3 19h18M2.5 21.5h19" />
        </symbol>
        <symbol id="i-home" viewBox="0 0 24 24">
          <path d="M3 11 12 3l9 8M5 9.5V21h14V9.5" />
        </symbol>
        <symbol id="i-wifi" viewBox="0 0 24 24">
          <path d="M2 8.8a15 15 0 0 1 20 0M5.5 12.5a10 10 0 0 1 13 0M9 16.2a5 5 0 0 1 6 0M12 20h.01" />
        </symbol>
        <symbol id="i-gear" viewBox="0 0 24 24">
          <circle cx="12" cy="12" r="3" />
          <path d="M19.4 15a1.7 1.7 0 0 0 .3 1.8l.1.1a2 2 0 1 1-2.8 2.8l-.1-.1a1.7 1.7 0 0 0-1.8-.3 1.7 1.7 0 0 0-1 1.5V21a2 2 0 0 1-4 0v-.1a1.7 1.7 0 0 0-1.1-1.5 1.7 1.7 0 0 0-1.8.3l-.1.1a2 2 0 1 1-2.8-2.8l.1-.1a1.7 1.7 0 0 0 .3-1.8 1.7 1.7 0 0 0-1.5-1H3a2 2 0 0 1 0-4h.1a1.7 1.7 0 0 0 1.5-1.1 1.7 1.7 0 0 0-.3-1.8l-.1-.1a2 2 0 1 1 2.8-2.8l.1.1a1.7 1.7 0 0 0 1.8.3H9a1.7 1.7 0 0 0 1-1.5V3a2 2 0 0 1 4 0v.1a1.7 1.7 0 0 0 1 1.5 1.7 1.7 0 0 0 1.8-.3l.1-.1a2 2 0 1 1 2.8 2.8l-.1.1a1.7 1.7 0 0 0-.3 1.8V9a1.7 1.7 0 0 0 1.5 1H21a2 2 0 0 1 0 4h-.1a1.7 1.7 0 0 0-1.5 1z" />
        </symbol>
        <symbol id="i-info" viewBox="0 0 24 24">
          <circle cx="12" cy="12" r="9" />
          <path d="M12 11v5M12 7.8v.1" />
        </symbol>
        <symbol id="i-lock" viewBox="0 0 24 24">
          <rect x="5" y="11" width="14" height="10" rx="2" />
          <path d="M8 11V7a4 4 0 0 1 8 0v4" />
        </symbol>
        <symbol id="i-trash" viewBox="0 0 24 24">
          <path d="M4 7h16M10 11v6M14 11v6M6 7l1 13h10l1-13M9 7V4h6v3" />
        </symbol>
        <symbol id="i-refresh" viewBox="0 0 24 24">
          <path d="M20 11a8 8 0 0 0-14.5-4M4 4v4h4M4 13a8 8 0 0 0 14.5 4M20 20v-4h-4" />
        </symbol>
        <symbol id="i-sun" viewBox="0 0 24 24">
          <circle cx="12" cy="12" r="4" />
          <path d="M12 2v2M12 20v2M4.9 4.9l1.4 1.4M17.7 17.7l1.4 1.4M2 12h2M20 12h2M4.9 19.1l1.4-1.4M17.7 6.3l1.4-1.4" />
        </symbol>
        <symbol id="i-moon" viewBox="0 0 24 24">
          <path d="M21 12.8A9 9 0 1 1 11.2 3a7 7 0 0 0 9.8 9.8z" />
        </symbol>
        <symbol id="i-check" viewBox="0 0 24 24">
          <path d="M5 12.5l4.5 4.5L19 7.5" />
        </symbol>
        <symbol id="i-bulb" viewBox="0 0 24 24">
          <path d="M9 18h6M10 21h4M12 3a6 6 0 0 0-3.5 10.9c.7.6 1 1.3 1 2.1h5c0-.8.3-1.5 1-2.1A6 6 0 0 0 12 3z" />
        </symbol>
        <symbol id="i-device" viewBox="0 0 24 24">
          <rect x="6" y="2.5" width="12" height="19" rx="2.5" />
          <path d="M10.5 18.5h3" />
        </symbol>
        <symbol id="i-plus" viewBox="0 0 24 24">
          <path d="M12 5v14M5 12h14" />
        </symbol>
        <symbol id="i-antenna" viewBox="0 0 24 24">
          <circle cx="12" cy="10" r="2" />
          <path d="M12 12v9M7.8 5.8a6 6 0 0 0 0 8.4M16.2 5.8a6 6 0 0 1 0 8.4M4.9 3a10 10 0 0 0 0 14M19.1 3a10 10 0 0 1 0 14" />
        </symbol>
        <symbol id="i-bars" viewBox="0 0 24 24">
          <path d="M5 20v-4M10 20v-8M15 20V8M20 20V4" />
        </symbol>
      </defs>
    </svg>
    <div class="app">
      <aside class="side">
        <div class="brand"><svg class="i">
            <use href="#i-temple" />
          </svg><span>temple<b>OS</b></span></div>
        <nav class="nav" aria-label="Menu utama"><button data-v="status" aria-current="page"><svg class="i">
              <use href="#i-home" />
            </svg>Status</button><button data-v="wifi"><svg class="i">
              <use href="#i-wifi" />
            </svg>Wi-Fi Settings</button><button data-v="adv"><svg class="i">
              <use href="#i-gear" />
            </svg>Advanced</button><button data-v="about"><svg class="i">
              <use href="#i-info" />
            </svg>About</button></nav>
        <div class="foot">Small Device.<br>Big Possibilities.<br><small id="fw">v1.0.0</small></div>
      </aside>
      <main>
        <div class="top">
          <h1 id="judul"><span class="mbrand"><svg class="i">
                <use href="#i-temple" />
              </svg><span>temple<b>OS</b></span></span><span id="jt">Status Koneksi</span></h1>
          <div class="seg" role="group" aria-label="Tema"><button data-t="terang" aria-pressed="false" title="Terang"><svg class="i">
                <use href="#i-sun" />
              </svg></button><button data-t="gelap" aria-pressed="false" title="Gelap"><svg class="i">
                <use href="#i-moon" />
              </svg></button><button data-t="auto" aria-pressed="true">Auto</button></div>
        </div>
        <div id="kunci" class="card" hidden style="margin-bottom:14px">
          <div class="lock">
            <div><label for="kode"><svg class="i" style="width:15px;height:15px;vertical-align:-2px">
                  <use href="#i-lock" />
                </svg> Kode perangkat (8 angka)</label><input id="kode" type="tel" inputmode="numeric" maxlength="8" autocomplete="off" placeholder="8 angka di layar OLED"></div><button class="btn p" id="bkode">Buka kunci</button>
          </div>
          <p class="sub" id="kodeinfo" style="margin-top:8px">Halaman ini dibuka lewat jaringan rumah, jadi perlu kode 8 angka dari layar OLED (sama dengan sandi templeOS-Setup). Belum tampil? Tekan tombol BOOT pada ESP32.</p>
        </div>
        <!-- STATUS -->
        <section id="v-status" class="view on">
          <div class="hero">
            <svg id="mas" class="mascot m-hi" viewBox="0 0 300 290" role="img" aria-label="Maskot robot templeOS">
              <g class="float">
                <g class="wv" stroke="#38BDF8" stroke-width="6" stroke-linecap="round">
                  <path d="M236 40l8-14" />
                  <path d="M252 58l14-8" />
                  <path d="M256 80l16 2" />
                </g>
                <line x1="150" y1="32" x2="150" y2="54" stroke="var(--m-edge)" stroke-width="5" stroke-linecap="round" />
                <circle cx="150" cy="26" r="9" fill="var(--m-head)" stroke="var(--m-edge)" stroke-width="2" />
                <rect x="54" y="98" width="18" height="36" rx="9" fill="var(--m-ear)" />
                <rect x="228" y="98" width="18" height="36" rx="9" fill="var(--m-ear)" />
                <rect x="68" y="52" width="164" height="122" rx="54" fill="var(--m-head)" stroke="var(--m-edge)" stroke-width="3" />
                <rect x="86" y="70" width="128" height="86" rx="40" fill="#08142A" />
                <g class="eyes">
                  <ellipse class="eye" cx="124" cy="108" rx="9" ry="14" fill="#38D2F5" />
                  <ellipse class="eye" cx="176" cy="108" rx="9" ry="14" fill="#38D2F5" />
                  <path class="dash" d="M113 110h22M165 110h22" stroke="#38D2F5" stroke-width="5" stroke-linecap="round" />
                  <path class="happy" d="M111 116q13-26 26 0M163 116q13-26 26 0" fill="none" stroke="#38D2F5" stroke-width="7" stroke-linecap="round" />
                </g>
                <path class="smile" d="M134 134q16 14 32 0" fill="none" stroke="#38D2F5" stroke-width="5" stroke-linecap="round" />
                <path class="flat" d="M136 140q14-9 28 0" fill="none" stroke="#38D2F5" stroke-width="5" stroke-linecap="round" />
                <rect x="106" y="178" width="88" height="76" rx="32" fill="var(--m-head)" stroke="var(--m-edge)" stroke-width="3" />
                <rect x="128" y="196" width="44" height="40" rx="12" fill="#12305F" />
                <svg x="134" y="200" width="32" height="32" viewBox="0 0 24 24" fill="none" stroke="#38D2F5" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
                  <path d="M3 9.5 12 4l9 5.5M5 9.5V19M9.5 9.5V19M14.5 9.5V19M19 9.5V19M3 19h18" />
                </svg>
                <g class="arm-dn">
                  <line x1="106" y1="200" x2="86" y2="238" stroke="var(--m-edge)" stroke-width="22" stroke-linecap="round" />
                  <line x1="106" y1="200" x2="86" y2="238" stroke="var(--m-head)" stroke-width="17" stroke-linecap="round" />
                  <line x1="194" y1="200" x2="214" y2="238" stroke="var(--m-edge)" stroke-width="22" stroke-linecap="round" />
                  <line x1="194" y1="200" x2="214" y2="238" stroke="var(--m-head)" stroke-width="17" stroke-linecap="round" />
                </g>
                <g class="arm-up">
                  <line x1="106" y1="200" x2="86" y2="238" stroke="var(--m-edge)" stroke-width="22" stroke-linecap="round" />
                  <line x1="106" y1="200" x2="86" y2="238" stroke="var(--m-head)" stroke-width="17" stroke-linecap="round" />
                  <g class="hr">
                    <line x1="196" y1="198" x2="240" y2="150" stroke="var(--m-edge)" stroke-width="22" stroke-linecap="round" />
                    <line x1="196" y1="198" x2="240" y2="150" stroke="var(--m-head)" stroke-width="17" stroke-linecap="round" />
                  </g>
                </g>
              </g>
            </svg>
            <div id="hero" aria-live="polite"></div>
          </div>
          <div class="grid2">
            <div class="card">
              <div class="hd">
                <svg class="i">
                  <use href="#i-antenna" />
                </svg>
                <div>
                  <h2>Jaringan Tersimpan</h2>
                  <p class="sub">Klik untuk terhubung dengan jaringan yang pernah digunakan.</p>
                </div>
              </div>
              <div id="saved" class="list"></div>
              <div class="acts">
                <button id="bmodehapus" class="d" style="color:var(--mute)">
                  <svg class="i">
                    <use href="#i-trash" />
                  </svg>Hapus Jaringan </button>
                <button id="bscanbaru">
                  <svg class="i">
                    <use href="#i-plus" />
                  </svg>Scan Jaringan Baru </button>
              </div>
            </div>
            <div class="card tips">
              <div class="tb">
                <div class="hd">
                  <svg class="i">
                    <use href="#i-bulb" />
                  </svg>
                  <h2>Tips</h2>
                </div>
                <p class="sub" style="font-size:14px">Pastikan perangkat Anda berada dalam jangkauan jaringan Wi-Fi 2,4 GHz untuk koneksi yang lebih stabil. Alarm gas tetap berjalan walau Wi-Fi putus.</p>
              </div>
              <svg class="art" viewBox="0 0 300 130" aria-hidden="true">
                <rect width="300" height="130" fill="var(--panel2)" />
                <ellipse cx="150" cy="140" rx="210" ry="58" fill="var(--hill)" opacity=".7" />
                <ellipse cx="60" cy="40" rx="16" ry="6" fill="#fff" opacity=".35" />
                <ellipse cx="248" cy="34" rx="18" ry="6" fill="#fff" opacity=".3" />
                <g fill="#E8EEF9">
                  <path d="M96 66 150 38l54 28z" />
                  <rect x="100" y="68" width="100" height="8" rx="2" />
                  <rect x="106" y="78" width="11" height="34" rx="2" />
                  <rect x="127" y="78" width="11" height="34" rx="2" />
                  <rect x="162" y="78" width="11" height="34" rx="2" />
                  <rect x="183" y="78" width="11" height="34" rx="2" />
                  <rect x="96" y="112" width="108" height="8" rx="2" />
                </g>
                <g fill="#3B82F6">
                  <circle cx="40" cy="104" r="11" />
                  <rect x="38" y="108" width="4" height="14" />
                  <circle cx="262" cy="100" r="12" />
                  <rect x="260" y="106" width="4" height="16" />
                </g>
              </svg>
            </div>
          </div>
        </section>
        <!-- WIFI -->
        <section id="v-wifi" class="view">
          <div class="grid2" style="margin-top:0">
            <div class="card">
              <div class="info row" style="margin:0 0 6px;background:none;border:0;padding:0">
                <div>
                  <h2>1. Pilih jaringan</h2>
                  <p class="sub" id="scaninfo">Belum dicari.</p>
                </div>
                <button class="btn sm" id="bscan">
                  <svg class="i" style="width:16px;height:16px">
                    <use href="#i-refresh" />
                  </svg>Cari ulang </button>
              </div>
              <div id="nets" class="list" role="radiogroup" aria-label="Jaringan Wi-Fi"></div>
              <label for="ssid">atau ketik nama jaringan (SSID) manual</label>
              <input id="ssid" type="text" maxlength="32" autocomplete="off" autocapitalize="none" spellcheck="false" placeholder="Nama Wi-Fi">
            </div>
            <div class="card">
              <h2>2. Hubungkan</h2>
              <p class="sub">Perangkat mencoba terhubung selama 15 detik. Jaringan lama tidak dihapus bila percobaan gagal.</p>
              <label for="pass">Password Wi-Fi</label>
              <input id="pass" type="password" maxlength="63" autocomplete="off" placeholder="Kosongkan bila jaringan terbuka">
              <label class="chk">
                <input type="checkbox" id="lihat"> Tampilkan password </label>
              <div id="fmsg"></div>
              <button class="btn p" id="bcon" style="width:100%">Hubungkan perangkat</button>
            </div>
          </div>
        </section>
        <!-- LANJUTAN -->
        <section id="v-adv" class="view">
          <div class="card">
            <h2>Informasi perangkat</h2>
            <p class="sub">Data langsung dari ESP32 ini.</p>
            <div class="kv" id="kv" style="margin-top:12px"></div>
          </div>
          <div class="card" style="margin-top:14px">
            <h2>Hapus jaringan tersimpan</h2>
            <p class="sub">Menghapus semua jaringan akan membuka kembali Wi-Fi setup <b>templeOS-Setup</b>. Deteksi gas dan alarm lokal tidak terpengaruh. </p>
            <p style="margin:12px 0 0">
              <button class="btn d" id="blupa">
                <svg class="i" style="width:16px;height:16px">
                  <use href="#i-trash" />
                </svg>Hapus semua jaringan </button>
            </p>
          </div>
        </section>
        <!-- TENTANG -->
        <section id="v-about" class="view">
          <div class="card">
            <h2>templeOS Smart Gas Leakage Detection</h2>
            <p class="sub" style="margin-top:8px">Portal ini dibuat oleh templeOS, dan hanya mengatur koneksi Wi-Fi.</p>
            <p class="sub" style="margin-top:10px">
              <b>Keamanan:</b> Wi-Fi setup <b>templeOS-Setup</b> dilindungi sandi WPA2 berupa kode 8 angka yang tampil sementara di OLED (tekan BOOT untuk menampilkannya). Akses lewat jaringan rumah memerlukan kode yang sama (5 kali salah = dikunci 1 menit). Password Wi-Fi rumah disimpan di memori flash ESP32 dan tidak pernah dikirim kembali ke browser.
            </p>
            <p class="sub" style="margin-top:10px">Dashboard monitoring (Streamlit) menerima data lewat MQTT atau USB Serial. Portal ini tidak diakses oleh dashboard.</p>
          </div>
        </section>
      </main>
    </div>
    <script>
      "use strict";
      const $ = s => document.querySelector(s),
        $$ = s => [...document.querySelectorAll(s)];
      let S = null,
        kode = sessionStorage.getItem("tos_kode") || "",
        pilih = "",
        hilang = 0,
        view = "status",
        scanT = null,
        sibuk = false;
      const ALASAN = {
        NO_AP: "Jaringan tidak ditemukan. Pastikan router menyala, dalam jangkauan, dan memakai 2,4 GHz.",
        AUTH: "Password salah atau ditolak oleh router.",
        TIMEOUT: "Waktu habis sebelum mendapat alamat IP. Coba lagi.",
        LAIN: "Gagal terhubung ke jaringan itu."
      };
      const ERR = {
        KODE: "Kode salah.",
        KUNCI: "Masukkan kode dari layar OLED dahulu.",
        TERKUNCI: "Terlalu banyak salah kode. Coba lagi sebentar lagi.",
        SIBUK: "Perangkat sedang mencoba terhubung. Tunggu hasilnya.",
        SSID: "Nama jaringan (SSID) belum benar.",
        PASS: "Password WPA harus 8–63 karakter (kosongkan bila jaringan terbuka).",
        ID: "Jaringan tidak ditemukan."
      };

      function api(p, o) {
        const c = new AbortController(),
          t = setTimeout(() => c.abort(), 5000);
        return fetch(p, Object.assign({
          signal: c.signal,
          cache: "no-store"
        }, o || {})).then(r => r.json()).finally(() => clearTimeout(t))
      }

      function post(p, d) {
        const b = new URLSearchParams(d || {});
        if (kode) b.set("pin", kode);
        return api(p, {
          method: "POST",
          headers: {
            "Content-Type": "application/x-www-form-urlencoded"
          },
          body: b
        })
      }

      function el(t, c, x) {
        const e = document.createElement(t);
        if (c) e.className = c;
        if (x !== undefined) e.textContent = x;
        return e
      }

      function bars(r) {
        const n = r >= -55 ? 4 : r >= -67 ? 3 : r >= -78 ? 2 : 1,
          s = el("span", "sig");
        for (let i = 1; i <= 4; i++) {
          const b = el("i", i <= n ? "on" : "");
          b.style.height = (4 + i * 3) + "px";
          s.append(b)
        }
        s.title = r + " dBm";
        return s
      }

      function ico(id, sz) {
        const s = document.createElementNS("http://www.w3.org/2000/svg", "svg");
        s.setAttribute("class", "i");
        if (sz) {
          s.style.width = s.style.height = sz + "px"
        }
        const u = document.createElementNS("http://www.w3.org/2000/svg", "use");
        u.setAttribute("href", "#i-" + id);
        s.append(u);
        return s
      }
      /* ---- tema: terang / gelap / auto (mengikuti sistem) ---- */
      function tema(p) {
        localStorage.setItem("tos_tema", p);
        const t = p === "auto" ? (matchMedia("(prefers-color-scheme: light)").matches ? "terang" : "gelap") : p;
        document.documentElement.dataset.tema = t;
        $$(".seg button").forEach(b => b.setAttribute("aria-pressed", b.dataset.t === p))
      }
      $$(".seg button").forEach(b => b.onclick = () => tema(b.dataset.t));
      matchMedia("(prefers-color-scheme: light)").addEventListener("change", () => {
        if ((localStorage.getItem("tos_tema") || "auto") === "auto") tema("auto")
      });
      tema(localStorage.getItem("tos_tema") || "auto");
      /* ---- navigasi ---- */
      const JUDUL = {
        status: "Status Koneksi",
        wifi: "Wi-Fi Settings",
        adv: "Advanced",
        about: "About"
      };

      function ke(v) {
        view = v;
        $$(".view").forEach(e => e.classList.toggle("on", e.id === "v-" + v));
        $$(".nav button").forEach(b => {
          if (b.dataset.v === v) b.setAttribute("aria-current", "page");
          else b.removeAttribute("aria-current")
        });
        $("#jt").textContent = JUDUL[v];
        if (v === "wifi" && !$("#nets").children.length) scan()
      }
      $$(".nav button").forEach(b => b.onclick = () => ke(b.dataset.v));
      /* ---- hero status (First-Time / Connecting / Connected / Failed / Change) ---- */
      let modeHapus = false;

      function mas(k) {
        $("#mas").setAttribute("class", "mascot m-" + k)
      }

      function sinyal(r) {
        return r >= -55 ? "Sangat Baik" : r >= -67 ? "Baik" : r >= -78 ? "Cukup" : "Lemah"
      }

      function judul(h, a, b, kelas, ikon, jenis) {
        h.replaceChildren();
        const t = el("div", "ttl");
        if (ikon) {
          const c = el("div", "ck " + (jenis || ""));
          c.append(ico(ikon));
          t.append(c)
        }
        const hh = el("h2", kelas);
        hh.append(a + " ");
        hh.append(el("span", "a", b));
        t.append(hh);
        h.append(t)
      }

      function kartuAktif() {
        const box = el("div", "info"),
          r = el("div", "row");
        r.append(ico("wifi"));
        const l = el("div");
        l.append(el("div", "lbl", "Jaringan Aktif"), el("div", "val", S.ssid), el("div", "ip", (S.ip || "-") + " · " + S.host));
        r.append(l, el("span", "badge ok big", "Online"));
        box.append(r);
        const c = el("div", "cols");
        [
          ["device", "Perangkat", "ESP32 · templeOS"],
          ["bars", "Sinyal", sinyal(S.rssi)]
        ].forEach(x => {
          const d = el("div");
          const q = el("div");
          q.append(el("div", "lbl", x[1]), el("div", "val", x[2]));
          d.append(ico(x[0]), q);
          c.append(d)
        });
        box.append(c);
        return box
      }

      function render() {
        if (!S) return;
        const kunc = S.perlu_kode && !S.terbuka;
        $("#kunci").hidden = !kunc;
        const h = $("#hero"),
          k = S.kandidat || {
            s: "kosong"
          };
        if (k.s === "proses") {
          mas("busy");
          judul(h, "Connecting", "…", "pri", "wifi", "busy");
          h.append(el("p", "", "Perangkat mencoba terhubung ke “" + k.ssid + "”."));
          const bar = el("div", "bar"),
            i = el("i");
          i.style.width = Math.min(100, (15 - k.sisa) / 15 * 100) + "%";
          bar.append(i);
          const p = el("p", "sub");
          p.append(el("span", "spin"), " ");
          p.append("Sisa waktu ±" + k.sisa + " detik. Jika halaman terputus, sambungkan ulang HP ke Wi-Fi “templeOS-Setup” atau jaringan rumah.");
          h.append(bar, p);
        } else if (k.s === "gagal") {
          mas("fail");
          judul(h, "Connection", "Failed", "bad", "wifi", "bad");
          h.append(el("p", "", "Tidak bisa terhubung ke “" + k.ssid + "”."));
          h.append(el("div", "msg bad", ALASAN[k.alasan] || ALASAN.LAIN), el("p", "sub", "Jaringan sebelumnya tetap tersimpan dan perangkat kembali mencoba jaringan itu. Konfigurasi tetap bisa diakses lewat Wi-Fi “templeOS-Setup”."));
          const b = el("button", "btn p wide", "Coba lagi");
          b.style.marginTop = "10px";
          b.onclick = () => {
            post("/api/ack").then(() => {
              muat();
              ke("wifi")
            })
          };
          h.append(b);
        } else if (S.terhubung) {
          mas("ok");
          judul(h, "You’re", "Connected!", "", "check");
          h.append(el("p", "", "templeOS berhasil terhubung ke jaringan Wi-Fi."));
          h.append(kartuAktif());
          if (k.s === "berhasil") {
            const m = el("div", "msg ok", "Jaringan disimpan. Wi-Fi setup akan menutup otomatis; sambungkan HP kembali ke Wi-Fi rumah lalu buka http://" + S.ip + " atau " + S.host + ".");
            const b0 = el("button", "btn sm", "Mengerti");
            b0.style.marginLeft = "10px";
            b0.onclick = () => {
              post("/api/ack").then(muat)
            };
            m.append(b0);
            h.append(m)
          }
          const b = el("button", "btn p wide");
          b.append(ico("refresh"), "Ganti Jaringan Wi-Fi");
          b.onclick = () => ke("wifi");
          h.append(b);
        } else if (S.jumlah === 0) {
          mas("hi");
          judul(h, "Welcome to", "templeOS", "pri");
          h.append(el("p", "", "Mari hubungkan perangkat ke Wi-Fi. Cari jaringan, masukkan password, lalu tekan Hubungkan."));
          const b = el("button", "btn p wide", "Mulai pengaturan");
          b.onclick = () => ke("wifi");
          h.append(b);
        } else {
          mas("fail");
          judul(h, "Not", "Connected", "warn");
          h.append(el("p", "", "Perangkat sedang mencoba " + S.jumlah + " jaringan tersimpan. Alarm gas lokal tetap aktif."));
          const b = el("button", "btn p wide", "Pilih jaringan lain");
          b.onclick = () => ke("wifi");
          h.append(b);
        }
        renderSaved();
        renderAdv();
        $("#bcon").disabled = sibuk || (k.s === "proses");
      }

      function renderSaved() {
        const box = $("#saved");
        box.replaceChildren();
        $("#bmodehapus").style.visibility = (S.tersimpan && S.tersimpan.length) ? "visible" : "hidden";
        if (S.jumlah === 0) {
          box.append(el("p", "sub", "Belum ada jaringan tersimpan."));
          return
        }
        if (!S.tersimpan) {
          box.append(el("p", "sub", S.jumlah + " jaringan tersimpan. Masukkan kode perangkat untuk melihat daftarnya."));
          return
        }
        S.tersimpan.forEach(n => {
          const r = el("div", "item");
          r.append(ico("wifi"), el("span", "nm", n.ssid));
          r.append(el("span", n.aktif ? "badge ok" : "badge", n.aktif ? "Terhubung" : "Tersimpan"), el("span", "sp"));
          if (modeHapus) {
            const d = el("button", "btn sm d");
            d.append(ico("trash", 15), "Hapus");
            d.setAttribute("aria-label", "Hapus " + n.ssid);
            d.onclick = () => lupa(n.id, n.ssid);
            r.append(d)
          } else {
            const b = el("button", "btn o", "Connect");
            b.disabled = n.aktif;
            b.onclick = () => sambung(n.id);
            r.append(b)
          }
          box.append(r)
        });
        const t = el("p", "sub", "Maksimal " + S.maks + " jaringan; yang tertua dihapus otomatis bila penuh. Password tidak pernah ditampilkan.");
        t.style.marginTop = "8px";
        box.append(t);
      }

      function renderAdv() {
        const kv = $("#kv");
        kv.replaceChildren();
        [
          ["Hostname", S.host],
          ["Alamat IP (jaringan rumah)", S.terhubung ? S.ip : "-"],
          ["Jaringan aktif", S.terhubung ? S.ssid : "-"],
          ["Kekuatan sinyal", S.terhubung ? S.rssi + " dBm" : "-"],
          ["Wi-Fi setup (AP)", S.ap ? S.ap_ssid + " · " + S.ap_ip : "Nonaktif"],
          ["MQTT", S.mqtt ? "Tersambung" : "Belum tersambung"],
          ["Waktu aktif", Math.floor(S.uptime / 60) + " menit"],
          ["Memori bebas", Math.round(S.heap / 1024) + " KB"],
          ["Firmware", S.fw]
        ].forEach(x => {
          const d = el("div");
          d.append(el("span", "", x[0]), el("b", "", x[1]));
          kv.append(d)
        });
      }

      function renderOffline() {
        if (S && S.kandidat && S.kandidat.s === "proses") {
          const h = $("#hero");
          const m = el("div", "msg warn", "Perangkat sedang berpindah jaringan, jadi halaman ini sementara terputus. Sambungkan HP ke Wi-Fi “templeOS-Setup” atau jaringan rumah lalu muat ulang.");
          h.append(m);
          return
        }
        if (hilang >= 3) {
          mas("fail");
          const h = $("#hero");
          judul(h, "Device", "Unreachable", "bad", "wifi", "bad");
          h.append(el("p", "", "Pastikan HP/laptop tersambung ke Wi-Fi “templeOS-Setup” atau jaringan yang sama dengan ESP32."))
        }
      }

      function muat() {
        return api("/api/status" + (kode ? "?pin=" + encodeURIComponent(kode) : "")).then(d => {
          S = d;
          hilang = 0;
          render()
        }).catch(() => {
          hilang++;
          renderOffline()
        })
      }
      /* ---- scan jaringan ---- */
      function scan() {
        clearTimeout(scanT);
        api("/api/scan?mulai=1").then(() => {
          $("#scaninfo").textContent = "Mencari jaringan…";
          $("#bscan").disabled = true;
          cekScan(0)
        }).catch(() => {
          $("#scaninfo").textContent = "Gagal mencari. Coba lagi."
        })
      }

      function cekScan(n) {
        api("/api/scan").then(d => {
          if (d.scanning && n < 14) {
            scanT = setTimeout(() => cekScan(n + 1), 1000);
            return
          }
          $("#bscan").disabled = false;
          const box = $("#nets");
          box.replaceChildren();
          const L = d.networks || [];
          $("#scaninfo").textContent = L.length ? L.length + " jaringan ditemukan." : "Tidak ada jaringan ditemukan. Dekatkan ke router lalu cari ulang.";
          L.forEach(n => {
            const b = el("button", "net");
            b.setAttribute("role", "radio");
            b.setAttribute("aria-checked", String(n.ssid === pilih));
            b.append(ico("wifi"), el("span", "nm", n.ssid));
            b.lastChild.style.flex = "1";
            if (n.aman) b.append(ico("lock", 15));
            b.append(bars(n.rssi));
            b.onclick = () => {
              pilih = n.ssid;
              $("#ssid").value = n.ssid;
              $$("#nets .net").forEach(x => x.setAttribute("aria-checked", "false"));
              b.setAttribute("aria-checked", "true");
              $("#pass").focus()
            };
            box.append(b)
          })
        }).catch(() => {
          $("#bscan").disabled = false;
          $("#scaninfo").textContent = "Gagal membaca hasil pencarian."
        })
      }
      $("#bscan").onclick = scan;
      $("#bscanbaru").onclick = () => {
        ke("wifi");
        scan()
      };
      $("#bmodehapus").onclick = () => {
        modeHapus = !modeHapus;
        $("#bmodehapus").lastChild.textContent = modeHapus ? "Selesai" : "Hapus Jaringan";
        if (S) renderSaved()
      };
      $("#lihat").onchange = e => {
        $("#pass").type = e.target.checked ? "text" : "password"
      };
      /* ---- aksi ---- */
      function pesan(x, t, c) {
        x.replaceChildren();
        if (t) x.append(el("div", "msg " + (c || "bad"), t))
      }

      function hasil(d, boxEl) {
        if (d.ok) return true;
        if (d.err === "KODE" || d.err === "KUNCI" || d.err === "TERKUNCI") $("#kunci").hidden = false;
        pesan(boxEl, ERR[d.err] || "Permintaan ditolak.");
        return false
      }
      $("#bcon").onclick = () => {
        const ssid = $("#ssid").value.trim(),
          pass = $("#pass").value,
          fm = $("#fmsg");
        pesan(fm, "");
        if (!ssid) {
          pesan(fm, "Pilih jaringan atau ketik nama Wi-Fi dahulu.");
          return
        }
        if (pass && (pass.length < 8 || pass.length > 63)) {
          pesan(fm, ERR.PASS);
          return
        }
        sibuk = true;
        $("#bcon").disabled = true;
        post("/api/connect", {
          ssid,
          pass
        }).then(d => {
          sibuk = false;
          if (hasil(d, fm)) {
            $("#pass").value = "";
            ke("status");
            muat()
          } else $("#bcon").disabled = false
        }).catch(() => {
          sibuk = false;
          $("#bcon").disabled = false;
          pesan(fm, "Perangkat tidak merespons. Coba lagi.")
        })
      };

      function sambung(id) {
        post("/api/sambung", {
          id
        }).then(d => {
          if (d.ok) muat();
          else alert(ERR[d.err] || "Ditolak.")
        })
      }

      function lupa(id, nama) {
        if (!confirm("Hapus jaringan “" + nama + "” dari perangkat?")) return;
        post("/api/lupa", {
          id
        }).then(d => {
          if (d.ok) muat();
          else alert(ERR[d.err] || "Ditolak.")
        })
      }
      $("#blupa").onclick = () => {
        if (!confirm("Hapus SEMUA jaringan tersimpan? Perangkat akan membuka Wi-Fi setup.")) return;
        post("/api/lupa_semua").then(d => {
          if (d.ok) muat();
          else alert(ERR[d.err] || "Ditolak.")
        })
      };
      $("#bkode").onclick = () => {
        const v = $("#kode").value.trim();
        kode = v;
        sessionStorage.setItem("tos_kode", v);
        post("/api/kode").then(d => {
          if (d.ok) {
            $("#kodeinfo").textContent = "Terbuka.";
            muat()
          } else {
            kode = "";
            sessionStorage.removeItem("tos_kode");
            $("#kodeinfo").textContent = ERR[d.err] || "Kode salah."
          }
        }).catch(() => {})
      };

      function putaran() {
        const k = S && S.kandidat && S.kandidat.s === "proses";
        (document.hidden ? Promise.resolve() : muat()).then(() => setTimeout(putaran, k ? 1000 : 3000))
      }
      putaran();
    </script>
  </body>
</html>)rawliteral";

#endif
