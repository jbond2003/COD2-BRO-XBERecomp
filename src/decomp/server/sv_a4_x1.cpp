// server/sv: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// SV_GetConfigstring (002B8390)
// SV_GetConfigstring: configstring index (0 to 0x3ff) copied into buffer, at most size - 1 characters and a 0 (from
// a null text when it is not set); errors (Com_Error) for a size below 1 or an index out of range. eax as strncpy
// leaves it
void SV_GetConfigstring(X86Context& c) {
    if (int32_t(c.esi) < int32_t(0x1u)) {  // 002B8393 jnl 0x002B83A5
        Push(c, c.esi);  // 002B8395 push esi
        Push(c, 0x832D58u);  // 002B8396 push 0x832D58
        Push(c, 0x1u);  // 002B839B push 0x01
        CallAt(c, 0x002938F0, 0x002B83A2);  // 002B839D call 0x002938F0
        c.esp = c.esp + 0xCu;  // 002B83A2 add esp, 0x0C
    }
    if (int32_t(c.eax) >= 0) {  // 002B83A7 jl 0x002B83B0
        if (int32_t(c.eax) < int32_t(0x400u)) goto loc_002B83C0;  // 002B83AE jl 0x002B83C0
    }
    Push(c, c.eax);  // 002B83B0 push eax
    Push(c, 0x832D34u);  // 002B83B1 push 0x832D34
    Push(c, 0x1u);  // 002B83B6 push 0x01
    CallAt(c, 0x002938F0, 0x002B83BD);  // 002B83B8 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002B83BD add esp, 0x0C
loc_002B83C0:
    c.eax = R32(c.eax * 4 + 0x964CE0u);  // 002B83C0 mov eax, [eax*4+0x964CE0]
    if (c.eax != 0) {  // 002B83C9 jz 0x002B83E2
        c.ecx = c.esi - 0x1u;  // 002B83CB lea ecx, [esi-0x01]
        Push(c, c.ecx);  // 002B83CE push ecx
        c.eax = c.eax + 0x6u;  // 002B83CF add eax, 0x06
        Push(c, c.eax);  // 002B83D2 push eax
        Push(c, c.edi);  // 002B83D3 push edi
        CallAt(c, 0x001EED80, 0x002B83D9);  // 002B83D4 call 0x001EED80
        c.esp = c.esp + 0xCu;  // 002B83D9 add esp, 0x0C
        W8(c.edi + c.esi * 1 - 0x1u, uint8_t(0x0u));  // 002B83DC mov byte ptr [edi+esi*1-0x01], 0x00
        return Ret(c);  // 002B83E1 ret
    }
    c.ecx = c.esi - 0x1u;  // 002B83E2 lea ecx, [esi-0x01]
    Push(c, c.ecx);  // 002B83E5 push ecx
    c.eax = 0u;  // 002B83E6 xor eax, eax
    Push(c, c.eax);  // 002B83E8 push eax
    Push(c, c.edi);  // 002B83E9 push edi
    CallAt(c, 0x001EED80, 0x002B83EF);  // 002B83EA call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002B83EF add esp, 0x0C
    W8(c.edi + c.esi * 1 - 0x1u, uint8_t(0x0u));  // 002B83F2 mov byte ptr [edi+esi*1-0x01], 0x00
    return Ret(c);  // 002B83F7 ret
}

// SV_LinkEntityThunk (002551C0): a jump to SV_LinkEntity
void SV_LinkEntityThunk(X86Context& c) {
    return Jump(c, 0x002D7FE0);  // 002551C0 jmp 0x002D7FE0
}

// FXCmd_Type8 (002A5EE0): an effects command of kind 8 made (FXCmd_Alloc): its name (+0xA8, up to 0x7F) and value
// (+0x128) set, the script string at 0x971908 copied to +0x1FC, no entity (+0x208 -1), then queued (0x298E90)
void FXCmd_Type8(X86Context& c) {
    c.esp = c.esp - 0x84u;  // 002A5EE0 sub esp, 0x84
    Push(c, c.ebx);  // 002A5EE6 push ebx
    c.ebx = R32(0x95F5B4u);  // 002A5EE7 mov ebx, [0x0095F5B4]
    Push(c, c.esi);  // 002A5EED push esi
    Push(c, c.edi);  // 002A5EEE push edi
    Push(c, 0xFFFFFFFFu);  // 002A5EEF push 0xFFFFFFFF
    Push(c, c.eax);  // 002A5EF1 push eax
    c.esi = c.ebx;  // 002A5EF2 mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A5EF9);  // 002A5EF4 call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5EF9 mov eax, [ebx+0x8D20]
    c.esi = R32(c.eax);  // 002A5EFF mov esi, [eax]
    c.ecx = R32(c.esp + 0x94u);  // 002A5F01 mov ecx, [esp+0x94]
    c.esi = c.esi | 0x1u;  // 002A5F08 or esi, 0x01
    W32(c.eax, c.esi);  // 002A5F0B mov [eax], esi
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);  // 002A5F0D and dword ptr [eax+0x0C], 0xFFFFFFFE
    Push(c, 0x7Fu);  // 002A5F11 push 0x7F
    Push(c, c.ecx);  // 002A5F13 push ecx
    c.edx = c.esp + 0x18u;  // 002A5F14 lea edx, [esp+0x18]
    Push(c, c.edx);  // 002A5F18 push edx
    W32(c.eax + 0x1B4u, 0x8u);  // 002A5F19 mov dword ptr [eax+0x1B4], 0x08
    CallAt(c, 0x001EED80, 0x002A5F28);  // 002A5F23 call 0x001EED80
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5F28 mov eax, [ebx+0x8D20]
    W8(c.esp + 0x9Bu, uint8_t(0x0u));  // 002A5F2E mov byte ptr [esp+0x9B], 0x00
    W32(c.eax, R32(c.eax) | 0x100u);  // 002A5F36 or dword ptr [eax], 0x100
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFEFFu);  // 002A5F3C and dword ptr [eax+0x0C], 0xFFFFFEFF
    c.edi = c.eax + 0xA8u;  // 002A5F43 lea edi, [eax+0xA8]
    c.ecx = 0x20u;  // 002A5F49 mov ecx, 0x20
    c.esi = c.esp + 0x1Cu;  // 002A5F4E lea esi, [esp+0x1C]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A5F52 rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5F54 mov eax, [ebx+0x8D20]
    c.edi = R32(c.eax);  // 002A5F5A mov edi, [eax]
    c.ecx = R32(c.esp + 0xA4u);  // 002A5F5C mov ecx, [esp+0xA4]
    c.edi = c.edi | 0x200u;  // 002A5F63 or edi, 0x200
    W32(c.eax, c.edi);  // 002A5F69 mov [eax], edi
    c.esi = R32(c.eax + 0xCu);  // 002A5F6B mov esi, [eax+0x0C]
    c.esi = c.esi & 0xFFFFFDFFu;  // 002A5F6E and esi, 0xFFFFFDFF
    c.esp = c.esp + 0xCu;  // 002A5F74 add esp, 0x0C
    W32(c.eax + 0xCu, c.esi);  // 002A5F77 mov [eax+0x0C], esi
    W32(c.eax + 0x128u, c.ecx);  // 002A5F7A mov [eax+0x128], ecx
    Push(c, 0x971908u);  // 002A5F80 push 0x971908
    c.ecx = c.esp + 0x10u;  // 002A5F85 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5E0, 0x002A5F8E);  // 002A5F89 call 0x0011D5E0
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A5F8E mov ecx, [ebx+0x8D20]
    c.edx = c.esp + 0xCu;  // 002A5F94 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 002A5F98 push edx
    c.ecx = c.ecx + 0x1FCu;  // 002A5F99 add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A5FA4);  // 002A5F9F call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 002A5FA4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x002A5FAD);  // 002A5FA8 call 0x0011D640
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5FAD mov eax, [ebx+0x8D20]
    c.esi = c.ebx;  // 002A5FB3 mov esi, ebx
    W32(c.eax + 0x208u, 0xFFFFFFFFu);  // 002A5FB5 mov dword ptr [eax+0x208], 0xFFFFFFFF
    CallAt(c, 0x00298E90, 0x002A5FC4);  // 002A5FBF call 0x00298E90
    c.edi = Pop(c);  // 002A5FC4 pop edi
    c.esi = Pop(c);  // 002A5FC5 pop esi
    c.ebx = Pop(c);  // 002A5FC6 pop ebx
    c.esp = c.esp + 0x84u;  // 002A5FC7 add esp, 0x84
    return Ret(c);  // 002A5FCD ret
}

// FXCmd_Type7AtTransform (002A5FD0): an effects command of kind 7 with its name (+0x18) and transform
void FXCmd_Type7AtTransform(X86Context& c) {
    c.esp = c.esp - 0x84u;  // 002A5FD0 sub esp, 0x84
    Push(c, c.ebx);  // 002A5FD6 push ebx
    c.ebx = R32(0x95F5B4u);  // 002A5FD7 mov ebx, [0x0095F5B4]
    Push(c, c.ebp);  // 002A5FDD push ebp
    c.ebp = R32(c.esp + 0x94u);  // 002A5FDE mov ebp, [esp+0x94]
    Push(c, c.esi);  // 002A5FE5 push esi
    Push(c, c.edi);  // 002A5FE6 push edi
    Push(c, 0xFFFFFFFFu);  // 002A5FE7 push 0xFFFFFFFF
    Push(c, c.eax);  // 002A5FE9 push eax
    c.esi = c.ebx;  // 002A5FEA mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A5FF1);  // 002A5FEC call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5FF1 mov eax, [ebx+0x8D20]
    c.esi = R32(c.eax);  // 002A5FF7 mov esi, [eax]
    c.ecx = R32(c.esp + 0x98u);  // 002A5FF9 mov ecx, [esp+0x98]
    c.esi = c.esi | 0x1u;  // 002A6000 or esi, 0x01
    W32(c.eax, c.esi);  // 002A6003 mov [eax], esi
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);  // 002A6005 and dword ptr [eax+0x0C], 0xFFFFFFFE
    Push(c, 0x7Fu);  // 002A6009 push 0x7F
    Push(c, c.ecx);  // 002A600B push ecx
    c.edx = c.esp + 0x1Cu;  // 002A600C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002A6010 push edx
    W32(c.eax + 0x1B4u, 0x7u);  // 002A6011 mov dword ptr [eax+0x1B4], 0x07
    CallAt(c, 0x001EED80, 0x002A6020);  // 002A601B call 0x001EED80
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6020 mov eax, [ebx+0x8D20]
    W8(c.esp + 0x9Fu, uint8_t(0x0u));  // 002A6026 mov byte ptr [esp+0x9F], 0x00
    W32(c.eax, R32(c.eax) | 0x80u);  // 002A602E or dword ptr [eax], 0x80
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFF7Fu);  // 002A6034 and dword ptr [eax+0x0C], 0xFFFFFF7F
    c.edi = c.eax + 0x18u;  // 002A603B lea edi, [eax+0x18]
    c.esp = c.esp + 0xCu;  // 002A603E add esp, 0x0C
    c.ecx = 0x20u;  // 002A6041 mov ecx, 0x20
    c.esi = c.esp + 0x14u;  // 002A6046 lea esi, [esp+0x14]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A604A rep movsd
    Push(c, 0x971908u);  // 002A604C push 0x971908
    c.ecx = c.esp + 0x14u;  // 002A6051 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5E0, 0x002A605A);  // 002A6055 call 0x0011D5E0
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A605A mov ecx, [ebx+0x8D20]
    c.eax = c.esp + 0x10u;  // 002A6060 lea eax, [esp+0x10]
    Push(c, c.eax);  // 002A6064 push eax
    c.ecx = c.ecx + 0x1FCu;  // 002A6065 add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A6070);  // 002A606B call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 002A6070 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002A6079);  // 002A6074 call 0x0011D640
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6079 mov eax, [ebx+0x8D20]
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));  // 002A607F or byte ptr [eax+0x20C], 0x04
    c.edi = R32(c.ebx + 0x8D20u);  // 002A6086 mov edi, [ebx+0x8D20]
    c.eax = c.eax + 0x20Cu;  // 002A608C add eax, 0x20C
    c.edi = c.edi + 0x1C0u;  // 002A6091 add edi, 0x1C0
    c.esi = c.ebp;  // 002A6097 mov esi, ebp
    c.ecx = 0xCu;  // 002A6099 mov ecx, 0x0C
    x86_rep_movs(c, kernel::g_base, 4);  // 002A609E rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A60A0 mov eax, [ebx+0x8D20]
    c.edx = R32(c.eax);  // 002A60A6 mov edx, [eax]
    c.ebp = R32(c.ebp + 0x20u);  // 002A60A8 mov ebp, [ebp+0x20]
    c.edx = c.edx | 0x8u;  // 002A60AB or edx, 0x08
    W32(c.eax, c.edx);  // 002A60AE mov [eax], edx
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x8u);  // 002A60B0 or dword ptr [eax+0x0C], 0x08
    W32(c.eax + 0x1B8u, c.ebp);  // 002A60B4 mov [eax+0x1B8], ebp
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A60BA mov ecx, [ebx+0x8D20]
    c.esi = c.ebx;  // 002A60C0 mov esi, ebx
    W32(c.ecx + 0x208u, 0xFFFFFFFFu);  // 002A60C2 mov dword ptr [ecx+0x208], 0xFFFFFFFF
    CallAt(c, 0x00298E90, 0x002A60D1);  // 002A60CC call 0x00298E90
    c.edi = Pop(c);  // 002A60D1 pop edi
    c.esi = Pop(c);  // 002A60D2 pop esi
    c.ebp = Pop(c);  // 002A60D3 pop ebp
    c.ebx = Pop(c);  // 002A60D4 pop ebx
    c.esp = c.esp + 0x84u;  // 002A60D5 add esp, 0x84
    return Ret(c);  // 002A60DB ret
}

// FXCmd_Type6AtTransform (002A60E0): an effects command of kind 6 with its name (+0x18) and transform
void FXCmd_Type6AtTransform(X86Context& c) {
    c.esp = c.esp - 0x84u;  // 002A60E0 sub esp, 0x84
    Push(c, c.ebx);  // 002A60E6 push ebx
    c.ebx = R32(0x95F5B4u);  // 002A60E7 mov ebx, [0x0095F5B4]
    Push(c, c.ebp);  // 002A60ED push ebp
    c.ebp = R32(c.esp + 0x94u);  // 002A60EE mov ebp, [esp+0x94]
    Push(c, c.esi);  // 002A60F5 push esi
    Push(c, c.edi);  // 002A60F6 push edi
    Push(c, 0xFFFFFFFFu);  // 002A60F7 push 0xFFFFFFFF
    Push(c, c.eax);  // 002A60F9 push eax
    c.esi = c.ebx;  // 002A60FA mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A6101);  // 002A60FC call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6101 mov eax, [ebx+0x8D20]
    c.esi = R32(c.eax);  // 002A6107 mov esi, [eax]
    c.ecx = R32(c.esp + 0x98u);  // 002A6109 mov ecx, [esp+0x98]
    c.esi = c.esi | 0x1u;  // 002A6110 or esi, 0x01
    W32(c.eax, c.esi);  // 002A6113 mov [eax], esi
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);  // 002A6115 and dword ptr [eax+0x0C], 0xFFFFFFFE
    Push(c, 0x7Fu);  // 002A6119 push 0x7F
    Push(c, c.ecx);  // 002A611B push ecx
    c.edx = c.esp + 0x1Cu;  // 002A611C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002A6120 push edx
    W32(c.eax + 0x1B4u, 0x6u);  // 002A6121 mov dword ptr [eax+0x1B4], 0x06
    CallAt(c, 0x001EED80, 0x002A6130);  // 002A612B call 0x001EED80
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6130 mov eax, [ebx+0x8D20]
    W8(c.esp + 0x9Fu, uint8_t(0x0u));  // 002A6136 mov byte ptr [esp+0x9F], 0x00
    W32(c.eax, R32(c.eax) | 0x80u);  // 002A613E or dword ptr [eax], 0x80
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFF7Fu);  // 002A6144 and dword ptr [eax+0x0C], 0xFFFFFF7F
    c.edi = c.eax + 0x18u;  // 002A614B lea edi, [eax+0x18]
    c.esp = c.esp + 0xCu;  // 002A614E add esp, 0x0C
    c.ecx = 0x20u;  // 002A6151 mov ecx, 0x20
    c.esi = c.esp + 0x14u;  // 002A6156 lea esi, [esp+0x14]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A615A rep movsd
    Push(c, 0x971908u);  // 002A615C push 0x971908
    c.ecx = c.esp + 0x14u;  // 002A6161 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5E0, 0x002A616A);  // 002A6165 call 0x0011D5E0
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A616A mov ecx, [ebx+0x8D20]
    c.eax = c.esp + 0x10u;  // 002A6170 lea eax, [esp+0x10]
    Push(c, c.eax);  // 002A6174 push eax
    c.ecx = c.ecx + 0x1FCu;  // 002A6175 add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A6180);  // 002A617B call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 002A6180 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002A6189);  // 002A6184 call 0x0011D640
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6189 mov eax, [ebx+0x8D20]
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));  // 002A618F or byte ptr [eax+0x20C], 0x04
    c.edi = R32(c.ebx + 0x8D20u);  // 002A6196 mov edi, [ebx+0x8D20]
    c.eax = c.eax + 0x20Cu;  // 002A619C add eax, 0x20C
    c.edi = c.edi + 0x1C0u;  // 002A61A1 add edi, 0x1C0
    c.esi = c.ebp;  // 002A61A7 mov esi, ebp
    c.ecx = 0xCu;  // 002A61A9 mov ecx, 0x0C
    x86_rep_movs(c, kernel::g_base, 4);  // 002A61AE rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A61B0 mov eax, [ebx+0x8D20]
    c.edx = R32(c.eax);  // 002A61B6 mov edx, [eax]
    c.ebp = R32(c.ebp + 0x20u);  // 002A61B8 mov ebp, [ebp+0x20]
    c.edx = c.edx | 0x8u;  // 002A61BB or edx, 0x08
    W32(c.eax, c.edx);  // 002A61BE mov [eax], edx
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x8u);  // 002A61C0 or dword ptr [eax+0x0C], 0x08
    W32(c.eax + 0x1B8u, c.ebp);  // 002A61C4 mov [eax+0x1B8], ebp
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A61CA mov ecx, [ebx+0x8D20]
    c.esi = c.ebx;  // 002A61D0 mov esi, ebx
    W32(c.ecx + 0x208u, 0xFFFFFFFFu);  // 002A61D2 mov dword ptr [ecx+0x208], 0xFFFFFFFF
    CallAt(c, 0x00298E90, 0x002A61E1);  // 002A61DC call 0x00298E90
    c.edi = Pop(c);  // 002A61E1 pop edi
    c.esi = Pop(c);  // 002A61E2 pop esi
    c.ebp = Pop(c);  // 002A61E3 pop ebp
    c.ebx = Pop(c);  // 002A61E4 pop ebx
    c.esp = c.esp + 0x84u;  // 002A61E5 add esp, 0x84
    return Ret(c);  // 002A61EB ret
}

// FXCmd_Type5AtTransform (002A61F0): an effects command of kind 5 made (FXCmd_Alloc): its value (+0x12C) set, the
// script string at 0x971908 copied to +0x1FC, entity 0, the 12-word transform (the second argument) copied to +0x1C0
// and its +0x20 kept at +0x1B8, then queued (0x298E90)
void FXCmd_Type5AtTransform(X86Context& c) {
    Push(c, c.ebx);  // 002A61F0 push ebx
    c.ebx = R32(0x95F5B4u);  // 002A61F1 mov ebx, [0x0095F5B4]
    Push(c, c.ebp);  // 002A61F7 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002A61F8 mov ebp, [esp+0x10]
    Push(c, c.esi);  // 002A61FC push esi
    Push(c, c.edi);  // 002A61FD push edi
    Push(c, 0xFFFFFFFFu);  // 002A61FE push 0xFFFFFFFF
    Push(c, c.eax);  // 002A6200 push eax
    c.esi = c.ebx;  // 002A6201 mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A6208);  // 002A6203 call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6208 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x1u);  // 002A620E or dword ptr [eax], 0x01
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);  // 002A6211 and dword ptr [eax+0x0C], 0xFFFFFFFE
    W32(c.eax + 0x1B4u, 0x5u);  // 002A6215 mov dword ptr [eax+0x1B4], 0x05
    c.eax = R32(c.ebx + 0x8D20u);  // 002A621F mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x400u);  // 002A6225 or dword ptr [eax], 0x400
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFBFFu);  // 002A622B and dword ptr [eax+0x0C], 0xFFFFFBFF
    c.ecx = R32(c.esp + 0x14u);  // 002A6232 mov ecx, [esp+0x14]
    W32(c.eax + 0x12Cu, c.ecx);  // 002A6236 mov [eax+0x12C], ecx
    Push(c, 0x971908u);  // 002A623C push 0x971908
    c.ecx = c.esp + 0x1Cu;  // 002A6241 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D5E0, 0x002A624A);  // 002A6245 call 0x0011D5E0
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A624A mov ecx, [ebx+0x8D20]
    c.edx = c.esp + 0x18u;  // 002A6250 lea edx, [esp+0x18]
    Push(c, c.edx);  // 002A6254 push edx
    c.ecx = c.ecx + 0x1FCu;  // 002A6255 add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A6260);  // 002A625B call 0x0011D600
    c.ecx = c.esp + 0x18u;  // 002A6260 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x002A6269);  // 002A6264 call 0x0011D640
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6269 mov eax, [ebx+0x8D20]
    W32(c.eax + 0x208u, 0x0u);  // 002A626F mov dword ptr [eax+0x208], 0x00
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6279 mov eax, [ebx+0x8D20]
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));  // 002A627F or byte ptr [eax+0x20C], 0x04
    c.edi = R32(c.ebx + 0x8D20u);  // 002A6286 mov edi, [ebx+0x8D20]
    c.eax = c.eax + 0x20Cu;  // 002A628C add eax, 0x20C
    c.esi = c.ebp;  // 002A6291 mov esi, ebp
    c.edi = c.edi + 0x1C0u;  // 002A6293 add edi, 0x1C0
    c.ecx = 0xCu;  // 002A6299 mov ecx, 0x0C
    x86_rep_movs(c, kernel::g_base, 4);  // 002A629E rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A62A0 mov eax, [ebx+0x8D20]
    c.edx = R32(c.eax);  // 002A62A6 mov edx, [eax]
    c.ebp = R32(c.ebp + 0x20u);  // 002A62A8 mov ebp, [ebp+0x20]
    c.edx = c.edx | 0x8u;  // 002A62AB or edx, 0x08
    W32(c.eax, c.edx);  // 002A62AE mov [eax], edx
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x8u);  // 002A62B0 or dword ptr [eax+0x0C], 0x08
    c.esi = c.ebx;  // 002A62B4 mov esi, ebx
    W32(c.eax + 0x1B8u, c.ebp);  // 002A62B6 mov [eax+0x1B8], ebp
    CallAt(c, 0x00298E90, 0x002A62C1);  // 002A62BC call 0x00298E90
    c.edi = Pop(c);  // 002A62C1 pop edi
    c.esi = Pop(c);  // 002A62C2 pop esi
    c.ebp = Pop(c);  // 002A62C3 pop ebp
    c.ebx = Pop(c);  // 002A62C4 pop ebx
    return Ret(c);  // 002A62C5 ret
}

// FXCmd_PlayWeaponSound (002A62D0): an effects command of kind 4 (a weapon sound) made (FXCmd_Alloc): its sound name
// (+0x18, up to 0x7F) and value (+0x128) set, the script string at 0x971908 copied to +0x1FC, no tag (+0x20E -1) and
// no entity (+0x208 -1), then queued (0x298E90)
void FXCmd_PlayWeaponSound(X86Context& c) {
    c.esp = c.esp - 0x84u;  // 002A62D0 sub esp, 0x84
    Push(c, c.ebx);  // 002A62D6 push ebx
    c.ebx = R32(0x95F5B4u);  // 002A62D7 mov ebx, [0x0095F5B4]
    Push(c, c.esi);  // 002A62DD push esi
    Push(c, c.edi);  // 002A62DE push edi
    Push(c, 0xFFFFFFFFu);  // 002A62DF push 0xFFFFFFFF
    Push(c, c.eax);  // 002A62E1 push eax
    c.esi = c.ebx;  // 002A62E2 mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A62E9);  // 002A62E4 call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A62E9 mov eax, [ebx+0x8D20]
    c.esi = R32(c.eax);  // 002A62EF mov esi, [eax]
    c.ecx = R32(c.esp + 0x94u);  // 002A62F1 mov ecx, [esp+0x94]
    c.esi = c.esi | 0x1u;  // 002A62F8 or esi, 0x01
    W32(c.eax, c.esi);  // 002A62FB mov [eax], esi
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);  // 002A62FD and dword ptr [eax+0x0C], 0xFFFFFFFE
    Push(c, 0x7Fu);  // 002A6301 push 0x7F
    Push(c, c.ecx);  // 002A6303 push ecx
    c.edx = c.esp + 0x18u;  // 002A6304 lea edx, [esp+0x18]
    Push(c, c.edx);  // 002A6308 push edx
    W32(c.eax + 0x1B4u, 0x4u);  // 002A6309 mov dword ptr [eax+0x1B4], 0x04
    CallAt(c, 0x001EED80, 0x002A6318);  // 002A6313 call 0x001EED80
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6318 mov eax, [ebx+0x8D20]
    W8(c.esp + 0x9Bu, uint8_t(0x0u));  // 002A631E mov byte ptr [esp+0x9B], 0x00
    W32(c.eax, R32(c.eax) | 0x80u);  // 002A6326 or dword ptr [eax], 0x80
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFF7Fu);  // 002A632C and dword ptr [eax+0x0C], 0xFFFFFF7F
    c.edi = c.eax + 0x18u;  // 002A6333 lea edi, [eax+0x18]
    c.ecx = 0x20u;  // 002A6336 mov ecx, 0x20
    c.esi = c.esp + 0x1Cu;  // 002A633B lea esi, [esp+0x1C]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A633F rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6341 mov eax, [ebx+0x8D20]
    c.edi = R32(c.eax);  // 002A6347 mov edi, [eax]
    c.ecx = R32(c.esp + 0xA4u);  // 002A6349 mov ecx, [esp+0xA4]
    c.edi = c.edi | 0x200u;  // 002A6350 or edi, 0x200
    W32(c.eax, c.edi);  // 002A6356 mov [eax], edi
    c.esi = R32(c.eax + 0xCu);  // 002A6358 mov esi, [eax+0x0C]
    c.esi = c.esi & 0xFFFFFDFFu;  // 002A635B and esi, 0xFFFFFDFF
    c.esp = c.esp + 0xCu;  // 002A6361 add esp, 0x0C
    W32(c.eax + 0xCu, c.esi);  // 002A6364 mov [eax+0x0C], esi
    W32(c.eax + 0x128u, c.ecx);  // 002A6367 mov [eax+0x128], ecx
    Push(c, 0x971908u);  // 002A636D push 0x971908
    c.ecx = c.esp + 0x10u;  // 002A6372 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5E0, 0x002A637B);  // 002A6376 call 0x0011D5E0
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A637B mov ecx, [ebx+0x8D20]
    c.edx = c.esp + 0xCu;  // 002A6381 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 002A6385 push edx
    c.ecx = c.ecx + 0x1FCu;  // 002A6386 add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A6391);  // 002A638C call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 002A6391 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x002A639A);  // 002A6395 call 0x0011D640
    c.eax = R32(c.ebx + 0x8D20u);  // 002A639A mov eax, [ebx+0x8D20]
    W16(c.eax + 0x20Eu, uint16_t(0xFFFFu));  // 002A63A0 mov word ptr [eax+0x20E], 0xFFFF
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A63A9 mov ecx, [ebx+0x8D20]
    c.esi = c.ebx;  // 002A63AF mov esi, ebx
    W32(c.ecx + 0x208u, 0xFFFFFFFFu);  // 002A63B1 mov dword ptr [ecx+0x208], 0xFFFFFFFF
    CallAt(c, 0x00298E90, 0x002A63C0);  // 002A63BB call 0x00298E90
    c.edi = Pop(c);  // 002A63C0 pop edi
    c.esi = Pop(c);  // 002A63C1 pop esi
    c.ebx = Pop(c);  // 002A63C2 pop ebx
    c.esp = c.esp + 0x84u;  // 002A63C3 add esp, 0x84
    return Ret(c);  // 002A63C9 ret
}

