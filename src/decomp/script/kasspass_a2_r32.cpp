// script / KASSPASS mission section, agent 2 round 32: kasspass level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// LevelScript_kasserine_pass_AnimHandles_generic_human (004EC2B0): no calls: works on its arguments and the words they point to
void LevelScript_kasserine_pass_AnimHandles_generic_human(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.eax <= 0x7D372122u) {  // 004EC2B5 jnbe 0x004EC85A
        if (c.eax != 0x7D372122u) {  // 004EC2BB jz 0x004EC840
            if (c.eax <= 0x3D1EDB7Cu) {  // 004EC2C6 jnbe 0x004EC5AB
                if (c.eax != 0x3D1EDB7Cu) {  // 004EC2CC jz 0x004EC590
                    if (c.eax <= 0x2C8C7DCEu) {  // 004EC2D7 jnbe 0x004EC447
                        if (c.eax != 0x2C8C7DCEu) {  // 004EC2DD jz 0x004EC42C
                            if (c.eax <= 0x1379BE13u) {  // 004EC2E8 jnbe 0x004EC39E
                                if (c.eax != 0x1379BE13u) {  // 004EC2EE jz 0x004EC384
                                    if (c.eax <= 0x75EB9D4u) {  // 004EC2F9 jnbe 0x004EC35E
                                        if (c.eax != 0x75EB9D4u) {  // 004EC2FB jz 0x004EC344
                                            if (c.eax != 0x48AA88u) {  // 004EC302 jz 0x004EC329
                                                if (c.eax != 0x4AE658u) goto loc_004ECD4C;  // 004EC309 jnz 0x004ECD4C
                                                if (c.ecx != 0) {  // 004EC311 jz 0x004EC320
                                                    c.eax = R32(0x8C8528u);  // 004EC313 mov eax, [0x008C8528]
                                                    W32(c.ecx, c.eax);  // 004EC318 mov [ecx], eax
                                                    c.eax = R32(0x8C8528u);  // 004EC31A mov eax, [0x008C8528]
                                                    return Ret(c);  // 004EC31F ret
                                                }
                                                W32(0x8C8528u, c.edx);  // 004EC320 mov [0x008C8528], edx
                                                c.eax = c.edx;  // 004EC326 mov eax, edx
                                                return Ret(c);  // 004EC328 ret
                                            }
                                            if (c.ecx != 0) {  // 004EC32B jz 0x004EC33B
                                                c.edx = R32(0x8C84F8u);  // 004EC32D mov edx, [0x008C84F8]
                                                W32(c.ecx, c.edx);  // 004EC333 mov [ecx], edx
                                                c.eax = R32(0x8C84F8u);  // 004EC335 mov eax, [0x008C84F8]
                                                return Ret(c);  // 004EC33A ret
                                            }
                                            W32(0x8C84F8u, c.edx);  // 004EC33B mov [0x008C84F8], edx
                                            c.eax = c.edx;  // 004EC341 mov eax, edx
                                            return Ret(c);  // 004EC343 ret
                                        }
                                        if (c.ecx != 0) {  // 004EC346 jz 0x004EC355
                                            c.eax = R32(0x8C8618u);  // 004EC348 mov eax, [0x008C8618]
                                            W32(c.ecx, c.eax);  // 004EC34D mov [ecx], eax
                                            c.eax = R32(0x8C8618u);  // 004EC34F mov eax, [0x008C8618]
                                            return Ret(c);  // 004EC354 ret
                                        }
                                        W32(0x8C8618u, c.edx);  // 004EC355 mov [0x008C8618], edx
                                        c.eax = c.edx;  // 004EC35B mov eax, edx
                                        return Ret(c);  // 004EC35D ret
                                    }
                                    if (c.eax != 0x85854E7u) goto loc_004ECD4C;  // 004EC363 jnz 0x004ECD4C
                                    if (c.ecx != 0) {  // 004EC36B jz 0x004EC37B
                                        c.edx = R32(0x8C85A0u);  // 004EC36D mov edx, [0x008C85A0]
                                        W32(c.ecx, c.edx);  // 004EC373 mov [ecx], edx
                                        c.eax = R32(0x8C85A0u);  // 004EC375 mov eax, [0x008C85A0]
                                        return Ret(c);  // 004EC37A ret
                                    }
                                    W32(0x8C85A0u, c.edx);  // 004EC37B mov [0x008C85A0], edx
                                    c.eax = c.edx;  // 004EC381 mov eax, edx
                                    return Ret(c);  // 004EC383 ret
                                }
                                if (c.ecx != 0) {  // 004EC386 jz 0x004EC395
                                    c.eax = R32(0x8C8660u);  // 004EC388 mov eax, [0x008C8660]
                                    W32(c.ecx, c.eax);  // 004EC38D mov [ecx], eax
                                    c.eax = R32(0x8C8660u);  // 004EC38F mov eax, [0x008C8660]
                                    return Ret(c);  // 004EC394 ret
                                }
                                W32(0x8C8660u, c.edx);  // 004EC395 mov [0x008C8660], edx
                                c.eax = c.edx;  // 004EC39B mov eax, edx
                                return Ret(c);  // 004EC39D ret
                            }
                            if (c.eax <= 0x28CD8C53u) {  // 004EC3A3 jnbe 0x004EC407
                                if (c.eax != 0x28CD8C53u) {  // 004EC3A5 jz 0x004EC3EC
                                    ua = c.eax; ub = 0x200B2302u;
                                    c.eax = c.eax - 0x200B2302u;  // 004EC3A7 sub eax, 0x200B2302
                                    if (ua != ub) {  // 004EC3AC jz 0x004EC3D2
                                        ua = c.eax; ub = 0x1Au;
                                        c.eax = c.eax - 0x1Au;  // 004EC3AE sub eax, 0x1A
                                        if (ua != ub) goto loc_004ECD4C;  // 004EC3B1 jnz 0x004ECD4C
                                        if (c.ecx != 0) {  // 004EC3B9 jz 0x004EC3C9
                                            c.edx = R32(0x8C8438u);  // 004EC3BB mov edx, [0x008C8438]
                                            W32(c.ecx, c.edx);  // 004EC3C1 mov [ecx], edx
                                            c.eax = R32(0x8C8438u);  // 004EC3C3 mov eax, [0x008C8438]
                                            return Ret(c);  // 004EC3C8 ret
                                        }
                                        W32(0x8C8438u, c.edx);  // 004EC3C9 mov [0x008C8438], edx
                                        c.eax = c.edx;  // 004EC3CF mov eax, edx
                                        return Ret(c);  // 004EC3D1 ret
                                    }
                                    if (c.ecx != 0) {  // 004EC3D4 jz 0x004EC3E3
                                        c.eax = R32(0x8C8414u);  // 004EC3D6 mov eax, [0x008C8414]
                                        W32(c.ecx, c.eax);  // 004EC3DB mov [ecx], eax
                                        c.eax = R32(0x8C8414u);  // 004EC3DD mov eax, [0x008C8414]
                                        return Ret(c);  // 004EC3E2 ret
                                    }
                                    W32(0x8C8414u, c.edx);  // 004EC3E3 mov [0x008C8414], edx
                                    c.eax = c.edx;  // 004EC3E9 mov eax, edx
                                    return Ret(c);  // 004EC3EB ret
                                }
                                if (c.ecx != 0) {  // 004EC3EE jz 0x004EC3FE
                                    c.edx = R32(0x8C8330u);  // 004EC3F0 mov edx, [0x008C8330]
                                    W32(c.ecx, c.edx);  // 004EC3F6 mov [ecx], edx
                                    c.eax = R32(0x8C8330u);  // 004EC3F8 mov eax, [0x008C8330]
                                    return Ret(c);  // 004EC3FD ret
                                }
                                W32(0x8C8330u, c.edx);  // 004EC3FE mov [0x008C8330], edx
                                c.eax = c.edx;  // 004EC404 mov eax, edx
                                return Ret(c);  // 004EC406 ret
                            }
                            if (c.eax != 0x2C8C05CEu) goto loc_004ECD4C;  // 004EC40C jnz 0x004ECD4C
                            if (c.ecx != 0) {  // 004EC414 jz 0x004EC423
                                c.eax = R32(0x8C8420u);  // 004EC416 mov eax, [0x008C8420]
                                W32(c.ecx, c.eax);  // 004EC41B mov [ecx], eax
                                c.eax = R32(0x8C8420u);  // 004EC41D mov eax, [0x008C8420]
                                return Ret(c);  // 004EC422 ret
                            }
                            W32(0x8C8420u, c.edx);  // 004EC423 mov [0x008C8420], edx
                            c.eax = c.edx;  // 004EC429 mov eax, edx
                            return Ret(c);  // 004EC42B ret
                        }
                        if (c.ecx != 0) {  // 004EC42E jz 0x004EC43E
                            c.edx = R32(0x8C8444u);  // 004EC430 mov edx, [0x008C8444]
                            W32(c.ecx, c.edx);  // 004EC436 mov [ecx], edx
                            c.eax = R32(0x8C8444u);  // 004EC438 mov eax, [0x008C8444]
                            return Ret(c);  // 004EC43D ret
                        }
                        W32(0x8C8444u, c.edx);  // 004EC43E mov [0x008C8444], edx
                        c.eax = c.edx;  // 004EC444 mov eax, edx
                        return Ret(c);  // 004EC446 ret
                    }
                    if (c.eax <= 0x319193D1u) {  // 004EC44C jnbe 0x004EC502
                        if (c.eax != 0x319193D1u) {  // 004EC452 jz 0x004EC4E8
                            if (c.eax <= 0x30BBC092u) {  // 004EC45D jnbe 0x004EC4C2
                                if (c.eax != 0x30BBC092u) {  // 004EC45F jz 0x004EC4A8
                                    if (c.eax != 0x2D288F1Eu) {  // 004EC466 jz 0x004EC48D
                                        if (c.eax != 0x30B80092u) goto loc_004ECD4C;  // 004EC46D jnz 0x004ECD4C
                                        if (c.ecx != 0) {  // 004EC475 jz 0x004EC484
                                            c.eax = R32(0x8C84E0u);  // 004EC477 mov eax, [0x008C84E0]
                                            W32(c.ecx, c.eax);  // 004EC47C mov [ecx], eax
                                            c.eax = R32(0x8C84E0u);  // 004EC47E mov eax, [0x008C84E0]
                                            return Ret(c);  // 004EC483 ret
                                        }
                                        W32(0x8C84E0u, c.edx);  // 004EC484 mov [0x008C84E0], edx
                                        c.eax = c.edx;  // 004EC48A mov eax, edx
                                        return Ret(c);  // 004EC48C ret
                                    }
                                    if (c.ecx != 0) {  // 004EC48F jz 0x004EC49F
                                        c.edx = R32(0x8C85E8u);  // 004EC491 mov edx, [0x008C85E8]
                                        W32(c.ecx, c.edx);  // 004EC497 mov [ecx], edx
                                        c.eax = R32(0x8C85E8u);  // 004EC499 mov eax, [0x008C85E8]
                                        return Ret(c);  // 004EC49E ret
                                    }
                                    W32(0x8C85E8u, c.edx);  // 004EC49F mov [0x008C85E8], edx
                                    c.eax = c.edx;  // 004EC4A5 mov eax, edx
                                    return Ret(c);  // 004EC4A7 ret
                                }
                                if (c.ecx != 0) {  // 004EC4AA jz 0x004EC4B9
                                    c.eax = R32(0x8C8498u);  // 004EC4AC mov eax, [0x008C8498]
                                    W32(c.ecx, c.eax);  // 004EC4B1 mov [ecx], eax
                                    c.eax = R32(0x8C8498u);  // 004EC4B3 mov eax, [0x008C8498]
                                    return Ret(c);  // 004EC4B8 ret
                                }
                                W32(0x8C8498u, c.edx);  // 004EC4B9 mov [0x008C8498], edx
                                c.eax = c.edx;  // 004EC4BF mov eax, edx
                                return Ret(c);  // 004EC4C1 ret
                            }
                            if (c.eax != 0x319193D0u) goto loc_004ECD4C;  // 004EC4C7 jnz 0x004ECD4C
                            if (c.ecx != 0) {  // 004EC4CF jz 0x004EC4DF
                                c.edx = R32(0x8C857Cu);  // 004EC4D1 mov edx, [0x008C857C]
                                W32(c.ecx, c.edx);  // 004EC4D7 mov [ecx], edx
                                c.eax = R32(0x8C857Cu);  // 004EC4D9 mov eax, [0x008C857C]
                                return Ret(c);  // 004EC4DE ret
                            }
                            W32(0x8C857Cu, c.edx);  // 004EC4DF mov [0x008C857C], edx
                            c.eax = c.edx;  // 004EC4E5 mov eax, edx
                            return Ret(c);  // 004EC4E7 ret
                        }
                        if (c.ecx != 0) {  // 004EC4EA jz 0x004EC4F9
                            c.eax = R32(0x8C8570u);  // 004EC4EC mov eax, [0x008C8570]
                            W32(c.ecx, c.eax);  // 004EC4F1 mov [ecx], eax
                            c.eax = R32(0x8C8570u);  // 004EC4F3 mov eax, [0x008C8570]
                            return Ret(c);  // 004EC4F8 ret
                        }
                        W32(0x8C8570u, c.edx);  // 004EC4F9 mov [0x008C8570], edx
                        c.eax = c.edx;  // 004EC4FF mov eax, edx
                        return Ret(c);  // 004EC501 ret
                    }
                    if (c.eax <= 0x319193D7u) {  // 004EC507 jnbe 0x004EC56B
                        if (c.eax != 0x319193D7u) {  // 004EC509 jz 0x004EC550
                            ua = c.eax; ub = 0x319193D4u;
                            c.eax = c.eax - 0x319193D4u;  // 004EC50B sub eax, 0x319193D4
                            if (ua != ub) {  // 004EC510 jz 0x004EC536
                                ua = c.eax; ub = 0x2u;
                                c.eax = c.eax - 0x2u;  // 004EC512 sub eax, 0x02
                                if (ua != ub) goto loc_004ECD4C;  // 004EC515 jnz 0x004ECD4C
                                if (c.ecx != 0) {  // 004EC51D jz 0x004EC52D
                                    c.edx = R32(0x8C8564u);  // 004EC51F mov edx, [0x008C8564]
                                    W32(c.ecx, c.edx);  // 004EC525 mov [ecx], edx
                                    c.eax = R32(0x8C8564u);  // 004EC527 mov eax, [0x008C8564]
                                    return Ret(c);  // 004EC52C ret
                                }
                                W32(0x8C8564u, c.edx);  // 004EC52D mov [0x008C8564], edx
                                c.eax = c.edx;  // 004EC533 mov eax, edx
                                return Ret(c);  // 004EC535 ret
                            }
                            if (c.ecx != 0) {  // 004EC538 jz 0x004EC547
                                c.eax = R32(0x8C854Cu);  // 004EC53A mov eax, [0x008C854C]
                                W32(c.ecx, c.eax);  // 004EC53F mov [ecx], eax
                                c.eax = R32(0x8C854Cu);  // 004EC541 mov eax, [0x008C854C]
                                return Ret(c);  // 004EC546 ret
                            }
                            W32(0x8C854Cu, c.edx);  // 004EC547 mov [0x008C854C], edx
                            c.eax = c.edx;  // 004EC54D mov eax, edx
                            return Ret(c);  // 004EC54F ret
                        }
                        if (c.ecx != 0) {  // 004EC552 jz 0x004EC562
                            c.edx = R32(0x8C8558u);  // 004EC554 mov edx, [0x008C8558]
                            W32(c.ecx, c.edx);  // 004EC55A mov [ecx], edx
                            c.eax = R32(0x8C8558u);  // 004EC55C mov eax, [0x008C8558]
                            return Ret(c);  // 004EC561 ret
                        }
                        W32(0x8C8558u, c.edx);  // 004EC562 mov [0x008C8558], edx
                        c.eax = c.edx;  // 004EC568 mov eax, edx
                        return Ret(c);  // 004EC56A ret
                    }
                    if (c.eax != 0x32E8067Fu) goto loc_004ECD4C;  // 004EC570 jnz 0x004ECD4C
                    if (c.ecx != 0) {  // 004EC578 jz 0x004EC587
                        c.eax = R32(0x8C83C0u);  // 004EC57A mov eax, [0x008C83C0]
                        W32(c.ecx, c.eax);  // 004EC57F mov [ecx], eax
                        c.eax = R32(0x8C83C0u);  // 004EC581 mov eax, [0x008C83C0]
                        return Ret(c);  // 004EC586 ret
                    }
                    W32(0x8C83C0u, c.edx);  // 004EC587 mov [0x008C83C0], edx
                    c.eax = c.edx;  // 004EC58D mov eax, edx
                    return Ret(c);  // 004EC58F ret
                }
                if (c.ecx != 0) {  // 004EC592 jz 0x004EC5A2
                    c.edx = R32(0x8C8600u);  // 004EC594 mov edx, [0x008C8600]
                    W32(c.ecx, c.edx);  // 004EC59A mov [ecx], edx
                    c.eax = R32(0x8C8600u);  // 004EC59C mov eax, [0x008C8600]
                    return Ret(c);  // 004EC5A1 ret
                }
                W32(0x8C8600u, c.edx);  // 004EC5A2 mov [0x008C8600], edx
                c.eax = c.edx;  // 004EC5A8 mov eax, edx
                return Ret(c);  // 004EC5AA ret
            }
            if (c.eax <= 0x5D7BF155u) {  // 004EC5B0 jnbe 0x004EC720
                if (c.eax != 0x5D7BF155u) {  // 004EC5B6 jz 0x004EC705
                    if (c.eax <= 0x4988C2CBu) {  // 004EC5C1 jnbe 0x004EC677
                        if (c.eax != 0x4988C2CBu) {  // 004EC5C7 jz 0x004EC65D
                            if (c.eax <= 0x41E8F71Au) {  // 004EC5D2 jnbe 0x004EC637
                                if (c.eax != 0x41E8F71Au) {  // 004EC5D4 jz 0x004EC61D
                                    if (c.eax != 0x3DE8067Fu) {  // 004EC5DB jz 0x004EC602
                                        if (c.eax != 0x41E71B1Au) goto loc_004ECD4C;  // 004EC5E2 jnz 0x004ECD4C
                                        if (c.ecx != 0) {  // 004EC5EA jz 0x004EC5F9
                                            c.eax = R32(0x8C85F4u);  // 004EC5EC mov eax, [0x008C85F4]
                                            W32(c.ecx, c.eax);  // 004EC5F1 mov [ecx], eax
                                            c.eax = R32(0x8C85F4u);  // 004EC5F3 mov eax, [0x008C85F4]
                                            return Ret(c);  // 004EC5F8 ret
                                        }
                                        W32(0x8C85F4u, c.edx);  // 004EC5F9 mov [0x008C85F4], edx
                                        c.eax = c.edx;  // 004EC5FF mov eax, edx
                                        return Ret(c);  // 004EC601 ret
                                    }
                                    if (c.ecx != 0) {  // 004EC604 jz 0x004EC614
                                        c.edx = R32(0x8C8378u);  // 004EC606 mov edx, [0x008C8378]
                                        W32(c.ecx, c.edx);  // 004EC60C mov [ecx], edx
                                        c.eax = R32(0x8C8378u);  // 004EC60E mov eax, [0x008C8378]
                                        return Ret(c);  // 004EC613 ret
                                    }
                                    W32(0x8C8378u, c.edx);  // 004EC614 mov [0x008C8378], edx
                                    c.eax = c.edx;  // 004EC61A mov eax, edx
                                    return Ret(c);  // 004EC61C ret
                                }
                                if (c.ecx != 0) {  // 004EC61F jz 0x004EC62E
                                    c.eax = R32(0x8C860Cu);  // 004EC621 mov eax, [0x008C860C]
                                    W32(c.ecx, c.eax);  // 004EC626 mov [ecx], eax
                                    c.eax = R32(0x8C860Cu);  // 004EC628 mov eax, [0x008C860C]
                                    return Ret(c);  // 004EC62D ret
                                }
                                W32(0x8C860Cu, c.edx);  // 004EC62E mov [0x008C860C], edx
                                c.eax = c.edx;  // 004EC634 mov eax, edx
                                return Ret(c);  // 004EC636 ret
                            }
                            if (c.eax != 0x42E56607u) goto loc_004ECD4C;  // 004EC63C jnz 0x004ECD4C
                            if (c.ecx != 0) {  // 004EC644 jz 0x004EC654
                                c.edx = R32(0x8C8480u);  // 004EC646 mov edx, [0x008C8480]
                                W32(c.ecx, c.edx);  // 004EC64C mov [ecx], edx
                                c.eax = R32(0x8C8480u);  // 004EC64E mov eax, [0x008C8480]
                                return Ret(c);  // 004EC653 ret
                            }
                            W32(0x8C8480u, c.edx);  // 004EC654 mov [0x008C8480], edx
                            c.eax = c.edx;  // 004EC65A mov eax, edx
                            return Ret(c);  // 004EC65C ret
                        }
                        if (c.ecx != 0) {  // 004EC65F jz 0x004EC66E
                            c.eax = R32(0x8C8534u);  // 004EC661 mov eax, [0x008C8534]
                            W32(c.ecx, c.eax);  // 004EC666 mov [ecx], eax
                            c.eax = R32(0x8C8534u);  // 004EC668 mov eax, [0x008C8534]
                            return Ret(c);  // 004EC66D ret
                        }
                        W32(0x8C8534u, c.edx);  // 004EC66E mov [0x008C8534], edx
                        c.eax = c.edx;  // 004EC674 mov eax, edx
                        return Ret(c);  // 004EC676 ret
                    }
                    if (c.eax <= 0x4D2FE662u) {  // 004EC67C jnbe 0x004EC6E0
                        if (c.eax != 0x4D2FE662u) {  // 004EC67E jz 0x004EC6C5
                            ua = c.eax; ub = 0x4B381804u;
                            c.eax = c.eax - 0x4B381804u;  // 004EC680 sub eax, 0x4B381804
                            if (ua != ub) {  // 004EC685 jz 0x004EC6AB
                                ua = c.eax; ub = 0x3u;
                                c.eax = c.eax - 0x3u;  // 004EC687 sub eax, 0x03
                                if (ua != ub) goto loc_004ECD4C;  // 004EC68A jnz 0x004ECD4C
                                if (c.ecx != 0) {  // 004EC692 jz 0x004EC6A2
                                    c.edx = R32(0x8C8654u);  // 004EC694 mov edx, [0x008C8654]
                                    W32(c.ecx, c.edx);  // 004EC69A mov [ecx], edx
                                    c.eax = R32(0x8C8654u);  // 004EC69C mov eax, [0x008C8654]
                                    return Ret(c);  // 004EC6A1 ret
                                }
                                W32(0x8C8654u, c.edx);  // 004EC6A2 mov [0x008C8654], edx
                                c.eax = c.edx;  // 004EC6A8 mov eax, edx
                                return Ret(c);  // 004EC6AA ret
                            }
                            if (c.ecx != 0) {  // 004EC6AD jz 0x004EC6BC
                                c.eax = R32(0x8C8648u);  // 004EC6AF mov eax, [0x008C8648]
                                W32(c.ecx, c.eax);  // 004EC6B4 mov [ecx], eax
                                c.eax = R32(0x8C8648u);  // 004EC6B6 mov eax, [0x008C8648]
                                return Ret(c);  // 004EC6BB ret
                            }
                            W32(0x8C8648u, c.edx);  // 004EC6BC mov [0x008C8648], edx
                            c.eax = c.edx;  // 004EC6C2 mov eax, edx
                            return Ret(c);  // 004EC6C4 ret
                        }
                        if (c.ecx != 0) {  // 004EC6C7 jz 0x004EC6D7
                            c.edx = R32(0x8C85DCu);  // 004EC6C9 mov edx, [0x008C85DC]
                            W32(c.ecx, c.edx);  // 004EC6CF mov [ecx], edx
                            c.eax = R32(0x8C85DCu);  // 004EC6D1 mov eax, [0x008C85DC]
                            return Ret(c);  // 004EC6D6 ret
                        }
                        W32(0x8C85DCu, c.edx);  // 004EC6D7 mov [0x008C85DC], edx
                        c.eax = c.edx;  // 004EC6DD mov eax, edx
                        return Ret(c);  // 004EC6DF ret
                    }
                    if (c.eax != 0x5D00D4F2u) goto loc_004ECD4C;  // 004EC6E5 jnz 0x004ECD4C
                    if (c.ecx != 0) {  // 004EC6ED jz 0x004EC6FC
                        c.eax = R32(0x8C83CCu);  // 004EC6EF mov eax, [0x008C83CC]
                        W32(c.ecx, c.eax);  // 004EC6F4 mov [ecx], eax
                        c.eax = R32(0x8C83CCu);  // 004EC6F6 mov eax, [0x008C83CC]
                        return Ret(c);  // 004EC6FB ret
                    }
                    W32(0x8C83CCu, c.edx);  // 004EC6FC mov [0x008C83CC], edx
                    c.eax = c.edx;  // 004EC702 mov eax, edx
                    return Ret(c);  // 004EC704 ret
                }
                if (c.ecx != 0) {  // 004EC707 jz 0x004EC717
                    c.edx = R32(0x8C8348u);  // 004EC709 mov edx, [0x008C8348]
                    W32(c.ecx, c.edx);  // 004EC70F mov [ecx], edx
                    c.eax = R32(0x8C8348u);  // 004EC711 mov eax, [0x008C8348]
                    return Ret(c);  // 004EC716 ret
                }
                W32(0x8C8348u, c.edx);  // 004EC717 mov [0x008C8348], edx
                c.eax = c.edx;  // 004EC71D mov eax, edx
                return Ret(c);  // 004EC71F ret
            }
            if (c.eax <= 0x66022406u) {  // 004EC725 jnbe 0x004EC7DB
                if (c.eax != 0x66022406u) {  // 004EC72B jz 0x004EC7C1
                    if (c.eax <= 0x634D660Cu) {  // 004EC736 jnbe 0x004EC79B
                        if (c.eax != 0x634D660Cu) {  // 004EC738 jz 0x004EC781
                            if (c.eax != 0x60D11A2Eu) {  // 004EC73F jz 0x004EC766
                                if (c.eax != 0x6342660Cu) goto loc_004ECD4C;  // 004EC746 jnz 0x004ECD4C
                                if (c.ecx != 0) {  // 004EC74E jz 0x004EC75D
                                    c.eax = R32(0x8C8510u);  // 004EC750 mov eax, [0x008C8510]
                                    W32(c.ecx, c.eax);  // 004EC755 mov [ecx], eax
                                    c.eax = R32(0x8C8510u);  // 004EC757 mov eax, [0x008C8510]
                                    return Ret(c);  // 004EC75C ret
                                }
                                W32(0x8C8510u, c.edx);  // 004EC75D mov [0x008C8510], edx
                                c.eax = c.edx;  // 004EC763 mov eax, edx
                                return Ret(c);  // 004EC765 ret
                            }
                            if (c.ecx != 0) {  // 004EC768 jz 0x004EC778
                                c.edx = R32(0x8C830Cu);  // 004EC76A mov edx, [0x008C830C]
                                W32(c.ecx, c.edx);  // 004EC770 mov [ecx], edx
                                c.eax = R32(0x8C830Cu);  // 004EC772 mov eax, [0x008C830C]
                                return Ret(c);  // 004EC777 ret
                            }
                            W32(0x8C830Cu, c.edx);  // 004EC778 mov [0x008C830C], edx
                            c.eax = c.edx;  // 004EC77E mov eax, edx
                            return Ret(c);  // 004EC780 ret
                        }
                        if (c.ecx != 0) {  // 004EC783 jz 0x004EC792
                            c.eax = R32(0x8C84C8u);  // 004EC785 mov eax, [0x008C84C8]
                            W32(c.ecx, c.eax);  // 004EC78A mov [ecx], eax
                            c.eax = R32(0x8C84C8u);  // 004EC78C mov eax, [0x008C84C8]
                            return Ret(c);  // 004EC791 ret
                        }
                        W32(0x8C84C8u, c.edx);  // 004EC792 mov [0x008C84C8], edx
                        c.eax = c.edx;  // 004EC798 mov eax, edx
                        return Ret(c);  // 004EC79A ret
                    }
                    if (c.eax != 0x66022405u) goto loc_004ECD4C;  // 004EC7A0 jnz 0x004ECD4C
                    if (c.ecx != 0) {  // 004EC7A8 jz 0x004EC7B8
                        c.edx = R32(0x8C83F0u);  // 004EC7AA mov edx, [0x008C83F0]
                        W32(c.ecx, c.edx);  // 004EC7B0 mov [ecx], edx
                        c.eax = R32(0x8C83F0u);  // 004EC7B2 mov eax, [0x008C83F0]
                        return Ret(c);  // 004EC7B7 ret
                    }
                    W32(0x8C83F0u, c.edx);  // 004EC7B8 mov [0x008C83F0], edx
                    c.eax = c.edx;  // 004EC7BE mov eax, edx
                    return Ret(c);  // 004EC7C0 ret
                }
                if (c.ecx != 0) {  // 004EC7C3 jz 0x004EC7D2
                    c.eax = R32(0x8C83FCu);  // 004EC7C5 mov eax, [0x008C83FC]
                    W32(c.ecx, c.eax);  // 004EC7CA mov [ecx], eax
                    c.eax = R32(0x8C83FCu);  // 004EC7CC mov eax, [0x008C83FC]
                    return Ret(c);  // 004EC7D1 ret
                }
                W32(0x8C83FCu, c.edx);  // 004EC7D2 mov [0x008C83FC], edx
                c.eax = c.edx;  // 004EC7D8 mov eax, edx
                return Ret(c);  // 004EC7DA ret
            }
            ua = c.eax; ub = 0x671D0A98u;
            c.eax = c.eax - 0x671D0A98u;  // 004EC7DB sub eax, 0x671D0A98
            if (ua != ub) {  // 004EC7E0 jz 0x004EC825
                c.eax = c.eax - 1u;  // 004EC7E2 dec eax
                if (c.eax != 0) {  // 004EC7E3 jz 0x004EC80B
                    ua = c.eax; ub = 0xBF9CEFEu;
                    c.eax = c.eax - 0xBF9CEFEu;  // 004EC7E5 sub eax, 0xBF9CEFE
                    if (ua != ub) goto loc_004ECD4C;  // 004EC7EA jnz 0x004ECD4C
                    if (c.ecx != 0) {  // 004EC7F2 jz 0x004EC802
                        c.edx = R32(0x8C8540u);  // 004EC7F4 mov edx, [0x008C8540]
                        W32(c.ecx, c.edx);  // 004EC7FA mov [ecx], edx
                        c.eax = R32(0x8C8540u);  // 004EC7FC mov eax, [0x008C8540]
                        return Ret(c);  // 004EC801 ret
                    }
                    W32(0x8C8540u, c.edx);  // 004EC802 mov [0x008C8540], edx
                    c.eax = c.edx;  // 004EC808 mov eax, edx
                    return Ret(c);  // 004EC80A ret
                }
                if (c.ecx != 0) {  // 004EC80D jz 0x004EC81C
                    c.eax = R32(0x8C8324u);  // 004EC80F mov eax, [0x008C8324]
                    W32(c.ecx, c.eax);  // 004EC814 mov [ecx], eax
                    c.eax = R32(0x8C8324u);  // 004EC816 mov eax, [0x008C8324]
                    return Ret(c);  // 004EC81B ret
                }
                W32(0x8C8324u, c.edx);  // 004EC81C mov [0x008C8324], edx
                c.eax = c.edx;  // 004EC822 mov eax, edx
                return Ret(c);  // 004EC824 ret
            }
            if (c.ecx != 0) {  // 004EC827 jz 0x004EC837
                c.edx = R32(0x8C8318u);  // 004EC829 mov edx, [0x008C8318]
                W32(c.ecx, c.edx);  // 004EC82F mov [ecx], edx
                c.eax = R32(0x8C8318u);  // 004EC831 mov eax, [0x008C8318]
                return Ret(c);  // 004EC836 ret
            }
            W32(0x8C8318u, c.edx);  // 004EC837 mov [0x008C8318], edx
            c.eax = c.edx;  // 004EC83D mov eax, edx
            return Ret(c);  // 004EC83F ret
        }
        if (c.ecx != 0) {  // 004EC842 jz 0x004EC851
            c.eax = R32(0x8C83A8u);  // 004EC844 mov eax, [0x008C83A8]
            W32(c.ecx, c.eax);  // 004EC849 mov [ecx], eax
            c.eax = R32(0x8C83A8u);  // 004EC84B mov eax, [0x008C83A8]
            return Ret(c);  // 004EC850 ret
        }
        W32(0x8C83A8u, c.edx);  // 004EC851 mov [0x008C83A8], edx
        c.eax = c.edx;  // 004EC857 mov eax, edx
        return Ret(c);  // 004EC859 ret
    }
    if (c.eax > 0x9D24AFBAu) goto loc_004ECB09;  // 004EC85F jnbe 0x004ECB09
    if (c.eax == 0x9D24AFBAu) goto loc_004ECAEE;  // 004EC865 jz 0x004ECAEE
    if (c.eax <= 0x94CFE0DBu) {  // 004EC870 jnbe 0x004EC9E2
        if (c.eax != 0x94CFE0DBu) {  // 004EC876 jz 0x004EC9C8
            if (c.eax <= 0x8D4B27E5u) {  // 004EC881 jnbe 0x004EC938
                if (c.eax != 0x8D4B27E5u) {  // 004EC887 jz 0x004EC91D
                    if (c.eax <= 0x83EA3EB4u) {  // 004EC892 jnbe 0x004EC8F8
                        if (c.eax != 0x83EA3EB4u) {  // 004EC894 jz 0x004EC8DD
                            if (c.eax != 0x7D37213Cu) {  // 004EC89B jz 0x004EC8C3
                                if (c.eax != 0x83E77EC1u) goto loc_004ECD4C;  // 004EC8A2 jnz 0x004ECD4C
                                if (c.ecx != 0) {  // 004EC8AA jz 0x004EC8BA
                                    c.edx = R32(0x8C833Cu);  // 004EC8AC mov edx, [0x008C833C]
                                    W32(c.ecx, c.edx);  // 004EC8B2 mov [ecx], edx
                                    c.eax = R32(0x8C833Cu);  // 004EC8B4 mov eax, [0x008C833C]
                                    return Ret(c);  // 004EC8B9 ret
                                }
                                W32(0x8C833Cu, c.edx);  // 004EC8BA mov [0x008C833C], edx
                                c.eax = c.edx;  // 004EC8C0 mov eax, edx
                                return Ret(c);  // 004EC8C2 ret
                            }
                            if (c.ecx != 0) {  // 004EC8C5 jz 0x004EC8D4
                                c.eax = R32(0x8C8360u);  // 004EC8C7 mov eax, [0x008C8360]
                                W32(c.ecx, c.eax);  // 004EC8CC mov [ecx], eax
                                c.eax = R32(0x8C8360u);  // 004EC8CE mov eax, [0x008C8360]
                                return Ret(c);  // 004EC8D3 ret
                            }
                            W32(0x8C8360u, c.edx);  // 004EC8D4 mov [0x008C8360], edx
                            c.eax = c.edx;  // 004EC8DA mov eax, edx
                            return Ret(c);  // 004EC8DC ret
                        }
                        if (c.ecx != 0) {  // 004EC8DF jz 0x004EC8EF
                            c.edx = R32(0x8C8354u);  // 004EC8E1 mov edx, [0x008C8354]
                            W32(c.ecx, c.edx);  // 004EC8E7 mov [ecx], edx
                            c.eax = R32(0x8C8354u);  // 004EC8E9 mov eax, [0x008C8354]
                            return Ret(c);  // 004EC8EE ret
                        }
                        W32(0x8C8354u, c.edx);  // 004EC8EF mov [0x008C8354], edx
                        c.eax = c.edx;  // 004EC8F5 mov eax, edx
                        return Ret(c);  // 004EC8F7 ret
                    }
                    if (c.eax != 0x893B9947u) goto loc_004ECD4C;  // 004EC8FD jnz 0x004ECD4C
                    if (c.ecx != 0) {  // 004EC905 jz 0x004EC914
                        c.eax = R32(0x8C8300u);  // 004EC907 mov eax, [0x008C8300]
                        W32(c.ecx, c.eax);  // 004EC90C mov [ecx], eax
                        c.eax = R32(0x8C8300u);  // 004EC90E mov eax, [0x008C8300]
                        return Ret(c);  // 004EC913 ret
                    }
                    W32(0x8C8300u, c.edx);  // 004EC914 mov [0x008C8300], edx
                    c.eax = c.edx;  // 004EC91A mov eax, edx
                    return Ret(c);  // 004EC91C ret
                }
                if (c.ecx != 0) {  // 004EC91F jz 0x004EC92F
                    c.edx = R32(0x8C8630u);  // 004EC921 mov edx, [0x008C8630]
                    W32(c.ecx, c.edx);  // 004EC927 mov [ecx], edx
                    c.eax = R32(0x8C8630u);  // 004EC929 mov eax, [0x008C8630]
                    return Ret(c);  // 004EC92E ret
                }
                W32(0x8C8630u, c.edx);  // 004EC92F mov [0x008C8630], edx
                c.eax = c.edx;  // 004EC935 mov eax, edx
                return Ret(c);  // 004EC937 ret
            }
            if (c.eax <= 0x9180A2D1u) {  // 004EC93D jnbe 0x004EC9A2
                if (c.eax != 0x9180A2D1u) {  // 004EC93F jz 0x004EC988
                    if (c.eax != 0x90908C4Fu) {  // 004EC946 jz 0x004EC96D
                        if (c.eax != 0x909F8C4Fu) goto loc_004ECD4C;  // 004EC94D jnz 0x004ECD4C
                        if (c.ecx != 0) {  // 004EC955 jz 0x004EC964
                            c.eax = R32(0x8C839Cu);  // 004EC957 mov eax, [0x008C839C]
                            W32(c.ecx, c.eax);  // 004EC95C mov [ecx], eax
                            c.eax = R32(0x8C839Cu);  // 004EC95E mov eax, [0x008C839C]
                            return Ret(c);  // 004EC963 ret
                        }
                        W32(0x8C839Cu, c.edx);  // 004EC964 mov [0x008C839C], edx
                        c.eax = c.edx;  // 004EC96A mov eax, edx
                        return Ret(c);  // 004EC96C ret
                    }
                    if (c.ecx != 0) {  // 004EC96F jz 0x004EC97F
                        c.edx = R32(0x8C83E4u);  // 004EC971 mov edx, [0x008C83E4]
                        W32(c.ecx, c.edx);  // 004EC977 mov [ecx], edx
                        c.eax = R32(0x8C83E4u);  // 004EC979 mov eax, [0x008C83E4]
                        return Ret(c);  // 004EC97E ret
                    }
                    W32(0x8C83E4u, c.edx);  // 004EC97F mov [0x008C83E4], edx
                    c.eax = c.edx;  // 004EC985 mov eax, edx
                    return Ret(c);  // 004EC987 ret
                }
                if (c.ecx != 0) {  // 004EC98A jz 0x004EC999
                    c.eax = R32(0x8C842Cu);  // 004EC98C mov eax, [0x008C842C]
                    W32(c.ecx, c.eax);  // 004EC991 mov [ecx], eax
                    c.eax = R32(0x8C842Cu);  // 004EC993 mov eax, [0x008C842C]
                    return Ret(c);  // 004EC998 ret
                }
                W32(0x8C842Cu, c.edx);  // 004EC999 mov [0x008C842C], edx
                c.eax = c.edx;  // 004EC99F mov eax, edx
                return Ret(c);  // 004EC9A1 ret
            }
            if (c.eax != 0x918FA2D1u) goto loc_004ECD4C;  // 004EC9A7 jnz 0x004ECD4C
            if (c.ecx != 0) {  // 004EC9AF jz 0x004EC9BF
                c.edx = R32(0x8C8450u);  // 004EC9B1 mov edx, [0x008C8450]
                W32(c.ecx, c.edx);  // 004EC9B7 mov [ecx], edx
                c.eax = R32(0x8C8450u);  // 004EC9B9 mov eax, [0x008C8450]
                return Ret(c);  // 004EC9BE ret
            }
            W32(0x8C8450u, c.edx);  // 004EC9BF mov [0x008C8450], edx
            c.eax = c.edx;  // 004EC9C5 mov eax, edx
            return Ret(c);  // 004EC9C7 ret
        }
        if (c.ecx != 0) {  // 004EC9CA jz 0x004EC9D9
            c.eax = R32(0x8C8474u);  // 004EC9CC mov eax, [0x008C8474]
            W32(c.ecx, c.eax);  // 004EC9D1 mov [ecx], eax
            c.eax = R32(0x8C8474u);  // 004EC9D3 mov eax, [0x008C8474]
            return Ret(c);  // 004EC9D8 ret
        }
        W32(0x8C8474u, c.edx);  // 004EC9D9 mov [0x008C8474], edx
        c.eax = c.edx;  // 004EC9DF mov eax, edx
        return Ret(c);  // 004EC9E1 ret
    }
    if (c.eax > 0x9605308Du) goto loc_004ECAA7;  // 004EC9E7 jnbe 0x004ECAA7
    if (c.eax == 0x9605308Du) goto loc_004ECA8D;  // 004EC9ED jz 0x004ECA8D
    c.eax = c.eax + 0x69FACF80u;  // 004EC9F3 add eax, 0x69FACF80
    if (c.eax > 0x7u) goto loc_004ECD4C;  // 004EC9FB jnbe 0x004ECD4C
    switch (R32(c.eax * 4 + 0x4ECDA0u)) {  // 004ECA01 jmp [eax*4+0x4ECDA0]
    case 0x4ECA3Du: goto loc_004ECA3D;
    case 0x4ECD4Cu: goto loc_004ECD4C;
    case 0x4ECA72u: goto loc_004ECA72;
    case 0x4ECA58u: goto loc_004ECA58;
    case 0x4ECA08u: goto loc_004ECA08;
    case 0x4ECA23u: goto loc_004ECA23;
    default: return Jump(c, R32(c.eax * 4 + 0x4ECDA0u));
    }
