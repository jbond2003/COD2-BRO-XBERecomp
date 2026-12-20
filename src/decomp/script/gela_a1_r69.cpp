// script / GELA mission section, agent 1 round 69: gela level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// LevelScript_gela_AnimHandles_generic_human (005BC0B0): the animation handle for a hash (a search tree of compares)
void LevelScript_gela_AnimHandles_generic_human(X86Context& c) {
    if (c.eax <= 0x69888A9Fu) {  // 005BC0B5 jnbe 0x005BC39E
        if (c.eax != 0x69888A9Fu) {  // 005BC0BB jz 0x005BC383
            if (c.eax <= 0x2D70AEC2u) {  // 005BC0C6 jnbe 0x005BC238
                if (c.eax != 0x2D70AEC2u) {  // 005BC0CC jz 0x005BC21D
                    if (c.eax <= 0x1933DA87u) {  // 005BC0D7 jnbe 0x005BC18D
                        if (c.eax != 0x1933DA87u) {  // 005BC0DD jz 0x005BC173
                            if (c.eax <= 0x10554522u) {  // 005BC0E8 jnbe 0x005BC14D
                                if (c.eax != 0x10554522u) {  // 005BC0EA jz 0x005BC133
                                    if (c.eax != 0x102318Eu) {  // 005BC0F1 jz 0x005BC118
                                        if (c.eax != 0x75EB9D4u) goto loc_005BC5E1;  // 005BC0F8 jnz 0x005BC5E1
                                        if (c.ecx != 0) {  // 005BC100 jz 0x005BC10F
                                            c.eax = R32(0x8C98A8u);  // 005BC102 mov eax, [0x008C98A8]
                                            W32(c.ecx, c.eax);  // 005BC107 mov [ecx], eax
                                            c.eax = R32(0x8C98A8u);  // 005BC109 mov eax, [0x008C98A8]
                                            return Ret(c);  // 005BC10E ret
                                        }
                                        W32(0x8C98A8u, c.edx);  // 005BC10F mov [0x008C98A8], edx
                                        c.eax = c.edx;  // 005BC115 mov eax, edx
                                        return Ret(c);  // 005BC117 ret
                                    }
                                    if (c.ecx != 0) {  // 005BC11A jz 0x005BC12A
                                        c.edx = R32(0x8C98D8u);  // 005BC11C mov edx, [0x008C98D8]
                                        W32(c.ecx, c.edx);  // 005BC122 mov [ecx], edx
                                        c.eax = R32(0x8C98D8u);  // 005BC124 mov eax, [0x008C98D8]
                                        return Ret(c);  // 005BC129 ret
                                    }
                                    W32(0x8C98D8u, c.edx);  // 005BC12A mov [0x008C98D8], edx
                                    c.eax = c.edx;  // 005BC130 mov eax, edx
                                    return Ret(c);  // 005BC132 ret
                                }
                                if (c.ecx != 0) {  // 005BC135 jz 0x005BC144
                                    c.eax = R32(0x8C9884u);  // 005BC137 mov eax, [0x008C9884]
                                    W32(c.ecx, c.eax);  // 005BC13C mov [ecx], eax
                                    c.eax = R32(0x8C9884u);  // 005BC13E mov eax, [0x008C9884]
                                    return Ret(c);  // 005BC143 ret
                                }
                                W32(0x8C9884u, c.edx);  // 005BC144 mov [0x008C9884], edx
                                c.eax = c.edx;  // 005BC14A mov eax, edx
                                return Ret(c);  // 005BC14C ret
                            }
                            if (c.eax != 0x1379BE13u) goto loc_005BC5E1;  // 005BC152 jnz 0x005BC5E1
                            if (c.ecx != 0) {  // 005BC15A jz 0x005BC16A
                                c.edx = R32(0x8C98E4u);  // 005BC15C mov edx, [0x008C98E4]
                                W32(c.ecx, c.edx);  // 005BC162 mov [ecx], edx
                                c.eax = R32(0x8C98E4u);  // 005BC164 mov eax, [0x008C98E4]
                                return Ret(c);  // 005BC169 ret
                            }
                            W32(0x8C98E4u, c.edx);  // 005BC16A mov [0x008C98E4], edx
                            c.eax = c.edx;  // 005BC170 mov eax, edx
                            return Ret(c);  // 005BC172 ret
                        }
                        if (c.ecx != 0) {  // 005BC175 jz 0x005BC184
                            c.eax = R32(0x8C97B8u);  // 005BC177 mov eax, [0x008C97B8]
                            W32(c.ecx, c.eax);  // 005BC17C mov [ecx], eax
                            c.eax = R32(0x8C97B8u);  // 005BC17E mov eax, [0x008C97B8]
                            return Ret(c);  // 005BC183 ret
                        }
                        W32(0x8C97B8u, c.edx);  // 005BC184 mov [0x008C97B8], edx
                        c.eax = c.edx;  // 005BC18A mov eax, edx
                        return Ret(c);  // 005BC18C ret
                    }
                    if (c.eax <= 0x2D70A9C2u) {  // 005BC192 jnbe 0x005BC1F8
                        if (c.eax != 0x2D70A9C2u) {  // 005BC194 jz 0x005BC1DD
                            if (c.eax != 0x1AC54D19u) {  // 005BC19B jz 0x005BC1C3
                                if (c.eax != 0x2D70A8C2u) goto loc_005BC5E1;  // 005BC1A2 jnz 0x005BC5E1
                                if (c.ecx != 0) {  // 005BC1AA jz 0x005BC1BA
                                    c.edx = R32(0x8C97C4u);  // 005BC1AC mov edx, [0x008C97C4]
                                    W32(c.ecx, c.edx);  // 005BC1B2 mov [ecx], edx
                                    c.eax = R32(0x8C97C4u);  // 005BC1B4 mov eax, [0x008C97C4]
                                    return Ret(c);  // 005BC1B9 ret
                                }
                                W32(0x8C97C4u, c.edx);  // 005BC1BA mov [0x008C97C4], edx
                                c.eax = c.edx;  // 005BC1C0 mov eax, edx
                                return Ret(c);  // 005BC1C2 ret
                            }
                            if (c.ecx != 0) {  // 005BC1C5 jz 0x005BC1D4
                                c.eax = R32(0x8C9848u);  // 005BC1C7 mov eax, [0x008C9848]
                                W32(c.ecx, c.eax);  // 005BC1CC mov [ecx], eax
                                c.eax = R32(0x8C9848u);  // 005BC1CE mov eax, [0x008C9848]
                                return Ret(c);  // 005BC1D3 ret
                            }
                            W32(0x8C9848u, c.edx);  // 005BC1D4 mov [0x008C9848], edx
                            c.eax = c.edx;  // 005BC1DA mov eax, edx
                            return Ret(c);  // 005BC1DC ret
                        }
                        if (c.ecx != 0) {  // 005BC1DF jz 0x005BC1EF
                            c.edx = R32(0x8C97E8u);  // 005BC1E1 mov edx, [0x008C97E8]
                            W32(c.ecx, c.edx);  // 005BC1E7 mov [ecx], edx
                            c.eax = R32(0x8C97E8u);  // 005BC1E9 mov eax, [0x008C97E8]
                            return Ret(c);  // 005BC1EE ret
                        }
                        W32(0x8C97E8u, c.edx);  // 005BC1EF mov [0x008C97E8], edx
                        c.eax = c.edx;  // 005BC1F5 mov eax, edx
                        return Ret(c);  // 005BC1F7 ret
                    }
                    if (c.eax != 0x2D70ABC2u) goto loc_005BC5E1;  // 005BC1FD jnz 0x005BC5E1
                    if (c.ecx != 0) {  // 005BC205 jz 0x005BC214
                        c.eax = R32(0x8C97A0u);  // 005BC207 mov eax, [0x008C97A0]
                        W32(c.ecx, c.eax);  // 005BC20C mov [ecx], eax
                        c.eax = R32(0x8C97A0u);  // 005BC20E mov eax, [0x008C97A0]
                        return Ret(c);  // 005BC213 ret
                    }
                    W32(0x8C97A0u, c.edx);  // 005BC214 mov [0x008C97A0], edx
                    c.eax = c.edx;  // 005BC21A mov eax, edx
                    return Ret(c);  // 005BC21C ret
                }
                if (c.ecx != 0) {  // 005BC21F jz 0x005BC22F
                    c.edx = R32(0x8C980Cu);  // 005BC221 mov edx, [0x008C980C]
                    W32(c.ecx, c.edx);  // 005BC227 mov [ecx], edx
                    c.eax = R32(0x8C980Cu);  // 005BC229 mov eax, [0x008C980C]
                    return Ret(c);  // 005BC22E ret
                }
                W32(0x8C980Cu, c.edx);  // 005BC22F mov [0x008C980C], edx
                c.eax = c.edx;  // 005BC235 mov eax, edx
                return Ret(c);  // 005BC237 ret
            }
            if (c.eax <= 0x48873823u) {  // 005BC23D jnbe 0x005BC2F3
                if (c.eax != 0x48873823u) {  // 005BC243 jz 0x005BC2D9
                    if (c.eax <= 0x38F9FCCBu) {  // 005BC24E jnbe 0x005BC2B3
                        if (c.eax != 0x38F9FCCBu) {  // 005BC250 jz 0x005BC299
                            if (c.eax != 0x36C91AC2u) {  // 005BC257 jz 0x005BC27E
                                if (c.eax != 0x38F9FCC3u) goto loc_005BC5E1;  // 005BC25E jnz 0x005BC5E1
                                if (c.ecx != 0) {  // 005BC266 jz 0x005BC275
                                    c.eax = R32(0x8C97D0u);  // 005BC268 mov eax, [0x008C97D0]
                                    W32(c.ecx, c.eax);  // 005BC26D mov [ecx], eax
                                    c.eax = R32(0x8C97D0u);  // 005BC26F mov eax, [0x008C97D0]
                                    return Ret(c);  // 005BC274 ret
                                }
                                W32(0x8C97D0u, c.edx);  // 005BC275 mov [0x008C97D0], edx
                                c.eax = c.edx;  // 005BC27B mov eax, edx
                                return Ret(c);  // 005BC27D ret
                            }
                            if (c.ecx != 0) {  // 005BC280 jz 0x005BC290
                                c.edx = R32(0x8C9788u);  // 005BC282 mov edx, [0x008C9788]
                                W32(c.ecx, c.edx);  // 005BC288 mov [ecx], edx
                                c.eax = R32(0x8C9788u);  // 005BC28A mov eax, [0x008C9788]
                                return Ret(c);  // 005BC28F ret
                            }
                            W32(0x8C9788u, c.edx);  // 005BC290 mov [0x008C9788], edx
                            c.eax = c.edx;  // 005BC296 mov eax, edx
                            return Ret(c);  // 005BC298 ret
                        }
                        if (c.ecx != 0) {  // 005BC29B jz 0x005BC2AA
                            c.eax = R32(0x8C97ACu);  // 005BC29D mov eax, [0x008C97AC]
                            W32(c.ecx, c.eax);  // 005BC2A2 mov [ecx], eax
                            c.eax = R32(0x8C97ACu);  // 005BC2A4 mov eax, [0x008C97AC]
                            return Ret(c);  // 005BC2A9 ret
                        }
                        W32(0x8C97ACu, c.edx);  // 005BC2AA mov [0x008C97AC], edx
                        c.eax = c.edx;  // 005BC2B0 mov eax, edx
                        return Ret(c);  // 005BC2B2 ret
                    }
                    if (c.eax != 0x38F9FCFBu) goto loc_005BC5E1;  // 005BC2B8 jnz 0x005BC5E1
                    if (c.ecx != 0) {  // 005BC2C0 jz 0x005BC2D0
                        c.edx = R32(0x8C97F4u);  // 005BC2C2 mov edx, [0x008C97F4]
                        W32(c.ecx, c.edx);  // 005BC2C8 mov [ecx], edx
                        c.eax = R32(0x8C97F4u);  // 005BC2CA mov eax, [0x008C97F4]
                        return Ret(c);  // 005BC2CF ret
                    }
                    W32(0x8C97F4u, c.edx);  // 005BC2D0 mov [0x008C97F4], edx
                    c.eax = c.edx;  // 005BC2D6 mov eax, edx
                    return Ret(c);  // 005BC2D8 ret
                }
                if (c.ecx != 0) {  // 005BC2DB jz 0x005BC2EA
                    c.eax = R32(0x8C9854u);  // 005BC2DD mov eax, [0x008C9854]
                    W32(c.ecx, c.eax);  // 005BC2E2 mov [ecx], eax
                    c.eax = R32(0x8C9854u);  // 005BC2E4 mov eax, [0x008C9854]
                    return Ret(c);  // 005BC2E9 ret
                }
                W32(0x8C9854u, c.edx);  // 005BC2EA mov [0x008C9854], edx
                c.eax = c.edx;  // 005BC2F0 mov eax, edx
                return Ret(c);  // 005BC2F2 ret
            }
            if (c.eax <= 0x63B994EBu) {  // 005BC2F8 jnbe 0x005BC35E
                if (c.eax != 0x63B994EBu) {  // 005BC2FA jz 0x005BC343
                    if (c.eax != 0x557848C5u) {  // 005BC301 jz 0x005BC329
                        if (c.eax != 0x5933DA87u) goto loc_005BC5E1;  // 005BC308 jnz 0x005BC5E1
                        if (c.ecx != 0) {  // 005BC310 jz 0x005BC320
                            c.edx = R32(0x8C97DCu);  // 005BC312 mov edx, [0x008C97DC]
                            W32(c.ecx, c.edx);  // 005BC318 mov [ecx], edx
                            c.eax = R32(0x8C97DCu);  // 005BC31A mov eax, [0x008C97DC]
                            return Ret(c);  // 005BC31F ret
                        }
                        W32(0x8C97DCu, c.edx);  // 005BC320 mov [0x008C97DC], edx
                        c.eax = c.edx;  // 005BC326 mov eax, edx
                        return Ret(c);  // 005BC328 ret
                    }
                    if (c.ecx != 0) {  // 005BC32B jz 0x005BC33A
                        c.eax = R32(0x8C9818u);  // 005BC32D mov eax, [0x008C9818]
                        W32(c.ecx, c.eax);  // 005BC332 mov [ecx], eax
                        c.eax = R32(0x8C9818u);  // 005BC334 mov eax, [0x008C9818]
                        return Ret(c);  // 005BC339 ret
                    }
                    W32(0x8C9818u, c.edx);  // 005BC33A mov [0x008C9818], edx
                    c.eax = c.edx;  // 005BC340 mov eax, edx
                    return Ret(c);  // 005BC342 ret
                }
                if (c.ecx != 0) {  // 005BC345 jz 0x005BC355
                    c.edx = R32(0x8C9830u);  // 005BC347 mov edx, [0x008C9830]
                    W32(c.ecx, c.edx);  // 005BC34D mov [ecx], edx
                    c.eax = R32(0x8C9830u);  // 005BC34F mov eax, [0x008C9830]
                    return Ret(c);  // 005BC354 ret
                }
                W32(0x8C9830u, c.edx);  // 005BC355 mov [0x008C9830], edx
                c.eax = c.edx;  // 005BC35B mov eax, edx
                return Ret(c);  // 005BC35D ret
            }
            if (c.eax != 0x66E41EDDu) goto loc_005BC5E1;  // 005BC363 jnz 0x005BC5E1
            if (c.ecx != 0) {  // 005BC36B jz 0x005BC37A
                c.eax = R32(0x8C98C0u);  // 005BC36D mov eax, [0x008C98C0]
                W32(c.ecx, c.eax);  // 005BC372 mov [ecx], eax
                c.eax = R32(0x8C98C0u);  // 005BC374 mov eax, [0x008C98C0]
                return Ret(c);  // 005BC379 ret
            }
            W32(0x8C98C0u, c.edx);  // 005BC37A mov [0x008C98C0], edx
            c.eax = c.edx;  // 005BC380 mov eax, edx
            return Ret(c);  // 005BC382 ret
        }
        if (c.ecx != 0) {  // 005BC385 jz 0x005BC395
            c.edx = R32(0x8C989Cu);  // 005BC387 mov edx, [0x008C989C]
            W32(c.ecx, c.edx);  // 005BC38D mov [ecx], edx
            c.eax = R32(0x8C989Cu);  // 005BC38F mov eax, [0x008C989C]
            return Ret(c);  // 005BC394 ret
        }
        W32(0x8C989Cu, c.edx);  // 005BC395 mov [0x008C989C], edx
        c.eax = c.edx;  // 005BC39B mov eax, edx
        return Ret(c);  // 005BC39D ret
    }
    if (c.eax <= 0x9F537C38u) {  // 005BC3A3 jnbe 0x005BC515
        if (c.eax != 0x9F537C38u) {  // 005BC3A9 jz 0x005BC4FA
            if (c.eax <= 0x7EC11AD2u) {  // 005BC3B4 jnbe 0x005BC46A
                if (c.eax != 0x7EC11AD2u) {  // 005BC3BA jz 0x005BC450
                    if (c.eax <= 0x7D7DA3DFu) {  // 005BC3C5 jnbe 0x005BC42A
                        if (c.eax != 0x7D7DA3DFu) {  // 005BC3C7 jz 0x005BC410
                            if (c.eax != 0x698F3D5Fu) {  // 005BC3CE jz 0x005BC3F5
                                if (c.eax != 0x7CE15BDFu) goto loc_005BC5E1;  // 005BC3D5 jnz 0x005BC5E1
                                if (c.ecx != 0) {  // 005BC3DD jz 0x005BC3EC
                                    c.eax = R32(0x8C9758u);  // 005BC3DF mov eax, [0x008C9758]
                                    W32(c.ecx, c.eax);  // 005BC3E4 mov [ecx], eax
                                    c.eax = R32(0x8C9758u);  // 005BC3E6 mov eax, [0x008C9758]
                                    return Ret(c);  // 005BC3EB ret
                                }
                                W32(0x8C9758u, c.edx);  // 005BC3EC mov [0x008C9758], edx
                                c.eax = c.edx;  // 005BC3F2 mov eax, edx
                                return Ret(c);  // 005BC3F4 ret
                            }
                            if (c.ecx != 0) {  // 005BC3F7 jz 0x005BC407
                                c.edx = R32(0x8C9890u);  // 005BC3F9 mov edx, [0x008C9890]
                                W32(c.ecx, c.edx);  // 005BC3FF mov [ecx], edx
                                c.eax = R32(0x8C9890u);  // 005BC401 mov eax, [0x008C9890]
                                return Ret(c);  // 005BC406 ret
                            }
                            W32(0x8C9890u, c.edx);  // 005BC407 mov [0x008C9890], edx
                            c.eax = c.edx;  // 005BC40D mov eax, edx
                            return Ret(c);  // 005BC40F ret
                        }
                        if (c.ecx != 0) {  // 005BC412 jz 0x005BC421
                            c.eax = R32(0x8C977Cu);  // 005BC414 mov eax, [0x008C977C]
                            W32(c.ecx, c.eax);  // 005BC419 mov [ecx], eax
                            c.eax = R32(0x8C977Cu);  // 005BC41B mov eax, [0x008C977C]
                            return Ret(c);  // 005BC420 ret
                        }
                        W32(0x8C977Cu, c.edx);  // 005BC421 mov [0x008C977C], edx
                        c.eax = c.edx;  // 005BC427 mov eax, edx
                        return Ret(c);  // 005BC429 ret
                    }
                    if (c.eax != 0x7DAD15F6u) goto loc_005BC5E1;  // 005BC42F jnz 0x005BC5E1
                    if (c.ecx != 0) {  // 005BC437 jz 0x005BC447
                        c.edx = R32(0x8C9770u);  // 005BC439 mov edx, [0x008C9770]
                        W32(c.ecx, c.edx);  // 005BC43F mov [ecx], edx
                        c.eax = R32(0x8C9770u);  // 005BC441 mov eax, [0x008C9770]
                        return Ret(c);  // 005BC446 ret
                    }
                    W32(0x8C9770u, c.edx);  // 005BC447 mov [0x008C9770], edx
                    c.eax = c.edx;  // 005BC44D mov eax, edx
                    return Ret(c);  // 005BC44F ret
                }
                if (c.ecx != 0) {  // 005BC452 jz 0x005BC461
                    c.eax = R32(0x8C983Cu);  // 005BC454 mov eax, [0x008C983C]
                    W32(c.ecx, c.eax);  // 005BC459 mov [ecx], eax
                    c.eax = R32(0x8C983Cu);  // 005BC45B mov eax, [0x008C983C]
                    return Ret(c);  // 005BC460 ret
                }
                W32(0x8C983Cu, c.edx);  // 005BC461 mov [0x008C983C], edx
                c.eax = c.edx;  // 005BC467 mov eax, edx
                return Ret(c);  // 005BC469 ret
            }
            if (c.eax <= 0x9933DA86u) {  // 005BC46F jnbe 0x005BC4D5
                if (c.eax != 0x9933DA86u) {  // 005BC471 jz 0x005BC4BA
                    if (c.eax != 0x8E2CDA35u) {  // 005BC478 jz 0x005BC4A0
                        if (c.eax != 0x8F5F98B9u) goto loc_005BC5E1;  // 005BC47F jnz 0x005BC5E1
                        if (c.ecx != 0) {  // 005BC487 jz 0x005BC497
                            c.edx = R32(0x8C9824u);  // 005BC489 mov edx, [0x008C9824]
                            W32(c.ecx, c.edx);  // 005BC48F mov [ecx], edx
                            c.eax = R32(0x8C9824u);  // 005BC491 mov eax, [0x008C9824]
                            return Ret(c);  // 005BC496 ret
                        }
                        W32(0x8C9824u, c.edx);  // 005BC497 mov [0x008C9824], edx
                        c.eax = c.edx;  // 005BC49D mov eax, edx
                        return Ret(c);  // 005BC49F ret
                    }
                    if (c.ecx != 0) {  // 005BC4A2 jz 0x005BC4B1
                        c.eax = R32(0x8C9878u);  // 005BC4A4 mov eax, [0x008C9878]
                        W32(c.ecx, c.eax);  // 005BC4A9 mov [ecx], eax
                        c.eax = R32(0x8C9878u);  // 005BC4AB mov eax, [0x008C9878]
                        return Ret(c);  // 005BC4B0 ret
                    }
                    W32(0x8C9878u, c.edx);  // 005BC4B1 mov [0x008C9878], edx
                    c.eax = c.edx;  // 005BC4B7 mov eax, edx
                    return Ret(c);  // 005BC4B9 ret
                }
                if (c.ecx != 0) {  // 005BC4BC jz 0x005BC4CC
                    c.edx = R32(0x8C9800u);  // 005BC4BE mov edx, [0x008C9800]
                    W32(c.ecx, c.edx);  // 005BC4C4 mov [ecx], edx
                    c.eax = R32(0x8C9800u);  // 005BC4C6 mov eax, [0x008C9800]
                    return Ret(c);  // 005BC4CB ret
                }
                W32(0x8C9800u, c.edx);  // 005BC4CC mov [0x008C9800], edx
                c.eax = c.edx;  // 005BC4D2 mov eax, edx
                return Ret(c);  // 005BC4D4 ret
            }
            if (c.eax != 0x9D24AFBAu) goto loc_005BC5E1;  // 005BC4DA jnz 0x005BC5E1
            if (c.ecx != 0) {  // 005BC4E2 jz 0x005BC4F1
                c.eax = R32(0x8C98B4u);  // 005BC4E4 mov eax, [0x008C98B4]
                W32(c.ecx, c.eax);  // 005BC4E9 mov [ecx], eax
                c.eax = R32(0x8C98B4u);  // 005BC4EB mov eax, [0x008C98B4]
                return Ret(c);  // 005BC4F0 ret
            }
            W32(0x8C98B4u, c.edx);  // 005BC4F1 mov [0x008C98B4], edx
            c.eax = c.edx;  // 005BC4F7 mov eax, edx
            return Ret(c);  // 005BC4F9 ret
        }
        if (c.ecx != 0) {  // 005BC4FC jz 0x005BC50C
            c.edx = R32(0x8C98F0u);  // 005BC4FE mov edx, [0x008C98F0]
            W32(c.ecx, c.edx);  // 005BC504 mov [ecx], edx
            c.eax = R32(0x8C98F0u);  // 005BC506 mov eax, [0x008C98F0]
            return Ret(c);  // 005BC50B ret
        }
        W32(0x8C98F0u, c.edx);  // 005BC50C mov [0x008C98F0], edx
        c.eax = c.edx;  // 005BC512 mov eax, edx
        return Ret(c);  // 005BC514 ret
    }
    if (c.eax <= 0xD917B03Au) {  // 005BC51A jnbe 0x005BC5CC
        if (c.eax != 0xD917B03Au) {  // 005BC520 jz 0x005BC5B2
            if (c.eax <= 0xBFF89FDAu) {  // 005BC52B jnbe 0x005BC590
                if (c.eax != 0xBFF89FDAu) {  // 005BC52D jz 0x005BC576
                    if (c.eax != 0xA01F12EAu) {  // 005BC534 jz 0x005BC55B
                        if (c.eax != 0xB909F900u) goto loc_005BC5E1;  // 005BC53B jnz 0x005BC5E1
                        if (c.ecx != 0) {  // 005BC543 jz 0x005BC552
                            c.eax = R32(0x8C98FCu);  // 005BC545 mov eax, [0x008C98FC]
                            W32(c.ecx, c.eax);  // 005BC54A mov [ecx], eax
                            c.eax = R32(0x8C98FCu);  // 005BC54C mov eax, [0x008C98FC]
                            return Ret(c);  // 005BC551 ret
                        }
                        W32(0x8C98FCu, c.edx);  // 005BC552 mov [0x008C98FC], edx
                        c.eax = c.edx;  // 005BC558 mov eax, edx
                        return Ret(c);  // 005BC55A ret
                    }
                    if (c.ecx != 0) {  // 005BC55D jz 0x005BC56D
                        c.edx = R32(0x8C9908u);  // 005BC55F mov edx, [0x008C9908]
                        W32(c.ecx, c.edx);  // 005BC565 mov [ecx], edx
                        c.eax = R32(0x8C9908u);  // 005BC567 mov eax, [0x008C9908]
                        return Ret(c);  // 005BC56C ret
                    }
                    W32(0x8C9908u, c.edx);  // 005BC56D mov [0x008C9908], edx
                    c.eax = c.edx;  // 005BC573 mov eax, edx
                    return Ret(c);  // 005BC575 ret
                }
                if (c.ecx != 0) {  // 005BC578 jz 0x005BC587
                    c.eax = R32(0x8C986Cu);  // 005BC57A mov eax, [0x008C986C]
                    W32(c.ecx, c.eax);  // 005BC57F mov [ecx], eax
                    c.eax = R32(0x8C986Cu);  // 005BC581 mov eax, [0x008C986C]
                    return Ret(c);  // 005BC586 ret
                }
                W32(0x8C986Cu, c.edx);  // 005BC587 mov [0x008C986C], edx
                c.eax = c.edx;  // 005BC58D mov eax, edx
                return Ret(c);  // 005BC58F ret
            }
            if (c.eax != 0xBFFF281Au) goto loc_005BC5E1;  // 005BC595 jnz 0x005BC5E1
            if (c.ecx != 0) {  // 005BC599 jz 0x005BC5A9
                c.edx = R32(0x8C9860u);  // 005BC59B mov edx, [0x008C9860]
                W32(c.ecx, c.edx);  // 005BC5A1 mov [ecx], edx
                c.eax = R32(0x8C9860u);  // 005BC5A3 mov eax, [0x008C9860]
                return Ret(c);  // 005BC5A8 ret
            }
            W32(0x8C9860u, c.edx);  // 005BC5A9 mov [0x008C9860], edx
            c.eax = c.edx;  // 005BC5AF mov eax, edx
            return Ret(c);  // 005BC5B1 ret
        }
        if (c.ecx != 0) {  // 005BC5B4 jz 0x005BC5C3
            c.eax = R32(0x8C98CCu);  // 005BC5B6 mov eax, [0x008C98CC]
            W32(c.ecx, c.eax);  // 005BC5BB mov [ecx], eax
            c.eax = R32(0x8C98CCu);  // 005BC5BD mov eax, [0x008C98CC]
            return Ret(c);  // 005BC5C2 ret
        }
        W32(0x8C98CCu, c.edx);  // 005BC5C3 mov [0x008C98CC], edx
        c.eax = c.edx;  // 005BC5C9 mov eax, edx
        return Ret(c);  // 005BC5CB ret
    }
    if (c.eax == 0xD933DA87u) goto loc_005BC619;  // 005BC5D1 jz 0x005BC619
    if (c.eax == 0xF3E78EC8u) goto loc_005BC5FF;  // 005BC5D8 jz 0x005BC5FF
    if (c.eax == 0xF3EE4001u) goto loc_005BC5E4;  // 005BC5DF jz 0x005BC5E4
loc_005BC5E1:
    c.eax = 0u;  // 005BC5E1 xor eax, eax
    return Ret(c);  // 005BC5E3 ret
loc_005BC5E4:
    if (c.ecx != 0) {  // 005BC5E6 jz 0x005BC5F6
        c.edx = R32(0x8C9764u);  // 005BC5E8 mov edx, [0x008C9764]
        W32(c.ecx, c.edx);  // 005BC5EE mov [ecx], edx
        c.eax = R32(0x8C9764u);  // 005BC5F0 mov eax, [0x008C9764]
        return Ret(c);  // 005BC5F5 ret
    }
    W32(0x8C9764u, c.edx);  // 005BC5F6 mov [0x008C9764], edx
    c.eax = c.edx;  // 005BC5FC mov eax, edx
    return Ret(c);  // 005BC5FE ret
loc_005BC5FF:
    if (c.ecx != 0) {  // 005BC601 jz 0x005BC610
        c.eax = R32(0x8C974Cu);  // 005BC603 mov eax, [0x008C974C]
        W32(c.ecx, c.eax);  // 005BC608 mov [ecx], eax
        c.eax = R32(0x8C974Cu);  // 005BC60A mov eax, [0x008C974C]
        return Ret(c);  // 005BC60F ret
    }
    W32(0x8C974Cu, c.edx);  // 005BC610 mov [0x008C974C], edx
    c.eax = c.edx;  // 005BC616 mov eax, edx
    return Ret(c);  // 005BC618 ret
loc_005BC619:
    if (c.ecx != 0) {  // 005BC61B jz 0x005BC62B
        c.edx = R32(0x8C9794u);  // 005BC61D mov edx, [0x008C9794]
        W32(c.ecx, c.edx);  // 005BC623 mov [ecx], edx
        c.eax = R32(0x8C9794u);  // 005BC625 mov eax, [0x008C9794]
        return Ret(c);  // 005BC62A ret
    }
    W32(0x8C9794u, c.edx);  // 005BC62B mov [0x008C9794], edx
    c.eax = c.edx;  // 005BC631 mov eax, edx
    return Ret(c);  // 005BC633 ret
}

