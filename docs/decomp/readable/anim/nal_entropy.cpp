// Reference only, not compiled: the readable versions of functions of src/decomp/anim/nal_entropy.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// NAL_EntropyMode01: one value per 2-bit code (cdecl: reader, dst, stride, count): a clear low bit is 0 (one bit
// read), else the code minus 2 (two bits read); bits come low first from the reader's words. The count and dst arg
// slots are the game's loop counters. Returns 0
uint32_t NAL_EntropyMode01(uint32_t esp) {
    const uint32_t reader = at<uint32_t>(esp, 4);
    const uint32_t ptr = at<uint32_t>(reader, 0);
    const uint32_t shift = uint32_t(at<uint8_t>(reader, 4)) + (ptr & 3) * 8;
    uint32_t esi = ptr & ~3u;
    uint32_t eax = at<uint32_t>(esi, 0) >> (shift & 31);
    esi += 4;
    uint32_t edx = 32 - shift;
    uint32_t edi = at<uint32_t>(esi, 0);
    esi += 4;
    const uint32_t count = at<uint32_t>(esp, 0x10);
    if (count != 0) {
        at<uint32_t>(esp, 4) = count;
        do {
            uint32_t ebx = edx >= 2 ? eax : (edi << (edx & 31)) | eax;
            ebx &= 3;
            if ((ebx & 1) == 0) {
                if (edx >= 1) {
                    eax >>= 1;
                    edx -= 1;
                } else {
                    eax = edi >> ((1 - edx) & 31);
                    edi = at<uint32_t>(esi, 0);
                    esi += 4;
                    edx += 0x1F;
                }
                at<uint32_t>(at<uint32_t>(esp, 8), 0) = 0;
            } else {
                if (edx >= 2) {
                    eax >>= 2;
                    edx -= 2;
                } else {
                    eax = edi >> ((2 - edx) & 31);
                    edi = at<uint32_t>(esi, 0);
                    esi += 4;
                    edx += 0x1E;
                }
                at<uint32_t>(at<uint32_t>(esp, 8), 0) = ebx - 2;
            }
            at<uint32_t>(esp, 8) = at<uint32_t>(esp, 8) + at<uint32_t>(esp, 0xC);
            at<uint32_t>(esp, 4) = at<uint32_t>(esp, 4) - 1;
        } while (at<uint32_t>(esp, 4) != 0);
    }
    at<uint8_t>(reader, 4) = uint8_t(-uint8_t(edx)) & 7;
    at<uint32_t>(reader, 0) = ((32 - edx) >> 3) + esi - 8;
    return 0;
}

