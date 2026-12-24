// sound / snd, agent 2 round 51: DirectSound set up, voices, streams and bank loading
// (functions dropped in earlier rounds because they drive the host's sound, device, files or memory; checked with every
// such call stood in). Drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line
// keeps the instruction it comes from): the same registers, pushes and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// repe cmpsw (ecx not 0): words at esi and edi compared up to the first that differ; whether all were equal
inline bool RepeCmpsw(X86Context& c) {
    const uint32_t d = c.df ? 0xFFFFFFFEu : 2u;
    bool same = true;
    while (same && c.ecx) {
        same = R16(c.esi) == R16(c.edi);
        c.esi += d, c.edi += d, c.ecx--;
    }
    return same;
}

// SndSys_Init (000C3850): (memory size) once (0x90A890): the voice pools (SndVoice_AllocPools), the two handle pools (HandlePool_Init), the master volumes and mix state set to 1 and 0, DirectSound (SndSys_InitDirectSound), then the first SndSys_Update
void SndSys_Init(X86Context& c) {
    c.eax = R32(0x90A890u);  // 000C3850 mov eax, [0x0090A890]
    if (c.eax != 0) goto loc_000C399B;  // 000C3857 jnz 0x000C399B
    c.eax = R32(0x90A894u);  // 000C385D mov eax, [0x0090A894]
    c.ecx = R32(c.esp + 0x4u);  // 000C3862 mov ecx, [esp+0x04]
    Push(c, 0x0u);  // 000C3866 push 0x00
    W32(0x90A898u, c.eax);  // 000C3868 mov [0x0090A898], eax
    W32(0x90A894u, 0x0u);  // 000C386D mov dword ptr [0x0090A894], 0x00
    W32(0x90A890u, c.ecx);  // 000C3877 mov [0x0090A890], ecx
    CallAt(c, 0x000C35A0, 0x000C3882);  // 000C387D call 0x000C35A0
    c.esp = c.esp + 0x4u;  // 000C3882 add esp, 0x04
    if (int32_t(c.eax) < 0) goto loc_000C399B;  // 000C3887 jl 0x000C399B
    c.eax = R32(0x7CE5B8u);  // 000C388D mov eax, [0x007CE5B8]
    c.edx = R32(0x90A89Cu);  // 000C3892 mov edx, [0x0090A89C]
    W32(c.edx, c.eax);  // 000C3898 mov [edx], eax
    c.ecx = R32(0x7CE5BCu);  // 000C389A mov ecx, [0x007CE5BC]
    W32(c.edx + 0x4u, c.ecx);  // 000C38A0 mov [edx+0x04], ecx
    c.eax = R32(0x7CE5C0u);  // 000C38A3 mov eax, [0x007CE5C0]
    W32(c.edx + 0x8u, c.eax);  // 000C38A8 mov [edx+0x08], eax
    c.ecx = R32(0x7CE5C4u);  // 000C38AB mov ecx, [0x007CE5C4]
    W32(c.edx + 0xCu, c.ecx);  // 000C38B1 mov [edx+0x0C], ecx
    c.eax = R32(0x7CE5A8u);  // 000C38B4 mov eax, [0x007CE5A8]
    c.edx = R32(0x90A8A0u);  // 000C38B9 mov edx, [0x0090A8A0]
    W32(c.edx, c.eax);  // 000C38BF mov [edx], eax
    c.ecx = R32(0x7CE5ACu);  // 000C38C1 mov ecx, [0x007CE5AC]
    W32(c.edx + 0x4u, c.ecx);  // 000C38C7 mov [edx+0x04], ecx
    c.eax = R32(0x7CE5B0u);  // 000C38CA mov eax, [0x007CE5B0]
    W32(c.edx + 0x8u, c.eax);  // 000C38CF mov [edx+0x08], eax
    c.ecx = R32(0x7CE5B4u);  // 000C38D2 mov ecx, [0x007CE5B4]
    Push(c, c.esi);  // 000C38D8 push esi
    W32(c.edx + 0xCu, c.ecx);  // 000C38D9 mov [edx+0x0C], ecx
    c.edx = R32(0x8BD654u);  // 000C38DC mov edx, [0x008BD654]
    c.eax = R32(0x90A8DCu);  // 000C38E2 mov eax, [0x0090A8DC]
    Push(c, 0xCu);  // 000C38E7 push 0x0C
    Push(c, c.edx);  // 000C38E9 push edx
    Push(c, c.eax);  // 000C38EA push eax
    Push(c, 0x90A8B4u);  // 000C38EB push 0x90A8B4
    CallAt(c, 0x000CB390, 0x000C38F5);  // 000C38F0 call 0x000CB390
    c.ecx = R32(0x8BD658u);  // 000C38F5 mov ecx, [0x008BD658]
    c.edx = R32(0x90A90Cu);  // 000C38FB mov edx, [0x0090A90C]
    Push(c, 0xCu);  // 000C3901 push 0x0C
    Push(c, c.ecx);  // 000C3903 push ecx
    Push(c, c.edx);  // 000C3904 push edx
    Push(c, 0x90A8E4u);  // 000C3905 push 0x90A8E4
    CallAt(c, 0x000CB390, 0x000C390F);  // 000C390A call 0x000CB390
    c.esp = c.esp + 0x20u;  // 000C390F add esp, 0x20
    CallAt(c, 0x000C63A0, 0x000C3917);  // 000C3912 call 0x000C63A0
    c.esi = c.eax;  // 000C3917 mov esi, eax
    CallAt(c, 0x000C6390, 0x000C391E);  // 000C3919 call 0x000C6390
    c.xmm[0] = X86Xmm{};  // 000C391E xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 000C3921 movss xmm1, dword ptr [0x0083EB20]
    W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 000C3929 movss [esi+0x08], xmm1
    W32(c.esi + 0xCu, c.xmm[1].u[0]);  // 000C392E movss [esi+0x0C], xmm1
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 000C3933 movss [esi+0x18], xmm0
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 000C3938 movss [esi+0x1C], xmm0
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 000C393D movss [eax+0x08], xmm1
    W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 000C3942 movss [eax+0x0C], xmm1
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 000C3947 movss [eax+0x18], xmm0
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 000C394C movss [eax+0x1C], xmm0
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 000C3951 movss [eax+0x54], xmm0
    W32(c.eax + 0x58u, c.xmm[0].u[0]);  // 000C3956 movss [eax+0x58], xmm0
    W32(c.eax + 0x5Cu, c.xmm[0].u[0]);  // 000C395B movss [eax+0x5C], xmm0
    W32(c.eax + 0xC0u, c.xmm[0].u[0]);  // 000C3960 movss [eax+0xC0], xmm0
    W32(c.eax + 0xC4u, c.xmm[0].u[0]);  // 000C3968 movss [eax+0xC4], xmm0
    W32(c.eax + 0xC8u, c.xmm[1].u[0]);  // 000C3970 movss [eax+0xC8], xmm1
    W32(c.eax + 0xCCu, c.xmm[0].u[0]);  // 000C3978 movss [eax+0xCC], xmm0
    W32(c.eax + 0xD0u, c.xmm[1].u[0]);  // 000C3980 movss [eax+0xD0], xmm1
    W32(c.eax + 0xD4u, c.xmm[0].u[0]);  // 000C3988 movss [eax+0xD4], xmm0
    CallAt(c, 0x000C7490, 0x000C3995);  // 000C3990 call 0x000C7490
    c.esi = Pop(c);  // 000C3995 pop esi
    return Jump(c, 0x000C3700);  // 000C3996 jmp 0x000C3700
loc_000C399B:
    return Ret(c);  // 000C399B ret
}

