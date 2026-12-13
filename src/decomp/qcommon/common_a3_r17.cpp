// qcommon / common, agent 3 round 17: small functions (0x2A9340, 0x2A9490, 0x2A94E0, 0x2A9930, 0x2A9950, 0x2A9A30).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// Com_SplitKeyValue (002A9340): (edi the cursor, edx and esi the outs) a key and a value split out of the string
void Com_SplitKeyValue(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi);  // 002A9340 mov eax, [edi]
    if (uint32_t(R8(c.eax)) == 0x5Cu) {  // 002A9345 jnz 0x002A9348
        c.eax = c.eax + 1u;  // 002A9347 inc eax
    }
    W8(c.edx, uint8_t(0x0u));  // 002A9348 mov byte ptr [edx], 0x00
    W8(c.esi, uint8_t(0x0u));  // 002A934B mov byte ptr [esi], 0x00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002A934E mov cl, byte ptr [eax]
    if ((c.ecx & 0xFF) == 0x5Cu) goto loc_002A9365;  // 002A9353 jz 0x002A9365
loc_002A9355:
    if ((c.ecx & 0xFF) == 0) goto loc_002A9382;  // 002A9357 jz 0x002A9382
    W8(c.edx, uint8_t((c.ecx & 0xFF)));  // 002A9359 mov byte ptr [edx], cl
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002A935B mov cl, byte ptr [eax+0x01]
    c.edx = c.edx + 1u;  // 002A935E inc edx
    c.eax = c.eax + 1u;  // 002A935F inc eax
    if ((c.ecx & 0xFF) != 0x5Cu) goto loc_002A9355;  // 002A9363 jnz 0x002A9355
loc_002A9365:
    c.eax = c.eax + 1u;  // 002A9365 inc eax
    W8(c.edx, uint8_t(0x0u));  // 002A9366 mov byte ptr [edx], 0x00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002A9369 mov cl, byte ptr [eax]
    ua = (c.ecx & 0xFF); ub = 0x5Cu;
    c.edx = c.esi;  // 002A936E mov edx, esi
    if (ua == ub) goto loc_002A9382;  // 002A9370 jz 0x002A9382
loc_002A9372:
    if ((c.ecx & 0xFF) == 0) goto loc_002A9382;  // 002A9374 jz 0x002A9382
    W8(c.edx, uint8_t((c.ecx & 0xFF)));  // 002A9376 mov byte ptr [edx], cl
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002A9378 mov cl, byte ptr [eax+0x01]
    c.edx = c.edx + 1u;  // 002A937B inc edx
    c.eax = c.eax + 1u;  // 002A937C inc eax
    if ((c.ecx & 0xFF) != 0x5Cu) goto loc_002A9372;  // 002A9380 jnz 0x002A9372
loc_002A9382:
    W8(c.edx, uint8_t(0x0u));  // 002A9382 mov byte ptr [edx], 0x00
    W32(c.edi, c.eax);  // 002A9385 mov [edi], eax
    return Ret(c);  // 002A9387 ret
}

// Com_StripColorCodes (002A9490): (eax the string) the ^colour codes taken out in place
void Com_StripColorCodes(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 002A9490 mov dl, byte ptr [eax]
    ua = (c.edx & 0xFF);
    Push(c, c.esi);  // 002A9494 push esi
    Push(c, c.edi);  // 002A9495 push edi
    c.esi = c.eax;  // 002A9496 mov esi, eax
    c.edi = c.eax;  // 002A9498 mov edi, eax
    if (ua == 0) goto loc_002A94D3;  // 002A949A jz 0x002A94D3
    c.esp = c.esp;  // 002A949C lea esp, [esp]
loc_002A94A0:
    if (uint32_t(R8(c.esi)) != 0x5Eu) goto loc_002A94BE;  // 002A94A3 jnz 0x002A94BE
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x1u)));  // 002A94A5 mov cl, byte ptr [esi+0x01]
    if ((c.ecx & 0xFF) == 0) goto loc_002A94BE;  // 002A94AA jz 0x002A94BE
    if ((c.ecx & 0xFF) == 0x5Eu) goto loc_002A94BE;  // 002A94AF jz 0x002A94BE
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x30u)) goto loc_002A94BE;  // 002A94B4 jl 0x002A94BE
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x39u)) goto loc_002A94BE;  // 002A94B9 jnle 0x002A94BE
    c.esi = c.esi + 1u;  // 002A94BB inc esi
    goto loc_002A94CB;  // 002A94BC jmp 0x002A94CB
loc_002A94BE:
    if (int8_t((c.edx & 0xFF)) < int8_t(0x20u)) goto loc_002A94CB;  // 002A94C1 jl 0x002A94CB
    if (int8_t((c.edx & 0xFF)) > int8_t(0x7Eu)) goto loc_002A94CB;  // 002A94C6 jnle 0x002A94CB
    W8(c.edi, uint8_t((c.edx & 0xFF)));  // 002A94C8 mov byte ptr [edi], dl
    c.edi = c.edi + 1u;  // 002A94CA inc edi
loc_002A94CB:
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x1u)));  // 002A94CB mov dl, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 002A94CE inc esi
    if ((c.edx & 0xFF) != 0) goto loc_002A94A0;  // 002A94D1 jnz 0x002A94A0
loc_002A94D3:
    W8(c.edi, uint8_t(0x0u));  // 002A94D3 mov byte ptr [edi], 0x00
    c.edi = Pop(c);  // 002A94D6 pop edi
    c.esi = Pop(c);  // 002A94D7 pop esi
    return Ret(c);  // 002A94D8 ret
}

