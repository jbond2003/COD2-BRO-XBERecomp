// anim / anim_script, agent 1 round 89: an animated entity's frame
// Drafted by tools/decomp/draft.py and reviewed against the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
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

// AnimScript_Update (0001E150): (ecx the script; stack the clip's object, the state, the time, the entity, flags; ret 0x14) an animated entity's frame: its commands' events run up to the time (Scr_Notify), the pose blended and evaluated (NAL_GenericAnim_EvaluatePose), the bones made (XModel_TransformBones), the root's move put on the entity (G_GeneralLink), and the camera's for a camera script
void AnimScript_Update(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0001E150 push ebp
    c.ebp = c.esp;  // 0001E151 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0001E153 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x124u;  // 0001E156 sub esp, 0x124
    SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));  // 0001E15C mov al, byte ptr [0x0095F5D0]
    Push(c, c.ebx);  // 0001E161 push ebx
    W8(c.esp + 0x7u, uint8_t((c.eax & 0xFF)));  // 0001E162 mov byte ptr [esp+0x07], al
    ua = uint32_t(R8(c.ecx + 0x28u)); ub = 0x1u;
    Push(c, c.esi);  // 0001E16A push esi
    Push(c, c.edi);  // 0001E16B push edi
    W32(c.esp + 0x18u, c.ecx);  // 0001E16C mov [esp+0x18], ecx
    W8(0x95F5D1u, uint8_t(0x0u));  // 0001E170 mov byte ptr [0x0095F5D1], 0x00
    W8(0x95F5D0u, uint8_t(0x0u));  // 0001E177 mov byte ptr [0x0095F5D0], 0x00
    if ((ua & ub) == 0) goto loc_0001E21C;  // 0001E17E jz 0x0001E21C
    Push(c, 0x832A58u);  // 0001E184 push 0x832A58
    c.ecx = c.esp + 0x94u;  // 0001E189 lea ecx, [esp+0x94]
    CallAt(c, 0x00011060, 0x0001E195);  // 0001E190 call 0x00011060
    c.ecx = R32(0x95F638u);  // 0001E195 mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + 0x2Cu);  // 0001E19B mov eax, [ecx+0x2C]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0001E19E mov byte ptr [esp+0x18], 0x00
    c.edx = R32(c.esp + 0x18u);  // 0001E1A3 mov edx, [esp+0x18]
    Push(c, c.edx);  // 0001E1A7 push edx
    c.edx = R32(0x95F630u);  // 0001E1A8 mov edx, [0x0095F630]
    c.ecx = c.esp + 0x94u;  // 0001E1AE lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 0001E1B5 push ecx
    Push(c, c.eax);  // 0001E1B6 push eax
    Push(c, c.edx);  // 0001E1B7 push edx
    SetLow8(c.eax, 0u);  // 0001E1B8 xor al, al
    CallAt(c, 0x002901F0, 0x0001E1BF);  // 0001E1BA call 0x002901F0
    if (c.eax == 0) goto loc_0001E1D1;  // 0001E1C1 jz 0x0001E1D1
    c.ecx = R32(c.eax);  // 0001E1C3 mov ecx, [eax]
    if (c.ecx != R32(0x903FDCu)) goto loc_0001E1D1;  // 0001E1CB jnz 0x0001E1D1
    c.esi = c.eax;  // 0001E1CD mov esi, eax
    goto loc_0001E1D3;  // 0001E1CF jmp 0x0001E1D3
loc_0001E1D1:
    c.esi = 0u;  // 0001E1D1 xor esi, esi
loc_0001E1D3:
    Push(c, 0x0u);  // 0001E1D3 push 0x00
    Push(c, c.esi);  // 0001E1D5 push esi
    c.ecx = c.esp + 0x28u;  // 0001E1D6 lea ecx, [esp+0x28]
    CallAt(c, 0x00087AD0, 0x0001E1DF);  // 0001E1DA call 0x00087AD0
    c.ecx = R32(c.ebp + 0x8u);  // 0001E1DF mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx);  // 0001E1E2 mov edx, [ecx]
    Push(c, 0x0u);  // 0001E1E4 push 0x00
    c.esi = c.esi + 0xC8u;  // 0001E1E6 add esi, 0xC8
    Push(c, c.esi);  // 0001E1EC push esi
    c.eax = c.esp + 0x28u;  // 0001E1ED lea eax, [esp+0x28]
    Push(c, c.eax);  // 0001E1F1 push eax
    c.eax = R32(c.ebp + 0x10u);  // 0001E1F2 mov eax, [ebp+0x10]
    Push(c, c.eax);  // 0001E1F5 push eax
    c.eax = R32(c.ebp + 0xCu);  // 0001E1F6 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0001E1F9 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0001E1FD);  // 0001E1FA call [edx+0x04]
    Push(c, 0x960040u);  // 0001E1FD push 0x960040
    c.ecx = c.esp + 0x24u;  // 0001E202 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0001E206 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0001E207 mov ecx, [esp+0x28]
    W8(0x935538u, uint8_t(0x1u));  // 0001E20B mov byte ptr [0x00935538], 0x01
    CallAt(c, 0x00086D30, 0x0001E217);  // 0001E212 call 0x00086D30
    goto loc_0001EB0E;  // 0001E217 jmp 0x0001EB0E
loc_0001E21C:
    c.ecx = R32(c.ecx + 0x2Cu);  // 0001E21C mov ecx, [ecx+0x2C]
    c.eax = c.ecx;  // 0001E21F mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001E221 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001EB28;  // 0001E22B jnl 0x0001EB28
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001E231 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001E238 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001EB28;  // 0001E23D jnz 0x0001EB28
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0001E243 mov esi, [eax*8+0x97A968]
    c.ecx = 0u;  // 0001E24A xor ecx, ecx
    if (c.esi == c.ecx) goto loc_0001EB28;  // 0001E24E jz 0x0001EB28
    c.edi = R32(c.esi + 0x22Cu);  // 0001E254 mov edi, [esi+0x22C]
    ua = c.edi; ub = c.ecx;
    c.ebx = R32(c.ebp + 0x8u);  // 0001E25C mov ebx, [ebp+0x08]
    W32(c.esp + 0x10u, c.ecx);  // 0001E25F mov [esp+0x10], ecx
    if (ua == ub) goto loc_0001E2F2;  // 0001E263 jz 0x0001E2F2
    c.eax = R32(c.edi + 0x20u);  // 0001E269 mov eax, [edi+0x20]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 0001E26E mov [esp+0x10], eax
    if (ua == ub) goto loc_0001EB28;  // 0001E272 jz 0x0001EB28
    c.edx = R32(c.edi + 0x38u);  // 0001E278 mov edx, [edi+0x38]
    ua = R32(c.edx + 0x24u); ub = c.ecx;
    c.eax = c.edx + 0x24u;  // 0001E27E lea eax, [edx+0x24]
    if (ua != ub) goto loc_0001E28C;  // 0001E281 jnz 0x0001E28C