// FXCmd_PlayWeaponSoundLoop (002A63D0): an effects command of kind 4 (a weapon sound) with its name, value and
// looped flag
void FXCmd_PlayWeaponSoundLoop(X86Context& c) {
    c.esp = c.esp - 0x84u;  // 002A63D0 sub esp, 0x84
    Push(c, c.ebx);  // 002A63D6 push ebx
    c.ebx = R32(0x95F5B4u);  // 002A63D7 mov ebx, [0x0095F5B4]
    Push(c, c.esi);  // 002A63DD push esi
    Push(c, c.edi);  // 002A63DE push edi
    Push(c, 0xFFFFFFFFu);  // 002A63DF push 0xFFFFFFFF
    Push(c, c.eax);  // 002A63E1 push eax
    c.esi = c.ebx;  // 002A63E2 mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A63E9);  // 002A63E4 call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A63E9 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x1u);  // 002A63EF or dword ptr [eax], 0x01
    c.edi = R32(c.eax + 0xCu);  // 002A63F2 mov edi, [eax+0x0C]
    c.ecx = R32(c.esp + 0x94u);  // 002A63F5 mov ecx, [esp+0x94]
    Push(c, 0x7Fu);  // 002A63FC push 0x7F
    Push(c, c.ecx);  // 002A63FE push ecx
    c.edx = c.esp + 0x18u;  // 002A63FF lea edx, [esp+0x18]
    c.edi = c.edi & 0xFFFFFFFEu;  // 002A6403 and edi, 0xFFFFFFFE
    W32(c.eax + 0xCu, c.edi);  // 002A6406 mov [eax+0x0C], edi
    Push(c, c.edx);  // 002A6409 push edx
    W32(c.eax + 0x1B4u, 0x4u);  // 002A640A mov dword ptr [eax+0x1B4], 0x04
    CallAt(c, 0x001EED80, 0x002A6419);  // 002A6414 call 0x001EED80
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6419 mov eax, [ebx+0x8D20]
    W8(c.esp + 0x9Bu, uint8_t(0x0u));  // 002A641F mov byte ptr [esp+0x9B], 0x00
    W32(c.eax, R32(c.eax) | 0x80u);  // 002A6427 or dword ptr [eax], 0x80
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFF7Fu);  // 002A642D and dword ptr [eax+0x0C], 0xFFFFFF7F
    c.edi = c.eax + 0x18u;  // 002A6434 lea edi, [eax+0x18]
    c.ecx = 0x20u;  // 002A6437 mov ecx, 0x20
    c.esi = c.esp + 0x1Cu;  // 002A643C lea esi, [esp+0x1C]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A6440 rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6442 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x200u);  // 002A6448 or dword ptr [eax], 0x200
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFDFFu);  // 002A644E and dword ptr [eax+0x0C], 0xFFFFFDFF
    c.ecx = R32(c.esp + 0xA4u);  // 002A6455 mov ecx, [esp+0xA4]
    c.esp = c.esp + 0xCu;  // 002A645C add esp, 0x0C
    W32(c.eax + 0x128u, c.ecx);  // 002A645F mov [eax+0x128], ecx
    Push(c, 0x971908u);  // 002A6465 push 0x971908
    c.ecx = c.esp + 0x10u;  // 002A646A lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5E0, 0x002A6473);  // 002A646E call 0x0011D5E0
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A6473 mov ecx, [ebx+0x8D20]
    c.edx = c.esp + 0xCu;  // 002A6479 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 002A647D push edx
    c.ecx = c.ecx + 0x1FCu;  // 002A647E add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A6489);  // 002A6484 call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 002A6489 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x002A6492);  // 002A648D call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x9Cu)));  // 002A6492 mov al, byte ptr [esp+0x9C]
    if ((c.eax & 0xFF) != 0) {  // 002A649B jz 0x002A64AB
        c.eax = R32(c.ebx + 0x8D20u);  // 002A649D mov eax, [ebx+0x8D20]
        c.eax = c.eax + 0x20Cu;  // 002A64A3 add eax, 0x20C
        W8(c.eax, uint8_t(uint32_t(R8(c.eax)) | 0x2u));  // 002A64A8 or byte ptr [eax], 0x02
    }
    c.eax = R32(c.ebx + 0x8D20u);  // 002A64AB mov eax, [ebx+0x8D20]
    W16(c.eax + 0x20Eu, uint16_t(0xFFFFu));  // 002A64B1 mov word ptr [eax+0x20E], 0xFFFF
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A64BA mov ecx, [ebx+0x8D20]
    c.esi = c.ebx;  // 002A64C0 mov esi, ebx
    W32(c.ecx + 0x208u, 0x6u);  // 002A64C2 mov dword ptr [ecx+0x208], 0x06
    CallAt(c, 0x00298E90, 0x002A64D1);  // 002A64CC call 0x00298E90
    c.edi = Pop(c);  // 002A64D1 pop edi
    c.esi = Pop(c);  // 002A64D2 pop esi
    c.ebx = Pop(c);  // 002A64D3 pop ebx
    c.esp = c.esp + 0x84u;  // 002A64D4 add esp, 0x84
    return Ret(c);  // 002A64DA ret
}

// FXCmd_PlayWeaponSoundAtBone (002A64E0): an effects command of kind 4 (a weapon sound) at an entity's bone (+0x20E;
// none when the entity's +0x248 is set) with its name and value
void FXCmd_PlayWeaponSoundAtBone(X86Context& c) {
    c.esp = c.esp - 0x84u;  // 002A64E0 sub esp, 0x84
    Push(c, c.ebx);  // 002A64E6 push ebx
    c.ebx = R32(0x95F5B4u);  // 002A64E7 mov ebx, [0x0095F5B4]
    Push(c, c.ebp);  // 002A64ED push ebp
    c.ebp = R32(c.esp + 0x90u);  // 002A64EE mov ebp, [esp+0x90]
    Push(c, c.esi);  // 002A64F5 push esi
    Push(c, c.edi);  // 002A64F6 push edi
    Push(c, 0xFFFFFFFFu);  // 002A64F7 push 0xFFFFFFFF
    Push(c, c.ebp);  // 002A64F9 push ebp
    c.esi = c.ebx;  // 002A64FA mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A6501);  // 002A64FC call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6501 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x1u);  // 002A6507 or dword ptr [eax], 0x01
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);  // 002A650A and dword ptr [eax+0x0C], 0xFFFFFFFE
    W32(c.eax + 0x1B4u, 0x4u);  // 002A650E mov dword ptr [eax+0x1B4], 0x04
    c.eax = R32(c.esp + 0x9Cu);  // 002A6518 mov eax, [esp+0x9C]
    Push(c, 0x7Fu);  // 002A651F push 0x7F
    Push(c, c.eax);  // 002A6521 push eax
    c.ecx = c.esp + 0x1Cu;  // 002A6522 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 002A6526 push ecx
    CallAt(c, 0x001EED80, 0x002A652C);  // 002A6527 call 0x001EED80
    c.eax = R32(c.ebx + 0x8D20u);  // 002A652C mov eax, [ebx+0x8D20]
    W8(c.esp + 0x9Fu, uint8_t(0x0u));  // 002A6532 mov byte ptr [esp+0x9F], 0x00
    W32(c.eax, R32(c.eax) | 0x80u);  // 002A653A or dword ptr [eax], 0x80
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFF7Fu);  // 002A6540 and dword ptr [eax+0x0C], 0xFFFFFF7F
    c.edi = c.eax + 0x18u;  // 002A6547 lea edi, [eax+0x18]
    c.ecx = 0x20u;  // 002A654A mov ecx, 0x20
    c.esi = c.esp + 0x20u;  // 002A654F lea esi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A6553 rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6555 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x200u);  // 002A655B or dword ptr [eax], 0x200
    c.ecx = R32(c.eax + 0xCu);  // 002A6561 mov ecx, [eax+0x0C]
    c.edx = R32(c.esp + 0xACu);  // 002A6564 mov edx, [esp+0xAC]
    c.ecx = c.ecx & 0xFFFFFDFFu;  // 002A656B and ecx, 0xFFFFFDFF
    c.esp = c.esp + 0xCu;  // 002A6571 add esp, 0x0C
    W32(c.eax + 0xCu, c.ecx);  // 002A6574 mov [eax+0x0C], ecx
    Push(c, 0x971908u);  // 002A6577 push 0x971908
    c.ecx = c.esp + 0x14u;  // 002A657C lea ecx, [esp+0x14]
    W32(c.eax + 0x128u, c.edx);  // 002A6580 mov [eax+0x128], edx
    CallAt(c, 0x0011D5E0, 0x002A658B);  // 002A6586 call 0x0011D5E0
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A658B mov ecx, [ebx+0x8D20]
    c.eax = c.esp + 0x10u;  // 002A6591 lea eax, [esp+0x10]
    Push(c, c.eax);  // 002A6595 push eax
    c.ecx = c.ecx + 0x1FCu;  // 002A6596 add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A65A1);  // 002A659C call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 002A65A1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002A65AA);  // 002A65A5 call 0x0011D640
    c.eax = R32(c.ebp + 0x248u);  // 002A65AA mov eax, [ebp+0x248]
    if (c.eax != 0) {  // 002A65B2 jz 0x002A65C5
        c.ecx = R32(c.ebx + 0x8D20u);  // 002A65B4 mov ecx, [ebx+0x8D20]
        W16(c.ecx + 0x20Eu, uint16_t(0xFFFFu));  // 002A65BA mov word ptr [ecx+0x20E], 0xFFFF
        goto loc_002A65DA;  // 002A65C3 jmp 0x002A65DA
    }
    c.edx = R32(c.ebx + 0x8D20u);  // 002A65C5 mov edx, [ebx+0x8D20]
    SetLow16(c.eax, uint32_t(R16(c.esp + 0xA4u)));  // 002A65CB mov ax, word ptr [esp+0xA4]
    W16(c.edx + 0x20Eu, uint16_t((c.eax & 0xFFFF)));  // 002A65D3 mov word ptr [edx+0x20E], ax
loc_002A65DA:
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A65DA mov ecx, [ebx+0x8D20]
    c.esi = c.ebx;  // 002A65E0 mov esi, ebx
    W32(c.ecx + 0x208u, 0x5u);  // 002A65E2 mov dword ptr [ecx+0x208], 0x05
    CallAt(c, 0x00298E90, 0x002A65F1);  // 002A65EC call 0x00298E90
    c.edi = Pop(c);  // 002A65F1 pop edi
    c.esi = Pop(c);  // 002A65F2 pop esi
    c.ebp = Pop(c);  // 002A65F3 pop ebp
    c.ebx = Pop(c);  // 002A65F4 pop ebx
    c.esp = c.esp + 0x84u;  // 002A65F5 add esp, 0x84
    return Ret(c);  // 002A65FB ret
}

// FXCmd_PlayWeaponSoundAtBoneEx (002A6600): the same as FXCmd_PlayWeaponSoundAtBone with one more value
void FXCmd_PlayWeaponSoundAtBoneEx(X86Context& c) {
    c.esp = c.esp - 0x84u;  // 002A6600 sub esp, 0x84
    Push(c, c.ebx);  // 002A6606 push ebx
    c.ebx = R32(0x95F5B4u);  // 002A6607 mov ebx, [0x0095F5B4]
    Push(c, c.ebp);  // 002A660D push ebp
    c.ebp = R32(c.esp + 0x90u);  // 002A660E mov ebp, [esp+0x90]
    Push(c, c.esi);  // 002A6615 push esi
    Push(c, c.edi);  // 002A6616 push edi
    Push(c, 0xFFFFFFFFu);  // 002A6617 push 0xFFFFFFFF
    Push(c, c.ebp);  // 002A6619 push ebp
    c.esi = c.ebx;  // 002A661A mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A6621);  // 002A661C call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6621 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x1u);  // 002A6627 or dword ptr [eax], 0x01
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);  // 002A662A and dword ptr [eax+0x0C], 0xFFFFFFFE
    W32(c.eax + 0x1B4u, 0x4u);  // 002A662E mov dword ptr [eax+0x1B4], 0x04
    c.eax = R32(c.esp + 0x9Cu);  // 002A6638 mov eax, [esp+0x9C]
    Push(c, 0x7Fu);  // 002A663F push 0x7F
    Push(c, c.eax);  // 002A6641 push eax
    c.ecx = c.esp + 0x1Cu;  // 002A6642 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 002A6646 push ecx
    CallAt(c, 0x001EED80, 0x002A664C);  // 002A6647 call 0x001EED80
    c.eax = R32(c.ebx + 0x8D20u);  // 002A664C mov eax, [ebx+0x8D20]
    W8(c.esp + 0x9Fu, uint8_t(0x0u));  // 002A6652 mov byte ptr [esp+0x9F], 0x00
    W32(c.eax, R32(c.eax) | 0x80u);  // 002A665A or dword ptr [eax], 0x80
    c.ecx = R32(c.eax + 0xCu);  // 002A6660 mov ecx, [eax+0x0C]
    c.edx = R32(c.esp + 0xACu);  // 002A6663 mov edx, [esp+0xAC]
    c.ecx = c.ecx & 0xFFFFFF7Fu;  // 002A666A and ecx, 0xFFFFFF7F
    W32(c.eax + 0xCu, c.ecx);  // 002A6670 mov [eax+0x0C], ecx
    c.edi = c.eax + 0x18u;  // 002A6673 lea edi, [eax+0x18]
    c.ecx = 0x20u;  // 002A6676 mov ecx, 0x20
    c.esi = c.esp + 0x20u;  // 002A667B lea esi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A667F rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6681 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x200u);  // 002A6687 or dword ptr [eax], 0x200
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFDFFu);  // 002A668D and dword ptr [eax+0x0C], 0xFFFFFDFF
    W32(c.eax + 0x128u, c.edx);  // 002A6694 mov [eax+0x128], edx
    c.eax = R32(c.ebx + 0x8D20u);  // 002A669A mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x800u);  // 002A66A0 or dword ptr [eax], 0x800
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x800u);  // 002A66A6 or dword ptr [eax+0x0C], 0x800
    c.ecx = R32(c.esp + 0xB4u);  // 002A66AD mov ecx, [esp+0xB4]
    c.esp = c.esp + 0xCu;  // 002A66B4 add esp, 0x0C
    W32(c.eax + 0xA0u, c.ecx);  // 002A66B7 mov [eax+0xA0], ecx
    Push(c, 0x971908u);  // 002A66BD push 0x971908
    c.ecx = c.esp + 0x14u;  // 002A66C2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5E0, 0x002A66CB);  // 002A66C6 call 0x0011D5E0
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A66CB mov ecx, [ebx+0x8D20]
    c.edx = c.esp + 0x10u;  // 002A66D1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 002A66D5 push edx
    c.ecx = c.ecx + 0x1FCu;  // 002A66D6 add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A66E1);  // 002A66DC call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 002A66E1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002A66EA);  // 002A66E5 call 0x0011D640
    c.eax = R32(c.ebp + 0x248u);  // 002A66EA mov eax, [ebp+0x248]
    if (c.eax != 0) {  // 002A66F2 jz 0x002A6705
        c.eax = R32(c.ebx + 0x8D20u);  // 002A66F4 mov eax, [ebx+0x8D20]
        W16(c.eax + 0x20Eu, uint16_t(0xFFFFu));  // 002A66FA mov word ptr [eax+0x20E], 0xFFFF
        goto loc_002A671A;  // 002A6703 jmp 0x002A671A
    }
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A6705 mov ecx, [ebx+0x8D20]
    SetLow16(c.edx, uint32_t(R16(c.esp + 0xA4u)));  // 002A670B mov dx, word ptr [esp+0xA4]
    W16(c.ecx + 0x20Eu, uint16_t((c.edx & 0xFFFF)));  // 002A6713 mov word ptr [ecx+0x20E], dx
loc_002A671A:
    c.eax = R32(c.ebx + 0x8D20u);  // 002A671A mov eax, [ebx+0x8D20]
    c.esi = c.ebx;  // 002A6720 mov esi, ebx
    W32(c.eax + 0x208u, 0x4u);  // 002A6722 mov dword ptr [eax+0x208], 0x04
    CallAt(c, 0x00298E90, 0x002A6731);  // 002A672C call 0x00298E90
    c.edi = Pop(c);  // 002A6731 pop edi
    c.esi = Pop(c);  // 002A6732 pop esi
    c.ebp = Pop(c);  // 002A6733 pop ebp
    c.ebx = Pop(c);  // 002A6734 pop ebx
    c.esp = c.esp + 0x84u;  // 002A6735 add esp, 0x84
    return Ret(c);  // 002A673B ret
}

// FXCmd_PlaySoundAliasAtPoint (002A6740): an effects command of kind 3 (a sound alias, name at +0x134 and as the
// script string) for an entity at a point, looped or not; nothing without a name
void FXCmd_PlaySoundAliasAtPoint(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x84u;  // 002A6740 sub esp, 0x84
    Push(c, c.ebp);  // 002A6746 push ebp
    c.ebp = R32(c.esp + 0x90u);  // 002A6747 mov ebp, [esp+0x90]
    if (c.ebp == 0) {  // 002A6750 jnz 0x002A675C
        c.eax = 0u;  // 002A6752 xor eax, eax
        c.ebp = Pop(c);  // 002A6754 pop ebp
        c.esp = c.esp + 0x84u;  // 002A6755 add esp, 0x84
        return Ret(c);  // 002A675B ret
    }
    c.eax = R32(c.esp + 0x8Cu);  // 002A675C mov eax, [esp+0x8C]
    Push(c, c.ebx);  // 002A6763 push ebx
    c.ebx = R32(0x95F5B4u);  // 002A6764 mov ebx, [0x0095F5B4]
    Push(c, c.esi);  // 002A676A push esi
    Push(c, c.edi);  // 002A676B push edi
    Push(c, 0xFFFFFFFFu);  // 002A676C push 0xFFFFFFFF
    Push(c, c.eax);  // 002A676E push eax
    c.esi = c.ebx;  // 002A676F mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A6776);  // 002A6771 call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6776 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x1u);  // 002A677C or dword ptr [eax], 0x01
    c.edx = R32(c.eax + 0xCu);  // 002A677F mov edx, [eax+0x0C]
    Push(c, 0x7Fu);  // 002A6782 push 0x7F
    c.edx = c.edx & 0xFFFFFFFEu;  // 002A6784 and edx, 0xFFFFFFFE
    c.ecx = c.esp + 0x18u;  // 002A6787 lea ecx, [esp+0x18]
    Push(c, c.ebp);  // 002A678B push ebp
    W32(c.eax + 0xCu, c.edx);  // 002A678C mov [eax+0x0C], edx
    Push(c, c.ecx);  // 002A678F push ecx
    W32(c.eax + 0x1B4u, 0x3u);  // 002A6790 mov dword ptr [eax+0x1B4], 0x03
    CallAt(c, 0x001EED80, 0x002A679F);  // 002A679A call 0x001EED80
    c.eax = R32(c.ebx + 0x8D20u);  // 002A679F mov eax, [ebx+0x8D20]
    W8(c.esp + 0x9Fu, uint8_t(0x0u));  // 002A67A5 mov byte ptr [esp+0x9F], 0x00
    W32(c.eax, R32(c.eax) | 0x40u);  // 002A67AD or dword ptr [eax], 0x40
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFBFu);  // 002A67B0 and dword ptr [eax+0x0C], 0xFFFFFFBF
    c.edi = c.eax + 0x134u;  // 002A67B4 lea edi, [eax+0x134]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xB0u)));  // 002A67BA mov al, byte ptr [esp+0xB0]
    c.esp = c.esp + 0xCu;  // 002A67C1 add esp, 0x0C
    ua = (c.eax & 0xFF);
    c.ecx = 0x20u;  // 002A67C6 mov ecx, 0x20
    c.esi = c.esp + 0x14u;  // 002A67CB lea esi, [esp+0x14]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A67CF rep movsd
    if (ua != 0) {  // 002A67D1 jz 0x002A67E1
        c.eax = R32(c.ebx + 0x8D20u);  // 002A67D3 mov eax, [ebx+0x8D20]
        c.eax = c.eax + 0x20Cu;  // 002A67D9 add eax, 0x20C
        W8(c.eax, uint8_t(uint32_t(R8(c.eax)) | 0x2u));  // 002A67DE or byte ptr [eax], 0x02
    }
    c.eax = R32(c.ebx + 0x8D20u);  // 002A67E1 mov eax, [ebx+0x8D20]
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x1u));  // 002A67E7 or byte ptr [eax+0x20C], 0x01
    c.edx = R32(c.ebx + 0x8D20u);  // 002A67EE mov edx, [ebx+0x8D20]
    c.eax = c.eax + 0x20Cu;  // 002A67F4 add eax, 0x20C
    c.eax = R32(c.esp + 0xA0u);  // 002A67F9 mov eax, [esp+0xA0]
    c.ecx = R32(c.eax);  // 002A6800 mov ecx, [eax]
    W32(c.edx + 0x1D0u, c.ecx);  // 002A6802 mov [edx+0x1D0], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002A6808 mov ecx, [eax+0x04]
    c.edx = R32(c.ebx + 0x8D20u);  // 002A680B mov edx, [ebx+0x8D20]
    W32(c.edx + 0x1D4u, c.ecx);  // 002A6811 mov [edx+0x1D4], ecx
    c.edx = R32(c.ebx + 0x8D20u);  // 002A6817 mov edx, [ebx+0x8D20]
    c.eax = R32(c.eax + 0x8u);  // 002A681D mov eax, [eax+0x08]
    Push(c, c.ebp);  // 002A6820 push ebp
    c.ecx = c.esp + 0x14u;  // 002A6821 lea ecx, [esp+0x14]
    W32(c.edx + 0x1D8u, c.eax);  // 002A6825 mov [edx+0x1D8], eax
    CallAt(c, 0x0011EB50, 0x002A6830);  // 002A682B call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 002A6830 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 002A6834 push ecx
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A6835 mov ecx, [ebx+0x8D20]
    c.ecx = c.ecx + 0x1FCu;  // 002A683B add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A6846);  // 002A6841 call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 002A6846 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002A684F);  // 002A684A call 0x0011D640
    c.edx = R32(c.ebx + 0x8D20u);  // 002A684F mov edx, [ebx+0x8D20]
    c.esi = c.ebx;  // 002A6855 mov esi, ebx
    W32(c.edx + 0x208u, 0xFFFFFFFFu);  // 002A6857 mov dword ptr [edx+0x208], 0xFFFFFFFF
    CallAt(c, 0x00298E90, 0x002A6866);  // 002A6861 call 0x00298E90
    c.edi = Pop(c);  // 002A6866 pop edi
    c.esi = Pop(c);  // 002A6867 pop esi
    c.ebx = Pop(c);  // 002A6868 pop ebx
    c.ebp = Pop(c);  // 002A6869 pop ebp
    c.esp = c.esp + 0x84u;  // 002A686A add esp, 0x84
    return Ret(c);  // 002A6870 ret
}

// FXCmd_PlaySoundAliasMode7 (002A6880): an effects command of kind 3 (a sound alias) for an entity with a value
// (mode 7); nothing without a name
void FXCmd_PlaySoundAliasMode7(X86Context& c) {
    c.esp = c.esp - 0x84u;  // 002A6880 sub esp, 0x84
    Push(c, c.ebp);  // 002A6886 push ebp
    c.ebp = R32(c.esp + 0x90u);  // 002A6887 mov ebp, [esp+0x90]
    if (c.ebp == 0) {  // 002A6890 jnz 0x002A689C
        c.eax = 0u;  // 002A6892 xor eax, eax
        c.ebp = Pop(c);  // 002A6894 pop ebp
        c.esp = c.esp + 0x84u;  // 002A6895 add esp, 0x84
        return Ret(c);  // 002A689B ret
    }
    c.eax = R32(c.esp + 0x8Cu);  // 002A689C mov eax, [esp+0x8C]
    Push(c, c.ebx);  // 002A68A3 push ebx
    c.ebx = R32(0x95F5B4u);  // 002A68A4 mov ebx, [0x0095F5B4]
    Push(c, c.esi);  // 002A68AA push esi
    Push(c, c.edi);  // 002A68AB push edi
    Push(c, 0xFFFFFFFFu);  // 002A68AC push 0xFFFFFFFF
    Push(c, c.eax);  // 002A68AE push eax
    c.esi = c.ebx;  // 002A68AF mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A68B6);  // 002A68B1 call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A68B6 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x1u);  // 002A68BC or dword ptr [eax], 0x01
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);  // 002A68BF and dword ptr [eax+0x0C], 0xFFFFFFFE
    Push(c, 0x7Fu);  // 002A68C3 push 0x7F
    c.ecx = c.esp + 0x18u;  // 002A68C5 lea ecx, [esp+0x18]
    Push(c, c.ebp);  // 002A68C9 push ebp
    Push(c, c.ecx);  // 002A68CA push ecx
    W32(c.eax + 0x1B4u, 0x3u);  // 002A68CB mov dword ptr [eax+0x1B4], 0x03
    CallAt(c, 0x001EED80, 0x002A68DA);  // 002A68D5 call 0x001EED80
    c.eax = R32(c.ebx + 0x8D20u);  // 002A68DA mov eax, [ebx+0x8D20]
    W8(c.esp + 0x9Fu, uint8_t(0x0u));  // 002A68E0 mov byte ptr [esp+0x9F], 0x00
    W32(c.eax, R32(c.eax) | 0x40u);  // 002A68E8 or dword ptr [eax], 0x40
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFBFu);  // 002A68EB and dword ptr [eax+0x0C], 0xFFFFFFBF
    c.edi = c.eax + 0x134u;  // 002A68EF lea edi, [eax+0x134]
    c.ecx = 0x20u;  // 002A68F5 mov ecx, 0x20
    c.esi = c.esp + 0x20u;  // 002A68FA lea esi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A68FE rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6900 mov eax, [ebx+0x8D20]
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x2u));  // 002A6906 or byte ptr [eax+0x20C], 0x02
    c.esp = c.esp + 0xCu;  // 002A690D add esp, 0x0C
    c.eax = c.eax + 0x20Cu;  // 002A6910 add eax, 0x20C
    Push(c, c.ebp);  // 002A6915 push ebp
    c.ecx = c.esp + 0x14u;  // 002A6916 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x002A691F);  // 002A691A call 0x0011EB50
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A691F mov ecx, [ebx+0x8D20]
    c.edx = c.esp + 0x10u;  // 002A6925 lea edx, [esp+0x10]
    Push(c, c.edx);  // 002A6929 push edx
    c.ecx = c.ecx + 0x1FCu;  // 002A692A add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A6935);  // 002A6930 call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 002A6935 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002A693E);  // 002A6939 call 0x0011D640
    c.eax = R32(c.ebx + 0x8D20u);  // 002A693E mov eax, [ebx+0x8D20]
    c.ecx = R32(c.esp + 0xA0u);  // 002A6944 mov ecx, [esp+0xA0]
    W32(c.eax + 0x200u, c.ecx);  // 002A694B mov [eax+0x200], ecx
    c.edx = R32(c.ebx + 0x8D20u);  // 002A6951 mov edx, [ebx+0x8D20]
    W32(c.edx + 0x208u, 0x7u);  // 002A6957 mov dword ptr [edx+0x208], 0x07
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6961 mov eax, [ebx+0x8D20]
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x8u));  // 002A6967 or byte ptr [eax+0x20C], 0x08
    c.eax = c.eax + 0x20Cu;  // 002A696E add eax, 0x20C
    c.esi = c.ebx;  // 002A6973 mov esi, ebx
    CallAt(c, 0x00298E90, 0x002A697A);  // 002A6975 call 0x00298E90
    c.edi = Pop(c);  // 002A697A pop edi
    c.esi = Pop(c);  // 002A697B pop esi
    c.ebx = Pop(c);  // 002A697C pop ebx
    c.ebp = Pop(c);  // 002A697D pop ebp
    c.esp = c.esp + 0x84u;  // 002A697E add esp, 0x84
    return Ret(c);  // 002A6984 ret
}

