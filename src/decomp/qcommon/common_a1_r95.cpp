// qcommon / common, agent 1 round 95: a file read whole, the clock, the events, the weapon's words, two kernel jumps
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// Sys_FileRead (00093A50): (the path and three more words) a file read whole through the hook [0x9098D8] or, without one, opened as a file of d:\ and read into an allocated buffer
void Sys_FileRead(X86Context& c) {
    c.eax = R32(0x9098D8u);  // 00093A50 mov eax, [0x009098D8]
    c.esp = c.esp - 0x204u;  // 00093A55 sub esp, 0x204
    if (c.eax != 0) {  // 00093A5D jz 0x00093A8B
        c.ecx = R32(c.esp + 0x214u);  // 00093A5F mov ecx, [esp+0x214]
        c.edx = R32(c.esp + 0x210u);  // 00093A66 mov edx, [esp+0x210]
        Push(c, c.ecx);  // 00093A6D push ecx
        c.ecx = R32(c.esp + 0x210u);  // 00093A6E mov ecx, [esp+0x210]
        Push(c, c.edx);  // 00093A75 push edx
        c.edx = R32(c.esp + 0x210u);  // 00093A76 mov edx, [esp+0x210]
        Push(c, c.ecx);  // 00093A7D push ecx
        Push(c, c.edx);  // 00093A7E push edx
        CallAt(c, c.eax, 0x00093A81);  // 00093A7F call eax
        c.esp = c.esp + 0x10u;  // 00093A81 add esp, 0x10
        c.esp = c.esp + 0x204u;  // 00093A84 add esp, 0x204
        return Ret(c);  // 00093A8A ret
    }
    c.eax = 0x8BB660u;  // 00093A8B mov eax, 0x8BB660
    c.edx = c.eax + 0x1u;  // 00093A90 lea edx, [eax+0x01]
loc_00093A93:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00093A93 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00093A95 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00093A93;  // 00093A98 jnz 0x00093A93
    Push(c, c.esi);  // 00093A9A push esi
    c.esi = R32(c.esp + 0x20Cu);  // 00093A9B mov esi, [esp+0x20C]
    c.eax = c.eax - c.edx;  // 00093AA2 sub eax, edx
    Push(c, c.eax);  // 00093AA4 push eax
    Push(c, 0x8BB660u);  // 00093AA5 push 0x8BB660
    Push(c, c.esi);  // 00093AAA push esi
    CallAt(c, 0x001EEAF0, 0x00093AB0);  // 00093AAB call 0x001EEAF0
    c.esp = c.esp + 0xCu;  // 00093AB0 add esp, 0x0C
    if (c.eax == 0) goto loc_00093AD1;  // 00093AB5 jz 0x00093AD1
    c.eax = 0u;  // 00093AB7 xor eax, eax
    // 00093AB9 lea esp, [esp] (filler)
loc_00093AC0:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8BB660u)));  // 00093AC0 mov cl, byte ptr [eax+0x8BB660]
    W8(c.esp + c.eax * 1 + 0x8u, uint8_t((c.ecx & 0xFF)));  // 00093AC6 mov byte ptr [esp+eax*1+0x08], cl
    c.eax = c.eax + 1u;  // 00093ACA inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00093AC0;  // 00093ACD jnz 0x00093AC0
    goto loc_00093AD6;  // 00093ACF jmp 0x00093AD6
loc_00093AD1:
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 00093AD1 mov byte ptr [esp+0x08], 0x00
loc_00093AD6:
    c.eax = c.esi;  // 00093AD6 mov eax, esi
    c.edx = c.esi;  // 00093AD8 mov edx, esi
    // 00093ADA lea ebx, [ebx] (filler)
loc_00093AE0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00093AE0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00093AE2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00093AE0;  // 00093AE5 jnz 0x00093AE0
    Push(c, c.edi);  // 00093AE7 push edi
    c.edi = c.esp + 0xCu;  // 00093AE8 lea edi, [esp+0x0C]
    c.eax = c.eax - c.edx;  // 00093AEC sub eax, edx
    c.edi = c.edi - 1u;  // 00093AEE dec edi
