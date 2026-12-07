// Small engine functions, second batch: handle lookups, the heap, renderer resources (vertex buffers, textures,
// render targets, meshes, shader lists), resource release passes and effect pools.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Handle_GetVec44: the vector at +0x44 of the object a 16-bit handle names (pool 0x95f4f4: block handle>>9, slot handle&0x1ff of 0x80 bytes), through the hook at 0x8d20e8 when one is set; the zero vector (0x922eb8) for a null or bad handle (returned in the first argument)
void Handle_GetVec44(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x8u);  // 00016450 mov edx, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 00016454 sub esp, 0x0C
    ua = (c.edx & 0xFFFF);
    Push(c, c.esi);  // 0001645A push esi
    if (ua == 0) goto loc_00016510;  // 0001645B jz 0x00016510
    if ((c.edx & 0xFFFF) == 0xFFFFu) goto loc_00016510;  // 00016466 jz 0x00016510
    c.ecx = R32(0x95F4F4u);  // 0001646C mov ecx, [0x0095F4F4]
    c.eax = 0u;  // 00016472 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 00016474 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 00016477 shr ax, 0x09
    c.eax = c.eax - 1u;  // 0001647B dec eax
    c.eax = (c.eax & 0xFFFF);  // 0001647C movzx eax, ax
    c.ecx = R32(c.ecx + c.eax * 4 + 0x8u);  // 0001647F mov ecx, [ecx+eax*4+0x08]
    if (c.ecx == 0) goto loc_00016510;  // 00016485 jz 0x00016510
    c.esi = R32(c.ecx + 0x10u);  // 0001648B mov esi, [ecx+0x10]
    c.eax = c.edx;  // 0001648E mov eax, edx
    c.eax = c.eax & 0x1FFu;  // 00016490 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 00016495 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 00016498 add eax, esi
    if (c.eax == 0) goto loc_00016510;  // 0001649A jz 0x00016510
    if (c.edx == 0xFFFFFFFFu) goto loc_00016510;  // 0001649F jz 0x00016510
    c.ecx = R32(0x8D20E8u);  // 000164A1 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000164A9 jz 0x000164F1
        LoadSS(c, 0, R32(0x922EB8u));  // 000164AB movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x4u;  // 000164B3 lea edx, [esp+0x04]
        Push(c, c.edx);  // 000164B7 push edx
        Push(c, 0x44u);  // 000164B8 push 0x44
        Push(c, c.eax);  // 000164BA push eax
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000164BB movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000164C1 movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000164C7 movss [esp+0x18], xmm0
        CallAt(c, c.ecx, 0x000164CF);  // 000164CD call ecx
        c.eax = R32(c.esp + 0x20u);  // 000164CF mov eax, [esp+0x20]
        c.edx = R32(c.esp + 0x10u);  // 000164D3 mov edx, [esp+0x10]
        c.ecx = c.eax;  // 000164D7 mov ecx, eax
        W32(c.ecx, c.edx);  // 000164D9 mov [ecx], edx
        c.edx = R32(c.esp + 0x14u);  // 000164DB mov edx, [esp+0x14]
        W32(c.ecx + 0x4u, c.edx);  // 000164DF mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x18u);  // 000164E2 mov edx, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 000164E6 add esp, 0x0C
        W32(c.ecx + 0x8u, c.edx);  // 000164E9 mov [ecx+0x08], edx
        c.esi = Pop(c);  // 000164EC pop esi
        c.esp = c.esp + 0xCu;  // 000164ED add esp, 0x0C
        return Ret(c);  // 000164F0 ret
    }
    c.esi = R32(c.eax + 0x44u);  // 000164F1 mov esi, [eax+0x44]
    c.ecx = c.eax + 0x44u;  // 000164F4 lea ecx, [eax+0x44]
    c.eax = R32(c.esp + 0x14u);  // 000164F7 mov eax, [esp+0x14]
    c.edx = c.eax;  // 000164FB mov edx, eax
    W32(c.edx, c.esi);  // 000164FD mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 000164FF mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00016502 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00016505 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00016508 mov [edx+0x08], ecx
    c.esi = Pop(c);  // 0001650B pop esi
    c.esp = c.esp + 0xCu;  // 0001650C add esp, 0x0C
    return Ret(c);  // 0001650F ret
loc_00016510:
    c.eax = R32(c.esp + 0x14u);  // 00016510 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 00016514 movss xmm0, dword ptr [0x00922EB8]
    W32(c.eax, c.xmm[0].u[0]);  // 0001651C movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00016520 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00016525 movss [eax+0x08], xmm0
    c.esi = Pop(c);  // 0001652A pop esi
    c.esp = c.esp + 0xCu;  // 0001652B add esp, 0x0C
    return Ret(c);  // 0001652E ret
}

// Handle_GetVec50: the same for the vector at +0x50 (hook 0x8d2168)
void Handle_GetVec50(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x8u);  // 000165B0 mov edx, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 000165B4 sub esp, 0x0C
    ua = (c.edx & 0xFFFF);
    Push(c, c.esi);  // 000165BA push esi
    if (ua == 0) goto loc_00016670;  // 000165BB jz 0x00016670
    if ((c.edx & 0xFFFF) == 0xFFFFu) goto loc_00016670;  // 000165C6 jz 0x00016670
    c.ecx = R32(0x95F4F4u);  // 000165CC mov ecx, [0x0095F4F4]
    c.eax = 0u;  // 000165D2 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 000165D4 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 000165D7 shr ax, 0x09
    c.eax = c.eax - 1u;  // 000165DB dec eax
    c.eax = (c.eax & 0xFFFF);  // 000165DC movzx eax, ax
    c.ecx = R32(c.ecx + c.eax * 4 + 0x8u);  // 000165DF mov ecx, [ecx+eax*4+0x08]
    if (c.ecx == 0) goto loc_00016670;  // 000165E5 jz 0x00016670
    c.esi = R32(c.ecx + 0x10u);  // 000165EB mov esi, [ecx+0x10]
    c.eax = c.edx;  // 000165EE mov eax, edx
    c.eax = c.eax & 0x1FFu;  // 000165F0 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 000165F5 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 000165F8 add eax, esi
    if (c.eax == 0) goto loc_00016670;  // 000165FA jz 0x00016670
    if (c.edx == 0xFFFFFFFFu) goto loc_00016670;  // 000165FF jz 0x00016670
    c.ecx = R32(0x8D2168u);  // 00016601 mov ecx, [0x008D2168]
    if (c.ecx != 0) {  // 00016609 jz 0x00016651
        LoadSS(c, 0, R32(0x922EB8u));  // 0001660B movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x4u;  // 00016613 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00016617 push edx
        Push(c, 0x50u);  // 00016618 push 0x50
        Push(c, c.eax);  // 0001661A push eax
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0001661B movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00016621 movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00016627 movss [esp+0x18], xmm0
        CallAt(c, c.ecx, 0x0001662F);  // 0001662D call ecx
        c.eax = R32(c.esp + 0x20u);  // 0001662F mov eax, [esp+0x20]
        c.edx = R32(c.esp + 0x10u);  // 00016633 mov edx, [esp+0x10]
        c.ecx = c.eax;  // 00016637 mov ecx, eax
        W32(c.ecx, c.edx);  // 00016639 mov [ecx], edx
        c.edx = R32(c.esp + 0x14u);  // 0001663B mov edx, [esp+0x14]
        W32(c.ecx + 0x4u, c.edx);  // 0001663F mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x18u);  // 00016642 mov edx, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 00016646 add esp, 0x0C
        W32(c.ecx + 0x8u, c.edx);  // 00016649 mov [ecx+0x08], edx
        c.esi = Pop(c);  // 0001664C pop esi
        c.esp = c.esp + 0xCu;  // 0001664D add esp, 0x0C
        return Ret(c);  // 00016650 ret
    }
    c.esi = R32(c.eax + 0x50u);  // 00016651 mov esi, [eax+0x50]
    c.ecx = c.eax + 0x50u;  // 00016654 lea ecx, [eax+0x50]
    c.eax = R32(c.esp + 0x14u);  // 00016657 mov eax, [esp+0x14]
    c.edx = c.eax;  // 0001665B mov edx, eax
    W32(c.edx, c.esi);  // 0001665D mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0001665F mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00016662 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00016665 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00016668 mov [edx+0x08], ecx
    c.esi = Pop(c);  // 0001666B pop esi
    c.esp = c.esp + 0xCu;  // 0001666C add esp, 0x0C
    return Ret(c);  // 0001666F ret
loc_00016670:
    c.eax = R32(c.esp + 0x14u);  // 00016670 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 00016674 movss xmm0, dword ptr [0x00922EB8]
    W32(c.eax, c.xmm[0].u[0]);  // 0001667C movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00016680 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00016685 movss [eax+0x08], xmm0
    c.esi = Pop(c);  // 0001668A pop esi
    c.esp = c.esp + 0xCu;  // 0001668B add esp, 0x0C
    return Ret(c);  // 0001668E ret
}

// MemContext_AllocOrHeap16: 16 bytes from the memory context of slot eax (0x95f638+0x38) through 0x28c0f0, or from the heap (0x42c50) when there is none or it fails
void MemContext_AllocOrHeap16(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) goto loc_0001B988;  // 0001B963 jz 0x0001B988
    if (int32_t(c.eax) < 0) goto loc_0001B97A;  // 0001B967 jl 0x0001B97A
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_0001B97A;  // 0001B96C jnl 0x0001B97A
    c.ecx = R32(0x95F638u);  // 0001B96E mov ecx, [0x0095F638]
    c.ecx = R32(c.ecx + c.eax * 4 + 0x38u);  // 0001B974 mov ecx, [ecx+eax*4+0x38]
    goto loc_0001B97C;  // 0001B978 jmp 0x0001B97C
loc_0001B97A:
    c.ecx = 0u;  // 0001B97A xor ecx, ecx
loc_0001B97C:
    Push(c, c.esi);  // 0001B97C push esi
    Push(c, 0x10u);  // 0001B97D push 0x10
    CallAt(c, 0x0028C0F0, 0x0001B984);  // 0001B97F call 0x0028C0F0
    if (c.eax != 0) goto loc_0001B993;  // 0001B986 jnz 0x0001B993
loc_0001B988:
    Push(c, c.esi);  // 0001B988 push esi
    Push(c, 0x10u);  // 0001B989 push 0x10
    CallAt(c, 0x00042C50, 0x0001B990);  // 0001B98B call 0x00042C50
    c.esp = c.esp + 0x8u;  // 0001B990 add esp, 0x08
loc_0001B993:
    return Ret(c);  // 0001B993 ret
}

// FXCmdSet_Init: fifteen script strings at ecx emptied, fifteen 0x104-byte entries from +0x3c cleared and +0xf98 zeroed; ecx returned
void FXCmdSet_Init(X86Context& c) {
    Push(c, c.ebx);  // 00023AD0 push ebx
    Push(c, c.esi);  // 00023AD1 push esi
    c.ebx = c.ecx;  // 00023AD2 mov ebx, ecx
    Push(c, c.edi);  // 00023AD4 push edi
    c.esi = c.ebx;  // 00023AD5 mov esi, ebx
    c.edi = 0xFu;  // 00023AD7 mov edi, 0x0F
    c.esp = c.esp;  // 00023ADC lea esp, [esp]
loc_00023AE0:
    Push(c, 0x0u);  // 00023AE0 push 0x00
    c.ecx = c.esi;  // 00023AE2 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x00023AE9);  // 00023AE4 call 0x0011D5D0
    c.esi = c.esi + 0x4u;  // 00023AE9 add esi, 0x04
    c.edi = c.edi - 1u;  // 00023AEC dec edi
    if (c.edi != 0) goto loc_00023AE0;  // 00023AED jnz 0x00023AE0
    c.eax = c.ebx + 0x3Cu;  // 00023AEF lea eax, [ebx+0x3C]
    c.ecx = 0xFu;  // 00023AF2 mov ecx, 0x0F
    goto loc_00023B00;  // 00023AF7 jmp 0x00023B00
loc_00023B00:
    W32(c.eax, 0x0u);  // 00023B00 mov dword ptr [eax], 0x00
    c.eax = c.eax + 0x104u;  // 00023B06 add eax, 0x104
    c.ecx = c.ecx - 1u;  // 00023B0B dec ecx
    if (c.ecx != 0) goto loc_00023B00;  // 00023B0C jnz 0x00023B00
    c.edi = Pop(c);  // 00023B0E pop edi
    c.esi = Pop(c);  // 00023B0F pop esi
    W32(c.ebx + 0xF98u, 0x0u);  // 00023B10 mov dword ptr [ebx+0xF98], 0x00
    c.eax = c.ebx;  // 00023B1A mov eax, ebx
    c.ebx = Pop(c);  // 00023B1C pop ebx
    return Ret(c);  // 00023B1D ret
}