// FXCmd_PlaySoundAlias (002A6990): an effects command of kind 3 (a sound alias) for the entity (ecx) with the looped
// flag, handle and flag 8
void FXCmd_PlaySoundAlias(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x84u;  // 002A6990 sub esp, 0x84
    Push(c, c.ebp);  // 002A6996 push ebp
    c.ebp = R32(c.esp + 0x8Cu);  // 002A6997 mov ebp, [esp+0x8C]
    if (c.ebp == 0) {  // 002A69A0 jnz 0x002A69AC
        c.eax = 0u;  // 002A69A2 xor eax, eax
        c.ebp = Pop(c);  // 002A69A4 pop ebp
        c.esp = c.esp + 0x84u;  // 002A69A5 add esp, 0x84
        return Ret(c);  // 002A69AB ret
    }
    c.eax = R32(c.esp + 0x94u);  // 002A69AC mov eax, [esp+0x94]
    Push(c, c.ebx);  // 002A69B3 push ebx
    c.ebx = R32(0x95F5B4u);  // 002A69B4 mov ebx, [0x0095F5B4]
    Push(c, c.esi);  // 002A69BA push esi
    Push(c, c.edi);  // 002A69BB push edi
    Push(c, c.eax);  // 002A69BC push eax
    Push(c, c.ecx);  // 002A69BD push ecx
    c.esi = c.ebx;  // 002A69BE mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A69C5);  // 002A69C0 call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A69C5 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x1u);  // 002A69CB or dword ptr [eax], 0x01
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);  // 002A69CE and dword ptr [eax+0x0C], 0xFFFFFFFE
    Push(c, 0x7Fu);  // 002A69D2 push 0x7F
    c.edx = c.esp + 0x18u;  // 002A69D4 lea edx, [esp+0x18]
    Push(c, c.ebp);  // 002A69D8 push ebp
    Push(c, c.edx);  // 002A69D9 push edx
    W32(c.eax + 0x1B4u, 0x3u);  // 002A69DA mov dword ptr [eax+0x1B4], 0x03
    CallAt(c, 0x001EED80, 0x002A69E9);  // 002A69E4 call 0x001EED80
    c.eax = R32(c.ebx + 0x8D20u);  // 002A69E9 mov eax, [ebx+0x8D20]
    W8(c.esp + 0x9Fu, uint8_t(0x0u));  // 002A69EF mov byte ptr [esp+0x9F], 0x00
    W32(c.eax, R32(c.eax) | 0x40u);  // 002A69F7 or dword ptr [eax], 0x40
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFBFu);  // 002A69FA and dword ptr [eax+0x0C], 0xFFFFFFBF
    c.edi = c.eax + 0x134u;  // 002A69FE lea edi, [eax+0x134]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xA8u)));  // 002A6A04 mov al, byte ptr [esp+0xA8]
    c.esp = c.esp + 0xCu;  // 002A6A0B add esp, 0x0C
    ua = (c.eax & 0xFF);
    c.ecx = 0x20u;  // 002A6A10 mov ecx, 0x20
    c.esi = c.esp + 0x14u;  // 002A6A15 lea esi, [esp+0x14]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A6A19 rep movsd
    if (ua != 0) {  // 002A6A1B jz 0x002A6A2B
        c.eax = R32(c.ebx + 0x8D20u);  // 002A6A1D mov eax, [ebx+0x8D20]
        c.eax = c.eax + 0x20Cu;  // 002A6A23 add eax, 0x20C
        W8(c.eax, uint8_t(uint32_t(R8(c.eax)) | 0x2u));  // 002A6A28 or byte ptr [eax], 0x02
    }
    Push(c, c.ebp);  // 002A6A2B push ebp
    c.ecx = c.esp + 0x14u;  // 002A6A2C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x002A6A35);  // 002A6A30 call 0x0011EB50
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A6A35 mov ecx, [ebx+0x8D20]
    c.eax = c.esp + 0x10u;  // 002A6A3B lea eax, [esp+0x10]
    Push(c, c.eax);  // 002A6A3F push eax
    c.ecx = c.ecx + 0x1FCu;  // 002A6A40 add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A6A4B);  // 002A6A46 call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 002A6A4B lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002A6A54);  // 002A6A4F call 0x0011D640
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A6A54 mov ecx, [ebx+0x8D20]
    W32(c.ecx + 0x208u, 0xFFFFFFFFu);  // 002A6A5A mov dword ptr [ecx+0x208], 0xFFFFFFFF
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6A64 mov eax, [ebx+0x8D20]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0xA4u)));  // 002A6A6A mov cl, byte ptr [esp+0xA4]
    c.eax = c.eax + 0x20Cu;  // 002A6A71 add eax, 0x20C
    if ((c.ecx & 0xFF) != 0) {  // 002A6A78 jz 0x002A6A8F
        W8(c.eax, uint8_t(uint32_t(R8(c.eax)) | 0x8u));  // 002A6A7A or byte ptr [eax], 0x08
        c.esi = c.ebx;  // 002A6A7D mov esi, ebx
        CallAt(c, 0x00298E90, 0x002A6A84);  // 002A6A7F call 0x00298E90
        c.edi = Pop(c);  // 002A6A84 pop edi
        c.esi = Pop(c);  // 002A6A85 pop esi
        c.ebx = Pop(c);  // 002A6A86 pop ebx
        c.ebp = Pop(c);  // 002A6A87 pop ebp
        c.esp = c.esp + 0x84u;  // 002A6A88 add esp, 0x84
        return Ret(c);  // 002A6A8E ret
    }
    W8(c.eax, uint8_t(uint32_t(R8(c.eax)) & 0xF7u));  // 002A6A8F and byte ptr [eax], 0xF7
    c.esi = c.ebx;  // 002A6A92 mov esi, ebx
    CallAt(c, 0x00298E90, 0x002A6A99);  // 002A6A94 call 0x00298E90
    c.edi = Pop(c);  // 002A6A99 pop edi
    c.esi = Pop(c);  // 002A6A9A pop esi
    c.ebx = Pop(c);  // 002A6A9B pop ebx
    c.ebp = Pop(c);  // 002A6A9C pop ebp
    c.esp = c.esp + 0x84u;  // 002A6A9D add esp, 0x84
    return Ret(c);  // 002A6AA3 ret
}

// FXCmd_Type2AtTransform (002A6AB0): an effects command of kind 2 made (FXCmd_Alloc): the script string at 0x971908
// copied to +0x1FC, the 12-word transform (the argument) copied to +0x1C0 and its +0x20 kept at +0x1B8, entity 3,
// then queued (0x298E90)
void FXCmd_Type2AtTransform(X86Context& c) {
    Push(c, c.ebx);  // 002A6AB0 push ebx
    c.ebx = R32(0x95F5B4u);  // 002A6AB1 mov ebx, [0x0095F5B4]
    Push(c, c.ebp);  // 002A6AB7 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002A6AB8 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002A6ABC push esi
    Push(c, c.edi);  // 002A6ABD push edi
    Push(c, 0xFFFFFFFFu);  // 002A6ABE push 0xFFFFFFFF
    Push(c, c.eax);  // 002A6AC0 push eax
    c.esi = c.ebx;  // 002A6AC1 mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A6AC8);  // 002A6AC3 call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6AC8 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x1u);  // 002A6ACE or dword ptr [eax], 0x01
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);  // 002A6AD1 and dword ptr [eax+0x0C], 0xFFFFFFFE
    Push(c, 0x971908u);  // 002A6AD5 push 0x971908
    c.ecx = c.esp + 0x18u;  // 002A6ADA lea ecx, [esp+0x18]
    W32(c.eax + 0x1B4u, 0x2u);  // 002A6ADE mov dword ptr [eax+0x1B4], 0x02
    CallAt(c, 0x0011D5E0, 0x002A6AED);  // 002A6AE8 call 0x0011D5E0
    c.ecx = c.esp + 0x14u;  // 002A6AED lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002A6AF1 push ecx
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A6AF2 mov ecx, [ebx+0x8D20]
    c.ecx = c.ecx + 0x1FCu;  // 002A6AF8 add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A6B03);  // 002A6AFE call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 002A6B03 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x002A6B0C);  // 002A6B07 call 0x0011D640
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6B0C mov eax, [ebx+0x8D20]
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));  // 002A6B12 or byte ptr [eax+0x20C], 0x04
    c.edi = R32(c.ebx + 0x8D20u);  // 002A6B19 mov edi, [ebx+0x8D20]
    c.eax = c.eax + 0x20Cu;  // 002A6B1F add eax, 0x20C
    c.esi = c.ebp;  // 002A6B24 mov esi, ebp
    c.edi = c.edi + 0x1C0u;  // 002A6B26 add edi, 0x1C0
    c.ecx = 0xCu;  // 002A6B2C mov ecx, 0x0C
    x86_rep_movs(c, kernel::g_base, 4);  // 002A6B31 rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6B33 mov eax, [ebx+0x8D20]
    c.edx = R32(c.eax);  // 002A6B39 mov edx, [eax]
    c.ebp = R32(c.ebp + 0x20u);  // 002A6B3B mov ebp, [ebp+0x20]
    c.edx = c.edx | 0x8u;  // 002A6B3E or edx, 0x08
    W32(c.eax, c.edx);  // 002A6B41 mov [eax], edx
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x8u);  // 002A6B43 or dword ptr [eax+0x0C], 0x08
    W32(c.eax + 0x1B8u, c.ebp);  // 002A6B47 mov [eax+0x1B8], ebp
    c.edx = R32(c.ebx + 0x8D20u);  // 002A6B4D mov edx, [ebx+0x8D20]
    c.esi = c.ebx;  // 002A6B53 mov esi, ebx
    W32(c.edx + 0x208u, 0x3u);  // 002A6B55 mov dword ptr [edx+0x208], 0x03
    CallAt(c, 0x00298E90, 0x002A6B64);  // 002A6B5F call 0x00298E90
    c.edi = Pop(c);  // 002A6B64 pop edi
    c.esi = Pop(c);  // 002A6B65 pop esi
    c.ebp = Pop(c);  // 002A6B66 pop ebp
    c.ebx = Pop(c);  // 002A6B67 pop ebx
    return Ret(c);  // 002A6B68 ret
}

// FXCmd_Type1AtTransform (002A6B70): unless the entity (eax) has a client (+0x23C) with +0x58C set: an effects
// command of kind 1 made (FXCmd_Alloc) with its value (+0xA4), the script string at 0x971908 copied to +0x1FC, the
// 12-word transform (the second argument) copied to +0x1C0, entity 2, then queued (0x298E90); else 0 (in: EAX)
void FXCmd_Type1AtTransform(X86Context& c) {
    Push(c, c.ecx);  // 002A6B70 push ecx
    c.ecx = R32(c.eax + 0x23Cu);  // 002A6B71 mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_002A6B89;  // 002A6B79 jz 0x002A6B89
    c.edx = R32(c.ecx + 0x58Cu);  // 002A6B7B mov edx, [ecx+0x58C]
    if (c.edx == 0) goto loc_002A6B89;  // 002A6B83 jz 0x002A6B89
    c.eax = 0u;  // 002A6B85 xor eax, eax
    c.ecx = Pop(c);  // 002A6B87 pop ecx
    return Ret(c);  // 002A6B88 ret
loc_002A6B89:
    Push(c, c.ebx);  // 002A6B89 push ebx
    c.ebx = R32(0x95F5B4u);  // 002A6B8A mov ebx, [0x0095F5B4]
    Push(c, c.esi);  // 002A6B90 push esi
    Push(c, c.edi);  // 002A6B91 push edi
    Push(c, 0xFFFFFFFFu);  // 002A6B92 push 0xFFFFFFFF
    Push(c, c.eax);  // 002A6B94 push eax
    c.esi = c.ebx;  // 002A6B95 mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A6B9C);  // 002A6B97 call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6B9C mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x1u);  // 002A6BA2 or dword ptr [eax], 0x01
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);  // 002A6BA5 and dword ptr [eax+0x0C], 0xFFFFFFFE
    W32(c.eax + 0x1B4u, 0x1u);  // 002A6BA9 mov dword ptr [eax+0x1B4], 0x01
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6BB3 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x4u);  // 002A6BB9 or dword ptr [eax], 0x04
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFBu);  // 002A6BBC and dword ptr [eax+0x0C], 0xFFFFFFFB
    c.ecx = R32(c.esp + 0x14u);  // 002A6BC0 mov ecx, [esp+0x14]
    W32(c.eax + 0xA4u, c.ecx);  // 002A6BC4 mov [eax+0xA4], ecx
    Push(c, 0x971908u);  // 002A6BCA push 0x971908
    c.ecx = c.esp + 0x10u;  // 002A6BCF lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5E0, 0x002A6BD8);  // 002A6BD3 call 0x0011D5E0
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A6BD8 mov ecx, [ebx+0x8D20]
    c.edx = c.esp + 0xCu;  // 002A6BDE lea edx, [esp+0x0C]
    Push(c, c.edx);  // 002A6BE2 push edx
    c.ecx = c.ecx + 0x1FCu;  // 002A6BE3 add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A6BEE);  // 002A6BE9 call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 002A6BEE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x002A6BF7);  // 002A6BF2 call 0x0011D640
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6BF7 mov eax, [ebx+0x8D20]
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));  // 002A6BFD or byte ptr [eax+0x20C], 0x04
    c.edi = R32(c.ebx + 0x8D20u);  // 002A6C04 mov edi, [ebx+0x8D20]
    c.esi = R32(c.esp + 0x18u);  // 002A6C0A mov esi, [esp+0x18]
    c.eax = c.eax + 0x20Cu;  // 002A6C0E add eax, 0x20C
    c.edi = c.edi + 0x1C0u;  // 002A6C13 add edi, 0x1C0
    c.ecx = 0xCu;  // 002A6C19 mov ecx, 0x0C
    x86_rep_movs(c, kernel::g_base, 4);  // 002A6C1E rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6C20 mov eax, [ebx+0x8D20]
    c.esi = c.ebx;  // 002A6C26 mov esi, ebx
    W32(c.eax + 0x208u, 0x2u);  // 002A6C28 mov dword ptr [eax+0x208], 0x02
    CallAt(c, 0x00298E90, 0x002A6C37);  // 002A6C32 call 0x00298E90
    c.edi = Pop(c);  // 002A6C37 pop edi
    c.esi = Pop(c);  // 002A6C38 pop esi
    c.ebx = Pop(c);  // 002A6C39 pop ebx
    c.ecx = Pop(c);  // 002A6C3A pop ecx
    return Ret(c);  // 002A6C3B ret
}

// FXCmd_Type0AtTransform (002A6C40): unless the entity's client (+0x23C) has +0x58C set: an effects command of kind
// 0 with its value and transform; else 0 (in: EAX)
void FXCmd_Type0AtTransform(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 002A6C40 push ecx
    c.ecx = R32(c.eax + 0x23Cu);  // 002A6C41 mov ecx, [eax+0x23C]
    ua = c.ecx;
    Push(c, c.ebp);  // 002A6C49 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002A6C4A mov ebp, [esp+0x10]
    if (ua == 0) goto loc_002A6C5F;  // 002A6C4E jz 0x002A6C5F
    c.edx = R32(c.ecx + 0x58Cu);  // 002A6C50 mov edx, [ecx+0x58C]
    if (c.edx == 0) goto loc_002A6C5F;  // 002A6C58 jz 0x002A6C5F
    c.eax = 0u;  // 002A6C5A xor eax, eax
    c.ebp = Pop(c);  // 002A6C5C pop ebp
    c.ecx = Pop(c);  // 002A6C5D pop ecx
    return Ret(c);  // 002A6C5E ret
loc_002A6C5F:
    Push(c, c.ebx);  // 002A6C5F push ebx
    c.ebx = R32(0x95F5B4u);  // 002A6C60 mov ebx, [0x0095F5B4]
    Push(c, c.esi);  // 002A6C66 push esi
    Push(c, c.edi);  // 002A6C67 push edi
    Push(c, 0xFFFFFFFFu);  // 002A6C68 push 0xFFFFFFFF
    Push(c, c.eax);  // 002A6C6A push eax
    c.esi = c.ebx;  // 002A6C6B mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A6C72);  // 002A6C6D call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6C72 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x1u);  // 002A6C78 or dword ptr [eax], 0x01
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);  // 002A6C7B and dword ptr [eax+0x0C], 0xFFFFFFFE
    W32(c.eax + 0x1B4u, 0x0u);  // 002A6C7F mov dword ptr [eax+0x1B4], 0x00
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6C89 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x4u);  // 002A6C8F or dword ptr [eax], 0x04
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFBu);  // 002A6C92 and dword ptr [eax+0x0C], 0xFFFFFFFB
    c.ecx = R32(c.esp + 0x18u);  // 002A6C96 mov ecx, [esp+0x18]
    W32(c.eax + 0xA4u, c.ecx);  // 002A6C9A mov [eax+0xA4], ecx
    Push(c, 0x971908u);  // 002A6CA0 push 0x971908
    c.ecx = c.esp + 0x14u;  // 002A6CA5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5E0, 0x002A6CAE);  // 002A6CA9 call 0x0011D5E0
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A6CAE mov ecx, [ebx+0x8D20]
    c.edx = c.esp + 0x10u;  // 002A6CB4 lea edx, [esp+0x10]
    Push(c, c.edx);  // 002A6CB8 push edx
    c.ecx = c.ecx + 0x1FCu;  // 002A6CB9 add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A6CC4);  // 002A6CBF call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 002A6CC4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002A6CCD);  // 002A6CC8 call 0x0011D640
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6CCD mov eax, [ebx+0x8D20]
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));  // 002A6CD3 or byte ptr [eax+0x20C], 0x04
    c.edi = R32(c.ebx + 0x8D20u);  // 002A6CDA mov edi, [ebx+0x8D20]
    c.eax = c.eax + 0x20Cu;  // 002A6CE0 add eax, 0x20C
    c.edi = c.edi + 0x1C0u;  // 002A6CE5 add edi, 0x1C0
    c.ecx = 0xCu;  // 002A6CEB mov ecx, 0x0C
    c.esi = c.ebp;  // 002A6CF0 mov esi, ebp
    x86_rep_movs(c, kernel::g_base, 4);  // 002A6CF2 rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6CF4 mov eax, [ebx+0x8D20]
    c.esi = R32(c.eax);  // 002A6CFA mov esi, [eax]
    c.ecx = R32(c.ebp + 0x20u);  // 002A6CFC mov ecx, [ebp+0x20]
    c.esi = c.esi | 0x8u;  // 002A6CFF or esi, 0x08
    W32(c.eax, c.esi);  // 002A6D02 mov [eax], esi
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x8u);  // 002A6D04 or dword ptr [eax+0x0C], 0x08
    W32(c.eax + 0x1B8u, c.ecx);  // 002A6D08 mov [eax+0x1B8], ecx
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6D0E mov eax, [ebx+0x8D20]
    c.esi = c.ebx;  // 002A6D14 mov esi, ebx
    W32(c.eax + 0x208u, 0x1u);  // 002A6D16 mov dword ptr [eax+0x208], 0x01
    CallAt(c, 0x00298E90, 0x002A6D25);  // 002A6D20 call 0x00298E90
    c.edi = Pop(c);  // 002A6D25 pop edi
    c.esi = Pop(c);  // 002A6D26 pop esi
    c.ebx = Pop(c);  // 002A6D27 pop ebx
    c.ebp = Pop(c);  // 002A6D28 pop ebp
    c.ecx = Pop(c);  // 002A6D29 pop ecx
    return Ret(c);  // 002A6D2A ret
}

// FXCmd_SetName (002A6D30): when eax is set, a command allocated (FXCmd_Alloc), flagged, its kind set to 3, the name
// argument copied (0x1EED80, at most 0x7F) to its +0x134 and committed (FXCmd_Commit) (ret 4) (in: EAX, EBX)
void FXCmd_SetName(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 002A6D30 sub esp, 0x80
    if (c.eax == 0) {  // 002A6D38 jnz 0x002A6D43
        c.esp = c.esp + 0x80u;  // 002A6D3A add esp, 0x80
        return Ret(c, 0x4);  // 002A6D40 ret 0x04
    }
    Push(c, c.esi);  // 002A6D43 push esi
    Push(c, c.edi);  // 002A6D44 push edi
    Push(c, c.ecx);  // 002A6D45 push ecx
    Push(c, c.eax);  // 002A6D46 push eax
    c.esi = c.ebx;  // 002A6D47 mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A6D4E);  // 002A6D49 call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6D4E mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x1u);  // 002A6D54 or dword ptr [eax], 0x01
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);  // 002A6D57 and dword ptr [eax+0x0C], 0xFFFFFFFE
    c.edx = R32(c.esp + 0x8Cu);  // 002A6D5B mov edx, [esp+0x8C]
    Push(c, 0x7Fu);  // 002A6D62 push 0x7F
    W32(c.eax + 0x1B4u, 0x3u);  // 002A6D64 mov dword ptr [eax+0x1B4], 0x03
    Push(c, c.edx);  // 002A6D6E push edx
    c.eax = c.esp + 0x10u;  // 002A6D6F lea eax, [esp+0x10]
    Push(c, c.eax);  // 002A6D73 push eax
    CallAt(c, 0x001EED80, 0x002A6D79);  // 002A6D74 call 0x001EED80
    c.eax = R32(c.ebx + 0x8D20u);  // 002A6D79 mov eax, [ebx+0x8D20]
    W8(c.esp + 0x93u, uint8_t(0x0u));  // 002A6D7F mov byte ptr [esp+0x93], 0x00
    W32(c.eax, R32(c.eax) | 0x40u);  // 002A6D87 or dword ptr [eax], 0x40
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFBFu);  // 002A6D8A and dword ptr [eax+0x0C], 0xFFFFFFBF
    c.edi = c.eax + 0x134u;  // 002A6D8E lea edi, [eax+0x134]
    c.ecx = 0x20u;  // 002A6D94 mov ecx, 0x20
    c.esi = c.esp + 0x14u;  // 002A6D99 lea esi, [esp+0x14]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A6D9D rep movsd
    c.esp = c.esp + 0xCu;  // 002A6D9F add esp, 0x0C
    c.esi = c.ebx;  // 002A6DA2 mov esi, ebx
    CallAt(c, 0x00298E90, 0x002A6DA9);  // 002A6DA4 call 0x00298E90
    c.edi = Pop(c);  // 002A6DA9 pop edi
    c.esi = Pop(c);  // 002A6DAA pop esi
    c.esp = c.esp + 0x80u;  // 002A6DAB add esp, 0x80
    return Ret(c, 0x4);  // 002A6DB1 ret 0x04
}

// SV_AddEntitiesVisibleFromPoint (002C4C50)
// SV_AddEntitiesVisibleFromPoint: with entities linked (0x00964cd4), the leaf's area (a short) and cluster from the
// clip map (0x0095f6b8: leaf count +8, leaves +0xc of 16 bytes, cluster count +0x58), the cluster's visibility row
// (0x0093565c + its size 0x00935658 times the cluster when the map has them (0x00935660), else the first). Each
// linked entity (0x0097d370, count 0x0097d36c) that is in use (+0xd0), not flagged 1, wanted by the client (flag
// 0x800: owned by it (+0xd8); flag 0x2000: not; not the client's own entity +0x224) is sent (its server entity's
// snapshot number +0xfc set to 0x00985414): at once with flag 0x20 or no clusters; else when one of its two areas
// (+0x1fc, +0x200) is connected and one of its clusters (+0x1b8, count +0x1b4) is visible, or past them the clusters
// up to +0x1f8 hold no visible one before its last; with its areas not connected or nothing found that way, only
// when it is broadcast (+0x1a8), then flagged 0x80 in +0x10. eax, ecx and edx as the game leaves them
void SV_AddEntitiesVisibleFromPoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x964CD4u);  // 002C4C50 mov eax, [0x00964CD4]
    c.esp = c.esp - 0xCu;  // 002C4C55 sub esp, 0x0C
    if (c.eax == 0) goto loc_002C4E41;  // 002C4C5A jz 0x002C4E41
    c.ecx = R32(0x95F6B8u);  // 002C4C60 mov ecx, [0x0095F6B8]
    Push(c, c.esi);  // 002C4C66 push esi
    ua = c.edx; ub = R32(c.ecx + 0x8u);
    c.eax = c.edx;  // 002C4C6A mov eax, edx
    if (ua >= ub) {  // 002C4C6C jb 0x002C4C70
        c.eax = 0u;  // 002C4C6E xor eax, eax
    }
    c.esi = R32(c.ecx + 0xCu);  // 002C4C70 mov esi, [ecx+0x0C]
    c.eax = c.eax << 4u;  // 002C4C73 shl eax, 0x04
    Push(c, c.ebp);  // 002C4C76 push ebp
    c.ebp = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + c.esi * 1 + 0x8u)))));  // 002C4C77 movsx ebp, word ptr [eax+esi*1+0x08]
    ua = c.edx; ub = R32(c.ecx + 0x8u);
    W32(c.esp + 0xCu, c.ebp);  // 002C4C7F mov [esp+0x0C], ebp
    c.eax = c.edx;  // 002C4C83 mov eax, edx
    if (ua >= ub) {  // 002C4C85 jb 0x002C4C89
        c.eax = 0u;  // 002C4C87 xor eax, eax
    }
    c.edx = R32(c.ecx + 0xCu);  // 002C4C89 mov edx, [ecx+0x0C]
    c.eax = c.eax << 4u;  // 002C4C8C shl eax, 0x04
    c.eax = R32(c.eax + c.edx * 1 + 0x4u);  // 002C4C8F mov eax, [eax+edx*1+0x04]
    ua = c.eax;
    Push(c, c.ebx);  // 002C4C95 push ebx
    if (int32_t(ua) < 0) goto loc_002C4CB8;  // 002C4C96 jl 0x002C4CB8
    if (int32_t(c.eax) >= int32_t(R32(c.ecx + 0x58u))) goto loc_002C4CB8;  // 002C4C9B jnl 0x002C4CB8
    c.ecx = R32(0x935660u);  // 002C4C9D mov ecx, [0x00935660]
    if (c.ecx == 0) goto loc_002C4CB8;  // 002C4CA5 jz 0x002C4CB8
    c.ebx = R32(0x935658u);  // 002C4CA7 mov ebx, [0x00935658]
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(c.eax));  // 002C4CAD imul ebx, eax
    c.ebx = c.ebx + R32(0x93565Cu);  // 002C4CB0 add ebx, [0x0093565C]
    goto loc_002C4CBE;  // 002C4CB6 jmp 0x002C4CBE
loc_002C4CB8:
    c.ebx = R32(0x93565Cu);  // 002C4CB8 mov ebx, [0x0093565C]
loc_002C4CBE:
    c.ecx = R32(0x97D36Cu);  // 002C4CBE mov ecx, [0x0097D36C]
    c.eax = 0x97D370u;  // 002C4CC4 mov eax, 0x97D370
    c.ecx = c.ecx * 4 + 0x97D370u;  // 002C4CC9 lea ecx, [ecx*4+0x97D370]
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 002C4CD2 mov [esp+0x0C], eax
    W32(c.esp + 0x14u, c.ecx);  // 002C4CD6 mov [esp+0x14], ecx
    if (ua == ub) goto loc_002C4E3E;  // 002C4CDA jz 0x002C4E3E
    Push(c, c.edi);  // 002C4CE0 push edi
    goto loc_002C4CF0;  // 002C4CE1 jmp 0x002C4CF0
loc_002C4CE3:
    c.ebp = R32(c.esp + 0x14u);  // 002C4CE3 mov ebp, [esp+0x14]
    goto loc_002C4CF0;  // 002C4CE7 jmp 0x002C4CF0
loc_002C4CF0:
    c.esi = R32(c.eax);  // 002C4CF0 mov esi, [eax]
    if (c.esi == 0) goto loc_002C4E26;  // 002C4CF4 jz 0x002C4E26
    c.eax = R32(c.esi + 0xD0u);  // 002C4CFA mov eax, [esi+0xD0]
    if (c.eax == 0) goto loc_002C4E26;  // 002C4D02 jz 0x002C4E26
    c.eax = R32(c.esi + 0xD4u);  // 002C4D08 mov eax, [esi+0xD4]
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_002C4E26;  // 002C4D10 jnz 0x002C4E26
    ua = ((c.eax >> 8) & 0xFF); ub = 0x8u;
    c.ecx = R32(c.esp + 0x20u);  // 002C4D19 mov ecx, [esp+0x20]
    if ((ua & ub) != 0) {  // 002C4D1D jz 0x002C4D2B
        if (R32(c.esi + 0xD8u) != c.ecx) goto loc_002C4E26;  // 002C4D25 jnz 0x002C4E26
    }
    if ((((c.eax >> 8) & 0xFF) & 0x20u) != 0) {  // 002C4D2E jz 0x002C4D3C
        if (R32(c.esi + 0xD8u) == c.ecx) goto loc_002C4E26;  // 002C4D36 jz 0x002C4E26
    }
    if (R32(c.esi + 0x224u) == c.ecx) goto loc_002C4E26;  // 002C4D42 jz 0x002C4E26
    if (((c.eax & 0xFF) & 0x20u) != 0) goto loc_002C4E15;  // 002C4D4A jnz 0x002C4E15
    c.edi = R32(c.esi + 0x1B4u);  // 002C4D50 mov edi, [esi+0x1B4]
    if (c.edi == 0) goto loc_002C4E15;  // 002C4D58 jz 0x002C4E15
    c.ecx = R32(c.esi + 0x1FCu);  // 002C4D5E mov ecx, [esi+0x1FC]
    c.edx = c.ebp;  // 002C4D64 mov edx, ebp
    CallAt(c, 0x002AAEC0, 0x002C4D6B);  // 002C4D66 call 0x002AAEC0
    if (c.eax == 0) {  // 002C4D6D jnz 0x002C4D80
        c.ecx = R32(c.esi + 0x200u);  // 002C4D6F mov ecx, [esi+0x200]
        c.edx = c.ebp;  // 002C4D75 mov edx, ebp
        CallAt(c, 0x002AAEC0, 0x002C4D7C);  // 002C4D77 call 0x002AAEC0
        if (c.eax == 0) goto loc_002C4DF1;  // 002C4D7E jz 0x002C4DF1
    }
    c.eax = 0u;  // 002C4D80 xor eax, eax
    c.ebp = 0u;  // 002C4D82 xor ebp, ebp
    if (int32_t(c.edi) <= 0) goto loc_002C4DB8;  // 002C4D86 jle 0x002C4DB8
    c.edi = c.esi + 0x1B8u;  // 002C4D88 lea edi, [esi+0x1B8]
    // 002C4D8E mov edi, edi (filler)