loc_0001E283:
    c.eax = c.eax + 0x4u;  // 0001E283 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 0001E286 inc ecx
    if (R32(c.eax) == 0x0u) goto loc_0001E283;  // 0001E28A jz 0x0001E283
loc_0001E28C:
    c.eax = R32(c.edx + c.ecx * 4 + 0x24u);  // 0001E28C mov eax, [edx+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 0001E290 mov ecx, [eax+0x08]
    c.eax = R32(c.ecx + 0x38u);  // 0001E293 mov eax, [ecx+0x38]
    if (c.eax != 0) {  // 0001E298 jz 0x0001E2A4
        c.ecx = R32(c.eax);  // 0001E29A mov ecx, [eax]
        if (c.ecx == R32(0x903FDCu)) goto loc_0001E308;  // 0001E2A2 jz 0x0001E308
    }
    c.eax = R32(c.ebx + 0x10u);  // 0001E2A4 mov eax, [ebx+0x10]
    c.ebx = R32(c.eax + 0x30u);  // 0001E2A7 mov ebx, [eax+0x30]
    c.eax = 0u;  // 0001E2AA xor eax, eax
    ua = R32(c.edx + 0x24u); ub = c.eax;
    c.ecx = c.edx + 0x24u;  // 0001E2AF lea ecx, [edx+0x24]
    if (ua != ub) goto loc_0001E2BD;  // 0001E2B2 jnz 0x0001E2BD
loc_0001E2B4:
    c.ecx = c.ecx + 0x4u;  // 0001E2B4 add ecx, 0x04
    c.eax = c.eax + 1u;  // 0001E2B7 inc eax
    if (R32(c.ecx) == 0x0u) goto loc_0001E2B4;  // 0001E2BB jz 0x0001E2B4
loc_0001E2BD:
    c.ecx = R32(c.edx + c.eax * 4 + 0x24u);  // 0001E2BD mov ecx, [edx+eax*4+0x24]
    c.edx = R32(c.ecx + 0x8u);  // 0001E2C1 mov edx, [ecx+0x08]
    W32(c.edx + 0x38u, c.ebx);  // 0001E2C4 mov [edx+0x38], ebx
    c.edx = R32(c.edi + 0x38u);  // 0001E2C7 mov edx, [edi+0x38]
    c.ebx = R32(c.edx + 0x24u);  // 0001E2CA mov ebx, [edx+0x24]
    c.ecx = c.edx + 0x24u;  // 0001E2CD lea ecx, [edx+0x24]
    c.eax = 0u;  // 0001E2D0 xor eax, eax
    if (c.ebx != 0) goto loc_0001E2E1;  // 0001E2D4 jnz 0x0001E2E1
loc_0001E2D6:
    c.ebx = R32(c.ecx + 0x4u);  // 0001E2D6 mov ebx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 0001E2D9 add ecx, 0x04
    c.eax = c.eax + 1u;  // 0001E2DC inc eax
    if (c.ebx == 0) goto loc_0001E2D6;  // 0001E2DF jz 0x0001E2D6
loc_0001E2E1:
    c.eax = R32(c.edx + c.eax * 4 + 0x24u);  // 0001E2E1 mov eax, [edx+eax*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 0001E2E5 mov ecx, [eax+0x08]
    c.eax = R32(c.ecx + 0x38u);  // 0001E2E8 mov eax, [ecx+0x38]
    CallAt(c, 0x000229D0, 0x0001E2F0);  // 0001E2EB call 0x000229D0
    goto loc_0001E308;  // 0001E2F0 jmp 0x0001E308
loc_0001E2F2:
    c.edx = R32(c.ebx + 0x10u);  // 0001E2F2 mov edx, [ebx+0x10]
    c.eax = R32(c.edx + 0x30u);  // 0001E2F5 mov eax, [edx+0x30]
    if (c.eax != c.ecx) {  // 0001E2FA jz 0x0001E306
        c.edx = R32(c.eax);  // 0001E2FC mov edx, [eax]
        if (c.edx == R32(0x903FDCu)) goto loc_0001E308;  // 0001E304 jz 0x0001E308
    }
    c.eax = 0u;  // 0001E306 xor eax, eax
loc_0001E308:
    c.ebx = c.eax + 0xC8u;  // 0001E308 lea ebx, [eax+0xC8]
    Push(c, 0x1u);  // 0001E30E push 0x01
    Push(c, c.ebx);  // 0001E310 push ebx
    c.ecx = c.esp + 0x28u;  // 0001E311 lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, c.eax);  // 0001E315 mov [esp+0x1C], eax
    CallAt(c, 0x00087BB0, 0x0001E31E);  // 0001E319 call 0x00087BB0
    if (c.edi == 0) goto loc_0001E60D;  // 0001E320 jz 0x0001E60D
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x2Eu)));  // 0001E326 mov al, byte ptr [edi+0x2E]
    c.ebx = 0u;  // 0001E329 xor ebx, ebx
    ua = (c.eax & 0xFF);
    W32(c.edi + 0x98u, 0xFFFFFFFFu);  // 0001E32D mov dword ptr [edi+0x98], 0xFFFFFFFF
    W32(c.esp + 0x3Cu, c.ebx);  // 0001E337 mov [esp+0x3C], ebx
    if (int8_t(ua) == 0) goto loc_0001E627;  // 0001E33B jbe 0x0001E627
