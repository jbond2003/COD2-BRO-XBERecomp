// script / KASSRINE mission section, agent 1 round 75: kassrine level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasserine_Wait_5340B0 (005340B0): a piece of FUN_00533fa0 (+0x110); calls Scr_EndOnString, Scr_Wait, Scr_HashScriptString, ScriptString_Release; the script interface's 0x9221A4; an SEH frame
void BroLvl_kasserine_Wait_5340B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005340B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005340B6 push 0xFFFFFFFF
    Push(c, 0x349998u);  // 005340B8 push 0x349998
    Push(c, c.eax);  // 005340BD push eax
    W32(c.fs_base, c.esp);  // 005340BE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005340C5 push esi
    c.eax = R32(0x921E04u);  // 005340C6 mov eax, [0x00921E04]
    c.esi = 0u;  // 005340CB xor esi, esi
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.esi);  // 005340CF mov [esp+0x0C], esi
    if (ua != ub) {  // 005340D3 jz 0x005340DA
        c.eax = c.eax + 0x4u;  // 005340D5 add eax, 0x04
        goto loc_005340DC;  // 005340D8 jmp 0x005340DC
    }
    c.eax = 0u;  // 005340DA xor eax, eax
loc_005340DC:
    c.ecx = R32(c.eax);  // 005340DC mov ecx, [eax]
    c.eax = R32(c.esp + 0x20u);  // 005340DE mov eax, [esp+0x20]
    if (c.eax != c.esi) {  // 005340E4 jz 0x005340EB
        c.eax = c.eax + 0x6u;  // 005340E6 add eax, 0x06
        goto loc_005340ED;  // 005340E9 jmp 0x005340ED
    }
    c.eax = 0u;  // 005340EB xor eax, eax
loc_005340ED:
    Push(c, c.eax);  // 005340ED push eax
    Push(c, c.ecx);  // 005340EE push ecx
    c.eax = c.esp;  // 005340EF mov eax, esp
    W32(c.eax, c.ecx);  // 005340F1 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005340F8);  // 005340F3 call 0x0011D930
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x24u)));  // 005340F8 cvtsi2ss xmm0, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 005340FE add esp, 0x04
    W32(c.esp, c.xmm[0].u[0]);  // 00534101 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0053410B);  // 00534106 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0053410B mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 00534110 add esp, 0x04
    if (c.eax != c.esi) {  // 00534115 jz 0x0053411A
        c.esi = c.eax + 0x4u;  // 00534117 lea esi, [eax+0x04]
    }
    c.eax = c.esp + 0x20u;  // 0053411A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0053411E push eax
    c.ecx = c.esp + 0x20u;  // 0053411F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00534123 push ecx
    CallAt(c, 0x0011D8B0, 0x00534129);  // 00534124 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00534129 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0053412B mov ecx, [esi]
    Push(c, c.eax);  // 0053412D push eax
    Push(c, c.ecx);  // 0053412E push ecx
    CallAt(c, R32(0x9221A4u), 0x00534135);  // 0053412F call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00534135 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 00534138 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0053413C mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00534149);  // 00534144 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00534149 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0053414D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00534154 pop esi
    c.esp = c.esp + 0xCu;  // 00534155 add esp, 0x0C
    return Ret(c);  // 00534158 ret
}

