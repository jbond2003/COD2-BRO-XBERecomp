// qcommon/stream: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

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

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Stream_ResolveXmbParts (0023CFB0)
// Stream_ResolveXmbParts: each of a model's parts (+0x10 of them, listed at +0x14): its 5 level slots (+0x24) that are
// set looked up by name in the skinned model manager (0x2bf80 with the slot, a flag word on the frame whose low byte
// is cleared and whose other bytes the game never wrote); the slot's +8 the answer, the part's +0x20 the first answer
void Stream_ResolveXmbParts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 0023CFB0 sub esp, 0x0C
    c.ecx = R32(c.ebx + 0x10u);  // 0023CFB3 mov ecx, [ebx+0x10]
    c.eax = 0u;  // 0023CFB6 xor eax, eax
    ua = c.ecx;
    W32(c.esp, c.eax);  // 0023CFBA mov [esp], eax
    if (int32_t(ua) == 0) goto loc_0023D030;  // 0023CFBD jbe 0x0023D030
    ua = c.eax; ub = c.ecx;
    Push(c, c.ebp);  // 0023CFC1 push ebp
    Push(c, c.esi);  // 0023CFC2 push esi
    Push(c, c.edi);  // 0023CFC3 push edi
    if (ua < ub) goto loc_0023CFC6;  // 0023CFC4 jb 0x0023CFC6
loc_0023CFC6:
    c.ecx = R32(c.ebx + 0x14u);  // 0023CFC6 mov ecx, [ebx+0x14]
    c.edi = R32(c.ecx + c.eax * 4);  // 0023CFC9 mov edi, [ecx+eax*4]
    c.esi = c.edi + 0x24u;  // 0023CFCC lea esi, [edi+0x24]
    c.ebp = 0x5u;  // 0023CFCF mov ebp, 0x05
loc_0023CFD4:
    c.eax = R32(c.esi);  // 0023CFD4 mov eax, [esi]
    if (c.eax == 0) goto loc_0023D017;  // 0023CFD8 jz 0x0023D017
    c.eax = R32(c.eax + 0x4u);  // 0023CFDA mov eax, [eax+0x04]
    Push(c, 0x0u);  // 0023CFDD push 0x00
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0023CFDF mov byte ptr [esp+0x14], 0x00
    c.edx = R32(c.esp + 0x14u);  // 0023CFE4 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0023CFE8 push edx
    c.edx = R32(0x95F6B0u);  // 0023CFE9 mov edx, [0x0095F6B0]
    Push(c, c.eax);  // 0023CFEF push eax
    c.ecx = c.esp + 0x20u;  // 0023CFF0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0023CFF4 push ecx
    Push(c, c.edx);  // 0023CFF5 push edx
    c.edx = R32(c.esp + 0x30u);  // 0023CFF6 mov edx, [esp+0x30]
    CallAt(c, 0x0002BF80, 0x0023CFFF);  // 0023CFFA call 0x0002BF80
    c.eax = R32(c.esi);  // 0023CFFF mov eax, [esi]
    c.ecx = R32(c.esp + 0x14u);  // 0023D001 mov ecx, [esp+0x14]
    W32(c.eax + 0x8u, c.ecx);  // 0023D005 mov [eax+0x08], ecx
    c.eax = R32(c.edi + 0x20u);  // 0023D008 mov eax, [edi+0x20]
    if (c.eax != 0) goto loc_0023D017;  // 0023D00D jnz 0x0023D017
    c.edx = R32(c.esi);  // 0023D00F mov edx, [esi]
    c.eax = R32(c.edx + 0x8u);  // 0023D011 mov eax, [edx+0x08]
    W32(c.edi + 0x20u, c.eax);  // 0023D014 mov [edi+0x20], eax
loc_0023D017:
    c.esi = c.esi + 0x4u;  // 0023D017 add esi, 0x04
    c.ebp = c.ebp - 1u;  // 0023D01A dec ebp
    if (c.ebp != 0) goto loc_0023CFD4;  // 0023D01B jnz 0x0023CFD4
    c.eax = R32(c.esp + 0xCu);  // 0023D01D mov eax, [esp+0x0C]
    c.ecx = R32(c.ebx + 0x10u);  // 0023D021 mov ecx, [ebx+0x10]
    c.eax = c.eax + 1u;  // 0023D024 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0xCu, c.eax);  // 0023D027 mov [esp+0x0C], eax
    if (ua < ub) goto loc_0023CFC6;  // 0023D02B jb 0x0023CFC6
    c.edi = Pop(c);  // 0023D02D pop edi
    c.esi = Pop(c);  // 0023D02E pop esi
    c.ebp = Pop(c);  // 0023D02F pop ebp
loc_0023D030:
    c.esp = c.esp + 0xCu;  // 0023D030 add esp, 0x0C
    return Ret(c, 0x4);  // 0023D033 ret 0x04
}

// Func_0028BEA0 (0028BEA0)
// Stream_LoadSpace: a zone's space chunk needs no loading: it does nothing
void Func_0028BEA0(X86Context& c) {
    return Ret(c);  // 0028BEA0 ret
}

// Stream_RemoveFreeBlocks (0028C050): each heap of a zone record (+0x90, count +0x8C) taken off the heap list
// (0x8FF4A8, count 0x8FF5A8, the last moved in), released (0x42560) and its header returned to the header pool; then
// the count 0 (stdcall)
void Stream_RemoveFreeBlocks(X86Context& c) {
    Push(c, c.ebx);  // 0028C050 push ebx
    Push(c, c.ebp);  // 0028C051 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0028C052 mov ebp, [esp+0x0C]
    c.eax = R32(c.ebp + 0x8Cu);  // 0028C056 mov eax, [ebp+0x8C]
    c.ebx = 0u;  // 0028C05C xor ebx, ebx
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_0028C0D9;  // 0028C060 jle 0x0028C0D9
    Push(c, c.esi);  // 0028C062 push esi
    Push(c, c.edi);  // 0028C063 push edi
    c.edi = c.ebp + 0x90u;  // 0028C064 lea edi, [ebp+0x90]
    // 0028C06A lea ebx, [ebx] (filler)
loc_0028C070:
    c.ecx = R32(0x8FF5A8u);  // 0028C070 mov ecx, [0x008FF5A8]
    c.esi = R32(c.edi);  // 0028C076 mov esi, [edi]
    c.eax = 0u;  // 0028C078 xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_0028C0A5;  // 0028C07C jle 0x0028C0A5
    // 0028C07E mov edi, edi (filler)
loc_0028C080:
    if (R32(c.eax * 4 + 0x8FF4A8u) != c.esi) {  // 0028C087 jz 0x0028C090
        c.eax = c.eax + 1u;  // 0028C089 inc eax
        if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0028C080;  // 0028C08C jl 0x0028C080
        goto loc_0028C0A5;  // 0028C08E jmp 0x0028C0A5
    }
    c.edx = R32(c.ecx * 4 + 0x8FF4A4u);  // 0028C090 mov edx, [ecx*4+0x8FF4A4]
    c.ecx = c.ecx - 1u;  // 0028C097 dec ecx
    W32(c.eax * 4 + 0x8FF4A8u, c.edx);  // 0028C098 mov [eax*4+0x8FF4A8], edx
    W32(0x8FF5A8u, c.ecx);  // 0028C09F mov [0x008FF5A8], ecx
loc_0028C0A5:
    Push(c, c.esi);  // 0028C0A5 push esi
    CallAt(c, 0x00042560, 0x0028C0AB);  // 0028C0A6 call 0x00042560
    c.ecx = R32(0x95F628u);  // 0028C0AB mov ecx, [0x0095F628]
    c.esp = c.esp + 0x4u;  // 0028C0B1 add esp, 0x04
    Push(c, c.esi);  // 0028C0B4 push esi
    CallAt(c, 0x00044910, 0x0028C0BA);  // 0028C0B5 call 0x00044910
    c.eax = R32(c.ebp + 0x8Cu);  // 0028C0BA mov eax, [ebp+0x8C]
    c.ebx = c.ebx + 1u;  // 0028C0C0 inc ebx
    c.edi = c.edi + 0x4u;  // 0028C0C1 add edi, 0x04
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_0028C070;  // 0028C0C6 jl 0x0028C070
    c.edi = Pop(c);  // 0028C0C8 pop edi
    c.esi = Pop(c);  // 0028C0C9 pop esi
    W32(c.ebp + 0x8Cu, 0x0u);  // 0028C0CA mov dword ptr [ebp+0x8C], 0x00
    c.ebp = Pop(c);  // 0028C0D4 pop ebp
    c.ebx = Pop(c);  // 0028C0D5 pop ebx
    return Ret(c, 0x4);  // 0028C0D6 ret 0x04
loc_0028C0D9:
    W32(c.ebp + 0x8Cu, c.ebx);  // 0028C0D9 mov [ebp+0x8C], ebx
    c.ebp = Pop(c);  // 0028C0DF pop ebp
    c.ebx = Pop(c);  // 0028C0E0 pop ebx
    return Ret(c, 0x4);  // 0028C0E1 ret 0x04
}

// Stream_ReleaseTextures (0028CF40)
// Stream_ReleaseTextures(manager, id): each texture of the zone's list (+0x10, +0x14) that is loaded (+0x28 bit 0)
// released, a texture in state 3 (+0xC) with the manager's flag +0xC cleared and +0xE set around it; every entry
// emptied. The manager's flag +0xC is set meanwhile
void Stream_ReleaseTextures(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0028CF40 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 0028CF41 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 0028CF45 push esi
    W8(c.ebp + 0xCu, uint8_t(0x1u));  // 0028CF46 mov byte ptr [ebp+0x0C], 0x01
    c.esi = R32(c.ebp + c.eax * 4 + 0x5Cu);  // 0028CF4A mov esi, [ebp+eax*4+0x5C]
    if (c.esi == 0) goto loc_0028CFCF;  // 0028CF50 jz 0x0028CFCF
    c.eax = R32(c.esi + 0x10u);  // 0028CF52 mov eax, [esi+0x10]
    Push(c, c.edi);  // 0028CF55 push edi
    c.edi = 0u;  // 0028CF56 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_0028CFC5;  // 0028CF5A jbe 0x0028CFC5
    Push(c, c.ebx);  // 0028CF5C push ebx
    // 0028CF5D lea ecx, [ecx] (filler)
loc_0028CF60:
    ua = c.edi; ub = R32(c.esi + 0x10u);
    c.eax = c.edi;  // 0028CF63 mov eax, edi
    if (ua >= ub) {  // 0028CF65 jb 0x0028CF69
        c.eax = 0u;  // 0028CF67 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x14u);  // 0028CF69 mov ecx, [esi+0x14]
    c.eax = R32(c.ecx + c.eax * 8 + 0x4u);  // 0028CF6C mov eax, [ecx+eax*8+0x04]
    if (c.eax == 0) goto loc_0028CF9E;  // 0028CF72 jz 0x0028CF9E
    if ((uint32_t(R8(c.eax + 0x28u)) & 0x1u) == 0) goto loc_0028CF9E;  // 0028CF78 jz 0x0028CF9E
    SetLow8(c.ebx, (R32(c.eax + 0xCu) == 0x3u) ? 1u : 0u);  // 0028CF7E setz bl
    if ((c.ebx & 0xFF) != 0) {  // 0028CF83 jz 0x0028CF8D
        W8(c.ebp + 0xCu, uint8_t(0x0u));  // 0028CF85 mov byte ptr [ebp+0x0C], 0x00
        W8(c.ebp + 0xEu, uint8_t(0x1u));  // 0028CF89 mov byte ptr [ebp+0x0E], 0x01
    }
    Push(c, c.eax);  // 0028CF8D push eax
    CallAt(c, 0x00063630, 0x0028CF93);  // 0028CF8E call 0x00063630
    c.esp = c.esp + 0x4u;  // 0028CF93 add esp, 0x04
    if ((c.ebx & 0xFF) == 0) goto loc_0028CF9E;  // 0028CF98 jz 0x0028CF9E
    W8(c.ebp + 0xCu, uint8_t(0x1u));  // 0028CF9A mov byte ptr [ebp+0x0C], 0x01
loc_0028CF9E:
    ua = c.edi; ub = R32(c.esi + 0x10u);
    c.eax = c.edi;  // 0028CFA1 mov eax, edi
    if (ua >= ub) {  // 0028CFA3 jb 0x0028CFA7
        c.eax = 0u;  // 0028CFA5 xor eax, eax
    }
    c.edx = R32(c.esi + 0x14u);  // 0028CFA7 mov edx, [esi+0x14]
    W32(c.edx + c.eax * 8 + 0x4u, 0x0u);  // 0028CFAA mov dword ptr [edx+eax*8+0x04], 0x00
    c.eax = R32(c.esi + 0x10u);  // 0028CFB2 mov eax, [esi+0x10]
    c.edi = c.edi + 1u;  // 0028CFB5 inc edi
    if (c.edi < c.eax) goto loc_0028CF60;  // 0028CFB8 jb 0x0028CF60
    c.ebx = Pop(c);  // 0028CFBA pop ebx
    c.edi = Pop(c);  // 0028CFBB pop edi
    c.esi = Pop(c);  // 0028CFBC pop esi
    W8(c.ebp + 0xCu, uint8_t(0x0u));  // 0028CFBD mov byte ptr [ebp+0x0C], 0x00
    c.ebp = Pop(c);  // 0028CFC1 pop ebp
    return Ret(c, 0x4);  // 0028CFC2 ret 0x04
loc_0028CFC5:
    c.edi = Pop(c);  // 0028CFC5 pop edi
    c.esi = Pop(c);  // 0028CFC6 pop esi
    W8(c.ebp + 0xCu, uint8_t(0x0u));  // 0028CFC7 mov byte ptr [ebp+0x0C], 0x00
    c.ebp = Pop(c);  // 0028CFCB pop ebp
    return Ret(c, 0x4);  // 0028CFCC ret 0x04
loc_0028CFCF:
    c.esi = Pop(c);  // 0028CFCF pop esi
    W8(c.ebp + 0xCu, uint8_t(0x0u));  // 0028CFD0 mov byte ptr [ebp+0x0C], 0x00
    c.ebp = Pop(c);  // 0028CFD4 pop ebp
    return Ret(c, 0x4);  // 0028CFD5 ret 0x04
}

// StreamMem_HasSpace (0028D360)
// StreamMem_HasSpace: the free space of the memory (in edx, passed on) as StreamMem_CountFree (0x0028d150, stdcall)
// writes it into a 16-byte frame local, its +4 compared with the second stack word: the answer in al (0 when the
// size is above it), the rest of eax from the local's address. xmm0 holds the size (movss). The call goes at the
// game's own esp
void StreamMem_HasSpace(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0028D360 sub esp, 0x10
    c.eax = c.esp;  // 0028D363 lea eax, [esp]
    Push(c, c.eax);  // 0028D366 push eax
    CallAt(c, 0x0028D150, 0x0028D36C);  // 0028D367 call 0x0028D150
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0028D36C movss xmm0, dword ptr [esp+0x18]
    if (c.xmm[0].f[0] > F(c.eax + 0x4u)) {  // 0028D376 jbe 0x0028D380
        SetLow8(c.eax, 0u);  // 0028D378 xor al, al
        c.esp = c.esp + 0x10u;  // 0028D37A add esp, 0x10
        return Ret(c, 0x10);  // 0028D37D ret 0x10
    }
    SetLow8(c.eax, 0x1u);  // 0028D380 mov al, 0x01
    c.esp = c.esp + 0x10u;  // 0028D382 add esp, 0x10
    return Ret(c, 0x10);  // 0028D385 ret 0x10
}

// ZoneRecord_GetContext (0028D8B0)
// ZoneRecord_GetContext: the zone record's memory context (+0x78), looked up first (0x0028e550 on the manager at
// 0x0095f638, by the record's zone id +0x74) and kept there when it has none; eax, ecx and edx as the lookup leaves
// them when it runs
void ZoneRecord_GetContext(X86Context& c) {
    c.eax = R32(c.esi + 0x78u);  // 0028D8B0 mov eax, [esi+0x78]
    if (c.eax == 0) {  // 0028D8B5 jnz 0x0028D8C9
        c.eax = R32(c.esi + 0x74u);  // 0028D8B7 mov eax, [esi+0x74]
        c.ecx = R32(0x95F638u);  // 0028D8BA mov ecx, [0x0095F638]
        Push(c, c.eax);  // 0028D8C0 push eax
        CallAt(c, 0x0028E550, 0x0028D8C6);  // 0028D8C1 call 0x0028E550
        W32(c.esi + 0x78u, c.eax);  // 0028D8C6 mov [esi+0x78], eax
    }
    c.eax = R32(c.esi + 0x78u);  // 0028D8C9 mov eax, [esi+0x78]
    return Ret(c);  // 0028D8CC ret
}

// ZoneManagers_Destruct (0028EB90)
// ZoneManagers_Destruct: the zone managers' vtables put back to their bases one by one, the leftover clip set, anim,
// skeleton and clip managers made current, the mesh, mesh file and texture managers handed to ngl, then
// ResourceManager_Destruct (a tail call: eax the texture manager, ecx the managers, edx the mesh file manager)
void ZoneManagers_Destruct(X86Context& c) {
    W32(c.esi, 0x838300u);  // 0028EB90 mov dword ptr [esi], 0x838300
    c.eax = R32(c.esi + 0x50u);  // 0028EB96 mov eax, [esi+0x50]
    W32(c.esi + 0x4Cu, 0x838294u);  // 0028EB99 mov dword ptr [esi+0x4C], 0x838294
    c.ecx = R32(c.esi + 0x44u);  // 0028EBA0 mov ecx, [esi+0x44]
    W32(c.esi + 0x40u, 0x8381F0u);  // 0028EBA3 mov dword ptr [esi+0x40], 0x8381F0
    c.edx = R32(c.esi + 0x38u);  // 0028EBAA mov edx, [esi+0x38]
    W32(c.esi + 0x34u, 0x8380F4u);  // 0028EBAD mov dword ptr [esi+0x34], 0x8380F4
    W32(c.esi + 0x28u, 0x838160u);  // 0028EBB4 mov dword ptr [esi+0x28], 0x838160
    W32(0x90982Cu, c.ecx);  // 0028EBBB mov [0x0090982C], ecx
    c.ecx = R32(c.esi + 0x20u);  // 0028EBC1 mov ecx, [esi+0x20]
    W32(0x909838u, c.eax);  // 0028EBC4 mov [0x00909838], eax
    c.eax = R32(c.esi + 0x2Cu);  // 0028EBC9 mov eax, [esi+0x2C]
    Push(c, c.ecx);  // 0028EBCC push ecx
    W32(0x909828u, c.edx);  // 0028EBCD mov [0x00909828], edx
    W32(0x909830u, c.eax);  // 0028EBD3 mov [0x00909830], eax
    W32(c.esi + 0x1Cu, 0x8382B8u);  // 0028EBD8 mov dword ptr [esi+0x1C], 0x8382B8
    CallAt(c, 0x000673E0, 0x0028EBE4);  // 0028EBDF call 0x000673E0
    W32(c.esi + 0x1Cu, 0x838228u);  // 0028EBE4 mov dword ptr [esi+0x1C], 0x838228
    c.edx = R32(c.esi + 0x14u);  // 0028EBEB mov edx, [esi+0x14]
    Push(c, c.edx);  // 0028EBEE push edx
    W32(c.esi + 0x10u, 0x838184u);  // 0028EBEF mov dword ptr [esi+0x10], 0x838184
    CallAt(c, 0x000673C0, 0x0028EBFB);  // 0028EBF6 call 0x000673C0
    W32(c.esi + 0x10u, 0x838270u);  // 0028EBFB mov dword ptr [esi+0x10], 0x838270
    c.eax = R32(c.esi + 0x8u);  // 0028EC02 mov eax, [esi+0x08]
    Push(c, c.eax);  // 0028EC05 push eax
    W32(c.esi + 0x4u, 0x83813Cu);  // 0028EC06 mov dword ptr [esi+0x04], 0x83813C
    CallAt(c, 0x000633B0, 0x0028EC12);  // 0028EC0D call 0x000633B0
    c.esp = c.esp + 0xCu;  // 0028EC12 add esp, 0x0C
    W32(c.esi + 0x4u, 0x8381CCu);  // 0028EC15 mov dword ptr [esi+0x04], 0x8381CC
    c.ecx = c.esi;  // 0028EC1C mov ecx, esi
    return Jump(c, 0x0028D7D0);  // 0028EC1E jmp 0x0028D7D0
}

// StreamMem_Free (0028EF40)
// StreamMem_Free: each of the stream memory's slots checked (a debug break for a slot not in use, or one in use and
// marked in the second map), then its table freed. eax the slot count read last (Z_Free's when it ran), ecx the last
// slot's word index
void StreamMem_Free(X86Context& c) {
    Push(c, c.esi);  // 0028EF40 push esi
    Push(c, c.edi);  // 0028EF41 push edi
    c.edi = c.eax;  // 0028EF42 mov edi, eax
    c.eax = R32(c.edi + 0x10u);  // 0028EF44 mov eax, [edi+0x10]
    c.esi = 0u;  // 0028EF47 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_0028EF79;  // 0028EF4B jbe 0x0028EF79
    // 0028EF4D lea ecx, [ecx] (filler)
loc_0028EF50:
    c.ecx = c.esi;  // 0028EF50 mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 0028EF52 and ecx, 0x1F
    c.eax = 0x1u;  // 0028EF55 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0028EF5A shl eax, cl
    c.ecx = c.esi;  // 0028EF5C mov ecx, esi
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028EF5E sar ecx, 0x05
    if ((R32(c.edi + c.ecx * 4) & c.eax) != 0) {  // 0028EF64 jz 0x0028EF6C
        if ((R32(c.edi + c.ecx * 4 + 0x8u) & c.eax) == 0) goto loc_0028EF71;  // 0028EF6A jz 0x0028EF71
    }
    CallAt(c, 0x00042460, 0x0028EF71);  // 0028EF6C call 0x00042460
loc_0028EF71:
    c.eax = R32(c.edi + 0x10u);  // 0028EF71 mov eax, [edi+0x10]
    c.esi = c.esi + 1u;  // 0028EF74 inc esi
    if (c.esi < c.eax) goto loc_0028EF50;  // 0028EF77 jb 0x0028EF50
loc_0028EF79:
    c.edi = R32(c.edi + 0x18u);  // 0028EF79 mov edi, [edi+0x18]
    if (c.edi != 0) {  // 0028EF7E jz 0x0028EF89
        Push(c, c.edi);  // 0028EF80 push edi
        CallAt(c, 0x000428D0, 0x0028EF86);  // 0028EF81 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0028EF86 add esp, 0x04
    }
    c.edi = Pop(c);  // 0028EF89 pop edi
    c.esi = Pop(c);  // 0028EF8A pop esi
    return Ret(c);  // 0028EF8B ret
}

// Stream_FindInSearchZones (00290350)
// Stream_FindMeshFile and Stream_FindMapA8: an asset found by name (ebx: the name's hash +0, its text +4) in the zones
// to search: none while the kind's busy flag is set; the zones listed from the active memory contexts (0x0028ff70, when
// there are any at 0x0095f638) or from the pak's search zones (0x0028fb10 of pak), into the frame's list (its count,
// then up to 0x20 zone ids); then each listed zone's record (zones +0x5c + 4 * id) asked through the kind's finder
// (ecx the hash, eax the text, edi the record). Returns the found entry's first word, or 0; ecx and edx as the game
// leaves them
void Stream_FindInSearchZones(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F636u)));  // 00290350 mov al, byte ptr [0x0095F636]
    c.esp = c.esp - 0x84u;  // 00290355 sub esp, 0x84
    if ((c.eax & 0xFF) != 0) {  // 0029035D jz 0x0029036A
        c.eax = 0u;  // 0029035F xor eax, eax
        c.esp = c.esp + 0x84u;  // 00290361 add esp, 0x84
        return Ret(c, 0x10);  // 00290367 ret 0x10
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x90u)));  // 0029036A mov al, byte ptr [esp+0x90]
    Push(c, c.ebp);  // 00290371 push ebp
    c.ebp = 0u;  // 00290372 xor ebp, ebp
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 00290376 push esi
    W32(c.esp + 0x8u, c.ebp);  // 00290377 mov [esp+0x08], ebp
    if (ua != 0) {  // 0029037B jz 0x00290392
        c.eax = R32(0x95F638u);  // 0029037D mov eax, [0x0095F638]
        if (c.eax == 0) goto loc_002903A6;  // 00290384 jz 0x002903A6
        c.ecx = c.esp + 0x8u;  // 00290386 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0029038A push ecx
        CallAt(c, 0x0028FF70, 0x00290390);  // 0029038B call 0x0028FF70
        goto loc_002903A2;  // 00290390 jmp 0x002903A2
    }
    c.edx = R32(c.esp + 0x94u);  // 00290392 mov edx, [esp+0x94]
    c.esi = c.esp + 0x8u;  // 00290399 lea esi, [esp+0x08]
    CallAt(c, 0x0028FB10, 0x002903A2);  // 0029039D call 0x0028FB10
