// game / actor, agent 2 round 54: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/fpu.h"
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

// Path_TraceAhead (0020C040): (a path, a start, an end, the actor) can the actor walk straight there: capsule traces step by step, up 18 and down 72 at each, slopes steeper than 0.7 and entities in the way ending it; true when it reaches the end
void Path_TraceAhead(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0020C040 push ebp
    c.ebp = c.esp;  // 0020C041 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0020C043 and esp, 0xFFFFFFF0
    c.eax = 0x18C4u;  // 0020C046 mov eax, 0x18C4
    CallAt(c, 0x001F0FB0, 0x0020C050);  // 0020C04B call 0x001F0FB0
    LoadSS(c, 0, R32(0x83EF14u));  // 0020C050 movss xmm0, dword ptr [0x0083EF14]
    c.eax = R32(0x95F704u);  // 0020C058 mov eax, [0x0095F704]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0020C05D movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0020C063 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EB00u));  // 0020C069 movss xmm0, dword ptr [0x0083EB00]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0020C071 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EF10u));  // 0020C077 movss xmm0, dword ptr [0x0083EF10]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0020C07F movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0020C085 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83ECDCu));  // 0020C08B movss xmm0, dword ptr [0x0083ECDC]
    Push(c, c.ebx);  // 0020C093 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0020C094 mov ebx, [ebp+0x08]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0020C097 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.ebx));  // 0020C09D movss xmm0, dword ptr [ebx]
    Push(c, c.esi);  // 0020C0A1 push esi
    c.esi = c.ecx;  // 0020C0A2 mov esi, ecx
    c.ecx = R32(0x95BF0Cu);  // 0020C0A4 mov ecx, [0x0095BF0C]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0020C0AA movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 0020C0B0 movss xmm0, dword ptr [ebx+0x04]
    Push(c, c.edi);  // 0020C0B5 push edi
    c.edi = 0u;  // 0020C0B6 xor edi, edi
    ua = c.ecx; ub = c.edi;
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0020C0BA movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0020C0C0 movss xmm0, dword ptr [esi+0x08]
    W32(c.esp + 0x1Cu, c.eax);  // 0020C0C5 mov [esp+0x1C], eax
    W32(c.esp + 0xA0u, c.edi);  // 0020C0C9 mov [esp+0xA0], edi
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0020C0D0 movss [esp+0x68], xmm0
    if (ua != ub) goto loc_0020C107;  // 0020C0D6 jnz 0x0020C107
    if (c.eax != c.edi) {  // 0020C0DA jz 0x0020C0E6
        Push(c, c.eax);  // 0020C0DC push eax
        CallAt(c, 0x002AE8F0, 0x0020C0E2);  // 0020C0DD call 0x002AE8F0
        if ((c.eax & 0xFF) != 0) goto loc_0020C107;  // 0020C0E4 jnz 0x0020C107
    }
    c.ecx = R32(c.ebx);  // 0020C0E6 mov ecx, [ebx]
    c.eax = R32(c.ebp + 0x18u);  // 0020C0E8 mov eax, [ebp+0x18]
    W32(c.eax, c.ecx);  // 0020C0EB mov [eax], ecx
    c.edx = R32(c.ebx + 0x4u);  // 0020C0ED mov edx, [ebx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0020C0F0 mov [eax+0x04], edx
    c.ecx = R32(c.ebx + 0x8u);  // 0020C0F3 mov ecx, [ebx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 0020C0F6 mov [eax+0x08], ecx
    c.eax = 0x1u;  // 0020C0F9 mov eax, 0x01
    c.edi = Pop(c);  // 0020C0FE pop edi
    c.esi = Pop(c);  // 0020C0FF pop esi
    c.ebx = Pop(c);  // 0020C100 pop ebx
    c.esp = c.ebp;  // 0020C101 mov esp, ebp
    c.ebp = Pop(c);  // 0020C103 pop ebp
    return Ret(c, 0x14);  // 0020C104 ret 0x14
loc_0020C107:
    c.ecx = R32(c.ebp + 0xCu);  // 0020C107 mov ecx, [ebp+0x0C]
    c.eax = c.ecx;  // 0020C10A mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0020C10C and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0020C1A8;  // 0020C116 jnl 0x0020C1A8
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 0020C11C mov ebx, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 0020C123 mov edx, ecx
    c.edx = c.edx >> 12u;  // 0020C125 shr edx, 0x0C
    if (c.edx != c.ebx) goto loc_0020C1A8;  // 0020C12A jnz 0x0020C1A8
    if (R32(c.eax * 8 + 0x97A968u) == c.edi) goto loc_0020C1A8;  // 0020C133 jz 0x0020C1A8
    LoadSS(c, 0, R32(c.esi));  // 0020C135 movss xmm0, dword ptr [esi]
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 0020C139 movss xmm1, dword ptr [esi+0x08]
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 0020C13E movss xmm2, dword ptr [esi+0x04]
    Push(c, 0x1u);  // 0020C143 push 0x01
    Push(c, 0xFFFFFFFFu);  // 0020C145 push 0xFFFFFFFF
    Push(c, c.ecx);  // 0020C147 push ecx
    c.eax = c.esp + 0x4Cu;  // 0020C148 lea eax, [esp+0x4C]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0020C14C movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0020C152 movss [esp+0x44], xmm1
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0020C158 movss [esp+0x40], xmm2
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0020C15E movss [esp+0x3C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020C164 movaps xmm0, [esp+0x3C]
    Push(c, c.eax);  // 0020C169 push eax
    c.ecx = c.esp + 0x40u;  // 0020C16A lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0020C16E push ecx
    c.edi = c.esp + 0x74u;  // 0020C16F lea edi, [esp+0x74]
    c.ebx = c.esp + 0x64u;  // 0020C173 lea ebx, [esp+0x64]
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020C177 movaps [esp+0x44], xmm0
    CallAt(c, 0x002E75D0, 0x0020C181);  // 0020C17C call 0x002E75D0
    c.esp = c.esp + 0x14u;  // 0020C181 add esp, 0x14
    if (c.eax != 0) {  // 0020C186 jz 0x0020C1A6
        c.edx = R32(c.esi);  // 0020C188 mov edx, [esi]
        c.eax = R32(c.ebp + 0x18u);  // 0020C18A mov eax, [ebp+0x18]
        W32(c.eax, c.edx);  // 0020C18D mov [eax], edx
        c.ecx = R32(c.esi + 0x4u);  // 0020C18F mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0020C192 mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0020C195 mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 0020C198 mov [eax+0x08], edx
        c.eax = 0u;  // 0020C19B xor eax, eax
        c.edi = Pop(c);  // 0020C19D pop edi
        c.esi = Pop(c);  // 0020C19E pop esi
        c.ebx = Pop(c);  // 0020C19F pop ebx
        c.esp = c.ebp;  // 0020C1A0 mov esp, ebp
        c.ebp = Pop(c);  // 0020C1A2 pop ebp
        return Ret(c, 0x14);  // 0020C1A3 ret 0x14
    }
    c.edi = 0u;  // 0020C1A6 xor edi, edi
loc_0020C1A8:
    LoadSS(c, 0, R32(c.esi));  // 0020C1A8 movss xmm0, dword ptr [esi]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0020C1AC movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0020C1B2 movss xmm0, dword ptr [esi+0x04]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0020C1B7 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0020C1BD movss xmm0, dword ptr [esi+0x08]
loc_0020C1C2:
    c.esi = R32(c.esp + 0x1Cu);  // 0020C1C2 mov esi, [esp+0x1C]
    W32(c.esp + 0x18C4u, c.edi);  // 0020C1C6 mov [esp+0x18C4], edi
    W32(c.esp + 0x8B4u, c.edi);  // 0020C1CD mov [esp+0x8B4], edi
    c.edi = R32(c.ebp + 0x14u);  // 0020C1D4 mov edi, [ebp+0x14]
    Push(c, c.edi);  // 0020C1D7 push edi
    c.eax = c.esp + 0x8C4u;  // 0020C1D8 lea eax, [esp+0x8C4]
    W32(c.esp + 0x18C4u, c.eax);  // 0020C1DF mov [esp+0x18C4], eax
    c.edx = c.esp + 0xB4u;  // 0020C1E6 lea edx, [esp+0xB4]
    Push(c, c.edx);  // 0020C1ED push edx
    c.ecx = c.esp + 0xB8u;  // 0020C1EE lea ecx, [esp+0xB8]
    W32(c.esp + 0x8B8u, c.ecx);  // 0020C1F5 mov [esp+0x8B8], ecx
    c.eax = c.esp + 0x8C8u;  // 0020C1FC lea eax, [esp+0x8C8]
    Push(c, c.eax);  // 0020C203 push eax
    c.ecx = c.esp + 0x6Cu;  // 0020C204 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0020C208 push ecx
    c.edx = c.esp + 0x30u;  // 0020C209 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0020C20D push edx
    c.ecx = c.esp + 0x64u;  // 0020C20E lea ecx, [esp+0x64]
    c.eax = c.esp + 0x54u;  // 0020C212 lea eax, [esp+0x54]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0020C216 movss [esp+0x3C], xmm0
    CallAt(c, 0x00204100, 0x0020C221);  // 0020C21C call 0x00204100
    c.esp = c.esp + 0x14u;  // 0020C221 add esp, 0x14
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x1Bu, uint8_t((c.eax & 0xFF)));  // 0020C226 mov byte ptr [esp+0x1B], al
    if (ua != 0) {  // 0020C22A jz 0x0020C267
        c.ebx = R32(c.ebp + 0x10u);  // 0020C22C mov ebx, [ebp+0x10]
        Push(c, c.edi);  // 0020C22F push edi
        Push(c, c.ebx);  // 0020C230 push ebx
        c.eax = c.esp + 0x68u;  // 0020C231 lea eax, [esp+0x68]
        Push(c, c.eax);  // 0020C235 push eax
        c.ecx = c.esp + 0x5Cu;  // 0020C236 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0020C23A push ecx
        c.edx = c.esp + 0x50u;  // 0020C23B lea edx, [esp+0x50]
        Push(c, c.edx);  // 0020C23F push edx
        c.eax = c.esp + 0x34u;  // 0020C240 lea eax, [esp+0x34]
        Push(c, c.eax);  // 0020C244 push eax
        c.ecx = c.esp + 0x88u;  // 0020C245 lea ecx, [esp+0x88]
        Push(c, c.ecx);  // 0020C24C push ecx
        c.edx = c.esp + 0xCCu;  // 0020C24D lea edx, [esp+0xCC]
        Push(c, c.edx);  // 0020C254 push edx
        c.eax = c.esp + 0x8E0u;  // 0020C255 lea eax, [esp+0x8E0]
        Push(c, c.eax);  // 0020C25C push eax
        CallAt(c, 0x002E95B0, 0x0020C262);  // 0020C25D call 0x002E95B0
        c.esp = c.esp + 0x24u;  // 0020C262 add esp, 0x24
        goto loc_0020C29C;  // 0020C265 jmp 0x0020C29C
    }
    c.ecx = R32(c.ebp + 0x10u);  // 0020C267 mov ecx, [ebp+0x10]
    Push(c, 0x0u);  // 0020C26A push 0x00
    Push(c, 0x0u);  // 0020C26C push 0x00
    Push(c, 0x0u);  // 0020C26E push 0x00
    Push(c, 0x0u);  // 0020C270 push 0x00
    Push(c, 0x1u);  // 0020C272 push 0x01
    Push(c, c.edi);  // 0020C274 push edi
    Push(c, c.ecx);  // 0020C275 push ecx
    c.edx = c.esp + 0x7Cu;  // 0020C276 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 0020C27A push edx
    c.eax = c.esp + 0x70u;  // 0020C27B lea eax, [esp+0x70]
    Push(c, c.eax);  // 0020C27F push eax
    c.ecx = c.esp + 0x64u;  // 0020C280 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0020C284 push ecx
    c.edx = c.esp + 0x98u;  // 0020C285 lea edx, [esp+0x98]
    Push(c, c.edx);  // 0020C28C push edx
    c.ebx = c.esp + 0x4Cu;  // 0020C28D lea ebx, [esp+0x4C]
    CallAt(c, 0x002E9AF0, 0x0020C296);  // 0020C291 call 0x002E9AF0
    c.ebx = R32(c.ebp + 0x10u);  // 0020C296 mov ebx, [ebp+0x10]
    c.esp = c.esp + 0x2Cu;  // 0020C299 add esp, 0x2C
loc_0020C29C:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xACu)));  // 0020C29C mov al, byte ptr [esp+0xAC]
    if ((c.eax & 0xFF) == 0) {  // 0020C2A5 jnz 0x0020C2C1
        LoadSS(c, 0, R32(c.esp + 0x90u));  // 0020C2A7 movss xmm0, dword ptr [esp+0x90]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 0020C2B7 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020C528;  // 0020C2BB jnp 0x0020C528
    }
    c.edx = R32(c.esp + 0xA0u);  // 0020C2C1 mov edx, [esp+0xA0]
    c.eax = c.edx;  // 0020C2C8 mov eax, edx
    c.eax = c.eax & 0xFFFu;  // 0020C2CA and eax, 0xFFF
    c.ecx = 0u;  // 0020C2CF xor ecx, ecx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0020C2ED;  // 0020C2D6 jnl 0x0020C2ED
    c.esi = c.edx;  // 0020C2D8 mov esi, edx
    c.esi = c.esi >> 12u;  // 0020C2DA shr esi, 0x0C
    if (c.esi != R32(c.eax * 8 + 0x97A96Cu)) goto loc_0020C2ED;  // 0020C2E4 jnz 0x0020C2ED
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 0020C2E6 mov ecx, [eax*8+0x97A968]
loc_0020C2ED:
    c.esi = R32(c.ecx + 0x244u);  // 0020C2ED mov esi, [ecx+0x244]
    ua = c.esi;
    LoadSS(c, 2, R32(c.esp + 0x74u));  // 0020C2F5 movss xmm2, dword ptr [esp+0x74]
    LoadSS(c, 3, R32(c.esp + 0x70u));  // 0020C2FB movss xmm3, dword ptr [esp+0x70]
    if (ua == 0) goto loc_0020C3D5;  // 0020C301 jz 0x0020C3D5
    c.ecx = 0u;  // 0020C307 xor ecx, ecx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0020C325;  // 0020C30E jnl 0x0020C325
    c.esi = c.edx;  // 0020C310 mov esi, edx
    c.esi = c.esi >> 12u;  // 0020C312 shr esi, 0x0C
    if (c.esi != R32(c.eax * 8 + 0x97A96Cu)) goto loc_0020C325;  // 0020C31C jnz 0x0020C325
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 0020C31E mov ecx, [eax*8+0x97A968]
loc_0020C325:
    c.esi = R32(c.ecx + 0x240u);  // 0020C325 mov esi, [ecx+0x240]
    if (c.esi == 0) goto loc_0020C6A5;  // 0020C32D jz 0x0020C6A5
    c.ecx = 0u;  // 0020C333 xor ecx, ecx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0020C351;  // 0020C33A jnl 0x0020C351
    c.esi = c.edx;  // 0020C33C mov esi, edx
    c.esi = c.esi >> 12u;  // 0020C33E shr esi, 0x0C
    if (c.esi != R32(c.eax * 8 + 0x97A96Cu)) goto loc_0020C351;  // 0020C348 jnz 0x0020C351
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 0020C34A mov ecx, [eax*8+0x97A968]
loc_0020C351:
    c.ecx = R32(c.ecx + 0x240u);  // 0020C351 mov ecx, [ecx+0x240]
    if (R32(c.ecx + 0x278u) == 0x1u) goto loc_0020C3CA;  // 0020C35E jz 0x0020C3CA
    c.ecx = 0u;  // 0020C360 xor ecx, ecx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0020C37E;  // 0020C367 jnl 0x0020C37E
    c.esi = c.edx;  // 0020C369 mov esi, edx
    c.esi = c.esi >> 12u;  // 0020C36B shr esi, 0x0C
    if (c.esi != R32(c.eax * 8 + 0x97A96Cu)) goto loc_0020C37E;  // 0020C375 jnz 0x0020C37E
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 0020C377 mov ecx, [eax*8+0x97A968]
loc_0020C37E:
    c.ecx = R32(c.ecx + 0x240u);  // 0020C37E mov ecx, [ecx+0x240]
    c.esi = R32(c.ecx + 0x7C8u);  // 0020C384 mov esi, [ecx+0x7C8]
    if (c.esi == 0) goto loc_0020C6A5;  // 0020C38C jz 0x0020C6A5
    c.ecx = 0u;  // 0020C392 xor ecx, ecx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0020C3B0;  // 0020C399 jnl 0x0020C3B0
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 0020C39B mov esi, [eax*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 0020C3A2 shr edx, 0x0C
    if (c.edx != c.esi) goto loc_0020C3B0;  // 0020C3A7 jnz 0x0020C3B0
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 0020C3A9 mov ecx, [eax*8+0x97A968]
loc_0020C3B0:
    c.edx = R32(c.ecx + 0x240u);  // 0020C3B0 mov edx, [ecx+0x240]
    c.eax = R32(c.edx + 0x7C8u);  // 0020C3B6 mov eax, [edx+0x7C8]
    c.ecx = R32(c.eax);  // 0020C3BC mov ecx, [eax]
    if (R32(c.ecx + 0x224u) != c.ebx) goto loc_0020C6A5;  // 0020C3C4 jnz 0x0020C6A5
loc_0020C3CA:
    c.edi = c.edi & 0xFFFFBFFFu;  // 0020C3CA and edi, 0xFFFFBFFF
    W32(c.ebp + 0x14u, c.edi);  // 0020C3D0 mov [ebp+0x14], edi
    goto loc_0020C40C;  // 0020C3D3 jmp 0x0020C40C
loc_0020C3D5:
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0020C3D5 movss xmm1, dword ptr [esp+0x24]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0020C3DB movss xmm0, dword ptr [esp+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0020C3E1 subss xmm1, xmm2
    c.xmm[4] = c.xmm[1];  // 0020C3E5 movaps xmm4, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0020C3E8 subss xmm0, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0020C3EC mulss xmm4, xmm1
    c.xmm[1] = c.xmm[0];  // 0020C3F0 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0020C3F3 mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83F1D0u));  // 0020C3F7 movss xmm0, dword ptr [0x0083F1D0]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0020C3FF addss xmm4, xmm1
    if (c.xmm[0].f[0] > c.xmm[4].f[0]) goto loc_0020C6A5;  // 0020C406 jnbe 0x0020C6A5
loc_0020C40C:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Bu)));  // 0020C40C mov al, byte ptr [esp+0x1B]
    ua = (c.eax & 0xFF);
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0020C412 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECDCu);  // 0020C418 subss xmm0, [0x0083ECDC]
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 0020C420 movss [esp+0x20], xmm3
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0020C426 movss [esp+0x24], xmm2
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 0020C42C movss [esp+0x30], xmm3
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 0020C432 movss [esp+0x34], xmm2
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0020C438 movss [esp+0x38], xmm0
    if (ua == 0) goto loc_0020C4AB;  // 0020C43E jz 0x0020C4AB
    c.esi = R32(c.esp + 0x1Cu);  // 0020C440 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 0020C444 push edi
    c.edx = c.esp + 0xB4u;  // 0020C445 lea edx, [esp+0xB4]
    Push(c, c.edx);  // 0020C44C push edx
    c.eax = c.esp + 0x8C8u;  // 0020C44D lea eax, [esp+0x8C8]
    Push(c, c.eax);  // 0020C454 push eax
    c.ecx = c.esp + 0x3Cu;  // 0020C455 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0020C459 push ecx
    c.edx = c.esp + 0x30u;  // 0020C45A lea edx, [esp+0x30]
    Push(c, c.edx);  // 0020C45E push edx
    c.ecx = c.esp + 0x64u;  // 0020C45F lea ecx, [esp+0x64]
    c.eax = c.esp + 0x54u;  // 0020C463 lea eax, [esp+0x54]
    CallAt(c, 0x00204100, 0x0020C46C);  // 0020C467 call 0x00204100
    c.esp = c.esp + 0x14u;  // 0020C46C add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_0020C4AB;  // 0020C471 jz 0x0020C4AB
    Push(c, c.edi);  // 0020C473 push edi
    Push(c, c.ebx);  // 0020C474 push ebx
    c.eax = c.esp + 0x38u;  // 0020C475 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0020C479 push eax
    c.ecx = c.esp + 0x5Cu;  // 0020C47A lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0020C47E push ecx
    c.edx = c.esp + 0x50u;  // 0020C47F lea edx, [esp+0x50]
    Push(c, c.edx);  // 0020C483 push edx
    c.eax = c.esp + 0x34u;  // 0020C484 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0020C488 push eax
    c.ecx = c.esp + 0x88u;  // 0020C489 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 0020C490 push ecx
    c.edx = c.esp + 0xCCu;  // 0020C491 lea edx, [esp+0xCC]
    Push(c, c.edx);  // 0020C498 push edx
    c.eax = c.esp + 0x8E0u;  // 0020C499 lea eax, [esp+0x8E0]
    Push(c, c.eax);  // 0020C4A0 push eax
    CallAt(c, 0x002E95B0, 0x0020C4A6);  // 0020C4A1 call 0x002E95B0
    c.esp = c.esp + 0x24u;  // 0020C4A6 add esp, 0x24
    goto loc_0020C4DA;  // 0020C4A9 jmp 0x0020C4DA