loc_002C4D90:
    c.eax = R32(c.edi);  // 002C4D90 mov eax, [edi]
    c.ecx = c.eax;  // 002C4D92 mov ecx, eax
    c.ecx = c.ecx & 0x7u;  // 002C4D94 and ecx, 0x07
    c.edx = 0x1u;  // 002C4D97 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002C4D9C shl edx, cl
    c.ecx = c.eax;  // 002C4D9E mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 3u);  // 002C4DA0 sar ecx, 0x03
    SetLow8(c.ecx, uint32_t(R8(c.ecx + c.ebx * 1)));  // 002C4DA3 mov cl, byte ptr [ecx+ebx*1]
    if (((c.ecx & 0xFF) & (c.edx & 0xFF)) != 0) goto loc_002C4DB8;  // 002C4DA8 jnz 0x002C4DB8
    c.ecx = R32(c.esi + 0x1B4u);  // 002C4DAA mov ecx, [esi+0x1B4]
    c.ebp = c.ebp + 1u;  // 002C4DB0 inc ebp
    c.edi = c.edi + 0x4u;  // 002C4DB1 add edi, 0x04
    if (int32_t(c.ebp) < int32_t(c.ecx)) goto loc_002C4D90;  // 002C4DB6 jl 0x002C4D90
loc_002C4DB8:
    if (c.ebp != R32(c.esi + 0x1B4u)) goto loc_002C4E15;  // 002C4DBE jnz 0x002C4E15
    c.edi = R32(c.esi + 0x1F8u);  // 002C4DC0 mov edi, [esi+0x1F8]
    if (c.edi == 0) goto loc_002C4DF1;  // 002C4DC8 jz 0x002C4DF1
    if (int32_t(c.eax) > int32_t(c.edi)) goto loc_002C4E15;  // 002C4DCC jnle 0x002C4E15
    // 002C4DCE mov edi, edi (filler)
loc_002C4DD0:
    c.ecx = c.eax;  // 002C4DD0 mov ecx, eax
    c.ecx = c.ecx & 0x7u;  // 002C4DD2 and ecx, 0x07
    c.edx = 0x1u;  // 002C4DD5 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002C4DDA shl edx, cl
    c.ecx = c.eax;  // 002C4DDC mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 3u);  // 002C4DDE sar ecx, 0x03
    SetLow8(c.ecx, uint32_t(R8(c.ecx + c.ebx * 1)));  // 002C4DE1 mov cl, byte ptr [ecx+ebx*1]
    if (((c.ecx & 0xFF) & (c.edx & 0xFF)) == 0) {  // 002C4DE6 jnz 0x002C4DED
        c.eax = c.eax + 1u;  // 002C4DE8 inc eax
        if (int32_t(c.eax) <= int32_t(c.edi)) goto loc_002C4DD0;  // 002C4DEB jle 0x002C4DD0
    }
    if (c.eax != c.edi) goto loc_002C4E15;  // 002C4DEF jnz 0x002C4E15
loc_002C4DF1:
    c.eax = R32(c.esi + 0x1A8u);  // 002C4DF1 mov eax, [esi+0x1A8]
    if (c.eax == 0) goto loc_002C4E26;  // 002C4DF9 jz 0x002C4E26
    W32(c.esi + 0x10u, R32(c.esi + 0x10u) | 0x80u);  // 002C4DFB or dword ptr [esi+0x10], 0x80
    CallAt(c, 0x002BE200, 0x002C4E07);  // 002C4E02 call 0x002BE200
    c.edx = R32(0x985414u);  // 002C4E07 mov edx, [0x00985414]
    W32(c.eax + 0xFCu, c.edx);  // 002C4E0D mov [eax+0xFC], edx
    goto loc_002C4E26;  // 002C4E13 jmp 0x002C4E26
loc_002C4E15:
    CallAt(c, 0x002BE200, 0x002C4E1A);  // 002C4E15 call 0x002BE200
    c.ecx = R32(0x985414u);  // 002C4E1A mov ecx, [0x00985414]
    W32(c.eax + 0xFCu, c.ecx);  // 002C4E20 mov [eax+0xFC], ecx
loc_002C4E26:
    c.eax = R32(c.esp + 0x10u);  // 002C4E26 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x18u);  // 002C4E2A mov ecx, [esp+0x18]
    c.eax = c.eax + 0x4u;  // 002C4E2E add eax, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 002C4E33 mov [esp+0x10], eax
    if (ua != ub) goto loc_002C4CE3;  // 002C4E37 jnz 0x002C4CE3
    c.edi = Pop(c);  // 002C4E3D pop edi
loc_002C4E3E:
    c.ebx = Pop(c);  // 002C4E3E pop ebx
    c.ebp = Pop(c);  // 002C4E3F pop ebp
    c.esi = Pop(c);  // 002C4E40 pop esi
loc_002C4E41:
    c.esp = c.esp + 0xCu;  // 002C4E41 add esp, 0x0C
    return Ret(c);  // 002C4E44 ret
}

// SV_UpdateInfoConfigstrings (002C4E50)
// SV_UpdateInfoConfigstrings: 0x002ab560(1), then the server info (Cvar_InfoString 0x00299630 of the cvars with flag
// 4) into configstring 0 and the system info (Cvar_InfoString_Big 0x002995f0, flag 8) into configstring 1
// (SV_SetConfigstring 0x002bfd80) when 0x009403ec (cvar_modifiedFlags) has those flags, each flag cleared after;
// then VM_Call(gvm, 0xa, arg). eax as VM_Call leaves it
void SV_UpdateInfoConfigstrings(X86Context& c) {
    Push(c, c.edi);  // 002C4E50 push edi
    Push(c, 0x1u);  // 002C4E51 push 0x01
    CallAt(c, 0x002AB560, 0x002C4E58);  // 002C4E53 call 0x002AB560
    SetLow8(c.eax, uint32_t(R8(0x9403ECu)));  // 002C4E58 mov al, byte ptr [0x009403EC]
    c.esp = c.esp + 0x4u;  // 002C4E5D add esp, 0x04
    if (((c.eax & 0xFF) & 0x4u) != 0) {  // 002C4E62 jz 0x002C4E86
        c.edi = 0x4u;  // 002C4E64 mov edi, 0x04
        CallAt(c, 0x00299630, 0x002C4E6E);  // 002C4E69 call 0x00299630
        Push(c, c.eax);  // 002C4E6E push eax
        Push(c, 0x0u);  // 002C4E6F push 0x00
        CallAt(c, 0x002BFD80, 0x002C4E76);  // 002C4E71 call 0x002BFD80
        c.eax = R32(0x9403ECu);  // 002C4E76 mov eax, [0x009403EC]
        c.esp = c.esp + 0x8u;  // 002C4E7B add esp, 0x08
        c.eax = c.eax & 0xFFFFFFFBu;  // 002C4E7E and eax, 0xFFFFFFFB
        W32(0x9403ECu, c.eax);  // 002C4E81 mov [0x009403EC], eax
    }
    if ((uint32_t(R8(0x9403ECu)) & 0x8u) != 0) {  // 002C4E8D jz 0x002C4EB1
        c.edi = 0x8u;  // 002C4E8F mov edi, 0x08
        CallAt(c, 0x002995F0, 0x002C4E99);  // 002C4E94 call 0x002995F0
        Push(c, c.eax);  // 002C4E99 push eax
        Push(c, 0x1u);  // 002C4E9A push 0x01
        CallAt(c, 0x002BFD80, 0x002C4EA1);  // 002C4E9C call 0x002BFD80
        c.eax = R32(0x9403ECu);  // 002C4EA1 mov eax, [0x009403EC]
        c.esp = c.esp + 0x8u;  // 002C4EA6 add esp, 0x08
        c.eax = c.eax & 0xFFFFFFF7u;  // 002C4EA9 and eax, 0xFFFFFFF7
        W32(0x9403ECu, c.eax);  // 002C4EAC mov [0x009403EC], eax
    }
    c.eax = R32(c.esp + 0x8u);  // 002C4EB1 mov eax, [esp+0x08]
    c.edx = R32(0x95F50Cu);  // 002C4EB5 mov edx, [0x0095F50C]
    Push(c, c.eax);  // 002C4EBB push eax
    Push(c, 0xAu);  // 002C4EBC push 0x0A
    CallAt(c, 0x002A84E0, 0x002C4EC3);  // 002C4EBE call 0x002A84E0
    c.esp = c.esp + 0x8u;  // 002C4EC3 add esp, 0x08
    c.edi = Pop(c);  // 002C4EC6 pop edi
    return Ret(c);  // 002C4EC7 ret
}

// SV_AllocServerStatic (002C4ED0): the 0xec0-byte server static (0x00927e8c; __break 0 when already up or out of
// memory), 0x540 at
void SV_AllocServerStatic(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x927E84u);  // 002C4ED0 mov eax, [0x00927E84]
    if (c.eax != 0) {  // 002C4ED7 jz 0x002C4EE8
        Push(c, 0x832CF0u);  // 002C4ED9 push 0x832CF0
        Push(c, 0x0u);  // 002C4EDE push 0x00
        CallAt(c, 0x002938F0, 0x002C4EE5);  // 002C4EE0 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002C4EE5 add esp, 0x08
    }
    Push(c, c.esi);  // 002C4EE8 push esi
    Push(c, 0xEC0u);  // 002C4EE9 push 0xEC0
    CallAt(c, 0x00042C10, 0x002C4EF3);  // 002C4EEE call 0x00042C10
    Push(c, 0xEC0u);  // 002C4EF3 push 0xEC0
    c.esi = c.eax;  // 002C4EF8 mov esi, eax
    Push(c, 0x0u);  // 002C4EFA push 0x00
    Push(c, c.esi);  // 002C4EFC push esi
    CallAt(c, 0x002971A0, 0x002C4F02);  // 002C4EFD call 0x002971A0
    c.esp = c.esp + 0x10u;  // 002C4F02 add esp, 0x10
    W32(0x927E8Cu, c.esi);  // 002C4F05 mov [0x00927E8C], esi
    ua = c.esi;
    c.esi = Pop(c);  // 002C4F0D pop esi
    if (ua == 0) {  // 002C4F0E jnz 0x002C4F1F
        Push(c, 0x832CC4u);  // 002C4F10 push 0x832CC4
        Push(c, 0x0u);  // 002C4F15 push 0x00
        CallAt(c, 0x002938F0, 0x002C4F1C);  // 002C4F17 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002C4F1C add esp, 0x08
    }
    Push(c, 0x1u);  // 002C4F1F push 0x01
    Push(c, 0x82E058u);  // 002C4F21 push 0x82E058
    Push(c, 0x832CB8u);  // 002C4F26 push 0x832CB8
    W32(0x927E90u, 0x540u);  // 002C4F2B mov dword ptr [0x00927E90], 0x540
    W32(0x927E84u, 0x1u);  // 002C4F35 mov dword ptr [0x00927E84], 0x01
    CallAt(c, 0x0029C030, 0x002C4F44);  // 002C4F3F call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002C4F44 add esp, 0x0C
    return Ret(c);  // 002C4F47 ret
}

// SV_RestartGameProgs (002C4F50): Q3's SV_RestartGameProgs: the saved game buffer (0x965CE0, size 0x965CE4) copied
// into a new block, the game told to shut down (VM_Call 1) and started again (VM_Call 0 with the time), and the
// client game's +0x164 cleared
void SV_RestartGameProgs(X86Context& c) {
    c.eax = R32(0x965CE4u);  // 002C4F50 mov eax, [0x00965CE4]
    Push(c, c.ebx);  // 002C4F55 push ebx
    Push(c, c.ebp);  // 002C4F56 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002C4F57 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002C4F5B push esi
    Push(c, c.edi);  // 002C4F5C push edi
    Push(c, c.eax);  // 002C4F5D push eax
    c.esi = c.eax;  // 002C4F5E mov esi, eax
    CallAt(c, 0x00042C10, 0x002C4F65);  // 002C4F60 call 0x00042C10
    Push(c, c.esi);  // 002C4F65 push esi
    c.ebx = c.eax;  // 002C4F66 mov ebx, eax
    Push(c, 0x0u);  // 002C4F68 push 0x00
    Push(c, c.ebx);  // 002C4F6A push ebx
    CallAt(c, 0x002971A0, 0x002C4F70);  // 002C4F6B call 0x002971A0
    c.ecx = R32(0x965CE4u);  // 002C4F70 mov ecx, [0x00965CE4]
    c.esi = R32(0x965CE0u);  // 002C4F76 mov esi, [0x00965CE0]
    c.edx = R32(0x95F50Cu);  // 002C4F7C mov edx, [0x0095F50C]
    c.eax = c.ecx;  // 002C4F82 mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 002C4F84 shr ecx, 0x02
    c.edi = c.ebx;  // 002C4F87 mov edi, ebx
    x86_rep_movs(c, kernel::g_base, 4);  // 002C4F89 rep movsd
    c.ecx = c.eax;  // 002C4F8B mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 002C4F8D and ecx, 0x03
    Push(c, c.ebp);  // 002C4F90 push ebp
    x86_rep_movs(c, kernel::g_base, 1);  // 002C4F91 rep movsb
    Push(c, 0x1u);  // 002C4F93 push 0x01
    W32(0x965CE0u, c.ebx);  // 002C4F95 mov [0x00965CE0], ebx
    CallAt(c, 0x002A84E0, 0x002C4FA0);  // 002C4F9B call 0x002A84E0
    c.ecx = R32(0x964CD0u);  // 002C4FA0 mov ecx, [0x00964CD0]
    c.esp = c.esp + 0x18u;  // 002C4FA6 add esp, 0x18
    Push(c, c.ecx);  // 002C4FA9 push ecx
    Push(c, c.ebp);  // 002C4FAA push ebp
    Push(c, 0x1u);  // 002C4FAB push 0x01
    CallAt(c, 0x0029C6B0, 0x002C4FB2);  // 002C4FAD call 0x0029C6B0
    c.edx = R32(0x95F50Cu);  // 002C4FB2 mov edx, [0x0095F50C]
    Push(c, c.eax);  // 002C4FB8 push eax
    Push(c, 0x0u);  // 002C4FB9 push 0x00
    CallAt(c, 0x002A84E0, 0x002C4FC0);  // 002C4FBB call 0x002A84E0
    c.edx = R32(0x927E8Cu);  // 002C4FC0 mov edx, [0x00927E8C]
    c.esp = c.esp + 0x14u;  // 002C4FC6 add esp, 0x14
    c.edi = Pop(c);  // 002C4FC9 pop edi
    c.esi = Pop(c);  // 002C4FCA pop esi
    c.ebp = Pop(c);  // 002C4FCB pop ebp
    W32(c.edx + 0x164u, 0x0u);  // 002C4FCC mov dword ptr [edx+0x164], 0x00
    c.ebx = Pop(c);  // 002C4FD6 pop ebx
    return Ret(c);  // 002C4FD7 ret
}

// SV_ExecuteClientMessage (002C4FE0): a client's message read and its commands run (in: EBX)
void SV_ExecuteClientMessage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002C4FE0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002C4FE1 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 002C4FE5 push esi
    c.eax = c.ebx;  // 002C4FE6 mov eax, ebx
    CallAt(c, 0x002AA5B0, 0x002C4FED);  // 002C4FE8 call 0x002AA5B0
    W32(c.ebp + 0x28u, c.eax);  // 002C4FED mov [ebp+0x28], eax
    c.eax = c.ebx;  // 002C4FF0 mov eax, ebx
    CallAt(c, 0x002AA5B0, 0x002C4FF7);  // 002C4FF2 call 0x002AA5B0
    W32(c.ebp + 0x24u, c.eax);  // 002C4FF7 mov [ebp+0x24], eax
    c.eax = c.ebx;  // 002C4FFA mov eax, ebx
    CallAt(c, 0x002AA5B0, 0x002C5001);  // 002C4FFC call 0x002AA5B0
    W32(c.ebp + 0x1Cu, c.eax);  // 002C5001 mov [ebp+0x1C], eax
    c.eax = R32(c.ebp + 0x28u);  // 002C5004 mov eax, [ebp+0x28]
    if (c.eax == R32(0x964CD8u)) goto loc_002C50B7;  // 002C500D jz 0x002C50B7
    if (c.eax != R32(0x964CDCu)) goto loc_002C5121;  // 002C5019 jnz 0x002C5121
    Push(c, c.edi);  // 002C501F push edi
loc_002C5020:
    c.esi = R32(c.ebx + 0x10u);  // 002C5020 mov esi, [ebx+0x10]
    c.eax = R32(c.ebx + 0x4u);  // 002C5023 mov eax, [ebx+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.esi * 1)));  // 002C5026 mov cl, byte ptr [eax+esi*1]
    c.edi = R32(c.ebx + 0xCu);  // 002C5029 mov edi, [ebx+0x0C]
    c.esi = c.esi + 1u;  // 002C502C inc esi
    ua = c.esi; ub = c.edi;
    W32(c.ebx + 0x10u, c.esi);  // 002C502F mov [ebx+0x10], esi
    if (int32_t(ua) > int32_t(ub)) {  // 002C5032 jle 0x002C5037
        SetLow8(c.ecx, (c.ecx & 0xFF) | 0xFFu);  // 002C5034 or cl, 0xFF
    }
    c.ecx = (c.ecx & 0xFF);  // 002C5037 movzx ecx, cl
    if (c.ecx == 0x3u) goto loc_002C5120;  // 002C503D jz 0x002C5120
    if (c.ecx != 0x2u) goto loc_002C5120;  // 002C5046 jnz 0x002C5120
    SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1)));  // 002C504C mov cl, byte ptr [esi+eax*1]
    c.esi = c.esi + 1u;  // 002C504F inc esi
    W32(c.ebx + 0x10u, c.esi);  // 002C5050 mov [ebx+0x10], esi
    SetLow8(c.edx, uint32_t(R8(c.esi + c.eax * 1)));  // 002C5053 mov dl, byte ptr [esi+eax*1]
    c.esi = c.esi + 1u;  // 002C5056 inc esi
    W32(c.ebx + 0x10u, c.esi);  // 002C5057 mov [ebx+0x10], esi
    W8(c.esp + 0x10u, uint8_t((c.ecx & 0xFF)));  // 002C505A mov byte ptr [esp+0x10], cl
    SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1)));  // 002C505E mov cl, byte ptr [esi+eax*1]
    W8(c.esp + 0x12u, uint8_t((c.ecx & 0xFF)));  // 002C5061 mov byte ptr [esp+0x12], cl
    c.ecx = c.esi + 0x1u;  // 002C5065 lea ecx, [esi+0x01]
    W32(c.ebx + 0x10u, c.ecx);  // 002C5068 mov [ebx+0x10], ecx
    W8(c.esp + 0x11u, uint8_t((c.edx & 0xFF)));  // 002C506B mov byte ptr [esp+0x11], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1)));  // 002C506F mov dl, byte ptr [ecx+eax*1]
    c.eax = c.ecx + 0x1u;  // 002C5072 lea eax, [ecx+0x01]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x13u, uint8_t((c.edx & 0xFF)));  // 002C5077 mov byte ptr [esp+0x13], dl
    W32(c.ebx + 0x10u, c.eax);  // 002C507B mov [ebx+0x10], eax
    if (int32_t(ua) > int32_t(ub)) {  // 002C507E jle 0x002C5089
        c.esi = c.esi | 0xFFFFFFFFu;  // 002C5080 or esi, 0xFFFFFFFF
        W32(c.esp + 0x10u, c.esi);  // 002C5083 mov [esp+0x10], esi
        goto loc_002C508D;  // 002C5087 jmp 0x002C508D
    }
    c.esi = R32(c.esp + 0x10u);  // 002C5089 mov esi, [esp+0x10]
loc_002C508D:
    c.edi = c.ebx;  // 002C508D mov edi, ebx
    CallAt(c, 0x002AA4F0, 0x002C5094);  // 002C508F call 0x002AA4F0
    if (int32_t(R32(c.ebp + 0x60u)) >= int32_t(c.esi)) goto loc_002C5020;  // 002C5097 jnl 0x002C5020
    Push(c, c.eax);  // 002C5099 push eax
    W32(c.ebp + 0x60u, c.esi);  // 002C509A mov [ebp+0x60], esi
    Push(c, 0x82DDD4u);  // 002C509D push 0x82DDD4
    c.edi = c.ebp + 0x64u;  // 002C50A2 lea edi, [ebp+0x64]
    c.esi = 0x100u;  // 002C50A5 mov esi, 0x100
    CallAt(c, 0x002A9460, 0x002C50AF);  // 002C50AA call 0x002A9460
    c.esp = c.esp + 0x8u;  // 002C50AF add esp, 0x08
    goto loc_002C5020;  // 002C50B2 jmp 0x002C5020
loc_002C50B7:
    c.esi = c.ebp;  // 002C50B7 mov esi, ebp
    CallAt(c, 0x002A8610, 0x002C50BE);  // 002C50B9 call 0x002A8610
    // 002C50BE mov edi, edi (filler)
loc_002C50C0:
    c.eax = R32(c.ebx + 0x10u);  // 002C50C0 mov eax, [ebx+0x10]
    c.ecx = R32(c.ebx + 0x4u);  // 002C50C3 mov ecx, [ebx+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ecx * 1)));  // 002C50C6 mov cl, byte ptr [eax+ecx*1]
    c.edx = R32(c.ebx + 0xCu);  // 002C50C9 mov edx, [ebx+0x0C]
    c.eax = c.eax + 1u;  // 002C50CC inc eax
    ua = c.eax; ub = c.edx;
    W32(c.ebx + 0x10u, c.eax);  // 002C50CF mov [ebx+0x10], eax
    if (int32_t(ua) > int32_t(ub)) {  // 002C50D2 jle 0x002C50D7
        SetLow8(c.ecx, (c.ecx & 0xFF) | 0xFFu);  // 002C50D4 or cl, 0xFF
    }
    c.eax = (c.ecx & 0xFF);  // 002C50D7 movzx eax, cl
    if (c.eax == 0x3u) goto loc_002C50F4;  // 002C50DD jz 0x002C50F4
    if (c.eax != 0x2u) goto loc_002C50F4;  // 002C50E2 jnz 0x002C50F4
    c.eax = c.ebx;  // 002C50E4 mov eax, ebx
    c.ecx = c.ebp;  // 002C50E6 mov ecx, ebp
    CallAt(c, 0x002C0040, 0x002C50ED);  // 002C50E8 call 0x002C0040
    if (c.eax != 0) goto loc_002C50C0;  // 002C50EF jnz 0x002C50C0
    c.esi = Pop(c);  // 002C50F1 pop esi
    c.ebp = Pop(c);  // 002C50F2 pop ebp
    return Ret(c);  // 002C50F3 ret
loc_002C50F4:
    if (c.eax == 0) {  // 002C50F6 jnz 0x002C510B
        Push(c, c.ebp);  // 002C50F8 push ebp
        c.eax = 0x1u;  // 002C50F9 mov eax, 0x01
        c.ecx = c.ebx;  // 002C50FE mov ecx, ebx
        CallAt(c, 0x002B8560, 0x002C5105);  // 002C5100 call 0x002B8560
        c.esp = c.esp + 0x4u;  // 002C5105 add esp, 0x04
        c.esi = Pop(c);  // 002C5108 pop esi
        c.ebp = Pop(c);  // 002C5109 pop ebp
        return Ret(c);  // 002C510A ret
    }
    if (c.eax != 0x1u) goto loc_002C5121;  // 002C510E jnz 0x002C5121
    Push(c, c.ebp);  // 002C5110 push ebp
    c.eax = 0u;  // 002C5111 xor eax, eax
    c.ecx = c.ebx;  // 002C5113 mov ecx, ebx
    CallAt(c, 0x002B8560, 0x002C511A);  // 002C5115 call 0x002B8560
    c.esp = c.esp + 0x4u;  // 002C511A add esp, 0x04
    c.esi = Pop(c);  // 002C511D pop esi
    c.ebp = Pop(c);  // 002C511E pop ebp
    return Ret(c);  // 002C511F ret
loc_002C5120:
    c.edi = Pop(c);  // 002C5120 pop edi
loc_002C5121:
    c.esi = Pop(c);  // 002C5121 pop esi
    c.ebp = Pop(c);  // 002C5122 pop ebp
    return Ret(c);  // 002C5123 ret
}

// SetSkill (002C51A0)
// the skill settings: g_player_maxhealth (0x00832ff8) and g_gameskill (0x00832fec, va("%i") 0x008325b8), and
// 0x0082c89c set to "2" while the 0x0093f800 cvar is on. eax as the game leaves it
void SetSkill(X86Context& c) {
    Push(c, 0x1u);  // 002C51A0 push 0x01
    Push(c, 0x832FE4u);  // 002C51A2 push 0x832FE4
    Push(c, 0x832FF8u);  // 002C51A7 push 0x832FF8
    CallAt(c, 0x0029C030, 0x002C51B1);  // 002C51AC call 0x0029C030
    Push(c, 0x1u);  // 002C51B1 push 0x01
    Push(c, 0x8325B8u);  // 002C51B3 push 0x8325B8
    CallAt(c, 0x002A93D0, 0x002C51BD);  // 002C51B8 call 0x002A93D0
    Push(c, 0x1u);  // 002C51BD push 0x01
    Push(c, c.eax);  // 002C51BF push eax
    Push(c, 0x832FECu);  // 002C51C0 push 0x832FEC
    CallAt(c, 0x0029C030, 0x002C51CA);  // 002C51C5 call 0x0029C030
    c.eax = R32(0x93F800u);  // 002C51CA mov eax, [0x0093F800]
    c.ecx = R32(c.eax + 0x20u);  // 002C51CF mov ecx, [eax+0x20]
    c.esp = c.esp + 0x20u;  // 002C51D2 add esp, 0x20
    if (c.ecx != 0) {  // 002C51D7 jz 0x002C51F5
        Push(c, 0x2u);  // 002C51D9 push 0x02
        Push(c, 0x8325B8u);  // 002C51DB push 0x8325B8
        CallAt(c, 0x002A93D0, 0x002C51E5);  // 002C51E0 call 0x002A93D0
        Push(c, 0x1u);  // 002C51E5 push 0x01
        Push(c, c.eax);  // 002C51E7 push eax
        Push(c, 0x82C89Cu);  // 002C51E8 push 0x82C89C
        CallAt(c, 0x0029C030, 0x002C51F2);  // 002C51ED call 0x0029C030
        c.esp = c.esp + 0x14u;  // 002C51F2 add esp, 0x14
    }
    return Ret(c);  // 002C51F5 ret
}

