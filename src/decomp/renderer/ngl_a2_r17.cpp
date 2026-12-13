// agent 2, round 17: NGL's palette and morph lists, dump writers, fog texture and scene helpers, drafted by
// tools/decomp/draft.py and reviewed against the game's listing, register for register (src/decomp/regs.h); checked
// with made-up cases (tools/decomp/tests/a2_r17.h) and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a2_r17(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a2_r17(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a2_r17(c, 0));
    x87_pop(c);
}

// nglTexture_Realize (00072AD0): (texture): the texture's memory sized and allocated (nglAllocTextureMemory 0x6a5c0),
// the block given to the texture (0x6a560) and its surfaces gathered (nglTextureGetSurfaces 0x6a340, a tail jump)
void nglTexture_Realize(X86Context& c) {
    Push(c, c.esi);  // 00072AD0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00072AD1 mov esi, [esp+0x08]
    c.ecx = c.esi;  // 00072AD5 mov ecx, esi
    CallAt(c, 0x0006A5C0, 0x00072ADC);  // 00072AD7 call 0x0006A5C0
    Push(c, c.eax);  // 00072ADC push eax
    c.ecx = c.esi;  // 00072ADD mov ecx, esi
    CallAt(c, 0x0006A560, 0x00072AE4);  // 00072ADF call 0x0006A560
    c.ecx = c.esi;  // 00072AE4 mov ecx, esi
    c.esi = Pop(c);  // 00072AE6 pop esi
    return Jump(c, 0x0006A340);  // 00072AE7 jmp 0x0006A340
}

// nglTexture_Unrealize (00072AF0): (texture): the texture's surfaces released (nglReleaseTextureSurfaces 0x6abe0),
// then its memory given back (0x6ab70, a tail jump)
void nglTexture_Unrealize(X86Context& c) {
    Push(c, c.esi);  // 00072AF0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00072AF1 mov esi, [esp+0x08]
    c.ecx = c.esi;  // 00072AF5 mov ecx, esi
    CallAt(c, 0x0006ABE0, 0x00072AFC);  // 00072AF7 call 0x0006ABE0
    c.ecx = c.esi;  // 00072AFC mov ecx, esi
    c.esi = Pop(c);  // 00072AFE pop esi
    return Jump(c, 0x0006AB70);  // 00072AFF jmp 0x0006AB70
}

// nglInitFogTextureHeaders (00072B70): (a, b): both fog render textures ([0x902e64], [0x902e68]) get their header set
// up from the same two arguments (nglTexture_InitHeader 0x6a4a0)
void nglInitFogTextureHeaders(X86Context& c) {
    c.ecx = R32(0x902E64u);  // 00072B70 mov ecx, [0x00902E64]
    Push(c, c.esi);  // 00072B76 push esi
    c.esi = R32(c.esp + 0xCu);  // 00072B77 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00072B7B push edi
    c.edi = R32(c.esp + 0xCu);  // 00072B7C mov edi, [esp+0x0C]
    Push(c, c.esi);  // 00072B80 push esi
    Push(c, c.edi);  // 00072B81 push edi
    CallAt(c, 0x0006A4A0, 0x00072B87);  // 00072B82 call 0x0006A4A0
    c.ecx = R32(0x902E68u);  // 00072B87 mov ecx, [0x00902E68]
    Push(c, c.esi);  // 00072B8D push esi
    Push(c, c.edi);  // 00072B8E push edi
    CallAt(c, 0x0006A4A0, 0x00072B94);  // 00072B8F call 0x0006A4A0
    c.edi = Pop(c);  // 00072B94 pop edi
    c.esi = Pop(c);  // 00072B95 pop esi
    return Ret(c);  // 00072B96 ret
}

// nglFreeFogTextures (00072CC0): (): the two fog render textures ([0x902e64], [0x902e68]) and the texture at
// [0x902e70] freed (nglFreeTexture 0x6ece0)
void nglFreeFogTextures(X86Context& c) {
    Push(c, c.esi);  // 00072CC0 push esi
    c.esi = 0x902E64u;  // 00072CC1 mov esi, 0x902E64
loc_00072CC6:
    c.eax = R32(c.esi);  // 00072CC6 mov eax, [esi]
    Push(c, c.eax);  // 00072CC8 push eax
    CallAt(c, 0x0006ECE0, 0x00072CCE);  // 00072CC9 call 0x0006ECE0
    c.esi = c.esi + 0x4u;  // 00072CCE add esi, 0x04
    c.esp = c.esp + 0x4u;  // 00072CD1 add esp, 0x04
    if (int32_t(c.esi) < int32_t(0x902E6Cu)) goto loc_00072CC6;  // 00072CDA jl 0x00072CC6
    c.ecx = R32(0x902E70u);  // 00072CDC mov ecx, [0x00902E70]
    Push(c, c.ecx);  // 00072CE2 push ecx
    CallAt(c, 0x0006ECE0, 0x00072CE8);  // 00072CE3 call 0x0006ECE0
    c.esp = c.esp + 0x4u;  // 00072CE8 add esp, 0x04
    c.esi = Pop(c);  // 00072CEB pop esi
    return Ret(c);  // 00072CEC ret
}

// nglRenderFogToTarget (00072CF0): (): the fog textures made sure of (nglAllocFogTextures 0x72b10), then the fog pass
// (0x71d40) run with the current scene's ([0x90259c]) render target (+0x2f8) as both its arguments
void nglRenderFogToTarget(X86Context& c) {
    CallAt(c, 0x00072B10, 0x00072CF5);  // 00072CF0 call 0x00072B10
    c.eax = R32(0x90259Cu);  // 00072CF5 mov eax, [0x0090259C]
    c.eax = R32(c.eax + 0x2F8u);  // 00072CFA mov eax, [eax+0x2F8]
    Push(c, c.eax);  // 00072D00 push eax
    Push(c, c.eax);  // 00072D01 push eax
    CallAt(c, 0x00071D40, 0x00072D07);  // 00072D02 call 0x00071D40
    c.esp = c.esp + 0x8u;  // 00072D07 add esp, 0x08
    return Ret(c);  // 00072D0A ret
}

// nglScene_SetRenderTarget (00073A90): (target, b): the current scene's ([0x90259c]) render target (+0x2f8) and its
// +8 word set
void nglScene_SetRenderTarget(X86Context& c) {
    c.eax = R32(0x90259Cu);  // 00073A90 mov eax, [0x0090259C]
    c.ecx = R32(c.esp + 0x4u);  // 00073A95 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x8u);  // 00073A99 mov edx, [esp+0x08]
    W32(c.eax + 0x2F8u, c.ecx);  // 00073A9D mov [eax+0x2F8], ecx
    c.eax = R32(0x90259Cu);  // 00073AA3 mov eax, [0x0090259C]
    W32(c.eax + 0x8u, c.edx);  // 00073AA8 mov [eax+0x08], edx
    return Ret(c);  // 00073AAB ret
}

// nglScene_SetField2FC (00073AB0): (value): the current scene's ([0x90259c]) +0x2fc word set
void nglScene_SetField2FC(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00073AB0 mov eax, [esp+0x04]
    c.ecx = R32(0x90259Cu);  // 00073AB4 mov ecx, [0x0090259C]
    W32(c.ecx + 0x2FCu, c.eax);  // 00073ABA mov [ecx+0x2FC], eax
    return Ret(c);  // 00073AC0 ret
}

// nglRenderSubScene (000744C0): (scene): the scene made current ([0x90259c]), its tree rendered (nglRenderSceneTree
// 0x74330), then its parent (+0x2d0) made current again
void nglRenderSubScene(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000744C0 mov eax, [esp+0x04]
    W32(0x90259Cu, c.eax);  // 000744C4 mov [0x0090259C], eax
    CallAt(c, 0x00074330, 0x000744CE);  // 000744C9 call 0x00074330
    c.ecx = R32(0x90259Cu);  // 000744CE mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x2D0u);  // 000744D4 mov edx, [ecx+0x2D0]
    W32(0x90259Cu, c.edx);  // 000744DA mov [0x0090259C], edx
    return Ret(c);  // 000744E0 ret
}

// nglGetHeapBFree (00077850): (&ptr, &size): the free part of the block at [0x903c38] (end [0x903c3c], used
// [0x903c40]): its start (base plus used) and its size (end minus used) written out
void nglGetHeapBFree(X86Context& c) {
    c.eax = R32(0x903C38u);  // 00077850 mov eax, [0x00903C38]
    c.ecx = R32(0x903C40u);  // 00077855 mov ecx, [0x00903C40]
    c.edx = R32(c.esp + 0x4u);  // 0007785B mov edx, [esp+0x04]
    c.ecx = c.ecx + c.eax;  // 0007785F add ecx, eax
    W32(c.edx, c.ecx);  // 00077861 mov [edx], ecx
    c.ecx = R32(0x903C40u);  // 00077863 mov ecx, [0x00903C40]
    c.eax = R32(0x903C3Cu);  // 00077869 mov eax, [0x00903C3C]
    c.eax = c.eax - c.ecx;  // 0007786E sub eax, ecx
    c.ecx = R32(c.esp + 0x8u);  // 00077870 mov ecx, [esp+0x08]
    W32(c.ecx, c.eax);  // 00077874 mov [ecx], eax
    return Ret(c);  // 00077876 ret
}

// nglGetHeapAFree (00077880): (&ptr, &size): the same for the block at [0x903c20] (end [0x903c24], used [0x903c28])
void nglGetHeapAFree(X86Context& c) {
    c.eax = R32(0x903C20u);  // 00077880 mov eax, [0x00903C20]
    c.ecx = R32(0x903C28u);  // 00077885 mov ecx, [0x00903C28]
    c.edx = R32(c.esp + 0x4u);  // 0007788B mov edx, [esp+0x04]
    c.ecx = c.ecx + c.eax;  // 0007788F add ecx, eax
    W32(c.edx, c.ecx);  // 00077891 mov [edx], ecx
    c.ecx = R32(0x903C28u);  // 00077893 mov ecx, [0x00903C28]
    c.eax = R32(0x903C24u);  // 00077899 mov eax, [0x00903C24]
    c.eax = c.eax - c.ecx;  // 0007789E sub eax, ecx
    c.ecx = R32(c.esp + 0x8u);  // 000778A0 mov ecx, [esp+0x08]
    W32(c.ecx, c.eax);  // 000778A4 mov [ecx], eax
    return Ret(c);  // 000778A6 ret
}

// nglSetPair_8A34D0 (00077AE0): (a, b): the two words at 0x8a34d0 and 0x8a34d4 set
void nglSetPair_8A34D0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00077AE0 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00077AE4 mov ecx, [esp+0x08]
    W32(0x8A34D0u, c.eax);  // 00077AE8 mov [0x008A34D0], eax
    W32(0x8A34D4u, c.ecx);  // 00077AED mov [0x008A34D4], ecx
    return Ret(c);  // 00077AF3 ret
}