loc_0020C4AB:
    Push(c, 0x0u);  // 0020C4AB push 0x00
    Push(c, 0x0u);  // 0020C4AD push 0x00
    Push(c, 0x0u);  // 0020C4AF push 0x00
    Push(c, 0x0u);  // 0020C4B1 push 0x00
    Push(c, 0x1u);  // 0020C4B3 push 0x01
    Push(c, c.edi);  // 0020C4B5 push edi
    Push(c, c.ebx);  // 0020C4B6 push ebx
    c.ecx = c.esp + 0x4Cu;  // 0020C4B7 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0020C4BB push ecx
    c.edx = c.esp + 0x70u;  // 0020C4BC lea edx, [esp+0x70]
    Push(c, c.edx);  // 0020C4C0 push edx
    c.eax = c.esp + 0x64u;  // 0020C4C1 lea eax, [esp+0x64]
    Push(c, c.eax);  // 0020C4C5 push eax
    c.ecx = c.esp + 0x98u;  // 0020C4C6 lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 0020C4CD push ecx
    c.ebx = c.esp + 0x4Cu;  // 0020C4CE lea ebx, [esp+0x4C]
    CallAt(c, 0x002E9AF0, 0x0020C4D7);  // 0020C4D2 call 0x002E9AF0
    c.esp = c.esp + 0x2Cu;  // 0020C4D7 add esp, 0x2C
loc_0020C4DA:
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 0020C4DA movss xmm0, dword ptr [esp+0x78]
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x28u))) goto loc_0020C513;  // 0020C4E5 jb 0x0020C513
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 0020C4E7 movss xmm1, dword ptr [esp+0x90]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x83EB20u)));  // 0020C4F7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020C513;  // 0020C4FB jnp 0x0020C513
    LoadSS(c, 1, R32(0x83ED28u));  // 0020C4FD movss xmm1, dword ptr [0x0083ED28]
    if (c.xmm[1].f[0] > F(c.esp + 0x88u)) goto loc_0020C697;  // 0020C50D jnbe 0x0020C697
loc_0020C513:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB00u));  // 0020C513 addss xmm0, [0x0083EB00]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0020C51B movss [esp+0x68], xmm0
    c.edi = 0u;  // 0020C521 xor edi, edi
    goto loc_0020C1C2;  // 0020C523 jmp 0x0020C1C2
loc_0020C528:
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0020C528 movss xmm0, dword ptr [esp+0x70]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Bu)));  // 0020C52E mov al, byte ptr [esp+0x1B]
    ua = (c.eax & 0xFF);
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 0020C534 movss xmm1, dword ptr [esp+0x74]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0020C53A movss [esp+0x20], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0020C540 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0020C546 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECDCu);  // 0020C54C subss xmm0, [0x0083ECDC]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0020C554 movss [esp+0x24], xmm1
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0020C55A movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0020C560 movss [esp+0x38], xmm0
    if (ua == 0) goto loc_0020C5D3;  // 0020C566 jz 0x0020C5D3
    c.esi = R32(c.esp + 0x1Cu);  // 0020C568 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 0020C56C push edi
    c.edx = c.esp + 0xB4u;  // 0020C56D lea edx, [esp+0xB4]
    Push(c, c.edx);  // 0020C574 push edx
    c.eax = c.esp + 0x8C8u;  // 0020C575 lea eax, [esp+0x8C8]
    Push(c, c.eax);  // 0020C57C push eax
    c.ecx = c.esp + 0x3Cu;  // 0020C57D lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0020C581 push ecx
    c.edx = c.esp + 0x30u;  // 0020C582 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0020C586 push edx
    c.ecx = c.esp + 0x64u;  // 0020C587 lea ecx, [esp+0x64]
    c.eax = c.esp + 0x54u;  // 0020C58B lea eax, [esp+0x54]
    CallAt(c, 0x00204100, 0x0020C594);  // 0020C58F call 0x00204100
    c.esp = c.esp + 0x14u;  // 0020C594 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_0020C5D3;  // 0020C599 jz 0x0020C5D3
    Push(c, c.edi);  // 0020C59B push edi
    Push(c, c.ebx);  // 0020C59C push ebx
    c.eax = c.esp + 0x38u;  // 0020C59D lea eax, [esp+0x38]
    Push(c, c.eax);  // 0020C5A1 push eax
    c.ecx = c.esp + 0x5Cu;  // 0020C5A2 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0020C5A6 push ecx
    c.edx = c.esp + 0x50u;  // 0020C5A7 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0020C5AB push edx
    c.eax = c.esp + 0x34u;  // 0020C5AC lea eax, [esp+0x34]
    Push(c, c.eax);  // 0020C5B0 push eax
    c.ecx = c.esp + 0x88u;  // 0020C5B1 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 0020C5B8 push ecx
    c.edx = c.esp + 0xCCu;  // 0020C5B9 lea edx, [esp+0xCC]
    Push(c, c.edx);  // 0020C5C0 push edx
    c.eax = c.esp + 0x8E0u;  // 0020C5C1 lea eax, [esp+0x8E0]
    Push(c, c.eax);  // 0020C5C8 push eax
    CallAt(c, 0x002E95B0, 0x0020C5CE);  // 0020C5C9 call 0x002E95B0
    c.esp = c.esp + 0x24u;  // 0020C5CE add esp, 0x24
    goto loc_0020C5F9;  // 0020C5D1 jmp 0x0020C5F9