// nglMesh_ReleasePass: the same release pass for a mesh resource (0x8dc4f: reference count +0x44, its sections freed through their vtables, the block at +0x38 released) (ret 0xc)
void nglMesh_ReleasePass(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xAu)));  // 00025710 mov al, byte ptr [ecx+0x0A]
    if ((c.eax & 0xFF) != 0) goto loc_00025726;  // 00025715 jnz 0x00025726
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8u)));  // 00025717 mov al, byte ptr [ecx+0x08]
    if ((c.eax & 0xFF) != 0) goto loc_00025726;  // 0002571C jnz 0x00025726
    c.eax = 0x1u;  // 0002571E mov eax, 0x01
    return Ret(c, 0xC);  // 00025723 ret 0x0C
loc_00025726:
    W8(c.ecx + 0xAu, uint8_t(0x0u));  // 00025726 mov byte ptr [ecx+0x0A], 0x00
    W32(c.esp + 0x8u, 0x2u);  // 0002572A mov dword ptr [esp+0x08], 0x02
    goto loc_0008DC40;  // 00025732 jmp 0x0008DC40
loc_0008DC40:
    Push(c, c.edi);  // 0008DC40 push edi
    c.edi = R32(c.esp + 0x8u);  // 0008DC41 mov edi, [esp+0x08]
    if (c.edi == 0) {  // 0008DC47 jnz 0x0008DC4F
        c.eax = 0u;  // 0008DC49 xor eax, eax
        c.edi = Pop(c);  // 0008DC4B pop edi
        return Ret(c, 0xC);  // 0008DC4C ret 0x0C
    }
    c.eax = R32(c.esp + 0xCu);  // 0008DC4F mov eax, [esp+0x0C]
    ua = c.eax;
    Push(c, c.esi);  // 0008DC55 push esi
    if (ua == 0) {  // 0008DC56 jnz 0x0008DC65
        c.esi = R32(c.edi + 0x44u);  // 0008DC58 mov esi, [edi+0x44]
        c.esi = c.esi - 1u;  // 0008DC5B dec esi
        c.eax = c.esi;  // 0008DC5C mov eax, esi
        ua = c.eax;
        W32(c.edi + 0x44u, c.esi);  // 0008DC60 mov [edi+0x44], esi
        if (int32_t(ua) > 0) goto loc_0008DCA4;  // 0008DC63 jnle 0x0008DCA4
    }
    c.eax = R32(c.ecx);  // 0008DC65 mov eax, [ecx]
    Push(c, c.edi);  // 0008DC67 push edi
    CallAt(c, R32(c.eax + 0x10u), 0x0008DC6B);  // 0008DC68 call [eax+0x10]
    c.esi = R32(c.edi + 0x34u);  // 0008DC6B mov esi, [edi+0x34]
    if (c.esi == 0) goto loc_0008DC8C;  // 0008DC70 jz 0x0008DC8C
loc_0008DC72:
    c.edx = R32(c.esi);  // 0008DC72 mov edx, [esi]
    c.ecx = c.esi;  // 0008DC74 mov ecx, esi
    CallAt(c, R32(c.edx + 0x8u), 0x0008DC79);  // 0008DC76 call [edx+0x08]
    c.ecx = R32(0x909830u);  // 0008DC79 mov ecx, [0x00909830]
    c.eax = R32(c.ecx);  // 0008DC7F mov eax, [ecx]
    Push(c, c.esi);  // 0008DC81 push esi
    CallAt(c, R32(c.eax + 0x10u), 0x0008DC85);  // 0008DC82 call [eax+0x10]
    c.esi = R32(c.esi + 0x4u);  // 0008DC85 mov esi, [esi+0x04]
    if (c.esi != 0) goto loc_0008DC72;  // 0008DC8A jnz 0x0008DC72
loc_0008DC8C:
    if ((uint32_t(R8(c.edi + 0x4u)) & 0x4u) == 0) {  // 0008DC90 jnz 0x0008DC9E
        c.ecx = c.edi + 0x38u;  // 0008DC92 lea ecx, [edi+0x38]
        Push(c, c.ecx);  // 0008DC95 push ecx
        CallAt(c, 0x00093B90, 0x0008DC9B);  // 0008DC96 call 0x00093B90
        c.esp = c.esp + 0x4u;  // 0008DC9B add esp, 0x04
    }
    W32(c.edi + 0x4u, R32(c.edi + 0x4u) & 0xFFFFFFF7u);  // 0008DC9E and dword ptr [edi+0x04], 0xFFFFFFF7
    c.eax = 0u;  // 0008DCA2 xor eax, eax
loc_0008DCA4:
    c.esi = Pop(c);  // 0008DCA4 pop esi
    c.edi = Pop(c);  // 0008DCA5 pop edi
    return Ret(c, 0xC);  // 0008DCA6 ret 0x0C
}

// AnimResource_ReleasePass: the same release pass for an animation resource (0x8e270: reference count +0x48, its vtable release, the block at +0x50 released) (ret 0xc)
void AnimResource_ReleasePass(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xAu)));  // 00025850 mov al, byte ptr [ecx+0x0A]
    if ((c.eax & 0xFF) != 0) goto loc_00025866;  // 00025855 jnz 0x00025866
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8u)));  // 00025857 mov al, byte ptr [ecx+0x08]
    if ((c.eax & 0xFF) != 0) goto loc_00025866;  // 0002585C jnz 0x00025866
    c.eax = 0x1u;  // 0002585E mov eax, 0x01
    return Ret(c, 0xC);  // 00025863 ret 0x0C
loc_00025866:
    W8(c.ecx + 0xAu, uint8_t(0x0u));  // 00025866 mov byte ptr [ecx+0x0A], 0x00
    W32(c.esp + 0x8u, 0x2u);  // 0002586A mov dword ptr [esp+0x08], 0x02
    goto loc_0008E270;  // 00025872 jmp 0x0008E270
loc_0008E270:
    Push(c, c.esi);  // 0008E270 push esi
    c.esi = R32(c.esp + 0x8u);  // 0008E271 mov esi, [esp+0x08]
    if (c.esi == 0) goto loc_0008E2AC;  // 0008E277 jz 0x0008E2AC
    c.eax = R32(c.esp + 0xCu);  // 0008E279 mov eax, [esp+0x0C]
    if (c.eax == 0) {  // 0008E27F jnz 0x0008E28C
        c.eax = R32(c.esi + 0x48u);  // 0008E281 mov eax, [esi+0x48]
        c.eax = c.eax - 1u;  // 0008E284 dec eax
        ua = c.eax;
        W32(c.esi + 0x48u, c.eax);  // 0008E287 mov [esi+0x48], eax
        if (int32_t(ua) > 0) goto loc_0008E2AE;  // 0008E28A jnle 0x0008E2AE
    }
    c.eax = R32(c.ecx);  // 0008E28C mov eax, [ecx]
    Push(c, c.esi);  // 0008E28E push esi
    CallAt(c, R32(c.eax + 0x10u), 0x0008E292);  // 0008E28F call [eax+0x10]
    c.edx = R32(c.esi);  // 0008E292 mov edx, [esi]
    c.ecx = c.esi;  // 0008E294 mov ecx, esi
    CallAt(c, R32(c.edx + 0xCu), 0x0008E299);  // 0008E296 call [edx+0x0C]
    c.ecx = R32(c.esi + 0x50u);  // 0008E299 mov ecx, [esi+0x50]
    ua = c.ecx;
    c.eax = c.esi + 0x50u;  // 0008E29E lea eax, [esi+0x50]
    if (ua == 0) goto loc_0008E2AC;  // 0008E2A1 jz 0x0008E2AC
    Push(c, c.eax);  // 0008E2A3 push eax
    CallAt(c, 0x00093B90, 0x0008E2A9);  // 0008E2A4 call 0x00093B90
    c.esp = c.esp + 0x4u;  // 0008E2A9 add esp, 0x04
loc_0008E2AC:
    c.eax = 0u;  // 0008E2AC xor eax, eax
loc_0008E2AE:
    c.esi = Pop(c);  // 0008E2AE pop esi
    return Ret(c, 0xC);  // 0008E2AF ret 0x0C
}

// PhysManager_ResetSlots: the vehicle slots freed (0x2b570) and the manager's slot table at +0x10500 refilled: six entries per row pointing 0x570 bytes apart into the block at +0x10680, numbered in order; the count +0x10684 cleared
void PhysManager_ResetSlots(X86Context& c) {
    Push(c, c.esi);  // 0002B5F0 push esi
    CallAt(c, 0x0002B570, 0x0002B5F6);  // 0002B5F1 call 0x0002B570
    Push(c, c.ebx);  // 0002B5F6 push ebx
    c.ecx = 0x2u;  // 0002B5F7 mov ecx, 0x02
    c.edx = 0x1050u;  // 0002B5FC mov edx, 0x1050
    c.eax = c.esi + 0x10500u;  // 0002B601 lea eax, [esi+0x10500]
    Push(c, c.edi);  // 0002B607 push edi
    goto loc_0002B610;  // 0002B608 jmp 0x0002B610
loc_0002B610:
    c.edi = c.ecx - 0x2u;  // 0002B610 lea edi, [ecx-0x02]
    W32(c.eax + 0xC0u, c.edi);  // 0002B613 mov [eax+0xC0], edi
    c.ebx = R32(c.esi + 0x10680u);  // 0002B619 mov ebx, [esi+0x10680]
    c.edi = c.edx - 0x1050u;  // 0002B61F lea edi, [edx-0x1050]
    c.ebx = c.ebx + c.edi;  // 0002B625 add ebx, edi
    W32(c.eax, c.ebx);  // 0002B627 mov [eax], ebx
    c.ebx = c.ecx - 0x1u;  // 0002B629 lea ebx, [ecx-0x01]
    W32(c.eax + 0xC4u, c.ebx);  // 0002B62C mov [eax+0xC4], ebx
    c.ebx = R32(c.esi + 0x10680u);  // 0002B632 mov ebx, [esi+0x10680]
    c.edi = c.ebx + c.edi * 1 + 0x570u;  // 0002B638 lea edi, [ebx+edi*1+0x570]
    W32(c.eax + 0x4u, c.edi);  // 0002B63F mov [eax+0x04], edi
    W32(c.eax + 0xC8u, c.ecx);  // 0002B642 mov [eax+0xC8], ecx
    c.edi = R32(c.esi + 0x10680u);  // 0002B648 mov edi, [esi+0x10680]
    c.edi = c.edx + c.edi * 1 - 0x570u;  // 0002B64E lea edi, [edx+edi*1-0x570]
    W32(c.eax + 0x8u, c.edi);  // 0002B655 mov [eax+0x08], edi
    c.edi = c.ecx + 0x1u;  // 0002B658 lea edi, [ecx+0x01]
    W32(c.eax + 0xCCu, c.edi);  // 0002B65B mov [eax+0xCC], edi
    c.edi = R32(c.esi + 0x10680u);  // 0002B661 mov edi, [esi+0x10680]
    c.edi = c.edi + c.edx;  // 0002B667 add edi, edx
    W32(c.eax + 0xCu, c.edi);  // 0002B669 mov [eax+0x0C], edi
    c.edi = c.ecx + 0x2u;  // 0002B66C lea edi, [ecx+0x02]
    W32(c.eax + 0xD0u, c.edi);  // 0002B66F mov [eax+0xD0], edi
    c.edi = R32(c.esi + 0x10680u);  // 0002B675 mov edi, [esi+0x10680]
    c.edi = c.edx + c.edi * 1 + 0x570u;  // 0002B67B lea edi, [edx+edi*1+0x570]
    W32(c.eax + 0x10u, c.edi);  // 0002B682 mov [eax+0x10], edi
    c.edi = c.ecx + 0x3u;  // 0002B685 lea edi, [ecx+0x03]
    W32(c.eax + 0xD4u, c.edi);  // 0002B688 mov [eax+0xD4], edi
    c.edi = R32(c.esi + 0x10680u);  // 0002B68E mov edi, [esi+0x10680]
    c.edi = c.edx + c.edi * 1 + 0xAE0u;  // 0002B694 lea edi, [edx+edi*1+0xAE0]
    c.ecx = c.ecx + 0x6u;  // 0002B69B add ecx, 0x06
    W32(c.eax + 0x14u, c.edi);  // 0002B69E mov [eax+0x14], edi
    c.edi = c.ecx - 0x2u;  // 0002B6A1 lea edi, [ecx-0x02]
    c.eax = c.eax + 0x18u;  // 0002B6A4 add eax, 0x18
    c.edx = c.edx + 0x20A0u;  // 0002B6A7 add edx, 0x20A0
    if (int32_t(c.edi) < int32_t(0x30u)) goto loc_0002B610;  // 0002B6B0 jl 0x0002B610
    c.edi = Pop(c);  // 0002B6B6 pop edi
    W32(c.esi + 0x10684u, 0x0u);  // 0002B6B7 mov dword ptr [esi+0x10684], 0x00
    c.ebx = Pop(c);  // 0002B6C1 pop ebx
    return Ret(c);  // 0002B6C2 ret
}

