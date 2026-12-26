// script / KASSRINE mission section, agent 1 round 78: kassrine level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_kasserine_MimiDestructionTriggers_Wait_535630 (00535630): the texts mimi00_destruction_trigger, mimi01_destruction_trigger; calls Scr_Wait, ScrHandle_GetString2B50, ScriptString_Equals, ScriptString_Release, BroScr_TriggerOff, Scr_WaitTill, BroScr_TriggerOn; the script interface's 0x9225C0, 0x9221A4, 0x922540; an SEH frame
void BroLvl_kasserine_MimiDestructionTriggers_Wait_535630(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00535630 push 0xFFFFFFFF
    Push(c, 0x349AD0u);  // 00535632 push 0x349AD0
    c.eax = R32(c.fs_base);  // 00535637 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053563D push eax
    W32(c.fs_base, c.esp);  // 0053563E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00535645 sub esp, 0x08
    Push(c, c.ebx);  // 00535648 push ebx
    Push(c, c.esi);  // 00535649 push esi
    Push(c, c.edi);  // 0053564A push edi
    c.edi = R32(0x922EC0u);  // 0053564B mov edi, [0x00922EC0]
    Push(c, 0x3F800000u);  // 00535651 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053565B);  // 00535656 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0053565B add esp, 0x04
    c.eax = c.esp + 0xCu;  // 0053565E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00535662 push eax
    c.ecx = c.esp + 0x28u;  // 00535663 lea ecx, [esp+0x28]
    CallAt(c, 0x00119EF0, 0x0053566C);  // 00535667 call 0x00119EF0
    Push(c, 0x802850u);  // 0053566C push 0x802850
    Push(c, c.eax);  // 00535671 push eax
    W32(c.esp + 0x24u, 0x0u);  // 00535672 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D7C0, 0x0053567F);  // 0053567A call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0053567F or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00535682 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00535685 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00535689 mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 0053568B mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00535694);  // 0053568F call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00535696 jz 0x005356A8
        c.ecx = R32(0x921E04u);  // 00535698 mov ecx, [0x00921E04]
        SetLow8(c.eax, uint32_t(R8(c.ecx + 0x938u)));  // 0053569E mov al, byte ptr [ecx+0x938]
        c.edi = 0u;  // 005356A4 xor edi, edi
        goto loc_005356EF;  // 005356A6 jmp 0x005356EF
    }
    c.edx = c.esp + 0x10u;  // 005356A8 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005356AC push edx
    c.ecx = c.esp + 0x28u;  // 005356AD lea ecx, [esp+0x28]
    CallAt(c, 0x00119EF0, 0x005356B6);  // 005356B1 call 0x00119EF0
    Push(c, 0x802834u);  // 005356B6 push 0x802834
    Push(c, c.eax);  // 005356BB push eax
    W32(c.esp + 0x24u, 0x1u);  // 005356BC mov dword ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D7C0, 0x005356C9);  // 005356C4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005356C9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005356CC lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005356D0 mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 005356D2 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005356DB);  // 005356D6 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005356F7;  // 005356DD jz 0x005356F7
    c.eax = R32(0x921E04u);  // 005356DF mov eax, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x9A4u)));  // 005356E4 mov al, byte ptr [eax+0x9A4]
    c.edi = 0x1u;  // 005356EA mov edi, 0x01
loc_005356EF:
    if ((c.eax & 0xFF) != 0) goto loc_005357C3;  // 005356F1 jnz 0x005357C3
loc_005356F7:
    c.ecx = R32(0x921E04u);  // 005356F7 mov ecx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x970u)));  // 005356FD mov al, byte ptr [ecx+0x970]
    ua = (c.eax & 0xFF);
    c.esi = R32(c.esp + 0x24u);  // 00535705 mov esi, [esp+0x24]
    if (ua == 0) {  // 00535709 jnz 0x00535743
        Push(c, c.ecx);  // 0053570B push ecx
        c.eax = c.esp;  // 0053570C mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0053570E mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 00535712 mov [eax], esi
        CallAt(c, 0x0019B830, 0x00535719);  // 00535714 call 0x0019B830
        c.esp = c.esp + 0x4u;  // 00535719 add esp, 0x04
        c.eax = 0xBFEF0971u;  // 0053571C mov eax, 0xBFEF0971
        Push(c, c.eax);  // 00535721 push eax
        Push(c, c.ecx);  // 00535722 push ecx
        c.eax = c.esp;  // 00535723 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 00535725 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 00535729 mov [eax], esi
        CallAt(c, 0x0011E570, 0x00535730);  // 0053572B call 0x0011E570
        c.esp = c.esp + 0x4u;  // 00535730 add esp, 0x04
        c.eax = c.esp;  // 00535733 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 00535735 mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 00535739 mov [eax], esi
        CallAt(c, 0x0019B940, 0x00535740);  // 0053573B call 0x0019B940
        c.esp = c.esp + 0x4u;  // 00535740 add esp, 0x04
    }
    Push(c, 0x3B914AC2u);  // 00535743 push 0x3B914AC2
    Push(c, c.esi);  // 00535748 push esi
    CallAt(c, R32(0x9225C0u), 0x0053574F);  // 00535749 call [0x009225C0]
    c.esp = c.esp + 0x8u;  // 0053574F add esp, 0x08
    c.eax = 0xE2A210CFu;  // 00535752 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00535757 push eax
    Push(c, c.ecx);  // 00535758 push ecx
    c.eax = c.esp;  // 00535759 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0053575B mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0053575F mov [eax], esi
    CallAt(c, 0x0011E570, 0x00535766);  // 00535761 call 0x0011E570
    c.eax = R32(0x921E04u);  // 00535766 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0053576B add esp, 0x08
    if (c.edi == 0) {  // 00535770 jnz 0x005357A4
        if (c.eax != 0) {  // 00535774 jz 0x0053578E
            c.edx = R32(c.eax + 0x4u);  // 00535776 mov edx, [eax+0x04]
            c.eax = c.eax + 0x4u;  // 00535779 add eax, 0x04
            Push(c, 0x2B2E9400u);  // 0053577C push 0x2B2E9400
            Push(c, c.edx);  // 00535781 push edx
            CallAt(c, R32(0x9221A4u), 0x00535788);  // 00535782 call [0x009221A4]
            c.esp = c.esp + 0x8u;  // 00535788 add esp, 0x08
            Push(c, c.esi);  // 0053578B push esi
            goto loc_005357C8;  // 0053578C jmp 0x005357C8
        }
        c.eax = 0u;  // 0053578E xor eax, eax
        c.edx = R32(c.eax);  // 00535790 mov edx, [eax]
        Push(c, 0x2B2E9400u);  // 00535792 push 0x2B2E9400
        Push(c, c.edx);  // 00535797 push edx
        CallAt(c, R32(0x9221A4u), 0x0053579E);  // 00535798 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0053579E add esp, 0x08
        Push(c, c.esi);  // 005357A1 push esi
        goto loc_005357C8;  // 005357A2 jmp 0x005357C8
    }
    if (c.eax != 0) {  // 005357A6 jz 0x005357AD
        c.eax = c.eax + 0x4u;  // 005357A8 add eax, 0x04
        goto loc_005357AF;  // 005357AB jmp 0x005357AF
    }
    c.eax = 0u;  // 005357AD xor eax, eax