// SV_AreaEntities_r (002C72E0)
// SV_AreaEntities_r: the entities of a sector and the sectors below it gathered into the query record (see
// SV_AreaEntities) when their contents (+8 a sector's, +0x64 an entity's) meet its mask (+0x3c): an entity whose
// bounds (+0x30 mins, +0x40 maxs) overlap the query's box, every one of x, y and z by more than 0x0082e3c0 (packed:
// the larger of the two gaps compared below it), has its number (+0x154) added to the list until it is full; then
// the child +0x1c when the box reaches above the split (axis +0, distance +0xc), and the child +0x20 when it reaches
// below, by a loop
void SV_AreaEntities_r(X86Context& c) {
    Push(c, c.ebp);  // 002C72E0 push ebp
    c.ebp = c.esp;  // 002C72E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C72E3 and esp, 0xFFFFFFF0
    Push(c, c.ecx);  // 002C72E6 push ecx
    Push(c, c.ebx);  // 002C72E7 push ebx
    Push(c, c.esi);  // 002C72E8 push esi
    c.esi = R32(c.ebp + 0xCu);  // 002C72E9 mov esi, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x3Cu);  // 002C72EC mov ecx, [esi+0x3C]
    Push(c, c.edi);  // 002C72EF push edi
    c.edi = R32(c.ebp + 0x8u);  // 002C72F0 mov edi, [ebp+0x08]
    c.eax = R32(c.edi + 0x8u);  // 002C72F3 mov eax, [edi+0x08]
    if ((c.ecx & c.eax) == 0) goto loc_002C7394;  // 002C72F8 jz 0x002C7394
    // 002C72FE mov edi, edi (filler)
loc_002C7300:
    c.eax = R32(c.edi + 0x10u);  // 002C7300 mov eax, [edi+0x10]
    if (c.eax == 0) goto loc_002C735C;  // 002C7305 jz 0x002C735C
loc_002C7307:
    c.ecx = R32(c.eax + 0x64u);  // 002C7307 mov ecx, [eax+0x64]
    if ((R32(c.esi + 0x3Cu) & c.ecx) == 0) goto loc_002C7352;  // 002C730D jz 0x002C7352
    c.xmm[0] = M128(c.esi + 0x20u);  // 002C730F movaps xmm0, [esi+0x20]
    c.xmm[1] = M128(c.eax + 0x30u);  // 002C7313 movaps xmm1, [eax+0x30]
    c.xmm[2] = M128(c.esi + 0x10u);  // 002C7317 movaps xmm2, [esi+0x10]
    SubPs(c.xmm[1], c.xmm[0]);  // 002C731B subps xmm1, xmm0
    c.xmm[0] = M128(c.eax + 0x40u);  // 002C731E movaps xmm0, [eax+0x40]
    SubPs(c.xmm[2], c.xmm[0]);  // 002C7322 subps xmm2, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 002C7325 maxps xmm2, xmm1
    { uint32_t ea = (uint32_t)(0x82E3C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 002C7328 cmpps xmm2, [0x0082E3C0], 0x01
    { c.edx = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002C7330 movmskps edx, xmm2
    c.edx = c.edx & 0x7u;  // 002C7333 and edx, 0x07
    if ((c.edx & 0xFF) != 0x7u) goto loc_002C7352;  // 002C7339 jnz 0x002C7352
    c.edx = R32(c.esi + 0x34u);  // 002C733B mov edx, [esi+0x34]
    if (c.edx == R32(c.esi + 0x38u)) goto loc_002C7394;  // 002C7341 jz 0x002C7394
    c.ecx = R32(c.eax + 0x154u);  // 002C7343 mov ecx, [eax+0x154]
    c.ebx = R32(c.esi + 0x30u);  // 002C7349 mov ebx, [esi+0x30]
    W32(c.ebx + c.edx * 4, c.ecx);  // 002C734C mov [ebx+edx*4], ecx
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 002C734F inc [esi+0x34]
loc_002C7352:
    c.eax = R32(c.eax + 0xE0u);  // 002C7352 mov eax, [eax+0xE0]
    if (c.eax != 0) goto loc_002C7307;  // 002C735A jnz 0x002C7307
loc_002C735C:
    c.eax = R32(c.edi);  // 002C735C mov eax, [edi]
    LoadSS(c, 0, R32(c.esi + c.eax * 4 + 0x20u));  // 002C735E movss xmm0, dword ptr [esi+eax*4+0x20]
    if (c.xmm[0].f[0] > F(c.edi + 0xCu)) {  // 002C7368 jbe 0x002C7377
        c.ecx = R32(c.edi + 0x1Cu);  // 002C736A mov ecx, [edi+0x1C]
        Push(c, c.esi);  // 002C736D push esi
        Push(c, c.ecx);  // 002C736E push ecx
        CallAt(c, 0x002C72E0, 0x002C7374);  // 002C736F call 0x002C72E0
        c.esp = c.esp + 0x8u;  // 002C7374 add esp, 0x08
    }
    c.edx = R32(c.edi);  // 002C7377 mov edx, [edi]
    LoadSS(c, 0, R32(c.edi + 0xCu));  // 002C7379 movss xmm0, dword ptr [edi+0x0C]
    if (!(c.xmm[0].f[0] > F(c.esi + c.edx * 4 + 0x10u))) goto loc_002C7394;  // 002C7383 jbe 0x002C7394
    c.edi = R32(c.edi + 0x20u);  // 002C7385 mov edi, [edi+0x20]
    c.eax = R32(c.edi + 0x8u);  // 002C7388 mov eax, [edi+0x08]
    if ((R32(c.esi + 0x3Cu) & c.eax) != 0) goto loc_002C7300;  // 002C738E jnz 0x002C7300
loc_002C7394:
    c.edi = Pop(c);  // 002C7394 pop edi
    c.esi = Pop(c);  // 002C7395 pop esi
    c.ebx = Pop(c);  // 002C7396 pop ebx
    c.esp = c.ebp;  // 002C7397 mov esp, ebp
    c.ebp = Pop(c);  // 002C7399 pop ebp
    return Ret(c);  // 002C739A ret
}

// SV_SendClientMessages (002E4750)
// SV_SendClientMessages: the client's snapshot built (SV_BuildClientSnapshot 0x002e02c0, the client in edx) and its
// message made in a zeroed 0x800-byte buffer on the stack (the record: +0 0, +4 the buffer, +8 0x800, +0xc the size,
// +0x10 0, +0x14 the client's +0x60): that value (4 bytes), the reliable commands (0x002b80f0), the snapshot header
// (0x002af350) and the byte 8; 0x0093e6b8 = 0x00947b0c, then the message sent through the client's netchan (+0x690,
// 0x002b1480, with the size and the buffer). The frame is the game's: 8-aligned below the saved ebp, 0x820 bytes, then
// the saved esi and edi. eax as the game leaves it
void SV_SendClientMessages(X86Context& c) {
    Push(c, c.ebp);  // 002E4750 push ebp
    c.ebp = c.esp;  // 002E4751 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002E4753 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x820u;  // 002E4756 sub esp, 0x820
    Push(c, c.esi);  // 002E475C push esi
    Push(c, c.edi);  // 002E475D push edi
    c.edx = c.ebx;  // 002E475E mov edx, ebx
    CallAt(c, 0x002E02C0, 0x002E4765);  // 002E4760 call 0x002E02C0
    c.eax = 0u;  // 002E4765 xor eax, eax
    W32(c.esp + 0xCu, c.eax);  // 002E4767 mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.eax);  // 002E476B mov [esp+0x10], eax
    W32(c.esp + 0x14u, c.eax);  // 002E476F mov [esp+0x14], eax
    c.edx = c.eax;  // 002E4773 mov edx, eax
    c.ecx = c.esp + 0x28u;  // 002E4775 lea ecx, [esp+0x28]
    W32(c.esp + 0x10u, c.ecx);  // 002E4779 mov [esp+0x10], ecx
    W32(c.esp + 0x1Cu, c.eax);  // 002E477D mov [esp+0x1C], eax
    c.ecx = 0x200u;  // 002E4781 mov ecx, 0x200
    c.edi = c.esp + 0x28u;  // 002E4786 lea edi, [esp+0x28]
    x86_rep_stos(c, kernel::g_base, 4);  // 002E478A rep stosd
    c.eax = R32(c.ebx + 0x60u);  // 002E478C mov eax, [ebx+0x60]
    W8(c.esp + c.edx * 1 + 0x28u, uint8_t((c.eax & 0xFF)));  // 002E478F mov byte ptr [esp+edx*1+0x28], al
    W8(c.esp + c.edx * 1 + 0x29u, uint8_t(((c.eax >> 8) & 0xFF)));  // 002E4793 mov byte ptr [esp+edx*1+0x29], ah
    c.edx = c.edx + 1u;  // 002E4797 inc edx
    W32(c.esp + 0x20u, c.eax);  // 002E4798 mov [esp+0x20], eax
    c.eax = c.eax >> 16u;  // 002E479C shr eax, 0x10
    c.edx = c.edx + 1u;  // 002E479F inc edx
    W8(c.esp + c.edx * 1 + 0x28u, uint8_t((c.eax & 0xFF)));  // 002E47A0 mov byte ptr [esp+edx*1+0x28], al
    c.edx = c.edx + 1u;  // 002E47A4 inc edx
    W8(c.esp + c.edx * 1 + 0x28u, uint8_t(((c.eax >> 8) & 0xFF)));  // 002E47A5 mov byte ptr [esp+edx*1+0x28], ah
    c.edx = c.edx + 1u;  // 002E47A9 inc edx
    c.eax = c.esp + 0xCu;  // 002E47AA lea eax, [esp+0x0C]
    c.esi = c.ebx;  // 002E47AE mov esi, ebx
    W32(c.esp + 0x14u, 0x800u);  // 002E47B0 mov dword ptr [esp+0x14], 0x800
    W32(c.esp + 0x18u, c.edx);  // 002E47B8 mov [esp+0x18], edx
    CallAt(c, 0x002B80F0, 0x002E47C1);  // 002E47BC call 0x002B80F0
    c.esi = c.esp + 0xCu;  // 002E47C1 lea esi, [esp+0x0C]
    CallAt(c, 0x002AF350, 0x002E47CA);  // 002E47C5 call 0x002AF350
    c.ecx = R32(c.esp + 0x10u);  // 002E47CA mov ecx, [esp+0x10]
    c.eax = R32(c.esp + 0x18u);  // 002E47CE mov eax, [esp+0x18]
    c.edx = R32(0x947B0Cu);  // 002E47D2 mov edx, [0x00947B0C]
    W8(c.eax + c.ecx * 1, uint8_t(0x8u));  // 002E47D8 mov byte ptr [eax+ecx*1], 0x08
    c.eax = c.eax + 1u;  // 002E47DC inc eax
    Push(c, c.ecx);  // 002E47DD push ecx
    Push(c, c.eax);  // 002E47DE push eax
    c.eax = c.ebx + 0x690u;  // 002E47DF lea eax, [ebx+0x690]
    W32(0x93E6B8u, c.edx);  // 002E47E5 mov [0x0093E6B8], edx
    CallAt(c, 0x002B1480, 0x002E47F0);  // 002E47EB call 0x002B1480
    c.esp = c.esp + 0x8u;  // 002E47F0 add esp, 0x08
    c.edi = Pop(c);  // 002E47F3 pop edi
    c.esi = Pop(c);  // 002E47F4 pop esi
    c.esp = c.ebp;  // 002E47F5 mov esp, ebp
    c.ebp = Pop(c);  // 002E47F7 pop ebp
    return Ret(c);  // 002E47F8 ret
}

// SV_EndGameFrame (002E6D80)
// SV_EndGameFrame: with a server static, VM_Call(gvm, 0x15), SV_SendClientMessages (0x002e4750, the static in
// ebx), 0x0092f548 = 0. eax as the game leaves it
void SV_EndGameFrame(X86Context& c) {
    c.eax = R32(0x927E8Cu);  // 002E6D80 mov eax, [0x00927E8C]
    if (c.eax != 0) {  // 002E6D87 jz 0x002E6DB0
        c.edx = R32(0x95F50Cu);  // 002E6D89 mov edx, [0x0095F50C]
        Push(c, c.ebx);  // 002E6D8F push ebx
        Push(c, 0x15u);  // 002E6D90 push 0x15
        CallAt(c, 0x002A84E0, 0x002E6D97);  // 002E6D92 call 0x002A84E0
        c.ebx = R32(0x927E8Cu);  // 002E6D97 mov ebx, [0x00927E8C]
        c.esp = c.esp + 0x4u;  // 002E6D9D add esp, 0x04
        CallAt(c, 0x002E4750, 0x002E6DA5);  // 002E6DA0 call 0x002E4750
        W32(0x92F548u, 0x0u);  // 002E6DA5 mov dword ptr [0x0092F548], 0x00
        c.ebx = Pop(c);  // 002E6DAF pop ebx
    }
    return Ret(c);  // 002E6DB0 ret
}

// SV_BoxSightClipToEntity (002E78B0)
// SV_BoxSightClipToEntity: the same for a box sight trace (clip: mins +0, maxs +0x10, start +0x30, end +0x40, the
// pass entities +0x50/+0x54 and owners +0x58/+0x5c, the contents mask +0x60 and the capsule flag +0x64)
void SV_BoxSightClipToEntity(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002E78B0 push ebp
    c.ebp = c.esp;  // 002E78B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E78B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 002E78B6 sub esp, 0x28
    Push(c, c.esi);  // 002E78B9 push esi
    Push(c, c.edi);  // 002E78BA push edi
    c.edi = c.ecx;  // 002E78BB mov edi, ecx
    c.esi = c.eax;  // 002E78BD mov esi, eax
    c.eax = R32(c.edi + 0x64u);  // 002E78BF mov eax, [edi+0x64]
    c.ecx = R32(c.esi + 0x60u);  // 002E78C2 mov ecx, [esi+0x60]
    c.edi = c.edi + 0xFFFFFF30u;  // 002E78C5 add edi, 0xFFFFFF30
    if ((c.ecx & c.eax) != 0) goto loc_002E78D7;  // 002E78CD jnz 0x002E78D7
loc_002E78CF:
    c.eax = 0u;  // 002E78CF xor eax, eax
    c.edi = Pop(c);  // 002E78D1 pop edi
    c.esi = Pop(c);  // 002E78D2 pop esi
    c.esp = c.ebp;  // 002E78D3 mov esp, ebp
    c.ebp = Pop(c);  // 002E78D5 pop ebp
    return Ret(c);  // 002E78D6 ret
loc_002E78D7:
    c.eax = R32(c.esi + 0x50u);  // 002E78D7 mov eax, [esi+0x50]
    if (c.eax == 0) goto loc_002E78FB;  // 002E78DC jz 0x002E78FB
    if (R32(c.edi + 0x224u) == c.eax) goto loc_002E78CF;  // 002E78E4 jz 0x002E78CF
    c.ecx = R32(c.edi + 0x1A0u);  // 002E78E6 mov ecx, [edi+0x1A0]
    if (c.ecx == c.eax) goto loc_002E78CF;  // 002E78EE jz 0x002E78CF
    c.eax = R32(c.esi + 0x58u);  // 002E78F0 mov eax, [esi+0x58]
    if (c.ecx != c.eax) goto loc_002E78FB;  // 002E78F5 jnz 0x002E78FB
    if (c.eax != 0) goto loc_002E78CF;  // 002E78F9 jnz 0x002E78CF
loc_002E78FB:
    c.eax = R32(c.esi + 0x54u);  // 002E78FB mov eax, [esi+0x54]
    if (c.eax == 0) goto loc_002E791F;  // 002E7900 jz 0x002E791F
    if (R32(c.edi + 0x224u) == c.eax) goto loc_002E78CF;  // 002E7908 jz 0x002E78CF
    c.ecx = R32(c.edi + 0x1A0u);  // 002E790A mov ecx, [edi+0x1A0]
    if (c.ecx == c.eax) goto loc_002E78CF;  // 002E7912 jz 0x002E78CF
    c.eax = R32(c.esi + 0x5Cu);  // 002E7914 mov eax, [esi+0x5C]
    if (c.ecx != c.eax) goto loc_002E791F;  // 002E7919 jnz 0x002E791F
    if (c.eax != 0) goto loc_002E78CF;  // 002E791D jnz 0x002E78CF
loc_002E791F:
    c.ecx = c.edi;  // 002E791F mov ecx, edi
    CallAt(c, 0x002CF830, 0x002E7926);  // 002E7921 call 0x002CF830
    c.ecx = c.eax;  // 002E7926 mov ecx, eax
    c.eax = R32(c.edi + 0xDCu);  // 002E7928 mov eax, [edi+0xDC]
    if (c.eax != 0) {  // 002E7930 jz 0x002E793A
        c.eax = c.edi + 0x150u;  // 002E7932 lea eax, [edi+0x150]
        goto loc_002E7964;  // 002E7938 jmp 0x002E7964
    }
    c.eax = R32(0x82E294u);  // 002E793A mov eax, [0x0082E294]
    c.edx = R32(0x82E290u);  // 002E793F mov edx, [0x0082E290]
    W32(c.esp + 0x14u, c.eax);  // 002E7945 mov [esp+0x14], eax
    c.eax = R32(0x82E29Cu);  // 002E7949 mov eax, [0x0082E29C]
    W32(c.esp + 0x10u, c.edx);  // 002E794E mov [esp+0x10], edx
    c.edx = R32(0x82E298u);  // 002E7952 mov edx, [0x0082E298]
    W32(c.esp + 0x1Cu, c.eax);  // 002E7958 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.edx);  // 002E795C mov [esp+0x18], edx
    c.eax = c.esp + 0x10u;  // 002E7960 lea eax, [esp+0x10]
loc_002E7964:
    c.edx = R32(c.eax);  // 002E7964 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 002E7966 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x4u);  // 002E796A mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 002E796D mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 002E7971 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002E7974 mov eax, [eax+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 002E7977 mov [esp+0x28], edx
    c.edx = R32(c.esi + 0x64u);  // 002E797B mov edx, [esi+0x64]
    Push(c, c.edx);  // 002E797E push edx
    c.edx = R32(c.esi + 0x60u);  // 002E797F mov edx, [esi+0x60]
    W32(c.esp + 0x30u, c.eax);  // 002E7982 mov [esp+0x30], eax
    c.eax = c.esp + 0x24u;  // 002E7986 lea eax, [esp+0x24]
    Push(c, c.eax);  // 002E798A push eax
    Push(c, c.edx);  // 002E798B push edx
    Push(c, c.ecx);  // 002E798C push ecx
    c.ecx = c.esi + 0x10u;  // 002E798D lea ecx, [esi+0x10]
    Push(c, c.ecx);  // 002E7990 push ecx
    Push(c, c.esi);  // 002E7991 push esi
    c.ecx = c.esi + 0x40u;  // 002E7992 lea ecx, [esi+0x40]
    c.esi = c.esi + 0x30u;  // 002E7995 add esi, 0x30
    Push(c, c.esi);  // 002E7998 push esi
    c.eax = c.edi + 0x140u;  // 002E7999 lea eax, [edi+0x140]
    Push(c, 0x0u);  // 002E799F push 0x00
    CallAt(c, 0x002E6DC0, 0x002E79A6);  // 002E79A1 call 0x002E6DC0
    c.esp = c.esp + 0x20u;  // 002E79A6 add esp, 0x20
    c.eax = 0u - c.eax;  // 002E79A9 neg eax
    ua = c.eax;
    c.edi = Pop(c);  // 002E79AB pop edi
    c.eax = ua != 0 ? 0xFFFFFFFFu : 0u;  // 002E79AC sbb eax, eax
    c.esi = Pop(c);  // 002E79AE pop esi
    c.esp = c.ebp;  // 002E79AF mov esp, ebp
    c.ebp = Pop(c);  // 002E79B1 pop ebp
    return Ret(c);  // 002E79B2 ret
}

// SV_ClipMoveToEntity (002E80B0)
// SV_ClipMoveToEntity: a move (clip: mins +0, maxs +0x10, start +0x30, end +0x40, the pass entity +0x90 and its
// owner +0x94, contents mask +0x98, capsule flag +0x9c, the trace so far +0x50 with its fraction +0x70 and its
// allsolid and startsolid bytes +0x8c, +0x8d) clipped against the entity whose record (+0xd0 into it) is given. A
// flattened entity (contents 0x800000) has its pitch and roll read as 0 below 0x008fef08. A closer hit replaces the
// trace (its entity number +0x30 the entity's +0x224); the solid bytes are or'ed either way. eax, ecx and edx as the
// game leaves them
void SV_ClipMoveToEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002E80B0 push ebp
    c.ebp = c.esp;  // 002E80B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E80B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x58u;  // 002E80B6 sub esp, 0x58
    Push(c, c.esi);  // 002E80B9 push esi
    Push(c, c.edi);  // 002E80BA push edi
    c.edi = c.ecx;  // 002E80BB mov edi, ecx
    c.ecx = R32(c.edi + 0x64u);  // 002E80BD mov ecx, [edi+0x64]
    c.edi = c.edi + 0xFFFFFF30u;  // 002E80C0 add edi, 0xFFFFFF30
    c.esi = c.eax;  // 002E80C6 mov esi, eax
    c.eax = R32(c.esi + 0x98u);  // 002E80C8 mov eax, [esi+0x98]
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x50u, 0x0u);  // 002E80D0 mov dword ptr [esp+0x50], 0x00
    W32(c.esp + 0x54u, 0x0u);  // 002E80D8 mov dword ptr [esp+0x54], 0x00
    if ((ua & ub) == 0) goto loc_002E8261;  // 002E80E0 jz 0x002E8261
    c.eax = R32(c.esi + 0x90u);  // 002E80E6 mov eax, [esi+0x90]
    if (c.eax == 0) goto loc_002E811C;  // 002E80EE jz 0x002E811C
    if (R32(c.edi + 0x224u) == c.eax) goto loc_002E8261;  // 002E80F6 jz 0x002E8261
    c.ecx = R32(c.edi + 0x1A0u);  // 002E80FC mov ecx, [edi+0x1A0]
    if (c.ecx == c.eax) goto loc_002E8261;  // 002E8104 jz 0x002E8261
    c.eax = R32(c.esi + 0x94u);  // 002E810A mov eax, [esi+0x94]
    if (c.ecx != c.eax) goto loc_002E811C;  // 002E8112 jnz 0x002E811C
    if (c.eax != 0) goto loc_002E8261;  // 002E8116 jnz 0x002E8261
loc_002E811C:
    c.ecx = c.edi;  // 002E811C mov ecx, edi
    CallAt(c, 0x002CF830, 0x002E8123);  // 002E811E call 0x002CF830
    c.ecx = c.eax;  // 002E8123 mov ecx, eax
    c.edx = c.edi + 0x150u;  // 002E8125 lea edx, [edi+0x150]
    c.eax = R32(c.edx);  // 002E812B mov eax, [edx]
    W32(c.esp + 0x10u, c.eax);  // 002E812D mov [esp+0x10], eax
    c.eax = R32(c.edx + 0x4u);  // 002E8131 mov eax, [edx+0x04]
    W32(c.esp + 0x14u, c.eax);  // 002E8134 mov [esp+0x14], eax
    c.eax = R32(c.edx + 0x8u);  // 002E8138 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E813B mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 002E813E mov [esp+0x18], eax
    ua = R32(c.edi + 0x134u); ub = 0x800000u;
    W32(c.esp + 0x1Cu, c.edx);  // 002E814C mov [esp+0x1C], edx
    if ((ua & ub) == 0) goto loc_002E8185;  // 002E8150 jz 0x002E8185
    x87_push(c, double(F(c.esp + 0x18u)));  // 002E8152 fld [esp+0x18]
    c.xmm[0] = X86Xmm{};  // 002E8156 xorps xmm0, xmm0
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002E8159 fabs
    x87_push(c, double(F(0x8FEF08u)));  // 002E815B fld [0x008FEF08]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002E8161 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002E8163 fstp st0
    if (da > db) {  // 002E8165 jbe 0x002E816D
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002E8167 movss [esp+0x18], xmm0
    }
    x87_push(c, double(F(c.esp + 0x10u)));  // 002E816D fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002E8171 fabs
    x87_push(c, double(F(0x8FEF08u)));  // 002E8173 fld [0x008FEF08]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002E8179 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002E817B fstp st0
    if (!(da > db)) goto loc_002E8185;  // 002E817D jbe 0x002E8185
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002E817F movss [esp+0x10], xmm0
loc_002E8185:
    c.eax = R32(c.edi + 0xDCu);  // 002E8185 mov eax, [edi+0xDC]
    if (c.eax == 0) {  // 002E818D jnz 0x002E81B5
        c.eax = R32(0x82E290u);  // 002E818F mov eax, [0x0082E290]
        c.edx = R32(0x82E294u);  // 002E8194 mov edx, [0x0082E294]
        W32(c.esp + 0x10u, c.eax);  // 002E819A mov [esp+0x10], eax
        c.eax = R32(0x82E298u);  // 002E819E mov eax, [0x0082E298]
        W32(c.esp + 0x14u, c.edx);  // 002E81A3 mov [esp+0x14], edx
        c.edx = R32(0x82E29Cu);  // 002E81A7 mov edx, [0x0082E29C]
        W32(c.esp + 0x18u, c.eax);  // 002E81AD mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, c.edx);  // 002E81B1 mov [esp+0x1C], edx
    }
    c.eax = R32(c.esi + 0x9Cu);  // 002E81B5 mov eax, [esi+0x9C]
    LoadSS(c, 0, R32(c.esi + 0x70u));  // 002E81BB movss xmm0, dword ptr [esi+0x70]
    Push(c, c.eax);  // 002E81C0 push eax
    c.edx = c.esp + 0x14u;  // 002E81C1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 002E81C5 push edx
    c.edx = R32(c.esi + 0x98u);  // 002E81C6 mov edx, [esi+0x98]
    Push(c, c.edx);  // 002E81CC push edx
    Push(c, c.ecx);  // 002E81CD push ecx
    Push(c, c.esi);  // 002E81CE push esi
    c.edx = c.esi + 0x40u;  // 002E81CF lea edx, [esi+0x40]
    Push(c, c.edx);  // 002E81D2 push edx
    c.edx = c.esi + 0x30u;  // 002E81D3 lea edx, [esi+0x30]
    Push(c, c.edx);  // 002E81D6 push edx
    c.edx = c.esp + 0x3Cu;  // 002E81D7 lea edx, [esp+0x3C]
    c.eax = c.edi + 0x140u;  // 002E81DB lea eax, [edi+0x140]
    c.ecx = c.esi + 0x10u;  // 002E81E1 lea ecx, [esi+0x10]
    Push(c, c.edx);  // 002E81E4 push edx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 002E81E5 movss [esp+0x60], xmm0
    CallAt(c, 0x002E70C0, 0x002E81F0);  // 002E81EB call 0x002E70C0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 002E81F0 movss xmm0, dword ptr [esp+0x60]
    c.esp = c.esp + 0x20u;  // 002E81F6 add esp, 0x20
    if (c.xmm[0].f[0] >= F(c.esi + 0x70u)) {  // 002E81FD jb 0x002E8229
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x5Cu)));  // 002E81FF mov al, byte ptr [esp+0x5C]
        SetLow8(c.ecx, uint32_t(R8(c.esi + 0x8Cu)));  // 002E8203 mov cl, byte ptr [esi+0x8C]
        SetLow8(c.ecx, (c.ecx & 0xFF) | (c.eax & 0xFF));  // 002E8209 or cl, al
        SetLow8(c.eax, uint32_t(R8(c.esi + 0x8Du)));  // 002E820B mov al, byte ptr [esi+0x8D]
        W8(c.esi + 0x8Cu, uint8_t((c.ecx & 0xFF)));  // 002E8211 mov byte ptr [esi+0x8C], cl
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x5Du)));  // 002E8217 mov cl, byte ptr [esp+0x5D]
        SetLow8(c.eax, (c.eax & 0xFF) | (c.ecx & 0xFF));  // 002E821B or al, cl
        W8(c.esi + 0x8Du, uint8_t((c.eax & 0xFF)));  // 002E821D mov byte ptr [esi+0x8D], al
        c.edi = Pop(c);  // 002E8223 pop edi
        c.esi = Pop(c);  // 002E8224 pop esi
        c.esp = c.ebp;  // 002E8225 mov esp, ebp
        c.ebp = Pop(c);  // 002E8227 pop ebp
        return Ret(c);  // 002E8228 ret
    }
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x8Cu)));  // 002E8229 mov dl, byte ptr [esi+0x8C]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x5Cu)));  // 002E822F mov al, byte ptr [esp+0x5C]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x5Du)));  // 002E8233 mov cl, byte ptr [esp+0x5D]
    SetLow8(c.eax, (c.eax & 0xFF) | (c.edx & 0xFF));  // 002E8237 or al, dl
    W8(c.esp + 0x5Cu, uint8_t((c.eax & 0xFF)));  // 002E8239 mov byte ptr [esp+0x5C], al
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x8Du)));  // 002E823D mov al, byte ptr [esi+0x8D]
    SetLow8(c.ecx, (c.ecx & 0xFF) | (c.eax & 0xFF));  // 002E8243 or cl, al
    W8(c.esp + 0x5Du, uint8_t((c.ecx & 0xFF)));  // 002E8245 mov byte ptr [esp+0x5D], cl
    c.ecx = R32(c.edi + 0x224u);  // 002E8249 mov ecx, [edi+0x224]
    W32(c.esp + 0x50u, c.ecx);  // 002E824F mov [esp+0x50], ecx
    c.edi = c.esi + 0x50u;  // 002E8253 lea edi, [esi+0x50]
    c.ecx = 0x10u;  // 002E8256 mov ecx, 0x10
    c.esi = c.esp + 0x20u;  // 002E825B lea esi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 002E825F rep movsd
loc_002E8261:
    c.edi = Pop(c);  // 002E8261 pop edi
    c.esi = Pop(c);  // 002E8262 pop esi
    c.esp = c.ebp;  // 002E8263 mov esp, ebp
    c.ebp = Pop(c);  // 002E8265 pop ebp
    return Ret(c);  // 002E8266 ret
}

// SV_ClipToEntity (002E8270)
// SV_ClipToEntity: whether a box trace from the identity row through the entity (its clip model or a box of its
// bounds, its origin +0x140 and angles +0x150) starts in it: CM_TransformedBoxTrace with the results' fraction 1 and
// +0x30, +0x34 cleared; the answer is the results' startsolid byte (+0x3d)
void SV_ClipToEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002E8270 push ebp
    c.ebp = c.esp;  // 002E8271 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E8273 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x68u;  // 002E8276 sub esp, 0x68
    Push(c, c.ebx);  // 002E8279 push ebx
    c.ebx = R32(c.esi + 0xDCu);  // 002E827A mov ebx, [esi+0xDC]
    c.eax = 0u;  // 002E8280 xor eax, eax
    ua = c.ebx; ub = c.eax;
    Push(c, c.edi);  // 002E8284 push edi
    W32(c.esp + 0x60u, c.eax);  // 002E8285 mov [esp+0x60], eax
    W32(c.esp + 0x64u, c.eax);  // 002E8289 mov [esp+0x64], eax
    if (ua != ub) goto loc_002E82C8;  // 002E828D jnz 0x002E82C8
    c.eax = R32(c.esi + 0xD4u);  // 002E828F mov eax, [esi+0xD4]
    ua = ((c.eax >> 8) & 0xFF); ub = 0x2u;
    c.ecx = c.esi + 0xE0u;  // 002E8298 lea ecx, [esi+0xE0]
    if ((ua & ub) != 0) {  // 002E829E jz 0x002E82AE
        c.eax = R32(c.esi + 0x134u);  // 002E82A0 mov eax, [esi+0x134]
        Push(c, c.eax);  // 002E82A6 push eax
        c.edx = 0x1u;  // 002E82A7 mov edx, 0x01
        goto loc_002E82B7;  // 002E82AC jmp 0x002E82B7
    }
    c.edx = R32(c.esi + 0x134u);  // 002E82AE mov edx, [esi+0x134]
    Push(c, c.edx);  // 002E82B4 push edx
    c.edx = 0u;  // 002E82B5 xor edx, edx