loc_0001E341:
    c.eax = R32(c.esp + 0x3Cu);  // 0001E341 mov eax, [esp+0x3C]
    if (c.eax != 0) {  // 0001E347 jz 0x0001E383
        SetLow8(c.ecx, uint32_t(R8(c.eax + c.edi * 1 + 0x58u)));  // 0001E349 mov cl, byte ptr [eax+edi*1+0x58]
        c.edx = 0u;  // 0001E34D xor edx, edx
        if ((c.ecx & 0xFF) != 0xFFu) {  // 0001E352 jz 0x0001E362
            c.edx = R32(c.esp + 0x10u);  // 0001E354 mov edx, [esp+0x10]
            c.ecx = (c.ecx & 0xFF);  // 0001E358 movzx ecx, cl
            c.ecx = c.ecx << 6u;  // 0001E35B shl ecx, 0x06
            c.edx = c.ecx + c.edx * 1 + 0x30u;  // 0001E35E lea edx, [ecx+edx*1+0x30]
        }
        c.ecx = uint32_t(R8(c.eax + c.edi * 1 + 0x60u));  // 0001E362 movzx ecx, byte ptr [eax+edi*1+0x60]
        Push(c, c.edx);  // 0001E367 push edx
        c.edx = R32(c.esp + 0x14u);  // 0001E368 mov edx, [esp+0x14]
        c.ecx = c.ecx << 6u;  // 0001E36C shl ecx, 0x06
        c.ecx = c.ecx + c.edx * 1 + 0x30u;  // 0001E36F lea ecx, [ecx+edx*1+0x30]
        c.edx = R32(c.edi + c.eax * 4 + 0x38u);  // 0001E373 mov edx, [edi+eax*4+0x38]
        Push(c, c.ecx);  // 0001E377 push ecx
        Push(c, c.edx);  // 0001E378 push edx
        CallAt(c, 0x0023DF00, 0x0001E37E);  // 0001E379 call 0x0023DF00
        goto loc_0001E5F3;  // 0001E37E jmp 0x0001E5F3
    }
    c.eax = R32(c.esp + 0x14u);  // 0001E383 mov eax, [esp+0x14]
    c.ecx = R32(c.ebp + 0x8u);  // 0001E387 mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx);  // 0001E38A mov edx, [ecx]
    Push(c, 0x0u);  // 0001E38C push 0x00
    c.eax = c.eax + 0xC8u;  // 0001E38E add eax, 0xC8
    Push(c, c.eax);  // 0001E393 push eax
    c.eax = c.esp + 0x28u;  // 0001E394 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0001E398 push eax
    c.eax = R32(c.ebp + 0x10u);  // 0001E399 mov eax, [ebp+0x10]
    Push(c, c.eax);  // 0001E39C push eax
    c.eax = R32(c.ebp + 0xCu);  // 0001E39D mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0001E3A0 push eax
    W32(c.esp + 0x38u, 0x0u);  // 0001E3A1 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(c.edx + 0x4u), 0x0001E3AC);  // 0001E3A9 call [edx+0x04]
    c.ecx = R32(c.esi + 0x2A4u);  // 0001E3AC mov ecx, [esi+0x2A4]
    c.ecx = c.ecx & 0x7BFFFFFFu;  // 0001E3B2 and ecx, 0x7BFFFFFF
    W32(c.esi + 0x2A4u, c.ecx);  // 0001E3B8 mov [esi+0x2A4], ecx
    c.eax = R32(c.edi + 0x68u);  // 0001E3BE mov eax, [edi+0x68]
    if (c.eax == 0) goto loc_0001E532;  // 0001E3C3 jz 0x0001E532
    c.ebx = R32(c.esp + 0x18u);  // 0001E3C9 mov ebx, [esp+0x18]
    c.eax = R32(c.ebx + 0xC8u);  // 0001E3CD mov eax, [ebx+0xC8]
    if (c.eax == 0) goto loc_0001E532;  // 0001E3D5 jz 0x0001E532
    LoadSS(c, 0, R32(c.ebx + 0xCCu));  // 0001E3DB movss xmm0, dword ptr [ebx+0xCC]
    LoadSS(c, 1, R32(c.ebp + 0x14u));  // 0001E3E3 movss xmm1, dword ptr [ebp+0x14]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0001E3EB jbe 0x0001E403
        c.xmm[2] = X86Xmm{};  // 0001E3ED xorps xmm2, xmm2
        c.xmm[0] = c.xmm[1];  // 0001E3F0 movaps xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ebx + 0xCCu);  // 0001E3F3 divss xmm0, [ebx+0xCC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0001E3FB movss [esp+0x1C], xmm0
        goto loc_0001E458;  // 0001E401 jmp 0x0001E458
    }
    c.edx = R32(c.ebx + 0x4u);  // 0001E403 mov edx, [ebx+0x04]
    c.eax = R32(c.edx + 0x4u);  // 0001E406 mov eax, [edx+0x04]
    c.eax = c.eax >> 1u;  // 0001E409 shr eax, 0x01
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_0001E532;  // 0001E40D jnz 0x0001E532
    LoadSS(c, 0, R32(c.ebx + 0xD0u));  // 0001E413 movss xmm0, dword ptr [ebx+0xD0]
    c.xmm[2] = X86Xmm{};  // 0001E41B xorps xmm2, xmm2
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0001E421 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0001E532;  // 0001E425 jnp 0x0001E532
    LoadSS(c, 0, R32(c.edx + 0x3Cu));  // 0001E42B movss xmm0, dword ptr [edx+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0xD0u);  // 0001E430 subss xmm0, [ebx+0xD0]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0001E532;  // 0001E43B jbe 0x0001E532
    LoadSS(c, 0, R32(c.edx + 0x3Cu));  // 0001E441 movss xmm0, dword ptr [edx+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0001E446 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ebx + 0xD0u);  // 0001E44A divss xmm0, [ebx+0xD0]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0001E452 movss [esp+0x1C], xmm0
loc_0001E458:
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 0001E45B jbe 0x0001E465
        W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0001E45D movss [esp+0x1C], xmm2
        goto loc_0001E483;  // 0001E463 jmp 0x0001E483
    }
    LoadSS(c, 1, R32(0x83EB20u));  // 0001E465 movss xmm1, dword ptr [0x0083EB20]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_0001E53E;  // 0001E470 jnbe 0x0001E53E
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0001E479 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0001E53E;  // 0001E47D jnp 0x0001E53E
loc_0001E483:
    c.ecx = R32(c.esp + 0x14u);  // 0001E483 mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 0001E487 push 0x00
    Push(c, c.ecx);  // 0001E489 push ecx
    c.ecx = c.esp + 0x88u;  // 0001E48A lea ecx, [esp+0x88]
    CallAt(c, 0x00087AD0, 0x0001E496);  // 0001E491 call 0x00087AD0
    c.ecx = R32(c.ebx + 0xC8u);  // 0001E496 mov ecx, [ebx+0xC8]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0001E49C movss xmm0, dword ptr [esp+0x1C]
    CallAt(c, 0x0001CDC0, 0x0001E4A7);  // 0001E4A2 call 0x0001CDC0
    c.ecx = R32(c.ebx + 0xA8u);  // 0001E4A7 mov ecx, [ebx+0xA8]
    ua = c.ecx;
    c.eax = c.ebx + 0xA8u;  // 0001E4AF lea eax, [ebx+0xA8]
    if (ua != 0) {  // 0001E4B5 jz 0x0001E4CF
        c.edx = R32(c.ebx + 0xC8u);  // 0001E4B7 mov edx, [ebx+0xC8]
        Push(c, c.edx);  // 0001E4BD push edx
        CallAt(c, 0x00023150, 0x0001E4C3);  // 0001E4BE call 0x00023150
        LoadSS(c, 0, R32(0x83EB20u));  // 0001E4C3 movss xmm0, dword ptr [0x0083EB20]
        W32(c.eax, c.xmm[0].u[0]);  // 0001E4CB movss [eax], xmm0
    }
    c.ecx = R32(c.ebx + 0xB8u);  // 0001E4CF mov ecx, [ebx+0xB8]
    ua = c.ecx;
    c.eax = c.ebx + 0xB8u;  // 0001E4D7 lea eax, [ebx+0xB8]
    if (ua != 0) {  // 0001E4DD jz 0x0001E4F7
        c.ecx = R32(c.ebx + 0xC8u);  // 0001E4DF mov ecx, [ebx+0xC8]
        Push(c, c.ecx);  // 0001E4E5 push ecx
        CallAt(c, 0x00023180, 0x0001E4EB);  // 0001E4E6 call 0x00023180
        LoadSS(c, 0, R32(0x83EB20u));  // 0001E4EB movss xmm0, dword ptr [0x0083EB20]
        W32(c.eax, c.xmm[0].u[0]);  // 0001E4F3 movss [eax], xmm0
    }
    c.eax = R32(c.edi + 0x68u);  // 0001E4F7 mov eax, [edi+0x68]
    c.edx = c.esp + 0x20u;  // 0001E4FA lea edx, [esp+0x20]
    Push(c, c.edx);  // 0001E4FE push edx
    Push(c, c.eax);  // 0001E4FF push eax
    c.ecx = c.esp + 0x88u;  // 0001E500 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 0001E507 push ecx
    c.ecx = R32(c.ebx + 0xC8u);  // 0001E508 mov ecx, [ebx+0xC8]
    CallAt(c, 0x000879A0, 0x0001E513);  // 0001E50E call 0x000879A0
    c.edx = c.esp + 0x80u;  // 0001E513 lea edx, [esp+0x80]
    Push(c, c.edx);  // 0001E51A push edx
    c.ecx = c.esp + 0x24u;  // 0001E51B lea ecx, [esp+0x24]
    CallAt(c, 0x00086E50, 0x0001E524);  // 0001E51F call 0x00086E50
    c.ecx = c.esp + 0x80u;  // 0001E524 lea ecx, [esp+0x80]
    CallAt(c, 0x00086DA0, 0x0001E530);  // 0001E52B call 0x00086DA0
    goto loc_0001E53E;  // 0001E530 jmp 0x0001E53E
