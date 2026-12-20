// script / DRAGEETH mission section, agent 1 round 70: drageeth level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// LevelScript_dragons_teeth_CallFunctionByHash (007A8280): calls Scr_AddThreadImport, Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThread_ent_i_ent_PROLOGUE, Scr_StartThread_ent_ent_PROLOGUE
void LevelScript_dragons_teeth_CallFunctionByHash(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 007A8280 mov eax, [esp+0x04]
    if (c.eax <= 0x80DD5503u) {  // 007A8289 jnbe 0x007A862A
        if (c.eax != 0x80DD5503u) {  // 007A828F jz 0x007A861D
            if (c.eax <= 0x450E571Au) {  // 007A829A jnbe 0x007A847E
                if (c.eax != 0x450E571Au) {  // 007A82A0 jz 0x007A845D
                    if (c.eax <= 0xBC95135u) {  // 007A82AB jnbe 0x007A8382
                        if (c.eax != 0xBC95135u) {  // 007A82B1 jz 0x007A836B
                            if (c.eax <= 0x3305D88u) {  // 007A82BC jnbe 0x007A832B
                                if (c.eax != 0x3305D88u) {  // 007A82BE jz 0x007A8319
                                    if (c.eax != 0x24380Au) {  // 007A82C5 jz 0x007A8307
                                        if (c.eax != 0xEEF386u) {  // 007A82CC jz 0x007A82E6
                                            if (c.eax != 0x257055Au) goto loc_007A895B;  // 007A82D3 jnz 0x007A895B
                                            Push(c, c.ecx);  // 007A82D9 push ecx
                                            c.eax = c.esp;  // 007A82DA mov eax, esp
                                            Push(c, 0x79F6B0u);  // 007A82DC push 0x79F6B0
                                            goto loc_007A8987;  // 007A82E1 jmp 0x007A8987
                                        }
                                        c.edx = R32(c.esp + 0x8u);  // 007A82E6 mov edx, [esp+0x08]
                                        Push(c, c.ecx);  // 007A82EA push ecx
                                        c.eax = c.esp;  // 007A82EB mov eax, esp
                                        Push(c, 0x7A81C0u);  // 007A82ED push 0x7A81C0
                                        Push(c, 0x0u);  // 007A82F2 push 0x00
                                        Push(c, 0x0u);  // 007A82F4 push 0x00
                                        Push(c, 0x0u);  // 007A82F6 push 0x00
                                        Push(c, 0x0u);  // 007A82F8 push 0x00
                                        W32(c.eax, c.edx);  // 007A82FA mov [eax], edx
                                        CallAt(c, 0x0011A910, 0x007A8301);  // 007A82FC call 0x0011A910
                                        c.esp = c.esp + 0x18u;  // 007A8301 add esp, 0x18
                                        SetLow8(c.eax, 0x1u);  // 007A8304 mov al, 0x01
                                        return Ret(c);  // 007A8306 ret
                                    }
                                    c.eax = c.esp + 0xCu;  // 007A8307 lea eax, [esp+0x0C]
                                    Push(c, c.eax);  // 007A830B push eax
                                    Push(c, c.ecx);  // 007A830C push ecx
                                    c.eax = c.esp;  // 007A830D mov eax, esp
                                    Push(c, 0x19B6B0u);  // 007A830F push 0x19B6B0
                                    goto loc_007A87F8;  // 007A8314 jmp 0x007A87F8
                                }
                                c.edx = c.esp + 0xCu;  // 007A8319 lea edx, [esp+0x0C]
                                Push(c, c.edx);  // 007A831D push edx
                                Push(c, c.ecx);  // 007A831E push ecx
                                c.eax = c.esp;  // 007A831F mov eax, esp
                                Push(c, 0x1288E0u);  // 007A8321 push 0x1288E0
                                goto loc_007A87F8;  // 007A8326 jmp 0x007A87F8
                            }
                            if (c.eax != 0x461F214u) {  // 007A8330 jz 0x007A835E
                                if (c.eax != 0x515C11Cu) goto loc_007A895B;  // 007A8337 jnz 0x007A895B
                                c.edx = R32(c.esp + 0x8u);  // 007A833D mov edx, [esp+0x08]
                                Push(c, c.ecx);  // 007A8341 push ecx
                                c.eax = c.esp;  // 007A8342 mov eax, esp
                                Push(c, 0x14F560u);  // 007A8344 push 0x14F560
                                Push(c, 0x0u);  // 007A8349 push 0x00
                                Push(c, 0x0u);  // 007A834B push 0x00
                                Push(c, 0x0u);  // 007A834D push 0x00
                                Push(c, 0x0u);  // 007A834F push 0x00
                                W32(c.eax, c.edx);  // 007A8351 mov [eax], edx
                                CallAt(c, 0x0011A910, 0x007A8358);  // 007A8353 call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 007A8358 add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 007A835B mov al, 0x01
                                return Ret(c);  // 007A835D ret
                            }
                            Push(c, c.ecx);  // 007A835E push ecx
                            c.eax = c.esp;  // 007A835F mov eax, esp
                            Push(c, 0x79CA10u);  // 007A8361 push 0x79CA10
                            goto loc_007A8987;  // 007A8366 jmp 0x007A8987
                        }
                        c.eax = c.esp + 0xCu;  // 007A836B lea eax, [esp+0x0C]
                        Push(c, c.eax);  // 007A836F push eax
                        c.ecx = c.esp + 0x8u;  // 007A8370 lea ecx, [esp+0x08]
                        Push(c, c.ecx);  // 007A8374 push ecx
                        Push(c, c.ecx);  // 007A8375 push ecx
                        c.eax = c.esp;  // 007A8376 mov eax, esp
                        Push(c, 0x19B540u);  // 007A8378 push 0x19B540
                        goto loc_007A86EE;  // 007A837D jmp 0x007A86EE
                    }
                    if (c.eax <= 0x37332270u) {  // 007A8387 jnbe 0x007A842C
                        if (c.eax != 0x37332270u) {  // 007A838D jz 0x007A840B
                            if (c.eax != 0x20897A02u) {  // 007A8394 jz 0x007A83FE
                                if (c.eax != 0x298C2323u) {  // 007A839B jz 0x007A83DD
                                    if (c.eax != 0x3628E4EBu) goto loc_007A895B;  // 007A83A2 jnz 0x007A895B
                                    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 007A83A8 cvttss2si eax, [esp+0x14]
                                    c.ecx = c.esp + 0x4u;  // 007A83AE lea ecx, [esp+0x04]
                                    Push(c, c.ecx);  // 007A83B2 push ecx
                                    c.edx = c.esp + 0x10u;  // 007A83B3 lea edx, [esp+0x10]
                                    Push(c, c.edx);  // 007A83B7 push edx
                                    Push(c, c.ecx);  // 007A83B8 push ecx
                                    c.ecx = R32(c.esp + 0x14u);  // 007A83B9 mov ecx, [esp+0x14]
                                    W32(c.esp + 0x10u, c.eax);  // 007A83BD mov [esp+0x10], eax
                                    c.eax = c.esp;  // 007A83C1 mov eax, esp
                                    Push(c, 0x123C00u);  // 007A83C3 push 0x123C00
                                    Push(c, 0x0u);  // 007A83C8 push 0x00
                                    Push(c, 0x0u);  // 007A83CA push 0x00
                                    Push(c, 0x0u);  // 007A83CC push 0x00
                                    Push(c, 0x0u);  // 007A83CE push 0x00
                                    W32(c.eax, c.ecx);  // 007A83D0 mov [eax], ecx
                                    CallAt(c, 0x0045AD90, 0x007A83D7);  // 007A83D2 call 0x0045AD90
                                    c.esp = c.esp + 0x20u;  // 007A83D7 add esp, 0x20
                                    SetLow8(c.eax, 0x1u);  // 007A83DA mov al, 0x01
                                    return Ret(c);  // 007A83DC ret
                                }
                                c.edx = R32(c.esp + 0x8u);  // 007A83DD mov edx, [esp+0x08]
                                Push(c, c.ecx);  // 007A83E1 push ecx
                                c.eax = c.esp;  // 007A83E2 mov eax, esp
                                Push(c, 0x79AFC0u);  // 007A83E4 push 0x79AFC0
                                Push(c, 0x0u);  // 007A83E9 push 0x00
                                Push(c, 0x0u);  // 007A83EB push 0x00
                                Push(c, 0x0u);  // 007A83ED push 0x00
                                Push(c, 0x0u);  // 007A83EF push 0x00
                                W32(c.eax, c.edx);  // 007A83F1 mov [eax], edx
                                CallAt(c, 0x0011A910, 0x007A83F8);  // 007A83F3 call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 007A83F8 add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 007A83FB mov al, 0x01
                                return Ret(c);  // 007A83FD ret
                            }
                            Push(c, c.ecx);  // 007A83FE push ecx
                            c.eax = c.esp;  // 007A83FF mov eax, esp
                            Push(c, 0x79A9E0u);  // 007A8401 push 0x79A9E0
                            goto loc_007A8987;  // 007A8406 jmp 0x007A8987
                        }
                        c.edx = R32(c.esp + 0x8u);  // 007A840B mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 007A840F push ecx
                        c.eax = c.esp;  // 007A8410 mov eax, esp
                        Push(c, 0x128FF0u);  // 007A8412 push 0x128FF0
                        Push(c, 0x0u);  // 007A8417 push 0x00
                        Push(c, 0x0u);  // 007A8419 push 0x00
                        Push(c, 0x0u);  // 007A841B push 0x00
                        Push(c, 0x0u);  // 007A841D push 0x00
                        W32(c.eax, c.edx);  // 007A841F mov [eax], edx
                        CallAt(c, 0x0011A910, 0x007A8426);  // 007A8421 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 007A8426 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 007A8429 mov al, 0x01
                        return Ret(c);  // 007A842B ret
                    }
                    if (c.eax != 0x3A523A33u) {  // 007A8431 jz 0x007A844B
                        if (c.eax != 0x4239D5BEu) goto loc_007A895B;  // 007A8438 jnz 0x007A895B
                        Push(c, c.ecx);  // 007A843E push ecx
                        c.eax = c.esp;  // 007A843F mov eax, esp
                        Push(c, 0x791E80u);  // 007A8441 push 0x791E80
                        goto loc_007A8987;  // 007A8446 jmp 0x007A8987
                    }
                    c.edx = c.esp + 0xCu;  // 007A844B lea edx, [esp+0x0C]
                    Push(c, c.edx);  // 007A844F push edx
                    Push(c, c.ecx);  // 007A8450 push ecx
                    c.eax = c.esp;  // 007A8451 mov eax, esp
                    Push(c, 0x19B440u);  // 007A8453 push 0x19B440
                    goto loc_007A87F8;  // 007A8458 jmp 0x007A87F8
                }
                c.edx = R32(c.esp + 0x8u);  // 007A845D mov edx, [esp+0x08]
                Push(c, c.ecx);  // 007A8461 push ecx
                c.eax = c.esp;  // 007A8462 mov eax, esp
                Push(c, 0x7A6A90u);  // 007A8464 push 0x7A6A90
                Push(c, 0x0u);  // 007A8469 push 0x00
                Push(c, 0x0u);  // 007A846B push 0x00
                Push(c, 0x0u);  // 007A846D push 0x00
                Push(c, 0x0u);  // 007A846F push 0x00
                W32(c.eax, c.edx);  // 007A8471 mov [eax], edx
                CallAt(c, 0x0011A910, 0x007A8478);  // 007A8473 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 007A8478 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 007A847B mov al, 0x01
                return Ret(c);  // 007A847D ret
            }
            if (c.eax <= 0x67B6DD38u) {  // 007A8483 jnbe 0x007A855A
                if (c.eax != 0x67B6DD38u) {  // 007A8489 jz 0x007A854D
                    if (c.eax <= 0x551D0DF4u) {  // 007A8494 jnbe 0x007A850D
                        if (c.eax != 0x551D0DF4u) {  // 007A8496 jz 0x007A84EC
                            if (c.eax != 0x480D26A2u) {  // 007A849D jz 0x007A84DF
                                if (c.eax != 0x4D100B0Fu) {  // 007A84A4 jz 0x007A84BE
                                    if (c.eax != 0x526D4537u) goto loc_007A895B;  // 007A84AB jnz 0x007A895B
                                    Push(c, c.ecx);  // 007A84B1 push ecx
                                    c.eax = c.esp;  // 007A84B2 mov eax, esp
                                    Push(c, 0x18C190u);  // 007A84B4 push 0x18C190
                                    goto loc_007A8987;  // 007A84B9 jmp 0x007A8987
                                }
                                c.edx = R32(c.esp + 0x8u);  // 007A84BE mov edx, [esp+0x08]
                                Push(c, c.ecx);  // 007A84C2 push ecx
                                c.eax = c.esp;  // 007A84C3 mov eax, esp
                                Push(c, 0x130B50u);  // 007A84C5 push 0x130B50
                                Push(c, 0x0u);  // 007A84CA push 0x00
                                Push(c, 0x0u);  // 007A84CC push 0x00
                                Push(c, 0x0u);  // 007A84CE push 0x00
                                Push(c, 0x0u);  // 007A84D0 push 0x00
                                W32(c.eax, c.edx);  // 007A84D2 mov [eax], edx
                                CallAt(c, 0x0011A910, 0x007A84D9);  // 007A84D4 call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 007A84D9 add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 007A84DC mov al, 0x01
                                return Ret(c);  // 007A84DE ret
                            }
                            Push(c, c.ecx);  // 007A84DF push ecx
                            c.eax = c.esp;  // 007A84E0 mov eax, esp
                            Push(c, 0x79C910u);  // 007A84E2 push 0x79C910
                            goto loc_007A8987;  // 007A84E7 jmp 0x007A8987
                        }
                        c.edx = R32(c.esp + 0x8u);  // 007A84EC mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 007A84F0 push ecx
                        c.eax = c.esp;  // 007A84F1 mov eax, esp
                        Push(c, 0x79C6A0u);  // 007A84F3 push 0x79C6A0
                        Push(c, 0x0u);  // 007A84F8 push 0x00
                        Push(c, 0x0u);  // 007A84FA push 0x00
                        Push(c, 0x0u);  // 007A84FC push 0x00
                        Push(c, 0x0u);  // 007A84FE push 0x00
                        W32(c.eax, c.edx);  // 007A8500 mov [eax], edx
                        CallAt(c, 0x0011A910, 0x007A8507);  // 007A8502 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 007A8507 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 007A850A mov al, 0x01
                        return Ret(c);  // 007A850C ret
                    }
                    if (c.eax != 0x60EAFD11u) {  // 007A8512 jz 0x007A852C
                        if (c.eax != 0x63DB0793u) goto loc_007A895B;  // 007A8519 jnz 0x007A895B
                        Push(c, c.ecx);  // 007A851F push ecx
                        c.eax = c.esp;  // 007A8520 mov eax, esp
                        Push(c, 0x7965F0u);  // 007A8522 push 0x7965F0
                        goto loc_007A8987;  // 007A8527 jmp 0x007A8987
                    }
                    c.edx = R32(c.esp + 0x8u);  // 007A852C mov edx, [esp+0x08]
                    Push(c, c.ecx);  // 007A8530 push ecx
                    c.eax = c.esp;  // 007A8531 mov eax, esp
                    Push(c, 0x792BA0u);  // 007A8533 push 0x792BA0
                    Push(c, 0x0u);  // 007A8538 push 0x00
                    Push(c, 0x0u);  // 007A853A push 0x00
                    Push(c, 0x0u);  // 007A853C push 0x00
                    Push(c, 0x0u);  // 007A853E push 0x00
                    W32(c.eax, c.edx);  // 007A8540 mov [eax], edx
                    CallAt(c, 0x0011A910, 0x007A8547);  // 007A8542 call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 007A8547 add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 007A854A mov al, 0x01
                    return Ret(c);  // 007A854C ret
                }
                Push(c, c.ecx);  // 007A854D push ecx
                c.eax = c.esp;  // 007A854E mov eax, esp
                Push(c, 0x78F980u);  // 007A8550 push 0x78F980
                goto loc_007A8987;  // 007A8555 jmp 0x007A8987
            }
            if (c.eax <= 0x7BDB8BFDu) {  // 007A855F jnbe 0x007A85DD
                if (c.eax != 0x7BDB8BFDu) {  // 007A8561 jz 0x007A85BC
                    if (c.eax != 0x6E3830C1u) {  // 007A8568 jz 0x007A85AF
                        if (c.eax != 0x75B21E35u) {  // 007A856F jz 0x007A858E
                            if (c.eax != 0x7803136Cu) goto loc_007A895B;  // 007A8576 jnz 0x007A895B
                            c.edx = c.esp + 0xCu;  // 007A857C lea edx, [esp+0x0C]
                            Push(c, c.edx);  // 007A8580 push edx
                            Push(c, c.ecx);  // 007A8581 push ecx
                            c.eax = c.esp;  // 007A8582 mov eax, esp
                            Push(c, 0x19B760u);  // 007A8584 push 0x19B760
                            goto loc_007A87F8;  // 007A8589 jmp 0x007A87F8
                        }
                        c.edx = R32(c.esp + 0x8u);  // 007A858E mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 007A8592 push ecx
                        c.eax = c.esp;  // 007A8593 mov eax, esp
                        Push(c, 0x137D60u);  // 007A8595 push 0x137D60
                        Push(c, 0x0u);  // 007A859A push 0x00
                        Push(c, 0x0u);  // 007A859C push 0x00
                        Push(c, 0x0u);  // 007A859E push 0x00
                        Push(c, 0x0u);  // 007A85A0 push 0x00
                        W32(c.eax, c.edx);  // 007A85A2 mov [eax], edx
                        CallAt(c, 0x0011A910, 0x007A85A9);  // 007A85A4 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 007A85A9 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 007A85AC mov al, 0x01
                        return Ret(c);  // 007A85AE ret
                    }
                    Push(c, c.ecx);  // 007A85AF push ecx
                    c.eax = c.esp;  // 007A85B0 mov eax, esp
                    Push(c, 0x154990u);  // 007A85B2 push 0x154990
                    goto loc_007A8987;  // 007A85B7 jmp 0x007A8987
                }
                c.edx = R32(c.esp + 0x8u);  // 007A85BC mov edx, [esp+0x08]
                Push(c, c.ecx);  // 007A85C0 push ecx
                c.eax = c.esp;  // 007A85C1 mov eax, esp
                Push(c, 0x138BA0u);  // 007A85C3 push 0x138BA0
                Push(c, 0x0u);  // 007A85C8 push 0x00
                Push(c, 0x0u);  // 007A85CA push 0x00
                Push(c, 0x0u);  // 007A85CC push 0x00
                Push(c, 0x0u);  // 007A85CE push 0x00
                W32(c.eax, c.edx);  // 007A85D0 mov [eax], edx
                CallAt(c, 0x0011A910, 0x007A85D7);  // 007A85D2 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 007A85D7 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 007A85DA mov al, 0x01
                return Ret(c);  // 007A85DC ret
            }
            if (c.eax != 0x7C2D6D78u) {  // 007A85E2 jz 0x007A85FC
                if (c.eax != 0x7FEC6631u) goto loc_007A895B;  // 007A85E9 jnz 0x007A895B
                Push(c, c.ecx);  // 007A85EF push ecx
                c.eax = c.esp;  // 007A85F0 mov eax, esp
                Push(c, 0x79DD40u);  // 007A85F2 push 0x79DD40
                goto loc_007A8987;  // 007A85F7 jmp 0x007A8987
            }
            c.edx = R32(c.esp + 0x8u);  // 007A85FC mov edx, [esp+0x08]
            Push(c, c.ecx);  // 007A8600 push ecx
            c.eax = c.esp;  // 007A8601 mov eax, esp
            Push(c, 0x78F940u);  // 007A8603 push 0x78F940
            Push(c, 0x0u);  // 007A8608 push 0x00
            Push(c, 0x0u);  // 007A860A push 0x00
            Push(c, 0x0u);  // 007A860C push 0x00
            Push(c, 0x0u);  // 007A860E push 0x00
            W32(c.eax, c.edx);  // 007A8610 mov [eax], edx
            CallAt(c, 0x0011A910, 0x007A8617);  // 007A8612 call 0x0011A910
            c.esp = c.esp + 0x18u;  // 007A8617 add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 007A861A mov al, 0x01
            return Ret(c);  // 007A861C ret
        }
        Push(c, c.ecx);  // 007A861D push ecx
        c.eax = c.esp;  // 007A861E mov eax, esp
        Push(c, 0x799D00u);  // 007A8620 push 0x799D00
        goto loc_007A8987;  // 007A8625 jmp 0x007A8987
    }
    if (c.eax > 0xC3A3968Au) goto loc_007A8811;  // 007A862F jnbe 0x007A8811
    if (c.eax == 0xC3A3968Au) goto loc_007A87EB;  // 007A8635 jz 0x007A87EB
    if (c.eax > 0x9B080EAAu) goto loc_007A873F;  // 007A8640 jnbe 0x007A873F
    if (c.eax == 0x9B080EAAu) goto loc_007A871E;  // 007A8646 jz 0x007A871E
    if (c.eax <= 0x8A375BD0u) {  // 007A8651 jnbe 0x007A86CA
        if (c.eax != 0x8A375BD0u) {  // 007A8653 jz 0x007A86BD
            if (c.eax != 0x82A4A831u) {  // 007A865A jz 0x007A869C
                if (c.eax != 0x82AC988Fu) {  // 007A8661 jz 0x007A868F
                    if (c.eax != 0x83D4C508u) goto loc_007A895B;  // 007A8668 jnz 0x007A895B
                    c.edx = R32(c.esp + 0x8u);  // 007A866E mov edx, [esp+0x08]
                    Push(c, c.ecx);  // 007A8672 push ecx
                    c.eax = c.esp;  // 007A8673 mov eax, esp
                    Push(c, 0x795770u);  // 007A8675 push 0x795770
                    Push(c, 0x0u);  // 007A867A push 0x00
                    Push(c, 0x0u);  // 007A867C push 0x00
                    Push(c, 0x0u);  // 007A867E push 0x00
                    Push(c, 0x0u);  // 007A8680 push 0x00
                    W32(c.eax, c.edx);  // 007A8682 mov [eax], edx
                    CallAt(c, 0x0011A910, 0x007A8689);  // 007A8684 call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 007A8689 add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 007A868C mov al, 0x01
                    return Ret(c);  // 007A868E ret
                }
                Push(c, c.ecx);  // 007A868F push ecx
                c.eax = c.esp;  // 007A8690 mov eax, esp
                Push(c, 0x78FA30u);  // 007A8692 push 0x78FA30
                goto loc_007A8987;  // 007A8697 jmp 0x007A8987
            }
            c.edx = R32(c.esp + 0x8u);  // 007A869C mov edx, [esp+0x08]
            Push(c, c.ecx);  // 007A86A0 push ecx
            c.eax = c.esp;  // 007A86A1 mov eax, esp
            Push(c, 0x1BE170u);  // 007A86A3 push 0x1BE170
            Push(c, 0x0u);  // 007A86A8 push 0x00
            Push(c, 0x0u);  // 007A86AA push 0x00
            Push(c, 0x0u);  // 007A86AC push 0x00
            Push(c, 0x0u);  // 007A86AE push 0x00
            W32(c.eax, c.edx);  // 007A86B0 mov [eax], edx
            CallAt(c, 0x0011A910, 0x007A86B7);  // 007A86B2 call 0x0011A910
            c.esp = c.esp + 0x18u;  // 007A86B7 add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 007A86BA mov al, 0x01
            return Ret(c);  // 007A86BC ret
        }
        Push(c, c.ecx);  // 007A86BD push ecx
        c.eax = c.esp;  // 007A86BE mov eax, esp
        Push(c, 0x7965C0u);  // 007A86C0 push 0x7965C0
        goto loc_007A8987;  // 007A86C5 jmp 0x007A8987
    }
    if (c.eax == 0x9537FF97u) goto loc_007A8711;  // 007A86CF jz 0x007A8711
    if (c.eax != 0x9AF90F54u) goto loc_007A895B;  // 007A86D6 jnz 0x007A895B
    c.eax = c.esp + 0xCu;  // 007A86DC lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007A86E0 push eax
    c.ecx = c.esp + 0x8u;  // 007A86E1 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007A86E5 push ecx
    Push(c, c.ecx);  // 007A86E6 push ecx
    c.eax = c.esp;  // 007A86E7 mov eax, esp
    Push(c, 0x19B390u);  // 007A86E9 push 0x19B390
loc_007A86EE:
    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x24u)));  // 007A86EE cvttss2si edx, [esp+0x24]
    Push(c, 0x0u);  // 007A86F4 push 0x00
    Push(c, 0x0u);  // 007A86F6 push 0x00
    W32(c.esp + 0x1Cu, c.edx);  // 007A86F8 mov [esp+0x1C], edx
    c.edx = R32(c.esp + 0x20u);  // 007A86FC mov edx, [esp+0x20]
    Push(c, 0x0u);  // 007A8700 push 0x00
    Push(c, 0x0u);  // 007A8702 push 0x00
    W32(c.eax, c.edx);  // 007A8704 mov [eax], edx
    CallAt(c, 0x0045BBB0, 0x007A870B);  // 007A8706 call 0x0045BBB0
    c.esp = c.esp + 0x20u;  // 007A870B add esp, 0x20
    SetLow8(c.eax, 0x1u);  // 007A870E mov al, 0x01
    return Ret(c);  // 007A8710 ret
