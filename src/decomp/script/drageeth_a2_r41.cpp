// script / DRAGEETH mission section, agent 2 round 41: drageeth level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_dragons_teeth_Flak88Fire (007A33C0): calls the script interface's Scr_EndOn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_RandomFloatRange, Scr_Wait, ScrField_2E267BEB_IsDefined_DRAGEETH, the script interface's Scr_QueueNotify, the script interface's GScr_PlaySound ("mf_flak88_ground_snow"), the script interface's GScr_Vehicle_FireWeapon, the script interface's ScrEnt_GetOrigin ("tag_barrel"), the script interface's GScr_GetTagOrigin, the script interface's GScr_LocationalTraceSurface, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, Mission_StartThread13D650, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySound ("flak_reload") (notify hashes 0xFFFFFFFF, 0x2E267BEB, 0x40000000, 0x3F000000, 0x44834000, 0x40400000, 0x3ECCCCCD, 0x3F800000); sets to 1 the bytes +0x6C, +0x6C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_dragons_teeth_Flak88Fire(X86Context& c) {
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 007A33C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007A33C6 push 0xFFFFFFFF
    Push(c, 0x36ACD4u);  // 007A33C8 push 0x36ACD4
    Push(c, c.eax);  // 007A33CD push eax
    W32(c.fs_base, c.esp);  // 007A33CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 007A33D5 sub esp, 0x58
    Push(c, c.ebp);  // 007A33D8 push ebp
    Push(c, c.esi);  // 007A33D9 push esi
    Push(c, c.edi);  // 007A33DA push edi
    c.edi = R32(c.esp + 0x78u);  // 007A33DB mov edi, [esp+0x78]
    Push(c, 0x6730AE8u);  // 007A33DF push 0x6730AE8
    Push(c, c.edi);  // 007A33E4 push edi
    CallAt(c, R32(0x922188u), 0x007A33EB);  // 007A33E5 call [0x00922188]
    c.ebp = R32(c.esp + 0x84u);  // 007A33EB mov ebp, [esp+0x84]
    Push(c, c.ebp);  // 007A33F2 push ebp
    CallAt(c, R32(0x922214u), 0x007A33F9);  // 007A33F3 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 007A33F9 add esp, 0x0C
    if (c.eax != 0) {  // 007A33FE jz 0x007A3435
        Push(c, c.edi);  // 007A3400 push edi
        CallAt(c, 0x0011DB20, 0x007A3406);  // 007A3401 call 0x0011DB20
        c.esi = c.eax;  // 007A3406 mov esi, eax
        c.esp = c.esp + 0x4u;  // 007A3408 add esp, 0x04
        if (c.esi == 0) {  // 007A340D jnz 0x007A3414
            c.esi = 0x922E94u;  // 007A340F mov esi, 0x922E94
        }
        Push(c, 0x2E267BEBu);  // 007A3414 push 0x2E267BEB
        c.ecx = c.esi;  // 007A3419 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x007A3420);  // 007A341B call 0x0011DB70
        if (c.eax == 0) {  // 007A3422 jnz 0x007A3431
            Push(c, c.eax);  // 007A3424 push eax
            Push(c, 0x2E267BEBu);  // 007A3425 push 0x2E267BEB
            c.ecx = c.esi;  // 007A342A mov ecx, esi
            CallAt(c, 0x0011EA10, 0x007A3431);  // 007A342C call 0x0011EA10
        }
        W32(c.eax, c.ebp);  // 007A3431 mov [eax], ebp
        goto loc_007A3454;  // 007A3433 jmp 0x007A3454
    }
    Push(c, 0x40000000u);  // 007A3435 push 0x40000000
    Push(c, 0x3F000000u);  // 007A343A push 0x3F000000
    CallAt(c, R32(0x922238u), 0x007A3445);  // 007A343F call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 007A3445 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 007A3449 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x007A3451);  // 007A344C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007A3451 add esp, 0x04