loc_0020C5D3:
    Push(c, c.edi);  // 0020C5D3 push edi
    Push(c, c.ebx);  // 0020C5D4 push ebx
    c.ecx = c.esp + 0x38u;  // 0020C5D5 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0020C5D9 push ecx
    c.edx = c.esp + 0x5Cu;  // 0020C5DA lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0020C5DE push edx
    c.eax = c.esp + 0x50u;  // 0020C5DF lea eax, [esp+0x50]
    Push(c, c.eax);  // 0020C5E3 push eax
    c.ecx = c.esp + 0x34u;  // 0020C5E4 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0020C5E8 push ecx
    c.edx = c.esp + 0x88u;  // 0020C5E9 lea edx, [esp+0x88]
    Push(c, c.edx);  // 0020C5F0 push edx
    CallAt(c, 0x002601A0, 0x0020C5F6);  // 0020C5F1 call 0x002601A0
    c.esp = c.esp + 0x1Cu;  // 0020C5F6 add esp, 0x1C
loc_0020C5F9:
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 0020C5F9 movss xmm0, dword ptr [esp+0x78]
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x28u))) goto loc_0020C62E;  // 0020C604 jb 0x0020C62E
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 0020C606 movss xmm1, dword ptr [esp+0x90]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x83EB20u)));  // 0020C616 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020C62E;  // 0020C61A jnp 0x0020C62E
    LoadSS(c, 1, R32(0x83ED28u));  // 0020C61C movss xmm1, dword ptr [0x0083ED28]
    if (c.xmm[1].f[0] > F(c.esp + 0x88u)) goto loc_0020C697;  // 0020C62C jnbe 0x0020C697
loc_0020C62E:
    c.eax = R32(c.ebp + 0x18u);  // 0020C62E mov eax, [ebp+0x18]
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 0020C631 movss xmm1, dword ptr [esp+0x70]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB00u));  // 0020C637 addss xmm0, [0x0083EB00]
    W32(c.eax, c.xmm[1].u[0]);  // 0020C63F movss [eax], xmm1
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 0020C643 movss xmm1, dword ptr [esp+0x74]
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 0020C649 movss [eax+0x04], xmm1
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0020C64E movss [eax+0x08], xmm0
    c.eax = R32(c.ebp + 0x8u);  // 0020C653 mov eax, [ebp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x8u);  // 0020C656 subss xmm0, [eax+0x08]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0020C65B movss [esp+0x1C], xmm0
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0020C661 fld [esp+0x1C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0020C665 fabs
    FstpF(c, c.esp + 0x1Cu);  // 0020C667 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0020C66B fld [esp+0x1C]
    x87_push(c, double(F(0x83ECDCu)));  // 0020C66F fld [0x0083ECDC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0020C675 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0020C677 fstp st0
    if (da > db) {  // 0020C679 jbe 0x0020C689
        SetLow8(c.eax, 0x1u);  // 0020C67B mov al, 0x01
        c.eax = (c.eax & 0xFF);  // 0020C67D movzx eax, al
        c.edi = Pop(c);  // 0020C680 pop edi
        c.esi = Pop(c);  // 0020C681 pop esi
        c.ebx = Pop(c);  // 0020C682 pop ebx
        c.esp = c.ebp;  // 0020C683 mov esp, ebp
        c.ebp = Pop(c);  // 0020C685 pop ebp
        return Ret(c, 0x14);  // 0020C686 ret 0x14
    }
    SetLow8(c.eax, 0u);  // 0020C689 xor al, al
    c.eax = (c.eax & 0xFF);  // 0020C68B movzx eax, al
    c.edi = Pop(c);  // 0020C68E pop edi
    c.esi = Pop(c);  // 0020C68F pop esi
    c.ebx = Pop(c);  // 0020C690 pop ebx
    c.esp = c.ebp;  // 0020C691 mov esp, ebp
    c.ebp = Pop(c);  // 0020C693 pop ebp
    return Ret(c, 0x14);  // 0020C694 ret 0x14
loc_0020C697:
    LoadSS(c, 2, R32(c.esp + 0x74u));  // 0020C697 movss xmm2, dword ptr [esp+0x74]
    LoadSS(c, 3, R32(c.esp + 0x70u));  // 0020C69D movss xmm3, dword ptr [esp+0x70]
    goto loc_0020C6AB;  // 0020C6A3 jmp 0x0020C6AB
loc_0020C6A5:
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 0020C6A5 movss xmm0, dword ptr [esp+0x78]
loc_0020C6AB:
    c.eax = R32(c.ebp + 0x18u);  // 0020C6AB mov eax, [ebp+0x18]
    c.edi = Pop(c);  // 0020C6AE pop edi
    c.esi = Pop(c);  // 0020C6AF pop esi
    W32(c.eax, c.xmm[3].u[0]);  // 0020C6B0 movss [eax], xmm3
    W32(c.eax + 0x4u, c.xmm[2].u[0]);  // 0020C6B4 movss [eax+0x04], xmm2
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0020C6B9 movss [eax+0x08], xmm0
    c.eax = 0u;  // 0020C6BE xor eax, eax
    c.ebx = Pop(c);  // 0020C6C0 pop ebx
    c.esp = c.ebp;  // 0020C6C1 mov esp, ebp
    c.ebp = Pop(c);  // 0020C6C3 pop ebp
    return Ret(c, 0x14);  // 0020C6C4 ret 0x14
}

// Actor_MoveOutOfTheWay (00212A20): an actor's move aside: the step from its anim or a random direction, tried with Actor_RunMovement; blocked ones ask their neighbours (Actor_AskActorsToMoveAside) and turn from the player, up to three times
void Actor_MoveOutOfTheWay(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x44u;  // 00212A20 sub esp, 0x44
    Push(c, c.ebx);  // 00212A23 push ebx
    Push(c, c.ebp);  // 00212A24 push ebp
    c.ebp = R32(c.esp + 0x50u);  // 00212A25 mov ebp, [esp+0x50]
    c.ecx = R32(c.ebp + 0x2B0u);  // 00212A29 mov ecx, [ebp+0x2B0]
    LoadSS(c, 0, R32(c.ebp + 0x2A0u));  // 00212A2F movss xmm0, dword ptr [ebp+0x2A0]
    c.edx = R32(c.ebp + 0x2B8u);  // 00212A37 mov edx, [ebp+0x2B8]
    c.eax = R32(c.ebp + 0x1390u);  // 00212A3D mov eax, [ebp+0x1390]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00212A43 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x2A4u));  // 00212A49 movss xmm0, dword ptr [ebp+0x2A4]
    W32(c.esp + 0x14u, c.ecx);  // 00212A51 mov [esp+0x14], ecx
    c.ecx = R32(c.ebp + 0x2B4u);  // 00212A55 mov ecx, [ebp+0x2B4]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00212A5B movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x2A8u));  // 00212A61 movss xmm0, dword ptr [ebp+0x2A8]
    W32(c.esp + 0x18u, c.edx);  // 00212A69 mov [esp+0x18], edx
    c.edx = R32(c.ebp);  // 00212A6D mov edx, [ebp]
    W32(c.esp + 0x20u, c.ecx);  // 00212A70 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x140u);  // 00212A74 mov ecx, [edx+0x140]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00212A7A movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x2BCu));  // 00212A80 movss xmm0, dword ptr [ebp+0x2BC]
    W32(c.ebp + 0x290u, c.ecx);  // 00212A88 mov [ebp+0x290], ecx
    c.edx = R32(c.ebp);  // 00212A8E mov edx, [ebp]
    c.ecx = R32(c.edx + 0x144u);  // 00212A91 mov ecx, [edx+0x144]
    Push(c, c.esi);  // 00212A97 push esi
    c.esi = c.ebp + 0x290u;  // 00212A98 lea esi, [ebp+0x290]
    W32(c.ebp + 0x294u, c.ecx);  // 00212A9E mov [ebp+0x294], ecx
    c.edx = R32(c.ebp);  // 00212AA4 mov edx, [ebp]
    c.ecx = R32(c.edx + 0x148u);  // 00212AA7 mov ecx, [edx+0x148]
    W32(c.ebp + 0x298u, c.ecx);  // 00212AAD mov [ebp+0x298], ecx
    LoadSS(c, 1, R32(c.ebp + 0x294u));  // 00212AB3 movss xmm1, dword ptr [ebp+0x294]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x144u);  // 00212ABB subss xmm1, [eax+0x144]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00212AC3 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esi));  // 00212AC9 movss xmm0, dword ptr [esi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x140u);  // 00212ACD subss xmm0, [eax+0x140]
    c.xmm[2] = c.xmm[1];  // 00212AD5 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00212AD8 mulss xmm2, xmm1
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00212ADC movss [esp+0x34], xmm1
    c.xmm[1] = c.xmm[0];  // 00212AE2 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00212AE5 mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00212AE9 addss xmm2, xmm1
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 00212AED movss [esp+0x54], xmm2
    x87_push(c, double(F(c.esp + 0x54u)));  // 00212AF3 fld [esp+0x54]
    Push(c, c.edi);  // 00212AF7 push edi
    W32(c.esp + 0x14u, c.eax);  // 00212AF8 mov [esp+0x14], eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00212AFC movss [esp+0x34], xmm0
    CallAt(c, 0x0033ACF4, 0x00212B07);  // 00212B02 call 0x0033ACF4
    FstpF(c, c.esp + 0x58u);  // 00212B07 fstp [esp+0x58]
    x87_push(c, double(F(c.esp + 0x58u)));  // 00212B0B fld [esp+0x58]
    FstpF(c, c.esp + 0x58u);  // 00212B0F fstp [esp+0x58]
    x87_push(c, double(F(0x83EAFCu)));  // 00212B13 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x58u)));  // 00212B19 fld [esp+0x58]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00212B1D fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00212B1F fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00212B21 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00212B25 jnp 0x00212B3A
        LoadSS(c, 0, R32(0x83EB20u));  // 00212B27 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x58u);  // 00212B2F divss xmm0, [esp+0x58]
        goto loc_00212BDD;  // 00212B35 jmp 0x00212BDD
    }
    CallAt(c, 0x001EFCC0, 0x00212B3F);  // 00212B3A call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00212B3F cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);  // 00212B43 divss xmm0, [0x0083EBC8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 00212B4B mulss xmm0, [0x0083EBA8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 00212B53 subss xmm0, [0x0083EB20]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00212B5B movss [esp+0x34], xmm0
    CallAt(c, 0x001EFCC0, 0x00212B66);  // 00212B61 call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00212B66 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);  // 00212B6A divss xmm0, [0x0083EBC8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 00212B72 mulss xmm0, [0x0083EBA8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 00212B7A subss xmm0, [0x0083EB20]
    c.xmm[1] = c.xmm[0];  // 00212B82 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00212B85 mulss xmm1, xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00212B89 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00212B8F movss xmm0, dword ptr [esp+0x34]
    c.xmm[2] = c.xmm[0];  // 00212B95 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00212B98 mulss xmm2, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00212B9C addss xmm1, xmm2
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00212BA0 movss [esp+0x10], xmm1
    x87_push(c, double(F(c.esp + 0x10u)));  // 00212BA6 fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x00212BAF);  // 00212BAA call 0x0033ACF4
    FstpF(c, c.esp + 0x2Cu);  // 00212BAF fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00212BB3 fld [esp+0x2C]
    FstpF(c, c.esp + 0x10u);  // 00212BB7 fstp [esp+0x10]
    x87_push(c, double(F(0x83EAFCu)));  // 00212BBB fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x10u)));  // 00212BC1 fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00212BC5 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00212BC7 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00212BC9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212BF8;  // 00212BCD jnp 0x00212BF8
    LoadSS(c, 0, R32(0x83EB20u));  // 00212BCF movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x10u);  // 00212BD7 divss xmm0, [esp+0x10]
loc_00212BDD:
    c.xmm[1] = c.xmm[0];  // 00212BDD movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x34u));  // 00212BE0 mulss xmm1, [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x38u));  // 00212BE6 mulss xmm0, [esp+0x38]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00212BEC movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00212BF2 movss [esp+0x38], xmm0