// PhysManager_FreeBodies: every body of the manager (count +0xb014, list +0xafe0) reset (0xb3640) and its shapes freed (0xb56e0) (ret 4)
void PhysManager_FreeBodies(X86Context& c) {
    Push(c, c.ebx);  // 0002B6D0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0002B6D1 mov ebx, [esp+0x08]
    c.eax = R32(c.ebx + 0xB014u);  // 0002B6D5 mov eax, [ebx+0xB014]
    Push(c, c.ebp);  // 0002B6DB push ebp
    c.ebp = 0u;  // 0002B6DC xor ebp, ebp
    if (int32_t(c.eax) <= 0) goto loc_0002B72F;  // 0002B6E0 jle 0x0002B72F
    Push(c, c.esi);  // 0002B6E2 push esi
    c.ebx = c.ebx + 0xAFE0u;  // 0002B6E3 add ebx, 0xAFE0
    Push(c, c.edi);  // 0002B6E9 push edi
    c.ebx = c.ebx;  // 0002B6EA lea ebx, [ebx]
loc_0002B6F0:
    c.edi = R32(c.ebx);  // 0002B6F0 mov edi, [ebx]
    c.ecx = c.edi;  // 0002B6F2 mov ecx, edi
    CallAt(c, 0x000B3640, 0x0002B6F9);  // 0002B6F4 call 0x000B3640
    c.esi = 0u;  // 0002B6F9 xor esi, esi
    goto loc_0002B700;  // 0002B6FB jmp 0x0002B700
loc_0002B700:
    c.eax = R32(c.edi + 0x28u);  // 0002B700 mov eax, [edi+0x28]
    c.eax = R32(c.esi + c.eax * 1);  // 0002B703 mov eax, [esi+eax*1]
    if (c.eax != 0) {  // 0002B708 jz 0x0002B713
        Push(c, c.eax);  // 0002B70A push eax
        CallAt(c, 0x000B56E0, 0x0002B710);  // 0002B70B call 0x000B56E0
        c.esp = c.esp + 0x4u;  // 0002B710 add esp, 0x04
    }
    c.esi = c.esi + 0x4u;  // 0002B713 add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x28u)) goto loc_0002B700;  // 0002B719 jl 0x0002B700
    c.ecx = R32(c.esp + 0x14u);  // 0002B71B mov ecx, [esp+0x14]
    c.eax = R32(c.ecx + 0xB014u);  // 0002B71F mov eax, [ecx+0xB014]
    c.ebp = c.ebp + 1u;  // 0002B725 inc ebp
    c.ebx = c.ebx + 0x4u;  // 0002B726 add ebx, 0x04
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_0002B6F0;  // 0002B72B jl 0x0002B6F0
    c.edi = Pop(c);  // 0002B72D pop edi
    c.esi = Pop(c);  // 0002B72E pop esi
loc_0002B72F:
    c.ebp = Pop(c);  // 0002B72F pop ebp
    c.ebx = Pop(c);  // 0002B730 pop ebx
    return Ret(c, 0x4);  // 0002B731 ret 0x04
}

// Entity_IsAheadOfPlayer: whether the entity of a handle (index &0xfff in the table 0x97a968, its serial >>12 checked) is in front: the actor's +0x244 / +0x2a4 progress compared with the player's (0x98540c, +0x7c4 / +0x780)
void Entity_IsAheadOfPlayer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 0002BDC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0002BDC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0002BDC6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 0002BDD0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0002BE16;  // 0002BDD1 jnl 0x0002BE16
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 0002BDD3 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0002BDDA shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_0002BE16;  // 0002BDDF jnz 0x0002BE16
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0002BDE1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0002BE16;  // 0002BDEA jz 0x0002BE16
    c.ecx = R32(c.eax + 0x244u);  // 0002BDEC mov ecx, [eax+0x244]
    if (c.ecx != 0) {  // 0002BDF4 jz 0x0002BE0B
        c.esi = R32(c.edx + 0x7C4u);  // 0002BDF6 mov esi, [edx+0x7C4]
        c.ecx = R32(0x98540Cu);  // 0002BDFC mov ecx, [0x0098540C]
        c.eax = 0u;  // 0002BE02 xor eax, eax
        SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.esi)) ? 1u : 0u);  // 0002BE06 setl al
        c.esi = Pop(c);  // 0002BE09 pop esi
        return Ret(c);  // 0002BE0A ret
    }
    c.ecx = R32(c.eax + 0x2A4u);  // 0002BE0B mov ecx, [eax+0x2A4]
    if ((((c.ecx >> 8) & 0xFF) & 0x40u) == 0) goto loc_0002BE1A;  // 0002BE14 jz 0x0002BE1A
loc_0002BE16:
    c.eax = 0u;  // 0002BE16 xor eax, eax
    c.esi = Pop(c);  // 0002BE18 pop esi
    return Ret(c);  // 0002BE19 ret
loc_0002BE1A:
    c.esi = R32(c.eax + 0x414u);  // 0002BE1A mov esi, [eax+0x414]
    c.edx = R32(c.edx + 0x780u);  // 0002BE20 mov edx, [edx+0x780]
    c.ecx = 0u;  // 0002BE26 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edx) > int32_t(c.esi)) ? 1u : 0u);  // 0002BE2A setnle cl
    c.esi = Pop(c);  // 0002BE2D pop esi
    c.eax = c.ecx;  // 0002BE2E mov eax, ecx
    return Ret(c);  // 0002BE30 ret
}

// PathNodes_LinkEntities: for each of 0x540 node slots (eax+0x29fc, 8 bytes each, backwards), the live entity its handle names gets the slot's second word at +0x134
void PathNodes_LinkEntities(X86Context& c) {
    Push(c, c.ebx);  // 0002BF00 push ebx
    Push(c, c.esi);  // 0002BF01 push esi
    c.esi = c.eax;  // 0002BF02 mov esi, eax
    Push(c, c.edi);  // 0002BF04 push edi
    c.esi = c.esi + 0x2A04u;  // 0002BF05 add esi, 0x2A04
    c.edi = 0x540u;  // 0002BF0B mov edi, 0x540
loc_0002BF10:
    c.ecx = R32(c.esi - 0x8u);  // 0002BF10 mov ecx, [esi-0x08]
    c.esi = c.esi - 0x8u;  // 0002BF13 sub esi, 0x08
    if (c.ecx == 0) goto loc_0002BF48;  // 0002BF18 jz 0x0002BF48
    c.eax = c.ecx;  // 0002BF1A mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0002BF1C and eax, 0xFFF
    c.edx = 0u;  // 0002BF21 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0002BF3F;  // 0002BF28 jnl 0x0002BF3F
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 0002BF2A mov ebx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0002BF31 shr ecx, 0x0C
    if (c.ecx != c.ebx) goto loc_0002BF3F;  // 0002BF36 jnz 0x0002BF3F
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0002BF38 mov edx, [eax*8+0x97A968]
loc_0002BF3F:
    c.eax = R32(c.esi + 0x4u);  // 0002BF3F mov eax, [esi+0x04]
    W32(c.edx + 0x134u, c.eax);  // 0002BF42 mov [edx+0x134], eax
loc_0002BF48:
    c.edi = c.edi - 1u;  // 0002BF48 dec edi
    if (c.edi != 0) goto loc_0002BF10;  // 0002BF49 jnz 0x0002BF10
    c.edi = Pop(c);  // 0002BF4B pop edi
    c.esi = Pop(c);  // 0002BF4C pop esi
    c.ebx = Pop(c);  // 0002BF4D pop ebx
    return Ret(c);  // 0002BF4E ret
}

// Z_MallocThunk: a jump to Z_Malloc (0x42cb0)
void Z_MallocThunk(X86Context& c) {
    return Jump(c, 0x00042CB0);  // 00042C10 jmp 0x00042CB0
}

// Heap_Alloc16Thunk: a jump to 0x42af0 (the heap allocator)
void Heap_Alloc16Thunk(X86Context& c) {
    return Jump(c, 0x00042AF0);  // 00042C50 jmp 0x00042AF0
}

// Heap_Alloc16Thunk2: the same jump to 0x42af0
void Heap_Alloc16Thunk2(X86Context& c) {
    return Jump(c, 0x00042AF0);  // 00042C60 jmp 0x00042AF0
}

// Heap_Consolidate: each of the heap's bins (eax, 0x7f lists of free blocks) emptied and its blocks merged with their free neighbours into the free list; the heap's bins set up (0x42ea0) when it has not been
void Heap_Consolidate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_00042F00;
loc_00042EA0:
    c.edx = c.eax + 0x34u;  // 00042EA0 lea edx, [eax+0x34]
    Push(c, c.esi);  // 00042EA3 push esi
    c.ecx = c.edx;  // 00042EA4 mov ecx, edx
    c.esi = 0x7Fu;  // 00042EA6 mov esi, 0x7F
    goto loc_00042EB0;  // 00042EAB jmp 0x00042EB0
loc_00042EB0:
    W32(c.ecx + 0xCu, c.ecx);  // 00042EB0 mov [ecx+0x0C], ecx
    W32(c.ecx + 0x8u, c.ecx);  // 00042EB3 mov [ecx+0x08], ecx
    c.ecx = c.ecx + 0x8u;  // 00042EB6 add ecx, 0x08
    c.esi = c.esi - 1u;  // 00042EB9 dec esi
    if (c.esi != 0) goto loc_00042EB0;  // 00042EBA jnz 0x00042EB0
    c.ecx = 0u;  // 00042EBC xor ecx, ecx
    W32(c.eax + 0x448u, c.ecx);  // 00042EBE mov [eax+0x448], ecx
    W32(c.eax + 0x454u, c.ecx);  // 00042EC4 mov [eax+0x454], ecx
    c.ecx = 0x20000u;  // 00042ECA mov ecx, 0x20000
    W32(c.eax + 0x44Cu, c.ecx);  // 00042ECF mov [eax+0x44C], ecx
    W32(c.eax + 0x444u, c.ecx);  // 00042ED5 mov [eax+0x444], ecx
    c.ecx = R32(c.eax);  // 00042EDB mov ecx, [eax]
    c.ecx = c.ecx & 0x2u;  // 00042EDD and ecx, 0x02
    c.ecx = c.ecx | 0x49u;  // 00042EE0 or ecx, 0x49
    W32(c.eax, c.ecx);  // 00042EE3 mov [eax], ecx
    W32(c.eax + 0x2Cu, c.edx);  // 00042EE5 mov [eax+0x2C], edx
    W32(c.eax + 0x45Cu, 0x2000u);  // 00042EE8 mov dword ptr [eax+0x45C], 0x2000
    c.esi = Pop(c);  // 00042EF2 pop esi
    return Ret(c);  // 00042EF3 ret
