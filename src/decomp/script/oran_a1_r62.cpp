// script / ORAN mission section, agent 1 round 62: oran level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// LevelScript_oran_AnimHandles_oran_halftrack_passenger2 (00467E20): (key in ecx, out* in eax, value in edx) the oran_halftrack_passenger2 anim handle table: by the hashed anim name a static handle word read into *out, or set from edx when out is 0
void LevelScript_oran_AnimHandles_oran_halftrack_passenger2(X86Context& c) {
    if (c.ecx <= 0x59C9F2C1u) {  // 00467E26 jnbe 0x00467F50
        if (c.ecx != 0x59C9F2C1u) {  // 00467E2C jz 0x00467F35
            if (c.ecx <= 0x27CB7029u) {  // 00467E38 jnbe 0x00467EC8
                if (c.ecx != 0x27CB7029u) {  // 00467E3E jz 0x00467EAD
                    if (c.ecx != 0xEE398E4u) {  // 00467E46 jz 0x00467E92
                        if (c.ecx != 0xFAAD04Au) {  // 00467E4E jz 0x00467E77
                            if (c.ecx != 0x27CB0829u) goto loc_00467FFE;  // 00467E56 jnz 0x00467FFE
                            if (c.eax != 0) {  // 00467E5E jz 0x00467E6E
                                c.ecx = R32(0x8C631Cu);  // 00467E60 mov ecx, [0x008C631C]
                                W32(c.eax, c.ecx);  // 00467E66 mov [eax], ecx
                                c.eax = R32(0x8C631Cu);  // 00467E68 mov eax, [0x008C631C]
                                return Ret(c);  // 00467E6D ret
                            }
                            W32(0x8C631Cu, c.edx);  // 00467E6E mov [0x008C631C], edx
                            c.eax = c.edx;  // 00467E74 mov eax, edx
                            return Ret(c);  // 00467E76 ret
                        }
                        if (c.eax != 0) {  // 00467E79 jz 0x00467E89
                            c.edx = R32(0x8C62E0u);  // 00467E7B mov edx, [0x008C62E0]
                            W32(c.eax, c.edx);  // 00467E81 mov [eax], edx
                            c.eax = R32(0x8C62E0u);  // 00467E83 mov eax, [0x008C62E0]
                            return Ret(c);  // 00467E88 ret
                        }
                        W32(0x8C62E0u, c.edx);  // 00467E89 mov [0x008C62E0], edx
                        c.eax = c.edx;  // 00467E8F mov eax, edx
                        return Ret(c);  // 00467E91 ret
                    }
                    if (c.eax != 0) {  // 00467E94 jz 0x00467EA4
                        c.ecx = R32(0x8C62B0u);  // 00467E96 mov ecx, [0x008C62B0]
                        W32(c.eax, c.ecx);  // 00467E9C mov [eax], ecx
                        c.eax = R32(0x8C62B0u);  // 00467E9E mov eax, [0x008C62B0]
                        return Ret(c);  // 00467EA3 ret
                    }
                    W32(0x8C62B0u, c.edx);  // 00467EA4 mov [0x008C62B0], edx
                    c.eax = c.edx;  // 00467EAA mov eax, edx
                    return Ret(c);  // 00467EAC ret
                }
                if (c.eax != 0) {  // 00467EAF jz 0x00467EBF
                    c.edx = R32(0x8C6340u);  // 00467EB1 mov edx, [0x008C6340]
                    W32(c.eax, c.edx);  // 00467EB7 mov [eax], edx
                    c.eax = R32(0x8C6340u);  // 00467EB9 mov eax, [0x008C6340]
                    return Ret(c);  // 00467EBE ret
                }
                W32(0x8C6340u, c.edx);  // 00467EBF mov [0x008C6340], edx
                c.eax = c.edx;  // 00467EC5 mov eax, edx
                return Ret(c);  // 00467EC7 ret
            }
            if (c.ecx != 0x344FF5EAu) {  // 00467ECE jz 0x00467F1A
                if (c.ecx != 0x58110BACu) {  // 00467ED6 jz 0x00467EFF
                    if (c.ecx != 0x59B93D59u) goto loc_00467FFE;  // 00467EDE jnz 0x00467FFE
                    if (c.eax != 0) {  // 00467EE6 jz 0x00467EF6
                        c.ecx = R32(0x8C62F8u);  // 00467EE8 mov ecx, [0x008C62F8]
                        W32(c.eax, c.ecx);  // 00467EEE mov [eax], ecx
                        c.eax = R32(0x8C62F8u);  // 00467EF0 mov eax, [0x008C62F8]
                        return Ret(c);  // 00467EF5 ret
                    }
                    W32(0x8C62F8u, c.edx);  // 00467EF6 mov [0x008C62F8], edx
                    c.eax = c.edx;  // 00467EFC mov eax, edx
                    return Ret(c);  // 00467EFE ret
                }
                if (c.eax != 0) {  // 00467F01 jz 0x00467F11
                    c.edx = R32(0x8C62BCu);  // 00467F03 mov edx, [0x008C62BC]
                    W32(c.eax, c.edx);  // 00467F09 mov [eax], edx
                    c.eax = R32(0x8C62BCu);  // 00467F0B mov eax, [0x008C62BC]
                    return Ret(c);  // 00467F10 ret
                }
                W32(0x8C62BCu, c.edx);  // 00467F11 mov [0x008C62BC], edx
                c.eax = c.edx;  // 00467F17 mov eax, edx
                return Ret(c);  // 00467F19 ret
            }
            if (c.eax != 0) {  // 00467F1C jz 0x00467F2C
                c.ecx = R32(0x8C62D4u);  // 00467F1E mov ecx, [0x008C62D4]
                W32(c.eax, c.ecx);  // 00467F24 mov [eax], ecx
                c.eax = R32(0x8C62D4u);  // 00467F26 mov eax, [0x008C62D4]
                return Ret(c);  // 00467F2B ret
            }
            W32(0x8C62D4u, c.edx);  // 00467F2C mov [0x008C62D4], edx
            c.eax = c.edx;  // 00467F32 mov eax, edx
            return Ret(c);  // 00467F34 ret
        }
        if (c.eax != 0) {  // 00467F37 jz 0x00467F47
            c.edx = R32(0x8C6310u);  // 00467F39 mov edx, [0x008C6310]
            W32(c.eax, c.edx);  // 00467F3F mov [eax], edx
            c.eax = R32(0x8C6310u);  // 00467F41 mov eax, [0x008C6310]
            return Ret(c);  // 00467F46 ret
        }
        W32(0x8C6310u, c.edx);  // 00467F47 mov [0x008C6310], edx
        c.eax = c.edx;  // 00467F4D mov eax, edx
        return Ret(c);  // 00467F4F ret
    }
    if (c.ecx <= 0xB77437BFu) {  // 00467F56 jnbe 0x00467FE6
        if (c.ecx != 0xB77437BFu) {  // 00467F5C jz 0x00467FCB
            if (c.ecx != 0x59C9F2DFu) {  // 00467F64 jz 0x00467FB0
                if (c.ecx != 0x6ACDC82Bu) {  // 00467F6C jz 0x00467F95
                    if (c.ecx != 0xA63405C6u) goto loc_00467FFE;  // 00467F74 jnz 0x00467FFE
                    if (c.eax != 0) {  // 00467F7C jz 0x00467F8C
                        c.ecx = R32(0x8C62C8u);  // 00467F7E mov ecx, [0x008C62C8]
                        W32(c.eax, c.ecx);  // 00467F84 mov [eax], ecx
                        c.eax = R32(0x8C62C8u);  // 00467F86 mov eax, [0x008C62C8]
                        return Ret(c);  // 00467F8B ret
                    }
                    W32(0x8C62C8u, c.edx);  // 00467F8C mov [0x008C62C8], edx
                    c.eax = c.edx;  // 00467F92 mov eax, edx
                    return Ret(c);  // 00467F94 ret
                }
                if (c.eax != 0) {  // 00467F97 jz 0x00467FA7
                    c.edx = R32(0x8C6304u);  // 00467F99 mov edx, [0x008C6304]
                    W32(c.eax, c.edx);  // 00467F9F mov [eax], edx
                    c.eax = R32(0x8C6304u);  // 00467FA1 mov eax, [0x008C6304]
                    return Ret(c);  // 00467FA6 ret
                }
                W32(0x8C6304u, c.edx);  // 00467FA7 mov [0x008C6304], edx
                c.eax = c.edx;  // 00467FAD mov eax, edx
                return Ret(c);  // 00467FAF ret
            }
            if (c.eax != 0) {  // 00467FB2 jz 0x00467FC2
                c.ecx = R32(0x8C6334u);  // 00467FB4 mov ecx, [0x008C6334]
                W32(c.eax, c.ecx);  // 00467FBA mov [eax], ecx
                c.eax = R32(0x8C6334u);  // 00467FBC mov eax, [0x008C6334]
                return Ret(c);  // 00467FC1 ret
            }
            W32(0x8C6334u, c.edx);  // 00467FC2 mov [0x008C6334], edx
            c.eax = c.edx;  // 00467FC8 mov eax, edx
            return Ret(c);  // 00467FCA ret
        }
        if (c.eax != 0) {  // 00467FCD jz 0x00467FDD
            c.edx = R32(0x8C62A4u);  // 00467FCF mov edx, [0x008C62A4]
            W32(c.eax, c.edx);  // 00467FD5 mov [eax], edx
            c.eax = R32(0x8C62A4u);  // 00467FD7 mov eax, [0x008C62A4]
            return Ret(c);  // 00467FDC ret
        }
        W32(0x8C62A4u, c.edx);  // 00467FDD mov [0x008C62A4], edx
        c.eax = c.edx;  // 00467FE3 mov eax, edx
        return Ret(c);  // 00467FE5 ret
    }
    if (c.ecx == 0xF55A0923u) goto loc_00468037;  // 00467FEC jz 0x00468037
    if (c.ecx == 0xF9611E30u) goto loc_0046801C;  // 00467FF4 jz 0x0046801C
    if (c.ecx == 0xF96E1E30u) goto loc_00468001;  // 00467FFC jz 0x00468001
loc_00467FFE:
    c.eax = 0u;  // 00467FFE xor eax, eax
    return Ret(c);  // 00468000 ret
loc_00468001:
    if (c.eax != 0) {  // 00468003 jz 0x00468013
        c.ecx = R32(0x8C634Cu);  // 00468005 mov ecx, [0x008C634C]
        W32(c.eax, c.ecx);  // 0046800B mov [eax], ecx
        c.eax = R32(0x8C634Cu);  // 0046800D mov eax, [0x008C634C]
        return Ret(c);  // 00468012 ret
    }
    W32(0x8C634Cu, c.edx);  // 00468013 mov [0x008C634C], edx
    c.eax = c.edx;  // 00468019 mov eax, edx
    return Ret(c);  // 0046801B ret
loc_0046801C:
    if (c.eax != 0) {  // 0046801E jz 0x0046802E
        c.edx = R32(0x8C6328u);  // 00468020 mov edx, [0x008C6328]
        W32(c.eax, c.edx);  // 00468026 mov [eax], edx
        c.eax = R32(0x8C6328u);  // 00468028 mov eax, [0x008C6328]
        return Ret(c);  // 0046802D ret
    }
    W32(0x8C6328u, c.edx);  // 0046802E mov [0x008C6328], edx
    c.eax = c.edx;  // 00468034 mov eax, edx
    return Ret(c);  // 00468036 ret
loc_00468037:
    if (c.eax != 0) {  // 00468039 jz 0x00468049
        c.ecx = R32(0x8C62ECu);  // 0046803B mov ecx, [0x008C62EC]
        W32(c.eax, c.ecx);  // 00468041 mov [eax], ecx
        c.eax = R32(0x8C62ECu);  // 00468043 mov eax, [0x008C62EC]
        return Ret(c);  // 00468048 ret
    }
    W32(0x8C62ECu, c.edx);  // 00468049 mov [0x008C62EC], edx
    c.eax = c.edx;  // 0046804F mov eax, edx
    return Ret(c);  // 00468051 ret
}

// LevelScript_oran_AnimHandles_oran_halftrack_passenger4 (00468060): (key in ecx, out* in eax, value in edx) the oran_halftrack_passenger4 anim handle table: by the hashed anim name a static handle word read into *out, or set from edx when out is 0
void LevelScript_oran_AnimHandles_oran_halftrack_passenger4(X86Context& c) {
    if (c.ecx <= 0xB315D390u) {  // 00468066 jnbe 0x004681BD
        if (c.ecx != 0xB315D390u) {  // 0046806C jz 0x004681A2
            if (c.ecx <= 0x544FF5EAu) {  // 00468078 jnbe 0x00468135
                if (c.ecx != 0x544FF5EAu) {  // 0046807E jz 0x0046811A
                    if (c.ecx <= 0x2DC3AE4Bu) {  // 0046808A jnbe 0x004680F3
                        if (c.ecx != 0x2DC3AE4Bu) {  // 0046808C jz 0x004680D8
                            if (c.ecx != 0xEE358E4u) {  // 00468094 jz 0x004680BD
                                if (c.ecx != 0x2C23AE4Bu) goto loc_00468294;  // 0046809C jnz 0x00468294
                                if (c.eax != 0) {  // 004680A4 jz 0x004680B4
                                    c.ecx = R32(0x8C63F4u);  // 004680A6 mov ecx, [0x008C63F4]
                                    W32(c.eax, c.ecx);  // 004680AC mov [eax], ecx
                                    c.eax = R32(0x8C63F4u);  // 004680AE mov eax, [0x008C63F4]
                                    return Ret(c);  // 004680B3 ret
                                }
                                W32(0x8C63F4u, c.edx);  // 004680B4 mov [0x008C63F4], edx
                                c.eax = c.edx;  // 004680BA mov eax, edx
                                return Ret(c);  // 004680BC ret
                            }
                            if (c.eax != 0) {  // 004680BF jz 0x004680CF
                                c.edx = R32(0x8C6364u);  // 004680C1 mov edx, [0x008C6364]
                                W32(c.eax, c.edx);  // 004680C7 mov [eax], edx
                                c.eax = R32(0x8C6364u);  // 004680C9 mov eax, [0x008C6364]
                                return Ret(c);  // 004680CE ret
                            }
                            W32(0x8C6364u, c.edx);  // 004680CF mov [0x008C6364], edx
                            c.eax = c.edx;  // 004680D5 mov eax, edx
                            return Ret(c);  // 004680D7 ret
                        }
                        if (c.eax != 0) {  // 004680DA jz 0x004680EA
                            c.ecx = R32(0x8C6418u);  // 004680DC mov ecx, [0x008C6418]
                            W32(c.eax, c.ecx);  // 004680E2 mov [eax], ecx
                            c.eax = R32(0x8C6418u);  // 004680E4 mov eax, [0x008C6418]
                            return Ret(c);  // 004680E9 ret
                        }
                        W32(0x8C6418u, c.edx);  // 004680EA mov [0x008C6418], edx
                        c.eax = c.edx;  // 004680F0 mov eax, edx
                        return Ret(c);  // 004680F2 ret
                    }
                    if (c.ecx != 0x3E05FBCBu) goto loc_00468294;  // 004680F9 jnz 0x00468294
                    if (c.eax != 0) {  // 00468101 jz 0x00468111
                        c.edx = R32(0x8C63D0u);  // 00468103 mov edx, [0x008C63D0]
                        W32(c.eax, c.edx);  // 00468109 mov [eax], edx
                        c.eax = R32(0x8C63D0u);  // 0046810B mov eax, [0x008C63D0]
                        return Ret(c);  // 00468110 ret
                    }
                    W32(0x8C63D0u, c.edx);  // 00468111 mov [0x008C63D0], edx
                    c.eax = c.edx;  // 00468117 mov eax, edx
                    return Ret(c);  // 00468119 ret
                }
                if (c.eax != 0) {  // 0046811C jz 0x0046812C
                    c.ecx = R32(0x8C6388u);  // 0046811E mov ecx, [0x008C6388]
                    W32(c.eax, c.ecx);  // 00468124 mov [eax], ecx
                    c.eax = R32(0x8C6388u);  // 00468126 mov eax, [0x008C6388]
                    return Ret(c);  // 0046812B ret
                }
                W32(0x8C6388u, c.edx);  // 0046812C mov [0x008C6388], edx
                c.eax = c.edx;  // 00468132 mov eax, edx
                return Ret(c);  // 00468134 ret
            }
            if (c.ecx != 0x66CDC82Bu) {  // 0046813B jz 0x00468187
                if (c.ecx != 0x6FAAD04Au) {  // 00468143 jz 0x0046816C
                    if (c.ecx != 0xA63403C6u) goto loc_00468294;  // 0046814B jnz 0x00468294
                    if (c.eax != 0) {  // 00468153 jz 0x00468163
                        c.edx = R32(0x8C637Cu);  // 00468155 mov edx, [0x008C637C]
                        W32(c.eax, c.edx);  // 0046815B mov [eax], edx
                        c.eax = R32(0x8C637Cu);  // 0046815D mov eax, [0x008C637C]
                        return Ret(c);  // 00468162 ret
                    }
                    W32(0x8C637Cu, c.edx);  // 00468163 mov [0x008C637C], edx
                    c.eax = c.edx;  // 00468169 mov eax, edx
                    return Ret(c);  // 0046816B ret
                }
                if (c.eax != 0) {  // 0046816E jz 0x0046817E
                    c.ecx = R32(0x8C6394u);  // 00468170 mov ecx, [0x008C6394]
                    W32(c.eax, c.ecx);  // 00468176 mov [eax], ecx
                    c.eax = R32(0x8C6394u);  // 00468178 mov eax, [0x008C6394]
                    return Ret(c);  // 0046817D ret
                }
                W32(0x8C6394u, c.edx);  // 0046817E mov [0x008C6394], edx
                c.eax = c.edx;  // 00468184 mov eax, edx
                return Ret(c);  // 00468186 ret
            }
            if (c.eax != 0) {  // 00468189 jz 0x00468199
                c.edx = R32(0x8C63B8u);  // 0046818B mov edx, [0x008C63B8]
                W32(c.eax, c.edx);  // 00468191 mov [eax], edx
                c.eax = R32(0x8C63B8u);  // 00468193 mov eax, [0x008C63B8]
                return Ret(c);  // 00468198 ret
            }
            W32(0x8C63B8u, c.edx);  // 00468199 mov [0x008C63B8], edx
            c.eax = c.edx;  // 0046819F mov eax, edx
            return Ret(c);  // 004681A1 ret
        }
        if (c.eax != 0) {  // 004681A4 jz 0x004681B4
            c.ecx = R32(0x8C63C4u);  // 004681A6 mov ecx, [0x008C63C4]
            W32(c.eax, c.ecx);  // 004681AC mov [eax], ecx
            c.eax = R32(0x8C63C4u);  // 004681AE mov eax, [0x008C63C4]
            return Ret(c);  // 004681B3 ret
        }
        W32(0x8C63C4u, c.edx);  // 004681B4 mov [0x008C63C4], edx
        c.eax = c.edx;  // 004681BA mov eax, edx
        return Ret(c);  // 004681BC ret
    }
    if (c.ecx <= 0xD9C9F2DEu) {  // 004681C3 jnbe 0x0046827C
        if (c.ecx != 0xD9C9F2DEu) {  // 004681C9 jz 0x00468261
            if (c.ecx <= 0xD9B93D58u) {  // 004681D5 jnbe 0x0046823E
                if (c.ecx != 0xD9B93D58u) {  // 004681D7 jz 0x00468223
                    if (c.ecx != 0xB47437BFu) {  // 004681DF jz 0x00468208
                        if (c.ecx != 0xD8110BADu) goto loc_00468294;  // 004681E7 jnz 0x00468294
                        if (c.eax != 0) {  // 004681EF jz 0x004681FF
                            c.edx = R32(0x8C6370u);  // 004681F1 mov edx, [0x008C6370]
                            W32(c.eax, c.edx);  // 004681F7 mov [eax], edx
                            c.eax = R32(0x8C6370u);  // 004681F9 mov eax, [0x008C6370]
                            return Ret(c);  // 004681FE ret
                        }
                        W32(0x8C6370u, c.edx);  // 004681FF mov [0x008C6370], edx
                        c.eax = c.edx;  // 00468205 mov eax, edx
                        return Ret(c);  // 00468207 ret
                    }
                    if (c.eax != 0) {  // 0046820A jz 0x0046821A
                        c.ecx = R32(0x8C6358u);  // 0046820C mov ecx, [0x008C6358]
                        W32(c.eax, c.ecx);  // 00468212 mov [eax], ecx
                        c.eax = R32(0x8C6358u);  // 00468214 mov eax, [0x008C6358]
                        return Ret(c);  // 00468219 ret
                    }
                    W32(0x8C6358u, c.edx);  // 0046821A mov [0x008C6358], edx
                    c.eax = c.edx;  // 00468220 mov eax, edx
                    return Ret(c);  // 00468222 ret
                }
                if (c.eax != 0) {  // 00468225 jz 0x00468235
                    c.edx = R32(0x8C63ACu);  // 00468227 mov edx, [0x008C63AC]
                    W32(c.eax, c.edx);  // 0046822D mov [eax], edx
                    c.eax = R32(0x8C63ACu);  // 0046822F mov eax, [0x008C63AC]
                    return Ret(c);  // 00468234 ret
                }
                W32(0x8C63ACu, c.edx);  // 00468235 mov [0x008C63AC], edx
                c.eax = c.edx;  // 0046823B mov eax, edx
                return Ret(c);  // 0046823D ret
            }
            if (c.ecx != 0xD9C9F2C0u) goto loc_00468294;  // 00468244 jnz 0x00468294
            if (c.eax != 0) {  // 00468248 jz 0x00468258
                c.ecx = R32(0x8C63DCu);  // 0046824A mov ecx, [0x008C63DC]
                W32(c.eax, c.ecx);  // 00468250 mov [eax], ecx
                c.eax = R32(0x8C63DCu);  // 00468252 mov eax, [0x008C63DC]
                return Ret(c);  // 00468257 ret
            }
            W32(0x8C63DCu, c.edx);  // 00468258 mov [0x008C63DC], edx
            c.eax = c.edx;  // 0046825E mov eax, edx
            return Ret(c);  // 00468260 ret
        }
        if (c.eax != 0) {  // 00468263 jz 0x00468273
            c.edx = R32(0x8C6400u);  // 00468265 mov edx, [0x008C6400]
            W32(c.eax, c.edx);  // 0046826B mov [eax], edx
            c.eax = R32(0x8C6400u);  // 0046826D mov eax, [0x008C6400]
            return Ret(c);  // 00468272 ret
        }
        W32(0x8C6400u, c.edx);  // 00468273 mov [0x008C6400], edx
        c.eax = c.edx;  // 00468279 mov eax, edx
        return Ret(c);  // 0046827B ret
    }
    if (c.ecx == 0xF55A092Fu) goto loc_004682CD;  // 00468282 jz 0x004682CD
    if (c.ecx == 0xF9611DAAu) goto loc_004682B2;  // 0046828A jz 0x004682B2
    if (c.ecx == 0xF96E1DAAu) goto loc_00468297;  // 00468292 jz 0x00468297
loc_00468294:
    c.eax = 0u;  // 00468294 xor eax, eax
    return Ret(c);  // 00468296 ret
loc_00468297:
    if (c.eax != 0) {  // 00468299 jz 0x004682A9
        c.ecx = R32(0x8C640Cu);  // 0046829B mov ecx, [0x008C640C]
        W32(c.eax, c.ecx);  // 004682A1 mov [eax], ecx
        c.eax = R32(0x8C640Cu);  // 004682A3 mov eax, [0x008C640C]
        return Ret(c);  // 004682A8 ret
    }
    W32(0x8C640Cu, c.edx);  // 004682A9 mov [0x008C640C], edx
    c.eax = c.edx;  // 004682AF mov eax, edx
    return Ret(c);  // 004682B1 ret
loc_004682B2:
    if (c.eax != 0) {  // 004682B4 jz 0x004682C4
        c.edx = R32(0x8C63E8u);  // 004682B6 mov edx, [0x008C63E8]
        W32(c.eax, c.edx);  // 004682BC mov [eax], edx
        c.eax = R32(0x8C63E8u);  // 004682BE mov eax, [0x008C63E8]
        return Ret(c);  // 004682C3 ret
    }
    W32(0x8C63E8u, c.edx);  // 004682C4 mov [0x008C63E8], edx
    c.eax = c.edx;  // 004682CA mov eax, edx
    return Ret(c);  // 004682CC ret
loc_004682CD:
    if (c.eax != 0) {  // 004682CF jz 0x004682DF
        c.ecx = R32(0x8C63A0u);  // 004682D1 mov ecx, [0x008C63A0]
        W32(c.eax, c.ecx);  // 004682D7 mov [eax], ecx
        c.eax = R32(0x8C63A0u);  // 004682D9 mov eax, [0x008C63A0]
        return Ret(c);  // 004682DE ret
    }
    W32(0x8C63A0u, c.edx);  // 004682DF mov [0x008C63A0], edx
    c.eax = c.edx;  // 004682E5 mov eax, edx
    return Ret(c);  // 004682E7 ret
}

// BroLvl_oran_GetFlakGuns (0046AD40): the flak guns flak_gun_0 and flak_gun_1 found and each linked to its flakvierling_0 / flakvierling_1 target; the texts flak_gun_0, targetname, flakvierling_0, flak_gun_1, flakvierling_1; calls ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2B48, Mission_Call157E60; the script interface's 0x9221C4, 0x9221CC, 0x922B20; an SEH frame
void BroLvl_oran_GetFlakGuns(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046AD40 push 0xFFFFFFFF
    Push(c, 0x33F4D3u);  // 0046AD42 push 0x33F4D3
    c.eax = R32(c.fs_base);  // 0046AD47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046AD4D push eax
    W32(c.fs_base, c.esp);  // 0046AD4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0046AD55 sub esp, 0x34
    Push(c, c.esi);  // 0046AD58 push esi
    Push(c, c.edi);  // 0046AD59 push edi
    Push(c, 0x7F90DCu);  // 0046AD5A push 0x7F90DC
    c.ecx = c.esp + 0x10u;  // 0046AD5F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046AD68);  // 0046AD63 call 0x0011EB50
    Push(c, 0x0u);  // 0046AD68 push 0x00
    Push(c, 0x0u);  // 0046AD6A push 0x00
    Push(c, 0x0u);  // 0046AD6C push 0x00
    c.eax = c.esp + 0x18u;  // 0046AD6E lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0046AD72 push 0xD786B4C
    Push(c, c.eax);  // 0046AD77 push eax
    W32(c.esp + 0x58u, 0x0u);  // 0046AD78 mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x9221C4u), 0x0046AD86);  // 0046AD80 call [0x009221C4]
    c.esi = c.eax;  // 0046AD86 mov esi, eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 0046AD88 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0046AD8B add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046AD8E lea ecx, [esp+0x0C]
    W32(c.esp + 0x8u, c.esi);  // 0046AD92 mov [esp+0x08], esi
    W32(c.esp + 0x44u, c.edi);  // 0046AD96 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0046AD9F);  // 0046AD9A call 0x0011D640
    Push(c, 0x82DDA8u);  // 0046AD9F push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0046ADA4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046ADAD);  // 0046ADA8 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0046ADAD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0046ADB1 push ecx
    c.ecx = c.esp + 0xCu;  // 0046ADB2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, 0x1u);  // 0046ADB6 mov dword ptr [esp+0x48], 0x01
    CallAt(c, 0x00119E50, 0x0046ADC3);  // 0046ADBE call 0x00119E50
    Push(c, 0x0u);  // 0046ADC3 push 0x00
    Push(c, 0x0u);  // 0046ADC5 push 0x00
    c.edx = c.esp + 0x14u;  // 0046ADC7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0046ADCB push edx
    Push(c, c.eax);  // 0046ADCC push eax
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0046ADCD mov byte ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221CCu), 0x0046ADD8);  // 0046ADD2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0046ADD8 add esp, 0x10
    if (c.eax == c.edi) {  // 0046ADDD jnz 0x0046ADE1
        c.eax = 0u;  // 0046ADDF xor eax, eax
    }
    Push(c, c.eax);  // 0046ADE1 push eax
    c.eax = c.esp + 0x28u;  // 0046ADE2 lea eax, [esp+0x28]
    Push(c, c.esi);  // 0046ADE6 push esi
    Push(c, c.eax);  // 0046ADE7 push eax
    CallAt(c, R32(0x922B20u), 0x0046ADEE);  // 0046ADE8 call [0x00922B20]
    c.edx = R32(c.eax);  // 0046ADEE mov edx, [eax]
    Push(c, c.ecx);  // 0046ADF0 push ecx
    c.ecx = c.esp;  // 0046ADF1 mov ecx, esp
    W32(c.ecx, c.edx);  // 0046ADF3 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0046ADF5 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0046ADF8 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0046ADFB mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 0046ADFE mov [ecx+0x08], eax
    c.ecx = R32(0x921D04u);  // 0046AE01 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x954u);  // 0046AE07 mov edx, [ecx+0x954]
    Push(c, c.edx);  // 0046AE0D push edx
    Push(c, c.ecx);  // 0046AE0E push ecx
    c.ecx = c.esp;  // 0046AE0F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0046AE11 mov [esp+0x20], esp
    Push(c, 0x7F90CCu);  // 0046AE15 push 0x7F90CC
    CallAt(c, 0x0011EB50, 0x0046AE1F);  // 0046AE1A call 0x0011EB50
    c.eax = c.esp + 0x34u;  // 0046AE1F lea eax, [esp+0x34]
    Push(c, c.eax);  // 0046AE23 push eax
    CallAt(c, 0x00159D50, 0x0046AE29);  // 0046AE24 call 0x00159D50
    c.esp = c.esp + 0x1Cu;  // 0046AE29 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0046AE2C lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0046AE30 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D640, 0x0046AE3A);  // 0046AE35 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0046AE3A lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, c.edi);  // 0046AE3E mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0046AE47);  // 0046AE42 call 0x0011D640
    Push(c, 0x7F90C0u);  // 0046AE47 push 0x7F90C0
    c.ecx = c.esp + 0x10u;  // 0046AE4C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046AE55);  // 0046AE50 call 0x0011EB50
    Push(c, 0x0u);  // 0046AE55 push 0x00
    Push(c, 0x0u);  // 0046AE57 push 0x00
    Push(c, 0x0u);  // 0046AE59 push 0x00
    c.ecx = c.esp + 0x18u;  // 0046AE5B lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0046AE5F push 0xD786B4C
    Push(c, c.ecx);  // 0046AE64 push ecx
    W32(c.esp + 0x58u, 0x3u);  // 0046AE65 mov dword ptr [esp+0x58], 0x03
    CallAt(c, R32(0x9221C4u), 0x0046AE73);  // 0046AE6D call [0x009221C4]
    c.esi = c.eax;  // 0046AE73 mov esi, eax
    c.esp = c.esp + 0x14u;  // 0046AE75 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0046AE78 lea ecx, [esp+0x0C]
    W32(c.esp + 0x8u, c.esi);  // 0046AE7C mov [esp+0x08], esi
    W32(c.esp + 0x44u, c.edi);  // 0046AE80 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0046AE89);  // 0046AE84 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0046AE89 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0046AE8E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046AE97);  // 0046AE92 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 0046AE97 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0046AE9B push edx
    c.ecx = c.esp + 0xCu;  // 0046AE9C lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, 0x4u);  // 0046AEA0 mov dword ptr [esp+0x48], 0x04
    CallAt(c, 0x00119E50, 0x0046AEAD);  // 0046AEA8 call 0x00119E50
    Push(c, 0x0u);  // 0046AEAD push 0x00
    Push(c, 0x0u);  // 0046AEAF push 0x00
    c.ecx = c.esp + 0x18u;  // 0046AEB1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0046AEB5 push ecx
    Push(c, c.eax);  // 0046AEB6 push eax
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 0046AEB7 mov byte ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9221CCu), 0x0046AEC2);  // 0046AEBC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0046AEC2 add esp, 0x10
    if (c.eax == c.edi) {  // 0046AEC7 jnz 0x0046AECB
        c.eax = 0u;  // 0046AEC9 xor eax, eax
    }
    Push(c, c.eax);  // 0046AECB push eax
    c.edx = c.esp + 0x34u;  // 0046AECC lea edx, [esp+0x34]
    Push(c, c.esi);  // 0046AED0 push esi
    Push(c, c.edx);  // 0046AED1 push edx
    CallAt(c, R32(0x922B20u), 0x0046AED8);  // 0046AED2 call [0x00922B20]
    c.edx = R32(c.eax);  // 0046AED8 mov edx, [eax]
    Push(c, c.ecx);  // 0046AEDA push ecx
    c.ecx = c.esp;  // 0046AEDB mov ecx, esp
    W32(c.ecx, c.edx);  // 0046AEDD mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0046AEDF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0046AEE2 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0046AEE5 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 0046AEE8 mov [ecx+0x08], eax
    c.ecx = R32(0x921D04u);  // 0046AEEB mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x954u);  // 0046AEF1 mov edx, [ecx+0x954]
    Push(c, c.edx);  // 0046AEF7 push edx
    Push(c, c.ecx);  // 0046AEF8 push ecx
    c.ecx = c.esp;  // 0046AEF9 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0046AEFB mov [esp+0x34], esp
    Push(c, 0x7F8CB8u);  // 0046AEFF push 0x7F8CB8
    CallAt(c, 0x0011EB50, 0x0046AF09);  // 0046AF04 call 0x0011EB50
    c.eax = c.esp + 0x38u;  // 0046AF09 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0046AF0D push eax
    CallAt(c, 0x00159D50, 0x0046AF13);  // 0046AF0E call 0x00159D50
    c.esp = c.esp + 0x1Cu;  // 0046AF13 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 0046AF16 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 0046AF1A mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x0046AF24);  // 0046AF1F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0046AF24 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 0046AF28 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x0046AF31);  // 0046AF2C call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 0046AF31 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 0046AF35 pop edi
    W32(c.fs_base, c.ecx);  // 0046AF36 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046AF3D pop esi
    c.esp = c.esp + 0x40u;  // 0046AF3E add esp, 0x40
    return Ret(c);  // 0046AF41 ret
}