loc_005357AF:
    c.eax = R32(c.eax);  // 005357AF mov eax, [eax]
    Push(c, 0x2B2E9401u);  // 005357B1 push 0x2B2E9401
    Push(c, c.eax);  // 005357B6 push eax
    CallAt(c, R32(0x9221A4u), 0x005357BD);  // 005357B7 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005357BD add esp, 0x08
    Push(c, c.esi);  // 005357C0 push esi
    goto loc_005357C8;  // 005357C1 jmp 0x005357C8
loc_005357C3:
    c.ecx = R32(c.esp + 0x24u);  // 005357C3 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 005357C7 push ecx
loc_005357C8:
    CallAt(c, R32(0x922540u), 0x005357CE);  // 005357C8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 005357CE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 005357D2 add esp, 0x04
    c.edi = Pop(c);  // 005357D5 pop edi
    c.esi = Pop(c);  // 005357D6 pop esi
    W32(c.fs_base, c.ecx);  // 005357D7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005357DE pop ebx
    c.esp = c.esp + 0x14u;  // 005357DF add esp, 0x14
    return Ret(c);  // 005357E2 ret
}

// BroLvl_kasserine_MimiCharge_WaitTill_5391E0 (005391E0): the texts mimi0, _destruction_trigger, mimi_charge, mimi_charge_active; calls ScrString_AppendInt, ScriptString_ConcatText, ScriptString_Release, BroScr_SpawnScriptModelAt, Scr_WaitTill; the script interface's 0x9221C4, 0x9221A4, 0x922338, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasserine_MimiCharge_WaitTill_5391E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005391E0 push 0xFFFFFFFF
    Push(c, 0x349DBCu);  // 005391E2 push 0x349DBC
    c.eax = R32(c.fs_base);  // 005391E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005391ED push eax
    W32(c.fs_base, c.esp);  // 005391EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005391F5 push ecx
    Push(c, c.esi);  // 005391F6 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 005391F7 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 005391FB push edi
    Push(c, c.esi);  // 005391FC push esi
    c.eax = c.esp + 0xCu;  // 005391FD lea eax, [esp+0x0C]
    Push(c, 0x802C04u);  // 00539201 push 0x802C04
    Push(c, c.eax);  // 00539206 push eax
    CallAt(c, 0x0011A7D0, 0x0053920C);  // 00539207 call 0x0011A7D0
    Push(c, 0x802BECu);  // 0053920C push 0x802BEC
    Push(c, c.eax);  // 00539211 push eax
    c.ecx = c.esp + 0x34u;  // 00539212 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00539216 push ecx
    W32(c.esp + 0x2Cu, 0x0u);  // 00539217 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011EEC0, 0x00539224);  // 0053921F call 0x0011EEC0
    Push(c, 0x0u);  // 00539224 push 0x00
    Push(c, 0x0u);  // 00539226 push 0x00
    Push(c, 0x0u);  // 00539228 push 0x00
    Push(c, 0xD786B4Cu);  // 0053922A push 0xD786B4C
    Push(c, c.eax);  // 0053922F push eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00539230 mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221C4u), 0x0053923B);  // 00539235 call [0x009221C4]
    c.esp = c.esp + 0x2Cu;  // 0053923B add esp, 0x2C
    c.ecx = c.esp + 0x20u;  // 0053923E lea ecx, [esp+0x20]
    c.edi = c.eax;  // 00539242 mov edi, eax
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00539244 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0053924E);  // 00539249 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0053924E lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00539252 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053925F);  // 0053925A call 0x0011D640
    Push(c, 0xBFEF0971u);  // 0053925F push 0xBFEF0971
    Push(c, c.edi);  // 00539264 push edi
    CallAt(c, R32(0x9221A4u), 0x0053926B);  // 00539265 call [0x009221A4]
    Push(c, c.esi);  // 0053926B push esi
    c.edx = c.esp + 0x2Cu;  // 0053926C lea edx, [esp+0x2C]
    Push(c, 0x802BE0u);  // 00539270 push 0x802BE0
    Push(c, c.edx);  // 00539275 push edx
    CallAt(c, 0x0011A7D0, 0x0053927B);  // 00539276 call 0x0011A7D0
    Push(c, 0x0u);  // 0053927B push 0x00
    Push(c, 0x0u);  // 0053927D push 0x00
    Push(c, 0x0u);  // 0053927F push 0x00
    Push(c, 0xD786B4Cu);  // 00539281 push 0xD786B4C
    Push(c, c.eax);  // 00539286 push eax
    W32(c.esp + 0x3Cu, 0x2u);  // 00539287 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221C4u), 0x00539295);  // 0053928F call [0x009221C4]
    c.esp = c.esp + 0x28u;  // 00539295 add esp, 0x28
    c.ecx = c.esp + 0x20u;  // 00539298 lea ecx, [esp+0x20]
    c.edi = c.eax;  // 0053929C mov edi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0053929E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005392AB);  // 005392A6 call 0x0011D640
    c.eax = R32(0x921E04u);  // 005392AB mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x90Cu);  // 005392B0 mov ecx, [eax+0x90C]
    Push(c, c.ecx);  // 005392B6 push ecx
    Push(c, c.ecx);  // 005392B7 push ecx
    c.edx = c.esp;  // 005392B8 mov edx, esp
    W32(c.esp + 0x28u, c.esp);  // 005392BA mov [esp+0x28], esp
    Push(c, c.esi);  // 005392BE push esi
    Push(c, 0x802820u);  // 005392BF push 0x802820
    Push(c, c.edx);  // 005392C4 push edx
    CallAt(c, 0x0011A7D0, 0x005392CA);  // 005392C5 call 0x0011A7D0
    c.esp = c.esp + 0x8u;  // 005392CA add esp, 0x08
    c.eax = c.esp;  // 005392CD mov eax, esp
    W32(c.eax, c.edi);  // 005392CF mov [eax], edi
    c.eax = c.esp + 0x14u;  // 005392D1 lea eax, [esp+0x14]
    W32(c.esp + 0x2Cu, c.esp);  // 005392D5 mov [esp+0x2C], esp
    Push(c, c.eax);  // 005392D9 push eax
    CallAt(c, 0x00134010, 0x005392DF);  // 005392DA call 0x00134010
    c.eax = R32(0x921E04u);  // 005392DF mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 005392E4 add esp, 0x10
    if (c.esi != 0) goto loc_00539315;  // 005392E9 jnz 0x00539315
    if (c.eax != 0) {  // 005392ED jz 0x005392F4
        c.ecx = c.eax + 0x4u;  // 005392EF lea ecx, [eax+0x04]
        goto loc_005392F6;  // 005392F2 jmp 0x005392F6
    }
    c.ecx = 0u;  // 005392F4 xor ecx, ecx
