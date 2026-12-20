// script / PIANLUPO mission section, agent 1 round 70: pianlupo level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// LevelScript_piano_lupo_AnimHandles_generic_human (00608FB0): the animation handle for a hash (a search tree of compares)
void LevelScript_piano_lupo_AnimHandles_generic_human(X86Context& c) {
    if (c.ecx <= 0x671D0A9Bu) {  // 00608FB6 jnbe 0x00609348
        if (c.ecx != 0x671D0A9Bu) {  // 00608FBC jz 0x0060932D
            if (c.ecx <= 0x2EFA6F9Bu) {  // 00608FC8 jnbe 0x0060918E
                if (c.ecx != 0x2EFA6F9Bu) {  // 00608FCE jz 0x00609173
                    if (c.ecx <= 0x25A954B9u) {  // 00608FDA jnbe 0x006090BA
                        if (c.ecx != 0x25A954B9u) {  // 00608FE0 jz 0x0060909F
                            if (c.ecx <= 0x154F2EB2u) {  // 00608FEC jnbe 0x00609055
                                if (c.ecx != 0x154F2EB2u) {  // 00608FEE jz 0x0060903A
                                    if (c.ecx != 0x14D348E5u) {  // 00608FF6 jz 0x0060901F
                                        if (c.ecx != 0x154F2EB1u) goto loc_00609675;  // 00608FFE jnz 0x00609675
                                        if (c.eax != 0) {  // 00609006 jz 0x00609016
                                            c.ecx = R32(0x8CA028u);  // 00609008 mov ecx, [0x008CA028]
                                            W32(c.eax, c.ecx);  // 0060900E mov [eax], ecx
                                            c.eax = R32(0x8CA028u);  // 00609010 mov eax, [0x008CA028]
                                            return Ret(c);  // 00609015 ret
                                        }
                                        W32(0x8CA028u, c.edx);  // 00609016 mov [0x008CA028], edx
                                        c.eax = c.edx;  // 0060901C mov eax, edx
                                        return Ret(c);  // 0060901E ret
                                    }
                                    if (c.eax != 0) {  // 00609021 jz 0x00609031
                                        c.edx = R32(0x8C9FE0u);  // 00609023 mov edx, [0x008C9FE0]
                                        W32(c.eax, c.edx);  // 00609029 mov [eax], edx
                                        c.eax = R32(0x8C9FE0u);  // 0060902B mov eax, [0x008C9FE0]
                                        return Ret(c);  // 00609030 ret
                                    }
                                    W32(0x8C9FE0u, c.edx);  // 00609031 mov [0x008C9FE0], edx
                                    c.eax = c.edx;  // 00609037 mov eax, edx
                                    return Ret(c);  // 00609039 ret
                                }
                                if (c.eax != 0) {  // 0060903C jz 0x0060904C
                                    c.ecx = R32(0x8CA034u);  // 0060903E mov ecx, [0x008CA034]
                                    W32(c.eax, c.ecx);  // 00609044 mov [eax], ecx
                                    c.eax = R32(0x8CA034u);  // 00609046 mov eax, [0x008CA034]
                                    return Ret(c);  // 0060904B ret
                                }
                                W32(0x8CA034u, c.edx);  // 0060904C mov [0x008CA034], edx
                                c.eax = c.edx;  // 00609052 mov eax, edx
                                return Ret(c);  // 00609054 ret
                            }
                            if (c.ecx != 0x1CA89521u) {  // 0060905B jz 0x00609084
                                if (c.ecx != 0x207BEC9Au) goto loc_00609675;  // 00609063 jnz 0x00609675
                                if (c.eax != 0) {  // 0060906B jz 0x0060907B
                                    c.edx = R32(0x8C9EF0u);  // 0060906D mov edx, [0x008C9EF0]
                                    W32(c.eax, c.edx);  // 00609073 mov [eax], edx
                                    c.eax = R32(0x8C9EF0u);  // 00609075 mov eax, [0x008C9EF0]
                                    return Ret(c);  // 0060907A ret
                                }
                                W32(0x8C9EF0u, c.edx);  // 0060907B mov [0x008C9EF0], edx
                                c.eax = c.edx;  // 00609081 mov eax, edx
                                return Ret(c);  // 00609083 ret
                            }
                            if (c.eax != 0) {  // 00609086 jz 0x00609096
                                c.ecx = R32(0x8C9FBCu);  // 00609088 mov ecx, [0x008C9FBC]
                                W32(c.eax, c.ecx);  // 0060908E mov [eax], ecx
                                c.eax = R32(0x8C9FBCu);  // 00609090 mov eax, [0x008C9FBC]
                                return Ret(c);  // 00609095 ret
                            }
                            W32(0x8C9FBCu, c.edx);  // 00609096 mov [0x008C9FBC], edx
                            c.eax = c.edx;  // 0060909C mov eax, edx
                            return Ret(c);  // 0060909E ret
                        }
                        if (c.eax != 0) {  // 006090A1 jz 0x006090B1
                            c.edx = R32(0x8C9F80u);  // 006090A3 mov edx, [0x008C9F80]
                            W32(c.eax, c.edx);  // 006090A9 mov [eax], edx
                            c.eax = R32(0x8C9F80u);  // 006090AB mov eax, [0x008C9F80]
                            return Ret(c);  // 006090B0 ret
                        }
                        W32(0x8C9F80u, c.edx);  // 006090B1 mov [0x008C9F80], edx
                        c.eax = c.edx;  // 006090B7 mov eax, edx
                        return Ret(c);  // 006090B9 ret
                    }
                    if (c.ecx <= 0x2EFA6B9Bu) {  // 006090C0 jnbe 0x00609129
                        if (c.ecx != 0x2EFA6B9Bu) {  // 006090C2 jz 0x0060910E
                            if (c.ecx != 0x2EFA689Bu) {  // 006090CA jz 0x006090F3
                                if (c.ecx != 0x2EFA699Bu) goto loc_00609675;  // 006090D2 jnz 0x00609675
                                if (c.eax != 0) {  // 006090DA jz 0x006090EA
                                    c.ecx = R32(0x8C9E60u);  // 006090DC mov ecx, [0x008C9E60]
                                    W32(c.eax, c.ecx);  // 006090E2 mov [eax], ecx
                                    c.eax = R32(0x8C9E60u);  // 006090E4 mov eax, [0x008C9E60]
                                    return Ret(c);  // 006090E9 ret
                                }
                                W32(0x8C9E60u, c.edx);  // 006090EA mov [0x008C9E60], edx
                                c.eax = c.edx;  // 006090F0 mov eax, edx
                                return Ret(c);  // 006090F2 ret
                            }
                            if (c.eax != 0) {  // 006090F5 jz 0x00609105
                                c.edx = R32(0x8C9E54u);  // 006090F7 mov edx, [0x008C9E54]
                                W32(c.eax, c.edx);  // 006090FD mov [eax], edx
                                c.eax = R32(0x8C9E54u);  // 006090FF mov eax, [0x008C9E54]
                                return Ret(c);  // 00609104 ret
                            }
                            W32(0x8C9E54u, c.edx);  // 00609105 mov [0x008C9E54], edx
                            c.eax = c.edx;  // 0060910B mov eax, edx
                            return Ret(c);  // 0060910D ret
                        }
                        if (c.eax != 0) {  // 00609110 jz 0x00609120
                            c.ecx = R32(0x8C9E48u);  // 00609112 mov ecx, [0x008C9E48]
                            W32(c.eax, c.ecx);  // 00609118 mov [eax], ecx
                            c.eax = R32(0x8C9E48u);  // 0060911A mov eax, [0x008C9E48]
                            return Ret(c);  // 0060911F ret
                        }
                        W32(0x8C9E48u, c.edx);  // 00609120 mov [0x008C9E48], edx
                        c.eax = c.edx;  // 00609126 mov eax, edx
                        return Ret(c);  // 00609128 ret
                    }
                    if (c.ecx != 0x2EFA6C9Bu) {  // 0060912F jz 0x00609158
                        if (c.ecx != 0x2EFA6E9Bu) goto loc_00609675;  // 00609137 jnz 0x00609675
                        if (c.eax != 0) {  // 0060913F jz 0x0060914F
                            c.edx = R32(0x8C9E6Cu);  // 00609141 mov edx, [0x008C9E6C]
                            W32(c.eax, c.edx);  // 00609147 mov [eax], edx
                            c.eax = R32(0x8C9E6Cu);  // 00609149 mov eax, [0x008C9E6C]
                            return Ret(c);  // 0060914E ret
                        }
                        W32(0x8C9E6Cu, c.edx);  // 0060914F mov [0x008C9E6C], edx
                        c.eax = c.edx;  // 00609155 mov eax, edx
                        return Ret(c);  // 00609157 ret
                    }
                    if (c.eax != 0) {  // 0060915A jz 0x0060916A
                        c.ecx = R32(0x8C9E84u);  // 0060915C mov ecx, [0x008C9E84]
                        W32(c.eax, c.ecx);  // 00609162 mov [eax], ecx
                        c.eax = R32(0x8C9E84u);  // 00609164 mov eax, [0x008C9E84]
                        return Ret(c);  // 00609169 ret
                    }
                    W32(0x8C9E84u, c.edx);  // 0060916A mov [0x008C9E84], edx
                    c.eax = c.edx;  // 00609170 mov eax, edx
                    return Ret(c);  // 00609172 ret
                }
                if (c.eax != 0) {  // 00609175 jz 0x00609185
                    c.edx = R32(0x8C9E78u);  // 00609177 mov edx, [0x008C9E78]
                    W32(c.eax, c.edx);  // 0060917D mov [eax], edx
                    c.eax = R32(0x8C9E78u);  // 0060917F mov eax, [0x008C9E78]
                    return Ret(c);  // 00609184 ret
                }
                W32(0x8C9E78u, c.edx);  // 00609185 mov [0x008C9E78], edx
                c.eax = c.edx;  // 0060918B mov eax, edx
                return Ret(c);  // 0060918D ret
            }
            if (c.ecx <= 0x48873823u) {  // 00609194 jnbe 0x00609274
                if (c.ecx != 0x48873823u) {  // 0060919A jz 0x00609259
                    if (c.ecx <= 0x3F1A0920u) {  // 006091A6 jnbe 0x0060920F
                        if (c.ecx != 0x3F1A0920u) {  // 006091A8 jz 0x006091F4
                            if (c.ecx != 0x2F3544BFu) {  // 006091B0 jz 0x006091D9
                                if (c.ecx != 0x30ABD3EDu) goto loc_00609675;  // 006091B8 jnz 0x00609675
                                if (c.eax != 0) {  // 006091C0 jz 0x006091D0
                                    c.ecx = R32(0x8C9F08u);  // 006091C2 mov ecx, [0x008C9F08]
                                    W32(c.eax, c.ecx);  // 006091C8 mov [eax], ecx
                                    c.eax = R32(0x8C9F08u);  // 006091CA mov eax, [0x008C9F08]
                                    return Ret(c);  // 006091CF ret
                                }
                                W32(0x8C9F08u, c.edx);  // 006091D0 mov [0x008C9F08], edx
                                c.eax = c.edx;  // 006091D6 mov eax, edx
                                return Ret(c);  // 006091D8 ret
                            }
                            if (c.eax != 0) {  // 006091DB jz 0x006091EB
                                c.edx = R32(0x8C9E90u);  // 006091DD mov edx, [0x008C9E90]
                                W32(c.eax, c.edx);  // 006091E3 mov [eax], edx
                                c.eax = R32(0x8C9E90u);  // 006091E5 mov eax, [0x008C9E90]
                                return Ret(c);  // 006091EA ret
                            }
                            W32(0x8C9E90u, c.edx);  // 006091EB mov [0x008C9E90], edx
                            c.eax = c.edx;  // 006091F1 mov eax, edx
                            return Ret(c);  // 006091F3 ret
                        }
                        if (c.eax != 0) {  // 006091F6 jz 0x00609206
                            c.ecx = R32(0x8CA01Cu);  // 006091F8 mov ecx, [0x008CA01C]
                            W32(c.eax, c.ecx);  // 006091FE mov [eax], ecx
                            c.eax = R32(0x8CA01Cu);  // 00609200 mov eax, [0x008CA01C]
                            return Ret(c);  // 00609205 ret
                        }
                        W32(0x8CA01Cu, c.edx);  // 00609206 mov [0x008CA01C], edx
                        c.eax = c.edx;  // 0060920C mov eax, edx
                        return Ret(c);  // 0060920E ret
                    }
                    if (c.ecx != 0x42E56607u) {  // 00609215 jz 0x0060923E
                        if (c.ecx != 0x46951221u) goto loc_00609675;  // 0060921D jnz 0x00609675
                        if (c.eax != 0) {  // 00609225 jz 0x00609235
                            c.edx = R32(0x8C9F68u);  // 00609227 mov edx, [0x008C9F68]
                            W32(c.eax, c.edx);  // 0060922D mov [eax], edx
                            c.eax = R32(0x8C9F68u);  // 0060922F mov eax, [0x008C9F68]
                            return Ret(c);  // 00609234 ret
                        }
                        W32(0x8C9F68u, c.edx);  // 00609235 mov [0x008C9F68], edx
                        c.eax = c.edx;  // 0060923B mov eax, edx
                        return Ret(c);  // 0060923D ret
                    }
                    if (c.eax != 0) {  // 00609240 jz 0x00609250
                        c.ecx = R32(0x8C9F20u);  // 00609242 mov ecx, [0x008C9F20]
                        W32(c.eax, c.ecx);  // 00609248 mov [eax], ecx
                        c.eax = R32(0x8C9F20u);  // 0060924A mov eax, [0x008C9F20]
                        return Ret(c);  // 0060924F ret
                    }
                    W32(0x8C9F20u, c.edx);  // 00609250 mov [0x008C9F20], edx
                    c.eax = c.edx;  // 00609256 mov eax, edx
                    return Ret(c);  // 00609258 ret
                }
                if (c.eax != 0) {  // 0060925B jz 0x0060926B
                    c.edx = R32(0x8C9F44u);  // 0060925D mov edx, [0x008C9F44]
                    W32(c.eax, c.edx);  // 00609263 mov [eax], edx
                    c.eax = R32(0x8C9F44u);  // 00609265 mov eax, [0x008C9F44]
                    return Ret(c);  // 0060926A ret
                }
                W32(0x8C9F44u, c.edx);  // 0060926B mov [0x008C9F44], edx
                c.eax = c.edx;  // 00609271 mov eax, edx
                return Ret(c);  // 00609273 ret
            }
            if (c.ecx <= 0x5D7BF155u) {  // 0060927A jnbe 0x006092E3
                if (c.ecx != 0x5D7BF155u) {  // 0060927C jz 0x006092C8
                    if (c.ecx != 0x51F3EFCDu) {  // 00609284 jz 0x006092AD
                        if (c.ecx != 0x5BF89259u) goto loc_00609675;  // 0060928C jnz 0x00609675
                        if (c.eax != 0) {  // 00609294 jz 0x006092A4
                            c.ecx = R32(0x8CA058u);  // 00609296 mov ecx, [0x008CA058]
                            W32(c.eax, c.ecx);  // 0060929C mov [eax], ecx
                            c.eax = R32(0x8CA058u);  // 0060929E mov eax, [0x008CA058]
                            return Ret(c);  // 006092A3 ret
                        }
                        W32(0x8CA058u, c.edx);  // 006092A4 mov [0x008CA058], edx
                        c.eax = c.edx;  // 006092AA mov eax, edx
                        return Ret(c);  // 006092AC ret
                    }
                    if (c.eax != 0) {  // 006092AF jz 0x006092BF
                        c.edx = R32(0x8C9F74u);  // 006092B1 mov edx, [0x008C9F74]
                        W32(c.eax, c.edx);  // 006092B7 mov [eax], edx
                        c.eax = R32(0x8C9F74u);  // 006092B9 mov eax, [0x008C9F74]
                        return Ret(c);  // 006092BE ret
                    }
                    W32(0x8C9F74u, c.edx);  // 006092BF mov [0x008C9F74], edx
                    c.eax = c.edx;  // 006092C5 mov eax, edx
                    return Ret(c);  // 006092C7 ret
                }
                if (c.eax != 0) {  // 006092CA jz 0x006092DA
                    c.ecx = R32(0x8C9EA8u);  // 006092CC mov ecx, [0x008C9EA8]
                    W32(c.eax, c.ecx);  // 006092D2 mov [eax], ecx
                    c.eax = R32(0x8C9EA8u);  // 006092D4 mov eax, [0x008C9EA8]
                    return Ret(c);  // 006092D9 ret
                }
                W32(0x8C9EA8u, c.edx);  // 006092DA mov [0x008C9EA8], edx
                c.eax = c.edx;  // 006092E0 mov eax, edx
                return Ret(c);  // 006092E2 ret
            }
            if (c.ecx != 0x64E3C118u) {  // 006092E9 jz 0x00609312
                if (c.ecx != 0x66022405u) goto loc_00609675;  // 006092F1 jnz 0x00609675
                if (c.eax != 0) {  // 006092F9 jz 0x00609309
                    c.edx = R32(0x8C9ED8u);  // 006092FB mov edx, [0x008C9ED8]
                    W32(c.eax, c.edx);  // 00609301 mov [eax], edx
                    c.eax = R32(0x8C9ED8u);  // 00609303 mov eax, [0x008C9ED8]
                    return Ret(c);  // 00609308 ret
                }
                W32(0x8C9ED8u, c.edx);  // 00609309 mov [0x008C9ED8], edx
                c.eax = c.edx;  // 0060930F mov eax, edx
                return Ret(c);  // 00609311 ret
            }
            if (c.eax != 0) {  // 00609314 jz 0x00609324
                c.ecx = R32(0x8C9F98u);  // 00609316 mov ecx, [0x008C9F98]
                W32(c.eax, c.ecx);  // 0060931C mov [eax], ecx
                c.eax = R32(0x8C9F98u);  // 0060931E mov eax, [0x008C9F98]
                return Ret(c);  // 00609323 ret
            }
            W32(0x8C9F98u, c.edx);  // 00609324 mov [0x008C9F98], edx
            c.eax = c.edx;  // 0060932A mov eax, edx
            return Ret(c);  // 0060932C ret
        }
        if (c.eax != 0) {  // 0060932F jz 0x0060933F
            c.edx = R32(0x8C9E9Cu);  // 00609331 mov edx, [0x008C9E9C]
            W32(c.eax, c.edx);  // 00609337 mov [eax], edx
            c.eax = R32(0x8C9E9Cu);  // 00609339 mov eax, [0x008C9E9C]
            return Ret(c);  // 0060933E ret
        }
        W32(0x8C9E9Cu, c.edx);  // 0060933F mov [0x008C9E9C], edx
        c.eax = c.edx;  // 00609345 mov eax, edx
        return Ret(c);  // 00609347 ret
    }
    if (c.ecx <= 0x997FC01Bu) {  // 0060934E jnbe 0x00609514
        if (c.ecx != 0x997FC01Bu) {  // 00609354 jz 0x006094F9
            if (c.ecx <= 0x8E66FCA4u) {  // 00609360 jnbe 0x00609440
                if (c.ecx != 0x8E66FCA4u) {  // 00609366 jz 0x00609425
                    if (c.ecx <= 0x7149E28Cu) {  // 00609372 jnbe 0x006093DB
                        if (c.ecx != 0x7149E28Cu) {  // 00609374 jz 0x006093C0
                            if (c.ecx != 0x6F485E11u) {  // 0060937C jz 0x006093A5
                                if (c.ecx != 0x7103DEA5u) goto loc_00609675;  // 00609384 jnz 0x00609675
                                if (c.eax != 0) {  // 0060938C jz 0x0060939C
                                    c.ecx = R32(0x8C9EFCu);  // 0060938E mov ecx, [0x008C9EFC]
                                    W32(c.eax, c.ecx);  // 00609394 mov [eax], ecx
                                    c.eax = R32(0x8C9EFCu);  // 00609396 mov eax, [0x008C9EFC]
                                    return Ret(c);  // 0060939B ret
                                }
                                W32(0x8C9EFCu, c.edx);  // 0060939C mov [0x008C9EFC], edx
                                c.eax = c.edx;  // 006093A2 mov eax, edx
                                return Ret(c);  // 006093A4 ret
                            }
                            if (c.eax != 0) {  // 006093A7 jz 0x006093B7
                                c.edx = R32(0x8CA070u);  // 006093A9 mov edx, [0x008CA070]
                                W32(c.eax, c.edx);  // 006093AF mov [eax], edx
                                c.eax = R32(0x8CA070u);  // 006093B1 mov eax, [0x008CA070]
                                return Ret(c);  // 006093B6 ret
                            }
                            W32(0x8CA070u, c.edx);  // 006093B7 mov [0x008CA070], edx
                            c.eax = c.edx;  // 006093BD mov eax, edx
                            return Ret(c);  // 006093BF ret
                        }
                        if (c.eax != 0) {  // 006093C2 jz 0x006093D2
                            c.ecx = R32(0x8CA040u);  // 006093C4 mov ecx, [0x008CA040]
                            W32(c.eax, c.ecx);  // 006093CA mov [eax], ecx
                            c.eax = R32(0x8CA040u);  // 006093CC mov eax, [0x008CA040]
                            return Ret(c);  // 006093D1 ret
                        }
                        W32(0x8CA040u, c.edx);  // 006093D2 mov [0x008CA040], edx
                        c.eax = c.edx;  // 006093D8 mov eax, edx
                        return Ret(c);  // 006093DA ret
                    }
                    if (c.ecx != 0x7D47EEA4u) {  // 006093E1 jz 0x0060940A
                        if (c.ecx != 0x83EA3EB4u) goto loc_00609675;  // 006093E9 jnz 0x00609675
                        if (c.eax != 0) {  // 006093F1 jz 0x00609401
                            c.edx = R32(0x8C9EC0u);  // 006093F3 mov edx, [0x008C9EC0]
                            W32(c.eax, c.edx);  // 006093F9 mov [eax], edx
                            c.eax = R32(0x8C9EC0u);  // 006093FB mov eax, [0x008C9EC0]
                            return Ret(c);  // 00609400 ret
                        }
                        W32(0x8C9EC0u, c.edx);  // 00609401 mov [0x008C9EC0], edx
                        c.eax = c.edx;  // 00609407 mov eax, edx
                        return Ret(c);  // 00609409 ret
                    }
                    if (c.eax != 0) {  // 0060940C jz 0x0060941C
                        c.ecx = R32(0x8C9EB4u);  // 0060940E mov ecx, [0x008C9EB4]
                        W32(c.eax, c.ecx);  // 00609414 mov [eax], ecx
                        c.eax = R32(0x8C9EB4u);  // 00609416 mov eax, [0x008C9EB4]
                        return Ret(c);  // 0060941B ret
                    }
                    W32(0x8C9EB4u, c.edx);  // 0060941C mov [0x008C9EB4], edx
                    c.eax = c.edx;  // 00609422 mov eax, edx
                    return Ret(c);  // 00609424 ret
                }
                if (c.eax != 0) {  // 00609427 jz 0x00609437
                    c.edx = R32(0x8C9FECu);  // 00609429 mov edx, [0x008C9FEC]
                    W32(c.eax, c.edx);  // 0060942F mov [eax], edx
                    c.eax = R32(0x8C9FECu);  // 00609431 mov eax, [0x008C9FEC]
                    return Ret(c);  // 00609436 ret
                }
                W32(0x8C9FECu, c.edx);  // 00609437 mov [0x008C9FEC], edx
                c.eax = c.edx;  // 0060943D mov eax, edx
                return Ret(c);  // 0060943F ret
            }
            if (c.ecx <= 0x97E817CFu) {  // 00609446 jnbe 0x006094AF
                if (c.ecx != 0x97E817CFu) {  // 00609448 jz 0x00609494
                    if (c.ecx != 0x92384430u) {  // 00609450 jz 0x00609479
                        if (c.ecx != 0x94CFE0D8u) goto loc_00609675;  // 00609458 jnz 0x00609675
                        if (c.eax != 0) {  // 00609460 jz 0x00609470
                            c.ecx = R32(0x8C9F14u);  // 00609462 mov ecx, [0x008C9F14]
                            W32(c.eax, c.ecx);  // 00609468 mov [eax], ecx
                            c.eax = R32(0x8C9F14u);  // 0060946A mov eax, [0x008C9F14]
                            return Ret(c);  // 0060946F ret
                        }
                        W32(0x8C9F14u, c.edx);  // 00609470 mov [0x008C9F14], edx
                        c.eax = c.edx;  // 00609476 mov eax, edx
                        return Ret(c);  // 00609478 ret
                    }
                    if (c.eax != 0) {  // 0060947B jz 0x0060948B
                        c.edx = R32(0x8C9F8Cu);  // 0060947D mov edx, [0x008C9F8C]
                        W32(c.eax, c.edx);  // 00609483 mov [eax], edx
                        c.eax = R32(0x8C9F8Cu);  // 00609485 mov eax, [0x008C9F8C]
                        return Ret(c);  // 0060948A ret
                    }
                    W32(0x8C9F8Cu, c.edx);  // 0060948B mov [0x008C9F8C], edx
                    c.eax = c.edx;  // 00609491 mov eax, edx
                    return Ret(c);  // 00609493 ret
                }
                if (c.eax != 0) {  // 00609496 jz 0x006094A6
                    c.ecx = R32(0x8C9FA4u);  // 00609498 mov ecx, [0x008C9FA4]
                    W32(c.eax, c.ecx);  // 0060949E mov [eax], ecx
                    c.eax = R32(0x8C9FA4u);  // 006094A0 mov eax, [0x008C9FA4]
                    return Ret(c);  // 006094A5 ret
                }
                W32(0x8C9FA4u, c.edx);  // 006094A6 mov [0x008C9FA4], edx
                c.eax = c.edx;  // 006094AC mov eax, edx
                return Ret(c);  // 006094AE ret
            }
            if (c.ecx != 0x995DD735u) {  // 006094B5 jz 0x006094DE
                if (c.ecx != 0x995DD736u) goto loc_00609675;  // 006094BD jnz 0x00609675
                if (c.eax != 0) {  // 006094C5 jz 0x006094D5
                    c.edx = R32(0x8CA004u);  // 006094C7 mov edx, [0x008CA004]
                    W32(c.eax, c.edx);  // 006094CD mov [eax], edx
                    c.eax = R32(0x8CA004u);  // 006094CF mov eax, [0x008CA004]
                    return Ret(c);  // 006094D4 ret
                }
                W32(0x8CA004u, c.edx);  // 006094D5 mov [0x008CA004], edx
                c.eax = c.edx;  // 006094DB mov eax, edx
                return Ret(c);  // 006094DD ret
            }
            if (c.eax != 0) {  // 006094E0 jz 0x006094F0
                c.ecx = R32(0x8CA010u);  // 006094E2 mov ecx, [0x008CA010]
                W32(c.eax, c.ecx);  // 006094E8 mov [eax], ecx
                c.eax = R32(0x8CA010u);  // 006094EA mov eax, [0x008CA010]
                return Ret(c);  // 006094EF ret
            }
            W32(0x8CA010u, c.edx);  // 006094F0 mov [0x008CA010], edx
            c.eax = c.edx;  // 006094F6 mov eax, edx
            return Ret(c);  // 006094F8 ret
        }
        if (c.eax != 0) {  // 006094FB jz 0x0060950B
            c.edx = R32(0x8C9F50u);  // 006094FD mov edx, [0x008C9F50]
            W32(c.eax, c.edx);  // 00609503 mov [eax], edx
            c.eax = R32(0x8C9F50u);  // 00609505 mov eax, [0x008C9F50]
            return Ret(c);  // 0060950A ret
        }
        W32(0x8C9F50u, c.edx);  // 0060950B mov [0x008C9F50], edx
        c.eax = c.edx;  // 00609511 mov eax, edx
        return Ret(c);  // 00609513 ret
    }
    if (c.ecx <= 0xB909F900u) {  // 0060951A jnbe 0x006095FA
        if (c.ecx != 0xB909F900u) {  // 00609520 jz 0x006095DF
            if (c.ecx <= 0xAD4E0189u) {  // 0060952C jnbe 0x00609595
                if (c.ecx != 0xAD4E0189u) {  // 0060952E jz 0x0060957A
                    if (c.ecx != 0xA3584E06u) {  // 00609536 jz 0x0060955F
                        if (c.ecx != 0xA9C00901u) goto loc_00609675;  // 0060953E jnz 0x00609675
                        if (c.eax != 0) {  // 00609546 jz 0x00609556
                            c.ecx = R32(0x8C9F2Cu);  // 00609548 mov ecx, [0x008C9F2C]
                            W32(c.eax, c.ecx);  // 0060954E mov [eax], ecx
                            c.eax = R32(0x8C9F2Cu);  // 00609550 mov eax, [0x008C9F2C]
                            return Ret(c);  // 00609555 ret
                        }
                        W32(0x8C9F2Cu, c.edx);  // 00609556 mov [0x008C9F2C], edx
                        c.eax = c.edx;  // 0060955C mov eax, edx
                        return Ret(c);  // 0060955E ret
                    }
                    if (c.eax != 0) {  // 00609561 jz 0x00609571
                        c.edx = R32(0x8C9FD4u);  // 00609563 mov edx, [0x008C9FD4]
                        W32(c.eax, c.edx);  // 00609569 mov [eax], edx
                        c.eax = R32(0x8C9FD4u);  // 0060956B mov eax, [0x008C9FD4]
                        return Ret(c);  // 00609570 ret
                    }
                    W32(0x8C9FD4u, c.edx);  // 00609571 mov [0x008C9FD4], edx
                    c.eax = c.edx;  // 00609577 mov eax, edx
                    return Ret(c);  // 00609579 ret
                }
                if (c.eax != 0) {  // 0060957C jz 0x0060958C
                    c.ecx = R32(0x8C9F38u);  // 0060957E mov ecx, [0x008C9F38]
                    W32(c.eax, c.ecx);  // 00609584 mov [eax], ecx
                    c.eax = R32(0x8C9F38u);  // 00609586 mov eax, [0x008C9F38]
                    return Ret(c);  // 0060958B ret
                }
                W32(0x8C9F38u, c.edx);  // 0060958C mov [0x008C9F38], edx
                c.eax = c.edx;  // 00609592 mov eax, edx
                return Ret(c);  // 00609594 ret
            }
            if (c.ecx != 0xAD730821u) {  // 0060959B jz 0x006095C4
                if (c.ecx != 0xB79710CEu) goto loc_00609675;  // 006095A3 jnz 0x00609675
                if (c.eax != 0) {  // 006095AB jz 0x006095BB
                    c.edx = R32(0x8C9FC8u);  // 006095AD mov edx, [0x008C9FC8]
                    W32(c.eax, c.edx);  // 006095B3 mov [eax], edx
                    c.eax = R32(0x8C9FC8u);  // 006095B5 mov eax, [0x008C9FC8]
                    return Ret(c);  // 006095BA ret
                }
                W32(0x8C9FC8u, c.edx);  // 006095BB mov [0x008C9FC8], edx
                c.eax = c.edx;  // 006095C1 mov eax, edx
                return Ret(c);  // 006095C3 ret
            }
            if (c.eax != 0) {  // 006095C6 jz 0x006095D6
                c.ecx = R32(0x8C9EE4u);  // 006095C8 mov ecx, [0x008C9EE4]
                W32(c.eax, c.ecx);  // 006095CE mov [eax], ecx
                c.eax = R32(0x8C9EE4u);  // 006095D0 mov eax, [0x008C9EE4]
                return Ret(c);  // 006095D5 ret
            }
            W32(0x8C9EE4u, c.edx);  // 006095D6 mov [0x008C9EE4], edx
            c.eax = c.edx;  // 006095DC mov eax, edx
            return Ret(c);  // 006095DE ret
        }
        if (c.eax != 0) {  // 006095E1 jz 0x006095F1
            c.edx = R32(0x8CA04Cu);  // 006095E3 mov edx, [0x008CA04C]
            W32(c.eax, c.edx);  // 006095E9 mov [eax], edx
            c.eax = R32(0x8CA04Cu);  // 006095EB mov eax, [0x008CA04C]
            return Ret(c);  // 006095F0 ret
        }
        W32(0x8CA04Cu, c.edx);  // 006095F1 mov [0x008CA04C], edx
        c.eax = c.edx;  // 006095F7 mov eax, edx
        return Ret(c);  // 006095F9 ret
    }
    if (c.ecx <= 0xDCAE40D6u) {  // 00609600 jnbe 0x00609665
        if (c.ecx != 0xDCAE40D6u) {  // 00609602 jz 0x0060964A
            if (c.ecx != 0xD8397AB7u) {  // 0060960A jz 0x0060962F
                if (c.ecx != 0xDC49456Eu) goto loc_00609675;  // 00609612 jnz 0x00609675
                if (c.eax != 0) {  // 00609616 jz 0x00609626
                    c.ecx = R32(0x8CA064u);  // 00609618 mov ecx, [0x008CA064]
                    W32(c.eax, c.ecx);  // 0060961E mov [eax], ecx
                    c.eax = R32(0x8CA064u);  // 00609620 mov eax, [0x008CA064]
                    return Ret(c);  // 00609625 ret
                }
                W32(0x8CA064u, c.edx);  // 00609626 mov [0x008CA064], edx
                c.eax = c.edx;  // 0060962C mov eax, edx
                return Ret(c);  // 0060962E ret
            }
            if (c.eax != 0) {  // 00609631 jz 0x00609641
                c.edx = R32(0x8C9F5Cu);  // 00609633 mov edx, [0x008C9F5C]
                W32(c.eax, c.edx);  // 00609639 mov [eax], edx
                c.eax = R32(0x8C9F5Cu);  // 0060963B mov eax, [0x008C9F5C]
                return Ret(c);  // 00609640 ret
            }
            W32(0x8C9F5Cu, c.edx);  // 00609641 mov [0x008C9F5C], edx
            c.eax = c.edx;  // 00609647 mov eax, edx
            return Ret(c);  // 00609649 ret
        }
        if (c.eax != 0) {  // 0060964C jz 0x0060965C
            c.ecx = R32(0x8C9FF8u);  // 0060964E mov ecx, [0x008C9FF8]
            W32(c.eax, c.ecx);  // 00609654 mov [eax], ecx
            c.eax = R32(0x8C9FF8u);  // 00609656 mov eax, [0x008C9FF8]
            return Ret(c);  // 0060965B ret
        }
        W32(0x8C9FF8u, c.edx);  // 0060965C mov [0x008C9FF8], edx
        c.eax = c.edx;  // 00609662 mov eax, edx
        return Ret(c);  // 00609664 ret
    }
    if (c.ecx == 0xDF3DBDCBu) goto loc_00609693;  // 0060966B jz 0x00609693
    if (c.ecx == 0xEEB3F0BDu) goto loc_00609678;  // 00609673 jz 0x00609678
loc_00609675:
    c.eax = 0u;  // 00609675 xor eax, eax
    return Ret(c);  // 00609677 ret
loc_00609678:
    if (c.eax != 0) {  // 0060967A jz 0x0060968A
        c.edx = R32(0x8C9FB0u);  // 0060967C mov edx, [0x008C9FB0]
        W32(c.eax, c.edx);  // 00609682 mov [eax], edx
        c.eax = R32(0x8C9FB0u);  // 00609684 mov eax, [0x008C9FB0]
        return Ret(c);  // 00609689 ret
    }
    W32(0x8C9FB0u, c.edx);  // 0060968A mov [0x008C9FB0], edx
    c.eax = c.edx;  // 00609690 mov eax, edx
    return Ret(c);  // 00609692 ret
loc_00609693:
    if (c.eax != 0) {  // 00609695 jz 0x006096A5
        c.ecx = R32(0x8C9ECCu);  // 00609697 mov ecx, [0x008C9ECC]
        W32(c.eax, c.ecx);  // 0060969D mov [eax], ecx
        c.eax = R32(0x8C9ECCu);  // 0060969F mov eax, [0x008C9ECC]
        return Ret(c);  // 006096A4 ret
    }
    W32(0x8C9ECCu, c.edx);  // 006096A5 mov [0x008C9ECC], edx
    c.eax = c.edx;  // 006096AB mov eax, edx
    return Ret(c);  // 006096AD ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00608FB0) { decomp::LevelScript_piano_lupo_AnimHandles_generic_human(ctx); }