// nglFrameBuffer_Alloc (00077B00): (size, align): the frame buffer's used count ([0x90295c]) raised by size; returns
// the old count added to the buffer's base ([0x902970]) rounded up to align (a power of two)
void nglFrameBuffer_Alloc(X86Context& c) {
    c.eax = R32(0x90295Cu);  // 00077B00 mov eax, [0x0090295C]
    c.edx = R32(c.esp + 0x4u);  // 00077B05 mov edx, [esp+0x04]
    c.ecx = c.eax;  // 00077B09 mov ecx, eax
    c.eax = c.eax + c.edx;  // 00077B0B add eax, edx
    W32(0x90295Cu, c.eax);  // 00077B0D mov [0x0090295C], eax
    c.eax = R32(0x902970u);  // 00077B12 mov eax, [0x00902970]
    c.eax = c.eax + c.ecx;  // 00077B17 add eax, ecx
    c.ecx = R32(c.esp + 0x8u);  // 00077B19 mov ecx, [esp+0x08]
    c.eax = c.eax + c.ecx * 1 - 0x1u;  // 00077B1D lea eax, [eax+ecx*1-0x01]
    c.ecx = c.ecx - 1u;  // 00077B21 dec ecx
    c.ecx = ~c.ecx;  // 00077B22 not ecx
    c.eax = c.eax & c.ecx;  // 00077B24 and eax, ecx
    return Ret(c);  // 00077B26 ret
}

// nglSetPaletteList (000792C0): (list): the palette list ([0x903d10]) set
void nglSetPaletteList(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000792C0 mov eax, [esp+0x04]
    W32(0x903D10u, c.eax);  // 000792C4 mov [0x00903D10], eax
    return Ret(c);  // 000792C9 ret
}

// nglGetPaletteList (000792D0): (): the palette list ([0x903d10])
void nglGetPaletteList(X86Context& c) {
    c.eax = R32(0x903D10u);  // 000792D0 mov eax, [0x00903D10]
    return Ret(c);  // 000792D5 ret
}

// nglPaletteList_AddRef (000792E0): (key): the palette with this key found in the list ([0x903d10], vtable +8): its
// use count (+0x124) raised by one and returned in eax; when missing, the list's +0x1c is called with the key
void nglPaletteList_AddRef(X86Context& c) {
    c.ecx = R32(0x903D10u);  // 000792E0 mov ecx, [0x00903D10]
    c.eax = R32(c.ecx);  // 000792E6 mov eax, [ecx]
    Push(c, c.esi);  // 000792E8 push esi
    c.esi = R32(c.esp + 0x8u);  // 000792E9 mov esi, [esp+0x08]
    Push(c, c.esi);  // 000792ED push esi
    CallAt(c, R32(c.eax + 0x8u), 0x000792F1);  // 000792EE call [eax+0x08]
    if (c.eax != 0) {  // 000792F3 jz 0x000792FD
        W32(c.eax + 0x124u, R32(c.eax + 0x124u) + 1u);  // 000792F5 inc [eax+0x124]
        c.esi = Pop(c);  // 000792FB pop esi
        return Ret(c);  // 000792FC ret
    }
    c.ecx = R32(0x903D10u);  // 000792FD mov ecx, [0x00903D10]
    c.edx = R32(c.ecx);  // 00079303 mov edx, [ecx]
    Push(c, c.esi);  // 00079305 push esi
    CallAt(c, R32(c.edx + 0x1Cu), 0x00079309);  // 00079306 call [edx+0x1C]
    c.esi = Pop(c);  // 00079309 pop esi
    return Ret(c);  // 0007930A ret
}

// nglCreatePaletteFromDDS (00079310): (key, data): a palette allocated (0x140 bytes, 0x93950): use count 1 (+0x124),
// loaded flag (+0x120), the texture path (0x9025f8) copied to +0x20, the 32-byte key to +0 and data to +0x128; then
// read from the DDS data (nglParseDDSPalette 0x79020). Returns it, or frees it (0x939b0) and returns 0 when the read
// fails
void nglCreatePaletteFromDDS(X86Context& c) {
    Push(c, c.esi);  // 00079310 push esi
    Push(c, 0x0u);  // 00079311 push 0x00
    Push(c, 0x4u);  // 00079313 push 0x04
    Push(c, 0x140u);  // 00079315 push 0x140
    CallAt(c, 0x00093950, 0x0007931F);  // 0007931A call 0x00093950
    c.esi = c.eax;  // 0007931F mov esi, eax
    c.eax = 0x1u;  // 00079321 mov eax, 0x01
    W32(c.esi + 0x124u, c.eax);  // 00079326 mov [esi+0x124], eax
    W8(c.esi + 0x120u, uint8_t((c.eax & 0xFF)));  // 0007932C mov byte ptr [esi+0x120], al
    c.eax = 0x9025F8u;  // 00079332 mov eax, 0x9025F8
    c.edx = c.esi + 0x20u;  // 00079337 lea edx, [esi+0x20]
    c.esp = c.esp + 0xCu;  // 0007933A add esp, 0x0C
    c.edx = c.edx - c.eax;  // 0007933D sub edx, eax
loc_00079340:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00079340 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 00079342 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 00079345 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00079340;  // 00079348 jnz 0x00079340
    c.eax = R32(c.esp + 0x8u);  // 0007934A mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 0007934E mov ecx, [eax]
    W32(c.esi, c.ecx);  // 00079350 mov [esi], ecx
    c.edx = R32(c.eax + 0x4u);  // 00079352 mov edx, [eax+0x04]
    W32(c.esi + 0x4u, c.edx);  // 00079355 mov [esi+0x04], edx
    c.ecx = R32(c.eax + 0x8u);  // 00079358 mov ecx, [eax+0x08]
    W32(c.esi + 0x8u, c.ecx);  // 0007935B mov [esi+0x08], ecx
    c.edx = R32(c.eax + 0xCu);  // 0007935E mov edx, [eax+0x0C]
    W32(c.esi + 0xCu, c.edx);  // 00079361 mov [esi+0x0C], edx
    c.ecx = R32(c.eax + 0x10u);  // 00079364 mov ecx, [eax+0x10]
    W32(c.esi + 0x10u, c.ecx);  // 00079367 mov [esi+0x10], ecx
    c.edx = R32(c.eax + 0x14u);  // 0007936A mov edx, [eax+0x14]
    W32(c.esi + 0x14u, c.edx);  // 0007936D mov [esi+0x14], edx
    c.ecx = R32(c.eax + 0x18u);  // 00079370 mov ecx, [eax+0x18]
    W32(c.esi + 0x18u, c.ecx);  // 00079373 mov [esi+0x18], ecx
    c.edx = R32(c.eax + 0x1Cu);  // 00079376 mov edx, [eax+0x1C]
    c.ecx = R32(c.esp + 0xCu);  // 00079379 mov ecx, [esp+0x0C]
    Push(c, c.esi);  // 0007937D push esi
    W32(c.esi + 0x1Cu, c.edx);  // 0007937E mov [esi+0x1C], edx
    Push(c, c.eax);  // 00079381 push eax
    W32(c.esi + 0x128u, c.ecx);  // 00079382 mov [esi+0x128], ecx
    CallAt(c, 0x00079020, 0x0007938D);  // 00079388 call 0x00079020
    c.esp = c.esp + 0x8u;  // 0007938D add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00079392 jnz 0x000793A1
        Push(c, c.esi);  // 00079394 push esi
        CallAt(c, 0x000939B0, 0x0007939A);  // 00079395 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0007939A add esp, 0x04
        c.eax = 0u;  // 0007939D xor eax, eax
        c.esi = Pop(c);  // 0007939F pop esi
        return Ret(c);  // 000793A0 ret
    }
    c.eax = c.esi;  // 000793A1 mov eax, esi
    c.esi = Pop(c);  // 000793A3 pop esi
    return Ret(c);  // 000793A4 ret
}

// nglFindOrCreatePalette (000793B0): (key, data): the palette with this key from the list ([0x903d10], vtable +8)
// with its use count (+0x124) raised by one; else one made (nglCreatePaletteFromDDS 0x79310) and added to the list
// (vtable +0xc); returns it or 0
void nglFindOrCreatePalette(X86Context& c) {
    c.ecx = R32(0x903D10u);  // 000793B0 mov ecx, [0x00903D10]
    c.eax = R32(c.ecx);  // 000793B6 mov eax, [ecx]
    Push(c, c.esi);  // 000793B8 push esi
    Push(c, c.edi);  // 000793B9 push edi
    c.edi = R32(c.esp + 0xCu);  // 000793BA mov edi, [esp+0x0C]
    Push(c, c.edi);  // 000793BE push edi
    CallAt(c, R32(c.eax + 0x8u), 0x000793C2);  // 000793BF call [eax+0x08]
    c.esi = c.eax;  // 000793C2 mov esi, eax
    if (c.esi != 0) {  // 000793C6 jz 0x000793D3
        W32(c.esi + 0x124u, R32(c.esi + 0x124u) + 1u);  // 000793C8 inc [esi+0x124]
        c.edi = Pop(c);  // 000793CE pop edi
        c.eax = c.esi;  // 000793CF mov eax, esi
        c.esi = Pop(c);  // 000793D1 pop esi
        return Ret(c);  // 000793D2 ret
    }
    c.ecx = R32(c.esp + 0x10u);  // 000793D3 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 000793D7 push ecx
    Push(c, c.edi);  // 000793D8 push edi
    CallAt(c, 0x00079310, 0x000793DE);  // 000793D9 call 0x00079310
    c.esi = c.eax;  // 000793DE mov esi, eax
    c.esp = c.esp + 0x8u;  // 000793E0 add esp, 0x08
    if (c.esi == 0) {  // 000793E5 jnz 0x000793EA
        c.edi = Pop(c);  // 000793E7 pop edi
        c.esi = Pop(c);  // 000793E8 pop esi
        return Ret(c);  // 000793E9 ret
    }
    c.ecx = R32(0x903D10u);  // 000793EA mov ecx, [0x00903D10]
    c.edx = R32(c.ecx);  // 000793F0 mov edx, [ecx]
    Push(c, c.esi);  // 000793F2 push esi
    CallAt(c, R32(c.edx + 0xCu), 0x000793F6);  // 000793F3 call [edx+0x0C]
    c.edi = Pop(c);  // 000793F6 pop edi
    c.eax = c.esi;  // 000793F7 mov eax, esi
    c.esi = Pop(c);  // 000793F9 pop esi
    return Ret(c);  // 000793FA ret
}

