// anim/nal_entropy: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// NAL_EntropyMode05_8FAF0 (0008FAF0): NAL_EntropyMode05; as NAL_ENTROPY_RAW(0008FAF0, 2, 6) was
void NAL_EntropyMode05_8FAF0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0008FAF0 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 0008FAF4 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 0008FAF8 push ebx
    Push(c, c.ebp);  // 0008FAF9 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0008FAFA mov ebp, [esp+0x18]
    Push(c, c.esi);  // 0008FAFE push esi
    c.esi = R32(c.eax);  // 0008FAFF mov esi, [eax]
    c.ecx = c.esi;  // 0008FB01 mov ecx, esi
    c.esi = c.esi & 0xFFFFFFFCu;  // 0008FB03 and esi, 0xFFFFFFFC
    c.ebx = R32(c.esi + 0x4u);  // 0008FB06 mov ebx, [esi+0x04]
    Push(c, c.edi);  // 0008FB09 push edi
    c.edi = R32(c.esi);  // 0008FB0A mov edi, [esi]
    c.ecx = c.ecx & 0x3u;  // 0008FB0C and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 0008FB0F lea ecx, [edx+ecx*8]
    c.esi = c.esi + 0x4u;  // 0008FB12 add esi, 0x04
    c.edx = 0x20u;  // 0008FB15 mov edx, 0x20
    c.edi = c.edi >> (c.ecx & 31);  // 0008FB1A shr edi, cl
    c.esi = c.esi + 0x4u;  // 0008FB1C add esi, 0x04
    c.edx = c.edx - c.ecx;  // 0008FB1F sub edx, ecx
    if (c.ebp == 0) goto loc_0008FBC2;  // 0008FB23 jz 0x0008FBC2
    // 0008FB29 lea esp, [esp] (filler)
loc_0008FB30:
    if (c.edx >= 0x2u) {  // 0008FB33 jb 0x0008FB42
        c.eax = c.edi;  // 0008FB35 mov eax, edi
        c.eax = c.eax & 0x3u;  // 0008FB37 and eax, 0x03
        c.edi = c.edi >> 2u;  // 0008FB3A shr edi, 0x02
        c.edx = c.edx - 0x2u;  // 0008FB3D sub edx, 0x02
        goto loc_0008FB61;  // 0008FB40 jmp 0x0008FB61
    }
    c.eax = c.ebx;  // 0008FB42 mov eax, ebx
    c.ecx = c.edx;  // 0008FB44 mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 0008FB46 shl eax, cl
    c.ecx = 0x2u;  // 0008FB48 mov ecx, 0x02
    c.ecx = c.ecx - c.edx;  // 0008FB4D sub ecx, edx
    c.ebx = c.ebx >> (c.ecx & 31);  // 0008FB4F shr ebx, cl
    c.eax = c.eax | c.edi;  // 0008FB51 or eax, edi
    c.eax = c.eax & 0x3u;  // 0008FB53 and eax, 0x03
    c.esi = c.esi + 0x4u;  // 0008FB56 add esi, 0x04
    c.edi = c.ebx;  // 0008FB59 mov edi, ebx
    c.ebx = R32(c.esi - 0x4u);  // 0008FB5B mov ebx, [esi-0x04]
    c.edx = c.edx + 0x1Eu;  // 0008FB5E add edx, 0x1E
loc_0008FB61:
    if (c.eax != 0) goto loc_0008FBA4;  // 0008FB63 jnz 0x0008FBA4
    c.eax = 0x6u;  // 0008FB65 mov eax, 0x06
    if (c.ebp < c.eax) {  // 0008FB6C jnb 0x0008FB74
        ua = c.ebp;
        c.eax = c.ebp;  // 0008FB70 mov eax, ebp
        if (ua == 0) goto loc_0008FB9A;  // 0008FB72 jz 0x0008FB9A
    }
    W32(c.esp + 0x20u, c.eax);  // 0008FB74 mov [esp+0x20], eax
    goto loc_0008FB80;  // 0008FB78 jmp 0x0008FB80
loc_0008FB80:
    c.eax = R32(c.esp + 0x18u);  // 0008FB80 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0008FB84 mov ecx, [esp+0x1C]
    W32(c.eax, 0x0u);  // 0008FB88 mov dword ptr [eax], 0x00
    c.eax = c.eax + c.ecx;  // 0008FB8E add eax, ecx
    W32(c.esp + 0x18u, c.eax);  // 0008FB90 mov [esp+0x18], eax
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) - 1u);  // 0008FB94 dec [esp+0x20]
    if (R32(c.esp + 0x20u) != 0) goto loc_0008FB80;  // 0008FB98 jnz 0x0008FB80
loc_0008FB9A:
    if (c.ebp < 0x6u) goto loc_0008FBE3;  // 0008FB9D jb 0x0008FBE3
    c.ebp = c.ebp - 0x6u;  // 0008FB9F sub ebp, 0x06
    goto loc_0008FBB6;  // 0008FBA2 jmp 0x0008FBB6
loc_0008FBA4:
    c.ecx = c.eax - 0x2u;  // 0008FBA4 lea ecx, [eax-0x02]
    c.eax = R32(c.esp + 0x18u);  // 0008FBA7 mov eax, [esp+0x18]
    W32(c.eax, c.ecx);  // 0008FBAB mov [eax], ecx
    c.eax = c.eax + R32(c.esp + 0x1Cu);  // 0008FBAD add eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 0008FBB1 mov [esp+0x18], eax
    c.ebp = c.ebp - 1u;  // 0008FBB5 dec ebp
loc_0008FBB6:
    if (c.ebp != 0) goto loc_0008FB30;  // 0008FBB8 jnz 0x0008FB30
    c.eax = R32(c.esp + 0x14u);  // 0008FBBE mov eax, [esp+0x14]
loc_0008FBC2:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 0008FBC2 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 0008FBC4 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 0008FBC6 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0008FBC9 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 0008FBCC mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0008FBD1 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 0008FBD3 shr ecx, 0x03
    c.edi = Pop(c);  // 0008FBD6 pop edi
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 0008FBD7 lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 0008FBDB pop esi
    c.ebp = Pop(c);  // 0008FBDC pop ebp
    W32(c.eax, c.edx);  // 0008FBDD mov [eax], edx
    c.eax = 0u;  // 0008FBDF xor eax, eax
    c.ebx = Pop(c);  // 0008FBE1 pop ebx
    return Ret(c);  // 0008FBE2 ret
loc_0008FBE3:
    c.eax = R32(c.esp + 0x14u);  // 0008FBE3 mov eax, [esp+0x14]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 0008FBE7 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 0008FBE9 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 0008FBEB and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0008FBEE mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 0008FBF1 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 0008FBF6 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 0008FBF8 shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 0008FBFB lea edx, [ecx+esi*1-0x08]
    c.edi = Pop(c);  // 0008FBFF pop edi
    W32(c.eax, c.edx);  // 0008FC00 mov [eax], edx
    c.eax = 0x6u;  // 0008FC02 mov eax, 0x06
    c.esi = Pop(c);  // 0008FC07 pop esi
    c.eax = c.eax - c.ebp;  // 0008FC08 sub eax, ebp
    c.ebp = Pop(c);  // 0008FC0A pop ebp
    c.ebx = Pop(c);  // 0008FC0B pop ebx
    return Ret(c);  // 0008FC0C ret
}

// NAL_EntropyMode0C_90300 (00090300): NAL_EntropyMode0C; as NAL_ENTROPY_RAW(00090300, 4, 4) was
void NAL_EntropyMode0C_90300(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 00090300 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 00090304 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 00090308 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00090309 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 0009030D push ebp
    Push(c, c.esi);  // 0009030E push esi
    c.esi = R32(c.eax);  // 0009030F mov esi, [eax]
    c.ecx = c.esi;  // 00090311 mov ecx, esi
    c.esi = c.esi & 0xFFFFFFFCu;  // 00090313 and esi, 0xFFFFFFFC
    c.ebp = R32(c.esi + 0x4u);  // 00090316 mov ebp, [esi+0x04]
    Push(c, c.edi);  // 00090319 push edi
    c.edi = R32(c.esi);  // 0009031A mov edi, [esi]
    c.ecx = c.ecx & 0x3u;  // 0009031C and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 0009031F lea ecx, [edx+ecx*8]
    c.esi = c.esi + 0x4u;  // 00090322 add esi, 0x04
    c.edx = 0x20u;  // 00090325 mov edx, 0x20
    c.edi = c.edi >> (c.ecx & 31);  // 0009032A shr edi, cl
    c.esi = c.esi + 0x4u;  // 0009032C add esi, 0x04
    c.edx = c.edx - c.ecx;  // 0009032F sub edx, ecx
    if (c.ebx == 0) goto loc_000903CE;  // 00090333 jz 0x000903CE
    // 00090339 lea esp, [esp] (filler)
loc_00090340:
    if (c.edx >= 0x4u) {  // 00090343 jb 0x00090352
        c.eax = c.edi;  // 00090345 mov eax, edi
        c.eax = c.eax & 0xFu;  // 00090347 and eax, 0x0F
        c.edi = c.edi >> 4u;  // 0009034A shr edi, 0x04
        c.edx = c.edx - 0x4u;  // 0009034D sub edx, 0x04
        goto loc_00090371;  // 00090350 jmp 0x00090371
    }
    c.eax = c.ebp;  // 00090352 mov eax, ebp
    c.ecx = c.edx;  // 00090354 mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 00090356 shl eax, cl
    c.ecx = 0x4u;  // 00090358 mov ecx, 0x04
    c.ecx = c.ecx - c.edx;  // 0009035D sub ecx, edx
    c.ebp = c.ebp >> (c.ecx & 31);  // 0009035F shr ebp, cl
    c.eax = c.eax | c.edi;  // 00090361 or eax, edi
    c.eax = c.eax & 0xFu;  // 00090363 and eax, 0x0F
    c.esi = c.esi + 0x4u;  // 00090366 add esi, 0x04
    c.edi = c.ebp;  // 00090369 mov edi, ebp
    c.ebp = R32(c.esi - 0x4u);  // 0009036B mov ebp, [esi-0x04]
    c.edx = c.edx + 0x1Cu;  // 0009036E add edx, 0x1C
loc_00090371:
    if (c.eax != 0) {  // 00090373 jz 0x00090389
        c.ecx = c.eax - 0x8u;  // 00090375 lea ecx, [eax-0x08]
        c.eax = R32(c.esp + 0x18u);  // 00090378 mov eax, [esp+0x18]
        W32(c.eax, c.ecx);  // 0009037C mov [eax], ecx
        c.eax = c.eax + R32(c.esp + 0x1Cu);  // 0009037E add eax, [esp+0x1C]
        W32(c.esp + 0x18u, c.eax);  // 00090382 mov [esp+0x18], eax
        c.ebx = c.ebx - 1u;  // 00090386 dec ebx
        goto loc_000903C2;  // 00090387 jmp 0x000903C2
    }
    c.eax = 0x4u;  // 00090389 mov eax, 0x04
    if (c.ebx < c.eax) {  // 00090390 jnb 0x00090398
        ua = c.ebx;
        c.eax = c.ebx;  // 00090394 mov eax, ebx
        if (ua == 0) goto loc_000903BA;  // 00090396 jz 0x000903BA
    }
    W32(c.esp + 0x20u, c.eax);  // 00090398 mov [esp+0x20], eax
    // 0009039C lea esp, [esp] (filler)
loc_000903A0:
    c.eax = R32(c.esp + 0x18u);  // 000903A0 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 000903A4 mov ecx, [esp+0x1C]
    W32(c.eax, 0x0u);  // 000903A8 mov dword ptr [eax], 0x00
    c.eax = c.eax + c.ecx;  // 000903AE add eax, ecx
    W32(c.esp + 0x18u, c.eax);  // 000903B0 mov [esp+0x18], eax
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) - 1u);  // 000903B4 dec [esp+0x20]
    if (R32(c.esp + 0x20u) != 0) goto loc_000903A0;  // 000903B8 jnz 0x000903A0