// BroLvl_oran_SquadExitSpots (0046CD00): the exit spots of Kelly, Bloomfield, Hawkins and Denley found by targetname and passed to 0x922688; the texts targetname, kelly_exit_spot, bloomfield_exit_spot, hawkins_exit_spot, denley_exit_spot; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221CC, 0x922688; an SEH frame
void BroLvl_oran_SquadExitSpots(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046CD00 push 0xFFFFFFFF
    Push(c, 0x33F725u);  // 0046CD02 push 0x33F725
    c.eax = R32(c.fs_base);  // 0046CD07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046CD0D push eax
    W32(c.fs_base, c.esp);  // 0046CD0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0046CD15 sub esp, 0x14
    Push(c, c.ebx);  // 0046CD18 push ebx
    Push(c, c.esi);  // 0046CD19 push esi
    Push(c, 0x82DDA8u);  // 0046CD1A push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0046CD1F lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0x0u);  // 0046CD23 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011EB50, 0x0046CD30);  // 0046CD2B call 0x0011EB50
    Push(c, 0x7F929Cu);  // 0046CD30 push 0x7F929C
    c.ecx = c.esp + 0x10u;  // 0046CD35 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0x0u);  // 0046CD39 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x0046CD46);  // 0046CD41 call 0x0011EB50
    Push(c, 0x0u);  // 0046CD46 push 0x00
    Push(c, 0x0u);  // 0046CD48 push 0x00
    c.eax = c.esp + 0x18u;  // 0046CD4A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0046CD4E push eax
    c.ecx = c.esp + 0x18u;  // 0046CD4F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0046CD53 push ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0046CD54 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221CCu), 0x0046CD5F);  // 0046CD59 call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0046CD5F or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0046CD62 add esp, 0x10
    if (c.eax == c.esi) {  // 0046CD67 jnz 0x0046CD6B
        c.eax = 0u;  // 0046CD69 xor eax, eax
    }
    c.ecx = c.esp + 0xCu;  // 0046CD6B lea ecx, [esp+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 0046CD6F mov [esp+0x08], eax
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0046CD73 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0046CD7D);  // 0046CD78 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0046CD7D lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 0046CD81 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0046CD8A);  // 0046CD85 call 0x0011D640
    c.edx = R32(0x921D04u);  // 0046CD8A mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x84Cu);  // 0046CD90 mov eax, [edx+0x84C]
    c.ecx = c.esp + 0x8u;  // 0046CD96 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0046CD9A push ecx
    Push(c, c.eax);  // 0046CD9B push eax
    CallAt(c, R32(0x922688u), 0x0046CDA2);  // 0046CD9C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0046CDA2 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0046CDA5 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0046CDAA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046CDB3);  // 0046CDAE call 0x0011EB50
    c.ebx = 0x2u;  // 0046CDB3 mov ebx, 0x02
    Push(c, 0x7F9284u);  // 0046CDB8 push 0x7F9284
    c.ecx = c.esp + 0x14u;  // 0046CDBD lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 0046CDC1 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x0046CDCA);  // 0046CDC5 call 0x0011EB50
    Push(c, 0x0u);  // 0046CDCA push 0x00
    Push(c, 0x0u);  // 0046CDCC push 0x00
    c.edx = c.esp + 0x14u;  // 0046CDCE lea edx, [esp+0x14]
    Push(c, c.edx);  // 0046CDD2 push edx
    c.eax = c.esp + 0x1Cu;  // 0046CDD3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0046CDD7 push eax
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 0046CDD8 mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221CCu), 0x0046CDE3);  // 0046CDDD call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0046CDE3 add esp, 0x10
    if (c.eax == c.esi) {  // 0046CDE8 jnz 0x0046CDEC
        c.eax = 0u;  // 0046CDEA xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 0046CDEC lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0046CDF0 mov [esp+0x08], eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0046CDF4 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0046CDFD);  // 0046CDF8 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0046CDFD lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.esi);  // 0046CE01 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0046CE0A);  // 0046CE05 call 0x0011D640
    c.ecx = R32(0x921D04u);  // 0046CE0A mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x850u);  // 0046CE10 mov eax, [ecx+0x850]
    c.edx = c.esp + 0x8u;  // 0046CE16 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0046CE1A push edx
    Push(c, c.eax);  // 0046CE1B push eax
    CallAt(c, R32(0x922688u), 0x0046CE22);  // 0046CE1C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0046CE22 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0046CE25 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0046CE2A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046CE33);  // 0046CE2E call 0x0011EB50
    c.ebx = 0x4u;  // 0046CE33 mov ebx, 0x04
    Push(c, 0x7F9270u);  // 0046CE38 push 0x7F9270
    c.ecx = c.esp + 0x14u;  // 0046CE3D lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 0046CE41 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x0046CE4A);  // 0046CE45 call 0x0011EB50
    Push(c, 0x0u);  // 0046CE4A push 0x00
    Push(c, 0x0u);  // 0046CE4C push 0x00
    c.eax = c.esp + 0x14u;  // 0046CE4E lea eax, [esp+0x14]
    Push(c, c.eax);  // 0046CE52 push eax
    c.ecx = c.esp + 0x1Cu;  // 0046CE53 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0046CE57 push ecx
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 0046CE58 mov byte ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9221CCu), 0x0046CE63);  // 0046CE5D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0046CE63 add esp, 0x10
    if (c.eax == c.esi) {  // 0046CE68 jnz 0x0046CE6C
        c.eax = 0u;  // 0046CE6A xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 0046CE6C lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0046CE70 mov [esp+0x08], eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0046CE74 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0046CE7D);  // 0046CE78 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0046CE7D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.esi);  // 0046CE81 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0046CE8A);  // 0046CE85 call 0x0011D640
    c.edx = R32(0x921D04u);  // 0046CE8A mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x85Cu);  // 0046CE90 mov eax, [edx+0x85C]
    c.ecx = c.esp + 0x8u;  // 0046CE96 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0046CE9A push ecx
    Push(c, c.eax);  // 0046CE9B push eax
    CallAt(c, R32(0x922688u), 0x0046CEA2);  // 0046CE9C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0046CEA2 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0046CEA5 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0046CEAA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0046CEB3);  // 0046CEAE call 0x0011EB50
    c.ebx = 0x6u;  // 0046CEB3 mov ebx, 0x06
    Push(c, 0x7F925Cu);  // 0046CEB8 push 0x7F925C
    c.ecx = c.esp + 0x18u;  // 0046CEBD lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.ebx);  // 0046CEC1 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x0046CECA);  // 0046CEC5 call 0x0011EB50
    Push(c, 0x0u);  // 0046CECA push 0x00
    Push(c, 0x0u);  // 0046CECC push 0x00
    c.edx = c.esp + 0x20u;  // 0046CECE lea edx, [esp+0x20]
    Push(c, c.edx);  // 0046CED2 push edx
    c.eax = c.esp + 0x20u;  // 0046CED3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0046CED7 push eax
    W8(c.esp + 0x34u, uint8_t(0x7u));  // 0046CED8 mov byte ptr [esp+0x34], 0x07
    CallAt(c, R32(0x9221CCu), 0x0046CEE3);  // 0046CEDD call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0046CEE3 add esp, 0x10
    if (c.eax == c.esi) {  // 0046CEE8 jnz 0x0046CEEC
        c.eax = 0u;  // 0046CEEA xor eax, eax
    }
    c.ecx = c.esp + 0x14u;  // 0046CEEC lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, c.eax);  // 0046CEF0 mov [esp+0x08], eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0046CEF4 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0046CEFD);  // 0046CEF8 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0046CEFD lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.esi);  // 0046CF01 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0046CF0A);  // 0046CF05 call 0x0011D640
    c.edx = R32(0x921D04u);  // 0046CF0A mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x948u);  // 0046CF10 mov eax, [edx+0x948]
    c.ecx = c.esp + 0x8u;  // 0046CF16 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0046CF1A push ecx
    Push(c, c.eax);  // 0046CF1B push eax
    CallAt(c, R32(0x922688u), 0x0046CF22);  // 0046CF1C call [0x00922688]
    c.ecx = R32(c.esp + 0x24u);  // 0046CF22 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0046CF26 add esp, 0x08
    c.esi = Pop(c);  // 0046CF29 pop esi
    c.ebx = Pop(c);  // 0046CF2A pop ebx
    W32(c.fs_base, c.ecx);  // 0046CF2B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 0046CF32 add esp, 0x20
    return Ret(c);  // 0046CF35 ret
}

// BroLvl_oran_SpawnAxisFromArgs (00474B30): argument spawners spawned (0x922210) into the axis team with key table fields set; the texts axis; calls Scr_GetArgStrings, ScriptString_FromText, ScriptString_Release, DynArray_Resize, Scr_Free, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x92222C, 0x9223D0, 0x922210, 0x922520, 0x922518; a loop; an SEH frame
void BroLvl_oran_SpawnAxisFromArgs(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00474B30 push 0xFFFFFFFF
    Push(c, 0x34009Cu);  // 00474B32 push 0x34009C
    c.eax = R32(c.fs_base);  // 00474B37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00474B3D push eax
    W32(c.fs_base, c.esp);  // 00474B3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00474B45 sub esp, 0x18
    Push(c, c.ebx);  // 00474B48 push ebx
    Push(c, c.ebp);  // 00474B49 push ebp
    Push(c, c.esi);  // 00474B4A push esi
    Push(c, c.edi);  // 00474B4B push edi
    c.eax = R32(c.esp + 0x44u);  // 00474B4C mov eax, [esp+0x44]
    c.esi = R32(c.esp + 0x40u);  // 00474B50 mov esi, [esp+0x40]
    c.eax = c.eax - c.esi;  // 00474B54 sub eax, esi
    c.ebx = 0u;  // 00474B56 xor ebx, ebx
    Push(c, c.eax);  // 00474B58 push eax
    W32(c.esp + 0x34u, c.ebx);  // 00474B59 mov [esp+0x34], ebx
    CallAt(c, R32(0x92222Cu), 0x00474B63);  // 00474B5D call [0x0092222C]
    c.esi = c.esi + c.eax;  // 00474B63 add esi, eax
    W32(c.esp + 0x48u, c.esi);  // 00474B65 mov [esp+0x48], esi
    W32(c.esp + 0x14u, c.ebx);  // 00474B69 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00474B6D mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00474B71 mov [esp+0x1C], ebx
    c.ecx = R32(c.esp + 0x40u);  // 00474B75 mov ecx, [esp+0x40]
    Push(c, c.ebx);  // 00474B79 push ebx
    c.eax = c.esp + 0x18u;  // 00474B7A lea eax, [esp+0x18]
    Push(c, c.eax);  // 00474B7E push eax
    Push(c, c.ecx);  // 00474B7F push ecx
    c.edx = c.esp + 0x48u;  // 00474B80 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00474B84 push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00474B85 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x00474B8F);  // 00474B8A call 0x0011F5D0
    c.edi = R32(c.esp + 0x2Cu);  // 00474B8F mov edi, [esp+0x2C]
    c.eax = 0u;  // 00474B93 xor eax, eax
    c.esp = c.esp + 0x14u;  // 00474B95 add esp, 0x14
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.edi)) ? 1u : 0u);  // 00474B9A setnle al
    if (c.eax != c.ebx) {  // 00474B9F jz 0x00474BA5
        W32(c.esp + 0x44u, c.edi);  // 00474BA1 mov [esp+0x44], edi
    }
    c.ebp = R32(c.esp + 0x48u);  // 00474BA5 mov ebp, [esp+0x48]
    if (c.ebp == 0x64u) goto loc_00474C80;  // 00474BAC jz 0x00474C80
    W32(c.esp + 0x1Cu, c.ebx);  // 00474BB2 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00474BB6 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00474BBA mov [esp+0x24], ebx
    SetLow8(c.ebx, 0x2u);  // 00474BBE mov bl, 0x02
    Push(c, 0x83208Cu);  // 00474BC0 push 0x83208C
    c.ecx = c.esp + 0x44u;  // 00474BC5 lea ecx, [esp+0x44]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00474BC9 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011EB50, 0x00474BD2);  // 00474BCD call 0x0011EB50
    c.eax = c.esp + 0x40u;  // 00474BD2 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00474BD6 push eax
    c.ecx = c.esp + 0x20u;  // 00474BD7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00474BDB push ecx
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00474BDC mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9223D0u), 0x00474BE7);  // 00474BE1 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00474BE7 add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 00474BEA lea ecx, [esp+0x40]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00474BEE mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00474BF7);  // 00474BF2 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00474BF7 mov eax, [esp+0x24]
    c.ecx = 0u;  // 00474BFB xor ecx, ecx
    c.edi = 0u;  // 00474BFD xor edi, edi
    c.esi = 0u;  // 00474BFF xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00474C03 setnle cl
    if (c.ecx == 0) goto loc_00474C4D;  // 00474C08 jz 0x00474C4D
    c.ebx = c.ebx;  // 00474C0A lea ebx, [ebx]
loc_00474C10:
    if (c.esi >= c.eax) {  // 00474C12 jb 0x00474C25
        c.eax = c.esi + 0x1u;  // 00474C14 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00474C17 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00474C1A push ecx
        Push(c, c.eax);  // 00474C1B push eax
        c.ecx = c.esp + 0x24u;  // 00474C1C lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00474C25);  // 00474C20 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x1Cu);  // 00474C25 mov edx, [esp+0x1C]
    c.eax = c.edx + c.esi * 4;  // 00474C29 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00474C2C mov eax, [eax]
    Push(c, c.eax);  // 00474C2E push eax
    CallAt(c, R32(0x922210u), 0x00474C35);  // 00474C2F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00474C35 add esp, 0x04
    if (c.eax != 0) {  // 00474C3A jz 0x00474C3D
        c.edi = c.edi + 1u;  // 00474C3C inc edi
    }
    c.eax = R32(c.esp + 0x24u);  // 00474C3D mov eax, [esp+0x24]
    c.esi = c.esi + 1u;  // 00474C41 inc esi
    c.ecx = 0u;  // 00474C42 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00474C46 setl cl
    if (c.ecx != 0) goto loc_00474C10;  // 00474C4B jnz 0x00474C10
loc_00474C4D:
    c.esi = R32(c.esp + 0x44u);  // 00474C4D mov esi, [esp+0x44]
    c.eax = c.ebp;  // 00474C51 mov eax, ebp
    c.eax = c.eax - c.edi;  // 00474C53 sub eax, edi
    c.ecx = 0u;  // 00474C55 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) > int32_t(c.eax)) ? 1u : 0u);  // 00474C59 setnle cl
    if (c.ecx != 0) {  // 00474C5E jz 0x00474C64
        W32(c.esp + 0x44u, c.eax);  // 00474C60 mov [esp+0x44], eax
    }
    c.eax = R32(c.esp + 0x1Cu);  // 00474C64 mov eax, [esp+0x1C]
    ua = c.eax;
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00474C6A mov byte ptr [esp+0x30], 0x01
    if (ua != 0) {  // 00474C6F jz 0x00474C7A
        Push(c, c.eax);  // 00474C71 push eax
        CallAt(c, 0x002F5E10, 0x00474C77);  // 00474C72 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00474C77 add esp, 0x04
    }
    c.edi = R32(c.esp + 0x18u);  // 00474C7A mov edi, [esp+0x18]
    c.ebx = 0u;  // 00474C7E xor ebx, ebx
loc_00474C80:
    c.edx = R32(c.esp + 0x44u);  // 00474C80 mov edx, [esp+0x44]
    c.eax = 0u;  // 00474C84 xor eax, eax
    c.ebp = 0u;  // 00474C86 xor ebp, ebp
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00474C8A setnle al
    if (c.eax == c.ebx) goto loc_00474E0F;  // 00474C8F jz 0x00474E0F
loc_00474C95:
    Push(c, c.edi);  // 00474C95 push edi
    CallAt(c, R32(0x92222Cu), 0x00474C9C);  // 00474C96 call [0x0092222C]
    c.esi = c.eax;  // 00474C9C mov esi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 00474C9E mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00474CA2 add esp, 0x04
    if (c.esi >= c.eax) {  // 00474CA7 jb 0x00474CBA
        c.ecx = c.esi + 0x4u;  // 00474CA9 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00474CAC push ecx
        c.edx = c.esi + 0x1u;  // 00474CAD lea edx, [esi+0x01]
        Push(c, c.edx);  // 00474CB0 push edx
        c.ecx = c.esp + 0x18u;  // 00474CB1 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00474CBA);  // 00474CB5 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x10u);  // 00474CBA mov eax, [esp+0x10]
    c.ecx = R32(c.eax + c.esi * 4);  // 00474CBE mov ecx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 00474CC1 lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 00474CC4 push ecx
    CallAt(c, 0x0011DB20, 0x00474CCA);  // 00474CC5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00474CCA add esp, 0x04
    if (c.eax == c.ebx) {  // 00474CCF jnz 0x00474CD6
        c.eax = 0x922E94u;  // 00474CD1 mov eax, 0x922E94
    }
    Push(c, 0x2D62A20u);  // 00474CD6 push 0x2D62A20
    c.ecx = c.eax;  // 00474CDB mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00474CE2);  // 00474CDD call 0x0011DB70
    if (c.eax == c.ebx) goto loc_00474D7C;  // 00474CE4 jz 0x00474D7C
    c.eax = R32(c.eax);  // 00474CEA mov eax, [eax]
    if (c.eax == R32(0x922EC0u)) goto loc_00474D7C;  // 00474CF2 jz 0x00474D7C
    if (c.esi >= R32(c.esp + 0x18u)) {  // 00474CFC jb 0x00474D0F
        c.eax = c.esi + 0x4u;  // 00474CFE lea eax, [esi+0x04]
        Push(c, c.eax);  // 00474D01 push eax
        c.ecx = c.esi + 0x1u;  // 00474D02 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00474D05 push ecx
        c.ecx = c.esp + 0x18u;  // 00474D06 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00474D0F);  // 00474D0A call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 00474D0F mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00474D13 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00474D16 mov eax, [eax]
    Push(c, c.eax);  // 00474D18 push eax
    CallAt(c, 0x0011DB20, 0x00474D1E);  // 00474D19 call 0x0011DB20
    c.edi = c.eax;  // 00474D1E mov edi, eax
    c.esp = c.esp + 0x4u;  // 00474D20 add esp, 0x04
    if (c.edi == c.ebx) {  // 00474D25 jnz 0x00474D2C
        c.edi = 0x922E94u;  // 00474D27 mov edi, 0x922E94
    }
    Push(c, 0x2D62A20u);  // 00474D2C push 0x2D62A20
    c.ecx = c.edi;  // 00474D31 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00474D38);  // 00474D33 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00474D3A jnz 0x00474D4E
        c.eax = R32(0x922EC0u);  // 00474D3C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00474D41 push eax
        Push(c, 0x2D62A20u);  // 00474D42 push 0x2D62A20
        c.ecx = c.edi;  // 00474D47 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00474D4E);  // 00474D49 call 0x0011EA10
    }
    if (R32(c.eax) == c.ebx) goto loc_00474D7C;  // 00474D50 jz 0x00474D7C
    if (c.esi >= R32(c.esp + 0x18u)) {  // 00474D56 jb 0x00474D69
        c.edx = c.esi + 0x4u;  // 00474D58 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00474D5B push edx
        c.eax = c.esi + 0x1u;  // 00474D5C lea eax, [esi+0x01]
        Push(c, c.eax);  // 00474D5F push eax
        c.ecx = c.esp + 0x18u;  // 00474D60 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00474D69);  // 00474D64 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x10u);  // 00474D69 mov ecx, [esp+0x10]
    c.eax = c.ecx + c.esi * 4;  // 00474D6D lea eax, [ecx+esi*4]
    c.eax = R32(c.eax);  // 00474D70 mov eax, [eax]
    Push(c, c.ebx);  // 00474D72 push ebx
    Push(c, c.eax);  // 00474D73 push eax
    CallAt(c, R32(0x922520u), 0x00474D7A);  // 00474D74 call [0x00922520]
    goto loc_00474DA4;  // 00474D7A jmp 0x00474DA4
loc_00474D7C:
    if (c.esi >= R32(c.esp + 0x18u)) {  // 00474D80 jb 0x00474D93
        c.eax = c.esi + 0x4u;  // 00474D82 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00474D85 push eax
        c.ecx = c.esi + 0x1u;  // 00474D86 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00474D89 push ecx
        c.ecx = c.esp + 0x18u;  // 00474D8A lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00474D93);  // 00474D8E call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 00474D93 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00474D97 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00474D9A mov eax, [eax]
    Push(c, c.ebx);  // 00474D9C push ebx
    Push(c, c.eax);  // 00474D9D push eax
    CallAt(c, R32(0x922518u), 0x00474DA4);  // 00474D9E call [0x00922518]
loc_00474DA4:
    c.edi = R32(c.esp + 0x20u);  // 00474DA4 mov edi, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00474DA8 add esp, 0x08
    c.edx = c.esi;  // 00474DAB mov edx, esi
    ua = c.esi; ub = c.edi;
    c.esi = R32(c.esp + 0x10u);  // 00474DAF mov esi, [esp+0x10]
    if (ua >= ub) goto loc_00474DF9;  // 00474DB3 jnb 0x00474DF9
    c.ecx = c.esi + c.edi * 4;  // 00474DB5 lea ecx, [esi+edi*4]
    ua = c.esi; ub = c.ecx;
    c.eax = c.esi;  // 00474DBA mov eax, esi
    if (ua == ub) goto loc_00474DF9;  // 00474DBC jz 0x00474DF9
    c.edi = c.edi;  // 00474DBE mov edi, edi
loc_00474DC0:
    if (c.edx != c.ebx) {  // 00474DC2 jz 0x00474DCE
        c.eax = c.eax + 0x4u;  // 00474DC4 add eax, 0x04
        c.edx = c.edx - 1u;  // 00474DC7 dec edx
        if (c.eax != c.ecx) goto loc_00474DC0;  // 00474DCA jnz 0x00474DC0
        goto loc_00474DF9;  // 00474DCC jmp 0x00474DF9
    }
    if (c.eax == c.ecx) goto loc_00474DF9;  // 00474DD0 jz 0x00474DF9
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 00474DD2 add ecx, 0xFFFFFFFC
    if (c.eax == c.ecx) goto loc_00474DF4;  // 00474DD7 jz 0x00474DF4
    c.esp = c.esp;  // 00474DD9 lea esp, [esp]
loc_00474DE0:
    c.edx = R32(c.eax + 0x4u);  // 00474DE0 mov edx, [eax+0x04]
    W32(c.eax, c.edx);  // 00474DE3 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 00474DE5 add eax, 0x04
    if (c.eax != c.ecx) goto loc_00474DE0;  // 00474DEA jnz 0x00474DE0
    c.edi = R32(c.esp + 0x18u);  // 00474DEC mov edi, [esp+0x18]
    c.esi = R32(c.esp + 0x10u);  // 00474DF0 mov esi, [esp+0x10]
loc_00474DF4:
    c.edi = c.edi - 1u;  // 00474DF4 dec edi
    W32(c.esp + 0x18u, c.edi);  // 00474DF5 mov [esp+0x18], edi
loc_00474DF9:
    c.edx = R32(c.esp + 0x44u);  // 00474DF9 mov edx, [esp+0x44]
    c.ebp = c.ebp + 1u;  // 00474DFD inc ebp
    c.eax = 0u;  // 00474DFE xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.edx)) ? 1u : 0u);  // 00474E02 setl al
    if (c.eax != c.ebx) goto loc_00474C95;  // 00474E07 jnz 0x00474C95
    goto loc_00474E13;  // 00474E0D jmp 0x00474E13
loc_00474E0F:
    c.esi = R32(c.esp + 0x10u);  // 00474E0F mov esi, [esp+0x10]
loc_00474E13:
    ua = c.esi; ub = c.ebx;
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00474E15 mov byte ptr [esp+0x30], 0x00
    if (ua != ub) {  // 00474E1A jz 0x00474E25
        Push(c, c.esi);  // 00474E1C push esi
        CallAt(c, 0x002F5E10, 0x00474E22);  // 00474E1D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00474E22 add esp, 0x04
    }
    c.ecx = c.esp + 0x38u;  // 00474E25 lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00474E29 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00474E36);  // 00474E31 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 00474E36 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 00474E3A pop edi
    c.esi = Pop(c);  // 00474E3B pop esi
    c.ebp = Pop(c);  // 00474E3C pop ebp
    c.ebx = Pop(c);  // 00474E3D pop ebx
    W32(c.fs_base, c.ecx);  // 00474E3E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 00474E45 add esp, 0x24
    return Ret(c);  // 00474E48 ret
}

// BroLvl_oran_SpawnFourField602384D4 (004753A0): four entities checked (0x922214), spawned (0x922210) and their field 0x602384D4 set; calls DynArray_Resize, ScrField_h602384d4; the script interface's 0x922214, 0x922210
void BroLvl_oran_SpawnFourField602384D4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 004753A0 push ebx
    Push(c, c.esi);  // 004753A1 push esi
    c.esi = R32(0x921D04u);  // 004753A2 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004753A8 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004753AE add esi, 0x8C8
    ua = c.eax;
    Push(c, c.edi);  // 004753B6 push edi
    c.edi = 0x1u;  // 004753B7 mov edi, 0x01
    if (int32_t(ua) == 0) {  // 004753BC jnbe 0x004753C8
        Push(c, 0x4u);  // 004753BE push 0x04
        Push(c, c.edi);  // 004753C0 push edi
        c.ecx = c.esi;  // 004753C1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004753C8);  // 004753C3 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004753C8 mov esi, [esi]
    c.eax = R32(c.esi);  // 004753CA mov eax, [esi]
    Push(c, c.eax);  // 004753CC push eax
    CallAt(c, R32(0x922214u), 0x004753D3);  // 004753CD call [0x00922214]
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x14u)));  // 004753D3 mov bl, byte ptr [esp+0x14]
    c.esp = c.esp + 0x4u;  // 004753D7 add esp, 0x04
    if (c.eax == 0) goto loc_00475443;  // 004753DC jz 0x00475443
    c.esi = R32(0x921D04u);  // 004753DE mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004753E4 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004753EA add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004753F2 jnbe 0x004753FE
        Push(c, 0x4u);  // 004753F4 push 0x04
        Push(c, c.edi);  // 004753F6 push edi
        c.ecx = c.esi;  // 004753F7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004753FE);  // 004753F9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004753FE mov esi, [esi]
    c.esi = R32(c.esi);  // 00475400 mov esi, [esi]
    Push(c, c.esi);  // 00475402 push esi
    CallAt(c, R32(0x922210u), 0x00475409);  // 00475403 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00475409 add esp, 0x04
    if (c.eax == 0) goto loc_00475443;  // 0047540E jz 0x00475443
    c.esi = R32(0x921D04u);  // 00475410 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00475416 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0047541C add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 00475424 jnbe 0x00475430
        Push(c, 0x4u);  // 00475426 push 0x04
        Push(c, c.edi);  // 00475428 push edi
        c.ecx = c.esi;  // 00475429 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00475430);  // 0047542B call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00475430 mov esi, [esi]
    Push(c, c.ecx);  // 00475432 push ecx
    c.ecx = R32(c.esi);  // 00475433 mov ecx, [esi]
    c.eax = c.esp;  // 00475435 mov eax, esp
    W32(c.eax, c.ecx);  // 00475437 mov [eax], ecx
    CallAt(c, 0x0018EEE0, 0x0047543E);  // 00475439 call 0x0018EEE0
    c.esp = c.esp + 0x4u;  // 0047543E add esp, 0x04
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00475441 mov byte ptr [eax], bl
loc_00475443:
    c.esi = R32(0x921D04u);  // 00475443 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00475449 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0047544F add esi, 0x8C8
    if (c.eax <= c.edi) {  // 00475457 jnbe 0x00475464
        Push(c, 0x5u);  // 00475459 push 0x05
        Push(c, 0x2u);  // 0047545B push 0x02
        c.ecx = c.esi;  // 0047545D mov ecx, esi
        CallAt(c, 0x00015A90, 0x00475464);  // 0047545F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00475464 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 00475466 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00475469 add eax, 0x04
    Push(c, c.edx);  // 0047546C push edx
    CallAt(c, R32(0x922214u), 0x00475473);  // 0047546D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00475473 add esp, 0x04
    if (c.eax == 0) goto loc_004754E7;  // 00475478 jz 0x004754E7
    c.esi = R32(0x921D04u);  // 0047547A mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00475480 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00475486 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 0047548E jnbe 0x0047549B
        Push(c, 0x5u);  // 00475490 push 0x05
        Push(c, 0x2u);  // 00475492 push 0x02
        c.ecx = c.esi;  // 00475494 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0047549B);  // 00475496 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0047549B mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 0047549D add eax, 0x04
    c.eax = R32(c.eax);  // 004754A0 mov eax, [eax]
    Push(c, c.eax);  // 004754A2 push eax
    CallAt(c, R32(0x922210u), 0x004754A9);  // 004754A3 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004754A9 add esp, 0x04
    if (c.eax == 0) goto loc_004754E7;  // 004754AE jz 0x004754E7
    c.esi = R32(0x921D04u);  // 004754B0 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004754B6 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004754BC add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004754C4 jnbe 0x004754D1
        Push(c, 0x5u);  // 004754C6 push 0x05
        Push(c, 0x2u);  // 004754C8 push 0x02
        c.ecx = c.esi;  // 004754CA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004754D1);  // 004754CC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004754D1 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004754D3 add eax, 0x04
    c.eax = R32(c.eax);  // 004754D6 mov eax, [eax]
    Push(c, c.ecx);  // 004754D8 push ecx
    c.ecx = c.esp;  // 004754D9 mov ecx, esp
    W32(c.ecx, c.eax);  // 004754DB mov [ecx], eax
    CallAt(c, 0x0018EEE0, 0x004754E2);  // 004754DD call 0x0018EEE0
    c.esp = c.esp + 0x4u;  // 004754E2 add esp, 0x04
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004754E5 mov byte ptr [eax], bl
loc_004754E7:
    c.esi = R32(0x921D04u);  // 004754E7 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004754ED mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004754F3 add esi, 0x8C8
    ua = c.eax; ub = 0x2u;
    c.edi = 0x3u;  // 004754FC mov edi, 0x03
    if (ua <= ub) {  // 00475501 jnbe 0x0047550D
        Push(c, 0x6u);  // 00475503 push 0x06
        Push(c, c.edi);  // 00475505 push edi
        c.ecx = c.esi;  // 00475506 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0047550D);  // 00475508 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0047550D mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 0047550F mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 00475512 add eax, 0x08
    Push(c, c.ecx);  // 00475515 push ecx
    CallAt(c, R32(0x922214u), 0x0047551C);  // 00475516 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0047551C add esp, 0x04
    if (c.eax == 0) goto loc_00475591;  // 00475521 jz 0x00475591
    c.esi = R32(0x921D04u);  // 00475523 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00475529 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0047552F add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 00475538 jnbe 0x00475544
        Push(c, 0x6u);  // 0047553A push 0x06
        Push(c, c.edi);  // 0047553C push edi
        c.ecx = c.esi;  // 0047553D mov ecx, esi
        CallAt(c, 0x00015A90, 0x00475544);  // 0047553F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00475544 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 00475546 add eax, 0x08
    c.eax = R32(c.eax);  // 00475549 mov eax, [eax]
    Push(c, c.eax);  // 0047554B push eax
    CallAt(c, R32(0x922210u), 0x00475552);  // 0047554C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00475552 add esp, 0x04
    if (c.eax == 0) goto loc_00475591;  // 00475557 jz 0x00475591
    c.esi = R32(0x921D04u);  // 00475559 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0047555F mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00475565 add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 0047556E jnbe 0x0047557A
        Push(c, 0x6u);  // 00475570 push 0x06
        Push(c, c.edi);  // 00475572 push edi
        c.ecx = c.esi;  // 00475573 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0047557A);  // 00475575 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0047557A mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 0047557C mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 0047557F add eax, 0x08
    Push(c, c.ecx);  // 00475582 push ecx
    c.ecx = c.esp;  // 00475583 mov ecx, esp
    W32(c.ecx, c.edx);  // 00475585 mov [ecx], edx
    CallAt(c, 0x0018EEE0, 0x0047558C);  // 00475587 call 0x0018EEE0
    c.esp = c.esp + 0x4u;  // 0047558C add esp, 0x04
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0047558F mov byte ptr [eax], bl
loc_00475591:
    c.esi = R32(0x921D04u);  // 00475591 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00475597 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0047559D add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004755A5 jnbe 0x004755B2
        Push(c, 0x7u);  // 004755A7 push 0x07
        Push(c, 0x4u);  // 004755A9 push 0x04
        c.ecx = c.esi;  // 004755AB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004755B2);  // 004755AD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004755B2 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004755B4 add eax, 0x0C
    c.eax = R32(c.eax);  // 004755B7 mov eax, [eax]
    Push(c, c.eax);  // 004755B9 push eax
    CallAt(c, R32(0x922214u), 0x004755C0);  // 004755BA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004755C0 add esp, 0x04
    if (c.eax == 0) goto loc_00475635;  // 004755C5 jz 0x00475635
    c.esi = R32(0x921D04u);  // 004755C7 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004755CD mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004755D3 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004755DB jnbe 0x004755E8
        Push(c, 0x7u);  // 004755DD push 0x07
        Push(c, 0x4u);  // 004755DF push 0x04
        c.ecx = c.esi;  // 004755E1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004755E8);  // 004755E3 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004755E8 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004755EA add eax, 0x0C
    c.eax = R32(c.eax);  // 004755ED mov eax, [eax]
    Push(c, c.eax);  // 004755EF push eax
    CallAt(c, R32(0x922210u), 0x004755F6);  // 004755F0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004755F6 add esp, 0x04
    if (c.eax == 0) goto loc_00475635;  // 004755FB jz 0x00475635
    c.esi = R32(0x921D04u);  // 004755FD mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00475603 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00475609 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 00475611 jnbe 0x0047561E
        Push(c, 0x7u);  // 00475613 push 0x07
        Push(c, 0x4u);  // 00475615 push 0x04
        c.ecx = c.esi;  // 00475617 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0047561E);  // 00475619 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0047561E mov eax, [esi]
    c.edx = R32(c.eax + 0xCu);  // 00475620 mov edx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 00475623 add eax, 0x0C
    Push(c, c.ecx);  // 00475626 push ecx
    c.ecx = c.esp;  // 00475627 mov ecx, esp
    W32(c.ecx, c.edx);  // 00475629 mov [ecx], edx
    CallAt(c, 0x0018EEE0, 0x00475630);  // 0047562B call 0x0018EEE0
    c.esp = c.esp + 0x4u;  // 00475630 add esp, 0x04
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00475633 mov byte ptr [eax], bl
loc_00475635:
    c.edi = Pop(c);  // 00475635 pop edi
    c.esi = Pop(c);  // 00475636 pop esi
    c.ebx = Pop(c);  // 00475637 pop ebx
    return Ret(c);  // 00475638 ret
}

// BroLvl_oran_Skip5Checkpoint (004759E0): the texts skipto, skip5, checkpoint, flakvierling; calls DynArray_Resize, ScrField_Default_E29137E5, ScrValue_GetString22D8, ScriptString_Equals, ScriptString_Release; the script interface's 0x9221A4; a loop; an SEH frame
void BroLvl_oran_Skip5Checkpoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004759E0 push 0xFFFFFFFF
    Push(c, 0x340186u);  // 004759E2 push 0x340186
    c.eax = R32(c.fs_base);  // 004759E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004759ED push eax
    W32(c.fs_base, c.esp);  // 004759EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004759F5 sub esp, 0x10
    W32(c.esp + 0x4u, 0x0u);  // 004759F8 mov dword ptr [esp+0x04], 0x00
    c.eax = R32(0x921D04u);  // 00475A00 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x944u);  // 00475A05 mov ecx, [eax+0x944]
    Push(c, c.ebx);  // 00475A0B push ebx
    c.edx = 0u;  // 00475A0C xor edx, edx
    Push(c, c.esi);  // 00475A0E push esi
    c.esi = 0u;  // 00475A0F xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00475A13 setnle dl
    Push(c, c.edi);  // 00475A16 push edi
    c.ecx = c.edx;  // 00475A17 mov ecx, edx
    if (c.ecx == 0) goto loc_00475A71;  // 00475A1B jz 0x00475A71
    c.ecx = c.ecx;  // 00475A1D lea ecx, [ecx]
loc_00475A20:
    c.edi = c.eax + 0x93Cu;  // 00475A20 lea edi, [eax+0x93C]
    if (c.esi < R32(c.edi + 0x8u)) {  // 00475A29 jnb 0x00475A32
        c.eax = R32(c.edi);  // 00475A2B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 00475A2D lea eax, [eax+esi*4]
        goto loc_00475A46;  // 00475A30 jmp 0x00475A46
    }
    c.eax = c.esi + 0x1u;  // 00475A32 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00475A35 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00475A38 push ecx
    Push(c, c.eax);  // 00475A39 push eax
    c.ecx = c.edi;  // 00475A3A mov ecx, edi
    CallAt(c, 0x00015A90, 0x00475A41);  // 00475A3C call 0x00015A90
    c.edx = R32(c.edi);  // 00475A41 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00475A43 lea eax, [edx+esi*4]
loc_00475A46:
    c.eax = R32(c.eax);  // 00475A46 mov eax, [eax]
    Push(c, c.ecx);  // 00475A48 push ecx
    c.ecx = c.esp;  // 00475A49 mov ecx, esp
    W32(c.ecx, c.eax);  // 00475A4B mov [ecx], eax
    CallAt(c, 0x0012EF10, 0x00475A52);  // 00475A4D call 0x0012EF10
    W8(c.eax, uint8_t(0x1u));  // 00475A52 mov byte ptr [eax], 0x01
    c.eax = R32(0x921D04u);  // 00475A55 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x944u);  // 00475A5A mov ecx, [eax+0x944]
    c.esp = c.esp + 0x4u;  // 00475A60 add esp, 0x04
    c.edx = 0u;  // 00475A63 xor edx, edx
    c.esi = c.esi + 1u;  // 00475A65 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00475A68 setl dl
    c.ecx = c.edx;  // 00475A6B mov ecx, edx
    if (c.ecx != 0) goto loc_00475A20;  // 00475A6F jnz 0x00475A20
loc_00475A71:
    c.ecx = R32(c.eax + 0x9B4u);  // 00475A71 mov ecx, [eax+0x9B4]
    c.edx = 0u;  // 00475A77 xor edx, edx
    c.esi = 0u;  // 00475A79 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00475A7D setnle dl
    c.ecx = c.edx;  // 00475A80 mov ecx, edx
    if (c.ecx == 0) goto loc_00475AE1;  // 00475A84 jz 0x00475AE1
    goto loc_00475A90;  // 00475A86 jmp 0x00475A90
loc_00475A90:
    c.edi = c.eax + 0x9ACu;  // 00475A90 lea edi, [eax+0x9AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 00475A99 jnb 0x00475AA2
        c.eax = R32(c.edi);  // 00475A9B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 00475A9D lea eax, [eax+esi*4]
        goto loc_00475AB6;  // 00475AA0 jmp 0x00475AB6
    }
    c.eax = c.esi + 0x1u;  // 00475AA2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00475AA5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00475AA8 push ecx
    Push(c, c.eax);  // 00475AA9 push eax
    c.ecx = c.edi;  // 00475AAA mov ecx, edi
    CallAt(c, 0x00015A90, 0x00475AB1);  // 00475AAC call 0x00015A90
    c.edx = R32(c.edi);  // 00475AB1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00475AB3 lea eax, [edx+esi*4]
loc_00475AB6:
    c.eax = R32(c.eax);  // 00475AB6 mov eax, [eax]
    Push(c, c.ecx);  // 00475AB8 push ecx
    c.ecx = c.esp;  // 00475AB9 mov ecx, esp
    W32(c.ecx, c.eax);  // 00475ABB mov [ecx], eax
    CallAt(c, 0x0012EF10, 0x00475AC2);  // 00475ABD call 0x0012EF10
    W8(c.eax, uint8_t(0x1u));  // 00475AC2 mov byte ptr [eax], 0x01
    c.eax = R32(0x921D04u);  // 00475AC5 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x9B4u);  // 00475ACA mov ecx, [eax+0x9B4]
    c.esp = c.esp + 0x4u;  // 00475AD0 add esp, 0x04
    c.edx = 0u;  // 00475AD3 xor edx, edx
    c.esi = c.esi + 1u;  // 00475AD5 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00475AD8 setl dl
    c.ecx = c.edx;  // 00475ADB mov ecx, edx
    if (c.ecx != 0) goto loc_00475A90;  // 00475ADF jnz 0x00475A90
loc_00475AE1:
    c.eax = c.esp + 0x18u;  // 00475AE1 lea eax, [esp+0x18]
    Push(c, 0x7F4CCCu);  // 00475AE5 push 0x7F4CCC
    Push(c, c.eax);  // 00475AEA push eax
    CallAt(c, 0x0011A6B0, 0x00475AF0);  // 00475AEB call 0x0011A6B0
    Push(c, 0x7F9B14u);  // 00475AF0 push 0x7F9B14
    c.ebx = 0x1u;  // 00475AF5 mov ebx, 0x01
    Push(c, c.eax);  // 00475AFA push eax
    W32(c.esp + 0x34u, 0x0u);  // 00475AFB mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x20u, c.ebx);  // 00475B03 mov [esp+0x20], ebx
    CallAt(c, 0x0011D7C0, 0x00475B0C);  // 00475B07 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00475B0C add esp, 0x10
    if ((c.eax & 0xFF) == 0) {  // 00475B11 jnz 0x00475B46
        c.ecx = c.esp + 0x14u;  // 00475B13 lea ecx, [esp+0x14]
        Push(c, 0x8353B8u);  // 00475B17 push 0x8353B8
        Push(c, c.ecx);  // 00475B1C push ecx
        CallAt(c, 0x0011A6B0, 0x00475B22);  // 00475B1D call 0x0011A6B0
        W32(c.esp + 0x2Cu, c.ebx);  // 00475B22 mov [esp+0x2C], ebx
        Push(c, 0x7F49C4u);  // 00475B26 push 0x7F49C4
        c.ebx = 0x3u;  // 00475B2B mov ebx, 0x03
        Push(c, c.eax);  // 00475B30 push eax
        W32(c.esp + 0x20u, c.ebx);  // 00475B31 mov [esp+0x20], ebx
        CallAt(c, 0x0011D7C0, 0x00475B3A);  // 00475B35 call 0x0011D7C0
        c.esp = c.esp + 0x10u;  // 00475B3A add esp, 0x10
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xFu, uint8_t(0x0u));  // 00475B3F mov byte ptr [esp+0x0F], 0x00
        if (ua == 0) goto loc_00475B4B;  // 00475B44 jz 0x00475B4B
    }
    W8(c.esp + 0xFu, uint8_t(0x1u));  // 00475B46 mov byte ptr [esp+0x0F], 0x01
