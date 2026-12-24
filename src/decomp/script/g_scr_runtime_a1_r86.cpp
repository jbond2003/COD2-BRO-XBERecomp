// script / g_scr_runtime, agent 1 round 86: the frame's run of the script threads, which notes the time stamp at its
// start and end, drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses as the
// game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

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

// Scr_RunThreads (0030B9E0): (esi the thread lists, stack the frame's time; ret 4) a pending restart or load noted first (0x95F508, 0x95F509: the wait list 0x8DD1D8 cleared); with a time other than 0: the start's time stamp kept (0x927318), every running thread (list +4) resumed (Scr_ResumeThread) or, when done (flag 8), removed, and the threads each one starts (+0x858) run at once, up to 64 deep, done ones freed; the end's time stamp kept (0x9270C8), the threads waiting in the second list (+0x14) moved back to the first with their flag 0x800 cleared; then the pending load (the interface's +0x88C, G_FreeAllCodNotes) and restart (the info strings made again, debug drawing shut down, 0x929C00 set, CheckReloadStatus) carried out
void Scr_RunThreads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F508u)));  // 0030B9E0 mov al, byte ptr [0x0095F508]
    c.esp = c.esp - 0x110u;  // 0030B9E5 sub esp, 0x110
    Push(c, c.ebx);  // 0030B9EB push ebx
    c.ebx = 0u;  // 0030B9EC xor ebx, ebx
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) {  // 0030B9F0 jnz 0x0030B9FA
        if (uint32_t(R8(0x95F509u)) == (c.ebx & 0xFF)) goto loc_0030BA04;  // 0030B9F8 jz 0x0030BA04
    }
    Push(c, 0x8DD1D8u);  // 0030B9FA push 0x8DD1D8
    CallAt(c, 0x002FC2A0, 0x0030BA04);  // 0030B9FF call 0x002FC2A0
loc_0030BA04:
    LoadSS(c, 0, R32(c.esp + 0x118u));  // 0030BA04 movss xmm0, dword ptr [esp+0x118]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0030BA14 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x10u, c.ebx);  // 0030BA18 mov [esp+0x10], ebx
    if (!EvenParity(ua & ub)) goto loc_0030BD26;  // 0030BA1C jnp 0x0030BD26
    Push(c, c.ebp);  // 0030BA22 push ebp
    Push(c, c.edi);  // 0030BA23 push edi
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 0030BA24 rdtsc
    W32(c.esp + 0x14u, c.eax);  // 0030BA26 mov [esp+0x14], eax
    W32(c.esp + 0xCu, c.edx);  // 0030BA2A mov [esp+0x0C], edx
    c.edx = R32(c.esp + 0x14u);  // 0030BA2E mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0xCu);  // 0030BA32 mov ecx, [esp+0x0C]
    c.eax = 0u;  // 0030BA36 xor eax, eax
    c.edi = 0u;  // 0030BA38 xor edi, edi
    c.eax = c.eax | c.edx;  // 0030BA3A or eax, edx
    c.ecx = c.ecx | c.edi;  // 0030BA3C or ecx, edi
    Push(c, c.esi);  // 0030BA3E push esi
    W32(0x927318u, c.eax);  // 0030BA3F mov [0x00927318], eax
    W32(0x92731Cu, c.ecx);  // 0030BA44 mov [0x0092731C], ecx
    W32(c.esi + 0x858u, c.ebx);  // 0030BA4A mov [esi+0x858], ebx
    CallAt(c, 0x002FDFF0, 0x0030BA55);  // 0030BA50 call 0x002FDFF0
    c.ebx = 0x8FEBA0u;  // 0030BA55 mov ebx, 0x8FEBA0
    CallAt(c, 0x002040A0, 0x0030BA5F);  // 0030BA5A call 0x002040A0
    c.eax = R32(c.esi + 0x4u);  // 0030BA5F mov eax, [esi+0x04]
    c.ebx = 0u;  // 0030BA62 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0xCu, c.eax);  // 0030BA66 mov [esp+0x0C], eax
    if (ua != ub) {  // 0030BA6A jz 0x0030BA74
        c.ebp = R32(c.eax);  // 0030BA6C mov ebp, [eax]
        W32(c.esp + 0x10u, c.ebp);  // 0030BA6E mov [esp+0x10], ebp
        goto loc_0030BA7A;  // 0030BA72 jmp 0x0030BA7A
    }
    W32(c.esp + 0x10u, c.ebx);  // 0030BA74 mov [esp+0x10], ebx
    c.ebp = c.ebx;  // 0030BA78 mov ebp, ebx