loc_002903A2:
    c.ebp = R32(c.esp + 0x8u);  // 002903A2 mov ebp, [esp+0x08]
loc_002903A6:
    c.esi = 0u;  // 002903A6 xor esi, esi
    ua = c.ebp;
    Push(c, c.edi);  // 002903AA push edi
    if (int32_t(ua) <= 0) goto loc_002903DB;  // 002903AB jle 0x002903DB
    // 002903AD lea ecx, [ecx] (filler)
loc_002903B0:
    c.eax = R32(c.esp + c.esi * 4 + 0x10u);  // 002903B0 mov eax, [esp+esi*4+0x10]
    if (c.eax == 0xFFFFFFFFu) goto loc_002903D6;  // 002903B7 jz 0x002903D6
    c.edx = R32(c.esp + 0x94u);  // 002903B9 mov edx, [esp+0x94]
    c.edi = R32(c.edx + c.eax * 4 + 0x5Cu);  // 002903C0 mov edi, [edx+eax*4+0x5C]
    if (c.edi == 0) goto loc_002903D6;  // 002903C6 jz 0x002903D6
    c.ecx = R32(c.ebx);  // 002903C8 mov ecx, [ebx]
    c.eax = c.ebx + 0x4u;  // 002903CA lea eax, [ebx+0x04]
    CallAt(c, 0x000250B0, 0x002903D2);  // 002903CD call 0x000250B0
    if (c.eax != 0) goto loc_002903E9;  // 002903D4 jnz 0x002903E9
loc_002903D6:
    c.esi = c.esi + 1u;  // 002903D6 inc esi
    if (int32_t(c.esi) < int32_t(c.ebp)) goto loc_002903B0;  // 002903D9 jl 0x002903B0
loc_002903DB:
    c.edi = Pop(c);  // 002903DB pop edi
    c.esi = Pop(c);  // 002903DC pop esi
    c.eax = 0u;  // 002903DD xor eax, eax
    c.ebp = Pop(c);  // 002903DF pop ebp
    c.esp = c.esp + 0x84u;  // 002903E0 add esp, 0x84
    return Ret(c, 0x10);  // 002903E6 ret 0x10
loc_002903E9:
    c.eax = R32(c.eax);  // 002903E9 mov eax, [eax]
    c.edi = Pop(c);  // 002903EB pop edi
    c.esi = Pop(c);  // 002903EC pop esi
    c.ebp = Pop(c);  // 002903ED pop ebp
    c.esp = c.esp + 0x84u;  // 002903EE add esp, 0x84
    return Ret(c, 0x10);  // 002903F4 ret 0x10
}

// Stream_ForEachAssetWithPrefix (00024820)
// Stream_ForEachAssetWithPrefix: the zones to search from a zone (edx) listed, and for each asset of each listed zone
// (the zone table's entry +4 by id; assets +0x14, count +0x10) whose name starts with the prefix (its length on the
// stack), the callback called with the name past the prefix and its separator, and the asset. *out set to 0 and
// returned. The game pops its 6 arguments.
void Stream_ForEachAssetWithPrefix(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x88u;  // 00024820 sub esp, 0x88
    Push(c, c.esi);  // 00024826 push esi
    c.esi = c.esp + 0x8u;  // 00024827 lea esi, [esp+0x08]
    W32(c.esp + 0x8u, 0x0u);  // 0002482B mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x0028FB10, 0x00024838);  // 00024833 call 0x0028FB10
    c.eax = R32(c.esp + 0x8u);  // 00024838 mov eax, [esp+0x08]
    c.ecx = 0u;  // 0002483C xor ecx, ecx
    ua = c.eax;
    W32(c.esp + 0x4u, c.ecx);  // 00024840 mov [esp+0x04], ecx
    if (int32_t(ua) == 0) goto loc_000248CA;  // 00024844 jbe 0x000248CA
    Push(c, c.ebx);  // 0002484A push ebx
    Push(c, c.ebp);  // 0002484B push ebp
    c.ebp = R32(c.esp + 0xA4u);  // 0002484C mov ebp, [esp+0xA4]
    Push(c, c.edi);  // 00024853 push edi
loc_00024854:
    c.eax = R32(c.esp + c.ecx * 4 + 0x18u);  // 00024854 mov eax, [esp+ecx*4+0x18]
    if (c.eax == 0xFFFFFFFFu) goto loc_000248BA;  // 0002485B jz 0x000248BA
    c.edx = R32(c.esp + 0x9Cu);  // 0002485D mov edx, [esp+0x9C]
    c.edi = R32(c.edx + c.eax * 4 + 0x4u);  // 00024864 mov edi, [edx+eax*4+0x04]
    if (c.edi == 0) goto loc_000248BA;  // 0002486A jz 0x000248BA
    c.eax = R32(c.edi + 0x10u);  // 0002486C mov eax, [edi+0x10]
    c.ebx = 0u;  // 0002486F xor ebx, ebx
    if (int32_t(c.eax) == 0) goto loc_000248BA;  // 00024873 jbe 0x000248BA
loc_00024875:
    ua = c.ebx; ub = R32(c.edi + 0x10u);
    c.eax = c.ebx;  // 00024878 mov eax, ebx
    if (ua >= ub) {  // 0002487A jb 0x0002487E
        c.eax = 0u;  // 0002487C xor eax, eax
    }
    c.ecx = R32(c.edi + 0x14u);  // 0002487E mov ecx, [edi+0x14]
    c.esi = R32(c.ecx + c.eax * 4);  // 00024881 mov esi, [ecx+eax*4]
    c.edx = R32(c.esp + 0xA4u);  // 00024884 mov edx, [esp+0xA4]
    c.eax = R32(c.esi);  // 0002488B mov eax, [esi]
    Push(c, c.ebp);  // 0002488D push ebp
    Push(c, c.edx);  // 0002488E push edx
    Push(c, c.eax);  // 0002488F push eax
    CallAt(c, 0x001EEAF0, 0x00024895);  // 00024890 call 0x001EEAF0
    c.esp = c.esp + 0xCu;  // 00024895 add esp, 0x0C
    if (c.eax == 0) {  // 0002489A jnz 0x000248AE
        c.eax = R32(c.esi);  // 0002489C mov eax, [esi]
        c.ecx = c.eax + c.ebp * 1 + 0x1u;  // 0002489E lea ecx, [eax+ebp*1+0x01]
        Push(c, c.esi);  // 000248A2 push esi
        Push(c, c.ecx);  // 000248A3 push ecx
        CallAt(c, R32(c.esp + 0xB4u), 0x000248AB);  // 000248A4 call [esp+0xB4]
        c.esp = c.esp + 0x8u;  // 000248AB add esp, 0x08
    }
    c.eax = R32(c.edi + 0x10u);  // 000248AE mov eax, [edi+0x10]
    c.ebx = c.ebx + 1u;  // 000248B1 inc ebx
    if (c.ebx < c.eax) goto loc_00024875;  // 000248B4 jb 0x00024875
    c.ecx = R32(c.esp + 0x10u);  // 000248B6 mov ecx, [esp+0x10]
loc_000248BA:
    c.eax = R32(c.esp + 0x14u);  // 000248BA mov eax, [esp+0x14]
    c.ecx = c.ecx + 1u;  // 000248BE inc ecx
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 000248C1 mov [esp+0x10], ecx
    if (ua < ub) goto loc_00024854;  // 000248C5 jb 0x00024854
    c.edi = Pop(c);  // 000248C7 pop edi
    c.ebp = Pop(c);  // 000248C8 pop ebp
    c.ebx = Pop(c);  // 000248C9 pop ebx
loc_000248CA:
    c.eax = R32(c.esp + 0x94u);  // 000248CA mov eax, [esp+0x94]
    W32(c.eax, 0x0u);  // 000248D1 mov dword ptr [eax], 0x00
    c.esi = Pop(c);  // 000248D7 pop esi
    c.esp = c.esp + 0x88u;  // 000248D8 add esp, 0x88
    return Ret(c, 0x18);  // 000248DE ret 0x18
}

// Stream_UnrelocateZone (00024B90)
// Stream_UnrelocateZone: a zone's records (count +0xc, 0x18 bytes from +8) turned back into offsets from the zone:
// each record's entries (count the word +0xe, 0x14 bytes from +0x14; their second pointer kept 0 when 0) and its two
// pointers +0x10 and +0x14, then the records' own pointer. eax and ecx the count of records
void Stream_UnrelocateZone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00024B90 push ecx
    c.eax = R32(c.esi + 0xCu);  // 00024B91 mov eax, [esi+0x0C]
    Push(c, c.ebp);  // 00024B94 push ebp
    c.ebp = 0u;  // 00024B95 xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x4u, c.ebp);  // 00024B99 mov [esp+0x04], ebp
    if (ua <= ub) goto loc_00024BFD;  // 00024B9D jbe 0x00024BFD
    Push(c, c.ebx);  // 00024B9F push ebx
    Push(c, c.edi);  // 00024BA0 push edi
loc_00024BA1:
    c.ecx = R32(c.esi + 0x8u);  // 00024BA1 mov ecx, [esi+0x08]
    c.ecx = c.ecx + c.ebp;  // 00024BA4 add ecx, ebp
    c.ebx = 0u;  // 00024BA6 xor ebx, ebx
    if (uint32_t(R16(c.ecx + 0xEu)) <= (c.ebx & 0xFFFF)) goto loc_00024BD8;  // 00024BAC jbe 0x00024BD8
    c.edi = 0u;  // 00024BAE xor edi, edi
loc_00024BB0:
    c.eax = R32(c.ecx + 0x14u);  // 00024BB0 mov eax, [ecx+0x14]
    c.edx = R32(c.eax + c.edi * 1);  // 00024BB3 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00024BB6 add eax, edi
    c.edx = c.edx - c.esi;  // 00024BB8 sub edx, esi
    W32(c.eax, c.edx);  // 00024BBA mov [eax], edx
    c.edx = R32(c.eax + 0x4u);  // 00024BBC mov edx, [eax+0x04]
    if (c.edx != 0) {  // 00024BC1 jz 0x00024BC7
        c.edx = c.edx - c.esi;  // 00024BC3 sub edx, esi
        goto loc_00024BC9;  // 00024BC5 jmp 0x00024BC9
    }
    c.edx = 0u;  // 00024BC7 xor edx, edx
loc_00024BC9:
    W32(c.eax + 0x4u, c.edx);  // 00024BC9 mov [eax+0x04], edx
    c.eax = uint32_t(R16(c.ecx + 0xEu));  // 00024BCC movzx eax, word ptr [ecx+0x0E]
    c.ebx = c.ebx + 1u;  // 00024BD0 inc ebx
    c.edi = c.edi + 0x14u;  // 00024BD1 add edi, 0x14
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00024BB0;  // 00024BD6 jl 0x00024BB0
loc_00024BD8:
    c.eax = R32(c.ecx + 0x10u);  // 00024BD8 mov eax, [ecx+0x10]
    c.ebx = R32(c.ecx + 0x14u);  // 00024BDB mov ebx, [ecx+0x14]
    c.eax = c.eax - c.esi;  // 00024BDE sub eax, esi
    W32(c.ecx + 0x10u, c.eax);  // 00024BE0 mov [ecx+0x10], eax
    c.eax = R32(c.esp + 0xCu);  // 00024BE3 mov eax, [esp+0x0C]
    c.ebx = c.ebx - c.esi;  // 00024BE7 sub ebx, esi
    W32(c.ecx + 0x14u, c.ebx);  // 00024BE9 mov [ecx+0x14], ebx
    c.ecx = R32(c.esi + 0xCu);  // 00024BEC mov ecx, [esi+0x0C]
    c.eax = c.eax + 1u;  // 00024BEF inc eax
    c.ebp = c.ebp + 0x18u;  // 00024BF0 add ebp, 0x18
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0xCu, c.eax);  // 00024BF5 mov [esp+0x0C], eax
    if (ua < ub) goto loc_00024BA1;  // 00024BF9 jb 0x00024BA1
    c.edi = Pop(c);  // 00024BFB pop edi
    c.ebx = Pop(c);  // 00024BFC pop ebx
loc_00024BFD:
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) - c.esi);  // 00024BFD sub [esi+0x08], esi
    c.ebp = Pop(c);  // 00024C00 pop ebp
    c.ecx = Pop(c);  // 00024C01 pop ecx
    return Ret(c);  // 00024C02 ret
}

// Stream_RelocateZone (00024C10)
// Stream_RelocateZone: a zone's records (count +0xc, 0x18 bytes from +8, made an address first) turned from offsets
// into addresses: each record's two pointers +0x10 and +0x14; with flag set the entry list +0x14 is cleared instead,
// else each of its entries (count the word +0xe, 0x14 bytes) gets its pointer and its second pointer (kept 0 when 0)
// relocated. eax and ecx the count of records
void Stream_RelocateZone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00024C10 sub esp, 0x08
    c.ecx = R32(c.edx + 0x8u);  // 00024C13 mov ecx, [edx+0x08]
    c.eax = R32(c.edx + 0xCu);  // 00024C16 mov eax, [edx+0x0C]
    Push(c, c.ebx);  // 00024C19 push ebx
    c.ebx = 0u;  // 00024C1A xor ebx, ebx
    c.ecx = c.ecx + c.edx;  // 00024C1C add ecx, edx
    ua = c.eax; ub = c.ebx;
    W32(c.edx + 0x8u, c.ecx);  // 00024C20 mov [edx+0x08], ecx
    W32(c.esp + 0x8u, c.ebx);  // 00024C23 mov [esp+0x08], ebx
    if (ua <= ub) goto loc_00024CA8;  // 00024C27 jbe 0x00024CA8
    Push(c, c.ebp);  // 00024C29 push ebp
    Push(c, c.esi);  // 00024C2A push esi
    W32(c.esp + 0xCu, c.ebx);  // 00024C2B mov [esp+0x0C], ebx
    Push(c, c.edi);  // 00024C2F push edi
loc_00024C30:
    c.ecx = R32(c.edx + 0x8u);  // 00024C30 mov ecx, [edx+0x08]
    c.ebp = R32(c.esp + 0x10u);  // 00024C33 mov ebp, [esp+0x10]
    c.edi = R32(c.ecx + c.ebp * 1 + 0x10u);  // 00024C37 mov edi, [ecx+ebp*1+0x10]
    c.esi = R32(c.ecx + c.ebp * 1 + 0x14u);  // 00024C3B mov esi, [ecx+ebp*1+0x14]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 00024C3F mov al, byte ptr [esp+0x1C]
    c.ecx = c.ecx + c.ebp;  // 00024C43 add ecx, ebp
    c.edi = c.edi + c.edx;  // 00024C45 add edi, edx
    c.esi = c.esi + c.edx;  // 00024C47 add esi, edx
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    W32(c.ecx + 0x10u, c.edi);  // 00024C4B mov [ecx+0x10], edi
    W32(c.ecx + 0x14u, c.esi);  // 00024C4E mov [ecx+0x14], esi
    if (ua != ub) {  // 00024C51 jz 0x00024C58
        W32(c.ecx + 0x14u, c.ebx);  // 00024C53 mov [ecx+0x14], ebx
        goto loc_00024C8A;  // 00024C56 jmp 0x00024C8A
    }
    c.ebp = 0u;  // 00024C58 xor ebp, ebp
    if (uint32_t(R16(c.ecx + 0xEu)) <= (c.ebx & 0xFFFF)) goto loc_00024C8A;  // 00024C5E jbe 0x00024C8A
    c.edi = 0u;  // 00024C60 xor edi, edi
loc_00024C62:
    c.eax = R32(c.ecx + 0x14u);  // 00024C62 mov eax, [ecx+0x14]
    c.esi = R32(c.eax + c.edi * 1);  // 00024C65 mov esi, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00024C68 add eax, edi
    c.esi = c.esi + c.edx;  // 00024C6A add esi, edx
    W32(c.eax, c.esi);  // 00024C6C mov [eax], esi
    c.esi = R32(c.eax + 0x4u);  // 00024C6E mov esi, [eax+0x04]
    if (c.esi != c.ebx) {  // 00024C73 jz 0x00024C79
        c.esi = c.esi + c.edx;  // 00024C75 add esi, edx
        goto loc_00024C7B;  // 00024C77 jmp 0x00024C7B
    }
    c.esi = 0u;  // 00024C79 xor esi, esi
loc_00024C7B:
    W32(c.eax + 0x4u, c.esi);  // 00024C7B mov [eax+0x04], esi
    c.eax = uint32_t(R16(c.ecx + 0xEu));  // 00024C7E movzx eax, word ptr [ecx+0x0E]
    c.ebp = c.ebp + 1u;  // 00024C82 inc ebp
    c.edi = c.edi + 0x14u;  // 00024C83 add edi, 0x14
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_00024C62;  // 00024C88 jl 0x00024C62
loc_00024C8A:
    c.eax = R32(c.esp + 0x14u);  // 00024C8A mov eax, [esp+0x14]
    c.esi = R32(c.esp + 0x10u);  // 00024C8E mov esi, [esp+0x10]
    c.ecx = R32(c.edx + 0xCu);  // 00024C92 mov ecx, [edx+0x0C]
    c.eax = c.eax + 1u;  // 00024C95 inc eax
    c.esi = c.esi + 0x18u;  // 00024C96 add esi, 0x18
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 00024C9B mov [esp+0x14], eax
    W32(c.esp + 0x10u, c.esi);  // 00024C9F mov [esp+0x10], esi
    if (ua < ub) goto loc_00024C30;  // 00024CA3 jb 0x00024C30
    c.edi = Pop(c);  // 00024CA5 pop edi
    c.esi = Pop(c);  // 00024CA6 pop esi
    c.ebp = Pop(c);  // 00024CA7 pop ebp
loc_00024CA8:
    c.ebx = Pop(c);  // 00024CA8 pop ebx
    c.esp = c.esp + 0x8u;  // 00024CA9 add esp, 0x08
    return Ret(c, 0x4);  // 00024CAC ret 0x04
}

// Stream_PickVolumePoint (00024DA0)
// Stream_PickVolumePoint: of the volumes in the list (count +0x24, their addresses +0x28) the nearest point to p of
// the last volume whose box holds p, else 0. The game keeps the answer in its own argument slot (slot). ecx, edx and
// the xmm registers as its calls leave them
void Stream_PickVolumePoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00024DA0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00024DA1 mov ebp, [esp+0x08]
    c.ecx = R32(c.ebp + 0x24u);  // 00024DA5 mov ecx, [ebp+0x24]
    Push(c, c.edi);  // 00024DA8 push edi
    c.eax = 0u;  // 00024DA9 xor eax, eax
    c.edi = 0u;  // 00024DAB xor edi, edi
    ua = c.ecx;
    W32(c.esp + 0xCu, c.eax);  // 00024DAF mov [esp+0x0C], eax
    if (int32_t(ua) == 0) goto loc_00024DEA;  // 00024DB3 jbe 0x00024DEA
    Push(c, c.esi);  // 00024DB5 push esi
loc_00024DB6:
    ua = c.edi; ub = R32(c.ebp + 0x24u);
    c.eax = c.edi;  // 00024DB9 mov eax, edi
    if (ua >= ub) {  // 00024DBB jb 0x00024DBF
        c.eax = 0u;  // 00024DBD xor eax, eax
    }
    c.ecx = R32(c.ebp + 0x28u);  // 00024DBF mov ecx, [ebp+0x28]
    c.esi = R32(c.ecx + c.eax * 4);  // 00024DC2 mov esi, [ecx+eax*4]
    c.eax = c.ebx;  // 00024DC5 mov eax, ebx
    c.ecx = c.esi;  // 00024DC7 mov ecx, esi
    CallAt(c, 0x00024CB0, 0x00024DCE);  // 00024DC9 call 0x00024CB0
    if ((c.eax & 0xFF) != 0) {  // 00024DD0 jz 0x00024DDD
        c.edx = c.ebx;  // 00024DD2 mov edx, ebx
        CallAt(c, 0x00024D30, 0x00024DD9);  // 00024DD4 call 0x00024D30
        W32(c.esp + 0x10u, c.eax);  // 00024DD9 mov [esp+0x10], eax
    }
    c.eax = R32(c.ebp + 0x24u);  // 00024DDD mov eax, [ebp+0x24]
    c.edi = c.edi + 1u;  // 00024DE0 inc edi
    if (c.edi < c.eax) goto loc_00024DB6;  // 00024DE3 jb 0x00024DB6
    c.eax = R32(c.esp + 0x10u);  // 00024DE5 mov eax, [esp+0x10]
    c.esi = Pop(c);  // 00024DE9 pop esi
loc_00024DEA:
    c.edi = Pop(c);  // 00024DEA pop edi
    c.ebp = Pop(c);  // 00024DEB pop ebp
    return Ret(c, 0x4);  // 00024DEC ret 0x04
}

// Stream_EmptyUnused_28C230 (0028C230): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Stream_EmptyUnused_28C230(X86Context& c) {
    return Ret(c);  // 0028C230 ret
}