loc_002E82B7:
    c.eax = c.esi + 0xF0u;  // 002E82B7 lea eax, [esi+0xF0]
    Push(c, c.ecx);  // 002E82BD push ecx
    CallAt(c, 0x002CCC50, 0x002E82C3);  // 002E82BE call 0x002CCC50
    c.esp = c.esp + 0x8u;  // 002E82C3 add esp, 0x08
    c.ebx = c.eax;  // 002E82C6 mov ebx, eax
loc_002E82C8:
    c.edx = R32(0x82E298u);  // 002E82C8 mov edx, [0x0082E298]
    c.eax = R32(0x82E290u);  // 002E82CE mov eax, [0x0082E290]
    c.ecx = R32(0x82E294u);  // 002E82D3 mov ecx, [0x0082E294]
    c.edi = R32(0x82E29Cu);  // 002E82D9 mov edi, [0x0082E29C]
    LoadSS(c, 0, R32(0x83EB20u));  // 002E82DF movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x18u, c.edx);  // 002E82E7 mov [esp+0x18], edx
    W32(c.esp + 0x28u, c.edx);  // 002E82EB mov [esp+0x28], edx
    c.edx = R32(c.ebp + 0x10u);  // 002E82EF mov edx, [ebp+0x10]
    Push(c, c.edx);  // 002E82F2 push edx
    W32(c.esp + 0x14u, c.eax);  // 002E82F3 mov [esp+0x14], eax
    W32(c.esp + 0x24u, c.eax);  // 002E82F7 mov [esp+0x24], eax
    c.eax = c.esi + 0x150u;  // 002E82FB lea eax, [esi+0x150]
    Push(c, c.eax);  // 002E8301 push eax
    Push(c, 0xFFFFFFFFu);  // 002E8302 push 0xFFFFFFFF
    W32(c.esp + 0x20u, c.ecx);  // 002E8304 mov [esp+0x20], ecx
    W32(c.esp + 0x30u, c.ecx);  // 002E8308 mov [esp+0x30], ecx
    c.ecx = R32(c.ebp + 0x8u);  // 002E830C mov ecx, [ebp+0x08]
    Push(c, c.ebx);  // 002E830F push ebx
    Push(c, c.ecx);  // 002E8310 push ecx
    c.edx = c.esp + 0x24u;  // 002E8311 lea edx, [esp+0x24]
    Push(c, c.edx);  // 002E8315 push edx
    c.ecx = c.esp + 0x38u;  // 002E8316 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 002E831A push ecx
    c.ecx = R32(c.ebp + 0xCu);  // 002E831B mov ecx, [ebp+0x0C]
    c.edx = c.esp + 0x4Cu;  // 002E831E lea edx, [esp+0x4C]
    c.eax = c.esi + 0x140u;  // 002E8322 lea eax, [esi+0x140]
    Push(c, c.edx);  // 002E8328 push edx
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 002E8329 movss [esp+0x70], xmm0
    W32(c.esp + 0x3Cu, c.edi);  // 002E832F mov [esp+0x3C], edi
    W32(c.esp + 0x4Cu, c.edi);  // 002E8333 mov [esp+0x4C], edi
    CallAt(c, 0x002E70C0, 0x002E833C);  // 002E8337 call 0x002E70C0
    c.eax = uint32_t(R8(c.esp + 0x8Du));  // 002E833C movzx eax, byte ptr [esp+0x8D]
    c.esp = c.esp + 0x20u;  // 002E8344 add esp, 0x20
    c.edi = Pop(c);  // 002E8347 pop edi
    c.ebx = Pop(c);  // 002E8348 pop ebx
    c.esp = c.ebp;  // 002E8349 mov esp, ebp
    c.ebp = Pop(c);  // 002E834B pop ebp
    return Ret(c);  // 002E834C ret
}

// SV_SectorSightTrace_r (002E8350)
// SV_SectorSightTrace_r: a sight trace (clip as in SV_SightClipToEntity) through the sector tree from node (axis +0,
// contents +8, the split +0xc, entities +0x10, children +0x1c/+0x20), for the segment start..end with fractions f1,
// f2: a segment on one side goes down that side; one that crosses is split there (the middle point and fraction in
// single precision, the point packed) and goes down the near side first, then the far side; then the node's own
// entities (their link +0xe0). -1 on the first hit, else 0; eax, ecx and edx as the game leaves them
void SV_SectorSightTrace_r(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E8350 push ebp
    c.ebp = c.esp;  // 002E8351 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E8353 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 002E8356 sub esp, 0x24
    Push(c, c.ebx);  // 002E8359 push ebx
    Push(c, c.esi);  // 002E835A push esi
    c.esi = R32(c.ebp + 0xCu);  // 002E835B mov esi, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 002E835E mov ecx, [esi+0x08]
    Push(c, c.edi);  // 002E8361 push edi
    c.edi = R32(c.ebp + 0x8u);  // 002E8362 mov edi, [ebp+0x08]
    c.eax = R32(c.edi + 0x30u);  // 002E8365 mov eax, [edi+0x30]
    if ((c.ecx & c.eax) == 0) goto loc_002E84BC;  // 002E836A jz 0x002E84BC
    c.ecx = R32(c.esi);  // 002E8370 mov ecx, [esi]
    c.eax = R32(c.ebp + 0x18u);  // 002E8372 mov eax, [ebp+0x18]
    c.ebx = R32(c.ebp + 0x1Cu);  // 002E8375 mov ebx, [ebp+0x1C]
    c.xmm[3] = X86Xmm{};  // 002E8378 xorps xmm3, xmm3
    c.ecx = c.ecx << 2u;  // 002E837B shl ecx, 0x02
    LoadSS(c, 1, R32(c.ecx + c.eax * 1));  // 002E837E movss xmm1, dword ptr [ecx+eax*1]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0xCu);  // 002E8383 subss xmm1, [esi+0x0C]
    fa = c.xmm[1].f[0]; fb = c.xmm[3].f[0];
    LoadSS(c, 0, R32(c.ecx + c.ebx * 1));  // 002E838B movss xmm0, dword ptr [ecx+ebx*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0xCu);  // 002E8390 subss xmm0, [esi+0x0C]
    if (!(fa >= fb)) goto loc_002E83A3;  // 002E8395 jb 0x002E83A3
    if (!(c.xmm[0].f[0] >= c.xmm[3].f[0])) goto loc_002E83A3;  // 002E839A jb 0x002E83A3
    Push(c, c.ebx);  // 002E839C push ebx
    Push(c, c.eax);  // 002E839D push eax
    c.eax = R32(c.esi + 0x1Cu);  // 002E839E mov eax, [esi+0x1C]
    goto loc_002E83B2;  // 002E83A1 jmp 0x002E83B2
loc_002E83A3:
    if (!(c.xmm[3].f[0] >= c.xmm[1].f[0])) goto loc_002E83D3;  // 002E83A6 jb 0x002E83D3
    if (!(c.xmm[3].f[0] >= c.xmm[0].f[0])) goto loc_002E83D3;  // 002E83AB jb 0x002E83D3
    Push(c, c.ebx);  // 002E83AD push ebx
    Push(c, c.eax);  // 002E83AE push eax
    c.eax = R32(c.esi + 0x20u);  // 002E83AF mov eax, [esi+0x20]
loc_002E83B2:
    c.ecx = R32(c.ebp + 0x14u);  // 002E83B2 mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x10u);  // 002E83B5 mov edx, [ebp+0x10]
    Push(c, c.ecx);  // 002E83B8 push ecx
    Push(c, c.edx);  // 002E83B9 push edx
    Push(c, c.eax);  // 002E83BA push eax
    Push(c, c.edi);  // 002E83BB push edi
    CallAt(c, 0x002E8350, 0x002E83C1);  // 002E83BC call 0x002E8350
    c.esp = c.esp + 0x18u;  // 002E83C1 add esp, 0x18
    if (c.eax == 0) goto loc_002E84A0;  // 002E83C6 jz 0x002E84A0
    c.edi = Pop(c);  // 002E83CC pop edi
    c.esi = Pop(c);  // 002E83CD pop esi
    c.ebx = Pop(c);  // 002E83CE pop ebx
    c.esp = c.ebp;  // 002E83CF mov esp, ebp
    c.ebp = Pop(c);  // 002E83D1 pop ebp
    return Ret(c);  // 002E83D2 ret
loc_002E83D3:
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    LoadSS(c, 4, R32(c.ebp + 0x14u));  // 002E83D6 movss xmm4, dword ptr [ebp+0x14]
    c.xmm[2] = c.xmm[1];  // 002E83DB movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002E83DE subss xmm2, xmm0
    c.ecx = c.eax;  // 002E83E2 mov ecx, eax
    c.edx = R32(c.ecx);  // 002E83E4 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 002E83E6 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 002E83EA mov edx, [ecx+0x04]
    c.xmm[0] = c.xmm[1];  // 002E83ED movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002E83F0 divss xmm0, xmm2
    LoadSS(c, 2, R32(c.ebp + 0x10u));  // 002E83F4 movss xmm2, dword ptr [ebp+0x10]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002E83F9 subss xmm4, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002E83FD mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 002E8401 addss xmm4, xmm2
    c.xmm[2] = M128(c.ebx);  // 002E8405 movaps xmm2, [ebx]
    W32(c.esp + 0x24u, c.edx);  // 002E8408 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E840C mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002E840F mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 002E8412 movss [esp+0x1C], xmm4
    c.xmm[4] = M128(c.eax);  // 002E8418 movaps xmm4, [eax]
    SubPs(c.xmm[2], c.xmm[4]);  // 002E841B subps xmm2, xmm4
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 002E841E movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002E8422 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[2]);  // 002E8426 mulps xmm0, xmm2
    W32(c.esp + 0x28u, c.edx);  // 002E8429 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 002E842D mov [esp+0x2C], ecx
    c.xmm[2] = M128(c.esp + 0x20u);  // 002E8431 movaps xmm2, [esp+0x20]
    AddPs(c.xmm[2], c.xmm[0]);  // 002E8436 addps xmm2, xmm0
    M128(c.esp + 0x20u) = c.xmm[2];  // 002E8439 movaps [esp+0x20], xmm2
    W32(c.esp + 0x18u, 0x1u);  // 002E843E mov dword ptr [esp+0x18], 0x01
    if (!(fa > fb)) {  // 002E8446 jnbe 0x002E8450
        W32(c.esp + 0x18u, 0x0u);  // 002E8448 mov dword ptr [esp+0x18], 0x00
    }
    c.ecx = R32(c.ebp + 0x10u);  // 002E8450 mov ecx, [ebp+0x10]
    c.edx = c.esp + 0x20u;  // 002E8453 lea edx, [esp+0x20]
    Push(c, c.edx);  // 002E8457 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 002E8458 mov edx, [esp+0x1C]
    Push(c, c.eax);  // 002E845C push eax
    c.eax = R32(c.esp + 0x24u);  // 002E845D mov eax, [esp+0x24]
    Push(c, c.eax);  // 002E8461 push eax
    c.eax = R32(c.esi + c.edx * 4 + 0x1Cu);  // 002E8462 mov eax, [esi+edx*4+0x1C]
    Push(c, c.ecx);  // 002E8466 push ecx
    Push(c, c.eax);  // 002E8467 push eax
    Push(c, c.edi);  // 002E8468 push edi
    CallAt(c, 0x002E8350, 0x002E846E);  // 002E8469 call 0x002E8350
    c.esp = c.esp + 0x18u;  // 002E846E add esp, 0x18
    if (c.eax != 0) goto loc_002E84BE;  // 002E8473 jnz 0x002E84BE
    c.edx = R32(c.ebp + 0x14u);  // 002E8475 mov edx, [ebp+0x14]
    c.eax = R32(c.esp + 0x1Cu);  // 002E8478 mov eax, [esp+0x1C]
    Push(c, c.ebx);  // 002E847C push ebx
    c.ecx = c.esp + 0x24u;  // 002E847D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 002E8481 push ecx
    Push(c, c.edx);  // 002E8482 push edx
    c.edx = R32(c.esp + 0x24u);  // 002E8483 mov edx, [esp+0x24]
    c.ecx = 0x8u;  // 002E8487 mov ecx, 0x08
    c.ecx = c.ecx - c.edx;  // 002E848C sub ecx, edx
    c.edx = R32(c.esi + c.ecx * 4);  // 002E848E mov edx, [esi+ecx*4]
    Push(c, c.eax);  // 002E8491 push eax
    Push(c, c.edx);  // 002E8492 push edx
    Push(c, c.edi);  // 002E8493 push edi
    CallAt(c, 0x002E8350, 0x002E8499);  // 002E8494 call 0x002E8350
    c.esp = c.esp + 0x18u;  // 002E8499 add esp, 0x18
    if (c.eax != 0) goto loc_002E84BE;  // 002E849E jnz 0x002E84BE
loc_002E84A0:
    c.esi = R32(c.esi + 0x10u);  // 002E84A0 mov esi, [esi+0x10]
    if (c.esi == 0) goto loc_002E84BC;  // 002E84A5 jz 0x002E84BC
loc_002E84A7:
    c.eax = c.esi;  // 002E84A7 mov eax, esi
    CallAt(c, 0x002E7770, 0x002E84AE);  // 002E84A9 call 0x002E7770
    if (c.eax != 0) goto loc_002E84BE;  // 002E84B0 jnz 0x002E84BE
    c.esi = R32(c.esi + 0xE0u);  // 002E84B2 mov esi, [esi+0xE0]
    if (c.esi != 0) goto loc_002E84A7;  // 002E84BA jnz 0x002E84A7
loc_002E84BC:
    c.eax = 0u;  // 002E84BC xor eax, eax
loc_002E84BE:
    c.edi = Pop(c);  // 002E84BE pop edi
    c.esi = Pop(c);  // 002E84BF pop esi
    c.ebx = Pop(c);  // 002E84C0 pop ebx
    c.esp = c.ebp;  // 002E84C1 mov esp, ebp
    c.ebp = Pop(c);  // 002E84C3 pop ebp
    return Ret(c);  // 002E84C4 ret
}

// SV_SectorBoxSightTrace_r (002E8650)
// SV_SectorBoxSightTrace_r: a box sight trace (clip: its half sizes +0x20, the contents mask +0x60) through the sector
// tree from node (axis +0, contents +8, the split +0xc, entities +0x10, children +0x1c/+0x20) for the segment p1..p2
// with fractions f1, f2, as Q3's SV_ClipMoveToEntities_r splits a box: a segment at least the half size off the
// split on one side goes down that side alone; else the near side gets the segment up to the far edge of the box
// (its fraction clamped to 1) and the far side the rest from the near edge (clamped to 0), with the points packed;
// then the node's entities (their link +0xe0). -1 on the first hit, else 0. Its calls and the frames below them go
// where the game's do
void SV_SectorBoxSightTrace_r(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E8650 push ebp
    c.ebp = c.esp;  // 002E8651 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E8653 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 002E8656 sub esp, 0x34
    c.eax = R32(c.ebp + 0x8u);  // 002E8659 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax + 0x60u);  // 002E865C mov ecx, [eax+0x60]
    Push(c, c.ebx);  // 002E865F push ebx
    Push(c, c.esi);  // 002E8660 push esi
    Push(c, c.edi);  // 002E8661 push edi
    c.edi = R32(c.ebp + 0xCu);  // 002E8662 mov edi, [ebp+0x0C]
    if ((R32(c.edi + 0x8u) & c.ecx) == 0) goto loc_002E8867;  // 002E8668 jz 0x002E8867
    c.ecx = R32(c.edi);  // 002E866E mov ecx, [edi]
    c.esi = R32(c.ebp + 0x18u);  // 002E8670 mov esi, [ebp+0x18]
    LoadSS(c, 0, R32(c.esi + c.ecx * 4));  // 002E8673 movss xmm0, dword ptr [esi+ecx*4]
    c.ebx = R32(c.ebp + 0x1Cu);  // 002E8678 mov ebx, [ebp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0xCu);  // 002E867B subss xmm0, [edi+0x0C]
    LoadSS(c, 1, R32(c.eax + c.ecx * 4 + 0x20u));  // 002E8680 movss xmm1, dword ptr [eax+ecx*4+0x20]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    LoadSS(c, 2, R32(c.ebx + c.ecx * 4));  // 002E8689 movss xmm2, dword ptr [ebx+ecx*4]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0xCu);  // 002E868E subss xmm2, [edi+0x0C]
    if (!(fa >= fb)) goto loc_002E86AA;  // 002E8693 jb 0x002E86AA
    if (!(c.xmm[2].f[0] >= c.xmm[1].f[0])) goto loc_002E86AA;  // 002E8698 jb 0x002E86AA
    c.edx = R32(c.ebp + 0x14u);  // 002E869A mov edx, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x10u);  // 002E869D mov ecx, [ebp+0x10]
    Push(c, c.ebx);  // 002E86A0 push ebx
    Push(c, c.esi);  // 002E86A1 push esi
    Push(c, c.edx);  // 002E86A2 push edx
    c.edx = R32(c.edi + 0x1Cu);  // 002E86A3 mov edx, [edi+0x1C]
    Push(c, c.ecx);  // 002E86A6 push ecx
    Push(c, c.edx);  // 002E86A7 push edx
    goto loc_002E86CC;  // 002E86A8 jmp 0x002E86CC
loc_002E86AA:
    c.xmm[4] = X86Xmm{};  // 002E86AA xorps xmm4, xmm4
    c.xmm[3] = c.xmm[4];  // 002E86AD movaps xmm3, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 002E86B0 subss xmm3, xmm1
    if (!(c.xmm[3].f[0] >= c.xmm[0].f[0])) goto loc_002E86E4;  // 002E86B7 jb 0x002E86E4
    if (!(c.xmm[3].f[0] >= c.xmm[2].f[0])) goto loc_002E86E4;  // 002E86BC jb 0x002E86E4
    c.ecx = R32(c.ebp + 0x14u);  // 002E86BE mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x10u);  // 002E86C1 mov edx, [ebp+0x10]
    Push(c, c.ebx);  // 002E86C4 push ebx
    Push(c, c.esi);  // 002E86C5 push esi
    Push(c, c.ecx);  // 002E86C6 push ecx
    c.ecx = R32(c.edi + 0x20u);  // 002E86C7 mov ecx, [edi+0x20]
    Push(c, c.edx);  // 002E86CA push edx
    Push(c, c.ecx);  // 002E86CB push ecx
loc_002E86CC:
    Push(c, c.eax);  // 002E86CC push eax
    CallAt(c, 0x002E8650, 0x002E86D2);  // 002E86CD call 0x002E8650
    c.esp = c.esp + 0x18u;  // 002E86D2 add esp, 0x18
    if (c.eax == 0) goto loc_002E8841;  // 002E86D7 jz 0x002E8841
    c.edi = Pop(c);  // 002E86DD pop edi
    c.esi = Pop(c);  // 002E86DE pop esi
    c.ebx = Pop(c);  // 002E86DF pop ebx
    c.esp = c.ebp;  // 002E86E0 mov esp, ebp
    c.ebp = Pop(c);  // 002E86E2 pop ebp
    return Ret(c);  // 002E86E3 ret
loc_002E86E4:
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_002E8870;  // 002E86E7 jbe 0x002E8870
    LoadSS(c, 4, R32(0x83EB20u));  // 002E86ED movss xmm4, dword ptr [0x0083EB20]
    c.xmm[3] = c.xmm[0];  // 002E86F5 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 002E86F8 subss xmm3, xmm2
    c.xmm[2] = c.xmm[4];  // 002E86FC movaps xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];  // 002E86FF divss xmm2, xmm3
    c.xmm[3] = c.xmm[1];  // 002E8703 movaps xmm3, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002E8706 addss xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002E870A mulss xmm3, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E870E subss xmm0, xmm1
    W32(c.esp + 0x18u, 0x1u);  // 002E8712 mov dword ptr [esp+0x18], 0x01
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 002E871A movss [esp+0x14], xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002E8720 mulss xmm0, xmm2
loc_002E8724:
    if (!(c.xmm[0].f[0] > c.xmm[4].f[0])) goto loc_002E872C;  // 002E8727 jbe 0x002E872C
    c.xmm[0] = c.xmm[4];  // 002E8729 movaps xmm0, xmm4
loc_002E872C:
    c.xmm[2] = M128(c.esi);  // 002E872C movaps xmm2, [esi]
    c.xmm[1] = M128(c.ebx);  // 002E872F movaps xmm1, [ebx]
    SubPs(c.xmm[1], c.xmm[2]);  // 002E8732 subps xmm1, xmm2
    c.edx = c.esi;  // 002E8735 mov edx, esi
    c.ecx = R32(c.edx);  // 002E8737 mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 002E8739 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002E873D mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 002E8740 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002E8744 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E8747 mov edx, [edx+0x0C]
    c.xmm[2].u[0] = c.xmm[0].u[0];  // 002E874A movss xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 002E874E shufps xmm2, xmm2, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 002E8752 mulps xmm2, xmm1
    W32(c.esp + 0x28u, c.ecx);  // 002E8755 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 002E8759 mov [esp+0x2C], edx
    c.xmm[1] = M128(c.esp + 0x20u);  // 002E875D movaps xmm1, [esp+0x20]
    c.edx = R32(c.ebp + 0x10u);  // 002E8762 mov edx, [ebp+0x10]
    AddPs(c.xmm[1], c.xmm[2]);  // 002E8765 addps xmm1, xmm2
    LoadSS(c, 2, R32(c.ebp + 0x10u));  // 002E8768 movss xmm2, dword ptr [ebp+0x10]
    M128(c.esp + 0x30u) = c.xmm[1];  // 002E876D movaps [esp+0x30], xmm1
    LoadSS(c, 1, R32(c.ebp + 0x14u));  // 002E8772 movss xmm1, dword ptr [ebp+0x14]
    c.ecx = c.esp + 0x30u;  // 002E8777 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 002E877B push ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002E877C subss xmm1, xmm2
    Push(c, c.esi);  // 002E8780 push esi
    Push(c, c.ecx);  // 002E8781 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 002E8782 mov ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002E8786 movss [esp+0x28], xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002E878C mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002E8790 addss xmm1, xmm2
    W32(c.esp, c.xmm[1].u[0]);  // 002E8794 movss [esp], xmm1
    Push(c, c.edx);  // 002E8799 push edx
    c.edx = R32(c.edi + c.ecx * 4 + 0x1Cu);  // 002E879A mov edx, [edi+ecx*4+0x1C]
    Push(c, c.edx);  // 002E879E push edx
    Push(c, c.eax);  // 002E879F push eax
    CallAt(c, 0x002E8650, 0x002E87A5);  // 002E87A0 call 0x002E8650
    c.esp = c.esp + 0x18u;  // 002E87A5 add esp, 0x18
    if (c.eax != 0) goto loc_002E8869;  // 002E87AA jnz 0x002E8869
    c.xmm[0] = X86Xmm{};  // 002E87B0 xorps xmm0, xmm0
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 002E87B3 movss xmm2, dword ptr [esp+0x14]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 002E87BC jbe 0x002E87C7
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002E87BE movss [esp+0x14], xmm0
        c.xmm[2] = c.xmm[0];  // 002E87C4 movaps xmm2, xmm0
    }
    c.ecx = R32(c.esi + 0x4u);  // 002E87C7 mov ecx, [esi+0x04]
    c.edx = R32(c.esi + 0x8u);  // 002E87CA mov edx, [esi+0x08]
    c.eax = R32(c.esi);  // 002E87CD mov eax, [esi]
    c.xmm[0] = M128(c.esi);  // 002E87CF movaps xmm0, [esi]
    c.xmm[1] = M128(c.ebx);  // 002E87D2 movaps xmm1, [ebx]
    SubPs(c.xmm[1], c.xmm[0]);  // 002E87D5 subps xmm1, xmm0
    W32(c.esp + 0x24u, c.ecx);  // 002E87D8 mov [esp+0x24], ecx
    Push(c, c.ebx);  // 002E87DC push ebx
    W32(c.esp + 0x2Cu, c.edx);  // 002E87DD mov [esp+0x2C], edx
    c.edx = R32(c.ebp + 0x14u);  // 002E87E1 mov edx, [ebp+0x14]
    c.ecx = c.esp + 0x34u;  // 002E87E4 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 002E87E8 push ecx
    W32(c.esp + 0x28u, c.eax);  // 002E87E9 mov [esp+0x28], eax
    c.eax = R32(c.esi + 0xCu);  // 002E87ED mov eax, [esi+0x0C]
    Push(c, c.edx);  // 002E87F0 push edx
    c.edx = R32(c.ebp + 0x8u);  // 002E87F1 mov edx, [ebp+0x08]
    Push(c, c.ecx);  // 002E87F4 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 002E87F5 mov ecx, [esp+0x28]
    c.xmm[0].u[0] = c.xmm[2].u[0];  // 002E87F9 movss xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002E87FD shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 002E8801 mulps xmm0, xmm1
    W32(c.esp + 0x3Cu, c.eax);  // 002E8804 mov [esp+0x3C], eax
    c.xmm[1] = M128(c.esp + 0x30u);  // 002E8808 movaps xmm1, [esp+0x30]
    AddPs(c.xmm[1], c.xmm[0]);  // 002E880D addps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002E8810 movss xmm0, dword ptr [esp+0x2C]
    c.eax = 0x8u;  // 002E8816 mov eax, 0x08
    c.eax = c.eax - c.ecx;  // 002E881B sub eax, ecx
    M128(c.esp + 0x40u) = c.xmm[1];  // 002E881D movaps [esp+0x40], xmm1
    c.ecx = R32(c.edi + c.eax * 4);  // 002E8822 mov ecx, [edi+eax*4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002E8825 mulss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebp + 0x10u));  // 002E8829 addss xmm0, [ebp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 002E882E movss [esp], xmm0
    Push(c, c.ecx);  // 002E8833 push ecx
    Push(c, c.edx);  // 002E8834 push edx
    CallAt(c, 0x002E8650, 0x002E883A);  // 002E8835 call 0x002E8650
    c.esp = c.esp + 0x18u;  // 002E883A add esp, 0x18
    if (c.eax != 0) goto loc_002E8869;  // 002E883F jnz 0x002E8869
loc_002E8841:
    c.edi = R32(c.edi + 0x10u);  // 002E8841 mov edi, [edi+0x10]
    if (c.edi == 0) goto loc_002E8867;  // 002E8846 jz 0x002E8867
    c.esi = R32(c.ebp + 0x8u);  // 002E8848 mov esi, [ebp+0x08]
    goto loc_002E8850;  // 002E884B jmp 0x002E8850
loc_002E8850:
    c.ecx = c.edi;  // 002E8850 mov ecx, edi
    c.eax = c.esi;  // 002E8852 mov eax, esi
    CallAt(c, 0x002E78B0, 0x002E8859);  // 002E8854 call 0x002E78B0
    if (c.eax != 0) goto loc_002E8869;  // 002E885B jnz 0x002E8869
    c.edi = R32(c.edi + 0xE0u);  // 002E885D mov edi, [edi+0xE0]
    if (c.edi != 0) goto loc_002E8850;  // 002E8865 jnz 0x002E8850
loc_002E8867:
    c.eax = 0u;  // 002E8867 xor eax, eax
loc_002E8869:
    c.edi = Pop(c);  // 002E8869 pop edi
    c.esi = Pop(c);  // 002E886A pop esi
    c.ebx = Pop(c);  // 002E886B pop ebx
    c.esp = c.ebp;  // 002E886C mov esp, ebp
    c.ebp = Pop(c);  // 002E886E pop ebp
    return Ret(c);  // 002E886F ret
loc_002E8870:
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x18u, 0x0u);  // 002E8873 mov dword ptr [esp+0x18], 0x00
    if (fa > fb) {  // 002E887B jbe 0x002E88B4
        LoadSS(c, 4, R32(0x83EB20u));  // 002E887D movss xmm4, dword ptr [0x0083EB20]
        c.xmm[3] = c.xmm[0];  // 002E8885 movaps xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 002E8888 subss xmm3, xmm2
        c.xmm[2] = c.xmm[4];  // 002E888C movaps xmm2, xmm4
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];  // 002E888F divss xmm2, xmm3
        c.xmm[3] = c.xmm[0];  // 002E8893 movaps xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 002E8896 subss xmm3, xmm1
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002E889A addss xmm1, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002E889E mulss xmm3, xmm2
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002E88A2 mulss xmm1, xmm2
        W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 002E88A6 movss [esp+0x14], xmm3
        c.xmm[0] = c.xmm[1];  // 002E88AC movaps xmm0, xmm1
        goto loc_002E8724;  // 002E88AF jmp 0x002E8724
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002E88B4 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 002E88BC movss [esp+0x14], xmm4
    goto loc_002E872C;  // 002E88C2 jmp 0x002E872C
}