loc_005392F6:
    c.eax = 0x2B2E9400u;  // 005392F6 mov eax, 0x2B2E9400
    Push(c, c.eax);  // 005392FB push eax
    Push(c, c.ecx);  // 005392FC push ecx
    c.ecx = R32(c.ecx);  // 005392FD mov ecx, [ecx]
    c.eax = c.esp;  // 005392FF mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00539301 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00539305 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0053930C);  // 00539307 call 0x0011E570
    Push(c, 0x1u);  // 0053930C push 0x01
    Push(c, 0xD4843191u);  // 0053930E push 0xD4843191
    goto loc_0053933D;  // 00539313 jmp 0x0053933D
loc_00539315:
    if (c.eax != 0) {  // 00539317 jz 0x0053931E
        c.ecx = c.eax + 0x4u;  // 00539319 lea ecx, [eax+0x04]
        goto loc_00539320;  // 0053931C jmp 0x00539320
    }
    c.ecx = 0u;  // 0053931E xor ecx, ecx
loc_00539320:
    c.edx = R32(c.ecx);  // 00539320 mov edx, [ecx]
    c.eax = 0x2B2E9401u;  // 00539322 mov eax, 0x2B2E9401
    Push(c, c.eax);  // 00539327 push eax
    Push(c, c.ecx);  // 00539328 push ecx
    c.eax = c.esp;  // 00539329 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0053932B mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0053932F mov [eax], edx
    CallAt(c, 0x0011E570, 0x00539336);  // 00539331 call 0x0011E570
    Push(c, 0x1u);  // 00539336 push 0x01
    Push(c, 0xD4853191u);  // 00539338 push 0xD4853191
loc_0053933D:
    CallAt(c, R32(0x922338u), 0x00539343);  // 0053933D call [0x00922338]
    c.eax = R32(0x921E04u);  // 00539343 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x850u);  // 00539348 mov ecx, [eax+0x850]
    c.esp = c.esp + 0x10u;  // 0053934E add esp, 0x10
    c.ecx = c.ecx + 1u;  // 00539351 inc ecx
    Push(c, 0x10u);  // 00539352 push 0x10
    W32(c.eax + 0x850u, c.ecx);  // 00539354 mov [eax+0x850], ecx
    CallAt(c, R32(0x922928u), 0x00539360);  // 0053935A call [0x00922928]
    c.ecx = R32(c.esp + 0x20u);  // 00539360 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00539364 add esp, 0x04
    if (c.eax != 0) {  // 00539369 jz 0x00539380
        W32(c.eax, 0x7F4A1Cu);  // 0053936B mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x535340u);  // 00539371 mov dword ptr [eax+0x04], 0x535340
        W32(c.eax + 0x8u, c.ecx);  // 00539378 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.esi);  // 0053937B mov [eax+0x0C], esi
        goto loc_00539382;  // 0053937E jmp 0x00539382
    }
    c.eax = 0u;  // 00539380 xor eax, eax