// Stream_SeekNextItem (0028C240)
// Stream_SeekNextItem: the request's place in its file (+0xd8) set to the next item's offset (the item +0xd4 of the
// file's entry +0x80 in the 24-byte entries of +0x7c's +8: the item's 20-byte record and its section's 28-byte base),
// or the request marked done (+0xe0 3, +0xd8 0) past its last item. eax and edx as the game leaves them
void Stream_SeekNextItem(X86Context& c) {
    c.eax = R32(c.ecx + 0x80u);  // 0028C240 mov eax, [ecx+0x80]
    c.edx = R32(c.ecx + 0xD4u);  // 0028C246 mov edx, [ecx+0xD4]
    Push(c, c.esi);  // 0028C24C push esi
    c.esi = R32(c.ecx + 0x7Cu);  // 0028C24D mov esi, [ecx+0x7C]
    Push(c, c.edi);  // 0028C250 push edi
    c.edi = R32(c.esi + 0x8u);  // 0028C251 mov edi, [esi+0x08]
    c.eax = c.eax + c.eax * 2;  // 0028C254 lea eax, [eax+eax*2]
    c.eax = c.eax << 3u;  // 0028C257 shl eax, 0x03
    c.edi = uint32_t(R16(c.edi + c.eax * 1 + 0xEu));  // 0028C25A movzx edi, word ptr [edi+eax*1+0x0E]
    if (c.edx == c.edi) {  // 0028C261 jnz 0x0028C27A
        c.edi = Pop(c);  // 0028C263 pop edi
        W32(c.ecx + 0xE0u, 0x3u);  // 0028C264 mov dword ptr [ecx+0xE0], 0x03
        W32(c.ecx + 0xD8u, 0x0u);  // 0028C26E mov dword ptr [ecx+0xD8], 0x00
        c.esi = Pop(c);  // 0028C278 pop esi
        return Ret(c);  // 0028C279 ret
    }
    c.esi = R32(c.esi + 0x8u);  // 0028C27A mov esi, [esi+0x08]
    c.eax = c.eax + c.esi;  // 0028C27D add eax, esi
    c.esi = R32(c.eax + 0x14u);  // 0028C27F mov esi, [eax+0x14]
    c.eax = R32(c.eax + 0x10u);  // 0028C282 mov eax, [eax+0x10]
    c.edx = c.edx + c.edx * 4;  // 0028C285 lea edx, [edx+edx*4]
    c.edx = c.esi + c.edx * 4;  // 0028C288 lea edx, [esi+edx*4]
    c.esi = R32(c.edx + 0xCu);  // 0028C28B mov esi, [edx+0x0C]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x1Cu));  // 0028C28E imul esi, esi, 0x1C
    c.eax = R32(c.esi + c.eax * 1 + 0x14u);  // 0028C291 mov eax, [esi+eax*1+0x14]
    c.eax = c.eax + R32(c.edx + 0x10u);  // 0028C295 add eax, [edx+0x10]
    c.edi = Pop(c);  // 0028C298 pop edi
    W32(c.ecx + 0xD8u, c.eax);  // 0028C299 mov [ecx+0xD8], eax
    c.esi = Pop(c);  // 0028C29F pop esi
    return Ret(c);  // 0028C2A0 ret
}

// Stream_IsState2 (0028C2B0): +0xE0 equal to 2, in al (in: EAX)
void Stream_IsState2(X86Context& c) {
    SetLow8(c.eax, (R32(c.eax + 0xE0u) == 0x2u) ? 1u : 0u);  // 0028C2B7 setz al
    return Ret(c);  // 0028C2BA ret
}

// StreamRequest_GetProgress (0028C2D0): a request's progress on the x87 stack: its done count (+0xD4) over the
// file's size when loading (+0xDC 1, +0xE0 2), 0 while waiting, 1 otherwise (in: EAX)
void StreamRequest_GetProgress(X86Context& c) {
    Push(c, c.ecx);  // 0028C2D0 push ecx
    if (R32(c.eax + 0xDCu) == 0x1u) {  // 0028C2D8 jnz 0x0028C31D
        if (R32(c.eax + 0xE0u) == 0x2u) {  // 0028C2E1 jnz 0x0028C315
            c.ecx = R32(c.eax + 0xD4u);  // 0028C2E3 mov ecx, [eax+0xD4]
            { uint32_t ea = (uint32_t)(c.eax + 0xD4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0028C2E9 fild [eax+0xD4]
            if (int32_t(c.ecx) < 0) {  // 0028C2F1 jnl 0x0028C2F9
                { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028C2F3 fadd [0x0083EB2C]
            }
            c.ecx = R32(c.eax + 0x80u);  // 0028C2F9 mov ecx, [eax+0x80]
            c.eax = R32(c.eax + 0x7Cu);  // 0028C2FF mov eax, [eax+0x7C]
            c.edx = c.ecx + c.ecx * 2;  // 0028C302 lea edx, [ecx+ecx*2]
            c.ecx = R32(c.eax + 0x8u);  // 0028C305 mov ecx, [eax+0x08]
            c.edx = uint32_t(R16(c.ecx + c.edx * 8 + 0xEu));  // 0028C308 movzx edx, word ptr [ecx+edx*8+0x0E]
            W32(c.esp, c.edx);  // 0028C30D mov [esp], edx
            { uint32_t ea = (uint32_t)(c.esp); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s)); }  // 0028C310 fidiv [esp]
            c.ecx = Pop(c);  // 0028C313 pop ecx
            return Ret(c);  // 0028C314 ret
        }
        x87_push(c, double(F(0x83EAFCu)));  // 0028C315 fld [0x0083EAFC]
        c.ecx = Pop(c);  // 0028C31B pop ecx
        return Ret(c);  // 0028C31C ret
    }
    x87_push(c, double(F(0x83EB20u)));  // 0028C31D fld [0x0083EB20]
    c.ecx = Pop(c);  // 0028C323 pop ecx
    return Ret(c);  // 0028C324 ret
}

// RoundToFloat (0028C360): xmm0 plus 0.5 truncated, back as a float (in: XMM0)
void RoundToFloat(X86Context& c) {
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 0028C360 addss xmm0, [0x0083EB24]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0028C368 cvttss2si eax, xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0028C36C cvtsi2ss xmm0, eax
    return Ret(c);  // 0028C370 ret
}

// Stream_GetZoneEntry (0028C3E0): the +0x2C of entry ecx (0 when out of range) in the current zone (+0x1CC) table
// (in: EAX, ECX)
void Stream_GetZoneEntry(X86Context& c) {
    c.edx = R32(c.eax + 0x1CCu);  // 0028C3E0 mov edx, [eax+0x1CC]
    c.eax = R32(c.eax + c.edx * 4 + 0x4u);  // 0028C3E6 mov eax, [eax+edx*4+0x04]
    c.edx = R32(c.eax + 0x1Cu);  // 0028C3EA mov edx, [eax+0x1C]
    c.eax = c.eax + 0x1Cu;  // 0028C3ED add eax, 0x1C
    if (c.ecx >= c.edx) {  // 0028C3F2 jb 0x0028C3F6
        c.ecx = 0u;  // 0028C3F4 xor ecx, ecx
    }
    c.eax = R32(c.eax + 0x4u);  // 0028C3F6 mov eax, [eax+0x04]
    c.ecx = R32(c.eax + c.ecx * 4);  // 0028C3F9 mov ecx, [eax+ecx*4]
    c.eax = R32(c.ecx + 0x2Cu);  // 0028C3FC mov eax, [ecx+0x2C]
    return Ret(c);  // 0028C3FF ret
}

// Stream_GetZoneEntryField24 (0028C400): the +0x24 of the +0x2C of entry ecx in the current zone table (in: EAX,
// ECX)
void Stream_GetZoneEntryField24(X86Context& c) {
    c.edx = R32(c.eax + 0x1CCu);  // 0028C400 mov edx, [eax+0x1CC]
    c.eax = R32(c.eax + c.edx * 4 + 0x4u);  // 0028C406 mov eax, [eax+edx*4+0x04]
    c.edx = R32(c.eax + 0x1Cu);  // 0028C40A mov edx, [eax+0x1C]
    c.eax = c.eax + 0x1Cu;  // 0028C40D add eax, 0x1C
    if (c.ecx >= c.edx) {  // 0028C412 jb 0x0028C416
        c.ecx = 0u;  // 0028C414 xor ecx, ecx
    }
    c.eax = R32(c.eax + 0x4u);  // 0028C416 mov eax, [eax+0x04]
    c.ecx = R32(c.eax + c.ecx * 4);  // 0028C419 mov ecx, [eax+ecx*4]
    c.edx = R32(c.ecx + 0x2Cu);  // 0028C41C mov edx, [ecx+0x2C]
    c.eax = R32(c.edx + 0x24u);  // 0028C41F mov eax, [edx+0x24]
    return Ret(c);  // 0028C422 ret
}

// Stream_SetLoadPercent (0028C430): with more than one client (0x934248) bit 0 of the stream's +0x190 set and its
// +0x194 read from a cvar string (0x1EF056); else that bit cleared
void Stream_SetLoadPercent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x934248u);  // 0028C430 mov ecx, [0x00934248]
    ua = c.ecx; ub = 0x1u;
    c.eax = R32(0x95F640u);  // 0028C439 mov eax, [0x0095F640]
    if (int32_t(ua) > int32_t(ub)) {  // 0028C43E jle 0x0028C473
        Push(c, c.esi);  // 0028C440 push esi
        c.esi = R32(c.eax + 0x190u);  // 0028C441 mov esi, [eax+0x190]
        c.esi = c.esi | 0x1u;  // 0028C447 or esi, 0x01
        ua = c.ecx; ub = 0x1u;
        W32(c.eax + 0x190u, c.esi);  // 0028C44D mov [eax+0x190], esi
        c.ecx = 0x82DFEBu;  // 0028C453 mov ecx, 0x82DFEB
        if (ua > ub) {  // 0028C458 jbe 0x0028C460
            c.ecx = R32(0x92DF94u);  // 0028C45A mov ecx, [0x0092DF94]
        }
        Push(c, c.ecx);  // 0028C460 push ecx
        c.esi = c.eax;  // 0028C461 mov esi, eax
        CallAt(c, 0x001EF056, 0x0028C468);  // 0028C463 call 0x001EF056
        FstpF(c, c.esi + 0x194u);  // 0028C468 fstp [esi+0x194]
        c.esp = c.esp + 0x4u;  // 0028C46E add esp, 0x04
        c.esi = Pop(c);  // 0028C471 pop esi
        return Ret(c);  // 0028C472 ret
    }
    c.ecx = R32(c.eax + 0x190u);  // 0028C473 mov ecx, [eax+0x190]
    c.edx = R32(c.eax + 0x190u);  // 0028C479 mov edx, [eax+0x190]
    c.ecx = ~c.ecx;  // 0028C47F not ecx
    c.ecx = c.ecx ^ c.edx;  // 0028C481 xor ecx, edx
    c.ecx = c.ecx & 0x1u;  // 0028C483 and ecx, 0x01
    c.edx = c.edx ^ c.ecx;  // 0028C486 xor edx, ecx
    W32(c.eax + 0x190u, c.edx);  // 0028C488 mov [eax+0x190], edx
    return Ret(c);  // 0028C48E ret
}

// MemContext_Pop (0028C690)
// MemContext_Pop: the top of the context's stack (count +0x374, entries +0x378) returned; then entries popped down to
// and with the -1 mark below them (the index clamped at 0). ecx the count left, as the game leaves it
void MemContext_Pop(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edx + 0x374u);  // 0028C690 mov eax, [edx+0x374]
    c.eax = c.eax - 1u;  // 0028C696 dec eax
    c.ecx = 0u;  // 0028C697 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0028C69B setle cl
    Push(c, c.edi);  // 0028C69E push edi
    c.ecx = c.ecx - 1u;  // 0028C69F dec ecx
    c.eax = c.eax & c.ecx;  // 0028C6A0 and eax, ecx
    c.edi = R32(c.edx + c.eax * 4 + 0x378u);  // 0028C6A2 mov edi, [edx+eax*4+0x378]
    // 0028C6A9 lea esp, [esp] (filler)
loc_0028C6B0:
    c.ecx = R32(c.edx + 0x374u);  // 0028C6B0 mov ecx, [edx+0x374]
    if (c.ecx != 0) {  // 0028C6B8 jz 0x0028C6C1
        c.ecx = c.ecx - 1u;  // 0028C6BA dec ecx
        W32(c.edx + 0x374u, c.ecx);  // 0028C6BB mov [edx+0x374], ecx
    }
    c.ecx = R32(c.edx + 0x374u);  // 0028C6C1 mov ecx, [edx+0x374]
    c.ecx = c.ecx - 1u;  // 0028C6C7 dec ecx
    c.eax = 0u;  // 0028C6C8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) <= 0) ? 1u : 0u);  // 0028C6CC setle al
    c.eax = c.eax - 1u;  // 0028C6CF dec eax
    c.ecx = c.ecx & c.eax;  // 0028C6D0 and ecx, eax
    if (R32(c.edx + c.ecx * 4 + 0x378u) != 0xFFFFFFFFu) goto loc_0028C6B0;  // 0028C6DA jnz 0x0028C6B0
    c.ecx = R32(c.edx + 0x374u);  // 0028C6DC mov ecx, [edx+0x374]
    ua = c.ecx;
    c.eax = c.edi;  // 0028C6E4 mov eax, edi
    if (ua != 0) {  // 0028C6E6 jz 0x0028C6EF
        c.ecx = c.ecx - 1u;  // 0028C6E8 dec ecx
        W32(c.edx + 0x374u, c.ecx);  // 0028C6E9 mov [edx+0x374], ecx
    }
    c.edi = Pop(c);  // 0028C6EF pop edi
    return Ret(c);  // 0028C6F0 ret
}

// MemContext_IsIdle (0028C760): 1 when the context eax (in ecx's table +0x38) exists and its state (+0xDC) is 0,
// else 0 (in: EAX, ECX)
void MemContext_IsIdle(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) goto loc_0028C77D;  // 0028C763 jz 0x0028C77D
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 0028C765 mov eax, [ecx+eax*4+0x38]
    if (c.eax == 0) goto loc_0028C77D;  // 0028C76B jz 0x0028C77D
    c.ecx = R32(c.eax + 0xDCu);  // 0028C76D mov ecx, [eax+0xDC]
    c.edx = 0u;  // 0028C773 xor edx, edx
    SetLow8(c.edx, (c.ecx == 0) ? 1u : 0u);  // 0028C777 setz dl
    SetLow8(c.eax, (c.edx & 0xFF));  // 0028C77A mov al, dl
    return Ret(c);  // 0028C77C ret
loc_0028C77D:
    SetLow8(c.eax, 0u);  // 0028C77D xor al, al
    return Ret(c);  // 0028C77F ret
}

// Zone_AdjustRefs_r (0028C780)
// Zone_Release_r (delta -1) and Zone_AddRef_r (+1): the zone's reference count (+0x2c) changed and its children's in
// turn (count +0x1c, their addresses +0x20). eax the child count, ecx and edx as the innermost call leaves them
void Zone_AdjustRefs_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0028C780 push ebx
    Push(c, c.esi);  // 0028C781 push esi
    c.esi = R32(c.esp + 0xCu);  // 0028C782 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x1Cu);  // 0028C786 mov eax, [esi+0x1C]
    c.ebx = c.ecx;  // 0028C789 mov ebx, ecx
    c.ecx = R32(c.esi + 0x2Cu);  // 0028C78B mov ecx, [esi+0x2C]
    Push(c, c.edi);  // 0028C78E push edi
    c.ecx = c.ecx - 1u;  // 0028C78F dec ecx
    c.edi = 0u;  // 0028C790 xor edi, edi
    ua = c.eax;
    W32(c.esi + 0x2Cu, c.ecx);  // 0028C794 mov [esi+0x2C], ecx
    if (int32_t(ua) == 0) goto loc_0028C7BF;  // 0028C797 jbe 0x0028C7BF
    // 0028C799 lea esp, [esp] (filler)
loc_0028C7A0:
    ua = c.edi; ub = R32(c.esi + 0x1Cu);
    c.eax = c.edi;  // 0028C7A3 mov eax, edi
    if (ua >= ub) {  // 0028C7A5 jb 0x0028C7A9
        c.eax = 0u;  // 0028C7A7 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x20u);  // 0028C7A9 mov ecx, [esi+0x20]
    c.edx = R32(c.ecx + c.eax * 4);  // 0028C7AC mov edx, [ecx+eax*4]
    Push(c, c.edx);  // 0028C7AF push edx
    c.ecx = c.ebx;  // 0028C7B0 mov ecx, ebx
    CallAt(c, 0x0028C780, 0x0028C7B7);  // 0028C7B2 call 0x0028C780
    c.eax = R32(c.esi + 0x1Cu);  // 0028C7B7 mov eax, [esi+0x1C]
    c.edi = c.edi + 1u;  // 0028C7BA inc edi
    if (c.edi < c.eax) goto loc_0028C7A0;  // 0028C7BD jb 0x0028C7A0
loc_0028C7BF:
    c.edi = Pop(c);  // 0028C7BF pop edi
    c.esi = Pop(c);  // 0028C7C0 pop esi
    c.ebx = Pop(c);  // 0028C7C1 pop ebx
    return Ret(c, 0x4);  // 0028C7C2 ret 0x04
}

// Zone_AdjustRefs_r_0028C7D0 (0028C7D0)
// Zone_Release_r (delta -1) and Zone_AddRef_r (+1): the zone's reference count (+0x2c) changed and its children's in
// turn (count +0x1c, their addresses +0x20). eax the child count, ecx and edx as the innermost call leaves them
void Zone_AdjustRefs_r_0028C7D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0028C7D0 push ebx
    Push(c, c.esi);  // 0028C7D1 push esi
    c.esi = R32(c.esp + 0xCu);  // 0028C7D2 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x1Cu);  // 0028C7D6 mov eax, [esi+0x1C]
    c.ebx = c.ecx;  // 0028C7D9 mov ebx, ecx
    c.ecx = R32(c.esi + 0x2Cu);  // 0028C7DB mov ecx, [esi+0x2C]
    Push(c, c.edi);  // 0028C7DE push edi
    c.ecx = c.ecx + 1u;  // 0028C7DF inc ecx
    c.edi = 0u;  // 0028C7E0 xor edi, edi
    ua = c.eax;
    W32(c.esi + 0x2Cu, c.ecx);  // 0028C7E4 mov [esi+0x2C], ecx
    if (int32_t(ua) == 0) goto loc_0028C80F;  // 0028C7E7 jbe 0x0028C80F
    // 0028C7E9 lea esp, [esp] (filler)
loc_0028C7F0:
    ua = c.edi; ub = R32(c.esi + 0x1Cu);
    c.eax = c.edi;  // 0028C7F3 mov eax, edi
    if (ua >= ub) {  // 0028C7F5 jb 0x0028C7F9
        c.eax = 0u;  // 0028C7F7 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x20u);  // 0028C7F9 mov ecx, [esi+0x20]
    c.edx = R32(c.ecx + c.eax * 4);  // 0028C7FC mov edx, [ecx+eax*4]
    Push(c, c.edx);  // 0028C7FF push edx
    c.ecx = c.ebx;  // 0028C800 mov ecx, ebx
    CallAt(c, 0x0028C7D0, 0x0028C807);  // 0028C802 call 0x0028C7D0
    c.eax = R32(c.esi + 0x1Cu);  // 0028C807 mov eax, [esi+0x1C]
    c.edi = c.edi + 1u;  // 0028C80A inc edi
    if (c.edi < c.eax) goto loc_0028C7F0;  // 0028C80D jb 0x0028C7F0
loc_0028C80F:
    c.edi = Pop(c);  // 0028C80F pop edi
    c.esi = Pop(c);  // 0028C810 pop esi
    c.ebx = Pop(c);  // 0028C811 pop ebx
    return Ret(c, 0x4);  // 0028C812 ret 0x04
}

// Zone_FindUnloadedChild (0028C820)
// Zone_FindUnloadedChild: the zone's first child (count +0x1c, addresses +0x20) with no pak slot (+0x28 -1), an
// empty slot in the pak (+0x38 by slot) or a slot whose state (+0xdc) is 3; else 0. ecx and edx (the index) as the
// game leaves them
void Zone_FindUnloadedChild(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0028C820 push ebx
    Push(c, c.ebp);  // 0028C821 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0028C822 mov ebp, [esp+0x0C]
    Push(c, c.edi);  // 0028C826 push edi
    c.edi = R32(c.esi + 0x1Cu);  // 0028C827 mov edi, [esi+0x1C]
    c.edx = 0u;  // 0028C82A xor edx, edx
    if (int32_t(c.edi) == 0) goto loc_0028C863;  // 0028C82E jbe 0x0028C863
    c.ebx = c.edi;  // 0028C830 mov ebx, edi
loc_0028C832:
    ua = c.edx; ub = c.ebx;
    c.eax = c.edx;  // 0028C834 mov eax, edx
    if (ua >= ub) {  // 0028C836 jb 0x0028C83A
        c.eax = 0u;  // 0028C838 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x20u);  // 0028C83A mov ecx, [esi+0x20]
    c.eax = R32(c.ecx + c.eax * 4);  // 0028C83D mov eax, [ecx+eax*4]
    c.ecx = R32(c.eax + 0x28u);  // 0028C840 mov ecx, [eax+0x28]
    if (c.ecx == 0xFFFFFFFFu) goto loc_0028C865;  // 0028C846 jz 0x0028C865
    c.ecx = R32(c.ebp + c.ecx * 4 + 0x38u);  // 0028C848 mov ecx, [ebp+ecx*4+0x38]
    if (c.ecx == 0) goto loc_0028C865;  // 0028C84E jz 0x0028C865
    SetLow8(c.ecx, (R32(c.ecx + 0xDCu) == 0x3u) ? 1u : 0u);  // 0028C857 setz cl
    if ((c.ecx & 0xFF) != 0) goto loc_0028C865;  // 0028C85C jnz 0x0028C865
    c.edx = c.edx + 1u;  // 0028C85E inc edx
    if (c.edx < c.edi) goto loc_0028C832;  // 0028C861 jb 0x0028C832
loc_0028C863:
    c.eax = 0u;  // 0028C863 xor eax, eax
loc_0028C865:
    c.edi = Pop(c);  // 0028C865 pop edi
    c.ebp = Pop(c);  // 0028C866 pop ebp
    c.ebx = Pop(c);  // 0028C867 pop ebx
    return Ret(c, 0x4);  // 0028C868 ret 0x04
}

// Zone_UpdatePriority (0028C870)
// Zone_UpdatePriority: the zone's priority, kept per frame (+0x40 the frame, +0x3c the value): the distance (+0x34,
// or +0x30 when that is the largest float); the largest float when +0x34 is -1, or +0x30 is -1 and +0x34 the
// largest; 0 for a zone in a state the game's jump table sends to the slot test (0x28c904, 0x28c8fc) when it has a
// pak slot. eax (ah the last compare's flags), edx and xmm0..xmm3 as the game leaves them
void Zone_UpdatePriority(X86Context& c) {
    c.edx = R32(0x8D9D38u);  // 0028C870 mov edx, [0x008D9D38]
    if (R32(c.ecx + 0x40u) == c.edx) {  // 0028C879 jnz 0x0028C881
        LoadSS(c, 0, R32(c.ecx + 0x3Cu));  // 0028C87B movss xmm0, dword ptr [ecx+0x3C]
        return Ret(c);  // 0028C880 ret
    }
    LoadSS(c, 0, R32(c.ecx + 0x34u));  // 0028C881 movss xmm0, dword ptr [ecx+0x34]
    LoadSS(c, 2, R32(0x82EED0u));  // 0028C886 movss xmm2, dword ptr [0x0082EED0]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0028C891 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0028C895 jnp 0x0028C899
        goto loc_0028C89E;  // 0028C897 jmp 0x0028C89E
    }
    LoadSS(c, 0, R32(c.ecx + 0x30u));  // 0028C899 movss xmm0, dword ptr [ecx+0x30]
loc_0028C89E:
    LoadSS(c, 3, R32(c.ecx + 0x34u));  // 0028C89E movss xmm3, dword ptr [ecx+0x34]
    LoadSS(c, 1, R32(0x83EB34u));  // 0028C8A3 movss xmm1, dword ptr [0x0083EB34]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[1].f[0]));  // 0028C8AE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0028C8F7;  // 0028C8B2 jnp 0x0028C8F7
    LoadSS(c, 3, R32(c.ecx + 0x30u));  // 0028C8B4 movss xmm3, dword ptr [ecx+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[1].f[0]));  // 0028C8BC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0028C8C0 jp 0x0028C8D0
        LoadSS(c, 1, R32(c.ecx + 0x34u));  // 0028C8C2 movss xmm1, dword ptr [ecx+0x34]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 0028C8CA lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0028C8F7;  // 0028C8CE jnp 0x0028C8F7
    }
    c.eax = R32(c.ecx);  // 0028C8D0 mov eax, [ecx]
    if (c.eax > 0x7u) goto loc_0028C8EE;  // 0028C8D5 jnbe 0x0028C8EE
    c.eax = uint32_t(R8(c.eax + 0x28C904u));  // 0028C8D7 movzx eax, byte ptr [eax+0x28C904]
    switch (R32(c.eax * 4 + 0x28C8FCu)) {  // 0028C8DE jmp [eax*4+0x28C8FC]
    case 0x28C8E5u: goto loc_0028C8E5;
    case 0x28C8EEu: goto loc_0028C8EE;
    default: return Jump(c, R32(c.eax * 4 + 0x28C8FCu));
    }