// nglPalette_GetEntryCount (00079400): (palette): the entry count (word +8) of the palette's header (+0x134)
void nglPalette_GetEntryCount(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00079400 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x134u);  // 00079404 mov ecx, [eax+0x134]
    c.eax = uint32_t(R16(c.ecx + 0x8u));  // 0007940A movzx eax, word ptr [ecx+0x08]
    return Ret(c);  // 0007940E ret
}

// nglPalette_GetEntry (00079410): (palette, i): entry i of the palette's entry table (+0x13c)
void nglPalette_GetEntry(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00079410 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x13Cu);  // 00079414 mov ecx, [eax+0x13C]
    c.edx = R32(c.esp + 0x8u);  // 0007941A mov edx, [esp+0x08]
    c.eax = R32(c.ecx + c.edx * 4);  // 0007941E mov eax, [ecx+edx*4]
    return Ret(c);  // 00079421 ret
}

// nglPaletteList_Release (00079430): (palette): the palette released from the list ([0x903d10]): its +0x20 with
// (palette, 0, 0)
void nglPaletteList_Release(X86Context& c) {
    c.ecx = R32(0x903D10u);  // 00079430 mov ecx, [0x00903D10]
    c.edx = R32(c.esp + 0x4u);  // 00079436 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0007943A mov eax, [ecx]
    Push(c, 0x0u);  // 0007943C push 0x00
    Push(c, 0x0u);  // 0007943E push 0x00
    Push(c, c.edx);  // 00079440 push edx
    CallAt(c, R32(c.eax + 0x20u), 0x00079444);  // 00079441 call [eax+0x20]
    return Ret(c);  // 00079444 ret
}

// nglPaletteList_ReleaseKey (00079450): (key): the palette with this key found (vtable +8) and, when there is one,
// released (vtable +0x20 with (palette, 0, 0)); returns 0 when missing
void nglPaletteList_ReleaseKey(X86Context& c) {
    c.ecx = R32(0x903D10u);  // 00079450 mov ecx, [0x00903D10]
    c.edx = R32(c.esp + 0x4u);  // 00079456 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0007945A mov eax, [ecx]
    Push(c, c.edx);  // 0007945C push edx
    CallAt(c, R32(c.eax + 0x8u), 0x00079460);  // 0007945D call [eax+0x08]
    if (c.eax == 0) {  // 00079462 jnz 0x00079465
        return Ret(c);  // 00079464 ret
    }
    c.ecx = R32(0x903D10u);  // 00079465 mov ecx, [0x00903D10]
    c.edx = R32(c.ecx);  // 0007946B mov edx, [ecx]
    Push(c, 0x0u);  // 0007946D push 0x00
    Push(c, 0x0u);  // 0007946F push 0x00
    Push(c, c.eax);  // 00079471 push eax
    CallAt(c, R32(c.edx + 0x20u), 0x00079475);  // 00079472 call [edx+0x20]
    return Ret(c);  // 00079475 ret
}

// nglPaletteList_ReleaseAll (00079480): (): the list's ([0x903d10]) +0x18 called with (0, 0, 1)
void nglPaletteList_ReleaseAll(X86Context& c) {
    c.ecx = R32(0x903D10u);  // 00079480 mov ecx, [0x00903D10]
    c.eax = R32(c.ecx);  // 00079486 mov eax, [ecx]
    Push(c, 0x1u);  // 00079488 push 0x01
    Push(c, 0x0u);  // 0007948A push 0x00
    Push(c, 0x0u);  // 0007948C push 0x00
    CallAt(c, R32(c.eax + 0x18u), 0x00079491);  // 0007948E call [eax+0x18]
    return Ret(c);  // 00079491 ret
}

// nglPalette_Nop (000794B0): (): does nothing
void nglPalette_Nop(X86Context& c) {
    return Ret(c);  // 000794B0 ret
}

// nglDumpQuad (000794C0): (quad): the quad written to the dump file ([0x903d5c]) through nglDumpPrintf: QUAD, its
// texture name (+0x60's +0x58, or [none]), blend (+0x58, +0x5c), map flags (+0x54), z (+0x50), its four vertices (x,
// y, color, u, v from +8, 0x14 bytes apart) and ENDQUAD
void nglDumpQuad(X86Context& c) {
    c.eax = R32(0x903D5Cu);  // 000794C0 mov eax, [0x00903D5C]
    Push(c, c.esi);  // 000794C5 push esi
    Push(c, c.edi);  // 000794C6 push edi
    Push(c, 0x82D288u);  // 000794C7 push 0x82D288
    Push(c, c.eax);  // 000794CC push eax
    CallAt(c, 0x0007B810, 0x000794D2);  // 000794CD call 0x0007B810
    c.ecx = R32(0x903D5Cu);  // 000794D2 mov ecx, [0x00903D5C]
    Push(c, 0x7C079Cu);  // 000794D8 push 0x7C079C
    Push(c, c.ecx);  // 000794DD push ecx
    CallAt(c, 0x0007B810, 0x000794E3);  // 000794DE call 0x0007B810
    c.esi = R32(c.esp + 0x1Cu);  // 000794E3 mov esi, [esp+0x1C]
    c.eax = R32(c.esi + 0x60u);  // 000794E7 mov eax, [esi+0x60]
    c.esp = c.esp + 0x10u;  // 000794EA add esp, 0x10
    if (c.eax != 0) {  // 000794EF jz 0x000794F6
        c.eax = c.eax + 0x58u;  // 000794F1 add eax, 0x58
        goto loc_000794FB;  // 000794F4 jmp 0x000794FB
    }
    c.eax = 0x7C0794u;  // 000794F6 mov eax, 0x7C0794
loc_000794FB:
    c.edx = R32(0x903D5Cu);  // 000794FB mov edx, [0x00903D5C]
    Push(c, c.eax);  // 00079501 push eax
    Push(c, 0x7C0784u);  // 00079502 push 0x7C0784
    Push(c, c.edx);  // 00079507 push edx
    CallAt(c, 0x0007B810, 0x0007950D);  // 00079508 call 0x0007B810
    c.eax = R32(c.esi + 0x5Cu);  // 0007950D mov eax, [esi+0x5C]
    c.ecx = R32(c.esi + 0x58u);  // 00079510 mov ecx, [esi+0x58]
    c.edx = R32(0x903D5Cu);  // 00079513 mov edx, [0x00903D5C]
    Push(c, c.eax);  // 00079519 push eax
    Push(c, c.ecx);  // 0007951A push ecx
    Push(c, 0x7C0774u);  // 0007951B push 0x7C0774
    Push(c, c.edx);  // 00079520 push edx
    CallAt(c, 0x0007B810, 0x00079526);  // 00079521 call 0x0007B810
    c.eax = R32(c.esi + 0x54u);  // 00079526 mov eax, [esi+0x54]
    c.ecx = R32(0x903D5Cu);  // 00079529 mov ecx, [0x00903D5C]
    Push(c, c.eax);  // 0007952F push eax
    Push(c, 0x7C0760u);  // 00079530 push 0x7C0760
    Push(c, c.ecx);  // 00079535 push ecx
    CallAt(c, 0x0007B810, 0x0007953B);  // 00079536 call 0x0007B810
    x87_push(c, double(F(c.esi + 0x50u)));  // 0007953B fld [esi+0x50]
    c.edx = R32(0x903D5Cu);  // 0007953E mov edx, [0x00903D5C]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 00079544 fstp [esp+0x20]
    c.esp = c.esp + 0x20u;  // 00079548 add esp, 0x20
    Push(c, 0x7C0758u);  // 0007954B push 0x7C0758
    Push(c, c.edx);  // 00079550 push edx
    CallAt(c, 0x0007B810, 0x00079556);  // 00079551 call 0x0007B810
    c.esp = c.esp + 0x10u;  // 00079556 add esp, 0x10
    c.esi = c.esi + 0x8u;  // 00079559 add esi, 0x08
    c.edi = 0x4u;  // 0007955C mov edi, 0x04
loc_00079561:
    x87_push(c, double(F(c.esi + 0x4u)));  // 00079561 fld [esi+0x04]
    c.eax = R32(c.esi + 0x8u);  // 00079564 mov eax, [esi+0x08]
    c.ecx = R32(0x903D5Cu);  // 00079567 mov ecx, [0x00903D5C]
    c.esp = c.esp - 0x10u;  // 0007956D sub esp, 0x10
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 00079570 fstp [esp+0x08]
    x87_push(c, double(F(c.esi)));  // 00079574 fld [esi]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 00079576 fstp [esp]
    Push(c, c.eax);  // 00079579 push eax
    x87_push(c, double(F(c.esi + 0xFFFFFFFCu)));  // 0007957A fld [esi-0x04]
    c.esp = c.esp - 0x10u;  // 0007957D sub esp, 0x10
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 00079580 fstp [esp+0x08]
    x87_push(c, double(F(c.esi + 0xFFFFFFF8u)));  // 00079584 fld [esi-0x08]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 00079587 fstp [esp]
    Push(c, 0x7C073Cu);  // 0007958A push 0x7C073C
    Push(c, c.ecx);  // 0007958F push ecx
    CallAt(c, 0x0007B810, 0x00079595);  // 00079590 call 0x0007B810
    c.esp = c.esp + 0x2Cu;  // 00079595 add esp, 0x2C
    c.esi = c.esi + 0x14u;  // 00079598 add esi, 0x14
    c.edi = c.edi - 1u;  // 0007959B dec edi
    if (c.edi != 0) goto loc_00079561;  // 0007959C jnz 0x00079561
    c.edx = R32(0x903D5Cu);  // 0007959E mov edx, [0x00903D5C]
    Push(c, 0x7C0730u);  // 000795A4 push 0x7C0730
    Push(c, c.edx);  // 000795A9 push edx
    CallAt(c, 0x0007B810, 0x000795AF);  // 000795AA call 0x0007B810
    c.esp = c.esp + 0x8u;  // 000795AF add esp, 0x08
    c.edi = Pop(c);  // 000795B2 pop edi
    c.esi = Pop(c);  // 000795B3 pop esi
    return Ret(c);  // 000795B4 ret
}

