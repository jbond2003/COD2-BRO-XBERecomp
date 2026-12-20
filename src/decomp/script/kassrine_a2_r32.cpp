// script / KASSRINE mission section, agent 2 round 32: kassrine level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// LevelScript_kasserine_CallFunctionByHash (00546360): calls Scr_StartThreadFunctor1 (3 times), Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThreadFunctor1 (8 times), Scr_StartThread_ent_i_ent_PROLOGUE, Scr_StartThreadFunctor1 (5 times), Scr_StartThread_ent_ent_PROLOGUE, Scr_StartThreadFunctor1 (5 times); threads of Bro__treefall_callbacked__treefall, Bro__spawner_gmi__KillFriends_MissionFail_OnDamage, BroScr_SetupStackers, Bro__spawner_gmi__KillFriends_Damage_Think, BroScr_WindowBreakSetup, Bro__window_gmi__new_window_break, Bro__spawner_gmi__Allies_Death, BroScr_AiSpawnInit, Bro__util__Switch_Music, BroScr_SetupExploders, BroScr_SetupSpawnerTriggers, Bro__spawner_gmi__KillFriends_MissionFail_OnDeath, BroScr_PanzerfaustAmmoBox, BroScr_MgUserGoToNode, Bro_kasserine__curiosity_killed_the_cat_and_now_you_too_oh_damn, BroScr_EmptyFunc, Bro__spawner_gmi__tanksquish, BroScr_SetupStackers_2, Bro__spawner_gmi__friendly_wave_callback, BroLvl_kasserine_MashCampDoors, Bro__spawner_gmi__Axis_Death, Bro_kasserine_ev05__ev05_respawn_buddies, BroLvl_kasserine_MimiDestructionTriggers, Bro_kasserine__switch_bg_track, Bro_kasserine__curiosity_killed_the_cat_mother_huffer, BroScr_GetGameSkill, BroScr_DeleteEnt
void LevelScript_kasserine_CallFunctionByHash(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00546360 mov eax, [esp+0x04]
    if (c.eax <= 0x8D3C8DBFu) {  // 00546369 jnbe 0x005466B2
        if (c.eax != 0x8D3C8DBFu) {  // 0054636F jz 0x005466A5
            if (c.eax <= 0x526D4537u) {  // 0054637A jnbe 0x00546542
                if (c.eax != 0x526D4537u) {  // 00546380 jz 0x00546521
                    if (c.eax <= 0x32A2B78Cu) {  // 0054638B jnbe 0x0054645E
                        if (c.eax != 0x32A2B78Cu) {  // 00546391 jz 0x00546451
                            if (c.eax <= 0x515C11Cu) {  // 0054639C jnbe 0x005463F7
                                if (c.eax != 0x515C11Cu) {  // 0054639E jz 0x005463D6
                                    if (c.eax != 0x24380Au) {  // 005463A5 jz 0x005463C4
                                        if (c.eax != 0x3305D88u) goto loc_005469A3;  // 005463AC jnz 0x005469A3
                                        c.eax = c.esp + 0xCu;  // 005463B2 lea eax, [esp+0x0C]
                                        Push(c, c.eax);  // 005463B6 push eax
                                        Push(c, c.ecx);  // 005463B7 push ecx
                                        c.eax = c.esp;  // 005463B8 mov eax, esp
                                        Push(c, 0x1288E0u);  // 005463BA push 0x1288E0
                                        goto loc_005468B5;  // 005463BF jmp 0x005468B5
                                    }
                                    c.edx = c.esp + 0xCu;  // 005463C4 lea edx, [esp+0x0C]
                                    Push(c, c.edx);  // 005463C8 push edx
                                    Push(c, c.ecx);  // 005463C9 push ecx
                                    c.eax = c.esp;  // 005463CA mov eax, esp
                                    Push(c, 0x19B6B0u);  // 005463CC push 0x19B6B0
                                    goto loc_005468B5;  // 005463D1 jmp 0x005468B5
                                }
                                c.edx = R32(c.esp + 0x8u);  // 005463D6 mov edx, [esp+0x08]
                                Push(c, c.ecx);  // 005463DA push ecx
                                c.eax = c.esp;  // 005463DB mov eax, esp
                                Push(c, 0x14F560u);  // 005463DD push 0x14F560
                                Push(c, 0x0u);  // 005463E2 push 0x00
                                Push(c, 0x0u);  // 005463E4 push 0x00
                                Push(c, 0x0u);  // 005463E6 push 0x00
                                Push(c, 0x0u);  // 005463E8 push 0x00
                                W32(c.eax, c.edx);  // 005463EA mov [eax], edx
                                CallAt(c, 0x0011A910, 0x005463F1);  // 005463EC call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 005463F1 add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 005463F4 mov al, 0x01
                                return Ret(c);  // 005463F6 ret
                            }
                            if (c.eax != 0xA49DA6Fu) {  // 005463FC jz 0x00546430
                                if (c.eax != 0xBC95135u) goto loc_005469A3;  // 00546403 jnz 0x005469A3
                                c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 00546409 cvttss2si eax, [esp+0x14]
                                c.ecx = c.esp + 0xCu;  // 0054640F lea ecx, [esp+0x0C]
                                Push(c, c.ecx);  // 00546413 push ecx
                                c.edx = c.esp + 0x8u;  // 00546414 lea edx, [esp+0x08]
                                Push(c, c.edx);  // 00546418 push edx
                                Push(c, c.ecx);  // 00546419 push ecx
                                c.ecx = R32(c.esp + 0x14u);  // 0054641A mov ecx, [esp+0x14]
                                W32(c.esp + 0x10u, c.eax);  // 0054641E mov [esp+0x10], eax
                                c.eax = c.esp;  // 00546422 mov eax, esp
                                W32(c.eax, c.ecx);  // 00546424 mov [eax], ecx
                                Push(c, 0x19B540u);  // 00546426 push 0x19B540
                                goto loc_0054673F;  // 0054642B jmp 0x0054673F
                            }
                            c.edx = R32(c.esp + 0x8u);  // 00546430 mov edx, [esp+0x08]
                            Push(c, c.ecx);  // 00546434 push ecx
                            c.eax = c.esp;  // 00546435 mov eax, esp
                            Push(c, 0x5320F0u);  // 00546437 push 0x5320F0
                            Push(c, 0x0u);  // 0054643C push 0x00
                            Push(c, 0x0u);  // 0054643E push 0x00
                            Push(c, 0x0u);  // 00546440 push 0x00
                            Push(c, 0x0u);  // 00546442 push 0x00
                            W32(c.eax, c.edx);  // 00546444 mov [eax], edx
                            CallAt(c, 0x0011A910, 0x0054644B);  // 00546446 call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 0054644B add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 0054644E mov al, 0x01
                            return Ret(c);  // 00546450 ret
                        }
                        Push(c, c.ecx);  // 00546451 push ecx
                        c.eax = c.esp;  // 00546452 mov eax, esp
                        Push(c, 0x535220u);  // 00546454 push 0x535220
                        goto loc_005469AE;  // 00546459 jmp 0x005469AE
                    }
                    if (c.eax <= 0x3A523A33u) {  // 00546463 jnbe 0x005464E1
                        if (c.eax != 0x3A523A33u) {  // 00546465 jz 0x005464CF
                            if (c.eax != 0x3628E4EBu) {  // 0054646C jz 0x0054649A
                                if (c.eax != 0x37332270u) goto loc_005469A3;  // 00546473 jnz 0x005469A3
                                c.edx = R32(c.esp + 0x8u);  // 00546479 mov edx, [esp+0x08]
                                Push(c, c.ecx);  // 0054647D push ecx
                                c.eax = c.esp;  // 0054647E mov eax, esp
                                Push(c, 0x128FF0u);  // 00546480 push 0x128FF0
                                Push(c, 0x0u);  // 00546485 push 0x00
                                Push(c, 0x0u);  // 00546487 push 0x00
                                Push(c, 0x0u);  // 00546489 push 0x00
                                Push(c, 0x0u);  // 0054648B push 0x00
                                W32(c.eax, c.edx);  // 0054648D mov [eax], edx
                                CallAt(c, 0x0011A910, 0x00546494);  // 0054648F call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 00546494 add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 00546497 mov al, 0x01
                                return Ret(c);  // 00546499 ret
                            }
                            c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 0054649A cvttss2si eax, [esp+0x14]
                            c.ecx = c.esp + 0x4u;  // 005464A0 lea ecx, [esp+0x04]
                            Push(c, c.ecx);  // 005464A4 push ecx
                            c.edx = c.esp + 0x10u;  // 005464A5 lea edx, [esp+0x10]
                            Push(c, c.edx);  // 005464A9 push edx
                            Push(c, c.ecx);  // 005464AA push ecx
                            c.ecx = R32(c.esp + 0x14u);  // 005464AB mov ecx, [esp+0x14]
                            W32(c.esp + 0x10u, c.eax);  // 005464AF mov [esp+0x10], eax
                            c.eax = c.esp;  // 005464B3 mov eax, esp
                            Push(c, 0x123C00u);  // 005464B5 push 0x123C00
                            Push(c, 0x0u);  // 005464BA push 0x00
                            Push(c, 0x0u);  // 005464BC push 0x00
                            Push(c, 0x0u);  // 005464BE push 0x00
                            Push(c, 0x0u);  // 005464C0 push 0x00
                            W32(c.eax, c.ecx);  // 005464C2 mov [eax], ecx
                            CallAt(c, 0x0045AD90, 0x005464C9);  // 005464C4 call 0x0045AD90
                            c.esp = c.esp + 0x20u;  // 005464C9 add esp, 0x20
                            SetLow8(c.eax, 0x1u);  // 005464CC mov al, 0x01
                            return Ret(c);  // 005464CE ret
                        }
                        c.edx = c.esp + 0xCu;  // 005464CF lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 005464D3 push edx
                        Push(c, c.ecx);  // 005464D4 push ecx
                        c.eax = c.esp;  // 005464D5 mov eax, esp
                        Push(c, 0x19B440u);  // 005464D7 push 0x19B440
                        goto loc_005468B5;  // 005464DC jmp 0x005468B5
                    }
                    if (c.eax != 0x48403D09u) {  // 005464E6 jz 0x00546514
                        if (c.eax != 0x4D100B0Fu) goto loc_005469A3;  // 005464ED jnz 0x005469A3
                        c.edx = R32(c.esp + 0x8u);  // 005464F3 mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 005464F7 push ecx
                        c.eax = c.esp;  // 005464F8 mov eax, esp
                        Push(c, 0x130B50u);  // 005464FA push 0x130B50
                        Push(c, 0x0u);  // 005464FF push 0x00
                        Push(c, 0x0u);  // 00546501 push 0x00
                        Push(c, 0x0u);  // 00546503 push 0x00
                        Push(c, 0x0u);  // 00546505 push 0x00
                        W32(c.eax, c.edx);  // 00546507 mov [eax], edx
                        CallAt(c, 0x0011A910, 0x0054650E);  // 00546509 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 0054650E add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 00546511 mov al, 0x01
                        return Ret(c);  // 00546513 ret
                    }
                    Push(c, c.ecx);  // 00546514 push ecx
                    c.eax = c.esp;  // 00546515 mov eax, esp
                    Push(c, 0x532140u);  // 00546517 push 0x532140
                    goto loc_005469AE;  // 0054651C jmp 0x005469AE
                }
                c.edx = R32(c.esp + 0x8u);  // 00546521 mov edx, [esp+0x08]
                Push(c, c.ecx);  // 00546525 push ecx
                c.eax = c.esp;  // 00546526 mov eax, esp
                Push(c, 0x18C190u);  // 00546528 push 0x18C190
                Push(c, 0x0u);  // 0054652D push 0x00
                Push(c, 0x0u);  // 0054652F push 0x00
                Push(c, 0x0u);  // 00546531 push 0x00
                Push(c, 0x0u);  // 00546533 push 0x00
                W32(c.eax, c.edx);  // 00546535 mov [eax], edx
                CallAt(c, 0x0011A910, 0x0054653C);  // 00546537 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0054653C add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0054653F mov al, 0x01
                return Ret(c);  // 00546541 ret
            }
            if (c.eax <= 0x7803136Cu) {  // 00546547 jnbe 0x005465FB
                if (c.eax != 0x7803136Cu) {  // 0054654D jz 0x005465E9
                    if (c.eax <= 0x67B314EDu) {  // 00546558 jnbe 0x005465A9
                        if (c.eax != 0x67B314EDu) {  // 0054655A jz 0x0054659C
                            if (c.eax != 0x56928DBFu) {  // 00546561 jz 0x0054657B
                                if (c.eax != 0x5F9DDF92u) goto loc_005469A3;  // 00546568 jnz 0x005469A3
                                Push(c, c.ecx);  // 0054656E push ecx
                                c.eax = c.esp;  // 0054656F mov eax, esp
                                Push(c, 0x532420u);  // 00546571 push 0x532420
                                goto loc_005469AE;  // 00546576 jmp 0x005469AE
                            }
                            c.edx = R32(c.esp + 0x8u);  // 0054657B mov edx, [esp+0x08]
                            Push(c, c.ecx);  // 0054657F push ecx
                            c.eax = c.esp;  // 00546580 mov eax, esp
                            Push(c, 0x5321A0u);  // 00546582 push 0x5321A0
                            Push(c, 0x0u);  // 00546587 push 0x00
                            Push(c, 0x0u);  // 00546589 push 0x00
                            Push(c, 0x0u);  // 0054658B push 0x00
                            Push(c, 0x0u);  // 0054658D push 0x00
                            W32(c.eax, c.edx);  // 0054658F mov [eax], edx
                            CallAt(c, 0x0011A910, 0x00546596);  // 00546591 call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 00546596 add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 00546599 mov al, 0x01
                            return Ret(c);  // 0054659B ret
                        }
                        Push(c, c.ecx);  // 0054659C push ecx
                        c.eax = c.esp;  // 0054659D mov eax, esp
                        Push(c, 0x531400u);  // 0054659F push 0x531400
                        goto loc_005469AE;  // 005465A4 jmp 0x005469AE
                    }
                    if (c.eax != 0x6E3830C1u) {  // 005465AE jz 0x005465DC
                        if (c.eax != 0x75B21E35u) goto loc_005469A3;  // 005465B5 jnz 0x005469A3
                        c.edx = R32(c.esp + 0x8u);  // 005465BB mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 005465BF push ecx
                        c.eax = c.esp;  // 005465C0 mov eax, esp
                        Push(c, 0x137D60u);  // 005465C2 push 0x137D60
                        Push(c, 0x0u);  // 005465C7 push 0x00
                        Push(c, 0x0u);  // 005465C9 push 0x00
                        Push(c, 0x0u);  // 005465CB push 0x00
                        Push(c, 0x0u);  // 005465CD push 0x00
                        W32(c.eax, c.edx);  // 005465CF mov [eax], edx
                        CallAt(c, 0x0011A910, 0x005465D6);  // 005465D1 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 005465D6 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 005465D9 mov al, 0x01
                        return Ret(c);  // 005465DB ret
                    }
                    Push(c, c.ecx);  // 005465DC push ecx
                    c.eax = c.esp;  // 005465DD mov eax, esp
                    Push(c, 0x154990u);  // 005465DF push 0x154990
                    goto loc_005469AE;  // 005465E4 jmp 0x005469AE
                }
                c.edx = c.esp + 0xCu;  // 005465E9 lea edx, [esp+0x0C]
                Push(c, c.edx);  // 005465ED push edx
                Push(c, c.ecx);  // 005465EE push ecx
                c.eax = c.esp;  // 005465EF mov eax, esp
                Push(c, 0x19B760u);  // 005465F1 push 0x19B760
                goto loc_005468B5;  // 005465F6 jmp 0x005468B5
            }
            if (c.eax <= 0x802CB9A4u) {  // 00546600 jnbe 0x00546665
                if (c.eax != 0x802CB9A4u) {  // 00546602 jz 0x00546644
                    if (c.eax != 0x7BDB8BFDu) {  // 00546609 jz 0x00546637
                        if (c.eax != 0x7C0871E8u) goto loc_005469A3;  // 00546610 jnz 0x005469A3
                        c.edx = R32(c.esp + 0x8u);  // 00546616 mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 0054661A push ecx
                        c.eax = c.esp;  // 0054661B mov eax, esp
                        Push(c, 0x535A10u);  // 0054661D push 0x535A10
                        Push(c, 0x0u);  // 00546622 push 0x00
                        Push(c, 0x0u);  // 00546624 push 0x00
                        Push(c, 0x0u);  // 00546626 push 0x00
                        Push(c, 0x0u);  // 00546628 push 0x00
                        W32(c.eax, c.edx);  // 0054662A mov [eax], edx
                        CallAt(c, 0x0011A910, 0x00546631);  // 0054662C call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 00546631 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 00546634 mov al, 0x01
                        return Ret(c);  // 00546636 ret
                    }
                    Push(c, c.ecx);  // 00546637 push ecx
                    c.eax = c.esp;  // 00546638 mov eax, esp
                    Push(c, 0x138BA0u);  // 0054663A push 0x138BA0
                    goto loc_005469AE;  // 0054663F jmp 0x005469AE
                }
                c.edx = R32(c.esp + 0x8u);  // 00546644 mov edx, [esp+0x08]
                Push(c, c.ecx);  // 00546648 push ecx
                c.eax = c.esp;  // 00546649 mov eax, esp
                Push(c, 0x5323D0u);  // 0054664B push 0x5323D0
                Push(c, 0x0u);  // 00546650 push 0x00
                Push(c, 0x0u);  // 00546652 push 0x00
                Push(c, 0x0u);  // 00546654 push 0x00
                Push(c, 0x0u);  // 00546656 push 0x00
                W32(c.eax, c.edx);  // 00546658 mov [eax], edx
                CallAt(c, 0x0011A910, 0x0054665F);  // 0054665A call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0054665F add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 00546662 mov al, 0x01
                return Ret(c);  // 00546664 ret
            }
            if (c.eax != 0x82A4A831u) {  // 0054666A jz 0x00546684
                if (c.eax != 0x8A92FA2Au) goto loc_005469A3;  // 00546671 jnz 0x005469A3
                Push(c, c.ecx);  // 00546677 push ecx
                c.eax = c.esp;  // 00546678 mov eax, esp
                Push(c, 0x5313A0u);  // 0054667A push 0x5313A0
                goto loc_005469AE;  // 0054667F jmp 0x005469AE
            }
            c.edx = R32(c.esp + 0x8u);  // 00546684 mov edx, [esp+0x08]
            Push(c, c.ecx);  // 00546688 push ecx
            c.eax = c.esp;  // 00546689 mov eax, esp
            Push(c, 0x1BE170u);  // 0054668B push 0x1BE170
            Push(c, 0x0u);  // 00546690 push 0x00
            Push(c, 0x0u);  // 00546692 push 0x00
            Push(c, 0x0u);  // 00546694 push 0x00
            Push(c, 0x0u);  // 00546696 push 0x00
            W32(c.eax, c.edx);  // 00546698 mov [eax], edx
            CallAt(c, 0x0011A910, 0x0054669F);  // 0054669A call 0x0011A910
            c.esp = c.esp + 0x18u;  // 0054669F add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 005466A2 mov al, 0x01
            return Ret(c);  // 005466A4 ret
        }
        Push(c, c.ecx);  // 005466A5 push ecx
        c.eax = c.esp;  // 005466A6 mov eax, esp
        Push(c, 0x532360u);  // 005466A8 push 0x532360
        goto loc_005469AE;  // 005466AD jmp 0x005469AE
    }
    if (c.eax > 0xB7957CAAu) goto loc_0054685B;  // 005466B7 jnbe 0x0054685B
    if (c.eax == 0xB7957CAAu) goto loc_0054684E;  // 005466BD jz 0x0054684E
    if (c.eax > 0xA0BA200Du) goto loc_0054679F;  // 005466C8 jnbe 0x0054679F
    if (c.eax == 0xA0BA200Du) goto loc_00546792;  // 005466CE jz 0x00546792
    if (c.eax > 0x9AF90F54u) goto loc_00546752;  // 005466D9 jnbe 0x00546752
    if (c.eax != 0x9AF90F54u) {  // 005466DB jz 0x0054671D
        if (c.eax != 0x9537FF97u) {  // 005466E2 jz 0x00546710
            if (c.eax != 0x98234B67u) goto loc_005469A3;  // 005466E9 jnz 0x005469A3
            c.edx = R32(c.esp + 0x8u);  // 005466EF mov edx, [esp+0x08]
            Push(c, c.ecx);  // 005466F3 push ecx
            c.eax = c.esp;  // 005466F4 mov eax, esp
            Push(c, 0x533950u);  // 005466F6 push 0x533950
            Push(c, 0x0u);  // 005466FB push 0x00
            Push(c, 0x0u);  // 005466FD push 0x00
            Push(c, 0x0u);  // 005466FF push 0x00
            Push(c, 0x0u);  // 00546701 push 0x00
            W32(c.eax, c.edx);  // 00546703 mov [eax], edx
            CallAt(c, 0x0011A910, 0x0054670A);  // 00546705 call 0x0011A910
            c.esp = c.esp + 0x18u;  // 0054670A add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 0054670D mov al, 0x01
            return Ret(c);  // 0054670F ret
        }
        Push(c, c.ecx);  // 00546710 push ecx
        c.eax = c.esp;  // 00546711 mov eax, esp
        Push(c, 0x120E40u);  // 00546713 push 0x120E40
        goto loc_005469AE;  // 00546718 jmp 0x005469AE
    }
    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 0054671D cvttss2si edx, [esp+0x14]
    c.eax = c.esp + 0xCu;  // 00546723 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00546727 push eax
    c.ecx = c.esp + 0x8u;  // 00546728 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0054672C push ecx
    Push(c, c.ecx);  // 0054672D push ecx
    W32(c.esp + 0x10u, c.edx);  // 0054672E mov [esp+0x10], edx
    c.edx = R32(c.esp + 0x14u);  // 00546732 mov edx, [esp+0x14]
    c.eax = c.esp;  // 00546736 mov eax, esp
    W32(c.eax, c.edx);  // 00546738 mov [eax], edx
    Push(c, 0x19B390u);  // 0054673A push 0x19B390
loc_0054673F:
    Push(c, 0x0u);  // 0054673F push 0x00
    Push(c, 0x0u);  // 00546741 push 0x00
    Push(c, 0x0u);  // 00546743 push 0x00
    Push(c, 0x0u);  // 00546745 push 0x00
    CallAt(c, 0x0045BBB0, 0x0054674C);  // 00546747 call 0x0045BBB0
    c.esp = c.esp + 0x20u;  // 0054674C add esp, 0x20
    SetLow8(c.eax, 0x1u);  // 0054674F mov al, 0x01
    return Ret(c);  // 00546751 ret
loc_00546752:
    if (c.eax != 0x9B86B7F1u) {  // 00546757 jz 0x00546771
        if (c.eax != 0x9EECE3FEu) goto loc_005469A3;  // 0054675E jnz 0x005469A3
        Push(c, c.ecx);  // 00546764 push ecx
        c.eax = c.esp;  // 00546765 mov eax, esp
        Push(c, 0x14F000u);  // 00546767 push 0x14F000
        goto loc_005469AE;  // 0054676C jmp 0x005469AE
    }
    c.edx = R32(c.esp + 0x8u);  // 00546771 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 00546775 push ecx
    c.eax = c.esp;  // 00546776 mov eax, esp
    Push(c, 0x532260u);  // 00546778 push 0x532260
    Push(c, 0x0u);  // 0054677D push 0x00
    Push(c, 0x0u);  // 0054677F push 0x00
    Push(c, 0x0u);  // 00546781 push 0x00
    Push(c, 0x0u);  // 00546783 push 0x00
    W32(c.eax, c.edx);  // 00546785 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0054678C);  // 00546787 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0054678C add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0054678F mov al, 0x01
    return Ret(c);  // 00546791 ret
loc_00546792:
    Push(c, c.ecx);  // 00546792 push ecx
    c.eax = c.esp;  // 00546793 mov eax, esp
    Push(c, 0x532220u);  // 00546795 push 0x532220
    goto loc_005469AE;  // 0054679A jmp 0x005469AE
loc_0054679F:
    if (c.eax <= 0xA8F516ACu) {  // 005467A4 jnbe 0x00546809
        if (c.eax != 0xA8F516ACu) {  // 005467A6 jz 0x005467E8
            if (c.eax != 0xA27E4B1Du) {  // 005467AD jz 0x005467DB
                if (c.eax != 0xA5642813u) goto loc_005469A3;  // 005467B4 jnz 0x005469A3
                c.edx = R32(c.esp + 0x8u);  // 005467BA mov edx, [esp+0x08]
                Push(c, c.ecx);  // 005467BE push ecx
                c.eax = c.esp;  // 005467BF mov eax, esp
                Push(c, 0x5322F0u);  // 005467C1 push 0x5322F0
                Push(c, 0x0u);  // 005467C6 push 0x00
                Push(c, 0x0u);  // 005467C8 push 0x00
                Push(c, 0x0u);  // 005467CA push 0x00
                Push(c, 0x0u);  // 005467CC push 0x00
                W32(c.eax, c.edx);  // 005467CE mov [eax], edx
                CallAt(c, 0x0011A910, 0x005467D5);  // 005467D0 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 005467D5 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 005467D8 mov al, 0x01
                return Ret(c);  // 005467DA ret
            }
            Push(c, c.ecx);  // 005467DB push ecx
            c.eax = c.esp;  // 005467DC mov eax, esp
            Push(c, 0x5321E0u);  // 005467DE push 0x5321E0
            goto loc_005469AE;  // 005467E3 jmp 0x005469AE
        }
        c.edx = R32(c.esp + 0x8u);  // 005467E8 mov edx, [esp+0x08]
        Push(c, c.ecx);  // 005467EC push ecx
        c.eax = c.esp;  // 005467ED mov eax, esp
        Push(c, 0x532390u);  // 005467EF push 0x532390
        Push(c, 0x0u);  // 005467F4 push 0x00
        Push(c, 0x0u);  // 005467F6 push 0x00
        Push(c, 0x0u);  // 005467F8 push 0x00
        Push(c, 0x0u);  // 005467FA push 0x00
        W32(c.eax, c.edx);  // 005467FC mov [eax], edx
        CallAt(c, 0x0011A910, 0x00546803);  // 005467FE call 0x0011A910
        c.esp = c.esp + 0x18u;  // 00546803 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 00546806 mov al, 0x01
        return Ret(c);  // 00546808 ret
    }
    if (c.eax != 0xA963E418u) {  // 0054680E jz 0x0054682D
        if (c.eax != 0xADBE0D94u) goto loc_005469A3;  // 00546815 jnz 0x005469A3
        c.eax = c.esp + 0xCu;  // 0054681B lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0054681F push eax
        Push(c, c.ecx);  // 00546820 push ecx
        c.eax = c.esp;  // 00546821 mov eax, esp
        Push(c, 0x181CF0u);  // 00546823 push 0x181CF0
        goto loc_005468B5;  // 00546828 jmp 0x005468B5
    }
    c.edx = R32(c.esp + 0x8u);  // 0054682D mov edx, [esp+0x08]
    Push(c, c.ecx);  // 00546831 push ecx
    c.eax = c.esp;  // 00546832 mov eax, esp
    Push(c, 0x532C40u);  // 00546834 push 0x532C40
    Push(c, 0x0u);  // 00546839 push 0x00
    Push(c, 0x0u);  // 0054683B push 0x00
    Push(c, 0x0u);  // 0054683D push 0x00
    Push(c, 0x0u);  // 0054683F push 0x00
    W32(c.eax, c.edx);  // 00546841 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00546848);  // 00546843 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00546848 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0054684B mov al, 0x01
    return Ret(c);  // 0054684D ret
loc_0054684E:
    Push(c, c.ecx);  // 0054684E push ecx
    c.eax = c.esp;  // 0054684F mov eax, esp
    Push(c, 0x532A20u);  // 00546851 push 0x532A20
    goto loc_005469AE;  // 00546856 jmp 0x005469AE
loc_0054685B:
    if (c.eax > 0xE4E61532u) goto loc_00546939;  // 00546860 jnbe 0x00546939
    if (c.eax == 0xE4E61532u) goto loc_0054692F;  // 00546866 jz 0x0054692F
    if (c.eax > 0xCD3C8DEEu) goto loc_005468EF;  // 00546871 jnbe 0x005468EF
    if (c.eax == 0xCD3C8DEEu) goto loc_005468CE;  // 00546873 jz 0x005468CE
    if (c.eax != 0xC3A3968Au) {  // 0054687A jz 0x005468A8
        if (c.eax != 0xCB87F1D8u) goto loc_005469A3;  // 00546881 jnz 0x005469A3
        c.edx = R32(c.esp + 0x8u);  // 00546887 mov edx, [esp+0x08]
        Push(c, c.ecx);  // 0054688B push ecx
        c.eax = c.esp;  // 0054688C mov eax, esp
        Push(c, 0x53B490u);  // 0054688E push 0x53B490
        Push(c, 0x0u);  // 00546893 push 0x00
        Push(c, 0x0u);  // 00546895 push 0x00
        Push(c, 0x0u);  // 00546897 push 0x00
        Push(c, 0x0u);  // 00546899 push 0x00
        W32(c.eax, c.edx);  // 0054689B mov [eax], edx
        CallAt(c, 0x0011A910, 0x005468A2);  // 0054689D call 0x0011A910
        c.esp = c.esp + 0x18u;  // 005468A2 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 005468A5 mov al, 0x01
        return Ret(c);  // 005468A7 ret
    }
    c.eax = c.esp + 0xCu;  // 005468A8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005468AC push eax
    Push(c, c.ecx);  // 005468AD push ecx
    c.eax = c.esp;  // 005468AE mov eax, esp
    Push(c, 0x18C0B0u);  // 005468B0 push 0x18C0B0
loc_005468B5:
    c.ecx = R32(c.esp + 0x14u);  // 005468B5 mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 005468B9 push 0x00
    Push(c, 0x0u);  // 005468BB push 0x00
    Push(c, 0x0u);  // 005468BD push 0x00
    Push(c, 0x0u);  // 005468BF push 0x00
    W32(c.eax, c.ecx);  // 005468C1 mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x005468C8);  // 005468C3 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 005468C8 add esp, 0x1C
    SetLow8(c.eax, 0x1u);  // 005468CB mov al, 0x01
    return Ret(c);  // 005468CD ret
loc_005468CE:
    c.edx = R32(c.esp + 0x8u);  // 005468CE mov edx, [esp+0x08]
    Push(c, c.ecx);  // 005468D2 push ecx
    c.eax = c.esp;  // 005468D3 mov eax, esp
    Push(c, 0x532330u);  // 005468D5 push 0x532330
    Push(c, 0x0u);  // 005468DA push 0x00
    Push(c, 0x0u);  // 005468DC push 0x00
    Push(c, 0x0u);  // 005468DE push 0x00
    Push(c, 0x0u);  // 005468E0 push 0x00
    W32(c.eax, c.edx);  // 005468E2 mov [eax], edx
    CallAt(c, 0x0011A910, 0x005468E9);  // 005468E4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005468E9 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 005468EC mov al, 0x01
    return Ret(c);  // 005468EE ret
loc_005468EF:
    if (c.eax != 0xCF545367u) {  // 005468F4 jz 0x0054690E
        if (c.eax != 0xD8232E0Du) goto loc_005469A3;  // 005468FB jnz 0x005469A3
        Push(c, c.ecx);  // 00546901 push ecx
        c.eax = c.esp;  // 00546902 mov eax, esp
        Push(c, 0x541D40u);  // 00546904 push 0x541D40
        goto loc_005469AE;  // 00546909 jmp 0x005469AE
    }
    c.edx = R32(c.esp + 0x8u);  // 0054690E mov edx, [esp+0x08]
    Push(c, c.ecx);  // 00546912 push ecx
    c.eax = c.esp;  // 00546913 mov eax, esp
    Push(c, 0x535630u);  // 00546915 push 0x535630
    Push(c, 0x0u);  // 0054691A push 0x00
    Push(c, 0x0u);  // 0054691C push 0x00
    Push(c, 0x0u);  // 0054691E push 0x00
    Push(c, 0x0u);  // 00546920 push 0x00
    W32(c.eax, c.edx);  // 00546922 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00546929);  // 00546924 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00546929 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0054692C mov al, 0x01
    return Ret(c);  // 0054692E ret
loc_0054692F:
    Push(c, c.ecx);  // 0054692F push ecx
    c.eax = c.esp;  // 00546930 mov eax, esp
    Push(c, 0x533740u);  // 00546932 push 0x533740
    goto loc_005469AE;  // 00546937 jmp 0x005469AE
loc_00546939:
    if (c.eax <= 0xFEB3A855u) {  // 0054693E jnbe 0x0054699C
        if (c.eax != 0xFEB3A855u) {  // 00546940 jz 0x0054697B
            if (c.eax != 0xEE83E59Du) {  // 00546947 jz 0x00546971
                if (c.eax != 0xFDD083DFu) goto loc_005469A3;  // 0054694E jnz 0x005469A3
                c.edx = R32(c.esp + 0x8u);  // 00546950 mov edx, [esp+0x08]
                Push(c, c.ecx);  // 00546954 push ecx
                c.eax = c.esp;  // 00546955 mov eax, esp
                Push(c, 0x5338F0u);  // 00546957 push 0x5338F0
                Push(c, 0x0u);  // 0054695C push 0x00
                Push(c, 0x0u);  // 0054695E push 0x00
                Push(c, 0x0u);  // 00546960 push 0x00
                Push(c, 0x0u);  // 00546962 push 0x00
                W32(c.eax, c.edx);  // 00546964 mov [eax], edx
                CallAt(c, 0x0011A910, 0x0054696B);  // 00546966 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0054696B add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0054696E mov al, 0x01
                return Ret(c);  // 00546970 ret
            }
            Push(c, c.ecx);  // 00546971 push ecx
            c.eax = c.esp;  // 00546972 mov eax, esp
            Push(c, 0x5312B0u);  // 00546974 push 0x5312B0
            goto loc_005469AE;  // 00546979 jmp 0x005469AE
        }
        c.edx = R32(c.esp + 0x8u);  // 0054697B mov edx, [esp+0x08]
        Push(c, c.ecx);  // 0054697F push ecx
        c.eax = c.esp;  // 00546980 mov eax, esp
        Push(c, 0x120B00u);  // 00546982 push 0x120B00
        Push(c, 0x0u);  // 00546987 push 0x00
        Push(c, 0x0u);  // 00546989 push 0x00
        Push(c, 0x0u);  // 0054698B push 0x00
        Push(c, 0x0u);  // 0054698D push 0x00
        W32(c.eax, c.edx);  // 0054698F mov [eax], edx
        CallAt(c, 0x0011A910, 0x00546996);  // 00546991 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 00546996 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 00546999 mov al, 0x01
        return Ret(c);  // 0054699B ret
    }
    if (c.eax == 0xFF04651Eu) goto loc_005469A6;  // 005469A1 jz 0x005469A6
loc_005469A3:
    SetLow8(c.eax, 0u);  // 005469A3 xor al, al
    return Ret(c);  // 005469A5 ret
loc_005469A6:
    Push(c, c.ecx);  // 005469A6 push ecx
    c.eax = c.esp;  // 005469A7 mov eax, esp
    Push(c, 0x122CF0u);  // 005469A9 push 0x122CF0
loc_005469AE:
    c.ecx = R32(c.esp + 0x10u);  // 005469AE mov ecx, [esp+0x10]
    Push(c, 0x0u);  // 005469B2 push 0x00
    Push(c, 0x0u);  // 005469B4 push 0x00
    Push(c, 0x0u);  // 005469B6 push 0x00
    Push(c, 0x0u);  // 005469B8 push 0x00
    W32(c.eax, c.ecx);  // 005469BA mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005469C1);  // 005469BC call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005469C1 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 005469C4 mov al, 0x01
    return Ret(c);  // 005469C6 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00546360) { decomp::LevelScript_kasserine_CallFunctionByHash(ctx); }