loc_0028C8E5:
    if (R32(c.ecx + 0x28u) == 0xFFFFFFFFu) goto loc_0028C8EE;  // 0028C8E9 jz 0x0028C8EE
    c.xmm[0] = X86Xmm{};  // 0028C8EB xorps xmm0, xmm0
loc_0028C8EE:
    W32(c.ecx + 0x40u, c.edx);  // 0028C8EE mov [ecx+0x40], edx
    W32(c.ecx + 0x3Cu, c.xmm[0].u[0]);  // 0028C8F1 movss [ecx+0x3C], xmm0
    return Ret(c);  // 0028C8F6 ret
loc_0028C8F7:
    c.xmm[0] = c.xmm[2];  // 0028C8F7 movaps xmm0, xmm2
    return Ret(c);  // 0028C8FA ret
}

// Stream_PrintSlotMap (0028C910): best name from what it does (the stream slot map as text): one character per slot
// (count at +0x10 of 0x95F62C): '.' free, '/' or '\' in one of the two bit masks (arguments), 'X' in both (the debug
// break 0x42460 called for each slot when the flag argument is clear), printed as "[%s]" into the buffer (argument);
// returns a float sum that only ever adds 0 (in: EBX)
void Stream_PrintSlotMap(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x404u;  // 0028C910 sub esp, 0x404
    c.eax = R32(0x95F62Cu);  // 0028C916 mov eax, [0x0095F62C]
    c.xmm[0] = X86Xmm{};  // 0028C91B xorps xmm0, xmm0
    Push(c, c.esi);  // 0028C91E push esi
    Push(c, c.edi);  // 0028C91F push edi
    c.edi = R32(c.eax + 0x10u);  // 0028C920 mov edi, [eax+0x10]
    c.esi = 0u;  // 0028C923 xor esi, esi
    ua = c.edi;
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0028C927 movss [esp+0x08], xmm0
    if (int32_t(ua) <= 0) goto loc_0028C9AE;  // 0028C92D jle 0x0028C9AE
    Push(c, c.ebx);  // 0028C92F push ebx
loc_0028C930:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x428u)));  // 0028C930 mov al, byte ptr [esp+0x428]
    ua = (c.eax & 0xFF);
    SetLow8(c.ebx, 0x2Eu);  // 0028C939 mov bl, 0x2E
    if (ua == 0) goto loc_0028C99F;  // 0028C93B jz 0x0028C99F
    c.ecx = c.esi;  // 0028C93D mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 0028C93F and ecx, 0x1F
    c.eax = c.esi;  // 0028C942 mov eax, esi
    c.edx = 0x1u;  // 0028C944 mov edx, 0x01
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0028C949 sar eax, 0x05
    c.edx = c.edx << (c.ecx & 31);  // 0028C94C shl edx, cl
    c.eax = c.eax << 2u;  // 0028C94E shl eax, 0x02
    c.ecx = R32(c.esp + c.eax * 1 + 0x418u);  // 0028C951 mov ecx, [esp+eax*1+0x418]
    c.ecx = c.ecx & c.edx;  // 0028C958 and ecx, edx
    if (c.ecx != 0) {  // 0028C95A jz 0x0028C96A
        x87_push(c, double(F(c.esp + 0xCu)));  // 0028C95C fld [esp+0x0C]
        { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 0028C960 fadd [0x0083ECB0]
        FstpF(c, c.esp + 0xCu);  // 0028C966 fstp [esp+0x0C]
    }
    c.eax = R32(c.esp + c.eax * 1 + 0x420u);  // 0028C96A mov eax, [esp+eax*1+0x420]
    c.eax = c.eax & c.edx;  // 0028C971 and eax, edx
    if (c.eax != 0) {  // 0028C973 jz 0x0028C983
        x87_push(c, double(F(c.esp + 0xCu)));  // 0028C975 fld [esp+0x0C]
        { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 0028C979 fadd [0x0083ECB0]
        FstpF(c, c.esp + 0xCu);  // 0028C97F fstp [esp+0x0C]
    }
    if (c.ecx == 0) goto loc_0028C997;  // 0028C985 jz 0x0028C997
    if (c.eax != 0) {  // 0028C989 jz 0x0028C98F
        SetLow8(c.ebx, 0x58u);  // 0028C98B mov bl, 0x58
        goto loc_0028C9A4;  // 0028C98D jmp 0x0028C9A4
    }
    if (c.ecx == 0) goto loc_0028C997;  // 0028C991 jz 0x0028C997
    SetLow8(c.ebx, 0x2Fu);  // 0028C993 mov bl, 0x2F
    goto loc_0028C9A4;  // 0028C995 jmp 0x0028C9A4
loc_0028C997:
    if (c.eax == 0) goto loc_0028C9A4;  // 0028C999 jz 0x0028C9A4
    SetLow8(c.ebx, 0x5Cu);  // 0028C99B mov bl, 0x5C
    goto loc_0028C9A4;  // 0028C99D jmp 0x0028C9A4
loc_0028C99F:
    CallAt(c, 0x00042460, 0x0028C9A4);  // 0028C99F call 0x00042460
loc_0028C9A4:
    W8(c.esp + c.esi * 1 + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0028C9A4 mov byte ptr [esp+esi*1+0x10], bl
    c.esi = c.esi + 1u;  // 0028C9A8 inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_0028C930;  // 0028C9AB jl 0x0028C930
    c.ebx = Pop(c);  // 0028C9AD pop ebx
loc_0028C9AE:
    c.ecx = R32(0x95F62Cu);  // 0028C9AE mov ecx, [0x0095F62C]
    c.eax = c.esp + 0xCu;  // 0028C9B4 lea eax, [esp+0x0C]
    W8(c.esp + c.edi * 1 + 0xCu, uint8_t(0x0u));  // 0028C9B8 mov byte ptr [esp+edi*1+0x0C], 0x00
    c.edx = R32(c.ecx + 0x10u);  // 0028C9BD mov edx, [ecx+0x10]
    c.ecx = R32(c.esp + 0x410u);  // 0028C9C0 mov ecx, [esp+0x410]
    Push(c, c.eax);  // 0028C9C7 push eax
    Push(c, 0x838364u);  // 0028C9C8 push 0x838364
    Push(c, c.ecx);  // 0028C9CD push ecx
    W8(c.esp + c.edx * 1 + 0x18u, uint8_t(0x0u));  // 0028C9CE mov byte ptr [esp+edx*1+0x18], 0x00
    CallAt(c, 0x001EE901, 0x0028C9D8);  // 0028C9D3 call 0x001EE901
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0028C9D8 movss xmm0, dword ptr [esp+0x14]
    c.esp = c.esp + 0xCu;  // 0028C9DE add esp, 0x0C
    c.edi = Pop(c);  // 0028C9E1 pop edi
    c.esi = Pop(c);  // 0028C9E2 pop esi
    c.esp = c.esp + 0x404u;  // 0028C9E3 add esp, 0x404
    return Ret(c);  // 0028C9E9 ret
}

// Stream_ResetPriority (0028C9F0): +0x34 of eax set to 0x82EED0 (in: EAX)
void Stream_ResetPriority(X86Context& c) {
    LoadSS(c, 0, R32(0x82EED0u));  // 0028C9F0 movss xmm0, dword ptr [0x0082EED0]
    W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 0028C9F8 movss [eax+0x34], xmm0
    return Ret(c);  // 0028C9FD ret
}

// Stream_SetPriority (0028CA00): +0x34 of eax set to xmm0 and the change counter 0x8D9D38 raised, when eax is set
// (in: EAX, XMM0)
void Stream_SetPriority(X86Context& c) {
    if (c.eax != 0) {  // 0028CA02 jz 0x0028CA0F
        W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 0028CA04 movss [eax+0x34], xmm0
        W32(0x8D9D38u, R32(0x8D9D38u) + 1u);  // 0028CA09 inc [0x008D9D38]
    }
    return Ret(c);  // 0028CA0F ret
}

// Zone_SetDistance_r (0028CA10)
// Zone_SetDistance_r: a zone's distance (+0x30) brought down to dist (only when nearer, unless forced), then its child
// zones (+0x1c count, +0x20 list) given the same distance, forced or not by distance; a distance equal to 0x0083eb34
// is passed to the children as 0x0082eed0. Called at the game's own stack positions (esp0 where the return address
// is), as the game writes the distance over its own force argument and passes that slot on.
void Zone_SetDistance_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 0028CA10 mov al, byte ptr [esp+0x0C]
    ua = (c.eax & 0xFF);
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0028CA16 movss xmm0, dword ptr [esp+0x08]
    Push(c, c.ebp);  // 0028CA1C push ebp
    Push(c, c.edi);  // 0028CA1D push edi
    c.edi = R32(c.esp + 0xCu);  // 0028CA1E mov edi, [esp+0x0C]
    c.ebp = c.ecx;  // 0028CA22 mov ebp, ecx
    if (ua == 0) {  // 0028CA24 jnz 0x0028CA2C
        if (c.xmm[0].f[0] > F(c.edi + 0x30u)) goto loc_0028CA8A;  // 0028CA2A jnbe 0x0028CA8A
    }
    if (c.xmm[0].f[0] > F(c.edi + 0x30u)) {  // 0028CA30 jbe 0x0028CA37
        LoadSS(c, 0, R32(c.edi + 0x30u));  // 0028CA32 movss xmm0, dword ptr [edi+0x30]
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB34u)));  // 0028CA3E lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.edi + 0x30u, c.xmm[0].u[0]);  // 0028CA42 movss [edi+0x30], xmm0
    if (!EvenParity(ua & ub)) {  // 0028CA47 jp 0x0028CA51
        LoadSS(c, 0, R32(0x82EED0u));  // 0028CA49 movss xmm0, dword ptr [0x0082EED0]
    }
    c.eax = R32(c.edi + 0x1Cu);  // 0028CA51 mov eax, [edi+0x1C]
    Push(c, c.esi);  // 0028CA54 push esi
    c.esi = 0u;  // 0028CA55 xor esi, esi
    ua = c.eax;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0028CA59 movss [esp+0x18], xmm0
    if (int32_t(ua) == 0) goto loc_0028CA89;  // 0028CA5F jbe 0x0028CA89
    Push(c, c.ebx);  // 0028CA61 push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 0028CA62 mov ebx, [esp+0x1C]
loc_0028CA66:
    ua = c.esi; ub = R32(c.edi + 0x1Cu);
    c.eax = c.esi;  // 0028CA69 mov eax, esi
    if (ua >= ub) {  // 0028CA6B jb 0x0028CA6F
        c.eax = 0u;  // 0028CA6D xor eax, eax
    }
    c.ecx = R32(c.edi + 0x20u);  // 0028CA6F mov ecx, [edi+0x20]
    c.edx = R32(c.ecx + c.eax * 4);  // 0028CA72 mov edx, [ecx+eax*4]
    Push(c, 0x0u);  // 0028CA75 push 0x00
    Push(c, c.ebx);  // 0028CA77 push ebx
    Push(c, c.edx);  // 0028CA78 push edx
    c.ecx = c.ebp;  // 0028CA79 mov ecx, ebp
    CallAt(c, 0x0028CA10, 0x0028CA80);  // 0028CA7B call 0x0028CA10
    c.eax = R32(c.edi + 0x1Cu);  // 0028CA80 mov eax, [edi+0x1C]
    c.esi = c.esi + 1u;  // 0028CA83 inc esi
    if (c.esi < c.eax) goto loc_0028CA66;  // 0028CA86 jb 0x0028CA66
    c.ebx = Pop(c);  // 0028CA88 pop ebx
loc_0028CA89:
    c.esi = Pop(c);  // 0028CA89 pop esi
loc_0028CA8A:
    c.edi = Pop(c);  // 0028CA8A pop edi
    c.ebp = Pop(c);  // 0028CA8B pop ebp
    return Ret(c, 0xC);  // 0028CA8C ret 0x0C
}

// Pak_ResetZoneDistances (0028CA90)
// Pak_ResetZoneDistances: every zone of the pak (in esi; +0x18 its zone list: +0x10 count, +0x14 zones) put back to
// the far distance 0x0082eed0 (+0x30), and its second distance (+0x34) too when asked
void Pak_ResetZoneDistances(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esi + 0x18u);  // 0028CA90 mov ecx, [esi+0x18]
    c.edx = R32(c.ecx + 0x10u);  // 0028CA93 mov edx, [ecx+0x10]
    c.ecx = c.ecx + 0x10u;  // 0028CA96 add ecx, 0x10
    c.eax = 0u;  // 0028CA99 xor eax, eax
    ua = c.edx;
    Push(c, c.ebx);  // 0028CA9D push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 0028CA9E mov bl, byte ptr [esp+0x08]
    if (int32_t(ua) <= 0) goto loc_0028CAF7;  // 0028CAA2 jle 0x0028CAF7
    Push(c, c.edi);  // 0028CAA4 push edi
loc_0028CAA5:
    ua = c.eax; ub = R32(c.ecx);
    c.edx = c.eax;  // 0028CAA7 mov edx, eax
    if (ua >= ub) {  // 0028CAA9 jb 0x0028CAAD
        c.edx = 0u;  // 0028CAAB xor edx, edx
    }
    ua = (c.ebx & 0xFF);
    c.ecx = R32(c.ecx + 0x4u);  // 0028CAAF mov ecx, [ecx+0x04]
    c.edx = R32(c.ecx + c.edx * 4);  // 0028CAB2 mov edx, [ecx+edx*4]
    LoadSS(c, 0, R32(0x82EED0u));  // 0028CAB5 movss xmm0, dword ptr [0x0082EED0]
    W32(c.edx + 0x30u, c.xmm[0].u[0]);  // 0028CABD movss [edx+0x30], xmm0
    if (ua != 0) {  // 0028CAC2 jz 0x0028CAE8
        c.ecx = R32(c.esi + 0x18u);  // 0028CAC4 mov ecx, [esi+0x18]
        c.edi = R32(c.ecx + 0x10u);  // 0028CAC7 mov edi, [ecx+0x10]
        c.ecx = c.ecx + 0x10u;  // 0028CACA add ecx, 0x10
        ua = c.eax; ub = c.edi;
        c.edx = c.eax;  // 0028CACF mov edx, eax
        if (ua >= ub) {  // 0028CAD1 jb 0x0028CAD5
            c.edx = 0u;  // 0028CAD3 xor edx, edx
        }
        c.ecx = R32(c.ecx + 0x4u);  // 0028CAD5 mov ecx, [ecx+0x04]
        c.edx = R32(c.ecx + c.edx * 4);  // 0028CAD8 mov edx, [ecx+edx*4]
        LoadSS(c, 0, R32(0x82EED0u));  // 0028CADB movss xmm0, dword ptr [0x0082EED0]
        W32(c.edx + 0x34u, c.xmm[0].u[0]);  // 0028CAE3 movss [edx+0x34], xmm0
    }
    c.ecx = R32(c.esi + 0x18u);  // 0028CAE8 mov ecx, [esi+0x18]
    c.edx = R32(c.ecx + 0x10u);  // 0028CAEB mov edx, [ecx+0x10]
    c.ecx = c.ecx + 0x10u;  // 0028CAEE add ecx, 0x10
    c.eax = c.eax + 1u;  // 0028CAF1 inc eax
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_0028CAA5;  // 0028CAF4 jl 0x0028CAA5
    c.edi = Pop(c);  // 0028CAF6 pop edi
loc_0028CAF7:
    c.ebx = Pop(c);  // 0028CAF7 pop ebx
    return Ret(c, 0x4);  // 0028CAF8 ret 0x04
}

// Stream_ReleaseEffects (0028CD60)
// Stream_ReleaseEffects(manager, id): each effect of the zone's list (+0xD0, +0xD4) destroyed and freed, its entry
// emptied
void Stream_ReleaseEffects(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0028CD60 push esi
    c.esi = R32(c.eax + c.ecx * 4 + 0x5Cu);  // 0028CD61 mov esi, [eax+ecx*4+0x5C]
    if (c.esi == 0) goto loc_0028CDD1;  // 0028CD67 jz 0x0028CDD1
    c.eax = R32(c.esi + 0xD0u);  // 0028CD69 mov eax, [esi+0xD0]
    Push(c, c.edi);  // 0028CD6F push edi
    c.edi = 0u;  // 0028CD70 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_0028CDD0;  // 0028CD74 jbe 0x0028CDD0
    Push(c, c.ebx);  // 0028CD76 push ebx
    goto loc_0028CD80;  // 0028CD77 jmp 0x0028CD80
loc_0028CD80:
    ua = c.edi; ub = R32(c.esi + 0xD0u);
    c.eax = c.edi;  // 0028CD86 mov eax, edi
    if (ua >= ub) {  // 0028CD88 jb 0x0028CD8C
        c.eax = 0u;  // 0028CD8A xor eax, eax
    }
    c.edx = R32(c.esi + 0xD4u);  // 0028CD8C mov edx, [esi+0xD4]
    c.ebx = R32(c.edx + c.eax * 8 + 0x4u);  // 0028CD92 mov ebx, [edx+eax*8+0x04]
    if (c.ebx != 0) {  // 0028CD98 jz 0x0028CDAA
        c.ecx = c.ebx;  // 0028CD9A mov ecx, ebx
        CallAt(c, 0x00096800, 0x0028CDA1);  // 0028CD9C call 0x00096800
        Push(c, c.ebx);  // 0028CDA1 push ebx
        CallAt(c, 0x000428D0, 0x0028CDA7);  // 0028CDA2 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0028CDA7 add esp, 0x04
    }
    ua = c.edi; ub = R32(c.esi + 0xD0u);
    c.eax = c.edi;  // 0028CDB0 mov eax, edi
    if (ua >= ub) {  // 0028CDB2 jb 0x0028CDB6
        c.eax = 0u;  // 0028CDB4 xor eax, eax
    }
    c.ecx = R32(c.esi + 0xD4u);  // 0028CDB6 mov ecx, [esi+0xD4]
    W32(c.ecx + c.eax * 8 + 0x4u, 0x0u);  // 0028CDBC mov dword ptr [ecx+eax*8+0x04], 0x00
    c.eax = R32(c.esi + 0xD0u);  // 0028CDC4 mov eax, [esi+0xD0]
    c.edi = c.edi + 1u;  // 0028CDCA inc edi
    if (c.edi < c.eax) goto loc_0028CD80;  // 0028CDCD jb 0x0028CD80
    c.ebx = Pop(c);  // 0028CDCF pop ebx
loc_0028CDD0:
    c.edi = Pop(c);  // 0028CDD0 pop edi
loc_0028CDD1:
    c.esi = Pop(c);  // 0028CDD1 pop esi
    return Ret(c);  // 0028CDD2 ret
}