loc_0001E532:
    c.ecx = c.ecx | 0x84000000u;  // 0001E532 or ecx, 0x84000000
    W32(c.esi + 0x2A4u, c.ecx);  // 0001E538 mov [esi+0x2A4], ecx
loc_0001E53E:
    c.eax = R32(c.edi + 0x38u);  // 0001E53E mov eax, [edi+0x38]
    c.ebx = R32(c.eax + 0x24u);  // 0001E541 mov ebx, [eax+0x24]
    c.eax = c.eax + 0x24u;  // 0001E544 add eax, 0x24
    c.edx = 0u;  // 0001E547 xor edx, edx
    if (c.ebx != 0) goto loc_0001E559;  // 0001E54B jnz 0x0001E559
    c.ecx = c.eax;  // 0001E54D mov ecx, eax
loc_0001E550:
    c.ecx = c.ecx + 0x4u;  // 0001E550 add ecx, 0x04
    c.edx = c.edx + 1u;  // 0001E553 inc edx
    if (R32(c.ecx) == 0x0u) goto loc_0001E550;  // 0001E557 jz 0x0001E550
loc_0001E559:
    c.ecx = R32(c.edi + 0x38u);  // 0001E559 mov ecx, [edi+0x38]
    c.ecx = R32(c.ecx + c.edx * 4 + 0x24u);  // 0001E55C mov ecx, [ecx+edx*4+0x24]
    c.edx = R32(c.ecx + 0x8u);  // 0001E560 mov edx, [ecx+0x08]
    if (c.edx == 0) goto loc_0001E58A;  // 0001E565 jz 0x0001E58A
    c.ecx = 0u;  // 0001E567 xor ecx, ecx
    if (c.ebx != 0) goto loc_0001E57B;  // 0001E56B jnz 0x0001E57B
    // 0001E56D lea ecx, [ecx] (filler)
loc_0001E570:
    c.edx = R32(c.eax + 0x4u);  // 0001E570 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0001E573 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 0001E576 inc ecx
    if (c.edx == 0) goto loc_0001E570;  // 0001E579 jz 0x0001E570
loc_0001E57B:
    c.eax = R32(c.edi + 0x38u);  // 0001E57B mov eax, [edi+0x38]
    c.edx = R32(c.eax + c.ecx * 4 + 0x24u);  // 0001E57E mov edx, [eax+ecx*4+0x24]
    c.eax = R32(c.edx + 0x8u);  // 0001E582 mov eax, [edx+0x08]
    c.eax = R32(c.eax + 0x10u);  // 0001E585 mov eax, [eax+0x10]
    goto loc_0001E58C;  // 0001E588 jmp 0x0001E58C
loc_0001E58A:
    c.eax = 0u;  // 0001E58A xor eax, eax
loc_0001E58C:
    c.ecx = R32(c.esp + 0x24u);  // 0001E58C mov ecx, [esp+0x24]
    c.ebx = R32(c.esp + 0x20u);  // 0001E590 mov ebx, [esp+0x20]
    c.ebx = R32(c.ebx + 0x64u);  // 0001E594 mov ebx, [ebx+0x64]
    c.edx = c.ecx + c.ecx * 4;  // 0001E597 lea edx, [ecx+ecx*4]
    if (c.eax < R32(c.ebx + c.edx * 4)) goto loc_0001E5F6;  // 0001E59D jb 0x0001E5F6
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x58u)));  // 0001E59F mov al, byte ptr [edi+0x58]
    c.ebx = 0u;  // 0001E5A2 xor ebx, ebx
    if ((c.eax & 0xFF) != 0xFFu) {  // 0001E5A6 jz 0x0001E5B6
        c.edx = R32(c.esp + 0x10u);  // 0001E5A8 mov edx, [esp+0x10]
        c.eax = (c.eax & 0xFF);  // 0001E5AC movzx eax, al
        c.eax = c.eax << 6u;  // 0001E5AF shl eax, 0x06
        c.ebx = c.eax + c.edx * 1 + 0x30u;  // 0001E5B2 lea ebx, [eax+edx*1+0x30]
    }
    c.eax = uint32_t(R8(c.edi + 0x60u));  // 0001E5B6 movzx eax, byte ptr [edi+0x60]
    Push(c, c.ecx);  // 0001E5BA push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0001E5BB mov ecx, [esp+0x14]
    c.eax = c.eax << 6u;  // 0001E5BF shl eax, 0x06
    c.edx = c.eax + c.ecx * 1 + 0x30u;  // 0001E5C2 lea edx, [eax+ecx*1+0x30]
    c.ecx = R32(c.esp + 0x24u);  // 0001E5C6 mov ecx, [esp+0x24]
    Push(c, c.edx);  // 0001E5CA push edx
    c.eax = c.esp + 0x28u;  // 0001E5CB lea eax, [esp+0x28]
    Push(c, c.eax);  // 0001E5CF push eax
    CallAt(c, 0x000886F0, 0x0001E5D5);  // 0001E5D0 call 0x000886F0
    if (c.ebx == 0) goto loc_0001E5F6;  // 0001E5D7 jz 0x0001E5F6
    c.ecx = uint32_t(R8(c.edi + 0x60u));  // 0001E5D9 movzx ecx, byte ptr [edi+0x60]
    c.edx = R32(c.esp + 0x10u);  // 0001E5DD mov edx, [esp+0x10]
    c.ecx = c.ecx << 6u;  // 0001E5E1 shl ecx, 0x06
    c.eax = c.ecx + c.edx * 1 + 0x30u;  // 0001E5E4 lea eax, [ecx+edx*1+0x30]
    c.ecx = R32(c.edi + 0x38u);  // 0001E5E8 mov ecx, [edi+0x38]
    Push(c, c.ebx);  // 0001E5EB push ebx
    Push(c, c.eax);  // 0001E5EC push eax
    Push(c, c.ecx);  // 0001E5ED push ecx
    CallAt(c, 0x00242540, 0x0001E5F3);  // 0001E5EE call 0x00242540