loc_007A3454:
    Push(c, c.ecx);  // 007A3454 push ecx
    c.eax = c.esp;  // 007A3455 mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 007A3457 mov [esp+0x7C], esp
    c.esi = c.esp + 0x7Cu;  // 007A345B lea esi, [esp+0x7C]
    W32(c.eax, c.edi);  // 007A345F mov [eax], edi
    CallAt(c, 0x00794F20, 0x007A3466);  // 007A3461 call 0x00794F20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007A3466 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 007A3468 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_007A3790;  // 007A346D jz 0x007A3790
    Push(c, 0x65544C4u);  // 007A3473 push 0x65544C4
    Push(c, c.edi);  // 007A3478 push edi
    CallAt(c, R32(0x9221A4u), 0x007A347F);  // 007A3479 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007A347F add esp, 0x08
    Push(c, 0x821180u);  // 007A3482 push 0x821180
    c.ecx = c.esp + 0x7Cu;  // 007A3487 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011EB50, 0x007A3490);  // 007A348B call 0x0011EB50
    Push(c, 0x0u);  // 007A3490 push 0x00
    Push(c, 0x0u);  // 007A3492 push 0x00
    Push(c, 0x0u);  // 007A3494 push 0x00
    c.eax = c.esp + 0x84u;  // 007A3496 lea eax, [esp+0x84]
    Push(c, c.eax);  // 007A349D push eax
    Push(c, c.edi);  // 007A349E push edi
    W32(c.esp + 0x80u, 0x0u);  // 007A349F mov dword ptr [esp+0x80], 0x00
    CallAt(c, R32(0x9221DCu), 0x007A34B0);  // 007A34AA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007A34B0 add esp, 0x14
    c.ecx = c.esp + 0x78u;  // 007A34B3 lea ecx, [esp+0x78]
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 007A34B7 mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A34C4);  // 007A34BF call 0x0011D640
    Push(c, c.edi);  // 007A34C4 push edi
    CallAt(c, R32(0x9228D4u), 0x007A34CB);  // 007A34C5 call [0x009228D4]
    LoadSS(c, 0, R32(0x922EB8u));  // 007A34CB movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x4u;  // 007A34D3 add esp, 0x04
    Push(c, 0x0u);  // 007A34D6 push 0x00
    c.ecx = c.esp + 0x64u;  // 007A34D8 lea ecx, [esp+0x64]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 007A34DC movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 007A34E2 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 007A34E8 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, 0x0u);  // 007A34EE mov dword ptr [esp+0x54], 0x00
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 007A34F6 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 007A34FC movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 007A3502 movss [esp+0x60], xmm0
    CallAt(c, 0x0011D5D0, 0x007A350D);  // 007A3508 call 0x0011D5D0
    Push(c, 0x838A28u);  // 007A350D push 0x838A28
    c.ecx = c.esp + 0x7Cu;  // 007A3512 lea ecx, [esp+0x7C]
    W32(c.esp + 0x70u, 0x1u);  // 007A3516 mov dword ptr [esp+0x70], 0x01
    CallAt(c, 0x0011EB50, 0x007A3523);  // 007A351E call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 007A3523 lea ecx, [esp+0x34]
    Push(c, c.ebp);  // 007A3527 push ebp
    Push(c, c.ecx);  // 007A3528 push ecx
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 007A3529 mov byte ptr [esp+0x74], 0x02
    CallAt(c, R32(0x922B20u), 0x007A3534);  // 007A352E call [0x00922B20]
    c.edx = R32(c.eax);  // 007A3534 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 007A3536 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x24u, c.edx);  // 007A353E mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 007A3542 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 007A3545 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 007A3549 mov edx, [eax+0x08]
    c.eax = c.esp + 0x80u;  // 007A354C lea eax, [esp+0x80]
    Push(c, c.eax);  // 007A3553 push eax
    c.ecx = c.esp + 0x1Cu;  // 007A3554 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007A3558 push ecx
    Push(c, c.edi);  // 007A3559 push edi
    W32(c.esp + 0x38u, c.edx);  // 007A355A mov [esp+0x38], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007A355E movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007A3564 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007A356A movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x007A3576);  // 007A3570 call [0x0092261C]
    c.edx = R32(c.esp + 0x24u);  // 007A3576 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 007A357A mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 007A357E mov ecx, [esp+0x2C]
    Push(c, c.edi);  // 007A3582 push edi
    W32(c.esp + 0x40u, c.edx);  // 007A3583 mov [esp+0x40], edx
    Push(c, 0x0u);  // 007A3587 push 0x00
    c.edx = c.esp + 0x38u;  // 007A3589 lea edx, [esp+0x38]
    W32(c.esp + 0x48u, c.eax);  // 007A358D mov [esp+0x48], eax
    Push(c, c.edx);  // 007A3591 push edx
    c.eax = c.esp + 0x48u;  // 007A3592 lea eax, [esp+0x48]
    W32(c.esp + 0x50u, c.ecx);  // 007A3596 mov [esp+0x50], ecx
    Push(c, c.eax);  // 007A359A push eax
    c.ecx = c.esp + 0x64u;  // 007A359B lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 007A359F push ecx
    CallAt(c, R32(0x922414u), 0x007A35A6);  // 007A35A0 call [0x00922414]
    c.esp = c.esp + 0x28u;  // 007A35A6 add esp, 0x28
    c.ecx = c.esp + 0x78u;  // 007A35A9 lea ecx, [esp+0x78]
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 007A35AD mov byte ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011D640, 0x007A35B7);  // 007A35B2 call 0x0011D640
    c.edx = R32(0x9220ECu);  // 007A35B7 mov edx, [0x009220EC]
    Push(c, c.edx);  // 007A35BD push edx
    c.eax = c.esp + 0x38u;  // 007A35BE lea eax, [esp+0x38]
    Push(c, c.eax);  // 007A35C2 push eax
    CallAt(c, R32(0x922B20u), 0x007A35C9);  // 007A35C3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007A35C9 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 007A35CB mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 007A35CF mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 007A35D2 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 007A35D6 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 007A35D9 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 007A35DD push ecx
    c.edx = c.esp + 0x50u;  // 007A35DE lea edx, [esp+0x50]
    Push(c, c.edx);  // 007A35E2 push edx
    W32(c.esp + 0x40u, c.eax);  // 007A35E3 mov [esp+0x40], eax
    CallAt(c, R32(0x922268u), 0x007A35ED);  // 007A35E7 call [0x00922268]
    x87_push(c, double(F(0x83EB90u)));  // 007A35ED fld [0x0083EB90]
    c.esp = c.esp + 0x10u;  // 007A35F3 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 007A35F6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 007A35F8 fstp st0
    if (da > db) {  // 007A35FA jbe 0x007A3677
        Push(c, c.ecx);  // 007A35FC push ecx
        c.ecx = c.esp;  // 007A35FD mov ecx, esp
        W32(c.esp + 0x7Cu, c.esp);  // 007A35FF mov [esp+0x7C], esp
        Push(c, 0x922E90u);  // 007A3603 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x007A360D);  // 007A3608 call 0x0011D5E0
        Push(c, c.ecx);  // 007A360D push ecx
        c.eax = c.esp;  // 007A360E mov eax, esp
        W32(c.eax, 0x1u);  // 007A3610 mov dword ptr [eax], 0x01
        W32(c.esp + 0x80u, c.esp);  // 007A3616 mov [esp+0x80], esp
        Push(c, c.ecx);  // 007A361D push ecx
        c.eax = c.esp;  // 007A361E mov eax, esp
        W32(c.eax, 0x0u);  // 007A3620 mov dword ptr [eax], 0x00
        W32(c.esp + 0x84u, c.esp);  // 007A3626 mov [esp+0x84], esp
        Push(c, c.ecx);  // 007A362D push ecx
        c.eax = c.esp;  // 007A362E mov eax, esp
        W32(c.eax, 0x1u);  // 007A3630 mov dword ptr [eax], 0x01
        W32(c.esp + 0x88u, c.esp);  // 007A3636 mov [esp+0x88], esp
        Push(c, c.ecx);  // 007A363D push ecx
        c.eax = c.esp;  // 007A363E mov eax, esp
        W32(c.eax, 0x1u);  // 007A3640 mov dword ptr [eax], 0x01
        W32(c.esp + 0x8Cu, c.esp);  // 007A3646 mov [esp+0x8C], esp
        Push(c, c.ecx);  // 007A364D push ecx
        c.eax = c.esp;  // 007A364E mov eax, esp
        W32(c.esp + 0x90u, c.esp);  // 007A3650 mov [esp+0x90], esp
        Push(c, c.ecx);  // 007A3657 push ecx
        W32(c.eax, 0x5u);  // 007A3658 mov dword ptr [eax], 0x05
        c.ecx = R32(0x9220ECu);  // 007A365E mov ecx, [0x009220EC]
        c.eax = c.esp;  // 007A3664 mov eax, esp
        W32(c.esp + 0x94u, c.esp);  // 007A3666 mov [esp+0x94], esp
        W32(c.eax, c.ecx);  // 007A366D mov [eax], ecx
        CallAt(c, 0x00145000, 0x007A3674);  // 007A366F call 0x00145000
        c.esp = c.esp + 0x1Cu;  // 007A3674 add esp, 0x1C
    }
    Push(c, c.edi);  // 007A3677 push edi
    CallAt(c, 0x0011DB20, 0x007A367D);  // 007A3678 call 0x0011DB20
    c.esi = c.eax;  // 007A367D mov esi, eax
    c.esp = c.esp + 0x4u;  // 007A367F add esp, 0x04
    if (c.esi == 0) {  // 007A3684 jnz 0x007A368B
        c.esi = 0x922E94u;  // 007A3686 mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 007A368B push 0x2E267BEB
    c.ecx = c.esi;  // 007A3690 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007A3697);  // 007A3692 call 0x0011DB70
    if (c.eax == 0) {  // 007A3699 jnz 0x007A36A8
        Push(c, c.eax);  // 007A369B push eax
        Push(c, 0x2E267BEBu);  // 007A369C push 0x2E267BEB
        c.ecx = c.esi;  // 007A36A1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x007A36A8);  // 007A36A3 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 007A36A8 mov edx, [eax]
    Push(c, c.edx);  // 007A36AA push edx
    c.eax = c.esp + 0x38u;  // 007A36AB lea eax, [esp+0x38]
    Push(c, c.eax);  // 007A36AF push eax
    CallAt(c, R32(0x922B20u), 0x007A36B6);  // 007A36B0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007A36B6 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 007A36B8 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 007A36BC mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 007A36BF push 0x44834000
    c.ecx = c.esp + 0x34u;  // 007A36C4 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 007A36C8 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 007A36C9 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 007A36CD mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 007A36D0 push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 007A36D5 push 0x3ECCCCCD
    W32(c.esp + 0x48u, c.eax);  // 007A36DA mov [esp+0x48], eax
    CallAt(c, R32(0x922444u), 0x007A36E4);  // 007A36DE call [0x00922444]
    Push(c, 0x10u);  // 007A36E4 push 0x10
    CallAt(c, R32(0x922928u), 0x007A36EC);  // 007A36E6 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 007A36EC add esp, 0x1C
    if (c.eax != 0) {  // 007A36F1 jz 0x007A370C
        W32(c.eax, 0x7F4B00u);  // 007A36F3 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x7A32F0u);  // 007A36F9 mov dword ptr [eax+0x04], 0x7A32F0
        W32(c.eax + 0x8u, c.edi);  // 007A3700 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x32AA25u);  // 007A3703 mov dword ptr [eax+0x0C], 0x32AA25
        goto loc_007A370E;  // 007A370A jmp 0x007A370E
    }
    c.eax = 0u;  // 007A370C xor eax, eax
loc_007A370E:
    Push(c, 0x0u);  // 007A370E push 0x00
    Push(c, c.eax);  // 007A3710 push eax
    Push(c, c.edi);  // 007A3711 push edi
    Push(c, 0x0u);  // 007A3712 push 0x00
    Push(c, 0x0u);  // 007A3714 push 0x00
    Push(c, 0x0u);  // 007A3716 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A371E);  // 007A3718 call [0x0092216C]
    Push(c, 0x3F800000u);  // 007A371E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x007A3728);  // 007A3723 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 007A3728 add esp, 0x1C
    Push(c, 0x7FF3DCu);  // 007A372B push 0x7FF3DC
    c.ecx = c.esp + 0x10u;  // 007A3730 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007A3739);  // 007A3734 call 0x0011EB50
    Push(c, 0x0u);  // 007A3739 push 0x00
    Push(c, 0x0u);  // 007A373B push 0x00
    Push(c, 0x0u);  // 007A373D push 0x00
    c.edx = c.esp + 0x18u;  // 007A373F lea edx, [esp+0x18]
    Push(c, c.edx);  // 007A3743 push edx
    Push(c, c.edi);  // 007A3744 push edi
    W8(c.esp + 0x80u, uint8_t(0x3u));  // 007A3745 mov byte ptr [esp+0x80], 0x03
    CallAt(c, R32(0x9221DCu), 0x007A3753);  // 007A374D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007A3753 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007A3756 lea ecx, [esp+0x0C]
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 007A375A mov byte ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011D640, 0x007A3764);  // 007A375F call 0x0011D640
    c.esi = R32(c.esp + 0x74u);  // 007A3764 mov esi, [esp+0x74]
    c.ecx = c.esp + 0x60u;  // 007A3768 lea ecx, [esp+0x60]
    W8(c.esi, uint8_t(0x1u));  // 007A376C mov byte ptr [esi], 0x01
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 007A376F mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A377C);  // 007A3777 call 0x0011D640
    c.eax = c.esi;  // 007A377C mov eax, esi
    c.ecx = R32(c.esp + 0x64u);  // 007A377E mov ecx, [esp+0x64]
    W32(c.fs_base, c.ecx);  // 007A3782 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 007A3789 pop edi
    c.esi = Pop(c);  // 007A378A pop esi
    c.ebp = Pop(c);  // 007A378B pop ebp
    c.esp = c.esp + 0x64u;  // 007A378C add esp, 0x64
    return Ret(c);  // 007A378F ret