// BroLvl_kasserine_RunOn_534300 (00534300): the texts ev02_roof_mg; calls BroLvl_kasserine_GoToNodeUntilNear, ScriptString_FromText, ScriptString_Release; the script interface's 0x9223A0, 0x9221C4, 0x92272C; an SEH frame
void BroLvl_kasserine_RunOn_534300(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00534300 push 0xFFFFFFFF
    Push(c, 0x3499BCu);  // 00534302 push 0x3499BC
    c.eax = R32(c.fs_base);  // 00534307 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053430D push eax
    W32(c.fs_base, c.esp);  // 0053430E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00534315 push ecx
    Push(c, c.esi);  // 00534316 push esi
    c.esi = R32(c.esp + 0x18u);  // 00534317 mov esi, [esp+0x18]
    Push(c, c.edi);  // 0053431B push edi
    Push(c, 0x0u);  // 0053431C push 0x00
    Push(c, 0x1u);  // 0053431E push 0x01
    Push(c, 0x1u);  // 00534320 push 0x01
    Push(c, c.esi);  // 00534322 push esi
    CallAt(c, R32(0x9223A0u), 0x00534329);  // 00534323 call [0x009223A0]
    c.esp = c.esp + 0xCu;  // 00534329 add esp, 0x0C
    c.eax = c.esp;  // 0053432C mov eax, esp
    W32(c.eax, 0x1000u);  // 0053432E mov dword ptr [eax], 0x1000
    c.eax = R32(c.esp + 0x24u);  // 00534334 mov eax, [esp+0x24]
    W32(c.esp + 0xCu, c.esp);  // 00534338 mov [esp+0x0C], esp
    Push(c, c.eax);  // 0053433C push eax
    Push(c, c.ecx);  // 0053433D push ecx
    c.eax = c.esp;  // 0053433E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00534340 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00534344 mov [eax], esi
    CallAt(c, 0x00531B70, 0x0053434B);  // 00534346 call 0x00531B70
    c.esp = c.esp + 0xCu;  // 0053434B add esp, 0x0C
    Push(c, 0x802700u);  // 0053434E push 0x802700
    c.ecx = c.esp + 0x20u;  // 00534353 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0053435C);  // 00534357 call 0x0011EB50
    Push(c, 0x0u);  // 0053435C push 0x00
    Push(c, 0x0u);  // 0053435E push 0x00
    Push(c, 0x0u);  // 00534360 push 0x00
    c.ecx = c.esp + 0x28u;  // 00534362 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00534366 push 0xD786B4C
    Push(c, c.ecx);  // 0053436B push ecx
    W32(c.esp + 0x28u, 0x0u);  // 0053436C mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x0053437A);  // 00534374 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0053437A add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0053437D lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 00534381 mov edi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00534383 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00534390);  // 0053438B call 0x0011D640
    Push(c, c.edi);  // 00534390 push edi
    Push(c, c.esi);  // 00534391 push esi
    CallAt(c, R32(0x92272Cu), 0x00534398);  // 00534392 call [0x0092272C]
    c.ecx = R32(c.esp + 0x14u);  // 00534398 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 0053439C add esp, 0x08
    c.edi = Pop(c);  // 0053439F pop edi
    W32(c.fs_base, c.ecx);  // 005343A0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005343A7 pop esi
    c.esp = c.esp + 0x10u;  // 005343A8 add esp, 0x10
    return Ret(c);  // 005343AB ret
}

// BroLvl_kasserine_WaitTill_535060 (00535060): the texts ev03_medkit; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release; the script interface's 0x9225C0, 0x9221C4, 0x922540; an SEH frame
void BroLvl_kasserine_WaitTill_535060(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00535060 push 0xFFFFFFFF
    Push(c, 0x349A50u);  // 00535062 push 0x349A50
    c.eax = R32(c.fs_base);  // 00535067 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053506D push eax
    W32(c.fs_base, c.esp);  // 0053506E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00535075 push ecx
    c.eax = R32(0x921E04u);  // 00535076 mov eax, [0x00921E04]
    Push(c, c.esi);  // 0053507B push esi
    c.esi = R32(c.esp + 0x18u);  // 0053507C mov esi, [esp+0x18]
    Push(c, 0xFA49A9E6u);  // 00535080 push 0xFA49A9E6
    Push(c, c.esi);  // 00535085 push esi
    W8(c.eax + 0x96Fu, uint8_t(0x0u));  // 00535086 mov byte ptr [eax+0x96F], 0x00
    CallAt(c, R32(0x9225C0u), 0x00535093);  // 0053508D call [0x009225C0]
    c.esp = c.esp + 0x8u;  // 00535093 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 00535096 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0053509B push eax
    Push(c, c.ecx);  // 0053509C push ecx
    c.eax = c.esp;  // 0053509D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0053509F mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005350A3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005350AA);  // 005350A5 call 0x0011E570
    c.ecx = R32(0x921E04u);  // 005350AA mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 005350B0 add esp, 0x08
    W8(c.ecx + 0x96Fu, uint8_t(0x1u));  // 005350B3 mov byte ptr [ecx+0x96F], 0x01
    Push(c, 0x80279Cu);  // 005350BA push 0x80279C
    c.ecx = c.esp + 0x1Cu;  // 005350BF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005350C8);  // 005350C3 call 0x0011EB50
    Push(c, 0x0u);  // 005350C8 push 0x00
    Push(c, 0x0u);  // 005350CA push 0x00
    Push(c, 0x0u);  // 005350CC push 0x00
    c.edx = c.esp + 0x24u;  // 005350CE lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005350D2 push 0xD786B4C
    Push(c, c.edx);  // 005350D7 push edx
    W32(c.esp + 0x24u, 0x0u);  // 005350D8 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x005350E6);  // 005350E0 call [0x009221C4]
    Push(c, c.eax);  // 005350E6 push eax
    CallAt(c, R32(0x922540u), 0x005350ED);  // 005350E7 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 005350ED add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 005350F0 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005350F4 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00535101);  // 005350FC call 0x0011D640
    Push(c, c.esi);  // 00535101 push esi
    CallAt(c, R32(0x922540u), 0x00535108);  // 00535102 call [0x00922540]
    c.ecx = R32(c.esp + 0xCu);  // 00535108 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0053510C add esp, 0x04
    W32(c.fs_base, c.ecx);  // 0053510F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00535116 pop esi
    c.esp = c.esp + 0x10u;  // 00535117 add esp, 0x10
    return Ret(c);  // 0053511A ret
}