loc_000903BA:
    if (c.ebx < 0x4u) goto loc_000903EF;  // 000903BD jb 0x000903EF
    c.ebx = c.ebx - 0x4u;  // 000903BF sub ebx, 0x04
loc_000903C2:
    if (c.ebx != 0) goto loc_00090340;  // 000903C4 jnz 0x00090340
    c.eax = R32(c.esp + 0x14u);  // 000903CA mov eax, [esp+0x14]
loc_000903CE:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 000903CE mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 000903D0 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 000903D2 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 000903D5 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 000903D8 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 000903DD sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 000903DF shr ecx, 0x03
    c.edi = Pop(c);  // 000903E2 pop edi
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 000903E3 lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 000903E7 pop esi
    c.ebp = Pop(c);  // 000903E8 pop ebp
    W32(c.eax, c.edx);  // 000903E9 mov [eax], edx
    c.eax = 0u;  // 000903EB xor eax, eax
    c.ebx = Pop(c);  // 000903ED pop ebx
    return Ret(c);  // 000903EE ret
loc_000903EF:
    c.edi = R32(c.esp + 0x14u);  // 000903EF mov edi, [esp+0x14]
    SetLow8(c.eax, (c.edx & 0xFF));  // 000903F3 mov al, dl
    c.ecx = 0x20u;  // 000903F5 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 000903FA sub ecx, edx
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 000903FC neg al
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 000903FE and al, 0x07
    c.ecx = c.ecx >> 3u;  // 00090400 shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00090403 lea edx, [ecx+esi*1-0x08]
    W8(c.edi + 0x4u, uint8_t((c.eax & 0xFF)));  // 00090407 mov byte ptr [edi+0x04], al
    W32(c.edi, c.edx);  // 0009040A mov [edi], edx
    c.edi = Pop(c);  // 0009040C pop edi
    c.esi = Pop(c);  // 0009040D pop esi
    c.eax = 0x4u;  // 0009040E mov eax, 0x04
    c.ebp = Pop(c);  // 00090413 pop ebp
    c.eax = c.eax - c.ebx;  // 00090414 sub eax, ebx
    c.ebx = Pop(c);  // 00090416 pop ebx
    return Ret(c);  // 00090417 ret
}

// NAL_EntropyMode2F_91E30 (00091E30): NAL_EntropyMode2F; as NAL_ENTROPY_RAW(00091E30, 5, 5) was
void NAL_EntropyMode2F_91E30(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 00091E30 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 00091E34 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 00091E38 push ebx
    Push(c, c.ebp);  // 00091E39 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00091E3A mov ebp, [esp+0x18]
    Push(c, c.esi);  // 00091E3E push esi
    c.esi = R32(c.eax);  // 00091E3F mov esi, [eax]
    c.ecx = c.esi;  // 00091E41 mov ecx, esi
    c.esi = c.esi & 0xFFFFFFFCu;  // 00091E43 and esi, 0xFFFFFFFC
    c.ebx = R32(c.esi + 0x4u);  // 00091E46 mov ebx, [esi+0x04]
    Push(c, c.edi);  // 00091E49 push edi
    c.edi = R32(c.esi);  // 00091E4A mov edi, [esi]
    c.ecx = c.ecx & 0x3u;  // 00091E4C and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 00091E4F lea ecx, [edx+ecx*8]
    c.esi = c.esi + 0x4u;  // 00091E52 add esi, 0x04
    c.edx = 0x20u;  // 00091E55 mov edx, 0x20
    c.edi = c.edi >> (c.ecx & 31);  // 00091E5A shr edi, cl
    c.esi = c.esi + 0x4u;  // 00091E5C add esi, 0x04
    c.edx = c.edx - c.ecx;  // 00091E5F sub edx, ecx
    if (c.ebp == 0) goto loc_00091F02;  // 00091E63 jz 0x00091F02
    // 00091E69 lea esp, [esp] (filler)
loc_00091E70:
    if (c.edx >= 0x5u) {  // 00091E73 jb 0x00091E82
        c.eax = c.edi;  // 00091E75 mov eax, edi
        c.eax = c.eax & 0x1Fu;  // 00091E77 and eax, 0x1F
        c.edi = c.edi >> 5u;  // 00091E7A shr edi, 0x05
        c.edx = c.edx - 0x5u;  // 00091E7D sub edx, 0x05
        goto loc_00091EA1;  // 00091E80 jmp 0x00091EA1
    }
    c.eax = c.ebx;  // 00091E82 mov eax, ebx
    c.ecx = c.edx;  // 00091E84 mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 00091E86 shl eax, cl
    c.ecx = 0x5u;  // 00091E88 mov ecx, 0x05
    c.ecx = c.ecx - c.edx;  // 00091E8D sub ecx, edx
    c.ebx = c.ebx >> (c.ecx & 31);  // 00091E8F shr ebx, cl
    c.eax = c.eax | c.edi;  // 00091E91 or eax, edi
    c.eax = c.eax & 0x1Fu;  // 00091E93 and eax, 0x1F
    c.esi = c.esi + 0x4u;  // 00091E96 add esi, 0x04
    c.edi = c.ebx;  // 00091E99 mov edi, ebx
    c.ebx = R32(c.esi - 0x4u);  // 00091E9B mov ebx, [esi-0x04]
    c.edx = c.edx + 0x1Bu;  // 00091E9E add edx, 0x1B
loc_00091EA1:
    if (c.eax != 0) goto loc_00091EE4;  // 00091EA3 jnz 0x00091EE4
    c.eax = 0x5u;  // 00091EA5 mov eax, 0x05
    if (c.ebp < c.eax) {  // 00091EAC jnb 0x00091EB4
        ua = c.ebp;
        c.eax = c.ebp;  // 00091EB0 mov eax, ebp
        if (ua == 0) goto loc_00091EDA;  // 00091EB2 jz 0x00091EDA
    }
    W32(c.esp + 0x20u, c.eax);  // 00091EB4 mov [esp+0x20], eax
    goto loc_00091EC0;  // 00091EB8 jmp 0x00091EC0
loc_00091EC0:
    c.eax = R32(c.esp + 0x18u);  // 00091EC0 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00091EC4 mov ecx, [esp+0x1C]
    W32(c.eax, 0x0u);  // 00091EC8 mov dword ptr [eax], 0x00
    c.eax = c.eax + c.ecx;  // 00091ECE add eax, ecx
    W32(c.esp + 0x18u, c.eax);  // 00091ED0 mov [esp+0x18], eax
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) - 1u);  // 00091ED4 dec [esp+0x20]
    if (R32(c.esp + 0x20u) != 0) goto loc_00091EC0;  // 00091ED8 jnz 0x00091EC0
loc_00091EDA:
    if (c.ebp < 0x5u) goto loc_00091F23;  // 00091EDD jb 0x00091F23
    c.ebp = c.ebp - 0x5u;  // 00091EDF sub ebp, 0x05
    goto loc_00091EF6;  // 00091EE2 jmp 0x00091EF6
loc_00091EE4:
    c.ecx = c.eax - 0x10u;  // 00091EE4 lea ecx, [eax-0x10]
    c.eax = R32(c.esp + 0x18u);  // 00091EE7 mov eax, [esp+0x18]
    W32(c.eax, c.ecx);  // 00091EEB mov [eax], ecx
    c.eax = c.eax + R32(c.esp + 0x1Cu);  // 00091EED add eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 00091EF1 mov [esp+0x18], eax
    c.ebp = c.ebp - 1u;  // 00091EF5 dec ebp