// nglDumpDirLight (000797D0): (category, &dir, &color): a directional light written to the dump file ([0x903d5c]):
// DIRLIGHT, LIGHTCAT, DIR (three floats), COLOR (four) and ENDLIGHT
void nglDumpDirLight(X86Context& c) {
    c.eax = R32(0x903D5Cu);  // 000797D0 mov eax, [0x00903D5C]
    Push(c, 0x82D288u);  // 000797D5 push 0x82D288
    Push(c, c.eax);  // 000797DA push eax
    CallAt(c, 0x0007B810, 0x000797E0);  // 000797DB call 0x0007B810
    c.ecx = R32(0x903D5Cu);  // 000797E0 mov ecx, [0x00903D5C]
    Push(c, 0x7C0850u);  // 000797E6 push 0x7C0850
    Push(c, c.ecx);  // 000797EB push ecx
    CallAt(c, 0x0007B810, 0x000797F1);  // 000797EC call 0x0007B810
    c.edx = R32(c.esp + 0x14u);  // 000797F1 mov edx, [esp+0x14]
    c.eax = R32(0x903D5Cu);  // 000797F5 mov eax, [0x00903D5C]
    Push(c, c.edx);  // 000797FA push edx
    Push(c, 0x7C083Cu);  // 000797FB push 0x7C083C
    Push(c, c.eax);  // 00079800 push eax
    CallAt(c, 0x0007B810, 0x00079806);  // 00079801 call 0x0007B810
    c.eax = R32(c.esp + 0x24u);  // 00079806 mov eax, [esp+0x24]
    x87_push(c, double(F(c.eax + 0x8u)));  // 0007980A fld [eax+0x08]
    c.ecx = R32(0x903D5Cu);  // 0007980D mov ecx, [0x00903D5C]
    c.esp = c.esp + 0x4u;  // 00079813 add esp, 0x04
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 00079816 fstp [esp+0x10]
    x87_push(c, double(F(c.eax + 0x4u)));  // 0007981A fld [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 0007981D fstp [esp+0x08]
    x87_push(c, double(F(c.eax)));  // 00079821 fld [eax]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 00079823 fstp [esp]
    Push(c, 0x7C082Cu);  // 00079826 push 0x7C082C
    Push(c, c.ecx);  // 0007982B push ecx
    CallAt(c, 0x0007B810, 0x00079831);  // 0007982C call 0x0007B810
    c.eax = R32(c.esp + 0x2Cu);  // 00079831 mov eax, [esp+0x2C]
    x87_push(c, double(F(c.eax + 0xCu)));  // 00079835 fld [eax+0x0C]
    c.edx = R32(0x903D5Cu);  // 00079838 mov edx, [0x00903D5C]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 0007983E fstp [esp+0x18]
    x87_push(c, double(F(c.eax + 0x8u)));  // 00079842 fld [eax+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 00079845 fstp [esp+0x10]
    x87_push(c, double(F(c.eax + 0x4u)));  // 00079849 fld [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 0007984C fstp [esp+0x08]
    x87_push(c, double(F(c.eax)));  // 00079850 fld [eax]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 00079852 fstp [esp]
    Push(c, 0x7C0814u);  // 00079855 push 0x7C0814
    Push(c, c.edx);  // 0007985A push edx
    CallAt(c, 0x0007B810, 0x00079860);  // 0007985B call 0x0007B810
    c.eax = R32(0x903D5Cu);  // 00079860 mov eax, [0x00903D5C]
    Push(c, 0x7C0808u);  // 00079865 push 0x7C0808
    Push(c, c.eax);  // 0007986A push eax
    CallAt(c, 0x0007B810, 0x00079870);  // 0007986B call 0x0007B810
    c.esp = c.esp + 0x30u;  // 00079870 add esp, 0x30
    return Ret(c);  // 00079873 ret
}

// nglDumpPointLight (00079880): (category, &pos, near, far, &color): a point light written to the dump file:
// POINTLIGHT, LIGHTCAT, POS, RANGE, COLOR and ENDLIGHT
void nglDumpPointLight(X86Context& c) {
    c.eax = R32(0x903D5Cu);  // 00079880 mov eax, [0x00903D5C]
    Push(c, 0x82D288u);  // 00079885 push 0x82D288
    Push(c, c.eax);  // 0007988A push eax
    CallAt(c, 0x0007B810, 0x00079890);  // 0007988B call 0x0007B810
    c.ecx = R32(0x903D5Cu);  // 00079890 mov ecx, [0x00903D5C]
    Push(c, 0x7C087Cu);  // 00079896 push 0x7C087C
    Push(c, c.ecx);  // 0007989B push ecx
    CallAt(c, 0x0007B810, 0x000798A1);  // 0007989C call 0x0007B810
    c.edx = R32(c.esp + 0x18u);  // 000798A1 mov edx, [esp+0x18]
    c.eax = R32(0x903D5Cu);  // 000798A5 mov eax, [0x00903D5C]
    Push(c, c.edx);  // 000798AA push edx
    Push(c, 0x7C083Cu);  // 000798AB push 0x7C083C
    Push(c, c.eax);  // 000798B0 push eax
    CallAt(c, 0x0007B810, 0x000798B6);  // 000798B1 call 0x0007B810
    c.eax = R32(c.esp + 0x28u);  // 000798B6 mov eax, [esp+0x28]
    x87_push(c, double(F(c.eax + 0x8u)));  // 000798BA fld [eax+0x08]
    c.ecx = R32(0x903D5Cu);  // 000798BD mov ecx, [0x00903D5C]
    c.esp = c.esp + 0x4u;  // 000798C3 add esp, 0x04
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 000798C6 fstp [esp+0x10]
    x87_push(c, double(F(c.eax + 0x4u)));  // 000798CA fld [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 000798CD fstp [esp+0x08]
    x87_push(c, double(F(c.eax)));  // 000798D1 fld [eax]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 000798D3 fstp [esp]
    Push(c, 0x7C086Cu);  // 000798D6 push 0x7C086C
    Push(c, c.ecx);  // 000798DB push ecx
    CallAt(c, 0x0007B810, 0x000798E1);  // 000798DC call 0x0007B810
    x87_push(c, double(F(c.esp + 0x34u)));  // 000798E1 fld [esp+0x34]
    c.edx = R32(0x903D5Cu);  // 000798E5 mov edx, [0x00903D5C]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 000798EB fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x30u)));  // 000798EF fld [esp+0x30]
    c.esp = c.esp + 0x10u;  // 000798F3 add esp, 0x10
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 000798F6 fstp [esp]
    Push(c, 0x7C085Cu);  // 000798F9 push 0x7C085C
    Push(c, c.edx);  // 000798FE push edx
    CallAt(c, 0x0007B810, 0x00079904);  // 000798FF call 0x0007B810
    c.eax = R32(c.esp + 0x30u);  // 00079904 mov eax, [esp+0x30]
    x87_push(c, double(F(c.eax + 0xCu)));  // 00079908 fld [eax+0x0C]
    c.esp = c.esp - 0x8u;  // 0007990B sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 0007990E fstp [esp+0x18]
    x87_push(c, double(F(c.eax + 0x8u)));  // 00079912 fld [eax+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 00079915 fstp [esp+0x10]
    x87_push(c, double(F(c.eax + 0x4u)));  // 00079919 fld [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 0007991C fstp [esp+0x08]
    x87_push(c, double(F(c.eax)));  // 00079920 fld [eax]
    c.eax = R32(0x903D5Cu);  // 00079922 mov eax, [0x00903D5C]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r17(c, 0); x87_pop(c); }  // 00079927 fstp [esp]
    Push(c, 0x7C0814u);  // 0007992A push 0x7C0814
    Push(c, c.eax);  // 0007992F push eax
    CallAt(c, 0x0007B810, 0x00079935);  // 00079930 call 0x0007B810
    c.ecx = R32(0x903D5Cu);  // 00079935 mov ecx, [0x00903D5C]
    Push(c, 0x7C0808u);  // 0007993B push 0x7C0808
    Push(c, c.ecx);  // 00079940 push ecx
    CallAt(c, 0x0007B810, 0x00079946);  // 00079941 call 0x0007B810
    c.esp = c.esp + 0x30u;  // 00079946 add esp, 0x30
    return Ret(c);  // 00079949 ret
}

// nglSetMorphList (0007A510): (list): the morph mesh list ([0x903d40]) set
void nglSetMorphList(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007A510 mov eax, [esp+0x04]
    W32(0x903D40u, c.eax);  // 0007A514 mov [0x00903D40], eax
    return Ret(c);  // 0007A519 ret
}

// nglGetMorphList (0007A520): (): the morph mesh list ([0x903d40])
void nglGetMorphList(X86Context& c) {
    c.eax = R32(0x903D40u);  // 0007A520 mov eax, [0x00903D40]
    return Ret(c);  // 0007A525 ret
}

// nglLoadMeshFile (0007A530): a tail jump to nglCreateMeshFromFile (0x68190)
void nglLoadMeshFile(X86Context& c) {
    return Jump(c, 0x00068190);  // 0007A530 jmp 0x00068190
}

// nglFindOrLoadMorph (0007A540): (name, arg): the morph with this name from the list ([0x903d40], vtable +8) with its
// use count (+0x120) raised by one; else loaded (nglCreateMeshFromFile 0x68190 with the .xbmorph extension) and added
// (vtable +0xc); returns it or 0
void nglFindOrLoadMorph(X86Context& c) {
    c.ecx = R32(0x903D40u);  // 0007A540 mov ecx, [0x00903D40]
    c.eax = R32(c.ecx);  // 0007A546 mov eax, [ecx]
    Push(c, c.esi);  // 0007A548 push esi
    Push(c, c.edi);  // 0007A549 push edi
    c.edi = R32(c.esp + 0xCu);  // 0007A54A mov edi, [esp+0x0C]
    Push(c, c.edi);  // 0007A54E push edi
    CallAt(c, R32(c.eax + 0x8u), 0x0007A552);  // 0007A54F call [eax+0x08]
    c.esi = c.eax;  // 0007A552 mov esi, eax
    if (c.esi != 0) {  // 0007A556 jz 0x0007A563
        W32(c.esi + 0x120u, R32(c.esi + 0x120u) + 1u);  // 0007A558 inc [esi+0x120]
        c.edi = Pop(c);  // 0007A55E pop edi
        c.eax = c.esi;  // 0007A55F mov eax, esi
        c.esi = Pop(c);  // 0007A561 pop esi
        return Ret(c);  // 0007A562 ret
    }
    c.ecx = R32(c.esp + 0x10u);  // 0007A563 mov ecx, [esp+0x10]
    Push(c, 0x838668u);  // 0007A567 push 0x838668
    Push(c, c.ecx);  // 0007A56C push ecx
    Push(c, c.edi);  // 0007A56D push edi
    CallAt(c, 0x00068190, 0x0007A573);  // 0007A56E call 0x00068190
    c.esi = c.eax;  // 0007A573 mov esi, eax
    c.esp = c.esp + 0xCu;  // 0007A575 add esp, 0x0C
    if (c.esi == 0) {  // 0007A57A jnz 0x0007A57F
        c.edi = Pop(c);  // 0007A57C pop edi
        c.esi = Pop(c);  // 0007A57D pop esi
        return Ret(c);  // 0007A57E ret
    }
    c.ecx = R32(0x903D40u);  // 0007A57F mov ecx, [0x00903D40]
    c.edx = R32(c.ecx);  // 0007A585 mov edx, [ecx]
    Push(c, c.esi);  // 0007A587 push esi
    CallAt(c, R32(c.edx + 0xCu), 0x0007A58B);  // 0007A588 call [edx+0x0C]
    c.edi = Pop(c);  // 0007A58B pop edi
    c.eax = c.esi;  // 0007A58C mov eax, esi
    c.esi = Pop(c);  // 0007A58E pop esi
    return Ret(c);  // 0007A58F ret
}