// Com_PrintableLength (002A94E0): (edx the string) its length without the ^colour codes
void Com_PrintableLength(X86Context& c) {
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 002A94E0 mov cl, byte ptr [edx]
    c.eax = 0u;  // 002A94E2 xor eax, eax
    if ((c.ecx & 0xFF) == 0) goto loc_002A950F;  // 002A94E6 jz 0x002A950F
loc_002A94E8:
    if (uint32_t(R8(c.edx)) != 0x5Eu) goto loc_002A9508;  // 002A94EB jnz 0x002A9508
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 002A94ED mov cl, byte ptr [edx+0x01]
    if ((c.ecx & 0xFF) == 0) goto loc_002A9508;  // 002A94F2 jz 0x002A9508
    if ((c.ecx & 0xFF) == 0x5Eu) goto loc_002A9508;  // 002A94F7 jz 0x002A9508
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x30u)) goto loc_002A9508;  // 002A94FC jl 0x002A9508
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x39u)) goto loc_002A9508;  // 002A9501 jnle 0x002A9508
    c.edx = c.edx + 0x2u;  // 002A9503 add edx, 0x02
    goto loc_002A950A;  // 002A9506 jmp 0x002A950A
loc_002A9508:
    c.eax = c.eax + 1u;  // 002A9508 inc eax
    c.edx = c.edx + 1u;  // 002A9509 inc edx
loc_002A950A:
    if (uint32_t(R8(c.edx)) != 0x0u) goto loc_002A94E8;  // 002A950D jnz 0x002A94E8
loc_002A950F:
    return Ret(c);  // 002A950F ret
}

// Com_StrCopyUntil (002A9930): (edx the source, ecx the destination) copied up to the stop character, then ended
void Com_StrCopyUntil(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 002A9930 mov al, byte ptr [edx]
    if ((c.eax & 0xFF) == 0) goto loc_002A9945;  // 002A9934 jz 0x002A9945
loc_002A9936:
    if ((c.eax & 0xFF) == 0x2Eu) goto loc_002A9945;  // 002A9938 jz 0x002A9945
    W8(c.ecx, uint8_t((c.eax & 0xFF)));  // 002A993A mov byte ptr [ecx], al
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 002A993C mov al, byte ptr [edx+0x01]
    c.ecx = c.ecx + 1u;  // 002A993F inc ecx
    c.edx = c.edx + 1u;  // 002A9940 inc edx
    if ((c.eax & 0xFF) != 0) goto loc_002A9936;  // 002A9943 jnz 0x002A9936
loc_002A9945:
    W8(c.ecx, uint8_t(0x0u));  // 002A9945 mov byte ptr [ecx], 0x00
    return Ret(c);  // 002A9948 ret
}

// Com_SkipPath (002A9950): (edx the path) the part after the last slash
void Com_SkipPath(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 002A9950 mov cl, byte ptr [edx]
    ua = (c.ecx & 0xFF);
    c.eax = c.edx;  // 002A9954 mov eax, edx
    if (ua == 0) goto loc_002A9968;  // 002A9956 jz 0x002A9968
loc_002A9958:
    if ((c.ecx & 0xFF) == 0x2Fu) {  // 002A995B jnz 0x002A9960
        c.eax = c.edx + 0x1u;  // 002A995D lea eax, [edx+0x01]
    }
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 002A9960 mov cl, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 002A9963 inc edx
    if ((c.ecx & 0xFF) != 0) goto loc_002A9958;  // 002A9966 jnz 0x002A9958
loc_002A9968:
    return Ret(c);  // 002A9968 ret
}

// Com_SkipToLineEnd (002A9A30): (edx the cursor) moved past the line (the parse line count at 0x8D4CA0 +0x80 raised at
// a newline)
void Com_SkipToLineEnd(X86Context& c) {
    c.ecx = R32(c.edx);  // 002A9A30 mov ecx, [edx]
    if (c.ecx == 0) goto loc_002A9A5D;  // 002A9A34 jz 0x002A9A5D
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx)))));  // 002A9A36 movsx eax, byte ptr [ecx]
    if (c.eax == 0) goto loc_002A9A5B;  // 002A9A3B jz 0x002A9A5B
    c.ecx = c.ecx;  // 002A9A3D lea ecx, [ecx]
loc_002A9A40:
    c.ecx = c.ecx + 1u;  // 002A9A40 inc ecx
    if (c.eax != 0xAu) {  // 002A9A44 jz 0x002A9A50
        c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx)))));  // 002A9A46 movsx eax, byte ptr [ecx]
        if (c.eax != 0) goto loc_002A9A40;  // 002A9A4B jnz 0x002A9A40
        W32(c.edx, c.ecx);  // 002A9A4D mov [edx], ecx
        return Ret(c);  // 002A9A4F ret
    }
    c.eax = R32(0x8D4CA0u);  // 002A9A50 mov eax, [0x008D4CA0]
    W32(c.eax + 0x80u, R32(c.eax + 0x80u) + 1u);  // 002A9A55 inc [eax+0x80]
loc_002A9A5B:
    W32(c.edx, c.ecx);  // 002A9A5B mov [edx], ecx
loc_002A9A5D:
    return Ret(c);  // 002A9A5D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002A9340) { decomp::Com_SplitKeyValue(ctx); }
DECOMP_FUNC(002A9490) { decomp::Com_StripColorCodes(ctx); }
DECOMP_FUNC(002A94E0) { decomp::Com_PrintableLength(ctx); }
DECOMP_FUNC(002A9930) { decomp::Com_StrCopyUntil(ctx); }
DECOMP_FUNC(002A9950) { decomp::Com_SkipPath(ctx); }
DECOMP_FUNC(002A9A30) { decomp::Com_SkipToLineEnd(ctx); }