loc_00091EF6:
    if (c.ebp != 0) goto loc_00091E70;  // 00091EF8 jnz 0x00091E70
    c.eax = R32(c.esp + 0x14u);  // 00091EFE mov eax, [esp+0x14]
loc_00091F02:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00091F02 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00091F04 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00091F06 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00091F09 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00091F0C mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00091F11 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00091F13 shr ecx, 0x03
    c.edi = Pop(c);  // 00091F16 pop edi
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00091F17 lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 00091F1B pop esi
    c.ebp = Pop(c);  // 00091F1C pop ebp
    W32(c.eax, c.edx);  // 00091F1D mov [eax], edx
    c.eax = 0u;  // 00091F1F xor eax, eax
    c.ebx = Pop(c);  // 00091F21 pop ebx
    return Ret(c);  // 00091F22 ret
loc_00091F23:
    c.eax = R32(c.esp + 0x14u);  // 00091F23 mov eax, [esp+0x14]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00091F27 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00091F29 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00091F2B and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00091F2E mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00091F31 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00091F36 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00091F38 shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00091F3B lea edx, [ecx+esi*1-0x08]
    c.edi = Pop(c);  // 00091F3F pop edi
    W32(c.eax, c.edx);  // 00091F40 mov [eax], edx
    c.eax = 0x5u;  // 00091F42 mov eax, 0x05
    c.esi = Pop(c);  // 00091F47 pop esi
    c.eax = c.eax - c.ebp;  // 00091F48 sub eax, ebp
    c.ebp = Pop(c);  // 00091F4A pop ebp
    c.ebx = Pop(c);  // 00091F4B pop ebx
    return Ret(c);  // 00091F4C ret
}

// NAL_EntropyMode33_92390 (00092390): NAL_EntropyMode33; as NAL_ENTROPY_RAW(00092390, 6, 6) was
void NAL_EntropyMode33_92390(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 00092390 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 00092394 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 00092398 push ebx
    Push(c, c.ebp);  // 00092399 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0009239A mov ebp, [esp+0x18]
    Push(c, c.esi);  // 0009239E push esi
    c.esi = R32(c.eax);  // 0009239F mov esi, [eax]
    c.ecx = c.esi;  // 000923A1 mov ecx, esi
    c.esi = c.esi & 0xFFFFFFFCu;  // 000923A3 and esi, 0xFFFFFFFC
    c.ebx = R32(c.esi + 0x4u);  // 000923A6 mov ebx, [esi+0x04]
    Push(c, c.edi);  // 000923A9 push edi
    c.edi = R32(c.esi);  // 000923AA mov edi, [esi]
    c.ecx = c.ecx & 0x3u;  // 000923AC and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 000923AF lea ecx, [edx+ecx*8]
    c.esi = c.esi + 0x4u;  // 000923B2 add esi, 0x04
    c.edx = 0x20u;  // 000923B5 mov edx, 0x20
    c.edi = c.edi >> (c.ecx & 31);  // 000923BA shr edi, cl
    c.esi = c.esi + 0x4u;  // 000923BC add esi, 0x04
    c.edx = c.edx - c.ecx;  // 000923BF sub edx, ecx
    if (c.ebp == 0) goto loc_00092462;  // 000923C3 jz 0x00092462
    // 000923C9 lea esp, [esp] (filler)
loc_000923D0:
    if (c.edx >= 0x6u) {  // 000923D3 jb 0x000923E2
        c.eax = c.edi;  // 000923D5 mov eax, edi
        c.eax = c.eax & 0x3Fu;  // 000923D7 and eax, 0x3F
        c.edi = c.edi >> 6u;  // 000923DA shr edi, 0x06
        c.edx = c.edx - 0x6u;  // 000923DD sub edx, 0x06
        goto loc_00092401;  // 000923E0 jmp 0x00092401
    }
    c.eax = c.ebx;  // 000923E2 mov eax, ebx
    c.ecx = c.edx;  // 000923E4 mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 000923E6 shl eax, cl
    c.ecx = 0x6u;  // 000923E8 mov ecx, 0x06
    c.ecx = c.ecx - c.edx;  // 000923ED sub ecx, edx
    c.ebx = c.ebx >> (c.ecx & 31);  // 000923EF shr ebx, cl
    c.eax = c.eax | c.edi;  // 000923F1 or eax, edi
    c.eax = c.eax & 0x3Fu;  // 000923F3 and eax, 0x3F
    c.esi = c.esi + 0x4u;  // 000923F6 add esi, 0x04
    c.edi = c.ebx;  // 000923F9 mov edi, ebx
    c.ebx = R32(c.esi - 0x4u);  // 000923FB mov ebx, [esi-0x04]
    c.edx = c.edx + 0x1Au;  // 000923FE add edx, 0x1A
loc_00092401:
    if (c.eax != 0) goto loc_00092444;  // 00092403 jnz 0x00092444
    c.eax = 0x6u;  // 00092405 mov eax, 0x06
    if (c.ebp < c.eax) {  // 0009240C jnb 0x00092414
        ua = c.ebp;
        c.eax = c.ebp;  // 00092410 mov eax, ebp
        if (ua == 0) goto loc_0009243A;  // 00092412 jz 0x0009243A
    }
    W32(c.esp + 0x20u, c.eax);  // 00092414 mov [esp+0x20], eax
    goto loc_00092420;  // 00092418 jmp 0x00092420
loc_00092420:
    c.eax = R32(c.esp + 0x18u);  // 00092420 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00092424 mov ecx, [esp+0x1C]
    W32(c.eax, 0x0u);  // 00092428 mov dword ptr [eax], 0x00
    c.eax = c.eax + c.ecx;  // 0009242E add eax, ecx
    W32(c.esp + 0x18u, c.eax);  // 00092430 mov [esp+0x18], eax
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) - 1u);  // 00092434 dec [esp+0x20]
    if (R32(c.esp + 0x20u) != 0) goto loc_00092420;  // 00092438 jnz 0x00092420
loc_0009243A:
    if (c.ebp < 0x6u) goto loc_00092483;  // 0009243D jb 0x00092483
    c.ebp = c.ebp - 0x6u;  // 0009243F sub ebp, 0x06
    goto loc_00092456;  // 00092442 jmp 0x00092456
loc_00092444:
    c.ecx = c.eax - 0x20u;  // 00092444 lea ecx, [eax-0x20]
    c.eax = R32(c.esp + 0x18u);  // 00092447 mov eax, [esp+0x18]
    W32(c.eax, c.ecx);  // 0009244B mov [eax], ecx
    c.eax = c.eax + R32(c.esp + 0x1Cu);  // 0009244D add eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 00092451 mov [esp+0x18], eax
    c.ebp = c.ebp - 1u;  // 00092455 dec ebp
loc_00092456:
    if (c.ebp != 0) goto loc_000923D0;  // 00092458 jnz 0x000923D0
    c.eax = R32(c.esp + 0x14u);  // 0009245E mov eax, [esp+0x14]
loc_00092462:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00092462 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00092464 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00092466 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00092469 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 0009246C mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00092471 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00092473 shr ecx, 0x03
    c.edi = Pop(c);  // 00092476 pop edi
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00092477 lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 0009247B pop esi
    c.ebp = Pop(c);  // 0009247C pop ebp
    W32(c.eax, c.edx);  // 0009247D mov [eax], edx
    c.eax = 0u;  // 0009247F xor eax, eax
    c.ebx = Pop(c);  // 00092481 pop ebx
    return Ret(c);  // 00092482 ret
loc_00092483:
    c.eax = R32(c.esp + 0x14u);  // 00092483 mov eax, [esp+0x14]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00092487 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00092489 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 0009248B and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0009248E mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00092491 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00092496 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00092498 shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 0009249B lea edx, [ecx+esi*1-0x08]
    c.edi = Pop(c);  // 0009249F pop edi
    W32(c.eax, c.edx);  // 000924A0 mov [eax], edx
    c.eax = 0x6u;  // 000924A2 mov eax, 0x06
    c.esi = Pop(c);  // 000924A7 pop esi
    c.eax = c.eax - c.ebp;  // 000924A8 sub eax, ebp
    c.ebp = Pop(c);  // 000924AA pop ebp
    c.ebx = Pop(c);  // 000924AB pop ebx
    return Ret(c);  // 000924AC ret
}

// NAL_EntropyMode36_927A0 (000927A0): NAL_EntropyMode36; as NAL_ENTROPY_RAW(000927A0, 7, 7) was
void NAL_EntropyMode36_927A0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 000927A0 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 000927A4 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 000927A8 push ebx
    Push(c, c.ebp);  // 000927A9 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 000927AA mov ebp, [esp+0x18]
    Push(c, c.esi);  // 000927AE push esi
    c.esi = R32(c.eax);  // 000927AF mov esi, [eax]
    c.ecx = c.esi;  // 000927B1 mov ecx, esi
    c.esi = c.esi & 0xFFFFFFFCu;  // 000927B3 and esi, 0xFFFFFFFC
    c.ebx = R32(c.esi + 0x4u);  // 000927B6 mov ebx, [esi+0x04]
    Push(c, c.edi);  // 000927B9 push edi
    c.edi = R32(c.esi);  // 000927BA mov edi, [esi]
    c.ecx = c.ecx & 0x3u;  // 000927BC and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 000927BF lea ecx, [edx+ecx*8]
    c.esi = c.esi + 0x4u;  // 000927C2 add esi, 0x04
    c.edx = 0x20u;  // 000927C5 mov edx, 0x20
    c.edi = c.edi >> (c.ecx & 31);  // 000927CA shr edi, cl
    c.esi = c.esi + 0x4u;  // 000927CC add esi, 0x04
    c.edx = c.edx - c.ecx;  // 000927CF sub edx, ecx
    if (c.ebp == 0) goto loc_00092872;  // 000927D3 jz 0x00092872
    // 000927D9 lea esp, [esp] (filler)