loc_00539382:
    Push(c, 0x0u);  // 00539382 push 0x00
    Push(c, c.eax);  // 00539384 push eax
    Push(c, c.ecx);  // 00539385 push ecx
    Push(c, 0x0u);  // 00539386 push 0x00
    Push(c, 0x0u);  // 00539388 push 0x00
    Push(c, 0x0u);  // 0053938A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00539392);  // 0053938C call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 00539392 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 00539396 add esp, 0x18
    c.edi = Pop(c);  // 00539399 pop edi
    W32(c.fs_base, c.ecx);  // 0053939A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005393A1 pop esi
    c.esp = c.esp + 0x10u;  // 005393A2 add esp, 0x10
    return Ret(c);  // 005393A5 ret
}

// BroLvl_kasserine_WaitLoop_541810 (00541810): calls Scr_Wait; the script interface's 0x922188, 0x922928, 0x92216C, 0x922234, 0x922230; a loop; no return of its own (runs on or jumps on)
void BroLvl_kasserine_WaitLoop_541810(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00541810 sub esp, 0x0C
    c.eax = R32(0x921E04u);  // 00541813 mov eax, [0x00921E04]
    Push(c, c.ebx);  // 00541818 push ebx
    Push(c, c.ebp);  // 00541819 push ebp
    Push(c, c.esi);  // 0054181A push esi
    W8(c.eax + 0x8FCu, uint8_t(0x0u));  // 0054181B mov byte ptr [eax+0x8FC], 0x00
    c.ecx = R32(0x921E04u);  // 00541822 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x4u);  // 00541828 mov eax, [ecx+0x04]
    Push(c, c.edi);  // 0054182B push edi
    Push(c, 0x903F3474u);  // 0054182C push 0x903F3474
    c.edi = 0u;  // 00541831 xor edi, edi
    Push(c, c.eax);  // 00541833 push eax
    W32(c.esp + 0x18u, c.edi);  // 00541834 mov [esp+0x18], edi
    CallAt(c, R32(0x922188u), 0x0054183E);  // 00541838 call [0x00922188]
    c.eax = R32(0x921E04u);  // 0054183E mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00541843 add esp, 0x08
    if (c.eax != 0) {  // 00541848 jz 0x0054184F
        c.eax = c.eax + 0x4u;  // 0054184A add eax, 0x04
        goto loc_00541851;  // 0054184D jmp 0x00541851
    }
    c.eax = 0u;  // 0054184F xor eax, eax
loc_00541851:
    c.esi = R32(c.eax);  // 00541851 mov esi, [eax]
    Push(c, 0x10u);  // 00541853 push 0x10
    CallAt(c, R32(0x922928u), 0x0054185B);  // 00541855 call [0x00922928]
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x28u)));  // 0054185B mov bl, byte ptr [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0054185F add esp, 0x04
    if (c.eax != 0) {  // 00541864 jz 0x0054187B
        W32(c.eax, 0x7F4ADCu);  // 00541866 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x531260u);  // 0054186C mov dword ptr [eax+0x04], 0x531260
        W32(c.eax + 0x8u, c.esi);  // 00541873 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00541876 mov byte ptr [eax+0x0C], bl
        goto loc_0054187D;  // 00541879 jmp 0x0054187D
    }
    c.eax = 0u;  // 0054187B xor eax, eax
loc_0054187D:
    Push(c, 0x0u);  // 0054187D push 0x00
    Push(c, c.eax);  // 0054187F push eax
    Push(c, c.esi);  // 00541880 push esi
    Push(c, 0x0u);  // 00541881 push 0x00
    Push(c, 0x0u);  // 00541883 push 0x00
    Push(c, 0x0u);  // 00541885 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054188D);  // 00541887 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054188D add esp, 0x18