loc_004ECA08:
    if (c.ecx != 0) {  // 004ECA0A jz 0x004ECA1A
        c.edx = R32(0x8C8588u);  // 004ECA0C mov edx, [0x008C8588]
        W32(c.ecx, c.edx);  // 004ECA12 mov [ecx], edx
        c.eax = R32(0x8C8588u);  // 004ECA14 mov eax, [0x008C8588]
        return Ret(c);  // 004ECA19 ret
    }
    W32(0x8C8588u, c.edx);  // 004ECA1A mov [0x008C8588], edx
    c.eax = c.edx;  // 004ECA20 mov eax, edx
    return Ret(c);  // 004ECA22 ret
loc_004ECA23:
    if (c.ecx != 0) {  // 004ECA25 jz 0x004ECA34
        c.eax = R32(0x8C8594u);  // 004ECA27 mov eax, [0x008C8594]
        W32(c.ecx, c.eax);  // 004ECA2C mov [ecx], eax
        c.eax = R32(0x8C8594u);  // 004ECA2E mov eax, [0x008C8594]
        return Ret(c);  // 004ECA33 ret
    }
    W32(0x8C8594u, c.edx);  // 004ECA34 mov [0x008C8594], edx
    c.eax = c.edx;  // 004ECA3A mov eax, edx
    return Ret(c);  // 004ECA3C ret
loc_004ECA3D:
    if (c.ecx != 0) {  // 004ECA3F jz 0x004ECA4F
        c.edx = R32(0x8C85ACu);  // 004ECA41 mov edx, [0x008C85AC]
        W32(c.ecx, c.edx);  // 004ECA47 mov [ecx], edx
        c.eax = R32(0x8C85ACu);  // 004ECA49 mov eax, [0x008C85AC]
        return Ret(c);  // 004ECA4E ret
    }
    W32(0x8C85ACu, c.edx);  // 004ECA4F mov [0x008C85AC], edx
    c.eax = c.edx;  // 004ECA55 mov eax, edx
    return Ret(c);  // 004ECA57 ret
loc_004ECA58:
    if (c.ecx != 0) {  // 004ECA5A jz 0x004ECA69
        c.eax = R32(0x8C85B8u);  // 004ECA5C mov eax, [0x008C85B8]
        W32(c.ecx, c.eax);  // 004ECA61 mov [ecx], eax
        c.eax = R32(0x8C85B8u);  // 004ECA63 mov eax, [0x008C85B8]
        return Ret(c);  // 004ECA68 ret
    }
    W32(0x8C85B8u, c.edx);  // 004ECA69 mov [0x008C85B8], edx
    c.eax = c.edx;  // 004ECA6F mov eax, edx
    return Ret(c);  // 004ECA71 ret
loc_004ECA72:
    if (c.ecx != 0) {  // 004ECA74 jz 0x004ECA84
        c.edx = R32(0x8C85C4u);  // 004ECA76 mov edx, [0x008C85C4]
        W32(c.ecx, c.edx);  // 004ECA7C mov [ecx], edx
        c.eax = R32(0x8C85C4u);  // 004ECA7E mov eax, [0x008C85C4]
        return Ret(c);  // 004ECA83 ret
    }
    W32(0x8C85C4u, c.edx);  // 004ECA84 mov [0x008C85C4], edx
    c.eax = c.edx;  // 004ECA8A mov eax, edx
    return Ret(c);  // 004ECA8C ret
loc_004ECA8D:
    if (c.ecx != 0) {  // 004ECA8F jz 0x004ECA9E
        c.eax = R32(0x8C85D0u);  // 004ECA91 mov eax, [0x008C85D0]
        W32(c.ecx, c.eax);  // 004ECA96 mov [ecx], eax
        c.eax = R32(0x8C85D0u);  // 004ECA98 mov eax, [0x008C85D0]
        return Ret(c);  // 004ECA9D ret
    }
    W32(0x8C85D0u, c.edx);  // 004ECA9E mov [0x008C85D0], edx
    c.eax = c.edx;  // 004ECAA4 mov eax, edx
    return Ret(c);  // 004ECAA6 ret
loc_004ECAA7:
    if (c.eax != 0x971CAFF7u) {  // 004ECAAC jz 0x004ECAD4
        if (c.eax != 0x9C25A0BEu) goto loc_004ECD4C;  // 004ECAB3 jnz 0x004ECD4C
        if (c.ecx != 0) {  // 004ECABB jz 0x004ECACB
            c.edx = R32(0x8C8468u);  // 004ECABD mov edx, [0x008C8468]
            W32(c.ecx, c.edx);  // 004ECAC3 mov [ecx], edx
            c.eax = R32(0x8C8468u);  // 004ECAC5 mov eax, [0x008C8468]
            return Ret(c);  // 004ECACA ret
        }
        W32(0x8C8468u, c.edx);  // 004ECACB mov [0x008C8468], edx
        c.eax = c.edx;  // 004ECAD1 mov eax, edx
        return Ret(c);  // 004ECAD3 ret
    }
    if (c.ecx != 0) {  // 004ECAD6 jz 0x004ECAE5
        c.eax = R32(0x8C863Cu);  // 004ECAD8 mov eax, [0x008C863C]
        W32(c.ecx, c.eax);  // 004ECADD mov [ecx], eax
        c.eax = R32(0x8C863Cu);  // 004ECADF mov eax, [0x008C863C]
        return Ret(c);  // 004ECAE4 ret
    }
    W32(0x8C863Cu, c.edx);  // 004ECAE5 mov [0x008C863C], edx
    c.eax = c.edx;  // 004ECAEB mov eax, edx
    return Ret(c);  // 004ECAED ret
loc_004ECAEE:
    if (c.ecx != 0) {  // 004ECAF0 jz 0x004ECB00
        c.edx = R32(0x8C8624u);  // 004ECAF2 mov edx, [0x008C8624]
        W32(c.ecx, c.edx);  // 004ECAF8 mov [ecx], edx
        c.eax = R32(0x8C8624u);  // 004ECAFA mov eax, [0x008C8624]
        return Ret(c);  // 004ECAFF ret
    }
    W32(0x8C8624u, c.edx);  // 004ECB00 mov [0x008C8624], edx
    c.eax = c.edx;  // 004ECB06 mov eax, edx
    return Ret(c);  // 004ECB08 ret
