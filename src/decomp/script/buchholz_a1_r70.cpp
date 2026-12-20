// script / BUCHHOLZ mission section, agent 1 round 70: buchholz level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// LevelScript_buchholz_CallFunctionByHash (007851F0): calls Scr_AddThreadImport, Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThread_ent_i_ent_PROLOGUE, Scr_StartThread_ent_ent_PROLOGUE
void LevelScript_buchholz_CallFunctionByHash(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 007851F0 mov eax, [esp+0x04]
    if (c.eax <= 0x88FB569Fu) {  // 007851F9 jnbe 0x00785533
        if (c.eax != 0x88FB569Fu) {  // 007851FF jz 0x00785526
            if (c.eax <= 0x37332270u) {  // 0078520A jnbe 0x007853CD
                if (c.eax != 0x37332270u) {  // 00785210 jz 0x007853C0
                    if (c.eax <= 0xF1538A8u) {  // 0078521B jnbe 0x007852EE
                        if (c.eax != 0xF1538A8u) {  // 00785221 jz 0x007852E1
                            if (c.eax <= 0x3305D88u) {  // 0078522C jnbe 0x00785287
                                if (c.eax != 0x3305D88u) {  // 0078522E jz 0x00785275
                                    if (c.eax != 0x24380Au) {  // 00785235 jz 0x00785263
                                        if (c.eax != 0x2AADEFAu) goto loc_007857FC;  // 0078523C jnz 0x007857FC
                                        Push(c, c.ecx);  // 00785242 push ecx
                                        c.ecx = R32(c.esp + 0xCu);  // 00785243 mov ecx, [esp+0x0C]
                                        c.eax = c.esp;  // 00785247 mov eax, esp
                                        Push(c, 0x77A590u);  // 00785249 push 0x77A590
                                        Push(c, 0x0u);  // 0078524E push 0x00
                                        Push(c, 0x0u);  // 00785250 push 0x00
                                        Push(c, 0x0u);  // 00785252 push 0x00
                                        Push(c, 0x0u);  // 00785254 push 0x00
                                        W32(c.eax, c.ecx);  // 00785256 mov [eax], ecx
                                        CallAt(c, 0x0011A910, 0x0078525D);  // 00785258 call 0x0011A910
                                        c.esp = c.esp + 0x18u;  // 0078525D add esp, 0x18
                                        SetLow8(c.eax, 0x1u);  // 00785260 mov al, 0x01
                                        return Ret(c);  // 00785262 ret
                                    }
                                    c.edx = c.esp + 0xCu;  // 00785263 lea edx, [esp+0x0C]
                                    Push(c, c.edx);  // 00785267 push edx
                                    Push(c, c.ecx);  // 00785268 push ecx
                                    c.eax = c.esp;  // 00785269 mov eax, esp
                                    Push(c, 0x19B6B0u);  // 0078526B push 0x19B6B0
                                    goto loc_007857CB;  // 00785270 jmp 0x007857CB
                                }
                                c.edx = c.esp + 0xCu;  // 00785275 lea edx, [esp+0x0C]
                                Push(c, c.edx);  // 00785279 push edx
                                Push(c, c.ecx);  // 0078527A push ecx
                                c.eax = c.esp;  // 0078527B mov eax, esp
                                Push(c, 0x1288E0u);  // 0078527D push 0x1288E0
                                goto loc_007857CB;  // 00785282 jmp 0x007857CB
                            }
                            if (c.eax != 0x515C11Cu) {  // 0078528C jz 0x007852C0
                                if (c.eax != 0xBC95135u) goto loc_007857FC;  // 00785293 jnz 0x007857FC
                                c.edx = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 00785299 cvttss2si edx, [esp+0x14]
                                c.eax = c.esp + 0xCu;  // 0078529F lea eax, [esp+0x0C]
                                Push(c, c.eax);  // 007852A3 push eax
                                c.ecx = c.esp + 0x8u;  // 007852A4 lea ecx, [esp+0x08]
                                Push(c, c.ecx);  // 007852A8 push ecx
                                Push(c, c.ecx);  // 007852A9 push ecx
                                W32(c.esp + 0x10u, c.edx);  // 007852AA mov [esp+0x10], edx
                                c.edx = R32(c.esp + 0x14u);  // 007852AE mov edx, [esp+0x14]
                                c.eax = c.esp;  // 007852B2 mov eax, esp
                                W32(c.eax, c.edx);  // 007852B4 mov [eax], edx
                                Push(c, 0x19B540u);  // 007852B6 push 0x19B540
                                goto loc_00785592;  // 007852BB jmp 0x00785592
                            }
                            Push(c, c.ecx);  // 007852C0 push ecx
                            c.ecx = R32(c.esp + 0xCu);  // 007852C1 mov ecx, [esp+0x0C]
                            c.eax = c.esp;  // 007852C5 mov eax, esp
                            Push(c, 0x14F560u);  // 007852C7 push 0x14F560
                            Push(c, 0x0u);  // 007852CC push 0x00
                            Push(c, 0x0u);  // 007852CE push 0x00
                            Push(c, 0x0u);  // 007852D0 push 0x00
                            Push(c, 0x0u);  // 007852D2 push 0x00
                            W32(c.eax, c.ecx);  // 007852D4 mov [eax], ecx
                            CallAt(c, 0x0011A910, 0x007852DB);  // 007852D6 call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 007852DB add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 007852DE mov al, 0x01
                            return Ret(c);  // 007852E0 ret
                        }
                        Push(c, c.ecx);  // 007852E1 push ecx
                        c.eax = c.esp;  // 007852E2 mov eax, esp
                        Push(c, 0x780F90u);  // 007852E4 push 0x780F90
                        goto loc_00785828;  // 007852E9 jmp 0x00785828
                    }
                    if (c.eax <= 0x2ACBDD96u) {  // 007852F3 jnbe 0x00785358
                        if (c.eax != 0x2ACBDD96u) {  // 007852F5 jz 0x00785337
                            if (c.eax != 0x1BA7B811u) {  // 007852FC jz 0x0078532A
                                if (c.eax != 0x260EC847u) goto loc_007857FC;  // 00785303 jnz 0x007857FC
                                Push(c, c.ecx);  // 00785309 push ecx
                                c.ecx = R32(c.esp + 0xCu);  // 0078530A mov ecx, [esp+0x0C]
                                c.eax = c.esp;  // 0078530E mov eax, esp
                                Push(c, 0x781B60u);  // 00785310 push 0x781B60
                                Push(c, 0x0u);  // 00785315 push 0x00
                                Push(c, 0x0u);  // 00785317 push 0x00
                                Push(c, 0x0u);  // 00785319 push 0x00
                                Push(c, 0x0u);  // 0078531B push 0x00
                                W32(c.eax, c.ecx);  // 0078531D mov [eax], ecx
                                CallAt(c, 0x0011A910, 0x00785324);  // 0078531F call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 00785324 add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 00785327 mov al, 0x01
                                return Ret(c);  // 00785329 ret
                            }
                            Push(c, c.ecx);  // 0078532A push ecx
                            c.eax = c.esp;  // 0078532B mov eax, esp
                            Push(c, 0x7813B0u);  // 0078532D push 0x7813B0
                            goto loc_00785828;  // 00785332 jmp 0x00785828
                        }
                        Push(c, c.ecx);  // 00785337 push ecx
                        c.ecx = R32(c.esp + 0xCu);  // 00785338 mov ecx, [esp+0x0C]
                        c.eax = c.esp;  // 0078533C mov eax, esp
                        Push(c, 0x761400u);  // 0078533E push 0x761400
                        Push(c, 0x0u);  // 00785343 push 0x00
                        Push(c, 0x0u);  // 00785345 push 0x00
                        Push(c, 0x0u);  // 00785347 push 0x00
                        Push(c, 0x0u);  // 00785349 push 0x00
                        W32(c.eax, c.ecx);  // 0078534B mov [eax], ecx
                        CallAt(c, 0x0011A910, 0x00785352);  // 0078534D call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 00785352 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 00785355 mov al, 0x01
                        return Ret(c);  // 00785357 ret
                    }
                    if (c.eax != 0x2E4B4849u) {  // 0078535D jz 0x0078539F
                        if (c.eax != 0x3628E4EBu) goto loc_007857FC;  // 00785364 jnz 0x007857FC
                        c.edx = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 0078536A cvttss2si edx, [esp+0x14]
                        c.eax = c.esp + 0x4u;  // 00785370 lea eax, [esp+0x04]
                        Push(c, c.eax);  // 00785374 push eax
                        c.ecx = c.esp + 0x10u;  // 00785375 lea ecx, [esp+0x10]
                        Push(c, c.ecx);  // 00785379 push ecx
                        Push(c, c.ecx);  // 0078537A push ecx
                        c.eax = c.esp;  // 0078537B mov eax, esp
                        Push(c, 0x123C00u);  // 0078537D push 0x123C00
                        Push(c, 0x0u);  // 00785382 push 0x00
                        Push(c, 0x0u);  // 00785384 push 0x00
                        W32(c.esp + 0x1Cu, c.edx);  // 00785386 mov [esp+0x1C], edx
                        c.edx = R32(c.esp + 0x20u);  // 0078538A mov edx, [esp+0x20]
                        Push(c, 0x0u);  // 0078538E push 0x00
                        Push(c, 0x0u);  // 00785390 push 0x00
                        W32(c.eax, c.edx);  // 00785392 mov [eax], edx
                        CallAt(c, 0x0045AD90, 0x00785399);  // 00785394 call 0x0045AD90
                        c.esp = c.esp + 0x20u;  // 00785399 add esp, 0x20
                        SetLow8(c.eax, 0x1u);  // 0078539C mov al, 0x01
                        return Ret(c);  // 0078539E ret
                    }
                    Push(c, c.ecx);  // 0078539F push ecx
                    c.ecx = R32(c.esp + 0xCu);  // 007853A0 mov ecx, [esp+0x0C]
                    c.eax = c.esp;  // 007853A4 mov eax, esp
                    Push(c, 0x771750u);  // 007853A6 push 0x771750
                    Push(c, 0x0u);  // 007853AB push 0x00
                    Push(c, 0x0u);  // 007853AD push 0x00
                    Push(c, 0x0u);  // 007853AF push 0x00
                    Push(c, 0x0u);  // 007853B1 push 0x00
                    W32(c.eax, c.ecx);  // 007853B3 mov [eax], ecx
                    CallAt(c, 0x0011A910, 0x007853BA);  // 007853B5 call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 007853BA add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 007853BD mov al, 0x01
                    return Ret(c);  // 007853BF ret
                }
                Push(c, c.ecx);  // 007853C0 push ecx
                c.eax = c.esp;  // 007853C1 mov eax, esp
                Push(c, 0x128FF0u);  // 007853C3 push 0x128FF0
                goto loc_00785828;  // 007853C8 jmp 0x00785828
            }
            if (c.eax <= 0x6E3830C1u) {  // 007853D2 jnbe 0x0078548B
                if (c.eax != 0x6E3830C1u) {  // 007853D8 jz 0x0078547E
                    if (c.eax <= 0x526D4537u) {  // 007853E3 jnbe 0x00785439
                        if (c.eax != 0x526D4537u) {  // 007853E5 jz 0x0078542C
                            if (c.eax != 0x3A523A33u) {  // 007853EC jz 0x0078541A
                                if (c.eax != 0x4D100B0Fu) goto loc_007857FC;  // 007853F3 jnz 0x007857FC
                                Push(c, c.ecx);  // 007853F9 push ecx
                                c.ecx = R32(c.esp + 0xCu);  // 007853FA mov ecx, [esp+0x0C]
                                c.eax = c.esp;  // 007853FE mov eax, esp
                                Push(c, 0x130B50u);  // 00785400 push 0x130B50
                                Push(c, 0x0u);  // 00785405 push 0x00
                                Push(c, 0x0u);  // 00785407 push 0x00
                                Push(c, 0x0u);  // 00785409 push 0x00
                                Push(c, 0x0u);  // 0078540B push 0x00
                                W32(c.eax, c.ecx);  // 0078540D mov [eax], ecx
                                CallAt(c, 0x0011A910, 0x00785414);  // 0078540F call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 00785414 add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 00785417 mov al, 0x01
                                return Ret(c);  // 00785419 ret
                            }
                            c.edx = c.esp + 0xCu;  // 0078541A lea edx, [esp+0x0C]
                            Push(c, c.edx);  // 0078541E push edx
                            Push(c, c.ecx);  // 0078541F push ecx
                            c.eax = c.esp;  // 00785420 mov eax, esp
                            Push(c, 0x19B440u);  // 00785422 push 0x19B440
                            goto loc_007857CB;  // 00785427 jmp 0x007857CB
                        }
                        Push(c, c.ecx);  // 0078542C push ecx
                        c.eax = c.esp;  // 0078542D mov eax, esp
                        Push(c, 0x18C190u);  // 0078542F push 0x18C190
                        goto loc_00785828;  // 00785434 jmp 0x00785828
                    }
                    if (c.eax != 0x6333053Eu) {  // 0078543E jz 0x0078546C
                        if (c.eax != 0x67CE8B92u) goto loc_007857FC;  // 00785445 jnz 0x007857FC
                        Push(c, c.ecx);  // 0078544B push ecx
                        c.ecx = R32(c.esp + 0xCu);  // 0078544C mov ecx, [esp+0x0C]
                        c.eax = c.esp;  // 00785450 mov eax, esp
                        Push(c, 0x77ACC0u);  // 00785452 push 0x77ACC0
                        Push(c, 0x0u);  // 00785457 push 0x00
                        Push(c, 0x0u);  // 00785459 push 0x00
                        Push(c, 0x0u);  // 0078545B push 0x00
                        Push(c, 0x0u);  // 0078545D push 0x00
                        W32(c.eax, c.ecx);  // 0078545F mov [eax], ecx
                        CallAt(c, 0x0011A910, 0x00785466);  // 00785461 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 00785466 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 00785469 mov al, 0x01
                        return Ret(c);  // 0078546B ret
                    }
                    c.edx = c.esp + 0xCu;  // 0078546C lea edx, [esp+0x0C]
                    Push(c, c.edx);  // 00785470 push edx
                    Push(c, c.ecx);  // 00785471 push ecx
                    c.eax = c.esp;  // 00785472 mov eax, esp
                    Push(c, 0x774780u);  // 00785474 push 0x774780
                    goto loc_007857CB;  // 00785479 jmp 0x007857CB
                }
                Push(c, c.ecx);  // 0078547E push ecx
                c.eax = c.esp;  // 0078547F mov eax, esp
                Push(c, 0x154990u);  // 00785481 push 0x154990
                goto loc_00785828;  // 00785486 jmp 0x00785828
            }
            if (c.eax <= 0x7BDB8BFDu) {  // 00785490 jnbe 0x007854E6
                if (c.eax != 0x7BDB8BFDu) {  // 00785492 jz 0x007854C5
                    if (c.eax != 0x75B21E35u) {  // 00785499 jz 0x007854B8
                        if (c.eax != 0x7803136Cu) goto loc_007857FC;  // 007854A0 jnz 0x007857FC
                        c.eax = c.esp + 0xCu;  // 007854A6 lea eax, [esp+0x0C]
                        Push(c, c.eax);  // 007854AA push eax
                        Push(c, c.ecx);  // 007854AB push ecx
                        c.eax = c.esp;  // 007854AC mov eax, esp
                        Push(c, 0x19B760u);  // 007854AE push 0x19B760
                        goto loc_007857CB;  // 007854B3 jmp 0x007857CB
                    }
                    Push(c, c.ecx);  // 007854B8 push ecx
                    c.eax = c.esp;  // 007854B9 mov eax, esp
                    Push(c, 0x137D60u);  // 007854BB push 0x137D60
                    goto loc_00785828;  // 007854C0 jmp 0x00785828
                }
                Push(c, c.ecx);  // 007854C5 push ecx
                c.ecx = R32(c.esp + 0xCu);  // 007854C6 mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 007854CA mov eax, esp
                Push(c, 0x138BA0u);  // 007854CC push 0x138BA0
                Push(c, 0x0u);  // 007854D1 push 0x00
                Push(c, 0x0u);  // 007854D3 push 0x00
                Push(c, 0x0u);  // 007854D5 push 0x00
                Push(c, 0x0u);  // 007854D7 push 0x00
                W32(c.eax, c.ecx);  // 007854D9 mov [eax], ecx
                CallAt(c, 0x0011A910, 0x007854E0);  // 007854DB call 0x0011A910
                c.esp = c.esp + 0x18u;  // 007854E0 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 007854E3 mov al, 0x01
                return Ret(c);  // 007854E5 ret
            }
            if (c.eax != 0x82A4A831u) {  // 007854EB jz 0x00785505
                if (c.eax != 0x866E7B76u) goto loc_007857FC;  // 007854F2 jnz 0x007857FC
                Push(c, c.ecx);  // 007854F8 push ecx
                c.eax = c.esp;  // 007854F9 mov eax, esp
                Push(c, 0x77F430u);  // 007854FB push 0x77F430
                goto loc_00785828;  // 00785500 jmp 0x00785828
            }
            Push(c, c.ecx);  // 00785505 push ecx
            c.ecx = R32(c.esp + 0xCu);  // 00785506 mov ecx, [esp+0x0C]
            c.eax = c.esp;  // 0078550A mov eax, esp
            Push(c, 0x1BE170u);  // 0078550C push 0x1BE170
            Push(c, 0x0u);  // 00785511 push 0x00
            Push(c, 0x0u);  // 00785513 push 0x00
            Push(c, 0x0u);  // 00785515 push 0x00
            Push(c, 0x0u);  // 00785517 push 0x00
            W32(c.eax, c.ecx);  // 00785519 mov [eax], ecx
            CallAt(c, 0x0011A910, 0x00785520);  // 0078551B call 0x0011A910
            c.esp = c.esp + 0x18u;  // 00785520 add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 00785523 mov al, 0x01
            return Ret(c);  // 00785525 ret
        }
        Push(c, c.ecx);  // 00785526 push ecx
        c.eax = c.esp;  // 00785527 mov eax, esp
        Push(c, 0x780550u);  // 00785529 push 0x780550
        goto loc_00785828;  // 0078552E jmp 0x00785828
    }
    if (c.eax > 0xD8A42004u) goto loc_007856CD;  // 00785538 jnbe 0x007856CD
    if (c.eax == 0xD8A42004u) goto loc_007856C0;  // 0078553E jz 0x007856C0
    if (c.eax > 0xADBE0D94u) goto loc_00785625;  // 00785549 jnbe 0x00785625
    if (c.eax == 0xADBE0D94u) goto loc_00785613;  // 0078554F jz 0x00785613
    if (c.eax > 0x9D386018u) goto loc_007855D3;  // 0078555A jnbe 0x007855D3
    if (c.eax == 0x9D386018u) goto loc_007855B2;  // 0078555C jz 0x007855B2
    if (c.eax == 0x9537FF97u) goto loc_007855A5;  // 00785563 jz 0x007855A5
    if (c.eax != 0x9AF90F54u) goto loc_007857FC;  // 0078556A jnz 0x007857FC
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 00785570 cvttss2si eax, [esp+0x14]
    c.ecx = c.esp + 0xCu;  // 00785576 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0078557A push ecx
    c.edx = c.esp + 0x8u;  // 0078557B lea edx, [esp+0x08]
    Push(c, c.edx);  // 0078557F push edx
    Push(c, c.ecx);  // 00785580 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00785581 mov ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 00785585 mov [esp+0x10], eax
    c.eax = c.esp;  // 00785589 mov eax, esp
    W32(c.eax, c.ecx);  // 0078558B mov [eax], ecx
    Push(c, 0x19B390u);  // 0078558D push 0x19B390
loc_00785592:
    Push(c, 0x0u);  // 00785592 push 0x00
    Push(c, 0x0u);  // 00785594 push 0x00
    Push(c, 0x0u);  // 00785596 push 0x00
    Push(c, 0x0u);  // 00785598 push 0x00
    CallAt(c, 0x0045BBB0, 0x0078559F);  // 0078559A call 0x0045BBB0
    c.esp = c.esp + 0x20u;  // 0078559F add esp, 0x20
    SetLow8(c.eax, 0x1u);  // 007855A2 mov al, 0x01
    return Ret(c);  // 007855A4 ret
loc_007855A5:
    Push(c, c.ecx);  // 007855A5 push ecx
    c.eax = c.esp;  // 007855A6 mov eax, esp
    Push(c, 0x120E40u);  // 007855A8 push 0x120E40
    goto loc_00785828;  // 007855AD jmp 0x00785828
loc_007855B2:
    Push(c, c.ecx);  // 007855B2 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 007855B3 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 007855B7 mov eax, esp
    Push(c, 0x7808B0u);  // 007855B9 push 0x7808B0
    Push(c, 0x0u);  // 007855BE push 0x00
    Push(c, 0x0u);  // 007855C0 push 0x00
    Push(c, 0x0u);  // 007855C2 push 0x00
    Push(c, 0x0u);  // 007855C4 push 0x00
    W32(c.eax, c.ecx);  // 007855C6 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x007855CD);  // 007855C8 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007855CD add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 007855D0 mov al, 0x01
    return Ret(c);  // 007855D2 ret
loc_007855D3:
    if (c.eax != 0x9D38601Bu) {  // 007855D8 jz 0x007855F2
        if (c.eax != 0x9EECE3FEu) goto loc_007857FC;  // 007855DF jnz 0x007857FC
        Push(c, c.ecx);  // 007855E5 push ecx
        c.eax = c.esp;  // 007855E6 mov eax, esp
        Push(c, 0x14F000u);  // 007855E8 push 0x14F000
        goto loc_00785828;  // 007855ED jmp 0x00785828
    }
    Push(c, c.ecx);  // 007855F2 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 007855F3 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 007855F7 mov eax, esp
    Push(c, 0x780A20u);  // 007855F9 push 0x780A20
    Push(c, 0x0u);  // 007855FE push 0x00
    Push(c, 0x0u);  // 00785600 push 0x00
    Push(c, 0x0u);  // 00785602 push 0x00
    Push(c, 0x0u);  // 00785604 push 0x00
    W32(c.eax, c.ecx);  // 00785606 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0078560D);  // 00785608 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0078560D add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 00785610 mov al, 0x01
    return Ret(c);  // 00785612 ret
loc_00785613:
    c.edx = c.esp + 0xCu;  // 00785613 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00785617 push edx
    Push(c, c.ecx);  // 00785618 push ecx
    c.eax = c.esp;  // 00785619 mov eax, esp
    Push(c, 0x181CF0u);  // 0078561B push 0x181CF0
    goto loc_007857CB;  // 00785620 jmp 0x007857CB
loc_00785625:
    if (c.eax <= 0xC7325BDBu) {  // 0078562A jnbe 0x00785680
        if (c.eax != 0xC7325BDBu) {  // 0078562C jz 0x0078565F
            if (c.eax != 0xBAC99A4Du) {  // 00785633 jz 0x00785652
                if (c.eax != 0xC3A3968Au) goto loc_007857FC;  // 0078563A jnz 0x007857FC
                c.edx = c.esp + 0xCu;  // 00785640 lea edx, [esp+0x0C]
                Push(c, c.edx);  // 00785644 push edx
                Push(c, c.ecx);  // 00785645 push ecx
                c.eax = c.esp;  // 00785646 mov eax, esp
                Push(c, 0x18C0B0u);  // 00785648 push 0x18C0B0
                goto loc_007857CB;  // 0078564D jmp 0x007857CB
            }
            Push(c, c.ecx);  // 00785652 push ecx
            c.eax = c.esp;  // 00785653 mov eax, esp
            Push(c, 0x76C030u);  // 00785655 push 0x76C030
            goto loc_00785828;  // 0078565A jmp 0x00785828
        }
        Push(c, c.ecx);  // 0078565F push ecx
        c.ecx = R32(c.esp + 0xCu);  // 00785660 mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 00785664 mov eax, esp
        Push(c, 0x7683B0u);  // 00785666 push 0x7683B0
        Push(c, 0x0u);  // 0078566B push 0x00
        Push(c, 0x0u);  // 0078566D push 0x00
        Push(c, 0x0u);  // 0078566F push 0x00
        Push(c, 0x0u);  // 00785671 push 0x00
        W32(c.eax, c.ecx);  // 00785673 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x0078567A);  // 00785675 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0078567A add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 0078567D mov al, 0x01
        return Ret(c);  // 0078567F ret
    }
    if (c.eax != 0xCFA51522u) {  // 00785685 jz 0x0078569F
        if (c.eax != 0xD05106D2u) goto loc_007857FC;  // 0078568C jnz 0x007857FC
        Push(c, c.ecx);  // 00785692 push ecx
        c.eax = c.esp;  // 00785693 mov eax, esp
        Push(c, 0x785150u);  // 00785695 push 0x785150
        goto loc_00785828;  // 0078569A jmp 0x00785828
    }
    Push(c, c.ecx);  // 0078569F push ecx
    c.ecx = R32(c.esp + 0xCu);  // 007856A0 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 007856A4 mov eax, esp
    Push(c, 0x7802D0u);  // 007856A6 push 0x7802D0
    Push(c, 0x0u);  // 007856AB push 0x00
    Push(c, 0x0u);  // 007856AD push 0x00
    Push(c, 0x0u);  // 007856AF push 0x00
    Push(c, 0x0u);  // 007856B1 push 0x00
    W32(c.eax, c.ecx);  // 007856B3 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x007856BA);  // 007856B5 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007856BA add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 007856BD mov al, 0x01
    return Ret(c);  // 007856BF ret
loc_007856C0:
    Push(c, c.ecx);  // 007856C0 push ecx
    c.eax = c.esp;  // 007856C1 mov eax, esp
    Push(c, 0x77FAB0u);  // 007856C3 push 0x77FAB0
    goto loc_00785828;  // 007856C8 jmp 0x00785828
loc_007856CD:
    if (c.eax <= 0xEF7B8573u) {  // 007856D2 jnbe 0x00785786
        if (c.eax != 0xEF7B8573u) {  // 007856D8 jz 0x00785779
            if (c.eax <= 0xE4297AA7u) {  // 007856E3 jnbe 0x00785739
                if (c.eax != 0xE4297AA7u) {  // 007856E5 jz 0x00785727
                    if (c.eax != 0xDB018DCFu) {  // 007856EC jz 0x0078571A
                        if (c.eax != 0xE4297AA2u) goto loc_007857FC;  // 007856F3 jnz 0x007857FC
                        Push(c, c.ecx);  // 007856F9 push ecx
                        c.ecx = R32(c.esp + 0xCu);  // 007856FA mov ecx, [esp+0x0C]
                        c.eax = c.esp;  // 007856FE mov eax, esp
                        Push(c, 0x780320u);  // 00785700 push 0x780320
                        Push(c, 0x0u);  // 00785705 push 0x00
                        Push(c, 0x0u);  // 00785707 push 0x00
                        Push(c, 0x0u);  // 00785709 push 0x00
                        Push(c, 0x0u);  // 0078570B push 0x00
                        W32(c.eax, c.ecx);  // 0078570D mov [eax], ecx
                        CallAt(c, 0x0011A910, 0x00785714);  // 0078570F call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 00785714 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 00785717 mov al, 0x01
                        return Ret(c);  // 00785719 ret
                    }
                    Push(c, c.ecx);  // 0078571A push ecx
                    c.eax = c.esp;  // 0078571B mov eax, esp
                    Push(c, 0x7831E0u);  // 0078571D push 0x7831E0
                    goto loc_00785828;  // 00785722 jmp 0x00785828
                }
                c.eax = c.esp + 0xCu;  // 00785727 lea eax, [esp+0x0C]
                Push(c, c.eax);  // 0078572B push eax
                Push(c, c.ecx);  // 0078572C push ecx
                c.eax = c.esp;  // 0078572D mov eax, esp
                Push(c, 0x77FE60u);  // 0078572F push 0x77FE60
                goto loc_007857CB;  // 00785734 jmp 0x007857CB
            }
            if (c.eax != 0xEC0ED7BBu) {  // 0078573E jz 0x00785758
                if (c.eax != 0xEC18B24Eu) goto loc_007857FC;  // 00785745 jnz 0x007857FC
                Push(c, c.ecx);  // 0078574B push ecx
                c.eax = c.esp;  // 0078574C mov eax, esp
                Push(c, 0x77AB10u);  // 0078574E push 0x77AB10
                goto loc_00785828;  // 00785753 jmp 0x00785828
            }
            Push(c, c.ecx);  // 00785758 push ecx
            c.ecx = R32(c.esp + 0xCu);  // 00785759 mov ecx, [esp+0x0C]
            c.eax = c.esp;  // 0078575D mov eax, esp
            Push(c, 0x780D30u);  // 0078575F push 0x780D30
            Push(c, 0x0u);  // 00785764 push 0x00
            Push(c, 0x0u);  // 00785766 push 0x00
            Push(c, 0x0u);  // 00785768 push 0x00
            Push(c, 0x0u);  // 0078576A push 0x00
            W32(c.eax, c.ecx);  // 0078576C mov [eax], ecx
            CallAt(c, 0x0011A910, 0x00785773);  // 0078576E call 0x0011A910
            c.esp = c.esp + 0x18u;  // 00785773 add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 00785776 mov al, 0x01
            return Ret(c);  // 00785778 ret
        }
        Push(c, c.ecx);  // 00785779 push ecx
        c.eax = c.esp;  // 0078577A mov eax, esp
        Push(c, 0x7824B0u);  // 0078577C push 0x7824B0
        goto loc_00785828;  // 00785781 jmp 0x00785828
    }
    if (c.eax > 0xF3C831E2u) goto loc_007857EE;  // 0078578B jnbe 0x007857EE
    if (c.eax == 0xF3C831E2u) goto loc_007857E4;  // 0078578D jz 0x007857E4
    if (c.eax != 0xF15C4FF5u) {  // 00785794 jz 0x007857BE
        if (c.eax != 0xF307CD60u) goto loc_007857FC;  // 0078579B jnz 0x007857FC
        Push(c, c.ecx);  // 0078579D push ecx
        c.ecx = R32(c.esp + 0xCu);  // 0078579E mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 007857A2 mov eax, esp
        Push(c, 0x772020u);  // 007857A4 push 0x772020
        Push(c, 0x0u);  // 007857A9 push 0x00
        Push(c, 0x0u);  // 007857AB push 0x00
        Push(c, 0x0u);  // 007857AD push 0x00
        Push(c, 0x0u);  // 007857AF push 0x00
        W32(c.eax, c.ecx);  // 007857B1 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x007857B8);  // 007857B3 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 007857B8 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 007857BB mov al, 0x01
        return Ret(c);  // 007857BD ret
    }
    c.edx = c.esp + 0xCu;  // 007857BE lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007857C2 push edx
    Push(c, c.ecx);  // 007857C3 push ecx
    c.eax = c.esp;  // 007857C4 mov eax, esp
    Push(c, 0x7722E0u);  // 007857C6 push 0x7722E0
loc_007857CB:
    c.ecx = R32(c.esp + 0x14u);  // 007857CB mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 007857CF push 0x00
    Push(c, 0x0u);  // 007857D1 push 0x00
    Push(c, 0x0u);  // 007857D3 push 0x00
    Push(c, 0x0u);  // 007857D5 push 0x00
    W32(c.eax, c.ecx);  // 007857D7 mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x007857DE);  // 007857D9 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 007857DE add esp, 0x1C
    SetLow8(c.eax, 0x1u);  // 007857E1 mov al, 0x01
    return Ret(c);  // 007857E3 ret
loc_007857E4:
    Push(c, c.ecx);  // 007857E4 push ecx
    c.eax = c.esp;  // 007857E5 mov eax, esp
    Push(c, 0x761380u);  // 007857E7 push 0x761380
    goto loc_00785828;  // 007857EC jmp 0x00785828
loc_007857EE:
    if (c.eax == 0xFEB3A855u) goto loc_00785820;  // 007857F3 jz 0x00785820
    if (c.eax == 0xFF04651Eu) goto loc_007857FF;  // 007857FA jz 0x007857FF
loc_007857FC:
    SetLow8(c.eax, 0u);  // 007857FC xor al, al
    return Ret(c);  // 007857FE ret
loc_007857FF:
    Push(c, c.ecx);  // 007857FF push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00785800 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00785804 mov eax, esp
    Push(c, 0x122CF0u);  // 00785806 push 0x122CF0
    Push(c, 0x0u);  // 0078580B push 0x00
    Push(c, 0x0u);  // 0078580D push 0x00
    Push(c, 0x0u);  // 0078580F push 0x00
    Push(c, 0x0u);  // 00785811 push 0x00
    W32(c.eax, c.ecx);  // 00785813 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0078581A);  // 00785815 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0078581A add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0078581D mov al, 0x01
    return Ret(c);  // 0078581F ret
loc_00785820:
    Push(c, c.ecx);  // 00785820 push ecx
    c.eax = c.esp;  // 00785821 mov eax, esp
    Push(c, 0x120B00u);  // 00785823 push 0x120B00
loc_00785828:
    c.edx = R32(c.esp + 0x10u);  // 00785828 mov edx, [esp+0x10]
    Push(c, 0x0u);  // 0078582C push 0x00
    Push(c, 0x0u);  // 0078582E push 0x00
    Push(c, 0x0u);  // 00785830 push 0x00
    Push(c, 0x0u);  // 00785832 push 0x00
    W32(c.eax, c.edx);  // 00785834 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0078583B);  // 00785836 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0078583B add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0078583E mov al, 0x01
    return Ret(c);  // 00785840 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007851F0) { decomp::LevelScript_buchholz_CallFunctionByHash(ctx); }