// Stream_ReleaseZoneSkeletons (0028CDE0)
// Stream_ReleaseZoneSkeletons(manager, id): each skeleton of the zone's list (+0xC0, +0xC4) released and its entry
// emptied, with the manager's releasing flag (+0x54) set meanwhile
void Stream_ReleaseZoneSkeletons(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0028CDE0 push ebx
    Push(c, c.ebp);  // 0028CDE1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0028CDE2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0028CDE6 push esi
    W8(c.ebp + 0x54u, uint8_t(0x1u));  // 0028CDE7 mov byte ptr [ebp+0x54], 0x01
    c.esi = R32(c.ebp + c.eax * 4 + 0x5Cu);  // 0028CDEB mov esi, [ebp+eax*4+0x5C]
    c.ebx = 0u;  // 0028CDEF xor ebx, ebx
    if (c.esi == c.ebx) goto loc_0028CE4C;  // 0028CDF3 jz 0x0028CE4C
    c.eax = R32(c.esi + 0xC0u);  // 0028CDF5 mov eax, [esi+0xC0]
    Push(c, c.edi);  // 0028CDFB push edi
    c.edi = 0u;  // 0028CDFC xor edi, edi
    if (c.eax <= c.ebx) goto loc_0028CE42;  // 0028CE00 jbe 0x0028CE42
loc_0028CE02:
    ua = c.edi; ub = R32(c.esi + 0xC0u);
    c.ecx = R32(c.esi + 0xC4u);  // 0028CE08 mov ecx, [esi+0xC4]
    c.eax = c.edi;  // 0028CE0E mov eax, edi
    if (ua >= ub) c.eax = c.ebx;  // 0028CE10 cmovnb eax, ebx
    c.edx = R32(c.ecx + c.eax * 8 + 0x4u);  // 0028CE13 mov edx, [ecx+eax*8+0x04]
    Push(c, c.edx);  // 0028CE17 push edx
    CallAt(c, 0x0008E2C0, 0x0028CE1D);  // 0028CE18 call 0x0008E2C0
    c.ecx = R32(c.esi + 0xC0u);  // 0028CE1D mov ecx, [esi+0xC0]
    c.esp = c.esp + 0x4u;  // 0028CE23 add esp, 0x04
    ua = c.edi; ub = c.ecx;
    c.ecx = R32(c.esi + 0xC4u);  // 0028CE28 mov ecx, [esi+0xC4]
    c.eax = c.edi;  // 0028CE2E mov eax, edi
    if (ua >= ub) c.eax = c.ebx;  // 0028CE30 cmovnb eax, ebx
    W32(c.ecx + c.eax * 8 + 0x4u, c.ebx);  // 0028CE33 mov [ecx+eax*8+0x04], ebx
    c.eax = R32(c.esi + 0xC0u);  // 0028CE37 mov eax, [esi+0xC0]
    c.edi = c.edi + 1u;  // 0028CE3D inc edi
    if (c.edi < c.eax) goto loc_0028CE02;  // 0028CE40 jb 0x0028CE02
loc_0028CE42:
    c.edi = Pop(c);  // 0028CE42 pop edi
    c.esi = Pop(c);  // 0028CE43 pop esi
    W8(c.ebp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0028CE44 mov byte ptr [ebp+0x54], bl
    c.ebp = Pop(c);  // 0028CE47 pop ebp
    c.ebx = Pop(c);  // 0028CE48 pop ebx
    return Ret(c, 0x4);  // 0028CE49 ret 0x04
loc_0028CE4C:
    c.esi = Pop(c);  // 0028CE4C pop esi
    W8(c.ebp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0028CE4D mov byte ptr [ebp+0x54], bl
    c.ebp = Pop(c);  // 0028CE50 pop ebp
    c.ebx = Pop(c);  // 0028CE51 pop ebx
    return Ret(c, 0x4);  // 0028CE52 ret 0x04
}

// Stream_ReleaseMeshFiles (0028CE60)
// Stream_ReleaseMeshFiles(manager, id): each mesh file of the zone's list (+0x40, +0x44) released and its entry
// emptied, then the entries of its second list (+0x30, +0x34) emptied, with the manager's two flags (+0x24, +0x18)
// set meanwhile
void Stream_ReleaseMeshFiles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0028CE60 push ebx
    Push(c, c.ebp);  // 0028CE61 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0028CE62 mov ebp, [esp+0x0C]
    SetLow8(c.eax, 0x1u);  // 0028CE66 mov al, 0x01
    W8(c.ebp + 0x24u, uint8_t((c.eax & 0xFF)));  // 0028CE68 mov byte ptr [ebp+0x24], al
    W8(c.ebp + 0x18u, uint8_t((c.eax & 0xFF)));  // 0028CE6B mov byte ptr [ebp+0x18], al
    c.eax = R32(c.esp + 0x10u);  // 0028CE6E mov eax, [esp+0x10]
    Push(c, c.esi);  // 0028CE72 push esi
    c.esi = R32(c.ebp + c.eax * 4 + 0x5Cu);  // 0028CE73 mov esi, [ebp+eax*4+0x5C]
    c.ebx = 0u;  // 0028CE77 xor ebx, ebx
    if (c.esi == c.ebx) goto loc_0028CEDD;  // 0028CE7B jz 0x0028CEDD
    c.eax = R32(c.esi + 0x40u);  // 0028CE7D mov eax, [esi+0x40]
    Push(c, c.edi);  // 0028CE80 push edi
    c.edi = 0u;  // 0028CE81 xor edi, edi
    if (c.eax <= c.ebx) goto loc_0028CEBC;  // 0028CE85 jbe 0x0028CEBC
loc_0028CE87:
    ua = c.edi; ub = R32(c.esi + 0x40u);
    c.ecx = R32(c.esi + 0x44u);  // 0028CE8A mov ecx, [esi+0x44]
    c.eax = c.edi;  // 0028CE8D mov eax, edi
    if (ua >= ub) c.eax = c.ebx;  // 0028CE8F cmovnb eax, ebx
    c.eax = R32(c.ecx + c.eax * 8 + 0x4u);  // 0028CE92 mov eax, [ecx+eax*8+0x04]
    if (c.eax != c.ebx) {  // 0028CE98 jz 0x0028CEB4
        Push(c, c.eax);  // 0028CE9A push eax
        CallAt(c, 0x00067720, 0x0028CEA0);  // 0028CE9B call 0x00067720
        c.ecx = R32(c.esi + 0x40u);  // 0028CEA0 mov ecx, [esi+0x40]
        c.edx = R32(c.esi + 0x44u);  // 0028CEA3 mov edx, [esi+0x44]
        c.esp = c.esp + 0x4u;  // 0028CEA6 add esp, 0x04
        ua = c.edi; ub = c.ecx;
        c.eax = c.edi;  // 0028CEAB mov eax, edi
        if (ua >= ub) c.eax = c.ebx;  // 0028CEAD cmovnb eax, ebx
        W32(c.edx + c.eax * 8 + 0x4u, c.ebx);  // 0028CEB0 mov [edx+eax*8+0x04], ebx
    }
    c.eax = R32(c.esi + 0x40u);  // 0028CEB4 mov eax, [esi+0x40]
    c.edi = c.edi + 1u;  // 0028CEB7 inc edi
    if (c.edi < c.eax) goto loc_0028CE87;  // 0028CEBA jb 0x0028CE87
loc_0028CEBC:
    c.ecx = R32(c.esi + 0x30u);  // 0028CEBC mov ecx, [esi+0x30]
    c.eax = 0u;  // 0028CEBF xor eax, eax
    ua = c.ecx; ub = c.ebx;
    c.edi = Pop(c);  // 0028CEC3 pop edi
    if (ua <= ub) goto loc_0028CEDD;  // 0028CEC4 jbe 0x0028CEDD
loc_0028CEC6:
    ua = c.eax; ub = R32(c.esi + 0x30u);
    c.edx = R32(c.esi + 0x34u);  // 0028CEC9 mov edx, [esi+0x34]
    c.ecx = c.eax;  // 0028CECC mov ecx, eax
    if (ua >= ub) c.ecx = c.ebx;  // 0028CECE cmovnb ecx, ebx
    W32(c.edx + c.ecx * 8 + 0x4u, c.ebx);  // 0028CED1 mov [edx+ecx*8+0x04], ebx
    c.ecx = R32(c.esi + 0x30u);  // 0028CED5 mov ecx, [esi+0x30]
    c.eax = c.eax + 1u;  // 0028CED8 inc eax
    if (c.eax < c.ecx) goto loc_0028CEC6;  // 0028CEDB jb 0x0028CEC6
loc_0028CEDD:
    c.esi = Pop(c);  // 0028CEDD pop esi
    W8(c.ebp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0028CEDE mov byte ptr [ebp+0x24], bl
    W8(c.ebp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 0028CEE1 mov byte ptr [ebp+0x18], bl
    c.ebp = Pop(c);  // 0028CEE4 pop ebp
    c.ebx = Pop(c);  // 0028CEE5 pop ebx
    return Ret(c, 0x8);  // 0028CEE6 ret 0x08
}

// Stream_ReleaseFonts (0028CEF0)
// Stream_ReleaseFonts(manager, id): each font of the zone's list (+0x20 count, +0x24 entries) released, its entry
// emptied
void Stream_ReleaseFonts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0028CEF0 push esi
    c.esi = R32(c.eax + c.ecx * 4 + 0x5Cu);  // 0028CEF1 mov esi, [eax+ecx*4+0x5C]
    if (c.esi == 0) goto loc_0028CF3B;  // 0028CEF7 jz 0x0028CF3B
    c.eax = R32(c.esi + 0x20u);  // 0028CEF9 mov eax, [esi+0x20]
    Push(c, c.edi);  // 0028CEFC push edi
    c.edi = 0u;  // 0028CEFD xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_0028CF3A;  // 0028CF01 jbe 0x0028CF3A
loc_0028CF03:
    ua = c.edi; ub = R32(c.esi + 0x20u);
    c.eax = c.edi;  // 0028CF06 mov eax, edi
    if (ua >= ub) {  // 0028CF08 jb 0x0028CF0C
        c.eax = 0u;  // 0028CF0A xor eax, eax
    }
    c.edx = R32(c.esi + 0x24u);  // 0028CF0C mov edx, [esi+0x24]
    c.eax = R32(c.edx + c.eax * 8 + 0x4u);  // 0028CF0F mov eax, [edx+eax*8+0x04]
    Push(c, c.eax);  // 0028CF13 push eax
    CallAt(c, 0x000659F0, 0x0028CF19);  // 0028CF14 call 0x000659F0
    c.ecx = R32(c.esi + 0x20u);  // 0028CF19 mov ecx, [esi+0x20]
    c.esp = c.esp + 0x4u;  // 0028CF1C add esp, 0x04
    ua = c.edi; ub = c.ecx;
    c.eax = c.edi;  // 0028CF21 mov eax, edi
    if (ua >= ub) {  // 0028CF23 jb 0x0028CF27
        c.eax = 0u;  // 0028CF25 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x24u);  // 0028CF27 mov ecx, [esi+0x24]
    W32(c.ecx + c.eax * 8 + 0x4u, 0x0u);  // 0028CF2A mov dword ptr [ecx+eax*8+0x04], 0x00
    c.eax = R32(c.esi + 0x20u);  // 0028CF32 mov eax, [esi+0x20]
    c.edi = c.edi + 1u;  // 0028CF35 inc edi
    if (c.edi < c.eax) goto loc_0028CF03;  // 0028CF38 jb 0x0028CF03
loc_0028CF3A:
    c.edi = Pop(c);  // 0028CF3A pop edi
loc_0028CF3B:
    c.esi = Pop(c);  // 0028CF3B pop esi
    return Ret(c);  // 0028CF3C ret
}

// Stream_FindRawName (0028CFE0): the name table (+0x58) of eax searched (NameTable_Find); its word stored through
// the second argument and 1 when found, else 0 (ret 8) (in: EAX)
void Stream_FindRawName(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.eax + 0x58u);  // 0028CFE0 mov eax, [eax+0x58]
    if (c.eax == 0) goto loc_0028D007;  // 0028CFE5 jz 0x0028D007
    Push(c, c.ebx);  // 0028CFE7 push ebx
    c.ecx = c.esp + 0x8u;  // 0028CFE8 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0028CFEC push ecx
    c.ebx = c.eax + 0xCu;  // 0028CFED lea ebx, [eax+0x0C]
    CallAt(c, 0x000249A0, 0x0028CFF5);  // 0028CFF0 call 0x000249A0
    ua = c.eax;
    c.ebx = Pop(c);  // 0028CFF7 pop ebx
    if (ua == 0) goto loc_0028D007;  // 0028CFF8 jz 0x0028D007
    c.edx = R32(c.eax);  // 0028CFFA mov edx, [eax]
    c.eax = R32(c.esp + 0x8u);  // 0028CFFC mov eax, [esp+0x08]
    W32(c.eax, c.edx);  // 0028D000 mov [eax], edx
    SetLow8(c.eax, 0x1u);  // 0028D002 mov al, 0x01
    return Ret(c, 0x8);  // 0028D004 ret 0x08
loc_0028D007:
    SetLow8(c.eax, 0u);  // 0028D007 xor al, al
    return Ret(c, 0x8);  // 0028D009 ret 0x08
}

// Stream_ClearZoneSlot (0028D010): slot ecx (+0x5C) of the resource manager (0x95F630) cleared (in: ECX)
void Stream_ClearZoneSlot(X86Context& c) {
    c.eax = R32(0x95F630u);  // 0028D010 mov eax, [0x0095F630]
    W32(c.eax + c.ecx * 4 + 0x5Cu, 0x0u);  // 0028D015 mov dword ptr [eax+ecx*4+0x5C], 0x00
    return Ret(c);  // 0028D01D ret
}

// Stream_ReleaseEffectsThunk (0028D020): Stream_ReleaseEffects of the resource manager (0x95F630)
void Stream_ReleaseEffectsThunk(X86Context& c) {
    c.eax = R32(0x95F630u);  // 0028D020 mov eax, [0x0095F630]
    return Jump(c, 0x0028CD60);  // 0028D025 jmp 0x0028CD60
}

// Stream_ReleaseZoneSkeletonsThunk (0028D030): Stream_ReleaseZoneSkeletons of the resource manager (0x95F630) and
// the argument
void Stream_ReleaseZoneSkeletonsThunk(X86Context& c) {
    c.eax = R32(0x95F630u);  // 0028D030 mov eax, [0x0095F630]
    Push(c, c.eax);  // 0028D035 push eax
    c.eax = R32(c.esp + 0x8u);  // 0028D036 mov eax, [esp+0x08]
    CallAt(c, 0x0028CDE0, 0x0028D03F);  // 0028D03A call 0x0028CDE0
    return Ret(c);  // 0028D03F ret
}

// Stream_EmptyUnused_28D040 (0028D040): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Stream_EmptyUnused_28D040(X86Context& c) {
    return Ret(c);  // 0028D040 ret
}

// Stream_ReleaseMeshFilesThunk (0028D050): Stream_ReleaseMeshFiles of eax and the resource manager (0x95F630)
void Stream_ReleaseMeshFilesThunk(X86Context& c) {
    c.ecx = R32(0x95F630u);  // 0028D050 mov ecx, [0x0095F630]
    Push(c, c.eax);  // 0028D056 push eax
    Push(c, c.ecx);  // 0028D057 push ecx
    CallAt(c, 0x0028CE60, 0x0028D05D);  // 0028D058 call 0x0028CE60
    return Ret(c);  // 0028D05D ret
}

// Stream_ReleaseFontsThunk (0028D060): Stream_ReleaseFonts of the resource manager (0x95F630)
void Stream_ReleaseFontsThunk(X86Context& c) {
    c.eax = R32(0x95F630u);  // 0028D060 mov eax, [0x0095F630]
    return Jump(c, 0x0028CEF0);  // 0028D065 jmp 0x0028CEF0
}

// Stream_ReleaseTexturesThunk (0028D070): Stream_ReleaseTextures of the resource manager (0x95F630) and the argument
void Stream_ReleaseTexturesThunk(X86Context& c) {
    c.eax = R32(0x95F630u);  // 0028D070 mov eax, [0x0095F630]
    Push(c, c.eax);  // 0028D075 push eax
    c.eax = R32(c.esp + 0x8u);  // 0028D076 mov eax, [esp+0x08]
    CallAt(c, 0x0028CF40, 0x0028D07F);  // 0028D07A call 0x0028CF40
    return Ret(c);  // 0028D07F ret
}

// Stream_FindRawNameGlobal (0028D080): as Stream_FindRawName on the resource manager (0x95F630), the result through
// eax (in: EAX)
void Stream_FindRawNameGlobal(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0028D080 push ecx
    c.ecx = R32(0x95F630u);  // 0028D081 mov ecx, [0x0095F630]
    W32(c.esp, c.eax);  // 0028D087 mov [esp], eax
    c.eax = R32(c.ecx + 0x58u);  // 0028D08A mov eax, [ecx+0x58]
    if (c.eax == 0) goto loc_0028D0B0;  // 0028D08F jz 0x0028D0B0
    Push(c, c.ebx);  // 0028D091 push ebx
    c.edx = c.esp + 0x4u;  // 0028D092 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0028D096 push edx
    c.ebx = c.eax + 0xCu;  // 0028D097 lea ebx, [eax+0x0C]
    CallAt(c, 0x000249A0, 0x0028D09F);  // 0028D09A call 0x000249A0
    ua = c.eax;
    c.ebx = Pop(c);  // 0028D0A1 pop ebx
    if (ua == 0) goto loc_0028D0B0;  // 0028D0A2 jz 0x0028D0B0
    c.eax = R32(c.eax);  // 0028D0A4 mov eax, [eax]
    c.ecx = R32(c.esp + 0x8u);  // 0028D0A6 mov ecx, [esp+0x08]
    W32(c.ecx, c.eax);  // 0028D0AA mov [ecx], eax
    SetLow8(c.eax, 0x1u);  // 0028D0AC mov al, 0x01
    c.ecx = Pop(c);  // 0028D0AE pop ecx
    return Ret(c);  // 0028D0AF ret
loc_0028D0B0:
    SetLow8(c.eax, 0u);  // 0028D0B0 xor al, al
    c.ecx = Pop(c);  // 0028D0B2 pop ecx
    return Ret(c);  // 0028D0B3 ret
}

// Stream_LoadLgrid (0028D0E0)
// Stream_LoadLgrid: a light grid's four offsets relocated, the grid put in its manager's slot. eax the grid, ecx
// the slot, edx the manager
void Stream_LoadLgrid(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0028D0E0 mov eax, [esp+0x08]
    c.edx = R32(c.eax);  // 0028D0E4 mov edx, [eax]
    c.ecx = R32(c.eax + 0x8u);  // 0028D0E6 mov ecx, [eax+0x08]
    c.edx = c.edx + c.eax;  // 0028D0E9 add edx, eax
    c.ecx = c.ecx + c.eax;  // 0028D0EB add ecx, eax
    W32(c.eax, c.edx);  // 0028D0ED mov [eax], edx
    c.edx = R32(c.eax + 0x10u);  // 0028D0EF mov edx, [eax+0x10]
    W32(c.eax + 0x8u, c.ecx);  // 0028D0F2 mov [eax+0x08], ecx
    c.ecx = R32(c.eax + 0x18u);  // 0028D0F5 mov ecx, [eax+0x18]
    c.edx = c.edx + c.eax;  // 0028D0F8 add edx, eax
    c.ecx = c.ecx + c.eax;  // 0028D0FA add ecx, eax
    W32(c.eax + 0x10u, c.edx);  // 0028D0FC mov [eax+0x10], edx
    c.edx = R32(0x95F6A0u);  // 0028D0FF mov edx, [0x0095F6A0]
    W32(c.eax + 0x18u, c.ecx);  // 0028D105 mov [eax+0x18], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0028D108 mov ecx, [esp+0x10]
    W32(c.edx + c.ecx * 4 + 0x4u, c.eax);  // 0028D10C mov [edx+ecx*4+0x04], eax
    return Ret(c);  // 0028D110 ret
}

// Stream_LoadTabled (0028D120)
// a file with a pointer table at +0x18 put in slot +4 of a manager (Stream_LoadAitb, Stream_LoadDb). eax the slot
void Stream_LoadTabled(X86Context& c) {
    Push(c, c.esi);  // 0028D120 push esi
    c.esi = R32(c.esp + 0xCu);  // 0028D121 mov esi, [esp+0x0C]
    c.ecx = R32(c.esi + 0x18u);  // 0028D125 mov ecx, [esi+0x18]
    Push(c, c.edi);  // 0028D128 push edi
    c.edi = R32(0x95F718u);  // 0028D129 mov edi, [0x0095F718]
    c.ecx = c.ecx + c.esi;  // 0028D12F add ecx, esi
    Push(c, c.esi);  // 0028D131 push esi
    W32(c.esi + 0x18u, c.ecx);  // 0028D132 mov [esi+0x18], ecx
    CallAt(c, 0x00055B00, 0x0028D13A);  // 0028D135 call 0x00055B00
    c.eax = R32(c.esp + 0x18u);  // 0028D13A mov eax, [esp+0x18]
    W32(c.edi + c.eax * 4 + 0x4u, c.esi);  // 0028D13E mov [edi+eax*4+0x04], esi
    c.edi = Pop(c);  // 0028D142 pop edi
    c.esi = Pop(c);  // 0028D143 pop esi
    return Ret(c);  // 0028D144 ret
}

// StreamMem_CountFree (0028D150)
// StreamMem_CountFree: the stream memory's use (edx: the two bit sets +0 and +8, the slot count +0x10) as four floats
// in out: +4 one per slot set in both sets plus one half for the first slot set in only one; +0, +8 and +0xc 0 (the
// game's frame words). eax and ecx out, edx 0, xmm0 the count, xmm1 1 and xmm2 the half
void StreamMem_CountFree(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;  // 0028D150 sub esp, 0x18
    c.xmm[0] = X86Xmm{};  // 0028D153 xorps xmm0, xmm0
    c.ecx = R32(c.edx + 0x10u);  // 0028D156 mov ecx, [edx+0x10]
    LoadSS(c, 1, R32(0x83EB20u));  // 0028D159 movss xmm1, dword ptr [0x0083EB20]
    LoadSS(c, 2, R32(0x83EB24u));  // 0028D161 movss xmm2, dword ptr [0x0083EB24]
    Push(c, c.ebx);  // 0028D169 push ebx
    Push(c, c.esi);  // 0028D16A push esi
    c.eax = 0u;  // 0028D16B xor eax, eax
    ua = c.ecx; ub = 0x4u;
    Push(c, c.edi);  // 0028D170 push edi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0028D171 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0028D177 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0028D17D movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0028D183 movss [esp+0x20], xmm0
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 0028D189 mov byte ptr [esp+0x0F], 0x00
    if (int32_t(ua) < int32_t(ub)) goto loc_0028D2D4;  // 0028D18E jl 0x0028D2D4
    c.ecx = c.ecx + 0xFFFFFFFDu;  // 0028D194 add ecx, 0xFFFFFFFD
    Push(c, c.ebp);  // 0028D197 push ebp
    W32(c.esp + 0x14u, c.ecx);  // 0028D198 mov [esp+0x14], ecx
    c.ebp = 0x2u;  // 0028D19C mov ebp, 0x02
loc_0028D1A1:
    c.ecx = c.eax;  // 0028D1A1 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 0028D1A3 and ecx, 0x1F
    c.esi = 0x1u;  // 0028D1A6 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0028D1AB shl esi, cl
    c.ecx = c.eax;  // 0028D1AD mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028D1AF sar ecx, 0x05
    c.ebx = R32(c.edx + c.ecx * 4);  // 0028D1B2 mov ebx, [edx+ecx*4]
    c.edi = R32(c.edx + c.ecx * 4 + 0x8u);  // 0028D1B5 mov edi, [edx+ecx*4+0x08]
    SetLow8(c.ebx, ((c.esi & c.ebx) != 0) ? 1u : 0u);  // 0028D1BB setnz bl
    SetLow8(c.ecx, ((c.esi & c.edi) != 0) ? 1u : 0u);  // 0028D1C0 setnz cl
    if ((c.ebx & 0xFF) == 0) goto loc_0028D1D1;  // 0028D1C5 jz 0x0028D1D1
    if ((c.ecx & 0xFF) == 0) goto loc_0028D1D1;  // 0028D1C9 jz 0x0028D1D1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0028D1CB addss xmm0, xmm1
    goto loc_0028D1E6;  // 0028D1CF jmp 0x0028D1E6
loc_0028D1D1:
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.ebx & 0xFF));  // 0028D1D1 xor cl, bl
    if ((c.ecx & 0xFF) == 0) goto loc_0028D1E6;  // 0028D1D3 jz 0x0028D1E6
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x13u)));  // 0028D1D5 mov cl, byte ptr [esp+0x13]
    if ((c.ecx & 0xFF) != 0) goto loc_0028D1E6;  // 0028D1DB jnz 0x0028D1E6
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0028D1DD mov byte ptr [esp+0x13], 0x01
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0028D1E2 addss xmm0, xmm2
loc_0028D1E6:
    c.edi = c.ebp - 0x1u;  // 0028D1E6 lea edi, [ebp-0x01]
    c.ecx = c.edi;  // 0028D1E9 mov ecx, edi
    c.ecx = c.ecx & 0x1Fu;  // 0028D1EB and ecx, 0x1F
    c.esi = 0x1u;  // 0028D1EE mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0028D1F3 shl esi, cl
    c.ecx = c.edi;  // 0028D1F5 mov ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028D1F7 sar ecx, 0x05
    c.ebx = R32(c.edx + c.ecx * 4);  // 0028D1FA mov ebx, [edx+ecx*4]
    c.edi = R32(c.edx + c.ecx * 4 + 0x8u);  // 0028D1FD mov edi, [edx+ecx*4+0x08]
    SetLow8(c.ebx, ((c.esi & c.ebx) != 0) ? 1u : 0u);  // 0028D203 setnz bl
    SetLow8(c.ecx, ((c.esi & c.edi) != 0) ? 1u : 0u);  // 0028D208 setnz cl
    if ((c.ebx & 0xFF) == 0) goto loc_0028D219;  // 0028D20D jz 0x0028D219
    if ((c.ecx & 0xFF) == 0) goto loc_0028D219;  // 0028D211 jz 0x0028D219
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0028D213 addss xmm0, xmm1
    goto loc_0028D22E;  // 0028D217 jmp 0x0028D22E