// SV_ClipMoveToEntities_r (002E88D0)
// SV_ClipMoveToEntities_r: a move (clip: its half sizes +0x20, the trace's fraction +0x70, the contents mask +0x98)
// through the sector tree from node, split as SV_SectorBoxSightTrace_r splits a box sight trace, but each side's
// result not looked at, and nothing once f1 reaches the trace's fraction; then each of the node's entities clipped
// (SV_ClipMoveToEntity). Its calls and the frames below them go where the game's do
void SV_ClipMoveToEntities_r(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E88D0 push ebp
    c.ebp = c.esp;  // 002E88D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E88D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 002E88D6 sub esp, 0x34
    LoadSS(c, 5, R32(c.ebp + 0x10u));  // 002E88D9 movss xmm5, dword ptr [ebp+0x10]
    Push(c, c.ebx);  // 002E88DE push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 002E88DF mov ebx, [ebp+0x08]
    fa = c.xmm[5].f[0]; fb = F(c.ebx + 0x70u);
    Push(c, c.esi);  // 002E88E6 push esi
    Push(c, c.edi);  // 002E88E7 push edi
    if (fa >= fb) goto loc_002E8AD3;  // 002E88E8 jnb 0x002E8AD3
    c.edi = R32(c.ebp + 0xCu);  // 002E88EE mov edi, [ebp+0x0C]
    c.eax = R32(c.ebx + 0x98u);  // 002E88F1 mov eax, [ebx+0x98]
    if ((R32(c.edi + 0x8u) & c.eax) == 0) goto loc_002E8AD3;  // 002E88FA jz 0x002E8AD3
    c.eax = R32(c.edi);  // 002E8900 mov eax, [edi]
    c.esi = R32(c.ebp + 0x18u);  // 002E8902 mov esi, [ebp+0x18]
    LoadSS(c, 0, R32(c.esi + c.eax * 4));  // 002E8905 movss xmm0, dword ptr [esi+eax*4]
    c.ecx = R32(c.ebp + 0x1Cu);  // 002E890A mov ecx, [ebp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0xCu);  // 002E890D subss xmm0, [edi+0x0C]
    LoadSS(c, 1, R32(c.ebx + c.eax * 4 + 0x20u));  // 002E8912 movss xmm1, dword ptr [ebx+eax*4+0x20]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    LoadSS(c, 2, R32(c.ecx + c.eax * 4));  // 002E891B movss xmm2, dword ptr [ecx+eax*4]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0xCu);  // 002E8920 subss xmm2, [edi+0x0C]
    if (!(fa >= fb)) goto loc_002E893F;  // 002E8925 jb 0x002E893F
    if (!(c.xmm[2].f[0] >= c.xmm[1].f[0])) goto loc_002E893F;  // 002E892A jb 0x002E893F
    c.edx = R32(c.ebp + 0x10u);  // 002E892C mov edx, [ebp+0x10]
    c.eax = R32(c.edi + 0x1Cu);  // 002E892F mov eax, [edi+0x1C]
    Push(c, c.ecx);  // 002E8932 push ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002E8933 mov ecx, [ebp+0x14]
    Push(c, c.esi);  // 002E8936 push esi
    Push(c, c.ecx);  // 002E8937 push ecx
    Push(c, c.edx);  // 002E8938 push edx
    Push(c, c.eax);  // 002E8939 push eax
    goto loc_002E8AA9;  // 002E893A jmp 0x002E8AA9
loc_002E893F:
    c.xmm[4] = X86Xmm{};  // 002E893F xorps xmm4, xmm4
    c.xmm[3] = c.xmm[4];  // 002E8942 movaps xmm3, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 002E8945 subss xmm3, xmm1
    if (!(c.xmm[3].f[0] >= c.xmm[0].f[0])) goto loc_002E8966;  // 002E894C jb 0x002E8966
    if (!(c.xmm[3].f[0] >= c.xmm[2].f[0])) goto loc_002E8966;  // 002E8951 jb 0x002E8966
    c.edx = R32(c.ebp + 0x10u);  // 002E8953 mov edx, [ebp+0x10]
    c.eax = R32(c.edi + 0x20u);  // 002E8956 mov eax, [edi+0x20]
    Push(c, c.ecx);  // 002E8959 push ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002E895A mov ecx, [ebp+0x14]
    Push(c, c.esi);  // 002E895D push esi
    Push(c, c.ecx);  // 002E895E push ecx
    Push(c, c.edx);  // 002E895F push edx
    Push(c, c.eax);  // 002E8960 push eax
    goto loc_002E8AA9;  // 002E8961 jmp 0x002E8AA9
loc_002E8966:
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_002E8ADA;  // 002E8969 jbe 0x002E8ADA
    LoadSS(c, 4, R32(0x83EB20u));  // 002E896F movss xmm4, dword ptr [0x0083EB20]
    c.xmm[3] = c.xmm[0];  // 002E8977 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 002E897A subss xmm3, xmm2
    c.xmm[2] = c.xmm[4];  // 002E897E movaps xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];  // 002E8981 divss xmm2, xmm3
    c.xmm[3] = c.xmm[1];  // 002E8985 movaps xmm3, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002E8988 addss xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002E898C mulss xmm3, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E8990 subss xmm0, xmm1
    W32(c.esp + 0x18u, 0x1u);  // 002E8994 mov dword ptr [esp+0x18], 0x01
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 002E899C movss [esp+0x14], xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002E89A2 mulss xmm0, xmm2
loc_002E89A6:
    if (!(c.xmm[0].f[0] > c.xmm[4].f[0])) goto loc_002E89AE;  // 002E89A9 jbe 0x002E89AE
    c.xmm[0] = c.xmm[4];  // 002E89AB movaps xmm0, xmm4
loc_002E89AE:
    c.xmm[1] = M128(c.ecx);  // 002E89AE movaps xmm1, [ecx]
    c.xmm[2] = M128(c.esi);  // 002E89B1 movaps xmm2, [esi]
    SubPs(c.xmm[1], c.xmm[2]);  // 002E89B4 subps xmm1, xmm2
    c.ecx = c.esi;  // 002E89B7 mov ecx, esi
    c.edx = R32(c.ecx);  // 002E89B9 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002E89BB mov eax, [ecx+0x04]
    W32(c.esp + 0x20u, c.edx);  // 002E89BE mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E89C2 mov edx, [ecx+0x08]
    W32(c.esp + 0x24u, c.eax);  // 002E89C5 mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0xCu);  // 002E89C9 mov eax, [ecx+0x0C]
    c.xmm[2].u[0] = c.xmm[0].u[0];  // 002E89CC movss xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 002E89D0 shufps xmm2, xmm2, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 002E89D4 mulps xmm2, xmm1
    W32(c.esp + 0x28u, c.edx);  // 002E89D7 mov [esp+0x28], edx
    c.edx = R32(c.ebp + 0x10u);  // 002E89DB mov edx, [ebp+0x10]
    W32(c.esp + 0x2Cu, c.eax);  // 002E89DE mov [esp+0x2C], eax
    c.xmm[1] = M128(c.esp + 0x20u);  // 002E89E2 movaps xmm1, [esp+0x20]
    c.eax = R32(c.esp + 0x18u);  // 002E89E7 mov eax, [esp+0x18]
    AddPs(c.xmm[1], c.xmm[2]);  // 002E89EB addps xmm1, xmm2
    M128(c.esp + 0x30u) = c.xmm[1];  // 002E89EE movaps [esp+0x30], xmm1
    LoadSS(c, 1, R32(c.ebp + 0x14u));  // 002E89F3 movss xmm1, dword ptr [ebp+0x14]
    c.ecx = c.esp + 0x30u;  // 002E89F8 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 002E89FC push ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 002E89FD subss xmm1, xmm5
    Push(c, c.esi);  // 002E8A01 push esi
    Push(c, c.ecx);  // 002E8A02 push ecx
    c.ecx = R32(c.edi + c.eax * 4 + 0x1Cu);  // 002E8A03 mov ecx, [edi+eax*4+0x1C]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002E8A07 movss [esp+0x28], xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002E8A0D mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002E8A11 addss xmm1, xmm5
    W32(c.esp, c.xmm[1].u[0]);  // 002E8A15 movss [esp], xmm1
    Push(c, c.edx);  // 002E8A1A push edx
    Push(c, c.ecx);  // 002E8A1B push ecx
    Push(c, c.ebx);  // 002E8A1C push ebx
    CallAt(c, 0x002E88D0, 0x002E8A22);  // 002E8A1D call 0x002E88D0
    c.xmm[0] = X86Xmm{};  // 002E8A22 xorps xmm0, xmm0
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 002E8A25 movss xmm2, dword ptr [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 002E8A2B add esp, 0x18
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 002E8A31 jbe 0x002E8A3C
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002E8A33 movss [esp+0x14], xmm0
        c.xmm[2] = c.xmm[0];  // 002E8A39 movaps xmm2, xmm0
    }
    c.edx = R32(c.esi);  // 002E8A3C mov edx, [esi]
    c.eax = R32(c.ebp + 0x1Cu);  // 002E8A3E mov eax, [ebp+0x1C]
    c.xmm[1] = M128(c.eax);  // 002E8A41 movaps xmm1, [eax]
    c.ecx = R32(c.esi + 0x4u);  // 002E8A44 mov ecx, [esi+0x04]
    c.xmm[0] = M128(c.esi);  // 002E8A47 movaps xmm0, [esi]
    W32(c.esp + 0x20u, c.edx);  // 002E8A4A mov [esp+0x20], edx
    c.edx = R32(c.esi + 0x8u);  // 002E8A4E mov edx, [esi+0x08]
    Push(c, c.eax);  // 002E8A51 push eax
    c.eax = R32(c.ebp + 0x14u);  // 002E8A52 mov eax, [ebp+0x14]
    SubPs(c.xmm[1], c.xmm[0]);  // 002E8A55 subps xmm1, xmm0
    W32(c.esp + 0x2Cu, c.edx);  // 002E8A58 mov [esp+0x2C], edx
    c.edx = c.esp + 0x34u;  // 002E8A5C lea edx, [esp+0x34]
    Push(c, c.edx);  // 002E8A60 push edx
    W32(c.esp + 0x2Cu, c.ecx);  // 002E8A61 mov [esp+0x2C], ecx
    c.ecx = R32(c.esi + 0xCu);  // 002E8A65 mov ecx, [esi+0x0C]
    Push(c, c.eax);  // 002E8A68 push eax
    c.eax = R32(c.esp + 0x24u);  // 002E8A69 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 002E8A6D push ecx
    c.xmm[0].u[0] = c.xmm[2].u[0];  // 002E8A6E movss xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002E8A72 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 002E8A76 mulps xmm0, xmm1
    W32(c.esp + 0x3Cu, c.ecx);  // 002E8A79 mov [esp+0x3C], ecx
    c.xmm[1] = M128(c.esp + 0x30u);  // 002E8A7D movaps xmm1, [esp+0x30]
    AddPs(c.xmm[1], c.xmm[0]);  // 002E8A82 addps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002E8A85 movss xmm0, dword ptr [esp+0x2C]
    c.ecx = 0x8u;  // 002E8A8B mov ecx, 0x08
    c.ecx = c.ecx - c.eax;  // 002E8A90 sub ecx, eax
    M128(c.esp + 0x40u) = c.xmm[1];  // 002E8A92 movaps [esp+0x40], xmm1
    c.edx = R32(c.edi + c.ecx * 4);  // 002E8A97 mov edx, [edi+ecx*4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002E8A9A mulss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebp + 0x10u));  // 002E8A9E addss xmm0, [ebp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 002E8AA3 movss [esp], xmm0
    Push(c, c.edx);  // 002E8AA8 push edx
loc_002E8AA9:
    Push(c, c.ebx);  // 002E8AA9 push ebx
    CallAt(c, 0x002E88D0, 0x002E8AAF);  // 002E8AAA call 0x002E88D0
    c.edi = R32(c.edi + 0x10u);  // 002E8AAF mov edi, [edi+0x10]
    c.esp = c.esp + 0x18u;  // 002E8AB2 add esp, 0x18
    if (c.edi == 0) goto loc_002E8AD3;  // 002E8AB7 jz 0x002E8AD3
    // 002E8AB9 lea esp, [esp] (filler)
loc_002E8AC0:
    c.ecx = c.edi;  // 002E8AC0 mov ecx, edi
    c.eax = c.ebx;  // 002E8AC2 mov eax, ebx
    CallAt(c, 0x002E80B0, 0x002E8AC9);  // 002E8AC4 call 0x002E80B0
    c.edi = R32(c.edi + 0xE0u);  // 002E8AC9 mov edi, [edi+0xE0]
    if (c.edi != 0) goto loc_002E8AC0;  // 002E8AD1 jnz 0x002E8AC0
loc_002E8AD3:
    c.edi = Pop(c);  // 002E8AD3 pop edi
    c.esi = Pop(c);  // 002E8AD4 pop esi
    c.ebx = Pop(c);  // 002E8AD5 pop ebx
    c.esp = c.ebp;  // 002E8AD6 mov esp, ebp
    c.ebp = Pop(c);  // 002E8AD8 pop ebp
    return Ret(c);  // 002E8AD9 ret
loc_002E8ADA:
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x18u, 0x0u);  // 002E8ADD mov dword ptr [esp+0x18], 0x00
    if (fa > fb) {  // 002E8AE5 jbe 0x002E8B1E
        LoadSS(c, 4, R32(0x83EB20u));  // 002E8AE7 movss xmm4, dword ptr [0x0083EB20]
        c.xmm[3] = c.xmm[0];  // 002E8AEF movaps xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 002E8AF2 subss xmm3, xmm2
        c.xmm[2] = c.xmm[4];  // 002E8AF6 movaps xmm2, xmm4
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];  // 002E8AF9 divss xmm2, xmm3
        c.xmm[3] = c.xmm[0];  // 002E8AFD movaps xmm3, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 002E8B00 subss xmm3, xmm1
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002E8B04 addss xmm1, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002E8B08 mulss xmm3, xmm2
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002E8B0C mulss xmm1, xmm2
        W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 002E8B10 movss [esp+0x14], xmm3
        c.xmm[0] = c.xmm[1];  // 002E8B16 movaps xmm0, xmm1
        goto loc_002E89A6;  // 002E8B19 jmp 0x002E89A6
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002E8B1E movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 002E8B26 movss [esp+0x14], xmm4
    goto loc_002E89AE;  // 002E8B2C jmp 0x002E89AE
}

// SV_SightTraceSector (002E9170): SV_SectorSightTrace_r of the trace (eax) from the root sector (0x935664) at
// fraction 0..1 (in: EAX)
void SV_SightTraceSector(X86Context& c) {
    c.ecx = c.eax + 0x10u;  // 002E9170 lea ecx, [eax+0x10]
    Push(c, c.ecx);  // 002E9173 push ecx
    Push(c, c.eax);  // 002E9174 push eax
    Push(c, 0x3F800000u);  // 002E9175 push 0x3F800000
    Push(c, 0x0u);  // 002E917A push 0x00
    Push(c, 0x935664u);  // 002E917C push 0x935664
    Push(c, c.eax);  // 002E9181 push eax
    CallAt(c, 0x002E8350, 0x002E9187);  // 002E9182 call 0x002E8350
    c.esp = c.esp + 0x18u;  // 002E9187 add esp, 0x18
    return Ret(c);  // 002E918A ret
}

// SV_PointTraceToEntities (002E9190): SV_PointTraceToEntities_r of the trace (eax) from the root sector (0x935664)
// (in: EAX)
void SV_PointTraceToEntities(X86Context& c) {
    c.edx = R32(c.eax + 0x40u);  // 002E9190 mov edx, [eax+0x40]
    c.ecx = c.eax + 0x10u;  // 002E9193 lea ecx, [eax+0x10]
    Push(c, c.ecx);  // 002E9196 push ecx
    Push(c, c.eax);  // 002E9197 push eax
    Push(c, c.edx);  // 002E9198 push edx
    Push(c, 0x0u);  // 002E9199 push 0x00
    Push(c, 0x935664u);  // 002E919B push 0x935664
    Push(c, c.eax);  // 002E91A0 push eax
    CallAt(c, 0x002E84D0, 0x002E91A6);  // 002E91A1 call 0x002E84D0
    c.esp = c.esp + 0x18u;  // 002E91A6 add esp, 0x18
    return Ret(c);  // 002E91A9 ret
}

// SV_BoxSightTraceSector (002E91B0): SV_SectorBoxSightTrace_r of the trace (eax) from the root sector (0x935664) at
// fraction 0..1 (in: EAX)
void SV_BoxSightTraceSector(X86Context& c) {
    c.ecx = c.eax + 0x40u;  // 002E91B0 lea ecx, [eax+0x40]
    Push(c, c.ecx);  // 002E91B3 push ecx
    c.edx = c.eax + 0x30u;  // 002E91B4 lea edx, [eax+0x30]
    Push(c, c.edx);  // 002E91B7 push edx
    Push(c, 0x3F800000u);  // 002E91B8 push 0x3F800000
    Push(c, 0x0u);  // 002E91BD push 0x00
    Push(c, 0x935664u);  // 002E91BF push 0x935664
    Push(c, c.eax);  // 002E91C4 push eax
    CallAt(c, 0x002E8650, 0x002E91CA);  // 002E91C5 call 0x002E8650
    c.esp = c.esp + 0x18u;  // 002E91CA add esp, 0x18
    return Ret(c);  // 002E91CD ret
}

// SV_ClipMoveToEntities (002E91D0): SV_ClipMoveToEntities_r of the trace (eax) from the root sector (0x935664) (in:
// EAX)
void SV_ClipMoveToEntities(X86Context& c) {
    c.ecx = c.eax + 0x40u;  // 002E91D0 lea ecx, [eax+0x40]
    Push(c, c.ecx);  // 002E91D3 push ecx
    c.ecx = R32(c.eax + 0x70u);  // 002E91D4 mov ecx, [eax+0x70]
    c.edx = c.eax + 0x30u;  // 002E91D7 lea edx, [eax+0x30]
    Push(c, c.edx);  // 002E91DA push edx
    Push(c, c.ecx);  // 002E91DB push ecx
    Push(c, 0x0u);  // 002E91DC push 0x00
    Push(c, 0x935664u);  // 002E91DE push 0x935664
    Push(c, c.eax);  // 002E91E3 push eax
    CallAt(c, 0x002E88D0, 0x002E91E9);  // 002E91E4 call 0x002E88D0
    c.esp = c.esp + 0x18u;  // 002E91E9 add esp, 0x18
    return Ret(c);  // 002E91EC ret
}

// SV_CapsuleTrace (002E95B0)
// SV_CapsuleTrace (actor movement and path traces): the world part through CM_CandidateCapsuleTrace into a local
// 0x40-byte result in the game's frame, its entity number the world's (0x0095f534 +8, +0x224) unless the fraction is
// 1. A fraction of 0 is the answer; else SV_Trace's entity part: a move clip block in the frame (half-size box -hs, hs,
// hs + 0x0082e640, the centered start and end, the trace, the pass entity, its owner (+0x1a0 of its record, read
// without a null check), the content mask, capsule 1) through 0x002e88d0 over the sector tree 0x00935664; a nearer
// entity hit moves endpos to start + (end - start) times its fraction. The clip's trace is the answer
void SV_CapsuleTrace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E95B0 push ebp
    c.ebp = c.esp;  // 002E95B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E95B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x104u;  // 002E95B6 sub esp, 0x104
    Push(c, c.ebx);  // 002E95BC push ebx
    c.ebx = R32(c.ebp + 0x14u);  // 002E95BD mov ebx, [ebp+0x14]
    Push(c, c.esi);  // 002E95C0 push esi
    Push(c, c.edi);  // 002E95C1 push edi
    c.eax = 0u;  // 002E95C2 xor eax, eax
    c.ecx = 0x10u;  // 002E95C4 mov ecx, 0x10
    c.edi = c.esp + 0xD0u;  // 002E95C9 lea edi, [esp+0xD0]
    x86_rep_stos(c, kernel::g_base, 4);  // 002E95D0 rep stosd
    c.eax = R32(c.ebp + 0x28u);  // 002E95D2 mov eax, [ebp+0x28]
    c.ecx = R32(c.ebp + 0x20u);  // 002E95D5 mov ecx, [ebp+0x20]
    Push(c, c.eax);  // 002E95D8 push eax
    c.eax = R32(c.ebp + 0xCu);  // 002E95D9 mov eax, [ebp+0x0C]
    Push(c, c.ecx);  // 002E95DC push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 002E95DD mov ecx, [ebp+0x08]
    c.edx = c.esp + 0xD8u;  // 002E95E0 lea edx, [esp+0xD8]
    Push(c, c.edx);  // 002E95E7 push edx
    Push(c, c.eax);  // 002E95E8 push eax
    c.eax = R32(c.ebp + 0x1Cu);  // 002E95E9 mov eax, [ebp+0x1C]
    Push(c, c.ecx);  // 002E95EC push ecx
    c.ecx = R32(c.ebp + 0x18u);  // 002E95ED mov ecx, [ebp+0x18]
    CallAt(c, 0x002E20E0, 0x002E95F5);  // 002E95F0 call 0x002E20E0
    LoadSS(c, 0, R32(c.esp + 0x104u));  // 002E95F5 movss xmm0, dword ptr [esp+0x104]
    c.esp = c.esp + 0x14u;  // 002E95FE add esp, 0x14
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002E9608 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002E960C jnp 0x002E961F
        c.edx = R32(0x95F534u);  // 002E960E mov edx, [0x0095F534]
        c.eax = R32(c.edx + 0x8u);  // 002E9614 mov eax, [edx+0x08]
        c.eax = R32(c.eax + 0x224u);  // 002E9617 mov eax, [eax+0x224]
        goto loc_002E9621;  // 002E961D jmp 0x002E9621
    }
    c.eax = 0u;  // 002E961F xor eax, eax
loc_002E9621:
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esp + 0x100u, c.eax);  // 002E9628 mov [esp+0x100], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 002E962F lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.esi = c.esp + 0xD0u;  // 002E9633 lea esi, [esp+0xD0]
    c.ecx = 0x10u;  // 002E963A mov ecx, 0x10
    if (!EvenParity(ua & ub)) goto loc_002E9833;  // 002E963F jnp 0x002E9833
    c.edx = 0u;  // 002E9645 xor edx, edx
    c.edi = c.esp + 0x80u;  // 002E9647 lea edi, [esp+0x80]
    W32(c.esp + 0xC4u, c.edx);  // 002E964E mov [esp+0xC4], edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002E9655 rep movsd
    c.ecx = R32(c.ebp + 0x28u);  // 002E9657 mov ecx, [ebp+0x28]
    W32(c.esp + 0xC8u, c.ecx);  // 002E965A mov [esp+0xC8], ecx
    c.ecx = R32(c.ebp + 0x24u);  // 002E9661 mov ecx, [ebp+0x24]
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0xC0u, c.ecx);  // 002E9666 mov [esp+0xC0], ecx
    W32(c.esp + 0xCCu, 0x1u);  // 002E966D mov dword ptr [esp+0xCC], 0x01
    if (ua == ub) goto loc_002E96AA;  // 002E9678 jz 0x002E96AA
    c.eax = c.ecx;  // 002E967A mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002E967C and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002E969D;  // 002E9686 jnl 0x002E969D
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 002E9688 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002E968F shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_002E969D;  // 002E9694 jnz 0x002E969D
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002E9696 mov edx, [eax*8+0x97A968]
loc_002E969D:
    c.edx = R32(c.edx + 0x1A0u);  // 002E969D mov edx, [edx+0x1A0]
    W32(c.esp + 0xC4u, c.edx);  // 002E96A3 mov [esp+0xC4], edx
loc_002E96AA:
    c.ecx = R32(c.ebp + 0x18u);  // 002E96AA mov ecx, [ebp+0x18]
    c.xmm[1] = M128(c.ecx);  // 002E96AD movaps xmm1, [ecx]
    c.eax = R32(c.ebp + 0x1Cu);  // 002E96B0 mov eax, [ebp+0x1C]
    c.xmm[0] = M128(c.eax);  // 002E96B3 movaps xmm0, [eax]
    SubPs(c.xmm[0], c.xmm[1]);  // 002E96B6 subps xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB24u));  // 002E96B9 movss xmm1, dword ptr [0x0083EB24]
    c.xmm[2] = M128(0x82E0B0u);  // 002E96C1 movaps xmm2, [0x0082E0B0]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002E96C8 shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 002E96CC mulps xmm0, xmm1
    M128(c.esp + 0x50u) = c.xmm[0];  // 002E96CF movaps [esp+0x50], xmm0
    c.edx = R32(c.esp + 0x50u);  // 002E96D4 mov edx, [esp+0x50]
    W32(c.esp + 0x40u, c.edx);  // 002E96D8 mov [esp+0x40], edx
    c.edx = R32(c.esp + 0x54u);  // 002E96DC mov edx, [esp+0x54]
    W32(c.esp + 0x44u, c.edx);  // 002E96E0 mov [esp+0x44], edx
    c.edx = R32(c.esp + 0x58u);  // 002E96E4 mov edx, [esp+0x58]
    W32(c.esp + 0x48u, c.edx);  // 002E96E8 mov [esp+0x48], edx
    c.edx = R32(c.esp + 0x5Cu);  // 002E96EC mov edx, [esp+0x5C]
    c.esi = R32(c.ebp + 0x20u);  // 002E96F0 mov esi, [ebp+0x20]
    W32(c.esp + 0x4Cu, c.edx);  // 002E96F3 mov [esp+0x4C], edx
    c.edx = R32(c.ecx);  // 002E96F7 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 002E96F9 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 002E96FD mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 002E9700 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E9704 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002E9707 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 002E970A mov [esp+0x2C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002E970E mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 002E9711 mov [esp+0x14], ecx
    W32(c.esp + 0x28u, c.edx);  // 002E9715 mov [esp+0x28], edx
    c.edx = R32(c.eax);  // 002E9719 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 002E971B mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x8u);  // 002E971F mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002E9722 mov eax, [eax+0x0C]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = a ^ b; } }  // 002E9725 xorps xmm2, xmm0
    W32(c.esp + 0x18u, c.edx);  // 002E9728 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 002E972C mov [esp+0x1C], eax
    M128(c.esp + 0x30u) = c.xmm[2];  // 002E9730 movaps [esp+0x30], xmm2
    c.xmm[2] = M128(0x82E640u);  // 002E9735 movaps xmm2, [0x0082E640]
    AddPs(c.xmm[0], c.xmm[2]);  // 002E973C addps xmm0, xmm2
    c.xmm[2] = M128(c.esp + 0x20u);  // 002E973F movaps xmm2, [esp+0x20]
    M128(c.esp + 0x50u) = c.xmm[0];  // 002E9744 movaps [esp+0x50], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 002E9749 movaps xmm0, [esp+0x10]
    c.ecx = c.ebx;  // 002E974E mov ecx, ebx
    c.edx = R32(c.ecx);  // 002E9750 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002E9752 mov eax, [ecx+0x04]
    W32(c.esp + 0x10u, c.edx);  // 002E9755 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E9759 mov edx, [ecx+0x08]
    W32(c.esp + 0x14u, c.eax);  // 002E975C mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0xCu);  // 002E9760 mov eax, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002E9763 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 002E9767 mov [esp+0x1C], eax
    c.ecx = c.esi;  // 002E976B mov ecx, esi
    c.edx = R32(c.ecx);  // 002E976D mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002E976F mov eax, [ecx+0x04]
    AddPs(c.xmm[0], c.xmm[2]);  // 002E9772 addps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 002E9775 mulps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 002E9778 movaps xmm1, [esp+0x10]
    W32(c.esp + 0x10u, c.edx);  // 002E977D mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E9781 mov edx, [ecx+0x08]
    W32(c.esp + 0x14u, c.eax);  // 002E9784 mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0xCu);  // 002E9788 mov eax, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002E978B mov [esp+0x18], edx
    c.ecx = c.esp + 0x70u;  // 002E978F lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 002E9793 push ecx
    W32(c.esp + 0x20u, c.eax);  // 002E9794 mov [esp+0x20], eax
    c.eax = R32(c.esp + 0xA4u);  // 002E9798 mov eax, [esp+0xA4]
    c.edx = c.esp + 0x64u;  // 002E979F lea edx, [esp+0x64]
    Push(c, c.edx);  // 002E97A3 push edx
    Push(c, c.eax);  // 002E97A4 push eax
    AddPs(c.xmm[1], c.xmm[0]);  // 002E97A5 addps xmm1, xmm0
    Push(c, 0x0u);  // 002E97A8 push 0x00
    M128(c.esp + 0x70u) = c.xmm[1];  // 002E97AA movaps [esp+0x70], xmm1
    c.xmm[1] = M128(c.esp + 0x20u);  // 002E97AF movaps xmm1, [esp+0x20]
    c.ecx = c.esp + 0x40u;  // 002E97B4 lea ecx, [esp+0x40]
    Push(c, 0x935664u);  // 002E97B8 push 0x935664
    AddPs(c.xmm[1], c.xmm[0]);  // 002E97BD addps xmm1, xmm0
    Push(c, c.ecx);  // 002E97C0 push ecx
    M128(c.esp + 0x88u) = c.xmm[1];  // 002E97C1 movaps [esp+0x88], xmm1
    CallAt(c, 0x002E88D0, 0x002E97CE);  // 002E97C9 call 0x002E88D0
    LoadSS(c, 0, R32(c.esp + 0xB8u));  // 002E97CE movss xmm0, dword ptr [esp+0xB8]
    c.esp = c.esp + 0x18u;  // 002E97D7 add esp, 0x18
    LoadSS(c, 1, R32(c.esp + 0xF0u));  // 002E97DA movss xmm1, dword ptr [esp+0xF0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002E97E6 jbe 0x002E9827
        c.edx = R32(c.ebx);  // 002E97E8 mov edx, [ebx]
        c.xmm[2] = M128(c.ebx);  // 002E97EA movaps xmm2, [ebx]
        c.xmm[1] = M128(c.esi);  // 002E97ED movaps xmm1, [esi]
        c.eax = R32(c.ebx + 0x4u);  // 002E97F0 mov eax, [ebx+0x04]
        c.ecx = R32(c.ebx + 0x8u);  // 002E97F3 mov ecx, [ebx+0x08]
        W32(c.esp + 0x10u, c.edx);  // 002E97F6 mov [esp+0x10], edx
        c.edx = R32(c.ebx + 0xCu);  // 002E97FA mov edx, [ebx+0x0C]
        SubPs(c.xmm[1], c.xmm[2]);  // 002E97FD subps xmm1, xmm2
        c.xmm[0].u[0] = c.xmm[0].u[0];  // 002E9800 movss xmm0, xmm0
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002E9804 shufps xmm0, xmm0, 0x00
        MulPs(c.xmm[0], c.xmm[1]);  // 002E9808 mulps xmm0, xmm1
        W32(c.esp + 0x14u, c.eax);  // 002E980B mov [esp+0x14], eax
        W32(c.esp + 0x18u, c.ecx);  // 002E980F mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 002E9813 mov [esp+0x1C], edx
        c.xmm[1] = M128(c.esp + 0x10u);  // 002E9817 movaps xmm1, [esp+0x10]
        AddPs(c.xmm[1], c.xmm[0]);  // 002E981C addps xmm1, xmm0
        M128(c.esp + 0x80u) = c.xmm[1];  // 002E981F movaps [esp+0x80], xmm1
    }
    c.ecx = 0x10u;  // 002E9827 mov ecx, 0x10
    c.esi = c.esp + 0x80u;  // 002E982C lea esi, [esp+0x80]
