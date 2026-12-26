// script / MONS1 mission section, agent 1 round 79: mons1 level script functions (one per code shape; the functions of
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

// BroLvl_mons1_ShedCrashFence_WaitNotify_6D3B40 (006D3B40): the texts shed_crash_fence_trig, trigger, shed_fence_fx, shed_water_fx, vehicle_fence_impact, artillery_water; calls ScriptString_FromText, ScrWait_NotifyName, ScriptString_Release, ScrHandle_GetString2B48, Scr_Wait; the script interface's 0x9221C4, 0x922540, 0x9221DC, 0x9221EC; an SEH frame
void BroLvl_mons1_ShedCrashFence_WaitNotify_6D3B40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D3B40 push 0xFFFFFFFF
    Push(c, 0x35F8CCu);  // 006D3B42 push 0x35F8CC
    c.eax = R32(c.fs_base);  // 006D3B47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D3B4D push eax
    W32(c.fs_base, c.esp);  // 006D3B4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006D3B55 sub esp, 0x0C
    Push(c, c.ebx);  // 006D3B58 push ebx
    Push(c, c.ebp);  // 006D3B59 push ebp
    Push(c, c.esi);  // 006D3B5A push esi
    Push(c, c.edi);  // 006D3B5B push edi
    Push(c, 0x819B9Cu);  // 006D3B5C push 0x819B9C
    c.ecx = c.esp + 0x14u;  // 006D3B61 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D3B6A);  // 006D3B65 call 0x0011EB50
    Push(c, 0x83AA58u);  // 006D3B6A push 0x83AA58
    Push(c, c.ecx);  // 006D3B6F push ecx
    W32(c.esp + 0x20u, c.esp);  // 006D3B70 mov [esp+0x20], esp
    c.esi = c.esp;  // 006D3B74 mov esi, esp
    Push(c, 0x0u);  // 006D3B76 push 0x00
    Push(c, 0x0u);  // 006D3B78 push 0x00
    Push(c, 0x0u);  // 006D3B7A push 0x00
    c.eax = c.esp + 0x24u;  // 006D3B7C lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006D3B80 push 0xD786B4C
    Push(c, c.eax);  // 006D3B85 push eax
    W32(c.esp + 0x40u, 0x0u);  // 006D3B86 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x006D3B94);  // 006D3B8E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D3B94 add esp, 0x14
    W32(c.esi, c.eax);  // 006D3B97 mov [esi], eax
    CallAt(c, 0x0011E750, 0x006D3B9E);  // 006D3B99 call 0x0011E750
    c.esi = c.esi | 0xFFFFFFFFu;  // 006D3B9E or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 006D3BA1 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006D3BA4 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 006D3BA8 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x006D3BB1);  // 006D3BAC call 0x0011D640
    Push(c, 0x819B9Cu);  // 006D3BB1 push 0x819B9C
    c.ecx = c.esp + 0x14u;  // 006D3BB6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D3BBF);  // 006D3BBA call 0x0011EB50
    Push(c, 0x0u);  // 006D3BBF push 0x00
    Push(c, 0x0u);  // 006D3BC1 push 0x00
    Push(c, 0x0u);  // 006D3BC3 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006D3BC5 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006D3BC9 push 0xD786B4C
    Push(c, c.ecx);  // 006D3BCE push ecx
    W32(c.esp + 0x38u, 0x1u);  // 006D3BCF mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x006D3BDD);  // 006D3BD7 call [0x009221C4]
    c.ebp = c.eax;  // 006D3BDD mov ebp, eax
    c.esp = c.esp + 0x14u;  // 006D3BDF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D3BE2 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.ebp);  // 006D3BE6 mov [esp+0x18], ebp
    W32(c.esp + 0x24u, c.esi);  // 006D3BEA mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x006D3BF3);  // 006D3BEE call 0x0011D640
    c.edx = c.esp + 0x10u;  // 006D3BF3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006D3BF7 push edx
    c.ecx = c.esp + 0x1Cu;  // 006D3BF8 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119E50, 0x006D3C01);  // 006D3BFC call 0x00119E50
    Push(c, 0x0u);  // 006D3C01 push 0x00
    Push(c, 0x0u);  // 006D3C03 push 0x00
    Push(c, 0x0u);  // 006D3C05 push 0x00
    Push(c, 0xD786B4Cu);  // 006D3C07 push 0xD786B4C
    Push(c, c.eax);  // 006D3C0C push eax
    W32(c.esp + 0x38u, 0x2u);  // 006D3C0D mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x006D3C1B);  // 006D3C15 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D3C1B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D3C1E lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 006D3C22 mov [esp+0x18], eax
    W32(c.esp + 0x24u, c.esi);  // 006D3C26 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x006D3C2F);  // 006D3C2A call 0x0011D640
    Push(c, 0x819B8Cu);  // 006D3C2F push 0x819B8C
    c.ecx = c.esp + 0x14u;  // 006D3C34 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D3C3D);  // 006D3C38 call 0x0011EB50
    Push(c, 0x0u);  // 006D3C3D push 0x00
    Push(c, 0x0u);  // 006D3C3F push 0x00
    Push(c, 0x0u);  // 006D3C41 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006D3C43 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006D3C47 push 0xD786B4C
    Push(c, c.eax);  // 006D3C4C push eax
    W32(c.esp + 0x38u, 0x3u);  // 006D3C4D mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221C4u), 0x006D3C5B);  // 006D3C55 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D3C5B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D3C5E lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006D3C62 mov edi, eax
    W32(c.esp + 0x24u, c.esi);  // 006D3C64 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x006D3C6D);  // 006D3C68 call 0x0011D640
    Push(c, 0x819B7Cu);  // 006D3C6D push 0x819B7C
    c.ecx = c.esp + 0x14u;  // 006D3C72 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D3C7B);  // 006D3C76 call 0x0011EB50
    Push(c, 0x0u);  // 006D3C7B push 0x00
    Push(c, 0x0u);  // 006D3C7D push 0x00
    Push(c, 0x0u);  // 006D3C7F push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006D3C81 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006D3C85 push 0xD786B4C
    Push(c, c.ecx);  // 006D3C8A push ecx
    W32(c.esp + 0x38u, 0x4u);  // 006D3C8B mov dword ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221C4u), 0x006D3C99);  // 006D3C93 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D3C99 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D3C9C lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006D3CA0 mov ebx, eax
    W32(c.esp + 0x24u, c.esi);  // 006D3CA2 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x006D3CAB);  // 006D3CA6 call 0x0011D640
    Push(c, 0x83AA58u);  // 006D3CAB push 0x83AA58
    Push(c, c.ecx);  // 006D3CB0 push ecx
    c.eax = c.esp;  // 006D3CB1 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006D3CB3 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 006D3CB7 mov [eax], ebp
    CallAt(c, 0x0011E750, 0x006D3CBE);  // 006D3CB9 call 0x0011E750
    c.edx = R32(c.esp + 0x20u);  // 006D3CBE mov edx, [esp+0x20]
    Push(c, c.edx);  // 006D3CC2 push edx
    CallAt(c, R32(0x922540u), 0x006D3CC9);  // 006D3CC3 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 006D3CC9 add esp, 0x0C
    Push(c, 0x819B64u);  // 006D3CCC push 0x819B64
    c.ecx = c.esp + 0x14u;  // 006D3CD1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D3CDA);  // 006D3CD5 call 0x0011EB50
    Push(c, 0x0u);  // 006D3CDA push 0x00
    Push(c, 0x0u);  // 006D3CDC push 0x00
    Push(c, 0x0u);  // 006D3CDE push 0x00
    c.eax = c.esp + 0x1Cu;  // 006D3CE0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006D3CE4 push eax
    Push(c, c.edi);  // 006D3CE5 push edi
    W32(c.esp + 0x38u, 0x5u);  // 006D3CE6 mov dword ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221DCu), 0x006D3CF4);  // 006D3CEE call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006D3CF4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D3CF7 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 006D3CFB mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x006D3D04);  // 006D3CFF call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 006D3D04 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x924u);  // 006D3D0A mov eax, [ecx+0x924]
    Push(c, c.eax);  // 006D3D10 push eax
    CallAt(c, R32(0x9221ECu), 0x006D3D17);  // 006D3D11 call [0x009221EC]
    Push(c, 0x3F000000u);  // 006D3D17 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006D3D21);  // 006D3D1C call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 006D3D21 add esp, 0x08
    Push(c, 0x7F7ABCu);  // 006D3D24 push 0x7F7ABC
    c.ecx = c.esp + 0x18u;  // 006D3D29 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006D3D32);  // 006D3D2D call 0x0011EB50
    Push(c, 0x0u);  // 006D3D32 push 0x00
    Push(c, 0x0u);  // 006D3D34 push 0x00
    Push(c, 0x0u);  // 006D3D36 push 0x00
    c.edx = c.esp + 0x20u;  // 006D3D38 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006D3D3C push edx
    Push(c, c.ebx);  // 006D3D3D push ebx
    W32(c.esp + 0x38u, 0x6u);  // 006D3D3E mov dword ptr [esp+0x38], 0x06
    CallAt(c, R32(0x9221DCu), 0x006D3D4C);  // 006D3D46 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006D3D4C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006D3D4F lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 006D3D53 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x006D3D5C);  // 006D3D57 call 0x0011D640
    Push(c, 0x40A00000u);  // 006D3D5C push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006D3D66);  // 006D3D61 call 0x0011E4F0
    Push(c, c.edi);  // 006D3D66 push edi
    CallAt(c, R32(0x922540u), 0x006D3D6D);  // 006D3D67 call [0x00922540]
    Push(c, c.ebx);  // 006D3D6D push ebx
    CallAt(c, R32(0x922540u), 0x006D3D74);  // 006D3D6E call [0x00922540]
    c.ecx = R32(c.esp + 0x28u);  // 006D3D74 mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 006D3D78 add esp, 0x0C
    c.edi = Pop(c);  // 006D3D7B pop edi
    c.esi = Pop(c);  // 006D3D7C pop esi
    c.ebp = Pop(c);  // 006D3D7D pop ebp
    W32(c.fs_base, c.ecx);  // 006D3D7E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006D3D85 pop ebx
    c.esp = c.esp + 0x18u;  // 006D3D86 add esp, 0x18
    return Ret(c);  // 006D3D89 ret
}

// BroLvl_mons1_Event5TruckReturn_Wait_6DC130 (006DC130): the texts v_opeltruck_cover_mons, opel, event5_battle2_truck1, targetname, event5_battle2_returningTruckPath1, event5_battle2_returningTruckPath2, event5_battle2_truck2; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_WaitTill; the script interface's 0x9221C4, 0x9221D0, 0x922AF8, 0x922AF0, 0x9222FC, 0x92287C, 0x922880, 0x922570, 0x9221A4; an SEH frame
void BroLvl_mons1_Event5TruckReturn_Wait_6DC130(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DC130 push 0xFFFFFFFF
    Push(c, 0x35FFD2u);  // 006DC132 push 0x35FFD2
    c.eax = R32(c.fs_base);  // 006DC137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DC13D push eax
    W32(c.fs_base, c.esp);  // 006DC13E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 006DC145 sub esp, 0x48
    Push(c, c.ebx);  // 006DC148 push ebx
    Push(c, c.esi);  // 006DC149 push esi
    Push(c, c.edi);  // 006DC14A push edi
    Push(c, 0x81A5ACu);  // 006DC14B push 0x81A5AC
    c.ecx = c.esp + 0x24u;  // 006DC150 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006DC154 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006DC15C mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011EB50, 0x006DC169);  // 006DC164 call 0x0011EB50
    Push(c, 0x80E9E0u);  // 006DC169 push 0x80E9E0
    c.ecx = c.esp + 0x20u;  // 006DC16E lea ecx, [esp+0x20]
    W32(c.esp + 0x60u, 0x0u);  // 006DC172 mov dword ptr [esp+0x60], 0x00
    CallAt(c, 0x0011EB50, 0x006DC17F);  // 006DC17A call 0x0011EB50
    SetLow8(c.ebx, 0x1u);  // 006DC17F mov bl, 0x01
    Push(c, 0x81A570u);  // 006DC181 push 0x81A570
    c.ecx = c.esp + 0x14u;  // 006DC186 lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 006DC18A mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011EB50, 0x006DC193);  // 006DC18E call 0x0011EB50
    Push(c, 0x0u);  // 006DC193 push 0x00
    Push(c, 0x0u);  // 006DC195 push 0x00
    Push(c, 0x0u);  // 006DC197 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006DC199 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006DC19D push 0xD786B4C
    Push(c, c.eax);  // 006DC1A2 push eax
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 006DC1A3 mov byte ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9221C4u), 0x006DC1AE);  // 006DC1A8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006DC1AE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006DC1B1 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006DC1B5 mov edi, eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 006DC1B7 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x006DC1C0);  // 006DC1BB call 0x0011D640
    Push(c, 0x82DDA8u);  // 006DC1C0 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006DC1C5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006DC1CE);  // 006DC1C9 call 0x0011EB50
    Push(c, 0x81A600u);  // 006DC1CE push 0x81A600
    c.ecx = c.esp + 0x14u;  // 006DC1D3 lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 006DC1D7 mov byte ptr [esp+0x60], 0x03
    CallAt(c, 0x0011EB50, 0x006DC1E1);  // 006DC1DC call 0x0011EB50
    Push(c, 0x0u);  // 006DC1E1 push 0x00
    Push(c, 0x0u);  // 006DC1E3 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006DC1E5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006DC1E9 push ecx
    c.edx = c.esp + 0x1Cu;  // 006DC1EA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006DC1EE push edx
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 006DC1EF mov byte ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x9221D0u), 0x006DC1FA);  // 006DC1F4 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006DC1FA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006DC1FD lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 006DC201 mov [esp+0x18], eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 006DC205 mov byte ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011D640, 0x006DC20F);  // 006DC20A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006DC20F lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 006DC213 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x006DC21C);  // 006DC217 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006DC21C push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006DC221 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006DC22A);  // 006DC225 call 0x0011EB50
    Push(c, 0x81A5DCu);  // 006DC22A push 0x81A5DC
    c.ecx = c.esp + 0x18u;  // 006DC22F lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 006DC233 mov byte ptr [esp+0x60], 0x05
    CallAt(c, 0x0011EB50, 0x006DC23D);  // 006DC238 call 0x0011EB50
    Push(c, 0x0u);  // 006DC23D push 0x00
    Push(c, 0x0u);  // 006DC23F push 0x00
    c.eax = c.esp + 0x18u;  // 006DC241 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006DC245 push eax
    c.ecx = c.esp + 0x20u;  // 006DC246 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006DC24A push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x6u));  // 006DC24B mov byte ptr [esp+0x6C], 0x06
    CallAt(c, R32(0x9221D0u), 0x006DC256);  // 006DC250 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006DC256 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006DC259 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 006DC25D mov [esp+0x0C], eax
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 006DC261 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, 0x0011D640, 0x006DC26B);  // 006DC266 call 0x0011D640
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 006DC26B mov byte ptr [esp+0x5C], bl
    c.ecx = c.esp + 0x10u;  // 006DC26F lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x006DC278);  // 006DC273 call 0x0011D640
    Push(c, 0x81A5C4u);  // 006DC278 push 0x81A5C4
    c.ecx = c.esp + 0x18u;  // 006DC27D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006DC286);  // 006DC281 call 0x0011EB50
    c.edx = R32(c.esp + 0xCu);  // 006DC286 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 006DC28A push edx
    c.eax = c.esp + 0x40u;  // 006DC28B lea eax, [esp+0x40]
    Push(c, c.eax);  // 006DC28F push eax
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 006DC290 mov byte ptr [esp+0x64], 0x07
    CallAt(c, R32(0x922AF8u), 0x006DC29B);  // 006DC295 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 006DC29B mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 006DC29D mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DC2A1 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x14u);  // 006DC2A4 mov ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.edx);  // 006DC2A8 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 006DC2AC mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006DC2AF push ecx
    c.edx = c.esp + 0x54u;  // 006DC2B0 lea edx, [esp+0x54]
    Push(c, c.edx);  // 006DC2B4 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 006DC2B5 mov [esp+0x3C], eax
    CallAt(c, R32(0x922AF0u), 0x006DC2BF);  // 006DC2B9 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 006DC2BF mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 006DC2C1 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DC2C5 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 006DC2C8 mov ecx, [0x00921FDC]
    W32(c.esp + 0x44u, c.edx);  // 006DC2CE mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 006DC2D2 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 006DC2D5 mov [esp+0x48], eax
    c.eax = R32(c.ecx + 0xA54u);  // 006DC2D9 mov eax, [ecx+0xA54]
    Push(c, c.eax);  // 006DC2DF push eax
    c.edx = c.esp + 0x38u;  // 006DC2E0 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006DC2E4 push edx
    c.eax = c.esp + 0x48u;  // 006DC2E5 lea eax, [esp+0x48]
    Push(c, c.eax);  // 006DC2E9 push eax
    c.ecx = c.esp + 0x38u;  // 006DC2EA lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006DC2EE push ecx
    c.edx = c.esp + 0x34u;  // 006DC2EF lea edx, [esp+0x34]
    Push(c, c.edx);  // 006DC2F3 push edx
    c.eax = c.esp + 0x44u;  // 006DC2F4 lea eax, [esp+0x44]
    Push(c, c.eax);  // 006DC2F8 push eax
    CallAt(c, R32(0x9222FCu), 0x006DC2FF);  // 006DC2F9 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 006DC2FF add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 006DC302 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006DC306 mov esi, eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 006DC308 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x006DC311);  // 006DC30C call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006DC311 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006DC315 push ecx
    Push(c, c.edi);  // 006DC316 push edi
    CallAt(c, R32(0x92287Cu), 0x006DC31D);  // 006DC317 call [0x0092287C]
    c.edx = c.esp + 0x14u;  // 006DC31D lea edx, [esp+0x14]
    Push(c, c.edx);  // 006DC321 push edx
    Push(c, c.esi);  // 006DC322 push esi
    CallAt(c, R32(0x92287Cu), 0x006DC329);  // 006DC323 call [0x0092287C]
    Push(c, c.edi);  // 006DC329 push edi
    CallAt(c, R32(0x922880u), 0x006DC330);  // 006DC32A call [0x00922880]
    Push(c, 0x3FACCCCDu);  // 006DC330 push 0x3FACCCCD
    CallAt(c, 0x0011E4F0, 0x006DC33A);  // 006DC335 call 0x0011E4F0
    Push(c, c.esi);  // 006DC33A push esi
    CallAt(c, R32(0x922880u), 0x006DC341);  // 006DC33B call [0x00922880]
    c.esp = c.esp + 0x1Cu;  // 006DC341 add esp, 0x1C
    c.eax = 0x485DE552u;  // 006DC344 mov eax, 0x485DE552
    Push(c, c.eax);  // 006DC349 push eax
    Push(c, c.ecx);  // 006DC34A push ecx
    c.eax = c.esp;  // 006DC34B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006DC34D mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006DC351 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006DC358);  // 006DC353 call 0x0011E570
    Push(c, c.edi);  // 006DC358 push edi
    CallAt(c, R32(0x922570u), 0x006DC35F);  // 006DC359 call [0x00922570]
    Push(c, c.esi);  // 006DC35F push esi
    CallAt(c, R32(0x922570u), 0x006DC366);  // 006DC360 call [0x00922570]
    c.eax = R32(0x921FDCu);  // 006DC366 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 006DC36B add esp, 0x10
    if (c.eax != 0) {  // 006DC370 jz 0x006DC377
        c.eax = c.eax + 0x4u;  // 006DC372 add eax, 0x04
        goto loc_006DC379;  // 006DC375 jmp 0x006DC379
    }
    c.eax = 0u;  // 006DC377 xor eax, eax
