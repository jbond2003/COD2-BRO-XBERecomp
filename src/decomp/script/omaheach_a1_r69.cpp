// script / OMAHEACH mission section, agent 1 round 69: omaheach level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// LevelScript_omaha_beach_CallFunctionByHash (006C3960): calls Scr_AddThreadImport, Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThread_ent_i_ent_PROLOGUE, Scr_StartThread_ent_ent_PROLOGUE
void LevelScript_omaha_beach_CallFunctionByHash(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006C3960 mov eax, [esp+0x04]
    if (c.eax <= 0x83107C06u) {  // 006C3969 jnbe 0x006C3BF4
        if (c.eax != 0x83107C06u) {  // 006C396F jz 0x006C3BE7
            if (c.eax <= 0x3C10F9E3u) {  // 006C397A jnbe 0x006C3ABB
                if (c.eax != 0x3C10F9E3u) {  // 006C3980 jz 0x006C3AAE
                    if (c.eax <= 0xBC95135u) {  // 006C398B jnbe 0x006C3A22
                        if (c.eax != 0xBC95135u) {  // 006C3991 jz 0x006C3A0B
                            if (c.eax <= 0x4F9A5E3u) {  // 006C3998 jnbe 0x006C39DF
                                if (c.eax != 0x4F9A5E3u) {  // 006C399A jz 0x006C39D2
                                    if (c.eax != 0x24380Au) {  // 006C39A1 jz 0x006C39C0
                                        if (c.eax != 0x3305D88u) goto loc_006C3E14;  // 006C39A8 jnz 0x006C3E14
                                        c.eax = c.esp + 0xCu;  // 006C39AE lea eax, [esp+0x0C]
                                        Push(c, c.eax);  // 006C39B2 push eax
                                        Push(c, c.ecx);  // 006C39B3 push ecx
                                        c.eax = c.esp;  // 006C39B4 mov eax, esp
                                        Push(c, 0x1288E0u);  // 006C39B6 push 0x1288E0
                                        goto loc_006C3D86;  // 006C39BB jmp 0x006C3D86
                                    }
                                    c.edx = c.esp + 0xCu;  // 006C39C0 lea edx, [esp+0x0C]
                                    Push(c, c.edx);  // 006C39C4 push edx
                                    Push(c, c.ecx);  // 006C39C5 push ecx
                                    c.eax = c.esp;  // 006C39C6 mov eax, esp
                                    Push(c, 0x19B6B0u);  // 006C39C8 push 0x19B6B0
                                    goto loc_006C3D86;  // 006C39CD jmp 0x006C3D86
                                }
                                Push(c, c.ecx);  // 006C39D2 push ecx
                                c.eax = c.esp;  // 006C39D3 mov eax, esp
                                Push(c, 0x6C22C0u);  // 006C39D5 push 0x6C22C0
                                goto loc_006C3E4A;  // 006C39DA jmp 0x006C3E4A
                            }
                            if (c.eax != 0x515C11Cu) goto loc_006C3E14;  // 006C39E4 jnz 0x006C3E14
                            Push(c, c.ecx);  // 006C39EA push ecx
                            c.ecx = R32(c.esp + 0xCu);  // 006C39EB mov ecx, [esp+0x0C]
                            c.eax = c.esp;  // 006C39EF mov eax, esp
                            Push(c, 0x14F560u);  // 006C39F1 push 0x14F560
                            Push(c, 0x0u);  // 006C39F6 push 0x00
                            Push(c, 0x0u);  // 006C39F8 push 0x00
                            Push(c, 0x0u);  // 006C39FA push 0x00
                            Push(c, 0x0u);  // 006C39FC push 0x00
                            W32(c.eax, c.ecx);  // 006C39FE mov [eax], ecx
                            CallAt(c, 0x0011A910, 0x006C3A05);  // 006C3A00 call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 006C3A05 add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 006C3A08 mov al, 0x01
                            return Ret(c);  // 006C3A0A ret
                        }
                        c.eax = c.esp + 0xCu;  // 006C3A0B lea eax, [esp+0x0C]
                        Push(c, c.eax);  // 006C3A0F push eax
                        c.ecx = c.esp + 0x8u;  // 006C3A10 lea ecx, [esp+0x08]
                        Push(c, c.ecx);  // 006C3A14 push ecx
                        Push(c, c.ecx);  // 006C3A15 push ecx
                        c.eax = c.esp;  // 006C3A16 mov eax, esp
                        Push(c, 0x19B540u);  // 006C3A18 push 0x19B540
                        goto loc_006C3CD3;  // 006C3A1D jmp 0x006C3CD3
                    }
                    if (c.eax <= 0x37332270u) {  // 006C3A27 jnbe 0x006C3A91
                        if (c.eax != 0x37332270u) {  // 006C3A29 jz 0x006C3A84
                            if (c.eax != 0x265A6BA2u) {  // 006C3A30 jz 0x006C3A72
                                if (c.eax != 0x3628E4EBu) goto loc_006C3E14;  // 006C3A37 jnz 0x006C3E14
                                c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 006C3A3D cvttss2si eax, [esp+0x14]
                                c.ecx = c.esp + 0x4u;  // 006C3A43 lea ecx, [esp+0x04]
                                Push(c, c.ecx);  // 006C3A47 push ecx
                                c.edx = c.esp + 0x10u;  // 006C3A48 lea edx, [esp+0x10]
                                Push(c, c.edx);  // 006C3A4C push edx
                                Push(c, c.ecx);  // 006C3A4D push ecx
                                c.ecx = R32(c.esp + 0x14u);  // 006C3A4E mov ecx, [esp+0x14]
                                W32(c.esp + 0x10u, c.eax);  // 006C3A52 mov [esp+0x10], eax
                                c.eax = c.esp;  // 006C3A56 mov eax, esp
                                Push(c, 0x123C00u);  // 006C3A58 push 0x123C00
                                Push(c, 0x0u);  // 006C3A5D push 0x00
                                Push(c, 0x0u);  // 006C3A5F push 0x00
                                Push(c, 0x0u);  // 006C3A61 push 0x00
                                Push(c, 0x0u);  // 006C3A63 push 0x00
                                W32(c.eax, c.ecx);  // 006C3A65 mov [eax], ecx
                                CallAt(c, 0x0045AD90, 0x006C3A6C);  // 006C3A67 call 0x0045AD90
                                c.esp = c.esp + 0x20u;  // 006C3A6C add esp, 0x20
                                SetLow8(c.eax, 0x1u);  // 006C3A6F mov al, 0x01
                                return Ret(c);  // 006C3A71 ret
                            }
                            c.edx = c.esp + 0xCu;  // 006C3A72 lea edx, [esp+0x0C]
                            Push(c, c.edx);  // 006C3A76 push edx
                            Push(c, c.ecx);  // 006C3A77 push ecx
                            c.eax = c.esp;  // 006C3A78 mov eax, esp
                            Push(c, 0x695090u);  // 006C3A7A push 0x695090
                            goto loc_006C3D86;  // 006C3A7F jmp 0x006C3D86
                        }
                        Push(c, c.ecx);  // 006C3A84 push ecx
                        c.eax = c.esp;  // 006C3A85 mov eax, esp
                        Push(c, 0x128FF0u);  // 006C3A87 push 0x128FF0
                        goto loc_006C3E4A;  // 006C3A8C jmp 0x006C3E4A
                    }
                    if (c.eax != 0x3A523A33u) goto loc_006C3E14;  // 006C3A96 jnz 0x006C3E14
                    c.eax = c.esp + 0xCu;  // 006C3A9C lea eax, [esp+0x0C]
                    Push(c, c.eax);  // 006C3AA0 push eax
                    Push(c, c.ecx);  // 006C3AA1 push ecx
                    c.eax = c.esp;  // 006C3AA2 mov eax, esp
                    Push(c, 0x19B440u);  // 006C3AA4 push 0x19B440
                    goto loc_006C3D86;  // 006C3AA9 jmp 0x006C3D86
                }
                Push(c, c.ecx);  // 006C3AAE push ecx
                c.eax = c.esp;  // 006C3AAF mov eax, esp
                Push(c, 0x6C2470u);  // 006C3AB1 push 0x6C2470
                goto loc_006C3E4A;  // 006C3AB6 jmp 0x006C3E4A
            }
            if (c.eax <= 0x75B21E35u) {  // 006C3AC0 jnbe 0x006C3B60
                if (c.eax != 0x75B21E35u) {  // 006C3AC6 jz 0x006C3B53
                    if (c.eax <= 0x6E3830C1u) {  // 006C3AD1 jnbe 0x006C3B36
                        if (c.eax != 0x6E3830C1u) {  // 006C3AD3 jz 0x006C3B15
                            if (c.eax != 0x4D100B0Fu) {  // 006C3ADA jz 0x006C3B08
                                if (c.eax != 0x526D4537u) goto loc_006C3E14;  // 006C3AE1 jnz 0x006C3E14
                                Push(c, c.ecx);  // 006C3AE7 push ecx
                                c.ecx = R32(c.esp + 0xCu);  // 006C3AE8 mov ecx, [esp+0x0C]
                                c.eax = c.esp;  // 006C3AEC mov eax, esp
                                Push(c, 0x18C190u);  // 006C3AEE push 0x18C190
                                Push(c, 0x0u);  // 006C3AF3 push 0x00
                                Push(c, 0x0u);  // 006C3AF5 push 0x00
                                Push(c, 0x0u);  // 006C3AF7 push 0x00
                                Push(c, 0x0u);  // 006C3AF9 push 0x00
                                W32(c.eax, c.ecx);  // 006C3AFB mov [eax], ecx
                                CallAt(c, 0x0011A910, 0x006C3B02);  // 006C3AFD call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 006C3B02 add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 006C3B05 mov al, 0x01
                                return Ret(c);  // 006C3B07 ret
                            }
                            Push(c, c.ecx);  // 006C3B08 push ecx
                            c.eax = c.esp;  // 006C3B09 mov eax, esp
                            Push(c, 0x130B50u);  // 006C3B0B push 0x130B50
                            goto loc_006C3E4A;  // 006C3B10 jmp 0x006C3E4A
                        }
                        Push(c, c.ecx);  // 006C3B15 push ecx
                        c.ecx = R32(c.esp + 0xCu);  // 006C3B16 mov ecx, [esp+0x0C]
                        c.eax = c.esp;  // 006C3B1A mov eax, esp
                        Push(c, 0x154990u);  // 006C3B1C push 0x154990
                        Push(c, 0x0u);  // 006C3B21 push 0x00
                        Push(c, 0x0u);  // 006C3B23 push 0x00
                        Push(c, 0x0u);  // 006C3B25 push 0x00
                        Push(c, 0x0u);  // 006C3B27 push 0x00
                        W32(c.eax, c.ecx);  // 006C3B29 mov [eax], ecx
                        CallAt(c, 0x0011A910, 0x006C3B30);  // 006C3B2B call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 006C3B30 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 006C3B33 mov al, 0x01
                        return Ret(c);  // 006C3B35 ret
                    }
                    if (c.eax != 0x6E6F05E6u) goto loc_006C3E14;  // 006C3B3B jnz 0x006C3E14
                    c.edx = c.esp + 0xCu;  // 006C3B41 lea edx, [esp+0x0C]
                    Push(c, c.edx);  // 006C3B45 push edx
                    Push(c, c.ecx);  // 006C3B46 push ecx
                    c.eax = c.esp;  // 006C3B47 mov eax, esp
                    Push(c, 0x6942A0u);  // 006C3B49 push 0x6942A0
                    goto loc_006C3D86;  // 006C3B4E jmp 0x006C3D86
                }
                Push(c, c.ecx);  // 006C3B53 push ecx
                c.eax = c.esp;  // 006C3B54 mov eax, esp
                Push(c, 0x137D60u);  // 006C3B56 push 0x137D60
                goto loc_006C3E4A;  // 006C3B5B jmp 0x006C3E4A
            }
            if (c.eax <= 0x7CB81FFBu) {  // 006C3B65 jnbe 0x006C3BBB
                if (c.eax != 0x7CB81FFBu) {  // 006C3B67 jz 0x006C3BAE
                    if (c.eax != 0x7803136Cu) {  // 006C3B6E jz 0x006C3B9C
                        if (c.eax != 0x7BDB8BFDu) goto loc_006C3E14;  // 006C3B75 jnz 0x006C3E14
                        Push(c, c.ecx);  // 006C3B7B push ecx
                        c.ecx = R32(c.esp + 0xCu);  // 006C3B7C mov ecx, [esp+0x0C]
                        c.eax = c.esp;  // 006C3B80 mov eax, esp
                        Push(c, 0x138BA0u);  // 006C3B82 push 0x138BA0
                        Push(c, 0x0u);  // 006C3B87 push 0x00
                        Push(c, 0x0u);  // 006C3B89 push 0x00
                        Push(c, 0x0u);  // 006C3B8B push 0x00
                        Push(c, 0x0u);  // 006C3B8D push 0x00
                        W32(c.eax, c.ecx);  // 006C3B8F mov [eax], ecx
                        CallAt(c, 0x0011A910, 0x006C3B96);  // 006C3B91 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 006C3B96 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 006C3B99 mov al, 0x01
                        return Ret(c);  // 006C3B9B ret
                    }
                    c.edx = c.esp + 0xCu;  // 006C3B9C lea edx, [esp+0x0C]
                    Push(c, c.edx);  // 006C3BA0 push edx
                    Push(c, c.ecx);  // 006C3BA1 push ecx
                    c.eax = c.esp;  // 006C3BA2 mov eax, esp
                    Push(c, 0x19B760u);  // 006C3BA4 push 0x19B760
                    goto loc_006C3D86;  // 006C3BA9 jmp 0x006C3D86
                }
                Push(c, c.ecx);  // 006C3BAE push ecx
                c.eax = c.esp;  // 006C3BAF mov eax, esp
                Push(c, 0x6AD3E0u);  // 006C3BB1 push 0x6AD3E0
                goto loc_006C3E4A;  // 006C3BB6 jmp 0x006C3E4A
            }
            if (c.eax != 0x82A4A831u) goto loc_006C3E14;  // 006C3BC0 jnz 0x006C3E14
            Push(c, c.ecx);  // 006C3BC6 push ecx
            c.ecx = R32(c.esp + 0xCu);  // 006C3BC7 mov ecx, [esp+0x0C]
            c.eax = c.esp;  // 006C3BCB mov eax, esp
            Push(c, 0x1BE170u);  // 006C3BCD push 0x1BE170
            Push(c, 0x0u);  // 006C3BD2 push 0x00
            Push(c, 0x0u);  // 006C3BD4 push 0x00
            Push(c, 0x0u);  // 006C3BD6 push 0x00
            Push(c, 0x0u);  // 006C3BD8 push 0x00
            W32(c.eax, c.ecx);  // 006C3BDA mov [eax], ecx
            CallAt(c, 0x0011A910, 0x006C3BE1);  // 006C3BDC call 0x0011A910
            c.esp = c.esp + 0x18u;  // 006C3BE1 add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 006C3BE4 mov al, 0x01
            return Ret(c);  // 006C3BE6 ret
        }
        Push(c, c.ecx);  // 006C3BE7 push ecx
        c.eax = c.esp;  // 006C3BE8 mov eax, esp
        Push(c, 0x6988B0u);  // 006C3BEA push 0x6988B0
        goto loc_006C3E4A;  // 006C3BEF jmp 0x006C3E4A
    }
    if (c.eax > 0xB2FDFA74u) goto loc_006C3D4D;  // 006C3BF9 jnbe 0x006C3D4D
    if (c.eax == 0xB2FDFA74u) goto loc_006C3D3E;  // 006C3BFF jz 0x006C3D3E
    if (c.eax <= 0x99A5908Eu) {  // 006C3C0A jnbe 0x006C3CA6
        if (c.eax != 0x99A5908Eu) {  // 006C3C10 jz 0x006C3C85
            if (c.eax <= 0x9537FF97u) {  // 006C3C17 jnbe 0x006C3C6D
                if (c.eax != 0x9537FF97u) {  // 006C3C19 jz 0x006C3C4C
                    if (c.eax != 0x90AE34CEu) {  // 006C3C20 jz 0x006C3C3F
                        if (c.eax != 0x911CAC61u) goto loc_006C3E14;  // 006C3C27 jnz 0x006C3E14
                        c.eax = c.esp + 0xCu;  // 006C3C2D lea eax, [esp+0x0C]
                        Push(c, c.eax);  // 006C3C31 push eax
                        Push(c, c.ecx);  // 006C3C32 push ecx
                        c.eax = c.esp;  // 006C3C33 mov eax, esp
                        Push(c, 0x694220u);  // 006C3C35 push 0x694220
                        goto loc_006C3D86;  // 006C3C3A jmp 0x006C3D86
                    }
                    Push(c, c.ecx);  // 006C3C3F push ecx
                    c.eax = c.esp;  // 006C3C40 mov eax, esp
                    Push(c, 0x697430u);  // 006C3C42 push 0x697430
                    goto loc_006C3E4A;  // 006C3C47 jmp 0x006C3E4A
                }
                Push(c, c.ecx);  // 006C3C4C push ecx
                c.ecx = R32(c.esp + 0xCu);  // 006C3C4D mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 006C3C51 mov eax, esp
                Push(c, 0x120E40u);  // 006C3C53 push 0x120E40
                Push(c, 0x0u);  // 006C3C58 push 0x00
                Push(c, 0x0u);  // 006C3C5A push 0x00
                Push(c, 0x0u);  // 006C3C5C push 0x00
                Push(c, 0x0u);  // 006C3C5E push 0x00
                W32(c.eax, c.ecx);  // 006C3C60 mov [eax], ecx
                CallAt(c, 0x0011A910, 0x006C3C67);  // 006C3C62 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 006C3C67 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 006C3C6A mov al, 0x01
                return Ret(c);  // 006C3C6C ret
            }
            if (c.eax != 0x99A5908Cu) goto loc_006C3E14;  // 006C3C72 jnz 0x006C3E14
            Push(c, c.ecx);  // 006C3C78 push ecx
            c.eax = c.esp;  // 006C3C79 mov eax, esp
            Push(c, 0x6A1380u);  // 006C3C7B push 0x6A1380
            goto loc_006C3E4A;  // 006C3C80 jmp 0x006C3E4A
        }
        Push(c, c.ecx);  // 006C3C85 push ecx
        c.ecx = R32(c.esp + 0xCu);  // 006C3C86 mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 006C3C8A mov eax, esp
        Push(c, 0x6A1720u);  // 006C3C8C push 0x6A1720
        Push(c, 0x0u);  // 006C3C91 push 0x00
        Push(c, 0x0u);  // 006C3C93 push 0x00
        Push(c, 0x0u);  // 006C3C95 push 0x00
        Push(c, 0x0u);  // 006C3C97 push 0x00
        W32(c.eax, c.ecx);  // 006C3C99 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x006C3CA0);  // 006C3C9B call 0x0011A910
        c.esp = c.esp + 0x18u;  // 006C3CA0 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 006C3CA3 mov al, 0x01
        return Ret(c);  // 006C3CA5 ret
    }
    if (c.eax > 0x9EECE3FEu) goto loc_006C3D24;  // 006C3CAB jnbe 0x006C3D24
    if (c.eax == 0x9EECE3FEu) goto loc_006C3D17;  // 006C3CAD jz 0x006C3D17
    if (c.eax == 0x99A5908Fu) goto loc_006C3CF6;  // 006C3CB4 jz 0x006C3CF6
    if (c.eax != 0x9AF90F54u) goto loc_006C3E14;  // 006C3CBB jnz 0x006C3E14
    c.eax = c.esp + 0xCu;  // 006C3CC1 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C3CC5 push eax
    c.ecx = c.esp + 0x8u;  // 006C3CC6 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006C3CCA push ecx
    Push(c, c.ecx);  // 006C3CCB push ecx
    c.eax = c.esp;  // 006C3CCC mov eax, esp
    Push(c, 0x19B390u);  // 006C3CCE push 0x19B390
loc_006C3CD3:
    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x24u)));  // 006C3CD3 cvttss2si edx, [esp+0x24]
    Push(c, 0x0u);  // 006C3CD9 push 0x00
    Push(c, 0x0u);  // 006C3CDB push 0x00
    W32(c.esp + 0x1Cu, c.edx);  // 006C3CDD mov [esp+0x1C], edx
    c.edx = R32(c.esp + 0x20u);  // 006C3CE1 mov edx, [esp+0x20]
    Push(c, 0x0u);  // 006C3CE5 push 0x00
    Push(c, 0x0u);  // 006C3CE7 push 0x00
    W32(c.eax, c.edx);  // 006C3CE9 mov [eax], edx
    CallAt(c, 0x0045BBB0, 0x006C3CF0);  // 006C3CEB call 0x0045BBB0
    c.esp = c.esp + 0x20u;  // 006C3CF0 add esp, 0x20
    SetLow8(c.eax, 0x1u);  // 006C3CF3 mov al, 0x01
    return Ret(c);  // 006C3CF5 ret