loc_004ECB09:
    if (c.eax <= 0xDC8484BAu) {  // 004ECB0E jnbe 0x004ECC80
        if (c.eax != 0xDC8484BAu) {  // 004ECB14 jz 0x004ECC65
            if (c.eax <= 0xC31A13E8u) {  // 004ECB1F jnbe 0x004ECBD5
                if (c.eax != 0xC31A13E8u) {  // 004ECB25 jz 0x004ECBBB
                    if (c.eax <= 0xAD730821u) {  // 004ECB30 jnbe 0x004ECB95
                        if (c.eax != 0xAD730821u) {  // 004ECB32 jz 0x004ECB7B
                            if (c.eax != 0xA9B0C687u) {  // 004ECB39 jz 0x004ECB60
                                if (c.eax != 0xA9B0C699u) goto loc_004ECD4C;  // 004ECB40 jnz 0x004ECD4C
                                if (c.ecx != 0) {  // 004ECB48 jz 0x004ECB57
                                    c.eax = R32(0x8C848Cu);  // 004ECB4A mov eax, [0x008C848C]
                                    W32(c.ecx, c.eax);  // 004ECB4F mov [ecx], eax
                                    c.eax = R32(0x8C848Cu);  // 004ECB51 mov eax, [0x008C848C]
                                    return Ret(c);  // 004ECB56 ret
                                }
                                W32(0x8C848Cu, c.edx);  // 004ECB57 mov [0x008C848C], edx
                                c.eax = c.edx;  // 004ECB5D mov eax, edx
                                return Ret(c);  // 004ECB5F ret
                            }
                            if (c.ecx != 0) {  // 004ECB62 jz 0x004ECB72
                                c.edx = R32(0x8C84D4u);  // 004ECB64 mov edx, [0x008C84D4]
                                W32(c.ecx, c.edx);  // 004ECB6A mov [ecx], edx
                                c.eax = R32(0x8C84D4u);  // 004ECB6C mov eax, [0x008C84D4]
                                return Ret(c);  // 004ECB71 ret
                            }
                            W32(0x8C84D4u, c.edx);  // 004ECB72 mov [0x008C84D4], edx
                            c.eax = c.edx;  // 004ECB78 mov eax, edx
                            return Ret(c);  // 004ECB7A ret
                        }
                        if (c.ecx != 0) {  // 004ECB7D jz 0x004ECB8C
                            c.eax = R32(0x8C8408u);  // 004ECB7F mov eax, [0x008C8408]
                            W32(c.ecx, c.eax);  // 004ECB84 mov [ecx], eax
                            c.eax = R32(0x8C8408u);  // 004ECB86 mov eax, [0x008C8408]
                            return Ret(c);  // 004ECB8B ret
                        }
                        W32(0x8C8408u, c.edx);  // 004ECB8C mov [0x008C8408], edx
                        c.eax = c.edx;  // 004ECB92 mov eax, edx
                        return Ret(c);  // 004ECB94 ret
                    }
                    if (c.eax != 0xBD00D4F3u) goto loc_004ECD4C;  // 004ECB9A jnz 0x004ECD4C
                    if (c.ecx != 0) {  // 004ECBA2 jz 0x004ECBB2
                        c.edx = R32(0x8C8384u);  // 004ECBA4 mov edx, [0x008C8384]
                        W32(c.ecx, c.edx);  // 004ECBAA mov [ecx], edx
                        c.eax = R32(0x8C8384u);  // 004ECBAC mov eax, [0x008C8384]
                        return Ret(c);  // 004ECBB1 ret
                    }
                    W32(0x8C8384u, c.edx);  // 004ECBB2 mov [0x008C8384], edx
                    c.eax = c.edx;  // 004ECBB8 mov eax, edx
                    return Ret(c);  // 004ECBBA ret
                }
                if (c.ecx != 0) {  // 004ECBBD jz 0x004ECBCC
                    c.eax = R32(0x8C8504u);  // 004ECBBF mov eax, [0x008C8504]
                    W32(c.ecx, c.eax);  // 004ECBC4 mov [ecx], eax
                    c.eax = R32(0x8C8504u);  // 004ECBC6 mov eax, [0x008C8504]
                    return Ret(c);  // 004ECBCB ret
                }
                W32(0x8C8504u, c.edx);  // 004ECBCC mov [0x008C8504], edx
                c.eax = c.edx;  // 004ECBD2 mov eax, edx
                return Ret(c);  // 004ECBD4 ret
            }
            if (c.eax <= 0xCC4F7A02u) {  // 004ECBDA jnbe 0x004ECC40
                if (c.eax != 0xCC4F7A02u) {  // 004ECBDC jz 0x004ECC25
                    if (c.eax != 0xC31A6BE8u) {  // 004ECBE3 jz 0x004ECC0B
                        if (c.eax != 0xCC4CBA02u) goto loc_004ECD4C;  // 004ECBEA jnz 0x004ECD4C
                        if (c.ecx != 0) {  // 004ECBF2 jz 0x004ECC02
                            c.edx = R32(0x8C83B4u);  // 004ECBF4 mov edx, [0x008C83B4]
                            W32(c.ecx, c.edx);  // 004ECBFA mov [ecx], edx
                            c.eax = R32(0x8C83B4u);  // 004ECBFC mov eax, [0x008C83B4]
                            return Ret(c);  // 004ECC01 ret
                        }
                        W32(0x8C83B4u, c.edx);  // 004ECC02 mov [0x008C83B4], edx
                        c.eax = c.edx;  // 004ECC08 mov eax, edx
                        return Ret(c);  // 004ECC0A ret
                    }
                    if (c.ecx != 0) {  // 004ECC0D jz 0x004ECC1C
                        c.eax = R32(0x8C84BCu);  // 004ECC0F mov eax, [0x008C84BC]
                        W32(c.ecx, c.eax);  // 004ECC14 mov [ecx], eax
                        c.eax = R32(0x8C84BCu);  // 004ECC16 mov eax, [0x008C84BC]
                        return Ret(c);  // 004ECC1B ret
                    }
                    W32(0x8C84BCu, c.edx);  // 004ECC1C mov [0x008C84BC], edx
                    c.eax = c.edx;  // 004ECC22 mov eax, edx
                    return Ret(c);  // 004ECC24 ret
                }
                if (c.ecx != 0) {  // 004ECC27 jz 0x004ECC37
                    c.edx = R32(0x8C836Cu);  // 004ECC29 mov edx, [0x008C836C]
                    W32(c.ecx, c.edx);  // 004ECC2F mov [ecx], edx
                    c.eax = R32(0x8C836Cu);  // 004ECC31 mov eax, [0x008C836C]
                    return Ret(c);  // 004ECC36 ret
                }
                W32(0x8C836Cu, c.edx);  // 004ECC37 mov [0x008C836C], edx
                c.eax = c.edx;  // 004ECC3D mov eax, edx
                return Ret(c);  // 004ECC3F ret
            }
            if (c.eax != 0xD473E73Du) goto loc_004ECD4C;  // 004ECC45 jnz 0x004ECD4C
            if (c.ecx != 0) {  // 004ECC4D jz 0x004ECC5C
                c.eax = R32(0x8C845Cu);  // 004ECC4F mov eax, [0x008C845C]
                W32(c.ecx, c.eax);  // 004ECC54 mov [ecx], eax
                c.eax = R32(0x8C845Cu);  // 004ECC56 mov eax, [0x008C845C]
                return Ret(c);  // 004ECC5B ret
            }
            W32(0x8C845Cu, c.edx);  // 004ECC5C mov [0x008C845C], edx
            c.eax = c.edx;  // 004ECC62 mov eax, edx
            return Ret(c);  // 004ECC64 ret
        }
        if (c.ecx != 0) {  // 004ECC67 jz 0x004ECC77
            c.edx = R32(0x8C83D8u);  // 004ECC69 mov edx, [0x008C83D8]
            W32(c.ecx, c.edx);  // 004ECC6F mov [ecx], edx
            c.eax = R32(0x8C83D8u);  // 004ECC71 mov eax, [0x008C83D8]
            return Ret(c);  // 004ECC76 ret
        }
        W32(0x8C83D8u, c.edx);  // 004ECC77 mov [0x008C83D8], edx
        c.eax = c.edx;  // 004ECC7D mov eax, edx
        return Ret(c);  // 004ECC7F ret
    }
    if (c.eax <= 0xEF02458Cu) {  // 004ECC85 jnbe 0x004ECD37
        if (c.eax != 0xEF02458Cu) {  // 004ECC8B jz 0x004ECD1D
            if (c.eax <= 0xE048AA89u) {  // 004ECC96 jnbe 0x004ECCFB
                if (c.eax != 0xE048AA89u) {  // 004ECC98 jz 0x004ECCE1
                    if (c.eax != 0xDC84FCBAu) {  // 004ECC9F jz 0x004ECCC6
                        if (c.eax != 0xE002458Cu) goto loc_004ECD4C;  // 004ECCA6 jnz 0x004ECD4C
                        if (c.ecx != 0) {  // 004ECCAE jz 0x004ECCBD
                            c.eax = R32(0x8C84ECu);  // 004ECCB0 mov eax, [0x008C84EC]
                            W32(c.ecx, c.eax);  // 004ECCB5 mov [ecx], eax
                            c.eax = R32(0x8C84ECu);  // 004ECCB7 mov eax, [0x008C84EC]
                            return Ret(c);  // 004ECCBC ret
                        }
                        W32(0x8C84ECu, c.edx);  // 004ECCBD mov [0x008C84EC], edx
                        c.eax = c.edx;  // 004ECCC3 mov eax, edx
                        return Ret(c);  // 004ECCC5 ret
                    }
                    if (c.ecx != 0) {  // 004ECCC8 jz 0x004ECCD8
                        c.edx = R32(0x8C8390u);  // 004ECCCA mov edx, [0x008C8390]
                        W32(c.ecx, c.edx);  // 004ECCD0 mov [ecx], edx
                        c.eax = R32(0x8C8390u);  // 004ECCD2 mov eax, [0x008C8390]
                        return Ret(c);  // 004ECCD7 ret
                    }
                    W32(0x8C8390u, c.edx);  // 004ECCD8 mov [0x008C8390], edx
                    c.eax = c.edx;  // 004ECCDE mov eax, edx
                    return Ret(c);  // 004ECCE0 ret
                }
                if (c.ecx != 0) {  // 004ECCE3 jz 0x004ECCF2
                    c.eax = R32(0x8C84B0u);  // 004ECCE5 mov eax, [0x008C84B0]
                    W32(c.ecx, c.eax);  // 004ECCEA mov [ecx], eax
                    c.eax = R32(0x8C84B0u);  // 004ECCEC mov eax, [0x008C84B0]
                    return Ret(c);  // 004ECCF1 ret
                }
                W32(0x8C84B0u, c.edx);  // 004ECCF2 mov [0x008C84B0], edx
                c.eax = c.edx;  // 004ECCF8 mov eax, edx
                return Ret(c);  // 004ECCFA ret
            }
            if (c.eax != 0xEC417ECAu) goto loc_004ECD4C;  // 004ECD00 jnz 0x004ECD4C
            if (c.ecx != 0) {  // 004ECD04 jz 0x004ECD14
                c.edx = R32(0x8C851Cu);  // 004ECD06 mov edx, [0x008C851C]
                W32(c.ecx, c.edx);  // 004ECD0C mov [ecx], edx
                c.eax = R32(0x8C851Cu);  // 004ECD0E mov eax, [0x008C851C]
                return Ret(c);  // 004ECD13 ret
            }
            W32(0x8C851Cu, c.edx);  // 004ECD14 mov [0x008C851C], edx
            c.eax = c.edx;  // 004ECD1A mov eax, edx
            return Ret(c);  // 004ECD1C ret
        }
        if (c.ecx != 0) {  // 004ECD1F jz 0x004ECD2E
            c.eax = R32(0x8C84A4u);  // 004ECD21 mov eax, [0x008C84A4]
            W32(c.ecx, c.eax);  // 004ECD26 mov [ecx], eax
            c.eax = R32(0x8C84A4u);  // 004ECD28 mov eax, [0x008C84A4]
            return Ret(c);  // 004ECD2D ret
        }
        W32(0x8C84A4u, c.edx);  // 004ECD2E mov [0x008C84A4], edx
        c.eax = c.edx;  // 004ECD34 mov eax, edx
        return Ret(c);  // 004ECD36 ret
    }
    if (c.eax == 0xF2216CF0u) goto loc_004ECD84;  // 004ECD3C jz 0x004ECD84
    if (c.eax == 0xF2216CF1u) goto loc_004ECD6A;  // 004ECD43 jz 0x004ECD6A
    if (c.eax == 0xF2216CF3u) goto loc_004ECD4F;  // 004ECD4A jz 0x004ECD4F
loc_004ECD4C:
    c.eax = 0u;  // 004ECD4C xor eax, eax
    return Ret(c);  // 004ECD4E ret
loc_004ECD4F:
    if (c.ecx != 0) {  // 004ECD51 jz 0x004ECD61
        c.edx = R32(0x8C82DCu);  // 004ECD53 mov edx, [0x008C82DC]
        W32(c.ecx, c.edx);  // 004ECD59 mov [ecx], edx
        c.eax = R32(0x8C82DCu);  // 004ECD5B mov eax, [0x008C82DC]
        return Ret(c);  // 004ECD60 ret
    }
    W32(0x8C82DCu, c.edx);  // 004ECD61 mov [0x008C82DC], edx
    c.eax = c.edx;  // 004ECD67 mov eax, edx
    return Ret(c);  // 004ECD69 ret
loc_004ECD6A:
    if (c.ecx != 0) {  // 004ECD6C jz 0x004ECD7B
        c.eax = R32(0x8C82F4u);  // 004ECD6E mov eax, [0x008C82F4]
        W32(c.ecx, c.eax);  // 004ECD73 mov [ecx], eax
        c.eax = R32(0x8C82F4u);  // 004ECD75 mov eax, [0x008C82F4]
        return Ret(c);  // 004ECD7A ret
    }
    W32(0x8C82F4u, c.edx);  // 004ECD7B mov [0x008C82F4], edx
    c.eax = c.edx;  // 004ECD81 mov eax, edx
    return Ret(c);  // 004ECD83 ret
loc_004ECD84:
    if (c.ecx != 0) {  // 004ECD86 jz 0x004ECD96
        c.edx = R32(0x8C82E8u);  // 004ECD88 mov edx, [0x008C82E8]
        W32(c.ecx, c.edx);  // 004ECD8E mov [ecx], edx
        c.eax = R32(0x8C82E8u);  // 004ECD90 mov eax, [0x008C82E8]
        return Ret(c);  // 004ECD95 ret
    }
    W32(0x8C82E8u, c.edx);  // 004ECD96 mov [0x008C82E8], edx
    c.eax = c.edx;  // 004ECD9C mov eax, edx
    return Ret(c);  // 004ECD9E ret
}

// BroLvl_kasspass_GetFunctionByHash (00511860): looks a script function up by its name hash ([esp+4], a tree of compares): writes its four handler words (function and wrapper pointers or 0) through the out pointers [esp+8]..[esp+0x14] that are not null; an unknown hash writes nothing
void BroLvl_kasspass_GetFunctionByHash(X86Context& c) {
    bool zf = false;  // the zero flag of the compares that the shared jz/jnz below read
    c.eax = R32(c.esp + 0x4u);  // 00511860 mov eax, [esp+0x04]
    if (c.eax > 0x81047339u) goto loc_00512753;  // 00511869 jnbe 0x00512753
    if (c.eax == 0x81047339u) goto loc_00513065;  // 0051186F jz 0x00513065
    if (c.eax > 0x32222D6Eu) goto loc_005120F1;  // 0051187A jnbe 0x005120F1
    if (c.eax == 0x32222D6Eu) goto loc_005119E8;  // 00511880 jz 0x005119E8
    if (c.eax > 0x175567A8u) goto loc_00511DA5;  // 0051188B jnbe 0x00511DA5
    if (c.eax == 0x175567A8u) goto loc_00511C46;  // 00511891 jz 0x00511C46
    if (c.eax > 0x95A5675u) goto loc_00511BBE;  // 0051189C jnbe 0x00511BBE
    if (c.eax == 0x95A5675u) goto loc_005121A7;  // 005118A2 jz 0x005121A7
    if (c.eax > 0x5903940u) goto loc_00511AA1;  // 005118AD jnbe 0x00511AA1
    if (c.eax == 0x5903940u) goto loc_005119E8;  // 005118B3 jz 0x005119E8
    if (c.eax > 0x1757A0Eu) goto loc_005119CA;  // 005118BE jnbe 0x005119CA
    if (c.eax == 0x1757A0Eu) goto loc_00511D53;  // 005118C4 jz 0x00511D53
    if (c.eax > 0x339844u) goto loc_00511931;  // 005118CF jnbe 0x00511931
    if (c.eax == 0x339844u) goto loc_00511B6C;  // 005118D1 jz 0x00511B6C
    if (c.eax == 0x1B227u) goto loc_00512D45;  // 005118DC jz 0x00512D45
    if (c.eax == 0x30B1C2u) goto loc_005118F4;  // 005118E7 jz 0x005118F4
    zf = c.eax == 0x325B53u;  // 005118E9 cmp eax, 0x325B53
loc_005118EE:
    if (!zf) goto loc_00511A20;  // 005118EE jnz 0x00511A20
loc_005118F4:
    c.eax = R32(c.esp + 0x8u);  // 005118F4 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005118FA jz 0x00511902
        W32(c.eax, 0x0u);  // 005118FC mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00511902 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00511908 jz 0x00511910
        W32(c.eax, 0x45CFD0u);  // 0051190A mov dword ptr [eax], 0x45CFD0
    }
    c.eax = R32(c.esp + 0x10u);  // 00511910 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00511916 jz 0x0051191E
        W32(c.eax, 0x0u);  // 00511918 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0051191E mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 00511924 jz 0x00511A20
    W32(c.eax, 0x45E330u);  // 0051192A mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00511930 ret
loc_00511931:
    if (c.eax == 0x382B25u) goto loc_005119E8;  // 00511936 jz 0x005119E8
    if (c.eax == 0x38B194u) goto loc_00511991;  // 00511941 jz 0x00511991
    if (c.eax != 0x398AE8u) goto loc_00511A20;  // 00511948 jnz 0x00511A20
loc_0051194E:
    c.eax = R32(c.esp + 0x8u);  // 0051194E mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00511954 jz 0x0051195C
        W32(c.eax, 0x0u);  // 00511956 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0051195C mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00511962 jz 0x0051196A
        W32(c.eax, 0x458F30u);  // 00511964 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0051196A mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00511970 jz 0x00511978
        W32(c.eax, 0x0u);  // 00511972 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00511978 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 0051197E jz 0x00511A20
    W32(c.eax, 0x458EC0u);  // 00511984 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0051198A ret
loc_0051198B:
    if (!zf) goto loc_00511A20;  // 0051198B jnz 0x00511A20
loc_00511991:
    c.eax = R32(c.esp + 0x8u);  // 00511991 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00511997 jz 0x0051199F
        W32(c.eax, 0x0u);  // 00511999 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0051199F mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005119A5 jz 0x005119AD
        W32(c.eax, 0x458F30u);  // 005119A7 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 005119AD mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005119B3 jz 0x005119BB
        W32(c.eax, 0x0u);  // 005119B5 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005119BB mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 005119C1 jz 0x00511A20
    W32(c.eax, 0x458EC0u);  // 005119C3 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 005119C9 ret
loc_005119CA:
    if (c.eax > 0x3375C37u) goto loc_00511A21;  // 005119CF jnbe 0x00511A21
    if (c.eax == 0x3375C37u) goto loc_005119E8;  // 005119D1 jz 0x005119E8
    if (c.eax == 0x26E8E55u) goto loc_005119E8;  // 005119D8 jz 0x005119E8
    if (c.eax == 0x2D62A20u) goto loc_005119E8;  // 005119DF jz 0x005119E8
    zf = c.eax == 0x2F1DFC6u;  // 005119E1 cmp eax, 0x2F1DFC6
loc_005119E6:
    if (!zf) goto loc_00511A20;  // 005119E6 jnz 0x00511A20
loc_005119E8:
    c.eax = R32(c.esp + 0x8u);  // 005119E8 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005119EE jz 0x005119F6
        W32(c.eax, 0x11DA60u);  // 005119F0 mov dword ptr [eax], 0x11DA60
    }
    c.eax = R32(c.esp + 0xCu);  // 005119F6 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005119FC jz 0x00511A04
        W32(c.eax, 0x458F30u);  // 005119FE mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00511A04 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00511A0A jz 0x00511A12
        W32(c.eax, 0x11DA70u);  // 00511A0C mov dword ptr [eax], 0x11DA70
    }
    c.eax = R32(c.esp + 0x14u);  // 00511A12 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 00511A18 jz 0x00511A20
    W32(c.eax, 0x458EC0u);  // 00511A1A mov dword ptr [eax], 0x458EC0
loc_00511A20:
    return Ret(c);  // 00511A20 ret
loc_00511A21:
    if (c.eax == 0x5374CC6u) goto loc_00511A68;  // 00511A26 jz 0x00511A68
    if (c.eax != 0x53FE992u) goto loc_00511A20;  // 00511A2D jnz 0x00511A20
    c.eax = R32(c.esp + 0x8u);  // 00511A2F mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00511A35 jz 0x00511A3D
        W32(c.eax, 0x0u);  // 00511A37 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00511A3D mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00511A43 jz 0x00511A4B
        W32(c.eax, 0x45E600u);  // 00511A45 mov dword ptr [eax], 0x45E600
    }
    c.eax = R32(c.esp + 0x10u);  // 00511A4B mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00511A51 jz 0x00511A59
        W32(c.eax, 0x0u);  // 00511A53 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00511A59 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 00511A5F jz 0x00511A20
    W32(c.eax, 0x45E660u);  // 00511A61 mov dword ptr [eax], 0x45E660
    return Ret(c);  // 00511A67 ret
loc_00511A68:
    c.eax = R32(c.esp + 0x8u);  // 00511A68 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00511A6E jz 0x00511A76
        W32(c.eax, 0x0u);  // 00511A70 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00511A76 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00511A7C jz 0x00511A84
        W32(c.eax, 0x458F30u);  // 00511A7E mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00511A84 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00511A8A jz 0x00511A92
        W32(c.eax, 0x0u);  // 00511A8C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00511A92 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 00511A98 jz 0x00511A20
    W32(c.eax, 0x458EC0u);  // 00511A9A mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00511AA0 ret
loc_00511AA1:
    if (c.eax <= 0x70009E5u) {  // 00511AA6 jnbe 0x00511AFB
        if (c.eax == 0x70009E5u) goto loc_00511D53;  // 00511AA8 jz 0x00511D53
        if (c.eax <= 0x605894Eu) {  // 00511AB3 jnbe 0x00511ADB
            if (c.eax == 0x605894Eu) goto loc_005118F4;  // 00511AB5 jz 0x005118F4
            if (c.eax == 0x5A82FEDu) goto loc_005119E8;  // 00511AC0 jz 0x005119E8
            if (c.eax == 0x5C4CEB7u) goto loc_005118F4;  // 00511ACB jz 0x005118F4
            zf = c.eax == 0x5D2529Au;  // 00511AD1 cmp eax, 0x5D2529A
            goto loc_0051305F;  // 00511AD6 jmp 0x0051305F
        }
        if (c.eax == 0x62BEA65u) goto loc_00513065;  // 00511AE0 jz 0x00513065
        if (c.eax == 0x65544C4u) goto loc_005119E8;  // 00511AEB jz 0x005119E8
        zf = c.eax == 0x6F63273u;  // 00511AF1 cmp eax, 0x6F63273
        goto loc_005119E6;  // 00511AF6 jmp 0x005119E6
    }
    if (c.eax > 0x7355C08u) goto loc_00511BA9;  // 00511B00 jnbe 0x00511BA9
    if (c.eax == 0x7355C08u) goto loc_00511D53;  // 00511B06 jz 0x00511D53
    if (c.eax == 0x70B8A34u) goto loc_005119E8;  // 00511B11 jz 0x005119E8
    if (c.eax == 0x718B2C3u) goto loc_00511B6C;  // 00511B1C jz 0x00511B6C
    zf = c.eax == 0x726AFFBu;  // 00511B1E cmp eax, 0x726AFFB
loc_00511B23:
    if (!zf) goto loc_00511A20;  // 00511B23 jnz 0x00511A20
loc_00511B29:
    c.eax = R32(c.esp + 0x8u);  // 00511B29 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00511B2F jz 0x00511B37
        W32(c.eax, 0x0u);  // 00511B31 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00511B37 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00511B3D jz 0x00511B45
        W32(c.eax, 0x458F30u);  // 00511B3F mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00511B45 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00511B4B jz 0x00511B53
        W32(c.eax, 0x0u);  // 00511B4D mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00511B53 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 00511B59 jz 0x00511A20
    W32(c.eax, 0x458EC0u);  // 00511B5F mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00511B65 ret
loc_00511B66:
    if (!zf) goto loc_00511A20;  // 00511B66 jnz 0x00511A20
loc_00511B6C:
    c.eax = R32(c.esp + 0x8u);  // 00511B6C mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00511B72 jz 0x00511B7A
        W32(c.eax, 0x0u);  // 00511B74 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00511B7A mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00511B80 jz 0x00511B88
        W32(c.eax, 0x458E20u);  // 00511B82 mov dword ptr [eax], 0x458E20
    }
    c.eax = R32(c.esp + 0x10u);  // 00511B88 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00511B8E jz 0x00511B96
        W32(c.eax, 0x0u);  // 00511B90 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00511B96 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 00511B9C jz 0x00511A20
    W32(c.eax, 0x458EC0u);  // 00511BA2 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00511BA8 ret
loc_00511BA9:
    if (c.eax == 0x86550BEu) goto loc_005119E8;  // 00511BAE jz 0x005119E8
    zf = c.eax == 0x881AAD6u;  // 00511BB4 cmp eax, 0x881AAD6
    goto loc_005119E6;  // 00511BB9 jmp 0x005119E6
loc_00511BBE:
    if (c.eax > 0xF865995u) goto loc_00511C98;  // 00511BC3 jnbe 0x00511C98
    if (c.eax == 0xF865995u) goto loc_005119E8;  // 00511BC9 jz 0x005119E8
    if (c.eax <= 0xCA29C7Fu) {  // 00511BD4 jnbe 0x00511C1D
        if (c.eax == 0xCA29C7Fu) goto loc_00511C46;  // 00511BD6 jz 0x00511C46
        if (c.eax <= 0xB74E4E8u) {  // 00511BDD jnbe 0x00511BFD
            if (c.eax == 0xB74E4E8u) goto loc_00511B6C;  // 00511BDF jz 0x00511B6C
            if (c.eax == 0xAA8C328u) goto loc_00511B6C;  // 00511BE6 jz 0x00511B6C
            if (c.eax == 0xAEDCB08u) goto loc_00513065;  // 00511BED jz 0x00513065
            zf = c.eax == 0xB086F30u;  // 00511BF3 cmp eax, 0xB086F30
            goto loc_00511B66;  // 00511BF8 jmp 0x00511B66
        }
        if (c.eax == 0xBC3EFC4u) goto loc_005119E8;  // 00511C02 jz 0x005119E8
        if (c.eax == 0xBFD0E20u) goto loc_005119E8;  // 00511C0D jz 0x005119E8
        zf = c.eax == 0xC4D3FA0u;  // 00511C13 cmp eax, 0xC4D3FA0
        goto loc_0051305F;  // 00511C18 jmp 0x0051305F
    }
    if (c.eax > 0xE22C955u) goto loc_00511C83;  // 00511C22 jnbe 0x00511C83
    if (c.eax == 0xE22C955u) goto loc_005119E8;  // 00511C24 jz 0x005119E8
    if (c.eax == 0xCCEE5C1u) goto loc_00511C46;  // 00511C2F jz 0x00511C46
    if (c.eax == 0xD60D0AEu) goto loc_00511B29;  // 00511C36 jz 0x00511B29
    zf = c.eax == 0xD60FB3Du;  // 00511C3C cmp eax, 0xD60FB3D
    goto loc_00511B23;  // 00511C41 jmp 0x00511B23
loc_00511C46:
    c.eax = R32(c.esp + 0x8u);  // 00511C46 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00511C4C jz 0x00511C54
        W32(c.eax, 0x0u);  // 00511C4E mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00511C54 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00511C5A jz 0x00511C62
        W32(c.eax, 0x458F30u);  // 00511C5C mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00511C62 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00511C68 jz 0x00511C70
        W32(c.eax, 0x0u);  // 00511C6A mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00511C70 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 00511C76 jz 0x00511A20
    W32(c.eax, 0x458EC0u);  // 00511C7C mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00511C82 ret
loc_00511C83:
    if (c.eax == 0xE297820u) goto loc_005119E8;  // 00511C88 jz 0x005119E8
    zf = c.eax == 0xE625B35u;  // 00511C8E cmp eax, 0xE625B35
    goto loc_005119E6;  // 00511C93 jmp 0x005119E6
loc_00511C98:
    if (c.eax <= 0x14B95ADAu) {  // 00511C9D jnbe 0x00511D29
        if (c.eax == 0x14B95ADAu) goto loc_00511B6C;  // 00511CA3 jz 0x00511B6C
        if (c.eax <= 0x14264808u) {  // 00511CAE jnbe 0x00511D14
            if (c.eax == 0x14264808u) goto loc_00511D53;  // 00511CB0 jz 0x00511D53
            if (c.eax == 0xFC14A52u) goto loc_00511B6C;  // 00511CBB jz 0x00511B6C
            if (c.eax == 0xFEDDBEAu) goto loc_005119E8;  // 00511CC6 jz 0x005119E8
            if (c.eax != 0x12993A44u) goto loc_00511A20;  // 00511CD1 jnz 0x00511A20
            c.eax = R32(c.esp + 0x8u);  // 00511CD7 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00511CDD jz 0x00511CE5
                W32(c.eax, 0x0u);  // 00511CDF mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00511CE5 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 00511CEB jz 0x00511CF3
                W32(c.eax, 0x45BC20u);  // 00511CED mov dword ptr [eax], 0x45BC20
            }
            c.eax = R32(c.esp + 0x10u);  // 00511CF3 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 00511CF9 jz 0x00511D01
                W32(c.eax, 0x0u);  // 00511CFB mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00511D01 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_00511A20;  // 00511D07 jz 0x00511A20
            W32(c.eax, 0x45BC80u);  // 00511D0D mov dword ptr [eax], 0x45BC80
            return Ret(c);  // 00511D13 ret
        }
        if (c.eax == 0x142A3D9Eu) goto loc_00513065;  // 00511D19 jz 0x00513065
        zf = c.eax == 0x147BEB00u;  // 00511D1F cmp eax, 0x147BEB00
        goto loc_005119E6;  // 00511D24 jmp 0x005119E6
    }
    if (c.eax > 0x16E6CF7Eu) goto loc_00511D90;  // 00511D2E jnbe 0x00511D90
    if (c.eax == 0x16E6CF7Eu) goto loc_00513065;  // 00511D30 jz 0x00513065
    if (c.eax == 0x16246D58u) goto loc_005119E8;  // 00511D3B jz 0x005119E8
    if (c.eax == 0x1666E7CFu) goto loc_00511D53;  // 00511D46 jz 0x00511D53
    zf = c.eax == 0x166FE566u;  // 00511D48 cmp eax, 0x166FE566
loc_00511D4D:
    if (!zf) goto loc_00511A20;  // 00511D4D jnz 0x00511A20
loc_00511D53:
    c.eax = R32(c.esp + 0x8u);  // 00511D53 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00511D59 jz 0x00511D61
        W32(c.eax, 0x11DA40u);  // 00511D5B mov dword ptr [eax], 0x11DA40
    }
    c.eax = R32(c.esp + 0xCu);  // 00511D61 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00511D67 jz 0x00511D6F
        W32(c.eax, 0x458ED0u);  // 00511D69 mov dword ptr [eax], 0x458ED0
    }
    c.eax = R32(c.esp + 0x10u);  // 00511D6F mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00511D75 jz 0x00511D7D
        W32(c.eax, 0x11DA90u);  // 00511D77 mov dword ptr [eax], 0x11DA90
    }
    c.eax = R32(c.esp + 0x14u);  // 00511D7D mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 00511D83 jz 0x00511A20
    W32(c.eax, 0x458EC0u);  // 00511D89 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00511D8F ret