loc_0001E5F3:
    c.esp = c.esp + 0xCu;  // 0001E5F3 add esp, 0x0C
loc_0001E5F6:
    c.eax = R32(c.esp + 0x3Cu);  // 0001E5F6 mov eax, [esp+0x3C]
    c.edx = uint32_t(R8(c.edi + 0x2Eu));  // 0001E5FA movzx edx, byte ptr [edi+0x2E]
    c.eax = c.eax + 1u;  // 0001E5FE inc eax
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x3Cu, c.eax);  // 0001E601 mov [esp+0x3C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0001E341;  // 0001E605 jl 0x0001E341
    goto loc_0001E625;  // 0001E60B jmp 0x0001E625
loc_0001E60D:
    c.ecx = R32(c.ebp + 0x8u);  // 0001E60D mov ecx, [ebp+0x08]
    c.eax = R32(c.ecx);  // 0001E610 mov eax, [ecx]
    Push(c, 0x0u);  // 0001E612 push 0x00
    Push(c, c.ebx);  // 0001E614 push ebx
    c.edx = c.esp + 0x28u;  // 0001E615 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0001E619 push edx
    c.edx = R32(c.ebp + 0x10u);  // 0001E61A mov edx, [ebp+0x10]
    Push(c, c.edx);  // 0001E61D push edx
    c.edx = R32(c.ebp + 0xCu);  // 0001E61E mov edx, [ebp+0x0C]
    Push(c, c.edx);  // 0001E621 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0001E625);  // 0001E622 call [eax+0x04]
loc_0001E625:
    c.ebx = 0u;  // 0001E625 xor ebx, ebx