loc_00042F00:
    c.esp = c.esp - 0xCu;  // 00042F00 sub esp, 0x0C
    Push(c, c.ebp);  // 00042F03 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00042F04 mov ebp, [esp+0x14]
    c.ecx = R32(c.ebp);  // 00042F08 mov ecx, [ebp]
    if (c.ecx == 0) goto loc_00042FE8;  // 00042F0D jz 0x00042FE8
    c.ecx = c.ecx | 0x1u;  // 00042F13 or ecx, 0x01
    W32(c.ebp, c.ecx);  // 00042F16 mov [ebp], ecx
    c.ecx = c.ecx >> 3u;  // 00042F19 shr ecx, 0x03
    c.eax = c.ebp + c.ecx * 4 - 0x4u;  // 00042F1C lea eax, [ebp+ecx*4-0x04]
    Push(c, c.ebx);  // 00042F20 push ebx
    W32(c.esp + 0xCu, c.eax);  // 00042F21 mov [esp+0x0C], eax
    c.eax = c.ebp + 0x4u;  // 00042F25 lea eax, [ebp+0x04]
    Push(c, c.esi);  // 00042F28 push esi
    W32(c.esp + 0xCu, c.eax);  // 00042F29 mov [esp+0x0C], eax
    Push(c, c.edi);  // 00042F2D push edi
    c.edi = c.edi;  // 00042F2E mov edi, edi
loc_00042F30:
    c.ecx = R32(c.eax);  // 00042F30 mov ecx, [eax]
    if (c.ecx == 0) goto loc_00042FCB;  // 00042F34 jz 0x00042FCB
    W32(c.eax, 0x0u);  // 00042F3A mov dword ptr [eax], 0x00
loc_00042F40:
    c.ebx = R32(c.ecx + 0x4u);  // 00042F40 mov ebx, [ecx+0x04]
    c.eax = R32(c.ecx + 0x8u);  // 00042F43 mov eax, [ecx+0x08]
    c.edx = c.ebx;  // 00042F46 mov edx, ebx
    c.edx = c.edx & 0xFFFFFFFEu;  // 00042F48 and edx, 0xFFFFFFFE
    c.esi = R32(c.edx + c.ecx * 1 + 0x4u);  // 00042F4B mov esi, [edx+ecx*1+0x04]
    c.edi = c.edx + c.ecx * 1;  // 00042F4F lea edi, [edx+ecx*1]
    c.esi = c.esi & 0xFFFFFFFCu;  // 00042F52 and esi, 0xFFFFFFFC
    if (((c.ebx & 0xFF) & 0x1u) == 0) {  // 00042F58 jnz 0x00042F70
        c.ebx = R32(c.ecx);  // 00042F5A mov ebx, [ecx]
        c.edx = c.edx + c.ebx;  // 00042F5C add edx, ebx
        c.ecx = c.ecx - c.ebx;  // 00042F5E sub ecx, ebx
        c.ebp = R32(c.ecx + 0xCu);  // 00042F60 mov ebp, [ecx+0x0C]
        c.ebx = R32(c.ecx + 0x8u);  // 00042F63 mov ebx, [ecx+0x08]
        W32(c.ebx + 0xCu, c.ebp);  // 00042F66 mov [ebx+0x0C], ebp
        W32(c.ebp + 0x8u, c.ebx);  // 00042F69 mov [ebp+0x08], ebx
        c.ebp = R32(c.esp + 0x20u);  // 00042F6C mov ebp, [esp+0x20]
    }
    if (c.edi != R32(c.ebp + 0x2Cu)) {  // 00042F73 jz 0x00042FB2
        c.ebx = R32(c.esi + c.edi * 1 + 0x4u);  // 00042F75 mov ebx, [esi+edi*1+0x04]
        c.ebx = c.ebx & 0x1u;  // 00042F79 and ebx, 0x01
        ua = c.ebx;
        W32(c.esp + 0x18u, c.ebx);  // 00042F7C mov [esp+0x18], ebx
        W32(c.edi + 0x4u, c.esi);  // 00042F80 mov [edi+0x04], esi
        if (ua == 0) {  // 00042F83 jnz 0x00042F93
            c.edx = c.edx + c.esi;  // 00042F85 add edx, esi
            c.esi = R32(c.edi + 0x8u);  // 00042F87 mov esi, [edi+0x08]
            c.edi = R32(c.edi + 0xCu);  // 00042F8A mov edi, [edi+0x0C]
            W32(c.esi + 0xCu, c.edi);  // 00042F8D mov [esi+0x0C], edi
            W32(c.edi + 0x8u, c.esi);  // 00042F90 mov [edi+0x08], esi
        }
        c.esi = R32(c.ebp + 0x3Cu);  // 00042F93 mov esi, [ebp+0x3C]
        c.edi = c.ebp + 0x34u;  // 00042F96 lea edi, [ebp+0x34]
        W32(c.edi + 0x8u, c.ecx);  // 00042F99 mov [edi+0x08], ecx
        W32(c.esi + 0xCu, c.ecx);  // 00042F9C mov [esi+0x0C], ecx
        c.ebx = c.edx;  // 00042F9F mov ebx, edx
        c.ebx = c.ebx | 0x1u;  // 00042FA1 or ebx, 0x01
        W32(c.ecx + 0x4u, c.ebx);  // 00042FA4 mov [ecx+0x04], ebx
        W32(c.ecx + 0xCu, c.edi);  // 00042FA7 mov [ecx+0x0C], edi
        W32(c.ecx + 0x8u, c.esi);  // 00042FAA mov [ecx+0x08], esi
        W32(c.edx + c.ecx * 1, c.edx);  // 00042FAD mov [edx+ecx*1], edx
        goto loc_00042FBD;  // 00042FB0 jmp 0x00042FBD
    }
    c.esi = c.esi + c.edx;  // 00042FB2 add esi, edx
    c.esi = c.esi | 0x1u;  // 00042FB4 or esi, 0x01
    W32(c.ecx + 0x4u, c.esi);  // 00042FB7 mov [ecx+0x04], esi
    W32(c.ebp + 0x2Cu, c.ecx);  // 00042FBA mov [ebp+0x2C], ecx
loc_00042FBD:
    ua = c.eax;
    c.ecx = c.eax;  // 00042FBF mov ecx, eax
    if (ua != 0) goto loc_00042F40;  // 00042FC1 jnz 0x00042F40
    c.eax = R32(c.esp + 0x10u);  // 00042FC7 mov eax, [esp+0x10]
loc_00042FCB:
    c.edx = R32(c.esp + 0x14u);  // 00042FCB mov edx, [esp+0x14]
    c.ecx = c.eax;  // 00042FCF mov ecx, eax
    c.eax = c.eax + 0x4u;  // 00042FD1 add eax, 0x04
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x10u, c.eax);  // 00042FD6 mov [esp+0x10], eax
    if (ua != ub) goto loc_00042F30;  // 00042FDA jnz 0x00042F30
    c.edi = Pop(c);  // 00042FE0 pop edi
    c.esi = Pop(c);  // 00042FE1 pop esi
    c.ebx = Pop(c);  // 00042FE2 pop ebx
    c.ebp = Pop(c);  // 00042FE3 pop ebp
    c.esp = c.esp + 0xCu;  // 00042FE4 add esp, 0x0C
    return Ret(c);  // 00042FE7 ret
loc_00042FE8:
    c.eax = c.ebp;  // 00042FE8 mov eax, ebp
    c.ebp = Pop(c);  // 00042FEA pop ebp
    c.esp = c.esp + 0xCu;  // 00042FEB add esp, 0x0C
    goto loc_00042EA0;  // 00042FEE jmp 0x00042EA0
}

// Heap_FreeBlock: a block (the argument, header 8 bytes before) given back to the heap (0x42860): small ones to their bin, others merged with free neighbours into the free list, the heap consolidated (0x42f00) when the merged block passes the trim size
void Heap_FreeBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00043260 push ebp
    CallAt(c, 0x00042860, 0x00043266);  // 00043261 call 0x00042860
    c.ebp = c.eax;  // 00043266 mov ebp, eax
    c.eax = R32(c.esp + 0x8u);  // 00043268 mov eax, [esp+0x08]
    if (c.eax == 0) goto loc_00043331;  // 0004326E jz 0x00043331
    c.ecx = c.eax - 0x8u;  // 00043274 lea ecx, [eax-0x08]
    c.eax = R32(c.ecx + 0x4u);  // 00043277 mov eax, [ecx+0x04]
    c.edx = c.eax;  // 0004327A mov edx, eax
    Push(c, c.esi);  // 0004327C push esi
    c.esi = R32(c.ebp);  // 0004327D mov esi, [ebp]
    c.edx = c.edx & 0xFFFFFFFCu;  // 00043280 and edx, 0xFFFFFFFC
    if (c.edx <= c.esi) {  // 00043285 jnbe 0x0004329E
        c.esi = c.esi & 0xFFFFFFFEu;  // 00043287 and esi, 0xFFFFFFFE
        W32(c.ebp, c.esi);  // 0004328A mov [ebp], esi
        c.edx = c.edx >> 3u;  // 0004328D shr edx, 0x03
        c.eax = c.ebp + c.edx * 4 - 0x4u;  // 00043290 lea eax, [ebp+edx*4-0x04]
        c.edx = R32(c.eax);  // 00043294 mov edx, [eax]
        c.esi = Pop(c);  // 00043296 pop esi
        W32(c.ecx + 0x8u, c.edx);  // 00043297 mov [ecx+0x08], edx
        W32(c.eax, c.ecx);  // 0004329A mov [eax], ecx
        c.ebp = Pop(c);  // 0004329C pop ebp
        return Ret(c);  // 0004329D ret
    }
    if (((c.eax & 0xFF) & 0x2u) != 0) goto loc_00043330;  // 000432A0 jnz 0x00043330
    c.esi = R32(c.edx + c.ecx * 1 + 0x4u);  // 000432A6 mov esi, [edx+ecx*1+0x04]
    Push(c, c.edi);  // 000432AA push edi
    c.edi = c.edx + c.ecx * 1;  // 000432AB lea edi, [edx+ecx*1]
    c.esi = c.esi & 0xFFFFFFFCu;  // 000432AE and esi, 0xFFFFFFFC
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 000432B3 jnz 0x000432C9
        c.eax = R32(c.ecx);  // 000432B5 mov eax, [ecx]
        c.edx = c.edx + c.eax;  // 000432B7 add edx, eax
        c.ecx = c.ecx - c.eax;  // 000432B9 sub ecx, eax
        c.eax = R32(c.ecx + 0x8u);  // 000432BB mov eax, [ecx+0x08]
        Push(c, c.ebx);  // 000432BE push ebx
        c.ebx = R32(c.ecx + 0xCu);  // 000432BF mov ebx, [ecx+0x0C]
        W32(c.eax + 0xCu, c.ebx);  // 000432C2 mov [eax+0x0C], ebx
        W32(c.ebx + 0x8u, c.eax);  // 000432C5 mov [ebx+0x08], eax
        c.ebx = Pop(c);  // 000432C8 pop ebx
    }
    if (c.edi != R32(c.ebp + 0x2Cu)) {  // 000432CC jz 0x0004330B
        c.eax = R32(c.esi + c.edi * 1 + 0x4u);  // 000432CE mov eax, [esi+edi*1+0x04]
        c.eax = c.eax & 0x1u;  // 000432D2 and eax, 0x01
        ua = c.eax;
        W32(c.esp + 0x10u, c.eax);  // 000432D5 mov [esp+0x10], eax
        W32(c.edi + 0x4u, c.esi);  // 000432D9 mov [edi+0x04], esi
        if (ua == 0) {  // 000432DC jnz 0x000432EC
            c.eax = R32(c.edi + 0x8u);  // 000432DE mov eax, [edi+0x08]
            c.edi = R32(c.edi + 0xCu);  // 000432E1 mov edi, [edi+0x0C]
            W32(c.eax + 0xCu, c.edi);  // 000432E4 mov [eax+0x0C], edi
            W32(c.edi + 0x8u, c.eax);  // 000432E7 mov [edi+0x08], eax
            c.edx = c.edx + c.esi;  // 000432EA add edx, esi
        }
        c.eax = R32(c.ebp + 0x3Cu);  // 000432EC mov eax, [ebp+0x3C]
        c.esi = c.ebp + 0x34u;  // 000432EF lea esi, [ebp+0x34]
        W32(c.ecx + 0x8u, c.eax);  // 000432F2 mov [ecx+0x08], eax
        W32(c.ecx + 0xCu, c.esi);  // 000432F5 mov [ecx+0x0C], esi
        W32(c.esi + 0x8u, c.ecx);  // 000432F8 mov [esi+0x08], ecx
        W32(c.eax + 0xCu, c.ecx);  // 000432FB mov [eax+0x0C], ecx
        c.eax = c.edx;  // 000432FE mov eax, edx
        c.eax = c.eax | 0x1u;  // 00043300 or eax, 0x01
        W32(c.ecx + 0x4u, c.eax);  // 00043303 mov [ecx+0x04], eax
        W32(c.edx + c.ecx * 1, c.edx);  // 00043306 mov [edx+ecx*1], edx
        goto loc_00043318;  // 00043309 jmp 0x00043318
    }
    c.edx = c.edx + c.esi;  // 0004330B add edx, esi
    c.eax = c.edx;  // 0004330D mov eax, edx
    c.eax = c.eax | 0x1u;  // 0004330F or eax, 0x01
    W32(c.ecx + 0x4u, c.eax);  // 00043312 mov [ecx+0x04], eax
    W32(c.ebp + 0x2Cu, c.ecx);  // 00043315 mov [ebp+0x2C], ecx