loc_00212BF8:
    c.edx = R32(c.ebp);  // 00212BF8 mov edx, [ebp]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 00212BFB movss xmm0, dword ptr [esp+0x58]
    c.eax = R32(c.edx + 0x22Cu);  // 00212C01 mov eax, [edx+0x22C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 00212C07 mulss xmm0, xmm0
    c.edi = c.esp + 0x48u;  // 00212C0B lea edi, [esp+0x48]
    c.ebx = c.esp + 0x2Cu;  // 00212C0F lea ebx, [esp+0x2C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00212C13 movss [esp+0x18], xmm0
    CallAt(c, 0x002D7E30, 0x00212C1E);  // 00212C19 call 0x002D7E30
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00212C1E movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00212C24 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[2] = c.xmm[1];  // 00212C2A movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00212C2D mulss xmm2, xmm1
    LoadSS(c, 1, R32(0x8DDAA0u));  // 00212C31 movss xmm1, dword ptr [0x008DDAA0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE38u));  // 00212C39 mulss xmm1, [0x0083EE38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 00212C41 mulss xmm0, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00212C45 addss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 00212C49 mulss xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00212C50 movss [esp+0x10], xmm0
    if (fa > fb) {  // 00212C56 jbe 0x00212C5E
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00212C58 movss [esp+0x10], xmm1
    }
    x87_push(c, double(F(c.esp + 0x10u)));  // 00212C5E fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x00212C67);  // 00212C62 call 0x0033ACF4
    FstpF(c, c.esp + 0x58u);  // 00212C67 fstp [esp+0x58]
    x87_push(c, double(F(c.esp + 0x58u)));  // 00212C6B fld [esp+0x58]
    FstpF(c, c.esp + 0x58u);  // 00212C6F fstp [esp+0x58]
    x87_push(c, double(F(c.esp + 0x58u)));  // 00212C73 fld [esp+0x58]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00212C77 fmul [esp+0x34]
    FstpF(c, c.ebp + 0x2C4u);  // 00212C7B fstp [ebp+0x2C4]
    x87_push(c, double(F(c.esp + 0x58u)));  // 00212C81 fld [esp+0x58]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00212C85 fmul [esp+0x38]
    FstpF(c, c.ebp + 0x2C8u);  // 00212C89 fstp [ebp+0x2C8]
    CallAt(c, 0x00212200, 0x00212C94);  // 00212C8F call 0x00212200
    if (c.eax == 0) goto loc_00213207;  // 00212C96 jz 0x00213207
    c.esi = R32(c.esp + 0x14u);  // 00212C9C mov esi, [esp+0x14]
    LoadSS(c, 1, R32(c.esi + 0x144u));  // 00212CA0 movss xmm1, dword ptr [esi+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebp + 0x294u);  // 00212CA8 subss xmm1, [ebp+0x294]
    LoadSS(c, 0, R32(c.esi + 0x140u));  // 00212CB0 movss xmm0, dword ptr [esi+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp + 0x290u);  // 00212CB8 subss xmm0, [ebp+0x290]
    c.edi = c.ebp + 0x290u;  // 00212CC0 lea edi, [ebp+0x290]
    c.xmm[2] = c.xmm[1];  // 00212CC6 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00212CC9 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00212CCD movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00212CD0 mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00212CD4 addss xmm2, xmm1
    if (!(c.xmm[2].f[0] > F(c.esp + 0x18u))) goto loc_00212D51;  // 00212CDD jbe 0x00212D51
    c.eax = R32(c.ebp);  // 00212CDF mov eax, [ebp]
    LoadSS(c, 1, R32(c.eax + 0x144u));  // 00212CE2 movss xmm1, dword ptr [eax+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x4u);  // 00212CEA subss xmm1, [edi+0x04]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 00212CEF movss xmm0, dword ptr [eax+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 00212CF7 subss xmm0, [edi]
    c.eax = c.eax + 0x140u;  // 00212CFB add eax, 0x140
    c.xmm[2] = c.xmm[1];  // 00212D00 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00212D03 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00212D07 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00212D0A mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00212D0E movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC24u));  // 00212D14 mulss xmm0, [0x0083EC24]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00212D1C addss xmm2, xmm1
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_00212D51;  // 00212D23 jbe 0x00212D51
    c.ecx = c.ebp;  // 00212D25 mov ecx, ebp
    CallAt(c, 0x00202010, 0x00212D2C);  // 00212D27 call 0x00202010
    if (c.eax == 0) goto loc_00212D51;  // 00212D2E jz 0x00212D51
    c.ebp = R32(c.ebp);  // 00212D30 mov ebp, [ebp]
    c.eax = R32(c.ebp + 0x2A4u);  // 00212D33 mov eax, [ebp+0x2A4]
    c.edi = Pop(c);  // 00212D39 pop edi
    c.eax = c.eax & 0xFFFFFFF3u;  // 00212D3A and eax, 0xFFFFFFF3
    c.esi = Pop(c);  // 00212D3D pop esi
    W32(c.ebp + 0x2A4u, c.eax);  // 00212D3E mov [ebp+0x2A4], eax
    c.ebp = Pop(c);  // 00212D44 pop ebp
    c.eax = 0x1u;  // 00212D45 mov eax, 0x01
    c.ebx = Pop(c);  // 00212D4A pop ebx
    c.esp = c.esp + 0x44u;  // 00212D4B add esp, 0x44
    return Ret(c, 0x4);  // 00212D4E ret 0x04
loc_00212D51:
    c.eax = R32(c.ebp + 0x2B0u);  // 00212D51 mov eax, [ebp+0x2B0]
    if (c.eax == 0) goto loc_00213385;  // 00212D59 jz 0x00213385
    c.ecx = R32(c.ebp + 0x39Cu);  // 00212D5F mov ecx, [ebp+0x39C]
    ua = c.ecx;
    c.eax = c.ebp + 0x39Cu;  // 00212D67 lea eax, [ebp+0x39C]
    if (ua == 0) goto loc_002132DA;  // 00212D6D jz 0x002132DA
    CallAt(c, 0x00013860, 0x00212D78);  // 00212D73 call 0x00013860
    if (c.eax == 0) goto loc_002132DA;  // 00212D7A jz 0x002132DA
    c.ebx = c.ebp + 0x3A8u;  // 00212D80 lea ebx, [ebp+0x3A8]
    c.esi = c.ebx;  // 00212D86 mov esi, ebx
    CallAt(c, 0x00297700, 0x00212D8D);  // 00212D88 call 0x00297700
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 00212D8D movss xmm0, dword ptr [esp+0x58]
    LoadSS(c, 1, R32(c.ebx));  // 00212D93 movss xmm1, dword ptr [ebx]
    LoadSS(c, 2, R32(c.ebp + 0x3ACu));  // 00212D97 movss xmm2, dword ptr [ebp+0x3AC]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x38u));  // 00212D9F mulss xmm1, [esp+0x38]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x34u));  // 00212DA5 mulss xmm2, [esp+0x34]
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB58u));  // 00212DAE mulss xmm0, [0x0083EB58]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00212DB6 movss [esp+0x58], xmm0
    if (fa >= fb) {  // 00212DBC jb 0x00212E5B
        c.eax = R32(c.ebp);  // 00212DC2 mov eax, [ebp]
        if ((uint32_t(R8(c.eax + 0x2A4u)) & 0x4u) == 0) {  // 00212DCC jnz 0x00212E06
            LoadSS(c, 1, R32(c.ebp + 0x3ACu));  // 00212DCE movss xmm1, dword ptr [ebp+0x3AC]
            c.xmm[2] = X86Xmm{};  // 00212DD6 xorps xmm2, xmm2
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00212DD9 mulss xmm1, xmm0
            c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00212DDD subss xmm2, xmm1
            LoadSS(c, 1, R32(c.ebx));  // 00212DE1 movss xmm1, dword ptr [ebx]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00212DE5 mulss xmm1, xmm0
            W32(c.ebp + 0x2C4u, c.xmm[2].u[0]);  // 00212DE9 movss [ebp+0x2C4], xmm2
            W32(c.ebp + 0x2C8u, c.xmm[1].u[0]);  // 00212DF1 movss [ebp+0x2C8], xmm1
            W32(c.esp + 0x2Cu, 0x8u);  // 00212DF9 mov dword ptr [esp+0x2C], 0x08
            goto loc_00212EDC;  // 00212E01 jmp 0x00212EDC
        }
        LoadSS(c, 2, R32(c.ebp + 0x3ACu));  // 00212E06 movss xmm2, dword ptr [ebp+0x3AC]
        LoadSS(c, 1, R32(0x83ECA4u));  // 00212E0E movss xmm1, dword ptr [0x0083ECA4]
        LoadSS(c, 3, R32(c.ebp + 0x2C4u));  // 00212E16 movss xmm3, dword ptr [ebp+0x2C4]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00212E1E mulss xmm2, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00212E22 mulss xmm2, xmm1
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 00212E26 subss xmm3, xmm2
        LoadSS(c, 2, R32(c.ebx));  // 00212E2A movss xmm2, dword ptr [ebx]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00212E2E mulss xmm2, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00212E32 mulss xmm2, xmm1
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ebp + 0x2C8u));  // 00212E36 addss xmm2, [ebp+0x2C8]
        W32(c.ebp + 0x2C4u, c.xmm[3].u[0]);  // 00212E3E movss [ebp+0x2C4], xmm3
        W32(c.ebp + 0x2C8u, c.xmm[2].u[0]);  // 00212E46 movss [ebp+0x2C8], xmm2
        W32(c.esp + 0x2Cu, 0x8u);  // 00212E4E mov dword ptr [esp+0x2C], 0x08
        goto loc_00212EDC;  // 00212E56 jmp 0x00212EDC
    }
    c.ecx = R32(c.ebp);  // 00212E5B mov ecx, [ebp]
    if ((uint32_t(R8(c.ecx + 0x2A4u)) & 0x8u) == 0) {  // 00212E65 jnz 0x00212E8C
        LoadSS(c, 1, R32(c.ebp + 0x3ACu));  // 00212E67 movss xmm1, dword ptr [ebp+0x3AC]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00212E6F mulss xmm1, xmm0
        W32(c.ebp + 0x2C4u, c.xmm[1].u[0]);  // 00212E73 movss [ebp+0x2C4], xmm1
        LoadSS(c, 1, R32(c.ebx));  // 00212E7B movss xmm1, dword ptr [ebx]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00212E7F mulss xmm1, xmm0
        c.xmm[0] = X86Xmm{};  // 00212E83 xorps xmm0, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00212E86 subss xmm0, xmm1
        goto loc_00212ECC;  // 00212E8A jmp 0x00212ECC
    }
    LoadSS(c, 2, R32(c.ebp + 0x3ACu));  // 00212E8C movss xmm2, dword ptr [ebp+0x3AC]
    LoadSS(c, 1, R32(0x83ECA4u));  // 00212E94 movss xmm1, dword ptr [0x0083ECA4]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00212E9C mulss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00212EA0 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ebp + 0x2C4u));  // 00212EA4 addss xmm2, [ebp+0x2C4]
    W32(c.ebp + 0x2C4u, c.xmm[2].u[0]);  // 00212EAC movss [ebp+0x2C4], xmm2
    LoadSS(c, 2, R32(c.ebx));  // 00212EB4 movss xmm2, dword ptr [ebx]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00212EB8 mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.ebp + 0x2C8u));  // 00212EBC movss xmm0, dword ptr [ebp+0x2C8]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00212EC4 mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00212EC8 subss xmm0, xmm2
loc_00212ECC:
    W32(c.ebp + 0x2C8u, c.xmm[0].u[0]);  // 00212ECC movss [ebp+0x2C8], xmm0
    W32(c.esp + 0x2Cu, 0x4u);  // 00212ED4 mov dword ptr [esp+0x2C], 0x04
loc_00212EDC:
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00212EDC movss xmm0, dword ptr [esp+0x3C]
    c.edx = R32(c.esp + 0x1Cu);  // 00212EE2 mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 00212EE6 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x28u);  // 00212EEA mov ecx, [esp+0x28]
    W32(c.ebp + 0x2A0u, c.xmm[0].u[0]);  // 00212EEE movss [ebp+0x2A0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00212EF6 movss xmm0, dword ptr [esp+0x40]
    W32(c.ebp + 0x2A4u, c.xmm[0].u[0]);  // 00212EFC movss [ebp+0x2A4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00212F04 movss xmm0, dword ptr [esp+0x44]
    W32(c.ebp + 0x2A8u, c.xmm[0].u[0]);  // 00212F0A movss [ebp+0x2A8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00212F12 movss xmm0, dword ptr [esp+0x24]
    W32(c.ebp + 0x2B0u, c.edx);  // 00212F18 mov [ebp+0x2B0], edx
    c.edx = R32(c.ebp);  // 00212F1E mov edx, [ebp]
    W32(c.ebp + 0x2B8u, c.eax);  // 00212F21 mov [ebp+0x2B8], eax
    W32(c.ebp + 0x2B4u, c.ecx);  // 00212F27 mov [ebp+0x2B4], ecx
    W32(c.ebp + 0x2BCu, c.xmm[0].u[0]);  // 00212F2D movss [ebp+0x2BC], xmm0
    c.eax = R32(c.edx + 0x140u);  // 00212F35 mov eax, [edx+0x140]
    W32(c.edi, c.eax);  // 00212F3B mov [edi], eax
    c.ecx = R32(c.ebp);  // 00212F3D mov ecx, [ebp]
    c.edx = R32(c.ecx + 0x144u);  // 00212F40 mov edx, [ecx+0x144]
    W32(c.ebp + 0x294u, c.edx);  // 00212F46 mov [ebp+0x294], edx
    c.eax = R32(c.ebp);  // 00212F4C mov eax, [ebp]
    c.ecx = R32(c.eax + 0x148u);  // 00212F4F mov ecx, [eax+0x148]
    c.esi = c.edi;  // 00212F55 mov esi, edi
    W32(c.ebp + 0x298u, c.ecx);  // 00212F57 mov [ebp+0x298], ecx
    CallAt(c, 0x00212200, 0x00212F62);  // 00212F5D call 0x00212200
    if (c.eax == 0) goto loc_00213207;  // 00212F64 jz 0x00213207
    c.eax = R32(c.esp + 0x14u);  // 00212F6A mov eax, [esp+0x14]
    LoadSS(c, 1, R32(c.eax + 0x144u));  // 00212F6E movss xmm1, dword ptr [eax+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x4u);  // 00212F76 subss xmm1, [edi+0x04]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 00212F7B movss xmm0, dword ptr [eax+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 00212F83 subss xmm0, [edi]
    c.xmm[2] = c.xmm[1];  // 00212F87 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00212F8A mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00212F8E movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00212F91 mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00212F95 addss xmm2, xmm1
    if (!(c.xmm[2].f[0] > F(c.esp + 0x18u))) goto loc_0021302B;  // 00212F9E jbe 0x0021302B
    c.eax = R32(c.ebp);  // 00212FA4 mov eax, [ebp]
    LoadSS(c, 1, R32(c.eax + 0x144u));  // 00212FA7 movss xmm1, dword ptr [eax+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x4u);  // 00212FAF subss xmm1, [edi+0x04]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 00212FB4 movss xmm0, dword ptr [eax+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 00212FBC subss xmm0, [edi]
    c.eax = c.eax + 0x140u;  // 00212FC0 add eax, 0x140
    c.xmm[2] = c.xmm[1];  // 00212FC5 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00212FC8 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00212FCC movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00212FCF mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00212FD3 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F250u));  // 00212FD9 mulss xmm0, [0x0083F250]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00212FE1 addss xmm2, xmm1
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_0021302B;  // 00212FE8 jbe 0x0021302B
    c.ecx = c.ebp;  // 00212FEA mov ecx, ebp
    CallAt(c, 0x00202010, 0x00212FF1);  // 00212FEC call 0x00202010
    if (c.eax == 0) goto loc_0021302B;  // 00212FF3 jz 0x0021302B
    c.eax = R32(c.ebp);  // 00212FF5 mov eax, [ebp]
    c.ecx = R32(c.eax + 0x2A4u);  // 00212FF8 mov ecx, [eax+0x2A4]
    c.edx = R32(c.esp + 0x2Cu);  // 00212FFE mov edx, [esp+0x2C]
    c.ecx = c.ecx & 0xFFFFFFF3u;  // 00213002 and ecx, 0xFFFFFFF3
    W32(c.eax + 0x2A4u, c.ecx);  // 00213005 mov [eax+0x2A4], ecx
    c.ebp = R32(c.ebp);  // 0021300B mov ebp, [ebp]
    c.eax = R32(c.ebp + 0x2A4u);  // 0021300E mov eax, [ebp+0x2A4]
    c.edi = Pop(c);  // 00213014 pop edi
    c.eax = c.eax | c.edx;  // 00213015 or eax, edx
    c.esi = Pop(c);  // 00213017 pop esi
    W32(c.ebp + 0x2A4u, c.eax);  // 00213018 mov [ebp+0x2A4], eax
    c.ebp = Pop(c);  // 0021301E pop ebp
    c.eax = 0x1u;  // 0021301F mov eax, 0x01
    c.ebx = Pop(c);  // 00213024 pop ebx
    c.esp = c.esp + 0x44u;  // 00213025 add esp, 0x44
    return Ret(c, 0x4);  // 00213028 ret 0x04