loc_006DC379:
    c.eax = R32(c.eax);  // 006DC379 mov eax, [eax]
    Push(c, 0x2649DFBFu);  // 006DC37B push 0x2649DFBF
    Push(c, c.eax);  // 006DC380 push eax
    CallAt(c, R32(0x9221A4u), 0x006DC387);  // 006DC381 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006DC387 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006DC38A lea ecx, [esp+0x1C]
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 006DC38E mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x006DC398);  // 006DC393 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 006DC398 lea ecx, [esp+0x20]
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 006DC39C mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DC3A9);  // 006DC3A4 call 0x0011D640
    c.ecx = R32(c.esp + 0x54u);  // 006DC3A9 mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 006DC3AD pop edi
    c.esi = Pop(c);  // 006DC3AE pop esi
    W32(c.fs_base, c.ecx);  // 006DC3AF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006DC3B6 pop ebx
    c.esp = c.esp + 0x54u;  // 006DC3B7 add esp, 0x54
    return Ret(c);  // 006DC3BA ret
}

// BroLvl_mons1_WaitLoop_6DCC90 (006DCC90): the texts event5_mortarRun_checkPlayerAdvance, script_origin; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Mission_Call15C390Then16FA40; the script interface's 0x9223C4, 0x9221C4, 0x922530, 0x922238, 0x922B20, 0x9222F0, 0x922540, 0x9221A4; a loop; an SEH frame
void BroLvl_mons1_WaitLoop_6DCC90(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DCC90 push 0xFFFFFFFF
    Push(c, 0x36006Du);  // 006DCC92 push 0x36006D
    c.eax = R32(c.fs_base);  // 006DCC97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DCC9D push eax
    W32(c.fs_base, c.esp);  // 006DCC9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 006DCCA5 sub esp, 0x48
    LoadSS(c, 0, R32(0x83EB5Cu));  // 006DCCA8 movss xmm0, dword ptr [0x0083EB5C]
    Push(c, c.ebx);  // 006DCCB0 push ebx
    Push(c, c.ebp);  // 006DCCB1 push ebp
    Push(c, c.esi);  // 006DCCB2 push esi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006DCCB3 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EBC4u));  // 006DCCB9 movss xmm0, dword ptr [0x0083EBC4]
    Push(c, c.edi);  // 006DCCC1 push edi
    c.edi = R32(0x922EC0u);  // 006DCCC2 mov edi, [0x00922EC0]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006DCCC8 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x9223C4u), 0x006DCCD4);  // 006DCCCE call [0x009223C4]
    LoadSS(c, 0, R32(0x922EB8u));  // 006DCCD4 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x81A640u);  // 006DCCDC push 0x81A640
    c.ecx = c.esp + 0x14u;  // 006DCCE1 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.eax);  // 006DCCE5 mov [esp+0x24], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006DCCE9 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006DCCEF movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006DCCF5 movss [esp+0x34], xmm0
    CallAt(c, 0x0011EB50, 0x006DCD00);  // 006DCCFB call 0x0011EB50
    Push(c, 0x0u);  // 006DCD00 push 0x00
    Push(c, 0x0u);  // 006DCD02 push 0x00
    Push(c, 0x0u);  // 006DCD04 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006DCD06 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006DCD0A push 0xD786B4C
    Push(c, c.eax);  // 006DCD0F push eax
    W32(c.esp + 0x74u, 0x0u);  // 006DCD10 mov dword ptr [esp+0x74], 0x00
    CallAt(c, R32(0x9221C4u), 0x006DCD1E);  // 006DCD18 call [0x009221C4]
    c.esi = c.eax;  // 006DCD1E mov esi, eax
    c.esp = c.esp + 0x14u;  // 006DCD20 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006DCD23 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 006DCD27 mov [esp+0x24], esi
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 006DCD2B mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DCD38);  // 006DCD33 call 0x0011D640
    c.ecx = R32(0x921FFCu);  // 006DCD38 mov ecx, [0x00921FFC]
    Push(c, c.esi);  // 006DCD3E push esi
    Push(c, c.ecx);  // 006DCD3F push ecx
    CallAt(c, R32(0x922530u), 0x006DCD46);  // 006DCD40 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 006DCD46 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_006DCF0F;  // 006DCD4B jnz 0x006DCF0F
    c.ebx = R32(c.esp + 0x18u);  // 006DCD51 mov ebx, [esp+0x18]
    c.ebp = R32(c.esp + 0x1Cu);  // 006DCD55 mov ebp, [esp+0x1C]
    c.esp = c.esp;  // 006DCD59 lea esp, [esp]
loc_006DCD60:
    Push(c, 0x3E800000u);  // 006DCD60 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006DCD6A);  // 006DCD65 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DCD6A add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x006DCD73);  // 006DCD6D call [0x009223C4]
    c.ecx = R32(c.esp + 0x20u);  // 006DCD73 mov ecx, [esp+0x20]
    c.edx = c.eax;  // 006DCD77 mov edx, eax
    c.edx = c.edx - c.ecx;  // 006DCD79 sub edx, ecx
    c.ecx = 0u;  // 006DCD7B xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edx) > int32_t(0x1388u)) ? 1u : 0u);  // 006DCD83 setnle cl
    if (c.ecx == 0) goto loc_006DCEF7;  // 006DCD88 jz 0x006DCEF7
    if (c.edi != R32(0x922EC0u)) {  // 006DCD94 jz 0x006DCDAC
        c.eax = c.eax - c.edi;  // 006DCD96 sub eax, edi
        c.ecx = 0u;  // 006DCD98 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x1388u)) ? 1u : 0u);  // 006DCD9F setnle cl
        c.eax = c.ecx;  // 006DCDA2 mov eax, ecx
        if (c.eax == 0) goto loc_006DCEF7;  // 006DCDA6 jz 0x006DCEF7
    }
    CallAt(c, R32(0x9223C4u), 0x006DCDB2);  // 006DCDAC call [0x009223C4]
    Push(c, 0x43000000u);  // 006DCDB2 push 0x43000000
    Push(c, 0xC3000000u);  // 006DCDB7 push 0xC3000000
    c.edi = c.eax;  // 006DCDBC mov edi, eax
    CallAt(c, R32(0x922238u), 0x006DCDC4);  // 006DCDBE call [0x00922238]
    Push(c, 0x43000000u);  // 006DCDC4 push 0x43000000
    FstpF(c, c.esp + 0x24u);  // 006DCDC9 fstp [esp+0x24]
    Push(c, 0xC3000000u);  // 006DCDCD push 0xC3000000
    CallAt(c, R32(0x922238u), 0x006DCDD8);  // 006DCDD2 call [0x00922238]
    c.edx = R32(0x921FFCu);  // 006DCDD8 mov edx, [0x00921FFC]
    Push(c, c.edx);  // 006DCDDE push edx
    c.eax = c.esp + 0x60u;  // 006DCDDF lea eax, [esp+0x60]
    FstpF(c, c.esp + 0x30u);  // 006DCDE3 fstp [esp+0x30]
    Push(c, c.eax);  // 006DCDE7 push eax
    CallAt(c, R32(0x922B20u), 0x006DCDEE);  // 006DCDE8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DCDEE mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006DCDF0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006DCDF3 mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.ecx);  // 006DCDF6 mov [esp+0x4C], ecx
    x87_push(c, double(F(c.esp + 0x4Cu)));  // 006DCDFA fld [esp+0x4C]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006DCDFE fadd [esp+0x30]
    W32(c.esp + 0x50u, c.edx);  // 006DCE02 mov [esp+0x50], edx
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 006DCE06 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 006DCE0C addss xmm0, [esp+0x34]
    W32(c.esp + 0x54u, c.eax);  // 006DCE12 mov [esp+0x54], eax
    FstpF(c, c.esp + 0x58u);  // 006DCE16 fstp [esp+0x58]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 006DCE1A movss xmm1, dword ptr [esp+0x54]
    c.ecx = R32(c.esp + 0x58u);  // 006DCE20 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 006DCE24 add esp, 0x18
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006DCE27 movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 006DCE2D mov edx, [esp+0x44]
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 006DCE31 movss [esp+0x48], xmm1
    c.eax = R32(c.esp + 0x48u);  // 006DCE37 mov eax, [esp+0x48]
    W32(c.esp + 0x28u, c.ecx);  // 006DCE3B mov [esp+0x28], ecx
    Push(c, 0x83AB88u);  // 006DCE3F push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 006DCE44 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edx);  // 006DCE48 mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 006DCE4C mov [esp+0x34], eax
    CallAt(c, 0x0011EB50, 0x006DCE55);  // 006DCE50 call 0x0011EB50
    Push(c, 0x0u);  // 006DCE55 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 006DCE57 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006DCE5B push ecx
    c.edx = c.esp + 0x1Cu;  // 006DCE5C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006DCE60 push edx
    W32(c.esp + 0x6Cu, 0x1u);  // 006DCE61 mov dword ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x9222F0u), 0x006DCE6F);  // 006DCE69 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006DCE6F add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 006DCE72 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006DCE76 mov esi, eax
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 006DCE78 mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DCE85);  // 006DCE80 call 0x0011D640
    LoadSS(c, 0, R32(0x83EBF4u));  // 006DCE85 movss xmm0, dword ptr [0x0083EBF4]
    LoadSS(c, 1, R32(0x83EBA8u));  // 006DCE8D movss xmm1, dword ptr [0x0083EBA8]
    c.eax = 0xD4F7F8B4u;  // 006DCE95 mov eax, 0xD4F7F8B4
    Push(c, c.eax);  // 006DCE9A push eax
    Push(c, c.ecx);  // 006DCE9B push ecx
    c.eax = c.esp;  // 006DCE9C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006DCE9E mov [esp+0x24], esp
    W32(c.eax, c.xmm[0].u[0]);  // 006DCEA2 movss [eax], xmm0
    Push(c, c.ecx);  // 006DCEA6 push ecx
    c.eax = c.esp;  // 006DCEA7 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006DCEA9 mov [esp+0x28], esp
    W32(c.eax, c.xmm[1].u[0]);  // 006DCEAD movss [eax], xmm1
    LoadSS(c, 1, R32(0x83EB24u));  // 006DCEB1 movss xmm1, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 006DCEB9 push ecx
    c.eax = c.esp;  // 006DCEBA mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006DCEBC mov [esp+0x2C], esp
    Push(c, c.ebx);  // 006DCEC0 push ebx
    Push(c, c.ebp);  // 006DCEC1 push ebp
    W32(c.eax, c.xmm[1].u[0]);  // 006DCEC2 movss [eax], xmm1
    Push(c, c.ecx);  // 006DCEC6 push ecx
    c.eax = c.esp;  // 006DCEC7 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006DCEC9 mov [esp+0x38], esp
    Push(c, c.ecx);  // 006DCECD push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 006DCECE movss [eax], xmm0
    c.eax = c.esp;  // 006DCED2 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006DCED4 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 006DCED8 mov [eax], esi
    CallAt(c, 0x001705A0, 0x006DCEDF);  // 006DCEDA call 0x001705A0
    Push(c, 0x3DCCCCCDu);  // 006DCEDF push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006DCEE9);  // 006DCEE4 call 0x0011E4F0
    Push(c, c.esi);  // 006DCEE9 push esi
    CallAt(c, R32(0x922540u), 0x006DCEF0);  // 006DCEEA call [0x00922540]
    c.esi = R32(c.esp + 0x4Cu);  // 006DCEF0 mov esi, [esp+0x4C]
    c.esp = c.esp + 0x28u;  // 006DCEF4 add esp, 0x28
loc_006DCEF7:
    c.eax = R32(0x921FFCu);  // 006DCEF7 mov eax, [0x00921FFC]
    Push(c, c.esi);  // 006DCEFC push esi
    Push(c, c.eax);  // 006DCEFD push eax
    CallAt(c, R32(0x922530u), 0x006DCF04);  // 006DCEFE call [0x00922530]
    c.esp = c.esp + 0x8u;  // 006DCF04 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006DCD60;  // 006DCF09 jz 0x006DCD60
loc_006DCF0F:
    c.eax = R32(0x921FDCu);  // 006DCF0F mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006DCF16 jz 0x006DCF1D
        c.eax = c.eax + 0x4u;  // 006DCF18 add eax, 0x04
        goto loc_006DCF1F;  // 006DCF1B jmp 0x006DCF1F
    }
    c.eax = 0u;  // 006DCF1D xor eax, eax
loc_006DCF1F:
    c.ecx = R32(c.eax);  // 006DCF1F mov ecx, [eax]
    Push(c, 0xB8B0892u);  // 006DCF21 push 0xB8B0892
    Push(c, c.ecx);  // 006DCF26 push ecx
    CallAt(c, R32(0x9221A4u), 0x006DCF2D);  // 006DCF27 call [0x009221A4]
    c.ecx = R32(c.esp + 0x60u);  // 006DCF2D mov ecx, [esp+0x60]
    c.esp = c.esp + 0x8u;  // 006DCF31 add esp, 0x08
    c.edi = Pop(c);  // 006DCF34 pop edi
    c.esi = Pop(c);  // 006DCF35 pop esi
    c.ebp = Pop(c);  // 006DCF36 pop ebp
    W32(c.fs_base, c.ecx);  // 006DCF37 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006DCF3E pop ebx
    c.esp = c.esp + 0x54u;  // 006DCF3F add esp, 0x54
    return Ret(c);  // 006DCF42 ret
}

// BroLvl_mons1_EnemyAheadLines_Wait_6DD890 (006DD890): the texts SQD_HAW_ENE_01_EnemyAhead, BAN_HAW_Firethatriflepr, BAN_KEL_HAW_DidIgethim, SQD_SMI_ALC_06_Clear; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x92220C; an SEH frame
void BroLvl_mons1_EnemyAheadLines_Wait_6DD890(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DD890 push 0xFFFFFFFF
    Push(c, 0x360183u);  // 006DD892 push 0x360183
    c.eax = R32(c.fs_base);  // 006DD897 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DD89D push eax
    W32(c.fs_base, c.esp);  // 006DD89E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006DD8A5 sub esp, 0x08
    Push(c, c.esi);  // 006DD8A8 push esi
    Push(c, 0x40400000u);  // 006DD8A9 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006DD8B3);  // 006DD8AE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DD8B3 add esp, 0x04
    Push(c, 0x81A7D0u);  // 006DD8B6 push 0x81A7D0
    c.ecx = c.esp + 0x8u;  // 006DD8BB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DD8C4);  // 006DD8BF call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006DD8C4 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006DD8C9 mov eax, [eax+0xA78]
    Push(c, 0x0u);  // 006DD8CF push 0x00
    Push(c, 0xF7458E42u);  // 006DD8D1 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 006DD8D6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DD8DA push ecx
    Push(c, c.eax);  // 006DD8DB push eax
    W32(c.esp + 0x24u, 0x0u);  // 006DD8DC mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x006DD8EA);  // 006DD8E4 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006DD8EA or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006DD8ED add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006DD8F0 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006DD8F4 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006DD8FD);  // 006DD8F8 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DD8FD mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DD903 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DD908 push eax
    Push(c, c.ecx);  // 006DD909 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 006DD90A mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006DD910 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DD912 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006DD916 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DD91D);  // 006DD918 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006DD91D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006DD922 add esp, 0x08
    if (c.eax != 0) {  // 006DD927 jz 0x006DD92E
        c.ecx = c.eax + 0x4u;  // 006DD929 lea ecx, [eax+0x04]
        goto loc_006DD930;  // 006DD92C jmp 0x006DD930
    }
    c.ecx = 0u;  // 006DD92E xor ecx, ecx
loc_006DD930:
    c.edx = R32(c.ecx);  // 006DD930 mov edx, [ecx]
    c.eax = 0x508FEF47u;  // 006DD932 mov eax, 0x508FEF47
    Push(c, c.eax);  // 006DD937 push eax
    Push(c, c.ecx);  // 006DD938 push ecx
    c.eax = c.esp;  // 006DD939 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DD93B mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 006DD93F mov [eax], edx
    CallAt(c, 0x0011E570, 0x006DD946);  // 006DD941 call 0x0011E570
    Push(c, 0x40C00000u);  // 006DD946 push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x006DD950);  // 006DD94B call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006DD950 add esp, 0x0C
    Push(c, 0x808A80u);  // 006DD953 push 0x808A80
    c.ecx = c.esp + 0x8u;  // 006DD958 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DD961);  // 006DD95C call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006DD961 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006DD966 mov eax, [eax+0xA78]
    Push(c, 0x0u);  // 006DD96C push 0x00
    Push(c, 0xF7458E42u);  // 006DD96E push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 006DD973 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DD977 push ecx
    Push(c, c.eax);  // 006DD978 push eax
    W32(c.esp + 0x24u, 0x1u);  // 006DD979 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x006DD987);  // 006DD981 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DD987 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006DD98A lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006DD98E mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006DD997);  // 006DD992 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DD997 mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DD99D mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DD9A2 push eax
    Push(c, c.ecx);  // 006DD9A3 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 006DD9A4 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006DD9AA mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DD9AC mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006DD9B0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DD9B7);  // 006DD9B2 call 0x0011E570
    Push(c, 0x40200000u);  // 006DD9B7 push 0x40200000
    CallAt(c, 0x0011E4F0, 0x006DD9C1);  // 006DD9BC call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006DD9C1 add esp, 0x0C
    Push(c, 0x81A7B8u);  // 006DD9C4 push 0x81A7B8
    c.ecx = c.esp + 0x8u;  // 006DD9C9 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DD9D2);  // 006DD9CD call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DD9D2 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x858u);  // 006DD9D8 mov eax, [edx+0x858]
    Push(c, 0x0u);  // 006DD9DE push 0x00
    Push(c, 0xF7458E42u);  // 006DD9E0 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 006DD9E5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DD9E9 push ecx
    Push(c, c.eax);  // 006DD9EA push eax
    W32(c.esp + 0x24u, 0x2u);  // 006DD9EB mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x006DD9F9);  // 006DD9F3 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DD9F9 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006DD9FC lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006DDA00 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006DDA09);  // 006DDA04 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DDA09 mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DDA0F mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DDA14 push eax
    Push(c, c.ecx);  // 006DDA15 push ecx
    c.ecx = R32(c.edx + 0x858u);  // 006DDA16 mov ecx, [edx+0x858]
    c.eax = c.esp;  // 006DDA1C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DDA1E mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006DDA22 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DDA29);  // 006DDA24 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006DDA29 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006DDA2E add esp, 0x08
    if (c.eax != 0) {  // 006DDA33 jz 0x006DDA3A
        c.ecx = c.eax + 0x4u;  // 006DDA35 lea ecx, [eax+0x04]
        goto loc_006DDA3C;  // 006DDA38 jmp 0x006DDA3C
    }
    c.ecx = 0u;  // 006DDA3A xor ecx, ecx
loc_006DDA3C:
    c.edx = R32(c.ecx);  // 006DDA3C mov edx, [ecx]
    c.eax = 0xB03A5006u;  // 006DDA3E mov eax, 0xB03A5006
    Push(c, c.eax);  // 006DDA43 push eax
    Push(c, c.ecx);  // 006DDA44 push ecx
    c.eax = c.esp;  // 006DDA45 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DDA47 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 006DDA4B mov [eax], edx
    CallAt(c, 0x0011E570, 0x006DDA52);  // 006DDA4D call 0x0011E570
    Push(c, 0x40000000u);  // 006DDA52 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006DDA5C);  // 006DDA57 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006DDA5C add esp, 0x0C
    Push(c, 0x81A7A0u);  // 006DDA5F push 0x81A7A0
    c.ecx = c.esp + 0xCu;  // 006DDA64 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DDA6D);  // 006DDA68 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006DDA6D mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x938u);  // 006DDA72 mov eax, [eax+0x938]
    Push(c, 0x0u);  // 006DDA78 push 0x00
    Push(c, 0xF7458E42u);  // 006DDA7A push 0xF7458E42
    c.ecx = c.esp + 0x10u;  // 006DDA7F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006DDA83 push ecx
    Push(c, c.eax);  // 006DDA84 push eax
    W32(c.esp + 0x24u, 0x3u);  // 006DDA85 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x92220Cu), 0x006DDA93);  // 006DDA8D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DDA93 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006DDA96 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 006DDA9A mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006DDAA3);  // 006DDA9E call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DDAA3 mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DDAA9 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DDAAE push eax
    Push(c, c.ecx);  // 006DDAAF push ecx
    c.ecx = R32(c.edx + 0x938u);  // 006DDAB0 mov ecx, [edx+0x938]
    c.eax = c.esp;  // 006DDAB6 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DDAB8 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006DDABC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DDAC3);  // 006DDABE call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 006DDAC3 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 006DDAC7 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 006DDACA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DDAD1 pop esi
    c.esp = c.esp + 0x14u;  // 006DDAD2 add esp, 0x14
    return Ret(c);  // 006DDAD5 ret
}