loc_00043318:
    ua = c.edx; ub = 0x10000u;
    c.edi = Pop(c);  // 0004331E pop edi
    if (ua < ub) goto loc_00043330;  // 0004331F jb 0x00043330
    if ((uint32_t(R8(c.ebp)) & 0x1u) != 0) goto loc_00043330;  // 00043325 jnz 0x00043330
    Push(c, c.ebp);  // 00043327 push ebp
    CallAt(c, 0x00042F00, 0x0004332D);  // 00043328 call 0x00042F00
    c.esp = c.esp + 0x4u;  // 0004332D add esp, 0x04
loc_00043330:
    c.esi = Pop(c);  // 00043330 pop esi
loc_00043331:
    c.ebp = Pop(c);  // 00043331 pop ebp
    return Ret(c);  // 00043332 ret
}

// nglMaterialFindTexture: the texture of a name (0x63570, which adds a reference), 0 for a null name
void nglMaterialFindTexture(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000456A0 mov eax, [esp+0x04]
    if (R32(c.eax) != 0x0u) {  // 000456A7 jz 0x000456B2
        W32(c.esp + 0x4u, c.eax);  // 000456A9 mov [esp+0x04], eax
        return Jump(c, 0x00063570);  // 000456AD jmp 0x00063570
    }
    c.eax = 0u;  // 000456B2 xor eax, eax
    return Ret(c);  // 000456B4 ret
}

// nglInitShaders: the pixel and vertex shaders assembled (0x76120, 0x76220) and every material shader's set-up run in turn, the last one (the 0xc-byte shader object, vtable 0x7b3ecc) kept at 0x901ec4
void nglInitShaders(X86Context& c) {
    Push(c, 0x7B38C8u);  // 00045790 push 0x7B38C8
    Push(c, 0x901E70u);  // 00045795 push 0x901E70
    CallAt(c, 0x00076120, 0x0004579F);  // 0004579A call 0x00076120
    Push(c, 0x7B37B0u);  // 0004579F push 0x7B37B0
    Push(c, 0x901E74u);  // 000457A4 push 0x901E74
    CallAt(c, 0x00076120, 0x000457AE);  // 000457A9 call 0x00076120
    Push(c, 0x7B3760u);  // 000457AE push 0x7B3760
    Push(c, 0x901E78u);  // 000457B3 push 0x901E78
    CallAt(c, 0x00076120, 0x000457BD);  // 000457B8 call 0x00076120
    Push(c, 0x7B3710u);  // 000457BD push 0x7B3710
    Push(c, 0x1u);  // 000457C2 push 0x01
    Push(c, 0x901E84u);  // 000457C4 push 0x901E84
    Push(c, 0x8979A0u);  // 000457C9 push 0x8979A0
    CallAt(c, 0x00076220, 0x000457D3);  // 000457CE call 0x00076220
    c.esp = c.esp + 0x28u;  // 000457D3 add esp, 0x28
    CallAt(c, 0x00054A90, 0x000457DB);  // 000457D6 call 0x00054A90
    CallAt(c, 0x00054460, 0x000457E0);  // 000457DB call 0x00054460
    CallAt(c, 0x00053240, 0x000457E5);  // 000457E0 call 0x00053240
    CallAt(c, 0x00052C10, 0x000457EA);  // 000457E5 call 0x00052C10
    CallAt(c, 0x00051910, 0x000457EF);  // 000457EA call 0x00051910
    CallAt(c, 0x00051180, 0x000457F4);  // 000457EF call 0x00051180
    CallAt(c, 0x0004F320, 0x000457F9);  // 000457F4 call 0x0004F320
    CallAt(c, 0x0004E980, 0x000457FE);  // 000457F9 call 0x0004E980
    CallAt(c, 0x0004E410, 0x00045803);  // 000457FE call 0x0004E410
    CallAt(c, 0x0004DD10, 0x00045808);  // 00045803 call 0x0004DD10
    CallAt(c, 0x0004D520, 0x0004580D);  // 00045808 call 0x0004D520
    CallAt(c, 0x000462F0, 0x00045812);  // 0004580D call 0x000462F0
    CallAt(c, 0x000472A0, 0x00045817);  // 00045812 call 0x000472A0
    CallAt(c, 0x0004CB70, 0x0004581C);  // 00045817 call 0x0004CB70
    CallAt(c, 0x0004C410, 0x00045821);  // 0004581C call 0x0004C410
    CallAt(c, 0x0004BCC0, 0x00045826);  // 00045821 call 0x0004BCC0
    CallAt(c, 0x0004B520, 0x0004582B);  // 00045826 call 0x0004B520
    CallAt(c, 0x0004AD20, 0x00045830);  // 0004582B call 0x0004AD20
    CallAt(c, 0x00049BF0, 0x00045835);  // 00045830 call 0x00049BF0
    CallAt(c, 0x00048990, 0x0004583A);  // 00045835 call 0x00048990
    CallAt(c, 0x000482E0, 0x0004583F);  // 0004583A call 0x000482E0
    CallAt(c, 0x00047AD0, 0x00045844);  // 0004583F call 0x00047AD0
    goto loc_00046970;  // 00045844 jmp 0x00046970
loc_00046970:
    Push(c, 0xCu);  // 00046970 push 0x0C
    CallAt(c, 0x00042C10, 0x00046977);  // 00046972 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00046977 add esp, 0x04
    if (c.eax != 0) {  // 0004697C jz 0x000469A5
        W32(c.eax, 0x7B3EC0u);  // 0004697E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 00046984 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0004698A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0004698D mov [0x00909904], eax
        W32(c.eax, 0x7B3ECCu);  // 00046992 mov dword ptr [eax], 0x7B3ECC
        W8(0x901E8Cu, uint8_t(uint32_t(R8(0x901E8Cu)) & 0xF7u));  // 00046998 and byte ptr [0x00901E8C], 0xF7
        W32(0x901EC4u, c.eax);  // 0004699F mov [0x00901EC4], eax
        return Ret(c);  // 000469A4 ret
    }
    W32(0x901EC4u, 0x0u);  // 000469A5 mov dword ptr [0x00901EC4], 0x00
    return Ret(c);  // 000469AF ret
}

// cdOcean_Init: the ocean shader object (0xc bytes, vtable 0x7b6638) made, linked on the shader list 0x909904 and kept at 0x901f40, its flag cleared, then the wave defaults set (0x44eb0)
void cdOcean_Init(X86Context& c) {
    Push(c, 0xCu);  // 0004F320 push 0x0C
    CallAt(c, 0x00042C10, 0x0004F327);  // 0004F322 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004F327 add esp, 0x04
    if (c.eax != 0) {  // 0004F32C jz 0x0004F359
        W32(c.eax, 0x7B3EC0u);  // 0004F32E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 0004F334 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0004F33A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0004F33D mov [0x00909904], eax
        W32(c.eax, 0x7B6638u);  // 0004F342 mov dword ptr [eax], 0x7B6638
        W8(0x901E8Du, uint8_t(uint32_t(R8(0x901E8Du)) & 0xFBu));  // 0004F348 and byte ptr [0x00901E8D], 0xFB
        W32(0x901F40u, c.eax);  // 0004F34F mov [0x00901F40], eax
        return Jump(c, 0x00044EB0);  // 0004F354 jmp 0x00044EB0
    }
    W32(0x901F40u, 0x0u);  // 0004F359 mov dword ptr [0x00901F40], 0x00
    return Jump(c, 0x00044EB0);  // 0004F363 jmp 0x00044EB0
}

// nglResourceManager_Find: 0 when the manager's list (+8) is empty, else the lookup of the argument in the list at +4 (0x64080) (ret 4)
void nglResourceManager_Find(X86Context& c) {
    goto loc_000666F0;
loc_00064080:
    c.eax = R32(c.ecx + 0x8u);  // 00064080 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x8u;  // 00064083 sub esp, 0x08
    if (c.eax != 0) return Jump(c, 0x00064090);  // 00064088 jnz 0x00064090
    c.esp = c.esp + 0x8u;  // 0006408A add esp, 0x08
    return Ret(c, 0x4);  // 0006408D ret 0x04
loc_000666F0:
    c.ecx = c.ecx + 0x4u;  // 000666F0 add ecx, 0x04
    goto loc_00064080;  // 000666F3 jmp 0x00064080
}

// nglAllocFrameGpuThunk: a jump to Mem_AlignedAlloc (0x93950)
void nglAllocFrameGpuThunk(X86Context& c) {
    return Jump(c, 0x00093950);  // 00066AF0 jmp 0x00093950
}

// nglMeshBuilder_End: for each section of the mesh being built (0x902920), its index buffer allocated, filled from the indices and rebased by the section's first vertex
void nglMeshBuilder_End(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x902920u);  // 00067250 mov eax, [0x00902920]
    c.ecx = R32(c.eax + 0x4u);  // 00067255 mov ecx, [eax+0x04]
    c.esp = c.esp - 0x10u;  // 00067258 sub esp, 0x10
    if ((c.ecx & 0x40000u) != 0) goto loc_0006732A;  // 00067261 jnz 0x0006732A
    c.edx = R32(c.eax + 0xCu);  // 00067267 mov edx, [eax+0x0C]
    c.edx = R32(c.edx + 0x4u);  // 0006726A mov edx, [edx+0x04]
    c.edx = R32(c.edx + 0x30u);  // 0006726D mov edx, [edx+0x30]
    c.ecx = c.eax + 0xCu;  // 00067270 lea ecx, [eax+0x0C]
    W32(c.esp + 0x8u, c.edx);  // 00067273 mov [esp+0x08], edx
    c.edx = c.eax + 0x8u;  // 00067277 lea edx, [eax+0x08]
    Push(c, c.esi);  // 0006727A push esi
    ua = R32(c.edx); ub = 0x0u;
    W32(c.esp + 0x8u, c.ecx);  // 0006727E mov [esp+0x08], ecx
    W32(c.esp + 0x4u, 0x0u);  // 00067282 mov dword ptr [esp+0x04], 0x00
    W32(c.esp + 0x10u, c.edx);  // 0006728A mov [esp+0x10], edx
    if (ua <= ub) goto loc_00067329;  // 0006728E jbe 0x00067329
    Push(c, c.ebx);  // 00067294 push ebx
    Push(c, c.ebp);  // 00067295 push ebp
    Push(c, c.edi);  // 00067296 push edi
    goto loc_000672A0;  // 00067297 jmp 0x000672A0