// SndVoice_Create (000C3D00): (sound id, a 2D flag) the id's bank entry, a voice handle (HandlePool_Alloc), its 0xF8-byte voice cleared and filled: length in ms from the sample count and rate, streamed sounds (flag 1) with their priority and range, others with a hardware slot (SndHw_AllocSlot; none and no flag gives the handle back), the entry's own parameters, and volume and pitch 1; returns the handle or -1
void SndVoice_Create(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 000C3D00 sub esp, 0x08
    Push(c, c.ebx);  // 000C3D03 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 000C3D04 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 000C3D08 push ebp
    Push(c, c.ebx);  // 000C3D09 push ebx
    CallAt(c, 0x000C58B0, 0x000C3D0F);  // 000C3D0A call 0x000C58B0
    c.ebp = c.eax;  // 000C3D0F mov ebp, eax
    c.esp = c.esp + 0x4u;  // 000C3D11 add esp, 0x04
    if (c.ebp == 0) {  // 000C3D16 jnz 0x000C3D21
        c.ebp = Pop(c);  // 000C3D18 pop ebp
        c.eax = c.eax | 0xFFFFFFFFu;  // 000C3D19 or eax, 0xFFFFFFFF
        c.ebx = Pop(c);  // 000C3D1C pop ebx
        c.esp = c.esp + 0x8u;  // 000C3D1D add esp, 0x08
        return Ret(c);  // 000C3D20 ret
    }
    Push(c, c.esi);  // 000C3D21 push esi
    Push(c, 0x90A8B4u);  // 000C3D22 push 0x90A8B4
    CallAt(c, 0x000CB510, 0x000C3D2C);  // 000C3D27 call 0x000CB510
    Push(c, c.eax);  // 000C3D2C push eax
    Push(c, 0x90A8B4u);  // 000C3D2D push 0x90A8B4
    W32(c.esp + 0x18u, c.eax);  // 000C3D32 mov [esp+0x18], eax
    CallAt(c, 0x000CB440, 0x000C3D3B);  // 000C3D36 call 0x000CB440
    c.edx = c.edx | 0xFFFFFFFFu;  // 000C3D3B or edx, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 000C3D3E add esp, 0x0C
    if (c.eax != c.edx) {  // 000C3D43 jz 0x000C3D57
        c.ecx = R32(0x90A8E0u);  // 000C3D45 mov ecx, [0x0090A8E0]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C3D4B imul eax, eax, 0xF8
        c.eax = c.eax + c.ecx;  // 000C3D51 add eax, ecx
        ua = c.eax;
        c.esi = c.eax;  // 000C3D53 mov esi, eax
        if (ua != 0) goto loc_000C3D60;  // 000C3D55 jnz 0x000C3D60
    }
    c.esi = Pop(c);  // 000C3D57 pop esi
    c.ebp = Pop(c);  // 000C3D58 pop ebp
    c.eax = c.edx;  // 000C3D59 mov eax, edx
    c.ebx = Pop(c);  // 000C3D5B pop ebx
    c.esp = c.esp + 0x8u;  // 000C3D5C add esp, 0x08
    return Ret(c);  // 000C3D5F ret
loc_000C3D60:
    Push(c, c.edi);  // 000C3D60 push edi
    c.eax = 0u;  // 000C3D61 xor eax, eax
    c.ecx = 0x3Eu;  // 000C3D63 mov ecx, 0x3E
    c.edi = c.esi;  // 000C3D68 mov edi, esi
    x86_rep_stos(c, kernel::g_base, 4);  // 000C3D6A rep stosd
    W32(c.esi + 0xC8u, c.ebx);  // 000C3D6C mov [esi+0xC8], ebx
    W16(c.esi + 0xD0u, uint16_t((c.edx & 0xFFFF)));  // 000C3D72 mov word ptr [esi+0xD0], dx
    W8(c.esi + 0xD4u, uint8_t(0x1u));  // 000C3D79 mov byte ptr [esi+0xD4], 0x01
    W32(c.esi + 0xCCu, c.edx);  // 000C3D80 mov [esi+0xCC], edx
    SetLow16(c.ecx, uint32_t(R16(c.ebp + 0x20u)));  // 000C3D86 mov cx, word ptr [ebp+0x20]
    if ((c.ecx & 0xFFFF) != 0) {  // 000C3D8D jz 0x000C3DB4
        c.eax = R32(c.ebp + 0xCu);  // 000C3D8F mov eax, [ebp+0x0C]
        c.edx = 0x3E8u;  // 000C3D92 mov edx, 0x3E8
        { const uint64_t p = uint64_t(c.eax) * c.edx; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 000C3D97 mul edx
        c.edi = c.eax;  // 000C3D99 mov edi, eax
        c.eax = c.edx;  // 000C3D9B mov eax, edx
        W32(c.esp + 0x14u, c.eax);  // 000C3D9D mov [esp+0x14], eax
        c.eax = (c.ecx & 0xFFFF);  // 000C3DA1 movzx eax, cx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000C3DA4 cdq
        Push(c, c.edx);  // 000C3DA5 push edx
        Push(c, c.eax);  // 000C3DA6 push eax
        c.eax = R32(c.esp + 0x1Cu);  // 000C3DA7 mov eax, [esp+0x1C]
        Push(c, c.eax);  // 000C3DAB push eax
        Push(c, c.edi);  // 000C3DAC push edi
        CallAt(c, 0x001F11B0, 0x000C3DB2);  // 000C3DAD call 0x001F11B0
        goto loc_000C3DB6;  // 000C3DB2 jmp 0x000C3DB6
    }
    c.eax = 0u;  // 000C3DB4 xor eax, eax
loc_000C3DB6:
    W32(c.esi + 0xE0u, c.eax);  // 000C3DB6 mov [esi+0xE0], eax
    if ((uint32_t(R8(c.ebp + 0x5u)) & 0x1u) != 0) {  // 000C3DC0 jz 0x000C3E0F
        c.eax = R32(c.esi + 0xCu);  // 000C3DC2 mov eax, [esi+0x0C]
        LoadSS(c, 0, R32(0x83EB98u));  // 000C3DC5 movss xmm0, dword ptr [0x0083EB98]
        c.ecx = R32(c.esi + 0x8u);  // 000C3DCD mov ecx, [esi+0x08]
        W32(c.esi + 0x74u, c.xmm[0].u[0]);  // 000C3DD0 movss [esi+0x74], xmm0
        LoadSS(c, 0, R32(0x83EE38u));  // 000C3DD5 movss xmm0, dword ptr [0x0083EE38]
        W32(c.esi + 0xCu, c.eax);  // 000C3DDD mov [esi+0x0C], eax
        c.eax = R32(c.esp + 0x20u);  // 000C3DE0 mov eax, [esp+0x20]
        c.ecx = c.ecx | 0x16000000u;  // 000C3DE4 or ecx, 0x16000000
        ua = c.eax;
        W32(c.esi + 0x78u, c.xmm[0].u[0]);  // 000C3DEC movss [esi+0x78], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 000C3DF1 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esi + 0x80u, c.xmm[0].u[0]);  // 000C3DF9 movss [esi+0x80], xmm0
        W32(c.esi + 0x8u, c.ecx);  // 000C3E01 mov [esi+0x08], ecx
        if (ua == 0) goto loc_000C3E58;  // 000C3E04 jz 0x000C3E58
        W8(c.esi + 0xD6u, uint8_t(uint32_t(R8(c.esi + 0xD6u)) | 0x40u));  // 000C3E06 or byte ptr [esi+0xD6], 0x40
        goto loc_000C3E58;  // 000C3E0D jmp 0x000C3E58
    }
    c.edi = R32(c.esp + 0x20u);  // 000C3E0F mov edi, [esp+0x20]
    c.ecx = R32(c.esp + 0x10u);  // 000C3E13 mov ecx, [esp+0x10]
    Push(c, c.edi);  // 000C3E17 push edi
    Push(c, c.ecx);  // 000C3E18 push ecx
    Push(c, c.ebx);  // 000C3E19 push ebx
    CallAt(c, 0x000C84B0, 0x000C3E1F);  // 000C3E1A call 0x000C84B0
    c.esp = c.esp + 0xCu;  // 000C3E1F add esp, 0x0C
    ua = (c.eax & 0xFFFF); ub = 0xFFFFu;
    W16(c.esi + 0xD0u, uint16_t((c.eax & 0xFFFF)));  // 000C3E26 mov word ptr [esi+0xD0], ax
    if (ua != ub) goto loc_000C3E50;  // 000C3E2D jnz 0x000C3E50
    if (c.edi != 0) goto loc_000C3E50;  // 000C3E31 jnz 0x000C3E50
    c.edx = R32(c.esp + 0x10u);  // 000C3E33 mov edx, [esp+0x10]
    Push(c, c.edx);  // 000C3E37 push edx
    Push(c, 0x90A8B4u);  // 000C3E38 push 0x90A8B4
    CallAt(c, 0x000CB580, 0x000C3E42);  // 000C3E3D call 0x000CB580
    c.esp = c.esp + 0x8u;  // 000C3E42 add esp, 0x08
    c.edi = Pop(c);  // 000C3E45 pop edi
    c.esi = Pop(c);  // 000C3E46 pop esi
    c.ebp = Pop(c);  // 000C3E47 pop ebp
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C3E48 or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 000C3E4B pop ebx
    c.esp = c.esp + 0x8u;  // 000C3E4C add esp, 0x08
    return Ret(c);  // 000C3E4F ret
loc_000C3E50:
    LoadSS(c, 0, R32(0x83EB20u));  // 000C3E50 movss xmm0, dword ptr [0x0083EB20]
loc_000C3E58:
    c.eax = R32(c.ebp + 0x14u);  // 000C3E58 mov eax, [ebp+0x14]
    if (c.eax != 0) {  // 000C3E5D jz 0x000C3E8E
        c.edx = R32(c.eax + 0x4u);  // 000C3E5F mov edx, [eax+0x04]
        c.ecx = c.eax + 0x8u;  // 000C3E62 lea ecx, [eax+0x08]
        c.eax = R32(c.eax);  // 000C3E65 mov eax, [eax]
        Push(c, c.ecx);  // 000C3E67 push ecx
        Push(c, c.edx);  // 000C3E68 push edx
        Push(c, c.eax);  // 000C3E69 push eax
        c.ecx = c.esi + 0x10u;  // 000C3E6A lea ecx, [esi+0x10]
        Push(c, c.ecx);  // 000C3E6D push ecx
        CallAt(c, 0x000C3B40, 0x000C3E73);  // 000C3E6E call 0x000C3B40
        c.edx = R32(c.ebp + 0x14u);  // 000C3E73 mov edx, [ebp+0x14]
        c.eax = R32(c.edx);  // 000C3E76 mov eax, [edx]
        c.ecx = R32(c.esi + 0x8u);  // 000C3E78 mov ecx, [esi+0x08]
        c.ecx = c.ecx | c.eax;  // 000C3E7B or ecx, eax
        c.eax = R32(c.esi + 0xCu);  // 000C3E7D mov eax, [esi+0x0C]
        W32(c.esi + 0x8u, c.ecx);  // 000C3E80 mov [esi+0x08], ecx
        c.ecx = R32(c.edx + 0x4u);  // 000C3E83 mov ecx, [edx+0x04]
        c.esp = c.esp + 0x10u;  // 000C3E86 add esp, 0x10
        c.eax = c.eax | c.ecx;  // 000C3E89 or eax, ecx
        W32(c.esi + 0xCu, c.eax);  // 000C3E8B mov [esi+0x0C], eax
    }
    c.eax = R32(c.esi + 0x8u);  // 000C3E8E mov eax, [esi+0x08]
    c.edx = R32(c.esi + 0xCu);  // 000C3E91 mov edx, [esi+0x0C]
    c.eax = c.eax | 0x8000003u;  // 000C3E94 or eax, 0x8000003
    c.edi = Pop(c);  // 000C3E99 pop edi
    W32(c.esi + 0x8u, c.eax);  // 000C3E9A mov [esi+0x08], eax
    c.eax = R32(c.esp + 0xCu);  // 000C3E9D mov eax, [esp+0x0C]
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 000C3EA1 movss [esi+0x14], xmm0
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 000C3EA6 movss [esi+0x10], xmm0
    W32(c.esi + 0x7Cu, c.xmm[0].u[0]);  // 000C3EAB movss [esi+0x7C], xmm0
    W32(c.esi + 0xCu, c.edx);  // 000C3EB0 mov [esi+0x0C], edx
    c.esi = Pop(c);  // 000C3EB3 pop esi
    c.ebp = Pop(c);  // 000C3EB4 pop ebp
    c.ebx = Pop(c);  // 000C3EB5 pop ebx
    c.esp = c.esp + 0x8u;  // 000C3EB6 add esp, 0x08
    return Ret(c);  // 000C3EB9 ret
}

// SndVoice_SetMixBins (000C6790): (esi the voice, ecx nonzero for the second set) the mix bins by the number of channels (bits of the info's +0xC4) set on the voice's stream or buffer: 1, 2 or, for a stream, 6 channels; another count logs an error
void SndVoice_SetMixBins(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x68u);  // 000C6790 mov eax, [esi+0x68]
    Push(c, c.ebx);  // 000C6793 push ebx
    c.ebx = c.ecx;  // 000C6794 mov ebx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xC4u)));  // 000C6796 mov cl, byte ptr [eax+0xC4]
    c.edx = 0u;  // 000C679C xor edx, edx
    ua = c.ebx;
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0xC3u)));  // 000C67A0 mov bl, byte ptr [eax+0xC3]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 000C67A6 setnz dl
    if (((c.ebx & 0xFF) & 0x2u) == 0) goto loc_000C6847;  // 000C67AC jz 0x000C6847
    if ((c.ecx & 0xFF) != 0) {  // 000C67B4 jz 0x000C67DC
        SetLow8(c.eax, (c.ecx & 0xFF));  // 000C67B6 mov al, cl
        SetLow8(c.eax, (c.eax & 0xFF) >> 1u);  // 000C67B8 shr al, 0x01
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0x55u);  // 000C67BA and cl, 0x55
        SetLow8(c.eax, (c.eax & 0xFF) & 0x55u);  // 000C67BD and al, 0x55
        SetLow8(c.eax, (c.eax & 0xFF) + (c.ecx & 0xFF));  // 000C67BF add al, cl
        SetLow8(c.ecx, (c.eax & 0xFF));  // 000C67C1 mov cl, al
        SetLow8(c.ecx, (c.ecx & 0xFF) >> 2u);  // 000C67C3 shr cl, 0x02
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0x33u);  // 000C67C6 and cl, 0x33
        SetLow8(c.eax, (c.eax & 0xFF) & 0x33u);  // 000C67C9 and al, 0x33
        SetLow8(c.ecx, (c.ecx & 0xFF) + (c.eax & 0xFF));  // 000C67CB add cl, al
        c.eax = (c.ecx & 0xFF);  // 000C67CD movzx eax, cl
        c.ecx = c.eax;  // 000C67D0 mov ecx, eax
        c.ecx = c.ecx >> 4u;  // 000C67D2 shr ecx, 0x04
        c.eax = c.eax & 0xFu;  // 000C67D5 and eax, 0x0F
        c.ecx = c.ecx + c.eax;  // 000C67D8 add ecx, eax
        goto loc_000C67E1;  // 000C67DA jmp 0x000C67E1
    }
    c.ecx = 0x1u;  // 000C67DC mov ecx, 0x01