loc_0001E627:
    c.eax = c.esp + 0x90u;  // 0001E627 lea eax, [esp+0x90]
    Push(c, c.eax);  // 0001E62E push eax
    c.ecx = c.esp + 0x24u;  // 0001E62F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0001E633 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0001E634 mov ecx, [esp+0x28]
    CallAt(c, 0x00086D30, 0x0001E63D);  // 0001E638 call 0x00086D30
    c.edx = R32(c.ebp + 0x8u);  // 0001E63D mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x10u);  // 0001E640 mov eax, [edx+0x10]
    c.ecx = R32(c.eax + 0x34u);  // 0001E643 mov ecx, [eax+0x34]
    c.ecx = c.ecx >> 1u;  // 0001E646 shr ecx, 0x01
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0001E648 not cl
    ua = (c.ecx & 0xFF); ub = 0x1u;
    c.ecx = c.esp + 0x90u;  // 0001E64D lea ecx, [esp+0x90]
    if ((ua & ub) != 0) {  // 0001E654 jz 0x0001E9A1
        ua = R32(c.esi + 0x3CCu); ub = c.ebx;
        c.eax = c.esp + 0xF0u;  // 0001E660 lea eax, [esp+0xF0]
        if (ua != ub) {  // 0001E667 jz 0x0001E86A
            CallAt(c, 0x0001CBE0, 0x0001E672);  // 0001E66D call 0x0001CBE0
            c.edi = R32(c.esi + 0x3CCu);  // 0001E672 mov edi, [esi+0x3CC]
            c.xmm[0] = X86Xmm{};  // 0001E678 xorps xmm0, xmm0
            W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0001E67B movss [esp+0x6C], xmm0
            W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0001E681 movss [esp+0x5C], xmm0
            W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0001E687 movss [esp+0x4C], xmm0
            LoadSS(c, 0, R32(0x83EB20u));  // 0001E68D movss xmm0, dword ptr [0x0083EB20]
            W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0001E695 movss [esp+0x7C], xmm0
            LoadSS(c, 0, R32(c.edi + 0x10u));  // 0001E69B movss xmm0, dword ptr [edi+0x10]
            W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0001E6A0 movss [esp+0x40], xmm0
            LoadSS(c, 0, R32(c.edi + 0x14u));  // 0001E6A6 movss xmm0, dword ptr [edi+0x14]
            W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0001E6AB movss [esp+0x44], xmm0
            LoadSS(c, 0, R32(c.edi + 0x18u));  // 0001E6B1 movss xmm0, dword ptr [edi+0x18]
            W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0001E6B6 movss [esp+0x48], xmm0
            LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 0001E6BC movss xmm0, dword ptr [edi+0x1C]
            W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0001E6C1 movss [esp+0x50], xmm0
            LoadSS(c, 0, R32(c.edi + 0x20u));  // 0001E6C7 movss xmm0, dword ptr [edi+0x20]
            W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0001E6CC movss [esp+0x54], xmm0
            LoadSS(c, 0, R32(c.edi + 0x24u));  // 0001E6D2 movss xmm0, dword ptr [edi+0x24]
            W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0001E6D7 movss [esp+0x58], xmm0
            LoadSS(c, 0, R32(c.edi + 0x28u));  // 0001E6DD movss xmm0, dword ptr [edi+0x28]
            W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0001E6E2 movss [esp+0x60], xmm0
            LoadSS(c, 0, R32(c.edi + 0x2Cu));  // 0001E6E8 movss xmm0, dword ptr [edi+0x2C]
            W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0001E6ED movss [esp+0x64], xmm0
            LoadSS(c, 0, R32(c.edi + 0x30u));  // 0001E6F3 movss xmm0, dword ptr [edi+0x30]
            W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0001E6F8 movss [esp+0x68], xmm0
            LoadSS(c, 0, R32(c.edi + 0x34u));  // 0001E6FE movss xmm0, dword ptr [edi+0x34]
            W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0001E703 movss [esp+0x70], xmm0
            LoadSS(c, 0, R32(c.edi + 0x38u));  // 0001E709 movss xmm0, dword ptr [edi+0x38]
            c.edx = c.esp + 0xF0u;  // 0001E70E lea edx, [esp+0xF0]
            Push(c, c.edx);  // 0001E715 push edx
            c.eax = c.esp + 0xB4u;  // 0001E716 lea eax, [esp+0xB4]
            W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0001E71D movss [esp+0x78], xmm0
            LoadSS(c, 0, R32(c.edi + 0x3Cu));  // 0001E723 movss xmm0, dword ptr [edi+0x3C]
            Push(c, c.eax);  // 0001E728 push eax
            c.ecx = c.esp + 0x48u;  // 0001E729 lea ecx, [esp+0x48]
            W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0001E72D movss [esp+0x80], xmm0
            CallAt(c, 0x0001C5B0, 0x0001E73B);  // 0001E736 call 0x0001C5B0
            LoadSS(c, 0, R32(c.esp + 0x40u));  // 0001E73B movss xmm0, dword ptr [esp+0x40]
            W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 0001E741 movss [edi+0x10], xmm0
            c.ecx = R32(c.esi + 0x3CCu);  // 0001E746 mov ecx, [esi+0x3CC]
            LoadSS(c, 0, R32(c.esp + 0x44u));  // 0001E74C movss xmm0, dword ptr [esp+0x44]
            W32(c.ecx + 0x14u, c.xmm[0].u[0]);  // 0001E752 movss [ecx+0x14], xmm0
            c.edx = R32(c.esi + 0x3CCu);  // 0001E757 mov edx, [esi+0x3CC]
            LoadSS(c, 0, R32(c.esp + 0x48u));  // 0001E75D movss xmm0, dword ptr [esp+0x48]
            W32(c.edx + 0x18u, c.xmm[0].u[0]);  // 0001E763 movss [edx+0x18], xmm0
            c.eax = R32(c.esi + 0x3CCu);  // 0001E768 mov eax, [esi+0x3CC]
            LoadSS(c, 0, R32(c.esp + 0x50u));  // 0001E76E movss xmm0, dword ptr [esp+0x50]
            W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 0001E774 movss [eax+0x1C], xmm0
            c.ecx = R32(c.esi + 0x3CCu);  // 0001E779 mov ecx, [esi+0x3CC]
            LoadSS(c, 0, R32(c.esp + 0x54u));  // 0001E77F movss xmm0, dword ptr [esp+0x54]
            W32(c.ecx + 0x20u, c.xmm[0].u[0]);  // 0001E785 movss [ecx+0x20], xmm0
            c.edx = R32(c.esi + 0x3CCu);  // 0001E78A mov edx, [esi+0x3CC]
            LoadSS(c, 0, R32(c.esp + 0x58u));  // 0001E790 movss xmm0, dword ptr [esp+0x58]
            W32(c.edx + 0x24u, c.xmm[0].u[0]);  // 0001E796 movss [edx+0x24], xmm0
            c.eax = R32(c.esi + 0x3CCu);  // 0001E79B mov eax, [esi+0x3CC]
            LoadSS(c, 0, R32(c.esp + 0x60u));  // 0001E7A1 movss xmm0, dword ptr [esp+0x60]
            W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 0001E7A7 movss [eax+0x28], xmm0
            c.ecx = R32(c.esi + 0x3CCu);  // 0001E7AC mov ecx, [esi+0x3CC]
            LoadSS(c, 0, R32(c.esp + 0x64u));  // 0001E7B2 movss xmm0, dword ptr [esp+0x64]
            W32(c.ecx + 0x2Cu, c.xmm[0].u[0]);  // 0001E7B8 movss [ecx+0x2C], xmm0
            c.edx = R32(c.esi + 0x3CCu);  // 0001E7BD mov edx, [esi+0x3CC]
            LoadSS(c, 0, R32(c.esp + 0x68u));  // 0001E7C3 movss xmm0, dword ptr [esp+0x68]
            W32(c.edx + 0x30u, c.xmm[0].u[0]);  // 0001E7C9 movss [edx+0x30], xmm0
            c.eax = R32(c.esi + 0x3CCu);  // 0001E7CE mov eax, [esi+0x3CC]
            LoadSS(c, 0, R32(c.esp + 0x70u));  // 0001E7D4 movss xmm0, dword ptr [esp+0x70]
            W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 0001E7DA movss [eax+0x34], xmm0
            c.ecx = R32(c.esi + 0x3CCu);  // 0001E7DF mov ecx, [esi+0x3CC]
            LoadSS(c, 0, R32(c.esp + 0x74u));  // 0001E7E5 movss xmm0, dword ptr [esp+0x74]
            W32(c.ecx + 0x38u, c.xmm[0].u[0]);  // 0001E7EB movss [ecx+0x38], xmm0
            c.edx = R32(c.esi + 0x3CCu);  // 0001E7F0 mov edx, [esi+0x3CC]
            LoadSS(c, 0, R32(c.esp + 0x78u));  // 0001E7F6 movss xmm0, dword ptr [esp+0x78]
            c.eax = c.esp + 0x40u;  // 0001E7FC lea eax, [esp+0x40]
            Push(c, c.eax);  // 0001E800 push eax
            c.eax = c.esi;  // 0001E801 mov eax, esi
            W32(c.edx + 0x3Cu, c.xmm[0].u[0]);  // 0001E803 movss [edx+0x3C], xmm0
            CallAt(c, 0x002DF3E0, 0x0001E80D);  // 0001E808 call 0x002DF3E0
            c.ecx = R32(c.esi + 0x3CCu);  // 0001E80D mov ecx, [esi+0x3CC]
            c.ecx = c.ecx + 0x10u;  // 0001E813 add ecx, 0x10
            Push(c, c.ecx);  // 0001E816 push ecx
            c.edx = c.esp + 0xB8u;  // 0001E817 lea edx, [esp+0xB8]
            c.eax = c.esp + 0x48u;  // 0001E81E lea eax, [esp+0x48]
            CallAt(c, 0x002954A0, 0x0001E827);  // 0001E822 call 0x002954A0
            LoadSS(c, 0, R32(c.esp + 0xDCu));  // 0001E827 movss xmm0, dword ptr [esp+0xDC]
            W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0001E830 movss [esp+0x38], xmm0
            LoadSS(c, 0, R32(c.esp + 0xE0u));  // 0001E836 movss xmm0, dword ptr [esp+0xE0]
            W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0001E83F movss [esp+0x3C], xmm0
            LoadSS(c, 0, R32(c.esp + 0xE4u));  // 0001E845 movss xmm0, dword ptr [esp+0xE4]
            c.esp = c.esp + 0x8u;  // 0001E84E add esp, 0x08
            c.eax = c.esp + 0x80u;  // 0001E851 lea eax, [esp+0x80]
            c.ecx = c.edx;  // 0001E858 mov ecx, edx
            W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0001E85A movss [esp+0x38], xmm0
            CallAt(c, 0x002A27F0, 0x0001E865);  // 0001E860 call 0x002A27F0
            goto loc_0001E9ED;  // 0001E865 jmp 0x0001E9ED
        }
        CallAt(c, 0x0001CBE0, 0x0001E86F);  // 0001E86A call 0x0001CBE0
        c.edx = c.esp + 0xB0u;  // 0001E86F lea edx, [esp+0xB0]
        Push(c, c.edx);  // 0001E876 push edx
        c.eax = c.esi + 0x150u;  // 0001E877 lea eax, [esi+0x150]
        CallAt(c, 0x002A4610, 0x0001E882);  // 0001E87D call 0x002A4610
        c.xmm[0] = X86Xmm{};  // 0001E882 xorps xmm0, xmm0
        W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0001E885 movss [esp+0x70], xmm0
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0001E88B movss [esp+0x60], xmm0
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0001E891 movss [esp+0x50], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 0001E897 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0001E89F movss [esp+0x80], xmm0
        LoadSS(c, 0, R32(c.esp + 0xB4u));  // 0001E8A8 movss xmm0, dword ptr [esp+0xB4]
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0001E8B1 movss [esp+0x44], xmm0
        LoadSS(c, 0, R32(c.esp + 0xB8u));  // 0001E8B7 movss xmm0, dword ptr [esp+0xB8]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0001E8C0 movss [esp+0x48], xmm0
        LoadSS(c, 0, R32(c.esp + 0xBCu));  // 0001E8C6 movss xmm0, dword ptr [esp+0xBC]
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0001E8CF movss [esp+0x4C], xmm0
        LoadSS(c, 0, R32(c.esp + 0xC0u));  // 0001E8D5 movss xmm0, dword ptr [esp+0xC0]
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0001E8DE movss [esp+0x54], xmm0
        LoadSS(c, 0, R32(c.esp + 0xC4u));  // 0001E8E4 movss xmm0, dword ptr [esp+0xC4]
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0001E8ED movss [esp+0x58], xmm0
        LoadSS(c, 0, R32(c.esp + 0xC8u));  // 0001E8F3 movss xmm0, dword ptr [esp+0xC8]
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0001E8FC movss [esp+0x5C], xmm0
        LoadSS(c, 0, R32(c.esp + 0xCCu));  // 0001E902 movss xmm0, dword ptr [esp+0xCC]
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0001E90B movss [esp+0x64], xmm0
        LoadSS(c, 0, R32(c.esp + 0xD0u));  // 0001E911 movss xmm0, dword ptr [esp+0xD0]
        W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0001E91A movss [esp+0x68], xmm0
        LoadSS(c, 0, R32(c.esp + 0xD4u));  // 0001E920 movss xmm0, dword ptr [esp+0xD4]
        W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0001E929 movss [esp+0x6C], xmm0
        LoadSS(c, 0, R32(c.esi + 0x140u));  // 0001E92F movss xmm0, dword ptr [esi+0x140]
        c.esp = c.esp + 0x4u;  // 0001E937 add esp, 0x04
        c.eax = c.esp + 0x40u;  // 0001E93A lea eax, [esp+0x40]
        W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0001E93E movss [esp+0x70], xmm0
        LoadSS(c, 0, R32(c.esi + 0x144u));  // 0001E944 movss xmm0, dword ptr [esi+0x144]
        Push(c, c.eax);  // 0001E94C push eax
        c.ecx = c.esp + 0xB4u;  // 0001E94D lea ecx, [esp+0xB4]
        W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0001E954 movss [esp+0x78], xmm0
        LoadSS(c, 0, R32(c.esi + 0x148u));  // 0001E95A movss xmm0, dword ptr [esi+0x148]
        Push(c, c.ecx);  // 0001E962 push ecx
        c.ecx = c.esp + 0xF8u;  // 0001E963 lea ecx, [esp+0xF8]
        W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0001E96A movss [esp+0x80], xmm0
        CallAt(c, 0x0001C5B0, 0x0001E978);  // 0001E973 call 0x0001C5B0
        LoadSS(c, 0, R32(c.esp + 0x120u));  // 0001E978 movss xmm0, dword ptr [esp+0x120]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0001E981 movss [esp+0x30], xmm0
        LoadSS(c, 0, R32(c.esp + 0x124u));  // 0001E987 movss xmm0, dword ptr [esp+0x124]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0001E990 movss [esp+0x34], xmm0
        LoadSS(c, 0, R32(c.esp + 0x128u));  // 0001E996 movss xmm0, dword ptr [esp+0x128]
        goto loc_0001E9D4;  // 0001E99F jmp 0x0001E9D4
    }
    c.eax = c.esp + 0xF0u;  // 0001E9A1 lea eax, [esp+0xF0]
    CallAt(c, 0x0001CBE0, 0x0001E9AD);  // 0001E9A8 call 0x0001CBE0
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 0001E9AD movss xmm0, dword ptr [esp+0xA0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0001E9B6 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA4u));  // 0001E9BC movss xmm0, dword ptr [esp+0xA4]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0001E9C5 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA8u));  // 0001E9CB movss xmm0, dword ptr [esp+0xA8]
loc_0001E9D4:
    c.ecx = c.esp + 0xF0u;  // 0001E9D4 lea ecx, [esp+0xF0]
    c.eax = c.esp + 0x80u;  // 0001E9DB lea eax, [esp+0x80]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0001E9E2 movss [esp+0x38], xmm0
    CallAt(c, 0x002A26A0, 0x0001E9ED);  // 0001E9E8 call 0x002A26A0