loc_00067299:
    c.ecx = R32(c.esp + 0x14u);  // 00067299 mov ecx, [esp+0x14]
    c.ecx = c.ecx;  // 0006729D lea ecx, [ecx]
loc_000672A0:
    c.eax = R32(c.ecx);  // 000672A0 mov eax, [ecx]
    c.ecx = R32(c.esp + 0x10u);  // 000672A2 mov ecx, [esp+0x10]
    c.ebx = R32(c.eax + c.ecx * 8 + 0x4u);  // 000672A6 mov ebx, [eax+ecx*8+0x04]
    c.edi = R32(c.ebx + 0x2Cu);  // 000672AA mov edi, [ebx+0x2C]
    c.ebp = R32(c.ebx + 0x30u);  // 000672AD mov ebp, [ebx+0x30]
    c.esi = c.ebx + 0x30u;  // 000672B0 lea esi, [ebx+0x30]
    c.edi = c.edi << 1u;  // 000672B3 shl edi, 0x01
    Push(c, c.edi);  // 000672B5 push edi
    c.ecx = c.esi;  // 000672B6 mov ecx, esi
    CallAt(c, 0x0007A3A0, 0x000672BD);  // 000672B8 call 0x0007A3A0
    Push(c, 0x0u);  // 000672BD push 0x00
    Push(c, 0x0u);  // 000672BF push 0x00
    c.ecx = c.esi;  // 000672C1 mov ecx, esi
    CallAt(c, 0x0007A400, 0x000672C8);  // 000672C3 call 0x0007A400
    Push(c, 0x0u);  // 000672C8 push 0x00
    Push(c, c.edi);  // 000672CA push edi
    Push(c, c.ebp);  // 000672CB push ebp
    c.ecx = c.esi;  // 000672CC mov ecx, esi
    CallAt(c, 0x0007A420, 0x000672D3);  // 000672CE call 0x0007A420
    c.ecx = c.esi;  // 000672D3 mov ecx, esi
    CallAt(c, 0x0007A410, 0x000672DA);  // 000672D5 call 0x0007A410
    Push(c, 0x0u);  // 000672DA push 0x00
    Push(c, 0x0u);  // 000672DC push 0x00
    c.ecx = c.esi;  // 000672DE mov ecx, esi
    CallAt(c, 0x0007A400, 0x000672E5);  // 000672E0 call 0x0007A400
    c.edx = R32(c.ebx + 0x2Cu);  // 000672E5 mov edx, [ebx+0x2C]
    c.ecx = 0u;  // 000672E8 xor ecx, ecx
    if (int32_t(c.edx) == 0) goto loc_00067303;  // 000672EC jbe 0x00067303
    c.edi = c.edi;  // 000672EE mov edi, edi
loc_000672F0:
    c.edx = R32(c.esp + 0x18u);  // 000672F0 mov edx, [esp+0x18]
    SetLow16(c.edx, uint32_t(R16(c.edx)));  // 000672F4 mov dx, word ptr [edx]
    W16(c.eax + c.ecx * 2, uint16_t(uint32_t(R16(c.eax + c.ecx * 2)) - (c.edx & 0xFFFF)));  // 000672F7 sub word ptr [eax+ecx*2], dx
    c.edx = R32(c.ebx + 0x2Cu);  // 000672FB mov edx, [ebx+0x2C]
    c.ecx = c.ecx + 1u;  // 000672FE inc ecx
    if (c.ecx < c.edx) goto loc_000672F0;  // 00067301 jb 0x000672F0
loc_00067303:
    c.ecx = c.esi;  // 00067303 mov ecx, esi
    CallAt(c, 0x0007A410, 0x0006730A);  // 00067305 call 0x0007A410
    c.eax = R32(c.esp + 0x10u);  // 0006730A mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x1Cu);  // 0006730E mov ecx, [esp+0x1C]
    c.edx = R32(c.ecx);  // 00067312 mov edx, [ecx]
    c.eax = c.eax + 1u;  // 00067314 inc eax
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x10u, c.eax);  // 00067317 mov [esp+0x10], eax
    if (ua < ub) goto loc_00067299;  // 0006731B jb 0x00067299
    c.eax = R32(0x902920u);  // 00067321 mov eax, [0x00902920]
    c.edi = Pop(c);  // 00067326 pop edi
    c.ebp = Pop(c);  // 00067327 pop ebp
    c.ebx = Pop(c);  // 00067328 pop ebx
loc_00067329:
    c.esi = Pop(c);  // 00067329 pop esi
loc_0006732A:
    c.esp = c.esp + 0x10u;  // 0006732A add esp, 0x10
    return Ret(c);  // 0006732D ret
}

// nglRelocateMesh: a mesh loaded at a new address: its pointers (+0x14, +0x1c, +0xc and the tables they hold) moved by the difference of the two addresses, each section relocated (0x7a450)
void nglRelocateMesh(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x8u);  // 000677B0 mov edx, [esp+0x08]
    Push(c, c.ebx);  // 000677B4 push ebx
    Push(c, c.ebp);  // 000677B5 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 000677B6 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 000677BA push esi
    c.esi = R32(c.esp + 0x18u);  // 000677BB mov esi, [esp+0x18]
    c.eax = R32(c.esi + 0x14u);  // 000677BF mov eax, [esi+0x14]
    c.ebx = c.ebp;  // 000677C2 mov ebx, ebp
    c.ebx = c.ebx - c.edx;  // 000677C4 sub ebx, edx
    ua = c.eax;
    Push(c, c.edi);  // 000677C8 push edi
    if (ua != 0) {  // 000677C9 jz 0x000677D0
        c.eax = c.eax + c.ebx;  // 000677CB add eax, ebx
        W32(c.esi + 0x14u, c.eax);  // 000677CD mov [esi+0x14], eax
    }
    c.eax = R32(c.esi + 0x1Cu);  // 000677D0 mov eax, [esi+0x1C]
    if (c.eax != 0) {  // 000677D5 jz 0x000677DC
        c.eax = c.eax + c.ebx;  // 000677D7 add eax, ebx
        W32(c.esi + 0x1Cu, c.eax);  // 000677D9 mov [esi+0x1C], eax
    }
    c.eax = R32(c.esi + 0xCu);  // 000677DC mov eax, [esi+0x0C]
    if (c.eax != 0) {  // 000677E1 jz 0x000677E8
        c.eax = c.eax + c.ebx;  // 000677E3 add eax, ebx
        W32(c.esi + 0xCu, c.eax);  // 000677E5 mov [esi+0x0C], eax
    }
    c.eax = R32(c.esi + 0x18u);  // 000677E8 mov eax, [esi+0x18]
    c.ecx = 0u;  // 000677EB xor ecx, ecx
    if (int32_t(c.eax) == 0) goto loc_0006780A;  // 000677EF jbe 0x0006780A
loc_000677F1:
    c.eax = R32(c.esi + 0x1Cu);  // 000677F1 mov eax, [esi+0x1C]
    c.edx = R32(c.eax + c.ecx * 8);  // 000677F4 mov edx, [eax+ecx*8]
    ua = c.edx;
    c.eax = c.eax + c.ecx * 8;  // 000677F9 lea eax, [eax+ecx*8]
    if (ua != 0) {  // 000677FC jz 0x00067802
        c.edx = c.edx + c.ebx;  // 000677FE add edx, ebx
        W32(c.eax, c.edx);  // 00067800 mov [eax], edx
    }
    c.eax = R32(c.esi + 0x18u);  // 00067802 mov eax, [esi+0x18]
    c.ecx = c.ecx + 1u;  // 00067805 inc ecx
    if (c.ecx < c.eax) goto loc_000677F1;  // 00067808 jb 0x000677F1
loc_0006780A:
    c.eax = R32(c.esi + 0x8u);  // 0006780A mov eax, [esi+0x08]
    c.edi = 0u;  // 0006780D xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00067842;  // 00067811 jbe 0x00067842
loc_00067813:
    c.ecx = R32(c.esi + 0xCu);  // 00067813 mov ecx, [esi+0x0C]
    c.eax = c.ecx + c.edi * 8 + 0x4u;  // 00067816 lea eax, [ecx+edi*8+0x04]
    c.ecx = R32(c.eax);  // 0006781A mov ecx, [eax]
    if (c.ecx != 0) {  // 0006781E jz 0x00067824
        c.ecx = c.ecx + c.ebx;  // 00067820 add ecx, ebx
        W32(c.eax, c.ecx);  // 00067822 mov [eax], ecx
    }
    c.edx = R32(c.esi + 0xCu);  // 00067824 mov edx, [esi+0x0C]
    c.eax = R32(c.edx + c.edi * 8 + 0x4u);  // 00067827 mov eax, [edx+edi*8+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 0006782B mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0006782F push eax
    Push(c, c.ecx);  // 00067830 push ecx
    Push(c, c.ebp);  // 00067831 push ebp
    CallAt(c, 0x0007A450, 0x00067837);  // 00067832 call 0x0007A450
    c.eax = R32(c.esi + 0x8u);  // 00067837 mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 0006783A add esp, 0x0C
    c.edi = c.edi + 1u;  // 0006783D inc edi
    if (c.edi < c.eax) goto loc_00067813;  // 00067840 jb 0x00067813
loc_00067842:
    c.edi = Pop(c);  // 00067842 pop edi
    c.esi = Pop(c);  // 00067843 pop esi
    c.ebp = Pop(c);  // 00067844 pop ebp
    c.ebx = Pop(c);  // 00067845 pop ebx
    return Ret(c);  // 00067846 ret
}