loc_0021302B:
    c.eax = R32(c.ebp + 0x39Cu);  // 0021302B mov eax, [ebp+0x39C]
    if (c.eax == 0) goto loc_002132D6;  // 00213033 jz 0x002132D6
    c.esi = c.ebx;  // 00213039 mov esi, ebx
    CallAt(c, 0x00297700, 0x00213040);  // 0021303B call 0x00297700
    LoadSS(c, 1, R32(c.ebx));  // 00213040 movss xmm1, dword ptr [ebx]
    LoadSS(c, 2, R32(c.ebp + 0x3ACu));  // 00213044 movss xmm2, dword ptr [ebp+0x3AC]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x38u));  // 0021304C mulss xmm1, [esp+0x38]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x34u));  // 00213052 mulss xmm2, [esp+0x34]
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0021305B movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB58u));  // 00213061 mulss xmm0, [0x0083EB58]
    if (fa >= fb) {  // 00213069 jb 0x002130FF
        c.eax = R32(c.ebp);  // 0021306F mov eax, [ebp]
        if ((uint32_t(R8(c.eax + 0x2A4u)) & 0x4u) == 0) {  // 00213079 jnz 0x002130B0
            LoadSS(c, 1, R32(c.ebp + 0x3ACu));  // 0021307B movss xmm1, dword ptr [ebp+0x3AC]
            c.xmm[2] = X86Xmm{};  // 00213083 xorps xmm2, xmm2
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00213086 mulss xmm1, xmm0
            c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0021308A subss xmm2, xmm1
            LoadSS(c, 1, R32(c.ebx));  // 0021308E movss xmm1, dword ptr [ebx]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00213092 mulss xmm1, xmm0
            W32(c.ebp + 0x2C4u, c.xmm[2].u[0]);  // 00213096 movss [ebp+0x2C4], xmm2
            W32(c.ebp + 0x2C8u, c.xmm[1].u[0]);  // 0021309E movss [ebp+0x2C8], xmm1
            c.ebx = 0x8u;  // 002130A6 mov ebx, 0x08
            goto loc_0021317D;  // 002130AB jmp 0x0021317D
        }
        LoadSS(c, 2, R32(c.ebp + 0x3ACu));  // 002130B0 movss xmm2, dword ptr [ebp+0x3AC]
        LoadSS(c, 1, R32(0x83ECA4u));  // 002130B8 movss xmm1, dword ptr [0x0083ECA4]
        LoadSS(c, 3, R32(c.ebp + 0x2C4u));  // 002130C0 movss xmm3, dword ptr [ebp+0x2C4]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002130C8 mulss xmm2, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002130CC mulss xmm2, xmm1
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 002130D0 subss xmm3, xmm2
        LoadSS(c, 2, R32(c.ebx));  // 002130D4 movss xmm2, dword ptr [ebx]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002130D8 mulss xmm2, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002130DC mulss xmm2, xmm1
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ebp + 0x2C8u));  // 002130E0 addss xmm2, [ebp+0x2C8]
        W32(c.ebp + 0x2C4u, c.xmm[3].u[0]);  // 002130E8 movss [ebp+0x2C4], xmm3
        W32(c.ebp + 0x2C8u, c.xmm[2].u[0]);  // 002130F0 movss [ebp+0x2C8], xmm2
        c.ebx = 0x8u;  // 002130F8 mov ebx, 0x08
        goto loc_0021317D;  // 002130FD jmp 0x0021317D
    }
    c.ecx = R32(c.ebp);  // 002130FF mov ecx, [ebp]
    if ((uint32_t(R8(c.ecx + 0x2A4u)) & 0x8u) == 0) {  // 00213109 jnz 0x00213130
        LoadSS(c, 1, R32(c.ebp + 0x3ACu));  // 0021310B movss xmm1, dword ptr [ebp+0x3AC]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00213113 mulss xmm1, xmm0
        W32(c.ebp + 0x2C4u, c.xmm[1].u[0]);  // 00213117 movss [ebp+0x2C4], xmm1
        LoadSS(c, 1, R32(c.ebx));  // 0021311F movss xmm1, dword ptr [ebx]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00213123 mulss xmm1, xmm0
        c.xmm[0] = X86Xmm{};  // 00213127 xorps xmm0, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0021312A subss xmm0, xmm1
        goto loc_00213170;  // 0021312E jmp 0x00213170
    }
    LoadSS(c, 2, R32(c.ebp + 0x3ACu));  // 00213130 movss xmm2, dword ptr [ebp+0x3AC]
    LoadSS(c, 1, R32(0x83ECA4u));  // 00213138 movss xmm1, dword ptr [0x0083ECA4]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00213140 mulss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00213144 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ebp + 0x2C4u));  // 00213148 addss xmm2, [ebp+0x2C4]
    W32(c.ebp + 0x2C4u, c.xmm[2].u[0]);  // 00213150 movss [ebp+0x2C4], xmm2
    LoadSS(c, 2, R32(c.ebx));  // 00213158 movss xmm2, dword ptr [ebx]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0021315C mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.ebp + 0x2C8u));  // 00213160 movss xmm0, dword ptr [ebp+0x2C8]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00213168 mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0021316C subss xmm0, xmm2
loc_00213170:
    W32(c.ebp + 0x2C8u, c.xmm[0].u[0]);  // 00213170 movss [ebp+0x2C8], xmm0
    c.ebx = 0x4u;  // 00213178 mov ebx, 0x04
loc_0021317D:
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0021317D movss xmm0, dword ptr [esp+0x3C]
    c.edx = R32(c.esp + 0x1Cu);  // 00213183 mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 00213187 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x28u);  // 0021318B mov ecx, [esp+0x28]
    W32(c.ebp + 0x2A0u, c.xmm[0].u[0]);  // 0021318F movss [ebp+0x2A0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00213197 movss xmm0, dword ptr [esp+0x40]
    W32(c.ebp + 0x2A4u, c.xmm[0].u[0]);  // 0021319D movss [ebp+0x2A4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 002131A5 movss xmm0, dword ptr [esp+0x44]
    W32(c.ebp + 0x2A8u, c.xmm[0].u[0]);  // 002131AB movss [ebp+0x2A8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002131B3 movss xmm0, dword ptr [esp+0x24]
    W32(c.ebp + 0x2B0u, c.edx);  // 002131B9 mov [ebp+0x2B0], edx
    c.edx = R32(c.ebp);  // 002131BF mov edx, [ebp]
    W32(c.ebp + 0x2B8u, c.eax);  // 002131C2 mov [ebp+0x2B8], eax
    W32(c.ebp + 0x2B4u, c.ecx);  // 002131C8 mov [ebp+0x2B4], ecx
    W32(c.ebp + 0x2BCu, c.xmm[0].u[0]);  // 002131CE movss [ebp+0x2BC], xmm0
    c.eax = R32(c.edx + 0x140u);  // 002131D6 mov eax, [edx+0x140]
    W32(c.edi, c.eax);  // 002131DC mov [edi], eax
    c.ecx = R32(c.ebp);  // 002131DE mov ecx, [ebp]
    c.edx = R32(c.ecx + 0x144u);  // 002131E1 mov edx, [ecx+0x144]
    W32(c.ebp + 0x294u, c.edx);  // 002131E7 mov [ebp+0x294], edx
    c.eax = R32(c.ebp);  // 002131ED mov eax, [ebp]
    c.ecx = R32(c.eax + 0x148u);  // 002131F0 mov ecx, [eax+0x148]
    c.esi = c.edi;  // 002131F6 mov esi, edi
    W32(c.ebp + 0x298u, c.ecx);  // 002131F8 mov [ebp+0x298], ecx
    CallAt(c, 0x00212200, 0x00213203);  // 002131FE call 0x00212200
    if (c.eax != 0) goto loc_00213225;  // 00213205 jnz 0x00213225
loc_00213207:
    c.ebp = R32(c.ebp);  // 00213207 mov ebp, [ebp]
    c.eax = R32(c.ebp + 0x2A4u);  // 0021320A mov eax, [ebp+0x2A4]
    c.edi = Pop(c);  // 00213210 pop edi
    c.eax = c.eax & 0xFFFFFFF3u;  // 00213211 and eax, 0xFFFFFFF3
    c.esi = Pop(c);  // 00213214 pop esi
    W32(c.ebp + 0x2A4u, c.eax);  // 00213215 mov [ebp+0x2A4], eax
    c.ebp = Pop(c);  // 0021321B pop ebp
    c.eax = 0u;  // 0021321C xor eax, eax
    c.ebx = Pop(c);  // 0021321E pop ebx
    c.esp = c.esp + 0x44u;  // 0021321F add esp, 0x44
    return Ret(c, 0x4);  // 00213222 ret 0x04
loc_00213225:
    c.eax = R32(c.esp + 0x14u);  // 00213225 mov eax, [esp+0x14]
    LoadSS(c, 1, R32(c.eax + 0x144u));  // 00213229 movss xmm1, dword ptr [eax+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x4u);  // 00213231 subss xmm1, [edi+0x04]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 00213236 movss xmm0, dword ptr [eax+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 0021323E subss xmm0, [edi]
    c.xmm[2] = c.xmm[1];  // 00213242 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00213245 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00213249 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0021324C mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00213250 addss xmm2, xmm1
    if (!(c.xmm[2].f[0] > F(c.esp + 0x18u))) goto loc_002132D6;  // 00213259 jbe 0x002132D6
    c.eax = R32(c.ebp);  // 0021325B mov eax, [ebp]
    LoadSS(c, 1, R32(c.eax + 0x144u));  // 0021325E movss xmm1, dword ptr [eax+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x4u);  // 00213266 subss xmm1, [edi+0x04]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 0021326B movss xmm0, dword ptr [eax+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 00213273 subss xmm0, [edi]
    c.eax = c.eax + 0x140u;  // 00213277 add eax, 0x140
    c.xmm[2] = c.xmm[1];  // 0021327C movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0021327F mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00213283 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00213286 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0021328A movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F24Cu));  // 00213290 mulss xmm0, [0x0083F24C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00213298 addss xmm2, xmm1
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_002132D6;  // 0021329F jbe 0x002132D6
    c.ecx = c.ebp;  // 002132A1 mov ecx, ebp
    CallAt(c, 0x00202010, 0x002132A8);  // 002132A3 call 0x00202010
    if (c.eax == 0) goto loc_002132D6;  // 002132AA jz 0x002132D6
    c.eax = R32(c.ebp);  // 002132AC mov eax, [ebp]
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFFFFFFF3u);  // 002132AF and dword ptr [eax+0x2A4], 0xFFFFFFF3
    c.ebp = R32(c.ebp);  // 002132B6 mov ebp, [ebp]
    c.eax = R32(c.ebp + 0x2A4u);  // 002132B9 mov eax, [ebp+0x2A4]
    c.edi = Pop(c);  // 002132BF pop edi
    c.eax = c.eax | c.ebx;  // 002132C0 or eax, ebx
    c.esi = Pop(c);  // 002132C2 pop esi
    W32(c.ebp + 0x2A4u, c.eax);  // 002132C3 mov [ebp+0x2A4], eax
    c.ebp = Pop(c);  // 002132C9 pop ebp
    c.eax = 0x1u;  // 002132CA mov eax, 0x01
    c.ebx = Pop(c);  // 002132CF pop ebx
    c.esp = c.esp + 0x44u;  // 002132D0 add esp, 0x44
    return Ret(c, 0x4);  // 002132D3 ret 0x04