// nglMorphList_AddRef (0007A6B0): (key): the morph with this key found (vtable +8) and its use count (+0x120) raised
// by one; when missing, the list's +0x1c is called with the key
void nglMorphList_AddRef(X86Context& c) {
    c.ecx = R32(0x903D40u);  // 0007A6B0 mov ecx, [0x00903D40]
    c.eax = R32(c.ecx);  // 0007A6B6 mov eax, [ecx]
    Push(c, c.esi);  // 0007A6B8 push esi
    c.esi = R32(c.esp + 0x8u);  // 0007A6B9 mov esi, [esp+0x08]
    Push(c, c.esi);  // 0007A6BD push esi
    CallAt(c, R32(c.eax + 0x8u), 0x0007A6C1);  // 0007A6BE call [eax+0x08]
    if (c.eax != 0) {  // 0007A6C3 jz 0x0007A6CD
        W32(c.eax + 0x120u, R32(c.eax + 0x120u) + 1u);  // 0007A6C5 inc [eax+0x120]
        c.esi = Pop(c);  // 0007A6CB pop esi
        return Ret(c);  // 0007A6CC ret
    }
    c.ecx = R32(0x903D40u);  // 0007A6CD mov ecx, [0x00903D40]
    c.edx = R32(c.ecx);  // 0007A6D3 mov edx, [ecx]
    Push(c, c.esi);  // 0007A6D5 push esi
    CallAt(c, R32(c.edx + 0x1Cu), 0x0007A6D9);  // 0007A6D6 call [edx+0x1C]
    c.esi = Pop(c);  // 0007A6D9 pop esi
    return Ret(c);  // 0007A6DA ret
}

// nglMesh_IsStale (0007A6E0): (mesh): whether the mesh's frame stamp (+0x144) plus one is below the texture manager's
// frame ([0x9028e0], signed)
void nglMesh_IsStale(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007A6E0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x144u);  // 0007A6E4 mov ecx, [eax+0x144]
    c.edx = R32(0x9028E0u);  // 0007A6EA mov edx, [0x009028E0]
    c.ecx = c.ecx + 1u;  // 0007A6F0 inc ecx
    c.eax = 0u;  // 0007A6F1 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 0007A6F5 setl al
    return Ret(c);  // 0007A6F8 ret
}

// nglMorphList_IsStale (0007A700): (key): 1 when the list ([0x903d40]) has no morph with this key, else whether that
// morph is stale (as nglMesh_IsStale)
void nglMorphList_IsStale(X86Context& c) {
    c.ecx = R32(0x903D40u);  // 0007A700 mov ecx, [0x00903D40]
    c.edx = R32(c.esp + 0x4u);  // 0007A706 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0007A70A mov eax, [ecx]
    Push(c, c.edx);  // 0007A70C push edx
    CallAt(c, R32(c.eax + 0x8u), 0x0007A710);  // 0007A70D call [eax+0x08]
    if (c.eax == 0) {  // 0007A712 jnz 0x0007A717
        SetLow8(c.eax, 0x1u);  // 0007A714 mov al, 0x01
        return Ret(c);  // 0007A716 ret
    }
    c.eax = R32(c.eax + 0x144u);  // 0007A717 mov eax, [eax+0x144]
    c.edx = R32(0x9028E0u);  // 0007A71D mov edx, [0x009028E0]
    c.eax = c.eax + 1u;  // 0007A723 inc eax
    c.ecx = 0u;  // 0007A724 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 0007A728 setl cl
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0007A72B mov al, cl
    return Ret(c);  // 0007A72D ret
}

// nglMorphList_Release (0007A730): (morph): the morph released from the list ([0x903d40]): vtable +0x20 with (morph,
// 0, 0)
void nglMorphList_Release(X86Context& c) {
    c.ecx = R32(0x903D40u);  // 0007A730 mov ecx, [0x00903D40]
    c.edx = R32(c.esp + 0x4u);  // 0007A736 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0007A73A mov eax, [ecx]
    Push(c, 0x0u);  // 0007A73C push 0x00
    Push(c, 0x0u);  // 0007A73E push 0x00
    Push(c, c.edx);  // 0007A740 push edx
    CallAt(c, R32(c.eax + 0x20u), 0x0007A744);  // 0007A741 call [eax+0x20]
    return Ret(c);  // 0007A744 ret
}

// nglMorphList_ReleaseKey (0007A750): (key): the morph with this key found and, when there is one, released (vtable
// +0x20 with (morph, 0, 0)); returns 0 when missing
void nglMorphList_ReleaseKey(X86Context& c) {
    c.ecx = R32(0x903D40u);  // 0007A750 mov ecx, [0x00903D40]
    c.edx = R32(c.esp + 0x4u);  // 0007A756 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0007A75A mov eax, [ecx]
    Push(c, c.edx);  // 0007A75C push edx
    CallAt(c, R32(c.eax + 0x8u), 0x0007A760);  // 0007A75D call [eax+0x08]
    if (c.eax == 0) {  // 0007A762 jnz 0x0007A765
        return Ret(c);  // 0007A764 ret
    }
    c.ecx = R32(0x903D40u);  // 0007A765 mov ecx, [0x00903D40]
    c.edx = R32(c.ecx);  // 0007A76B mov edx, [ecx]
    Push(c, 0x0u);  // 0007A76D push 0x00
    Push(c, 0x0u);  // 0007A76F push 0x00
    Push(c, c.eax);  // 0007A771 push eax
    CallAt(c, R32(c.edx + 0x20u), 0x0007A775);  // 0007A772 call [edx+0x20]
    return Ret(c);  // 0007A775 ret
}

// nglMorphList_ReleaseAll (0007A780): (): the morph list's ([0x903d40]) +0x18 called with (0, 0, 1)
void nglMorphList_ReleaseAll(X86Context& c) {
    c.ecx = R32(0x903D40u);  // 0007A780 mov ecx, [0x00903D40]
    c.eax = R32(c.ecx);  // 0007A786 mov eax, [ecx]
    Push(c, 0x1u);  // 0007A788 push 0x01
    Push(c, 0x0u);  // 0007A78A push 0x00
    Push(c, 0x0u);  // 0007A78C push 0x00
    CallAt(c, R32(c.eax + 0x18u), 0x0007A791);  // 0007A78E call [eax+0x18]
    return Ret(c);  // 0007A791 ret
}

// nglMeshList_Find (0007A7A0): (key): the mesh with this key in the mesh list ([0x902a88], vtable +8)
void nglMeshList_Find(X86Context& c) {
    c.ecx = R32(0x902A88u);  // 0007A7A0 mov ecx, [0x00902A88]
    c.edx = R32(c.esp + 0x4u);  // 0007A7A6 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0007A7AA mov eax, [ecx]
    Push(c, c.edx);  // 0007A7AC push edx
    CallAt(c, R32(c.eax + 0x8u), 0x0007A7B0);  // 0007A7AD call [eax+0x08]
    return Ret(c);  // 0007A7B0 ret
}

// nglMeshFile_GetFirstMesh (0007A7C0): (file): the file's first mesh (+0x140), 0 for no file
void nglMeshFile_GetFirstMesh(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007A7C0 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0007A7C6 jz 0x0007A7CF
        c.eax = R32(c.eax + 0x140u);  // 0007A7C8 mov eax, [eax+0x140]
        return Ret(c);  // 0007A7CE ret
    }
    c.eax = 0u;  // 0007A7CF xor eax, eax
    return Ret(c);  // 0007A7D1 ret
}

// nglMeshList_GetFirstMeshOf (0007A7E0): (key): the first mesh (+0x140) of the morph with this key in the list
// ([0x903d40]), 0 when missing
void nglMeshList_GetFirstMeshOf(X86Context& c) {
    c.ecx = R32(0x903D40u);  // 0007A7E0 mov ecx, [0x00903D40]
    c.edx = R32(c.esp + 0x4u);  // 0007A7E6 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0007A7EA mov eax, [ecx]
    Push(c, c.edx);  // 0007A7EC push edx
    CallAt(c, R32(c.eax + 0x8u), 0x0007A7F0);  // 0007A7ED call [eax+0x08]
    if (c.eax != 0) {  // 0007A7F2 jz 0x0007A7FB
        c.eax = R32(c.eax + 0x140u);  // 0007A7F4 mov eax, [eax+0x140]
        return Ret(c);  // 0007A7FA ret
    }
    c.eax = 0u;  // 0007A7FB xor eax, eax
    return Ret(c);  // 0007A7FD ret
}

// nglMesh_GetNext (0007A800): (mesh): the mesh's next (+0x10), 0 for no mesh
void nglMesh_GetNext(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007A800 mov eax, [esp+0x04]
    if (c.eax == 0) {  // 0007A806 jnz 0x0007A809
        return Ret(c);  // 0007A808 ret
    }
    c.eax = R32(c.eax + 0x10u);  // 0007A809 mov eax, [eax+0x10]
    return Ret(c);  // 0007A80C ret
}

// nglFindMesh (0007A810): (key, file): the node of the file's mesh list (+0x140, nodes chained by +0x10, the mesh at
// a node's +0) whose mesh's 32-byte key (its first eight words) equals key; else the mesh list's ([0x902a88]) find
// (vtable +8)
void nglFindMesh(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x8u);  // 0007A810 mov eax, [esp+0x08]
    c.eax = R32(c.eax + 0x140u);  // 0007A814 mov eax, [eax+0x140]
    ua = c.eax;
    Push(c, c.ebx);  // 0007A81C push ebx
    Push(c, c.esi);  // 0007A81D push esi
    Push(c, c.edi);  // 0007A81E push edi
    c.edi = R32(c.esp + 0x10u);  // 0007A81F mov edi, [esp+0x10]
    if (ua == 0) goto loc_0007A84B;  // 0007A823 jz 0x0007A84B
loc_0007A825:
    c.esi = R32(c.eax);  // 0007A825 mov esi, [eax]
    c.edx = 0u;  // 0007A827 xor edx, edx
    c.ecx = c.edi;  // 0007A829 mov ecx, edi
    c.esi = c.esi - c.edi;  // 0007A82B sub esi, edi
    c.ecx = c.ecx;  // 0007A82D lea ecx, [ecx]