loc_00541890:
    c.eax = R32(0x921E04u);  // 00541890 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8FCu)));  // 00541895 mov cl, byte ptr [eax+0x8FC]
    if ((c.ecx & 0xFF) == 0) {  // 0054189D jnz 0x0054191E
        if (int32_t(c.edi) < int32_t(0x6u)) {  // 005418A2 jnl 0x005418E6
            LoadSS(c, 0, R32(0x8039BCu));  // 005418A4 movss xmm0, dword ptr [0x008039BC]
            LoadSS(c, 1, R32(0x8039B8u));  // 005418AC movss xmm1, dword ptr [0x008039B8]
            W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005418B4 movss [esp+0x14], xmm0
            c.edx = R32(c.esp + 0x14u);  // 005418BA mov edx, [esp+0x14]
            c.xmm[0].f[0] = float(int32_t(c.edi));  // 005418BE cvtsi2ss xmm0, edi
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7C90B8u));  // 005418C2 mulss xmm0, [0x007C90B8]
            W32(c.esp + 0x18u, c.edx);  // 005418CA mov [esp+0x18], edx
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 005418CE mulss xmm0, [esp+0x18]
            c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 005418D4 subss xmm1, xmm0
            W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 005418D8 movss [esp+0x24], xmm1
            c.ebp = R32(c.esp + 0x24u);  // 005418DE mov ebp, [esp+0x24]
            c.edi = 0u;  // 005418E2 xor edi, edi
            goto loc_00541950;  // 005418E4 jmp 0x00541950
        }
        if (R32(0x922EC0u) != 0x80u) {  // 005418F0 jz 0x00541908
            LoadSS(c, 0, R32(0x83EBE8u));  // 005418F2 movss xmm0, dword ptr [0x0083EBE8]
            W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005418FA movss [esp+0x24], xmm0
            c.ebp = R32(c.esp + 0x24u);  // 00541900 mov ebp, [esp+0x24]
            c.edi = 0u;  // 00541904 xor edi, edi
            goto loc_00541950;  // 00541906 jmp 0x00541950
        }
        LoadSS(c, 0, R32(0x922EACu));  // 00541908 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00541910 movss [esp+0x24], xmm0
        c.ebp = R32(c.esp + 0x24u);  // 00541916 mov ebp, [esp+0x24]
        c.edi = 0u;  // 0054191A xor edi, edi
        goto loc_00541950;  // 0054191C jmp 0x00541950
    }
    Push(c, 0x36Au);  // 0054191E push 0x36A
    Push(c, 0x80u);  // 00541923 push 0x80
    CallAt(c, R32(0x922234u), 0x0054192E);  // 00541928 call [0x00922234]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0054192E cvtsi2ss xmm0, eax
    c.eax = R32(0x921E04u);  // 00541932 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00541937 add esp, 0x08
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0054193A movss [esp+0x24], xmm0
    c.ebp = R32(c.esp + 0x24u);  // 00541940 mov ebp, [esp+0x24]
    c.edi = 0u;  // 00541944 xor edi, edi
    goto loc_00541950;  // 00541946 jmp 0x00541950
loc_00541948:
    c.eax = R32(0x921E04u);  // 00541948 mov eax, [0x00921E04]
    c.ecx = c.ecx;  // 0054194D lea ecx, [ecx]
loc_00541950:
    if (c.eax != 0) {  // 00541952 jz 0x00541959
        c.eax = c.eax + 0x4u;  // 00541954 add eax, 0x04
        goto loc_0054195B;  // 00541957 jmp 0x0054195B
    }
    c.eax = 0u;  // 00541959 xor eax, eax
loc_0054195B:
    c.esi = R32(c.eax);  // 0054195B mov esi, [eax]
    Push(c, 0x18u);  // 0054195D push 0x18
    CallAt(c, R32(0x922928u), 0x00541965);  // 0054195F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00541965 add esp, 0x04
    if (c.eax != 0) {  // 0054196A jz 0x00541987
        W32(c.eax, 0x802428u);  // 0054196C mov dword ptr [eax], 0x802428
        W32(c.eax + 0x4u, 0x538A00u);  // 00541972 mov dword ptr [eax+0x04], 0x538A00
        W32(c.eax + 0x8u, c.esi);  // 00541979 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0054197C mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.edi);  // 0054197F mov [eax+0x10], edi
        W8(c.eax + 0x14u, uint8_t((c.ebx & 0xFF)));  // 00541982 mov byte ptr [eax+0x14], bl
        goto loc_00541989;  // 00541985 jmp 0x00541989
    }
    c.eax = 0u;  // 00541987 xor eax, eax
loc_00541989:
    Push(c, 0x0u);  // 00541989 push 0x00
    Push(c, c.eax);  // 0054198B push eax
    Push(c, c.esi);  // 0054198C push esi
    Push(c, 0x0u);  // 0054198D push 0x00
    Push(c, 0x0u);  // 0054198F push 0x00
    Push(c, 0x0u);  // 00541991 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00541999);  // 00541993 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00541999 add esp, 0x18
    c.edi = c.edi + 1u;  // 0054199C inc edi
    if (int32_t(c.edi) < int32_t(0x5u)) goto loc_00541948;  // 005419A0 jl 0x00541948
    Push(c, 0x41080000u);  // 005419A2 push 0x41080000
    CallAt(c, R32(0x922230u), 0x005419AD);  // 005419A7 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83F1F8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005419AD fadd [0x0083F1F8]
    FstpF(c, c.esp);  // 005419B3 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005419BB);  // 005419B6 call 0x0011E4F0
    c.eax = R32(c.esp + 0x14u);  // 005419BB mov eax, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 005419BF add esp, 0x04
    c.eax = c.eax + 1u;  // 005419C2 inc eax
    W32(c.esp + 0x10u, c.eax);  // 005419C3 mov [esp+0x10], eax
    c.edi = c.eax;  // 005419C7 mov edi, eax
    goto loc_00541890;  // 005419C9 jmp 0x00541890
}