loc_000927E0:
    if (c.edx >= 0x7u) {  // 000927E3 jb 0x000927F2
        c.eax = c.edi;  // 000927E5 mov eax, edi
        c.eax = c.eax & 0x7Fu;  // 000927E7 and eax, 0x7F
        c.edi = c.edi >> 7u;  // 000927EA shr edi, 0x07
        c.edx = c.edx - 0x7u;  // 000927ED sub edx, 0x07
        goto loc_00092811;  // 000927F0 jmp 0x00092811
    }
    c.eax = c.ebx;  // 000927F2 mov eax, ebx
    c.ecx = c.edx;  // 000927F4 mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 000927F6 shl eax, cl
    c.ecx = 0x7u;  // 000927F8 mov ecx, 0x07
    c.ecx = c.ecx - c.edx;  // 000927FD sub ecx, edx
    c.ebx = c.ebx >> (c.ecx & 31);  // 000927FF shr ebx, cl
    c.eax = c.eax | c.edi;  // 00092801 or eax, edi
    c.eax = c.eax & 0x7Fu;  // 00092803 and eax, 0x7F
    c.esi = c.esi + 0x4u;  // 00092806 add esi, 0x04
    c.edi = c.ebx;  // 00092809 mov edi, ebx
    c.ebx = R32(c.esi - 0x4u);  // 0009280B mov ebx, [esi-0x04]
    c.edx = c.edx + 0x19u;  // 0009280E add edx, 0x19
loc_00092811:
    if (c.eax != 0) goto loc_00092854;  // 00092813 jnz 0x00092854
    c.eax = 0x7u;  // 00092815 mov eax, 0x07
    if (c.ebp < c.eax) {  // 0009281C jnb 0x00092824
        ua = c.ebp;
        c.eax = c.ebp;  // 00092820 mov eax, ebp
        if (ua == 0) goto loc_0009284A;  // 00092822 jz 0x0009284A
    }
    W32(c.esp + 0x20u, c.eax);  // 00092824 mov [esp+0x20], eax
    goto loc_00092830;  // 00092828 jmp 0x00092830
loc_00092830:
    c.eax = R32(c.esp + 0x18u);  // 00092830 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00092834 mov ecx, [esp+0x1C]
    W32(c.eax, 0x0u);  // 00092838 mov dword ptr [eax], 0x00
    c.eax = c.eax + c.ecx;  // 0009283E add eax, ecx
    W32(c.esp + 0x18u, c.eax);  // 00092840 mov [esp+0x18], eax
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) - 1u);  // 00092844 dec [esp+0x20]
    if (R32(c.esp + 0x20u) != 0) goto loc_00092830;  // 00092848 jnz 0x00092830
loc_0009284A:
    if (c.ebp < 0x7u) goto loc_00092893;  // 0009284D jb 0x00092893
    c.ebp = c.ebp - 0x7u;  // 0009284F sub ebp, 0x07
    goto loc_00092866;  // 00092852 jmp 0x00092866
loc_00092854:
    c.ecx = c.eax - 0x40u;  // 00092854 lea ecx, [eax-0x40]
    c.eax = R32(c.esp + 0x18u);  // 00092857 mov eax, [esp+0x18]
    W32(c.eax, c.ecx);  // 0009285B mov [eax], ecx
    c.eax = c.eax + R32(c.esp + 0x1Cu);  // 0009285D add eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 00092861 mov [esp+0x18], eax
    c.ebp = c.ebp - 1u;  // 00092865 dec ebp
loc_00092866:
    if (c.ebp != 0) goto loc_000927E0;  // 00092868 jnz 0x000927E0
    c.eax = R32(c.esp + 0x14u);  // 0009286E mov eax, [esp+0x14]
loc_00092872:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00092872 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00092874 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00092876 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00092879 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 0009287C mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00092881 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00092883 shr ecx, 0x03
    c.edi = Pop(c);  // 00092886 pop edi
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00092887 lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 0009288B pop esi
    c.ebp = Pop(c);  // 0009288C pop ebp
    W32(c.eax, c.edx);  // 0009288D mov [eax], edx
    c.eax = 0u;  // 0009288F xor eax, eax
    c.ebx = Pop(c);  // 00092891 pop ebx
    return Ret(c);  // 00092892 ret
loc_00092893:
    c.eax = R32(c.esp + 0x14u);  // 00092893 mov eax, [esp+0x14]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00092897 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00092899 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 0009289B and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0009289E mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 000928A1 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 000928A6 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 000928A8 shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 000928AB lea edx, [ecx+esi*1-0x08]
    c.edi = Pop(c);  // 000928AF pop edi
    W32(c.eax, c.edx);  // 000928B0 mov [eax], edx
    c.eax = 0x7u;  // 000928B2 mov eax, 0x07
    c.esi = Pop(c);  // 000928B7 pop esi
    c.eax = c.eax - c.ebp;  // 000928B8 sub eax, ebp
    c.ebp = Pop(c);  // 000928BA pop ebp
    c.ebx = Pop(c);  // 000928BB pop ebx
    return Ret(c);  // 000928BC ret
}

// NAL_EntropyMode37_928C0 (000928C0): NAL_EntropyMode37; as NAL_ENTROPY_RAW(000928C0, 8, 8) was
void NAL_EntropyMode37_928C0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 000928C0 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 000928C4 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 000928C8 push ebx
    Push(c, c.ebp);  // 000928C9 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 000928CA mov ebp, [esp+0x18]
    Push(c, c.esi);  // 000928CE push esi
    c.esi = R32(c.eax);  // 000928CF mov esi, [eax]
    c.ecx = c.esi;  // 000928D1 mov ecx, esi
    c.esi = c.esi & 0xFFFFFFFCu;  // 000928D3 and esi, 0xFFFFFFFC
    c.ebx = R32(c.esi + 0x4u);  // 000928D6 mov ebx, [esi+0x04]
    Push(c, c.edi);  // 000928D9 push edi
    c.edi = R32(c.esi);  // 000928DA mov edi, [esi]
    c.ecx = c.ecx & 0x3u;  // 000928DC and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 000928DF lea ecx, [edx+ecx*8]
    c.esi = c.esi + 0x4u;  // 000928E2 add esi, 0x04
    c.edx = 0x20u;  // 000928E5 mov edx, 0x20
    c.edi = c.edi >> (c.ecx & 31);  // 000928EA shr edi, cl
    c.esi = c.esi + 0x4u;  // 000928EC add esi, 0x04
    c.edx = c.edx - c.ecx;  // 000928EF sub edx, ecx
    if (c.ebp == 0) goto loc_00092992;  // 000928F3 jz 0x00092992
    // 000928F9 lea esp, [esp] (filler)
loc_00092900:
    if (c.edx >= 0x8u) {  // 00092903 jb 0x00092914
        c.eax = c.edi;  // 00092905 mov eax, edi
        c.eax = c.eax & 0xFFu;  // 00092907 and eax, 0xFF
        c.edi = c.edi >> 8u;  // 0009290C shr edi, 0x08
        c.edx = c.edx - 0x8u;  // 0009290F sub edx, 0x08
        goto loc_00092935;  // 00092912 jmp 0x00092935
    }
    c.eax = c.ebx;  // 00092914 mov eax, ebx
    c.ecx = c.edx;  // 00092916 mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 00092918 shl eax, cl
    c.ecx = 0x8u;  // 0009291A mov ecx, 0x08
    c.ecx = c.ecx - c.edx;  // 0009291F sub ecx, edx
    c.ebx = c.ebx >> (c.ecx & 31);  // 00092921 shr ebx, cl
    c.eax = c.eax | c.edi;  // 00092923 or eax, edi
    c.eax = c.eax & 0xFFu;  // 00092925 and eax, 0xFF
    c.esi = c.esi + 0x4u;  // 0009292A add esi, 0x04
    c.edi = c.ebx;  // 0009292D mov edi, ebx
    c.ebx = R32(c.esi - 0x4u);  // 0009292F mov ebx, [esi-0x04]
    c.edx = c.edx + 0x18u;  // 00092932 add edx, 0x18
loc_00092935:
    if (c.eax != 0) goto loc_00092974;  // 00092937 jnz 0x00092974
    c.eax = 0x8u;  // 00092939 mov eax, 0x08
    if (c.ebp < c.eax) {  // 00092940 jnb 0x00092948
        ua = c.ebp;
        c.eax = c.ebp;  // 00092944 mov eax, ebp
        if (ua == 0) goto loc_0009296A;  // 00092946 jz 0x0009296A
    }
    W32(c.esp + 0x20u, c.eax);  // 00092948 mov [esp+0x20], eax
    // 0009294C lea esp, [esp] (filler)
loc_00092950:
    c.eax = R32(c.esp + 0x18u);  // 00092950 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00092954 mov ecx, [esp+0x1C]
    W32(c.eax, 0x0u);  // 00092958 mov dword ptr [eax], 0x00
    c.eax = c.eax + c.ecx;  // 0009295E add eax, ecx
    W32(c.esp + 0x18u, c.eax);  // 00092960 mov [esp+0x18], eax
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) - 1u);  // 00092964 dec [esp+0x20]
    if (R32(c.esp + 0x20u) != 0) goto loc_00092950;  // 00092968 jnz 0x00092950
loc_0009296A:
    if (c.ebp < 0x8u) goto loc_000929B3;  // 0009296D jb 0x000929B3
    c.ebp = c.ebp - 0x8u;  // 0009296F sub ebp, 0x08
    goto loc_00092986;  // 00092972 jmp 0x00092986