// nglInitMeshManagers: the three resource lists (0x902a84, 0x902a80, 0x902a88; vtables 0x7bdf84, 0x7bdfd0, 0x7be01c) and the fourth (0x903d40) made, and the two shader caches (0x902ad4, 0x902ac0) set up
void nglInitMeshManagers(X86Context& c) {
    Push(c, c.ebx);  // 00067880 push ebx
    Push(c, c.esi);  // 00067881 push esi
    c.ebx = 0u;  // 00067882 xor ebx, ebx
    Push(c, c.ebx);  // 00067884 push ebx
    Push(c, 0x4u);  // 00067885 push 0x04
    Push(c, 0x14u);  // 00067887 push 0x14
    W8(0x902980u, uint8_t((c.ebx & 0xFF)));  // 00067889 mov byte ptr [0x00902980], bl
    CallAt(c, 0x00093950, 0x00067894);  // 0006788F call 0x00093950
    c.esi = c.eax;  // 00067894 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00067896 add esp, 0x0C
    if (c.esi != c.ebx) {  // 0006789B jz 0x000678BD
        W32(c.esi, 0x7BDF84u);  // 0006789D mov dword ptr [esi], 0x7BDF84
        CallAt(c, 0x001EFCC0, 0x000678A8);  // 000678A3 call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 000678A8 mov [esi+0x04], eax
        W32(c.esi + 0x8u, 0x7u);  // 000678AB mov dword ptr [esi+0x08], 0x07
        W32(c.esi + 0xCu, c.ebx);  // 000678B2 mov [esi+0x0C], ebx
        W32(0x902A84u, c.esi);  // 000678B5 mov [0x00902A84], esi
        goto loc_000678C3;  // 000678BB jmp 0x000678C3
    }
    W32(0x902A84u, c.ebx);  // 000678BD mov [0x00902A84], ebx
loc_000678C3:
    Push(c, c.ebx);  // 000678C3 push ebx
    Push(c, 0x4u);  // 000678C4 push 0x04
    Push(c, 0x14u);  // 000678C6 push 0x14
    CallAt(c, 0x00093950, 0x000678CD);  // 000678C8 call 0x00093950
    c.esi = c.eax;  // 000678CD mov esi, eax
    c.esp = c.esp + 0xCu;  // 000678CF add esp, 0x0C
    if (c.esi != c.ebx) {  // 000678D4 jz 0x000678F6
        W32(c.esi, 0x7BDFD0u);  // 000678D6 mov dword ptr [esi], 0x7BDFD0
        CallAt(c, 0x001EFCC0, 0x000678E1);  // 000678DC call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 000678E1 mov [esi+0x04], eax
        W32(c.esi + 0x8u, 0x7u);  // 000678E4 mov dword ptr [esi+0x08], 0x07
        W32(c.esi + 0xCu, c.ebx);  // 000678EB mov [esi+0x0C], ebx
        W32(0x902A80u, c.esi);  // 000678EE mov [0x00902A80], esi
        goto loc_000678FC;  // 000678F4 jmp 0x000678FC
    }
    W32(0x902A80u, c.ebx);  // 000678F6 mov [0x00902A80], ebx
loc_000678FC:
    Push(c, c.ebx);  // 000678FC push ebx
    Push(c, 0x4u);  // 000678FD push 0x04
    Push(c, 0x14u);  // 000678FF push 0x14
    CallAt(c, 0x00093950, 0x00067906);  // 00067901 call 0x00093950
    c.esi = c.eax;  // 00067906 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00067908 add esp, 0x0C
    if (c.esi != c.ebx) {  // 0006790D jz 0x0006792F
        W32(c.esi, 0x7BE01Cu);  // 0006790F mov dword ptr [esi], 0x7BE01C
        CallAt(c, 0x001EFCC0, 0x0006791A);  // 00067915 call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 0006791A mov [esi+0x04], eax
        W32(c.esi + 0x8u, 0x7u);  // 0006791D mov dword ptr [esi+0x08], 0x07
        W32(c.esi + 0xCu, c.ebx);  // 00067924 mov [esi+0x0C], ebx
        W32(0x902A88u, c.esi);  // 00067927 mov [0x00902A88], esi
        goto loc_00067935;  // 0006792D jmp 0x00067935
    }
    W32(0x902A88u, c.ebx);  // 0006792F mov [0x00902A88], ebx
loc_00067935:
    c.ecx = 0x902AD4u;  // 00067935 mov ecx, 0x902AD4
    CallAt(c, 0x00094070, 0x0006793F);  // 0006793A call 0x00094070
    c.ecx = 0x902AC0u;  // 0006793F mov ecx, 0x902AC0
    CallAt(c, 0x00094070, 0x00067949);  // 00067944 call 0x00094070
    c.esi = Pop(c);  // 00067949 pop esi
    c.ebx = Pop(c);  // 0006794A pop ebx
    goto loc_0007ACF0;  // 0006794B jmp 0x0007ACF0
loc_0007ACF0:
    Push(c, c.esi);  // 0007ACF0 push esi
    Push(c, 0x0u);  // 0007ACF1 push 0x00
    Push(c, 0x4u);  // 0007ACF3 push 0x04
    Push(c, 0x14u);  // 0007ACF5 push 0x14
    CallAt(c, 0x00093950, 0x0007ACFC);  // 0007ACF7 call 0x00093950
    c.esi = c.eax;  // 0007ACFC mov esi, eax
    c.esp = c.esp + 0xCu;  // 0007ACFE add esp, 0x0C
    if (c.esi != 0) {  // 0007AD03 jz 0x0007AD29
        W32(c.esi, 0x7C1284u);  // 0007AD05 mov dword ptr [esi], 0x7C1284
        CallAt(c, 0x001EFCC0, 0x0007AD10);  // 0007AD0B call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 0007AD10 mov [esi+0x04], eax
        W32(c.esi + 0x8u, 0x7u);  // 0007AD13 mov dword ptr [esi+0x08], 0x07
        W32(c.esi + 0xCu, 0x0u);  // 0007AD1A mov dword ptr [esi+0x0C], 0x00
        W32(0x903D40u, c.esi);  // 0007AD21 mov [0x00903D40], esi
        c.esi = Pop(c);  // 0007AD27 pop esi
        return Ret(c);  // 0007AD28 ret
    }
    W32(0x903D40u, 0x0u);  // 0007AD29 mov dword ptr [0x00903D40], 0x00
    c.esi = Pop(c);  // 0007AD33 pop esi
    return Ret(c);  // 0007AD34 ret
}

// nglSetTextureAddressMode: a texture stage's address and filter mode set from the mode argument: the stage's three words in the state block 0x3f5c74 and its dirty bit in 0x3f8320, the mode kept at ecx+0x20+stage*4 (ret 0xc)
void nglSetTextureAddressMode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 0006AD00 mov al, byte ptr [esp+0x08]
    Push(c, c.ebx);  // 0006AD04 push ebx
    Push(c, c.ebp);  // 0006AD05 push ebp
    c.ebx = 0x2u;  // 0006AD06 mov ebx, 0x02
    ua = (c.ebx & 0xFF); ub = (c.eax & 0xFF);
    Push(c, c.esi);  // 0006AD0D push esi
    c.edx = c.ecx;  // 0006AD0E mov edx, ecx
    c.ecx = R32(c.esp + 0x10u);  // 0006AD10 mov ecx, [esp+0x10]
    Push(c, c.edi);  // 0006AD14 push edi
    if ((ua & ub) != 0) {  // 0006AD15 jz 0x0006AD5A
        if (R32(c.edx + c.ecx * 4 + 0x20u) == c.ebx) goto loc_0006AE43;  // 0006AD1B jz 0x0006AE43
        c.ebp = R32(0x3F8320u);  // 0006AD21 mov ebp, [0x003F8320]
        c.esi = 0x1u;  // 0006AD27 mov esi, 0x01
        c.edi = c.esi;  // 0006AD2C mov edi, esi
        c.edi = c.edi << (c.ecx & 31);  // 0006AD2E shl edi, cl
        c.eax = c.ecx;  // 0006AD30 mov eax, ecx
        c.eax = c.eax << 7u;  // 0006AD32 shl eax, 0x07
        W32(c.eax + 0x3F5C74u, c.ebx);  // 0006AD35 mov [eax+0x3F5C74], ebx
        c.ebp = c.ebp | c.edi;  // 0006AD3B or ebp, edi
        W32(c.eax + 0x3F5C78u, c.ebx);  // 0006AD3D mov [eax+0x3F5C78], ebx
        c.edi = Pop(c);  // 0006AD43 pop edi
        W32(c.eax + 0x3F5C7Cu, c.esi);  // 0006AD44 mov [eax+0x3F5C7C], esi
        c.esi = Pop(c);  // 0006AD4A pop esi
        W32(0x3F8320u, c.ebp);  // 0006AD4B mov [0x003F8320], ebp
        c.ebp = Pop(c);  // 0006AD51 pop ebp
        W32(c.edx + c.ecx * 4 + 0x20u, c.ebx);  // 0006AD52 mov [edx+ecx*4+0x20], ebx
        c.ebx = Pop(c);  // 0006AD56 pop ebx
        return Ret(c, 0xC);  // 0006AD57 ret 0x0C
    }
    if (((c.eax & 0xFF) & 0x4u) != 0) {  // 0006AD5C jz 0x0006ADA6
        c.eax = R32(c.edx + c.ecx * 4 + 0x20u);  // 0006AD5E mov eax, [edx+ecx*4+0x20]
        c.esi = 0x4u;  // 0006AD62 mov esi, 0x04
        if (c.eax == c.esi) goto loc_0006AE43;  // 0006AD69 jz 0x0006AE43
        c.ebp = R32(0x3F8320u);  // 0006AD6F mov ebp, [0x003F8320]
        c.edi = 0x1u;  // 0006AD75 mov edi, 0x01
        c.edi = c.edi << (c.ecx & 31);  // 0006AD7A shl edi, cl
        c.eax = c.ecx;  // 0006AD7C mov eax, ecx
        c.eax = c.eax << 7u;  // 0006AD7E shl eax, 0x07
        W32(c.eax + 0x3F5C74u, c.ebx);  // 0006AD81 mov [eax+0x3F5C74], ebx
        c.ebp = c.ebp | c.edi;  // 0006AD87 or ebp, edi
        W32(c.eax + 0x3F5C78u, c.ebx);  // 0006AD89 mov [eax+0x3F5C78], ebx
        c.edi = Pop(c);  // 0006AD8F pop edi
        W32(0x3F8320u, c.ebp);  // 0006AD90 mov [0x003F8320], ebp
        W32(c.eax + 0x3F5C7Cu, c.ebx);  // 0006AD96 mov [eax+0x3F5C7C], ebx
        W32(c.edx + c.ecx * 4 + 0x20u, c.esi);  // 0006AD9C mov [edx+ecx*4+0x20], esi
        c.esi = Pop(c);  // 0006ADA0 pop esi
        c.ebp = Pop(c);  // 0006ADA1 pop ebp
        c.ebx = Pop(c);  // 0006ADA2 pop ebx
        return Ret(c, 0xC);  // 0006ADA3 ret 0x0C
    }
    ua = (c.eax & 0xFF); ub = 0x8u;
    c.eax = R32(c.edx + c.ecx * 4 + 0x20u);  // 0006ADA8 mov eax, [edx+ecx*4+0x20]
    c.esi = 0x1u;  // 0006ADAC mov esi, 0x01
    if ((ua & ub) != 0) {  // 0006ADB1 jz 0x0006AE12
        if (c.eax != 0x8u) {  // 0006ADB6 jz 0x0006ADEE
            c.ebp = R32(0x3F8320u);  // 0006ADB8 mov ebp, [0x003F8320]
            c.eax = c.ecx;  // 0006ADBE mov eax, ecx
            c.eax = c.eax << 7u;  // 0006ADC0 shl eax, 0x07
            c.edi = 0x3u;  // 0006ADC3 mov edi, 0x03
            W32(c.eax + 0x3F5C74u, c.edi);  // 0006ADC8 mov [eax+0x3F5C74], edi
            W32(c.eax + 0x3F5C78u, c.edi);  // 0006ADCE mov [eax+0x3F5C78], edi
            c.edi = c.esi;  // 0006ADD4 mov edi, esi
            c.edi = c.edi << (c.ecx & 31);  // 0006ADD6 shl edi, cl
            W32(c.eax + 0x3F5C7Cu, c.ebx);  // 0006ADD8 mov [eax+0x3F5C7C], ebx
            c.ebp = c.ebp | c.edi;  // 0006ADDE or ebp, edi
            W32(0x3F8320u, c.ebp);  // 0006ADE0 mov [0x003F8320], ebp
            W32(c.edx + c.ecx * 4 + 0x20u, 0x8u);  // 0006ADE6 mov dword ptr [edx+ecx*4+0x20], 0x08
        }
        c.edx = R32(0x3F8320u);  // 0006ADEE mov edx, [0x003F8320]
        c.eax = R32(c.esp + 0x1Cu);  // 0006ADF4 mov eax, [esp+0x1C]
        c.esi = c.esi << (c.ecx & 31);  // 0006ADF8 shl esi, cl
        c.edi = Pop(c);  // 0006ADFA pop edi
        c.edx = c.edx | c.esi;  // 0006ADFB or edx, esi
        c.esi = Pop(c);  // 0006ADFD pop esi
        c.ecx = c.ecx << 7u;  // 0006ADFE shl ecx, 0x07
        c.ebp = Pop(c);  // 0006AE01 pop ebp
        W32(0x3F8320u, c.edx);  // 0006AE02 mov [0x003F8320], edx
        W32(c.ecx + 0x3F5C88u, c.eax);  // 0006AE08 mov [ecx+0x3F5C88], eax
        c.ebx = Pop(c);  // 0006AE0E pop ebx
        return Ret(c, 0xC);  // 0006AE0F ret 0x0C
    }
    if (c.eax == c.esi) goto loc_0006AE43;  // 0006AE14 jz 0x0006AE43
    c.ebx = R32(0x3F8320u);  // 0006AE16 mov ebx, [0x003F8320]
    c.edi = c.esi;  // 0006AE1C mov edi, esi
    c.edi = c.edi << (c.ecx & 31);  // 0006AE1E shl edi, cl
    c.eax = c.ecx;  // 0006AE20 mov eax, ecx
    c.eax = c.eax << 7u;  // 0006AE22 shl eax, 0x07
    W32(c.eax + 0x3F5C74u, c.esi);  // 0006AE25 mov [eax+0x3F5C74], esi
    W32(c.eax + 0x3F5C78u, c.esi);  // 0006AE2B mov [eax+0x3F5C78], esi
    c.ebx = c.ebx | c.edi;  // 0006AE31 or ebx, edi
    W32(0x3F8320u, c.ebx);  // 0006AE33 mov [0x003F8320], ebx
    W32(c.eax + 0x3F5C7Cu, c.esi);  // 0006AE39 mov [eax+0x3F5C7C], esi
    W32(c.edx + c.ecx * 4 + 0x20u, c.esi);  // 0006AE3F mov [edx+ecx*4+0x20], esi