loc_002132D6:
    c.esi = R32(c.esp + 0x14u);  // 002132D6 mov esi, [esp+0x14]
loc_002132DA:
    c.edx = R32(c.esi + 0x224u);  // 002132DA mov edx, [esi+0x224]
    W32(c.ebp + 0x39Cu, c.edx);  // 002132E0 mov [ebp+0x39C], edx
    c.eax = R32(c.esi + 0x240u);  // 002132E6 mov eax, [esi+0x240]
    if (c.eax == 0) goto loc_00213303;  // 002132EE jz 0x00213303
    c.ecx = R32(c.eax + 0x1390u);  // 002132F0 mov ecx, [eax+0x1390]
    if (c.ecx != 0) goto loc_00213303;  // 002132F8 jnz 0x00213303
    c.ecx = R32(c.ebp);  // 002132FA mov ecx, [ebp]
    W32(c.eax + 0x1390u, c.ecx);  // 002132FD mov [eax+0x1390], ecx
loc_00213303:
    c.eax = R32(c.ebp);  // 00213303 mov eax, [ebp]
    c.ecx = R32(c.eax + 0x2A4u);  // 00213306 mov ecx, [eax+0x2A4]
    c.xmm[0] = X86Xmm{};  // 0021330C xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 0021330F mov edx, [esp+0x1C]
    c.ecx = c.ecx & 0xFFFFFFF3u;  // 00213313 and ecx, 0xFFFFFFF3
    W32(c.eax + 0x2A4u, c.ecx);  // 00213316 mov [eax+0x2A4], ecx
    c.eax = R32(c.esp + 0x20u);  // 0021331C mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x28u);  // 00213320 mov ecx, [esp+0x28]
    W32(c.ebp + 0x2A8u, c.xmm[0].u[0]);  // 00213324 movss [ebp+0x2A8], xmm0
    W32(c.ebp + 0x2A4u, c.xmm[0].u[0]);  // 0021332C movss [ebp+0x2A4], xmm0
    W32(c.ebp + 0x2A0u, c.xmm[0].u[0]);  // 00213334 movss [ebp+0x2A0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0021333C movss xmm0, dword ptr [esp+0x24]
    W32(c.ebp + 0x2B0u, c.edx);  // 00213342 mov [ebp+0x2B0], edx
    c.edx = R32(c.ebp);  // 00213348 mov edx, [ebp]
    W32(c.ebp + 0x2B8u, c.eax);  // 0021334B mov [ebp+0x2B8], eax
    W32(c.ebp + 0x2B4u, c.ecx);  // 00213351 mov [ebp+0x2B4], ecx
    W32(c.ebp + 0x2BCu, c.xmm[0].u[0]);  // 00213357 movss [ebp+0x2BC], xmm0
    c.eax = R32(c.edx + 0x140u);  // 0021335F mov eax, [edx+0x140]
    W32(c.edi, c.eax);  // 00213365 mov [edi], eax
    c.ecx = R32(c.ebp);  // 00213367 mov ecx, [ebp]
    c.edx = R32(c.ecx + 0x144u);  // 0021336A mov edx, [ecx+0x144]
    W32(c.ebp + 0x294u, c.edx);  // 00213370 mov [ebp+0x294], edx
    c.eax = R32(c.ebp);  // 00213376 mov eax, [ebp]
    c.ecx = R32(c.eax + 0x148u);  // 00213379 mov ecx, [eax+0x148]
    W32(c.ebp + 0x298u, c.ecx);  // 0021337F mov [ebp+0x298], ecx
loc_00213385:
    c.edi = Pop(c);  // 00213385 pop edi
    c.esi = Pop(c);  // 00213386 pop esi
    c.ebp = Pop(c);  // 00213387 pop ebp
    c.eax = 0x1u;  // 00213388 mov eax, 0x01
    c.ebx = Pop(c);  // 0021338D pop ebx
    c.esp = c.esp + 0x44u;  // 0021338E add esp, 0x44
    return Ret(c, 0x4);  // 00213391 ret 0x04
}

// Actor_ScoreEnemy (002097B0): (a sentient, how it was seen) how much this enemy counts as a target: by its distance and seen time, accuracy, cover nodes between, how many are on it already, and the arc of the actor's cover node; the lowest number when it cannot be one
void Actor_ScoreEnemy(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002097B0 push ebp
    c.ebp = c.esp;  // 002097B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002097B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 002097B6 sub esp, 0x44
    Push(c, c.ebx);  // 002097B9 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 002097BA mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 002097BD push esi
    Push(c, c.edi);  // 002097BE push edi
    c.edi = R32(c.ebx);  // 002097BF mov edi, [ebx]
    ua = c.edi;
    W32(c.esp + 0x18u, 0x0u);  // 002097C3 mov dword ptr [esp+0x18], 0x00
    if (ua != 0) {  // 002097CB jz 0x002097D9
        if ((R32(c.edi + 0x2A4u) & 0x10000000u) != 0) goto loc_00209823;  // 002097D7 jnz 0x00209823
    }
    c.eax = R32(0x985378u);  // 002097D9 mov eax, [0x00985378]
    c.ecx = R32(c.ebp + 0xCu);  // 002097DE mov ecx, [ebp+0x0C]
    c.ecx = c.ecx - c.eax;  // 002097E1 sub ecx, eax
    c.eax = 0x2AAAAAABu;  // 002097E3 mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002097E8 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 002097EA sar edx, 0x04
    c.eax = c.edx;  // 002097ED mov eax, edx
    c.eax = c.eax >> 31u;  // 002097EF shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 002097F2 add eax, edx
    c.eax = c.eax + c.eax * 4;  // 002097F4 lea eax, [eax+eax*4]
    c.eax = c.eax << 4u;  // 002097F7 shl eax, 0x04
    c.esi = c.eax + c.ebx * 1 + 0x850u;  // 002097FA lea esi, [eax+ebx*1+0x850]
    c.eax = R32(c.ebx + 0x7E8u);  // 00209801 mov eax, [ebx+0x7E8]
    ua = c.eax;
    c.eax = R32(0x98540Cu);  // 00209809 mov eax, [0x0098540C]
    if (ua == 0) goto loc_00209831;  // 0020980E jz 0x00209831
    c.ecx = R32(c.esi + 0x14u);  // 00209810 mov ecx, [esi+0x14]
    if (c.ecx == 0) goto loc_00209823;  // 00209815 jz 0x00209823
    c.edx = c.eax;  // 00209817 mov edx, eax
    c.edx = c.edx - c.ecx;  // 00209819 sub edx, ecx
    if (int32_t(c.edx) < int32_t(R32(c.ebx + 0x7ECu))) goto loc_00209831;  // 00209821 jl 0x00209831
loc_00209823:
    c.eax = 0x80000000u;  // 00209823 mov eax, 0x80000000
    c.edi = Pop(c);  // 00209828 pop edi
    c.esi = Pop(c);  // 00209829 pop esi
    c.ebx = Pop(c);  // 0020982A pop ebx
    c.esp = c.ebp;  // 0020982B mov esp, ebp
    c.ebp = Pop(c);  // 0020982D pop ebp
    return Ret(c, 0x8);  // 0020982E ret 0x08
loc_00209831:
    { uint32_t ea = (uint32_t)(c.esi + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00209831 movaps xmm1, [esi+0x20]
    { uint32_t ea = (uint32_t)(c.edi + 0x140u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00209835 movaps xmm0, [edi+0x140]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0020983C subps xmm0, xmm1
    MulPS(c.xmm[0], c.xmm[0]);  // 0020983F mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 00209842 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 00209845 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00209848 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0020984C shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00209850 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00209854 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E680u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00209858 movaps xmm1, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00209862 movaps [esp+0x40], xmm0
    if (!((fa < fb || fa > fb))) {  // 00209867 jnz 0x0020988B
        c.ecx = R32(c.esp + 0x40u);  // 00209869 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x44u);  // 0020986D mov edx, [esp+0x44]
        W32(c.esp + 0x30u, c.ecx);  // 00209871 mov [esp+0x30], ecx
        c.ecx = R32(c.esp + 0x48u);  // 00209875 mov ecx, [esp+0x48]
        W32(c.esp + 0x34u, c.edx);  // 00209879 mov [esp+0x34], edx
        c.edx = R32(c.esp + 0x4Cu);  // 0020987D mov edx, [esp+0x4C]
        W32(c.esp + 0x38u, c.ecx);  // 00209881 mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.edx);  // 00209885 mov [esp+0x3C], edx
        goto loc_002098C9;  // 00209889 jmp 0x002098C9
    }
    { uint32_t ea = (uint32_t)(0x82E670u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0020988B movaps xmm2, [0x0082E670]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00209892 movaps [esp+0x40], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 00209897 rsqrtss xmm1, xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0020989B movss [esp+0x40], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002098A1 movaps xmm1, [esp+0x40]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002098A6 mulss xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002098AA movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002098AD mulss xmm3, xmm1
    { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002098B1 movaps xmm1, [0x0082E660]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 002098B8 subss xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002098BC mulss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002098C0 mulss xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002098C4 movaps [esp+0x30], xmm1
loc_002098C9:
    c.ecx = uint32_t(R8(c.esi));  // 002098C9 movzx ecx, byte ptr [esi]
    ua = c.ecx;
    W32(c.esp + 0x24u, c.ecx);  // 002098CE mov [esp+0x24], ecx
    W32(c.esp + 0x1Cu, c.ecx);  // 002098D2 mov [esp+0x1C], ecx
    if (ua != 0) goto loc_002099AD;  // 002098D6 jnz 0x002099AD
    c.edi = R32(c.ebx + 0x4u);  // 002098DC mov edi, [ebx+0x04]
    if (R32(c.edi + 0x4u) != 0x2u) goto loc_00209A25;  // 002098E3 jnz 0x00209A25
    c.ecx = R32(c.ebp + 0xCu);  // 002098E9 mov ecx, [ebp+0x0C]
    if (c.ecx != R32(c.edi + 0x3Cu)) goto loc_00209A25;  // 002098EF jnz 0x00209A25
    c.ecx = R32(c.ecx);  // 002098F5 mov ecx, [ecx]
    LoadSS(c, 1, R32(c.ecx + 0x140u));  // 002098F7 movss xmm1, dword ptr [ecx+0x140]
    LoadSS(c, 0, R32(c.esi + 0x20u));  // 002098FF movss xmm0, dword ptr [esi+0x20]
    LoadSS(c, 2, R32(c.ecx + 0x144u));  // 00209904 movss xmm2, dword ptr [ecx+0x144]
    LoadSS(c, 3, R32(c.ecx + 0x148u));  // 0020990C movss xmm3, dword ptr [ecx+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00209914 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x24u));  // 00209918 movss xmm1, dword ptr [esi+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0020991D subss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi + 0x28u));  // 00209921 movss xmm2, dword ptr [esi+0x28]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00209926 subss xmm2, xmm3
    c.xmm[3] = c.xmm[2];  // 0020992A movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0020992D mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 00209931 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00209934 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00209938 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0020993B mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83ED4Cu));  // 0020993F movss xmm0, dword ptr [0x0083ED4C]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00209947 addss xmm3, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0020994B addss xmm3, xmm1
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_00209A12;  // 00209952 jbe 0x00209A12
    Push(c, 0x0u);  // 00209958 push 0x00
    Push(c, 0x43400000u);  // 0020995A push 0x43400000
    Push(c, 0x1u);  // 0020995F push 0x01
    Push(c, 0x0u);  // 00209961 push 0x00
    Push(c, 0x0u);  // 00209963 push 0x00
    Push(c, 0x0u);  // 00209965 push 0x00
    CallAt(c, 0x002095C0, 0x0020996C);  // 00209967 call 0x002095C0
    c.edi = R32(c.ebp + 0xCu);  // 0020996C mov edi, [ebp+0x0C]
    Push(c, 0x0u);  // 0020996F push 0x00
    Push(c, 0x43400000u);  // 00209971 push 0x43400000
    Push(c, 0x1u);  // 00209976 push 0x01
    Push(c, 0x0u);  // 00209978 push 0x00
    Push(c, 0x0u);  // 0020997A push 0x00
    Push(c, 0x0u);  // 0020997C push 0x00
    c.ebx = c.eax;  // 0020997E mov ebx, eax
    CallAt(c, 0x002095C0, 0x00209985);  // 00209980 call 0x002095C0
    if (c.ebx == 0) goto loc_002099EA;  // 00209987 jz 0x002099EA
    if (c.eax == 0) goto loc_002099EA;  // 0020998B jz 0x002099EA
    if (c.ebx != c.eax) {  // 0020998F jz 0x002099A2
        Push(c, c.eax);  // 00209991 push eax
        c.eax = R32(0x95F4F4u);  // 00209992 mov eax, [0x0095F4F4]
        c.ecx = c.ebx;  // 00209997 mov ecx, ebx
        CallAt(c, 0x002B0D10, 0x0020999E);  // 00209999 call 0x002B0D10
        if ((c.eax & 0xFF) == 0) goto loc_002099EA;  // 002099A0 jz 0x002099EA
    }
    W32(c.esp + 0x1Cu, 0x1u);  // 002099A2 mov dword ptr [esp+0x1C], 0x01
loc_002099AA:
    c.ebx = R32(c.ebp + 0x8u);  // 002099AA mov ebx, [ebp+0x08]
loc_002099AD:
    c.esi = R32(c.esp + 0x30u);  // 002099AD mov esi, [esp+0x30]
    c.edi = R32(c.ebx + 0x4u);  // 002099B1 mov edi, [ebx+0x04]
    Push(c, c.esi);  // 002099B4 push esi
    CallAt(c, 0x001FD3D0, 0x002099BA);  // 002099B5 call 0x001FD3D0
    c.edi = R32(c.ebp + 0xCu);  // 002099BA mov edi, [ebp+0x0C]
    Push(c, c.esi);  // 002099BD push esi
    c.xmm[3] = c.xmm[0];  // 002099BE movaps xmm3, xmm0
    CallAt(c, 0x001FD3D0, 0x002099C6);  // 002099C1 call 0x001FD3D0
    c.esp = c.esp + 0x8u;  // 002099C6 add esp, 0x08
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 002099C9 subss xmm3, xmm0
loc_002099CD:
    c.edx = R32(c.ebp + 0xCu);  // 002099CD mov edx, [ebp+0x0C]
    c.eax = R32(c.edx + 0x28u);  // 002099D0 mov eax, [edx+0x28]
    W32(c.esp + 0x14u, c.eax);  // 002099D3 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x24u);  // 002099D7 mov eax, [esp+0x24]
    if (c.eax == 0) goto loc_00209A45;  // 002099DD jz 0x00209A45
    c.eax = R32(c.esp + 0x14u);  // 002099DF mov eax, [esp+0x14]
    c.eax = c.eax + 0x7D0u;  // 002099E3 add eax, 0x7D0
    goto loc_00209A69;  // 002099E8 jmp 0x00209A69
loc_002099EA:
    c.eax = R32(0x98540Cu);  // 002099EA mov eax, [0x0098540C]
    c.edi = R32(c.esi + 0x18u);  // 002099EF mov edi, [esi+0x18]
    c.ecx = 0u;  // 002099F2 xor ecx, ecx
    c.eax = c.eax - c.edi;  // 002099F4 sub eax, edi
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2710u)) ? 1u : 0u);  // 002099FB setl cl
    W32(c.esp + 0x18u, c.ecx);  // 002099FE mov [esp+0x18], ecx
loc_00209A02:
    c.eax = R32(c.esp + 0x18u);  // 00209A02 mov eax, [esp+0x18]
    if (c.eax != 0) goto loc_002099AA;  // 00209A08 jnz 0x002099AA
    c.ebx = R32(c.ebp + 0x8u);  // 00209A0A mov ebx, [ebp+0x08]
    c.xmm[3] = X86Xmm{};  // 00209A0D xorps xmm3, xmm3
    goto loc_002099CD;  // 00209A10 jmp 0x002099CD
loc_00209A12:
    c.eax = c.eax - R32(c.esi + 0x18u);  // 00209A12 sub eax, [esi+0x18]
    c.edx = 0u;  // 00209A15 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x2710u)) ? 1u : 0u);  // 00209A1C setl dl
    W32(c.esp + 0x18u, c.edx);  // 00209A1F mov [esp+0x18], edx
    goto loc_00209A02;  // 00209A23 jmp 0x00209A02
loc_00209A25:
    c.eax = c.eax - R32(c.esi + 0x18u);  // 00209A25 sub eax, [esi+0x18]
    c.ecx = 0u;  // 00209A28 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x1388u)) ? 1u : 0u);  // 00209A2F setl cl
    c.eax = c.ecx;  // 00209A32 mov eax, ecx
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 00209A36 mov [esp+0x1C], eax
    if (ua != 0) goto loc_002099AD;  // 00209A3A jnz 0x002099AD
    c.xmm[3] = X86Xmm{};  // 00209A40 xorps xmm3, xmm3
    goto loc_002099CD;  // 00209A43 jmp 0x002099CD
loc_00209A45:
    c.eax = R32(c.esp + 0x1Cu);  // 00209A45 mov eax, [esp+0x1C]
    if (c.eax != 0) {  // 00209A4B jz 0x00209A58
        c.eax = R32(c.esp + 0x14u);  // 00209A4D mov eax, [esp+0x14]
        c.eax = c.eax + 0x3E8u;  // 00209A51 add eax, 0x3E8
        goto loc_00209A69;  // 00209A56 jmp 0x00209A69
    }
    c.eax = R32(c.esp + 0x18u);  // 00209A58 mov eax, [esp+0x18]
    if (c.eax == 0) goto loc_00209A6D;  // 00209A5E jz 0x00209A6D
    c.eax = R32(c.esp + 0x14u);  // 00209A60 mov eax, [esp+0x14]
    c.eax = c.eax + 0x1F4u;  // 00209A64 add eax, 0x1F4
loc_00209A69:
    W32(c.esp + 0x14u, c.eax);  // 00209A69 mov [esp+0x14], eax
loc_00209A6D:
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EB38u));  // 00209A6D mulss xmm3, [0x0083EB38]
    c.edi = uint32_t(sse_cvtt(c.xmm[3].f[0]));  // 00209A75 cvttss2si edi, xmm3
    if (int32_t(c.edi) < int32_t(0xFFFFFE0Cu)) {  // 00209A7F jnl 0x00209A88
        c.edi = 0xFFFFFE0Cu;  // 00209A81 mov edi, 0xFFFFFE0C
        goto loc_00209A95;  // 00209A86 jmp 0x00209A95
    }
    if (int32_t(c.edi) <= int32_t(0x3E8u)) goto loc_00209A95;  // 00209A8E jle 0x00209A95
    c.edi = 0x3E8u;  // 00209A90 mov edi, 0x3E8
loc_00209A95:
    c.eax = R32(c.ebp + 0xCu);  // 00209A95 mov eax, [ebp+0x0C]
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00209A98 movss xmm1, dword ptr [esp+0x30]
    c.esi = c.ebx;  // 00209A9E mov esi, ebx
    CallAt(c, 0x001FC3F0, 0x00209AA5);  // 00209AA0 call 0x001FC3F0
    c.ecx = R32(c.esp + 0x14u);  // 00209AA5 mov ecx, [esp+0x14]
    c.esi = R32(c.ebx + 0x4u);  // 00209AA9 mov esi, [ebx+0x04]
    c.eax = c.eax + c.edi;  // 00209AAC add eax, edi
    c.ecx = c.ecx + c.eax;  // 00209AAE add ecx, eax
    c.eax = R32(c.ebp + 0xCu);  // 00209AB0 mov eax, [ebp+0x0C]
    W32(c.esp + 0x14u, c.ecx);  // 00209AB3 mov [esp+0x14], ecx
    c.ecx = R32(c.esi + 0x3Cu);  // 00209AB7 mov ecx, [esi+0x3C]
    if (c.eax == c.ecx) {  // 00209ABC jnz 0x00209AC7
        c.edx = c.eax;  // 00209ABE mov edx, eax
        c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + 0x44u)))));  // 00209AC0 movsx eax, word ptr [edx+0x44]
        c.eax = c.eax - 1u;  // 00209AC4 dec eax
        goto loc_00209ACE;  // 00209AC5 jmp 0x00209ACE
    }
    c.eax = R32(c.ebp + 0xCu);  // 00209AC7 mov eax, [ebp+0x0C]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x44u)))));  // 00209ACA movsx eax, word ptr [eax+0x44]