loc_00093AF0:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 00093AF0 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 00093AF3 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_00093AF0;  // 00093AF6 jnz 0x00093AF0
    c.ecx = c.eax;  // 00093AF8 mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 00093AFA shr ecx, 0x02
    Push(c, 0x0u);  // 00093AFD push 0x00
    c.esi = c.edx;  // 00093AFF mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 00093B01 rep movsd
    Push(c, 0x8000080u);  // 00093B03 push 0x8000080
    Push(c, 0x3u);  // 00093B08 push 0x03
    Push(c, 0x0u);  // 00093B0A push 0x00
    Push(c, 0x1u);  // 00093B0C push 0x01
    c.ecx = c.eax;  // 00093B0E mov ecx, eax
    Push(c, 0x80000000u);  // 00093B10 push 0x80000000
    c.eax = c.esp + 0x24u;  // 00093B15 lea eax, [esp+0x24]
    c.ecx = c.ecx & 0x3u;  // 00093B19 and ecx, 0x03
    Push(c, c.eax);  // 00093B1C push eax
    x86_rep_movs(c, kernel::g_base, 1);  // 00093B1D rep movsb
    CallAt(c, 0x001E7D56, 0x00093B24);  // 00093B1F call 0x001E7D56
    c.esi = c.eax;  // 00093B24 mov esi, eax
    if (c.esi == 0xFFFFFFFFu) {  // 00093B29 jnz 0x00093B36
        c.edi = Pop(c);  // 00093B2B pop edi
        SetLow8(c.eax, 0u);  // 00093B2C xor al, al
        c.esi = Pop(c);  // 00093B2E pop esi
        c.esp = c.esp + 0x204u;  // 00093B2F add esp, 0x204
        return Ret(c);  // 00093B35 ret
    }
    Push(c, 0x0u);  // 00093B36 push 0x00
    Push(c, c.esi);  // 00093B38 push esi
    CallAt(c, 0x001E84E1, 0x00093B3E);  // 00093B39 call 0x001E84E1
    c.ecx = R32(c.esp + 0x21Cu);  // 00093B3E mov ecx, [esp+0x21C]
    c.edx = R32(c.esp + 0x218u);  // 00093B45 mov edx, [esp+0x218]
    c.edi = R32(c.esp + 0x214u);  // 00093B4C mov edi, [esp+0x214]
    Push(c, c.ecx);  // 00093B53 push ecx
    Push(c, c.edx);  // 00093B54 push edx
    Push(c, c.eax);  // 00093B55 push eax
    W32(c.edi + 0x4u, c.eax);  // 00093B56 mov [edi+0x04], eax
    CallAt(c, 0x00093950, 0x00093B5E);  // 00093B59 call 0x00093950
    c.edx = R32(c.edi + 0x4u);  // 00093B5E mov edx, [edi+0x04]
    c.esp = c.esp + 0xCu;  // 00093B61 add esp, 0x0C
    Push(c, 0x0u);  // 00093B64 push 0x00
    c.ecx = c.esp + 0xCu;  // 00093B66 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00093B6A push ecx
    Push(c, c.edx);  // 00093B6B push edx
    Push(c, c.eax);  // 00093B6C push eax
    Push(c, c.esi);  // 00093B6D push esi
    W32(c.edi, c.eax);  // 00093B6E mov [edi], eax
    CallAt(c, 0x001E7F2A, 0x00093B75);  // 00093B70 call 0x001E7F2A
    Push(c, c.esi);  // 00093B75 push esi
    CallAt(c, 0x001E7B0B, 0x00093B7B);  // 00093B76 call 0x001E7B0B
    c.edi = Pop(c);  // 00093B7B pop edi
    SetLow8(c.eax, 0x1u);  // 00093B7C mov al, 0x01
    c.esi = Pop(c);  // 00093B7E pop esi
    c.esp = c.esp + 0x204u;  // 00093B7F add esp, 0x204
    return Ret(c);  // 00093B85 ret
}

// XcKeyTable_Thunk (001E6D20): (what the kernel's function takes) the jump through [0x7B3020] to the kernel's XcKeyTable
void XcKeyTable_Thunk(X86Context& c) {
    return Jump(c, R32(0x7B3020u));  // 001E6D20 jmp [0x007B3020]
}

// XcSHAUpdate_Thunk (001E6D50): (what the kernel's function takes) the jump through [0x7B304C] to the kernel's XcSHAUpdate
void XcSHAUpdate_Thunk(X86Context& c) {
    return Jump(c, R32(0x7B304Cu));  // 001E6D50 jmp [0x007B304C]
}