loc_00475B4B:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x24u, 0x0u);  // 00475B4E mov dword ptr [esp+0x24], 0x00
    if ((ua & ub) != 0) {  // 00475B56 jz 0x00475B68
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 00475B58 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x14u;  // 00475B5B lea ecx, [esp+0x14]
        W32(c.esp + 0x10u, c.ebx);  // 00475B5F mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x00475B68);  // 00475B63 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00475B6B mov dword ptr [esp+0x24], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 00475B73 jz 0x00475B7E
        c.ecx = c.esp + 0x18u;  // 00475B75 lea ecx, [esp+0x18]
        CallAt(c, 0x0011D640, 0x00475B7E);  // 00475B79 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 00475B7E mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) {  // 00475B84 jz 0x00475BAF
        c.edx = R32(0x921D04u);  // 00475B86 mov edx, [0x00921D04]
        c.eax = R32(0x8C6224u);  // 00475B8C mov eax, [0x008C6224]
        W32(c.edx + 0x8C4u, c.eax);  // 00475B91 mov [edx+0x8C4], eax
        c.ecx = R32(0x921D04u);  // 00475B97 mov ecx, [0x00921D04]
        c.edx = R32(c.ecx + 0x4u);  // 00475B9D mov edx, [ecx+0x04]
        Push(c, 0xE8021F8u);  // 00475BA0 push 0xE8021F8
        Push(c, c.edx);  // 00475BA5 push edx
        CallAt(c, R32(0x9221A4u), 0x00475BAC);  // 00475BA6 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00475BAC add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00475BAF mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 00475BB3 pop edi
    c.esi = Pop(c);  // 00475BB4 pop esi
    W32(c.fs_base, c.ecx);  // 00475BB5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00475BBC pop ebx
    c.esp = c.esp + 0x1Cu;  // 00475BBD add esp, 0x1C
    return Ret(c);  // 00475BC0 ret
}

// BroLvl_oran_AxisSafeSpots (0047A8E0): the axis team's entities not marked "safe" given positions and facing (ScrVec_Call22B20, 0x922414); the texts axis, safe; calls ScriptString_FromText, ScriptString_Release, ScriptString_FromRep, DynArray_Resize, ScrHandle_GetString2C28, ScriptString_Equals, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrVec_Call22B20, BroLvl_prologue_DynArray_At_Resize, BroLvl_oran_Fn466C40, Scr_Free; the script interface's 0x9223D0, 0x922210, 0x922B20, 0x92226C, 0x922414; a loop; an SEH frame
void BroLvl_oran_AxisSafeSpots(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0047A8E0 push 0xFFFFFFFF
    Push(c, 0x3406A4u);  // 0047A8E2 push 0x3406A4
    c.eax = R32(c.fs_base);  // 0047A8E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047A8ED push eax
    W32(c.fs_base, c.esp);  // 0047A8EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xA4u;  // 0047A8F5 sub esp, 0xA4
    Push(c, c.ebx);  // 0047A8FB push ebx
    Push(c, c.ebp);  // 0047A8FC push ebp
    c.ebp = 0u;  // 0047A8FD xor ebp, ebp
    Push(c, c.esi);  // 0047A8FF push esi
    Push(c, c.edi);  // 0047A900 push edi
    W32(c.esp + 0x10u, c.ebp);  // 0047A901 mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.ebp);  // 0047A905 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 0047A909 mov [esp+0x18], ebp
    Push(c, 0x83208Cu);  // 0047A90D push 0x83208C
    c.ecx = c.esp + 0x20u;  // 0047A912 lea ecx, [esp+0x20]
    W32(c.esp + 0xC0u, c.ebp);  // 0047A916 mov [esp+0xC0], ebp
    CallAt(c, 0x0011EB50, 0x0047A922);  // 0047A91D call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0047A922 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0047A926 push eax
    c.ecx = c.esp + 0x14u;  // 0047A927 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0047A92B push ecx
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0047A92C mov byte ptr [esp+0xC4], 0x01
    CallAt(c, R32(0x9223D0u), 0x0047A93A);  // 0047A934 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0047A93A add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0047A93D lea ecx, [esp+0x1C]
    W8(c.esp + 0xBCu, uint8_t(0x0u));  // 0047A941 mov byte ptr [esp+0xBC], 0x00
    CallAt(c, 0x0011D640, 0x0047A94E);  // 0047A949 call 0x0011D640
    c.eax = R32(0x8C627Cu);  // 0047A94E mov eax, [0x008C627C]
    W32(c.esp + 0x24u, c.eax);  // 0047A953 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0047A957 movss xmm0, dword ptr [esp+0x24]
    W32(c.esp + 0x20u, c.eax);  // 0047A95D mov [esp+0x20], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 0047A961 mulss xmm0, [esp+0x20]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0047A967 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0047A96D movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebp);  // 0047A975 push ebp
    c.ecx = c.esp + 0x84u;  // 0047A976 lea ecx, [esp+0x84]
    W32(c.esp + 0x28u, c.ebp);  // 0047A97D mov [esp+0x28], ebp
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0047A981 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0047A987 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0047A98D movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.ebp);  // 0047A993 mov [esp+0x74], ebp
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0047A997 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0047A99D movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0047A9A3 movss [esp+0x80], xmm0
    CallAt(c, 0x0011D5D0, 0x0047A9B1);  // 0047A9AC call 0x0011D5D0
    c.ecx = R32(c.esp + 0x18u);  // 0047A9B1 mov ecx, [esp+0x18]
    c.eax = 0u;  // 0047A9B5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0047A9B9 setnle al
    W8(c.esp + 0xBCu, uint8_t(0x2u));  // 0047A9BC mov byte ptr [esp+0xBC], 0x02
    if (c.eax == c.ebp) goto loc_0047AC85;  // 0047A9C6 jz 0x0047AC85
    c.esi = 0x1u;  // 0047A9CC mov esi, 0x01
loc_0047A9D1:
    c.edi = c.esi - 0x1u;  // 0047A9D1 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 0047A9D6 jnb 0x0047A9E1
        c.edx = R32(c.esp + 0x10u);  // 0047A9D8 mov edx, [esp+0x10]
        c.ecx = c.edx + c.ebp * 1;  // 0047A9DC lea ecx, [edx+ebp*1]
        goto loc_0047A9F5;  // 0047A9DF jmp 0x0047A9F5
    }
    c.eax = c.esi + 0x3u;  // 0047A9E1 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0047A9E4 push eax
    Push(c, c.esi);  // 0047A9E5 push esi
    c.ecx = c.esp + 0x18u;  // 0047A9E6 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0047A9EF);  // 0047A9EA call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 0047A9EF mov ecx, [esp+0x10]
    c.ecx = c.ecx + c.ebp;  // 0047A9F3 add ecx, ebp
loc_0047A9F5:
    c.edx = c.esp + 0x38u;  // 0047A9F5 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0047A9F9 push edx
    CallAt(c, 0x0011A0D0, 0x0047A9FF);  // 0047A9FA call 0x0011A0D0
    Push(c, 0x837D84u);  // 0047A9FF push 0x837D84
    Push(c, c.eax);  // 0047AA04 push eax
    W8(c.esp + 0xC4u, uint8_t(0x3u));  // 0047AA05 mov byte ptr [esp+0xC4], 0x03
    CallAt(c, 0x0011D7C0, 0x0047AA12);  // 0047AA0D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0047AA12 add esp, 0x08
    c.ecx = c.esp + 0x38u;  // 0047AA15 lea ecx, [esp+0x38]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0047AA19 mov bl, al
    W8(c.esp + 0xBCu, uint8_t(0x2u));  // 0047AA1B mov byte ptr [esp+0xBC], 0x02
    CallAt(c, 0x0011D640, 0x0047AA28);  // 0047AA23 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0047AC69;  // 0047AA2A jnz 0x0047AC69
    if (c.edi < R32(c.esp + 0x18u)) {  // 0047AA34 jnb 0x0047AA3E
        c.eax = R32(c.esp + 0x10u);  // 0047AA36 mov eax, [esp+0x10]
        c.eax = c.eax + c.ebp;  // 0047AA3A add eax, ebp
        goto loc_0047AA53;  // 0047AA3C jmp 0x0047AA53
    }
    c.ecx = c.esi + 0x3u;  // 0047AA3E lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0047AA41 push ecx
    Push(c, c.esi);  // 0047AA42 push esi
    c.ecx = c.esp + 0x18u;  // 0047AA43 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0047AA4C);  // 0047AA47 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 0047AA4C mov edx, [esp+0x10]
    c.eax = c.edx + c.ebp * 1;  // 0047AA50 lea eax, [edx+ebp*1]
loc_0047AA53:
    c.eax = R32(c.eax);  // 0047AA53 mov eax, [eax]
    Push(c, c.eax);  // 0047AA55 push eax
    CallAt(c, 0x0011DB20, 0x0047AA5B);  // 0047AA56 call 0x0011DB20
    c.edi = c.eax;  // 0047AA5B mov edi, eax
    c.esp = c.esp + 0x4u;  // 0047AA5D add esp, 0x04
    if (c.edi == 0) {  // 0047AA62 jnz 0x0047AA69
        c.edi = 0x922E94u;  // 0047AA64 mov edi, 0x922E94
    }
    Push(c, 0xA3E9607Cu);  // 0047AA69 push 0xA3E9607C
    c.ecx = c.edi;  // 0047AA6E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0047AA75);  // 0047AA70 call 0x0011DB70
    if (c.eax == 0) {  // 0047AA77 jnz 0x0047AA93
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0047AA79 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x34u, uint8_t((c.eax & 0xFF)));  // 0047AA7E mov byte ptr [esp+0x34], al
        c.ecx = R32(c.esp + 0x34u);  // 0047AA82 mov ecx, [esp+0x34]
        Push(c, c.ecx);  // 0047AA86 push ecx
        Push(c, 0xA3E9607Cu);  // 0047AA87 push 0xA3E9607C
        c.ecx = c.edi;  // 0047AA8C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0047AA93);  // 0047AA8E call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0047AC69;  // 0047AA96 jnz 0x0047AC69
    c.eax = R32(c.esp + 0x18u);  // 0047AA9C mov eax, [esp+0x18]
    c.edi = c.esi - 0x1u;  // 0047AAA0 lea edi, [esi-0x01]
    if (c.edi < c.eax) {  // 0047AAA5 jnb 0x0047AAB0
        c.edx = R32(c.esp + 0x10u);  // 0047AAA7 mov edx, [esp+0x10]
        c.eax = c.edx + c.ebp * 1;  // 0047AAAB lea eax, [edx+ebp*1]
        goto loc_0047AAC5;  // 0047AAAE jmp 0x0047AAC5
    }
    c.eax = c.esi + 0x3u;  // 0047AAB0 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0047AAB3 push eax
    Push(c, c.esi);  // 0047AAB4 push esi
    c.ecx = c.esp + 0x18u;  // 0047AAB5 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0047AABE);  // 0047AAB9 call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 0047AABE mov ecx, [esp+0x10]
    c.eax = c.ecx + c.ebp * 1;  // 0047AAC2 lea eax, [ecx+ebp*1]
loc_0047AAC5:
    c.eax = R32(c.eax);  // 0047AAC5 mov eax, [eax]
    Push(c, c.eax);  // 0047AAC7 push eax
    CallAt(c, R32(0x922210u), 0x0047AACE);  // 0047AAC8 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0047AACE add esp, 0x04
    if (c.eax == 0) goto loc_0047AC69;  // 0047AAD3 jz 0x0047AC69
    if (c.edi < R32(c.esp + 0x18u)) {  // 0047AADD jnb 0x0047AAE8
        c.edx = R32(c.esp + 0x10u);  // 0047AADF mov edx, [esp+0x10]
        c.eax = c.edx + c.ebp * 1;  // 0047AAE3 lea eax, [edx+ebp*1]
        goto loc_0047AAFD;  // 0047AAE6 jmp 0x0047AAFD
    }
    c.eax = c.esi + 0x3u;  // 0047AAE8 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0047AAEB push eax
    Push(c, c.esi);  // 0047AAEC push esi
    c.ecx = c.esp + 0x18u;  // 0047AAED lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0047AAF6);  // 0047AAF1 call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 0047AAF6 mov ecx, [esp+0x10]
    c.eax = c.ecx + c.ebp * 1;  // 0047AAFA lea eax, [ecx+ebp*1]
loc_0047AAFD:
    c.edx = R32(c.eax);  // 0047AAFD mov edx, [eax]
    Push(c, c.edx);  // 0047AAFF push edx
    c.eax = c.esp + 0xACu;  // 0047AB00 lea eax, [esp+0xAC]
    Push(c, c.eax);  // 0047AB07 push eax
    CallAt(c, R32(0x922B20u), 0x0047AB0E);  // 0047AB08 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0047AB0E mov ecx, [eax]
    c.ebx = R32(c.esp + 0xD0u);  // 0047AB10 mov ebx, [esp+0xD0]
    W32(c.esp + 0x5Cu, c.ecx);  // 0047AB17 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047AB1B mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0047AB1E mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0047AB22 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x8Cu;  // 0047AB25 lea ecx, [esp+0x8C]
    Push(c, c.ebx);  // 0047AB2C push ebx
    Push(c, c.ecx);  // 0047AB2D push ecx
    W32(c.esp + 0x6Cu, c.eax);  // 0047AB2E mov [esp+0x6C], eax
    CallAt(c, R32(0x922B20u), 0x0047AB38);  // 0047AB32 call [0x00922B20]
    c.edx = R32(c.eax);  // 0047AB38 mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 0047AB3A mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0047AB3E mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 0047AB41 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 0047AB45 mov edx, [eax+0x08]
    c.eax = c.esp + 0x64u;  // 0047AB48 lea eax, [esp+0x64]
    Push(c, c.eax);  // 0047AB4C push eax
    c.ecx = c.esp + 0x50u;  // 0047AB4D lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0047AB51 push ecx
    W32(c.esp + 0x5Cu, c.edx);  // 0047AB52 mov [esp+0x5C], edx
    CallAt(c, R32(0x92226Cu), 0x0047AB5C);  // 0047AB56 call [0x0092226C]
    c.edx = R32(c.esp + 0x38u);  // 0047AB5C mov edx, [esp+0x38]
    FstpF(c, c.esp + 0x34u);  // 0047AB60 fstp [esp+0x34]
    c.eax = R32(c.esp + 0x34u);  // 0047AB64 mov eax, [esp+0x34]
    W32(c.esp + 0x48u, c.edx);  // 0047AB68 mov [esp+0x48], edx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0047AB6C movss xmm0, dword ptr [esp+0x48]
    c.esp = c.esp + 0x18u;  // 0047AB72 add esp, 0x18
    W32(c.esp + 0x2Cu, c.eax);  // 0047AB75 mov [esp+0x2C], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x2Cu)) {  // 0047AB7E jbe 0x0047AB87
        c.eax = 0x1u;  // 0047AB80 mov eax, 0x01
        goto loc_0047AB89;  // 0047AB85 jmp 0x0047AB89
    }
    c.eax = 0u;  // 0047AB87 xor eax, eax
loc_0047AB89:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0047AB89 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0047AB94 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0047AC69;  // 0047AB98 jnp 0x0047AC69
    if (c.edi < R32(c.esp + 0x18u)) {  // 0047ABA2 jnb 0x0047ABAD
        c.ecx = R32(c.esp + 0x10u);  // 0047ABA4 mov ecx, [esp+0x10]
        c.edi = c.ecx + c.ebp * 1;  // 0047ABA8 lea edi, [ecx+ebp*1]
        goto loc_0047ABC2;  // 0047ABAB jmp 0x0047ABC2
    }
    c.edx = c.esi + 0x3u;  // 0047ABAD lea edx, [esi+0x03]
    Push(c, c.edx);  // 0047ABB0 push edx
    Push(c, c.esi);  // 0047ABB1 push esi
    c.ecx = c.esp + 0x18u;  // 0047ABB2 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0047ABBB);  // 0047ABB6 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 0047ABBB mov eax, [esp+0x10]
    c.edi = c.eax + c.ebp * 1;  // 0047ABBF lea edi, [eax+ebp*1]
loc_0047ABC2:
    c.ecx = c.esp + 0x9Cu;  // 0047ABC2 lea ecx, [esp+0x9C]
    Push(c, c.ebx);  // 0047ABC9 push ebx
    Push(c, c.ecx);  // 0047ABCA push ecx
    CallAt(c, R32(0x922B20u), 0x0047ABD1);  // 0047ABCB call [0x00922B20]
    c.edx = R32(c.eax);  // 0047ABD1 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 0047ABD3 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 0047ABD7 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0047ABDA mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 0047ABDE mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0047ABE1 add esp, 0x08
    c.eax = c.esp + 0x90u;  // 0047ABE4 lea eax, [esp+0x90]
    Push(c, c.eax);  // 0047ABEB push eax
    c.ecx = c.edi;  // 0047ABEC mov ecx, edi
    W32(c.esp + 0x54u, c.edx);  // 0047ABEE mov [esp+0x54], edx
    CallAt(c, 0x00119DA0, 0x0047ABF7);  // 0047ABF2 call 0x00119DA0
    Push(c, c.ebx);  // 0047ABF7 push ebx
    Push(c, 0x0u);  // 0047ABF8 push 0x00
    Push(c, c.eax);  // 0047ABFA push eax
    c.ecx = c.esp + 0x54u;  // 0047ABFB lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0047ABFF push ecx
    c.edx = c.esp + 0x70u;  // 0047AC00 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0047AC04 push edx
    CallAt(c, R32(0x922414u), 0x0047AC0B);  // 0047AC05 call [0x00922414]
    LoadSS(c, 0, R32(0x7E4400u));  // 0047AC0B movss xmm0, dword ptr [0x007E4400]
    c.esp = c.esp + 0x14u;  // 0047AC13 add esp, 0x14
    if (c.xmm[0].f[0] > F(c.esp + 0x60u)) goto loc_0047AC69;  // 0047AC1B jnbe 0x0047AC69
    c.edi = c.esi - 0x1u;  // 0047AC1D lea edi, [esi-0x01]
    Push(c, c.edi);  // 0047AC20 push edi
    c.ecx = c.esp + 0x14u;  // 0047AC21 lea ecx, [esp+0x14]
    CallAt(c, 0x0045CB70, 0x0047AC2A);  // 0047AC25 call 0x0045CB70
    c.eax = R32(c.eax);  // 0047AC2A mov eax, [eax]
    Push(c, c.ecx);  // 0047AC2C push ecx
    c.ecx = c.esp;  // 0047AC2D mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0047AC2F mov [esp+0x30], esp
    Push(c, c.ecx);  // 0047AC33 push ecx
    W32(c.ecx, c.eax);  // 0047AC34 mov [ecx], eax
    c.eax = c.esp;  // 0047AC36 mov eax, esp
    c.ecx = c.esp + 0x33u;  // 0047AC38 lea ecx, [esp+0x33]
    W32(c.esp + 0x34u, c.esp);  // 0047AC3C mov [esp+0x34], esp
    Push(c, c.ecx);  // 0047AC40 push ecx
    W32(c.eax, c.ebx);  // 0047AC41 mov [eax], ebx
    CallAt(c, 0x00466C40, 0x0047AC48);  // 0047AC43 call 0x00466C40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0047AC48 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 0047AC4A add esp, 0x0C
    if ((c.ecx & 0xFF) != 0) goto loc_0047AC69;  // 0047AC4F jnz 0x0047AC69
    Push(c, c.edi);  // 0047AC51 push edi
    c.ecx = c.esp + 0x14u;  // 0047AC52 lea ecx, [esp+0x14]
    CallAt(c, 0x0045CB70, 0x0047AC5B);  // 0047AC56 call 0x0045CB70
    c.edx = R32(c.eax);  // 0047AC5B mov edx, [eax]
    c.eax = R32(c.esp + 0x1Cu);  // 0047AC5D mov eax, [esp+0x1C]
    W32(c.esp + 0x24u, c.edx);  // 0047AC61 mov [esp+0x24], edx
    W32(c.esp + 0x20u, c.eax);  // 0047AC65 mov [esp+0x20], eax
loc_0047AC69:
    c.ecx = R32(c.esp + 0x18u);  // 0047AC69 mov ecx, [esp+0x18]
    c.esi = c.esi + 1u;  // 0047AC6D inc esi
    c.eax = 0u;  // 0047AC6E xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0047AC70 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0047AC73 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0047AC78 setl al
    if (c.eax != 0) goto loc_0047A9D1;  // 0047AC7D jnz 0x0047A9D1
    c.ebp = 0u;  // 0047AC83 xor ebp, ebp
loc_0047AC85:
    c.eax = R32(c.esp + 0x24u);  // 0047AC85 mov eax, [esp+0x24]
    c.esi = R32(c.esp + 0xC4u);  // 0047AC89 mov esi, [esp+0xC4]
    c.ecx = c.esp + 0x80u;  // 0047AC90 lea ecx, [esp+0x80]
    W32(c.esi, c.eax);  // 0047AC97 mov [esi], eax
    W8(c.esp + 0xBCu, uint8_t(0x0u));  // 0047AC99 mov byte ptr [esp+0xBC], 0x00
    CallAt(c, 0x0011D640, 0x0047ACA6);  // 0047ACA1 call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 0047ACA6 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0xBCu, 0xFFFFFFFFu);  // 0047ACAC mov dword ptr [esp+0xBC], 0xFFFFFFFF
    if (ua != ub) {  // 0047ACB7 jz 0x0047ACC2
        Push(c, c.eax);  // 0047ACB9 push eax
        CallAt(c, 0x002F5E10, 0x0047ACBF);  // 0047ACBA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0047ACBF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xB4u);  // 0047ACC2 mov ecx, [esp+0xB4]
    c.edi = Pop(c);  // 0047ACC9 pop edi
    c.eax = c.esi;  // 0047ACCA mov eax, esi
    c.esi = Pop(c);  // 0047ACCC pop esi
    c.ebp = Pop(c);  // 0047ACCD pop ebp
    W32(c.fs_base, c.ecx);  // 0047ACCE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047ACD5 pop ebx
    c.esp = c.esp + 0xB0u;  // 0047ACD6 add esp, 0xB0
    return Ret(c);  // 0047ACDC ret
}

// BroLvl_oran_FollowCrashPath (0047C050): the texts targetname, crash_path; calls ScriptString_Release, ScriptString_FromText, ScrArray_AppendList, Scr_Free, DynArray_ReserveIntNeg1_PROLOGUE, CRT_ftol2, ScrHandle_GetString2AE8; the script interface's 0x922AF0, 0x922268, 0x92298C, 0x9221D0; a loop; an SEH frame
void BroLvl_oran_FollowCrashPath(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0047C050 push 0xFFFFFFFF
    Push(c, 0x3407B0u);  // 0047C052 push 0x3407B0
    c.eax = R32(c.fs_base);  // 0047C057 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047C05D push eax
    W32(c.fs_base, c.esp);  // 0047C05E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 0047C065 sub esp, 0x50
    Push(c, c.ebp);  // 0047C068 push ebp
    Push(c, c.esi);  // 0047C069 push esi
    Push(c, c.edi);  // 0047C06A push edi
    c.esi = R32(c.esp + 0x6Cu);  // 0047C06B mov esi, [esp+0x6C]
    c.ebp = 0u;  // 0047C06F xor ebp, ebp
    c.edi = c.edi | 0xFFFFFFFFu;  // 0047C071 or edi, 0xFFFFFFFF
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x64u, c.ebp);  // 0047C076 mov [esp+0x64], ebp
    if (ua == ub) {  // 0047C07A jnz 0x0047C09B
        c.ecx = c.esp + 0x70u;  // 0047C07C lea ecx, [esp+0x70]
        W32(c.esp + 0x64u, c.edi);  // 0047C080 mov [esp+0x64], edi
        CallAt(c, 0x0011D640, 0x0047C089);  // 0047C084 call 0x0011D640
        c.edi = Pop(c);  // 0047C089 pop edi
        c.esi = Pop(c);  // 0047C08A pop esi
        c.ebp = Pop(c);  // 0047C08B pop ebp
        c.ecx = R32(c.esp + 0x50u);  // 0047C08C mov ecx, [esp+0x50]
        W32(c.fs_base, c.ecx);  // 0047C090 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x5Cu;  // 0047C097 add esp, 0x5C
        return Ret(c);  // 0047C09A ret
    }
    Push(c, c.ebx);  // 0047C09B push ebx
    W32(c.esp + 0x24u, c.ebp);  // 0047C09C mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 0047C0A0 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0047C0A4 mov [esp+0x2C], ebp
    ua = R32(c.esp + 0x74u); ub = c.ebp;
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 0047C0AC mov byte ptr [esp+0x68], 0x01
    Push(c, 0x82DDA8u);  // 0047C0B1 push 0x82DDA8
    if (ua != ub) {  // 0047C0B6 jz 0x0047C0E3
        c.ecx = c.esp + 0x74u;  // 0047C0B8 lea ecx, [esp+0x74]
        CallAt(c, 0x0011EB50, 0x0047C0C1);  // 0047C0BC call 0x0011EB50
        c.eax = c.esp + 0x24u;  // 0047C0C1 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0047C0C5 push eax
        c.ecx = c.esp + 0x74u;  // 0047C0C6 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0047C0CA push ecx
        c.edx = c.esp + 0x7Cu;  // 0047C0CB lea edx, [esp+0x7C]
        Push(c, c.edx);  // 0047C0CF push edx
        W8(c.esp + 0x74u, uint8_t(0x2u));  // 0047C0D0 mov byte ptr [esp+0x74], 0x02
        CallAt(c, 0x0011F320, 0x0047C0DA);  // 0047C0D5 call 0x0011F320
        c.esp = c.esp + 0xCu;  // 0047C0DA add esp, 0x0C
        c.ecx = c.esp + 0x70u;  // 0047C0DD lea ecx, [esp+0x70]
        goto loc_0047C12D;  // 0047C0E1 jmp 0x0047C12D
    }
    c.ecx = c.esp + 0x14u;  // 0047C0E3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047C0EC);  // 0047C0E7 call 0x0011EB50
    SetLow8(c.ebx, 0x3u);  // 0047C0EC mov bl, 0x03
    Push(c, 0x7FA370u);  // 0047C0EE push 0x7FA370
    c.ecx = c.esp + 0x74u;  // 0047C0F3 lea ecx, [esp+0x74]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 0047C0F7 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011EB50, 0x0047C100);  // 0047C0FB call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 0047C100 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0047C104 push eax
    c.ecx = c.esp + 0x14u;  // 0047C105 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0047C109 push ecx
    c.edx = c.esp + 0x78u;  // 0047C10A lea edx, [esp+0x78]
    Push(c, c.edx);  // 0047C10E push edx
    W8(c.esp + 0x74u, uint8_t(0x4u));  // 0047C10F mov byte ptr [esp+0x74], 0x04
    CallAt(c, 0x0011F320, 0x0047C119);  // 0047C114 call 0x0011F320
    c.esp = c.esp + 0xCu;  // 0047C119 add esp, 0x0C
    c.ecx = c.esp + 0x70u;  // 0047C11C lea ecx, [esp+0x70]
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 0047C120 mov byte ptr [esp+0x68], bl
    CallAt(c, 0x0011D640, 0x0047C129);  // 0047C124 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0047C129 lea ecx, [esp+0x10]
loc_0047C12D:
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 0047C12D mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x0047C137);  // 0047C132 call 0x0011D640
    if (R32(c.esp + 0x2Cu) == c.ebp) {  // 0047C13B jnz 0x0047C15C
        c.eax = R32(c.esp + 0x24u);  // 0047C13D mov eax, [esp+0x24]
        ua = c.eax; ub = c.ebp;
        W8(c.esp + 0x68u, uint8_t(0x0u));  // 0047C143 mov byte ptr [esp+0x68], 0x00
        if (ua != ub) {  // 0047C148 jz 0x0047C153
            Push(c, c.eax);  // 0047C14A push eax
            CallAt(c, 0x002F5E10, 0x0047C150);  // 0047C14B call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 0047C150 add esp, 0x04
        }
        W32(c.esp + 0x68u, c.edi);  // 0047C153 mov [esp+0x68], edi
        goto loc_0047C380;  // 0047C157 jmp 0x0047C380
    }
    c.eax = R32(c.esp + 0x78u);  // 0047C15C mov eax, [esp+0x78]
    LoadSS(c, 1, R32(0x922EACu));  // 0047C160 movss xmm1, dword ptr [0x00922EAC]
    W32(c.esp + 0x70u, c.eax);  // 0047C168 mov [esp+0x70], eax
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0047C16C movss xmm0, dword ptr [esp+0x70]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0047C175 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0047C19A;  // 0047C179 jp 0x0047C19A
    c.eax = R32(0x8C629Cu);  // 0047C17B mov eax, [0x008C629C]
    if (c.eax != R32(0x922EC0u)) {  // 0047C186 jz 0x0047C194
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0047C188 cvtsi2ss xmm0, eax
        W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0047C18C movss [esp+0x78], xmm0
        goto loc_0047C19A;  // 0047C192 jmp 0x0047C19A
    }
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 0047C194 movss [esp+0x78], xmm1
loc_0047C19A:
    c.ecx = R32(c.esp + 0x78u);  // 0047C19A mov ecx, [esp+0x78]
    W32(c.esp + 0x70u, c.esi);  // 0047C19E mov [esp+0x70], esi
    W32(c.esp + 0x18u, c.ecx);  // 0047C1A2 mov [esp+0x18], ecx
loc_0047C1A6:
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0047C1A6 movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0047C1AF lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0047C1B3 cvttss2si ebx, xmm0
    if (!EvenParity(ua & ub)) {  // 0047C1B7 jp 0x0047C1BF
        c.ebx = R32(0x922EC0u);  // 0047C1B9 mov ebx, [0x00922EC0]
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 0047C1BF mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0047C1C3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0047C1C7 setnle al
    W32(c.esp + 0x10u, c.edi);  // 0047C1CA mov [esp+0x10], edi
    if (c.eax == c.ebp) goto loc_0047C2D7;  // 0047C1D0 jz 0x0047C2D7
    c.esi = 0x1u;  // 0047C1D6 mov esi, 0x01
    goto loc_0047C1E0;  // 0047C1DB jmp 0x0047C1E0
loc_0047C1E0:
    c.eax = c.esi - 0x1u;  // 0047C1E0 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 0047C1E5 jnb 0x0047C1F0
        c.edx = R32(c.esp + 0x24u);  // 0047C1E7 mov edx, [esp+0x24]
        c.eax = c.edx + c.ebp * 1;  // 0047C1EB lea eax, [edx+ebp*1]
        goto loc_0047C205;  // 0047C1EE jmp 0x0047C205
    }
    c.eax = c.esi + 0x3u;  // 0047C1F0 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0047C1F3 push eax
    Push(c, c.esi);  // 0047C1F4 push esi
    c.ecx = c.esp + 0x2Cu;  // 0047C1F5 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045C4A0, 0x0047C1FE);  // 0047C1F9 call 0x0045C4A0
    c.ecx = R32(c.esp + 0x24u);  // 0047C1FE mov ecx, [esp+0x24]
    c.eax = c.ecx + c.ebp * 1;  // 0047C202 lea eax, [ecx+ebp*1]