loc_0028D219:
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.ebx & 0xFF));  // 0028D219 xor cl, bl
    if ((c.ecx & 0xFF) == 0) goto loc_0028D22E;  // 0028D21B jz 0x0028D22E
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x13u)));  // 0028D21D mov cl, byte ptr [esp+0x13]
    if ((c.ecx & 0xFF) != 0) goto loc_0028D22E;  // 0028D223 jnz 0x0028D22E
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0028D225 mov byte ptr [esp+0x13], 0x01
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0028D22A addss xmm0, xmm2
loc_0028D22E:
    c.ecx = c.ebp;  // 0028D22E mov ecx, ebp
    c.ecx = c.ecx & 0x1Fu;  // 0028D230 and ecx, 0x1F
    c.esi = 0x1u;  // 0028D233 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0028D238 shl esi, cl
    c.ecx = c.ebp;  // 0028D23A mov ecx, ebp
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028D23C sar ecx, 0x05
    c.ebx = R32(c.edx + c.ecx * 4);  // 0028D23F mov ebx, [edx+ecx*4]
    c.edi = R32(c.edx + c.ecx * 4 + 0x8u);  // 0028D242 mov edi, [edx+ecx*4+0x08]
    SetLow8(c.ebx, ((c.esi & c.ebx) != 0) ? 1u : 0u);  // 0028D248 setnz bl
    SetLow8(c.ecx, ((c.esi & c.edi) != 0) ? 1u : 0u);  // 0028D24D setnz cl
    if ((c.ebx & 0xFF) == 0) goto loc_0028D25E;  // 0028D252 jz 0x0028D25E
    if ((c.ecx & 0xFF) == 0) goto loc_0028D25E;  // 0028D256 jz 0x0028D25E
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0028D258 addss xmm0, xmm1
    goto loc_0028D273;  // 0028D25C jmp 0x0028D273
loc_0028D25E:
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.ebx & 0xFF));  // 0028D25E xor cl, bl
    if ((c.ecx & 0xFF) == 0) goto loc_0028D273;  // 0028D260 jz 0x0028D273
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x13u)));  // 0028D262 mov cl, byte ptr [esp+0x13]
    if ((c.ecx & 0xFF) != 0) goto loc_0028D273;  // 0028D268 jnz 0x0028D273
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0028D26A mov byte ptr [esp+0x13], 0x01
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0028D26F addss xmm0, xmm2
loc_0028D273:
    c.edi = c.ebp + 0x1u;  // 0028D273 lea edi, [ebp+0x01]
    c.ecx = c.edi;  // 0028D276 mov ecx, edi
    c.ecx = c.ecx & 0x1Fu;  // 0028D278 and ecx, 0x1F
    c.esi = 0x1u;  // 0028D27B mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0028D280 shl esi, cl
    c.ecx = c.edi;  // 0028D282 mov ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028D284 sar ecx, 0x05
    c.ebx = R32(c.edx + c.ecx * 4);  // 0028D287 mov ebx, [edx+ecx*4]
    c.edi = R32(c.edx + c.ecx * 4 + 0x8u);  // 0028D28A mov edi, [edx+ecx*4+0x08]
    SetLow8(c.ebx, ((c.esi & c.ebx) != 0) ? 1u : 0u);  // 0028D290 setnz bl
    SetLow8(c.ecx, ((c.esi & c.edi) != 0) ? 1u : 0u);  // 0028D295 setnz cl
    if ((c.ebx & 0xFF) == 0) goto loc_0028D2A6;  // 0028D29A jz 0x0028D2A6
    if ((c.ecx & 0xFF) == 0) goto loc_0028D2A6;  // 0028D29E jz 0x0028D2A6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0028D2A0 addss xmm0, xmm1
    goto loc_0028D2BB;  // 0028D2A4 jmp 0x0028D2BB
loc_0028D2A6:
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.ebx & 0xFF));  // 0028D2A6 xor cl, bl
    if ((c.ecx & 0xFF) == 0) goto loc_0028D2BB;  // 0028D2A8 jz 0x0028D2BB
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x13u)));  // 0028D2AA mov cl, byte ptr [esp+0x13]
    if ((c.ecx & 0xFF) != 0) goto loc_0028D2BB;  // 0028D2B0 jnz 0x0028D2BB
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0028D2B2 mov byte ptr [esp+0x13], 0x01
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0028D2B7 addss xmm0, xmm2
loc_0028D2BB:
    c.ecx = R32(c.esp + 0x14u);  // 0028D2BB mov ecx, [esp+0x14]
    c.eax = c.eax + 0x4u;  // 0028D2BF add eax, 0x04
    c.ebp = c.ebp + 0x4u;  // 0028D2C2 add ebp, 0x04
    if (c.eax < c.ecx) goto loc_0028D1A1;  // 0028D2C7 jb 0x0028D1A1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0028D2CD movss [esp+0x1C], xmm0
    c.ebp = Pop(c);  // 0028D2D3 pop ebp
loc_0028D2D4:
    if (c.eax >= R32(c.edx + 0x10u)) goto loc_0028D333;  // 0028D2D7 jnb 0x0028D333
    // 0028D2D9 lea esp, [esp] (filler)
loc_0028D2E0:
    c.ecx = c.eax;  // 0028D2E0 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 0028D2E2 and ecx, 0x1F
    c.esi = 0x1u;  // 0028D2E5 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0028D2EA shl esi, cl
    c.ecx = c.eax;  // 0028D2EC mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028D2EE sar ecx, 0x05
    c.ebx = R32(c.edx + c.ecx * 4);  // 0028D2F1 mov ebx, [edx+ecx*4]
    c.edi = R32(c.edx + c.ecx * 4 + 0x8u);  // 0028D2F4 mov edi, [edx+ecx*4+0x08]
    SetLow8(c.ebx, ((c.esi & c.ebx) != 0) ? 1u : 0u);  // 0028D2FA setnz bl
    SetLow8(c.ecx, ((c.esi & c.edi) != 0) ? 1u : 0u);  // 0028D2FF setnz cl
    if ((c.ebx & 0xFF) == 0) goto loc_0028D310;  // 0028D304 jz 0x0028D310
    if ((c.ecx & 0xFF) == 0) goto loc_0028D310;  // 0028D308 jz 0x0028D310
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0028D30A addss xmm0, xmm1
    goto loc_0028D325;  // 0028D30E jmp 0x0028D325
loc_0028D310:
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.ebx & 0xFF));  // 0028D310 xor cl, bl
    if ((c.ecx & 0xFF) == 0) goto loc_0028D325;  // 0028D312 jz 0x0028D325
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0xFu)));  // 0028D314 mov cl, byte ptr [esp+0x0F]
    if ((c.ecx & 0xFF) != 0) goto loc_0028D325;  // 0028D31A jnz 0x0028D325
    W8(c.esp + 0xFu, uint8_t(0x1u));  // 0028D31C mov byte ptr [esp+0x0F], 0x01
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0028D321 addss xmm0, xmm2
loc_0028D325:
    c.ecx = R32(c.edx + 0x10u);  // 0028D325 mov ecx, [edx+0x10]
    c.eax = c.eax + 1u;  // 0028D328 inc eax
    if (c.eax < c.ecx) goto loc_0028D2E0;  // 0028D32B jb 0x0028D2E0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0028D32D movss [esp+0x18], xmm0
loc_0028D333:
    c.eax = R32(c.esp + 0x28u);  // 0028D333 mov eax, [esp+0x28]
    c.edx = R32(c.esp + 0x14u);  // 0028D337 mov edx, [esp+0x14]
    c.ecx = c.eax;  // 0028D33B mov ecx, eax
    W32(c.ecx, c.edx);  // 0028D33D mov [ecx], edx
    c.edx = R32(c.esp + 0x18u);  // 0028D33F mov edx, [esp+0x18]
    W32(c.ecx + 0x4u, c.edx);  // 0028D343 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0028D346 mov edx, [esp+0x1C]
    c.edi = Pop(c);  // 0028D34A pop edi
    W32(c.ecx + 0x8u, c.edx);  // 0028D34B mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0028D34E mov edx, [esp+0x1C]
    c.esi = Pop(c);  // 0028D352 pop esi
    W32(c.ecx + 0xCu, c.edx);  // 0028D353 mov [ecx+0x0C], edx
    c.ebx = Pop(c);  // 0028D356 pop ebx
    c.esp = c.esp + 0x18u;  // 0028D357 add esp, 0x18
    return Ret(c, 0x4);  // 0028D35A ret 0x04
}

// StreamMem_GetBlock (0028D390)
// StreamMem_GetBlock: the n-th block of the stream memory (mem: slot size +0x14, base +0x18, count +0x10; bits in edi:
// sets +0 and +8): counting first the slots set in both sets, then those set in only one; past them all the count
// itself is taken. out gets its address (base + slot * size, plus half a slot when the first set's bit is clear) and
// its size (halved when only one set has the bit). The n argument's slot keeps the half offset. eax out, ecx the
// halving shift, edx the address
void StreamMem_GetBlock(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0028D390 mov eax, [esp+0x04]
    c.eax = R32(c.eax + 0x10u);  // 0028D394 mov eax, [eax+0x10]
    Push(c, c.ebx);  // 0028D397 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 0028D398 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 0028D39C push ebp
    Push(c, c.esi);  // 0028D39D push esi
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0028D39E or ebp, 0xFFFFFFFF
    c.esi = 0u;  // 0028D3A1 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_0028D3D6;  // 0028D3A5 jbe 0x0028D3D6
    goto loc_0028D3B0;  // 0028D3A7 jmp 0x0028D3B0
loc_0028D3B0:
    c.ecx = c.esi;  // 0028D3B0 mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 0028D3B2 and ecx, 0x1F
    c.edx = 0x1u;  // 0028D3B5 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0028D3BA shl edx, cl
    c.ecx = c.esi;  // 0028D3BC mov ecx, esi
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028D3BE sar ecx, 0x05
    if ((R32(c.edi + c.ecx * 4) & c.edx) == 0) goto loc_0028D3D1;  // 0028D3C4 jz 0x0028D3D1
    if ((R32(c.edi + c.ecx * 4 + 0x8u) & c.edx) == 0) goto loc_0028D3D1;  // 0028D3CA jz 0x0028D3D1
    c.ebp = c.ebp + 1u;  // 0028D3CC inc ebp
    if (c.ebp == c.ebx) goto loc_0028D412;  // 0028D3CF jz 0x0028D412
loc_0028D3D1:
    c.esi = c.esi + 1u;  // 0028D3D1 inc esi
    if (c.esi < c.eax) goto loc_0028D3B0;  // 0028D3D4 jb 0x0028D3B0
loc_0028D3D6:
    c.esi = 0u;  // 0028D3D6 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_0028D414;  // 0028D3DA jbe 0x0028D414
    // 0028D3DC lea esp, [esp] (filler)
loc_0028D3E0:
    c.ecx = c.esi;  // 0028D3E0 mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 0028D3E2 and ecx, 0x1F
    c.edx = 0x1u;  // 0028D3E5 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0028D3EA shl edx, cl
    c.ecx = c.esi;  // 0028D3EC mov ecx, esi
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028D3EE sar ecx, 0x05
    SetLow8(c.ebx, ((R32(c.edi + c.ecx * 4 + 0x8u) & c.edx) != 0) ? 1u : 0u);  // 0028D3F5 setnz bl
    SetLow8(c.ecx, ((R32(c.edi + c.ecx * 4) & c.edx) != 0) ? 1u : 0u);  // 0028D3FB setnz cl
    SetLow8(c.ebx, (c.ebx & 0xFF) ^ (c.ecx & 0xFF));  // 0028D3FE xor bl, cl
    if ((c.ebx & 0xFF) != 0) {  // 0028D400 jz 0x0028D40B
        c.ecx = R32(c.esp + 0x18u);  // 0028D402 mov ecx, [esp+0x18]
        c.ebp = c.ebp + 1u;  // 0028D406 inc ebp
        if (c.ebp == c.ecx) goto loc_0028D412;  // 0028D409 jz 0x0028D412
    }
    c.esi = c.esi + 1u;  // 0028D40B inc esi
    if (c.esi < c.eax) goto loc_0028D3E0;  // 0028D40E jb 0x0028D3E0
    goto loc_0028D414;  // 0028D410 jmp 0x0028D414
loc_0028D412:
    c.ebp = c.esi;  // 0028D412 mov ebp, esi
loc_0028D414:
    c.ecx = c.ebp;  // 0028D414 mov ecx, ebp
    c.ecx = c.ecx & 0x1Fu;  // 0028D416 and ecx, 0x1F
    c.ebx = 0x1u;  // 0028D419 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 0028D41E shl ebx, cl
    c.ecx = c.ebp;  // 0028D420 mov ecx, ebp
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028D422 sar ecx, 0x05
    c.eax = R32(c.edi + c.ecx * 4);  // 0028D425 mov eax, [edi+ecx*4]
    c.eax = c.eax & c.ebx;  // 0028D428 and eax, ebx
    if (c.eax != 0) {  // 0028D42A jz 0x0028D436
        W32(c.esp + 0x18u, 0x0u);  // 0028D42C mov dword ptr [esp+0x18], 0x00
        goto loc_0028D443;  // 0028D434 jmp 0x0028D443
    }
    c.edx = R32(c.esp + 0x10u);  // 0028D436 mov edx, [esp+0x10]
    c.edx = R32(c.edx + 0x14u);  // 0028D43A mov edx, [edx+0x14]
    c.edx = c.edx >> 1u;  // 0028D43D shr edx, 0x01
    W32(c.esp + 0x18u, c.edx);  // 0028D43F mov [esp+0x18], edx
loc_0028D443:
    c.edx = R32(c.esp + 0x10u);  // 0028D443 mov edx, [esp+0x10]
    c.esi = R32(c.edx + 0x14u);  // 0028D447 mov esi, [edx+0x14]
    c.edx = c.esi;  // 0028D44A mov edx, esi
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(c.ebp));  // 0028D44C imul edx, ebp
    c.ebp = R32(c.esp + 0x10u);  // 0028D44F mov ebp, [esp+0x10]
    c.edx = c.edx + R32(c.ebp + 0x18u);  // 0028D453 add edx, [ebp+0x18]
    c.edx = c.edx + R32(c.esp + 0x18u);  // 0028D456 add edx, [esp+0x18]
    SetLow8(c.ecx, ((R32(c.edi + c.ecx * 4 + 0x8u) & c.ebx) != 0) ? 1u : 0u);  // 0028D45E setnz cl
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0028D463 setnz al
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0028D466 xor cl, al
    c.eax = R32(c.esp + 0x14u);  // 0028D468 mov eax, [esp+0x14]
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 0028D46C neg cl
    ua = (c.ecx & 0xFF);
    W32(c.eax, c.edx);  // 0028D46E mov [eax], edx
    c.ecx = ua != 0 ? 0xFFFFFFFFu : 0u;  // 0028D470 sbb ecx, ecx
    c.ecx = 0u - c.ecx;  // 0028D472 neg ecx
    c.esi = c.esi >> (c.ecx & 31);  // 0028D474 shr esi, cl
    W32(c.eax + 0x4u, c.esi);  // 0028D476 mov [eax+0x04], esi
    c.esi = Pop(c);  // 0028D479 pop esi
    c.ebp = Pop(c);  // 0028D47A pop ebp
    c.ebx = Pop(c);  // 0028D47B pop ebx
    return Ret(c, 0xC);  // 0028D47C ret 0x0C
}

// StreamMem_CountUsed (0028D480)
// StreamMem_CountUsed: the stream memory's slots (count +0x10) whose bit is set in either of the two bit sets at bits
// (+0 and +8); ecx the last word index and edx the last bit, as the game leaves them
void StreamMem_CountUsed(X86Context& c) {
    Push(c, c.ebx);  // 0028D480 push ebx
    c.ebx = R32(c.ecx + 0x10u);  // 0028D481 mov ebx, [ecx+0x10]
    Push(c, c.esi);  // 0028D484 push esi
    c.eax = 0u;  // 0028D485 xor eax, eax
    c.esi = 0u;  // 0028D487 xor esi, esi
    if (int32_t(c.ebx) == 0) goto loc_0028D4B2;  // 0028D48B jbe 0x0028D4B2
    // 0028D48D lea ecx, [ecx] (filler)
loc_0028D490:
    c.ecx = c.esi;  // 0028D490 mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 0028D492 and ecx, 0x1F
    c.edx = 0x1u;  // 0028D495 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0028D49A shl edx, cl
    c.ecx = c.esi;  // 0028D49C mov ecx, esi
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028D49E sar ecx, 0x05
    if ((R32(c.edi + c.ecx * 4) & c.edx) == 0) {  // 0028D4A4 jnz 0x0028D4AC
        if ((R32(c.edi + c.ecx * 4 + 0x8u) & c.edx) == 0) goto loc_0028D4AD;  // 0028D4AA jz 0x0028D4AD
    }
    c.eax = c.eax + 1u;  // 0028D4AC inc eax
loc_0028D4AD:
    c.esi = c.esi + 1u;  // 0028D4AD inc esi
    if (c.esi < c.ebx) goto loc_0028D490;  // 0028D4B0 jb 0x0028D490
loc_0028D4B2:
    c.esi = Pop(c);  // 0028D4B2 pop esi
    c.ebx = Pop(c);  // 0028D4B3 pop ebx
    return Ret(c);  // 0028D4B4 ret
}