// BroLvl_mons1_WaitTill_6E4CA0 (006E4CA0): the texts event5_mill_spot1; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitTill, ScrObj_GetString_A98, ScriptString_Equals, ScriptString_Release, ScrHandle_GetString2AA0, Scr_HashScriptString; the script interface's 0x922188, 0x922DF0, 0x922DF4, 0x922688, 0x9221C4, 0x922AB8, 0x922B20, 0x92226C, 0x92272C, 0x9221A4; an SEH frame
void BroLvl_mons1_WaitTill_6E4CA0(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 006E4CA0 push 0xFFFFFFFF
    Push(c, 0x360876u);  // 006E4CA2 push 0x360876
    c.eax = R32(c.fs_base);  // 006E4CA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E4CAD push eax
    W32(c.fs_base, c.esp);  // 006E4CAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 006E4CB5 sub esp, 0x34
    Push(c, c.ebx);  // 006E4CB8 push ebx
    Push(c, c.esi);  // 006E4CB9 push esi
    Push(c, c.edi);  // 006E4CBA push edi
    c.eax = R32(0x921FDCu);  // 006E4CBB mov eax, [0x00921FDC]
    ua = c.eax;
    W32(c.esp + 0x48u, 0x0u);  // 006E4CC2 mov dword ptr [esp+0x48], 0x00
    if (ua != 0) {  // 006E4CCA jz 0x006E4CD1
        c.eax = c.eax + 0x4u;  // 006E4CCC add eax, 0x04
        goto loc_006E4CD3;  // 006E4CCF jmp 0x006E4CD3
    }
    c.eax = 0u;  // 006E4CD1 xor eax, eax
loc_006E4CD3:
    c.eax = R32(c.eax);  // 006E4CD3 mov eax, [eax]
    Push(c, 0xD0F30B1u);  // 006E4CD5 push 0xD0F30B1
    Push(c, c.eax);  // 006E4CDA push eax
    CallAt(c, R32(0x922188u), 0x006E4CE1);  // 006E4CDB call [0x00922188]
    c.esi = R32(c.esp + 0x5Cu);  // 006E4CE1 mov esi, [esp+0x5C]
    Push(c, c.esi);  // 006E4CE5 push esi
    CallAt(c, R32(0x922DF0u), 0x006E4CEC);  // 006E4CE6 call [0x00922DF0]
    FstpF(c, c.esp + 0x18u);  // 006E4CEC fstp [esp+0x18]
    Push(c, c.esi);  // 006E4CF0 push esi
    CallAt(c, 0x0011DB20, 0x006E4CF6);  // 006E4CF1 call 0x0011DB20
    c.edi = c.eax;  // 006E4CF6 mov edi, eax
    c.esp = c.esp + 0x10u;  // 006E4CF8 add esp, 0x10
    if (c.edi == 0) {  // 006E4CFD jnz 0x006E4D04
        c.edi = 0x922E94u;  // 006E4CFF mov edi, 0x922E94
    }
    Push(c, 0x20D326C6u);  // 006E4D04 push 0x20D326C6
    c.ecx = c.edi;  // 006E4D09 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006E4D10);  // 006E4D0B call 0x0011DB70
    if (c.eax == 0) {  // 006E4D12 jnz 0x006E4D33
        LoadSS(c, 0, R32(0x922EACu));  // 006E4D14 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006E4D1C movss [esp+0x54], xmm0
        c.eax = R32(c.esp + 0x54u);  // 006E4D22 mov eax, [esp+0x54]
        Push(c, c.eax);  // 006E4D26 push eax
        Push(c, 0x20D326C6u);  // 006E4D27 push 0x20D326C6
        c.ecx = c.edi;  // 006E4D2C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006E4D33);  // 006E4D2E call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0xCu);  // 006E4D33 mov ecx, [esp+0x0C]
    Push(c, 0x40800000u);  // 006E4D37 push 0x40800000
    Push(c, c.esi);  // 006E4D3C push esi
    W32(c.eax, c.ecx);  // 006E4D3D mov [eax], ecx
    CallAt(c, R32(0x922DF4u), 0x006E4D45);  // 006E4D3F call [0x00922DF4]
    c.edx = c.esp + 0x60u;  // 006E4D45 lea edx, [esp+0x60]
    Push(c, c.edx);  // 006E4D49 push edx
    Push(c, c.esi);  // 006E4D4A push esi
    CallAt(c, R32(0x922688u), 0x006E4D51);  // 006E4D4B call [0x00922688]
    c.esp = c.esp + 0x10u;  // 006E4D51 add esp, 0x10
    c.eax = 0x32304Cu;  // 006E4D54 mov eax, 0x32304C
    Push(c, c.eax);  // 006E4D59 push eax
    Push(c, c.ecx);  // 006E4D5A push ecx
    c.eax = c.esp;  // 006E4D5B mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 006E4D5D mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 006E4D61 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006E4D68);  // 006E4D63 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006E4D68 add esp, 0x08
    c.eax = c.esp + 0x54u;  // 006E4D6B lea eax, [esp+0x54]
    Push(c, c.eax);  // 006E4D6F push eax
    c.ecx = c.esp + 0x5Cu;  // 006E4D70 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011CD30, 0x006E4D79);  // 006E4D74 call 0x0011CD30
    Push(c, 0x81AC24u);  // 006E4D79 push 0x81AC24
    Push(c, c.eax);  // 006E4D7E push eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 006E4D7F mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D7C0, 0x006E4D89);  // 006E4D84 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E4D89 add esp, 0x08
    c.ecx = c.esp + 0x54u;  // 006E4D8C lea ecx, [esp+0x54]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006E4D90 mov bl, al
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 006E4D92 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x006E4D9C);  // 006E4D97 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006E4E4A;  // 006E4D9E jz 0x006E4E4A
    c.ecx = c.esp + 0x54u;  // 006E4DA4 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 006E4DA8 push ecx
    c.ecx = c.esp + 0x5Cu;  // 006E4DA9 lea ecx, [esp+0x5C]
    CallAt(c, 0x00119A80, 0x006E4DB2);  // 006E4DAD call 0x00119A80
    Push(c, 0x0u);  // 006E4DB2 push 0x00
    Push(c, 0x0u);  // 006E4DB4 push 0x00
    Push(c, 0x0u);  // 006E4DB6 push 0x00
    Push(c, 0xD786B4Cu);  // 006E4DB8 push 0xD786B4C
    Push(c, c.eax);  // 006E4DBD push eax
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 006E4DBE mov byte ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006E4DC9);  // 006E4DC3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E4DC9 add esp, 0x14
    c.ecx = c.esp + 0x54u;  // 006E4DCC lea ecx, [esp+0x54]
    c.edi = c.eax;  // 006E4DD0 mov edi, eax
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 006E4DD2 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x006E4DDC);  // 006E4DD7 call 0x0011D640
    c.edx = R32(c.esp + 0x58u);  // 006E4DDC mov edx, [esp+0x58]
    Push(c, c.edx);  // 006E4DE0 push edx
    c.eax = c.esp + 0x2Cu;  // 006E4DE1 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006E4DE5 push eax
    CallAt(c, R32(0x922AB8u), 0x006E4DEC);  // 006E4DE6 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006E4DEC mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 006E4DEE mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E4DF2 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 006E4DF5 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 006E4DF9 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 006E4DFC lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 006E4E00 push esi
    Push(c, c.ecx);  // 006E4E01 push ecx
    W32(c.esp + 0x28u, c.eax);  // 006E4E02 mov [esp+0x28], eax
    CallAt(c, R32(0x922B20u), 0x006E4E0C);  // 006E4E06 call [0x00922B20]
    c.edx = R32(c.eax);  // 006E4E0C mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 006E4E0E mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006E4E12 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 006E4E15 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 006E4E19 mov edx, [eax+0x08]
    c.eax = c.esp + 0x20u;  // 006E4E1C lea eax, [esp+0x20]
    Push(c, c.eax);  // 006E4E20 push eax
    c.ecx = c.esp + 0x30u;  // 006E4E21 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006E4E25 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 006E4E26 mov [esp+0x3C], edx
    CallAt(c, R32(0x92226Cu), 0x006E4E30);  // 006E4E2A call [0x0092226C]
    x87_push(c, double(F(0x81AC20u)));  // 006E4E30 fld [0x0081AC20]
    c.esp = c.esp + 0x18u;  // 006E4E36 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006E4E39 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006E4E3B fstp st0
    if (!(da >= db)) goto loc_006E4E4A;  // 006E4E3D jb 0x006E4E4A
    Push(c, c.edi);  // 006E4E3F push edi
    Push(c, c.esi);  // 006E4E40 push esi
    CallAt(c, R32(0x92272Cu), 0x006E4E47);  // 006E4E41 call [0x0092272C]
    c.esp = c.esp + 0x8u;  // 006E4E47 add esp, 0x08
loc_006E4E4A:
    c.eax = R32(0x921FDCu);  // 006E4E4A mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA18u);  // 006E4E4F mov ecx, [eax+0xA18]
    if (c.ecx == R32(0x922EC0u)) goto loc_006E4EB1;  // 006E4E5B jz 0x006E4EB1
    c.ecx = c.ecx - 1u;  // 006E4E5D dec ecx
    W32(c.eax + 0xA18u, c.ecx);  // 006E4E5E mov [eax+0xA18], ecx
    c.edx = R32(0x921FDCu);  // 006E4E64 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA18u);  // 006E4E6A mov eax, [edx+0xA18]
    if (int32_t(c.eax) > 0) goto loc_006E4EB1;  // 006E4E72 jnle 0x006E4EB1
    c.eax = R32(c.esp + 0x5Cu);  // 006E4E74 mov eax, [esp+0x5C]
    if (c.eax != 0) {  // 006E4E7A jz 0x006E4E9E
        c.eax = c.esp + 0x5Cu;  // 006E4E7C lea eax, [esp+0x5C]
        Push(c, c.eax);  // 006E4E80 push eax
        c.ecx = c.esp + 0x58u;  // 006E4E81 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 006E4E85 push ecx
        CallAt(c, 0x0011D8B0, 0x006E4E8B);  // 006E4E86 call 0x0011D8B0
        c.eax = R32(c.eax);  // 006E4E8B mov eax, [eax]
        c.edx = R32(c.esp + 0x58u);  // 006E4E8D mov edx, [esp+0x58]
        Push(c, c.eax);  // 006E4E91 push eax
        Push(c, c.edx);  // 006E4E92 push edx
        CallAt(c, R32(0x9221A4u), 0x006E4E99);  // 006E4E93 call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 006E4E99 add esp, 0x10
        goto loc_006E4EB1;  // 006E4E9C jmp 0x006E4EB1
    }
    c.eax = R32(c.esp + 0x50u);  // 006E4E9E mov eax, [esp+0x50]
    Push(c, 0x455963C8u);  // 006E4EA2 push 0x455963C8
    Push(c, c.eax);  // 006E4EA7 push eax
    CallAt(c, R32(0x9221A4u), 0x006E4EAE);  // 006E4EA8 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006E4EAE add esp, 0x08
loc_006E4EB1:
    c.ecx = c.esp + 0x5Cu;  // 006E4EB1 lea ecx, [esp+0x5C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 006E4EB5 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E4EC2);  // 006E4EBD call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 006E4EC2 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 006E4EC6 pop edi
    c.esi = Pop(c);  // 006E4EC7 pop esi
    W32(c.fs_base, c.ecx);  // 006E4EC8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E4ECF pop ebx
    c.esp = c.esp + 0x40u;  // 006E4ED0 add esp, 0x40
    return Ret(c);  // 006E4ED3 ret
}

// BroLvl_mons1_WaitNotify_6E60F0 (006E60F0): the texts script_origin, movedone; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_WaitOnObject, BroLvl_mons1_LocationalTraceSurface, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x922794, 0x92249C, 0x9221A4, 0x92250C, 0x922540, 0x922684; an SEH frame
void BroLvl_mons1_WaitNotify_6E60F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E60F0 push 0xFFFFFFFF
    Push(c, 0x360992u);  // 006E60F2 push 0x360992
    c.eax = R32(c.fs_base);  // 006E60F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E60FD push eax
    W32(c.fs_base, c.esp);  // 006E60FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 006E6105 sub esp, 0x38
    c.eax = R32(c.esp + 0x64u);  // 006E6108 mov eax, [esp+0x64]
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 006E610C movss xmm1, dword ptr [esp+0x60]
    c.eax = c.eax + 1u;  // 006E6112 inc eax
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006E6113 cvtsi2ss xmm0, eax
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 006E6117 mulss xmm1, xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 006E611B movss [esp], xmm1
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 006E6120 movss xmm1, dword ptr [esp+0x5C]
    Push(c, c.esi);  // 006E6126 push esi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 006E6127 mulss xmm1, xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 006E612B movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 006E6131 movss xmm1, dword ptr [esp+0x5C]
    Push(c, c.edi);  // 006E6137 push edi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 006E6138 mulss xmm1, xmm0
    Push(c, 0x83AB88u);  // 006E613C push 0x83AB88
    c.ecx = c.esp + 0x70u;  // 006E6141 lea ecx, [esp+0x70]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 006E6145 movss [esp+0x14], xmm1
    CallAt(c, 0x0011EB50, 0x006E6150);  // 006E614B call 0x0011EB50
    c.edi = R32(c.esp + 0x50u);  // 006E6150 mov edi, [esp+0x50]
    c.eax = c.esp + 0x28u;  // 006E6154 lea eax, [esp+0x28]
    Push(c, c.edi);  // 006E6158 push edi
    Push(c, c.eax);  // 006E6159 push eax
    W32(c.esp + 0x50u, 0x0u);  // 006E615A mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x922B20u), 0x006E6168);  // 006E6162 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006E6168 mov ecx, [eax]
    W32(c.esp + 0x68u, c.ecx);  // 006E616A mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E616E mov edx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 006E6171 mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 006E6175 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006E6178 push 0x00
    c.ecx = c.esp + 0x6Cu;  // 006E617A lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 006E617E push ecx
    c.edx = c.esp + 0x7Cu;  // 006E617F lea edx, [esp+0x7C]
    Push(c, c.edx);  // 006E6183 push edx
    W32(c.esp + 0x7Cu, c.eax);  // 006E6184 mov [esp+0x7C], eax
    CallAt(c, R32(0x9222F0u), 0x006E618E);  // 006E6188 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006E618E add esp, 0x14
    c.ecx = c.esp + 0x6Cu;  // 006E6191 lea ecx, [esp+0x6C]
    c.esi = c.eax;  // 006E6195 mov esi, eax
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 006E6197 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E61A4);  // 006E619F call 0x0011D640
    Push(c, c.esi);  // 006E61A4 push esi
    Push(c, c.edi);  // 006E61A5 push edi
    CallAt(c, R32(0x9224FCu), 0x006E61AC);  // 006E61A6 call [0x009224FC]
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 006E61AC movss xmm0, dword ptr [esp+0x64]
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 006E61B2 movss xmm1, dword ptr [esp+0x60]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 006E61B8 movss xmm2, dword ptr [esp+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 006E61BE addss xmm0, [esp+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 006E61C4 addss xmm1, [esp+0x14]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x5Cu));  // 006E61CA addss xmm2, [esp+0x5C]
    Push(c, 0x0u);  // 006E61D0 push 0x00
    Push(c, 0x0u);  // 006E61D2 push 0x00
    Push(c, 0x3F000000u);  // 006E61D4 push 0x3F000000
    c.eax = c.esp + 0x74u;  // 006E61D9 lea eax, [esp+0x74]
    Push(c, c.eax);  // 006E61DD push eax
    Push(c, c.esi);  // 006E61DE push esi
    W32(c.esp + 0x7Cu, c.xmm[2].u[0]);  // 006E61DF movss [esp+0x7C], xmm2
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 006E61E5 movss [esp+0x80], xmm1
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 006E61EE movss [esp+0x84], xmm0
    CallAt(c, R32(0x922794u), 0x006E61FD);  // 006E61F7 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 006E61FD add esp, 0x1C
    Push(c, 0x83AC7Cu);  // 006E6200 push 0x83AC7C
    Push(c, c.ecx);  // 006E6205 push ecx
    c.eax = c.esp;  // 006E6206 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 006E6208 mov [esp+0x74], esp
    W32(c.eax, c.esi);  // 006E620C mov [eax], esi
    CallAt(c, 0x0011E750, 0x006E6213);  // 006E620E call 0x0011E750
    c.eax = R32(0x921FFCu);  // 006E6213 mov eax, [0x00921FFC]
    c.esp = c.esp + 0x8u;  // 006E6218 add esp, 0x08
    if (c.edi != c.eax) goto loc_006E6266;  // 006E621D jnz 0x006E6266
    Push(c, c.eax);  // 006E621F push eax
    c.ecx = c.esp + 0x64u;  // 006E6220 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 006E6224 push ecx
    CallAt(c, R32(0x922B20u), 0x006E622B);  // 006E6225 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006E622B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006E622D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006E6230 mov eax, [eax+0x08]
    Push(c, c.eax);  // 006E6233 push eax
    Push(c, c.edx);  // 006E6234 push edx
    Push(c, c.ecx);  // 006E6235 push ecx
    CallAt(c, R32(0x92249Cu), 0x006E623C);  // 006E6236 call [0x0092249C]
    Push(c, c.eax);  // 006E623C push eax
    CallAt(c, 0x0011E780, 0x006E6242);  // 006E623D call 0x0011E780
    c.eax = R32(0x921FDCu);  // 006E6242 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 006E6247 add esp, 0x18
    if (c.eax != 0) {  // 006E624C jz 0x006E6253
        c.eax = c.eax + 0x4u;  // 006E624E add eax, 0x04
        goto loc_006E6255;  // 006E6251 jmp 0x006E6255
    }
    c.eax = 0u;  // 006E6253 xor eax, eax
loc_006E6255:
    c.eax = R32(c.eax);  // 006E6255 mov eax, [eax]
    Push(c, 0x17E378D8u);  // 006E6257 push 0x17E378D8
    Push(c, c.eax);  // 006E625C push eax
    CallAt(c, R32(0x9221A4u), 0x006E6263);  // 006E625D call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006E6263 add esp, 0x08