loc_0007A830:
    c.ebx = R32(c.esi + c.ecx * 1);  // 0007A830 mov ebx, [esi+ecx*1]
    if (c.ebx == R32(c.ecx)) {  // 0007A835 jnz 0x0007A844
        c.edx = c.edx + 1u;  // 0007A837 inc edx
        c.ecx = c.ecx + 0x4u;  // 0007A838 add ecx, 0x04
        if (int32_t(c.edx) < int32_t(0x8u)) goto loc_0007A830;  // 0007A83E jl 0x0007A830
        c.edi = Pop(c);  // 0007A840 pop edi
        c.esi = Pop(c);  // 0007A841 pop esi
        c.ebx = Pop(c);  // 0007A842 pop ebx
        return Ret(c);  // 0007A843 ret
    }
    c.eax = R32(c.eax + 0x10u);  // 0007A844 mov eax, [eax+0x10]
    if (c.eax != 0) goto loc_0007A825;  // 0007A849 jnz 0x0007A825
loc_0007A84B:
    c.ecx = R32(0x902A88u);  // 0007A84B mov ecx, [0x00902A88]
    c.edx = R32(c.ecx);  // 0007A851 mov edx, [ecx]
    Push(c, c.edi);  // 0007A853 push edi
    CallAt(c, R32(c.edx + 0x8u), 0x0007A857);  // 0007A854 call [edx+0x08]
    c.edi = Pop(c);  // 0007A857 pop edi
    c.esi = Pop(c);  // 0007A858 pop esi
    c.ebx = Pop(c);  // 0007A859 pop ebx
    return Ret(c);  // 0007A85A ret
}

// nglMeshInstance_CallHandler (0007A970): (inst, i, a, b), this in ecx: when the instance has a handler (+0x5c), its
// +0x10 is called with (entry i of this's +4's table (+8, 0x88 bytes each), b, a) (ret 0x10)
void nglMeshInstance_CallHandler(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007A970 mov eax, [esp+0x04]
    c.edx = R32(c.eax + 0x5Cu);  // 0007A974 mov edx, [eax+0x5C]
    if (c.edx != 0) {  // 0007A979 jz 0x0007A9A5
        c.ecx = R32(c.ecx + 0x4u);  // 0007A97B mov ecx, [ecx+0x04]
        Push(c, c.esi);  // 0007A97E push esi
        c.esi = R32(c.esp + 0x10u);  // 0007A97F mov esi, [esp+0x10]
        Push(c, c.edi);  // 0007A983 push edi
        c.edi = R32(c.ecx + 0x8u);  // 0007A984 mov edi, [ecx+0x08]
        Push(c, c.esi);  // 0007A987 push esi
        c.esi = R32(c.esp + 0x1Cu);  // 0007A988 mov esi, [esp+0x1C]
        Push(c, c.esi);  // 0007A98C push esi
        c.esi = R32(c.esp + 0x18u);  // 0007A98D mov esi, [esp+0x18]
        c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x88u));  // 0007A991 imul esi, esi, 0x88
        c.eax = c.edx;  // 0007A997 mov eax, edx
        c.edx = R32(c.eax);  // 0007A999 mov edx, [eax]
        c.esi = c.esi + c.edi;  // 0007A99B add esi, edi
        Push(c, c.esi);  // 0007A99D push esi
        c.ecx = c.eax;  // 0007A99E mov ecx, eax
        CallAt(c, R32(c.edx + 0x10u), 0x0007A9A3);  // 0007A9A0 call [edx+0x10]
        c.edi = Pop(c);  // 0007A9A3 pop edi
        c.esi = Pop(c);  // 0007A9A4 pop esi
    }
    return Ret(c, 0x10);  // 0007A9A5 ret 0x10
}

// nglMeshInstance_CallHandlerNoEntry (0007A9B0): (inst, unused, a, b): when the instance has a handler (+0x5c), its
// +0x10 is called with (0, b, a) (ret 0x10)
void nglMeshInstance_CallHandlerNoEntry(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007A9B0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x5Cu);  // 0007A9B4 mov ecx, [eax+0x5C]
    if (c.ecx != 0) {  // 0007A9B9 jz 0x0007A9CC
        c.edx = R32(c.esp + 0xCu);  // 0007A9BB mov edx, [esp+0x0C]
        c.eax = R32(c.ecx);  // 0007A9BF mov eax, [ecx]
        Push(c, c.edx);  // 0007A9C1 push edx
        c.edx = R32(c.esp + 0x14u);  // 0007A9C2 mov edx, [esp+0x14]
        Push(c, c.edx);  // 0007A9C6 push edx
        Push(c, 0x0u);  // 0007A9C7 push 0x00
        CallAt(c, R32(c.eax + 0x10u), 0x0007A9CC);  // 0007A9C9 call [eax+0x10]
    }
    return Ret(c, 0x10);  // 0007A9CC ret 0x10
}

// nglMeshFile_CloneMeshes (0007AB20): (file, group list): for each group (12 bytes each at the list's +8, count +4)
// each mesh (0x88 bytes each at the group's +8, count +4) with a +4 word is cloned (nglMeshFile_CloneMesh 0x66cf0
// with the file and the mesh's index)
void nglMeshFile_CloneMeshes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0007AB20 push ecx
    Push(c, c.ebp);  // 0007AB21 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0007AB22 mov ebp, [esp+0x10]
    c.eax = R32(c.ebp + 0x4u);  // 0007AB26 mov eax, [ebp+0x04]
    Push(c, c.edi);  // 0007AB29 push edi
    c.edi = 0u;  // 0007AB2A xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x8u, c.edi);  // 0007AB2E mov [esp+0x08], edi
    if (ua <= ub) goto loc_0007AB86;  // 0007AB32 jbe 0x0007AB86
    Push(c, c.ebx);  // 0007AB34 push ebx
    Push(c, c.esi);  // 0007AB35 push esi
loc_0007AB36:
    c.eax = R32(c.ebp + 0x8u);  // 0007AB36 mov eax, [ebp+0x08]
    c.ecx = R32(c.edi + c.eax * 1 + 0x4u);  // 0007AB39 mov ecx, [edi+eax*1+0x04]
    c.esi = 0u;  // 0007AB3D xor esi, esi
    if (int32_t(c.ecx) == 0) goto loc_0007AB71;  // 0007AB41 jbe 0x0007AB71
    c.ebx = 0u;  // 0007AB43 xor ebx, ebx
loc_0007AB45:
    c.eax = R32(c.edi + c.eax * 1 + 0x8u);  // 0007AB45 mov eax, [edi+eax*1+0x08]
    c.ecx = R32(c.eax + c.ebx * 1 + 0x4u);  // 0007AB49 mov ecx, [eax+ebx*1+0x04]
    if (c.ecx != 0) {  // 0007AB4F jz 0x0007AB5F
        c.ecx = R32(c.esp + 0x18u);  // 0007AB51 mov ecx, [esp+0x18]
        Push(c, c.esi);  // 0007AB55 push esi
        Push(c, c.ecx);  // 0007AB56 push ecx
        CallAt(c, 0x00066CF0, 0x0007AB5C);  // 0007AB57 call 0x00066CF0
        c.esp = c.esp + 0x8u;  // 0007AB5C add esp, 0x08
    }
    c.eax = R32(c.ebp + 0x8u);  // 0007AB5F mov eax, [ebp+0x08]
    c.ecx = R32(c.edi + c.eax * 1 + 0x4u);  // 0007AB62 mov ecx, [edi+eax*1+0x04]
    c.esi = c.esi + 1u;  // 0007AB66 inc esi
    c.ebx = c.ebx + 0x88u;  // 0007AB67 add ebx, 0x88
    if (c.esi < c.ecx) goto loc_0007AB45;  // 0007AB6F jb 0x0007AB45
loc_0007AB71:
    c.eax = R32(c.esp + 0x10u);  // 0007AB71 mov eax, [esp+0x10]
    c.ecx = R32(c.ebp + 0x4u);  // 0007AB75 mov ecx, [ebp+0x04]
    c.eax = c.eax + 1u;  // 0007AB78 inc eax
    c.edi = c.edi + 0xCu;  // 0007AB79 add edi, 0x0C
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 0007AB7E mov [esp+0x10], eax
    if (ua < ub) goto loc_0007AB36;  // 0007AB82 jb 0x0007AB36
    c.esi = Pop(c);  // 0007AB84 pop esi
    c.ebx = Pop(c);  // 0007AB85 pop ebx
loc_0007AB86:
    c.edi = Pop(c);  // 0007AB86 pop edi
    c.ebp = Pop(c);  // 0007AB87 pop ebp
    c.ecx = Pop(c);  // 0007AB88 pop ecx
    return Ret(c);  // 0007AB89 ret
}

// SkipList7C1260_DeletingDtor (0007AD60): (flags), this in ecx: the vtable set to 0x7c1260, the object freed
// (0x939b0) when bit 0 of flags is set; returns this (ret 4)
void SkipList7C1260_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 0007AD65 push esi
    c.esi = c.ecx;  // 0007AD66 mov esi, ecx
    W32(c.esi, 0x7C1260u);  // 0007AD68 mov dword ptr [esi], 0x7C1260
    if ((ua & ub) != 0) {  // 0007AD6E jz 0x0007AD79
        Push(c, c.esi);  // 0007AD70 push esi
        CallAt(c, 0x000939B0, 0x0007AD76);  // 0007AD71 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0007AD76 add esp, 0x04
    }
    c.eax = c.esi;  // 0007AD79 mov eax, esi
    c.esi = Pop(c);  // 0007AD7B pop esi
    return Ret(c, 0x4);  // 0007AD7C ret 0x04
}

// SkipList_NewIterator (0007AEC0): this in ecx: an iterator allocated (12 bytes, 0x93950): vtable 0x7c12a8, +4 this's
// +4, +8 the first node's value (+4 of the node at this's +0xc), or 0; returns it, or 0
void SkipList_NewIterator(X86Context& c) {
    Push(c, c.esi);  // 0007AEC0 push esi
    Push(c, 0x0u);  // 0007AEC1 push 0x00
    Push(c, 0x4u);  // 0007AEC3 push 0x04
    Push(c, 0xCu);  // 0007AEC5 push 0x0C
    c.esi = c.ecx;  // 0007AEC7 mov esi, ecx
    CallAt(c, 0x00093950, 0x0007AECE);  // 0007AEC9 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0007AECE add esp, 0x0C
    if (c.eax != 0) {  // 0007AED3 jz 0x0007AEF9
        c.ecx = c.esi + 0x4u;  // 0007AED5 lea ecx, [esi+0x04]
        W32(c.eax, 0x7C12A8u);  // 0007AED8 mov dword ptr [eax], 0x7C12A8
        W32(c.eax + 0x4u, c.ecx);  // 0007AEDE mov [eax+0x04], ecx
        c.ecx = R32(c.ecx + 0x8u);  // 0007AEE1 mov ecx, [ecx+0x08]
        if (c.ecx != 0) {  // 0007AEE6 jz 0x0007AEF0
            c.ecx = R32(c.ecx + 0x4u);  // 0007AEE8 mov ecx, [ecx+0x04]
            W32(c.eax + 0x8u, c.ecx);  // 0007AEEB mov [eax+0x08], ecx
            c.esi = Pop(c);  // 0007AEEE pop esi
            return Ret(c);  // 0007AEEF ret
        }
        W32(c.eax + 0x8u, 0x0u);  // 0007AEF0 mov dword ptr [eax+0x08], 0x00
        c.esi = Pop(c);  // 0007AEF7 pop esi
        return Ret(c);  // 0007AEF8 ret
    }
    c.eax = 0u;  // 0007AEF9 xor eax, eax
    c.esi = Pop(c);  // 0007AEFB pop esi
    return Ret(c);  // 0007AEFC ret
}

