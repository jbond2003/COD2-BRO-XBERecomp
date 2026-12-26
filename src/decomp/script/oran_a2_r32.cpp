// script / ORAN mission section, agent 2 round 32: oran level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// LevelScript_oran_AnimHandles_generic_human (00468620): no calls: works on its arguments and the words they point to
void LevelScript_oran_AnimHandles_generic_human(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.ecx <= 0x6FAAD04Au) {  // 00468626 jnbe 0x00468FC7
        if (c.ecx != 0x6FAAD04Au) {  // 0046862C jz 0x00468FAC
            if (c.ecx <= 0x2DC3AE4Bu) {  // 00468638 jnbe 0x00468B1F
                if (c.ecx != 0x2DC3AE4Bu) {  // 0046863E jz 0x00468B04
                    if (c.ecx <= 0x19C9F2DFu) {  // 0046864A jnbe 0x004688D1
                        if (c.ecx != 0x19C9F2DFu) {  // 00468650 jz 0x004688B6
                            if (c.ecx <= 0xEE3B8E4u) {  // 0046865C jnbe 0x004687B3
                                if (c.ecx != 0xEE3B8E4u) {  // 00468662 jz 0x00468798
                                    if (c.ecx <= 0xE70D383u) {  // 0046866E jnbe 0x0046872B
                                        if (c.ecx != 0xE70D383u) {  // 00468674 jz 0x00468710
                                            if (c.ecx <= 0x44FF5EAu) {  // 00468680 jnbe 0x004686E9
                                                if (c.ecx != 0x44FF5EAu) {  // 00468682 jz 0x004686CE
                                                    if (c.ecx != 0x2A170Au) {  // 0046868A jz 0x004686B3
                                                        if (c.ecx != 0x1D5F0BEu) goto loc_004698C5;  // 00468692 jnz 0x004698C5
                                                        if (c.eax != 0) {  // 0046869A jz 0x004686AA
                                                            c.ecx = R32(0x8C6538u);  // 0046869C mov ecx, [0x008C6538]
                                                            W32(c.eax, c.ecx);  // 004686A2 mov [eax], ecx
                                                            c.eax = R32(0x8C6538u);  // 004686A4 mov eax, [0x008C6538]
                                                            return Ret(c);  // 004686A9 ret
                                                        }
                                                        W32(0x8C6538u, c.edx);  // 004686AA mov [0x008C6538], edx
                                                        c.eax = c.edx;  // 004686B0 mov eax, edx
                                                        return Ret(c);  // 004686B2 ret
                                                    }
                                                    if (c.eax != 0) {  // 004686B5 jz 0x004686C5
                                                        c.edx = R32(0x8C6520u);  // 004686B7 mov edx, [0x008C6520]
                                                        W32(c.eax, c.edx);  // 004686BD mov [eax], edx
                                                        c.eax = R32(0x8C6520u);  // 004686BF mov eax, [0x008C6520]
                                                        return Ret(c);  // 004686C4 ret
                                                    }
                                                    W32(0x8C6520u, c.edx);  // 004686C5 mov [0x008C6520], edx
                                                    c.eax = c.edx;  // 004686CB mov eax, edx
                                                    return Ret(c);  // 004686CD ret
                                                }
                                                if (c.eax != 0) {  // 004686D0 jz 0x004686E0
                                                    c.ecx = R32(0x8C6634u);  // 004686D2 mov ecx, [0x008C6634]
                                                    W32(c.eax, c.ecx);  // 004686D8 mov [eax], ecx
                                                    c.eax = R32(0x8C6634u);  // 004686DA mov eax, [0x008C6634]
                                                    return Ret(c);  // 004686DF ret
                                                }
                                                W32(0x8C6634u, c.edx);  // 004686E0 mov [0x008C6634], edx
                                                c.eax = c.edx;  // 004686E6 mov eax, edx
                                                return Ret(c);  // 004686E8 ret
                                            }
                                            if (c.ecx != 0x75EB9D4u) goto loc_004698C5;  // 004686EF jnz 0x004698C5
                                            if (c.eax != 0) {  // 004686F7 jz 0x00468707
                                                c.edx = R32(0x8C6AE4u);  // 004686F9 mov edx, [0x008C6AE4]
                                                W32(c.eax, c.edx);  // 004686FF mov [eax], edx
                                                c.eax = R32(0x8C6AE4u);  // 00468701 mov eax, [0x008C6AE4]
                                                return Ret(c);  // 00468706 ret
                                            }
                                            W32(0x8C6AE4u, c.edx);  // 00468707 mov [0x008C6AE4], edx
                                            c.eax = c.edx;  // 0046870D mov eax, edx
                                            return Ret(c);  // 0046870F ret
                                        }
                                        if (c.eax != 0) {  // 00468712 jz 0x00468722
                                            c.ecx = R32(0x8C69C4u);  // 00468714 mov ecx, [0x008C69C4]
                                            W32(c.eax, c.ecx);  // 0046871A mov [eax], ecx
                                            c.eax = R32(0x8C69C4u);  // 0046871C mov eax, [0x008C69C4]
                                            return Ret(c);  // 00468721 ret
                                        }
                                        W32(0x8C69C4u, c.edx);  // 00468722 mov [0x008C69C4], edx
                                        c.eax = c.edx;  // 00468728 mov eax, edx
                                        return Ret(c);  // 0046872A ret
                                    }
                                    if (c.ecx != 0xEE358E4u) {  // 00468731 jz 0x0046877D
                                        if (c.ecx != 0xEE378E4u) {  // 00468739 jz 0x00468762
                                            if (c.ecx != 0xEE398E4u) goto loc_004698C5;  // 00468741 jnz 0x004698C5
                                            if (c.eax != 0) {  // 00468749 jz 0x00468759
                                                c.edx = R32(0x8C66C4u);  // 0046874B mov edx, [0x008C66C4]
                                                W32(c.eax, c.edx);  // 00468751 mov [eax], edx
                                                c.eax = R32(0x8C66C4u);  // 00468753 mov eax, [0x008C66C4]
                                                return Ret(c);  // 00468758 ret
                                            }
                                            W32(0x8C66C4u, c.edx);  // 00468759 mov [0x008C66C4], edx
                                            c.eax = c.edx;  // 0046875F mov eax, edx
                                            return Ret(c);  // 00468761 ret
                                        }
                                        if (c.eax != 0) {  // 00468764 jz 0x00468774
                                            c.ecx = R32(0x8C68E0u);  // 00468766 mov ecx, [0x008C68E0]
                                            W32(c.eax, c.ecx);  // 0046876C mov [eax], ecx
                                            c.eax = R32(0x8C68E0u);  // 0046876E mov eax, [0x008C68E0]
                                            return Ret(c);  // 00468773 ret
                                        }
                                        W32(0x8C68E0u, c.edx);  // 00468774 mov [0x008C68E0], edx
                                        c.eax = c.edx;  // 0046877A mov eax, edx
                                        return Ret(c);  // 0046877C ret
                                    }
                                    if (c.eax != 0) {  // 0046877F jz 0x0046878F
                                        c.edx = R32(0x8C682Cu);  // 00468781 mov edx, [0x008C682C]
                                        W32(c.eax, c.edx);  // 00468787 mov [eax], edx
                                        c.eax = R32(0x8C682Cu);  // 00468789 mov eax, [0x008C682C]
                                        return Ret(c);  // 0046878E ret
                                    }
                                    W32(0x8C682Cu, c.edx);  // 0046878F mov [0x008C682C], edx
                                    c.eax = c.edx;  // 00468795 mov eax, edx
                                    return Ret(c);  // 00468797 ret
                                }
                                if (c.eax != 0) {  // 0046879A jz 0x004687AA
                                    c.ecx = R32(0x8C6778u);  // 0046879C mov ecx, [0x008C6778]
                                    W32(c.eax, c.ecx);  // 004687A2 mov [eax], ecx
                                    c.eax = R32(0x8C6778u);  // 004687A4 mov eax, [0x008C6778]
                                    return Ret(c);  // 004687A9 ret
                                }
                                W32(0x8C6778u, c.edx);  // 004687AA mov [0x008C6778], edx
                                c.eax = c.edx;  // 004687B0 mov eax, edx
                                return Ret(c);  // 004687B2 ret
                            }
                            if (c.ecx <= 0x1457B1C8u) {  // 004687B9 jnbe 0x00468849
                                if (c.ecx != 0x1457B1C8u) {  // 004687BF jz 0x0046882E
                                    if (c.ecx != 0xEE3F8E4u) {  // 004687C7 jz 0x00468813
                                        if (c.ecx != 0xFAAD04Au) {  // 004687CF jz 0x004687F8
                                            if (c.ecx != 0x11466966u) goto loc_004698C5;  // 004687D7 jnz 0x004698C5
                                            if (c.eax != 0) {  // 004687DF jz 0x004687EF
                                                c.edx = R32(0x8C6568u);  // 004687E1 mov edx, [0x008C6568]
                                                W32(c.eax, c.edx);  // 004687E7 mov [eax], edx
                                                c.eax = R32(0x8C6568u);  // 004687E9 mov eax, [0x008C6568]
                                                return Ret(c);  // 004687EE ret
                                            }
                                            W32(0x8C6568u, c.edx);  // 004687EF mov [0x008C6568], edx
                                            c.eax = c.edx;  // 004687F5 mov eax, edx
                                            return Ret(c);  // 004687F7 ret
                                        }
                                        if (c.eax != 0) {  // 004687FA jz 0x0046880A
                                            c.ecx = R32(0x8C66F4u);  // 004687FC mov ecx, [0x008C66F4]
                                            W32(c.eax, c.ecx);  // 00468802 mov [eax], ecx
                                            c.eax = R32(0x8C66F4u);  // 00468804 mov eax, [0x008C66F4]
                                            return Ret(c);  // 00468809 ret
                                        }
                                        W32(0x8C66F4u, c.edx);  // 0046880A mov [0x008C66F4], edx
                                        c.eax = c.edx;  // 00468810 mov eax, edx
                                        return Ret(c);  // 00468812 ret
                                    }
                                    if (c.eax != 0) {  // 00468815 jz 0x00468825
                                        c.edx = R32(0x8C6610u);  // 00468817 mov edx, [0x008C6610]
                                        W32(c.eax, c.edx);  // 0046881D mov [eax], edx
                                        c.eax = R32(0x8C6610u);  // 0046881F mov eax, [0x008C6610]
                                        return Ret(c);  // 00468824 ret
                                    }
                                    W32(0x8C6610u, c.edx);  // 00468825 mov [0x008C6610], edx
                                    c.eax = c.edx;  // 0046882B mov eax, edx
                                    return Ret(c);  // 0046882D ret
                                }
                                if (c.eax != 0) {  // 00468830 jz 0x00468840
                                    c.ecx = R32(0x8C69DCu);  // 00468832 mov ecx, [0x008C69DC]
                                    W32(c.eax, c.ecx);  // 00468838 mov [eax], ecx
                                    c.eax = R32(0x8C69DCu);  // 0046883A mov eax, [0x008C69DC]
                                    return Ret(c);  // 0046883F ret
                                }
                                W32(0x8C69DCu, c.edx);  // 00468840 mov [0x008C69DC], edx
                                c.eax = c.edx;  // 00468846 mov eax, edx
                                return Ret(c);  // 00468848 ret
                            }
                            if (c.ecx != 0x18110BACu) {  // 0046884F jz 0x0046889B
                                if (c.ecx != 0x19B93D59u) {  // 00468857 jz 0x00468880
                                    if (c.ecx != 0x19C9F2C1u) goto loc_004698C5;  // 0046885F jnz 0x004698C5
                                    if (c.eax != 0) {  // 00468867 jz 0x00468877
                                        c.edx = R32(0x8C67D8u);  // 00468869 mov edx, [0x008C67D8]
                                        W32(c.eax, c.edx);  // 0046886F mov [eax], edx
                                        c.eax = R32(0x8C67D8u);  // 00468871 mov eax, [0x008C67D8]
                                        return Ret(c);  // 00468876 ret
                                    }
                                    W32(0x8C67D8u, c.edx);  // 00468877 mov [0x008C67D8], edx
                                    c.eax = c.edx;  // 0046887D mov eax, edx
                                    return Ret(c);  // 0046887F ret
                                }
                                if (c.eax != 0) {  // 00468882 jz 0x00468892
                                    c.ecx = R32(0x8C67C0u);  // 00468884 mov ecx, [0x008C67C0]
                                    W32(c.eax, c.ecx);  // 0046888A mov [eax], ecx
                                    c.eax = R32(0x8C67C0u);  // 0046888C mov eax, [0x008C67C0]
                                    return Ret(c);  // 00468891 ret
                                }
                                W32(0x8C67C0u, c.edx);  // 00468892 mov [0x008C67C0], edx
                                c.eax = c.edx;  // 00468898 mov eax, edx
                                return Ret(c);  // 0046889A ret
                            }
                            if (c.eax != 0) {  // 0046889D jz 0x004688AD
                                c.edx = R32(0x8C6784u);  // 0046889F mov edx, [0x008C6784]
                                W32(c.eax, c.edx);  // 004688A5 mov [eax], edx
                                c.eax = R32(0x8C6784u);  // 004688A7 mov eax, [0x008C6784]
                                return Ret(c);  // 004688AC ret
                            }
                            W32(0x8C6784u, c.edx);  // 004688AD mov [0x008C6784], edx
                            c.eax = c.edx;  // 004688B3 mov eax, edx
                            return Ret(c);  // 004688B5 ret
                        }
                        if (c.eax != 0) {  // 004688B8 jz 0x004688C8
                            c.ecx = R32(0x8C67FCu);  // 004688BA mov ecx, [0x008C67FC]
                            W32(c.eax, c.ecx);  // 004688C0 mov [eax], ecx
                            c.eax = R32(0x8C67FCu);  // 004688C2 mov eax, [0x008C67FC]
                            return Ret(c);  // 004688C7 ret
                        }
                        W32(0x8C67FCu, c.edx);  // 004688C8 mov [0x008C67FC], edx
                        c.eax = c.edx;  // 004688CE mov eax, edx
                        return Ret(c);  // 004688D0 ret
                    }
                    if (c.ecx <= 0x27CB0929u) {  // 004688D7 jnbe 0x00468A01
                        if (c.ecx != 0x27CB0929u) {  // 004688DD jz 0x004689E6
                            if (c.ecx <= 0x2335546Bu) {  // 004688E9 jnbe 0x00468979
                                if (c.ecx != 0x2335546Bu) {  // 004688EF jz 0x0046895E
                                    if (c.ecx != 0x1F56376Fu) {  // 004688F7 jz 0x00468943
                                        if (c.ecx != 0x1FAAD04Au) {  // 004688FF jz 0x00468928
                                            if (c.ecx != 0x20326153u) goto loc_004698C5;  // 00468907 jnz 0x004698C5
                                            if (c.eax != 0) {  // 0046890F jz 0x0046891F
                                                c.edx = R32(0x8C6AC0u);  // 00468911 mov edx, [0x008C6AC0]
                                                W32(c.eax, c.edx);  // 00468917 mov [eax], edx
                                                c.eax = R32(0x8C6AC0u);  // 00468919 mov eax, [0x008C6AC0]
                                                return Ret(c);  // 0046891E ret
                                            }
                                            W32(0x8C6AC0u, c.edx);  // 0046891F mov [0x008C6AC0], edx
                                            c.eax = c.edx;  // 00468925 mov eax, edx
                                            return Ret(c);  // 00468927 ret
                                        }
                                        if (c.eax != 0) {  // 0046892A jz 0x0046893A
                                            c.ecx = R32(0x8C67A8u);  // 0046892C mov ecx, [0x008C67A8]
                                            W32(c.eax, c.ecx);  // 00468932 mov [eax], ecx
                                            c.eax = R32(0x8C67A8u);  // 00468934 mov eax, [0x008C67A8]
                                            return Ret(c);  // 00468939 ret
                                        }
                                        W32(0x8C67A8u, c.edx);  // 0046893A mov [0x008C67A8], edx
                                        c.eax = c.edx;  // 00468940 mov eax, edx
                                        return Ret(c);  // 00468942 ret
                                    }
                                    if (c.eax != 0) {  // 00468945 jz 0x00468955
                                        c.edx = R32(0x8C6994u);  // 00468947 mov edx, [0x008C6994]
                                        W32(c.eax, c.edx);  // 0046894D mov [eax], edx
                                        c.eax = R32(0x8C6994u);  // 0046894F mov eax, [0x008C6994]
                                        return Ret(c);  // 00468954 ret
                                    }
                                    W32(0x8C6994u, c.edx);  // 00468955 mov [0x008C6994], edx
                                    c.eax = c.edx;  // 0046895B mov eax, edx
                                    return Ret(c);  // 0046895D ret
                                }
                                if (c.eax != 0) {  // 00468960 jz 0x00468970
                                    c.ecx = R32(0x8C6A84u);  // 00468962 mov ecx, [0x008C6A84]
                                    W32(c.eax, c.ecx);  // 00468968 mov [eax], ecx
                                    c.eax = R32(0x8C6A84u);  // 0046896A mov eax, [0x008C6A84]
                                    return Ret(c);  // 0046896F ret
                                }
                                W32(0x8C6A84u, c.edx);  // 00468970 mov [0x008C6A84], edx
                                c.eax = c.edx;  // 00468976 mov eax, edx
                                return Ret(c);  // 00468978 ret
                            }
                            if (c.ecx != 0x2339924Fu) {  // 0046897F jz 0x004689CB
                                if (c.ecx != 0x244FF5EAu) {  // 00468987 jz 0x004689B0
                                    if (c.ecx != 0x27CB0829u) goto loc_004698C5;  // 0046898F jnz 0x004698C5
                                    if (c.eax != 0) {  // 00468997 jz 0x004689A7
                                        c.edx = R32(0x8C6730u);  // 00468999 mov edx, [0x008C6730]
                                        W32(c.eax, c.edx);  // 0046899F mov [eax], edx
                                        c.eax = R32(0x8C6730u);  // 004689A1 mov eax, [0x008C6730]
                                        return Ret(c);  // 004689A6 ret
                                    }
                                    W32(0x8C6730u, c.edx);  // 004689A7 mov [0x008C6730], edx
                                    c.eax = c.edx;  // 004689AD mov eax, edx
                                    return Ret(c);  // 004689AF ret
                                }
                                if (c.eax != 0) {  // 004689B2 jz 0x004689C2
                                    c.ecx = R32(0x8C679Cu);  // 004689B4 mov ecx, [0x008C679C]
                                    W32(c.eax, c.ecx);  // 004689BA mov [eax], ecx
                                    c.eax = R32(0x8C679Cu);  // 004689BC mov eax, [0x008C679C]
                                    return Ret(c);  // 004689C1 ret
                                }
                                W32(0x8C679Cu, c.edx);  // 004689C2 mov [0x008C679C], edx
                                c.eax = c.edx;  // 004689C8 mov eax, edx
                                return Ret(c);  // 004689CA ret
                            }
                            if (c.eax != 0) {  // 004689CD jz 0x004689DD
                                c.edx = R32(0x8C6A24u);  // 004689CF mov edx, [0x008C6A24]
                                W32(c.eax, c.edx);  // 004689D5 mov [eax], edx
                                c.eax = R32(0x8C6A24u);  // 004689D7 mov eax, [0x008C6A24]
                                return Ret(c);  // 004689DC ret
                            }
                            W32(0x8C6A24u, c.edx);  // 004689DD mov [0x008C6A24], edx
                            c.eax = c.edx;  // 004689E3 mov eax, edx
                            return Ret(c);  // 004689E5 ret
                        }
                        if (c.eax != 0) {  // 004689E8 jz 0x004689F8
                            c.ecx = R32(0x8C67E4u);  // 004689EA mov ecx, [0x008C67E4]
                            W32(c.eax, c.ecx);  // 004689F0 mov [eax], ecx
                            c.eax = R32(0x8C67E4u);  // 004689F2 mov eax, [0x008C67E4]
                            return Ret(c);  // 004689F7 ret
                        }
                        W32(0x8C67E4u, c.edx);  // 004689F8 mov [0x008C67E4], edx
                        c.eax = c.edx;  // 004689FE mov eax, edx
                        return Ret(c);  // 00468A00 ret
                    }
                    if (c.ecx <= 0x27CB7129u) {  // 00468A07 jnbe 0x00468A97
                        if (c.ecx != 0x27CB7129u) {  // 00468A0D jz 0x00468A7C
                            if (c.ecx != 0x27CB0B29u) {  // 00468A15 jz 0x00468A61
                                if (c.ecx != 0x27CB0F29u) {  // 00468A1D jz 0x00468A46
                                    if (c.ecx != 0x27CB7029u) goto loc_004698C5;  // 00468A25 jnz 0x004698C5
                                    if (c.eax != 0) {  // 00468A2D jz 0x00468A3D
                                        c.edx = R32(0x8C6754u);  // 00468A2F mov edx, [0x008C6754]
                                        W32(c.eax, c.edx);  // 00468A35 mov [eax], edx
                                        c.eax = R32(0x8C6754u);  // 00468A37 mov eax, [0x008C6754]
                                        return Ret(c);  // 00468A3C ret
                                    }
                                    W32(0x8C6754u, c.edx);  // 00468A3D mov [0x008C6754], edx
                                    c.eax = c.edx;  // 00468A43 mov eax, edx
                                    return Ret(c);  // 00468A45 ret
                                }
                                if (c.eax != 0) {  // 00468A48 jz 0x00468A58
                                    c.ecx = R32(0x8C694Cu);  // 00468A4A mov ecx, [0x008C694C]
                                    W32(c.eax, c.ecx);  // 00468A50 mov [eax], ecx
                                    c.eax = R32(0x8C694Cu);  // 00468A52 mov eax, [0x008C694C]
                                    return Ret(c);  // 00468A57 ret
                                }
                                W32(0x8C694Cu, c.edx);  // 00468A58 mov [0x008C694C], edx
                                c.eax = c.edx;  // 00468A5E mov eax, edx
                                return Ret(c);  // 00468A60 ret
                            }
                            if (c.eax != 0) {  // 00468A63 jz 0x00468A73
                                c.edx = R32(0x8C667Cu);  // 00468A65 mov edx, [0x008C667C]
                                W32(c.eax, c.edx);  // 00468A6B mov [eax], edx
                                c.eax = R32(0x8C667Cu);  // 00468A6D mov eax, [0x008C667C]
                                return Ret(c);  // 00468A72 ret
                            }
                            W32(0x8C667Cu, c.edx);  // 00468A73 mov [0x008C667C], edx
                            c.eax = c.edx;  // 00468A79 mov eax, edx
                            return Ret(c);  // 00468A7B ret
                        }
                        if (c.eax != 0) {  // 00468A7E jz 0x00468A8E
                            c.ecx = R32(0x8C6808u);  // 00468A80 mov ecx, [0x008C6808]
                            W32(c.eax, c.ecx);  // 00468A86 mov [eax], ecx
                            c.eax = R32(0x8C6808u);  // 00468A88 mov eax, [0x008C6808]
                            return Ret(c);  // 00468A8D ret
                        }
                        W32(0x8C6808u, c.edx);  // 00468A8E mov [0x008C6808], edx
                        c.eax = c.edx;  // 00468A94 mov eax, edx
                        return Ret(c);  // 00468A96 ret
                    }
                    if (c.ecx != 0x27CB7329u) {  // 00468A9D jz 0x00468AE9
                        if (c.ecx != 0x27CB7729u) {  // 00468AA5 jz 0x00468ACE
                            if (c.ecx != 0x2C23AE4Bu) goto loc_004698C5;  // 00468AAD jnz 0x004698C5
                            if (c.eax != 0) {  // 00468AB5 jz 0x00468AC5
                                c.edx = R32(0x8C68A4u);  // 00468AB7 mov edx, [0x008C68A4]
                                W32(c.eax, c.edx);  // 00468ABD mov [eax], edx
                                c.eax = R32(0x8C68A4u);  // 00468ABF mov eax, [0x008C68A4]
                                return Ret(c);  // 00468AC4 ret
                            }
                            W32(0x8C68A4u, c.edx);  // 00468AC5 mov [0x008C68A4], edx
                            c.eax = c.edx;  // 00468ACB mov eax, edx
                            return Ret(c);  // 00468ACD ret
                        }
                        if (c.eax != 0) {  // 00468AD0 jz 0x00468AE0
                            c.ecx = R32(0x8C6970u);  // 00468AD2 mov ecx, [0x008C6970]
                            W32(c.eax, c.ecx);  // 00468AD8 mov [eax], ecx
                            c.eax = R32(0x8C6970u);  // 00468ADA mov eax, [0x008C6970]
                            return Ret(c);  // 00468ADF ret
                        }
                        W32(0x8C6970u, c.edx);  // 00468AE0 mov [0x008C6970], edx
                        c.eax = c.edx;  // 00468AE6 mov eax, edx
                        return Ret(c);  // 00468AE8 ret
                    }
                    if (c.eax != 0) {  // 00468AEB jz 0x00468AFB
                        c.edx = R32(0x8C66A0u);  // 00468AED mov edx, [0x008C66A0]
                        W32(c.eax, c.edx);  // 00468AF3 mov [eax], edx
                        c.eax = R32(0x8C66A0u);  // 00468AF5 mov eax, [0x008C66A0]
                        return Ret(c);  // 00468AFA ret
                    }
                    W32(0x8C66A0u, c.edx);  // 00468AFB mov [0x008C66A0], edx
                    c.eax = c.edx;  // 00468B01 mov eax, edx
                    return Ret(c);  // 00468B03 ret
                }
                if (c.eax != 0) {  // 00468B06 jz 0x00468B16
                    c.ecx = R32(0x8C68C8u);  // 00468B08 mov ecx, [0x008C68C8]
                    W32(c.eax, c.ecx);  // 00468B0E mov [eax], ecx
                    c.eax = R32(0x8C68C8u);  // 00468B10 mov eax, [0x008C68C8]
                    return Ret(c);  // 00468B15 ret
                }
                W32(0x8C68C8u, c.edx);  // 00468B16 mov [0x008C68C8], edx
                c.eax = c.edx;  // 00468B1C mov eax, edx
                return Ret(c);  // 00468B1E ret
            }
            if (c.ecx <= 0x58110BACu) {  // 00468B25 jnbe 0x00468D7C
                if (c.ecx != 0x58110BACu) {  // 00468B2B jz 0x00468D61
                    if (c.ecx <= 0x4B3810C9u) {  // 00468B37 jnbe 0x00468C61
                        if (c.ecx != 0x4B3810C9u) {  // 00468B3D jz 0x00468C46
                            if (c.ecx <= 0x3FAAD04Au) {  // 00468B49 jnbe 0x00468BD9
                                if (c.ecx != 0x3FAAD04Au) {  // 00468B4F jz 0x00468BBE
                                    if (c.ecx != 0x344FF5EAu) {  // 00468B57 jz 0x00468BA3
                                        if (c.ecx != 0x3B581034u) {  // 00468B5F jz 0x00468B88
                                            if (c.ecx != 0x3F77A86Bu) goto loc_004698C5;  // 00468B67 jnz 0x004698C5
                                            if (c.eax != 0) {  // 00468B6F jz 0x00468B7F
                                                c.edx = R32(0x8C6A78u);  // 00468B71 mov edx, [0x008C6A78]
                                                W32(c.eax, c.edx);  // 00468B77 mov [eax], edx
                                                c.eax = R32(0x8C6A78u);  // 00468B79 mov eax, [0x008C6A78]
                                                return Ret(c);  // 00468B7E ret
                                            }
                                            W32(0x8C6A78u, c.edx);  // 00468B7F mov [0x008C6A78], edx
                                            c.eax = c.edx;  // 00468B85 mov eax, edx
                                            return Ret(c);  // 00468B87 ret
                                        }
                                        if (c.eax != 0) {  // 00468B8A jz 0x00468B9A
                                            c.ecx = R32(0x8C6544u);  // 00468B8C mov ecx, [0x008C6544]
                                            W32(c.eax, c.ecx);  // 00468B92 mov [eax], ecx
                                            c.eax = R32(0x8C6544u);  // 00468B94 mov eax, [0x008C6544]
                                            return Ret(c);  // 00468B99 ret
                                        }
                                        W32(0x8C6544u, c.edx);  // 00468B9A mov [0x008C6544], edx
                                        c.eax = c.edx;  // 00468BA0 mov eax, edx
                                        return Ret(c);  // 00468BA2 ret
                                    }
                                    if (c.eax != 0) {  // 00468BA5 jz 0x00468BB5
                                        c.edx = R32(0x8C66E8u);  // 00468BA7 mov edx, [0x008C66E8]
                                        W32(c.eax, c.edx);  // 00468BAD mov [eax], edx
                                        c.eax = R32(0x8C66E8u);  // 00468BAF mov eax, [0x008C66E8]
                                        return Ret(c);  // 00468BB4 ret
                                    }
                                    W32(0x8C66E8u, c.edx);  // 00468BB5 mov [0x008C66E8], edx
                                    c.eax = c.edx;  // 00468BBB mov eax, edx
                                    return Ret(c);  // 00468BBD ret
                                }
                                if (c.eax != 0) {  // 00468BC0 jz 0x00468BD0
                                    c.ecx = R32(0x8C6640u);  // 00468BC2 mov ecx, [0x008C6640]
                                    W32(c.eax, c.ecx);  // 00468BC8 mov [eax], ecx
                                    c.eax = R32(0x8C6640u);  // 00468BCA mov eax, [0x008C6640]
                                    return Ret(c);  // 00468BCF ret
                                }
                                W32(0x8C6640u, c.edx);  // 00468BD0 mov [0x008C6640], edx
                                c.eax = c.edx;  // 00468BD6 mov eax, edx
                                return Ret(c);  // 00468BD8 ret
                            }
                            if (c.ecx != 0x444FF5EAu) {  // 00468BDF jz 0x00468C2B
                                if (c.ecx != 0x48873823u) {  // 00468BE7 jz 0x00468C10
                                    if (c.ecx != 0x492CF632u) goto loc_004698C5;  // 00468BEF jnz 0x004698C5
                                    if (c.eax != 0) {  // 00468BF7 jz 0x00468C07
                                        c.edx = R32(0x8C6ACCu);  // 00468BF9 mov edx, [0x008C6ACC]
                                        W32(c.eax, c.edx);  // 00468BFF mov [eax], edx
                                        c.eax = R32(0x8C6ACCu);  // 00468C01 mov eax, [0x008C6ACC]
                                        return Ret(c);  // 00468C06 ret
                                    }
                                    W32(0x8C6ACCu, c.edx);  // 00468C07 mov [0x008C6ACC], edx
                                    c.eax = c.edx;  // 00468C0D mov eax, edx
                                    return Ret(c);  // 00468C0F ret
                                }
                                if (c.eax != 0) {  // 00468C12 jz 0x00468C22
                                    c.ecx = R32(0x8C6574u);  // 00468C14 mov ecx, [0x008C6574]
                                    W32(c.eax, c.ecx);  // 00468C1A mov [eax], ecx
                                    c.eax = R32(0x8C6574u);  // 00468C1C mov eax, [0x008C6574]
                                    return Ret(c);  // 00468C21 ret
                                }
                                W32(0x8C6574u, c.edx);  // 00468C22 mov [0x008C6574], edx
                                c.eax = c.edx;  // 00468C28 mov eax, edx
                                return Ret(c);  // 00468C2A ret
                            }
                            if (c.eax != 0) {  // 00468C2D jz 0x00468C3D
                                c.edx = R32(0x8C6904u);  // 00468C2F mov edx, [0x008C6904]
                                W32(c.eax, c.edx);  // 00468C35 mov [eax], edx
                                c.eax = R32(0x8C6904u);  // 00468C37 mov eax, [0x008C6904]
                                return Ret(c);  // 00468C3C ret
                            }
                            W32(0x8C6904u, c.edx);  // 00468C3D mov [0x008C6904], edx
                            c.eax = c.edx;  // 00468C43 mov eax, edx
                            return Ret(c);  // 00468C45 ret
                        }
                        if (c.eax != 0) {  // 00468C48 jz 0x00468C58
                            c.ecx = R32(0x8C6AFCu);  // 00468C4A mov ecx, [0x008C6AFC]
                            W32(c.eax, c.ecx);  // 00468C50 mov [eax], ecx
                            c.eax = R32(0x8C6AFCu);  // 00468C52 mov eax, [0x008C6AFC]
                            return Ret(c);  // 00468C57 ret
                        }
                        W32(0x8C6AFCu, c.edx);  // 00468C58 mov [0x008C6AFC], edx
                        c.eax = c.edx;  // 00468C5E mov eax, edx
                        return Ret(c);  // 00468C60 ret
                    }
                    if (c.ecx <= 0x505BD938u) {  // 00468C67 jnbe 0x00468CF4
                        if (c.ecx != 0x505BD938u) {  // 00468C6D jz 0x00468CD9
                            ua = c.ecx; ub = 0x4F522559u;
                            c.ecx = c.ecx - 0x4F522559u;  // 00468C6F sub ecx, 0x4F522559
                            if (ua != ub) {  // 00468C75 jz 0x00468CBE
                                ua = c.ecx; ub = 0xD8F147u;
                                c.ecx = c.ecx - 0xD8F147u;  // 00468C77 sub ecx, 0xD8F147
                                if (ua != ub) {  // 00468C7D jz 0x00468CA3
                                    ua = c.ecx; ub = 0x1Eu;
                                    c.ecx = c.ecx - 0x1Eu;  // 00468C7F sub ecx, 0x1E
                                    if (ua != ub) goto loc_004698C5;  // 00468C82 jnz 0x004698C5
                                    if (c.eax != 0) {  // 00468C8A jz 0x00468C9A
                                        c.edx = R32(0x8C65D4u);  // 00468C8C mov edx, [0x008C65D4]
                                        W32(c.eax, c.edx);  // 00468C92 mov [eax], edx
                                        c.eax = R32(0x8C65D4u);  // 00468C94 mov eax, [0x008C65D4]
                                        return Ret(c);  // 00468C99 ret
                                    }
                                    W32(0x8C65D4u, c.edx);  // 00468C9A mov [0x008C65D4], edx
                                    c.eax = c.edx;  // 00468CA0 mov eax, edx
                                    return Ret(c);  // 00468CA2 ret
                                }
                                if (c.eax != 0) {  // 00468CA5 jz 0x00468CB5
                                    c.ecx = R32(0x8C65B0u);  // 00468CA7 mov ecx, [0x008C65B0]
                                    W32(c.eax, c.ecx);  // 00468CAD mov [eax], ecx
                                    c.eax = R32(0x8C65B0u);  // 00468CAF mov eax, [0x008C65B0]
                                    return Ret(c);  // 00468CB4 ret
                                }
                                W32(0x8C65B0u, c.edx);  // 00468CB5 mov [0x008C65B0], edx
                                c.eax = c.edx;  // 00468CBB mov eax, edx
                                return Ret(c);  // 00468CBD ret
                            }
                            if (c.eax != 0) {  // 00468CC0 jz 0x00468CD0
                                c.edx = R32(0x8C6A6Cu);  // 00468CC2 mov edx, [0x008C6A6C]
                                W32(c.eax, c.edx);  // 00468CC8 mov [eax], edx
                                c.eax = R32(0x8C6A6Cu);  // 00468CCA mov eax, [0x008C6A6C]
                                return Ret(c);  // 00468CCF ret
                            }
                            W32(0x8C6A6Cu, c.edx);  // 00468CD0 mov [0x008C6A6C], edx
                            c.eax = c.edx;  // 00468CD6 mov eax, edx
                            return Ret(c);  // 00468CD8 ret
                        }
                        if (c.eax != 0) {  // 00468CDB jz 0x00468CEB
                            c.ecx = R32(0x8C6598u);  // 00468CDD mov ecx, [0x008C6598]
                            W32(c.eax, c.ecx);  // 00468CE3 mov [eax], ecx
                            c.eax = R32(0x8C6598u);  // 00468CE5 mov eax, [0x008C6598]
                            return Ret(c);  // 00468CEA ret
                        }
                        W32(0x8C6598u, c.edx);  // 00468CEB mov [0x008C6598], edx
                        c.eax = c.edx;  // 00468CF1 mov eax, edx
                        return Ret(c);  // 00468CF3 ret
                    }
                    if (c.ecx != 0x51799F67u) {  // 00468CFA jz 0x00468D46
                        if (c.ecx != 0x51F3EFCDu) {  // 00468D02 jz 0x00468D2B
                            if (c.ecx != 0x544FF5EAu) goto loc_004698C5;  // 00468D0A jnz 0x004698C5
                            if (c.eax != 0) {  // 00468D12 jz 0x00468D22
                                c.edx = R32(0x8C6850u);  // 00468D14 mov edx, [0x008C6850]
                                W32(c.eax, c.edx);  // 00468D1A mov [eax], edx
                                c.eax = R32(0x8C6850u);  // 00468D1C mov eax, [0x008C6850]
                                return Ret(c);  // 00468D21 ret
                            }
                            W32(0x8C6850u, c.edx);  // 00468D22 mov [0x008C6850], edx
                            c.eax = c.edx;  // 00468D28 mov eax, edx
                            return Ret(c);  // 00468D2A ret
                        }
                        if (c.eax != 0) {  // 00468D2D jz 0x00468D3D
                            c.ecx = R32(0x8C658Cu);  // 00468D2F mov ecx, [0x008C658C]
                            W32(c.eax, c.ecx);  // 00468D35 mov [eax], ecx
                            c.eax = R32(0x8C658Cu);  // 00468D37 mov eax, [0x008C658C]
                            return Ret(c);  // 00468D3C ret
                        }
                        W32(0x8C658Cu, c.edx);  // 00468D3D mov [0x008C658C], edx
                        c.eax = c.edx;  // 00468D43 mov eax, edx
                        return Ret(c);  // 00468D45 ret
                    }
                    if (c.eax != 0) {  // 00468D48 jz 0x00468D58
                        c.edx = R32(0x8C655Cu);  // 00468D4A mov edx, [0x008C655C]
                        W32(c.eax, c.edx);  // 00468D50 mov [eax], edx
                        c.eax = R32(0x8C655Cu);  // 00468D52 mov eax, [0x008C655C]
                        return Ret(c);  // 00468D57 ret
                    }
                    W32(0x8C655Cu, c.edx);  // 00468D58 mov [0x008C655C], edx
                    c.eax = c.edx;  // 00468D5E mov eax, edx
                    return Ret(c);  // 00468D60 ret
                }
                if (c.eax != 0) {  // 00468D63 jz 0x00468D73
                    c.ecx = R32(0x8C66D0u);  // 00468D65 mov ecx, [0x008C66D0]
                    W32(c.eax, c.ecx);  // 00468D6B mov [eax], ecx
                    c.eax = R32(0x8C66D0u);  // 00468D6D mov eax, [0x008C66D0]
                    return Ret(c);  // 00468D72 ret
                }
                W32(0x8C66D0u, c.edx);  // 00468D73 mov [0x008C66D0], edx
                c.eax = c.edx;  // 00468D79 mov eax, edx
                return Ret(c);  // 00468D7B ret
            }
            if (c.ecx <= 0x66E41EDDu) {  // 00468D82 jnbe 0x00468EA9
                if (c.ecx != 0x66E41EDDu) {  // 00468D88 jz 0x00468E8E
                    if (c.ecx <= 0x6282DF08u) {  // 00468D94 jnbe 0x00468E21
                        if (c.ecx != 0x6282DF08u) {  // 00468D9A jz 0x00468E06
                            ua = c.ecx; ub = 0x59B93D59u;
                            c.ecx = c.ecx - 0x59B93D59u;  // 00468D9C sub ecx, 0x59B93D59
                            if (ua != ub) {  // 00468DA2 jz 0x00468DEB
                                ua = c.ecx; ub = 0x10B568u;
                                c.ecx = c.ecx - 0x10B568u;  // 00468DA4 sub ecx, 0x10B568
                                if (ua != ub) {  // 00468DAA jz 0x00468DD0
                                    ua = c.ecx; ub = 0x1Eu;
                                    c.ecx = c.ecx - 0x1Eu;  // 00468DAC sub ecx, 0x1E
                                    if (ua != ub) goto loc_004698C5;  // 00468DAF jnz 0x004698C5
                                    if (c.eax != 0) {  // 00468DB7 jz 0x00468DC7
                                        c.edx = R32(0x8C6748u);  // 00468DB9 mov edx, [0x008C6748]
                                        W32(c.eax, c.edx);  // 00468DBF mov [eax], edx
                                        c.eax = R32(0x8C6748u);  // 00468DC1 mov eax, [0x008C6748]
                                        return Ret(c);  // 00468DC6 ret
                                    }
                                    W32(0x8C6748u, c.edx);  // 00468DC7 mov [0x008C6748], edx
                                    c.eax = c.edx;  // 00468DCD mov eax, edx
                                    return Ret(c);  // 00468DCF ret
                                }
                                if (c.eax != 0) {  // 00468DD2 jz 0x00468DE2
                                    c.ecx = R32(0x8C6724u);  // 00468DD4 mov ecx, [0x008C6724]
                                    W32(c.eax, c.ecx);  // 00468DDA mov [eax], ecx
                                    c.eax = R32(0x8C6724u);  // 00468DDC mov eax, [0x008C6724]
                                    return Ret(c);  // 00468DE1 ret
                                }
                                W32(0x8C6724u, c.edx);  // 00468DE2 mov [0x008C6724], edx
                                c.eax = c.edx;  // 00468DE8 mov eax, edx
                                return Ret(c);  // 00468DEA ret
                            }
                            if (c.eax != 0) {  // 00468DED jz 0x00468DFD
                                c.edx = R32(0x8C670Cu);  // 00468DEF mov edx, [0x008C670C]
                                W32(c.eax, c.edx);  // 00468DF5 mov [eax], edx
                                c.eax = R32(0x8C670Cu);  // 00468DF7 mov eax, [0x008C670C]
                                return Ret(c);  // 00468DFC ret
                            }
                            W32(0x8C670Cu, c.edx);  // 00468DFD mov [0x008C670C], edx
                            c.eax = c.edx;  // 00468E03 mov eax, edx
                            return Ret(c);  // 00468E05 ret
                        }
                        if (c.eax != 0) {  // 00468E08 jz 0x00468E18
                            c.ecx = R32(0x8C65A4u);  // 00468E0A mov ecx, [0x008C65A4]
                            W32(c.eax, c.ecx);  // 00468E10 mov [eax], ecx
                            c.eax = R32(0x8C65A4u);  // 00468E12 mov eax, [0x008C65A4]
                            return Ret(c);  // 00468E17 ret
                        }
                        W32(0x8C65A4u, c.edx);  // 00468E18 mov [0x008C65A4], edx
                        c.eax = c.edx;  // 00468E1E mov eax, edx
                        return Ret(c);  // 00468E20 ret
                    }
                    if (c.ecx != 0x6339924Fu) {  // 00468E27 jz 0x00468E73
                        if (c.ecx != 0x64CDC82Bu) {  // 00468E2F jz 0x00468E58
                            if (c.ecx != 0x66CDC82Bu) goto loc_004698C5;  // 00468E37 jnz 0x004698C5
                            if (c.eax != 0) {  // 00468E3F jz 0x00468E4F
                                c.edx = R32(0x8C6880u);  // 00468E41 mov edx, [0x008C6880]
                                W32(c.eax, c.edx);  // 00468E47 mov [eax], edx
                                c.eax = R32(0x8C6880u);  // 00468E49 mov eax, [0x008C6880]
                                return Ret(c);  // 00468E4E ret
                            }
                            W32(0x8C6880u, c.edx);  // 00468E4F mov [0x008C6880], edx
                            c.eax = c.edx;  // 00468E55 mov eax, edx
                            return Ret(c);  // 00468E57 ret
                        }
                        if (c.eax != 0) {  // 00468E5A jz 0x00468E6A
                            c.ecx = R32(0x8C6934u);  // 00468E5C mov ecx, [0x008C6934]
                            W32(c.eax, c.ecx);  // 00468E62 mov [eax], ecx
                            c.eax = R32(0x8C6934u);  // 00468E64 mov eax, [0x008C6934]
                            return Ret(c);  // 00468E69 ret
                        }
                        W32(0x8C6934u, c.edx);  // 00468E6A mov [0x008C6934], edx
                        c.eax = c.edx;  // 00468E70 mov eax, edx
                        return Ret(c);  // 00468E72 ret
                    }
                    if (c.eax != 0) {  // 00468E75 jz 0x00468E85
                        c.edx = R32(0x8C6A3Cu);  // 00468E77 mov edx, [0x008C6A3C]
                        W32(c.eax, c.edx);  // 00468E7D mov [eax], edx
                        c.eax = R32(0x8C6A3Cu);  // 00468E7F mov eax, [0x008C6A3C]
                        return Ret(c);  // 00468E84 ret
                    }
                    W32(0x8C6A3Cu, c.edx);  // 00468E85 mov [0x008C6A3C], edx
                    c.eax = c.edx;  // 00468E8B mov eax, edx
                    return Ret(c);  // 00468E8D ret
                }
                if (c.eax != 0) {  // 00468E90 jz 0x00468EA0
                    c.ecx = R32(0x8C6B08u);  // 00468E92 mov ecx, [0x008C6B08]
                    W32(c.eax, c.ecx);  // 00468E98 mov [eax], ecx
                    c.eax = R32(0x8C6B08u);  // 00468E9A mov eax, [0x008C6B08]
                    return Ret(c);  // 00468E9F ret
                }
                W32(0x8C6B08u, c.edx);  // 00468EA0 mov [0x008C6B08], edx
                c.eax = c.edx;  // 00468EA6 mov eax, edx
                return Ret(c);  // 00468EA8 ret
            }
            if (c.ecx <= 0x6AE41971u) {  // 00468EAF jnbe 0x00468F3F
                if (c.ecx != 0x6AE41971u) {  // 00468EB5 jz 0x00468F24
                    if (c.ecx != 0x6826C281u) {  // 00468EBD jz 0x00468F09
                        if (c.ecx != 0x68CDC82Bu) {  // 00468EC5 jz 0x00468EEE
                            if (c.ecx != 0x6ACDC82Bu) goto loc_004698C5;  // 00468ECD jnz 0x004698C5
                            if (c.eax != 0) {  // 00468ED5 jz 0x00468EE5
                                c.edx = R32(0x8C6718u);  // 00468ED7 mov edx, [0x008C6718]
                                W32(c.eax, c.edx);  // 00468EDD mov [eax], edx
                                c.eax = R32(0x8C6718u);  // 00468EDF mov eax, [0x008C6718]
                                return Ret(c);  // 00468EE4 ret
                            }
                            W32(0x8C6718u, c.edx);  // 00468EE5 mov [0x008C6718], edx
                            c.eax = c.edx;  // 00468EEB mov eax, edx
                            return Ret(c);  // 00468EED ret
                        }
                        if (c.eax != 0) {  // 00468EF0 jz 0x00468F00
                            c.ecx = R32(0x8C67CCu);  // 00468EF2 mov ecx, [0x008C67CC]
                            W32(c.eax, c.ecx);  // 00468EF8 mov [eax], ecx
                            c.eax = R32(0x8C67CCu);  // 00468EFA mov eax, [0x008C67CC]
                            return Ret(c);  // 00468EFF ret
                        }
                        W32(0x8C67CCu, c.edx);  // 00468F00 mov [0x008C67CC], edx
                        c.eax = c.edx;  // 00468F06 mov eax, edx
                        return Ret(c);  // 00468F08 ret
                    }
                    if (c.eax != 0) {  // 00468F0B jz 0x00468F1B
                        c.edx = R32(0x8C69F4u);  // 00468F0D mov edx, [0x008C69F4]
                        W32(c.eax, c.edx);  // 00468F13 mov [eax], edx
                        c.eax = R32(0x8C69F4u);  // 00468F15 mov eax, [0x008C69F4]
                        return Ret(c);  // 00468F1A ret
                    }
                    W32(0x8C69F4u, c.edx);  // 00468F1B mov [0x008C69F4], edx
                    c.eax = c.edx;  // 00468F21 mov eax, edx
                    return Ret(c);  // 00468F23 ret
                }
                if (c.eax != 0) {  // 00468F26 jz 0x00468F36
                    c.ecx = R32(0x8C6A9Cu);  // 00468F28 mov ecx, [0x008C6A9C]
                    W32(c.eax, c.ecx);  // 00468F2E mov [eax], ecx
                    c.eax = R32(0x8C6A9Cu);  // 00468F30 mov eax, [0x008C6A9C]
                    return Ret(c);  // 00468F35 ret
                }
                W32(0x8C6A9Cu, c.edx);  // 00468F36 mov [0x008C6A9C], edx
                c.eax = c.edx;  // 00468F3C mov eax, edx
                return Ret(c);  // 00468F3E ret
            }
            if (c.ecx != 0x6CCDC82Bu) {  // 00468F45 jz 0x00468F91
                if (c.ecx != 0x6CD6D05Au) {  // 00468F4D jz 0x00468F76
                    if (c.ecx != 0x6D1F0ACCu) goto loc_004698C5;  // 00468F55 jnz 0x004698C5
                    if (c.eax != 0) {  // 00468F5D jz 0x00468F6D
                        c.edx = R32(0x8C652Cu);  // 00468F5F mov edx, [0x008C652C]
                        W32(c.eax, c.edx);  // 00468F65 mov [eax], edx
                        c.eax = R32(0x8C652Cu);  // 00468F67 mov eax, [0x008C652C]
                        return Ret(c);  // 00468F6C ret
                    }
                    W32(0x8C652Cu, c.edx);  // 00468F6D mov [0x008C652C], edx
                    c.eax = c.edx;  // 00468F73 mov eax, edx
                    return Ret(c);  // 00468F75 ret
                }
                if (c.eax != 0) {  // 00468F78 jz 0x00468F88
                    c.ecx = R32(0x8C69E8u);  // 00468F7A mov ecx, [0x008C69E8]
                    W32(c.eax, c.ecx);  // 00468F80 mov [eax], ecx
                    c.eax = R32(0x8C69E8u);  // 00468F82 mov eax, [0x008C69E8]
                    return Ret(c);  // 00468F87 ret
                }
                W32(0x8C69E8u, c.edx);  // 00468F88 mov [0x008C69E8], edx
                c.eax = c.edx;  // 00468F8E mov eax, edx
                return Ret(c);  // 00468F90 ret
            }
            if (c.eax != 0) {  // 00468F93 jz 0x00468FA3
                c.edx = R32(0x8C6664u);  // 00468F95 mov edx, [0x008C6664]
                W32(c.eax, c.edx);  // 00468F9B mov [eax], edx
                c.eax = R32(0x8C6664u);  // 00468F9D mov eax, [0x008C6664]
                return Ret(c);  // 00468FA2 ret
            }
            W32(0x8C6664u, c.edx);  // 00468FA3 mov [0x008C6664], edx
            c.eax = c.edx;  // 00468FA9 mov eax, edx
            return Ret(c);  // 00468FAB ret
        }
        if (c.eax != 0) {  // 00468FAE jz 0x00468FBE
            c.ecx = R32(0x8C685Cu);  // 00468FB0 mov ecx, [0x008C685C]
            W32(c.eax, c.ecx);  // 00468FB6 mov [eax], ecx
            c.eax = R32(0x8C685Cu);  // 00468FB8 mov eax, [0x008C685C]
            return Ret(c);  // 00468FBD ret
        }
        W32(0x8C685Cu, c.edx);  // 00468FBE mov [0x008C685C], edx
        c.eax = c.edx;  // 00468FC4 mov eax, edx
        return Ret(c);  // 00468FC6 ret
    }
    if (c.ecx <= 0xB47437BFu) {  // 00468FCD jnbe 0x00469487
        if (c.ecx != 0xB47437BFu) {  // 00468FD3 jz 0x0046946C
            if (c.ecx <= 0xA339924Eu) {  // 00468FDF jnbe 0x00469239
                if (c.ecx != 0xA339924Eu) {  // 00468FE5 jz 0x0046921E
                    if (c.ecx <= 0x98110BADu) {  // 00468FF1 jnbe 0x0046911B
                        if (c.ecx != 0x98110BADu) {  // 00468FF7 jz 0x00469100
                            if (c.ecx <= 0x8B519AC1u) {  // 00469003 jnbe 0x00469093
                                if (c.ecx != 0x8B519AC1u) {  // 00469009 jz 0x00469078
                                    if (c.ecx != 0x7CD31C15u) {  // 00469011 jz 0x0046905D
                                        if (c.ecx != 0x7FAAD04Au) {  // 00469019 jz 0x00469042
                                            if (c.ecx != 0x8B46B1A1u) goto loc_004698C5;  // 00469021 jnz 0x004698C5
                                            if (c.eax != 0) {  // 00469029 jz 0x00469039
                                                c.edx = R32(0x8C6A60u);  // 0046902B mov edx, [0x008C6A60]
                                                W32(c.eax, c.edx);  // 00469031 mov [eax], edx
                                                c.eax = R32(0x8C6A60u);  // 00469033 mov eax, [0x008C6A60]
                                                return Ret(c);  // 00469038 ret
                                            }
                                            W32(0x8C6A60u, c.edx);  // 00469039 mov [0x008C6A60], edx
                                            c.eax = c.edx;  // 0046903F mov eax, edx
                                            return Ret(c);  // 00469041 ret
                                        }
                                        if (c.eax != 0) {  // 00469044 jz 0x00469054
                                            c.ecx = R32(0x8C6910u);  // 00469046 mov ecx, [0x008C6910]
                                            W32(c.eax, c.ecx);  // 0046904C mov [eax], ecx
                                            c.eax = R32(0x8C6910u);  // 0046904E mov eax, [0x008C6910]
                                            return Ret(c);  // 00469053 ret
                                        }
                                        W32(0x8C6910u, c.edx);  // 00469054 mov [0x008C6910], edx
                                        c.eax = c.edx;  // 0046905A mov eax, edx
                                        return Ret(c);  // 0046905C ret
                                    }
                                    if (c.eax != 0) {  // 0046905F jz 0x0046906F
                                        c.edx = R32(0x8C6580u);  // 00469061 mov edx, [0x008C6580]
                                        W32(c.eax, c.edx);  // 00469067 mov [eax], edx
                                        c.eax = R32(0x8C6580u);  // 00469069 mov eax, [0x008C6580]
                                        return Ret(c);  // 0046906E ret
                                    }
                                    W32(0x8C6580u, c.edx);  // 0046906F mov [0x008C6580], edx
                                    c.eax = c.edx;  // 00469075 mov eax, edx
                                    return Ret(c);  // 00469077 ret
                                }
                                if (c.eax != 0) {  // 0046907A jz 0x0046908A
                                    c.ecx = R32(0x8C65C8u);  // 0046907C mov ecx, [0x008C65C8]
                                    W32(c.eax, c.ecx);  // 00469082 mov [eax], ecx
                                    c.eax = R32(0x8C65C8u);  // 00469084 mov eax, [0x008C65C8]
                                    return Ret(c);  // 00469089 ret
                                }
                                W32(0x8C65C8u, c.edx);  // 0046908A mov [0x008C65C8], edx
                                c.eax = c.edx;  // 00469090 mov eax, edx
                                return Ret(c);  // 00469092 ret
                            }
                            if (c.ecx != 0x8B5E9AC1u) {  // 00469099 jz 0x004690E5
                                if (c.ecx != 0x8E2CDA35u) {  // 004690A1 jz 0x004690CA
                                    if (c.ecx != 0x98110BACu) goto loc_004698C5;  // 004690A9 jnz 0x004698C5
                                    if (c.eax != 0) {  // 004690B1 jz 0x004690C1
                                        c.edx = R32(0x8C661Cu);  // 004690B3 mov edx, [0x008C661C]
                                        W32(c.eax, c.edx);  // 004690B9 mov [eax], edx
                                        c.eax = R32(0x8C661Cu);  // 004690BB mov eax, [0x008C661C]
                                        return Ret(c);  // 004690C0 ret
                                    }
                                    W32(0x8C661Cu, c.edx);  // 004690C1 mov [0x008C661C], edx
                                    c.eax = c.edx;  // 004690C7 mov eax, edx
                                    return Ret(c);  // 004690C9 ret
                                }
                                if (c.eax != 0) {  // 004690CC jz 0x004690DC
                                    c.ecx = R32(0x8C6AD8u);  // 004690CE mov ecx, [0x008C6AD8]
                                    W32(c.eax, c.ecx);  // 004690D4 mov [eax], ecx
                                    c.eax = R32(0x8C6AD8u);  // 004690D6 mov eax, [0x008C6AD8]
                                    return Ret(c);  // 004690DB ret
                                }
                                W32(0x8C6AD8u, c.edx);  // 004690DC mov [0x008C6AD8], edx
                                c.eax = c.edx;  // 004690E2 mov eax, edx
                                return Ret(c);  // 004690E4 ret
                            }
                            if (c.eax != 0) {  // 004690E7 jz 0x004690F7
                                c.edx = R32(0x8C65ECu);  // 004690E9 mov edx, [0x008C65EC]
                                W32(c.eax, c.edx);  // 004690EF mov [eax], edx
                                c.eax = R32(0x8C65ECu);  // 004690F1 mov eax, [0x008C65EC]
                                return Ret(c);  // 004690F6 ret
                            }
                            W32(0x8C65ECu, c.edx);  // 004690F7 mov [0x008C65EC], edx
                            c.eax = c.edx;  // 004690FD mov eax, edx
                            return Ret(c);  // 004690FF ret
                        }
                        if (c.eax != 0) {  // 00469102 jz 0x00469112
                            c.ecx = R32(0x8C68ECu);  // 00469104 mov ecx, [0x008C68EC]
                            W32(c.eax, c.ecx);  // 0046910A mov [eax], ecx
                            c.eax = R32(0x8C68ECu);  // 0046910C mov eax, [0x008C68EC]
                            return Ret(c);  // 00469111 ret
                        }
                        W32(0x8C68ECu, c.edx);  // 00469112 mov [0x008C68EC], edx
                        c.eax = c.edx;  // 00469118 mov eax, edx
                        return Ret(c);  // 0046911A ret
                    }
                    if (c.ecx <= 0x99C9F2C1u) {  // 00469121 jnbe 0x004691B1
                        if (c.ecx != 0x99C9F2C1u) {  // 00469127 jz 0x00469196
                            if (c.ecx != 0x99B93D58u) {  // 0046912F jz 0x0046917B
                                if (c.ecx != 0x99B93D59u) {  // 00469137 jz 0x00469160
                                    if (c.ecx != 0x99C9F2C0u) goto loc_004698C5;  // 0046913F jnz 0x004698C5
                                    if (c.eax != 0) {  // 00469147 jz 0x00469157
                                        c.edx = R32(0x8C6940u);  // 00469149 mov edx, [0x008C6940]
                                        W32(c.eax, c.edx);  // 0046914F mov [eax], edx
                                        c.eax = R32(0x8C6940u);  // 00469151 mov eax, [0x008C6940]
                                        return Ret(c);  // 00469156 ret
                                    }
                                    W32(0x8C6940u, c.edx);  // 00469157 mov [0x008C6940], edx
                                    c.eax = c.edx;  // 0046915D mov eax, edx
                                    return Ret(c);  // 0046915F ret
                                }
                                if (c.eax != 0) {  // 00469162 jz 0x00469172
                                    c.ecx = R32(0x8C6658u);  // 00469164 mov ecx, [0x008C6658]
                                    W32(c.eax, c.ecx);  // 0046916A mov [eax], ecx
                                    c.eax = R32(0x8C6658u);  // 0046916C mov eax, [0x008C6658]
                                    return Ret(c);  // 00469171 ret
                                }
                                W32(0x8C6658u, c.edx);  // 00469172 mov [0x008C6658], edx
                                c.eax = c.edx;  // 00469178 mov eax, edx
                                return Ret(c);  // 0046917A ret
                            }
                            if (c.eax != 0) {  // 0046917D jz 0x0046918D
                                c.edx = R32(0x8C6928u);  // 0046917F mov edx, [0x008C6928]
                                W32(c.eax, c.edx);  // 00469185 mov [eax], edx
                                c.eax = R32(0x8C6928u);  // 00469187 mov eax, [0x008C6928]
                                return Ret(c);  // 0046918C ret
                            }
                            W32(0x8C6928u, c.edx);  // 0046918D mov [0x008C6928], edx
                            c.eax = c.edx;  // 00469193 mov eax, edx
                            return Ret(c);  // 00469195 ret
                        }
                        if (c.eax != 0) {  // 00469198 jz 0x004691A8
                            c.ecx = R32(0x8C6670u);  // 0046919A mov ecx, [0x008C6670]
                            W32(c.eax, c.ecx);  // 004691A0 mov [eax], ecx
                            c.eax = R32(0x8C6670u);  // 004691A2 mov eax, [0x008C6670]
                            return Ret(c);  // 004691A7 ret
                        }
                        W32(0x8C6670u, c.edx);  // 004691A8 mov [0x008C6670], edx
                        c.eax = c.edx;  // 004691AE mov eax, edx
                        return Ret(c);  // 004691B0 ret
                    }
                    if (c.ecx != 0x99C9F2DEu) {  // 004691B7 jz 0x00469203
                        if (c.ecx != 0x99C9F2DFu) {  // 004691BF jz 0x004691E8
                            if (c.ecx != 0x9D24AFBAu) goto loc_004698C5;  // 004691C7 jnz 0x004698C5
                            if (c.eax != 0) {  // 004691CF jz 0x004691DF
                                c.edx = R32(0x8C6AF0u);  // 004691D1 mov edx, [0x008C6AF0]
                                W32(c.eax, c.edx);  // 004691D7 mov [eax], edx
                                c.eax = R32(0x8C6AF0u);  // 004691D9 mov eax, [0x008C6AF0]
                                return Ret(c);  // 004691DE ret
                            }
                            W32(0x8C6AF0u, c.edx);  // 004691DF mov [0x008C6AF0], edx
                            c.eax = c.edx;  // 004691E5 mov eax, edx
                            return Ret(c);  // 004691E7 ret
                        }
                        if (c.eax != 0) {  // 004691EA jz 0x004691FA
                            c.ecx = R32(0x8C6694u);  // 004691EC mov ecx, [0x008C6694]
                            W32(c.eax, c.ecx);  // 004691F2 mov [eax], ecx
                            c.eax = R32(0x8C6694u);  // 004691F4 mov eax, [0x008C6694]
                            return Ret(c);  // 004691F9 ret
                        }
                        W32(0x8C6694u, c.edx);  // 004691FA mov [0x008C6694], edx
                        c.eax = c.edx;  // 00469200 mov eax, edx
                        return Ret(c);  // 00469202 ret
                    }
                    if (c.eax != 0) {  // 00469205 jz 0x00469215
                        c.edx = R32(0x8C6964u);  // 00469207 mov edx, [0x008C6964]
                        W32(c.eax, c.edx);  // 0046920D mov [eax], edx
                        c.eax = R32(0x8C6964u);  // 0046920F mov eax, [0x008C6964]
                        return Ret(c);  // 00469214 ret
                    }
                    W32(0x8C6964u, c.edx);  // 00469215 mov [0x008C6964], edx
                    c.eax = c.edx;  // 0046921B mov eax, edx
                    return Ret(c);  // 0046921D ret
                }
                if (c.eax != 0) {  // 00469220 jz 0x00469230
                    c.ecx = R32(0x8C6A54u);  // 00469222 mov ecx, [0x008C6A54]
                    W32(c.eax, c.ecx);  // 00469228 mov [eax], ecx
                    c.eax = R32(0x8C6A54u);  // 0046922A mov eax, [0x008C6A54]
                    return Ret(c);  // 0046922F ret
                }
                W32(0x8C6A54u, c.edx);  // 00469230 mov [0x008C6A54], edx
                c.eax = c.edx;  // 00469236 mov eax, edx
                return Ret(c);  // 00469238 ret
            }
            if (c.ecx <= 0xA63405C6u) {  // 0046923F jnbe 0x00469369
                if (c.ecx != 0xA63405C6u) {  // 00469245 jz 0x0046934E
                    if (c.ecx <= 0xA3E8F445u) {  // 00469251 jnbe 0x004692E1
                        if (c.ecx != 0xA3E8F445u) {  // 00469257 jz 0x004692C6
                            if (c.ecx != 0xA388F445u) {  // 0046925F jz 0x004692AB
                                if (c.ecx != 0xA398F445u) {  // 00469267 jz 0x00469290
                                    if (c.ecx != 0xA3B8F445u) goto loc_004698C5;  // 0046926F jnz 0x004698C5
                                    if (c.eax != 0) {  // 00469277 jz 0x00469287
                                        c.edx = R32(0x8C6A00u);  // 00469279 mov edx, [0x008C6A00]
                                        W32(c.eax, c.edx);  // 0046927F mov [eax], edx
                                        c.eax = R32(0x8C6A00u);  // 00469281 mov eax, [0x008C6A00]
                                        return Ret(c);  // 00469286 ret
                                    }
                                    W32(0x8C6A00u, c.edx);  // 00469287 mov [0x008C6A00], edx
                                    c.eax = c.edx;  // 0046928D mov eax, edx
                                    return Ret(c);  // 0046928F ret
                                }
                                if (c.eax != 0) {  // 00469292 jz 0x004692A2
                                    c.ecx = R32(0x8C6A30u);  // 00469294 mov ecx, [0x008C6A30]
                                    W32(c.eax, c.ecx);  // 0046929A mov [eax], ecx
                                    c.eax = R32(0x8C6A30u);  // 0046929C mov eax, [0x008C6A30]
                                    return Ret(c);  // 004692A1 ret
                                }
                                W32(0x8C6A30u, c.edx);  // 004692A2 mov [0x008C6A30], edx
                                c.eax = c.edx;  // 004692A8 mov eax, edx
                                return Ret(c);  // 004692AA ret
                            }
                            if (c.eax != 0) {  // 004692AD jz 0x004692BD
                                c.edx = R32(0x8C6A18u);  // 004692AF mov edx, [0x008C6A18]
                                W32(c.eax, c.edx);  // 004692B5 mov [eax], edx
                                c.eax = R32(0x8C6A18u);  // 004692B7 mov eax, [0x008C6A18]
                                return Ret(c);  // 004692BC ret
                            }
                            W32(0x8C6A18u, c.edx);  // 004692BD mov [0x008C6A18], edx
                            c.eax = c.edx;  // 004692C3 mov eax, edx
                            return Ret(c);  // 004692C5 ret
                        }
                        if (c.eax != 0) {  // 004692C8 jz 0x004692D8
                            c.ecx = R32(0x8C6A48u);  // 004692CA mov ecx, [0x008C6A48]
                            W32(c.eax, c.ecx);  // 004692D0 mov [eax], ecx
                            c.eax = R32(0x8C6A48u);  // 004692D2 mov eax, [0x008C6A48]
                            return Ret(c);  // 004692D7 ret
                        }
                        W32(0x8C6A48u, c.edx);  // 004692D8 mov [0x008C6A48], edx
                        c.eax = c.edx;  // 004692DE mov eax, edx
                        return Ret(c);  // 004692E0 ret
                    }
                    if (c.ecx != 0xA63402C6u) {  // 004692E7 jz 0x00469333
                        if (c.ecx != 0xA63403C6u) {  // 004692EF jz 0x00469318
                            if (c.ecx != 0xA63404C6u) goto loc_004698C5;  // 004692F7 jnz 0x004698C5
                            if (c.eax != 0) {  // 004692FF jz 0x0046930F
                                c.edx = R32(0x8C6790u);  // 00469301 mov edx, [0x008C6790]
                                W32(c.eax, c.edx);  // 00469307 mov [eax], edx
                                c.eax = R32(0x8C6790u);  // 00469309 mov eax, [0x008C6790]
                                return Ret(c);  // 0046930E ret
                            }
                            W32(0x8C6790u, c.edx);  // 0046930F mov [0x008C6790], edx
                            c.eax = c.edx;  // 00469315 mov eax, edx
                            return Ret(c);  // 00469317 ret
                        }
                        if (c.eax != 0) {  // 0046931A jz 0x0046932A
                            c.ecx = R32(0x8C6844u);  // 0046931C mov ecx, [0x008C6844]
                            W32(c.eax, c.ecx);  // 00469322 mov [eax], ecx
                            c.eax = R32(0x8C6844u);  // 00469324 mov eax, [0x008C6844]
                            return Ret(c);  // 00469329 ret
                        }
                        W32(0x8C6844u, c.edx);  // 0046932A mov [0x008C6844], edx
                        c.eax = c.edx;  // 00469330 mov eax, edx
                        return Ret(c);  // 00469332 ret
                    }
                    if (c.eax != 0) {  // 00469335 jz 0x00469345
                        c.edx = R32(0x8C68F8u);  // 00469337 mov edx, [0x008C68F8]
                        W32(c.eax, c.edx);  // 0046933D mov [eax], edx
                        c.eax = R32(0x8C68F8u);  // 0046933F mov eax, [0x008C68F8]
                        return Ret(c);  // 00469344 ret
                    }
                    W32(0x8C68F8u, c.edx);  // 00469345 mov [0x008C68F8], edx
                    c.eax = c.edx;  // 0046934B mov eax, edx
                    return Ret(c);  // 0046934D ret
                }
                if (c.eax != 0) {  // 00469350 jz 0x00469360
                    c.ecx = R32(0x8C66DCu);  // 00469352 mov ecx, [0x008C66DC]
                    W32(c.eax, c.ecx);  // 00469358 mov [eax], ecx
                    c.eax = R32(0x8C66DCu);  // 0046935A mov eax, [0x008C66DC]
                    return Ret(c);  // 0046935F ret
                }
                W32(0x8C66DCu, c.edx);  // 00469360 mov [0x008C66DC], edx
                c.eax = c.edx;  // 00469366 mov eax, edx
                return Ret(c);  // 00469368 ret
            }
            if (c.ecx <= 0xAC5AF40Eu) {  // 0046936F jnbe 0x004693FF
                if (c.ecx != 0xAC5AF40Eu) {  // 00469375 jz 0x004693E4
                    if (c.ecx != 0xA63406C6u) {  // 0046937D jz 0x004693C9
                        if (c.ecx != 0xA734258Fu) {  // 00469385 jz 0x004693AE
                            if (c.ecx != 0xAC5A8C0Eu) goto loc_004698C5;  // 0046938D jnz 0x004698C5
                            if (c.eax != 0) {  // 00469395 jz 0x004693A5
                                c.edx = R32(0x8C65BCu);  // 00469397 mov edx, [0x008C65BC]
                                W32(c.eax, c.edx);  // 0046939D mov [eax], edx
                                c.eax = R32(0x8C65BCu);  // 0046939F mov eax, [0x008C65BC]
                                return Ret(c);  // 004693A4 ret
                            }
                            W32(0x8C65BCu, c.edx);  // 004693A5 mov [0x008C65BC], edx
                            c.eax = c.edx;  // 004693AB mov eax, edx
                            return Ret(c);  // 004693AD ret
                        }
                        if (c.eax != 0) {  // 004693B0 jz 0x004693C0
                            c.ecx = R32(0x8C6988u);  // 004693B2 mov ecx, [0x008C6988]
                            W32(c.eax, c.ecx);  // 004693B8 mov [eax], ecx
                            c.eax = R32(0x8C6988u);  // 004693BA mov eax, [0x008C6988]
                            return Ret(c);  // 004693BF ret
                        }
                        W32(0x8C6988u, c.edx);  // 004693C0 mov [0x008C6988], edx
                        c.eax = c.edx;  // 004693C6 mov eax, edx
                        return Ret(c);  // 004693C8 ret
                    }
                    if (c.eax != 0) {  // 004693CB jz 0x004693DB
                        c.edx = R32(0x8C6628u);  // 004693CD mov edx, [0x008C6628]
                        W32(c.eax, c.edx);  // 004693D3 mov [eax], edx
                        c.eax = R32(0x8C6628u);  // 004693D5 mov eax, [0x008C6628]
                        return Ret(c);  // 004693DA ret
                    }
                    W32(0x8C6628u, c.edx);  // 004693DB mov [0x008C6628], edx
                    c.eax = c.edx;  // 004693E1 mov eax, edx
                    return Ret(c);  // 004693E3 ret
                }
                if (c.eax != 0) {  // 004693E6 jz 0x004693F6
                    c.ecx = R32(0x8C65E0u);  // 004693E8 mov ecx, [0x008C65E0]
                    W32(c.eax, c.ecx);  // 004693EE mov [eax], ecx
                    c.eax = R32(0x8C65E0u);  // 004693F0 mov eax, [0x008C65E0]
                    return Ret(c);  // 004693F5 ret
                }
                W32(0x8C65E0u, c.edx);  // 004693F6 mov [0x008C65E0], edx
                c.eax = c.edx;  // 004693FC mov eax, edx
                return Ret(c);  // 004693FE ret
            }
            if (c.ecx != 0xADC16657u) {  // 00469405 jz 0x00469451
                if (c.ecx != 0xB00AB9A4u) {  // 0046940D jz 0x00469436
                    if (c.ecx != 0xB1839A57u) goto loc_004698C5;  // 00469415 jnz 0x004698C5
                    if (c.eax != 0) {  // 0046941D jz 0x0046942D
                        c.edx = R32(0x8C6AA8u);  // 0046941F mov edx, [0x008C6AA8]
                        W32(c.eax, c.edx);  // 00469425 mov [eax], edx
                        c.eax = R32(0x8C6AA8u);  // 00469427 mov eax, [0x008C6AA8]
                        return Ret(c);  // 0046942C ret
                    }
                    W32(0x8C6AA8u, c.edx);  // 0046942D mov [0x008C6AA8], edx
                    c.eax = c.edx;  // 00469433 mov eax, edx
                    return Ret(c);  // 00469435 ret
                }
                if (c.eax != 0) {  // 00469438 jz 0x00469448
                    c.ecx = R32(0x8C69ACu);  // 0046943A mov ecx, [0x008C69AC]
                    W32(c.eax, c.ecx);  // 00469440 mov [eax], ecx
                    c.eax = R32(0x8C69ACu);  // 00469442 mov eax, [0x008C69AC]
                    return Ret(c);  // 00469447 ret
                }
                W32(0x8C69ACu, c.edx);  // 00469448 mov [0x008C69AC], edx
                c.eax = c.edx;  // 0046944E mov eax, edx
                return Ret(c);  // 00469450 ret
            }
            if (c.eax != 0) {  // 00469453 jz 0x00469463
                c.edx = R32(0x8C6AB4u);  // 00469455 mov edx, [0x008C6AB4]
                W32(c.eax, c.edx);  // 0046945B mov [eax], edx
                c.eax = R32(0x8C6AB4u);  // 0046945D mov eax, [0x008C6AB4]
                return Ret(c);  // 00469462 ret
            }
            W32(0x8C6AB4u, c.edx);  // 00469463 mov [0x008C6AB4], edx
            c.eax = c.edx;  // 00469469 mov eax, edx
            return Ret(c);  // 0046946B ret
        }
        if (c.eax != 0) {  // 0046946E jz 0x0046947E
            c.ecx = R32(0x8C6820u);  // 00469470 mov ecx, [0x008C6820]
            W32(c.eax, c.ecx);  // 00469476 mov [eax], ecx
            c.eax = R32(0x8C6820u);  // 00469478 mov eax, [0x008C6820]
            return Ret(c);  // 0046947D ret
        }
        W32(0x8C6820u, c.edx);  // 0046947E mov [0x008C6820], edx
        c.eax = c.edx;  // 00469484 mov eax, edx
        return Ret(c);  // 00469486 ret
    }
    if (c.ecx <= 0xF55A0921u) {  // 0046948D jnbe 0x004696E7
        if (c.ecx != 0xF55A0921u) {  // 00469493 jz 0x004696CC
            if (c.ecx <= 0xD9B93D58u) {  // 0046949F jnbe 0x004695C9
                if (c.ecx != 0xD9B93D58u) {  // 004694A5 jz 0x004695AE
                    if (c.ecx <= 0xB7F437BFu) {  // 004694B1 jnbe 0x00469541
                        if (c.ecx != 0xB7F437BFu) {  // 004694B7 jz 0x00469526
                            if (c.ecx != 0xB4F437BFu) {  // 004694BF jz 0x0046950B
                                if (c.ecx != 0xB6F437BFu) {  // 004694C7 jz 0x004694F0
                                    if (c.ecx != 0xB77437BFu) goto loc_004698C5;  // 004694CF jnz 0x004698C5
                                    if (c.eax != 0) {  // 004694D7 jz 0x004694E7
                                        c.edx = R32(0x8C66B8u);  // 004694D9 mov edx, [0x008C66B8]
                                        W32(c.eax, c.edx);  // 004694DF mov [eax], edx
                                        c.eax = R32(0x8C66B8u);  // 004694E1 mov eax, [0x008C66B8]
                                        return Ret(c);  // 004694E6 ret
                                    }
                                    W32(0x8C66B8u, c.edx);  // 004694E7 mov [0x008C66B8], edx
                                    c.eax = c.edx;  // 004694ED mov eax, edx
                                    return Ret(c);  // 004694EF ret
                                }
                                if (c.eax != 0) {  // 004694F2 jz 0x00469502
                                    c.ecx = R32(0x8C6604u);  // 004694F4 mov ecx, [0x008C6604]
                                    W32(c.eax, c.ecx);  // 004694FA mov [eax], ecx
                                    c.eax = R32(0x8C6604u);  // 004694FC mov eax, [0x008C6604]
                                    return Ret(c);  // 00469501 ret
                                }
                                W32(0x8C6604u, c.edx);  // 00469502 mov [0x008C6604], edx
                                c.eax = c.edx;  // 00469508 mov eax, edx
                                return Ret(c);  // 0046950A ret
                            }
                            if (c.eax != 0) {  // 0046950D jz 0x0046951D
                                c.edx = R32(0x8C68D4u);  // 0046950F mov edx, [0x008C68D4]
                                W32(c.eax, c.edx);  // 00469515 mov [eax], edx
                                c.eax = R32(0x8C68D4u);  // 00469517 mov eax, [0x008C68D4]
                                return Ret(c);  // 0046951C ret
                            }
                            W32(0x8C68D4u, c.edx);  // 0046951D mov [0x008C68D4], edx
                            c.eax = c.edx;  // 00469523 mov eax, edx
                            return Ret(c);  // 00469525 ret
                        }
                        if (c.eax != 0) {  // 00469528 jz 0x00469538
                            c.ecx = R32(0x8C676Cu);  // 0046952A mov ecx, [0x008C676C]
                            W32(c.eax, c.ecx);  // 00469530 mov [eax], ecx
                            c.eax = R32(0x8C676Cu);  // 00469532 mov eax, [0x008C676C]
                            return Ret(c);  // 00469537 ret
                        }
                        W32(0x8C676Cu, c.edx);  // 00469538 mov [0x008C676C], edx
                        c.eax = c.edx;  // 0046953E mov eax, edx
                        return Ret(c);  // 00469540 ret
                    }
                    if (c.ecx != 0xC9C85B0Cu) {  // 00469547 jz 0x00469593
                        if (c.ecx != 0xCE6510D4u) {  // 0046954F jz 0x00469578
                            if (c.ecx != 0xD8110BADu) goto loc_004698C5;  // 00469557 jnz 0x004698C5
                            if (c.eax != 0) {  // 0046955F jz 0x0046956F
                                c.edx = R32(0x8C6838u);  // 00469561 mov edx, [0x008C6838]
                                W32(c.eax, c.edx);  // 00469567 mov [eax], edx
                                c.eax = R32(0x8C6838u);  // 00469569 mov eax, [0x008C6838]
                                return Ret(c);  // 0046956E ret
                            }
                            W32(0x8C6838u, c.edx);  // 0046956F mov [0x008C6838], edx
                            c.eax = c.edx;  // 00469575 mov eax, edx
                            return Ret(c);  // 00469577 ret
                        }
                        if (c.eax != 0) {  // 0046957A jz 0x0046958A
                            c.ecx = R32(0x8C65F8u);  // 0046957C mov ecx, [0x008C65F8]
                            W32(c.eax, c.ecx);  // 00469582 mov [eax], ecx
                            c.eax = R32(0x8C65F8u);  // 00469584 mov eax, [0x008C65F8]
                            return Ret(c);  // 00469589 ret
                        }
                        W32(0x8C65F8u, c.edx);  // 0046958A mov [0x008C65F8], edx
                        c.eax = c.edx;  // 00469590 mov eax, edx
                        return Ret(c);  // 00469592 ret
                    }
                    if (c.eax != 0) {  // 00469595 jz 0x004695A5
                        c.edx = R32(0x8C6550u);  // 00469597 mov edx, [0x008C6550]
                        W32(c.eax, c.edx);  // 0046959D mov [eax], edx
                        c.eax = R32(0x8C6550u);  // 0046959F mov eax, [0x008C6550]
                        return Ret(c);  // 004695A4 ret
                    }
                    W32(0x8C6550u, c.edx);  // 004695A5 mov [0x008C6550], edx
                    c.eax = c.edx;  // 004695AB mov eax, edx
                    return Ret(c);  // 004695AD ret
                }
                if (c.eax != 0) {  // 004695B0 jz 0x004695C0
                    c.ecx = R32(0x8C6874u);  // 004695B2 mov ecx, [0x008C6874]
                    W32(c.eax, c.ecx);  // 004695B8 mov [eax], ecx
                    c.eax = R32(0x8C6874u);  // 004695BA mov eax, [0x008C6874]
                    return Ret(c);  // 004695BF ret
                }
                W32(0x8C6874u, c.edx);  // 004695C0 mov [0x008C6874], edx
                c.eax = c.edx;  // 004695C6 mov eax, edx
                return Ret(c);  // 004695C8 ret
            }
            if (c.ecx <= 0xE3555F73u) {  // 004695CF jnbe 0x0046965F
                if (c.ecx != 0xE3555F73u) {  // 004695D5 jz 0x00469644
                    if (c.ecx != 0xD9C9F2C0u) {  // 004695DD jz 0x00469629
                        if (c.ecx != 0xD9C9F2DEu) {  // 004695E5 jz 0x0046960E
                            if (c.ecx != 0xE339924Fu) goto loc_004698C5;  // 004695ED jnz 0x004698C5
                            if (c.eax != 0) {  // 004695F5 jz 0x00469605
                                c.edx = R32(0x8C6A0Cu);  // 004695F7 mov edx, [0x008C6A0C]
                                W32(c.eax, c.edx);  // 004695FD mov [eax], edx
                                c.eax = R32(0x8C6A0Cu);  // 004695FF mov eax, [0x008C6A0C]
                                return Ret(c);  // 00469604 ret
                            }
                            W32(0x8C6A0Cu, c.edx);  // 00469605 mov [0x008C6A0C], edx
                            c.eax = c.edx;  // 0046960B mov eax, edx
                            return Ret(c);  // 0046960D ret
                        }
                        if (c.eax != 0) {  // 00469610 jz 0x00469620
                            c.ecx = R32(0x8C68B0u);  // 00469612 mov ecx, [0x008C68B0]
                            W32(c.eax, c.ecx);  // 00469618 mov [eax], ecx
                            c.eax = R32(0x8C68B0u);  // 0046961A mov eax, [0x008C68B0]
                            return Ret(c);  // 0046961F ret
                        }
                        W32(0x8C68B0u, c.edx);  // 00469620 mov [0x008C68B0], edx
                        c.eax = c.edx;  // 00469626 mov eax, edx
                        return Ret(c);  // 00469628 ret
                    }
                    if (c.eax != 0) {  // 0046962B jz 0x0046963B
                        c.edx = R32(0x8C688Cu);  // 0046962D mov edx, [0x008C688C]
                        W32(c.eax, c.edx);  // 00469633 mov [eax], edx
                        c.eax = R32(0x8C688Cu);  // 00469635 mov eax, [0x008C688C]
                        return Ret(c);  // 0046963A ret
                    }
                    W32(0x8C688Cu, c.edx);  // 0046963B mov [0x008C688C], edx
                    c.eax = c.edx;  // 00469641 mov eax, edx
                    return Ret(c);  // 00469643 ret
                }
                if (c.eax != 0) {  // 00469646 jz 0x00469656
                    c.ecx = R32(0x8C69A0u);  // 00469648 mov ecx, [0x008C69A0]
                    W32(c.eax, c.ecx);  // 0046964E mov [eax], ecx
                    c.eax = R32(0x8C69A0u);  // 00469650 mov eax, [0x008C69A0]
                    return Ret(c);  // 00469655 ret
                }
                W32(0x8C69A0u, c.edx);  // 00469656 mov [0x008C69A0], edx
                c.eax = c.edx;  // 0046965C mov eax, edx
                return Ret(c);  // 0046965E ret
            }
            if (c.ecx != 0xE647241Bu) {  // 00469665 jz 0x004696B1
                if (c.ecx != 0xF44824D6u) {  // 0046966D jz 0x00469696
                    if (c.ecx != 0xF4891D77u) goto loc_004698C5;  // 00469675 jnz 0x004698C5
                    if (c.eax != 0) {  // 0046967D jz 0x0046968D
                        c.edx = R32(0x8C69B8u);  // 0046967F mov edx, [0x008C69B8]
                        W32(c.eax, c.edx);  // 00469685 mov [eax], edx
                        c.eax = R32(0x8C69B8u);  // 00469687 mov eax, [0x008C69B8]
                        return Ret(c);  // 0046968C ret
                    }
                    W32(0x8C69B8u, c.edx);  // 0046968D mov [0x008C69B8], edx
                    c.eax = c.edx;  // 00469693 mov eax, edx
                    return Ret(c);  // 00469695 ret
                }
                if (c.eax != 0) {  // 00469698 jz 0x004696A8
                    c.ecx = R32(0x8C69D0u);  // 0046969A mov ecx, [0x008C69D0]
                    W32(c.eax, c.ecx);  // 004696A0 mov [eax], ecx
                    c.eax = R32(0x8C69D0u);  // 004696A2 mov eax, [0x008C69D0]
                    return Ret(c);  // 004696A7 ret
                }
                W32(0x8C69D0u, c.edx);  // 004696A8 mov [0x008C69D0], edx
                c.eax = c.edx;  // 004696AE mov eax, edx
                return Ret(c);  // 004696B0 ret
            }
            if (c.eax != 0) {  // 004696B3 jz 0x004696C3
                c.edx = R32(0x8C6B14u);  // 004696B5 mov edx, [0x008C6B14]
                W32(c.eax, c.edx);  // 004696BB mov [eax], edx
                c.eax = R32(0x8C6B14u);  // 004696BD mov eax, [0x008C6B14]
                return Ret(c);  // 004696C2 ret
            }
            W32(0x8C6B14u, c.edx);  // 004696C3 mov [0x008C6B14], edx
            c.eax = c.edx;  // 004696C9 mov eax, edx
            return Ret(c);  // 004696CB ret
        }
        if (c.eax != 0) {  // 004696CE jz 0x004696DE
            c.ecx = R32(0x8C67B4u);  // 004696D0 mov ecx, [0x008C67B4]
            W32(c.eax, c.ecx);  // 004696D6 mov [eax], ecx
            c.eax = R32(0x8C67B4u);  // 004696D8 mov eax, [0x008C67B4]
            return Ret(c);  // 004696DD ret
        }
        W32(0x8C67B4u, c.edx);  // 004696DE mov [0x008C67B4], edx
        c.eax = c.edx;  // 004696E4 mov eax, edx
        return Ret(c);  // 004696E6 ret
    }
    if (c.ecx <= 0xF9617E30u) {  // 004696ED jnbe 0x00469817
        if (c.ecx != 0xF9617E30u) {  // 004696F3 jz 0x004697FC
            if (c.ecx <= 0xF55A092Fu) {  // 004696FF jnbe 0x0046978F
                if (c.ecx != 0xF55A092Fu) {  // 00469705 jz 0x00469774
                    if (c.ecx != 0xF55A0923u) {  // 0046970D jz 0x00469759
                        if (c.ecx != 0xF55A0925u) {  // 00469715 jz 0x0046973E
                            if (c.ecx != 0xF55A092Du) goto loc_004698C5;  // 0046971D jnz 0x004698C5
                            if (c.eax != 0) {  // 00469725 jz 0x00469735
                                c.edx = R32(0x8C691Cu);  // 00469727 mov edx, [0x008C691C]
                                W32(c.eax, c.edx);  // 0046972D mov [eax], edx
                                c.eax = R32(0x8C691Cu);  // 0046972F mov eax, [0x008C691C]
                                return Ret(c);  // 00469734 ret
                            }
                            W32(0x8C691Cu, c.edx);  // 00469735 mov [0x008C691C], edx
                            c.eax = c.edx;  // 0046973B mov eax, edx
                            return Ret(c);  // 0046973D ret
                        }
                        if (c.eax != 0) {  // 00469740 jz 0x00469750
                            c.ecx = R32(0x8C664Cu);  // 00469742 mov ecx, [0x008C664C]
                            W32(c.eax, c.ecx);  // 00469748 mov [eax], ecx
                            c.eax = R32(0x8C664Cu);  // 0046974A mov eax, [0x008C664C]
                            return Ret(c);  // 0046974F ret
                        }
                        W32(0x8C664Cu, c.edx);  // 00469750 mov [0x008C664C], edx
                        c.eax = c.edx;  // 00469756 mov eax, edx
                        return Ret(c);  // 00469758 ret
                    }
                    if (c.eax != 0) {  // 0046975B jz 0x0046976B
                        c.edx = R32(0x8C6700u);  // 0046975D mov edx, [0x008C6700]
                        W32(c.eax, c.edx);  // 00469763 mov [eax], edx
                        c.eax = R32(0x8C6700u);  // 00469765 mov eax, [0x008C6700]
                        return Ret(c);  // 0046976A ret
                    }
                    W32(0x8C6700u, c.edx);  // 0046976B mov [0x008C6700], edx
                    c.eax = c.edx;  // 00469771 mov eax, edx
                    return Ret(c);  // 00469773 ret
                }
                if (c.eax != 0) {  // 00469776 jz 0x00469786
                    c.ecx = R32(0x8C6868u);  // 00469778 mov ecx, [0x008C6868]
                    W32(c.eax, c.ecx);  // 0046977E mov [eax], ecx
                    c.eax = R32(0x8C6868u);  // 00469780 mov eax, [0x008C6868]
                    return Ret(c);  // 00469785 ret
                }
                W32(0x8C6868u, c.edx);  // 00469786 mov [0x008C6868], edx
                c.eax = c.edx;  // 0046978C mov eax, edx
                return Ret(c);  // 0046978E ret
            }
            if (c.ecx != 0xF9611DAAu) {  // 00469795 jz 0x004697E1
                if (c.ecx != 0xF9611E30u) {  // 0046979D jz 0x004697C6
                    if (c.ecx != 0xF9613E30u) goto loc_004698C5;  // 004697A5 jnz 0x004698C5
                    if (c.eax != 0) {  // 004697AD jz 0x004697BD
                        c.edx = R32(0x8C67F0u);  // 004697AF mov edx, [0x008C67F0]
                        W32(c.eax, c.edx);  // 004697B5 mov [eax], edx
                        c.eax = R32(0x8C67F0u);  // 004697B7 mov eax, [0x008C67F0]
                        return Ret(c);  // 004697BC ret
                    }
                    W32(0x8C67F0u, c.edx);  // 004697BD mov [0x008C67F0], edx
                    c.eax = c.edx;  // 004697C3 mov eax, edx
                    return Ret(c);  // 004697C5 ret
                }
                if (c.eax != 0) {  // 004697C8 jz 0x004697D8
                    c.ecx = R32(0x8C673Cu);  // 004697CA mov ecx, [0x008C673C]
                    W32(c.eax, c.ecx);  // 004697D0 mov [eax], ecx
                    c.eax = R32(0x8C673Cu);  // 004697D2 mov eax, [0x008C673C]
                    return Ret(c);  // 004697D7 ret
                }
                W32(0x8C673Cu, c.edx);  // 004697D8 mov [0x008C673C], edx
                c.eax = c.edx;  // 004697DE mov eax, edx
                return Ret(c);  // 004697E0 ret
            }
            if (c.eax != 0) {  // 004697E3 jz 0x004697F3
                c.edx = R32(0x8C6898u);  // 004697E5 mov edx, [0x008C6898]
                W32(c.eax, c.edx);  // 004697EB mov [eax], edx
                c.eax = R32(0x8C6898u);  // 004697ED mov eax, [0x008C6898]
                return Ret(c);  // 004697F2 ret
            }
            W32(0x8C6898u, c.edx);  // 004697F3 mov [0x008C6898], edx
            c.eax = c.edx;  // 004697F9 mov eax, edx
            return Ret(c);  // 004697FB ret
        }
        if (c.eax != 0) {  // 004697FE jz 0x0046980E
            c.ecx = R32(0x8C6688u);  // 00469800 mov ecx, [0x008C6688]
            W32(c.eax, c.ecx);  // 00469806 mov [eax], ecx
            c.eax = R32(0x8C6688u);  // 00469808 mov eax, [0x008C6688]
            return Ret(c);  // 0046980D ret
        }
        W32(0x8C6688u, c.edx);  // 0046980E mov [0x008C6688], edx
        c.eax = c.edx;  // 00469814 mov eax, edx
        return Ret(c);  // 00469816 ret
    }
    if (c.ecx <= 0xF96E3E30u) {  // 0046981D jnbe 0x004698AD
        if (c.ecx != 0xF96E3E30u) {  // 00469823 jz 0x00469892
            if (c.ecx != 0xF961FE30u) {  // 0046982B jz 0x00469877
                if (c.ecx != 0xF96E1DAAu) {  // 00469833 jz 0x0046985C
                    if (c.ecx != 0xF96E1E30u) goto loc_004698C5;  // 0046983B jnz 0x004698C5
                    if (c.eax != 0) {  // 00469843 jz 0x00469853
                        c.edx = R32(0x8C6760u);  // 00469845 mov edx, [0x008C6760]
                        W32(c.eax, c.edx);  // 0046984B mov [eax], edx
                        c.eax = R32(0x8C6760u);  // 0046984D mov eax, [0x008C6760]
                        return Ret(c);  // 00469852 ret
                    }
                    W32(0x8C6760u, c.edx);  // 00469853 mov [0x008C6760], edx
                    c.eax = c.edx;  // 00469859 mov eax, edx
                    return Ret(c);  // 0046985B ret
                }
                if (c.eax != 0) {  // 0046985E jz 0x0046986E
                    c.ecx = R32(0x8C68BCu);  // 00469860 mov ecx, [0x008C68BC]
                    W32(c.eax, c.ecx);  // 00469866 mov [eax], ecx
                    c.eax = R32(0x8C68BCu);  // 00469868 mov eax, [0x008C68BC]
                    return Ret(c);  // 0046986D ret
                }
                W32(0x8C68BCu, c.edx);  // 0046986E mov [0x008C68BC], edx
                c.eax = c.edx;  // 00469874 mov eax, edx
                return Ret(c);  // 00469876 ret
            }
            if (c.eax != 0) {  // 00469879 jz 0x00469889
                c.edx = R32(0x8C6958u);  // 0046987B mov edx, [0x008C6958]
                W32(c.eax, c.edx);  // 00469881 mov [eax], edx
                c.eax = R32(0x8C6958u);  // 00469883 mov eax, [0x008C6958]
                return Ret(c);  // 00469888 ret
            }
            W32(0x8C6958u, c.edx);  // 00469889 mov [0x008C6958], edx
            c.eax = c.edx;  // 0046988F mov eax, edx
            return Ret(c);  // 00469891 ret
        }
        if (c.eax != 0) {  // 00469894 jz 0x004698A4
            c.ecx = R32(0x8C6814u);  // 00469896 mov ecx, [0x008C6814]
            W32(c.eax, c.ecx);  // 0046989C mov [eax], ecx
            c.eax = R32(0x8C6814u);  // 0046989E mov eax, [0x008C6814]
            return Ret(c);  // 004698A3 ret
        }
        W32(0x8C6814u, c.edx);  // 004698A4 mov [0x008C6814], edx
        c.eax = c.edx;  // 004698AA mov eax, edx
        return Ret(c);  // 004698AC ret
    }
    if (c.ecx == 0xF96E7E30u) goto loc_004698FE;  // 004698B3 jz 0x004698FE
    if (c.ecx == 0xF96EFE30u) goto loc_004698E3;  // 004698BB jz 0x004698E3
    if (c.ecx == 0xFEB426C2u) goto loc_004698C8;  // 004698C3 jz 0x004698C8
loc_004698C5:
    c.eax = 0u;  // 004698C5 xor eax, eax
    return Ret(c);  // 004698C7 ret
loc_004698C8:
    if (c.eax != 0) {  // 004698CA jz 0x004698DA
        c.edx = R32(0x8C6A90u);  // 004698CC mov edx, [0x008C6A90]
        W32(c.eax, c.edx);  // 004698D2 mov [eax], edx
        c.eax = R32(0x8C6A90u);  // 004698D4 mov eax, [0x008C6A90]
        return Ret(c);  // 004698D9 ret
    }
    W32(0x8C6A90u, c.edx);  // 004698DA mov [0x008C6A90], edx
    c.eax = c.edx;  // 004698E0 mov eax, edx
    return Ret(c);  // 004698E2 ret
loc_004698E3:
    if (c.eax != 0) {  // 004698E5 jz 0x004698F5
        c.ecx = R32(0x8C697Cu);  // 004698E7 mov ecx, [0x008C697C]
        W32(c.eax, c.ecx);  // 004698ED mov [eax], ecx
        c.eax = R32(0x8C697Cu);  // 004698EF mov eax, [0x008C697C]
        return Ret(c);  // 004698F4 ret
    }
    W32(0x8C697Cu, c.edx);  // 004698F5 mov [0x008C697C], edx
    c.eax = c.edx;  // 004698FB mov eax, edx
    return Ret(c);  // 004698FD ret
loc_004698FE:
    if (c.eax != 0) {  // 00469900 jz 0x00469910
        c.edx = R32(0x8C66ACu);  // 00469902 mov edx, [0x008C66AC]
        W32(c.eax, c.edx);  // 00469908 mov [eax], edx
        c.eax = R32(0x8C66ACu);  // 0046990A mov eax, [0x008C66AC]
        return Ret(c);  // 0046990F ret
    }
    W32(0x8C66ACu, c.edx);  // 00469910 mov [0x008C66AC], edx
    c.eax = c.edx;  // 00469916 mov eax, edx
    return Ret(c);  // 00469918 ret
}

// BroLvl_oran_PlaneStrafeImpacts (0047C3A0): calls the script interface's GScr_GetTagOrigin ("tag_gunleft"), the script interface's GScr_GetTagAngles ("tag_gunleft"), the script interface's Scr_AnglesToForward, BroLvl_oran_ReserveEntries36, the script interface's GScr_LocationalTraceSurface, the script interface's GScr_GetTagOrigin ("tag_gunright"), the script interface's GScr_GetTagAngles ("tag_gunright"), the script interface's Scr_AnglesToForward, BroLvl_oran_ReserveEntries36, the script interface's GScr_LocationalTraceSurface, BroLvl_oran_ReserveEntries36 (2 times), Scr_HashScriptString, BroLvl_oran_ReserveEntries36 ("strafe_concrete_hit"), Scr_StartThread_ent_vec_str_PROLOGUE, BroLvl_oran_ReserveEntries36 ("strafe_sand_hit"), Scr_StartThread_ent_vec_str_PROLOGUE, Vector36_At_ORAN ("strafe_dirt_hit"), Scr_StartThread_ent_vec_str_PROLOGUE, Vector36_At_ORAN ("strafe_concrete_hit"), Scr_StartThread_ent_vec_str_PROLOGUE, Vector36_At_ORAN ("strafe_concrete_hit"), Scr_StartThread_ent_vec_str_PROLOGUE, Vector36_At_ORAN ("strafe_metal_hit"), Scr_StartThread_ent_vec_str_PROLOGUE, Vector36_At_ORAN ("strafe_wood_hit"), Scr_StartThread_ent_vec_str_PROLOGUE, Vector36_At_ORAN ("strafe_grass_hit"), Scr_StartThread_ent_vec_str_PROLOGUE, Vector36_At_ORAN ("default"), Scr_Free; sets to 1 the byte +0x9C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_PlaneStrafeImpacts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0047C3A0 push 0xFFFFFFFF
    Push(c, 0x34082Eu);  // 0047C3A2 push 0x34082E
    c.eax = R32(c.fs_base);  // 0047C3A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047C3AD push eax
    W32(c.fs_base, c.esp);  // 0047C3AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x78u;  // 0047C3B5 sub esp, 0x78
    Push(c, c.ebx);  // 0047C3B8 push ebx
    Push(c, c.ebp);  // 0047C3B9 push ebp
    c.ebx = 0u;  // 0047C3BA xor ebx, ebx
    Push(c, c.esi);  // 0047C3BC push esi
    Push(c, c.edi);  // 0047C3BD push edi
    W32(c.esp + 0x40u, c.ebx);  // 0047C3BE mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 0047C3C2 mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.ebx);  // 0047C3C6 mov [esp+0x48], ebx
    LoadSS(c, 0, R32(0x922EB8u));  // 0047C3CA movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x7F8E50u);  // 0047C3D2 push 0x7F8E50
    c.ecx = c.esp + 0x14u;  // 0047C3D7 lea ecx, [esp+0x14]
    W32(c.esp + 0x94u, c.ebx);  // 0047C3DB mov [esp+0x94], ebx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0047C3E2 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0047C3E8 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0047C3EE movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0047C3F4 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0047C3FA movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0047C400 movss [esp+0x64], xmm0
    CallAt(c, 0x0011EB50, 0x0047C40B);  // 0047C406 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047C40B movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x98u);  // 0047C413 mov esi, [esp+0x98]
    c.eax = c.esp + 0x10u;  // 0047C41A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0047C41E push eax
    c.ecx = c.esp + 0x68u;  // 0047C41F lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0047C423 push ecx
    Push(c, c.esi);  // 0047C424 push esi
    W8(c.esp + 0x9Cu, uint8_t(0x1u));  // 0047C425 mov byte ptr [esp+0x9C], 0x01
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0047C42D movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0047C433 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0047C439 movss [esp+0x78], xmm0
    CallAt(c, R32(0x92261Cu), 0x0047C445);  // 0047C43F call [0x0092261C]
    c.ecx = R32(c.esp + 0x78u);  // 0047C445 mov ecx, [esp+0x78]
    c.edx = R32(c.esp + 0x70u);  // 0047C449 mov edx, [esp+0x70]
    c.eax = R32(c.esp + 0x74u);  // 0047C44D mov eax, [esp+0x74]
    W32(c.esp + 0x60u, c.ecx);  // 0047C451 mov [esp+0x60], ecx
    c.esp = c.esp + 0xCu;  // 0047C455 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0047C458 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.edx);  // 0047C45C mov [esp+0x4C], edx
    W32(c.esp + 0x50u, c.eax);  // 0047C460 mov [esp+0x50], eax
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 0047C464 mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011D640, 0x0047C470);  // 0047C46B call 0x0011D640
    Push(c, 0x7F8E50u);  // 0047C470 push 0x7F8E50
    c.ecx = c.esp + 0x14u;  // 0047C475 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047C47E);  // 0047C479 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047C47E movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 0047C486 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0047C48A push edx
    c.eax = c.esp + 0x68u;  // 0047C48B lea eax, [esp+0x68]
    Push(c, c.eax);  // 0047C48F push eax
    Push(c, c.esi);  // 0047C490 push esi
    W8(c.esp + 0x9Cu, uint8_t(0x2u));  // 0047C491 mov byte ptr [esp+0x9C], 0x02
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0047C499 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0047C49F movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0047C4A5 movss [esp+0x78], xmm0
    CallAt(c, R32(0x922620u), 0x0047C4B1);  // 0047C4AB call [0x00922620]
    c.ecx = R32(c.esp + 0x70u);  // 0047C4B1 mov ecx, [esp+0x70]
    c.edx = R32(c.esp + 0x74u);  // 0047C4B5 mov edx, [esp+0x74]
    LoadSS(c, 0, R32(0x922EB8u));  // 0047C4B9 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x78u);  // 0047C4C1 mov eax, [esp+0x78]
    W32(c.esp + 0x88u, c.ecx);  // 0047C4C5 mov [esp+0x88], ecx
    c.ecx = c.esp + 0x88u;  // 0047C4CC lea ecx, [esp+0x88]
    W32(c.esp + 0x8Cu, c.edx);  // 0047C4D3 mov [esp+0x8C], edx
    Push(c, c.ecx);  // 0047C4DA push ecx
    c.edx = c.esp + 0x80u;  // 0047C4DB lea edx, [esp+0x80]
    Push(c, c.edx);  // 0047C4E2 push edx
    W32(c.esp + 0x98u, c.eax);  // 0047C4E3 mov [esp+0x98], eax
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0047C4EA movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0047C4F3 movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0047C4FC movss [esp+0x8C], xmm0
    CallAt(c, R32(0x922290u), 0x0047C50B);  // 0047C505 call [0x00922290]
    c.edx = R32(c.esp + 0x8Cu);  // 0047C50B mov edx, [esp+0x8C]
    c.eax = R32(c.esp + 0x84u);  // 0047C512 mov eax, [esp+0x84]
    c.ecx = R32(c.esp + 0x88u);  // 0047C519 mov ecx, [esp+0x88]
    W32(c.esp + 0x80u, c.edx);  // 0047C520 mov [esp+0x80], edx
    LoadSS(c, 1, R32(c.esp + 0x80u));  // 0047C527 movss xmm1, dword ptr [esp+0x80]
    c.esp = c.esp + 0x14u;  // 0047C530 add esp, 0x14
    W32(c.esp + 0x64u, c.eax);  // 0047C533 mov [esp+0x64], eax
    W32(c.esp + 0x68u, c.ecx);  // 0047C537 mov [esp+0x68], ecx
    LoadSS(c, 3, R32(0x7FA3E8u));  // 0047C53B movss xmm3, dword ptr [0x007FA3E8]
    LoadSS(c, 2, R32(c.esp + 0x68u));  // 0047C543 movss xmm2, dword ptr [esp+0x68]
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 0047C549 movss xmm0, dword ptr [esp+0x64]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0047C54F mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0047C553 mulss xmm2, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0047C557 mulss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x54u));  // 0047C55B movss xmm3, dword ptr [esp+0x54]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x4Cu));  // 0047C561 addss xmm0, [esp+0x4C]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0047C567 addss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0047C56B movss xmm1, dword ptr [esp+0x50]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0047C571 addss xmm1, xmm2
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0047C575 movss [esp+0x74], xmm1
    c.ecx = R32(c.esp + 0x74u);  // 0047C57B mov ecx, [esp+0x74]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0047C57F movss [esp+0x70], xmm0
    c.eax = R32(c.esp + 0x70u);  // 0047C585 mov eax, [esp+0x70]
    W32(c.esp + 0x78u, c.xmm[3].u[0]);  // 0047C589 movss [esp+0x78], xmm3
    c.edx = R32(c.esp + 0x78u);  // 0047C58F mov edx, [esp+0x78]
    W32(c.esp + 0x5Cu, c.ecx);  // 0047C593 mov [esp+0x5C], ecx
    c.ecx = c.esp + 0x10u;  // 0047C597 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.eax);  // 0047C59B mov [esp+0x58], eax
    W32(c.esp + 0x60u, c.edx);  // 0047C59F mov [esp+0x60], edx
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 0047C5A3 mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011D640, 0x0047C5AF);  // 0047C5AA call 0x0011D640
    Push(c, 0x4u);  // 0047C5AF push 0x04
    Push(c, 0x1u);  // 0047C5B1 push 0x01
    c.ecx = c.esp + 0x48u;  // 0047C5B3 lea ecx, [esp+0x48]
    CallAt(c, 0x004B1040, 0x0047C5BC);  // 0047C5B7 call 0x004B1040
    c.ebp = R32(c.esp + 0x40u);  // 0047C5BC mov ebp, [esp+0x40]
    Push(c, c.esi);  // 0047C5C0 push esi
    Push(c, c.ebx);  // 0047C5C1 push ebx
    c.eax = c.esp + 0x60u;  // 0047C5C2 lea eax, [esp+0x60]
    Push(c, c.eax);  // 0047C5C6 push eax
    c.ecx = c.esp + 0x58u;  // 0047C5C7 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0047C5CB push ecx
    Push(c, c.ebp);  // 0047C5CC push ebp
    CallAt(c, R32(0x922414u), 0x0047C5D3);  // 0047C5CD call [0x00922414]
    c.esp = c.esp + 0x14u;  // 0047C5D3 add esp, 0x14
    Push(c, 0x7F8E2Cu);  // 0047C5D6 push 0x7F8E2C
    c.ecx = c.esp + 0x14u;  // 0047C5DB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047C5E4);  // 0047C5DF call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047C5E4 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 0047C5EC lea edx, [esp+0x10]
    Push(c, c.edx);  // 0047C5F0 push edx
    c.eax = c.esp + 0x74u;  // 0047C5F1 lea eax, [esp+0x74]
    Push(c, c.eax);  // 0047C5F5 push eax
    Push(c, c.esi);  // 0047C5F6 push esi
    W8(c.esp + 0x9Cu, uint8_t(0x3u));  // 0047C5F7 mov byte ptr [esp+0x9C], 0x03
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0047C5FF movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0047C605 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0047C60E movss [esp+0x84], xmm0
    CallAt(c, R32(0x92261Cu), 0x0047C61D);  // 0047C617 call [0x0092261C]
    c.ecx = R32(c.esp + 0x7Cu);  // 0047C61D mov ecx, [esp+0x7C]
    c.edx = R32(c.esp + 0x80u);  // 0047C621 mov edx, [esp+0x80]
    c.eax = R32(c.esp + 0x84u);  // 0047C628 mov eax, [esp+0x84]
    W32(c.esp + 0x58u, c.ecx);  // 0047C62F mov [esp+0x58], ecx
    c.esp = c.esp + 0xCu;  // 0047C633 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0047C636 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edx);  // 0047C63A mov [esp+0x50], edx
    W32(c.esp + 0x54u, c.eax);  // 0047C63E mov [esp+0x54], eax
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 0047C642 mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011D640, 0x0047C64E);  // 0047C649 call 0x0011D640
    Push(c, 0x7F8E2Cu);  // 0047C64E push 0x7F8E2C
    c.ecx = c.esp + 0x14u;  // 0047C653 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047C65C);  // 0047C657 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047C65C movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x10u;  // 0047C664 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0047C668 push ecx
    c.edx = c.esp + 0x74u;  // 0047C669 lea edx, [esp+0x74]
    Push(c, c.edx);  // 0047C66D push edx
    Push(c, c.esi);  // 0047C66E push esi
    W8(c.esp + 0x9Cu, uint8_t(0x4u));  // 0047C66F mov byte ptr [esp+0x9C], 0x04
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0047C677 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0047C67D movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0047C686 movss [esp+0x84], xmm0
    CallAt(c, R32(0x922620u), 0x0047C695);  // 0047C68F call [0x00922620]
    c.eax = R32(c.esp + 0x7Cu);  // 0047C695 mov eax, [esp+0x7C]
    c.ecx = R32(c.esp + 0x80u);  // 0047C699 mov ecx, [esp+0x80]
    W32(c.esp + 0x88u, c.eax);  // 0047C6A0 mov [esp+0x88], eax
    W32(c.esp + 0x8Cu, c.ecx);  // 0047C6A7 mov [esp+0x8C], ecx
    LoadSS(c, 0, R32(0x922EB8u));  // 0047C6AE movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x84u);  // 0047C6B6 mov edx, [esp+0x84]
    c.eax = c.esp + 0x88u;  // 0047C6BD lea eax, [esp+0x88]
    Push(c, c.eax);  // 0047C6C4 push eax
    c.ecx = c.esp + 0x74u;  // 0047C6C5 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0047C6C9 push ecx
    W32(c.esp + 0x98u, c.edx);  // 0047C6CA mov [esp+0x98], edx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0047C6D1 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0047C6D7 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0047C6DD movss [esp+0x80], xmm0
    CallAt(c, R32(0x922290u), 0x0047C6EC);  // 0047C6E6 call [0x00922290]
    c.edx = R32(c.esp + 0x78u);  // 0047C6EC mov edx, [esp+0x78]
    c.eax = R32(c.esp + 0x7Cu);  // 0047C6F0 mov eax, [esp+0x7C]
    c.ecx = R32(c.esp + 0x80u);  // 0047C6F4 mov ecx, [esp+0x80]
    LoadSS(c, 3, R32(0x7FA3E8u));  // 0047C6FB movss xmm3, dword ptr [0x007FA3E8]
    W32(c.esp + 0x8Cu, c.ecx);  // 0047C703 mov [esp+0x8C], ecx
    LoadSS(c, 1, R32(c.esp + 0x8Cu));  // 0047C70A movss xmm1, dword ptr [esp+0x8C]
    W32(c.esp + 0x84u, c.edx);  // 0047C713 mov [esp+0x84], edx
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 0047C71A movss xmm0, dword ptr [esp+0x84]
    W32(c.esp + 0x88u, c.eax);  // 0047C723 mov [esp+0x88], eax
    LoadSS(c, 2, R32(c.esp + 0x88u));  // 0047C72A movss xmm2, dword ptr [esp+0x88]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0047C733 mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0047C737 mulss xmm2, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0047C73B mulss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x68u));  // 0047C73F movss xmm3, dword ptr [esp+0x68]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x60u));  // 0047C745 addss xmm0, [esp+0x60]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0047C74B addss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 0047C74F movss xmm1, dword ptr [esp+0x64]
    W32(c.esp + 0x8Cu, c.xmm[3].u[0]);  // 0047C755 movss [esp+0x8C], xmm3
    c.ecx = R32(c.esp + 0x8Cu);  // 0047C75E mov ecx, [esp+0x8C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0047C765 addss xmm1, xmm2
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0047C769 movss [esp+0x84], xmm0
    c.edx = R32(c.esp + 0x84u);  // 0047C772 mov edx, [esp+0x84]
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 0047C779 movss [esp+0x88], xmm1
    c.eax = R32(c.esp + 0x88u);  // 0047C782 mov eax, [esp+0x88]
    W32(c.esp + 0x74u, c.ecx);  // 0047C789 mov [esp+0x74], ecx
    c.esp = c.esp + 0x14u;  // 0047C78D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047C790 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.edx);  // 0047C794 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 0047C798 mov [esp+0x5C], eax
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 0047C79C mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011D640, 0x0047C7A8);  // 0047C7A3 call 0x0011D640
    c.edi = R32(c.esp + 0x48u);  // 0047C7A8 mov edi, [esp+0x48]
    if (c.edi > 0x1u) {  // 0047C7AF jbe 0x0047C7B6
        c.eax = c.ebp + 0x24u;  // 0047C7B1 lea eax, [ebp+0x24]
        goto loc_0047C7D2;  // 0047C7B4 jmp 0x0047C7D2
    }
    Push(c, 0x5u);  // 0047C7B6 push 0x05
    Push(c, 0x2u);  // 0047C7B8 push 0x02
    c.ecx = c.esp + 0x48u;  // 0047C7BA lea ecx, [esp+0x48]
    CallAt(c, 0x004B1040, 0x0047C7C3);  // 0047C7BE call 0x004B1040
    c.eax = R32(c.esp + 0x40u);  // 0047C7C3 mov eax, [esp+0x40]
    c.edi = R32(c.esp + 0x48u);  // 0047C7C7 mov edi, [esp+0x48]
    c.ebp = R32(c.esp + 0x40u);  // 0047C7CB mov ebp, [esp+0x40]
    c.eax = c.eax + 0x24u;  // 0047C7CF add eax, 0x24
loc_0047C7D2:
    Push(c, c.esi);  // 0047C7D2 push esi
    Push(c, c.ebx);  // 0047C7D3 push ebx
    c.edx = c.esp + 0x60u;  // 0047C7D4 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0047C7D8 push edx
    c.ecx = c.esp + 0x58u;  // 0047C7D9 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0047C7DD push ecx
    Push(c, c.eax);  // 0047C7DE push eax
    CallAt(c, R32(0x922414u), 0x0047C7E5);  // 0047C7DF call [0x00922414]
    c.eax = 0u;  // 0047C7E5 xor eax, eax
    c.esp = c.esp + 0x14u;  // 0047C7E7 add esp, 0x14
    c.esi = 0u;  // 0047C7EA xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 0047C7EE setnle al
    if (c.eax == c.ebx) goto loc_0047CC67;  // 0047C7F3 jz 0x0047CC67
    c.ebp = 0u;  // 0047C7F9 xor ebp, ebp
    W32(c.esp + 0x10u, c.ebp);  // 0047C7FB mov [esp+0x10], ebp
loc_0047C800:
    if (c.esi >= c.edi) {  // 0047C802 jb 0x0047C815
        c.eax = c.esi + 0x1u;  // 0047C804 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0047C807 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0047C80A push ecx
        Push(c, c.eax);  // 0047C80B push eax
        c.ecx = c.esp + 0x48u;  // 0047C80C lea ecx, [esp+0x48]
        CallAt(c, 0x004B1040, 0x0047C815);  // 0047C810 call 0x004B1040
    }
    c.edx = R32(c.esp + 0x40u);  // 0047C815 mov edx, [esp+0x40]
    c.edi = c.edx + c.ebp * 1;  // 0047C819 lea edi, [edx+ebp*1]
    c.eax = c.edi;  // 0047C81C mov eax, edi
    LoadSS(c, 0, R32(c.eax));  // 0047C81E movss xmm0, dword ptr [eax]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 0047C829 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0047CC46;  // 0047C82D jnp 0x0047CC46
    if (c.esi >= R32(c.esp + 0x48u)) {  // 0047C837 jb 0x0047C851
        c.eax = c.esi + 0x1u;  // 0047C839 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0047C83C lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0047C83F push ecx
        Push(c, c.eax);  // 0047C840 push eax
        c.ecx = c.esp + 0x48u;  // 0047C841 lea ecx, [esp+0x48]
        CallAt(c, 0x004B1040, 0x0047C84A);  // 0047C845 call 0x004B1040
        c.edx = R32(c.esp + 0x40u);  // 0047C84A mov edx, [esp+0x40]
        c.edi = c.edx + c.ebp * 1;  // 0047C84E lea edi, [edx+ebp*1]
    }
    c.eax = c.edi;  // 0047C851 mov eax, edi
    c.eax = c.eax + 0x20u;  // 0047C853 add eax, 0x20
    Push(c, c.eax);  // 0047C856 push eax
    c.eax = c.esp + 0x1Cu;  // 0047C857 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0047C85B push eax
    CallAt(c, 0x0011D8B0, 0x0047C861);  // 0047C85C call 0x0011D8B0
    c.eax = R32(c.esp + 0x20u);  // 0047C861 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0047C865 add esp, 0x08
    if (c.eax != 0x1A0899E6u) goto loc_0047C901;  // 0047C86D jnz 0x0047C901
    c.eax = R32(0x921D04u);  // 0047C873 mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 0047C87A jz 0x0047C885
        c.eax = c.eax + 0x4u;  // 0047C87C add eax, 0x04
        W32(c.esp + 0x14u, c.eax);  // 0047C87F mov [esp+0x14], eax
        goto loc_0047C889;  // 0047C883 jmp 0x0047C889
    }
    W32(c.esp + 0x14u, c.ebx);  // 0047C885 mov [esp+0x14], ebx
loc_0047C889:
    Push(c, 0x7FA3D4u);  // 0047C889 push 0x7FA3D4
    c.ecx = c.esp + 0x20u;  // 0047C88E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0047C897);  // 0047C892 call 0x0011EB50
    c.ebp = c.eax;  // 0047C897 mov ebp, eax
    ua = c.esi; ub = R32(c.esp + 0x48u);
    W8(c.esp + 0x90u, uint8_t(0x5u));  // 0047C89D mov byte ptr [esp+0x90], 0x05
    if (ua >= ub) {  // 0047C8A5 jb 0x0047C8C3
        c.eax = c.esi + 0x1u;  // 0047C8A7 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0047C8AA lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0047C8AD push ecx
        Push(c, c.eax);  // 0047C8AE push eax
        c.ecx = c.esp + 0x48u;  // 0047C8AF lea ecx, [esp+0x48]
        CallAt(c, 0x004B1040, 0x0047C8B8);  // 0047C8B3 call 0x004B1040
        c.edx = R32(c.esp + 0x10u);  // 0047C8B8 mov edx, [esp+0x10]
        c.eax = R32(c.esp + 0x40u);  // 0047C8BC mov eax, [esp+0x40]
        c.edi = c.edx + c.eax * 1;  // 0047C8C0 lea edi, [edx+eax*1]
    }
    Push(c, c.ebp);  // 0047C8C3 push ebp
    c.edi = c.edi + 0x4u;  // 0047C8C4 add edi, 0x04
    Push(c, c.edi);  // 0047C8C7 push edi
    Push(c, c.ecx);  // 0047C8C8 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0047C8C9 mov ecx, [esp+0x20]
    c.edx = R32(c.ecx);  // 0047C8CD mov edx, [ecx]
    c.eax = c.esp;  // 0047C8CF mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0047C8D1 mov [esp+0x48], esp
    Push(c, 0x4675D0u);  // 0047C8D5 push 0x4675D0
    Push(c, c.ebx);  // 0047C8DA push ebx
    Push(c, c.ebx);  // 0047C8DB push ebx
    Push(c, c.ebx);  // 0047C8DC push ebx
    Push(c, c.ebx);  // 0047C8DD push ebx
    W32(c.eax, c.edx);  // 0047C8DE mov [eax], edx
    CallAt(c, 0x0045B780, 0x0047C8E5);  // 0047C8E0 call 0x0045B780
    c.esp = c.esp + 0x20u;  // 0047C8E5 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 0047C8E8 lea ecx, [esp+0x1C]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 0047C8EC mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011D640, 0x0047C8F8);  // 0047C8F3 call 0x0011D640
    c.ebp = R32(c.esp + 0x10u);  // 0047C8F8 mov ebp, [esp+0x10]
    goto loc_0047CC46;  // 0047C8FC jmp 0x0047CC46
loc_0047C901:
    if (c.eax != 0x3809A4u) goto loc_0047C99A;  // 0047C906 jnz 0x0047C99A
    c.eax = R32(0x921D04u);  // 0047C90C mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 0047C913 jz 0x0047C91E
        c.eax = c.eax + 0x4u;  // 0047C915 add eax, 0x04
        W32(c.esp + 0x14u, c.eax);  // 0047C918 mov [esp+0x14], eax
        goto loc_0047C922;  // 0047C91C jmp 0x0047C922
    }
    W32(c.esp + 0x14u, c.ebx);  // 0047C91E mov [esp+0x14], ebx
loc_0047C922:
    Push(c, 0x7FA3C4u);  // 0047C922 push 0x7FA3C4
    c.ecx = c.esp + 0x24u;  // 0047C927 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0047C930);  // 0047C92B call 0x0011EB50
    c.ebp = c.eax;  // 0047C930 mov ebp, eax
    ua = c.esi; ub = R32(c.esp + 0x48u);
    W8(c.esp + 0x90u, uint8_t(0x6u));  // 0047C936 mov byte ptr [esp+0x90], 0x06
    if (ua >= ub) {  // 0047C93E jb 0x0047C95C
        c.eax = c.esi + 0x1u;  // 0047C940 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0047C943 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0047C946 push ecx
        Push(c, c.eax);  // 0047C947 push eax
        c.ecx = c.esp + 0x48u;  // 0047C948 lea ecx, [esp+0x48]
        CallAt(c, 0x004B1040, 0x0047C951);  // 0047C94C call 0x004B1040
        c.edx = R32(c.esp + 0x10u);  // 0047C951 mov edx, [esp+0x10]
        c.eax = R32(c.esp + 0x40u);  // 0047C955 mov eax, [esp+0x40]
        c.edi = c.edx + c.eax * 1;  // 0047C959 lea edi, [edx+eax*1]
    }
    Push(c, c.ebp);  // 0047C95C push ebp
    c.edi = c.edi + 0x4u;  // 0047C95D add edi, 0x04
    Push(c, c.edi);  // 0047C960 push edi
    Push(c, c.ecx);  // 0047C961 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0047C962 mov ecx, [esp+0x20]
    c.edx = R32(c.ecx);  // 0047C966 mov edx, [ecx]
    c.eax = c.esp;  // 0047C968 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0047C96A mov [esp+0x48], esp
    Push(c, 0x4675D0u);  // 0047C96E push 0x4675D0
    Push(c, c.ebx);  // 0047C973 push ebx
    Push(c, c.ebx);  // 0047C974 push ebx
    Push(c, c.ebx);  // 0047C975 push ebx
    Push(c, c.ebx);  // 0047C976 push ebx
    W32(c.eax, c.edx);  // 0047C977 mov [eax], edx
    CallAt(c, 0x0045B780, 0x0047C97E);  // 0047C979 call 0x0045B780
    c.esp = c.esp + 0x20u;  // 0047C97E add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 0047C981 lea ecx, [esp+0x20]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 0047C985 mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011D640, 0x0047C991);  // 0047C98C call 0x0011D640
    c.ebp = R32(c.esp + 0x10u);  // 0047C991 mov ebp, [esp+0x10]
    goto loc_0047CC46;  // 0047C995 jmp 0x0047CC46
loc_0047C99A:
    if (c.eax != 0x33AA34u) goto loc_0047CA08;  // 0047C99F jnz 0x0047CA08
    c.edi = R32(0x921D04u);  // 0047C9A1 mov edi, [0x00921D04]
    if (c.edi != c.ebx) {  // 0047C9A9 jz 0x0047C9B0
        c.edi = c.edi + 0x4u;  // 0047C9AB add edi, 0x04
        goto loc_0047C9B2;  // 0047C9AE jmp 0x0047C9B2
    }
    c.edi = 0u;  // 0047C9B0 xor edi, edi
loc_0047C9B2:
    Push(c, 0x7FA3B4u);  // 0047C9B2 push 0x7FA3B4
    c.ecx = c.esp + 0x28u;  // 0047C9B7 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0047C9C0);  // 0047C9BB call 0x0011EB50
    Push(c, c.eax);  // 0047C9C0 push eax
    Push(c, c.esi);  // 0047C9C1 push esi
    c.ecx = c.esp + 0x48u;  // 0047C9C2 lea ecx, [esp+0x48]
    W8(c.esp + 0x98u, uint8_t(0x7u));  // 0047C9C6 mov byte ptr [esp+0x98], 0x07
    CallAt(c, 0x004B1610, 0x0047C9D3);  // 0047C9CE call 0x004B1610
    c.eax = c.eax + 0x4u;  // 0047C9D3 add eax, 0x04
    Push(c, c.eax);  // 0047C9D6 push eax
    Push(c, c.ecx);  // 0047C9D7 push ecx
    c.ecx = R32(c.edi);  // 0047C9D8 mov ecx, [edi]
    c.eax = c.esp;  // 0047C9DA mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0047C9DC mov [esp+0x48], esp
    Push(c, 0x4675D0u);  // 0047C9E0 push 0x4675D0
    Push(c, c.ebx);  // 0047C9E5 push ebx
    Push(c, c.ebx);  // 0047C9E6 push ebx
    Push(c, c.ebx);  // 0047C9E7 push ebx
    Push(c, c.ebx);  // 0047C9E8 push ebx
    W32(c.eax, c.ecx);  // 0047C9E9 mov [eax], ecx
    CallAt(c, 0x0045B780, 0x0047C9F0);  // 0047C9EB call 0x0045B780
    c.esp = c.esp + 0x20u;  // 0047C9F0 add esp, 0x20
    c.ecx = c.esp + 0x24u;  // 0047C9F3 lea ecx, [esp+0x24]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 0047C9F7 mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011D640, 0x0047CA03);  // 0047C9FE call 0x0011D640
    goto loc_0047CC46;  // 0047CA03 jmp 0x0047CC46
loc_0047CA08:
    if (c.eax != 0x38B00Bu) goto loc_0047CA76;  // 0047CA0D jnz 0x0047CA76
    c.edi = R32(0x921D04u);  // 0047CA0F mov edi, [0x00921D04]
    if (c.edi != c.ebx) {  // 0047CA17 jz 0x0047CA1E
        c.edi = c.edi + 0x4u;  // 0047CA19 add edi, 0x04
        goto loc_0047CA20;  // 0047CA1C jmp 0x0047CA20
    }
    c.edi = 0u;  // 0047CA1E xor edi, edi
loc_0047CA20:
    Push(c, 0x7FA3D4u);  // 0047CA20 push 0x7FA3D4
    c.ecx = c.esp + 0x2Cu;  // 0047CA25 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0047CA2E);  // 0047CA29 call 0x0011EB50
    Push(c, c.eax);  // 0047CA2E push eax
    Push(c, c.esi);  // 0047CA2F push esi
    c.ecx = c.esp + 0x48u;  // 0047CA30 lea ecx, [esp+0x48]
    W8(c.esp + 0x98u, uint8_t(0x8u));  // 0047CA34 mov byte ptr [esp+0x98], 0x08
    CallAt(c, 0x004B1610, 0x0047CA41);  // 0047CA3C call 0x004B1610
    c.edx = R32(c.edi);  // 0047CA41 mov edx, [edi]
    c.eax = c.eax + 0x4u;  // 0047CA43 add eax, 0x04
    Push(c, c.eax);  // 0047CA46 push eax
    Push(c, c.ecx);  // 0047CA47 push ecx
    c.eax = c.esp;  // 0047CA48 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0047CA4A mov [esp+0x48], esp
    Push(c, 0x4675D0u);  // 0047CA4E push 0x4675D0
    Push(c, c.ebx);  // 0047CA53 push ebx
    Push(c, c.ebx);  // 0047CA54 push ebx
    Push(c, c.ebx);  // 0047CA55 push ebx
    Push(c, c.ebx);  // 0047CA56 push ebx
    W32(c.eax, c.edx);  // 0047CA57 mov [eax], edx
    CallAt(c, 0x0045B780, 0x0047CA5E);  // 0047CA59 call 0x0045B780
    c.esp = c.esp + 0x20u;  // 0047CA5E add esp, 0x20
    c.ecx = c.esp + 0x28u;  // 0047CA61 lea ecx, [esp+0x28]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 0047CA65 mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011D640, 0x0047CA71);  // 0047CA6C call 0x0011D640
    goto loc_0047CC46;  // 0047CA71 jmp 0x0047CC46
loc_0047CA76:
    if (c.eax != 0xC91154CCu) goto loc_0047CAE4;  // 0047CA7B jnz 0x0047CAE4
    c.edi = R32(0x921D04u);  // 0047CA7D mov edi, [0x00921D04]
    if (c.edi != c.ebx) {  // 0047CA85 jz 0x0047CA8C
        c.edi = c.edi + 0x4u;  // 0047CA87 add edi, 0x04
        goto loc_0047CA8E;  // 0047CA8A jmp 0x0047CA8E
    }
    c.edi = 0u;  // 0047CA8C xor edi, edi
loc_0047CA8E:
    Push(c, 0x7FA3D4u);  // 0047CA8E push 0x7FA3D4
    c.ecx = c.esp + 0x30u;  // 0047CA93 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0047CA9C);  // 0047CA97 call 0x0011EB50
    Push(c, c.eax);  // 0047CA9C push eax
    Push(c, c.esi);  // 0047CA9D push esi
    c.ecx = c.esp + 0x48u;  // 0047CA9E lea ecx, [esp+0x48]
    W8(c.esp + 0x98u, uint8_t(0x9u));  // 0047CAA2 mov byte ptr [esp+0x98], 0x09
    CallAt(c, 0x004B1610, 0x0047CAAF);  // 0047CAAA call 0x004B1610
    c.eax = c.eax + 0x4u;  // 0047CAAF add eax, 0x04
    Push(c, c.eax);  // 0047CAB2 push eax
    Push(c, c.ecx);  // 0047CAB3 push ecx
    c.ecx = R32(c.edi);  // 0047CAB4 mov ecx, [edi]
    c.eax = c.esp;  // 0047CAB6 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0047CAB8 mov [esp+0x48], esp
    Push(c, 0x4675D0u);  // 0047CABC push 0x4675D0
    Push(c, c.ebx);  // 0047CAC1 push ebx
    Push(c, c.ebx);  // 0047CAC2 push ebx
    Push(c, c.ebx);  // 0047CAC3 push ebx
    Push(c, c.ebx);  // 0047CAC4 push ebx
    W32(c.eax, c.ecx);  // 0047CAC5 mov [eax], ecx
    CallAt(c, 0x0045B780, 0x0047CACC);  // 0047CAC7 call 0x0045B780
    c.esp = c.esp + 0x20u;  // 0047CACC add esp, 0x20
    c.ecx = c.esp + 0x2Cu;  // 0047CACF lea ecx, [esp+0x2C]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 0047CAD3 mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011D640, 0x0047CADF);  // 0047CADA call 0x0011D640
    goto loc_0047CC46;  // 0047CADF jmp 0x0047CC46
loc_0047CAE4:
    if (c.eax != 0x6E35C4Cu) goto loc_0047CB52;  // 0047CAE9 jnz 0x0047CB52
    c.edi = R32(0x921D04u);  // 0047CAEB mov edi, [0x00921D04]
    if (c.edi != c.ebx) {  // 0047CAF3 jz 0x0047CAFA
        c.edi = c.edi + 0x4u;  // 0047CAF5 add edi, 0x04
        goto loc_0047CAFC;  // 0047CAF8 jmp 0x0047CAFC
    }
    c.edi = 0u;  // 0047CAFA xor edi, edi
loc_0047CAFC:
    Push(c, 0x7FA3A0u);  // 0047CAFC push 0x7FA3A0
    c.ecx = c.esp + 0x34u;  // 0047CB01 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0047CB0A);  // 0047CB05 call 0x0011EB50
    Push(c, c.eax);  // 0047CB0A push eax
    Push(c, c.esi);  // 0047CB0B push esi
    c.ecx = c.esp + 0x48u;  // 0047CB0C lea ecx, [esp+0x48]
    W8(c.esp + 0x98u, uint8_t(0xAu));  // 0047CB10 mov byte ptr [esp+0x98], 0x0A
    CallAt(c, 0x004B1610, 0x0047CB1D);  // 0047CB18 call 0x004B1610
    c.edx = R32(c.edi);  // 0047CB1D mov edx, [edi]
    c.eax = c.eax + 0x4u;  // 0047CB1F add eax, 0x04
    Push(c, c.eax);  // 0047CB22 push eax
    Push(c, c.ecx);  // 0047CB23 push ecx
    c.eax = c.esp;  // 0047CB24 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0047CB26 mov [esp+0x48], esp
    Push(c, 0x4675D0u);  // 0047CB2A push 0x4675D0
    Push(c, c.ebx);  // 0047CB2F push ebx
    Push(c, c.ebx);  // 0047CB30 push ebx
    Push(c, c.ebx);  // 0047CB31 push ebx
    Push(c, c.ebx);  // 0047CB32 push ebx
    W32(c.eax, c.edx);  // 0047CB33 mov [eax], edx
    CallAt(c, 0x0045B780, 0x0047CB3A);  // 0047CB35 call 0x0045B780
    c.esp = c.esp + 0x20u;  // 0047CB3A add esp, 0x20
    c.ecx = c.esp + 0x30u;  // 0047CB3D lea ecx, [esp+0x30]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 0047CB41 mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011D640, 0x0047CB4D);  // 0047CB48 call 0x0011D640
    goto loc_0047CC46;  // 0047CB4D jmp 0x0047CC46
loc_0047CB52:
    if (c.eax != 0x3A3184u) goto loc_0047CBC0;  // 0047CB57 jnz 0x0047CBC0
    c.edi = R32(0x921D04u);  // 0047CB59 mov edi, [0x00921D04]
    if (c.edi != c.ebx) {  // 0047CB61 jz 0x0047CB68
        c.edi = c.edi + 0x4u;  // 0047CB63 add edi, 0x04
        goto loc_0047CB6A;  // 0047CB66 jmp 0x0047CB6A
    }
    c.edi = 0u;  // 0047CB68 xor edi, edi
loc_0047CB6A:
    Push(c, 0x7FA390u);  // 0047CB6A push 0x7FA390
    c.ecx = c.esp + 0x38u;  // 0047CB6F lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0047CB78);  // 0047CB73 call 0x0011EB50
    Push(c, c.eax);  // 0047CB78 push eax
    Push(c, c.esi);  // 0047CB79 push esi
    c.ecx = c.esp + 0x48u;  // 0047CB7A lea ecx, [esp+0x48]
    W8(c.esp + 0x98u, uint8_t(0xBu));  // 0047CB7E mov byte ptr [esp+0x98], 0x0B
    CallAt(c, 0x004B1610, 0x0047CB8B);  // 0047CB86 call 0x004B1610
    c.eax = c.eax + 0x4u;  // 0047CB8B add eax, 0x04
    Push(c, c.eax);  // 0047CB8E push eax
    Push(c, c.ecx);  // 0047CB8F push ecx
    c.ecx = R32(c.edi);  // 0047CB90 mov ecx, [edi]
    c.eax = c.esp;  // 0047CB92 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0047CB94 mov [esp+0x48], esp
    Push(c, 0x4675D0u);  // 0047CB98 push 0x4675D0
    Push(c, c.ebx);  // 0047CB9D push ebx
    Push(c, c.ebx);  // 0047CB9E push ebx
    Push(c, c.ebx);  // 0047CB9F push ebx
    Push(c, c.ebx);  // 0047CBA0 push ebx
    W32(c.eax, c.ecx);  // 0047CBA1 mov [eax], ecx
    CallAt(c, 0x0045B780, 0x0047CBA8);  // 0047CBA3 call 0x0045B780
    c.esp = c.esp + 0x20u;  // 0047CBA8 add esp, 0x20
    c.ecx = c.esp + 0x34u;  // 0047CBAB lea ecx, [esp+0x34]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 0047CBAF mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011D640, 0x0047CBBB);  // 0047CBB6 call 0x0011D640
    goto loc_0047CC46;  // 0047CBBB jmp 0x0047CC46
loc_0047CBC0:
    if (c.eax != 0x6488A13u) goto loc_0047CC2B;  // 0047CBC5 jnz 0x0047CC2B
    c.edi = R32(0x921D04u);  // 0047CBC7 mov edi, [0x00921D04]
    if (c.edi != c.ebx) {  // 0047CBCF jz 0x0047CBD6
        c.edi = c.edi + 0x4u;  // 0047CBD1 add edi, 0x04
        goto loc_0047CBD8;  // 0047CBD4 jmp 0x0047CBD8
    }
    c.edi = 0u;  // 0047CBD6 xor edi, edi
loc_0047CBD8:
    Push(c, 0x7FA37Cu);  // 0047CBD8 push 0x7FA37C
    c.ecx = c.esp + 0x3Cu;  // 0047CBDD lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0047CBE6);  // 0047CBE1 call 0x0011EB50
    Push(c, c.eax);  // 0047CBE6 push eax
    Push(c, c.esi);  // 0047CBE7 push esi
    c.ecx = c.esp + 0x48u;  // 0047CBE8 lea ecx, [esp+0x48]
    W8(c.esp + 0x98u, uint8_t(0xCu));  // 0047CBEC mov byte ptr [esp+0x98], 0x0C
    CallAt(c, 0x004B1610, 0x0047CBF9);  // 0047CBF4 call 0x004B1610
    c.edx = R32(c.edi);  // 0047CBF9 mov edx, [edi]
    c.eax = c.eax + 0x4u;  // 0047CBFB add eax, 0x04
    Push(c, c.eax);  // 0047CBFE push eax
    Push(c, c.ecx);  // 0047CBFF push ecx
    c.eax = c.esp;  // 0047CC00 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0047CC02 mov [esp+0x48], esp
    Push(c, 0x4675D0u);  // 0047CC06 push 0x4675D0
    Push(c, c.ebx);  // 0047CC0B push ebx
    Push(c, c.ebx);  // 0047CC0C push ebx
    Push(c, c.ebx);  // 0047CC0D push ebx
    Push(c, c.ebx);  // 0047CC0E push ebx
    W32(c.eax, c.edx);  // 0047CC0F mov [eax], edx
    CallAt(c, 0x0045B780, 0x0047CC16);  // 0047CC11 call 0x0045B780
    c.esp = c.esp + 0x20u;  // 0047CC16 add esp, 0x20
    c.ecx = c.esp + 0x38u;  // 0047CC19 lea ecx, [esp+0x38]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 0047CC1D mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011D640, 0x0047CC29);  // 0047CC24 call 0x0011D640
    goto loc_0047CC46;  // 0047CC29 jmp 0x0047CC46
loc_0047CC2B:
    Push(c, 0x831F70u);  // 0047CC2B push 0x831F70
    Push(c, c.esi);  // 0047CC30 push esi
    c.ecx = c.esp + 0x48u;  // 0047CC31 lea ecx, [esp+0x48]
    CallAt(c, 0x004B1610, 0x0047CC3A);  // 0047CC35 call 0x004B1610
    c.eax = c.eax + 0x20u;  // 0047CC3A add eax, 0x20
    Push(c, c.eax);  // 0047CC3D push eax
    CallAt(c, 0x0011D7C0, 0x0047CC43);  // 0047CC3E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0047CC43 add esp, 0x08
loc_0047CC46:
    c.edx = R32(c.esp + 0x48u);  // 0047CC46 mov edx, [esp+0x48]
    c.esi = c.esi + 1u;  // 0047CC4A inc esi
    c.ebp = c.ebp + 0x24u;  // 0047CC4B add ebp, 0x24
    c.eax = 0u;  // 0047CC4E xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0047CC52 setl al
    W32(c.esp + 0x10u, c.ebp);  // 0047CC55 mov [esp+0x10], ebp
    c.edi = c.edx;  // 0047CC59 mov edi, edx
    if (c.eax != c.ebx) goto loc_0047C800;  // 0047CC5D jnz 0x0047C800
    c.ebp = R32(c.esp + 0x40u);  // 0047CC63 mov ebp, [esp+0x40]
loc_0047CC67:
    ua = c.ebp; ub = c.ebx;
    W32(c.esp + 0x90u, 0xFFFFFFFFu);  // 0047CC69 mov dword ptr [esp+0x90], 0xFFFFFFFF
    if (ua == ub) goto loc_0047CC9F;  // 0047CC74 jz 0x0047CC9F
    c.ebx = R32(c.esp + 0x40u);  // 0047CC76 mov ebx, [esp+0x40]
    c.eax = c.edi + c.edi * 8;  // 0047CC7A lea eax, [edi+edi*8]
    c.edi = c.ebp + c.eax * 4;  // 0047CC7D lea edi, [ebp+eax*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebp;  // 0047CC83 mov esi, ebp
    if (ua == ub) goto loc_0047CC96;  // 0047CC85 jz 0x0047CC96
loc_0047CC87:
    c.ecx = c.esi + 0x20u;  // 0047CC87 lea ecx, [esi+0x20]
    CallAt(c, 0x0011D640, 0x0047CC8F);  // 0047CC8A call 0x0011D640
    c.esi = c.esi + 0x24u;  // 0047CC8F add esi, 0x24
    if (c.esi != c.edi) goto loc_0047CC87;  // 0047CC94 jnz 0x0047CC87
loc_0047CC96:
    Push(c, c.ebx);  // 0047CC96 push ebx
    CallAt(c, 0x002F5E10, 0x0047CC9C);  // 0047CC97 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0047CC9C add esp, 0x04
loc_0047CC9F:
    c.ecx = R32(c.esp + 0x88u);  // 0047CC9F mov ecx, [esp+0x88]
    c.edi = Pop(c);  // 0047CCA6 pop edi
    c.esi = Pop(c);  // 0047CCA7 pop esi
    c.ebp = Pop(c);  // 0047CCA8 pop ebp
    W32(c.fs_base, c.ecx);  // 0047CCA9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047CCB0 pop ebx
    c.esp = c.esp + 0x84u;  // 0047CCB1 add esp, 0x84
    return Ret(c);  // 0047CCB7 ret
}

// BroLvl_oran_GetTime_ScrIface_Jump9E8 (0048BBB0): calls the script interface's GScr_GetTime, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, BroLvl_oran_ReserveEntries24 (4 times), Scr_Free, Vector24_At_ORAN, DynArray_ReserveIntNeg1_PROLOGUE, BroLvl_oran_StartThread489870_Default, ScrField_1E04C0EB_ORAN, Vector24_At_ORAN, ScrField_16257847_ORAN, ScrField_19C98AF3_ORAN, ScrIface_Jump9E8, ScriptKeyTable_GetString, Scr_StartThreadFunctor1, Vector24_At_ORAN (3 times), DynArray_Resize (2 times), the script interface's GScr_IsAlive, BroLvl_prologue_DynArray_At_Resize, ScrField_19C98AF3_ORAN, BroLvl_prologue_DynArray_At_Resize, ScrField_C4DEF844_ORAN, ScrIface_Call238, Vector24_At_ORAN, BroLvl_prologue_DynArrayIntNeg1_At, BroLvl_prologue_DynArray_At_Resize, BroLvl_oran_StartThread489870, BroLvl_prologue_DynArray_At_Resize, ScrField_16257847_ORAN, BroLvl_prologue_DynArray_At_Resize, ScrField_19C98AF3_ORAN, BroLvl_prologue_DynArray_At_Resize, BroLvl_oran_GetEntKeyD5C6FAD0, ScrField_1E04C0EB_ORAN, BroLvl_prologue_DynArray_At_Resize, ScrField_1E04C0EB_ORAN, Scr_StartThreadFunctor1, BroLvl_prologue_DynArray_At_Resize, Vector24_At_ORAN (2 times), BroLvl_oran_ReserveEntries24, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrField_19C98AF3_ORAN, ScrIface_Jump9E8, ScriptKeyTable_GetString, Scr_StartThreadFunctor1, BroLvl_oran_ReserveEntries24 (3 times), DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, ScrField_19C98AF3_ORAN, BroLvl_prologue_DynArray_At_Resize, ScrField_C4DEF844_ORAN, the script interface's Scr_RandomFloatRange, Vector24_At_ORAN, BroLvl_prologue_DynArrayIntNeg1_At, BroLvl_prologue_DynArray_At_Resize, BroLvl_oran_StartThread489870, BroLvl_prologue_DynArray_At_Resize, ScrField_19C98AF3_ORAN, BroLvl_prologue_DynArray_At_Resize, BroLvl_oran_GetEntKeyD5C6FAD0, Scr_StartThreadFunctor1, BroLvl_prologue_DynArray_At_Resize, Vector24_At_ORAN (2 times); sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_GetTime_ScrIface_Jump9E8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0048BBB0 push 0xFFFFFFFF
    Push(c, 0x34150Fu);  // 0048BBB2 push 0x34150F
    c.eax = R32(c.fs_base);  // 0048BBB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048BBBD push eax
    W32(c.fs_base, c.esp);  // 0048BBBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0048BBC5 sub esp, 0x0C
    Push(c, c.ebx);  // 0048BBC8 push ebx
    Push(c, c.ebp);  // 0048BBC9 push ebp
    Push(c, c.esi);  // 0048BBCA push esi
    Push(c, c.edi);  // 0048BBCB push edi
    c.ebp = 0u;  // 0048BBCC xor ebp, ebp
    W32(c.esp + 0x24u, c.ebp);  // 0048BBCE mov [esp+0x24], ebp
    CallAt(c, R32(0x9223C4u), 0x0048BBD8);  // 0048BBD2 call [0x009223C4]
    W32(c.esp + 0x10u, c.eax);  // 0048BBD8 mov [esp+0x10], eax
    c.eax = R32(c.esp + 0x30u);  // 0048BBDC mov eax, [esp+0x30]
    Push(c, c.eax);  // 0048BBE0 push eax
    CallAt(c, 0x0011DB20, 0x0048BBE6);  // 0048BBE1 call 0x0011DB20
    c.esi = c.eax;  // 0048BBE6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0048BBE8 add esp, 0x04
    if (c.esi == c.ebp) {  // 0048BBED jnz 0x0048BBF4
        c.esi = 0x922E94u;  // 0048BBEF mov esi, 0x922E94
    }
    Push(c, 0x19C98AF3u);  // 0048BBF4 push 0x19C98AF3
    c.ecx = c.esi;  // 0048BBF9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0048BC00);  // 0048BBFB call 0x0011DB70
    if (c.eax == c.ebp) {  // 0048BC02 jnz 0x0048BC1F
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0048BC04 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.ecx & 0xFF)));  // 0048BC0A mov byte ptr [esp+0x14], cl
        c.edx = R32(c.esp + 0x14u);  // 0048BC0E mov edx, [esp+0x14]
        Push(c, c.edx);  // 0048BC12 push edx
        Push(c, 0x19C98AF3u);  // 0048BC13 push 0x19C98AF3
        c.ecx = c.esi;  // 0048BC18 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0048BC1F);  // 0048BC1A call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x1u) {  // 0048BC22 jnz 0x0048BC2F
        c.eax = R32(c.esp + 0x34u);  // 0048BC24 mov eax, [esp+0x34]
        goto loc_0048BD86;  // 0048BC2A jmp 0x0048BD86
    }
    c.ecx = R32(0x921D04u);  // 0048BC2F mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x8A8u);  // 0048BC35 mov eax, [ecx+0x8A8]
    c.edx = 0u;  // 0048BC3B xor edx, edx
    c.edi = 0u;  // 0048BC3D xor edi, edi
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0048BC41 setnle dl
    c.eax = c.edx;  // 0048BC44 mov eax, edx
    if (c.eax == c.ebp) goto loc_0048BD80;  // 0048BC48 jz 0x0048BD80
    c.esi = 0x1u;  // 0048BC4E mov esi, 0x01
    goto loc_0048BC60;  // 0048BC53 jmp 0x0048BC60
loc_0048BC60:
    c.eax = R32(c.ecx + 0x8A8u);  // 0048BC60 mov eax, [ecx+0x8A8]
    ua = c.edi; ub = c.eax;
    c.ebx = c.ecx + 0x8A0u;  // 0048BC68 lea ebx, [ecx+0x8A0]
    if (ua >= ub) {  // 0048BC6E jb 0x0048BC82
        c.eax = c.esi + 0x3u;  // 0048BC70 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0048BC73 push eax
        Push(c, c.esi);  // 0048BC74 push esi
        c.ecx = c.ebx;  // 0048BC75 mov ecx, ebx
        CallAt(c, 0x004B1AD0, 0x0048BC7C);  // 0048BC77 call 0x004B1AD0
        c.ecx = R32(0x921D04u);  // 0048BC7C mov ecx, [0x00921D04]
    }
    c.eax = R32(c.ebx);  // 0048BC82 mov eax, [ebx]
    c.edx = R32(0x8C6240u);  // 0048BC84 mov edx, [0x008C6240]
    c.ebx = R32(c.esp + 0x10u);  // 0048BC8A mov ebx, [esp+0x10]
    c.eax = c.eax + c.ebp;  // 0048BC8E add eax, ebp
    c.eax = R32(c.eax + 0x10u);  // 0048BC90 mov eax, [eax+0x10]
    c.eax = c.eax + c.edx;  // 0048BC93 add eax, edx
    c.edx = 0u;  // 0048BC95 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048BC99 setl dl
    c.eax = c.edx;  // 0048BC9C mov eax, edx
    if (c.eax == 0) {  // 0048BCA0 jnz 0x0048BD64
        c.eax = R32(c.ecx + 0x8A8u);  // 0048BCA6 mov eax, [ecx+0x8A8]
        ua = c.edi; ub = c.eax;
        c.ebx = c.ecx + 0x8A0u;  // 0048BCAE lea ebx, [ecx+0x8A0]
        if (ua >= ub) {  // 0048BCB4 jb 0x0048BCC8
            c.eax = c.esi + 0x3u;  // 0048BCB6 lea eax, [esi+0x03]
            Push(c, c.eax);  // 0048BCB9 push eax
            Push(c, c.esi);  // 0048BCBA push esi
            c.ecx = c.ebx;  // 0048BCBB mov ecx, ebx
            CallAt(c, 0x004B1AD0, 0x0048BCC2);  // 0048BCBD call 0x004B1AD0
            c.ecx = R32(0x921D04u);  // 0048BCC2 mov ecx, [0x00921D04]
        }
        c.eax = R32(c.ebx);  // 0048BCC8 mov eax, [ebx]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x44u)));  // 0048BCCA mov dl, byte ptr [esp+0x44]
        SetLow8(c.ebx, uint32_t(R8(c.eax + c.ebp * 1 + 0xCu)));  // 0048BCCE mov bl, byte ptr [eax+ebp*1+0x0C]
        c.eax = c.eax + c.ebp;  // 0048BCD2 add eax, ebp
        if ((c.ebx & 0xFF) != (c.edx & 0xFF)) {  // 0048BCD6 jz 0x0048BD1E
            c.eax = R32(c.ecx + 0x8A8u);  // 0048BCD8 mov eax, [ecx+0x8A8]
            ua = c.edi; ub = c.eax;
            c.ebx = c.ecx + 0x8A0u;  // 0048BCE0 lea ebx, [ecx+0x8A0]
            if (ua >= ub) {  // 0048BCE6 jb 0x0048BCFA
                c.eax = c.esi + 0x3u;  // 0048BCE8 lea eax, [esi+0x03]
                Push(c, c.eax);  // 0048BCEB push eax
                Push(c, c.esi);  // 0048BCEC push esi
                c.ecx = c.ebx;  // 0048BCED mov ecx, ebx
                CallAt(c, 0x004B1AD0, 0x0048BCF4);  // 0048BCEF call 0x004B1AD0
                c.ecx = R32(0x921D04u);  // 0048BCF4 mov ecx, [0x00921D04]
            }
            c.eax = R32(c.ebx);  // 0048BCFA mov eax, [ebx]
            c.edx = R32(0x8C6244u);  // 0048BCFC mov edx, [0x008C6244]
            c.ebx = R32(c.esp + 0x10u);  // 0048BD02 mov ebx, [esp+0x10]
            c.eax = c.eax + c.ebp;  // 0048BD06 add eax, ebp
            c.eax = R32(c.eax + 0x10u);  // 0048BD08 mov eax, [eax+0x10]
            c.eax = c.eax + c.edx;  // 0048BD0B add eax, edx
            c.edx = 0u;  // 0048BD0D xor edx, edx
            SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048BD11 setl dl
            c.eax = c.edx;  // 0048BD14 mov eax, edx
            if (c.eax != 0) goto loc_0048BDB5;  // 0048BD18 jnz 0x0048BDB5
        }
        c.eax = R32(c.ecx + 0x8A8u);  // 0048BD1E mov eax, [ecx+0x8A8]
        ua = c.edi; ub = c.eax;
        c.ebx = c.ecx + 0x8A0u;  // 0048BD26 lea ebx, [ecx+0x8A0]
        if (ua >= ub) {  // 0048BD2C jb 0x0048BD40
            c.eax = c.esi + 0x3u;  // 0048BD2E lea eax, [esi+0x03]
            Push(c, c.eax);  // 0048BD31 push eax
            Push(c, c.esi);  // 0048BD32 push esi
            c.ecx = c.ebx;  // 0048BD33 mov ecx, ebx
            CallAt(c, 0x004B1AD0, 0x0048BD3A);  // 0048BD35 call 0x004B1AD0
            c.ecx = R32(0x921D04u);  // 0048BD3A mov ecx, [0x00921D04]
        }
        c.eax = R32(c.ebx);  // 0048BD40 mov eax, [ebx]
        c.edx = R32(0x8C6248u);  // 0048BD42 mov edx, [0x008C6248]
        c.ebx = R32(c.esp + 0x10u);  // 0048BD48 mov ebx, [esp+0x10]
        c.eax = c.eax + c.ebp;  // 0048BD4C add eax, ebp
        c.eax = R32(c.eax + 0x10u);  // 0048BD4E mov eax, [eax+0x10]
        c.eax = c.eax + c.edx;  // 0048BD51 add eax, edx
        c.edx = 0u;  // 0048BD53 xor edx, edx
        SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0048BD57 setl dl
        c.eax = c.edx;  // 0048BD5A mov eax, edx
        if (c.eax != 0) goto loc_0048C189;  // 0048BD5E jnz 0x0048C189
    }
    c.eax = R32(c.ecx + 0x8A8u);  // 0048BD64 mov eax, [ecx+0x8A8]
    c.edi = c.edi + 1u;  // 0048BD6A inc edi
    c.edx = 0u;  // 0048BD6B xor edx, edx
    c.esi = c.esi + 1u;  // 0048BD6D inc esi
    c.ebp = c.ebp + 0x18u;  // 0048BD6E add ebp, 0x18
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 0048BD73 setl dl
    c.eax = c.edx;  // 0048BD76 mov eax, edx
    if (c.eax != 0) goto loc_0048BC60;  // 0048BD7A jnz 0x0048BC60
loc_0048BD80:
    c.eax = R32(c.esp + 0x34u);  // 0048BD80 mov eax, [esp+0x34]
loc_0048BD86:
    c.esi = R32(c.esp + 0x2Cu);  // 0048BD86 mov esi, [esp+0x2C]
    W8(c.esi, uint8_t(0x0u));  // 0048BD8A mov byte ptr [esi], 0x00
loc_0048BD8D:
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0048BD8D mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (c.eax != 0) {  // 0048BD95 jz 0x0048BDA0 (every way in tests eax, which nothing changes after)
        Push(c, c.eax);  // 0048BD97 push eax
        CallAt(c, 0x002F5E10, 0x0048BD9D);  // 0048BD98 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0048BD9D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0048BDA0 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0048BDA4 pop edi
    c.eax = c.esi;  // 0048BDA5 mov eax, esi
    c.esi = Pop(c);  // 0048BDA7 pop esi
    c.ebp = Pop(c);  // 0048BDA8 pop ebp
    W32(c.fs_base, c.ecx);  // 0048BDA9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048BDB0 pop ebx
    c.esp = c.esp + 0x18u;  // 0048BDB1 add esp, 0x18
    return Ret(c);  // 0048BDB4 ret
loc_0048BDB5:
    Push(c, c.edi);  // 0048BDB5 push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048BDB6 add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048BDC1);  // 0048BDBC call 0x004B1CF0
    c.esi = c.eax;  // 0048BDC1 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0048BDC3 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0048BDC8 jnbe 0x0048BDD5
        Push(c, 0x4u);  // 0048BDCA push 0x04
        Push(c, 0x1u);  // 0048BDCC push 0x01
        c.ecx = c.esi;  // 0048BDCE mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x0048BDD5);  // 0048BDD0 call 0x0045C4A0
    }
    c.eax = R32(c.esi);  // 0048BDD5 mov eax, [esi]
    c.eax = R32(c.eax);  // 0048BDD7 mov eax, [eax]
    c.ebx = R32(c.esp + 0x30u);  // 0048BDD9 mov ebx, [esp+0x30]
    Push(c, c.eax);  // 0048BDDD push eax
    Push(c, c.ecx);  // 0048BDDE push ecx
    c.eax = c.esp;  // 0048BDDF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048BDE1 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 0048BDE5 mov [eax], ebx
    CallAt(c, 0x0048AD20, 0x0048BDEC);  // 0048BDE7 call 0x0048AD20
    c.esp = c.esp + 0x4u;  // 0048BDEC add esp, 0x04
    c.eax = c.esp;  // 0048BDEF mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048BDF1 mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048BDF5 mov [eax], ebx
    CallAt(c, 0x00470010, 0x0048BDFC);  // 0048BDF7 call 0x00470010
    c.ecx = R32(0x921D04u);  // 0048BDFC mov ecx, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 0048BE02 add esp, 0x04
    Push(c, c.edi);  // 0048BE05 push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048BE06 add ecx, 0x8A0
    c.esi = c.eax;  // 0048BE0C mov esi, eax
    CallAt(c, 0x004B1CF0, 0x0048BE13);  // 0048BE0E call 0x004B1CF0
    c.ecx = R32(c.eax + 0x14u);  // 0048BE13 mov ecx, [eax+0x14]
    Push(c, c.ecx);  // 0048BE16 push ecx
    c.eax = c.esp;  // 0048BE17 mov eax, esp
    W32(c.esi, c.ecx);  // 0048BE19 mov [esi], ecx
    W32(c.esp + 0x34u, c.esp);  // 0048BE1B mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048BE1F mov [eax], ebx
    CallAt(c, 0x00470610, 0x0048BE26);  // 0048BE21 call 0x00470610
    W8(c.eax, uint8_t(0x1u));  // 0048BE26 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0048BE29 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048BE2B mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048BE2F mov [eax], ebx
    CallAt(c, 0x004702E0, 0x0048BE36);  // 0048BE31 call 0x004702E0
    Push(c, c.edi);  // 0048BE36 push edi
    c.edx = c.esp + 0x38u;  // 0048BE37 lea edx, [esp+0x38]
    Push(c, 0x7FAC8Cu);  // 0048BE3B push 0x7FAC8C
    Push(c, c.edx);  // 0048BE40 push edx
    W8(c.eax, uint8_t(0x1u));  // 0048BE41 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048BE49);  // 0048BE44 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048BE49 add esp, 0x10
    Push(c, c.eax);  // 0048BE4C push eax
    Push(c, c.ebx);  // 0048BE4D push ebx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0048BE4E mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011DB20, 0x0048BE58);  // 0048BE53 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048BE58 add esp, 0x04
    if (c.eax == 0) {  // 0048BE5D jnz 0x0048BE64
        c.eax = 0x922E94u;  // 0048BE5F mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048BE64 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048BE69 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048BE70);  // 0048BE6B call 0x00458DA0
    c.ecx = c.eax;  // 0048BE70 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048BE77);  // 0048BE72 call 0x0011D600
    c.ecx = c.esp + 0x30u;  // 0048BE77 lea ecx, [esp+0x30]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048BE7B mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048BE85);  // 0048BE80 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 0048BE85 mov al, byte ptr [esp+0x44]
    if ((c.eax & 0xFF) == uint32_t(R8(0x921D18u))) {  // 0048BE8F jnz 0x0048BEAF
        Push(c, c.ecx);  // 0048BE91 push ecx
        c.eax = c.esp;  // 0048BE92 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 0048BE94 mov [esp+0x34], esp
        Push(c, 0x46BAA0u);  // 0048BE98 push 0x46BAA0
        Push(c, 0x0u);  // 0048BE9D push 0x00
        Push(c, 0x0u);  // 0048BE9F push 0x00
        Push(c, 0x0u);  // 0048BEA1 push 0x00
        Push(c, 0x0u);  // 0048BEA3 push 0x00
        W32(c.eax, c.ebx);  // 0048BEA5 mov [eax], ebx
        CallAt(c, 0x0011A910, 0x0048BEAC);  // 0048BEA7 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048BEAC add esp, 0x18
    }
    c.ecx = R32(0x921D04u);  // 0048BEAF mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048BEB5 push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048BEB6 add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048BEC1);  // 0048BEBC call 0x004B1CF0
    W32(c.eax + 0x14u, c.ebx);  // 0048BEC1 mov [eax+0x14], ebx
    c.ecx = R32(0x921D04u);  // 0048BEC4 mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048BECA push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048BECB add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048BED6);  // 0048BED1 call 0x004B1CF0
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x44u)));  // 0048BED6 mov cl, byte ptr [esp+0x44]
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0048BEDA mov byte ptr [eax+0x0C], cl
    c.ecx = R32(0x921D04u);  // 0048BEDD mov ecx, [0x00921D04]
    c.edx = R32(0x8C6244u);  // 0048BEE3 mov edx, [0x008C6244]
    c.eax = R32(c.esp + 0x10u);  // 0048BEE9 mov eax, [esp+0x10]
    Push(c, c.edi);  // 0048BEED push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048BEEE add ecx, 0x8A0
    c.esi = c.eax + c.edx * 2;  // 0048BEF4 lea esi, [eax+edx*2]
    CallAt(c, 0x004B1CF0, 0x0048BEFC);  // 0048BEF7 call 0x004B1CF0
    c.edx = R32(c.esp + 0x3Cu);  // 0048BEFC mov edx, [esp+0x3C]
    W32(c.eax + 0x10u, c.esi);  // 0048BF00 mov [eax+0x10], esi
    c.esi = R32(c.esp + 0x40u);  // 0048BF03 mov esi, [esp+0x40]
    c.esi = c.esi + 1u;  // 0048BF07 inc esi
    c.eax = 0u;  // 0048BF08 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048BF0C setl al
    if (c.eax == 0) goto loc_0048C177;  // 0048BF11 jz 0x0048C177
    c.ecx = c.esi + 0x1u;  // 0048BF17 lea ecx, [esi+0x01]
    W32(c.esp + 0x30u, c.ecx);  // 0048BF1A mov [esp+0x30], ecx
    c.edi = c.edi;  // 0048BF1E mov edi, edi
loc_0048BF20:
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048BF24 jb 0x0048BF38
        c.eax = R32(c.esp + 0x30u);  // 0048BF26 mov eax, [esp+0x30]
        c.ecx = c.eax + 0x3u;  // 0048BF2A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0048BF2D push ecx
        Push(c, c.eax);  // 0048BF2E push eax
        c.ecx = c.esp + 0x3Cu;  // 0048BF2F lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048BF38);  // 0048BF33 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x34u);  // 0048BF38 mov edx, [esp+0x34]
    c.eax = R32(c.edx + c.esi * 4);  // 0048BF3C mov eax, [edx+esi*4]
    c.ebp = c.edx + c.esi * 4;  // 0048BF3F lea ebp, [edx+esi*4]
    Push(c, c.eax);  // 0048BF42 push eax
    CallAt(c, R32(0x922214u), 0x0048BF49);  // 0048BF43 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0048BF49 add esp, 0x04
    if (c.eax == 0) goto loc_0048BFC6;  // 0048BF4E jz 0x0048BFC6
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048BF54 jb 0x0048BF6F
        c.eax = R32(c.esp + 0x30u);  // 0048BF56 mov eax, [esp+0x30]
        c.ecx = c.eax + 0x3u;  // 0048BF5A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0048BF5D push ecx
        Push(c, c.eax);  // 0048BF5E push eax
        c.ecx = c.esp + 0x3Cu;  // 0048BF5F lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048BF68);  // 0048BF63 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 0048BF68 mov edx, [esp+0x34]
        c.ebp = c.edx + c.esi * 4;  // 0048BF6C lea ebp, [edx+esi*4]
    }
    c.ebp = R32(c.ebp);  // 0048BF6F mov ebp, [ebp]
    Push(c, c.ebp);  // 0048BF72 push ebp
    CallAt(c, R32(0x922210u), 0x0048BF79);  // 0048BF73 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0048BF79 add esp, 0x04
    if (c.eax == 0) goto loc_0048BFC6;  // 0048BF7E jz 0x0048BFC6
    Push(c, c.esi);  // 0048BF80 push esi
    c.ecx = c.esp + 0x38u;  // 0048BF81 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048BF8A);  // 0048BF85 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048BF8A mov eax, [eax]
    Push(c, c.ecx);  // 0048BF8C push ecx
    c.ecx = c.esp;  // 0048BF8D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048BF8F mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 0048BF93 mov [ecx], eax
    CallAt(c, 0x004702E0, 0x0048BF9A);  // 0048BF95 call 0x004702E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048BF9A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048BF9C add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0048BFC6;  // 0048BFA1 jnz 0x0048BFC6
    Push(c, c.esi);  // 0048BFA3 push esi
    c.ecx = c.esp + 0x38u;  // 0048BFA4 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048BFAD);  // 0048BFA8 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048BFAD mov edx, [eax]
    Push(c, c.ecx);  // 0048BFAF push ecx
    c.ecx = c.esp;  // 0048BFB0 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048BFB2 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0048BFB6 mov [ecx], edx
    CallAt(c, 0x00470660, 0x0048BFBD);  // 0048BFB8 call 0x00470660
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048BFBD mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048BFBF add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0048BFF5;  // 0048BFC4 jz 0x0048BFF5
loc_0048BFC6:
    c.ebp = R32(c.esp + 0x30u);  // 0048BFC6 mov ebp, [esp+0x30]
    c.edx = R32(c.esp + 0x3Cu);  // 0048BFCA mov edx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 0048BFCE inc esi
    c.ebp = c.ebp + 1u;  // 0048BFCF inc ebp
    c.eax = 0u;  // 0048BFD0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048BFD4 setl al
    W32(c.esp + 0x30u, c.ebp);  // 0048BFD7 mov [esp+0x30], ebp
    if (c.eax != 0) goto loc_0048BF20;  // 0048BFDD jnz 0x0048BF20
    c.esi = R32(c.esp + 0x2Cu);  // 0048BFE3 mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048BFE7 mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048BFEB mov byte ptr [esi], 0x01
    goto loc_0048BD8D;  // 0048BFF0 jmp 0x0048BD8D
loc_0048BFF5:
    c.eax = R32(0x8C6254u);  // 0048BFF5 mov eax, [0x008C6254]
    c.ecx = R32(0x8C6250u);  // 0048BFFA mov ecx, [0x008C6250]
    Push(c, c.eax);  // 0048C000 push eax
    Push(c, c.ecx);  // 0048C001 push ecx
    CallAt(c, 0x0011A5D0, 0x0048C007);  // 0048C002 call 0x0011A5D0
    c.esp = c.esp + 0x4u;  // 0048C007 add esp, 0x04
    c.eax = c.esp;  // 0048C00A mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C00C mov [esp+0x34], esp
    FstpF(c, c.eax);  // 0048C010 fstp [eax]
    c.ecx = R32(0x921D04u);  // 0048C012 mov ecx, [0x00921D04]
    Push(c, 0x1u);  // 0048C018 push 0x01
    Push(c, c.edi);  // 0048C01A push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048C01B add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048C026);  // 0048C021 call 0x004B1CF0
    c.ecx = c.eax;  // 0048C026 mov ecx, eax
    CallAt(c, 0x0045CEE0, 0x0048C02D);  // 0048C028 call 0x0045CEE0
    c.edx = R32(c.eax);  // 0048C02D mov edx, [eax]
    Push(c, c.edx);  // 0048C02F push edx
    Push(c, c.esi);  // 0048C030 push esi
    c.ecx = c.esp + 0x40u;  // 0048C031 lea ecx, [esp+0x40]
    CallAt(c, 0x0045CB70, 0x0048C03A);  // 0048C035 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048C03A mov eax, [eax]
    Push(c, c.ecx);  // 0048C03C push ecx
    c.ecx = c.esp;  // 0048C03D mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0048C03F mov [esp+0x3C], esp
    W32(c.ecx, c.eax);  // 0048C043 mov [ecx], eax
    CallAt(c, 0x0048AAE0, 0x0048C04A);  // 0048C045 call 0x0048AAE0
    c.esp = c.esp + 0xCu;  // 0048C04A add esp, 0x0C
    Push(c, c.esi);  // 0048C04D push esi
    c.ecx = c.esp + 0x38u;  // 0048C04E lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C057);  // 0048C052 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048C057 mov edx, [eax]
    Push(c, c.ecx);  // 0048C059 push ecx
    c.ecx = c.esp;  // 0048C05A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C05C mov [esp+0x34], esp
    W32(c.ecx, c.edx);  // 0048C060 mov [ecx], edx
    CallAt(c, 0x00470610, 0x0048C067);  // 0048C062 call 0x00470610
    c.esp = c.esp + 0x4u;  // 0048C067 add esp, 0x04
    Push(c, c.esi);  // 0048C06A push esi
    c.ecx = c.esp + 0x38u;  // 0048C06B lea ecx, [esp+0x38]
    W8(c.eax, uint8_t(0x1u));  // 0048C06F mov byte ptr [eax], 0x01
    CallAt(c, 0x0045CB70, 0x0048C077);  // 0048C072 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048C077 mov eax, [eax]
    Push(c, c.ecx);  // 0048C079 push ecx
    c.ecx = c.esp;  // 0048C07A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C07C mov [esp+0x34], esp
    W32(c.ecx, c.eax);  // 0048C080 mov [ecx], eax
    CallAt(c, 0x004702E0, 0x0048C087);  // 0048C082 call 0x004702E0
    Push(c, c.edi);  // 0048C087 push edi
    c.ecx = c.esp + 0x38u;  // 0048C088 lea ecx, [esp+0x38]
    Push(c, 0x7FAC8Cu);  // 0048C08C push 0x7FAC8C
    Push(c, c.ecx);  // 0048C091 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0048C092 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048C09A);  // 0048C095 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048C09A add esp, 0x10
    Push(c, c.eax);  // 0048C09D push eax
    Push(c, c.esi);  // 0048C09E push esi
    c.ecx = c.esp + 0x3Cu;  // 0048C09F lea ecx, [esp+0x3C]
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 0048C0A3 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0045CB70, 0x0048C0AD);  // 0048C0A8 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048C0AD mov edx, [eax]
    Push(c, c.ecx);  // 0048C0AF push ecx
    c.ecx = c.esp;  // 0048C0B0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048C0B2 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 0048C0B6 mov [ecx], edx
    CallAt(c, 0x0046FFE0, 0x0048C0BD);  // 0048C0B8 call 0x0046FFE0
    c.esp = c.esp + 0x4u;  // 0048C0BD add esp, 0x04
    c.ecx = c.eax;  // 0048C0C0 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048C0C7);  // 0048C0C2 call 0x0011D600
    c.ecx = c.esp + 0x30u;  // 0048C0C7 lea ecx, [esp+0x30]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048C0CB mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048C0D5);  // 0048C0D0 call 0x0011D640
    Push(c, c.ecx);  // 0048C0D5 push ecx
    c.eax = c.esp;  // 0048C0D6 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C0D8 mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048C0DC mov [eax], ebx
    CallAt(c, 0x00470010, 0x0048C0E3);  // 0048C0DE call 0x00470010
    c.esp = c.esp + 0x4u;  // 0048C0E3 add esp, 0x04
    c.ebp = c.eax;  // 0048C0E6 mov ebp, eax
    Push(c, c.esi);  // 0048C0E8 push esi
    c.ecx = c.esp + 0x38u;  // 0048C0E9 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C0F2);  // 0048C0ED call 0x0045CB70
    c.eax = R32(c.eax);  // 0048C0F2 mov eax, [eax]
    Push(c, c.ecx);  // 0048C0F4 push ecx
    c.ecx = c.esp;  // 0048C0F5 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C0F7 mov [esp+0x34], esp
    W32(c.ecx, c.eax);  // 0048C0FB mov [ecx], eax
    CallAt(c, 0x00470010, 0x0048C102);  // 0048C0FD call 0x00470010
    c.ecx = R32(c.ebp);  // 0048C102 mov ecx, [ebp]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x48u)));  // 0048C105 mov dl, byte ptr [esp+0x48]
    W32(c.eax, c.ecx);  // 0048C109 mov [eax], ecx
    SetLow8(c.eax, uint32_t(R8(0x921D18u)));  // 0048C10B mov al, byte ptr [0x00921D18]
    c.esp = c.esp + 0x4u;  // 0048C110 add esp, 0x04
    if ((c.edx & 0xFF) == (c.eax & 0xFF)) {  // 0048C115 jnz 0x0048C135
        Push(c, c.ecx);  // 0048C117 push ecx
        c.eax = c.esp;  // 0048C118 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 0048C11A mov [esp+0x34], esp
        Push(c, 0x46BAA0u);  // 0048C11E push 0x46BAA0
        Push(c, 0x0u);  // 0048C123 push 0x00
        Push(c, 0x0u);  // 0048C125 push 0x00
        Push(c, 0x0u);  // 0048C127 push 0x00
        Push(c, 0x0u);  // 0048C129 push 0x00
        W32(c.eax, c.ebx);  // 0048C12B mov [eax], ebx
        CallAt(c, 0x0011A910, 0x0048C132);  // 0048C12D call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048C132 add esp, 0x18
    }
    Push(c, c.esi);  // 0048C135 push esi
    c.ecx = c.esp + 0x38u;  // 0048C136 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C13F);  // 0048C13A call 0x0045CB70
    c.ecx = R32(0x921D04u);  // 0048C13F mov ecx, [0x00921D04]
    c.esi = R32(c.eax);  // 0048C145 mov esi, [eax]
    Push(c, c.edi);  // 0048C147 push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048C148 add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048C153);  // 0048C14E call 0x004B1CF0
    c.ecx = R32(c.esp + 0x10u);  // 0048C153 mov ecx, [esp+0x10]
    W32(c.eax + 0x14u, c.esi);  // 0048C157 mov [eax+0x14], esi
    c.eax = R32(0x8C6244u);  // 0048C15A mov eax, [0x008C6244]
    c.esi = c.ecx + c.eax * 2;  // 0048C15F lea esi, [ecx+eax*2]
    c.ecx = R32(0x921D04u);  // 0048C162 mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048C168 push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048C169 add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048C174);  // 0048C16F call 0x004B1CF0
    W32(c.eax + 0x10u, c.esi);  // 0048C174 mov [eax+0x10], esi
loc_0048C177:
    c.esi = R32(c.esp + 0x2Cu);  // 0048C177 mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048C17B mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048C17F mov byte ptr [esi], 0x01
    goto loc_0048BD8D;  // 0048C184 jmp 0x0048BD8D
loc_0048C189:
    c.eax = R32(c.ecx + 0x8A8u);  // 0048C189 mov eax, [ecx+0x8A8]
    ua = c.edi; ub = c.eax;
    c.esi = c.ecx + 0x8A0u;  // 0048C191 lea esi, [ecx+0x8A0]
    if (ua >= ub) {  // 0048C197 jb 0x0048C1A8
        c.edx = c.edi + 0x4u;  // 0048C199 lea edx, [edi+0x04]
        Push(c, c.edx);  // 0048C19C push edx
        c.eax = c.edi + 0x1u;  // 0048C19D lea eax, [edi+0x01]
        Push(c, c.eax);  // 0048C1A0 push eax
        c.ecx = c.esi;  // 0048C1A1 mov ecx, esi
        CallAt(c, 0x004B1AD0, 0x0048C1A8);  // 0048C1A3 call 0x004B1AD0
    }
    c.esi = R32(c.esi);  // 0048C1A8 mov esi, [esi]
    c.ebp = c.edi + c.edi * 2;  // 0048C1AA lea ebp, [edi+edi*2]
    c.ebp = c.ebp << 3u;  // 0048C1AD shl ebp, 0x03
    c.eax = R32(c.esi + c.ebp * 1 + 0x8u);  // 0048C1B0 mov eax, [esi+ebp*1+0x08]
    c.esi = c.esi + c.ebp;  // 0048C1B4 add esi, ebp
    if (int32_t(c.eax) == 0) {  // 0048C1B8 jnbe 0x0048C1C5
        Push(c, 0x4u);  // 0048C1BA push 0x04
        Push(c, 0x1u);  // 0048C1BC push 0x01
        c.ecx = c.esi;  // 0048C1BE mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x0048C1C5);  // 0048C1C0 call 0x0045C4A0
    }
    c.esi = R32(c.esi);  // 0048C1C5 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EACu));  // 0048C1C7 movss xmm0, dword ptr [0x00922EAC]
    c.ebx = R32(c.esi);  // 0048C1CF mov ebx, [esi]
    Push(c, 0x14u);  // 0048C1D1 push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0048C1D3 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x0048C1DF);  // 0048C1D9 call [0x00922928]
    c.esi = R32(c.esp + 0x34u);  // 0048C1DF mov esi, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0048C1E3 add esp, 0x04
    if (c.eax != 0) {  // 0048C1E8 jz 0x0048C206
        c.ecx = R32(c.esp + 0x14u);  // 0048C1EA mov ecx, [esp+0x14]
        W32(c.eax, 0x7F8FE8u);  // 0048C1EE mov dword ptr [eax], 0x7F8FE8
        W32(c.eax + 0x4u, 0x489870u);  // 0048C1F4 mov dword ptr [eax+0x04], 0x489870
        W32(c.eax + 0x8u, c.esi);  // 0048C1FB mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0048C1FE mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ecx);  // 0048C201 mov [eax+0x10], ecx
        goto loc_0048C208;  // 0048C204 jmp 0x0048C208
    }
    c.eax = 0u;  // 0048C206 xor eax, eax
loc_0048C208:
    Push(c, 0x0u);  // 0048C208 push 0x00
    Push(c, c.eax);  // 0048C20A push eax
    Push(c, c.esi);  // 0048C20B push esi
    Push(c, 0x0u);  // 0048C20C push 0x00
    Push(c, 0x0u);  // 0048C20E push 0x00
    Push(c, 0x0u);  // 0048C210 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048C218);  // 0048C212 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0048C218 add esp, 0x14
    c.eax = c.esp;  // 0048C21B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048C21D mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0048C221 mov [eax], esi
    CallAt(c, 0x004702E0, 0x0048C228);  // 0048C223 call 0x004702E0
    Push(c, c.edi);  // 0048C228 push edi
    c.edx = c.esp + 0x1Cu;  // 0048C229 lea edx, [esp+0x1C]
    Push(c, 0x7FAC8Cu);  // 0048C22D push 0x7FAC8C
    Push(c, c.edx);  // 0048C232 push edx
    W8(c.eax, uint8_t(0x1u));  // 0048C233 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048C23B);  // 0048C236 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048C23B add esp, 0x10
    Push(c, c.eax);  // 0048C23E push eax
    Push(c, c.esi);  // 0048C23F push esi
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 0048C240 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011DB20, 0x0048C24A);  // 0048C245 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048C24A add esp, 0x04
    if (c.eax == 0) {  // 0048C24F jnz 0x0048C256
        c.eax = 0x922E94u;  // 0048C251 mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048C256 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048C25B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048C262);  // 0048C25D call 0x00458DA0
    c.ecx = c.eax;  // 0048C262 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048C269);  // 0048C264 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0048C269 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048C26D mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048C277);  // 0048C272 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 0048C277 mov al, byte ptr [esp+0x44]
    if ((c.eax & 0xFF) == uint32_t(R8(0x921D18u))) {  // 0048C281 jnz 0x0048C2A1
        Push(c, c.ecx);  // 0048C283 push ecx
        c.eax = c.esp;  // 0048C284 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0048C286 mov [esp+0x18], esp
        Push(c, 0x46BAA0u);  // 0048C28A push 0x46BAA0
        Push(c, 0x0u);  // 0048C28F push 0x00
        Push(c, 0x0u);  // 0048C291 push 0x00
        Push(c, 0x0u);  // 0048C293 push 0x00
        Push(c, 0x0u);  // 0048C295 push 0x00
        W32(c.eax, c.esi);  // 0048C297 mov [eax], esi
        CallAt(c, 0x0011A910, 0x0048C29E);  // 0048C299 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048C29E add esp, 0x18
    }
    c.ebx = R32(0x921D04u);  // 0048C2A1 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x8A8u);  // 0048C2A7 mov eax, [ebx+0x8A8]
    c.ebx = c.ebx + 0x8A0u;  // 0048C2AD add ebx, 0x8A0
    if (c.edi >= c.eax) {  // 0048C2B5 jb 0x0048C2C6
        c.ecx = c.edi + 0x4u;  // 0048C2B7 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0048C2BA push ecx
        c.edx = c.edi + 0x1u;  // 0048C2BB lea edx, [edi+0x01]
        Push(c, c.edx);  // 0048C2BE push edx
        c.ecx = c.ebx;  // 0048C2BF mov ecx, ebx
        CallAt(c, 0x004B1AD0, 0x0048C2C6);  // 0048C2C1 call 0x004B1AD0
    }
    c.eax = R32(c.ebx);  // 0048C2C6 mov eax, [ebx]
    c.eax = c.eax + c.ebp;  // 0048C2C8 add eax, ebp
    W32(c.eax + 0x14u, c.esi);  // 0048C2CA mov [eax+0x14], esi
    c.esi = R32(0x921D04u);  // 0048C2CD mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8A8u);  // 0048C2D3 mov eax, [esi+0x8A8]
    c.esi = c.esi + 0x8A0u;  // 0048C2D9 add esi, 0x8A0
    if (c.edi >= c.eax) {  // 0048C2E1 jb 0x0048C2F2
        c.eax = c.edi + 0x4u;  // 0048C2E3 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0048C2E6 push eax
        c.ecx = c.edi + 0x1u;  // 0048C2E7 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0048C2EA push ecx
        c.ecx = c.esi;  // 0048C2EB mov ecx, esi
        CallAt(c, 0x004B1AD0, 0x0048C2F2);  // 0048C2ED call 0x004B1AD0
    }
    c.eax = R32(c.esi);  // 0048C2F2 mov eax, [esi]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x44u)));  // 0048C2F4 mov dl, byte ptr [esp+0x44]
    c.eax = c.eax + c.ebp;  // 0048C2F8 add eax, ebp
    W8(c.eax + 0xCu, uint8_t((c.edx & 0xFF)));  // 0048C2FA mov byte ptr [eax+0x0C], dl
    c.esi = R32(0x921D04u);  // 0048C2FD mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8A8u);  // 0048C303 mov eax, [esi+0x8A8]
    c.esi = c.esi + 0x8A0u;  // 0048C309 add esi, 0x8A0
    if (c.edi >= c.eax) {  // 0048C311 jb 0x0048C322
        c.eax = c.edi + 0x4u;  // 0048C313 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0048C316 push eax
        c.ecx = c.edi + 0x1u;  // 0048C317 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0048C31A push ecx
        c.ecx = c.esi;  // 0048C31B mov ecx, esi
        CallAt(c, 0x004B1AD0, 0x0048C322);  // 0048C31D call 0x004B1AD0
    }
    c.eax = R32(c.esi);  // 0048C322 mov eax, [esi]
    c.edx = R32(c.esp + 0x10u);  // 0048C324 mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0x40u);  // 0048C328 mov esi, [esp+0x40]
    c.eax = c.eax + c.ebp;  // 0048C32C add eax, ebp
    W32(c.eax + 0x10u, c.edx);  // 0048C32E mov [eax+0x10], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0048C331 mov edx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 0048C335 inc esi
    c.eax = 0u;  // 0048C336 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048C33A setl al
    if (c.eax == 0) goto loc_0048C556;  // 0048C33F jz 0x0048C556
    c.ebx = c.esi + 0x1u;  // 0048C345 lea ebx, [esi+0x01]
loc_0048C348:
    if (c.esi < R32(c.esp + 0x3Cu)) {  // 0048C34C jnb 0x0048C357
        c.eax = R32(c.esp + 0x34u);  // 0048C34E mov eax, [esp+0x34]
        c.ebp = c.eax + c.esi * 4;  // 0048C352 lea ebp, [eax+esi*4]
        goto loc_0048C36C;  // 0048C355 jmp 0x0048C36C
    }
    c.ecx = c.ebx + 0x3u;  // 0048C357 lea ecx, [ebx+0x03]
    Push(c, c.ecx);  // 0048C35A push ecx
    Push(c, c.ebx);  // 0048C35B push ebx
    c.ecx = c.esp + 0x3Cu;  // 0048C35C lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x0048C365);  // 0048C360 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 0048C365 mov edx, [esp+0x34]
    c.ebp = c.edx + c.esi * 4;  // 0048C369 lea ebp, [edx+esi*4]
loc_0048C36C:
    c.eax = R32(c.ebp);  // 0048C36C mov eax, [ebp]
    Push(c, c.eax);  // 0048C36F push eax
    CallAt(c, R32(0x922214u), 0x0048C376);  // 0048C370 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0048C376 add esp, 0x04
    if (c.eax == 0) goto loc_0048C405;  // 0048C37B jz 0x0048C405
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048C385 jb 0x0048C39C
        c.ecx = c.ebx + 0x3u;  // 0048C387 lea ecx, [ebx+0x03]
        Push(c, c.ecx);  // 0048C38A push ecx
        Push(c, c.ebx);  // 0048C38B push ebx
        c.ecx = c.esp + 0x3Cu;  // 0048C38C lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048C395);  // 0048C390 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 0048C395 mov edx, [esp+0x34]
        c.ebp = c.edx + c.esi * 4;  // 0048C399 lea ebp, [edx+esi*4]
    }
    c.eax = R32(c.ebp);  // 0048C39C mov eax, [ebp]
    Push(c, c.eax);  // 0048C39F push eax
    CallAt(c, R32(0x922210u), 0x0048C3A6);  // 0048C3A0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0048C3A6 add esp, 0x04
    if (c.eax == 0) goto loc_0048C405;  // 0048C3AB jz 0x0048C405
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048C3B1 jb 0x0048C3C8
        c.eax = c.ebx + 0x3u;  // 0048C3B3 lea eax, [ebx+0x03]
        Push(c, c.eax);  // 0048C3B6 push eax
        Push(c, c.ebx);  // 0048C3B7 push ebx
        c.ecx = c.esp + 0x3Cu;  // 0048C3B8 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048C3C1);  // 0048C3BC call 0x00015A90
        c.ecx = R32(c.esp + 0x34u);  // 0048C3C1 mov ecx, [esp+0x34]
        c.ebp = c.ecx + c.esi * 4;  // 0048C3C5 lea ebp, [ecx+esi*4]
    }
    c.edx = R32(c.ebp);  // 0048C3C8 mov edx, [ebp]
    Push(c, c.ecx);  // 0048C3CB push ecx
    c.eax = c.esp;  // 0048C3CC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048C3CE mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0048C3D2 mov [eax], edx
    CallAt(c, 0x004702E0, 0x0048C3D9);  // 0048C3D4 call 0x004702E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048C3D9 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048C3DB add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0048C405;  // 0048C3E0 jnz 0x0048C405
    Push(c, c.esi);  // 0048C3E2 push esi
    c.ecx = c.esp + 0x38u;  // 0048C3E3 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C3EC);  // 0048C3E7 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048C3EC mov eax, [eax]
    Push(c, c.ecx);  // 0048C3EE push ecx
    c.ecx = c.esp;  // 0048C3EF mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048C3F1 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 0048C3F5 mov [ecx], eax
    CallAt(c, 0x00470660, 0x0048C3FC);  // 0048C3F7 call 0x00470660
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048C3FC mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048C3FE add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0048C42C;  // 0048C403 jz 0x0048C42C
loc_0048C405:
    c.edx = R32(c.esp + 0x3Cu);  // 0048C405 mov edx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 0048C409 inc esi
    c.eax = 0u;  // 0048C40A xor eax, eax
    c.ebx = c.ebx + 1u;  // 0048C40C inc ebx
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048C40F setl al
    if (c.eax != 0) goto loc_0048C348;  // 0048C414 jnz 0x0048C348
    c.esi = R32(c.esp + 0x2Cu);  // 0048C41A mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048C41E mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048C422 mov byte ptr [esi], 0x01
    goto loc_0048BD8D;  // 0048C427 jmp 0x0048BD8D
loc_0048C42C:
    c.ecx = R32(0x8C6254u);  // 0048C42C mov ecx, [0x008C6254]
    c.edx = R32(0x8C6250u);  // 0048C432 mov edx, [0x008C6250]
    Push(c, c.ecx);  // 0048C438 push ecx
    Push(c, c.edx);  // 0048C439 push edx
    CallAt(c, R32(0x922238u), 0x0048C440);  // 0048C43A call [0x00922238]
    c.esp = c.esp + 0x4u;  // 0048C440 add esp, 0x04
    c.eax = c.esp;  // 0048C443 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048C445 mov [esp+0x18], esp
    FstpF(c, c.eax);  // 0048C449 fstp [eax]
    c.ecx = R32(0x921D04u);  // 0048C44B mov ecx, [0x00921D04]
    Push(c, 0x1u);  // 0048C451 push 0x01
    Push(c, c.edi);  // 0048C453 push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048C454 add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048C45F);  // 0048C45A call 0x004B1CF0
    c.ecx = c.eax;  // 0048C45F mov ecx, eax
    CallAt(c, 0x0045CEE0, 0x0048C466);  // 0048C461 call 0x0045CEE0
    c.eax = R32(c.eax);  // 0048C466 mov eax, [eax]
    Push(c, c.eax);  // 0048C468 push eax
    Push(c, c.esi);  // 0048C469 push esi
    c.ecx = c.esp + 0x40u;  // 0048C46A lea ecx, [esp+0x40]
    CallAt(c, 0x0045CB70, 0x0048C473);  // 0048C46E call 0x0045CB70
    c.edx = R32(c.eax);  // 0048C473 mov edx, [eax]
    Push(c, c.ecx);  // 0048C475 push ecx
    c.ecx = c.esp;  // 0048C476 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0048C478 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0048C47C mov [ecx], edx
    CallAt(c, 0x0048AAE0, 0x0048C483);  // 0048C47E call 0x0048AAE0
    c.esp = c.esp + 0xCu;  // 0048C483 add esp, 0x0C
    Push(c, c.esi);  // 0048C486 push esi
    c.ecx = c.esp + 0x38u;  // 0048C487 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C490);  // 0048C48B call 0x0045CB70
    c.eax = R32(c.eax);  // 0048C490 mov eax, [eax]
    Push(c, c.ecx);  // 0048C492 push ecx
    c.ecx = c.esp;  // 0048C493 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048C495 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 0048C499 mov [ecx], eax
    CallAt(c, 0x004702E0, 0x0048C4A0);  // 0048C49B call 0x004702E0
    Push(c, c.edi);  // 0048C4A0 push edi
    c.ecx = c.esp + 0x1Cu;  // 0048C4A1 lea ecx, [esp+0x1C]
    Push(c, 0x7FAC8Cu);  // 0048C4A5 push 0x7FAC8C
    Push(c, c.ecx);  // 0048C4AA push ecx
    W8(c.eax, uint8_t(0x1u));  // 0048C4AB mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048C4B3);  // 0048C4AE call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048C4B3 add esp, 0x10
    Push(c, c.eax);  // 0048C4B6 push eax
    Push(c, c.esi);  // 0048C4B7 push esi
    c.ecx = c.esp + 0x3Cu;  // 0048C4B8 lea ecx, [esp+0x3C]
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 0048C4BC mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0045CB70, 0x0048C4C6);  // 0048C4C1 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048C4C6 mov edx, [eax]
    Push(c, c.ecx);  // 0048C4C8 push ecx
    c.ecx = c.esp;  // 0048C4C9 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0048C4CB mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0048C4CF mov [ecx], edx
    CallAt(c, 0x0046FFE0, 0x0048C4D6);  // 0048C4D1 call 0x0046FFE0
    c.esp = c.esp + 0x4u;  // 0048C4D6 add esp, 0x04
    c.ecx = c.eax;  // 0048C4D9 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048C4E0);  // 0048C4DB call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0048C4E0 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048C4E4 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048C4EE);  // 0048C4E9 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 0048C4EE mov al, byte ptr [esp+0x44]
    if ((c.eax & 0xFF) == uint32_t(R8(0x921D18u))) {  // 0048C4F8 jnz 0x0048C51C
        Push(c, c.ecx);  // 0048C4FA push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0048C4FB mov ecx, [esp+0x34]
        c.eax = c.esp;  // 0048C4FF mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0048C501 mov [esp+0x1C], esp
        Push(c, 0x46BAA0u);  // 0048C505 push 0x46BAA0
        Push(c, 0x0u);  // 0048C50A push 0x00
        Push(c, 0x0u);  // 0048C50C push 0x00
        Push(c, 0x0u);  // 0048C50E push 0x00
        Push(c, 0x0u);  // 0048C510 push 0x00
        W32(c.eax, c.ecx);  // 0048C512 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x0048C519);  // 0048C514 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048C519 add esp, 0x18
    }
    Push(c, c.esi);  // 0048C51C push esi
    c.ecx = c.esp + 0x38u;  // 0048C51D lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C526);  // 0048C521 call 0x0045CB70
    c.ecx = R32(0x921D04u);  // 0048C526 mov ecx, [0x00921D04]
    c.esi = R32(c.eax);  // 0048C52C mov esi, [eax]
    Push(c, c.edi);  // 0048C52E push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048C52F add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048C53A);  // 0048C535 call 0x004B1CF0
    W32(c.eax + 0x14u, c.esi);  // 0048C53A mov [eax+0x14], esi
    c.ecx = R32(0x921D04u);  // 0048C53D mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048C543 push edi
    c.ecx = c.ecx + 0x8A0u;  // 0048C544 add ecx, 0x8A0
    CallAt(c, 0x004B1CF0, 0x0048C54F);  // 0048C54A call 0x004B1CF0
    c.edx = R32(c.esp + 0x10u);  // 0048C54F mov edx, [esp+0x10]
    W32(c.eax + 0x10u, c.edx);  // 0048C553 mov [eax+0x10], edx
loc_0048C556:
    c.esi = R32(c.esp + 0x2Cu);  // 0048C556 mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048C55A mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048C55E mov byte ptr [esi], 0x01
    goto loc_0048BD8D;  // 0048C563 jmp 0x0048BD8D
}

// BroLvl_oran_ReserveEntries24_Free (0048C615): calls BroLvl_oran_ReserveEntries24 (4 times), Scr_Free, Vector24_At_ORAN, DynArray_ReserveIntNeg1_PROLOGUE, BroLvl_oran_StartThread489870_Default, ScrField_1E04C0EB_ORAN, Vector24_At_ORAN, ScrField_16257847_ORAN, ScrField_19C98AF3_ORAN, ScrIface_Jump9E8, ScriptKeyTable_GetString, Scr_StartThreadFunctor1, Vector24_At_ORAN (3 times), DynArray_Resize (2 times), the script interface's GScr_IsAlive, BroLvl_prologue_DynArray_At_Resize, ScrField_19C98AF3_ORAN, BroLvl_prologue_DynArray_At_Resize, ScrField_C4DEF844_ORAN, ScrIface_Call238, Vector24_At_ORAN, BroLvl_prologue_DynArrayIntNeg1_At, BroLvl_prologue_DynArray_At_Resize, BroLvl_oran_StartThread489870, BroLvl_prologue_DynArray_At_Resize, ScrField_16257847_ORAN, BroLvl_prologue_DynArray_At_Resize, ScrField_19C98AF3_ORAN, BroLvl_prologue_DynArray_At_Resize, BroLvl_oran_GetEntKeyD5C6FAD0, ScrField_1E04C0EB_ORAN, BroLvl_prologue_DynArray_At_Resize, ScrField_1E04C0EB_ORAN, Scr_StartThreadFunctor1, BroLvl_prologue_DynArray_At_Resize, Vector24_At_ORAN (2 times), BroLvl_oran_ReserveEntries24, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrField_19C98AF3_ORAN, ScrIface_Jump9E8, ScriptKeyTable_GetString, Scr_StartThreadFunctor1, BroLvl_oran_ReserveEntries24 (3 times), DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, ScrField_19C98AF3_ORAN, BroLvl_prologue_DynArray_At_Resize, ScrField_C4DEF844_ORAN, the script interface's Scr_RandomFloatRange, Vector24_At_ORAN, BroLvl_prologue_DynArrayIntNeg1_At, BroLvl_prologue_DynArray_At_Resize, BroLvl_oran_StartThread489870, BroLvl_prologue_DynArray_At_Resize, ScrField_19C98AF3_ORAN, BroLvl_prologue_DynArray_At_Resize, BroLvl_oran_GetEntKeyD5C6FAD0, Scr_StartThreadFunctor1, BroLvl_prologue_DynArray_At_Resize, Vector24_At_ORAN (2 times); sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_ReserveEntries24_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 0048C615 lea esp, [esp]
    c.esp = c.esp;  // 0048C61C lea esp, [esp]
loc_0048C620:
    c.eax = R32(c.ecx + 0x97Cu);  // 0048C620 mov eax, [ecx+0x97C]
    ua = c.edi; ub = c.eax;
    c.ebx = c.ecx + 0x974u;  // 0048C628 lea ebx, [ecx+0x974]
    if (ua >= ub) {  // 0048C62E jb 0x0048C642
        c.eax = c.esi + 0x3u;  // 0048C630 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0048C633 push eax
        Push(c, c.esi);  // 0048C634 push esi
        c.ecx = c.ebx;  // 0048C635 mov ecx, ebx
        CallAt(c, 0x004B1AD0, 0x0048C63C);  // 0048C637 call 0x004B1AD0
        c.ecx = R32(0x921D04u);  // 0048C63C mov ecx, [0x00921D04]
    }
    c.eax = R32(c.ebx);  // 0048C642 mov eax, [ebx]
    c.edx = R32(0x8C6240u);  // 0048C644 mov edx, [0x008C6240]
    c.ebx = R32(c.esp + 0x10u);  // 0048C64A mov ebx, [esp+0x10]
    c.eax = c.eax + c.ebp;  // 0048C64E add eax, ebp
    c.eax = R32(c.eax + 0x10u);  // 0048C650 mov eax, [eax+0x10]
    c.eax = c.eax + c.edx;  // 0048C653 add eax, edx
    c.edx = 0u;  // 0048C655 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048C659 setl dl
    c.eax = c.edx;  // 0048C65C mov eax, edx
    if (c.eax == 0) {  // 0048C660 jnz 0x0048C724
        c.eax = R32(c.ecx + 0x97Cu);  // 0048C666 mov eax, [ecx+0x97C]
        ua = c.edi; ub = c.eax;
        c.ebx = c.ecx + 0x974u;  // 0048C66E lea ebx, [ecx+0x974]
        if (ua >= ub) {  // 0048C674 jb 0x0048C688
            c.eax = c.esi + 0x3u;  // 0048C676 lea eax, [esi+0x03]
            Push(c, c.eax);  // 0048C679 push eax
            Push(c, c.esi);  // 0048C67A push esi
            c.ecx = c.ebx;  // 0048C67B mov ecx, ebx
            CallAt(c, 0x004B1AD0, 0x0048C682);  // 0048C67D call 0x004B1AD0
            c.ecx = R32(0x921D04u);  // 0048C682 mov ecx, [0x00921D04]
        }
        c.eax = R32(c.ebx);  // 0048C688 mov eax, [ebx]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x44u)));  // 0048C68A mov dl, byte ptr [esp+0x44]
        SetLow8(c.ebx, uint32_t(R8(c.eax + c.ebp * 1 + 0xCu)));  // 0048C68E mov bl, byte ptr [eax+ebp*1+0x0C]
        c.eax = c.eax + c.ebp;  // 0048C692 add eax, ebp
        if ((c.ebx & 0xFF) != (c.edx & 0xFF)) {  // 0048C696 jz 0x0048C6DE
            c.eax = R32(c.ecx + 0x97Cu);  // 0048C698 mov eax, [ecx+0x97C]
            ua = c.edi; ub = c.eax;
            c.ebx = c.ecx + 0x974u;  // 0048C6A0 lea ebx, [ecx+0x974]
            if (ua >= ub) {  // 0048C6A6 jb 0x0048C6BA
                c.eax = c.esi + 0x3u;  // 0048C6A8 lea eax, [esi+0x03]
                Push(c, c.eax);  // 0048C6AB push eax
                Push(c, c.esi);  // 0048C6AC push esi
                c.ecx = c.ebx;  // 0048C6AD mov ecx, ebx
                CallAt(c, 0x004B1AD0, 0x0048C6B4);  // 0048C6AF call 0x004B1AD0
                c.ecx = R32(0x921D04u);  // 0048C6B4 mov ecx, [0x00921D04]
            }
            c.eax = R32(c.ebx);  // 0048C6BA mov eax, [ebx]
            c.edx = R32(0x8C6244u);  // 0048C6BC mov edx, [0x008C6244]
            c.ebx = R32(c.esp + 0x10u);  // 0048C6C2 mov ebx, [esp+0x10]
            c.eax = c.eax + c.ebp;  // 0048C6C6 add eax, ebp
            c.eax = R32(c.eax + 0x10u);  // 0048C6C8 mov eax, [eax+0x10]
            c.eax = c.eax + c.edx;  // 0048C6CB add eax, edx
            c.edx = 0u;  // 0048C6CD xor edx, edx
            SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048C6D1 setl dl
            c.eax = c.edx;  // 0048C6D4 mov eax, edx
            if (c.eax != 0) goto loc_0048C775;  // 0048C6D8 jnz 0x0048C775
        }
        c.eax = R32(c.ecx + 0x97Cu);  // 0048C6DE mov eax, [ecx+0x97C]
        ua = c.edi; ub = c.eax;
        c.ebx = c.ecx + 0x974u;  // 0048C6E6 lea ebx, [ecx+0x974]
        if (ua >= ub) {  // 0048C6EC jb 0x0048C700
            c.eax = c.esi + 0x3u;  // 0048C6EE lea eax, [esi+0x03]
            Push(c, c.eax);  // 0048C6F1 push eax
            Push(c, c.esi);  // 0048C6F2 push esi
            c.ecx = c.ebx;  // 0048C6F3 mov ecx, ebx
            CallAt(c, 0x004B1AD0, 0x0048C6FA);  // 0048C6F5 call 0x004B1AD0
            c.ecx = R32(0x921D04u);  // 0048C6FA mov ecx, [0x00921D04]
        }
        c.eax = R32(c.ebx);  // 0048C700 mov eax, [ebx]
        c.edx = R32(0x8C6248u);  // 0048C702 mov edx, [0x008C6248]
        c.ebx = R32(c.esp + 0x10u);  // 0048C708 mov ebx, [esp+0x10]
        c.eax = c.eax + c.ebp;  // 0048C70C add eax, ebp
        c.eax = R32(c.eax + 0x10u);  // 0048C70E mov eax, [eax+0x10]
        c.eax = c.eax + c.edx;  // 0048C711 add eax, edx
        c.edx = 0u;  // 0048C713 xor edx, edx
        SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0048C717 setl dl
        c.eax = c.edx;  // 0048C71A mov eax, edx
        if (c.eax != 0) goto loc_0048CB49;  // 0048C71E jnz 0x0048CB49
    }
    c.eax = R32(c.ecx + 0x97Cu);  // 0048C724 mov eax, [ecx+0x97C]
    c.edi = c.edi + 1u;  // 0048C72A inc edi
    c.edx = 0u;  // 0048C72B xor edx, edx
    c.esi = c.esi + 1u;  // 0048C72D inc esi
    c.ebp = c.ebp + 0x18u;  // 0048C72E add ebp, 0x18
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 0048C733 setl dl
    c.eax = c.edx;  // 0048C736 mov eax, edx
    if (c.eax != 0) goto loc_0048C620;  // 0048C73A jnz 0x0048C620
    c.eax = R32(c.esp + 0x34u);  // 0048C740 mov eax, [esp+0x34]
    c.esi = R32(c.esp + 0x2Cu);  // 0048C746 mov esi, [esp+0x2C]
    W8(c.esi, uint8_t(0x0u));  // 0048C74A mov byte ptr [esi], 0x00
loc_0048C74D:
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0048C74D mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (c.eax != 0) {  // 0048C755 jz 0x0048C760 (every way in tests eax, which nothing changes after)
        Push(c, c.eax);  // 0048C757 push eax
        CallAt(c, 0x002F5E10, 0x0048C75D);  // 0048C758 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0048C75D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0048C760 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0048C764 pop edi
    c.eax = c.esi;  // 0048C765 mov eax, esi
    c.esi = Pop(c);  // 0048C767 pop esi
    c.ebp = Pop(c);  // 0048C768 pop ebp
    W32(c.fs_base, c.ecx);  // 0048C769 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048C770 pop ebx
    c.esp = c.esp + 0x18u;  // 0048C771 add esp, 0x18
    return Ret(c);  // 0048C774 ret
loc_0048C775:
    Push(c, c.edi);  // 0048C775 push edi
    c.ecx = c.ecx + 0x974u;  // 0048C776 add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048C781);  // 0048C77C call 0x004B1CF0
    c.esi = c.eax;  // 0048C781 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0048C783 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0048C788 jnbe 0x0048C795
        Push(c, 0x4u);  // 0048C78A push 0x04
        Push(c, 0x1u);  // 0048C78C push 0x01
        c.ecx = c.esi;  // 0048C78E mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x0048C795);  // 0048C790 call 0x0045C4A0
    }
    c.eax = R32(c.esi);  // 0048C795 mov eax, [esi]
    c.eax = R32(c.eax);  // 0048C797 mov eax, [eax]
    c.ebx = R32(c.esp + 0x30u);  // 0048C799 mov ebx, [esp+0x30]
    Push(c, c.eax);  // 0048C79D push eax
    Push(c, c.ecx);  // 0048C79E push ecx
    c.eax = c.esp;  // 0048C79F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048C7A1 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 0048C7A5 mov [eax], ebx
    CallAt(c, 0x0048AD20, 0x0048C7AC);  // 0048C7A7 call 0x0048AD20
    c.esp = c.esp + 0x4u;  // 0048C7AC add esp, 0x04
    c.eax = c.esp;  // 0048C7AF mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C7B1 mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048C7B5 mov [eax], ebx
    CallAt(c, 0x00470010, 0x0048C7BC);  // 0048C7B7 call 0x00470010
    c.ecx = R32(0x921D04u);  // 0048C7BC mov ecx, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 0048C7C2 add esp, 0x04
    Push(c, c.edi);  // 0048C7C5 push edi
    c.ecx = c.ecx + 0x974u;  // 0048C7C6 add ecx, 0x974
    c.esi = c.eax;  // 0048C7CC mov esi, eax
    CallAt(c, 0x004B1CF0, 0x0048C7D3);  // 0048C7CE call 0x004B1CF0
    c.ecx = R32(c.eax + 0x14u);  // 0048C7D3 mov ecx, [eax+0x14]
    Push(c, c.ecx);  // 0048C7D6 push ecx
    c.eax = c.esp;  // 0048C7D7 mov eax, esp
    W32(c.esi, c.ecx);  // 0048C7D9 mov [esi], ecx
    W32(c.esp + 0x34u, c.esp);  // 0048C7DB mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048C7DF mov [eax], ebx
    CallAt(c, 0x00470610, 0x0048C7E6);  // 0048C7E1 call 0x00470610
    W8(c.eax, uint8_t(0x1u));  // 0048C7E6 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0048C7E9 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C7EB mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048C7EF mov [eax], ebx
    CallAt(c, 0x004702E0, 0x0048C7F6);  // 0048C7F1 call 0x004702E0
    Push(c, c.edi);  // 0048C7F6 push edi
    c.edx = c.esp + 0x38u;  // 0048C7F7 lea edx, [esp+0x38]
    Push(c, 0x7FAC90u);  // 0048C7FB push 0x7FAC90
    Push(c, c.edx);  // 0048C800 push edx
    W8(c.eax, uint8_t(0x1u));  // 0048C801 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048C809);  // 0048C804 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048C809 add esp, 0x10
    Push(c, c.eax);  // 0048C80C push eax
    Push(c, c.ebx);  // 0048C80D push ebx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0048C80E mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011DB20, 0x0048C818);  // 0048C813 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048C818 add esp, 0x04
    if (c.eax == 0) {  // 0048C81D jnz 0x0048C824
        c.eax = 0x922E94u;  // 0048C81F mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048C824 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048C829 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048C830);  // 0048C82B call 0x00458DA0
    c.ecx = c.eax;  // 0048C830 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048C837);  // 0048C832 call 0x0011D600
    c.ecx = c.esp + 0x30u;  // 0048C837 lea ecx, [esp+0x30]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048C83B mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048C845);  // 0048C840 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 0048C845 mov al, byte ptr [esp+0x44]
    if ((c.eax & 0xFF) == uint32_t(R8(0x921D18u))) {  // 0048C84F jnz 0x0048C86F
        Push(c, c.ecx);  // 0048C851 push ecx
        c.eax = c.esp;  // 0048C852 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 0048C854 mov [esp+0x34], esp
        Push(c, 0x46BAA0u);  // 0048C858 push 0x46BAA0
        Push(c, 0x0u);  // 0048C85D push 0x00
        Push(c, 0x0u);  // 0048C85F push 0x00
        Push(c, 0x0u);  // 0048C861 push 0x00
        Push(c, 0x0u);  // 0048C863 push 0x00
        W32(c.eax, c.ebx);  // 0048C865 mov [eax], ebx
        CallAt(c, 0x0011A910, 0x0048C86C);  // 0048C867 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048C86C add esp, 0x18
    }
    c.ecx = R32(0x921D04u);  // 0048C86F mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048C875 push edi
    c.ecx = c.ecx + 0x974u;  // 0048C876 add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048C881);  // 0048C87C call 0x004B1CF0
    W32(c.eax + 0x14u, c.ebx);  // 0048C881 mov [eax+0x14], ebx
    c.ecx = R32(0x921D04u);  // 0048C884 mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048C88A push edi
    c.ecx = c.ecx + 0x974u;  // 0048C88B add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048C896);  // 0048C891 call 0x004B1CF0
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x44u)));  // 0048C896 mov cl, byte ptr [esp+0x44]
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0048C89A mov byte ptr [eax+0x0C], cl
    c.ecx = R32(0x921D04u);  // 0048C89D mov ecx, [0x00921D04]
    c.edx = R32(0x8C6244u);  // 0048C8A3 mov edx, [0x008C6244]
    c.eax = R32(c.esp + 0x10u);  // 0048C8A9 mov eax, [esp+0x10]
    Push(c, c.edi);  // 0048C8AD push edi
    c.ecx = c.ecx + 0x974u;  // 0048C8AE add ecx, 0x974
    c.esi = c.eax + c.edx * 2;  // 0048C8B4 lea esi, [eax+edx*2]
    CallAt(c, 0x004B1CF0, 0x0048C8BC);  // 0048C8B7 call 0x004B1CF0
    c.edx = R32(c.esp + 0x3Cu);  // 0048C8BC mov edx, [esp+0x3C]
    W32(c.eax + 0x10u, c.esi);  // 0048C8C0 mov [eax+0x10], esi
    c.esi = R32(c.esp + 0x40u);  // 0048C8C3 mov esi, [esp+0x40]
    c.esi = c.esi + 1u;  // 0048C8C7 inc esi
    c.eax = 0u;  // 0048C8C8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048C8CC setl al
    if (c.eax == 0) goto loc_0048CB37;  // 0048C8D1 jz 0x0048CB37
    c.ecx = c.esi + 0x1u;  // 0048C8D7 lea ecx, [esi+0x01]
    W32(c.esp + 0x30u, c.ecx);  // 0048C8DA mov [esp+0x30], ecx
    c.edi = c.edi;  // 0048C8DE mov edi, edi
loc_0048C8E0:
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048C8E4 jb 0x0048C8F8
        c.eax = R32(c.esp + 0x30u);  // 0048C8E6 mov eax, [esp+0x30]
        c.ecx = c.eax + 0x3u;  // 0048C8EA lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0048C8ED push ecx
        Push(c, c.eax);  // 0048C8EE push eax
        c.ecx = c.esp + 0x3Cu;  // 0048C8EF lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048C8F8);  // 0048C8F3 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x34u);  // 0048C8F8 mov edx, [esp+0x34]
    c.eax = R32(c.edx + c.esi * 4);  // 0048C8FC mov eax, [edx+esi*4]
    c.ebp = c.edx + c.esi * 4;  // 0048C8FF lea ebp, [edx+esi*4]
    Push(c, c.eax);  // 0048C902 push eax
    CallAt(c, R32(0x922214u), 0x0048C909);  // 0048C903 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0048C909 add esp, 0x04
    if (c.eax == 0) goto loc_0048C986;  // 0048C90E jz 0x0048C986
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048C914 jb 0x0048C92F
        c.eax = R32(c.esp + 0x30u);  // 0048C916 mov eax, [esp+0x30]
        c.ecx = c.eax + 0x3u;  // 0048C91A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0048C91D push ecx
        Push(c, c.eax);  // 0048C91E push eax
        c.ecx = c.esp + 0x3Cu;  // 0048C91F lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048C928);  // 0048C923 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 0048C928 mov edx, [esp+0x34]
        c.ebp = c.edx + c.esi * 4;  // 0048C92C lea ebp, [edx+esi*4]
    }
    c.ebp = R32(c.ebp);  // 0048C92F mov ebp, [ebp]
    Push(c, c.ebp);  // 0048C932 push ebp
    CallAt(c, R32(0x922210u), 0x0048C939);  // 0048C933 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0048C939 add esp, 0x04
    if (c.eax == 0) goto loc_0048C986;  // 0048C93E jz 0x0048C986
    Push(c, c.esi);  // 0048C940 push esi
    c.ecx = c.esp + 0x38u;  // 0048C941 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C94A);  // 0048C945 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048C94A mov eax, [eax]
    Push(c, c.ecx);  // 0048C94C push ecx
    c.ecx = c.esp;  // 0048C94D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048C94F mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 0048C953 mov [ecx], eax
    CallAt(c, 0x004702E0, 0x0048C95A);  // 0048C955 call 0x004702E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048C95A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048C95C add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0048C986;  // 0048C961 jnz 0x0048C986
    Push(c, c.esi);  // 0048C963 push esi
    c.ecx = c.esp + 0x38u;  // 0048C964 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048C96D);  // 0048C968 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048C96D mov edx, [eax]
    Push(c, c.ecx);  // 0048C96F push ecx
    c.ecx = c.esp;  // 0048C970 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048C972 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0048C976 mov [ecx], edx
    CallAt(c, 0x00470660, 0x0048C97D);  // 0048C978 call 0x00470660
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048C97D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048C97F add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0048C9B5;  // 0048C984 jz 0x0048C9B5
loc_0048C986:
    c.ebp = R32(c.esp + 0x30u);  // 0048C986 mov ebp, [esp+0x30]
    c.edx = R32(c.esp + 0x3Cu);  // 0048C98A mov edx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 0048C98E inc esi
    c.ebp = c.ebp + 1u;  // 0048C98F inc ebp
    c.eax = 0u;  // 0048C990 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048C994 setl al
    W32(c.esp + 0x30u, c.ebp);  // 0048C997 mov [esp+0x30], ebp
    if (c.eax != 0) goto loc_0048C8E0;  // 0048C99D jnz 0x0048C8E0
    c.esi = R32(c.esp + 0x2Cu);  // 0048C9A3 mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048C9A7 mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048C9AB mov byte ptr [esi], 0x01
    goto loc_0048C74D;  // 0048C9B0 jmp 0x0048C74D
loc_0048C9B5:
    c.eax = R32(0x8C6254u);  // 0048C9B5 mov eax, [0x008C6254]
    c.ecx = R32(0x8C6250u);  // 0048C9BA mov ecx, [0x008C6250]
    Push(c, c.eax);  // 0048C9C0 push eax
    Push(c, c.ecx);  // 0048C9C1 push ecx
    CallAt(c, 0x0011A5D0, 0x0048C9C7);  // 0048C9C2 call 0x0011A5D0
    c.esp = c.esp + 0x4u;  // 0048C9C7 add esp, 0x04
    c.eax = c.esp;  // 0048C9CA mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048C9CC mov [esp+0x34], esp
    FstpF(c, c.eax);  // 0048C9D0 fstp [eax]
    c.ecx = R32(0x921D04u);  // 0048C9D2 mov ecx, [0x00921D04]
    Push(c, 0x1u);  // 0048C9D8 push 0x01
    Push(c, c.edi);  // 0048C9DA push edi
    c.ecx = c.ecx + 0x974u;  // 0048C9DB add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048C9E6);  // 0048C9E1 call 0x004B1CF0
    c.ecx = c.eax;  // 0048C9E6 mov ecx, eax
    CallAt(c, 0x0045CEE0, 0x0048C9ED);  // 0048C9E8 call 0x0045CEE0
    c.edx = R32(c.eax);  // 0048C9ED mov edx, [eax]
    Push(c, c.edx);  // 0048C9EF push edx
    Push(c, c.esi);  // 0048C9F0 push esi
    c.ecx = c.esp + 0x40u;  // 0048C9F1 lea ecx, [esp+0x40]
    CallAt(c, 0x0045CB70, 0x0048C9FA);  // 0048C9F5 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048C9FA mov eax, [eax]
    Push(c, c.ecx);  // 0048C9FC push ecx
    c.ecx = c.esp;  // 0048C9FD mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0048C9FF mov [esp+0x3C], esp
    W32(c.ecx, c.eax);  // 0048CA03 mov [ecx], eax
    CallAt(c, 0x0048AAE0, 0x0048CA0A);  // 0048CA05 call 0x0048AAE0
    c.esp = c.esp + 0xCu;  // 0048CA0A add esp, 0x0C
    Push(c, c.esi);  // 0048CA0D push esi
    c.ecx = c.esp + 0x38u;  // 0048CA0E lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048CA17);  // 0048CA12 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048CA17 mov edx, [eax]
    Push(c, c.ecx);  // 0048CA19 push ecx
    c.ecx = c.esp;  // 0048CA1A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048CA1C mov [esp+0x34], esp
    W32(c.ecx, c.edx);  // 0048CA20 mov [ecx], edx
    CallAt(c, 0x00470610, 0x0048CA27);  // 0048CA22 call 0x00470610
    c.esp = c.esp + 0x4u;  // 0048CA27 add esp, 0x04
    Push(c, c.esi);  // 0048CA2A push esi
    c.ecx = c.esp + 0x38u;  // 0048CA2B lea ecx, [esp+0x38]
    W8(c.eax, uint8_t(0x1u));  // 0048CA2F mov byte ptr [eax], 0x01
    CallAt(c, 0x0045CB70, 0x0048CA37);  // 0048CA32 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048CA37 mov eax, [eax]
    Push(c, c.ecx);  // 0048CA39 push ecx
    c.ecx = c.esp;  // 0048CA3A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048CA3C mov [esp+0x34], esp
    W32(c.ecx, c.eax);  // 0048CA40 mov [ecx], eax
    CallAt(c, 0x004702E0, 0x0048CA47);  // 0048CA42 call 0x004702E0
    Push(c, c.edi);  // 0048CA47 push edi
    c.ecx = c.esp + 0x38u;  // 0048CA48 lea ecx, [esp+0x38]
    Push(c, 0x7FAC90u);  // 0048CA4C push 0x7FAC90
    Push(c, c.ecx);  // 0048CA51 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0048CA52 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048CA5A);  // 0048CA55 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048CA5A add esp, 0x10
    Push(c, c.eax);  // 0048CA5D push eax
    Push(c, c.esi);  // 0048CA5E push esi
    c.ecx = c.esp + 0x3Cu;  // 0048CA5F lea ecx, [esp+0x3C]
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 0048CA63 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0045CB70, 0x0048CA6D);  // 0048CA68 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048CA6D mov edx, [eax]
    Push(c, c.ecx);  // 0048CA6F push ecx
    c.ecx = c.esp;  // 0048CA70 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048CA72 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 0048CA76 mov [ecx], edx
    CallAt(c, 0x0046FFE0, 0x0048CA7D);  // 0048CA78 call 0x0046FFE0
    c.esp = c.esp + 0x4u;  // 0048CA7D add esp, 0x04
    c.ecx = c.eax;  // 0048CA80 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048CA87);  // 0048CA82 call 0x0011D600
    c.ecx = c.esp + 0x30u;  // 0048CA87 lea ecx, [esp+0x30]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048CA8B mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048CA95);  // 0048CA90 call 0x0011D640
    Push(c, c.ecx);  // 0048CA95 push ecx
    c.eax = c.esp;  // 0048CA96 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048CA98 mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 0048CA9C mov [eax], ebx
    CallAt(c, 0x00470010, 0x0048CAA3);  // 0048CA9E call 0x00470010
    c.esp = c.esp + 0x4u;  // 0048CAA3 add esp, 0x04
    c.ebp = c.eax;  // 0048CAA6 mov ebp, eax
    Push(c, c.esi);  // 0048CAA8 push esi
    c.ecx = c.esp + 0x38u;  // 0048CAA9 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048CAB2);  // 0048CAAD call 0x0045CB70
    c.eax = R32(c.eax);  // 0048CAB2 mov eax, [eax]
    Push(c, c.ecx);  // 0048CAB4 push ecx
    c.ecx = c.esp;  // 0048CAB5 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048CAB7 mov [esp+0x34], esp
    W32(c.ecx, c.eax);  // 0048CABB mov [ecx], eax
    CallAt(c, 0x00470010, 0x0048CAC2);  // 0048CABD call 0x00470010
    c.ecx = R32(c.ebp);  // 0048CAC2 mov ecx, [ebp]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x48u)));  // 0048CAC5 mov dl, byte ptr [esp+0x48]
    W32(c.eax, c.ecx);  // 0048CAC9 mov [eax], ecx
    SetLow8(c.eax, uint32_t(R8(0x921D18u)));  // 0048CACB mov al, byte ptr [0x00921D18]
    c.esp = c.esp + 0x4u;  // 0048CAD0 add esp, 0x04
    if ((c.edx & 0xFF) == (c.eax & 0xFF)) {  // 0048CAD5 jnz 0x0048CAF5
        Push(c, c.ecx);  // 0048CAD7 push ecx
        c.eax = c.esp;  // 0048CAD8 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 0048CADA mov [esp+0x34], esp
        Push(c, 0x46BAA0u);  // 0048CADE push 0x46BAA0
        Push(c, 0x0u);  // 0048CAE3 push 0x00
        Push(c, 0x0u);  // 0048CAE5 push 0x00
        Push(c, 0x0u);  // 0048CAE7 push 0x00
        Push(c, 0x0u);  // 0048CAE9 push 0x00
        W32(c.eax, c.ebx);  // 0048CAEB mov [eax], ebx
        CallAt(c, 0x0011A910, 0x0048CAF2);  // 0048CAED call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048CAF2 add esp, 0x18
    }
    Push(c, c.esi);  // 0048CAF5 push esi
    c.ecx = c.esp + 0x38u;  // 0048CAF6 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048CAFF);  // 0048CAFA call 0x0045CB70
    c.ecx = R32(0x921D04u);  // 0048CAFF mov ecx, [0x00921D04]
    c.esi = R32(c.eax);  // 0048CB05 mov esi, [eax]
    Push(c, c.edi);  // 0048CB07 push edi
    c.ecx = c.ecx + 0x974u;  // 0048CB08 add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048CB13);  // 0048CB0E call 0x004B1CF0
    c.ecx = R32(c.esp + 0x10u);  // 0048CB13 mov ecx, [esp+0x10]
    W32(c.eax + 0x14u, c.esi);  // 0048CB17 mov [eax+0x14], esi
    c.eax = R32(0x8C6244u);  // 0048CB1A mov eax, [0x008C6244]
    c.esi = c.ecx + c.eax * 2;  // 0048CB1F lea esi, [ecx+eax*2]
    c.ecx = R32(0x921D04u);  // 0048CB22 mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048CB28 push edi
    c.ecx = c.ecx + 0x974u;  // 0048CB29 add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048CB34);  // 0048CB2F call 0x004B1CF0
    W32(c.eax + 0x10u, c.esi);  // 0048CB34 mov [eax+0x10], esi
loc_0048CB37:
    c.esi = R32(c.esp + 0x2Cu);  // 0048CB37 mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048CB3B mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048CB3F mov byte ptr [esi], 0x01
    goto loc_0048C74D;  // 0048CB44 jmp 0x0048C74D
loc_0048CB49:
    c.eax = R32(c.ecx + 0x97Cu);  // 0048CB49 mov eax, [ecx+0x97C]
    ua = c.edi; ub = c.eax;
    c.esi = c.ecx + 0x974u;  // 0048CB51 lea esi, [ecx+0x974]
    if (ua >= ub) {  // 0048CB57 jb 0x0048CB68
        c.edx = c.edi + 0x4u;  // 0048CB59 lea edx, [edi+0x04]
        Push(c, c.edx);  // 0048CB5C push edx
        c.eax = c.edi + 0x1u;  // 0048CB5D lea eax, [edi+0x01]
        Push(c, c.eax);  // 0048CB60 push eax
        c.ecx = c.esi;  // 0048CB61 mov ecx, esi
        CallAt(c, 0x004B1AD0, 0x0048CB68);  // 0048CB63 call 0x004B1AD0
    }
    c.esi = R32(c.esi);  // 0048CB68 mov esi, [esi]
    c.ebp = c.edi + c.edi * 2;  // 0048CB6A lea ebp, [edi+edi*2]
    c.ebp = c.ebp << 3u;  // 0048CB6D shl ebp, 0x03
    c.eax = R32(c.esi + c.ebp * 1 + 0x8u);  // 0048CB70 mov eax, [esi+ebp*1+0x08]
    c.esi = c.esi + c.ebp;  // 0048CB74 add esi, ebp
    if (int32_t(c.eax) == 0) {  // 0048CB78 jnbe 0x0048CB85
        Push(c, 0x4u);  // 0048CB7A push 0x04
        Push(c, 0x1u);  // 0048CB7C push 0x01
        c.ecx = c.esi;  // 0048CB7E mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x0048CB85);  // 0048CB80 call 0x0045C4A0
    }
    c.esi = R32(c.esi);  // 0048CB85 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EACu));  // 0048CB87 movss xmm0, dword ptr [0x00922EAC]
    c.ebx = R32(c.esi);  // 0048CB8F mov ebx, [esi]
    Push(c, 0x14u);  // 0048CB91 push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0048CB93 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x0048CB9F);  // 0048CB99 call [0x00922928]
    c.esi = R32(c.esp + 0x34u);  // 0048CB9F mov esi, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0048CBA3 add esp, 0x04
    if (c.eax != 0) {  // 0048CBA8 jz 0x0048CBC6
        c.ecx = R32(c.esp + 0x14u);  // 0048CBAA mov ecx, [esp+0x14]
        W32(c.eax, 0x7F8FE8u);  // 0048CBAE mov dword ptr [eax], 0x7F8FE8
        W32(c.eax + 0x4u, 0x489870u);  // 0048CBB4 mov dword ptr [eax+0x04], 0x489870
        W32(c.eax + 0x8u, c.esi);  // 0048CBBB mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0048CBBE mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ecx);  // 0048CBC1 mov [eax+0x10], ecx
        goto loc_0048CBC8;  // 0048CBC4 jmp 0x0048CBC8
    }
    c.eax = 0u;  // 0048CBC6 xor eax, eax
loc_0048CBC8:
    Push(c, 0x0u);  // 0048CBC8 push 0x00
    Push(c, c.eax);  // 0048CBCA push eax
    Push(c, c.esi);  // 0048CBCB push esi
    Push(c, 0x0u);  // 0048CBCC push 0x00
    Push(c, 0x0u);  // 0048CBCE push 0x00
    Push(c, 0x0u);  // 0048CBD0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048CBD8);  // 0048CBD2 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0048CBD8 add esp, 0x14
    c.eax = c.esp;  // 0048CBDB mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048CBDD mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0048CBE1 mov [eax], esi
    CallAt(c, 0x004702E0, 0x0048CBE8);  // 0048CBE3 call 0x004702E0
    Push(c, c.edi);  // 0048CBE8 push edi
    c.edx = c.esp + 0x1Cu;  // 0048CBE9 lea edx, [esp+0x1C]
    Push(c, 0x7FAC90u);  // 0048CBED push 0x7FAC90
    Push(c, c.edx);  // 0048CBF2 push edx
    W8(c.eax, uint8_t(0x1u));  // 0048CBF3 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048CBFB);  // 0048CBF6 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048CBFB add esp, 0x10
    Push(c, c.eax);  // 0048CBFE push eax
    Push(c, c.esi);  // 0048CBFF push esi
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 0048CC00 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011DB20, 0x0048CC0A);  // 0048CC05 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048CC0A add esp, 0x04
    if (c.eax == 0) {  // 0048CC0F jnz 0x0048CC16
        c.eax = 0x922E94u;  // 0048CC11 mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048CC16 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048CC1B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048CC22);  // 0048CC1D call 0x00458DA0
    c.ecx = c.eax;  // 0048CC22 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048CC29);  // 0048CC24 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0048CC29 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048CC2D mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048CC37);  // 0048CC32 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 0048CC37 mov al, byte ptr [esp+0x44]
    if ((c.eax & 0xFF) == uint32_t(R8(0x921D18u))) {  // 0048CC41 jnz 0x0048CC61
        Push(c, c.ecx);  // 0048CC43 push ecx
        c.eax = c.esp;  // 0048CC44 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0048CC46 mov [esp+0x18], esp
        Push(c, 0x46BAA0u);  // 0048CC4A push 0x46BAA0
        Push(c, 0x0u);  // 0048CC4F push 0x00
        Push(c, 0x0u);  // 0048CC51 push 0x00
        Push(c, 0x0u);  // 0048CC53 push 0x00
        Push(c, 0x0u);  // 0048CC55 push 0x00
        W32(c.eax, c.esi);  // 0048CC57 mov [eax], esi
        CallAt(c, 0x0011A910, 0x0048CC5E);  // 0048CC59 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048CC5E add esp, 0x18
    }
    c.ebx = R32(0x921D04u);  // 0048CC61 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x97Cu);  // 0048CC67 mov eax, [ebx+0x97C]
    c.ebx = c.ebx + 0x974u;  // 0048CC6D add ebx, 0x974
    if (c.edi >= c.eax) {  // 0048CC75 jb 0x0048CC86
        c.ecx = c.edi + 0x4u;  // 0048CC77 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0048CC7A push ecx
        c.edx = c.edi + 0x1u;  // 0048CC7B lea edx, [edi+0x01]
        Push(c, c.edx);  // 0048CC7E push edx
        c.ecx = c.ebx;  // 0048CC7F mov ecx, ebx
        CallAt(c, 0x004B1AD0, 0x0048CC86);  // 0048CC81 call 0x004B1AD0
    }
    c.eax = R32(c.ebx);  // 0048CC86 mov eax, [ebx]
    c.eax = c.eax + c.ebp;  // 0048CC88 add eax, ebp
    W32(c.eax + 0x14u, c.esi);  // 0048CC8A mov [eax+0x14], esi
    c.esi = R32(0x921D04u);  // 0048CC8D mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x97Cu);  // 0048CC93 mov eax, [esi+0x97C]
    c.esi = c.esi + 0x974u;  // 0048CC99 add esi, 0x974
    if (c.edi >= c.eax) {  // 0048CCA1 jb 0x0048CCB2
        c.eax = c.edi + 0x4u;  // 0048CCA3 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0048CCA6 push eax
        c.ecx = c.edi + 0x1u;  // 0048CCA7 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0048CCAA push ecx
        c.ecx = c.esi;  // 0048CCAB mov ecx, esi
        CallAt(c, 0x004B1AD0, 0x0048CCB2);  // 0048CCAD call 0x004B1AD0
    }
    c.eax = R32(c.esi);  // 0048CCB2 mov eax, [esi]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x44u)));  // 0048CCB4 mov dl, byte ptr [esp+0x44]
    c.eax = c.eax + c.ebp;  // 0048CCB8 add eax, ebp
    W8(c.eax + 0xCu, uint8_t((c.edx & 0xFF)));  // 0048CCBA mov byte ptr [eax+0x0C], dl
    c.esi = R32(0x921D04u);  // 0048CCBD mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x97Cu);  // 0048CCC3 mov eax, [esi+0x97C]
    c.esi = c.esi + 0x974u;  // 0048CCC9 add esi, 0x974
    if (c.edi >= c.eax) {  // 0048CCD1 jb 0x0048CCE2
        c.eax = c.edi + 0x4u;  // 0048CCD3 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0048CCD6 push eax
        c.ecx = c.edi + 0x1u;  // 0048CCD7 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0048CCDA push ecx
        c.ecx = c.esi;  // 0048CCDB mov ecx, esi
        CallAt(c, 0x004B1AD0, 0x0048CCE2);  // 0048CCDD call 0x004B1AD0
    }
    c.eax = R32(c.esi);  // 0048CCE2 mov eax, [esi]
    c.edx = R32(c.esp + 0x10u);  // 0048CCE4 mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0x40u);  // 0048CCE8 mov esi, [esp+0x40]
    c.eax = c.eax + c.ebp;  // 0048CCEC add eax, ebp
    W32(c.eax + 0x10u, c.edx);  // 0048CCEE mov [eax+0x10], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0048CCF1 mov edx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 0048CCF5 inc esi
    c.eax = 0u;  // 0048CCF6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048CCFA setl al
    if (c.eax == 0) goto loc_0048CF16;  // 0048CCFF jz 0x0048CF16
    c.ebx = c.esi + 0x1u;  // 0048CD05 lea ebx, [esi+0x01]
loc_0048CD08:
    if (c.esi < R32(c.esp + 0x3Cu)) {  // 0048CD0C jnb 0x0048CD17
        c.eax = R32(c.esp + 0x34u);  // 0048CD0E mov eax, [esp+0x34]
        c.ebp = c.eax + c.esi * 4;  // 0048CD12 lea ebp, [eax+esi*4]
        goto loc_0048CD2C;  // 0048CD15 jmp 0x0048CD2C
    }
    c.ecx = c.ebx + 0x3u;  // 0048CD17 lea ecx, [ebx+0x03]
    Push(c, c.ecx);  // 0048CD1A push ecx
    Push(c, c.ebx);  // 0048CD1B push ebx
    c.ecx = c.esp + 0x3Cu;  // 0048CD1C lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x0048CD25);  // 0048CD20 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 0048CD25 mov edx, [esp+0x34]
    c.ebp = c.edx + c.esi * 4;  // 0048CD29 lea ebp, [edx+esi*4]
loc_0048CD2C:
    c.eax = R32(c.ebp);  // 0048CD2C mov eax, [ebp]
    Push(c, c.eax);  // 0048CD2F push eax
    CallAt(c, R32(0x922214u), 0x0048CD36);  // 0048CD30 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0048CD36 add esp, 0x04
    if (c.eax == 0) goto loc_0048CDC5;  // 0048CD3B jz 0x0048CDC5
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048CD45 jb 0x0048CD5C
        c.ecx = c.ebx + 0x3u;  // 0048CD47 lea ecx, [ebx+0x03]
        Push(c, c.ecx);  // 0048CD4A push ecx
        Push(c, c.ebx);  // 0048CD4B push ebx
        c.ecx = c.esp + 0x3Cu;  // 0048CD4C lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048CD55);  // 0048CD50 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 0048CD55 mov edx, [esp+0x34]
        c.ebp = c.edx + c.esi * 4;  // 0048CD59 lea ebp, [edx+esi*4]
    }
    c.eax = R32(c.ebp);  // 0048CD5C mov eax, [ebp]
    Push(c, c.eax);  // 0048CD5F push eax
    CallAt(c, R32(0x922210u), 0x0048CD66);  // 0048CD60 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0048CD66 add esp, 0x04
    if (c.eax == 0) goto loc_0048CDC5;  // 0048CD6B jz 0x0048CDC5
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048CD71 jb 0x0048CD88
        c.eax = c.ebx + 0x3u;  // 0048CD73 lea eax, [ebx+0x03]
        Push(c, c.eax);  // 0048CD76 push eax
        Push(c, c.ebx);  // 0048CD77 push ebx
        c.ecx = c.esp + 0x3Cu;  // 0048CD78 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048CD81);  // 0048CD7C call 0x00015A90
        c.ecx = R32(c.esp + 0x34u);  // 0048CD81 mov ecx, [esp+0x34]
        c.ebp = c.ecx + c.esi * 4;  // 0048CD85 lea ebp, [ecx+esi*4]
    }
    c.edx = R32(c.ebp);  // 0048CD88 mov edx, [ebp]
    Push(c, c.ecx);  // 0048CD8B push ecx
    c.eax = c.esp;  // 0048CD8C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048CD8E mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0048CD92 mov [eax], edx
    CallAt(c, 0x004702E0, 0x0048CD99);  // 0048CD94 call 0x004702E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048CD99 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048CD9B add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0048CDC5;  // 0048CDA0 jnz 0x0048CDC5
    Push(c, c.esi);  // 0048CDA2 push esi
    c.ecx = c.esp + 0x38u;  // 0048CDA3 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048CDAC);  // 0048CDA7 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048CDAC mov eax, [eax]
    Push(c, c.ecx);  // 0048CDAE push ecx
    c.ecx = c.esp;  // 0048CDAF mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048CDB1 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 0048CDB5 mov [ecx], eax
    CallAt(c, 0x00470660, 0x0048CDBC);  // 0048CDB7 call 0x00470660
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048CDBC mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048CDBE add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0048CDEC;  // 0048CDC3 jz 0x0048CDEC
loc_0048CDC5:
    c.edx = R32(c.esp + 0x3Cu);  // 0048CDC5 mov edx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 0048CDC9 inc esi
    c.eax = 0u;  // 0048CDCA xor eax, eax
    c.ebx = c.ebx + 1u;  // 0048CDCC inc ebx
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048CDCF setl al
    if (c.eax != 0) goto loc_0048CD08;  // 0048CDD4 jnz 0x0048CD08
    c.esi = R32(c.esp + 0x2Cu);  // 0048CDDA mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048CDDE mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048CDE2 mov byte ptr [esi], 0x01
    goto loc_0048C74D;  // 0048CDE7 jmp 0x0048C74D
loc_0048CDEC:
    c.ecx = R32(0x8C6254u);  // 0048CDEC mov ecx, [0x008C6254]
    c.edx = R32(0x8C6250u);  // 0048CDF2 mov edx, [0x008C6250]
    Push(c, c.ecx);  // 0048CDF8 push ecx
    Push(c, c.edx);  // 0048CDF9 push edx
    CallAt(c, R32(0x922238u), 0x0048CE00);  // 0048CDFA call [0x00922238]
    c.esp = c.esp + 0x4u;  // 0048CE00 add esp, 0x04
    c.eax = c.esp;  // 0048CE03 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048CE05 mov [esp+0x18], esp
    FstpF(c, c.eax);  // 0048CE09 fstp [eax]
    c.ecx = R32(0x921D04u);  // 0048CE0B mov ecx, [0x00921D04]
    Push(c, 0x1u);  // 0048CE11 push 0x01
    Push(c, c.edi);  // 0048CE13 push edi
    c.ecx = c.ecx + 0x974u;  // 0048CE14 add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048CE1F);  // 0048CE1A call 0x004B1CF0
    c.ecx = c.eax;  // 0048CE1F mov ecx, eax
    CallAt(c, 0x0045CEE0, 0x0048CE26);  // 0048CE21 call 0x0045CEE0
    c.eax = R32(c.eax);  // 0048CE26 mov eax, [eax]
    Push(c, c.eax);  // 0048CE28 push eax
    Push(c, c.esi);  // 0048CE29 push esi
    c.ecx = c.esp + 0x40u;  // 0048CE2A lea ecx, [esp+0x40]
    CallAt(c, 0x0045CB70, 0x0048CE33);  // 0048CE2E call 0x0045CB70
    c.edx = R32(c.eax);  // 0048CE33 mov edx, [eax]
    Push(c, c.ecx);  // 0048CE35 push ecx
    c.ecx = c.esp;  // 0048CE36 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0048CE38 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0048CE3C mov [ecx], edx
    CallAt(c, 0x0048AAE0, 0x0048CE43);  // 0048CE3E call 0x0048AAE0
    c.esp = c.esp + 0xCu;  // 0048CE43 add esp, 0x0C
    Push(c, c.esi);  // 0048CE46 push esi
    c.ecx = c.esp + 0x38u;  // 0048CE47 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048CE50);  // 0048CE4B call 0x0045CB70
    c.eax = R32(c.eax);  // 0048CE50 mov eax, [eax]
    Push(c, c.ecx);  // 0048CE52 push ecx
    c.ecx = c.esp;  // 0048CE53 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048CE55 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 0048CE59 mov [ecx], eax
    CallAt(c, 0x004702E0, 0x0048CE60);  // 0048CE5B call 0x004702E0
    Push(c, c.edi);  // 0048CE60 push edi
    c.ecx = c.esp + 0x1Cu;  // 0048CE61 lea ecx, [esp+0x1C]
    Push(c, 0x7FAC90u);  // 0048CE65 push 0x7FAC90
    Push(c, c.ecx);  // 0048CE6A push ecx
    W8(c.eax, uint8_t(0x1u));  // 0048CE6B mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048CE73);  // 0048CE6E call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048CE73 add esp, 0x10
    Push(c, c.eax);  // 0048CE76 push eax
    Push(c, c.esi);  // 0048CE77 push esi
    c.ecx = c.esp + 0x3Cu;  // 0048CE78 lea ecx, [esp+0x3C]
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 0048CE7C mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0045CB70, 0x0048CE86);  // 0048CE81 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048CE86 mov edx, [eax]
    Push(c, c.ecx);  // 0048CE88 push ecx
    c.ecx = c.esp;  // 0048CE89 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0048CE8B mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0048CE8F mov [ecx], edx
    CallAt(c, 0x0046FFE0, 0x0048CE96);  // 0048CE91 call 0x0046FFE0
    c.esp = c.esp + 0x4u;  // 0048CE96 add esp, 0x04
    c.ecx = c.eax;  // 0048CE99 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048CEA0);  // 0048CE9B call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0048CEA0 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0048CEA4 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0048CEAE);  // 0048CEA9 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 0048CEAE mov al, byte ptr [esp+0x44]
    if ((c.eax & 0xFF) == uint32_t(R8(0x921D18u))) {  // 0048CEB8 jnz 0x0048CEDC
        Push(c, c.ecx);  // 0048CEBA push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0048CEBB mov ecx, [esp+0x34]
        c.eax = c.esp;  // 0048CEBF mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0048CEC1 mov [esp+0x1C], esp
        Push(c, 0x46BAA0u);  // 0048CEC5 push 0x46BAA0
        Push(c, 0x0u);  // 0048CECA push 0x00
        Push(c, 0x0u);  // 0048CECC push 0x00
        Push(c, 0x0u);  // 0048CECE push 0x00
        Push(c, 0x0u);  // 0048CED0 push 0x00
        W32(c.eax, c.ecx);  // 0048CED2 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x0048CED9);  // 0048CED4 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0048CED9 add esp, 0x18
    }
    Push(c, c.esi);  // 0048CEDC push esi
    c.ecx = c.esp + 0x38u;  // 0048CEDD lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048CEE6);  // 0048CEE1 call 0x0045CB70
    c.ecx = R32(0x921D04u);  // 0048CEE6 mov ecx, [0x00921D04]
    c.esi = R32(c.eax);  // 0048CEEC mov esi, [eax]
    Push(c, c.edi);  // 0048CEEE push edi
    c.ecx = c.ecx + 0x974u;  // 0048CEEF add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048CEFA);  // 0048CEF5 call 0x004B1CF0
    W32(c.eax + 0x14u, c.esi);  // 0048CEFA mov [eax+0x14], esi
    c.ecx = R32(0x921D04u);  // 0048CEFD mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048CF03 push edi
    c.ecx = c.ecx + 0x974u;  // 0048CF04 add ecx, 0x974
    CallAt(c, 0x004B1CF0, 0x0048CF0F);  // 0048CF0A call 0x004B1CF0
    c.edx = R32(c.esp + 0x10u);  // 0048CF0F mov edx, [esp+0x10]
    W32(c.eax + 0x10u, c.edx);  // 0048CF13 mov [eax+0x10], edx
loc_0048CF16:
    c.esi = R32(c.esp + 0x2Cu);  // 0048CF16 mov esi, [esp+0x2C]
    c.eax = R32(c.esp + 0x34u);  // 0048CF1A mov eax, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 0048CF1E mov byte ptr [esi], 0x01
    goto loc_0048C74D;  // 0048CF23 jmp 0x0048C74D
}

// BroLvl_oran_BuildHashMaps (004951A0): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_oran_BuildHashMaps(X86Context& c) {
    Push(c, c.ebp);  // 004951A0 push ebp
    c.ebp = c.esp;  // 004951A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 004951A3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 004951A6 sub esp, 0x10
    c.ecx = R32(0x921D04u);  // 004951A9 mov ecx, [0x00921D04]
    Push(c, c.ebx);  // 004951AF push ebx
    Push(c, c.ebp);  // 004951B0 push ebp
    Push(c, c.esi);  // 004951B1 push esi
    Push(c, c.edi);  // 004951B2 push edi
    c.eax = c.esp + 0x10u;  // 004951B3 lea eax, [esp+0x10]
    c.ebx = 0xDA056640u;  // 004951B7 mov ebx, 0xDA056640
    c.edi = 0x18F3A8CEu;  // 004951BC mov edi, 0x18F3A8CE
    Push(c, c.eax);  // 004951C1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004951C2 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 004951C8 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 004951CC mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x004951D5);  // 004951D0 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 004951D5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004951D9 push ecx
    c.esi = c.eax;  // 004951DA mov esi, eax
    c.edx = c.esp + 0x14u;  // 004951DC lea edx, [esp+0x14]
    Push(c, c.edx);  // 004951E0 push edx
    c.ecx = c.esi;  // 004951E1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004951E8);  // 004951E3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 004951E8 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 004951EC mov ecx, [esi+0x08]
    c.ebp = 0u;  // 004951EF xor ebp, ebp
    if (c.eax == c.ecx) {  // 004951F3 jnz 0x00495210
        c.eax = c.esp + 0x18u;  // 004951F5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004951F9 push eax
        c.ecx = c.esp + 0x14u;  // 004951FA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004951FE push ecx
        c.ecx = c.esi;  // 004951FF mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495201 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00495205 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049520E);  // 00495209 call 0x004608A0
        c.eax = R32(c.eax);  // 0049520E mov eax, [eax]
    }
    c.edx = R32(0x8C6568u);  // 00495210 mov edx, [0x008C6568]
    W32(c.eax + 0xCu, c.edx);  // 00495216 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495219 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 0049521F lea eax, [esp+0x18]
    c.ebx = 0xF80ABE7Bu;  // 00495223 mov ebx, 0xF80ABE7B
    Push(c, c.eax);  // 00495228 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495229 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049522F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00495233 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049523C);  // 00495237 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049523C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495240 push ecx
    c.esi = c.eax;  // 00495241 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495243 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495247 push edx
    c.ecx = c.esi;  // 00495248 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049524F);  // 0049524A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049524F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495256 jnz 0x00495273
        c.eax = c.esp + 0x18u;  // 00495258 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049525C push eax
        c.ecx = c.esp + 0x14u;  // 0049525D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495261 push ecx
        c.ecx = c.esi;  // 00495262 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495264 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00495268 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495271);  // 0049526C call 0x004608A0
        c.eax = R32(c.eax);  // 00495271 mov eax, [eax]
    }
    c.edx = R32(0x8C6550u);  // 00495273 mov edx, [0x008C6550]
    W32(c.eax + 0xCu, c.edx);  // 00495279 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049527C mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495282 lea eax, [esp+0x18]
    c.ebx = 0x4FC8CD50u;  // 00495286 mov ebx, 0x4FC8CD50
    Push(c, c.eax);  // 0049528B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049528C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495292 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00495296 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049529F);  // 0049529A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049529F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004952A3 push ecx
    c.esi = c.eax;  // 004952A4 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004952A6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004952AA push edx
    c.ecx = c.esi;  // 004952AB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004952B2);  // 004952AD call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004952B2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004952B9 jnz 0x004952D6
        c.eax = c.esp + 0x18u;  // 004952BB lea eax, [esp+0x18]
        Push(c, c.eax);  // 004952BF push eax
        c.ecx = c.esp + 0x14u;  // 004952C0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004952C4 push ecx
        c.ecx = c.esi;  // 004952C5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004952C7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004952CB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004952D4);  // 004952CF call 0x004608A0
        c.eax = R32(c.eax);  // 004952D4 mov eax, [eax]
    }
    c.edx = R32(0x8C655Cu);  // 004952D6 mov edx, [0x008C655C]
    W32(c.eax + 0xCu, c.edx);  // 004952DC mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004952DF mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004952E5 lea eax, [esp+0x18]
    c.ebx = 0xFD8355A5u;  // 004952E9 mov ebx, 0xFD8355A5
    Push(c, c.eax);  // 004952EE push eax
    c.ecx = c.ecx + 0x19Cu;  // 004952EF add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004952F5 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004952F9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00495302);  // 004952FD call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495302 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495306 push ecx
    c.esi = c.eax;  // 00495307 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495309 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049530D push edx
    c.ecx = c.esi;  // 0049530E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495315);  // 00495310 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495315 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049531C jnz 0x00495339
        c.eax = c.esp + 0x18u;  // 0049531E lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495322 push eax
        c.ecx = c.esp + 0x14u;  // 00495323 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495327 push ecx
        c.ecx = c.esi;  // 00495328 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049532A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049532E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495337);  // 00495332 call 0x004608A0
        c.eax = R32(c.eax);  // 00495337 mov eax, [eax]
    }
    c.edx = R32(0x8CDE18u);  // 00495339 mov edx, [0x008CDE18]
    W32(c.eax + 0xCu, c.edx);  // 0049533F mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495342 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495348 lea eax, [esp+0x18]
    c.ebx = 0xB18CB34Bu;  // 0049534C mov ebx, 0xB18CB34B
    Push(c, c.eax);  // 00495351 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495352 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495358 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049535C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00495365);  // 00495360 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495365 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495369 push ecx
    c.esi = c.eax;  // 0049536A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0049536C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495370 push edx
    c.ecx = c.esi;  // 00495371 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495378);  // 00495373 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495378 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049537F jnz 0x0049539C
        c.eax = c.esp + 0x18u;  // 00495381 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495385 push eax
        c.ecx = c.esp + 0x14u;  // 00495386 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049538A push ecx
        c.ecx = c.esi;  // 0049538B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049538D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00495391 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049539A);  // 00495395 call 0x004608A0
        c.eax = R32(c.eax);  // 0049539A mov eax, [eax]
    }
    c.edx = R32(0x8CDE24u);  // 0049539C mov edx, [0x008CDE24]
    W32(c.eax + 0xCu, c.edx);  // 004953A2 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004953A5 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004953AB lea eax, [esp+0x18]
    c.ebx = 0x787B3873u;  // 004953AF mov ebx, 0x787B3873
    Push(c, c.eax);  // 004953B4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004953B5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004953BB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004953BF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004953C8);  // 004953C3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004953C8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004953CC push ecx
    c.esi = c.eax;  // 004953CD mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004953CF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004953D3 push edx
    c.ecx = c.esi;  // 004953D4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004953DB);  // 004953D6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004953DB mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004953E2 jnz 0x004953FF
        c.eax = c.esp + 0x18u;  // 004953E4 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004953E8 push eax
        c.ecx = c.esp + 0x14u;  // 004953E9 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004953ED push ecx
        c.ecx = c.esi;  // 004953EE mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004953F0 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004953F4 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004953FD);  // 004953F8 call 0x004608A0
        c.eax = R32(c.eax);  // 004953FD mov eax, [eax]
    }
    c.edx = R32(0x8C6574u);  // 004953FF mov edx, [0x008C6574]
    W32(c.eax + 0xCu, c.edx);  // 00495405 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495408 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 0049540E lea eax, [esp+0x18]
    c.ebx = 0x787B3870u;  // 00495412 mov ebx, 0x787B3870
    Push(c, c.eax);  // 00495417 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495418 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049541E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00495422 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049542B);  // 00495426 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049542B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0049542F push ecx
    c.esi = c.eax;  // 00495430 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495432 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495436 push edx
    c.ecx = c.esi;  // 00495437 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049543E);  // 00495439 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049543E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495445 jnz 0x00495462
        c.eax = c.esp + 0x18u;  // 00495447 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049544B push eax
        c.ecx = c.esp + 0x14u;  // 0049544C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495450 push ecx
        c.ecx = c.esi;  // 00495451 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495453 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00495457 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495460);  // 0049545B call 0x004608A0
        c.eax = R32(c.eax);  // 00495460 mov eax, [eax]
    }
    c.edx = R32(0x8C6AD8u);  // 00495462 mov edx, [0x008C6AD8]
    W32(c.eax + 0xCu, c.edx);  // 00495468 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049546B mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495471 lea eax, [esp+0x18]
    c.ebx = 0xB97DAAB1u;  // 00495475 mov ebx, 0xB97DAAB1
    Push(c, c.eax);  // 0049547A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049547B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495481 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00495485 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049548E);  // 00495489 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049548E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495492 push ecx
    c.esi = c.eax;  // 00495493 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495495 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495499 push edx
    c.ecx = c.esi;  // 0049549A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004954A1);  // 0049549C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004954A1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004954A8 jnz 0x004954C5
        c.eax = c.esp + 0x18u;  // 004954AA lea eax, [esp+0x18]
        Push(c, c.eax);  // 004954AE push eax
        c.ecx = c.esp + 0x14u;  // 004954AF lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004954B3 push ecx
        c.ecx = c.esi;  // 004954B4 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004954B6 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004954BA mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004954C3);  // 004954BE call 0x004608A0
        c.eax = R32(c.eax);  // 004954C3 mov eax, [eax]
    }
    c.edx = R32(0x8C6A6Cu);  // 004954C5 mov edx, [0x008C6A6C]
    W32(c.eax + 0xCu, c.edx);  // 004954CB mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004954CE mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004954D4 lea eax, [esp+0x18]
    c.ebx = 0x21C62BADu;  // 004954D8 mov ebx, 0x21C62BAD
    Push(c, c.eax);  // 004954DD push eax
    c.ecx = c.ecx + 0x19Cu;  // 004954DE add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004954E4 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004954E8 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004954F1);  // 004954EC call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004954F1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004954F5 push ecx
    c.esi = c.eax;  // 004954F6 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004954F8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004954FC push edx
    c.ecx = c.esi;  // 004954FD mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495504);  // 004954FF call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495504 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049550B jnz 0x00495528
        c.eax = c.esp + 0x18u;  // 0049550D lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495511 push eax
        c.ecx = c.esp + 0x14u;  // 00495512 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495516 push ecx
        c.ecx = c.esi;  // 00495517 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495519 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049551D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495526);  // 00495521 call 0x004608A0
        c.eax = R32(c.eax);  // 00495526 mov eax, [eax]
    }
    c.edx = R32(0x8C6A60u);  // 00495528 mov edx, [0x008C6A60]
    W32(c.eax + 0xCu, c.edx);  // 0049552E mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495531 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495537 lea eax, [esp+0x18]
    c.ebx = 0xE82AA9A7u;  // 0049553B mov ebx, 0xE82AA9A7
    Push(c, c.eax);  // 00495540 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495541 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495547 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049554B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00495554);  // 0049554F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495554 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495558 push ecx
    c.esi = c.eax;  // 00495559 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0049555B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049555F push edx
    c.ecx = c.esi;  // 00495560 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495567);  // 00495562 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495567 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049556E jnz 0x0049558B
        c.eax = c.esp + 0x18u;  // 00495570 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495574 push eax
        c.ecx = c.esp + 0x14u;  // 00495575 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495579 push ecx
        c.ecx = c.esi;  // 0049557A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049557C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00495580 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495589);  // 00495584 call 0x004608A0
        c.eax = R32(c.eax);  // 00495589 mov eax, [eax]
    }
    c.edx = R32(0x8C6B14u);  // 0049558B mov edx, [0x008C6B14]
    W32(c.eax + 0xCu, c.edx);  // 00495591 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495594 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 0049559A lea eax, [esp+0x18]
    c.ebx = 0xB9E77A2Du;  // 0049559E mov ebx, 0xB9E77A2D
    Push(c, c.eax);  // 004955A3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004955A4 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004955AA mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004955AE mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004955B7);  // 004955B2 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004955B7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004955BB push ecx
    c.esi = c.eax;  // 004955BC mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004955BE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004955C2 push edx
    c.ecx = c.esi;  // 004955C3 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004955CA);  // 004955C5 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004955CA mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004955D1 jnz 0x004955EE
        c.eax = c.esp + 0x18u;  // 004955D3 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004955D7 push eax
        c.ecx = c.esp + 0x14u;  // 004955D8 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004955DC push ecx
        c.ecx = c.esi;  // 004955DD mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004955DF mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004955E3 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004955EC);  // 004955E7 call 0x004608A0
        c.eax = R32(c.eax);  // 004955EC mov eax, [eax]
    }
    c.edx = R32(0x8C6ACCu);  // 004955EE mov edx, [0x008C6ACC]
    W32(c.eax + 0xCu, c.edx);  // 004955F4 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004955F7 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004955FD lea eax, [esp+0x18]
    c.ebx = 0xB8D7F31Du;  // 00495601 mov ebx, 0xB8D7F31D
    Push(c, c.eax);  // 00495606 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495607 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049560D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00495611 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049561A);  // 00495615 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049561A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0049561E push ecx
    c.esi = c.eax;  // 0049561F mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495621 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495625 push edx
    c.ecx = c.esi;  // 00495626 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049562D);  // 00495628 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049562D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495634 jnz 0x00495651
        c.eax = c.esp + 0x18u;  // 00495636 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049563A push eax
        c.ecx = c.esp + 0x14u;  // 0049563B lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049563F push ecx
        c.ecx = c.esi;  // 00495640 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495642 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00495646 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049564F);  // 0049564A call 0x004608A0
        c.eax = R32(c.eax);  // 0049564F mov eax, [eax]
    }
    c.edx = R32(0x8C6AC0u);  // 00495651 mov edx, [0x008C6AC0]
    W32(c.eax + 0xCu, c.edx);  // 00495657 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049565A mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495660 lea eax, [esp+0x18]
    c.ebx = 0x4DCE9F18u;  // 00495664 mov ebx, 0x4DCE9F18
    Push(c, c.eax);  // 00495669 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049566A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495670 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00495674 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049567D);  // 00495678 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049567D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495681 push ecx
    c.esi = c.eax;  // 00495682 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495684 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495688 push edx
    c.ecx = c.esi;  // 00495689 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495690);  // 0049568B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495690 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495697 jnz 0x004956B4
        c.eax = c.esp + 0x18u;  // 00495699 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049569D push eax
        c.ecx = c.esp + 0x14u;  // 0049569E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004956A2 push ecx
        c.ecx = c.esi;  // 004956A3 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004956A5 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004956A9 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004956B2);  // 004956AD call 0x004608A0
        c.eax = R32(c.eax);  // 004956B2 mov eax, [eax]
    }
    c.edx = R32(0x8C6AA8u);  // 004956B4 mov edx, [0x008C6AA8]
    W32(c.eax + 0xCu, c.edx);  // 004956BA mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004956BD mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004956C3 lea eax, [esp+0x18]
    c.ebx = 0x4DC98FA7u;  // 004956C7 mov ebx, 0x4DC98FA7
    Push(c, c.eax);  // 004956CC push eax
    c.ecx = c.ecx + 0x19Cu;  // 004956CD add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004956D3 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004956D7 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004956E0);  // 004956DB call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004956E0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004956E4 push ecx
    c.esi = c.eax;  // 004956E5 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004956E7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004956EB push edx
    c.ecx = c.esi;  // 004956EC mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004956F3);  // 004956EE call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004956F3 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004956FA jnz 0x00495717
        c.eax = c.esp + 0x18u;  // 004956FC lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495700 push eax
        c.ecx = c.esp + 0x14u;  // 00495701 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495705 push ecx
        c.ecx = c.esi;  // 00495706 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495708 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049570C mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495715);  // 00495710 call 0x004608A0
        c.eax = R32(c.eax);  // 00495715 mov eax, [eax]
    }
    c.edx = R32(0x8C6AB4u);  // 00495717 mov edx, [0x008C6AB4]
    W32(c.eax + 0xCu, c.edx);  // 0049571D mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495720 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495726 lea eax, [esp+0x18]
    c.ebx = 0x88600E46u;  // 0049572A mov ebx, 0x88600E46
    Push(c, c.eax);  // 0049572F push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495730 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495736 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049573A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00495743);  // 0049573E call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495743 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495747 push ecx
    c.esi = c.eax;  // 00495748 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0049574A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049574E push edx
    c.ecx = c.esi;  // 0049574F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495756);  // 00495751 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495756 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049575D jnz 0x0049577A
        c.eax = c.esp + 0x18u;  // 0049575F lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495763 push eax
        c.ecx = c.esp + 0x14u;  // 00495764 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495768 push ecx
        c.ecx = c.esi;  // 00495769 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049576B mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049576F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495778);  // 00495773 call 0x004608A0
        c.eax = R32(c.eax);  // 00495778 mov eax, [eax]
    }
    c.edx = R32(0x8C6A9Cu);  // 0049577A mov edx, [0x008C6A9C]
    W32(c.eax + 0xCu, c.edx);  // 00495780 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495783 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495789 lea eax, [esp+0x18]
    c.ebx = 0x89508776u;  // 0049578D mov ebx, 0x89508776
    Push(c, c.eax);  // 00495792 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495793 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495799 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049579D mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004957A6);  // 004957A1 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004957A6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004957AA push ecx
    c.esi = c.eax;  // 004957AB mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004957AD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004957B1 push edx
    c.ecx = c.esi;  // 004957B2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004957B9);  // 004957B4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004957B9 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004957C0 jnz 0x004957DD
        c.eax = c.esp + 0x18u;  // 004957C2 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004957C6 push eax
        c.ecx = c.esp + 0x14u;  // 004957C7 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004957CB push ecx
        c.ecx = c.esi;  // 004957CC mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004957CE mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004957D2 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004957DB);  // 004957D6 call 0x004608A0
        c.eax = R32(c.eax);  // 004957DB mov eax, [eax]
    }
    c.edx = R32(0x8C6A90u);  // 004957DD mov edx, [0x008C6A90]
    W32(c.eax + 0xCu, c.edx);  // 004957E3 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004957E6 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004957EC lea eax, [esp+0x18]
    c.ebx = 0x1442A4BBu;  // 004957F0 mov ebx, 0x1442A4BB
    Push(c, c.eax);  // 004957F5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004957F6 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004957FC mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00495800 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00495809);  // 00495804 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495809 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0049580D push ecx
    c.esi = c.eax;  // 0049580E mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495810 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495814 push edx
    c.ecx = c.esi;  // 00495815 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049581C);  // 00495817 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049581C mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495823 jnz 0x00495840
        c.eax = c.esp + 0x18u;  // 00495825 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495829 push eax
        c.ecx = c.esp + 0x14u;  // 0049582A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049582E push ecx
        c.ecx = c.esi;  // 0049582F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495831 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00495835 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049583E);  // 00495839 call 0x004608A0
        c.eax = R32(c.eax);  // 0049583E mov eax, [eax]
    }
    c.edx = R32(0x8C6A78u);  // 00495840 mov edx, [0x008C6A78]
    W32(c.eax + 0xCu, c.edx);  // 00495846 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495849 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 0049584F lea eax, [esp+0x18]
    c.ebx = 0x1445B404u;  // 00495853 mov ebx, 0x1445B404
    Push(c, c.eax);  // 00495858 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495859 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049585F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00495863 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049586C);  // 00495867 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049586C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495870 push ecx
    c.esi = c.eax;  // 00495871 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495873 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495877 push edx
    c.ecx = c.esi;  // 00495878 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049587F);  // 0049587A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049587F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495886 jnz 0x004958A3
        c.eax = c.esp + 0x18u;  // 00495888 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049588C push eax
        c.ecx = c.esp + 0x14u;  // 0049588D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495891 push ecx
        c.ecx = c.esi;  // 00495892 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495894 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00495898 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004958A1);  // 0049589C call 0x004608A0
        c.eax = R32(c.eax);  // 004958A1 mov eax, [eax]
    }
    c.edx = R32(0x8C6A84u);  // 004958A3 mov edx, [0x008C6A84]
    W32(c.eax + 0xCu, c.edx);  // 004958A9 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004958AC mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004958B2 lea eax, [esp+0x18]
    c.ebx = 0xD6658343u;  // 004958B6 mov ebx, 0xD6658343
    Push(c, c.eax);  // 004958BB push eax
    c.ecx = c.ecx + 0x19Cu;  // 004958BC add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004958C2 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004958C6 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004958CF);  // 004958CA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004958CF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004958D3 push ecx
    c.esi = c.eax;  // 004958D4 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004958D6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004958DA push edx
    c.ecx = c.esi;  // 004958DB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004958E2);  // 004958DD call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004958E2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004958E9 jnz 0x00495906
        c.eax = c.esp + 0x18u;  // 004958EB lea eax, [esp+0x18]
        Push(c, c.eax);  // 004958EF push eax
        c.ecx = c.esp + 0x14u;  // 004958F0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004958F4 push ecx
        c.ecx = c.esi;  // 004958F5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004958F7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004958FB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495904);  // 004958FF call 0x004608A0
        c.eax = R32(c.eax);  // 00495904 mov eax, [eax]
    }
    c.edx = R32(0x8C6AF0u);  // 00495906 mov edx, [0x008C6AF0]
    W32(c.eax + 0xCu, c.edx);  // 0049590C mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049590F mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495915 lea eax, [esp+0x18]
    c.ebx = 0xD7282383u;  // 00495919 mov ebx, 0xD7282383
    Push(c, c.eax);  // 0049591E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049591F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495925 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00495929 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00495932);  // 0049592D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495932 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495936 push ecx
    c.esi = c.eax;  // 00495937 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495939 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049593D push edx
    c.ecx = c.esi;  // 0049593E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495945);  // 00495940 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495945 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049594C jnz 0x00495969
        c.eax = c.esp + 0x18u;  // 0049594E lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495952 push eax
        c.ecx = c.esp + 0x14u;  // 00495953 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495957 push ecx
        c.ecx = c.esi;  // 00495958 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049595A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049595E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495967);  // 00495962 call 0x004608A0
        c.eax = R32(c.eax);  // 00495967 mov eax, [eax]
    }
    c.edx = R32(0x8C6AE4u);  // 00495969 mov edx, [0x008C6AE4]
    W32(c.eax + 0xCu, c.edx);  // 0049596F mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495972 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495978 lea eax, [esp+0x18]
    c.ebx = 0xBEB67123u;  // 0049597C mov ebx, 0xBEB67123
    Push(c, c.eax);  // 00495981 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495982 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495988 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049598C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00495995);  // 00495990 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495995 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495999 push ecx
    c.esi = c.eax;  // 0049599A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0049599C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004959A0 push edx
    c.ecx = c.esi;  // 004959A1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004959A8);  // 004959A3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004959A8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004959AF jnz 0x004959CC
        c.eax = c.esp + 0x18u;  // 004959B1 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004959B5 push eax
        c.ecx = c.esp + 0x14u;  // 004959B6 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004959BA push ecx
        c.ecx = c.esi;  // 004959BB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004959BD mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004959C1 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004959CA);  // 004959C5 call 0x004608A0
        c.eax = R32(c.eax);  // 004959CA mov eax, [eax]
    }
    c.edx = R32(0x8C6AFCu);  // 004959CC mov edx, [0x008C6AFC]
    W32(c.eax + 0xCu, c.edx);  // 004959D2 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004959D5 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004959DB lea eax, [esp+0x18]
    c.ebx = 0xBEB1619Cu;  // 004959DF mov ebx, 0xBEB1619C
    Push(c, c.eax);  // 004959E4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004959E5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004959EB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004959EF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004959F8);  // 004959F3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004959F8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004959FC push ecx
    c.esi = c.eax;  // 004959FD mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004959FF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495A03 push edx
    c.ecx = c.esi;  // 00495A04 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495A0B);  // 00495A06 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495A0B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495A12 jnz 0x00495A2F
        c.eax = c.esp + 0x18u;  // 00495A14 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495A18 push eax
        c.ecx = c.esp + 0x14u;  // 00495A19 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495A1D push ecx
        c.ecx = c.esi;  // 00495A1E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495A20 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00495A24 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495A2D);  // 00495A28 call 0x004608A0
        c.eax = R32(c.eax);  // 00495A2D mov eax, [eax]
    }
    c.edx = R32(0x8C6B08u);  // 00495A2F mov edx, [0x008C6B08]
    W32(c.eax + 0xCu, c.edx);  // 00495A35 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495A38 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495A3E lea eax, [esp+0x18]
    c.ebx = 0x1A045E59u;  // 00495A42 mov ebx, 0x1A045E59
    Push(c, c.eax);  // 00495A47 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495A48 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495A4E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00495A52 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00495A5B);  // 00495A56 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495A5B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495A5F push ecx
    c.esi = c.eax;  // 00495A60 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495A62 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495A66 push edx
    c.ecx = c.esi;  // 00495A67 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495A6E);  // 00495A69 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495A6E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495A75 jnz 0x00495A92
        c.eax = c.esp + 0x18u;  // 00495A77 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495A7B push eax
        c.ecx = c.esp + 0x14u;  // 00495A7C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495A80 push ecx
        c.ecx = c.esi;  // 00495A81 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495A83 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00495A87 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495A90);  // 00495A8B call 0x004608A0
        c.eax = R32(c.eax);  // 00495A90 mov eax, [eax]
    }
    c.edx = R32(0x8C652Cu);  // 00495A92 mov edx, [0x008C652C]
    W32(c.eax + 0xCu, c.edx);  // 00495A98 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495A9B mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495AA1 lea eax, [esp+0x18]
    c.ebx = 0x1B49FE99u;  // 00495AA5 mov ebx, 0x1B49FE99
    Push(c, c.eax);  // 00495AAA push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495AAB add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495AB1 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00495AB5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00495ABE);  // 00495AB9 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495ABE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495AC2 push ecx
    c.esi = c.eax;  // 00495AC3 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495AC5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495AC9 push edx
    c.ecx = c.esi;  // 00495ACA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495AD1);  // 00495ACC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495AD1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495AD8 jnz 0x00495AF5
        c.eax = c.esp + 0x18u;  // 00495ADA lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495ADE push eax
        c.ecx = c.esp + 0x14u;  // 00495ADF lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495AE3 push ecx
        c.ecx = c.esi;  // 00495AE4 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495AE6 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00495AEA mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495AF3);  // 00495AEE call 0x004608A0
        c.eax = R32(c.eax);  // 00495AF3 mov eax, [eax]
    }
    c.edx = R32(0x8C6520u);  // 00495AF5 mov edx, [0x008C6520]
    W32(c.eax + 0xCu, c.edx);  // 00495AFB mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495AFE mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495B04 lea eax, [esp+0x18]
    c.ebx = 0x68D57FCBu;  // 00495B08 mov ebx, 0x68D57FCB
    Push(c, c.eax);  // 00495B0D push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495B0E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495B14 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00495B18 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00495B21);  // 00495B1C call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495B21 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495B25 push ecx
    c.esi = c.eax;  // 00495B26 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495B28 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495B2C push edx
    c.ecx = c.esi;  // 00495B2D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495B34);  // 00495B2F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495B34 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495B3B jnz 0x00495B58
        c.eax = c.esp + 0x18u;  // 00495B3D lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495B41 push eax
        c.ecx = c.esp + 0x14u;  // 00495B42 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495B46 push ecx
        c.ecx = c.esi;  // 00495B47 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495B49 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00495B4D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495B56);  // 00495B51 call 0x004608A0
        c.eax = R32(c.eax);  // 00495B56 mov eax, [eax]
    }
    c.edx = R32(0x8C6538u);  // 00495B58 mov edx, [0x008C6538]
    W32(c.eax + 0xCu, c.edx);  // 00495B5E mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495B61 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495B67 lea eax, [esp+0x18]
    c.ebx = 0x68D26F74u;  // 00495B6B mov ebx, 0x68D26F74
    Push(c, c.eax);  // 00495B70 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495B71 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495B77 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00495B7B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00495B84);  // 00495B7F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495B84 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495B88 push ecx
    c.esi = c.eax;  // 00495B89 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495B8B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495B8F push edx
    c.ecx = c.esi;  // 00495B90 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495B97);  // 00495B92 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495B97 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495B9E jnz 0x00495BBB
        c.eax = c.esp + 0x18u;  // 00495BA0 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495BA4 push eax
        c.ecx = c.esp + 0x14u;  // 00495BA5 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495BA9 push ecx
        c.ecx = c.esi;  // 00495BAA mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495BAC mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00495BB0 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495BB9);  // 00495BB4 call 0x004608A0
        c.eax = R32(c.eax);  // 00495BB9 mov eax, [eax]
    }
    c.edx = R32(0x8C6544u);  // 00495BBB mov edx, [0x008C6544]
    W32(c.eax + 0xCu, c.edx);  // 00495BC1 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495BC4 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495BCA lea eax, [esp+0x18]
    c.ebx = 0x351DE5u;  // 00495BCE mov ebx, 0x351DE5
    c.ebp = 0xB9165F85u;  // 00495BD3 mov ebp, 0xB9165F85
    Push(c, c.eax);  // 00495BD8 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495BD9 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495BDF mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 00495BE3 mov [esp+0x1C], ebp
    CallAt(c, 0x004641E0, 0x00495BEC);  // 00495BE7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495BEC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495BF0 push ecx
    c.esi = c.eax;  // 00495BF1 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495BF3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495BF7 push edx
    c.ecx = c.esi;  // 00495BF8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495BFF);  // 00495BFA call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495BFF mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495C06 jnz 0x00495C27
        c.eax = c.esp + 0x18u;  // 00495C08 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495C0C push eax
        c.ecx = c.esp + 0x14u;  // 00495C0D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495C11 push ecx
        c.ecx = c.esi;  // 00495C12 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495C14 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, 0x0u);  // 00495C18 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x00495C25);  // 00495C20 call 0x004608A0
        c.eax = R32(c.eax);  // 00495C25 mov eax, [eax]
    }
    c.edx = R32(0x8C6A0Cu);  // 00495C27 mov edx, [0x008C6A0C]
    W32(c.eax + 0xCu, c.edx);  // 00495C2D mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495C30 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495C36 lea eax, [esp+0x18]
    c.edi = 0x6279A34u;  // 00495C3A mov edi, 0x6279A34
    Push(c, c.eax);  // 00495C3F push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495C40 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00495C46 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 00495C4A mov [esp+0x1C], ebp
    CallAt(c, 0x004641E0, 0x00495C53);  // 00495C4E call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495C53 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495C57 push ecx
    c.esi = c.eax;  // 00495C58 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495C5A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495C5E push edx
    c.ecx = c.esi;  // 00495C5F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495C66);  // 00495C61 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495C66 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495C6D jnz 0x00495C8E
        c.eax = c.esp + 0x18u;  // 00495C6F lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495C73 push eax
        c.ecx = c.esp + 0x14u;  // 00495C74 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495C78 push ecx
        c.ecx = c.esi;  // 00495C79 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00495C7B mov [esp+0x20], edi
        W32(c.esp + 0x24u, 0x0u);  // 00495C7F mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x00495C8C);  // 00495C87 call 0x004608A0
        c.eax = R32(c.eax);  // 00495C8C mov eax, [eax]
    }
    c.edx = R32(0x8C6A00u);  // 00495C8E mov edx, [0x008C6A00]
    W32(c.eax + 0xCu, c.edx);  // 00495C94 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495C97 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495C9D lea eax, [esp+0x18]
    c.ebp = 0xB9165F86u;  // 00495CA1 mov ebp, 0xB9165F86
    Push(c, c.eax);  // 00495CA6 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495CA7 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495CAD mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 00495CB1 mov [esp+0x1C], ebp
    CallAt(c, 0x004641E0, 0x00495CBA);  // 00495CB5 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495CBA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495CBE push ecx
    c.esi = c.eax;  // 00495CBF mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495CC1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495CC5 push edx
    c.ecx = c.esi;  // 00495CC6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495CCD);  // 00495CC8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495CCD mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495CD4 jnz 0x00495CF5
        c.eax = c.esp + 0x18u;  // 00495CD6 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495CDA push eax
        c.ecx = c.esp + 0x14u;  // 00495CDB lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495CDF push ecx
        c.ecx = c.esi;  // 00495CE0 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495CE2 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, 0x0u);  // 00495CE6 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x00495CF3);  // 00495CEE call 0x004608A0
        c.eax = R32(c.eax);  // 00495CF3 mov eax, [eax]
    }
    c.edx = R32(0x8C6A24u);  // 00495CF5 mov edx, [0x008C6A24]
    W32(c.eax + 0xCu, c.edx);  // 00495CFB mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495CFE mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495D04 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00495D08 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495D09 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00495D0F mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 00495D13 mov [esp+0x1C], ebp
    CallAt(c, 0x004641E0, 0x00495D1C);  // 00495D17 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495D1C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495D20 push ecx
    c.esi = c.eax;  // 00495D21 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495D23 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495D27 push edx
    c.ecx = c.esi;  // 00495D28 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495D2F);  // 00495D2A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495D2F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495D36 jnz 0x00495D57
        c.eax = c.esp + 0x18u;  // 00495D38 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495D3C push eax
        c.ecx = c.esp + 0x14u;  // 00495D3D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495D41 push ecx
        c.ecx = c.esi;  // 00495D42 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00495D44 mov [esp+0x20], edi
        W32(c.esp + 0x24u, 0x0u);  // 00495D48 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x00495D55);  // 00495D50 call 0x004608A0
        c.eax = R32(c.eax);  // 00495D55 mov eax, [eax]
    }
    c.edx = R32(0x8C6A18u);  // 00495D57 mov edx, [0x008C6A18]
    W32(c.eax + 0xCu, c.edx);  // 00495D5D mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495D60 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495D66 lea eax, [esp+0x18]
    c.ebp = 0xB9165F87u;  // 00495D6A mov ebp, 0xB9165F87
    Push(c, c.eax);  // 00495D6F push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495D70 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495D76 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 00495D7A mov [esp+0x1C], ebp
    CallAt(c, 0x004641E0, 0x00495D83);  // 00495D7E call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495D83 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495D87 push ecx
    c.esi = c.eax;  // 00495D88 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495D8A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495D8E push edx
    c.ecx = c.esi;  // 00495D8F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495D96);  // 00495D91 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495D96 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495D9D jnz 0x00495DBE
        c.eax = c.esp + 0x18u;  // 00495D9F lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495DA3 push eax
        c.ecx = c.esp + 0x14u;  // 00495DA4 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495DA8 push ecx
        c.ecx = c.esi;  // 00495DA9 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495DAB mov [esp+0x20], ebx
        W32(c.esp + 0x24u, 0x0u);  // 00495DAF mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x00495DBC);  // 00495DB7 call 0x004608A0
        c.eax = R32(c.eax);  // 00495DBC mov eax, [eax]
    }
    c.edx = R32(0x8C6A3Cu);  // 00495DBE mov edx, [0x008C6A3C]
    W32(c.eax + 0xCu, c.edx);  // 00495DC4 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495DC7 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495DCD lea eax, [esp+0x18]
    Push(c, c.eax);  // 00495DD1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495DD2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00495DD8 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 00495DDC mov [esp+0x1C], ebp
    CallAt(c, 0x004641E0, 0x00495DE5);  // 00495DE0 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495DE5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495DE9 push ecx
    c.esi = c.eax;  // 00495DEA mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495DEC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495DF0 push edx
    c.ecx = c.esi;  // 00495DF1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495DF8);  // 00495DF3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495DF8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495DFF jnz 0x00495E20
        c.eax = c.esp + 0x18u;  // 00495E01 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495E05 push eax
        c.ecx = c.esp + 0x14u;  // 00495E06 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495E0A push ecx
        c.ecx = c.esi;  // 00495E0B mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00495E0D mov [esp+0x20], edi
        W32(c.esp + 0x24u, 0x0u);  // 00495E11 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x00495E1E);  // 00495E19 call 0x004608A0
        c.eax = R32(c.eax);  // 00495E1E mov eax, [eax]
    }
    c.edx = R32(0x8C6A30u);  // 00495E20 mov edx, [0x008C6A30]
    W32(c.eax + 0xCu, c.edx);  // 00495E26 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495E29 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495E2F lea eax, [esp+0x18]
    c.ebp = 0xB9165F80u;  // 00495E33 mov ebp, 0xB9165F80
    Push(c, c.eax);  // 00495E38 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495E39 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00495E3F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 00495E43 mov [esp+0x1C], ebp
    CallAt(c, 0x004641E0, 0x00495E4C);  // 00495E47 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495E4C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495E50 push ecx
    c.esi = c.eax;  // 00495E51 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495E53 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495E57 push edx
    c.ecx = c.esi;  // 00495E58 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495E5F);  // 00495E5A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495E5F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495E66 jnz 0x00495E87
        c.eax = c.esp + 0x18u;  // 00495E68 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495E6C push eax
        c.ecx = c.esp + 0x14u;  // 00495E6D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495E71 push ecx
        c.ecx = c.esi;  // 00495E72 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00495E74 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, 0x0u);  // 00495E78 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x00495E85);  // 00495E80 call 0x004608A0
        c.eax = R32(c.eax);  // 00495E85 mov eax, [eax]
    }
    c.edx = R32(0x8C6A54u);  // 00495E87 mov edx, [0x008C6A54]
    W32(c.eax + 0xCu, c.edx);  // 00495E8D mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495E90 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495E96 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00495E9A push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495E9B add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00495EA1 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 00495EA5 mov [esp+0x1C], ebp
    CallAt(c, 0x004641E0, 0x00495EAE);  // 00495EA9 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495EAE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495EB2 push ecx
    c.esi = c.eax;  // 00495EB3 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495EB5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495EB9 push edx
    c.ecx = c.esi;  // 00495EBA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495EC1);  // 00495EBC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495EC1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495EC8 jnz 0x00495EFA
        c.eax = c.esp + 0x18u;  // 00495ECA lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495ECE push eax
        c.ecx = c.esp + 0x14u;  // 00495ECF lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495ED3 push ecx
        c.ecx = c.esi;  // 00495ED4 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00495ED6 mov [esp+0x20], edi
        W32(c.esp + 0x24u, 0x0u);  // 00495EDA mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x00495EE7);  // 00495EE2 call 0x004608A0
        c.eax = R32(c.eax);  // 00495EE7 mov eax, [eax]
        c.edx = R32(0x8C6A48u);  // 00495EE9 mov edx, [0x008C6A48]
        W32(c.eax + 0xCu, c.edx);  // 00495EEF mov [eax+0x0C], edx
        c.edi = Pop(c);  // 00495EF2 pop edi
        c.esi = Pop(c);  // 00495EF3 pop esi
        c.ebp = Pop(c);  // 00495EF4 pop ebp
        c.ebx = Pop(c);  // 00495EF5 pop ebx
        c.esp = c.ebp;  // 00495EF6 mov esp, ebp
        c.ebp = Pop(c);  // 00495EF8 pop ebp
        return Ret(c);  // 00495EF9 ret
    }
    c.ecx = R32(0x8C6A48u);  // 00495EFA mov ecx, [0x008C6A48]
    c.edi = Pop(c);  // 00495F00 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 00495F01 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 00495F04 pop esi
    c.ebp = Pop(c);  // 00495F05 pop ebp
    c.ebx = Pop(c);  // 00495F06 pop ebx
    c.esp = c.ebp;  // 00495F07 mov esp, ebp
    c.ebp = Pop(c);  // 00495F09 pop ebp
    return Ret(c);  // 00495F0A ret
}

// BroLvl_oran_BuildHashMaps2 (004963B0): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13
void BroLvl_oran_BuildHashMaps2(X86Context& c) {
    Push(c, c.ebp);  // 004963B0 push ebp
    c.ebp = c.esp;  // 004963B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 004963B3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 004963B6 sub esp, 0x10
    c.ecx = R32(0x921D04u);  // 004963B9 mov ecx, [0x00921D04]
    Push(c, c.ebx);  // 004963BF push ebx
    Push(c, c.ebp);  // 004963C0 push ebp
    Push(c, c.esi);  // 004963C1 push esi
    Push(c, c.edi);  // 004963C2 push edi
    c.eax = c.esp + 0x10u;  // 004963C3 lea eax, [esp+0x10]
    c.ebp = 0x8AA69263u;  // 004963C7 mov ebp, 0x8AA69263
    c.edi = 0xCF1554D2u;  // 004963CC mov edi, 0xCF1554D2
    Push(c, c.eax);  // 004963D1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004963D2 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebp);  // 004963D8 mov [esp+0x1C], ebp
    W32(c.esp + 0x14u, c.edi);  // 004963DC mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x004963E5);  // 004963E0 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 004963E5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004963E9 push ecx
    c.esi = c.eax;  // 004963EA mov esi, eax
    c.edx = c.esp + 0x14u;  // 004963EC lea edx, [esp+0x14]
    Push(c, c.edx);  // 004963F0 push edx
    c.ecx = c.esi;  // 004963F1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004963F8);  // 004963F3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 004963F8 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 004963FC mov ecx, [esi+0x08]
    c.ebx = 0u;  // 004963FF xor ebx, ebx
    if (c.eax == c.ecx) {  // 00496403 jnz 0x00496420
        c.eax = c.esp + 0x18u;  // 00496405 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496409 push eax
        c.ecx = c.esp + 0x14u;  // 0049640A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049640E push ecx
        c.ecx = c.esi;  // 0049640F mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496411 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496415 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0049641E);  // 00496419 call 0x004608A0
        c.eax = R32(c.eax);  // 0049641E mov eax, [eax]
    }
    c.edx = R32(0x8C6580u);  // 00496420 mov edx, [0x008C6580]
    W32(c.eax + 0xCu, c.edx);  // 00496426 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496429 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 0049642F lea eax, [esp+0x18]
    c.ebp = 0x3453EC23u;  // 00496433 mov ebp, 0x3453EC23
    Push(c, c.eax);  // 00496438 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496439 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0049643F mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00496443 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049644C);  // 00496447 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049644C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496450 push ecx
    c.esi = c.eax;  // 00496451 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496453 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496457 push edx
    c.ecx = c.esi;  // 00496458 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049645F);  // 0049645A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049645F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496466 jnz 0x00496483
        c.eax = c.esp + 0x18u;  // 00496468 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049646C push eax
        c.ecx = c.esp + 0x14u;  // 0049646D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496471 push ecx
        c.ecx = c.esi;  // 00496472 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496474 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496478 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496481);  // 0049647C call 0x004608A0
        c.eax = R32(c.eax);  // 00496481 mov eax, [eax]
    }
    c.edx = R32(0x8C658Cu);  // 00496483 mov edx, [0x008C658C]
    W32(c.eax + 0xCu, c.edx);  // 00496489 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049648C mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496492 lea eax, [esp+0x18]
    c.ebp = 0x8BD5B2F2u;  // 00496496 mov ebp, 0x8BD5B2F2
    Push(c, c.eax);  // 0049649B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049649C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004964A2 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004964A6 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004964AF);  // 004964AA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004964AF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004964B3 push ecx
    c.esi = c.eax;  // 004964B4 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004964B6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004964BA push edx
    c.ecx = c.esi;  // 004964BB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004964C2);  // 004964BD call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004964C2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004964C9 jnz 0x004964E6
        c.eax = c.esp + 0x18u;  // 004964CB lea eax, [esp+0x18]
        Push(c, c.eax);  // 004964CF push eax
        c.ecx = c.esp + 0x14u;  // 004964D0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004964D4 push ecx
        c.ecx = c.esi;  // 004964D5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004964D7 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004964DB mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004964E4);  // 004964DF call 0x004608A0
        c.eax = R32(c.eax);  // 004964E4 mov eax, [eax]
    }
    c.edx = R32(0x8C6598u);  // 004964E6 mov edx, [0x008C6598]
    W32(c.eax + 0xCu, c.edx);  // 004964EC mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004964EF mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004964F5 lea eax, [esp+0x18]
    c.ebp = 0x345EAC56u;  // 004964F9 mov ebp, 0x345EAC56
    Push(c, c.eax);  // 004964FE push eax
    c.ecx = c.ecx + 0x19Cu;  // 004964FF add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00496505 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00496509 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496512);  // 0049650D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496512 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496516 push ecx
    c.esi = c.eax;  // 00496517 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496519 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049651D push edx
    c.ecx = c.esi;  // 0049651E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496525);  // 00496520 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496525 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049652C jnz 0x00496549
        c.eax = c.esp + 0x18u;  // 0049652E lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496532 push eax
        c.ecx = c.esp + 0x14u;  // 00496533 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496537 push ecx
        c.ecx = c.esi;  // 00496538 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0049653A mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 0049653E mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496547);  // 00496542 call 0x004608A0
        c.eax = R32(c.eax);  // 00496547 mov eax, [eax]
    }
    c.edx = R32(0x8C65A4u);  // 00496549 mov edx, [0x008C65A4]
    W32(c.eax + 0xCu, c.edx);  // 0049654F mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496552 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496558 lea eax, [esp+0x18]
    c.ebp = 0x8BA57D6Au;  // 0049655C mov ebp, 0x8BA57D6A
    Push(c, c.eax);  // 00496561 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496562 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00496568 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0049656C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496575);  // 00496570 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496575 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496579 push ecx
    c.esi = c.eax;  // 0049657A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0049657C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496580 push edx
    c.ecx = c.esi;  // 00496581 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496588);  // 00496583 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496588 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049658F jnz 0x004965AC
        c.eax = c.esp + 0x18u;  // 00496591 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496595 push eax
        c.ecx = c.esp + 0x14u;  // 00496596 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049659A push ecx
        c.ecx = c.esi;  // 0049659B mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0049659D mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004965A1 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004965AA);  // 004965A5 call 0x004608A0
        c.eax = R32(c.eax);  // 004965AA mov eax, [eax]
    }
    c.edx = R32(0x8C65B0u);  // 004965AC mov edx, [0x008C65B0]
    W32(c.eax + 0xCu, c.edx);  // 004965B2 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004965B5 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004965BB lea eax, [esp+0x18]
    c.ebp = 0x95F5A760u;  // 004965BF mov ebp, 0x95F5A760
    Push(c, c.eax);  // 004965C4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004965C5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004965CB mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004965CF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004965D8);  // 004965D3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004965D8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004965DC push ecx
    c.esi = c.eax;  // 004965DD mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004965DF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004965E3 push edx
    c.ecx = c.esi;  // 004965E4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004965EB);  // 004965E6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004965EB mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004965F2 jnz 0x0049660F
        c.eax = c.esp + 0x18u;  // 004965F4 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004965F8 push eax
        c.ecx = c.esp + 0x14u;  // 004965F9 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004965FD push ecx
        c.ecx = c.esi;  // 004965FE mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496600 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496604 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0049660D);  // 00496608 call 0x004608A0
        c.eax = R32(c.eax);  // 0049660D mov eax, [eax]
    }
    c.edx = R32(0x8C65BCu);  // 0049660F mov edx, [0x008C65BC]
    W32(c.eax + 0xCu, c.edx);  // 00496615 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496618 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 0049661E lea eax, [esp+0x18]
    c.ebp = 0xBEB4F706u;  // 00496622 mov ebp, 0xBEB4F706
    Push(c, c.eax);  // 00496627 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496628 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0049662E mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00496632 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049663B);  // 00496636 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049663B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0049663F push ecx
    c.esi = c.eax;  // 00496640 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496642 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496646 push edx
    c.ecx = c.esi;  // 00496647 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049664E);  // 00496649 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049664E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496655 jnz 0x00496672
        c.eax = c.esp + 0x18u;  // 00496657 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049665B push eax
        c.ecx = c.esp + 0x14u;  // 0049665C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496660 push ecx
        c.ecx = c.esi;  // 00496661 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496663 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496667 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496670);  // 0049666B call 0x004608A0
        c.eax = R32(c.eax);  // 00496670 mov eax, [eax]
    }
    c.edx = R32(0x8C65C8u);  // 00496672 mov edx, [0x008C65C8]
    W32(c.eax + 0xCu, c.edx);  // 00496678 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049667B mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496681 lea eax, [esp+0x18]
    c.ebp = 0x8BA57D74u;  // 00496685 mov ebp, 0x8BA57D74
    Push(c, c.eax);  // 0049668A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049668B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00496691 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00496695 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049669E);  // 00496699 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049669E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004966A2 push ecx
    c.esi = c.eax;  // 004966A3 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004966A5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004966A9 push edx
    c.ecx = c.esi;  // 004966AA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004966B1);  // 004966AC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004966B1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004966B8 jnz 0x004966D5
        c.eax = c.esp + 0x18u;  // 004966BA lea eax, [esp+0x18]
        Push(c, c.eax);  // 004966BE push eax
        c.ecx = c.esp + 0x14u;  // 004966BF lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004966C3 push ecx
        c.ecx = c.esi;  // 004966C4 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004966C6 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004966CA mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004966D3);  // 004966CE call 0x004608A0
        c.eax = R32(c.eax);  // 004966D3 mov eax, [eax]
    }
    c.edx = R32(0x8C65D4u);  // 004966D5 mov edx, [0x008C65D4]
    W32(c.eax + 0xCu, c.edx);  // 004966DB mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004966DE mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004966E4 lea eax, [esp+0x18]
    c.ebp = 0x95F5DF60u;  // 004966E8 mov ebp, 0x95F5DF60
    Push(c, c.eax);  // 004966ED push eax
    c.ecx = c.ecx + 0x19Cu;  // 004966EE add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004966F4 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004966F8 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496701);  // 004966FC call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496701 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496705 push ecx
    c.esi = c.eax;  // 00496706 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496708 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049670C push edx
    c.ecx = c.esi;  // 0049670D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496714);  // 0049670F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496714 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049671B jnz 0x00496738
        c.eax = c.esp + 0x18u;  // 0049671D lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496721 push eax
        c.ecx = c.esp + 0x14u;  // 00496722 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496726 push ecx
        c.ecx = c.esi;  // 00496727 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496729 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 0049672D mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496736);  // 00496731 call 0x004608A0
        c.eax = R32(c.eax);  // 00496736 mov eax, [eax]
    }
    c.edx = R32(0x8C65E0u);  // 00496738 mov edx, [0x008C65E0]
    W32(c.eax + 0xCu, c.edx);  // 0049673E mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496741 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496747 lea eax, [esp+0x18]
    c.ebp = 0xBEBBF706u;  // 0049674B mov ebp, 0xBEBBF706
    Push(c, c.eax);  // 00496750 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496751 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00496757 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0049675B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496764);  // 0049675F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496764 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496768 push ecx
    c.esi = c.eax;  // 00496769 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0049676B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049676F push edx
    c.ecx = c.esi;  // 00496770 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496777);  // 00496772 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496777 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049677E jnz 0x0049679B
        c.eax = c.esp + 0x18u;  // 00496780 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496784 push eax
        c.ecx = c.esp + 0x14u;  // 00496785 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496789 push ecx
        c.ecx = c.esi;  // 0049678A mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0049678C mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496790 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496799);  // 00496794 call 0x004608A0
        c.eax = R32(c.eax);  // 00496799 mov eax, [eax]
    }
    c.edx = R32(0x8C65ECu);  // 0049679B mov edx, [0x008C65EC]
    W32(c.eax + 0xCu, c.edx);  // 004967A1 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004967A4 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004967AA lea eax, [esp+0x18]
    c.ebp = 0x8AA69263u;  // 004967AE mov ebp, 0x8AA69263
    c.edi = 0xCDC78F5u;  // 004967B3 mov edi, 0xCDC78F5
    Push(c, c.eax);  // 004967B8 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004967B9 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004967BF mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004967C3 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004967CC);  // 004967C7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004967CC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004967D0 push ecx
    c.esi = c.eax;  // 004967D1 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004967D3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004967D7 push edx
    c.ecx = c.esi;  // 004967D8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004967DF);  // 004967DA call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004967DF mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004967E6 jnz 0x00496803
        c.eax = c.esp + 0x18u;  // 004967E8 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004967EC push eax
        c.ecx = c.esp + 0x14u;  // 004967ED lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004967F1 push ecx
        c.ecx = c.esi;  // 004967F2 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004967F4 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004967F8 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496801);  // 004967FC call 0x004608A0
        c.eax = R32(c.eax);  // 00496801 mov eax, [eax]
    }
    c.edx = R32(0x8C6610u);  // 00496803 mov edx, [0x008C6610]
    W32(c.eax + 0xCu, c.edx);  // 00496809 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049680C mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496812 lea eax, [esp+0x18]
    c.ebp = 0x140AAA8Fu;  // 00496816 mov ebp, 0x140AAA8F
    Push(c, c.eax);  // 0049681B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049681C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00496822 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00496826 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049682F);  // 0049682A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049682F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496833 push ecx
    c.esi = c.eax;  // 00496834 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496836 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049683A push edx
    c.ecx = c.esi;  // 0049683B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496842);  // 0049683D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496842 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496849 jnz 0x00496866
        c.eax = c.esp + 0x18u;  // 0049684B lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049684F push eax
        c.ecx = c.esp + 0x14u;  // 00496850 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496854 push ecx
        c.ecx = c.esi;  // 00496855 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496857 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 0049685B mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496864);  // 0049685F call 0x004608A0
        c.eax = R32(c.eax);  // 00496864 mov eax, [eax]
    }
    c.edx = R32(0x8C6628u);  // 00496866 mov edx, [0x008C6628]
    W32(c.eax + 0xCu, c.edx);  // 0049686C mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049686F mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496875 lea eax, [esp+0x18]
    c.ebp = 0x3453EC23u;  // 00496879 mov ebp, 0x3453EC23
    Push(c, c.eax);  // 0049687E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049687F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00496885 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00496889 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496892);  // 0049688D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496892 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496896 push ecx
    c.esi = c.eax;  // 00496897 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496899 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049689D push edx
    c.ecx = c.esi;  // 0049689E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004968A5);  // 004968A0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004968A5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004968AC jnz 0x004968C9
        c.eax = c.esp + 0x18u;  // 004968AE lea eax, [esp+0x18]
        Push(c, c.eax);  // 004968B2 push eax
        c.ecx = c.esp + 0x14u;  // 004968B3 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004968B7 push ecx
        c.ecx = c.esi;  // 004968B8 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004968BA mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004968BE mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004968C7);  // 004968C2 call 0x004608A0
        c.eax = R32(c.eax);  // 004968C7 mov eax, [eax]
    }
    c.edx = R32(0x8C661Cu);  // 004968C9 mov edx, [0x008C661C]
    W32(c.eax + 0xCu, c.edx);  // 004968CF mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004968D2 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004968D8 lea eax, [esp+0x18]
    c.ebp = 0x8BD5B2F2u;  // 004968DC mov ebp, 0x8BD5B2F2
    Push(c, c.eax);  // 004968E1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004968E2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004968E8 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004968EC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004968F5);  // 004968F0 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004968F5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004968F9 push ecx
    c.esi = c.eax;  // 004968FA mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004968FC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496900 push edx
    c.ecx = c.esi;  // 00496901 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496908);  // 00496903 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496908 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049690F jnz 0x0049692C
        c.eax = c.esp + 0x18u;  // 00496911 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496915 push eax
        c.ecx = c.esp + 0x14u;  // 00496916 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049691A push ecx
        c.ecx = c.esi;  // 0049691B mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0049691D mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496921 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0049692A);  // 00496925 call 0x004608A0
        c.eax = R32(c.eax);  // 0049692A mov eax, [eax]
    }
    c.edx = R32(0x8C6658u);  // 0049692C mov edx, [0x008C6658]
    W32(c.eax + 0xCu, c.edx);  // 00496932 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496935 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 0049693B lea eax, [esp+0x18]
    c.ebp = 0x345EAC56u;  // 0049693F mov ebp, 0x345EAC56
    Push(c, c.eax);  // 00496944 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496945 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0049694B mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0049694F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496958);  // 00496953 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496958 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0049695C push ecx
    c.esi = c.eax;  // 0049695D mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0049695F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496963 push edx
    c.ecx = c.esi;  // 00496964 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049696B);  // 00496966 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049696B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496972 jnz 0x0049698F
        c.eax = c.esp + 0x18u;  // 00496974 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496978 push eax
        c.ecx = c.esp + 0x14u;  // 00496979 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049697D push ecx
        c.ecx = c.esi;  // 0049697E mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496980 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496984 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0049698D);  // 00496988 call 0x004608A0
        c.eax = R32(c.eax);  // 0049698D mov eax, [eax]
    }
    c.edx = R32(0x8C6664u);  // 0049698F mov edx, [0x008C6664]
    W32(c.eax + 0xCu, c.edx);  // 00496995 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496998 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 0049699E lea eax, [esp+0x18]
    c.ebp = 0x8BA57D6Au;  // 004969A2 mov ebp, 0x8BA57D6A
    Push(c, c.eax);  // 004969A7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004969A8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004969AE mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004969B2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004969BB);  // 004969B6 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004969BB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004969BF push ecx
    c.esi = c.eax;  // 004969C0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004969C2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004969C6 push edx
    c.ecx = c.esi;  // 004969C7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004969CE);  // 004969C9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004969CE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004969D5 jnz 0x004969F2
        c.eax = c.esp + 0x18u;  // 004969D7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004969DB push eax
        c.ecx = c.esp + 0x14u;  // 004969DC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004969E0 push ecx
        c.ecx = c.esi;  // 004969E1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004969E3 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004969E7 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004969F0);  // 004969EB call 0x004608A0
        c.eax = R32(c.eax);  // 004969F0 mov eax, [eax]
    }
    c.edx = R32(0x8C6670u);  // 004969F2 mov edx, [0x008C6670]
    W32(c.eax + 0xCu, c.edx);  // 004969F8 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004969FB mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496A01 lea eax, [esp+0x18]
    c.ebp = 0x95F5A760u;  // 00496A05 mov ebp, 0x95F5A760
    Push(c, c.eax);  // 00496A0A push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496A0B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00496A11 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00496A15 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496A1E);  // 00496A19 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496A1E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496A22 push ecx
    c.esi = c.eax;  // 00496A23 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496A25 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496A29 push edx
    c.ecx = c.esi;  // 00496A2A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496A31);  // 00496A2C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496A31 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496A38 jnz 0x00496A55
        c.eax = c.esp + 0x18u;  // 00496A3A lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496A3E push eax
        c.ecx = c.esp + 0x14u;  // 00496A3F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496A43 push ecx
        c.ecx = c.esi;  // 00496A44 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496A46 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496A4A mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496A53);  // 00496A4E call 0x004608A0
        c.eax = R32(c.eax);  // 00496A53 mov eax, [eax]
    }
    c.edx = R32(0x8C667Cu);  // 00496A55 mov edx, [0x008C667C]
    W32(c.eax + 0xCu, c.edx);  // 00496A5B mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496A5E mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496A64 lea eax, [esp+0x18]
    c.ebp = 0xBEB4F706u;  // 00496A68 mov ebp, 0xBEB4F706
    Push(c, c.eax);  // 00496A6D push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496A6E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00496A74 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00496A78 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496A81);  // 00496A7C call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496A81 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496A85 push ecx
    c.esi = c.eax;  // 00496A86 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496A88 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496A8C push edx
    c.ecx = c.esi;  // 00496A8D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496A94);  // 00496A8F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496A94 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496A9B jnz 0x00496AB8
        c.eax = c.esp + 0x18u;  // 00496A9D lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496AA1 push eax
        c.ecx = c.esp + 0x14u;  // 00496AA2 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496AA6 push ecx
        c.ecx = c.esi;  // 00496AA7 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496AA9 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496AAD mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496AB6);  // 00496AB1 call 0x004608A0
        c.eax = R32(c.eax);  // 00496AB6 mov eax, [eax]
    }
    c.edx = R32(0x8C6688u);  // 00496AB8 mov edx, [0x008C6688]
    W32(c.eax + 0xCu, c.edx);  // 00496ABE mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496AC1 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496AC7 lea eax, [esp+0x18]
    c.ebp = 0x8BA57D74u;  // 00496ACB mov ebp, 0x8BA57D74
    Push(c, c.eax);  // 00496AD0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496AD1 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00496AD7 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00496ADB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496AE4);  // 00496ADF call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496AE4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496AE8 push ecx
    c.esi = c.eax;  // 00496AE9 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496AEB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496AEF push edx
    c.ecx = c.esi;  // 00496AF0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496AF7);  // 00496AF2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496AF7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496AFE jnz 0x00496B1B
        c.eax = c.esp + 0x18u;  // 00496B00 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496B04 push eax
        c.ecx = c.esp + 0x14u;  // 00496B05 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496B09 push ecx
        c.ecx = c.esi;  // 00496B0A mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496B0C mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496B10 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496B19);  // 00496B14 call 0x004608A0
        c.eax = R32(c.eax);  // 00496B19 mov eax, [eax]
    }
    c.edx = R32(0x8C6694u);  // 00496B1B mov edx, [0x008C6694]
    W32(c.eax + 0xCu, c.edx);  // 00496B21 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496B24 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496B2A lea eax, [esp+0x18]
    c.ebp = 0x95F5DF60u;  // 00496B2E mov ebp, 0x95F5DF60
    Push(c, c.eax);  // 00496B33 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496B34 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00496B3A mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00496B3E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496B47);  // 00496B42 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496B47 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496B4B push ecx
    c.esi = c.eax;  // 00496B4C mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496B4E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496B52 push edx
    c.ecx = c.esi;  // 00496B53 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496B5A);  // 00496B55 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496B5A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496B61 jnz 0x00496B7E
        c.eax = c.esp + 0x18u;  // 00496B63 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496B67 push eax
        c.ecx = c.esp + 0x14u;  // 00496B68 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496B6C push ecx
        c.ecx = c.esi;  // 00496B6D mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496B6F mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496B73 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496B7C);  // 00496B77 call 0x004608A0
        c.eax = R32(c.eax);  // 00496B7C mov eax, [eax]
    }
    c.edx = R32(0x8C66A0u);  // 00496B7E mov edx, [0x008C66A0]
    W32(c.eax + 0xCu, c.edx);  // 00496B84 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496B87 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496B8D lea eax, [esp+0x18]
    c.ebp = 0xBEBBF706u;  // 00496B91 mov ebp, 0xBEBBF706
    Push(c, c.eax);  // 00496B96 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496B97 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00496B9D mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00496BA1 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496BAA);  // 00496BA5 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496BAA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496BAE push ecx
    c.esi = c.eax;  // 00496BAF mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496BB1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496BB5 push edx
    c.ecx = c.esi;  // 00496BB6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496BBD);  // 00496BB8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496BBD mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496BC4 jnz 0x00496BE1
        c.eax = c.esp + 0x18u;  // 00496BC6 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496BCA push eax
        c.ecx = c.esp + 0x14u;  // 00496BCB lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496BCF push ecx
        c.ecx = c.esi;  // 00496BD0 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496BD2 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496BD6 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496BDF);  // 00496BDA call 0x004608A0
        c.eax = R32(c.eax);  // 00496BDF mov eax, [eax]
    }
    c.edx = R32(0x8C66ACu);  // 00496BE1 mov edx, [0x008C66AC]
    W32(c.eax + 0xCu, c.edx);  // 00496BE7 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496BEA mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496BF0 lea eax, [esp+0x18]
    c.ebp = 0x8AF9A2F2u;  // 00496BF4 mov ebp, 0x8AF9A2F2
    Push(c, c.eax);  // 00496BF9 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496BFA add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00496C00 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00496C04 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496C0D);  // 00496C08 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496C0D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496C11 push ecx
    c.esi = c.eax;  // 00496C12 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496C14 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496C18 push edx
    c.ecx = c.esi;  // 00496C19 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496C20);  // 00496C1B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496C20 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496C27 jnz 0x00496C44
        c.eax = c.esp + 0x18u;  // 00496C29 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496C2D push eax
        c.ecx = c.esp + 0x14u;  // 00496C2E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496C32 push ecx
        c.ecx = c.esi;  // 00496C33 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496C35 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496C39 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496C42);  // 00496C3D call 0x004608A0
        c.eax = R32(c.eax);  // 00496C42 mov eax, [eax]
    }
    c.edx = R32(0x8C6634u);  // 00496C44 mov edx, [0x008C6634]
    W32(c.eax + 0xCu, c.edx);  // 00496C4A mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496C4D mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496C53 lea eax, [esp+0x18]
    c.ebp = 0xE0D0EEA0u;  // 00496C57 mov ebp, 0xE0D0EEA0
    Push(c, c.eax);  // 00496C5C push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496C5D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00496C63 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00496C67 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496C70);  // 00496C6B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496C70 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496C74 push ecx
    c.esi = c.eax;  // 00496C75 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496C77 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496C7B push edx
    c.ecx = c.esi;  // 00496C7C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496C83);  // 00496C7E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496C83 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496C8A jnz 0x00496CA7
        c.eax = c.esp + 0x18u;  // 00496C8C lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496C90 push eax
        c.ecx = c.esp + 0x14u;  // 00496C91 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496C95 push ecx
        c.ecx = c.esi;  // 00496C96 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496C98 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496C9C mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496CA5);  // 00496CA0 call 0x004608A0
        c.eax = R32(c.eax);  // 00496CA5 mov eax, [eax]
    }
    c.edx = R32(0x8C6604u);  // 00496CA7 mov edx, [0x008C6604]
    W32(c.eax + 0xCu, c.edx);  // 00496CAD mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496CB0 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496CB6 lea eax, [esp+0x18]
    c.ebp = 0x8A8B7C57u;  // 00496CBA mov ebp, 0x8A8B7C57
    Push(c, c.eax);  // 00496CBF push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496CC0 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00496CC6 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00496CCA mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496CD3);  // 00496CCE call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496CD3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496CD7 push ecx
    c.esi = c.eax;  // 00496CD8 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496CDA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496CDE push edx
    c.ecx = c.esi;  // 00496CDF mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496CE6);  // 00496CE1 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496CE6 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496CED jnz 0x00496D0A
        c.eax = c.esp + 0x18u;  // 00496CEF lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496CF3 push eax
        c.ecx = c.esp + 0x14u;  // 00496CF4 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496CF8 push ecx
        c.ecx = c.esi;  // 00496CF9 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496CFB mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496CFF mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496D08);  // 00496D03 call 0x004608A0
        c.eax = R32(c.eax);  // 00496D08 mov eax, [eax]
    }
    c.edx = R32(0x8C6640u);  // 00496D0A mov edx, [0x008C6640]
    W32(c.eax + 0xCu, c.edx);  // 00496D10 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496D13 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496D19 lea eax, [esp+0x18]
    c.ebp = 0x8A8B7C54u;  // 00496D1D mov ebp, 0x8A8B7C54
    Push(c, c.eax);  // 00496D22 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496D23 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00496D29 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00496D2D mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496D36);  // 00496D31 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496D36 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496D3A push ecx
    c.esi = c.eax;  // 00496D3B mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496D3D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496D41 push edx
    c.ecx = c.esi;  // 00496D42 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496D49);  // 00496D44 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496D49 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496D50 jnz 0x00496D6D
        c.eax = c.esp + 0x18u;  // 00496D52 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496D56 push eax
        c.ecx = c.esp + 0x14u;  // 00496D57 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496D5B push ecx
        c.ecx = c.esi;  // 00496D5C mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00496D5E mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00496D62 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496D6B);  // 00496D66 call 0x004608A0
        c.eax = R32(c.eax);  // 00496D6B mov eax, [eax]
    }
    c.edx = R32(0x8C664Cu);  // 00496D6D mov edx, [0x008C664C]
    W32(c.eax + 0xCu, c.edx);  // 00496D73 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496D76 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496D7C lea eax, [esp+0x18]
    c.edi = 0xCDC78F6u;  // 00496D80 mov edi, 0xCDC78F6
    Push(c, c.eax);  // 00496D85 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496D86 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8AA69263u);  // 00496D8C mov dword ptr [esp+0x14], 0x8AA69263
    W32(c.esp + 0x1Cu, c.edi);  // 00496D94 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496D9D);  // 00496D98 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496D9D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496DA1 push ecx
    c.esi = c.eax;  // 00496DA2 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496DA4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496DA8 push edx
    c.ecx = c.esi;  // 00496DA9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496DB0);  // 00496DAB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496DB0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496DB7 jnz 0x00496DD8
        c.eax = c.esp + 0x18u;  // 00496DB9 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496DBD push eax
        c.ecx = c.esp + 0x14u;  // 00496DBE lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496DC2 push ecx
        c.ecx = c.esi;  // 00496DC3 mov ecx, esi
        W32(c.esp + 0x20u, 0x8AA69263u);  // 00496DC5 mov dword ptr [esp+0x20], 0x8AA69263
        W32(c.esp + 0x24u, c.ebx);  // 00496DCD mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496DD6);  // 00496DD1 call 0x004608A0
        c.eax = R32(c.eax);  // 00496DD6 mov eax, [eax]
    }
    c.edx = R32(0x8C66C4u);  // 00496DD8 mov edx, [0x008C66C4]
    W32(c.eax + 0xCu, c.edx);  // 00496DDE mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496DE1 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496DE7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00496DEB push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496DEC add ecx, 0x19C
    W32(c.esp + 0x14u, 0x140AAA8Fu);  // 00496DF2 mov dword ptr [esp+0x14], 0x140AAA8F
    W32(c.esp + 0x1Cu, c.edi);  // 00496DFA mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496E03);  // 00496DFE call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496E03 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496E07 push ecx
    c.esi = c.eax;  // 00496E08 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496E0A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496E0E push edx
    c.ecx = c.esi;  // 00496E0F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496E16);  // 00496E11 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496E16 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496E1D jnz 0x00496E3E
        c.eax = c.esp + 0x18u;  // 00496E1F lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496E23 push eax
        c.ecx = c.esp + 0x14u;  // 00496E24 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496E28 push ecx
        c.ecx = c.esi;  // 00496E29 mov ecx, esi
        W32(c.esp + 0x20u, 0x140AAA8Fu);  // 00496E2B mov dword ptr [esp+0x20], 0x140AAA8F
        W32(c.esp + 0x24u, c.ebx);  // 00496E33 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496E3C);  // 00496E37 call 0x004608A0
        c.eax = R32(c.eax);  // 00496E3C mov eax, [eax]
    }
    c.edx = R32(0x8C66DCu);  // 00496E3E mov edx, [0x008C66DC]
    W32(c.eax + 0xCu, c.edx);  // 00496E44 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496E47 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496E4D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00496E51 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496E52 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x3453EC23u);  // 00496E58 mov dword ptr [esp+0x14], 0x3453EC23
    W32(c.esp + 0x1Cu, c.edi);  // 00496E60 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496E69);  // 00496E64 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496E69 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496E6D push ecx
    c.esi = c.eax;  // 00496E6E mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496E70 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496E74 push edx
    c.ecx = c.esi;  // 00496E75 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496E7C);  // 00496E77 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496E7C mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496E83 jnz 0x00496EA4
        c.eax = c.esp + 0x18u;  // 00496E85 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496E89 push eax
        c.ecx = c.esp + 0x14u;  // 00496E8A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496E8E push ecx
        c.ecx = c.esi;  // 00496E8F mov ecx, esi
        W32(c.esp + 0x20u, 0x3453EC23u);  // 00496E91 mov dword ptr [esp+0x20], 0x3453EC23
        W32(c.esp + 0x24u, c.ebx);  // 00496E99 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496EA2);  // 00496E9D call 0x004608A0
        c.eax = R32(c.eax);  // 00496EA2 mov eax, [eax]
    }
    c.edx = R32(0x8C66D0u);  // 00496EA4 mov edx, [0x008C66D0]
    W32(c.eax + 0xCu, c.edx);  // 00496EAA mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496EAD mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496EB3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00496EB7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496EB8 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BD5B2F2u);  // 00496EBE mov dword ptr [esp+0x14], 0x8BD5B2F2
    W32(c.esp + 0x1Cu, c.edi);  // 00496EC6 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496ECF);  // 00496ECA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496ECF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496ED3 push ecx
    c.esi = c.eax;  // 00496ED4 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496ED6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496EDA push edx
    c.ecx = c.esi;  // 00496EDB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496EE2);  // 00496EDD call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496EE2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496EE9 jnz 0x00496F0A
        c.eax = c.esp + 0x18u;  // 00496EEB lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496EEF push eax
        c.ecx = c.esp + 0x14u;  // 00496EF0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496EF4 push ecx
        c.ecx = c.esi;  // 00496EF5 mov ecx, esi
        W32(c.esp + 0x20u, 0x8BD5B2F2u);  // 00496EF7 mov dword ptr [esp+0x20], 0x8BD5B2F2
        W32(c.esp + 0x24u, c.ebx);  // 00496EFF mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496F08);  // 00496F03 call 0x004608A0
        c.eax = R32(c.eax);  // 00496F08 mov eax, [eax]
    }
    c.edx = R32(0x8C670Cu);  // 00496F0A mov edx, [0x008C670C]
    W32(c.eax + 0xCu, c.edx);  // 00496F10 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496F13 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496F19 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00496F1D push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496F1E add ecx, 0x19C
    W32(c.esp + 0x14u, 0x345EAC56u);  // 00496F24 mov dword ptr [esp+0x14], 0x345EAC56
    W32(c.esp + 0x1Cu, c.edi);  // 00496F2C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496F35);  // 00496F30 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496F35 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496F39 push ecx
    c.esi = c.eax;  // 00496F3A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496F3C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496F40 push edx
    c.ecx = c.esi;  // 00496F41 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496F48);  // 00496F43 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496F48 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496F4F jnz 0x00496F70
        c.eax = c.esp + 0x18u;  // 00496F51 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496F55 push eax
        c.ecx = c.esp + 0x14u;  // 00496F56 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496F5A push ecx
        c.ecx = c.esi;  // 00496F5B mov ecx, esi
        W32(c.esp + 0x20u, 0x345EAC56u);  // 00496F5D mov dword ptr [esp+0x20], 0x345EAC56
        W32(c.esp + 0x24u, c.ebx);  // 00496F65 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496F6E);  // 00496F69 call 0x004608A0
        c.eax = R32(c.eax);  // 00496F6E mov eax, [eax]
    }
    c.edx = R32(0x8C6718u);  // 00496F70 mov edx, [0x008C6718]
    W32(c.eax + 0xCu, c.edx);  // 00496F76 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496F79 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496F7F lea eax, [esp+0x18]
    Push(c, c.eax);  // 00496F83 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496F84 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BA57D6Au);  // 00496F8A mov dword ptr [esp+0x14], 0x8BA57D6A
    W32(c.esp + 0x1Cu, c.edi);  // 00496F92 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00496F9B);  // 00496F96 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496F9B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496F9F push ecx
    c.esi = c.eax;  // 00496FA0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496FA2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496FA6 push edx
    c.ecx = c.esi;  // 00496FA7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00496FAE);  // 00496FA9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00496FAE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496FB5 jnz 0x00496FD6
        c.eax = c.esp + 0x18u;  // 00496FB7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496FBB push eax
        c.ecx = c.esp + 0x14u;  // 00496FBC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496FC0 push ecx
        c.ecx = c.esi;  // 00496FC1 mov ecx, esi
        W32(c.esp + 0x20u, 0x8BA57D6Au);  // 00496FC3 mov dword ptr [esp+0x20], 0x8BA57D6A
        W32(c.esp + 0x24u, c.ebx);  // 00496FCB mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00496FD4);  // 00496FCF call 0x004608A0
        c.eax = R32(c.eax);  // 00496FD4 mov eax, [eax]
    }
    c.edx = R32(0x8C6724u);  // 00496FD6 mov edx, [0x008C6724]
    W32(c.eax + 0xCu, c.edx);  // 00496FDC mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496FDF mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00496FE5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00496FE9 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496FEA add ecx, 0x19C
    W32(c.esp + 0x14u, 0x95F5A760u);  // 00496FF0 mov dword ptr [esp+0x14], 0x95F5A760
    W32(c.esp + 0x1Cu, c.edi);  // 00496FF8 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497001);  // 00496FFC call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497001 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497005 push ecx
    c.esi = c.eax;  // 00497006 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497008 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049700C push edx
    c.ecx = c.esi;  // 0049700D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497014);  // 0049700F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497014 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049701B jnz 0x0049703C
        c.eax = c.esp + 0x18u;  // 0049701D lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497021 push eax
        c.ecx = c.esp + 0x14u;  // 00497022 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497026 push ecx
        c.ecx = c.esi;  // 00497027 mov ecx, esi
        W32(c.esp + 0x20u, 0x95F5A760u);  // 00497029 mov dword ptr [esp+0x20], 0x95F5A760
        W32(c.esp + 0x24u, c.ebx);  // 00497031 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0049703A);  // 00497035 call 0x004608A0
        c.eax = R32(c.eax);  // 0049703A mov eax, [eax]
    }
    c.edx = R32(0x8C6730u);  // 0049703C mov edx, [0x008C6730]
    W32(c.eax + 0xCu, c.edx);  // 00497042 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497045 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 0049704B lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049704F push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497050 add ecx, 0x19C
    W32(c.esp + 0x14u, 0xBEB4F706u);  // 00497056 mov dword ptr [esp+0x14], 0xBEB4F706
    W32(c.esp + 0x1Cu, c.edi);  // 0049705E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497067);  // 00497062 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497067 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0049706B push ecx
    c.esi = c.eax;  // 0049706C mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0049706E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497072 push edx
    c.ecx = c.esi;  // 00497073 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049707A);  // 00497075 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049707A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497081 jnz 0x004970A2
        c.eax = c.esp + 0x18u;  // 00497083 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497087 push eax
        c.ecx = c.esp + 0x14u;  // 00497088 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049708C push ecx
        c.ecx = c.esi;  // 0049708D mov ecx, esi
        W32(c.esp + 0x20u, 0xBEB4F706u);  // 0049708F mov dword ptr [esp+0x20], 0xBEB4F706
        W32(c.esp + 0x24u, c.ebx);  // 00497097 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004970A0);  // 0049709B call 0x004608A0
        c.eax = R32(c.eax);  // 004970A0 mov eax, [eax]
    }
    c.edx = R32(0x8C673Cu);  // 004970A2 mov edx, [0x008C673C]
    W32(c.eax + 0xCu, c.edx);  // 004970A8 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004970AB mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004970B1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004970B5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004970B6 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BA57D74u);  // 004970BC mov dword ptr [esp+0x14], 0x8BA57D74
    W32(c.esp + 0x1Cu, c.edi);  // 004970C4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004970CD);  // 004970C8 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004970CD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004970D1 push ecx
    c.esi = c.eax;  // 004970D2 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004970D4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004970D8 push edx
    c.ecx = c.esi;  // 004970D9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004970E0);  // 004970DB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004970E0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004970E7 jnz 0x00497108
        c.eax = c.esp + 0x18u;  // 004970E9 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004970ED push eax
        c.ecx = c.esp + 0x14u;  // 004970EE lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004970F2 push ecx
        c.ecx = c.esi;  // 004970F3 mov ecx, esi
        W32(c.esp + 0x20u, 0x8BA57D74u);  // 004970F5 mov dword ptr [esp+0x20], 0x8BA57D74
        W32(c.esp + 0x24u, c.ebx);  // 004970FD mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497106);  // 00497101 call 0x004608A0
        c.eax = R32(c.eax);  // 00497106 mov eax, [eax]
    }
    c.edx = R32(0x8C6748u);  // 00497108 mov edx, [0x008C6748]
    W32(c.eax + 0xCu, c.edx);  // 0049710E mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497111 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497117 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049711B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049711C add ecx, 0x19C
    W32(c.esp + 0x14u, 0x95F5DF60u);  // 00497122 mov dword ptr [esp+0x14], 0x95F5DF60
    W32(c.esp + 0x1Cu, c.edi);  // 0049712A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497133);  // 0049712E call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497133 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497137 push ecx
    c.esi = c.eax;  // 00497138 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0049713A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049713E push edx
    c.ecx = c.esi;  // 0049713F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497146);  // 00497141 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497146 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049714D jnz 0x0049716E
        c.eax = c.esp + 0x18u;  // 0049714F lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497153 push eax
        c.ecx = c.esp + 0x14u;  // 00497154 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497158 push ecx
        c.ecx = c.esi;  // 00497159 mov ecx, esi
        W32(c.esp + 0x20u, 0x95F5DF60u);  // 0049715B mov dword ptr [esp+0x20], 0x95F5DF60
        W32(c.esp + 0x24u, c.ebx);  // 00497163 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0049716C);  // 00497167 call 0x004608A0
        c.eax = R32(c.eax);  // 0049716C mov eax, [eax]
    }
    c.edx = R32(0x8C6754u);  // 0049716E mov edx, [0x008C6754]
    W32(c.eax + 0xCu, c.edx);  // 00497174 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497177 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 0049717D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497181 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497182 add ecx, 0x19C
    W32(c.esp + 0x14u, 0xBEBBF706u);  // 00497188 mov dword ptr [esp+0x14], 0xBEBBF706
    W32(c.esp + 0x1Cu, c.edi);  // 00497190 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497199);  // 00497194 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497199 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0049719D push ecx
    c.esi = c.eax;  // 0049719E mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004971A0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004971A4 push edx
    c.ecx = c.esi;  // 004971A5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004971AC);  // 004971A7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004971AC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004971B3 jnz 0x004971D4
        c.eax = c.esp + 0x18u;  // 004971B5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004971B9 push eax
        c.ecx = c.esp + 0x14u;  // 004971BA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004971BE push ecx
        c.ecx = c.esi;  // 004971BF mov ecx, esi
        W32(c.esp + 0x20u, 0xBEBBF706u);  // 004971C1 mov dword ptr [esp+0x20], 0xBEBBF706
        W32(c.esp + 0x24u, c.ebx);  // 004971C9 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004971D2);  // 004971CD call 0x004608A0
        c.eax = R32(c.eax);  // 004971D2 mov eax, [eax]
    }
    c.edx = R32(0x8C6760u);  // 004971D4 mov edx, [0x008C6760]
    W32(c.eax + 0xCu, c.edx);  // 004971DA mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004971DD mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004971E3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004971E7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004971E8 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8AF9A2F2u);  // 004971EE mov dword ptr [esp+0x14], 0x8AF9A2F2
    W32(c.esp + 0x1Cu, c.edi);  // 004971F6 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004971FF);  // 004971FA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004971FF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497203 push ecx
    c.esi = c.eax;  // 00497204 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497206 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049720A push edx
    c.ecx = c.esi;  // 0049720B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497212);  // 0049720D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497212 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497219 jnz 0x0049723A
        c.eax = c.esp + 0x18u;  // 0049721B lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049721F push eax
        c.ecx = c.esp + 0x14u;  // 00497220 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497224 push ecx
        c.ecx = c.esi;  // 00497225 mov ecx, esi
        W32(c.esp + 0x20u, 0x8AF9A2F2u);  // 00497227 mov dword ptr [esp+0x20], 0x8AF9A2F2
        W32(c.esp + 0x24u, c.ebx);  // 0049722F mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497238);  // 00497233 call 0x004608A0
        c.eax = R32(c.eax);  // 00497238 mov eax, [eax]
    }
    c.edx = R32(0x8C66E8u);  // 0049723A mov edx, [0x008C66E8]
    W32(c.eax + 0xCu, c.edx);  // 00497240 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497243 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497249 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049724D push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049724E add ecx, 0x19C
    W32(c.esp + 0x14u, 0xE0D0EEA0u);  // 00497254 mov dword ptr [esp+0x14], 0xE0D0EEA0
    W32(c.esp + 0x1Cu, c.edi);  // 0049725C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497265);  // 00497260 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497265 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497269 push ecx
    c.esi = c.eax;  // 0049726A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0049726C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497270 push edx
    c.ecx = c.esi;  // 00497271 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497278);  // 00497273 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497278 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049727F jnz 0x004972A0
        c.eax = c.esp + 0x18u;  // 00497281 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497285 push eax
        c.ecx = c.esp + 0x14u;  // 00497286 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049728A push ecx
        c.ecx = c.esi;  // 0049728B mov ecx, esi
        W32(c.esp + 0x20u, 0xE0D0EEA0u);  // 0049728D mov dword ptr [esp+0x20], 0xE0D0EEA0
        W32(c.esp + 0x24u, c.ebx);  // 00497295 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0049729E);  // 00497299 call 0x004608A0
        c.eax = R32(c.eax);  // 0049729E mov eax, [eax]
    }
    c.edx = R32(0x8C66B8u);  // 004972A0 mov edx, [0x008C66B8]
    W32(c.eax + 0xCu, c.edx);  // 004972A6 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004972A9 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004972AF lea eax, [esp+0x18]
    Push(c, c.eax);  // 004972B3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004972B4 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8A8B7C57u);  // 004972BA mov dword ptr [esp+0x14], 0x8A8B7C57
    W32(c.esp + 0x1Cu, c.edi);  // 004972C2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004972CB);  // 004972C6 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004972CB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004972CF push ecx
    c.esi = c.eax;  // 004972D0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004972D2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004972D6 push edx
    c.ecx = c.esi;  // 004972D7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004972DE);  // 004972D9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004972DE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004972E5 jnz 0x00497306
        c.eax = c.esp + 0x18u;  // 004972E7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004972EB push eax
        c.ecx = c.esp + 0x14u;  // 004972EC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004972F0 push ecx
        c.ecx = c.esi;  // 004972F1 mov ecx, esi
        W32(c.esp + 0x20u, 0x8A8B7C57u);  // 004972F3 mov dword ptr [esp+0x20], 0x8A8B7C57
        W32(c.esp + 0x24u, c.ebx);  // 004972FB mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497304);  // 004972FF call 0x004608A0
        c.eax = R32(c.eax);  // 00497304 mov eax, [eax]
    }
    c.edx = R32(0x8C66F4u);  // 00497306 mov edx, [0x008C66F4]
    W32(c.eax + 0xCu, c.edx);  // 0049730C mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049730F mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497315 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497319 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049731A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00497320 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00497324 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049732D);  // 00497328 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049732D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497331 push ecx
    c.esi = c.eax;  // 00497332 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497334 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497338 push edx
    c.ecx = c.esi;  // 00497339 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497340);  // 0049733B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497340 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497347 jnz 0x00497364
        c.eax = c.esp + 0x18u;  // 00497349 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049734D push eax
        c.ecx = c.esp + 0x14u;  // 0049734E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497352 push ecx
        c.ecx = c.esi;  // 00497353 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00497355 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00497359 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497362);  // 0049735D call 0x004608A0
        c.eax = R32(c.eax);  // 00497362 mov eax, [eax]
    }
    c.edx = R32(0x8C6700u);  // 00497364 mov edx, [0x008C6700]
    W32(c.eax + 0xCu, c.edx);  // 0049736A mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049736D mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497373 lea eax, [esp+0x18]
    c.edi = 0xCDC78F7u;  // 00497377 mov edi, 0xCDC78F7
    Push(c, c.eax);  // 0049737C push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049737D add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8AA69263u);  // 00497383 mov dword ptr [esp+0x14], 0x8AA69263
    W32(c.esp + 0x1Cu, c.edi);  // 0049738B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497394);  // 0049738F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497394 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497398 push ecx
    c.esi = c.eax;  // 00497399 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0049739B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049739F push edx
    c.ecx = c.esi;  // 004973A0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004973A7);  // 004973A2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004973A7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004973AE jnz 0x004973CF
        c.eax = c.esp + 0x18u;  // 004973B0 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004973B4 push eax
        c.ecx = c.esp + 0x14u;  // 004973B5 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004973B9 push ecx
        c.ecx = c.esi;  // 004973BA mov ecx, esi
        W32(c.esp + 0x20u, 0x8AA69263u);  // 004973BC mov dword ptr [esp+0x20], 0x8AA69263
        W32(c.esp + 0x24u, c.ebx);  // 004973C4 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004973CD);  // 004973C8 call 0x004608A0
        c.eax = R32(c.eax);  // 004973CD mov eax, [eax]
    }
    c.edx = R32(0x8C6778u);  // 004973CF mov edx, [0x008C6778]
    W32(c.eax + 0xCu, c.edx);  // 004973D5 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004973D8 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004973DE lea eax, [esp+0x18]
    Push(c, c.eax);  // 004973E2 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004973E3 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x140AAA8Fu);  // 004973E9 mov dword ptr [esp+0x14], 0x140AAA8F
    W32(c.esp + 0x1Cu, c.edi);  // 004973F1 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004973FA);  // 004973F5 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004973FA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004973FE push ecx
    c.esi = c.eax;  // 004973FF mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497401 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497405 push edx
    c.ecx = c.esi;  // 00497406 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049740D);  // 00497408 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049740D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497414 jnz 0x00497435
        c.eax = c.esp + 0x18u;  // 00497416 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049741A push eax
        c.ecx = c.esp + 0x14u;  // 0049741B lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049741F push ecx
        c.ecx = c.esi;  // 00497420 mov ecx, esi
        W32(c.esp + 0x20u, 0x140AAA8Fu);  // 00497422 mov dword ptr [esp+0x20], 0x140AAA8F
        W32(c.esp + 0x24u, c.ebx);  // 0049742A mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497433);  // 0049742E call 0x004608A0
        c.eax = R32(c.eax);  // 00497433 mov eax, [eax]
    }
    c.edx = R32(0x8C6790u);  // 00497435 mov edx, [0x008C6790]
    W32(c.eax + 0xCu, c.edx);  // 0049743B mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049743E mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497444 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497448 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497449 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x3453EC23u);  // 0049744F mov dword ptr [esp+0x14], 0x3453EC23
    W32(c.esp + 0x1Cu, c.edi);  // 00497457 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497460);  // 0049745B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497460 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497464 push ecx
    c.esi = c.eax;  // 00497465 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497467 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049746B push edx
    c.ecx = c.esi;  // 0049746C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497473);  // 0049746E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497473 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049747A jnz 0x0049749B
        c.eax = c.esp + 0x18u;  // 0049747C lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497480 push eax
        c.ecx = c.esp + 0x14u;  // 00497481 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497485 push ecx
        c.ecx = c.esi;  // 00497486 mov ecx, esi
        W32(c.esp + 0x20u, 0x3453EC23u);  // 00497488 mov dword ptr [esp+0x20], 0x3453EC23
        W32(c.esp + 0x24u, c.ebx);  // 00497490 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497499);  // 00497494 call 0x004608A0
        c.eax = R32(c.eax);  // 00497499 mov eax, [eax]
    }
    c.edx = R32(0x8C6784u);  // 0049749B mov edx, [0x008C6784]
    W32(c.eax + 0xCu, c.edx);  // 004974A1 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004974A4 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004974AA lea eax, [esp+0x18]
    Push(c, c.eax);  // 004974AE push eax
    c.ecx = c.ecx + 0x19Cu;  // 004974AF add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BD5B2F2u);  // 004974B5 mov dword ptr [esp+0x14], 0x8BD5B2F2
    W32(c.esp + 0x1Cu, c.edi);  // 004974BD mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004974C6);  // 004974C1 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004974C6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004974CA push ecx
    c.esi = c.eax;  // 004974CB mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004974CD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004974D1 push edx
    c.ecx = c.esi;  // 004974D2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004974D9);  // 004974D4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004974D9 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004974E0 jnz 0x00497501
        c.eax = c.esp + 0x18u;  // 004974E2 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004974E6 push eax
        c.ecx = c.esp + 0x14u;  // 004974E7 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004974EB push ecx
        c.ecx = c.esi;  // 004974EC mov ecx, esi
        W32(c.esp + 0x20u, 0x8BD5B2F2u);  // 004974EE mov dword ptr [esp+0x20], 0x8BD5B2F2
        W32(c.esp + 0x24u, c.ebx);  // 004974F6 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004974FF);  // 004974FA call 0x004608A0
        c.eax = R32(c.eax);  // 004974FF mov eax, [eax]
    }
    c.edx = R32(0x8C67C0u);  // 00497501 mov edx, [0x008C67C0]
    W32(c.eax + 0xCu, c.edx);  // 00497507 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049750A mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497510 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497514 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497515 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x345EAC56u);  // 0049751B mov dword ptr [esp+0x14], 0x345EAC56
    W32(c.esp + 0x1Cu, c.edi);  // 00497523 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049752C);  // 00497527 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049752C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497530 push ecx
    c.esi = c.eax;  // 00497531 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497533 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497537 push edx
    c.ecx = c.esi;  // 00497538 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049753F);  // 0049753A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049753F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497546 jnz 0x00497567
        c.eax = c.esp + 0x18u;  // 00497548 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049754C push eax
        c.ecx = c.esp + 0x14u;  // 0049754D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497551 push ecx
        c.ecx = c.esi;  // 00497552 mov ecx, esi
        W32(c.esp + 0x20u, 0x345EAC56u);  // 00497554 mov dword ptr [esp+0x20], 0x345EAC56
        W32(c.esp + 0x24u, c.ebx);  // 0049755C mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497565);  // 00497560 call 0x004608A0
        c.eax = R32(c.eax);  // 00497565 mov eax, [eax]
    }
    c.edx = R32(0x8C67CCu);  // 00497567 mov edx, [0x008C67CC]
    W32(c.eax + 0xCu, c.edx);  // 0049756D mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497570 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497576 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049757A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049757B add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BA57D6Au);  // 00497581 mov dword ptr [esp+0x14], 0x8BA57D6A
    W32(c.esp + 0x1Cu, c.edi);  // 00497589 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497592);  // 0049758D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497592 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497596 push ecx
    c.esi = c.eax;  // 00497597 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497599 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049759D push edx
    c.ecx = c.esi;  // 0049759E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004975A5);  // 004975A0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004975A5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004975AC jnz 0x004975CD
        c.eax = c.esp + 0x18u;  // 004975AE lea eax, [esp+0x18]
        Push(c, c.eax);  // 004975B2 push eax
        c.ecx = c.esp + 0x14u;  // 004975B3 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004975B7 push ecx
        c.ecx = c.esi;  // 004975B8 mov ecx, esi
        W32(c.esp + 0x20u, 0x8BA57D6Au);  // 004975BA mov dword ptr [esp+0x20], 0x8BA57D6A
        W32(c.esp + 0x24u, c.ebx);  // 004975C2 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004975CB);  // 004975C6 call 0x004608A0
        c.eax = R32(c.eax);  // 004975CB mov eax, [eax]
    }
    c.edx = R32(0x8C67D8u);  // 004975CD mov edx, [0x008C67D8]
    W32(c.eax + 0xCu, c.edx);  // 004975D3 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004975D6 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004975DC lea eax, [esp+0x18]
    Push(c, c.eax);  // 004975E0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004975E1 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x95F5A760u);  // 004975E7 mov dword ptr [esp+0x14], 0x95F5A760
    W32(c.esp + 0x1Cu, c.edi);  // 004975EF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004975F8);  // 004975F3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004975F8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004975FC push ecx
    c.esi = c.eax;  // 004975FD mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004975FF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497603 push edx
    c.ecx = c.esi;  // 00497604 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049760B);  // 00497606 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049760B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497612 jnz 0x00497633
        c.eax = c.esp + 0x18u;  // 00497614 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497618 push eax
        c.ecx = c.esp + 0x14u;  // 00497619 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049761D push ecx
        c.ecx = c.esi;  // 0049761E mov ecx, esi
        W32(c.esp + 0x20u, 0x95F5A760u);  // 00497620 mov dword ptr [esp+0x20], 0x95F5A760
        W32(c.esp + 0x24u, c.ebx);  // 00497628 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497631);  // 0049762C call 0x004608A0
        c.eax = R32(c.eax);  // 00497631 mov eax, [eax]
    }
    c.edx = R32(0x8C67E4u);  // 00497633 mov edx, [0x008C67E4]
    W32(c.eax + 0xCu, c.edx);  // 00497639 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049763C mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497642 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497646 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497647 add ecx, 0x19C
    W32(c.esp + 0x14u, 0xBEB4F706u);  // 0049764D mov dword ptr [esp+0x14], 0xBEB4F706
    W32(c.esp + 0x1Cu, c.edi);  // 00497655 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049765E);  // 00497659 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049765E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497662 push ecx
    c.esi = c.eax;  // 00497663 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497665 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497669 push edx
    c.ecx = c.esi;  // 0049766A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497671);  // 0049766C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497671 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497678 jnz 0x00497699
        c.eax = c.esp + 0x18u;  // 0049767A lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049767E push eax
        c.ecx = c.esp + 0x14u;  // 0049767F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497683 push ecx
        c.ecx = c.esi;  // 00497684 mov ecx, esi
        W32(c.esp + 0x20u, 0xBEB4F706u);  // 00497686 mov dword ptr [esp+0x20], 0xBEB4F706
        W32(c.esp + 0x24u, c.ebx);  // 0049768E mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497697);  // 00497692 call 0x004608A0
        c.eax = R32(c.eax);  // 00497697 mov eax, [eax]
    }
    c.edx = R32(0x8C67F0u);  // 00497699 mov edx, [0x008C67F0]
    W32(c.eax + 0xCu, c.edx);  // 0049769F mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004976A2 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004976A8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004976AC push eax
    c.ecx = c.ecx + 0x19Cu;  // 004976AD add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BA57D74u);  // 004976B3 mov dword ptr [esp+0x14], 0x8BA57D74
    W32(c.esp + 0x1Cu, c.edi);  // 004976BB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004976C4);  // 004976BF call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004976C4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004976C8 push ecx
    c.esi = c.eax;  // 004976C9 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004976CB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004976CF push edx
    c.ecx = c.esi;  // 004976D0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004976D7);  // 004976D2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004976D7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004976DE jnz 0x004976FF
        c.eax = c.esp + 0x18u;  // 004976E0 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004976E4 push eax
        c.ecx = c.esp + 0x14u;  // 004976E5 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004976E9 push ecx
        c.ecx = c.esi;  // 004976EA mov ecx, esi
        W32(c.esp + 0x20u, 0x8BA57D74u);  // 004976EC mov dword ptr [esp+0x20], 0x8BA57D74
        W32(c.esp + 0x24u, c.ebx);  // 004976F4 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004976FD);  // 004976F8 call 0x004608A0
        c.eax = R32(c.eax);  // 004976FD mov eax, [eax]
    }
    c.edx = R32(0x8C67FCu);  // 004976FF mov edx, [0x008C67FC]
    W32(c.eax + 0xCu, c.edx);  // 00497705 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497708 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 0049770E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497712 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497713 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x95F5DF60u);  // 00497719 mov dword ptr [esp+0x14], 0x95F5DF60
    W32(c.esp + 0x1Cu, c.edi);  // 00497721 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049772A);  // 00497725 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049772A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0049772E push ecx
    c.esi = c.eax;  // 0049772F mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497731 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497735 push edx
    c.ecx = c.esi;  // 00497736 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049773D);  // 00497738 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049773D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497744 jnz 0x00497765
        c.eax = c.esp + 0x18u;  // 00497746 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049774A push eax
        c.ecx = c.esp + 0x14u;  // 0049774B lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049774F push ecx
        c.ecx = c.esi;  // 00497750 mov ecx, esi
        W32(c.esp + 0x20u, 0x95F5DF60u);  // 00497752 mov dword ptr [esp+0x20], 0x95F5DF60
        W32(c.esp + 0x24u, c.ebx);  // 0049775A mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497763);  // 0049775E call 0x004608A0
        c.eax = R32(c.eax);  // 00497763 mov eax, [eax]
    }
    c.edx = R32(0x8C6808u);  // 00497765 mov edx, [0x008C6808]
    W32(c.eax + 0xCu, c.edx);  // 0049776B mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049776E mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497774 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497778 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497779 add ecx, 0x19C
    W32(c.esp + 0x14u, 0xBEBBF706u);  // 0049777F mov dword ptr [esp+0x14], 0xBEBBF706
    W32(c.esp + 0x1Cu, c.edi);  // 00497787 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497790);  // 0049778B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497790 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497794 push ecx
    c.esi = c.eax;  // 00497795 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497797 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049779B push edx
    c.ecx = c.esi;  // 0049779C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004977A3);  // 0049779E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004977A3 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004977AA jnz 0x004977CB
        c.eax = c.esp + 0x18u;  // 004977AC lea eax, [esp+0x18]
        Push(c, c.eax);  // 004977B0 push eax
        c.ecx = c.esp + 0x14u;  // 004977B1 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004977B5 push ecx
        c.ecx = c.esi;  // 004977B6 mov ecx, esi
        W32(c.esp + 0x20u, 0xBEBBF706u);  // 004977B8 mov dword ptr [esp+0x20], 0xBEBBF706
        W32(c.esp + 0x24u, c.ebx);  // 004977C0 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004977C9);  // 004977C4 call 0x004608A0
        c.eax = R32(c.eax);  // 004977C9 mov eax, [eax]
    }
    c.edx = R32(0x8C6814u);  // 004977CB mov edx, [0x008C6814]
    W32(c.eax + 0xCu, c.edx);  // 004977D1 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004977D4 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004977DA lea eax, [esp+0x18]
    Push(c, c.eax);  // 004977DE push eax
    c.ecx = c.ecx + 0x19Cu;  // 004977DF add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8AF9A2F2u);  // 004977E5 mov dword ptr [esp+0x14], 0x8AF9A2F2
    W32(c.esp + 0x1Cu, c.edi);  // 004977ED mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004977F6);  // 004977F1 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004977F6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004977FA push ecx
    c.esi = c.eax;  // 004977FB mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004977FD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497801 push edx
    c.ecx = c.esi;  // 00497802 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497809);  // 00497804 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497809 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497810 jnz 0x00497831
        c.eax = c.esp + 0x18u;  // 00497812 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497816 push eax
        c.ecx = c.esp + 0x14u;  // 00497817 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049781B push ecx
        c.ecx = c.esi;  // 0049781C mov ecx, esi
        W32(c.esp + 0x20u, 0x8AF9A2F2u);  // 0049781E mov dword ptr [esp+0x20], 0x8AF9A2F2
        W32(c.esp + 0x24u, c.ebx);  // 00497826 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0049782F);  // 0049782A call 0x004608A0
        c.eax = R32(c.eax);  // 0049782F mov eax, [eax]
    }
    c.edx = R32(0x8C679Cu);  // 00497831 mov edx, [0x008C679C]
    W32(c.eax + 0xCu, c.edx);  // 00497837 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049783A mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497840 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497844 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497845 add ecx, 0x19C
    W32(c.esp + 0x14u, 0xE0D0EEA0u);  // 0049784B mov dword ptr [esp+0x14], 0xE0D0EEA0
    W32(c.esp + 0x1Cu, c.edi);  // 00497853 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049785C);  // 00497857 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049785C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497860 push ecx
    c.esi = c.eax;  // 00497861 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497863 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497867 push edx
    c.ecx = c.esi;  // 00497868 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049786F);  // 0049786A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049786F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497876 jnz 0x00497897
        c.eax = c.esp + 0x18u;  // 00497878 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049787C push eax
        c.ecx = c.esp + 0x14u;  // 0049787D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497881 push ecx
        c.ecx = c.esi;  // 00497882 mov ecx, esi
        W32(c.esp + 0x20u, 0xE0D0EEA0u);  // 00497884 mov dword ptr [esp+0x20], 0xE0D0EEA0
        W32(c.esp + 0x24u, c.ebx);  // 0049788C mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497895);  // 00497890 call 0x004608A0
        c.eax = R32(c.eax);  // 00497895 mov eax, [eax]
    }
    c.edx = R32(0x8C676Cu);  // 00497897 mov edx, [0x008C676C]
    W32(c.eax + 0xCu, c.edx);  // 0049789D mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004978A0 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004978A6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004978AA push eax
    c.ecx = c.ecx + 0x19Cu;  // 004978AB add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8A8B7C57u);  // 004978B1 mov dword ptr [esp+0x14], 0x8A8B7C57
    W32(c.esp + 0x1Cu, c.edi);  // 004978B9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004978C2);  // 004978BD call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004978C2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004978C6 push ecx
    c.esi = c.eax;  // 004978C7 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004978C9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004978CD push edx
    c.ecx = c.esi;  // 004978CE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004978D5);  // 004978D0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004978D5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004978DC jnz 0x004978FD
        c.eax = c.esp + 0x18u;  // 004978DE lea eax, [esp+0x18]
        Push(c, c.eax);  // 004978E2 push eax
        c.ecx = c.esp + 0x14u;  // 004978E3 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004978E7 push ecx
        c.ecx = c.esi;  // 004978E8 mov ecx, esi
        W32(c.esp + 0x20u, 0x8A8B7C57u);  // 004978EA mov dword ptr [esp+0x20], 0x8A8B7C57
        W32(c.esp + 0x24u, c.ebx);  // 004978F2 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004978FB);  // 004978F6 call 0x004608A0
        c.eax = R32(c.eax);  // 004978FB mov eax, [eax]
    }
    c.edx = R32(0x8C67A8u);  // 004978FD mov edx, [0x008C67A8]
    W32(c.eax + 0xCu, c.edx);  // 00497903 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497906 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 0049790C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497910 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497911 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00497917 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0049791B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497924);  // 0049791F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497924 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497928 push ecx
    c.esi = c.eax;  // 00497929 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0049792B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049792F push edx
    c.ecx = c.esi;  // 00497930 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497937);  // 00497932 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497937 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049793E jnz 0x0049795B
        c.eax = c.esp + 0x18u;  // 00497940 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497944 push eax
        c.ecx = c.esp + 0x14u;  // 00497945 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497949 push ecx
        c.ecx = c.esi;  // 0049794A mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0049794C mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00497950 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497959);  // 00497954 call 0x004608A0
        c.eax = R32(c.eax);  // 00497959 mov eax, [eax]
    }
    c.edx = R32(0x8C67B4u);  // 0049795B mov edx, [0x008C67B4]
    W32(c.eax + 0xCu, c.edx);  // 00497961 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497964 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 0049796A lea eax, [esp+0x18]
    c.edi = 0xCDC78F0u;  // 0049796E mov edi, 0xCDC78F0
    Push(c, c.eax);  // 00497973 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497974 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8AA69263u);  // 0049797A mov dword ptr [esp+0x14], 0x8AA69263
    W32(c.esp + 0x1Cu, c.edi);  // 00497982 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049798B);  // 00497986 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049798B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0049798F push ecx
    c.esi = c.eax;  // 00497990 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497992 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497996 push edx
    c.ecx = c.esi;  // 00497997 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049799E);  // 00497999 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049799E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004979A5 jnz 0x004979C6
        c.eax = c.esp + 0x18u;  // 004979A7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004979AB push eax
        c.ecx = c.esp + 0x14u;  // 004979AC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004979B0 push ecx
        c.ecx = c.esi;  // 004979B1 mov ecx, esi
        W32(c.esp + 0x20u, 0x8AA69263u);  // 004979B3 mov dword ptr [esp+0x20], 0x8AA69263
        W32(c.esp + 0x24u, c.ebx);  // 004979BB mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004979C4);  // 004979BF call 0x004608A0
        c.eax = R32(c.eax);  // 004979C4 mov eax, [eax]
    }
    c.edx = R32(0x8C682Cu);  // 004979C6 mov edx, [0x008C682C]
    W32(c.eax + 0xCu, c.edx);  // 004979CC mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 004979CF mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 004979D5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004979D9 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004979DA add ecx, 0x19C
    W32(c.esp + 0x14u, 0x140AAA8Fu);  // 004979E0 mov dword ptr [esp+0x14], 0x140AAA8F
    W32(c.esp + 0x1Cu, c.edi);  // 004979E8 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004979F1);  // 004979EC call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004979F1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004979F5 push ecx
    c.esi = c.eax;  // 004979F6 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004979F8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004979FC push edx
    c.ecx = c.esi;  // 004979FD mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497A04);  // 004979FF call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497A04 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497A0B jnz 0x00497A2C
        c.eax = c.esp + 0x18u;  // 00497A0D lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497A11 push eax
        c.ecx = c.esp + 0x14u;  // 00497A12 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497A16 push ecx
        c.ecx = c.esi;  // 00497A17 mov ecx, esi
        W32(c.esp + 0x20u, 0x140AAA8Fu);  // 00497A19 mov dword ptr [esp+0x20], 0x140AAA8F
        W32(c.esp + 0x24u, c.ebx);  // 00497A21 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497A2A);  // 00497A25 call 0x004608A0
        c.eax = R32(c.eax);  // 00497A2A mov eax, [eax]
    }
    c.edx = R32(0x8C6844u);  // 00497A2C mov edx, [0x008C6844]
    W32(c.eax + 0xCu, c.edx);  // 00497A32 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497A35 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497A3B lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497A3F push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497A40 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x3453EC23u);  // 00497A46 mov dword ptr [esp+0x14], 0x3453EC23
    W32(c.esp + 0x1Cu, c.edi);  // 00497A4E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497A57);  // 00497A52 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497A57 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497A5B push ecx
    c.esi = c.eax;  // 00497A5C mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497A5E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497A62 push edx
    c.ecx = c.esi;  // 00497A63 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497A6A);  // 00497A65 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497A6A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497A71 jnz 0x00497A92
        c.eax = c.esp + 0x18u;  // 00497A73 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497A77 push eax
        c.ecx = c.esp + 0x14u;  // 00497A78 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497A7C push ecx
        c.ecx = c.esi;  // 00497A7D mov ecx, esi
        W32(c.esp + 0x20u, 0x3453EC23u);  // 00497A7F mov dword ptr [esp+0x20], 0x3453EC23
        W32(c.esp + 0x24u, c.ebx);  // 00497A87 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497A90);  // 00497A8B call 0x004608A0
        c.eax = R32(c.eax);  // 00497A90 mov eax, [eax]
    }
    c.edx = R32(0x8C6838u);  // 00497A92 mov edx, [0x008C6838]
    W32(c.eax + 0xCu, c.edx);  // 00497A98 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497A9B mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497AA1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497AA5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497AA6 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BD5B2F2u);  // 00497AAC mov dword ptr [esp+0x14], 0x8BD5B2F2
    W32(c.esp + 0x1Cu, c.edi);  // 00497AB4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497ABD);  // 00497AB8 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497ABD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497AC1 push ecx
    c.esi = c.eax;  // 00497AC2 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497AC4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497AC8 push edx
    c.ecx = c.esi;  // 00497AC9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497AD0);  // 00497ACB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497AD0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497AD7 jnz 0x00497AF8
        c.eax = c.esp + 0x18u;  // 00497AD9 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497ADD push eax
        c.ecx = c.esp + 0x14u;  // 00497ADE lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497AE2 push ecx
        c.ecx = c.esi;  // 00497AE3 mov ecx, esi
        W32(c.esp + 0x20u, 0x8BD5B2F2u);  // 00497AE5 mov dword ptr [esp+0x20], 0x8BD5B2F2
        W32(c.esp + 0x24u, c.ebx);  // 00497AED mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497AF6);  // 00497AF1 call 0x004608A0
        c.eax = R32(c.eax);  // 00497AF6 mov eax, [eax]
    }
    c.edx = R32(0x8C6874u);  // 00497AF8 mov edx, [0x008C6874]
    W32(c.eax + 0xCu, c.edx);  // 00497AFE mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497B01 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497B07 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497B0B push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497B0C add ecx, 0x19C
    W32(c.esp + 0x14u, 0x345EAC56u);  // 00497B12 mov dword ptr [esp+0x14], 0x345EAC56
    W32(c.esp + 0x1Cu, c.edi);  // 00497B1A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497B23);  // 00497B1E call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497B23 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497B27 push ecx
    c.esi = c.eax;  // 00497B28 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497B2A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497B2E push edx
    c.ecx = c.esi;  // 00497B2F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497B36);  // 00497B31 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497B36 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497B3D jnz 0x00497B5E
        c.eax = c.esp + 0x18u;  // 00497B3F lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497B43 push eax
        c.ecx = c.esp + 0x14u;  // 00497B44 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497B48 push ecx
        c.ecx = c.esi;  // 00497B49 mov ecx, esi
        W32(c.esp + 0x20u, 0x345EAC56u);  // 00497B4B mov dword ptr [esp+0x20], 0x345EAC56
        W32(c.esp + 0x24u, c.ebx);  // 00497B53 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497B5C);  // 00497B57 call 0x004608A0
        c.eax = R32(c.eax);  // 00497B5C mov eax, [eax]
    }
    c.edx = R32(0x8C6880u);  // 00497B5E mov edx, [0x008C6880]
    W32(c.eax + 0xCu, c.edx);  // 00497B64 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497B67 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497B6D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497B71 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497B72 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BA57D6Au);  // 00497B78 mov dword ptr [esp+0x14], 0x8BA57D6A
    W32(c.esp + 0x1Cu, c.edi);  // 00497B80 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497B89);  // 00497B84 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497B89 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497B8D push ecx
    c.esi = c.eax;  // 00497B8E mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497B90 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497B94 push edx
    c.ecx = c.esi;  // 00497B95 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497B9C);  // 00497B97 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497B9C mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497BA3 jnz 0x00497BC4
        c.eax = c.esp + 0x18u;  // 00497BA5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497BA9 push eax
        c.ecx = c.esp + 0x14u;  // 00497BAA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497BAE push ecx
        c.ecx = c.esi;  // 00497BAF mov ecx, esi
        W32(c.esp + 0x20u, 0x8BA57D6Au);  // 00497BB1 mov dword ptr [esp+0x20], 0x8BA57D6A
        W32(c.esp + 0x24u, c.ebx);  // 00497BB9 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497BC2);  // 00497BBD call 0x004608A0
        c.eax = R32(c.eax);  // 00497BC2 mov eax, [eax]
    }
    c.edx = R32(0x8C688Cu);  // 00497BC4 mov edx, [0x008C688C]
    W32(c.eax + 0xCu, c.edx);  // 00497BCA mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497BCD mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497BD3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497BD7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497BD8 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x95F5A760u);  // 00497BDE mov dword ptr [esp+0x14], 0x95F5A760
    W32(c.esp + 0x1Cu, c.edi);  // 00497BE6 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497BEF);  // 00497BEA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497BEF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497BF3 push ecx
    c.esi = c.eax;  // 00497BF4 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497BF6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497BFA push edx
    c.ecx = c.esi;  // 00497BFB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497C02);  // 00497BFD call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497C02 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497C09 jnz 0x00497C2A
        c.eax = c.esp + 0x18u;  // 00497C0B lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497C0F push eax
        c.ecx = c.esp + 0x14u;  // 00497C10 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497C14 push ecx
        c.ecx = c.esi;  // 00497C15 mov ecx, esi
        W32(c.esp + 0x20u, 0x95F5A760u);  // 00497C17 mov dword ptr [esp+0x20], 0x95F5A760
        W32(c.esp + 0x24u, c.ebx);  // 00497C1F mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497C28);  // 00497C23 call 0x004608A0
        c.eax = R32(c.eax);  // 00497C28 mov eax, [eax]
    }
    c.edx = R32(0x8C6898u);  // 00497C2A mov edx, [0x008C6898]
    W32(c.eax + 0xCu, c.edx);  // 00497C30 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497C33 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497C39 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497C3D push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497C3E add ecx, 0x19C
    W32(c.esp + 0x14u, 0xBEB4F706u);  // 00497C44 mov dword ptr [esp+0x14], 0xBEB4F706
    W32(c.esp + 0x1Cu, c.edi);  // 00497C4C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497C55);  // 00497C50 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497C55 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497C59 push ecx
    c.esi = c.eax;  // 00497C5A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497C5C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497C60 push edx
    c.ecx = c.esi;  // 00497C61 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497C68);  // 00497C63 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497C68 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497C6F jnz 0x00497C90
        c.eax = c.esp + 0x18u;  // 00497C71 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497C75 push eax
        c.ecx = c.esp + 0x14u;  // 00497C76 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497C7A push ecx
        c.ecx = c.esi;  // 00497C7B mov ecx, esi
        W32(c.esp + 0x20u, 0xBEB4F706u);  // 00497C7D mov dword ptr [esp+0x20], 0xBEB4F706
        W32(c.esp + 0x24u, c.ebx);  // 00497C85 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497C8E);  // 00497C89 call 0x004608A0
        c.eax = R32(c.eax);  // 00497C8E mov eax, [eax]
    }
    c.edx = R32(0x8C68A4u);  // 00497C90 mov edx, [0x008C68A4]
    W32(c.eax + 0xCu, c.edx);  // 00497C96 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497C99 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497C9F lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497CA3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497CA4 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BA57D74u);  // 00497CAA mov dword ptr [esp+0x14], 0x8BA57D74
    W32(c.esp + 0x1Cu, c.edi);  // 00497CB2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497CBB);  // 00497CB6 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497CBB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497CBF push ecx
    c.esi = c.eax;  // 00497CC0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497CC2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497CC6 push edx
    c.ecx = c.esi;  // 00497CC7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497CCE);  // 00497CC9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497CCE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497CD5 jnz 0x00497CF6
        c.eax = c.esp + 0x18u;  // 00497CD7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497CDB push eax
        c.ecx = c.esp + 0x14u;  // 00497CDC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497CE0 push ecx
        c.ecx = c.esi;  // 00497CE1 mov ecx, esi
        W32(c.esp + 0x20u, 0x8BA57D74u);  // 00497CE3 mov dword ptr [esp+0x20], 0x8BA57D74
        W32(c.esp + 0x24u, c.ebx);  // 00497CEB mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497CF4);  // 00497CEF call 0x004608A0
        c.eax = R32(c.eax);  // 00497CF4 mov eax, [eax]
    }
    c.edx = R32(0x8C68B0u);  // 00497CF6 mov edx, [0x008C68B0]
    W32(c.eax + 0xCu, c.edx);  // 00497CFC mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497CFF mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497D05 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497D09 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497D0A add ecx, 0x19C
    W32(c.esp + 0x14u, 0x95F5DF60u);  // 00497D10 mov dword ptr [esp+0x14], 0x95F5DF60
    W32(c.esp + 0x1Cu, c.edi);  // 00497D18 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497D21);  // 00497D1C call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497D21 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497D25 push ecx
    c.esi = c.eax;  // 00497D26 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497D28 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497D2C push edx
    c.ecx = c.esi;  // 00497D2D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497D34);  // 00497D2F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497D34 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497D3B jnz 0x00497D5C
        c.eax = c.esp + 0x18u;  // 00497D3D lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497D41 push eax
        c.ecx = c.esp + 0x14u;  // 00497D42 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497D46 push ecx
        c.ecx = c.esi;  // 00497D47 mov ecx, esi
        W32(c.esp + 0x20u, 0x95F5DF60u);  // 00497D49 mov dword ptr [esp+0x20], 0x95F5DF60
        W32(c.esp + 0x24u, c.ebx);  // 00497D51 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497D5A);  // 00497D55 call 0x004608A0
        c.eax = R32(c.eax);  // 00497D5A mov eax, [eax]
    }
    c.edx = R32(0x8C68BCu);  // 00497D5C mov edx, [0x008C68BC]
    W32(c.eax + 0xCu, c.edx);  // 00497D62 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497D65 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497D6B lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497D6F push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497D70 add ecx, 0x19C
    W32(c.esp + 0x14u, 0xBEBBF706u);  // 00497D76 mov dword ptr [esp+0x14], 0xBEBBF706
    W32(c.esp + 0x1Cu, c.edi);  // 00497D7E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497D87);  // 00497D82 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497D87 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497D8B push ecx
    c.esi = c.eax;  // 00497D8C mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497D8E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497D92 push edx
    c.ecx = c.esi;  // 00497D93 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497D9A);  // 00497D95 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497D9A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497DA1 jnz 0x00497DC2
        c.eax = c.esp + 0x18u;  // 00497DA3 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497DA7 push eax
        c.ecx = c.esp + 0x14u;  // 00497DA8 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497DAC push ecx
        c.ecx = c.esi;  // 00497DAD mov ecx, esi
        W32(c.esp + 0x20u, 0xBEBBF706u);  // 00497DAF mov dword ptr [esp+0x20], 0xBEBBF706
        W32(c.esp + 0x24u, c.ebx);  // 00497DB7 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497DC0);  // 00497DBB call 0x004608A0
        c.eax = R32(c.eax);  // 00497DC0 mov eax, [eax]
    }
    c.edx = R32(0x8C68C8u);  // 00497DC2 mov edx, [0x008C68C8]
    W32(c.eax + 0xCu, c.edx);  // 00497DC8 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497DCB mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497DD1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497DD5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497DD6 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8AF9A2F2u);  // 00497DDC mov dword ptr [esp+0x14], 0x8AF9A2F2
    W32(c.esp + 0x1Cu, c.edi);  // 00497DE4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497DED);  // 00497DE8 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497DED lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497DF1 push ecx
    c.esi = c.eax;  // 00497DF2 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497DF4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497DF8 push edx
    c.ecx = c.esi;  // 00497DF9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497E00);  // 00497DFB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497E00 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497E07 jnz 0x00497E28
        c.eax = c.esp + 0x18u;  // 00497E09 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497E0D push eax
        c.ecx = c.esp + 0x14u;  // 00497E0E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497E12 push ecx
        c.ecx = c.esi;  // 00497E13 mov ecx, esi
        W32(c.esp + 0x20u, 0x8AF9A2F2u);  // 00497E15 mov dword ptr [esp+0x20], 0x8AF9A2F2
        W32(c.esp + 0x24u, c.ebx);  // 00497E1D mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497E26);  // 00497E21 call 0x004608A0
        c.eax = R32(c.eax);  // 00497E26 mov eax, [eax]
    }
    c.edx = R32(0x8C6850u);  // 00497E28 mov edx, [0x008C6850]
    W32(c.eax + 0xCu, c.edx);  // 00497E2E mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497E31 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497E37 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497E3B push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497E3C add ecx, 0x19C
    W32(c.esp + 0x14u, 0xE0D0EEA0u);  // 00497E42 mov dword ptr [esp+0x14], 0xE0D0EEA0
    W32(c.esp + 0x1Cu, c.edi);  // 00497E4A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497E53);  // 00497E4E call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497E53 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497E57 push ecx
    c.esi = c.eax;  // 00497E58 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497E5A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497E5E push edx
    c.ecx = c.esi;  // 00497E5F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497E66);  // 00497E61 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497E66 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497E6D jnz 0x00497E8E
        c.eax = c.esp + 0x18u;  // 00497E6F lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497E73 push eax
        c.ecx = c.esp + 0x14u;  // 00497E74 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497E78 push ecx
        c.ecx = c.esi;  // 00497E79 mov ecx, esi
        W32(c.esp + 0x20u, 0xE0D0EEA0u);  // 00497E7B mov dword ptr [esp+0x20], 0xE0D0EEA0
        W32(c.esp + 0x24u, c.ebx);  // 00497E83 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497E8C);  // 00497E87 call 0x004608A0
        c.eax = R32(c.eax);  // 00497E8C mov eax, [eax]
    }
    c.edx = R32(0x8C6820u);  // 00497E8E mov edx, [0x008C6820]
    W32(c.eax + 0xCu, c.edx);  // 00497E94 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497E97 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497E9D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497EA1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497EA2 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8A8B7C57u);  // 00497EA8 mov dword ptr [esp+0x14], 0x8A8B7C57
    W32(c.esp + 0x1Cu, c.edi);  // 00497EB0 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497EB9);  // 00497EB4 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497EB9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497EBD push ecx
    c.esi = c.eax;  // 00497EBE mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497EC0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497EC4 push edx
    c.ecx = c.esi;  // 00497EC5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497ECC);  // 00497EC7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497ECC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497ED3 jnz 0x00497EF4
        c.eax = c.esp + 0x18u;  // 00497ED5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497ED9 push eax
        c.ecx = c.esp + 0x14u;  // 00497EDA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497EDE push ecx
        c.ecx = c.esi;  // 00497EDF mov ecx, esi
        W32(c.esp + 0x20u, 0x8A8B7C57u);  // 00497EE1 mov dword ptr [esp+0x20], 0x8A8B7C57
        W32(c.esp + 0x24u, c.ebx);  // 00497EE9 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497EF2);  // 00497EED call 0x004608A0
        c.eax = R32(c.eax);  // 00497EF2 mov eax, [eax]
    }
    c.edx = R32(0x8C685Cu);  // 00497EF4 mov edx, [0x008C685C]
    W32(c.eax + 0xCu, c.edx);  // 00497EFA mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497EFD mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497F03 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497F07 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497F08 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 00497F0E mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00497F12 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00497F1B);  // 00497F16 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497F1B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497F1F push ecx
    c.esi = c.eax;  // 00497F20 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00497F22 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497F26 push edx
    c.ecx = c.esi;  // 00497F27 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00497F2E);  // 00497F29 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497F2E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00497F35 jnz 0x00497F52
        c.eax = c.esp + 0x18u;  // 00497F37 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497F3B push eax
        c.ecx = c.esp + 0x14u;  // 00497F3C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497F40 push ecx
        c.ecx = c.esi;  // 00497F41 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00497F43 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 00497F47 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497F50);  // 00497F4B call 0x004608A0
        c.eax = R32(c.eax);  // 00497F50 mov eax, [eax]
    }
    c.edx = R32(0x8C6868u);  // 00497F52 mov edx, [0x008C6868]
    W32(c.eax + 0xCu, c.edx);  // 00497F58 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497F5B mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497F61 lea eax, [esp+0x18]
    c.esi = 0xCDC78F1u;  // 00497F65 mov esi, 0xCDC78F1
    Push(c, c.eax);  // 00497F6A push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497F6B add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8AA69263u);  // 00497F71 mov dword ptr [esp+0x14], 0x8AA69263
    W32(c.esp + 0x1Cu, c.esi);  // 00497F79 mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x00497F82);  // 00497F7D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497F82 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497F86 push ecx
    c.edi = c.eax;  // 00497F87 mov edi, eax
    c.edx = c.esp + 0x1Cu;  // 00497F89 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497F8D push edx
    c.ecx = c.edi;  // 00497F8E mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00497F95);  // 00497F90 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497F95 mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 00497F9C jnz 0x00497FBD
        c.eax = c.esp + 0x18u;  // 00497F9E lea eax, [esp+0x18]
        Push(c, c.eax);  // 00497FA2 push eax
        c.ecx = c.esp + 0x14u;  // 00497FA3 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00497FA7 push ecx
        c.ecx = c.edi;  // 00497FA8 mov ecx, edi
        W32(c.esp + 0x20u, 0x8AA69263u);  // 00497FAA mov dword ptr [esp+0x20], 0x8AA69263
        W32(c.esp + 0x24u, c.ebx);  // 00497FB2 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00497FBB);  // 00497FB6 call 0x004608A0
        c.eax = R32(c.eax);  // 00497FBB mov eax, [eax]
    }
    c.edx = R32(0x8C68E0u);  // 00497FBD mov edx, [0x008C68E0]
    W32(c.eax + 0xCu, c.edx);  // 00497FC3 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00497FC6 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00497FCC lea eax, [esp+0x18]
    Push(c, c.eax);  // 00497FD0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00497FD1 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x140AAA8Fu);  // 00497FD7 mov dword ptr [esp+0x14], 0x140AAA8F
    W32(c.esp + 0x1Cu, c.esi);  // 00497FDF mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x00497FE8);  // 00497FE3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00497FE8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00497FEC push ecx
    c.edi = c.eax;  // 00497FED mov edi, eax
    c.edx = c.esp + 0x1Cu;  // 00497FEF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00497FF3 push edx
    c.ecx = c.edi;  // 00497FF4 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00497FFB);  // 00497FF6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00497FFB mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 00498002 jnz 0x00498023
        c.eax = c.esp + 0x18u;  // 00498004 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00498008 push eax
        c.ecx = c.esp + 0x14u;  // 00498009 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049800D push ecx
        c.ecx = c.edi;  // 0049800E mov ecx, edi
        W32(c.esp + 0x20u, 0x140AAA8Fu);  // 00498010 mov dword ptr [esp+0x20], 0x140AAA8F
        W32(c.esp + 0x24u, c.ebx);  // 00498018 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00498021);  // 0049801C call 0x004608A0
        c.eax = R32(c.eax);  // 00498021 mov eax, [eax]
    }
    c.edx = R32(0x8C68F8u);  // 00498023 mov edx, [0x008C68F8]
    W32(c.eax + 0xCu, c.edx);  // 00498029 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 0049802C mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00498032 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00498036 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00498037 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x3453EC23u);  // 0049803D mov dword ptr [esp+0x14], 0x3453EC23
    W32(c.esp + 0x1Cu, c.esi);  // 00498045 mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x0049804E);  // 00498049 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049804E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00498052 push ecx
    c.edi = c.eax;  // 00498053 mov edi, eax
    c.edx = c.esp + 0x1Cu;  // 00498055 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00498059 push edx
    c.ecx = c.edi;  // 0049805A mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00498061);  // 0049805C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498061 mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 00498068 jnz 0x00498089
        c.eax = c.esp + 0x18u;  // 0049806A lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049806E push eax
        c.ecx = c.esp + 0x14u;  // 0049806F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00498073 push ecx
        c.ecx = c.edi;  // 00498074 mov ecx, edi
        W32(c.esp + 0x20u, 0x3453EC23u);  // 00498076 mov dword ptr [esp+0x20], 0x3453EC23
        W32(c.esp + 0x24u, c.ebx);  // 0049807E mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00498087);  // 00498082 call 0x004608A0
        c.eax = R32(c.eax);  // 00498087 mov eax, [eax]
    }
    c.edx = R32(0x8C68ECu);  // 00498089 mov edx, [0x008C68EC]
    W32(c.eax + 0xCu, c.edx);  // 0049808F mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00498092 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00498098 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049809C push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049809D add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BD5B2F2u);  // 004980A3 mov dword ptr [esp+0x14], 0x8BD5B2F2
    W32(c.esp + 0x1Cu, c.esi);  // 004980AB mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x004980B4);  // 004980AF call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004980B4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004980B8 push ecx
    c.edi = c.eax;  // 004980B9 mov edi, eax
    c.edx = c.esp + 0x1Cu;  // 004980BB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004980BF push edx
    c.ecx = c.edi;  // 004980C0 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x004980C7);  // 004980C2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004980C7 mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 004980CE jnz 0x004980EF
        c.eax = c.esp + 0x18u;  // 004980D0 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004980D4 push eax
        c.ecx = c.esp + 0x14u;  // 004980D5 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004980D9 push ecx
        c.ecx = c.edi;  // 004980DA mov ecx, edi
        W32(c.esp + 0x20u, 0x8BD5B2F2u);  // 004980DC mov dword ptr [esp+0x20], 0x8BD5B2F2
        W32(c.esp + 0x24u, c.ebx);  // 004980E4 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004980ED);  // 004980E8 call 0x004608A0
        c.eax = R32(c.eax);  // 004980ED mov eax, [eax]
    }
    c.edx = R32(0x8C6928u);  // 004980EF mov edx, [0x008C6928]
    W32(c.eax + 0xCu, c.edx);  // 004980F5 mov [eax+0x0C], edx
    c.eax = c.esp + 0x18u;  // 004980F8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004980FC push eax
    c.ecx = c.esp + 0x14u;  // 004980FD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00498101 push ecx
    c.ecx = R32(0x921D04u);  // 00498102 mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x19Cu;  // 00498108 add ecx, 0x19C
    W32(c.esp + 0x20u, 0x345EAC56u);  // 0049810E mov dword ptr [esp+0x20], 0x345EAC56
    W32(c.esp + 0x18u, c.esi);  // 00498116 mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x0049811F);  // 0049811A call 0x004641E0
    c.ecx = c.eax;  // 0049811F mov ecx, eax
    CallAt(c, 0x00461030, 0x00498126);  // 00498121 call 0x00461030
    c.edx = R32(0x8C6934u);  // 00498126 mov edx, [0x008C6934]
    W32(c.eax, c.edx);  // 0049812C mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0049812E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00498132 push eax
    c.ecx = c.esp + 0x14u;  // 00498133 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00498137 push ecx
    c.ecx = R32(0x921D04u);  // 00498138 mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x19Cu;  // 0049813E add ecx, 0x19C
    W32(c.esp + 0x20u, 0x8BA57D6Au);  // 00498144 mov dword ptr [esp+0x20], 0x8BA57D6A
    W32(c.esp + 0x18u, c.esi);  // 0049814C mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x00498155);  // 00498150 call 0x004641E0
    c.ecx = c.eax;  // 00498155 mov ecx, eax
    CallAt(c, 0x00461030, 0x0049815C);  // 00498157 call 0x00461030
    c.edx = R32(0x8C6940u);  // 0049815C mov edx, [0x008C6940]
    W32(c.eax, c.edx);  // 00498162 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 00498164 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00498168 push eax
    c.ecx = c.esp + 0x14u;  // 00498169 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0049816D push ecx
    c.ecx = R32(0x921D04u);  // 0049816E mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x19Cu;  // 00498174 add ecx, 0x19C
    W32(c.esp + 0x20u, 0x95F5A760u);  // 0049817A mov dword ptr [esp+0x20], 0x95F5A760
    W32(c.esp + 0x18u, c.esi);  // 00498182 mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x0049818B);  // 00498186 call 0x004641E0
    c.ecx = c.eax;  // 0049818B mov ecx, eax
    CallAt(c, 0x00461030, 0x00498192);  // 0049818D call 0x00461030
    c.edx = R32(0x8C694Cu);  // 00498192 mov edx, [0x008C694C]
    W32(c.eax, c.edx);  // 00498198 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0049819A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049819E push eax
    c.ecx = c.esp + 0x14u;  // 0049819F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004981A3 push ecx
    c.ecx = R32(0x921D04u);  // 004981A4 mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x19Cu;  // 004981AA add ecx, 0x19C
    W32(c.esp + 0x20u, 0xBEB4F706u);  // 004981B0 mov dword ptr [esp+0x20], 0xBEB4F706
    W32(c.esp + 0x18u, c.esi);  // 004981B8 mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x004981C1);  // 004981BC call 0x004641E0
    c.ecx = c.eax;  // 004981C1 mov ecx, eax
    CallAt(c, 0x00461030, 0x004981C8);  // 004981C3 call 0x00461030
    c.edx = R32(0x8C6958u);  // 004981C8 mov edx, [0x008C6958]
    W32(c.eax, c.edx);  // 004981CE mov [eax], edx
    c.eax = c.esp + 0x18u;  // 004981D0 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004981D4 push eax
    c.ecx = c.esp + 0x14u;  // 004981D5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004981D9 push ecx
    c.ecx = R32(0x921D04u);  // 004981DA mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x19Cu;  // 004981E0 add ecx, 0x19C
    W32(c.esp + 0x20u, 0x8BA57D74u);  // 004981E6 mov dword ptr [esp+0x20], 0x8BA57D74
    W32(c.esp + 0x18u, c.esi);  // 004981EE mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x004981F7);  // 004981F2 call 0x004641E0
    c.ecx = c.eax;  // 004981F7 mov ecx, eax
    CallAt(c, 0x00461030, 0x004981FE);  // 004981F9 call 0x00461030
    c.edx = R32(0x8C6964u);  // 004981FE mov edx, [0x008C6964]
    W32(c.eax, c.edx);  // 00498204 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 00498206 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049820A push eax
    c.ecx = c.esp + 0x14u;  // 0049820B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0049820F push ecx
    c.ecx = R32(0x921D04u);  // 00498210 mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x19Cu;  // 00498216 add ecx, 0x19C
    W32(c.esp + 0x20u, 0x95F5DF60u);  // 0049821C mov dword ptr [esp+0x20], 0x95F5DF60
    W32(c.esp + 0x18u, c.esi);  // 00498224 mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x0049822D);  // 00498228 call 0x004641E0
    c.ecx = c.eax;  // 0049822D mov ecx, eax
    CallAt(c, 0x00461030, 0x00498234);  // 0049822F call 0x00461030
    c.edx = R32(0x8C6970u);  // 00498234 mov edx, [0x008C6970]
    W32(c.eax, c.edx);  // 0049823A mov [eax], edx
    W32(c.esp + 0x18u, 0xBEBBF706u);  // 0049823C mov dword ptr [esp+0x18], 0xBEBBF706
    c.eax = c.esp + 0x18u;  // 00498244 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00498248 push eax
    c.ecx = c.esp + 0x14u;  // 00498249 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0049824D push ecx
    c.ecx = R32(0x921D04u);  // 0049824E mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x19Cu;  // 00498254 add ecx, 0x19C
    W32(c.esp + 0x18u, c.esi);  // 0049825A mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x00498263);  // 0049825E call 0x004641E0
    c.ecx = c.eax;  // 00498263 mov ecx, eax
    CallAt(c, 0x00461030, 0x0049826A);  // 00498265 call 0x00461030
    c.edx = R32(0x8C697Cu);  // 0049826A mov edx, [0x008C697C]
    W32(c.eax, c.edx);  // 00498270 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 00498272 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00498276 push eax
    c.ecx = c.esp + 0x14u;  // 00498277 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0049827B push ecx
    c.ecx = R32(0x921D04u);  // 0049827C mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x19Cu;  // 00498282 add ecx, 0x19C
    W32(c.esp + 0x20u, 0x8AF9A2F2u);  // 00498288 mov dword ptr [esp+0x20], 0x8AF9A2F2
    W32(c.esp + 0x18u, c.esi);  // 00498290 mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x00498299);  // 00498294 call 0x004641E0
    c.ecx = c.eax;  // 00498299 mov ecx, eax
    CallAt(c, 0x00461030, 0x004982A0);  // 0049829B call 0x00461030
    c.edx = R32(0x8C6904u);  // 004982A0 mov edx, [0x008C6904]
    W32(c.eax, c.edx);  // 004982A6 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 004982A8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004982AC push eax
    c.ecx = c.esp + 0x14u;  // 004982AD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004982B1 push ecx
    c.ecx = R32(0x921D04u);  // 004982B2 mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x19Cu;  // 004982B8 add ecx, 0x19C
    W32(c.esp + 0x20u, 0xE0D0EEA0u);  // 004982BE mov dword ptr [esp+0x20], 0xE0D0EEA0
    W32(c.esp + 0x18u, c.esi);  // 004982C6 mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x004982CF);  // 004982CA call 0x004641E0
    c.ecx = c.eax;  // 004982CF mov ecx, eax
    CallAt(c, 0x00461030, 0x004982D6);  // 004982D1 call 0x00461030
    c.edx = R32(0x8C68D4u);  // 004982D6 mov edx, [0x008C68D4]
    W32(c.eax, c.edx);  // 004982DC mov [eax], edx
    c.eax = c.esp + 0x18u;  // 004982DE lea eax, [esp+0x18]
    Push(c, c.eax);  // 004982E2 push eax
    c.ecx = c.esp + 0x14u;  // 004982E3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004982E7 push ecx
    c.ecx = R32(0x921D04u);  // 004982E8 mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x19Cu;  // 004982EE add ecx, 0x19C
    W32(c.esp + 0x20u, 0x8A8B7C57u);  // 004982F4 mov dword ptr [esp+0x20], 0x8A8B7C57
    W32(c.esp + 0x18u, c.esi);  // 004982FC mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x00498305);  // 00498300 call 0x004641E0
    c.ecx = c.eax;  // 00498305 mov ecx, eax
    CallAt(c, 0x00461030, 0x0049830C);  // 00498307 call 0x00461030
    c.edx = R32(0x8C6910u);  // 0049830C mov edx, [0x008C6910]
    W32(c.eax, c.edx);  // 00498312 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 00498314 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00498318 push eax
    c.ecx = c.esp + 0x14u;  // 00498319 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0049831D push ecx
    c.ecx = R32(0x921D04u);  // 0049831E mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x19Cu;  // 00498324 add ecx, 0x19C
    W32(c.esp + 0x20u, c.ebp);  // 0049832A mov [esp+0x20], ebp
    W32(c.esp + 0x18u, c.esi);  // 0049832E mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x00498337);  // 00498332 call 0x004641E0
    c.ecx = c.eax;  // 00498337 mov ecx, eax
    CallAt(c, 0x00461030, 0x0049833E);  // 00498339 call 0x00461030
    c.edx = R32(0x8C691Cu);  // 0049833E mov edx, [0x008C691C]
    W32(c.eax, c.edx);  // 00498344 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 00498346 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049834A push eax
    c.ecx = c.esp + 0x14u;  // 0049834B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0049834F push ecx
    c.ecx = R32(0x921D04u);  // 00498350 mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x19Cu;  // 00498356 add ecx, 0x19C
    W32(c.esp + 0x20u, 0x8AA69263u);  // 0049835C mov dword ptr [esp+0x20], 0x8AA69263
    W32(c.esp + 0x18u, 0xC966B4D2u);  // 00498364 mov dword ptr [esp+0x18], 0xC966B4D2
    CallAt(c, 0x004641E0, 0x00498371);  // 0049836C call 0x004641E0
    c.ecx = c.eax;  // 00498371 mov ecx, eax
    CallAt(c, 0x00461030, 0x00498378);  // 00498373 call 0x00461030
    c.edx = R32(0x8C65F8u);  // 00498378 mov edx, [0x008C65F8]
    c.edi = Pop(c);  // 0049837E pop edi
    W32(c.eax, c.edx);  // 0049837F mov [eax], edx
    c.esi = Pop(c);  // 00498381 pop esi
    c.ebp = Pop(c);  // 00498382 pop ebp
    c.ebx = Pop(c);  // 00498383 pop ebx
    c.esp = c.ebp;  // 00498384 mov esp, ebp
    c.ebp = Pop(c);  // 00498386 pop ebp
    return Ret(c);  // 00498387 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00468620) { decomp::LevelScript_oran_AnimHandles_generic_human(ctx); }
DECOMP_FUNC(0047C3A0) { decomp::BroLvl_oran_PlaneStrafeImpacts(ctx); }
DECOMP_FUNC(0048BBB0) { decomp::BroLvl_oran_GetTime_ScrIface_Jump9E8(ctx); }
DECOMP_FUNC(0048C615) { decomp::BroLvl_oran_ReserveEntries24_Free(ctx); }
DECOMP_FUNC(004951A0) { decomp::BroLvl_oran_BuildHashMaps(ctx); }
DECOMP_FUNC(004963B0) { decomp::BroLvl_oran_BuildHashMaps2(ctx); }