loc_006C3CF6:
    Push(c, c.ecx);  // 006C3CF6 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 006C3CF7 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 006C3CFB mov eax, esp
    Push(c, 0x6A1550u);  // 006C3CFD push 0x6A1550
    Push(c, 0x0u);  // 006C3D02 push 0x00
    Push(c, 0x0u);  // 006C3D04 push 0x00
    Push(c, 0x0u);  // 006C3D06 push 0x00
    Push(c, 0x0u);  // 006C3D08 push 0x00
    W32(c.eax, c.ecx);  // 006C3D0A mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006C3D11);  // 006C3D0C call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006C3D11 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 006C3D14 mov al, 0x01
    return Ret(c);  // 006C3D16 ret
loc_006C3D17:
    Push(c, c.ecx);  // 006C3D17 push ecx
    c.eax = c.esp;  // 006C3D18 mov eax, esp
    Push(c, 0x14F000u);  // 006C3D1A push 0x14F000
    goto loc_006C3E4A;  // 006C3D1F jmp 0x006C3E4A
loc_006C3D24:
    if (c.eax != 0xADBE0D94u) goto loc_006C3E14;  // 006C3D29 jnz 0x006C3E14
    c.eax = c.esp + 0xCu;  // 006C3D2F lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C3D33 push eax
    Push(c, c.ecx);  // 006C3D34 push ecx
    c.eax = c.esp;  // 006C3D35 mov eax, esp
    Push(c, 0x181CF0u);  // 006C3D37 push 0x181CF0
    goto loc_006C3D86;  // 006C3D3C jmp 0x006C3D86
