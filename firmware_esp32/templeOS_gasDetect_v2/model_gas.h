#ifndef MODEL_GAS_H
#define MODEL_GAS_H

// Model AI ringkas - Smart Gas Detector ESP32
// 1 Decision Tree hasil distilasi dari Random Forest 100 pohon (versi lama).
// Akurasi dataset 700 baris: 100%. Kecocokan dengan RF lama pada 20.000 input acak: 99,96%.
// Output: 0 = AMAN, 1 = WASPADA, 2 = BAHAYA

static inline int predict_gas(float gas, float suhu, float kelembapan) {
    if (suhu <= 31.95f) {
        if (gas <= 329.5f) {
            if (gas <= 325.5f) {
                return 0;
            } else {
                if (kelembapan <= 74.5f) {
                    return 0;
                } else {
                    return 1;
                }
            }
        } else {
            if (suhu <= 31.75f) {
                return 1;
            } else {
                if (gas <= 1782.5f) {
                    return 1;
                } else {
                    if (kelembapan <= 59.5f) {
                        return 1;
                    } else {
                        if (kelembapan <= 71.5f) {
                            if (kelembapan <= 65.5f) {
                                return 2;
                            } else {
                                if (suhu <= 31.85f) {
                                    return 1;
                                } else {
                                    return 2;
                                }
                            }
                        } else {
                            return 1;
                        }
                    }
                }
            }
        }
    } else {
        if (gas <= 909.5f) {
            if (kelembapan <= 71.5f) {
                if (kelembapan <= 66.5f) {
                    if (kelembapan <= 65.5f) {
                        return 0;
                    } else {
                        if (gas <= 338.5f) {
                            return 0;
                        } else {
                            if (suhu <= 33.55f) {
                                if (suhu <= 32.9f) {
                                    return 2;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    }
                } else {
                    if (gas <= 330.5f) {
                        return 0;
                    } else {
                        return 2;
                    }
                }
            } else {
                if (gas <= 329.5f) {
                    return 0;
                } else {
                    return 1;
                }
            }
        } else {
            if (gas <= 1754.5f) {
                if (kelembapan <= 71.5f) {
                    if (gas <= 920.5f) {
                        if (kelembapan <= 49.5f) {
                            if (suhu <= 33.8f) {
                                return 2;
                            } else {
                                return 0;
                            }
                        } else {
                            return 2;
                        }
                    } else {
                        return 2;
                    }
                } else {
                    if (suhu <= 33.55f) {
                        if (suhu <= 32.05f) {
                            return 1;
                        } else {
                            if (gas <= 927.5f) {
                                return 1;
                            } else {
                                return 2;
                            }
                        }
                    } else {
                        return 1;
                    }
                }
            } else {
                return 2;
            }
        }
    }
}

#endif // MODEL_GAS_H
