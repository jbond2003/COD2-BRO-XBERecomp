// script / OMAHEACH mission section, agent 2 round 44: omaheach level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_omaheach_EndOnString_GetEntArray_objective_complete_6 (006A1A50): calls Scr_EndOnString ("objective_complete_6"), the script interface's GScr_GetEntArray ("mortar_pit"), DynArray_Resize (2 times), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, DynArray_Resize, DynArray_Resize ("active"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddLocalizedWithPosition, DynArray_Resize ("active"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddWithPosition, DynArray_Resize ("active"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddWithPosition, DynArray_Resize ("active"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddWithPosition, the script interface's Scr_SetObjectiveState ("current") (4 times), ScrWait_NotifyName ("mortar_pit_destroyed"), Scr_WaitFrames, the script interface's Scr_Call2FE3B0ByName, DynArray_Resize4_PROLOGUE (2 times), DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize4_PROLOGUE, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, the script interface's Scr_SetObjectiveState ("done"), DynArray_Resize4_PROLOGUE (2 times), DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize4_PROLOGUE, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, the script interface's Scr_SetObjectiveState ("done"), DynArray_Resize4_PROLOGUE (2 times), DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize4_PROLOGUE, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, the script interface's Scr_SetObjectiveState ("done"), DynArray_Resize4_PROLOGUE, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, Scr_Free (2 times); sets to 1 the bytes +0xE8, +0xE8, +0xE8, +0xE8, +0xE8, +0xE8, +0xE8, +0xE8, +0xE8, +0xE8, +0xE8, +0xE8, +0xE8, +0xE8 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaheach_EndOnString_GetEntArray_objective_complete_6(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006A1A50 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921F94u);  // 006A1A56 mov ecx, [0x00921F94]
    Push(c, 0xFFFFFFFFu);  // 006A1A5C push 0xFFFFFFFF
    Push(c, 0x35C862u);  // 006A1A5E push 0x35C862
    Push(c, c.eax);  // 006A1A63 push eax
    W32(c.fs_base, c.esp);  // 006A1A64 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xD0u;  // 006A1A6B sub esp, 0xD0
    Push(c, c.ebx);  // 006A1A71 push ebx
    Push(c, c.ebp);  // 006A1A72 push ebp
    Push(c, c.esi);  // 006A1A73 push esi
    Push(c, c.edi);  // 006A1A74 push edi
    c.edi = 0u;  // 006A1A75 xor edi, edi
    if (c.ecx != c.edi) {  // 006A1A79 jz 0x006A1A80
        c.ecx = c.ecx + 0x4u;  // 006A1A7B add ecx, 0x04
        goto loc_006A1A82;  // 006A1A7E jmp 0x006A1A82
    }
    c.ecx = 0u;  // 006A1A80 xor ecx, ecx
loc_006A1A82:
    Push(c, 0x815CA0u);  // 006A1A82 push 0x815CA0
    Push(c, c.ecx);  // 006A1A87 push ecx
    c.ecx = R32(c.ecx);  // 006A1A88 mov ecx, [ecx]
    c.eax = c.esp;  // 006A1A8A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006A1A8C mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 006A1A90 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006A1A97);  // 006A1A92 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006A1A97 add esp, 0x08
    W32(c.esp + 0x34u, c.edi);  // 006A1A9A mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 006A1A9E mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 006A1AA2 mov [esp+0x3C], edi
    c.ebx = 0u;  // 006A1AA6 xor ebx, ebx
    W32(c.esp + 0xE8u, c.edi);  // 006A1AA8 mov [esp+0xE8], edi
    W32(c.esp + 0x18u, c.edi);  // 006A1AAF mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006A1AB3 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.ebx);  // 006A1AB7 mov [esp+0x20], ebx
    c.edx = R32(0x921F94u);  // 006A1ABB mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x9F4u);  // 006A1AC1 mov eax, [edx+0x9F4]
    c.eax = c.eax + 1u;  // 006A1AC7 inc eax
    c.ecx = 0u;  // 006A1AC8 xor ecx, ecx
    c.esi = 0x1u;  // 006A1ACA mov esi, 0x01
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 006A1AD1 setnle cl
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A1AD4 mov byte ptr [esp+0xE8], 0x01
    c.eax = c.ecx;  // 006A1ADC mov eax, ecx
    if (c.eax == c.edi) goto loc_006A1BE7;  // 006A1AE0 jz 0x006A1BE7
loc_006A1AE6:
    Push(c, c.esi);  // 006A1AE6 push esi
    c.edx = c.esp + 0x34u;  // 006A1AE7 lea edx, [esp+0x34]
    Push(c, 0x816FC0u);  // 006A1AEB push 0x816FC0
    Push(c, c.edx);  // 006A1AF0 push edx
    CallAt(c, 0x0011A7D0, 0x006A1AF6);  // 006A1AF1 call 0x0011A7D0
    Push(c, 0x0u);  // 006A1AF6 push 0x00
    Push(c, 0x0u);  // 006A1AF8 push 0x00
    Push(c, 0x0u);  // 006A1AFA push 0x00
    Push(c, 0xD786B4Cu);  // 006A1AFC push 0xD786B4C
    Push(c, c.eax);  // 006A1B01 push eax
    W8(c.esp + 0x108u, uint8_t(0x2u));  // 006A1B02 mov byte ptr [esp+0x108], 0x02
    CallAt(c, R32(0x9221C4u), 0x006A1B10);  // 006A1B0A call [0x009221C4]
    c.ebp = c.eax;  // 006A1B10 mov ebp, eax
    c.eax = R32(c.esp + 0x5Cu);  // 006A1B12 mov eax, [esp+0x5C]
    c.esp = c.esp + 0x20u;  // 006A1B16 add esp, 0x20
    if (c.esi >= c.eax) {  // 006A1B1B jb 0x006A1B2E
        c.ecx = c.esi + 0x4u;  // 006A1B1D lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 006A1B20 push ecx
        c.edx = c.esi + 0x1u;  // 006A1B21 lea edx, [esi+0x01]
        Push(c, c.edx);  // 006A1B24 push edx
        c.ecx = c.esp + 0x3Cu;  // 006A1B25 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x006A1B2E);  // 006A1B29 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x34u);  // 006A1B2E mov eax, [esp+0x34]
    c.edi = c.eax + c.esi * 4;  // 006A1B32 lea edi, [eax+esi*4]
    c.eax = c.edi;  // 006A1B35 mov eax, edi
    c.ecx = c.esp + 0x30u;  // 006A1B37 lea ecx, [esp+0x30]
    W32(c.eax, c.ebp);  // 006A1B3B mov [eax], ebp
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A1B3D mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A1B4A);  // 006A1B45 call 0x0011D640
    if (c.esi < R32(c.esp + 0x3Cu)) {  // 006A1B4E jnb 0x006A1B54
        c.ecx = c.edi;  // 006A1B50 mov ecx, edi
        goto loc_006A1B6C;  // 006A1B52 jmp 0x006A1B6C
    }
    c.ecx = c.esi + 0x4u;  // 006A1B54 lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 006A1B57 push ecx
    c.edx = c.esi + 0x1u;  // 006A1B58 lea edx, [esi+0x01]
    Push(c, c.edx);  // 006A1B5B push edx
    c.ecx = c.esp + 0x3Cu;  // 006A1B5C lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x006A1B65);  // 006A1B60 call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 006A1B65 mov eax, [esp+0x34]
    c.ecx = c.eax + c.esi * 4;  // 006A1B69 lea ecx, [eax+esi*4]
loc_006A1B6C:
    c.edx = c.esp + 0x10u;  // 006A1B6C lea edx, [esp+0x10]
    Push(c, c.edx);  // 006A1B70 push edx
    CallAt(c, 0x00119E50, 0x006A1B76);  // 006A1B71 call 0x00119E50
    Push(c, 0x0u);  // 006A1B76 push 0x00
    Push(c, 0x0u);  // 006A1B78 push 0x00
    Push(c, 0x0u);  // 006A1B7A push 0x00
    Push(c, 0xD786B4Cu);  // 006A1B7C push 0xD786B4C
    Push(c, c.eax);  // 006A1B81 push eax
    W8(c.esp + 0xFCu, uint8_t(0x3u));  // 006A1B82 mov byte ptr [esp+0xFC], 0x03
    CallAt(c, R32(0x9221C4u), 0x006A1B90);  // 006A1B8A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A1B90 add esp, 0x14
    ua = c.esi; ub = c.ebx;
    c.edi = c.eax;  // 006A1B95 mov edi, eax
    if (ua >= ub) {  // 006A1B97 jb 0x006A1BAE
        c.ecx = c.esi + 0x4u;  // 006A1B99 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 006A1B9C push ecx
        c.edx = c.esi + 0x1u;  // 006A1B9D lea edx, [esi+0x01]
        Push(c, c.edx);  // 006A1BA0 push edx
        c.ecx = c.esp + 0x20u;  // 006A1BA1 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006A1BAA);  // 006A1BA5 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 006A1BAA mov ebx, [esp+0x20]
    }
    c.eax = R32(c.esp + 0x18u);  // 006A1BAE mov eax, [esp+0x18]
    c.eax = c.eax + c.esi * 4;  // 006A1BB2 lea eax, [eax+esi*4]
    c.ecx = c.esp + 0x10u;  // 006A1BB5 lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 006A1BB9 mov [eax], edi
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A1BBB mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A1BC8);  // 006A1BC3 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006A1BC8 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x9F4u);  // 006A1BCE mov eax, [ecx+0x9F4]
    c.esi = c.esi + 1u;  // 006A1BD4 inc esi
    c.eax = c.eax + 1u;  // 006A1BD5 inc eax
    c.edx = 0u;  // 006A1BD6 xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006A1BDA setl dl
    c.eax = c.edx;  // 006A1BDD mov eax, edx
    if (c.eax != 0) goto loc_006A1AE6;  // 006A1BE1 jnz 0x006A1AE6
loc_006A1BE7:
    Push(c, 0x83AECCu);  // 006A1BE7 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 006A1BEC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A1BF5);  // 006A1BF0 call 0x0011EB50
    ua = c.ebx; ub = 0x1u;
    W8(c.esp + 0xE8u, uint8_t(0x4u));  // 006A1BF8 mov byte ptr [esp+0xE8], 0x04
    if (ua <= ub) {  // 006A1C00 jnbe 0x006A1C13
        Push(c, 0x5u);  // 006A1C02 push 0x05
        Push(c, 0x2u);  // 006A1C04 push 0x02
        c.ecx = c.esp + 0x20u;  // 006A1C06 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006A1C0F);  // 006A1C0A call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 006A1C0F mov ebx, [esp+0x20]
    }
    c.edi = R32(c.esp + 0x18u);  // 006A1C13 mov edi, [esp+0x18]
    c.esi = c.edi + 0x4u;  // 006A1C17 lea esi, [edi+0x04]
    c.eax = c.esi;  // 006A1C1A mov eax, esi
    c.eax = R32(c.eax);  // 006A1C1C mov eax, [eax]
    Push(c, c.eax);  // 006A1C1E push eax
    c.ecx = c.esp + 0x44u;  // 006A1C1F lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006A1C23 push ecx
    CallAt(c, R32(0x922B20u), 0x006A1C2A);  // 006A1C24 call [0x00922B20]
    c.edx = R32(0x921F94u);  // 006A1C2A mov edx, [0x00921F94]
    c.ecx = R32(c.edx + 0x850u);  // 006A1C30 mov ecx, [edx+0x850]
    c.edx = R32(c.eax);  // 006A1C36 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 006A1C38 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x4u);  // 006A1C3C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A1C3F mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.edx);  // 006A1C42 mov [esp+0x30], edx
    c.edx = c.esp + 0x2Cu;  // 006A1C46 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006A1C4A push edx
    W32(c.esp + 0x38u, c.eax);  // 006A1C4B mov [esp+0x38], eax
    Push(c, 0xA065ABD9u);  // 006A1C4F push 0xA065ABD9
    c.eax = c.esp + 0x24u;  // 006A1C54 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006A1C58 push eax
    Push(c, c.ecx);  // 006A1C59 push ecx
    CallAt(c, R32(0x9222B4u), 0x006A1C60);  // 006A1C5A call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 006A1C60 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 006A1C63 lea ecx, [esp+0x14]
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A1C67 mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A1C74);  // 006A1C6F call 0x0011D640
    Push(c, 0x82DFEBu);  // 006A1C74 push 0x82DFEB
    c.ecx = c.esp + 0x14u;  // 006A1C79 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A1C82);  // 006A1C7D call 0x0011EB50
    Push(c, 0x83AECCu);  // 006A1C82 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 006A1C87 lea ecx, [esp+0x18]
    W8(c.esp + 0xECu, uint8_t(0x5u));  // 006A1C8B mov byte ptr [esp+0xEC], 0x05
    CallAt(c, 0x0011EB50, 0x006A1C98);  // 006A1C93 call 0x0011EB50
    ua = c.ebx; ub = 0x1u;
    W8(c.esp + 0xE8u, uint8_t(0x6u));  // 006A1C9B mov byte ptr [esp+0xE8], 0x06
    if (ua > ub) {  // 006A1CA3 jbe 0x006A1CA9
        c.eax = c.esi;  // 006A1CA5 mov eax, esi
        goto loc_006A1CC1;  // 006A1CA7 jmp 0x006A1CC1
    }
    Push(c, 0x5u);  // 006A1CA9 push 0x05
    Push(c, 0x2u);  // 006A1CAB push 0x02
    c.ecx = c.esp + 0x20u;  // 006A1CAD lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A1CB6);  // 006A1CB1 call 0x00015A90
    c.edi = R32(c.esp + 0x18u);  // 006A1CB6 mov edi, [esp+0x18]
    c.ebx = R32(c.esp + 0x20u);  // 006A1CBA mov ebx, [esp+0x20]
    c.eax = c.edi + 0x4u;  // 006A1CBE lea eax, [edi+0x04]
loc_006A1CC1:
    c.ecx = R32(c.eax);  // 006A1CC1 mov ecx, [eax]
    Push(c, c.ecx);  // 006A1CC3 push ecx
    c.edx = c.esp + 0x44u;  // 006A1CC4 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006A1CC8 push edx
    CallAt(c, R32(0x922B20u), 0x006A1CCF);  // 006A1CC9 call [0x00922B20]
    c.edx = R32(c.eax);  // 006A1CCF mov edx, [eax]
    c.ecx = R32(0x921F94u);  // 006A1CD1 mov ecx, [0x00921F94]
    c.ecx = R32(c.ecx + 0x850u);  // 006A1CD7 mov ecx, [ecx+0x850]
    W32(c.esp + 0x2Cu, c.edx);  // 006A1CDD mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x4u);  // 006A1CE1 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A1CE4 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.edx);  // 006A1CE7 mov [esp+0x30], edx
    c.edx = c.esp + 0x2Cu;  // 006A1CEB lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006A1CEF push edx
    W32(c.esp + 0x38u, c.eax);  // 006A1CF0 mov [esp+0x38], eax
    c.eax = c.esp + 0x1Cu;  // 006A1CF4 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006A1CF8 push eax
    c.edx = c.esp + 0x24u;  // 006A1CF9 lea edx, [esp+0x24]
    c.ecx = c.ecx + 1u;  // 006A1CFD inc ecx
    Push(c, c.edx);  // 006A1CFE push edx
    Push(c, c.ecx);  // 006A1CFF push ecx
    CallAt(c, R32(0x9222ACu), 0x006A1D06);  // 006A1D00 call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 006A1D06 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 006A1D09 lea ecx, [esp+0x14]
    W8(c.esp + 0xE8u, uint8_t(0x5u));  // 006A1D0D mov byte ptr [esp+0xE8], 0x05
    CallAt(c, 0x0011D640, 0x006A1D1A);  // 006A1D15 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006A1D1A lea ecx, [esp+0x10]
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A1D1E mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A1D2B);  // 006A1D26 call 0x0011D640
    Push(c, 0x82DFEBu);  // 006A1D2B push 0x82DFEB
    c.ecx = c.esp + 0x18u;  // 006A1D30 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A1D39);  // 006A1D34 call 0x0011EB50
    Push(c, 0x83AECCu);  // 006A1D39 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 006A1D3E lea ecx, [esp+0x14]
    W8(c.esp + 0xECu, uint8_t(0x7u));  // 006A1D42 mov byte ptr [esp+0xEC], 0x07
    CallAt(c, 0x0011EB50, 0x006A1D4F);  // 006A1D4A call 0x0011EB50
    ua = c.ebx; ub = 0x2u;
    W8(c.esp + 0xE8u, uint8_t(0x8u));  // 006A1D52 mov byte ptr [esp+0xE8], 0x08
    if (ua > ub) {  // 006A1D5A jbe 0x006A1D61
        c.eax = c.edi + 0x8u;  // 006A1D5C lea eax, [edi+0x08]
        goto loc_006A1D75;  // 006A1D5F jmp 0x006A1D75
    }
    Push(c, 0x6u);  // 006A1D61 push 0x06
    Push(c, 0x3u);  // 006A1D63 push 0x03
    c.ecx = c.esp + 0x20u;  // 006A1D65 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A1D6E);  // 006A1D69 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006A1D6E mov eax, [esp+0x18]
    c.eax = c.eax + 0x8u;  // 006A1D72 add eax, 0x08
loc_006A1D75:
    c.eax = R32(c.eax);  // 006A1D75 mov eax, [eax]
    Push(c, c.eax);  // 006A1D77 push eax
    c.ecx = c.esp + 0x44u;  // 006A1D78 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006A1D7C push ecx
    CallAt(c, R32(0x922B20u), 0x006A1D83);  // 006A1D7D call [0x00922B20]
    c.edx = R32(0x921F94u);  // 006A1D83 mov edx, [0x00921F94]
    c.ecx = R32(c.edx + 0x850u);  // 006A1D89 mov ecx, [edx+0x850]
    c.edx = R32(c.eax);  // 006A1D8F mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 006A1D91 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x4u);  // 006A1D95 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A1D98 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.edx);  // 006A1D9B mov [esp+0x30], edx
    c.edx = c.esp + 0x2Cu;  // 006A1D9F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006A1DA3 push edx
    W32(c.esp + 0x38u, c.eax);  // 006A1DA4 mov [esp+0x38], eax
    c.eax = c.esp + 0x20u;  // 006A1DA8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006A1DAC push eax
    c.edx = c.esp + 0x20u;  // 006A1DAD lea edx, [esp+0x20]
    c.ecx = c.ecx + 0x2u;  // 006A1DB1 add ecx, 0x02
    Push(c, c.edx);  // 006A1DB4 push edx
    Push(c, c.ecx);  // 006A1DB5 push ecx
    CallAt(c, R32(0x9222ACu), 0x006A1DBC);  // 006A1DB6 call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 006A1DBC add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006A1DBF lea ecx, [esp+0x10]
    W8(c.esp + 0xE8u, uint8_t(0x7u));  // 006A1DC3 mov byte ptr [esp+0xE8], 0x07
    CallAt(c, 0x0011D640, 0x006A1DD0);  // 006A1DCB call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006A1DD0 lea ecx, [esp+0x14]
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A1DD4 mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A1DE1);  // 006A1DDC call 0x0011D640
    Push(c, 0x82DFEBu);  // 006A1DE1 push 0x82DFEB
    c.ecx = c.esp + 0x18u;  // 006A1DE6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A1DEF);  // 006A1DEA call 0x0011EB50
    SetLow8(c.ebx, 0x9u);  // 006A1DEF mov bl, 0x09
    Push(c, 0x83AECCu);  // 006A1DF1 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 006A1DF6 lea ecx, [esp+0x14]
    W8(c.esp + 0xECu, uint8_t((c.ebx & 0xFF)));  // 006A1DFA mov byte ptr [esp+0xEC], bl
    CallAt(c, 0x0011EB50, 0x006A1E06);  // 006A1E01 call 0x0011EB50
    c.edi = R32(c.esp + 0x20u);  // 006A1E06 mov edi, [esp+0x20]
    ua = c.edi; ub = 0x3u;
    W8(c.esp + 0xE8u, uint8_t(0xAu));  // 006A1E0D mov byte ptr [esp+0xE8], 0x0A
    if (ua <= ub) {  // 006A1E15 jnbe 0x006A1E28
        Push(c, 0x7u);  // 006A1E17 push 0x07
        Push(c, 0x4u);  // 006A1E19 push 0x04
        c.ecx = c.esp + 0x20u;  // 006A1E1B lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006A1E24);  // 006A1E1F call 0x00015A90
        c.edi = R32(c.esp + 0x20u);  // 006A1E24 mov edi, [esp+0x20]
    }
    c.ebp = R32(c.esp + 0x18u);  // 006A1E28 mov ebp, [esp+0x18]
    c.eax = R32(c.ebp + 0xCu);  // 006A1E2C mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 006A1E2F push eax
    c.ecx = c.esp + 0x44u;  // 006A1E30 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006A1E34 push ecx
    CallAt(c, R32(0x922B20u), 0x006A1E3B);  // 006A1E35 call [0x00922B20]
    c.edx = R32(0x921F94u);  // 006A1E3B mov edx, [0x00921F94]
    c.ecx = R32(c.edx + 0x850u);  // 006A1E41 mov ecx, [edx+0x850]
    c.edx = R32(c.eax);  // 006A1E47 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 006A1E49 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x4u);  // 006A1E4D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A1E50 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.edx);  // 006A1E53 mov [esp+0x30], edx
    c.edx = c.esp + 0x2Cu;  // 006A1E57 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006A1E5B push edx
    W32(c.esp + 0x38u, c.eax);  // 006A1E5C mov [esp+0x38], eax
    c.eax = c.esp + 0x20u;  // 006A1E60 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006A1E64 push eax
    c.edx = c.esp + 0x20u;  // 006A1E65 lea edx, [esp+0x20]
    c.ecx = c.ecx + 0x3u;  // 006A1E69 add ecx, 0x03
    Push(c, c.edx);  // 006A1E6C push edx
    Push(c, c.ecx);  // 006A1E6D push ecx
    CallAt(c, R32(0x9222ACu), 0x006A1E74);  // 006A1E6E call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 006A1E74 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006A1E77 lea ecx, [esp+0x10]
    W8(c.esp + 0xE8u, uint8_t((c.ebx & 0xFF)));  // 006A1E7B mov byte ptr [esp+0xE8], bl
    CallAt(c, 0x0011D640, 0x006A1E87);  // 006A1E82 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006A1E87 lea ecx, [esp+0x14]
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A1E8B mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A1E98);  // 006A1E93 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 006A1E98 push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 006A1E9D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A1EA6);  // 006A1EA1 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006A1EA6 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006A1EAB mov eax, [eax+0x850]
    c.ecx = c.esp + 0x10u;  // 006A1EB1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006A1EB5 push ecx
    Push(c, c.eax);  // 006A1EB6 push eax
    W8(c.esp + 0xF0u, uint8_t(0xBu));  // 006A1EB7 mov byte ptr [esp+0xF0], 0x0B
    CallAt(c, R32(0x9222BCu), 0x006A1EC5);  // 006A1EBF call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A1EC5 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006A1EC8 lea ecx, [esp+0x10]
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A1ECC mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A1ED9);  // 006A1ED4 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 006A1ED9 push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 006A1EDE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A1EE7);  // 006A1EE2 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006A1EE7 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006A1EED mov eax, [edx+0x850]
    c.ecx = c.esp + 0x10u;  // 006A1EF3 lea ecx, [esp+0x10]
    c.eax = c.eax + 1u;  // 006A1EF7 inc eax
    Push(c, c.ecx);  // 006A1EF8 push ecx
    Push(c, c.eax);  // 006A1EF9 push eax
    W8(c.esp + 0xF0u, uint8_t(0xCu));  // 006A1EFA mov byte ptr [esp+0xF0], 0x0C
    CallAt(c, R32(0x9222BCu), 0x006A1F08);  // 006A1F02 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A1F08 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006A1F0B lea ecx, [esp+0x10]
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A1F0F mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A1F1C);  // 006A1F17 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 006A1F1C push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 006A1F21 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A1F2A);  // 006A1F25 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006A1F2A mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006A1F30 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x10u;  // 006A1F36 lea ecx, [esp+0x10]
    c.eax = c.eax + 0x2u;  // 006A1F3A add eax, 0x02
    Push(c, c.ecx);  // 006A1F3D push ecx
    Push(c, c.eax);  // 006A1F3E push eax
    W8(c.esp + 0xF0u, uint8_t(0xDu));  // 006A1F3F mov byte ptr [esp+0xF0], 0x0D
    CallAt(c, R32(0x9222BCu), 0x006A1F4D);  // 006A1F47 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A1F4D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006A1F50 lea ecx, [esp+0x10]
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A1F54 mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A1F61);  // 006A1F5C call 0x0011D640
    Push(c, 0x83AE6Cu);  // 006A1F61 push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 006A1F66 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A1F6F);  // 006A1F6A call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006A1F6F mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006A1F75 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x10u;  // 006A1F7B lea ecx, [esp+0x10]
    c.eax = c.eax + 0x3u;  // 006A1F7F add eax, 0x03
    Push(c, c.ecx);  // 006A1F82 push ecx
    Push(c, c.eax);  // 006A1F83 push eax
    W8(c.esp + 0xF0u, uint8_t(0xEu));  // 006A1F84 mov byte ptr [esp+0xF0], 0x0E
    CallAt(c, R32(0x9222BCu), 0x006A1F92);  // 006A1F8C call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A1F92 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006A1F95 lea ecx, [esp+0x10]
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A1F99 mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A1FA6);  // 006A1FA1 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A1FA6 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x9F4u);  // 006A1FAB mov ecx, [eax+0x9F4]
    c.edx = 0u;  // 006A1FB1 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 006A1FB5 setnle dl
    c.ecx = c.edx;  // 006A1FB8 mov ecx, edx
    if (c.ecx == 0) goto loc_006A257C;  // 006A1FBC jz 0x006A257C
    goto loc_006A1FC8;  // 006A1FC2 jmp 0x006A1FC8
loc_006A1FC4:
    c.edi = R32(c.esp + 0x20u);  // 006A1FC4 mov edi, [esp+0x20]
loc_006A1FC8:
    c.eax = R32(c.eax + 0x4u);  // 006A1FC8 mov eax, [eax+0x04]
    Push(c, 0x816FA8u);  // 006A1FCB push 0x816FA8
    Push(c, c.ecx);  // 006A1FD0 push ecx
    c.ecx = c.esp;  // 006A1FD1 mov ecx, esp
    c.ebx = 0x3u;  // 006A1FD3 mov ebx, 0x03
    W32(c.esp + 0x90u, c.esp);  // 006A1FD8 mov [esp+0x90], esp
    W32(c.ecx, c.eax);  // 006A1FDF mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006A1FE6);  // 006A1FE1 call 0x0011E750
    Push(c, 0x0u);  // 006A1FE6 push 0x00
    CallAt(c, 0x0011E540, 0x006A1FED);  // 006A1FE8 call 0x0011E540
    c.eax = R32(0x921F94u);  // 006A1FED mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x9F4u);  // 006A1FF2 mov ecx, [eax+0x9F4]
    c.esp = c.esp + 0xCu;  // 006A1FF8 add esp, 0x0C
    if (c.ecx == 0x2u) {  // 006A1FFE jnz 0x006A200E
        c.ecx = R32(0x922EC0u);  // 006A2000 mov ecx, [0x00922EC0]
        Push(c, c.ecx);  // 006A2006 push ecx
        Push(c, 0xA065ABD8u);  // 006A2007 push 0xA065ABD8
        goto loc_006A201F;  // 006A200C jmp 0x006A201F
    }
    if (c.ecx != 0x1u) goto loc_006A2034;  // 006A2011 jnz 0x006A2034
    c.edx = R32(0x922EC0u);  // 006A2013 mov edx, [0x00922EC0]
    Push(c, c.edx);  // 006A2019 push edx
    Push(c, 0xA065ABDBu);  // 006A201A push 0xA065ABDB
loc_006A201F:
    c.eax = R32(c.eax + 0x850u);  // 006A201F mov eax, [eax+0x850]
    Push(c, c.eax);  // 006A2025 push eax
    CallAt(c, R32(0x9222C4u), 0x006A202C);  // 006A2026 call [0x009222C4]
    c.eax = R32(0x921F94u);  // 006A202C mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 006A2031 add esp, 0x0C
loc_006A2034:
    c.ecx = R32(c.eax + 0x8D8u);  // 006A2034 mov ecx, [eax+0x8D8]
    ua = c.ecx; ub = 0x1u;
    c.esi = c.eax + 0x8D0u;  // 006A203D lea esi, [eax+0x8D0]
    if (ua <= ub) {  // 006A2043 jnbe 0x006A2055
        Push(c, 0x5u);  // 006A2045 push 0x05
        Push(c, 0x2u);  // 006A2047 push 0x02
        c.ecx = c.esi;  // 006A2049 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A2050);  // 006A204B call 0x0045CAD0
        c.eax = R32(0x921F94u);  // 006A2050 mov eax, [0x00921F94]
    }
    c.ecx = R32(c.esi);  // 006A2055 mov ecx, [esi]
    c.edx = R32(c.ecx + 0x4u);  // 006A2057 mov edx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 006A205A add ecx, 0x04
    if (c.edx != 0x1u) goto loc_006A21B4;  // 006A2060 jnz 0x006A21B4
    c.ecx = R32(c.eax + 0x8D8u);  // 006A2066 mov ecx, [eax+0x8D8]
    ua = c.ecx; ub = c.ebx;
    c.esi = c.eax + 0x8D0u;  // 006A206E lea esi, [eax+0x8D0]
    if (ua <= ub) {  // 006A2074 jnbe 0x006A2086
        Push(c, 0x7u);  // 006A2076 push 0x07
        Push(c, 0x4u);  // 006A2078 push 0x04
        c.ecx = c.esi;  // 006A207A mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A2081);  // 006A207C call 0x0045CAD0
        c.eax = R32(0x921F94u);  // 006A2081 mov eax, [0x00921F94]
    }
    c.ecx = R32(c.esi);  // 006A2086 mov ecx, [esi]
    c.edx = R32(c.ecx + 0xCu);  // 006A2088 mov edx, [ecx+0x0C]
    c.ecx = c.ecx + 0xCu;  // 006A208B add ecx, 0x0C
    if (c.edx == 0x1u) {  // 006A2091 jnz 0x006A20E4
        if (c.edi <= 0x2u) {  // 006A2096 jnbe 0x006A20AC
            Push(c, 0x6u);  // 006A2098 push 0x06
            Push(c, c.ebx);  // 006A209A push ebx
            c.ecx = c.esp + 0x20u;  // 006A209B lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x006A20A4);  // 006A209F call 0x00015A90
            c.ebp = R32(c.esp + 0x18u);  // 006A20A4 mov ebp, [esp+0x18]
            c.edi = R32(c.esp + 0x20u);  // 006A20A8 mov edi, [esp+0x20]
        }
        c.eax = R32(c.ebp + 0x8u);  // 006A20AC mov eax, [ebp+0x08]
        Push(c, c.eax);  // 006A20AF push eax
        c.ecx = c.esp + 0x90u;  // 006A20B0 lea ecx, [esp+0x90]
        Push(c, c.ecx);  // 006A20B7 push ecx
        CallAt(c, R32(0x922B20u), 0x006A20BE);  // 006A20B8 call [0x00922B20]
        c.edx = R32(c.eax);  // 006A20BE mov edx, [eax]
        W32(c.esp + 0x2Cu, c.edx);  // 006A20C0 mov [esp+0x2C], edx
        c.ecx = R32(c.eax + 0x4u);  // 006A20C4 mov ecx, [eax+0x04]
        W32(c.esp + 0x30u, c.ecx);  // 006A20C7 mov [esp+0x30], ecx
        c.edx = R32(c.eax + 0x8u);  // 006A20CB mov edx, [eax+0x08]
        c.eax = R32(0x921F94u);  // 006A20CE mov eax, [0x00921F94]
        c.ecx = c.esp + 0x2Cu;  // 006A20D3 lea ecx, [esp+0x2C]
        W32(c.esp + 0x34u, c.edx);  // 006A20D7 mov [esp+0x34], edx
        c.eax = R32(c.eax + 0x850u);  // 006A20DB mov eax, [eax+0x850]
        Push(c, c.ecx);  // 006A20E1 push ecx
        goto loc_006A2163;  // 006A20E2 jmp 0x006A2163
    }
    c.esi = c.eax + 0x8D0u;  // 006A20E4 lea esi, [eax+0x8D0]
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 006A20EE jnbe 0x006A20FA
        Push(c, 0x6u);  // 006A20F0 push 0x06
        Push(c, c.ebx);  // 006A20F2 push ebx
        c.ecx = c.esi;  // 006A20F3 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A20FA);  // 006A20F5 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006A20FA mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 006A20FC mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 006A20FF add eax, 0x08
    if (c.ecx != 0x1u) goto loc_006A216D;  // 006A2105 jnz 0x006A216D
    if (c.edi <= c.ebx) {  // 006A2109 jnbe 0x006A2120
        Push(c, 0x7u);  // 006A210B push 0x07
        Push(c, 0x4u);  // 006A210D push 0x04
        c.ecx = c.esp + 0x20u;  // 006A210F lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006A2118);  // 006A2113 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006A2118 mov ebp, [esp+0x18]
        c.edi = R32(c.esp + 0x20u);  // 006A211C mov edi, [esp+0x20]
    }
    c.edx = R32(c.ebp + 0xCu);  // 006A2120 mov edx, [ebp+0x0C]
    Push(c, c.edx);  // 006A2123 push edx
    c.eax = c.esp + 0xCCu;  // 006A2124 lea eax, [esp+0xCC]
    Push(c, c.eax);  // 006A212B push eax
    CallAt(c, R32(0x922B20u), 0x006A2132);  // 006A212C call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A2132 mov ecx, [eax]
    W32(c.esp + 0x84u, c.ecx);  // 006A2134 mov [esp+0x84], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A213B mov edx, [eax+0x04]
    c.ecx = R32(0x921F94u);  // 006A213E mov ecx, [0x00921F94]
    W32(c.esp + 0x88u, c.edx);  // 006A2144 mov [esp+0x88], edx
    c.eax = R32(c.eax + 0x8u);  // 006A214B mov eax, [eax+0x08]
    c.edx = c.esp + 0x84u;  // 006A214E lea edx, [esp+0x84]
    W32(c.esp + 0x8Cu, c.eax);  // 006A2155 mov [esp+0x8C], eax
    c.eax = R32(c.ecx + 0x850u);  // 006A215C mov eax, [ecx+0x850]
    Push(c, c.edx);  // 006A2162 push edx
loc_006A2163:
    Push(c, c.eax);  // 006A2163 push eax
    CallAt(c, R32(0x9222CCu), 0x006A216A);  // 006A2164 call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 006A216A add esp, 0x10
loc_006A216D:
    Push(c, 0x83AE34u);  // 006A216D push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 006A2172 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A217B);  // 006A2176 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006A217B mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006A2180 mov eax, [eax+0x850]
    c.ecx = c.esp + 0x10u;  // 006A2186 lea ecx, [esp+0x10]
    c.eax = c.eax + 1u;  // 006A218A inc eax
    Push(c, c.ecx);  // 006A218B push ecx
    Push(c, c.eax);  // 006A218C push eax
    W8(c.esp + 0xF0u, uint8_t(0xFu));  // 006A218D mov byte ptr [esp+0xF0], 0x0F
    CallAt(c, R32(0x9222BCu), 0x006A219B);  // 006A2195 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A219B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006A219E lea ecx, [esp+0x10]
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A21A2 mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A21AF);  // 006A21AA call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A21AF mov eax, [0x00921F94]
loc_006A21B4:
    c.ecx = R32(c.eax + 0x8D8u);  // 006A21B4 mov ecx, [eax+0x8D8]
    ua = c.ecx; ub = 0x2u;
    c.esi = c.eax + 0x8D0u;  // 006A21BD lea esi, [eax+0x8D0]
    if (ua <= ub) {  // 006A21C3 jnbe 0x006A21D4
        Push(c, 0x6u);  // 006A21C5 push 0x06
        Push(c, c.ebx);  // 006A21C7 push ebx
        c.ecx = c.esi;  // 006A21C8 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A21CF);  // 006A21CA call 0x0045CAD0
        c.eax = R32(0x921F94u);  // 006A21CF mov eax, [0x00921F94]
    }
    c.ecx = R32(c.esi);  // 006A21D4 mov ecx, [esi]
    c.edx = R32(c.ecx + 0x8u);  // 006A21D6 mov edx, [ecx+0x08]
    c.ecx = c.ecx + 0x8u;  // 006A21D9 add ecx, 0x08
    if (c.edx != 0x1u) goto loc_006A232C;  // 006A21DF jnz 0x006A232C
    c.ecx = R32(c.eax + 0x8D8u);  // 006A21E5 mov ecx, [eax+0x8D8]
    ua = c.ecx; ub = c.ebx;
    c.esi = c.eax + 0x8D0u;  // 006A21ED lea esi, [eax+0x8D0]
    if (ua <= ub) {  // 006A21F3 jnbe 0x006A2205
        Push(c, 0x7u);  // 006A21F5 push 0x07
        Push(c, 0x4u);  // 006A21F7 push 0x04
        c.ecx = c.esi;  // 006A21F9 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A2200);  // 006A21FB call 0x0045CAD0
        c.eax = R32(0x921F94u);  // 006A2200 mov eax, [0x00921F94]
    }
    c.ecx = R32(c.esi);  // 006A2205 mov ecx, [esi]
    c.edx = R32(c.ecx + 0xCu);  // 006A2207 mov edx, [ecx+0x0C]
    c.ecx = c.ecx + 0xCu;  // 006A220A add ecx, 0x0C
    if (c.edx == 0x1u) {  // 006A2210 jnz 0x006A2265
        if (c.edi <= 0x1u) {  // 006A2215 jnbe 0x006A222C
            Push(c, 0x5u);  // 006A2217 push 0x05
            Push(c, 0x2u);  // 006A2219 push 0x02
            c.ecx = c.esp + 0x20u;  // 006A221B lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x006A2224);  // 006A221F call 0x00015A90
            c.ebp = R32(c.esp + 0x18u);  // 006A2224 mov ebp, [esp+0x18]
            c.edi = R32(c.esp + 0x20u);  // 006A2228 mov edi, [esp+0x20]
        }
        c.edx = R32(c.ebp + 0x4u);  // 006A222C mov edx, [ebp+0x04]
        Push(c, c.edx);  // 006A222F push edx
        c.eax = c.esp + 0xB4u;  // 006A2230 lea eax, [esp+0xB4]
        Push(c, c.eax);  // 006A2237 push eax
        CallAt(c, R32(0x922B20u), 0x006A223E);  // 006A2238 call [0x00922B20]
        c.ecx = R32(c.eax);  // 006A223E mov ecx, [eax]
        W32(c.esp + 0x6Cu, c.ecx);  // 006A2240 mov [esp+0x6C], ecx
        c.edx = R32(c.eax + 0x4u);  // 006A2244 mov edx, [eax+0x04]
        c.ecx = R32(0x921F94u);  // 006A2247 mov ecx, [0x00921F94]
        W32(c.esp + 0x70u, c.edx);  // 006A224D mov [esp+0x70], edx
        c.eax = R32(c.eax + 0x8u);  // 006A2251 mov eax, [eax+0x08]
        c.edx = c.esp + 0x6Cu;  // 006A2254 lea edx, [esp+0x6C]
        W32(c.esp + 0x74u, c.eax);  // 006A2258 mov [esp+0x74], eax
        c.eax = R32(c.ecx + 0x850u);  // 006A225C mov eax, [ecx+0x850]
        Push(c, c.edx);  // 006A2262 push edx
        goto loc_006A22D8;  // 006A2263 jmp 0x006A22D8
    }
    c.esi = c.eax + 0x8D0u;  // 006A2265 lea esi, [eax+0x8D0]
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 006A226F jnbe 0x006A227C
        Push(c, 0x5u);  // 006A2271 push 0x05
        Push(c, 0x2u);  // 006A2273 push 0x02
        c.ecx = c.esi;  // 006A2275 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A227C);  // 006A2277 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006A227C mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 006A227E mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 006A2281 add eax, 0x04
    if (c.ecx != 0x1u) goto loc_006A22E2;  // 006A2287 jnz 0x006A22E2
    if (c.edi <= c.ebx) {  // 006A228B jnbe 0x006A22A2
        Push(c, 0x7u);  // 006A228D push 0x07
        Push(c, 0x4u);  // 006A228F push 0x04
        c.ecx = c.esp + 0x20u;  // 006A2291 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006A229A);  // 006A2295 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006A229A mov ebp, [esp+0x18]
        c.edi = R32(c.esp + 0x20u);  // 006A229E mov edi, [esp+0x20]
    }
    c.eax = R32(c.ebp + 0xCu);  // 006A22A2 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 006A22A5 push eax
    c.ecx = c.esp + 0x9Cu;  // 006A22A6 lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 006A22AD push ecx
    CallAt(c, R32(0x922B20u), 0x006A22B4);  // 006A22AE call [0x00922B20]
    c.edx = R32(c.eax);  // 006A22B4 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 006A22B6 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 006A22BA mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 006A22BD mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 006A22C1 mov edx, [eax+0x08]
    c.eax = R32(0x921F94u);  // 006A22C4 mov eax, [0x00921F94]
    c.ecx = c.esp + 0x54u;  // 006A22C9 lea ecx, [esp+0x54]
    W32(c.esp + 0x5Cu, c.edx);  // 006A22CD mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x850u);  // 006A22D1 mov eax, [eax+0x850]
    Push(c, c.ecx);  // 006A22D7 push ecx
loc_006A22D8:
    Push(c, c.eax);  // 006A22D8 push eax
    CallAt(c, R32(0x9222CCu), 0x006A22DF);  // 006A22D9 call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 006A22DF add esp, 0x10
loc_006A22E2:
    Push(c, 0x83AE34u);  // 006A22E2 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 006A22E7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A22F0);  // 006A22EB call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006A22F0 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006A22F6 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x14u;  // 006A22FC lea ecx, [esp+0x14]
    c.eax = c.eax + 0x2u;  // 006A2300 add eax, 0x02
    Push(c, c.ecx);  // 006A2303 push ecx
    Push(c, c.eax);  // 006A2304 push eax
    W8(c.esp + 0xF0u, uint8_t(0x10u));  // 006A2305 mov byte ptr [esp+0xF0], 0x10
    CallAt(c, R32(0x9222BCu), 0x006A2313);  // 006A230D call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A2313 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006A2316 lea ecx, [esp+0x14]
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A231A mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A2327);  // 006A2322 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A2327 mov eax, [0x00921F94]
loc_006A232C:
    c.ecx = R32(c.eax + 0x8D8u);  // 006A232C mov ecx, [eax+0x8D8]
    ua = c.ecx; ub = c.ebx;
    c.esi = c.eax + 0x8D0u;  // 006A2334 lea esi, [eax+0x8D0]
    if (ua <= ub) {  // 006A233A jnbe 0x006A234C
        Push(c, 0x7u);  // 006A233C push 0x07
        Push(c, 0x4u);  // 006A233E push 0x04
        c.ecx = c.esi;  // 006A2340 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A2347);  // 006A2342 call 0x0045CAD0
        c.eax = R32(0x921F94u);  // 006A2347 mov eax, [0x00921F94]
    }
    c.ecx = R32(c.esi);  // 006A234C mov ecx, [esi]
    c.edx = R32(c.ecx + 0xCu);  // 006A234E mov edx, [ecx+0x0C]
    c.ecx = c.ecx + 0xCu;  // 006A2351 add ecx, 0x0C
    if (c.edx != 0x1u) goto loc_006A249F;  // 006A2357 jnz 0x006A249F
    c.ecx = R32(c.eax + 0x8D8u);  // 006A235D mov ecx, [eax+0x8D8]
    ua = c.ecx; ub = 0x2u;
    c.esi = c.eax + 0x8D0u;  // 006A2366 lea esi, [eax+0x8D0]
    if (ua <= ub) {  // 006A236C jnbe 0x006A237D
        Push(c, 0x6u);  // 006A236E push 0x06
        Push(c, c.ebx);  // 006A2370 push ebx
        c.ecx = c.esi;  // 006A2371 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A2378);  // 006A2373 call 0x0045CAD0
        c.eax = R32(0x921F94u);  // 006A2378 mov eax, [0x00921F94]
    }
    c.ecx = R32(c.esi);  // 006A237D mov ecx, [esi]
    c.edx = R32(c.ecx + 0x8u);  // 006A237F mov edx, [ecx+0x08]
    c.ecx = c.ecx + 0x8u;  // 006A2382 add ecx, 0x08
    if (c.edx == 0x1u) {  // 006A2388 jnz 0x006A23D9
        if (c.edi <= 0x1u) {  // 006A238D jnbe 0x006A23A0
            Push(c, 0x5u);  // 006A238F push 0x05
            Push(c, 0x2u);  // 006A2391 push 0x02
            c.ecx = c.esp + 0x20u;  // 006A2393 lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x006A239C);  // 006A2397 call 0x00015A90
            c.ebp = R32(c.esp + 0x18u);  // 006A239C mov ebp, [esp+0x18]
        }
        c.edx = R32(c.ebp + 0x4u);  // 006A23A0 mov edx, [ebp+0x04]
        Push(c, c.edx);  // 006A23A3 push edx
        c.eax = c.esp + 0xA8u;  // 006A23A4 lea eax, [esp+0xA8]
        Push(c, c.eax);  // 006A23AB push eax
        CallAt(c, R32(0x922B20u), 0x006A23B2);  // 006A23AC call [0x00922B20]
        c.ecx = R32(c.eax);  // 006A23B2 mov ecx, [eax]
        W32(c.esp + 0x60u, c.ecx);  // 006A23B4 mov [esp+0x60], ecx
        c.edx = R32(c.eax + 0x4u);  // 006A23B8 mov edx, [eax+0x04]
        c.ecx = R32(0x921F94u);  // 006A23BB mov ecx, [0x00921F94]
        W32(c.esp + 0x64u, c.edx);  // 006A23C1 mov [esp+0x64], edx
        c.eax = R32(c.eax + 0x8u);  // 006A23C5 mov eax, [eax+0x08]
        c.edx = c.esp + 0x60u;  // 006A23C8 lea edx, [esp+0x60]
        W32(c.esp + 0x68u, c.eax);  // 006A23CC mov [esp+0x68], eax
        c.eax = R32(c.ecx + 0x850u);  // 006A23D0 mov eax, [ecx+0x850]
        Push(c, c.edx);  // 006A23D6 push edx
        goto loc_006A244B;  // 006A23D7 jmp 0x006A244B
    }
    c.esi = c.eax + 0x8D0u;  // 006A23D9 lea esi, [eax+0x8D0]
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 006A23E3 jnbe 0x006A23F0
        Push(c, 0x5u);  // 006A23E5 push 0x05
        Push(c, 0x2u);  // 006A23E7 push 0x02
        c.ecx = c.esi;  // 006A23E9 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A23F0);  // 006A23EB call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006A23F0 mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 006A23F2 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 006A23F5 add eax, 0x04
    if (c.ecx != 0x1u) goto loc_006A2455;  // 006A23FB jnz 0x006A2455
    if (c.edi <= 0x2u) {  // 006A2400 jnbe 0x006A2412
        Push(c, 0x6u);  // 006A2402 push 0x06
        Push(c, c.ebx);  // 006A2404 push ebx
        c.ecx = c.esp + 0x20u;  // 006A2405 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006A240E);  // 006A2409 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006A240E mov ebp, [esp+0x18]
    }
    c.eax = R32(c.ebp + 0x8u);  // 006A2412 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 006A2415 push eax
    c.ecx = c.esp + 0xC0u;  // 006A2416 lea ecx, [esp+0xC0]
    Push(c, c.ecx);  // 006A241D push ecx
    CallAt(c, R32(0x922B20u), 0x006A2424);  // 006A241E call [0x00922B20]
    c.edx = R32(c.eax);  // 006A2424 mov edx, [eax]
    W32(c.esp + 0x78u, c.edx);  // 006A2426 mov [esp+0x78], edx
    c.ecx = R32(c.eax + 0x4u);  // 006A242A mov ecx, [eax+0x04]
    W32(c.esp + 0x7Cu, c.ecx);  // 006A242D mov [esp+0x7C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006A2431 mov edx, [eax+0x08]
    c.eax = R32(0x921F94u);  // 006A2434 mov eax, [0x00921F94]
    c.ecx = c.esp + 0x78u;  // 006A2439 lea ecx, [esp+0x78]
    W32(c.esp + 0x80u, c.edx);  // 006A243D mov [esp+0x80], edx
    c.eax = R32(c.eax + 0x850u);  // 006A2444 mov eax, [eax+0x850]
    Push(c, c.ecx);  // 006A244A push ecx
loc_006A244B:
    Push(c, c.eax);  // 006A244B push eax
    CallAt(c, R32(0x9222CCu), 0x006A2452);  // 006A244C call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 006A2452 add esp, 0x10
loc_006A2455:
    Push(c, 0x83AE34u);  // 006A2455 push 0x83AE34
    c.ecx = c.esp + 0x34u;  // 006A245A lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x006A2463);  // 006A245E call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006A2463 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006A2469 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x30u;  // 006A246F lea ecx, [esp+0x30]
    c.eax = c.eax + 0x3u;  // 006A2473 add eax, 0x03
    Push(c, c.ecx);  // 006A2476 push ecx
    Push(c, c.eax);  // 006A2477 push eax
    W8(c.esp + 0xF0u, uint8_t(0x11u));  // 006A2478 mov byte ptr [esp+0xF0], 0x11
    CallAt(c, R32(0x9222BCu), 0x006A2486);  // 006A2480 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A2486 add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 006A2489 lea ecx, [esp+0x30]
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A248D mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A249A);  // 006A2495 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A249A mov eax, [0x00921F94]
loc_006A249F:
    c.esi = 0x1u;  // 006A249F mov esi, 0x01
    goto loc_006A24B0;  // 006A24A4 jmp 0x006A24B0
loc_006A24B0:
    c.ecx = R32(c.eax + 0x8D8u);  // 006A24B0 mov ecx, [eax+0x8D8]
    ua = c.esi; ub = c.ecx;
    c.edi = c.eax + 0x8D0u;  // 006A24B8 lea edi, [eax+0x8D0]
    if (ua >= ub) {  // 006A24BE jb 0x006A24D4
        c.eax = c.esi + 0x1u;  // 006A24C0 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006A24C3 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006A24C6 push ecx
        Push(c, c.eax);  // 006A24C7 push eax
        c.ecx = c.edi;  // 006A24C8 mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x006A24CF);  // 006A24CA call 0x0045CAD0
        c.eax = R32(0x921F94u);  // 006A24CF mov eax, [0x00921F94]
    }
    c.edx = R32(c.edi);  // 006A24D4 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 006A24D6 lea ecx, [edx+esi*4]
    if (R32(c.ecx) != 0x0u) {  // 006A24DC jz 0x006A24ED
        c.esi = c.esi + 1u;  // 006A24DE inc esi
        c.ecx = 0u;  // 006A24DF xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.esi) < int32_t(0x4u)) ? 1u : 0u);  // 006A24E4 setl cl
        if (c.ecx != 0) goto loc_006A24B0;  // 006A24E9 jnz 0x006A24B0
        goto loc_006A2565;  // 006A24EB jmp 0x006A2565
    }
    if (c.esi >= R32(c.esp + 0x20u)) {  // 006A24F1 jb 0x006A2508
        c.eax = c.esi + 0x4u;  // 006A24F3 lea eax, [esi+0x04]
        Push(c, c.eax);  // 006A24F6 push eax
        c.ecx = c.esi + 0x1u;  // 006A24F7 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006A24FA push ecx
        c.ecx = c.esp + 0x20u;  // 006A24FB lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006A2504);  // 006A24FF call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006A2504 mov ebp, [esp+0x18]
    }
    c.edx = R32(c.ebp + c.esi * 4);  // 006A2508 mov edx, [ebp+esi*4]
    c.eax = c.ebp + c.esi * 4;  // 006A250C lea eax, [ebp+esi*4]
    Push(c, c.edx);  // 006A2510 push edx
    c.eax = c.esp + 0xD8u;  // 006A2511 lea eax, [esp+0xD8]
    Push(c, c.eax);  // 006A2518 push eax
    CallAt(c, R32(0x922B20u), 0x006A251F);  // 006A2519 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A251F mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 006A2521 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A2525 mov edx, [eax+0x04]
    c.ecx = R32(0x921F94u);  // 006A2528 mov ecx, [0x00921F94]
    W32(c.esp + 0x4Cu, c.edx);  // 006A252E mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 006A2532 mov eax, [eax+0x08]
    c.edx = c.esp + 0x48u;  // 006A2535 lea edx, [esp+0x48]
    W32(c.esp + 0x50u, c.eax);  // 006A2539 mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x850u);  // 006A253D mov eax, [ecx+0x850]
    Push(c, c.edx);  // 006A2543 push edx
    Push(c, c.eax);  // 006A2544 push eax
    CallAt(c, R32(0x9222CCu), 0x006A254B);  // 006A2545 call [0x009222CC]
    c.eax = R32(0x921F94u);  // 006A254B mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006A2550 mov eax, [eax+0x850]
    Push(c, c.eax);  // 006A2556 push eax
    CallAt(c, R32(0x9222D4u), 0x006A255D);  // 006A2557 call [0x009222D4]
    c.eax = R32(0x921F94u);  // 006A255D mov eax, [0x00921F94]
    c.esp = c.esp + 0x14u;  // 006A2562 add esp, 0x14
loc_006A2565:
    c.ecx = R32(c.eax + 0x9F4u);  // 006A2565 mov ecx, [eax+0x9F4]
    c.edx = 0u;  // 006A256B xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 006A256F setnle dl
    c.ecx = c.edx;  // 006A2572 mov ecx, edx
    if (c.ecx != 0) goto loc_006A1FC4;  // 006A2576 jnz 0x006A1FC4
loc_006A257C:
    ua = c.ebp;
    W8(c.esp + 0xE8u, uint8_t(0x0u));  // 006A257E mov byte ptr [esp+0xE8], 0x00
    if (ua != 0) {  // 006A2586 jz 0x006A2591
        Push(c, c.ebp);  // 006A2588 push ebp
        CallAt(c, 0x002F5E10, 0x006A258E);  // 006A2589 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A258E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x34u);  // 006A2591 mov eax, [esp+0x34]
    ua = c.eax;
    W32(c.esp + 0xE8u, 0xFFFFFFFFu);  // 006A2597 mov dword ptr [esp+0xE8], 0xFFFFFFFF
    if (ua != 0) {  // 006A25A2 jz 0x006A25AD
        Push(c, c.eax);  // 006A25A4 push eax
        CallAt(c, 0x002F5E10, 0x006A25AA);  // 006A25A5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A25AA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xE0u);  // 006A25AD mov ecx, [esp+0xE0]
    c.edi = Pop(c);  // 006A25B4 pop edi
    c.esi = Pop(c);  // 006A25B5 pop esi
    c.ebp = Pop(c);  // 006A25B6 pop ebp
    W32(c.fs_base, c.ecx);  // 006A25B7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A25BE pop ebx
    c.esp = c.esp + 0xDCu;  // 006A25BF add esp, 0xDC
    return Ret(c);  // 006A25C5 ret
}

// BroLvl_omaha_beach_Event8dEliminateOfficers (006A2F90): calls the script interface's GScr_GetEntArray ("officers_start"), ScrWait_NotifyName ("trigger"), ScrCall_SendGameMessageBoldCStr_LIBEATOR (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SpawnVehicle ("willyjeep", "jeep_officer", "v_willysjeep"), the script interface's GScr_GetVehicleNode ("targetname", "jeep_start"), the script interface's GScr_Vehicle_AttachPath, Scr_GetEntArray ("officers"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), the script interface's ScrActor_SetInt_7e8, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, DynArray_Resize, the script interface's ScrEnt_SetHealth, DynArray_Resize ("axis"), the script interface's ScrSentient_SetTeam, the script interface's ScrSentient_SetInt_30, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("coward"), the script interface's GScr_ForceSpawn, Scr_Wait, the script interface's ScrActor_SetInt_7e8, the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("player_fired"), Scr_Wait, ScrCall_ScrEnt_GetTargetname ("target"), the script interface's GScr_GetNode, the script interface's GScr_SetGoalPosFromNode, the script interface's ScrActor_SetFloat_7e4, the script interface's ScrActor_SetInt_1308, Scr_Wait, the script interface's GScr_GetEntArray ("window_guy"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("goal"), the script interface's GScr_GetTagOrigin ("tag_driver"), the script interface's GScr_GetTagAngles ("tag_driver"), the script interface's GScr_LinkToTagWithOffset ("tag_driver"), the script interface's GScr_ActorTryTeleport, Scr_Wait, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_IsAlive, ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_Free (2 times); sets to 1 the byte +0x7C of an object it holds (the level object for a notify); threads of BroLvl_omaha_beach_CheckStance; in an SEH frame, its script strings released
void BroLvl_omaha_beach_Event8dEliminateOfficers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A2F90 push 0xFFFFFFFF
    Push(c, 0x35C9A4u);  // 006A2F92 push 0x35C9A4
    c.eax = R32(c.fs_base);  // 006A2F97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A2F9D push eax
    W32(c.fs_base, c.esp);  // 006A2F9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 006A2FA5 sub esp, 0x64
    Push(c, c.ebx);  // 006A2FA8 push ebx
    Push(c, c.ebp);  // 006A2FA9 push ebp
    Push(c, c.esi);  // 006A2FAA push esi
    Push(c, c.edi);  // 006A2FAB push edi
    Push(c, 0x817104u);  // 006A2FAC push 0x817104
    c.ecx = c.esp + 0x14u;  // 006A2FB1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A2FBA);  // 006A2FB5 call 0x0011EB50
    c.ebx = 0u;  // 006A2FBA xor ebx, ebx
    Push(c, c.ebx);  // 006A2FBC push ebx
    Push(c, c.ebx);  // 006A2FBD push ebx
    Push(c, c.ebx);  // 006A2FBE push ebx
    c.eax = c.esp + 0x1Cu;  // 006A2FBF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006A2FC3 push 0xD786B4C
    Push(c, c.eax);  // 006A2FC8 push eax
    W32(c.esp + 0x90u, c.ebx);  // 006A2FC9 mov [esp+0x90], ebx
    CallAt(c, R32(0x9221C4u), 0x006A2FD6);  // 006A2FD0 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006A2FD6 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006A2FD9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A2FDC lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006A2FE0 mov esi, eax
    W32(c.esp + 0x7Cu, c.ebp);  // 006A2FE2 mov [esp+0x7C], ebp
    CallAt(c, 0x0011D640, 0x006A2FEB);  // 006A2FE6 call 0x0011D640
    Push(c, 0x83AA58u);  // 006A2FEB push 0x83AA58
    Push(c, c.ecx);  // 006A2FF0 push ecx
    c.eax = c.esp;  // 006A2FF1 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006A2FF3 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006A2FF7 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A2FFE);  // 006A2FF9 call 0x0011E750
    Push(c, 0x8170E8u);  // 006A2FFE push 0x8170E8
    CallAt(c, 0x005B45B0, 0x006A3008);  // 006A3003 call 0x005B45B0
    Push(c, 0x8170B8u);  // 006A3008 push 0x8170B8
    CallAt(c, 0x005B45B0, 0x006A3012);  // 006A300D call 0x005B45B0
    c.eax = R32(0x921F94u);  // 006A3012 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006A3017 add esp, 0x10
    if (c.eax != c.ebx) {  // 006A301C jz 0x006A3023
        c.eax = c.eax + 0x4u;  // 006A301E add eax, 0x04
        goto loc_006A3025;  // 006A3021 jmp 0x006A3025
    }
    c.eax = 0u;  // 006A3023 xor eax, eax
loc_006A3025:
    c.esi = R32(c.eax);  // 006A3025 mov esi, [eax]
    Push(c, 0xCu);  // 006A3027 push 0x0C
    CallAt(c, R32(0x922928u), 0x006A302F);  // 006A3029 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A302F add esp, 0x04
    if (c.eax != c.ebx) {  // 006A3034 jz 0x006A3048
        W32(c.eax, 0x7F5BA0u);  // 006A3036 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x695970u);  // 006A303C mov dword ptr [eax+0x04], 0x695970
        W32(c.eax + 0x8u, c.esi);  // 006A3043 mov [eax+0x08], esi
        goto loc_006A304A;  // 006A3046 jmp 0x006A304A
    }
    c.eax = 0u;  // 006A3048 xor eax, eax
loc_006A304A:
    Push(c, c.ebx);  // 006A304A push ebx
    Push(c, c.eax);  // 006A304B push eax
    Push(c, c.esi);  // 006A304C push esi
    Push(c, c.ebx);  // 006A304D push ebx
    Push(c, c.ebx);  // 006A304E push ebx
    Push(c, c.ebx);  // 006A304F push ebx
    CallAt(c, R32(0x92216Cu), 0x006A3056);  // 006A3050 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006A3056 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006A305B add esp, 0x18
    if (c.eax != c.ebx) {  // 006A3060 jz 0x006A3067
        c.eax = c.eax + 0x4u;  // 006A3062 add eax, 0x04
        goto loc_006A3069;  // 006A3065 jmp 0x006A3069
    }
    c.eax = 0u;  // 006A3067 xor eax, eax
loc_006A3069:
    c.esi = R32(c.eax);  // 006A3069 mov esi, [eax]
    Push(c, 0xCu);  // 006A306B push 0x0C
    CallAt(c, R32(0x922928u), 0x006A3073);  // 006A306D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A3073 add esp, 0x04
    if (c.eax != c.ebx) {  // 006A3078 jz 0x006A308C
        W32(c.eax, 0x7F5BA0u);  // 006A307A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69B470u);  // 006A3080 mov dword ptr [eax+0x04], 0x69B470
        W32(c.eax + 0x8u, c.esi);  // 006A3087 mov [eax+0x08], esi
        goto loc_006A308E;  // 006A308A jmp 0x006A308E
    }
    c.eax = 0u;  // 006A308C xor eax, eax
loc_006A308E:
    Push(c, c.ebx);  // 006A308E push ebx
    Push(c, c.eax);  // 006A308F push eax
    Push(c, c.esi);  // 006A3090 push esi
    Push(c, c.ebx);  // 006A3091 push ebx
    Push(c, c.ebx);  // 006A3092 push ebx
    Push(c, c.ebx);  // 006A3093 push ebx
    CallAt(c, R32(0x92216Cu), 0x006A309A);  // 006A3094 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006A309A add esp, 0x18
    Push(c, 0x7F4948u);  // 006A309D push 0x7F4948
    c.ecx = c.esp + 0x1Cu;  // 006A30A2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A30AB);  // 006A30A6 call 0x0011EB50
    Push(c, 0x8170A8u);  // 006A30AB push 0x8170A8
    c.ecx = c.esp + 0x18u;  // 006A30B0 lea ecx, [esp+0x18]
    W32(c.esp + 0x80u, 0x1u);  // 006A30B4 mov dword ptr [esp+0x80], 0x01
    CallAt(c, 0x0011EB50, 0x006A30C4);  // 006A30BF call 0x0011EB50
    Push(c, 0x7F8294u);  // 006A30C4 push 0x7F8294
    c.ecx = c.esp + 0x14u;  // 006A30C9 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 006A30CD mov byte ptr [esp+0x80], 0x02
    CallAt(c, 0x0011EB50, 0x006A30DA);  // 006A30D5 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006A30DA xorps xmm0, xmm0
    Push(c, c.ebx);  // 006A30DD push ebx
    c.ecx = c.esp + 0x48u;  // 006A30DE lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006A30E2 push ecx
    c.edx = c.esp + 0x34u;  // 006A30E3 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006A30E7 push edx
    c.eax = c.esp + 0x24u;  // 006A30E8 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006A30EC push eax
    c.ecx = c.esp + 0x24u;  // 006A30ED lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006A30F1 push ecx
    c.edx = c.esp + 0x24u;  // 006A30F2 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006A30F6 push edx
    W8(c.esp + 0x94u, uint8_t(0x3u));  // 006A30F7 mov byte ptr [esp+0x94], 0x03
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 006A30FF movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006A3105 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 006A310B movss [esp+0x64], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006A3111 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006A3117 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006A311D movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222FCu), 0x006A3129);  // 006A3123 call [0x009222FC]
    c.edi = c.eax;  // 006A3129 mov edi, eax
    c.esp = c.esp + 0x18u;  // 006A312B add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006A312E lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 006A3132 mov [esp+0x28], edi
    W8(c.esp + 0x7Cu, uint8_t(0x2u));  // 006A3136 mov byte ptr [esp+0x7C], 0x02
    CallAt(c, 0x0011D640, 0x006A3140);  // 006A313B call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006A3140 lea ecx, [esp+0x14]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 006A3144 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x006A314E);  // 006A3149 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006A314E lea ecx, [esp+0x18]
    W32(c.esp + 0x7Cu, c.ebp);  // 006A3152 mov [esp+0x7C], ebp
    CallAt(c, 0x0011D640, 0x006A315B);  // 006A3156 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006A315B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006A3160 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A3169);  // 006A3164 call 0x0011EB50
    Push(c, 0x812328u);  // 006A3169 push 0x812328
    c.ecx = c.esp + 0x1Cu;  // 006A316E lea ecx, [esp+0x1C]
    W32(c.esp + 0x80u, 0x4u);  // 006A3172 mov dword ptr [esp+0x80], 0x04
    CallAt(c, 0x0011EB50, 0x006A3182);  // 006A317D call 0x0011EB50
    Push(c, c.ebx);  // 006A3182 push ebx
    Push(c, c.ebx);  // 006A3183 push ebx
    c.eax = c.esp + 0x1Cu;  // 006A3184 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006A3188 push eax
    c.ecx = c.esp + 0x24u;  // 006A3189 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006A318D push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x5u));  // 006A318E mov byte ptr [esp+0x8C], 0x05
    CallAt(c, R32(0x9221D0u), 0x006A319C);  // 006A3196 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006A319C add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006A319F lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.eax);  // 006A31A3 mov [esp+0x24], eax
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 006A31A7 mov byte ptr [esp+0x7C], 0x04
    CallAt(c, 0x0011D640, 0x006A31B1);  // 006A31AC call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006A31B1 lea ecx, [esp+0x14]
    W32(c.esp + 0x7Cu, c.ebp);  // 006A31B5 mov [esp+0x7C], ebp
    CallAt(c, 0x0011D640, 0x006A31BE);  // 006A31B9 call 0x0011D640
    c.edx = c.esp + 0x24u;  // 006A31BE lea edx, [esp+0x24]
    Push(c, c.edx);  // 006A31C2 push edx
    Push(c, c.edi);  // 006A31C3 push edi
    CallAt(c, R32(0x92287Cu), 0x006A31CA);  // 006A31C4 call [0x0092287C]
    c.esp = c.esp + 0x8u;  // 006A31CA add esp, 0x08
    W32(c.esp + 0x38u, c.ebx);  // 006A31CD mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 006A31D1 mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 006A31D5 mov [esp+0x40], ebx
    W32(c.esp + 0x7Cu, 0x6u);  // 006A31D9 mov dword ptr [esp+0x7C], 0x06
    W32(c.esp + 0x2Cu, c.ebx);  // 006A31E1 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 006A31E5 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006A31E9 mov [esp+0x34], ebx
    Push(c, 0x81709Cu);  // 006A31ED push 0x81709C
    c.ecx = c.esp + 0x1Cu;  // 006A31F2 lea ecx, [esp+0x1C]
    W8(c.esp + 0x80u, uint8_t(0x7u));  // 006A31F6 mov byte ptr [esp+0x80], 0x07
    CallAt(c, 0x0011EB50, 0x006A3203);  // 006A31FE call 0x0011EB50
    Push(c, c.ebx);  // 006A3203 push ebx
    c.ecx = c.esp + 0x3Cu;  // 006A3204 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006A3208 push ecx
    c.eax = 0xD786B4Cu;  // 006A3209 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006A320E push eax
    c.edx = c.esp + 0x24u;  // 006A320F lea edx, [esp+0x24]
    Push(c, c.edx);  // 006A3213 push edx
    W8(c.esp + 0x8Cu, uint8_t(0x8u));  // 006A3214 mov byte ptr [esp+0x8C], 0x08
    CallAt(c, 0x0011F5D0, 0x006A3221);  // 006A321C call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A3221 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006A3224 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 006A3228 mov byte ptr [esp+0x7C], 0x07
    CallAt(c, 0x0011D640, 0x006A3232);  // 006A322D call 0x0011D640
    c.eax = R32(c.esp + 0x40u);  // 006A3232 mov eax, [esp+0x40]
    c.ecx = R32(0x921F94u);  // 006A3236 mov ecx, [0x00921F94]
    W32(c.ecx + 0x9C4u, c.eax);  // 006A323C mov [ecx+0x9C4], eax
    c.eax = R32(c.esp + 0x40u);  // 006A3242 mov eax, [esp+0x40]
    c.ecx = 0u;  // 006A3246 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 006A324A setnle cl
    if (c.ecx == c.ebx) goto loc_006A348D;  // 006A324F jz 0x006A348D
    c.ebp = 0u;  // 006A3255 xor ebp, ebp
    c.edi = 0x1u;  // 006A3257 mov edi, 0x01
    c.esp = c.esp;  // 006A325C lea esp, [esp]
loc_006A3260:
    c.ebx = c.edi - 0x1u;  // 006A3260 lea ebx, [edi-0x01]
    if (c.ebx < c.eax) {  // 006A3265 jnb 0x006A3270
        c.edx = R32(c.esp + 0x38u);  // 006A3267 mov edx, [esp+0x38]
        c.eax = c.edx + c.ebp * 1;  // 006A326B lea eax, [edx+ebp*1]
        goto loc_006A3285;  // 006A326E jmp 0x006A3285
    }
    c.eax = c.edi + 0x3u;  // 006A3270 lea eax, [edi+0x03]
    Push(c, c.eax);  // 006A3273 push eax
    Push(c, c.edi);  // 006A3274 push edi
    c.ecx = c.esp + 0x40u;  // 006A3275 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x006A327E);  // 006A3279 call 0x00015A90
    c.ecx = R32(c.esp + 0x38u);  // 006A327E mov ecx, [esp+0x38]
    c.eax = c.ecx + c.ebp * 1;  // 006A3282 lea eax, [ecx+ebp*1]
loc_006A3285:
    c.eax = R32(c.eax);  // 006A3285 mov eax, [eax]
    Push(c, 0x0u);  // 006A3287 push 0x00
    Push(c, c.eax);  // 006A3289 push eax
    CallAt(c, R32(0x922520u), 0x006A3290);  // 006A328A call [0x00922520]
    W32(c.esp + 0x28u, c.eax);  // 006A3290 mov [esp+0x28], eax
    c.eax = R32(c.esp + 0x3Cu);  // 006A3294 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 006A3298 add esp, 0x08
    if (c.ebx < c.eax) {  // 006A329D jnb 0x006A32A8
        c.edx = R32(c.esp + 0x2Cu);  // 006A329F mov edx, [esp+0x2C]
        c.esi = c.edx + c.ebp * 1;  // 006A32A3 lea esi, [edx+ebp*1]
        goto loc_006A32BD;  // 006A32A6 jmp 0x006A32BD
    }
    c.eax = c.edi + 0x3u;  // 006A32A8 lea eax, [edi+0x03]
    Push(c, c.eax);  // 006A32AB push eax
    Push(c, c.edi);  // 006A32AC push edi
    c.ecx = c.esp + 0x34u;  // 006A32AD lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006A32B6);  // 006A32B1 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 006A32B6 mov ecx, [esp+0x2C]
    c.esi = c.ecx + c.ebp * 1;  // 006A32BA lea esi, [ecx+ebp*1]
loc_006A32BD:
    ua = c.ebx; ub = R32(c.esp + 0x34u);
    c.edx = R32(c.esp + 0x20u);  // 006A32C1 mov edx, [esp+0x20]
    W32(c.esi, c.edx);  // 006A32C5 mov [esi], edx
    if (ua >= ub) {  // 006A32C7 jb 0x006A32DE
        c.eax = c.edi + 0x3u;  // 006A32C9 lea eax, [edi+0x03]
        Push(c, c.eax);  // 006A32CC push eax
        Push(c, c.edi);  // 006A32CD push edi
        c.ecx = c.esp + 0x34u;  // 006A32CE lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x006A32D7);  // 006A32D2 call 0x00015A90
        c.ecx = R32(c.esp + 0x2Cu);  // 006A32D7 mov ecx, [esp+0x2C]
        c.esi = c.ecx + c.ebp * 1;  // 006A32DB lea esi, [ecx+ebp*1]
    }
    c.edx = R32(c.esi);  // 006A32DE mov edx, [esi]
    Push(c, 0x1u);  // 006A32E0 push 0x01
    Push(c, c.edx);  // 006A32E2 push edx
    CallAt(c, R32(0x922D14u), 0x006A32E9);  // 006A32E3 call [0x00922D14]
    c.eax = R32(c.esp + 0x3Cu);  // 006A32E9 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 006A32ED add esp, 0x08
    if (c.ebx >= c.eax) {  // 006A32F2 jb 0x006A3309
        c.eax = c.edi + 0x3u;  // 006A32F4 lea eax, [edi+0x03]
        Push(c, c.eax);  // 006A32F7 push eax
        Push(c, c.edi);  // 006A32F8 push edi
        c.ecx = c.esp + 0x34u;  // 006A32F9 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x006A3302);  // 006A32FD call 0x00015A90
        c.ecx = R32(c.esp + 0x2Cu);  // 006A3302 mov ecx, [esp+0x2C]
        c.esi = c.ecx + c.ebp * 1;  // 006A3306 lea esi, [ecx+ebp*1]
    }
    c.edx = R32(c.esi);  // 006A3309 mov edx, [esi]
    Push(c, 0x41800000u);  // 006A330B push 0x41800000
    Push(c, c.edx);  // 006A3310 push edx
    CallAt(c, R32(0x922DF4u), 0x006A3317);  // 006A3311 call [0x00922DF4]
    c.eax = R32(c.esp + 0x3Cu);  // 006A3317 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 006A331B add esp, 0x08
    if (c.ebx >= c.eax) {  // 006A3320 jb 0x006A3337
        c.eax = c.edi + 0x3u;  // 006A3322 lea eax, [edi+0x03]
        Push(c, c.eax);  // 006A3325 push eax
        Push(c, c.edi);  // 006A3326 push edi
        c.ecx = c.esp + 0x34u;  // 006A3327 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x006A3330);  // 006A332B call 0x00015A90
        c.ecx = R32(c.esp + 0x2Cu);  // 006A3330 mov ecx, [esp+0x2C]
        c.esi = c.ecx + c.ebp * 1;  // 006A3334 lea esi, [ecx+ebp*1]
    }
    c.edx = R32(c.esi);  // 006A3337 mov edx, [esi]
    Push(c, 0x1u);  // 006A3339 push 0x01
    Push(c, c.edx);  // 006A333B push edx
    CallAt(c, R32(0x922B94u), 0x006A3342);  // 006A333C call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 006A3342 add esp, 0x08
    Push(c, 0x83208Cu);  // 006A3345 push 0x83208C
    c.ecx = c.esp + 0x1Cu;  // 006A334A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A3353);  // 006A334E call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x34u);
    W8(c.esp + 0x7Cu, uint8_t(0x9u));  // 006A3357 mov byte ptr [esp+0x7C], 0x09
    if (ua >= ub) {  // 006A335C jb 0x006A3373
        c.eax = c.edi + 0x3u;  // 006A335E lea eax, [edi+0x03]
        Push(c, c.eax);  // 006A3361 push eax
        Push(c, c.edi);  // 006A3362 push edi
        c.ecx = c.esp + 0x34u;  // 006A3363 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x006A336C);  // 006A3367 call 0x00015A90
        c.ecx = R32(c.esp + 0x2Cu);  // 006A336C mov ecx, [esp+0x2C]
        c.esi = c.ecx + c.ebp * 1;  // 006A3370 lea esi, [ecx+ebp*1]
    }
    Push(c, c.ecx);  // 006A3373 push ecx
    c.edx = c.esp + 0x1Cu;  // 006A3374 lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 006A3378 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006A337A mov [esp+0x24], esp
    Push(c, c.edx);  // 006A337E push edx
    CallAt(c, 0x0011D5E0, 0x006A3384);  // 006A337F call 0x0011D5E0
    c.eax = R32(c.esi);  // 006A3384 mov eax, [esi]
    Push(c, c.eax);  // 006A3386 push eax
    CallAt(c, R32(0x922DCCu), 0x006A338D);  // 006A3387 call [0x00922DCC]
    c.esp = c.esp + 0x8u;  // 006A338D add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006A3390 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 006A3394 mov byte ptr [esp+0x7C], 0x07
    CallAt(c, 0x0011D640, 0x006A339E);  // 006A3399 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006A339E mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x7F8u);  // 006A33A4 mov edx, [ecx+0x7F8]
    Push(c, 0x1u);  // 006A33AA push 0x01
    Push(c, c.edx);  // 006A33AC push edx
    CallAt(c, R32(0x922E0Cu), 0x006A33B3);  // 006A33AD call [0x00922E0C]
    c.ecx = R32(c.esp + 0x3Cu);  // 006A33B3 mov ecx, [esp+0x3C]
    c.eax = c.edi - 0x1u;  // 006A33B7 lea eax, [edi-0x01]
    c.esp = c.esp + 0x8u;  // 006A33BA add esp, 0x08
    if (c.eax >= c.ecx) {  // 006A33BF jb 0x006A33D6
        c.eax = c.edi + 0x3u;  // 006A33C1 lea eax, [edi+0x03]
        Push(c, c.eax);  // 006A33C4 push eax
        Push(c, c.edi);  // 006A33C5 push edi
        c.ecx = c.esp + 0x34u;  // 006A33C6 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x006A33CF);  // 006A33CA call 0x00015A90
        c.ecx = R32(c.esp + 0x2Cu);  // 006A33CF mov ecx, [esp+0x2C]
        c.esi = c.ecx + c.ebp * 1;  // 006A33D3 lea esi, [ecx+ebp*1]
    }
    c.eax = c.esi;  // 006A33D6 mov eax, esi
    c.ebx = R32(c.eax);  // 006A33D8 mov ebx, [eax]
    Push(c, 0xCu);  // 006A33DA push 0x0C
    CallAt(c, R32(0x922928u), 0x006A33E2);  // 006A33DC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A33E2 add esp, 0x04
    if (c.eax != 0) {  // 006A33E7 jz 0x006A33FB
        W32(c.eax, 0x7F5BA0u);  // 006A33E9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6958D0u);  // 006A33EF mov dword ptr [eax+0x04], 0x6958D0
        W32(c.eax + 0x8u, c.ebx);  // 006A33F6 mov [eax+0x08], ebx
        goto loc_006A33FD;  // 006A33F9 jmp 0x006A33FD
    }
    c.eax = 0u;  // 006A33FB xor eax, eax
loc_006A33FD:
    Push(c, 0x0u);  // 006A33FD push 0x00
    Push(c, c.eax);  // 006A33FF push eax
    Push(c, c.ebx);  // 006A3400 push ebx
    Push(c, 0x0u);  // 006A3401 push 0x00
    Push(c, 0x0u);  // 006A3403 push 0x00
    Push(c, 0x0u);  // 006A3405 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006A340D);  // 006A3407 call [0x0092216C]
    c.ecx = R32(c.esp + 0x4Cu);  // 006A340D mov ecx, [esp+0x4C]
    c.eax = c.edi - 0x1u;  // 006A3411 lea eax, [edi-0x01]
    c.esp = c.esp + 0x18u;  // 006A3414 add esp, 0x18
    if (c.eax >= c.ecx) {  // 006A3419 jb 0x006A3430
        c.edx = c.edi + 0x3u;  // 006A341B lea edx, [edi+0x03]
        Push(c, c.edx);  // 006A341E push edx
        Push(c, c.edi);  // 006A341F push edi
        c.ecx = c.esp + 0x34u;  // 006A3420 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x006A3429);  // 006A3424 call 0x00015A90
        c.eax = R32(c.esp + 0x2Cu);  // 006A3429 mov eax, [esp+0x2C]
        c.esi = c.eax + c.ebp * 1;  // 006A342D lea esi, [eax+ebp*1]
    }
    c.esi = R32(c.esi);  // 006A3430 mov esi, [esi]
    Push(c, 0xCu);  // 006A3432 push 0x0C
    CallAt(c, R32(0x922928u), 0x006A343A);  // 006A3434 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A343A add esp, 0x04
    if (c.eax != 0) {  // 006A343F jz 0x006A3453
        W32(c.eax, 0x7F5BA0u);  // 006A3441 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x695AE0u);  // 006A3447 mov dword ptr [eax+0x04], 0x695AE0
        W32(c.eax + 0x8u, c.esi);  // 006A344E mov [eax+0x08], esi
        goto loc_006A3455;  // 006A3451 jmp 0x006A3455
    }
    c.eax = 0u;  // 006A3453 xor eax, eax
loc_006A3455:
    Push(c, 0x0u);  // 006A3455 push 0x00
    Push(c, c.eax);  // 006A3457 push eax
    Push(c, c.esi);  // 006A3458 push esi
    Push(c, 0x0u);  // 006A3459 push 0x00
    Push(c, 0x0u);  // 006A345B push 0x00
    Push(c, 0x0u);  // 006A345D push 0x00
    CallAt(c, R32(0x92216Cu), 0x006A3465);  // 006A345F call [0x0092216C]
    c.eax = R32(c.esp + 0x58u);  // 006A3465 mov eax, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 006A3469 add esp, 0x18
    c.edi = c.edi + 1u;  // 006A346C inc edi
    c.edx = 0u;  // 006A346D xor edx, edx
    c.ecx = c.edi - 0x1u;  // 006A346F lea ecx, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 006A3472 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006A3477 setl dl
    c.ecx = c.edx;  // 006A347A mov ecx, edx
    if (c.ecx != 0) goto loc_006A3260;  // 006A347E jnz 0x006A3260
    c.edi = R32(c.esp + 0x28u);  // 006A3484 mov edi, [esp+0x28]
    c.ebx = 0u;  // 006A3488 xor ebx, ebx
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006A348A or ebp, 0xFFFFFFFF
loc_006A348D:
    Push(c, 0x817094u);  // 006A348D push 0x817094
    c.ecx = c.esp + 0x1Cu;  // 006A3492 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A349B);  // 006A3496 call 0x0011EB50
    Push(c, c.ebx);  // 006A349B push ebx
    Push(c, c.ebx);  // 006A349C push ebx
    Push(c, c.ebx);  // 006A349D push ebx
    c.eax = c.esp + 0x24u;  // 006A349E lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006A34A2 push 0xD786B4C
    Push(c, c.eax);  // 006A34A7 push eax
    W8(c.esp + 0x90u, uint8_t(0xAu));  // 006A34A8 mov byte ptr [esp+0x90], 0x0A
    CallAt(c, R32(0x9221C4u), 0x006A34B6);  // 006A34B0 call [0x009221C4]
    c.esi = c.eax;  // 006A34B6 mov esi, eax
    c.esp = c.esp + 0x14u;  // 006A34B8 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006A34BB lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 006A34BF mov [esp+0x28], esi
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 006A34C3 mov byte ptr [esp+0x7C], 0x07
    CallAt(c, 0x0011D640, 0x006A34CD);  // 006A34C8 call 0x0011D640
    Push(c, c.ebx);  // 006A34CD push ebx
    Push(c, c.esi);  // 006A34CE push esi
    CallAt(c, R32(0x922520u), 0x006A34D5);  // 006A34CF call [0x00922520]
    Push(c, 0x3DCCCCCDu);  // 006A34D5 push 0x3DCCCCCD
    c.esi = c.eax;  // 006A34DA mov esi, eax
    CallAt(c, 0x0011E4F0, 0x006A34E1);  // 006A34DC call 0x0011E4F0
    Push(c, 0x1u);  // 006A34E1 push 0x01
    Push(c, c.esi);  // 006A34E3 push esi
    CallAt(c, R32(0x922D14u), 0x006A34EA);  // 006A34E4 call [0x00922D14]
    Push(c, 0x40800000u);  // 006A34EA push 0x40800000
    Push(c, c.esi);  // 006A34EF push esi
    CallAt(c, R32(0x922DF4u), 0x006A34F6);  // 006A34F0 call [0x00922DF4]
    c.ecx = R32(0x921F94u);  // 006A34F6 mov ecx, [0x00921F94]
    W32(c.ecx + 0xA70u, c.esi);  // 006A34FC mov [ecx+0xA70], esi
    c.eax = R32(0x921F94u);  // 006A3502 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x9C4u);  // 006A3507 mov ecx, [eax+0x9C4]
    c.ecx = c.ecx + 1u;  // 006A350D inc ecx
    Push(c, 0xCu);  // 006A350E push 0x0C
    W32(c.eax + 0x9C4u, c.ecx);  // 006A3510 mov [eax+0x9C4], ecx
    CallAt(c, R32(0x922928u), 0x006A351C);  // 006A3516 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 006A351C add esp, 0x20
    if (c.eax != c.ebx) {  // 006A3521 jz 0x006A3535
        W32(c.eax, 0x7F5BA0u);  // 006A3523 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x695AE0u);  // 006A3529 mov dword ptr [eax+0x04], 0x695AE0
        W32(c.eax + 0x8u, c.esi);  // 006A3530 mov [eax+0x08], esi
        goto loc_006A3537;  // 006A3533 jmp 0x006A3537
    }
    c.eax = 0u;  // 006A3535 xor eax, eax
loc_006A3537:
    Push(c, c.ebx);  // 006A3537 push ebx
    Push(c, c.eax);  // 006A3538 push eax
    Push(c, c.esi);  // 006A3539 push esi
    Push(c, c.ebx);  // 006A353A push ebx
    Push(c, c.ebx);  // 006A353B push ebx
    Push(c, c.ebx);  // 006A353C push ebx
    CallAt(c, R32(0x92216Cu), 0x006A3543);  // 006A353D call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006A3543 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006A3548 add esp, 0x18
    if (c.eax != c.ebx) {  // 006A354D jz 0x006A3554
        c.ecx = c.eax + 0x4u;  // 006A354F lea ecx, [eax+0x04]
        goto loc_006A3556;  // 006A3552 jmp 0x006A3556
    }
    c.ecx = 0u;  // 006A3554 xor ecx, ecx
loc_006A3556:
    c.edx = R32(c.ecx);  // 006A3556 mov edx, [ecx]
    Push(c, 0x815E18u);  // 006A3558 push 0x815E18
    Push(c, c.ecx);  // 006A355D push ecx
    c.eax = c.esp;  // 006A355E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006A3560 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 006A3564 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006A356B);  // 006A3566 call 0x0011E750
    Push(c, 0x3F800000u);  // 006A356B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006A3575);  // 006A3570 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006A3575 add esp, 0x0C
    Push(c, 0x833AD0u);  // 006A3578 push 0x833AD0
    c.ecx = c.esp + 0x1Cu;  // 006A357D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A3586);  // 006A3581 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 006A3586 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006A358A push eax
    c.ecx = c.esp + 0x2Cu;  // 006A358B lea ecx, [esp+0x2C]
    W8(c.esp + 0x80u, uint8_t(0xBu));  // 006A358F mov byte ptr [esp+0x80], 0x0B
    CallAt(c, 0x00119EF0, 0x006A359C);  // 006A3597 call 0x00119EF0
    Push(c, c.ebx);  // 006A359C push ebx
    Push(c, c.ebx);  // 006A359D push ebx
    c.ecx = c.esp + 0x20u;  // 006A359E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006A35A2 push ecx
    Push(c, c.eax);  // 006A35A3 push eax
    W8(c.esp + 0x8Cu, uint8_t(0xCu));  // 006A35A4 mov byte ptr [esp+0x8C], 0x0C
    CallAt(c, R32(0x9221CCu), 0x006A35B2);  // 006A35AC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006A35B2 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x1Cu, c.eax);  // 006A35B7 mov [esp+0x1C], eax
    if (ua == ub) {  // 006A35BB jnz 0x006A35C1
        W32(c.esp + 0x1Cu, c.ebx);  // 006A35BD mov [esp+0x1C], ebx
    }
    c.ecx = c.esp + 0x20u;  // 006A35C1 lea ecx, [esp+0x20]
    W8(c.esp + 0x7Cu, uint8_t(0xBu));  // 006A35C5 mov byte ptr [esp+0x7C], 0x0B
    CallAt(c, 0x0011D640, 0x006A35CF);  // 006A35CA call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006A35CF lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 006A35D3 mov byte ptr [esp+0x7C], 0x07
    CallAt(c, 0x0011D640, 0x006A35DD);  // 006A35D8 call 0x0011D640
    c.edx = c.esp + 0x1Cu;  // 006A35DD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006A35E1 push edx
    Push(c, c.esi);  // 006A35E2 push esi
    CallAt(c, R32(0x922688u), 0x006A35E9);  // 006A35E3 call [0x00922688]
    Push(c, 0x459C4000u);  // 006A35E9 push 0x459C4000
    Push(c, c.esi);  // 006A35EE push esi
    CallAt(c, R32(0x922D0Cu), 0x006A35F5);  // 006A35EF call [0x00922D0C]
    Push(c, 0x1u);  // 006A35F5 push 0x01
    Push(c, c.esi);  // 006A35F7 push esi
    CallAt(c, R32(0x922D24u), 0x006A35FE);  // 006A35F8 call [0x00922D24]
    Push(c, 0x3F800000u);  // 006A35FE push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006A3608);  // 006A3603 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 006A3608 add esp, 0x1C
    Push(c, 0x817088u);  // 006A360B push 0x817088
    c.ecx = c.esp + 0x1Cu;  // 006A3610 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A3619);  // 006A3614 call 0x0011EB50
    Push(c, c.ebx);  // 006A3619 push ebx
    Push(c, c.ebx);  // 006A361A push ebx
    Push(c, c.ebx);  // 006A361B push ebx
    c.eax = c.esp + 0x24u;  // 006A361C lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006A3620 push 0xD786B4C
    Push(c, c.eax);  // 006A3625 push eax
    W8(c.esp + 0x90u, uint8_t(0xDu));  // 006A3626 mov byte ptr [esp+0x90], 0x0D
    CallAt(c, R32(0x9221C4u), 0x006A3634);  // 006A362E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A3634 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006A3637 lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 006A363B mov ebp, eax
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 006A363D mov byte ptr [esp+0x7C], 0x07
    CallAt(c, 0x0011D640, 0x006A3647);  // 006A3642 call 0x0011D640
    Push(c, c.ebx);  // 006A3647 push ebx
    Push(c, c.ebp);  // 006A3648 push ebp
    CallAt(c, R32(0x922520u), 0x006A364F);  // 006A3649 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006A364F add esp, 0x08
    Push(c, 0x83AD18u);  // 006A3652 push 0x83AD18
    Push(c, c.ecx);  // 006A3657 push ecx
    c.eax = c.esp;  // 006A3658 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006A365A mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006A365E mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A3665);  // 006A3660 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006A3665 add esp, 0x08
    Push(c, 0x7F5C28u);  // 006A3668 push 0x7F5C28
    c.ecx = c.esp + 0x1Cu;  // 006A366D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A3676);  // 006A3671 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 006A3676 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x18u;  // 006A367E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006A3682 push ecx
    c.edx = c.esp + 0x48u;  // 006A3683 lea edx, [esp+0x48]
    Push(c, c.edx);  // 006A3687 push edx
    Push(c, c.edi);  // 006A3688 push edi
    W8(c.esp + 0x88u, uint8_t(0xEu));  // 006A3689 mov byte ptr [esp+0x88], 0x0E
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006A3691 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006A3697 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006A369D movss [esp+0x58], xmm0
    CallAt(c, R32(0x92261Cu), 0x006A36A9);  // 006A36A3 call [0x0092261C]
    c.ecx = R32(c.esp + 0x54u);  // 006A36A9 mov ecx, [esp+0x54]
    c.eax = R32(c.esp + 0x50u);  // 006A36AD mov eax, [esp+0x50]
    c.edx = R32(c.esp + 0x58u);  // 006A36B1 mov edx, [esp+0x58]
    W32(c.esp + 0x78u, c.ecx);  // 006A36B5 mov [esp+0x78], ecx
    c.esp = c.esp + 0xCu;  // 006A36B9 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 006A36BC lea ecx, [esp+0x18]
    W32(c.esp + 0x68u, c.eax);  // 006A36C0 mov [esp+0x68], eax
    W32(c.esp + 0x70u, c.edx);  // 006A36C4 mov [esp+0x70], edx
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 006A36C8 mov byte ptr [esp+0x7C], 0x07
    CallAt(c, 0x0011D640, 0x006A36D2);  // 006A36CD call 0x0011D640
    Push(c, 0x7F5C28u);  // 006A36D2 push 0x7F5C28
    c.ecx = c.esp + 0x1Cu;  // 006A36D7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A36E0);  // 006A36DB call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 006A36E0 movss xmm0, dword ptr [0x00922EB8]
    W8(c.esp + 0x7Cu, uint8_t(0xFu));  // 006A36E8 mov byte ptr [esp+0x7C], 0x0F
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006A36ED movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006A36F3 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006A36F9 movss [esp+0x4C], xmm0
    c.eax = c.esp + 0x18u;  // 006A36FF lea eax, [esp+0x18]
    Push(c, c.eax);  // 006A3703 push eax
    c.ecx = c.esp + 0x48u;  // 006A3704 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006A3708 push ecx
    Push(c, c.edi);  // 006A3709 push edi
    CallAt(c, R32(0x922620u), 0x006A3710);  // 006A370A call [0x00922620]
    c.esp = c.esp + 0xCu;  // 006A3710 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 006A3713 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 006A3717 mov byte ptr [esp+0x7C], 0x07
    CallAt(c, 0x0011D640, 0x006A3721);  // 006A371C call 0x0011D640
    Push(c, 0x7F5C28u);  // 006A3721 push 0x7F5C28
    c.ecx = c.esp + 0x24u;  // 006A3726 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006A372F);  // 006A372A call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006A372F xorps xmm0, xmm0
    Push(c, c.ebx);  // 006A3732 push ebx
    c.edx = c.esp + 0x54u;  // 006A3733 lea edx, [esp+0x54]
    Push(c, c.edx);  // 006A3737 push edx
    c.eax = c.esp + 0x64u;  // 006A3738 lea eax, [esp+0x64]
    Push(c, c.eax);  // 006A373C push eax
    c.ecx = c.esp + 0x2Cu;  // 006A373D lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006A3741 push ecx
    Push(c, c.edi);  // 006A3742 push edi
    Push(c, c.esi);  // 006A3743 push esi
    W8(c.esp + 0x94u, uint8_t(0x10u));  // 006A3744 mov byte ptr [esp+0x94], 0x10
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 006A374C movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006A3752 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 006A3758 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 006A375E movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 006A3764 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 006A376A movss [esp+0x7C], xmm0
    CallAt(c, R32(0x9224F4u), 0x006A3776);  // 006A3770 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006A3776 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 006A3779 lea ecx, [esp+0x20]
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 006A377D mov byte ptr [esp+0x7C], 0x07
    CallAt(c, 0x0011D640, 0x006A3787);  // 006A3782 call 0x0011D640
    Push(c, c.ebx);  // 006A3787 push ebx
    Push(c, c.ebx);  // 006A3788 push ebx
    c.edx = c.esp + 0x70u;  // 006A3789 lea edx, [esp+0x70]
    Push(c, c.edx);  // 006A378D push edx
    Push(c, c.esi);  // 006A378E push esi
    CallAt(c, R32(0x9226F8u), 0x006A3795);  // 006A378F call [0x009226F8]
    Push(c, 0x40400000u);  // 006A3795 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006A379F);  // 006A379A call 0x0011E4F0
    Push(c, c.edi);  // 006A379F push edi
    CallAt(c, R32(0x922880u), 0x006A37A6);  // 006A37A0 call [0x00922880]
    Push(c, c.esi);  // 006A37A6 push esi
    CallAt(c, R32(0x922210u), 0x006A37AD);  // 006A37A7 call [0x00922210]
    c.esp = c.esp + 0x1Cu;  // 006A37AD add esp, 0x1C
    if (c.eax != 0) {  // 006A37B2 jz 0x006A37C1
        Push(c, 0x817070u);  // 006A37B4 push 0x817070
        CallAt(c, 0x005B45B0, 0x006A37BE);  // 006A37B9 call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 006A37BE add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006A37C1 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x7Cu, uint8_t(0x6u));  // 006A37C7 mov byte ptr [esp+0x7C], 0x06
    if (ua != ub) {  // 006A37CC jz 0x006A37D7
        Push(c, c.eax);  // 006A37CE push eax
        CallAt(c, 0x002F5E10, 0x006A37D4);  // 006A37CF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A37D4 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x38u);  // 006A37D7 mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 006A37DD mov dword ptr [esp+0x7C], 0xFFFFFFFF
    if (ua != ub) {  // 006A37E5 jz 0x006A37F0
        Push(c, c.eax);  // 006A37E7 push eax
        CallAt(c, 0x002F5E10, 0x006A37ED);  // 006A37E8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A37ED add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x74u);  // 006A37F0 mov ecx, [esp+0x74]
    c.edi = Pop(c);  // 006A37F4 pop edi
    c.esi = Pop(c);  // 006A37F5 pop esi
    c.ebp = Pop(c);  // 006A37F6 pop ebp
    W32(c.fs_base, c.ecx);  // 006A37F7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A37FE pop ebx
    c.esp = c.esp + 0x70u;  // 006A37FF add esp, 0x70
    return Ret(c);  // 006A3802 ret
}

// BroLvl_omaha_beach_FinalObjectiveCounter (006A5BB0): calls DynArray_Resize, ScrCall_ScrEnt_GetTarget, Scr_GetEntArray, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize ("final_deathorg"), DynArray_PushBack, ScrWait_NotifyName ("gameplay_start"), DynArray_Resize ("active"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddLocalizedWithPosition, DynArray_Resize ("active"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddWithPosition, DynArray_Resize, ScrField_hce29c482, DynArray_Resize ("active"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddWithPosition, DynArray_Resize, ScrField_hce29c482, DynArray_Resize ("active"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddWithPosition, DynArray_Resize, ScrField_hce29c482, DynArray_Resize ("active"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddWithPosition, DynArray_Resize, ScrField_hce29c482, DynArray_Resize ("active"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddWithPosition, DynArray_Resize, ScrField_hce29c482, the script interface's Scr_SetObjectiveState ("current") (6 times), Scr_WaitTill, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("1 of 5"), ScrCall_SendGameMessageBoldCStr_LIBEATOR ("2 of 5"), ScrCall_SendGameMessageBoldCStr_LIBEATOR ("3 of 5"), ScrCall_SendGameMessageBoldCStr_LIBEATOR ("4 of 5"), ScrCall_SendGameMessageBoldCStr_LIBEATOR ("5 of 5"), the script interface's Scr_Call2FE3B0ByName, the script interface's Scr_SetObjectiveState ("done") (5 times), DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, Scr_HashName ("objective_complete_1"), the script interface's Scr_QueueNotify, Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0xCEA96D85, 0xCEA96D84, 0xCEA96D87, 0xCEA96D86, 0xCEA96D81, 0x9573AA59); sets to 1 the bytes +0x54, +0x54, +0x54, +0x54, +0x54, +0x54, +0x54, +0x54, +0x54, +0x54, +0x54, +0x54, +0x54, +0x54, +0x54, +0x54, +0x9F0 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_FinalObjectiveCounter(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A5BB0 push 0xFFFFFFFF
    Push(c, 0x35CD50u);  // 006A5BB2 push 0x35CD50
    c.eax = R32(c.fs_base);  // 006A5BB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A5BBD push eax
    W32(c.fs_base, c.esp);  // 006A5BBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 006A5BC5 sub esp, 0x3C
    Push(c, c.ebx);  // 006A5BC8 push ebx
    Push(c, c.ebp);  // 006A5BC9 push ebp
    Push(c, c.esi);  // 006A5BCA push esi
    Push(c, c.edi);  // 006A5BCB push edi
    c.edi = 0u;  // 006A5BCC xor edi, edi
    W32(c.esp + 0x54u, c.edi);  // 006A5BCE mov [esp+0x54], edi
    W32(c.esp + 0x28u, c.edi);  // 006A5BD2 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 006A5BD6 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 006A5BDA mov [esp+0x30], edi
    c.ecx = R32(c.esp + 0x68u);  // 006A5BDE mov ecx, [esp+0x68]
    c.esi = 0u;  // 006A5BE2 xor esi, esi
    c.eax = 0u;  // 006A5BE4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 006A5BE8 setnle al
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A5BEB mov byte ptr [esp+0x54], 0x01
    W32(c.esp + 0x10u, c.esi);  // 006A5BF0 mov [esp+0x10], esi
    if (c.eax == c.edi) goto loc_006A5D34;  // 006A5BF6 jz 0x006A5D34
    c.esp = c.esp;  // 006A5BFC lea esp, [esp]
loc_006A5C00:
    if (c.esi < c.ecx) {  // 006A5C02 jnb 0x006A5C0D
        c.eax = R32(c.esp + 0x60u);  // 006A5C04 mov eax, [esp+0x60]
        c.ecx = c.eax + c.esi * 4;  // 006A5C08 lea ecx, [eax+esi*4]
        goto loc_006A5C25;  // 006A5C0B jmp 0x006A5C25
    }
    c.eax = c.esi + 0x1u;  // 006A5C0D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006A5C10 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006A5C13 push ecx
    Push(c, c.eax);  // 006A5C14 push eax
    c.ecx = c.esp + 0x68u;  // 006A5C15 lea ecx, [esp+0x68]
    CallAt(c, 0x00015A90, 0x006A5C1E);  // 006A5C19 call 0x00015A90
    c.edx = R32(c.esp + 0x60u);  // 006A5C1E mov edx, [esp+0x60]
    c.ecx = c.edx + c.esi * 4;  // 006A5C22 lea ecx, [edx+esi*4]
loc_006A5C25:
    c.eax = c.esp + 0x20u;  // 006A5C25 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006A5C29 push eax
    CallAt(c, 0x00119E50, 0x006A5C2F);  // 006A5C2A call 0x00119E50
    Push(c, c.edi);  // 006A5C2F push edi
    c.ecx = c.esp + 0x2Cu;  // 006A5C30 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006A5C34 push ecx
    c.ecx = 0xD786B4Cu;  // 006A5C35 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 006A5C3A push ecx
    Push(c, c.eax);  // 006A5C3B push eax
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 006A5C3C mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011F5D0, 0x006A5C46);  // 006A5C41 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A5C46 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 006A5C49 lea ecx, [esp+0x20]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A5C4D mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006A5C57);  // 006A5C52 call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 006A5C57 mov eax, [esp+0x30]
    c.ecx = 0u;  // 006A5C5B xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 006A5C5F setnle cl
    if (c.ecx == c.edi) goto loc_006A5D1C;  // 006A5C64 jz 0x006A5D1C
    c.esi = 0x1u;  // 006A5C6A mov esi, 0x01
loc_006A5C70:
    c.ebp = c.esi - 0x1u;  // 006A5C70 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 006A5C75 jnb 0x006A5C80
        c.edx = R32(c.esp + 0x28u);  // 006A5C77 mov edx, [esp+0x28]
        c.ecx = c.edi + c.edx * 1;  // 006A5C7B lea ecx, [edi+edx*1]
        goto loc_006A5C94;  // 006A5C7E jmp 0x006A5C94
    }
    c.eax = c.esi + 0x3u;  // 006A5C80 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006A5C83 push eax
    Push(c, c.esi);  // 006A5C84 push esi
    c.ecx = c.esp + 0x30u;  // 006A5C85 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006A5C8E);  // 006A5C89 call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 006A5C8E mov ecx, [esp+0x28]
    c.ecx = c.ecx + c.edi;  // 006A5C92 add ecx, edi
loc_006A5C94:
    c.edx = c.esp + 0x1Cu;  // 006A5C94 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006A5C98 push edx
    CallAt(c, 0x0011A0D0, 0x006A5C9E);  // 006A5C99 call 0x0011A0D0
    Push(c, 0x8108F4u);  // 006A5C9E push 0x8108F4
    Push(c, c.eax);  // 006A5CA3 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 006A5CA4 mov byte ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011D7C0, 0x006A5CAE);  // 006A5CA9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A5CAE add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006A5CB1 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006A5CB5 mov bl, al
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A5CB7 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006A5CC1);  // 006A5CBC call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006A5CFA;  // 006A5CC3 jz 0x006A5CFA
    if (c.ebp < R32(c.esp + 0x30u)) {  // 006A5CC9 jnb 0x006A5CD3
        c.eax = R32(c.esp + 0x28u);  // 006A5CCB mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 006A5CCF add eax, edi
        goto loc_006A5CE8;  // 006A5CD1 jmp 0x006A5CE8
    }
    c.ecx = c.esi + 0x3u;  // 006A5CD3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A5CD6 push ecx
    Push(c, c.esi);  // 006A5CD7 push esi
    c.ecx = c.esp + 0x30u;  // 006A5CD8 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006A5CE1);  // 006A5CDC call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 006A5CE1 mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 006A5CE5 lea eax, [edi+edx*1]
loc_006A5CE8:
    c.ecx = R32(0x921F94u);  // 006A5CE8 mov ecx, [0x00921F94]
    Push(c, c.eax);  // 006A5CEE push eax
    c.ecx = c.ecx + 0x9D8u;  // 006A5CEF add ecx, 0x9D8
    CallAt(c, 0x00015B50, 0x006A5CFA);  // 006A5CF5 call 0x00015B50
loc_006A5CFA:
    c.eax = R32(c.esp + 0x30u);  // 006A5CFA mov eax, [esp+0x30]
    c.esi = c.esi + 1u;  // 006A5CFE inc esi
    c.edx = 0u;  // 006A5CFF xor edx, edx
    c.ecx = c.esi - 0x1u;  // 006A5D01 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006A5D04 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006A5D09 setl dl
    c.ecx = c.edx;  // 006A5D0C mov ecx, edx
    if (c.ecx != 0) goto loc_006A5C70;  // 006A5D10 jnz 0x006A5C70
    c.esi = R32(c.esp + 0x10u);  // 006A5D16 mov esi, [esp+0x10]
    c.edi = 0u;  // 006A5D1A xor edi, edi
loc_006A5D1C:
    c.ecx = R32(c.esp + 0x68u);  // 006A5D1C mov ecx, [esp+0x68]
    c.esi = c.esi + 1u;  // 006A5D20 inc esi
    c.eax = 0u;  // 006A5D21 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006A5D25 setl al
    W32(c.esp + 0x10u, c.esi);  // 006A5D28 mov [esp+0x10], esi
    if (c.eax != c.edi) goto loc_006A5C00;  // 006A5D2E jnz 0x006A5C00
loc_006A5D34:
    c.eax = R32(0x921F94u);  // 006A5D34 mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006A5D3B jz 0x006A5D42
        c.ecx = c.eax + 0x4u;  // 006A5D3D lea ecx, [eax+0x04]
        goto loc_006A5D44;  // 006A5D40 jmp 0x006A5D44
    }
    c.ecx = 0u;  // 006A5D42 xor ecx, ecx
loc_006A5D44:
    Push(c, 0x81693Cu);  // 006A5D44 push 0x81693C
    Push(c, c.ecx);  // 006A5D49 push ecx
    c.ecx = R32(c.ecx);  // 006A5D4A mov ecx, [ecx]
    c.eax = c.esp;  // 006A5D4C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006A5D4E mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006A5D52 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006A5D59);  // 006A5D54 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006A5D59 add esp, 0x08
    Push(c, 0x83AECCu);  // 006A5D5C push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 006A5D61 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A5D6A);  // 006A5D65 call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006A5D6A mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9E0u);  // 006A5D70 mov eax, [esi+0x9E0]
    c.esi = c.esi + 0x9D8u;  // 006A5D76 add esi, 0x9D8
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 006A5D7E mov byte ptr [esp+0x54], 0x04
    if (ua <= ub) {  // 006A5D83 jnbe 0x006A5D90
        Push(c, 0x4u);  // 006A5D85 push 0x04
        Push(c, 0x1u);  // 006A5D87 push 0x01
        c.ecx = c.esi;  // 006A5D89 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A5D90);  // 006A5D8B call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006A5D90 mov esi, [esi]
    c.edx = R32(c.esi);  // 006A5D92 mov edx, [esi]
    Push(c, c.edx);  // 006A5D94 push edx
    c.eax = c.esp + 0x44u;  // 006A5D95 lea eax, [esp+0x44]
    Push(c, c.eax);  // 006A5D99 push eax
    CallAt(c, R32(0x922B20u), 0x006A5DA0);  // 006A5D9A call [0x00922B20]
    c.edx = R32(c.eax);  // 006A5DA0 mov edx, [eax]
    c.ecx = R32(0x921F94u);  // 006A5DA2 mov ecx, [0x00921F94]
    c.ecx = R32(c.ecx + 0x850u);  // 006A5DA8 mov ecx, [ecx+0x850]
    W32(c.esp + 0x3Cu, c.edx);  // 006A5DAE mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x4u);  // 006A5DB2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A5DB5 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.edx);  // 006A5DB8 mov [esp+0x40], edx
    c.edx = c.esp + 0x3Cu;  // 006A5DBC lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006A5DC0 push edx
    W32(c.esp + 0x48u, c.eax);  // 006A5DC1 mov [esp+0x48], eax
    Push(c, 0xCEA96D85u);  // 006A5DC5 push 0xCEA96D85
    c.eax = c.esp + 0x20u;  // 006A5DCA lea eax, [esp+0x20]
    Push(c, c.eax);  // 006A5DCE push eax
    Push(c, c.ecx);  // 006A5DCF push ecx
    CallAt(c, R32(0x9222B4u), 0x006A5DD6);  // 006A5DD0 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 006A5DD6 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006A5DD9 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A5DDD mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006A5DE7);  // 006A5DE2 call 0x0011D640
    Push(c, 0x82DFEBu);  // 006A5DE7 push 0x82DFEB
    c.ecx = c.esp + 0x18u;  // 006A5DEC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A5DF5);  // 006A5DF0 call 0x0011EB50
    Push(c, 0x83AECCu);  // 006A5DF5 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 006A5DFA lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 006A5DFE mov byte ptr [esp+0x58], 0x05
    CallAt(c, 0x0011EB50, 0x006A5E08);  // 006A5E03 call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006A5E08 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9E0u);  // 006A5E0E mov eax, [esi+0x9E0]
    c.esi = c.esi + 0x9D8u;  // 006A5E14 add esi, 0x9D8
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x54u, uint8_t(0x6u));  // 006A5E1C mov byte ptr [esp+0x54], 0x06
    if (ua <= ub) {  // 006A5E21 jnbe 0x006A5E2E
        Push(c, 0x4u);  // 006A5E23 push 0x04
        Push(c, 0x1u);  // 006A5E25 push 0x01
        c.ecx = c.esi;  // 006A5E27 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A5E2E);  // 006A5E29 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006A5E2E mov esi, [esi]
    c.ecx = R32(c.esi);  // 006A5E30 mov ecx, [esi]
    Push(c, c.ecx);  // 006A5E32 push ecx
    c.edx = c.esp + 0x44u;  // 006A5E33 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006A5E37 push edx
    CallAt(c, R32(0x922B20u), 0x006A5E3E);  // 006A5E38 call [0x00922B20]
    c.edx = R32(c.eax);  // 006A5E3E mov edx, [eax]
    c.ecx = R32(0x921F94u);  // 006A5E40 mov ecx, [0x00921F94]
    c.ecx = R32(c.ecx + 0x850u);  // 006A5E46 mov ecx, [ecx+0x850]
    W32(c.esp + 0x3Cu, c.edx);  // 006A5E4C mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x4u);  // 006A5E50 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A5E53 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.edx);  // 006A5E56 mov [esp+0x40], edx
    c.edx = c.esp + 0x3Cu;  // 006A5E5A lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006A5E5E push edx
    W32(c.esp + 0x48u, c.eax);  // 006A5E5F mov [esp+0x48], eax
    c.eax = c.esp + 0x20u;  // 006A5E63 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006A5E67 push eax
    c.edx = c.esp + 0x20u;  // 006A5E68 lea edx, [esp+0x20]
    c.ecx = c.ecx + 1u;  // 006A5E6C inc ecx
    Push(c, c.edx);  // 006A5E6D push edx
    Push(c, c.ecx);  // 006A5E6E push ecx
    CallAt(c, R32(0x9222ACu), 0x006A5E75);  // 006A5E6F call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 006A5E75 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006A5E78 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 006A5E7C mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011D640, 0x006A5E86);  // 006A5E81 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006A5E86 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A5E8A mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006A5E94);  // 006A5E8F call 0x0011D640
    c.esi = R32(0x921F94u);  // 006A5E94 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9E0u);  // 006A5E9A mov eax, [esi+0x9E0]
    c.esi = c.esi + 0x9D8u;  // 006A5EA0 add esi, 0x9D8
    if (c.eax <= c.edi) {  // 006A5EA8 jnbe 0x006A5EB5
        Push(c, 0x4u);  // 006A5EAA push 0x04
        Push(c, 0x1u);  // 006A5EAC push 0x01
        c.ecx = c.esi;  // 006A5EAE mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A5EB5);  // 006A5EB0 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006A5EB5 mov esi, [esi]
    Push(c, c.ecx);  // 006A5EB7 push ecx
    c.ecx = R32(c.esi);  // 006A5EB8 mov ecx, [esi]
    c.eax = c.esp;  // 006A5EBA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006A5EBC mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 006A5EC0 mov [eax], ecx
    CallAt(c, 0x0018F890, 0x006A5EC7);  // 006A5EC2 call 0x0018F890
    c.esp = c.esp + 0x4u;  // 006A5EC7 add esp, 0x04
    c.edi = 0x1u;  // 006A5ECA mov edi, 0x01
    Push(c, 0x82DFEBu);  // 006A5ECF push 0x82DFEB
    c.ecx = c.esp + 0x14u;  // 006A5ED4 lea ecx, [esp+0x14]
    W32(c.eax, c.edi);  // 006A5ED8 mov [eax], edi
    CallAt(c, 0x0011EB50, 0x006A5EDF);  // 006A5EDA call 0x0011EB50
    Push(c, 0x83AECCu);  // 006A5EDF push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 006A5EE4 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 006A5EE8 mov byte ptr [esp+0x58], 0x07
    CallAt(c, 0x0011EB50, 0x006A5EF2);  // 006A5EED call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006A5EF2 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9E0u);  // 006A5EF8 mov eax, [esi+0x9E0]
    c.esi = c.esi + 0x9D8u;  // 006A5EFE add esi, 0x9D8
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 006A5F06 mov byte ptr [esp+0x54], 0x08
    if (ua <= ub) {  // 006A5F0B jnbe 0x006A5F18
        Push(c, 0x5u);  // 006A5F0D push 0x05
        Push(c, 0x2u);  // 006A5F0F push 0x02
        c.ecx = c.esi;  // 006A5F11 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A5F18);  // 006A5F13 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006A5F18 mov esi, [esi]
    c.edx = R32(c.esi + 0x4u);  // 006A5F1A mov edx, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 006A5F1D add esi, 0x04
    Push(c, c.edx);  // 006A5F20 push edx
    c.eax = c.esp + 0x44u;  // 006A5F21 lea eax, [esp+0x44]
    Push(c, c.eax);  // 006A5F25 push eax
    CallAt(c, R32(0x922B20u), 0x006A5F2C);  // 006A5F26 call [0x00922B20]
    c.edx = R32(c.eax);  // 006A5F2C mov edx, [eax]
    c.ecx = R32(0x921F94u);  // 006A5F2E mov ecx, [0x00921F94]
    c.ecx = R32(c.ecx + 0x850u);  // 006A5F34 mov ecx, [ecx+0x850]
    W32(c.esp + 0x3Cu, c.edx);  // 006A5F3A mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x4u);  // 006A5F3E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A5F41 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.edx);  // 006A5F44 mov [esp+0x40], edx
    c.edx = c.esp + 0x3Cu;  // 006A5F48 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006A5F4C push edx
    W32(c.esp + 0x48u, c.eax);  // 006A5F4D mov [esp+0x48], eax
    c.eax = c.esp + 0x1Cu;  // 006A5F51 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006A5F55 push eax
    c.edx = c.esp + 0x24u;  // 006A5F56 lea edx, [esp+0x24]
    c.ecx = c.ecx + 0x2u;  // 006A5F5A add ecx, 0x02
    Push(c, c.edx);  // 006A5F5D push edx
    Push(c, c.ecx);  // 006A5F5E push ecx
    CallAt(c, R32(0x9222ACu), 0x006A5F65);  // 006A5F5F call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 006A5F65 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 006A5F68 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 006A5F6C mov byte ptr [esp+0x54], 0x07
    CallAt(c, 0x0011D640, 0x006A5F76);  // 006A5F71 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006A5F76 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A5F7A mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006A5F84);  // 006A5F7F call 0x0011D640
    c.esi = R32(0x921F94u);  // 006A5F84 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9E0u);  // 006A5F8A mov eax, [esi+0x9E0]
    c.esi = c.esi + 0x9D8u;  // 006A5F90 add esi, 0x9D8
    if (c.eax <= c.edi) {  // 006A5F98 jnbe 0x006A5FA5
        Push(c, 0x5u);  // 006A5F9A push 0x05
        Push(c, 0x2u);  // 006A5F9C push 0x02
        c.ecx = c.esi;  // 006A5F9E mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A5FA5);  // 006A5FA0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A5FA5 mov eax, [esi]
    Push(c, c.ecx);  // 006A5FA7 push ecx
    c.eax = c.eax + 0x4u;  // 006A5FA8 add eax, 0x04
    c.eax = R32(c.eax);  // 006A5FAB mov eax, [eax]
    c.ecx = c.esp;  // 006A5FAD mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006A5FAF mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 006A5FB3 mov [ecx], eax
    CallAt(c, 0x0018F890, 0x006A5FBA);  // 006A5FB5 call 0x0018F890
    c.esp = c.esp + 0x4u;  // 006A5FBA add esp, 0x04
    c.edi = 0x2u;  // 006A5FBD mov edi, 0x02
    Push(c, 0x82DFEBu);  // 006A5FC2 push 0x82DFEB
    c.ecx = c.esp + 0x14u;  // 006A5FC7 lea ecx, [esp+0x14]
    W32(c.eax, c.edi);  // 006A5FCB mov [eax], edi
    CallAt(c, 0x0011EB50, 0x006A5FD2);  // 006A5FCD call 0x0011EB50
    SetLow8(c.ebx, 0x9u);  // 006A5FD2 mov bl, 0x09
    Push(c, 0x83AECCu);  // 006A5FD4 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 006A5FD9 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006A5FDD mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011EB50, 0x006A5FE6);  // 006A5FE1 call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006A5FE6 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9E0u);  // 006A5FEC mov eax, [esi+0x9E0]
    c.esi = c.esi + 0x9D8u;  // 006A5FF2 add esi, 0x9D8
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x54u, uint8_t(0xAu));  // 006A5FFA mov byte ptr [esp+0x54], 0x0A
    if (ua <= ub) {  // 006A5FFF jnbe 0x006A600C
        Push(c, 0x6u);  // 006A6001 push 0x06
        Push(c, 0x3u);  // 006A6003 push 0x03
        c.ecx = c.esi;  // 006A6005 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A600C);  // 006A6007 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A600C mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 006A600E mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 006A6011 add eax, 0x08
    Push(c, c.ecx);  // 006A6014 push ecx
    c.edx = c.esp + 0x44u;  // 006A6015 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006A6019 push edx
    CallAt(c, R32(0x922B20u), 0x006A6020);  // 006A601A call [0x00922B20]
    c.edx = R32(c.eax);  // 006A6020 mov edx, [eax]
    c.ecx = R32(0x921F94u);  // 006A6022 mov ecx, [0x00921F94]
    c.ecx = R32(c.ecx + 0x850u);  // 006A6028 mov ecx, [ecx+0x850]
    W32(c.esp + 0x3Cu, c.edx);  // 006A602E mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x4u);  // 006A6032 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A6035 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.edx);  // 006A6038 mov [esp+0x40], edx
    c.edx = c.esp + 0x3Cu;  // 006A603C lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006A6040 push edx
    W32(c.esp + 0x48u, c.eax);  // 006A6041 mov [esp+0x48], eax
    c.eax = c.esp + 0x1Cu;  // 006A6045 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006A6049 push eax
    c.edx = c.esp + 0x24u;  // 006A604A lea edx, [esp+0x24]
    c.ecx = c.ecx + 0x3u;  // 006A604E add ecx, 0x03
    Push(c, c.edx);  // 006A6051 push edx
    Push(c, c.ecx);  // 006A6052 push ecx
    CallAt(c, R32(0x9222ACu), 0x006A6059);  // 006A6053 call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 006A6059 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 006A605C lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006A6060 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006A6069);  // 006A6064 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006A6069 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A606D mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006A6077);  // 006A6072 call 0x0011D640
    c.esi = R32(0x921F94u);  // 006A6077 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9E0u);  // 006A607D mov eax, [esi+0x9E0]
    c.esi = c.esi + 0x9D8u;  // 006A6083 add esi, 0x9D8
    if (c.eax <= c.edi) {  // 006A608B jnbe 0x006A6098
        Push(c, 0x6u);  // 006A608D push 0x06
        Push(c, 0x3u);  // 006A608F push 0x03
        c.ecx = c.esi;  // 006A6091 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A6098);  // 006A6093 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A6098 mov eax, [esi]
    Push(c, c.ecx);  // 006A609A push ecx
    c.eax = c.eax + 0x8u;  // 006A609B add eax, 0x08
    c.eax = R32(c.eax);  // 006A609E mov eax, [eax]
    c.ecx = c.esp;  // 006A60A0 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006A60A2 mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 006A60A6 mov [ecx], eax
    CallAt(c, 0x0018F890, 0x006A60AD);  // 006A60A8 call 0x0018F890
    c.esp = c.esp + 0x4u;  // 006A60AD add esp, 0x04
    c.edi = 0x3u;  // 006A60B0 mov edi, 0x03
    Push(c, 0x82DFEBu);  // 006A60B5 push 0x82DFEB
    c.ecx = c.esp + 0x14u;  // 006A60BA lea ecx, [esp+0x14]
    W32(c.eax, c.edi);  // 006A60BE mov [eax], edi
    CallAt(c, 0x0011EB50, 0x006A60C5);  // 006A60C0 call 0x0011EB50
    SetLow8(c.ebx, 0xBu);  // 006A60C5 mov bl, 0x0B
    Push(c, 0x83AECCu);  // 006A60C7 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 006A60CC lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006A60D0 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011EB50, 0x006A60D9);  // 006A60D4 call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006A60D9 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9E0u);  // 006A60DF mov eax, [esi+0x9E0]
    c.esi = c.esi + 0x9D8u;  // 006A60E5 add esi, 0x9D8
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x54u, uint8_t(0xCu));  // 006A60ED mov byte ptr [esp+0x54], 0x0C
    if (ua <= ub) {  // 006A60F2 jnbe 0x006A60FF
        Push(c, 0x7u);  // 006A60F4 push 0x07
        Push(c, 0x4u);  // 006A60F6 push 0x04
        c.ecx = c.esi;  // 006A60F8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A60FF);  // 006A60FA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A60FF mov eax, [esi]
    c.ecx = R32(c.eax + 0xCu);  // 006A6101 mov ecx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 006A6104 add eax, 0x0C
    Push(c, c.ecx);  // 006A6107 push ecx
    c.edx = c.esp + 0x44u;  // 006A6108 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006A610C push edx
    CallAt(c, R32(0x922B20u), 0x006A6113);  // 006A610D call [0x00922B20]
    c.edx = R32(c.eax);  // 006A6113 mov edx, [eax]
    c.ecx = R32(0x921F94u);  // 006A6115 mov ecx, [0x00921F94]
    c.ecx = R32(c.ecx + 0x850u);  // 006A611B mov ecx, [ecx+0x850]
    W32(c.esp + 0x3Cu, c.edx);  // 006A6121 mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x4u);  // 006A6125 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A6128 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.edx);  // 006A612B mov [esp+0x40], edx
    c.edx = c.esp + 0x3Cu;  // 006A612F lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006A6133 push edx
    W32(c.esp + 0x48u, c.eax);  // 006A6134 mov [esp+0x48], eax
    c.eax = c.esp + 0x1Cu;  // 006A6138 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006A613C push eax
    c.edx = c.esp + 0x24u;  // 006A613D lea edx, [esp+0x24]
    c.ecx = c.ecx + 0x4u;  // 006A6141 add ecx, 0x04
    Push(c, c.edx);  // 006A6144 push edx
    Push(c, c.ecx);  // 006A6145 push ecx
    CallAt(c, R32(0x9222ACu), 0x006A614C);  // 006A6146 call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 006A614C add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 006A614F lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006A6153 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006A615C);  // 006A6157 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006A615C lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A6160 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006A616A);  // 006A6165 call 0x0011D640
    c.esi = R32(0x921F94u);  // 006A616A mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9E0u);  // 006A6170 mov eax, [esi+0x9E0]
    c.esi = c.esi + 0x9D8u;  // 006A6176 add esi, 0x9D8
    if (c.eax <= c.edi) {  // 006A617E jnbe 0x006A618B
        Push(c, 0x7u);  // 006A6180 push 0x07
        Push(c, 0x4u);  // 006A6182 push 0x04
        c.ecx = c.esi;  // 006A6184 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A618B);  // 006A6186 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A618B mov eax, [esi]
    Push(c, c.ecx);  // 006A618D push ecx
    c.eax = c.eax + 0xCu;  // 006A618E add eax, 0x0C
    c.eax = R32(c.eax);  // 006A6191 mov eax, [eax]
    c.ecx = c.esp;  // 006A6193 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006A6195 mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 006A6199 mov [ecx], eax
    CallAt(c, 0x0018F890, 0x006A61A0);  // 006A619B call 0x0018F890
    c.esp = c.esp + 0x4u;  // 006A61A0 add esp, 0x04
    Push(c, 0x82DFEBu);  // 006A61A3 push 0x82DFEB
    c.ecx = c.esp + 0x14u;  // 006A61A8 lea ecx, [esp+0x14]
    W32(c.eax, 0x4u);  // 006A61AC mov dword ptr [eax], 0x04
    CallAt(c, 0x0011EB50, 0x006A61B7);  // 006A61B2 call 0x0011EB50
    SetLow8(c.ebx, 0xDu);  // 006A61B7 mov bl, 0x0D
    Push(c, 0x83AECCu);  // 006A61B9 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 006A61BE lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006A61C2 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011EB50, 0x006A61CB);  // 006A61C6 call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006A61CB mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9E0u);  // 006A61D1 mov eax, [esi+0x9E0]
    c.esi = c.esi + 0x9D8u;  // 006A61D7 add esi, 0x9D8
    ua = c.eax; ub = 0x4u;
    W8(c.esp + 0x54u, uint8_t(0xEu));  // 006A61E0 mov byte ptr [esp+0x54], 0x0E
    if (ua <= ub) {  // 006A61E5 jnbe 0x006A61F2
        Push(c, 0x8u);  // 006A61E7 push 0x08
        Push(c, 0x5u);  // 006A61E9 push 0x05
        c.ecx = c.esi;  // 006A61EB mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A61F2);  // 006A61ED call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A61F2 mov eax, [esi]
    c.ecx = R32(c.eax + 0x10u);  // 006A61F4 mov ecx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 006A61F7 add eax, 0x10
    Push(c, c.ecx);  // 006A61FA push ecx
    c.edx = c.esp + 0x44u;  // 006A61FB lea edx, [esp+0x44]
    Push(c, c.edx);  // 006A61FF push edx
    CallAt(c, R32(0x922B20u), 0x006A6206);  // 006A6200 call [0x00922B20]
    c.edx = R32(c.eax);  // 006A6206 mov edx, [eax]
    c.ecx = R32(0x921F94u);  // 006A6208 mov ecx, [0x00921F94]
    c.ecx = R32(c.ecx + 0x850u);  // 006A620E mov ecx, [ecx+0x850]
    W32(c.esp + 0x3Cu, c.edx);  // 006A6214 mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x4u);  // 006A6218 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A621B mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.edx);  // 006A621E mov [esp+0x40], edx
    c.edx = c.esp + 0x3Cu;  // 006A6222 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006A6226 push edx
    W32(c.esp + 0x48u, c.eax);  // 006A6227 mov [esp+0x48], eax
    c.eax = c.esp + 0x1Cu;  // 006A622B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006A622F push eax
    c.edx = c.esp + 0x24u;  // 006A6230 lea edx, [esp+0x24]
    c.ecx = c.ecx + 0x5u;  // 006A6234 add ecx, 0x05
    Push(c, c.edx);  // 006A6237 push edx
    Push(c, c.ecx);  // 006A6238 push ecx
    CallAt(c, R32(0x9222ACu), 0x006A623F);  // 006A6239 call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 006A623F add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 006A6242 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006A6246 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006A624F);  // 006A624A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006A624F lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A6253 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006A625D);  // 006A6258 call 0x0011D640
    c.esi = R32(0x921F94u);  // 006A625D mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9E0u);  // 006A6263 mov eax, [esi+0x9E0]
    c.esi = c.esi + 0x9D8u;  // 006A6269 add esi, 0x9D8
    if (c.eax <= 0x4u) {  // 006A6272 jnbe 0x006A627F
        Push(c, 0x8u);  // 006A6274 push 0x08
        Push(c, 0x5u);  // 006A6276 push 0x05
        c.ecx = c.esi;  // 006A6278 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006A627F);  // 006A627A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006A627F mov eax, [esi]
    Push(c, c.ecx);  // 006A6281 push ecx
    c.eax = c.eax + 0x10u;  // 006A6282 add eax, 0x10
    c.eax = R32(c.eax);  // 006A6285 mov eax, [eax]
    c.ecx = c.esp;  // 006A6287 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006A6289 mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 006A628D mov [ecx], eax
    CallAt(c, 0x0018F890, 0x006A6294);  // 006A628F call 0x0018F890
    c.esp = c.esp + 0x4u;  // 006A6294 add esp, 0x04
    Push(c, 0x83AE6Cu);  // 006A6297 push 0x83AE6C
    c.ecx = c.esp + 0x18u;  // 006A629C lea ecx, [esp+0x18]
    W32(c.eax, 0x5u);  // 006A62A0 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x006A62AB);  // 006A62A6 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006A62AB mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x850u);  // 006A62B1 mov eax, [ecx+0x850]
    c.edx = c.esp + 0x14u;  // 006A62B7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006A62BB push edx
    Push(c, c.eax);  // 006A62BC push eax
    W8(c.esp + 0x5Cu, uint8_t(0xFu));  // 006A62BD mov byte ptr [esp+0x5C], 0x0F
    CallAt(c, R32(0x9222BCu), 0x006A62C8);  // 006A62C2 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A62C8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006A62CB lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A62CF mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006A62D9);  // 006A62D4 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 006A62D9 push 0x83AE6C
    c.ecx = c.esp + 0x18u;  // 006A62DE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A62E7);  // 006A62E2 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006A62E7 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006A62EC mov eax, [eax+0x850]
    c.ecx = c.esp + 0x14u;  // 006A62F2 lea ecx, [esp+0x14]
    c.eax = c.eax + 1u;  // 006A62F6 inc eax
    Push(c, c.ecx);  // 006A62F7 push ecx
    Push(c, c.eax);  // 006A62F8 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x10u));  // 006A62F9 mov byte ptr [esp+0x5C], 0x10
    CallAt(c, R32(0x9222BCu), 0x006A6304);  // 006A62FE call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A6304 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006A6307 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A630B mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006A6315);  // 006A6310 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 006A6315 push 0x83AE6C
    c.ecx = c.esp + 0x18u;  // 006A631A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A6323);  // 006A631E call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006A6323 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006A6329 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x14u;  // 006A632F lea ecx, [esp+0x14]
    c.eax = c.eax + 0x2u;  // 006A6333 add eax, 0x02
    Push(c, c.ecx);  // 006A6336 push ecx
    Push(c, c.eax);  // 006A6337 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x11u));  // 006A6338 mov byte ptr [esp+0x5C], 0x11
    CallAt(c, R32(0x9222BCu), 0x006A6343);  // 006A633D call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A6343 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006A6346 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A634A mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006A6354);  // 006A634F call 0x0011D640
    Push(c, 0x83AE6Cu);  // 006A6354 push 0x83AE6C
    c.ecx = c.esp + 0x18u;  // 006A6359 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A6362);  // 006A635D call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006A6362 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006A6368 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x14u;  // 006A636E lea ecx, [esp+0x14]
    c.eax = c.eax + 0x3u;  // 006A6372 add eax, 0x03
    Push(c, c.ecx);  // 006A6375 push ecx
    Push(c, c.eax);  // 006A6376 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x12u));  // 006A6377 mov byte ptr [esp+0x5C], 0x12
    CallAt(c, R32(0x9222BCu), 0x006A6382);  // 006A637C call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A6382 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006A6385 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A6389 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006A6393);  // 006A638E call 0x0011D640
    Push(c, 0x83AE6Cu);  // 006A6393 push 0x83AE6C
    c.ecx = c.esp + 0x18u;  // 006A6398 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A63A1);  // 006A639C call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006A63A1 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006A63A7 mov eax, [edx+0x850]
    W8(c.esp + 0x54u, uint8_t(0x13u));  // 006A63AD mov byte ptr [esp+0x54], 0x13
    c.eax = c.eax + 0x4u;  // 006A63B2 add eax, 0x04
    c.ecx = c.esp + 0x14u;  // 006A63B5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006A63B9 push ecx
    Push(c, c.eax);  // 006A63BA push eax
    CallAt(c, R32(0x9222BCu), 0x006A63C1);  // 006A63BB call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A63C1 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006A63C4 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A63C8 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006A63D2);  // 006A63CD call 0x0011D640
    Push(c, 0x83AE6Cu);  // 006A63D2 push 0x83AE6C
    c.ecx = c.esp + 0x18u;  // 006A63D7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A63E0);  // 006A63DB call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006A63E0 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006A63E6 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x14u;  // 006A63EC lea ecx, [esp+0x14]
    c.eax = c.eax + 0x5u;  // 006A63F0 add eax, 0x05
    Push(c, c.ecx);  // 006A63F3 push ecx
    Push(c, c.eax);  // 006A63F4 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x14u));  // 006A63F5 mov byte ptr [esp+0x5C], 0x14
    CallAt(c, R32(0x9222BCu), 0x006A6400);  // 006A63FA call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A6400 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006A6403 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A6407 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006A6411);  // 006A640C call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A6411 mov eax, [0x00921F94]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9F0u)));  // 006A6416 mov cl, byte ptr [eax+0x9F0]
    if ((c.ecx & 0xFF) != 0) goto loc_006A670E;  // 006A641E jnz 0x006A670E
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006A6424 or ebp, 0xFFFFFFFF
    SetLow8(c.ebx, 0x19u);  // 006A6427 mov bl, 0x19
    c.esp = c.esp;  // 006A6429 lea esp, [esp]
loc_006A6430:
    c.edx = R32(c.eax + 0x4u);  // 006A6430 mov edx, [eax+0x04]
    c.ecx = 0xB92BA45u;  // 006A6433 mov ecx, 0xB92BA45
    Push(c, c.ecx);  // 006A6438 push ecx
    Push(c, c.ecx);  // 006A6439 push ecx
    c.ecx = c.esp;  // 006A643A mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006A643C mov [esp+0x2C], esp
    W32(c.ecx, c.edx);  // 006A6440 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x006A6447);  // 006A6442 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006A6447 add esp, 0x08
    c.ebp = c.ebp + 1u;  // 006A644A inc ebp
    if (c.ebp > 0x4u) goto loc_006A64F2;  // 006A644E jnbe 0x006A64F2
    switch (R32(c.ebp * 4 + 0x6A677Cu)) {  // 006A6454 jmp [ebp*4+0x6A677C]
    case 0x6A645Bu: goto loc_006A645B;
    case 0x6A647Eu: goto loc_006A647E;
    case 0x6A6496u: goto loc_006A6496;
    case 0x6A64AEu: goto loc_006A64AE;
    case 0x6A64C6u: goto loc_006A64C6;
    default: return Jump(c, R32(c.ebp * 4 + 0x6A677Cu));
    }
loc_006A645B:
    Push(c, 0x8173B4u);  // 006A645B push 0x8173B4
    CallAt(c, 0x005B45B0, 0x006A6465);  // 006A6460 call 0x005B45B0
    c.ecx = R32(0x922EC0u);  // 006A6465 mov ecx, [0x00922EC0]
    c.eax = R32(0x921F94u);  // 006A646B mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006A6470 mov eax, [eax+0x850]
    Push(c, c.ecx);  // 006A6476 push ecx
    Push(c, 0xCEA96D84u);  // 006A6477 push 0xCEA96D84
    goto loc_006A64E8;  // 006A647C jmp 0x006A64E8
loc_006A647E:
    Push(c, 0x8173ACu);  // 006A647E push 0x8173AC
    CallAt(c, 0x005B45B0, 0x006A6488);  // 006A6483 call 0x005B45B0
    c.ecx = R32(0x922EC0u);  // 006A6488 mov ecx, [0x00922EC0]
    Push(c, c.ecx);  // 006A648E push ecx
    Push(c, 0xCEA96D87u);  // 006A648F push 0xCEA96D87
    goto loc_006A64DC;  // 006A6494 jmp 0x006A64DC
loc_006A6496:
    Push(c, 0x8173A4u);  // 006A6496 push 0x8173A4
    CallAt(c, 0x005B45B0, 0x006A64A0);  // 006A649B call 0x005B45B0
    c.ecx = R32(0x922EC0u);  // 006A64A0 mov ecx, [0x00922EC0]
    Push(c, c.ecx);  // 006A64A6 push ecx
    Push(c, 0xCEA96D86u);  // 006A64A7 push 0xCEA96D86
    goto loc_006A64DC;  // 006A64AC jmp 0x006A64DC
loc_006A64AE:
    Push(c, 0x81739Cu);  // 006A64AE push 0x81739C
    CallAt(c, 0x005B45B0, 0x006A64B8);  // 006A64B3 call 0x005B45B0
    c.ecx = R32(0x922EC0u);  // 006A64B8 mov ecx, [0x00922EC0]
    Push(c, c.ecx);  // 006A64BE push ecx
    Push(c, 0xCEA96D81u);  // 006A64BF push 0xCEA96D81
    goto loc_006A64DC;  // 006A64C4 jmp 0x006A64DC
loc_006A64C6:
    Push(c, 0x817394u);  // 006A64C6 push 0x817394
    CallAt(c, 0x005B45B0, 0x006A64D0);  // 006A64CB call 0x005B45B0
    c.ecx = R32(0x922EC0u);  // 006A64D0 mov ecx, [0x00922EC0]
    Push(c, c.ecx);  // 006A64D6 push ecx
    Push(c, 0x9573AA59u);  // 006A64D7 push 0x9573AA59
loc_006A64DC:
    c.edx = R32(0x921F94u);  // 006A64DC mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006A64E2 mov eax, [edx+0x850]
loc_006A64E8:
    Push(c, c.eax);  // 006A64E8 push eax
    CallAt(c, R32(0x9222C4u), 0x006A64EF);  // 006A64E9 call [0x009222C4]
    c.esp = c.esp + 0x10u;  // 006A64EF add esp, 0x10
loc_006A64F2:
    c.eax = R32(0x921F94u);  // 006A64F2 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x9C0u);  // 006A64F7 mov ecx, [eax+0x9C0]
    if (c.ecx == 0x1u) {  // 006A6500 jnz 0x006A6537
        Push(c, 0x83AE34u);  // 006A6502 push 0x83AE34
        c.ecx = c.esp + 0x18u;  // 006A6507 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x006A6510);  // 006A650B call 0x0011EB50
        c.edx = R32(0x921F94u);  // 006A6510 mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0x850u);  // 006A6516 mov eax, [edx+0x850]
        c.ecx = c.esp + 0x14u;  // 006A651C lea ecx, [esp+0x14]
        c.eax = c.eax + 1u;  // 006A6520 inc eax
        Push(c, c.ecx);  // 006A6521 push ecx
        Push(c, c.eax);  // 006A6522 push eax
        W8(c.esp + 0x5Cu, uint8_t(0x15u));  // 006A6523 mov byte ptr [esp+0x5C], 0x15
        CallAt(c, R32(0x9222BCu), 0x006A652E);  // 006A6528 call [0x009222BC]
        c.ecx = c.esp + 0x1Cu;  // 006A652E lea ecx, [esp+0x1C]
        goto loc_006A661B;  // 006A6532 jmp 0x006A661B
    }
    if (c.ecx == 0x2u) {  // 006A653A jnz 0x006A6573
        Push(c, 0x83AE34u);  // 006A653C push 0x83AE34
        c.ecx = c.esp + 0x14u;  // 006A6541 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006A654A);  // 006A6545 call 0x0011EB50
        c.edx = R32(0x921F94u);  // 006A654A mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0x850u);  // 006A6550 mov eax, [edx+0x850]
        c.ecx = c.esp + 0x10u;  // 006A6556 lea ecx, [esp+0x10]
        c.eax = c.eax + 0x2u;  // 006A655A add eax, 0x02
        Push(c, c.ecx);  // 006A655D push ecx
        Push(c, c.eax);  // 006A655E push eax
        W8(c.esp + 0x5Cu, uint8_t(0x16u));  // 006A655F mov byte ptr [esp+0x5C], 0x16
        CallAt(c, R32(0x9222BCu), 0x006A656A);  // 006A6564 call [0x009222BC]
        c.ecx = c.esp + 0x18u;  // 006A656A lea ecx, [esp+0x18]
        goto loc_006A661B;  // 006A656E jmp 0x006A661B
    }
    if (c.ecx == 0x3u) {  // 006A6576 jnz 0x006A65AC
        Push(c, 0x83AE34u);  // 006A6578 push 0x83AE34
        c.ecx = c.esp + 0x1Cu;  // 006A657D lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x006A6586);  // 006A6581 call 0x0011EB50
        c.edx = R32(0x921F94u);  // 006A6586 mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0x850u);  // 006A658C mov eax, [edx+0x850]
        c.ecx = c.esp + 0x18u;  // 006A6592 lea ecx, [esp+0x18]
        c.eax = c.eax + 0x3u;  // 006A6596 add eax, 0x03
        Push(c, c.ecx);  // 006A6599 push ecx
        Push(c, c.eax);  // 006A659A push eax
        W8(c.esp + 0x5Cu, uint8_t(0x17u));  // 006A659B mov byte ptr [esp+0x5C], 0x17
        CallAt(c, R32(0x9222BCu), 0x006A65A6);  // 006A65A0 call [0x009222BC]
        c.ecx = c.esp + 0x20u;  // 006A65A6 lea ecx, [esp+0x20]
        goto loc_006A661B;  // 006A65AA jmp 0x006A661B
    }
    if (c.ecx == 0x4u) {  // 006A65AF jnz 0x006A65E5
        Push(c, 0x83AE34u);  // 006A65B1 push 0x83AE34
        c.ecx = c.esp + 0x20u;  // 006A65B6 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x006A65BF);  // 006A65BA call 0x0011EB50
        c.edx = R32(0x921F94u);  // 006A65BF mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0x850u);  // 006A65C5 mov eax, [edx+0x850]
        c.ecx = c.esp + 0x1Cu;  // 006A65CB lea ecx, [esp+0x1C]
        c.eax = c.eax + 0x4u;  // 006A65CF add eax, 0x04
        Push(c, c.ecx);  // 006A65D2 push ecx
        Push(c, c.eax);  // 006A65D3 push eax
        W8(c.esp + 0x5Cu, uint8_t(0x18u));  // 006A65D4 mov byte ptr [esp+0x5C], 0x18
        CallAt(c, R32(0x9222BCu), 0x006A65DF);  // 006A65D9 call [0x009222BC]
        c.ecx = c.esp + 0x24u;  // 006A65DF lea ecx, [esp+0x24]
        goto loc_006A661B;  // 006A65E3 jmp 0x006A661B
    }
    if (c.ecx != 0x5u) goto loc_006A662D;  // 006A65E8 jnz 0x006A662D
    Push(c, 0x83AE34u);  // 006A65EA push 0x83AE34
    c.ecx = c.esp + 0x24u;  // 006A65EF lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006A65F8);  // 006A65F3 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006A65F8 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006A65FE mov eax, [edx+0x850]
    c.ecx = c.esp + 0x20u;  // 006A6604 lea ecx, [esp+0x20]
    c.eax = c.eax + 0x5u;  // 006A6608 add eax, 0x05
    Push(c, c.ecx);  // 006A660B push ecx
    Push(c, c.eax);  // 006A660C push eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 006A660D mov byte ptr [esp+0x5C], bl
    CallAt(c, R32(0x9222BCu), 0x006A6617);  // 006A6611 call [0x009222BC]
    c.ecx = c.esp + 0x28u;  // 006A6617 lea ecx, [esp+0x28]
loc_006A661B:
    c.esp = c.esp + 0x8u;  // 006A661B add esp, 0x08
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A661E mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006A6628);  // 006A6623 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A6628 mov eax, [0x00921F94]
loc_006A662D:
    c.ecx = 0u;  // 006A662D xor ecx, ecx
    c.edx = c.ebp + 0x1u;  // 006A662F lea edx, [ebp+0x01]
    SetLow8(c.ecx, (int32_t(c.edx) > int32_t(0x4u)) ? 1u : 0u);  // 006A6635 setnle cl
    if (c.ecx != 0) goto loc_006A6702;  // 006A663A jnz 0x006A6702
    c.ecx = R32(c.eax + 0x9E0u);  // 006A6640 mov ecx, [eax+0x9E0]
    c.edx = 0u;  // 006A6646 xor edx, edx
    c.esi = 0u;  // 006A6648 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 006A664C setnle dl
    c.ecx = c.edx;  // 006A664F mov ecx, edx
    if (c.ecx == 0) goto loc_006A66F2;  // 006A6653 jz 0x006A66F2
    c.esp = c.esp;  // 006A6659 lea esp, [esp]
loc_006A6660:
    c.edi = c.eax + 0x9D8u;  // 006A6660 lea edi, [eax+0x9D8]
    if (c.esi < R32(c.edi + 0x8u)) {  // 006A6669 jnb 0x006A6672
        c.eax = R32(c.edi);  // 006A666B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 006A666D lea eax, [eax+esi*4]
        goto loc_006A6686;  // 006A6670 jmp 0x006A6686
    }
    c.eax = c.esi + 0x1u;  // 006A6672 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006A6675 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006A6678 push ecx
    Push(c, c.eax);  // 006A6679 push eax
    c.ecx = c.edi;  // 006A667A mov ecx, edi
    CallAt(c, 0x00015A90, 0x006A6681);  // 006A667C call 0x00015A90
    c.edx = R32(c.edi);  // 006A6681 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 006A6683 lea eax, [edx+esi*4]
loc_006A6686:
    c.eax = R32(c.eax);  // 006A6686 mov eax, [eax]
    Push(c, c.eax);  // 006A6688 push eax
    c.ecx = c.esp + 0x44u;  // 006A6689 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006A668D push ecx
    CallAt(c, R32(0x922B20u), 0x006A6694);  // 006A668E call [0x00922B20]
    c.edx = R32(c.eax);  // 006A6694 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 006A6696 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006A669A mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 006A669D mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 006A66A1 mov edx, [eax+0x08]
    c.eax = R32(0x921F94u);  // 006A66A4 mov eax, [0x00921F94]
    c.ecx = c.esp + 0x3Cu;  // 006A66A9 lea ecx, [esp+0x3C]
    W32(c.esp + 0x44u, c.edx);  // 006A66AD mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x850u);  // 006A66B1 mov eax, [eax+0x850]
    Push(c, c.ecx);  // 006A66B7 push ecx
    Push(c, c.eax);  // 006A66B8 push eax
    CallAt(c, R32(0x9222CCu), 0x006A66BF);  // 006A66B9 call [0x009222CC]
    c.edx = R32(0x921F94u);  // 006A66BF mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006A66C5 mov eax, [edx+0x850]
    Push(c, c.eax);  // 006A66CB push eax
    CallAt(c, R32(0x9222D4u), 0x006A66D2);  // 006A66CC call [0x009222D4]
    c.eax = R32(0x921F94u);  // 006A66D2 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x9E0u);  // 006A66D7 mov ecx, [eax+0x9E0]
    c.esp = c.esp + 0x14u;  // 006A66DD add esp, 0x14
    c.edx = 0u;  // 006A66E0 xor edx, edx
    c.esi = c.esi + 1u;  // 006A66E2 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006A66E5 setl dl
    c.ecx = c.edx;  // 006A66E8 mov ecx, edx
    if (c.ecx != 0) goto loc_006A6660;  // 006A66EC jnz 0x006A6660
loc_006A66F2:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9F0u)));  // 006A66F2 mov cl, byte ptr [eax+0x9F0]
    if ((c.ecx & 0xFF) == 0) goto loc_006A6430;  // 006A66FA jz 0x006A6430
    goto loc_006A670E;  // 006A6700 jmp 0x006A670E
loc_006A6702:
    W8(c.eax + 0x9F0u, uint8_t(0x1u));  // 006A6702 mov byte ptr [eax+0x9F0], 0x01
    c.eax = R32(0x921F94u);  // 006A6709 mov eax, [0x00921F94]
loc_006A670E:
    if (c.eax != 0) {  // 006A6710 jz 0x006A6717
        c.esi = c.eax + 0x4u;  // 006A6712 lea esi, [eax+0x04]
        goto loc_006A6719;  // 006A6715 jmp 0x006A6719
    }
    c.esi = 0u;  // 006A6717 xor esi, esi
loc_006A6719:
    c.eax = c.esp + 0x24u;  // 006A6719 lea eax, [esp+0x24]
    Push(c, 0x815D38u);  // 006A671D push 0x815D38
    Push(c, c.eax);  // 006A6722 push eax
    CallAt(c, 0x0011D890, 0x006A6728);  // 006A6723 call 0x0011D890
    c.eax = R32(c.eax);  // 006A6728 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006A672A mov ecx, [esi]
    Push(c, c.eax);  // 006A672C push eax
    Push(c, c.ecx);  // 006A672D push ecx
    CallAt(c, R32(0x9221A4u), 0x006A6734);  // 006A672E call [0x009221A4]
    c.eax = R32(c.esp + 0x38u);  // 006A6734 mov eax, [esp+0x38]
    c.esp = c.esp + 0x10u;  // 006A6738 add esp, 0x10
    ua = c.eax;
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 006A673D mov byte ptr [esp+0x54], 0x00
    if (ua != 0) {  // 006A6742 jz 0x006A674D
        Push(c, c.eax);  // 006A6744 push eax
        CallAt(c, 0x002F5E10, 0x006A674A);  // 006A6745 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A674A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x60u);  // 006A674D mov eax, [esp+0x60]
    ua = c.eax;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 006A6753 mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != 0) {  // 006A675B jz 0x006A6766
        Push(c, c.eax);  // 006A675D push eax
        CallAt(c, 0x002F5E10, 0x006A6763);  // 006A675E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A6763 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 006A6766 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 006A676A pop edi
    c.esi = Pop(c);  // 006A676B pop esi
    c.ebp = Pop(c);  // 006A676C pop ebp
    W32(c.fs_base, c.ecx);  // 006A676D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A6774 pop ebx
    c.esp = c.esp + 0x48u;  // 006A6775 add esp, 0x48
    return Ret(c);  // 006A6778 ret
}

// BroLvl_omaha_beach_VehicleThink (006A7C40): calls Scr_EndOnString ("death"), Scr_EndOnString ("stop_vehicle_think"), ScrField_FD2768EA_IsSet_OMAHEACH, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_GetVehicleNodeArray ("targetname", "crashpath"), the script interface's ScrVehNode_GetOrigin, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's ScrVehNode_GetOrigin, the script interface's Scr_Distance, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetTargetname ("target"), the script interface's GScr_GetVehicleNode, ScrCall_ScrVehNode_GetTarget, ScrCall_ScrVehNode_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetTarget, ScrCall_ScrVehNode_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's BroLvl_prologue_VarsF_Get, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's BroLvl_prologue_VarsF_Get, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's GScr_Vehicle_SetWaitNode, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrWait_NotifyName ("reached_wait_node"), the script interface's GScr_IsAlive, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's GScr_Vehicle_SetWaitNode, ScrWait_NotifyName ("reached_wait_node"), DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, the script interface's GScr_Vehicle_SetSpeed ("wait_node"), Scr_HashName ("reached_specified_waitnode"), the script interface's Scr_QueueNotify, ScrWait_NotifyName ("Vehicle_go"), the script interface's GScr_Vehicle_SetSpeedMode2, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, Scr_Free ("mortar_sink"), Scr_Free, Scr_HashName ("crashpath"), the script interface's Scr_QueueNotify, the script interface's BroLvl_prologue_VarsD_Set, DynArray_ReserveIntNeg1_PROLOGUE ("targetname"), ScrCall_ScrVehNode_GetTarget, the script interface's GScr_GetVehicleNode, the script interface's Vehicle_AttachPath (notify hashes 0xFFFFFFFF, 0xFD2768EA, 0x80044F23, 0x434381BD, 0x40A00000, 0x41200000, 0xA2253FFD); sets to 1 the bytes +0x98, +0x98, +0x98, +0x98, +0x98, +0x98, +0x98, +0x98 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_VehicleThink(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A7C40 push 0xFFFFFFFF
    Push(c, 0x35CFAAu);  // 006A7C42 push 0x35CFAA
    c.eax = R32(c.fs_base);  // 006A7C47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A7C4D push eax
    W32(c.fs_base, c.esp);  // 006A7C4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x80u;  // 006A7C55 sub esp, 0x80
    Push(c, c.ebx);  // 006A7C5B push ebx
    Push(c, c.ebp);  // 006A7C5C push ebp
    c.ebx = 0u;  // 006A7C5D xor ebx, ebx
    Push(c, c.esi);  // 006A7C5F push esi
    Push(c, c.edi);  // 006A7C60 push edi
    W32(c.esp + 0x54u, c.ebx);  // 006A7C61 mov [esp+0x54], ebx
    W32(c.esp + 0x58u, c.ebx);  // 006A7C65 mov [esp+0x58], ebx
    W32(c.esp + 0x5Cu, c.ebx);  // 006A7C69 mov [esp+0x5C], ebx
    W32(c.esp + 0x98u, c.ebx);  // 006A7C6D mov [esp+0x98], ebx
    W32(c.esp + 0x48u, c.ebx);  // 006A7C74 mov [esp+0x48], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 006A7C78 mov [esp+0x4C], ebx
    W32(c.esp + 0x50u, c.ebx);  // 006A7C7C mov [esp+0x50], ebx
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xA4u)));  // 006A7C80 mov al, byte ptr [esp+0xA4]
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006A7C87 mov cl, byte ptr [0x00922ED0]
    c.edi = R32(c.esp + 0xA0u);  // 006A7C8D mov edi, [esp+0xA0]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006A7C94 or ebp, 0xFFFFFFFF
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 006A7C99 mov byte ptr [esp+0x98], 0x01
    W32(c.esp + 0x20u, c.ebp);  // 006A7CA1 mov [esp+0x20], ebp
    W32(c.esp + 0x18u, c.ebp);  // 006A7CA5 mov [esp+0x18], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 006A7CA9 mov [esp+0x2C], ebp
    if (ua != ub) {  // 006A7CAD jz 0x006A7CB3
        if ((c.eax & 0xFF) != 0) goto loc_006A7CC9;  // 006A7CB1 jnz 0x006A7CC9
    }
    Push(c, 0x831F60u);  // 006A7CB3 push 0x831F60
    Push(c, c.ecx);  // 006A7CB8 push ecx
    c.eax = c.esp;  // 006A7CB9 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006A7CBB mov [esp+0x4C], esp
    W32(c.eax, c.edi);  // 006A7CBF mov [eax], edi
    CallAt(c, 0x0011D930, 0x006A7CC6);  // 006A7CC1 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006A7CC6 add esp, 0x08
loc_006A7CC9:
    Push(c, 0x81193Cu);  // 006A7CC9 push 0x81193C
    Push(c, c.ecx);  // 006A7CCE push ecx
    c.eax = c.esp;  // 006A7CCF mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006A7CD1 mov [esp+0x4C], esp
    W32(c.eax, c.edi);  // 006A7CD5 mov [eax], edi
    CallAt(c, 0x0011D930, 0x006A7CDC);  // 006A7CD7 call 0x0011D930
    c.esp = c.esp + 0x4u;  // 006A7CDC add esp, 0x04
    c.eax = c.esp;  // 006A7CDF mov eax, esp
    c.esi = c.esp + 0x17u;  // 006A7CE1 lea esi, [esp+0x17]
    W32(c.esp + 0x48u, c.esp);  // 006A7CE5 mov [esp+0x48], esp
    W32(c.eax, c.edi);  // 006A7CE9 mov [eax], edi
    CallAt(c, 0x00699DC0, 0x006A7CF0);  // 006A7CEB call 0x00699DC0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006A7CF0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006A7CF2 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 006A7CF7 jnz 0x006A7D0B
        c.eax = R32(c.esp + 0x54u);  // 006A7CF9 mov eax, [esp+0x54]
        W32(c.esp + 0x98u, c.ebp);  // 006A7CFD mov [esp+0x98], ebp
        zf = c.eax == c.ebx;  // 006A7D04 cmp eax, ebx
        goto loc_006A8423;  // 006A7D06 jmp 0x006A8423
    }
    Push(c, 0xCu);  // 006A7D0B push 0x0C
    CallAt(c, R32(0x922928u), 0x006A7D13);  // 006A7D0D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A7D13 add esp, 0x04
    if (c.eax != c.ebx) {  // 006A7D18 jz 0x006A7D2C
        W32(c.eax, 0x7F5BA0u);  // 006A7D1A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69C020u);  // 006A7D20 mov dword ptr [eax+0x04], 0x69C020
        W32(c.eax + 0x8u, c.edi);  // 006A7D27 mov [eax+0x08], edi
        goto loc_006A7D2E;  // 006A7D2A jmp 0x006A7D2E
    }
    c.eax = 0u;  // 006A7D2C xor eax, eax
loc_006A7D2E:
    Push(c, c.ebx);  // 006A7D2E push ebx
    Push(c, c.eax);  // 006A7D2F push eax
    Push(c, c.edi);  // 006A7D30 push edi
    Push(c, c.ebx);  // 006A7D31 push ebx
    Push(c, c.ebx);  // 006A7D32 push ebx
    Push(c, c.ebx);  // 006A7D33 push ebx
    CallAt(c, R32(0x92216Cu), 0x006A7D3A);  // 006A7D34 call [0x0092216C]
    Push(c, c.edi);  // 006A7D3A push edi
    CallAt(c, 0x0011DB20, 0x006A7D40);  // 006A7D3B call 0x0011DB20
    c.esi = c.eax;  // 006A7D40 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 006A7D42 add esp, 0x1C
    if (c.esi == c.ebx) {  // 006A7D47 jnz 0x006A7D4E
        c.esi = 0x922E94u;  // 006A7D49 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 006A7D4E push 0xFD2768EA
    c.ecx = c.esi;  // 006A7D53 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006A7D5A);  // 006A7D55 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006A7D5C jnz 0x006A7D6B
        Push(c, c.ebp);  // 006A7D5E push ebp
        Push(c, 0xFD2768EAu);  // 006A7D5F push 0xFD2768EA
        c.ecx = c.esi;  // 006A7D64 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006A7D6B);  // 006A7D66 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 006A7D6B mov esi, [eax]
    Push(c, 0x82DDA8u);  // 006A7D6D push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 006A7D72 lea ecx, [esp+0x28]
    W32(c.esp + 0x48u, c.esi);  // 006A7D76 mov [esp+0x48], esi
    W32(c.esp + 0x18u, c.esi);  // 006A7D7A mov [esp+0x18], esi
    CallAt(c, 0x0011EB50, 0x006A7D83);  // 006A7D7E call 0x0011EB50
    SetLow8(c.ebx, 0x2u);  // 006A7D83 mov bl, 0x02
    Push(c, 0x7F81C0u);  // 006A7D85 push 0x7F81C0
    c.ecx = c.esp + 0x20u;  // 006A7D8A lea ecx, [esp+0x20]
    W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 006A7D8E mov byte ptr [esp+0x9C], bl
    CallAt(c, 0x0011EB50, 0x006A7D9A);  // 006A7D95 call 0x0011EB50
    c.eax = c.esp + 0x54u;  // 006A7D9A lea eax, [esp+0x54]
    Push(c, c.eax);  // 006A7D9E push eax
    c.ecx = c.esp + 0x28u;  // 006A7D9F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006A7DA3 push ecx
    c.edx = c.esp + 0x24u;  // 006A7DA4 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006A7DA8 push edx
    W8(c.esp + 0xA4u, uint8_t(0x3u));  // 006A7DA9 mov byte ptr [esp+0xA4], 0x03
    CallAt(c, 0x0011F320, 0x006A7DB6);  // 006A7DB1 call 0x0011F320
    c.esp = c.esp + 0xCu;  // 006A7DB6 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 006A7DB9 lea ecx, [esp+0x1C]
    W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 006A7DBD mov byte ptr [esp+0x98], bl
    CallAt(c, 0x0011D640, 0x006A7DC9);  // 006A7DC4 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 006A7DC9 lea ecx, [esp+0x24]
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 006A7DCD mov byte ptr [esp+0x98], 0x01
    CallAt(c, 0x0011D640, 0x006A7DDA);  // 006A7DD5 call 0x0011D640
    if (c.esi == c.ebp) goto loc_006A803D;  // 006A7DDC jz 0x006A803D
loc_006A7DE2:
    c.eax = R32(c.esp + 0x58u);  // 006A7DE2 mov eax, [esp+0x58]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x80u);  // 006A7DE8 mov dword ptr [esp+0x1C], 0x80
    if (ua == 0) goto loc_006A7F3C;  // 006A7DF0 jz 0x006A7F3C
    c.edx = R32(c.esp + 0x5Cu);  // 006A7DF6 mov edx, [esp+0x5C]
    c.eax = 0u;  // 006A7DFA xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 006A7DFE setnle al
    if (c.eax == 0) goto loc_006A7F3C;  // 006A7E03 jz 0x006A7F3C
    c.edi = 0u;  // 006A7E09 xor edi, edi
    c.esi = 0x1u;  // 006A7E0B mov esi, 0x01
loc_006A7E10:
    c.eax = R32(c.esp + 0x14u);  // 006A7E10 mov eax, [esp+0x14]
    Push(c, c.eax);  // 006A7E14 push eax
    c.ecx = c.esp + 0x7Cu;  // 006A7E15 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 006A7E19 push ecx
    CallAt(c, R32(0x922AF0u), 0x006A7E20);  // 006A7E1A call [0x00922AF0]
    c.edx = R32(c.eax);  // 006A7E20 mov edx, [eax]
    W32(c.esp + 0x68u, c.edx);  // 006A7E22 mov [esp+0x68], edx
    c.ecx = R32(c.eax + 0x4u);  // 006A7E26 mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.ecx);  // 006A7E29 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006A7E2D mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x64u);  // 006A7E30 mov eax, [esp+0x64]
    c.ebx = c.esi - 0x1u;  // 006A7E34 lea ebx, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 006A7E37 add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x68u, c.edx);  // 006A7E3C mov [esp+0x68], edx
    if (ua < ub) {  // 006A7E40 jnb 0x006A7E4A
        c.eax = R32(c.esp + 0x54u);  // 006A7E42 mov eax, [esp+0x54]
        c.eax = c.eax + c.edi;  // 006A7E46 add eax, edi
        goto loc_006A7E5F;  // 006A7E48 jmp 0x006A7E5F
    }
    c.ecx = c.esi + 0x3u;  // 006A7E4A lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A7E4D push ecx
    Push(c, c.esi);  // 006A7E4E push esi
    c.ecx = c.esp + 0x5Cu;  // 006A7E4F lea ecx, [esp+0x5C]
    CallAt(c, 0x0045C4A0, 0x006A7E58);  // 006A7E53 call 0x0045C4A0
    c.edx = R32(c.esp + 0x54u);  // 006A7E58 mov edx, [esp+0x54]
    c.eax = c.edi + c.edx * 1;  // 006A7E5C lea eax, [edi+edx*1]
loc_006A7E5F:
    c.eax = R32(c.eax);  // 006A7E5F mov eax, [eax]
    Push(c, c.eax);  // 006A7E61 push eax
    c.ecx = c.esp + 0x88u;  // 006A7E62 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 006A7E69 push ecx
    CallAt(c, R32(0x922AF0u), 0x006A7E70);  // 006A7E6A call [0x00922AF0]
    c.edx = R32(c.eax);  // 006A7E70 mov edx, [eax]
    W32(c.esp + 0x74u, c.edx);  // 006A7E72 mov [esp+0x74], edx
    c.ecx = R32(c.eax + 0x4u);  // 006A7E76 mov ecx, [eax+0x04]
    W32(c.esp + 0x78u, c.ecx);  // 006A7E79 mov [esp+0x78], ecx
    c.edx = R32(c.eax + 0x8u);  // 006A7E7D mov edx, [eax+0x08]
    c.eax = c.esp + 0x68u;  // 006A7E80 lea eax, [esp+0x68]
    Push(c, c.eax);  // 006A7E84 push eax
    c.ecx = c.esp + 0x78u;  // 006A7E85 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 006A7E89 push ecx
    W32(c.esp + 0x84u, c.edx);  // 006A7E8A mov [esp+0x84], edx
    CallAt(c, R32(0x922268u), 0x006A7E97);  // 006A7E91 call [0x00922268]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x2Cu)));  // 006A7E97 cvtsi2ss xmm0, [esp+0x2C]
    FstpF(c, c.esp + 0x40u);  // 006A7E9D fstp [esp+0x40]
    c.ebp = R32(c.esp + 0x40u);  // 006A7EA1 mov ebp, [esp+0x40]
    c.esp = c.esp + 0x10u;  // 006A7EA5 add esp, 0x10
    W32(c.esp + 0x34u, c.ebp);  // 006A7EA8 mov [esp+0x34], ebp
    if (c.xmm[0].f[0] > F(c.esp + 0x34u)) {  // 006A7EB1 jbe 0x006A7EBA
        c.eax = 0x1u;  // 006A7EB3 mov eax, 0x01
        goto loc_006A7EBC;  // 006A7EB8 jmp 0x006A7EBC
    }
    c.eax = 0u;  // 006A7EBA xor eax, eax
loc_006A7EBC:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006A7EBC cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006A7EC7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006A7F22;  // 006A7ECB jnp 0x006A7F22
    if (c.ebx < R32(c.esp + 0x5Cu)) {  // 006A7ED1 jnb 0x006A7EDC
        c.edx = R32(c.esp + 0x54u);  // 006A7ED3 mov edx, [esp+0x54]
        c.eax = c.edi + c.edx * 1;  // 006A7ED7 lea eax, [edi+edx*1]
        goto loc_006A7EF1;  // 006A7EDA jmp 0x006A7EF1
    }
    c.eax = c.esi + 0x3u;  // 006A7EDC lea eax, [esi+0x03]
    Push(c, c.eax);  // 006A7EDF push eax
    Push(c, c.esi);  // 006A7EE0 push esi
    c.ecx = c.esp + 0x5Cu;  // 006A7EE1 lea ecx, [esp+0x5C]
    CallAt(c, 0x0045C4A0, 0x006A7EEA);  // 006A7EE5 call 0x0045C4A0
    c.ecx = R32(c.esp + 0x54u);  // 006A7EEA mov ecx, [esp+0x54]
    c.eax = c.edi + c.ecx * 1;  // 006A7EEE lea eax, [edi+ecx*1]
loc_006A7EF1:
    c.edx = R32(c.eax);  // 006A7EF1 mov edx, [eax]
    W32(c.esp + 0x34u, c.ebp);  // 006A7EF3 mov [esp+0x34], ebp
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006A7EF7 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006A7F04 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x20u, c.edx);  // 006A7F08 mov [esp+0x20], edx
    if (EvenParity(ua & ub)) {  // 006A7F0C jnp 0x006A7F18
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 006A7F0E cvttss2si eax, xmm0
        W32(c.esp + 0x1Cu, c.eax);  // 006A7F12 mov [esp+0x1C], eax
        goto loc_006A7F22;  // 006A7F16 jmp 0x006A7F22
    }
    c.ecx = R32(0x922EC0u);  // 006A7F18 mov ecx, [0x00922EC0]
    W32(c.esp + 0x1Cu, c.ecx);  // 006A7F1E mov [esp+0x1C], ecx
loc_006A7F22:
    c.ebx = R32(c.esp + 0x5Cu);  // 006A7F22 mov ebx, [esp+0x5C]
    c.esi = c.esi + 1u;  // 006A7F26 inc esi
    c.eax = 0u;  // 006A7F27 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006A7F29 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006A7F2C lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebx)) ? 1u : 0u);  // 006A7F31 setl al
    if (c.eax != 0) goto loc_006A7E10;  // 006A7F36 jnz 0x006A7E10
loc_006A7F3C:
    if (R32(c.esp + 0x20u) != 0xFFFFFFFFu) {  // 006A7F41 jz 0x006A7FAC
        Push(c, 0x833AD0u);  // 006A7F43 push 0x833AD0
        c.ecx = c.esp + 0x28u;  // 006A7F48 lea ecx, [esp+0x28]
        CallAt(c, 0x0011EB50, 0x006A7F51);  // 006A7F4C call 0x0011EB50
        c.eax = c.esp + 0x38u;  // 006A7F51 lea eax, [esp+0x38]
        Push(c, c.eax);  // 006A7F55 push eax
        c.ecx = c.esp + 0x18u;  // 006A7F56 lea ecx, [esp+0x18]
        W8(c.esp + 0x9Cu, uint8_t(0x4u));  // 006A7F5A mov byte ptr [esp+0x9C], 0x04
        CallAt(c, 0x00119B70, 0x006A7F67);  // 006A7F62 call 0x00119B70
        Push(c, 0x0u);  // 006A7F67 push 0x00
        Push(c, 0x0u);  // 006A7F69 push 0x00
        c.ecx = c.esp + 0x2Cu;  // 006A7F6B lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006A7F6F push ecx
        Push(c, c.eax);  // 006A7F70 push eax
        W8(c.esp + 0xA8u, uint8_t(0x5u));  // 006A7F71 mov byte ptr [esp+0xA8], 0x05
        CallAt(c, R32(0x9221D0u), 0x006A7F7F);  // 006A7F79 call [0x009221D0]
        c.esp = c.esp + 0x10u;  // 006A7F7F add esp, 0x10
        c.ecx = c.esp + 0x38u;  // 006A7F82 lea ecx, [esp+0x38]
        W8(c.esp + 0x98u, uint8_t(0x4u));  // 006A7F86 mov byte ptr [esp+0x98], 0x04
        CallAt(c, 0x0011D640, 0x006A7F93);  // 006A7F8E call 0x0011D640
        c.ecx = c.esp + 0x24u;  // 006A7F93 lea ecx, [esp+0x24]
        W8(c.esp + 0x98u, uint8_t(0x1u));  // 006A7F97 mov byte ptr [esp+0x98], 0x01
        CallAt(c, 0x0011D640, 0x006A7FA4);  // 006A7F9F call 0x0011D640
        W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006A7FA4 mov dword ptr [esp+0x20], 0xFFFFFFFF
    }
    c.edx = c.esp + 0x3Cu;  // 006A7FAC lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006A7FB0 push edx
    c.ecx = c.esp + 0x18u;  // 006A7FB1 lea ecx, [esp+0x18]
    CallAt(c, 0x00119BE0, 0x006A7FBA);  // 006A7FB5 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x3Cu;  // 006A7FBD lea ecx, [esp+0x3C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006A7FC1 setnz bl
    CallAt(c, 0x0011D640, 0x006A7FC9);  // 006A7FC4 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006A803D;  // 006A7FCB jz 0x006A803D
    Push(c, 0x82DDA8u);  // 006A7FCD push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 006A7FD2 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006A7FDB);  // 006A7FD6 call 0x0011EB50
    c.eax = c.esp + 0x40u;  // 006A7FDB lea eax, [esp+0x40]
    Push(c, c.eax);  // 006A7FDF push eax
    c.ecx = c.esp + 0x18u;  // 006A7FE0 lea ecx, [esp+0x18]
    W8(c.esp + 0x9Cu, uint8_t(0x6u));  // 006A7FE4 mov byte ptr [esp+0x9C], 0x06
    CallAt(c, 0x00119BE0, 0x006A7FF1);  // 006A7FEC call 0x00119BE0
    Push(c, 0x0u);  // 006A7FF1 push 0x00
    Push(c, 0x0u);  // 006A7FF3 push 0x00
    c.ecx = c.esp + 0x30u;  // 006A7FF5 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006A7FF9 push ecx
    Push(c, c.eax);  // 006A7FFA push eax
    W8(c.esp + 0xA8u, uint8_t(0x7u));  // 006A7FFB mov byte ptr [esp+0xA8], 0x07
    CallAt(c, R32(0x9221D0u), 0x006A8009);  // 006A8003 call [0x009221D0]
    c.esi = c.eax;  // 006A8009 mov esi, eax
    c.esp = c.esp + 0x10u;  // 006A800B add esp, 0x10
    c.ecx = c.esp + 0x40u;  // 006A800E lea ecx, [esp+0x40]
    W32(c.esp + 0x14u, c.esi);  // 006A8012 mov [esp+0x14], esi
    W8(c.esp + 0x98u, uint8_t(0x6u));  // 006A8016 mov byte ptr [esp+0x98], 0x06
    CallAt(c, 0x0011D640, 0x006A8023);  // 006A801E call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 006A8023 lea ecx, [esp+0x28]
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 006A8027 mov byte ptr [esp+0x98], 0x01
    CallAt(c, 0x0011D640, 0x006A8034);  // 006A802F call 0x0011D640
    if (c.esi != 0xFFFFFFFFu) goto loc_006A7DE2;  // 006A8037 jnz 0x006A7DE2
loc_006A803D:
    c.esi = R32(c.esp + 0x44u);  // 006A803D mov esi, [esp+0x44]
    ua = c.esi; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.esi);  // 006A8044 mov [esp+0x14], esi
    if (ua == ub) goto loc_006A8114;  // 006A8048 jz 0x006A8114
    c.ebp = 0u;  // 006A804E xor ebp, ebp
    c.edi = 0x1u;  // 006A8050 mov edi, 0x01
loc_006A8055:
    c.eax = R32(c.esp + 0x50u);  // 006A8055 mov eax, [esp+0x50]
    c.edx = c.edi - 0x1u;  // 006A8059 lea edx, [edi-0x01]
    if (c.edx < c.eax) {  // 006A805E jnb 0x006A8068
        c.eax = R32(c.esp + 0x48u);  // 006A8060 mov eax, [esp+0x48]
        c.eax = c.eax + c.ebp;  // 006A8064 add eax, ebp
        goto loc_006A807D;  // 006A8066 jmp 0x006A807D
    }
    c.ecx = c.edi + 0x3u;  // 006A8068 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 006A806B push ecx
    Push(c, c.edi);  // 006A806C push edi
    c.ecx = c.esp + 0x50u;  // 006A806D lea ecx, [esp+0x50]
    CallAt(c, 0x0045C4A0, 0x006A8076);  // 006A8071 call 0x0045C4A0
    c.edx = R32(c.esp + 0x48u);  // 006A8076 mov edx, [esp+0x48]
    c.eax = c.edx + c.ebp * 1;  // 006A807A lea eax, [edx+ebp*1]
loc_006A807D:
    W32(c.eax, c.esi);  // 006A807D mov [eax], esi
    c.eax = c.esp + 0x44u;  // 006A807F lea eax, [esp+0x44]
    Push(c, c.eax);  // 006A8083 push eax
    c.ecx = c.esp + 0x18u;  // 006A8084 lea ecx, [esp+0x18]
    c.edi = c.edi + 1u;  // 006A8088 inc edi
    c.ebp = c.ebp + 0x4u;  // 006A8089 add ebp, 0x04
    CallAt(c, 0x00119BE0, 0x006A8091);  // 006A808C call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x44u;  // 006A8094 lea ecx, [esp+0x44]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006A8098 setnz bl
    CallAt(c, 0x0011D640, 0x006A80A0);  // 006A809B call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006A8114;  // 006A80A2 jz 0x006A8114
    Push(c, 0x82DDA8u);  // 006A80A4 push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 006A80A9 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006A80B2);  // 006A80AD call 0x0011EB50
    c.ecx = c.esp + 0x40u;  // 006A80B2 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006A80B6 push ecx
    c.ecx = c.esp + 0x18u;  // 006A80B7 lea ecx, [esp+0x18]
    W8(c.esp + 0x9Cu, uint8_t(0x8u));  // 006A80BB mov byte ptr [esp+0x9C], 0x08
    CallAt(c, 0x00119BE0, 0x006A80C8);  // 006A80C3 call 0x00119BE0
    Push(c, 0x0u);  // 006A80C8 push 0x00
    Push(c, 0x0u);  // 006A80CA push 0x00
    c.edx = c.esp + 0x30u;  // 006A80CC lea edx, [esp+0x30]
    Push(c, c.edx);  // 006A80D0 push edx
    Push(c, c.eax);  // 006A80D1 push eax
    W8(c.esp + 0xA8u, uint8_t(0x9u));  // 006A80D2 mov byte ptr [esp+0xA8], 0x09
    CallAt(c, R32(0x9221D0u), 0x006A80E0);  // 006A80DA call [0x009221D0]
    c.esi = c.eax;  // 006A80E0 mov esi, eax
    c.esp = c.esp + 0x10u;  // 006A80E2 add esp, 0x10
    c.ecx = c.esp + 0x40u;  // 006A80E5 lea ecx, [esp+0x40]
    W32(c.esp + 0x14u, c.esi);  // 006A80E9 mov [esp+0x14], esi
    W8(c.esp + 0x98u, uint8_t(0x8u));  // 006A80ED mov byte ptr [esp+0x98], 0x08
    CallAt(c, 0x0011D640, 0x006A80FA);  // 006A80F5 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 006A80FA lea ecx, [esp+0x28]
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 006A80FE mov byte ptr [esp+0x98], 0x01
    CallAt(c, 0x0011D640, 0x006A810B);  // 006A8106 call 0x0011D640
    if (c.esi != 0xFFFFFFFFu) goto loc_006A8055;  // 006A810E jnz 0x006A8055
loc_006A8114:
    c.edx = R32(c.esp + 0x50u);  // 006A8114 mov edx, [esp+0x50]
    c.eax = 0u;  // 006A8118 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 006A811C setnle al
    W32(c.esp + 0x14u, 0x0u);  // 006A811F mov dword ptr [esp+0x14], 0x00
    if (c.eax == 0) goto loc_006A83F9;  // 006A8129 jz 0x006A83F9
    c.edi = 0x1u;  // 006A812F mov edi, 0x01
loc_006A8134:
    c.ebx = R32(c.esp + 0x14u);  // 006A8134 mov ebx, [esp+0x14]
    if (c.ebx < R32(c.esp + 0x50u)) {  // 006A813C jnb 0x006A8147
        c.eax = R32(c.esp + 0x48u);  // 006A813E mov eax, [esp+0x48]
        c.esi = c.eax + c.ebx * 4;  // 006A8142 lea esi, [eax+ebx*4]
        goto loc_006A815C;  // 006A8145 jmp 0x006A815C
    }
    c.ecx = c.edi + 0x3u;  // 006A8147 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 006A814A push ecx
    Push(c, c.edi);  // 006A814B push edi
    c.ecx = c.esp + 0x50u;  // 006A814C lea ecx, [esp+0x50]
    CallAt(c, 0x0045C4A0, 0x006A8155);  // 006A8150 call 0x0045C4A0
    c.edx = R32(c.esp + 0x48u);  // 006A8155 mov edx, [esp+0x48]
    c.esi = c.edx + c.ebx * 4;  // 006A8159 lea esi, [edx+ebx*4]
loc_006A815C:
    c.eax = c.esi;  // 006A815C mov eax, esi
    c.eax = R32(c.eax);  // 006A815E mov eax, [eax]
    Push(c, 0x80044F23u);  // 006A8160 push 0x80044F23
    Push(c, c.eax);  // 006A8165 push eax
    c.ecx = c.esp + 0x40u;  // 006A8166 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006A816A push ecx
    CallAt(c, R32(0x922990u), 0x006A8171);  // 006A816B call [0x00922990]
    c.ecx = R32(c.eax);  // 006A8171 mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 006A8173 add esp, 0x0C
    if (c.ecx == 0xFFFFFFFFu) goto loc_006A824D;  // 006A8179 jz 0x006A824D
    if (c.ebx >= R32(c.esp + 0x50u)) {  // 006A8183 jb 0x006A819A
        c.edx = c.edi + 0x3u;  // 006A8185 lea edx, [edi+0x03]
        Push(c, c.edx);  // 006A8188 push edx
        Push(c, c.edi);  // 006A8189 push edi
        c.ecx = c.esp + 0x50u;  // 006A818A lea ecx, [esp+0x50]
        CallAt(c, 0x0045C4A0, 0x006A8193);  // 006A818E call 0x0045C4A0
        c.eax = R32(c.esp + 0x48u);  // 006A8193 mov eax, [esp+0x48]
        c.esi = c.eax + c.ebx * 4;  // 006A8197 lea esi, [eax+ebx*4]
    }
    c.ecx = R32(c.esi);  // 006A819A mov ecx, [esi]
    Push(c, 0x80044F23u);  // 006A819C push 0x80044F23
    Push(c, c.ecx);  // 006A81A1 push ecx
    c.edx = c.esp + 0x3Cu;  // 006A81A2 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006A81A6 push edx
    CallAt(c, R32(0x922990u), 0x006A81AD);  // 006A81A7 call [0x00922990]
    c.eax = R32(c.eax);  // 006A81AD mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 006A81AF add esp, 0x0C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 006A81B5 mov [esp+0x18], eax
    if (ua == ub) goto loc_006A824D;  // 006A81B9 jz 0x006A824D
    if (c.ebx >= R32(c.esp + 0x50u)) {  // 006A81C3 jb 0x006A81DA
        c.eax = c.edi + 0x3u;  // 006A81C5 lea eax, [edi+0x03]
        Push(c, c.eax);  // 006A81C8 push eax
        Push(c, c.edi);  // 006A81C9 push edi
        c.ecx = c.esp + 0x50u;  // 006A81CA lea ecx, [esp+0x50]
        CallAt(c, 0x0045C4A0, 0x006A81D3);  // 006A81CE call 0x0045C4A0
        c.ecx = R32(c.esp + 0x48u);  // 006A81D3 mov ecx, [esp+0x48]
        c.esi = c.ecx + c.ebx * 4;  // 006A81D7 lea esi, [ecx+ebx*4]
    }
    c.ebp = R32(c.esp + 0xA0u);  // 006A81DA mov ebp, [esp+0xA0]
    Push(c, c.esi);  // 006A81E1 push esi
    Push(c, c.ebp);  // 006A81E2 push ebp
    CallAt(c, R32(0x922888u), 0x006A81E9);  // 006A81E3 call [0x00922888]
    Push(c, c.ebp);  // 006A81E9 push ebp
    CallAt(c, 0x0011DB20, 0x006A81EF);  // 006A81EA call 0x0011DB20
    c.ebp = c.eax;  // 006A81EF mov ebp, eax
    c.esp = c.esp + 0xCu;  // 006A81F1 add esp, 0x0C
    if (c.ebp == 0) {  // 006A81F6 jnz 0x006A81FD
        c.ebp = 0x922E94u;  // 006A81F8 mov ebp, 0x922E94
    }
    Push(c, 0x434381BDu);  // 006A81FD push 0x434381BD
    c.ecx = c.ebp;  // 006A8202 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x006A8209);  // 006A8204 call 0x0011DB70
    if (c.eax == 0) {  // 006A820B jnz 0x006A821B
        Push(c, 0xFFFFFFFFu);  // 006A820D push 0xFFFFFFFF
        Push(c, 0x434381BDu);  // 006A820F push 0x434381BD
        c.ecx = c.ebp;  // 006A8214 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x006A821B);  // 006A8216 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x18u);  // 006A821B mov edx, [esp+0x18]
    c.ebp = R32(c.esp + 0xA0u);  // 006A821F mov ebp, [esp+0xA0]
    Push(c, 0x83ABE8u);  // 006A8226 push 0x83ABE8
    Push(c, c.ecx);  // 006A822B push ecx
    W32(c.eax, c.edx);  // 006A822C mov [eax], edx
    c.eax = c.esp;  // 006A822E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006A8230 mov [esp+0x38], esp
    W32(c.eax, c.ebp);  // 006A8234 mov [eax], ebp
    CallAt(c, 0x0011E750, 0x006A823B);  // 006A8236 call 0x0011E750
    Push(c, c.ebp);  // 006A823B push ebp
    CallAt(c, R32(0x922210u), 0x006A8242);  // 006A823C call [0x00922210]
    c.esp = c.esp + 0xCu;  // 006A8242 add esp, 0x0C
    if (c.eax == 0) goto loc_006A8447;  // 006A8247 jz 0x006A8447
loc_006A824D:
    if (c.ebx >= R32(c.esp + 0x50u)) {  // 006A8251 jb 0x006A8268
        c.eax = c.edi + 0x3u;  // 006A8253 lea eax, [edi+0x03]
        Push(c, c.eax);  // 006A8256 push eax
        Push(c, c.edi);  // 006A8257 push edi
        c.ecx = c.esp + 0x50u;  // 006A8258 lea ecx, [esp+0x50]
        CallAt(c, 0x0045C4A0, 0x006A8261);  // 006A825C call 0x0045C4A0
        c.ecx = R32(c.esp + 0x48u);  // 006A8261 mov ecx, [esp+0x48]
        c.esi = c.ecx + c.ebx * 4;  // 006A8265 lea esi, [ecx+ebx*4]
    }
    c.edx = c.esp + 0x44u;  // 006A8268 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006A826C push edx
    c.ecx = c.esi;  // 006A826D mov ecx, esi
    CallAt(c, 0x00119C90, 0x006A8274);  // 006A826F call 0x00119C90
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x44u;  // 006A8277 lea ecx, [esp+0x44]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006A827B setnz bl
    CallAt(c, 0x0011D640, 0x006A8283);  // 006A827E call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006A83DA;  // 006A8285 jz 0x006A83DA
    c.ebx = R32(c.esp + 0x14u);  // 006A828B mov ebx, [esp+0x14]
    if (c.ebx >= R32(c.esp + 0x50u)) {  // 006A8293 jb 0x006A82AA
        c.eax = c.edi + 0x3u;  // 006A8295 lea eax, [edi+0x03]
        Push(c, c.eax);  // 006A8298 push eax
        Push(c, c.edi);  // 006A8299 push edi
        c.ecx = c.esp + 0x50u;  // 006A829A lea ecx, [esp+0x50]
        CallAt(c, 0x0045C4A0, 0x006A82A3);  // 006A829E call 0x0045C4A0
        c.ecx = R32(c.esp + 0x48u);  // 006A82A3 mov ecx, [esp+0x48]
        c.esi = c.ecx + c.ebx * 4;  // 006A82A7 lea esi, [ecx+ebx*4]
    }
    c.ebp = R32(c.esp + 0xA0u);  // 006A82AA mov ebp, [esp+0xA0]
    Push(c, c.esi);  // 006A82B1 push esi
    Push(c, c.ebp);  // 006A82B2 push ebp
    CallAt(c, R32(0x922888u), 0x006A82B9);  // 006A82B3 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 006A82B9 add esp, 0x08
    Push(c, 0x83ABE8u);  // 006A82BC push 0x83ABE8
    Push(c, c.ecx);  // 006A82C1 push ecx
    c.eax = c.esp;  // 006A82C2 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006A82C4 mov [esp+0x38], esp
    W32(c.eax, c.ebp);  // 006A82C8 mov [eax], ebp
    CallAt(c, 0x0011E750, 0x006A82CF);  // 006A82CA call 0x0011E750
    c.eax = R32(c.esp + 0x58u);  // 006A82CF mov eax, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 006A82D3 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006A82D8 jb 0x006A82EF
        c.edx = c.edi + 0x3u;  // 006A82DA lea edx, [edi+0x03]
        Push(c, c.edx);  // 006A82DD push edx
        Push(c, c.edi);  // 006A82DE push edi
        c.ecx = c.esp + 0x50u;  // 006A82DF lea ecx, [esp+0x50]
        CallAt(c, 0x0045C4A0, 0x006A82E8);  // 006A82E3 call 0x0045C4A0
        c.eax = R32(c.esp + 0x48u);  // 006A82E8 mov eax, [esp+0x48]
        c.esi = c.eax + c.ebx * 4;  // 006A82EC lea esi, [eax+ebx*4]
    }
    c.ecx = c.esp + 0x40u;  // 006A82EF lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006A82F3 push ecx
    c.ecx = c.esi;  // 006A82F4 mov ecx, esi
    CallAt(c, 0x00119C90, 0x006A82FB);  // 006A82F6 call 0x00119C90
    Push(c, 0x802168u);  // 006A82FB push 0x802168
    Push(c, c.eax);  // 006A8300 push eax
    W8(c.esp + 0xA0u, uint8_t(0xCu));  // 006A8301 mov byte ptr [esp+0xA0], 0x0C
    CallAt(c, 0x0011D7C0, 0x006A830E);  // 006A8309 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A830E add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 006A8311 lea ecx, [esp+0x40]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006A8315 mov bl, al
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 006A8317 mov byte ptr [esp+0x98], 0x01
    CallAt(c, 0x0011D640, 0x006A8324);  // 006A831F call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006A8388;  // 006A8326 jz 0x006A8388
    Push(c, 0x40A00000u);  // 006A8328 push 0x40A00000
    Push(c, 0x0u);  // 006A832D push 0x00
    Push(c, c.ebp);  // 006A832F push ebp
    CallAt(c, R32(0x922890u), 0x006A8336);  // 006A8330 call [0x00922890]
    c.edx = c.esp + 0x34u;  // 006A8336 lea edx, [esp+0x34]
    Push(c, 0x811920u);  // 006A833A push 0x811920
    Push(c, c.edx);  // 006A833F push edx
    CallAt(c, 0x0011D890, 0x006A8345);  // 006A8340 call 0x0011D890
    c.eax = R32(c.eax);  // 006A8345 mov eax, [eax]
    Push(c, c.eax);  // 006A8347 push eax
    Push(c, c.ebp);  // 006A8348 push ebp
    CallAt(c, R32(0x9221A4u), 0x006A834F);  // 006A8349 call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006A834F mov eax, [0x00921F94]
    c.esp = c.esp + 0x1Cu;  // 006A8354 add esp, 0x1C
    if (c.eax != 0) {  // 006A8359 jz 0x006A8360
        c.ecx = c.eax + 0x4u;  // 006A835B lea ecx, [eax+0x04]
        goto loc_006A8362;  // 006A835E jmp 0x006A8362
    }
    c.ecx = 0u;  // 006A8360 xor ecx, ecx
loc_006A8362:
    Push(c, 0x811914u);  // 006A8362 push 0x811914
    Push(c, c.ecx);  // 006A8367 push ecx
    c.ecx = R32(c.ecx);  // 006A8368 mov ecx, [ecx]
    c.eax = c.esp;  // 006A836A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006A836C mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 006A8370 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006A8377);  // 006A8372 call 0x0011E750
    Push(c, 0x41200000u);  // 006A8377 push 0x41200000
    Push(c, c.ebp);  // 006A837C push ebp
    CallAt(c, R32(0x922894u), 0x006A8383);  // 006A837D call [0x00922894]
    c.esp = c.esp + 0x10u;  // 006A8383 add esp, 0x10
    goto loc_006A83DA;  // 006A8386 jmp 0x006A83DA
loc_006A8388:
    c.ebx = R32(c.esp + 0x14u);  // 006A8388 mov ebx, [esp+0x14]
    if (c.ebx >= R32(c.esp + 0x50u)) {  // 006A8390 jb 0x006A83A7
        c.edx = c.edi + 0x3u;  // 006A8392 lea edx, [edi+0x03]
        Push(c, c.edx);  // 006A8395 push edx
        Push(c, c.edi);  // 006A8396 push edi
        c.ecx = c.esp + 0x50u;  // 006A8397 lea ecx, [esp+0x50]
        CallAt(c, 0x0045C4A0, 0x006A83A0);  // 006A839B call 0x0045C4A0
        c.eax = R32(c.esp + 0x48u);  // 006A83A0 mov eax, [esp+0x48]
        c.esi = c.eax + c.ebx * 4;  // 006A83A4 lea esi, [eax+ebx*4]
    }
    c.ecx = c.esp + 0x3Cu;  // 006A83A7 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006A83AB push ecx
    c.ecx = c.esi;  // 006A83AC mov ecx, esi
    CallAt(c, 0x00119C90, 0x006A83B3);  // 006A83AE call 0x00119C90
    Push(c, 0x817590u);  // 006A83B3 push 0x817590
    Push(c, c.eax);  // 006A83B8 push eax
    W8(c.esp + 0xA0u, uint8_t(0xDu));  // 006A83B9 mov byte ptr [esp+0xA0], 0x0D
    CallAt(c, 0x0011D7C0, 0x006A83C6);  // 006A83C1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A83C6 add esp, 0x08
    c.ecx = c.esp + 0x3Cu;  // 006A83C9 lea ecx, [esp+0x3C]
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 006A83CD mov byte ptr [esp+0x98], 0x01
    CallAt(c, 0x0011D640, 0x006A83DA);  // 006A83D5 call 0x0011D640
loc_006A83DA:
    c.eax = R32(c.esp + 0x14u);  // 006A83DA mov eax, [esp+0x14]
    c.esi = R32(c.esp + 0x50u);  // 006A83DE mov esi, [esp+0x50]
    c.eax = c.eax + 1u;  // 006A83E2 inc eax
    c.edx = 0u;  // 006A83E3 xor edx, edx
    c.edi = c.edi + 1u;  // 006A83E5 inc edi
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 006A83E8 setl dl
    W32(c.esp + 0x14u, c.eax);  // 006A83EB mov [esp+0x14], eax
    c.eax = c.edx;  // 006A83EF mov eax, edx
    if (c.eax != 0) goto loc_006A8134;  // 006A83F3 jnz 0x006A8134
loc_006A83F9:
    c.eax = R32(c.esp + 0x48u);  // 006A83F9 mov eax, [esp+0x48]
    ua = c.eax;
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 006A83FF mov byte ptr [esp+0x98], 0x00
    if (ua == 0) goto loc_006A8412;  // 006A8407 jz 0x006A8412
    Push(c, c.eax);  // 006A8409 push eax
loc_006A840A:
    CallAt(c, 0x002F5E10, 0x006A840F);  // 006A840A call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006A840F add esp, 0x04
loc_006A8412:
    c.eax = R32(c.esp + 0x54u);  // 006A8412 mov eax, [esp+0x54]
    W32(c.esp + 0x98u, 0xFFFFFFFFu);  // 006A8416 mov dword ptr [esp+0x98], 0xFFFFFFFF
    zf = c.eax == 0;  // 006A8421 test eax, eax
loc_006A8423:
    if (!zf) {  // 006A8423 jz 0x006A842E
        Push(c, c.eax);  // 006A8425 push eax
        CallAt(c, 0x002F5E10, 0x006A842B);  // 006A8426 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A842B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x90u);  // 006A842E mov ecx, [esp+0x90]
    c.edi = Pop(c);  // 006A8435 pop edi
    c.esi = Pop(c);  // 006A8436 pop esi
    c.ebp = Pop(c);  // 006A8437 pop ebp
    W32(c.fs_base, c.ecx);  // 006A8438 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A843F pop ebx
    c.esp = c.esp + 0x8Cu;  // 006A8440 add esp, 0x8C
    return Ret(c);  // 006A8446 ret
loc_006A8447:
    c.eax = c.esp + 0x44u;  // 006A8447 lea eax, [esp+0x44]
    Push(c, 0x7F81C0u);  // 006A844B push 0x7F81C0
    Push(c, c.eax);  // 006A8450 push eax
    CallAt(c, 0x0011D890, 0x006A8456);  // 006A8451 call 0x0011D890
    c.eax = R32(c.eax);  // 006A8456 mov eax, [eax]
    c.edi = R32(c.esp + 0xA8u);  // 006A8458 mov edi, [esp+0xA8]
    Push(c, c.eax);  // 006A845F push eax
    Push(c, c.edi);  // 006A8460 push edi
    CallAt(c, R32(0x9221A4u), 0x006A8467);  // 006A8461 call [0x009221A4]
    c.ecx = R32(c.esp + 0x28u);  // 006A8467 mov ecx, [esp+0x28]
    Push(c, 0x1u);  // 006A846B push 0x01
    Push(c, 0xA2253FFDu);  // 006A846D push 0xA2253FFD
    Push(c, c.ecx);  // 006A8472 push ecx
    CallAt(c, R32(0x92297Cu), 0x006A8479);  // 006A8473 call [0x0092297C]
    c.esp = c.esp + 0x1Cu;  // 006A8479 add esp, 0x1C
    Push(c, 0x82DDA8u);  // 006A847C push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 006A8481 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006A848A);  // 006A8485 call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x50u);
    W8(c.esp + 0x98u, uint8_t(0xAu));  // 006A848E mov byte ptr [esp+0x98], 0x0A
    if (ua >= ub) {  // 006A8496 jb 0x006A84A9
        c.edx = c.ebx + 0x4u;  // 006A8498 lea edx, [ebx+0x04]
        Push(c, c.edx);  // 006A849B push edx
        c.eax = c.ebx + 0x1u;  // 006A849C lea eax, [ebx+0x01]
        Push(c, c.eax);  // 006A849F push eax
        c.ecx = c.esp + 0x50u;  // 006A84A0 lea ecx, [esp+0x50]
        CallAt(c, 0x0045C4A0, 0x006A84A9);  // 006A84A4 call 0x0045C4A0
    }
    c.esi = R32(c.esp + 0x48u);  // 006A84A9 mov esi, [esp+0x48]
    c.edx = c.esp + 0x44u;  // 006A84AD lea edx, [esp+0x44]
    c.ecx = c.esi + c.ebx * 4;  // 006A84B1 lea ecx, [esi+ebx*4]
    Push(c, c.edx);  // 006A84B4 push edx
    CallAt(c, 0x00119BE0, 0x006A84BA);  // 006A84B5 call 0x00119BE0
    Push(c, 0x0u);  // 006A84BA push 0x00
    Push(c, 0x0u);  // 006A84BC push 0x00
    c.ecx = c.esp + 0x30u;  // 006A84BE lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006A84C2 push ecx
    Push(c, c.eax);  // 006A84C3 push eax
    W8(c.esp + 0xA8u, uint8_t(0xBu));  // 006A84C4 mov byte ptr [esp+0xA8], 0x0B
    CallAt(c, R32(0x9221D0u), 0x006A84D2);  // 006A84CC call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006A84D2 add esp, 0x10
    c.ecx = c.esp + 0x44u;  // 006A84D5 lea ecx, [esp+0x44]
    W32(c.esp + 0x2Cu, c.eax);  // 006A84D9 mov [esp+0x2C], eax
    W8(c.esp + 0x98u, uint8_t(0xAu));  // 006A84DD mov byte ptr [esp+0x98], 0x0A
    CallAt(c, 0x0011D640, 0x006A84EA);  // 006A84E5 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 006A84EA lea ecx, [esp+0x28]
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 006A84EE mov byte ptr [esp+0x98], 0x01
    CallAt(c, 0x0011D640, 0x006A84FB);  // 006A84F6 call 0x0011D640
    c.edx = c.esp + 0x18u;  // 006A84FB lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A84FF push edx
    c.eax = c.esp + 0x30u;  // 006A8500 lea eax, [esp+0x30]
    Push(c, c.eax);  // 006A8504 push eax
    Push(c, c.edi);  // 006A8505 push edi
    CallAt(c, R32(0x922884u), 0x006A850C);  // 006A8506 call [0x00922884]
    c.esp = c.esp + 0xCu;  // 006A850C add esp, 0x0C
    ua = c.esi;
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 006A8511 mov byte ptr [esp+0x98], 0x00
    if (ua == 0) goto loc_006A8412;  // 006A8519 jz 0x006A8412
    Push(c, c.esi);  // 006A851F push esi
    goto loc_006A840A;  // 006A8520 jmp 0x006A840A
}

// BroLvl_omaheach_GetEntArray_WaitTill_trigger_floodbuildings_pre (006BB120): calls the script interface's GScr_GetEntArray ("trigger_floodbuildings_pre"), Scr_WaitTill, the script interface's GScr_GetEntArray ("target_flak88_1"), the script interface's GScr_Vehicle_SetTurretTargetEnt, the script interface's ScrActor_SetInt_7e8, the script interface's ScrActor_SetInt_1308, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("arena_player_mg42"), the script interface's Turret_SetTopArc, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("trigger_floodbuildings"), Scr_WaitTill, the script interface's ScrSentient_SetFloat_18 (3 times), Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("building_3_squad_done", "building_3_squad"), the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "node_top_bunker_2"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "node_top_bunker_1"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04s_BLO_Itlooksli"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04j_HAW_Someonege"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04k_SMI_Itsbusted"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04l_HAW_Thenfixit"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_omaheach_Call ("node_smitty_fix"), BroLvl_omaha_beach_WaitTillLoop_6AD160, the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04m_SMI_IthinkIgo"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04n_HAW_Outstandi"), Scr_Wait, the script interface's Vehicle_MakeUsable, the script interface's GScr_GetNode ("targetname", "node_smith_arena"), the script interface's GScr_SetGoalPosFromNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x424C0000, 0x41000000, 0x88BD964E, 0x3F800000, 0x40200000, 0x4019999A, 0x3FE66666, 0x40000000, 0x3E99999A, 0x17B2C8E1); threads of BroLvl_omaha_beach_DepotOpel1Damage, BroLvl_omaha_beach_DepotOpel2Damage, BroScr_SquadManagerSpawnSquad; in an SEH frame, its script strings released
void BroLvl_omaheach_GetEntArray_WaitTill_trigger_floodbuildings_pre(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006BB120 push 0xFFFFFFFF
    Push(c, 0x35E589u);  // 006BB122 push 0x35E589
    c.eax = R32(c.fs_base);  // 006BB127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006BB12D push eax
    W32(c.fs_base, c.esp);  // 006BB12E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 006BB135 sub esp, 0x20
    Push(c, c.ebx);  // 006BB138 push ebx
    Push(c, c.ebp);  // 006BB139 push ebp
    Push(c, c.esi);  // 006BB13A push esi
    Push(c, c.edi);  // 006BB13B push edi
    Push(c, 0x8189A0u);  // 006BB13C push 0x8189A0
    c.ecx = c.esp + 0x14u;  // 006BB141 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BB14A);  // 006BB145 call 0x0011EB50
    Push(c, 0x0u);  // 006BB14A push 0x00
    Push(c, 0x0u);  // 006BB14C push 0x00
    Push(c, 0x0u);  // 006BB14E push 0x00
    c.eax = c.esp + 0x1Cu;  // 006BB150 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006BB154 push 0xD786B4C
    Push(c, c.eax);  // 006BB159 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 006BB15A mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006BB168);  // 006BB162 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006BB168 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006BB16B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006BB16E lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006BB172 mov edi, eax
    W32(c.esp + 0x38u, c.esi);  // 006BB174 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006BB17D);  // 006BB178 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006BB17D mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006BB182 push eax
    Push(c, c.ecx);  // 006BB183 push ecx
    c.eax = c.esp;  // 006BB184 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006BB186 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 006BB18A mov [eax], edi
    CallAt(c, 0x0011E570, 0x006BB191);  // 006BB18C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006BB191 add esp, 0x08
    Push(c, 0x818990u);  // 006BB194 push 0x818990
    c.ecx = c.esp + 0x14u;  // 006BB199 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BB1A2);  // 006BB19D call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006BB1A2 xorps xmm0, xmm0
    Push(c, 0x0u);  // 006BB1A5 push 0x00
    Push(c, 0x0u);  // 006BB1A7 push 0x00
    Push(c, 0x0u);  // 006BB1A9 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006BB1AB lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006BB1AF movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006BB1B5 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x81898Cu));  // 006BB1BB movss xmm0, dword ptr [0x0081898C]
    Push(c, 0xD786B4Cu);  // 006BB1C3 push 0xD786B4C
    Push(c, c.ecx);  // 006BB1C8 push ecx
    W32(c.esp + 0x4Cu, 0x1u);  // 006BB1C9 mov dword ptr [esp+0x4C], 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006BB1D1 movss [esp+0x40], xmm0
    CallAt(c, R32(0x9221C4u), 0x006BB1DD);  // 006BB1D7 call [0x009221C4]
    c.edx = R32(0x921F94u);  // 006BB1DD mov edx, [0x00921F94]
    c.ecx = R32(c.edx + 0x9B0u);  // 006BB1E3 mov ecx, [edx+0x9B0]
    c.edx = c.esp + 0x38u;  // 006BB1E9 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006BB1ED push edx
    Push(c, c.eax);  // 006BB1EE push eax
    Push(c, c.ecx);  // 006BB1EF push ecx
    CallAt(c, R32(0x9228CCu), 0x006BB1F6);  // 006BB1F0 call [0x009228CC]
    c.esp = c.esp + 0x20u;  // 006BB1F6 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 006BB1F9 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 006BB1FD mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006BB206);  // 006BB201 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006BB206 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x9B4u);  // 006BB20B mov ecx, [eax+0x9B4]
    Push(c, 0x0u);  // 006BB211 push 0x00
    Push(c, c.ecx);  // 006BB213 push ecx
    CallAt(c, R32(0x922D14u), 0x006BB21A);  // 006BB214 call [0x00922D14]
    c.edx = R32(0x921F94u);  // 006BB21A mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x9B4u);  // 006BB220 mov eax, [edx+0x9B4]
    Push(c, 0x0u);  // 006BB226 push 0x00
    Push(c, c.eax);  // 006BB228 push eax
    CallAt(c, R32(0x922D24u), 0x006BB22F);  // 006BB229 call [0x00922D24]
    Push(c, 0x10u);  // 006BB22F push 0x10
    CallAt(c, R32(0x922928u), 0x006BB237);  // 006BB231 call [0x00922928]
    c.edi = R32(c.esp + 0x54u);  // 006BB237 mov edi, [esp+0x54]
    c.esp = c.esp + 0x14u;  // 006BB23B add esp, 0x14
    ua = c.eax;
    c.ebx = 0x6A4u;  // 006BB240 mov ebx, 0x6A4
    if (ua != 0) {  // 006BB245 jz 0x006BB25C
        W32(c.eax, 0x7F4A1Cu);  // 006BB247 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x6AF0E0u);  // 006BB24D mov dword ptr [eax+0x04], 0x6AF0E0
        W32(c.eax + 0x8u, c.edi);  // 006BB254 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 006BB257 mov [eax+0x0C], ebx
        goto loc_006BB25E;  // 006BB25A jmp 0x006BB25E
    }
    c.eax = 0u;  // 006BB25C xor eax, eax
loc_006BB25E:
    Push(c, 0x0u);  // 006BB25E push 0x00
    Push(c, c.eax);  // 006BB260 push eax
    Push(c, c.edi);  // 006BB261 push edi
    Push(c, 0x0u);  // 006BB262 push 0x00
    Push(c, 0x0u);  // 006BB264 push 0x00
    Push(c, 0x0u);  // 006BB266 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BB26E);  // 006BB268 call [0x0092216C]
    Push(c, 0x10u);  // 006BB26E push 0x10
    CallAt(c, R32(0x922928u), 0x006BB276);  // 006BB270 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006BB276 add esp, 0x1C
    if (c.eax != 0) {  // 006BB27B jz 0x006BB292
        W32(c.eax, 0x7F4A1Cu);  // 006BB27D mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x6AF320u);  // 006BB283 mov dword ptr [eax+0x04], 0x6AF320
        W32(c.eax + 0x8u, c.edi);  // 006BB28A mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 006BB28D mov [eax+0x0C], ebx
        goto loc_006BB294;  // 006BB290 jmp 0x006BB294
    }
    c.eax = 0u;  // 006BB292 xor eax, eax
loc_006BB294:
    Push(c, 0x0u);  // 006BB294 push 0x00
    Push(c, c.eax);  // 006BB296 push eax
    Push(c, c.edi);  // 006BB297 push edi
    Push(c, 0x0u);  // 006BB298 push 0x00
    Push(c, 0x0u);  // 006BB29A push 0x00
    Push(c, 0x0u);  // 006BB29C push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BB2A4);  // 006BB29E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006BB2A4 add esp, 0x18
    Push(c, 0x818978u);  // 006BB2A7 push 0x818978
    c.ecx = c.esp + 0x44u;  // 006BB2AC lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006BB2B5);  // 006BB2B0 call 0x0011EB50
    Push(c, 0x0u);  // 006BB2B5 push 0x00
    Push(c, 0x0u);  // 006BB2B7 push 0x00
    Push(c, 0x0u);  // 006BB2B9 push 0x00
    c.ecx = c.esp + 0x4Cu;  // 006BB2BB lea ecx, [esp+0x4C]
    Push(c, 0xD786B4Cu);  // 006BB2BF push 0xD786B4C
    Push(c, c.ecx);  // 006BB2C4 push ecx
    W32(c.esp + 0x4Cu, 0x2u);  // 006BB2C5 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006BB2D3);  // 006BB2CD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006BB2D3 add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 006BB2D6 lea ecx, [esp+0x40]
    c.ebp = c.eax;  // 006BB2DA mov ebp, eax
    W32(c.esp + 0x38u, c.esi);  // 006BB2DC mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006BB2E5);  // 006BB2E0 call 0x0011D640
    Push(c, 0x424C0000u);  // 006BB2E5 push 0x424C0000
    Push(c, c.ebp);  // 006BB2EA push ebp
    CallAt(c, R32(0x922660u), 0x006BB2F1);  // 006BB2EB call [0x00922660]
    Push(c, 0xCu);  // 006BB2F1 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BB2F9);  // 006BB2F3 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 006BB2F9 add esp, 0x0C
    if (c.eax != 0) {  // 006BB2FE jz 0x006BB312
        W32(c.eax, 0x7F5BA0u);  // 006BB300 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6ADAE0u);  // 006BB306 mov dword ptr [eax+0x04], 0x6ADAE0
        W32(c.eax + 0x8u, c.edi);  // 006BB30D mov [eax+0x08], edi
        goto loc_006BB314;  // 006BB310 jmp 0x006BB314
    }
    c.eax = 0u;  // 006BB312 xor eax, eax
loc_006BB314:
    Push(c, 0x0u);  // 006BB314 push 0x00
    Push(c, c.eax);  // 006BB316 push eax
    Push(c, c.edi);  // 006BB317 push edi
    Push(c, 0x0u);  // 006BB318 push 0x00
    Push(c, 0x0u);  // 006BB31A push 0x00
    Push(c, 0x0u);  // 006BB31C push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BB324);  // 006BB31E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006BB324 add esp, 0x18
    Push(c, 0x818960u);  // 006BB327 push 0x818960
    c.ecx = c.esp + 0x44u;  // 006BB32C lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006BB335);  // 006BB330 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 006BB335 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006BB33A push eax
    Push(c, c.ecx);  // 006BB33B push ecx
    W32(c.esp + 0x24u, c.esp);  // 006BB33C mov [esp+0x24], esp
    c.ebp = c.esp;  // 006BB340 mov ebp, esp
    Push(c, 0x0u);  // 006BB342 push 0x00
    Push(c, 0x0u);  // 006BB344 push 0x00
    Push(c, 0x0u);  // 006BB346 push 0x00
    c.edx = c.esp + 0x54u;  // 006BB348 lea edx, [esp+0x54]
    Push(c, 0xD786B4Cu);  // 006BB34C push 0xD786B4C
    Push(c, c.edx);  // 006BB351 push edx
    W32(c.esp + 0x54u, 0x3u);  // 006BB352 mov dword ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9221C4u), 0x006BB360);  // 006BB35A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006BB360 add esp, 0x14
    W32(c.ebp, c.eax);  // 006BB363 mov [ebp], eax
    CallAt(c, 0x0011E570, 0x006BB36B);  // 006BB366 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006BB36B add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 006BB36E lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.esi);  // 006BB372 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006BB37B);  // 006BB376 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006BB37B mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x8A0u);  // 006BB380 mov ecx, [eax+0x8A0]
    Push(c, 0x41000000u);  // 006BB386 push 0x41000000
    Push(c, c.ecx);  // 006BB38B push ecx
    CallAt(c, R32(0x922DF4u), 0x006BB392);  // 006BB38C call [0x00922DF4]
    c.edx = R32(0x921F94u);  // 006BB392 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006BB398 mov eax, [edx+0x968]
    Push(c, 0x41000000u);  // 006BB39E push 0x41000000
    Push(c, c.eax);  // 006BB3A3 push eax
    CallAt(c, R32(0x922DF4u), 0x006BB3AA);  // 006BB3A4 call [0x00922DF4]
    c.ecx = R32(0x921F94u);  // 006BB3AA mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x854u);  // 006BB3B0 mov edx, [ecx+0x854]
    Push(c, 0x41000000u);  // 006BB3B6 push 0x41000000
    Push(c, c.edx);  // 006BB3BB push edx
    CallAt(c, R32(0x922DF4u), 0x006BB3C2);  // 006BB3BC call [0x00922DF4]
    c.eax = R32(0x921F94u);  // 006BB3C2 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006BB3C7 add esp, 0x18
    if (c.eax != 0) {  // 006BB3CC jz 0x006BB3D3
        c.ebx = c.eax + 0x4u;  // 006BB3CE lea ebx, [eax+0x04]
        goto loc_006BB3D5;  // 006BB3D1 jmp 0x006BB3D5
    }
    c.ebx = 0u;  // 006BB3D3 xor ebx, ebx
loc_006BB3D5:
    Push(c, 0x818948u);  // 006BB3D5 push 0x818948
    c.ecx = c.esp + 0x20u;  // 006BB3DA lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006BB3E3);  // 006BB3DE call 0x0011EB50
    c.ebp = c.eax;  // 006BB3E3 mov ebp, eax
    Push(c, 0x818934u);  // 006BB3E5 push 0x818934
    c.ecx = c.esp + 0x1Cu;  // 006BB3EA lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, 0x4u);  // 006BB3EE mov dword ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011EB50, 0x006BB3FB);  // 006BB3F6 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006BB3FB mov ecx, [0x00921F94]
    LoadSS(c, 0, R32(0x83EB58u));  // 006BB401 movss xmm0, dword ptr [0x0083EB58]
    c.ecx = c.ecx + 0x9B8u;  // 006BB409 add ecx, 0x9B8
    Push(c, c.ecx);  // 006BB40F push ecx
    c.edx = c.esp + 0x44u;  // 006BB410 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006BB414 push edx
    Push(c, c.ebp);  // 006BB415 push ebp
    c.ecx = c.esp + 0x20u;  // 006BB416 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006BB41A push ecx
    c.edx = c.esp + 0x20u;  // 006BB41B lea edx, [esp+0x20]
    Push(c, c.edx);  // 006BB41F push edx
    Push(c, c.eax);  // 006BB420 push eax
    Push(c, c.ecx);  // 006BB421 push ecx
    c.ecx = R32(c.ebx);  // 006BB422 mov ecx, [ebx]
    c.eax = c.esp;  // 006BB424 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006BB426 mov [esp+0x3C], esp
    Push(c, 0x14C5A0u);  // 006BB42A push 0x14C5A0
    c.ebp = 0u;  // 006BB42F xor ebp, ebp
    Push(c, c.ebp);  // 006BB431 push ebp
    Push(c, c.ebp);  // 006BB432 push ebp
    Push(c, c.ebp);  // 006BB433 push ebp
    Push(c, c.ebp);  // 006BB434 push ebp
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 006BB435 mov byte ptr [esp+0x68], 0x05
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 006BB43A movss [esp+0x70], xmm0
    W32(c.esp + 0x44u, 0x2u);  // 006BB440 mov dword ptr [esp+0x44], 0x02
    W32(c.esp + 0x40u, 0x1u);  // 006BB448 mov dword ptr [esp+0x40], 0x01
    W32(c.eax, c.ecx);  // 006BB450 mov [eax], ecx
    CallAt(c, 0x00660320, 0x006BB457);  // 006BB452 call 0x00660320
    c.esp = c.esp + 0x30u;  // 006BB457 add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 006BB45A lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 006BB45E mov byte ptr [esp+0x38], 0x04
    CallAt(c, 0x0011D640, 0x006BB468);  // 006BB463 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006BB468 lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, c.esi);  // 006BB46C mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006BB475);  // 006BB470 call 0x0011D640
    Push(c, 0x88BD964Eu);  // 006BB475 push 0x88BD964E
    Push(c, c.edi);  // 006BB47A push edi
    CallAt(c, R32(0x9221A4u), 0x006BB481);  // 006BB47B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006BB481 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006BB484 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006BB489 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006BB492);  // 006BB48D call 0x0011EB50
    c.ebx = 0x6u;  // 006BB492 mov ebx, 0x06
    Push(c, 0x818920u);  // 006BB497 push 0x818920
    c.ecx = c.esp + 0x14u;  // 006BB49C lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebx);  // 006BB4A0 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x006BB4A9);  // 006BB4A4 call 0x0011EB50
    Push(c, c.ebp);  // 006BB4A9 push ebp
    Push(c, c.ebp);  // 006BB4AA push ebp
    c.edx = c.esp + 0x1Cu;  // 006BB4AB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006BB4AF push edx
    c.eax = c.esp + 0x1Cu;  // 006BB4B0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006BB4B4 push eax
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 006BB4B5 mov byte ptr [esp+0x48], 0x07
    CallAt(c, R32(0x9221CCu), 0x006BB4C0);  // 006BB4BA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006BB4C0 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x40u, c.eax);  // 006BB4C5 mov [esp+0x40], eax
    if (ua == ub) {  // 006BB4C9 jnz 0x006BB4CF
        W32(c.esp + 0x40u, c.ebp);  // 006BB4CB mov [esp+0x40], ebp
    }
    c.ecx = R32(0x921F94u);  // 006BB4CF mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x8A0u);  // 006BB4D5 mov eax, [ecx+0x8A0]
    c.edx = c.esp + 0x40u;  // 006BB4DB lea edx, [esp+0x40]
    Push(c, c.edx);  // 006BB4DF push edx
    Push(c, c.eax);  // 006BB4E0 push eax
    CallAt(c, R32(0x922688u), 0x006BB4E7);  // 006BB4E1 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006BB4E7 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006BB4EA lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006BB4EE mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006BB4F7);  // 006BB4F2 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006BB4F7 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.esi);  // 006BB4FB mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006BB504);  // 006BB4FF call 0x0011D640
    c.eax = 0x32304Cu;  // 006BB504 mov eax, 0x32304C
    Push(c, c.eax);  // 006BB509 push eax
    Push(c, c.ecx);  // 006BB50A push ecx
    c.ecx = R32(0x921F94u);  // 006BB50B mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x8A0u);  // 006BB511 mov edx, [ecx+0x8A0]
    c.eax = c.esp;  // 006BB517 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006BB519 mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 006BB51D mov [eax], edx
    CallAt(c, 0x0011E570, 0x006BB524);  // 006BB51F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006BB524 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006BB527 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006BB52C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BB535);  // 006BB530 call 0x0011EB50
    c.ebx = 0x8u;  // 006BB535 mov ebx, 0x08
    Push(c, 0x81890Cu);  // 006BB53A push 0x81890C
    c.ecx = c.esp + 0x18u;  // 006BB53F lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.ebx);  // 006BB543 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x006BB54C);  // 006BB547 call 0x0011EB50
    Push(c, c.ebp);  // 006BB54C push ebp
    Push(c, c.ebp);  // 006BB54D push ebp
    c.eax = c.esp + 0x18u;  // 006BB54E lea eax, [esp+0x18]
    Push(c, c.eax);  // 006BB552 push eax
    c.ecx = c.esp + 0x20u;  // 006BB553 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006BB557 push ecx
    W8(c.esp + 0x48u, uint8_t(0x9u));  // 006BB558 mov byte ptr [esp+0x48], 0x09
    CallAt(c, R32(0x9221CCu), 0x006BB563);  // 006BB55D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006BB563 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x40u, c.eax);  // 006BB568 mov [esp+0x40], eax
    if (ua == ub) {  // 006BB56C jnz 0x006BB572
        W32(c.esp + 0x40u, c.ebp);  // 006BB56E mov [esp+0x40], ebp
    }
    c.edx = R32(0x921F94u);  // 006BB572 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006BB578 mov eax, [edx+0x968]
    c.ecx = c.esp + 0x40u;  // 006BB57E lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006BB582 push ecx
    Push(c, c.eax);  // 006BB583 push eax
    CallAt(c, R32(0x922688u), 0x006BB58A);  // 006BB584 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006BB58A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006BB58D lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006BB591 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006BB59A);  // 006BB595 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006BB59A lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 006BB59E mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006BB5A7);  // 006BB5A2 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006BB5A7 mov edx, [0x00921F94]
    c.eax = 0x32304Cu;  // 006BB5AD mov eax, 0x32304C
    Push(c, c.eax);  // 006BB5B2 push eax
    Push(c, c.ecx);  // 006BB5B3 push ecx
    c.ecx = R32(c.edx + 0x968u);  // 006BB5B4 mov ecx, [edx+0x968]
    c.eax = c.esp;  // 006BB5BA mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006BB5BC mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 006BB5C0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006BB5C7);  // 006BB5C2 call 0x0011E570
    Push(c, 0x3F800000u);  // 006BB5C7 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006BB5D1);  // 006BB5CC call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006BB5D1 add esp, 0x0C
    Push(c, 0x8188F0u);  // 006BB5D4 push 0x8188F0
    c.ecx = c.esp + 0x44u;  // 006BB5D9 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006BB5E2);  // 006BB5DD call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006BB5E2 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x854u);  // 006BB5E8 mov eax, [edx+0x854]
    Push(c, c.ebp);  // 006BB5EE push ebp
    Push(c, c.ebp);  // 006BB5EF push ebp
    c.ecx = c.esp + 0x48u;  // 006BB5F0 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006BB5F4 push ecx
    Push(c, c.eax);  // 006BB5F5 push eax
    W32(c.esp + 0x48u, 0xAu);  // 006BB5F6 mov dword ptr [esp+0x48], 0x0A
    CallAt(c, R32(0x92220Cu), 0x006BB604);  // 006BB5FE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006BB604 add esp, 0x10
    c.ecx = c.esp + 0x40u;  // 006BB607 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.esi);  // 006BB60B mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006BB614);  // 006BB60F call 0x0011D640
    Push(c, 0x40200000u);  // 006BB614 push 0x40200000
    CallAt(c, 0x0011E4F0, 0x006BB61E);  // 006BB619 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006BB61E add esp, 0x04
    Push(c, 0x8188D4u);  // 006BB621 push 0x8188D4
    c.ecx = c.esp + 0x44u;  // 006BB626 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006BB62F);  // 006BB62A call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006BB62F mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006BB635 mov eax, [edx+0x8A0]
    Push(c, c.ebp);  // 006BB63B push ebp
    Push(c, c.ebp);  // 006BB63C push ebp
    c.ecx = c.esp + 0x48u;  // 006BB63D lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006BB641 push ecx
    Push(c, c.eax);  // 006BB642 push eax
    W32(c.esp + 0x48u, 0xBu);  // 006BB643 mov dword ptr [esp+0x48], 0x0B
    CallAt(c, R32(0x92220Cu), 0x006BB651);  // 006BB64B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006BB651 add esp, 0x10
    c.ecx = c.esp + 0x40u;  // 006BB654 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.esi);  // 006BB658 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006BB661);  // 006BB65C call 0x0011D640
    Push(c, 0x4019999Au);  // 006BB661 push 0x4019999A
    CallAt(c, 0x0011E4F0, 0x006BB66B);  // 006BB666 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006BB66B add esp, 0x04
    Push(c, 0x8188B8u);  // 006BB66E push 0x8188B8
    c.ecx = c.esp + 0x44u;  // 006BB673 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006BB67C);  // 006BB677 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006BB67C mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006BB682 mov eax, [edx+0x968]
    Push(c, c.ebp);  // 006BB688 push ebp
    Push(c, c.ebp);  // 006BB689 push ebp
    c.ecx = c.esp + 0x48u;  // 006BB68A lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006BB68E push ecx
    Push(c, c.eax);  // 006BB68F push eax
    W32(c.esp + 0x48u, 0xCu);  // 006BB690 mov dword ptr [esp+0x48], 0x0C
    CallAt(c, R32(0x92220Cu), 0x006BB69E);  // 006BB698 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006BB69E add esp, 0x10
    W32(c.esp + 0x38u, c.esi);  // 006BB6A1 mov [esp+0x38], esi
    c.ecx = c.esp + 0x40u;  // 006BB6A5 lea ecx, [esp+0x40]
    CallAt(c, 0x0011D640, 0x006BB6AE);  // 006BB6A9 call 0x0011D640
    Push(c, 0x3FE66666u);  // 006BB6AE push 0x3FE66666
    CallAt(c, 0x0011E4F0, 0x006BB6B8);  // 006BB6B3 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006BB6B8 add esp, 0x04
    Push(c, 0x81889Cu);  // 006BB6BB push 0x81889C
    c.ecx = c.esp + 0x44u;  // 006BB6C0 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006BB6C9);  // 006BB6C4 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006BB6C9 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006BB6CF mov eax, [edx+0x8A0]
    Push(c, c.ebp);  // 006BB6D5 push ebp
    Push(c, c.ebp);  // 006BB6D6 push ebp
    c.ecx = c.esp + 0x48u;  // 006BB6D7 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006BB6DB push ecx
    Push(c, c.eax);  // 006BB6DC push eax
    W32(c.esp + 0x48u, 0xDu);  // 006BB6DD mov dword ptr [esp+0x48], 0x0D
    CallAt(c, R32(0x92220Cu), 0x006BB6EB);  // 006BB6E5 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006BB6EB add esp, 0x10
    c.ecx = c.esp + 0x40u;  // 006BB6EE lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.esi);  // 006BB6F2 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006BB6FB);  // 006BB6F6 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006BB6FB mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006BB702 jz 0x006BB709
        c.eax = c.eax + 0x4u;  // 006BB704 add eax, 0x04
        goto loc_006BB70B;  // 006BB707 jmp 0x006BB70B
    }
    c.eax = 0u;  // 006BB709 xor eax, eax
loc_006BB70B:
    c.ebp = R32(c.eax);  // 006BB70B mov ebp, [eax]
    Push(c, 0xCu);  // 006BB70D push 0x0C
    CallAt(c, R32(0x922928u), 0x006BB715);  // 006BB70F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BB715 add esp, 0x04
    if (c.eax != 0) {  // 006BB71A jz 0x006BB72E
        W32(c.eax, 0x7F5BA0u);  // 006BB71C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6AD9D0u);  // 006BB722 mov dword ptr [eax+0x04], 0x6AD9D0
        W32(c.eax + 0x8u, c.ebp);  // 006BB729 mov [eax+0x08], ebp
        goto loc_006BB730;  // 006BB72C jmp 0x006BB730
    }
    c.eax = 0u;  // 006BB72E xor eax, eax
loc_006BB730:
    Push(c, 0x0u);  // 006BB730 push 0x00
    Push(c, c.eax);  // 006BB732 push eax
    Push(c, c.ebp);  // 006BB733 push ebp
    Push(c, 0x0u);  // 006BB734 push 0x00
    Push(c, 0x0u);  // 006BB736 push 0x00
    Push(c, 0x0u);  // 006BB738 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BB740);  // 006BB73A call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 006BB740 add esp, 0x14
    c.ecx = c.esp;  // 006BB743 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 006BB745 mov [esp+0x44], esp
    Push(c, 0x81609Cu);  // 006BB749 push 0x81609C
    CallAt(c, 0x0011EB50, 0x006BB753);  // 006BB74E call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006BB753 mov edx, [0x00921F94]
    Push(c, c.ecx);  // 006BB759 push ecx
    c.ecx = R32(c.edx + 0x968u);  // 006BB75A mov ecx, [edx+0x968]
    c.eax = c.esp;  // 006BB760 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006BB762 mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 006BB766 mov [eax], ecx
    CallAt(c, 0x0069C070, 0x006BB76D);  // 006BB768 call 0x0069C070
    c.esp = c.esp + 0x4u;  // 006BB76D add esp, 0x04
    c.eax = c.esp;  // 006BB770 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006BB772 mov [esp+0x44], esp
    W32(c.eax, c.edi);  // 006BB776 mov [eax], edi
    CallAt(c, 0x006AD160, 0x006BB77D);  // 006BB778 call 0x006AD160
    c.esp = c.esp + 0x4u;  // 006BB77D add esp, 0x04
    Push(c, 0x818880u);  // 006BB780 push 0x818880
    c.ecx = c.esp + 0x44u;  // 006BB785 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006BB78E);  // 006BB789 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006BB78E mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006BB794 mov eax, [edx+0x968]
    Push(c, 0x0u);  // 006BB79A push 0x00
    Push(c, 0x0u);  // 006BB79C push 0x00
    c.ecx = c.esp + 0x48u;  // 006BB79E lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006BB7A2 push ecx
    Push(c, c.eax);  // 006BB7A3 push eax
    W32(c.esp + 0x48u, 0xEu);  // 006BB7A4 mov dword ptr [esp+0x48], 0x0E
    CallAt(c, R32(0x92220Cu), 0x006BB7B2);  // 006BB7AC call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006BB7B2 add esp, 0x10
    c.ecx = c.esp + 0x40u;  // 006BB7B5 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.esi);  // 006BB7B9 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006BB7C2);  // 006BB7BD call 0x0011D640
    Push(c, 0x40000000u);  // 006BB7C2 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006BB7CC);  // 006BB7C7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006BB7CC add esp, 0x04
    Push(c, 0x817E00u);  // 006BB7CF push 0x817E00
    c.ecx = c.esp + 0x44u;  // 006BB7D4 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006BB7DD);  // 006BB7D8 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006BB7DD mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006BB7E3 mov eax, [edx+0x8A0]
    Push(c, 0x0u);  // 006BB7E9 push 0x00
    Push(c, 0x0u);  // 006BB7EB push 0x00
    c.ecx = c.esp + 0x48u;  // 006BB7ED lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006BB7F1 push ecx
    Push(c, c.eax);  // 006BB7F2 push eax
    W32(c.esp + 0x48u, 0xFu);  // 006BB7F3 mov dword ptr [esp+0x48], 0x0F
    CallAt(c, R32(0x92220Cu), 0x006BB801);  // 006BB7FB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006BB801 add esp, 0x10
    c.ecx = c.esp + 0x40u;  // 006BB804 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.esi);  // 006BB808 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006BB811);  // 006BB80C call 0x0011D640
    Push(c, 0x3E99999Au);  // 006BB811 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x006BB81B);  // 006BB816 call 0x0011E4F0
    c.edx = R32(0x921F94u);  // 006BB81B mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x9B0u);  // 006BB821 mov eax, [edx+0x9B0]
    Push(c, c.eax);  // 006BB827 push eax
    CallAt(c, R32(0x9228B4u), 0x006BB82E);  // 006BB828 call [0x009228B4]
    c.esp = c.esp + 0x8u;  // 006BB82E add esp, 0x08
    Push(c, 0x82DDA8u);  // 006BB831 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006BB836 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BB83F);  // 006BB83A call 0x0011EB50
    Push(c, 0x817720u);  // 006BB83F push 0x817720
    c.ecx = c.esp + 0x18u;  // 006BB844 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, 0x10u);  // 006BB848 mov dword ptr [esp+0x3C], 0x10
    CallAt(c, 0x0011EB50, 0x006BB855);  // 006BB850 call 0x0011EB50
    Push(c, 0x0u);  // 006BB855 push 0x00
    W8(c.esp + 0x3Cu, uint8_t(0x11u));  // 006BB857 mov byte ptr [esp+0x3C], 0x11
    Push(c, 0x0u);  // 006BB85C push 0x00
    c.eax = c.esp + 0x18u;  // 006BB85E lea eax, [esp+0x18]
    Push(c, c.eax);  // 006BB862 push eax
    c.ecx = c.esp + 0x20u;  // 006BB863 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006BB867 push ecx
    CallAt(c, R32(0x9221CCu), 0x006BB86E);  // 006BB868 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006BB86E add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x40u, c.eax);  // 006BB873 mov [esp+0x40], eax
    if (ua == ub) {  // 006BB877 jnz 0x006BB881
        W32(c.esp + 0x40u, 0x0u);  // 006BB879 mov dword ptr [esp+0x40], 0x00
    }
    c.edx = R32(0x921F94u);  // 006BB881 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006BB887 mov eax, [edx+0x968]
    c.ecx = c.esp + 0x40u;  // 006BB88D lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006BB891 push ecx
    Push(c, c.eax);  // 006BB892 push eax
    CallAt(c, R32(0x922688u), 0x006BB899);  // 006BB893 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006BB899 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006BB89C lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x10u));  // 006BB8A0 mov byte ptr [esp+0x38], 0x10
    CallAt(c, 0x0011D640, 0x006BB8AA);  // 006BB8A5 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006BB8AA lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 006BB8AE mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006BB8B7);  // 006BB8B2 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006BB8B7 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006BB8BE jz 0x006BB8C5
        c.eax = c.eax + 0x4u;  // 006BB8C0 add eax, 0x04
        goto loc_006BB8C7;  // 006BB8C3 jmp 0x006BB8C7
    }
    c.eax = 0u;  // 006BB8C5 xor eax, eax
loc_006BB8C7:
    c.esi = R32(c.eax);  // 006BB8C7 mov esi, [eax]
    Push(c, 0xCu);  // 006BB8C9 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BB8D1);  // 006BB8CB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BB8D1 add esp, 0x04
    if (c.eax != 0) {  // 006BB8D6 jz 0x006BB8EA
        W32(c.eax, 0x7F5BA0u);  // 006BB8D8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6975D0u);  // 006BB8DE mov dword ptr [eax+0x04], 0x6975D0
        W32(c.eax + 0x8u, c.esi);  // 006BB8E5 mov [eax+0x08], esi
        goto loc_006BB8EC;  // 006BB8E8 jmp 0x006BB8EC
    }
    c.eax = 0u;  // 006BB8EA xor eax, eax
loc_006BB8EC:
    Push(c, 0x0u);  // 006BB8EC push 0x00
    Push(c, c.eax);  // 006BB8EE push eax
    Push(c, c.esi);  // 006BB8EF push esi
    Push(c, 0x0u);  // 006BB8F0 push 0x00
    Push(c, 0x0u);  // 006BB8F2 push 0x00
    Push(c, 0x0u);  // 006BB8F4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BB8FC);  // 006BB8F6 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006BB8FC mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006BB901 add esp, 0x18
    if (c.eax != 0) {  // 006BB906 jz 0x006BB90D
        c.eax = c.eax + 0x4u;  // 006BB908 add eax, 0x04
        goto loc_006BB90F;  // 006BB90B jmp 0x006BB90F
    }
    c.eax = 0u;  // 006BB90D xor eax, eax
loc_006BB90F:
    c.esi = R32(c.eax);  // 006BB90F mov esi, [eax]
    Push(c, 0xCu);  // 006BB911 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BB919);  // 006BB913 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BB919 add esp, 0x04
    if (c.eax != 0) {  // 006BB91E jz 0x006BB932
        W32(c.eax, 0x7F5BA0u);  // 006BB920 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B7730u);  // 006BB926 mov dword ptr [eax+0x04], 0x6B7730
        W32(c.eax + 0x8u, c.esi);  // 006BB92D mov [eax+0x08], esi
        goto loc_006BB934;  // 006BB930 jmp 0x006BB934
    }
    c.eax = 0u;  // 006BB932 xor eax, eax
loc_006BB934:
    Push(c, 0x0u);  // 006BB934 push 0x00
    Push(c, c.eax);  // 006BB936 push eax
    Push(c, c.esi);  // 006BB937 push esi
    Push(c, 0x0u);  // 006BB938 push 0x00
    Push(c, 0x0u);  // 006BB93A push 0x00
    Push(c, 0x0u);  // 006BB93C push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BB944);  // 006BB93E call [0x0092216C]
    Push(c, 0x17B2C8E1u);  // 006BB944 push 0x17B2C8E1
    Push(c, c.edi);  // 006BB949 push edi
    CallAt(c, R32(0x9221A4u), 0x006BB950);  // 006BB94A call [0x009221A4]
    Push(c, 0xCu);  // 006BB950 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BB958);  // 006BB952 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 006BB958 add esp, 0x24
    if (c.eax != 0) {  // 006BB95D jz 0x006BB971
        W32(c.eax, 0x7F5BA0u);  // 006BB95F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6BAFD0u);  // 006BB965 mov dword ptr [eax+0x04], 0x6BAFD0
        W32(c.eax + 0x8u, c.edi);  // 006BB96C mov [eax+0x08], edi
        goto loc_006BB973;  // 006BB96F jmp 0x006BB973
    }
    c.eax = 0u;  // 006BB971 xor eax, eax
loc_006BB973:
    Push(c, 0x0u);  // 006BB973 push 0x00
    Push(c, c.eax);  // 006BB975 push eax
    Push(c, c.edi);  // 006BB976 push edi
    Push(c, 0x0u);  // 006BB977 push 0x00
    Push(c, 0x0u);  // 006BB979 push 0x00
    Push(c, 0x0u);  // 006BB97B push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BB983);  // 006BB97D call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006BB983 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006BB988 add esp, 0x18
    if (c.eax != 0) {  // 006BB98D jz 0x006BB994
        c.eax = c.eax + 0x4u;  // 006BB98F add eax, 0x04
        goto loc_006BB996;  // 006BB992 jmp 0x006BB996
    }
    c.eax = 0u;  // 006BB994 xor eax, eax
loc_006BB996:
    c.esi = R32(c.eax);  // 006BB996 mov esi, [eax]
    Push(c, 0xCu);  // 006BB998 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BB9A0);  // 006BB99A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BB9A0 add esp, 0x04
    if (c.eax != 0) {  // 006BB9A5 jz 0x006BB9B9
        W32(c.eax, 0x7F5BA0u);  // 006BB9A7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x697FA0u);  // 006BB9AD mov dword ptr [eax+0x04], 0x697FA0
        W32(c.eax + 0x8u, c.esi);  // 006BB9B4 mov [eax+0x08], esi
        goto loc_006BB9BB;  // 006BB9B7 jmp 0x006BB9BB
    }
    c.eax = 0u;  // 006BB9B9 xor eax, eax
loc_006BB9BB:
    Push(c, 0x0u);  // 006BB9BB push 0x00
    Push(c, c.eax);  // 006BB9BD push eax
    Push(c, c.esi);  // 006BB9BE push esi
    Push(c, 0x0u);  // 006BB9BF push 0x00
    Push(c, 0x0u);  // 006BB9C1 push 0x00
    Push(c, 0x0u);  // 006BB9C3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BB9CB);  // 006BB9C5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x48u);  // 006BB9CB mov ecx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 006BB9CF add esp, 0x18
    c.edi = Pop(c);  // 006BB9D2 pop edi
    c.esi = Pop(c);  // 006BB9D3 pop esi
    c.ebp = Pop(c);  // 006BB9D4 pop ebp
    W32(c.fs_base, c.ecx);  // 006BB9D5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006BB9DC pop ebx
    c.esp = c.esp + 0x2Cu;  // 006BB9DD add esp, 0x2C
    return Ret(c);  // 006BB9E0 ret
}

// BroLvl_omaheach_EndOn_Wait_target_flak88_1 (006C27C0): calls the script interface's Scr_EndOn, Scr_Wait, the script interface's GScr_GetEntArray ("target_flak88_1"), the script interface's GScr_GetEntArray ("target_flak88_2"), the script interface's GScr_GetEntArray ("target_flak88_3"), the script interface's GScr_GetEntArray ("target_flak88_4"), the script interface's GScr_GetEntArray ("target_flak88_5"), the script interface's GScr_GetEntArray ("target_flak88_6"), DynArray_Resize4_PROLOGUE (3 times), BroLvl_omaha_beach_BunkerRubble, the script interface's GScr_GetEntArray ("second_88"), the script interface's ScrEnt_SetHealth, the script interface's GScr_GetEntArray ("loader"), DynArray_Resize, the script interface's GScr_GetEntArray ("ejecter"), DynArray_Resize, the script interface's GScr_GetEntArray ("passer"), DynArray_Resize (2 times), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), Scr_StartThread_ent_ent_str_PROLOGUE ("loader"), DynArray_Resize, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), Scr_StartThread_ent_ent_str_PROLOGUE ("ejecter"), DynArray_Resize, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), Scr_StartThread_ent_ent_str_PROLOGUE ("passer"), DynArray_Resize4_PROLOGUE (3 times), BroLvl_omaheach_FlakFireAtPlayerCheck, the script interface's GScr_IsAlive, the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_MVT_08_MoveMove"), the script interface's Scr_RandomInt, Scr_Wait, the script interface's Scr_RandomInt, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_WaitTill, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_IsAlive, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_IsAlive, the script interface's GScr_Vehicle_FireWeapon, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, BroLvl_omaha_beach_B1CeilingDust, the script interface's GScr_UseAnimTree ("omaha_depot_flak"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySound ("flak_reload"), the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_WaitFrames; threads of BroLvl_omaha_beach_DepotGunCrew; in an SEH frame, its script strings released
void BroLvl_omaheach_EndOn_Wait_target_flak88_1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006C27C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006C27C6 push 0xFFFFFFFF
    Push(c, 0x35E982u);  // 006C27C8 push 0x35E982
    Push(c, c.eax);  // 006C27CD push eax
    c.eax = R32(0x921F94u);  // 006C27CE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006C27D3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x84u;  // 006C27DA sub esp, 0x84
    ua = c.eax;
    Push(c, c.ebx);  // 006C27E2 push ebx
    Push(c, c.ebp);  // 006C27E3 push ebp
    Push(c, c.esi);  // 006C27E4 push esi
    Push(c, c.edi);  // 006C27E5 push edi
    if (ua != 0) {  // 006C27E6 jz 0x006C27ED
        c.eax = c.eax + 0x4u;  // 006C27E8 add eax, 0x04
        goto loc_006C27EF;  // 006C27EB jmp 0x006C27EF
    }
    c.eax = 0u;  // 006C27ED xor eax, eax
loc_006C27EF:
    c.eax = R32(c.eax);  // 006C27EF mov eax, [eax]
    Push(c, 0x17EA1A3Du);  // 006C27F1 push 0x17EA1A3D
    Push(c, c.eax);  // 006C27F6 push eax
    CallAt(c, R32(0x922188u), 0x006C27FD);  // 006C27F7 call [0x00922188]
    c.ebp = 0x1u;  // 006C27FD mov ebp, 0x01
    Push(c, 0x3F800000u);  // 006C2802 push 0x3F800000
    W32(c.esp + 0x2Cu, c.ebp);  // 006C2807 mov [esp+0x2C], ebp
    CallAt(c, 0x0011E4F0, 0x006C2810);  // 006C280B call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006C2810 add esp, 0x0C
    Push(c, 0x818990u);  // 006C2813 push 0x818990
    c.ecx = c.esp + 0x14u;  // 006C2818 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C2821);  // 006C281C call 0x0011EB50
    Push(c, 0x0u);  // 006C2821 push 0x00
    Push(c, 0x0u);  // 006C2823 push 0x00
    Push(c, 0x0u);  // 006C2825 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006C2827 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006C282B push 0xD786B4C
    Push(c, c.eax);  // 006C2830 push eax
    W32(c.esp + 0xB0u, 0x0u);  // 006C2831 mov dword ptr [esp+0xB0], 0x00
    CallAt(c, R32(0x9221C4u), 0x006C2842);  // 006C283C call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006C2842 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006C2845 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C2848 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.eax);  // 006C284C mov [esp+0x38], eax
    W32(c.esp + 0x9Cu, c.ebx);  // 006C2850 mov [esp+0x9C], ebx
    CallAt(c, 0x0011D640, 0x006C285C);  // 006C2857 call 0x0011D640
    Push(c, 0x818C7Cu);  // 006C285C push 0x818C7C
    c.ecx = c.esp + 0x14u;  // 006C2861 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C286A);  // 006C2865 call 0x0011EB50
    Push(c, 0x0u);  // 006C286A push 0x00
    Push(c, 0x0u);  // 006C286C push 0x00
    Push(c, 0x0u);  // 006C286E push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006C2870 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006C2874 push 0xD786B4C
    Push(c, c.ecx);  // 006C2879 push ecx
    W32(c.esp + 0xB0u, c.ebp);  // 006C287A mov [esp+0xB0], ebp
    CallAt(c, R32(0x9221C4u), 0x006C2887);  // 006C2881 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C2887 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C288A lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.eax);  // 006C288E mov [esp+0x28], eax
    W32(c.esp + 0x9Cu, c.ebx);  // 006C2892 mov [esp+0x9C], ebx
    CallAt(c, 0x0011D640, 0x006C289E);  // 006C2899 call 0x0011D640
    Push(c, 0x818C6Cu);  // 006C289E push 0x818C6C
    c.ecx = c.esp + 0x14u;  // 006C28A3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C28AC);  // 006C28A7 call 0x0011EB50
    Push(c, 0x0u);  // 006C28AC push 0x00
    Push(c, 0x0u);  // 006C28AE push 0x00
    Push(c, 0x0u);  // 006C28B0 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006C28B2 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006C28B6 push 0xD786B4C
    c.edi = 0x2u;  // 006C28BB mov edi, 0x02
    Push(c, c.edx);  // 006C28C0 push edx
    W32(c.esp + 0xB0u, c.edi);  // 006C28C1 mov [esp+0xB0], edi
    CallAt(c, R32(0x9221C4u), 0x006C28CE);  // 006C28C8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C28CE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C28D1 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.eax);  // 006C28D5 mov [esp+0x34], eax
    W32(c.esp + 0x9Cu, c.ebx);  // 006C28D9 mov [esp+0x9C], ebx
    CallAt(c, 0x0011D640, 0x006C28E5);  // 006C28E0 call 0x0011D640
    Push(c, 0x818C5Cu);  // 006C28E5 push 0x818C5C
    c.ecx = c.esp + 0x14u;  // 006C28EA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C28F3);  // 006C28EE call 0x0011EB50
    Push(c, 0x0u);  // 006C28F3 push 0x00
    Push(c, 0x0u);  // 006C28F5 push 0x00
    Push(c, 0x0u);  // 006C28F7 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006C28F9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006C28FD push 0xD786B4C
    Push(c, c.eax);  // 006C2902 push eax
    W32(c.esp + 0xB0u, 0x3u);  // 006C2903 mov dword ptr [esp+0xB0], 0x03
    CallAt(c, R32(0x9221C4u), 0x006C2914);  // 006C290E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C2914 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C2917 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.eax);  // 006C291B mov [esp+0x3C], eax
    W32(c.esp + 0x9Cu, c.ebx);  // 006C291F mov [esp+0x9C], ebx
    CallAt(c, 0x0011D640, 0x006C292B);  // 006C2926 call 0x0011D640
    Push(c, 0x818C4Cu);  // 006C292B push 0x818C4C
    c.ecx = c.esp + 0x14u;  // 006C2930 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C2939);  // 006C2934 call 0x0011EB50
    Push(c, 0x0u);  // 006C2939 push 0x00
    Push(c, 0x0u);  // 006C293B push 0x00
    Push(c, 0x0u);  // 006C293D push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006C293F lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006C2943 push 0xD786B4C
    Push(c, c.ecx);  // 006C2948 push ecx
    W32(c.esp + 0xB0u, 0x4u);  // 006C2949 mov dword ptr [esp+0xB0], 0x04
    CallAt(c, R32(0x9221C4u), 0x006C295A);  // 006C2954 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C295A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C295D lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.eax);  // 006C2961 mov [esp+0x30], eax
    W32(c.esp + 0x9Cu, c.ebx);  // 006C2965 mov [esp+0x9C], ebx
    CallAt(c, 0x0011D640, 0x006C2971);  // 006C296C call 0x0011D640
    Push(c, 0x818C3Cu);  // 006C2971 push 0x818C3C
    c.ecx = c.esp + 0x14u;  // 006C2976 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C297F);  // 006C297A call 0x0011EB50
    Push(c, 0x0u);  // 006C297F push 0x00
    Push(c, 0x0u);  // 006C2981 push 0x00
    Push(c, 0x0u);  // 006C2983 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006C2985 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006C2989 push 0xD786B4C
    Push(c, c.edx);  // 006C298E push edx
    W32(c.esp + 0xB0u, 0x5u);  // 006C298F mov dword ptr [esp+0xB0], 0x05
    CallAt(c, R32(0x9221C4u), 0x006C29A0);  // 006C299A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C29A0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C29A3 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.eax);  // 006C29A7 mov [esp+0x2C], eax
    W32(c.esp + 0x9Cu, c.ebx);  // 006C29AB mov [esp+0x9C], ebx
    CallAt(c, 0x0011D640, 0x006C29B7);  // 006C29B2 call 0x0011D640
    c.esi = R32(0x921F94u);  // 006C29B7 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA9Cu);  // 006C29BD mov eax, [esi+0xA9C]
    c.esi = c.esi + 0xA94u;  // 006C29C3 add esi, 0xA94
    if (int32_t(c.eax) == 0) {  // 006C29CB jnbe 0x006C29D7
        Push(c, 0x4u);  // 006C29CD push 0x04
        Push(c, c.ebp);  // 006C29CF push ebp
        c.ecx = c.esi;  // 006C29D0 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006C29D7);  // 006C29D2 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 006C29D7 mov esi, [esi]
    W32(c.esi, 0x0u);  // 006C29D9 mov dword ptr [esi], 0x00
    c.esi = R32(0x921F94u);  // 006C29DF mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA9Cu);  // 006C29E5 mov eax, [esi+0xA9C]
    c.esi = c.esi + 0xA94u;  // 006C29EB add esi, 0xA94
    if (c.eax <= c.ebp) {  // 006C29F3 jnbe 0x006C29FF
        Push(c, 0x5u);  // 006C29F5 push 0x05
        Push(c, c.edi);  // 006C29F7 push edi
        c.ecx = c.esi;  // 006C29F8 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006C29FF);  // 006C29FA call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006C29FF mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 006C2A01 add eax, 0x04
    W32(c.eax, 0x0u);  // 006C2A04 mov dword ptr [eax], 0x00
    c.esi = R32(0x921F94u);  // 006C2A0A mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA9Cu);  // 006C2A10 mov eax, [esi+0xA9C]
    c.esi = c.esi + 0xA94u;  // 006C2A16 add esi, 0xA94
    if (c.eax <= c.edi) {  // 006C2A1E jnbe 0x006C2A2B
        Push(c, 0x6u);  // 006C2A20 push 0x06
        Push(c, 0x3u);  // 006C2A22 push 0x03
        c.ecx = c.esi;  // 006C2A24 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006C2A2B);  // 006C2A26 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006C2A2B mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 006C2A2D add eax, 0x08
    W32(c.eax, 0x0u);  // 006C2A30 mov dword ptr [eax], 0x00
    c.eax = R32(0x921F94u);  // 006C2A36 mov eax, [0x00921F94]
    c.ecx = R32(0x8CAB44u);  // 006C2A3B mov ecx, [0x008CAB44]
    W32(c.eax + 0xA7Cu, c.ecx);  // 006C2A41 mov [eax+0xA7C], ecx
    CallAt(c, 0x00692A50, 0x006C2A4C);  // 006C2A47 call 0x00692A50
    Push(c, 0x83B390u);  // 006C2A4C push 0x83B390
    c.ecx = c.esp + 0x14u;  // 006C2A51 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C2A5A);  // 006C2A55 call 0x0011EB50
    Push(c, 0x0u);  // 006C2A5A push 0x00
    Push(c, 0x0u);  // 006C2A5C push 0x00
    Push(c, 0x0u);  // 006C2A5E push 0x00
    c.edx = c.esp + 0x1Cu;  // 006C2A60 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006C2A64 push 0xD786B4C
    Push(c, c.edx);  // 006C2A69 push edx
    W32(c.esp + 0xB0u, 0x6u);  // 006C2A6A mov dword ptr [esp+0xB0], 0x06
    CallAt(c, R32(0x9221C4u), 0x006C2A7B);  // 006C2A75 call [0x009221C4]
    c.ecx = R32(0x921F94u);  // 006C2A7B mov ecx, [0x00921F94]
    W32(c.ecx + 0x9B0u, c.eax);  // 006C2A81 mov [ecx+0x9B0], eax
    c.esp = c.esp + 0x14u;  // 006C2A87 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C2A8A lea ecx, [esp+0x10]
    W32(c.esp + 0x9Cu, c.ebx);  // 006C2A8E mov [esp+0x9C], ebx
    CallAt(c, 0x0011D640, 0x006C2A9A);  // 006C2A95 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006C2A9A mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x9B0u);  // 006C2AA0 mov eax, [edx+0x9B0]
    Push(c, 0x989680u);  // 006C2AA6 push 0x989680
    Push(c, c.eax);  // 006C2AAB push eax
    CallAt(c, R32(0x922B94u), 0x006C2AB2);  // 006C2AAC call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 006C2AB2 add esp, 0x08
    Push(c, 0x7FF37Cu);  // 006C2AB5 push 0x7FF37C
    c.ecx = c.esp + 0x14u;  // 006C2ABA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C2AC3);  // 006C2ABE call 0x0011EB50
    Push(c, 0x0u);  // 006C2AC3 push 0x00
    Push(c, 0x0u);  // 006C2AC5 push 0x00
    Push(c, 0x0u);  // 006C2AC7 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006C2AC9 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006C2ACD push 0xD786B4C
    Push(c, c.ecx);  // 006C2AD2 push ecx
    W32(c.esp + 0xB0u, 0x7u);  // 006C2AD3 mov dword ptr [esp+0xB0], 0x07
    CallAt(c, R32(0x9221C4u), 0x006C2AE4);  // 006C2ADE call [0x009221C4]
    c.esi = R32(0x921F94u);  // 006C2AE4 mov esi, [0x00921F94]
    c.esi = c.esi + 0x9CCu;  // 006C2AEA add esi, 0x9CC
    c.edi = c.eax;  // 006C2AF0 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006C2AF2 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 006C2AF5 add esp, 0x14
    if (int32_t(c.eax) == 0) {  // 006C2AFA jnbe 0x006C2B06
        Push(c, 0x4u);  // 006C2AFC push 0x04
        Push(c, c.ebp);  // 006C2AFE push ebp
        c.ecx = c.esi;  // 006C2AFF mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C2B06);  // 006C2B01 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006C2B06 mov esi, [esi]
    c.ecx = c.esp + 0x10u;  // 006C2B08 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 006C2B0C mov [esi], edi
    W32(c.esp + 0x9Cu, c.ebx);  // 006C2B0E mov [esp+0x9C], ebx
    CallAt(c, 0x0011D640, 0x006C2B1A);  // 006C2B15 call 0x0011D640
    Push(c, 0x7FF390u);  // 006C2B1A push 0x7FF390
    c.ecx = c.esp + 0x14u;  // 006C2B1F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C2B28);  // 006C2B23 call 0x0011EB50
    Push(c, 0x0u);  // 006C2B28 push 0x00
    Push(c, 0x0u);  // 006C2B2A push 0x00
    Push(c, 0x0u);  // 006C2B2C push 0x00
    c.edx = c.esp + 0x1Cu;  // 006C2B2E lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006C2B32 push 0xD786B4C
    Push(c, c.edx);  // 006C2B37 push edx
    W32(c.esp + 0xB0u, 0x8u);  // 006C2B38 mov dword ptr [esp+0xB0], 0x08
    CallAt(c, R32(0x9221C4u), 0x006C2B49);  // 006C2B43 call [0x009221C4]
    c.esi = R32(0x921F94u);  // 006C2B49 mov esi, [0x00921F94]
    c.esi = c.esi + 0x9CCu;  // 006C2B4F add esi, 0x9CC
    c.edi = c.eax;  // 006C2B55 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006C2B57 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 006C2B5A add esp, 0x14
    if (c.eax <= c.ebp) {  // 006C2B5F jnbe 0x006C2B6C
        Push(c, 0x5u);  // 006C2B61 push 0x05
        Push(c, 0x2u);  // 006C2B63 push 0x02
        c.ecx = c.esi;  // 006C2B65 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C2B6C);  // 006C2B67 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006C2B6C mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 006C2B6E add esi, 0x04
    c.ecx = c.esp + 0x10u;  // 006C2B71 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 006C2B75 mov [esi], edi
    W32(c.esp + 0x9Cu, c.ebx);  // 006C2B77 mov [esp+0x9C], ebx
    CallAt(c, 0x0011D640, 0x006C2B83);  // 006C2B7E call 0x0011D640
    Push(c, 0x7FF368u);  // 006C2B83 push 0x7FF368
    c.ecx = c.esp + 0x14u;  // 006C2B88 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C2B91);  // 006C2B8C call 0x0011EB50
    Push(c, 0x0u);  // 006C2B91 push 0x00
    Push(c, 0x0u);  // 006C2B93 push 0x00
    Push(c, 0x0u);  // 006C2B95 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006C2B97 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006C2B9B push 0xD786B4C
    Push(c, c.eax);  // 006C2BA0 push eax
    W32(c.esp + 0xB0u, 0x9u);  // 006C2BA1 mov dword ptr [esp+0xB0], 0x09
    CallAt(c, R32(0x9221C4u), 0x006C2BB2);  // 006C2BAC call [0x009221C4]
    c.esi = R32(0x921F94u);  // 006C2BB2 mov esi, [0x00921F94]
    c.esi = c.esi + 0x9CCu;  // 006C2BB8 add esi, 0x9CC
    c.edi = c.eax;  // 006C2BBE mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006C2BC0 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 006C2BC3 add esp, 0x14
    if (c.eax <= 0x2u) {  // 006C2BC9 jnbe 0x006C2BD6
        Push(c, 0x6u);  // 006C2BCB push 0x06
        Push(c, 0x3u);  // 006C2BCD push 0x03
        c.ecx = c.esi;  // 006C2BCF mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C2BD6);  // 006C2BD1 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006C2BD6 mov esi, [esi]
    c.esi = c.esi + 0x8u;  // 006C2BD8 add esi, 0x08
    c.ecx = c.esp + 0x10u;  // 006C2BDB lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 006C2BDF mov [esi], edi
    W32(c.esp + 0x9Cu, c.ebx);  // 006C2BE1 mov [esp+0x9C], ebx
    CallAt(c, 0x0011D640, 0x006C2BED);  // 006C2BE8 call 0x0011D640
    c.esi = R32(0x921F94u);  // 006C2BED mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9D4u);  // 006C2BF3 mov eax, [esi+0x9D4]
    c.esi = c.esi + 0x9CCu;  // 006C2BF9 add esi, 0x9CC
    if (int32_t(c.eax) == 0) {  // 006C2C01 jnbe 0x006C2C0D
        Push(c, 0x4u);  // 006C2C03 push 0x04
        Push(c, c.ebp);  // 006C2C05 push ebp
        c.ecx = c.esi;  // 006C2C06 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C2C0D);  // 006C2C08 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006C2C0D mov esi, [esi]
    c.eax = R32(c.esi);  // 006C2C0F mov eax, [esi]
    Push(c, 0x0u);  // 006C2C11 push 0x00
    Push(c, c.eax);  // 006C2C13 push eax
    CallAt(c, R32(0x922520u), 0x006C2C1A);  // 006C2C14 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006C2C1A add esp, 0x08
    Push(c, 0x7F6000u);  // 006C2C1D push 0x7F6000
    Push(c, c.ecx);  // 006C2C22 push ecx
    c.ecx = c.esp;  // 006C2C23 mov ecx, esp
    W32(c.esp + 0x18u, c.eax);  // 006C2C25 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.esp);  // 006C2C29 mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 006C2C2D mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006C2C34);  // 006C2C2F call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C2C34 add esp, 0x08
    Push(c, 0x7FF37Cu);  // 006C2C37 push 0x7FF37C
    c.ecx = c.esp + 0x18u;  // 006C2C3C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C2C45);  // 006C2C40 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006C2C45 mov edx, [0x00921F94]
    Push(c, c.eax);  // 006C2C4B push eax
    c.ecx = c.esp + 0x14u;  // 006C2C4C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006C2C50 push ecx
    Push(c, c.ecx);  // 006C2C51 push ecx
    c.ecx = R32(c.edx + 0x9B0u);  // 006C2C52 mov ecx, [edx+0x9B0]
    c.eax = c.esp;  // 006C2C58 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006C2C5A mov [esp+0x24], esp
    Push(c, 0x6C2090u);  // 006C2C5E push 0x6C2090
    Push(c, 0x0u);  // 006C2C63 push 0x00
    Push(c, 0x0u);  // 006C2C65 push 0x00
    Push(c, 0x0u);  // 006C2C67 push 0x00
    Push(c, 0x0u);  // 006C2C69 push 0x00
    W32(c.esp + 0xBCu, 0xAu);  // 006C2C6B mov dword ptr [esp+0xBC], 0x0A
    W32(c.eax, c.ecx);  // 006C2C76 mov [eax], ecx
    CallAt(c, 0x0045B3B0, 0x006C2C7D);  // 006C2C78 call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 006C2C7D add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 006C2C80 lea ecx, [esp+0x14]
    W32(c.esp + 0x9Cu, c.ebx);  // 006C2C84 mov [esp+0x9C], ebx
    CallAt(c, 0x0011D640, 0x006C2C90);  // 006C2C8B call 0x0011D640
    c.esi = R32(0x921F94u);  // 006C2C90 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9D4u);  // 006C2C96 mov eax, [esi+0x9D4]
    c.esi = c.esi + 0x9CCu;  // 006C2C9C add esi, 0x9CC
    if (c.eax <= c.ebp) {  // 006C2CA4 jnbe 0x006C2CB1
        Push(c, 0x5u);  // 006C2CA6 push 0x05
        Push(c, 0x2u);  // 006C2CA8 push 0x02
        c.ecx = c.esi;  // 006C2CAA mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C2CB1);  // 006C2CAC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006C2CB1 mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 006C2CB3 add esi, 0x04
    c.esi = R32(c.esi);  // 006C2CB6 mov esi, [esi]
    Push(c, 0x0u);  // 006C2CB8 push 0x00
    Push(c, c.esi);  // 006C2CBA push esi
    CallAt(c, R32(0x922520u), 0x006C2CC1);  // 006C2CBB call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006C2CC1 add esp, 0x08
    Push(c, 0x7F6000u);  // 006C2CC4 push 0x7F6000
    Push(c, c.ecx);  // 006C2CC9 push ecx
    c.ecx = c.esp;  // 006C2CCA mov ecx, esp
    W32(c.esp + 0x18u, c.eax);  // 006C2CCC mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.esp);  // 006C2CD0 mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 006C2CD4 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006C2CDB);  // 006C2CD6 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C2CDB add esp, 0x08
    Push(c, 0x7FF390u);  // 006C2CDE push 0x7FF390
    c.ecx = c.esp + 0x18u;  // 006C2CE3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C2CEC);  // 006C2CE7 call 0x0011EB50
    Push(c, c.eax);  // 006C2CEC push eax
    c.edx = c.esp + 0x14u;  // 006C2CED lea edx, [esp+0x14]
    Push(c, c.edx);  // 006C2CF1 push edx
    Push(c, c.ecx);  // 006C2CF2 push ecx
    c.ecx = R32(0x921F94u);  // 006C2CF3 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x9B0u);  // 006C2CF9 mov edx, [ecx+0x9B0]
    c.eax = c.esp;  // 006C2CFF mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006C2D01 mov [esp+0x24], esp
    Push(c, 0x6C2090u);  // 006C2D05 push 0x6C2090
    Push(c, 0x0u);  // 006C2D0A push 0x00
    Push(c, 0x0u);  // 006C2D0C push 0x00
    Push(c, 0x0u);  // 006C2D0E push 0x00
    Push(c, 0x0u);  // 006C2D10 push 0x00
    W32(c.esp + 0xBCu, 0xBu);  // 006C2D12 mov dword ptr [esp+0xBC], 0x0B
    W32(c.eax, c.edx);  // 006C2D1D mov [eax], edx
    CallAt(c, 0x0045B3B0, 0x006C2D24);  // 006C2D1F call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 006C2D24 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 006C2D27 lea ecx, [esp+0x14]
    W32(c.esp + 0x9Cu, c.ebx);  // 006C2D2B mov [esp+0x9C], ebx
    CallAt(c, 0x0011D640, 0x006C2D37);  // 006C2D32 call 0x0011D640
    c.esi = R32(0x921F94u);  // 006C2D37 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9D4u);  // 006C2D3D mov eax, [esi+0x9D4]
    c.esi = c.esi + 0x9CCu;  // 006C2D43 add esi, 0x9CC
    if (c.eax <= 0x2u) {  // 006C2D4C jnbe 0x006C2D59
        Push(c, 0x6u);  // 006C2D4E push 0x06
        Push(c, 0x3u);  // 006C2D50 push 0x03
        c.ecx = c.esi;  // 006C2D52 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C2D59);  // 006C2D54 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006C2D59 mov esi, [esi]
    c.esi = c.esi + 0x8u;  // 006C2D5B add esi, 0x08
    c.esi = R32(c.esi);  // 006C2D5E mov esi, [esi]
    Push(c, 0x0u);  // 006C2D60 push 0x00
    Push(c, c.esi);  // 006C2D62 push esi
    CallAt(c, R32(0x922520u), 0x006C2D69);  // 006C2D63 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006C2D69 add esp, 0x08
    Push(c, 0x7F6000u);  // 006C2D6C push 0x7F6000
    Push(c, c.ecx);  // 006C2D71 push ecx
    c.ecx = c.esp;  // 006C2D72 mov ecx, esp
    W32(c.esp + 0x18u, c.eax);  // 006C2D74 mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.esp);  // 006C2D78 mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 006C2D7C mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006C2D83);  // 006C2D7E call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C2D83 add esp, 0x08
    Push(c, 0x7FF368u);  // 006C2D86 push 0x7FF368
    c.ecx = c.esp + 0x18u;  // 006C2D8B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C2D94);  // 006C2D8F call 0x0011EB50
    Push(c, c.eax);  // 006C2D94 push eax
    c.eax = c.esp + 0x14u;  // 006C2D95 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006C2D99 push eax
    Push(c, c.ecx);  // 006C2D9A push ecx
    c.ecx = R32(0x921F94u);  // 006C2D9B mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x9B0u);  // 006C2DA1 mov edx, [ecx+0x9B0]
    c.eax = c.esp;  // 006C2DA7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006C2DA9 mov [esp+0x24], esp
    Push(c, 0x6C2090u);  // 006C2DAD push 0x6C2090
    Push(c, 0x0u);  // 006C2DB2 push 0x00
    Push(c, 0x0u);  // 006C2DB4 push 0x00
    Push(c, 0x0u);  // 006C2DB6 push 0x00
    Push(c, 0x0u);  // 006C2DB8 push 0x00
    W32(c.esp + 0xBCu, 0xCu);  // 006C2DBA mov dword ptr [esp+0xBC], 0x0C
    W32(c.eax, c.edx);  // 006C2DC5 mov [eax], edx
    CallAt(c, 0x0045B3B0, 0x006C2DCC);  // 006C2DC7 call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 006C2DCC add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 006C2DCF lea ecx, [esp+0x14]
    W32(c.esp + 0x9Cu, c.ebx);  // 006C2DD3 mov [esp+0x9C], ebx
    CallAt(c, 0x0011D640, 0x006C2DDF);  // 006C2DDA call 0x0011D640
    c.edi = 0xEu;  // 006C2DDF mov edi, 0x0E
    c.ebp = 0xFu;  // 006C2DE4 mov ebp, 0x0F
    c.esp = c.esp;  // 006C2DE9 lea esp, [esp]
loc_006C2DF0:
    c.esi = R32(0x921F94u);  // 006C2DF0 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA9Cu);  // 006C2DF6 mov eax, [esi+0xA9C]
    c.esi = c.esi + 0xA94u;  // 006C2DFC add esi, 0xA94
    if (int32_t(c.eax) == 0) {  // 006C2E04 jnbe 0x006C2E11
        Push(c, 0x4u);  // 006C2E06 push 0x04
        Push(c, 0x1u);  // 006C2E08 push 0x01
        c.ecx = c.esi;  // 006C2E0A mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006C2E11);  // 006C2E0C call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 006C2E11 mov esi, [esi]
    if (R32(c.esi) == 0x0u) goto loc_006C32A0;  // 006C2E16 jz 0x006C32A0
    c.esi = R32(0x921F94u);  // 006C2E1C mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA9Cu);  // 006C2E22 mov eax, [esi+0xA9C]
    c.esi = c.esi + 0xA94u;  // 006C2E28 add esi, 0xA94
    if (c.eax <= 0x1u) {  // 006C2E31 jnbe 0x006C2E3E
        Push(c, 0x5u);  // 006C2E33 push 0x05
        Push(c, 0x2u);  // 006C2E35 push 0x02
        c.ecx = c.esi;  // 006C2E37 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006C2E3E);  // 006C2E39 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006C2E3E mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 006C2E40 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 006C2E43 add eax, 0x04
    if (c.ecx == 0) goto loc_006C32A0;  // 006C2E48 jz 0x006C32A0
    c.esi = R32(0x921F94u);  // 006C2E4E mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA9Cu);  // 006C2E54 mov eax, [esi+0xA9C]
    c.esi = c.esi + 0xA94u;  // 006C2E5A add esi, 0xA94
    if (c.eax <= 0x2u) {  // 006C2E63 jnbe 0x006C2E70
        Push(c, 0x6u);  // 006C2E65 push 0x06
        Push(c, 0x3u);  // 006C2E67 push 0x03
        c.ecx = c.esi;  // 006C2E69 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006C2E70);  // 006C2E6B call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006C2E70 mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 006C2E72 mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 006C2E75 add eax, 0x08
    if (c.ecx == 0) goto loc_006C32A0;  // 006C2E7A jz 0x006C32A0
    c.eax = c.esp + 0x1Fu;  // 006C2E80 lea eax, [esp+0x1F]
    Push(c, c.eax);  // 006C2E84 push eax
    CallAt(c, 0x00697F00, 0x006C2E8A);  // 006C2E85 call 0x00697F00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006C2E8A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006C2E8C add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_006C2F70;  // 006C2E91 jz 0x006C2F70
    c.ecx = R32(0x921F94u);  // 006C2E97 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x9C8u);  // 006C2E9D mov eax, [ecx+0x9C8]
    Push(c, c.eax);  // 006C2EA3 push eax
    CallAt(c, R32(0x922210u), 0x006C2EAA);  // 006C2EA4 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006C2EAA add esp, 0x04
    if (c.eax != 0) goto loc_006C2F70;  // 006C2EAF jnz 0x006C2F70
    c.eax = R32(c.esp + 0x20u);  // 006C2EB5 mov eax, [esp+0x20]
    if (c.eax != 0) {  // 006C2EBB jz 0x006C2F1F
        c.edx = R32(0x921F94u);  // 006C2EBD mov edx, [0x00921F94]
        c.eax = R32(c.esp + 0x2Cu);  // 006C2EC3 mov eax, [esp+0x2C]
        Push(c, 0x7F58B4u);  // 006C2EC7 push 0x7F58B4
        c.ecx = c.esp + 0x14u;  // 006C2ECC lea ecx, [esp+0x14]
        W32(c.edx + 0xA8Cu, c.eax);  // 006C2ED0 mov [edx+0xA8C], eax
        W32(c.esp + 0x24u, 0x0u);  // 006C2ED6 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x0011EB50, 0x006C2EE3);  // 006C2EDE call 0x0011EB50
        c.ecx = R32(0x921F94u);  // 006C2EE3 mov ecx, [0x00921F94]
        c.eax = R32(c.ecx + 0x854u);  // 006C2EE9 mov eax, [ecx+0x854]
        Push(c, 0x0u);  // 006C2EEF push 0x00
        Push(c, 0x0u);  // 006C2EF1 push 0x00
        c.edx = c.esp + 0x18u;  // 006C2EF3 lea edx, [esp+0x18]
        Push(c, c.edx);  // 006C2EF7 push edx
        Push(c, c.eax);  // 006C2EF8 push eax
        W32(c.esp + 0xACu, 0xDu);  // 006C2EF9 mov dword ptr [esp+0xAC], 0x0D
        CallAt(c, R32(0x92220Cu), 0x006C2F0A);  // 006C2F04 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 006C2F0A add esp, 0x10
        c.ecx = c.esp + 0x10u;  // 006C2F0D lea ecx, [esp+0x10]
        W32(c.esp + 0x9Cu, c.ebx);  // 006C2F11 mov [esp+0x9C], ebx
        CallAt(c, 0x0011D640, 0x006C2F1D);  // 006C2F18 call 0x0011D640
        goto loc_006C2F50;  // 006C2F1D jmp 0x006C2F50
    }
    Push(c, 0x2u);  // 006C2F1F push 0x02
    CallAt(c, R32(0x92222Cu), 0x006C2F27);  // 006C2F21 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 006C2F27 add esp, 0x04
    if (c.eax == 0x1u) {  // 006C2F2D jnz 0x006C2F40
        c.eax = R32(0x921F94u);  // 006C2F2F mov eax, [0x00921F94]
        c.ecx = R32(c.esp + 0x3Cu);  // 006C2F34 mov ecx, [esp+0x3C]
        W32(c.eax + 0xA8Cu, c.ecx);  // 006C2F38 mov [eax+0xA8C], ecx
        goto loc_006C2F50;  // 006C2F3E jmp 0x006C2F50
    }
    c.edx = R32(0x921F94u);  // 006C2F40 mov edx, [0x00921F94]
    c.eax = R32(c.esp + 0x30u);  // 006C2F46 mov eax, [esp+0x30]
    W32(c.edx + 0xA8Cu, c.eax);  // 006C2F4A mov [edx+0xA8C], eax
loc_006C2F50:
    c.esi = 0x7u;  // 006C2F50 mov esi, 0x07
loc_006C2F55:
    Push(c, 0x3F800000u);  // 006C2F55 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006C2F5F);  // 006C2F5A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006C2F5F add esp, 0x04
    c.esi = c.esi - 1u;  // 006C2F62 dec esi
    c.eax = 0u;  // 006C2F63 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 006C2F67 setnle al
    if (c.eax != 0) goto loc_006C2F55;  // 006C2F6C jnz 0x006C2F55
    goto loc_006C2FB7;  // 006C2F6E jmp 0x006C2FB7
loc_006C2F70:
    Push(c, 0x3u);  // 006C2F70 push 0x03
    CallAt(c, R32(0x92222Cu), 0x006C2F78);  // 006C2F72 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 006C2F78 add esp, 0x04
    if (c.eax == 0) {  // 006C2F7D jnz 0x006C2F91
        c.ecx = R32(0x921F94u);  // 006C2F7F mov ecx, [0x00921F94]
        c.edx = R32(c.esp + 0x38u);  // 006C2F85 mov edx, [esp+0x38]
        W32(c.ecx + 0xA8Cu, c.edx);  // 006C2F89 mov [ecx+0xA8C], edx
        goto loc_006C2FB7;  // 006C2F8F jmp 0x006C2FB7
    }
    if (c.eax == 0x1u) {  // 006C2F94 jnz 0x006C2FA7
        c.eax = R32(0x921F94u);  // 006C2F96 mov eax, [0x00921F94]
        c.ecx = R32(c.esp + 0x28u);  // 006C2F9B mov ecx, [esp+0x28]
        W32(c.eax + 0xA8Cu, c.ecx);  // 006C2F9F mov [eax+0xA8C], ecx
        goto loc_006C2FB7;  // 006C2FA5 jmp 0x006C2FB7
    }
    c.edx = R32(0x921F94u);  // 006C2FA7 mov edx, [0x00921F94]
    c.eax = R32(c.esp + 0x34u);  // 006C2FAD mov eax, [esp+0x34]
    W32(c.edx + 0xA8Cu, c.eax);  // 006C2FB1 mov [edx+0xA8C], eax
loc_006C2FB7:
    c.xmm[0] = X86Xmm{};  // 006C2FB7 xorps xmm0, xmm0
    c.eax = R32(0x921F94u);  // 006C2FBA mov eax, [0x00921F94]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006C2FBF movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006C2FC5 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006C2FCB movss [esp+0x48], xmm0
    c.ecx = R32(c.eax + 0xA8Cu);  // 006C2FD1 mov ecx, [eax+0xA8C]
    c.eax = R32(c.eax + 0x9B0u);  // 006C2FD7 mov eax, [eax+0x9B0]
    c.edx = c.esp + 0x40u;  // 006C2FDD lea edx, [esp+0x40]
    Push(c, c.edx);  // 006C2FE1 push edx
    Push(c, c.ecx);  // 006C2FE2 push ecx
    Push(c, c.eax);  // 006C2FE3 push eax
    CallAt(c, R32(0x9228CCu), 0x006C2FEA);  // 006C2FE4 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 006C2FEA add esp, 0x0C
    c.eax = 0x3D70A110u;  // 006C2FED mov eax, 0x3D70A110
    Push(c, c.eax);  // 006C2FF2 push eax
    Push(c, c.ecx);  // 006C2FF3 push ecx
    c.ecx = R32(0x921F94u);  // 006C2FF4 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x9B0u);  // 006C2FFA mov edx, [ecx+0x9B0]
    c.eax = c.esp;  // 006C3000 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006C3002 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 006C3006 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006C300D);  // 006C3008 call 0x0011E570
    Push(c, 0x3F4CCCCDu);  // 006C300D push 0x3F4CCCCD
    CallAt(c, 0x0011E4F0, 0x006C3017);  // 006C3012 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006C3017 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x9B0u);  // 006C301C mov eax, [eax+0x9B0]
    Push(c, c.eax);  // 006C3022 push eax
    CallAt(c, 0x0011DB20, 0x006C3028);  // 006C3023 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 006C3028 add esp, 0x10
    if (c.eax == 0) {  // 006C302D jnz 0x006C3034
        c.eax = 0x922E94u;  // 006C302F mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006C3034 push 0x5E241A2A
    c.ecx = c.eax;  // 006C3039 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006C3040);  // 006C303B call 0x0045CD50
    c.esi = c.eax;  // 006C3040 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006C3042 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 006C3047 jnbe 0x006C3054
        Push(c, 0x4u);  // 006C3049 push 0x04
        Push(c, 0x1u);  // 006C304B push 0x01
        c.ecx = c.esi;  // 006C304D mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C3054);  // 006C304F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006C3054 mov esi, [esi]
    c.esi = R32(c.esi);  // 006C3056 mov esi, [esi]
    Push(c, c.esi);  // 006C3058 push esi
    CallAt(c, R32(0x922210u), 0x006C305F);  // 006C3059 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006C305F add esp, 0x04
    if (c.eax == 0) goto loc_006C32A0;  // 006C3064 jz 0x006C32A0
    c.ecx = R32(0x921F94u);  // 006C306A mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x9B0u);  // 006C3070 mov eax, [ecx+0x9B0]
    Push(c, c.eax);  // 006C3076 push eax
    CallAt(c, 0x0011DB20, 0x006C307C);  // 006C3077 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C307C add esp, 0x04
    if (c.eax == 0) {  // 006C3081 jnz 0x006C3088
        c.eax = 0x922E94u;  // 006C3083 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006C3088 push 0x5E241A2A
    c.ecx = c.eax;  // 006C308D mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006C3094);  // 006C308F call 0x0045CD50
    c.esi = c.eax;  // 006C3094 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 006C309A jnbe 0x006C30A7
        Push(c, 0x5u);  // 006C309C push 0x05
        Push(c, 0x2u);  // 006C309E push 0x02
        c.ecx = c.esi;  // 006C30A0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C30A7);  // 006C30A2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006C30A7 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 006C30A9 add eax, 0x04
    c.eax = R32(c.eax);  // 006C30AC mov eax, [eax]
    Push(c, c.eax);  // 006C30AE push eax
    CallAt(c, R32(0x922210u), 0x006C30B5);  // 006C30AF call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006C30B5 add esp, 0x04
    if (c.eax == 0) goto loc_006C32A0;  // 006C30BA jz 0x006C32A0
    c.edx = R32(0x921F94u);  // 006C30C0 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x9B0u);  // 006C30C6 mov eax, [edx+0x9B0]
    Push(c, c.eax);  // 006C30CC push eax
    CallAt(c, R32(0x9228D4u), 0x006C30D3);  // 006C30CD call [0x009228D4]
    c.eax = R32(0x921F94u);  // 006C30D3 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x9B0u);  // 006C30D8 mov ecx, [eax+0x9B0]
    Push(c, c.ecx);  // 006C30DE push ecx
    c.edx = c.esp + 0x78u;  // 006C30DF lea edx, [esp+0x78]
    Push(c, c.edx);  // 006C30E3 push edx
    CallAt(c, R32(0x922B20u), 0x006C30EA);  // 006C30E4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006C30EA mov ecx, [eax]
    W32(c.esp + 0x70u, c.ecx);  // 006C30EC mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x4u);  // 006C30F0 mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 006C30F3 push 0x450CA000
    c.ecx = c.esp + 0x74u;  // 006C30F8 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 006C30FC push ecx
    W32(c.esp + 0x7Cu, c.edx);  // 006C30FD mov [esp+0x7C], edx
    c.eax = R32(c.eax + 0x8u);  // 006C3101 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 006C3104 push 0x40000000
    Push(c, 0x3E851EB8u);  // 006C3109 push 0x3E851EB8
    W32(c.esp + 0x88u, c.eax);  // 006C310E mov [esp+0x88], eax
    CallAt(c, R32(0x922444u), 0x006C311B);  // 006C3115 call [0x00922444]
    c.esp = c.esp + 0x1Cu;  // 006C311B add esp, 0x1C
    CallAt(c, 0x00692770, 0x006C3123);  // 006C311E call 0x00692770
    Push(c, 0x815B3Cu);  // 006C3123 push 0x815B3C
    c.ecx = c.esp + 0x18u;  // 006C3128 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C3131);  // 006C312C call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006C3131 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x9B0u);  // 006C3137 mov eax, [edx+0x9B0]
    c.ecx = c.esp + 0x14u;  // 006C313D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006C3141 push ecx
    Push(c, c.eax);  // 006C3142 push eax
    W32(c.esp + 0xA4u, c.edi);  // 006C3143 mov [esp+0xA4], edi
    CallAt(c, R32(0x9225F0u), 0x006C3150);  // 006C314A call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006C3150 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006C3153 lea ecx, [esp+0x14]
    W32(c.esp + 0x9Cu, c.ebx);  // 006C3157 mov [esp+0x9C], ebx
    CallAt(c, 0x0011D640, 0x006C3163);  // 006C315E call 0x0011D640
    c.eax = R32(0x921F94u);  // 006C3163 mov eax, [0x00921F94]
    c.edx = R32(c.eax + 0x9B0u);  // 006C3168 mov edx, [eax+0x9B0]
    c.esi = R32(c.eax + 0xA7Cu);  // 006C316E mov esi, [eax+0xA7C]
    Push(c, c.edx);  // 006C3174 push edx
    c.eax = c.esp + 0x80u;  // 006C3175 lea eax, [esp+0x80]
    Push(c, c.eax);  // 006C317C push eax
    CallAt(c, R32(0x922BA0u), 0x006C3183);  // 006C317D call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006C3183 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 006C3185 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 006C3189 mov edx, [eax+0x04]
    c.ecx = R32(0x921F94u);  // 006C318C mov ecx, [0x00921F94]
    W32(c.esp + 0x64u, c.edx);  // 006C3192 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 006C3196 mov eax, [eax+0x08]
    W32(c.esp + 0x68u, c.eax);  // 006C3199 mov [esp+0x68], eax
    c.edx = R32(c.ecx + 0x9B0u);  // 006C319D mov edx, [ecx+0x9B0]
    Push(c, c.edx);  // 006C31A3 push edx
    c.eax = c.esp + 0x94u;  // 006C31A4 lea eax, [esp+0x94]
    Push(c, c.eax);  // 006C31AB push eax
    CallAt(c, R32(0x922B20u), 0x006C31B2);  // 006C31AC call [0x00922B20]
    c.ecx = R32(c.eax);  // 006C31B2 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 006C31B4 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006C31B8 mov edx, [eax+0x04]
    c.ecx = R32(0x921F94u);  // 006C31BB mov ecx, [0x00921F94]
    W32(c.esp + 0x60u, c.edx);  // 006C31C1 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 006C31C5 mov eax, [eax+0x08]
    Push(c, c.esi);  // 006C31C8 push esi
    W32(c.esp + 0x68u, c.eax);  // 006C31C9 mov [esp+0x68], eax
    c.eax = R32(c.ecx + 0x9B0u);  // 006C31CD mov eax, [ecx+0x9B0]
    c.edx = c.esp + 0x6Cu;  // 006C31D3 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 006C31D7 push edx
    c.ecx = c.esp + 0x64u;  // 006C31D8 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 006C31DC push ecx
    Push(c, 0x54E3B2B6u);  // 006C31DD push 0x54E3B2B6
    Push(c, c.eax);  // 006C31E2 push eax
    CallAt(c, R32(0x9224C0u), 0x006C31E9);  // 006C31E3 call [0x009224C0]
    c.edx = R32(0x921F94u);  // 006C31E9 mov edx, [0x00921F94]
    c.esi = R32(c.edx + 0x9B0u);  // 006C31EF mov esi, [edx+0x9B0]
    Push(c, 0x10u);  // 006C31F5 push 0x10
    CallAt(c, R32(0x922928u), 0x006C31FD);  // 006C31F7 call [0x00922928]
    c.esp = c.esp + 0x28u;  // 006C31FD add esp, 0x28
    if (c.eax != 0) {  // 006C3202 jz 0x006C321D
        W32(c.eax, 0x7F4B00u);  // 006C3204 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x6C1240u);  // 006C320A mov dword ptr [eax+0x04], 0x6C1240
        W32(c.eax + 0x8u, c.esi);  // 006C3211 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x32AA25u);  // 006C3214 mov dword ptr [eax+0x0C], 0x32AA25
        goto loc_006C321F;  // 006C321B jmp 0x006C321F
    }
    c.eax = 0u;  // 006C321D xor eax, eax
loc_006C321F:
    Push(c, 0x0u);  // 006C321F push 0x00
    Push(c, c.eax);  // 006C3221 push eax
    Push(c, c.esi);  // 006C3222 push esi
    Push(c, 0x0u);  // 006C3223 push 0x00
    Push(c, 0x0u);  // 006C3225 push 0x00
    Push(c, 0x0u);  // 006C3227 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C322F);  // 006C3229 call [0x0092216C]
    Push(c, 0x3F800000u);  // 006C322F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006C3239);  // 006C3234 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 006C3239 add esp, 0x1C
    Push(c, 0x7FF3DCu);  // 006C323C push 0x7FF3DC
    c.ecx = c.esp + 0x28u;  // 006C3241 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006C324A);  // 006C3245 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006C324A mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x9B0u);  // 006C324F mov eax, [eax+0x9B0]
    Push(c, 0x0u);  // 006C3255 push 0x00
    Push(c, 0x0u);  // 006C3257 push 0x00
    Push(c, 0x0u);  // 006C3259 push 0x00
    c.ecx = c.esp + 0x30u;  // 006C325B lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006C325F push ecx
    Push(c, c.eax);  // 006C3260 push eax
    W32(c.esp + 0xB0u, c.ebp);  // 006C3261 mov [esp+0xB0], ebp
    CallAt(c, R32(0x9221DCu), 0x006C326E);  // 006C3268 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006C326E add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 006C3271 lea ecx, [esp+0x24]
    W32(c.esp + 0x9Cu, c.ebx);  // 006C3275 mov [esp+0x9C], ebx
    CallAt(c, 0x0011D640, 0x006C3281);  // 006C327C call 0x0011D640
    Push(c, 0x40ECCCCDu);  // 006C3281 push 0x40ECCCCD
    Push(c, 0x40800000u);  // 006C3286 push 0x40800000
    CallAt(c, R32(0x922238u), 0x006C3291);  // 006C328B call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 006C3291 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 006C3295 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x006C329D);  // 006C3298 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006C329D add esp, 0x04
loc_006C32A0:
    Push(c, 0x0u);  // 006C32A0 push 0x00
    CallAt(c, 0x0011E540, 0x006C32A7);  // 006C32A2 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006C32A7 add esp, 0x04
    goto loc_006C2DF0;  // 006C32AA jmp 0x006C2DF0
}

// BroLvl_omaha_beach_TrenchBegin (006CC9E0): calls the script interface's GScr_GetEntArray ("trench_begin"), ScrWait_NotifyName ("trigger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("Into those trenches, now!"), the script interface's GScr_PlaySoundWithNotify ("OMA_E05LAA_HAW_Intothoset"), the script interface's GScr_GetEntArray ("trench_end"), ScrWait_NotifyName ("trigger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_f_f_OMAHEACH ("JCauto551"), Scr_StartThread_ent_str_f_f_OMAHEACH ("JCauto97"), ScrCall_SendGameMessageBoldCStr_OMAHEACH ("Move towards that radio tower, we gotta take it out!"), the script interface's GScr_PlaySoundWithNotify ("OMA_E05L04_HAW_MoveToward"), Scr_WaitTill, Scr_HashName ("objective_complete_3"), the script interface's Scr_QueueNotify, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("Schmitty, get down!"), the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_SMI_Keepyourfr"), Scr_GetEntArray ("wood_break_jc"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("radio_entrance"), ScrWait_NotifyName ("trigger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_Delete, the script interface's Scr_SendGameMessageBold ("Suppresss..."), the script interface's GScr_PlaySoundWithNotify ("OMA_E06LAB_HAW_Suppressth"), Scr_WaitTill, the script interface's Scr_SendGameMessageBold ("I could use a little help over here..."), the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_SMI_Icouldusea"), BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("ridge_guys1"), BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("ridge_guys2"), BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("mine2_guys"), BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("engineer_killaz1"), Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0x4DC7AA96); threads of BroLvl_omaha_beach_SpawnGroup, BroScr_SetupStackers, BroLvl_omaha_beach_BarricadeRadio; in an SEH frame, its script strings released
void BroLvl_omaha_beach_TrenchBegin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 006CC9E0 push 0xFFFFFFFF
    Push(c, 0x35F0C0u);  // 006CC9E2 push 0x35F0C0
    c.eax = R32(c.fs_base);  // 006CC9E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006CC9ED push eax
    W32(c.fs_base, c.esp);  // 006CC9EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 006CC9F5 sub esp, 0x44
    c.eax = R32(0x921F94u);  // 006CC9F8 mov eax, [0x00921F94]
    Push(c, c.ebx);  // 006CC9FD push ebx
    Push(c, c.ebp);  // 006CC9FE push ebp
    Push(c, c.esi);  // 006CC9FF push esi
    Push(c, c.edi);  // 006CCA00 push edi
    c.ebx = 0u;  // 006CCA01 xor ebx, ebx
    Push(c, 0x817F14u);  // 006CCA03 push 0x817F14
    c.ecx = c.esp + 0x18u;  // 006CCA08 lea ecx, [esp+0x18]
    W32(c.eax + 0x158u, c.ebx);  // 006CCA0C mov [eax+0x158], ebx
    CallAt(c, 0x0011EB50, 0x006CCA17);  // 006CCA12 call 0x0011EB50
    Push(c, c.ebx);  // 006CCA17 push ebx
    Push(c, c.ebx);  // 006CCA18 push ebx
    Push(c, c.ebx);  // 006CCA19 push ebx
    c.ebp = 0xD786B4Cu;  // 006CCA1A mov ebp, 0xD786B4C
    c.ecx = c.esp + 0x20u;  // 006CCA1F lea ecx, [esp+0x20]
    Push(c, c.ebp);  // 006CCA23 push ebp
    Push(c, c.ecx);  // 006CCA24 push ecx
    W32(c.esp + 0x70u, c.ebx);  // 006CCA25 mov [esp+0x70], ebx
    CallAt(c, R32(0x9221C4u), 0x006CCA2F);  // 006CCA29 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006CCA2F or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006CCA32 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006CCA35 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006CCA39 mov esi, eax
    W32(c.esp + 0x5Cu, c.edi);  // 006CCA3B mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x006CCA44);  // 006CCA3F call 0x0011D640
    Push(c, 0x83AA58u);  // 006CCA44 push 0x83AA58
    Push(c, c.ecx);  // 006CCA49 push ecx
    c.eax = c.esp;  // 006CCA4A mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006CCA4C mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006CCA50 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006CCA57);  // 006CCA52 call 0x0011E750
    c.eax = R32(0x921F94u);  // 006CCA57 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006CCA5C add esp, 0x08
    if (c.eax != c.ebx) {  // 006CCA61 jz 0x006CCA68
        c.eax = c.eax + 0x4u;  // 006CCA63 add eax, 0x04
        goto loc_006CCA6A;  // 006CCA66 jmp 0x006CCA6A
    }
    c.eax = 0u;  // 006CCA68 xor eax, eax
loc_006CCA6A:
    c.esi = R32(c.eax);  // 006CCA6A mov esi, [eax]
    Push(c, 0xCu);  // 006CCA6C push 0x0C
    CallAt(c, R32(0x922928u), 0x006CCA74);  // 006CCA6E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CCA74 add esp, 0x04
    if (c.eax != c.ebx) {  // 006CCA79 jz 0x006CCA8D
        W32(c.eax, 0x7F5BA0u);  // 006CCA7B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B0EA0u);  // 006CCA81 mov dword ptr [eax+0x04], 0x6B0EA0
        W32(c.eax + 0x8u, c.esi);  // 006CCA88 mov [eax+0x08], esi
        goto loc_006CCA8F;  // 006CCA8B jmp 0x006CCA8F
    }
    c.eax = 0u;  // 006CCA8D xor eax, eax
loc_006CCA8F:
    Push(c, c.ebx);  // 006CCA8F push ebx
    Push(c, c.eax);  // 006CCA90 push eax
    Push(c, c.esi);  // 006CCA91 push esi
    Push(c, c.ebx);  // 006CCA92 push ebx
    Push(c, c.ebx);  // 006CCA93 push ebx
    Push(c, c.ebx);  // 006CCA94 push ebx
    CallAt(c, R32(0x92216Cu), 0x006CCA9B);  // 006CCA95 call [0x0092216C]
    Push(c, 0x8197F8u);  // 006CCA9B push 0x8197F8
    CallAt(c, 0x005B45B0, 0x006CCAA5);  // 006CCAA0 call 0x005B45B0
    c.esp = c.esp + 0x1Cu;  // 006CCAA5 add esp, 0x1C
    Push(c, 0x8197DCu);  // 006CCAA8 push 0x8197DC
    c.ecx = c.esp + 0x18u;  // 006CCAAD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CCAB6);  // 006CCAB1 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006CCAB6 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006CCABC mov eax, [edx+0x8A0]
    Push(c, c.ebx);  // 006CCAC2 push ebx
    Push(c, 0x4DC7AA96u);  // 006CCAC3 push 0x4DC7AA96
    c.ecx = c.esp + 0x1Cu;  // 006CCAC8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006CCACC push ecx
    Push(c, c.eax);  // 006CCACD push eax
    W32(c.esp + 0x6Cu, 0x1u);  // 006CCACE mov dword ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x92220Cu), 0x006CCADC);  // 006CCAD6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006CCADC add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006CCADF lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.edi);  // 006CCAE3 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x006CCAEC);  // 006CCAE7 call 0x0011D640
    Push(c, 0x8197D0u);  // 006CCAEC push 0x8197D0
    c.ecx = c.esp + 0x18u;  // 006CCAF1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CCAFA);  // 006CCAF5 call 0x0011EB50
    Push(c, c.ebx);  // 006CCAFA push ebx
    Push(c, c.ebx);  // 006CCAFB push ebx
    Push(c, c.ebx);  // 006CCAFC push ebx
    c.edx = c.esp + 0x20u;  // 006CCAFD lea edx, [esp+0x20]
    Push(c, c.ebp);  // 006CCB01 push ebp
    Push(c, c.edx);  // 006CCB02 push edx
    W32(c.esp + 0x70u, 0x2u);  // 006CCB03 mov dword ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9221C4u), 0x006CCB11);  // 006CCB0B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006CCB11 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006CCB14 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006CCB18 mov esi, eax
    W32(c.esp + 0x5Cu, c.edi);  // 006CCB1A mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x006CCB23);  // 006CCB1E call 0x0011D640
    Push(c, 0x83AA58u);  // 006CCB23 push 0x83AA58
    Push(c, c.ecx);  // 006CCB28 push ecx
    c.eax = c.esp;  // 006CCB29 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006CCB2B mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006CCB2F mov [eax], esi
    CallAt(c, 0x0011E750, 0x006CCB36);  // 006CCB31 call 0x0011E750
    LoadSS(c, 0, R32(0x83EB20u));  // 006CCB36 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x10u);  // 006CCB3E push 0x10
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006CCB40 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922928u), 0x006CCB4C);  // 006CCB46 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 006CCB4C add esp, 0x0C
    if (c.eax != c.ebx) {  // 006CCB51 jz 0x006CCB6C
        c.ecx = R32(c.esp + 0x14u);  // 006CCB53 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 006CCB57 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x697410u);  // 006CCB5D mov dword ptr [eax+0x04], 0x697410
        W32(c.eax + 0x8u, c.esi);  // 006CCB64 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 006CCB67 mov [eax+0x0C], ecx
        goto loc_006CCB6E;  // 006CCB6A jmp 0x006CCB6E
    }
    c.eax = 0u;  // 006CCB6C xor eax, eax
loc_006CCB6E:
    Push(c, c.ebx);  // 006CCB6E push ebx
    Push(c, c.eax);  // 006CCB6F push eax
    Push(c, c.esi);  // 006CCB70 push esi
    Push(c, c.ebx);  // 006CCB71 push ebx
    Push(c, c.ebx);  // 006CCB72 push ebx
    Push(c, c.ebx);  // 006CCB73 push ebx
    CallAt(c, R32(0x92216Cu), 0x006CCB7A);  // 006CCB74 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CCB7A mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CCB7F add esp, 0x18
    if (c.eax != c.ebx) {  // 006CCB84 jz 0x006CCB8B
        c.esi = c.eax + 0x4u;  // 006CCB86 lea esi, [eax+0x04]
        goto loc_006CCB8D;  // 006CCB89 jmp 0x006CCB8D
    }
    c.esi = 0u;  // 006CCB8B xor esi, esi
loc_006CCB8D:
    Push(c, 0x8197C4u);  // 006CCB8D push 0x8197C4
    c.ecx = c.esp + 0x20u;  // 006CCB92 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006CCB9B);  // 006CCB96 call 0x0011EB50
    c.edx = c.esp + 0x13u;  // 006CCB9B lea edx, [esp+0x13]
    Push(c, c.edx);  // 006CCB9F push edx
    c.edx = R32(c.esi);  // 006CCBA0 mov edx, [esi]
    c.ecx = c.esp + 0x18u;  // 006CCBA2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006CCBA6 push ecx
    Push(c, c.eax);  // 006CCBA7 push eax
    Push(c, c.ecx);  // 006CCBA8 push ecx
    c.eax = c.esp;  // 006CCBA9 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006CCBAB mov [esp+0x30], esp
    Push(c, 0x6A8FA0u);  // 006CCBAF push 0x6A8FA0
    Push(c, c.ebx);  // 006CCBB4 push ebx
    Push(c, c.ebx);  // 006CCBB5 push ebx
    Push(c, c.ebx);  // 006CCBB6 push ebx
    Push(c, c.ebx);  // 006CCBB7 push ebx
    W32(c.esp + 0x80u, 0x3u);  // 006CCBB8 mov dword ptr [esp+0x80], 0x03
    W8(c.esp + 0x37u, uint8_t((c.ebx & 0xFF)));  // 006CCBC3 mov byte ptr [esp+0x37], bl
    W32(c.esp + 0x38u, c.ebp);  // 006CCBC7 mov [esp+0x38], ebp
    W32(c.eax, c.edx);  // 006CCBCB mov [eax], edx
    CallAt(c, 0x006D0F70, 0x006CCBD2);  // 006CCBCD call 0x006D0F70
    c.esp = c.esp + 0x24u;  // 006CCBD2 add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 006CCBD5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.edi);  // 006CCBD9 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x006CCBE2);  // 006CCBDD call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CCBE2 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006CCBE9 jz 0x006CCBF0
        c.esi = c.eax + 0x4u;  // 006CCBEB lea esi, [eax+0x04]
        goto loc_006CCBF2;  // 006CCBEE jmp 0x006CCBF2
    }
    c.esi = 0u;  // 006CCBF0 xor esi, esi
loc_006CCBF2:
    Push(c, 0x8197B8u);  // 006CCBF2 push 0x8197B8
    c.ecx = c.esp + 0x18u;  // 006CCBF7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CCC00);  // 006CCBFB call 0x0011EB50
    c.ecx = c.esp + 0x13u;  // 006CCC00 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 006CCC04 push ecx
    c.edx = c.esp + 0x20u;  // 006CCC05 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006CCC09 push edx
    Push(c, c.eax);  // 006CCC0A push eax
    Push(c, c.ecx);  // 006CCC0B push ecx
    c.ecx = R32(c.esi);  // 006CCC0C mov ecx, [esi]
    c.eax = c.esp;  // 006CCC0E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006CCC10 mov [esp+0x30], esp
    Push(c, 0x6A8FA0u);  // 006CCC14 push 0x6A8FA0
    Push(c, c.ebx);  // 006CCC19 push ebx
    Push(c, c.ebx);  // 006CCC1A push ebx
    Push(c, c.ebx);  // 006CCC1B push ebx
    Push(c, c.ebx);  // 006CCC1C push ebx
    W32(c.esp + 0x80u, 0x4u);  // 006CCC1D mov dword ptr [esp+0x80], 0x04
    W8(c.esp + 0x37u, uint8_t((c.ebx & 0xFF)));  // 006CCC28 mov byte ptr [esp+0x37], bl
    W32(c.esp + 0x40u, c.ebp);  // 006CCC2C mov [esp+0x40], ebp
    W32(c.eax, c.ecx);  // 006CCC30 mov [eax], ecx
    CallAt(c, 0x006D0F70, 0x006CCC37);  // 006CCC32 call 0x006D0F70
    c.esp = c.esp + 0x24u;  // 006CCC37 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 006CCC3A lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.edi);  // 006CCC3E mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x006CCC47);  // 006CCC42 call 0x0011D640
    Push(c, 0x819780u);  // 006CCC47 push 0x819780
    CallAt(c, 0x006D1000, 0x006CCC51);  // 006CCC4C call 0x006D1000
    c.esp = c.esp + 0x4u;  // 006CCC51 add esp, 0x04
    Push(c, 0x819764u);  // 006CCC54 push 0x819764
    c.ecx = c.esp + 0x18u;  // 006CCC59 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CCC62);  // 006CCC5D call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006CCC62 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006CCC68 mov eax, [edx+0x8A0]
    Push(c, c.ebx);  // 006CCC6E push ebx
    Push(c, 0x4DC7AA96u);  // 006CCC6F push 0x4DC7AA96
    c.ecx = c.esp + 0x1Cu;  // 006CCC74 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006CCC78 push ecx
    Push(c, c.eax);  // 006CCC79 push eax
    W32(c.esp + 0x6Cu, 0x5u);  // 006CCC7A mov dword ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x92220Cu), 0x006CCC88);  // 006CCC82 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006CCC88 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006CCC8B lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.edi);  // 006CCC8F mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x006CCC98);  // 006CCC93 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006CCC98 mov edx, [0x00921F94]
    c.eax = 0x4DC7AA96u;  // 006CCC9E mov eax, 0x4DC7AA96
    Push(c, c.eax);  // 006CCCA3 push eax
    Push(c, c.ecx);  // 006CCCA4 push ecx
    c.ecx = R32(c.edx + 0x8A0u);  // 006CCCA5 mov ecx, [edx+0x8A0]
    c.eax = c.esp;  // 006CCCAB mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006CCCAD mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006CCCB1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006CCCB8);  // 006CCCB3 call 0x0011E570
    c.eax = R32(0x921F94u);  // 006CCCB8 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006CCCBD add esp, 0x08
    if (c.eax != c.ebx) {  // 006CCCC2 jz 0x006CCCC9
        c.esi = c.eax + 0x4u;  // 006CCCC4 lea esi, [eax+0x04]
        goto loc_006CCCCB;  // 006CCCC7 jmp 0x006CCCCB
    }
    c.esi = 0u;  // 006CCCC9 xor esi, esi
loc_006CCCCB:
    c.edx = c.esp + 0x20u;  // 006CCCCB lea edx, [esp+0x20]
    Push(c, 0x815CFCu);  // 006CCCCF push 0x815CFC
    Push(c, c.edx);  // 006CCCD4 push edx
    CallAt(c, 0x0011D890, 0x006CCCDA);  // 006CCCD5 call 0x0011D890
    c.eax = R32(c.eax);  // 006CCCDA mov eax, [eax]
    c.ecx = R32(c.esi);  // 006CCCDC mov ecx, [esi]
    Push(c, c.eax);  // 006CCCDE push eax
    Push(c, c.ecx);  // 006CCCDF push ecx
    CallAt(c, R32(0x9221A4u), 0x006CCCE6);  // 006CCCE0 call [0x009221A4]
    Push(c, 0x819750u);  // 006CCCE6 push 0x819750
    CallAt(c, 0x005B45B0, 0x006CCCF0);  // 006CCCEB call 0x005B45B0
    c.esp = c.esp + 0x14u;  // 006CCCF0 add esp, 0x14
    Push(c, 0x819738u);  // 006CCCF3 push 0x819738
    c.ecx = c.esp + 0x18u;  // 006CCCF8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CCD01);  // 006CCCFC call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006CCD01 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x854u);  // 006CCD06 mov eax, [eax+0x854]
    Push(c, c.ebx);  // 006CCD0C push ebx
    Push(c, c.ebx);  // 006CCD0D push ebx
    c.ecx = c.esp + 0x1Cu;  // 006CCD0E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006CCD12 push ecx
    Push(c, c.eax);  // 006CCD13 push eax
    W32(c.esp + 0x6Cu, 0x6u);  // 006CCD14 mov dword ptr [esp+0x6C], 0x06
    CallAt(c, R32(0x92220Cu), 0x006CCD22);  // 006CCD1C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006CCD22 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006CCD25 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.edi);  // 006CCD29 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x006CCD32);  // 006CCD2D call 0x0011D640
    W32(c.esp + 0x30u, c.ebx);  // 006CCD32 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006CCD36 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 006CCD3A mov [esp+0x38], ebx
    Push(c, 0x819728u);  // 006CCD3E push 0x819728
    c.ecx = c.esp + 0x18u;  // 006CCD43 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, 0x7u);  // 006CCD47 mov dword ptr [esp+0x60], 0x07
    CallAt(c, 0x0011EB50, 0x006CCD54);  // 006CCD4F call 0x0011EB50
    Push(c, c.ebx);  // 006CCD54 push ebx
    c.edx = c.esp + 0x34u;  // 006CCD55 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006CCD59 push edx
    c.eax = c.ebp;  // 006CCD5A mov eax, ebp
    Push(c, c.eax);  // 006CCD5C push eax
    c.eax = c.esp + 0x20u;  // 006CCD5D lea eax, [esp+0x20]
    Push(c, c.eax);  // 006CCD61 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x8u));  // 006CCD62 mov byte ptr [esp+0x6C], 0x08
    CallAt(c, 0x0011F5D0, 0x006CCD6C);  // 006CCD67 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006CCD6C add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006CCD6F lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 006CCD73 mov byte ptr [esp+0x5C], 0x07
    CallAt(c, 0x0011D640, 0x006CCD7D);  // 006CCD78 call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 006CCD7D mov eax, [esp+0x38]
    c.ecx = 0u;  // 006CCD81 xor ecx, ecx
    c.esi = 0u;  // 006CCD83 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 006CCD87 setnle cl
    if (c.ecx == c.ebx) goto loc_006CCDFB;  // 006CCD8C jz 0x006CCDFB
    c.ebp = 0x14F560u;  // 006CCD8E mov ebp, 0x14F560
loc_006CCD93:
    if (c.esi < c.eax) {  // 006CCD95 jnb 0x006CCDA0
        c.ecx = R32(c.esp + 0x30u);  // 006CCD97 mov ecx, [esp+0x30]
        c.eax = c.ecx + c.esi * 4;  // 006CCD9B lea eax, [ecx+esi*4]
        goto loc_006CCDB8;  // 006CCD9E jmp 0x006CCDB8
    }
    c.eax = c.esi + 0x1u;  // 006CCDA0 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 006CCDA3 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006CCDA6 push edx
    Push(c, c.eax);  // 006CCDA7 push eax
    c.ecx = c.esp + 0x38u;  // 006CCDA8 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006CCDB1);  // 006CCDAC call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 006CCDB1 mov eax, [esp+0x30]
    c.eax = c.eax + c.esi * 4;  // 006CCDB5 lea eax, [eax+esi*4]
loc_006CCDB8:
    c.edi = R32(c.eax);  // 006CCDB8 mov edi, [eax]
    Push(c, 0xCu);  // 006CCDBA push 0x0C
    CallAt(c, R32(0x922928u), 0x006CCDC2);  // 006CCDBC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CCDC2 add esp, 0x04
    if (c.eax != c.ebx) {  // 006CCDC7 jz 0x006CCDD7
        W32(c.eax, 0x7F5BA0u);  // 006CCDC9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 006CCDCF mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 006CCDD2 mov [eax+0x08], edi
        goto loc_006CCDD9;  // 006CCDD5 jmp 0x006CCDD9
    }
    c.eax = 0u;  // 006CCDD7 xor eax, eax
loc_006CCDD9:
    Push(c, c.ebx);  // 006CCDD9 push ebx
    Push(c, c.eax);  // 006CCDDA push eax
    Push(c, c.edi);  // 006CCDDB push edi
    Push(c, c.ebx);  // 006CCDDC push ebx
    Push(c, c.ebx);  // 006CCDDD push ebx
    Push(c, c.ebx);  // 006CCDDE push ebx
    CallAt(c, R32(0x92216Cu), 0x006CCDE5);  // 006CCDDF call [0x0092216C]
    c.eax = R32(c.esp + 0x50u);  // 006CCDE5 mov eax, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 006CCDE9 add esp, 0x18
    c.esi = c.esi + 1u;  // 006CCDEC inc esi
    c.ecx = 0u;  // 006CCDED xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006CCDF1 setl cl
    if (c.ecx != c.ebx) goto loc_006CCD93;  // 006CCDF6 jnz 0x006CCD93
    c.edi = c.edi | 0xFFFFFFFFu;  // 006CCDF8 or edi, 0xFFFFFFFF
loc_006CCDFB:
    c.eax = R32(0x921F94u);  // 006CCDFB mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006CCE02 jz 0x006CCE09
        c.eax = c.eax + 0x4u;  // 006CCE04 add eax, 0x04
        goto loc_006CCE0B;  // 006CCE07 jmp 0x006CCE0B
    }
    c.eax = 0u;  // 006CCE09 xor eax, eax
loc_006CCE0B:
    c.esi = R32(c.eax);  // 006CCE0B mov esi, [eax]
    Push(c, 0xCu);  // 006CCE0D push 0x0C
    CallAt(c, R32(0x922928u), 0x006CCE15);  // 006CCE0F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CCE15 add esp, 0x04
    if (c.eax != c.ebx) {  // 006CCE1A jz 0x006CCE2E
        W32(c.eax, 0x7F5BA0u);  // 006CCE1C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6CBF40u);  // 006CCE22 mov dword ptr [eax+0x04], 0x6CBF40
        W32(c.eax + 0x8u, c.esi);  // 006CCE29 mov [eax+0x08], esi
        goto loc_006CCE30;  // 006CCE2C jmp 0x006CCE30
    }
    c.eax = 0u;  // 006CCE2E xor eax, eax
loc_006CCE30:
    Push(c, c.ebx);  // 006CCE30 push ebx
    Push(c, c.eax);  // 006CCE31 push eax
    Push(c, c.esi);  // 006CCE32 push esi
    Push(c, c.ebx);  // 006CCE33 push ebx
    Push(c, c.ebx);  // 006CCE34 push ebx
    Push(c, c.ebx);  // 006CCE35 push ebx
    CallAt(c, R32(0x92216Cu), 0x006CCE3C);  // 006CCE36 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CCE3C mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CCE41 add esp, 0x18
    if (c.eax != c.ebx) {  // 006CCE46 jz 0x006CCE4D
        c.eax = c.eax + 0x4u;  // 006CCE48 add eax, 0x04
        goto loc_006CCE4F;  // 006CCE4B jmp 0x006CCE4F
    }
    c.eax = 0u;  // 006CCE4D xor eax, eax
loc_006CCE4F:
    c.esi = R32(c.eax);  // 006CCE4F mov esi, [eax]
    Push(c, 0xCu);  // 006CCE51 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CCE59);  // 006CCE53 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CCE59 add esp, 0x04
    if (c.eax != c.ebx) {  // 006CCE5E jz 0x006CCE72
        W32(c.eax, 0x7F5BA0u);  // 006CCE60 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A0AB0u);  // 006CCE66 mov dword ptr [eax+0x04], 0x6A0AB0
        W32(c.eax + 0x8u, c.esi);  // 006CCE6D mov [eax+0x08], esi
        goto loc_006CCE74;  // 006CCE70 jmp 0x006CCE74
    }
    c.eax = 0u;  // 006CCE72 xor eax, eax
loc_006CCE74:
    Push(c, c.ebx);  // 006CCE74 push ebx
    Push(c, c.eax);  // 006CCE75 push eax
    Push(c, c.esi);  // 006CCE76 push esi
    Push(c, c.ebx);  // 006CCE77 push ebx
    Push(c, c.ebx);  // 006CCE78 push ebx
    Push(c, c.ebx);  // 006CCE79 push ebx
    CallAt(c, R32(0x92216Cu), 0x006CCE80);  // 006CCE7A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006CCE80 add esp, 0x18
    Push(c, 0x819718u);  // 006CCE83 push 0x819718
    c.ecx = c.esp + 0x18u;  // 006CCE88 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CCE91);  // 006CCE8C call 0x0011EB50
    Push(c, c.ebx);  // 006CCE91 push ebx
    Push(c, c.ebx);  // 006CCE92 push ebx
    Push(c, c.ebx);  // 006CCE93 push ebx
    c.ecx = c.esp + 0x20u;  // 006CCE94 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006CCE98 push 0xD786B4C
    Push(c, c.ecx);  // 006CCE9D push ecx
    W8(c.esp + 0x70u, uint8_t(0x9u));  // 006CCE9E mov byte ptr [esp+0x70], 0x09
    CallAt(c, R32(0x9221C4u), 0x006CCEA9);  // 006CCEA3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006CCEA9 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006CCEAC lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006CCEB0 mov esi, eax
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 006CCEB2 mov byte ptr [esp+0x5C], 0x07
    CallAt(c, 0x0011D640, 0x006CCEBC);  // 006CCEB7 call 0x0011D640
    Push(c, 0x83AA58u);  // 006CCEBC push 0x83AA58
    Push(c, c.ecx);  // 006CCEC1 push ecx
    c.eax = c.esp;  // 006CCEC2 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006CCEC4 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 006CCEC8 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006CCECF);  // 006CCECA call 0x0011E750
    LoadSS(c, 0, R32(0x83EB20u));  // 006CCECF movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x10u);  // 006CCED7 push 0x10
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006CCED9 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922928u), 0x006CCEE5);  // 006CCEDF call [0x00922928]
    c.esp = c.esp + 0xCu;  // 006CCEE5 add esp, 0x0C
    if (c.eax != c.ebx) {  // 006CCEEA jz 0x006CCF05
        c.edx = R32(c.esp + 0x1Cu);  // 006CCEEC mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A70u);  // 006CCEF0 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x697410u);  // 006CCEF6 mov dword ptr [eax+0x04], 0x697410
        W32(c.eax + 0x8u, c.esi);  // 006CCEFD mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 006CCF00 mov [eax+0x0C], edx
        goto loc_006CCF07;  // 006CCF03 jmp 0x006CCF07
    }
    c.eax = 0u;  // 006CCF05 xor eax, eax
loc_006CCF07:
    Push(c, c.ebx);  // 006CCF07 push ebx
    Push(c, c.eax);  // 006CCF08 push eax
    Push(c, c.esi);  // 006CCF09 push esi
    Push(c, c.ebx);  // 006CCF0A push ebx
    Push(c, c.ebx);  // 006CCF0B push ebx
    Push(c, c.ebx);  // 006CCF0C push ebx
    CallAt(c, R32(0x92216Cu), 0x006CCF13);  // 006CCF0D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006CCF13 add esp, 0x18
    W32(c.esp + 0x24u, c.ebx);  // 006CCF16 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006CCF1A mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 006CCF1E mov [esp+0x2C], ebx
    Push(c, 0x83208Cu);  // 006CCF22 push 0x83208C
    c.ecx = c.esp + 0x18u;  // 006CCF27 lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0xAu));  // 006CCF2B mov byte ptr [esp+0x60], 0x0A
    CallAt(c, 0x0011EB50, 0x006CCF35);  // 006CCF30 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 006CCF35 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006CCF39 push eax
    c.ecx = c.esp + 0x28u;  // 006CCF3A lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006CCF3E push ecx
    W8(c.esp + 0x64u, uint8_t(0xBu));  // 006CCF3F mov byte ptr [esp+0x64], 0x0B
    CallAt(c, R32(0x9223D0u), 0x006CCF4A);  // 006CCF44 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 006CCF4A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006CCF4D lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 006CCF51 mov byte ptr [esp+0x5C], 0x0A
    CallAt(c, 0x0011D640, 0x006CCF5B);  // 006CCF56 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 006CCF5B mov ecx, [esp+0x2C]
    c.eax = 0u;  // 006CCF5F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006CCF63 setnle al
    if (c.eax == c.ebx) goto loc_006CD01A;  // 006CCF68 jz 0x006CD01A
    c.edi = 0u;  // 006CCF6E xor edi, edi
    c.esi = 0x1u;  // 006CCF70 mov esi, 0x01
loc_006CCF75:
    c.ebp = c.esi - 0x1u;  // 006CCF75 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006CCF7A jnb 0x006CCF85
        c.edx = R32(c.esp + 0x24u);  // 006CCF7C mov edx, [esp+0x24]
        c.eax = c.edi + c.edx * 1;  // 006CCF80 lea eax, [edi+edx*1]
        goto loc_006CCF9A;  // 006CCF83 jmp 0x006CCF9A
    }
    c.eax = c.esi + 0x3u;  // 006CCF85 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006CCF88 push eax
    Push(c, c.esi);  // 006CCF89 push esi
    c.ecx = c.esp + 0x2Cu;  // 006CCF8A lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006CCF93);  // 006CCF8E call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 006CCF93 mov ecx, [esp+0x24]
    c.eax = c.edi + c.ecx * 1;  // 006CCF97 lea eax, [edi+ecx*1]
loc_006CCF9A:
    c.edx = R32(c.eax);  // 006CCF9A mov edx, [eax]
    Push(c, c.edx);  // 006CCF9C push edx
    c.eax = c.esp + 0x4Cu;  // 006CCF9D lea eax, [esp+0x4C]
    Push(c, c.eax);  // 006CCFA1 push eax
    CallAt(c, R32(0x922B20u), 0x006CCFA8);  // 006CCFA2 call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 006CCFA8 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 006CCFAB mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 006CCFAD mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.edx);  // 006CCFB0 mov [esp+0x48], edx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 006CCFB4 movss xmm0, dword ptr [esp+0x48]
    c.esp = c.esp + 0x8u;  // 006CCFBA add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(0x819714u);
    W32(c.esp + 0x3Cu, c.ecx);  // 006CCFC4 mov [esp+0x3C], ecx
    W32(c.esp + 0x44u, c.eax);  // 006CCFC8 mov [esp+0x44], eax
    if (!(fa > fb)) goto loc_006CCFFD;  // 006CCFCC jbe 0x006CCFFD
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 006CCFD2 jnb 0x006CCFDD
        c.ecx = R32(c.esp + 0x24u);  // 006CCFD4 mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 006CCFD8 lea eax, [edi+ecx*1]
        goto loc_006CCFF1;  // 006CCFDB jmp 0x006CCFF1
    }
    c.edx = c.esi + 0x3u;  // 006CCFDD lea edx, [esi+0x03]
    Push(c, c.edx);  // 006CCFE0 push edx
    Push(c, c.esi);  // 006CCFE1 push esi
    c.ecx = c.esp + 0x2Cu;  // 006CCFE2 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006CCFEB);  // 006CCFE6 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 006CCFEB mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 006CCFEF add eax, edi
loc_006CCFF1:
    c.eax = R32(c.eax);  // 006CCFF1 mov eax, [eax]
    Push(c, c.eax);  // 006CCFF3 push eax
    CallAt(c, R32(0x922540u), 0x006CCFFA);  // 006CCFF4 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006CCFFA add esp, 0x04
loc_006CCFFD:
    c.ecx = R32(c.esp + 0x2Cu);  // 006CCFFD mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 006CD001 inc esi
    c.eax = 0u;  // 006CD002 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006CD004 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006CD007 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006CD00C setl al
    if (c.eax != c.ebx) goto loc_006CCF75;  // 006CD011 jnz 0x006CCF75
    c.edi = c.edi | 0xFFFFFFFFu;  // 006CD017 or edi, 0xFFFFFFFF
loc_006CD01A:
    Push(c, c.ebx);  // 006CD01A push ebx
    c.ecx = c.esp + 0x18u;  // 006CD01B lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5D0, 0x006CD024);  // 006CD01F call 0x0011D5D0
    Push(c, 0x819704u);  // 006CD024 push 0x819704
    c.ecx = c.esp + 0x18u;  // 006CD029 lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0xCu));  // 006CD02D mov byte ptr [esp+0x60], 0x0C
    CallAt(c, 0x0011DD20, 0x006CD037);  // 006CD032 call 0x0011DD20
    c.eax = R32(c.esp + 0x14u);  // 006CD037 mov eax, [esp+0x14]
    if (c.eax != c.ebx) {  // 006CD03D jz 0x006CD044
        c.eax = c.eax + 0x6u;  // 006CD03F add eax, 0x06
        goto loc_006CD046;  // 006CD042 jmp 0x006CD046
    }
    c.eax = 0u;  // 006CD044 xor eax, eax
loc_006CD046:
    Push(c, c.eax);  // 006CD046 push eax
    CallAt(c, R32(0x92214Cu), 0x006CD04D);  // 006CD047 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006CD04D add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006CD050 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 006CD054 mov byte ptr [esp+0x5C], 0x0A
    CallAt(c, 0x0011D640, 0x006CD05E);  // 006CD059 call 0x0011D640
    Push(c, 0x8196E8u);  // 006CD05E push 0x8196E8
    c.ecx = c.esp + 0x18u;  // 006CD063 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CD06C);  // 006CD067 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006CD06C mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006CD071 mov eax, [eax+0x8A0]
    Push(c, c.ebx);  // 006CD077 push ebx
    Push(c, 0x4DC7AA96u);  // 006CD078 push 0x4DC7AA96
    c.ecx = c.esp + 0x1Cu;  // 006CD07D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006CD081 push ecx
    Push(c, c.eax);  // 006CD082 push eax
    W8(c.esp + 0x6Cu, uint8_t(0xDu));  // 006CD083 mov byte ptr [esp+0x6C], 0x0D
    CallAt(c, R32(0x92220Cu), 0x006CD08E);  // 006CD088 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006CD08E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006CD091 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 006CD095 mov byte ptr [esp+0x5C], 0x0A
    CallAt(c, 0x0011D640, 0x006CD09F);  // 006CD09A call 0x0011D640
    c.edx = R32(0x921F94u);  // 006CD09F mov edx, [0x00921F94]
    c.eax = 0x4DC7AA96u;  // 006CD0A5 mov eax, 0x4DC7AA96
    Push(c, c.eax);  // 006CD0AA push eax
    Push(c, c.ecx);  // 006CD0AB push ecx
    c.ecx = R32(c.edx + 0x8A0u);  // 006CD0AC mov ecx, [edx+0x8A0]
    c.eax = c.esp;  // 006CD0B2 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006CD0B4 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006CD0B8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006CD0BF);  // 006CD0BA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006CD0BF add esp, 0x08
    Push(c, c.ebx);  // 006CD0C2 push ebx
    c.ecx = c.esp + 0x18u;  // 006CD0C3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5D0, 0x006CD0CC);  // 006CD0C7 call 0x0011D5D0
    Push(c, 0x8196C0u);  // 006CD0CC push 0x8196C0
    c.ecx = c.esp + 0x18u;  // 006CD0D1 lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0xEu));  // 006CD0D5 mov byte ptr [esp+0x60], 0x0E
    CallAt(c, 0x0011DD20, 0x006CD0DF);  // 006CD0DA call 0x0011DD20
    c.eax = R32(c.esp + 0x14u);  // 006CD0DF mov eax, [esp+0x14]
    if (c.eax != c.ebx) {  // 006CD0E5 jz 0x006CD0EC
        c.eax = c.eax + 0x6u;  // 006CD0E7 add eax, 0x06
        goto loc_006CD0EE;  // 006CD0EA jmp 0x006CD0EE
    }
    c.eax = 0u;  // 006CD0EC xor eax, eax
loc_006CD0EE:
    Push(c, c.eax);  // 006CD0EE push eax
    CallAt(c, R32(0x92214Cu), 0x006CD0F5);  // 006CD0EF call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006CD0F5 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006CD0F8 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 006CD0FC mov byte ptr [esp+0x5C], 0x0A
    CallAt(c, 0x0011D640, 0x006CD106);  // 006CD101 call 0x0011D640
    Push(c, 0x8196A8u);  // 006CD106 push 0x8196A8
    c.ecx = c.esp + 0x1Cu;  // 006CD10B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006CD114);  // 006CD10F call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006CD114 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x854u);  // 006CD11A mov eax, [edx+0x854]
    Push(c, c.ebx);  // 006CD120 push ebx
    Push(c, c.ebx);  // 006CD121 push ebx
    c.ecx = c.esp + 0x20u;  // 006CD122 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006CD126 push ecx
    Push(c, c.eax);  // 006CD127 push eax
    W8(c.esp + 0x6Cu, uint8_t(0xFu));  // 006CD128 mov byte ptr [esp+0x6C], 0x0F
    CallAt(c, R32(0x92220Cu), 0x006CD133);  // 006CD12D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006CD133 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006CD136 lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 006CD13A mov byte ptr [esp+0x5C], 0x0A
    CallAt(c, 0x0011D640, 0x006CD144);  // 006CD13F call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CD144 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006CD14B jz 0x006CD152
        c.esi = c.eax + 0x4u;  // 006CD14D lea esi, [eax+0x04]
        goto loc_006CD154;  // 006CD150 jmp 0x006CD154
    }
    c.esi = 0u;  // 006CD152 xor esi, esi
loc_006CD154:
    Push(c, c.ecx);  // 006CD154 push ecx
    c.eax = c.esp;  // 006CD155 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006CD157 mov [esp+0x24], esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 006CD15B mov byte ptr [eax], bl
    c.eax = 0xD786B4Cu;  // 006CD15D mov eax, 0xD786B4C
    Push(c, c.eax);  // 006CD162 push eax
    Push(c, c.ecx);  // 006CD163 push ecx
    c.ecx = c.esp;  // 006CD164 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006CD166 mov [esp+0x2C], esp
    Push(c, 0x81969Cu);  // 006CD16A push 0x81969C
    CallAt(c, 0x0011EB50, 0x006CD174);  // 006CD16F call 0x0011EB50
    c.edx = R32(c.esi);  // 006CD174 mov edx, [esi]
    Push(c, c.ecx);  // 006CD176 push ecx
    c.eax = c.esp;  // 006CD177 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006CD179 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 006CD17D mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006CD184);  // 006CD17F call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006CD184 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006CD189 add esp, 0x10
    if (c.eax != c.ebx) {  // 006CD18E jz 0x006CD195
        c.esi = c.eax + 0x4u;  // 006CD190 lea esi, [eax+0x04]
        goto loc_006CD197;  // 006CD193 jmp 0x006CD197
    }
    c.esi = 0u;  // 006CD195 xor esi, esi
loc_006CD197:
    Push(c, c.ecx);  // 006CD197 push ecx
    c.eax = c.esp;  // 006CD198 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006CD19A mov [esp+0x24], esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 006CD19E mov byte ptr [eax], bl
    c.eax = 0xD786B4Cu;  // 006CD1A0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006CD1A5 push eax
    Push(c, c.ecx);  // 006CD1A6 push ecx
    c.ecx = c.esp;  // 006CD1A7 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006CD1A9 mov [esp+0x2C], esp
    Push(c, 0x819690u);  // 006CD1AD push 0x819690
    CallAt(c, 0x0011EB50, 0x006CD1B7);  // 006CD1B2 call 0x0011EB50
    Push(c, c.ecx);  // 006CD1B7 push ecx
    c.ecx = R32(c.esi);  // 006CD1B8 mov ecx, [esi]
    c.eax = c.esp;  // 006CD1BA mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006CD1BC mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 006CD1C0 mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006CD1C7);  // 006CD1C2 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006CD1C7 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006CD1CC add esp, 0x10
    if (c.eax != c.ebx) {  // 006CD1D1 jz 0x006CD1D8
        c.esi = c.eax + 0x4u;  // 006CD1D3 lea esi, [eax+0x04]
        goto loc_006CD1DA;  // 006CD1D6 jmp 0x006CD1DA
    }
    c.esi = 0u;  // 006CD1D8 xor esi, esi
loc_006CD1DA:
    Push(c, c.ecx);  // 006CD1DA push ecx
    c.eax = c.esp;  // 006CD1DB mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006CD1DD mov [esp+0x24], esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 006CD1E1 mov byte ptr [eax], bl
    c.eax = 0xD786B4Cu;  // 006CD1E3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006CD1E8 push eax
    Push(c, c.ecx);  // 006CD1E9 push ecx
    c.ecx = c.esp;  // 006CD1EA mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006CD1EC mov [esp+0x2C], esp
    Push(c, 0x819684u);  // 006CD1F0 push 0x819684
    CallAt(c, 0x0011EB50, 0x006CD1FA);  // 006CD1F5 call 0x0011EB50
    c.edx = R32(c.esi);  // 006CD1FA mov edx, [esi]
    Push(c, c.ecx);  // 006CD1FC push ecx
    c.eax = c.esp;  // 006CD1FD mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006CD1FF mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 006CD203 mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006CD20A);  // 006CD205 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006CD20A mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006CD20F add esp, 0x10
    if (c.eax != c.ebx) {  // 006CD214 jz 0x006CD21B
        c.esi = c.eax + 0x4u;  // 006CD216 lea esi, [eax+0x04]
        goto loc_006CD21D;  // 006CD219 jmp 0x006CD21D
    }
    c.esi = 0u;  // 006CD21B xor esi, esi
loc_006CD21D:
    Push(c, c.ecx);  // 006CD21D push ecx
    c.eax = c.esp;  // 006CD21E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006CD220 mov [esp+0x24], esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 006CD224 mov byte ptr [eax], bl
    c.eax = 0xD786B4Cu;  // 006CD226 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006CD22B push eax
    Push(c, c.ecx);  // 006CD22C push ecx
    c.ecx = c.esp;  // 006CD22D mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006CD22F mov [esp+0x2C], esp
    Push(c, 0x816E30u);  // 006CD233 push 0x816E30
    CallAt(c, 0x0011EB50, 0x006CD23D);  // 006CD238 call 0x0011EB50
    Push(c, c.ecx);  // 006CD23D push ecx
    c.ecx = R32(c.esi);  // 006CD23E mov ecx, [esi]
    c.eax = c.esp;  // 006CD240 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006CD242 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 006CD246 mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006CD24D);  // 006CD248 call 0x006A8FA0
    c.eax = R32(c.esp + 0x34u);  // 006CD24D mov eax, [esp+0x34]
    c.esp = c.esp + 0x10u;  // 006CD251 add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 006CD256 mov byte ptr [esp+0x5C], 0x07
    if (ua != ub) {  // 006CD25B jz 0x006CD266
        Push(c, c.eax);  // 006CD25D push eax
        CallAt(c, 0x002F5E10, 0x006CD263);  // 006CD25E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006CD263 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 006CD266 mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x5Cu, c.edi);  // 006CD26C mov [esp+0x5C], edi
    if (ua != ub) {  // 006CD270 jz 0x006CD27B
        Push(c, c.eax);  // 006CD272 push eax
        CallAt(c, 0x002F5E10, 0x006CD278);  // 006CD273 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006CD278 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x54u);  // 006CD27B mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 006CD27F pop edi
    c.esi = Pop(c);  // 006CD280 pop esi
    c.ebp = Pop(c);  // 006CD281 pop ebp
    W32(c.fs_base, c.ecx);  // 006CD282 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006CD289 pop ebx
    c.esp = c.esp + 0x50u;  // 006CD28A add esp, 0x50
    return Ret(c);  // 006CD28D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006A1A50) { decomp::BroLvl_omaheach_EndOnString_GetEntArray_objective_complete_6(ctx); }
DECOMP_FUNC(006A2F90) { decomp::BroLvl_omaha_beach_Event8dEliminateOfficers(ctx); }
DECOMP_FUNC(006A5BB0) { decomp::BroLvl_omaha_beach_FinalObjectiveCounter(ctx); }
DECOMP_FUNC(006A7C40) { decomp::BroLvl_omaha_beach_VehicleThink(ctx); }
DECOMP_FUNC(006BB120) { decomp::BroLvl_omaheach_GetEntArray_WaitTill_trigger_floodbuildings_pre(ctx); }
DECOMP_FUNC(006C27C0) { decomp::BroLvl_omaheach_EndOn_Wait_target_flak88_1(ctx); }
DECOMP_FUNC(006CC9E0) { decomp::BroLvl_omaha_beach_TrenchBegin(ctx); }