loc_006E6266:
    c.edx = c.esp + 0x60u;  // 006E6266 lea edx, [esp+0x60]
    Push(c, c.esi);  // 006E626A push esi
    Push(c, c.edx);  // 006E626B push edx
    CallAt(c, R32(0x922B20u), 0x006E6272);  // 006E626C call [0x00922B20]
    c.edx = R32(c.eax);  // 006E6272 mov edx, [eax]
    Push(c, c.ecx);  // 006E6274 push ecx
    c.ecx = c.esp;  // 006E6275 mov ecx, esp
    W32(c.ecx, c.edx);  // 006E6277 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006E6279 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006E627C mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 006E627F mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 006E6282 mov [ecx+0x08], eax
    c.ecx = c.esp + 0x28u;  // 006E6285 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006E6289 push ecx
    CallAt(c, 0x006E16A0, 0x006E628F);  // 006E628A call 0x006E16A0
    Push(c, 0x0u);  // 006E628F push 0x00
    Push(c, 0x0u);  // 006E6291 push 0x00
    Push(c, 0x3F000000u);  // 006E6293 push 0x3F000000
    c.edx = c.esp + 0x38u;  // 006E6298 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006E629C push edx
    Push(c, c.esi);  // 006E629D push esi
    CallAt(c, R32(0x922794u), 0x006E62A4);  // 006E629E call [0x00922794]
    c.esp = c.esp + 0x24u;  // 006E62A4 add esp, 0x24
    Push(c, 0x83AC7Cu);  // 006E62A7 push 0x83AC7C
    Push(c, c.ecx);  // 006E62AC push ecx
    c.eax = c.esp;  // 006E62AD mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 006E62AF mov [esp+0x74], esp
    W32(c.eax, c.esi);  // 006E62B3 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006E62BA);  // 006E62B5 call 0x0011E750
    Push(c, c.edi);  // 006E62BA push edi
    CallAt(c, R32(0x92250Cu), 0x006E62C1);  // 006E62BB call [0x0092250C]
    Push(c, 0x3E800000u);  // 006E62C1 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006E62CB);  // 006E62C6 call 0x0011E4F0
    Push(c, c.esi);  // 006E62CB push esi
    CallAt(c, R32(0x922540u), 0x006E62D2);  // 006E62CC call [0x00922540]
    c.eax = c.esp + 0x48u;  // 006E62D2 lea eax, [esp+0x48]
    Push(c, c.edi);  // 006E62D6 push edi
    Push(c, c.eax);  // 006E62D7 push eax
    CallAt(c, R32(0x922B20u), 0x006E62DE);  // 006E62D8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006E62DE mov ecx, [eax]
    W32(c.esp + 0x70u, c.ecx);  // 006E62E0 mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E62E4 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x70u;  // 006E62E7 lea ecx, [esp+0x70]
    W32(c.esp + 0x74u, c.edx);  // 006E62EB mov [esp+0x74], edx
    c.eax = R32(c.eax + 0x8u);  // 006E62EF mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006E62F2 push ecx
    Push(c, c.edi);  // 006E62F3 push edi
    W32(c.esp + 0x80u, c.eax);  // 006E62F4 mov [esp+0x80], eax
    CallAt(c, R32(0x922684u), 0x006E6301);  // 006E62FB call [0x00922684]
    c.ecx = R32(c.esp + 0x64u);  // 006E6301 mov ecx, [esp+0x64]
    c.esp = c.esp + 0x24u;  // 006E6305 add esp, 0x24
    c.edi = Pop(c);  // 006E6308 pop edi
    W32(c.fs_base, c.ecx);  // 006E6309 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006E6310 pop esi
    c.esp = c.esp + 0x44u;  // 006E6311 add esp, 0x44
    return Ret(c);  // 006E6314 ret
}

// BroLvl_mons1_TruckDeath_RunOnLoop_6E92D0 (006E92D0): the texts v_opeltruck_cover_mons_d1, vehicle_explode, _dead; calls Scr_WaitTillOutputEnt_KASSPASS_52D8C0, ScriptString_FromText, ScriptString_Release, ScrField_CF1554D2_IsDefined_MONS1, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2B50, ScriptString_ConcatText, Scr_HashScriptString; the script interface's 0x922B90, 0x922548, 0x9221DC, 0x922B20, 0x922444, 0x922540, 0x9221A4; a loop; an SEH frame
void BroLvl_mons1_TruckDeath_RunOnLoop_6E92D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E92D0 push 0xFFFFFFFF
    Push(c, 0x360D68u);  // 006E92D2 push 0x360D68
    c.eax = R32(c.fs_base);  // 006E92D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E92DD push eax
    W32(c.fs_base, c.esp);  // 006E92DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 006E92E5 sub esp, 0x30
    LoadSS(c, 0, R32(0x922EACu));  // 006E92E8 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x921FDCu);  // 006E92F0 mov eax, [0x00921FDC]
    Push(c, c.esi);  // 006E92F5 push esi
    Push(c, c.edi);  // 006E92F6 push edi
    c.edi = R32(c.esp + 0x48u);  // 006E92F7 mov edi, [esp+0x48]
    Push(c, c.edi);  // 006E92FB push edi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006E92FC movss [esp+0x10], xmm0
    W8(c.eax + 0x9B4u, uint8_t(0x0u));  // 006E9302 mov byte ptr [eax+0x9B4], 0x00
    CallAt(c, R32(0x922B90u), 0x006E930F);  // 006E9309 call [0x00922B90]
    c.ecx = 0u;  // 006E930F xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 006E9311 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006E9316 setnle cl
    c.eax = c.ecx;  // 006E9319 mov eax, ecx
    if (c.eax == 0) goto loc_006E934F;  // 006E931D jz 0x006E934F
    c.esi = 0xCE270885u;  // 006E931F mov esi, 0xCE270885
loc_006E9324:
    c.edx = c.esp + 0xCu;  // 006E9324 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006E9328 push edx
    Push(c, c.esi);  // 006E9329 push esi
    Push(c, c.ecx);  // 006E932A push ecx
    c.eax = c.esp;  // 006E932B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006E932D mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 006E9331 mov [eax], edi
    CallAt(c, 0x0052D8C0, 0x006E9338);  // 006E9333 call 0x0052D8C0
    Push(c, c.edi);  // 006E9338 push edi
    CallAt(c, R32(0x922B90u), 0x006E933F);  // 006E9339 call [0x00922B90]
    c.ecx = 0u;  // 006E933F xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 006E9341 add esp, 0x10
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006E9346 setnle cl
    c.eax = c.ecx;  // 006E9349 mov eax, ecx
    if (c.eax != 0) goto loc_006E9324;  // 006E934D jnz 0x006E9324
loc_006E934F:
    Push(c, 0x80E9C4u);  // 006E934F push 0x80E9C4
    c.ecx = c.esp + 0x10u;  // 006E9354 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006E935D);  // 006E9358 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006E935D mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA54u);  // 006E9363 mov eax, [edx+0xA54]
    Push(c, c.eax);  // 006E9369 push eax
    c.eax = c.esp + 0x10u;  // 006E936A lea eax, [esp+0x10]
    Push(c, c.eax);  // 006E936E push eax
    Push(c, c.edi);  // 006E936F push edi
    W32(c.esp + 0x4Cu, 0x0u);  // 006E9370 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x922548u), 0x006E937E);  // 006E9378 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E937E add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 006E9381 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006E9385 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E9392);  // 006E938D call 0x0011D640
    Push(c, 0x7F4E40u);  // 006E9392 push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 006E9397 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006E93A0);  // 006E939B call 0x0011EB50
    Push(c, 0x0u);  // 006E93A0 push 0x00
    Push(c, 0x0u);  // 006E93A2 push 0x00
    Push(c, 0x0u);  // 006E93A4 push 0x00
    c.ecx = c.esp + 0x18u;  // 006E93A6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006E93AA push ecx
    Push(c, c.edi);  // 006E93AB push edi
    W32(c.esp + 0x54u, 0x1u);  // 006E93AC mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221DCu), 0x006E93BA);  // 006E93B4 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006E93BA add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006E93BD lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006E93C1 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E93CE);  // 006E93C9 call 0x0011D640
    c.edx = c.esp + 0x2Cu;  // 006E93CE lea edx, [esp+0x2C]
    Push(c, c.edi);  // 006E93D2 push edi
    Push(c, c.edx);  // 006E93D3 push edx
    CallAt(c, R32(0x922B20u), 0x006E93DA);  // 006E93D4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006E93DA mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 006E93DC mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E93E0 mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 006E93E3 push 0x44834000
    c.ecx = c.esp + 0x2Cu;  // 006E93E8 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006E93EC push ecx
    W32(c.esp + 0x34u, c.edx);  // 006E93ED mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 006E93F1 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 006E93F4 push 0x40400000
    Push(c, 0x3E800000u);  // 006E93F9 push 0x3E800000
    W32(c.esp + 0x40u, c.eax);  // 006E93FE mov [esp+0x40], eax
    CallAt(c, R32(0x922444u), 0x006E9408);  // 006E9402 call [0x00922444]
    c.esp = c.esp + 0x14u;  // 006E9408 add esp, 0x14
    c.eax = c.esp;  // 006E940B mov eax, esp
    c.esi = c.esp + 0xFu;  // 006E940D lea esi, [esp+0x0F]
    W32(c.esp + 0x20u, c.esp);  // 006E9411 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 006E9415 mov [eax], edi
    CallAt(c, 0x006DFC80, 0x006E941C);  // 006E9417 call 0x006DFC80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006E941C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006E941E add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 006E9423 jz 0x006E9462
        Push(c, c.edi);  // 006E9425 push edi
        CallAt(c, 0x0011DB20, 0x006E942B);  // 006E9426 call 0x0011DB20
        c.esi = c.eax;  // 006E942B mov esi, eax
        c.esp = c.esp + 0x4u;  // 006E942D add esp, 0x04
        if (c.esi == 0) {  // 006E9432 jnz 0x006E9439
            c.esi = 0x922E94u;  // 006E9434 mov esi, 0x922E94
        }
        Push(c, 0xCF1554D2u);  // 006E9439 push 0xCF1554D2
        c.ecx = c.esi;  // 006E943E mov ecx, esi
        CallAt(c, 0x0011DB70, 0x006E9445);  // 006E9440 call 0x0011DB70
        if (c.eax == 0) {  // 006E9447 jnz 0x006E9456
            Push(c, c.eax);  // 006E9449 push eax
            Push(c, 0xCF1554D2u);  // 006E944A push 0xCF1554D2
            c.ecx = c.esi;  // 006E944F mov ecx, esi
            CallAt(c, 0x0011EA10, 0x006E9456);  // 006E9451 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 006E9456 mov eax, [eax]
        Push(c, c.eax);  // 006E9458 push eax
        CallAt(c, R32(0x922540u), 0x006E945F);  // 006E9459 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006E945F add esp, 0x04
    }
    c.edx = c.esp + 0x14u;  // 006E9462 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006E9466 push edx
    c.ecx = c.esp + 0x4Cu;  // 006E9467 lea ecx, [esp+0x4C]
    CallAt(c, 0x00119EF0, 0x006E9470);  // 006E946B call 0x00119EF0
    Push(c, 0x81AF44u);  // 006E9470 push 0x81AF44
    Push(c, c.eax);  // 006E9475 push eax
    c.eax = c.esp + 0x18u;  // 006E9476 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006E947A push eax
    W32(c.esp + 0x4Cu, 0x2u);  // 006E947B mov dword ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011EEC0, 0x006E9488);  // 006E9483 call 0x0011EEC0
    Push(c, c.eax);  // 006E9488 push eax
    c.ecx = c.esp + 0x28u;  // 006E9489 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006E948D push ecx
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 006E948E mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D8B0, 0x006E9498);  // 006E9493 call 0x0011D8B0
    c.esp = c.esp + 0x14u;  // 006E9498 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006E949B lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006E949F mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D640, 0x006E94A9);  // 006E94A4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006E94A9 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006E94AD mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E94BA);  // 006E94B5 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006E94BA mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006E94C1 jz 0x006E94C8
        c.eax = c.eax + 0x4u;  // 006E94C3 add eax, 0x04
        goto loc_006E94CA;  // 006E94C6 jmp 0x006E94CA
    }
    c.eax = 0u;  // 006E94C8 xor eax, eax
loc_006E94CA:
    c.edx = R32(c.esp + 0x18u);  // 006E94CA mov edx, [esp+0x18]
    c.eax = R32(c.eax);  // 006E94CE mov eax, [eax]
    Push(c, c.edx);  // 006E94D0 push edx
    Push(c, c.eax);  // 006E94D1 push eax
    CallAt(c, R32(0x9221A4u), 0x006E94D8);  // 006E94D2 call [0x009221A4]
    c.ecx = R32(0x921FDCu);  // 006E94D8 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006E94DE add esp, 0x08
    W8(c.ecx + 0x9B4u, uint8_t(0x1u));  // 006E94E1 mov byte ptr [ecx+0x9B4], 0x01
    c.ecx = R32(c.esp + 0x38u);  // 006E94E8 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006E94EC pop edi
    W32(c.fs_base, c.ecx);  // 006E94ED mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006E94F4 pop esi
    c.esp = c.esp + 0x3Cu;  // 006E94F5 add esp, 0x3C
    return Ret(c);  // 006E94F8 ret
}

// BroLvl_mons1_WaitTill_6F74B0 (006F74B0): a piece of FUN_006f73a0 (+0x110); the texts MON_E02LAC_HAW_Stayalerta, MON_E03L04_CAS_ICanBarely, MON_E03L05_HAW_SlowItDown; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize; the script interface's 0x922928, 0x92216C, 0x92220C; an SEH frame
void BroLvl_mons1_WaitTill_6F74B0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006F74B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006F74B6 push 0xFFFFFFFF
    Push(c, 0x361BCDu);  // 006F74B8 push 0x361BCD
    Push(c, c.eax);  // 006F74BD push eax
    c.eax = R32(0x921FDCu);  // 006F74BE mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006F74C3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006F74CA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 006F74CF push esi
    if (ua != 0) {  // 006F74D0 jz 0x006F74D7
        c.eax = c.eax + 0x4u;  // 006F74D2 add eax, 0x04
        goto loc_006F74D9;  // 006F74D5 jmp 0x006F74D9
    }
    c.eax = 0u;  // 006F74D7 xor eax, eax
loc_006F74D9:
    c.esi = R32(c.eax);  // 006F74D9 mov esi, [eax]
    Push(c, 0xCu);  // 006F74DB push 0x0C
    CallAt(c, R32(0x922928u), 0x006F74E3);  // 006F74DD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006F74E3 add esp, 0x04
    if (c.eax != 0) {  // 006F74E8 jz 0x006F74FC
        W32(c.eax, 0x7F5BA0u);  // 006F74EA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D34E0u);  // 006F74F0 mov dword ptr [eax+0x04], 0x6D34E0
        W32(c.eax + 0x8u, c.esi);  // 006F74F7 mov [eax+0x08], esi
        goto loc_006F74FE;  // 006F74FA jmp 0x006F74FE
    }
    c.eax = 0u;  // 006F74FC xor eax, eax