loc_0047C205:
    c.edx = R32(c.eax);  // 0047C205 mov edx, [eax]
    Push(c, c.edx);  // 0047C207 push edx
    c.eax = c.esp + 0x4Cu;  // 0047C208 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0047C20C push eax
    CallAt(c, R32(0x922AF0u), 0x0047C213);  // 0047C20D call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0047C213 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0047C215 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047C219 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x78u);  // 0047C21C mov ecx, [esp+0x78]
    W32(c.esp + 0x3Cu, c.edx);  // 0047C220 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0047C224 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0047C227 push ecx
    c.edx = c.esp + 0x60u;  // 0047C228 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0047C22C push edx
    W32(c.esp + 0x48u, c.eax);  // 0047C22D mov [esp+0x48], eax
    CallAt(c, R32(0x922AF0u), 0x0047C237);  // 0047C231 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0047C237 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0047C239 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047C23D mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 0047C240 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0047C244 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 0047C247 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0047C24B push ecx
    c.edx = c.esp + 0x50u;  // 0047C24C lea edx, [esp+0x50]
    Push(c, c.edx);  // 0047C250 push edx
    W32(c.esp + 0x5Cu, c.eax);  // 0047C251 mov [esp+0x5C], eax
    CallAt(c, R32(0x922268u), 0x0047C25B);  // 0047C255 call [0x00922268]
    c.esp = c.esp + 0x18u;  // 0047C25B add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x0047C263);  // 0047C25E call 0x001F0BF4
    c.edi = c.eax;  // 0047C263 mov edi, eax
    c.eax = 0u;  // 0047C265 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ebx)) ? 1u : 0u);  // 0047C269 setl al
    if (c.eax == 0) goto loc_0047C2A0;  // 0047C26E jz 0x0047C2A0
    c.ecx = R32(c.esp + 0x2Cu);  // 0047C270 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 0047C274 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 0047C279 jnb 0x0047C283
        c.eax = R32(c.esp + 0x24u);  // 0047C27B mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 0047C27F add eax, ebp
        goto loc_0047C298;  // 0047C281 jmp 0x0047C298
    }
    c.ecx = c.esi + 0x3u;  // 0047C283 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0047C286 push ecx
    Push(c, c.esi);  // 0047C287 push esi
    c.ecx = c.esp + 0x2Cu;  // 0047C288 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045C4A0, 0x0047C291);  // 0047C28C call 0x0045C4A0
    c.edx = R32(c.esp + 0x24u);  // 0047C291 mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 0047C295 lea eax, [edx+ebp*1]
loc_0047C298:
    c.eax = R32(c.eax);  // 0047C298 mov eax, [eax]
    W32(c.esp + 0x10u, c.eax);  // 0047C29A mov [esp+0x10], eax
    c.ebx = c.edi;  // 0047C29E mov ebx, edi
loc_0047C2A0:
    c.ecx = R32(c.esp + 0x2Cu);  // 0047C2A0 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 0047C2A4 inc esi
    c.eax = 0u;  // 0047C2A5 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0047C2A7 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0047C2AA lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0047C2AF setl al
    if (c.eax != 0) goto loc_0047C1E0;  // 0047C2B4 jnz 0x0047C1E0
    c.eax = R32(c.esp + 0x10u);  // 0047C2BA mov eax, [esp+0x10]
    if (c.eax == 0xFFFFFFFFu) goto loc_0047C2D7;  // 0047C2C1 jz 0x0047C2D7
    Push(c, c.eax);  // 0047C2C3 push eax
    c.eax = R32(c.esp + 0x74u);  // 0047C2C4 mov eax, [esp+0x74]
    Push(c, 0x80044F23u);  // 0047C2C8 push 0x80044F23
    Push(c, c.eax);  // 0047C2CD push eax
    CallAt(c, R32(0x92298Cu), 0x0047C2D4);  // 0047C2CE call [0x0092298C]
    c.esp = c.esp + 0xCu;  // 0047C2D4 add esp, 0x0C
loc_0047C2D7:
    c.ecx = c.esp + 0x1Cu;  // 0047C2D7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0047C2DB push ecx
    c.ecx = c.esp + 0x74u;  // 0047C2DC lea ecx, [esp+0x74]
    CallAt(c, 0x00119BE0, 0x0047C2E5);  // 0047C2E0 call 0x00119BE0
    c.ecx = R32(c.eax);  // 0047C2E5 mov ecx, [eax]
    c.ebp = 0u;  // 0047C2E7 xor ebp, ebp
    ua = c.ecx; ub = c.ebp;
    c.ecx = c.esp + 0x1Cu;  // 0047C2EB lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0047C2EF setz bl
    CallAt(c, 0x0011D640, 0x0047C2F7);  // 0047C2F2 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) {  // 0047C2F9 jnz 0x0047C362
        Push(c, 0x82DDA8u);  // 0047C2FB push 0x82DDA8
        c.ecx = c.esp + 0x18u;  // 0047C300 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0047C309);  // 0047C304 call 0x0011EB50
        c.edx = c.esp + 0x20u;  // 0047C309 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0047C30D push edx
        c.ecx = c.esp + 0x74u;  // 0047C30E lea ecx, [esp+0x74]
        W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 0047C312 mov byte ptr [esp+0x6C], 0x05
        CallAt(c, 0x00119BE0, 0x0047C31C);  // 0047C317 call 0x00119BE0
        Push(c, c.ebp);  // 0047C31C push ebp
        Push(c, c.ebp);  // 0047C31D push ebp
        c.ecx = c.esp + 0x1Cu;  // 0047C31E lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0047C322 push ecx
        Push(c, c.eax);  // 0047C323 push eax
        W8(c.esp + 0x78u, uint8_t(0x6u));  // 0047C324 mov byte ptr [esp+0x78], 0x06
        CallAt(c, R32(0x9221D0u), 0x0047C32F);  // 0047C329 call [0x009221D0]
        c.esp = c.esp + 0x10u;  // 0047C32F add esp, 0x10
        c.ecx = c.esp + 0x20u;  // 0047C332 lea ecx, [esp+0x20]
        W32(c.esp + 0x70u, c.eax);  // 0047C336 mov [esp+0x70], eax
        W8(c.esp + 0x68u, uint8_t(0x5u));  // 0047C33A mov byte ptr [esp+0x68], 0x05
        CallAt(c, 0x0011D640, 0x0047C344);  // 0047C33F call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 0047C344 lea ecx, [esp+0x14]
        W8(c.esp + 0x68u, uint8_t(0x1u));  // 0047C348 mov byte ptr [esp+0x68], 0x01
        CallAt(c, 0x0011D640, 0x0047C352);  // 0047C34D call 0x0011D640
        LoadSS(c, 1, R32(0x922EACu));  // 0047C352 movss xmm1, dword ptr [0x00922EAC]
        c.edi = c.edi | 0xFFFFFFFFu;  // 0047C35A or edi, 0xFFFFFFFF
        goto loc_0047C1A6;  // 0047C35D jmp 0x0047C1A6
    }
    c.eax = R32(c.esp + 0x24u);  // 0047C362 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 0047C368 mov byte ptr [esp+0x68], 0x00
    if (ua != ub) {  // 0047C36D jz 0x0047C378
        Push(c, c.eax);  // 0047C36F push eax
        CallAt(c, 0x002F5E10, 0x0047C375);  // 0047C370 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0047C375 add esp, 0x04
    }
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 0047C378 mov dword ptr [esp+0x68], 0xFFFFFFFF
loc_0047C380:
    c.ecx = c.esp + 0x74u;  // 0047C380 lea ecx, [esp+0x74]
    CallAt(c, 0x0011D640, 0x0047C389);  // 0047C384 call 0x0011D640
    c.ecx = R32(c.esp + 0x60u);  // 0047C389 mov ecx, [esp+0x60]
    c.ebx = Pop(c);  // 0047C38D pop ebx
    c.edi = Pop(c);  // 0047C38E pop edi
    c.esi = Pop(c);  // 0047C38F pop esi
    c.ebp = Pop(c);  // 0047C390 pop ebp
    W32(c.fs_base, c.ecx);  // 0047C391 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x5Cu;  // 0047C398 add esp, 0x5C
    return Ret(c);  // 0047C39B ret
}

// BroLvl_oran_FollowCrashPath_Nodes (0047C1DD): a piece of BroLvl_oran_FollowCrashPath (+0x18D); the path node part of BroLvl_oran_FollowCrashPath; the texts targetname; calls DynArray_ReserveIntNeg1_PROLOGUE, CRT_ftol2, ScrHandle_GetString2AE8, ScriptString_Release, ScriptString_FromText, Scr_Free; the script interface's 0x922AF0, 0x922268, 0x92298C, 0x9221D0; a loop
void BroLvl_oran_FollowCrashPath_Nodes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_0047C1DD;
loc_0047C1A6:
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0047C1A6 movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0047C1AF lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0047C1B3 cvttss2si ebx, xmm0
    if (!EvenParity(ua & ub)) {  // 0047C1B7 jp 0x0047C1BF
        c.ebx = R32(0x922EC0u);  // 0047C1B9 mov ebx, [0x00922EC0]
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 0047C1BF mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0047C1C3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0047C1C7 setnle al
    W32(c.esp + 0x10u, c.edi);  // 0047C1CA mov [esp+0x10], edi
    if (c.eax == c.ebp) goto loc_0047C2D7;  // 0047C1D0 jz 0x0047C2D7
    c.esi = 0x1u;  // 0047C1D6 mov esi, 0x01
    goto loc_0047C1E0;  // 0047C1DB jmp 0x0047C1E0
loc_0047C1DD:
    c.ecx = c.ecx;  // 0047C1DD lea ecx, [ecx]
loc_0047C1E0:
    c.eax = c.esi - 0x1u;  // 0047C1E0 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 0047C1E5 jnb 0x0047C1F0
        c.edx = R32(c.esp + 0x24u);  // 0047C1E7 mov edx, [esp+0x24]
        c.eax = c.edx + c.ebp * 1;  // 0047C1EB lea eax, [edx+ebp*1]
        goto loc_0047C205;  // 0047C1EE jmp 0x0047C205
    }
    c.eax = c.esi + 0x3u;  // 0047C1F0 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0047C1F3 push eax
    Push(c, c.esi);  // 0047C1F4 push esi
    c.ecx = c.esp + 0x2Cu;  // 0047C1F5 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045C4A0, 0x0047C1FE);  // 0047C1F9 call 0x0045C4A0
    c.ecx = R32(c.esp + 0x24u);  // 0047C1FE mov ecx, [esp+0x24]
    c.eax = c.ecx + c.ebp * 1;  // 0047C202 lea eax, [ecx+ebp*1]
loc_0047C205:
    c.edx = R32(c.eax);  // 0047C205 mov edx, [eax]
    Push(c, c.edx);  // 0047C207 push edx
    c.eax = c.esp + 0x4Cu;  // 0047C208 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0047C20C push eax
    CallAt(c, R32(0x922AF0u), 0x0047C213);  // 0047C20D call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0047C213 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0047C215 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047C219 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x78u);  // 0047C21C mov ecx, [esp+0x78]
    W32(c.esp + 0x3Cu, c.edx);  // 0047C220 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0047C224 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0047C227 push ecx
    c.edx = c.esp + 0x60u;  // 0047C228 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0047C22C push edx
    W32(c.esp + 0x48u, c.eax);  // 0047C22D mov [esp+0x48], eax
    CallAt(c, R32(0x922AF0u), 0x0047C237);  // 0047C231 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0047C237 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0047C239 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047C23D mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 0047C240 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0047C244 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 0047C247 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0047C24B push ecx
    c.edx = c.esp + 0x50u;  // 0047C24C lea edx, [esp+0x50]
    Push(c, c.edx);  // 0047C250 push edx
    W32(c.esp + 0x5Cu, c.eax);  // 0047C251 mov [esp+0x5C], eax
    CallAt(c, R32(0x922268u), 0x0047C25B);  // 0047C255 call [0x00922268]
    c.esp = c.esp + 0x18u;  // 0047C25B add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x0047C263);  // 0047C25E call 0x001F0BF4
    c.edi = c.eax;  // 0047C263 mov edi, eax
    c.eax = 0u;  // 0047C265 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ebx)) ? 1u : 0u);  // 0047C269 setl al
    if (c.eax == 0) goto loc_0047C2A0;  // 0047C26E jz 0x0047C2A0
    c.ecx = R32(c.esp + 0x2Cu);  // 0047C270 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 0047C274 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 0047C279 jnb 0x0047C283
        c.eax = R32(c.esp + 0x24u);  // 0047C27B mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 0047C27F add eax, ebp
        goto loc_0047C298;  // 0047C281 jmp 0x0047C298
    }
    c.ecx = c.esi + 0x3u;  // 0047C283 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0047C286 push ecx
    Push(c, c.esi);  // 0047C287 push esi
    c.ecx = c.esp + 0x2Cu;  // 0047C288 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045C4A0, 0x0047C291);  // 0047C28C call 0x0045C4A0
    c.edx = R32(c.esp + 0x24u);  // 0047C291 mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 0047C295 lea eax, [edx+ebp*1]
loc_0047C298:
    c.eax = R32(c.eax);  // 0047C298 mov eax, [eax]
    W32(c.esp + 0x10u, c.eax);  // 0047C29A mov [esp+0x10], eax
    c.ebx = c.edi;  // 0047C29E mov ebx, edi
loc_0047C2A0:
    c.ecx = R32(c.esp + 0x2Cu);  // 0047C2A0 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 0047C2A4 inc esi
    c.eax = 0u;  // 0047C2A5 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0047C2A7 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0047C2AA lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0047C2AF setl al
    if (c.eax != 0) goto loc_0047C1E0;  // 0047C2B4 jnz 0x0047C1E0
    c.eax = R32(c.esp + 0x10u);  // 0047C2BA mov eax, [esp+0x10]
    if (c.eax == 0xFFFFFFFFu) goto loc_0047C2D7;  // 0047C2C1 jz 0x0047C2D7
    Push(c, c.eax);  // 0047C2C3 push eax
    c.eax = R32(c.esp + 0x74u);  // 0047C2C4 mov eax, [esp+0x74]
    Push(c, 0x80044F23u);  // 0047C2C8 push 0x80044F23
    Push(c, c.eax);  // 0047C2CD push eax
    CallAt(c, R32(0x92298Cu), 0x0047C2D4);  // 0047C2CE call [0x0092298C]
    c.esp = c.esp + 0xCu;  // 0047C2D4 add esp, 0x0C
loc_0047C2D7:
    c.ecx = c.esp + 0x1Cu;  // 0047C2D7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0047C2DB push ecx
    c.ecx = c.esp + 0x74u;  // 0047C2DC lea ecx, [esp+0x74]
    CallAt(c, 0x00119BE0, 0x0047C2E5);  // 0047C2E0 call 0x00119BE0
    c.ecx = R32(c.eax);  // 0047C2E5 mov ecx, [eax]
    c.ebp = 0u;  // 0047C2E7 xor ebp, ebp
    ua = c.ecx; ub = c.ebp;
    c.ecx = c.esp + 0x1Cu;  // 0047C2EB lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0047C2EF setz bl
    CallAt(c, 0x0011D640, 0x0047C2F7);  // 0047C2F2 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) {  // 0047C2F9 jnz 0x0047C362
        Push(c, 0x82DDA8u);  // 0047C2FB push 0x82DDA8
        c.ecx = c.esp + 0x18u;  // 0047C300 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0047C309);  // 0047C304 call 0x0011EB50
        c.edx = c.esp + 0x20u;  // 0047C309 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0047C30D push edx
        c.ecx = c.esp + 0x74u;  // 0047C30E lea ecx, [esp+0x74]
        W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 0047C312 mov byte ptr [esp+0x6C], 0x05
        CallAt(c, 0x00119BE0, 0x0047C31C);  // 0047C317 call 0x00119BE0
        Push(c, c.ebp);  // 0047C31C push ebp
        Push(c, c.ebp);  // 0047C31D push ebp
        c.ecx = c.esp + 0x1Cu;  // 0047C31E lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0047C322 push ecx
        Push(c, c.eax);  // 0047C323 push eax
        W8(c.esp + 0x78u, uint8_t(0x6u));  // 0047C324 mov byte ptr [esp+0x78], 0x06
        CallAt(c, R32(0x9221D0u), 0x0047C32F);  // 0047C329 call [0x009221D0]
        c.esp = c.esp + 0x10u;  // 0047C32F add esp, 0x10
        c.ecx = c.esp + 0x20u;  // 0047C332 lea ecx, [esp+0x20]
        W32(c.esp + 0x70u, c.eax);  // 0047C336 mov [esp+0x70], eax
        W8(c.esp + 0x68u, uint8_t(0x5u));  // 0047C33A mov byte ptr [esp+0x68], 0x05
        CallAt(c, 0x0011D640, 0x0047C344);  // 0047C33F call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 0047C344 lea ecx, [esp+0x14]
        W8(c.esp + 0x68u, uint8_t(0x1u));  // 0047C348 mov byte ptr [esp+0x68], 0x01
        CallAt(c, 0x0011D640, 0x0047C352);  // 0047C34D call 0x0011D640
        LoadSS(c, 1, R32(0x922EACu));  // 0047C352 movss xmm1, dword ptr [0x00922EAC]
        c.edi = c.edi | 0xFFFFFFFFu;  // 0047C35A or edi, 0xFFFFFFFF
        goto loc_0047C1A6;  // 0047C35D jmp 0x0047C1A6
    }
    c.eax = R32(c.esp + 0x24u);  // 0047C362 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 0047C368 mov byte ptr [esp+0x68], 0x00
    if (ua != ub) {  // 0047C36D jz 0x0047C378
        Push(c, c.eax);  // 0047C36F push eax
        CallAt(c, 0x002F5E10, 0x0047C375);  // 0047C370 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0047C375 add esp, 0x04
    }
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 0047C378 mov dword ptr [esp+0x68], 0xFFFFFFFF
    c.ecx = c.esp + 0x74u;  // 0047C380 lea ecx, [esp+0x74]
    CallAt(c, 0x0011D640, 0x0047C389);  // 0047C384 call 0x0011D640
    c.ecx = R32(c.esp + 0x60u);  // 0047C389 mov ecx, [esp+0x60]
    c.ebx = Pop(c);  // 0047C38D pop ebx
    c.edi = Pop(c);  // 0047C38E pop edi
    c.esi = Pop(c);  // 0047C38F pop esi
    c.ebp = Pop(c);  // 0047C390 pop ebp
    W32(c.fs_base, c.ecx);  // 0047C391 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x5Cu;  // 0047C398 add esp, 0x5C
    return Ret(c);  // 0047C39B ret
}

// BroLvl_oran_StartRandomPairThreads (0047D850): entities paired at random (0x92222C, PtrArray_PushBack_ORAN) and a thread started for each pair (Scr_StartThread_ent_ent_hash_str_ent_ent_b_ORAN); calls DynArray_Resize4_PROLOGUE, PtrArray_PushBack_ORAN, Scr_StartThread_ent_ent_hash_str_ent_ent_b_ORAN, Scr_Free, ScriptString_Release; the script interface's 0x92222C; a loop; an SEH frame
void BroLvl_oran_StartRandomPairThreads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0047D850 push 0xFFFFFFFF
    Push(c, 0x340942u);  // 0047D852 push 0x340942
    c.eax = R32(c.fs_base);  // 0047D857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047D85D push eax
    W32(c.fs_base, c.esp);  // 0047D85E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0047D865 sub esp, 0x2C
    Push(c, c.ebx);  // 0047D868 push ebx
    Push(c, c.ebp);  // 0047D869 push ebp
    Push(c, c.esi);  // 0047D86A push esi
    Push(c, c.edi);  // 0047D86B push edi
    c.ebx = 0u;  // 0047D86C xor ebx, ebx
    W32(c.esp + 0x44u, c.ebx);  // 0047D86E mov [esp+0x44], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0047D872 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0047D876 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0047D87A mov [esp+0x2C], ebx
    Push(c, 0x4u);  // 0047D87E push 0x04
    Push(c, 0x1u);  // 0047D880 push 0x01
    c.ecx = c.esp + 0x2Cu;  // 0047D882 lea ecx, [esp+0x2C]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0047D886 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0045CAD0, 0x0047D890);  // 0047D88B call 0x0045CAD0
    c.ebp = R32(c.esp + 0x2Cu);  // 0047D890 mov ebp, [esp+0x2C]
    ua = c.ebp; ub = 0x1u;
    c.edi = R32(c.esp + 0x24u);  // 0047D897 mov edi, [esp+0x24]
    W32(c.edi, c.ebx);  // 0047D89B mov [edi], ebx
    if (ua <= ub) {  // 0047D89D jnbe 0x0047D8B4
        Push(c, 0x5u);  // 0047D89F push 0x05
        Push(c, 0x2u);  // 0047D8A1 push 0x02
        c.ecx = c.esp + 0x2Cu;  // 0047D8A3 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045CAD0, 0x0047D8AC);  // 0047D8A7 call 0x0045CAD0
        c.edi = R32(c.esp + 0x24u);  // 0047D8AC mov edi, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 0047D8B0 mov ebp, [esp+0x2C]
    }
    ua = c.ebp; ub = 0x2u;
    W32(c.edi + 0x4u, 0x1u);  // 0047D8B7 mov dword ptr [edi+0x04], 0x01
    if (ua <= ub) {  // 0047D8BE jnbe 0x0047D8D5
        Push(c, 0x6u);  // 0047D8C0 push 0x06
        Push(c, 0x3u);  // 0047D8C2 push 0x03
        c.ecx = c.esp + 0x2Cu;  // 0047D8C4 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045CAD0, 0x0047D8CD);  // 0047D8C8 call 0x0045CAD0
        c.edi = R32(c.esp + 0x24u);  // 0047D8CD mov edi, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 0047D8D1 mov ebp, [esp+0x2C]
    }
    ua = c.ebp; ub = 0x3u;
    W32(c.edi + 0x8u, 0x2u);  // 0047D8D8 mov dword ptr [edi+0x08], 0x02
    if (ua <= ub) {  // 0047D8DF jnbe 0x0047D8F6
        Push(c, 0x7u);  // 0047D8E1 push 0x07
        Push(c, 0x4u);  // 0047D8E3 push 0x04
        c.ecx = c.esp + 0x2Cu;  // 0047D8E5 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045CAD0, 0x0047D8EE);  // 0047D8E9 call 0x0045CAD0
        c.edi = R32(c.esp + 0x24u);  // 0047D8EE mov edi, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 0047D8F2 mov ebp, [esp+0x2C]
    }
    W32(c.edi + 0xCu, 0x3u);  // 0047D8F6 mov dword ptr [edi+0x0C], 0x03
    W32(c.esp + 0x30u, c.ebx);  // 0047D8FD mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 0047D901 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0047D905 mov [esp+0x38], ebx
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0047D909 mov byte ptr [esp+0x44], 0x02
    c.edi = c.edi;  // 0047D90E mov edi, edi
loc_0047D910:
    Push(c, c.ebp);  // 0047D910 push ebp
    CallAt(c, R32(0x92222Cu), 0x0047D917);  // 0047D911 call [0x0092222C]
    c.esi = c.eax;  // 0047D917 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0047D919 add esp, 0x04
    if (c.esi >= c.ebp) {  // 0047D91E jb 0x0047D939
        c.eax = c.esi + 0x4u;  // 0047D920 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0047D923 push eax
        c.ecx = c.esi + 0x1u;  // 0047D924 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0047D927 push ecx
        c.ecx = c.esp + 0x2Cu;  // 0047D928 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045CAD0, 0x0047D931);  // 0047D92C call 0x0045CAD0
        c.edi = R32(c.esp + 0x24u);  // 0047D931 mov edi, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 0047D935 mov ebp, [esp+0x2C]
    }
    c.eax = c.edi + c.esi * 4;  // 0047D939 lea eax, [edi+esi*4]
    Push(c, c.eax);  // 0047D93C push eax
    c.ecx = c.esp + 0x34u;  // 0047D93D lea ecx, [esp+0x34]
    CallAt(c, 0x004B1370, 0x0047D946);  // 0047D941 call 0x004B1370
    ua = c.esi; ub = c.ebp;
    c.edx = c.esi;  // 0047D948 mov edx, esi
    if (ua >= ub) goto loc_0047D981;  // 0047D94A jnb 0x0047D981
    c.ecx = c.edi + c.ebp * 4;  // 0047D94C lea ecx, [edi+ebp*4]
    ua = c.edi; ub = c.ecx;
    c.eax = c.edi;  // 0047D951 mov eax, edi
    if (ua == ub) goto loc_0047D981;  // 0047D953 jz 0x0047D981
loc_0047D955:
    if (c.edx != 0) {  // 0047D957 jz 0x0047D963
        c.eax = c.eax + 0x4u;  // 0047D959 add eax, 0x04
        c.edx = c.edx - 1u;  // 0047D95C dec edx
        if (c.eax != c.ecx) goto loc_0047D955;  // 0047D95F jnz 0x0047D955
        goto loc_0047D981;  // 0047D961 jmp 0x0047D981
    }
    if (c.eax == c.ecx) goto loc_0047D981;  // 0047D965 jz 0x0047D981
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 0047D967 add ecx, 0xFFFFFFFC
    if (c.eax == c.ecx) goto loc_0047D97C;  // 0047D96C jz 0x0047D97C
    c.edi = c.edi;  // 0047D96E mov edi, edi
loc_0047D970:
    c.edx = R32(c.eax + 0x4u);  // 0047D970 mov edx, [eax+0x04]
    W32(c.eax, c.edx);  // 0047D973 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 0047D975 add eax, 0x04
    if (c.eax != c.ecx) goto loc_0047D970;  // 0047D97A jnz 0x0047D970
loc_0047D97C:
    c.ebp = c.ebp - 1u;  // 0047D97C dec ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0047D97D mov [esp+0x2C], ebp
loc_0047D981:
    c.ebx = c.ebx + 1u;  // 0047D981 inc ebx
    c.eax = 0u;  // 0047D982 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x3u)) ? 1u : 0u);  // 0047D987 setl al
    if (c.eax != 0) goto loc_0047D910;  // 0047D98C jnz 0x0047D910
    if (int32_t(c.ebp) == 0) {  // 0047D990 jnbe 0x0047D9A3
        Push(c, 0x4u);  // 0047D992 push 0x04
        Push(c, 0x1u);  // 0047D994 push 0x01
        c.ecx = c.esp + 0x2Cu;  // 0047D996 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045CAD0, 0x0047D99F);  // 0047D99A call 0x0045CAD0
        c.edi = R32(c.esp + 0x24u);  // 0047D99F mov edi, [esp+0x24]
    }
    Push(c, c.edi);  // 0047D9A3 push edi
    c.ecx = c.esp + 0x34u;  // 0047D9A4 lea ecx, [esp+0x34]
    CallAt(c, 0x004B1370, 0x0047D9AD);  // 0047D9A8 call 0x004B1370
    c.eax = R32(0x921D04u);  // 0047D9AD mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0047D9B4 jz 0x0047D9BB
        c.ebp = c.eax + 0x4u;  // 0047D9B6 lea ebp, [eax+0x04]
        goto loc_0047D9BD;  // 0047D9B9 jmp 0x0047D9BD
    }
    c.ebp = 0u;  // 0047D9BB xor ebp, ebp
loc_0047D9BD:
    if (R32(c.esp + 0x38u) <= 0x3u) {  // 0047D9C2 jnbe 0x0047D9D1
        Push(c, 0x7u);  // 0047D9C4 push 0x07
        Push(c, 0x4u);  // 0047D9C6 push 0x04
        c.ecx = c.esp + 0x38u;  // 0047D9C8 lea ecx, [esp+0x38]
        CallAt(c, 0x0045CAD0, 0x0047D9D1);  // 0047D9CC call 0x0045CAD0
    }
    c.esi = R32(c.esp + 0x30u);  // 0047D9D1 mov esi, [esp+0x30]
    c.eax = R32(c.esi + 0xCu);  // 0047D9D5 mov eax, [esi+0x0C]
    W32(c.esp + 0x10u, c.eax);  // 0047D9D8 mov [esp+0x10], eax
    if (R32(c.esp + 0x38u) <= 0x2u) {  // 0047D9E1 jnbe 0x0047D9F4
        Push(c, 0x6u);  // 0047D9E3 push 0x06
        Push(c, 0x3u);  // 0047D9E5 push 0x03
        c.ecx = c.esp + 0x38u;  // 0047D9E7 lea ecx, [esp+0x38]
        CallAt(c, 0x0045CAD0, 0x0047D9F0);  // 0047D9EB call 0x0045CAD0
        c.esi = R32(c.esp + 0x30u);  // 0047D9F0 mov esi, [esp+0x30]
    }
    ua = R32(c.esp + 0x38u); ub = 0x1u;
    c.ecx = R32(c.esi + 0x8u);  // 0047D9F9 mov ecx, [esi+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 0047D9FC mov [esp+0x14], ecx
    if (ua <= ub) {  // 0047DA00 jnbe 0x0047DA13
        Push(c, 0x5u);  // 0047DA02 push 0x05
        Push(c, 0x2u);  // 0047DA04 push 0x02
        c.ecx = c.esp + 0x38u;  // 0047DA06 lea ecx, [esp+0x38]
        CallAt(c, 0x0045CAD0, 0x0047DA0F);  // 0047DA0A call 0x0045CAD0
        c.esi = R32(c.esp + 0x30u);  // 0047DA0F mov esi, [esp+0x30]
    }
    c.eax = R32(c.esp + 0x38u);  // 0047DA13 mov eax, [esp+0x38]
    ua = c.eax;
    c.edx = R32(c.esi + 0x4u);  // 0047DA19 mov edx, [esi+0x04]
    W32(c.esp + 0x18u, c.edx);  // 0047DA1C mov [esp+0x18], edx
    if (int32_t(ua) == 0) {  // 0047DA20 jnbe 0x0047DA33
        Push(c, 0x4u);  // 0047DA22 push 0x04
        Push(c, 0x1u);  // 0047DA24 push 0x01
        c.ecx = c.esp + 0x38u;  // 0047DA26 lea ecx, [esp+0x38]
        CallAt(c, 0x0045CAD0, 0x0047DA2F);  // 0047DA2A call 0x0045CAD0
        c.esi = R32(c.esp + 0x30u);  // 0047DA2F mov esi, [esp+0x30]
    }
    c.eax = R32(c.esi);  // 0047DA33 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 0047DA35 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0047DA39 push ecx
    W32(c.esp + 0x20u, c.eax);  // 0047DA3A mov [esp+0x20], eax
    c.edx = c.esp + 0x18u;  // 0047DA3E lea edx, [esp+0x18]
    Push(c, c.edx);  // 0047DA42 push edx
    c.eax = c.esp + 0x20u;  // 0047DA43 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0047DA47 push eax
    c.ecx = c.esp + 0x28u;  // 0047DA48 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0047DA4C push ecx
    c.edx = c.esp + 0x60u;  // 0047DA4D lea edx, [esp+0x60]
    Push(c, c.edx);  // 0047DA51 push edx
    c.eax = c.esp + 0x60u;  // 0047DA52 lea eax, [esp+0x60]
    Push(c, c.eax);  // 0047DA56 push eax
    Push(c, c.ecx);  // 0047DA57 push ecx
    c.ecx = R32(c.ebp);  // 0047DA58 mov ecx, [ebp]
    c.eax = c.esp;  // 0047DA5B mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0047DA5D mov [esp+0x3C], esp
    Push(c, 0x4742A0u);  // 0047DA61 push 0x4742A0
    Push(c, 0x0u);  // 0047DA66 push 0x00
    Push(c, 0x0u);  // 0047DA68 push 0x00
    Push(c, 0x0u);  // 0047DA6A push 0x00
    Push(c, 0x0u);  // 0047DA6C push 0x00
    W32(c.eax, c.ecx);  // 0047DA6E mov [eax], ecx
    CallAt(c, 0x004B07B0, 0x0047DA75);  // 0047DA70 call 0x004B07B0
    Push(c, c.esi);  // 0047DA75 push esi
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0047DA76 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x002F5E10, 0x0047DA80);  // 0047DA7B call 0x002F5E10
    c.esp = c.esp + 0x34u;  // 0047DA80 add esp, 0x34
    ua = c.edi;
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0047DA85 mov byte ptr [esp+0x44], 0x00
    if (ua != 0) {  // 0047DA8A jz 0x0047DA95
        Push(c, c.edi);  // 0047DA8C push edi
        CallAt(c, 0x002F5E10, 0x0047DA92);  // 0047DA8D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0047DA92 add esp, 0x04
    }
    c.ecx = c.esp + 0x4Cu;  // 0047DA95 lea ecx, [esp+0x4C]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0047DA99 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047DAA6);  // 0047DAA1 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 0047DAA6 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 0047DAAA pop edi
    c.esi = Pop(c);  // 0047DAAB pop esi
    c.ebp = Pop(c);  // 0047DAAC pop ebp
    W32(c.fs_base, c.ecx);  // 0047DAAD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047DAB4 pop ebx
    c.esp = c.esp + 0x38u;  // 0047DAB5 add esp, 0x38
    return Ret(c);  // 0047DAB8 ret
}

// BroLvl_oran_Event2AxisGroup2 (00484570): the event2_axis_group2 members spawned by number (Scr_StartThread_ent_str_str_u_u_ORAN) and threads started on the valid ones; the texts event2_axis_group2; calls ScriptString_FromText, ScriptString_FromRep, ScrString_FromInt, ScriptString_Concat, Scr_StartThread_ent_str_str_u_u_ORAN, ScriptString_Release, DynArray_Resize, ScrField_hce29c482; the script interface's 0x922214, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_oran_Event2AxisGroup2(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00484570 push 0xFFFFFFFF
    Push(c, 0x340F3Cu);  // 00484572 push 0x340F3C
    c.eax = R32(c.fs_base);  // 00484577 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048457D push eax
    W32(c.fs_base, c.esp);  // 0048457E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00484585 sub esp, 0x1C
    Push(c, c.ebx);  // 00484588 push ebx
    Push(c, c.ebp);  // 00484589 push ebp
    Push(c, c.esi);  // 0048458A push esi
    Push(c, c.edi);  // 0048458B push edi
    Push(c, 0x7F892Cu);  // 0048458C push 0x7F892C
    c.ecx = c.esp + 0x14u;  // 00484591 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048459A);  // 00484595 call 0x0011EB50
    c.edi = R32(0x921D04u);  // 0048459A mov edi, [0x00921D04]
    ua = c.edi;
    W32(c.esp + 0x34u, 0x0u);  // 004845A2 mov dword ptr [esp+0x34], 0x00
    if (ua != 0) {  // 004845AA jz 0x004845B1
        c.edi = c.edi + 0x4u;  // 004845AC add edi, 0x04
        goto loc_004845B3;  // 004845AF jmp 0x004845B3
    }
    c.edi = 0u;  // 004845B1 xor edi, edi