// BroLvl_kasserine_WaitTill_5449D0 (005449D0): the texts ev06_tanks_slow_down0; calls ScrString_AppendInt, ScriptString_Release, Scr_WaitTill, BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find; the script interface's 0x9221C4; an SEH frame
void BroLvl_kasserine_WaitTill_5449D0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005449D0 push 0xFFFFFFFF
    Push(c, 0x34A916u);  // 005449D2 push 0x34A916
    c.eax = R32(c.fs_base);  // 005449D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005449DD push eax
    W32(c.fs_base, c.esp);  // 005449DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005449E5 push ecx
    Push(c, c.esi);  // 005449E6 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 005449E7 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 005449EB push edi
    Push(c, c.esi);  // 005449EC push esi
    c.eax = c.esp + 0x24u;  // 005449ED lea eax, [esp+0x24]
    Push(c, 0x803C50u);  // 005449F1 push 0x803C50
    Push(c, c.eax);  // 005449F6 push eax
    CallAt(c, 0x0011A7D0, 0x005449FC);  // 005449F7 call 0x0011A7D0
    Push(c, 0x0u);  // 005449FC push 0x00
    Push(c, 0x0u);  // 005449FE push 0x00
    Push(c, 0x0u);  // 00544A00 push 0x00
    Push(c, 0xD786B4Cu);  // 00544A02 push 0xD786B4C
    Push(c, c.eax);  // 00544A07 push eax
    W32(c.esp + 0x34u, 0x0u);  // 00544A08 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x00544A16);  // 00544A10 call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 00544A16 add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 00544A19 lea ecx, [esp+0x20]
    c.edi = c.eax;  // 00544A1D mov edi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00544A1F mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00544A2C);  // 00544A27 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00544A2C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00544A31 push eax
    Push(c, c.ecx);  // 00544A32 push ecx
    c.eax = c.esp;  // 00544A33 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00544A35 mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 00544A39 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00544A40);  // 00544A3B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00544A40 add esp, 0x08
    if (c.esi != 0) goto loc_00544A93;  // 00544A45 jnz 0x00544A93
    c.ecx = R32(0x921E04u);  // 00544A47 mov ecx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x908u)));  // 00544A4D mov al, byte ptr [ecx+0x908]
    Push(c, c.ecx);  // 00544A53 push ecx
    W32(c.esp + 0xCu, c.esp);  // 00544A54 mov [esp+0x0C], esp
    ua = (c.eax & 0xFF);
    c.eax = c.esp;  // 00544A5A mov eax, esp
    Push(c, c.ecx);  // 00544A5C push ecx
    W32(c.eax, 0x19u);  // 00544A5D mov dword ptr [eax], 0x19
    W32(c.esp + 0x10u, c.esp);  // 00544A63 mov [esp+0x10], esp
    c.eax = c.esp;  // 00544A67 mov eax, esp
    Push(c, c.ecx);  // 00544A69 push ecx
    W32(c.esp + 0x14u, c.esp);  // 00544A6A mov [esp+0x14], esp
    if (ua != 0) {  // 00544A6E jz 0x00544A78
        W32(c.eax, 0xAu);  // 00544A70 mov dword ptr [eax], 0x0A
        goto loc_00544A7E;  // 00544A76 jmp 0x00544A7E
    }
    W32(c.eax, 0x7u);  // 00544A78 mov dword ptr [eax], 0x07
loc_00544A7E:
    c.edx = R32(0x921E04u);  // 00544A7E mov edx, [0x00921E04]
    c.ecx = R32(c.edx + 0x924u);  // 00544A84 mov ecx, [edx+0x924]
    c.eax = c.esp;  // 00544A8A mov eax, esp
    W32(c.eax, c.ecx);  // 00544A8C mov [eax], ecx
    goto loc_00544B35;  // 00544A8E jmp 0x00544B35
loc_00544A93:
    if (c.esi == 0x1u) {  // 00544A96 jnz 0x00544AC4
        c.edx = R32(0x921E04u);  // 00544A98 mov edx, [0x00921E04]
        SetLow8(c.eax, uint32_t(R8(c.edx + 0x923u)));  // 00544A9E mov al, byte ptr [edx+0x923]
        if ((c.eax & 0xFF) != 0) goto loc_00544B3D;  // 00544AA6 jnz 0x00544B3D
        Push(c, c.ecx);  // 00544AAC push ecx
        c.eax = c.esp;  // 00544AAD mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 00544AAF mov [esp+0x0C], esp
        W32(c.eax, 0x19u);  // 00544AB3 mov dword ptr [eax], 0x19
        Push(c, c.ecx);  // 00544AB9 push ecx
        c.eax = c.esp;  // 00544ABA mov eax, esp
        W32(c.eax, 0x6u);  // 00544ABC mov dword ptr [eax], 0x06
        goto loc_00544B1C;  // 00544AC2 jmp 0x00544B1C
    }
    if (c.esi == 0x2u) {  // 00544AC7 jnz 0x00544B01
        c.eax = R32(0x921E04u);  // 00544AC9 mov eax, [0x00921E04]
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x923u)));  // 00544ACE mov cl, byte ptr [eax+0x923]
        ua = (c.ecx & 0xFF);
        Push(c, c.ecx);  // 00544AD6 push ecx
        c.eax = c.esp;  // 00544AD7 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 00544AD9 mov [esp+0x0C], esp
        Push(c, c.ecx);  // 00544ADD push ecx
        W32(c.eax, 0x19u);  // 00544ADE mov dword ptr [eax], 0x19
        W32(c.esp + 0x10u, c.esp);  // 00544AE4 mov [esp+0x10], esp
        c.eax = c.esp;  // 00544AE8 mov eax, esp
        Push(c, c.ecx);  // 00544AEA push ecx
        W32(c.esp + 0x14u, c.esp);  // 00544AEB mov [esp+0x14], esp
        if (ua == 0) {  // 00544AEF jnz 0x00544AF9
            W32(c.eax, 0x6u);  // 00544AF1 mov dword ptr [eax], 0x06
            goto loc_00544B25;  // 00544AF7 jmp 0x00544B25
        }
        W32(c.eax, 0x14u);  // 00544AF9 mov dword ptr [eax], 0x14
        goto loc_00544B25;  // 00544AFF jmp 0x00544B25
    }
    if (c.esi != 0x3u) goto loc_00544B3D;  // 00544B04 jnz 0x00544B3D
    Push(c, c.ecx);  // 00544B06 push ecx
    c.eax = c.esp;  // 00544B07 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00544B09 mov [esp+0x0C], esp
    W32(c.eax, 0x19u);  // 00544B0D mov dword ptr [eax], 0x19
    Push(c, c.ecx);  // 00544B13 push ecx
    c.eax = c.esp;  // 00544B14 mov eax, esp
    W32(c.eax, 0x4u);  // 00544B16 mov dword ptr [eax], 0x04