loc_00092974:
    c.ecx = c.eax - 0x80u;  // 00092974 lea ecx, [eax-0x80]
    c.eax = R32(c.esp + 0x18u);  // 00092977 mov eax, [esp+0x18]
    W32(c.eax, c.ecx);  // 0009297B mov [eax], ecx
    c.eax = c.eax + R32(c.esp + 0x1Cu);  // 0009297D add eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 00092981 mov [esp+0x18], eax
    c.ebp = c.ebp - 1u;  // 00092985 dec ebp
loc_00092986:
    if (c.ebp != 0) goto loc_00092900;  // 00092988 jnz 0x00092900
    c.eax = R32(c.esp + 0x14u);  // 0009298E mov eax, [esp+0x14]
loc_00092992:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00092992 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00092994 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00092996 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00092999 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 0009299C mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 000929A1 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 000929A3 shr ecx, 0x03
    c.edi = Pop(c);  // 000929A6 pop edi
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 000929A7 lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 000929AB pop esi
    c.ebp = Pop(c);  // 000929AC pop ebp
    W32(c.eax, c.edx);  // 000929AD mov [eax], edx
    c.eax = 0u;  // 000929AF xor eax, eax
    c.ebx = Pop(c);  // 000929B1 pop ebx
    return Ret(c);  // 000929B2 ret
loc_000929B3:
    c.eax = R32(c.esp + 0x14u);  // 000929B3 mov eax, [esp+0x14]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 000929B7 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 000929B9 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 000929BB and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 000929BE mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 000929C1 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 000929C6 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 000929C8 shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 000929CB lea edx, [ecx+esi*1-0x08]
    c.edi = Pop(c);  // 000929CF pop edi
    W32(c.eax, c.edx);  // 000929D0 mov [eax], edx
    c.eax = 0x8u;  // 000929D2 mov eax, 0x08
    c.esi = Pop(c);  // 000929D7 pop esi
    c.eax = c.eax - c.ebp;  // 000929D8 sub eax, ebp
    c.ebp = Pop(c);  // 000929DA pop ebp
    c.ebx = Pop(c);  // 000929DB pop ebx
    return Ret(c);  // 000929DC ret
}

// NAL_EntropyMode38_929E0 (000929E0): NAL_EntropyMode38; as NAL_ENTROPY_RAW(000929E0, 9, 8) was
void NAL_EntropyMode38_929E0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 000929E0 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 000929E4 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 000929E8 push ebx
    Push(c, c.ebp);  // 000929E9 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 000929EA mov ebp, [esp+0x18]
    Push(c, c.esi);  // 000929EE push esi
    c.esi = R32(c.eax);  // 000929EF mov esi, [eax]
    c.ecx = c.esi;  // 000929F1 mov ecx, esi
    c.esi = c.esi & 0xFFFFFFFCu;  // 000929F3 and esi, 0xFFFFFFFC
    c.ebx = R32(c.esi + 0x4u);  // 000929F6 mov ebx, [esi+0x04]
    Push(c, c.edi);  // 000929F9 push edi
    c.edi = R32(c.esi);  // 000929FA mov edi, [esi]
    c.ecx = c.ecx & 0x3u;  // 000929FC and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 000929FF lea ecx, [edx+ecx*8]
    c.esi = c.esi + 0x4u;  // 00092A02 add esi, 0x04
    c.edx = 0x20u;  // 00092A05 mov edx, 0x20
    c.edi = c.edi >> (c.ecx & 31);  // 00092A0A shr edi, cl
    c.esi = c.esi + 0x4u;  // 00092A0C add esi, 0x04
    c.edx = c.edx - c.ecx;  // 00092A0F sub edx, ecx
    if (c.ebp == 0) goto loc_00092AB5;  // 00092A13 jz 0x00092AB5
    // 00092A19 lea esp, [esp] (filler)
loc_00092A20:
    if (c.edx >= 0x9u) {  // 00092A23 jb 0x00092A34
        c.eax = c.edi;  // 00092A25 mov eax, edi
        c.eax = c.eax & 0x1FFu;  // 00092A27 and eax, 0x1FF
        c.edi = c.edi >> 9u;  // 00092A2C shr edi, 0x09
        c.edx = c.edx - 0x9u;  // 00092A2F sub edx, 0x09
        goto loc_00092A55;  // 00092A32 jmp 0x00092A55
    }
    c.eax = c.ebx;  // 00092A34 mov eax, ebx
    c.ecx = c.edx;  // 00092A36 mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 00092A38 shl eax, cl
    c.ecx = 0x9u;  // 00092A3A mov ecx, 0x09
    c.ecx = c.ecx - c.edx;  // 00092A3F sub ecx, edx
    c.ebx = c.ebx >> (c.ecx & 31);  // 00092A41 shr ebx, cl
    c.eax = c.eax | c.edi;  // 00092A43 or eax, edi
    c.eax = c.eax & 0x1FFu;  // 00092A45 and eax, 0x1FF
    c.esi = c.esi + 0x4u;  // 00092A4A add esi, 0x04
    c.edi = c.ebx;  // 00092A4D mov edi, ebx
    c.ebx = R32(c.esi - 0x4u);  // 00092A4F mov ebx, [esi-0x04]
    c.edx = c.edx + 0x17u;  // 00092A52 add edx, 0x17
loc_00092A55:
    if (c.eax != 0) goto loc_00092A94;  // 00092A57 jnz 0x00092A94
    c.eax = 0x8u;  // 00092A59 mov eax, 0x08
    if (c.ebp < c.eax) {  // 00092A60 jnb 0x00092A68
        ua = c.ebp;
        c.eax = c.ebp;  // 00092A64 mov eax, ebp
        if (ua == 0) goto loc_00092A8A;  // 00092A66 jz 0x00092A8A
    }
    W32(c.esp + 0x20u, c.eax);  // 00092A68 mov [esp+0x20], eax
    // 00092A6C lea esp, [esp] (filler)
loc_00092A70:
    c.eax = R32(c.esp + 0x18u);  // 00092A70 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00092A74 mov ecx, [esp+0x1C]
    W32(c.eax, 0x0u);  // 00092A78 mov dword ptr [eax], 0x00
    c.eax = c.eax + c.ecx;  // 00092A7E add eax, ecx
    W32(c.esp + 0x18u, c.eax);  // 00092A80 mov [esp+0x18], eax
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) - 1u);  // 00092A84 dec [esp+0x20]
    if (R32(c.esp + 0x20u) != 0) goto loc_00092A70;  // 00092A88 jnz 0x00092A70
loc_00092A8A:
    if (c.ebp < 0x8u) goto loc_00092AD6;  // 00092A8D jb 0x00092AD6
    c.ebp = c.ebp - 0x8u;  // 00092A8F sub ebp, 0x08
    goto loc_00092AA9;  // 00092A92 jmp 0x00092AA9
loc_00092A94:
    c.ecx = c.eax - 0x100u;  // 00092A94 lea ecx, [eax-0x100]
    c.eax = R32(c.esp + 0x18u);  // 00092A9A mov eax, [esp+0x18]
    W32(c.eax, c.ecx);  // 00092A9E mov [eax], ecx
    c.eax = c.eax + R32(c.esp + 0x1Cu);  // 00092AA0 add eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 00092AA4 mov [esp+0x18], eax
    c.ebp = c.ebp - 1u;  // 00092AA8 dec ebp
loc_00092AA9:
    if (c.ebp != 0) goto loc_00092A20;  // 00092AAB jnz 0x00092A20
    c.eax = R32(c.esp + 0x14u);  // 00092AB1 mov eax, [esp+0x14]
loc_00092AB5:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00092AB5 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00092AB7 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00092AB9 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00092ABC mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00092ABF mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00092AC4 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00092AC6 shr ecx, 0x03
    c.edi = Pop(c);  // 00092AC9 pop edi
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00092ACA lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 00092ACE pop esi
    c.ebp = Pop(c);  // 00092ACF pop ebp
    W32(c.eax, c.edx);  // 00092AD0 mov [eax], edx
    c.eax = 0u;  // 00092AD2 xor eax, eax
    c.ebx = Pop(c);  // 00092AD4 pop ebx
    return Ret(c);  // 00092AD5 ret
loc_00092AD6:
    c.eax = R32(c.esp + 0x14u);  // 00092AD6 mov eax, [esp+0x14]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00092ADA mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00092ADC neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00092ADE and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00092AE1 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00092AE4 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00092AE9 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00092AEB shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00092AEE lea edx, [ecx+esi*1-0x08]
    c.edi = Pop(c);  // 00092AF2 pop edi
    W32(c.eax, c.edx);  // 00092AF3 mov [eax], edx
    c.eax = 0x8u;  // 00092AF5 mov eax, 0x08
    c.esi = Pop(c);  // 00092AFA pop esi
    c.eax = c.eax - c.ebp;  // 00092AFB sub eax, ebp
    c.ebp = Pop(c);  // 00092AFD pop ebp
    c.ebx = Pop(c);  // 00092AFE pop ebx
    return Ret(c);  // 00092AFF ret
}