loc_0001E9ED:
    c.xmm[0] = X86Xmm{};  // 0001E9ED xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0001E9F0 movss xmm1, dword ptr [esp+0x30]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 0001E9F6 movss xmm2, dword ptr [esp+0x34]
    LoadSS(c, 3, R32(c.esp + 0x38u));  // 0001E9FC movss xmm3, dword ptr [esp+0x38]
    W32(c.esi + 0x20u, c.xmm[1].u[0]);  // 0001EA02 movss [esi+0x20], xmm1
    W32(c.esi + 0x24u, c.xmm[2].u[0]);  // 0001EA07 movss [esi+0x24], xmm2
    W32(c.esi + 0x28u, c.xmm[3].u[0]);  // 0001EA0C movss [esi+0x28], xmm3
    W32(c.esi + 0x14u, c.ebx);  // 0001EA11 mov [esi+0x14], ebx
    W32(c.esi + 0x18u, c.ebx);  // 0001EA14 mov [esi+0x18], ebx
    W32(c.esi + 0x1Cu, c.ebx);  // 0001EA17 mov [esi+0x1C], ebx
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 0001EA1A movss [esi+0x34], xmm0
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 0001EA1F movss [esi+0x30], xmm0
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 0001EA24 movss [esi+0x2C], xmm0
    W32(c.esi + 0x140u, c.xmm[1].u[0]);  // 0001EA29 movss [esi+0x140], xmm1
    LoadSS(c, 1, R32(c.esp + 0x80u));  // 0001EA31 movss xmm1, dword ptr [esp+0x80]
    W32(c.esi + 0x144u, c.xmm[2].u[0]);  // 0001EA3A movss [esi+0x144], xmm2
    LoadSS(c, 2, R32(c.esp + 0x84u));  // 0001EA42 movss xmm2, dword ptr [esp+0x84]
    W32(c.esi + 0x148u, c.xmm[3].u[0]);  // 0001EA4B movss [esi+0x148], xmm3
    LoadSS(c, 3, R32(c.esp + 0x88u));  // 0001EA53 movss xmm3, dword ptr [esp+0x88]
    W32(c.esi + 0x44u, c.xmm[1].u[0]);  // 0001EA5C movss [esi+0x44], xmm1
    W32(c.esi + 0x48u, c.xmm[2].u[0]);  // 0001EA61 movss [esi+0x48], xmm2
    W32(c.esi + 0x4Cu, c.xmm[3].u[0]);  // 0001EA66 movss [esi+0x4C], xmm3
    W32(c.esi + 0x38u, c.ebx);  // 0001EA6B mov [esi+0x38], ebx
    W32(c.esi + 0x3Cu, c.ebx);  // 0001EA6E mov [esi+0x3C], ebx
    W32(c.esi + 0x40u, c.ebx);  // 0001EA71 mov [esi+0x40], ebx
    W32(c.esi + 0x58u, c.xmm[0].u[0]);  // 0001EA74 movss [esi+0x58], xmm0
    W32(c.esi + 0x54u, c.xmm[0].u[0]);  // 0001EA79 movss [esi+0x54], xmm0
    W32(c.esi + 0x50u, c.xmm[0].u[0]);  // 0001EA7E movss [esi+0x50], xmm0
    W32(c.esi + 0x150u, c.xmm[1].u[0]);  // 0001EA83 movss [esi+0x150], xmm1
    W32(c.esi + 0x154u, c.xmm[2].u[0]);  // 0001EA8B movss [esi+0x154], xmm2
    c.edi = c.esi;  // 0001EA93 mov edi, esi
    W32(c.esi + 0x158u, c.xmm[3].u[0]);  // 0001EA95 movss [esi+0x158], xmm3
    CallAt(c, 0x002D7FE0, 0x0001EAA2);  // 0001EA9D call 0x002D7FE0
    c.edx = R32(c.ebp + 0x8u);  // 0001EAA2 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x10u);  // 0001EAA5 mov eax, [edx+0x10]
    c.ecx = R32(c.eax + 0x34u);  // 0001EAA8 mov ecx, [eax+0x34]
    c.ecx = c.ecx >> 1u;  // 0001EAAB shr ecx, 0x01
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0001EAAD not cl
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_0001EAD4;  // 0001EAB2 jz 0x0001EAD4
    c.eax = R32(c.esi + 0x3D0u);  // 0001EAB4 mov eax, [esi+0x3D0]
    if (c.eax == c.ebx) goto loc_0001EAD4;  // 0001EABC jz 0x0001EAD4
    // 0001EABE mov edi, edi (filler)
