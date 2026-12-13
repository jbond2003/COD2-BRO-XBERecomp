// qcommon / common, agent 3 round 21: small functions (0x2A95E0, 0x2AA3D0, 0x2B1F30, 0x2B8740).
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

// Com_StrRChr (002A95E0): (eax the string, the character at [esp+4]) the last place the character appears; 0 when it
// does not
void Com_StrRChr(X86Context& c) {
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002A95E0 mov cl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x4u)));  // 002A95E2 mov dl, byte ptr [esp+0x04]
    uint32_t z_a3 = 0;
    Push(c, c.esi);  // 002A95E6 push esi
    c.esi = 0u;  // 002A95E7 xor esi, esi
    if ((c.ecx & 0xFF) == 0) goto loc_002A95FD;  // 002A95EB jz 0x002A95FD
    c.ecx = c.ecx;  // 002A95ED lea ecx, [ecx]
loc_002A95F0:
    z_a3 = (c.ecx & 0xFF) == (c.edx & 0xFF) ? 1u : 0u;  // 002A95F0 cmp cl, dl
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002A95F2 mov cl, byte ptr [eax+0x01]
    if (z_a3) c.esi = c.eax;  // 002A95F5 cmovz esi, eax
    c.eax = c.eax + 1u;  // 002A95F8 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002A95F0;  // 002A95FB jnz 0x002A95F0
loc_002A95FD:
    if ((c.edx & 0xFF) != 0) {  // 002A95FF jz 0x002A9603
        c.eax = c.esi;  // 002A9601 mov eax, esi
    }
    c.esi = Pop(c);  // 002A9603 pop esi
    return Ret(c);  // 002A9604 ret
}

// NET_CompareBaseAdr (002AA3D0): (eax and edx the addresses) a memcmp-style compare of the type 4 (4 bytes) or type 5
// (10 bytes) address; 0 for other types
void NET_CompareBaseAdr(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    bool cf_a3 = false;
    c.ecx = R32(c.edx);  // 002AA3D0 mov ecx, [edx]
    Push(c, c.esi);  // 002AA3D2 push esi
    c.esi = c.eax;  // 002AA3D3 mov esi, eax
    c.eax = R32(c.esi);  // 002AA3D5 mov eax, [esi]
    if (c.eax != c.ecx) {  // 002AA3D9 jz 0x002AA3DF
        c.eax = c.eax - c.ecx;  // 002AA3DB sub eax, ecx
        c.esi = Pop(c);  // 002AA3DD pop esi
        return Ret(c);  // 002AA3DE ret
    }
    if (c.eax == 0x2u) {  // 002AA3E2 jnz 0x002AA3E8
        c.eax = 0u;  // 002AA3E4 xor eax, eax
        c.esi = Pop(c);  // 002AA3E6 pop esi
        return Ret(c);  // 002AA3E7 ret
    }
    ua = c.eax; ub = 0x4u;
    Push(c, c.edi);  // 002AA3EB push edi
    if (ua == ub) {  // 002AA3EC jnz 0x002AA403
        c.ecx = c.eax;  // 002AA3EE mov ecx, eax
        c.esi = c.esi + c.eax;  // 002AA3F0 add esi, eax
        c.edi = c.edx + 0x4u;  // 002AA3F2 lea edi, [edx+0x04]
        c.eax = 0u;  // 002AA3F5 xor eax, eax
        ua = c.eax;
        {  // repe cmpsb: bytes at esi and edi compared while ecx runs and they match (zf and cf of the last pair)
            bool z = true;
            cf_a3 = false;
            while (c.ecx != 0) {
                const uint8_t x = R8(c.esi), y = R8(c.edi);
                c.esi = c.esi + 1u, c.edi = c.edi + 1u, c.ecx = c.ecx - 1u;
                z = x == y, cf_a3 = x < y;
                if (!z) break;
            }
            ua = z ? 0u : 1u;
        }
        if (ua == 0) goto loc_002AA423;  // 002AA3F9 jz 0x002AA423
        c.eax = cf_a3 ? 0xFFFFFFFFu : 0u;  // 002AA3FB sbb eax, eax
        c.edi = Pop(c);  // 002AA3FD pop edi
        c.eax = c.eax + 1u - (cf_a3 ? 1u : 0u);  // sbb eax, 0xFFFFFFFF
        c.esi = Pop(c);  // 002AA401 pop esi
        return Ret(c);  // 002AA402 ret
    }
    if (c.eax == 0x5u) {  // 002AA406 jnz 0x002AA421
        c.esi = c.esi + 0x8u;  // 002AA408 add esi, 0x08
        c.ecx = 0xAu;  // 002AA40B mov ecx, 0x0A
        c.edi = c.edx + 0x8u;  // 002AA410 lea edi, [edx+0x08]
        c.eax = 0u;  // 002AA413 xor eax, eax
        ua = c.eax;
        {  // repe cmpsb: bytes at esi and edi compared while ecx runs and they match (zf and cf of the last pair)
            bool z = true;
            cf_a3 = false;
            while (c.ecx != 0) {
                const uint8_t x = R8(c.esi), y = R8(c.edi);
                c.esi = c.esi + 1u, c.edi = c.edi + 1u, c.ecx = c.ecx - 1u;
                z = x == y, cf_a3 = x < y;
                if (!z) break;
            }
            ua = z ? 0u : 1u;
        }
        if (ua == 0) goto loc_002AA423;  // 002AA417 jz 0x002AA423
        c.eax = cf_a3 ? 0xFFFFFFFFu : 0u;  // 002AA419 sbb eax, eax
        c.edi = Pop(c);  // 002AA41B pop edi
        c.eax = c.eax + 1u - (cf_a3 ? 1u : 0u);  // sbb eax, 0xFFFFFFFF
        c.esi = Pop(c);  // 002AA41F pop esi
        return Ret(c);  // 002AA420 ret
    }
    c.eax = 0u;  // 002AA421 xor eax, eax
loc_002AA423:
    c.edi = Pop(c);  // 002AA423 pop edi
    c.esi = Pop(c);  // 002AA424 pop esi
    return Ret(c);  // 002AA425 ret
}