loc_007A8711:
    Push(c, c.ecx);  // 007A8711 push ecx
    c.eax = c.esp;  // 007A8712 mov eax, esp
    Push(c, 0x120E40u);  // 007A8714 push 0x120E40
    goto loc_007A8987;  // 007A8719 jmp 0x007A8987
loc_007A871E:
    c.edx = R32(c.esp + 0x8u);  // 007A871E mov edx, [esp+0x08]
    Push(c, c.ecx);  // 007A8722 push ecx
    c.eax = c.esp;  // 007A8723 mov eax, esp
    Push(c, 0x79CC40u);  // 007A8725 push 0x79CC40
    Push(c, 0x0u);  // 007A872A push 0x00
    Push(c, 0x0u);  // 007A872C push 0x00
    Push(c, 0x0u);  // 007A872E push 0x00
    Push(c, 0x0u);  // 007A8730 push 0x00
    W32(c.eax, c.edx);  // 007A8732 mov [eax], edx
    CallAt(c, 0x0011A910, 0x007A8739);  // 007A8734 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007A8739 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 007A873C mov al, 0x01
    return Ret(c);  // 007A873E ret
loc_007A873F:
    if (c.eax <= 0xADBE0D94u) {  // 007A8744 jnbe 0x007A87AB
        if (c.eax != 0xADBE0D94u) {  // 007A8746 jz 0x007A879C
            if (c.eax != 0x9B0B0EAAu) {  // 007A874D jz 0x007A878F
                if (c.eax != 0x9EECE3FEu) {  // 007A8754 jz 0x007A876E
                    if (c.eax != 0xAA86ED7Au) goto loc_007A895B;  // 007A875B jnz 0x007A895B
                    Push(c, c.ecx);  // 007A8761 push ecx
                    c.eax = c.esp;  // 007A8762 mov eax, esp
                    Push(c, 0x79C9B0u);  // 007A8764 push 0x79C9B0
                    goto loc_007A8987;  // 007A8769 jmp 0x007A8987
                }
                c.edx = R32(c.esp + 0x8u);  // 007A876E mov edx, [esp+0x08]
                Push(c, c.ecx);  // 007A8772 push ecx
                c.eax = c.esp;  // 007A8773 mov eax, esp
                Push(c, 0x14F000u);  // 007A8775 push 0x14F000
                Push(c, 0x0u);  // 007A877A push 0x00
                Push(c, 0x0u);  // 007A877C push 0x00
                Push(c, 0x0u);  // 007A877E push 0x00
                Push(c, 0x0u);  // 007A8780 push 0x00
                W32(c.eax, c.edx);  // 007A8782 mov [eax], edx
                CallAt(c, 0x0011A910, 0x007A8789);  // 007A8784 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 007A8789 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 007A878C mov al, 0x01
                return Ret(c);  // 007A878E ret
            }
            Push(c, c.ecx);  // 007A878F push ecx
            c.eax = c.esp;  // 007A8790 mov eax, esp
            Push(c, 0x79CCE0u);  // 007A8792 push 0x79CCE0
            goto loc_007A8987;  // 007A8797 jmp 0x007A8987
        }
        c.edx = c.esp + 0xCu;  // 007A879C lea edx, [esp+0x0C]
        Push(c, c.edx);  // 007A87A0 push edx
        Push(c, c.ecx);  // 007A87A1 push ecx
        c.eax = c.esp;  // 007A87A2 mov eax, esp
        Push(c, 0x181CF0u);  // 007A87A4 push 0x181CF0
        goto loc_007A87F8;  // 007A87A9 jmp 0x007A87F8
    }
    if (c.eax != 0xB84CE424u) {  // 007A87B0 jz 0x007A87DE
        if (c.eax != 0xC3021671u) goto loc_007A895B;  // 007A87B7 jnz 0x007A895B
        c.edx = R32(c.esp + 0x8u);  // 007A87BD mov edx, [esp+0x08]
        Push(c, c.ecx);  // 007A87C1 push ecx
        c.eax = c.esp;  // 007A87C2 mov eax, esp
        Push(c, 0x78FBF0u);  // 007A87C4 push 0x78FBF0
        Push(c, 0x0u);  // 007A87C9 push 0x00
        Push(c, 0x0u);  // 007A87CB push 0x00
        Push(c, 0x0u);  // 007A87CD push 0x00
        Push(c, 0x0u);  // 007A87CF push 0x00
        W32(c.eax, c.edx);  // 007A87D1 mov [eax], edx
        CallAt(c, 0x0011A910, 0x007A87D8);  // 007A87D3 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 007A87D8 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 007A87DB mov al, 0x01
        return Ret(c);  // 007A87DD ret
    }
    Push(c, c.ecx);  // 007A87DE push ecx
    c.eax = c.esp;  // 007A87DF mov eax, esp
    Push(c, 0x79C510u);  // 007A87E1 push 0x79C510
    goto loc_007A8987;  // 007A87E6 jmp 0x007A8987