loc_004845B3:
    Push(c, 0x0u);  // 004845B3 push 0x00
    c.ecx = c.esp + 0x28u;  // 004845B5 lea ecx, [esp+0x28]
    CallAt(c, 0x0011D5D0, 0x004845BE);  // 004845B9 call 0x0011D5D0
    c.esi = c.eax;  // 004845BE mov esi, eax
    c.eax = R32(c.esp + 0x40u);  // 004845C0 mov eax, [esp+0x40]
    c.eax = c.eax - 1u;  // 004845C4 dec eax
    Push(c, c.eax);  // 004845C5 push eax
    c.ecx = c.esp + 0x24u;  // 004845C6 lea ecx, [esp+0x24]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 004845CA mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011DED0, 0x004845D4);  // 004845CF call 0x0011DED0
    Push(c, c.eax);  // 004845D4 push eax
    c.ecx = c.esp + 0x14u;  // 004845D5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004845D9 push ecx
    c.edx = c.esp + 0x24u;  // 004845DA lea edx, [esp+0x24]
    SetLow8(c.ebx, 0x2u);  // 004845DE mov bl, 0x02
    Push(c, c.edx);  // 004845E0 push edx
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 004845E1 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011E340, 0x004845EA);  // 004845E5 call 0x0011E340
    c.esp = c.esp + 0xCu;  // 004845EA add esp, 0x0C
    LoadSS(c, 0, R32(0x83EB20u));  // 004845ED movss xmm0, dword ptr [0x0083EB20]
    c.ecx = c.esp + 0x14u;  // 004845F5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004845F9 push ecx
    c.edx = c.esp + 0x1Cu;  // 004845FA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004845FE push edx
    Push(c, c.esi);  // 004845FF push esi
    Push(c, c.eax);  // 00484600 push eax
    Push(c, c.ecx);  // 00484601 push ecx
    c.ecx = R32(c.edi);  // 00484602 mov ecx, [edi]
    c.eax = c.esp;  // 00484604 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00484606 mov [esp+0x3C], esp
    Push(c, 0x4806C0u);  // 0048460A push 0x4806C0
    Push(c, 0x0u);  // 0048460F push 0x00
    Push(c, 0x0u);  // 00484611 push 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00484613 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00484619 movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x0u);  // 00484621 push 0x00
    Push(c, 0x0u);  // 00484623 push 0x00
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 00484625 mov byte ptr [esp+0x5C], 0x03
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0048462A movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 00484630 mov [eax], ecx
    CallAt(c, 0x004B0A50, 0x00484637);  // 00484632 call 0x004B0A50
    c.esp = c.esp + 0x28u;  // 00484637 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 0048463A lea ecx, [esp+0x1C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0048463E mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00484647);  // 00484642 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00484647 lea ecx, [esp+0x20]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0048464B mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x00484655);  // 00484650 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00484655 lea ecx, [esp+0x24]
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 00484659 mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x00484663);  // 0048465E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00484663 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00484667 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00484674);  // 0048466F call 0x0011D640
    c.edx = R32(0x921D04u);  // 00484674 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x8FCu);  // 0048467A mov eax, [edx+0x8FC]
    if (int32_t(c.eax) <= 0) goto loc_00484797;  // 00484682 jle 0x00484797
    c.ebx = 0u;  // 00484688 xor ebx, ebx
    c.ebp = 0x1u;  // 0048468A mov ebp, 0x01
    W32(c.esp + 0x10u, c.eax);  // 0048468F mov [esp+0x10], eax