// StreamMem_MoveSlots (0028D4C0)
// StreamMem_MoveSlots: slots moved from one stream memory's bit sets (edx: +0, +8) to another's (dst; its slot count
// +0x10): with n -1 all of them, else only the n-th counted; first the slots set in both sets (both bits moved), and
// when none of those was the one, the slots set in only one (that bit moved). The flag of a move, then each slot's
// second bit, is kept in the low byte of dst's own argument slot as the game does. eax as the game leaves it, ecx the
// count (the frame slot pushed as ecx)
void StreamMem_MoveSlots(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0028D4C0 push ecx
    Push(c, c.ebx);  // 0028D4C1 push ebx
    Push(c, c.ebp);  // 0028D4C2 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0028D4C3 mov ebp, [esp+0x10]
    c.eax = R32(c.ebp + 0x10u);  // 0028D4C7 mov eax, [ebp+0x10]
    Push(c, c.esi);  // 0028D4CA push esi
    Push(c, c.edi);  // 0028D4CB push edi
    c.edi = 0u;  // 0028D4CC xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.edi);  // 0028D4D0 mov [esp+0x10], edi
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0028D4D4 mov byte ptr [esp+0x18], 0x00
    if (ua <= ub) goto loc_0028D556;  // 0028D4D9 jbe 0x0028D556
    goto loc_0028D4E0;  // 0028D4DB jmp 0x0028D4E0
loc_0028D4E0:
    c.ecx = c.edi;  // 0028D4E0 mov ecx, edi
    c.ecx = c.ecx & 0x1Fu;  // 0028D4E2 and ecx, 0x1F
    c.esi = 0x1u;  // 0028D4E5 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0028D4EA shl esi, cl
    c.eax = c.edi;  // 0028D4EC mov eax, edi
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0028D4EE sar eax, 0x05
    c.ecx = R32(c.edx + c.eax * 4);  // 0028D4F1 mov ecx, [edx+eax*4]
    c.ebx = R32(c.edx + c.eax * 4 + 0x8u);  // 0028D4F4 mov ebx, [edx+eax*4+0x08]
    SetLow8(c.ecx, ((c.esi & c.ecx) != 0) ? 1u : 0u);  // 0028D4FA setnz cl
    SetLow8(c.ebx, ((c.esi & c.ebx) != 0) ? 1u : 0u);  // 0028D4FF setnz bl
    if ((c.ecx & 0xFF) == 0) goto loc_0028D53D;  // 0028D504 jz 0x0028D53D
    if ((c.ebx & 0xFF) == 0) goto loc_0028D53D;  // 0028D508 jz 0x0028D53D
    c.ebx = R32(c.esp + 0x1Cu);  // 0028D50A mov ebx, [esp+0x1C]
    if (c.ebx != 0xFFFFFFFFu) {  // 0028D511 jz 0x0028D519
        if (R32(c.esp + 0x10u) != c.ebx) goto loc_0028D537;  // 0028D517 jnz 0x0028D537
    }
    c.ecx = c.esi;  // 0028D519 mov ecx, esi
    c.ecx = ~c.ecx;  // 0028D51B not ecx
    W32(c.edx + c.eax * 4, R32(c.edx + c.eax * 4) & c.ecx);  // 0028D51D and [edx+eax*4], ecx
    W32(c.ebp + c.eax * 4, R32(c.ebp + c.eax * 4) | c.esi);  // 0028D520 or [ebp+eax*4], esi
    W32(c.edx + c.eax * 4 + 0x8u, R32(c.edx + c.eax * 4 + 0x8u) & c.ecx);  // 0028D524 and [edx+eax*4+0x08], ecx
    c.ecx = R32(c.ebp + c.eax * 4 + 0x8u);  // 0028D528 mov ecx, [ebp+eax*4+0x08]
    c.ecx = c.ecx | c.esi;  // 0028D52C or ecx, esi
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 0028D52E mov byte ptr [esp+0x18], 0x01
    W32(c.ebp + c.eax * 4 + 0x8u, c.ecx);  // 0028D533 mov [ebp+eax*4+0x08], ecx
loc_0028D537:
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 0028D537 inc [esp+0x10]
    goto loc_0028D541;  // 0028D53B jmp 0x0028D541
loc_0028D53D:
    c.ebx = R32(c.esp + 0x1Cu);  // 0028D53D mov ebx, [esp+0x1C]
loc_0028D541:
    c.eax = R32(c.ebp + 0x10u);  // 0028D541 mov eax, [ebp+0x10]
    c.edi = c.edi + 1u;  // 0028D544 inc edi
    if (c.edi < c.eax) goto loc_0028D4E0;  // 0028D547 jb 0x0028D4E0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 0028D549 mov al, byte ptr [esp+0x18]
    if ((c.eax & 0xFF) == 0) goto loc_0028D556;  // 0028D54F jz 0x0028D556
    if (c.ebx != 0xFFFFFFFFu) goto loc_0028D5D3;  // 0028D554 jnz 0x0028D5D3
loc_0028D556:
    c.eax = R32(c.ebp + 0x10u);  // 0028D556 mov eax, [ebp+0x10]
    c.ebx = 0u;  // 0028D559 xor ebx, ebx
    if (int32_t(c.eax) == 0) goto loc_0028D5D3;  // 0028D55D jbe 0x0028D5D3
loc_0028D560:
    c.ecx = c.ebx;  // 0028D560 mov ecx, ebx
    c.ecx = c.ecx & 0x1Fu;  // 0028D562 and ecx, 0x1F
    c.edi = 0x1u;  // 0028D565 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0028D56A shl edi, cl
    c.esi = c.ebx;  // 0028D56C mov esi, ebx
    c.esi = uint32_t(int32_t(c.esi) >> 5u);  // 0028D56E sar esi, 0x05
    c.eax = R32(c.edx + c.esi * 4);  // 0028D571 mov eax, [edx+esi*4]
    c.ecx = R32(c.edx + c.esi * 4 + 0x8u);  // 0028D574 mov ecx, [edx+esi*4+0x08]
    SetLow8(c.eax, ((c.edi & c.eax) != 0) ? 1u : 0u);  // 0028D57A setnz al
    SetLow8(c.ecx, ((c.edi & c.ecx) != 0) ? 1u : 0u);  // 0028D57F setnz cl
    W8(c.esp + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0028D582 mov byte ptr [esp+0x18], cl
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0028D586 xor cl, al
    if ((c.ecx & 0xFF) == 0) goto loc_0028D5CB;  // 0028D588 jz 0x0028D5CB
    c.ecx = R32(c.esp + 0x1Cu);  // 0028D58A mov ecx, [esp+0x1C]
    if (c.ecx != 0xFFFFFFFFu) {  // 0028D591 jz 0x0028D599
        if (R32(c.esp + 0x10u) != c.ecx) goto loc_0028D5C7;  // 0028D597 jnz 0x0028D5C7
    }
    if ((c.eax & 0xFF) != 0) {  // 0028D59B jz 0x0028D5AD
        c.ecx = R32(c.edx + c.esi * 4);  // 0028D59D mov ecx, [edx+esi*4]
        c.eax = c.edi;  // 0028D5A0 mov eax, edi
        c.eax = ~c.eax;  // 0028D5A2 not eax
        c.ecx = c.ecx & c.eax;  // 0028D5A4 and ecx, eax
        W32(c.edx + c.esi * 4, c.ecx);  // 0028D5A6 mov [edx+esi*4], ecx
        W32(c.ebp + c.esi * 4, R32(c.ebp + c.esi * 4) | c.edi);  // 0028D5A9 or [ebp+esi*4], edi
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 0028D5AD mov al, byte ptr [esp+0x18]
    if ((c.eax & 0xFF) == 0) goto loc_0028D5C7;  // 0028D5B3 jz 0x0028D5C7
    c.eax = R32(c.edx + c.esi * 4 + 0x8u);  // 0028D5B5 mov eax, [edx+esi*4+0x08]
    c.ecx = c.edi;  // 0028D5B9 mov ecx, edi
    c.ecx = ~c.ecx;  // 0028D5BB not ecx
    c.eax = c.eax & c.ecx;  // 0028D5BD and eax, ecx
    W32(c.edx + c.esi * 4 + 0x8u, c.eax);  // 0028D5BF mov [edx+esi*4+0x08], eax
    W32(c.ebp + c.esi * 4 + 0x8u, R32(c.ebp + c.esi * 4 + 0x8u) | c.edi);  // 0028D5C3 or [ebp+esi*4+0x08], edi
loc_0028D5C7:
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 0028D5C7 inc [esp+0x10]
loc_0028D5CB:
    c.eax = R32(c.ebp + 0x10u);  // 0028D5CB mov eax, [ebp+0x10]
    c.ebx = c.ebx + 1u;  // 0028D5CE inc ebx
    if (c.ebx < c.eax) goto loc_0028D560;  // 0028D5D1 jb 0x0028D560
loc_0028D5D3:
    c.edi = Pop(c);  // 0028D5D3 pop edi
    c.esi = Pop(c);  // 0028D5D4 pop esi
    c.ebp = Pop(c);  // 0028D5D5 pop ebp
    c.ebx = Pop(c);  // 0028D5D6 pop ebx
    c.ecx = Pop(c);  // 0028D5D7 pop ecx
    return Ret(c, 0x8);  // 0028D5D8 ret 0x08
}

// MemContext_PopSaved (0028D840): unless the saved context is -1: the saved byte restored to 0x95F5D0 and on into
// MemContext_Pop (in: EAX)
void MemContext_PopSaved(X86Context& c) {
    if (R32(c.eax) != 0xFFFFFFFFu) {  // 0028D843 jz 0x0028D85F
        SetLow8(c.eax, uint32_t(R8(c.eax + 0x4u)));  // 0028D845 mov al, byte ptr [eax+0x04]
        c.edx = R32(0x95F638u);  // 0028D848 mov edx, [0x0095F638]
        W8(0x95F5D1u, uint8_t(0x0u));  // 0028D84E mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t((c.eax & 0xFF)));  // 0028D855 mov byte ptr [0x0095F5D0], al
        return Jump(c, 0x0028C690);  // 0028D85A jmp 0x0028C690
    }
    return Ret(c);  // 0028D85F ret
}

// MemContext_AddFreeBlock (0028D860)
// MemContext_AddFreeBlock: a block handed to the context's free list (0x28c1c0, which may make a block record but answers 0);
// the record made is linked after the context's last block record (+0x490 the next) when there is one. The answer the
// new record (eax)
void MemContext_AddFreeBlock(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0028D860 push esi
    c.esi = c.eax;  // 0028D861 mov esi, eax
    c.eax = R32(c.esi + 0x8Cu);  // 0028D863 mov eax, [esi+0x8C]
    ua = c.eax;
    Push(c, c.edi);  // 0028D86B push edi
    if (ua != 0) {  // 0028D86C jz 0x0028D882
        c.eax = c.eax - 1u;  // 0028D86E dec eax
        c.ecx = 0u;  // 0028D86F xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0028D873 setle cl
        c.ecx = c.ecx - 1u;  // 0028D876 dec ecx
        c.eax = c.eax & c.ecx;  // 0028D877 and eax, ecx
        c.edi = R32(c.esi + c.eax * 4 + 0x90u);  // 0028D879 mov edi, [esi+eax*4+0x90]
        goto loc_0028D884;  // 0028D880 jmp 0x0028D884
    }
    c.edi = 0u;  // 0028D882 xor edi, edi
loc_0028D884:
    c.eax = R32(c.esp + 0xCu);  // 0028D884 mov eax, [esp+0x0C]
    Push(c, c.edx);  // 0028D888 push edx
    CallAt(c, 0x0028C1C0, 0x0028D88E);  // 0028D889 call 0x0028C1C0
    if (c.eax == 0) goto loc_0028D8A8;  // 0028D890 jz 0x0028D8A8
    if (c.edi == 0) goto loc_0028D8A8;  // 0028D894 jz 0x0028D8A8
    c.ecx = R32(c.edi + 0x490u);  // 0028D896 mov ecx, [edi+0x490]
    W32(c.eax + 0x490u, c.ecx);  // 0028D89C mov [eax+0x490], ecx
    W32(c.edi + 0x490u, c.eax);  // 0028D8A2 mov [edi+0x490], eax
loc_0028D8A8:
    c.edi = Pop(c);  // 0028D8A8 pop edi
    c.esi = Pop(c);  // 0028D8A9 pop esi
    return Ret(c, 0x4);  // 0028D8AA ret 0x04
}

// Stream_MoveZoneToHeap (0028D8D0): a zone (ebx+0x7C) copied into a new 16-aligned block (Heap_Alloc16) unrelocated
// and relocated there (Stream_UnrelocateZone, Stream_RelocateZone), the flag at 0x95F610 cleared (in: EBX)
void Stream_MoveZoneToHeap(X86Context& c) {
    c.eax = R32(c.ebx + 0x7Cu);  // 0028D8D0 mov eax, [ebx+0x7C]
    c.eax = R32(c.eax + 0x10u);  // 0028D8D3 mov eax, [eax+0x10]
    Push(c, c.ebp);  // 0028D8D6 push ebp
    Push(c, c.esi);  // 0028D8D7 push esi
    Push(c, c.edi);  // 0028D8D8 push edi
    Push(c, c.eax);  // 0028D8D9 push eax
    CallAt(c, 0x00042C30, 0x0028D8DF);  // 0028D8DA call 0x00042C30
    c.esi = R32(c.ebx + 0x7Cu);  // 0028D8DF mov esi, [ebx+0x7C]
    c.esp = c.esp + 0x4u;  // 0028D8E2 add esp, 0x04
    c.ebp = c.eax;  // 0028D8E5 mov ebp, eax
    CallAt(c, 0x00024B90, 0x0028D8EC);  // 0028D8E7 call 0x00024B90
    c.esi = R32(c.ebx + 0x7Cu);  // 0028D8EC mov esi, [ebx+0x7C]
    c.ecx = R32(c.esi + 0x10u);  // 0028D8EF mov ecx, [esi+0x10]
    c.edx = c.ecx;  // 0028D8F2 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 0028D8F4 shr ecx, 0x02
    c.edi = c.ebp;  // 0028D8F7 mov edi, ebp
    x86_rep_movs(c, kernel::g_base, 4);  // 0028D8F9 rep movsd
    c.ecx = c.edx;  // 0028D8FB mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0028D8FD and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0028D900 rep movsb
    Push(c, 0x1u);  // 0028D902 push 0x01
    c.edx = c.ebp;  // 0028D904 mov edx, ebp
    W8(0x95F610u, uint8_t(0x0u));  // 0028D906 mov byte ptr [0x0095F610], 0x00
    W32(c.ebx + 0x84u, c.ebp);  // 0028D90D mov [ebx+0x84], ebp
    W32(c.ebx + 0x7Cu, c.ebp);  // 0028D913 mov [ebx+0x7C], ebp
    CallAt(c, 0x00024C10, 0x0028D91B);  // 0028D916 call 0x00024C10
    c.edi = Pop(c);  // 0028D91B pop edi
    c.esi = Pop(c);  // 0028D91C pop esi
    c.ebp = Pop(c);  // 0028D91D pop ebp
    return Ret(c);  // 0028D91E ret
}

// MemContext_GetCount (0028DFD0): +0x10 of the current context's (+0x34) record edx (in: EDX)
void MemContext_GetCount(X86Context& c) {
    c.eax = R32(0x95F638u);  // 0028DFD0 mov eax, [0x0095F638]
    c.ecx = R32(c.eax + 0x34u);  // 0028DFD5 mov ecx, [eax+0x34]
    c.eax = R32(c.edx + c.ecx * 4 + 0x4u);  // 0028DFD8 mov eax, [edx+ecx*4+0x04]
    c.eax = R32(c.eax + 0x10u);  // 0028DFDC mov eax, [eax+0x10]
    return Ret(c);  // 0028DFDF ret
}

// MemContext_GetEntry (0028DFE0): entry ecx (0 when out of range) of the current context's record (argument) (ret 4)
// (in: ECX)
void MemContext_GetEntry(X86Context& c) {
    c.eax = R32(0x95F638u);  // 0028DFE0 mov eax, [0x0095F638]
    c.edx = R32(c.eax + 0x34u);  // 0028DFE5 mov edx, [eax+0x34]
    c.eax = R32(c.esp + 0x4u);  // 0028DFE8 mov eax, [esp+0x04]
    c.eax = R32(c.eax + c.edx * 4 + 0x4u);  // 0028DFEC mov eax, [eax+edx*4+0x04]
    c.edx = R32(c.eax + 0x10u);  // 0028DFF0 mov edx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 0028DFF3 add eax, 0x10
    if (c.ecx >= c.edx) {  // 0028DFF8 jb 0x0028E005
        c.edx = R32(c.eax + 0x4u);  // 0028DFFA mov edx, [eax+0x04]
        c.ecx = 0u;  // 0028DFFD xor ecx, ecx
        c.eax = R32(c.edx + c.ecx * 4);  // 0028DFFF mov eax, [edx+ecx*4]
        return Ret(c, 0x4);  // 0028E002 ret 0x04
    }
    c.eax = R32(c.eax + 0x4u);  // 0028E005 mov eax, [eax+0x04]
    c.eax = R32(c.eax + c.ecx * 4);  // 0028E008 mov eax, [eax+ecx*4]
    return Ret(c, 0x4);  // 0028E00B ret 0x04
}

// Res_DestructWithCommand_28E010 (0028E010): the command 0x838320 removed (Cmd_RemoveCommand) and the resource (esi)
// destructed (ResourceManager_Destruct) (in: ESI)
void Res_DestructWithCommand_28E010(X86Context& c) {
    Push(c, 0x838320u);  // 0028E010 push 0x838320
    W32(c.esi, 0x838214u);  // 0028E015 mov dword ptr [esi], 0x838214
    CallAt(c, 0x002B1DC0, 0x0028E020);  // 0028E01B call 0x002B1DC0
    c.esp = c.esp + 0x4u;  // 0028E020 add esp, 0x04
    W32(c.esi, 0x838308u);  // 0028E023 mov dword ptr [esi], 0x838308
    c.ecx = c.esi;  // 0028E029 mov ecx, esi
    return Jump(c, 0x0028D7D0);  // 0028E02B jmp 0x0028D7D0
}

// CallScratch_0028E030 (0028E030)
// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them (the
// caller's ebx, esi, edi, ebp and esp kept)
void CallScratch_0028E030(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0028E030 mov eax, [esp+0x08]
    c.ecx = R32(0x95F638u);  // 0028E034 mov ecx, [0x0095F638]
    return Jump(c, 0x0028CBD0);  // 0028E03A jmp 0x0028CBD0
}

// TransformPoint (00294470): the point (argument) through the axis at eax plus its origin +0x24, into edx (in: EAX,
// EDX)
void TransformPoint(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00294470 mov ecx, [esp+0x04]
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 00294474 movss xmm0, dword ptr [eax+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 00294479 mulss xmm0, [ecx+0x04]
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 0029447E movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 00294483 mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294488 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx));  // 0029448C movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00294490 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294494 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x24u));  // 00294498 addss xmm0, [eax+0x24]
    W32(c.edx, c.xmm[0].u[0]);  // 0029449D movss [edx], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002944A1 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 002944A6 mulss xmm0, [ecx]
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 002944AA movss xmm1, dword ptr [eax+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 002944AF mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002944B4 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 002944B8 movss xmm1, dword ptr [eax+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 002944BD mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002944C2 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x28u));  // 002944C6 addss xmm0, [eax+0x28]
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 002944CB movss [edx+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002944D0 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 002944D5 mulss xmm0, [ecx]
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 002944D9 movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 002944DE mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002944E3 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 002944E7 movss xmm1, dword ptr [eax+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 002944EC mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002944F1 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x2Cu));  // 002944F5 addss xmm0, [eax+0x2C]
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 002944FA movss [edx+0x08], xmm0
    return Ret(c);  // 002944FF ret
}

// Range_Init (00296070): the record at eax: ecx at +8, the two arguments at +0xC and +0x10, the rest zero (ret 8)
// (in: EAX, ECX)
void Range_Init(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 00296070 mov edx, [esp+0x04]
    W32(c.eax + 0x8u, c.ecx);  // 00296074 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x8u);  // 00296077 mov ecx, [esp+0x08]
    W32(c.eax, 0x0u);  // 0029607B mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 00296081 mov dword ptr [eax+0x04], 0x00
    W32(c.eax + 0xCu, c.edx);  // 00296088 mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.ecx);  // 0029608B mov [eax+0x10], ecx
    return Ret(c, 0x8);  // 0029608E ret 0x08
}

// NameMap_Lookup (00296610): the value of key (argument) in map eax of the table at ecx (UintMap_Find, index into
// +0x14, 0 when out of range), 0 when missing (ret 4) (in: EAX, ECX)
void NameMap_Lookup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 00296613 push esi
    if (ua == ub) goto loc_00296643;  // 00296614 jz 0x00296643
    c.esi = R32(c.ecx + c.eax * 4 + 0x4u);  // 00296616 mov esi, [ecx+eax*4+0x04]
    if (c.esi == 0) goto loc_00296643;  // 0029661C jz 0x00296643
    c.edx = c.esp + 0x8u;  // 0029661E lea edx, [esp+0x08]
    Push(c, c.edx);  // 00296622 push edx
    c.eax = c.esi + 0x8u;  // 00296623 lea eax, [esi+0x08]
    Push(c, c.eax);  // 00296626 push eax
    CallAt(c, 0x000231F0, 0x0029662C);  // 00296627 call 0x000231F0
    if (c.eax == 0) goto loc_00296643;  // 0029662E jz 0x00296643
    c.eax = R32(c.eax);  // 00296630 mov eax, [eax]
    if (c.eax >= R32(c.esi + 0x10u)) {  // 00296635 jb 0x00296639
        c.eax = 0u;  // 00296637 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x14u);  // 00296639 mov ecx, [esi+0x14]
    c.eax = R32(c.ecx + c.eax * 4);  // 0029663C mov eax, [ecx+eax*4]
    c.esi = Pop(c);  // 0029663F pop esi
    return Ret(c, 0x4);  // 00296640 ret 0x04
loc_00296643:
    c.eax = 0u;  // 00296643 xor eax, eax
    c.esi = Pop(c);  // 00296645 pop esi
    return Ret(c, 0x4);  // 00296646 ret 0x04
}

// Stream_LoadSpg (002B7010)
// Stream_LoadSpg: a sprite group put in the first free one of the 32 entries (12 bytes from +4, -1 free) of its
// table: the slot and the group kept, the group's pointer table (+0x18) relocated against it. With none free the
// game asserts and writes through a null entry
void Stream_LoadSpg(X86Context& c) {
    c.edx = R32(0x95F564u);  // 002B7010 mov edx, [0x0095F564]
    c.eax = 0u;  // 002B7016 xor eax, eax
    c.ecx = c.edx + 0x4u;  // 002B7018 lea ecx, [edx+0x04]
    goto loc_002B7020;  // 002B701B jmp 0x002B7020
loc_002B7020:
    if (R32(c.ecx) == 0xFFFFFFFFu) goto loc_002B7053;  // 002B7023 jz 0x002B7053
    c.eax = c.eax + 1u;  // 002B7025 inc eax
    c.ecx = c.ecx + 0xCu;  // 002B7026 add ecx, 0x0C
    if (int32_t(c.eax) < int32_t(0x20u)) goto loc_002B7020;  // 002B702C jl 0x002B7020
    CallAt(c, 0x00042460, 0x002B7033);  // 002B702E call 0x00042460
    c.ecx = 0u;  // 002B7033 xor ecx, ecx
loc_002B7035:
    c.eax = R32(c.esp + 0x8u);  // 002B7035 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 002B7039 mov edx, [esp+0x10]
    W32(c.ecx, c.edx);  // 002B703D mov [ecx], edx
    W32(c.ecx + 0x8u, c.eax);  // 002B703F mov [ecx+0x08], eax
    c.edx = R32(c.eax + 0x18u);  // 002B7042 mov edx, [eax+0x18]
    c.edx = c.edx + c.eax;  // 002B7045 add edx, eax
    Push(c, c.eax);  // 002B7047 push eax
    c.ecx = c.edx;  // 002B7048 mov ecx, edx
    W32(c.eax + 0x18u, c.edx);  // 002B704A mov [eax+0x18], edx
    CallAt(c, 0x00055B00, 0x002B7052);  // 002B704D call 0x00055B00
    return Ret(c);  // 002B7052 ret
loc_002B7053:
    c.eax = c.eax + c.eax * 2;  // 002B7053 lea eax, [eax+eax*2]
    c.ecx = c.edx + c.eax * 4 + 0x4u;  // 002B7056 lea ecx, [edx+eax*4+0x04]
    goto loc_002B7035;  // 002B705A jmp 0x002B7035
}

// CodNote_FreeForZone (002C4020): every note of the list 0x8DDA50 (sentinel 0x8DDA54) of the zone (ebx, at +0x24)
// freed (CodNote_Free), the next one read first; the last node is not checked (in: EBX)
void CodNote_FreeForZone(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 002C4020 sub esp, 0x08
    Push(c, c.esi);  // 002C4023 push esi
    Push(c, c.edi);  // 002C4024 push edi
    c.edi = R32(0x8DDA50u);  // 002C4025 mov edi, [0x008DDA50]
    if (c.edi != 0) {  // 002C402D jz 0x002C4033
        c.esi = R32(c.edi);  // 002C402F mov esi, [edi]
        goto loc_002C4035;  // 002C4031 jmp 0x002C4035
    }
    c.esi = 0u;  // 002C4033 xor esi, esi
loc_002C4035:
    if (c.edi == 0x8DDA54u) goto loc_002C4063;  // 002C403B jz 0x002C4063
    if (c.esi == 0) goto loc_002C4063;  // 002C403F jz 0x002C4063
loc_002C4041:
    ua = c.esi;
    c.eax = c.edi;  // 002C4043 mov eax, edi
    c.ecx = c.esi;  // 002C4045 mov ecx, esi
    if (ua != 0) {  // 002C4047 jz 0x002C404D
        c.edi = c.esi;  // 002C4049 mov edi, esi
        c.esi = R32(c.esi);  // 002C404B mov esi, [esi]
    }
    W32(c.esp + 0xCu, c.ecx);  // 002C404D mov [esp+0x0C], ecx
    if (R32(c.eax + 0x24u) == c.ebx) {  // 002C4054 jnz 0x002C405F
        Push(c, c.eax);  // 002C4056 push eax
        CallAt(c, 0x002BE860, 0x002C405C);  // 002C4057 call 0x002BE860
        c.esp = c.esp + 0x4u;  // 002C405C add esp, 0x04
    }
    if (c.esi != 0) goto loc_002C4041;  // 002C4061 jnz 0x002C4041
loc_002C4063:
    c.edi = Pop(c);  // 002C4063 pop edi
    c.esi = Pop(c);  // 002C4064 pop esi
    c.esp = c.esp + 0x8u;  // 002C4065 add esp, 0x08
    return Ret(c);  // 002C4068 ret
}

// ResourceManager_RemoveZone (002C5C60): the zone taken off the active list (ids +0x19C, values +0x10, count +0xC,
// the last moved in); when it was there every used actor's sentient info reset, the view entity's box emptied,
// Vehicle_ResetCachedBounds and the vehicle records cleared (thiscall, ret 4) (in: ECX)
void ResourceManager_RemoveZone(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002C5C60 push ebp
    c.ebp = c.esp;  // 002C5C61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C5C63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 002C5C66 sub esp, 0x14
    Push(c, c.ebx);  // 002C5C69 push ebx
    Push(c, c.esi);  // 002C5C6A push esi
    c.esi = R32(c.ecx + 0xCu);  // 002C5C6B mov esi, [ecx+0x0C]
    SetLow8(c.edx, 0u);  // 002C5C6E xor dl, dl
    c.eax = 0u;  // 002C5C70 xor eax, eax
    ua = c.esi;
    Push(c, c.edi);  // 002C5C74 push edi
    if (int32_t(ua) <= 0) goto loc_002C5D92;  // 002C5C75 jle 0x002C5D92
    c.esi = c.ecx + 0x19Cu;  // 002C5C7B lea esi, [ecx+0x19C]
    c.edi = c.ecx + 0x10u;  // 002C5C81 lea edi, [ecx+0x10]
loc_002C5C84:
    c.ebx = R32(c.esi);  // 002C5C84 mov ebx, [esi]
    if (c.ebx == R32(c.ebp + 0x8u)) {  // 002C5C89 jnz 0x002C5CB3
        c.edx = R32(c.ecx + 0xCu);  // 002C5C8B mov edx, [ecx+0x0C]
        c.ebx = c.edx - 0x1u;  // 002C5C8E lea ebx, [edx-0x01]
        if (int32_t(c.eax) < int32_t(c.ebx)) {  // 002C5C93 jnl 0x002C5CAE
            c.edx = R32(c.ecx + c.edx * 4 + 0xCu);  // 002C5C95 mov edx, [ecx+edx*4+0x0C]
            W32(c.edi, c.edx);  // 002C5C99 mov [edi], edx
            c.edx = R32(c.ecx + 0xCu);  // 002C5C9B mov edx, [ecx+0x0C]
            c.edx = R32(c.ecx + c.edx * 4 + 0x198u);  // 002C5C9E mov edx, [ecx+edx*4+0x198]
            W32(c.esi, c.edx);  // 002C5CA5 mov [esi], edx
            c.eax = c.eax - 1u;  // 002C5CA7 dec eax
            c.edi = c.edi - 0x4u;  // 002C5CA8 sub edi, 0x04
            c.esi = c.esi - 0x4u;  // 002C5CAB sub esi, 0x04
        }
        W32(c.ecx + 0xCu, R32(c.ecx + 0xCu) - 1u);  // 002C5CAE dec [ecx+0x0C]
        SetLow8(c.edx, 0x1u);  // 002C5CB1 mov dl, 0x01
    }
    c.ebx = R32(c.ecx + 0xCu);  // 002C5CB3 mov ebx, [ecx+0x0C]
    c.eax = c.eax + 1u;  // 002C5CB6 inc eax
    c.edi = c.edi + 0x4u;  // 002C5CB7 add edi, 0x04
    c.esi = c.esi + 0x4u;  // 002C5CBA add esi, 0x04
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_002C5C84;  // 002C5CBF jl 0x002C5C84
    if ((c.edx & 0xFF) == 0) goto loc_002C5D92;  // 002C5CC3 jz 0x002C5D92
    c.esi = 0x985384u;  // 002C5CC9 mov esi, 0x985384
    // 002C5CCE mov edi, edi (filler)
loc_002C5CD0:
    c.eax = R32(c.esi);  // 002C5CD0 mov eax, [esi]
    if (c.eax == 0) goto loc_002C5CE0;  // 002C5CD4 jz 0x002C5CE0
    if (R32(c.eax) == 0x0u) goto loc_002C5CE0;  // 002C5CD9 jz 0x002C5CE0
    CallAt(c, 0x00203130, 0x002C5CE0);  // 002C5CDB call 0x00203130
loc_002C5CE0:
    c.esi = c.esi + 0x4u;  // 002C5CE0 add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x985404u)) goto loc_002C5CD0;  // 002C5CE9 jl 0x002C5CD0
    c.eax = R32(0x95F534u);  // 002C5CEB mov eax, [0x0095F534]
    c.eax = R32(c.eax + 0x4u);  // 002C5CF0 mov eax, [eax+0x04]
    if (c.eax != 0) {  // 002C5CF5 jz 0x002C5D76
        LoadSS(c, 0, R32(0x82EED0u));  // 002C5CF7 movss xmm0, dword ptr [0x0082EED0]
        c.ecx = c.eax + 0x430u;  // 002C5CFF lea ecx, [eax+0x430]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002C5D05 movss [esp+0x1C], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002C5D0B movss [esp+0x18], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002C5D11 movss [esp+0x14], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002C5D17 movss [esp+0x10], xmm0
        c.xmm[0] = M128(c.esp + 0x10u);  // 002C5D1D movaps xmm0, [esp+0x10]
        M128(c.esp + 0x10u) = c.xmm[0];  // 002C5D22 movaps [esp+0x10], xmm0
        c.esi = R32(c.esp + 0x10u);  // 002C5D27 mov esi, [esp+0x10]
        c.edx = c.ecx;  // 002C5D2B mov edx, ecx
        W32(c.edx, c.esi);  // 002C5D2D mov [edx], esi
        c.esi = R32(c.esp + 0x14u);  // 002C5D2F mov esi, [esp+0x14]
        W32(c.edx + 0x4u, c.esi);  // 002C5D33 mov [edx+0x04], esi
        c.esi = R32(c.esp + 0x18u);  // 002C5D36 mov esi, [esp+0x18]
        W32(c.edx + 0x8u, c.esi);  // 002C5D3A mov [edx+0x08], esi
        c.esi = R32(c.esp + 0x1Cu);  // 002C5D3D mov esi, [esp+0x1C]
        W32(c.edx + 0xCu, c.esi);  // 002C5D41 mov [edx+0x0C], esi
        c.xmm[1] = M128(0x82E0B0u);  // 002C5D44 movaps xmm1, [0x0082E0B0]
        c.xmm[0] = M128(c.ecx);  // 002C5D4B movaps xmm0, [ecx]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 002C5D4E xorps xmm1, xmm0
        M128(c.esp + 0x10u) = c.xmm[1];  // 002C5D51 movaps [esp+0x10], xmm1
        c.ecx = R32(c.esp + 0x10u);  // 002C5D56 mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 002C5D5A mov edx, [esp+0x14]
        c.eax = c.eax + 0x440u;  // 002C5D5E add eax, 0x440
        W32(c.eax, c.ecx);  // 002C5D63 mov [eax], ecx
        c.ecx = R32(c.esp + 0x18u);  // 002C5D65 mov ecx, [esp+0x18]
        W32(c.eax + 0x4u, c.edx);  // 002C5D69 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 002C5D6C mov edx, [esp+0x1C]
        W32(c.eax + 0x8u, c.ecx);  // 002C5D70 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.edx);  // 002C5D73 mov [eax+0x0C], edx
    }
    CallAt(c, 0x0024F5F0, 0x002C5D7B);  // 002C5D76 call 0x0024F5F0
    c.eax = 0x94D95Cu;  // 002C5D7B mov eax, 0x94D95C
loc_002C5D80:
    W32(c.eax, 0x0u);  // 002C5D80 mov dword ptr [eax], 0x00
    c.eax = c.eax + 0x84u;  // 002C5D86 add eax, 0x84
    if (int32_t(c.eax) < int32_t(0x95029Cu)) goto loc_002C5D80;  // 002C5D90 jl 0x002C5D80
loc_002C5D92:
    c.edi = Pop(c);  // 002C5D92 pop edi
    c.esi = Pop(c);  // 002C5D93 pop esi
    c.ebx = Pop(c);  // 002C5D94 pop ebx
    c.esp = c.ebp;  // 002C5D95 mov esp, ebp
    c.ebp = Pop(c);  // 002C5D97 pop ebp
    return Ret(c, 0x4);  // 002C5D98 ret 0x04
}

// SP_worldspawn (002C5E30): spawn of worldspawn: the level's config strings and cvars set, its script strings and
// hashes (in: EAX)
void SP_worldspawn(X86Context& c) {
    Push(c, c.esi);  // 002C5E30 push esi
    Push(c, c.edi);  // 002C5E31 push edi
    Push(c, 0x83366Cu);  // 002C5E32 push 0x83366C
    Push(c, 0x2u);  // 002C5E37 push 0x02
    c.esi = c.eax;  // 002C5E39 mov esi, eax
    CallAt(c, 0x002BFD80, 0x002C5E40);  // 002C5E3B call 0x002BFD80
    c.eax = R32(c.esi + 0xE0u);  // 002C5E40 mov eax, [esi+0xE0]
    Push(c, c.eax);  // 002C5E46 push eax
    Push(c, 0x3u);  // 002C5E47 push 0x03
    CallAt(c, 0x002BFD80, 0x002C5E4E);  // 002C5E49 call 0x002BFD80
    c.ecx = R32(c.esi + 0xE4u);  // 002C5E4E mov ecx, [esi+0xE4]
    Push(c, c.ecx);  // 002C5E54 push ecx
    Push(c, 0x4u);  // 002C5E55 push 0x04
    CallAt(c, 0x002BFD80, 0x002C5E5C);  // 002C5E57 call 0x002BFD80
    c.eax = R32(c.esi + 0xE8u);  // 002C5E5C mov eax, [esi+0xE8]
    c.esp = c.esp + 0x18u;  // 002C5E62 add esp, 0x18
    if (c.eax == 0) {  // 002C5E67 jnz 0x002C5E6E
        c.eax = 0x833668u;  // 002C5E69 mov eax, 0x833668
    }
    Push(c, 0x1u);  // 002C5E6E push 0x01
    Push(c, c.eax);  // 002C5E70 push eax
    Push(c, 0x83365Cu);  // 002C5E71 push 0x83365C
    CallAt(c, 0x0029C030, 0x002C5E7B);  // 002C5E76 call 0x0029C030
    c.esi = R32(c.esi + 0xECu);  // 002C5E7B mov esi, [esi+0xEC]
    c.esp = c.esp + 0xCu;  // 002C5E81 add esp, 0x0C
    if (c.esi == 0) {  // 002C5E86 jnz 0x002C5E8D
        c.esi = 0x82E098u;  // 002C5E88 mov esi, 0x82E098
    }
    Push(c, c.esi);  // 002C5E8D push esi
    Push(c, 0xBu);  // 002C5E8E push 0x0B
    CallAt(c, 0x002BFD80, 0x002C5E95);  // 002C5E90 call 0x002BFD80
    c.edx = R32(0x95F534u);  // 002C5E95 mov edx, [0x0095F534]
    c.esi = R32(c.edx + 0x8u);  // 002C5E9B mov esi, [edx+0x08]
    c.esp = c.esp + 0x8u;  // 002C5E9E add esp, 0x08
    c.edi = c.esi + 0x25Cu;  // 002C5EA1 lea edi, [esi+0x25C]
    Push(c, 0x984C88u);  // 002C5EA7 push 0x984C88
    c.ecx = c.edi;  // 002C5EAC mov ecx, edi
    CallAt(c, 0x0011D600, 0x002C5EB3);  // 002C5EAE call 0x0011D600
    c.edi = R32(c.edi);  // 002C5EB3 mov edi, [edi]
    if (c.edi != 0) {  // 002C5EB7 jz 0x002C5ECF
        c.edx = c.edi + 0x6u;  // 002C5EB9 lea edx, [edi+0x06]
        CallAt(c, 0x00292FE0, 0x002C5EC1);  // 002C5EBC call 0x00292FE0
        W32(c.esi + 0x260u, c.eax);  // 002C5EC1 mov [esi+0x260], eax
        CallAt(c, 0x002FB310, 0x002C5ECC);  // 002C5EC7 call 0x002FB310
        c.edi = Pop(c);  // 002C5ECC pop edi
        c.esi = Pop(c);  // 002C5ECD pop esi
        return Ret(c);  // 002C5ECE ret
    }
    c.edx = 0u;  // 002C5ECF xor edx, edx
    CallAt(c, 0x00292FE0, 0x002C5ED6);  // 002C5ED1 call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 002C5ED6 mov [esi+0x260], eax
    CallAt(c, 0x002FB310, 0x002C5EE1);  // 002C5EDC call 0x002FB310
    c.edi = Pop(c);  // 002C5EE1 pop edi
    c.esi = Pop(c);  // 002C5EE2 pop esi
    return Ret(c);  // 002C5EE3 ret
}

// Stream_RelocatePathData (002C6030)
// Stream_RelocatePathData: a zone's path file (ebx) for the level: the zone's name (128 characters) cut to its base
// name on the frame; with the level's path set up (+0x194), the file's seven offsets (+0x10 to +0x28) and the
// entries of its +0x28 table (8 bytes, the level path's +0xc of them) turned into addresses, the file's slot found by
// name (0x2c0c50) and a type 2 file put in it (+8) and linked (0x2c09e0)
void Stream_RelocatePathData(X86Context& c) {
    Push(c, c.ebp);  // 002C6030 push ebp
    c.ebp = c.esp;  // 002C6031 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002C6033 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x108u;  // 002C6036 sub esp, 0x108
    Push(c, c.esi);  // 002C603C push esi
    Push(c, c.edi);  // 002C603D push edi
    Push(c, c.eax);  // 002C603E push eax
    Push(c, 0x7Fu);  // 002C603F push 0x7F
    c.ecx = c.esp + 0x14u;  // 002C6041 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002C6045 push ecx
    c.edx = c.esp + 0x1Cu;  // 002C6046 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002C604A push edx
    CallAt(c, 0x000442E0, 0x002C6050);  // 002C604B call 0x000442E0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 002C6050 mov al, byte ptr [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 002C6054 add esp, 0x10
    W8(c.esp + 0x8Fu, uint8_t((c.eax & 0xFF)));  // 002C6057 mov byte ptr [esp+0x8F], al
    Push(c, 0x1u);  // 002C605E push 0x01
    c.esi = c.esp + 0x94u;  // 002C6060 lea esi, [esp+0x94]
    c.eax = c.esp + 0x14u;  // 002C6067 lea eax, [esp+0x14]
    CallAt(c, 0x0001F040, 0x002C6070);  // 002C606B call 0x0001F040
    c.esi = c.eax;  // 002C6070 mov esi, eax
    c.ecx = 0x20u;  // 002C6072 mov ecx, 0x20
    c.edi = c.esp + 0x10u;  // 002C6077 lea edi, [esp+0x10]
    x86_rep_movs(c, kernel::g_base, 4);  // 002C607B rep movsd
    c.esi = R32(c.ebp + 0x8u);  // 002C607D mov esi, [ebp+0x08]
    c.eax = R32(c.esi + 0x194u);  // 002C6080 mov eax, [esi+0x194]
    if (c.eax == 0) goto loc_002C6106;  // 002C6088 jz 0x002C6106
    c.ecx = R32(c.ebx + 0x10u);  // 002C608A mov ecx, [ebx+0x10]
    c.eax = R32(c.ebx + 0x14u);  // 002C608D mov eax, [ebx+0x14]
    c.edi = R32(c.ebx + 0x18u);  // 002C6090 mov edi, [ebx+0x18]
    c.edx = R32(c.ebx + 0x1Cu);  // 002C6093 mov edx, [ebx+0x1C]
    c.ecx = c.ecx + c.ebx;  // 002C6096 add ecx, ebx
    c.eax = c.eax + c.ebx;  // 002C6098 add eax, ebx
    c.edi = c.edi + c.ebx;  // 002C609A add edi, ebx
    W32(c.ebx + 0x14u, c.eax);  // 002C609C mov [ebx+0x14], eax
    c.eax = R32(c.ebx + 0x20u);  // 002C609F mov eax, [ebx+0x20]
    W32(c.ebx + 0x10u, c.ecx);  // 002C60A2 mov [ebx+0x10], ecx
    c.ecx = R32(c.ebx + 0x24u);  // 002C60A5 mov ecx, [ebx+0x24]
    W32(c.ebx + 0x18u, c.edi);  // 002C60A8 mov [ebx+0x18], edi
    c.edi = R32(c.ebx + 0x28u);  // 002C60AB mov edi, [ebx+0x28]
    c.edx = c.edx + c.ebx;  // 002C60AE add edx, ebx
    c.ecx = c.ecx + c.ebx;  // 002C60B0 add ecx, ebx
    c.eax = c.eax + c.ebx;  // 002C60B2 add eax, ebx
    c.edi = c.edi + c.ebx;  // 002C60B4 add edi, ebx
    W32(c.ebx + 0x20u, c.eax);  // 002C60B6 mov [ebx+0x20], eax
    W32(c.ebx + 0x1Cu, c.edx);  // 002C60B9 mov [ebx+0x1C], edx
    W32(c.ebx + 0x24u, c.ecx);  // 002C60BC mov [ebx+0x24], ecx
    W32(c.ebx + 0x28u, c.edi);  // 002C60BF mov [ebx+0x28], edi
    c.ecx = R32(c.esi + 0x194u);  // 002C60C2 mov ecx, [esi+0x194]
    c.edx = R32(c.ecx + 0xCu);  // 002C60C8 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 002C60CB xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_002C60E7;  // 002C60CF jle 0x002C60E7
loc_002C60D1:
    c.edx = R32(c.ebx + 0x28u);  // 002C60D1 mov edx, [ebx+0x28]
    c.ecx = c.edx + c.eax * 8;  // 002C60D4 lea ecx, [edx+eax*8]
    W32(c.ecx, R32(c.ecx) + c.ebx);  // 002C60D7 add [ecx], ebx
    c.ecx = R32(c.esi + 0x194u);  // 002C60D9 mov ecx, [esi+0x194]
    c.edx = R32(c.ecx + 0xCu);  // 002C60DF mov edx, [ecx+0x0C]
    c.eax = c.eax + 1u;  // 002C60E2 inc eax
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002C60D1;  // 002C60E5 jl 0x002C60D1
loc_002C60E7:
    c.edx = c.esp + 0x10u;  // 002C60E7 lea edx, [esp+0x10]
    Push(c, c.edx);  // 002C60EB push edx
    Push(c, c.esi);  // 002C60EC push esi
    CallAt(c, 0x002C0C50, 0x002C60F2);  // 002C60ED call 0x002C0C50
    if (int32_t(c.eax) < 0) goto loc_002C6106;  // 002C60F4 jl 0x002C6106
    if (R32(c.ebx) != 0x2u) goto loc_002C6106;  // 002C60F9 jnz 0x002C6106
    Push(c, c.eax);  // 002C60FB push eax
    Push(c, c.esi);  // 002C60FC push esi
    W32(c.esi + c.eax * 4 + 0x8u, c.ebx);  // 002C60FD mov [esi+eax*4+0x08], ebx
    CallAt(c, 0x002C09E0, 0x002C6106);  // 002C6101 call 0x002C09E0
loc_002C6106:
    c.edi = Pop(c);  // 002C6106 pop edi
    c.esi = Pop(c);  // 002C6107 pop esi
    c.esp = c.ebp;  // 002C6108 mov esp, ebp
    c.ebp = Pop(c);  // 002C610A pop ebp
    return Ret(c, 0x4);  // 002C610B ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0023CFB0) { decomp::exact::Stream_ResolveXmbParts(ctx); }
DECOMP_FUNC(0028BEA0) { decomp::exact::Func_0028BEA0(ctx); }
DECOMP_FUNC(0028C050) { decomp::exact::Stream_RemoveFreeBlocks(ctx); }
DECOMP_FUNC(0028CF40) { decomp::exact::Stream_ReleaseTextures(ctx); }
DECOMP_FUNC(0028D360) { decomp::exact::StreamMem_HasSpace(ctx); }
DECOMP_FUNC(0028D8B0) { decomp::exact::ZoneRecord_GetContext(ctx); }
DECOMP_FUNC(0028EB90) { decomp::exact::ZoneManagers_Destruct(ctx); }
DECOMP_FUNC(0028EF40) { decomp::exact::StreamMem_Free(ctx); }
DECOMP_FUNC(00290350) { decomp::exact::Stream_FindInSearchZones(ctx); }
DECOMP_FUNC(00024820) { decomp::exact::Stream_ForEachAssetWithPrefix(ctx); }
DECOMP_FUNC(00024B90) { decomp::exact::Stream_UnrelocateZone(ctx); }
DECOMP_FUNC(00024C10) { decomp::exact::Stream_RelocateZone(ctx); }
DECOMP_FUNC(00024DA0) { decomp::exact::Stream_PickVolumePoint(ctx); }
DECOMP_FUNC(0028C230) { decomp::exact::Stream_EmptyUnused_28C230(ctx); }
DECOMP_FUNC(0028C240) { decomp::exact::Stream_SeekNextItem(ctx); }
DECOMP_FUNC(0028C2B0) { decomp::exact::Stream_IsState2(ctx); }
DECOMP_FUNC(0028C2D0) { decomp::exact::StreamRequest_GetProgress(ctx); }
DECOMP_FUNC(0028C360) { decomp::exact::RoundToFloat(ctx); }
DECOMP_FUNC(0028C3E0) { decomp::exact::Stream_GetZoneEntry(ctx); }
DECOMP_FUNC(0028C400) { decomp::exact::Stream_GetZoneEntryField24(ctx); }
DECOMP_FUNC(0028C430) { decomp::exact::Stream_SetLoadPercent(ctx); }
DECOMP_FUNC(0028C690) { decomp::exact::MemContext_Pop(ctx); }
DECOMP_FUNC(0028C760) { decomp::exact::MemContext_IsIdle(ctx); }
DECOMP_FUNC(0028C780) { decomp::exact::Zone_AdjustRefs_r(ctx); }
DECOMP_FUNC(0028C7D0) { decomp::exact::Zone_AdjustRefs_r_0028C7D0(ctx); }
DECOMP_FUNC(0028C820) { decomp::exact::Zone_FindUnloadedChild(ctx); }
DECOMP_FUNC(0028C870) { decomp::exact::Zone_UpdatePriority(ctx); }
DECOMP_FUNC(0028C910) { decomp::exact::Stream_PrintSlotMap(ctx); }
DECOMP_FUNC(0028C9F0) { decomp::exact::Stream_ResetPriority(ctx); }
DECOMP_FUNC(0028CA00) { decomp::exact::Stream_SetPriority(ctx); }
DECOMP_FUNC(0028CA10) { decomp::exact::Zone_SetDistance_r(ctx); }
DECOMP_FUNC(0028CA90) { decomp::exact::Pak_ResetZoneDistances(ctx); }
DECOMP_FUNC(0028CD60) { decomp::exact::Stream_ReleaseEffects(ctx); }
DECOMP_FUNC(0028CDE0) { decomp::exact::Stream_ReleaseZoneSkeletons(ctx); }
DECOMP_FUNC(0028CE60) { decomp::exact::Stream_ReleaseMeshFiles(ctx); }
DECOMP_FUNC(0028CEF0) { decomp::exact::Stream_ReleaseFonts(ctx); }
DECOMP_FUNC(0028CFE0) { decomp::exact::Stream_FindRawName(ctx); }
DECOMP_FUNC(0028D010) { decomp::exact::Stream_ClearZoneSlot(ctx); }
DECOMP_FUNC(0028D020) { decomp::exact::Stream_ReleaseEffectsThunk(ctx); }
DECOMP_FUNC(0028D030) { decomp::exact::Stream_ReleaseZoneSkeletonsThunk(ctx); }
DECOMP_FUNC(0028D040) { decomp::exact::Stream_EmptyUnused_28D040(ctx); }
DECOMP_FUNC(0028D050) { decomp::exact::Stream_ReleaseMeshFilesThunk(ctx); }
DECOMP_FUNC(0028D060) { decomp::exact::Stream_ReleaseFontsThunk(ctx); }
DECOMP_FUNC(0028D070) { decomp::exact::Stream_ReleaseTexturesThunk(ctx); }
DECOMP_FUNC(0028D080) { decomp::exact::Stream_FindRawNameGlobal(ctx); }
DECOMP_FUNC(0028D0E0) { decomp::exact::Stream_LoadLgrid(ctx); }
DECOMP_FUNC(0028D120) { decomp::exact::Stream_LoadTabled(ctx); }
DECOMP_FUNC(0028D150) { decomp::exact::StreamMem_CountFree(ctx); }
DECOMP_FUNC(0028D390) { decomp::exact::StreamMem_GetBlock(ctx); }
DECOMP_FUNC(0028D480) { decomp::exact::StreamMem_CountUsed(ctx); }
DECOMP_FUNC(0028D4C0) { decomp::exact::StreamMem_MoveSlots(ctx); }
DECOMP_FUNC(0028D840) { decomp::exact::MemContext_PopSaved(ctx); }
DECOMP_FUNC(0028D860) { decomp::exact::MemContext_AddFreeBlock(ctx); }
DECOMP_FUNC(0028D8D0) { decomp::exact::Stream_MoveZoneToHeap(ctx); }
DECOMP_FUNC(0028DFD0) { decomp::exact::MemContext_GetCount(ctx); }
DECOMP_FUNC(0028DFE0) { decomp::exact::MemContext_GetEntry(ctx); }
DECOMP_FUNC(0028E010) { decomp::exact::Res_DestructWithCommand_28E010(ctx); }
DECOMP_FUNC(0028E030) { decomp::exact::CallScratch_0028E030(ctx); }
DECOMP_FUNC(00294470) { decomp::exact::TransformPoint(ctx); }
DECOMP_FUNC(00296070) { decomp::exact::Range_Init(ctx); }
DECOMP_FUNC(00296610) { decomp::exact::NameMap_Lookup(ctx); }
DECOMP_FUNC(002B7010) { decomp::exact::Stream_LoadSpg(ctx); }
DECOMP_FUNC(002C4020) { decomp::exact::CodNote_FreeForZone(ctx); }
DECOMP_FUNC(002C5C60) { decomp::exact::ResourceManager_RemoveZone(ctx); }
DECOMP_FUNC(002C5E30) { decomp::exact::SP_worldspawn(ctx); }
DECOMP_FUNC(002C6030) { decomp::exact::Stream_RelocatePathData(ctx); }