loc_007A87EB:
    c.edx = c.esp + 0xCu;  // 007A87EB lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007A87EF push edx
    Push(c, c.ecx);  // 007A87F0 push ecx
    c.eax = c.esp;  // 007A87F1 mov eax, esp
    Push(c, 0x18C0B0u);  // 007A87F3 push 0x18C0B0
loc_007A87F8:
    c.ecx = R32(c.esp + 0x14u);  // 007A87F8 mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 007A87FC push 0x00
    Push(c, 0x0u);  // 007A87FE push 0x00
    Push(c, 0x0u);  // 007A8800 push 0x00
    Push(c, 0x0u);  // 007A8802 push 0x00
    W32(c.eax, c.ecx);  // 007A8804 mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x007A880B);  // 007A8806 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 007A880B add esp, 0x1C
    SetLow8(c.eax, 0x1u);  // 007A880E mov al, 0x01
    return Ret(c);  // 007A8810 ret
loc_007A8811:
    if (c.eax <= 0xF62AD5A2u) {  // 007A8816 jnbe 0x007A8901
        if (c.eax != 0xF62AD5A2u) {  // 007A881C jz 0x007A88E0
            if (c.eax <= 0xE42C4D6Au) {  // 007A8827 jnbe 0x007A88A0
                if (c.eax != 0xE42C4D6Au) {  // 007A8829 jz 0x007A8893
                    if (c.eax != 0xCE7E0554u) {  // 007A8830 jz 0x007A8872
                        if (c.eax != 0xD439AA53u) {  // 007A8837 jz 0x007A8865
                            if (c.eax != 0xE42C4D69u) goto loc_007A895B;  // 007A883E jnz 0x007A895B
                            c.edx = R32(c.esp + 0x8u);  // 007A8844 mov edx, [esp+0x08]
                            Push(c, c.ecx);  // 007A8848 push ecx
                            c.eax = c.esp;  // 007A8849 mov eax, esp
                            Push(c, 0x79EC20u);  // 007A884B push 0x79EC20
                            Push(c, 0x0u);  // 007A8850 push 0x00
                            Push(c, 0x0u);  // 007A8852 push 0x00
                            Push(c, 0x0u);  // 007A8854 push 0x00
                            Push(c, 0x0u);  // 007A8856 push 0x00
                            W32(c.eax, c.edx);  // 007A8858 mov [eax], edx
                            CallAt(c, 0x0011A910, 0x007A885F);  // 007A885A call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 007A885F add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 007A8862 mov al, 0x01
                            return Ret(c);  // 007A8864 ret
                        }
                        Push(c, c.ecx);  // 007A8865 push ecx
                        c.eax = c.esp;  // 007A8866 mov eax, esp
                        Push(c, 0x78FB90u);  // 007A8868 push 0x78FB90
                        goto loc_007A8987;  // 007A886D jmp 0x007A8987
                    }
                    c.edx = R32(c.esp + 0x8u);  // 007A8872 mov edx, [esp+0x08]
                    Push(c, c.ecx);  // 007A8876 push ecx
                    c.eax = c.esp;  // 007A8877 mov eax, esp
                    Push(c, 0x79DBD0u);  // 007A8879 push 0x79DBD0
                    Push(c, 0x0u);  // 007A887E push 0x00
                    Push(c, 0x0u);  // 007A8880 push 0x00
                    Push(c, 0x0u);  // 007A8882 push 0x00
                    Push(c, 0x0u);  // 007A8884 push 0x00
                    W32(c.eax, c.edx);  // 007A8886 mov [eax], edx
                    CallAt(c, 0x0011A910, 0x007A888D);  // 007A8888 call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 007A888D add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 007A8890 mov al, 0x01
                    return Ret(c);  // 007A8892 ret
                }
                Push(c, c.ecx);  // 007A8893 push ecx
                c.eax = c.esp;  // 007A8894 mov eax, esp
                Push(c, 0x79EB20u);  // 007A8896 push 0x79EB20
                goto loc_007A8987;  // 007A889B jmp 0x007A8987
            }
            if (c.eax != 0xE5F1AE79u) {  // 007A88A5 jz 0x007A88D3
                if (c.eax != 0xF25531F5u) goto loc_007A895B;  // 007A88AC jnz 0x007A895B
                c.edx = R32(c.esp + 0x8u);  // 007A88B2 mov edx, [esp+0x08]
                Push(c, c.ecx);  // 007A88B6 push ecx
                c.eax = c.esp;  // 007A88B7 mov eax, esp
                Push(c, 0x79DFB0u);  // 007A88B9 push 0x79DFB0
                Push(c, 0x0u);  // 007A88BE push 0x00
                Push(c, 0x0u);  // 007A88C0 push 0x00
                Push(c, 0x0u);  // 007A88C2 push 0x00
                Push(c, 0x0u);  // 007A88C4 push 0x00
                W32(c.eax, c.edx);  // 007A88C6 mov [eax], edx
                CallAt(c, 0x0011A910, 0x007A88CD);  // 007A88C8 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 007A88CD add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 007A88D0 mov al, 0x01
                return Ret(c);  // 007A88D2 ret
            }
            Push(c, c.ecx);  // 007A88D3 push ecx
            c.eax = c.esp;  // 007A88D4 mov eax, esp
            Push(c, 0x794E20u);  // 007A88D6 push 0x794E20
            goto loc_007A8987;  // 007A88DB jmp 0x007A8987
        }
        c.edx = R32(c.esp + 0x8u);  // 007A88E0 mov edx, [esp+0x08]
        Push(c, c.ecx);  // 007A88E4 push ecx
        c.eax = c.esp;  // 007A88E5 mov eax, esp
        Push(c, 0x79C590u);  // 007A88E7 push 0x79C590
        Push(c, 0x0u);  // 007A88EC push 0x00
        Push(c, 0x0u);  // 007A88EE push 0x00
        Push(c, 0x0u);  // 007A88F0 push 0x00
        Push(c, 0x0u);  // 007A88F2 push 0x00
        W32(c.eax, c.edx);  // 007A88F4 mov [eax], edx
        CallAt(c, 0x0011A910, 0x007A88FB);  // 007A88F6 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 007A88FB add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 007A88FE mov al, 0x01
        return Ret(c);  // 007A8900 ret
    }
    if (c.eax <= 0xFCCEE507u) {  // 007A8906 jnbe 0x007A894D
        if (c.eax != 0xFCCEE507u) {  // 007A8908 jz 0x007A8943
            if (c.eax != 0xF77DA5FDu) {  // 007A890F jz 0x007A8922
                if (c.eax != 0xF8429E4Bu) goto loc_007A895B;  // 007A8916 jnz 0x007A895B
                Push(c, c.ecx);  // 007A8918 push ecx
                c.eax = c.esp;  // 007A8919 mov eax, esp
                Push(c, 0x796640u);  // 007A891B push 0x796640
                goto loc_007A8987;  // 007A8920 jmp 0x007A8987
            }
            c.edx = R32(c.esp + 0x8u);  // 007A8922 mov edx, [esp+0x08]
            Push(c, c.ecx);  // 007A8926 push ecx
            c.eax = c.esp;  // 007A8927 mov eax, esp
            Push(c, 0x796410u);  // 007A8929 push 0x796410
            Push(c, 0x0u);  // 007A892E push 0x00
            Push(c, 0x0u);  // 007A8930 push 0x00
            Push(c, 0x0u);  // 007A8932 push 0x00
            Push(c, 0x0u);  // 007A8934 push 0x00
            W32(c.eax, c.edx);  // 007A8936 mov [eax], edx
            CallAt(c, 0x0011A910, 0x007A893D);  // 007A8938 call 0x0011A910
            c.esp = c.esp + 0x18u;  // 007A893D add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 007A8940 mov al, 0x01
            return Ret(c);  // 007A8942 ret
        }
        Push(c, c.ecx);  // 007A8943 push ecx
        c.eax = c.esp;  // 007A8944 mov eax, esp
        Push(c, 0x791210u);  // 007A8946 push 0x791210
        goto loc_007A8987;  // 007A894B jmp 0x007A8987
    }
    if (c.eax == 0xFEB3A855u) goto loc_007A897F;  // 007A8952 jz 0x007A897F
    if (c.eax == 0xFF04651Eu) goto loc_007A895E;  // 007A8959 jz 0x007A895E