loc_00511D90:
    if (c.eax == 0x17138232u) goto loc_00513065;  // 00511D95 jz 0x00513065
    zf = c.eax == 0x1751689Cu;  // 00511D9B cmp eax, 0x1751689C
    goto loc_005119E6;  // 00511DA0 jmp 0x005119E6
loc_00511DA5:
    if (c.eax <= 0x230139DEu) {  // 00511DAA jnbe 0x00511F3C
        if (c.eax == 0x230139DEu) goto loc_00511991;  // 00511DB0 jz 0x00511991
        if (c.eax <= 0x1E46F957u) {  // 00511DBB jnbe 0x00511EA0
            if (c.eax == 0x1E46F957u) goto loc_00511B6C;  // 00511DC1 jz 0x00511B6C
            if (c.eax <= 0x1A7E7545u) {  // 00511DCC jnbe 0x00511E5E
                if (c.eax == 0x1A7E7545u) goto loc_00513065;  // 00511DD2 jz 0x00513065
                if (c.eax <= 0x18B0887Bu) {  // 00511DDD jnbe 0x00511E3E
                    if (c.eax == 0x18B0887Bu) goto loc_00511B6C;  // 00511DDF jz 0x00511B6C
                    if (c.eax != 0x1791F035u) {  // 00511DEA jz 0x00511E01
                        if (c.eax == 0x185CAC5Bu) goto loc_005119E8;  // 00511DF1 jz 0x005119E8
                        zf = c.eax == 0x185DADCAu;  // 00511DF7 cmp eax, 0x185DADCA
                        goto loc_00511B66;  // 00511DFC jmp 0x00511B66
                    }
                    c.eax = R32(c.esp + 0x8u);  // 00511E01 mov eax, [esp+0x08]
                    if (c.eax != 0) {  // 00511E07 jz 0x00511E0F
                        W32(c.eax, 0x0u);  // 00511E09 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0xCu);  // 00511E0F mov eax, [esp+0x0C]
                    if (c.eax != 0) {  // 00511E15 jz 0x00511E1D
                        W32(c.eax, 0x45E150u);  // 00511E17 mov dword ptr [eax], 0x45E150
                    }
                    c.eax = R32(c.esp + 0x10u);  // 00511E1D mov eax, [esp+0x10]
                    if (c.eax != 0) {  // 00511E23 jz 0x00511E2B
                        W32(c.eax, 0x0u);  // 00511E25 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0x14u);  // 00511E2B mov eax, [esp+0x14]
                    if (c.eax == 0) goto loc_00511A20;  // 00511E31 jz 0x00511A20
                    W32(c.eax, 0x45E330u);  // 00511E37 mov dword ptr [eax], 0x45E330
                    return Ret(c);  // 00511E3D ret
                }
                if (c.eax == 0x18CD6AF8u) goto loc_005119E8;  // 00511E43 jz 0x005119E8
                if (c.eax == 0x19738AF8u) goto loc_00511B6C;  // 00511E4E jz 0x00511B6C
                zf = c.eax == 0x19A3D654u;  // 00511E54 cmp eax, 0x19A3D654
                goto loc_00511B66;  // 00511E59 jmp 0x00511B66
            }
            if (c.eax <= 0x1CCAAAF3u) {  // 00511E63 jnbe 0x00511E8B
                if (c.eax == 0x1CCAAAF3u) goto loc_005119E8;  // 00511E65 jz 0x005119E8
                if (c.eax == 0x1AA720D8u) goto loc_005119E8;  // 00511E70 jz 0x005119E8
                if (c.eax == 0x1CC418A4u) goto loc_00513065;  // 00511E7B jz 0x00513065
                zf = c.eax == 0x1CC76848u;  // 00511E81 cmp eax, 0x1CC76848
                goto loc_0051305F;  // 00511E86 jmp 0x0051305F
            }
            if (c.eax == 0x1DE0C645u) goto loc_00511C46;  // 00511E90 jz 0x00511C46
            zf = c.eax == 0x1E0D2E88u;  // 00511E96 cmp eax, 0x1E0D2E88
            goto loc_0051305F;  // 00511E9B jmp 0x0051305F
        }
        if (c.eax <= 0x22282CA0u) {  // 00511EA5 jnbe 0x00511EFA
            if (c.eax == 0x22282CA0u) goto loc_00513065;  // 00511EA7 jz 0x00513065
            if (c.eax <= 0x20B11EFCu) {  // 00511EB2 jnbe 0x00511EDA
                if (c.eax == 0x20B11EFCu) goto loc_005119E8;  // 00511EB4 jz 0x005119E8
                if (c.eax == 0x1EA97196u) goto loc_00511B6C;  // 00511EBF jz 0x00511B6C
                if (c.eax == 0x1EE3F374u) goto loc_005119E8;  // 00511ECA jz 0x005119E8
                zf = c.eax == 0x1FBF2135u;  // 00511ED0 cmp eax, 0x1FBF2135
                goto loc_0051305F;  // 00511ED5 jmp 0x0051305F
            }
            if (c.eax == 0x210B183Cu) goto loc_00513065;  // 00511EDF jz 0x00513065
            if (c.eax == 0x217D7784u) goto loc_00511B6C;  // 00511EEA jz 0x00511B6C
            zf = c.eax == 0x2181000Bu;  // 00511EF0 cmp eax, 0x2181000B
            goto loc_005130DC;  // 00511EF5 jmp 0x005130DC
        }
        if (c.eax <= 0x22950D34u) {  // 00511EFF jnbe 0x00511F27
            if (c.eax == 0x22950D34u) goto loc_00513065;  // 00511F01 jz 0x00513065
            if (c.eax == 0x2263CE3Du) goto loc_005119E8;  // 00511F0C jz 0x005119E8
            if (c.eax == 0x2266F963u) goto loc_005119E8;  // 00511F17 jz 0x005119E8
            zf = c.eax == 0x227464A0u;  // 00511F1D cmp eax, 0x227464A0
            goto loc_005119E6;  // 00511F22 jmp 0x005119E6
        }
        if (c.eax == 0x2297B461u) goto loc_00511D53;  // 00511F2C jz 0x00511D53
        zf = c.eax == 0x22CB4CDDu;  // 00511F32 cmp eax, 0x22CB4CDD
        goto loc_0051305F;  // 00511F37 jmp 0x0051305F
    }
    if (c.eax <= 0x2CDBAAD4u) {  // 00511F41 jnbe 0x00512027
        if (c.eax == 0x2CDBAAD4u) goto loc_00511B6C;  // 00511F47 jz 0x00511B6C
        if (c.eax <= 0x27F6BBD8u) {  // 00511F52 jnbe 0x00511FA7
            if (c.eax == 0x27F6BBD8u) goto loc_005119E8;  // 00511F54 jz 0x005119E8
            if (c.eax <= 0x262B2A4Bu) {  // 00511F5F jnbe 0x00511F87
                if (c.eax == 0x262B2A4Bu) goto loc_00511B6C;  // 00511F61 jz 0x00511B6C
                if (c.eax == 0x236FC839u) goto loc_00511B29;  // 00511F6C jz 0x00511B29
                if (c.eax == 0x257ACBA4u) goto loc_005119E8;  // 00511F77 jz 0x005119E8
                zf = c.eax == 0x25BF26C6u;  // 00511F7D cmp eax, 0x25BF26C6
                goto loc_00511D4D;  // 00511F82 jmp 0x00511D4D
            }
            if (c.eax == 0x2663B762u) goto loc_005119E8;  // 00511F8C jz 0x005119E8
            if (c.eax == 0x27CC2178u) goto loc_00511B29;  // 00511F97 jz 0x00511B29
            zf = c.eax == 0x27ED5A85u;  // 00511F9D cmp eax, 0x27ED5A85
            goto loc_005119E6;  // 00511FA2 jmp 0x005119E6
        }
        if (c.eax <= 0x2A11980Eu) {  // 00511FAC jnbe 0x00511FD4
            if (c.eax == 0x2A11980Eu) goto loc_00513065;  // 00511FAE jz 0x00513065
            if (c.eax == 0x2861269Au) goto loc_005119E8;  // 00511FB9 jz 0x005119E8
            if (c.eax == 0x28667A5Bu) goto loc_00511B29;  // 00511FC4 jz 0x00511B29
            zf = c.eax == 0x28CE30A6u;  // 00511FCA cmp eax, 0x28CE30A6
            goto loc_0051305F;  // 00511FCF jmp 0x0051305F
        }
        if (c.eax == 0x2AFA5406u) goto loc_00511C46;  // 00511FD9 jz 0x00511C46
        if (c.eax != 0x2CD69A2Au) goto loc_00511A20;  // 00511FE4 jnz 0x00511A20
        c.eax = R32(c.esp + 0x8u);  // 00511FEA mov eax, [esp+0x08]
        if (c.eax != 0) {  // 00511FF0 jz 0x00511FF8
            W32(c.eax, 0x0u);  // 00511FF2 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 00511FF8 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 00511FFE jz 0x00512006
            W32(c.eax, 0x45E270u);  // 00512000 mov dword ptr [eax], 0x45E270
        }
        c.eax = R32(c.esp + 0x10u);  // 00512006 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 0051200C jz 0x00512014
            W32(c.eax, 0x0u);  // 0051200E mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 00512014 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_00511A20;  // 0051201A jz 0x00511A20
        W32(c.eax, 0x45E330u);  // 00512020 mov dword ptr [eax], 0x45E330
        return Ret(c);  // 00512026 ret
    }
    if (c.eax <= 0x2EECEFB8u) {  // 0051202C jnbe 0x00512076
        if (c.eax == 0x2EECEFB8u) goto loc_00511B6C;  // 0051202E jz 0x00511B6C
        if (c.eax <= 0x2DAE9972u) {  // 00512039 jnbe 0x00512061
            if (c.eax == 0x2DAE9972u) goto loc_00513065;  // 0051203B jz 0x00513065
            if (c.eax == 0x2D315AF3u) goto loc_005118F4;  // 00512046 jz 0x005118F4
            if (c.eax == 0x2D4A70B5u) goto loc_00511D53;  // 00512051 jz 0x00511D53
            zf = c.eax == 0x2D7DB3F6u;  // 00512057 cmp eax, 0x2D7DB3F6
            goto loc_0051198B;  // 0051205C jmp 0x0051198B
        }
        if (c.eax == 0x2DF5BA35u) goto loc_005119E8;  // 00512066 jz 0x005119E8
        zf = c.eax == 0x2EBDBC24u;  // 0051206C cmp eax, 0x2EBDBC24
        goto loc_005119E6;  // 00512071 jmp 0x005119E6
    }
    if (c.eax <= 0x2F68C7A5u) {  // 0051207B jnbe 0x005120DC
        if (c.eax == 0x2F68C7A5u) goto loc_00511B29;  // 0051207D jz 0x00511B29
        if (c.eax == 0x2F2D9764u) goto loc_005119E8;  // 00512088 jz 0x005119E8
        if (c.eax != 0x2F31323Bu) {  // 00512093 jz 0x0051209F
            zf = c.eax == 0x2F66B4D8u;  // 00512095 cmp eax, 0x2F66B4D8
            goto loc_005119E6;  // 0051209A jmp 0x005119E6
        }
        c.eax = R32(c.esp + 0x8u);  // 0051209F mov eax, [esp+0x08]
        if (c.eax != 0) {  // 005120A5 jz 0x005120AD
            W32(c.eax, 0x0u);  // 005120A7 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 005120AD mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 005120B3 jz 0x005120BB
            W32(c.eax, 0x458F30u);  // 005120B5 mov dword ptr [eax], 0x458F30
        }
        c.eax = R32(c.esp + 0x10u);  // 005120BB mov eax, [esp+0x10]
        if (c.eax != 0) {  // 005120C1 jz 0x005120C9
            W32(c.eax, 0x0u);  // 005120C3 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 005120C9 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_00511A20;  // 005120CF jz 0x00511A20
        W32(c.eax, 0x458EC0u);  // 005120D5 mov dword ptr [eax], 0x458EC0
        return Ret(c);  // 005120DB ret
    }
    if (c.eax == 0x30248704u) goto loc_00511991;  // 005120E1 jz 0x00511991
    zf = c.eax == 0x31AAF853u;  // 005120E7 cmp eax, 0x31AAF853
    goto loc_00511B23;  // 005120EC jmp 0x00511B23
loc_005120F1:
    if (c.eax > 0x65A4B507u) goto loc_0051248D;  // 005120F6 jnbe 0x0051248D
    if (c.eax == 0x65A4B507u) goto loc_00511C46;  // 005120FC jz 0x00511C46
    if (c.eax > 0x4CED49F6u) goto loc_0051229B;  // 00512107 jnbe 0x0051229B
    if (c.eax == 0x4CED49F6u) goto loc_005118F4;  // 0051210D jz 0x005118F4
    if (c.eax > 0x3FD9BE84u) goto loc_005121F9;  // 00512118 jnbe 0x005121F9
    if (c.eax == 0x3FD9BE84u) goto loc_00511C46;  // 0051211E jz 0x00511C46
    if (c.eax <= 0x380A75C4u) {  // 00512129 jnbe 0x0051217E
        if (c.eax == 0x380A75C4u) goto loc_005119E8;  // 0051212B jz 0x005119E8
        if (c.eax <= 0x34314719u) {  // 00512136 jnbe 0x0051215E
            if (c.eax == 0x34314719u) goto loc_00511B6C;  // 00512138 jz 0x00511B6C
            if (c.eax == 0x32292CF8u) goto loc_005119E8;  // 00512143 jz 0x005119E8
            if (c.eax == 0x33197128u) goto loc_00513065;  // 0051214E jz 0x00513065
            zf = c.eax == 0x33A4EA6Cu;  // 00512154 cmp eax, 0x33A4EA6C
            goto loc_005119E6;  // 00512159 jmp 0x005119E6
        }
        if (c.eax == 0x358AD77Bu) goto loc_00511C46;  // 00512163 jz 0x00511C46
        if (c.eax == 0x35EE66AFu) goto loc_00511D53;  // 0051216E jz 0x00511D53
        zf = c.eax == 0x35F3ABC6u;  // 00512174 cmp eax, 0x35F3ABC6
        goto loc_0051305F;  // 00512179 jmp 0x0051305F
    }
    if (c.eax > 0x3BFCF651u) goto loc_005121E4;  // 00512183 jnbe 0x005121E4
    if (c.eax == 0x3BFCF651u) goto loc_00513065;  // 00512185 jz 0x00513065
    if (c.eax == 0x384AD510u) goto loc_005121A7;  // 00512190 jz 0x005121A7
    if (c.eax == 0x3873520Au) goto loc_00511D53;  // 00512197 jz 0x00511D53
    zf = c.eax == 0x3B666AE2u;  // 0051219D cmp eax, 0x3B666AE2
    goto loc_00511B23;  // 005121A2 jmp 0x00511B23
loc_005121A7:
    c.eax = R32(c.esp + 0x8u);  // 005121A7 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005121AD jz 0x005121B5
        W32(c.eax, 0x0u);  // 005121AF mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 005121B5 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005121BB jz 0x005121C3
        W32(c.eax, 0x458F30u);  // 005121BD mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 005121C3 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005121C9 jz 0x005121D1
        W32(c.eax, 0x0u);  // 005121CB mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005121D1 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 005121D7 jz 0x00511A20
    W32(c.eax, 0x458EC0u);  // 005121DD mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 005121E3 ret
loc_005121E4:
    if (c.eax == 0x3D130364u) goto loc_00511991;  // 005121E9 jz 0x00511991
    zf = c.eax == 0x3DBA7DEAu;  // 005121EF cmp eax, 0x3DBA7DEA
    goto loc_00511D4D;  // 005121F4 jmp 0x00511D4D
loc_005121F9:
    if (c.eax > 0x484FD687u) goto loc_00512259;  // 005121FE jnbe 0x00512259
    if (c.eax == 0x484FD687u) goto loc_005119E8;  // 00512200 jz 0x005119E8
    if (c.eax <= 0x42F377F3u) {  // 0051220B jnbe 0x00512233
        if (c.eax == 0x42F377F3u) goto loc_00511C46;  // 0051220D jz 0x00511C46
        if (c.eax == 0x41A569D7u) goto loc_00511D53;  // 00512218 jz 0x00511D53
        if (c.eax == 0x41A849D7u) goto loc_00513065;  // 00512223 jz 0x00513065
        zf = c.eax == 0x4225D5C5u;  // 00512229 cmp eax, 0x4225D5C5
        goto loc_00511B23;  // 0051222E jmp 0x00511B23
    }
    if (c.eax == 0x460BF109u) goto loc_005119E8;  // 00512238 jz 0x005119E8
    if (c.eax == 0x46861906u) goto loc_00513065;  // 00512243 jz 0x00513065
    zf = c.eax == 0x474F5086u;  // 00512249 cmp eax, 0x474F5086
loc_0051224E:
    if (!zf) goto loc_00511A20;  // 0051224E jnz 0x00511A20
    goto loc_00511A68;  // 00512254 jmp 0x00511A68
loc_00512259:
    if (c.eax <= 0x4C5A47B9u) {  // 0051225E jnbe 0x00512286
        if (c.eax == 0x4C5A47B9u) goto loc_005119E8;  // 00512260 jz 0x005119E8
        if (c.eax == 0x4A3B5A6Cu) goto loc_005119E8;  // 0051226B jz 0x005119E8
        if (c.eax == 0x4AF51227u) goto loc_005119E8;  // 00512276 jz 0x005119E8
        zf = c.eax == 0x4B1FAFE5u;  // 0051227C cmp eax, 0x4B1FAFE5
        goto loc_005119E6;  // 00512281 jmp 0x005119E6
    }
    if (c.eax == 0x4C7E3571u) goto loc_005119E8;  // 0051228B jz 0x005119E8
    zf = c.eax == 0x4C9E9556u;  // 00512291 cmp eax, 0x4C9E9556
    goto loc_00511B23;  // 00512296 jmp 0x00511B23
loc_0051229B:
    if (c.eax > 0x59CB9DD1u) goto loc_005123BE;  // 005122A0 jnbe 0x005123BE
    if (c.eax == 0x59CB9DD1u) goto loc_00511C46;  // 005122A6 jz 0x00511C46
    if (c.eax > 0x54E90118u) goto loc_0051237C;  // 005122B1 jnbe 0x0051237C
    if (c.eax == 0x54E90118u) goto loc_005119E8;  // 005122B7 jz 0x005119E8
    if (c.eax <= 0x4FCDC42Eu) {  // 005122C2 jnbe 0x00512323
        if (c.eax != 0x4FCDC42Eu) {  // 005122C4 jz 0x005122E6
            if (c.eax == 0x4D917BA7u) goto loc_005119E8;  // 005122CB jz 0x005119E8
            if (c.eax == 0x4DE32B74u) goto loc_00511C46;  // 005122D6 jz 0x00511C46
            zf = c.eax == 0x4F7C0A56u;  // 005122DC cmp eax, 0x4F7C0A56
            goto loc_0051282E;  // 005122E1 jmp 0x0051282E
        }
        c.eax = R32(c.esp + 0x8u);  // 005122E6 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 005122EC jz 0x005122F4
            W32(c.eax, 0x0u);  // 005122EE mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 005122F4 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 005122FA jz 0x00512302
            W32(c.eax, 0x4E9BC0u);  // 005122FC mov dword ptr [eax], 0x4E9BC0
        }
        c.eax = R32(c.esp + 0x10u);  // 00512302 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 00512308 jz 0x00512310
            W32(c.eax, 0x0u);  // 0051230A mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 00512310 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_00511A20;  // 00512316 jz 0x00511A20
        W32(c.eax, 0x4E9AA0u);  // 0051231C mov dword ptr [eax], 0x4E9AA0
        return Ret(c);  // 00512322 ret
    }
    if (c.eax == 0x512D9463u) goto loc_0051233F;  // 00512328 jz 0x0051233F
    if (c.eax == 0x515816FAu) goto loc_00511D53;  // 0051232F jz 0x00511D53
    zf = c.eax == 0x521B4BF0u;  // 00512335 cmp eax, 0x521B4BF0
    goto loc_005119E6;  // 0051233A jmp 0x005119E6
loc_0051233F:
    c.eax = R32(c.esp + 0x8u);  // 0051233F mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00512345 jz 0x0051234D
        W32(c.eax, 0x0u);  // 00512347 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0051234D mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00512353 jz 0x0051235B
        W32(c.eax, 0x45E1B0u);  // 00512355 mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 0051235B mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00512361 jz 0x00512369
        W32(c.eax, 0x0u);  // 00512363 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00512369 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 0051236F jz 0x00511A20
    W32(c.eax, 0x45E330u);  // 00512375 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 0051237B ret
loc_0051237C:
    if (c.eax <= 0x56AED3DAu) {  // 00512381 jnbe 0x005123A9
        if (c.eax == 0x56AED3DAu) goto loc_005119E8;  // 00512383 jz 0x005119E8
        if (c.eax == 0x552CFCABu) goto loc_00511B6C;  // 0051238E jz 0x00511B6C
        if (c.eax == 0x5553515Du) goto loc_00511B29;  // 00512399 jz 0x00511B29
        zf = c.eax == 0x55576ED6u;  // 0051239F cmp eax, 0x55576ED6
        goto loc_0051305F;  // 005123A4 jmp 0x0051305F
    }
    if (c.eax == 0x58489939u) goto loc_00513065;  // 005123AE jz 0x00513065
    zf = c.eax == 0x599FDCF6u;  // 005123B4 cmp eax, 0x599FDCF6
    goto loc_005119E6;  // 005123B9 jmp 0x005119E6
loc_005123BE:
    if (c.eax <= 0x60A41C54u) {  // 005123C3 jnbe 0x0051240D
        if (c.eax == 0x60A41C54u) goto loc_005119E8;  // 005123C5 jz 0x005119E8
        if (c.eax <= 0x60046515u) {  // 005123D0 jnbe 0x005123F8
            if (c.eax == 0x60046515u) goto loc_005119E8;  // 005123D2 jz 0x005119E8
            if (c.eax == 0x5CD3D8B8u) goto loc_005119E8;  // 005123DD jz 0x005119E8
            if (c.eax == 0x5E1A2A0Cu) goto loc_005119E8;  // 005123E8 jz 0x005119E8
            zf = c.eax == 0x5F01D656u;  // 005123EE cmp eax, 0x5F01D656
            goto loc_005119E6;  // 005123F3 jmp 0x005119E6
        }
        if (c.eax == 0x602384D4u) goto loc_00511B6C;  // 005123FD jz 0x00511B6C
        zf = c.eax == 0x6067ECE3u;  // 00512403 cmp eax, 0x6067ECE3
        goto loc_005119E6;  // 00512408 jmp 0x005119E6
    }
    if (c.eax <= 0x644536D0u) {  // 00512412 jnbe 0x0051243A
        if (c.eax == 0x644536D0u) goto loc_005119E8;  // 00512414 jz 0x005119E8
        if (c.eax == 0x60D7DF22u) goto loc_005119E8;  // 0051241F jz 0x005119E8
        if (c.eax == 0x62271501u) goto loc_005119E8;  // 0051242A jz 0x005119E8
        zf = c.eax == 0x629AFC27u;  // 00512430 cmp eax, 0x629AFC27
        goto loc_005119E6;  // 00512435 jmp 0x005119E6
    }
    if (c.eax == 0x64D387A6u) goto loc_00513065;  // 0051243F jz 0x00513065
    zf = c.eax == 0x65637EE2u;  // 00512445 cmp eax, 0x65637EE2
loc_0051244A:
    if (!zf) goto loc_00511A20;  // 0051244A jnz 0x00511A20
loc_00512450:
    c.eax = R32(c.esp + 0x8u);  // 00512450 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00512456 jz 0x0051245E
        W32(c.eax, 0x0u);  // 00512458 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0051245E mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00512464 jz 0x0051246C
        W32(c.eax, 0x458F30u);  // 00512466 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0051246C mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00512472 jz 0x0051247A
        W32(c.eax, 0x0u);  // 00512474 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0051247A mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 00512480 jz 0x00511A20
    W32(c.eax, 0x458EC0u);  // 00512486 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0051248C ret
loc_0051248D:
    if (c.eax <= 0x764918AEu) {  // 00512492 jnbe 0x00512615
        if (c.eax == 0x764918AEu) goto loc_00511C46;  // 00512498 jz 0x00511C46
        if (c.eax <= 0x6E62EEDDu) {  // 005124A3 jnbe 0x00512584
            if (c.eax == 0x6E62EEDDu) goto loc_00511D53;  // 005124A9 jz 0x00511D53
            if (c.eax <= 0x6A80EC39u) {  // 005124B4 jnbe 0x00512509
                if (c.eax == 0x6A80EC39u) goto loc_00511D53;  // 005124B6 jz 0x00511D53
                if (c.eax <= 0x66DB43F0u) {  // 005124C1 jnbe 0x005124E9
                    if (c.eax == 0x66DB43F0u) goto loc_00511D53;  // 005124C3 jz 0x00511D53
                    if (c.eax == 0x6671D055u) goto loc_00511B29;  // 005124CE jz 0x00511B29
                    if (c.eax == 0x66973BEEu) goto loc_00511991;  // 005124D9 jz 0x00511991
                    zf = c.eax == 0x66A44409u;  // 005124DF cmp eax, 0x66A44409
                    goto loc_0051198B;  // 005124E4 jmp 0x0051198B
                }
                if (c.eax == 0x677E856Bu) goto loc_0051233F;  // 005124EE jz 0x0051233F
                if (c.eax == 0x682EA6E9u) goto loc_00511991;  // 005124F9 jz 0x00511991
                zf = c.eax == 0x6937C3B9u;  // 005124FF cmp eax, 0x6937C3B9
                goto loc_00511D4D;  // 00512504 jmp 0x00511D4D
            }
            if (c.eax <= 0x6CFAD87Au) {  // 0051250E jnbe 0x0051256F
                if (c.eax == 0x6CFAD87Au) goto loc_00513065;  // 00512510 jz 0x00513065
                if (c.eax != 0x6BD99ABBu) {  // 0051251B jz 0x00512532
                    if (c.eax == 0x6C663E5Fu) goto loc_00511D53;  // 00512522 jz 0x00511D53
                    zf = c.eax == 0x6C663F49u;  // 00512528 cmp eax, 0x6C663F49
                    goto loc_00511D4D;  // 0051252D jmp 0x00511D4D
                }
                c.eax = R32(c.esp + 0x8u);  // 00512532 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00512538 jz 0x00512540
                    W32(c.eax, 0x0u);  // 0051253A mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00512540 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00512546 jz 0x0051254E
                    W32(c.eax, 0x458F30u);  // 00512548 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 0051254E mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00512554 jz 0x0051255C
                    W32(c.eax, 0x0u);  // 00512556 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 0051255C mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_00511A20;  // 00512562 jz 0x00511A20
                W32(c.eax, 0x458EC0u);  // 00512568 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 0051256E ret
            }
            if (c.eax == 0x6D482943u) goto loc_00513065;  // 00512574 jz 0x00513065
            zf = c.eax == 0x6DCB7C56u;  // 0051257A cmp eax, 0x6DCB7C56
            goto loc_0051224E;  // 0051257F jmp 0x0051224E
        }
        if (c.eax <= 0x72E59FFDu) {  // 00512589 jnbe 0x005125D3
            if (c.eax == 0x72E59FFDu) goto loc_00511C46;  // 0051258B jz 0x00511C46
            if (c.eax <= 0x70C2E5BBu) {  // 00512596 jnbe 0x005125BE
                if (c.eax == 0x70C2E5BBu) goto loc_005119E8;  // 00512598 jz 0x005119E8
                if (c.eax == 0x6E688ECDu) goto loc_00511B29;  // 005125A3 jz 0x00511B29
                if (c.eax == 0x6F631B0Eu) goto loc_00511C46;  // 005125AE jz 0x00511C46
                zf = c.eax == 0x6FF72745u;  // 005125B4 cmp eax, 0x6FF72745
                goto loc_00512D3F;  // 005125B9 jmp 0x00512D3F
            }
            if (c.eax == 0x7212D405u) goto loc_005119E8;  // 005125C3 jz 0x005119E8
            zf = c.eax == 0x7212D513u;  // 005125C9 cmp eax, 0x7212D513
            goto loc_005119E6;  // 005125CE jmp 0x005119E6
        }
        if (c.eax <= 0x7599373Du) {  // 005125D8 jnbe 0x00512600
            if (c.eax == 0x7599373Du) goto loc_005119E8;  // 005125DA jz 0x005119E8
            if (c.eax == 0x73623F0Du) goto loc_005119E8;  // 005125E5 jz 0x005119E8
            if (c.eax == 0x747CDE6Cu) goto loc_005119E8;  // 005125F0 jz 0x005119E8
            zf = c.eax == 0x75545F54u;  // 005125F6 cmp eax, 0x75545F54
            goto loc_0051305F;  // 005125FB jmp 0x0051305F
        }
        if (c.eax == 0x75C85F71u) goto loc_00511B6C;  // 00512605 jz 0x00511B6C
        zf = c.eax == 0x75F8CAEAu;  // 0051260B cmp eax, 0x75F8CAEA
        goto loc_0051305F;  // 00512610 jmp 0x0051305F
    }
    if (c.eax <= 0x7BC62F6Eu) {  // 0051261A jnbe 0x005126C2
        if (c.eax == 0x7BC62F6Eu) goto loc_00511C46;  // 00512620 jz 0x00511C46
        if (c.eax <= 0x788065EBu) {  // 0051262B jnbe 0x00512680
            if (c.eax == 0x788065EBu) goto loc_00511B6C;  // 0051262D jz 0x00511B6C
            if (c.eax <= 0x77749BE9u) {  // 00512638 jnbe 0x00512660
                if (c.eax == 0x77749BE9u) goto loc_005119E8;  // 0051263A jz 0x005119E8
                if (c.eax == 0x766FE577u) goto loc_00511D53;  // 00512645 jz 0x00511D53
                if (c.eax == 0x77123C0Fu) goto loc_005119E8;  // 00512650 jz 0x005119E8
                zf = c.eax == 0x77123D19u;  // 00512656 cmp eax, 0x77123D19
                goto loc_005119E6;  // 0051265B jmp 0x005119E6
            }
            if (c.eax == 0x7790B9A1u) goto loc_005119E8;  // 00512665 jz 0x005119E8
            if (c.eax == 0x77F1E6FAu) goto loc_005119E8;  // 00512670 jz 0x005119E8
            zf = c.eax == 0x78063481u;  // 00512676 cmp eax, 0x78063481
            goto loc_005119E6;  // 0051267B jmp 0x005119E6
        }
        if (c.eax <= 0x7AEB941Au) {  // 00512685 jnbe 0x005126AD
            if (c.eax == 0x7AEB941Au) goto loc_00512D45;  // 00512687 jz 0x00512D45
            if (c.eax == 0x7954A99Eu) goto loc_005119E8;  // 00512692 jz 0x005119E8
            if (c.eax == 0x7A6BF1DDu) goto loc_00513065;  // 0051269D jz 0x00513065
            zf = c.eax == 0x7AB1FDF4u;  // 005126A3 cmp eax, 0x7AB1FDF4
            goto loc_005119E6;  // 005126A8 jmp 0x005119E6
        }
        if (c.eax == 0x7B1E85BAu) goto loc_005119E8;  // 005126B2 jz 0x005119E8
        zf = c.eax == 0x7B74EA2Fu;  // 005126B8 cmp eax, 0x7B74EA2F
        goto loc_005119E6;  // 005126BD jmp 0x005119E6
    }
    if (c.eax <= 0x8035694Du) {  // 005126C7 jnbe 0x00512711
        if (c.eax == 0x8035694Du) goto loc_00513065;  // 005126C9 jz 0x00513065
        if (c.eax <= 0x7FA1FC35u) {  // 005126D4 jnbe 0x005126FC
            if (c.eax == 0x7FA1FC35u) goto loc_005119E8;  // 005126D6 jz 0x005119E8
            if (c.eax == 0x7C52AC8Eu) goto loc_00513065;  // 005126E1 jz 0x00513065
            if (c.eax == 0x7D9F2C49u) goto loc_00511B29;  // 005126EC jz 0x00511B29
            zf = c.eax == 0x7F3C9F90u;  // 005126F2 cmp eax, 0x7F3C9F90
            goto loc_005119E6;  // 005126F7 jmp 0x005119E6
        }
        if (c.eax == 0x8007A3D3u) goto loc_00513065;  // 00512701 jz 0x00513065
        zf = c.eax == 0x801B0287u;  // 00512707 cmp eax, 0x801B0287
        goto loc_00511B66;  // 0051270C jmp 0x00511B66
    }
    if (c.eax <= 0x80B65181u) {  // 00512716 jnbe 0x0051273E
        if (c.eax == 0x80B65181u) goto loc_005119E8;  // 00512718 jz 0x005119E8
        if (c.eax == 0x8064B64Fu) goto loc_00513065;  // 00512723 jz 0x00513065
        if (c.eax == 0x80658B23u) goto loc_005119E8;  // 0051272E jz 0x005119E8
        zf = c.eax == 0x807116C4u;  // 00512734 cmp eax, 0x807116C4
        goto loc_00511D4D;  // 00512739 jmp 0x00511D4D
    }
    if (c.eax == 0x80BDB846u) goto loc_00511B6C;  // 00512743 jz 0x00511B6C
    zf = c.eax == 0x80CAB64Fu;  // 00512749 cmp eax, 0x80CAB64F
    goto loc_005119E6;  // 0051274E jmp 0x005119E6
loc_00512753:
    if (c.eax > 0xBE149B8Cu) goto loc_00512D97;  // 00512758 jnbe 0x00512D97
    if (c.eax == 0xBE149B8Cu) goto loc_00511D53;  // 0051275E jz 0x00511D53
    if (c.eax > 0x9EF08B23u) goto loc_00512A88;  // 00512769 jnbe 0x00512A88
    if (c.eax == 0x9EF08B23u) goto loc_00512A4B;  // 0051276F jz 0x00512A4B
    if (c.eax > 0x93348A05u) goto loc_0051290D;  // 0051277A jnbe 0x0051290D
    if (c.eax == 0x93348A05u) goto loc_00511991;  // 00512780 jz 0x00511991
    if (c.eax > 0x871ACD84u) goto loc_00512871;  // 0051278B jnbe 0x00512871
    if (c.eax == 0x871ACD84u) goto loc_00511B6C;  // 00512791 jz 0x00511B6C
    if (c.eax <= 0x83048760u) {  // 0051279C jnbe 0x005127F1
        if (c.eax == 0x83048760u) goto loc_00513065;  // 0051279E jz 0x00513065
        if (c.eax <= 0x8166D37Cu) {  // 005127A9 jnbe 0x005127D1
            if (c.eax == 0x8166D37Cu) goto loc_00511D53;  // 005127AB jz 0x00511D53
            if (c.eax == 0x8109A0A9u) goto loc_005119E8;  // 005127B6 jz 0x005119E8
            if (c.eax == 0x810BB259u) goto loc_005119E8;  // 005127C1 jz 0x005119E8
            zf = c.eax == 0x8135A338u;  // 005127C7 cmp eax, 0x8135A338
            goto loc_005119E6;  // 005127CC jmp 0x005119E6
        }
        if (c.eax == 0x8177124Fu) goto loc_005119E8;  // 005127D6 jz 0x005119E8
        if (c.eax == 0x81EA0DD3u) goto loc_00513065;  // 005127E1 jz 0x00513065
        zf = c.eax == 0x81F1FDCBu;  // 005127E7 cmp eax, 0x81F1FDCB
        goto loc_005130DC;  // 005127EC jmp 0x005130DC
    }
    if (c.eax <= 0x846E4EEAu) {  // 005127F6 jnbe 0x0051281E
        if (c.eax == 0x846E4EEAu) goto loc_00512D45;  // 005127F8 jz 0x00512D45
        if (c.eax == 0x838D6A89u) goto loc_00511D53;  // 00512803 jz 0x00511D53
        if (c.eax == 0x83CCAF2Au) goto loc_00511B6C;  // 0051280E jz 0x00511B6C
        zf = c.eax == 0x846E35F4u;  // 00512814 cmp eax, 0x846E35F4
        goto loc_005119E6;  // 00512819 jmp 0x005119E6
    }
    if (c.eax == 0x8473DD9Du) goto loc_005119E8;  // 00512823 jz 0x005119E8
    zf = c.eax == 0x85644AAAu;  // 00512829 cmp eax, 0x85644AAA
loc_0051282E:
    if (!zf) goto loc_00511A20;  // 0051282E jnz 0x00511A20
loc_00512834:
    c.eax = R32(c.esp + 0x8u);  // 00512834 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0051283A jz 0x00512842
        W32(c.eax, 0x0u);  // 0051283C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00512842 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00512848 jz 0x00512850
        W32(c.eax, 0x45D030u);  // 0051284A mov dword ptr [eax], 0x45D030
    }
    c.eax = R32(c.esp + 0x10u);  // 00512850 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00512856 jz 0x0051285E
        W32(c.eax, 0x0u);  // 00512858 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0051285E mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 00512864 jz 0x00511A20
    W32(c.eax, 0x45E330u);  // 0051286A mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00512870 ret
loc_00512871:
    if (c.eax <= 0x8BBF13FEu) {  // 00512876 jnbe 0x005128CB
        if (c.eax == 0x8BBF13FEu) goto loc_005119E8;  // 00512878 jz 0x005119E8
        if (c.eax <= 0x8903EF3Cu) {  // 00512883 jnbe 0x005128AB
            if (c.eax == 0x8903EF3Cu) goto loc_00511B6C;  // 00512885 jz 0x00511B6C
            if (c.eax == 0x872C50BFu) goto loc_005119E8;  // 00512890 jz 0x005119E8
            if (c.eax == 0x88260B0Du) goto loc_00511B6C;  // 0051289B jz 0x00511B6C
            zf = c.eax == 0x88C31FB5u;  // 005128A1 cmp eax, 0x88C31FB5
            goto loc_005119E6;  // 005128A6 jmp 0x005119E6
        }
        if (c.eax == 0x8969D6D6u) goto loc_005118F4;  // 005128B0 jz 0x005118F4
        if (c.eax == 0x8B05303Fu) goto loc_00512D45;  // 005128BB jz 0x00512D45
        zf = c.eax == 0x8BBE4822u;  // 005128C1 cmp eax, 0x8BBE4822
        goto loc_005119E6;  // 005128C6 jmp 0x005119E6
    }
    if (c.eax <= 0x900ED884u) {  // 005128D0 jnbe 0x005128F8
        if (c.eax == 0x900ED884u) goto loc_005119E8;  // 005128D2 jz 0x005119E8
        if (c.eax == 0x8C05EF86u) goto loc_005119E8;  // 005128DD jz 0x005119E8
        if (c.eax == 0x8CB5047Au) goto loc_00511C46;  // 005128E8 jz 0x00511C46
        zf = c.eax == 0x8EF2AD7Cu;  // 005128EE cmp eax, 0x8EF2AD7C
        goto loc_005119E6;  // 005128F3 jmp 0x005119E6
    }
    if (c.eax == 0x90E6CDC7u) goto loc_00511B29;  // 005128FD jz 0x00511B29
    zf = c.eax == 0x916AA46Cu;  // 00512903 cmp eax, 0x916AA46C
    goto loc_005119E6;  // 00512908 jmp 0x005119E6
loc_0051290D:
    if (c.eax <= 0x99CA82D7u) {  // 00512912 jnbe 0x005129BA
        if (c.eax == 0x99CA82D7u) goto loc_00513065;  // 00512918 jz 0x00513065
        if (c.eax <= 0x9716D8EDu) {  // 00512923 jnbe 0x00512978
            if (c.eax == 0x9716D8EDu) goto loc_00511C46;  // 00512925 jz 0x00511C46
            if (c.eax <= 0x94CE2DCBu) {  // 00512930 jnbe 0x00512958
                if (c.eax == 0x94CE2DCBu) goto loc_005119E8;  // 00512932 jz 0x005119E8
                if (c.eax == 0x93572AC3u) goto loc_00513065;  // 0051293D jz 0x00513065
                if (c.eax == 0x93655872u) goto loc_00511D53;  // 00512948 jz 0x00511D53
                zf = c.eax == 0x93C3CF6Cu;  // 0051294E cmp eax, 0x93C3CF6C
                goto loc_005119E6;  // 00512953 jmp 0x005119E6
            }
            if (c.eax == 0x95B9EDC3u) goto loc_005119E8;  // 0051295D jz 0x005119E8
            if (c.eax == 0x95EC6A8Du) goto loc_005119E8;  // 00512968 jz 0x005119E8
            zf = c.eax == 0x96F9883Fu;  // 0051296E cmp eax, 0x96F9883F
            goto loc_005119E6;  // 00512973 jmp 0x005119E6
        }
        if (c.eax <= 0x98B54D9Fu) {  // 0051297D jnbe 0x005129A5
            if (c.eax == 0x98B54D9Fu) goto loc_00511D53;  // 0051297F jz 0x00511D53
            if (c.eax == 0x976440C4u) goto loc_00513065;  // 0051298A jz 0x00513065
            if (c.eax == 0x97C730FDu) goto loc_00511C46;  // 00512995 jz 0x00511C46
            zf = c.eax == 0x97C82B3Du;  // 0051299B cmp eax, 0x97C82B3D
            goto loc_005119E6;  // 005129A0 jmp 0x005119E6
        }
        if (c.eax == 0x98D8D171u) goto loc_00511B6C;  // 005129AA jz 0x00511B6C
        zf = c.eax == 0x991CE6DCu;  // 005129B0 cmp eax, 0x991CE6DC
        goto loc_005119E6;  // 005129B5 jmp 0x005119E6
    }
    if (c.eax <= 0x9AF3E4C4u) {  // 005129BF jnbe 0x00512A09
        if (c.eax == 0x9AF3E4C4u) goto loc_00511991;  // 005129C1 jz 0x00511991
        if (c.eax <= 0x9A652FCDu) {  // 005129CC jnbe 0x005129F4
            if (c.eax == 0x9A652FCDu) goto loc_005119E8;  // 005129CE jz 0x005119E8
            if (c.eax == 0x99CB8902u) goto loc_005119E8;  // 005129D9 jz 0x005119E8
            if (c.eax == 0x99CCF0CCu) goto loc_005119E8;  // 005129E4 jz 0x005119E8
            zf = c.eax == 0x9A44DF1Eu;  // 005129EA cmp eax, 0x9A44DF1E
            goto loc_00511D4D;  // 005129EF jmp 0x00511D4D
        }
        if (c.eax == 0x9A7145F5u) goto loc_00511991;  // 005129F9 jz 0x00511991
        zf = c.eax == 0x9AEC9C1Au;  // 005129FF cmp eax, 0x9AEC9C1A
        goto loc_005119E6;  // 00512A04 jmp 0x005119E6
    }
    if (c.eax <= 0x9DC74345u) {  // 00512A0E jnbe 0x00512A36
        if (c.eax == 0x9DC74345u) goto loc_00511991;  // 00512A10 jz 0x00511991
        if (c.eax == 0x9C0E3C3Du) goto loc_005119E8;  // 00512A1B jz 0x005119E8
        if (c.eax == 0x9C1519ACu) goto loc_00513065;  // 00512A26 jz 0x00513065
        zf = c.eax == 0x9CAD0B77u;  // 00512A2C cmp eax, 0x9CAD0B77
        goto loc_005119E6;  // 00512A31 jmp 0x005119E6
    }
    if (c.eax == 0x9E8B61C4u) goto loc_00513065;  // 00512A3B jz 0x00513065
    zf = c.eax == 0x9ECCE58Au;  // 00512A41 cmp eax, 0x9ECCE58A
    goto loc_005118EE;  // 00512A46 jmp 0x005118EE
loc_00512A4B:
    c.eax = R32(c.esp + 0x8u);  // 00512A4B mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00512A51 jz 0x00512A59
        W32(c.eax, 0x0u);  // 00512A53 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00512A59 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00512A5F jz 0x00512A67
        W32(c.eax, 0x45E1B0u);  // 00512A61 mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 00512A67 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00512A6D jz 0x00512A75
        W32(c.eax, 0x0u);  // 00512A6F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00512A75 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 00512A7B jz 0x00511A20
    W32(c.eax, 0x45E330u);  // 00512A81 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00512A87 ret
loc_00512A88:
    if (c.eax <= 0xAEE61F94u) {  // 00512A8D jnbe 0x00512C1B
        if (c.eax == 0xAEE61F94u) goto loc_00513065;  // 00512A93 jz 0x00513065
        if (c.eax <= 0xA78B2C24u) {  // 00512A9E jnbe 0x00512B46
            if (c.eax == 0xA78B2C24u) goto loc_00512450;  // 00512AA4 jz 0x00512450
            if (c.eax <= 0xA22FA6BAu) {  // 00512AAF jnbe 0x00512B04
                if (c.eax == 0xA22FA6BAu) goto loc_00511D53;  // 00512AB1 jz 0x00511D53
                if (c.eax <= 0xA0A79061u) {  // 00512ABC jnbe 0x00512AE4
                    if (c.eax == 0xA0A79061u) goto loc_005119E8;  // 00512ABE jz 0x005119E8
                    if (c.eax == 0x9F19950Cu) goto loc_00513065;  // 00512AC9 jz 0x00513065
                    if (c.eax == 0xA027AABFu) goto loc_005119E8;  // 00512AD4 jz 0x005119E8
                    zf = c.eax == 0xA066A2F6u;  // 00512ADA cmp eax, 0xA066A2F6
                    goto loc_0051305F;  // 00512ADF jmp 0x0051305F
                }
                if (c.eax == 0xA171373Fu) goto loc_00511D53;  // 00512AE9 jz 0x00511D53
                if (c.eax == 0xA1763CC1u) goto loc_00513065;  // 00512AF4 jz 0x00513065
                zf = c.eax == 0xA1930943u;  // 00512AFA cmp eax, 0xA1930943
                goto loc_005119E6;  // 00512AFF jmp 0x005119E6
            }
            if (c.eax <= 0xA33A251Du) {  // 00512B09 jnbe 0x00512B31
                if (c.eax == 0xA33A251Du) goto loc_00511A68;  // 00512B0B jz 0x00511A68
                if (c.eax == 0xA264FBF5u) goto loc_00513065;  // 00512B16 jz 0x00513065
                if (c.eax == 0xA287DC52u) goto loc_00511B6C;  // 00512B21 jz 0x00511B6C
                zf = c.eax == 0xA31C116Eu;  // 00512B27 cmp eax, 0xA31C116E
                goto loc_005119E6;  // 00512B2C jmp 0x005119E6
            }
            if (c.eax == 0xA3B8E90Eu) goto loc_00511D53;  // 00512B36 jz 0x00511D53
            zf = c.eax == 0xA3D681E3u;  // 00512B3C cmp eax, 0xA3D681E3
            goto loc_0051305F;  // 00512B41 jmp 0x0051305F
        }
        if (c.eax <= 0xAC835695u) {  // 00512B4B jnbe 0x00512BA0
            if (c.eax == 0xAC835695u) goto loc_00511B6C;  // 00512B4D jz 0x00511B6C
            if (c.eax <= 0xAA35A0B5u) {  // 00512B58 jnbe 0x00512B80
                if (c.eax == 0xAA35A0B5u) goto loc_005119E8;  // 00512B5A jz 0x005119E8
                if (c.eax == 0xA7AD4A18u) goto loc_005119E8;  // 00512B65 jz 0x005119E8
                if (c.eax == 0xA8CD6CB7u) goto loc_005119E8;  // 00512B70 jz 0x005119E8
                zf = c.eax == 0xA8CE4655u;  // 00512B76 cmp eax, 0xA8CE4655
                goto loc_005119E6;  // 00512B7B jmp 0x005119E6
            }
            if (c.eax == 0xAA3CDDDEu) goto loc_00511B6C;  // 00512B85 jz 0x00511B6C
            if (c.eax == 0xAA7E54B7u) goto loc_005119E8;  // 00512B90 jz 0x005119E8
            zf = c.eax == 0xABC1DF0Au;  // 00512B96 cmp eax, 0xABC1DF0A
            goto loc_005119E6;  // 00512B9B jmp 0x005119E6
        }
        if (c.eax <= 0xAEAE4E0Bu) {  // 00512BA5 jnbe 0x00512C06
            if (c.eax != 0xAEAE4E0Bu) {  // 00512BA7 jz 0x00512BC9
                if (c.eax == 0xAC91E5FBu) goto loc_005119E8;  // 00512BAE jz 0x005119E8
                if (c.eax == 0xAD6D6FD5u) goto loc_005119E8;  // 00512BB9 jz 0x005119E8
                zf = c.eax == 0xAD8F34A0u;  // 00512BBF cmp eax, 0xAD8F34A0
                goto loc_005119E6;  // 00512BC4 jmp 0x005119E6
            }
            c.eax = R32(c.esp + 0x8u);  // 00512BC9 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00512BCF jz 0x00512BD7
                W32(c.eax, 0x0u);  // 00512BD1 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00512BD7 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 00512BDD jz 0x00512BE5
                W32(c.eax, 0x45E2D0u);  // 00512BDF mov dword ptr [eax], 0x45E2D0
            }
            c.eax = R32(c.esp + 0x10u);  // 00512BE5 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 00512BEB jz 0x00512BF3
                W32(c.eax, 0x0u);  // 00512BED mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00512BF3 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_00511A20;  // 00512BF9 jz 0x00511A20
            W32(c.eax, 0x45E330u);  // 00512BFF mov dword ptr [eax], 0x45E330
            return Ret(c);  // 00512C05 ret
        }
        if (c.eax == 0xAEB1527Du) goto loc_00511991;  // 00512C0B jz 0x00511991
        zf = c.eax == 0xAEE44119u;  // 00512C11 cmp eax, 0xAEE44119
        goto loc_0051244A;  // 00512C16 jmp 0x0051244A
    }
    if (c.eax <= 0xB5EF42C3u) {  // 00512C20 jnbe 0x00512CC8
        if (c.eax == 0xB5EF42C3u) goto loc_005119E8;  // 00512C26 jz 0x005119E8
        if (c.eax <= 0xB2F8556Fu) {  // 00512C31 jnbe 0x00512C86
            if (c.eax == 0xB2F8556Fu) goto loc_00511B6C;  // 00512C33 jz 0x00511B6C
            if (c.eax <= 0xB0996BDCu) {  // 00512C3E jnbe 0x00512C66
                if (c.eax == 0xB0996BDCu) goto loc_005118F4;  // 00512C40 jz 0x005118F4
                if (c.eax == 0xAF6FD78Fu) goto loc_00511B29;  // 00512C4B jz 0x00511B29
                if (c.eax == 0xAFF32D79u) goto loc_00513065;  // 00512C56 jz 0x00513065
                zf = c.eax == 0xAFF9C3B8u;  // 00512C5C cmp eax, 0xAFF9C3B8
                goto loc_00511D4D;  // 00512C61 jmp 0x00511D4D
            }
            if (c.eax == 0xB13F0C5Eu) goto loc_00513065;  // 00512C6B jz 0x00513065
            if (c.eax == 0xB1812439u) goto loc_00511991;  // 00512C76 jz 0x00511991
            zf = c.eax == 0xB217897Fu;  // 00512C7C cmp eax, 0xB217897F
            goto loc_00512D3F;  // 00512C81 jmp 0x00512D3F
        }
        if (c.eax <= 0xB42C3B83u) {  // 00512C8B jnbe 0x00512CB3
            if (c.eax == 0xB42C3B83u) goto loc_005119E8;  // 00512C8D jz 0x005119E8
            if (c.eax == 0xB31E91B0u) goto loc_005119E8;  // 00512C98 jz 0x005119E8
            if (c.eax == 0xB330B301u) goto loc_005119E8;  // 00512CA3 jz 0x005119E8
            zf = c.eax == 0xB3845CC4u;  // 00512CA9 cmp eax, 0xB3845CC4
            goto loc_00511D4D;  // 00512CAE jmp 0x00511D4D
        }
        if (c.eax == 0xB5B3A1F8u) goto loc_005119E8;  // 00512CB8 jz 0x005119E8
        zf = c.eax == 0xB5EA7CDFu;  // 00512CBE cmp eax, 0xB5EA7CDF
        goto loc_005119E6;  // 00512CC3 jmp 0x005119E6
    }
    if (c.eax <= 0xB89AEC99u) {  // 00512CCD jnbe 0x00512D17
        if (c.eax == 0xB89AEC99u) goto loc_00512834;  // 00512CCF jz 0x00512834
        if (c.eax <= 0xB7F3F874u) {  // 00512CDA jnbe 0x00512D02
            if (c.eax == 0xB7F3F874u) goto loc_00511C46;  // 00512CDC jz 0x00511C46
            if (c.eax == 0xB61A7388u) goto loc_005119E8;  // 00512CE7 jz 0x005119E8
            if (c.eax == 0xB66101F1u) goto loc_005119E8;  // 00512CF2 jz 0x005119E8
            zf = c.eax == 0xB6ABDC5Eu;  // 00512CF8 cmp eax, 0xB6ABDC5E
            goto loc_0051305F;  // 00512CFD jmp 0x0051305F
        }
        if (c.eax == 0xB873524Fu) goto loc_00511D53;  // 00512D07 jz 0x00511D53
        zf = c.eax == 0xB8826C68u;  // 00512D0D cmp eax, 0xB8826C68
        goto loc_005119E6;  // 00512D12 jmp 0x005119E6
    }
    if (c.eax > 0xBAD1EF6Du) goto loc_00512D82;  // 00512D1C jnbe 0x00512D82
    if (c.eax == 0xBAD1EF6Du) goto loc_00511C46;  // 00512D1E jz 0x00511C46
    if (c.eax == 0xB8E86881u) goto loc_00511991;  // 00512D29 jz 0x00511991
    if (c.eax == 0xB8EAFADDu) goto loc_00513065;  // 00512D34 jz 0x00513065
    zf = c.eax == 0xB9766E80u;  // 00512D3A cmp eax, 0xB9766E80