loc_0030BA7A:
    c.ecx = c.esi + 0x8u;  // 0030BA7A lea ecx, [esi+0x08]
    if (c.eax == c.ecx) goto loc_0030BC51;  // 0030BA7F jz 0x0030BC51
    if (c.ebp == c.ebx) goto loc_0030BC51;  // 0030BA87 jz 0x0030BC51
    goto loc_0030BA93;  // 0030BA8D jmp 0x0030BA93
loc_0030BA8F:
    c.eax = R32(c.esp + 0xCu);  // 0030BA8F mov eax, [esp+0x0C]
loc_0030BA93:
    c.edi = c.eax;  // 0030BA93 mov edi, eax
    W32(c.esp + 0x14u, c.edi);  // 0030BA95 mov [esp+0x14], edi
    CallAt(c, 0x002FE100, 0x0030BA9E);  // 0030BA99 call 0x002FE100
    if (c.ebp != c.ebx) {  // 0030BAA0 jz 0x0030BAAF
        c.eax = R32(c.ebp);  // 0030BAA2 mov eax, [ebp]
        W32(c.esp + 0xCu, c.ebp);  // 0030BAA5 mov [esp+0x0C], ebp
        W32(c.esp + 0x10u, c.eax);  // 0030BAA9 mov [esp+0x10], eax
        c.ebp = c.eax;  // 0030BAAD mov ebp, eax
    }
    c.ecx = R32(c.edi + 0x10u);  // 0030BAAF mov ecx, [edi+0x10]
    c.ecx = c.ecx >> 3u;  // 0030BAB2 shr ecx, 0x03
    if (((c.ecx & 0xFF) & 0x1u) != 0) {  // 0030BAB8 jz 0x0030BAC8
        c.ecx = c.edi;  // 0030BABA mov ecx, edi
        c.eax = c.esi;  // 0030BABC mov eax, esi
        CallAt(c, 0x002FDF90, 0x0030BAC3);  // 0030BABE call 0x002FDF90
        goto loc_0030BC3D;  // 0030BAC3 jmp 0x0030BC3D
    }
    if (R32(c.esi + 0x858u) == c.ebx) goto loc_0030BC3D;  // 0030BACE jz 0x0030BC3D
    c.ebp = 0x1u;  // 0030BAD4 mov ebp, 0x01
    W32(c.esp + 0x1Cu, c.edi);  // 0030BAD9 mov [esp+0x1C], edi
    W32(c.esp + 0x18u, c.ebp);  // 0030BADD mov [esp+0x18], ebp
loc_0030BAE1:
    if (R32(c.esi + 0x858u) == c.ebx) goto loc_0030BB8D;  // 0030BAE7 jz 0x0030BB8D
    // 0030BAED lea ecx, [ecx] (filler)