loc_00484693:
    c.esi = R32(0x921D04u);  // 00484693 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8FCu);  // 00484699 mov eax, [esi+0x8FC]
    c.esi = c.esi + 0x8F4u;  // 0048469F add esi, 0x8F4
    c.edi = c.ebp - 0x1u;  // 004846A5 lea edi, [ebp-0x01]
    if (c.edi >= c.eax) {  // 004846AA jb 0x004846B8
        c.eax = c.ebp + 0x3u;  // 004846AC lea eax, [ebp+0x03]
        Push(c, c.eax);  // 004846AF push eax
        Push(c, c.ebp);  // 004846B0 push ebp
        c.ecx = c.esi;  // 004846B1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004846B8);  // 004846B3 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004846B8 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 004846BA mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004846BD add eax, ebx
    Push(c, c.ecx);  // 004846BF push ecx
    CallAt(c, R32(0x922214u), 0x004846C6);  // 004846C0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004846C6 add esp, 0x04
    if (c.eax == 0) goto loc_00484784;  // 004846CB jz 0x00484784
    c.esi = R32(0x921D04u);  // 004846D1 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8FCu);  // 004846D7 mov eax, [esi+0x8FC]
    c.esi = c.esi + 0x8F4u;  // 004846DD add esi, 0x8F4
    if (c.edi >= c.eax) {  // 004846E5 jb 0x004846F3
        c.edx = c.ebp + 0x3u;  // 004846E7 lea edx, [ebp+0x03]
        Push(c, c.edx);  // 004846EA push edx
        Push(c, c.ebp);  // 004846EB push ebp
        c.ecx = c.esi;  // 004846EC mov ecx, esi
        CallAt(c, 0x00015A90, 0x004846F3);  // 004846EE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004846F3 mov eax, [esi]
    Push(c, c.ecx);  // 004846F5 push ecx
    c.eax = c.eax + c.ebx;  // 004846F6 add eax, ebx
    c.eax = R32(c.eax);  // 004846F8 mov eax, [eax]
    c.ecx = c.esp;  // 004846FA mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004846FC mov [esp+0x2C], esp
    W32(c.ecx, c.eax);  // 00484700 mov [ecx], eax
    CallAt(c, 0x0018F890, 0x00484707);  // 00484702 call 0x0018F890
    c.ecx = R32(c.esp + 0x44u);  // 00484707 mov ecx, [esp+0x44]
    c.edx = R32(c.eax);  // 0048470B mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 0048470D add esp, 0x04
    if (c.edx != c.ecx) goto loc_00484784;  // 00484712 jnz 0x00484784
    c.eax = R32(0x921D04u);  // 00484714 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0048471B jz 0x00484722
        c.edi = c.eax + 0x4u;  // 0048471D lea edi, [eax+0x04]
        goto loc_00484724;  // 00484720 jmp 0x00484724
    }
    c.edi = 0u;  // 00484722 xor edi, edi
loc_00484724:
    c.ecx = R32(c.eax + 0x8FCu);  // 00484724 mov ecx, [eax+0x8FC]
    c.esi = c.eax + 0x8F4u;  // 0048472A lea esi, [eax+0x8F4]
    c.eax = c.ebp - 0x1u;  // 00484730 lea eax, [ebp-0x01]
    if (c.eax >= c.ecx) {  // 00484735 jb 0x00484743
        c.edx = c.ebp + 0x3u;  // 00484737 lea edx, [ebp+0x03]
        Push(c, c.edx);  // 0048473A push edx
        Push(c, c.ebp);  // 0048473B push ebp
        c.ecx = c.esi;  // 0048473C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00484743);  // 0048473E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00484743 mov esi, [esi]
    c.edi = R32(c.edi);  // 00484745 mov edi, [edi]
    Push(c, 0x10u);  // 00484747 push 0x10
    c.esi = c.esi + c.ebx;  // 00484749 add esi, ebx
    CallAt(c, R32(0x922928u), 0x00484751);  // 0048474B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00484751 add esp, 0x04
    if (c.eax != 0) {  // 00484756 jz 0x0048476F
        W32(c.eax, 0x7F4A28u);  // 00484758 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x476CC0u);  // 0048475E mov dword ptr [eax+0x04], 0x476CC0
        W32(c.eax + 0x8u, c.edi);  // 00484765 mov [eax+0x08], edi
        c.ecx = R32(c.esi);  // 00484768 mov ecx, [esi]
        W32(c.eax + 0xCu, c.ecx);  // 0048476A mov [eax+0x0C], ecx
        goto loc_00484771;  // 0048476D jmp 0x00484771
    }
    c.eax = 0u;  // 0048476F xor eax, eax
loc_00484771:
    Push(c, 0x0u);  // 00484771 push 0x00
    Push(c, c.eax);  // 00484773 push eax
    Push(c, c.edi);  // 00484774 push edi
    Push(c, 0x0u);  // 00484775 push 0x00
    Push(c, 0x0u);  // 00484777 push 0x00
    Push(c, 0x0u);  // 00484779 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00484781);  // 0048477B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00484781 add esp, 0x18
loc_00484784:
    c.eax = R32(c.esp + 0x10u);  // 00484784 mov eax, [esp+0x10]
    c.ebp = c.ebp + 1u;  // 00484788 inc ebp
    c.ebx = c.ebx + 0x4u;  // 00484789 add ebx, 0x04
    c.eax = c.eax - 1u;  // 0048478C dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 0048478D mov [esp+0x10], eax
    if (ua != 0) goto loc_00484693;  // 00484791 jnz 0x00484693
loc_00484797:
    c.ecx = R32(c.esp + 0x2Cu);  // 00484797 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 0048479B pop edi
    c.esi = Pop(c);  // 0048479C pop esi
    c.ebp = Pop(c);  // 0048479D pop ebp
    W32(c.fs_base, c.ecx);  // 0048479E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004847A5 pop ebx
    c.esp = c.esp + 0x28u;  // 004847A6 add esp, 0x28
    return Ret(c);  // 004847A9 ret
}

// BroLvl_oran_RemoveVehicleByName (00485F70): the level's vehicle array searched by name and model hash (0x53C4DEA5, 0x067D3085); the vehicle unloaded (BroLvl_oran_Fn485080), deleted and erased from the array; calls DynArray_Resize, ScrHandle_GetString2B50, ScriptString_EqualsString, ScriptString_Release, ScrHandle_GetString2B28, Scr_HashScriptString, BroLvl_oran_Fn485080, PtrArray_EraseAt_ORAN; the script interface's 0x922540; a loop; an SEH frame
void BroLvl_oran_RemoveVehicleByName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00485F70 push 0xFFFFFFFF
    Push(c, 0x3411F4u);  // 00485F72 push 0x3411F4
    c.eax = R32(c.fs_base);  // 00485F77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00485F7D push eax
    W32(c.fs_base, c.esp);  // 00485F7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00485F85 sub esp, 0x14
    Push(c, c.ebx);  // 00485F88 push ebx
    Push(c, c.ebp);  // 00485F89 push ebp
    Push(c, c.esi);  // 00485F8A push esi
    Push(c, c.edi);  // 00485F8B push edi
    c.edi = R32(0x921D04u);  // 00485F8C mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x798u);  // 00485F92 mov eax, [edi+0x798]
    c.ebp = 0u;  // 00485F98 xor ebp, ebp
    c.ecx = 0u;  // 00485F9A xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00485F9E setnle cl
    W32(c.esp + 0x2Cu, c.ebp);  // 00485FA1 mov [esp+0x2C], ebp
    c.eax = c.ecx;  // 00485FA5 mov eax, ecx
    if (c.eax == c.ebp) goto loc_00486197;  // 00485FA9 jz 0x00486197
    W32(c.esp + 0x10u, 0x1u);  // 00485FAF mov dword ptr [esp+0x10], 0x01
    W32(c.esp + 0x14u, 0x4u);  // 00485FB7 mov dword ptr [esp+0x14], 0x04
loc_00485FC0:
    c.eax = R32(c.edi + 0x798u);  // 00485FC0 mov eax, [edi+0x798]
    c.edi = c.edi + 0x790u;  // 00485FC6 add edi, 0x790
    if (c.ebp >= c.eax) {  // 00485FCE jb 0x00485FE1
        c.edx = R32(c.esp + 0x14u);  // 00485FD0 mov edx, [esp+0x14]
        c.eax = R32(c.esp + 0x10u);  // 00485FD4 mov eax, [esp+0x10]
        Push(c, c.edx);  // 00485FD8 push edx
        Push(c, c.eax);  // 00485FD9 push eax
        c.ecx = c.edi;  // 00485FDA mov ecx, edi
        CallAt(c, 0x00015A90, 0x00485FE1);  // 00485FDC call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 00485FE1 mov ecx, [edi]
    c.edx = c.esp + 0x18u;  // 00485FE3 lea edx, [esp+0x18]
    c.esi = c.ebp * 4;  // 00485FE7 lea esi, [ebp*4]
    c.ecx = c.ecx + c.esi;  // 00485FEE add ecx, esi
    Push(c, c.edx);  // 00485FF0 push edx
    CallAt(c, 0x00119EF0, 0x00485FF6);  // 00485FF1 call 0x00119EF0
    c.ecx = c.esp + 0x34u;  // 00485FF6 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00485FFA push ecx
    Push(c, c.eax);  // 00485FFB push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00485FFC mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D820, 0x00486006);  // 00486001 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00486006 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00486009 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0048600D mov bl, al
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0048600F mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00486019);  // 00486014 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = R32(c.esp + 0x14u);  // 0048601B mov ebx, [esp+0x14]
    if (ua == 0) goto loc_0048616B;  // 0048601F jz 0x0048616B
    c.edi = R32(0x921D04u);  // 00486025 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x798u);  // 0048602B mov eax, [edi+0x798]
    c.edi = c.edi + 0x790u;  // 00486031 add edi, 0x790
    if (c.ebp >= c.eax) {  // 00486039 jb 0x00486048
        c.edx = R32(c.esp + 0x10u);  // 0048603B mov edx, [esp+0x10]
        Push(c, c.ebx);  // 0048603F push ebx
        Push(c, c.edx);  // 00486040 push edx
        c.ecx = c.edi;  // 00486041 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00486048);  // 00486043 call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 00486048 mov ecx, [edi]
    c.eax = c.esp + 0x1Cu;  // 0048604A lea eax, [esp+0x1C]
    c.ecx = c.ecx + c.esi;  // 0048604E add ecx, esi
    Push(c, c.eax);  // 00486050 push eax
    CallAt(c, 0x00119DE0, 0x00486056);  // 00486051 call 0x00119DE0
    Push(c, c.eax);  // 00486056 push eax
    c.ecx = c.esp + 0x24u;  // 00486057 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0048605B push ecx
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 0048605C mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D8B0, 0x00486066);  // 00486061 call 0x0011D8B0
    c.edi = R32(c.eax);  // 00486066 mov edi, [eax]
    c.esp = c.esp + 0x8u;  // 00486068 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0048606B lea ecx, [esp+0x1C]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0048606F mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00486079);  // 00486074 call 0x0011D640
    if (c.edi == 0x53C4DEA5u) {  // 0048607F jnz 0x004860B1
        c.edi = R32(0x921D04u);  // 00486081 mov edi, [0x00921D04]
        c.eax = R32(c.edi + 0x798u);  // 00486087 mov eax, [edi+0x798]
        c.edi = c.edi + 0x790u;  // 0048608D add edi, 0x790
        if (c.ebp >= c.eax) {  // 00486095 jb 0x004860A4
            c.edx = R32(c.esp + 0x10u);  // 00486097 mov edx, [esp+0x10]
            Push(c, c.ebx);  // 0048609B push ebx
            Push(c, c.edx);  // 0048609C push edx
            c.ecx = c.edi;  // 0048609D mov ecx, edi
            CallAt(c, 0x00015A90, 0x004860A4);  // 0048609F call 0x00015A90
        }
        c.eax = R32(c.edi);  // 004860A4 mov eax, [edi]
        c.eax = c.eax + c.esi;  // 004860A6 add eax, esi
        c.eax = R32(c.eax);  // 004860A8 mov eax, [eax]
        Push(c, c.ecx);  // 004860AA push ecx
        c.ecx = c.esp;  // 004860AB mov ecx, esp
        W32(c.ecx, c.eax);  // 004860AD mov [ecx], eax
        goto loc_004860E8;  // 004860AF jmp 0x004860E8
    }
    if (c.edi != 0x67D3085u) goto loc_004860F4;  // 004860B7 jnz 0x004860F4
    c.edi = R32(0x921D04u);  // 004860B9 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x798u);  // 004860BF mov eax, [edi+0x798]
    c.edi = c.edi + 0x790u;  // 004860C5 add edi, 0x790
    if (c.ebp >= c.eax) {  // 004860CD jb 0x004860DC
        c.ecx = R32(c.esp + 0x10u);  // 004860CF mov ecx, [esp+0x10]
        Push(c, c.ebx);  // 004860D3 push ebx
        Push(c, c.ecx);  // 004860D4 push ecx
        c.ecx = c.edi;  // 004860D5 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004860DC);  // 004860D7 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004860DC mov eax, [edi]
    c.edx = R32(c.eax + c.esi * 1);  // 004860DE mov edx, [eax+esi*1]
    c.eax = c.eax + c.esi;  // 004860E1 add eax, esi
    Push(c, c.ecx);  // 004860E3 push ecx
    c.ecx = c.esp;  // 004860E4 mov ecx, esp
    W32(c.ecx, c.edx);  // 004860E6 mov [ecx], edx
loc_004860E8:
    W32(c.esp + 0x18u, c.esp);  // 004860E8 mov [esp+0x18], esp
    CallAt(c, 0x00485080, 0x004860F1);  // 004860EC call 0x00485080
    c.esp = c.esp + 0x4u;  // 004860F1 add esp, 0x04
loc_004860F4:
    c.edi = R32(0x921D04u);  // 004860F4 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x798u);  // 004860FA mov eax, [edi+0x798]
    c.edi = c.edi + 0x790u;  // 00486100 add edi, 0x790
    if (c.ebp >= c.eax) {  // 00486108 jb 0x00486117
        c.eax = R32(c.esp + 0x10u);  // 0048610A mov eax, [esp+0x10]
        Push(c, c.ebx);  // 0048610E push ebx
        Push(c, c.eax);  // 0048610F push eax
        c.ecx = c.edi;  // 00486110 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00486117);  // 00486112 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00486117 mov eax, [edi]
    c.eax = c.eax + c.esi;  // 00486119 add eax, esi
    c.eax = R32(c.eax);  // 0048611B mov eax, [eax]
    Push(c, c.eax);  // 0048611D push eax
    CallAt(c, R32(0x922540u), 0x00486124);  // 0048611E call [0x00922540]
    c.ecx = R32(0x921D04u);  // 00486124 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x798u);  // 0048612A mov edx, [ecx+0x798]
    c.ecx = c.ecx + 0x790u;  // 00486130 add ecx, 0x790
    c.esp = c.esp + 0x4u;  // 00486136 add esp, 0x04
    ua = c.ebp; ub = c.edx;
    c.esi = c.ebp;  // 0048613B mov esi, ebp
    if (ua >= ub) goto loc_00486160;  // 0048613D jnb 0x00486160
    c.eax = R32(c.ecx);  // 0048613F mov eax, [ecx]
    c.edx = c.eax + c.edx * 4;  // 00486141 lea edx, [eax+edx*4]
    if (c.eax == c.edx) goto loc_00486160;  // 00486146 jz 0x00486160
loc_00486148:
    if (c.esi != 0) {  // 0048614A jz 0x00486156
        c.eax = c.eax + 0x4u;  // 0048614C add eax, 0x04
        c.esi = c.esi - 1u;  // 0048614F dec esi
        if (c.eax != c.edx) goto loc_00486148;  // 00486152 jnz 0x00486148
        goto loc_00486160;  // 00486154 jmp 0x00486160
    }
    if (c.eax == c.edx) goto loc_00486160;  // 00486158 jz 0x00486160
    Push(c, c.eax);  // 0048615A push eax
    CallAt(c, 0x004AFB70, 0x00486160);  // 0048615B call 0x004AFB70
loc_00486160:
    c.eax = R32(c.esp + 0x10u);  // 00486160 mov eax, [esp+0x10]
    c.ebp = c.ebp - 1u;  // 00486164 dec ebp
    c.ebx = c.ebx - 1u;  // 00486165 dec ebx
    c.eax = c.eax - 1u;  // 00486166 dec eax
    W32(c.esp + 0x10u, c.eax);  // 00486167 mov [esp+0x10], eax
loc_0048616B:
    c.esi = R32(c.esp + 0x10u);  // 0048616B mov esi, [esp+0x10]
    c.edi = R32(0x921D04u);  // 0048616F mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x798u);  // 00486175 mov eax, [edi+0x798]
    c.ebp = c.ebp + 1u;  // 0048617B inc ebp
    c.ebx = c.ebx + 1u;  // 0048617C inc ebx
    c.ecx = 0u;  // 0048617D xor ecx, ecx
    c.esi = c.esi + 1u;  // 0048617F inc esi
    SetLow8(c.ecx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 00486182 setl cl
    W32(c.esp + 0x14u, c.ebx);  // 00486185 mov [esp+0x14], ebx
    W32(c.esp + 0x10u, c.esi);  // 00486189 mov [esp+0x10], esi
    c.eax = c.ecx;  // 0048618D mov eax, ecx
    if (c.eax != 0) goto loc_00485FC0;  // 00486191 jnz 0x00485FC0
loc_00486197:
    c.ecx = c.esp + 0x34u;  // 00486197 lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0048619B mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004861A8);  // 004861A3 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 004861A8 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 004861AC pop edi
    c.esi = Pop(c);  // 004861AD pop esi
    c.ebp = Pop(c);  // 004861AE pop ebp
    W32(c.fs_base, c.ecx);  // 004861AF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004861B6 pop ebx
    c.esp = c.esp + 0x20u;  // 004861B7 add esp, 0x20
    return Ret(c);  // 004861BA ret
}

// BroLvl_oran_Event6PlaneCrash (004882C0): the texts targetname, event6_planes_, event6_crash_path; calls ScriptString_FromText, ScrString_AppendInt, ScrArray_AppendList, ScriptString_Release, DynArray_ReserveIntNeg1_PROLOGUE, BroLvl_oran_Fn4B1AD0, ScriptString_Copy, BroLvl_oran_FollowCrashPath, Scr_Free; the script interface's 0x92222C; a loop; an SEH frame
void BroLvl_oran_Event6PlaneCrash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004882C0 push 0xFFFFFFFF
    Push(c, 0x341250u);  // 004882C2 push 0x341250
    c.eax = R32(c.fs_base);  // 004882C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004882CD push eax
    W32(c.fs_base, c.esp);  // 004882CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 004882D5 sub esp, 0x28
    c.eax = R32(0x921D04u);  // 004882D8 mov eax, [0x00921D04]
    Push(c, c.ebx);  // 004882DD push ebx
    Push(c, c.ebp);  // 004882DE push ebp
    Push(c, c.esi);  // 004882DF push esi
    c.esi = 0u;  // 004882E0 xor esi, esi
    W32(c.eax + 0x8BCu, 0x6u);  // 004882E2 mov dword ptr [eax+0x8BC], 0x06
    Push(c, c.edi);  // 004882EC push edi
    W32(c.esp + 0x2Cu, c.esi);  // 004882ED mov [esp+0x2C], esi
    W32(c.esp + 0x30u, c.esi);  // 004882F1 mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.esi);  // 004882F5 mov [esp+0x34], esi
    Push(c, 0x82DDA8u);  // 004882F9 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004882FE lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.esi);  // 00488302 mov [esp+0x44], esi
    CallAt(c, 0x0011EB50, 0x0048830B);  // 00488306 call 0x0011EB50
    Push(c, c.esi);  // 0048830B push esi
    c.ecx = c.esp + 0x20u;  // 0048830C lea ecx, [esp+0x20]
    Push(c, 0x7FAB2Cu);  // 00488310 push 0x7FAB2C
    Push(c, c.ecx);  // 00488315 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00488316 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011A7D0, 0x00488320);  // 0048831B call 0x0011A7D0
    c.edx = c.esp + 0x38u;  // 00488320 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00488324 push edx
    c.ecx = c.esp + 0x24u;  // 00488325 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00488329 push ecx
    Push(c, c.eax);  // 0048832A push eax
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 0048832B mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011F320, 0x00488335);  // 00488330 call 0x0011F320
    c.esp = c.esp + 0x18u;  // 00488335 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00488338 lea ecx, [esp+0x1C]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0048833C mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x00488346);  // 00488341 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00488346 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 0048834A mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x00488354);  // 0048834F call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 00488354 mov eax, [esp+0x34]
    if (c.eax == c.esi) goto loc_0048857B;  // 0048835A jz 0x0048857B
loc_00488360:
    c.ecx = 0u;  // 00488360 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00488364 setnle cl
    if (c.ecx == 0) goto loc_004884A4;  // 00488369 jz 0x004884A4
    c.ecx = c.esi + c.esi * 2;  // 0048836F lea ecx, [esi+esi*2]
    c.ecx = c.ecx << 3u;  // 00488372 shl ecx, 0x03
    W32(c.esp + 0x18u, c.ecx);  // 00488375 mov [esp+0x18], ecx
    c.ebx = 0u;  // 00488379 xor ebx, ebx
    c.ebp = 0x1u;  // 0048837B mov ebp, 0x01
loc_00488380:
    c.ecx = c.ebp - 0x1u;  // 00488380 lea ecx, [ebp-0x01]
    if (c.ecx >= c.eax) {  // 00488385 jb 0x00488395
        c.ecx = c.ebp + 0x3u;  // 00488387 lea ecx, [ebp+0x03]
        Push(c, c.ecx);  // 0048838A push ecx
        Push(c, c.ebp);  // 0048838B push ebp
        c.ecx = c.esp + 0x34u;  // 0048838C lea ecx, [esp+0x34]
        CallAt(c, 0x0045C4A0, 0x00488395);  // 00488390 call 0x0045C4A0
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00488395 mov edx, [esp+0x2C]
    c.edi = R32(0x921D04u);  // 00488399 mov edi, [0x00921D04]
    c.eax = c.ebx + c.edx * 1;  // 0048839F lea eax, [ebx+edx*1]
    c.edi = c.edi + 0x8A0u;  // 004883A2 add edi, 0x8A0
    W32(c.esp + 0x20u, c.eax);  // 004883A8 mov [esp+0x20], eax
    if (c.esi >= R32(c.edi + 0x8u)) {  // 004883AF jb 0x004883C0
        c.ecx = c.esi + 0x4u;  // 004883B1 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004883B4 push ecx
        c.edx = c.esi + 0x1u;  // 004883B5 lea edx, [esi+0x01]
        Push(c, c.edx);  // 004883B8 push edx
        c.ecx = c.edi;  // 004883B9 mov ecx, edi
        CallAt(c, 0x004B1AD0, 0x004883C0);  // 004883BB call 0x004B1AD0
    }
    c.eax = R32(c.esp + 0x18u);  // 004883C0 mov eax, [esp+0x18]
    c.edi = R32(c.edi);  // 004883C4 mov edi, [edi]
    c.ecx = R32(c.edi + c.eax * 1 + 0x8u);  // 004883C6 mov ecx, [edi+eax*1+0x08]
    c.edi = c.edi + c.eax;  // 004883CA add edi, eax
    c.eax = c.ebp - 0x1u;  // 004883CC lea eax, [ebp-0x01]
    if (c.eax >= c.ecx) {  // 004883D1 jb 0x004883DF
        c.eax = c.ebp + 0x3u;  // 004883D3 lea eax, [ebp+0x03]
        Push(c, c.eax);  // 004883D6 push eax
        Push(c, c.ebp);  // 004883D7 push ebp
        c.ecx = c.edi;  // 004883D8 mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x004883DF);  // 004883DA call 0x0045C4A0
    }
    c.edi = R32(c.edi);  // 004883DF mov edi, [edi]
    c.ecx = R32(c.esp + 0x20u);  // 004883E1 mov ecx, [esp+0x20]
    c.edx = R32(c.ecx);  // 004883E5 mov edx, [ecx]
    c.edi = c.edi + c.ebx;  // 004883E7 add edi, ebx
    Push(c, 0x7FAB18u);  // 004883E9 push 0x7FAB18
    c.ecx = c.esp + 0x28u;  // 004883EE lea ecx, [esp+0x28]
    W32(c.edi, c.edx);  // 004883F2 mov [edi], edx
    CallAt(c, 0x0011EB50, 0x004883F9);  // 004883F4 call 0x0011EB50
    c.edi = R32(0x921D04u);  // 004883F9 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8A8u);  // 004883FF mov eax, [edi+0x8A8]
    c.edi = c.edi + 0x8A0u;  // 00488405 add edi, 0x8A0
    ua = c.esi; ub = c.eax;
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 0048840D mov byte ptr [esp+0x40], 0x03
    if (ua >= ub) {  // 00488412 jb 0x00488423
        c.eax = c.esi + 0x4u;  // 00488414 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00488417 push eax
        c.ecx = c.esi + 0x1u;  // 00488418 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048841B push ecx
        c.ecx = c.edi;  // 0048841C mov ecx, edi
        CallAt(c, 0x004B1AD0, 0x00488423);  // 0048841E call 0x004B1AD0
    }
    c.eax = R32(c.esp + 0x18u);  // 00488423 mov eax, [esp+0x18]
    c.edi = R32(c.edi);  // 00488427 mov edi, [edi]
    c.ecx = R32(c.edi + c.eax * 1 + 0x8u);  // 00488429 mov ecx, [edi+eax*1+0x08]
    c.edi = c.edi + c.eax;  // 0048842D add edi, eax
    c.eax = c.ebp - 0x1u;  // 0048842F lea eax, [ebp-0x01]
    if (c.eax >= c.ecx) {  // 00488434 jb 0x00488442
        c.edx = c.ebp + 0x3u;  // 00488436 lea edx, [ebp+0x03]
        Push(c, c.edx);  // 00488439 push edx
        Push(c, c.ebp);  // 0048843A push ebp
        c.ecx = c.edi;  // 0048843B mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x00488442);  // 0048843D call 0x0045C4A0
    }
    c.edi = R32(c.edi);  // 00488442 mov edi, [edi]
    c.edi = c.edi + c.ebx;  // 00488444 add edi, ebx
    c.edi = R32(c.edi);  // 00488446 mov edi, [edi]
    LoadSS(c, 0, R32(0x922EACu));  // 00488448 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00488450 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 00488456 mov eax, [esp+0x28]
    Push(c, c.eax);  // 0048845A push eax
    Push(c, c.ecx);  // 0048845B push ecx
    c.edx = c.esp + 0x2Cu;  // 0048845C lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 00488460 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00488462 mov [esp+0x28], esp
    Push(c, c.edx);  // 00488466 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 00488467 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D5E0, 0x00488471);  // 0048846C call 0x0011D5E0
    Push(c, c.edi);  // 00488471 push edi
    CallAt(c, 0x0047C050, 0x00488477);  // 00488472 call 0x0047C050
    c.esp = c.esp + 0xCu;  // 00488477 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 0048847A lea ecx, [esp+0x24]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 0048847E mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x00488488);  // 00488483 call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 00488488 mov eax, [esp+0x34]
    c.ebp = c.ebp + 1u;  // 0048848C inc ebp
    c.edx = 0u;  // 0048848D xor edx, edx
    c.ecx = c.ebp - 0x1u;  // 0048848F lea ecx, [ebp-0x01]
    c.ebx = c.ebx + 0x4u;  // 00488492 add ebx, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00488497 setl dl
    c.ecx = c.edx;  // 0048849A mov ecx, edx
    if (c.ecx != 0) goto loc_00488380;  // 0048849E jnz 0x00488380
loc_004884A4:
    Push(c, 0x2u);  // 004884A4 push 0x02
    CallAt(c, R32(0x92222Cu), 0x004884AC);  // 004884A6 call [0x0092222C]
    c.ebp = R32(0x921D04u);  // 004884AC mov ebp, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 004884B2 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.ebp + 0x8A8u);  // 004884B7 mov eax, [ebp+0x8A8]
    SetLow8(c.ebx, (ua != 0) ? 1u : 0u);  // 004884BD setnz bl
    c.ebp = c.ebp + 0x8A0u;  // 004884C0 add ebp, 0x8A0
    if (c.esi >= c.eax) {  // 004884C8 jb 0x004884D9
        c.eax = c.esi + 0x4u;  // 004884CA lea eax, [esi+0x04]
        Push(c, c.eax);  // 004884CD push eax
        c.ecx = c.esi + 0x1u;  // 004884CE lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 004884D1 push ecx
        c.ecx = c.ebp;  // 004884D2 mov ecx, ebp
        CallAt(c, 0x004B1AD0, 0x004884D9);  // 004884D4 call 0x004B1AD0
    }
    c.eax = R32(c.ebp);  // 004884D9 mov eax, [ebp]
    c.edi = c.esi + c.esi * 2;  // 004884DC lea edi, [esi+esi*2]
    c.edi = c.edi << 3u;  // 004884DF shl edi, 0x03
    c.eax = c.eax + c.edi;  // 004884E2 add eax, edi
    W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 004884E4 mov byte ptr [eax+0x0C], bl
    c.ebx = R32(0x921D04u);  // 004884E7 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x8A8u);  // 004884ED mov eax, [ebx+0x8A8]
    c.ebx = c.ebx + 0x8A0u;  // 004884F3 add ebx, 0x8A0
    if (c.esi >= c.eax) {  // 004884FB jb 0x0048850C
        c.edx = c.esi + 0x4u;  // 004884FD lea edx, [esi+0x04]
        Push(c, c.edx);  // 00488500 push edx
        c.eax = c.esi + 0x1u;  // 00488501 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00488504 push eax
        c.ecx = c.ebx;  // 00488505 mov ecx, ebx
        CallAt(c, 0x004B1AD0, 0x0048850C);  // 00488507 call 0x004B1AD0
    }
    c.eax = R32(c.ebx);  // 0048850C mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0048850E add eax, edi
    Push(c, 0x82DDA8u);  // 00488510 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00488515 lea ecx, [esp+0x18]
    W32(c.eax + 0x10u, 0x0u);  // 00488519 mov dword ptr [eax+0x10], 0x00
    c.esi = c.esi + 1u;  // 00488520 inc esi
    CallAt(c, 0x0011EB50, 0x00488526);  // 00488521 call 0x0011EB50
    Push(c, c.esi);  // 00488526 push esi
    c.ecx = c.esp + 0x20u;  // 00488527 lea ecx, [esp+0x20]
    Push(c, 0x7FAB2Cu);  // 0048852B push 0x7FAB2C
    Push(c, c.ecx);  // 00488530 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00488531 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011A7D0, 0x0048853B);  // 00488536 call 0x0011A7D0
    c.edx = c.esp + 0x38u;  // 0048853B lea edx, [esp+0x38]
    Push(c, c.edx);  // 0048853F push edx
    c.ecx = c.esp + 0x24u;  // 00488540 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00488544 push ecx
    Push(c, c.eax);  // 00488545 push eax
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 00488546 mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011F320, 0x00488550);  // 0048854B call 0x0011F320
    c.esp = c.esp + 0x18u;  // 00488550 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00488553 lea ecx, [esp+0x1C]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00488557 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x00488561);  // 0048855C call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00488561 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 00488565 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x0048856F);  // 0048856A call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 0048856F mov eax, [esp+0x34]
    if (c.eax != 0) goto loc_00488360;  // 00488575 jnz 0x00488360
loc_0048857B:
    c.eax = R32(c.esp + 0x2Cu);  // 0048857B mov eax, [esp+0x2C]
    ua = c.eax;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00488581 mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != 0) {  // 00488589 jz 0x00488594
        Push(c, c.eax);  // 0048858B push eax
        CallAt(c, 0x002F5E10, 0x00488591);  // 0048858C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00488591 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 00488594 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 00488598 pop edi
    c.esi = Pop(c);  // 00488599 pop esi
    c.ebp = Pop(c);  // 0048859A pop ebp
    W32(c.fs_base, c.ecx);  // 0048859B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004885A2 pop ebx
    c.esp = c.esp + 0x34u;  // 004885A3 add esp, 0x34
    return Ret(c);  // 004885A6 ret
}

// BroLvl_oran_SpawnFriendlyFighters (00489F40): the texts friendly_plane_, event6_friendly_fighters; calls ScrString_AppendInt, BroLvl_oran_Call485140_C, DynArray_Resize, ScriptString_FromText, ScriptString_Copy, ScriptString_Release, ScrField_Default_E29137E5, ScrIface_Jump9E8, KeyTable_Set; the script interface's 0x922C1C, 0x922B94; an SEH frame
void BroLvl_oran_SpawnFriendlyFighters(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00489F40 push 0xFFFFFFFF
    Push(c, 0x34141Cu);  // 00489F42 push 0x34141C
    c.eax = R32(c.fs_base);  // 00489F47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00489F4D push eax
    W32(c.fs_base, c.esp);  // 00489F4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00489F55 sub esp, 0x10
    LoadSS(c, 0, R32(0x7FAC34u));  // 00489F58 movss xmm0, dword ptr [0x007FAC34]
    Push(c, c.ebx);  // 00489F60 push ebx
    Push(c, c.ebp);  // 00489F61 push ebp
    Push(c, c.esi);  // 00489F62 push esi
    c.esi = R32(c.esp + 0x2Cu);  // 00489F63 mov esi, [esp+0x2C]
    Push(c, c.edi);  // 00489F67 push edi
    c.esp = c.esp - 0xCu;  // 00489F68 sub esp, 0x0C
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00489F6B movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x7FAC30u));  // 00489F71 movss xmm0, dword ptr [0x007FAC30]
    c.ecx = R32(c.esp + 0x20u);  // 00489F79 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00489F7D mov eax, esp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00489F7F movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7FAC2Cu));  // 00489F85 movss xmm0, dword ptr [0x007FAC2C]
    c.edx = R32(c.esp + 0x24u);  // 00489F8D mov edx, [esp+0x24]
    W32(c.eax, c.ecx);  // 00489F91 mov [eax], ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00489F93 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 00489F99 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 00489F9D push ecx
    W32(c.eax + 0x4u, c.edx);  // 00489F9E mov [eax+0x04], edx
    c.edx = c.esp;  // 00489FA1 mov edx, esp
    W32(c.esp + 0x20u, c.esp);  // 00489FA3 mov [esp+0x20], esp
    Push(c, c.esi);  // 00489FA7 push esi
    Push(c, 0x7FAC1Cu);  // 00489FA8 push 0x7FAC1C
    Push(c, c.edx);  // 00489FAD push edx
    W32(c.eax + 0x8u, c.ecx);  // 00489FAE mov [eax+0x08], ecx
    CallAt(c, 0x0011A7D0, 0x00489FB6);  // 00489FB1 call 0x0011A7D0
    c.eax = c.esp + 0x4Cu;  // 00489FB6 lea eax, [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 00489FBA add esp, 0x0C
    Push(c, c.eax);  // 00489FBD push eax
    CallAt(c, 0x004892B0, 0x00489FC3);  // 00489FBE call 0x004892B0
    c.ebx = R32(0x921D04u);  // 00489FC3 mov ebx, [0x00921D04]
    c.ebx = c.ebx + 0x93Cu;  // 00489FC9 add ebx, 0x93C
    c.ebp = c.eax;  // 00489FCF mov ebp, eax
    c.eax = R32(c.ebx + 0x8u);  // 00489FD1 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x14u;  // 00489FD4 add esp, 0x14
    if (c.esi >= c.eax) {  // 00489FD9 jb 0x00489FEA
        c.ecx = c.esi + 0x4u;  // 00489FDB lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00489FDE push ecx
        c.edx = c.esi + 0x1u;  // 00489FDF lea edx, [esi+0x01]
        Push(c, c.edx);  // 00489FE2 push edx
        c.ecx = c.ebx;  // 00489FE3 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00489FEA);  // 00489FE5 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00489FEA mov eax, [ebx]
    c.ecx = R32(c.ebp);  // 00489FEC mov ecx, [ebp]
    c.edi = c.esi * 4;  // 00489FEF lea edi, [esi*4]
    c.eax = c.eax + c.edi;  // 00489FF6 add eax, edi
    W32(c.eax, c.ecx);  // 00489FF8 mov [eax], ecx
    Push(c, 0x7F9704u);  // 00489FFA push 0x7F9704
    c.ecx = c.esp + 0x34u;  // 00489FFF lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0048A008);  // 0048A003 call 0x0011EB50
    c.ebp = R32(0x921D04u);  // 0048A008 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x944u);  // 0048A00E mov eax, [ebp+0x944]
    c.ebp = c.ebp + 0x93Cu;  // 0048A014 add ebp, 0x93C
    c.ebx = 0u;  // 0048A01A xor ebx, ebx
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x28u, c.ebx);  // 0048A01E mov [esp+0x28], ebx
    if (ua >= ub) {  // 0048A022 jb 0x0048A033
        c.edx = c.esi + 0x4u;  // 0048A024 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048A027 push edx
        c.eax = c.esi + 0x1u;  // 0048A028 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048A02B push eax
        c.ecx = c.ebp;  // 0048A02C mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A033);  // 0048A02E call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 0048A033 mov ebp, [ebp]
    Push(c, c.ecx);  // 0048A036 push ecx
    c.edx = c.esp + 0x34u;  // 0048A037 lea edx, [esp+0x34]
    c.ecx = c.esp;  // 0048A03B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0048A03D mov [esp+0x14], esp
    Push(c, c.edx);  // 0048A041 push edx
    c.ebp = c.ebp + c.edi;  // 0048A042 add ebp, edi
    CallAt(c, 0x0011D5E0, 0x0048A049);  // 0048A044 call 0x0011D5E0
    c.eax = R32(c.ebp);  // 0048A049 mov eax, [ebp]
    Push(c, c.eax);  // 0048A04C push eax
    CallAt(c, R32(0x922C1Cu), 0x0048A053);  // 0048A04D call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0048A053 add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 0048A056 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0048A05A mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048A067);  // 0048A062 call 0x0011D640
    c.ebp = R32(0x921D04u);  // 0048A067 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x944u);  // 0048A06D mov eax, [ebp+0x944]
    c.ebp = c.ebp + 0x93Cu;  // 0048A073 add ebp, 0x93C
    if (c.esi >= c.eax) {  // 0048A07B jb 0x0048A08C
        c.ecx = c.esi + 0x4u;  // 0048A07D lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048A080 push ecx
        c.edx = c.esi + 0x1u;  // 0048A081 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048A084 push edx
        c.ecx = c.ebp;  // 0048A085 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A08C);  // 0048A087 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A08C mov eax, [ebp]
    c.ecx = R32(0x8C62A0u);  // 0048A08F mov ecx, [0x008C62A0]
    c.eax = c.eax + c.edi;  // 0048A095 add eax, edi
    c.eax = R32(c.eax);  // 0048A097 mov eax, [eax]
    c.ecx = c.ecx + 0xFA0u;  // 0048A099 add ecx, 0xFA0
    Push(c, c.ecx);  // 0048A09F push ecx
    Push(c, c.eax);  // 0048A0A0 push eax
    CallAt(c, R32(0x922B94u), 0x0048A0A7);  // 0048A0A1 call [0x00922B94]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 0048A0A7 mov al, byte ptr [esp+0x3C]
    c.ebp = R32(0x921D04u);  // 0048A0AB mov ebp, [0x00921D04]
    c.ebp = c.ebp + 0x93Cu;  // 0048A0B1 add ebp, 0x93C
    c.esp = c.esp + 0x8u;  // 0048A0B7 add esp, 0x08
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    c.eax = R32(c.ebp + 0x8u);  // 0048A0BC mov eax, [ebp+0x08]
    if (ua != ub) {  // 0048A0BF jz 0x0048A0EA
        if (c.esi >= c.eax) {  // 0048A0C3 jb 0x0048A0D4
            c.edx = c.esi + 0x4u;  // 0048A0C5 lea edx, [esi+0x04]
            Push(c, c.edx);  // 0048A0C8 push edx
            c.eax = c.esi + 0x1u;  // 0048A0C9 lea eax, [esi+0x01]
            Push(c, c.eax);  // 0048A0CC push eax
            c.ecx = c.ebp;  // 0048A0CD mov ecx, ebp
            CallAt(c, 0x00015A90, 0x0048A0D4);  // 0048A0CF call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 0048A0D4 mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 0048A0D7 add eax, edi
        c.eax = R32(c.eax);  // 0048A0D9 mov eax, [eax]
        Push(c, c.ecx);  // 0048A0DB push ecx
        c.ecx = c.esp;  // 0048A0DC mov ecx, esp
        W32(c.ecx, c.eax);  // 0048A0DE mov [ecx], eax
        CallAt(c, 0x0012EF10, 0x0048A0E5);  // 0048A0E0 call 0x0012EF10
        W8(c.eax, uint8_t(0x1u));  // 0048A0E5 mov byte ptr [eax], 0x01
        goto loc_0048A110;  // 0048A0E8 jmp 0x0048A110
    }
    if (c.esi >= c.eax) {  // 0048A0EC jb 0x0048A0FD
        c.ecx = c.esi + 0x4u;  // 0048A0EE lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048A0F1 push ecx
        c.edx = c.esi + 0x1u;  // 0048A0F2 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048A0F5 push edx
        c.ecx = c.ebp;  // 0048A0F6 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A0FD);  // 0048A0F8 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A0FD mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0048A100 add eax, edi
    c.eax = R32(c.eax);  // 0048A102 mov eax, [eax]
    Push(c, c.ecx);  // 0048A104 push ecx
    c.ecx = c.esp;  // 0048A105 mov ecx, esp
    W32(c.ecx, c.eax);  // 0048A107 mov [ecx], eax
    CallAt(c, 0x0012EF10, 0x0048A10E);  // 0048A109 call 0x0012EF10
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0048A10E mov byte ptr [eax], bl
loc_0048A110:
    c.ebp = R32(0x921D04u);  // 0048A110 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x944u);  // 0048A116 mov eax, [ebp+0x944]
    c.ebp = c.ebp + 0x93Cu;  // 0048A11C add ebp, 0x93C
    c.esp = c.esp + 0x4u;  // 0048A122 add esp, 0x04
    if (c.esi >= c.eax) {  // 0048A127 jb 0x0048A138
        c.eax = c.esi + 0x4u;  // 0048A129 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048A12C push eax
        c.ecx = c.esi + 0x1u;  // 0048A12D lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048A130 push ecx
        c.ecx = c.ebp;  // 0048A131 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A138);  // 0048A133 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A138 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 0048A13B mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0048A13E add eax, edi
    Push(c, c.edx);  // 0048A140 push edx
    CallAt(c, 0x0011DB20, 0x0048A146);  // 0048A141 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048A146 add esp, 0x04
    if (c.eax == c.ebx) {  // 0048A14B jnz 0x0048A152
        c.eax = 0x922E94u;  // 0048A14D mov eax, 0x922E94
    }
    Push(c, c.esi);  // 0048A152 push esi
    Push(c, 0x1B6CDu);  // 0048A153 push 0x1B6CD
    c.ecx = c.eax;  // 0048A158 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x0048A15F);  // 0048A15A call 0x0011EA10
    c.ebp = R32(0x921D04u);  // 0048A15F mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x944u);  // 0048A165 mov eax, [ebp+0x944]
    c.ebp = c.ebp + 0x93Cu;  // 0048A16B add ebp, 0x93C
    if (c.esi >= c.eax) {  // 0048A173 jb 0x0048A184
        c.eax = c.esi + 0x4u;  // 0048A175 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048A178 push eax
        c.ecx = c.esi + 0x1u;  // 0048A179 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048A17C push ecx
        c.ecx = c.ebp;  // 0048A17D mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A184);  // 0048A17F call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A184 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 0048A187 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0048A18A add eax, edi
    Push(c, c.edx);  // 0048A18C push edx
    CallAt(c, 0x0011DB20, 0x0048A192);  // 0048A18D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048A192 add esp, 0x04
    if (c.eax == c.ebx) {  // 0048A197 jnz 0x0048A19E
        c.eax = 0x922E94u;  // 0048A199 mov eax, 0x922E94
    }
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0048A19E mov byte ptr [esp+0x30], bl
    c.ecx = R32(c.esp + 0x30u);  // 0048A1A2 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 0048A1A6 push ecx
    Push(c, 0x19C98AF3u);  // 0048A1A7 push 0x19C98AF3
    c.ecx = c.eax;  // 0048A1AC mov ecx, eax
    CallAt(c, 0x0011EA10, 0x0048A1B3);  // 0048A1AE call 0x0011EA10
    c.ebp = R32(0x921D04u);  // 0048A1B3 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x944u);  // 0048A1B9 mov eax, [ebp+0x944]
    c.ebp = c.ebp + 0x93Cu;  // 0048A1BF add ebp, 0x93C
    if (c.esi >= c.eax) {  // 0048A1C7 jb 0x0048A1D8
        c.edx = c.esi + 0x4u;  // 0048A1C9 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048A1CC push edx
        c.eax = c.esi + 0x1u;  // 0048A1CD lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048A1D0 push eax
        c.ecx = c.ebp;  // 0048A1D1 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A1D8);  // 0048A1D3 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A1D8 mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 0048A1DB mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0048A1DE add eax, edi
    Push(c, c.ecx);  // 0048A1E0 push ecx
    CallAt(c, 0x0011DB20, 0x0048A1E6);  // 0048A1E1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048A1E6 add esp, 0x04
    if (c.eax == c.ebx) {  // 0048A1EB jnz 0x0048A1F2
        c.eax = 0x922E94u;  // 0048A1ED mov eax, 0x922E94
    }
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0048A1F2 mov byte ptr [esp+0x30], bl
    c.edx = R32(c.esp + 0x30u);  // 0048A1F6 mov edx, [esp+0x30]
    Push(c, c.edx);  // 0048A1FA push edx
    Push(c, 0xC4DEF844u);  // 0048A1FB push 0xC4DEF844
    c.ecx = c.eax;  // 0048A200 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x0048A207);  // 0048A202 call 0x0011EA10
    c.ebp = R32(0x921D04u);  // 0048A207 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x944u);  // 0048A20D mov eax, [ebp+0x944]
    c.ebp = c.ebp + 0x93Cu;  // 0048A213 add ebp, 0x93C
    if (c.esi >= c.eax) {  // 0048A21B jb 0x0048A22A
        c.eax = c.esi + 0x4u;  // 0048A21D lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048A220 push eax
        c.esi = c.esi + 1u;  // 0048A221 inc esi
        Push(c, c.esi);  // 0048A222 push esi
        c.ecx = c.ebp;  // 0048A223 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A22A);  // 0048A225 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A22A mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 0048A22D mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0048A230 add eax, edi
    Push(c, c.ecx);  // 0048A232 push ecx
    CallAt(c, 0x0011DB20, 0x0048A238);  // 0048A233 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048A238 add esp, 0x04
    if (c.eax == c.ebx) {  // 0048A23D jnz 0x0048A244
        c.eax = 0x922E94u;  // 0048A23F mov eax, 0x922E94
    }
    SetLow8(c.edx, uint32_t(R8(0x921D18u)));  // 0048A244 mov dl, byte ptr [0x00921D18]
    W8(c.esp + 0x30u, uint8_t((c.edx & 0xFF)));  // 0048A24A mov byte ptr [esp+0x30], dl
    c.ecx = R32(c.esp + 0x30u);  // 0048A24E mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 0048A252 push ecx
    Push(c, 0x3BEA65u);  // 0048A253 push 0x3BEA65
    c.ecx = c.eax;  // 0048A258 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x0048A25F);  // 0048A25A call 0x0011EA10
    c.ecx = R32(c.esp + 0x20u);  // 0048A25F mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0048A263 pop edi
    c.esi = Pop(c);  // 0048A264 pop esi
    c.ebp = Pop(c);  // 0048A265 pop ebp
    W32(c.fs_base, c.ecx);  // 0048A266 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048A26D pop ebx
    c.esp = c.esp + 0x1Cu;  // 0048A26E add esp, 0x1C
    return Ret(c);  // 0048A271 ret
}

// BroLvl_oran_PlaneFlybyGroup (0048B280): plane entries of the level filled, key table fields set and flyby threads started (0x922928, 0x92216C, BroLvl_oran_StukaSpitFlybys); calls BroLvl_oran_Fn4B1AD0, DynArray_ReserveIntNeg1_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrString_AppendInt, ScriptKeyTable_GetString, ScriptString_Assign, ScriptString_Release, BroLvl_oran_StukaSpitFlybys, Scr_Free; the script interface's 0x9223C4, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_oran_PlaneFlybyGroup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0048B280 push 0xFFFFFFFF
    Push(c, 0x3414B3u);  // 0048B282 push 0x3414B3
    c.eax = R32(c.fs_base);  // 0048B287 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048B28D push eax
    W32(c.fs_base, c.esp);  // 0048B28E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0048B295 sub esp, 0x08
    Push(c, c.ebx);  // 0048B298 push ebx
    Push(c, c.ebp);  // 0048B299 push ebp
    Push(c, c.esi);  // 0048B29A push esi
    Push(c, c.edi);  // 0048B29B push edi
    W32(c.esp + 0x20u, 0x0u);  // 0048B29C mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9223C4u), 0x0048B2AA);  // 0048B2A4 call [0x009223C4]
    c.ecx = R32(0x921D04u);  // 0048B2AA mov ecx, [0x00921D04]
    W32(c.esp + 0x10u, c.eax);  // 0048B2B0 mov [esp+0x10], eax
    c.eax = R32(c.ecx + 0x938u);  // 0048B2B4 mov eax, [ecx+0x938]
    c.edx = 0u;  // 0048B2BA xor edx, edx
    c.esi = 0u;  // 0048B2BC xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0048B2C0 setnle dl
    c.eax = c.edx;  // 0048B2C3 mov eax, edx
    if (c.eax == 0) goto loc_0048B322;  // 0048B2C7 jz 0x0048B322
    c.ebp = 0u;  // 0048B2C9 xor ebp, ebp
    goto loc_0048B2D0;  // 0048B2CB jmp 0x0048B2D0
loc_0048B2D0:
    c.eax = R32(c.ecx + 0x938u);  // 0048B2D0 mov eax, [ecx+0x938]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x930u;  // 0048B2D8 lea edi, [ecx+0x930]
    if (ua >= ub) {  // 0048B2DE jb 0x0048B2F5
        c.eax = c.esi + 0x1u;  // 0048B2E0 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0048B2E3 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0048B2E6 push ecx
        Push(c, c.eax);  // 0048B2E7 push eax
        c.ecx = c.edi;  // 0048B2E8 mov ecx, edi
        CallAt(c, 0x004B1AD0, 0x0048B2EF);  // 0048B2EA call 0x004B1AD0
        c.ecx = R32(0x921D04u);  // 0048B2EF mov ecx, [0x00921D04]
    }
    c.eax = R32(c.edi);  // 0048B2F5 mov eax, [edi]
    c.edi = R32(c.esp + 0x10u);  // 0048B2F7 mov edi, [esp+0x10]
    c.eax = c.eax + c.ebp;  // 0048B2FB add eax, ebp
    c.eax = R32(c.eax + 0x10u);  // 0048B2FD mov eax, [eax+0x10]
    c.edx = 0u;  // 0048B300 xor edx, edx
    SetLow8(c.edx, (int32_t(c.edi) > int32_t(c.eax)) ? 1u : 0u);  // 0048B304 setnle dl
    c.eax = c.edx;  // 0048B307 mov eax, edx
    if (c.eax != 0) goto loc_0048B322;  // 0048B30B jnz 0x0048B322
    c.eax = R32(c.ecx + 0x938u);  // 0048B30D mov eax, [ecx+0x938]
    c.esi = c.esi + 1u;  // 0048B313 inc esi
    c.ebp = c.ebp + 0x18u;  // 0048B314 add ebp, 0x18
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0048B319 setl dl
    c.eax = c.edx;  // 0048B31C mov eax, edx
    if (c.eax != 0) goto loc_0048B2D0;  // 0048B320 jnz 0x0048B2D0
loc_0048B322:
    if (int32_t(c.esi) >= int32_t(R32(c.ecx + 0x938u))) {  // 0048B328 jl 0x0048B336
        c.esi = R32(c.esp + 0x28u);  // 0048B32A mov esi, [esp+0x28]
        W8(c.esi, uint8_t(0x0u));  // 0048B32E mov byte ptr [esi], 0x00
        goto loc_0048B5C0;  // 0048B331 jmp 0x0048B5C0
    }
    c.eax = R32(c.ecx + 0x938u);  // 0048B336 mov eax, [ecx+0x938]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x930u;  // 0048B33E lea edi, [ecx+0x930]
    if (ua >= ub) {  // 0048B344 jb 0x0048B355
        c.eax = c.esi + 0x4u;  // 0048B346 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048B349 push eax
        c.ecx = c.esi + 0x1u;  // 0048B34A lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048B34D push ecx
        c.ecx = c.edi;  // 0048B34E mov ecx, edi
        CallAt(c, 0x004B1AD0, 0x0048B355);  // 0048B350 call 0x004B1AD0
    }
    c.edi = R32(c.edi);  // 0048B355 mov edi, [edi]
    c.ebx = c.esi + c.esi * 2;  // 0048B357 lea ebx, [esi+esi*2]
    c.ebx = c.ebx << 3u;  // 0048B35A shl ebx, 0x03
    c.eax = R32(c.edi + c.ebx * 1 + 0x8u);  // 0048B35D mov eax, [edi+ebx*1+0x08]
    c.edi = c.edi + c.ebx;  // 0048B361 add edi, ebx
    if (int32_t(c.eax) == 0) {  // 0048B365 jnbe 0x0048B372
        Push(c, 0x4u);  // 0048B367 push 0x04
        Push(c, 0x1u);  // 0048B369 push 0x01
        c.ecx = c.edi;  // 0048B36B mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x0048B372);  // 0048B36D call 0x0045C4A0
    }
    c.edi = R32(c.edi);  // 0048B372 mov edi, [edi]
    LoadSS(c, 0, R32(0x922EACu));  // 0048B374 movss xmm0, dword ptr [0x00922EAC]
    c.ebp = R32(c.edi);  // 0048B37C mov ebp, [edi]
    Push(c, 0x14u);  // 0048B37E push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0048B380 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x0048B38C);  // 0048B386 call [0x00922928]
    c.edi = R32(c.esp + 0x30u);  // 0048B38C mov edi, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 0048B390 add esp, 0x04
    if (c.eax != 0) {  // 0048B395 jz 0x0048B3B3
        c.edx = R32(c.esp + 0x14u);  // 0048B397 mov edx, [esp+0x14]
        W32(c.eax, 0x7F8FE8u);  // 0048B39B mov dword ptr [eax], 0x7F8FE8
        W32(c.eax + 0x4u, 0x489870u);  // 0048B3A1 mov dword ptr [eax+0x04], 0x489870
        W32(c.eax + 0x8u, c.edi);  // 0048B3A8 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 0048B3AB mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.edx);  // 0048B3AE mov [eax+0x10], edx
        goto loc_0048B3B5;  // 0048B3B1 jmp 0x0048B3B5
    }
    c.eax = 0u;  // 0048B3B3 xor eax, eax
loc_0048B3B5:
    Push(c, 0x0u);  // 0048B3B5 push 0x00
    Push(c, c.eax);  // 0048B3B7 push eax
    Push(c, c.edi);  // 0048B3B8 push edi
    Push(c, 0x0u);  // 0048B3B9 push 0x00
    Push(c, 0x0u);  // 0048B3BB push 0x00
    Push(c, 0x0u);  // 0048B3BD push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048B3C5);  // 0048B3BF call [0x0092216C]
    Push(c, c.edi);  // 0048B3C5 push edi
    CallAt(c, 0x0011DB20, 0x0048B3CB);  // 0048B3C6 call 0x0011DB20
    c.ebp = c.eax;  // 0048B3CB mov ebp, eax
    c.esp = c.esp + 0x1Cu;  // 0048B3CD add esp, 0x1C
    if (c.ebp == 0) {  // 0048B3D2 jnz 0x0048B3D9
        c.ebp = 0x922E94u;  // 0048B3D4 mov ebp, 0x922E94
    }
    Push(c, 0x19C98AF3u);  // 0048B3D9 push 0x19C98AF3
    c.ecx = c.ebp;  // 0048B3DE mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0048B3E5);  // 0048B3E0 call 0x0011DB70
    if (c.eax == 0) {  // 0048B3E7 jnz 0x0048B403
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0048B3E9 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 0048B3EE mov byte ptr [esp+0x14], al
        c.ecx = R32(c.esp + 0x14u);  // 0048B3F2 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 0048B3F6 push ecx
        Push(c, 0x19C98AF3u);  // 0048B3F7 push 0x19C98AF3
        c.ecx = c.ebp;  // 0048B3FC mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0048B403);  // 0048B3FE call 0x0011EA10
    }
    Push(c, c.edi);  // 0048B403 push edi
    W8(c.eax, uint8_t(0x1u));  // 0048B404 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x0048B40C);  // 0048B407 call 0x0011DB20
    c.ebp = c.eax;  // 0048B40C mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0048B40E add esp, 0x04
    if (c.ebp == 0) {  // 0048B413 jnz 0x0048B41A
        c.ebp = 0x922E94u;  // 0048B415 mov ebp, 0x922E94
    }
    Push(c, 0x16257847u);  // 0048B41A push 0x16257847
    c.ecx = c.ebp;  // 0048B41F mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0048B426);  // 0048B421 call 0x0011DB70
    if (c.eax == 0) {  // 0048B428 jnz 0x0048B445
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0048B42A mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 0048B430 mov byte ptr [esp+0x14], dl
        c.eax = R32(c.esp + 0x14u);  // 0048B434 mov eax, [esp+0x14]
        Push(c, c.eax);  // 0048B438 push eax
        Push(c, 0x16257847u);  // 0048B439 push 0x16257847
        c.ecx = c.ebp;  // 0048B43E mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0048B445);  // 0048B440 call 0x0011EA10
    }
    Push(c, c.edi);  // 0048B445 push edi
    W8(c.eax, uint8_t(0x1u));  // 0048B446 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x0048B44E);  // 0048B449 call 0x0011DB20
    c.ebp = c.eax;  // 0048B44E mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0048B450 add esp, 0x04
    if (c.ebp == 0) {  // 0048B455 jnz 0x0048B45C
        c.ebp = 0x922E94u;  // 0048B457 mov ebp, 0x922E94
    }
    Push(c, 0xE3889522u);  // 0048B45C push 0xE3889522
    c.ecx = c.ebp;  // 0048B461 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0048B468);  // 0048B463 call 0x0011DB70
    if (c.eax == 0) {  // 0048B46A jnz 0x0048B487
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0048B46C mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.ecx & 0xFF)));  // 0048B472 mov byte ptr [esp+0x14], cl
        c.edx = R32(c.esp + 0x14u);  // 0048B476 mov edx, [esp+0x14]
        Push(c, c.edx);  // 0048B47A push edx
        Push(c, 0xE3889522u);  // 0048B47B push 0xE3889522
        c.ecx = c.ebp;  // 0048B480 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0048B487);  // 0048B482 call 0x0011EA10
    }
    Push(c, c.esi);  // 0048B487 push esi
    W8(c.eax, uint8_t(0x1u));  // 0048B488 mov byte ptr [eax], 0x01
    c.eax = c.esp + 0x18u;  // 0048B48B lea eax, [esp+0x18]
    Push(c, 0x7FAC70u);  // 0048B48F push 0x7FAC70
    Push(c, c.eax);  // 0048B494 push eax
    CallAt(c, 0x0011A7D0, 0x0048B49A);  // 0048B495 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 0048B49A add esp, 0x0C
    Push(c, c.eax);  // 0048B49D push eax
    Push(c, c.edi);  // 0048B49E push edi
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0048B49F mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011DB20, 0x0048B4A9);  // 0048B4A4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048B4A9 add esp, 0x04
    if (c.eax == 0) {  // 0048B4AE jnz 0x0048B4B5
        c.eax = 0x922E94u;  // 0048B4B0 mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048B4B5 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048B4BA mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048B4C1);  // 0048B4BC call 0x00458DA0
    c.ecx = c.eax;  // 0048B4C1 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048B4C8);  // 0048B4C3 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0048B4C8 lea ecx, [esp+0x14]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0048B4CC mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x0048B4D6);  // 0048B4D1 call 0x0011D640
    Push(c, 0xCu);  // 0048B4D6 push 0x0C
    CallAt(c, R32(0x922928u), 0x0048B4DE);  // 0048B4D8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0048B4DE add esp, 0x04
    if (c.eax != 0) {  // 0048B4E3 jz 0x0048B4F7
        W32(c.eax, 0x7F5BA0u);  // 0048B4E5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x471370u);  // 0048B4EB mov dword ptr [eax+0x04], 0x471370
        W32(c.eax + 0x8u, c.edi);  // 0048B4F2 mov [eax+0x08], edi
        goto loc_0048B4F9;  // 0048B4F5 jmp 0x0048B4F9
    }
    c.eax = 0u;  // 0048B4F7 xor eax, eax
loc_0048B4F9:
    Push(c, 0x0u);  // 0048B4F9 push 0x00
    Push(c, c.eax);  // 0048B4FB push eax
    Push(c, c.edi);  // 0048B4FC push edi
    Push(c, 0x0u);  // 0048B4FD push 0x00
    Push(c, 0x0u);  // 0048B4FF push 0x00
    Push(c, 0x0u);  // 0048B501 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048B509);  // 0048B503 call [0x0092216C]
    c.ecx = 0u;  // 0048B509 xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(0x8C6268u)));  // 0048B50B mov cl, byte ptr [0x008C6268]
    c.esp = c.esp + 0x18u;  // 0048B511 add esp, 0x18
    Push(c, c.ecx);  // 0048B514 push ecx
    Push(c, c.ecx);  // 0048B515 push ecx
    c.eax = c.esp;  // 0048B516 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048B518 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0048B51C mov [eax], edi
    CallAt(c, 0x00471170, 0x0048B523);  // 0048B51E call 0x00471170
    c.ebp = R32(0x921D04u);  // 0048B523 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x938u);  // 0048B529 mov eax, [ebp+0x938]
    c.ebp = c.ebp + 0x930u;  // 0048B52F add ebp, 0x930
    c.esp = c.esp + 0x8u;  // 0048B535 add esp, 0x08
    if (c.esi >= c.eax) {  // 0048B53A jb 0x0048B54B
        c.edx = c.esi + 0x4u;  // 0048B53C lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048B53F push edx
        c.eax = c.esi + 0x1u;  // 0048B540 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048B543 push eax
        c.ecx = c.ebp;  // 0048B544 mov ecx, ebp
        CallAt(c, 0x004B1AD0, 0x0048B54B);  // 0048B546 call 0x004B1AD0
    }
    c.eax = R32(c.ebp);  // 0048B54B mov eax, [ebp]
    c.eax = c.eax + c.ebx;  // 0048B54E add eax, ebx
    W32(c.eax + 0x14u, c.edi);  // 0048B550 mov [eax+0x14], edi
    c.edi = R32(0x921D04u);  // 0048B553 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x938u);  // 0048B559 mov eax, [edi+0x938]
    c.edi = c.edi + 0x930u;  // 0048B55F add edi, 0x930
    if (c.esi >= c.eax) {  // 0048B567 jb 0x0048B578
        c.ecx = c.esi + 0x4u;  // 0048B569 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048B56C push ecx
        c.edx = c.esi + 0x1u;  // 0048B56D lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048B570 push edx
        c.ecx = c.edi;  // 0048B571 mov ecx, edi
        CallAt(c, 0x004B1AD0, 0x0048B578);  // 0048B573 call 0x004B1AD0
    }
    c.eax = R32(c.edi);  // 0048B578 mov eax, [edi]
    SetLow8(c.ecx, uint32_t(R8(0x8C6268u)));  // 0048B57A mov cl, byte ptr [0x008C6268]
    c.ebp = R32(c.esp + 0x10u);  // 0048B580 mov ebp, [esp+0x10]
    c.eax = c.eax + c.ebx;  // 0048B584 add eax, ebx
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0048B586 mov byte ptr [eax+0x0C], cl
    c.edi = R32(0x921D04u);  // 0048B589 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x938u);  // 0048B58F mov eax, [edi+0x938]
    c.edi = c.edi + 0x930u;  // 0048B595 add edi, 0x930
    c.ebp = c.ebp + 0x989680u;  // 0048B59B add ebp, 0x989680
    if (c.esi >= c.eax) {  // 0048B5A3 jb 0x0048B5B2
        c.edx = c.esi + 0x4u;  // 0048B5A5 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048B5A8 push edx
        c.esi = c.esi + 1u;  // 0048B5A9 inc esi
        Push(c, c.esi);  // 0048B5AA push esi
        c.ecx = c.edi;  // 0048B5AB mov ecx, edi
        CallAt(c, 0x004B1AD0, 0x0048B5B2);  // 0048B5AD call 0x004B1AD0
    }
    c.eax = R32(c.edi);  // 0048B5B2 mov eax, [edi]
    c.esi = R32(c.esp + 0x28u);  // 0048B5B4 mov esi, [esp+0x28]
    c.eax = c.eax + c.ebx;  // 0048B5B8 add eax, ebx
    W32(c.eax + 0x10u, c.ebp);  // 0048B5BA mov [eax+0x10], ebp
    W8(c.esi, uint8_t(0x1u));  // 0048B5BD mov byte ptr [esi], 0x01
loc_0048B5C0:
    c.eax = R32(c.esp + 0x30u);  // 0048B5C0 mov eax, [esp+0x30]
    ua = c.eax;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0048B5C6 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != 0) {  // 0048B5CE jz 0x0048B5D9
        Push(c, c.eax);  // 0048B5D0 push eax
        CallAt(c, 0x002F5E10, 0x0048B5D6);  // 0048B5D1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0048B5D6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 0048B5D9 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0048B5DD pop edi
    c.eax = c.esi;  // 0048B5DE mov eax, esi
    c.esi = Pop(c);  // 0048B5E0 pop esi
    c.ebp = Pop(c);  // 0048B5E1 pop ebp
    W32(c.fs_base, c.ecx);  // 0048B5E2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048B5E9 pop ebx
    c.esp = c.esp + 0x14u;  // 0048B5EA add esp, 0x14
    return Ret(c);  // 0048B5ED ret
}

// BroLvl_oran_PlaneFlybyGroup_Body (0048B2CD): a piece of FUN_0048b280 (+0x4D); the body of BroLvl_oran_PlaneFlybyGroup; calls BroLvl_oran_Fn4B1AD0, DynArray_ReserveIntNeg1_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrString_AppendInt, ScriptKeyTable_GetString, ScriptString_Assign, ScriptString_Release, BroLvl_oran_StukaSpitFlybys, Scr_Free; the script interface's 0x922928, 0x92216C; a loop
void BroLvl_oran_PlaneFlybyGroup_Body(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0048B2CD lea ecx, [ecx]
loc_0048B2D0:
    c.eax = R32(c.ecx + 0x938u);  // 0048B2D0 mov eax, [ecx+0x938]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x930u;  // 0048B2D8 lea edi, [ecx+0x930]
    if (ua >= ub) {  // 0048B2DE jb 0x0048B2F5
        c.eax = c.esi + 0x1u;  // 0048B2E0 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0048B2E3 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0048B2E6 push ecx
        Push(c, c.eax);  // 0048B2E7 push eax
        c.ecx = c.edi;  // 0048B2E8 mov ecx, edi
        CallAt(c, 0x004B1AD0, 0x0048B2EF);  // 0048B2EA call 0x004B1AD0
        c.ecx = R32(0x921D04u);  // 0048B2EF mov ecx, [0x00921D04]
    }
    c.eax = R32(c.edi);  // 0048B2F5 mov eax, [edi]
    c.edi = R32(c.esp + 0x10u);  // 0048B2F7 mov edi, [esp+0x10]
    c.eax = c.eax + c.ebp;  // 0048B2FB add eax, ebp
    c.eax = R32(c.eax + 0x10u);  // 0048B2FD mov eax, [eax+0x10]
    c.edx = 0u;  // 0048B300 xor edx, edx
    SetLow8(c.edx, (int32_t(c.edi) > int32_t(c.eax)) ? 1u : 0u);  // 0048B304 setnle dl
    c.eax = c.edx;  // 0048B307 mov eax, edx
    if (c.eax == 0) {  // 0048B30B jnz 0x0048B322
        c.eax = R32(c.ecx + 0x938u);  // 0048B30D mov eax, [ecx+0x938]
        c.esi = c.esi + 1u;  // 0048B313 inc esi
        c.ebp = c.ebp + 0x18u;  // 0048B314 add ebp, 0x18
        SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0048B319 setl dl
        c.eax = c.edx;  // 0048B31C mov eax, edx
        if (c.eax != 0) goto loc_0048B2D0;  // 0048B320 jnz 0x0048B2D0
    }
    if (int32_t(c.esi) >= int32_t(R32(c.ecx + 0x938u))) {  // 0048B328 jl 0x0048B336
        c.esi = R32(c.esp + 0x28u);  // 0048B32A mov esi, [esp+0x28]
        W8(c.esi, uint8_t(0x0u));  // 0048B32E mov byte ptr [esi], 0x00
        goto loc_0048B5C0;  // 0048B331 jmp 0x0048B5C0
    }
    c.eax = R32(c.ecx + 0x938u);  // 0048B336 mov eax, [ecx+0x938]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x930u;  // 0048B33E lea edi, [ecx+0x930]
    if (ua >= ub) {  // 0048B344 jb 0x0048B355
        c.eax = c.esi + 0x4u;  // 0048B346 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048B349 push eax
        c.ecx = c.esi + 0x1u;  // 0048B34A lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048B34D push ecx
        c.ecx = c.edi;  // 0048B34E mov ecx, edi
        CallAt(c, 0x004B1AD0, 0x0048B355);  // 0048B350 call 0x004B1AD0
    }
    c.edi = R32(c.edi);  // 0048B355 mov edi, [edi]
    c.ebx = c.esi + c.esi * 2;  // 0048B357 lea ebx, [esi+esi*2]
    c.ebx = c.ebx << 3u;  // 0048B35A shl ebx, 0x03
    c.eax = R32(c.edi + c.ebx * 1 + 0x8u);  // 0048B35D mov eax, [edi+ebx*1+0x08]
    c.edi = c.edi + c.ebx;  // 0048B361 add edi, ebx
    if (int32_t(c.eax) == 0) {  // 0048B365 jnbe 0x0048B372
        Push(c, 0x4u);  // 0048B367 push 0x04
        Push(c, 0x1u);  // 0048B369 push 0x01
        c.ecx = c.edi;  // 0048B36B mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x0048B372);  // 0048B36D call 0x0045C4A0
    }
    c.edi = R32(c.edi);  // 0048B372 mov edi, [edi]
    LoadSS(c, 0, R32(0x922EACu));  // 0048B374 movss xmm0, dword ptr [0x00922EAC]
    c.ebp = R32(c.edi);  // 0048B37C mov ebp, [edi]
    Push(c, 0x14u);  // 0048B37E push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0048B380 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x0048B38C);  // 0048B386 call [0x00922928]
    c.edi = R32(c.esp + 0x30u);  // 0048B38C mov edi, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 0048B390 add esp, 0x04
    if (c.eax != 0) {  // 0048B395 jz 0x0048B3B3
        c.edx = R32(c.esp + 0x14u);  // 0048B397 mov edx, [esp+0x14]
        W32(c.eax, 0x7F8FE8u);  // 0048B39B mov dword ptr [eax], 0x7F8FE8
        W32(c.eax + 0x4u, 0x489870u);  // 0048B3A1 mov dword ptr [eax+0x04], 0x489870
        W32(c.eax + 0x8u, c.edi);  // 0048B3A8 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 0048B3AB mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.edx);  // 0048B3AE mov [eax+0x10], edx
        goto loc_0048B3B5;  // 0048B3B1 jmp 0x0048B3B5
    }
    c.eax = 0u;  // 0048B3B3 xor eax, eax
loc_0048B3B5:
    Push(c, 0x0u);  // 0048B3B5 push 0x00
    Push(c, c.eax);  // 0048B3B7 push eax
    Push(c, c.edi);  // 0048B3B8 push edi
    Push(c, 0x0u);  // 0048B3B9 push 0x00
    Push(c, 0x0u);  // 0048B3BB push 0x00
    Push(c, 0x0u);  // 0048B3BD push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048B3C5);  // 0048B3BF call [0x0092216C]
    Push(c, c.edi);  // 0048B3C5 push edi
    CallAt(c, 0x0011DB20, 0x0048B3CB);  // 0048B3C6 call 0x0011DB20
    c.ebp = c.eax;  // 0048B3CB mov ebp, eax
    c.esp = c.esp + 0x1Cu;  // 0048B3CD add esp, 0x1C
    if (c.ebp == 0) {  // 0048B3D2 jnz 0x0048B3D9
        c.ebp = 0x922E94u;  // 0048B3D4 mov ebp, 0x922E94
    }
    Push(c, 0x19C98AF3u);  // 0048B3D9 push 0x19C98AF3
    c.ecx = c.ebp;  // 0048B3DE mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0048B3E5);  // 0048B3E0 call 0x0011DB70
    if (c.eax == 0) {  // 0048B3E7 jnz 0x0048B403
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0048B3E9 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 0048B3EE mov byte ptr [esp+0x14], al
        c.ecx = R32(c.esp + 0x14u);  // 0048B3F2 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 0048B3F6 push ecx
        Push(c, 0x19C98AF3u);  // 0048B3F7 push 0x19C98AF3
        c.ecx = c.ebp;  // 0048B3FC mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0048B403);  // 0048B3FE call 0x0011EA10
    }
    Push(c, c.edi);  // 0048B403 push edi
    W8(c.eax, uint8_t(0x1u));  // 0048B404 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x0048B40C);  // 0048B407 call 0x0011DB20
    c.ebp = c.eax;  // 0048B40C mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0048B40E add esp, 0x04
    if (c.ebp == 0) {  // 0048B413 jnz 0x0048B41A
        c.ebp = 0x922E94u;  // 0048B415 mov ebp, 0x922E94
    }
    Push(c, 0x16257847u);  // 0048B41A push 0x16257847
    c.ecx = c.ebp;  // 0048B41F mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0048B426);  // 0048B421 call 0x0011DB70
    if (c.eax == 0) {  // 0048B428 jnz 0x0048B445
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0048B42A mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 0048B430 mov byte ptr [esp+0x14], dl
        c.eax = R32(c.esp + 0x14u);  // 0048B434 mov eax, [esp+0x14]
        Push(c, c.eax);  // 0048B438 push eax
        Push(c, 0x16257847u);  // 0048B439 push 0x16257847
        c.ecx = c.ebp;  // 0048B43E mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0048B445);  // 0048B440 call 0x0011EA10
    }
    Push(c, c.edi);  // 0048B445 push edi
    W8(c.eax, uint8_t(0x1u));  // 0048B446 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x0048B44E);  // 0048B449 call 0x0011DB20
    c.ebp = c.eax;  // 0048B44E mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0048B450 add esp, 0x04
    if (c.ebp == 0) {  // 0048B455 jnz 0x0048B45C
        c.ebp = 0x922E94u;  // 0048B457 mov ebp, 0x922E94
    }
    Push(c, 0xE3889522u);  // 0048B45C push 0xE3889522
    c.ecx = c.ebp;  // 0048B461 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0048B468);  // 0048B463 call 0x0011DB70
    if (c.eax == 0) {  // 0048B46A jnz 0x0048B487
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0048B46C mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.ecx & 0xFF)));  // 0048B472 mov byte ptr [esp+0x14], cl
        c.edx = R32(c.esp + 0x14u);  // 0048B476 mov edx, [esp+0x14]
        Push(c, c.edx);  // 0048B47A push edx
        Push(c, 0xE3889522u);  // 0048B47B push 0xE3889522
        c.ecx = c.ebp;  // 0048B480 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0048B487);  // 0048B482 call 0x0011EA10
    }
    Push(c, c.esi);  // 0048B487 push esi
    W8(c.eax, uint8_t(0x1u));  // 0048B488 mov byte ptr [eax], 0x01
    c.eax = c.esp + 0x18u;  // 0048B48B lea eax, [esp+0x18]
    Push(c, 0x7FAC70u);  // 0048B48F push 0x7FAC70
    Push(c, c.eax);  // 0048B494 push eax
    CallAt(c, 0x0011A7D0, 0x0048B49A);  // 0048B495 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 0048B49A add esp, 0x0C
    Push(c, c.eax);  // 0048B49D push eax
    Push(c, c.edi);  // 0048B49E push edi
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0048B49F mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011DB20, 0x0048B4A9);  // 0048B4A4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048B4A9 add esp, 0x04
    if (c.eax == 0) {  // 0048B4AE jnz 0x0048B4B5
        c.eax = 0x922E94u;  // 0048B4B0 mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048B4B5 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048B4BA mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048B4C1);  // 0048B4BC call 0x00458DA0
    c.ecx = c.eax;  // 0048B4C1 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048B4C8);  // 0048B4C3 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0048B4C8 lea ecx, [esp+0x14]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0048B4CC mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x0048B4D6);  // 0048B4D1 call 0x0011D640
    Push(c, 0xCu);  // 0048B4D6 push 0x0C
    CallAt(c, R32(0x922928u), 0x0048B4DE);  // 0048B4D8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0048B4DE add esp, 0x04
    if (c.eax != 0) {  // 0048B4E3 jz 0x0048B4F7
        W32(c.eax, 0x7F5BA0u);  // 0048B4E5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x471370u);  // 0048B4EB mov dword ptr [eax+0x04], 0x471370
        W32(c.eax + 0x8u, c.edi);  // 0048B4F2 mov [eax+0x08], edi
        goto loc_0048B4F9;  // 0048B4F5 jmp 0x0048B4F9
    }
    c.eax = 0u;  // 0048B4F7 xor eax, eax
loc_0048B4F9:
    Push(c, 0x0u);  // 0048B4F9 push 0x00
    Push(c, c.eax);  // 0048B4FB push eax
    Push(c, c.edi);  // 0048B4FC push edi
    Push(c, 0x0u);  // 0048B4FD push 0x00
    Push(c, 0x0u);  // 0048B4FF push 0x00
    Push(c, 0x0u);  // 0048B501 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048B509);  // 0048B503 call [0x0092216C]
    c.ecx = 0u;  // 0048B509 xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(0x8C6268u)));  // 0048B50B mov cl, byte ptr [0x008C6268]
    c.esp = c.esp + 0x18u;  // 0048B511 add esp, 0x18
    Push(c, c.ecx);  // 0048B514 push ecx
    Push(c, c.ecx);  // 0048B515 push ecx
    c.eax = c.esp;  // 0048B516 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048B518 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0048B51C mov [eax], edi
    CallAt(c, 0x00471170, 0x0048B523);  // 0048B51E call 0x00471170
    c.ebp = R32(0x921D04u);  // 0048B523 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x938u);  // 0048B529 mov eax, [ebp+0x938]
    c.ebp = c.ebp + 0x930u;  // 0048B52F add ebp, 0x930
    c.esp = c.esp + 0x8u;  // 0048B535 add esp, 0x08
    if (c.esi >= c.eax) {  // 0048B53A jb 0x0048B54B
        c.edx = c.esi + 0x4u;  // 0048B53C lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048B53F push edx
        c.eax = c.esi + 0x1u;  // 0048B540 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048B543 push eax
        c.ecx = c.ebp;  // 0048B544 mov ecx, ebp
        CallAt(c, 0x004B1AD0, 0x0048B54B);  // 0048B546 call 0x004B1AD0
    }
    c.eax = R32(c.ebp);  // 0048B54B mov eax, [ebp]
    c.eax = c.eax + c.ebx;  // 0048B54E add eax, ebx
    W32(c.eax + 0x14u, c.edi);  // 0048B550 mov [eax+0x14], edi
    c.edi = R32(0x921D04u);  // 0048B553 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x938u);  // 0048B559 mov eax, [edi+0x938]
    c.edi = c.edi + 0x930u;  // 0048B55F add edi, 0x930
    if (c.esi >= c.eax) {  // 0048B567 jb 0x0048B578
        c.ecx = c.esi + 0x4u;  // 0048B569 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048B56C push ecx
        c.edx = c.esi + 0x1u;  // 0048B56D lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048B570 push edx
        c.ecx = c.edi;  // 0048B571 mov ecx, edi
        CallAt(c, 0x004B1AD0, 0x0048B578);  // 0048B573 call 0x004B1AD0
    }
    c.eax = R32(c.edi);  // 0048B578 mov eax, [edi]
    SetLow8(c.ecx, uint32_t(R8(0x8C6268u)));  // 0048B57A mov cl, byte ptr [0x008C6268]
    c.ebp = R32(c.esp + 0x10u);  // 0048B580 mov ebp, [esp+0x10]
    c.eax = c.eax + c.ebx;  // 0048B584 add eax, ebx
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0048B586 mov byte ptr [eax+0x0C], cl
    c.edi = R32(0x921D04u);  // 0048B589 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x938u);  // 0048B58F mov eax, [edi+0x938]
    c.edi = c.edi + 0x930u;  // 0048B595 add edi, 0x930
    c.ebp = c.ebp + 0x989680u;  // 0048B59B add ebp, 0x989680
    if (c.esi >= c.eax) {  // 0048B5A3 jb 0x0048B5B2
        c.edx = c.esi + 0x4u;  // 0048B5A5 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048B5A8 push edx
        c.esi = c.esi + 1u;  // 0048B5A9 inc esi
        Push(c, c.esi);  // 0048B5AA push esi
        c.ecx = c.edi;  // 0048B5AB mov ecx, edi
        CallAt(c, 0x004B1AD0, 0x0048B5B2);  // 0048B5AD call 0x004B1AD0
    }
    c.eax = R32(c.edi);  // 0048B5B2 mov eax, [edi]
    c.esi = R32(c.esp + 0x28u);  // 0048B5B4 mov esi, [esp+0x28]
    c.eax = c.eax + c.ebx;  // 0048B5B8 add eax, ebx
    W32(c.eax + 0x10u, c.ebp);  // 0048B5BA mov [eax+0x10], ebp
    W8(c.esi, uint8_t(0x1u));  // 0048B5BD mov byte ptr [esi], 0x01
loc_0048B5C0:
    c.eax = R32(c.esp + 0x30u);  // 0048B5C0 mov eax, [esp+0x30]
    ua = c.eax;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0048B5C6 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != 0) {  // 0048B5CE jz 0x0048B5D9
        Push(c, c.eax);  // 0048B5D0 push eax
        CallAt(c, 0x002F5E10, 0x0048B5D6);  // 0048B5D1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0048B5D6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 0048B5D9 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0048B5DD pop edi
    c.eax = c.esi;  // 0048B5DE mov eax, esi
    c.esi = Pop(c);  // 0048B5E0 pop esi
    c.ebp = Pop(c);  // 0048B5E1 pop ebp
    W32(c.fs_base, c.ecx);  // 0048B5E2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048B5E9 pop ebx
    c.esp = c.esp + 0x14u;  // 0048B5EA add esp, 0x14
    return Ret(c);  // 0048B5ED ret
}