// CM_InlineModelForIndex (002B1F30): (eax the index) 0 for 0; __break for a negative index; the world model for 0x1FE
// and 0x1FF, else CM_FindInlineModel
void CM_InlineModelForIndex(X86Context& c) {
    if (c.eax == 0) {  // 002B1F32 jnz 0x002B1F35
        return Ret(c);  // 002B1F34 ret
    }
    if (int32_t(c.eax) < 0) {  // 002B1F35 jnl 0x002B1F47 (flags of test eax, eax)
        Push(c, c.eax);  // 002B1F37 push eax
        Push(c, 0x833D18u);  // 002B1F38 push 0x833D18
        Push(c, 0x1u);  // 002B1F3D push 0x01
        CallAt(c, 0x002938F0, 0x002B1F44);  // 002B1F3F call 0x002938F0
        c.esp = c.esp + 0xCu;  // 002B1F44 add esp, 0x0C
    }
    if (c.eax == 0x1FFu) goto loc_002B1F63;  // 002B1F4C jz 0x002B1F63
    if (c.eax == 0x1FEu) goto loc_002B1F63;  // 002B1F53 jz 0x002B1F63
    Push(c, c.ebx);  // 002B1F55 push ebx
    c.ebx = R32(0x95F500u);  // 002B1F56 mov ebx, [0x0095F500]
    CallAt(c, 0x002AFB10, 0x002B1F61);  // 002B1F5C call 0x002AFB10
    c.ebx = Pop(c);  // 002B1F61 pop ebx
    return Ret(c);  // 002B1F62 ret
loc_002B1F63:
    c.eax = R32(0x95F504u);  // 002B1F63 mov eax, [0x0095F504]
    return Ret(c);  // 002B1F68 ret
}

// Loc_ReadNextChar (002B8740): (ecx the text pointer) the next character decoded (KSC5601 pairs and punctuation by the
// language) and the pointer advanced
void Loc_ReadNextChar(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x93E750u);  // 002B8740 mov eax, [0x0093E750]
    ua = c.eax;
    Push(c, c.ebx);  // 002B8747 push ebx
    Push(c, c.ebp);  // 002B8748 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002B8749 mov ebp, [esp+0x0C]
    c.edx = R32(c.ebp);  // 002B874D mov edx, [ebp]
    if (ua == 0) goto loc_002B8846;  // 002B8750 jz 0x002B8846
    c.eax = R32(0x93F7FCu);  // 002B8756 mov eax, [0x0093F7FC]
    c.eax = R32(c.eax + 0x20u);  // 002B875B mov eax, [eax+0x20]
    c.eax = c.eax + 0xFFFFFFF8u;  // 002B875E add eax, 0xFFFFFFF8
    if (c.eax > 0x3u) goto loc_002B8846;  // 002B8764 jnbe 0x002B8846
    switch (R32(c.eax * 4 + 0x2B8880u)) {  // 002B876A jmp [eax*4+0x2B8880]
    case 0x2B8771u: goto loc_002B8771;
    case 0x2B87A7u: goto loc_002B87A7;
    case 0x2B87DBu: goto loc_002B87DB;
    case 0x2B8813u: goto loc_002B8813;
    default: return Jump(c, R32(c.eax * 4 + 0x2B8880u));
    }