// BroLvl_kasserine_Wait_535A10 (00535A10): the texts ev05_nebelwerfer_battle_trigger; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221C4, 0x922540; an SEH frame
void BroLvl_kasserine_Wait_535A10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00535A10 push 0xFFFFFFFF
    Push(c, 0x349B04u);  // 00535A12 push 0x349B04
    c.eax = R32(c.fs_base);  // 00535A17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00535A1D push eax
    W32(c.fs_base, c.esp);  // 00535A1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00535A25 sub esp, 0x08
    Push(c, c.esi);  // 00535A28 push esi
    Push(c, 0x40000000u);  // 00535A29 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00535A33);  // 00535A2E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00535A33 add esp, 0x04
    Push(c, 0x802884u);  // 00535A36 push 0x802884
    c.ecx = c.esp + 0x8u;  // 00535A3B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00535A44);  // 00535A3F call 0x0011EB50
    Push(c, 0x0u);  // 00535A44 push 0x00
    Push(c, 0x0u);  // 00535A46 push 0x00
    Push(c, 0x0u);  // 00535A48 push 0x00
    c.eax = c.esp + 0x10u;  // 00535A4A lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00535A4E push 0xD786B4C
    Push(c, c.eax);  // 00535A53 push eax
    W32(c.esp + 0x28u, 0x0u);  // 00535A54 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00535A62);  // 00535A5C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00535A62 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00535A65 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00535A69 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00535A6B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00535A78);  // 00535A73 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 00535A78 mov ecx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x945u)));  // 00535A7E mov al, byte ptr [ecx+0x945]
    if ((c.eax & 0xFF) != 0) {  // 00535A86 jz 0x00535AA2
        Push(c, c.esi);  // 00535A88 push esi
        CallAt(c, R32(0x922540u), 0x00535A8F);  // 00535A89 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00535A8F add esp, 0x04
        c.ecx = R32(c.esp + 0xCu);  // 00535A92 mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 00535A96 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 00535A9D pop esi
        c.esp = c.esp + 0x14u;  // 00535A9E add esp, 0x14
        return Ret(c);  // 00535AA1 ret
    }
    c.eax = 0xE2A210CFu;  // 00535AA2 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00535AA7 push eax
    Push(c, c.ecx);  // 00535AA8 push ecx
    c.eax = c.esp;  // 00535AA9 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00535AAB mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00535AAF mov [eax], esi
    CallAt(c, 0x0011E570, 0x00535AB6);  // 00535AB1 call 0x0011E570
    c.edx = R32(0x921E04u);  // 00535AB6 mov edx, [0x00921E04]
    c.ecx = R32(c.esp + 0x14u);  // 00535ABC mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 00535AC0 add esp, 0x08
    W8(c.edx + 0x945u, uint8_t(0x1u));  // 00535AC3 mov byte ptr [edx+0x945], 0x01
    W32(c.fs_base, c.ecx);  // 00535ACA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00535AD1 pop esi
    c.esp = c.esp + 0x14u;  // 00535AD2 add esp, 0x14
    return Ret(c);  // 00535AD5 ret
}