// Mem_ZlibAlloc (00296820): (the count, the size, the flags) an allocation callback: from the level's own pool while it loads, else from the heap the flags name
void Mem_ZlibAlloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0xCu);  // 00296820 mov edx, [esp+0x0C]
    Push(c, c.ebx);  // 00296824 push ebx
    c.ebx = 0u;  // 00296825 xor ebx, ebx
    ua = c.edx; ub = c.ebx;
    Push(c, c.esi);  // 00296829 push esi
    Push(c, c.edi);  // 0029682A push edi
    if (ua != ub) goto loc_0029688D;  // 0029682B jnz 0x0029688D
    ua = uint32_t(R8(0x95F5D0u)); ub = (c.ebx & 0xFF);
    c.eax = R32(0x909948u);  // 00296833 mov eax, [0x00909948]
    if (ua == ub) {  // 00296838 jnz 0x0029683E
        if (c.eax == c.ebx) goto loc_0029688D;  // 0029683C jz 0x0029688D
    }
    if (uint32_t(R8(0x95F5D1u)) != (c.ebx & 0xFF)) {  // 00296844 jz 0x00296852
        W8(0x95F5D0u, uint8_t((c.ebx & 0xFF)));  // 00296846 mov byte ptr [0x0095F5D0], bl
        W8(0x95F5D1u, uint8_t((c.ebx & 0xFF)));  // 0029684C mov byte ptr [0x0095F5D1], bl
    }
    c.ecx = R32(0x95F638u);  // 00296852 mov ecx, [0x0095F638]
    if (c.ecx == c.ebx) goto loc_0029688D;  // 0029685A jz 0x0029688D
    if (c.eax != c.ebx) {  // 0029685E jz 0x00296877
        c.esi = R32(c.esp + 0x10u);  // 00296860 mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x14u);  // 00296864 mov edi, [esp+0x14]
        c.ebx = R32(0x8BB764u);  // 00296868 mov ebx, [0x008BB764]
        CallAt(c, 0x00236BF0, 0x00296873);  // 0029686E call 0x00236BF0
        c.edi = Pop(c);  // 00296873 pop edi
        c.esi = Pop(c);  // 00296874 pop esi
        c.ebx = Pop(c);  // 00296875 pop ebx
        return Ret(c);  // 00296876 ret
    }
    CallAt(c, 0x0028C700, 0x0029687C);  // 00296877 call 0x0028C700
    c.esi = R32(c.esp + 0x10u);  // 0029687C mov esi, [esp+0x10]
    c.edi = R32(c.esp + 0x14u);  // 00296880 mov edi, [esp+0x14]
    CallAt(c, 0x0028C560, 0x00296889);  // 00296884 call 0x0028C560
    c.edi = Pop(c);  // 00296889 pop edi
    c.esi = Pop(c);  // 0029688A pop esi
    c.ebx = Pop(c);  // 0029688B pop ebx
    return Ret(c);  // 0029688C ret
loc_0029688D:
    c.esi = 0u;  // 0029688D xor esi, esi
    if (c.edx == c.ebx) goto loc_002968AA;  // 00296891 jz 0x002968AA
    if ((c.edx & 0x20000u) != 0) {  // 00296899 jz 0x0029689F
        Push(c, 0x2u);  // 0029689B push 0x02
        goto loc_002968A0;  // 0029689D jmp 0x002968A0
    }
    Push(c, c.ebx);  // 0029689F push ebx
loc_002968A0:
    CallAt(c, 0x00042AC0, 0x002968A5);  // 002968A0 call 0x00042AC0
    c.esp = c.esp + 0x4u;  // 002968A5 add esp, 0x04
    c.esi = c.eax;  // 002968A8 mov esi, eax
loc_002968AA:
    c.eax = R32(c.esp + 0x10u);  // 002968AA mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 002968AE mov ecx, [esp+0x14]
    Push(c, c.eax);  // 002968B2 push eax
    Push(c, c.ecx);  // 002968B3 push ecx
    CallAt(c, 0x00042C50, 0x002968B9);  // 002968B4 call 0x00042C50
    c.esp = c.esp + 0x8u;  // 002968B9 add esp, 0x08
    ua = c.esi; ub = c.ebx;
    c.edi = c.eax;  // 002968BE mov edi, eax
    if (ua != ub) {  // 002968C0 jz 0x002968CB
        Push(c, c.esi);  // 002968C2 push esi
        CallAt(c, 0x00042CA0, 0x002968C8);  // 002968C3 call 0x00042CA0
        c.esp = c.esp + 0x4u;  // 002968C8 add esp, 0x04
    }
    if (c.edi == c.ebx) {  // 002968CD jnz 0x002968D0
        x86_trap(c, 0x2968CF, "int3");  // 002968CF int3
    }
    c.eax = c.edi;  // 002968D0 mov eax, edi
    c.edi = Pop(c);  // 002968D2 pop edi
    c.esi = Pop(c);  // 002968D3 pop esi
    c.ebx = Pop(c);  // 002968D4 pop ebx
    return Ret(c);  // 002968D5 ret
}