// SkipListIterator_DeletingDtor (0007AF00): (flags), this in ecx: the vtable set to 0x7c12bc, the object freed
// (0x939b0) when bit 0 of flags is set; returns this (ret 4)
void SkipListIterator_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 0007AF05 push esi
    c.esi = c.ecx;  // 0007AF06 mov esi, ecx
    W32(c.esi, 0x7C12BCu);  // 0007AF08 mov dword ptr [esi], 0x7C12BC
    if ((ua & ub) != 0) {  // 0007AF0E jz 0x0007AF19
        Push(c, c.esi);  // 0007AF10 push esi
        CallAt(c, 0x000939B0, 0x0007AF16);  // 0007AF11 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0007AF16 add esp, 0x04
    }
    c.eax = c.esi;  // 0007AF19 mov eax, esi
    c.esi = Pop(c);  // 0007AF1B pop esi
    return Ret(c, 0x4);  // 0007AF1C ret 0x04
}

// nglNop_7AF60 (0007AF60): (): does nothing
void nglNop_7AF60(X86Context& c) {
    return Ret(c);  // 0007AF60 ret
}

// PtrArray_Get (0007B1C0): (i), this in ecx: entry i of this's array (+0) (ret 4)
void PtrArray_Get(X86Context& c) {
    c.eax = R32(c.ecx);  // 0007B1C0 mov eax, [ecx]
    c.ecx = R32(c.esp + 0x4u);  // 0007B1C2 mov ecx, [esp+0x04]
    c.eax = R32(c.eax + c.ecx * 4);  // 0007B1C6 mov eax, [eax+ecx*4]
    return Ret(c, 0x4);  // 0007B1C9 ret 0x04
}

// nglObject_GetField3C (0007B200): (obj): the object's +0x3c word
void nglObject_GetField3C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007B200 mov eax, [esp+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 0007B204 mov eax, [eax+0x3C]
    return Ret(c);  // 0007B207 ret
}

// nglObject_SetField3C (0007B210): (obj, value): the object's +0x3c word set
void nglObject_SetField3C(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0007B210 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0007B214 mov ecx, [esp+0x04]
    W32(c.ecx + 0x3Cu, c.eax);  // 0007B218 mov [ecx+0x3C], eax
    return Ret(c);  // 0007B21B ret
}

// nglScene_AddLight (0007B7A0): (a, b, c): a light node (0x18 bytes) taken from the frame's buffer ([0x9025a8],
// aligned 16): vtable 0x7c19ec, a, b, c at +0xc, +0x10, +0x14, +8 the value of 0x46df0; linked at the head of the
// current scene's ([0x90259c]) list (+0x308, next +4), the scene's count (+0x310) raised (ret 0xc)
void nglScene_AddLight(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0007B7A0 push esi
    c.esi = R32(0x9025A8u);  // 0007B7A1 mov esi, [0x009025A8]
    c.esi = c.esi + 0xFu;  // 0007B7A7 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 0007B7AA and esi, 0xFFFFFFF0
    ua = c.esi;
    c.eax = c.esi + 0x18u;  // 0007B7AD lea eax, [esi+0x18]
    W32(0x9025A8u, c.eax);  // 0007B7B0 mov [0x009025A8], eax
    if (ua != 0) {  // 0007B7B5 jz 0x0007B7DE
        c.ecx = R32(c.esp + 0x8u);  // 0007B7B7 mov ecx, [esp+0x08]
        c.edx = R32(c.esp + 0xCu);  // 0007B7BB mov edx, [esp+0x0C]
        c.eax = R32(c.esp + 0x10u);  // 0007B7BF mov eax, [esp+0x10]
        W32(c.esi + 0xCu, c.ecx);  // 0007B7C3 mov [esi+0x0C], ecx
        c.ecx = c.esi;  // 0007B7C6 mov ecx, esi
        W32(c.esi + 0x10u, c.edx);  // 0007B7C8 mov [esi+0x10], edx
        W32(c.esi, 0x7C19ECu);  // 0007B7CB mov dword ptr [esi], 0x7C19EC
        W32(c.esi + 0x14u, c.eax);  // 0007B7D1 mov [esi+0x14], eax
        CallAt(c, 0x00046DF0, 0x0007B7D9);  // 0007B7D4 call 0x00046DF0
        FstpF_a2_r17(c, c.esi + 0x8u);  // 0007B7D9 fstp [esi+0x08]
        goto loc_0007B7E0;  // 0007B7DC jmp 0x0007B7E0
    }
    c.esi = 0u;  // 0007B7DE xor esi, esi
loc_0007B7E0:
    c.ecx = R32(0x90259Cu);  // 0007B7E0 mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x308u);  // 0007B7E6 mov edx, [ecx+0x308]
    W32(c.esi + 0x4u, c.edx);  // 0007B7EC mov [esi+0x04], edx
    c.eax = R32(0x90259Cu);  // 0007B7EF mov eax, [0x0090259C]
    W32(c.eax + 0x308u, c.esi);  // 0007B7F4 mov [eax+0x308], esi
    c.eax = R32(0x90259Cu);  // 0007B7FA mov eax, [0x0090259C]
    W32(c.eax + 0x310u, R32(c.eax + 0x310u) + 1u);  // 0007B7FF inc [eax+0x310]
    c.esi = Pop(c);  // 0007B805 pop esi
    return Ret(c, 0xC);  // 0007B806 ret 0x0C
}

// nglDumpOpenFile (0007B880): (name): the dump file d:\<name> created (CreateFileA, write access, create always);
// returns its handle, 0 when it failed
void nglDumpOpenFile(X86Context& c) {
    c.esp = c.esp - 0x200u;  // 0007B880 sub esp, 0x200
    c.eax = 0u;  // 0007B886 xor eax, eax
    goto loc_0007B890;  // 0007B888 jmp 0x0007B890
loc_0007B890:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x7C1C50u)));  // 0007B890 mov cl, byte ptr [eax+0x7C1C50]
    W8(c.esp + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 0007B896 mov byte ptr [esp+eax*1], cl
    c.eax = c.eax + 1u;  // 0007B899 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0007B890;  // 0007B89C jnz 0x0007B890
    c.eax = R32(c.esp + 0x204u);  // 0007B89E mov eax, [esp+0x204]
    c.edx = c.eax;  // 0007B8A5 mov edx, eax
loc_0007B8A7:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0007B8A7 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0007B8A9 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0007B8A7;  // 0007B8AC jnz 0x0007B8A7
    Push(c, c.esi);  // 0007B8AE push esi
    Push(c, c.edi);  // 0007B8AF push edi
    c.edi = c.esp + 0x8u;  // 0007B8B0 lea edi, [esp+0x08]
    c.eax = c.eax - c.edx;  // 0007B8B4 sub eax, edx
    c.edi = c.edi - 1u;  // 0007B8B6 dec edi
loc_0007B8B7:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 0007B8B7 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 0007B8BA inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_0007B8B7;  // 0007B8BD jnz 0x0007B8B7
    c.ecx = c.eax;  // 0007B8BF mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 0007B8C1 shr ecx, 0x02
    Push(c, 0x0u);  // 0007B8C4 push 0x00
    c.esi = c.edx;  // 0007B8C6 mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 0007B8C8 rep movsd
    Push(c, 0x8000080u);  // 0007B8CA push 0x8000080
    Push(c, 0x2u);  // 0007B8CF push 0x02
    Push(c, 0x0u);  // 0007B8D1 push 0x00
    Push(c, 0x0u);  // 0007B8D3 push 0x00
    c.ecx = c.eax;  // 0007B8D5 mov ecx, eax
    Push(c, 0x40000000u);  // 0007B8D7 push 0x40000000
    c.eax = c.esp + 0x20u;  // 0007B8DC lea eax, [esp+0x20]
    c.ecx = c.ecx & 0x3u;  // 0007B8E0 and ecx, 0x03
    Push(c, c.eax);  // 0007B8E3 push eax
    x86_rep_movs(c, kernel::g_base, 1);  // 0007B8E4 rep movsb
    CallAt(c, 0x001E7D56, 0x0007B8EB);  // 0007B8E6 call 0x001E7D56
    c.ecx = 0u;  // 0007B8EB xor ecx, ecx
    SetLow8(c.ecx, (c.eax == 0xFFFFFFFFu) ? 1u : 0u);  // 0007B8F0 setz cl
    c.edi = Pop(c);  // 0007B8F3 pop edi
    c.esi = Pop(c);  // 0007B8F4 pop esi
    c.ecx = c.ecx - 1u;  // 0007B8F5 dec ecx
    c.eax = c.eax & c.ecx;  // 0007B8F6 and eax, ecx
    c.esp = c.esp + 0x200u;  // 0007B8F8 add esp, 0x200
    return Ret(c);  // 0007B8FE ret
}

// nglDumpCloseFile (0007B900): (handle): the dump file closed (CloseHandle)
void nglDumpCloseFile(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007B900 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0007B904 push eax
    CallAt(c, 0x001E7B0B, 0x0007B90A);  // 0007B905 call 0x001E7B0B
    return Ret(c);  // 0007B90A ret
}

// nglObject7BE7F4_Construct (0007B910): (obj): when obj is not null, its vtable set to 0x7be7f4
void nglObject7BE7F4_Construct(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007B910 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0007B916 jz 0x0007B91E
        W32(c.eax, 0x7BE7F4u);  // 0007B918 mov dword ptr [eax], 0x7BE7F4
    }
    return Ret(c);  // 0007B91E ret
}