// BroLvl_oran_PlaneStrafeRun (0048E320): the texts stuka, spitfire; calls ScriptString_Equals, ScriptString_FromText, BroLvl_oran_SpawnStuka_2, BroLvl_oran_SpawnSpitfire_2, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_Release; the script interface's 0x922AF8, 0x922AF0, 0x922928, 0x92216C; an SEH frame
void BroLvl_oran_PlaneStrafeRun(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0048E320 push 0xFFFFFFFF
    Push(c, 0x34165Fu);  // 0048E322 push 0x34165F
    c.eax = R32(c.fs_base);  // 0048E327 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048E32D push eax
    W32(c.fs_base, c.esp);  // 0048E32E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0048E335 sub esp, 0x14
    Push(c, c.ebx);  // 0048E338 push ebx
    Push(c, c.ebp);  // 0048E339 push ebp
    Push(c, c.esi);  // 0048E33A push esi
    Push(c, c.edi);  // 0048E33B push edi
    c.eax = c.esp + 0x3Cu;  // 0048E33C lea eax, [esp+0x3C]
    Push(c, 0x7F4970u);  // 0048E340 push 0x7F4970
    Push(c, c.eax);  // 0048E345 push eax
    W32(c.esp + 0x34u, 0x0u);  // 0048E346 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D7C0, 0x0048E353);  // 0048E34E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0048E353 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0048E358 jz 0x0048E3C6
        c.ecx = R32(c.esp + 0x4Cu);  // 0048E35A mov ecx, [esp+0x4C]
        c.ebx = R32(c.esp + 0x40u);  // 0048E35E mov ebx, [esp+0x40]
        Push(c, c.ecx);  // 0048E362 push ecx
        c.edx = c.esp + 0x1Cu;  // 0048E363 lea edx, [esp+0x1C]
        Push(c, c.ebx);  // 0048E367 push ebx
        Push(c, c.edx);  // 0048E368 push edx
        CallAt(c, R32(0x922AF8u), 0x0048E36F);  // 0048E369 call [0x00922AF8]
        c.edx = R32(c.eax);  // 0048E36F mov edx, [eax]
        Push(c, c.ecx);  // 0048E371 push ecx
        c.ecx = c.esp;  // 0048E372 mov ecx, esp
        W32(c.ecx, c.edx);  // 0048E374 mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 0048E376 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0048E379 mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 0048E37C mov [ecx+0x04], edx
        W32(c.ecx + 0x8u, c.eax);  // 0048E37F mov [ecx+0x08], eax
        c.ecx = R32(c.esp + 0x58u);  // 0048E382 mov ecx, [esp+0x58]
        Push(c, c.ecx);  // 0048E386 push ecx
        c.edx = c.esp + 0x2Cu;  // 0048E387 lea edx, [esp+0x2C]
        Push(c, c.ebx);  // 0048E38B push ebx
        Push(c, c.edx);  // 0048E38C push edx
        CallAt(c, R32(0x922AF0u), 0x0048E393);  // 0048E38D call [0x00922AF0]
        c.edx = R32(c.eax);  // 0048E393 mov edx, [eax]
        Push(c, c.ecx);  // 0048E395 push ecx
        c.ecx = c.esp;  // 0048E396 mov ecx, esp
        W32(c.ecx, c.edx);  // 0048E398 mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 0048E39A mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0048E39D mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 0048E3A0 mov [ecx+0x04], edx
        Push(c, c.ecx);  // 0048E3A3 push ecx
        W32(c.ecx + 0x8u, c.eax);  // 0048E3A4 mov [ecx+0x08], eax
        c.ecx = c.esp;  // 0048E3A7 mov ecx, esp
        W32(c.esp + 0x34u, c.esp);  // 0048E3A9 mov [esp+0x34], esp
        Push(c, 0x7F4970u);  // 0048E3AD push 0x7F4970
        CallAt(c, 0x0011EB50, 0x0048E3B7);  // 0048E3B2 call 0x0011EB50
        c.ecx = c.esp + 0x38u;  // 0048E3B7 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0048E3BB push ecx
        CallAt(c, 0x00485240, 0x0048E3C1);  // 0048E3BC call 0x00485240
        goto loc_0048E447;  // 0048E3C1 jmp 0x0048E447
    }
    c.edx = c.esp + 0x3Cu;  // 0048E3C6 lea edx, [esp+0x3C]
    Push(c, 0x7F9158u);  // 0048E3CA push 0x7F9158
    Push(c, c.edx);  // 0048E3CF push edx
    CallAt(c, 0x0011D7C0, 0x0048E3D5);  // 0048E3D0 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0048E3D5 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0048E55B;  // 0048E3DA jz 0x0048E55B
    c.eax = R32(c.esp + 0x4Cu);  // 0048E3E0 mov eax, [esp+0x4C]
    c.ebx = R32(c.esp + 0x40u);  // 0048E3E4 mov ebx, [esp+0x40]
    Push(c, c.eax);  // 0048E3E8 push eax
    c.ecx = c.esp + 0x1Cu;  // 0048E3E9 lea ecx, [esp+0x1C]
    Push(c, c.ebx);  // 0048E3ED push ebx
    Push(c, c.ecx);  // 0048E3EE push ecx
    CallAt(c, R32(0x922AF8u), 0x0048E3F5);  // 0048E3EF call [0x00922AF8]
    Push(c, c.ecx);  // 0048E3F5 push ecx
    c.ecx = R32(c.eax);  // 0048E3F6 mov ecx, [eax]
    c.edx = c.esp;  // 0048E3F8 mov edx, esp
    W32(c.edx, c.ecx);  // 0048E3FA mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0048E3FC mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0048E3FF mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0048E402 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x58u);  // 0048E405 mov ecx, [esp+0x58]
    Push(c, c.ecx);  // 0048E409 push ecx
    W32(c.edx + 0x8u, c.eax);  // 0048E40A mov [edx+0x08], eax
    c.edx = c.esp + 0x2Cu;  // 0048E40D lea edx, [esp+0x2C]
    Push(c, c.ebx);  // 0048E411 push ebx
    Push(c, c.edx);  // 0048E412 push edx
    CallAt(c, R32(0x922AF0u), 0x0048E419);  // 0048E413 call [0x00922AF0]
    c.edx = R32(c.eax);  // 0048E419 mov edx, [eax]
    Push(c, c.ecx);  // 0048E41B push ecx
    c.ecx = c.esp;  // 0048E41C mov ecx, esp
    W32(c.ecx, c.edx);  // 0048E41E mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0048E420 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0048E423 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0048E426 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0048E429 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0048E42A mov [ecx+0x08], eax
    c.ecx = c.esp;  // 0048E42D mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0048E42F mov [esp+0x38], esp
    Push(c, 0x7F9158u);  // 0048E433 push 0x7F9158
    CallAt(c, 0x0011EB50, 0x0048E43D);  // 0048E438 call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 0048E43D lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0048E441 push ecx
    CallAt(c, 0x00485140, 0x0048E447);  // 0048E442 call 0x00485140
loc_0048E447:
    c.edi = R32(c.eax);  // 0048E447 mov edi, [eax]
    c.ebp = R32(c.esp + 0x78u);  // 0048E449 mov ebp, [esp+0x78]
    c.eax = R32(0x922EC0u);  // 0048E44D mov eax, [0x00922EC0]
    c.esp = c.esp + 0x28u;  // 0048E452 add esp, 0x28
    if (c.ebp != c.eax) {  // 0048E457 jz 0x0048E491
        Push(c, c.edi);  // 0048E459 push edi
        CallAt(c, 0x0011DB20, 0x0048E45F);  // 0048E45A call 0x0011DB20
        c.esi = c.eax;  // 0048E45F mov esi, eax
        c.esp = c.esp + 0x4u;  // 0048E461 add esp, 0x04
        if (c.esi == 0) {  // 0048E466 jnz 0x0048E46D
            c.esi = 0x922E94u;  // 0048E468 mov esi, 0x922E94
        }
        Push(c, 0x94CE1DDCu);  // 0048E46D push 0x94CE1DDC
        c.ecx = c.esi;  // 0048E472 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0048E479);  // 0048E474 call 0x0011DB70
        if (c.eax == 0) {  // 0048E47B jnz 0x0048E48F
            c.eax = R32(0x922EC0u);  // 0048E47D mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0048E482 push eax
            Push(c, 0x94CE1DDCu);  // 0048E483 push 0x94CE1DDC
            c.ecx = c.esi;  // 0048E488 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0048E48F);  // 0048E48A call 0x0011EA10
        }
        W32(c.eax, c.ebp);  // 0048E48F mov [eax], ebp
    }
    c.ebp = R32(c.esp + 0x54u);  // 0048E491 mov ebp, [esp+0x54]
    if (c.ebp != R32(0x922EC0u)) {  // 0048E49B jz 0x0048E4D5
        Push(c, c.edi);  // 0048E49D push edi
        CallAt(c, 0x0011DB20, 0x0048E4A3);  // 0048E49E call 0x0011DB20
        c.esi = c.eax;  // 0048E4A3 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0048E4A5 add esp, 0x04
        if (c.esi == 0) {  // 0048E4AA jnz 0x0048E4B1
            c.esi = 0x922E94u;  // 0048E4AC mov esi, 0x922E94
        }
        Push(c, 0x85AE1DDCu);  // 0048E4B1 push 0x85AE1DDC
        c.ecx = c.esi;  // 0048E4B6 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0048E4BD);  // 0048E4B8 call 0x0011DB70
        if (c.eax == 0) {  // 0048E4BF jnz 0x0048E4D3
            c.eax = R32(0x922EC0u);  // 0048E4C1 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0048E4C6 push eax
            Push(c, 0x85AE1DDCu);  // 0048E4C7 push 0x85AE1DDC
            c.ecx = c.esi;  // 0048E4CC mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0048E4D3);  // 0048E4CE call 0x0011EA10
        }
        W32(c.eax, c.ebp);  // 0048E4D3 mov [eax], ebp
    }
    Push(c, c.edi);  // 0048E4D5 push edi
    CallAt(c, 0x0011DB20, 0x0048E4DB);  // 0048E4D6 call 0x0011DB20
    c.esi = c.eax;  // 0048E4DB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0048E4DD add esp, 0x04
    if (c.esi == 0) {  // 0048E4E2 jnz 0x0048E4E9
        c.esi = 0x922E94u;  // 0048E4E4 mov esi, 0x922E94
    }
    Push(c, 0x16257847u);  // 0048E4E9 push 0x16257847
    c.ecx = c.esi;  // 0048E4EE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0048E4F5);  // 0048E4F0 call 0x0011DB70
    if (c.eax == 0) {  // 0048E4F7 jnz 0x0048E514
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0048E4F9 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 0048E4FF mov byte ptr [esp+0x10], dl
        c.eax = R32(c.esp + 0x10u);  // 0048E503 mov eax, [esp+0x10]
        Push(c, c.eax);  // 0048E507 push eax
        Push(c, 0x16257847u);  // 0048E508 push 0x16257847
        c.ecx = c.esi;  // 0048E50D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0048E514);  // 0048E50F call 0x0011EA10
    }
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x44u)));  // 0048E514 mov cl, byte ptr [esp+0x44]
    Push(c, 0x10u);  // 0048E518 push 0x10
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0048E51A mov byte ptr [eax], cl
    CallAt(c, R32(0x922928u), 0x0048E522);  // 0048E51C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0048E522 add esp, 0x04
    if (c.eax != 0) {  // 0048E527 jz 0x0048E53E
        W32(c.eax, 0x7F8F1Cu);  // 0048E529 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x48DA90u);  // 0048E52F mov dword ptr [eax+0x04], 0x48DA90
        W32(c.eax + 0x8u, c.edi);  // 0048E536 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 0048E539 mov [eax+0x0C], ebx
        goto loc_0048E540;  // 0048E53C jmp 0x0048E540
    }
    c.eax = 0u;  // 0048E53E xor eax, eax
loc_0048E540:
    Push(c, 0x0u);  // 0048E540 push 0x00
    Push(c, c.eax);  // 0048E542 push eax
    Push(c, c.edi);  // 0048E543 push edi
    Push(c, 0x0u);  // 0048E544 push 0x00
    Push(c, 0x0u);  // 0048E546 push 0x00
    Push(c, 0x0u);  // 0048E548 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048E550);  // 0048E54A call [0x0092216C]
    c.esi = R32(c.esp + 0x4Cu);  // 0048E550 mov esi, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 0048E554 add esp, 0x18
    W32(c.esi, c.edi);  // 0048E557 mov [esi], edi
    goto loc_0048E567;  // 0048E559 jmp 0x0048E567
loc_0048E55B:
    c.esi = R32(c.esp + 0x34u);  // 0048E55B mov esi, [esp+0x34]
    c.edx = R32(0x922E84u);  // 0048E55F mov edx, [0x00922E84]
    W32(c.esi, c.edx);  // 0048E565 mov [esi], edx
loc_0048E567:
    c.ecx = c.esp + 0x3Cu;  // 0048E567 lea ecx, [esp+0x3C]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0048E56B mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048E578);  // 0048E573 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 0048E578 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0048E57C pop edi
    c.eax = c.esi;  // 0048E57D mov eax, esi
    c.esi = Pop(c);  // 0048E57F pop esi
    c.ebp = Pop(c);  // 0048E580 pop ebp
    W32(c.fs_base, c.ecx);  // 0048E581 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048E588 pop ebx
    c.esp = c.esp + 0x20u;  // 0048E589 add esp, 0x20
    return Ret(c);  // 0048E58C ret
}

// BroLvl_oran_NameScriptVehicles (00490360): the texts script_vehicle, temp_name_; calls ScriptString_Copy, Scr_SetMenuStrings, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrHandle_GetString2B28, Scr_HashScriptString, ScrHandle_GetString2B50, ScrString_AppendInt, DynArray_PushBack, Scr_StartThread_ent_ORAN, Scr_Free; the script interface's 0x922B54, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_oran_NameScriptVehicles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00490360 push 0xFFFFFFFF
    Push(c, 0x341859u);  // 00490362 push 0x341859
    c.eax = R32(c.fs_base);  // 00490367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0049036D push eax
    W32(c.fs_base, c.esp);  // 0049036E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00490375 sub esp, 0x20
    Push(c, c.ebx);  // 00490378 push ebx
    Push(c, c.ebp);  // 00490379 push ebp
    Push(c, c.esi);  // 0049037A push esi
    Push(c, c.edi);  // 0049037B push edi
    c.eax = R32(0x921D04u);  // 0049037C mov eax, [0x00921D04]
    c.edi = 0u;  // 00490381 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x38u, c.edi);  // 00490385 mov [esp+0x38], edi
    if (ua != ub) {  // 00490389 jz 0x00490390
        c.esi = c.eax + 0x4u;  // 0049038B lea esi, [eax+0x04]
        goto loc_00490392;  // 0049038E jmp 0x00490392
    }
    c.esi = 0u;  // 00490390 xor esi, esi
loc_00490392:
    Push(c, c.ecx);  // 00490392 push ecx
    c.eax = c.esp + 0x44u;  // 00490393 lea eax, [esp+0x44]
    c.ecx = c.esp;  // 00490397 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00490399 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0049039D push eax
    CallAt(c, 0x0011D5E0, 0x004903A3);  // 0049039E call 0x0011D5E0
    Push(c, c.ecx);  // 004903A3 push ecx
    c.ecx = R32(c.esi);  // 004903A4 mov ecx, [esi]
    c.eax = c.esp;  // 004903A6 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004903A8 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004903AC mov [eax], ecx
    CallAt(c, 0x0015D170, 0x004903B3);  // 004903AE call 0x0015D170
    c.esp = c.esp + 0x8u;  // 004903B3 add esp, 0x08
    W32(c.esp + 0x24u, c.edi);  // 004903B6 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 004903BA mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 004903BE mov [esp+0x2C], edi
    Push(c, 0x83AB78u);  // 004903C2 push 0x83AB78
    c.ecx = c.esp + 0x14u;  // 004903C7 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 004903CB mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011EB50, 0x004903D5);  // 004903D0 call 0x0011EB50
    Push(c, c.edi);  // 004903D5 push edi
    c.edx = c.esp + 0x28u;  // 004903D6 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004903DA push edx
    c.eax = 0xA106E9BDu;  // 004903DB mov eax, 0xA106E9BD
    Push(c, c.eax);  // 004903E0 push eax
    c.eax = c.esp + 0x1Cu;  // 004903E1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004903E5 push eax
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 004903E6 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011F5D0, 0x004903F0);  // 004903EB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004903F0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004903F3 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 004903F7 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x00490401);  // 004903FC call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 00490401 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 00490405 xor eax, eax
    c.esi = 0u;  // 00490407 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0049040B setnle al
    if (c.eax == c.edi) goto loc_00490678;  // 00490410 jz 0x00490678
