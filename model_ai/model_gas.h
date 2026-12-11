#ifndef MODEL_GAS_H
#define MODEL_GAS_H

// Model Random Forest (100 Trees) - Smart Gas Detector ESP32
// Output: 0 = AMAN, 1 = WASPADA, 2 = BAHAYA

static inline int tree_0(float gas, float suhu, float kelembapan) {
    if (gas <= 1761.500000f) {
        return 0;
    } else {
        if (suhu <= -1000.000000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_1(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (kelembapan <= -1000.000000f) {
            if (kelembapan <= 10000.000000f) {
                return 0;
            } else {
                if (kelembapan <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        return 0;
                    } else {
                        return 1;
                    }
                } else {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 1;
                    }
                }
            }
        } else {
            if (kelembapan <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    if (kelembapan <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            if (gas <= -1000.000000f) {
                                return 0;
                            } else {
                                if (gas <= 1761.500000f) {
                                    return 1;
                                } else {
                                    return 2;
                                }
                            }
                        } else {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 2;
                            }
                        }
                    } else {
                        if (gas <= 335.500000f) {
                            if (suhu <= 10000.000000f) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            return 2;
                        }
                    }
                } else {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        if (gas <= 335.500000f) {
                            return 1;
                        } else {
                            return 2;
                        }
                    }
                }
            } else {
                if (kelembapan <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        return 0;
                    } else {
                        return 2;
                    }
                } else {
                    if (suhu <= 10000.000000f) {
                        return 1;
                    } else {
                        return 2;
                    }
                }
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_2(float gas, float suhu, float kelembapan) {
    if (suhu <= 10000.000000f) {
        if (suhu <= 10000.000000f) {
            if (suhu <= -1000.000000f) {
                return 0;
            } else {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            }
        } else {
            if (kelembapan <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    return 1;
                } else {
                    if (kelembapan <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (suhu <= 10000.000000f) {
                            return 1;
                        } else {
                            if (kelembapan <= 10000.000000f) {
                                if (gas <= 335.500000f) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (suhu <= 10000.000000f) {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                return 1;
            }
        }
    } else {
        if (suhu <= 10000.000000f) {
            if (suhu <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 2;
                    }
                } else {
                    return 2;
                }
            } else {
                if (suhu <= 10000.000000f) {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 2;
                    }
                } else {
                    return 2;
                }
            }
        } else {
            return 0;
        }
    }
}

static inline int tree_3(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (suhu <= 10000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 1;
            }
        } else {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_4(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (suhu <= -1000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 1;
            }
        } else {
            if (gas <= 1761.500000f) {
                return 0;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_5(float gas, float suhu, float kelembapan) {
    if (suhu <= 10000.000000f) {
        if (suhu <= -1000.000000f) {
            return 0;
        } else {
            if (suhu <= 10000.000000f) {
                if (suhu <= -1000.000000f) {
                    if (suhu <= 10000.000000f) {
                        if (kelembapan <= 10000.000000f) {
                            return 0;
                        } else {
                            if (kelembapan <= 10000.000000f) {
                                return 1;
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 1;
                    }
                }
            } else {
                if (suhu <= 10000.000000f) {
                    if (kelembapan <= 10000.000000f) {
                        if (kelembapan <= 10000.000000f) {
                            return 1;
                        } else {
                            return 0;
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (kelembapan <= 10000.000000f) {
                        if (kelembapan <= 10000.000000f) {
                            return 0;
                        } else {
                            if (suhu <= 10000.000000f) {
                                if (gas <= 335.500000f) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (kelembapan <= 10000.000000f) {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        return 1;
                    }
                }
            }
        }
    } else {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 2;
        }
    }
}

static inline int tree_6(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (kelembapan <= 10000.000000f) {
            if (kelembapan <= 10000.000000f) {
                if (suhu <= 10000.000000f) {
                    if (kelembapan <= 10000.000000f) {
                        return 0;
                    } else {
                        if (kelembapan <= 10000.000000f) {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                } else {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 1;
                    }
                }
            } else {
                if (suhu <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            if (kelembapan <= 10000.000000f) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 1;
                            }
                        }
                    } else {
                        if (suhu <= 10000.000000f) {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 1;
                            }
                        }
                    }
                } else {
                    return 1;
                }
            }
        } else {
            return 1;
        }
    } else {
        if (gas <= 1761.500000f) {
            return 0;
        } else {
            return 2;
        }
    }
}

static inline int tree_7(float gas, float suhu, float kelembapan) {
    if (gas <= 1761.500000f) {
        return 0;
    } else {
        if (suhu <= -1000.000000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_8(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (suhu <= -1000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 1;
            }
        } else {
            if (gas <= 1761.500000f) {
                return 0;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_9(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (suhu <= 10000.000000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_10(float gas, float suhu, float kelembapan) {
    if (gas <= -1000.000000f) {
        return 0;
    } else {
        if (kelembapan <= 10000.000000f) {
            if (gas <= 1761.500000f) {
                return 1;
            } else {
                return 2;
            }
        } else {
            return 1;
        }
    }
}

static inline int tree_11(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (suhu <= 10000.000000f) {
            if (gas <= -1000.000000f) {
                return 0;
            } else {
                return 1;
            }
        } else {
            if (suhu <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    if (kelembapan <= 10000.000000f) {
                        if (kelembapan <= 10000.000000f) {
                            if (suhu <= 10000.000000f) {
                                return 0;
                            } else {
                                return 2;
                            }
                        } else {
                            if (kelembapan <= 10000.000000f) {
                                if (gas <= 335.500000f) {
                                    return 0;
                                } else {
                                    return 2;
                                }
                            } else {
                                if (gas <= 335.500000f) {
                                    return 0;
                                } else {
                                    return 2;
                                }
                            }
                        }
                    } else {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 2;
                        }
                    }
                } else {
                    return 2;
                }
            } else {
                return 0;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_12(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            if (gas <= 1761.500000f) {
                return 1;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_13(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            if (suhu <= 10000.000000f) {
                return 1;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_14(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (suhu <= 10000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 1;
            }
        } else {
            if (suhu <= 10000.000000f) {
                if (suhu <= 10000.000000f) {
                    if (kelembapan <= 10000.000000f) {
                        return 1;
                    } else {
                        if (kelembapan <= 10000.000000f) {
                            if (suhu <= 10000.000000f) {
                                return 0;
                            } else {
                                if (gas <= 335.500000f) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 1;
                            }
                        }
                    }
                } else {
                    if (kelembapan <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            return 1;
                        } else {
                            if (kelembapan <= 10000.000000f) {
                                if (kelembapan <= 10000.000000f) {
                                    return 1;
                                } else {
                                    if (suhu <= 10000.000000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                }
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        return 1;
                    }
                }
            } else {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            }
        }
    } else {
        if (suhu <= 10000.000000f) {
            if (kelembapan <= 10000.000000f) {
                if (gas <= 1761.500000f) {
                    return 0;
                } else {
                    return 2;
                }
            } else {
                return 2;
            }
        } else {
            return 0;
        }
    }
}

static inline int tree_15(float gas, float suhu, float kelembapan) {
    if (suhu <= 10000.000000f) {
        if (kelembapan <= 10000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        if (kelembapan <= 10000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 2;
            }
        } else {
            return 2;
        }
    }
}

static inline int tree_16(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (kelembapan <= 10000.000000f) {
            if (kelembapan <= -1000.000000f) {
                return 1;
            } else {
                if (kelembapan <= 10000.000000f) {
                    if (suhu <= -1000.000000f) {
                        return 1;
                    } else {
                        return 2;
                    }
                } else {
                    return 2;
                }
            }
        } else {
            if (kelembapan <= 10000.000000f) {
                if (suhu <= 10000.000000f) {
                    return 1;
                } else {
                    return 2;
                }
            } else {
                return 1;
            }
        }
    }
}

static inline int tree_17(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (suhu <= 10000.000000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_18(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (gas <= -1000.000000f) {
            return 0;
        } else {
            return 2;
        }
    }
}

static inline int tree_19(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (kelembapan <= -1000.000000f) {
            if (suhu <= 10000.000000f) {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            } else {
                if (suhu <= 10000.000000f) {
                    if (kelembapan <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            if (kelembapan <= 10000.000000f) {
                                if (suhu <= 10000.000000f) {
                                    if (suhu <= 10000.000000f) {
                                        if (suhu <= 10000.000000f) {
                                            return 2;
                                        } else {
                                            if (kelembapan <= 10000.000000f) {
                                                return 0;
                                            } else {
                                                return 2;
                                            }
                                        }
                                    } else {
                                        if (gas <= 335.500000f) {
                                            return 0;
                                        } else {
                                            return 2;
                                        }
                                    }
                                } else {
                                    if (suhu <= 10000.000000f) {
                                        if (kelembapan <= 10000.000000f) {
                                            return 2;
                                        } else {
                                            return 0;
                                        }
                                    } else {
                                        return 2;
                                    }
                                }
                            } else {
                                if (kelembapan <= 10000.000000f) {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 2;
                                    }
                                } else {
                                    if (suhu <= 10000.000000f) {
                                        return 0;
                                    } else {
                                        return 2;
                                    }
                                }
                            }
                        } else {
                            return 2;
                        }
                    } else {
                        return 2;
                    }
                } else {
                    return 0;
                }
            }
        } else {
            if (gas <= 1761.500000f) {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_20(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (kelembapan <= 10000.000000f) {
            if (kelembapan <= 10000.000000f) {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            } else {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            }
        } else {
            if (kelembapan <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    } else {
                        if (kelembapan <= 10000.000000f) {
                            return 1;
                        } else {
                            if (suhu <= 10000.000000f) {
                                return 1;
                            } else {
                                if (suhu <= 10000.000000f) {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    if (kelembapan <= 10000.000000f) {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    } else {
                        return 0;
                    }
                }
            } else {
                return 1;
            }
        }
    } else {
        if (kelembapan <= 10000.000000f) {
            if (gas <= 1761.500000f) {
                return 0;
            } else {
                return 2;
            }
        } else {
            return 2;
        }
    }
}

static inline int tree_21(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (gas <= 1761.500000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_22(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (kelembapan <= 10000.000000f) {
            if (kelembapan <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    return 0;
                } else {
                    if (suhu <= 10000.000000f) {
                        return 0;
                    } else {
                        if (suhu <= 10000.000000f) {
                            if (suhu <= 10000.000000f) {
                                if (gas <= 335.500000f) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (kelembapan <= 10000.000000f) {
                                    return 1;
                                } else {
                                    if (suhu <= 10000.000000f) {
                                        return 0;
                                    } else {
                                        if (kelembapan <= 10000.000000f) {
                                            if (kelembapan <= 10000.000000f) {
                                                return 0;
                                            } else {
                                                if (gas <= 335.500000f) {
                                                    return 0;
                                                } else {
                                                    return 1;
                                                }
                                            }
                                        } else {
                                            return 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            return 0;
                        }
                    }
                }
            } else {
                if (kelembapan <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        if (kelembapan <= 10000.000000f) {
                            return 1;
                        } else {
                            if (suhu <= 10000.000000f) {
                                if (suhu <= 10000.000000f) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    } else {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (kelembapan <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            if (suhu <= 10000.000000f) {
                                return 0;
                            } else {
                                if (suhu <= 10000.000000f) {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                } else {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                }
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        return 0;
                    }
                }
            }
        } else {
            return 1;
        }
    } else {
        if (kelembapan <= 10000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 2;
            }
        } else {
            return 2;
        }
    }
}

static inline int tree_23(float gas, float suhu, float kelembapan) {
    if (suhu <= 10000.000000f) {
        if (kelembapan <= 10000.000000f) {
            if (kelembapan <= 10000.000000f) {
                if (gas <= -1000.000000f) {
                    return 0;
                } else {
                    return 1;
                }
            } else {
                if (kelembapan <= 10000.000000f) {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 1;
                    }
                } else {
                    if (kelembapan <= 10000.000000f) {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    } else {
                        return 0;
                    }
                }
            }
        } else {
            return 1;
        }
    } else {
        if (suhu <= 10000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 2;
            }
        } else {
            return 0;
        }
    }
}

static inline int tree_24(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (kelembapan <= 10000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        if (gas <= 1761.500000f) {
            return 0;
        } else {
            return 2;
        }
    }
}

static inline int tree_25(float gas, float suhu, float kelembapan) {
    if (gas <= -1000.000000f) {
        return 0;
    } else {
        if (suhu <= 10000.000000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_26(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (suhu <= -1000.000000f) {
            if (kelembapan <= 10000.000000f) {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            } else {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            }
        } else {
            if (gas <= -1000.000000f) {
                return 0;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_27(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (suhu <= 10000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 1;
            }
        } else {
            if (suhu <= 10000.000000f) {
                if (suhu <= 10000.000000f) {
                    if (kelembapan <= 10000.000000f) {
                        return 1;
                    } else {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    return 1;
                }
            } else {
                if (kelembapan <= 10000.000000f) {
                    return 0;
                } else {
                    if (kelembapan <= 10000.000000f) {
                        if (kelembapan <= 10000.000000f) {
                            return 1;
                        } else {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 1;
                            }
                        }
                    } else {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                }
            }
        }
    } else {
        if (gas <= 1761.500000f) {
            return 0;
        } else {
            return 2;
        }
    }
}

static inline int tree_28(float gas, float suhu, float kelembapan) {
    if (gas <= -1000.000000f) {
        return 0;
    } else {
        if (kelembapan <= 10000.000000f) {
            if (kelembapan <= -1000.000000f) {
                return 1;
            } else {
                if (gas <= 1761.500000f) {
                    return 1;
                } else {
                    return 2;
                }
            }
        } else {
            if (kelembapan <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        return 1;
                    } else {
                        return 2;
                    }
                } else {
                    return 2;
                }
            } else {
                return 1;
            }
        }
    }
}

static inline int tree_29(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (suhu <= 10000.000000f) {
            if (suhu <= 10000.000000f) {
                return 0;
            } else {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            }
        } else {
            if (kelembapan <= 10000.000000f) {
                if (suhu <= 10000.000000f) {
                    if (kelembapan <= 10000.000000f) {
                        if (kelembapan <= 10000.000000f) {
                            if (suhu <= 10000.000000f) {
                                return 1;
                            } else {
                                if (suhu <= 10000.000000f) {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (suhu <= 10000.000000f) {
                                if (kelembapan <= 10000.000000f) {
                                    return 1;
                                } else {
                                    if (suhu <= 10000.000000f) {
                                        return 1;
                                    } else {
                                        return 0;
                                    }
                                }
                            } else {
                                return 1;
                            }
                        }
                    } else {
                        if (kelembapan <= 10000.000000f) {
                            if (suhu <= 10000.000000f) {
                                if (gas <= 335.500000f) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (suhu <= 10000.000000f) {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                } else {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                }
                            }
                        } else {
                            return 0;
                        }
                    }
                } else {
                    if (kelembapan <= 10000.000000f) {
                        return 0;
                    } else {
                        return 1;
                    }
                }
            } else {
                return 1;
            }
        }
    } else {
        if (gas <= 1761.500000f) {
            return 0;
        } else {
            return 2;
        }
    }
}

static inline int tree_30(float gas, float suhu, float kelembapan) {
    if (suhu <= 10000.000000f) {
        if (gas <= -1000.000000f) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (kelembapan <= 10000.000000f) {
            if (suhu <= 10000.000000f) {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 2;
                }
            } else {
                return 0;
            }
        } else {
            return 2;
        }
    }
}

static inline int tree_31(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (suhu <= -1000.000000f) {
            if (kelembapan <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        return 0;
                    } else {
                        if (kelembapan <= 10000.000000f) {
                            if (kelembapan <= 10000.000000f) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            if (suhu <= 10000.000000f) {
                                if (kelembapan <= 10000.000000f) {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                } else {
                                    return 0;
                                }
                            } else {
                                if (suhu <= 10000.000000f) {
                                    if (kelembapan <= 10000.000000f) {
                                        return 0;
                                    } else {
                                        if (gas <= 335.500000f) {
                                            return 0;
                                        } else {
                                            return 1;
                                        }
                                    }
                                } else {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    return 0;
                }
            } else {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            }
        } else {
            if (gas <= 1761.500000f) {
                return 0;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_32(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (kelembapan <= 10000.000000f) {
            if (kelembapan <= -1000.000000f) {
                return 1;
            } else {
                if (gas <= 1761.500000f) {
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

static inline int tree_33(float gas, float suhu, float kelembapan) {
    if (gas <= 1761.500000f) {
        return 0;
    } else {
        if (suhu <= -1000.000000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_34(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (suhu <= -1000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 1;
            }
        } else {
            if (kelembapan <= 10000.000000f) {
                if (gas <= -1000.000000f) {
                    return 0;
                } else {
                    return 2;
                }
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_35(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (gas <= 1761.500000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_36(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (gas <= 1761.500000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_37(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 2;
        }
    }
}

static inline int tree_38(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (suhu <= 10000.000000f) {
            if (suhu <= 10000.000000f) {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 2;
                }
            } else {
                return 2;
            }
        } else {
            return 0;
        }
    }
}

static inline int tree_39(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (kelembapan <= 10000.000000f) {
            if (gas <= -1000.000000f) {
                return 0;
            } else {
                return 2;
            }
        } else {
            return 2;
        }
    }
}

static inline int tree_40(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (gas <= 1761.500000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_41(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (kelembapan <= -1000.000000f) {
            if (kelembapan <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    return 0;
                } else {
                    if (kelembapan <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    } else {
                        if (kelembapan <= 10000.000000f) {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 1;
                            }
                        }
                    }
                }
            } else {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 2;
                }
            }
        } else {
            if (kelembapan <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    if (gas <= 1761.500000f) {
                        if (suhu <= 10000.000000f) {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 2;
                    }
                } else {
                    if (suhu <= 10000.000000f) {
                        if (kelembapan <= 10000.000000f) {
                            if (suhu <= 10000.000000f) {
                                if (suhu <= 10000.000000f) {
                                    return 2;
                                } else {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 2;
                                    }
                                }
                            } else {
                                return 2;
                            }
                        } else {
                            if (suhu <= 10000.000000f) {
                                return 2;
                            } else {
                                if (suhu <= 10000.000000f) {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 2;
                                    }
                                } else {
                                    return 2;
                                }
                            }
                        }
                    } else {
                        return 0;
                    }
                }
            } else {
                if (kelembapan <= 10000.000000f) {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        if (gas <= 335.500000f) {
                            return 1;
                        } else {
                            return 2;
                        }
                    }
                } else {
                    if (kelembapan <= 10000.000000f) {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 2;
                        }
                    } else {
                        if (kelembapan <= 10000.000000f) {
                            if (suhu <= 10000.000000f) {
                                return 1;
                            } else {
                                return 2;
                            }
                        } else {
                            return 2;
                        }
                    }
                }
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_42(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (kelembapan <= 10000.000000f) {
            if (suhu <= -1000.000000f) {
                return 1;
            } else {
                return 2;
            }
        } else {
            return 1;
        }
    }
}

static inline int tree_43(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (suhu <= 10000.000000f) {
            if (suhu <= -1000.000000f) {
                return 0;
            } else {
                if (kelembapan <= -1000.000000f) {
                    return 1;
                } else {
                    if (kelembapan <= -1000.000000f) {
                        if (kelembapan <= 10000.000000f) {
                            return 0;
                        } else {
                            if (suhu <= 10000.000000f) {
                                if (kelembapan <= 10000.000000f) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (kelembapan <= 10000.000000f) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                }
            }
        } else {
            if (kelembapan <= 10000.000000f) {
                if (suhu <= 10000.000000f) {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 2;
                    }
                } else {
                    return 0;
                }
            } else {
                if (kelembapan <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            if (suhu <= 10000.000000f) {
                                if (gas <= 335.500000f) {
                                    return 0;
                                } else {
                                    return 2;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            return 2;
                        }
                    } else {
                        return 0;
                    }
                } else {
                    if (suhu <= 10000.000000f) {
                        return 2;
                    } else {
                        return 0;
                    }
                }
            }
        }
    } else {
        if (suhu <= 10000.000000f) {
            if (suhu <= 10000.000000f) {
                return 1;
            } else {
                if (suhu <= 10000.000000f) {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 1;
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

static inline int tree_44(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (gas <= 1761.500000f) {
            return 0;
        } else {
            if (suhu <= -1000.000000f) {
                return 1;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_45(float gas, float suhu, float kelembapan) {
    if (suhu <= 10000.000000f) {
        if (suhu <= 10000.000000f) {
            if (kelembapan <= -1000.000000f) {
                return 0;
            } else {
                if (gas <= -1000.000000f) {
                    return 0;
                } else {
                    return 1;
                }
            }
        } else {
            if (suhu <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        return 1;
                    } else {
                        if (kelembapan <= 10000.000000f) {
                            return 1;
                        } else {
                            if (kelembapan <= 10000.000000f) {
                                return 0;
                            } else {
                                if (suhu <= 10000.000000f) {
                                    return 0;
                                } else {
                                    if (suhu <= 10000.000000f) {
                                        if (kelembapan <= 10000.000000f) {
                                            if (kelembapan <= 10000.000000f) {
                                                return 0;
                                            } else {
                                                return 1;
                                            }
                                        } else {
                                            if (gas <= 335.500000f) {
                                                return 0;
                                            } else {
                                                return 1;
                                            }
                                        }
                                    } else {
                                        if (gas <= 335.500000f) {
                                            return 0;
                                        } else {
                                            return 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    return 1;
                }
            } else {
                if (kelembapan <= 10000.000000f) {
                    if (kelembapan <= 10000.000000f) {
                        return 0;
                    } else {
                        if (suhu <= 10000.000000f) {
                            if (suhu <= 10000.000000f) {
                                if (gas <= 335.500000f) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (kelembapan <= 10000.000000f) {
                                    return 1;
                                } else {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                }
                            }
                        } else {
                            if (suhu <= 10000.000000f) {
                                if (gas <= 335.500000f) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                } else {
                    return 1;
                }
            }
        }
    } else {
        if (suhu <= 10000.000000f) {
            if (suhu <= 10000.000000f) {
                if (suhu <= 10000.000000f) {
                    return 2;
                } else {
                    if (kelembapan <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            if (kelembapan <= 10000.000000f) {
                                return 0;
                            } else {
                                return 2;
                            }
                        } else {
                            if (suhu <= 10000.000000f) {
                                if (gas <= 335.500000f) {
                                    return 0;
                                } else {
                                    return 2;
                                }
                            } else {
                                if (gas <= 335.500000f) {
                                    return 0;
                                } else {
                                    return 2;
                                }
                            }
                        }
                    } else {
                        if (suhu <= 10000.000000f) {
                            return 2;
                        } else {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 2;
                            }
                        }
                    }
                }
            } else {
                if (kelembapan <= 10000.000000f) {
                    return 2;
                } else {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 2;
                    }
                }
            }
        } else {
            return 0;
        }
    }
}

static inline int tree_46(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (suhu <= 10000.000000f) {
            if (suhu <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    return 0;
                } else {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 1;
                    }
                }
            } else {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            }
        } else {
            if (suhu <= 10000.000000f) {
                if (suhu <= 10000.000000f) {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 1;
                    }
                } else {
                    return 1;
                }
            } else {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            }
        }
    } else {
        if (gas <= -1000.000000f) {
            return 0;
        } else {
            return 2;
        }
    }
}

static inline int tree_47(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (gas <= 1761.500000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_48(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (gas <= -1000.000000f) {
            return 0;
        } else {
            if (gas <= 1761.500000f) {
                return 1;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_49(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            if (kelembapan <= -1000.000000f) {
                return 1;
            } else {
                if (gas <= 1761.500000f) {
                    return 1;
                } else {
                    return 2;
                }
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_50(float gas, float suhu, float kelembapan) {
    if (suhu <= 10000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (kelembapan <= 10000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 2;
            }
        } else {
            return 2;
        }
    }
}

static inline int tree_51(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (suhu <= 10000.000000f) {
            return 0;
        } else {
            if (kelembapan <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        return 0;
                    } else {
                        return 1;
                    }
                } else {
                    if (suhu <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            if (suhu <= 10000.000000f) {
                                if (kelembapan <= 10000.000000f) {
                                    if (kelembapan <= 10000.000000f) {
                                        if (gas <= 335.500000f) {
                                            return 0;
                                        } else {
                                            return 1;
                                        }
                                    } else {
                                        if (suhu <= 10000.000000f) {
                                            return 1;
                                        } else {
                                            return 0;
                                        }
                                    }
                                } else {
                                    if (suhu <= 10000.000000f) {
                                        if (gas <= 335.500000f) {
                                            return 0;
                                        } else {
                                            return 1;
                                        }
                                    } else {
                                        return 1;
                                    }
                                }
                            } else {
                                if (suhu <= 10000.000000f) {
                                    return 1;
                                } else {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                }
                            }
                        }
                    } else {
                        if (suhu <= 10000.000000f) {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            return 0;
                        }
                    }
                }
            } else {
                return 1;
            }
        }
    } else {
        if (gas <= 1761.500000f) {
            return 0;
        } else {
            return 2;
        }
    }
}

static inline int tree_52(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (gas <= 1761.500000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_53(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            if (gas <= 1761.500000f) {
                return 1;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_54(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (suhu <= 10000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 1;
            }
        } else {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_55(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (kelembapan <= 10000.000000f) {
            if (suhu <= 10000.000000f) {
                return 0;
            } else {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            }
        } else {
            if (kelembapan <= 10000.000000f) {
                if (suhu <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            return 1;
                        } else {
                            if (kelembapan <= 10000.000000f) {
                                return 1;
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    return 1;
                }
            } else {
                return 1;
            }
        }
    } else {
        if (suhu <= 10000.000000f) {
            if (kelembapan <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            return 2;
                        } else {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 2;
                            }
                        }
                    } else {
                        if (kelembapan <= 10000.000000f) {
                            return 2;
                        } else {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 2;
                            }
                        }
                    }
                } else {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 2;
                    }
                }
            } else {
                return 2;
            }
        } else {
            return 0;
        }
    }
}

static inline int tree_56(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (suhu <= -1000.000000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_57(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 2;
        }
    }
}

static inline int tree_58(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (suhu <= -1000.000000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_59(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (kelembapan <= 10000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 1;
            }
        } else {
            if (suhu <= 10000.000000f) {
                return 1;
            } else {
                if (suhu <= 10000.000000f) {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 1;
                    }
                } else {
                    return 1;
                }
            }
        }
    } else {
        if (kelembapan <= 10000.000000f) {
            if (kelembapan <= 10000.000000f) {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 2;
                }
            } else {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 2;
                }
            }
        } else {
            return 2;
        }
    }
}

static inline int tree_60(float gas, float suhu, float kelembapan) {
    if (suhu <= 10000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 2;
        }
    }
}

static inline int tree_61(float gas, float suhu, float kelembapan) {
    if (gas <= -1000.000000f) {
        return 0;
    } else {
        if (kelembapan <= 10000.000000f) {
            if (gas <= 1761.500000f) {
                return 1;
            } else {
                return 2;
            }
        } else {
            return 1;
        }
    }
}

static inline int tree_62(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (suhu <= 10000.000000f) {
            if (kelembapan <= 10000.000000f) {
                if (suhu <= 10000.000000f) {
                    if (kelembapan <= -1000.000000f) {
                        return 0;
                    } else {
                        if (kelembapan <= 10000.000000f) {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                } else {
                    if (kelembapan <= 10000.000000f) {
                        if (kelembapan <= 10000.000000f) {
                            return 1;
                        } else {
                            if (kelembapan <= 10000.000000f) {
                                return 0;
                            } else {
                                if (suhu <= 10000.000000f) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (suhu <= 10000.000000f) {
                            if (kelembapan <= 10000.000000f) {
                                if (suhu <= 10000.000000f) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (kelembapan <= 10000.000000f) {
                                    return 0;
                                } else {
                                    if (suhu <= 10000.000000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                }
                            }
                        } else {
                            return 0;
                        }
                    }
                }
            } else {
                if (suhu <= 10000.000000f) {
                    if (kelembapan <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            if (kelembapan <= 10000.000000f) {
                                return 1;
                            } else {
                                if (gas <= 335.500000f) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (suhu <= 10000.000000f) {
                        if (kelembapan <= 10000.000000f) {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        return 1;
                    }
                }
            }
        } else {
            if (suhu <= 10000.000000f) {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 2;
                }
            } else {
                return 0;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_63(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (suhu <= -1000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 1;
            }
        } else {
            if (gas <= 1761.500000f) {
                return 0;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_64(float gas, float suhu, float kelembapan) {
    if (gas <= -1000.000000f) {
        return 0;
    } else {
        if (kelembapan <= 10000.000000f) {
            if (gas <= 1761.500000f) {
                return 1;
            } else {
                return 2;
            }
        } else {
            return 1;
        }
    }
}

static inline int tree_65(float gas, float suhu, float kelembapan) {
    if (gas <= 1761.500000f) {
        return 0;
    } else {
        if (suhu <= -1000.000000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_66(float gas, float suhu, float kelembapan) {
    if (suhu <= 10000.000000f) {
        if (kelembapan <= 10000.000000f) {
            if (suhu <= 10000.000000f) {
                if (gas <= -1000.000000f) {
                    return 0;
                } else {
                    return 1;
                }
            } else {
                if (suhu <= 10000.000000f) {
                    return 1;
                } else {
                    if (suhu <= 10000.000000f) {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    } else {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                }
            }
        } else {
            return 1;
        }
    } else {
        if (suhu <= 10000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 2;
            }
        } else {
            return 0;
        }
    }
}

static inline int tree_67(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (gas <= 1761.500000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_68(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (kelembapan <= 10000.000000f) {
            if (kelembapan <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    if (gas <= -1000.000000f) {
                        return 0;
                    } else {
                        return 2;
                    }
                } else {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 2;
                    }
                }
            } else {
                if (kelembapan <= 10000.000000f) {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 2;
                    }
                } else {
                    if (suhu <= 10000.000000f) {
                        return 2;
                    } else {
                        return 0;
                    }
                }
            }
        } else {
            return 2;
        }
    }
}

static inline int tree_69(float gas, float suhu, float kelembapan) {
    if (suhu <= 10000.000000f) {
        if (gas <= -1000.000000f) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (kelembapan <= 10000.000000f) {
            if (kelembapan <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 2;
                    }
                } else {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 2;
                    }
                }
            } else {
                if (suhu <= 10000.000000f) {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 2;
                    }
                } else {
                    return 0;
                }
            }
        } else {
            return 2;
        }
    }
}

static inline int tree_70(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (gas <= 1761.500000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_71(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (kelembapan <= 10000.000000f) {
            if (gas <= 1761.500000f) {
                return 1;
            } else {
                return 2;
            }
        } else {
            if (gas <= 335.500000f) {
                return 1;
            } else {
                return 2;
            }
        }
    }
}

static inline int tree_72(float gas, float suhu, float kelembapan) {
    if (suhu <= 10000.000000f) {
        if (suhu <= 10000.000000f) {
            if (kelembapan <= -1000.000000f) {
                return 0;
            } else {
                if (kelembapan <= 10000.000000f) {
                    return 1;
                } else {
                    if (suhu <= 10000.000000f) {
                        return 0;
                    } else {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                }
            }
        } else {
            if (suhu <= 10000.000000f) {
                if (suhu <= 10000.000000f) {
                    if (kelembapan <= 10000.000000f) {
                        return 1;
                    } else {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    return 1;
                }
            } else {
                if (suhu <= 10000.000000f) {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 1;
                    }
                } else {
                    return 1;
                }
            }
        }
    } else {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 2;
        }
    }
}

static inline int tree_73(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (suhu <= 10000.000000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_74(float gas, float suhu, float kelembapan) {
    if (gas <= -1000.000000f) {
        return 0;
    } else {
        if (suhu <= 10000.000000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_75(float gas, float suhu, float kelembapan) {
    if (suhu <= 10000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (kelembapan <= 10000.000000f) {
            if (kelembapan <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 2;
                    }
                } else {
                    if (kelembapan <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 2;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 2;
                        }
                    }
                }
            } else {
                if (kelembapan <= 10000.000000f) {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 2;
                    }
                } else {
                    if (suhu <= 10000.000000f) {
                        return 2;
                    } else {
                        return 0;
                    }
                }
            }
        } else {
            return 2;
        }
    }
}

static inline int tree_76(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (kelembapan <= 10000.000000f) {
            if (gas <= 1761.500000f) {
                return 1;
            } else {
                return 2;
            }
        } else {
            return 1;
        }
    }
}

static inline int tree_77(float gas, float suhu, float kelembapan) {
    if (gas <= -1000.000000f) {
        return 0;
    } else {
        if (suhu <= 10000.000000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_78(float gas, float suhu, float kelembapan) {
    if (kelembapan <= -1000.000000f) {
        if (kelembapan <= 10000.000000f) {
            if (kelembapan <= 10000.000000f) {
                return 0;
            } else {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            }
        } else {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 2;
            }
        }
    } else {
        if (gas <= 1761.500000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 1;
            }
        } else {
            return 2;
        }
    }
}

static inline int tree_79(float gas, float suhu, float kelembapan) {
    if (suhu <= 10000.000000f) {
        if (kelembapan <= 10000.000000f) {
            if (suhu <= 10000.000000f) {
                if (kelembapan <= -1000.000000f) {
                    return 0;
                } else {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 1;
                    }
                }
            } else {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            }
        } else {
            if (suhu <= 10000.000000f) {
                return 1;
            } else {
                if (kelembapan <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    } else {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (kelembapan <= 10000.000000f) {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 1;
                        }
                    } else {
                        return 1;
                    }
                }
            }
        }
    } else {
        if (suhu <= 10000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 2;
            }
        } else {
            return 0;
        }
    }
}

static inline int tree_80(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (gas <= -1000.000000f) {
            return 0;
        } else {
            if (suhu <= -1000.000000f) {
                return 1;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_81(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (suhu <= 10000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 1;
            }
        } else {
            if (kelembapan <= 10000.000000f) {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 2;
                }
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_82(float gas, float suhu, float kelembapan) {
    if (gas <= 1761.500000f) {
        return 0;
    } else {
        if (kelembapan <= 10000.000000f) {
            if (kelembapan <= -1000.000000f) {
                return 1;
            } else {
                if (suhu <= -1000.000000f) {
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

static inline int tree_83(float gas, float suhu, float kelembapan) {
    if (gas <= 1761.500000f) {
        return 0;
    } else {
        if (kelembapan <= 10000.000000f) {
            if (suhu <= -1000.000000f) {
                return 1;
            } else {
                return 2;
            }
        } else {
            return 1;
        }
    }
}

static inline int tree_84(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (kelembapan <= 10000.000000f) {
            if (suhu <= 10000.000000f) {
                if (gas <= -1000.000000f) {
                    return 0;
                } else {
                    return 2;
                }
            } else {
                return 0;
            }
        } else {
            return 2;
        }
    }
}

static inline int tree_85(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            if (kelembapan <= -1000.000000f) {
                return 1;
            } else {
                if (gas <= 1761.500000f) {
                    return 1;
                } else {
                    return 2;
                }
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_86(float gas, float suhu, float kelembapan) {
    if (suhu <= 10000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 2;
        }
    }
}

static inline int tree_87(float gas, float suhu, float kelembapan) {
    if (gas <= 1761.500000f) {
        return 0;
    } else {
        if (suhu <= -1000.000000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_88(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (suhu <= 10000.000000f) {
            if (suhu <= -1000.000000f) {
                return 0;
            } else {
                if (suhu <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            if (suhu <= 10000.000000f) {
                                if (suhu <= 10000.000000f) {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                } else {
                                    if (kelembapan <= 10000.000000f) {
                                        return 1;
                                    } else {
                                        return 0;
                                    }
                                }
                            } else {
                                if (kelembapan <= 10000.000000f) {
                                    return 0;
                                } else {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                }
                            }
                        }
                    } else {
                        if (kelembapan <= 10000.000000f) {
                            if (suhu <= 10000.000000f) {
                                if (suhu <= 10000.000000f) {
                                    return 1;
                                } else {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 1;
                                    }
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (suhu <= 10000.000000f) {
                                return 0;
                            } else {
                                if (kelembapan <= 10000.000000f) {
                                    if (suhu <= 10000.000000f) {
                                        if (gas <= 335.500000f) {
                                            return 0;
                                        } else {
                                            return 1;
                                        }
                                    } else {
                                        if (gas <= 335.500000f) {
                                            return 0;
                                        } else {
                                            return 1;
                                        }
                                    }
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 1;
                    }
                }
            }
        } else {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_89(float gas, float suhu, float kelembapan) {
    if (gas <= -1000.000000f) {
        return 0;
    } else {
        if (gas <= 1761.500000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_90(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (kelembapan <= 10000.000000f) {
            if (suhu <= 10000.000000f) {
                if (suhu <= 10000.000000f) {
                    return 0;
                } else {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 1;
                    }
                }
            } else {
                if (gas <= 335.500000f) {
                    return 0;
                } else {
                    return 1;
                }
            }
        } else {
            return 1;
        }
    } else {
        if (suhu <= 10000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 2;
            }
        } else {
            return 0;
        }
    }
}

static inline int tree_91(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (suhu <= 10000.000000f) {
            if (suhu <= 10000.000000f) {
                return 0;
            } else {
                if (kelembapan <= 10000.000000f) {
                    return 0;
                } else {
                    if (kelembapan <= 10000.000000f) {
                        return 1;
                    } else {
                        return 0;
                    }
                }
            }
        } else {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 1;
            }
        }
    } else {
        if (gas <= 1761.500000f) {
            return 0;
        } else {
            return 2;
        }
    }
}

static inline int tree_92(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (kelembapan <= 10000.000000f) {
            if (kelembapan <= -1000.000000f) {
                return 1;
            } else {
                if (kelembapan <= -1000.000000f) {
                    if (kelembapan <= 10000.000000f) {
                        return 2;
                    } else {
                        if (suhu <= 10000.000000f) {
                            return 1;
                        } else {
                            return 2;
                        }
                    }
                } else {
                    if (gas <= 1761.500000f) {
                        return 1;
                    } else {
                        return 2;
                    }
                }
            }
        } else {
            if (gas <= 335.500000f) {
                return 1;
            } else {
                return 2;
            }
        }
    }
}

static inline int tree_93(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (gas <= -1000.000000f) {
            return 0;
        } else {
            if (gas <= 1761.500000f) {
                return 1;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_94(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (kelembapan <= 10000.000000f) {
            if (suhu <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    if (kelembapan <= 10000.000000f) {
                        if (kelembapan <= 10000.000000f) {
                            if (gas <= -1000.000000f) {
                                return 0;
                            } else {
                                return 2;
                            }
                        } else {
                            if (suhu <= 10000.000000f) {
                                if (suhu <= 10000.000000f) {
                                    return 2;
                                } else {
                                    if (gas <= 335.500000f) {
                                        return 0;
                                    } else {
                                        return 2;
                                    }
                                }
                            } else {
                                return 2;
                            }
                        }
                    } else {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 2;
                        }
                    }
                } else {
                    if (gas <= 335.500000f) {
                        return 0;
                    } else {
                        return 2;
                    }
                }
            } else {
                return 0;
            }
        } else {
            return 2;
        }
    }
}

static inline int tree_95(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (suhu <= 10000.000000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

static inline int tree_96(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (gas <= -1000.000000f) {
            return 0;
        } else {
            if (suhu <= 10000.000000f) {
                return 1;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_97(float gas, float suhu, float kelembapan) {
    if (suhu <= -1000.000000f) {
        if (gas <= 335.500000f) {
            return 0;
        } else {
            return 1;
        }
    } else {
        if (suhu <= 10000.000000f) {
            if (suhu <= 10000.000000f) {
                if (kelembapan <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        if (suhu <= 10000.000000f) {
                            return 2;
                        } else {
                            if (gas <= 335.500000f) {
                                return 0;
                            } else {
                                return 2;
                            }
                        }
                    } else {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 2;
                        }
                    }
                } else {
                    return 2;
                }
            } else {
                if (suhu <= 10000.000000f) {
                    if (suhu <= 10000.000000f) {
                        if (gas <= 335.500000f) {
                            return 0;
                        } else {
                            return 2;
                        }
                    } else {
                        if (kelembapan <= 10000.000000f) {
                            if (kelembapan <= 10000.000000f) {
                                return 2;
                            } else {
                                if (gas <= 335.500000f) {
                                    return 0;
                                } else {
                                    return 2;
                                }
                            }
                        } else {
                            return 2;
                        }
                    }
                } else {
                    return 2;
                }
            }
        } else {
            return 0;
        }
    }
}

static inline int tree_98(float gas, float suhu, float kelembapan) {
    if (kelembapan <= 10000.000000f) {
        if (suhu <= -1000.000000f) {
            if (gas <= 335.500000f) {
                return 0;
            } else {
                return 1;
            }
        } else {
            if (gas <= 1761.500000f) {
                return 0;
            } else {
                return 2;
            }
        }
    } else {
        return 1;
    }
}

static inline int tree_99(float gas, float suhu, float kelembapan) {
    if (gas <= 335.500000f) {
        return 0;
    } else {
        if (gas <= 1761.500000f) {
            return 1;
        } else {
            return 2;
        }
    }
}

int predict_gas(float gas, float suhu, float kelembapan) {
    int votes[3] = {0, 0, 0};
    votes[tree_0(gas, suhu, kelembapan)]++;
    votes[tree_1(gas, suhu, kelembapan)]++;
    votes[tree_2(gas, suhu, kelembapan)]++;
    votes[tree_3(gas, suhu, kelembapan)]++;
    votes[tree_4(gas, suhu, kelembapan)]++;
    votes[tree_5(gas, suhu, kelembapan)]++;
    votes[tree_6(gas, suhu, kelembapan)]++;
    votes[tree_7(gas, suhu, kelembapan)]++;
    votes[tree_8(gas, suhu, kelembapan)]++;
    votes[tree_9(gas, suhu, kelembapan)]++;
    votes[tree_10(gas, suhu, kelembapan)]++;
    votes[tree_11(gas, suhu, kelembapan)]++;
    votes[tree_12(gas, suhu, kelembapan)]++;
    votes[tree_13(gas, suhu, kelembapan)]++;
    votes[tree_14(gas, suhu, kelembapan)]++;
    votes[tree_15(gas, suhu, kelembapan)]++;
    votes[tree_16(gas, suhu, kelembapan)]++;
    votes[tree_17(gas, suhu, kelembapan)]++;
    votes[tree_18(gas, suhu, kelembapan)]++;
    votes[tree_19(gas, suhu, kelembapan)]++;
    votes[tree_20(gas, suhu, kelembapan)]++;
    votes[tree_21(gas, suhu, kelembapan)]++;
    votes[tree_22(gas, suhu, kelembapan)]++;
    votes[tree_23(gas, suhu, kelembapan)]++;
    votes[tree_24(gas, suhu, kelembapan)]++;
    votes[tree_25(gas, suhu, kelembapan)]++;
    votes[tree_26(gas, suhu, kelembapan)]++;
    votes[tree_27(gas, suhu, kelembapan)]++;
    votes[tree_28(gas, suhu, kelembapan)]++;
    votes[tree_29(gas, suhu, kelembapan)]++;
    votes[tree_30(gas, suhu, kelembapan)]++;
    votes[tree_31(gas, suhu, kelembapan)]++;
    votes[tree_32(gas, suhu, kelembapan)]++;
    votes[tree_33(gas, suhu, kelembapan)]++;
    votes[tree_34(gas, suhu, kelembapan)]++;
    votes[tree_35(gas, suhu, kelembapan)]++;
    votes[tree_36(gas, suhu, kelembapan)]++;
    votes[tree_37(gas, suhu, kelembapan)]++;
    votes[tree_38(gas, suhu, kelembapan)]++;
    votes[tree_39(gas, suhu, kelembapan)]++;
    votes[tree_40(gas, suhu, kelembapan)]++;
    votes[tree_41(gas, suhu, kelembapan)]++;
    votes[tree_42(gas, suhu, kelembapan)]++;
    votes[tree_43(gas, suhu, kelembapan)]++;
    votes[tree_44(gas, suhu, kelembapan)]++;
    votes[tree_45(gas, suhu, kelembapan)]++;
    votes[tree_46(gas, suhu, kelembapan)]++;
    votes[tree_47(gas, suhu, kelembapan)]++;
    votes[tree_48(gas, suhu, kelembapan)]++;
    votes[tree_49(gas, suhu, kelembapan)]++;
    votes[tree_50(gas, suhu, kelembapan)]++;
    votes[tree_51(gas, suhu, kelembapan)]++;
    votes[tree_52(gas, suhu, kelembapan)]++;
    votes[tree_53(gas, suhu, kelembapan)]++;
    votes[tree_54(gas, suhu, kelembapan)]++;
    votes[tree_55(gas, suhu, kelembapan)]++;
    votes[tree_56(gas, suhu, kelembapan)]++;
    votes[tree_57(gas, suhu, kelembapan)]++;
    votes[tree_58(gas, suhu, kelembapan)]++;
    votes[tree_59(gas, suhu, kelembapan)]++;
    votes[tree_60(gas, suhu, kelembapan)]++;
    votes[tree_61(gas, suhu, kelembapan)]++;
    votes[tree_62(gas, suhu, kelembapan)]++;
    votes[tree_63(gas, suhu, kelembapan)]++;
    votes[tree_64(gas, suhu, kelembapan)]++;
    votes[tree_65(gas, suhu, kelembapan)]++;
    votes[tree_66(gas, suhu, kelembapan)]++;
    votes[tree_67(gas, suhu, kelembapan)]++;
    votes[tree_68(gas, suhu, kelembapan)]++;
    votes[tree_69(gas, suhu, kelembapan)]++;
    votes[tree_70(gas, suhu, kelembapan)]++;
    votes[tree_71(gas, suhu, kelembapan)]++;
    votes[tree_72(gas, suhu, kelembapan)]++;
    votes[tree_73(gas, suhu, kelembapan)]++;
    votes[tree_74(gas, suhu, kelembapan)]++;
    votes[tree_75(gas, suhu, kelembapan)]++;
    votes[tree_76(gas, suhu, kelembapan)]++;
    votes[tree_77(gas, suhu, kelembapan)]++;
    votes[tree_78(gas, suhu, kelembapan)]++;
    votes[tree_79(gas, suhu, kelembapan)]++;
    votes[tree_80(gas, suhu, kelembapan)]++;
    votes[tree_81(gas, suhu, kelembapan)]++;
    votes[tree_82(gas, suhu, kelembapan)]++;
    votes[tree_83(gas, suhu, kelembapan)]++;
    votes[tree_84(gas, suhu, kelembapan)]++;
    votes[tree_85(gas, suhu, kelembapan)]++;
    votes[tree_86(gas, suhu, kelembapan)]++;
    votes[tree_87(gas, suhu, kelembapan)]++;
    votes[tree_88(gas, suhu, kelembapan)]++;
    votes[tree_89(gas, suhu, kelembapan)]++;
    votes[tree_90(gas, suhu, kelembapan)]++;
    votes[tree_91(gas, suhu, kelembapan)]++;
    votes[tree_92(gas, suhu, kelembapan)]++;
    votes[tree_93(gas, suhu, kelembapan)]++;
    votes[tree_94(gas, suhu, kelembapan)]++;
    votes[tree_95(gas, suhu, kelembapan)]++;
    votes[tree_96(gas, suhu, kelembapan)]++;
    votes[tree_97(gas, suhu, kelembapan)]++;
    votes[tree_98(gas, suhu, kelembapan)]++;
    votes[tree_99(gas, suhu, kelembapan)]++;
    int hasil = 0;
    if (votes[1] > votes[hasil]) hasil = 1;
    if (votes[2] > votes[hasil]) hasil = 2;
    return hasil;
}

#endif // MODEL_GAS_H