// BroLvl_kasserine_RunOn_543320 (00543320): the texts friendly_chain_; calls ScrString_AppendInt, ScriptString_Release, ScriptString_Copy, FUN_00539450; the script interface's 0x9221C4; an SEH frame
void BroLvl_kasserine_RunOn_543320(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00543320 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00543326 push 0xFFFFFFFF
    Push(c, 0x34A80Au);  // 00543328 push 0x34A80A
    Push(c, c.eax);  // 0054332D push eax
    W32(c.fs_base, c.esp);  // 0054332E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00543335 push esi
    Push(c, c.edi);  // 00543336 push edi
    c.eax = R32(0x921E04u);  // 00543337 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x998u);  // 0054333C mov eax, [eax+0x998]
    c.esi = R32(c.esp + 0x18u);  // 00543342 mov esi, [esp+0x18]
    c.ecx = 0u;  // 00543346 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) > int32_t(c.eax)) ? 1u : 0u);  // 0054334A setnle cl
    W32(c.esp + 0x10u, 0x0u);  // 0054334D mov dword ptr [esp+0x10], 0x00
    c.eax = c.ecx;  // 00543355 mov eax, ecx
    if (c.eax != 0) {  // 00543359 jz 0x005433B8
        Push(c, c.esi);  // 0054335B push esi
        c.edx = c.esp + 0x1Cu;  // 0054335C lea edx, [esp+0x1C]
        Push(c, 0x803B10u);  // 00543360 push 0x803B10
        Push(c, c.edx);  // 00543365 push edx
        CallAt(c, 0x0011A7D0, 0x0054336B);  // 00543366 call 0x0011A7D0
        Push(c, 0x0u);  // 0054336B push 0x00
        Push(c, 0x0u);  // 0054336D push 0x00
        Push(c, 0x0u);  // 0054336F push 0x00
        Push(c, 0xD786B4Cu);  // 00543371 push 0xD786B4C
        Push(c, c.eax);  // 00543376 push eax
        W8(c.esp + 0x30u, uint8_t(0x1u));  // 00543377 mov byte ptr [esp+0x30], 0x01
        CallAt(c, R32(0x9221C4u), 0x00543382);  // 0054337C call [0x009221C4]
        c.esp = c.esp + 0x20u;  // 00543382 add esp, 0x20
        c.ecx = c.esp + 0x18u;  // 00543385 lea ecx, [esp+0x18]
        c.edi = c.eax;  // 00543389 mov edi, eax
        W8(c.esp + 0x10u, uint8_t(0x0u));  // 0054338B mov byte ptr [esp+0x10], 0x00
        CallAt(c, 0x0011D640, 0x00543395);  // 00543390 call 0x0011D640
        Push(c, c.ecx);  // 00543395 push ecx
        c.eax = c.esp + 0x20u;  // 00543396 lea eax, [esp+0x20]
        c.ecx = c.esp;  // 0054339A mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0054339C mov [esp+0x1C], esp
        Push(c, c.eax);  // 005433A0 push eax
        CallAt(c, 0x0011D5E0, 0x005433A6);  // 005433A1 call 0x0011D5E0
        Push(c, c.esi);  // 005433A6 push esi
        Push(c, c.ecx);  // 005433A7 push ecx
        c.eax = c.esp;  // 005433A8 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 005433AA mov [esp+0x24], esp
        W32(c.eax, c.edi);  // 005433AE mov [eax], edi
        CallAt(c, 0x00539450, 0x005433B5);  // 005433B0 call 0x00539450
        c.esp = c.esp + 0xCu;  // 005433B5 add esp, 0x0C
    }
    c.ecx = c.esp + 0x1Cu;  // 005433B8 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005433BC mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005433C9);  // 005433C4 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005433C9 mov ecx, [esp+0x08]
    c.edi = Pop(c);  // 005433CD pop edi
    W32(c.fs_base, c.ecx);  // 005433CE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005433D5 pop esi
    c.esp = c.esp + 0xCu;  // 005433D6 add esp, 0x0C
    return Ret(c);  // 005433D9 ret
}