loc_00512D3F:
    if (!zf) goto loc_00511A20;  // 00512D3F jnz 0x00511A20
loc_00512D45:
    c.eax = R32(c.esp + 0x8u);  // 00512D45 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00512D4B jz 0x00512D53
        W32(c.eax, 0x0u);  // 00512D4D mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00512D53 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00512D59 jz 0x00512D61
        W32(c.eax, 0x458E40u);  // 00512D5B mov dword ptr [eax], 0x458E40
    }
    c.eax = R32(c.esp + 0x10u);  // 00512D61 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00512D67 jz 0x00512D6F
        W32(c.eax, 0x0u);  // 00512D69 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00512D6F mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 00512D75 jz 0x00511A20
    W32(c.eax, 0x458F20u);  // 00512D7B mov dword ptr [eax], 0x458F20
    return Ret(c);  // 00512D81 ret
loc_00512D82:
    if (c.eax == 0xBB50E708u) goto loc_00511C46;  // 00512D87 jz 0x00511C46
    zf = c.eax == 0xBB86CAB1u;  // 00512D8D cmp eax, 0xBB86CAB1
    goto loc_005119E6;  // 00512D92 jmp 0x005119E6
loc_00512D97:
    if (c.eax > 0xDE71049Du) goto loc_005130FC;  // 00512D9C jnbe 0x005130FC
    if (c.eax == 0xDE71049Du) goto loc_005119E8;  // 00512DA2 jz 0x005119E8
    if (c.eax <= 0xCBFFAC0Du) {  // 00512DAD jnbe 0x00512F7C
        if (c.eax == 0xCBFFAC0Du) goto loc_00511C46;  // 00512DB3 jz 0x00511C46
        if (c.eax <= 0xC4813666u) {  // 00512DBE jnbe 0x00512EA3
            if (c.eax != 0xC4813666u) {  // 00512DC4 jz 0x00512E66
                if (c.eax <= 0xC0F54BD1u) {  // 00512DCF jnbe 0x00512E24
                    if (c.eax == 0xC0F54BD1u) goto loc_00511B6C;  // 00512DD1 jz 0x00511B6C
                    if (c.eax <= 0xBF9DC6E4u) {  // 00512DDC jnbe 0x00512E04
                        if (c.eax == 0xBF9DC6E4u) goto loc_005119E8;  // 00512DDE jz 0x005119E8
                        if (c.eax == 0xBE5F9A9Fu) goto loc_005119E8;  // 00512DE9 jz 0x005119E8
                        if (c.eax == 0xBE944753u) goto loc_00511B6C;  // 00512DF4 jz 0x00511B6C
                        zf = c.eax == 0xBF1ECAAAu;  // 00512DFA cmp eax, 0xBF1ECAAA
                        goto loc_0051305F;  // 00512DFF jmp 0x0051305F
                    }
                    if (c.eax == 0xBFC60F36u) goto loc_00511C46;  // 00512E09 jz 0x00511C46
                    if (c.eax == 0xC07C63AAu) goto loc_005119E8;  // 00512E14 jz 0x005119E8
                    zf = c.eax == 0xC0BB2676u;  // 00512E1A cmp eax, 0xC0BB2676
                    goto loc_00511B66;  // 00512E1F jmp 0x00511B66
                }
                if (c.eax <= 0xC25F482Cu) {  // 00512E29 jnbe 0x00512E51
                    if (c.eax == 0xC25F482Cu) goto loc_00513065;  // 00512E2B jz 0x00513065
                    if (c.eax == 0xC0F54BD2u) goto loc_00511B6C;  // 00512E36 jz 0x00511B6C
                    if (c.eax == 0xC0F54BD3u) goto loc_00511B6C;  // 00512E41 jz 0x00511B6C
                    zf = c.eax == 0xC0F54BD4u;  // 00512E47 cmp eax, 0xC0F54BD4
                    goto loc_00511B66;  // 00512E4C jmp 0x00511B66
                }
                if (c.eax == 0xC271A9CFu) goto loc_00513065;  // 00512E56 jz 0x00513065
                zf = c.eax == 0xC3F4BDFCu;  // 00512E5C cmp eax, 0xC3F4BDFC
                goto loc_0051244A;  // 00512E61 jmp 0x0051244A
            }
            c.eax = R32(c.esp + 0x8u);  // 00512E66 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00512E6C jz 0x00512E74
                W32(c.eax, 0x0u);  // 00512E6E mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00512E74 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 00512E7A jz 0x00512E82
                W32(c.eax, 0x458EF0u);  // 00512E7C mov dword ptr [eax], 0x458EF0
            }
            c.eax = R32(c.esp + 0x10u);  // 00512E82 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 00512E88 jz 0x00512E90
                W32(c.eax, 0x0u);  // 00512E8A mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00512E90 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_00511A20;  // 00512E96 jz 0x00511A20
            W32(c.eax, 0x458F20u);  // 00512E9C mov dword ptr [eax], 0x458F20
            return Ret(c);  // 00512EA2 ret
        }
        if (c.eax <= 0xC786FA48u) {  // 00512EA8 jnbe 0x00512F3A
            if (c.eax == 0xC786FA48u) goto loc_005119E8;  // 00512EAE jz 0x005119E8
            if (c.eax <= 0xC548BCB7u) {  // 00512EB9 jnbe 0x00512F1A
                if (c.eax == 0xC548BCB7u) goto loc_005118F4;  // 00512EBB jz 0x005118F4
                if (c.eax == 0xC4F429BAu) goto loc_00511B6C;  // 00512EC6 jz 0x00511B6C
                if (c.eax != 0xC511E266u) {  // 00512ED1 jz 0x00512EDD
                    zf = c.eax == 0xC51219A9u;  // 00512ED3 cmp eax, 0xC51219A9
                    goto loc_00511B23;  // 00512ED8 jmp 0x00511B23
                }
                c.eax = R32(c.esp + 0x8u);  // 00512EDD mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00512EE3 jz 0x00512EEB
                    W32(c.eax, 0x0u);  // 00512EE5 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00512EEB mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00512EF1 jz 0x00512EF9
                    W32(c.eax, 0x458F30u);  // 00512EF3 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 00512EF9 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00512EFF jz 0x00512F07
                    W32(c.eax, 0x0u);  // 00512F01 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 00512F07 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_00511A20;  // 00512F0D jz 0x00511A20
                W32(c.eax, 0x458EC0u);  // 00512F13 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 00512F19 ret
            }
            if (c.eax == 0xC54B0523u) goto loc_00511B6C;  // 00512F1F jz 0x00511B6C
            if (c.eax == 0xC5DC77E2u) goto loc_00511B6C;  // 00512F2A jz 0x00511B6C
            zf = c.eax == 0xC6C08C3Fu;  // 00512F30 cmp eax, 0xC6C08C3F
            goto loc_005119E6;  // 00512F35 jmp 0x005119E6
        }
        if (c.eax <= 0xC904BB71u) {  // 00512F3F jnbe 0x00512F67
            if (c.eax == 0xC904BB71u) goto loc_005119E8;  // 00512F41 jz 0x005119E8
            if (c.eax == 0xC8B638D8u) goto loc_00511D53;  // 00512F4C jz 0x00511D53
            if (c.eax == 0xC8B639CEu) goto loc_00511D53;  // 00512F57 jz 0x00511D53
            zf = c.eax == 0xC8CE86D6u;  // 00512F5D cmp eax, 0xC8CE86D6
            goto loc_00511B66;  // 00512F62 jmp 0x00511B66
        }
        if (c.eax == 0xCAEBA6A6u) goto loc_00511C46;  // 00512F6C jz 0x00511C46
        zf = c.eax == 0xCBFBA6D8u;  // 00512F72 cmp eax, 0xCBFBA6D8
        goto loc_005119E6;  // 00512F77 jmp 0x005119E6
    }
    if (c.eax <= 0xD70ABFB1u) {  // 00512F81 jnbe 0x00513026
        if (c.eax == 0xD70ABFB1u) goto loc_00513065;  // 00512F87 jz 0x00513065
        if (c.eax <= 0xD1C52A4Fu) {  // 00512F92 jnbe 0x00512FE7
            if (c.eax == 0xD1C52A4Fu) goto loc_00513065;  // 00512F94 jz 0x00513065
            if (c.eax <= 0xCD84C908u) {  // 00512F9F jnbe 0x00512FC7
                if (c.eax == 0xCD84C908u) goto loc_005119E8;  // 00512FA1 jz 0x005119E8
                if (c.eax == 0xCC043125u) goto loc_00511B29;  // 00512FAC jz 0x00511B29
                if (c.eax == 0xCC045C84u) goto loc_00512D45;  // 00512FB7 jz 0x00512D45
                zf = c.eax == 0xCC2BACA1u;  // 00512FBD cmp eax, 0xCC2BACA1
                goto loc_0051305F;  // 00512FC2 jmp 0x0051305F
            }
            if (c.eax == 0xCE29C482u) goto loc_005119E8;  // 00512FCC jz 0x005119E8
            if (c.eax == 0xCE8A66F4u) goto loc_00511D53;  // 00512FD7 jz 0x00511D53
            zf = c.eax == 0xCF1E52A5u;  // 00512FDD cmp eax, 0xCF1E52A5
            goto loc_00511B23;  // 00512FE2 jmp 0x00511B23
        }
        if (c.eax <= 0xD57E151Du) {  // 00512FEC jnbe 0x00513014
            if (c.eax == 0xD57E151Du) goto loc_00511B6C;  // 00512FEE jz 0x00511B6C
            if (c.eax == 0xD4133AF2u) goto loc_005119E8;  // 00512FF9 jz 0x005119E8
            if (c.eax == 0xD50635C7u) goto loc_00511B6C;  // 00513004 jz 0x00511B6C
            zf = c.eax == 0xD553F35Au;  // 0051300A cmp eax, 0xD553F35A
            goto loc_005119E6;  // 0051300F jmp 0x005119E6
        }
        if (c.eax == 0xD66DCF8Cu) goto loc_005119E8;  // 00513019 jz 0x005119E8
        zf = c.eax == 0xD6EAFAD9u;  // 0051301F cmp eax, 0xD6EAFAD9
        goto loc_0051305F;  // 00513024 jmp 0x0051305F
    }
    if (c.eax > 0xD952B5CFu) goto loc_005130B4;  // 0051302B jnbe 0x005130B4
    if (c.eax == 0xD952B5CFu) goto loc_00511B29;  // 00513031 jz 0x00511B29
    if (c.eax > 0xD8E13E71u) goto loc_005130A2;  // 0051303C jnbe 0x005130A2
    if (c.eax == 0xD8E13E71u) goto loc_00511B6C;  // 0051303E jz 0x00511B6C
    if (c.eax == 0xD82F7174u) goto loc_00511C46;  // 00513049 jz 0x00511C46
    if (c.eax == 0xD850F89Eu) goto loc_00512450;  // 00513054 jz 0x00512450
    zf = c.eax == 0xD8DBB2BBu;  // 0051305A cmp eax, 0xD8DBB2BB