// Com_FlushEvents (0029C6B0): () the events read and handled until none is left; answers the last one's time
void Com_FlushEvents(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x30u;  // 0029C6B0 sub esp, 0x30
    Push(c, c.ebx);  // 0029C6B3 push ebx
    Push(c, c.esi);  // 0029C6B4 push esi
    Push(c, c.edi);  // 0029C6B5 push edi
loc_0029C6B6:
    c.ebx = c.esp + 0x24u;  // 0029C6B6 lea ebx, [esp+0x24]
    CallAt(c, 0x00299890, 0x0029C6BF);  // 0029C6BA call 0x00299890
    c.esi = R32(c.eax + 0x8u);  // 0029C6BF mov esi, [eax+0x08]
    c.ecx = R32(c.eax + 0x4u);  // 0029C6C2 mov ecx, [eax+0x04]
    ua = c.ecx;
    c.edx = R32(c.eax);  // 0029C6C7 mov edx, [eax]
    W32(c.esp + 0x14u, c.esi);  // 0029C6C9 mov [esp+0x14], esi
    c.esi = R32(c.eax + 0xCu);  // 0029C6CD mov esi, [eax+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 0029C6D0 mov [esp+0x18], esi
    c.esi = R32(c.eax + 0x10u);  // 0029C6D4 mov esi, [eax+0x10]
    c.eax = R32(c.eax + 0x14u);  // 0029C6D7 mov eax, [eax+0x14]
    W32(c.esp + 0xCu, c.edx);  // 0029C6DA mov [esp+0x0C], edx
    W32(c.esp + 0x10u, c.ecx);  // 0029C6DE mov [esp+0x10], ecx
    W32(c.esp + 0x1Cu, c.esi);  // 0029C6E2 mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.eax);  // 0029C6E6 mov [esp+0x20], eax
    if (ua != 0) {  // 0029C6EA jz 0x0029C6F7
        c.edi = c.esp + 0xCu;  // 0029C6EC lea edi, [esp+0x0C]
        CallAt(c, 0x00299800, 0x0029C6F5);  // 0029C6F0 call 0x00299800
        goto loc_0029C6B6;  // 0029C6F5 jmp 0x0029C6B6
    }
    c.edi = Pop(c);  // 0029C6F7 pop edi
    c.esi = Pop(c);  // 0029C6F8 pop esi
    c.eax = c.edx;  // 0029C6F9 mov eax, edx
    c.ebx = Pop(c);  // 0029C6FB pop ebx
    c.esp = c.esp + 0x30u;  // 0029C6FC add esp, 0x30
    return Ret(c);  // 0029C6FF ret
}

// Weapon_ParseEnumField (002AD160): (the weapon, the text, the field's type) a weapon's field read as a word of a list by its type 8 to 14 and its number stored; an unknown word is an error
void Weapon_ParseEnumField(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0xCu);  // 002AD160 mov ecx, [esp+0x0C]
    c.eax = c.ecx - 0x8u;  // 002AD164 lea eax, [ecx-0x08]
    ua = c.eax; ub = 0x6u;
    Push(c, c.esi);  // 002AD16A push esi
    Push(c, c.edi);  // 002AD16B push edi
    if (ua > ub) goto loc_002AD3DC;  // 002AD16C jnbe 0x002AD3DC
    switch (R32(c.eax * 4 + 0x2AD3FCu)) {  // 002AD172 jmp [eax*4+0x2AD3FC]
    case 0x2AD179u: goto loc_002AD179;
    case 0x2AD1D0u: goto loc_002AD1D0;
    case 0x2AD226u: goto loc_002AD226;
    case 0x2AD280u: goto loc_002AD280;
    case 0x2AD2D6u: goto loc_002AD2D6;
    case 0x2AD330u: goto loc_002AD330;
    case 0x2AD382u: goto loc_002AD382;
    default: return Jump(c, R32(c.eax * 4 + 0x2AD3FCu));
    }
loc_002AD179:
    c.edi = R32(c.esp + 0x10u);  // 002AD179 mov edi, [esp+0x10]
    c.esi = 0u;  // 002AD17D xor esi, esi
loc_002AD180:
    c.eax = R32(c.esi * 4 + 0x8D237Cu);  // 002AD180 mov eax, [esi*4+0x8D237C]
    Push(c, c.eax);  // 002AD187 push eax
    Push(c, c.edi);  // 002AD188 push edi
    CallAt(c, 0x001F1443, 0x002AD18E);  // 002AD189 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002AD18E add esp, 0x08
    if (c.eax != 0) {  // 002AD193 jz 0x002AD19D
        c.esi = c.esi + 1u;  // 002AD195 inc esi
        if (int32_t(c.esi) < int32_t(0x6u)) goto loc_002AD180;  // 002AD199 jl 0x002AD180
        goto loc_002AD1A7;  // 002AD19B jmp 0x002AD1A7
    }
    c.ecx = R32(c.esp + 0xCu);  // 002AD19D mov ecx, [esp+0x0C]
    W32(c.ecx + 0x94u, c.esi);  // 002AD1A1 mov [ecx+0x94], esi
loc_002AD1A7:
    if (c.esi != 0x6u) goto loc_002AD3D4;  // 002AD1AA jnz 0x002AD3D4
    c.edx = R32(c.esp + 0xCu);  // 002AD1B0 mov edx, [esp+0x0C]
    c.eax = R32(c.edx + 0x8u);  // 002AD1B4 mov eax, [edx+0x08]
    Push(c, c.eax);  // 002AD1B7 push eax
    Push(c, c.edi);  // 002AD1B8 push edi
    Push(c, 0x835738u);  // 002AD1B9 push 0x835738
    Push(c, 0x1u);  // 002AD1BE push 0x01
    CallAt(c, 0x002938F0, 0x002AD1C5);  // 002AD1C0 call 0x002938F0
    c.esp = c.esp + 0x10u;  // 002AD1C5 add esp, 0x10
    c.edi = Pop(c);  // 002AD1C8 pop edi
    c.eax = 0x1u;  // 002AD1C9 mov eax, 0x01
    c.esi = Pop(c);  // 002AD1CE pop esi
    return Ret(c);  // 002AD1CF ret