loc_0006AE43:
    c.edi = Pop(c);  // 0006AE43 pop edi
    c.esi = Pop(c);  // 0006AE44 pop esi
    c.ebp = Pop(c);  // 0006AE45 pop ebp
    c.ebx = Pop(c);  // 0006AE46 pop ebx
    return Ret(c, 0xC);  // 0006AE47 ret 0x0C
}

// nglSkipList_RemoveThunk: ecx moved to its +4 and on to nglSkipList_Remove (0x7ad80)
void nglSkipList_RemoveThunk(X86Context& c) {
    c.ecx = c.ecx + 0x4u;  // 0007AEB0 add ecx, 0x04
    return Jump(c, 0x0007AD80);  // 0007AEB3 jmp 0x0007AD80
}

// AnimManager_RemoveKeyThunk: ecx moved to its +4 and on to the skip list's key removal (0x7bff0)
void AnimManager_RemoveKeyThunk(X86Context& c) {
    c.ecx = c.ecx + 0x4u;  // 00083EF0 add ecx, 0x04
    return Jump(c, 0x0007BFF0);  // 00083EF3 jmp 0x0007BFF0
}

// nglShaderList_InitAll: every shader object on the list at 0x909904 has its first virtual method (its set-up) run
void nglShaderList_InitAll(X86Context& c) {
    Push(c, c.esi);  // 00093BE0 push esi
    c.esi = R32(0x909904u);  // 00093BE1 mov esi, [0x00909904]
    if (c.esi == 0) goto loc_00093BFD;  // 00093BE9 jz 0x00093BFD
    goto loc_00093BF0;  // 00093BEB jmp 0x00093BF0
loc_00093BF0:
    c.eax = R32(c.esi);  // 00093BF0 mov eax, [esi]
    c.ecx = c.esi;  // 00093BF2 mov ecx, esi
    CallAt(c, R32(c.eax), 0x00093BF6);  // 00093BF4 call [eax]
    c.esi = R32(c.esi + 0x4u);  // 00093BF6 mov esi, [esi+0x04]
    if (c.esi != 0) goto loc_00093BF0;  // 00093BFB jnz 0x00093BF0
loc_00093BFD:
    c.esi = Pop(c);  // 00093BFD pop esi
    return Ret(c);  // 00093BFE ret
}

// FxNull_Init: the null effect shader object (0xc bytes from the allocator at 0x8bb760, vtable 0x7c66f4) made and linked on the shader list 0x909904
void FxNull_Init(X86Context& c) {
    goto loc_0009CD00;  // 00094160 jmp 0x0009CD00
loc_0009CD00:
    c.ecx = R32(0x8BB760u);  // 0009CD00 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009CD06 mov eax, [ecx]
    Push(c, 0x4u);  // 0009CD08 push 0x04
    Push(c, 0xCu);  // 0009CD0A push 0x0C
    CallAt(c, R32(c.eax + 0x4u), 0x0009CD0F);  // 0009CD0C call [eax+0x04]
    if (c.eax != 0) {  // 0009CD11 jz 0x0009CD2D
        W32(c.eax, 0x7B3EC0u);  // 0009CD13 mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 0009CD19 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0009CD1F mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0009CD22 mov [0x00909904], eax
        W32(c.eax, 0x7C66F4u);  // 0009CD27 mov dword ptr [eax], 0x7C66F4
    }
    return Ret(c);  // 0009CD2D ret
}

// FX_ResetParticleSystem: the effect pools' statistics reset (0x9bd80), then every effect of the pool at 0x909994+8 flagged (0x96420, 0x96430) and the bounds of every effect and of the systems at 0x9099ac gathered (0x949e0)
void FX_ResetParticleSystem(X86Context& c) {
    CallAt(c, 0x0009BD80, 0x00094175);  // 00094170 call 0x0009BD80
    goto loc_000950B0;  // 00094175 jmp 0x000950B0
loc_000950B0:
    Push(c, c.ebp);  // 000950B0 push ebp
    c.ebp = c.esp;  // 000950B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000950B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 000950B6 sub esp, 0x28
    Push(c, c.esi);  // 000950B9 push esi
    c.esi = R32(0x909994u);  // 000950BA mov esi, [0x00909994]
    c.esi = c.esi + 0x8u;  // 000950C0 add esi, 0x08
    Push(c, c.edi);  // 000950C3 push edi
    c.ecx = c.esi;  // 000950C4 mov ecx, esi
    CallAt(c, 0x0009B960, 0x000950CB);  // 000950C6 call 0x0009B960
    c.eax = R32(c.esi);  // 000950CB mov eax, [esi]
    c.edi = 0u;  // 000950CD xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_000950EE;  // 000950D1 jle 0x000950EE
loc_000950D3:
    Push(c, c.edi);  // 000950D3 push edi
    c.ecx = c.esi;  // 000950D4 mov ecx, esi
    CallAt(c, 0x0009B810, 0x000950DB);  // 000950D6 call 0x0009B810
    if (c.eax != 0) {  // 000950DD jz 0x000950E7
        c.ecx = R32(c.eax + 0x48u);  // 000950DF mov ecx, [eax+0x48]
        CallAt(c, 0x00096420, 0x000950E7);  // 000950E2 call 0x00096420
    }
    c.eax = R32(c.esi);  // 000950E7 mov eax, [esi]
    c.edi = c.edi + 1u;  // 000950E9 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_000950D3;  // 000950EC jl 0x000950D3
loc_000950EE:
    c.eax = R32(c.esi);  // 000950EE mov eax, [esi]
    c.edi = 0u;  // 000950F0 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_00095121;  // 000950F4 jle 0x00095121
loc_000950F6:
    Push(c, c.edi);  // 000950F6 push edi
    c.ecx = c.esi;  // 000950F7 mov ecx, esi
    CallAt(c, 0x0009B810, 0x000950FE);  // 000950F9 call 0x0009B810
    if (c.eax == 0) goto loc_0009511A;  // 00095100 jz 0x0009511A
    c.eax = R32(c.eax + 0x48u);  // 00095102 mov eax, [eax+0x48]
    if (c.eax == 0) goto loc_0009511A;  // 00095107 jz 0x0009511A
    c.ecx = R32(c.eax + 0xC0u);  // 00095109 mov ecx, [eax+0xC0]
    if (c.ecx != 0) goto loc_0009511A;  // 00095111 jnz 0x0009511A
    c.ecx = c.eax;  // 00095113 mov ecx, eax
    CallAt(c, 0x00096430, 0x0009511A);  // 00095115 call 0x00096430
loc_0009511A:
    c.eax = R32(c.esi);  // 0009511A mov eax, [esi]
    c.edi = c.edi + 1u;  // 0009511C inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_000950F6;  // 0009511F jl 0x000950F6
loc_00095121:
    c.eax = R32(c.esi);  // 00095121 mov eax, [esi]
    c.edi = 0u;  // 00095123 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0009514F;  // 00095127 jle 0x0009514F
    c.esp = c.esp;  // 00095129 lea esp, [esp]
loc_00095130:
    Push(c, c.edi);  // 00095130 push edi
    c.ecx = c.esi;  // 00095131 mov ecx, esi
    CallAt(c, 0x0009B810, 0x00095138);  // 00095133 call 0x0009B810
    if (c.eax != 0) {  // 0009513A jz 0x00095148
        c.ecx = c.esp + 0x10u;  // 0009513C lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00095140 push ecx
        c.ecx = c.eax;  // 00095141 mov ecx, eax
        CallAt(c, 0x000949E0, 0x00095148);  // 00095143 call 0x000949E0
    }
    c.eax = R32(c.esi);  // 00095148 mov eax, [esi]
    c.edi = c.edi + 1u;  // 0009514A inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00095130;  // 0009514D jl 0x00095130
loc_0009514F:
    c.eax = R32(0x909B8Cu);  // 0009514F mov eax, [0x00909B8C]
    c.esi = 0u;  // 00095154 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_0009517F;  // 00095158 jle 0x0009517F
    c.ebx = c.ebx;  // 0009515A lea ebx, [ebx]
loc_00095160:
    c.ecx = R32(c.esi * 4 + 0x9099ACu);  // 00095160 mov ecx, [esi*4+0x9099AC]
    if (c.ecx != 0) {  // 00095169 jz 0x00095175
        c.edx = c.esp + 0x10u;  // 0009516B lea edx, [esp+0x10]
        Push(c, c.edx);  // 0009516F push edx
        CallAt(c, 0x000949E0, 0x00095175);  // 00095170 call 0x000949E0
    }
    c.eax = R32(0x909B8Cu);  // 00095175 mov eax, [0x00909B8C]
    c.esi = c.esi + 1u;  // 0009517A inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00095160;  // 0009517D jl 0x00095160
loc_0009517F:
    c.edi = Pop(c);  // 0009517F pop edi
    c.esi = Pop(c);  // 00095180 pop esi
    c.esp = c.ebp;  // 00095181 mov esp, ebp
    c.ebp = Pop(c);  // 00095183 pop ebp
    return Ret(c);  // 00095184 ret
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(00016450) { Handle_GetVec44(ctx); }
DECOMP_FUNC(000165B0) { Handle_GetVec50(ctx); }
DECOMP_FUNC(0001B960) { MemContext_AllocOrHeap16(ctx); }
DECOMP_FUNC(00023AD0) { FXCmdSet_Init(ctx); }
DECOMP_FUNC(00025710) { nglMesh_ReleasePass(ctx); }
DECOMP_FUNC(00025850) { AnimResource_ReleasePass(ctx); }
DECOMP_FUNC(0002B5F0) { PhysManager_ResetSlots(ctx); }
DECOMP_FUNC(0002B6D0) { PhysManager_FreeBodies(ctx); }
DECOMP_FUNC(0002BDC0) { Entity_IsAheadOfPlayer(ctx); }
DECOMP_FUNC(0002BF00) { PathNodes_LinkEntities(ctx); }
DECOMP_FUNC(00042C10) { Z_MallocThunk(ctx); }
DECOMP_FUNC(00042C50) { Heap_Alloc16Thunk(ctx); }
DECOMP_FUNC(00042C60) { Heap_Alloc16Thunk2(ctx); }
DECOMP_FUNC(00042F00) { Heap_Consolidate(ctx); }
DECOMP_FUNC(00043260) { Heap_FreeBlock(ctx); }
DECOMP_FUNC(000456A0) { nglMaterialFindTexture(ctx); }
DECOMP_FUNC(00045790) { nglInitShaders(ctx); }
DECOMP_FUNC(0004F320) { cdOcean_Init(ctx); }
DECOMP_FUNC(000666F0) { nglResourceManager_Find(ctx); }
DECOMP_FUNC(00066AF0) { nglAllocFrameGpuThunk(ctx); }
DECOMP_FUNC(00067250) { nglMeshBuilder_End(ctx); }
DECOMP_FUNC(000677B0) { nglRelocateMesh(ctx); }
DECOMP_FUNC(00067880) { nglInitMeshManagers(ctx); }
DECOMP_FUNC(0006AD00) { nglSetTextureAddressMode(ctx); }
DECOMP_FUNC(0007AEB0) { nglSkipList_RemoveThunk(ctx); }
DECOMP_FUNC(00083EF0) { AnimManager_RemoveKeyThunk(ctx); }
DECOMP_FUNC(00093BE0) { nglShaderList_InitAll(ctx); }
DECOMP_FUNC(00094160) { FxNull_Init(ctx); }
DECOMP_FUNC(00094170) { FX_ResetParticleSystem(ctx); }