loc_0051305F:
    if (!zf) goto loc_00511A20;  // 0051305F jnz 0x00511A20
loc_00513065:
    c.eax = R32(c.esp + 0x8u);  // 00513065 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0051306B jz 0x00513073
        W32(c.eax, 0x11EFC0u);  // 0051306D mov dword ptr [eax], 0x11EFC0
    }
    c.eax = R32(c.esp + 0xCu);  // 00513073 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00513079 jz 0x00513081
        W32(c.eax, 0x458E70u);  // 0051307B mov dword ptr [eax], 0x458E70
    }
    c.eax = R32(c.esp + 0x10u);  // 00513081 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00513087 jz 0x0051308F
        W32(c.eax, 0x11DAC0u);  // 00513089 mov dword ptr [eax], 0x11DAC0
    }
    c.eax = R32(c.esp + 0x14u);  // 0051308F mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_00511A20;  // 00513095 jz 0x00511A20
    W32(c.eax, 0x45BC10u);  // 0051309B mov dword ptr [eax], 0x45BC10
    return Ret(c);  // 005130A1 ret
loc_005130A2:
    if (c.eax == 0xD91B375Du) goto loc_00512D45;  // 005130A7 jz 0x00512D45
    zf = c.eax == 0xD91E5C5Bu;  // 005130AD cmp eax, 0xD91E5C5B
    goto loc_0051305F;  // 005130B2 jmp 0x0051305F
loc_005130B4:
    if (c.eax > 0xDD7E1820u) goto loc_005130E7;  // 005130B9 jnbe 0x005130E7
    if (c.eax == 0xDD7E1820u) goto loc_005119E8;  // 005130BB jz 0x005119E8
    if (c.eax == 0xDA24DBE7u) goto loc_00511B29;  // 005130C6 jz 0x00511B29
    if (c.eax == 0xDBCF23C0u) goto loc_00511B6C;  // 005130D1 jz 0x00511B6C
    zf = c.eax == 0xDCE273FBu;  // 005130D7 cmp eax, 0xDCE273FB
loc_005130DC:
    if (!zf) goto loc_00511A20;  // 005130DC jnz 0x00511A20
    goto loc_00511C46;  // 005130E2 jmp 0x00511C46
loc_005130E7:
    if (c.eax == 0xDDFA2C42u) goto loc_00511B6C;  // 005130EC jz 0x00511B6C
    zf = c.eax == 0xDE065107u;  // 005130F2 cmp eax, 0xDE065107
    goto loc_005119E6;  // 005130F7 jmp 0x005119E6
loc_005130FC:
    if (c.eax <= 0xEC099BBCu) {  // 00513101 jnbe 0x005132C5
        if (c.eax == 0xEC099BBCu) goto loc_00513065;  // 00513107 jz 0x00513065
        if (c.eax <= 0xE2C9CCDDu) {  // 00513112 jnbe 0x005131F7
            if (c.eax == 0xE2C9CCDDu) goto loc_005119E8;  // 00513118 jz 0x005119E8
            if (c.eax <= 0xE0E46B1Du) {  // 00513123 jnbe 0x005131B5
                if (c.eax == 0xE0E46B1Du) goto loc_00513065;  // 00513129 jz 0x00513065
                if (c.eax <= 0xDFE2186Cu) {  // 00513134 jnbe 0x0051315C
                    if (c.eax == 0xDFE2186Cu) goto loc_00513065;  // 00513136 jz 0x00513065
                    if (c.eax == 0xDECA7F50u) goto loc_005118F4;  // 00513141 jz 0x005118F4
                    if (c.eax == 0xDEDBF624u) goto loc_00511B6C;  // 0051314C jz 0x00511B6C
                    zf = c.eax == 0xDF09FD77u;  // 00513152 cmp eax, 0xDF09FD77
                    goto loc_00511D4D;  // 00513157 jmp 0x00511D4D
                }
                if (c.eax != 0xE057503Bu) {  // 00513161 jz 0x00513178
                    if (c.eax == 0xE0B632E1u) goto loc_00511991;  // 00513168 jz 0x00511991
                    zf = c.eax == 0xE0B632E2u;  // 0051316E cmp eax, 0xE0B632E2
                    goto loc_0051198B;  // 00513173 jmp 0x0051198B
                }
                c.eax = R32(c.esp + 0x8u);  // 00513178 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 0051317E jz 0x00513186
                    W32(c.eax, 0x0u);  // 00513180 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00513186 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 0051318C jz 0x00513194
                    W32(c.eax, 0x458F30u);  // 0051318E mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 00513194 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 0051319A jz 0x005131A2
                    W32(c.eax, 0x0u);  // 0051319C mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 005131A2 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_00511A20;  // 005131A8 jz 0x00511A20
                W32(c.eax, 0x458EC0u);  // 005131AE mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 005131B4 ret
            }
            if (c.eax <= 0xE29137E5u) {  // 005131BA jnbe 0x005131E2
                if (c.eax == 0xE29137E5u) goto loc_00511B6C;  // 005131BC jz 0x00511B6C
                if (c.eax == 0xE104FD5Cu) goto loc_005118F4;  // 005131C7 jz 0x005118F4
                if (c.eax == 0xE223AAD3u) goto loc_005119E8;  // 005131D2 jz 0x005119E8
                zf = c.eax == 0xE223C6AAu;  // 005131D8 cmp eax, 0xE223C6AA
                goto loc_00511D4D;  // 005131DD jmp 0x00511D4D
            }
            if (c.eax == 0xE2A39A33u) goto loc_005118F4;  // 005131E7 jz 0x005118F4
            zf = c.eax == 0xE2C020D4u;  // 005131ED cmp eax, 0xE2C020D4
            goto loc_005118EE;  // 005131F2 jmp 0x005118EE
        }
        if (c.eax <= 0xE6F61FA4u) {  // 005131FC jnbe 0x00513283
            if (c.eax == 0xE6F61FA4u) goto loc_00513065;  // 00513202 jz 0x00513065
            if (c.eax <= 0xE5D3774Fu) {  // 0051320D jnbe 0x0051326E
                if (c.eax == 0xE5D3774Fu) goto loc_00513065;  // 0051320F jz 0x00513065
                if (c.eax == 0xE2E8D8A5u) goto loc_00512D45;  // 0051321A jz 0x00512D45
                if (c.eax != 0xE337F297u) {  // 00513225 jz 0x00513231
                    zf = c.eax == 0xE33CB884u;  // 00513227 cmp eax, 0xE33CB884
                    goto loc_0051305F;  // 0051322C jmp 0x0051305F
                }
                c.eax = R32(c.esp + 0x8u);  // 00513231 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00513237 jz 0x0051323F
                    W32(c.eax, 0x0u);  // 00513239 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 0051323F mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00513245 jz 0x0051324D
                    W32(c.eax, 0x45E210u);  // 00513247 mov dword ptr [eax], 0x45E210
                }
                c.eax = R32(c.esp + 0x10u);  // 0051324D mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00513253 jz 0x0051325B
                    W32(c.eax, 0x0u);  // 00513255 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 0051325B mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_00511A20;  // 00513261 jz 0x00511A20
                W32(c.eax, 0x45E330u);  // 00513267 mov dword ptr [eax], 0x45E330
                return Ret(c);  // 0051326D ret
            }
            if (c.eax == 0xE5D3A68Du) goto loc_00513065;  // 00513273 jz 0x00513065
            zf = c.eax == 0xE5F891D2u;  // 00513279 cmp eax, 0xE5F891D2
            goto loc_005119E6;  // 0051327E jmp 0x005119E6
        }
        if (c.eax <= 0xEC02FC10u) {  // 00513288 jnbe 0x005132B0
            if (c.eax == 0xEC02FC10u) goto loc_00513065;  // 0051328A jz 0x00513065
            if (c.eax == 0xE6F61FA7u) goto loc_00513065;  // 00513295 jz 0x00513065
            if (c.eax == 0xE86F599Au) goto loc_00513065;  // 005132A0 jz 0x00513065
            zf = c.eax == 0xEA4A313Au;  // 005132A6 cmp eax, 0xEA4A313A
            goto loc_005119E6;  // 005132AB jmp 0x005119E6
        }
        if (c.eax == 0xEC05B8E0u) goto loc_00513065;  // 005132B5 jz 0x00513065
        zf = c.eax == 0xEC070BE6u;  // 005132BB cmp eax, 0xEC070BE6
        goto loc_005119E6;  // 005132C0 jmp 0x005119E6
    }
    if (c.eax <= 0xF1FEA246u) {  // 005132CA jnbe 0x00513372
        if (c.eax == 0xF1FEA246u) goto loc_00511B6C;  // 005132D0 jz 0x00511B6C
        if (c.eax <= 0xEDC6DDD3u) {  // 005132DB jnbe 0x00513330
            if (c.eax == 0xEDC6DDD3u) goto loc_0051194E;  // 005132DD jz 0x0051194E
            if (c.eax <= 0xEC299128u) {  // 005132E8 jnbe 0x00513310
                if (c.eax == 0xEC299128u) goto loc_00511B6C;  // 005132EA jz 0x00511B6C
                if (c.eax == 0xEC0A1800u) goto loc_00511D53;  // 005132F5 jz 0x00511D53
                if (c.eax == 0xEC0B8919u) goto loc_00513065;  // 00513300 jz 0x00513065
                zf = c.eax == 0xEC0BD591u;  // 00513306 cmp eax, 0xEC0BD591
                goto loc_0051305F;  // 0051330B jmp 0x0051305F
            }
            if (c.eax == 0xEC2BCFDDu) goto loc_00513065;  // 00513315 jz 0x00513065
            if (c.eax == 0xEC5D0F65u) goto loc_005119E8;  // 00513320 jz 0x005119E8
            zf = c.eax == 0xED6F4CCCu;  // 00513326 cmp eax, 0xED6F4CCC
            goto loc_00511B66;  // 0051332B jmp 0x00511B66
        }
        if (c.eax <= 0xEEADF3F2u) {  // 00513335 jnbe 0x0051335D
            if (c.eax == 0xEEADF3F2u) goto loc_00511B29;  // 00513337 jz 0x00511B29
            if (c.eax == 0xEE367AFAu) goto loc_005119E8;  // 00513342 jz 0x005119E8
            if (c.eax == 0xEE885A52u) goto loc_005119E8;  // 0051334D jz 0x005119E8
            zf = c.eax == 0xEEAD8089u;  // 00513353 cmp eax, 0xEEAD8089
            goto loc_00511B23;  // 00513358 jmp 0x00511B23
        }
        if (c.eax == 0xEF260D98u) goto loc_005118F4;  // 00513362 jz 0x005118F4
        zf = c.eax == 0xEF6522F9u;  // 00513368 cmp eax, 0xEF6522F9
        goto loc_00511B23;  // 0051336D jmp 0x00511B23
    }
    if (c.eax <= 0xF90AF32Du) {  // 00513377 jnbe 0x005133C1
        if (c.eax == 0xF90AF32Du) goto loc_00513065;  // 00513379 jz 0x00513065
        if (c.eax <= 0xF895A04Cu) {  // 00513384 jnbe 0x005133AC
            if (c.eax == 0xF895A04Cu) goto loc_00511C46;  // 00513386 jz 0x00511C46
            if (c.eax == 0xF203DF5Eu) goto loc_00513065;  // 00513391 jz 0x00513065
            if (c.eax == 0xF3B8DCE5u) goto loc_005119E8;  // 0051339C jz 0x005119E8
            zf = c.eax == 0xF56955A1u;  // 005133A2 cmp eax, 0xF56955A1
            goto loc_005119E6;  // 005133A7 jmp 0x005119E6
        }
        if (c.eax == 0xF8B8E073u) goto loc_00512450;  // 005133B1 jz 0x00512450
        zf = c.eax == 0xF8CB7452u;  // 005133B7 cmp eax, 0xF8CB7452
        goto loc_0051305F;  // 005133BC jmp 0x0051305F
    }
    if (c.eax <= 0xFD2768EAu) {  // 005133C6 jnbe 0x005133EE
        if (c.eax == 0xFD2768EAu) goto loc_0051194E;  // 005133C8 jz 0x0051194E
        if (c.eax == 0xFA79D674u) goto loc_00511C46;  // 005133D3 jz 0x00511C46
        if (c.eax == 0xFA9A8384u) goto loc_005119E8;  // 005133DE jz 0x005119E8
        zf = c.eax == 0xFBAC8485u;  // 005133E4 cmp eax, 0xFBAC8485
        goto loc_005119E6;  // 005133E9 jmp 0x005119E6
    }
    if (c.eax == 0xFD6181BDu) goto loc_005119E8;  // 005133F3 jz 0x005119E8
    zf = c.eax == 0xFF7C2A57u;  // 005133F9 cmp eax, 0xFF7C2A57
    goto loc_0051305F;  // 005133FE jmp 0x0051305F
}