loc_000C67E1:
    c.ecx = c.ecx - 1u;  // 000C67E1 dec ecx
    if (c.ecx != 0) {  // 000C67E2 jz 0x000C6828
        c.ecx = c.ecx - 1u;  // 000C67E4 dec ecx
        if (c.ecx != 0) {  // 000C67E5 jz 0x000C6815
            ua = c.ecx; ub = 0x4u;
            c.ecx = c.ecx - 0x4u;  // 000C67E7 sub ecx, 0x04
            if (ua != ub) {  // 000C67EA jz 0x000C6802
                Push(c, 0x7CE628u);  // 000C67EC push 0x7CE628
                Push(c, 0x0u);  // 000C67F1 push 0x00
                Push(c, 0x7CE620u);  // 000C67F3 push 0x7CE620
                CallAt(c, 0x000CB0F0, 0x000C67FD);  // 000C67F8 call 0x000CB0F0
                c.esp = c.esp + 0xCu;  // 000C67FD add esp, 0x0C
                c.ebx = Pop(c);  // 000C6800 pop ebx
                return Ret(c);  // 000C6801 ret
            }
            c.ecx = R32(c.esi + 0x30u);  // 000C6802 mov ecx, [esi+0x30]
            c.eax = c.edx * 8 + 0x8BEC94u;  // 000C6805 lea eax, [edx*8+0x8BEC94]
            Push(c, c.eax);  // 000C680C push eax
            Push(c, c.ecx);  // 000C680D push ecx
            CallAt(c, 0x003C845A, 0x000C6813);  // 000C680E call 0x003C845A
            c.ebx = Pop(c);  // 000C6813 pop ebx
            return Ret(c);  // 000C6814 ret
        }
        c.eax = R32(c.esi + 0x30u);  // 000C6815 mov eax, [esi+0x30]
        c.edx = c.edx * 8 + 0x8BECB4u;  // 000C6818 lea edx, [edx*8+0x8BECB4]
        Push(c, c.edx);  // 000C681F push edx
        Push(c, c.eax);  // 000C6820 push eax
        CallAt(c, 0x003C845A, 0x000C6826);  // 000C6821 call 0x003C845A
        c.ebx = Pop(c);  // 000C6826 pop ebx
        return Ret(c);  // 000C6827 ret
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    c.eax = c.edx * 8 + 0x8BECA4u;  // 000C682B lea eax, [edx*8+0x8BECA4]
    if ((ua & ub) == 0) {  // 000C6832 jnz 0x000C683B
        c.eax = c.edx * 8 + 0x8BECC4u;  // 000C6834 lea eax, [edx*8+0x8BECC4]
    }
    c.ecx = R32(c.esi + 0x30u);  // 000C683B mov ecx, [esi+0x30]
    Push(c, c.eax);  // 000C683E push eax
    Push(c, c.ecx);  // 000C683F push ecx
    CallAt(c, 0x003C845A, 0x000C6845);  // 000C6840 call 0x003C845A
    c.ebx = Pop(c);  // 000C6845 pop ebx
    return Ret(c);  // 000C6846 ret
loc_000C6847:
    if ((c.ecx & 0xFF) != 0) {  // 000C6849 jz 0x000C6871
        SetLow8(c.eax, (c.ecx & 0xFF));  // 000C684B mov al, cl
        SetLow8(c.eax, (c.eax & 0xFF) >> 1u);  // 000C684D shr al, 0x01
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0x55u);  // 000C684F and cl, 0x55
        SetLow8(c.eax, (c.eax & 0xFF) & 0x55u);  // 000C6852 and al, 0x55
        SetLow8(c.eax, (c.eax & 0xFF) + (c.ecx & 0xFF));  // 000C6854 add al, cl
        SetLow8(c.ecx, (c.eax & 0xFF));  // 000C6856 mov cl, al
        SetLow8(c.ecx, (c.ecx & 0xFF) >> 2u);  // 000C6858 shr cl, 0x02
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0x33u);  // 000C685B and cl, 0x33
        SetLow8(c.eax, (c.eax & 0xFF) & 0x33u);  // 000C685E and al, 0x33
        SetLow8(c.ecx, (c.ecx & 0xFF) + (c.eax & 0xFF));  // 000C6860 add cl, al
        c.eax = (c.ecx & 0xFF);  // 000C6862 movzx eax, cl
        c.ecx = c.eax;  // 000C6865 mov ecx, eax
        c.ecx = c.ecx >> 4u;  // 000C6867 shr ecx, 0x04
        c.eax = c.eax & 0xFu;  // 000C686A and eax, 0x0F
        c.ecx = c.ecx + c.eax;  // 000C686D add ecx, eax
        goto loc_000C6876;  // 000C686F jmp 0x000C6876
    }
    c.ecx = 0x1u;  // 000C6871 mov ecx, 0x01
loc_000C6876:
    c.ecx = c.ecx - 1u;  // 000C6876 dec ecx
    if (c.ecx != 0) {  // 000C6877 jz 0x000C68A4
        c.ecx = c.ecx - 1u;  // 000C6879 dec ecx
        if (c.ecx != 0) {  // 000C687A jz 0x000C6892
            Push(c, 0x7CE5D8u);  // 000C687C push 0x7CE5D8
            Push(c, 0x0u);  // 000C6881 push 0x00
            Push(c, 0x7CE620u);  // 000C6883 push 0x7CE620
            CallAt(c, 0x000CB0F0, 0x000C688D);  // 000C6888 call 0x000CB0F0
            c.esp = c.esp + 0xCu;  // 000C688D add esp, 0x0C
            c.ebx = Pop(c);  // 000C6890 pop ebx
            return Ret(c);  // 000C6891 ret
        }
        c.eax = R32(c.esi);  // 000C6892 mov eax, [esi]
        c.edx = c.edx * 8 + 0x8BECB4u;  // 000C6894 lea edx, [edx*8+0x8BECB4]
        Push(c, c.edx);  // 000C689B push edx
        Push(c, c.eax);  // 000C689C push eax
        CallAt(c, 0x003C83B5, 0x000C68A2);  // 000C689D call 0x003C83B5
        c.ebx = Pop(c);  // 000C68A2 pop ebx
        return Ret(c);  // 000C68A3 ret
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    c.eax = c.edx * 8 + 0x8BECA4u;  // 000C68A7 lea eax, [edx*8+0x8BECA4]
    if ((ua & ub) == 0) {  // 000C68AE jnz 0x000C68B7
        c.eax = c.edx * 8 + 0x8BECC4u;  // 000C68B0 lea eax, [edx*8+0x8BECC4]
    }
    c.ecx = R32(c.esi);  // 000C68B7 mov ecx, [esi]
    Push(c, c.eax);  // 000C68B9 push eax
    Push(c, c.ecx);  // 000C68BA push ecx
    CallAt(c, 0x003C83B5, 0x000C68C0);  // 000C68BB call 0x003C83B5
    c.ebx = Pop(c);  // 000C68C0 pop ebx
    return Ret(c);  // 000C68C1 ret
}

// SndStream_SetFormat (000C7020): (ecx the stream, the voice info, the sound; ret 8) the old media object released, the wave format made (XAudioCreatePcmFormat 8 or 16 bit, XAudioCreateAdpcmFormat) and set on the DirectSound stream with its mix bins, the bank file opened as a media object (XFileCreateMediaObjectAsync), its length in bytes worked out, the file moved to the sound's start and both packets marked free
void SndStream_SetFormat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;  // 000C7020 sub esp, 0x14
    Push(c, c.ebp);  // 000C7023 push ebp
    Push(c, c.esi);  // 000C7024 push esi
    c.esi = c.ecx;  // 000C7025 mov esi, ecx
    c.eax = R32(c.esi + 0x2Cu);  // 000C7027 mov eax, [esi+0x2C]
    ua = c.eax;
    c.ebp = c.esi + 0x2Cu;  // 000C702C lea ebp, [esi+0x2C]
    Push(c, c.edi);  // 000C702F push edi
    if (ua != 0) {  // 000C7030 jz 0x000C7038
        c.ecx = R32(c.eax);  // 000C7032 mov ecx, [eax]
        Push(c, c.eax);  // 000C7034 push eax
        CallAt(c, R32(c.ecx + 0x4u), 0x000C7038);  // 000C7035 call [ecx+0x04]
    }
    c.edi = R32(c.esp + 0x28u);  // 000C7038 mov edi, [esp+0x28]
    W32(c.ebp, 0x0u);  // 000C703C mov dword ptr [ebp], 0x00
    W32(c.esi + 0x50u, 0x0u);  // 000C7043 mov dword ptr [esi+0x50], 0x00
    W32(c.esi + 0x5Cu, 0xFFFFFFFFu);  // 000C704A mov dword ptr [esi+0x5C], 0xFFFFFFFF
    c.eax = uint32_t(R8(c.edi + 0x4u));  // 000C7051 movzx eax, byte ptr [edi+0x04]
    c.eax = c.eax - 1u;  // 000C7055 dec eax
    if (c.eax != 0) {  // 000C7056 jz 0x000C7087
        c.eax = c.eax - 1u;  // 000C7058 dec eax
        if (c.eax != 0) {  // 000C7059 jz 0x000C7079
            ua = c.eax; ub = 0x3u;
            c.eax = c.eax - 0x3u;  // 000C705B sub eax, 0x03
            if (ua != ub) goto loc_000C70A0;  // 000C705E jnz 0x000C70A0
            c.eax = uint32_t(R16(c.edi + 0x20u));  // 000C7060 movzx eax, word ptr [edi+0x20]
            c.edx = c.esp + 0xCu;  // 000C7064 lea edx, [esp+0x0C]
            Push(c, c.edx);  // 000C7068 push edx
            Push(c, c.eax);  // 000C7069 push eax
            c.eax = c.edi;  // 000C706A mov eax, edi
            CallAt(c, 0x000C6710, 0x000C7071);  // 000C706C call 0x000C6710
            Push(c, c.eax);  // 000C7071 push eax
            CallAt(c, 0x003C643B, 0x000C7077);  // 000C7072 call 0x003C643B
            goto loc_000C70A0;  // 000C7077 jmp 0x000C70A0
        }
        c.edx = uint32_t(R16(c.edi + 0x20u));  // 000C7079 movzx edx, word ptr [edi+0x20]
        c.ecx = c.esp + 0xCu;  // 000C707D lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 000C7081 push ecx
        Push(c, 0x10u);  // 000C7082 push 0x10
        Push(c, c.edx);  // 000C7084 push edx
        goto loc_000C7093;  // 000C7085 jmp 0x000C7093
    }
    c.ecx = uint32_t(R16(c.edi + 0x20u));  // 000C7087 movzx ecx, word ptr [edi+0x20]
    c.eax = c.esp + 0xCu;  // 000C708B lea eax, [esp+0x0C]
    Push(c, c.eax);  // 000C708F push eax
    Push(c, 0x8u);  // 000C7090 push 0x08
    Push(c, c.ecx);  // 000C7092 push ecx