loc_0001EAC0:
    c.edx = R32(c.eax + 0x3CCu);  // 0001EAC0 mov edx, [eax+0x3CC]
    c.edi = R32(c.edx + 0x4u);  // 0001EAC6 mov edi, [edx+0x04]
    CallAt(c, 0x002E6490, 0x0001EACE);  // 0001EAC9 call 0x002E6490
    ua = c.edi; ub = c.ebx;
    c.eax = c.edi;  // 0001EAD0 mov eax, edi
    if (ua != ub) goto loc_0001EAC0;  // 0001EAD2 jnz 0x0001EAC0
loc_0001EAD4:
    c.eax = R32(c.esp + 0x18u);  // 0001EAD4 mov eax, [esp+0x18]
    c.eax = R32(c.eax + 0x30u);  // 0001EAD8 mov eax, [eax+0x30]
    c.edi = c.eax + 0x4u;  // 0001EADB lea edi, [eax+0x04]
    if (R32(c.edi) == c.ebx) goto loc_0001EB0E;  // 0001EAE0 jz 0x0001EB0E
loc_0001EAE2:
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 0001EAE2 movss xmm0, dword ptr [ebp+0x0C]
    if (!(c.xmm[0].f[0] >= F(c.edi + 0x4u))) goto loc_0001EB04;  // 0001EAEB jb 0x0001EB04
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 0001EAED movss xmm0, dword ptr [edi+0x04]
    if (!(c.xmm[0].f[0] >= F(c.ebp + 0x10u))) goto loc_0001EB04;  // 0001EAF6 jb 0x0001EB04
    Push(c, c.ecx);  // 0001EAF8 push ecx
    c.ecx = R32(c.edi);  // 0001EAF9 mov ecx, [edi]
    c.eax = c.esp;  // 0001EAFB mov eax, esp
    W32(c.eax, c.ecx);  // 0001EAFD mov [eax], ecx
    CallAt(c, 0x002B75C0, 0x0001EB04);  // 0001EAFF call 0x002B75C0
loc_0001EB04:
    c.eax = R32(c.edi + 0xCu);  // 0001EB04 mov eax, [edi+0x0C]
    c.edi = c.edi + 0xCu;  // 0001EB07 add edi, 0x0C
    if (c.eax != c.ebx) goto loc_0001EAE2;  // 0001EB0C jnz 0x0001EAE2
loc_0001EB0E:
    c.ecx = c.esp + 0x20u;  // 0001EB0E lea ecx, [esp+0x20]
    CallAt(c, 0x00086DA0, 0x0001EB17);  // 0001EB12 call 0x00086DA0
    SetLow8(c.edx, uint32_t(R8(c.esp + 0xFu)));  // 0001EB17 mov dl, byte ptr [esp+0x0F]
    W8(0x95F5D1u, uint8_t(0x0u));  // 0001EB1B mov byte ptr [0x0095F5D1], 0x00
    W8(0x95F5D0u, uint8_t((c.edx & 0xFF)));  // 0001EB22 mov byte ptr [0x0095F5D0], dl
loc_0001EB28:
    c.edi = Pop(c);  // 0001EB28 pop edi
    c.esi = Pop(c);  // 0001EB29 pop esi
    c.ebx = Pop(c);  // 0001EB2A pop ebx
    c.esp = c.ebp;  // 0001EB2B mov esp, ebp
    c.ebp = Pop(c);  // 0001EB2D pop ebp
    return Ret(c, 0x14);  // 0001EB2E ret 0x14
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0001E150) { decomp::AnimScript_Update(ctx); }
