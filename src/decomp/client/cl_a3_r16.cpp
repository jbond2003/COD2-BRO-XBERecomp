// client / cl, agent 3 round 16: small functions (0x220D10, 0x220D50, 0x220DC0, 0x221230, 0x221290, 0x222150).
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

// CL_MenuSignalLoaded (00220D10): (ecx the menu) unless +0x49 is set, the front end menu's (0x95F8FC) +0xC called with
// 0
void CL_MenuSignalLoaded(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x49u)));  // 00220D10 mov al, byte ptr [ecx+0x49]
    if ((c.eax & 0xFF) == 0) {  // 00220D15 jnz 0x00220D2A
        c.ecx = R32(0x95F8FCu);  // 00220D17 mov ecx, [0x0095F8FC]
        c.eax = R32(c.ecx);  // 00220D1D mov eax, [ecx]
        W32(c.esp + 0x4u, 0x0u);  // 00220D1F mov dword ptr [esp+0x04], 0x00
        return Jump(c, R32(c.eax + 0xCu));  // 00220D27 jmp [eax+0x0C]
    }
    return Ret(c, 0x4);  // 00220D2A ret 0x04
}

// CL_MenuSignalItem (00220D50): (ecx the menu) unless +0x49 is set, the menu at 0x95F8F8's +0xC called with the item
// +0x3C
void CL_MenuSignalItem(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x49u)));  // 00220D50 mov al, byte ptr [ecx+0x49]
    if ((c.eax & 0xFF) == 0) {  // 00220D55 jnz 0x00220D6A
        c.ecx = R32(c.ecx + 0x3Cu);  // 00220D57 mov ecx, [ecx+0x3C]
        c.eax = R32(0x95F8F8u);  // 00220D5A mov eax, [0x0095F8F8]
        c.edx = R32(c.eax);  // 00220D5F mov edx, [eax]
        W32(c.esp + 0x4u, c.ecx);  // 00220D61 mov [esp+0x04], ecx
        c.ecx = c.eax;  // 00220D65 mov ecx, eax
        return Jump(c, R32(c.edx + 0xCu));  // 00220D67 jmp [edx+0x0C]
    }
    return Ret(c, 0x4);  // 00220D6A ret 0x04
}

// CL_FindFreeLocalClient (00220DC0): (ecx the clients) the first of four 0xFE8-byte clients whose +0x34/+0x38 are both
// 0, else -1
void CL_FindFreeLocalClient(X86Context& c) {
    c.eax = 0u;  // 00220DC0 xor eax, eax
    c.ecx = c.ecx + 0x34u;  // 00220DC2 add ecx, 0x34
loc_00220DC5:
    c.edx = R32(c.ecx);  // 00220DC5 mov edx, [ecx]
    c.edx = c.edx | R32(c.ecx + 0x4u);  // 00220DC7 or edx, [ecx+0x04]
    if (c.edx == 0) {  // 00220DCA jnz 0x00220DDB
        c.eax = c.eax + 1u;  // 00220DCC inc eax
        c.ecx = c.ecx + 0xFE8u;  // 00220DCD add ecx, 0xFE8
        if (int32_t(c.eax) < int32_t(0x4u)) goto loc_00220DC5;  // 00220DD6 jl 0x00220DC5
        c.eax = c.eax | 0xFFFFFFFFu;  // 00220DD8 or eax, 0xFFFFFFFF
    }
    return Ret(c);  // 00220DDB ret
}

// CL_StrLen (00221230): (edx the string) its length
void CL_StrLen(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 00221230 mov cl, byte ptr [edx]
    ua = (c.ecx & 0xFF);
    c.eax = c.edx;  // 00221234 mov eax, edx
    if (ua == 0) goto loc_00221245;  // 00221236 jz 0x00221245
loc_00221238:
    if ((c.ecx & 0xFF) == 0xAu) goto loc_00221245;  // 0022123B jz 0x00221245
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 0022123D mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 00221240 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00221238;  // 00221243 jnz 0x00221238
loc_00221245:
    c.eax = c.eax - c.edx;  // 00221245 sub eax, edx
    return Ret(c);  // 00221247 ret
}