loc_000C7093:
    c.eax = c.edi;  // 000C7093 mov eax, edi
    CallAt(c, 0x000C6710, 0x000C709A);  // 000C7095 call 0x000C6710
    Push(c, c.eax);  // 000C709A push eax
    CallAt(c, 0x003C6436, 0x000C70A0);  // 000C709B call 0x003C6436
loc_000C70A0:
    c.eax = R32(c.esi + 0x30u);  // 000C70A0 mov eax, [esi+0x30]
    c.edx = c.esp + 0xCu;  // 000C70A3 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 000C70A7 push edx
    Push(c, c.eax);  // 000C70A8 push eax
    CallAt(c, 0x003C8AC9, 0x000C70AE);  // 000C70A9 call 0x003C8AC9
    c.eax = uint32_t(R16(c.esp + 0xEu));  // 000C70AE movzx eax, word ptr [esp+0x0E]
    c.eax = c.eax - 1u;  // 000C70B3 dec eax
    if (c.eax != 0) {  // 000C70B4 jz 0x000C70D0
        c.eax = c.eax - 1u;  // 000C70B6 dec eax
        if (c.eax != 0) {  // 000C70B7 jz 0x000C70C5
            ua = c.eax; ub = 0x4u;
            c.eax = c.eax - 0x4u;  // 000C70B9 sub eax, 0x04
            if (ua != ub) goto loc_000C70F1;  // 000C70BC jnz 0x000C70F1
            Push(c, 0x8BEC94u);  // 000C70BE push 0x8BEC94
            goto loc_000C70E8;  // 000C70C3 jmp 0x000C70E8
        }
        c.edx = R32(c.esi + 0x30u);  // 000C70C5 mov edx, [esi+0x30]
        Push(c, 0x8BECB4u);  // 000C70C8 push 0x8BECB4
        Push(c, c.edx);  // 000C70CD push edx
        goto loc_000C70EC;  // 000C70CE jmp 0x000C70EC
    }
    c.eax = R32(c.esp + 0x24u);  // 000C70D0 mov eax, [esp+0x24]
    ua = uint32_t(R8(c.eax + 0xC3u)); ub = 0x1u;
    c.eax = 0x8BECA4u;  // 000C70DB mov eax, 0x8BECA4
    if ((ua & ub) == 0) {  // 000C70E0 jnz 0x000C70E7
        c.eax = 0x8BECC4u;  // 000C70E2 mov eax, 0x8BECC4
    }
    Push(c, c.eax);  // 000C70E7 push eax
loc_000C70E8:
    c.ecx = R32(c.esi + 0x30u);  // 000C70E8 mov ecx, [esi+0x30]
    Push(c, c.ecx);  // 000C70EB push ecx
loc_000C70EC:
    CallAt(c, 0x003C845A, 0x000C70F1);  // 000C70EC call 0x003C845A
loc_000C70F1:
    c.edx = R32(c.edi + 0x24u);  // 000C70F1 mov edx, [edi+0x24]
    Push(c, 0x0u);  // 000C70F4 push 0x00
    Push(c, 0x0u);  // 000C70F6 push 0x00
    Push(c, 0x0u);  // 000C70F8 push 0x00
    Push(c, 0x0u);  // 000C70FA push 0x00
    Push(c, c.edx);  // 000C70FC push edx
    CallAt(c, 0x000CA910, 0x000C7102);  // 000C70FD call 0x000CA910
    c.eax = R32(c.eax);  // 000C7102 mov eax, [eax]
    c.esp = c.esp + 0x14u;  // 000C7104 add esp, 0x14
    Push(c, c.ebp);  // 000C7107 push ebp
    Push(c, 0x2u);  // 000C7108 push 0x02
    Push(c, c.eax);  // 000C710A push eax
    CallAt(c, 0x003C7A83, 0x000C7110);  // 000C710B call 0x003C7A83
    if (int32_t(c.eax) < 0) goto loc_000C71AB;  // 000C7112 jl 0x000C71AB
    c.eax = uint32_t(R8(c.edi + 0x4u));  // 000C7118 movzx eax, byte ptr [edi+0x04]
    c.eax = c.eax - 1u;  // 000C711C dec eax
    if (c.eax != 0) {  // 000C711D jz 0x000C7152
        c.eax = c.eax - 1u;  // 000C711F dec eax
        if (c.eax != 0) {  // 000C7120 jz 0x000C7142
            ua = c.eax; ub = 0x3u;
            c.eax = c.eax - 0x3u;  // 000C7122 sub eax, 0x03
            if (ua != ub) goto loc_000C7163;  // 000C7125 jnz 0x000C7163
            c.eax = c.edi;  // 000C7127 mov eax, edi
            CallAt(c, 0x000C6710, 0x000C712E);  // 000C7129 call 0x000C6710
            c.ecx = R32(c.edi + 0xCu);  // 000C712E mov ecx, [edi+0x0C]
            c.ecx = c.ecx >> 6u;  // 000C7131 shr ecx, 0x06
            c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 000C7134 imul eax, ecx
            c.edx = c.eax + c.eax * 8;  // 000C7137 lea edx, [eax+eax*8]
            c.edx = c.edx << 2u;  // 000C713A shl edx, 0x02
            W32(c.esi + 0x50u, c.edx);  // 000C713D mov [esi+0x50], edx
            goto loc_000C7163;  // 000C7140 jmp 0x000C7163
        }
        c.eax = c.edi;  // 000C7142 mov eax, edi
        CallAt(c, 0x000C6710, 0x000C7149);  // 000C7144 call 0x000C6710
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.edi + 0xCu)));  // 000C7149 imul eax, [edi+0x0C]
        c.eax = c.eax << 4u;  // 000C714D shl eax, 0x04
        goto loc_000C7160;  // 000C7150 jmp 0x000C7160
    }
    c.eax = c.edi;  // 000C7152 mov eax, edi
    CallAt(c, 0x000C6710, 0x000C7159);  // 000C7154 call 0x000C6710
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.edi + 0xCu)));  // 000C7159 imul eax, [edi+0x0C]
    c.eax = c.eax << 3u;  // 000C715D shl eax, 0x03
loc_000C7160:
    W32(c.esi + 0x50u, c.eax);  // 000C7160 mov [esi+0x50], eax
loc_000C7163:
    c.eax = R32(c.esi + 0x50u);  // 000C7163 mov eax, [esi+0x50]
    Push(c, 0x0u);  // 000C7166 push 0x00
    W32(c.esi + 0x58u, c.eax);  // 000C7168 mov [esi+0x58], eax
    c.edi = R32(c.edi + 0x1Cu);  // 000C716B mov edi, [edi+0x1C]
    c.eax = R32(c.ebp);  // 000C716E mov eax, [ebp]
    Push(c, 0x0u);  // 000C7171 push 0x00
    Push(c, c.edi);  // 000C7173 push edi
    W32(c.esi + 0x64u, c.edi);  // 000C7174 mov [esi+0x64], edi
    c.ecx = R32(c.eax);  // 000C7177 mov ecx, [eax]
    Push(c, c.eax);  // 000C7179 push eax
    CallAt(c, R32(c.ecx + 0x1Cu), 0x000C717D);  // 000C717A call [ecx+0x1C]
    c.eax = c.esi + 0x38u;  // 000C717D lea eax, [esi+0x38]
    c.ecx = 0x2u;  // 000C7180 mov ecx, 0x02
loc_000C7190:
    c.edx = R32(c.esi + 0x60u);  // 000C7190 mov edx, [esi+0x60]
    W32(c.eax + 0x8u, c.edx);  // 000C7193 mov [eax+0x08], edx
    W32(c.eax, 0x0u);  // 000C7196 mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x1u);  // 000C719C mov dword ptr [eax+0x04], 0x01
    c.eax = c.eax + 0xCu;  // 000C71A3 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 000C71A6 dec ecx
    if (c.ecx != 0) goto loc_000C7190;  // 000C71A7 jnz 0x000C7190
    c.eax = 0u;  // 000C71A9 xor eax, eax
loc_000C71AB:
    c.edi = Pop(c);  // 000C71AB pop edi
    c.esi = Pop(c);  // 000C71AC pop esi
    c.ebp = Pop(c);  // 000C71AD pop ebp
    c.esp = c.esp + 0x14u;  // 000C71AE add esp, 0x14
    return Ret(c, 0x8);  // 000C71B1 ret 0x08
}

// SndVoice_SetupBuffer (000C7300): (ecx the voice, edi the sound, the voice info) a streamed sound goes to SndStream_SetFormat (state 2); others get a DirectSound buffer: channel count from the bits of +6, the format words (8 or 16 bit PCM, or Xbox ADPCM 0x69), mix bins, play and loop region (state 3); an unknown codec logs an error (state 6)
void SndVoice_SetupBuffer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 000C7300 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 000C7301 mov ebx, [esp+0x08]
    W32(c.ecx + 0x68u, c.ebx);  // 000C7305 mov [ecx+0x68], ebx
    if ((uint32_t(R8(c.ebx + 0xC3u)) & 0x2u) != 0) {  // 000C730F jz 0x000C7321
        Push(c, c.edi);  // 000C7311 push edi
        Push(c, c.ebx);  // 000C7312 push ebx
        CallAt(c, 0x000C7020, 0x000C7318);  // 000C7313 call 0x000C7020
        W8(c.ebx + 0xC0u, uint8_t(0x2u));  // 000C7318 mov byte ptr [ebx+0xC0], 0x02
        c.ebx = Pop(c);  // 000C731F pop ebx
        return Ret(c);  // 000C7320 ret
    }
    ua = c.edi;
    Push(c, c.ebp);  // 000C7323 push ebp
    c.ebp = R32(c.ecx);  // 000C7324 mov ebp, [ecx]
    Push(c, c.esi);  // 000C7326 push esi
    c.esi = c.ecx + 0x4u;  // 000C7327 lea esi, [ecx+0x04]
    if (ua != 0) {  // 000C732A jz 0x000C7360
        SetLow8(c.ecx, uint32_t(R8(c.edi + 0x6u)));  // 000C732C mov cl, byte ptr [edi+0x06]
        if ((c.ecx & 0xFF) != 0) {  // 000C7331 jz 0x000C7359
            SetLow8(c.eax, (c.ecx & 0xFF));  // 000C7333 mov al, cl
            SetLow8(c.eax, (c.eax & 0xFF) >> 1u);  // 000C7335 shr al, 0x01
            SetLow8(c.ecx, (c.ecx & 0xFF) & 0x55u);  // 000C7337 and cl, 0x55
            SetLow8(c.eax, (c.eax & 0xFF) & 0x55u);  // 000C733A and al, 0x55
            SetLow8(c.eax, (c.eax & 0xFF) + (c.ecx & 0xFF));  // 000C733C add al, cl
            SetLow8(c.ecx, (c.eax & 0xFF));  // 000C733E mov cl, al
            SetLow8(c.ecx, (c.ecx & 0xFF) >> 2u);  // 000C7340 shr cl, 0x02
            SetLow8(c.ecx, (c.ecx & 0xFF) & 0x33u);  // 000C7343 and cl, 0x33
            SetLow8(c.eax, (c.eax & 0xFF) & 0x33u);  // 000C7346 and al, 0x33
            SetLow8(c.ecx, (c.ecx & 0xFF) + (c.eax & 0xFF));  // 000C7348 add cl, al
            c.eax = (c.ecx & 0xFF);  // 000C734A movzx eax, cl
            c.ecx = c.eax;  // 000C734D mov ecx, eax
            c.ecx = c.ecx >> 4u;  // 000C734F shr ecx, 0x04
            c.eax = c.eax & 0xFu;  // 000C7352 and eax, 0x0F
            c.ecx = c.ecx + c.eax;  // 000C7355 add ecx, eax
            goto loc_000C7362;  // 000C7357 jmp 0x000C7362
        }
        c.ecx = 0x1u;  // 000C7359 mov ecx, 0x01
        goto loc_000C7362;  // 000C735E jmp 0x000C7362
    }
    c.ecx = 0u;  // 000C7360 xor ecx, ecx