loc_006C3D3E:
    c.edx = c.esp + 0xCu;  // 006C3D3E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C3D42 push edx
    Push(c, c.ecx);  // 006C3D43 push ecx
    c.eax = c.esp;  // 006C3D44 mov eax, esp
    Push(c, 0x6941A0u);  // 006C3D46 push 0x6941A0
    goto loc_006C3D86;  // 006C3D4B jmp 0x006C3D86
loc_006C3D4D:
    if (c.eax > 0xD4D8117Eu) goto loc_006C3DFF;  // 006C3D52 jnbe 0x006C3DFF
    if (c.eax == 0xD4D8117Eu) goto loc_006C3DDE;  // 006C3D58 jz 0x006C3DDE
    if (c.eax > 0xC85CFAF7u) goto loc_006C3DCD;  // 006C3D63 jnbe 0x006C3DCD
    if (c.eax == 0xC85CFAF7u) goto loc_006C3DAC;  // 006C3D65 jz 0x006C3DAC
    if (c.eax == 0xB721243Du) goto loc_006C3D9F;  // 006C3D6C jz 0x006C3D9F
    if (c.eax != 0xC3A3968Au) goto loc_006C3E14;  // 006C3D73 jnz 0x006C3E14
    c.edx = c.esp + 0xCu;  // 006C3D79 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C3D7D push edx
    Push(c, c.ecx);  // 006C3D7E push ecx
    c.eax = c.esp;  // 006C3D7F mov eax, esp
    Push(c, 0x18C0B0u);  // 006C3D81 push 0x18C0B0