loc_002B8771:
    SetLow8(c.ebx, uint32_t(R8(c.edx)));  // 002B8771 mov bl, byte ptr [edx]
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 002B8773 mov cl, byte ptr [edx+0x01]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 002B8776 mov al, bl
    CallAt(c, 0x002A8C20, 0x002B877D);  // 002B8778 call 0x002A8C20
    if ((c.eax & 0xFF) == 0) goto loc_002B8846;  // 002B877F jz 0x002B8846
    c.eax = (c.ebx & 0xFF);  // 002B8785 movzx eax, bl
    c.ecx = (c.ecx & 0xFF);  // 002B8788 movzx ecx, cl
    c.eax = c.eax << 8u;  // 002B878B shl eax, 0x08
    c.edx = c.edx + 0x2u;  // 002B878E add edx, 0x02
    c.eax = c.eax + c.ecx;  // 002B8791 add eax, ecx
    ua = c.edi;
    W32(c.ebp, c.edx);  // 002B8795 mov [ebp], edx
    if (ua == 0) goto loc_002B887D;  // 002B8798 jz 0x002B887D
    c.ebp = Pop(c);  // 002B879E pop ebp
    W32(c.edi, 0x0u);  // 002B879F mov dword ptr [edi], 0x00
    c.ebx = Pop(c);  // 002B87A5 pop ebx
    return Ret(c);  // 002B87A6 ret
loc_002B87A7:
    c.eax = uint32_t(R8(c.edx));  // 002B87A7 movzx eax, byte ptr [edx]
    c.ecx = uint32_t(R8(c.edx + 0x1u));  // 002B87AA movzx ecx, byte ptr [edx+0x01]
    c.eax = c.eax << 8u;  // 002B87AE shl eax, 0x08
    c.ecx = c.ecx + c.eax;  // 002B87B1 add ecx, eax
    CallAt(c, 0x002A8BF0, 0x002B87B8);  // 002B87B3 call 0x002A8BF0
    if ((c.eax & 0xFF) == 0) goto loc_002B8846;  // 002B87BA jz 0x002B8846
    c.edx = c.edx + 0x2u;  // 002B87C0 add edx, 0x02
    ua = c.edi;
    W32(c.ebp, c.edx);  // 002B87C5 mov [ebp], edx
    if (ua != 0) {  // 002B87C8 jz 0x002B87D6
        c.eax = c.ecx;  // 002B87CA mov eax, ecx
        CallAt(c, 0x002A8BD0, 0x002B87D1);  // 002B87CC call 0x002A8BD0
        c.edx = (c.eax & 0xFF);  // 002B87D1 movzx edx, al
        W32(c.edi, c.edx);  // 002B87D4 mov [edi], edx
    }
    c.ebp = Pop(c);  // 002B87D6 pop ebp
    c.eax = c.ecx;  // 002B87D7 mov eax, ecx
    c.ebx = Pop(c);  // 002B87D9 pop ebx
    return Ret(c);  // 002B87DA ret
loc_002B87DB:
    SetLow8(c.ebx, uint32_t(R8(c.edx)));  // 002B87DB mov bl, byte ptr [edx]
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 002B87DD mov cl, byte ptr [edx+0x01]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 002B87E0 mov al, bl
    CallAt(c, 0x002A8BA0, 0x002B87E7);  // 002B87E2 call 0x002A8BA0
    if ((c.eax & 0xFF) == 0) goto loc_002B8846;  // 002B87E9 jz 0x002B8846
    Push(c, c.esi);  // 002B87EB push esi
    c.esi = (c.ebx & 0xFF);  // 002B87EC movzx esi, bl
    c.eax = (c.ecx & 0xFF);  // 002B87EF movzx eax, cl
    c.esi = c.esi << 8u;  // 002B87F2 shl esi, 0x08
    c.edx = c.edx + 0x2u;  // 002B87F5 add edx, 0x02
    c.esi = c.esi + c.eax;  // 002B87F8 add esi, eax
    ua = c.edi;
    W32(c.ebp, c.edx);  // 002B87FC mov [ebp], edx
    if (ua != 0) {  // 002B87FF jz 0x002B880D
        c.eax = c.esi;  // 002B8801 mov eax, esi
        CallAt(c, 0x002A8B80, 0x002B8808);  // 002B8803 call 0x002A8B80
        c.ecx = (c.eax & 0xFF);  // 002B8808 movzx ecx, al
        W32(c.edi, c.ecx);  // 002B880B mov [edi], ecx
    }
    c.eax = c.esi;  // 002B880D mov eax, esi
    c.esi = Pop(c);  // 002B880F pop esi
    c.ebp = Pop(c);  // 002B8810 pop ebp
    c.ebx = Pop(c);  // 002B8811 pop ebx
    return Ret(c);  // 002B8812 ret