loc_000C7362:
    W16(c.esi + 0x2u, uint16_t((c.ecx & 0xFFFF)));  // 000C7362 mov word ptr [esi+0x02], cx
    c.eax = uint32_t(R16(c.edi + 0x20u));  // 000C7366 movzx eax, word ptr [edi+0x20]
    W32(c.esi + 0x4u, c.eax);  // 000C736A mov [esi+0x04], eax
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x4u)));  // 000C736D mov al, byte ptr [edi+0x04]
    if (int8_t((c.eax & 0xFF)) == 0) goto loc_000C746A;  // 000C7372 jbe 0x000C746A
    if ((c.eax & 0xFF) > 0x2u) {  // 000C737A jbe 0x000C73B3
        if ((c.eax & 0xFF) != 0x5u) goto loc_000C746A;  // 000C737E jnz 0x000C746A
        c.edx = R32(c.esi + 0x4u);  // 000C7384 mov edx, [esi+0x04]
        c.ecx = c.ecx + c.ecx * 8;  // 000C7387 lea ecx, [ecx+ecx*8]
        c.ecx = c.ecx << 2u;  // 000C738A shl ecx, 0x02
        c.eax = (c.ecx & 0xFFFF);  // 000C738D movzx eax, cx
        c.edx = c.edx >> 6u;  // 000C7390 shr edx, 0x06
        W16(c.esi, uint16_t(0x69u));  // 000C7393 mov word ptr [esi], 0x69
        c.edx = uint32_t(uint32_t(c.edx) * uint32_t(c.eax));  // 000C7398 imul edx, eax
        W16(c.esi + 0x12u, uint16_t(0x40u));  // 000C739B mov word ptr [esi+0x12], 0x40
        W16(c.esi + 0x10u, uint16_t(0x2u));  // 000C73A1 mov word ptr [esi+0x10], 0x02
        W16(c.esi + 0xEu, uint16_t(0x4u));  // 000C73A7 mov word ptr [esi+0x0E], 0x04
        W16(c.esi + 0xCu, uint16_t((c.ecx & 0xFFFF)));  // 000C73AD mov word ptr [esi+0x0C], cx
        goto loc_000C73E9;  // 000C73B1 jmp 0x000C73E9
    }
    c.eax = 0u;  // 000C73B3 xor eax, eax
    W16(c.esi, uint16_t(0x1u));  // 000C73B5 mov word ptr [esi], 0x01
    SetLow8(c.eax, (uint32_t(R8(c.edi + 0x4u)) != 0x1u) ? 1u : 0u);  // 000C73BE setnz al
    c.ecx = (c.ecx & 0xFFFF);  // 000C73C1 movzx ecx, cx
    c.eax = c.eax * 8 + 0x8u;  // 000C73C4 lea eax, [eax*8+0x08]
    W16(c.esi + 0xEu, uint16_t((c.eax & 0xFFFF)));  // 000C73CB mov word ptr [esi+0x0E], ax
    c.eax = (c.eax & 0xFFFF);  // 000C73CF movzx eax, ax
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 000C73D2 imul eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000C73D5 cdq
    c.edx = c.edx & 0x7u;  // 000C73D6 and edx, 0x07
    c.eax = c.eax + c.edx;  // 000C73D9 add eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 3u);  // 000C73DB sar eax, 0x03
    c.edx = (c.eax & 0xFFFF);  // 000C73DE movzx edx, ax
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(R32(c.esi + 0x4u)));  // 000C73E1 imul edx, [esi+0x04]
    W16(c.esi + 0xCu, uint16_t((c.eax & 0xFFFF)));  // 000C73E5 mov word ptr [esi+0x0C], ax
loc_000C73E9:
    Push(c, c.esi);  // 000C73E9 push esi
    Push(c, c.ebp);  // 000C73EA push ebp
    W32(c.esi + 0x8u, c.edx);  // 000C73EB mov [esi+0x08], edx
    CallAt(c, 0x003C8A8D, 0x000C73F3);  // 000C73EE call 0x003C8A8D
    c.eax = uint32_t(R16(c.esi + 0x2u));  // 000C73F3 movzx eax, word ptr [esi+0x02]
    c.eax = c.eax - 1u;  // 000C73F7 dec eax
    if (c.eax != 0) {  // 000C73F8 jz 0x000C7404
        c.eax = c.eax - 1u;  // 000C73FA dec eax
        if (c.eax != 0) goto loc_000C741E;  // 000C73FB jnz 0x000C741E
        Push(c, 0x8BECB4u);  // 000C73FD push 0x8BECB4
        goto loc_000C7418;  // 000C7402 jmp 0x000C7418
    }
    ua = uint32_t(R8(c.ebx + 0xC3u)); ub = 0x1u;
    c.eax = 0x8BECA4u;  // 000C740B mov eax, 0x8BECA4
    if ((ua & ub) == 0) {  // 000C7410 jnz 0x000C7417
        c.eax = 0x8BECC4u;  // 000C7412 mov eax, 0x8BECC4
    }
    Push(c, c.eax);  // 000C7417 push eax
loc_000C7418:
    Push(c, c.ebp);  // 000C7418 push ebp
    CallAt(c, 0x003C83B5, 0x000C741E);  // 000C7419 call 0x003C83B5
loc_000C741E:
    c.ebx = R32(c.edi + 0xCu);  // 000C741E mov ebx, [edi+0x0C]
    c.eax = uint32_t(R16(c.esi + 0xCu));  // 000C7421 movzx eax, word ptr [esi+0x0C]
    c.ebx = c.ebx >> 6u;  // 000C7425 shr ebx, 0x06
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(c.eax));  // 000C7428 imul ebx, eax
    CallAt(c, 0x000C8300, 0x000C7430);  // 000C742B call 0x000C8300
    c.ecx = R32(c.edi + 0x1Cu);  // 000C7430 mov ecx, [edi+0x1C]
    Push(c, c.ebx);  // 000C7433 push ebx
    c.ecx = c.ecx - c.eax;  // 000C7434 sub ecx, eax
    Push(c, c.ecx);  // 000C7436 push ecx
    Push(c, c.ebp);  // 000C7437 push ebp
    CallAt(c, 0x003C8435, 0x000C743D);  // 000C7438 call 0x003C8435
    c.ecx = R32(c.edi + 0xCu);  // 000C743D mov ecx, [edi+0x0C]
    c.edx = uint32_t(R16(c.esi + 0xCu));  // 000C7440 movzx edx, word ptr [esi+0x0C]
    c.ecx = c.ecx >> 6u;  // 000C7444 shr ecx, 0x06
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.edx));  // 000C7447 imul ecx, edx
    Push(c, c.ecx);  // 000C744A push ecx
    Push(c, 0x0u);  // 000C744B push 0x00
    Push(c, c.ebp);  // 000C744D push ebp
    CallAt(c, 0x003C77CF, 0x000C7453);  // 000C744E call 0x003C77CF
    Push(c, 0x0u);  // 000C7453 push 0x00
    Push(c, c.ebp);  // 000C7455 push ebp
    CallAt(c, 0x003C76DB, 0x000C745B);  // 000C7456 call 0x003C76DB
    c.eax = R32(c.esp + 0x10u);  // 000C745B mov eax, [esp+0x10]
    c.esi = Pop(c);  // 000C745F pop esi
    c.ebp = Pop(c);  // 000C7460 pop ebp
    W8(c.eax + 0xC0u, uint8_t(0x3u));  // 000C7461 mov byte ptr [eax+0xC0], 0x03
    c.ebx = Pop(c);  // 000C7468 pop ebx
    return Ret(c);  // 000C7469 ret
loc_000C746A:
    c.ecx = (c.eax & 0xFF);  // 000C746A movzx ecx, al
    Push(c, c.ecx);  // 000C746D push ecx
    Push(c, 0x7CE66Cu);  // 000C746E push 0x7CE66C
    Push(c, 0x0u);  // 000C7473 push 0x00
    Push(c, 0x7CE620u);  // 000C7475 push 0x7CE620
    CallAt(c, 0x000CB0F0, 0x000C747F);  // 000C747A call 0x000CB0F0
    c.esp = c.esp + 0x10u;  // 000C747F add esp, 0x10
    c.esi = Pop(c);  // 000C7482 pop esi
    c.ebp = Pop(c);  // 000C7483 pop ebp
    W8(c.ebx + 0xC0u, uint8_t(0x6u));  // 000C7484 mov byte ptr [ebx+0xC0], 0x06
    c.ebx = Pop(c);  // 000C748B pop ebx
    return Ret(c);  // 000C748C ret
}