loc_006C3D86:
    c.ecx = R32(c.esp + 0x14u);  // 006C3D86 mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 006C3D8A push 0x00
    Push(c, 0x0u);  // 006C3D8C push 0x00
    Push(c, 0x0u);  // 006C3D8E push 0x00
    Push(c, 0x0u);  // 006C3D90 push 0x00
    W32(c.eax, c.ecx);  // 006C3D92 mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x006C3D99);  // 006C3D94 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 006C3D99 add esp, 0x1C
    SetLow8(c.eax, 0x1u);  // 006C3D9C mov al, 0x01
    return Ret(c);  // 006C3D9E ret
loc_006C3D9F:
    Push(c, c.ecx);  // 006C3D9F push ecx
    c.eax = c.esp;  // 006C3DA0 mov eax, esp
    Push(c, 0x6AE720u);  // 006C3DA2 push 0x6AE720
    goto loc_006C3E4A;  // 006C3DA7 jmp 0x006C3E4A
loc_006C3DAC:
    Push(c, c.ecx);  // 006C3DAC push ecx
    c.ecx = R32(c.esp + 0xCu);  // 006C3DAD mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 006C3DB1 mov eax, esp
    Push(c, 0x6C2610u);  // 006C3DB3 push 0x6C2610
    Push(c, 0x0u);  // 006C3DB8 push 0x00
    Push(c, 0x0u);  // 006C3DBA push 0x00
    Push(c, 0x0u);  // 006C3DBC push 0x00
    Push(c, 0x0u);  // 006C3DBE push 0x00
    W32(c.eax, c.ecx);  // 006C3DC0 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006C3DC7);  // 006C3DC2 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006C3DC7 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 006C3DCA mov al, 0x01
    return Ret(c);  // 006C3DCC ret