loc_0030BAF0:
    c.edi = R32(c.esi + 0x858u);  // 0030BAF0 mov edi, [esi+0x858]
    c.eax = c.edi;  // 0030BAF6 mov eax, edi
    W32(c.esi + 0x858u, c.ebx);  // 0030BAF8 mov [esi+0x858], ebx
    CallAt(c, 0x002FE100, 0x0030BB03);  // 0030BAFE call 0x002FE100
    c.edx = R32(c.edi + 0x10u);  // 0030BB03 mov edx, [edi+0x10]
    c.edx = c.edx >> 3u;  // 0030BB06 shr edx, 0x03
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_0030BB5E;  // 0030BB0C jz 0x0030BB5E
    if (R32(c.esi + 0x854u) == c.edi) {  // 0030BB14 jnz 0x0030BB1C
        W32(c.esi + 0x854u, c.ebx);  // 0030BB16 mov [esi+0x854], ebx
    }
    c.eax = R32(c.edi + 0x10u);  // 0030BB1C mov eax, [edi+0x10]
    c.eax = c.eax >> 11u;  // 0030BB1F shr eax, 0x0B
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 0030BB24 jz 0x0030BB3A
        c.ecx = R32(c.edi);  // 0030BB26 mov ecx, [edi]
        c.edx = R32(c.edi + 0x4u);  // 0030BB28 mov edx, [edi+0x04]
        W32(c.ecx + 0x4u, c.edx);  // 0030BB2B mov [ecx+0x04], edx
        c.eax = R32(c.edi + 0x4u);  // 0030BB2E mov eax, [edi+0x04]
        c.ecx = R32(c.edi);  // 0030BB31 mov ecx, [edi]
        W32(c.eax, c.ecx);  // 0030BB33 mov [eax], ecx
        W32(c.esi + 0x10u, R32(c.esi + 0x10u) - 1u);  // 0030BB35 dec [esi+0x10]
        goto loc_0030BB4B;  // 0030BB38 jmp 0x0030BB4B
    }
    c.edx = R32(c.edi);  // 0030BB3A mov edx, [edi]
    c.eax = R32(c.edi + 0x4u);  // 0030BB3C mov eax, [edi+0x04]
    W32(c.edx + 0x4u, c.eax);  // 0030BB3F mov [edx+0x04], eax
    c.ecx = R32(c.edi + 0x4u);  // 0030BB42 mov ecx, [edi+0x04]
    c.edx = R32(c.edi);  // 0030BB45 mov edx, [edi]
    W32(c.ecx, c.edx);  // 0030BB47 mov [ecx], edx
    W32(c.esi, R32(c.esi) - 1u);  // 0030BB49 dec [esi]
loc_0030BB4B:
    CallAt(c, 0x002FC540, 0x0030BB50);  // 0030BB4B call 0x002FC540
    c.ecx = R32(0x95F488u);  // 0030BB50 mov ecx, [0x0095F488]
    Push(c, c.edi);  // 0030BB56 push edi
    CallAt(c, 0x00044910, 0x0030BB5C);  // 0030BB57 call 0x00044910
    goto loc_0030BB81;  // 0030BB5C jmp 0x0030BB81
loc_0030BB5E:
    if (R32(c.esi + 0x858u) != c.ebx) {  // 0030BB64 jz 0x0030BB7A
        if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_0030BB81;  // 0030BB69 jnl 0x0030BB81
        W32(c.esp + c.ebp * 4 + 0x1Cu, c.edi);  // 0030BB6B mov [esp+ebp*4+0x1C], edi
        c.ebp = R32(c.esp + 0x18u);  // 0030BB6F mov ebp, [esp+0x18]
        c.ebp = c.ebp + 1u;  // 0030BB73 inc ebp
        W32(c.esp + 0x18u, c.ebp);  // 0030BB74 mov [esp+0x18], ebp
        goto loc_0030BB81;  // 0030BB78 jmp 0x0030BB81
    }
    W32(c.edi + 0x10u, R32(c.edi + 0x10u) | 0x80u);  // 0030BB7A or dword ptr [edi+0x10], 0x80
loc_0030BB81:
    if (R32(c.esi + 0x858u) != c.ebx) goto loc_0030BAF0;  // 0030BB87 jnz 0x0030BAF0