loc_002B8813:
    c.eax = uint32_t(R8(c.edx));  // 002B8813 movzx eax, byte ptr [edx]
    c.ecx = uint32_t(R8(c.edx + 0x1u));  // 002B8816 movzx ecx, byte ptr [edx+0x01]
    c.eax = c.eax << 8u;  // 002B881A shl eax, 0x08
    c.ecx = c.ecx + c.eax;  // 002B881D add ecx, eax
    CallAt(c, 0x002AFA40, 0x002B8824);  // 002B881F call 0x002AFA40
    if ((c.eax & 0xFF) == 0) goto loc_002B8846;  // 002B8826 jz 0x002B8846
    c.edx = c.edx + 0x2u;  // 002B8828 add edx, 0x02
    ua = c.edi;
    W32(c.ebp, c.edx);  // 002B882D mov [ebp], edx
    if (ua != 0) {  // 002B8830 jz 0x002B8841
        c.eax = c.ecx;  // 002B8832 mov eax, ecx
        CallAt(c, 0x002A8B40, 0x002B8839);  // 002B8834 call 0x002A8B40
        c.eax = (c.eax & 0xFF) != 0 ? 0xFFFFFFFFu : 0u;  // 002B8839 neg al; sbb eax, eax
        c.eax = 0u - c.eax;  // 002B883D neg eax
        W32(c.edi, c.eax);  // 002B883F mov [edi], eax
    }
    c.ebp = Pop(c);  // 002B8841 pop ebp
    c.eax = c.ecx;  // 002B8842 mov eax, ecx
    c.ebx = Pop(c);  // 002B8844 pop ebx
    return Ret(c);  // 002B8845 ret
loc_002B8846:
    c.eax = uint32_t(R8(c.edx));  // 002B8846 movzx eax, byte ptr [edx]
    c.edx = c.edx + 1u;  // 002B8849 inc edx
    ua = c.edi;
    W32(c.ebp, c.edx);  // 002B884C mov [ebp], edx
    if (ua == 0) goto loc_002B887D;  // 002B884F jz 0x002B887D
    if (c.eax == 0x21u) goto loc_002B8876;  // 002B8854 jz 0x002B8876
    if (c.eax == 0x3Fu) goto loc_002B8876;  // 002B8859 jz 0x002B8876
    if (c.eax == 0x2Cu) goto loc_002B8876;  // 002B885E jz 0x002B8876
    if (c.eax == 0x2Eu) goto loc_002B8876;  // 002B8863 jz 0x002B8876
    if (c.eax == 0x3Bu) goto loc_002B8876;  // 002B8868 jz 0x002B8876
    if (c.eax == 0x3Au) goto loc_002B8876;  // 002B886D jz 0x002B8876
    c.ecx = 0u;  // 002B886F xor ecx, ecx
    c.ebp = Pop(c);  // 002B8871 pop ebp
    W32(c.edi, c.ecx);  // 002B8872 mov [edi], ecx
    c.ebx = Pop(c);  // 002B8874 pop ebx
    return Ret(c);  // 002B8875 ret
loc_002B8876:
    c.ecx = 0x1u;  // 002B8876 mov ecx, 0x01
    W32(c.edi, c.ecx);  // 002B887B mov [edi], ecx
loc_002B887D:
    c.ebp = Pop(c);  // 002B887D pop ebp
    c.ebx = Pop(c);  // 002B887E pop ebx
    return Ret(c);  // 002B887F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002A95E0) { decomp::Com_StrRChr(ctx); }
DECOMP_FUNC(002AA3D0) { decomp::NET_CompareBaseAdr(ctx); }
DECOMP_FUNC(002B1F30) { decomp::CM_InlineModelForIndex(ctx); }
DECOMP_FUNC(002B8740) { decomp::Loc_ReadNextChar(ctx); }