// NAL_EntropyMode39_92B00 (00092B00): NAL_EntropyMode39; as NAL_ENTROPY_RAW(00092B00, 10, 8) was
void NAL_EntropyMode39_92B00(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 00092B00 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 00092B04 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 00092B08 push ebx
    Push(c, c.ebp);  // 00092B09 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00092B0A mov ebp, [esp+0x18]
    Push(c, c.esi);  // 00092B0E push esi
    c.esi = R32(c.eax);  // 00092B0F mov esi, [eax]
    c.ecx = c.esi;  // 00092B11 mov ecx, esi
    c.esi = c.esi & 0xFFFFFFFCu;  // 00092B13 and esi, 0xFFFFFFFC
    c.ebx = R32(c.esi + 0x4u);  // 00092B16 mov ebx, [esi+0x04]
    Push(c, c.edi);  // 00092B19 push edi
    c.edi = R32(c.esi);  // 00092B1A mov edi, [esi]
    c.ecx = c.ecx & 0x3u;  // 00092B1C and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 00092B1F lea ecx, [edx+ecx*8]
    c.esi = c.esi + 0x4u;  // 00092B22 add esi, 0x04
    c.edx = 0x20u;  // 00092B25 mov edx, 0x20
    c.edi = c.edi >> (c.ecx & 31);  // 00092B2A shr edi, cl
    c.esi = c.esi + 0x4u;  // 00092B2C add esi, 0x04
    c.edx = c.edx - c.ecx;  // 00092B2F sub edx, ecx
    if (c.ebp == 0) goto loc_00092BD5;  // 00092B33 jz 0x00092BD5
    // 00092B39 lea esp, [esp] (filler)
loc_00092B40:
    if (c.edx >= 0xAu) {  // 00092B43 jb 0x00092B54
        c.eax = c.edi;  // 00092B45 mov eax, edi
        c.eax = c.eax & 0x3FFu;  // 00092B47 and eax, 0x3FF
        c.edi = c.edi >> 10u;  // 00092B4C shr edi, 0x0A
        c.edx = c.edx - 0xAu;  // 00092B4F sub edx, 0x0A
        goto loc_00092B75;  // 00092B52 jmp 0x00092B75
    }
    c.eax = c.ebx;  // 00092B54 mov eax, ebx
    c.ecx = c.edx;  // 00092B56 mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 00092B58 shl eax, cl
    c.ecx = 0xAu;  // 00092B5A mov ecx, 0x0A
    c.ecx = c.ecx - c.edx;  // 00092B5F sub ecx, edx
    c.ebx = c.ebx >> (c.ecx & 31);  // 00092B61 shr ebx, cl
    c.eax = c.eax | c.edi;  // 00092B63 or eax, edi
    c.eax = c.eax & 0x3FFu;  // 00092B65 and eax, 0x3FF
    c.esi = c.esi + 0x4u;  // 00092B6A add esi, 0x04
    c.edi = c.ebx;  // 00092B6D mov edi, ebx
    c.ebx = R32(c.esi - 0x4u);  // 00092B6F mov ebx, [esi-0x04]
    c.edx = c.edx + 0x16u;  // 00092B72 add edx, 0x16
loc_00092B75:
    if (c.eax != 0) goto loc_00092BB4;  // 00092B77 jnz 0x00092BB4
    c.eax = 0x8u;  // 00092B79 mov eax, 0x08
    if (c.ebp < c.eax) {  // 00092B80 jnb 0x00092B88
        ua = c.ebp;
        c.eax = c.ebp;  // 00092B84 mov eax, ebp
        if (ua == 0) goto loc_00092BAA;  // 00092B86 jz 0x00092BAA
    }
    W32(c.esp + 0x20u, c.eax);  // 00092B88 mov [esp+0x20], eax
    // 00092B8C lea esp, [esp] (filler)
loc_00092B90:
    c.eax = R32(c.esp + 0x18u);  // 00092B90 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00092B94 mov ecx, [esp+0x1C]
    W32(c.eax, 0x0u);  // 00092B98 mov dword ptr [eax], 0x00
    c.eax = c.eax + c.ecx;  // 00092B9E add eax, ecx
    W32(c.esp + 0x18u, c.eax);  // 00092BA0 mov [esp+0x18], eax
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) - 1u);  // 00092BA4 dec [esp+0x20]
    if (R32(c.esp + 0x20u) != 0) goto loc_00092B90;  // 00092BA8 jnz 0x00092B90
loc_00092BAA:
    if (c.ebp < 0x8u) goto loc_00092BF6;  // 00092BAD jb 0x00092BF6
    c.ebp = c.ebp - 0x8u;  // 00092BAF sub ebp, 0x08
    goto loc_00092BC9;  // 00092BB2 jmp 0x00092BC9
loc_00092BB4:
    c.ecx = c.eax - 0x200u;  // 00092BB4 lea ecx, [eax-0x200]
    c.eax = R32(c.esp + 0x18u);  // 00092BBA mov eax, [esp+0x18]
    W32(c.eax, c.ecx);  // 00092BBE mov [eax], ecx
    c.eax = c.eax + R32(c.esp + 0x1Cu);  // 00092BC0 add eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 00092BC4 mov [esp+0x18], eax
    c.ebp = c.ebp - 1u;  // 00092BC8 dec ebp
loc_00092BC9:
    if (c.ebp != 0) goto loc_00092B40;  // 00092BCB jnz 0x00092B40
    c.eax = R32(c.esp + 0x14u);  // 00092BD1 mov eax, [esp+0x14]
loc_00092BD5:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00092BD5 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00092BD7 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00092BD9 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00092BDC mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00092BDF mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00092BE4 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00092BE6 shr ecx, 0x03
    c.edi = Pop(c);  // 00092BE9 pop edi
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00092BEA lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 00092BEE pop esi
    c.ebp = Pop(c);  // 00092BEF pop ebp
    W32(c.eax, c.edx);  // 00092BF0 mov [eax], edx
    c.eax = 0u;  // 00092BF2 xor eax, eax
    c.ebx = Pop(c);  // 00092BF4 pop ebx
    return Ret(c);  // 00092BF5 ret
loc_00092BF6:
    c.eax = R32(c.esp + 0x14u);  // 00092BF6 mov eax, [esp+0x14]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00092BFA mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00092BFC neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00092BFE and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00092C01 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00092C04 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00092C09 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00092C0B shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00092C0E lea edx, [ecx+esi*1-0x08]
    c.edi = Pop(c);  // 00092C12 pop edi
    W32(c.eax, c.edx);  // 00092C13 mov [eax], edx
    c.eax = 0x8u;  // 00092C15 mov eax, 0x08
    c.esi = Pop(c);  // 00092C1A pop esi
    c.eax = c.eax - c.ebp;  // 00092C1B sub eax, ebp
    c.ebp = Pop(c);  // 00092C1D pop ebp
    c.ebx = Pop(c);  // 00092C1E pop ebx
    return Ret(c);  // 00092C1F ret
}

// NAL_EntropyMode3A_92C20 (00092C20): NAL_EntropyMode3A; as NAL_ENTROPY_RAW(00092C20, 11, 8) was
void NAL_EntropyMode3A_92C20(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 00092C20 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 00092C24 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 00092C28 push ebx
    Push(c, c.ebp);  // 00092C29 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00092C2A mov ebp, [esp+0x18]
    Push(c, c.esi);  // 00092C2E push esi
    c.esi = R32(c.eax);  // 00092C2F mov esi, [eax]
    c.ecx = c.esi;  // 00092C31 mov ecx, esi
    c.esi = c.esi & 0xFFFFFFFCu;  // 00092C33 and esi, 0xFFFFFFFC
    c.ebx = R32(c.esi + 0x4u);  // 00092C36 mov ebx, [esi+0x04]
    Push(c, c.edi);  // 00092C39 push edi
    c.edi = R32(c.esi);  // 00092C3A mov edi, [esi]
    c.ecx = c.ecx & 0x3u;  // 00092C3C and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 00092C3F lea ecx, [edx+ecx*8]
    c.esi = c.esi + 0x4u;  // 00092C42 add esi, 0x04
    c.edx = 0x20u;  // 00092C45 mov edx, 0x20
    c.edi = c.edi >> (c.ecx & 31);  // 00092C4A shr edi, cl
    c.esi = c.esi + 0x4u;  // 00092C4C add esi, 0x04
    c.edx = c.edx - c.ecx;  // 00092C4F sub edx, ecx
    if (c.ebp == 0) goto loc_00092CF5;  // 00092C53 jz 0x00092CF5
    // 00092C59 lea esp, [esp] (filler)
loc_00092C60:
    if (c.edx >= 0xBu) {  // 00092C63 jb 0x00092C74
        c.eax = c.edi;  // 00092C65 mov eax, edi
        c.eax = c.eax & 0x7FFu;  // 00092C67 and eax, 0x7FF
        c.edi = c.edi >> 11u;  // 00092C6C shr edi, 0x0B
        c.edx = c.edx - 0xBu;  // 00092C6F sub edx, 0x0B
        goto loc_00092C95;  // 00092C72 jmp 0x00092C95
    }
    c.eax = c.ebx;  // 00092C74 mov eax, ebx
    c.ecx = c.edx;  // 00092C76 mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 00092C78 shl eax, cl
    c.ecx = 0xBu;  // 00092C7A mov ecx, 0x0B
    c.ecx = c.ecx - c.edx;  // 00092C7F sub ecx, edx
    c.ebx = c.ebx >> (c.ecx & 31);  // 00092C81 shr ebx, cl
    c.eax = c.eax | c.edi;  // 00092C83 or eax, edi
    c.eax = c.eax & 0x7FFu;  // 00092C85 and eax, 0x7FF
    c.esi = c.esi + 0x4u;  // 00092C8A add esi, 0x04
    c.edi = c.ebx;  // 00092C8D mov edi, ebx
    c.ebx = R32(c.esi - 0x4u);  // 00092C8F mov ebx, [esi-0x04]
    c.edx = c.edx + 0x15u;  // 00092C92 add edx, 0x15
loc_00092C95:
    if (c.eax != 0) goto loc_00092CD4;  // 00092C97 jnz 0x00092CD4
    c.eax = 0x8u;  // 00092C99 mov eax, 0x08
    if (c.ebp < c.eax) {  // 00092CA0 jnb 0x00092CA8
        ua = c.ebp;
        c.eax = c.ebp;  // 00092CA4 mov eax, ebp
        if (ua == 0) goto loc_00092CCA;  // 00092CA6 jz 0x00092CCA
    }
    W32(c.esp + 0x20u, c.eax);  // 00092CA8 mov [esp+0x20], eax
    // 00092CAC lea esp, [esp] (filler)
loc_00092CB0:
    c.eax = R32(c.esp + 0x18u);  // 00092CB0 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00092CB4 mov ecx, [esp+0x1C]
    W32(c.eax, 0x0u);  // 00092CB8 mov dword ptr [eax], 0x00
    c.eax = c.eax + c.ecx;  // 00092CBE add eax, ecx
    W32(c.esp + 0x18u, c.eax);  // 00092CC0 mov [esp+0x18], eax
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) - 1u);  // 00092CC4 dec [esp+0x20]
    if (R32(c.esp + 0x20u) != 0) goto loc_00092CB0;  // 00092CC8 jnz 0x00092CB0