loc_002AD1D0:
    c.edi = R32(c.esp + 0x10u);  // 002AD1D0 mov edi, [esp+0x10]
    c.esi = 0u;  // 002AD1D4 xor esi, esi
loc_002AD1D6:
    c.ecx = R32(c.esi * 4 + 0x8D23D0u);  // 002AD1D6 mov ecx, [esi*4+0x8D23D0]
    Push(c, c.ecx);  // 002AD1DD push ecx
    Push(c, c.edi);  // 002AD1DE push edi
    CallAt(c, 0x001F1443, 0x002AD1E4);  // 002AD1DF call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002AD1E4 add esp, 0x08
    if (c.eax != 0) {  // 002AD1E9 jz 0x002AD1F3
        c.esi = c.esi + 1u;  // 002AD1EB inc esi
        if (int32_t(c.esi) < int32_t(0xDu)) goto loc_002AD1D6;  // 002AD1EF jl 0x002AD1D6
        goto loc_002AD1FD;  // 002AD1F1 jmp 0x002AD1FD
    }
    c.edx = R32(c.esp + 0xCu);  // 002AD1F3 mov edx, [esp+0x0C]
    W32(c.edx + 0x98u, c.esi);  // 002AD1F7 mov [edx+0x98], esi
loc_002AD1FD:
    if (c.esi != 0xDu) goto loc_002AD3D4;  // 002AD200 jnz 0x002AD3D4
    c.eax = R32(c.esp + 0xCu);  // 002AD206 mov eax, [esp+0x0C]
    c.ecx = R32(c.eax + 0x8u);  // 002AD20A mov ecx, [eax+0x08]
    Push(c, c.ecx);  // 002AD20D push ecx
    Push(c, c.edi);  // 002AD20E push edi
    Push(c, 0x835714u);  // 002AD20F push 0x835714
    Push(c, 0x1u);  // 002AD214 push 0x01
    CallAt(c, 0x002938F0, 0x002AD21B);  // 002AD216 call 0x002938F0
    c.esp = c.esp + 0x10u;  // 002AD21B add esp, 0x10
    c.edi = Pop(c);  // 002AD21E pop edi
    c.eax = 0x1u;  // 002AD21F mov eax, 0x01
    c.esi = Pop(c);  // 002AD224 pop esi
    return Ret(c);  // 002AD225 ret
loc_002AD226:
    c.edi = R32(c.esp + 0x10u);  // 002AD226 mov edi, [esp+0x10]
    c.esi = 0u;  // 002AD22A xor esi, esi
    // 002AD22C lea esp, [esp] (filler)
loc_002AD230:
    c.edx = R32(c.esi * 4 + 0x8D2404u);  // 002AD230 mov edx, [esi*4+0x8D2404]
    Push(c, c.edx);  // 002AD237 push edx
    Push(c, c.edi);  // 002AD238 push edi
    CallAt(c, 0x001F1443, 0x002AD23E);  // 002AD239 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002AD23E add esp, 0x08
    if (c.eax != 0) {  // 002AD243 jz 0x002AD24D
        c.esi = c.esi + 1u;  // 002AD245 inc esi
        if (int32_t(c.esi) < int32_t(0x6u)) goto loc_002AD230;  // 002AD249 jl 0x002AD230
        goto loc_002AD257;  // 002AD24B jmp 0x002AD257
    }
    c.eax = R32(c.esp + 0xCu);  // 002AD24D mov eax, [esp+0x0C]
    W32(c.eax + 0xA8u, c.esi);  // 002AD251 mov [eax+0xA8], esi
loc_002AD257:
    if (c.esi != 0x6u) goto loc_002AD3D4;  // 002AD25A jnz 0x002AD3D4
    c.ecx = R32(c.esp + 0xCu);  // 002AD260 mov ecx, [esp+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 002AD264 mov edx, [ecx+0x08]
    Push(c, c.edx);  // 002AD267 push edx
    Push(c, c.edi);  // 002AD268 push edi
    Push(c, 0x8356F0u);  // 002AD269 push 0x8356F0
    Push(c, 0x1u);  // 002AD26E push 0x01
    CallAt(c, 0x002938F0, 0x002AD275);  // 002AD270 call 0x002938F0
    c.esp = c.esp + 0x10u;  // 002AD275 add esp, 0x10
    c.edi = Pop(c);  // 002AD278 pop edi
    c.eax = 0x1u;  // 002AD279 mov eax, 0x01
    c.esi = Pop(c);  // 002AD27E pop esi
    return Ret(c);  // 002AD27F ret
loc_002AD280:
    c.edi = R32(c.esp + 0x10u);  // 002AD280 mov edi, [esp+0x10]
    c.esi = 0u;  // 002AD284 xor esi, esi