loc_006F74FE:
    Push(c, 0x0u);  // 006F74FE push 0x00
    Push(c, c.eax);  // 006F7500 push eax
    Push(c, c.esi);  // 006F7501 push esi
    Push(c, 0x0u);  // 006F7502 push 0x00
    Push(c, 0x0u);  // 006F7504 push 0x00
    Push(c, 0x0u);  // 006F7506 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F750E);  // 006F7508 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006F750E add esp, 0x18
    Push(c, 0x81B708u);  // 006F7511 push 0x81B708
    c.ecx = c.esp + 0x8u;  // 006F7516 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006F751F);  // 006F751A call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F751F mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006F7524 mov eax, [eax+0xA78]
    Push(c, 0x0u);  // 006F752A push 0x00
    Push(c, 0xF7458E42u);  // 006F752C push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 006F7531 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006F7535 push ecx
    Push(c, c.eax);  // 006F7536 push eax
    W32(c.esp + 0x24u, 0x0u);  // 006F7537 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x006F7545);  // 006F753F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006F7545 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006F7548 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006F754C mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F7559);  // 006F7554 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006F7559 mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006F755F mov eax, 0xF7458E42
    Push(c, c.eax);  // 006F7564 push eax
    Push(c, c.ecx);  // 006F7565 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 006F7566 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006F756C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006F756E mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006F7572 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006F7579);  // 006F7574 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006F7579 add esp, 0x08
    Push(c, 0x81B6ECu);  // 006F757C push 0x81B6EC
    c.ecx = c.esp + 0x8u;  // 006F7581 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006F758A);  // 006F7585 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006F758A mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9CCu);  // 006F7590 mov eax, [edx+0x9CC]
    Push(c, c.eax);  // 006F7596 push eax
    W32(c.esp + 0x18u, 0x1u);  // 006F7597 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011DB20, 0x006F75A4);  // 006F759F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F75A4 add esp, 0x04
    if (c.eax == 0) {  // 006F75A9 jnz 0x006F75B0
        c.eax = 0x922E94u;  // 006F75AB mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F75B0 push 0x2D315AF3
    c.ecx = c.eax;  // 006F75B5 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F75BC);  // 006F75B7 call 0x0045CD50
    c.esi = c.eax;  // 006F75BC mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006F75BE mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 006F75C3 jnbe 0x006F75D0
        Push(c, 0x4u);  // 006F75C5 push 0x04
        Push(c, 0x1u);  // 006F75C7 push 0x01
        c.ecx = c.esi;  // 006F75C9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F75D0);  // 006F75CB call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006F75D0 mov esi, [esi]
    c.eax = R32(c.esi);  // 006F75D2 mov eax, [esi]
    Push(c, 0x0u);  // 006F75D4 push 0x00
    Push(c, 0xF7458E42u);  // 006F75D6 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 006F75DB lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006F75DF push ecx
    Push(c, c.eax);  // 006F75E0 push eax
    CallAt(c, R32(0x92220Cu), 0x006F75E7);  // 006F75E1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006F75E7 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006F75EA lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006F75EE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F75FB);  // 006F75F6 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006F75FB mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006F7601 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006F7606 push eax
    c.eax = R32(c.edx + 0x9CCu);  // 006F7607 mov eax, [edx+0x9CC]
    Push(c, c.eax);  // 006F760D push eax
    CallAt(c, 0x0011DB20, 0x006F7613);  // 006F760E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7613 add esp, 0x04
    if (c.eax == 0) {  // 006F7618 jnz 0x006F761F
        c.eax = 0x922E94u;  // 006F761A mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F761F push 0x2D315AF3
    c.ecx = c.eax;  // 006F7624 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F762B);  // 006F7626 call 0x0045CD50
    c.esi = c.eax;  // 006F762B mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006F762D mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 006F7632 jnbe 0x006F763F
        Push(c, 0x4u);  // 006F7634 push 0x04
        Push(c, 0x1u);  // 006F7636 push 0x01
        c.ecx = c.esi;  // 006F7638 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F763F);  // 006F763A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006F763F mov esi, [esi]
    Push(c, c.ecx);  // 006F7641 push ecx
    c.ecx = R32(c.esi);  // 006F7642 mov ecx, [esi]
    c.eax = c.esp;  // 006F7644 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006F7646 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006F764A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006F7651);  // 006F764C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006F7651 add esp, 0x08
    Push(c, 0x81B6D0u);  // 006F7654 push 0x81B6D0
    c.ecx = c.esp + 0xCu;  // 006F7659 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F7662);  // 006F765D call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006F7662 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 006F7668 mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 006F766E push 0x00
    Push(c, 0xF7458E42u);  // 006F7670 push 0xF7458E42
    c.ecx = c.esp + 0x10u;  // 006F7675 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006F7679 push ecx
    Push(c, c.eax);  // 006F767A push eax
    W32(c.esp + 0x24u, 0x2u);  // 006F767B mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x006F7689);  // 006F7683 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006F7689 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006F768C lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006F7690 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F769D);  // 006F7698 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006F769D mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006F76A3 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006F76A8 push eax
    Push(c, c.ecx);  // 006F76A9 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 006F76AA mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006F76B0 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006F76B2 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006F76B6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006F76BD);  // 006F76B8 call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 006F76BD mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 006F76C1 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 006F76C4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006F76CB pop esi
    c.esp = c.esp + 0x14u;  // 006F76CC add esp, 0x14
    return Ret(c);  // 006F76CF ret
}

// BroLvl_mons1_KickOpenDoor_2_WaitLoop_6FA2B0 (006FA2B0): a piece of BroLvl_mons1_KickOpenDoor_2 (+0x350); the texts BG_Mons_1_Briefing, play_music_BG_Mons_2_DriveMX; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_AddThreadImport, Scr_StartThread_ent_b_PROLOGUE; the script interface's 0x922308, 0x92230C, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_mons1_KickOpenDoor_2_WaitLoop_6FA2B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006FA2B0 mov eax, fs:[0x00000000]
    c.edx = R32(0x922EC0u);  // 006FA2B6 mov edx, [0x00922EC0]
    Push(c, 0xFFFFFFFFu);  // 006FA2BC push 0xFFFFFFFF
    Push(c, 0x361DFBu);  // 006FA2BE push 0x361DFB
    Push(c, c.eax);  // 006FA2C3 push eax
    c.eax = R32(0x921FDCu);  // 006FA2C4 mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006FA2C9 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x860u);  // 006FA2D0 mov ecx, [eax+0x860]
    c.esp = c.esp - 0x8u;  // 006FA2D6 sub esp, 0x08
    ua = c.ecx; ub = c.edx;
    Push(c, c.esi);  // 006FA2DB push esi
    if (ua != ub) goto loc_006FA47E;  // 006FA2DC jnz 0x006FA47E
    c.esi = R32(c.esp + 0x20u);  // 006FA2E2 mov esi, [esp+0x20]
    W32(c.eax + 0x860u, 0x1u);  // 006FA2E6 mov dword ptr [eax+0x860], 0x01
    if (c.esi == R32(0x922EC0u)) {  // 006FA2F6 jnz 0x006FA2FA
        c.esi = 0u;  // 006FA2F8 xor esi, esi
    }
    Push(c, 0x3F800000u);  // 006FA2FA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006FA304);  // 006FA2FF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006FA304 add esp, 0x04
    if (c.esi != 0) goto loc_006FA3C3;  // 006FA309 jnz 0x006FA3C3
    Push(c, 0x81BB84u);  // 006FA30F push 0x81BB84
    c.ecx = c.esp + 0xCu;  // 006FA314 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006FA31D);  // 006FA318 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 006FA31D lea eax, [esp+0x08]
    Push(c, c.eax);  // 006FA321 push eax
    W32(c.esp + 0x18u, c.esi);  // 006FA322 mov [esp+0x18], esi
    CallAt(c, R32(0x922308u), 0x006FA32C);  // 006FA326 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 006FA32C add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 006FA32F lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006FA333 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006FA340);  // 006FA33B call 0x0011D640
    Push(c, 0x81BB64u);  // 006FA340 push 0x81BB64
    Push(c, c.ecx);  // 006FA345 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 006FA346 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 006FA34A mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006FA34C mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006FA350 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006FA357);  // 006FA352 call 0x0011E750
    Push(c, c.esi);  // 006FA357 push esi
    CallAt(c, R32(0x92230Cu), 0x006FA35E);  // 006FA358 call [0x0092230C]
    Push(c, 0x3DCCCCCDu);  // 006FA35E push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006FA368);  // 006FA363 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006FA368 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 006FA36D add esp, 0x10
    if (c.eax != 0) {  // 006FA372 jz 0x006FA379
        c.eax = c.eax + 0x4u;  // 006FA374 add eax, 0x04
        goto loc_006FA37B;  // 006FA377 jmp 0x006FA37B
    }
    c.eax = 0u;  // 006FA379 xor eax, eax
loc_006FA37B:
    c.esi = R32(c.eax);  // 006FA37B mov esi, [eax]
    Push(c, 0xCu);  // 006FA37D push 0x0C
    CallAt(c, R32(0x922928u), 0x006FA385);  // 006FA37F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006FA385 add esp, 0x04
    if (c.eax != 0) {  // 006FA38A jz 0x006FA39E
        W32(c.eax, 0x7F5BA0u);  // 006FA38C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F34E0u);  // 006FA392 mov dword ptr [eax+0x04], 0x6F34E0
        W32(c.eax + 0x8u, c.esi);  // 006FA399 mov [eax+0x08], esi
        goto loc_006FA3A0;  // 006FA39C jmp 0x006FA3A0
    }
    c.eax = 0u;  // 006FA39E xor eax, eax
loc_006FA3A0:
    Push(c, 0x0u);  // 006FA3A0 push 0x00
    Push(c, c.eax);  // 006FA3A2 push eax
    Push(c, c.esi);  // 006FA3A3 push esi
    Push(c, 0x0u);  // 006FA3A4 push 0x00
    Push(c, 0x0u);  // 006FA3A6 push 0x00
    Push(c, 0x0u);  // 006FA3A8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FA3B0);  // 006FA3AA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006FA3B0 add esp, 0x18
    c.ecx = R32(c.esp + 0xCu);  // 006FA3B3 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006FA3B7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006FA3BE pop esi
    c.esp = c.esp + 0x14u;  // 006FA3BF add esp, 0x14
    return Ret(c);  // 006FA3C2 ret
loc_006FA3C3:
    if (c.esi != 0x1u) goto loc_006FA408;  // 006FA3C6 jnz 0x006FA408
    c.eax = R32(0x921FDCu);  // 006FA3C8 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006FA3CF jz 0x006FA3D6
        c.eax = c.eax + 0x4u;  // 006FA3D1 add eax, 0x04
        goto loc_006FA3D8;  // 006FA3D4 jmp 0x006FA3D8
    }
    c.eax = 0u;  // 006FA3D6 xor eax, eax
loc_006FA3D8:
    c.edx = R32(c.eax);  // 006FA3D8 mov edx, [eax]
    Push(c, c.ecx);  // 006FA3DA push ecx
    c.ecx = c.esp;  // 006FA3DB mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006FA3DD mov [esp+0x0C], esp
    W32(c.ecx, c.edx);  // 006FA3E1 mov [ecx], edx
    Push(c, 0x6F34E0u);  // 006FA3E3 push 0x6F34E0
loc_006FA3E8:
    Push(c, 0x0u);  // 006FA3E8 push 0x00
    Push(c, 0x0u);  // 006FA3EA push 0x00
    Push(c, 0x0u);  // 006FA3EC push 0x00
    Push(c, 0x0u);  // 006FA3EE push 0x00
    CallAt(c, 0x0011A910, 0x006FA3F5);  // 006FA3F0 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006FA3F5 add esp, 0x18
    c.ecx = R32(c.esp + 0xCu);  // 006FA3F8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006FA3FC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006FA403 pop esi
    c.esp = c.esp + 0x14u;  // 006FA404 add esp, 0x14
    return Ret(c);  // 006FA407 ret
loc_006FA408:
    if (c.esi == 0x2u) {  // 006FA40B jnz 0x006FA43F
        c.eax = R32(0x921FDCu);  // 006FA40D mov eax, [0x00921FDC]
        if (c.eax != 0) {  // 006FA414 jz 0x006FA42B
            Push(c, c.ecx);  // 006FA416 push ecx
            c.eax = c.eax + 0x4u;  // 006FA417 add eax, 0x04
            c.eax = R32(c.eax);  // 006FA41A mov eax, [eax]
            c.ecx = c.esp;  // 006FA41C mov ecx, esp
            W32(c.esp + 0xCu, c.esp);  // 006FA41E mov [esp+0x0C], esp
            W32(c.ecx, c.eax);  // 006FA422 mov [ecx], eax
            Push(c, 0x6EF130u);  // 006FA424 push 0x6EF130
            goto loc_006FA3E8;  // 006FA429 jmp 0x006FA3E8
        }
        Push(c, c.ecx);  // 006FA42B push ecx
        c.eax = 0u;  // 006FA42C xor eax, eax
        c.eax = R32(c.eax);  // 006FA42E mov eax, [eax]
        c.ecx = c.esp;  // 006FA430 mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 006FA432 mov [esp+0x0C], esp
        W32(c.ecx, c.eax);  // 006FA436 mov [ecx], eax
        Push(c, 0x6EF130u);  // 006FA438 push 0x6EF130
        goto loc_006FA3E8;  // 006FA43D jmp 0x006FA3E8
    }
    if (c.esi != 0x3u) goto loc_006FA47E;  // 006FA442 jnz 0x006FA47E
    c.eax = R32(0x921FDCu);  // 006FA444 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006FA44B jz 0x006FA452
        c.ecx = c.eax + 0x4u;  // 006FA44D lea ecx, [eax+0x04]
        goto loc_006FA454;  // 006FA450 jmp 0x006FA454
    }
    c.ecx = 0u;  // 006FA452 xor ecx, ecx
loc_006FA454:
    c.edx = c.esp + 0x7u;  // 006FA454 lea edx, [esp+0x07]
    Push(c, c.edx);  // 006FA458 push edx
    Push(c, c.ecx);  // 006FA459 push ecx
    c.ecx = R32(c.ecx);  // 006FA45A mov ecx, [ecx]
    c.eax = c.esp;  // 006FA45C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006FA45E mov [esp+0x10], esp
    Push(c, 0x6DAC00u);  // 006FA462 push 0x6DAC00
    Push(c, 0x0u);  // 006FA467 push 0x00
    Push(c, 0x0u);  // 006FA469 push 0x00
    Push(c, 0x0u);  // 006FA46B push 0x00
    Push(c, 0x0u);  // 006FA46D push 0x00
    W8(c.esp + 0x23u, uint8_t(0x1u));  // 006FA46F mov byte ptr [esp+0x23], 0x01
    W32(c.eax, c.ecx);  // 006FA474 mov [eax], ecx
    CallAt(c, 0x0045B810, 0x006FA47B);  // 006FA476 call 0x0045B810
    c.esp = c.esp + 0x1Cu;  // 006FA47B add esp, 0x1C
loc_006FA47E:
    c.ecx = R32(c.esp + 0xCu);  // 006FA47E mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006FA482 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006FA489 pop esi
    c.esp = c.esp + 0x14u;  // 006FA48A add esp, 0x14
    return Ret(c);  // 006FA48D ret
}

// BroLvl_mons1_Event4MortarWall2_WaitTill_6FAFE0 (006FAFE0): the texts artillery_dirt, event4_mortarwall2; calls StringMap_Index_PROLOGUE_461120, HashMap_Index_PROLOGUE_14, ScriptString_SetText, ScriptString_FromText, ScriptString_Release, Scr_StartThread_ent_ent_hash_i_i_i_f_f_PROLOGUE, Scr_WaitTill; the script interface's 0x9221C4, 0x922214, 0x922928, 0x92216C, 0x9221A4; an SEH frame
void BroLvl_mons1_Event4MortarWall2_WaitTill_6FAFE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006FAFE0 push 0xFFFFFFFF
    Push(c, 0x361E8Fu);  // 006FAFE2 push 0x361E8F
    c.eax = R32(c.fs_base);  // 006FAFE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FAFED push eax
    W32(c.fs_base, c.esp);  // 006FAFEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 006FAFF5 sub esp, 0x20
    c.ecx = R32(0x921FDCu);  // 006FAFF8 mov ecx, [0x00921FDC]
    Push(c, c.esi);  // 006FAFFE push esi
    Push(c, c.edi);  // 006FAFFF push edi
    c.eax = c.esp + 0x8u;  // 006FB000 lea eax, [esp+0x08]
    c.esi = 0xD4F7F8B4u;  // 006FB004 mov esi, 0xD4F7F8B4
    Push(c, c.eax);  // 006FB009 push eax
    c.ecx = c.ecx + 0x488u;  // 006FB00A add ecx, 0x488
    W32(c.esp + 0xCu, c.esi);  // 006FB010 mov [esp+0x0C], esi
    CallAt(c, 0x00461120, 0x006FB019);  // 006FB014 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 006FB01C jnz 0x006FB0A8
        c.ecx = c.esp + 0x8u;  // 006FB022 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 006FB026 push ecx
        c.ecx = R32(0x921FDCu);  // 006FB027 mov ecx, [0x00921FDC]
        c.ecx = c.ecx + 0x2E8u;  // 006FB02D add ecx, 0x2E8
        W32(c.esp + 0xCu, c.esi);  // 006FB033 mov [esp+0x0C], esi
        CallAt(c, 0x00460F80, 0x006FB03C);  // 006FB037 call 0x00460F80
        W32(c.eax, 0x3u);  // 006FB03C mov dword ptr [eax], 0x03
        c.ecx = R32(0x921FDCu);  // 006FB042 mov ecx, [0x00921FDC]
        c.edx = c.esp + 0x8u;  // 006FB048 lea edx, [esp+0x08]
        Push(c, c.edx);  // 006FB04C push edx
        c.ecx = c.ecx + 0x208u;  // 006FB04D add ecx, 0x208
        W32(c.esp + 0xCu, c.esi);  // 006FB053 mov [esp+0x0C], esi
        CallAt(c, 0x00460F80, 0x006FB05C);  // 006FB057 call 0x00460F80
        W32(c.eax, 0x5u);  // 006FB05C mov dword ptr [eax], 0x05
        c.ecx = R32(0x921FDCu);  // 006FB062 mov ecx, [0x00921FDC]
        c.eax = c.esp + 0x8u;  // 006FB068 lea eax, [esp+0x08]
        Push(c, c.eax);  // 006FB06C push eax
        c.ecx = c.ecx + 0x71Cu;  // 006FB06D add ecx, 0x71C
        W32(c.esp + 0xCu, c.esi);  // 006FB073 mov [esp+0x0C], esi
        CallAt(c, 0x00460F80, 0x006FB07C);  // 006FB077 call 0x00460F80
        Push(c, 0x7F7C7Cu);  // 006FB07C push 0x7F7C7C
        c.ecx = c.esp + 0xCu;  // 006FB081 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 006FB085 push ecx
        W32(c.eax, 0x0u);  // 006FB086 mov dword ptr [eax], 0x00
        c.ecx = R32(0x921FDCu);  // 006FB08C mov ecx, [0x00921FDC]
        c.ecx = c.ecx + 0x488u;  // 006FB092 add ecx, 0x488
        W32(c.esp + 0x10u, c.esi);  // 006FB098 mov [esp+0x10], esi
        CallAt(c, 0x00461120, 0x006FB0A1);  // 006FB09C call 0x00461120
        c.ecx = c.eax;  // 006FB0A1 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x006FB0A8);  // 006FB0A3 call 0x0011DD20
    }
    Push(c, 0x81BBE0u);  // 006FB0A8 push 0x81BBE0
    c.ecx = c.esp + 0xCu;  // 006FB0AD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006FB0B6);  // 006FB0B1 call 0x0011EB50
    Push(c, 0x0u);  // 006FB0B6 push 0x00
    Push(c, 0x0u);  // 006FB0B8 push 0x00
    Push(c, 0x0u);  // 006FB0BA push 0x00
    c.edx = c.esp + 0x14u;  // 006FB0BC lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006FB0C0 push 0xD786B4C
    Push(c, c.edx);  // 006FB0C5 push edx
    W32(c.esp + 0x44u, 0x0u);  // 006FB0C6 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x006FB0D4);  // 006FB0CE call [0x009221C4]
    c.edi = c.eax;  // 006FB0D4 mov edi, eax
    c.esp = c.esp + 0x14u;  // 006FB0D6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006FB0D9 lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.edi);  // 006FB0DD mov [esp+0x20], edi
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 006FB0E1 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006FB0EE);  // 006FB0E9 call 0x0011D640
    Push(c, c.edi);  // 006FB0EE push edi
    CallAt(c, R32(0x922214u), 0x006FB0F5);  // 006FB0EF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006FB0F5 add esp, 0x04
    if (c.eax == 0) goto loc_006FB239;  // 006FB0FA jz 0x006FB239
    c.eax = R32(0x921FDCu);  // 006FB100 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006FB107 jz 0x006FB10E
        c.ecx = c.eax + 0x4u;  // 006FB109 lea ecx, [eax+0x04]
        goto loc_006FB110;  // 006FB10C jmp 0x006FB110
    }
    c.ecx = 0u;  // 006FB10E xor ecx, ecx
loc_006FB110:
    LoadSS(c, 0, R32(0x83EB20u));  // 006FB110 movss xmm0, dword ptr [0x0083EB20]
    c.eax = c.esp + 0x8u;  // 006FB118 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006FB11C push eax
    c.edx = c.esp + 0x10u;  // 006FB11D lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FB121 push edx
    c.eax = c.esp + 0x18u;  // 006FB122 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006FB126 push eax
    c.edx = c.esp + 0x20u;  // 006FB127 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006FB12B push edx
    c.eax = c.esp + 0x28u;  // 006FB12C lea eax, [esp+0x28]
    Push(c, c.eax);  // 006FB130 push eax
    c.edx = c.esp + 0x30u;  // 006FB131 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006FB135 push edx
    c.eax = c.esp + 0x38u;  // 006FB136 lea eax, [esp+0x38]
    Push(c, c.eax);  // 006FB13A push eax
    Push(c, c.ecx);  // 006FB13B push ecx
    c.ecx = R32(c.ecx);  // 006FB13C mov ecx, [ecx]
    c.eax = c.esp;  // 006FB13E mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006FB140 mov [esp+0x44], esp
    Push(c, 0x174D40u);  // 006FB144 push 0x174D40
    Push(c, 0x0u);  // 006FB149 push 0x00
    Push(c, 0x0u);  // 006FB14B push 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006FB14D movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 006FB153 movss xmm0, dword ptr [0x0083EC24]
    Push(c, 0x0u);  // 006FB15B push 0x00
    Push(c, 0x0u);  // 006FB15D push 0x00
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006FB15F movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, 0x96u);  // 006FB165 mov dword ptr [esp+0x44], 0x96
    W32(c.esp + 0x48u, 0x28Au);  // 006FB16D mov dword ptr [esp+0x48], 0x28A
    W32(c.esp + 0x4Cu, 0xB9u);  // 006FB175 mov dword ptr [esp+0x4C], 0xB9
    W32(c.esp + 0x50u, c.esi);  // 006FB17D mov [esp+0x50], esi
    W32(c.eax, c.ecx);  // 006FB181 mov [eax], ecx
    CallAt(c, 0x0045AB20, 0x006FB188);  // 006FB183 call 0x0045AB20
    c.edx = R32(0x921FDCu);  // 006FB188 mov edx, [0x00921FDC]
    W8(c.edx + 0xA38u, uint8_t(0x0u));  // 006FB18E mov byte ptr [edx+0xA38], 0x00
    c.eax = R32(0x921FDCu);  // 006FB195 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x34u;  // 006FB19A add esp, 0x34
    if (c.eax != 0) {  // 006FB19F jz 0x006FB1A6
        c.eax = c.eax + 0x4u;  // 006FB1A1 add eax, 0x04
        goto loc_006FB1A8;  // 006FB1A4 jmp 0x006FB1A8
    }
    c.eax = 0u;  // 006FB1A6 xor eax, eax