loc_00544B1C:
    W32(c.esp + 0x10u, c.esp);  // 00544B1C mov [esp+0x10], esp
    Push(c, c.ecx);  // 00544B20 push ecx
    W32(c.esp + 0x14u, c.esp);  // 00544B21 mov [esp+0x14], esp
loc_00544B25:
    c.ecx = R32(0x921E04u);  // 00544B25 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x924u);  // 00544B2B mov edx, [ecx+0x924]
    c.eax = c.esp;  // 00544B31 mov eax, esp
    W32(c.eax, c.edx);  // 00544B33 mov [eax], edx
loc_00544B35:
    CallAt(c, 0x005394F0, 0x00544B3A);  // 00544B35 call 0x005394F0
    c.esp = c.esp + 0xCu;  // 00544B3A add esp, 0x0C
loc_00544B3D:
    c.ecx = R32(c.esp + 0xCu);  // 00544B3D mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 00544B41 pop edi
    W32(c.fs_base, c.ecx);  // 00544B42 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00544B49 pop esi
    c.esp = c.esp + 0x10u;  // 00544B4A add esp, 0x10
    return Ret(c);  // 00544B4D ret
}

// BroLvl_kasserine_WaitTillLoop_548590 (00548590): the texts axis; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, DynArray_Resize, Scr_WaitFrames; the script interface's 0x922188, 0x922588, 0x9221A4, 0x9223D0, 0x922D74, 0x922928, 0x92216C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_kasserine_WaitTillLoop_548590(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00548590 push 0xFFFFFFFF
    Push(c, 0x34ABADu);  // 00548592 push 0x34ABAD
    c.eax = R32(c.fs_base);  // 00548597 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054859D push eax
    W32(c.fs_base, c.esp);  // 0054859E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005485A5 sub esp, 0x10
    c.eax = R32(0x921E04u);  // 005485A8 mov eax, [0x00921E04]
    Push(c, c.ebx);  // 005485AD push ebx
    c.ebx = 0u;  // 005485AE xor ebx, ebx
    Push(c, c.ebp);  // 005485B0 push ebp
    W8(c.eax + 0x96Du, uint8_t((c.ebx & 0xFF)));  // 005485B1 mov byte ptr [eax+0x96D], bl
    Push(c, c.esi);  // 005485B7 push esi
    Push(c, c.edi);  // 005485B8 push edi
    W32(c.esp + 0x14u, c.ebx);  // 005485B9 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005485BD mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005485C1 mov [esp+0x1C], ebx
    c.eax = R32(0x921E04u);  // 005485C5 mov eax, [0x00921E04]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, c.ebx);  // 005485CC mov [esp+0x28], ebx
    if (ua != ub) {  // 005485D0 jz 0x005485D7
        c.eax = c.eax + 0x4u;  // 005485D2 add eax, 0x04
        goto loc_005485D9;  // 005485D5 jmp 0x005485D9
    }
    c.eax = 0u;  // 005485D7 xor eax, eax
loc_005485D9:
    c.eax = R32(c.eax);  // 005485D9 mov eax, [eax]
    Push(c, 0x1B14ECA5u);  // 005485DB push 0x1B14ECA5
    Push(c, c.eax);  // 005485E0 push eax
    CallAt(c, R32(0x922188u), 0x005485E7);  // 005485E1 call [0x00922188]
    c.edi = R32(c.esp + 0x38u);  // 005485E7 mov edi, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 005485EB add esp, 0x08
    c.ebp = 0x2B740DD3u;  // 005485EE mov ebp, 0x2B740DD3
loc_005485F3:
    Push(c, c.ebp);  // 005485F3 push ebp
    Push(c, c.ecx);  // 005485F4 push ecx
    c.eax = c.esp;  // 005485F5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005485F7 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 005485FB mov [eax], edi
    CallAt(c, 0x0011E570, 0x00548602);  // 005485FD call 0x0011E570
    Push(c, c.edi);  // 00548602 push edi
    CallAt(c, R32(0x922588u), 0x00548609);  // 00548603 call [0x00922588]
    c.ecx = R32(0x921E04u);  // 00548609 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0054860F mov edx, [ecx+0x7F8]
    c.esp = c.esp + 0xCu;  // 00548615 add esp, 0x0C
    if (c.eax == c.edx) goto loc_005486E1;  // 0054861A jz 0x005486E1
    W8(c.ecx + 0x96Du, uint8_t((c.ebx & 0xFF)));  // 00548620 mov byte ptr [ecx+0x96D], bl
    c.eax = R32(0x921E04u);  // 00548626 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0054862D jz 0x00548634
        c.eax = c.eax + 0x4u;  // 0054862F add eax, 0x04
        goto loc_00548636;  // 00548632 jmp 0x00548636
    }
    c.eax = 0u;  // 00548634 xor eax, eax