// SndSys_InitDirectSound (000C7490): DirectSound made (0x911540), its effects image loaded, distance factor 1, headphones off, full HRTF, 0x780000 bytes of physical sound memory (SndMem_Init) and the voice buffers (SndSys_CreateVoiceBuffers); returns 1
void SndSys_InitDirectSound(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 000C7490 sub esp, 0x0C
    Push(c, 0x0u);  // 000C7493 push 0x00
    Push(c, 0x911540u);  // 000C7495 push 0x911540
    Push(c, 0x0u);  // 000C749A push 0x00
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 000C749C mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(c.esp + 0x14u, 0x0u);  // 000C74A4 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x003C955D, 0x000C74B1);  // 000C74AC call 0x003C955D
    c.edx = R32(0x8BFD68u);  // 000C74B1 mov edx, [0x008BFD68]
    c.eax = c.esp;  // 000C74B7 lea eax, [esp]
    Push(c, c.eax);  // 000C74BA push eax
    c.eax = R32(0x911540u);  // 000C74BB mov eax, [0x00911540]
    c.ecx = c.esp + 0x8u;  // 000C74C0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 000C74C4 push ecx
    Push(c, c.edx);  // 000C74C5 push edx
    Push(c, 0x8BED18u);  // 000C74C6 push 0x8BED18
    Push(c, c.eax);  // 000C74CB push eax
    CallAt(c, 0x003C7636, 0x000C74D1);  // 000C74CC call 0x003C7636
    c.ecx = R32(0x911540u);  // 000C74D1 mov ecx, [0x00911540]
    Push(c, 0x1u);  // 000C74D7 push 0x01
    Push(c, 0x3F800000u);  // 000C74D9 push 0x3F800000
    Push(c, c.ecx);  // 000C74DE push ecx
    CallAt(c, 0x003C92DF, 0x000C74E4);  // 000C74DF call 0x003C92DF
    c.edx = R32(0x911540u);  // 000C74E4 mov edx, [0x00911540]
    Push(c, 0x0u);  // 000C74EA push 0x00
    Push(c, c.edx);  // 000C74EC push edx
    CallAt(c, 0x003C7687, 0x000C74F2);  // 000C74ED call 0x003C7687
    CallAt(c, 0x003C63CD, 0x000C74F7);  // 000C74F2 call 0x003C63CD
    Push(c, 0x780000u);  // 000C74F7 push 0x780000
    Push(c, 0x204u);  // 000C74FC push 0x204
    Push(c, 0x0u);  // 000C7501 push 0x00
    Push(c, 0xFFFFFFFFu);  // 000C7503 push 0xFFFFFFFF
    Push(c, 0x780000u);  // 000C7505 push 0x780000
    CallAt(c, 0x001E763A, 0x000C750F);  // 000C750A call 0x001E763A
    Push(c, c.eax);  // 000C750F push eax
    CallAt(c, 0x000C8320, 0x000C7515);  // 000C7510 call 0x000C8320
    Push(c, 0x24u);  // 000C7515 push 0x24
    Push(c, 0x7u);  // 000C7517 push 0x07
    Push(c, 0x24u);  // 000C7519 push 0x24
    Push(c, 0x7u);  // 000C751B push 0x07
    Push(c, 0x1u);  // 000C751D push 0x01
    Push(c, 0x1u);  // 000C751F push 0x01
    Push(c, 0x1u);  // 000C7521 push 0x01
    Push(c, 0x1u);  // 000C7523 push 0x01
    CallAt(c, 0x000C68D0, 0x000C752A);  // 000C7525 call 0x000C68D0
    W32(0x3E45F4u, 0x0u);  // 000C752A mov dword ptr [0x003E45F4], 0x00
    c.eax = 0x1u;  // 000C7534 mov eax, 0x01
    c.esp = c.esp + 0x34u;  // 000C7539 add esp, 0x34
    return Ret(c);  // 000C753C ret
}

// SndStream_Update (000C7540): (ecx the stream) the media object pumped (DoWork) and its status asked; then packet by packet: the next read queued (SndStream_ReadPacket), a read packet given to the DirectSound stream (Process), the last one followed by a rewind (looped, info flag 8) or Discontinuity, and the info's state byte moved from 2 to 3 (ready) and from 4 to 6 (ended)
void SndStream_Update(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 000C7540 sub esp, 0x20
    Push(c, c.esi);  // 000C7543 push esi
    c.esi = c.ecx;  // 000C7544 mov esi, ecx
    c.eax = R32(c.esi + 0x2Cu);  // 000C7546 mov eax, [esi+0x2C]
    c.ecx = R32(c.eax);  // 000C7549 mov ecx, [eax]
    Push(c, c.eax);  // 000C754B push eax
    CallAt(c, R32(c.ecx + 0x24u), 0x000C754F);  // 000C754C call [ecx+0x24]
    c.eax = R32(c.esi + 0x2Cu);  // 000C754F mov eax, [esi+0x2C]
    c.edx = R32(c.eax);  // 000C7552 mov edx, [eax]
    c.ecx = c.esp + 0x4u;  // 000C7554 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 000C7558 push ecx
    Push(c, c.eax);  // 000C7559 push eax
    CallAt(c, R32(c.edx + 0xCu), 0x000C755D);  // 000C755A call [edx+0x0C]
    if ((uint32_t(R8(c.esp + 0x4u)) & 0x2u) == 0) {  // 000C7562 jnz 0x000C756B
        c.eax = 0u;  // 000C7564 xor eax, eax
        c.esi = Pop(c);  // 000C7566 pop esi
        c.esp = c.esp + 0x20u;  // 000C7567 add esp, 0x20
        return Ret(c);  // 000C756A ret
    }
    Push(c, c.ebx);  // 000C756B push ebx
    Push(c, c.ebp);  // 000C756C push ebp
    Push(c, c.edi);  // 000C756D push edi
loc_000C7570:
    c.ecx = R32(c.esi + 0x5Cu);  // 000C7570 mov ecx, [esi+0x5C]
    if (c.ecx == 0xFFFFFFFFu) goto loc_000C75D1;  // 000C7576 jz 0x000C75D1
    c.edx = c.ecx + c.ecx * 2;  // 000C7578 lea edx, [ecx+ecx*2]
    if (R32(c.esi + c.edx * 4 + 0x38u) == 0x8000000Au) goto loc_000C75D1;  // 000C7583 jz 0x000C75D1
    c.eax = c.ecx + c.ecx * 2 + 0xFu;  // 000C7585 lea eax, [ecx+ecx*2+0x0F]
    if (R32(c.esi + c.eax * 4) != 0x1u) goto loc_000C75D1;  // 000C758D jnz 0x000C75D1
    c.edi = c.ecx;  // 000C758F mov edi, ecx
loc_000C7591:
    c.edx = c.edi + c.edi * 2 + 0xFu;  // 000C7591 lea edx, [edi+edi*2+0x0F]
    c.eax = c.esi + c.edx * 4;  // 000C7595 lea eax, [esi+edx*4]
    if (R32(c.eax) != 0x1u) goto loc_000C75F1;  // 000C759B jnz 0x000C75F1
    if (c.ecx != 0xFFFFFFFFu) {  // 000C75A0 jz 0x000C75B2
        c.eax = R32(c.esi + 0x68u);  // 000C75A2 mov eax, [esi+0x68]
        if (uint32_t(R8(c.eax + 0xC0u)) == 0x4u) goto loc_000C76AB;  // 000C75AC jz 0x000C76AB
    }
    c.eax = R32(c.esi + 0x58u);  // 000C75B2 mov eax, [esi+0x58]
    if (c.eax == 0) goto loc_000C76F7;  // 000C75B7 jz 0x000C76F7
    Push(c, c.edi);  // 000C75BD push edi
    c.ecx = c.esi;  // 000C75BE mov ecx, esi
    CallAt(c, 0x000C7220, 0x000C75C5);  // 000C75C0 call 0x000C7220
    if (int32_t(c.eax) >= 0) goto loc_000C7570;  // 000C75C7 jnl 0x000C7570
    c.edi = Pop(c);  // 000C75C9 pop edi
    c.ebp = Pop(c);  // 000C75CA pop ebp
    c.ebx = Pop(c);  // 000C75CB pop ebx
    c.esi = Pop(c);  // 000C75CC pop esi
    c.esp = c.esp + 0x20u;  // 000C75CD add esp, 0x20
    return Ret(c);  // 000C75D0 ret
loc_000C75D1:
    c.edi = 0u;  // 000C75D1 xor edi, edi
    c.eax = c.esi + 0x38u;  // 000C75D3 lea eax, [esi+0x38]
loc_000C75D6:
    if (R32(c.eax) != 0x8000000Au) goto loc_000C7591;  // 000C75DC jnz 0x000C7591
    c.edi = c.edi + 1u;  // 000C75DE inc edi
    c.eax = c.eax + 0xCu;  // 000C75DF add eax, 0x0C
    if (int32_t(c.edi) < int32_t(0x2u)) goto loc_000C75D6;  // 000C75E5 jl 0x000C75D6
loc_000C75E7:
    c.edi = Pop(c);  // 000C75E7 pop edi
    c.ebp = Pop(c);  // 000C75E8 pop ebp
    c.ebx = Pop(c);  // 000C75E9 pop ebx
    c.eax = 0u;  // 000C75EA xor eax, eax
    c.esi = Pop(c);  // 000C75EC pop esi
    c.esp = c.esp + 0x20u;  // 000C75ED add esp, 0x20
    return Ret(c);  // 000C75F0 ret
loc_000C75F1:
    c.ecx = R32(c.esi + 0x68u);  // 000C75F1 mov ecx, [esi+0x68]
    SetLow8(c.ecx, uint32_t(R8(c.ecx + 0xC0u)));  // 000C75F4 mov cl, byte ptr [ecx+0xC0]
    if ((c.ecx & 0xFF) == 0x2u) goto loc_000C7718;  // 000C75FD jz 0x000C7718
    if ((c.ecx & 0xFF) != 0x4u) goto loc_000C75E7;  // 000C7606 jnz 0x000C75E7
    c.ecx = R32(c.esi + 0x60u);  // 000C7608 mov ecx, [esi+0x60]
    c.ebx = R32(c.esi + 0x34u);  // 000C760B mov ebx, [esi+0x34]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.edi));  // 000C760E imul ecx, edi
    c.edx = 0u;  // 000C7611 xor edx, edx
    W32(c.esp + 0x1Cu, c.edx);  // 000C7613 mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.edx);  // 000C7617 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.edx);  // 000C761B mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.edx);  // 000C761F mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.edx);  // 000C7623 mov [esp+0x2C], edx
    c.edx = c.edi + c.edi * 2;  // 000C7627 lea edx, [edi+edi*2]
    c.ebp = c.esi + c.edx * 4;  // 000C762A lea ebp, [esi+edx*4]
    c.ecx = c.ecx + c.ebx;  // 000C762D add ecx, ebx
    c.edx = c.ebp + 0x38u;  // 000C762F lea edx, [ebp+0x38]
    W32(c.esp + 0x18u, c.ecx);  // 000C7632 mov [esp+0x18], ecx
    c.ecx = R32(c.ebp + 0x40u);  // 000C7636 mov ecx, [ebp+0x40]
    W32(c.esp + 0x24u, c.edx);  // 000C7639 mov [esp+0x24], edx
    W32(c.eax, 0x1u);  // 000C763D mov dword ptr [eax], 0x01
    c.eax = R32(c.esi + 0x30u);  // 000C7643 mov eax, [esi+0x30]
    Push(c, 0x0u);  // 000C7646 push 0x00
    c.edx = c.esp + 0x1Cu;  // 000C7648 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 000C764C push edx
    W32(c.esp + 0x24u, c.ecx);  // 000C764D mov [esp+0x24], ecx
    c.ecx = R32(c.eax);  // 000C7651 mov ecx, [eax]
    Push(c, c.eax);  // 000C7653 push eax
    CallAt(c, R32(c.ecx + 0x10u), 0x000C7657);  // 000C7654 call [ecx+0x10]
    c.ebx = c.eax;  // 000C7657 mov ebx, eax
    c.eax = R32(c.esi + 0x60u);  // 000C7659 mov eax, [esi+0x60]
    W32(c.ebp + 0x40u, c.eax);  // 000C765C mov [ebp+0x40], eax
    if (R32(c.esi + 0x5Cu) != c.edi) goto loc_000C7699;  // 000C7662 jnz 0x000C7699
    c.ecx = R32(c.esi + 0x68u);  // 000C7664 mov ecx, [esi+0x68]
    if ((uint32_t(R8(c.ecx + 0xC3u)) & 0x8u) != 0) {  // 000C766E jz 0x000C7690
        c.ecx = R32(c.esi + 0x64u);  // 000C7670 mov ecx, [esi+0x64]
        c.eax = R32(c.esi + 0x2Cu);  // 000C7673 mov eax, [esi+0x2C]
        c.edx = R32(c.eax);  // 000C7676 mov edx, [eax]
        Push(c, 0x0u);  // 000C7678 push 0x00
        Push(c, 0x0u);  // 000C767A push 0x00
        Push(c, c.ecx);  // 000C767C push ecx
        Push(c, c.eax);  // 000C767D push eax
        CallAt(c, R32(c.edx + 0x1Cu), 0x000C7681);  // 000C767E call [edx+0x1C]
        c.edx = R32(c.esi + 0x50u);  // 000C7681 mov edx, [esi+0x50]
        W32(c.esi + 0x58u, c.edx);  // 000C7684 mov [esi+0x58], edx
        W32(c.esi + 0x5Cu, 0xFFFFFFFFu);  // 000C7687 mov dword ptr [esi+0x5C], 0xFFFFFFFF
        goto loc_000C7699;  // 000C768E jmp 0x000C7699
    }
    c.eax = R32(c.esi + 0x30u);  // 000C7690 mov eax, [esi+0x30]
    c.ecx = R32(c.eax);  // 000C7693 mov ecx, [eax]
    Push(c, c.eax);  // 000C7695 push eax
    CallAt(c, R32(c.ecx + 0x14u), 0x000C7699);  // 000C7696 call [ecx+0x14]
loc_000C7699:
    if (int32_t(c.ebx) >= 0) goto loc_000C7570;  // 000C769B jnl 0x000C7570
    c.edi = Pop(c);  // 000C76A1 pop edi
    c.ebp = Pop(c);  // 000C76A2 pop ebp
    c.eax = c.ebx;  // 000C76A3 mov eax, ebx
    c.ebx = Pop(c);  // 000C76A5 pop ebx
    c.esi = Pop(c);  // 000C76A6 pop esi
    c.esp = c.esp + 0x20u;  // 000C76A7 add esp, 0x20
    return Ret(c);  // 000C76AA ret
loc_000C76AB:
    c.eax = R32(c.esi + 0x5Cu);  // 000C76AB mov eax, [esi+0x5C]
    if (c.edi != c.eax) goto loc_000C75E7;  // 000C76B0 jnz 0x000C75E7
    c.edx = c.eax + c.eax * 2;  // 000C76B6 lea edx, [eax+eax*2]
    if (R32(c.esi + c.edx * 4 + 0x38u) == 0x8000000Au) goto loc_000C75E7;  // 000C76C1 jz 0x000C75E7
    c.eax = R32(c.esi + 0x30u);  // 000C76C7 mov eax, [esi+0x30]
    c.ecx = R32(c.eax);  // 000C76CA mov ecx, [eax]
    c.edx = c.esp + 0x14u;  // 000C76CC lea edx, [esp+0x14]
    Push(c, c.edx);  // 000C76D0 push edx
    Push(c, c.eax);  // 000C76D1 push eax
    CallAt(c, R32(c.ecx + 0xCu), 0x000C76D5);  // 000C76D2 call [ecx+0x0C]
    if ((R32(c.esp + 0x14u) & 0x10000u) != 0) goto loc_000C75E7;  // 000C76DD jnz 0x000C75E7
    c.eax = R32(c.esi + 0x68u);  // 000C76E3 mov eax, [esi+0x68]
    c.edi = Pop(c);  // 000C76E6 pop edi
    c.ebp = Pop(c);  // 000C76E7 pop ebp
    c.ebx = Pop(c);  // 000C76E8 pop ebx
    W8(c.eax + 0xC0u, uint8_t(0x6u));  // 000C76E9 mov byte ptr [eax+0xC0], 0x06
    c.eax = 0u;  // 000C76F0 xor eax, eax
    c.esi = Pop(c);  // 000C76F2 pop esi
    c.esp = c.esp + 0x20u;  // 000C76F3 add esp, 0x20
    return Ret(c);  // 000C76F6 ret
loc_000C76F7:
    c.esi = R32(c.esi + 0x68u);  // 000C76F7 mov esi, [esi+0x68]
    if (uint32_t(R8(c.esi + 0xC0u)) != 0x2u) goto loc_000C75E7;  // 000C7701 jnz 0x000C75E7
    c.edi = Pop(c);  // 000C7707 pop edi
    c.ebp = Pop(c);  // 000C7708 pop ebp
    c.ebx = Pop(c);  // 000C7709 pop ebx
    W8(c.esi + 0xC0u, uint8_t(0x3u));  // 000C770A mov byte ptr [esi+0xC0], 0x03
    c.eax = 0u;  // 000C7711 xor eax, eax
    c.esi = Pop(c);  // 000C7713 pop esi
    c.esp = c.esp + 0x20u;  // 000C7714 add esp, 0x20
    return Ret(c);  // 000C7717 ret
loc_000C7718:
    c.ecx = R32(c.esi + 0x68u);  // 000C7718 mov ecx, [esi+0x68]
    c.edi = Pop(c);  // 000C771B pop edi
    c.ebp = Pop(c);  // 000C771C pop ebp
    c.ebx = Pop(c);  // 000C771D pop ebx
    W8(c.ecx + 0xC0u, uint8_t(0x3u));  // 000C771E mov byte ptr [ecx+0xC0], 0x03
    c.eax = 0u;  // 000C7725 xor eax, eax
    c.esi = Pop(c);  // 000C7727 pop esi
    c.esp = c.esp + 0x20u;  // 000C7728 add esp, 0x20
    return Ret(c);  // 000C772B ret
}