loc_006FB1A8:
    LoadSS(c, 0, R32(0x83EC44u));  // 006FB1A8 movss xmm0, dword ptr [0x0083EC44]
    c.esi = R32(c.eax);  // 006FB1B0 mov esi, [eax]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006FB1B2 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EAF4u));  // 006FB1B8 movss xmm0, dword ptr [0x0083EAF4]
    Push(c, 0x14u);  // 006FB1C0 push 0x14
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006FB1C2 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922928u), 0x006FB1CE);  // 006FB1C8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006FB1CE add esp, 0x04
    if (c.eax != 0) {  // 006FB1D3 jz 0x006FB1F5
        c.ecx = R32(c.esp + 0x20u);  // 006FB1D5 mov ecx, [esp+0x20]
        c.edx = R32(c.esp + 0x1Cu);  // 006FB1D9 mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A64u);  // 006FB1DD mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x6DBD30u);  // 006FB1E3 mov dword ptr [eax+0x04], 0x6DBD30
        W32(c.eax + 0x8u, c.esi);  // 006FB1EA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 006FB1ED mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 006FB1F0 mov [eax+0x10], edx
        goto loc_006FB1F7;  // 006FB1F3 jmp 0x006FB1F7
    }
    c.eax = 0u;  // 006FB1F5 xor eax, eax
loc_006FB1F7:
    Push(c, 0x0u);  // 006FB1F7 push 0x00
    Push(c, c.eax);  // 006FB1F9 push eax
    Push(c, c.esi);  // 006FB1FA push esi
    Push(c, 0x0u);  // 006FB1FB push 0x00
    Push(c, 0x0u);  // 006FB1FD push 0x00
    Push(c, 0x0u);  // 006FB1FF push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FB207);  // 006FB201 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006FB207 add esp, 0x18
    c.eax = 0x596979D8u;  // 006FB20A mov eax, 0x596979D8
    Push(c, c.eax);  // 006FB20F push eax
    Push(c, c.ecx);  // 006FB210 push ecx
    c.eax = c.esp;  // 006FB211 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006FB213 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 006FB217 mov [eax], edi
    CallAt(c, 0x0011E570, 0x006FB21E);  // 006FB219 call 0x0011E570
    Push(c, 0x8FF01D8Du);  // 006FB21E push 0x8FF01D8D
    Push(c, c.edi);  // 006FB223 push edi
    CallAt(c, R32(0x9221A4u), 0x006FB22A);  // 006FB224 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 006FB22A mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 006FB22F add esp, 0x10
    W8(c.eax + 0xA38u, uint8_t(0x1u));  // 006FB232 mov byte ptr [eax+0xA38], 0x01
loc_006FB239:
    c.ecx = R32(c.esp + 0x28u);  // 006FB239 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 006FB23D pop edi
    W32(c.fs_base, c.ecx);  // 006FB23E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006FB245 pop esi
    c.esp = c.esp + 0x2Cu;  // 006FB246 add esp, 0x2C
    return Ret(c);  // 006FB249 ret
}

// BroLvl_mons1_WaitTillLoop_71DD70 (0071DD70): calls BroLvl_mons1_EntFlagD4D42A1D, ScrField_D4D42A1D_MONS1, Scr_WaitTill, FUN_0070f030, ScriptString_Copy, BroLvl_mons1_MuzzleFlashShot, Scr_Wait; the script interface's 0x922188, 0x9221A4, 0x9228CC, 0x922B94, 0x922B20, 0x922558; a loop
void BroLvl_mons1_WaitTillLoop_71DD70(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 0071DD70 sub esp, 0x18
    Push(c, c.ebx);  // 0071DD73 push ebx
    Push(c, c.ebp);  // 0071DD74 push ebp
    Push(c, c.esi);  // 0071DD75 push esi
    Push(c, c.edi);  // 0071DD76 push edi
    c.edi = R32(c.esp + 0x2Cu);  // 0071DD77 mov edi, [esp+0x2C]
    Push(c, 0x6730AE8u);  // 0071DD7B push 0x6730AE8
    Push(c, c.edi);  // 0071DD80 push edi
    CallAt(c, R32(0x922188u), 0x0071DD87);  // 0071DD81 call [0x00922188]
    Push(c, 0xA79D83C5u);  // 0071DD87 push 0xA79D83C5
    Push(c, c.edi);  // 0071DD8C push edi
    CallAt(c, R32(0x922188u), 0x0071DD93);  // 0071DD8D call [0x00922188]
    Push(c, 0xBC55CF1Eu);  // 0071DD93 push 0xBC55CF1E
    Push(c, c.edi);  // 0071DD98 push edi
    CallAt(c, R32(0x922188u), 0x0071DD9F);  // 0071DD99 call [0x00922188]
    c.esp = c.esp + 0x14u;  // 0071DD9F add esp, 0x14
    c.eax = c.esp;  // 0071DDA2 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0071DDA4 mov [esp+0x30], esp
    c.esi = c.esp + 0x30u;  // 0071DDA8 lea esi, [esp+0x30]
    W32(c.eax, c.edi);  // 0071DDAC mov [eax], edi
    CallAt(c, 0x006DFFE0, 0x0071DDB3);  // 0071DDAE call 0x006DFFE0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0071DDB3 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0071DDB5 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0071DDE2;  // 0071DDBA jz 0x0071DDE2
    Push(c, c.ecx);  // 0071DDBC push ecx
    c.eax = c.esp;  // 0071DDBD mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0071DDBF mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 0071DDC3 mov [eax], edi
    CallAt(c, 0x006DFF90, 0x0071DDCA);  // 0071DDC5 call 0x006DFF90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0071DDCA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0071DDCC add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0071DDE2;  // 0071DDD1 jz 0x0071DDE2
    Push(c, 0xA79D83C5u);  // 0071DDD3 push 0xA79D83C5
    Push(c, c.edi);  // 0071DDD8 push edi
    CallAt(c, R32(0x9221A4u), 0x0071DDDF);  // 0071DDD9 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0071DDDF add esp, 0x08
loc_0071DDE2:
    c.xmm[0] = X86Xmm{};  // 0071DDE2 xorps xmm0, xmm0
    c.esi = R32(c.esp + 0x30u);  // 0071DDE5 mov esi, [esp+0x30]
    c.eax = c.esp + 0x10u;  // 0071DDE9 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0071DDED push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0071DDEE movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0071DDF4 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 0071DDFA movss xmm0, dword ptr [0x0083ECD8]
    Push(c, c.esi);  // 0071DE02 push esi
    Push(c, c.edi);  // 0071DE03 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0071DE04 movss [esp+0x24], xmm0
    CallAt(c, R32(0x9228CCu), 0x0071DE10);  // 0071DE0A call [0x009228CC]
    c.ecx = R32(c.esp + 0x40u);  // 0071DE10 mov ecx, [esp+0x40]
    c.eax = R32(0x922EB4u);  // 0071DE14 mov eax, [0x00922EB4]
    c.esp = c.esp + 0xCu;  // 0071DE19 add esp, 0x0C
    if (c.ecx == c.eax) goto loc_0071DECE;  // 0071DE1E jz 0x0071DECE
    c.eax = R32(0x921FDCu);  // 0071DE24 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0071DE2B jz 0x0071DE32
        c.eax = c.eax + 0x4u;  // 0071DE2D add eax, 0x04
        goto loc_0071DE34;  // 0071DE30 jmp 0x0071DE34
    }
    c.eax = 0u;  // 0071DE32 xor eax, eax
loc_0071DE34:
    c.edx = R32(c.eax);  // 0071DE34 mov edx, [eax]
    Push(c, c.ecx);  // 0071DE36 push ecx
    Push(c, c.ecx);  // 0071DE37 push ecx
    c.ecx = c.esp;  // 0071DE38 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0071DE3A mov [esp+0x34], esp
    W32(c.ecx, c.edx);  // 0071DE3E mov [ecx], edx
    CallAt(c, 0x0011E570, 0x0071DE45);  // 0071DE40 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0071DE45 add esp, 0x08
loc_0071DE48:
    Push(c, 0x1u);  // 0071DE48 push 0x01
    Push(c, c.esi);  // 0071DE4A push esi
    CallAt(c, R32(0x922B94u), 0x0071DE51);  // 0071DE4B call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 0071DE51 add esp, 0x04
    W32(c.esp + 0x30u, c.esp);  // 0071DE54 mov [esp+0x30], esp
    c.eax = c.esp;  // 0071DE58 mov eax, esp
    Push(c, c.ecx);  // 0071DE5A push ecx
    W32(c.eax, c.esi);  // 0071DE5B mov [eax], esi
    c.eax = c.esp;  // 0071DE5D mov eax, esp
    W32(c.eax, c.edi);  // 0071DE5F mov [eax], edi
    c.eax = c.esp + 0x34u;  // 0071DE61 lea eax, [esp+0x34]
    W32(c.esp + 0x34u, c.esp);  // 0071DE65 mov [esp+0x34], esp
    Push(c, c.eax);  // 0071DE69 push eax
    CallAt(c, 0x0070F030, 0x0071DE6F);  // 0071DE6A call 0x0070F030
    c.ecx = c.esp + 0x28u;  // 0071DE6F lea ecx, [esp+0x28]
    Push(c, c.esi);  // 0071DE73 push esi
    Push(c, c.ecx);  // 0071DE74 push ecx
    CallAt(c, R32(0x922B20u), 0x0071DE7B);  // 0071DE75 call [0x00922B20]
    c.edx = R32(c.eax);  // 0071DE7B mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 0071DE7D mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0071DE81 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0071DE84 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 0071DE88 mov edx, [eax+0x08]
    c.eax = c.esp + 0x24u;  // 0071DE8B lea eax, [esp+0x24]
    Push(c, c.eax);  // 0071DE8F push eax
    Push(c, 0x42480000u);  // 0071DE90 push 0x42480000
    Push(c, c.esi);  // 0071DE95 push esi
    W32(c.esp + 0x38u, c.edx);  // 0071DE96 mov [esp+0x38], edx
    CallAt(c, R32(0x922558u), 0x0071DEA0);  // 0071DE9A call [0x00922558]
    Push(c, 0x2F89DFA3u);  // 0071DEA0 push 0x2F89DFA3
    Push(c, c.edi);  // 0071DEA5 push edi
    CallAt(c, R32(0x9221A4u), 0x0071DEAC);  // 0071DEA6 call [0x009221A4]
    c.esp = c.esp + 0x28u;  // 0071DEAC add esp, 0x28
    c.eax = 0x6EE43305u;  // 0071DEAF mov eax, 0x6EE43305
    Push(c, c.eax);  // 0071DEB4 push eax
    Push(c, c.ecx);  // 0071DEB5 push ecx
    c.eax = c.esp;  // 0071DEB6 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0071DEB8 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 0071DEBC mov [eax], edi
    CallAt(c, 0x0011E570, 0x0071DEC3);  // 0071DEBE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0071DEC3 add esp, 0x08
    c.edi = Pop(c);  // 0071DEC6 pop edi
    c.esi = Pop(c);  // 0071DEC7 pop esi
    c.ebp = Pop(c);  // 0071DEC8 pop ebp
    c.ebx = Pop(c);  // 0071DEC9 pop ebx
    c.esp = c.esp + 0x18u;  // 0071DECA add esp, 0x18
    return Ret(c);  // 0071DECD ret
loc_0071DECE:
    c.eax = 0x3D70A110u;  // 0071DECE mov eax, 0x3D70A110
    Push(c, c.eax);  // 0071DED3 push eax
    Push(c, c.ecx);  // 0071DED4 push ecx
    c.eax = c.esp;  // 0071DED5 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0071DED7 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 0071DEDB mov [eax], edi
    CallAt(c, 0x0011E570, 0x0071DEE2);  // 0071DEDD call 0x0011E570
    c.xmm[0] = X86Xmm{};  // 0071DEE2 xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0071DEE5 movss [esp+0x18], xmm0
    c.ebp = R32(c.esp + 0x18u);  // 0071DEEB mov ebp, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0071DEEF movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 0071DEF5 movss xmm0, dword ptr [0x0083ECD8]
    c.ebx = R32(c.esp + 0x1Cu);  // 0071DEFD mov ebx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 0071DF01 add esp, 0x08
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0071DF04 movss [esp+0x18], xmm0
    c.ebx = c.ebx;  // 0071DF0A lea ebx, [ebx]
loc_0071DF10:
    c.ecx = R32(c.esp + 0x18u);  // 0071DF10 mov ecx, [esp+0x18]
    c.esp = c.esp - 0xCu;  // 0071DF14 sub esp, 0x0C
    c.eax = c.esp;  // 0071DF17 mov eax, esp
    W32(c.eax, c.ebp);  // 0071DF19 mov [eax], ebp
    Push(c, c.ecx);  // 0071DF1B push ecx
    W32(c.eax + 0x4u, c.ebx);  // 0071DF1C mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ecx);  // 0071DF1F mov [eax+0x08], ecx
    c.ecx = c.esp;  // 0071DF22 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0071DF24 mov [esp+0x40], esp
    Push(c, 0x922E90u);  // 0071DF28 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0071DF32);  // 0071DF2D call 0x0011D5E0
    Push(c, c.ecx);  // 0071DF32 push ecx
    c.eax = c.esp;  // 0071DF33 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0071DF35 mov [esp+0x44], esp
    Push(c, c.ecx);  // 0071DF39 push ecx
    W32(c.eax, c.esi);  // 0071DF3A mov [eax], esi
    c.eax = c.esp;  // 0071DF3C mov eax, esp
    c.edx = c.esp + 0x44u;  // 0071DF3E lea edx, [esp+0x44]
    W32(c.esp + 0x48u, c.esp);  // 0071DF42 mov [esp+0x48], esp
    Push(c, c.edx);  // 0071DF46 push edx
    W32(c.eax, c.edi);  // 0071DF47 mov [eax], edi
    CallAt(c, 0x006DB030, 0x0071DF4E);  // 0071DF49 call 0x006DB030
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0071DF4E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 0071DF50 add esp, 0x1C
    if ((c.ecx & 0xFF) != 0) goto loc_0071DE48;  // 0071DF55 jnz 0x0071DE48
    Push(c, 0x3E4CCCCDu);  // 0071DF5B push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0071DF65);  // 0071DF60 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0071DF65 add esp, 0x04
    goto loc_0071DF10;  // 0071DF68 jmp 0x0071DF10
}

// BroLvl_mons1_StukaBombDrop3_WaitNotify_71EEA0 (0071EEA0): the texts script_model, stuka_bomb, bomb drop3, movedone, fire_fuel_plume_md_a_truck_exp, artillery_dirt; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x922548, 0x92250C, 0x922794, 0x922928, 0x92216C, 0x9221DC, 0x922444, 0x922540; an SEH frame
void BroLvl_mons1_StukaBombDrop3_WaitNotify_71EEA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0071EEA0 push 0xFFFFFFFF
    Push(c, 0x3639C3u);  // 0071EEA2 push 0x3639C3
    c.eax = R32(c.fs_base);  // 0071EEA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071EEAD push eax
    W32(c.fs_base, c.esp);  // 0071EEAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0071EEB5 sub esp, 0x34
    Push(c, c.ebx);  // 0071EEB8 push ebx
    Push(c, c.ebp);  // 0071EEB9 push ebp
    Push(c, c.esi);  // 0071EEBA push esi
    Push(c, c.edi);  // 0071EEBB push edi
    Push(c, 0x83AB98u);  // 0071EEBC push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0071EEC1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071EECA);  // 0071EEC5 call 0x0011EB50
    c.edi = R32(c.esp + 0x54u);  // 0071EECA mov edi, [esp+0x54]
    c.eax = c.esp + 0x2Cu;  // 0071EECE lea eax, [esp+0x2C]
    Push(c, c.edi);  // 0071EED2 push edi
    Push(c, c.eax);  // 0071EED3 push eax
    W32(c.esp + 0x54u, 0x0u);  // 0071EED4 mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x922B20u), 0x0071EEE2);  // 0071EEDC call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071EEE2 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0071EEE4 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071EEE8 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0071EEEB mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0071EEEF mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0071EEF2 push 0x00
    c.ecx = c.esp + 0x20u;  // 0071EEF4 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0071EEF8 push ecx
    c.edx = c.esp + 0x20u;  // 0071EEF9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0071EEFD push edx
    W32(c.esp + 0x30u, c.eax);  // 0071EEFE mov [esp+0x30], eax
    CallAt(c, R32(0x9222F0u), 0x0071EF08);  // 0071EF02 call [0x009222F0]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0071EF08 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0071EF0B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0071EF0E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0071EF12 mov esi, eax
    W32(c.esp + 0x4Cu, c.ebp);  // 0071EF14 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x0071EF1D);  // 0071EF18 call 0x0011D640
    Push(c, c.edi);  // 0071EF1D push edi
    Push(c, c.esi);  // 0071EF1E push esi
    CallAt(c, R32(0x9224FCu), 0x0071EF25);  // 0071EF1F call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 0071EF25 add esp, 0x08
    Push(c, 0x7F766Cu);  // 0071EF28 push 0x7F766C
    c.ecx = c.esp + 0x14u;  // 0071EF2D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071EF36);  // 0071EF31 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 0071EF36 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9F0u);  // 0071EF3B mov eax, [eax+0x9F0]
    Push(c, c.eax);  // 0071EF41 push eax
    c.ecx = c.esp + 0x14u;  // 0071EF42 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0071EF46 push ecx
    Push(c, c.esi);  // 0071EF47 push esi
    W32(c.esp + 0x58u, 0x1u);  // 0071EF48 mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x922548u), 0x0071EF56);  // 0071EF50 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0071EF56 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0071EF59 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.ebp);  // 0071EF5D mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x0071EF66);  // 0071EF61 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0071EF66 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0071EF6D jz 0x0071EF74
        c.ecx = c.eax + 0x4u;  // 0071EF6F lea ecx, [eax+0x04]
        goto loc_0071EF76;  // 0071EF72 jmp 0x0071EF76
    }
    c.ecx = 0u;  // 0071EF74 xor ecx, ecx
loc_0071EF76:
    c.edx = R32(c.ecx);  // 0071EF76 mov edx, [ecx]
    Push(c, 0x81C91Cu);  // 0071EF78 push 0x81C91C
    Push(c, c.ecx);  // 0071EF7D push ecx
    c.eax = c.esp;  // 0071EF7E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0071EF80 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0071EF84 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0071EF8B);  // 0071EF86 call 0x0011E750
    Push(c, c.esi);  // 0071EF8B push esi
    CallAt(c, R32(0x92250Cu), 0x0071EF92);  // 0071EF8C call [0x0092250C]
    c.edi = R32(c.esp + 0x64u);  // 0071EF92 mov edi, [esp+0x64]
    c.eax = c.esp + 0x38u;  // 0071EF96 lea eax, [esp+0x38]
    Push(c, c.edi);  // 0071EF9A push edi
    Push(c, c.eax);  // 0071EF9B push eax
    CallAt(c, R32(0x922B20u), 0x0071EFA2);  // 0071EF9C call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071EFA2 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0071EFA4 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071EFA8 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x70u);  // 0071EFAB mov ecx, [esp+0x70]
    Push(c, 0x0u);  // 0071EFAF push 0x00
    Push(c, 0x0u);  // 0071EFB1 push 0x00
    W32(c.esp + 0x34u, c.edx);  // 0071EFB3 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0071EFB7 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0071EFBA push ecx
    c.edx = c.esp + 0x34u;  // 0071EFBB lea edx, [esp+0x34]
    Push(c, c.edx);  // 0071EFBF push edx
    Push(c, c.esi);  // 0071EFC0 push esi
    W32(c.esp + 0x44u, c.eax);  // 0071EFC1 mov [esp+0x44], eax
    CallAt(c, R32(0x922794u), 0x0071EFCB);  // 0071EFC5 call [0x00922794]
    c.esp = c.esp + 0x28u;  // 0071EFCB add esp, 0x28
    Push(c, 0x83AC7Cu);  // 0071EFCE push 0x83AC7C
    Push(c, c.ecx);  // 0071EFD3 push ecx
    c.eax = c.esp;  // 0071EFD4 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 0071EFD6 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 0071EFDA mov [eax], esi
    CallAt(c, 0x0011E750, 0x0071EFE1);  // 0071EFDC call 0x0011E750
    c.eax = R32(0x921FDCu);  // 0071EFE1 mov eax, [0x00921FDC]
    c.ebx = R32(c.eax + 0x84Cu);  // 0071EFE6 mov ebx, [eax+0x84C]
    Push(c, 0x10u);  // 0071EFEC push 0x10
    CallAt(c, R32(0x922928u), 0x0071EFF4);  // 0071EFEE call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0071EFF4 add esp, 0x0C
    if (c.eax != 0) {  // 0071EFF9 jz 0x0071F014
        W32(c.eax, 0x7F4A1Cu);  // 0071EFFB mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x71A2E0u);  // 0071F001 mov dword ptr [eax+0x04], 0x71A2E0
        W32(c.eax + 0x8u, c.ebx);  // 0071F008 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, 0x0u);  // 0071F00B mov dword ptr [eax+0x0C], 0x00
        goto loc_0071F016;  // 0071F012 jmp 0x0071F016
    }
    c.eax = 0u;  // 0071F014 xor eax, eax