loc_00209ACE:
    c.edx = R32(c.esi + 0x4u);  // 00209ACE mov edx, [esi+0x04]
    if (c.edx != 0x2u) {  // 00209AD4 jz 0x00209AED
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFFFFFF9Cu));  // 00209AD6 imul eax, eax, 0xFFFFFF9C
        if (int32_t(c.eax) <= int32_t(0xFFFFFE70u)) {  // 00209ADE jnle 0x00209AE5
            c.eax = 0xFFFFFE70u;  // 00209AE0 mov eax, 0xFFFFFE70
        }
        c.edi = R32(c.esp + 0x14u);  // 00209AE5 mov edi, [esp+0x14]
        c.edi = c.edi + c.eax;  // 00209AE9 add edi, eax
        goto loc_00209AF1;  // 00209AEB jmp 0x00209AF1
    }
    c.edi = R32(c.esp + 0x14u);  // 00209AED mov edi, [esp+0x14]
loc_00209AF1:
    c.eax = R32(c.ebp + 0xCu);  // 00209AF1 mov eax, [ebp+0x0C]
    if (c.eax != c.ecx) goto loc_00209B25;  // 00209AF6 jnz 0x00209B25
    if (c.edx != 0x2u) goto loc_00209B22;  // 00209AFB jnz 0x00209B22
    c.ecx = R32(c.esp + 0x1Cu);  // 00209AFD mov ecx, [esp+0x1C]
    if (c.ecx != 0) {  // 00209B03 jz 0x00209B0D
        c.edi = c.edi + 0x3E8u;  // 00209B05 add edi, 0x3E8
        goto loc_00209B25;  // 00209B0B jmp 0x00209B25
    }
    if (c.edx != 0x2u) goto loc_00209B22;  // 00209B10 jnz 0x00209B22
    c.ecx = R32(c.esp + 0x18u);  // 00209B12 mov ecx, [esp+0x18]
    if (c.ecx == 0) goto loc_00209B22;  // 00209B18 jz 0x00209B22
    c.edi = c.edi + 0x1F4u;  // 00209B1A add edi, 0x1F4
    goto loc_00209B25;  // 00209B20 jmp 0x00209B25
loc_00209B22:
    c.edi = c.edi + 0x64u;  // 00209B22 add edi, 0x64
loc_00209B25:
    if (c.eax == R32(c.ebx + 0x12A4u)) {  // 00209B2B jnz 0x00209B33
        c.edi = c.edi + 0x12Cu;  // 00209B2D add edi, 0x12C
    }
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x1364u)));  // 00209B33 mov al, byte ptr [ebx+0x1364]
    if ((c.eax & 0xFF) == 0) goto loc_00209F8D;  // 00209B3B jz 0x00209F8D
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x48u)));  // 00209B41 mov ax, word ptr [esi+0x48]
    if ((c.eax & 0xFFFF) == 0) goto loc_00209F87;  // 00209B48 jz 0x00209F87
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_00209F87;  // 00209B52 jz 0x00209F87
    c.edx = R32(0x95F4F4u);  // 00209B58 mov edx, [0x0095F4F4]
    c.ecx = 0u;  // 00209B5E xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 00209B60 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 00209B63 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 00209B67 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 00209B68 movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 00209B6B mov ecx, [edx+ecx*4+0x08]
    if (c.ecx == 0) goto loc_00209F87;  // 00209B71 jz 0x00209F87
    c.edx = R32(c.ecx + 0x10u);  // 00209B77 mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 00209B7A and eax, 0x1FF
    c.eax = c.eax << 7u;  // 00209B7F shl eax, 0x07
    c.eax = c.eax + c.edx;  // 00209B82 add eax, edx
    ua = c.eax;
    c.esi = c.eax;  // 00209B84 mov esi, eax
    if (ua == 0) goto loc_00209F87;  // 00209B86 jz 0x00209F87
    c.eax = R32(c.esi + 0x28u);  // 00209B8C mov eax, [esi+0x28]
    c.eax = c.eax + 0xFFFFFFFEu;  // 00209B8F add eax, 0xFFFFFFFE
    if (c.eax > 0x9u) goto loc_00209F87;  // 00209B95 jnbe 0x00209F87
    switch (R32(c.eax * 4 + 0x209F98u)) {  // 00209B9B jmp [eax*4+0x209F98]
    case 0x209BA2u: goto loc_00209BA2;
    case 0x209BBAu: goto loc_00209BBA;
    case 0x209BE0u: goto loc_00209BE0;
    case 0x209BEAu: goto loc_00209BEA;
    case 0x209C02u: goto loc_00209C02;
    default: return Jump(c, R32(c.eax * 4 + 0x209F98u));
    }
loc_00209BA2:
    LoadSS(c, 0, R32(0x83EFACu));  // 00209BA2 movss xmm0, dword ptr [0x0083EFAC]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00209BAA movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EF1Cu));  // 00209BB0 movss xmm0, dword ptr [0x0083EF1C]
    goto loc_00209C18;  // 00209BB8 jmp 0x00209C18
loc_00209BBA:
    LoadSS(c, 0, R32(0x83EFB4u));  // 00209BBA movss xmm0, dword ptr [0x0083EFB4]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00209BC2 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EE38u));  // 00209BC8 movss xmm0, dword ptr [0x0083EE38]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00209BD0 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EFB0u));  // 00209BD6 movss xmm0, dword ptr [0x0083EFB0]
    goto loc_00209C26;  // 00209BDE jmp 0x00209C26
loc_00209BE0:
    LoadSS(c, 0, R32(0x83EFACu));  // 00209BE0 movss xmm0, dword ptr [0x0083EFAC]
    goto loc_00209C0A;  // 00209BE8 jmp 0x00209C0A
loc_00209BEA:
    LoadSS(c, 0, R32(0x83EFB4u));  // 00209BEA movss xmm0, dword ptr [0x0083EFB4]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00209BF2 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EF1Cu));  // 00209BF8 movss xmm0, dword ptr [0x0083EF1C]
    goto loc_00209C18;  // 00209C00 jmp 0x00209C18