// SndBank_PollLoad (000C8FA0): (a bank load record) its state machine: a read asked to stop (0x100) waited for, the 0x1000-byte header read (2, 3) and its mark and version "11" checked (-5 when wrong), memory for the bank and its samples (-4 when there is none), the bank read (4, 5), the samples read (7, 8), then the bank relocated (SndBank_Relocate, state 1); returns the state
void SndBank_PollLoad(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000C8FA0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 000C8FA1 mov ebp, [esp+0x08]
    c.eax = R32(c.ebp);  // 000C8FA5 mov eax, [ebp]
    if (c.eax == 0x100u) {  // 000C8FAD jnz 0x000C8FD8
        c.eax = R32(c.ebp + 0x8u);  // 000C8FAF mov eax, [ebp+0x08]
        if (c.eax != 0xFFFFFFFFu) {  // 000C8FB5 jz 0x000C8FCC
            Push(c, c.eax);  // 000C8FB7 push eax
            CallAt(c, 0x000C9DB0, 0x000C8FBD);  // 000C8FB8 call 0x000C9DB0
            c.esp = c.esp + 0x4u;  // 000C8FBD add esp, 0x04
            if (c.eax != 0xFFFFFFFFu) goto loc_000C91D7;  // 000C8FC3 jnz 0x000C91D7
            W32(c.ebp + 0x8u, c.eax);  // 000C8FC9 mov [ebp+0x08], eax
        }
        W32(c.ebp, 0xFFFFFFFFu);  // 000C8FCC mov dword ptr [ebp], 0xFFFFFFFF
        c.eax = R32(c.ebp);  // 000C8FD3 mov eax, [ebp]
        c.ebp = Pop(c);  // 000C8FD6 pop ebp
        return Ret(c);  // 000C8FD7 ret
    }
    ua = c.eax;
    Push(c, c.ebx);  // 000C8FDA push ebx
    Push(c, c.esi);  // 000C8FDB push esi
    if (ua == 0) {  // 000C8FDC jnz 0x000C8FE7
        W32(c.ebp, 0x2u);  // 000C8FDE mov dword ptr [ebp], 0x02
        goto loc_000C8FEC;  // 000C8FE5 jmp 0x000C8FEC
    }
    if (c.eax != 0x2u) goto loc_000C9016;  // 000C8FEA jnz 0x000C9016
loc_000C8FEC:
    c.eax = R32(c.ebp + 0x18u);  // 000C8FEC mov eax, [ebp+0x18]
    c.ecx = R32(c.ebp + 0x14u);  // 000C8FEF mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x10u);  // 000C8FF2 mov edx, [ebp+0x10]
    Push(c, 0x1000u);  // 000C8FF5 push 0x1000
    Push(c, c.eax);  // 000C8FFA push eax
    Push(c, c.ecx);  // 000C8FFB push ecx
    Push(c, c.edx);  // 000C8FFC push edx
    CallAt(c, 0x000CAED0, 0x000C9002);  // 000C8FFD call 0x000CAED0
    c.esp = c.esp + 0x10u;  // 000C9002 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.ebp + 0x8u, c.eax);  // 000C9008 mov [ebp+0x08], eax
    if (ua == ub) goto loc_000C9016;  // 000C900B jz 0x000C9016
    W32(c.ebp, 0x3u);  // 000C900D mov dword ptr [ebp], 0x03
    goto loc_000C9020;  // 000C9014 jmp 0x000C9020
loc_000C9016:
    if (R32(c.ebp) != 0x3u) goto loc_000C910B;  // 000C901A jnz 0x000C910B
loc_000C9020:
    c.eax = R32(c.ebp + 0x8u);  // 000C9020 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 000C9023 push eax
    CallAt(c, 0x000C9DB0, 0x000C9029);  // 000C9024 call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 000C9029 add esp, 0x04
    if (c.eax != 0xFFFFFFFFu) goto loc_000C910B;  // 000C902F jnz 0x000C910B
    W32(c.ebp + 0x8u, c.eax);  // 000C9035 mov [ebp+0x08], eax
    c.eax = R32(c.ebp + 0x18u);  // 000C9038 mov eax, [ebp+0x18]
    Push(c, c.edi);  // 000C903B push edi
    c.ecx = 0x3u;  // 000C903C mov ecx, 0x03
    c.edi = 0x7CE6BCu;  // 000C9041 mov edi, 0x7CE6BC
    c.esi = c.eax;  // 000C9046 mov esi, eax
    c.edx = 0u;  // 000C9048 xor edx, edx
    ua = RepeCmpsw(c) ? 0 : 1;  // 000C904A repe cmpsw
    c.edi = Pop(c);  // 000C904D pop edi
    if (ua != 0) goto loc_000C90FD;  // 000C904E jnz 0x000C90FD
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x6u)));  // 000C9054 mov dl, byte ptr [eax+0x06]
    SetLow8(c.ecx, 0x31u);  // 000C9057 mov cl, 0x31
    if ((c.edx & 0xFF) != (c.ecx & 0xFF)) goto loc_000C90FD;  // 000C905B jnz 0x000C90FD
    if (uint32_t(R8(c.eax + 0x7u)) != (c.ecx & 0xFF)) goto loc_000C90FD;  // 000C9064 jnz 0x000C90FD
    c.ecx = R32(c.eax + 0x10u);  // 000C906A mov ecx, [eax+0x10]
    W32(c.ebp + 0x1Cu, c.ecx);  // 000C906D mov [ebp+0x1C], ecx
    c.edx = R32(c.eax + 0x14u);  // 000C9070 mov edx, [eax+0x14]
    c.eax = c.ecx;  // 000C9073 mov eax, ecx
    Push(c, c.eax);  // 000C9075 push eax
    W32(c.ebp + 0x24u, c.edx);  // 000C9076 mov [ebp+0x24], edx
    CallAt(c, 0x000C37F0, 0x000C907E);  // 000C9079 call 0x000C37F0
    c.ecx = R32(c.ebp + 0x4u);  // 000C907E mov ecx, [ebp+0x04]
    c.ebx = c.ecx;  // 000C9081 mov ebx, ecx
    c.ebx = c.ebx >> 1u;  // 000C9083 shr ebx, 0x01
    W32(c.ebp + 0x18u, c.eax);  // 000C9085 mov [ebp+0x18], eax
    c.eax = R32(c.ebp + 0x24u);  // 000C9088 mov eax, [ebp+0x24]
    c.esi = 0u;  // 000C908B xor esi, esi
    c.esp = c.esp + 0x4u;  // 000C908D add esp, 0x04
    SetLow8(c.ebx, (c.ebx & 0xFF) & 0x1u);  // 000C9090 and bl, 0x01
    if (c.eax == c.esi) goto loc_000C90B5;  // 000C9095 jz 0x000C90B5
    c.eax = c.eax + 0xFFFu;  // 000C9097 add eax, 0xFFF
    c.eax = c.eax & 0xFFFFF000u;  // 000C909C and eax, 0xFFFFF000
    ua = (c.ebx & 0xFF);
    W32(c.ebp + 0x24u, c.eax);  // 000C90A3 mov [ebp+0x24], eax
    if (ua != 0) goto loc_000C90B5;  // 000C90A6 jnz 0x000C90B5
    Push(c, c.eax);  // 000C90A8 push eax
    Push(c, c.ecx);  // 000C90A9 push ecx
    CallAt(c, 0x000C8250, 0x000C90AF);  // 000C90AA call 0x000C8250
    c.esp = c.esp + 0x8u;  // 000C90AF add esp, 0x08
    W32(c.ebp + 0x20u, c.eax);  // 000C90B2 mov [ebp+0x20], eax