loc_0071F016:
    Push(c, 0x0u);  // 0071F016 push 0x00
    Push(c, c.eax);  // 0071F018 push eax
    Push(c, c.ebx);  // 0071F019 push ebx
    Push(c, 0x0u);  // 0071F01A push 0x00
    Push(c, 0x0u);  // 0071F01C push 0x00
    Push(c, 0x0u);  // 0071F01E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071F026);  // 0071F020 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071F026 add esp, 0x18
    Push(c, 0x81C8FCu);  // 0071F029 push 0x81C8FC
    c.ecx = c.esp + 0x60u;  // 0071F02E lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x0071F037);  // 0071F032 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 0071F037 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x84Cu);  // 0071F03D mov eax, [ecx+0x84C]
    Push(c, 0x0u);  // 0071F043 push 0x00
    Push(c, 0x0u);  // 0071F045 push 0x00
    Push(c, 0x0u);  // 0071F047 push 0x00
    c.edx = c.esp + 0x68u;  // 0071F049 lea edx, [esp+0x68]
    Push(c, c.edx);  // 0071F04D push edx
    Push(c, c.eax);  // 0071F04E push eax
    W32(c.esp + 0x60u, 0x2u);  // 0071F04F mov dword ptr [esp+0x60], 0x02
    CallAt(c, R32(0x9221DCu), 0x0071F05D);  // 0071F057 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0071F05D add esp, 0x14
    c.ecx = c.esp + 0x5Cu;  // 0071F060 lea ecx, [esp+0x5C]
    W32(c.esp + 0x4Cu, c.ebp);  // 0071F064 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x0071F06D);  // 0071F068 call 0x0011D640
    Push(c, 0x7F7C7Cu);  // 0071F06D push 0x7F7C7C
    c.ecx = c.esp + 0x60u;  // 0071F072 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x0071F07B);  // 0071F076 call 0x0011EB50
    Push(c, 0x0u);  // 0071F07B push 0x00
    Push(c, 0x0u);  // 0071F07D push 0x00
    Push(c, 0x0u);  // 0071F07F push 0x00
    c.eax = c.esp + 0x68u;  // 0071F081 lea eax, [esp+0x68]
    Push(c, c.eax);  // 0071F085 push eax
    Push(c, c.edi);  // 0071F086 push edi
    W32(c.esp + 0x60u, 0x3u);  // 0071F087 mov dword ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221DCu), 0x0071F095);  // 0071F08F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0071F095 add esp, 0x14
    c.ecx = c.esp + 0x5Cu;  // 0071F098 lea ecx, [esp+0x5C]
    W32(c.esp + 0x4Cu, c.ebp);  // 0071F09C mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x0071F0A5);  // 0071F0A0 call 0x0011D640
    c.ecx = R32(0x921FFCu);  // 0071F0A5 mov ecx, [0x00921FFC]
    Push(c, c.ecx);  // 0071F0AB push ecx
    c.edx = c.esp + 0x3Cu;  // 0071F0AC lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0071F0B0 push edx
    CallAt(c, R32(0x922B20u), 0x0071F0B7);  // 0071F0B1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071F0B7 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0071F0B9 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071F0BD mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 0071F0C0 push 0x44834000
    c.ecx = c.esp + 0x2Cu;  // 0071F0C5 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0071F0C9 push ecx
    W32(c.esp + 0x34u, c.edx);  // 0071F0CA mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0071F0CE mov eax, [eax+0x08]
    Push(c, 0x3F99999Au);  // 0071F0D1 push 0x3F99999A
    Push(c, 0x3E99999Au);  // 0071F0D6 push 0x3E99999A
    W32(c.esp + 0x40u, c.eax);  // 0071F0DB mov [esp+0x40], eax
    CallAt(c, R32(0x922444u), 0x0071F0E5);  // 0071F0DF call [0x00922444]
    Push(c, c.esi);  // 0071F0E5 push esi
    CallAt(c, R32(0x922540u), 0x0071F0EC);  // 0071F0E6 call [0x00922540]
    Push(c, 0x40A00000u);  // 0071F0EC push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0071F0F6);  // 0071F0F1 call 0x0011E4F0
    Push(c, c.edi);  // 0071F0F6 push edi
    CallAt(c, R32(0x922540u), 0x0071F0FD);  // 0071F0F7 call [0x00922540]
    c.ecx = R32(c.esp + 0x68u);  // 0071F0FD mov ecx, [esp+0x68]
    c.esp = c.esp + 0x24u;  // 0071F101 add esp, 0x24
    c.edi = Pop(c);  // 0071F104 pop edi
    c.esi = Pop(c);  // 0071F105 pop esi
    c.ebp = Pop(c);  // 0071F106 pop ebp
    W32(c.fs_base, c.ecx);  // 0071F107 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0071F10E pop ebx
    c.esp = c.esp + 0x40u;  // 0071F10F add esp, 0x40
    return Ret(c);  // 0071F112 ret
}

// BroLvl_mons1_WaitNotify_7292E0 (007292E0): a piece of FUN_00729200 (+0xE0); the texts objective 1 complete, event3_ai_trig1_delete, trigger; calls Scr_HashName, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScriptString_FromText, ScrWait_NotifyName, ScriptString_Release; the script interface's 0x9221A4, 0x922928, 0x92216C, 0x92250C, 0x9221C4, 0x922540; an SEH frame
void BroLvl_mons1_WaitNotify_7292E0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007292E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007292E6 push 0xFFFFFFFF
    Push(c, 0x364287u);  // 007292E8 push 0x364287
    Push(c, c.eax);  // 007292ED push eax
    c.eax = R32(0x921FDCu);  // 007292EE mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 007292F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007292FA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 007292FF push esi
    if (ua != 0) {  // 00729300 jz 0x00729307
        c.esi = c.eax + 0x4u;  // 00729302 lea esi, [eax+0x04]
        goto loc_00729309;  // 00729305 jmp 0x00729309
    }
    c.esi = 0u;  // 00729307 xor esi, esi
loc_00729309:
    c.eax = c.esp + 0x4u;  // 00729309 lea eax, [esp+0x04]
    Push(c, 0x81AB80u);  // 0072930D push 0x81AB80
    Push(c, c.eax);  // 00729312 push eax
    CallAt(c, 0x0011D890, 0x00729318);  // 00729313 call 0x0011D890
    c.eax = R32(c.eax);  // 00729318 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0072931A mov ecx, [esi]
    Push(c, c.eax);  // 0072931C push eax
    Push(c, c.ecx);  // 0072931D push ecx
    CallAt(c, R32(0x9221A4u), 0x00729324);  // 0072931E call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 00729324 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 00729329 add esp, 0x10
    if (c.eax != 0) {  // 0072932E jz 0x00729335
        c.eax = c.eax + 0x4u;  // 00729330 add eax, 0x04
        goto loc_00729337;  // 00729333 jmp 0x00729337
    }
    c.eax = 0u;  // 00729335 xor eax, eax
loc_00729337:
    c.esi = R32(c.eax);  // 00729337 mov esi, [eax]
    Push(c, 0xCu);  // 00729339 push 0x0C
    CallAt(c, R32(0x922928u), 0x00729341);  // 0072933B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729341 add esp, 0x04
    if (c.eax != 0) {  // 00729346 jz 0x0072935A
        W32(c.eax, 0x7F5BA0u);  // 00729348 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x728970u);  // 0072934E mov dword ptr [eax+0x04], 0x728970
        W32(c.eax + 0x8u, c.esi);  // 00729355 mov [eax+0x08], esi
        goto loc_0072935C;  // 00729358 jmp 0x0072935C
    }
    c.eax = 0u;  // 0072935A xor eax, eax
loc_0072935C:
    Push(c, 0x0u);  // 0072935C push 0x00
    Push(c, c.eax);  // 0072935E push eax
    Push(c, c.esi);  // 0072935F push esi
    Push(c, 0x0u);  // 00729360 push 0x00
    Push(c, 0x0u);  // 00729362 push 0x00
    Push(c, 0x0u);  // 00729364 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072936C);  // 00729366 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072936C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00729371 add esp, 0x18
    if (c.eax != 0) {  // 00729376 jz 0x0072937D
        c.eax = c.eax + 0x4u;  // 00729378 add eax, 0x04
        goto loc_0072937F;  // 0072937B jmp 0x0072937F
    }
    c.eax = 0u;  // 0072937D xor eax, eax
loc_0072937F:
    c.esi = R32(c.eax);  // 0072937F mov esi, [eax]
    Push(c, 0xCu);  // 00729381 push 0x0C
    CallAt(c, R32(0x922928u), 0x00729389);  // 00729383 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729389 add esp, 0x04
    if (c.eax != 0) {  // 0072938E jz 0x007293A2
        W32(c.eax, 0x7F5BA0u);  // 00729390 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F8140u);  // 00729396 mov dword ptr [eax+0x04], 0x6F8140
        W32(c.eax + 0x8u, c.esi);  // 0072939D mov [eax+0x08], esi
        goto loc_007293A4;  // 007293A0 jmp 0x007293A4
    }
    c.eax = 0u;  // 007293A2 xor eax, eax
loc_007293A4:
    Push(c, 0x0u);  // 007293A4 push 0x00
    Push(c, c.eax);  // 007293A6 push eax
    Push(c, c.esi);  // 007293A7 push esi
    Push(c, 0x0u);  // 007293A8 push 0x00
    Push(c, 0x0u);  // 007293AA push 0x00
    Push(c, 0x0u);  // 007293AC push 0x00
    CallAt(c, R32(0x92216Cu), 0x007293B4);  // 007293AE call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 007293B4 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007293B9 add esp, 0x18
    if (c.eax != 0) {  // 007293BE jz 0x007293C5
        c.eax = c.eax + 0x4u;  // 007293C0 add eax, 0x04
        goto loc_007293C7;  // 007293C3 jmp 0x007293C7
    }
    c.eax = 0u;  // 007293C5 xor eax, eax
loc_007293C7:
    c.esi = R32(c.eax);  // 007293C7 mov esi, [eax]
    Push(c, 0xCu);  // 007293C9 push 0x0C
    CallAt(c, R32(0x922928u), 0x007293D1);  // 007293CB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007293D1 add esp, 0x04
    if (c.eax != 0) {  // 007293D6 jz 0x007293EA
        W32(c.eax, 0x7F5BA0u);  // 007293D8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x723270u);  // 007293DE mov dword ptr [eax+0x04], 0x723270
        W32(c.eax + 0x8u, c.esi);  // 007293E5 mov [eax+0x08], esi
        goto loc_007293EC;  // 007293E8 jmp 0x007293EC
    }
    c.eax = 0u;  // 007293EA xor eax, eax
loc_007293EC:
    Push(c, 0x0u);  // 007293EC push 0x00
    Push(c, c.eax);  // 007293EE push eax
    Push(c, c.esi);  // 007293EF push esi
    Push(c, 0x0u);  // 007293F0 push 0x00
    Push(c, 0x0u);  // 007293F2 push 0x00
    Push(c, 0x0u);  // 007293F4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007293FC);  // 007293F6 call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 007293FC mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA3Cu);  // 00729402 mov eax, [ecx+0xA3C]
    Push(c, c.eax);  // 00729408 push eax
    CallAt(c, 0x0011DB20, 0x0072940E);  // 00729409 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 0072940E add esp, 0x1C
    if (c.eax == 0) {  // 00729413 jnz 0x0072941A
        c.eax = 0x922E94u;  // 00729415 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 0072941A push 0x2D315AF3
    c.ecx = c.eax;  // 0072941F mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00729426);  // 00729421 call 0x0045CD50
    c.esi = c.eax;  // 00729426 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0072942C jnbe 0x00729439
        Push(c, 0x5u);  // 0072942E push 0x05
        Push(c, 0x2u);  // 00729430 push 0x02
        c.ecx = c.esi;  // 00729432 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00729439);  // 00729434 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00729439 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 0072943B add eax, 0x04
    c.eax = R32(c.eax);  // 0072943E mov eax, [eax]
    Push(c, c.eax);  // 00729440 push eax
    CallAt(c, R32(0x92250Cu), 0x00729447);  // 00729441 call [0x0092250C]
    c.edx = R32(0x921FDCu);  // 00729447 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 0072944D add esp, 0x04
    Push(c, 0x81D0FCu);  // 00729450 push 0x81D0FC
    c.ecx = c.esp + 0x8u;  // 00729455 lea ecx, [esp+0x08]
    W8(c.edx + 0x91Du, uint8_t(0x1u));  // 00729459 mov byte ptr [edx+0x91D], 0x01
    CallAt(c, 0x0011EB50, 0x00729465);  // 00729460 call 0x0011EB50
    Push(c, 0x83AA58u);  // 00729465 push 0x83AA58
    Push(c, c.ecx);  // 0072946A push ecx
    W32(c.esp + 0x10u, c.esp);  // 0072946B mov [esp+0x10], esp
    c.esi = c.esp;  // 0072946F mov esi, esp
    Push(c, 0x0u);  // 00729471 push 0x00
    Push(c, 0x0u);  // 00729473 push 0x00
    Push(c, 0x0u);  // 00729475 push 0x00
    c.eax = c.esp + 0x18u;  // 00729477 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0072947B push 0xD786B4C
    Push(c, c.eax);  // 00729480 push eax
    W32(c.esp + 0x30u, 0x0u);  // 00729481 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0072948F);  // 00729489 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072948F add esp, 0x14
    W32(c.esi, c.eax);  // 00729492 mov [esi], eax
    CallAt(c, 0x0011E750, 0x00729499);  // 00729494 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00729499 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0072949C lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 007294A0 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007294AD);  // 007294A8 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 007294AD mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA3Cu);  // 007294B3 mov eax, [ecx+0xA3C]
    Push(c, c.eax);  // 007294B9 push eax
    CallAt(c, 0x0011DB20, 0x007294BF);  // 007294BA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007294BF add esp, 0x04
    if (c.eax == 0) {  // 007294C4 jnz 0x007294CB
        c.eax = 0x922E94u;  // 007294C6 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007294CB push 0x2D315AF3
    c.ecx = c.eax;  // 007294D0 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007294D7);  // 007294D2 call 0x0045CD50
    c.esi = c.eax;  // 007294D7 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 007294DD jnbe 0x007294EA
        Push(c, 0x5u);  // 007294DF push 0x05
        Push(c, 0x2u);  // 007294E1 push 0x02
        c.ecx = c.esi;  // 007294E3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x007294EA);  // 007294E5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 007294EA mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 007294EC mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 007294EF add eax, 0x04
    Push(c, c.edx);  // 007294F2 push edx
    CallAt(c, R32(0x922540u), 0x007294F9);  // 007294F3 call [0x00922540]
    c.ecx = R32(c.esp + 0x10u);  // 007294F9 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 007294FD add esp, 0x04
    W32(c.fs_base, c.ecx);  // 00729500 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00729507 pop esi
    c.esp = c.esp + 0x14u;  // 00729508 add esp, 0x14
    return Ret(c);  // 0072950B ret
}

// BroLvl_mons1_WaitOnObject_72D990 (0072D990): calls Scr_StartThread_ent_i_PROLOGUE, Scr_AddThreadImport, BroLvl_mons1_StartThread_ent_vec_vec_f_TROINA_WaitTill, Scr_WaitOnObject, BroLvl_mons1_Event5MillAssaultSetup, BroLvl_mons1_GetMillDoors, BroLvl_mons1_NotifyObjectivesComplete, BroLvl_mons1_CheckpointRailWeapons
void BroLvl_mons1_WaitOnObject_72D990(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x1Cu;  // 0072D990 sub esp, 0x1C
    LoadSS(c, 0, R32(0x81D328u));  // 0072D993 movss xmm0, dword ptr [0x0081D328]
    c.eax = R32(0x921FDCu);  // 0072D99B mov eax, [0x00921FDC]
    ua = c.eax;
    LoadSS(c, 1, R32(0x83F01Cu));  // 0072D9A2 movss xmm1, dword ptr [0x0083F01C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0072D9AA movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x81D324u));  // 0072D9B0 movss xmm0, dword ptr [0x0081D324]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0072D9B8 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EB90u));  // 0072D9BE movss xmm0, dword ptr [0x0083EB90]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0072D9C6 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 0072D9CC xorps xmm0, xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0072D9CF movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0072D9D5 movss [esp+0x08], xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0072D9DB movss [esp+0x0C], xmm0
    if (ua != 0) {  // 0072D9E1 jz 0x0072D9E8
        c.ecx = c.eax + 0x4u;  // 0072D9E3 lea ecx, [eax+0x04]
        goto loc_0072D9EA;  // 0072D9E6 jmp 0x0072D9EA
    }
    c.ecx = 0u;  // 0072D9E8 xor ecx, ecx
loc_0072D9EA:
    c.eax = c.esp;  // 0072D9EA lea eax, [esp]
    Push(c, c.eax);  // 0072D9ED push eax
    Push(c, c.ecx);  // 0072D9EE push ecx
    c.ecx = R32(c.ecx);  // 0072D9EF mov ecx, [ecx]
    c.eax = c.esp;  // 0072D9F1 mov eax, esp
    Push(c, 0x6FA2B0u);  // 0072D9F3 push 0x6FA2B0
    Push(c, 0x0u);  // 0072D9F8 push 0x00
    Push(c, 0x0u);  // 0072D9FA push 0x00
    Push(c, 0x0u);  // 0072D9FC push 0x00
    Push(c, 0x0u);  // 0072D9FE push 0x00
    W32(c.esp + 0x1Cu, 0x2u);  // 0072DA00 mov dword ptr [esp+0x1C], 0x02
    W32(c.eax, c.ecx);  // 0072DA08 mov [eax], ecx
    CallAt(c, 0x0045A680, 0x0072DA0F);  // 0072DA0A call 0x0045A680
    c.eax = R32(0x921FDCu);  // 0072DA0F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 0072DA14 add esp, 0x1C
    if (c.eax != 0) {  // 0072DA19 jz 0x0072DA20
        c.ecx = c.eax + 0x4u;  // 0072DA1B lea ecx, [eax+0x04]
        goto loc_0072DA22;  // 0072DA1E jmp 0x0072DA22
    }
    c.ecx = 0u;  // 0072DA20 xor ecx, ecx
loc_0072DA22:
    c.edx = R32(c.ecx);  // 0072DA22 mov edx, [ecx]
    Push(c, c.ecx);  // 0072DA24 push ecx
    c.eax = c.esp;  // 0072DA25 mov eax, esp
    Push(c, 0x6E1790u);  // 0072DA27 push 0x6E1790
    Push(c, 0x0u);  // 0072DA2C push 0x00
    Push(c, 0x0u);  // 0072DA2E push 0x00
    Push(c, 0x0u);  // 0072DA30 push 0x00
    Push(c, 0x0u);  // 0072DA32 push 0x00
    W32(c.eax, c.edx);  // 0072DA34 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0072DA3B);  // 0072DA36 call 0x0011A910
    c.ecx = R32(c.esp + 0x1Cu);  // 0072DA3B mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 0072DA3F mov edx, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 0072DA43 add esp, 0x14
    c.eax = c.esp;  // 0072DA46 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0072DA48 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 0072DA4B sub esp, 0x0C
    c.eax = c.esp;  // 0072DA4E mov eax, esp
    W32(c.eax, c.ecx);  // 0072DA50 mov [eax], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0072DA52 mov ecx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 0072DA56 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0072DA59 mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x20u);  // 0072DA5C mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 0072DA60 mov ecx, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 0072DA64 sub esp, 0x0C
    c.edx = c.esp;  // 0072DA67 mov edx, esp
    W32(c.edx, c.eax);  // 0072DA69 mov [edx], eax
    c.eax = R32(c.esp + 0x34u);  // 0072DA6B mov eax, [esp+0x34]
    W32(c.edx + 0x4u, c.ecx);  // 0072DA6F mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 0072DA72 mov [edx+0x08], eax
    CallAt(c, 0x006EF020, 0x0072DA7A);  // 0072DA75 call 0x006EF020
    c.ecx = R32(0x921FDCu);  // 0072DA7A mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x984u);  // 0072DA80 mov edx, [ecx+0x984]
    Push(c, c.edx);  // 0072DA86 push edx
    CallAt(c, 0x0011E780, 0x0072DA8C);  // 0072DA87 call 0x0011E780
    c.esp = c.esp + 0x20u;  // 0072DA8C add esp, 0x20
    CallAt(c, 0x006E8AA0, 0x0072DA94);  // 0072DA8F call 0x006E8AA0
    CallAt(c, 0x006DD740, 0x0072DA99);  // 0072DA94 call 0x006DD740
    c.eax = R32(0x921FDCu);  // 0072DA99 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072DAA0 jz 0x0072DAA7
        c.ecx = c.eax + 0x4u;  // 0072DAA2 lea ecx, [eax+0x04]
        goto loc_0072DAA9;  // 0072DAA5 jmp 0x0072DAA9
    }
    c.ecx = 0u;  // 0072DAA7 xor ecx, ecx
loc_0072DAA9:
    Push(c, c.ecx);  // 0072DAA9 push ecx
    c.ecx = R32(c.ecx);  // 0072DAAA mov ecx, [ecx]
    c.eax = c.esp;  // 0072DAAC mov eax, esp
    Push(c, 0x6EEE10u);  // 0072DAAE push 0x6EEE10
    Push(c, 0x0u);  // 0072DAB3 push 0x00
    Push(c, 0x0u);  // 0072DAB5 push 0x00
    Push(c, 0x0u);  // 0072DAB7 push 0x00
    Push(c, 0x0u);  // 0072DAB9 push 0x00
    W32(c.eax, c.ecx);  // 0072DABB mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0072DAC2);  // 0072DABD call 0x0011A910
    c.eax = R32(0x921FDCu);  // 0072DAC2 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072DAC7 add esp, 0x18
    if (c.eax != 0) {  // 0072DACC jz 0x0072DAD3
        c.ecx = c.eax + 0x4u;  // 0072DACE lea ecx, [eax+0x04]
        goto loc_0072DAD5;  // 0072DAD1 jmp 0x0072DAD5
    }
    c.ecx = 0u;  // 0072DAD3 xor ecx, ecx
loc_0072DAD5:
    c.edx = R32(c.ecx);  // 0072DAD5 mov edx, [ecx]
    Push(c, c.ecx);  // 0072DAD7 push ecx
    c.eax = c.esp;  // 0072DAD8 mov eax, esp
    Push(c, 0x6EEF00u);  // 0072DADA push 0x6EEF00
    Push(c, 0x0u);  // 0072DADF push 0x00
    Push(c, 0x0u);  // 0072DAE1 push 0x00
    Push(c, 0x0u);  // 0072DAE3 push 0x00
    Push(c, 0x0u);  // 0072DAE5 push 0x00
    W32(c.eax, c.edx);  // 0072DAE7 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0072DAEE);  // 0072DAE9 call 0x0011A910
    c.eax = R32(0x921FDCu);  // 0072DAEE mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072DAF3 add esp, 0x18
    if (c.eax != 0) {  // 0072DAF8 jz 0x0072DAFF
        c.ecx = c.eax + 0x4u;  // 0072DAFA lea ecx, [eax+0x04]
        goto loc_0072DB01;  // 0072DAFD jmp 0x0072DB01
    }
    c.ecx = 0u;  // 0072DAFF xor ecx, ecx
loc_0072DB01:
    Push(c, c.ecx);  // 0072DB01 push ecx
    c.ecx = R32(c.ecx);  // 0072DB02 mov ecx, [ecx]
    c.eax = c.esp;  // 0072DB04 mov eax, esp
    Push(c, 0x6F4040u);  // 0072DB06 push 0x6F4040
    Push(c, 0x0u);  // 0072DB0B push 0x00
    Push(c, 0x0u);  // 0072DB0D push 0x00
    Push(c, 0x0u);  // 0072DB0F push 0x00
    Push(c, 0x0u);  // 0072DB11 push 0x00
    W32(c.eax, c.ecx);  // 0072DB13 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0072DB1A);  // 0072DB15 call 0x0011A910
    c.eax = 0x4u;  // 0072DB1A mov eax, 0x04
    Push(c, c.eax);  // 0072DB1F push eax
    CallAt(c, 0x006DA9D0, 0x0072DB25);  // 0072DB20 call 0x006DA9D0
    c.esp = c.esp + 0x1Cu;  // 0072DB25 add esp, 0x1C
    CallAt(c, 0x006D6840, 0x0072DB2D);  // 0072DB28 call 0x006D6840
    c.eax = R32(0x921FDCu);  // 0072DB2D mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072DB34 jz 0x0072DB3B
        c.eax = c.eax + 0x4u;  // 0072DB36 add eax, 0x04
        goto loc_0072DB3D;  // 0072DB39 jmp 0x0072DB3D
    }
    c.eax = 0u;  // 0072DB3B xor eax, eax