// BroLvl_gela_SetupEvent9WalkDrones (005F0AF0): the texts gela_event9_walk, c_1stInfsic_01, worldmodel_m1, G_TOMP_world, kasspass_walk_drones; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_KASSPASS_530090, EntArrayMap_Index_KASSPASS_52F830, DynArray_Reserve_KASSPASS
void BroLvl_gela_SetupEvent9WalkDrones(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;  // 005F0AF0 sub esp, 0x10
    c.ecx = R32(0x921EBCu);  // 005F0AF3 mov ecx, [0x00921EBC]
    Push(c, c.ebp);  // 005F0AF9 push ebp
    Push(c, c.esi);  // 005F0AFA push esi
    Push(c, c.edi);  // 005F0AFB push edi
    Push(c, 0x808B78u);  // 005F0AFC push 0x808B78
    c.eax = c.esp + 0x10u;  // 005F0B01 lea eax, [esp+0x10]
    c.esi = 0x8B752127u;  // 005F0B05 mov esi, 0x8B752127
    Push(c, c.eax);  // 005F0B0A push eax
    c.ecx = c.ecx + 0x238u;  // 005F0B0B add ecx, 0x238
    W32(c.esp + 0x14u, c.esi);  // 005F0B11 mov [esp+0x14], esi
    CallAt(c, 0x00461120, 0x005F0B1A);  // 005F0B15 call 0x00461120
    c.ecx = c.eax;  // 005F0B1A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005F0B21);  // 005F0B1C call 0x0011DD20
    Push(c, 0x80CFF4u);  // 005F0B21 push 0x80CFF4
    c.ecx = c.esp + 0x10u;  // 005F0B26 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005F0B2A push ecx
    c.ecx = R32(0x921EBCu);  // 005F0B2B mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x1Cu;  // 005F0B31 lea edx, [esp+0x1C]
    c.edi = 0u;  // 005F0B35 xor edi, edi
    Push(c, c.edx);  // 005F0B37 push edx
    c.ecx = c.ecx + 0x814u;  // 005F0B38 add ecx, 0x814
    W32(c.esp + 0x18u, c.edi);  // 005F0B3E mov [esp+0x18], edi
    W32(c.esp + 0x20u, c.esi);  // 005F0B42 mov [esp+0x20], esi
    CallAt(c, 0x004642B0, 0x005F0B4B);  // 005F0B46 call 0x004642B0
    c.ecx = c.eax;  // 005F0B4B mov ecx, eax
    CallAt(c, 0x00461230, 0x005F0B52);  // 005F0B4D call 0x00461230
    c.ecx = c.eax;  // 005F0B52 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005F0B59);  // 005F0B54 call 0x0011DD20
    Push(c, 0x80CFF4u);  // 005F0B59 push 0x80CFF4
    c.eax = c.esp + 0x18u;  // 005F0B5E lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F0B62 push eax
    c.ecx = c.esp + 0x14u;  // 005F0B63 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F0B67 push ecx
    c.ecx = R32(0x921EBCu);  // 005F0B68 mov ecx, [0x00921EBC]
    c.ebp = 0x1u;  // 005F0B6E mov ebp, 0x01
    c.ecx = c.ecx + 0x814u;  // 005F0B73 add ecx, 0x814
    W32(c.esp + 0x20u, c.ebp);  // 005F0B79 mov [esp+0x20], ebp
    W32(c.esp + 0x18u, c.esi);  // 005F0B7D mov [esp+0x18], esi
    CallAt(c, 0x004642B0, 0x005F0B86);  // 005F0B81 call 0x004642B0
    c.ecx = c.eax;  // 005F0B86 mov ecx, eax
    CallAt(c, 0x00461230, 0x005F0B8D);  // 005F0B88 call 0x00461230
    c.ecx = c.eax;  // 005F0B8D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005F0B94);  // 005F0B8F call 0x0011DD20
    c.ecx = R32(0x921EBCu);  // 005F0B94 mov ecx, [0x00921EBC]
    Push(c, 0x7F8584u);  // 005F0B9A push 0x7F8584
    c.edx = c.esp + 0x18u;  // 005F0B9F lea edx, [esp+0x18]
    Push(c, c.edx);  // 005F0BA3 push edx
    c.eax = c.esp + 0x14u;  // 005F0BA4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005F0BA8 push eax
    c.ecx = c.ecx + 0x274u;  // 005F0BA9 add ecx, 0x274
    W32(c.esp + 0x20u, c.edi);  // 005F0BAF mov [esp+0x20], edi
    W32(c.esp + 0x18u, c.esi);  // 005F0BB3 mov [esp+0x18], esi
    CallAt(c, 0x004642B0, 0x005F0BBC);  // 005F0BB7 call 0x004642B0
    c.ecx = c.eax;  // 005F0BBC mov ecx, eax
    CallAt(c, 0x00461230, 0x005F0BC3);  // 005F0BBE call 0x00461230
    c.ecx = c.eax;  // 005F0BC3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005F0BCA);  // 005F0BC5 call 0x0011DD20
    Push(c, 0x7F8574u);  // 005F0BCA push 0x7F8574
    c.ecx = c.esp + 0x18u;  // 005F0BCF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F0BD3 push ecx
    c.ecx = R32(0x921EBCu);  // 005F0BD4 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x14u;  // 005F0BDA lea edx, [esp+0x14]
    Push(c, c.edx);  // 005F0BDE push edx
    c.ecx = c.ecx + 0x274u;  // 005F0BDF add ecx, 0x274
    W32(c.esp + 0x20u, c.ebp);  // 005F0BE5 mov [esp+0x20], ebp
    W32(c.esp + 0x18u, c.esi);  // 005F0BE9 mov [esp+0x18], esi
    CallAt(c, 0x004642B0, 0x005F0BF2);  // 005F0BED call 0x004642B0
    c.ecx = c.eax;  // 005F0BF2 mov ecx, eax
    CallAt(c, 0x00461230, 0x005F0BF9);  // 005F0BF4 call 0x00461230
    c.ecx = c.eax;  // 005F0BF9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005F0C00);  // 005F0BFB call 0x0011DD20
    c.edi = R32(0x921EBCu);  // 005F0C00 mov edi, [0x00921EBC]
    c.eax = c.esp + 0x14u;  // 005F0C06 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005F0C0A push eax
    c.ecx = c.esp + 0x10u;  // 005F0C0B lea ecx, [esp+0x10]
    c.edi = c.edi + 0x7C8u;  // 005F0C0F add edi, 0x7C8
    Push(c, c.ecx);  // 005F0C15 push ecx
    c.ecx = c.edi;  // 005F0C16 mov ecx, edi
    W32(c.esp + 0x1Cu, c.esi);  // 005F0C18 mov [esp+0x1C], esi
    CallAt(c, 0x0045E6D0, 0x005F0C21);  // 005F0C1C call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 005F0C21 mov eax, [esp+0x0C]
    if (c.eax == R32(c.edi + 0x8u)) {  // 005F0C28 jnz 0x005F0C4B
        c.edx = R32(0x922EC0u);  // 005F0C2A mov edx, [0x00922EC0]
        c.eax = c.esp + 0x14u;  // 005F0C30 lea eax, [esp+0x14]
        Push(c, c.eax);  // 005F0C34 push eax
        c.ecx = c.esp + 0x10u;  // 005F0C35 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005F0C39 push ecx
        c.ecx = c.edi;  // 005F0C3A mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 005F0C3C mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.edx);  // 005F0C40 mov [esp+0x20], edx
        CallAt(c, 0x004608A0, 0x005F0C49);  // 005F0C44 call 0x004608A0
        c.eax = R32(c.eax);  // 005F0C49 mov eax, [eax]
    }
    c.edx = R32(0x8C9740u);  // 005F0C4B mov edx, [0x008C9740]
    W32(c.eax + 0xCu, c.edx);  // 005F0C51 mov [eax+0x0C], edx
    Push(c, c.ebx);  // 005F0C54 push ebx
    c.eax = c.esp + 0x18u;  // 005F0C55 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F0C59 push eax
    c.ecx = c.esp + 0x14u;  // 005F0C5A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F0C5E push ecx
    c.ecx = R32(0x921EBCu);  // 005F0C5F mov ecx, [0x00921EBC]
    c.ebx = 0x6E28ADC5u;  // 005F0C65 mov ebx, 0x6E28ADC5
    c.ecx = c.ecx + 0x744u;  // 005F0C6A add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005F0C70 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.esi);  // 005F0C74 mov [esp+0x18], esi
    CallAt(c, 0x00464380, 0x005F0C7D);  // 005F0C78 call 0x00464380
    c.ecx = c.eax;  // 005F0C7D mov ecx, eax
    CallAt(c, 0x004612F0, 0x005F0C84);  // 005F0C7F call 0x004612F0
    c.edi = c.eax;  // 005F0C84 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 005F0C86 mov eax, [edi+0x08]
    if (int32_t(c.eax) == 0) {  // 005F0C8B jnbe 0x005F0C97
        Push(c, 0x4u);  // 005F0C8D push 0x04
        Push(c, c.ebp);  // 005F0C8F push ebp
        c.ecx = c.edi;  // 005F0C90 mov ecx, edi
        CallAt(c, 0x0045D480, 0x005F0C97);  // 005F0C92 call 0x0045D480
    }
    c.edi = R32(c.edi);  // 005F0C97 mov edi, [edi]
    c.edx = R32(0x8C9734u);  // 005F0C99 mov edx, [0x008C9734]
    c.eax = c.esp + 0x18u;  // 005F0C9F lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F0CA3 push eax
    c.ecx = c.esp + 0x14u;  // 005F0CA4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F0CA8 push ecx
    W32(c.edi, c.edx);  // 005F0CA9 mov [edi], edx
    c.ecx = R32(0x921EBCu);  // 005F0CAB mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x744u;  // 005F0CB1 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005F0CB7 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.esi);  // 005F0CBB mov [esp+0x18], esi
    CallAt(c, 0x00464380, 0x005F0CC4);  // 005F0CBF call 0x00464380
    c.ecx = c.eax;  // 005F0CC4 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005F0CCB);  // 005F0CC6 call 0x004612F0
    c.edi = c.eax;  // 005F0CCB mov edi, eax
    if (R32(c.edi + 0x8u) <= c.ebp) {  // 005F0CD0 jnbe 0x005F0CDD
        Push(c, 0x5u);  // 005F0CD2 push 0x05
        Push(c, 0x2u);  // 005F0CD4 push 0x02
        c.ecx = c.edi;  // 005F0CD6 mov ecx, edi
        CallAt(c, 0x0045D480, 0x005F0CDD);  // 005F0CD8 call 0x0045D480
    }
    c.eax = R32(c.edi);  // 005F0CDD mov eax, [edi]
    c.edx = R32(0x8C9728u);  // 005F0CDF mov edx, [0x008C9728]
    c.eax = c.eax + 0x4u;  // 005F0CE5 add eax, 0x04
    W32(c.eax, c.edx);  // 005F0CE8 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 005F0CEA lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F0CEE push eax
    c.ecx = c.esp + 0x14u;  // 005F0CEF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F0CF3 push ecx
    c.ecx = R32(0x921EBCu);  // 005F0CF4 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x744u;  // 005F0CFA add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005F0D00 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.esi);  // 005F0D04 mov [esp+0x18], esi
    CallAt(c, 0x00464380, 0x005F0D0D);  // 005F0D08 call 0x00464380
    c.ecx = c.eax;  // 005F0D0D mov ecx, eax
    CallAt(c, 0x004612F0, 0x005F0D14);  // 005F0D0F call 0x004612F0
    c.edi = c.eax;  // 005F0D14 mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x2u) {  // 005F0D1A jnbe 0x005F0D27
        Push(c, 0x6u);  // 005F0D1C push 0x06
        Push(c, 0x3u);  // 005F0D1E push 0x03
        c.ecx = c.edi;  // 005F0D20 mov ecx, edi
        CallAt(c, 0x0045D480, 0x005F0D27);  // 005F0D22 call 0x0045D480
    }
    c.eax = R32(c.edi);  // 005F0D27 mov eax, [edi]
    c.edx = R32(0x8C971Cu);  // 005F0D29 mov edx, [0x008C971C]
    c.eax = c.eax + 0x8u;  // 005F0D2F add eax, 0x08
    W32(c.eax, c.edx);  // 005F0D32 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 005F0D34 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F0D38 push eax
    c.ecx = c.esp + 0x14u;  // 005F0D39 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F0D3D push ecx
    c.ecx = R32(0x921EBCu);  // 005F0D3E mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x2A8u;  // 005F0D44 add ecx, 0x2A8
    W32(c.esp + 0x20u, c.ebx);  // 005F0D4A mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.esi);  // 005F0D4E mov [esp+0x18], esi
    CallAt(c, 0x00530090, 0x005F0D57);  // 005F0D52 call 0x00530090
    c.ecx = c.eax;  // 005F0D57 mov ecx, eax
    CallAt(c, 0x0052F830, 0x005F0D5E);  // 005F0D59 call 0x0052F830
    c.edi = c.eax;  // 005F0D5E mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 005F0D60 mov eax, [edi+0x08]
    if (int32_t(c.eax) == 0) {  // 005F0D65 jnbe 0x005F0D71
        Push(c, 0x4u);  // 005F0D67 push 0x04
        Push(c, c.ebp);  // 005F0D69 push ebp
        c.ecx = c.edi;  // 005F0D6A mov ecx, edi
        CallAt(c, 0x0052D530, 0x005F0D71);  // 005F0D6C call 0x0052D530
    }
    c.edi = R32(c.edi);  // 005F0D71 mov edi, [edi]
    LoadSS(c, 0, R32(0x83EC84u));  // 005F0D73 movss xmm0, dword ptr [0x0083EC84]
    c.edx = c.esp + 0x18u;  // 005F0D7B lea edx, [esp+0x18]
    W32(c.edi, c.xmm[0].u[0]);  // 005F0D7F movss [edi], xmm0
    c.ecx = R32(0x921EBCu);  // 005F0D83 mov ecx, [0x00921EBC]
    Push(c, c.edx);  // 005F0D89 push edx
    c.eax = c.esp + 0x14u;  // 005F0D8A lea eax, [esp+0x14]
    Push(c, c.eax);  // 005F0D8E push eax
    c.ecx = c.ecx + 0x2A8u;  // 005F0D8F add ecx, 0x2A8
    W32(c.esp + 0x20u, c.ebx);  // 005F0D95 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.esi);  // 005F0D99 mov [esp+0x18], esi
    CallAt(c, 0x00530090, 0x005F0DA2);  // 005F0D9D call 0x00530090
    c.ecx = c.eax;  // 005F0DA2 mov ecx, eax
    CallAt(c, 0x0052F830, 0x005F0DA9);  // 005F0DA4 call 0x0052F830
    c.edi = c.eax;  // 005F0DA9 mov edi, eax
    if (R32(c.edi + 0x8u) <= c.ebp) {  // 005F0DAE jnbe 0x005F0DBB
        Push(c, 0x5u);  // 005F0DB0 push 0x05
        Push(c, 0x2u);  // 005F0DB2 push 0x02
        c.ecx = c.edi;  // 005F0DB4 mov ecx, edi
        CallAt(c, 0x0052D530, 0x005F0DBB);  // 005F0DB6 call 0x0052D530
    }
    c.eax = R32(c.edi);  // 005F0DBB mov eax, [edi]
    LoadSS(c, 0, R32(0x83EC84u));  // 005F0DBD movss xmm0, dword ptr [0x0083EC84]
    c.eax = c.eax + 0x4u;  // 005F0DC5 add eax, 0x04
    c.ecx = c.esp + 0x18u;  // 005F0DC8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F0DCC push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 005F0DCD movss [eax], xmm0
    c.ecx = R32(0x921EBCu);  // 005F0DD1 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x14u;  // 005F0DD7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005F0DDB push edx
    c.ecx = c.ecx + 0x2A8u;  // 005F0DDC add ecx, 0x2A8
    W32(c.esp + 0x20u, c.ebx);  // 005F0DE2 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.esi);  // 005F0DE6 mov [esp+0x18], esi
    CallAt(c, 0x00530090, 0x005F0DEF);  // 005F0DEA call 0x00530090
    c.ecx = c.eax;  // 005F0DEF mov ecx, eax
    CallAt(c, 0x0052F830, 0x005F0DF6);  // 005F0DF1 call 0x0052F830
    c.esi = c.eax;  // 005F0DF6 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 005F0DFC jnbe 0x005F0E09
        Push(c, 0x6u);  // 005F0DFE push 0x06
        Push(c, 0x3u);  // 005F0E00 push 0x03
        c.ecx = c.esi;  // 005F0E02 mov ecx, esi
        CallAt(c, 0x0052D530, 0x005F0E09);  // 005F0E04 call 0x0052D530
    }
    c.eax = R32(c.esi);  // 005F0E09 mov eax, [esi]
    LoadSS(c, 0, R32(0x83EC84u));  // 005F0E0B movss xmm0, dword ptr [0x0083EC84]
    c.eax = c.eax + 0x8u;  // 005F0E13 add eax, 0x08
    W32(c.eax, c.xmm[0].u[0]);  // 005F0E16 movss [eax], xmm0
    c.ecx = R32(0x921EBCu);  // 005F0E1A mov ecx, [0x00921EBC]
    Push(c, 0x7FFA40u);  // 005F0E20 push 0x7FFA40
    c.eax = c.esp + 0x1Cu;  // 005F0E25 lea eax, [esp+0x1C]
    c.esi = 0xE357A126u;  // 005F0E29 mov esi, 0xE357A126
    Push(c, c.eax);  // 005F0E2E push eax
    c.ecx = c.ecx + 0x238u;  // 005F0E2F add ecx, 0x238
    W32(c.esp + 0x20u, c.esi);  // 005F0E35 mov [esp+0x20], esi
    CallAt(c, 0x00461120, 0x005F0E3E);  // 005F0E39 call 0x00461120
    c.ecx = c.eax;  // 005F0E3E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005F0E45);  // 005F0E40 call 0x0011DD20
    Push(c, 0x80CFF4u);  // 005F0E45 push 0x80CFF4
    c.ecx = c.esp + 0x1Cu;  // 005F0E4A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F0E4E push ecx
    c.ecx = R32(0x921EBCu);  // 005F0E4F mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005F0E55 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005F0E59 push edx
    c.ecx = c.ecx + 0x814u;  // 005F0E5A add ecx, 0x814
    W32(c.esp + 0x24u, 0x0u);  // 005F0E60 mov dword ptr [esp+0x24], 0x00
    W32(c.esp + 0x1Cu, c.esi);  // 005F0E68 mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x005F0E71);  // 005F0E6C call 0x004642B0
    c.ecx = c.eax;  // 005F0E71 mov ecx, eax
    CallAt(c, 0x00461230, 0x005F0E78);  // 005F0E73 call 0x00461230
    c.ecx = c.eax;  // 005F0E78 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005F0E7F);  // 005F0E7A call 0x0011DD20
    Push(c, 0x80CFF4u);  // 005F0E7F push 0x80CFF4
    c.eax = c.esp + 0x1Cu;  // 005F0E84 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005F0E88 push eax
    c.ecx = c.esp + 0x18u;  // 005F0E89 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F0E8D push ecx
    c.ecx = R32(0x921EBCu);  // 005F0E8E mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x814u;  // 005F0E94 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebp);  // 005F0E9A mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.esi);  // 005F0E9E mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x005F0EA7);  // 005F0EA2 call 0x004642B0
    c.ecx = c.eax;  // 005F0EA7 mov ecx, eax
    CallAt(c, 0x00461230, 0x005F0EAE);  // 005F0EA9 call 0x00461230
    c.ecx = c.eax;  // 005F0EAE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005F0EB5);  // 005F0EB0 call 0x0011DD20
    c.edi = R32(0x921EBCu);  // 005F0EB5 mov edi, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005F0EBB lea edx, [esp+0x18]
    Push(c, c.edx);  // 005F0EBF push edx
    c.eax = c.esp + 0x14u;  // 005F0EC0 lea eax, [esp+0x14]
    c.edi = c.edi + 0x7C8u;  // 005F0EC4 add edi, 0x7C8
    Push(c, c.eax);  // 005F0ECA push eax
    c.ecx = c.edi;  // 005F0ECB mov ecx, edi
    W32(c.esp + 0x20u, c.esi);  // 005F0ECD mov [esp+0x20], esi
    CallAt(c, 0x0045E6D0, 0x005F0ED6);  // 005F0ED1 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005F0ED6 mov eax, [esp+0x10]
    if (c.eax == R32(c.edi + 0x8u)) {  // 005F0EDD jnz 0x005F0F00
        c.ecx = R32(0x922EC0u);  // 005F0EDF mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 005F0EE5 lea edx, [esp+0x18]
        Push(c, c.edx);  // 005F0EE9 push edx
        c.eax = c.esp + 0x14u;  // 005F0EEA lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 005F0EEE mov [esp+0x20], ecx
        Push(c, c.eax);  // 005F0EF2 push eax
        c.ecx = c.edi;  // 005F0EF3 mov ecx, edi
        W32(c.esp + 0x20u, c.esi);  // 005F0EF5 mov [esp+0x20], esi
        CallAt(c, 0x004608A0, 0x005F0EFE);  // 005F0EF9 call 0x004608A0
        c.eax = R32(c.eax);  // 005F0EFE mov eax, [eax]
    }
    c.ecx = R32(0x8C9740u);  // 005F0F00 mov ecx, [0x008C9740]
    W32(c.eax + 0xCu, c.ecx);  // 005F0F06 mov [eax+0x0C], ecx
    c.ecx = R32(0x921EBCu);  // 005F0F09 mov ecx, [0x00921EBC]
    Push(c, 0x7F8584u);  // 005F0F0F push 0x7F8584
    c.edx = c.esp + 0x1Cu;  // 005F0F14 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005F0F18 push edx
    c.eax = c.esp + 0x18u;  // 005F0F19 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F0F1D push eax
    c.ecx = c.ecx + 0x274u;  // 005F0F1E add ecx, 0x274
    W32(c.esp + 0x24u, 0x0u);  // 005F0F24 mov dword ptr [esp+0x24], 0x00
    W32(c.esp + 0x1Cu, c.esi);  // 005F0F2C mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x005F0F35);  // 005F0F30 call 0x004642B0
    c.ecx = c.eax;  // 005F0F35 mov ecx, eax
    CallAt(c, 0x00461230, 0x005F0F3C);  // 005F0F37 call 0x00461230
    c.ecx = c.eax;  // 005F0F3C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005F0F43);  // 005F0F3E call 0x0011DD20
    Push(c, 0x7F8574u);  // 005F0F43 push 0x7F8574
    c.ecx = c.esp + 0x1Cu;  // 005F0F48 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F0F4C push ecx
    c.ecx = R32(0x921EBCu);  // 005F0F4D mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005F0F53 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005F0F57 push edx
    c.ecx = c.ecx + 0x274u;  // 005F0F58 add ecx, 0x274
    W32(c.esp + 0x24u, c.ebp);  // 005F0F5E mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.esi);  // 005F0F62 mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x005F0F6B);  // 005F0F66 call 0x004642B0
    c.ecx = c.eax;  // 005F0F6B mov ecx, eax
    CallAt(c, 0x00461230, 0x005F0F72);  // 005F0F6D call 0x00461230
    c.ecx = c.eax;  // 005F0F72 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005F0F79);  // 005F0F74 call 0x0011DD20
    c.eax = c.esp + 0x18u;  // 005F0F79 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F0F7D push eax
    c.ecx = c.esp + 0x14u;  // 005F0F7E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F0F82 push ecx
    c.ecx = R32(0x921EBCu);  // 005F0F83 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x744u;  // 005F0F89 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005F0F8F mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.esi);  // 005F0F93 mov [esp+0x18], esi
    CallAt(c, 0x00464380, 0x005F0F9C);  // 005F0F97 call 0x00464380
    c.ecx = c.eax;  // 005F0F9C mov ecx, eax
    CallAt(c, 0x004612F0, 0x005F0FA3);  // 005F0F9E call 0x004612F0
    c.esi = c.eax;  // 005F0FA3 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005F0FA5 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005F0FAA jnbe 0x005F0FB6
        Push(c, 0x4u);  // 005F0FAC push 0x04
        Push(c, c.ebp);  // 005F0FAE push ebp
        c.ecx = c.esi;  // 005F0FAF mov ecx, esi
        CallAt(c, 0x0045D480, 0x005F0FB6);  // 005F0FB1 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005F0FB6 mov esi, [esi]
    c.edx = R32(0x8C9710u);  // 005F0FB8 mov edx, [0x008C9710]
    c.eax = c.esp + 0x18u;  // 005F0FBE lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F0FC2 push eax
    c.ecx = c.esp + 0x14u;  // 005F0FC3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F0FC7 push ecx
    W32(c.esi, c.edx);  // 005F0FC8 mov [esi], edx
    c.ecx = R32(0x921EBCu);  // 005F0FCA mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x2A8u;  // 005F0FD0 add ecx, 0x2A8
    W32(c.esp + 0x20u, c.ebx);  // 005F0FD6 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, 0xE357E126u);  // 005F0FDA mov dword ptr [esp+0x18], 0xE357E126
    CallAt(c, 0x00530090, 0x005F0FE7);  // 005F0FE2 call 0x00530090
    c.ecx = c.eax;  // 005F0FE7 mov ecx, eax
    CallAt(c, 0x0052F830, 0x005F0FEE);  // 005F0FE9 call 0x0052F830
    c.esi = c.eax;  // 005F0FEE mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005F0FF0 mov eax, [esi+0x08]
    ua = c.eax;
    c.ebx = Pop(c);  // 005F0FF5 pop ebx
    if (int32_t(ua) == 0) {  // 005F0FF6 jnbe 0x005F1002
        Push(c, 0x4u);  // 005F0FF8 push 0x04
        Push(c, c.ebp);  // 005F0FFA push ebp
        c.ecx = c.esi;  // 005F0FFB mov ecx, esi
        CallAt(c, 0x0052D530, 0x005F1002);  // 005F0FFD call 0x0052D530
    }
    c.esi = R32(c.esi);  // 005F1002 mov esi, [esi]
    LoadSS(c, 0, R32(0x83EDCCu));  // 005F1004 movss xmm0, dword ptr [0x0083EDCC]
    c.edi = Pop(c);  // 005F100C pop edi
    W32(c.esi, c.xmm[0].u[0]);  // 005F100D movss [esi], xmm0
    c.esi = Pop(c);  // 005F1011 pop esi
    c.ebp = Pop(c);  // 005F1012 pop ebp
    c.esp = c.esp + 0x10u;  // 005F1013 add esp, 0x10
    return Ret(c);  // 005F1016 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005BC0B0) { decomp::LevelScript_gela_AnimHandles_generic_human(ctx); }
DECOMP_FUNC(005F0AF0) { decomp::BroLvl_gela_SetupEvent9WalkDrones(ctx); }