// BroLvl_kasserine_Wait_549FD0 (00549FD0): a piece of FUN_00549e00 (+0x1D0); the texts death; calls Scr_EndOnString, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Wait, Scr_AddThreadImport; the script interface's 0x922188, 0x92222C
void BroLvl_kasserine_Wait_549FD0(X86Context& c) {
    Push(c, c.esi);  // 00549FD0 push esi
    Push(c, c.edi);  // 00549FD1 push edi
    c.edi = R32(c.esp + 0xCu);  // 00549FD2 mov edi, [esp+0x0C]
    Push(c, 0x831F60u);  // 00549FD6 push 0x831F60
    Push(c, c.ecx);  // 00549FDB push ecx
    c.eax = c.esp;  // 00549FDC mov eax, esp
    W32(c.eax, c.edi);  // 00549FDE mov [eax], edi
    CallAt(c, 0x0011D930, 0x00549FE5);  // 00549FE0 call 0x0011D930
    c.eax = R32(0x921E04u);  // 00549FE5 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00549FEA add esp, 0x08
    if (c.eax != 0) {  // 00549FEF jz 0x00549FF6
        c.eax = c.eax + 0x4u;  // 00549FF1 add eax, 0x04
        goto loc_00549FF8;  // 00549FF4 jmp 0x00549FF8
    }
    c.eax = 0u;  // 00549FF6 xor eax, eax
loc_00549FF8:
    c.eax = R32(c.eax);  // 00549FF8 mov eax, [eax]
    Push(c, 0xE0B1A1C5u);  // 00549FFA push 0xE0B1A1C5
    Push(c, c.eax);  // 00549FFF push eax
    CallAt(c, R32(0x922188u), 0x0054A006);  // 0054A000 call [0x00922188]
    Push(c, c.edi);  // 0054A006 push edi
    CallAt(c, 0x0011DB20, 0x0054A00C);  // 0054A007 call 0x0011DB20
    c.esi = c.eax;  // 0054A00C mov esi, eax
    c.esp = c.esp + 0xCu;  // 0054A00E add esp, 0x0C
    if (c.esi == 0) {  // 0054A013 jnz 0x0054A01A
        c.esi = 0x922E94u;  // 0054A015 mov esi, 0x922E94
    }
    Push(c, 0xA1635522u);  // 0054A01A push 0xA1635522
    c.ecx = c.esi;  // 0054A01F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0054A026);  // 0054A021 call 0x0011DB70
    if (c.eax == 0) {  // 0054A028 jnz 0x0054A044
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0054A02A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 0054A02F mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 0054A033 mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0054A037 push ecx
        Push(c, 0xA1635522u);  // 0054A038 push 0xA1635522
        c.ecx = c.esi;  // 0054A03D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0054A044);  // 0054A03F call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0054A044 mov byte ptr [eax], 0x00
    c.edx = R32(0x921E04u);  // 0054A047 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x940u);  // 0054A04D mov eax, [edx+0x940]
    Push(c, c.eax);  // 0054A053 push eax
    CallAt(c, R32(0x92222Cu), 0x0054A05A);  // 0054A054 call [0x0092222C]
    c.ecx = R32(0x921E04u);  // 0054A05A mov ecx, [0x00921E04]
    c.ecx = R32(c.ecx + 0x950u);  // 0054A060 mov ecx, [ecx+0x950]
    c.ecx = c.ecx + c.eax;  // 0054A066 add ecx, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0054A068 cvtsi2ss xmm0, ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0054A06C movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0054A076);  // 0054A071 call 0x0011E4F0
    c.eax = c.esp;  // 0054A076 mov eax, esp
    Push(c, 0x548320u);  // 0054A078 push 0x548320
    Push(c, 0x0u);  // 0054A07D push 0x00
    Push(c, 0x0u);  // 0054A07F push 0x00
    Push(c, 0x0u);  // 0054A081 push 0x00
    Push(c, 0x0u);  // 0054A083 push 0x00
    W32(c.eax, c.edi);  // 0054A085 mov [eax], edi
    CallAt(c, 0x0011A910, 0x0054A08C);  // 0054A087 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0054A08C add esp, 0x18
    c.edi = Pop(c);  // 0054A08F pop edi
    c.esi = Pop(c);  // 0054A090 pop esi
    return Ret(c);  // 0054A091 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005340B0) { decomp::BroLvl_kasserine_Wait_5340B0(ctx); }
DECOMP_FUNC(00534300) { decomp::BroLvl_kasserine_RunOn_534300(ctx); }
DECOMP_FUNC(00535060) { decomp::BroLvl_kasserine_WaitTill_535060(ctx); }
DECOMP_FUNC(00535A10) { decomp::BroLvl_kasserine_Wait_535A10(ctx); }
DECOMP_FUNC(00543320) { decomp::BroLvl_kasserine_RunOn_543320(ctx); }
DECOMP_FUNC(00549FD0) { decomp::BroLvl_kasserine_Wait_549FD0(ctx); }