// nglObject7C2370_DeletingDtor (0007B950): (flags), this in ecx: the vtable set to 0x7c2370, the object freed
// (0x939b0) when bit 0 of flags is set; returns this (ret 4)
void nglObject7C2370_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 0007B955 push esi
    c.esi = c.ecx;  // 0007B956 mov esi, ecx
    W32(c.esi, 0x7C2370u);  // 0007B958 mov dword ptr [esi], 0x7C2370
    if ((ua & ub) != 0) {  // 0007B95E jz 0x0007B969
        Push(c, c.esi);  // 0007B960 push esi
        CallAt(c, 0x000939B0, 0x0007B966);  // 0007B961 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0007B966 add esp, 0x04
    }
    c.eax = c.esi;  // 0007B969 mov eax, esi
    c.esi = Pop(c);  // 0007B96B pop esi
    return Ret(c, 0x4);  // 0007B96C ret 0x04
}

// nglSetName_903E80 (0007B980): (name): up to 256 characters of name copied (strncpy) to the buffer at 0x903e80, its
// last byte zero
void nglSetName_903E80(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007B980 mov eax, [esp+0x04]
    Push(c, 0x100u);  // 0007B984 push 0x100
    Push(c, c.eax);  // 0007B989 push eax
    Push(c, 0x903E80u);  // 0007B98A push 0x903E80
    CallAt(c, 0x001EED80, 0x0007B994);  // 0007B98F call 0x001EED80
    c.esp = c.esp + 0xCu;  // 0007B994 add esp, 0x0C
    W8(0x903F7Fu, uint8_t(0x0u));  // 0007B997 mov byte ptr [0x00903F7F], 0x00
    return Ret(c);  // 0007B99E ret
}

// nglGetName_903E80 (0007B9A0): (): the buffer at 0x903e80
void nglGetName_903E80(X86Context& c) {
    c.eax = 0x903E80u;  // 0007B9A0 mov eax, 0x903E80
    return Ret(c);  // 0007B9A5 ret
}

// nglSetName_903D80 (0007B9B0): (name): up to 256 characters copied to the buffer at 0x903d80, its last byte zero
void nglSetName_903D80(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007B9B0 mov eax, [esp+0x04]
    Push(c, 0x100u);  // 0007B9B4 push 0x100
    Push(c, c.eax);  // 0007B9B9 push eax
    Push(c, 0x903D80u);  // 0007B9BA push 0x903D80
    CallAt(c, 0x001EED80, 0x0007B9C4);  // 0007B9BF call 0x001EED80
    c.esp = c.esp + 0xCu;  // 0007B9C4 add esp, 0x0C
    W8(0x903E7Fu, uint8_t(0x0u));  // 0007B9C7 mov byte ptr [0x00903E7F], 0x00
    return Ret(c);  // 0007B9CE ret
}

// nglGetName_903D80 (0007B9D0): (): the buffer at 0x903d80
void nglGetName_903D80(X86Context& c) {
    c.eax = 0x903D80u;  // 0007B9D0 mov eax, 0x903D80
    return Ret(c);  // 0007B9D5 ret
}

// nglGetVersion (0007B9E0): (): 0x10100
void nglGetVersion(X86Context& c) {
    c.eax = 0x10100u;  // 0007B9E0 mov eax, 0x10100
    return Ret(c);  // 0007B9E5 ret
}

// nglSetFlag8BB120 (0007B9F0): (): the byte at 0x8bb120 set to 1
void nglSetFlag8BB120(X86Context& c) {
    W8(0x8BB120u, uint8_t(0x1u));  // 0007B9F0 mov byte ptr [0x008BB120], 0x01
    return Ret(c);  // 0007B9F7 ret
}

// nglClearFlag8BB120 (0007BA00): (): the byte at 0x8bb120 set to 0
void nglClearFlag8BB120(X86Context& c) {
    W8(0x8BB120u, uint8_t(0x0u));  // 0007BA00 mov byte ptr [0x008BB120], 0x00
    return Ret(c);  // 0007BA07 ret
}

// nglSetFlag8BB121 (0007BA10): (): the byte at 0x8bb121 set to 1
void nglSetFlag8BB121(X86Context& c) {
    W8(0x8BB121u, uint8_t(0x1u));  // 0007BA10 mov byte ptr [0x008BB121], 0x01
    return Ret(c);  // 0007BA17 ret
}

// nglClearFlag8BB121 (0007BA20): (): the byte at 0x8bb121 set to 0
void nglClearFlag8BB121(X86Context& c) {
    W8(0x8BB121u, uint8_t(0x0u));  // 0007BA20 mov byte ptr [0x008BB121], 0x00
    return Ret(c);  // 0007BA27 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00072AD0) { decomp::nglTexture_Realize(ctx); }
DECOMP_FUNC(00072AF0) { decomp::nglTexture_Unrealize(ctx); }
DECOMP_FUNC(00072B70) { decomp::nglInitFogTextureHeaders(ctx); }
DECOMP_FUNC(00072CC0) { decomp::nglFreeFogTextures(ctx); }
DECOMP_FUNC(00072CF0) { decomp::nglRenderFogToTarget(ctx); }
DECOMP_FUNC(00073A90) { decomp::nglScene_SetRenderTarget(ctx); }
DECOMP_FUNC(00073AB0) { decomp::nglScene_SetField2FC(ctx); }
DECOMP_FUNC(000744C0) { decomp::nglRenderSubScene(ctx); }
DECOMP_FUNC(00077850) { decomp::nglGetHeapBFree(ctx); }
DECOMP_FUNC(00077880) { decomp::nglGetHeapAFree(ctx); }
DECOMP_FUNC(00077AE0) { decomp::nglSetPair_8A34D0(ctx); }
DECOMP_FUNC(00077B00) { decomp::nglFrameBuffer_Alloc(ctx); }
DECOMP_FUNC(000792C0) { decomp::nglSetPaletteList(ctx); }
DECOMP_FUNC(000792D0) { decomp::nglGetPaletteList(ctx); }
DECOMP_FUNC(000792E0) { decomp::nglPaletteList_AddRef(ctx); }
DECOMP_FUNC(00079310) { decomp::nglCreatePaletteFromDDS(ctx); }
DECOMP_FUNC(000793B0) { decomp::nglFindOrCreatePalette(ctx); }
DECOMP_FUNC(00079400) { decomp::nglPalette_GetEntryCount(ctx); }
DECOMP_FUNC(00079410) { decomp::nglPalette_GetEntry(ctx); }
DECOMP_FUNC(00079430) { decomp::nglPaletteList_Release(ctx); }
DECOMP_FUNC(00079450) { decomp::nglPaletteList_ReleaseKey(ctx); }
DECOMP_FUNC(00079480) { decomp::nglPaletteList_ReleaseAll(ctx); }
DECOMP_FUNC(000794B0) { decomp::nglPalette_Nop(ctx); }
DECOMP_FUNC(000794C0) { decomp::nglDumpQuad(ctx); }
DECOMP_FUNC(000797D0) { decomp::nglDumpDirLight(ctx); }
DECOMP_FUNC(00079880) { decomp::nglDumpPointLight(ctx); }
DECOMP_FUNC(0007A510) { decomp::nglSetMorphList(ctx); }
DECOMP_FUNC(0007A520) { decomp::nglGetMorphList(ctx); }
DECOMP_FUNC(0007A530) { decomp::nglLoadMeshFile(ctx); }
DECOMP_FUNC(0007A540) { decomp::nglFindOrLoadMorph(ctx); }
DECOMP_FUNC(0007A6B0) { decomp::nglMorphList_AddRef(ctx); }
DECOMP_FUNC(0007A6E0) { decomp::nglMesh_IsStale(ctx); }
DECOMP_FUNC(0007A700) { decomp::nglMorphList_IsStale(ctx); }
DECOMP_FUNC(0007A730) { decomp::nglMorphList_Release(ctx); }
DECOMP_FUNC(0007A750) { decomp::nglMorphList_ReleaseKey(ctx); }
DECOMP_FUNC(0007A780) { decomp::nglMorphList_ReleaseAll(ctx); }
DECOMP_FUNC(0007A7A0) { decomp::nglMeshList_Find(ctx); }
DECOMP_FUNC(0007A7C0) { decomp::nglMeshFile_GetFirstMesh(ctx); }
DECOMP_FUNC(0007A7E0) { decomp::nglMeshList_GetFirstMeshOf(ctx); }
DECOMP_FUNC(0007A800) { decomp::nglMesh_GetNext(ctx); }
DECOMP_FUNC(0007A810) { decomp::nglFindMesh(ctx); }
DECOMP_FUNC(0007A970) { decomp::nglMeshInstance_CallHandler(ctx); }
DECOMP_FUNC(0007A9B0) { decomp::nglMeshInstance_CallHandlerNoEntry(ctx); }
DECOMP_FUNC(0007AB20) { decomp::nglMeshFile_CloneMeshes(ctx); }
DECOMP_FUNC(0007AD60) { decomp::SkipList7C1260_DeletingDtor(ctx); }
DECOMP_FUNC(0007AEC0) { decomp::SkipList_NewIterator(ctx); }
DECOMP_FUNC(0007AF00) { decomp::SkipListIterator_DeletingDtor(ctx); }
DECOMP_FUNC(0007AF60) { decomp::nglNop_7AF60(ctx); }
DECOMP_FUNC(0007B1C0) { decomp::PtrArray_Get(ctx); }
DECOMP_FUNC(0007B200) { decomp::nglObject_GetField3C(ctx); }
DECOMP_FUNC(0007B210) { decomp::nglObject_SetField3C(ctx); }
DECOMP_FUNC(0007B7A0) { decomp::nglScene_AddLight(ctx); }
DECOMP_FUNC(0007B880) { decomp::nglDumpOpenFile(ctx); }
DECOMP_FUNC(0007B900) { decomp::nglDumpCloseFile(ctx); }
DECOMP_FUNC(0007B910) { decomp::nglObject7BE7F4_Construct(ctx); }
DECOMP_FUNC(0007B950) { decomp::nglObject7C2370_DeletingDtor(ctx); }
DECOMP_FUNC(0007B980) { decomp::nglSetName_903E80(ctx); }
DECOMP_FUNC(0007B9A0) { decomp::nglGetName_903E80(ctx); }
DECOMP_FUNC(0007B9B0) { decomp::nglSetName_903D80(ctx); }
DECOMP_FUNC(0007B9D0) { decomp::nglGetName_903D80(ctx); }
DECOMP_FUNC(0007B9E0) { decomp::nglGetVersion(ctx); }
DECOMP_FUNC(0007B9F0) { decomp::nglSetFlag8BB120(ctx); }
DECOMP_FUNC(0007BA00) { decomp::nglClearFlag8BB120(ctx); }
DECOMP_FUNC(0007BA10) { decomp::nglSetFlag8BB121(ctx); }
DECOMP_FUNC(0007BA20) { decomp::nglClearFlag8BB121(ctx); }