loc_007A3790:
    c.eax = R32(c.esp + 0x74u);  // 007A3790 mov eax, [esp+0x74]
    c.ecx = R32(c.esp + 0x64u);  // 007A3794 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 007A3798 pop edi
    c.esi = Pop(c);  // 007A3799 pop esi
    W8(c.eax, uint8_t(0x0u));  // 007A379A mov byte ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 007A379D mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 007A37A4 pop ebp
    c.esp = c.esp + 0x64u;  // 007A37A5 add esp, 0x64
    return Ret(c);  // 007A37A8 ret
}

// BroLvl_dragons_teeth_FinalIgc (007A4760): calls BroLvl_drageeth_DynArray_Resize_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_FindZone ("dragons_teeth_zone5"), Scr_WaitOnObject, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_HashName ("objective_13_complete"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("objective_14_complete"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("objective_15_complete"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("objective_16_complete"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SetCvar ("r_znear"), the script interface's GScr_SetFogDistances, the script interface's GScr_SetFogColor, BroLvl_drageeth_GetEntArrayFirst ("final_IGC_trig"), BroScr_TriggerOff (notify hashes 0xFFFFFFFF, 0x3E800000, 0x45FD2000, 0x44480000, 0x3F0F9DB2, 0x3F0D9168, 0x3F0872B0); threads of BroLvl_dragons_teeth_P47BridgeFlak; in an SEH frame, its script strings released
void BroLvl_dragons_teeth_FinalIgc(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007A4760 push 0xFFFFFFFF
    Push(c, 0x36AD50u);  // 007A4762 push 0x36AD50
    c.eax = R32(c.fs_base);  // 007A4767 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A476D push eax
    W32(c.fs_base, c.esp);  // 007A476E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 007A4775 sub esp, 0x20
    LoadSS(c, 0, R32(0x823324u));  // 007A4778 movss xmm0, dword ptr [0x00823324]
    c.eax = R32(0x9220D8u);  // 007A4780 mov eax, [0x009220D8]
    LoadSS(c, 1, R32(0x83EC84u));  // 007A4785 movss xmm1, dword ptr [0x0083EC84]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007A478D movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x823320u));  // 007A4793 movss xmm0, dword ptr [0x00823320]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007A479B movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x82331Cu));  // 007A47A1 movss xmm0, dword ptr [0x0082331C]
    W32(c.eax + 0x938u, 0x12u);  // 007A47A9 mov dword ptr [eax+0x938], 0x12
    c.eax = R32(0x9220D8u);  // 007A47B3 mov eax, [0x009220D8]
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007A47BA movss [esp+0x1C], xmm0
    c.xmm[0] = X86Xmm{};  // 007A47C0 xorps xmm0, xmm0
    Push(c, c.esi);  // 007A47C3 push esi
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 007A47C4 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 007A47CA movss [esp+0x10], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007A47D0 movss [esp+0x14], xmm0
    if (ua != 0) {  // 007A47D6 jz 0x007A47DD
        c.ecx = c.eax + 0x4u;  // 007A47D8 lea ecx, [eax+0x04]
        goto loc_007A47DF;  // 007A47DB jmp 0x007A47DF
    }
    c.ecx = 0u;  // 007A47DD xor ecx, ecx
loc_007A47DF:
    c.esp = c.esp - 0xCu;  // 007A47DF sub esp, 0x0C
    c.eax = c.esp;  // 007A47E2 mov eax, esp
    W32(c.eax, 0x0u);  // 007A47E4 mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 007A47EA mov dword ptr [eax+0x04], 0x00
    W32(c.eax + 0x8u, 0x0u);  // 007A47F1 mov dword ptr [eax+0x08], 0x00
    c.edx = 0u;  // 007A47F8 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 007A47FA mov dl, byte ptr [0x00922ED0]
    W32(c.esp + 0x10u, c.esp);  // 007A4800 mov [esp+0x10], esp
    Push(c, c.edx);  // 007A4804 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 007A4805 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 007A4809 sub esp, 0x0C
    c.eax = c.esp;  // 007A480C mov eax, esp
    W32(c.eax, c.edx);  // 007A480E mov [eax], edx
    c.edx = R32(c.esp + 0x2Cu);  // 007A4810 mov edx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 007A4814 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x30u);  // 007A4817 mov edx, [esp+0x30]
    W32(c.eax + 0x8u, c.edx);  // 007A481B mov [eax+0x08], edx
    c.edx = R32(c.esp + 0x34u);  // 007A481E mov edx, [esp+0x34]
    c.esp = c.esp - 0xCu;  // 007A4822 sub esp, 0x0C
    c.eax = c.esp;  // 007A4825 mov eax, esp
    W32(c.eax, c.edx);  // 007A4827 mov [eax], edx
    c.edx = R32(c.esp + 0x44u);  // 007A4829 mov edx, [esp+0x44]
    W32(c.eax + 0x4u, c.edx);  // 007A482D mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x48u);  // 007A4830 mov edx, [esp+0x48]
    Push(c, c.ecx);  // 007A4834 push ecx
    c.ecx = R32(c.ecx);  // 007A4835 mov ecx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 007A4837 mov [eax+0x08], edx
    c.eax = c.esp;  // 007A483A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 007A483C mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 007A4840 mov [eax], ecx
    CallAt(c, 0x00797C10, 0x007A4847);  // 007A4842 call 0x00797C10
    c.esp = c.esp + 0x2Cu;  // 007A4847 add esp, 0x2C
    Push(c, 0x8226CCu);  // 007A484A push 0x8226CC
    c.ecx = c.esp + 0x8u;  // 007A484F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007A4858);  // 007A4853 call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 007A4858 lea edx, [esp+0x04]
    Push(c, c.edx);  // 007A485C push edx
    W32(c.esp + 0x30u, 0x0u);  // 007A485D mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x922494u), 0x007A486B);  // 007A4865 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 007A486B add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 007A486E lea ecx, [esp+0x04]
    c.esi = c.eax;  // 007A4872 mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 007A4874 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A4881);  // 007A487C call 0x0011D640
    Push(c, c.esi);  // 007A4881 push esi
    CallAt(c, 0x0011E780, 0x007A4887);  // 007A4882 call 0x0011E780
    c.eax = R32(0x9220D8u);  // 007A4887 mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 007A488C add esp, 0x04
    if (c.eax != 0) {  // 007A4891 jz 0x007A4898
        c.eax = c.eax + 0x4u;  // 007A4893 add eax, 0x04
        goto loc_007A489A;  // 007A4896 jmp 0x007A489A
    }
    c.eax = 0u;  // 007A4898 xor eax, eax
loc_007A489A:
    c.esi = R32(c.eax);  // 007A489A mov esi, [eax]
    Push(c, 0xCu);  // 007A489C push 0x0C
    CallAt(c, R32(0x922928u), 0x007A48A4);  // 007A489E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A48A4 add esp, 0x04
    if (c.eax != 0) {  // 007A48A9 jz 0x007A48BD
        W32(c.eax, 0x7F5BA0u);  // 007A48AB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7A3D10u);  // 007A48B1 mov dword ptr [eax+0x04], 0x7A3D10
        W32(c.eax + 0x8u, c.esi);  // 007A48B8 mov [eax+0x08], esi
        goto loc_007A48BF;  // 007A48BB jmp 0x007A48BF
    }
    c.eax = 0u;  // 007A48BD xor eax, eax
loc_007A48BF:
    Push(c, 0x0u);  // 007A48BF push 0x00
    Push(c, c.eax);  // 007A48C1 push eax
    Push(c, c.esi);  // 007A48C2 push esi
    Push(c, 0x0u);  // 007A48C3 push 0x00
    Push(c, 0x0u);  // 007A48C5 push 0x00
    Push(c, 0x0u);  // 007A48C7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A48CF);  // 007A48C9 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A48CF mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A48D4 add esp, 0x18
    if (c.eax != 0) {  // 007A48D9 jz 0x007A48E0
        c.eax = c.eax + 0x4u;  // 007A48DB add eax, 0x04
        goto loc_007A48E2;  // 007A48DE jmp 0x007A48E2
    }
    c.eax = 0u;  // 007A48E0 xor eax, eax
loc_007A48E2:
    c.esi = R32(c.eax);  // 007A48E2 mov esi, [eax]
    Push(c, 0xCu);  // 007A48E4 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A48EC);  // 007A48E6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A48EC add esp, 0x04
    if (c.eax != 0) {  // 007A48F1 jz 0x007A4905
        W32(c.eax, 0x7F5BA0u);  // 007A48F3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79E0B0u);  // 007A48F9 mov dword ptr [eax+0x04], 0x79E0B0
        W32(c.eax + 0x8u, c.esi);  // 007A4900 mov [eax+0x08], esi
        goto loc_007A4907;  // 007A4903 jmp 0x007A4907
    }
    c.eax = 0u;  // 007A4905 xor eax, eax
loc_007A4907:
    Push(c, 0x0u);  // 007A4907 push 0x00
    Push(c, c.eax);  // 007A4909 push eax
    Push(c, c.esi);  // 007A490A push esi
    Push(c, 0x0u);  // 007A490B push 0x00
    Push(c, 0x0u);  // 007A490D push 0x00
    Push(c, 0x0u);  // 007A490F push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A4917);  // 007A4911 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A4917 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A491C add esp, 0x18
    if (c.eax != 0) {  // 007A4921 jz 0x007A4928
        c.esi = c.eax + 0x4u;  // 007A4923 lea esi, [eax+0x04]
        goto loc_007A492A;  // 007A4926 jmp 0x007A492A
    }
    c.esi = 0u;  // 007A4928 xor esi, esi
loc_007A492A:
    c.eax = c.esp + 0x4u;  // 007A492A lea eax, [esp+0x04]
    Push(c, 0x82281Cu);  // 007A492E push 0x82281C
    Push(c, c.eax);  // 007A4933 push eax
    CallAt(c, 0x0011D890, 0x007A4939);  // 007A4934 call 0x0011D890
    c.ecx = R32(c.eax);  // 007A4939 mov ecx, [eax]
    c.edx = R32(c.esi);  // 007A493B mov edx, [esi]
    Push(c, c.ecx);  // 007A493D push ecx
    Push(c, c.edx);  // 007A493E push edx
    CallAt(c, R32(0x9221A4u), 0x007A4945);  // 007A493F call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A4945 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A494F);  // 007A494A call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A494F mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A4954 add esp, 0x14
    if (c.eax != 0) {  // 007A4959 jz 0x007A4960
        c.esi = c.eax + 0x4u;  // 007A495B lea esi, [eax+0x04]
        goto loc_007A4962;  // 007A495E jmp 0x007A4962
    }
    c.esi = 0u;  // 007A4960 xor esi, esi
loc_007A4962:
    c.eax = c.esp + 0x4u;  // 007A4962 lea eax, [esp+0x04]
    Push(c, 0x823090u);  // 007A4966 push 0x823090
    Push(c, c.eax);  // 007A496B push eax
    CallAt(c, 0x0011D890, 0x007A4971);  // 007A496C call 0x0011D890
    c.ecx = R32(c.eax);  // 007A4971 mov ecx, [eax]
    c.edx = R32(c.esi);  // 007A4973 mov edx, [esi]
    Push(c, c.ecx);  // 007A4975 push ecx
    Push(c, c.edx);  // 007A4976 push edx
    CallAt(c, R32(0x9221A4u), 0x007A497D);  // 007A4977 call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A497D push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A4987);  // 007A4982 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A4987 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A498C add esp, 0x14
    if (c.eax != 0) {  // 007A4991 jz 0x007A4998
        c.esi = c.eax + 0x4u;  // 007A4993 lea esi, [eax+0x04]
        goto loc_007A499A;  // 007A4996 jmp 0x007A499A
    }
    c.esi = 0u;  // 007A4998 xor esi, esi
loc_007A499A:
    c.eax = c.esp + 0x4u;  // 007A499A lea eax, [esp+0x04]
    Push(c, 0x82222Cu);  // 007A499E push 0x82222C
    Push(c, c.eax);  // 007A49A3 push eax
    CallAt(c, 0x0011D890, 0x007A49A9);  // 007A49A4 call 0x0011D890
    c.ecx = R32(c.eax);  // 007A49A9 mov ecx, [eax]
    c.edx = R32(c.esi);  // 007A49AB mov edx, [esi]
    Push(c, c.ecx);  // 007A49AD push ecx
    Push(c, c.edx);  // 007A49AE push edx
    CallAt(c, R32(0x9221A4u), 0x007A49B5);  // 007A49AF call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A49B5 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A49BF);  // 007A49BA call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A49BF mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A49C4 add esp, 0x14
    if (c.eax != 0) {  // 007A49C9 jz 0x007A49D0
        c.esi = c.eax + 0x4u;  // 007A49CB lea esi, [eax+0x04]
        goto loc_007A49D2;  // 007A49CE jmp 0x007A49D2
    }
    c.esi = 0u;  // 007A49D0 xor esi, esi
loc_007A49D2:
    c.eax = c.esp + 0x4u;  // 007A49D2 lea eax, [esp+0x04]
    Push(c, 0x8227F4u);  // 007A49D6 push 0x8227F4
    Push(c, c.eax);  // 007A49DB push eax
    CallAt(c, 0x0011D890, 0x007A49E1);  // 007A49DC call 0x0011D890
    c.ecx = R32(c.eax);  // 007A49E1 mov ecx, [eax]
    c.edx = R32(c.esi);  // 007A49E3 mov edx, [esi]
    Push(c, c.ecx);  // 007A49E5 push ecx
    Push(c, c.edx);  // 007A49E6 push edx
    CallAt(c, R32(0x9221A4u), 0x007A49ED);  // 007A49E7 call [0x009221A4]
    c.eax = R32(0x9220D8u);  // 007A49ED mov eax, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 007A49F2 add esp, 0x10
    if (c.eax != 0) {  // 007A49F7 jz 0x007A49FE
        c.eax = c.eax + 0x4u;  // 007A49F9 add eax, 0x04
        goto loc_007A4A00;  // 007A49FC jmp 0x007A4A00
    }
    c.eax = 0u;  // 007A49FE xor eax, eax
loc_007A4A00:
    c.esi = R32(c.eax);  // 007A4A00 mov esi, [eax]
    Push(c, 0xCu);  // 007A4A02 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A4A0A);  // 007A4A04 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A4A0A add esp, 0x04
    if (c.eax != 0) {  // 007A4A0F jz 0x007A4A23
        W32(c.eax, 0x7F5BA0u);  // 007A4A11 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x792BA0u);  // 007A4A17 mov dword ptr [eax+0x04], 0x792BA0
        W32(c.eax + 0x8u, c.esi);  // 007A4A1E mov [eax+0x08], esi
        goto loc_007A4A25;  // 007A4A21 jmp 0x007A4A25
    }
    c.eax = 0u;  // 007A4A23 xor eax, eax
loc_007A4A25:
    Push(c, 0x0u);  // 007A4A25 push 0x00
    Push(c, c.eax);  // 007A4A27 push eax
    Push(c, c.esi);  // 007A4A28 push esi
    Push(c, 0x0u);  // 007A4A29 push 0x00
    Push(c, 0x0u);  // 007A4A2B push 0x00
    Push(c, 0x0u);  // 007A4A2D push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A4A35);  // 007A4A2F call [0x0092216C]
    Push(c, 0x823280u);  // 007A4A35 push 0x823280
    Push(c, 0x83C35Cu);  // 007A4A3A push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x007A4A45);  // 007A4A3F call [0x009222E4]
    Push(c, 0x45FD2000u);  // 007A4A45 push 0x45FD2000
    Push(c, 0x44480000u);  // 007A4A4A push 0x44480000
    CallAt(c, R32(0x922A08u), 0x007A4A55);  // 007A4A4F call [0x00922A08]
    Push(c, 0x3F0F9DB2u);  // 007A4A55 push 0x3F0F9DB2
    Push(c, 0x3F0D9168u);  // 007A4A5A push 0x3F0D9168
    Push(c, 0x3F0872B0u);  // 007A4A5F push 0x3F0872B0
    CallAt(c, R32(0x922A10u), 0x007A4A6A);  // 007A4A64 call [0x00922A10]
    c.esp = c.esp + 0x30u;  // 007A4A6A add esp, 0x30
    c.ecx = c.esp;  // 007A4A6D mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A4A6F mov [esp+0x08], esp
    Push(c, 0x8227A4u);  // 007A4A73 push 0x8227A4
    CallAt(c, 0x0011EB50, 0x007A4A7D);  // 007A4A78 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 007A4A7D lea eax, [esp+0x08]
    Push(c, c.eax);  // 007A4A81 push eax
    CallAt(c, 0x007942F0, 0x007A4A87);  // 007A4A82 call 0x007942F0
    c.ecx = R32(c.esp + 0xCu);  // 007A4A87 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 007A4A8B add esp, 0x04
    c.eax = c.esp;  // 007A4A8E mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007A4A90 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 007A4A94 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A4A9B);  // 007A4A96 call 0x0019B830
    c.ecx = R32(c.esp + 0x28u);  // 007A4A9B mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 007A4A9F add esp, 0x04
    W32(c.fs_base, c.ecx);  // 007A4AA2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A4AA9 pop esi
    c.esp = c.esp + 0x2Cu;  // 007A4AAA add esp, 0x2C
    return Ret(c);  // 007A4AAD ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007A33C0) { decomp::BroLvl_dragons_teeth_Flak88Fire(ctx); }
DECOMP_FUNC(007A4760) { decomp::BroLvl_dragons_teeth_FinalIgc(ctx); }