loc_0030BB8D:
    c.ecx = 0u;  // 0030BB8D xor ecx, ecx
    c.eax = c.ebp - 0x1u;  // 0030BB8F lea eax, [ebp-0x01]
    SetLow8(c.ecx, (int32_t(c.eax) <= int32_t(c.ebx)) ? 1u : 0u);  // 0030BB94 setle cl
    c.ecx = c.ecx - 1u;  // 0030BB97 dec ecx
    c.ecx = c.ecx & c.eax;  // 0030BB98 and ecx, eax
    ua = c.ebp; ub = c.ebx;
    c.edi = R32(c.esp + c.ecx * 4 + 0x1Cu);  // 0030BB9C mov edi, [esp+ecx*4+0x1C]
    if (ua != ub) {  // 0030BBA0 jz 0x0030BBA8
        c.ebp = c.eax;  // 0030BBA2 mov ebp, eax
        W32(c.esp + 0x18u, c.ebp);  // 0030BBA4 mov [esp+0x18], ebp
    }
    c.eax = c.edi;  // 0030BBA8 mov eax, edi
    CallAt(c, 0x002FE100, 0x0030BBAF);  // 0030BBAA call 0x002FE100
    c.eax = R32(c.edi + 0x10u);  // 0030BBAF mov eax, [edi+0x10]
    c.eax = c.eax >> 3u;  // 0030BBB2 shr eax, 0x03
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_0030BC0A;  // 0030BBB7 jz 0x0030BC0A
    if (R32(c.esi + 0x854u) == c.edi) {  // 0030BBBF jnz 0x0030BBC7
        W32(c.esi + 0x854u, c.ebx);  // 0030BBC1 mov [esi+0x854], ebx
    }
    c.ecx = R32(c.edi + 0x10u);  // 0030BBC7 mov ecx, [edi+0x10]
    c.ecx = c.ecx >> 11u;  // 0030BBCA shr ecx, 0x0B
    if (((c.ecx & 0xFF) & 0x1u) != 0) {  // 0030BBD0 jz 0x0030BBE6
        c.edx = R32(c.edi);  // 0030BBD2 mov edx, [edi]
        c.eax = R32(c.edi + 0x4u);  // 0030BBD4 mov eax, [edi+0x04]
        W32(c.edx + 0x4u, c.eax);  // 0030BBD7 mov [edx+0x04], eax
        c.ecx = R32(c.edi + 0x4u);  // 0030BBDA mov ecx, [edi+0x04]
        c.edx = R32(c.edi);  // 0030BBDD mov edx, [edi]
        W32(c.ecx, c.edx);  // 0030BBDF mov [ecx], edx
        W32(c.esi + 0x10u, R32(c.esi + 0x10u) - 1u);  // 0030BBE1 dec [esi+0x10]
        goto loc_0030BBF7;  // 0030BBE4 jmp 0x0030BBF7
    }
    c.eax = R32(c.edi);  // 0030BBE6 mov eax, [edi]
    c.ecx = R32(c.edi + 0x4u);  // 0030BBE8 mov ecx, [edi+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 0030BBEB mov [eax+0x04], ecx
    c.eax = R32(c.edi);  // 0030BBEE mov eax, [edi]
    c.edx = R32(c.edi + 0x4u);  // 0030BBF0 mov edx, [edi+0x04]
    W32(c.edx, c.eax);  // 0030BBF3 mov [edx], eax
    W32(c.esi, R32(c.esi) - 1u);  // 0030BBF5 dec [esi]
loc_0030BBF7:
    CallAt(c, 0x002FC540, 0x0030BBFC);  // 0030BBF7 call 0x002FC540
    c.ecx = R32(0x95F488u);  // 0030BBFC mov ecx, [0x0095F488]
    Push(c, c.edi);  // 0030BC02 push edi
    CallAt(c, 0x00044910, 0x0030BC08);  // 0030BC03 call 0x00044910
    goto loc_0030BC2D;  // 0030BC08 jmp 0x0030BC2D