loc_00548636:
    c.eax = R32(c.eax);  // 00548636 mov eax, [eax]
    Push(c, 0x660E8976u);  // 00548638 push 0x660E8976
    Push(c, c.eax);  // 0054863D push eax
    CallAt(c, R32(0x9221A4u), 0x00548644);  // 0054863E call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00548644 add esp, 0x08
    Push(c, 0x83208Cu);  // 00548647 push 0x83208C
    c.ecx = c.esp + 0x34u;  // 0054864C lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x00548655);  // 00548650 call 0x0011EB50
    c.ecx = c.esp + 0x30u;  // 00548655 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00548659 push ecx
    c.edx = c.esp + 0x18u;  // 0054865A lea edx, [esp+0x18]
    Push(c, c.edx);  // 0054865E push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0054865F mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9223D0u), 0x0054866A);  // 00548664 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0054866A add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 0054866D lea ecx, [esp+0x30]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00548671 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0054867A);  // 00548675 call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 0054867A mov eax, [esp+0x1C]
    c.esi = 0u;  // 0054867E xor esi, esi
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_00548723;  // 00548682 jle 0x00548723
    ua = c.esi; ub = c.eax;  // 00548688 cmp esi, eax
loc_0054868A:
    if (ua >= ub) goto loc_00548695;  // 0054868A jnb 0x00548695 (the flags of the cmp or test before each way in)
    c.eax = R32(c.esp + 0x14u);  // 0054868C mov eax, [esp+0x14]
    c.eax = c.eax + c.esi * 4;  // 00548690 lea eax, [eax+esi*4]
    goto loc_005486AD;  // 00548693 jmp 0x005486AD
loc_00548695:
    c.eax = c.esi + 0x1u;  // 00548695 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00548698 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0054869B push ecx
    Push(c, c.eax);  // 0054869C push eax
    c.ecx = c.esp + 0x1Cu;  // 0054869D lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005486A6);  // 005486A1 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005486A6 mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 005486AA lea eax, [edx+esi*4]
loc_005486AD:
    c.edx = R32(0x921E04u);  // 005486AD mov edx, [0x00921E04]
    c.edx = R32(c.edx + 0x7F8u);  // 005486B3 mov edx, [edx+0x7F8]
    Push(c, c.ecx);  // 005486B9 push ecx
    c.ecx = c.esp;  // 005486BA mov ecx, esp
    W32(c.ecx, c.edx);  // 005486BC mov [ecx], edx
    c.eax = R32(c.eax);  // 005486BE mov eax, [eax]
    Push(c, c.eax);  // 005486C0 push eax
    CallAt(c, R32(0x922D74u), 0x005486C7);  // 005486C1 call [0x00922D74]
    c.eax = R32(c.esp + 0x24u);  // 005486C7 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005486CB add esp, 0x08
    c.esi = c.esi + 1u;  // 005486CE inc esi
    ua = c.esi; ub = c.eax;  // 005486CF cmp esi, eax
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0054868A;  // 005486D1 jl 0x0054868A
    Push(c, c.ebx);  // 005486D3 push ebx
    CallAt(c, 0x0011E540, 0x005486D9);  // 005486D4 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005486D9 add esp, 0x04
    goto loc_005485F3;  // 005486DC jmp 0x005485F3
loc_005486E1:
    W8(c.ecx + 0x96Du, uint8_t(0x1u));  // 005486E1 mov byte ptr [ecx+0x96D], 0x01
    c.ecx = R32(0x921E04u);  // 005486E8 mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x4u);  // 005486EE mov esi, [ecx+0x04]
    Push(c, 0xCu);  // 005486F1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005486F9);  // 005486F3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005486F9 add esp, 0x04
    if (c.eax != c.ebx) {  // 005486FE jz 0x00548712
        W32(c.eax, 0x7F5BA0u);  // 00548700 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x540090u);  // 00548706 mov dword ptr [eax+0x04], 0x540090
        W32(c.eax + 0x8u, c.esi);  // 0054870D mov [eax+0x08], esi
        goto loc_00548714;  // 00548710 jmp 0x00548714
    }
    c.eax = 0u;  // 00548712 xor eax, eax
loc_00548714:
    Push(c, c.ebx);  // 00548714 push ebx
    Push(c, c.eax);  // 00548715 push eax
    Push(c, c.esi);  // 00548716 push esi
    Push(c, c.ebx);  // 00548717 push ebx
    Push(c, c.ebx);  // 00548718 push ebx
    Push(c, c.ebx);  // 00548719 push ebx
    CallAt(c, R32(0x92216Cu), 0x00548720);  // 0054871A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00548720 add esp, 0x18
loc_00548723:
    Push(c, c.ebx);  // 00548723 push ebx
    CallAt(c, 0x0011E540, 0x00548729);  // 00548724 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00548729 add esp, 0x04
    goto loc_005485F3;  // 0054872C jmp 0x005485F3
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00535630) { decomp::BroLvl_kasserine_MimiDestructionTriggers_Wait_535630(ctx); }
DECOMP_FUNC(005391E0) { decomp::BroLvl_kasserine_MimiCharge_WaitTill_5391E0(ctx); }
DECOMP_FUNC(00541810) { decomp::BroLvl_kasserine_WaitLoop_541810(ctx); }
DECOMP_FUNC(005449D0) { decomp::BroLvl_kasserine_WaitTill_5449D0(ctx); }
DECOMP_FUNC(00548590) { decomp::BroLvl_kasserine_WaitTillLoop_548590(ctx); }