loc_00092CCA:
    if (c.ebp < 0x8u) goto loc_00092D16;  // 00092CCD jb 0x00092D16
    c.ebp = c.ebp - 0x8u;  // 00092CCF sub ebp, 0x08
    goto loc_00092CE9;  // 00092CD2 jmp 0x00092CE9
loc_00092CD4:
    c.ecx = c.eax - 0x400u;  // 00092CD4 lea ecx, [eax-0x400]
    c.eax = R32(c.esp + 0x18u);  // 00092CDA mov eax, [esp+0x18]
    W32(c.eax, c.ecx);  // 00092CDE mov [eax], ecx
    c.eax = c.eax + R32(c.esp + 0x1Cu);  // 00092CE0 add eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 00092CE4 mov [esp+0x18], eax
    c.ebp = c.ebp - 1u;  // 00092CE8 dec ebp
loc_00092CE9:
    if (c.ebp != 0) goto loc_00092C60;  // 00092CEB jnz 0x00092C60
    c.eax = R32(c.esp + 0x14u);  // 00092CF1 mov eax, [esp+0x14]
loc_00092CF5:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00092CF5 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00092CF7 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00092CF9 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00092CFC mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00092CFF mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00092D04 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00092D06 shr ecx, 0x03
    c.edi = Pop(c);  // 00092D09 pop edi
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00092D0A lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 00092D0E pop esi
    c.ebp = Pop(c);  // 00092D0F pop ebp
    W32(c.eax, c.edx);  // 00092D10 mov [eax], edx
    c.eax = 0u;  // 00092D12 xor eax, eax
    c.ebx = Pop(c);  // 00092D14 pop ebx
    return Ret(c);  // 00092D15 ret
loc_00092D16:
    c.eax = R32(c.esp + 0x14u);  // 00092D16 mov eax, [esp+0x14]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00092D1A mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00092D1C neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00092D1E and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00092D21 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00092D24 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00092D29 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00092D2B shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00092D2E lea edx, [ecx+esi*1-0x08]
    c.edi = Pop(c);  // 00092D32 pop edi
    W32(c.eax, c.edx);  // 00092D33 mov [eax], edx
    c.eax = 0x8u;  // 00092D35 mov eax, 0x08
    c.esi = Pop(c);  // 00092D3A pop esi
    c.eax = c.eax - c.ebp;  // 00092D3B sub eax, ebp
    c.ebp = Pop(c);  // 00092D3D pop ebp
    c.ebx = Pop(c);  // 00092D3E pop ebx
    return Ret(c);  // 00092D3F ret
}

// NAL_EntropyMode3B_92D40 (00092D40): NAL_EntropyMode3B; as NAL_ENTROPY_RAW(00092D40, 16, 8) was
void NAL_EntropyMode3B_92D40(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 00092D40 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 00092D44 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 00092D48 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00092D49 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 00092D4D push ebp
    Push(c, c.esi);  // 00092D4E push esi
    c.esi = R32(c.eax);  // 00092D4F mov esi, [eax]
    c.ecx = c.esi;  // 00092D51 mov ecx, esi
    c.esi = c.esi & 0xFFFFFFFCu;  // 00092D53 and esi, 0xFFFFFFFC
    c.ebp = R32(c.esi + 0x4u);  // 00092D56 mov ebp, [esi+0x04]
    Push(c, c.edi);  // 00092D59 push edi
    c.edi = R32(c.esi);  // 00092D5A mov edi, [esi]
    c.ecx = c.ecx & 0x3u;  // 00092D5C and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 00092D5F lea ecx, [edx+ecx*8]
    c.esi = c.esi + 0x4u;  // 00092D62 add esi, 0x04
    c.edx = 0x20u;  // 00092D65 mov edx, 0x20
    c.edi = c.edi >> (c.ecx & 31);  // 00092D6A shr edi, cl
    c.esi = c.esi + 0x4u;  // 00092D6C add esi, 0x04
    c.edx = c.edx - c.ecx;  // 00092D6F sub edx, ecx
    if (c.ebx == 0) goto loc_00092E15;  // 00092D73 jz 0x00092E15
    // 00092D79 lea esp, [esp] (filler)
loc_00092D80:
    if (c.edx >= 0x10u) {  // 00092D83 jb 0x00092D94
        c.eax = c.edi;  // 00092D85 mov eax, edi
        c.eax = c.eax & 0xFFFFu;  // 00092D87 and eax, 0xFFFF
        c.edi = c.edi >> 16u;  // 00092D8C shr edi, 0x10
        c.edx = c.edx - 0x10u;  // 00092D8F sub edx, 0x10
        goto loc_00092DB5;  // 00092D92 jmp 0x00092DB5
    }
    c.eax = c.ebp;  // 00092D94 mov eax, ebp
    c.ecx = c.edx;  // 00092D96 mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 00092D98 shl eax, cl
    c.ecx = 0x10u;  // 00092D9A mov ecx, 0x10
    c.ecx = c.ecx - c.edx;  // 00092D9F sub ecx, edx
    c.ebp = c.ebp >> (c.ecx & 31);  // 00092DA1 shr ebp, cl
    c.eax = c.eax | c.edi;  // 00092DA3 or eax, edi
    c.eax = c.eax & 0xFFFFu;  // 00092DA5 and eax, 0xFFFF
    c.esi = c.esi + 0x4u;  // 00092DAA add esi, 0x04
    c.edi = c.ebp;  // 00092DAD mov edi, ebp
    c.ebp = R32(c.esi - 0x4u);  // 00092DAF mov ebp, [esi-0x04]
    c.edx = c.edx + 0x10u;  // 00092DB2 add edx, 0x10
loc_00092DB5:
    if (c.eax != 0) goto loc_00092DF4;  // 00092DB7 jnz 0x00092DF4
    c.eax = 0x8u;  // 00092DB9 mov eax, 0x08
    if (c.ebx < c.eax) {  // 00092DC0 jnb 0x00092DC8
        ua = c.ebx;
        c.eax = c.ebx;  // 00092DC4 mov eax, ebx
        if (ua == 0) goto loc_00092DEA;  // 00092DC6 jz 0x00092DEA
    }
    W32(c.esp + 0x20u, c.eax);  // 00092DC8 mov [esp+0x20], eax
    // 00092DCC lea esp, [esp] (filler)
loc_00092DD0:
    c.eax = R32(c.esp + 0x18u);  // 00092DD0 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00092DD4 mov ecx, [esp+0x1C]
    W32(c.eax, 0x0u);  // 00092DD8 mov dword ptr [eax], 0x00
    c.eax = c.eax + c.ecx;  // 00092DDE add eax, ecx
    W32(c.esp + 0x18u, c.eax);  // 00092DE0 mov [esp+0x18], eax
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) - 1u);  // 00092DE4 dec [esp+0x20]
    if (R32(c.esp + 0x20u) != 0) goto loc_00092DD0;  // 00092DE8 jnz 0x00092DD0
loc_00092DEA:
    if (c.ebx < 0x8u) goto loc_00092E36;  // 00092DED jb 0x00092E36
    c.ebx = c.ebx - 0x8u;  // 00092DEF sub ebx, 0x08
    goto loc_00092E09;  // 00092DF2 jmp 0x00092E09
loc_00092DF4:
    c.ecx = c.eax - 0x8000u;  // 00092DF4 lea ecx, [eax-0x8000]
    c.eax = R32(c.esp + 0x18u);  // 00092DFA mov eax, [esp+0x18]
    W32(c.eax, c.ecx);  // 00092DFE mov [eax], ecx
    c.eax = c.eax + R32(c.esp + 0x1Cu);  // 00092E00 add eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 00092E04 mov [esp+0x18], eax
    c.ebx = c.ebx - 1u;  // 00092E08 dec ebx
loc_00092E09:
    if (c.ebx != 0) goto loc_00092D80;  // 00092E0B jnz 0x00092D80
    c.eax = R32(c.esp + 0x14u);  // 00092E11 mov eax, [esp+0x14]
loc_00092E15:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00092E15 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00092E17 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00092E19 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00092E1C mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00092E1F mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00092E24 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00092E26 shr ecx, 0x03
    c.edi = Pop(c);  // 00092E29 pop edi
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00092E2A lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 00092E2E pop esi
    c.ebp = Pop(c);  // 00092E2F pop ebp
    W32(c.eax, c.edx);  // 00092E30 mov [eax], edx
    c.eax = 0u;  // 00092E32 xor eax, eax
    c.ebx = Pop(c);  // 00092E34 pop ebx
    return Ret(c);  // 00092E35 ret