loc_002AD286:
    c.eax = R32(c.esi * 4 + 0x8D2394u);  // 002AD286 mov eax, [esi*4+0x8D2394]
    Push(c, c.eax);  // 002AD28D push eax
    Push(c, c.edi);  // 002AD28E push edi
    CallAt(c, 0x001F1443, 0x002AD294);  // 002AD28F call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002AD294 add esp, 0x08
    if (c.eax != 0) {  // 002AD299 jz 0x002AD2A3
        c.esi = c.esi + 1u;  // 002AD29B inc esi
        if (int32_t(c.esi) < int32_t(0x5u)) goto loc_002AD286;  // 002AD29F jl 0x002AD286
        goto loc_002AD2AD;  // 002AD2A1 jmp 0x002AD2AD
    }
    c.ecx = R32(c.esp + 0xCu);  // 002AD2A3 mov ecx, [esp+0x0C]
    W32(c.ecx + 0x638u, c.esi);  // 002AD2A7 mov [ecx+0x638], esi
loc_002AD2AD:
    if (c.esi != 0x5u) goto loc_002AD3D4;  // 002AD2B0 jnz 0x002AD3D4
    c.edx = R32(c.esp + 0xCu);  // 002AD2B6 mov edx, [esp+0x0C]
    c.eax = R32(c.edx + 0x8u);  // 002AD2BA mov eax, [edx+0x08]
    Push(c, c.eax);  // 002AD2BD push eax
    Push(c, c.edi);  // 002AD2BE push edi
    Push(c, 0x8356C0u);  // 002AD2BF push 0x8356C0
    Push(c, 0x1u);  // 002AD2C4 push 0x01
    CallAt(c, 0x002938F0, 0x002AD2CB);  // 002AD2C6 call 0x002938F0
    c.esp = c.esp + 0x10u;  // 002AD2CB add esp, 0x10
    c.edi = Pop(c);  // 002AD2CE pop edi
    c.eax = 0x1u;  // 002AD2CF mov eax, 0x01
    c.esi = Pop(c);  // 002AD2D4 pop esi
    return Ret(c);  // 002AD2D5 ret
loc_002AD2D6:
    c.edi = R32(c.esp + 0x10u);  // 002AD2D6 mov edi, [esp+0x10]
    c.esi = 0u;  // 002AD2DA xor esi, esi
    // 002AD2DC lea esp, [esp] (filler)
loc_002AD2E0:
    c.ecx = R32(c.esi * 4 + 0x8D23A8u);  // 002AD2E0 mov ecx, [esi*4+0x8D23A8]
    Push(c, c.ecx);  // 002AD2E7 push ecx
    Push(c, c.edi);  // 002AD2E8 push edi
    CallAt(c, 0x001F1443, 0x002AD2EE);  // 002AD2E9 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002AD2EE add esp, 0x08
    if (c.eax != 0) {  // 002AD2F3 jz 0x002AD2FD
        c.esi = c.esi + 1u;  // 002AD2F5 inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002AD2E0;  // 002AD2F9 jl 0x002AD2E0
        goto loc_002AD307;  // 002AD2FB jmp 0x002AD307
    }
    c.edx = R32(c.esp + 0xCu);  // 002AD2FD mov edx, [esp+0x0C]
    W32(c.edx + 0x9Cu, c.esi);  // 002AD301 mov [edx+0x9C], esi
loc_002AD307:
    if (c.esi != 0x7u) goto loc_002AD3D4;  // 002AD30A jnz 0x002AD3D4
    c.eax = R32(c.esp + 0xCu);  // 002AD310 mov eax, [esp+0x0C]
    c.ecx = R32(c.eax + 0x8u);  // 002AD314 mov ecx, [eax+0x08]
    Push(c, c.ecx);  // 002AD317 push ecx
    Push(c, c.edi);  // 002AD318 push edi
    Push(c, 0x83569Cu);  // 002AD319 push 0x83569C
    Push(c, 0x1u);  // 002AD31E push 0x01
    CallAt(c, 0x002938F0, 0x002AD325);  // 002AD320 call 0x002938F0
    c.esp = c.esp + 0x10u;  // 002AD325 add esp, 0x10
    c.edi = Pop(c);  // 002AD328 pop edi
    c.eax = 0x1u;  // 002AD329 mov eax, 0x01
    c.esi = Pop(c);  // 002AD32E pop esi
    return Ret(c);  // 002AD32F ret
loc_002AD330:
    c.edi = R32(c.esp + 0x10u);  // 002AD330 mov edi, [esp+0x10]
    c.esi = 0u;  // 002AD334 xor esi, esi
loc_002AD336:
    c.edx = R32(c.esi * 4 + 0x8D23C4u);  // 002AD336 mov edx, [esi*4+0x8D23C4]
    Push(c, c.edx);  // 002AD33D push edx
    Push(c, c.edi);  // 002AD33E push edi
    CallAt(c, 0x001F1443, 0x002AD344);  // 002AD33F call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002AD344 add esp, 0x08
    if (c.eax != 0) {  // 002AD349 jz 0x002AD353
        c.esi = c.esi + 1u;  // 002AD34B inc esi
        if (int32_t(c.esi) < int32_t(0x3u)) goto loc_002AD336;  // 002AD34F jl 0x002AD336
        goto loc_002AD35D;  // 002AD351 jmp 0x002AD35D
    }
    c.eax = R32(c.esp + 0xCu);  // 002AD353 mov eax, [esp+0x0C]
    W32(c.eax + 0xA4u, c.esi);  // 002AD357 mov [eax+0xA4], esi