// BroLvl_kasspass_BuildHashMaps2 (005195E0): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_kasspass_BuildHashMaps2(X86Context& c) {
    Push(c, c.ebp);  // 005195E0 push ebp
    c.ebp = c.esp;  // 005195E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 005195E3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 005195E6 sub esp, 0x10
    c.ecx = R32(0x921DBCu);  // 005195E9 mov ecx, [0x00921DBC]
    Push(c, c.ebx);  // 005195EF push ebx
    Push(c, c.ebp);  // 005195F0 push ebp
    Push(c, c.esi);  // 005195F1 push esi
    Push(c, c.edi);  // 005195F2 push edi
    c.eax = c.esp + 0x10u;  // 005195F3 lea eax, [esp+0x10]
    c.ebx = 0x77B45ACu;  // 005195F7 mov ebx, 0x77B45AC
    c.edi = 0xB1319281u;  // 005195FC mov edi, 0xB1319281
    Push(c, c.eax);  // 00519601 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519602 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 00519608 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0051960C mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x00519615);  // 00519610 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 00519615 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00519619 push ecx
    c.esi = c.eax;  // 0051961A mov esi, eax
    c.edx = c.esp + 0x14u;  // 0051961C lea edx, [esp+0x14]
    Push(c, c.edx);  // 00519620 push edx
    c.ecx = c.esi;  // 00519621 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519628);  // 00519623 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00519628 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0051962C mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0051962F xor ebp, ebp
    if (c.eax == c.ecx) {  // 00519633 jnz 0x00519650
        c.eax = c.esp + 0x18u;  // 00519635 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519639 push eax
        c.ecx = c.esp + 0x14u;  // 0051963A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051963E push ecx
        c.ecx = c.esi;  // 0051963F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519641 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519645 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0051964E);  // 00519649 call 0x004608A0
        c.eax = R32(c.eax);  // 0051964E mov eax, [eax]
    }
    c.edx = R32(0x8C8360u);  // 00519650 mov edx, [0x008C8360]
    W32(c.eax + 0xCu, c.edx);  // 00519656 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519659 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051965F lea eax, [esp+0x18]
    c.ebx = 0xED16BD53u;  // 00519663 mov ebx, 0xED16BD53
    Push(c, c.eax);  // 00519668 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519669 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0051966F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519673 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051967C);  // 00519677 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051967C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519680 push ecx
    c.esi = c.eax;  // 00519681 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519683 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519687 push edx
    c.ecx = c.esi;  // 00519688 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051968F);  // 0051968A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051968F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519696 jnz 0x005196B3
        c.eax = c.esp + 0x18u;  // 00519698 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051969C push eax
        c.ecx = c.esp + 0x14u;  // 0051969D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005196A1 push ecx
        c.ecx = c.esi;  // 005196A2 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 005196A4 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 005196A8 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x005196B1);  // 005196AC call 0x004608A0
        c.eax = R32(c.eax);  // 005196B1 mov eax, [eax]
    }
    c.edx = R32(0x8C8390u);  // 005196B3 mov edx, [0x008C8390]
    W32(c.eax + 0xCu, c.edx);  // 005196B9 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 005196BC mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 005196C2 lea eax, [esp+0x18]
    c.ebx = 0xA2D7B169u;  // 005196C6 mov ebx, 0xA2D7B169
    Push(c, c.eax);  // 005196CB push eax
    c.ecx = c.ecx + 0x19Cu;  // 005196CC add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 005196D2 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 005196D6 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x005196DF);  // 005196DA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 005196DF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005196E3 push ecx
    c.esi = c.eax;  // 005196E4 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 005196E6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005196EA push edx
    c.ecx = c.esi;  // 005196EB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005196F2);  // 005196ED call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 005196F2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005196F9 jnz 0x00519716
        c.eax = c.esp + 0x18u;  // 005196FB lea eax, [esp+0x18]
        Push(c, c.eax);  // 005196FF push eax
        c.ecx = c.esp + 0x14u;  // 00519700 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519704 push ecx
        c.ecx = c.esi;  // 00519705 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519707 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0051970B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519714);  // 0051970F call 0x004608A0
        c.eax = R32(c.eax);  // 00519714 mov eax, [eax]
    }
    c.edx = R32(0x8C839Cu);  // 00519716 mov edx, [0x008C839C]
    W32(c.eax + 0xCu, c.edx);  // 0051971C mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051971F mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519725 lea eax, [esp+0x18]
    c.ebx = 0x77B45B2u;  // 00519729 mov ebx, 0x77B45B2
    Push(c, c.eax);  // 0051972E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051972F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519735 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519739 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519742);  // 0051973D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519742 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519746 push ecx
    c.esi = c.eax;  // 00519747 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519749 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051974D push edx
    c.ecx = c.esi;  // 0051974E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519755);  // 00519750 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519755 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051975C jnz 0x00519779
        c.eax = c.esp + 0x18u;  // 0051975E lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519762 push eax
        c.ecx = c.esp + 0x14u;  // 00519763 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519767 push ecx
        c.ecx = c.esi;  // 00519768 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0051976A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0051976E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519777);  // 00519772 call 0x004608A0
        c.eax = R32(c.eax);  // 00519777 mov eax, [eax]
    }
    c.edx = R32(0x8C83A8u);  // 00519779 mov edx, [0x008C83A8]
    W32(c.eax + 0xCu, c.edx);  // 0051977F mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519782 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519788 lea eax, [esp+0x18]
    c.ebx = 0xED16C553u;  // 0051978C mov ebx, 0xED16C553
    Push(c, c.eax);  // 00519791 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519792 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519798 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0051979C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x005197A5);  // 005197A0 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 005197A5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005197A9 push ecx
    c.esi = c.eax;  // 005197AA mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 005197AC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005197B0 push edx
    c.ecx = c.esi;  // 005197B1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005197B8);  // 005197B3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 005197B8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005197BF jnz 0x005197DC
        c.eax = c.esp + 0x18u;  // 005197C1 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005197C5 push eax
        c.ecx = c.esp + 0x14u;  // 005197C6 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005197CA push ecx
        c.ecx = c.esi;  // 005197CB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 005197CD mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 005197D1 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x005197DA);  // 005197D5 call 0x004608A0
        c.eax = R32(c.eax);  // 005197DA mov eax, [eax]
    }
    c.edx = R32(0x8C83D8u);  // 005197DC mov edx, [0x008C83D8]
    W32(c.eax + 0xCu, c.edx);  // 005197E2 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 005197E5 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 005197EB lea eax, [esp+0x18]
    c.ebx = 0xA2D8B169u;  // 005197EF mov ebx, 0xA2D8B169
    Push(c, c.eax);  // 005197F4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005197F5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 005197FB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 005197FF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519808);  // 00519803 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519808 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051980C push ecx
    c.esi = c.eax;  // 0051980D mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051980F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519813 push edx
    c.ecx = c.esi;  // 00519814 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051981B);  // 00519816 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051981B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519822 jnz 0x0051983F
        c.eax = c.esp + 0x18u;  // 00519824 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519828 push eax
        c.ecx = c.esp + 0x14u;  // 00519829 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051982D push ecx
        c.ecx = c.esi;  // 0051982E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519830 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519834 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0051983D);  // 00519838 call 0x004608A0
        c.eax = R32(c.eax);  // 0051983D mov eax, [eax]
    }
    c.edx = R32(0x8C83E4u);  // 0051983F mov edx, [0x008C83E4]
    W32(c.eax + 0xCu, c.edx);  // 00519845 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519848 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051984E lea eax, [esp+0x18]
    c.ebx = 0x555537BDu;  // 00519852 mov ebx, 0x555537BD
    Push(c, c.eax);  // 00519857 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519858 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0051985E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519862 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051986B);  // 00519866 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051986B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051986F push ecx
    c.esi = c.eax;  // 00519870 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519872 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519876 push edx
    c.ecx = c.esi;  // 00519877 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051987E);  // 00519879 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051987E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519885 jnz 0x005198A2
        c.eax = c.esp + 0x18u;  // 00519887 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051988B push eax
        c.ecx = c.esp + 0x14u;  // 0051988C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519890 push ecx
        c.ecx = c.esi;  // 00519891 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519893 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519897 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x005198A0);  // 0051989B call 0x004608A0
        c.eax = R32(c.eax);  // 005198A0 mov eax, [eax]
    }
    c.edx = R32(0x8C830Cu);  // 005198A2 mov edx, [0x008C830C]
    W32(c.eax + 0xCu, c.edx);  // 005198A8 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 005198AB mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 005198B1 lea eax, [esp+0x18]
    c.ebx = 0x555537BEu;  // 005198B5 mov ebx, 0x555537BE
    Push(c, c.eax);  // 005198BA push eax
    c.ecx = c.ecx + 0x19Cu;  // 005198BB add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 005198C1 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 005198C5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x005198CE);  // 005198C9 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 005198CE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005198D2 push ecx
    c.esi = c.eax;  // 005198D3 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 005198D5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005198D9 push edx
    c.ecx = c.esi;  // 005198DA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005198E1);  // 005198DC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 005198E1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005198E8 jnz 0x00519905
        c.eax = c.esp + 0x18u;  // 005198EA lea eax, [esp+0x18]
        Push(c, c.eax);  // 005198EE push eax
        c.ecx = c.esp + 0x14u;  // 005198EF lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005198F3 push ecx
        c.ecx = c.esi;  // 005198F4 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 005198F6 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 005198FA mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519903);  // 005198FE call 0x004608A0
        c.eax = R32(c.eax);  // 00519903 mov eax, [eax]
    }
    c.edx = R32(0x8C8318u);  // 00519905 mov edx, [0x008C8318]
    W32(c.eax + 0xCu, c.edx);  // 0051990B mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051990E mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519914 lea eax, [esp+0x18]
    c.ebx = 0x555537BFu;  // 00519918 mov ebx, 0x555537BF
    Push(c, c.eax);  // 0051991D push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051991E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519924 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519928 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519931);  // 0051992C call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519931 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519935 push ecx
    c.esi = c.eax;  // 00519936 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519938 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051993C push edx
    c.ecx = c.esi;  // 0051993D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519944);  // 0051993F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519944 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051994B jnz 0x00519968
        c.eax = c.esp + 0x18u;  // 0051994D lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519951 push eax
        c.ecx = c.esp + 0x14u;  // 00519952 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519956 push ecx
        c.ecx = c.esi;  // 00519957 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519959 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0051995D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519966);  // 00519961 call 0x004608A0
        c.eax = R32(c.eax);  // 00519966 mov eax, [eax]
    }
    c.edx = R32(0x8C8324u);  // 00519968 mov edx, [0x008C8324]
    W32(c.eax + 0xCu, c.edx);  // 0051996E mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519971 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519977 lea eax, [esp+0x18]
    c.ebx = 0x6CE9B0BCu;  // 0051997B mov ebx, 0x6CE9B0BC
    Push(c, c.eax);  // 00519980 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519981 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519987 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0051998B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519994);  // 0051998F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519994 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519998 push ecx
    c.esi = c.eax;  // 00519999 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051999B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051999F push edx
    c.ecx = c.esi;  // 005199A0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005199A7);  // 005199A2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 005199A7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005199AE jnz 0x005199CB
        c.eax = c.esp + 0x18u;  // 005199B0 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005199B4 push eax
        c.ecx = c.esp + 0x14u;  // 005199B5 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005199B9 push ecx
        c.ecx = c.esi;  // 005199BA mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 005199BC mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 005199C0 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x005199C9);  // 005199C4 call 0x004608A0
        c.eax = R32(c.eax);  // 005199C9 mov eax, [eax]
    }
    c.edx = R32(0x8C8348u);  // 005199CB mov edx, [0x008C8348]
    W32(c.eax + 0xCu, c.edx);  // 005199D1 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 005199D4 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 005199DA lea eax, [esp+0x18]
    c.ebx = 0x385D90u;  // 005199DE mov ebx, 0x385D90
    Push(c, c.eax);  // 005199E3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005199E4 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 005199EA mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 005199EE mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x005199F7);  // 005199F2 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 005199F7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005199FB push ecx
    c.esi = c.eax;  // 005199FC mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 005199FE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519A02 push edx
    c.ecx = c.esi;  // 00519A03 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519A0A);  // 00519A05 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519A0A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519A11 jnz 0x00519A2E
        c.eax = c.esp + 0x18u;  // 00519A13 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519A17 push eax
        c.ecx = c.esp + 0x14u;  // 00519A18 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519A1C push ecx
        c.ecx = c.esi;  // 00519A1D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519A1F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519A23 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519A2C);  // 00519A27 call 0x004608A0
        c.eax = R32(c.eax);  // 00519A2C mov eax, [eax]
    }
    c.edx = R32(0x8C8354u);  // 00519A2E mov edx, [0x008C8354]
    W32(c.eax + 0xCu, c.edx);  // 00519A34 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519A37 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519A3D lea eax, [esp+0x18]
    c.ebx = 0x1A85B175u;  // 00519A41 mov ebx, 0x1A85B175
    Push(c, c.eax);  // 00519A46 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519A47 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519A4D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519A51 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519A5A);  // 00519A55 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519A5A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519A5E push ecx
    c.esi = c.eax;  // 00519A5F mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519A61 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519A65 push edx
    c.ecx = c.esi;  // 00519A66 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519A6D);  // 00519A68 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519A6D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519A74 jnz 0x00519A91
        c.eax = c.esp + 0x18u;  // 00519A76 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519A7A push eax
        c.ecx = c.esp + 0x14u;  // 00519A7B lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519A7F push ecx
        c.ecx = c.esi;  // 00519A80 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519A82 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519A86 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519A8F);  // 00519A8A call 0x004608A0
        c.eax = R32(c.eax);  // 00519A8F mov eax, [eax]
    }
    c.edx = R32(0x8C8330u);  // 00519A91 mov edx, [0x008C8330]
    W32(c.eax + 0xCu, c.edx);  // 00519A97 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519A9A mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519AA0 lea eax, [esp+0x18]
    c.ebx = 0x351DE5u;  // 00519AA4 mov ebx, 0x351DE5
    Push(c, c.eax);  // 00519AA9 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519AAA add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519AB0 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519AB4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519ABD);  // 00519AB8 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519ABD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519AC1 push ecx
    c.esi = c.eax;  // 00519AC2 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519AC4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519AC8 push edx
    c.ecx = c.esi;  // 00519AC9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519AD0);  // 00519ACB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519AD0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519AD7 jnz 0x00519AF4
        c.eax = c.esp + 0x18u;  // 00519AD9 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519ADD push eax
        c.ecx = c.esp + 0x14u;  // 00519ADE lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519AE2 push ecx
        c.ecx = c.esi;  // 00519AE3 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519AE5 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519AE9 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519AF2);  // 00519AED call 0x004608A0
        c.eax = R32(c.eax);  // 00519AF2 mov eax, [eax]
    }
    c.edx = R32(0x8C833Cu);  // 00519AF4 mov edx, [0x008C833C]
    W32(c.eax + 0xCu, c.edx);  // 00519AFA mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519AFD mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519B03 lea eax, [esp+0x18]
    c.ebx = 0x77B45ACu;  // 00519B07 mov ebx, 0x77B45AC
    c.edi = 0xD44A3472u;  // 00519B0C mov edi, 0xD44A3472
    Push(c, c.eax);  // 00519B11 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519B12 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519B18 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519B1C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519B25);  // 00519B20 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519B25 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519B29 push ecx
    c.esi = c.eax;  // 00519B2A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519B2C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519B30 push edx
    c.ecx = c.esi;  // 00519B31 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519B38);  // 00519B33 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519B38 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519B3F jnz 0x00519B5C
        c.eax = c.esp + 0x18u;  // 00519B41 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519B45 push eax
        c.ecx = c.esp + 0x14u;  // 00519B46 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519B4A push ecx
        c.ecx = c.esi;  // 00519B4B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519B4D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519B51 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519B5A);  // 00519B55 call 0x004608A0
        c.eax = R32(c.eax);  // 00519B5A mov eax, [eax]
    }
    c.edx = R32(0x8C836Cu);  // 00519B5C mov edx, [0x008C836C]
    W32(c.eax + 0xCu, c.edx);  // 00519B62 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519B65 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519B6B lea eax, [esp+0x18]
    c.ebx = 0xED16BD53u;  // 00519B6F mov ebx, 0xED16BD53
    Push(c, c.eax);  // 00519B74 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519B75 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519B7B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519B7F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519B88);  // 00519B83 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519B88 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519B8C push ecx
    c.esi = c.eax;  // 00519B8D mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519B8F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519B93 push edx
    c.ecx = c.esi;  // 00519B94 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519B9B);  // 00519B96 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519B9B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519BA2 jnz 0x00519BBF
        c.eax = c.esp + 0x18u;  // 00519BA4 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519BA8 push eax
        c.ecx = c.esp + 0x14u;  // 00519BA9 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519BAD push ecx
        c.ecx = c.esi;  // 00519BAE mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519BB0 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519BB4 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519BBD);  // 00519BB8 call 0x004608A0
        c.eax = R32(c.eax);  // 00519BBD mov eax, [eax]
    }
    c.edx = R32(0x8C8378u);  // 00519BBF mov edx, [0x008C8378]
    W32(c.eax + 0xCu, c.edx);  // 00519BC5 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519BC8 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519BCE lea eax, [esp+0x18]
    c.ebx = 0xA2D7B169u;  // 00519BD2 mov ebx, 0xA2D7B169
    Push(c, c.eax);  // 00519BD7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519BD8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519BDE mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519BE2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519BEB);  // 00519BE6 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519BEB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519BEF push ecx
    c.esi = c.eax;  // 00519BF0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519BF2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519BF6 push edx
    c.ecx = c.esi;  // 00519BF7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519BFE);  // 00519BF9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519BFE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519C05 jnz 0x00519C22
        c.eax = c.esp + 0x18u;  // 00519C07 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519C0B push eax
        c.ecx = c.esp + 0x14u;  // 00519C0C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519C10 push ecx
        c.ecx = c.esi;  // 00519C11 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519C13 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519C17 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519C20);  // 00519C1B call 0x004608A0
        c.eax = R32(c.eax);  // 00519C20 mov eax, [eax]
    }
    c.edx = R32(0x8C8384u);  // 00519C22 mov edx, [0x008C8384]
    W32(c.eax + 0xCu, c.edx);  // 00519C28 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519C2B mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519C31 lea eax, [esp+0x18]
    c.ebx = 0x77B45B2u;  // 00519C35 mov ebx, 0x77B45B2
    Push(c, c.eax);  // 00519C3A push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519C3B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519C41 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519C45 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519C4E);  // 00519C49 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519C4E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519C52 push ecx
    c.esi = c.eax;  // 00519C53 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519C55 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519C59 push edx
    c.ecx = c.esi;  // 00519C5A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519C61);  // 00519C5C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519C61 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519C68 jnz 0x00519C85
        c.eax = c.esp + 0x18u;  // 00519C6A lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519C6E push eax
        c.ecx = c.esp + 0x14u;  // 00519C6F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519C73 push ecx
        c.ecx = c.esi;  // 00519C74 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519C76 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519C7A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519C83);  // 00519C7E call 0x004608A0
        c.eax = R32(c.eax);  // 00519C83 mov eax, [eax]
    }
    c.edx = R32(0x8C83B4u);  // 00519C85 mov edx, [0x008C83B4]
    W32(c.eax + 0xCu, c.edx);  // 00519C8B mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519C8E mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519C94 lea eax, [esp+0x18]
    c.ebx = 0xED16C553u;  // 00519C98 mov ebx, 0xED16C553
    Push(c, c.eax);  // 00519C9D push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519C9E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519CA4 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519CA8 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519CB1);  // 00519CAC call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519CB1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519CB5 push ecx
    c.esi = c.eax;  // 00519CB6 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519CB8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519CBC push edx
    c.ecx = c.esi;  // 00519CBD mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519CC4);  // 00519CBF call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519CC4 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519CCB jnz 0x00519CE8
        c.eax = c.esp + 0x18u;  // 00519CCD lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519CD1 push eax
        c.ecx = c.esp + 0x14u;  // 00519CD2 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519CD6 push ecx
        c.ecx = c.esi;  // 00519CD7 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519CD9 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519CDD mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519CE6);  // 00519CE1 call 0x004608A0
        c.eax = R32(c.eax);  // 00519CE6 mov eax, [eax]
    }
    c.edx = R32(0x8C83C0u);  // 00519CE8 mov edx, [0x008C83C0]
    W32(c.eax + 0xCu, c.edx);  // 00519CEE mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519CF1 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519CF7 lea eax, [esp+0x18]
    c.ebx = 0xA2D8B169u;  // 00519CFB mov ebx, 0xA2D8B169
    Push(c, c.eax);  // 00519D00 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519D01 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519D07 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519D0B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519D14);  // 00519D0F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519D14 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519D18 push ecx
    c.esi = c.eax;  // 00519D19 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519D1B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519D1F push edx
    c.ecx = c.esi;  // 00519D20 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519D27);  // 00519D22 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519D27 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519D2E jnz 0x00519D4B
        c.eax = c.esp + 0x18u;  // 00519D30 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519D34 push eax
        c.ecx = c.esp + 0x14u;  // 00519D35 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519D39 push ecx
        c.ecx = c.esi;  // 00519D3A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519D3C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519D40 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519D49);  // 00519D44 call 0x004608A0
        c.eax = R32(c.eax);  // 00519D49 mov eax, [eax]
    }
    c.edx = R32(0x8C83CCu);  // 00519D4B mov edx, [0x008C83CC]
    W32(c.eax + 0xCu, c.edx);  // 00519D51 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519D54 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519D5A lea eax, [esp+0x18]
    c.ebx = 0x555537BDu;  // 00519D5E mov ebx, 0x555537BD
    Push(c, c.eax);  // 00519D63 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519D64 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519D6A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519D6E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519D77);  // 00519D72 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519D77 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519D7B push ecx
    c.esi = c.eax;  // 00519D7C mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519D7E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519D82 push edx
    c.ecx = c.esi;  // 00519D83 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519D8A);  // 00519D85 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519D8A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519D91 jnz 0x00519DAE
        c.eax = c.esp + 0x18u;  // 00519D93 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519D97 push eax
        c.ecx = c.esp + 0x14u;  // 00519D98 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519D9C push ecx
        c.ecx = c.esi;  // 00519D9D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519D9F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519DA3 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519DAC);  // 00519DA7 call 0x004608A0
        c.eax = R32(c.eax);  // 00519DAC mov eax, [eax]
    }
    c.edx = R32(0x8C8300u);  // 00519DAE mov edx, [0x008C8300]
    W32(c.eax + 0xCu, c.edx);  // 00519DB4 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519DB7 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519DBD lea eax, [esp+0x18]
    c.ebx = 0x555537BEu;  // 00519DC1 mov ebx, 0x555537BE
    Push(c, c.eax);  // 00519DC6 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519DC7 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519DCD mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519DD1 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519DDA);  // 00519DD5 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519DDA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519DDE push ecx
    c.esi = c.eax;  // 00519DDF mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519DE1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519DE5 push edx
    c.ecx = c.esi;  // 00519DE6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519DED);  // 00519DE8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519DED mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519DF4 jnz 0x00519E11
        c.eax = c.esp + 0x18u;  // 00519DF6 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519DFA push eax
        c.ecx = c.esp + 0x14u;  // 00519DFB lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519DFF push ecx
        c.ecx = c.esi;  // 00519E00 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519E02 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519E06 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519E0F);  // 00519E0A call 0x004608A0
        c.eax = R32(c.eax);  // 00519E0F mov eax, [eax]
    }
    c.edx = R32(0x8C8318u);  // 00519E11 mov edx, [0x008C8318]
    W32(c.eax + 0xCu, c.edx);  // 00519E17 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519E1A mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519E20 lea eax, [esp+0x18]
    c.ebx = 0x555537BFu;  // 00519E24 mov ebx, 0x555537BF
    Push(c, c.eax);  // 00519E29 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519E2A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519E30 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519E34 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519E3D);  // 00519E38 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519E3D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519E41 push ecx
    c.esi = c.eax;  // 00519E42 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519E44 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519E48 push edx
    c.ecx = c.esi;  // 00519E49 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519E50);  // 00519E4B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519E50 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519E57 jnz 0x00519E74
        c.eax = c.esp + 0x18u;  // 00519E59 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519E5D push eax
        c.ecx = c.esp + 0x14u;  // 00519E5E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519E62 push ecx
        c.ecx = c.esi;  // 00519E63 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519E65 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519E69 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519E72);  // 00519E6D call 0x004608A0
        c.eax = R32(c.eax);  // 00519E72 mov eax, [eax]
    }
    c.edx = R32(0x8C8324u);  // 00519E74 mov edx, [0x008C8324]
    W32(c.eax + 0xCu, c.edx);  // 00519E7A mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519E7D mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519E83 lea eax, [esp+0x18]
    c.ebx = 0x6CE9B0BCu;  // 00519E87 mov ebx, 0x6CE9B0BC
    Push(c, c.eax);  // 00519E8C push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519E8D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519E93 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519E97 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519EA0);  // 00519E9B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519EA0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519EA4 push ecx
    c.esi = c.eax;  // 00519EA5 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519EA7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519EAB push edx
    c.ecx = c.esi;  // 00519EAC mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519EB3);  // 00519EAE call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519EB3 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519EBA jnz 0x00519ED7
        c.eax = c.esp + 0x18u;  // 00519EBC lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519EC0 push eax
        c.ecx = c.esp + 0x14u;  // 00519EC1 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519EC5 push ecx
        c.ecx = c.esi;  // 00519EC6 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519EC8 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519ECC mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519ED5);  // 00519ED0 call 0x004608A0
        c.eax = R32(c.eax);  // 00519ED5 mov eax, [eax]
    }
    c.edx = R32(0x8C8348u);  // 00519ED7 mov edx, [0x008C8348]
    W32(c.eax + 0xCu, c.edx);  // 00519EDD mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519EE0 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519EE6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00519EEA push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519EEB add ecx, 0x19C
    W32(c.esp + 0x14u, 0x385D90u);  // 00519EF1 mov dword ptr [esp+0x14], 0x385D90
    W32(c.esp + 0x1Cu, c.edi);  // 00519EF9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519F02);  // 00519EFD call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519F02 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519F06 push ecx
    c.esi = c.eax;  // 00519F07 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519F09 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519F0D push edx
    c.ecx = c.esi;  // 00519F0E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519F15);  // 00519F10 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519F15 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519F1C jnz 0x00519F3D
        c.eax = c.esp + 0x18u;  // 00519F1E lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519F22 push eax
        c.ecx = c.esp + 0x14u;  // 00519F23 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519F27 push ecx
        c.ecx = c.esi;  // 00519F28 mov ecx, esi
        W32(c.esp + 0x20u, 0x385D90u);  // 00519F2A mov dword ptr [esp+0x20], 0x385D90
        W32(c.esp + 0x24u, c.ebp);  // 00519F32 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519F3B);  // 00519F36 call 0x004608A0
        c.eax = R32(c.eax);  // 00519F3B mov eax, [eax]
    }
    c.edx = R32(0x8C8354u);  // 00519F3D mov edx, [0x008C8354]
    W32(c.eax + 0xCu, c.edx);  // 00519F43 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 00519F46 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 00519F4C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00519F50 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519F51 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00519F57 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00519F5B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00519F64);  // 00519F5F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00519F64 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00519F68 push ecx
    c.esi = c.eax;  // 00519F69 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00519F6B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519F6F push edx
    c.ecx = c.esi;  // 00519F70 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519F77);  // 00519F72 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00519F77 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519F7E jnz 0x00519FAC
        c.eax = c.esp + 0x18u;  // 00519F80 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00519F84 push eax
        c.ecx = c.esp + 0x14u;  // 00519F85 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00519F89 push ecx
        c.ecx = c.esi;  // 00519F8A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00519F8C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00519F90 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00519F99);  // 00519F94 call 0x004608A0
        c.eax = R32(c.eax);  // 00519F99 mov eax, [eax]
        c.edx = R32(0x8C8348u);  // 00519F9B mov edx, [0x008C8348]
        W32(c.eax + 0xCu, c.edx);  // 00519FA1 mov [eax+0x0C], edx
        c.edi = Pop(c);  // 00519FA4 pop edi
        c.esi = Pop(c);  // 00519FA5 pop esi
        c.ebp = Pop(c);  // 00519FA6 pop ebp
        c.ebx = Pop(c);  // 00519FA7 pop ebx
        c.esp = c.ebp;  // 00519FA8 mov esp, ebp
        c.ebp = Pop(c);  // 00519FAA pop ebp
        return Ret(c);  // 00519FAB ret
    }
    c.ecx = R32(0x8C8348u);  // 00519FAC mov ecx, [0x008C8348]
    c.edi = Pop(c);  // 00519FB2 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 00519FB3 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 00519FB6 pop esi
    c.ebp = Pop(c);  // 00519FB7 pop ebp
    c.ebx = Pop(c);  // 00519FB8 pop ebx
    c.esp = c.ebp;  // 00519FB9 mov esp, ebp
    c.ebp = Pop(c);  // 00519FBB pop ebp
    return Ret(c);  // 00519FBC ret
}