loc_000C90B5:
    if (R32(c.ebp + 0x18u) == c.esi) goto loc_000C90CD;  // 000C90B8 jz 0x000C90CD
    if (R32(c.ebp + 0x24u) != c.esi) {  // 000C90BD jz 0x000C90C4
        if (R32(c.ebp + 0x20u) == c.esi) goto loc_000C90CD;  // 000C90C2 jz 0x000C90CD
    }
    W32(c.ebp, 0x4u);  // 000C90C4 mov dword ptr [ebp], 0x04
    goto loc_000C9111;  // 000C90CB jmp 0x000C9111
loc_000C90CD:
    if ((c.ebx & 0xFF) == 0) {  // 000C90CF jnz 0x000C90DD
        c.ecx = R32(c.ebp + 0x20u);  // 000C90D1 mov ecx, [ebp+0x20]
        Push(c, c.ecx);  // 000C90D4 push ecx
        CallAt(c, 0x000C8380, 0x000C90DA);  // 000C90D5 call 0x000C8380
        c.esp = c.esp + 0x4u;  // 000C90DA add esp, 0x04
    }
    c.edx = R32(c.ebp + 0x18u);  // 000C90DD mov edx, [ebp+0x18]
    Push(c, c.edx);  // 000C90E0 push edx
    CallAt(c, 0x000C3830, 0x000C90E6);  // 000C90E1 call 0x000C3830
    c.esp = c.esp + 0x4u;  // 000C90E6 add esp, 0x04
    W32(c.ebp + 0x18u, c.esi);  // 000C90E9 mov [ebp+0x18], esi
    W32(c.ebp + 0x20u, c.esi);  // 000C90EC mov [ebp+0x20], esi
    c.esi = Pop(c);  // 000C90EF pop esi
    W32(c.ebp, 0xFFFFFFFCu);  // 000C90F0 mov dword ptr [ebp], 0xFFFFFFFC
    c.eax = R32(c.ebp);  // 000C90F7 mov eax, [ebp]
    c.ebx = Pop(c);  // 000C90FA pop ebx
    c.ebp = Pop(c);  // 000C90FB pop ebp
    return Ret(c);  // 000C90FC ret
loc_000C90FD:
    c.esi = Pop(c);  // 000C90FD pop esi
    W32(c.ebp, 0xFFFFFFFBu);  // 000C90FE mov dword ptr [ebp], 0xFFFFFFFB
    c.eax = R32(c.ebp);  // 000C9105 mov eax, [ebp]
    c.ebx = Pop(c);  // 000C9108 pop ebx
    c.ebp = Pop(c);  // 000C9109 pop ebp
    return Ret(c);  // 000C910A ret
loc_000C910B:
    if (R32(c.ebp) != 0x4u) goto loc_000C913A;  // 000C910F jnz 0x000C913A
loc_000C9111:
    c.eax = R32(c.ebp + 0x1Cu);  // 000C9111 mov eax, [ebp+0x1C]
    c.ecx = R32(c.ebp + 0x18u);  // 000C9114 mov ecx, [ebp+0x18]
    c.edx = R32(c.ebp + 0x14u);  // 000C9117 mov edx, [ebp+0x14]
    Push(c, c.eax);  // 000C911A push eax
    c.eax = R32(c.ebp + 0x10u);  // 000C911B mov eax, [ebp+0x10]
    Push(c, c.ecx);  // 000C911E push ecx
    Push(c, c.edx);  // 000C911F push edx
    Push(c, c.eax);  // 000C9120 push eax
    CallAt(c, 0x000CAED0, 0x000C9126);  // 000C9121 call 0x000CAED0
    c.esp = c.esp + 0x10u;  // 000C9126 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.ebp + 0x8u, c.eax);  // 000C912C mov [ebp+0x08], eax
    if (ua == ub) goto loc_000C913A;  // 000C912F jz 0x000C913A
    W32(c.ebp, 0x5u);  // 000C9131 mov dword ptr [ebp], 0x05
    goto loc_000C9140;  // 000C9138 jmp 0x000C9140
loc_000C913A:
    if (R32(c.ebp) != 0x5u) goto loc_000C9168;  // 000C913E jnz 0x000C9168
loc_000C9140:
    c.ecx = R32(c.ebp + 0x8u);  // 000C9140 mov ecx, [ebp+0x08]
    Push(c, c.ecx);  // 000C9143 push ecx
    CallAt(c, 0x000C9DB0, 0x000C9149);  // 000C9144 call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 000C9149 add esp, 0x04
    if (c.eax != 0xFFFFFFFFu) goto loc_000C9168;  // 000C914F jnz 0x000C9168
    W32(c.ebp + 0x8u, c.eax);  // 000C9151 mov [ebp+0x08], eax
    c.eax = R32(c.ebp + 0x24u);  // 000C9154 mov eax, [ebp+0x24]
    c.edx = 0u;  // 000C9157 xor edx, edx
    SetLow8(c.edx, (c.eax == 0) ? 1u : 0u);  // 000C915B setz dl
    c.edx = c.edx * 4 + 0x7u;  // 000C915E lea edx, [edx*4+0x07]
    W32(c.ebp, c.edx);  // 000C9165 mov [ebp], edx
loc_000C9168:
    if (R32(c.ebp) != 0x7u) goto loc_000C919C;  // 000C916C jnz 0x000C919C
    c.eax = R32(c.ebp + 0x24u);  // 000C916E mov eax, [ebp+0x24]
    c.ecx = R32(c.ebp + 0x20u);  // 000C9171 mov ecx, [ebp+0x20]
    c.edx = R32(c.ebp + 0x1Cu);  // 000C9174 mov edx, [ebp+0x1C]
    c.ebx = R32(c.ebp + 0x14u);  // 000C9177 mov ebx, [ebp+0x14]
    Push(c, c.eax);  // 000C917A push eax
    c.eax = R32(c.ebp + 0x10u);  // 000C917B mov eax, [ebp+0x10]
    Push(c, c.ecx);  // 000C917E push ecx
    c.edx = c.edx + c.ebx;  // 000C917F add edx, ebx
    Push(c, c.edx);  // 000C9181 push edx
    Push(c, c.eax);  // 000C9182 push eax
    CallAt(c, 0x000CAED0, 0x000C9188);  // 000C9183 call 0x000CAED0
    c.esp = c.esp + 0x10u;  // 000C9188 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.ebp + 0x8u, c.eax);  // 000C918E mov [ebp+0x08], eax
    if (ua == ub) goto loc_000C919C;  // 000C9191 jz 0x000C919C
    W32(c.ebp, 0x8u);  // 000C9193 mov dword ptr [ebp], 0x08
    goto loc_000C91A2;  // 000C919A jmp 0x000C91A2
loc_000C919C:
    if (R32(c.ebp) != 0x8u) goto loc_000C91BF;  // 000C91A0 jnz 0x000C91BF
loc_000C91A2:
    c.ecx = R32(c.ebp + 0x8u);  // 000C91A2 mov ecx, [ebp+0x08]
    Push(c, c.ecx);  // 000C91A5 push ecx
    CallAt(c, 0x000C9DB0, 0x000C91AB);  // 000C91A6 call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 000C91AB add esp, 0x04
    if (c.eax != 0xFFFFFFFFu) goto loc_000C91BF;  // 000C91B1 jnz 0x000C91BF
    W32(c.ebp + 0x8u, c.eax);  // 000C91B3 mov [ebp+0x08], eax
    W32(c.ebp, 0xBu);  // 000C91B6 mov dword ptr [ebp], 0x0B
    goto loc_000C91C5;  // 000C91BD jmp 0x000C91C5
loc_000C91BF:
    if (R32(c.ebp) != 0xBu) goto loc_000C91D5;  // 000C91C3 jnz 0x000C91D5
loc_000C91C5:
    Push(c, c.ebp);  // 000C91C5 push ebp
    W32(c.ebp, 0x1u);  // 000C91C6 mov dword ptr [ebp], 0x01
    CallAt(c, 0x000C8DE0, 0x000C91D2);  // 000C91CD call 0x000C8DE0
    c.esp = c.esp + 0x4u;  // 000C91D2 add esp, 0x04
loc_000C91D5:
    c.esi = Pop(c);  // 000C91D5 pop esi
    c.ebx = Pop(c);  // 000C91D6 pop ebx
loc_000C91D7:
    c.eax = R32(c.ebp);  // 000C91D7 mov eax, [ebp]
    c.ebp = Pop(c);  // 000C91DA pop ebp
    return Ret(c);  // 000C91DB ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000C3850) { decomp::SndSys_Init(ctx); }
DECOMP_FUNC(000C3D00) { decomp::SndVoice_Create(ctx); }
DECOMP_FUNC(000C6790) { decomp::SndVoice_SetMixBins(ctx); }
DECOMP_FUNC(000C7020) { decomp::SndStream_SetFormat(ctx); }
DECOMP_FUNC(000C7300) { decomp::SndVoice_SetupBuffer(ctx); }
DECOMP_FUNC(000C7490) { decomp::SndSys_InitDirectSound(ctx); }
DECOMP_FUNC(000C7540) { decomp::SndStream_Update(ctx); }
DECOMP_FUNC(000C8FA0) { decomp::SndBank_PollLoad(ctx); }