loc_002AD35D:
    if (c.esi != 0x3u) goto loc_002AD3D4;  // 002AD360 jnz 0x002AD3D4
    c.ecx = R32(c.esp + 0xCu);  // 002AD362 mov ecx, [esp+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 002AD366 mov edx, [ecx+0x08]
    Push(c, c.edx);  // 002AD369 push edx
    Push(c, c.edi);  // 002AD36A push edi
    Push(c, 0x835674u);  // 002AD36B push 0x835674
    Push(c, 0x1u);  // 002AD370 push 0x01
    CallAt(c, 0x002938F0, 0x002AD377);  // 002AD372 call 0x002938F0
    c.esp = c.esp + 0x10u;  // 002AD377 add esp, 0x10
    c.edi = Pop(c);  // 002AD37A pop edi
    c.eax = 0x1u;  // 002AD37B mov eax, 0x01
    c.esi = Pop(c);  // 002AD380 pop esi
    return Ret(c);  // 002AD381 ret
loc_002AD382:
    c.edi = R32(c.esp + 0x10u);  // 002AD382 mov edi, [esp+0x10]
    c.esi = 0u;  // 002AD386 xor esi, esi
    goto loc_002AD390;  // 002AD388 jmp 0x002AD390
loc_002AD390:
    c.eax = R32(c.esi * 4 + 0x8D241Cu);  // 002AD390 mov eax, [esi*4+0x8D241C]
    Push(c, c.eax);  // 002AD397 push eax
    Push(c, c.edi);  // 002AD398 push edi
    CallAt(c, 0x001F1443, 0x002AD39E);  // 002AD399 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002AD39E add esp, 0x08
    if (c.eax != 0) {  // 002AD3A3 jz 0x002AD3AD
        c.esi = c.esi + 1u;  // 002AD3A5 inc esi
        if (int32_t(c.esi) < int32_t(0x9u)) goto loc_002AD390;  // 002AD3A9 jl 0x002AD390
        goto loc_002AD3B7;  // 002AD3AB jmp 0x002AD3B7
    }
    c.ecx = R32(c.esp + 0xCu);  // 002AD3AD mov ecx, [esp+0x0C]
    W32(c.ecx + 0x73Cu, c.esi);  // 002AD3B1 mov [ecx+0x73C], esi
loc_002AD3B7:
    if (c.esi != 0x9u) goto loc_002AD3D4;  // 002AD3BA jnz 0x002AD3D4
    c.edx = R32(c.esp + 0xCu);  // 002AD3BC mov edx, [esp+0x0C]
    c.eax = R32(c.edx + 0x8u);  // 002AD3C0 mov eax, [edx+0x08]
    Push(c, c.eax);  // 002AD3C3 push eax
    Push(c, c.edi);  // 002AD3C4 push edi
    Push(c, 0x835648u);  // 002AD3C5 push 0x835648
    Push(c, 0x1u);  // 002AD3CA push 0x01
    CallAt(c, 0x002938F0, 0x002AD3D1);  // 002AD3CC call 0x002938F0
    c.esp = c.esp + 0x10u;  // 002AD3D1 add esp, 0x10
loc_002AD3D4:
    c.edi = Pop(c);  // 002AD3D4 pop edi
    c.eax = 0x1u;  // 002AD3D5 mov eax, 0x01
    c.esi = Pop(c);  // 002AD3DA pop esi
    return Ret(c);  // 002AD3DB ret
loc_002AD3DC:
    c.edx = R32(c.esp + 0xCu);  // 002AD3DC mov edx, [esp+0x0C]
    c.eax = R32(c.edx + 0x8u);  // 002AD3E0 mov eax, [edx+0x08]
    Push(c, c.eax);  // 002AD3E3 push eax
    Push(c, c.ecx);  // 002AD3E4 push ecx
    Push(c, 0x83562Cu);  // 002AD3E5 push 0x83562C
    Push(c, 0x1u);  // 002AD3EA push 0x01
    CallAt(c, 0x002938F0, 0x002AD3F1);  // 002AD3EC call 0x002938F0
    c.esp = c.esp + 0x10u;  // 002AD3F1 add esp, 0x10
    c.edi = Pop(c);  // 002AD3F4 pop edi
    c.eax = 0u;  // 002AD3F5 xor eax, eax
    c.esi = Pop(c);  // 002AD3F7 pop esi
    return Ret(c);  // 002AD3F8 ret
}