loc_0030BC0A:
    if (R32(c.esi + 0x858u) != c.ebx) {  // 0030BC10 jz 0x0030BC26
        if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_0030BC2D;  // 0030BC15 jnl 0x0030BC2D
        W32(c.esp + c.ebp * 4 + 0x1Cu, c.edi);  // 0030BC17 mov [esp+ebp*4+0x1C], edi
        c.ebp = R32(c.esp + 0x18u);  // 0030BC1B mov ebp, [esp+0x18]
        c.ebp = c.ebp + 1u;  // 0030BC1F inc ebp
        W32(c.esp + 0x18u, c.ebp);  // 0030BC20 mov [esp+0x18], ebp
        goto loc_0030BC2D;  // 0030BC24 jmp 0x0030BC2D
    }
    W32(c.edi + 0x10u, R32(c.edi + 0x10u) | 0x80u);  // 0030BC26 or dword ptr [edi+0x10], 0x80
loc_0030BC2D:
    if (c.ebp != c.ebx) goto loc_0030BAE1;  // 0030BC2F jnz 0x0030BAE1
    c.ebp = R32(c.esp + 0x10u);  // 0030BC35 mov ebp, [esp+0x10]
    c.edi = R32(c.esp + 0x14u);  // 0030BC39 mov edi, [esp+0x14]
loc_0030BC3D:
    c.ecx = R32(c.edi + 0x10u);  // 0030BC3D mov ecx, [edi+0x10]
    c.ecx = c.ecx | 0x80u;  // 0030BC40 or ecx, 0x80
    ua = c.ebp; ub = c.ebx;
    W32(c.edi + 0x10u, c.ecx);  // 0030BC48 mov [edi+0x10], ecx
    if (ua != ub) goto loc_0030BA8F;  // 0030BC4B jnz 0x0030BA8F
loc_0030BC51:
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 0030BC51 rdtsc
    W32(c.esp + 0xCu, c.eax);  // 0030BC53 mov [esp+0x0C], eax
    W32(c.esp + 0x14u, c.edx);  // 0030BC57 mov [esp+0x14], edx
    c.eax = R32(c.esp + 0xCu);  // 0030BC5B mov eax, [esp+0x0C]
    c.edx = R32(c.esp + 0x14u);  // 0030BC5F mov edx, [esp+0x14]
    c.ecx = 0u;  // 0030BC63 xor ecx, ecx
    c.ecx = c.ecx | c.eax;  // 0030BC65 or ecx, eax
    c.eax = R32(c.esi + 0x14u);  // 0030BC67 mov eax, [esi+0x14]
    c.edi = 0u;  // 0030BC6A xor edi, edi
    W32(0x9270C8u, c.ecx);  // 0030BC6C mov [0x009270C8], ecx
    c.edx = c.edx | c.edi;  // 0030BC72 or edx, edi
    c.ecx = c.esi + 0x18u;  // 0030BC74 lea ecx, [esi+0x18]
    ua = c.eax; ub = c.ecx;
    W32(0x9270CCu, c.edx);  // 0030BC79 mov [0x009270CC], edx
    if (ua == ub) goto loc_0030BCC3;  // 0030BC7F jz 0x0030BCC3
    c.edx = 0xFFFFF7FFu;  // 0030BC81 mov edx, 0xFFFFF7FF
loc_0030BC86:
    c.eax = R32(c.esi + 0x1Cu);  // 0030BC86 mov eax, [esi+0x1C]
    c.ecx = c.esi + 0x14u;  // 0030BC89 lea ecx, [esi+0x14]
    if (c.eax == c.ecx) {  // 0030BC8E jnz 0x0030BC94
        c.eax = 0u;  // 0030BC90 xor eax, eax
        goto loc_0030BCA1;  // 0030BC92 jmp 0x0030BCA1
    }
    c.ecx = R32(c.eax + 0x4u);  // 0030BC94 mov ecx, [eax+0x04]
    W32(c.esi + 0x1Cu, c.ecx);  // 0030BC97 mov [esi+0x1C], ecx
    c.edi = R32(c.eax);  // 0030BC9A mov edi, [eax]
    W32(c.ecx, c.edi);  // 0030BC9C mov [ecx], edi
    W32(c.esi + 0x10u, R32(c.esi + 0x10u) - 1u);  // 0030BC9E dec [esi+0x10]