// NAL_EntropyMode00: mode 0x00, only zeros
DECOMP_FUNC(0008F440) {
    ctx.eax = decomp::NAL_EntropyZeros(decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// NAL_EntropyMode01: mode 0x01
DECOMP_FUNC(0008F460) {
    ctx.eax = decomp::NAL_EntropyMode01(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// NAL_EntropyMode3D: mode 0x3d
DECOMP_FUNC(00092F80) {
    ctx.eax = decomp::NAL_EntropyMode3D(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

NAL_ENTROPY_RAW(0008FAF0, 2, 6)    // NAL_EntropyMode05
NAL_ENTROPY_RAW(00090300, 4, 4)    // NAL_EntropyMode0C
NAL_ENTROPY_RAW(00091E30, 5, 5)    // NAL_EntropyMode2F
NAL_ENTROPY_RAW(00092390, 6, 6)    // NAL_EntropyMode33
NAL_ENTROPY_RAW(000927A0, 7, 7)    // NAL_EntropyMode36
NAL_ENTROPY_RAW(000928C0, 8, 8)    // NAL_EntropyMode37
NAL_ENTROPY_RAW(000929E0, 9, 8)    // NAL_EntropyMode38
NAL_ENTROPY_RAW(00092B00, 10, 8)   // NAL_EntropyMode39
NAL_ENTROPY_RAW(00092C20, 11, 8)   // NAL_EntropyMode3A
NAL_ENTROPY_RAW(00092D40, 16, 8)   // NAL_EntropyMode3B
NAL_ENTROPY_RAW(00092E60, 24, 8)   // NAL_EntropyMode3C

// the prefix-coded modes: their codes, low bit first
DECOMP_FUNC(0008F770) {  // NAL_EntropyMode03: 0 a run of 3; 01 a 0; x11 -1/+1
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 3, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return {0, 3, 1};
        if ((b & 2) == 0) return {0, 0, 2};
        return {int32_t(b >> 1) - 2, 0, 3};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0008F8F0) {  // NAL_EntropyMode04: 0 a run of 4; 01 a run of 2; 011 a 0; x111 -1/+1
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 4, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return {0, 4, 1};
        if ((b & 2) == 0) return {0, 2, 2};
        if ((b & 4) == 0) return {0, 0, 3};
        return {int32_t(b >> 2) - 2, 0, 4};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0008FC10) {  // NAL_EntropyMode06: 0 a 0; xx1 -2, -1, +1, +2
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 3, 4, true, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return {0, 0, 1};
        const int32_t t = int32_t(b) >> 1;
        return {(t >> 1) + t - 2, 0, 3};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0008FD10) {  // NAL_EntropyMode07: two bits c != 0 c - 2; else three bits - 2
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 3, 4, true, [](uint32_t b) -> decomp::Code {
        if ((b & 3) != 0) return {int32_t(b & 3) - 2, 0, 2};
        return {int32_t(b) - 2, 0, 3};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00090200) {  // NAL_EntropyMode0B: two bits c != 0 c - 2; else three more bits t, -5..-2 / +2..+5
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 5, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 3) != 0) return {int32_t(b & 3) - 2, 0, 2};
        const int32_t t = int32_t(b) >> 2;
        return {(t & 4) ? t - 2 : t - 5, 0, 5};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0008FDF0) {  // NAL_EntropyMode08: 0 a run of 4; 01 a run of 2; 011 a 0; xx111 -2, -1, +1, +2
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 5, 0, true, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return {0, 4, 1};
        if ((b & 2) == 0) return {0, 2, 2};
        if ((b & 4) == 0) return {0, 0, 3};
        const int32_t t = int32_t(b) >> 3;
        return {(t >> 1) + t - 2, 0, 5};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00090420) {  // NAL_EntropyMode0D: three bits c >= 3 c - 5; c = 2 then -3/+3; else two more bits, -4..-7 / +4..+7
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 5, 0x10, false, [](uint32_t b) -> decomp::Code {
        const int32_t c = int32_t(b & 7);
        if (c >= 3) return {c - 5, 0, 3};
        if (c == 2) return {(b & 8) ? 3 : -3, 0, 4};
        const int32_t t = int32_t(b) >> 3;
        return {(b & 1) ? -4 - t : t + 4, 0, 5};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00090560) {  // NAL_EntropyMode0E: two bits c != 0 c - 2; 100 then -3, -2, +2, +3; else -7..-4 / +4..+7
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 6, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 3) != 0) return {int32_t(b & 3) - 2, 0, 2};
        if ((b & 4) == 0) {
            int32_t t = (int32_t(b) >> 3) & 3;
            if ((t & 2) == 0) t -= 3;
            return {t, 0, 5};
        }
        int32_t t = int32_t(b) >> 3;
        if ((t & 4) == 0) t -= 7;
        return {t, 0, 6};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00090690) {  // NAL_EntropyMode0F: 0000 a run of 4; xxx0 -3..+3; else -7..-4 / +4..+7, doubled by bit 1
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 5, 0, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) {
            if ((b & 0x0F) == 0) return {0, 4, 4};
            return {(int32_t(b & 0x0F) >> 1) - 4, 0, 4};
        }
        const uint32_t sh = (b >> 1) & 1;
        int32_t t = int32_t(b) >> 2;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 5};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00090800) {  // NAL_EntropyMode10: two bits c != 0 c - 2; 100 -3, -2, +2, +3; else -7..-4 / +4..+7, doubled by bit 3
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 3) != 0) return {int32_t(b & 3) - 2, 0, 2};
        if ((b & 4) == 0) {
            int32_t t = (int32_t(b) >> 3) & 3;
            if ((t & 2) == 0) t -= 3;
            return {t, 0, 5};
        }
        const uint32_t sh = (b >> 3) & 1;
        int32_t t = int32_t(b) >> 4;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 7};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00090940) {  // NAL_EntropyMode11: 00 a run of 8; 10 a 0; x01 -1/+1; xx011 -3, -2, +2, +3; else as mode 10
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return (b & 2) == 0 ? decomp::Code{0, 8, 2} : decomp::Code{0, 0, 2};
        if ((b & 2) == 0) return {int32_t((b >> 1) & 2) - 1, 0, 3};
        if ((b & 4) == 0) {
            int32_t t = (int32_t(b) >> 3) & 3;
            if ((t & 2) == 0) t -= 3;
            return {t, 0, 5};
        }
        const uint32_t sh = (b >> 3) & 1;
        int32_t t = int32_t(b) >> 4;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 7};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00090B40) {  // NAL_EntropyMode12: five bits, 0 a run of 5; else -4..+3, or -7..-4 / +4..+7 shifted by 0..2
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 5, 0, false, [](uint32_t b) -> decomp::Code {
        if (b == 0) return {0, 5, 5};
        int32_t t = int32_t(b) >> 2;
        const uint32_t c = b & 3;
        if (c == 0) return {t - 4, 0, 5};
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << (c - 1)), 0, 5};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00090C70) {  // NAL_EntropyMode13: 0000 a run of 4; xxx0 -3..+3; else -7..-4 / +4..+7 shifted by 0..2
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 6, 0x10, true, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) {
            if ((b & 0x0F) == 0) return {0, 4, 4};
            return {(int32_t(b & 0x0F) >> 1) - 4, 0, 4};
        }
        if ((b & 2) == 0) {
            int32_t t = (int32_t(b) >> 2) & 7;
            if ((t & 4) == 0) t -= 7;
            return {t, 0, 5};
        }
        const uint32_t sh = ((b >> 2) & 1) + 1;
        int32_t t = int32_t(b) >> 3;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 6};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00090E20) {  // NAL_EntropyMode14: three bits c >= 3 c - 5; c = 0 then -3/+3; else -7..-4 / +4..+7 shifted by 0..2
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, true, [](uint32_t b) -> decomp::Code {
        const int32_t c = int32_t(b & 7);
        if (c >= 3) return {c - 5, 0, 3};
        if (c == 0) return {(b & 8) ? 3 : -3, 0, 4};
        uint32_t sh, bits;
        int32_t t;
        if (c == 1) {
            t = (int32_t(b) >> 3) & 7, sh = 0, bits = 6;
        } else {
            sh = ((b >> 3) & 1) + 1, t = int32_t(b) >> 4, bits = 7;
        }
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, bits};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00090FA0) {  // NAL_EntropyMode15: 00 a run of 8; 10 a 0; x01 -1/+1; xx0011 -3, -2, +2, +3; else shifted by 0..2
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return (b & 2) == 0 ? decomp::Code{0, 8, 2} : decomp::Code{0, 0, 2};
        if ((b & 2) == 0) return {int32_t((b >> 1) & 2) - 1, 0, 3};
        if ((b & 0x0C) == 0) {
            int32_t t = (int32_t(b) >> 4) & 3;
            if ((t & 2) == 0) t -= 3;
            return {t, 0, 6};
        }
        const uint32_t sh = ((b >> 2) & 3) - 1;
        int32_t t = int32_t(b) >> 4;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 7};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000911A0) {  // NAL_EntropyMode16: 0000 a run of 4; xxx0 -3..+3; else -7..-4 / +4..+7 shifted by 0..3
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 6, 0, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) {
            if ((b & 0x0F) == 0) return {0, 4, 4};
            return {(int32_t(b & 0x0F) >> 1) - 4, 0, 4};
        }
        const uint32_t sh = (b >> 1) & 3;
        int32_t t = int32_t(b) >> 3;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 6};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000914D0) {  // NAL_EntropyMode18: 00000 a run of 5; xxxx0 -7..+7; else -7..-4 / +4..+7 shifted by 1..4
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 6, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) {
            if ((b & 0x1F) == 0) return {0, 5, 5};
            return {(int32_t(b & 0x1F) >> 1) - 8, 0, 5};
        }
        const uint32_t sh = ((b >> 1) & 3) + 1;
        int32_t t = int32_t(b) >> 3;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 6};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00092280) {  // NAL_EntropyMode32: two bits c != 0 c - 2; else five more bits, -17..-2 / +2..+17
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, true, [](uint32_t b) -> decomp::Code {
        if ((b & 3) != 0) return {int32_t(b & 3) - 2, 0, 2};
        const int32_t t = int32_t(b) >> 2;
        return {(t & 0x10) ? t - 14 : t - 17, 0, 7};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00092660) {  // NAL_EntropyMode35: three bits c >= 3 c - 5; c = 2 then -3/+3; else five more bits, -35..-4 / +4..+35
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 8, 0x10, false, [](uint32_t b) -> decomp::Code {
        const int32_t c = int32_t(b & 7);
        if (c >= 3) return {c - 5, 0, 3};
        if ((b & 2) != 0) return {(b & 8) ? 3 : -3, 0, 4};
        const int32_t t = int32_t(b) >> 3;
        return {(b & 1) ? t + 4 : -4 - t, 0, 8};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000917D0) {  // NAL_EntropyMode1A: bit 0 clear, five bits: 0 a run of 5, else -8..+7; set, a shift and three bits, -7..-4 / +4..+7
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) {
            if ((b & 0x1F) == 0) return {0, 5, 5};
            return {(int32_t(b & 0x1F) >> 1) - 8, 0, 5};
        }
        const uint32_t sh = ((b >> 1) & 7) + 1;
        int32_t t = int32_t(b) >> 4;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 7};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00091CC0) {  // NAL_EntropyMode1D: five bits c: 2 a zero; 0/1 two more bits, -4..-1 / +1..+4; else a shift c - 3 and three bits
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 8, 0x10, false, [](uint32_t b) -> decomp::Code {
        const uint32_t c = b & 0x1F;
        if (c == 2) return {0, 0, 5};
        if (c < 2) {
            const int32_t t = int32_t((b >> 5) & 3);
            return {(b & 1) ? t + 1 : -1 - t, 0, 7};
        }
        int32_t t = int32_t(b) >> 5;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << (c - 3)), 0, 8};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00091F50) {  // NAL_EntropyMode30: 0 a run of 4; 01 a zero; 11 five more bits, -16..-1 / +1..+16
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return {0, 4, 1};
        if ((b & 2) == 0) return {0, 0, 2};
        const int32_t s = int32_t(b) >> 2;
        return {(s >> 4) + s - 0x10, 0, 7};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00091640) {  // NAL_EntropyMode19: three bits c < 2, five bits: 0 a run of 5, else +-(0..3); else a shift c - 2 and three bits
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 6, 0x10, false, [](uint32_t b) -> decomp::Code {
        const uint32_t c = b & 7;
        if (c < 2) {
            const int32_t v = int32_t(b & 0x1F);
            if (v == 0) return {0, 5, 5};
            return {(v & 1) ? v >> 3 : -(v >> 3), 0, 5};
        }
        int32_t t = int32_t(b) >> 3;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << (c - 2)), 0, 6};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000920D0) {  // NAL_EntropyMode31: 00 a run of 8; 10 a zero; 01 -1/+1; 11 five more bits, -17..-2 / +2..+17
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return (b & 2) ? decomp::Code{0, 0, 2} : decomp::Code{0, 8, 2};
        if ((b & 2) == 0) return {int32_t((b >> 1) & 2) - 1, 0, 3};
        const int32_t t = int32_t(b) >> 2;
        return {(t & 0x10) ? t - 14 : t - 17, 0, 7};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000924B0) {  // NAL_EntropyMode34: 00 a run of 8; 10 a zero; 01 -1/+1; 11 six more bits, -33..-2 / +2..+33
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 8, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return (b & 2) ? decomp::Code{0, 0, 2} : decomp::Code{0, 8, 2};
        if ((b & 2) == 0) return {int32_t((b >> 1) & 2) - 1, 0, 3};
        const int32_t t = int32_t(b) >> 2;
        return {(t & 0x20) ? t - 30 : t - 33, 0, 8};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00091310) {  // NAL_EntropyMode17: 0 four more bits, 0 a run of 5, else -8..+7; 01 three bits shifted 1; 11 three bits shifted 2 or 3
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 6, 0x10, true, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) {
            if ((b & 0x1F) == 0) return {0, 5, 5};
            return {(int32_t(b & 0x1F) >> 1) - 8, 0, 5};
        }
        uint32_t sh = 1, bits = 5;
        int32_t t = int32_t((b >> 2) & 7);
        if ((b & 2) != 0) {
            sh = ((b >> 2) & 1) + 2;
            t = int32_t(b) >> 3;
            bits = 6;
        }
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, bits};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00091940) {  // NAL_EntropyMode1B: three bits c < 2 as mode 19; 2..6 three bits shifted c - 2; 7 a shift 5..12 and three bits
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 9, 0x10, true, [](uint32_t b) -> decomp::Code {
        const uint32_t c = b & 7;
        if (c < 2) {
            const int32_t v = int32_t(b & 0x1F);
            if (v == 0) return {0, 5, 5};
            return {(v & 1) ? v >> 3 : -(v >> 3), 0, 5};
        }
        uint32_t sh = c - 2, bits = 6;
        int32_t t = int32_t((b >> 3) & 7);
        if (c == 7) {
            sh = ((b >> 3) & 7) + 5;
            t = int32_t(b) >> 6;
            bits = 9;
        }
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, bits};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00091B00) {  // NAL_EntropyMode1C: as mode 1B, with a four-bit shift 5..20 after 7
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 10, 0x10, true, [](uint32_t b) -> decomp::Code {
        const uint32_t c = b & 7;
        if (c < 2) {
            const int32_t v = int32_t(b & 0x1F);
            if (v == 0) return {0, 5, 5};
            return {(v & 1) ? v >> 3 : -(v >> 3), 0, 5};
        }
        uint32_t sh = c - 2, bits = 6;
        int32_t t = int32_t((b >> 3) & 7);
        if (c == 7) {
            sh = ((b >> 3) & 0x0F) + 5;
            t = int32_t(b) >> 7;
            bits = 10;
        }
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, bits};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0008F560) {  // NAL_EntropyMode02: 0 a run of 7; 01 a run of 2; 011 a zero; 111 then one bit, -1/+1
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 4, 0, true, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return {0, 7, 1};
        if ((b & 2) == 0) return {0, 2, 2};
        if ((b & 4) == 0) return {0, 0, 3};
        return {int32_t(b >> 2) - 2, 0, 4};
    });
    decomp::ReturnCdecl(ctx);
}