loc_0072DB3D:
    c.edx = R32(c.eax);  // 0072DB3D mov edx, [eax]
    Push(c, c.ecx);  // 0072DB3F push ecx
    c.ecx = c.esp;  // 0072DB40 mov ecx, esp
    Push(c, 0x72D270u);  // 0072DB42 push 0x72D270
    Push(c, 0x0u);  // 0072DB47 push 0x00
    Push(c, 0x0u);  // 0072DB49 push 0x00
    Push(c, 0x0u);  // 0072DB4B push 0x00
    Push(c, 0x0u);  // 0072DB4D push 0x00
    W32(c.ecx, c.edx);  // 0072DB4F mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0072DB56);  // 0072DB51 call 0x0011A910
    c.esp = c.esp + 0x34u;  // 0072DB56 add esp, 0x34
    return Ret(c);  // 0072DB59 ret
}

// BroLvl_mons1_WaitTillLoop_7031E0 (007031E0): calls ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_GetString, Scr_WaitTill; the script interface's 0x922188, 0x92222C, 0x922620, 0x92261C, 0x9224C0; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_tunisia_WaitTillLoop_4DBE60, 0x004DBE60, of TUNISIA)
void BroLvl_mons1_WaitTillLoop_7031E0(X86Context& c) {
    c.esp = c.esp - 0x58u;  // 007031E0 sub esp, 0x58
    Push(c, c.ebx);  // 007031E3 push ebx
    Push(c, c.ebp);  // 007031E4 push ebp
    Push(c, c.esi);  // 007031E5 push esi
    c.esi = R32(c.esp + 0x68u);  // 007031E6 mov esi, [esp+0x68]
    Push(c, c.edi);  // 007031EA push edi
    Push(c, 0x6730AE8u);  // 007031EB push 0x6730AE8
    Push(c, c.esi);  // 007031F0 push esi
    CallAt(c, R32(0x922188u), 0x007031F7);  // 007031F1 call [0x00922188]
    c.eax = R32(c.esp + 0x78u);  // 007031F7 mov eax, [esp+0x78]
    Push(c, 0xA79D83C5u);  // 007031FB push 0xA79D83C5
    Push(c, c.eax);  // 00703200 push eax
    CallAt(c, R32(0x922188u), 0x00703207);  // 00703201 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 00703207 add esp, 0x10
    c.ebx = c.ebx;  // 0070320A lea ebx, [ebx]
loc_00703210:
    Push(c, 0x64u);  // 00703210 push 0x64
    CallAt(c, R32(0x92222Cu), 0x00703218);  // 00703212 call [0x0092222C]
    c.ecx = 0u;  // 00703218 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) <= int32_t(0x5Fu)) ? 1u : 0u);  // 0070321D setle cl
    Push(c, c.esi);  // 00703220 push esi
    c.ecx = c.ecx - 1u;  // 00703221 dec ecx
    c.ecx = c.ecx & 0xEF103E23u;  // 00703222 and ecx, 0xEF103E23
    c.ecx = c.ecx + 0x351DE5u;  // 00703228 add ecx, 0x351DE5
    c.ebp = c.ecx;  // 0070322E mov ebp, ecx
    W32(c.esp + 0x18u, c.ebp);  // 00703230 mov [esp+0x18], ebp
    CallAt(c, 0x0011DB20, 0x00703239);  // 00703234 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 00703239 add esp, 0x08
    if (c.eax == 0) {  // 0070323E jnz 0x00703245
        c.eax = 0x922E94u;  // 00703240 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00703245 push 0xCBA2ABE2
    c.ecx = c.eax;  // 0070324A mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00703251);  // 0070324C call 0x004E9B30
    c.edi = c.eax;  // 00703251 mov edi, eax
    c.edx = c.esp + 0x10u;  // 00703253 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00703257 push edx
    c.eax = c.esp + 0x70u;  // 00703258 lea eax, [esp+0x70]
    Push(c, c.eax);  // 0070325C push eax
    c.ecx = c.edi;  // 0070325D mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00703264);  // 0070325F call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 00703264 mov eax, [edi+0x08]
    c.ebx = R32(c.esp + 0x6Cu);  // 00703267 mov ebx, [esp+0x6C]
    if (c.ebx == c.eax) {  // 0070326D jnz 0x00703292
        c.ecx = c.esp + 0x18u;  // 0070326F lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00703273 push ecx
        c.edx = c.esp + 0x2Cu;  // 00703274 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00703278 push edx
        c.ecx = c.edi;  // 00703279 mov ecx, edi
        W32(c.esp + 0x20u, c.ebp);  // 0070327B mov [esp+0x20], ebp
        W32(c.esp + 0x24u, 0x0u);  // 0070327F mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x0070328C);  // 00703287 call 0x004608A0
        c.ebx = R32(c.eax);  // 0070328C mov ebx, [eax]
        W32(c.esp + 0x6Cu, c.ebx);  // 0070328E mov [esp+0x6C], ebx
    }
    Push(c, c.esi);  // 00703292 push esi
    CallAt(c, 0x0011DB20, 0x00703298);  // 00703293 call 0x0011DB20
    c.edi = c.eax;  // 00703298 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0070329A add esp, 0x04
    if (c.edi == 0) {  // 0070329F jnz 0x007032A6
        c.edi = 0x922E94u;  // 007032A1 mov edi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 007032A6 push 0x9AF3E4C4
    c.ecx = c.edi;  // 007032AB mov ecx, edi
    CallAt(c, 0x0011DB70, 0x007032B2);  // 007032AD call 0x0011DB70
    if (c.eax == 0) {  // 007032B4 jnz 0x007032C3
        Push(c, c.eax);  // 007032B6 push eax
        Push(c, 0x9AF3E4C4u);  // 007032B7 push 0x9AF3E4C4
        c.ecx = c.edi;  // 007032BC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x007032C3);  // 007032BE call 0x0011EA10
    }
    c.ecx = R32(c.ebx + 0xCu);  // 007032C3 mov ecx, [ebx+0x0C]
    Push(c, c.esi);  // 007032C6 push esi
    W32(c.eax, c.ecx);  // 007032C7 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x007032CE);  // 007032C9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007032CE add esp, 0x04
    if (c.eax == 0) {  // 007032D3 jnz 0x007032DA
        c.eax = 0x922E94u;  // 007032D5 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 007032DA push 0x1B231515
    c.ecx = c.eax;  // 007032DF mov ecx, eax
    CallAt(c, 0x00458DA0, 0x007032E6);  // 007032E1 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 007032E6 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x70u);  // 007032EE mov edi, [esp+0x70]
    Push(c, c.eax);  // 007032F2 push eax
    c.edx = c.esp + 0x3Cu;  // 007032F3 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 007032F7 push edx
    Push(c, c.edi);  // 007032F8 push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 007032F9 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 007032FF movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00703305 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x00703311);  // 0070330B call [0x00922620]
    c.eax = R32(c.esp + 0x44u);  // 00703311 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00703315 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 00703319 mov edx, [esp+0x4C]
    Push(c, c.esi);  // 0070331D push esi
    W32(c.esp + 0x60u, c.eax);  // 0070331E mov [esp+0x60], eax
    W32(c.esp + 0x64u, c.ecx);  // 00703322 mov [esp+0x64], ecx
    W32(c.esp + 0x68u, c.edx);  // 00703326 mov [esp+0x68], edx
    CallAt(c, 0x0011DB20, 0x0070332F);  // 0070332A call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 0070332F add esp, 0x10
    if (c.eax == 0) {  // 00703334 jnz 0x0070333B
        c.eax = 0x922E94u;  // 00703336 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 0070333B push 0x1B231515
    c.ecx = c.eax;  // 00703340 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00703347);  // 00703342 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 00703347 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0070334F push eax
    c.eax = c.esp + 0x48u;  // 00703350 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00703354 push eax
    Push(c, c.edi);  // 00703355 push edi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00703356 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0070335C movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00703362 movss [esp+0x58], xmm0
    CallAt(c, R32(0x92261Cu), 0x0070336E);  // 00703368 call [0x0092261C]
    c.ecx = R32(c.esp + 0x50u);  // 0070336E mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 00703372 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 00703376 mov eax, [esp+0x58]
    Push(c, c.esi);  // 0070337A push esi
    W32(c.esp + 0x6Cu, c.ecx);  // 0070337B mov [esp+0x6C], ecx
    W32(c.esp + 0x70u, c.edx);  // 0070337F mov [esp+0x70], edx
    W32(c.esp + 0x74u, c.eax);  // 00703383 mov [esp+0x74], eax
    CallAt(c, 0x0011DB20, 0x0070338C);  // 00703387 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 0070338C add esp, 0x10
    if (c.eax == 0) {  // 00703391 jnz 0x00703398
        c.eax = 0x922E94u;  // 00703393 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00703398 push 0xCBA2ABE2
    c.ecx = c.eax;  // 0070339D mov ecx, eax
    CallAt(c, 0x004E9B30, 0x007033A4);  // 0070339F call 0x004E9B30
    c.ecx = c.esp + 0x10u;  // 007033A4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007033A8 push ecx
    c.edi = c.eax;  // 007033A9 mov edi, eax
    c.edx = c.esp + 0x18u;  // 007033AB lea edx, [esp+0x18]
    Push(c, c.edx);  // 007033AF push edx
    c.ecx = c.edi;  // 007033B0 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x007033B7);  // 007033B2 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 007033B7 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 007033BA mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 007033C0 jnz 0x007033E5
        c.eax = c.esp + 0x20u;  // 007033C2 lea eax, [esp+0x20]
        Push(c, c.eax);  // 007033C6 push eax
        c.ecx = c.esp + 0x34u;  // 007033C7 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 007033CB push ecx
        c.ecx = c.edi;  // 007033CC mov ecx, edi
        W32(c.esp + 0x28u, c.ebp);  // 007033CE mov [esp+0x28], ebp
        W32(c.esp + 0x2Cu, 0x0u);  // 007033D2 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x007033DF);  // 007033DA call 0x004608A0
        c.eax = R32(c.eax);  // 007033DF mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 007033E1 mov [esp+0x14], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 007033E5 mov eax, [eax+0x0C]
    Push(c, c.eax);  // 007033E8 push eax
    c.edx = c.esp + 0x54u;  // 007033E9 lea edx, [esp+0x54]
    Push(c, c.edx);  // 007033ED push edx
    c.eax = c.esp + 0x64u;  // 007033EE lea eax, [esp+0x64]
    Push(c, c.eax);  // 007033F2 push eax
    Push(c, 0x54E3B2B6u);  // 007033F3 push 0x54E3B2B6
    Push(c, c.esi);  // 007033F8 push esi
    CallAt(c, R32(0x9224C0u), 0x007033FF);  // 007033F9 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 007033FF add esp, 0x14
    c.eax = 0x54E3B2B6u;  // 00703402 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00703407 push eax
    Push(c, c.ecx);  // 00703408 push ecx
    c.eax = c.esp;  // 00703409 mov eax, esp
    W32(c.eax, c.esi);  // 0070340B mov [eax], esi
    CallAt(c, 0x0011E570, 0x00703412);  // 0070340D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00703412 add esp, 0x08
    goto loc_00703210;  // 00703415 jmp 0x00703210
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D3B40) { decomp::BroLvl_mons1_ShedCrashFence_WaitNotify_6D3B40(ctx); }
DECOMP_FUNC(006DC130) { decomp::BroLvl_mons1_Event5TruckReturn_Wait_6DC130(ctx); }
DECOMP_FUNC(006DCC90) { decomp::BroLvl_mons1_WaitLoop_6DCC90(ctx); }
DECOMP_FUNC(006DD890) { decomp::BroLvl_mons1_EnemyAheadLines_Wait_6DD890(ctx); }
DECOMP_FUNC(006E4CA0) { decomp::BroLvl_mons1_WaitTill_6E4CA0(ctx); }
DECOMP_FUNC(006E60F0) { decomp::BroLvl_mons1_WaitNotify_6E60F0(ctx); }
DECOMP_FUNC(006E92D0) { decomp::BroLvl_mons1_TruckDeath_RunOnLoop_6E92D0(ctx); }
DECOMP_FUNC(006F74B0) { decomp::BroLvl_mons1_WaitTill_6F74B0(ctx); }
DECOMP_FUNC(006FA2B0) { decomp::BroLvl_mons1_KickOpenDoor_2_WaitLoop_6FA2B0(ctx); }
DECOMP_FUNC(006FAFE0) { decomp::BroLvl_mons1_Event4MortarWall2_WaitTill_6FAFE0(ctx); }
DECOMP_FUNC(0071DD70) { decomp::BroLvl_mons1_WaitTillLoop_71DD70(ctx); }
DECOMP_FUNC(0071EEA0) { decomp::BroLvl_mons1_StukaBombDrop3_WaitNotify_71EEA0(ctx); }
DECOMP_FUNC(007292E0) { decomp::BroLvl_mons1_WaitNotify_7292E0(ctx); }
DECOMP_FUNC(0072D990) { decomp::BroLvl_mons1_WaitOnObject_72D990(ctx); }
DECOMP_FUNC(007031E0) { decomp::BroLvl_mons1_WaitTillLoop_7031E0(ctx); }