// CL_GetLanguageString (00221290): (eax a code) the language name string for the code (a switch over the codes)
void CL_GetLanguageString(X86Context& c) {
    if (c.eax <= 0xC000008Eu) {  // 00221295 jnbe 0x0022130F
        if (c.eax != 0xC000008Eu) {  // 00221297 jz 0x00221309
            if (c.eax <= 0xC0000025u) {  // 0022129E jnbe 0x002212E2
                if (c.eax != 0xC0000025u) {  // 002212A0 jz 0x002212DC
                    if (c.eax <= 0xC0000005u) {  // 002212A7 jnbe 0x002212CF
                        if (c.eax != 0xC0000005u) {  // 002212A9 jz 0x002212C9
                            if (c.eax != 0x80000003u) {  // 002212B0 jz 0x002212C3
                                if (c.eax != 0x80000004u) goto loc_0022134A;  // 002212B7 jnz 0x0022134A
                                c.eax = 0x83CC68u;  // 002212BD mov eax, 0x83CC68
                                return Ret(c);  // 002212C2 ret
                            }
                            c.eax = 0x83CDE8u;  // 002212C3 mov eax, 0x83CDE8
                            return Ret(c);  // 002212C8 ret
                        }
                        c.eax = 0x83CE20u;  // 002212C9 mov eax, 0x83CE20
                        return Ret(c);  // 002212CE ret
                    }
                    if (c.eax != 0xC000001Du) goto loc_0022134A;  // 002212D4 jnz 0x0022134A
                    c.eax = 0x83CCFCu;  // 002212D6 mov eax, 0x83CCFC
                    return Ret(c);  // 002212DB ret
                }
                c.eax = 0x83CC80u;  // 002212DC mov eax, 0x83CC80
                return Ret(c);  // 002212E1 ret
            }
            if (c.eax != 0xC0000026u) {  // 002212E7 jz 0x00221303
                if (c.eax != 0xC000008Cu) {  // 002212EE jz 0x002212FD
                    if (c.eax != 0xC000008Du) goto loc_0022134A;  // 002212F5 jnz 0x0022134A
                    c.eax = 0x83CDC8u;  // 002212F7 mov eax, 0x83CDC8
                    return Ret(c);  // 002212FC ret
                }
                c.eax = 0x83CE00u;  // 002212FD mov eax, 0x83CE00
                return Ret(c);  // 00221302 ret
            }
            c.eax = 0x83CCA4u;  // 00221303 mov eax, 0x83CCA4
            return Ret(c);  // 00221308 ret
        }
        c.eax = 0x83CDA8u;  // 00221309 mov eax, 0x83CDA8
        return Ret(c);  // 0022130E ret
    }
    c.eax = c.eax + 0x3FFFFF71u;  // 0022130F add eax, 0x3FFFFF71
    if (c.eax > 0x6u) goto loc_0022134A;  // 00221317 jnbe 0x0022134A
    switch (R32(c.eax * 4 + 0x221350u)) {  // 00221319 jmp [eax*4+0x221350]
    case 0x221320u: goto loc_00221320;
    case 0x221326u: goto loc_00221326;
    case 0x22132Cu: goto loc_0022132C;
    case 0x221332u: goto loc_00221332;
    case 0x221338u: goto loc_00221338;
    case 0x22133Eu: goto loc_0022133E;
    case 0x221344u: goto loc_00221344;
    default: return Jump(c, R32(c.eax * 4 + 0x221350u));
    }
loc_00221320:
    c.eax = 0x83CD88u;  // 00221320 mov eax, 0x83CD88
    return Ret(c);  // 00221325 ret
loc_00221326:
    c.eax = 0x83CD68u;  // 00221326 mov eax, 0x83CD68
    return Ret(c);  // 0022132B ret
loc_0022132C:
    c.eax = 0x83CD50u;  // 0022132C mov eax, 0x83CD50
    return Ret(c);  // 00221331 ret
loc_00221332:
    c.eax = 0x83CD34u;  // 00221332 mov eax, 0x83CD34
    return Ret(c);  // 00221337 ret
loc_00221338:
    c.eax = 0x83CD1Cu;  // 00221338 mov eax, 0x83CD1C
    return Ret(c);  // 0022133D ret
loc_0022133E:
    c.eax = 0x83CCDCu;  // 0022133E mov eax, 0x83CCDC
    return Ret(c);  // 00221343 ret
loc_00221344:
    c.eax = 0x83CCC4u;  // 00221344 mov eax, 0x83CCC4
    return Ret(c);  // 00221349 ret
loc_0022134A:
    c.eax = 0x83CC54u;  // 0022134A mov eax, 0x83CC54
    return Ret(c);  // 0022134F ret
}

// CL_StrCopy (00222150): (eax the source, edx the destination) the string copied with its end
void CL_StrCopy(X86Context& c) {
    Push(c, c.esi);  // 00222150 push esi
    c.esi = c.eax;  // 00222151 mov esi, eax
    SetLow8(c.ecx, uint32_t(R8(c.esi)));  // 00222153 mov cl, byte ptr [esi]
    if ((c.ecx & 0xFF) == 0) goto loc_0022216D;  // 00222157 jz 0x0022216D
    c.esp = c.esp;  // 00222159 lea esp, [esp]
loc_00222160:
    if ((c.ecx & 0xFF) == 0xAu) goto loc_0022216D;  // 00222163 jz 0x0022216D
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 00222165 mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 00222168 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00222160;  // 0022216B jnz 0x00222160
loc_0022216D:
    c.eax = c.eax - c.esi;  // 0022216D sub eax, esi
    if (int32_t(c.eax) > 0) {  // 00222171 jle 0x0022218D
        Push(c, c.ebx);  // 00222173 push ebx
        Push(c, c.edi);  // 00222174 push edi
        c.ecx = c.eax;  // 00222175 mov ecx, eax
        c.ebx = c.ecx;  // 00222177 mov ebx, ecx
        c.ecx = c.ecx >> 2u;  // 00222179 shr ecx, 0x02
        c.edi = c.edx;  // 0022217C mov edi, edx
        x86_rep_movs(c, kernel::g_base, 4);  // 0022217E rep movsd
        c.ecx = c.ebx;  // 00222180 mov ecx, ebx
        c.ecx = c.ecx & 0x3u;  // 00222182 and ecx, 0x03
        x86_rep_movs(c, kernel::g_base, 1);  // 00222185 rep movsb
        c.edi = Pop(c);  // 00222187 pop edi
        W8(c.eax + c.edx * 1, uint8_t(0x0u));  // 00222188 mov byte ptr [eax+edx*1], 0x00
        c.ebx = Pop(c);  // 0022218C pop ebx
    }
    c.esi = Pop(c);  // 0022218D pop esi
    return Ret(c);  // 0022218E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00220D10) { decomp::CL_MenuSignalLoaded(ctx); }
DECOMP_FUNC(00220D50) { decomp::CL_MenuSignalItem(ctx); }
DECOMP_FUNC(00220DC0) { decomp::CL_FindFreeLocalClient(ctx); }
DECOMP_FUNC(00221230) { decomp::CL_StrLen(ctx); }
DECOMP_FUNC(00221290) { decomp::CL_GetLanguageString(ctx); }
DECOMP_FUNC(00222150) { decomp::CL_StrCopy(ctx); }