loc_006C3DCD:
    if (c.eax != 0xD29332A7u) goto loc_006C3E14;  // 006C3DD2 jnz 0x006C3E14
    Push(c, c.ecx);  // 006C3DD4 push ecx
    c.eax = c.esp;  // 006C3DD5 mov eax, esp
    Push(c, 0x698E60u);  // 006C3DD7 push 0x698E60
    goto loc_006C3E4A;  // 006C3DDC jmp 0x006C3E4A
loc_006C3DDE:
    Push(c, c.ecx);  // 006C3DDE push ecx
    c.ecx = R32(c.esp + 0xCu);  // 006C3DDF mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 006C3DE3 mov eax, esp
    Push(c, 0x698850u);  // 006C3DE5 push 0x698850
    Push(c, 0x0u);  // 006C3DEA push 0x00
    Push(c, 0x0u);  // 006C3DEC push 0x00
    Push(c, 0x0u);  // 006C3DEE push 0x00
    Push(c, 0x0u);  // 006C3DF0 push 0x00
    W32(c.eax, c.ecx);  // 006C3DF2 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006C3DF9);  // 006C3DF4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006C3DF9 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 006C3DFC mov al, 0x01
    return Ret(c);  // 006C3DFE ret
loc_006C3DFF:
    if (c.eax == 0xE32124E3u) goto loc_006C3E42;  // 006C3E04 jz 0x006C3E42
    if (c.eax == 0xFEB3A855u) goto loc_006C3E21;  // 006C3E0B jz 0x006C3E21
    if (c.eax == 0xFF04651Eu) goto loc_006C3E17;  // 006C3E12 jz 0x006C3E17
loc_006C3E14:
    SetLow8(c.eax, 0u);  // 006C3E14 xor al, al
    return Ret(c);  // 006C3E16 ret
loc_006C3E17:
    Push(c, c.ecx);  // 006C3E17 push ecx
    c.eax = c.esp;  // 006C3E18 mov eax, esp
    Push(c, 0x122CF0u);  // 006C3E1A push 0x122CF0
    goto loc_006C3E4A;  // 006C3E1F jmp 0x006C3E4A
loc_006C3E21:
    Push(c, c.ecx);  // 006C3E21 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 006C3E22 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 006C3E26 mov eax, esp
    Push(c, 0x120B00u);  // 006C3E28 push 0x120B00
    Push(c, 0x0u);  // 006C3E2D push 0x00
    Push(c, 0x0u);  // 006C3E2F push 0x00
    Push(c, 0x0u);  // 006C3E31 push 0x00
    Push(c, 0x0u);  // 006C3E33 push 0x00
    W32(c.eax, c.ecx);  // 006C3E35 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006C3E3C);  // 006C3E37 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006C3E3C add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 006C3E3F mov al, 0x01
    return Ret(c);  // 006C3E41 ret
loc_006C3E42:
    Push(c, c.ecx);  // 006C3E42 push ecx
    c.eax = c.esp;  // 006C3E43 mov eax, esp
    Push(c, 0x6AE8E0u);  // 006C3E45 push 0x6AE8E0
loc_006C3E4A:
    c.edx = R32(c.esp + 0x10u);  // 006C3E4A mov edx, [esp+0x10]
    Push(c, 0x0u);  // 006C3E4E push 0x00
    Push(c, 0x0u);  // 006C3E50 push 0x00
    Push(c, 0x0u);  // 006C3E52 push 0x00
    Push(c, 0x0u);  // 006C3E54 push 0x00
    W32(c.eax, c.edx);  // 006C3E56 mov [eax], edx
    CallAt(c, 0x0011A910, 0x006C3E5D);  // 006C3E58 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006C3E5D add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 006C3E60 mov al, 0x01
    return Ret(c);  // 006C3E62 ret
}