loc_00209C02:
    LoadSS(c, 0, R32(0x83EFB4u));  // 00209C02 movss xmm0, dword ptr [0x0083EFB4]
loc_00209C0A:
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00209C0A movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EE38u));  // 00209C10 movss xmm0, dword ptr [0x0083EE38]
loc_00209C18:
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00209C18 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EFA8u));  // 00209C1E movss xmm0, dword ptr [0x0083EFA8]
loc_00209C26:
    c.eax = R32(c.ebp + 0xCu);  // 00209C26 mov eax, [ebp+0x0C]
    c.eax = R32(c.eax);  // 00209C29 mov eax, [eax]
    LoadSS(c, 1, R32(c.eax + 0x140u));  // 00209C2B movss xmm1, dword ptr [eax+0x140]
    LoadSS(c, 3, R32(c.eax + 0x148u));  // 00209C33 movss xmm3, dword ptr [eax+0x148]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x44u);  // 00209C3B subss xmm1, [esi+0x44]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esi + 0x4Cu);  // 00209C40 subss xmm3, [esi+0x4C]
    LoadSS(c, 2, R32(c.eax + 0x144u));  // 00209C45 movss xmm2, dword ptr [eax+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x48u);  // 00209C4D subss xmm2, [esi+0x48]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00209C52 movss [esp+0x30], xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 00209C58 mulss xmm1, xmm1
    c.xmm[4] = c.xmm[3];  // 00209C5C movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00209C5F mulss xmm4, xmm3
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 00209C63 movss [esp+0x34], xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[2].f[0]);  // 00209C69 mulss xmm2, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00209C6D addss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00209C71 addss xmm4, xmm2
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 00209C78 movss [esp+0x2C], xmm2
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00209C7E movss [esp+0x28], xmm1
    if (fa > fb) goto loc_00209F87;  // 00209C84 jnbe 0x00209F87
    x87_push(c, double(F(c.esp + 0x30u)));  // 00209C8A fld [esp+0x30]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00209C8E fabs
    FstpF(c, c.esp + 0x24u);  // 00209C90 fstp [esp+0x24]
    x87_push(c, double(F(c.esp + 0x24u)));  // 00209C94 fld [esp+0x24]
    FstpF(c, c.esp + 0x20u);  // 00209C98 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x34u)));  // 00209C9C fld [esp+0x34]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00209CA0 fabs
    FstpF(c, c.esp + 0x24u);  // 00209CA2 fstp [esp+0x24]
    x87_push(c, double(F(c.esp + 0x24u)));  // 00209CA6 fld [esp+0x24]
    FstpF(c, c.esp + 0x1Cu);  // 00209CAA fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00209CAE fld [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00209CB2 fadd [esp+0x20]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 00209CB6 fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00209CBC fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00209CBE fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00209CC0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00209CC4 jp 0x00209CCE
        c.xmm[0] = X86Xmm{};  // 00209CC6 xorps xmm0, xmm0
        goto loc_00209F2C;  // 00209CC9 jmp 0x00209F2C
    }
    x87_push(c, double(F(c.esp + 0x28u)));  // 00209CCE fld [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00209CD2 fadd [esp+0x2C]
    CallAt(c, 0x0033ACF4, 0x00209CDB);  // 00209CD6 call 0x0033ACF4
    FstpF(c, c.esp + 0x2Cu);  // 00209CDB fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00209CDF fld [esp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00209CE3 movss xmm0, dword ptr [esp+0x1C]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00209CE9 fdivr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 00209CEF movss xmm1, dword ptr [esp+0x20]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    FstpF(c, c.esp + 0x24u);  // 00209CF8 fstp [esp+0x24]
    LoadSS(c, 4, R32(c.esp + 0x24u));  // 00209CFC movss xmm4, dword ptr [esp+0x24]
    if (fa > fb) {  // 00209D02 jbe 0x00209E15
        LoadSS(c, 0, R32(0x83EB24u));  // 00209D08 movss xmm0, dword ptr [0x0083EB24]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00209D10 mulss xmm4, xmm1
        fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
        W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 00209D17 movss [esp+0x1C], xmm4
        if (fa > fb) {  // 00209D1D jbe 0x00209D73
            c.xmm[2] = c.xmm[4];  // 00209D1F movaps xmm2, xmm4
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00209D22 mulss xmm2, xmm4
            c.xmm[0] = c.xmm[2];  // 00209D26 movaps xmm0, xmm2
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00209D29 mulss xmm0, xmm4
            c.xmm[1] = c.xmm[0];  // 00209D2D movaps xmm1, xmm0
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 00209D30 mulss xmm0, [0x0083EE9C]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00209D38 mulss xmm1, xmm2
            c.xmm[3] = c.xmm[1];  // 00209D3C movaps xmm3, xmm1
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 00209D3F mulss xmm1, [0x0083EE98]
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00209D47 mulss xmm3, xmm2
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 00209D4B mulss xmm3, [0x0083EE94]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00209D53 addss xmm1, xmm3
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00209D57 addss xmm0, xmm1
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00209D5B addss xmm0, xmm4
            c.xmm[4] = c.xmm[0];  // 00209D5F movaps xmm4, xmm0
            LoadSS(c, 0, R32(0x83ED0Cu));  // 00209D62 movss xmm0, dword ptr [0x0083ED0C]
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 00209D6A subss xmm0, xmm4
            goto loc_00209F05;  // 00209D6E jmp 0x00209F05
        }
        x87_push(c, double(F(0x83EB20u)));  // 00209D73 fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00209D79 fsub [esp+0x1C]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00209D7D fmul [0x0083EB24]
        FstpF(c, c.esp + 0x2Cu);  // 00209D83 fstp [esp+0x2C]
        x87_push(c, double(F(c.esp + 0x2Cu)));  // 00209D87 fld [esp+0x2C]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00209D8B fabs
        FstpF(c, c.esp + 0x2Cu);  // 00209D8D fstp [esp+0x2C]
        x87_push(c, double(F(c.esp + 0x2Cu)));  // 00209D91 fld [esp+0x2C]
        FstpF(c, c.esp + 0x2Cu);  // 00209D95 fstp [esp+0x2C]
        x87_push(c, double(F(c.esp + 0x2Cu)));  // 00209D99 fld [esp+0x2C]
        CallAt(c, 0x0033ACF4, 0x00209DA2);  // 00209D9D call 0x0033ACF4
        FstpF(c, c.esp + 0x2Cu);  // 00209DA2 fstp [esp+0x2C]
        x87_push(c, double(F(c.esp + 0x2Cu)));  // 00209DA6 fld [esp+0x2C]
        FstpF(c, c.esp + 0x1Cu);  // 00209DAA fstp [esp+0x1C]
        LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00209DAE movss xmm2, dword ptr [esp+0x1C]
        c.xmm[3] = c.xmm[2];  // 00209DB4 movaps xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00209DB7 mulss xmm3, xmm2
        c.xmm[0] = c.xmm[3];  // 00209DBB movaps xmm0, xmm3
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00209DBE mulss xmm0, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 00209DC2 mulss xmm2, [0x0083EBA8]
        c.xmm[1] = c.xmm[0];  // 00209DCA movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 00209DCD mulss xmm0, [0x0083EE90]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00209DD5 mulss xmm1, xmm3
        c.xmm[4] = c.xmm[1];  // 00209DD9 movaps xmm4, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 00209DDC mulss xmm1, [0x0083ED2C]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00209DE4 mulss xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 00209DE8 mulss xmm4, [0x0083EE8C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00209DF0 subss xmm4, xmm1
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00209DF4 subss xmm4, xmm0
        LoadSS(c, 0, R32(0x83ED0Cu));  // 00209DF8 movss xmm0, dword ptr [0x0083ED0C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 00209E00 subss xmm4, xmm2
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 00209E04 addss xmm4, [0x0083EE88]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 00209E0C subss xmm0, xmm4
        goto loc_00209F05;  // 00209E10 jmp 0x00209F05
    }
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00209E15 mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00209E19 movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 00209E24 movss [esp+0x1C], xmm4
    if (fa > fb) {  // 00209E2A jbe 0x00209E71
        c.xmm[2] = c.xmm[4];  // 00209E2C movaps xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00209E2F mulss xmm2, xmm4
        c.xmm[0] = c.xmm[2];  // 00209E33 movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00209E36 mulss xmm0, xmm4
        c.xmm[1] = c.xmm[0];  // 00209E3A movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 00209E3D mulss xmm0, [0x0083EE9C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00209E45 mulss xmm1, xmm2
        c.xmm[3] = c.xmm[1];  // 00209E49 movaps xmm3, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 00209E4C mulss xmm1, [0x0083EE98]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00209E54 mulss xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 00209E58 mulss xmm3, [0x0083EE94]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00209E60 addss xmm1, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00209E64 addss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00209E68 addss xmm0, xmm4
        goto loc_00209F05;  // 00209E6C jmp 0x00209F05
    }
    x87_push(c, double(F(0x83EB20u)));  // 00209E71 fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00209E77 fsub [esp+0x1C]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00209E7B fmul [0x0083EB24]
    FstpF(c, c.esp + 0x2Cu);  // 00209E81 fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00209E85 fld [esp+0x2C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00209E89 fabs
    FstpF(c, c.esp + 0x2Cu);  // 00209E8B fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00209E8F fld [esp+0x2C]
    FstpF(c, c.esp + 0x2Cu);  // 00209E93 fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00209E97 fld [esp+0x2C]
    CallAt(c, 0x0033ACF4, 0x00209EA0);  // 00209E9B call 0x0033ACF4
    FstpF(c, c.esp + 0x2Cu);  // 00209EA0 fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00209EA4 fld [esp+0x2C]
    FstpF(c, c.esp + 0x1Cu);  // 00209EA8 fstp [esp+0x1C]
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00209EAC movss xmm2, dword ptr [esp+0x1C]
    c.xmm[3] = c.xmm[2];  // 00209EB2 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00209EB5 mulss xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 00209EB9 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00209EBC mulss xmm0, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 00209EC0 mulss xmm2, [0x0083EBA8]
    c.xmm[1] = c.xmm[0];  // 00209EC8 movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 00209ECB mulss xmm0, [0x0083EE90]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00209ED3 mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 00209ED7 movaps xmm4, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 00209EDA mulss xmm1, [0x0083ED2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00209EE2 mulss xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 00209EE6 mulss xmm4, [0x0083EE8C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00209EEE subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00209EF2 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 00209EF6 subss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 00209EFA addss xmm4, [0x0083EE88]
    c.xmm[0] = c.xmm[4];  // 00209F02 movaps xmm0, xmm4
loc_00209F05:
    c.xmm[1] = X86Xmm{};  // 00209F05 xorps xmm1, xmm1
    if (c.xmm[1].f[0] > F(c.esp + 0x30u)) {  // 00209F0D jbe 0x00209F1E
        LoadSS(c, 2, R32(0x83ED00u));  // 00209F0F movss xmm2, dword ptr [0x0083ED00]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00209F17 subss xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 00209F1B movaps xmm0, xmm2
    }
    if (!(c.xmm[1].f[0] > F(c.esp + 0x34u))) goto loc_00209F2C;  // 00209F23 jbe 0x00209F2C
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00209F25 subss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 00209F29 movaps xmm0, xmm1
loc_00209F2C:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EFA4u));  // 00209F2C mulss xmm0, [0x0083EFA4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x50u);  // 00209F34 subss xmm0, [esi+0x50]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 00209F39 mulss xmm0, [0x0083EBD8]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00209F41 movss xmm1, dword ptr [esp+0x14]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 00209F47 movss xmm2, dword ptr [esp+0x18]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00209F4D cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 00209F51 and ecx, 0xFFFF
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00209F5A cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 00209F5E mulss xmm0, [0x0083EBD4]
    if (fa > fb) {  // 00209F66 jbe 0x00209F7D
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00209F8D;  // 00209F6B jbe 0x00209F8D
        if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_00209F87;  // 00209F70 jnbe 0x00209F87
        c.eax = c.edi;  // 00209F72 mov eax, edi
        c.edi = Pop(c);  // 00209F74 pop edi
        c.esi = Pop(c);  // 00209F75 pop esi
        c.ebx = Pop(c);  // 00209F76 pop ebx
        c.esp = c.ebp;  // 00209F77 mov esp, ebp
        c.ebp = Pop(c);  // 00209F79 pop ebp
        return Ret(c, 0x8);  // 00209F7A ret 0x08
    }
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_00209F87;  // 00209F80 jnbe 0x00209F87
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_00209F8D;  // 00209F85 jbe 0x00209F8D
loc_00209F87:
    c.edi = c.edi - 0x3E8u;  // 00209F87 sub edi, 0x3E8
loc_00209F8D:
    c.eax = c.edi;  // 00209F8D mov eax, edi
    c.edi = Pop(c);  // 00209F8F pop edi
    c.esi = Pop(c);  // 00209F90 pop esi
    c.ebx = Pop(c);  // 00209F91 pop ebx
    c.esp = c.ebp;  // 00209F92 mov esp, ebp
    c.ebp = Pop(c);  // 00209F94 pop ebp
    return Ret(c, 0x8);  // 00209F95 ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0020C040) { decomp::Path_TraceAhead(ctx); }
DECOMP_FUNC(00212A20) { decomp::Actor_MoveOutOfTheWay(ctx); }
DECOMP_FUNC(002097B0) { decomp::Actor_ScoreEnemy(ctx); }