// BroLvl_kasspass_BuildHashMaps (00519FC0): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_kasspass_BuildHashMaps(X86Context& c) {
    Push(c, c.ebp);  // 00519FC0 push ebp
    c.ebp = c.esp;  // 00519FC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00519FC3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 00519FC6 sub esp, 0x10
    c.ecx = R32(0x921DBCu);  // 00519FC9 mov ecx, [0x00921DBC]
    Push(c, c.ebx);  // 00519FCF push ebx
    Push(c, c.ebp);  // 00519FD0 push ebp
    Push(c, c.esi);  // 00519FD1 push esi
    Push(c, c.edi);  // 00519FD2 push edi
    c.eax = c.esp + 0x10u;  // 00519FD3 lea eax, [esp+0x10]
    c.ebp = 0x555537BDu;  // 00519FD7 mov ebp, 0x555537BD
    c.edi = 0x434F5CD4u;  // 00519FDC mov edi, 0x434F5CD4
    Push(c, c.eax);  // 00519FE1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519FE2 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebp);  // 00519FE8 mov [esp+0x1C], ebp
    W32(c.esp + 0x14u, c.edi);  // 00519FEC mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x00519FF5);  // 00519FF0 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 00519FF5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00519FF9 push ecx
    c.esi = c.eax;  // 00519FFA mov esi, eax
    c.edx = c.esp + 0x14u;  // 00519FFC lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051A000 push edx
    c.ecx = c.esi;  // 0051A001 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A008);  // 0051A003 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0051A008 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0051A00C mov ecx, [esi+0x08]
    c.ebx = 0u;  // 0051A00F xor ebx, ebx
    if (c.eax == c.ecx) {  // 0051A013 jnz 0x0051A030
        c.eax = c.esp + 0x18u;  // 0051A015 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A019 push eax
        c.ecx = c.esp + 0x14u;  // 0051A01A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A01E push ecx
        c.ecx = c.esi;  // 0051A01F mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0051A021 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 0051A025 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A02E);  // 0051A029 call 0x004608A0
        c.eax = R32(c.eax);  // 0051A02E mov eax, [eax]
    }
    c.edx = R32(0x8C8468u);  // 0051A030 mov edx, [0x008C8468]
    W32(c.eax + 0xCu, c.edx);  // 0051A036 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A039 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A03F lea eax, [esp+0x18]
    c.ebp = 0x555537BEu;  // 0051A043 mov ebp, 0x555537BE
    Push(c, c.eax);  // 0051A048 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A049 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0051A04F mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0051A053 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A05C);  // 0051A057 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A05C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A060 push ecx
    c.esi = c.eax;  // 0051A061 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A063 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A067 push edx
    c.ecx = c.esi;  // 0051A068 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A06F);  // 0051A06A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A06F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A076 jnz 0x0051A093
        c.eax = c.esp + 0x18u;  // 0051A078 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A07C push eax
        c.ecx = c.esp + 0x14u;  // 0051A07D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A081 push ecx
        c.ecx = c.esi;  // 0051A082 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0051A084 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 0051A088 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A091);  // 0051A08C call 0x004608A0
        c.eax = R32(c.eax);  // 0051A091 mov eax, [eax]
    }
    c.edx = R32(0x8C8474u);  // 0051A093 mov edx, [0x008C8474]
    W32(c.eax + 0xCu, c.edx);  // 0051A099 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A09C mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A0A2 lea eax, [esp+0x18]
    c.ebp = 0x555537BFu;  // 0051A0A6 mov ebp, 0x555537BF
    Push(c, c.eax);  // 0051A0AB push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A0AC add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0051A0B2 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0051A0B6 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A0BF);  // 0051A0BA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A0BF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A0C3 push ecx
    c.esi = c.eax;  // 0051A0C4 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A0C6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A0CA push edx
    c.ecx = c.esi;  // 0051A0CB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A0D2);  // 0051A0CD call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A0D2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A0D9 jnz 0x0051A0F6
        c.eax = c.esp + 0x18u;  // 0051A0DB lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A0DF push eax
        c.ecx = c.esp + 0x14u;  // 0051A0E0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A0E4 push ecx
        c.ecx = c.esi;  // 0051A0E5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0051A0E7 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 0051A0EB mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A0F4);  // 0051A0EF call 0x004608A0
        c.eax = R32(c.eax);  // 0051A0F4 mov eax, [eax]
    }
    c.edx = R32(0x8C8474u);  // 0051A0F6 mov edx, [0x008C8474]
    W32(c.eax + 0xCu, c.edx);  // 0051A0FC mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A0FF mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A105 lea eax, [esp+0x18]
    c.ebp = 0x6CE9B0BCu;  // 0051A109 mov ebp, 0x6CE9B0BC
    Push(c, c.eax);  // 0051A10E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A10F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0051A115 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0051A119 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A122);  // 0051A11D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A122 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A126 push ecx
    c.esi = c.eax;  // 0051A127 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A129 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A12D push edx
    c.ecx = c.esi;  // 0051A12E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A135);  // 0051A130 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A135 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A13C jnz 0x0051A159
        c.eax = c.esp + 0x18u;  // 0051A13E lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A142 push eax
        c.ecx = c.esp + 0x14u;  // 0051A143 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A147 push ecx
        c.ecx = c.esi;  // 0051A148 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0051A14A mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 0051A14E mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A157);  // 0051A152 call 0x004608A0
        c.eax = R32(c.eax);  // 0051A157 mov eax, [eax]
    }
    c.edx = R32(0x8C8480u);  // 0051A159 mov edx, [0x008C8480]
    W32(c.eax + 0xCu, c.edx);  // 0051A15F mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A162 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A168 lea eax, [esp+0x18]
    c.ebp = 0x77B45ACu;  // 0051A16C mov ebp, 0x77B45AC
    Push(c, c.eax);  // 0051A171 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A172 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0051A178 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0051A17C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A185);  // 0051A180 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A185 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A189 push ecx
    c.esi = c.eax;  // 0051A18A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A18C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A190 push edx
    c.ecx = c.esi;  // 0051A191 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A198);  // 0051A193 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A198 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A19F jnz 0x0051A1BC
        c.eax = c.esp + 0x18u;  // 0051A1A1 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A1A5 push eax
        c.ecx = c.esp + 0x14u;  // 0051A1A6 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A1AA push ecx
        c.ecx = c.esi;  // 0051A1AB mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0051A1AD mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 0051A1B1 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A1BA);  // 0051A1B5 call 0x004608A0
        c.eax = R32(c.eax);  // 0051A1BA mov eax, [eax]
    }
    c.edx = R32(0x8C848Cu);  // 0051A1BC mov edx, [0x008C848C]
    W32(c.eax + 0xCu, c.edx);  // 0051A1C2 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A1C5 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A1CB lea eax, [esp+0x18]
    c.ebp = 0xED16BD53u;  // 0051A1CF mov ebp, 0xED16BD53
    Push(c, c.eax);  // 0051A1D4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A1D5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0051A1DB mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0051A1DF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A1E8);  // 0051A1E3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A1E8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A1EC push ecx
    c.esi = c.eax;  // 0051A1ED mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A1EF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A1F3 push edx
    c.ecx = c.esi;  // 0051A1F4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A1FB);  // 0051A1F6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A1FB mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A202 jnz 0x0051A21F
        c.eax = c.esp + 0x18u;  // 0051A204 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A208 push eax
        c.ecx = c.esp + 0x14u;  // 0051A209 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A20D push ecx
        c.ecx = c.esi;  // 0051A20E mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0051A210 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 0051A214 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A21D);  // 0051A218 call 0x004608A0
        c.eax = R32(c.eax);  // 0051A21D mov eax, [eax]
    }
    c.edx = R32(0x8C84BCu);  // 0051A21F mov edx, [0x008C84BC]
    W32(c.eax + 0xCu, c.edx);  // 0051A225 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A228 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A22E lea eax, [esp+0x18]
    c.ebp = 0xA2D7B169u;  // 0051A232 mov ebp, 0xA2D7B169
    Push(c, c.eax);  // 0051A237 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A238 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0051A23E mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0051A242 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A24B);  // 0051A246 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A24B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A24F push ecx
    c.esi = c.eax;  // 0051A250 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A252 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A256 push edx
    c.ecx = c.esi;  // 0051A257 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A25E);  // 0051A259 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A25E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A265 jnz 0x0051A282
        c.eax = c.esp + 0x18u;  // 0051A267 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A26B push eax
        c.ecx = c.esp + 0x14u;  // 0051A26C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A270 push ecx
        c.ecx = c.esi;  // 0051A271 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0051A273 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 0051A277 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A280);  // 0051A27B call 0x004608A0
        c.eax = R32(c.eax);  // 0051A280 mov eax, [eax]
    }
    c.edx = R32(0x8C84C8u);  // 0051A282 mov edx, [0x008C84C8]
    W32(c.eax + 0xCu, c.edx);  // 0051A288 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A28B mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A291 lea eax, [esp+0x18]
    c.ebp = 0x77B45B2u;  // 0051A295 mov ebp, 0x77B45B2
    Push(c, c.eax);  // 0051A29A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A29B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0051A2A1 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0051A2A5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A2AE);  // 0051A2A9 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A2AE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A2B2 push ecx
    c.esi = c.eax;  // 0051A2B3 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A2B5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A2B9 push edx
    c.ecx = c.esi;  // 0051A2BA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A2C1);  // 0051A2BC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A2C1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A2C8 jnz 0x0051A2E5
        c.eax = c.esp + 0x18u;  // 0051A2CA lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A2CE push eax
        c.ecx = c.esp + 0x14u;  // 0051A2CF lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A2D3 push ecx
        c.ecx = c.esi;  // 0051A2D4 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0051A2D6 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 0051A2DA mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A2E3);  // 0051A2DE call 0x004608A0
        c.eax = R32(c.eax);  // 0051A2E3 mov eax, [eax]
    }
    c.edx = R32(0x8C84D4u);  // 0051A2E5 mov edx, [0x008C84D4]
    W32(c.eax + 0xCu, c.edx);  // 0051A2EB mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A2EE mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A2F4 lea eax, [esp+0x18]
    c.ebp = 0xED16C553u;  // 0051A2F8 mov ebp, 0xED16C553
    Push(c, c.eax);  // 0051A2FD push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A2FE add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0051A304 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0051A308 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A311);  // 0051A30C call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A311 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A315 push ecx
    c.esi = c.eax;  // 0051A316 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A318 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A31C push edx
    c.ecx = c.esi;  // 0051A31D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A324);  // 0051A31F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A324 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A32B jnz 0x0051A348
        c.eax = c.esp + 0x18u;  // 0051A32D lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A331 push eax
        c.ecx = c.esp + 0x14u;  // 0051A332 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A336 push ecx
        c.ecx = c.esi;  // 0051A337 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0051A339 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 0051A33D mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A346);  // 0051A341 call 0x004608A0
        c.eax = R32(c.eax);  // 0051A346 mov eax, [eax]
    }
    c.edx = R32(0x8C8504u);  // 0051A348 mov edx, [0x008C8504]
    W32(c.eax + 0xCu, c.edx);  // 0051A34E mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A351 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A357 lea eax, [esp+0x18]
    c.ebp = 0xA2D8B169u;  // 0051A35B mov ebp, 0xA2D8B169
    Push(c, c.eax);  // 0051A360 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A361 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0051A367 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0051A36B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A374);  // 0051A36F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A374 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A378 push ecx
    c.esi = c.eax;  // 0051A379 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A37B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A37F push edx
    c.ecx = c.esi;  // 0051A380 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A387);  // 0051A382 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A387 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A38E jnz 0x0051A3AB
        c.eax = c.esp + 0x18u;  // 0051A390 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A394 push eax
        c.ecx = c.esp + 0x14u;  // 0051A395 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A399 push ecx
        c.ecx = c.esi;  // 0051A39A mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0051A39C mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 0051A3A0 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A3A9);  // 0051A3A4 call 0x004608A0
        c.eax = R32(c.eax);  // 0051A3A9 mov eax, [eax]
    }
    c.edx = R32(0x8C8510u);  // 0051A3AB mov edx, [0x008C8510]
    W32(c.eax + 0xCu, c.edx);  // 0051A3B1 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A3B4 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A3BA lea eax, [esp+0x18]
    c.edi = 0xA8D587E7u;  // 0051A3BE mov edi, 0xA8D587E7
    Push(c, c.eax);  // 0051A3C3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A3C4 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x555537BDu);  // 0051A3CA mov dword ptr [esp+0x14], 0x555537BD
    W32(c.esp + 0x1Cu, c.edi);  // 0051A3D2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A3DB);  // 0051A3D6 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A3DB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A3DF push ecx
    c.esi = c.eax;  // 0051A3E0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A3E2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A3E6 push edx
    c.ecx = c.esi;  // 0051A3E7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A3EE);  // 0051A3E9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A3EE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A3F5 jnz 0x0051A416
        c.eax = c.esp + 0x18u;  // 0051A3F7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A3FB push eax
        c.ecx = c.esp + 0x14u;  // 0051A3FC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A400 push ecx
        c.ecx = c.esi;  // 0051A401 mov ecx, esi
        W32(c.esp + 0x20u, 0x555537BDu);  // 0051A403 mov dword ptr [esp+0x20], 0x555537BD
        W32(c.esp + 0x24u, c.ebx);  // 0051A40B mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A414);  // 0051A40F call 0x004608A0
        c.eax = R32(c.eax);  // 0051A414 mov eax, [eax]
    }
    c.edx = R32(0x8C845Cu);  // 0051A416 mov edx, [0x008C845C]
    W32(c.eax + 0xCu, c.edx);  // 0051A41C mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A41F mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A425 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051A429 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A42A add ecx, 0x19C
    W32(c.esp + 0x14u, 0x555537BEu);  // 0051A430 mov dword ptr [esp+0x14], 0x555537BE
    W32(c.esp + 0x1Cu, c.edi);  // 0051A438 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A441);  // 0051A43C call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A441 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A445 push ecx
    c.esi = c.eax;  // 0051A446 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A448 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A44C push edx
    c.ecx = c.esi;  // 0051A44D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A454);  // 0051A44F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A454 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A45B jnz 0x0051A47C
        c.eax = c.esp + 0x18u;  // 0051A45D lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A461 push eax
        c.ecx = c.esp + 0x14u;  // 0051A462 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A466 push ecx
        c.ecx = c.esi;  // 0051A467 mov ecx, esi
        W32(c.esp + 0x20u, 0x555537BEu);  // 0051A469 mov dword ptr [esp+0x20], 0x555537BE
        W32(c.esp + 0x24u, c.ebx);  // 0051A471 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A47A);  // 0051A475 call 0x004608A0
        c.eax = R32(c.eax);  // 0051A47A mov eax, [eax]
    }
    c.edx = R32(0x8C8474u);  // 0051A47C mov edx, [0x008C8474]
    W32(c.eax + 0xCu, c.edx);  // 0051A482 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A485 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A48B lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051A48F push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A490 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x555537BFu);  // 0051A496 mov dword ptr [esp+0x14], 0x555537BF
    W32(c.esp + 0x1Cu, c.edi);  // 0051A49E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A4A7);  // 0051A4A2 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A4A7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A4AB push ecx
    c.esi = c.eax;  // 0051A4AC mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A4AE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A4B2 push edx
    c.ecx = c.esi;  // 0051A4B3 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A4BA);  // 0051A4B5 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A4BA mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A4C1 jnz 0x0051A4E2
        c.eax = c.esp + 0x18u;  // 0051A4C3 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A4C7 push eax
        c.ecx = c.esp + 0x14u;  // 0051A4C8 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A4CC push ecx
        c.ecx = c.esi;  // 0051A4CD mov ecx, esi
        W32(c.esp + 0x20u, 0x555537BFu);  // 0051A4CF mov dword ptr [esp+0x20], 0x555537BF
        W32(c.esp + 0x24u, c.ebx);  // 0051A4D7 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A4E0);  // 0051A4DB call 0x004608A0
        c.eax = R32(c.eax);  // 0051A4E0 mov eax, [eax]
    }
    c.edx = R32(0x8C8474u);  // 0051A4E2 mov edx, [0x008C8474]
    W32(c.eax + 0xCu, c.edx);  // 0051A4E8 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A4EB mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A4F1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051A4F5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A4F6 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x6CE9B0BCu);  // 0051A4FC mov dword ptr [esp+0x14], 0x6CE9B0BC
    W32(c.esp + 0x1Cu, c.edi);  // 0051A504 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A50D);  // 0051A508 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A50D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A511 push ecx
    c.esi = c.eax;  // 0051A512 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A514 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A518 push edx
    c.ecx = c.esi;  // 0051A519 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A520);  // 0051A51B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A520 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A527 jnz 0x0051A548
        c.eax = c.esp + 0x18u;  // 0051A529 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A52D push eax
        c.ecx = c.esp + 0x14u;  // 0051A52E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A532 push ecx
        c.ecx = c.esi;  // 0051A533 mov ecx, esi
        W32(c.esp + 0x20u, 0x6CE9B0BCu);  // 0051A535 mov dword ptr [esp+0x20], 0x6CE9B0BC
        W32(c.esp + 0x24u, c.ebx);  // 0051A53D mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A546);  // 0051A541 call 0x004608A0
        c.eax = R32(c.eax);  // 0051A546 mov eax, [eax]
    }
    c.edx = R32(0x8C8480u);  // 0051A548 mov edx, [0x008C8480]
    W32(c.eax + 0xCu, c.edx);  // 0051A54E mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A551 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A557 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051A55B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A55C add ecx, 0x19C
    W32(c.esp + 0x14u, 0x77B45ACu);  // 0051A562 mov dword ptr [esp+0x14], 0x77B45AC
    W32(c.esp + 0x1Cu, c.edi);  // 0051A56A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A573);  // 0051A56E call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A573 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A577 push ecx
    c.esi = c.eax;  // 0051A578 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A57A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A57E push edx
    c.ecx = c.esi;  // 0051A57F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A586);  // 0051A581 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A586 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A58D jnz 0x0051A5AE
        c.eax = c.esp + 0x18u;  // 0051A58F lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A593 push eax
        c.ecx = c.esp + 0x14u;  // 0051A594 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A598 push ecx
        c.ecx = c.esi;  // 0051A599 mov ecx, esi
        W32(c.esp + 0x20u, 0x77B45ACu);  // 0051A59B mov dword ptr [esp+0x20], 0x77B45AC
        W32(c.esp + 0x24u, c.ebx);  // 0051A5A3 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A5AC);  // 0051A5A7 call 0x004608A0
        c.eax = R32(c.eax);  // 0051A5AC mov eax, [eax]
    }
    c.edx = R32(0x8C8498u);  // 0051A5AE mov edx, [0x008C8498]
    W32(c.eax + 0xCu, c.edx);  // 0051A5B4 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A5B7 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A5BD lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051A5C1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A5C2 add ecx, 0x19C
    W32(c.esp + 0x14u, 0xED16BD53u);  // 0051A5C8 mov dword ptr [esp+0x14], 0xED16BD53
    W32(c.esp + 0x1Cu, c.edi);  // 0051A5D0 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A5D9);  // 0051A5D4 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A5D9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A5DD push ecx
    c.esi = c.eax;  // 0051A5DE mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A5E0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A5E4 push edx
    c.ecx = c.esi;  // 0051A5E5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A5EC);  // 0051A5E7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A5EC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A5F3 jnz 0x0051A614
        c.eax = c.esp + 0x18u;  // 0051A5F5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A5F9 push eax
        c.ecx = c.esp + 0x14u;  // 0051A5FA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A5FE push ecx
        c.ecx = c.esi;  // 0051A5FF mov ecx, esi
        W32(c.esp + 0x20u, 0xED16BD53u);  // 0051A601 mov dword ptr [esp+0x20], 0xED16BD53
        W32(c.esp + 0x24u, c.ebx);  // 0051A609 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A612);  // 0051A60D call 0x004608A0
        c.eax = R32(c.eax);  // 0051A612 mov eax, [eax]
    }
    c.edx = R32(0x8C84A4u);  // 0051A614 mov edx, [0x008C84A4]
    W32(c.eax + 0xCu, c.edx);  // 0051A61A mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A61D mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A623 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051A627 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A628 add ecx, 0x19C
    W32(c.esp + 0x14u, 0xA2D7B169u);  // 0051A62E mov dword ptr [esp+0x14], 0xA2D7B169
    W32(c.esp + 0x1Cu, c.edi);  // 0051A636 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A63F);  // 0051A63A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A63F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A643 push ecx
    c.esi = c.eax;  // 0051A644 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A646 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A64A push edx
    c.ecx = c.esi;  // 0051A64B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A652);  // 0051A64D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A652 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A659 jnz 0x0051A67A
        c.eax = c.esp + 0x18u;  // 0051A65B lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A65F push eax
        c.ecx = c.esp + 0x14u;  // 0051A660 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A664 push ecx
        c.ecx = c.esi;  // 0051A665 mov ecx, esi
        W32(c.esp + 0x20u, 0xA2D7B169u);  // 0051A667 mov dword ptr [esp+0x20], 0xA2D7B169
        W32(c.esp + 0x24u, c.ebx);  // 0051A66F mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A678);  // 0051A673 call 0x004608A0
        c.eax = R32(c.eax);  // 0051A678 mov eax, [eax]
    }
    c.edx = R32(0x8C84B0u);  // 0051A67A mov edx, [0x008C84B0]
    W32(c.eax + 0xCu, c.edx);  // 0051A680 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A683 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A689 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051A68D push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A68E add ecx, 0x19C
    W32(c.esp + 0x14u, 0x77B45B2u);  // 0051A694 mov dword ptr [esp+0x14], 0x77B45B2
    W32(c.esp + 0x1Cu, c.edi);  // 0051A69C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A6A5);  // 0051A6A0 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A6A5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A6A9 push ecx
    c.esi = c.eax;  // 0051A6AA mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A6AC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A6B0 push edx
    c.ecx = c.esi;  // 0051A6B1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A6B8);  // 0051A6B3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A6B8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A6BF jnz 0x0051A6E0
        c.eax = c.esp + 0x18u;  // 0051A6C1 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A6C5 push eax
        c.ecx = c.esp + 0x14u;  // 0051A6C6 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A6CA push ecx
        c.ecx = c.esi;  // 0051A6CB mov ecx, esi
        W32(c.esp + 0x20u, 0x77B45B2u);  // 0051A6CD mov dword ptr [esp+0x20], 0x77B45B2
        W32(c.esp + 0x24u, c.ebx);  // 0051A6D5 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A6DE);  // 0051A6D9 call 0x004608A0
        c.eax = R32(c.eax);  // 0051A6DE mov eax, [eax]
    }
    c.edx = R32(0x8C84E0u);  // 0051A6E0 mov edx, [0x008C84E0]
    W32(c.eax + 0xCu, c.edx);  // 0051A6E6 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A6E9 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A6EF lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051A6F3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A6F4 add ecx, 0x19C
    W32(c.esp + 0x14u, 0xED16C553u);  // 0051A6FA mov dword ptr [esp+0x14], 0xED16C553
    W32(c.esp + 0x1Cu, c.edi);  // 0051A702 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A70B);  // 0051A706 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A70B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A70F push ecx
    c.esi = c.eax;  // 0051A710 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A712 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A716 push edx
    c.ecx = c.esi;  // 0051A717 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A71E);  // 0051A719 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A71E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A725 jnz 0x0051A746
        c.eax = c.esp + 0x18u;  // 0051A727 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A72B push eax
        c.ecx = c.esp + 0x14u;  // 0051A72C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A730 push ecx
        c.ecx = c.esi;  // 0051A731 mov ecx, esi
        W32(c.esp + 0x20u, 0xED16C553u);  // 0051A733 mov dword ptr [esp+0x20], 0xED16C553
        W32(c.esp + 0x24u, c.ebx);  // 0051A73B mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A744);  // 0051A73F call 0x004608A0
        c.eax = R32(c.eax);  // 0051A744 mov eax, [eax]
    }
    c.edx = R32(0x8C84ECu);  // 0051A746 mov edx, [0x008C84EC]
    W32(c.eax + 0xCu, c.edx);  // 0051A74C mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A74F mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A755 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051A759 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A75A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0051A760 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0051A764 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A76D);  // 0051A768 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A76D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A771 push ecx
    c.esi = c.eax;  // 0051A772 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A774 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A778 push edx
    c.ecx = c.esi;  // 0051A779 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A780);  // 0051A77B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A780 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A787 jnz 0x0051A7A4
        c.eax = c.esp + 0x18u;  // 0051A789 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A78D push eax
        c.ecx = c.esp + 0x14u;  // 0051A78E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A792 push ecx
        c.ecx = c.esi;  // 0051A793 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0051A795 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 0051A799 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A7A2);  // 0051A79D call 0x004608A0
        c.eax = R32(c.eax);  // 0051A7A2 mov eax, [eax]
    }
    c.edx = R32(0x8C84F8u);  // 0051A7A4 mov edx, [0x008C84F8]
    W32(c.eax + 0xCu, c.edx);  // 0051A7AA mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A7AD mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A7B3 lea eax, [esp+0x18]
    c.ebp = 0x6CE9B0BCu;  // 0051A7B7 mov ebp, 0x6CE9B0BC
    Push(c, c.eax);  // 0051A7BC push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A7BD add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0051A7C3 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0051A7C7 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A7D0);  // 0051A7CB call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A7D0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A7D4 push ecx
    c.esi = c.eax;  // 0051A7D5 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A7D7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A7DB push edx
    c.ecx = c.esi;  // 0051A7DC mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A7E3);  // 0051A7DE call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A7E3 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A7EA jnz 0x0051A818
        c.eax = c.esp + 0x18u;  // 0051A7EC lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A7F0 push eax
        c.ecx = c.esp + 0x14u;  // 0051A7F1 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A7F5 push ecx
        c.ecx = c.esi;  // 0051A7F6 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0051A7F8 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 0051A7FC mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x0051A805);  // 0051A800 call 0x004608A0
        c.eax = R32(c.eax);  // 0051A805 mov eax, [eax]
        c.edx = R32(0x8C8480u);  // 0051A807 mov edx, [0x008C8480]
        W32(c.eax + 0xCu, c.edx);  // 0051A80D mov [eax+0x0C], edx
        c.edi = Pop(c);  // 0051A810 pop edi
        c.esi = Pop(c);  // 0051A811 pop esi
        c.ebp = Pop(c);  // 0051A812 pop ebp
        c.ebx = Pop(c);  // 0051A813 pop ebx
        c.esp = c.ebp;  // 0051A814 mov esp, ebp
        c.ebp = Pop(c);  // 0051A816 pop ebp
        return Ret(c);  // 0051A817 ret
    }
    c.ecx = R32(0x8C8480u);  // 0051A818 mov ecx, [0x008C8480]
    c.edi = Pop(c);  // 0051A81E pop edi
    W32(c.eax + 0xCu, c.ecx);  // 0051A81F mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 0051A822 pop esi
    c.ebp = Pop(c);  // 0051A823 pop ebp
    c.ebx = Pop(c);  // 0051A824 pop ebx
    c.esp = c.ebp;  // 0051A825 mov esp, ebp
    c.ebp = Pop(c);  // 0051A827 pop ebp
    return Ret(c);  // 0051A828 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EC2B0) { decomp::LevelScript_kasserine_pass_AnimHandles_generic_human(ctx); }
DECOMP_FUNC(00511860) { decomp::BroLvl_kasspass_GetFunctionByHash(ctx); }
DECOMP_FUNC(005195E0) { decomp::BroLvl_kasspass_BuildHashMaps2(ctx); }
DECOMP_FUNC(00519FC0) { decomp::BroLvl_kasspass_BuildHashMaps(ctx); }