loc_002E9833:
    c.edi = R32(c.ebp + 0x10u);  // 002E9833 mov edi, [ebp+0x10]
    x86_rep_movs(c, kernel::g_base, 4);  // 002E9836 rep movsd
    c.edi = Pop(c);  // 002E9838 pop edi
    c.esi = Pop(c);  // 002E9839 pop esi
    c.ebx = Pop(c);  // 002E983A pop ebx
    c.esp = c.ebp;  // 002E983B mov esp, ebp
    c.ebp = Pop(c);  // 002E983D pop ebp
    return Ret(c);  // 002E983E ret
}

// SV_Trace (002E9AF0)
// SV_Trace (start in ebx; results, mins, maxs, end, the pass entity's handle, the contents mask, the capsule flag,
// two words for the point clip, the static models flag, a float for the point clip): Q3's SV_Trace. CM_BoxTrace
// against the world into a 0x40-byte trace on the frame (+0xd0, cleared), its entity number (+0x30) the world's
// (0x0095f534 +8, +0x224) unless the fraction is 1. A fraction of 0 is the answer; with the static models flag the
// static models are traced too (0x002db3e0) and again a fraction of 0 is the answer. Then the entities: a box of no
// size ((maxs - mins) summed over x, y, z is 0) through the point walk with a point clip on the frame (+0x30: start,
// end, the trace, the pass entity, its owner (+0x1a0 of its entity when the handle is live), the mask and the extra
// words); any other box through the move walk with a move clip (+0x30: -half size, half size, half size + 0x0082e640,
// the centered start and end, the trace, pass, owner, mask, capsule), where a nearer entity hit than the world's
// moves endpos to start + frac * (end - start). The clip's trace is the answer. The frame, the calls and the
// registers are the game's (the frame at the game's esp, so the callees see the same stack)
void SV_Trace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E9AF0 push ebp
    c.ebp = c.esp;  // 002E9AF1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E9AF3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x108u;  // 002E9AF6 sub esp, 0x108
    c.edx = R32(c.ebp + 0x14u);  // 002E9AFC mov edx, [ebp+0x14]
    Push(c, c.esi);  // 002E9AFF push esi
    c.esi = R32(c.ebp + 0x10u);  // 002E9B00 mov esi, [ebp+0x10]
    Push(c, c.edi);  // 002E9B03 push edi
    c.eax = 0u;  // 002E9B04 xor eax, eax
    c.ecx = 0x10u;  // 002E9B06 mov ecx, 0x10
    c.edi = c.esp + 0xD0u;  // 002E9B0B lea edi, [esp+0xD0]
    x86_rep_stos(c, kernel::g_base, 4);  // 002E9B12 rep stosd
    c.eax = R32(c.ebp + 0x20u);  // 002E9B14 mov eax, [ebp+0x20]
    c.ecx = R32(c.ebp + 0x1Cu);  // 002E9B17 mov ecx, [ebp+0x1C]
    c.edi = R32(c.ebp + 0xCu);  // 002E9B1A mov edi, [ebp+0x0C]
    Push(c, c.eax);  // 002E9B1D push eax
    Push(c, c.ecx);  // 002E9B1E push ecx
    Push(c, 0x0u);  // 002E9B1F push 0x00
    Push(c, c.edi);  // 002E9B21 push edi
    Push(c, c.edx);  // 002E9B22 push edx
    c.eax = c.esp + 0xE4u;  // 002E9B23 lea eax, [esp+0xE4]
    Push(c, c.ebx);  // 002E9B2A push ebx
    Push(c, c.eax);  // 002E9B2B push eax
    c.eax = 0u;  // 002E9B2C xor eax, eax
    c.ecx = c.esi;  // 002E9B2E mov ecx, esi
    CallAt(c, 0x002E5030, 0x002E9B35);  // 002E9B30 call 0x002E5030
    LoadSS(c, 0, R32(c.esp + 0x10Cu));  // 002E9B35 movss xmm0, dword ptr [esp+0x10C]
    c.esp = c.esp + 0x1Cu;  // 002E9B3E add esp, 0x1C
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002E9B48 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002E9B4C jnp 0x002E9B5F
        c.ecx = R32(0x95F534u);  // 002E9B4E mov ecx, [0x0095F534]
        c.edx = R32(c.ecx + 0x8u);  // 002E9B54 mov edx, [ecx+0x08]
        c.eax = R32(c.edx + 0x224u);  // 002E9B57 mov eax, [edx+0x224]
        goto loc_002E9B61;  // 002E9B5D jmp 0x002E9B61
    }
    c.eax = 0u;  // 002E9B5F xor eax, eax
loc_002E9B61:
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esp + 0x100u, c.eax);  // 002E9B68 mov [esp+0x100], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 002E9B6F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002E9B73 jnp 0x002E9BAC
        c.eax = R32(c.ebp + 0x2Cu);  // 002E9B75 mov eax, [ebp+0x2C]
        if (c.eax == 0) goto loc_002E9BC3;  // 002E9B7A jz 0x002E9BC3
        c.eax = R32(c.ebp + 0x1Cu);  // 002E9B7C mov eax, [ebp+0x1C]
        c.ecx = R32(c.ebp + 0x14u);  // 002E9B7F mov ecx, [ebp+0x14]
        Push(c, c.eax);  // 002E9B82 push eax
        Push(c, c.ecx);  // 002E9B83 push ecx
        c.edx = c.esp + 0xD8u;  // 002E9B84 lea edx, [esp+0xD8]
        Push(c, c.edx);  // 002E9B8B push edx
        c.eax = c.ebx;  // 002E9B8C mov eax, ebx
        CallAt(c, 0x002DB3E0, 0x002E9B93);  // 002E9B8E call 0x002DB3E0
        LoadSS(c, 0, R32(c.esp + 0xFCu));  // 002E9B93 movss xmm0, dword ptr [esp+0xFC]
        c.esp = c.esp + 0xCu;  // 002E9B9C add esp, 0x0C
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002E9BA6 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E9BC3;  // 002E9BAA jp 0x002E9BC3
    }
    c.edi = R32(c.ebp + 0x8u);  // 002E9BAC mov edi, [ebp+0x08]
    c.esi = c.esp + 0xD0u;  // 002E9BAF lea esi, [esp+0xD0]
    c.ecx = 0x10u;  // 002E9BB6 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 002E9BBB rep movsd
    c.edi = Pop(c);  // 002E9BBD pop edi
    c.esi = Pop(c);  // 002E9BBE pop esi
    c.esp = c.ebp;  // 002E9BBF mov esp, ebp
    c.ebp = Pop(c);  // 002E9BC1 pop ebp
    return Ret(c);  // 002E9BC2 ret
loc_002E9BC3:
    LoadSS(c, 0, R32(c.esi));  // 002E9BC3 movss xmm0, dword ptr [esi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 002E9BC7 subss xmm0, [edi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x4u));  // 002E9BCB addss xmm0, [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x4u);  // 002E9BD0 subss xmm0, [edi+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 002E9BD5 addss xmm0, [esi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x8u);  // 002E9BDA subss xmm0, [edi+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002E9BE6 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = R32(c.ebp + 0x1Cu);  // 002E9BEA mov eax, [ebp+0x1C]
    c.esi = c.esp + 0xD0u;  // 002E9BED lea esi, [esp+0xD0]
    c.ecx = 0x10u;  // 002E9BF4 mov ecx, 0x10
    if (EvenParity(ua & ub)) goto loc_002E9CED;  // 002E9BF9 jp 0x002E9CED
    c.edx = R32(c.ebx + 0x4u);  // 002E9BFF mov edx, [ebx+0x04]
    LoadSS(c, 0, R32(c.ebp + 0x30u));  // 002E9C02 movss xmm0, dword ptr [ebp+0x30]
    c.edi = c.esp + 0x50u;  // 002E9C07 lea edi, [esp+0x50]
    W32(c.esp + 0x94u, 0x0u);  // 002E9C0B mov dword ptr [esp+0x94], 0x00
    x86_rep_movs(c, kernel::g_base, 4);  // 002E9C16 rep movsd
    c.ecx = R32(c.ebx);  // 002E9C18 mov ecx, [ebx]
    W32(c.esp + 0x98u, c.eax);  // 002E9C1A mov [esp+0x98], eax
    c.eax = R32(c.ebx + 0x8u);  // 002E9C21 mov eax, [ebx+0x08]
    W32(c.esp + 0x38u, c.eax);  // 002E9C24 mov [esp+0x38], eax
    c.eax = R32(c.ebp + 0x14u);  // 002E9C28 mov eax, [ebp+0x14]
    W32(c.esp + 0x30u, c.ecx);  // 002E9C2B mov [esp+0x30], ecx
    c.ecx = R32(c.ebx + 0xCu);  // 002E9C2F mov ecx, [ebx+0x0C]
    W32(c.esp + 0x34u, c.edx);  // 002E9C32 mov [esp+0x34], edx
    c.edx = R32(c.eax);  // 002E9C36 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 002E9C38 mov [esp+0x3C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002E9C3C mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 002E9C3F mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 002E9C43 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002E9C46 mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 002E9C49 mov [esp+0x4C], eax
    c.eax = R32(c.ebp + 0x28u);  // 002E9C4D mov eax, [ebp+0x28]
    W32(c.esp + 0x44u, c.ecx);  // 002E9C50 mov [esp+0x44], ecx
    c.ecx = R32(c.ebp + 0x18u);  // 002E9C54 mov ecx, [ebp+0x18]
    W32(c.esp + 0xA4u, c.eax);  // 002E9C57 mov [esp+0xA4], eax
    c.eax = c.ecx;  // 002E9C5E mov eax, ecx
    W32(c.esp + 0x48u, c.edx);  // 002E9C60 mov [esp+0x48], edx
    c.edx = R32(c.ebp + 0x24u);  // 002E9C64 mov edx, [ebp+0x24]
    c.eax = c.eax & 0xFFFu;  // 002E9C67 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    W32(c.esp + 0x90u, c.ecx);  // 002E9C71 mov [esp+0x90], ecx
    W32(c.esp + 0x9Cu, c.edx);  // 002E9C78 mov [esp+0x9C], edx
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 002E9C7F movss [esp+0xA0], xmm0
    if (int32_t(ua) >= int32_t(ub)) goto loc_002E9CB8;  // 002E9C88 jnl 0x002E9CB8
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002E9C8A mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002E9C91 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002E9CB8;  // 002E9C96 jnz 0x002E9CB8
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 002E9C98 mov ecx, [eax*8+0x97A968]
    if (c.ecx == 0) goto loc_002E9CB8;  // 002E9CA1 jz 0x002E9CB8
    c.eax = c.ebp + 0x18u;  // 002E9CA3 lea eax, [ebp+0x18]
    CallAt(c, 0x00013860, 0x002E9CAB);  // 002E9CA6 call 0x00013860
    c.ecx = R32(c.eax + 0x1A0u);  // 002E9CAB mov ecx, [eax+0x1A0]
    W32(c.esp + 0x94u, c.ecx);  // 002E9CB1 mov [esp+0x94], ecx
loc_002E9CB8:
    c.ecx = R32(c.esp + 0x70u);  // 002E9CB8 mov ecx, [esp+0x70]
    c.edx = c.esp + 0x40u;  // 002E9CBC lea edx, [esp+0x40]
    Push(c, c.edx);  // 002E9CC0 push edx
    c.eax = c.esp + 0x34u;  // 002E9CC1 lea eax, [esp+0x34]
    Push(c, c.eax);  // 002E9CC5 push eax
    Push(c, c.ecx);  // 002E9CC6 push ecx
    Push(c, 0x0u);  // 002E9CC7 push 0x00
    c.edx = c.eax;  // 002E9CC9 mov edx, eax
    Push(c, 0x935664u);  // 002E9CCB push 0x935664
    Push(c, c.edx);  // 002E9CD0 push edx
    CallAt(c, 0x002E84D0, 0x002E9CD6);  // 002E9CD1 call 0x002E84D0
    c.edi = R32(c.ebp + 0x8u);  // 002E9CD6 mov edi, [ebp+0x08]
    c.esi = c.esp + 0x68u;  // 002E9CD9 lea esi, [esp+0x68]
    c.ecx = 0x10u;  // 002E9CDD mov ecx, 0x10
    c.esp = c.esp + 0x18u;  // 002E9CE2 add esp, 0x18
    x86_rep_movs(c, kernel::g_base, 4);  // 002E9CE5 rep movsd
    c.edi = Pop(c);  // 002E9CE7 pop edi
    c.esi = Pop(c);  // 002E9CE8 pop esi
    c.esp = c.ebp;  // 002E9CE9 mov esp, ebp
    c.ebp = Pop(c);  // 002E9CEB pop ebp
    return Ret(c);  // 002E9CEC ret
loc_002E9CED:
    c.edx = R32(c.ebp + 0x20u);  // 002E9CED mov edx, [ebp+0x20]
    c.edi = c.esp + 0x80u;  // 002E9CF0 lea edi, [esp+0x80]
    W32(c.esp + 0xC4u, 0x0u);  // 002E9CF7 mov dword ptr [esp+0xC4], 0x00
    x86_rep_movs(c, kernel::g_base, 4);  // 002E9D02 rep movsd
    c.ecx = R32(c.ebp + 0x18u);  // 002E9D04 mov ecx, [ebp+0x18]
    W32(c.esp + 0xC8u, c.eax);  // 002E9D07 mov [esp+0xC8], eax
    c.eax = c.ecx;  // 002E9D0E mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002E9D10 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    W32(c.esp + 0xC0u, c.ecx);  // 002E9D1A mov [esp+0xC0], ecx
    W32(c.esp + 0xCCu, c.edx);  // 002E9D21 mov [esp+0xCC], edx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002E9D58;  // 002E9D28 jnl 0x002E9D58
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002E9D2A mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002E9D31 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002E9D58;  // 002E9D36 jnz 0x002E9D58
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 002E9D38 mov ecx, [eax*8+0x97A968]
    if (c.ecx == 0) goto loc_002E9D58;  // 002E9D41 jz 0x002E9D58
    c.eax = c.ebp + 0x18u;  // 002E9D43 lea eax, [ebp+0x18]
    CallAt(c, 0x00013860, 0x002E9D4B);  // 002E9D46 call 0x00013860
    c.eax = R32(c.eax + 0x1A0u);  // 002E9D4B mov eax, [eax+0x1A0]
    W32(c.esp + 0xC4u, c.eax);  // 002E9D51 mov [esp+0xC4], eax
loc_002E9D58:
    c.ecx = R32(c.ebp + 0xCu);  // 002E9D58 mov ecx, [ebp+0x0C]
    c.xmm[1] = M128(c.ecx);  // 002E9D5B movaps xmm1, [ecx]
    c.eax = R32(c.ebp + 0x10u);  // 002E9D5E mov eax, [ebp+0x10]
    c.xmm[0] = M128(c.eax);  // 002E9D61 movaps xmm0, [eax]
    SubPs(c.xmm[0], c.xmm[1]);  // 002E9D64 subps xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB24u));  // 002E9D67 movss xmm1, dword ptr [0x0083EB24]
    c.xmm[2] = M128(0x82E0B0u);  // 002E9D6F movaps xmm2, [0x0082E0B0]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002E9D76 shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 002E9D7A mulps xmm0, xmm1
    M128(c.esp + 0x50u) = c.xmm[0];  // 002E9D7D movaps [esp+0x50], xmm0
    c.edx = R32(c.esp + 0x50u);  // 002E9D82 mov edx, [esp+0x50]
    W32(c.esp + 0x40u, c.edx);  // 002E9D86 mov [esp+0x40], edx
    c.edx = R32(c.esp + 0x54u);  // 002E9D8A mov edx, [esp+0x54]
    W32(c.esp + 0x44u, c.edx);  // 002E9D8E mov [esp+0x44], edx
    c.edx = R32(c.esp + 0x58u);  // 002E9D92 mov edx, [esp+0x58]
    W32(c.esp + 0x48u, c.edx);  // 002E9D96 mov [esp+0x48], edx
    c.edx = R32(c.esp + 0x5Cu);  // 002E9D9A mov edx, [esp+0x5C]
    c.esi = R32(c.ebp + 0x14u);  // 002E9D9E mov esi, [ebp+0x14]
    W32(c.esp + 0x4Cu, c.edx);  // 002E9DA1 mov [esp+0x4C], edx
    c.edx = R32(c.ecx);  // 002E9DA5 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 002E9DA7 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 002E9DAB mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 002E9DAE mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E9DB2 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002E9DB5 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 002E9DB8 mov [esp+0x2C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002E9DBC mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 002E9DBF mov [esp+0x14], ecx
    W32(c.esp + 0x28u, c.edx);  // 002E9DC3 mov [esp+0x28], edx
    c.edx = R32(c.eax);  // 002E9DC7 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 002E9DC9 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x8u);  // 002E9DCD mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002E9DD0 mov eax, [eax+0x0C]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = a ^ b; } }  // 002E9DD3 xorps xmm2, xmm0
    W32(c.esp + 0x18u, c.edx);  // 002E9DD6 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 002E9DDA mov [esp+0x1C], eax
    M128(c.esp + 0x30u) = c.xmm[2];  // 002E9DDE movaps [esp+0x30], xmm2
    c.xmm[2] = M128(0x82E640u);  // 002E9DE3 movaps xmm2, [0x0082E640]
    AddPs(c.xmm[0], c.xmm[2]);  // 002E9DEA addps xmm0, xmm2
    c.xmm[2] = M128(c.esp + 0x20u);  // 002E9DED movaps xmm2, [esp+0x20]
    M128(c.esp + 0x50u) = c.xmm[0];  // 002E9DF2 movaps [esp+0x50], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 002E9DF7 movaps xmm0, [esp+0x10]
    c.ecx = c.ebx;  // 002E9DFC mov ecx, ebx
    c.edx = R32(c.ecx);  // 002E9DFE mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002E9E00 mov eax, [ecx+0x04]
    W32(c.esp + 0x10u, c.edx);  // 002E9E03 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E9E07 mov edx, [ecx+0x08]
    W32(c.esp + 0x14u, c.eax);  // 002E9E0A mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0xCu);  // 002E9E0E mov eax, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002E9E11 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 002E9E15 mov [esp+0x1C], eax
    c.ecx = c.esi;  // 002E9E19 mov ecx, esi
    c.edx = R32(c.ecx);  // 002E9E1B mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002E9E1D mov eax, [ecx+0x04]
    AddPs(c.xmm[0], c.xmm[2]);  // 002E9E20 addps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 002E9E23 mulps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 002E9E26 movaps xmm1, [esp+0x10]
    W32(c.esp + 0x10u, c.edx);  // 002E9E2B mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E9E2F mov edx, [ecx+0x08]
    W32(c.esp + 0x14u, c.eax);  // 002E9E32 mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0xCu);  // 002E9E36 mov eax, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002E9E39 mov [esp+0x18], edx
    c.ecx = c.esp + 0x70u;  // 002E9E3D lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 002E9E41 push ecx
    W32(c.esp + 0x20u, c.eax);  // 002E9E42 mov [esp+0x20], eax
    c.eax = R32(c.esp + 0xA4u);  // 002E9E46 mov eax, [esp+0xA4]
    c.edx = c.esp + 0x64u;  // 002E9E4D lea edx, [esp+0x64]
    Push(c, c.edx);  // 002E9E51 push edx
    Push(c, c.eax);  // 002E9E52 push eax
    AddPs(c.xmm[1], c.xmm[0]);  // 002E9E53 addps xmm1, xmm0
    Push(c, 0x0u);  // 002E9E56 push 0x00
    M128(c.esp + 0x70u) = c.xmm[1];  // 002E9E58 movaps [esp+0x70], xmm1
    c.xmm[1] = M128(c.esp + 0x20u);  // 002E9E5D movaps xmm1, [esp+0x20]
    c.ecx = c.esp + 0x40u;  // 002E9E62 lea ecx, [esp+0x40]
    Push(c, 0x935664u);  // 002E9E66 push 0x935664
    AddPs(c.xmm[1], c.xmm[0]);  // 002E9E6B addps xmm1, xmm0
    Push(c, c.ecx);  // 002E9E6E push ecx
    M128(c.esp + 0x88u) = c.xmm[1];  // 002E9E6F movaps [esp+0x88], xmm1
    CallAt(c, 0x002E88D0, 0x002E9E7C);  // 002E9E77 call 0x002E88D0
    LoadSS(c, 0, R32(c.esp + 0xB8u));  // 002E9E7C movss xmm0, dword ptr [esp+0xB8]
    c.esp = c.esp + 0x18u;  // 002E9E85 add esp, 0x18
    LoadSS(c, 1, R32(c.esp + 0xF0u));  // 002E9E88 movss xmm1, dword ptr [esp+0xF0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002E9E94 jbe 0x002E9ED5
        c.edx = R32(c.ebx);  // 002E9E96 mov edx, [ebx]
        c.xmm[2] = M128(c.ebx);  // 002E9E98 movaps xmm2, [ebx]
        c.xmm[1] = M128(c.esi);  // 002E9E9B movaps xmm1, [esi]
        c.eax = R32(c.ebx + 0x4u);  // 002E9E9E mov eax, [ebx+0x04]
        c.ecx = R32(c.ebx + 0x8u);  // 002E9EA1 mov ecx, [ebx+0x08]
        W32(c.esp + 0x10u, c.edx);  // 002E9EA4 mov [esp+0x10], edx
        c.edx = R32(c.ebx + 0xCu);  // 002E9EA8 mov edx, [ebx+0x0C]
        SubPs(c.xmm[1], c.xmm[2]);  // 002E9EAB subps xmm1, xmm2
        c.xmm[0].u[0] = c.xmm[0].u[0];  // 002E9EAE movss xmm0, xmm0
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002E9EB2 shufps xmm0, xmm0, 0x00
        MulPs(c.xmm[0], c.xmm[1]);  // 002E9EB6 mulps xmm0, xmm1
        W32(c.esp + 0x14u, c.eax);  // 002E9EB9 mov [esp+0x14], eax
        W32(c.esp + 0x18u, c.ecx);  // 002E9EBD mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 002E9EC1 mov [esp+0x1C], edx
        c.xmm[1] = M128(c.esp + 0x10u);  // 002E9EC5 movaps xmm1, [esp+0x10]
        AddPs(c.xmm[1], c.xmm[0]);  // 002E9ECA addps xmm1, xmm0
        M128(c.esp + 0x80u) = c.xmm[1];  // 002E9ECD movaps [esp+0x80], xmm1
    }
    c.edi = R32(c.ebp + 0x8u);  // 002E9ED5 mov edi, [ebp+0x08]
    c.esi = c.esp + 0x80u;  // 002E9ED8 lea esi, [esp+0x80]
    c.ecx = 0x10u;  // 002E9EDF mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 002E9EE4 rep movsd
    c.edi = Pop(c);  // 002E9EE6 pop edi
    c.esi = Pop(c);  // 002E9EE7 pop esi
    c.esp = c.ebp;  // 002E9EE8 mov esp, ebp
    c.ebp = Pop(c);  // 002E9EEA pop ebp
    return Ret(c);  // 002E9EEB ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002B8390) { decomp::exact::SV_GetConfigstring(ctx); }
DECOMP_FUNC(002551C0) { decomp::exact::SV_LinkEntityThunk(ctx); }
DECOMP_FUNC(002A5EE0) { decomp::exact::FXCmd_Type8(ctx); }
DECOMP_FUNC(002A5FD0) { decomp::exact::FXCmd_Type7AtTransform(ctx); }
DECOMP_FUNC(002A60E0) { decomp::exact::FXCmd_Type6AtTransform(ctx); }
DECOMP_FUNC(002A61F0) { decomp::exact::FXCmd_Type5AtTransform(ctx); }
DECOMP_FUNC(002A62D0) { decomp::exact::FXCmd_PlayWeaponSound(ctx); }
DECOMP_FUNC(002A63D0) { decomp::exact::FXCmd_PlayWeaponSoundLoop(ctx); }
DECOMP_FUNC(002A64E0) { decomp::exact::FXCmd_PlayWeaponSoundAtBone(ctx); }
DECOMP_FUNC(002A6600) { decomp::exact::FXCmd_PlayWeaponSoundAtBoneEx(ctx); }
DECOMP_FUNC(002A6740) { decomp::exact::FXCmd_PlaySoundAliasAtPoint(ctx); }
DECOMP_FUNC(002A6880) { decomp::exact::FXCmd_PlaySoundAliasMode7(ctx); }
DECOMP_FUNC(002A6990) { decomp::exact::FXCmd_PlaySoundAlias(ctx); }
DECOMP_FUNC(002A6AB0) { decomp::exact::FXCmd_Type2AtTransform(ctx); }
DECOMP_FUNC(002A6B70) { decomp::exact::FXCmd_Type1AtTransform(ctx); }
DECOMP_FUNC(002A6C40) { decomp::exact::FXCmd_Type0AtTransform(ctx); }
DECOMP_FUNC(002A6D30) { decomp::exact::FXCmd_SetName(ctx); }
DECOMP_FUNC(002C4C50) { decomp::exact::SV_AddEntitiesVisibleFromPoint(ctx); }
DECOMP_FUNC(002C4E50) { decomp::exact::SV_UpdateInfoConfigstrings(ctx); }
DECOMP_FUNC(002C4ED0) { decomp::exact::SV_AllocServerStatic(ctx); }
DECOMP_FUNC(002C4F50) { decomp::exact::SV_RestartGameProgs(ctx); }
DECOMP_FUNC(002C4FE0) { decomp::exact::SV_ExecuteClientMessage(ctx); }
DECOMP_FUNC(002C51A0) { decomp::exact::SetSkill(ctx); }
DECOMP_FUNC(002C72E0) { decomp::exact::SV_AreaEntities_r(ctx); }
DECOMP_FUNC(002E4750) { decomp::exact::SV_SendClientMessages(ctx); }
DECOMP_FUNC(002E6D80) { decomp::exact::SV_EndGameFrame(ctx); }
DECOMP_FUNC(002E78B0) { decomp::exact::SV_BoxSightClipToEntity(ctx); }
DECOMP_FUNC(002E80B0) { decomp::exact::SV_ClipMoveToEntity(ctx); }
DECOMP_FUNC(002E8270) { decomp::exact::SV_ClipToEntity(ctx); }
DECOMP_FUNC(002E8350) { decomp::exact::SV_SectorSightTrace_r(ctx); }
DECOMP_FUNC(002E8650) { decomp::exact::SV_SectorBoxSightTrace_r(ctx); }
DECOMP_FUNC(002E88D0) { decomp::exact::SV_ClipMoveToEntities_r(ctx); }
DECOMP_FUNC(002E9170) { decomp::exact::SV_SightTraceSector(ctx); }
DECOMP_FUNC(002E9190) { decomp::exact::SV_PointTraceToEntities(ctx); }
DECOMP_FUNC(002E91B0) { decomp::exact::SV_BoxSightTraceSector(ctx); }
DECOMP_FUNC(002E91D0) { decomp::exact::SV_ClipMoveToEntities(ctx); }
DECOMP_FUNC(002E95B0) { decomp::exact::SV_CapsuleTrace(ctx); }
DECOMP_FUNC(002E9AF0) { decomp::exact::SV_Trace(ctx); }