loc_00490416:
    if (c.esi >= c.ecx) {  // 00490418 jb 0x0049042B
        c.edx = c.esi + 0x4u;  // 0049041A lea edx, [esi+0x04]
        Push(c, c.edx);  // 0049041D push edx
        c.eax = c.esi + 0x1u;  // 0049041E lea eax, [esi+0x01]
        Push(c, c.eax);  // 00490421 push eax
        c.ecx = c.esp + 0x2Cu;  // 00490422 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0049042B);  // 00490426 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x24u);  // 0049042B mov ecx, [esp+0x24]
    c.edx = c.esp + 0x10u;  // 0049042F lea edx, [esp+0x10]
    c.ecx = c.ecx + c.esi * 4;  // 00490433 lea ecx, [ecx+esi*4]
    Push(c, c.edx);  // 00490436 push edx
    CallAt(c, 0x00119DE0, 0x0049043C);  // 00490437 call 0x00119DE0
    Push(c, c.eax);  // 0049043C push eax
    c.eax = c.esp + 0x20u;  // 0049043D lea eax, [esp+0x20]
    Push(c, c.eax);  // 00490441 push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 00490442 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D8B0, 0x0049044C);  // 00490447 call 0x0011D8B0
    c.ebp = R32(c.eax);  // 0049044C mov ebp, [eax]
    c.esp = c.esp + 0x8u;  // 0049044E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00490451 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00490455 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x0049045F);  // 0049045A call 0x0011D640
    if (c.esi >= R32(c.esp + 0x2Cu)) {  // 00490463 jb 0x00490476
        c.edx = c.esi + 0x4u;  // 00490465 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00490468 push edx
        c.eax = c.esi + 0x1u;  // 00490469 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0049046C push eax
        c.ecx = c.esp + 0x2Cu;  // 0049046D lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00490476);  // 00490471 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x24u);  // 00490476 mov ecx, [esp+0x24]
    c.edx = c.esp + 0x14u;  // 0049047A lea edx, [esp+0x14]
    c.ecx = c.ecx + c.esi * 4;  // 0049047E lea ecx, [ecx+esi*4]
    Push(c, c.edx);  // 00490481 push edx
    CallAt(c, 0x00119EF0, 0x00490487);  // 00490482 call 0x00119EF0
    ua = R32(c.eax); ub = c.edi;
    c.ecx = c.esp + 0x14u;  // 00490489 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0049048D setz bl
    CallAt(c, 0x0011D640, 0x00490495);  // 00490490 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00490497 jz 0x004904F8
        Push(c, c.esi);  // 00490499 push esi
        c.eax = c.esp + 0x1Cu;  // 0049049A lea eax, [esp+0x1C]
        Push(c, 0x7FADE0u);  // 0049049E push 0x7FADE0
        Push(c, c.eax);  // 004904A3 push eax
        CallAt(c, 0x0011A7D0, 0x004904A9);  // 004904A4 call 0x0011A7D0
        c.esp = c.esp + 0xCu;  // 004904A9 add esp, 0x0C
        c.ebx = c.eax;  // 004904AC mov ebx, eax
        ua = c.esi; ub = R32(c.esp + 0x2Cu);
        W8(c.esp + 0x38u, uint8_t(0x4u));  // 004904B2 mov byte ptr [esp+0x38], 0x04
        if (ua >= ub) {  // 004904B7 jb 0x004904CA
            c.edx = c.esi + 0x4u;  // 004904B9 lea edx, [esi+0x04]
            Push(c, c.edx);  // 004904BC push edx
            c.eax = c.esi + 0x1u;  // 004904BD lea eax, [esi+0x01]
            Push(c, c.eax);  // 004904C0 push eax
            c.ecx = c.esp + 0x2Cu;  // 004904C1 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x004904CA);  // 004904C5 call 0x00015A90
        }
        c.ecx = R32(c.esp + 0x24u);  // 004904CA mov ecx, [esp+0x24]
        Push(c, c.ecx);  // 004904CE push ecx
        c.edi = c.ecx + c.esi * 4;  // 004904CF lea edi, [ecx+esi*4]
        c.ecx = c.esp;  // 004904D2 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 004904D4 mov [esp+0x24], esp
        Push(c, c.ebx);  // 004904D8 push ebx
        CallAt(c, 0x0011D5E0, 0x004904DE);  // 004904D9 call 0x0011D5E0
        c.edx = R32(c.edi);  // 004904DE mov edx, [edi]
        Push(c, c.edx);  // 004904E0 push edx
        CallAt(c, R32(0x922B54u), 0x004904E7);  // 004904E1 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 004904E7 add esp, 0x08
        c.ecx = c.esp + 0x18u;  // 004904EA lea ecx, [esp+0x18]
        W8(c.esp + 0x38u, uint8_t(0x1u));  // 004904EE mov byte ptr [esp+0x38], 0x01
        CallAt(c, 0x0011D640, 0x004904F8);  // 004904F3 call 0x0011D640
    }
    if (c.ebp == 0x53C4DEA5u) {  // 004904FE jnz 0x00490562
        if (c.esi >= R32(c.esp + 0x2Cu)) {  // 00490504 jb 0x00490517
            c.ecx = c.esi + 0x4u;  // 00490506 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 00490509 push ecx
            c.edx = c.esi + 0x1u;  // 0049050A lea edx, [esi+0x01]
            Push(c, c.edx);  // 0049050D push edx
            c.ecx = c.esp + 0x2Cu;  // 0049050E lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x00490517);  // 00490512 call 0x00015A90
        }
        c.eax = R32(c.esp + 0x24u);  // 00490517 mov eax, [esp+0x24]
        c.ecx = R32(0x921D04u);  // 0049051B mov ecx, [0x00921D04]
        c.eax = c.eax + c.esi * 4;  // 00490521 lea eax, [eax+esi*4]
        c.ecx = c.ecx + 0x790u;  // 00490524 add ecx, 0x790
        Push(c, c.eax);  // 0049052A push eax
        CallAt(c, 0x00015B50, 0x00490530);  // 0049052B call 0x00015B50
        c.eax = R32(0x921D04u);  // 00490530 mov eax, [0x00921D04]
        c.ecx = R32(c.eax + 0x798u);  // 00490535 mov ecx, [eax+0x798]
        c.edx = R32(c.eax + 0x790u);  // 0049053B mov edx, [eax+0x790]
        c.eax = c.edx + c.ecx * 4 - 0x4u;  // 00490541 lea eax, [edx+ecx*4-0x04]
        c.eax = R32(c.eax);  // 00490545 mov eax, [eax]
        c.ecx = 0u;  // 00490547 xor ecx, ecx
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00490549 mov cl, byte ptr [0x00922ED0]
        Push(c, c.ecx);  // 0049054F push ecx
        Push(c, c.ecx);  // 00490550 push ecx
        c.ecx = c.esp;  // 00490551 mov ecx, esp
        W32(c.ecx, c.eax);  // 00490553 mov [ecx], eax
        CallAt(c, 0x00489100, 0x0049055A);  // 00490555 call 0x00489100
        c.esp = c.esp + 0x8u;  // 0049055A add esp, 0x08
        goto loc_00490662;  // 0049055D jmp 0x00490662
    }
    if (c.ebp != 0x67D3085u) goto loc_0049062A;  // 00490568 jnz 0x0049062A
    if (c.esi >= R32(c.esp + 0x2Cu)) {  // 00490572 jb 0x00490585
        c.eax = c.esi + 0x4u;  // 00490574 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00490577 push eax
        c.ecx = c.esi + 0x1u;  // 00490578 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0049057B push ecx
        c.ecx = c.esp + 0x2Cu;  // 0049057C lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00490585);  // 00490580 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x24u);  // 00490585 mov edx, [esp+0x24]
    c.ecx = R32(0x921D04u);  // 00490589 mov ecx, [0x00921D04]
    c.eax = c.edx + c.esi * 4;  // 0049058F lea eax, [edx+esi*4]
    c.ecx = c.ecx + 0x790u;  // 00490592 add ecx, 0x790
    Push(c, c.eax);  // 00490598 push eax
    CallAt(c, 0x00015B50, 0x0049059E);  // 00490599 call 0x00015B50
    c.eax = R32(0x921D04u);  // 0049059E mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x798u);  // 004905A3 mov ecx, [eax+0x798]
    c.edx = R32(c.eax + 0x790u);  // 004905A9 mov edx, [eax+0x790]
    c.eax = c.edx + c.ecx * 4 - 0x4u;  // 004905AF lea eax, [edx+ecx*4-0x04]
    c.eax = R32(c.eax);  // 004905B3 mov eax, [eax]
    c.ecx = 0u;  // 004905B5 xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004905B7 mov cl, byte ptr [0x00922ED0]
    Push(c, c.ecx);  // 004905BD push ecx
    Push(c, c.ecx);  // 004905BE push ecx
    c.ecx = c.esp;  // 004905BF mov ecx, esp
    W32(c.ecx, c.eax);  // 004905C1 mov [ecx], eax
    CallAt(c, 0x00489100, 0x004905C8);  // 004905C3 call 0x00489100
    c.eax = R32(c.esp + 0x34u);  // 004905C8 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 004905CC add esp, 0x08
    if (c.esi >= c.eax) {  // 004905D1 jb 0x004905E4
        c.eax = c.esi + 0x4u;  // 004905D3 lea eax, [esi+0x04]
        Push(c, c.eax);  // 004905D6 push eax
        c.ecx = c.esi + 0x1u;  // 004905D7 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 004905DA push ecx
        c.ecx = c.esp + 0x2Cu;  // 004905DB lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004905E4);  // 004905DF call 0x00015A90
    }
    c.edx = R32(c.esp + 0x24u);  // 004905E4 mov edx, [esp+0x24]
    c.edi = R32(c.edx + c.esi * 4);  // 004905E8 mov edi, [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 004905EB lea eax, [edx+esi*4]
    Push(c, 0x10u);  // 004905EE push 0x10
    CallAt(c, R32(0x922928u), 0x004905F6);  // 004905F0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004905F6 add esp, 0x04
    if (c.eax != 0) {  // 004905FB jz 0x00490613
        W32(c.eax, 0x7F4ADCu);  // 004905FD mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x48F680u);  // 00490603 mov dword ptr [eax+0x04], 0x48F680
        W32(c.eax + 0x8u, c.edi);  // 0049060A mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 0049060D mov byte ptr [eax+0x0C], 0x01
        goto loc_00490615;  // 00490611 jmp 0x00490615
    }
    c.eax = 0u;  // 00490613 xor eax, eax
loc_00490615:
    Push(c, 0x0u);  // 00490615 push 0x00
    Push(c, c.eax);  // 00490617 push eax
    Push(c, c.edi);  // 00490618 push edi
    Push(c, 0x0u);  // 00490619 push 0x00
    Push(c, 0x0u);  // 0049061B push 0x00
    Push(c, 0x0u);  // 0049061D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00490625);  // 0049061F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00490625 add esp, 0x18
    goto loc_00490662;  // 00490628 jmp 0x00490662
loc_0049062A:
    if (c.ebp != 0x9EAB5492u) goto loc_00490662;  // 00490630 jnz 0x00490662
    if (c.esi >= R32(c.esp + 0x2Cu)) {  // 00490636 jb 0x00490649
        c.ecx = c.esi + 0x4u;  // 00490638 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0049063B push ecx
        c.edx = c.esi + 0x1u;  // 0049063C lea edx, [esi+0x01]
        Push(c, c.edx);  // 0049063F push edx
        c.ecx = c.esp + 0x2Cu;  // 00490640 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00490649);  // 00490644 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x24u);  // 00490649 mov eax, [esp+0x24]
    c.ecx = R32(0x921D04u);  // 0049064D mov ecx, [0x00921D04]
    c.eax = c.eax + c.esi * 4;  // 00490653 lea eax, [eax+esi*4]
    c.ecx = c.ecx + 0x790u;  // 00490656 add ecx, 0x790
    Push(c, c.eax);  // 0049065C push eax
    CallAt(c, 0x00015B50, 0x00490662);  // 0049065D call 0x00015B50
loc_00490662:
    c.ecx = R32(c.esp + 0x2Cu);  // 00490662 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00490666 inc esi
    c.eax = 0u;  // 00490667 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0049066B setl al
    c.edi = 0u;  // 0049066E xor edi, edi
    if (c.eax != c.edi) goto loc_00490416;  // 00490672 jnz 0x00490416
loc_00490678:
    c.eax = R32(c.esp + 0x24u);  // 00490678 mov eax, [esp+0x24]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0049067E mov byte ptr [esp+0x38], 0x00
    if (ua != ub) {  // 00490683 jz 0x0049068E
        Push(c, c.eax);  // 00490685 push eax
        CallAt(c, 0x002F5E10, 0x0049068B);  // 00490686 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0049068B add esp, 0x04
    }
    c.ecx = c.esp + 0x40u;  // 0049068E lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00490692 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049069F);  // 0049069A call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 0049069F mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 004906A3 pop edi
    c.esi = Pop(c);  // 004906A4 pop esi
    c.ebp = Pop(c);  // 004906A5 pop ebp
    W32(c.fs_base, c.ecx);  // 004906A6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004906AD pop ebx
    c.esp = c.esp + 0x2Cu;  // 004906AE add esp, 0x2C
    return Ret(c);  // 004906B1 ret
}

// BroLvl_oran_RegisterHalftrackGunnerAnims (0049A9C0): the oran_halftrack_gunner anim set stored and its keys registered in the level's map; the texts oran_halftrack_gunner; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_oran_RegisterHalftrackGunnerAnims(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0049A9C0 sub esp, 0x10
    c.ecx = R32(0x921D04u);  // 0049A9C3 mov ecx, [0x00921D04]
    Push(c, c.ebx);  // 0049A9C9 push ebx
    Push(c, c.ebp);  // 0049A9CA push ebp
    Push(c, c.esi);  // 0049A9CB push esi
    Push(c, c.edi);  // 0049A9CC push edi
    Push(c, 0x7F8EE8u);  // 0049A9CD push 0x7F8EE8
    c.eax = c.esp + 0x14u;  // 0049A9D2 lea eax, [esp+0x14]
    c.edi = 0x3AA339EDu;  // 0049A9D6 mov edi, 0x3AA339ED
    Push(c, c.eax);  // 0049A9DB push eax
    c.ecx = c.ecx + 0x238u;  // 0049A9DC add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 0049A9E2 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x0049A9EB);  // 0049A9E6 call 0x00461120
    c.ecx = c.eax;  // 0049A9EB mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0049A9F2);  // 0049A9ED call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 0049A9F2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0049A9F6 push ecx
    c.ecx = R32(0x921D04u);  // 0049A9F7 mov ecx, [0x00921D04]
    c.ebx = 0x8AA69263u;  // 0049A9FD mov ebx, 0x8AA69263
    c.ecx = c.ecx + 0x19Cu;  // 0049AA02 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 0049AA08 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0049AA0C mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x0049AA15);  // 0049AA10 call 0x004641E0
    c.esi = c.eax;  // 0049AA15 mov esi, eax
    c.edx = c.esp + 0x18u;  // 0049AA17 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0049AA1B push edx
    c.eax = c.esp + 0x14u;  // 0049AA1C lea eax, [esp+0x14]
    Push(c, c.eax);  // 0049AA20 push eax
    c.ecx = c.esi;  // 0049AA21 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049AA28);  // 0049AA23 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0049AA28 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0049AA2C mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0049AA2F xor ebp, ebp
    if (c.eax == c.ecx) {  // 0049AA33 jnz 0x0049AA50
        c.ecx = c.esp + 0x18u;  // 0049AA35 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0049AA39 push ecx
        c.edx = c.esp + 0x14u;  // 0049AA3A lea edx, [esp+0x14]
        Push(c, c.edx);  // 0049AA3E push edx
        c.ecx = c.esi;  // 0049AA3F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049AA41 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049AA45 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049AA4E);  // 0049AA49 call 0x004608A0
        c.eax = R32(c.eax);  // 0049AA4E mov eax, [eax]
    }
    c.ecx = R32(0x8C64FCu);  // 0049AA50 mov ecx, [0x008C64FC]
    W32(c.eax + 0xCu, c.ecx);  // 0049AA56 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049AA59 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049AA5F lea edx, [esp+0x18]
    c.ebx = 0x7B125415u;  // 0049AA63 mov ebx, 0x7B125415
    Push(c, c.edx);  // 0049AA68 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049AA69 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049AA6F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049AA73 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049AA7C);  // 0049AA77 call 0x004641E0
    c.esi = c.eax;  // 0049AA7C mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049AA7E lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049AA82 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049AA83 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049AA87 push ecx
    c.ecx = c.esi;  // 0049AA88 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049AA8F);  // 0049AA8A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049AA8F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049AA96 jnz 0x0049AAB3
        c.edx = c.esp + 0x18u;  // 0049AA98 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049AA9C push edx
        c.eax = c.esp + 0x14u;  // 0049AA9D lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049AAA1 push eax
        c.ecx = c.esi;  // 0049AAA2 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049AAA4 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049AAA8 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049AAB1);  // 0049AAAC call 0x004608A0
        c.eax = R32(c.eax);  // 0049AAB1 mov eax, [eax]
    }
    c.ecx = R32(0x8C6508u);  // 0049AAB3 mov ecx, [0x008C6508]
    W32(c.eax + 0xCu, c.ecx);  // 0049AAB9 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049AABC mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049AAC2 lea edx, [esp+0x18]
    c.ebx = 0x1AF1B43u;  // 0049AAC6 mov ebx, 0x1AF1B43
    Push(c, c.edx);  // 0049AACB push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049AACC add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049AAD2 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049AAD6 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049AADF);  // 0049AADA call 0x004641E0
    c.esi = c.eax;  // 0049AADF mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049AAE1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049AAE5 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049AAE6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049AAEA push ecx
    c.ecx = c.esi;  // 0049AAEB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049AAF2);  // 0049AAED call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049AAF2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049AAF9 jnz 0x0049AB16
        c.edx = c.esp + 0x18u;  // 0049AAFB lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049AAFF push edx
        c.eax = c.esp + 0x14u;  // 0049AB00 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049AB04 push eax
        c.ecx = c.esi;  // 0049AB05 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049AB07 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049AB0B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049AB14);  // 0049AB0F call 0x004608A0
        c.eax = R32(c.eax);  // 0049AB14 mov eax, [eax]
    }
    c.ecx = R32(0x8C64F0u);  // 0049AB16 mov ecx, [0x008C64F0]
    W32(c.eax + 0xCu, c.ecx);  // 0049AB1C mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049AB1F mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049AB25 lea edx, [esp+0x18]
    c.ebx = 0x7ABF9074u;  // 0049AB29 mov ebx, 0x7ABF9074
    Push(c, c.edx);  // 0049AB2E push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049AB2F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049AB35 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049AB39 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049AB42);  // 0049AB3D call 0x004641E0
    c.esi = c.eax;  // 0049AB42 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049AB44 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049AB48 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049AB49 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049AB4D push ecx
    c.ecx = c.esi;  // 0049AB4E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049AB55);  // 0049AB50 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049AB55 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049AB5C jnz 0x0049AB79
        c.edx = c.esp + 0x18u;  // 0049AB5E lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049AB62 push edx
        c.eax = c.esp + 0x14u;  // 0049AB63 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049AB67 push eax
        c.ecx = c.esi;  // 0049AB68 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049AB6A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049AB6E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049AB77);  // 0049AB72 call 0x004608A0
        c.eax = R32(c.eax);  // 0049AB77 mov eax, [eax]
    }
    c.ecx = R32(0x8C6508u);  // 0049AB79 mov ecx, [0x008C6508]
    W32(c.eax + 0xCu, c.ecx);  // 0049AB7F mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049AB82 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049AB88 lea edx, [esp+0x18]
    c.ebx = 0xED32CEB0u;  // 0049AB8C mov ebx, 0xED32CEB0
    Push(c, c.edx);  // 0049AB91 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049AB92 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049AB98 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049AB9C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049ABA5);  // 0049ABA0 call 0x004641E0
    c.esi = c.eax;  // 0049ABA5 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049ABA7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049ABAB push eax
    c.ecx = c.esp + 0x1Cu;  // 0049ABAC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049ABB0 push ecx
    c.ecx = c.esi;  // 0049ABB1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049ABB8);  // 0049ABB3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049ABB8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049ABBF jnz 0x0049ABDC
        c.edx = c.esp + 0x18u;  // 0049ABC1 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049ABC5 push edx
        c.eax = c.esp + 0x14u;  // 0049ABC6 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049ABCA push eax
        c.ecx = c.esi;  // 0049ABCB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049ABCD mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049ABD1 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049ABDA);  // 0049ABD5 call 0x004608A0
        c.eax = R32(c.eax);  // 0049ABDA mov eax, [eax]
    }
    c.ecx = R32(0x8C64F0u);  // 0049ABDC mov ecx, [0x008C64F0]
    W32(c.eax + 0xCu, c.ecx);  // 0049ABE2 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049ABE5 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049ABEB lea edx, [esp+0x18]
    c.ebx = 0x18774CFFu;  // 0049ABEF mov ebx, 0x18774CFF
    Push(c, c.edx);  // 0049ABF4 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049ABF5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049ABFB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049ABFF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049AC08);  // 0049AC03 call 0x004641E0
    c.esi = c.eax;  // 0049AC08 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049AC0A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049AC0E push eax
    c.ecx = c.esp + 0x1Cu;  // 0049AC0F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049AC13 push ecx
    c.ecx = c.esi;  // 0049AC14 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049AC1B);  // 0049AC16 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049AC1B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049AC22 jnz 0x0049AC50
        c.edx = c.esp + 0x18u;  // 0049AC24 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049AC28 push edx
        c.eax = c.esp + 0x14u;  // 0049AC29 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049AC2D push eax
        c.ecx = c.esi;  // 0049AC2E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049AC30 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049AC34 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049AC3D);  // 0049AC38 call 0x004608A0
        c.eax = R32(c.eax);  // 0049AC3D mov eax, [eax]
        c.ecx = R32(0x8C6514u);  // 0049AC3F mov ecx, [0x008C6514]
        c.edi = Pop(c);  // 0049AC45 pop edi
        c.esi = Pop(c);  // 0049AC46 pop esi
        c.ebp = Pop(c);  // 0049AC47 pop ebp
        W32(c.eax + 0xCu, c.ecx);  // 0049AC48 mov [eax+0x0C], ecx
        c.ebx = Pop(c);  // 0049AC4B pop ebx
        c.esp = c.esp + 0x10u;  // 0049AC4C add esp, 0x10
        return Ret(c);  // 0049AC4F ret
    }
    c.edx = R32(0x8C6514u);  // 0049AC50 mov edx, [0x008C6514]
    c.edi = Pop(c);  // 0049AC56 pop edi
    c.esi = Pop(c);  // 0049AC57 pop esi
    c.ebp = Pop(c);  // 0049AC58 pop ebp
    W32(c.eax + 0xCu, c.edx);  // 0049AC59 mov [eax+0x0C], edx
    c.ebx = Pop(c);  // 0049AC5C pop ebx
    c.esp = c.esp + 0x10u;  // 0049AC5D add esp, 0x10
    return Ret(c);  // 0049AC60 ret
}

// BroLvl_oran_Level_Ctor (004B3950): the oran level object built: the shared level part (util_wad_Level_Ctor_PROLOGUE) and its own map (HashMap_Ctor_ORAN); calls util_wad_Level_Ctor_PROLOGUE, HashMap_Ctor_ORAN; an SEH frame
void BroLvl_oran_Level_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B3950 push 0xFFFFFFFF
    Push(c, 0x343326u);  // 004B3952 push 0x343326
    c.eax = R32(c.fs_base);  // 004B3957 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B395D push eax
    W32(c.fs_base, c.esp);  // 004B395E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B3965 sub esp, 0x08
    Push(c, c.esi);  // 004B3968 push esi
    c.esi = c.ecx;  // 004B3969 mov esi, ecx
    Push(c, c.edi);  // 004B396B push edi
    W32(c.esp + 0xCu, c.esi);  // 004B396C mov [esp+0x0C], esi
    CallAt(c, 0x00465BD0, 0x004B3975);  // 004B3970 call 0x00465BD0
    c.edi = 0u;  // 004B3975 xor edi, edi
    W32(c.esi, 0x7FCEB4u);  // 004B3977 mov dword ptr [esi], 0x7FCEB4
    W32(c.esp + 0x18u, c.edi);  // 004B397D mov [esp+0x18], edi
    W32(c.esi + 0x840u, c.edi);  // 004B3981 mov [esi+0x840], edi
    W32(c.esi + 0x844u, c.edi);  // 004B3987 mov [esi+0x844], edi
    W32(c.esi + 0x848u, c.edi);  // 004B398D mov [esi+0x848], edi
    W32(c.esi + 0x84Cu, c.edi);  // 004B3993 mov [esi+0x84C], edi
    W32(c.esi + 0x850u, c.edi);  // 004B3999 mov [esi+0x850], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004B399F mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x854u, uint8_t((c.eax & 0xFF)));  // 004B39A4 mov byte ptr [esi+0x854], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004B39AA mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x855u, uint8_t((c.ecx & 0xFF)));  // 004B39B0 mov byte ptr [esi+0x855], cl
    c.edx = R32(0x922EC0u);  // 004B39B6 mov edx, [0x00922EC0]
    c.eax = c.esp + 0xBu;  // 004B39BC lea eax, [esp+0x0B]
    Push(c, c.eax);  // 004B39C0 push eax
    c.ecx = c.esp + 0xFu;  // 004B39C1 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 004B39C5 push ecx
    W32(c.esi + 0x858u, c.edx);  // 004B39C6 mov [esi+0x858], edx
    c.ecx = c.esi + 0x860u;  // 004B39CC lea ecx, [esi+0x860]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 004B39D2 mov byte ptr [esp+0x20], 0x01
    W32(c.esi + 0x85Cu, c.edi);  // 004B39D7 mov [esi+0x85C], edi
    CallAt(c, 0x004B25A0, 0x004B39E2);  // 004B39DD call 0x004B25A0
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004B39E2 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x888u, uint8_t((c.edx & 0xFF)));  // 004B39E8 mov byte ptr [esi+0x888], dl
    W32(c.esi + 0x88Cu, c.edi);  // 004B39EE mov [esi+0x88C], edi
    c.eax = R32(0x922EC0u);  // 004B39F4 mov eax, [0x00922EC0]
    W32(c.esi + 0x890u, c.eax);  // 004B39F9 mov [esi+0x890], eax
    LoadSS(c, 0, R32(0x922EB8u));  // 004B39FF movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x894u, c.xmm[0].u[0]);  // 004B3A07 movss [esi+0x894], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004B3A0F movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x898u, c.xmm[0].u[0]);  // 004B3A17 movss [esi+0x898], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004B3A1F movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x89Cu, c.xmm[0].u[0]);  // 004B3A27 movss [esi+0x89C], xmm0
    W32(c.esi + 0x8A0u, c.edi);  // 004B3A2F mov [esi+0x8A0], edi
    W32(c.esi + 0x8A4u, c.edi);  // 004B3A35 mov [esi+0x8A4], edi
    W32(c.esi + 0x8A8u, c.edi);  // 004B3A3B mov [esi+0x8A8], edi
    c.ecx = R32(0x922EC0u);  // 004B3A41 mov ecx, [0x00922EC0]
    W32(c.esi + 0x8B0u, c.ecx);  // 004B3A47 mov [esi+0x8B0], ecx
    c.edx = R32(0x922EB4u);  // 004B3A4D mov edx, [0x00922EB4]
    W32(c.esi + 0x8B4u, c.edx);  // 004B3A53 mov [esi+0x8B4], edx
    c.eax = R32(0x922EC0u);  // 004B3A59 mov eax, [0x00922EC0]
    W32(c.esi + 0x8B8u, c.eax);  // 004B3A5E mov [esi+0x8B8], eax
    c.ecx = R32(0x922EC0u);  // 004B3A64 mov ecx, [0x00922EC0]
    W32(c.esi + 0x8BCu, c.ecx);  // 004B3A6A mov [esi+0x8BC], ecx
    W32(c.esi + 0x8C0u, c.edi);  // 004B3A70 mov [esi+0x8C0], edi
    c.edx = R32(0x922EC0u);  // 004B3A76 mov edx, [0x00922EC0]
    W32(c.esi + 0x8C4u, c.edx);  // 004B3A7C mov [esi+0x8C4], edx
    W32(c.esi + 0x8C8u, c.edi);  // 004B3A82 mov [esi+0x8C8], edi
    W32(c.esi + 0x8CCu, c.edi);  // 004B3A88 mov [esi+0x8CC], edi
    W32(c.esi + 0x8D0u, c.edi);  // 004B3A8E mov [esi+0x8D0], edi
    W32(c.esi + 0x8D8u, c.edi);  // 004B3A94 mov [esi+0x8D8], edi
    W32(c.esi + 0x8DCu, c.edi);  // 004B3A9A mov [esi+0x8DC], edi
    W32(c.esi + 0x8E0u, c.edi);  // 004B3AA0 mov [esi+0x8E0], edi
    W32(c.esi + 0x8E4u, c.edi);  // 004B3AA6 mov [esi+0x8E4], edi
    W32(c.esi + 0x8E8u, c.edi);  // 004B3AAC mov [esi+0x8E8], edi
    W32(c.esi + 0x8ECu, c.edi);  // 004B3AB2 mov [esi+0x8EC], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004B3AB8 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x8F0u, uint8_t((c.eax & 0xFF)));  // 004B3ABD mov byte ptr [esi+0x8F0], al
    W32(c.esi + 0x8F4u, c.edi);  // 004B3AC3 mov [esi+0x8F4], edi
    W32(c.esi + 0x8F8u, c.edi);  // 004B3AC9 mov [esi+0x8F8], edi
    W32(c.esi + 0x8FCu, c.edi);  // 004B3ACF mov [esi+0x8FC], edi
    c.ecx = R32(0x922EC0u);  // 004B3AD5 mov ecx, [0x00922EC0]
    W32(c.esi + 0x900u, c.ecx);  // 004B3ADB mov [esi+0x900], ecx
    W32(c.esi + 0x908u, c.edi);  // 004B3AE1 mov [esi+0x908], edi
    W32(c.esi + 0x90Cu, c.edi);  // 004B3AE7 mov [esi+0x90C], edi
    W32(c.esi + 0x910u, c.edi);  // 004B3AED mov [esi+0x910], edi
    LoadSS(c, 0, R32(0x922EB8u));  // 004B3AF3 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x914u, c.xmm[0].u[0]);  // 004B3AFB movss [esi+0x914], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004B3B03 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x918u, c.xmm[0].u[0]);  // 004B3B0B movss [esi+0x918], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004B3B13 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x91Cu, c.xmm[0].u[0]);  // 004B3B1B movss [esi+0x91C], xmm0
    c.edx = R32(0x922EC0u);  // 004B3B23 mov edx, [0x00922EC0]
    W32(c.esi + 0x920u, c.edx);  // 004B3B29 mov [esi+0x920], edx
    LoadSS(c, 0, R32(0x922EB8u));  // 004B3B2F movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x924u, c.xmm[0].u[0]);  // 004B3B37 movss [esi+0x924], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004B3B3F movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x928u, c.xmm[0].u[0]);  // 004B3B47 movss [esi+0x928], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004B3B4F movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x92Cu, c.xmm[0].u[0]);  // 004B3B57 movss [esi+0x92C], xmm0
    W32(c.esi + 0x930u, c.edi);  // 004B3B5F mov [esi+0x930], edi
    W32(c.esi + 0x934u, c.edi);  // 004B3B65 mov [esi+0x934], edi
    W32(c.esi + 0x938u, c.edi);  // 004B3B6B mov [esi+0x938], edi
    W32(c.esi + 0x93Cu, c.edi);  // 004B3B71 mov [esi+0x93C], edi
    W32(c.esi + 0x940u, c.edi);  // 004B3B77 mov [esi+0x940], edi
    W32(c.esi + 0x944u, c.edi);  // 004B3B7D mov [esi+0x944], edi
    W32(c.esi + 0x948u, c.edi);  // 004B3B83 mov [esi+0x948], edi
    W32(c.esi + 0x94Cu, c.edi);  // 004B3B89 mov [esi+0x94C], edi
    c.eax = R32(0x922EC0u);  // 004B3B8F mov eax, [0x00922EC0]
    W32(c.esi + 0x950u, c.eax);  // 004B3B94 mov [esi+0x950], eax
    c.ecx = R32(0x922EC0u);  // 004B3B9A mov ecx, [0x00922EC0]
    W32(c.esi + 0x958u, c.ecx);  // 004B3BA0 mov [esi+0x958], ecx
    c.edx = R32(0x922EC0u);  // 004B3BA6 mov edx, [0x00922EC0]
    W32(c.esi + 0x95Cu, c.edx);  // 004B3BAC mov [esi+0x95C], edx
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004B3BB2 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x960u, uint8_t((c.eax & 0xFF)));  // 004B3BB7 mov byte ptr [esi+0x960], al
    LoadSS(c, 0, R32(0x922EB8u));  // 004B3BBD movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x964u, c.xmm[0].u[0]);  // 004B3BC5 movss [esi+0x964], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004B3BCD movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x968u, c.xmm[0].u[0]);  // 004B3BD5 movss [esi+0x968], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004B3BDD movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x96Cu, c.xmm[0].u[0]);  // 004B3BE5 movss [esi+0x96C], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 004B3BED movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x970u, c.xmm[0].u[0]);  // 004B3BF5 movss [esi+0x970], xmm0
    W32(c.esi + 0x974u, c.edi);  // 004B3BFD mov [esi+0x974], edi
    W32(c.esi + 0x978u, c.edi);  // 004B3C03 mov [esi+0x978], edi
    W32(c.esi + 0x97Cu, c.edi);  // 004B3C09 mov [esi+0x97C], edi
    c.ecx = R32(0x922EC0u);  // 004B3C0F mov ecx, [0x00922EC0]
    W32(c.esi + 0x980u, c.ecx);  // 004B3C15 mov [esi+0x980], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004B3C1B mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x984u, uint8_t((c.edx & 0xFF)));  // 004B3C21 mov byte ptr [esi+0x984], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004B3C27 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x98Cu, uint8_t((c.eax & 0xFF)));  // 004B3C2C mov byte ptr [esi+0x98C], al
    c.ecx = R32(0x922EC0u);  // 004B3C32 mov ecx, [0x00922EC0]
    W32(c.esi + 0x990u, c.ecx);  // 004B3C38 mov [esi+0x990], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004B3C3E mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x994u, uint8_t((c.edx & 0xFF)));  // 004B3C44 mov byte ptr [esi+0x994], dl
    W32(c.esi + 0x998u, c.edi);  // 004B3C4A mov [esi+0x998], edi
    W32(c.esi + 0x99Cu, c.edi);  // 004B3C50 mov [esi+0x99C], edi
    W32(c.esi + 0x9A0u, c.edi);  // 004B3C56 mov [esi+0x9A0], edi
    W32(c.esi + 0x9A4u, c.edi);  // 004B3C5C mov [esi+0x9A4], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004B3C62 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x9A8u, uint8_t((c.eax & 0xFF)));  // 004B3C67 mov byte ptr [esi+0x9A8], al
    W32(c.esi + 0x9ACu, c.edi);  // 004B3C6D mov [esi+0x9AC], edi
    W32(c.esi + 0x9B0u, c.edi);  // 004B3C73 mov [esi+0x9B0], edi
    W32(c.esi + 0x9B4u, c.edi);  // 004B3C79 mov [esi+0x9B4], edi
    W32(c.esi + 0x9B8u, c.edi);  // 004B3C7F mov [esi+0x9B8], edi
    W32(c.esi + 0x9BCu, c.edi);  // 004B3C85 mov [esi+0x9BC], edi
    W32(c.esi + 0x9C0u, c.edi);  // 004B3C8B mov [esi+0x9C0], edi
    W32(c.esi + 0x9C4u, c.edi);  // 004B3C91 mov [esi+0x9C4], edi
    W32(c.esi + 0x9C8u, c.edi);  // 004B3C97 mov [esi+0x9C8], edi
    c.ecx = R32(0x922EC0u);  // 004B3C9D mov ecx, [0x00922EC0]
    W32(c.esi + 0x9CCu, c.ecx);  // 004B3CA3 mov [esi+0x9CC], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004B3CA9 mov dl, byte ptr [0x00922ED0]
    c.ecx = R32(c.esp + 0x10u);  // 004B3CAF mov ecx, [esp+0x10]
    W8(c.esi + 0x9D0u, uint8_t((c.edx & 0xFF)));  // 004B3CB3 mov byte ptr [esi+0x9D0], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004B3CB9 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x9D1u, uint8_t((c.eax & 0xFF)));  // 004B3CBE mov byte ptr [esi+0x9D1], al
    W32(c.esi + 0x9D4u, c.edi);  // 004B3CC4 mov [esi+0x9D4], edi
    W32(c.esi + 0x9D8u, c.edi);  // 004B3CCA mov [esi+0x9D8], edi
    W32(c.esi + 0x9DCu, c.edi);  // 004B3CD0 mov [esi+0x9DC], edi
    W32(c.esi + 0x9E0u, c.edi);  // 004B3CD6 mov [esi+0x9E0], edi
    W32(c.esi + 0x9E4u, c.edi);  // 004B3CDC mov [esi+0x9E4], edi
    c.edi = Pop(c);  // 004B3CE2 pop edi
    c.eax = c.esi;  // 004B3CE3 mov eax, esi
    c.esi = Pop(c);  // 004B3CE5 pop esi
    W32(c.fs_base, c.ecx);  // 004B3CE6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004B3CED add esp, 0x14
    return Ret(c);  // 004B3CF0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00467E20) { decomp::LevelScript_oran_AnimHandles_oran_halftrack_passenger2(ctx); }
DECOMP_FUNC(00468060) { decomp::LevelScript_oran_AnimHandles_oran_halftrack_passenger4(ctx); }
DECOMP_FUNC(0046AD40) { decomp::BroLvl_oran_GetFlakGuns(ctx); }
DECOMP_FUNC(0046CD00) { decomp::BroLvl_oran_SquadExitSpots(ctx); }
DECOMP_FUNC(00474B30) { decomp::BroLvl_oran_SpawnAxisFromArgs(ctx); }
DECOMP_FUNC(004753A0) { decomp::BroLvl_oran_SpawnFourField602384D4(ctx); }
DECOMP_FUNC(004759E0) { decomp::BroLvl_oran_Skip5Checkpoint(ctx); }
DECOMP_FUNC(0047A8E0) { decomp::BroLvl_oran_AxisSafeSpots(ctx); }
DECOMP_FUNC(0047C050) { decomp::BroLvl_oran_FollowCrashPath(ctx); }
DECOMP_FUNC(0047C1DD) { decomp::BroLvl_oran_FollowCrashPath_Nodes(ctx); }
DECOMP_FUNC(0047D850) { decomp::BroLvl_oran_StartRandomPairThreads(ctx); }
DECOMP_FUNC(00484570) { decomp::BroLvl_oran_Event2AxisGroup2(ctx); }
DECOMP_FUNC(00485F70) { decomp::BroLvl_oran_RemoveVehicleByName(ctx); }
DECOMP_FUNC(004882C0) { decomp::BroLvl_oran_Event6PlaneCrash(ctx); }
DECOMP_FUNC(00489F40) { decomp::BroLvl_oran_SpawnFriendlyFighters(ctx); }
DECOMP_FUNC(0048B280) { decomp::BroLvl_oran_PlaneFlybyGroup(ctx); }
DECOMP_FUNC(0048B2CD) { decomp::BroLvl_oran_PlaneFlybyGroup_Body(ctx); }
DECOMP_FUNC(0048E320) { decomp::BroLvl_oran_PlaneStrafeRun(ctx); }
DECOMP_FUNC(00490360) { decomp::BroLvl_oran_NameScriptVehicles(ctx); }
DECOMP_FUNC(0049A9C0) { decomp::BroLvl_oran_RegisterHalftrackGunnerAnims(ctx); }
DECOMP_FUNC(004B3950) { decomp::BroLvl_oran_Level_Ctor(ctx); }