loc_0030BCA1:
    c.ecx = c.esi + 0x8u;  // 0030BCA1 lea ecx, [esi+0x08]
    W32(c.eax, c.ecx);  // 0030BCA4 mov [eax], ecx
    c.ecx = R32(c.esi + 0xCu);  // 0030BCA6 mov ecx, [esi+0x0C]
    W32(c.eax + 0x4u, c.ecx);  // 0030BCA9 mov [eax+0x04], ecx
    W32(c.ecx, c.eax);  // 0030BCAC mov [ecx], eax
    c.ebp = R32(c.esi);  // 0030BCAE mov ebp, [esi]
    W32(c.esi + 0xCu, c.eax);  // 0030BCB0 mov [esi+0x0C], eax
    c.ebp = c.ebp + 1u;  // 0030BCB3 inc ebp
    W32(c.esi, c.ebp);  // 0030BCB4 mov [esi], ebp
    W32(c.eax + 0x10u, R32(c.eax + 0x10u) & c.edx);  // 0030BCB6 and [eax+0x10], edx
    c.ecx = R32(c.esi + 0x14u);  // 0030BCB9 mov ecx, [esi+0x14]
    c.eax = c.esi + 0x18u;  // 0030BCBC lea eax, [esi+0x18]
    if (c.ecx != c.eax) goto loc_0030BC86;  // 0030BCC1 jnz 0x0030BC86
loc_0030BCC3:
    ua = uint32_t(R8(0x95F508u)); ub = (c.ebx & 0xFF);
    c.edi = Pop(c);  // 0030BCC9 pop edi
    c.ebp = Pop(c);  // 0030BCCA pop ebp
    if (ua == ub) {  // 0030BCCB jnz 0x0030BCD5
        if (uint32_t(R8(0x95F509u)) == (c.ebx & 0xFF)) goto loc_0030BD26;  // 0030BCD3 jz 0x0030BD26
    }
    c.eax = R32(0x95F49Cu);  // 0030BCD5 mov eax, [0x0095F49C]
    ua = c.eax; ub = c.ebx;
    W8(0x95F509u, uint8_t((c.ebx & 0xFF)));  // 0030BCDC mov byte ptr [0x0095F509], bl
    if (ua != ub) {  // 0030BCE2 jz 0x0030BCEA
        CallAt(c, R32(c.eax + 0x88Cu), 0x0030BCEA);  // 0030BCE4 call [eax+0x88C]
    }
    CallAt(c, 0x002C4070, 0x0030BCEF);  // 0030BCEA call 0x002C4070
    if (uint32_t(R8(0x95F508u)) == (c.ebx & 0xFF)) goto loc_0030BD26;  // 0030BCF5 jz 0x0030BD26
    Push(c, 0x1u);  // 0030BCF7 push 0x01
    W8(0x95F508u, uint8_t((c.ebx & 0xFF)));  // 0030BCF9 mov byte ptr [0x0095F508], bl
    CallAt(c, 0x002AB560, 0x0030BD04);  // 0030BCFF call 0x002AB560
    c.esp = c.esp + 0x4u;  // 0030BD04 add esp, 0x04
    CallAt(c, 0x002B2E80, 0x0030BD0C);  // 0030BD07 call 0x002B2E80
    c.ecx = R32(0x93FCF0u);  // 0030BD0C mov ecx, [0x0093FCF0]
    ua = R32(c.ecx + 0x20u); ub = c.ebx;
    W32(0x929C00u, 0x1u);  // 0030BD15 mov dword ptr [0x00929C00], 0x01
    if (ua != ub) goto loc_0030BD26;  // 0030BD1F jnz 0x0030BD26
    CallAt(c, 0x002F3DE0, 0x0030BD26);  // 0030BD21 call 0x002F3DE0
loc_0030BD26:
    c.ebx = Pop(c);  // 0030BD26 pop ebx
    c.esp = c.esp + 0x110u;  // 0030BD27 add esp, 0x110
    return Ret(c, 0x4);  // 0030BD2D ret 0x04
}
}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030B9E0) { decomp::Scr_RunThreads(ctx); }