loc_00092E36:
    c.edi = R32(c.esp + 0x14u);  // 00092E36 mov edi, [esp+0x14]
    SetLow8(c.eax, (c.edx & 0xFF));  // 00092E3A mov al, dl
    c.ecx = 0x20u;  // 00092E3C mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00092E41 sub ecx, edx
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00092E43 neg al
    SetLow8(c.eax, (c.eax & 0xFF) & 0x7u);  // 00092E45 and al, 0x07
    c.ecx = c.ecx >> 3u;  // 00092E47 shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00092E4A lea edx, [ecx+esi*1-0x08]
    W8(c.edi + 0x4u, uint8_t((c.eax & 0xFF)));  // 00092E4E mov byte ptr [edi+0x04], al
    W32(c.edi, c.edx);  // 00092E51 mov [edi], edx
    c.edi = Pop(c);  // 00092E53 pop edi
    c.esi = Pop(c);  // 00092E54 pop esi
    c.eax = 0x8u;  // 00092E55 mov eax, 0x08
    c.ebp = Pop(c);  // 00092E5A pop ebp
    c.eax = c.eax - c.ebx;  // 00092E5B sub eax, ebx
    c.ebx = Pop(c);  // 00092E5D pop ebx
    return Ret(c);  // 00092E5E ret
}

// NAL_EntropyMode3C_92E60 (00092E60): NAL_EntropyMode3C; as NAL_ENTROPY_RAW(00092E60, 24, 8) was
void NAL_EntropyMode3C_92E60(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 00092E60 mov eax, [esp+0x04]
    c.edx = uint32_t(R8(c.eax + 0x4u));  // 00092E64 movzx edx, byte ptr [eax+0x04]
    Push(c, c.ebx);  // 00092E68 push ebx
    Push(c, c.ebp);  // 00092E69 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00092E6A mov ebp, [esp+0x18]
    Push(c, c.esi);  // 00092E6E push esi
    c.esi = R32(c.eax);  // 00092E6F mov esi, [eax]
    c.ecx = c.esi;  // 00092E71 mov ecx, esi
    c.esi = c.esi & 0xFFFFFFFCu;  // 00092E73 and esi, 0xFFFFFFFC
    c.ebx = R32(c.esi + 0x4u);  // 00092E76 mov ebx, [esi+0x04]
    Push(c, c.edi);  // 00092E79 push edi
    c.edi = R32(c.esi);  // 00092E7A mov edi, [esi]
    c.ecx = c.ecx & 0x3u;  // 00092E7C and ecx, 0x03
    c.ecx = c.edx + c.ecx * 8;  // 00092E7F lea ecx, [edx+ecx*8]
    c.esi = c.esi + 0x4u;  // 00092E82 add esi, 0x04
    c.edx = 0x20u;  // 00092E85 mov edx, 0x20
    c.edi = c.edi >> (c.ecx & 31);  // 00092E8A shr edi, cl
    c.esi = c.esi + 0x4u;  // 00092E8C add esi, 0x04
    c.edx = c.edx - c.ecx;  // 00092E8F sub edx, ecx
    if (c.ebp == 0) goto loc_00092F35;  // 00092E93 jz 0x00092F35
    // 00092E99 lea esp, [esp] (filler)
loc_00092EA0:
    if (c.edx >= 0x18u) {  // 00092EA3 jb 0x00092EB4
        c.eax = c.edi;  // 00092EA5 mov eax, edi
        c.eax = c.eax & 0xFFFFFFu;  // 00092EA7 and eax, 0xFFFFFF
        c.edi = c.edi >> 24u;  // 00092EAC shr edi, 0x18
        c.edx = c.edx - 0x18u;  // 00092EAF sub edx, 0x18
        goto loc_00092ED5;  // 00092EB2 jmp 0x00092ED5
    }
    c.eax = c.ebx;  // 00092EB4 mov eax, ebx
    c.ecx = c.edx;  // 00092EB6 mov ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 00092EB8 shl eax, cl
    c.ecx = 0x18u;  // 00092EBA mov ecx, 0x18
    c.ecx = c.ecx - c.edx;  // 00092EBF sub ecx, edx
    c.ebx = c.ebx >> (c.ecx & 31);  // 00092EC1 shr ebx, cl
    c.eax = c.eax | c.edi;  // 00092EC3 or eax, edi
    c.eax = c.eax & 0xFFFFFFu;  // 00092EC5 and eax, 0xFFFFFF
    c.esi = c.esi + 0x4u;  // 00092ECA add esi, 0x04
    c.edi = c.ebx;  // 00092ECD mov edi, ebx
    c.ebx = R32(c.esi - 0x4u);  // 00092ECF mov ebx, [esi-0x04]
    c.edx = c.edx + 0x8u;  // 00092ED2 add edx, 0x08
loc_00092ED5:
    if (c.eax != 0) goto loc_00092F14;  // 00092ED7 jnz 0x00092F14
    c.eax = 0x8u;  // 00092ED9 mov eax, 0x08
    if (c.ebp < c.eax) {  // 00092EE0 jnb 0x00092EE8
        ua = c.ebp;
        c.eax = c.ebp;  // 00092EE4 mov eax, ebp
        if (ua == 0) goto loc_00092F0A;  // 00092EE6 jz 0x00092F0A
    }
    W32(c.esp + 0x20u, c.eax);  // 00092EE8 mov [esp+0x20], eax
    // 00092EEC lea esp, [esp] (filler)
loc_00092EF0:
    c.eax = R32(c.esp + 0x18u);  // 00092EF0 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00092EF4 mov ecx, [esp+0x1C]
    W32(c.eax, 0x0u);  // 00092EF8 mov dword ptr [eax], 0x00
    c.eax = c.eax + c.ecx;  // 00092EFE add eax, ecx
    W32(c.esp + 0x18u, c.eax);  // 00092F00 mov [esp+0x18], eax
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) - 1u);  // 00092F04 dec [esp+0x20]
    if (R32(c.esp + 0x20u) != 0) goto loc_00092EF0;  // 00092F08 jnz 0x00092EF0
loc_00092F0A:
    if (c.ebp < 0x8u) goto loc_00092F56;  // 00092F0D jb 0x00092F56
    c.ebp = c.ebp - 0x8u;  // 00092F0F sub ebp, 0x08
    goto loc_00092F29;  // 00092F12 jmp 0x00092F29
loc_00092F14:
    c.ecx = c.eax - 0x800000u;  // 00092F14 lea ecx, [eax-0x800000]
    c.eax = R32(c.esp + 0x18u);  // 00092F1A mov eax, [esp+0x18]
    W32(c.eax, c.ecx);  // 00092F1E mov [eax], ecx
    c.eax = c.eax + R32(c.esp + 0x1Cu);  // 00092F20 add eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 00092F24 mov [esp+0x18], eax
    c.ebp = c.ebp - 1u;  // 00092F28 dec ebp
loc_00092F29:
    if (c.ebp != 0) goto loc_00092EA0;  // 00092F2B jnz 0x00092EA0
    c.eax = R32(c.esp + 0x14u);  // 00092F31 mov eax, [esp+0x14]
loc_00092F35:
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00092F35 mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00092F37 neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00092F39 and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00092F3C mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00092F3F mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00092F44 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00092F46 shr ecx, 0x03
    c.edi = Pop(c);  // 00092F49 pop edi
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00092F4A lea edx, [ecx+esi*1-0x08]
    c.esi = Pop(c);  // 00092F4E pop esi
    c.ebp = Pop(c);  // 00092F4F pop ebp
    W32(c.eax, c.edx);  // 00092F50 mov [eax], edx
    c.eax = 0u;  // 00092F52 xor eax, eax
    c.ebx = Pop(c);  // 00092F54 pop ebx
    return Ret(c);  // 00092F55 ret
loc_00092F56:
    c.eax = R32(c.esp + 0x14u);  // 00092F56 mov eax, [esp+0x14]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00092F5A mov cl, dl
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 00092F5C neg cl
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7u);  // 00092F5E and cl, 0x07
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00092F61 mov byte ptr [eax+0x04], cl
    c.ecx = 0x20u;  // 00092F64 mov ecx, 0x20
    c.ecx = c.ecx - c.edx;  // 00092F69 sub ecx, edx
    c.ecx = c.ecx >> 3u;  // 00092F6B shr ecx, 0x03
    c.edx = c.ecx + c.esi * 1 - 0x8u;  // 00092F6E lea edx, [ecx+esi*1-0x08]
    c.edi = Pop(c);  // 00092F72 pop edi
    W32(c.eax, c.edx);  // 00092F73 mov [eax], edx
    c.eax = 0x8u;  // 00092F75 mov eax, 0x08
    c.esi = Pop(c);  // 00092F7A pop esi
    c.eax = c.eax - c.ebp;  // 00092F7B sub eax, ebp
    c.ebp = Pop(c);  // 00092F7D pop ebp
    c.ebx = Pop(c);  // 00092F7E pop ebx
    return Ret(c);  // 00092F7F ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0008FAF0) { decomp::exact::NAL_EntropyMode05_8FAF0(ctx); }
DECOMP_FUNC(00090300) { decomp::exact::NAL_EntropyMode0C_90300(ctx); }
DECOMP_FUNC(00091E30) { decomp::exact::NAL_EntropyMode2F_91E30(ctx); }
DECOMP_FUNC(00092390) { decomp::exact::NAL_EntropyMode33_92390(ctx); }
DECOMP_FUNC(000927A0) { decomp::exact::NAL_EntropyMode36_927A0(ctx); }
DECOMP_FUNC(000928C0) { decomp::exact::NAL_EntropyMode37_928C0(ctx); }
DECOMP_FUNC(000929E0) { decomp::exact::NAL_EntropyMode38_929E0(ctx); }
DECOMP_FUNC(00092B00) { decomp::exact::NAL_EntropyMode39_92B00(ctx); }
DECOMP_FUNC(00092C20) { decomp::exact::NAL_EntropyMode3A_92C20(ctx); }
DECOMP_FUNC(00092D40) { decomp::exact::NAL_EntropyMode3B_92D40(ctx); }
DECOMP_FUNC(00092E60) { decomp::exact::NAL_EntropyMode3C_92E60(ctx); }