loc_007A895B:
    SetLow8(c.eax, 0u);  // 007A895B xor al, al
    return Ret(c);  // 007A895D ret
loc_007A895E:
    c.edx = R32(c.esp + 0x8u);  // 007A895E mov edx, [esp+0x08]
    Push(c, c.ecx);  // 007A8962 push ecx
    c.eax = c.esp;  // 007A8963 mov eax, esp
    Push(c, 0x122CF0u);  // 007A8965 push 0x122CF0
    Push(c, 0x0u);  // 007A896A push 0x00
    Push(c, 0x0u);  // 007A896C push 0x00
    Push(c, 0x0u);  // 007A896E push 0x00
    Push(c, 0x0u);  // 007A8970 push 0x00
    W32(c.eax, c.edx);  // 007A8972 mov [eax], edx
    CallAt(c, 0x0011A910, 0x007A8979);  // 007A8974 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007A8979 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 007A897C mov al, 0x01
    return Ret(c);  // 007A897E ret
loc_007A897F:
    Push(c, c.ecx);  // 007A897F push ecx
    c.eax = c.esp;  // 007A8980 mov eax, esp
    Push(c, 0x120B00u);  // 007A8982 push 0x120B00
loc_007A8987:
    c.ecx = R32(c.esp + 0x10u);  // 007A8987 mov ecx, [esp+0x10]
    Push(c, 0x0u);  // 007A898B push 0x00
    Push(c, 0x0u);  // 007A898D push 0x00
    Push(c, 0x0u);  // 007A898F push 0x00
    Push(c, 0x0u);  // 007A8991 push 0x00
    W32(c.eax, c.ecx);  // 007A8993 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x007A899A);  // 007A8995 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007A899A add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 007A899D mov al, 0x01
    return Ret(c);  // 007A899F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007A8280) { decomp::LevelScript_dragons_teeth_CallFunctionByHash(ctx); }