// BroLvl_omaha_beach_BarricadeExplodeMortars (006CC650): a piece of BroLvl_omaha_beach_BarricadeRadio (+0x710); the texts barricade_explode, mortar_beach; calls ScriptString_FromText, Scr_StartThread_ent_str_str_PROLOGUE, ScriptString_Release; the script interface's 0x922928, 0x92216C; an SEH frame
void BroLvl_omaha_beach_BarricadeExplodeMortars(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006CC650 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006CC656 push 0xFFFFFFFF
    Push(c, 0x35F036u);  // 006CC658 push 0x35F036
    Push(c, c.eax);  // 006CC65D push eax
    c.eax = R32(0x921F94u);  // 006CC65E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006CC663 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x844u);  // 006CC66A mov ecx, [eax+0x844]
    c.esp = c.esp - 0xCu;  // 006CC670 sub esp, 0x0C
    c.edx = 0u;  // 006CC673 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(0x2u)) ? 1u : 0u);  // 006CC678 setnle dl
    Push(c, c.esi);  // 006CC67B push esi
    Push(c, c.edi);  // 006CC67C push edi
    c.ecx = c.edx;  // 006CC67D mov ecx, edx
    if (c.ecx != 0) goto loc_006CC9C4;  // 006CC681 jnz 0x006CC9C4
    c.esi = R32(c.eax + 0x4u);  // 006CC687 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 006CC68A push 0x0C
    CallAt(c, R32(0x922928u), 0x006CC692);  // 006CC68C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CC692 add esp, 0x04
    if (c.eax != 0) {  // 006CC697 jz 0x006CC6AB
        W32(c.eax, 0x7F5BA0u);  // 006CC699 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6BA910u);  // 006CC69F mov dword ptr [eax+0x04], 0x6BA910
        W32(c.eax + 0x8u, c.esi);  // 006CC6A6 mov [eax+0x08], esi
        goto loc_006CC6AD;  // 006CC6A9 jmp 0x006CC6AD
    }
    c.eax = 0u;  // 006CC6AB xor eax, eax
loc_006CC6AD:
    Push(c, 0x0u);  // 006CC6AD push 0x00
    Push(c, c.eax);  // 006CC6AF push eax
    Push(c, c.esi);  // 006CC6B0 push esi
    Push(c, 0x0u);  // 006CC6B1 push 0x00
    Push(c, 0x0u);  // 006CC6B3 push 0x00
    Push(c, 0x0u);  // 006CC6B5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CC6BD);  // 006CC6B7 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CC6BD mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CC6C2 add esp, 0x18
    if (c.eax != 0) {  // 006CC6C7 jz 0x006CC6CE
        c.eax = c.eax + 0x4u;  // 006CC6C9 add eax, 0x04
        goto loc_006CC6D0;  // 006CC6CC jmp 0x006CC6D0
    }
    c.eax = 0u;  // 006CC6CE xor eax, eax
loc_006CC6D0:
    c.esi = R32(c.eax);  // 006CC6D0 mov esi, [eax]
    Push(c, 0xCu);  // 006CC6D2 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CC6DA);  // 006CC6D4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CC6DA add esp, 0x04
    if (c.eax != 0) {  // 006CC6DF jz 0x006CC6F3
        W32(c.eax, 0x7F5BA0u);  // 006CC6E1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B6970u);  // 006CC6E7 mov dword ptr [eax+0x04], 0x6B6970
        W32(c.eax + 0x8u, c.esi);  // 006CC6EE mov [eax+0x08], esi
        goto loc_006CC6F5;  // 006CC6F1 jmp 0x006CC6F5
    }
    c.eax = 0u;  // 006CC6F3 xor eax, eax
loc_006CC6F5:
    Push(c, 0x0u);  // 006CC6F5 push 0x00
    Push(c, c.eax);  // 006CC6F7 push eax
    Push(c, c.esi);  // 006CC6F8 push esi
    Push(c, 0x0u);  // 006CC6F9 push 0x00
    Push(c, 0x0u);  // 006CC6FB push 0x00
    Push(c, 0x0u);  // 006CC6FD push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CC705);  // 006CC6FF call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CC705 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CC70A add esp, 0x18
    if (c.eax != 0) {  // 006CC70F jz 0x006CC716
        c.eax = c.eax + 0x4u;  // 006CC711 add eax, 0x04
        goto loc_006CC718;  // 006CC714 jmp 0x006CC718
    }
    c.eax = 0u;  // 006CC716 xor eax, eax
loc_006CC718:
    c.esi = R32(c.eax);  // 006CC718 mov esi, [eax]
    Push(c, 0xCu);  // 006CC71A push 0x0C
    CallAt(c, R32(0x922928u), 0x006CC722);  // 006CC71C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CC722 add esp, 0x04
    if (c.eax != 0) {  // 006CC727 jz 0x006CC73B
        W32(c.eax, 0x7F5BA0u);  // 006CC729 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69E260u);  // 006CC72F mov dword ptr [eax+0x04], 0x69E260
        W32(c.eax + 0x8u, c.esi);  // 006CC736 mov [eax+0x08], esi
        goto loc_006CC73D;  // 006CC739 jmp 0x006CC73D
    }
    c.eax = 0u;  // 006CC73B xor eax, eax
loc_006CC73D:
    Push(c, 0x0u);  // 006CC73D push 0x00
    Push(c, c.eax);  // 006CC73F push eax
    Push(c, c.esi);  // 006CC740 push esi
    Push(c, 0x0u);  // 006CC741 push 0x00
    Push(c, 0x0u);  // 006CC743 push 0x00
    Push(c, 0x0u);  // 006CC745 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CC74D);  // 006CC747 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CC74D mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CC752 add esp, 0x18
    if (c.eax != 0) {  // 006CC757 jz 0x006CC75E
        c.eax = c.eax + 0x4u;  // 006CC759 add eax, 0x04
        goto loc_006CC760;  // 006CC75C jmp 0x006CC760
    }
    c.eax = 0u;  // 006CC75E xor eax, eax
loc_006CC760:
    c.esi = R32(c.eax);  // 006CC760 mov esi, [eax]
    Push(c, 0xCu);  // 006CC762 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CC76A);  // 006CC764 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CC76A add esp, 0x04
    if (c.eax != 0) {  // 006CC76F jz 0x006CC783
        W32(c.eax, 0x7F5BA0u);  // 006CC771 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69E4A0u);  // 006CC777 mov dword ptr [eax+0x04], 0x69E4A0
        W32(c.eax + 0x8u, c.esi);  // 006CC77E mov [eax+0x08], esi
        goto loc_006CC785;  // 006CC781 jmp 0x006CC785
    }
    c.eax = 0u;  // 006CC783 xor eax, eax
loc_006CC785:
    Push(c, 0x0u);  // 006CC785 push 0x00
    Push(c, c.eax);  // 006CC787 push eax
    Push(c, c.esi);  // 006CC788 push esi
    Push(c, 0x0u);  // 006CC789 push 0x00
    Push(c, 0x0u);  // 006CC78B push 0x00
    Push(c, 0x0u);  // 006CC78D push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CC795);  // 006CC78F call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CC795 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CC79A add esp, 0x18
    if (c.eax != 0) {  // 006CC79F jz 0x006CC7A6
        c.eax = c.eax + 0x4u;  // 006CC7A1 add eax, 0x04
        goto loc_006CC7A8;  // 006CC7A4 jmp 0x006CC7A8
    }
    c.eax = 0u;  // 006CC7A6 xor eax, eax
loc_006CC7A8:
    c.esi = R32(c.eax);  // 006CC7A8 mov esi, [eax]
    Push(c, 0xCu);  // 006CC7AA push 0x0C
    CallAt(c, R32(0x922928u), 0x006CC7B2);  // 006CC7AC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CC7B2 add esp, 0x04
    if (c.eax != 0) {  // 006CC7B7 jz 0x006CC7CB
        W32(c.eax, 0x7F5BA0u);  // 006CC7B9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69E710u);  // 006CC7BF mov dword ptr [eax+0x04], 0x69E710
        W32(c.eax + 0x8u, c.esi);  // 006CC7C6 mov [eax+0x08], esi
        goto loc_006CC7CD;  // 006CC7C9 jmp 0x006CC7CD
    }
    c.eax = 0u;  // 006CC7CB xor eax, eax
loc_006CC7CD:
    Push(c, 0x0u);  // 006CC7CD push 0x00
    Push(c, c.eax);  // 006CC7CF push eax
    Push(c, c.esi);  // 006CC7D0 push esi
    Push(c, 0x0u);  // 006CC7D1 push 0x00
    Push(c, 0x0u);  // 006CC7D3 push 0x00
    Push(c, 0x0u);  // 006CC7D5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CC7DD);  // 006CC7D7 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CC7DD mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CC7E2 add esp, 0x18
    if (c.eax != 0) {  // 006CC7E7 jz 0x006CC7EE
        c.eax = c.eax + 0x4u;  // 006CC7E9 add eax, 0x04
        goto loc_006CC7F0;  // 006CC7EC jmp 0x006CC7F0
    }
    c.eax = 0u;  // 006CC7EE xor eax, eax
loc_006CC7F0:
    c.esi = R32(c.eax);  // 006CC7F0 mov esi, [eax]
    Push(c, 0xCu);  // 006CC7F2 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CC7FA);  // 006CC7F4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CC7FA add esp, 0x04
    if (c.eax != 0) {  // 006CC7FF jz 0x006CC813
        W32(c.eax, 0x7F5BA0u);  // 006CC801 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69EB50u);  // 006CC807 mov dword ptr [eax+0x04], 0x69EB50
        W32(c.eax + 0x8u, c.esi);  // 006CC80E mov [eax+0x08], esi
        goto loc_006CC815;  // 006CC811 jmp 0x006CC815
    }
    c.eax = 0u;  // 006CC813 xor eax, eax
loc_006CC815:
    Push(c, 0x0u);  // 006CC815 push 0x00
    Push(c, c.eax);  // 006CC817 push eax
    Push(c, c.esi);  // 006CC818 push esi
    Push(c, 0x0u);  // 006CC819 push 0x00
    Push(c, 0x0u);  // 006CC81B push 0x00
    Push(c, 0x0u);  // 006CC81D push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CC825);  // 006CC81F call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CC825 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CC82A add esp, 0x18
    if (c.eax != 0) {  // 006CC82F jz 0x006CC836
        c.eax = c.eax + 0x4u;  // 006CC831 add eax, 0x04
        goto loc_006CC838;  // 006CC834 jmp 0x006CC838
    }
    c.eax = 0u;  // 006CC836 xor eax, eax
loc_006CC838:
    c.esi = R32(c.eax);  // 006CC838 mov esi, [eax]
    Push(c, 0xCu);  // 006CC83A push 0x0C
    CallAt(c, R32(0x922928u), 0x006CC842);  // 006CC83C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CC842 add esp, 0x04
    if (c.eax != 0) {  // 006CC847 jz 0x006CC85B
        W32(c.eax, 0x7F5BA0u);  // 006CC849 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69F2F0u);  // 006CC84F mov dword ptr [eax+0x04], 0x69F2F0
        W32(c.eax + 0x8u, c.esi);  // 006CC856 mov [eax+0x08], esi
        goto loc_006CC85D;  // 006CC859 jmp 0x006CC85D
    }
    c.eax = 0u;  // 006CC85B xor eax, eax
loc_006CC85D:
    Push(c, 0x0u);  // 006CC85D push 0x00
    Push(c, c.eax);  // 006CC85F push eax
    Push(c, c.esi);  // 006CC860 push esi
    Push(c, 0x0u);  // 006CC861 push 0x00
    Push(c, 0x0u);  // 006CC863 push 0x00
    Push(c, 0x0u);  // 006CC865 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CC86D);  // 006CC867 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CC86D mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CC872 add esp, 0x18
    if (c.eax != 0) {  // 006CC877 jz 0x006CC87E
        c.eax = c.eax + 0x4u;  // 006CC879 add eax, 0x04
        goto loc_006CC880;  // 006CC87C jmp 0x006CC880
    }
    c.eax = 0u;  // 006CC87E xor eax, eax
loc_006CC880:
    c.esi = R32(c.eax);  // 006CC880 mov esi, [eax]
    Push(c, 0xCu);  // 006CC882 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CC88A);  // 006CC884 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CC88A add esp, 0x04
    if (c.eax != 0) {  // 006CC88F jz 0x006CC8A3
        W32(c.eax, 0x7F5BA0u);  // 006CC891 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6CBB60u);  // 006CC897 mov dword ptr [eax+0x04], 0x6CBB60
        W32(c.eax + 0x8u, c.esi);  // 006CC89E mov [eax+0x08], esi
        goto loc_006CC8A5;  // 006CC8A1 jmp 0x006CC8A5
    }
    c.eax = 0u;  // 006CC8A3 xor eax, eax
loc_006CC8A5:
    Push(c, 0x0u);  // 006CC8A5 push 0x00
    Push(c, c.eax);  // 006CC8A7 push eax
    Push(c, c.esi);  // 006CC8A8 push esi
    Push(c, 0x0u);  // 006CC8A9 push 0x00
    Push(c, 0x0u);  // 006CC8AB push 0x00
    Push(c, 0x0u);  // 006CC8AD push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CC8B5);  // 006CC8AF call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CC8B5 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CC8BA add esp, 0x18
    if (c.eax != 0) {  // 006CC8BF jz 0x006CC8C6
        c.eax = c.eax + 0x4u;  // 006CC8C1 add eax, 0x04
        goto loc_006CC8C8;  // 006CC8C4 jmp 0x006CC8C8
    }
    c.eax = 0u;  // 006CC8C6 xor eax, eax
loc_006CC8C8:
    c.esi = R32(c.eax);  // 006CC8C8 mov esi, [eax]
    Push(c, 0xCu);  // 006CC8CA push 0x0C
    CallAt(c, R32(0x922928u), 0x006CC8D2);  // 006CC8CC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CC8D2 add esp, 0x04
    if (c.eax != 0) {  // 006CC8D7 jz 0x006CC8EB
        W32(c.eax, 0x7F5BA0u);  // 006CC8D9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A0440u);  // 006CC8DF mov dword ptr [eax+0x04], 0x6A0440
        W32(c.eax + 0x8u, c.esi);  // 006CC8E6 mov [eax+0x08], esi
        goto loc_006CC8ED;  // 006CC8E9 jmp 0x006CC8ED
    }
    c.eax = 0u;  // 006CC8EB xor eax, eax
loc_006CC8ED:
    Push(c, 0x0u);  // 006CC8ED push 0x00
    Push(c, c.eax);  // 006CC8EF push eax
    Push(c, c.esi);  // 006CC8F0 push esi
    Push(c, 0x0u);  // 006CC8F1 push 0x00
    Push(c, 0x0u);  // 006CC8F3 push 0x00
    Push(c, 0x0u);  // 006CC8F5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CC8FD);  // 006CC8F7 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CC8FD mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CC902 add esp, 0x18
    if (c.eax != 0) {  // 006CC907 jz 0x006CC90E
        c.eax = c.eax + 0x4u;  // 006CC909 add eax, 0x04
        goto loc_006CC910;  // 006CC90C jmp 0x006CC910
    }
    c.eax = 0u;  // 006CC90E xor eax, eax
loc_006CC910:
    c.esi = R32(c.eax);  // 006CC910 mov esi, [eax]
    Push(c, 0xCu);  // 006CC912 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CC91A);  // 006CC914 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CC91A add esp, 0x04
    if (c.eax != 0) {  // 006CC91F jz 0x006CC933
        W32(c.eax, 0x7F5BA0u);  // 006CC921 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A0920u);  // 006CC927 mov dword ptr [eax+0x04], 0x6A0920
        W32(c.eax + 0x8u, c.esi);  // 006CC92E mov [eax+0x08], esi
        goto loc_006CC935;  // 006CC931 jmp 0x006CC935
    }
    c.eax = 0u;  // 006CC933 xor eax, eax
loc_006CC935:
    Push(c, 0x0u);  // 006CC935 push 0x00
    Push(c, c.eax);  // 006CC937 push eax
    Push(c, c.esi);  // 006CC938 push esi
    Push(c, 0x0u);  // 006CC939 push 0x00
    Push(c, 0x0u);  // 006CC93B push 0x00
    Push(c, 0x0u);  // 006CC93D push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CC945);  // 006CC93F call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CC945 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CC94A add esp, 0x18
    if (c.eax != 0) {  // 006CC94F jz 0x006CC956
        c.edi = c.eax + 0x4u;  // 006CC951 lea edi, [eax+0x04]
        goto loc_006CC958;  // 006CC954 jmp 0x006CC958
    }
    c.edi = 0u;  // 006CC956 xor edi, edi
loc_006CC958:
    Push(c, 0x815DA0u);  // 006CC958 push 0x815DA0
    c.ecx = c.esp + 0x10u;  // 006CC95D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006CC966);  // 006CC961 call 0x0011EB50
    c.esi = c.eax;  // 006CC966 mov esi, eax
    Push(c, 0x818068u);  // 006CC968 push 0x818068
    c.ecx = c.esp + 0xCu;  // 006CC96D lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0x0u);  // 006CC971 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x006CC97E);  // 006CC979 call 0x0011EB50
    Push(c, c.esi);  // 006CC97E push esi
    Push(c, c.eax);  // 006CC97F push eax
    Push(c, c.ecx);  // 006CC980 push ecx
    c.ecx = R32(c.edi);  // 006CC981 mov ecx, [edi]
    c.eax = c.esp;  // 006CC983 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006CC985 mov [esp+0x1C], esp
    Push(c, 0x6C3E70u);  // 006CC989 push 0x6C3E70
    Push(c, 0x0u);  // 006CC98E push 0x00
    Push(c, 0x0u);  // 006CC990 push 0x00
    Push(c, 0x0u);  // 006CC992 push 0x00
    Push(c, 0x0u);  // 006CC994 push 0x00
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 006CC996 mov byte ptr [esp+0x3C], 0x01
    W32(c.eax, c.ecx);  // 006CC99B mov [eax], ecx
    CallAt(c, 0x0045AFF0, 0x006CC9A2);  // 006CC99D call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 006CC9A2 add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 006CC9A5 lea ecx, [esp+0x08]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 006CC9A9 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x006CC9B3);  // 006CC9AE call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006CC9B3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006CC9B7 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CC9C4);  // 006CC9BF call 0x0011D640
loc_006CC9C4:
    c.ecx = R32(c.esp + 0x14u);  // 006CC9C4 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 006CC9C8 pop edi
    W32(c.fs_base, c.ecx);  // 006CC9C9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006CC9D0 pop esi
    c.esp = c.esp + 0x18u;  // 006CC9D1 add esp, 0x18
    return Ret(c);  // 006CC9D4 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006C3960) { decomp::LevelScript_omaha_beach_CallFunctionByHash(ctx); }
DECOMP_FUNC(006CC650) { decomp::BroLvl_omaha_beach_BarricadeExplodeMortars(ctx); }