// Sys_MillisecondsRaw (002B1CA0): () the milliseconds since the start from the processor's clock (rdtsc), its base taken at the first call
void Sys_MillisecondsRaw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(0x8FEF19u)));  // 002B1CA0 mov al, byte ptr [0x008FEF19]
    c.esp = c.esp - 0xCu;  // 002B1CA5 sub esp, 0x0C
    ua = (c.eax & 0xFF);
    Push(c, c.ebp);  // 002B1CAA push ebp
    Push(c, c.esi);  // 002B1CAB push esi
    Push(c, c.edi);  // 002B1CAC push edi
    if (ua != 0) {  // 002B1CAD jz 0x002B1CDD
        { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 002B1CAF rdtsc
        W32(c.esp + 0x10u, c.eax);  // 002B1CB1 mov [esp+0x10], eax
        W32(c.esp + 0xCu, c.edx);  // 002B1CB5 mov [esp+0x0C], edx
        c.eax = R32(c.esp + 0x10u);  // 002B1CB9 mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0xCu);  // 002B1CBD mov ecx, [esp+0x0C]
        c.esi = 0u;  // 002B1CC1 xor esi, esi
        c.edx = 0u;  // 002B1CC3 xor edx, edx
        c.esi = c.esi | c.eax;  // 002B1CC5 or esi, eax
        c.ecx = c.ecx | c.edx;  // 002B1CC7 or ecx, edx
        W32(0x98B7F8u, c.esi);  // 002B1CC9 mov [0x0098B7F8], esi
        W32(0x98B7FCu, c.ecx);  // 002B1CCF mov [0x0098B7FC], ecx
        W8(0x8FEF19u, uint8_t((c.edx & 0xFF)));  // 002B1CD5 mov byte ptr [0x008FEF19], dl
        goto loc_002B1CE9;  // 002B1CDB jmp 0x002B1CE9
    }
    c.ecx = R32(0x98B7FCu);  // 002B1CDD mov ecx, [0x0098B7FC]
    c.esi = R32(0x98B7F8u);  // 002B1CE3 mov esi, [0x0098B7F8]
loc_002B1CE9:
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 002B1CE9 rdtsc
    W32(c.esp + 0xCu, c.eax);  // 002B1CEB mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.edx);  // 002B1CEF mov [esp+0x10], edx
    c.eax = R32(c.esp + 0x10u);  // 002B1CF3 mov eax, [esp+0x10]
    c.edi = R32(c.esp + 0xCu);  // 002B1CF7 mov edi, [esp+0x0C]
    c.ebp = 0u;  // 002B1CFB xor ebp, ebp
    c.edx = 0u;  // 002B1CFD xor edx, edx
    c.eax = c.eax | c.ebp;  // 002B1CFF or eax, ebp
    c.edx = c.edx | c.edi;  // 002B1D01 or edx, edi
    ua = c.edx; ub = c.esi;
    c.edx = c.edx - c.esi;  // 002B1D03 sub edx, esi
    c.eax = c.eax - c.ecx - ((ua < ub) ? 1u : 0u);  // 002B1D05 sbb eax, ecx
    c.ecx = c.eax;  // 002B1D07 mov ecx, eax
    c.eax = c.eax & 0x7FFFFFFFu;  // 002B1D09 and eax, 0x7FFFFFFF
    W32(c.esp + 0x10u, c.edx);  // 002B1D0E mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.eax);  // 002B1D12 mov [esp+0x14], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 002B1D16 fild [esp+0x10]
    c.ecx = c.ecx & 0x80000000u;  // 002B1D1A and ecx, 0x80000000
    W32(c.esp + 0x10u, c.ebp);  // 002B1D20 mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.ecx);  // 002B1D24 mov [esp+0x14], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 002B1D28 fild [esp+0x10]
    c.edi = Pop(c);  // 002B1D2C pop edi
    c.esi = Pop(c);  // 002B1D2D pop esi
    { ST(c, 0) = -ST(c, 0); }  // 002B1D2E fchs
    c.ebp = Pop(c);  // 002B1D30 pop ebp
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002B1D31 faddp st1, st0
    { uint32_t ea = (uint32_t)(0x83ED64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B1D33 fmul [0x0083ED64]
    c.esp = c.esp + 0xCu;  // 002B1D39 add esp, 0x0C
    return Jump(c, 0x001F0BF4);  // 002B1D3C jmp 0x001F0BF4
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00093A50) { decomp::Sys_FileRead(ctx); }
DECOMP_FUNC(001E6D20) { decomp::XcKeyTable_Thunk(ctx); }
DECOMP_FUNC(001E6D50) { decomp::XcSHAUpdate_Thunk(ctx); }
DECOMP_FUNC(00296820) { decomp::Mem_ZlibAlloc(ctx); }
DECOMP_FUNC(0029C6B0) { decomp::Com_FlushEvents(ctx); }
DECOMP_FUNC(002AD160) { decomp::Weapon_ParseEnumField(ctx); }
DECOMP_FUNC(002B1CA0) { decomp::Sys_MillisecondsRaw(ctx); }
