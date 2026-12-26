// script / g_script, agent 2 round 52: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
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

// BroScr_WaitAiInVolumeKilled (001A81B0): (a spawn volume, the spawner array) script thread: a script_origin counts the axis AI touching the volume (a death thread BroScr_DecrementAiSizeOnDeath on each), waits for its 0xDDC0D6B6 notify, and goes on until no spawner is left with enough alive; then the origin is deleted
void BroScr_WaitAiInVolumeKilled(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001A81B0 push 0xFFFFFFFF
    Push(c, 0x3706A2u);  // 001A81B2 push 0x3706A2
    c.eax = R32(c.fs_base);  // 001A81B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001A81BD push eax
    W32(c.fs_base, c.esp);  // 001A81BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 001A81C5 sub esp, 0x2C
    Push(c, c.ebx);  // 001A81C8 push ebx
    Push(c, c.ebp);  // 001A81C9 push ebp
    Push(c, c.esi);  // 001A81CA push esi
    Push(c, c.edi);  // 001A81CB push edi
    c.edi = 0u;  // 001A81CC xor edi, edi
    Push(c, 0x83AB88u);  // 001A81CE push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 001A81D3 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edi);  // 001A81D7 mov [esp+0x48], edi
    CallAt(c, 0x0011EB50, 0x001A81E0);  // 001A81DB call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 001A81E0 xorps xmm0, xmm0
    Push(c, c.edi);  // 001A81E3 push edi
    c.eax = c.esp + 0x34u;  // 001A81E4 lea eax, [esp+0x34]
    Push(c, c.eax);  // 001A81E8 push eax
    c.ecx = c.esp + 0x18u;  // 001A81E9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 001A81ED push ecx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 001A81EE mov byte ptr [esp+0x50], 0x01
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001A81F3 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001A81F9 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001A81FF movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222F0u), 0x001A820B);  // 001A8205 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 001A820B add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 001A820E lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 001A8212 mov [esp+0x18], eax
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 001A8216 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x001A8220);  // 001A821B call 0x0011D640
    c.ebp = R32(c.esp + 0x54u);  // 001A8220 mov ebp, [esp+0x54]
    goto loc_001A8230;  // 001A8224 jmp 0x001A8230
loc_001A8226:
    c.edi = 0u;  // 001A8226 xor edi, edi
    goto loc_001A8230;  // 001A8228 jmp 0x001A8230
loc_001A8230:
    W32(c.esp + 0x24u, c.edi);  // 001A8230 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 001A8234 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 001A8238 mov [esp+0x2C], edi
    c.esi = 0u;  // 001A823C xor esi, esi
    W32(c.esp + 0x30u, c.esi);  // 001A823E mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.edi);  // 001A8242 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 001A8246 mov [esp+0x38], edi
    c.edx = c.esp + 0x50u;  // 001A824A lea edx, [esp+0x50]
    Push(c, c.edx);  // 001A824E push edx
    c.eax = c.esp + 0x28u;  // 001A824F lea eax, [esp+0x28]
    Push(c, c.eax);  // 001A8253 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 001A8254 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9223D0u), 0x001A825F);  // 001A8259 call [0x009223D0]
    c.ecx = R32(c.esp + 0x34u);  // 001A825F mov ecx, [esp+0x34]
    c.eax = 0u;  // 001A8263 xor eax, eax
    c.esp = c.esp + 0x8u;  // 001A8265 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 001A826A setnle al
    if (c.eax == c.edi) goto loc_001A8532;  // 001A826F jz 0x001A8532
    c.esi = 0x1u;  // 001A8275 mov esi, 0x01
    c.ebx = c.ebx;  // 001A827A lea ebx, [ebx]
loc_001A8280:
    c.ebx = c.esi - 0x1u;  // 001A8280 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 001A8285 jnb 0x001A8290
        c.ecx = R32(c.esp + 0x24u);  // 001A8287 mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 001A828B lea eax, [edi+ecx*1]
        goto loc_001A82A4;  // 001A828E jmp 0x001A82A4
    }
    c.edx = c.esi + 0x3u;  // 001A8290 lea edx, [esi+0x03]
    Push(c, c.edx);  // 001A8293 push edx
    Push(c, c.esi);  // 001A8294 push esi
    c.ecx = c.esp + 0x2Cu;  // 001A8295 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x001A829E);  // 001A8299 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 001A829E mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 001A82A2 add eax, edi
loc_001A82A4:
    c.ecx = R32(c.esp + 0x4Cu);  // 001A82A4 mov ecx, [esp+0x4C]
    c.eax = R32(c.eax);  // 001A82A8 mov eax, [eax]
    Push(c, c.ecx);  // 001A82AA push ecx
    Push(c, c.eax);  // 001A82AB push eax
    CallAt(c, R32(0x922530u), 0x001A82B2);  // 001A82AC call [0x00922530]
    c.esp = c.esp + 0x8u;  // 001A82B2 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001A82E7;  // 001A82B7 jz 0x001A82E7
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 001A82BD jnb 0x001A82C8
        c.edx = R32(c.esp + 0x24u);  // 001A82BF mov edx, [esp+0x24]
        c.eax = c.edi + c.edx * 1;  // 001A82C3 lea eax, [edi+edx*1]
        goto loc_001A82DD;  // 001A82C6 jmp 0x001A82DD
    }
    c.eax = c.esi + 0x3u;  // 001A82C8 lea eax, [esi+0x03]
    Push(c, c.eax);  // 001A82CB push eax
    Push(c, c.esi);  // 001A82CC push esi
    c.ecx = c.esp + 0x2Cu;  // 001A82CD lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x001A82D6);  // 001A82D1 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 001A82D6 mov ecx, [esp+0x24]
    c.eax = c.edi + c.ecx * 1;  // 001A82DA lea eax, [edi+ecx*1]
loc_001A82DD:
    Push(c, c.eax);  // 001A82DD push eax
    c.ecx = c.esp + 0x34u;  // 001A82DE lea ecx, [esp+0x34]
    CallAt(c, 0x00015B50, 0x001A82E7);  // 001A82E2 call 0x00015B50
loc_001A82E7:
    c.ecx = R32(c.esp + 0x2Cu);  // 001A82E7 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 001A82EB inc esi
    c.eax = 0u;  // 001A82EC xor eax, eax
    c.edi = c.edi + 0x4u;  // 001A82EE add edi, 0x04
    c.edx = c.esi - 0x1u;  // 001A82F1 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 001A82F6 setl al
    if (c.eax != 0) goto loc_001A8280;  // 001A82FB jnz 0x001A8280
    c.edi = R32(c.esp + 0x38u);  // 001A82FD mov edi, [esp+0x38]
    if (int32_t(c.edi) <= 0) goto loc_001A852C;  // 001A8303 jle 0x001A852C
    c.ebx = R32(c.esp + 0x18u);  // 001A8309 mov ebx, [esp+0x18]
    Push(c, c.ebx);  // 001A830D push ebx
    CallAt(c, 0x0011DB20, 0x001A8313);  // 001A830E call 0x0011DB20
    c.esi = c.eax;  // 001A8313 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A8315 add esp, 0x04
    if (c.esi == 0) {  // 001A831A jnz 0x001A8321
        c.esi = 0x922E94u;  // 001A831C mov esi, 0x922E94
    }
    Push(c, 0x97C82B3Du);  // 001A8321 push 0x97C82B3D
    c.ecx = c.esi;  // 001A8326 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A832D);  // 001A8328 call 0x0011DB70
    if (c.eax == 0) {  // 001A832F jnz 0x001A8343
        c.eax = R32(0x922EC0u);  // 001A8331 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A8336 push eax
        Push(c, 0x97C82B3Du);  // 001A8337 push 0x97C82B3D
        c.ecx = c.esi;  // 001A833C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A8343);  // 001A833E call 0x0011EA10
    }
    W32(c.eax, c.edi);  // 001A8343 mov [eax], edi
    c.eax = 0u;  // 001A8345 xor eax, eax
    c.esi = 0u;  // 001A8347 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 001A834B setnle al
    if (c.eax == 0) goto loc_001A83C1;  // 001A8350 jz 0x001A83C1
loc_001A8352:
    if (c.esi >= c.edi) {  // 001A8354 jb 0x001A836B
        c.eax = c.esi + 0x1u;  // 001A8356 lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 001A8359 lea edx, [eax+0x03]
        Push(c, c.edx);  // 001A835C push edx
        Push(c, c.eax);  // 001A835D push eax
        c.ecx = c.esp + 0x38u;  // 001A835E lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x001A8367);  // 001A8362 call 0x00015A90
        c.edi = R32(c.esp + 0x38u);  // 001A8367 mov edi, [esp+0x38]
    }
    c.eax = R32(c.esp + 0x30u);  // 001A836B mov eax, [esp+0x30]
    c.ecx = c.eax + c.esi * 4;  // 001A836F lea ecx, [eax+esi*4]
    Push(c, 0x10u);  // 001A8372 push 0x10
    W32(c.esp + 0x18u, c.ecx);  // 001A8374 mov [esp+0x18], ecx
    CallAt(c, R32(0x922928u), 0x001A837E);  // 001A8378 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001A837E add esp, 0x04
    if (c.eax != 0) {  // 001A8383 jz 0x001A83A0
        c.edx = R32(c.esp + 0x14u);  // 001A8385 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A28u);  // 001A8389 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x19BAB0u);  // 001A838F mov dword ptr [eax+0x04], 0x19BAB0
        W32(c.eax + 0x8u, c.ebx);  // 001A8396 mov [eax+0x08], ebx
        c.ecx = R32(c.edx);  // 001A8399 mov ecx, [edx]
        W32(c.eax + 0xCu, c.ecx);  // 001A839B mov [eax+0x0C], ecx
        goto loc_001A83A2;  // 001A839E jmp 0x001A83A2
    }
    c.eax = 0u;  // 001A83A0 xor eax, eax
loc_001A83A2:
    Push(c, 0x0u);  // 001A83A2 push 0x00
    Push(c, c.eax);  // 001A83A4 push eax
    Push(c, c.ebx);  // 001A83A5 push ebx
    Push(c, 0x0u);  // 001A83A6 push 0x00
    Push(c, 0x0u);  // 001A83A8 push 0x00
    Push(c, 0x0u);  // 001A83AA push 0x00
    CallAt(c, R32(0x92216Cu), 0x001A83B2);  // 001A83AC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001A83B2 add esp, 0x18
    c.esi = c.esi + 1u;  // 001A83B5 inc esi
    c.eax = 0u;  // 001A83B6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 001A83BA setl al
    if (c.eax != 0) goto loc_001A8352;  // 001A83BF jnz 0x001A8352
loc_001A83C1:
    c.eax = 0xDDC0D6B6u;  // 001A83C1 mov eax, 0xDDC0D6B6
    Push(c, c.eax);  // 001A83C6 push eax
    Push(c, c.ecx);  // 001A83C7 push ecx
    c.eax = c.esp;  // 001A83C8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001A83CA mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 001A83CE mov [eax], ebx
    CallAt(c, 0x0011E570, 0x001A83D5);  // 001A83D0 call 0x0011E570
    c.eax = R32(c.ebp + 0x4u);  // 001A83D5 mov eax, [ebp+0x04]
    c.esp = c.esp + 0x8u;  // 001A83D8 add esp, 0x08
    if (c.eax == 0) goto loc_001A84F7;  // 001A83DD jz 0x001A84F7
loc_001A83E3:
    c.eax = R32(c.ebp + 0x8u);  // 001A83E3 mov eax, [ebp+0x08]
    c.ecx = 0u;  // 001A83E6 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001A83EA setnle cl
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 001A83ED mov byte ptr [esp+0x10], 0x01
    if (c.ecx == 0) goto loc_001A84F7;  // 001A83F4 jz 0x001A84F7
    c.edi = 0u;  // 001A83FA xor edi, edi
    c.esi = 0x1u;  // 001A83FC mov esi, 0x01
loc_001A8401:
    c.ebx = c.esi - 0x1u;  // 001A8401 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 001A8406 jb 0x001A8414
        c.edx = c.esi + 0x3u;  // 001A8408 lea edx, [esi+0x03]
        Push(c, c.edx);  // 001A840B push edx
        Push(c, c.esi);  // 001A840C push esi
        c.ecx = c.ebp;  // 001A840D mov ecx, ebp
        CallAt(c, 0x00015A90, 0x001A8414);  // 001A840F call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 001A8414 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 001A8417 add eax, edi
    c.eax = R32(c.eax);  // 001A8419 mov eax, [eax]
    Push(c, c.eax);  // 001A841B push eax
    CallAt(c, R32(0x922214u), 0x001A8422);  // 001A841C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A8422 add esp, 0x04
    if (c.eax == 0) goto loc_001A84C4;  // 001A8427 jz 0x001A84C4
    if (c.ebx >= R32(c.ebp + 0x8u)) {  // 001A8430 jb 0x001A843E
        c.ecx = c.esi + 0x3u;  // 001A8432 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 001A8435 push ecx
        Push(c, c.esi);  // 001A8436 push esi
        c.ecx = c.ebp;  // 001A8437 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x001A843E);  // 001A8439 call 0x00015A90
    }
    c.ecx = R32(c.ebp);  // 001A843E mov ecx, [ebp]
    c.edx = c.esp + 0x1Cu;  // 001A8441 lea edx, [esp+0x1C]
    c.ecx = c.ecx + c.edi;  // 001A8445 add ecx, edi
    Push(c, c.edx);  // 001A8447 push edx
    CallAt(c, 0x00119DE0, 0x001A844D);  // 001A8448 call 0x00119DE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x1Cu;  // 001A8450 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 001A8454 setnz bl
    CallAt(c, 0x0011D640, 0x001A845C);  // 001A8457 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001A84BF;  // 001A845E jz 0x001A84BF
    c.eax = R32(0x9236DCu);  // 001A8460 mov eax, [0x009236DC]
    Push(c, c.eax);  // 001A8465 push eax
    CallAt(c, R32(0x922B90u), 0x001A846C);  // 001A8466 call [0x00922B90]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x64u));  // 001A846C imul eax, eax, 0x64
    c.ecx = R32(0x9236DCu);  // 001A846F mov ecx, [0x009236DC]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001A8475 cvtsi2ss xmm0, eax
    Push(c, c.ecx);  // 001A8479 push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001A847A movss [esp+0x28], xmm0
    CallAt(c, R32(0x922C30u), 0x001A8486);  // 001A8480 call [0x00922C30]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 001A8486 movss xmm0, dword ptr [esp+0x28]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 001A848C cvtsi2ss xmm1, eax
    c.esp = c.esp + 0x8u;  // 001A8490 add esp, 0x08
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 001A8493 divss xmm0, xmm1
    if (c.xmm[0].f[0] > F(0x83F048u)) {  // 001A849E jbe 0x001A84A7
        c.eax = 0x1u;  // 001A84A0 mov eax, 0x01
        goto loc_001A84A9;  // 001A84A5 jmp 0x001A84A9
    }
    c.eax = 0u;  // 001A84A7 xor eax, eax
loc_001A84A9:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001A84A9 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001A84B4 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 001A84B8 mov byte ptr [esp+0x10], 0x01
    if (EvenParity(ua & ub)) goto loc_001A84C4;  // 001A84BD jp 0x001A84C4
loc_001A84BF:
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 001A84BF mov byte ptr [esp+0x10], 0x00
loc_001A84C4:
    c.eax = R32(c.ebp + 0x8u);  // 001A84C4 mov eax, [ebp+0x08]
    c.esi = c.esi + 1u;  // 001A84C7 inc esi
    c.ecx = 0u;  // 001A84C8 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 001A84CA add edi, 0x04
    c.edx = c.esi - 0x1u;  // 001A84CD lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 001A84D2 setl cl
    if (c.ecx != 0) goto loc_001A8401;  // 001A84D7 jnz 0x001A8401
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 001A84DD mov al, byte ptr [esp+0x10]
    if ((c.eax & 0xFF) != 0) goto loc_001A84F7;  // 001A84E3 jnz 0x001A84F7
    Push(c, 0x3F800000u);  // 001A84E5 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x001A84EF);  // 001A84EA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001A84EF add esp, 0x04
    goto loc_001A83E3;  // 001A84F2 jmp 0x001A83E3
loc_001A84F7:
    c.eax = R32(c.esp + 0x30u);  // 001A84F7 mov eax, [esp+0x30]
    ua = c.eax;
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 001A84FD mov byte ptr [esp+0x44], 0x02
    if (ua != 0) {  // 001A8502 jz 0x001A850D
        Push(c, c.eax);  // 001A8504 push eax
        CallAt(c, 0x002F5E10, 0x001A850A);  // 001A8505 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001A850A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 001A850D mov eax, [esp+0x24]
    ua = c.eax;
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 001A8513 mov byte ptr [esp+0x44], 0x00
    if (ua == 0) goto loc_001A8226;  // 001A8518 jz 0x001A8226
    Push(c, c.eax);  // 001A851E push eax
    CallAt(c, 0x002F5E10, 0x001A8524);  // 001A851F call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001A8524 add esp, 0x04
    goto loc_001A8226;  // 001A8527 jmp 0x001A8226
loc_001A852C:
    c.esi = R32(c.esp + 0x30u);  // 001A852C mov esi, [esp+0x30]
    c.edi = 0u;  // 001A8530 xor edi, edi
loc_001A8532:
    ua = c.esi; ub = c.edi;
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 001A8534 mov byte ptr [esp+0x44], 0x02
    if (ua != ub) {  // 001A8539 jz 0x001A8544
        Push(c, c.esi);  // 001A853B push esi
        CallAt(c, 0x002F5E10, 0x001A8541);  // 001A853C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001A8541 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 001A8544 mov eax, [esp+0x24]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 001A854A mov byte ptr [esp+0x44], 0x00
    if (ua != ub) {  // 001A854F jz 0x001A855A
        Push(c, c.eax);  // 001A8551 push eax
        CallAt(c, 0x002F5E10, 0x001A8557);  // 001A8552 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001A8557 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 001A855A mov eax, [esp+0x18]
    Push(c, c.eax);  // 001A855E push eax
    CallAt(c, R32(0x922540u), 0x001A8565);  // 001A855F call [0x00922540]
    c.esp = c.esp + 0x4u;  // 001A8565 add esp, 0x04
    c.ecx = c.esp + 0x50u;  // 001A8568 lea ecx, [esp+0x50]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 001A856C mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001A8579);  // 001A8574 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 001A8579 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 001A857D pop edi
    c.esi = Pop(c);  // 001A857E pop esi
    c.ebp = Pop(c);  // 001A857F pop ebp
    W32(c.fs_base, c.ecx);  // 001A8580 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001A8587 pop ebx
    c.esp = c.esp + 0x38u;  // 001A8588 add esp, 0x38
    return Ret(c);  // 001A858B ret
}

// BroScr_Traverse_11 (001AFC40): traverse script: pose stand, movement and alertness fields set, noclip, the climb anim played at a rate that fits the height, note tracks for its time, gravity again and the fields set for the run after it
void BroScr_Traverse_11(X86Context& c) {
    c.eax = R32(c.fs_base);  // 001AFC40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001AFC46 push 0xFFFFFFFF
    Push(c, 0x370B14u);  // 001AFC48 push 0x370B14
    Push(c, c.eax);  // 001AFC4D push eax
    W32(c.fs_base, c.esp);  // 001AFC4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 001AFC55 sub esp, 0x40
    Push(c, c.ebx);  // 001AFC58 push ebx
    Push(c, c.esi);  // 001AFC59 push esi
    c.esi = R32(c.esp + 0x58u);  // 001AFC5A mov esi, [esp+0x58]
    Push(c, c.edi);  // 001AFC5E push edi
    Push(c, c.esi);  // 001AFC5F push esi
    CallAt(c, 0x0011DB20, 0x001AFC65);  // 001AFC60 call 0x0011DB20
    c.edi = c.eax;  // 001AFC65 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AFC67 add esp, 0x04
    if (c.edi == 0) {  // 001AFC6C jnz 0x001AFC73
        c.edi = 0x922E94u;  // 001AFC6E mov edi, 0x922E94
    }
    Push(c, 0x8CB5047Au);  // 001AFC73 push 0x8CB5047A
    c.ecx = c.edi;  // 001AFC78 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AFC7F);  // 001AFC7A call 0x0011DB70
    if (c.eax == 0) {  // 001AFC81 jnz 0x001AFC95
        c.eax = R32(0x922EB4u);  // 001AFC83 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AFC88 push eax
        Push(c, 0x8CB5047Au);  // 001AFC89 push 0x8CB5047A
        c.ecx = c.edi;  // 001AFC8E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AFC95);  // 001AFC90 call 0x0011EA10
    }
    Push(c, c.ecx);  // 001AFC95 push ecx
    W32(c.eax, 0x70B89A4u);  // 001AFC96 mov dword ptr [eax], 0x70B89A4
    c.eax = c.esp;  // 001AFC9C mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 001AFC9E mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 001AFCA2 mov [eax], esi
    CallAt(c, 0x001A2260, 0x001AFCA9);  // 001AFCA4 call 0x001A2260
    Push(c, c.esi);  // 001AFCA9 push esi
    CallAt(c, 0x0011DB20, 0x001AFCAF);  // 001AFCAA call 0x0011DB20
    c.edi = c.eax;  // 001AFCAF mov edi, eax
    c.esp = c.esp + 0x8u;  // 001AFCB1 add esp, 0x08
    if (c.edi == 0) {  // 001AFCB6 jnz 0x001AFCBD
        c.edi = 0x922E94u;  // 001AFCB8 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001AFCBD push 0xCCEE5C1
    c.ecx = c.edi;  // 001AFCC2 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AFCC9);  // 001AFCC4 call 0x0011DB70
    c.ebx = c.eax;  // 001AFCC9 mov ebx, eax
    if (c.ebx == 0) {  // 001AFCCD jnz 0x001AFCE3
        c.eax = R32(0x922EB4u);  // 001AFCCF mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AFCD4 push eax
        Push(c, 0xCCEE5C1u);  // 001AFCD5 push 0xCCEE5C1
        c.ecx = c.edi;  // 001AFCDA mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AFCE1);  // 001AFCDC call 0x0011EA10
        c.ebx = c.eax;  // 001AFCE1 mov ebx, eax
    }
    Push(c, c.esi);  // 001AFCE3 push esi
    CallAt(c, 0x0011DB20, 0x001AFCE9);  // 001AFCE4 call 0x0011DB20
    c.edi = c.eax;  // 001AFCE9 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AFCEB add esp, 0x04
    if (c.edi == 0) {  // 001AFCF0 jnz 0x001AFCF7
        c.edi = 0x922E94u;  // 001AFCF2 mov edi, 0x922E94
    }
    Push(c, 0xCA29C7Fu);  // 001AFCF7 push 0xCA29C7F
    c.ecx = c.edi;  // 001AFCFC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AFD03);  // 001AFCFE call 0x0011DB70
    if (c.eax == 0) {  // 001AFD05 jnz 0x001AFD19
        c.eax = R32(0x922EB4u);  // 001AFD07 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AFD0C push eax
        Push(c, 0xCA29C7Fu);  // 001AFD0D push 0xCA29C7F
        c.ecx = c.edi;  // 001AFD12 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AFD19);  // 001AFD14 call 0x0011EA10
    }
    c.ecx = R32(c.ebx);  // 001AFD19 mov ecx, [ebx]
    Push(c, c.esi);  // 001AFD1B push esi
    W32(c.eax, c.ecx);  // 001AFD1C mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x001AFD23);  // 001AFD1E call 0x0011DB20
    c.edi = c.eax;  // 001AFD23 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AFD25 add esp, 0x04
    if (c.edi == 0) {  // 001AFD2A jnz 0x001AFD31
        c.edi = 0x922E94u;  // 001AFD2C mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001AFD31 push 0x764918AE
    c.ecx = c.edi;  // 001AFD36 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AFD3D);  // 001AFD38 call 0x0011DB70
    c.ebx = c.eax;  // 001AFD3D mov ebx, eax
    if (c.ebx == 0) {  // 001AFD41 jnz 0x001AFD57
        c.eax = R32(0x922EB4u);  // 001AFD43 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AFD48 push eax
        Push(c, 0x764918AEu);  // 001AFD49 push 0x764918AE
        c.ecx = c.edi;  // 001AFD4E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AFD55);  // 001AFD50 call 0x0011EA10
        c.ebx = c.eax;  // 001AFD55 mov ebx, eax
    }
    Push(c, c.esi);  // 001AFD57 push esi
    CallAt(c, 0x0011DB20, 0x001AFD5D);  // 001AFD58 call 0x0011DB20
    c.edi = c.eax;  // 001AFD5D mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AFD5F add esp, 0x04
    if (c.edi == 0) {  // 001AFD64 jnz 0x001AFD6B
        c.edi = 0x922E94u;  // 001AFD66 mov edi, 0x922E94
    }
    Push(c, 0x7BC62F6Eu);  // 001AFD6B push 0x7BC62F6E
    c.ecx = c.edi;  // 001AFD70 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AFD77);  // 001AFD72 call 0x0011DB70
    if (c.eax == 0) {  // 001AFD79 jnz 0x001AFD8D
        c.eax = R32(0x922EB4u);  // 001AFD7B mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AFD80 push eax
        Push(c, 0x7BC62F6Eu);  // 001AFD81 push 0x7BC62F6E
        c.ecx = c.edi;  // 001AFD86 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AFD8D);  // 001AFD88 call 0x0011EA10
    }
    c.edx = R32(c.ebx);  // 001AFD8D mov edx, [ebx]
    Push(c, 0x7B4E7F7u);  // 001AFD8F push 0x7B4E7F7
    Push(c, c.esi);  // 001AFD94 push esi
    W32(c.eax, c.edx);  // 001AFD95 mov [eax], edx
    CallAt(c, R32(0x922188u), 0x001AFD9D);  // 001AFD97 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001AFD9D add esp, 0x08
    Push(c, 0x83BB08u);  // 001AFDA0 push 0x83BB08
    c.ecx = c.esp + 0x60u;  // 001AFDA5 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x001AFDAE);  // 001AFDA9 call 0x0011EB50
    c.eax = c.esp + 0x5Cu;  // 001AFDAE lea eax, [esp+0x5C]
    Push(c, c.eax);  // 001AFDB2 push eax
    Push(c, c.esi);  // 001AFDB3 push esi
    W32(c.esp + 0x5Cu, 0x0u);  // 001AFDB4 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x922738u), 0x001AFDC2);  // 001AFDBC call [0x00922738]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 001AFDC2 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 001AFDC5 add esp, 0x08
    c.ecx = c.esp + 0x5Cu;  // 001AFDC8 lea ecx, [esp+0x5C]
    W32(c.esp + 0x54u, c.ebx);  // 001AFDCC mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x001AFDD5);  // 001AFDD0 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 001AFDD5 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(0x8CD848u);  // 001AFDDD mov edi, [0x008CD848]
    c.ecx = c.esp + 0x10u;  // 001AFDE3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 001AFDE7 push ecx
    Push(c, c.esi);  // 001AFDE8 push esi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001AFDE9 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001AFDEF movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001AFDF5 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922788u), 0x001AFE01);  // 001AFDFB call [0x00922788]
    c.edx = c.esp + 0x48u;  // 001AFE01 lea edx, [esp+0x48]
    Push(c, c.esi);  // 001AFE05 push esi
    Push(c, c.edx);  // 001AFE06 push edx
    CallAt(c, R32(0x922B20u), 0x001AFE0D);  // 001AFE07 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001AFE0D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001AFE0F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001AFE12 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 001AFE15 movss xmm0, dword ptr [esp+0x28]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 001AFE1B movss xmm1, dword ptr [esp+0x24]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 001AFE21 movss xmm2, dword ptr [esp+0x20]
    W32(c.esp + 0x2Cu, c.ecx);  // 001AFE27 mov [esp+0x2C], ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x2Cu);  // 001AFE2B subss xmm2, [esp+0x2C]
    c.ecx = c.esp + 0x44u;  // 001AFE31 lea ecx, [esp+0x44]
    W32(c.esp + 0x30u, c.edx);  // 001AFE35 mov [esp+0x30], edx
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x30u);  // 001AFE39 subss xmm1, [esp+0x30]
    W32(c.esp + 0x34u, c.eax);  // 001AFE3F mov [esp+0x34], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 001AFE43 subss xmm0, [esp+0x34]
    Push(c, c.ecx);  // 001AFE49 push ecx
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 001AFE4A movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 001AFE50 movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001AFE56 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922270u), 0x001AFE62);  // 001AFE5C call [0x00922270]
    LoadSS(c, 0, R32(0x922EB8u));  // 001AFE62 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x3F800000u);  // 001AFE6A push 0x3F800000
    Push(c, 0x0u);  // 001AFE6F push 0x00
    c.edx = c.esp + 0x44u;  // 001AFE71 lea edx, [esp+0x44]
    Push(c, c.edi);  // 001AFE75 push edi
    FstpF(c, c.esp + 0x7Cu);  // 001AFE76 fstp [esp+0x7C]
    Push(c, c.edx);  // 001AFE7A push edx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 001AFE7B movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001AFE81 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 001AFE87 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922408u), 0x001AFE93);  // 001AFE8D call [0x00922408]
    c.eax = c.esp + 0x4Cu;  // 001AFE93 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 001AFE97 push eax
    CallAt(c, R32(0x922270u), 0x001AFE9E);  // 001AFE98 call [0x00922270]
    Push(c, c.edi);  // 001AFE9E push edi
    FstpF(c, c.esp + 0x38u);  // 001AFE9F fstp [esp+0x38]
    Push(c, c.esi);  // 001AFEA3 push esi
    CallAt(c, R32(0x9225CCu), 0x001AFEAA);  // 001AFEA4 call [0x009225CC]
    x87_push(c, double(F(c.esp + 0x8Cu)));  // 001AFEAA fld [esp+0x8C]
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001AFEB1 fdiv [esp+0x3C]
    Push(c, 0x1u);  // 001AFEB5 push 0x01
    Push(c, 0x3F800000u);  // 001AFEB7 push 0x3F800000
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 001AFEBC fmul st0, st1
    FstpF(c, c.esp + 0x44u);  // 001AFEBE fstp [esp+0x44]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001AFEC2 fstp st0
    c.ecx = R32(0x8CD7DCu);  // 001AFEC4 mov ecx, [0x008CD7DC]
    Push(c, 0x3DCCCCCDu);  // 001AFECA push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001AFECF push 0x3F800000
    Push(c, c.ecx);  // 001AFED4 push ecx
    Push(c, c.edi);  // 001AFED5 push edi
    Push(c, 0x9B80DF77u);  // 001AFED6 push 0x9B80DF77
    Push(c, c.esi);  // 001AFEDB push esi
    CallAt(c, R32(0x9225E4u), 0x001AFEE2);  // 001AFEDC call [0x009225E4]
    c.esp = c.esp + 0x50u;  // 001AFEE2 add esp, 0x50
    Push(c, 0x8263B8u);  // 001AFEE5 push 0x8263B8
    c.ecx = c.esp + 0x60u;  // 001AFEEA lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x001AFEF3);  // 001AFEEE call 0x0011EB50
    c.ecx = c.esp + 0x5Cu;  // 001AFEF3 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011D640, 0x001AFEFC);  // 001AFEF7 call 0x0011D640
    Push(c, c.ecx);  // 001AFEFC push ecx
    c.ecx = c.esp;  // 001AFEFD mov ecx, esp
    W32(c.esp + 0x60u, c.esp);  // 001AFEFF mov [esp+0x60], esp
    Push(c, 0x922E90u);  // 001AFF03 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001AFF0D);  // 001AFF08 call 0x0011D5E0
    c.edx = R32(c.esp + 0x10u);  // 001AFF0D mov edx, [esp+0x10]
    Push(c, 0x0u);  // 001AFF11 push 0x00
    c.eax = 0x9B80DF77u;  // 001AFF13 mov eax, 0x9B80DF77
    Push(c, c.eax);  // 001AFF18 push eax
    Push(c, c.edx);  // 001AFF19 push edx
    Push(c, c.ecx);  // 001AFF1A push ecx
    c.eax = c.esp;  // 001AFF1B mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 001AFF1D mov [esp+0x70], esp
    W32(c.eax, c.esi);  // 001AFF21 mov [eax], esi
    CallAt(c, 0x001AECA0, 0x001AFF28);  // 001AFF23 call 0x001AECA0
    c.esp = c.esp + 0x14u;  // 001AFF28 add esp, 0x14
    Push(c, 0x83AD10u);  // 001AFF2B push 0x83AD10
    c.ecx = c.esp + 0x60u;  // 001AFF30 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x001AFF39);  // 001AFF34 call 0x0011EB50
    c.eax = c.esp + 0x5Cu;  // 001AFF39 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 001AFF3D push eax
    Push(c, c.esi);  // 001AFF3E push esi
    W32(c.esp + 0x5Cu, 0x1u);  // 001AFF3F mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x922738u), 0x001AFF4D);  // 001AFF47 call [0x00922738]
    c.esp = c.esp + 0x8u;  // 001AFF4D add esp, 0x08
    c.ecx = c.esp + 0x5Cu;  // 001AFF50 lea ecx, [esp+0x5C]
    W32(c.esp + 0x54u, c.ebx);  // 001AFF54 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x001AFF5D);  // 001AFF58 call 0x0011D640
    Push(c, c.esi);  // 001AFF5D push esi
    CallAt(c, 0x0011DB20, 0x001AFF63);  // 001AFF5E call 0x0011DB20
    c.edi = c.eax;  // 001AFF63 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AFF65 add esp, 0x04
    if (c.edi == 0) {  // 001AFF6A jnz 0x001AFF71
        c.edi = 0x922E94u;  // 001AFF6C mov edi, 0x922E94
    }
    Push(c, 0xCA29C7Fu);  // 001AFF71 push 0xCA29C7F
    c.ecx = c.edi;  // 001AFF76 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AFF7D);  // 001AFF78 call 0x0011DB70
    c.ebx = c.eax;  // 001AFF7D mov ebx, eax
    if (c.ebx == 0) {  // 001AFF81 jnz 0x001AFF97
        c.eax = R32(0x922EB4u);  // 001AFF83 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AFF88 push eax
        Push(c, 0xCA29C7Fu);  // 001AFF89 push 0xCA29C7F
        c.ecx = c.edi;  // 001AFF8E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AFF95);  // 001AFF90 call 0x0011EA10
        c.ebx = c.eax;  // 001AFF95 mov ebx, eax
    }
    Push(c, c.esi);  // 001AFF97 push esi
    CallAt(c, 0x0011DB20, 0x001AFF9D);  // 001AFF98 call 0x0011DB20
    c.edi = c.eax;  // 001AFF9D mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AFF9F add esp, 0x04
    if (c.edi == 0) {  // 001AFFA4 jnz 0x001AFFAB
        c.edi = 0x922E94u;  // 001AFFA6 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001AFFAB push 0xCCEE5C1
    c.ecx = c.edi;  // 001AFFB0 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AFFB7);  // 001AFFB2 call 0x0011DB70
    if (c.eax == 0) {  // 001AFFB9 jnz 0x001AFFCD
        c.eax = R32(0x922EB4u);  // 001AFFBB mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AFFC0 push eax
        Push(c, 0xCCEE5C1u);  // 001AFFC1 push 0xCCEE5C1
        c.ecx = c.edi;  // 001AFFC6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AFFCD);  // 001AFFC8 call 0x0011EA10
    }
    c.ecx = R32(c.ebx);  // 001AFFCD mov ecx, [ebx]
    Push(c, c.esi);  // 001AFFCF push esi
    W32(c.eax, c.ecx);  // 001AFFD0 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x001AFFD7);  // 001AFFD2 call 0x0011DB20
    c.edi = c.eax;  // 001AFFD7 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AFFD9 add esp, 0x04
    if (c.edi == 0) {  // 001AFFDE jnz 0x001AFFE5
        c.edi = 0x922E94u;  // 001AFFE0 mov edi, 0x922E94
    }
    Push(c, 0x7BC62F6Eu);  // 001AFFE5 push 0x7BC62F6E
    c.ecx = c.edi;  // 001AFFEA mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AFFF1);  // 001AFFEC call 0x0011DB70
    c.ebx = c.eax;  // 001AFFF1 mov ebx, eax
    if (c.ebx == 0) {  // 001AFFF5 jnz 0x001B000B
        c.eax = R32(0x922EB4u);  // 001AFFF7 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AFFFC push eax
        Push(c, 0x7BC62F6Eu);  // 001AFFFD push 0x7BC62F6E
        c.ecx = c.edi;  // 001B0002 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B0009);  // 001B0004 call 0x0011EA10
        c.ebx = c.eax;  // 001B0009 mov ebx, eax
    }
    Push(c, c.esi);  // 001B000B push esi
    CallAt(c, 0x0011DB20, 0x001B0011);  // 001B000C call 0x0011DB20
    c.esi = c.eax;  // 001B0011 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B0013 add esp, 0x04
    if (c.esi == 0) {  // 001B0018 jnz 0x001B001F
        c.esi = 0x922E94u;  // 001B001A mov esi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001B001F push 0x764918AE
    c.ecx = c.esi;  // 001B0024 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B002B);  // 001B0026 call 0x0011DB70
    if (c.eax == 0) {  // 001B002D jnz 0x001B0057
        c.eax = R32(0x922EB4u);  // 001B002F mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B0034 push eax
        Push(c, 0x764918AEu);  // 001B0035 push 0x764918AE
        c.ecx = c.esi;  // 001B003A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B0041);  // 001B003C call 0x0011EA10
        c.edx = R32(c.ebx);  // 001B0041 mov edx, [ebx]
        W32(c.eax, c.edx);  // 001B0043 mov [eax], edx
        c.ecx = R32(c.esp + 0x4Cu);  // 001B0045 mov ecx, [esp+0x4C]
        W32(c.fs_base, c.ecx);  // 001B0049 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 001B0050 pop edi
        c.esi = Pop(c);  // 001B0051 pop esi
        c.ebx = Pop(c);  // 001B0052 pop ebx
        c.esp = c.esp + 0x4Cu;  // 001B0053 add esp, 0x4C
        return Ret(c);  // 001B0056 ret
    }
    c.ecx = R32(c.ebx);  // 001B0057 mov ecx, [ebx]
    c.edi = Pop(c);  // 001B0059 pop edi
    W32(c.eax, c.ecx);  // 001B005A mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 001B005C mov ecx, [esp+0x48]
    c.esi = Pop(c);  // 001B0060 pop esi
    W32(c.fs_base, c.ecx);  // 001B0061 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001B0068 pop ebx
    c.esp = c.esp + 0x4Cu;  // 001B0069 add esp, 0x4C
    return Ret(c);  // 001B006C ret
}

// BroScr_PickWeightedAnim3 (001BA0D0): (three anims with their weights; zeros left out) the weights with a real anim added up and normalised, then a random one picked by weight; the anim, or none when there is none
void BroScr_PickWeightedAnim3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001BA0D0 push 0xFFFFFFFF
    Push(c, 0x370FFEu);  // 001BA0D2 push 0x370FFE
    c.eax = R32(c.fs_base);  // 001BA0D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001BA0DD push eax
    W32(c.fs_base, c.esp);  // 001BA0DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 001BA0E5 sub esp, 0x1C
    Push(c, c.ebp);  // 001BA0E8 push ebp
    c.ebp = 0u;  // 001BA0E9 xor ebp, ebp
    Push(c, c.esi);  // 001BA0EB push esi
    Push(c, c.edi);  // 001BA0EC push edi
    W32(c.esp + 0x1Cu, c.ebp);  // 001BA0ED mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 001BA0F1 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 001BA0F5 mov [esp+0x24], ebp
    W32(c.esp + 0x30u, c.ebp);  // 001BA0F9 mov [esp+0x30], ebp
    W32(c.esp + 0x10u, c.ebp);  // 001BA0FD mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.ebp);  // 001BA101 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 001BA105 mov [esp+0x18], ebp
    Push(c, 0x3u);  // 001BA109 push 0x03
    Push(c, 0x3u);  // 001BA10B push 0x03
    c.ecx = c.esp + 0x24u;  // 001BA10D lea ecx, [esp+0x24]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 001BA111 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0045D480, 0x001BA11B);  // 001BA116 call 0x0045D480
    Push(c, 0x3u);  // 001BA11B push 0x03
    Push(c, 0x3u);  // 001BA11D push 0x03
    c.ecx = c.esp + 0x18u;  // 001BA11F lea ecx, [esp+0x18]
    CallAt(c, 0x0052D530, 0x001BA128);  // 001BA123 call 0x0052D530
    c.esi = R32(c.esp + 0x44u);  // 001BA128 mov esi, [esp+0x44]
    c.edi = 0u;  // 001BA12C xor edi, edi
    ua = c.esi; ub = c.ebp;
    W32(c.esp + 0xCu, c.ebp);  // 001BA130 mov [esp+0x0C], ebp
    if (ua != ub) {  // 001BA134 jz 0x001BA171
        if (R32(c.esp + 0x24u) <= c.ebp) {  // 001BA13A jnbe 0x001BA149
            Push(c, 0x4u);  // 001BA13C push 0x04
            Push(c, 0x1u);  // 001BA13E push 0x01
            c.ecx = c.esp + 0x24u;  // 001BA140 lea ecx, [esp+0x24]
            CallAt(c, 0x0045D480, 0x001BA149);  // 001BA144 call 0x0045D480
        }
        c.eax = R32(c.esp + 0x1Cu);  // 001BA149 mov eax, [esp+0x1C]
        W32(c.eax, c.esi);  // 001BA14D mov [eax], esi
        if (R32(c.esp + 0x18u) <= c.ebp) {  // 001BA153 jnbe 0x001BA162
            Push(c, 0x4u);  // 001BA155 push 0x04
            Push(c, 0x1u);  // 001BA157 push 0x01
            c.ecx = c.esp + 0x18u;  // 001BA159 lea ecx, [esp+0x18]
            CallAt(c, 0x0052D530, 0x001BA162);  // 001BA15D call 0x0052D530
        }
        c.ecx = R32(c.esp + 0x48u);  // 001BA162 mov ecx, [esp+0x48]
        c.edx = R32(c.esp + 0x10u);  // 001BA166 mov edx, [esp+0x10]
        W32(c.edx, c.ecx);  // 001BA16A mov [edx], ecx
        c.edi = 0x1u;  // 001BA16C mov edi, 0x01
    }
    c.esi = R32(c.esp + 0x4Cu);  // 001BA171 mov esi, [esp+0x4C]
    if (c.esi != c.ebp) {  // 001BA177 jz 0x001BA1BE
        if (c.edi >= R32(c.esp + 0x24u)) {  // 001BA17D jb 0x001BA190
            c.ecx = c.edi + 0x4u;  // 001BA17F lea ecx, [edi+0x04]
            Push(c, c.ecx);  // 001BA182 push ecx
            c.edx = c.edi + 0x1u;  // 001BA183 lea edx, [edi+0x01]
            Push(c, c.edx);  // 001BA186 push edx
            c.ecx = c.esp + 0x24u;  // 001BA187 lea ecx, [esp+0x24]
            CallAt(c, 0x0045D480, 0x001BA190);  // 001BA18B call 0x0045D480
        }
        c.eax = R32(c.esp + 0x1Cu);  // 001BA190 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi * 4;  // 001BA194 lea eax, [eax+edi*4]
        W32(c.eax, c.esi);  // 001BA197 mov [eax], esi
        if (c.edi >= R32(c.esp + 0x18u)) {  // 001BA19D jb 0x001BA1B0
            c.edx = c.edi + 0x4u;  // 001BA19F lea edx, [edi+0x04]
            Push(c, c.edx);  // 001BA1A2 push edx
            c.eax = c.edi + 0x1u;  // 001BA1A3 lea eax, [edi+0x01]
            Push(c, c.eax);  // 001BA1A6 push eax
            c.ecx = c.esp + 0x18u;  // 001BA1A7 lea ecx, [esp+0x18]
            CallAt(c, 0x0052D530, 0x001BA1B0);  // 001BA1AB call 0x0052D530
        }
        c.ecx = R32(c.esp + 0x10u);  // 001BA1B0 mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x50u);  // 001BA1B4 mov edx, [esp+0x50]
        c.eax = c.ecx + c.edi * 4;  // 001BA1B8 lea eax, [ecx+edi*4]
        W32(c.eax, c.edx);  // 001BA1BB mov [eax], edx
        c.edi = c.edi + 1u;  // 001BA1BD inc edi
    }
    c.esi = R32(c.esp + 0x54u);  // 001BA1BE mov esi, [esp+0x54]
    if (c.esi != c.ebp) {  // 001BA1C4 jz 0x001BA20B
        if (c.edi >= R32(c.esp + 0x24u)) {  // 001BA1CA jb 0x001BA1DD
            c.ecx = c.edi + 0x4u;  // 001BA1CC lea ecx, [edi+0x04]
            Push(c, c.ecx);  // 001BA1CF push ecx
            c.edx = c.edi + 0x1u;  // 001BA1D0 lea edx, [edi+0x01]
            Push(c, c.edx);  // 001BA1D3 push edx
            c.ecx = c.esp + 0x24u;  // 001BA1D4 lea ecx, [esp+0x24]
            CallAt(c, 0x0045D480, 0x001BA1DD);  // 001BA1D8 call 0x0045D480
        }
        c.eax = R32(c.esp + 0x1Cu);  // 001BA1DD mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi * 4;  // 001BA1E1 lea eax, [eax+edi*4]
        W32(c.eax, c.esi);  // 001BA1E4 mov [eax], esi
        if (c.edi >= R32(c.esp + 0x18u)) {  // 001BA1EA jb 0x001BA1FD
            c.edx = c.edi + 0x4u;  // 001BA1EC lea edx, [edi+0x04]
            Push(c, c.edx);  // 001BA1EF push edx
            c.eax = c.edi + 0x1u;  // 001BA1F0 lea eax, [edi+0x01]
            Push(c, c.eax);  // 001BA1F3 push eax
            c.ecx = c.esp + 0x18u;  // 001BA1F4 lea ecx, [esp+0x18]
            CallAt(c, 0x0052D530, 0x001BA1FD);  // 001BA1F8 call 0x0052D530
        }
        c.ecx = R32(c.esp + 0x10u);  // 001BA1FD mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x58u);  // 001BA201 mov edx, [esp+0x58]
        c.eax = c.ecx + c.edi * 4;  // 001BA205 lea eax, [ecx+edi*4]
        W32(c.eax, c.edx);  // 001BA208 mov [eax], edx
        c.edi = c.edi + 1u;  // 001BA20A inc edi
    }
    Push(c, c.ebx);  // 001BA20B push ebx
    c.ebx = R32(c.esp + 0x40u);  // 001BA20C mov ebx, [esp+0x40]
    if (c.ebx == c.ebp) goto loc_001BA258;  // 001BA212 jz 0x001BA258
    c.eax = 0u;  // 001BA214 xor eax, eax
    c.esi = 0u;  // 001BA216 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 001BA21A setnle al
    if (c.eax == c.ebp) goto loc_001BA258;  // 001BA21F jz 0x001BA258
loc_001BA221:
    if (c.esi < R32(c.esp + 0x28u)) {  // 001BA225 jnb 0x001BA230
        c.eax = R32(c.esp + 0x20u);  // 001BA227 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 001BA22B lea eax, [eax+esi*4]
        goto loc_001BA248;  // 001BA22E jmp 0x001BA248
    }
    c.eax = c.esi + 0x1u;  // 001BA230 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 001BA233 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 001BA236 push ecx
    Push(c, c.eax);  // 001BA237 push eax
    c.ecx = c.esp + 0x28u;  // 001BA238 lea ecx, [esp+0x28]
    CallAt(c, 0x0045D480, 0x001BA241);  // 001BA23C call 0x0045D480
    c.edx = R32(c.esp + 0x20u);  // 001BA241 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 001BA245 lea eax, [edx+esi*4]
loc_001BA248:
    if (R32(c.eax) == c.ebx) goto loc_001BA261;  // 001BA24A jz 0x001BA261
    c.esi = c.esi + 1u;  // 001BA24C inc esi
    c.eax = 0u;  // 001BA24D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 001BA251 setl al
    if (c.eax != c.ebp) goto loc_001BA221;  // 001BA256 jnz 0x001BA221
loc_001BA258:
    c.xmm[0] = X86Xmm{};  // 001BA258 xorps xmm0, xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001BA25B movss [esp+0x44], xmm0
loc_001BA261:
    Push(c, 0x3F800000u);  // 001BA261 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x001BA26C);  // 001BA266 call [0x00922230]
    c.eax = R32(c.esp + 0x48u);  // 001BA26C mov eax, [esp+0x48]
    FstpF(c, c.esp + 0x4Cu);  // 001BA270 fstp [esp+0x4C]
    c.ecx = R32(c.esp + 0x4Cu);  // 001BA274 mov ecx, [esp+0x4C]
    W32(c.esp + 0x48u, c.eax);  // 001BA278 mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 001BA27C movss xmm0, dword ptr [esp+0x48]
    c.esp = c.esp + 0x4u;  // 001BA282 add esp, 0x04
    W32(c.esp + 0x50u, c.ecx);  // 001BA285 mov [esp+0x50], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x50u)) {  // 001BA28E jbe 0x001BA297
        c.eax = 0x1u;  // 001BA290 mov eax, 0x01
        goto loc_001BA299;  // 001BA295 jmp 0x001BA299
    }
    c.eax = 0u;  // 001BA297 xor eax, eax
loc_001BA299:
    c.xmm[0] = X86Xmm{};  // 001BA299 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 001BA29C cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001BA2A3 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001BA2A7 jnp 0x001BA2B2
        W32(c.esp + 0x10u, c.ebx);  // 001BA2A9 mov [esp+0x10], ebx
        goto loc_001BA48B;  // 001BA2AD jmp 0x001BA48B
    }
    c.ebx = 0u;  // 001BA2B2 xor ebx, ebx
    c.esi = 0u;  // 001BA2B4 xor esi, esi
    SetLow8(c.ebx, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 001BA2B8 setnle bl
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001BA2BB movss [esp+0x44], xmm0
    ua = c.ebx; ub = c.ebp;
    W32(c.esp + 0x40u, c.ebx);  // 001BA2C3 mov [esp+0x40], ebx
    if (ua == ub) goto loc_001BA3B5;  // 001BA2C7 jz 0x001BA3B5
    c.ecx = c.ecx;  // 001BA2CD lea ecx, [ecx]
loc_001BA2D0:
    if (c.esi >= R32(c.esp + 0x1Cu)) {  // 001BA2D4 jb 0x001BA2E7
        c.eax = c.esi + 0x1u;  // 001BA2D6 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 001BA2D9 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 001BA2DC push ecx
        Push(c, c.eax);  // 001BA2DD push eax
        c.ecx = c.esp + 0x1Cu;  // 001BA2DE lea ecx, [esp+0x1C]
        CallAt(c, 0x0052D530, 0x001BA2E7);  // 001BA2E2 call 0x0052D530
    }
    c.edx = R32(c.esp + 0x14u);  // 001BA2E7 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x44u);  // 001BA2EB mov ecx, [esp+0x44]
    c.eax = c.edx + c.esi * 4;  // 001BA2EF lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 001BA2F2 mov eax, [eax]
    W32(c.esp + 0x50u, c.eax);  // 001BA2F4 mov [esp+0x50], eax
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 001BA2F8 movss xmm0, dword ptr [esp+0x50]
    c.esi = c.esi + 1u;  // 001BA2FE inc esi
    c.eax = 0u;  // 001BA2FF xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 001BA303 setl al
    W32(c.esp + 0x58u, c.ecx);  // 001BA306 mov [esp+0x58], ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x58u));  // 001BA30A addss xmm0, [esp+0x58]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001BA310 movss [esp+0x44], xmm0
    if (c.eax != c.ebp) goto loc_001BA2D0;  // 001BA318 jnz 0x001BA2D0
    if (c.ebx == c.ebp) goto loc_001BA3B5;  // 001BA31C jz 0x001BA3B5
    LoadSS(c, 1, R32(0x83EB20u));  // 001BA322 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 001BA32A divss xmm1, xmm0
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 001BA32E movss [esp+0x50], xmm1
    c.esi = 0x1u;  // 001BA334 mov esi, 0x01
    c.esp = c.esp;  // 001BA339 lea esp, [esp]
loc_001BA340:
    c.eax = R32(c.esp + 0x1Cu);  // 001BA340 mov eax, [esp+0x1C]
    c.ebx = c.esi - 0x1u;  // 001BA344 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 001BA349 jnb 0x001BA354
        c.edx = R32(c.esp + 0x14u);  // 001BA34B mov edx, [esp+0x14]
        c.eax = c.edx + c.ebp * 1;  // 001BA34F lea eax, [edx+ebp*1]
        goto loc_001BA369;  // 001BA352 jmp 0x001BA369
    }
    c.eax = c.esi + 0x3u;  // 001BA354 lea eax, [esi+0x03]
    Push(c, c.eax);  // 001BA357 push eax
    Push(c, c.esi);  // 001BA358 push esi
    c.ecx = c.esp + 0x1Cu;  // 001BA359 lea ecx, [esp+0x1C]
    CallAt(c, 0x0052D530, 0x001BA362);  // 001BA35D call 0x0052D530
    c.ecx = R32(c.esp + 0x14u);  // 001BA362 mov ecx, [esp+0x14]
    c.eax = c.ecx + c.ebp * 1;  // 001BA366 lea eax, [ecx+ebp*1]
loc_001BA369:
    ua = c.ebx; ub = R32(c.esp + 0x1Cu);
    LoadSS(c, 0, R32(c.eax));  // 001BA36D movss xmm0, dword ptr [eax]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 001BA371 movss [esp+0x58], xmm0
    if (ua >= ub) {  // 001BA377 jb 0x001BA38D
        c.edx = c.esi + 0x3u;  // 001BA379 lea edx, [esi+0x03]
        Push(c, c.edx);  // 001BA37C push edx
        Push(c, c.esi);  // 001BA37D push esi
        c.ecx = c.esp + 0x1Cu;  // 001BA37E lea ecx, [esp+0x1C]
        CallAt(c, 0x0052D530, 0x001BA387);  // 001BA382 call 0x0052D530
        c.eax = R32(c.esp + 0x14u);  // 001BA387 mov eax, [esp+0x14]
        c.eax = c.eax + c.ebp;  // 001BA38B add eax, ebp
    }
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 001BA38D movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x58u));  // 001BA393 mulss xmm0, [esp+0x58]
    c.esi = c.esi + 1u;  // 001BA399 inc esi
    W32(c.eax, c.xmm[0].u[0]);  // 001BA39A movss [eax], xmm0
    c.eax = 0u;  // 001BA39E xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 001BA3A0 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 001BA3A3 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edi)) ? 1u : 0u);  // 001BA3A8 setl al
    if (c.eax != 0) goto loc_001BA340;  // 001BA3AD jnz 0x001BA340
    c.ebx = R32(c.esp + 0x40u);  // 001BA3AF mov ebx, [esp+0x40]
    c.ebp = 0u;  // 001BA3B3 xor ebp, ebp
loc_001BA3B5:
    Push(c, 0x3F800000u);  // 001BA3B5 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x001BA3C0);  // 001BA3BA call [0x00922230]
    c.xmm[0] = X86Xmm{};  // 001BA3C0 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 001BA3C3 add esp, 0x04
    c.esi = 0u;  // 001BA3C6 xor esi, esi
    ua = c.ebx; ub = c.ebp;
    FstpF(c, c.esp + 0x48u);  // 001BA3CA fstp [esp+0x48]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001BA3CE movss [esp+0x44], xmm0
    if (ua == ub) goto loc_001BA48B;  // 001BA3D4 jz 0x001BA48B
    c.edx = R32(c.esp + 0x48u);  // 001BA3DA mov edx, [esp+0x48]
    c.ebx = R32(c.esp + 0x44u);  // 001BA3DE mov ebx, [esp+0x44]
    W32(c.esp + 0x58u, c.edx);  // 001BA3E2 mov [esp+0x58], edx
loc_001BA3E6:
    if (c.esi < R32(c.esp + 0x1Cu)) {  // 001BA3EA jnb 0x001BA3F5
        c.eax = R32(c.esp + 0x14u);  // 001BA3EC mov eax, [esp+0x14]
        c.eax = c.eax + c.esi * 4;  // 001BA3F0 lea eax, [eax+esi*4]
        goto loc_001BA40D;  // 001BA3F3 jmp 0x001BA40D
    }
    c.eax = c.esi + 0x1u;  // 001BA3F5 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 001BA3F8 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 001BA3FB push ecx
    Push(c, c.eax);  // 001BA3FC push eax
    c.ecx = c.esp + 0x1Cu;  // 001BA3FD lea ecx, [esp+0x1C]
    CallAt(c, 0x0052D530, 0x001BA406);  // 001BA401 call 0x0052D530
    c.edx = R32(c.esp + 0x14u);  // 001BA406 mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 001BA40A lea eax, [edx+esi*4]
loc_001BA40D:
    c.eax = R32(c.eax);  // 001BA40D mov eax, [eax]
    W32(c.esp + 0x48u, c.eax);  // 001BA40F mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 001BA413 movss xmm0, dword ptr [esp+0x48]
    W32(c.esp + 0x50u, c.ebx);  // 001BA419 mov [esp+0x50], ebx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x50u));  // 001BA41D addss xmm0, [esp+0x50]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001BA423 movss [esp+0x44], xmm0
    c.ebx = R32(c.esp + 0x44u);  // 001BA429 mov ebx, [esp+0x44]
    W32(c.esp + 0x48u, c.ebx);  // 001BA42D mov [esp+0x48], ebx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 001BA431 movss xmm0, dword ptr [esp+0x48]
    if (c.xmm[0].f[0] > F(c.esp + 0x58u)) {  // 001BA43C jbe 0x001BA445
        c.eax = 0x1u;  // 001BA43E mov eax, 0x01
        goto loc_001BA447;  // 001BA443 jmp 0x001BA447
    }
    c.eax = 0u;  // 001BA445 xor eax, eax
loc_001BA447:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001BA447 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001BA452 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001BA456 jp 0x001BA466
        c.esi = c.esi + 1u;  // 001BA458 inc esi
        c.eax = 0u;  // 001BA459 xor eax, eax
        SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 001BA45D setl al
        if (c.eax != c.ebp) goto loc_001BA3E6;  // 001BA462 jnz 0x001BA3E6
        goto loc_001BA48B;  // 001BA464 jmp 0x001BA48B
    }
    if (c.esi >= R32(c.esp + 0x28u)) {  // 001BA46A jb 0x001BA47D
        c.edx = c.esi + 0x4u;  // 001BA46C lea edx, [esi+0x04]
        Push(c, c.edx);  // 001BA46F push edx
        c.eax = c.esi + 0x1u;  // 001BA470 lea eax, [esi+0x01]
        Push(c, c.eax);  // 001BA473 push eax
        c.ecx = c.esp + 0x28u;  // 001BA474 lea ecx, [esp+0x28]
        CallAt(c, 0x0045D480, 0x001BA47D);  // 001BA478 call 0x0045D480
    }
    c.ecx = R32(c.esp + 0x20u);  // 001BA47D mov ecx, [esp+0x20]
    c.edx = R32(c.ecx + c.esi * 4);  // 001BA481 mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 001BA484 lea eax, [ecx+esi*4]
    W32(c.esp + 0x10u, c.edx);  // 001BA487 mov [esp+0x10], edx
loc_001BA48B:
    c.eax = R32(c.esp + 0x10u);  // 001BA48B mov eax, [esp+0x10]
    c.esi = R32(c.esp + 0x3Cu);  // 001BA48F mov esi, [esp+0x3C]
    W32(c.esi, c.eax);  // 001BA493 mov [esi], eax
    c.eax = R32(c.esp + 0x14u);  // 001BA495 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 001BA49B mov byte ptr [esp+0x34], 0x00
    c.ebx = Pop(c);  // 001BA4A0 pop ebx
    if (ua != ub) {  // 001BA4A1 jz 0x001BA4AC
        Push(c, c.eax);  // 001BA4A3 push eax
        CallAt(c, 0x002F5E10, 0x001BA4A9);  // 001BA4A4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001BA4A9 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x1Cu);  // 001BA4AC mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 001BA4B2 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 001BA4BA jz 0x001BA4C5
        Push(c, c.eax);  // 001BA4BC push eax
        CallAt(c, 0x002F5E10, 0x001BA4C2);  // 001BA4BD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001BA4C2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 001BA4C5 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 001BA4C9 pop edi
    c.eax = c.esi;  // 001BA4CA mov eax, esi
    c.esi = Pop(c);  // 001BA4CC pop esi
    c.ebp = Pop(c);  // 001BA4CD pop ebp
    W32(c.fs_base, c.ecx);  // 001BA4CE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 001BA4D5 add esp, 0x28
    return Ret(c);  // 001BA4D8 ret
}

// BroScr_CornerBehavior (001D6610): the corner cover script's one round: suppressed: grenades or cover moves; else reload, a random stay, turn or rambo attack (BroScr_CoverAttack), by the cover node's yaw and team
void BroScr_CornerBehavior(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001D6610 push 0xFFFFFFFF
    Push(c, 0x3719F0u);  // 001D6612 push 0x3719F0
    c.eax = R32(c.fs_base);  // 001D6617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001D661D push eax
    W32(c.fs_base, c.esp);  // 001D661E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 001D6625 sub esp, 0x0C
    Push(c, c.ebx);  // 001D6628 push ebx
    Push(c, c.ebp);  // 001D6629 push ebp
    Push(c, c.esi);  // 001D662A push esi
    Push(c, c.edi);  // 001D662B push edi
    Push(c, 0x0u);  // 001D662C push 0x00
    Push(c, 0x0u);  // 001D662E push 0x00
    c.eax = c.esp + 0x38u;  // 001D6630 lea eax, [esp+0x38]
    W32(c.esp + 0x18u, 0x0u);  // 001D6634 mov dword ptr [esp+0x18], 0x00
    c.esi = R32(c.esp + 0x34u);  // 001D663C mov esi, [esp+0x34]
    Push(c, c.eax);  // 001D6640 push eax
    Push(c, c.esi);  // 001D6641 push esi
    CallAt(c, R32(0x9226F8u), 0x001D6648);  // 001D6642 call [0x009226F8]
    c.ecx = R32(0x922EFCu);  // 001D6648 mov ecx, [0x00922EFC]
    c.ecx = c.ecx + 0x98u;  // 001D664E add ecx, 0x98
    c.esp = c.esp + 0x10u;  // 001D6654 add esp, 0x10
    Push(c, c.ecx);  // 001D6657 push ecx
    c.ecx = c.esp + 0x18u;  // 001D6658 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5E0, 0x001D6661);  // 001D665C call 0x0011D5E0
    c.ecx = c.esp + 0x14u;  // 001D6661 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x001D666A);  // 001D6665 call 0x0011D640
    Push(c, c.ecx);  // 001D666A push ecx
    c.ecx = c.esp;  // 001D666B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 001D666D mov [esp+0x18], esp
    Push(c, 0x8269BCu);  // 001D6671 push 0x8269BC
    CallAt(c, 0x0011EB50, 0x001D667B);  // 001D6676 call 0x0011EB50
    c.edi = R32(c.esp + 0x44u);  // 001D667B mov edi, [esp+0x44]
    c.edx = R32(c.edi + 0x10u);  // 001D667F mov edx, [edi+0x10]
    LoadSS(c, 0, R32(0x83EB24u));  // 001D6682 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.edx);  // 001D668A push edx
    Push(c, c.ecx);  // 001D668B push ecx
    c.eax = c.esp;  // 001D668C mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001D668E mov [esp+0x4C], esp
    Push(c, c.ecx);  // 001D6692 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001D6693 movss [eax], xmm0
    c.eax = c.esp;  // 001D6697 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 001D6699 mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 001D669D mov [eax], esi
    CallAt(c, 0x00183170, 0x001D66A4);  // 001D669F call 0x00183170
    c.esp = c.esp + 0x4u;  // 001D66A4 add esp, 0x04
    c.ebx = c.edi + 0x30u;  // 001D66A7 lea ebx, [edi+0x30]
    c.ecx = c.esp;  // 001D66AA mov ecx, esp
    c.eax = c.ebx;  // 001D66AC mov eax, ebx
    c.edx = R32(c.eax);  // 001D66AE mov edx, [eax]
    W32(c.ecx, c.edx);  // 001D66B0 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 001D66B2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001D66B5 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 001D66B8 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 001D66BB mov [ecx+0x08], eax
    c.ecx = R32(c.edi + 0xCu);  // 001D66BE mov ecx, [edi+0x0C]
    Push(c, c.ecx);  // 001D66C1 push ecx
    Push(c, c.ecx);  // 001D66C2 push ecx
    c.eax = c.esp;  // 001D66C3 mov eax, esp
    c.edx = c.esp + 0x54u;  // 001D66C5 lea edx, [esp+0x54]
    W32(c.esp + 0x54u, c.esp);  // 001D66C9 mov [esp+0x54], esp
    Push(c, c.edx);  // 001D66CD push edx
    W32(c.eax, c.esi);  // 001D66CE mov [eax], esi
    CallAt(c, 0x001C9FC0, 0x001D66D5);  // 001D66D0 call 0x001C9FC0
    c.eax = R32(c.edi + 0x8u);  // 001D66D5 mov eax, [edi+0x08]
    LoadSS(c, 0, R32(0x83ED2Cu));  // 001D66D8 movss xmm0, dword ptr [0x0083ED2C]
    c.esp = c.esp + 0x18u;  // 001D66E0 add esp, 0x18
    Push(c, c.eax);  // 001D66E3 push eax
    Push(c, c.ecx);  // 001D66E4 push ecx
    c.eax = c.esp;  // 001D66E5 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 001D66E7 mov [esp+0x48], esp
    Push(c, c.ecx);  // 001D66EB push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001D66EC movss [eax], xmm0
    c.eax = c.esp;  // 001D66F0 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001D66F2 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 001D66F6 mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001D66FD);  // 001D66F8 call 0x001C99F0
    c.esp = c.esp + 0x8u;  // 001D66FD add esp, 0x08
    c.eax = c.esp;  // 001D6700 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001D6702 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 001D6706 mov [eax], esi
    CallAt(c, 0x001C98D0, 0x001D670D);  // 001D6708 call 0x001C98D0
    Push(c, c.esi);  // 001D670D push esi
    CallAt(c, 0x0011DB20, 0x001D6713);  // 001D670E call 0x0011DB20
    c.ebp = c.eax;  // 001D6713 mov ebp, eax
    c.esp = c.esp + 0x8u;  // 001D6715 add esp, 0x08
    if (c.ebp == 0) {  // 001D671A jnz 0x001D6721
        c.ebp = 0x922E94u;  // 001D671C mov ebp, 0x922E94
    }
    Push(c, 0x602384D4u);  // 001D6721 push 0x602384D4
    c.ecx = c.ebp;  // 001D6726 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x001D672D);  // 001D6728 call 0x0011DB70
    if (c.eax == 0) {  // 001D672F jnz 0x001D674C
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001D6731 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x40u, uint8_t((c.ecx & 0xFF)));  // 001D6737 mov byte ptr [esp+0x40], cl
        c.edx = R32(c.esp + 0x40u);  // 001D673B mov edx, [esp+0x40]
        Push(c, c.edx);  // 001D673F push edx
        Push(c, 0x602384D4u);  // 001D6740 push 0x602384D4
        c.ecx = c.ebp;  // 001D6745 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x001D674C);  // 001D6747 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 001D674F jz 0x001D678C
        Push(c, c.ecx);  // 001D6751 push ecx
        c.ecx = c.esp;  // 001D6752 mov ecx, esp
        W32(c.esp + 0x30u, c.esp);  // 001D6754 mov [esp+0x30], esp
        Push(c, 0x8269BCu);  // 001D6758 push 0x8269BC
        CallAt(c, 0x0011EB50, 0x001D6762);  // 001D675D call 0x0011EB50
        c.eax = R32(c.edi + 0x10u);  // 001D6762 mov eax, [edi+0x10]
        LoadSS(c, 0, R32(0x83EB20u));  // 001D6765 movss xmm0, dword ptr [0x0083EB20]
        Push(c, c.eax);  // 001D676D push eax
        Push(c, c.ecx);  // 001D676E push ecx
        c.eax = c.esp;  // 001D676F mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 001D6771 mov [esp+0x38], esp
        Push(c, c.ecx);  // 001D6775 push ecx
        W32(c.eax, c.xmm[0].u[0]);  // 001D6776 movss [eax], xmm0
        c.eax = c.esp;  // 001D677A mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 001D677C mov [esp+0x3C], esp
        W32(c.eax, c.esi);  // 001D6780 mov [eax], esi
        CallAt(c, 0x00183170, 0x001D6787);  // 001D6782 call 0x00183170
        goto loc_001D69F4;  // 001D6787 jmp 0x001D69F4
    }
    Push(c, c.esi);  // 001D678C push esi
    c.ebp = 0u;  // 001D678D xor ebp, ebp
    CallAt(c, R32(0x92271Cu), 0x001D6795);  // 001D678F call [0x0092271C]
    c.esp = c.esp + 0x4u;  // 001D6795 add esp, 0x04
    if (c.eax == 0) goto loc_001D6865;  // 001D679A jz 0x001D6865
loc_001D67A0:
    if (c.ebp != 0) {  // 001D67A2 jz 0x001D67C6
        Push(c, c.ecx);  // 001D67A4 push ecx
        c.ecx = c.esp;  // 001D67A5 mov ecx, esp
        W32(c.esp + 0x44u, c.esp);  // 001D67A7 mov [esp+0x44], esp
        Push(c, 0x8269A8u);  // 001D67AB push 0x8269A8
        CallAt(c, 0x0011EB50, 0x001D67B5);  // 001D67B0 call 0x0011EB50
        Push(c, c.ecx);  // 001D67B5 push ecx
        c.eax = c.esp;  // 001D67B6 mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 001D67B8 mov [esp+0x48], esp
        W32(c.eax, c.esi);  // 001D67BC mov [eax], esi
        CallAt(c, 0x001D5F70, 0x001D67C3);  // 001D67BE call 0x001D5F70
        c.esp = c.esp + 0x8u;  // 001D67C3 add esp, 0x08
    }
    Push(c, c.ecx);  // 001D67C6 push ecx
    c.ecx = c.esp;  // 001D67C7 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 001D67C9 mov [esp+0x44], esp
    Push(c, 0x82699Cu);  // 001D67CD push 0x82699C
    c.ebp = 0x1u;  // 001D67D2 mov ebp, 0x01
    CallAt(c, 0x0011EB50, 0x001D67DC);  // 001D67D7 call 0x0011EB50
    Push(c, c.esi);  // 001D67DC push esi
    W32(c.esp + 0x2Cu, 0x0u);  // 001D67DD mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x922D20u), 0x001D67EB);  // 001D67E5 call [0x00922D20]
    c.ecx = R32(c.edi + 0x10u);  // 001D67EB mov ecx, [edi+0x10]
    c.esp = c.esp + 0x4u;  // 001D67EE add esp, 0x04
    Push(c, c.ecx);  // 001D67F1 push ecx
    Push(c, c.ecx);  // 001D67F2 push ecx
    c.ecx = c.esp;  // 001D67F3 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001D67F5 mov [esp+0x4C], esp
    Push(c, c.ecx);  // 001D67F9 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001D67FA cvtsi2ss xmm0, eax
    c.eax = c.esp;  // 001D67FE mov eax, esp
    W32(c.ecx, c.xmm[0].u[0]);  // 001D6800 movss [ecx], xmm0
    W32(c.esp + 0x50u, c.esp);  // 001D6804 mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 001D6808 mov [eax], esi
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 001D680A mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x00183170, 0x001D6817);  // 001D6812 call 0x00183170
    Push(c, c.esi);  // 001D6817 push esi
    CallAt(c, R32(0x922D20u), 0x001D681E);  // 001D6818 call [0x00922D20]
    c.esp = c.esp + 0x14u;  // 001D681E add esp, 0x14
    if (c.eax == 0) goto loc_001D6865;  // 001D6823 jz 0x001D6865
    c.esp = c.esp - 0xCu;  // 001D6825 sub esp, 0x0C
    c.eax = c.esp;  // 001D6828 mov eax, esp
    c.edx = c.ebx;  // 001D682A mov edx, ebx
    c.ecx = R32(c.edx);  // 001D682C mov ecx, [edx]
    W32(c.eax, c.ecx);  // 001D682E mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 001D6830 mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 001D6833 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.ecx);  // 001D6836 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.edx);  // 001D6839 mov [eax+0x08], edx
    c.eax = R32(c.edi + 0xCu);  // 001D683C mov eax, [edi+0x0C]
    Push(c, c.eax);  // 001D683F push eax
    Push(c, c.ecx);  // 001D6840 push ecx
    c.eax = c.esp;  // 001D6841 mov eax, esp
    c.ecx = c.esp + 0x28u;  // 001D6843 lea ecx, [esp+0x28]
    W32(c.esp + 0x54u, c.esp);  // 001D6847 mov [esp+0x54], esp
    Push(c, c.ecx);  // 001D684B push ecx
    W32(c.eax, c.esi);  // 001D684C mov [eax], esi
    CallAt(c, 0x001C9FC0, 0x001D6853);  // 001D684E call 0x001C9FC0
    Push(c, c.esi);  // 001D6853 push esi
    CallAt(c, R32(0x92271Cu), 0x001D685A);  // 001D6854 call [0x0092271C]
    c.esp = c.esp + 0x1Cu;  // 001D685A add esp, 0x1C
    if (c.eax != 0) goto loc_001D67A0;  // 001D685F jnz 0x001D67A0
loc_001D6865:
    Push(c, 0x64u);  // 001D6865 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D686D);  // 001D6867 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001D686D add esp, 0x04
    if (c.ebp == 0) goto loc_001D6903;  // 001D6872 jz 0x001D6903
    c.edx = 0u;  // 001D6878 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x32u)) ? 1u : 0u);  // 001D687D setl dl
    c.eax = c.edx;  // 001D6880 mov eax, edx
    if (c.eax == 0) goto loc_001D6903;  // 001D6884 jz 0x001D6903
    c.eax = R32(c.edi + 0x4u);  // 001D688A mov eax, [edi+0x04]
    if (c.eax == 0) goto loc_001D6903;  // 001D688F jz 0x001D6903
    c.ecx = R32(0x8CD7DCu);  // 001D6891 mov ecx, [0x008CD7DC]
    Push(c, 0x0u);  // 001D6897 push 0x00
    Push(c, 0x3F800000u);  // 001D6899 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001D689E push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D68A3 push 0x3F800000
    Push(c, c.ecx);  // 001D68A8 push ecx
    Push(c, c.eax);  // 001D68A9 push eax
    Push(c, 0x54E3B2B6u);  // 001D68AA push 0x54E3B2B6
    Push(c, c.esi);  // 001D68AF push esi
    CallAt(c, R32(0x9225E4u), 0x001D68B6);  // 001D68B0 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 001D68B6 add esp, 0x1C
    c.ecx = c.esp;  // 001D68B9 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001D68BB mov [esp+0x30], esp
    Push(c, 0x922E90u);  // 001D68BF push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D68C9);  // 001D68C4 call 0x0011D5E0
    Push(c, 0x0u);  // 001D68C9 push 0x00
    c.eax = 0x54E3B2B6u;  // 001D68CB mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 001D68D0 push eax
    Push(c, c.ecx);  // 001D68D1 push ecx
    c.eax = c.esp;  // 001D68D2 mov eax, esp
    c.edx = c.esp + 0x3Cu;  // 001D68D4 lea edx, [esp+0x3C]
    W32(c.esp + 0x50u, c.esp);  // 001D68D8 mov [esp+0x50], esp
    Push(c, c.edx);  // 001D68DC push edx
    W32(c.eax, c.esi);  // 001D68DD mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D68E4);  // 001D68DF call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D68E4 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 001D68E7 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D640, 0x001D68F0);  // 001D68EB call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 001D68F0 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 001D68F4 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 001D68FB pop edi
    c.esi = Pop(c);  // 001D68FC pop esi
    c.ebp = Pop(c);  // 001D68FD pop ebp
    c.ebx = Pop(c);  // 001D68FE pop ebx
    c.esp = c.esp + 0x18u;  // 001D68FF add esp, 0x18
    return Ret(c);  // 001D6902 ret
loc_001D6903:
    Push(c, c.ecx);  // 001D6903 push ecx
    c.eax = c.esp;  // 001D6904 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001D6906 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 001D690A mov [eax], esi
    CallAt(c, 0x00191920, 0x001D6911);  // 001D690C call 0x00191920
    Push(c, 0x64u);  // 001D6911 push 0x64
    c.ebx = c.eax;  // 001D6913 mov ebx, eax
    CallAt(c, R32(0x92222Cu), 0x001D691B);  // 001D6915 call [0x0092222C]
    c.ecx = R32(c.ebx);  // 001D691B mov ecx, [ebx]
    W32(c.esp + 0x48u, c.ecx);  // 001D691D mov [esp+0x48], ecx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 001D6921 movss xmm1, dword ptr [esp+0x48]
    c.esp = c.esp + 0x8u;  // 001D6927 add esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001D692A cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001D6931 jbe 0x001D693A
        c.eax = 0x1u;  // 001D6933 mov eax, 0x01
        goto loc_001D693C;  // 001D6938 jmp 0x001D693C
    }
    c.eax = 0u;  // 001D693A xor eax, eax
loc_001D693C:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001D693C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001D6947 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D6985;  // 001D694B jnp 0x001D6985
    c.eax = R32(c.edi + 0x18u);  // 001D694D mov eax, [edi+0x18]
    if (c.eax == 0) goto loc_001D6985;  // 001D6952 jz 0x001D6985
    c.edx = c.esp + 0x18u;  // 001D6954 lea edx, [esp+0x18]
    Push(c, c.edx);  // 001D6958 push edx
    c.ecx = c.esp + 0x30u;  // 001D6959 lea ecx, [esp+0x30]
    CallAt(c, 0x0011B2D0, 0x001D6962);  // 001D695D call 0x0011B2D0
    c.ecx = 0x1u;  // 001D6962 mov ecx, 0x01
    Push(c, 0x832084u);  // 001D6967 push 0x832084
    Push(c, c.eax);  // 001D696C push eax
    W32(c.esp + 0x2Cu, c.ecx);  // 001D696D mov [esp+0x2C], ecx
    W32(c.esp + 0x18u, c.ecx);  // 001D6971 mov [esp+0x18], ecx
    CallAt(c, 0x0011D7C0, 0x001D697A);  // 001D6975 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001D697A add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001D6985;  // 001D697F jnz 0x001D6985
    SetLow8(c.ebx, 0x1u);  // 001D6981 mov bl, 0x01
    goto loc_001D6987;  // 001D6983 jmp 0x001D6987
loc_001D6985:
    SetLow8(c.ebx, 0u);  // 001D6985 xor bl, bl
loc_001D6987:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x1u;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 001D698C mov dword ptr [esp+0x24], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 001D6994 jz 0x001D699F
        c.ecx = c.esp + 0x18u;  // 001D6996 lea ecx, [esp+0x18]
        CallAt(c, 0x0011D640, 0x001D699F);  // 001D699A call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 001D69A1 jz 0x001D69CF
        c.eax = R32(c.edi + 0x1Cu);  // 001D69A3 mov eax, [edi+0x1C]
        c.ecx = R32(c.edi + 0x18u);  // 001D69A6 mov ecx, [edi+0x18]
        Push(c, c.eax);  // 001D69A9 push eax
        Push(c, c.ecx);  // 001D69AA push ecx
        Push(c, c.ecx);  // 001D69AB push ecx
        c.eax = c.esp;  // 001D69AC mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 001D69AE mov [esp+0x38], esp
        W32(c.eax, c.esi);  // 001D69B2 mov [eax], esi
        CallAt(c, 0x001CCA00, 0x001D69B9);  // 001D69B4 call 0x001CCA00
        c.esp = c.esp + 0xCu;  // 001D69B9 add esp, 0x0C
        c.ecx = R32(c.esp + 0x1Cu);  // 001D69BC mov ecx, [esp+0x1C]
        W32(c.fs_base, c.ecx);  // 001D69C0 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 001D69C7 pop edi
        c.esi = Pop(c);  // 001D69C8 pop esi
        c.ebp = Pop(c);  // 001D69C9 pop ebp
        c.ebx = Pop(c);  // 001D69CA pop ebx
        c.esp = c.esp + 0x18u;  // 001D69CB add esp, 0x18
        return Ret(c);  // 001D69CE ret
    }
    Push(c, c.ecx);  // 001D69CF push ecx
    c.ecx = c.esp;  // 001D69D0 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001D69D2 mov [esp+0x30], esp
    Push(c, 0x82698Cu);  // 001D69D6 push 0x82698C
    CallAt(c, 0x0011EB50, 0x001D69E0);  // 001D69DB call 0x0011EB50
    c.edx = R32(c.esp + 0x40u);  // 001D69E0 mov edx, [esp+0x40]
    Push(c, c.edi);  // 001D69E4 push edi
    Push(c, c.edx);  // 001D69E5 push edx
    Push(c, c.ecx);  // 001D69E6 push ecx
    c.eax = c.esp;  // 001D69E7 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001D69E9 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001D69ED mov [eax], esi
    CallAt(c, 0x001CBC70, 0x001D69F4);  // 001D69EF call 0x001CBC70
loc_001D69F4:
    c.ecx = R32(c.esp + 0x2Cu);  // 001D69F4 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 001D69F8 add esp, 0x10
    c.edi = Pop(c);  // 001D69FB pop edi
    c.esi = Pop(c);  // 001D69FC pop esi
    c.ebp = Pop(c);  // 001D69FD pop ebp
    W32(c.fs_base, c.ecx);  // 001D69FE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001D6A05 pop ebx
    c.esp = c.esp + 0x18u;  // 001D6A06 add esp, 0x18
    return Ret(c);  // 001D6A09 ret
}

// BroScr_ForceShoot (001D5410): the forced shooting script: until its end time (field 0x18cd6af8) waits for a standing stop, then starts BroScr_ForceShootThread and watches it, notifying 0x2cf20de4 at the end
void BroScr_ForceShoot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 001D5410 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001D5416 push 0xFFFFFFFF
    Push(c, 0x371964u);  // 001D5418 push 0x371964
    Push(c, c.eax);  // 001D541D push eax
    W32(c.fs_base, c.esp);  // 001D541E mov fs:[0x00000000], esp
    Push(c, c.ebp);  // 001D5425 push ebp
    Push(c, c.esi);  // 001D5426 push esi
    Push(c, c.edi);  // 001D5427 push edi
    c.ebp = R32(c.esp + 0x20u);  // 001D5428 mov ebp, [esp+0x20]
    Push(c, 0x6730AE8u);  // 001D542C push 0x6730AE8
    Push(c, c.ebp);  // 001D5431 push ebp
    W32(c.esp + 0x1Cu, 0x0u);  // 001D5432 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922188u), 0x001D5440);  // 001D543A call [0x00922188]
    Push(c, 0xCD9E558Bu);  // 001D5440 push 0xCD9E558B
    Push(c, c.ebp);  // 001D5445 push ebp
    CallAt(c, R32(0x922188u), 0x001D544C);  // 001D5446 call [0x00922188]
    c.eax = R32(c.esp + 0x40u);  // 001D544C mov eax, [esp+0x40]
    W32(c.esp + 0x30u, c.eax);  // 001D5450 mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 001D5454 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 001D545A mulss xmm0, [0x0083EB9C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 001D5462 movss [esp+0x30], xmm0
    CallAt(c, R32(0x9223C4u), 0x001D546E);  // 001D5468 call [0x009223C4]
    c.ecx = R32(c.esp + 0x30u);  // 001D546E mov ecx, [esp+0x30]
    W32(c.esp + 0x30u, c.ecx);  // 001D5472 mov [esp+0x30], ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001D5476 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 001D547A addss xmm0, [esp+0x30]
    Push(c, c.ebp);  // 001D5480 push ebp
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 001D5481 movss [esp+0x34], xmm0
    CallAt(c, 0x0011DB20, 0x001D548C);  // 001D5487 call 0x0011DB20
    c.esi = c.eax;  // 001D548C mov esi, eax
    c.esp = c.esp + 0x14u;  // 001D548E add esp, 0x14
    if (c.esi == 0) {  // 001D5493 jnz 0x001D549A
        c.esi = 0x922E94u;  // 001D5495 mov esi, 0x922E94
    }
    Push(c, 0x18CD6AF8u);  // 001D549A push 0x18CD6AF8
    c.ecx = c.esi;  // 001D549F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001D54A6);  // 001D54A1 call 0x0011DB70
    c.ecx = c.eax;  // 001D54A6 mov ecx, eax
    if (c.ecx == 0) {  // 001D54AA jnz 0x001D54C0
        c.eax = R32(0x922EC0u);  // 001D54AC mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001D54B1 push eax
        Push(c, 0x18CD6AF8u);  // 001D54B2 push 0x18CD6AF8
        c.ecx = c.esi;  // 001D54B7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001D54BE);  // 001D54B9 call 0x0011EA10
        c.ecx = c.eax;  // 001D54BE mov ecx, eax
    }
    c.edx = R32(c.esp + 0x20u);  // 001D54C0 mov edx, [esp+0x20]
    W32(c.esp + 0x20u, c.edx);  // 001D54C4 mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001D54C8 movss xmm0, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001D54D5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001D54D9 jnp 0x001D54E3
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001D54DB cvttss2si eax, xmm0
        W32(c.ecx, c.eax);  // 001D54DF mov [ecx], eax
        goto loc_001D54EB;  // 001D54E1 jmp 0x001D54EB
    }
    c.edx = R32(0x922EC0u);  // 001D54E3 mov edx, [0x00922EC0]
    W32(c.ecx, c.edx);  // 001D54E9 mov [ecx], edx
loc_001D54EB:
    c.eax = R32(c.esp + 0x34u);  // 001D54EB mov eax, [esp+0x34]
    if (c.eax == 0) {  // 001D54F1 jnz 0x001D5501
        Push(c, 0x7F63F0u);  // 001D54F3 push 0x7F63F0
        c.ecx = c.esp + 0x38u;  // 001D54F8 lea ecx, [esp+0x38]
        CallAt(c, 0x0011DD20, 0x001D5501);  // 001D54FC call 0x0011DD20
    }
    c.eax = R32(c.esp + 0x38u);  // 001D5501 mov eax, [esp+0x38]
    if (c.eax == R32(0x922EC0u)) {  // 001D550B jnz 0x001D5515
        W32(c.esp + 0x38u, 0x0u);  // 001D550D mov dword ptr [esp+0x38], 0x00
    }
    Push(c, c.ecx);  // 001D5515 push ecx
    W32(c.esp + 0x24u, c.esp);  // 001D5516 mov [esp+0x24], esp
    c.eax = c.esp;  // 001D551A mov eax, esp
    c.ecx = c.esp + 0x24u;  // 001D551C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 001D5520 push ecx
    W32(c.eax, c.ebp);  // 001D5521 mov [eax], ebp
    CallAt(c, 0x001A0F70, 0x001D5528);  // 001D5523 call 0x001A0F70
    c.ecx = R32(c.eax);  // 001D5528 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001D552A add esp, 0x08
    if (c.ecx == 0x36B1A5u) goto loc_001D562E;  // 001D5533 jz 0x001D562E
    Push(c, c.ebp);  // 001D5539 push ebp
    CallAt(c, 0x0011DB20, 0x001D553F);  // 001D553A call 0x0011DB20
    c.esi = c.eax;  // 001D553F mov esi, eax
    c.esp = c.esp + 0x4u;  // 001D5541 add esp, 0x04
    if (c.esi == 0) {  // 001D5546 jnz 0x001D554D
        c.esi = 0x922E94u;  // 001D5548 mov esi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D554D push 0xCCEE5C1
    c.ecx = c.esi;  // 001D5552 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001D5559);  // 001D5554 call 0x0011DB70
    if (c.eax == 0) {  // 001D555B jnz 0x001D556F
        c.eax = R32(0x922EB4u);  // 001D555D mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D5562 push eax
        Push(c, 0xCCEE5C1u);  // 001D5563 push 0xCCEE5C1
        c.ecx = c.esi;  // 001D5568 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001D556F);  // 001D556A call 0x0011EA10
    }
    if (R32(c.eax) == 0x385D90u) goto loc_001D563D;  // 001D5575 jz 0x001D563D
    c.eax = R32(c.esp + 0x40u);  // 001D557B mov eax, [esp+0x40]
    if (c.eax == R32(0x922EC0u)) goto loc_001D562E;  // 001D5585 jz 0x001D562E
    if (c.eax == 0) goto loc_001D562E;  // 001D558D jz 0x001D562E
loc_001D5593:
    Push(c, c.ebp);  // 001D5593 push ebp
    CallAt(c, 0x0011DB20, 0x001D5599);  // 001D5594 call 0x0011DB20
    c.esi = c.eax;  // 001D5599 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001D559B add esp, 0x04
    if (c.esi == 0) {  // 001D55A0 jnz 0x001D55A7
        c.esi = 0x922E94u;  // 001D55A2 mov esi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D55A7 push 0xCCEE5C1
    c.ecx = c.esi;  // 001D55AC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001D55B3);  // 001D55AE call 0x0011DB70
    if (c.eax == 0) {  // 001D55B5 jnz 0x001D55C9
        c.eax = R32(0x922EB4u);  // 001D55B7 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D55BC push eax
        Push(c, 0xCCEE5C1u);  // 001D55BD push 0xCCEE5C1
        c.ecx = c.esi;  // 001D55C2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001D55C9);  // 001D55C4 call 0x0011EA10
    }
    if (R32(c.eax) == 0x385D90u) goto loc_001D563D;  // 001D55CF jz 0x001D563D
    Push(c, 0x3E4CCCCDu);  // 001D55D1 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001D55DB);  // 001D55D6 call 0x0011E4F0
    Push(c, c.ebp);  // 001D55DB push ebp
    CallAt(c, 0x0011DB20, 0x001D55E1);  // 001D55DC call 0x0011DB20
    c.esi = c.eax;  // 001D55E1 mov esi, eax
    c.esp = c.esp + 0x8u;  // 001D55E3 add esp, 0x08
    if (c.esi == 0) {  // 001D55E8 jnz 0x001D55EF
        c.esi = 0x922E94u;  // 001D55EA mov esi, 0x922E94
    }
    Push(c, 0x18CD6AF8u);  // 001D55EF push 0x18CD6AF8
    c.ecx = c.esi;  // 001D55F4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001D55FB);  // 001D55F6 call 0x0011DB70
    c.edi = c.eax;  // 001D55FB mov edi, eax
    if (c.edi == 0) {  // 001D55FF jnz 0x001D5615
        c.eax = R32(0x922EC0u);  // 001D5601 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001D5606 push eax
        Push(c, 0x18CD6AF8u);  // 001D5607 push 0x18CD6AF8
        c.ecx = c.esi;  // 001D560C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001D5613);  // 001D560E call 0x0011EA10
        c.edi = c.eax;  // 001D5613 mov edi, eax
    }
    CallAt(c, R32(0x9223C4u), 0x001D561B);  // 001D5615 call [0x009223C4]
    c.edi = R32(c.edi);  // 001D561B mov edi, [edi]
    c.edx = 0u;  // 001D561D xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 001D5621 setnle dl
    c.eax = c.edx;  // 001D5624 mov eax, edx
    if (c.eax == 0) goto loc_001D5593;  // 001D5628 jz 0x001D5593
loc_001D562E:
    c.esi = R32(c.esp + 0x1Cu);  // 001D562E mov esi, [esp+0x1C]
    W32(c.esi, 0x0u);  // 001D5632 mov dword ptr [esi], 0x00
    goto loc_001D57BD;  // 001D5638 jmp 0x001D57BD
loc_001D563D:
    Push(c, c.ebp);  // 001D563D push ebp
    CallAt(c, R32(0x922DC0u), 0x001D5644);  // 001D563E call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D5644 add esp, 0x04
    if (c.eax == 0x738B1A5u) goto loc_001D562E;  // 001D564C jz 0x001D562E
    Push(c, c.ecx);  // 001D564E push ecx
    c.eax = c.esp;  // 001D564F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001D5651 mov [esp+0x24], esp
    W32(c.eax, c.ebp);  // 001D5655 mov [eax], ebp
    CallAt(c, 0x0018E510, 0x001D565C);  // 001D5657 call 0x0018E510
    c.esi = R32(c.eax);  // 001D565C mov esi, [eax]
    CallAt(c, R32(0x9223C4u), 0x001D5664);  // 001D565E call [0x009223C4]
    c.esi = c.esi - c.eax;  // 001D5664 sub esi, eax
    c.eax = c.esp;  // 001D5666 mov eax, esp
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 001D5668 cvtsi2ss xmm0, esi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001D566C movss [esp+0x24], xmm0
    W32(c.esp + 0x34u, c.esp);  // 001D5672 mov [esp+0x34], esp
    W32(c.eax, c.ebp);  // 001D5676 mov [eax], ebp
    CallAt(c, 0x00191290, 0x001D567D);  // 001D5678 call 0x00191290
    c.esp = c.esp + 0x4u;  // 001D567D add esp, 0x04
    W8(c.eax, uint8_t(0x0u));  // 001D5680 mov byte ptr [eax], 0x00
loc_001D5683:
    c.eax = R32(c.esp + 0x20u);  // 001D5683 mov eax, [esp+0x20]
    c.xmm[1] = X86Xmm{};  // 001D5687 xorps xmm1, xmm1
    W32(c.esp + 0x30u, c.eax);  // 001D568A mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 001D568E movss xmm0, dword ptr [esp+0x30]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 001D5697 jbe 0x001D56A0
        c.eax = 0x1u;  // 001D5699 mov eax, 0x01
        goto loc_001D56A2;  // 001D569E jmp 0x001D56A2
    }
    c.eax = 0u;  // 001D56A0 xor eax, eax
loc_001D56A2:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001D56A2 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001D56A9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D5794;  // 001D56AD jnp 0x001D5794
    c.ecx = c.esp + 0x40u;  // 001D56B3 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001D56B7 push ecx
    c.edx = c.esp + 0x40u;  // 001D56B8 lea edx, [esp+0x40]
    Push(c, c.edx);  // 001D56BC push edx
    c.eax = c.esp + 0x40u;  // 001D56BD lea eax, [esp+0x40]
    Push(c, c.eax);  // 001D56C1 push eax
    c.ecx = c.esp + 0x40u;  // 001D56C2 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001D56C6 push ecx
    c.edx = c.esp + 0x30u;  // 001D56C7 lea edx, [esp+0x30]
    Push(c, c.edx);  // 001D56CB push edx
    c.eax = c.esp + 0x38u;  // 001D56CC lea eax, [esp+0x38]
    Push(c, c.eax);  // 001D56D0 push eax
    Push(c, c.ecx);  // 001D56D1 push ecx
    c.eax = c.esp;  // 001D56D2 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001D56D4 mov [esp+0x4C], esp
    Push(c, 0x1CA420u);  // 001D56D8 push 0x1CA420
    Push(c, 0x0u);  // 001D56DD push 0x00
    Push(c, 0x0u);  // 001D56DF push 0x00
    Push(c, 0x0u);  // 001D56E1 push 0x00
    Push(c, 0x0u);  // 001D56E3 push 0x00
    W32(c.eax, c.ebp);  // 001D56E5 mov [eax], ebp
    CallAt(c, 0x001E4E40, 0x001D56EC);  // 001D56E7 call 0x001E4E40
    c.esp = c.esp + 0x30u;  // 001D56EC add esp, 0x30
loc_001D56F0:
    Push(c, c.ebp);  // 001D56F0 push ebp
    CallAt(c, 0x0011DB20, 0x001D56F6);  // 001D56F1 call 0x0011DB20
    c.esi = c.eax;  // 001D56F6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001D56F8 add esp, 0x04
    if (c.esi == 0) {  // 001D56FD jnz 0x001D5704
        c.esi = 0x922E94u;  // 001D56FF mov esi, 0x922E94
    }
    Push(c, 0x60D7DF22u);  // 001D5704 push 0x60D7DF22
    c.ecx = c.esi;  // 001D5709 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001D5710);  // 001D570B call 0x0011DB70
    if (c.eax == 0) {  // 001D5712 jnz 0x001D5726
        c.eax = R32(0x922EC0u);  // 001D5714 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001D5719 push eax
        Push(c, 0x60D7DF22u);  // 001D571A push 0x60D7DF22
        c.ecx = c.esi;  // 001D571F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001D5726);  // 001D5721 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001D5726 mov eax, [eax]
    Push(c, c.eax);  // 001D5728 push eax
    CallAt(c, R32(0x922190u), 0x001D572F);  // 001D5729 call [0x00922190]
    c.esp = c.esp + 0x4u;  // 001D572F add esp, 0x04
    if ((c.eax & 0xFF) != 0x1u) goto loc_001D57E2;  // 001D5734 jnz 0x001D57E2
    Push(c, 0x3DCCCCCDu);  // 001D573A push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x001D5744);  // 001D573F call 0x0011E4F0
    Push(c, c.ebp);  // 001D5744 push ebp
    CallAt(c, 0x0011DB20, 0x001D574A);  // 001D5745 call 0x0011DB20
    c.esi = c.eax;  // 001D574A mov esi, eax
    c.esp = c.esp + 0x8u;  // 001D574C add esp, 0x08
    if (c.esi == 0) {  // 001D5751 jnz 0x001D5758
        c.esi = 0x922E94u;  // 001D5753 mov esi, 0x922E94
    }
    Push(c, 0x18CD6AF8u);  // 001D5758 push 0x18CD6AF8
    c.ecx = c.esi;  // 001D575D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001D5764);  // 001D575F call 0x0011DB70
    if (c.eax == 0) {  // 001D5766 jnz 0x001D577A
        c.eax = R32(0x922EC0u);  // 001D5768 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001D576D push eax
        Push(c, 0x18CD6AF8u);  // 001D576E push 0x18CD6AF8
        c.ecx = c.esi;  // 001D5773 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001D577A);  // 001D5775 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 001D577A mov esi, [eax]
    CallAt(c, R32(0x9223C4u), 0x001D5782);  // 001D577C call [0x009223C4]
    c.xmm[1] = X86Xmm{};  // 001D5782 xorps xmm1, xmm1
    c.esi = c.esi - c.eax;  // 001D5785 sub esi, eax
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 001D5787 cvtsi2ss xmm0, esi
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_001D56F0;  // 001D578E jb 0x001D56F0
loc_001D5794:
    Push(c, 0x2CF20DE4u);  // 001D5794 push 0x2CF20DE4
    Push(c, c.ebp);  // 001D5799 push ebp
    CallAt(c, R32(0x9221A4u), 0x001D57A0);  // 001D579A call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 001D57A0 add esp, 0x04
    c.eax = c.esp;  // 001D57A3 mov eax, esp
    W32(c.eax, c.ebp);  // 001D57A5 mov [eax], ebp
    W32(c.esp + 0x3Cu, c.esp);  // 001D57A7 mov [esp+0x3C], esp
    CallAt(c, 0x001C0030, 0x001D57B0);  // 001D57AB call 0x001C0030
    c.esi = R32(c.esp + 0x20u);  // 001D57B0 mov esi, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 001D57B4 add esp, 0x04
    W32(c.esi, 0x1u);  // 001D57B7 mov dword ptr [esi], 0x01
loc_001D57BD:
    c.ecx = c.esp + 0x34u;  // 001D57BD lea ecx, [esp+0x34]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 001D57C1 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D57CE);  // 001D57C9 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 001D57CE mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 001D57D2 pop edi
    c.eax = c.esi;  // 001D57D3 mov eax, esi
    c.esi = Pop(c);  // 001D57D5 pop esi
    W32(c.fs_base, c.ecx);  // 001D57D6 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 001D57DD pop ebp
    c.esp = c.esp + 0xCu;  // 001D57DE add esp, 0x0C
    return Ret(c);  // 001D57E1 ret
loc_001D57E2:
    Push(c, c.ecx);  // 001D57E2 push ecx
    c.eax = c.esp;  // 001D57E3 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001D57E5 mov [esp+0x34], esp
    W32(c.eax, c.ebp);  // 001D57E9 mov [eax], ebp
    CallAt(c, 0x0018F550, 0x001D57F0);  // 001D57EB call 0x0018F550
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D57F0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 001D57F2 add esp, 0x04
    ua = (c.ecx & 0xFF); ub = 0x1u;
    Push(c, c.ecx);  // 001D57F8 push ecx
    c.eax = c.esp;  // 001D57F9 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001D57FB mov [esp+0x34], esp
    W32(c.eax, c.ebp);  // 001D57FF mov [eax], ebp
    if (ua == ub) {  // 001D5801 jnz 0x001D5810
        CallAt(c, 0x0018F550, 0x001D5808);  // 001D5803 call 0x0018F550
        c.esp = c.esp + 0x4u;  // 001D5808 add esp, 0x04
        W8(c.eax, uint8_t(0x0u));  // 001D580B mov byte ptr [eax], 0x00
        goto loc_001D5836;  // 001D580E jmp 0x001D5836
    }
    CallAt(c, 0x00198850, 0x001D5815);  // 001D5810 call 0x00198850
    c.ecx = R32(c.eax);  // 001D5815 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D5817 add esp, 0x04
    if (c.ecx != 0x1u) goto loc_001D5836;  // 001D581D jnz 0x001D5836
    c.eax = 0x94D3B23Du;  // 001D581F mov eax, 0x94D3B23D
    Push(c, c.eax);  // 001D5824 push eax
    Push(c, c.ecx);  // 001D5825 push ecx
    c.eax = c.esp;  // 001D5826 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001D5828 mov [esp+0x38], esp
    W32(c.eax, c.ebp);  // 001D582C mov [eax], ebp
    CallAt(c, 0x0011E570, 0x001D5833);  // 001D582E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001D5833 add esp, 0x08
loc_001D5836:
    Push(c, c.ebp);  // 001D5836 push ebp
    CallAt(c, 0x0011DB20, 0x001D583C);  // 001D5837 call 0x0011DB20
    c.esi = c.eax;  // 001D583C mov esi, eax
    c.esp = c.esp + 0x4u;  // 001D583E add esp, 0x04
    if (c.esi == 0) {  // 001D5843 jnz 0x001D584A
        c.esi = 0x922E94u;  // 001D5845 mov esi, 0x922E94
    }
    Push(c, 0x18CD6AF8u);  // 001D584A push 0x18CD6AF8
    c.ecx = c.esi;  // 001D584F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001D5856);  // 001D5851 call 0x0011DB70
    if (c.eax == 0) {  // 001D5858 jnz 0x001D586C
        c.eax = R32(0x922EC0u);  // 001D585A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001D585F push eax
        Push(c, 0x18CD6AF8u);  // 001D5860 push 0x18CD6AF8
        c.ecx = c.esi;  // 001D5865 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001D586C);  // 001D5867 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 001D586C mov esi, [eax]
    CallAt(c, R32(0x9223C4u), 0x001D5874);  // 001D586E call [0x009223C4]
    c.esi = c.esi - c.eax;  // 001D5874 sub esi, eax
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 001D5876 cvtsi2ss xmm0, esi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001D587A movss [esp+0x20], xmm0
    goto loc_001D5683;  // 001D5880 jmp 0x001D5683
}

// BroScr_Mg42AutoTriggerThink (001A4910): an MG42 auto trigger: on trigger, every axis AI and every MG42 with the same script_mg42auto is told auto_ai or set to it, and the flood spawner of the trigger deleted
void BroScr_Mg42AutoTriggerThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001A4910 push 0xFFFFFFFF
    Push(c, 0x3702B1u);  // 001A4912 push 0x3702B1
    c.eax = R32(c.fs_base);  // 001A4917 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001A491D push eax
    W32(c.fs_base, c.esp);  // 001A491E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 001A4925 sub esp, 0x1C
    Push(c, c.ebx);  // 001A4928 push ebx
    Push(c, c.ebp);  // 001A4929 push ebp
    Push(c, c.esi);  // 001A492A push esi
    Push(c, c.edi);  // 001A492B push edi
    c.eax = 0xE2A210CFu;  // 001A492C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 001A4931 push eax
    Push(c, c.ecx);  // 001A4932 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 001A4933 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 001A4937 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001A4939 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 001A493D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x001A4944);  // 001A493F call 0x0011E570
    c.ebx = 0u;  // 001A4944 xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 001A4946 add esp, 0x08
    W32(c.esp + 0x20u, c.ebx);  // 001A4949 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 001A494D mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 001A4951 mov [esp+0x28], ebx
    Push(c, 0x83208Cu);  // 001A4955 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 001A495A lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.ebx);  // 001A495E mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x001A4967);  // 001A4962 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 001A4967 lea edx, [esp+0x10]
    Push(c, c.edx);  // 001A496B push edx
    c.eax = c.esp + 0x24u;  // 001A496C lea eax, [esp+0x24]
    Push(c, c.eax);  // 001A4970 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 001A4971 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9223D0u), 0x001A497C);  // 001A4976 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 001A497C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 001A497F lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 001A4983 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x001A498C);  // 001A4987 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 001A498C mov eax, [esp+0x28]
    c.ecx = 0u;  // 001A4990 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 001A4994 setnle cl
    if (c.ecx == c.ebx) goto loc_001A4B0C;  // 001A4999 jz 0x001A4B0C
    c.edi = 0x1u;  // 001A499F mov edi, 0x01
loc_001A49A4:
    c.ebp = c.edi - 0x1u;  // 001A49A4 lea ebp, [edi-0x01]
    if (c.ebp < c.eax) {  // 001A49A9 jnb 0x001A49B4
        c.ecx = R32(c.esp + 0x20u);  // 001A49AB mov ecx, [esp+0x20]
        c.eax = c.ebx + c.ecx * 1;  // 001A49AF lea eax, [ebx+ecx*1]
        goto loc_001A49C8;  // 001A49B2 jmp 0x001A49C8
    }
    c.edx = c.edi + 0x3u;  // 001A49B4 lea edx, [edi+0x03]
    Push(c, c.edx);  // 001A49B7 push edx
    Push(c, c.edi);  // 001A49B8 push edi
    c.ecx = c.esp + 0x28u;  // 001A49B9 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001A49C2);  // 001A49BD call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 001A49C2 mov eax, [esp+0x20]
    c.eax = c.eax + c.ebx;  // 001A49C6 add eax, ebx
loc_001A49C8:
    c.esi = R32(c.eax);  // 001A49C8 mov esi, [eax]
    Push(c, c.esi);  // 001A49CA push esi
    CallAt(c, R32(0x922214u), 0x001A49D1);  // 001A49CB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A49D1 add esp, 0x04
    if (c.eax == 0) goto loc_001A4AF0;  // 001A49D6 jz 0x001A4AF0
    Push(c, c.esi);  // 001A49DC push esi
    CallAt(c, 0x0011DB20, 0x001A49E2);  // 001A49DD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001A49E2 add esp, 0x04
    if (c.eax == 0) goto loc_001A4AF0;  // 001A49E7 jz 0x001A4AF0
    Push(c, 0xBE5F9A9Fu);  // 001A49ED push 0xBE5F9A9F
    c.ecx = c.eax;  // 001A49F2 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A49F9);  // 001A49F4 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001A49FB mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001A4A01 jz 0x001A4A07
        c.eax = R32(c.eax);  // 001A4A03 mov eax, [eax]
        goto loc_001A4A09;  // 001A4A05 jmp 0x001A4A09
    }
    c.eax = c.ecx;  // 001A4A07 mov eax, ecx
loc_001A4A09:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001A4A0B setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001A4AF0;  // 001A4A10 jz 0x001A4AF0
    if (c.ebp < R32(c.esp + 0x28u)) {  // 001A4A1A jnb 0x001A4A25
        c.ecx = R32(c.esp + 0x20u);  // 001A4A1C mov ecx, [esp+0x20]
        c.eax = c.ebx + c.ecx * 1;  // 001A4A20 lea eax, [ebx+ecx*1]
        goto loc_001A4A39;  // 001A4A23 jmp 0x001A4A39
    }
    c.edx = c.edi + 0x3u;  // 001A4A25 lea edx, [edi+0x03]
    Push(c, c.edx);  // 001A4A28 push edx
    Push(c, c.edi);  // 001A4A29 push edi
    c.ecx = c.esp + 0x28u;  // 001A4A2A lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001A4A33);  // 001A4A2E call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 001A4A33 mov eax, [esp+0x20]
    c.eax = c.eax + c.ebx;  // 001A4A37 add eax, ebx
loc_001A4A39:
    c.eax = R32(c.eax);  // 001A4A39 mov eax, [eax]
    Push(c, c.eax);  // 001A4A3B push eax
    CallAt(c, 0x0011DB20, 0x001A4A41);  // 001A4A3C call 0x0011DB20
    c.esi = c.eax;  // 001A4A41 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A4A43 add esp, 0x04
    if (c.esi == 0) {  // 001A4A48 jnz 0x001A4A4F
        c.esi = 0x922E94u;  // 001A4A4A mov esi, 0x922E94
    }
    Push(c, 0xBE5F9A9Fu);  // 001A4A4F push 0xBE5F9A9F
    c.ecx = c.esi;  // 001A4A54 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A4A5B);  // 001A4A56 call 0x0011DB70
    c.ebp = c.eax;  // 001A4A5B mov ebp, eax
    if (c.ebp == 0) {  // 001A4A5F jnz 0x001A4A75
        c.eax = R32(0x922EC0u);  // 001A4A61 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A4A66 push eax
        Push(c, 0xBE5F9A9Fu);  // 001A4A67 push 0xBE5F9A9F
        c.ecx = c.esi;  // 001A4A6C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A4A73);  // 001A4A6E call 0x0011EA10
        c.ebp = c.eax;  // 001A4A73 mov ebp, eax
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 001A4A75 mov ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001A4A79 push ecx
    CallAt(c, 0x0011DB20, 0x001A4A7F);  // 001A4A7A call 0x0011DB20
    c.esi = c.eax;  // 001A4A7F mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A4A81 add esp, 0x04
    if (c.esi == 0) {  // 001A4A86 jnz 0x001A4A8D
        c.esi = 0x922E94u;  // 001A4A88 mov esi, 0x922E94
    }
    Push(c, 0xBE5F9A9Fu);  // 001A4A8D push 0xBE5F9A9F
    c.ecx = c.esi;  // 001A4A92 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A4A99);  // 001A4A94 call 0x0011DB70
    if (c.eax == 0) {  // 001A4A9B jnz 0x001A4AAF
        c.eax = R32(0x922EC0u);  // 001A4A9D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A4AA2 push eax
        Push(c, 0xBE5F9A9Fu);  // 001A4AA3 push 0xBE5F9A9F
        c.ecx = c.esi;  // 001A4AA8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A4AAF);  // 001A4AAA call 0x0011EA10
    }
    c.ebp = R32(c.ebp);  // 001A4AAF mov ebp, [ebp]
    if (R32(c.eax) != c.ebp) goto loc_001A4AF0;  // 001A4AB4 jnz 0x001A4AF0
    c.ecx = R32(c.esp + 0x28u);  // 001A4AB6 mov ecx, [esp+0x28]
    c.eax = c.edi - 0x1u;  // 001A4ABA lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 001A4ABF jnb 0x001A4ACA
        c.edx = R32(c.esp + 0x20u);  // 001A4AC1 mov edx, [esp+0x20]
        c.eax = c.ebx + c.edx * 1;  // 001A4AC5 lea eax, [ebx+edx*1]
        goto loc_001A4ADF;  // 001A4AC8 jmp 0x001A4ADF
    }
    c.eax = c.edi + 0x3u;  // 001A4ACA lea eax, [edi+0x03]
    Push(c, c.eax);  // 001A4ACD push eax
    Push(c, c.edi);  // 001A4ACE push edi
    c.ecx = c.esp + 0x28u;  // 001A4ACF lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001A4AD8);  // 001A4AD3 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 001A4AD8 mov ecx, [esp+0x20]
    c.eax = c.ebx + c.ecx * 1;  // 001A4ADC lea eax, [ebx+ecx*1]
loc_001A4ADF:
    c.eax = R32(c.eax);  // 001A4ADF mov eax, [eax]
    Push(c, 0xAD76F051u);  // 001A4AE1 push 0xAD76F051
    Push(c, c.eax);  // 001A4AE6 push eax
    CallAt(c, R32(0x9221A4u), 0x001A4AED);  // 001A4AE7 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001A4AED add esp, 0x08
loc_001A4AF0:
    c.eax = R32(c.esp + 0x28u);  // 001A4AF0 mov eax, [esp+0x28]
    c.edi = c.edi + 1u;  // 001A4AF4 inc edi
    c.ecx = 0u;  // 001A4AF5 xor ecx, ecx
    c.ebx = c.ebx + 0x4u;  // 001A4AF7 add ebx, 0x04
    c.edx = c.edi - 0x1u;  // 001A4AFA lea edx, [edi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 001A4AFF setl cl
    if (c.ecx != 0) goto loc_001A49A4;  // 001A4B04 jnz 0x001A49A4
    c.ebx = 0u;  // 001A4B0A xor ebx, ebx
loc_001A4B0C:
    W32(c.esp + 0x14u, c.ebx);  // 001A4B0C mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 001A4B10 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 001A4B14 mov [esp+0x1C], ebx
    c.eax = c.esp + 0x14u;  // 001A4B18 lea eax, [esp+0x14]
    Push(c, c.eax);  // 001A4B1C push eax
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 001A4B1D mov byte ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9223D8u), 0x001A4B28);  // 001A4B22 call [0x009223D8]
    c.ecx = R32(c.esp + 0x20u);  // 001A4B28 mov ecx, [esp+0x20]
    c.eax = 0u;  // 001A4B2C xor eax, eax
    c.esp = c.esp + 0x4u;  // 001A4B2E add esp, 0x04
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 001A4B33 setnle al
    if (c.eax == c.ebx) goto loc_001A4CD7;  // 001A4B38 jz 0x001A4CD7
    c.ebp = 0x1u;  // 001A4B3E mov ebp, 0x01
loc_001A4B43:
    c.edi = c.ebp - 0x1u;  // 001A4B43 lea edi, [ebp-0x01]
    if (c.edi < c.ecx) {  // 001A4B48 jnb 0x001A4B53
        c.ecx = R32(c.esp + 0x14u);  // 001A4B4A mov ecx, [esp+0x14]
        c.eax = c.ebx + c.ecx * 1;  // 001A4B4E lea eax, [ebx+ecx*1]
        goto loc_001A4B67;  // 001A4B51 jmp 0x001A4B67
    }
    c.edx = c.ebp + 0x3u;  // 001A4B53 lea edx, [ebp+0x03]
    Push(c, c.edx);  // 001A4B56 push edx
    Push(c, c.ebp);  // 001A4B57 push ebp
    c.ecx = c.esp + 0x1Cu;  // 001A4B58 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x001A4B61);  // 001A4B5C call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 001A4B61 mov eax, [esp+0x14]
    c.eax = c.eax + c.ebx;  // 001A4B65 add eax, ebx
loc_001A4B67:
    c.esi = R32(c.eax);  // 001A4B67 mov esi, [eax]
    Push(c, c.esi);  // 001A4B69 push esi
    CallAt(c, R32(0x922214u), 0x001A4B70);  // 001A4B6A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A4B70 add esp, 0x04
    if (c.eax == 0) goto loc_001A4CBB;  // 001A4B75 jz 0x001A4CBB
    Push(c, c.esi);  // 001A4B7B push esi
    CallAt(c, 0x0011DB20, 0x001A4B81);  // 001A4B7C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001A4B81 add esp, 0x04
    if (c.eax == 0) goto loc_001A4CBB;  // 001A4B86 jz 0x001A4CBB
    Push(c, 0xBE5F9A9Fu);  // 001A4B8C push 0xBE5F9A9F
    c.ecx = c.eax;  // 001A4B91 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A4B98);  // 001A4B93 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001A4B9A mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001A4BA0 jz 0x001A4BA6
        c.eax = R32(c.eax);  // 001A4BA2 mov eax, [eax]
        goto loc_001A4BA8;  // 001A4BA4 jmp 0x001A4BA8
    }
    c.eax = c.ecx;  // 001A4BA6 mov eax, ecx
loc_001A4BA8:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001A4BAA setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001A4CBB;  // 001A4BAF jz 0x001A4CBB
    if (c.edi < R32(c.esp + 0x1Cu)) {  // 001A4BB9 jnb 0x001A4BC4
        c.ecx = R32(c.esp + 0x14u);  // 001A4BBB mov ecx, [esp+0x14]
        c.eax = c.ebx + c.ecx * 1;  // 001A4BBF lea eax, [ebx+ecx*1]
        goto loc_001A4BD8;  // 001A4BC2 jmp 0x001A4BD8
    }
    c.edx = c.ebp + 0x3u;  // 001A4BC4 lea edx, [ebp+0x03]
    Push(c, c.edx);  // 001A4BC7 push edx
    Push(c, c.ebp);  // 001A4BC8 push ebp
    c.ecx = c.esp + 0x1Cu;  // 001A4BC9 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x001A4BD2);  // 001A4BCD call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 001A4BD2 mov eax, [esp+0x14]
    c.eax = c.eax + c.ebx;  // 001A4BD6 add eax, ebx
loc_001A4BD8:
    c.eax = R32(c.eax);  // 001A4BD8 mov eax, [eax]
    Push(c, c.eax);  // 001A4BDA push eax
    CallAt(c, 0x0011DB20, 0x001A4BE0);  // 001A4BDB call 0x0011DB20
    c.esi = c.eax;  // 001A4BE0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A4BE2 add esp, 0x04
    if (c.esi == 0) {  // 001A4BE7 jnz 0x001A4BEE
        c.esi = 0x922E94u;  // 001A4BE9 mov esi, 0x922E94
    }
    Push(c, 0xBE5F9A9Fu);  // 001A4BEE push 0xBE5F9A9F
    c.ecx = c.esi;  // 001A4BF3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A4BFA);  // 001A4BF5 call 0x0011DB70
    c.edi = c.eax;  // 001A4BFA mov edi, eax
    if (c.edi == 0) {  // 001A4BFE jnz 0x001A4C14
        c.eax = R32(0x922EC0u);  // 001A4C00 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A4C05 push eax
        Push(c, 0xBE5F9A9Fu);  // 001A4C06 push 0xBE5F9A9F
        c.ecx = c.esi;  // 001A4C0B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A4C12);  // 001A4C0D call 0x0011EA10
        c.edi = c.eax;  // 001A4C12 mov edi, eax
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 001A4C14 mov ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001A4C18 push ecx
    CallAt(c, 0x0011DB20, 0x001A4C1E);  // 001A4C19 call 0x0011DB20
    c.esi = c.eax;  // 001A4C1E mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A4C20 add esp, 0x04
    if (c.esi == 0) {  // 001A4C25 jnz 0x001A4C2C
        c.esi = 0x922E94u;  // 001A4C27 mov esi, 0x922E94
    }
    Push(c, 0xBE5F9A9Fu);  // 001A4C2C push 0xBE5F9A9F
    c.ecx = c.esi;  // 001A4C31 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A4C38);  // 001A4C33 call 0x0011DB70
    if (c.eax == 0) {  // 001A4C3A jnz 0x001A4C4E
        c.eax = R32(0x922EC0u);  // 001A4C3C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A4C41 push eax
        Push(c, 0xBE5F9A9Fu);  // 001A4C42 push 0xBE5F9A9F
        c.ecx = c.esi;  // 001A4C47 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A4C4E);  // 001A4C49 call 0x0011EA10
    }
    c.edi = R32(c.edi);  // 001A4C4E mov edi, [edi]
    if (R32(c.eax) != c.edi) goto loc_001A4CBB;  // 001A4C52 jnz 0x001A4CBB
    c.ecx = R32(c.esp + 0x1Cu);  // 001A4C54 mov ecx, [esp+0x1C]
    c.eax = c.ebp - 0x1u;  // 001A4C58 lea eax, [ebp-0x01]
    if (c.eax < c.ecx) {  // 001A4C5D jnb 0x001A4C68
        c.edx = R32(c.esp + 0x14u);  // 001A4C5F mov edx, [esp+0x14]
        c.eax = c.ebx + c.edx * 1;  // 001A4C63 lea eax, [ebx+edx*1]
        goto loc_001A4C7D;  // 001A4C66 jmp 0x001A4C7D
    }
    c.eax = c.ebp + 0x3u;  // 001A4C68 lea eax, [ebp+0x03]
    Push(c, c.eax);  // 001A4C6B push eax
    Push(c, c.ebp);  // 001A4C6C push ebp
    c.ecx = c.esp + 0x1Cu;  // 001A4C6D lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x001A4C76);  // 001A4C71 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 001A4C76 mov ecx, [esp+0x14]
    c.eax = c.ebx + c.ecx * 1;  // 001A4C7A lea eax, [ebx+ecx*1]
loc_001A4C7D:
    c.eax = R32(c.eax);  // 001A4C7D mov eax, [eax]
    Push(c, c.eax);  // 001A4C7F push eax
    CallAt(c, 0x0011DB20, 0x001A4C85);  // 001A4C80 call 0x0011DB20
    c.esi = c.eax;  // 001A4C85 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A4C87 add esp, 0x04
    if (c.esi == 0) {  // 001A4C8C jnz 0x001A4C93
        c.esi = 0x922E94u;  // 001A4C8E mov esi, 0x922E94
    }
    Push(c, 0x97C730FDu);  // 001A4C93 push 0x97C730FD
    c.ecx = c.esi;  // 001A4C98 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A4C9F);  // 001A4C9A call 0x0011DB70
    if (c.eax == 0) {  // 001A4CA1 jnz 0x001A4CB5
        c.eax = R32(0x922EB4u);  // 001A4CA3 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001A4CA8 push eax
        Push(c, 0x97C730FDu);  // 001A4CA9 push 0x97C730FD
        c.ecx = c.esi;  // 001A4CAE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A4CB5);  // 001A4CB0 call 0x0011EA10
    }
    W32(c.eax, 0xAD76F051u);  // 001A4CB5 mov dword ptr [eax], 0xAD76F051
loc_001A4CBB:
    c.ecx = R32(c.esp + 0x1Cu);  // 001A4CBB mov ecx, [esp+0x1C]
    c.ebp = c.ebp + 1u;  // 001A4CBF inc ebp
    c.eax = 0u;  // 001A4CC0 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 001A4CC2 add ebx, 0x04
    c.edx = c.ebp - 0x1u;  // 001A4CC5 lea edx, [ebp-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 001A4CCA setl al
    if (c.eax != 0) goto loc_001A4B43;  // 001A4CCF jnz 0x001A4B43
    c.ebx = 0u;  // 001A4CD5 xor ebx, ebx
loc_001A4CD7:
    Push(c, c.ecx);  // 001A4CD7 push ecx
    c.ecx = R32(c.esp + 0x40u);  // 001A4CD8 mov ecx, [esp+0x40]
    c.eax = c.esp;  // 001A4CDC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001A4CDE mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 001A4CE2 mov [eax], ecx
    CallAt(c, 0x0018BE70, 0x001A4CE9);  // 001A4CE4 call 0x0018BE70
    c.eax = R32(c.esp + 0x18u);  // 001A4CE9 mov eax, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 001A4CED add esp, 0x04
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 001A4CF2 mov byte ptr [esp+0x34], 0x00
    if (ua != ub) {  // 001A4CF7 jz 0x001A4D02
        Push(c, c.eax);  // 001A4CF9 push eax
        CallAt(c, 0x002F5E10, 0x001A4CFF);  // 001A4CFA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001A4CFF add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 001A4D02 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 001A4D08 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 001A4D10 jz 0x001A4D1B
        Push(c, c.eax);  // 001A4D12 push eax
        CallAt(c, 0x002F5E10, 0x001A4D18);  // 001A4D13 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001A4D18 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 001A4D1B mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 001A4D1F pop edi
    c.esi = Pop(c);  // 001A4D20 pop esi
    c.ebp = Pop(c);  // 001A4D21 pop ebp
    W32(c.fs_base, c.ecx);  // 001A4D22 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001A4D29 pop ebx
    c.esp = c.esp + 0x28u;  // 001A4D2A add esp, 0x28
    return Ret(c);  // 001A4D2D ret
}

// GScr_ActorBlendAimToPoint (00304880): script call: an actor's three aim anims (down, straight, up) weighted by the pitch from its eyes to a point, each set to its goal weight on the actor's anim tree; pushes the blend time 0.1
void GScr_ActorBlendAimToPoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00304880 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00304884 mov eax, ecx
    c.esp = c.esp - 0x18u;  // 00304886 sub esp, 0x18
    c.eax = c.eax & 0xFFFu;  // 00304889 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 00304893 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_003048B9;  // 00304894 jnl 0x003048B9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00304896 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030489D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003048B9;  // 003048A2 jnz 0x003048B9
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003048A4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_003048B9;  // 003048AD jz 0x003048B9
    c.edi = R32(c.eax + 0x240u);  // 003048AF mov edi, [eax+0x240]
    if (c.edi != 0) goto loc_003048C4;  // 003048B7 jnz 0x003048C4
loc_003048B9:
    x87_push(c, double(F(0x83EAFCu)));  // 003048B9 fld [0x0083EAFC]
    c.edi = Pop(c);  // 003048BF pop edi
    c.esp = c.esp + 0x18u;  // 003048C0 add esp, 0x18
    return Ret(c);  // 003048C3 ret
loc_003048C4:
    c.xmm[0] = X86Xmm{};  // 003048C4 xorps xmm0, xmm0
    c.eax = R32(c.edi + 0x4u);  // 003048C7 mov eax, [edi+0x04]
    c.ecx = c.esp + 0x10u;  // 003048CA lea ecx, [esp+0x10]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003048CE movss [esp+0x04], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003048D4 movss [esp+0x0C], xmm0
    CallAt(c, 0x002066E0, 0x003048DF);  // 003048DA call 0x002066E0
    c.eax = R32(c.esp + 0x24u);  // 003048DF mov eax, [esp+0x24]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 003048E3 movss xmm2, dword ptr [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x18u);  // 003048E8 subss xmm2, [esp+0x18]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 003048EE movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x14u);  // 003048F3 subss xmm1, [esp+0x14]
    LoadSS(c, 0, R32(c.eax));  // 003048F9 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 003048FD subss xmm0, [esp+0x10]
    c.xmm[3] = c.xmm[2];  // 00304903 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00304906 mulss xmm3, xmm2
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0030490A movss [esp+0x18], xmm2
    c.xmm[2] = c.xmm[1];  // 00304910 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00304913 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00304917 movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0030491A addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0030491E mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00304922 addss xmm3, xmm1
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 00304926 movss [esp+0x20], xmm3
    x87_push(c, double(F(c.esp + 0x20u)));  // 0030492C fld [esp+0x20]
    CallAt(c, 0x0033ACF4, 0x00304935);  // 00304930 call 0x0033ACF4
    FstpF(c, c.esp + 0x20u);  // 00304935 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 00304939 fld [esp+0x20]
    LoadSS(c, 2, R32(0x83EB20u));  // 0030493D movss xmm2, dword ptr [0x0083EB20]
    FstpF(c, c.esp + 0x20u);  // 00304945 fstp [esp+0x20]
    x87_push(c, double(F(0x83EAFCu)));  // 00304949 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x20u)));  // 0030494F fld [esp+0x20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00304953 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00304955 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00304957 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0030495B jnp 0x00304971
        c.xmm[0] = c.xmm[2];  // 0030495D movaps xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x20u);  // 00304960 divss xmm0, [esp+0x20]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 00304966 mulss xmm0, [esp+0x18]
        c.xmm[1] = c.xmm[0];  // 0030496C movaps xmm1, xmm0
        goto loc_00304977;  // 0030496F jmp 0x00304977
    }
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00304971 movss xmm1, dword ptr [esp+0x18]
loc_00304977:
    c.xmm[0] = X86Xmm{};  // 00304977 xorps xmm0, xmm0
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0030497D jbe 0x00304994
        c.xmm[0] = c.xmm[2];  // 0030497F movaps xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00304982 subss xmm0, xmm1
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00304986 movss [esp+0x0C], xmm1
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0030498C movss [esp+0x08], xmm0
        goto loc_003049AB;  // 00304992 jmp 0x003049AB
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00304994 subss xmm0, xmm1
    c.xmm[1] = c.xmm[2];  // 00304998 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0030499B subss xmm1, xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0030499F movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 003049A5 movss [esp+0x08], xmm1
loc_003049AB:
    c.eax = R32(c.edi);  // 003049AB mov eax, [edi]
    c.ecx = R32(c.eax + 0x254u);  // 003049AD mov ecx, [eax+0x254]
    if (c.ecx == 0) {  // 003049B5 jnz 0x003049CF
        c.ecx = R32(0x987A90u);  // 003049B7 mov ecx, [0x00987A90]
        Push(c, c.ecx);  // 003049BD push ecx
        Push(c, c.eax);  // 003049BE push eax
        CallAt(c, 0x002C4A00, 0x003049C4);  // 003049BF call 0x002C4A00
        c.edx = R32(c.edi);  // 003049C4 mov edx, [edi]
        c.esp = c.esp + 0x8u;  // 003049C6 add esp, 0x08
        W32(c.edx + 0x254u, c.eax);  // 003049C9 mov [edx+0x254], eax
    }
    c.eax = R32(c.edi);  // 003049CF mov eax, [edi]
    c.ecx = R32(c.esp + 0x4u);  // 003049D1 mov ecx, [esp+0x04]
    Push(c, c.ebx);  // 003049D5 push ebx
    Push(c, c.esi);  // 003049D6 push esi
    c.esi = R32(c.eax + 0x254u);  // 003049D7 mov esi, [eax+0x254]
    c.eax = uint32_t(R16(c.edi + 0x160u));  // 003049DD movzx eax, word ptr [edi+0x160]
    Push(c, 0x0u);  // 003049E4 push 0x00
    Push(c, 0x0u);  // 003049E6 push 0x00
    Push(c, 0x0u);  // 003049E8 push 0x00
    Push(c, 0x3F800000u);  // 003049EA push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 003049EF push 0x3DCCCCCD
    Push(c, c.ecx);  // 003049F4 push ecx
    Push(c, c.esi);  // 003049F5 push esi
    CallAt(c, 0x002CF090, 0x003049FB);  // 003049F6 call 0x002CF090
    c.edx = R32(c.esp + 0x2Cu);  // 003049FB mov edx, [esp+0x2C]
    c.eax = uint32_t(R16(c.edi + 0x164u));  // 003049FF movzx eax, word ptr [edi+0x164]
    Push(c, 0x0u);  // 00304A06 push 0x00
    Push(c, 0x0u);  // 00304A08 push 0x00
    Push(c, 0x0u);  // 00304A0A push 0x00
    Push(c, 0x3F800000u);  // 00304A0C push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 00304A11 push 0x3DCCCCCD
    Push(c, c.edx);  // 00304A16 push edx
    Push(c, c.esi);  // 00304A17 push esi
    CallAt(c, 0x002CF090, 0x00304A1D);  // 00304A18 call 0x002CF090
    c.eax = R32(c.esp + 0x4Cu);  // 00304A1D mov eax, [esp+0x4C]
    Push(c, 0x0u);  // 00304A21 push 0x00
    Push(c, 0x0u);  // 00304A23 push 0x00
    Push(c, 0x0u);  // 00304A25 push 0x00
    Push(c, 0x3F800000u);  // 00304A27 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 00304A2C push 0x3DCCCCCD
    Push(c, c.eax);  // 00304A31 push eax
    c.eax = uint32_t(R16(c.edi + 0x168u));  // 00304A32 movzx eax, word ptr [edi+0x168]
    Push(c, c.esi);  // 00304A39 push esi
    CallAt(c, 0x002CF090, 0x00304A3F);  // 00304A3A call 0x002CF090
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 00304A3F movss xmm1, dword ptr [esp+0x60]
    LoadSS(c, 3, R32(0x83EB4Cu));  // 00304A45 movss xmm3, dword ptr [0x0083EB4C]
    c.ebx = uint32_t(R16(c.edi + 0x16Cu));  // 00304A4D movzx ebx, word ptr [edi+0x16C]
    c.xmm[2] = X86Xmm{};  // 00304A54 xorps xmm2, xmm2
    c.esp = c.esp + 0x54u;  // 00304A57 add esp, 0x54
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    W32(0x928588u, c.esi);  // 00304A5D mov [0x00928588], esi
    if (fa > fb) {  // 00304A63 jbe 0x00304A68
        c.xmm[1] = c.xmm[2];  // 00304A65 movaps xmm1, xmm2
    }
    SetLow16(c.eax, uint32_t(R16(c.esi + c.ebx * 2 + 0x18u)));  // 00304A68 mov ax, word ptr [esi+ebx*2+0x18]
    ua = (c.eax & 0xFFFF);
    LoadSS(c, 0, R32(0x83EBF8u));  // 00304A70 movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00304A78 movss [esp+0x0C], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00304A7E movss [esp+0x28], xmm1
    if (ua == 0) {  // 00304A84 jnz 0x00304AB3
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 00304A89 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00304B4A;  // 00304A8D jnp 0x00304B4A
        Push(c, c.esi);  // 00304A93 push esi
        c.eax = c.ebx;  // 00304A94 mov eax, ebx
        CallAt(c, 0x002C3ED0, 0x00304A9B);  // 00304A96 call 0x002C3ED0
        LoadSS(c, 3, R32(0x83EB4Cu));  // 00304A9B movss xmm3, dword ptr [0x0083EB4C]
        c.xmm[2] = X86Xmm{};  // 00304AA3 xorps xmm2, xmm2
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00304AA6 movss xmm1, dword ptr [esp+0x2C]
        c.esp = c.esp + 0x4u;  // 00304AAC add esp, 0x04
        c.ecx = c.eax;  // 00304AAF mov ecx, eax
        goto loc_00304AC2;  // 00304AB1 jmp 0x00304AC2
    }
    c.eax = (c.eax & 0xFFFF);  // 00304AB3 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 00304AB6 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 00304AB9 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 00304ABC add ecx, 0x965CF0
loc_00304AC2:
    if (c.ebx == 0) {  // 00304AC4 jnz 0x00304ADD
        LoadSS(c, 0, R32(0x83EB20u));  // 00304AC6 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00304ACE movss [esp+0x28], xmm0
        W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 00304AD4 movss [esp+0x0C], xmm2
        c.xmm[1] = c.xmm[0];  // 00304ADA movaps xmm1, xmm0
    }
    c.xmm[0] = c.xmm[1];  // 00304ADD movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 00304AE0 subss xmm0, [ecx+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00304AE5 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 00304AEB mov edx, [esp+0x28]
    c.edx = c.edx & 0x7FFFFFFFu;  // 00304AEF and edx, 0x7FFFFFFF
    W32(c.esp + 0x28u, c.edx);  // 00304AF5 mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00304AF9 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 00304AFF mulss xmm0, [esp+0x0C]
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 00304B08 movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 00304B0D movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 00304B12 jbe 0x00304B1B
        W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 00304B14 movss [ecx+0x1C], xmm2
        goto loc_00304B2D;  // 00304B19 jmp 0x00304B2D
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 00304B1B movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 00304B23 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00304B32;  // 00304B27 jp 0x00304B32
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00304B29 mulss xmm1, xmm3
loc_00304B2D:
    W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 00304B2D movss [ecx+0x24], xmm1
loc_00304B32:
    LoadSS(c, 0, R32(0x83EB20u));  // 00304B32 movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 00304B3A movss [ecx+0x28], xmm0
    W16(c.ecx + 0x2u, uint16_t(0xFFFFu));  // 00304B3F mov word ptr [ecx+0x02], 0xFFFF
    W16(c.ecx, uint16_t(0x0u));  // 00304B45 mov word ptr [ecx], 0x00
loc_00304B4A:
    Push(c, 0x3DCCCCCDu);  // 00304B4A push 0x3DCCCCCD
    c.eax = c.ebx;  // 00304B4F mov eax, ebx
    CallAt(c, 0x002CF220, 0x00304B56);  // 00304B51 call 0x002CF220
    Push(c, 0x0u);  // 00304B56 push 0x00
    Push(c, c.ebx);  // 00304B58 push ebx
    CallAt(c, 0x002BE5A0, 0x00304B5E);  // 00304B59 call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 00304B5E add esp, 0x0C
    c.edx = c.ebx;  // 00304B61 mov edx, ebx
    CallAt(c, 0x002AEBF0, 0x00304B68);  // 00304B63 call 0x002AEBF0
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00304B68 movss xmm1, dword ptr [esp+0x10]
    LoadSS(c, 3, R32(0x83EB4Cu));  // 00304B6E movss xmm3, dword ptr [0x0083EB4C]
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    c.ebx = uint32_t(R16(c.edi + 0x170u));  // 00304B79 movzx ebx, word ptr [edi+0x170]
    c.xmm[2] = X86Xmm{};  // 00304B80 xorps xmm2, xmm2
    W32(0x928588u, c.esi);  // 00304B83 mov [0x00928588], esi
    if (fa > fb) {  // 00304B89 jbe 0x00304B8E
        c.xmm[1] = c.xmm[2];  // 00304B8B movaps xmm1, xmm2
    }
    SetLow16(c.eax, uint32_t(R16(c.esi + c.ebx * 2 + 0x18u)));  // 00304B8E mov ax, word ptr [esi+ebx*2+0x18]
    ua = (c.eax & 0xFFFF);
    LoadSS(c, 0, R32(0x83EBF8u));  // 00304B96 movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00304B9E movss [esp+0x10], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00304BA4 movss [esp+0x28], xmm1
    if (ua == 0) {  // 00304BAA jnz 0x00304BD9
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 00304BAF lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00304C6F;  // 00304BB3 jnp 0x00304C6F
        Push(c, c.esi);  // 00304BB9 push esi
        c.eax = c.ebx;  // 00304BBA mov eax, ebx
        CallAt(c, 0x002C3ED0, 0x00304BC1);  // 00304BBC call 0x002C3ED0
        LoadSS(c, 3, R32(0x83EB4Cu));  // 00304BC1 movss xmm3, dword ptr [0x0083EB4C]
        c.xmm[2] = X86Xmm{};  // 00304BC9 xorps xmm2, xmm2
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00304BCC movss xmm1, dword ptr [esp+0x2C]
        c.esp = c.esp + 0x4u;  // 00304BD2 add esp, 0x04
        c.ecx = c.eax;  // 00304BD5 mov ecx, eax
        goto loc_00304BE8;  // 00304BD7 jmp 0x00304BE8
    }
    c.eax = (c.eax & 0xFFFF);  // 00304BD9 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 00304BDC lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 00304BDF shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 00304BE2 add ecx, 0x965CF0
loc_00304BE8:
    if (c.ebx == 0) {  // 00304BEA jnz 0x00304C03
        LoadSS(c, 0, R32(0x83EB20u));  // 00304BEC movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00304BF4 movss [esp+0x28], xmm0
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00304BFA movss [esp+0x10], xmm2
        c.xmm[1] = c.xmm[0];  // 00304C00 movaps xmm1, xmm0
    }
    c.xmm[0] = c.xmm[1];  // 00304C03 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 00304C06 subss xmm0, [ecx+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00304C0B movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 00304C11 mov eax, [esp+0x28]
    c.eax = c.eax & 0x7FFFFFFFu;  // 00304C15 and eax, 0x7FFFFFFF
    W32(c.esp + 0x28u, c.eax);  // 00304C1A mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00304C1E movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00304C24 mulss xmm0, [esp+0x10]
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 00304C2D movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 00304C32 movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 00304C37 jbe 0x00304C40
        W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 00304C39 movss [ecx+0x1C], xmm2
        goto loc_00304C52;  // 00304C3E jmp 0x00304C52
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 00304C40 movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 00304C48 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00304C57;  // 00304C4C jp 0x00304C57
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00304C4E mulss xmm1, xmm3
loc_00304C52:
    W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 00304C52 movss [ecx+0x24], xmm1
loc_00304C57:
    LoadSS(c, 0, R32(0x83EB20u));  // 00304C57 movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 00304C5F movss [ecx+0x28], xmm0
    W16(c.ecx + 0x2u, uint16_t(0xFFFFu));  // 00304C64 mov word ptr [ecx+0x02], 0xFFFF
    W16(c.ecx, uint16_t(0x0u));  // 00304C6A mov word ptr [ecx], 0x00
loc_00304C6F:
    Push(c, 0x3DCCCCCDu);  // 00304C6F push 0x3DCCCCCD
    c.eax = c.ebx;  // 00304C74 mov eax, ebx
    CallAt(c, 0x002CF220, 0x00304C7B);  // 00304C76 call 0x002CF220
    Push(c, 0x0u);  // 00304C7B push 0x00
    Push(c, c.ebx);  // 00304C7D push ebx
    CallAt(c, 0x002BE5A0, 0x00304C83);  // 00304C7E call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 00304C83 add esp, 0x0C
    c.edx = c.ebx;  // 00304C86 mov edx, ebx
    CallAt(c, 0x002AEBF0, 0x00304C8D);  // 00304C88 call 0x002AEBF0
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00304C8D movss xmm1, dword ptr [esp+0x14]
    LoadSS(c, 3, R32(0x83EB4Cu));  // 00304C93 movss xmm3, dword ptr [0x0083EB4C]
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    c.edi = uint32_t(R16(c.edi + 0x174u));  // 00304C9E movzx edi, word ptr [edi+0x174]
    c.xmm[2] = X86Xmm{};  // 00304CA5 xorps xmm2, xmm2
    W32(0x928588u, c.esi);  // 00304CA8 mov [0x00928588], esi
    if (fa > fb) {  // 00304CAE jbe 0x00304CB3
        c.xmm[1] = c.xmm[2];  // 00304CB0 movaps xmm1, xmm2
    }
    SetLow16(c.eax, uint32_t(R16(c.esi + c.edi * 2 + 0x18u)));  // 00304CB3 mov ax, word ptr [esi+edi*2+0x18]
    ua = (c.eax & 0xFFFF);
    LoadSS(c, 0, R32(0x83EBF8u));  // 00304CBB movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00304CC3 movss [esp+0x14], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00304CC9 movss [esp+0x28], xmm1
    if (ua == 0) {  // 00304CCF jnz 0x00304CFE
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 00304CD4 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00304D95;  // 00304CD8 jnp 0x00304D95
        Push(c, c.esi);  // 00304CDE push esi
        c.eax = c.edi;  // 00304CDF mov eax, edi
        CallAt(c, 0x002C3ED0, 0x00304CE6);  // 00304CE1 call 0x002C3ED0
        LoadSS(c, 3, R32(0x83EB4Cu));  // 00304CE6 movss xmm3, dword ptr [0x0083EB4C]
        c.xmm[2] = X86Xmm{};  // 00304CEE xorps xmm2, xmm2
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00304CF1 movss xmm1, dword ptr [esp+0x2C]
        c.esp = c.esp + 0x4u;  // 00304CF7 add esp, 0x04
        c.ecx = c.eax;  // 00304CFA mov ecx, eax
        goto loc_00304D0D;  // 00304CFC jmp 0x00304D0D
    }
    c.eax = (c.eax & 0xFFFF);  // 00304CFE movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 00304D01 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 00304D04 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 00304D07 add ecx, 0x965CF0
loc_00304D0D:
    if (c.edi == 0) {  // 00304D0F jnz 0x00304D28
        LoadSS(c, 0, R32(0x83EB20u));  // 00304D11 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00304D19 movss [esp+0x28], xmm0
        W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 00304D1F movss [esp+0x14], xmm2
        c.xmm[1] = c.xmm[0];  // 00304D25 movaps xmm1, xmm0
    }
    c.xmm[0] = c.xmm[1];  // 00304D28 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 00304D2B subss xmm0, [ecx+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00304D30 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 00304D36 mov edx, [esp+0x28]
    c.edx = c.edx & 0x7FFFFFFFu;  // 00304D3A and edx, 0x7FFFFFFF
    W32(c.esp + 0x28u, c.edx);  // 00304D40 mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00304D44 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00304D4A mulss xmm0, [esp+0x14]
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 00304D53 movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 00304D58 movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 00304D5D jbe 0x00304D66
        W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 00304D5F movss [ecx+0x1C], xmm2
        goto loc_00304D78;  // 00304D64 jmp 0x00304D78
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 00304D66 movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 00304D6E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00304D7D;  // 00304D72 jp 0x00304D7D
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00304D74 mulss xmm1, xmm3
loc_00304D78:
    W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 00304D78 movss [ecx+0x24], xmm1
loc_00304D7D:
    LoadSS(c, 0, R32(0x83EB20u));  // 00304D7D movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 00304D85 movss [ecx+0x28], xmm0
    W16(c.ecx + 0x2u, uint16_t(0xFFFFu));  // 00304D8A mov word ptr [ecx+0x02], 0xFFFF
    W16(c.ecx, uint16_t(0x0u));  // 00304D90 mov word ptr [ecx], 0x00
loc_00304D95:
    Push(c, 0x3DCCCCCDu);  // 00304D95 push 0x3DCCCCCD
    c.eax = c.edi;  // 00304D9A mov eax, edi
    CallAt(c, 0x002CF220, 0x00304DA1);  // 00304D9C call 0x002CF220
    Push(c, 0x0u);  // 00304DA1 push 0x00
    Push(c, c.edi);  // 00304DA3 push edi
    CallAt(c, 0x002BE5A0, 0x00304DA9);  // 00304DA4 call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 00304DA9 add esp, 0x0C
    c.edx = c.edi;  // 00304DAC mov edx, edi
    CallAt(c, 0x002AEBF0, 0x00304DB3);  // 00304DAE call 0x002AEBF0
    x87_push(c, double(F(0x83EBF8u)));  // 00304DB3 fld [0x0083EBF8]
    c.esi = Pop(c);  // 00304DB9 pop esi
    c.ebx = Pop(c);  // 00304DBA pop ebx
    c.edi = Pop(c);  // 00304DBB pop edi
    c.esp = c.esp + 0x18u;  // 00304DBC add esp, 0x18
    return Ret(c);  // 00304DBF ret
}

// BroScr_HelmetPop (0019DB90): a killed soldier's helmet knocked off: a script_model with his hatModel at the tag, thrown (BroScr_RandomTumble), the side piece too, then both taken off his head
void BroScr_HelmetPop(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0019DB90 push 0xFFFFFFFF
    Push(c, 0x36FF5Fu);  // 0019DB92 push 0x36FF5F
    c.eax = R32(c.fs_base);  // 0019DB97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0019DB9D push eax
    W32(c.fs_base, c.esp);  // 0019DB9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 0019DBA5 sub esp, 0x38
    Push(c, c.ebx);  // 0019DBA8 push ebx
    Push(c, c.esi);  // 0019DBA9 push esi
    Push(c, c.ecx);  // 0019DBAA push ecx
    c.ecx = R32(c.esp + 0x54u);  // 0019DBAB mov ecx, [esp+0x54]
    c.eax = c.esp;  // 0019DBAF mov eax, esp
    c.edx = c.esp + 0xFu;  // 0019DBB1 lea edx, [esp+0x0F]
    W32(c.esp + 0x1Cu, c.esp);  // 0019DBB5 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0019DBB9 push edx
    W32(c.eax, c.ecx);  // 0019DBBA mov [eax], ecx
    CallAt(c, 0x0018EB70, 0x0019DBC1);  // 0019DBBC call 0x0018EB70
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0019DBC1 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0019DBC3 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0019DBC8 jz 0x0019E032
        Push(c, 0x0u);  // 0019DBCE push 0x00
        c.ecx = c.esp + 0x10u;  // 0019DBD0 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D5D0, 0x0019DBD9);  // 0019DBD4 call 0x0011D5D0
        c.eax = R32(c.esp + 0x50u);  // 0019DBD9 mov eax, [esp+0x50]
        Push(c, c.eax);  // 0019DBDD push eax
        W32(c.esp + 0x4Cu, 0x0u);  // 0019DBDE mov dword ptr [esp+0x4C], 0x00
        CallAt(c, 0x0011DB20, 0x0019DBEB);  // 0019DBE6 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019DBEB add esp, 0x04
        if (c.eax == 0) {  // 0019DBF0 jnz 0x0019DBF7
            c.eax = 0x922E94u;  // 0019DBF2 mov eax, 0x922E94
        }
        Push(c, 0xAEE61F94u);  // 0019DBF7 push 0xAEE61F94
        c.ecx = c.eax;  // 0019DBFC mov ecx, eax
        CallAt(c, 0x00458DA0, 0x0019DC03);  // 0019DBFE call 0x00458DA0
        Push(c, 0x0u);  // 0019DC03 push 0x00
        Push(c, c.eax);  // 0019DC05 push eax
        c.ecx = c.esp + 0x14u;  // 0019DC06 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0019DC0A push ecx
        CallAt(c, R32(0x922468u), 0x0019DC11);  // 0019DC0B call [0x00922468]
        c.edx = R32(c.esp + 0x5Cu);  // 0019DC11 mov edx, [esp+0x5C]
        Push(c, c.edx);  // 0019DC15 push edx
        c.eax = c.esp + 0x2Cu;  // 0019DC16 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0019DC1A push eax
        CallAt(c, R32(0x922B20u), 0x0019DC21);  // 0019DC1B call [0x00922B20]
        c.ecx = R32(c.eax);  // 0019DC21 mov ecx, [eax]
        W32(c.esp + 0x3Cu, c.ecx);  // 0019DC23 mov [esp+0x3C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0019DC27 mov edx, [eax+0x04]
        W32(c.esp + 0x40u, c.edx);  // 0019DC2A mov [esp+0x40], edx
        c.eax = R32(c.eax + 0x8u);  // 0019DC2E mov eax, [eax+0x08]
        W32(c.esp + 0x44u, c.eax);  // 0019DC31 mov [esp+0x44], eax
        LoadSS(c, 0, R32(c.esp + 0x44u));  // 0019DC35 movss xmm0, dword ptr [esp+0x44]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 0019DC3B addss xmm0, [0x007E5BF0]
        c.esp = c.esp + 0x14u;  // 0019DC43 add esp, 0x14
        Push(c, 0x83AB98u);  // 0019DC46 push 0x83AB98
        c.ecx = c.esp + 0x14u;  // 0019DC4B lea ecx, [esp+0x14]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0019DC4F movss [esp+0x34], xmm0
        CallAt(c, 0x0011EB50, 0x0019DC5A);  // 0019DC55 call 0x0011EB50
        Push(c, 0x0u);  // 0019DC5A push 0x00
        c.ecx = c.esp + 0x2Cu;  // 0019DC5C lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0019DC60 push ecx
        c.edx = c.esp + 0x18u;  // 0019DC61 lea edx, [esp+0x18]
        SetLow8(c.ebx, 0x1u);  // 0019DC65 mov bl, 0x01
        Push(c, c.edx);  // 0019DC67 push edx
        W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0019DC68 mov byte ptr [esp+0x54], bl
        CallAt(c, R32(0x9222F0u), 0x0019DC72);  // 0019DC6C call [0x009222F0]
        c.esi = c.eax;  // 0019DC72 mov esi, eax
        c.eax = R32(c.esp + 0x5Cu);  // 0019DC74 mov eax, [esp+0x5C]
        Push(c, c.eax);  // 0019DC78 push eax
        CallAt(c, 0x0011DB20, 0x0019DC7E);  // 0019DC79 call 0x0011DB20
        c.esp = c.esp + 0x10u;  // 0019DC7E add esp, 0x10
        if (c.eax == 0) {  // 0019DC83 jnz 0x0019DC8A
            c.eax = 0x922E94u;  // 0019DC85 mov eax, 0x922E94
        }
        Push(c, 0xAEE61F94u);  // 0019DC8A push 0xAEE61F94
        c.ecx = c.eax;  // 0019DC8F mov ecx, eax
        CallAt(c, 0x00458DA0, 0x0019DC96);  // 0019DC91 call 0x00458DA0
        Push(c, 0x0u);  // 0019DC96 push 0x00
        Push(c, c.eax);  // 0019DC98 push eax
        Push(c, c.esi);  // 0019DC99 push esi
        CallAt(c, R32(0x922548u), 0x0019DCA0);  // 0019DC9A call [0x00922548]
        c.ecx = c.esp + 0x28u;  // 0019DCA0 lea ecx, [esp+0x28]
        Push(c, c.esi);  // 0019DCA4 push esi
        Push(c, c.ecx);  // 0019DCA5 push ecx
        CallAt(c, R32(0x922B20u), 0x0019DCAC);  // 0019DCA6 call [0x00922B20]
        LoadSS(c, 0, R32(0x922EB8u));  // 0019DCAC movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x64u);  // 0019DCB4 mov ecx, [esp+0x64]
        c.edx = c.esp + 0x20u;  // 0019DCB8 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0019DCBC push edx
        c.eax = c.esp + 0x34u;  // 0019DCBD lea eax, [esp+0x34]
        Push(c, c.eax);  // 0019DCC1 push eax
        Push(c, c.ecx);  // 0019DCC2 push ecx
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0019DCC3 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0019DCC9 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0019DCCF movss [esp+0x44], xmm0
        CallAt(c, R32(0x92261Cu), 0x0019DCDB);  // 0019DCD5 call [0x0092261C]
        c.eax = R32(c.esp + 0x3Cu);  // 0019DCDB mov eax, [esp+0x3C]
        c.ecx = R32(c.esp + 0x40u);  // 0019DCDF mov ecx, [esp+0x40]
        c.esp = c.esp + 0x14u;  // 0019DCE3 add esp, 0x14
        c.edx = c.esp;  // 0019DCE6 mov edx, esp
        W32(c.edx, c.eax);  // 0019DCE8 mov [edx], eax
        c.eax = R32(c.esp + 0x30u);  // 0019DCEA mov eax, [esp+0x30]
        W32(c.edx + 0x4u, c.ecx);  // 0019DCEE mov [edx+0x04], ecx
        Push(c, c.esi);  // 0019DCF1 push esi
        W32(c.edx + 0x8u, c.eax);  // 0019DCF2 mov [edx+0x08], eax
        CallAt(c, R32(0x922B24u), 0x0019DCFB);  // 0019DCF5 call [0x00922B24]
        LoadSS(c, 0, R32(0x922EB8u));  // 0019DCFB movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0x60u);  // 0019DD03 mov eax, [esp+0x60]
        c.ecx = c.esp + 0x1Cu;  // 0019DD07 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0019DD0B push ecx
        c.edx = c.esp + 0x30u;  // 0019DD0C lea edx, [esp+0x30]
        Push(c, c.edx);  // 0019DD10 push edx
        Push(c, c.eax);  // 0019DD11 push eax
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0019DD12 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0019DD18 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0019DD1E movss [esp+0x40], xmm0
        CallAt(c, R32(0x922620u), 0x0019DD2A);  // 0019DD24 call [0x00922620]
        c.edx = R32(c.esp + 0x38u);  // 0019DD2A mov edx, [esp+0x38]
        c.eax = R32(c.esp + 0x3Cu);  // 0019DD2E mov eax, [esp+0x3C]
        c.esp = c.esp + 0x10u;  // 0019DD32 add esp, 0x10
        c.ecx = c.esp;  // 0019DD35 mov ecx, esp
        W32(c.ecx, c.edx);  // 0019DD37 mov [ecx], edx
        c.edx = R32(c.esp + 0x30u);  // 0019DD39 mov edx, [esp+0x30]
        W32(c.ecx + 0x4u, c.eax);  // 0019DD3D mov [ecx+0x04], eax
        Push(c, c.esi);  // 0019DD40 push esi
        W32(c.ecx + 0x8u, c.edx);  // 0019DD41 mov [ecx+0x08], edx
        CallAt(c, R32(0x922BA4u), 0x0019DD4A);  // 0019DD44 call [0x00922BA4]
        c.eax = R32(c.esp + 0x60u);  // 0019DD4A mov eax, [esp+0x60]
        Push(c, c.eax);  // 0019DD4E push eax
        c.ecx = c.esp + 0x48u;  // 0019DD4F lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 0019DD53 push ecx
        CallAt(c, R32(0x922CD8u), 0x0019DD5A);  // 0019DD54 call [0x00922CD8]
        c.edx = R32(c.eax);  // 0019DD5A mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 0019DD5C mov ecx, [eax+0x04]
        c.esp = c.esp + 0x18u;  // 0019DD5F add esp, 0x18
        W32(c.esp + 0x1Cu, c.edx);  // 0019DD62 mov [esp+0x1C], edx
        c.edx = R32(c.eax + 0x8u);  // 0019DD66 mov edx, [eax+0x08]
        c.eax = c.esp + 0x1Cu;  // 0019DD69 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0019DD6D push eax
        Push(c, c.ecx);  // 0019DD6E push ecx
        c.eax = c.esp;  // 0019DD6F mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 0019DD71 mov [esp+0x20], esp
        Push(c, 0x1834A0u);  // 0019DD75 push 0x1834A0
        Push(c, 0x0u);  // 0019DD7A push 0x00
        Push(c, 0x0u);  // 0019DD7C push 0x00
        Push(c, 0x0u);  // 0019DD7E push 0x00
        Push(c, 0x0u);  // 0019DD80 push 0x00
        W32(c.esp + 0x3Cu, c.ecx);  // 0019DD82 mov [esp+0x3C], ecx
        W32(c.esp + 0x40u, c.edx);  // 0019DD86 mov [esp+0x40], edx
        W32(c.eax, c.esi);  // 0019DD8A mov [eax], esi
        CallAt(c, 0x001E4F00, 0x0019DD91);  // 0019DD8C call 0x001E4F00
        c.ecx = R32(c.esp + 0x6Cu);  // 0019DD91 mov ecx, [esp+0x6C]
        c.esp = c.esp + 0x18u;  // 0019DD95 add esp, 0x18
        W32(c.esp + 0x1Cu, c.esp);  // 0019DD98 mov [esp+0x1C], esp
        c.eax = c.esp;  // 0019DD9C mov eax, esp
        c.edx = c.esp + 0xFu;  // 0019DD9E lea edx, [esp+0x0F]
        Push(c, c.edx);  // 0019DDA2 push edx
        W32(c.eax, c.ecx);  // 0019DDA3 mov [eax], ecx
        CallAt(c, 0x00190B60, 0x0019DDAA);  // 0019DDA5 call 0x00190B60
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0019DDAA mov al, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 0019DDAC add esp, 0x08
        if ((c.eax & 0xFF) != 0) {  // 0019DDB1 jz 0x0019DF22
            Push(c, 0x0u);  // 0019DDB7 push 0x00
            c.eax = c.esp + 0x2Cu;  // 0019DDB9 lea eax, [esp+0x2C]
            Push(c, c.eax);  // 0019DDBD push eax
            c.ecx = c.esp + 0x18u;  // 0019DDBE lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0019DDC2 push ecx
            CallAt(c, R32(0x9222F0u), 0x0019DDC9);  // 0019DDC3 call [0x009222F0]
            c.edx = R32(c.esp + 0x5Cu);  // 0019DDC9 mov edx, [esp+0x5C]
            Push(c, c.edx);  // 0019DDCD push edx
            c.esi = c.eax;  // 0019DDCE mov esi, eax
            CallAt(c, 0x0011DB20, 0x0019DDD5);  // 0019DDD0 call 0x0011DB20
            c.esp = c.esp + 0x10u;  // 0019DDD5 add esp, 0x10
            if (c.eax == 0) {  // 0019DDDA jnz 0x0019DDE1
                c.eax = 0x922E94u;  // 0019DDDC mov eax, 0x922E94
            }
            Push(c, 0x3BFCF651u);  // 0019DDE1 push 0x3BFCF651
            c.ecx = c.eax;  // 0019DDE6 mov ecx, eax
            CallAt(c, 0x00458DA0, 0x0019DDED);  // 0019DDE8 call 0x00458DA0
            Push(c, 0x0u);  // 0019DDED push 0x00
            Push(c, c.eax);  // 0019DDEF push eax
            Push(c, c.esi);  // 0019DDF0 push esi
            CallAt(c, R32(0x922548u), 0x0019DDF7);  // 0019DDF1 call [0x00922548]
            c.esp = c.esp + 0xCu;  // 0019DDF7 add esp, 0x0C
            Push(c, 0x825E98u);  // 0019DDFA push 0x825E98
            c.ecx = c.esp + 0x18u;  // 0019DDFF lea ecx, [esp+0x18]
            CallAt(c, 0x0011EB50, 0x0019DE08);  // 0019DE03 call 0x0011EB50
            LoadSS(c, 0, R32(0x922EB8u));  // 0019DE08 movss xmm0, dword ptr [0x00922EB8]
            c.edx = R32(c.esp + 0x50u);  // 0019DE10 mov edx, [esp+0x50]
            c.eax = c.esp + 0x14u;  // 0019DE14 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0019DE18 push eax
            c.ecx = c.esp + 0x20u;  // 0019DE19 lea ecx, [esp+0x20]
            Push(c, c.ecx);  // 0019DE1D push ecx
            Push(c, c.edx);  // 0019DE1E push edx
            W8(c.esp + 0x54u, uint8_t(0x2u));  // 0019DE1F mov byte ptr [esp+0x54], 0x02
            W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0019DE24 movss [esp+0x28], xmm0
            W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0019DE2A movss [esp+0x2C], xmm0
            W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0019DE30 movss [esp+0x30], xmm0
            CallAt(c, R32(0x92261Cu), 0x0019DE3C);  // 0019DE36 call [0x0092261C]
            c.ecx = R32(c.esp + 0x28u);  // 0019DE3C mov ecx, [esp+0x28]
            c.edx = R32(c.esp + 0x2Cu);  // 0019DE40 mov edx, [esp+0x2C]
            c.eax = c.esp;  // 0019DE44 mov eax, esp
            W32(c.eax, c.ecx);  // 0019DE46 mov [eax], ecx
            c.ecx = R32(c.esp + 0x30u);  // 0019DE48 mov ecx, [esp+0x30]
            W32(c.eax + 0x4u, c.edx);  // 0019DE4C mov [eax+0x04], edx
            Push(c, c.esi);  // 0019DE4F push esi
            W32(c.eax + 0x8u, c.ecx);  // 0019DE50 mov [eax+0x08], ecx
            CallAt(c, R32(0x922B24u), 0x0019DE59);  // 0019DE53 call [0x00922B24]
            c.esp = c.esp + 0x10u;  // 0019DE59 add esp, 0x10
            c.ecx = c.esp + 0x14u;  // 0019DE5C lea ecx, [esp+0x14]
            W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0019DE60 mov byte ptr [esp+0x48], bl
            CallAt(c, 0x0011D640, 0x0019DE69);  // 0019DE64 call 0x0011D640
            Push(c, 0x825E98u);  // 0019DE69 push 0x825E98
            c.ecx = c.esp + 0x18u;  // 0019DE6E lea ecx, [esp+0x18]
            CallAt(c, 0x0011EB50, 0x0019DE77);  // 0019DE72 call 0x0011EB50
            LoadSS(c, 0, R32(0x922EB8u));  // 0019DE77 movss xmm0, dword ptr [0x00922EB8]
            c.ecx = R32(c.esp + 0x50u);  // 0019DE7F mov ecx, [esp+0x50]
            c.edx = c.esp + 0x14u;  // 0019DE83 lea edx, [esp+0x14]
            Push(c, c.edx);  // 0019DE87 push edx
            c.eax = c.esp + 0x20u;  // 0019DE88 lea eax, [esp+0x20]
            Push(c, c.eax);  // 0019DE8C push eax
            Push(c, c.ecx);  // 0019DE8D push ecx
            W8(c.esp + 0x54u, uint8_t(0x3u));  // 0019DE8E mov byte ptr [esp+0x54], 0x03
            W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0019DE93 movss [esp+0x28], xmm0
            W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0019DE99 movss [esp+0x2C], xmm0
            W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0019DE9F movss [esp+0x30], xmm0
            CallAt(c, R32(0x922620u), 0x0019DEAB);  // 0019DEA5 call [0x00922620]
            c.eax = R32(c.esp + 0x28u);  // 0019DEAB mov eax, [esp+0x28]
            c.ecx = R32(c.esp + 0x2Cu);  // 0019DEAF mov ecx, [esp+0x2C]
            c.edx = c.esp;  // 0019DEB3 mov edx, esp
            W32(c.edx, c.eax);  // 0019DEB5 mov [edx], eax
            c.eax = R32(c.esp + 0x30u);  // 0019DEB7 mov eax, [esp+0x30]
            W32(c.edx + 0x4u, c.ecx);  // 0019DEBB mov [edx+0x04], ecx
            Push(c, c.esi);  // 0019DEBE push esi
            W32(c.edx + 0x8u, c.eax);  // 0019DEBF mov [edx+0x08], eax
            CallAt(c, R32(0x922BA4u), 0x0019DEC8);  // 0019DEC2 call [0x00922BA4]
            c.esp = c.esp + 0x10u;  // 0019DEC8 add esp, 0x10
            c.ecx = c.esp + 0x14u;  // 0019DECB lea ecx, [esp+0x14]
            W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0019DECF mov byte ptr [esp+0x48], bl
            CallAt(c, 0x0011D640, 0x0019DED8);  // 0019DED3 call 0x0011D640
            c.ecx = R32(c.esp + 0x50u);  // 0019DED8 mov ecx, [esp+0x50]
            Push(c, c.ecx);  // 0019DEDC push ecx
            c.edx = c.esp + 0x38u;  // 0019DEDD lea edx, [esp+0x38]
            Push(c, c.edx);  // 0019DEE1 push edx
            CallAt(c, R32(0x922CD8u), 0x0019DEE8);  // 0019DEE2 call [0x00922CD8]
            c.ecx = R32(c.eax);  // 0019DEE8 mov ecx, [eax]
            c.edx = R32(c.eax + 0x4u);  // 0019DEEA mov edx, [eax+0x04]
            c.eax = R32(c.eax + 0x8u);  // 0019DEED mov eax, [eax+0x08]
            c.esp = c.esp + 0x8u;  // 0019DEF0 add esp, 0x08
            W32(c.esp + 0x1Cu, c.ecx);  // 0019DEF3 mov [esp+0x1C], ecx
            c.ecx = c.esp + 0x1Cu;  // 0019DEF7 lea ecx, [esp+0x1C]
            Push(c, c.ecx);  // 0019DEFB push ecx
            W32(c.esp + 0x24u, c.edx);  // 0019DEFC mov [esp+0x24], edx
            W32(c.esp + 0x28u, c.eax);  // 0019DF00 mov [esp+0x28], eax
            Push(c, c.ecx);  // 0019DF04 push ecx
            c.eax = c.esp;  // 0019DF05 mov eax, esp
            W32(c.esp + 0x20u, c.esp);  // 0019DF07 mov [esp+0x20], esp
            Push(c, 0x1834A0u);  // 0019DF0B push 0x1834A0
            Push(c, 0x0u);  // 0019DF10 push 0x00
            Push(c, 0x0u);  // 0019DF12 push 0x00
            Push(c, 0x0u);  // 0019DF14 push 0x00
            Push(c, 0x0u);  // 0019DF16 push 0x00
            W32(c.eax, c.esi);  // 0019DF18 mov [eax], esi
            CallAt(c, 0x001E4F00, 0x0019DF1F);  // 0019DF1A call 0x001E4F00
            c.esp = c.esp + 0x1Cu;  // 0019DF1F add esp, 0x1C
        }
        Push(c, 0x3D4CCCCDu);  // 0019DF22 push 0x3D4CCCCD
        CallAt(c, 0x0011E4F0, 0x0019DF2C);  // 0019DF27 call 0x0011E4F0
        c.edx = R32(c.esp + 0x54u);  // 0019DF2C mov edx, [esp+0x54]
        c.eax = c.esp;  // 0019DF30 mov eax, esp
        W32(c.eax, c.edx);  // 0019DF32 mov [eax], edx
        c.eax = c.esp + 0xFu;  // 0019DF34 lea eax, [esp+0x0F]
        W32(c.esp + 0x1Cu, c.esp);  // 0019DF38 mov [esp+0x1C], esp
        Push(c, c.eax);  // 0019DF3C push eax
        CallAt(c, 0x00190B60, 0x0019DF42);  // 0019DF3D call 0x00190B60
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0019DF42 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 0019DF44 add esp, 0x08
        if ((c.ecx & 0xFF) != 0) {  // 0019DF49 jz 0x0019DFAF
            Push(c, 0x825E98u);  // 0019DF4B push 0x825E98
            c.ecx = c.esp + 0x18u;  // 0019DF50 lea ecx, [esp+0x18]
            CallAt(c, 0x0011EB50, 0x0019DF59);  // 0019DF54 call 0x0011EB50
            c.ecx = R32(c.esp + 0x50u);  // 0019DF59 mov ecx, [esp+0x50]
            Push(c, c.ecx);  // 0019DF5D push ecx
            W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 0019DF5E mov byte ptr [esp+0x4C], 0x04
            CallAt(c, 0x0011DB20, 0x0019DF68);  // 0019DF63 call 0x0011DB20
            c.esp = c.esp + 0x4u;  // 0019DF68 add esp, 0x04
            if (c.eax == 0) {  // 0019DF6D jnz 0x0019DF74
                c.eax = 0x922E94u;  // 0019DF6F mov eax, 0x922E94
            }
            Push(c, 0x3BFCF651u);  // 0019DF74 push 0x3BFCF651
            c.ecx = c.eax;  // 0019DF79 mov ecx, eax
            CallAt(c, 0x00458DA0, 0x0019DF80);  // 0019DF7B call 0x00458DA0
            c.edx = c.esp + 0x14u;  // 0019DF80 lea edx, [esp+0x14]
            Push(c, c.edx);  // 0019DF84 push edx
            Push(c, c.eax);  // 0019DF85 push eax
            c.eax = R32(c.esp + 0x58u);  // 0019DF86 mov eax, [esp+0x58]
            Push(c, c.eax);  // 0019DF8A push eax
            CallAt(c, R32(0x9224D8u), 0x0019DF91);  // 0019DF8B call [0x009224D8]
            c.esp = c.esp + 0xCu;  // 0019DF91 add esp, 0x0C
            c.ecx = c.esp + 0x14u;  // 0019DF94 lea ecx, [esp+0x14]
            W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0019DF98 mov byte ptr [esp+0x48], bl
            CallAt(c, 0x0011D640, 0x0019DFA1);  // 0019DF9C call 0x0011D640
            Push(c, 0x3BFCF651u);  // 0019DFA1 push 0x3BFCF651
            c.ecx = c.esp + 0x54u;  // 0019DFA6 lea ecx, [esp+0x54]
            CallAt(c, 0x0011EB30, 0x0019DFAF);  // 0019DFAA call 0x0011EB30
        }
        Push(c, 0x82DFEBu);  // 0019DFAF push 0x82DFEB
        c.ecx = c.esp + 0x18u;  // 0019DFB4 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0019DFBD);  // 0019DFB8 call 0x0011EB50
        c.ecx = R32(c.esp + 0x50u);  // 0019DFBD mov ecx, [esp+0x50]
        Push(c, c.ecx);  // 0019DFC1 push ecx
        W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 0019DFC2 mov byte ptr [esp+0x4C], 0x05
        CallAt(c, 0x0011DB20, 0x0019DFCC);  // 0019DFC7 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019DFCC add esp, 0x04
        if (c.eax == 0) {  // 0019DFD1 jnz 0x0019DFD8
            c.eax = 0x922E94u;  // 0019DFD3 mov eax, 0x922E94
        }
        Push(c, 0xAEE61F94u);  // 0019DFD8 push 0xAEE61F94
        c.ecx = c.eax;  // 0019DFDD mov ecx, eax
        CallAt(c, 0x00458DA0, 0x0019DFE4);  // 0019DFDF call 0x00458DA0
        c.edx = c.esp + 0x14u;  // 0019DFE4 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0019DFE8 push edx
        Push(c, c.eax);  // 0019DFE9 push eax
        c.eax = R32(c.esp + 0x58u);  // 0019DFEA mov eax, [esp+0x58]
        Push(c, c.eax);  // 0019DFEE push eax
        CallAt(c, R32(0x9224D8u), 0x0019DFF5);  // 0019DFEF call [0x009224D8]
        c.esp = c.esp + 0xCu;  // 0019DFF5 add esp, 0x0C
        c.ecx = c.esp + 0x14u;  // 0019DFF8 lea ecx, [esp+0x14]
        W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0019DFFC mov byte ptr [esp+0x48], bl
        CallAt(c, 0x0011D640, 0x0019E005);  // 0019E000 call 0x0011D640
        Push(c, 0xAEE61F94u);  // 0019E005 push 0xAEE61F94
        c.ecx = c.esp + 0x54u;  // 0019E00A lea ecx, [esp+0x54]
        CallAt(c, 0x0011EB30, 0x0019E013);  // 0019E00E call 0x0011EB30
        c.ecx = c.esp + 0x10u;  // 0019E013 lea ecx, [esp+0x10]
        W8(c.esp + 0x48u, uint8_t(0x0u));  // 0019E017 mov byte ptr [esp+0x48], 0x00
        CallAt(c, 0x0011D640, 0x0019E021);  // 0019E01C call 0x0011D640
        c.ecx = c.esp + 0xCu;  // 0019E021 lea ecx, [esp+0x0C]
        W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0019E025 mov dword ptr [esp+0x48], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0019E032);  // 0019E02D call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x40u);  // 0019E032 mov ecx, [esp+0x40]
    c.esi = Pop(c);  // 0019E036 pop esi
    W32(c.fs_base, c.ecx);  // 0019E037 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0019E03E pop ebx
    c.esp = c.esp + 0x44u;  // 0019E03F add esp, 0x44
    return Ret(c);  // 0019E042 ret
}

// BroScr_AnimScript_Turret_2 (001B6600): the turret animscript for an MG42 gunner: burst and delay times from the turret's fields or the mode's defaults, then fire and aim states in turn (BroScr_TurretStateChangeAfterTime) until killed
void BroScr_AnimScript_Turret_2(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001B6600 push 0xFFFFFFFF
    Push(c, 0x370F0Eu);  // 001B6602 push 0x370F0E
    c.eax = R32(c.fs_base);  // 001B6607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001B660D push eax
    W32(c.fs_base, c.esp);  // 001B660E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 001B6615 sub esp, 0x18
    Push(c, c.ebx);  // 001B6618 push ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 001B6619 mov ebx, [esp+0x2C]
    Push(c, c.ebp);  // 001B661D push ebp
    Push(c, c.esi);  // 001B661E push esi
    Push(c, c.edi);  // 001B661F push edi
    Push(c, 0x7B4E7F7u);  // 001B6620 push 0x7B4E7F7
    Push(c, c.ebx);  // 001B6625 push ebx
    CallAt(c, R32(0x922188u), 0x001B662C);  // 001B6626 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001B662C add esp, 0x08
    c.eax = 0xEF68C4D4u;  // 001B662F mov eax, 0xEF68C4D4
    Push(c, c.eax);  // 001B6634 push eax
    Push(c, c.ecx);  // 001B6635 push ecx
    c.eax = c.esp;  // 001B6636 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001B6638 mov [esp+0x40], esp
    W32(c.eax, c.ebx);  // 001B663C mov [eax], ebx
    CallAt(c, 0x001A1F50, 0x001B6643);  // 001B663E call 0x001A1F50
    c.esp = c.esp + 0x8u;  // 001B6643 add esp, 0x08
    c.eax = 0x36B1A5u;  // 001B6646 mov eax, 0x36B1A5
    Push(c, c.eax);  // 001B664B push eax
    Push(c, c.ecx);  // 001B664C push ecx
    c.eax = c.esp;  // 001B664D mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001B664F mov [esp+0x40], esp
    W32(c.eax, c.ebx);  // 001B6653 mov [eax], ebx
    CallAt(c, 0x001AD3F0, 0x001B665A);  // 001B6655 call 0x001AD3F0
    Push(c, c.ebx);  // 001B665A push ebx
    CallAt(c, 0x0011DB20, 0x001B6660);  // 001B665B call 0x0011DB20
    c.esi = c.eax;  // 001B6660 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001B6662 add esp, 0x0C
    if (c.esi == 0) {  // 001B6667 jnz 0x001B666E
        c.esi = 0x922E94u;  // 001B6669 mov esi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001B666E push 0x175567A8
    c.ecx = c.esi;  // 001B6673 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B667A);  // 001B6675 call 0x0011DB70
    if (c.eax == 0) {  // 001B667C jnz 0x001B6690
        c.eax = R32(0x922EB4u);  // 001B667E mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B6683 push eax
        Push(c, 0x175567A8u);  // 001B6684 push 0x175567A8
        c.ecx = c.esi;  // 001B6689 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B6690);  // 001B668B call 0x0011EA10
    }
    c.esi = R32(c.esp + 0x48u);  // 001B6690 mov esi, [esp+0x48]
    Push(c, c.ecx);  // 001B6694 push ecx
    W32(c.eax, 0x371AB2u);  // 001B6695 mov dword ptr [eax], 0x371AB2
    c.eax = c.esp;  // 001B669B mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001B669D mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001B66A1 mov [eax], esi
    c.eax = c.esp + 0x3Cu;  // 001B66A3 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 001B66A7 push eax
    CallAt(c, 0x00190540, 0x001B66AD);  // 001B66A8 call 0x00190540
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001B66AD mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B66AF add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 001B66B4 push ecx
    W32(c.esp + 0x3Cu, c.esp);  // 001B66B5 mov [esp+0x3C], esp
    if (ua != 0) {  // 001B66B9 jz 0x001B66CF
        c.eax = c.esp;  // 001B66BB mov eax, esp
        W32(c.eax, c.esi);  // 001B66BD mov [eax], esi
        CallAt(c, 0x001904F0, 0x001B66C4);  // 001B66BF call 0x001904F0
        c.ecx = R32(c.eax);  // 001B66C4 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001B66C6 add esp, 0x04
        W32(c.esp + 0x18u, c.ecx);  // 001B66C9 mov [esp+0x18], ecx
        goto loc_001B66EE;  // 001B66CD jmp 0x001B66EE
    }
    c.ecx = c.esp;  // 001B66CF mov ecx, esp
    Push(c, 0x839EF0u);  // 001B66D1 push 0x839EF0
    CallAt(c, 0x0011EB50, 0x001B66DB);  // 001B66D6 call 0x0011EB50
    c.edx = c.esp + 0x3Cu;  // 001B66DB lea edx, [esp+0x3C]
    Push(c, c.edx);  // 001B66DF push edx
    CallAt(c, 0x00181810, 0x001B66E5);  // 001B66E0 call 0x00181810
    c.eax = R32(c.eax);  // 001B66E5 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 001B66E7 add esp, 0x08
    W32(c.esp + 0x18u, c.eax);  // 001B66EA mov [esp+0x18], eax
loc_001B66EE:
    Push(c, c.ecx);  // 001B66EE push ecx
    W32(c.esp + 0x3Cu, c.esp);  // 001B66EF mov [esp+0x3C], esp
    c.eax = c.esp;  // 001B66F3 mov eax, esp
    c.ecx = c.esp + 0x3Cu;  // 001B66F5 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001B66F9 push ecx
    W32(c.eax, c.esi);  // 001B66FA mov [eax], esi
    CallAt(c, 0x0018FB60, 0x001B6701);  // 001B66FC call 0x0018FB60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001B6701 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B6703 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 001B6708 push ecx
    W32(c.esp + 0x3Cu, c.esp);  // 001B6709 mov [esp+0x3C], esp
    if (ua != 0) {  // 001B670D jz 0x001B672D
        c.eax = c.esp;  // 001B670F mov eax, esp
        W32(c.eax, c.esi);  // 001B6711 mov [eax], esi
        CallAt(c, 0x0018FB10, 0x001B6718);  // 001B6713 call 0x0018FB10
        LoadSS(c, 0, R32(c.eax));  // 001B6718 movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 001B671C subss xmm0, [esp+0x1C]
        c.esp = c.esp + 0x4u;  // 001B6722 add esp, 0x04
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001B6725 movss [esp+0x20], xmm0
        goto loc_001B674C;  // 001B672B jmp 0x001B674C
    }
    c.ecx = c.esp;  // 001B672D mov ecx, esp
    Push(c, 0x825D00u);  // 001B672F push 0x825D00
    CallAt(c, 0x0011EB50, 0x001B6739);  // 001B6734 call 0x0011EB50
    c.edx = c.esp + 0x3Cu;  // 001B6739 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 001B673D push edx
    CallAt(c, 0x00181810, 0x001B6743);  // 001B673E call 0x00181810
    c.eax = R32(c.eax);  // 001B6743 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 001B6745 add esp, 0x08
    W32(c.esp + 0x20u, c.eax);  // 001B6748 mov [esp+0x20], eax
loc_001B674C:
    Push(c, c.ecx);  // 001B674C push ecx
    W32(c.esp + 0x3Cu, c.esp);  // 001B674D mov [esp+0x3C], esp
    c.eax = c.esp;  // 001B6751 mov eax, esp
    c.ecx = c.esp + 0x3Cu;  // 001B6753 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001B6757 push ecx
    W32(c.eax, c.esi);  // 001B6758 mov [eax], esi
    CallAt(c, 0x00194680, 0x001B675F);  // 001B675A call 0x00194680
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001B675F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B6761 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 001B6766 push ecx
    W32(c.esp + 0x3Cu, c.esp);  // 001B6767 mov [esp+0x3C], esp
    if (ua != 0) {  // 001B676B jz 0x001B6781
        c.eax = c.esp;  // 001B676D mov eax, esp
        W32(c.eax, c.esi);  // 001B676F mov [eax], esi
        CallAt(c, 0x00194630, 0x001B6776);  // 001B6771 call 0x00194630
        c.edx = R32(c.eax);  // 001B6776 mov edx, [eax]
        c.esp = c.esp + 0x4u;  // 001B6778 add esp, 0x04
        W32(c.esp + 0x14u, c.edx);  // 001B677B mov [esp+0x14], edx
        goto loc_001B67A0;  // 001B677F jmp 0x001B67A0
    }
    c.ecx = c.esp;  // 001B6781 mov ecx, esp
    Push(c, 0x825CF8u);  // 001B6783 push 0x825CF8
    CallAt(c, 0x0011EB50, 0x001B678D);  // 001B6788 call 0x0011EB50
    c.eax = c.esp + 0x3Cu;  // 001B678D lea eax, [esp+0x3C]
    Push(c, c.eax);  // 001B6791 push eax
    CallAt(c, 0x00181810, 0x001B6797);  // 001B6792 call 0x00181810
    c.ecx = R32(c.eax);  // 001B6797 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001B6799 add esp, 0x08
    W32(c.esp + 0x14u, c.ecx);  // 001B679C mov [esp+0x14], ecx
loc_001B67A0:
    Push(c, c.ecx);  // 001B67A0 push ecx
    W32(c.esp + 0x3Cu, c.esp);  // 001B67A1 mov [esp+0x3C], esp
    c.eax = c.esp;  // 001B67A5 mov eax, esp
    c.edx = c.esp + 0x3Cu;  // 001B67A7 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 001B67AB push edx
    W32(c.eax, c.esi);  // 001B67AC mov [eax], esi
    CallAt(c, 0x00193360, 0x001B67B3);  // 001B67AE call 0x00193360
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001B67B3 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B67B5 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 001B67BA push ecx
    W32(c.esp + 0x3Cu, c.esp);  // 001B67BB mov [esp+0x3C], esp
    if (ua != 0) {  // 001B67BF jz 0x001B67DF
        c.eax = c.esp;  // 001B67C1 mov eax, esp
        W32(c.eax, c.esi);  // 001B67C3 mov [eax], esi
        CallAt(c, 0x00193310, 0x001B67CA);  // 001B67C5 call 0x00193310
        LoadSS(c, 0, R32(c.eax));  // 001B67CA movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 001B67CE subss xmm0, [esp+0x18]
        c.esp = c.esp + 0x4u;  // 001B67D4 add esp, 0x04
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001B67D7 movss [esp+0x1C], xmm0
        goto loc_001B67FE;  // 001B67DD jmp 0x001B67FE
    }
    c.ecx = c.esp;  // 001B67DF mov ecx, esp
    Push(c, 0x825CECu);  // 001B67E1 push 0x825CEC
    CallAt(c, 0x0011EB50, 0x001B67EB);  // 001B67E6 call 0x0011EB50
    c.eax = c.esp + 0x3Cu;  // 001B67EB lea eax, [esp+0x3C]
    Push(c, c.eax);  // 001B67EF push eax
    CallAt(c, 0x00181810, 0x001B67F5);  // 001B67F0 call 0x00181810
    c.ecx = R32(c.eax);  // 001B67F5 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001B67F7 add esp, 0x08
    W32(c.esp + 0x1Cu, c.ecx);  // 001B67FA mov [esp+0x1C], ecx
loc_001B67FE:
    CallAt(c, R32(0x9223C4u), 0x001B6804);  // 001B67FE call [0x009223C4]
    Push(c, 0x82C0E0u);  // 001B6804 push 0x82C0E0
    c.ecx = c.esp + 0x14u;  // 001B6809 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 001B680D mov edi, eax
    CallAt(c, 0x0011EB50, 0x001B6814);  // 001B680F call 0x0011EB50
    c.ebp = R32(c.esp + 0x40u);  // 001B6814 mov ebp, [esp+0x40]
    W32(c.esp + 0x30u, 0x0u);  // 001B6818 mov dword ptr [esp+0x30], 0x00
loc_001B6820:
    CallAt(c, R32(0x9223C4u), 0x001B6826);  // 001B6820 call [0x009223C4]
    c.edx = c.edi;  // 001B6826 mov edx, edi
    c.edx = c.edx - c.eax;  // 001B6828 sub edx, eax
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 001B682A cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 001B682E mulss xmm0, [0x0083EB4C]
    Push(c, c.esi);  // 001B6836 push esi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001B6837 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922614u), 0x001B6843);  // 001B683D call [0x00922614]
    c.esp = c.esp + 0x4u;  // 001B6843 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_001B696D;  // 001B6848 jz 0x001B696D
    c.xmm[0] = X86Xmm{};  // 001B684E xorps xmm0, xmm0
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x38u))) goto loc_001B696D;  // 001B6856 jb 0x001B696D
    c.eax = c.esp + 0x10u;  // 001B685C lea eax, [esp+0x10]
    Push(c, 0x82C09Cu);  // 001B6860 push 0x82C09C
    Push(c, c.eax);  // 001B6865 push eax
    CallAt(c, 0x0011D7C0, 0x001B686B);  // 001B6866 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001B686B add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 001B6870 jnz 0x001B68A3
        Push(c, 0x82C09Cu);  // 001B6872 push 0x82C09C
        c.ecx = c.esp + 0x14u;  // 001B6877 lea ecx, [esp+0x14]
        CallAt(c, 0x0011DD20, 0x001B6880);  // 001B687B call 0x0011DD20
        c.edx = R32(c.esp + 0x3Cu);  // 001B6880 mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x48u;  // 001B6884 lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 001B6888 push ecx
        Push(c, c.ecx);  // 001B6889 push ecx
        c.eax = c.esp;  // 001B688A mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 001B688C mov [esp+0x48], esp
        Push(c, c.edx);  // 001B6890 push edx
        Push(c, 0x0u);  // 001B6891 push 0x00
        Push(c, 0x0u);  // 001B6893 push 0x00
        Push(c, 0x0u);  // 001B6895 push 0x00
        Push(c, 0x0u);  // 001B6897 push 0x00
        W32(c.eax, c.ebx);  // 001B6899 mov [eax], ebx
        CallAt(c, 0x004B09E0, 0x001B68A0);  // 001B689B call 0x004B09E0
        c.esp = c.esp + 0x1Cu;  // 001B68A0 add esp, 0x1C
    }
    c.eax = R32(c.esp + 0x1Cu);  // 001B68A3 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 001B68A7 push eax
    CallAt(c, R32(0x922230u), 0x001B68AE);  // 001B68A8 call [0x00922230]
    c.ecx = R32(c.esp + 0x18u);  // 001B68AE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 001B68B2 add esp, 0x04
    c.edx = c.esp + 0x48u;  // 001B68B5 lea edx, [esp+0x48]
    Push(c, c.edx);  // 001B68B9 push edx
    c.eax = c.esp + 0x3Cu;  // 001B68BA lea eax, [esp+0x3C]
    Push(c, c.eax);  // 001B68BE push eax
    Push(c, c.ecx);  // 001B68BF push ecx
    c.eax = c.esp;  // 001B68C0 mov eax, esp
    W32(c.esp + 0x4Cu, c.ecx);  // 001B68C2 mov [esp+0x4C], ecx
    x87_push(c, double(F(c.esp + 0x4Cu)));  // 001B68C6 fld [esp+0x4C]
    W32(c.esp + 0x4Cu, c.esp);  // 001B68CA mov [esp+0x4C], esp
    Push(c, 0x182700u);  // 001B68CE push 0x182700
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 001B68D3 fadd st0, st1
    Push(c, 0x0u);  // 001B68D5 push 0x00
    Push(c, 0x0u);  // 001B68D7 push 0x00
    FstpF(c, c.esp + 0x50u);  // 001B68D9 fstp [esp+0x50]
    Push(c, 0x0u);  // 001B68DD push 0x00
    Push(c, 0x0u);  // 001B68DF push 0x00
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001B68E1 fstp st0
    W32(c.eax, c.ebx);  // 001B68E3 mov [eax], ebx
    CallAt(c, 0x001E4C80, 0x001B68EA);  // 001B68E5 call 0x001E4C80
    c.esp = c.esp + 0x20u;  // 001B68EA add esp, 0x20
    c.eax = 0xEB04625Eu;  // 001B68ED mov eax, 0xEB04625E
    Push(c, c.eax);  // 001B68F2 push eax
    Push(c, c.ecx);  // 001B68F3 push ecx
    c.eax = c.esp;  // 001B68F4 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 001B68F6 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 001B68FA mov [eax], esi
    CallAt(c, 0x0011E570, 0x001B6901);  // 001B68FC call 0x0011E570
    c.ecx = R32(c.esp + 0x28u);  // 001B6901 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 001B6905 push ecx
    CallAt(c, R32(0x922230u), 0x001B690C);  // 001B6906 call [0x00922230]
    c.edx = R32(c.esp + 0x24u);  // 001B690C mov edx, [esp+0x24]
    FstpF(c, c.esp + 0x30u);  // 001B6910 fstp [esp+0x30]
    W32(c.esp + 0x4Cu, c.edx);  // 001B6914 mov [esp+0x4C], edx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 001B6918 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 001B691E addss xmm0, [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 001B6924 mulss xmm0, [0x0083EB9C]
    c.esp = c.esp + 0xCu;  // 001B692C add esp, 0x0C
    c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001B692F cvttss2si edi, xmm0
    CallAt(c, R32(0x9223C4u), 0x001B6939);  // 001B6933 call [0x009223C4]
    c.edi = c.edi + c.eax;  // 001B6939 add edi, eax
    if (c.ebp == 0) goto loc_001B6820;  // 001B693D jz 0x001B6820
    Push(c, 0x82641Cu);  // 001B6943 push 0x82641C
    c.ecx = c.esp + 0x14u;  // 001B6948 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x001B6951);  // 001B694C call 0x0011DD20
    Push(c, c.ecx);  // 001B6951 push ecx
    c.eax = c.esp;  // 001B6952 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001B6954 mov [esp+0x44], esp
    Push(c, c.ecx);  // 001B6958 push ecx
    W32(c.eax, c.esi);  // 001B6959 mov [eax], esi
    c.eax = c.esp;  // 001B695B mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 001B695D mov [esp+0x48], esp
    W32(c.eax, c.ebx);  // 001B6961 mov [eax], ebx
    CallAt(c, c.ebp, 0x001B6965);  // 001B6963 call ebp
    c.esp = c.esp + 0x8u;  // 001B6965 add esp, 0x08
    goto loc_001B6820;  // 001B6968 jmp 0x001B6820
loc_001B696D:
    c.eax = c.esp + 0x10u;  // 001B696D lea eax, [esp+0x10]
    Push(c, 0x802DA0u);  // 001B6971 push 0x802DA0
    Push(c, c.eax);  // 001B6976 push eax
    CallAt(c, 0x0011D7C0, 0x001B697C);  // 001B6977 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001B697C add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001B69DE;  // 001B6981 jnz 0x001B69DE
    Push(c, 0x802DA0u);  // 001B6983 push 0x802DA0
    c.ecx = c.esp + 0x14u;  // 001B6988 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x001B6991);  // 001B698C call 0x0011DD20
    Push(c, 0x10u);  // 001B6991 push 0x10
    CallAt(c, R32(0x922928u), 0x001B6999);  // 001B6993 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001B6999 add esp, 0x04
    if (c.eax != 0) {  // 001B699E jz 0x001B69B5
        c.ecx = R32(c.esp + 0x44u);  // 001B69A0 mov ecx, [esp+0x44]
        W32(c.eax, 0x7F4A28u);  // 001B69A4 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.ecx);  // 001B69AA mov [eax+0x04], ecx
        W32(c.eax + 0x8u, c.ebx);  // 001B69AD mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.esi);  // 001B69B0 mov [eax+0x0C], esi
        goto loc_001B69B7;  // 001B69B3 jmp 0x001B69B7
    }
    c.eax = 0u;  // 001B69B5 xor eax, eax
loc_001B69B7:
    Push(c, 0x0u);  // 001B69B7 push 0x00
    Push(c, c.eax);  // 001B69B9 push eax
    Push(c, c.ebx);  // 001B69BA push ebx
    Push(c, 0x0u);  // 001B69BB push 0x00
    Push(c, 0x0u);  // 001B69BD push 0x00
    Push(c, 0x0u);  // 001B69BF push 0x00
    CallAt(c, R32(0x922168u), 0x001B69C7);  // 001B69C1 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001B69C7 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x001B69D0);  // 001B69CA call [0x0092218C]
    if ((c.eax & 0xFF) == 0) goto loc_001B69DE;  // 001B69D2 jz 0x001B69DE
    Push(c, 0x0u);  // 001B69D4 push 0x00
    CallAt(c, 0x0011E540, 0x001B69DB);  // 001B69D6 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 001B69DB add esp, 0x04
loc_001B69DE:
    Push(c, 0x14u);  // 001B69DE push 0x14
    CallAt(c, R32(0x922928u), 0x001B69E6);  // 001B69E0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001B69E6 add esp, 0x04
    if (c.eax != 0) {  // 001B69EB jz 0x001B6A09
        c.edx = R32(c.esp + 0x38u);  // 001B69ED mov edx, [esp+0x38]
        W32(c.eax, 0x7F4BFCu);  // 001B69F1 mov dword ptr [eax], 0x7F4BFC
        W32(c.eax + 0x4u, 0x182700u);  // 001B69F7 mov dword ptr [eax+0x04], 0x182700
        W32(c.eax + 0x8u, c.ebx);  // 001B69FE mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edx);  // 001B6A01 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.esi);  // 001B6A04 mov [eax+0x10], esi
        goto loc_001B6A0B;  // 001B6A07 jmp 0x001B6A0B
    }
    c.eax = 0u;  // 001B6A09 xor eax, eax
loc_001B6A0B:
    Push(c, 0x0u);  // 001B6A0B push 0x00
    Push(c, c.eax);  // 001B6A0D push eax
    Push(c, c.ebx);  // 001B6A0E push ebx
    Push(c, 0x0u);  // 001B6A0F push 0x00
    Push(c, 0x0u);  // 001B6A11 push 0x00
    Push(c, 0x0u);  // 001B6A13 push 0x00
    CallAt(c, R32(0x922168u), 0x001B6A1B);  // 001B6A15 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001B6A1B add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x001B6A24);  // 001B6A1E call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001B6A26 jz 0x001B6A32
        Push(c, 0x0u);  // 001B6A28 push 0x00
        CallAt(c, 0x0011E540, 0x001B6A2F);  // 001B6A2A call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001B6A2F add esp, 0x04
    }
    c.eax = 0xEB04625Eu;  // 001B6A32 mov eax, 0xEB04625E
    Push(c, c.eax);  // 001B6A37 push eax
    Push(c, c.ecx);  // 001B6A38 push ecx
    c.eax = c.esp;  // 001B6A39 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 001B6A3B mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 001B6A3F mov [eax], esi
    CallAt(c, 0x0011E570, 0x001B6A46);  // 001B6A41 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001B6A46 add esp, 0x08
    goto loc_001B6820;  // 001B6A49 jmp 0x001B6820
}

// BroScr_AnimScript_Turret_3 (001B8EC0): the same turret animscript for the second gun kind (its state thread is BroScr_TurretStateChangeAfterTime_2)
void BroScr_AnimScript_Turret_3(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001B8EC0 push 0xFFFFFFFF
    Push(c, 0x370FA6u);  // 001B8EC2 push 0x370FA6
    c.eax = R32(c.fs_base);  // 001B8EC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001B8ECD push eax
    W32(c.fs_base, c.esp);  // 001B8ECE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 001B8ED5 sub esp, 0x1C
    Push(c, c.ebx);  // 001B8ED8 push ebx
    c.ebx = R32(c.esp + 0x30u);  // 001B8ED9 mov ebx, [esp+0x30]
    Push(c, c.ebp);  // 001B8EDD push ebp
    Push(c, c.esi);  // 001B8EDE push esi
    Push(c, c.edi);  // 001B8EDF push edi
    Push(c, 0x7B4E7F7u);  // 001B8EE0 push 0x7B4E7F7
    Push(c, c.ebx);  // 001B8EE5 push ebx
    CallAt(c, R32(0x922188u), 0x001B8EEC);  // 001B8EE6 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001B8EEC add esp, 0x08
    c.eax = 0xEF68C4D4u;  // 001B8EEF mov eax, 0xEF68C4D4
    Push(c, c.eax);  // 001B8EF4 push eax
    Push(c, c.ecx);  // 001B8EF5 push ecx
    c.eax = c.esp;  // 001B8EF6 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001B8EF8 mov [esp+0x44], esp
    W32(c.eax, c.ebx);  // 001B8EFC mov [eax], ebx
    CallAt(c, 0x001A1F50, 0x001B8F03);  // 001B8EFE call 0x001A1F50
    c.esp = c.esp + 0x8u;  // 001B8F03 add esp, 0x08
    c.eax = 0x36B1A5u;  // 001B8F06 mov eax, 0x36B1A5
    Push(c, c.eax);  // 001B8F0B push eax
    Push(c, c.ecx);  // 001B8F0C push ecx
    c.eax = c.esp;  // 001B8F0D mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001B8F0F mov [esp+0x44], esp
    W32(c.eax, c.ebx);  // 001B8F13 mov [eax], ebx
    CallAt(c, 0x001AD3F0, 0x001B8F1A);  // 001B8F15 call 0x001AD3F0
    Push(c, c.ebx);  // 001B8F1A push ebx
    CallAt(c, 0x0011DB20, 0x001B8F20);  // 001B8F1B call 0x0011DB20
    c.esi = c.eax;  // 001B8F20 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001B8F22 add esp, 0x0C
    if (c.esi == 0) {  // 001B8F27 jnz 0x001B8F2E
        c.esi = 0x922E94u;  // 001B8F29 mov esi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001B8F2E push 0x175567A8
    c.ecx = c.esi;  // 001B8F33 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B8F3A);  // 001B8F35 call 0x0011DB70
    if (c.eax == 0) {  // 001B8F3C jnz 0x001B8F50
        c.eax = R32(0x922EB4u);  // 001B8F3E mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B8F43 push eax
        Push(c, 0x175567A8u);  // 001B8F44 push 0x175567A8
        c.ecx = c.esi;  // 001B8F49 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B8F50);  // 001B8F4B call 0x0011EA10
    }
    c.esi = R32(c.esp + 0x4Cu);  // 001B8F50 mov esi, [esp+0x4C]
    Push(c, c.ecx);  // 001B8F54 push ecx
    W32(c.eax, 0x371AB2u);  // 001B8F55 mov dword ptr [eax], 0x371AB2
    c.eax = c.esp;  // 001B8F5B mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001B8F5D mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001B8F61 mov [eax], esi
    c.eax = c.esp + 0x40u;  // 001B8F63 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001B8F67 push eax
    CallAt(c, 0x00190540, 0x001B8F6D);  // 001B8F68 call 0x00190540
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001B8F6D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B8F6F add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 001B8F74 push ecx
    W32(c.esp + 0x40u, c.esp);  // 001B8F75 mov [esp+0x40], esp
    if (ua != 0) {  // 001B8F79 jz 0x001B8F8F
        c.eax = c.esp;  // 001B8F7B mov eax, esp
        W32(c.eax, c.esi);  // 001B8F7D mov [eax], esi
        CallAt(c, 0x001904F0, 0x001B8F84);  // 001B8F7F call 0x001904F0
        c.ecx = R32(c.eax);  // 001B8F84 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001B8F86 add esp, 0x04
        W32(c.esp + 0x18u, c.ecx);  // 001B8F89 mov [esp+0x18], ecx
        goto loc_001B8FAE;  // 001B8F8D jmp 0x001B8FAE
    }
    c.ecx = c.esp;  // 001B8F8F mov ecx, esp
    Push(c, 0x839EF0u);  // 001B8F91 push 0x839EF0
    CallAt(c, 0x0011EB50, 0x001B8F9B);  // 001B8F96 call 0x0011EB50
    c.edx = c.esp + 0x40u;  // 001B8F9B lea edx, [esp+0x40]
    Push(c, c.edx);  // 001B8F9F push edx
    CallAt(c, 0x00181810, 0x001B8FA5);  // 001B8FA0 call 0x00181810
    c.eax = R32(c.eax);  // 001B8FA5 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 001B8FA7 add esp, 0x08
    W32(c.esp + 0x18u, c.eax);  // 001B8FAA mov [esp+0x18], eax
loc_001B8FAE:
    Push(c, c.ecx);  // 001B8FAE push ecx
    W32(c.esp + 0x40u, c.esp);  // 001B8FAF mov [esp+0x40], esp
    c.eax = c.esp;  // 001B8FB3 mov eax, esp
    c.ecx = c.esp + 0x40u;  // 001B8FB5 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001B8FB9 push ecx
    W32(c.eax, c.esi);  // 001B8FBA mov [eax], esi
    CallAt(c, 0x0018FB60, 0x001B8FC1);  // 001B8FBC call 0x0018FB60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001B8FC1 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B8FC3 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 001B8FC8 push ecx
    W32(c.esp + 0x40u, c.esp);  // 001B8FC9 mov [esp+0x40], esp
    if (ua != 0) {  // 001B8FCD jz 0x001B8FED
        c.eax = c.esp;  // 001B8FCF mov eax, esp
        W32(c.eax, c.esi);  // 001B8FD1 mov [eax], esi
        CallAt(c, 0x0018FB10, 0x001B8FD8);  // 001B8FD3 call 0x0018FB10
        LoadSS(c, 0, R32(c.eax));  // 001B8FD8 movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 001B8FDC subss xmm0, [esp+0x1C]
        c.esp = c.esp + 0x4u;  // 001B8FE2 add esp, 0x04
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001B8FE5 movss [esp+0x1C], xmm0
        goto loc_001B900C;  // 001B8FEB jmp 0x001B900C
    }
    c.ecx = c.esp;  // 001B8FED mov ecx, esp
    Push(c, 0x825D00u);  // 001B8FEF push 0x825D00
    CallAt(c, 0x0011EB50, 0x001B8FF9);  // 001B8FF4 call 0x0011EB50
    c.edx = c.esp + 0x40u;  // 001B8FF9 lea edx, [esp+0x40]
    Push(c, c.edx);  // 001B8FFD push edx
    CallAt(c, 0x00181810, 0x001B9003);  // 001B8FFE call 0x00181810
    c.eax = R32(c.eax);  // 001B9003 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 001B9005 add esp, 0x08
    W32(c.esp + 0x1Cu, c.eax);  // 001B9008 mov [esp+0x1C], eax
loc_001B900C:
    Push(c, c.ecx);  // 001B900C push ecx
    W32(c.esp + 0x40u, c.esp);  // 001B900D mov [esp+0x40], esp
    c.eax = c.esp;  // 001B9011 mov eax, esp
    c.ecx = c.esp + 0x40u;  // 001B9013 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001B9017 push ecx
    W32(c.eax, c.esi);  // 001B9018 mov [eax], esi
    CallAt(c, 0x00194680, 0x001B901F);  // 001B901A call 0x00194680
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001B901F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B9021 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 001B9026 push ecx
    W32(c.esp + 0x40u, c.esp);  // 001B9027 mov [esp+0x40], esp
    if (ua != 0) {  // 001B902B jz 0x001B9041
        c.eax = c.esp;  // 001B902D mov eax, esp
        W32(c.eax, c.esi);  // 001B902F mov [eax], esi
        CallAt(c, 0x00194630, 0x001B9036);  // 001B9031 call 0x00194630
        c.edx = R32(c.eax);  // 001B9036 mov edx, [eax]
        c.esp = c.esp + 0x4u;  // 001B9038 add esp, 0x04
        W32(c.esp + 0x14u, c.edx);  // 001B903B mov [esp+0x14], edx
        goto loc_001B9060;  // 001B903F jmp 0x001B9060
    }
    c.ecx = c.esp;  // 001B9041 mov ecx, esp
    Push(c, 0x825CF8u);  // 001B9043 push 0x825CF8
    CallAt(c, 0x0011EB50, 0x001B904D);  // 001B9048 call 0x0011EB50
    c.eax = c.esp + 0x40u;  // 001B904D lea eax, [esp+0x40]
    Push(c, c.eax);  // 001B9051 push eax
    CallAt(c, 0x00181810, 0x001B9057);  // 001B9052 call 0x00181810
    c.ecx = R32(c.eax);  // 001B9057 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001B9059 add esp, 0x08
    W32(c.esp + 0x14u, c.ecx);  // 001B905C mov [esp+0x14], ecx
loc_001B9060:
    Push(c, c.ecx);  // 001B9060 push ecx
    W32(c.esp + 0x40u, c.esp);  // 001B9061 mov [esp+0x40], esp
    c.eax = c.esp;  // 001B9065 mov eax, esp
    c.edx = c.esp + 0x40u;  // 001B9067 lea edx, [esp+0x40]
    Push(c, c.edx);  // 001B906B push edx
    W32(c.eax, c.esi);  // 001B906C mov [eax], esi
    CallAt(c, 0x00193360, 0x001B9073);  // 001B906E call 0x00193360
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001B9073 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B9075 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 001B907A push ecx
    W32(c.esp + 0x40u, c.esp);  // 001B907B mov [esp+0x40], esp
    if (ua != 0) {  // 001B907F jz 0x001B909F
        c.eax = c.esp;  // 001B9081 mov eax, esp
        W32(c.eax, c.esi);  // 001B9083 mov [eax], esi
        CallAt(c, 0x00193310, 0x001B908A);  // 001B9085 call 0x00193310
        LoadSS(c, 0, R32(c.eax));  // 001B908A movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 001B908E subss xmm0, [esp+0x18]
        c.esp = c.esp + 0x4u;  // 001B9094 add esp, 0x04
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001B9097 movss [esp+0x3C], xmm0
        goto loc_001B90BE;  // 001B909D jmp 0x001B90BE
    }
    c.ecx = c.esp;  // 001B909F mov ecx, esp
    Push(c, 0x825CECu);  // 001B90A1 push 0x825CEC
    CallAt(c, 0x0011EB50, 0x001B90AB);  // 001B90A6 call 0x0011EB50
    c.eax = c.esp + 0x40u;  // 001B90AB lea eax, [esp+0x40]
    Push(c, c.eax);  // 001B90AF push eax
    CallAt(c, 0x00181810, 0x001B90B5);  // 001B90B0 call 0x00181810
    c.ecx = R32(c.eax);  // 001B90B5 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001B90B7 add esp, 0x08
    W32(c.esp + 0x3Cu, c.ecx);  // 001B90BA mov [esp+0x3C], ecx
loc_001B90BE:
    CallAt(c, R32(0x9223C4u), 0x001B90C4);  // 001B90BE call [0x009223C4]
    Push(c, 0x82C0E0u);  // 001B90C4 push 0x82C0E0
    c.ecx = c.esp + 0x14u;  // 001B90C9 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 001B90CD mov edi, eax
    CallAt(c, 0x0011EB50, 0x001B90D4);  // 001B90CF call 0x0011EB50
    c.ebp = R32(c.esp + 0x44u);  // 001B90D4 mov ebp, [esp+0x44]
    W32(c.esp + 0x34u, 0x0u);  // 001B90D8 mov dword ptr [esp+0x34], 0x00
loc_001B90E0:
    Push(c, c.esi);  // 001B90E0 push esi
    CallAt(c, R32(0x922614u), 0x001B90E7);  // 001B90E1 call [0x00922614]
    c.esp = c.esp + 0x4u;  // 001B90E7 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_001B9211;  // 001B90EC jz 0x001B9211
    CallAt(c, R32(0x9223C4u), 0x001B90F8);  // 001B90F2 call [0x009223C4]
    if (int32_t(c.edi) > int32_t(c.eax)) goto loc_001B9211;  // 001B90FA jnle 0x001B9211
    c.edx = c.esp + 0x10u;  // 001B9100 lea edx, [esp+0x10]
    Push(c, 0x82C09Cu);  // 001B9104 push 0x82C09C
    Push(c, c.edx);  // 001B9109 push edx
    CallAt(c, 0x0011D7C0, 0x001B910F);  // 001B910A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001B910F add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 001B9114 jnz 0x001B9147
        Push(c, 0x82C09Cu);  // 001B9116 push 0x82C09C
        c.ecx = c.esp + 0x14u;  // 001B911B lea ecx, [esp+0x14]
        CallAt(c, 0x0011DD20, 0x001B9124);  // 001B911F call 0x0011DD20
        c.eax = c.esp + 0x4Cu;  // 001B9124 lea eax, [esp+0x4C]
        Push(c, c.eax);  // 001B9128 push eax
        Push(c, c.ecx);  // 001B9129 push ecx
        c.ecx = R32(c.esp + 0x48u);  // 001B912A mov ecx, [esp+0x48]
        c.eax = c.esp;  // 001B912E mov eax, esp
        W32(c.esp + 0x4Cu, c.esp);  // 001B9130 mov [esp+0x4C], esp
        Push(c, c.ecx);  // 001B9134 push ecx
        Push(c, 0x0u);  // 001B9135 push 0x00
        Push(c, 0x0u);  // 001B9137 push 0x00
        Push(c, 0x0u);  // 001B9139 push 0x00
        Push(c, 0x0u);  // 001B913B push 0x00
        W32(c.eax, c.ebx);  // 001B913D mov [eax], ebx
        CallAt(c, 0x004B09E0, 0x001B9144);  // 001B913F call 0x004B09E0
        c.esp = c.esp + 0x1Cu;  // 001B9144 add esp, 0x1C
    }
    c.edx = R32(c.esp + 0x3Cu);  // 001B9147 mov edx, [esp+0x3C]
    Push(c, c.edx);  // 001B914B push edx
    CallAt(c, R32(0x922230u), 0x001B9152);  // 001B914C call [0x00922230]
    c.eax = R32(c.esp + 0x18u);  // 001B9152 mov eax, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 001B9156 add esp, 0x04
    c.ecx = c.esp + 0x4Cu;  // 001B9159 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 001B915D push ecx
    c.edx = c.esp + 0x24u;  // 001B915E lea edx, [esp+0x24]
    Push(c, c.edx);  // 001B9162 push edx
    Push(c, c.ecx);  // 001B9163 push ecx
    W32(c.esp + 0x50u, c.eax);  // 001B9164 mov [esp+0x50], eax
    x87_push(c, double(F(c.esp + 0x50u)));  // 001B9168 fld [esp+0x50]
    c.eax = c.esp;  // 001B916C mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 001B916E mov [esp+0x50], esp
    Push(c, 0x183930u);  // 001B9172 push 0x183930
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 001B9177 fadd st0, st1
    Push(c, 0x0u);  // 001B9179 push 0x00
    Push(c, 0x0u);  // 001B917B push 0x00
    FstpF(c, c.esp + 0x38u);  // 001B917D fstp [esp+0x38]
    Push(c, 0x0u);  // 001B9181 push 0x00
    Push(c, 0x0u);  // 001B9183 push 0x00
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001B9185 fstp st0
    W32(c.eax, c.ebx);  // 001B9187 mov [eax], ebx
    CallAt(c, 0x001E4C80, 0x001B918E);  // 001B9189 call 0x001E4C80
    c.esp = c.esp + 0x20u;  // 001B918E add esp, 0x20
    c.eax = 0xEB04625Eu;  // 001B9191 mov eax, 0xEB04625E
    Push(c, c.eax);  // 001B9196 push eax
    Push(c, c.ecx);  // 001B9197 push ecx
    c.eax = c.esp;  // 001B9198 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001B919A mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 001B919E mov [eax], esi
    CallAt(c, 0x0011E570, 0x001B91A5);  // 001B91A0 call 0x0011E570
    c.eax = R32(c.esp + 0x24u);  // 001B91A5 mov eax, [esp+0x24]
    Push(c, c.eax);  // 001B91A9 push eax
    CallAt(c, R32(0x922230u), 0x001B91B0);  // 001B91AA call [0x00922230]
    c.ecx = R32(c.esp + 0x24u);  // 001B91B0 mov ecx, [esp+0x24]
    FstpF(c, c.esp + 0x30u);  // 001B91B4 fstp [esp+0x30]
    W32(c.esp + 0x50u, c.ecx);  // 001B91B8 mov [esp+0x50], ecx
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 001B91BC movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 001B91C2 addss xmm0, [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 001B91C8 mulss xmm0, [0x0083EB9C]
    c.esp = c.esp + 0xCu;  // 001B91D0 add esp, 0x0C
    c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001B91D3 cvttss2si edi, xmm0
    CallAt(c, R32(0x9223C4u), 0x001B91DD);  // 001B91D7 call [0x009223C4]
    c.edi = c.edi + c.eax;  // 001B91DD add edi, eax
    if (c.ebp == 0) goto loc_001B90E0;  // 001B91E1 jz 0x001B90E0
    Push(c, 0x82641Cu);  // 001B91E7 push 0x82641C
    c.ecx = c.esp + 0x14u;  // 001B91EC lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x001B91F5);  // 001B91F0 call 0x0011DD20
    Push(c, c.ecx);  // 001B91F5 push ecx
    c.eax = c.esp;  // 001B91F6 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 001B91F8 mov [esp+0x48], esp
    Push(c, c.ecx);  // 001B91FC push ecx
    W32(c.eax, c.esi);  // 001B91FD mov [eax], esi
    c.eax = c.esp;  // 001B91FF mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001B9201 mov [esp+0x4C], esp
    W32(c.eax, c.ebx);  // 001B9205 mov [eax], ebx
    CallAt(c, c.ebp, 0x001B9209);  // 001B9207 call ebp
    c.esp = c.esp + 0x8u;  // 001B9209 add esp, 0x08
    goto loc_001B90E0;  // 001B920C jmp 0x001B90E0
loc_001B9211:
    c.edx = c.esp + 0x10u;  // 001B9211 lea edx, [esp+0x10]
    Push(c, 0x802DA0u);  // 001B9215 push 0x802DA0
    Push(c, c.edx);  // 001B921A push edx
    CallAt(c, 0x0011D7C0, 0x001B9220);  // 001B921B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001B9220 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001B9282;  // 001B9225 jnz 0x001B9282
    Push(c, 0x802DA0u);  // 001B9227 push 0x802DA0
    c.ecx = c.esp + 0x14u;  // 001B922C lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x001B9235);  // 001B9230 call 0x0011DD20
    Push(c, 0x10u);  // 001B9235 push 0x10
    CallAt(c, R32(0x922928u), 0x001B923D);  // 001B9237 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001B923D add esp, 0x04
    if (c.eax != 0) {  // 001B9242 jz 0x001B9259
        c.ecx = R32(c.esp + 0x48u);  // 001B9244 mov ecx, [esp+0x48]
        W32(c.eax, 0x7F4A28u);  // 001B9248 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.ecx);  // 001B924E mov [eax+0x04], ecx
        W32(c.eax + 0x8u, c.ebx);  // 001B9251 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.esi);  // 001B9254 mov [eax+0x0C], esi
        goto loc_001B925B;  // 001B9257 jmp 0x001B925B
    }
    c.eax = 0u;  // 001B9259 xor eax, eax
loc_001B925B:
    Push(c, 0x0u);  // 001B925B push 0x00
    Push(c, c.eax);  // 001B925D push eax
    Push(c, c.ebx);  // 001B925E push ebx
    Push(c, 0x0u);  // 001B925F push 0x00
    Push(c, 0x0u);  // 001B9261 push 0x00
    Push(c, 0x0u);  // 001B9263 push 0x00
    CallAt(c, R32(0x922168u), 0x001B926B);  // 001B9265 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001B926B add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x001B9274);  // 001B926E call [0x0092218C]
    if ((c.eax & 0xFF) == 0) goto loc_001B9282;  // 001B9276 jz 0x001B9282
    Push(c, 0x0u);  // 001B9278 push 0x00
    CallAt(c, 0x0011E540, 0x001B927F);  // 001B927A call 0x0011E540
    c.esp = c.esp + 0x4u;  // 001B927F add esp, 0x04
loc_001B9282:
    CallAt(c, R32(0x9223C4u), 0x001B9288);  // 001B9282 call [0x009223C4]
    c.ecx = c.edi;  // 001B9288 mov ecx, edi
    c.ecx = c.ecx - c.eax;  // 001B928A sub ecx, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 001B928C cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 001B9290 mulss xmm0, [0x0083EB4C]
    Push(c, 0x14u);  // 001B9298 push 0x14
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001B929A movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x001B92A6);  // 001B92A0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001B92A6 add esp, 0x04
    if (c.eax != 0) {  // 001B92AB jz 0x001B92C9
        c.edx = R32(c.esp + 0x28u);  // 001B92AD mov edx, [esp+0x28]
        W32(c.eax, 0x7F4BFCu);  // 001B92B1 mov dword ptr [eax], 0x7F4BFC
        W32(c.eax + 0x4u, 0x183930u);  // 001B92B7 mov dword ptr [eax+0x04], 0x183930
        W32(c.eax + 0x8u, c.ebx);  // 001B92BE mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edx);  // 001B92C1 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.esi);  // 001B92C4 mov [eax+0x10], esi
        goto loc_001B92CB;  // 001B92C7 jmp 0x001B92CB
    }
    c.eax = 0u;  // 001B92C9 xor eax, eax
loc_001B92CB:
    Push(c, 0x0u);  // 001B92CB push 0x00
    Push(c, c.eax);  // 001B92CD push eax
    Push(c, c.ebx);  // 001B92CE push ebx
    Push(c, 0x0u);  // 001B92CF push 0x00
    Push(c, 0x0u);  // 001B92D1 push 0x00
    Push(c, 0x0u);  // 001B92D3 push 0x00
    CallAt(c, R32(0x922168u), 0x001B92DB);  // 001B92D5 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001B92DB add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x001B92E4);  // 001B92DE call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001B92E6 jz 0x001B92F2
        Push(c, 0x0u);  // 001B92E8 push 0x00
        CallAt(c, 0x0011E540, 0x001B92EF);  // 001B92EA call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001B92EF add esp, 0x04
    }
    c.eax = 0xEB04625Eu;  // 001B92F2 mov eax, 0xEB04625E
    Push(c, c.eax);  // 001B92F7 push eax
    Push(c, c.ecx);  // 001B92F8 push ecx
    c.eax = c.esp;  // 001B92F9 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001B92FB mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 001B92FF mov [eax], esi
    CallAt(c, 0x0011E570, 0x001B9306);  // 001B9301 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001B9306 add esp, 0x08
    goto loc_001B90E0;  // 001B9309 jmp 0x001B90E0
}

// BroScr_ShootAtTarget (001AB050): (self, entity or point, number of shots, notify..) shoots at a target shot by shot while ammunition and aim allow: accuracy, the turn towards the target and the wait between shots, then the notify
void BroScr_ShootAtTarget(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001AB050 push 0xFFFFFFFF
    Push(c, 0x37082Cu);  // 001AB052 push 0x37082C
    c.eax = R32(c.fs_base);  // 001AB057 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001AB05D push eax
    W32(c.fs_base, c.esp);  // 001AB05E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 001AB065 sub esp, 0x50
    Push(c, c.ebx);  // 001AB068 push ebx
    Push(c, c.ebp);  // 001AB069 push ebp
    Push(c, c.esi);  // 001AB06A push esi
    Push(c, c.edi);  // 001AB06B push edi
    c.ebx = 0u;  // 001AB06C xor ebx, ebx
    Push(c, 0x8260F0u);  // 001AB06E push 0x8260F0
    c.ecx = c.esp + 0x1Cu;  // 001AB073 lea ecx, [esp+0x1C]
    W32(c.esp + 0x6Cu, c.ebx);  // 001AB077 mov [esp+0x6C], ebx
    CallAt(c, 0x0011EB50, 0x001AB080);  // 001AB07B call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 001AB080 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x001AB089);  // 001AB084 call 0x0011D640
    c.eax = R32(c.esp + 0x74u);  // 001AB089 mov eax, [esp+0x74]
    c.edi = R32(c.esp + 0x70u);  // 001AB08D mov edi, [esp+0x70]
    Push(c, c.eax);  // 001AB091 push eax
    Push(c, c.edi);  // 001AB092 push edi
    CallAt(c, R32(0x922188u), 0x001AB099);  // 001AB093 call [0x00922188]
    Push(c, 0x7B4E7F7u);  // 001AB099 push 0x7B4E7F7
    Push(c, c.edi);  // 001AB09E push edi
    CallAt(c, R32(0x922188u), 0x001AB0A5);  // 001AB09F call [0x00922188]
    Push(c, 0x6730AE8u);  // 001AB0A5 push 0x6730AE8
    Push(c, c.edi);  // 001AB0AA push edi
    CallAt(c, R32(0x922188u), 0x001AB0B1);  // 001AB0AB call [0x00922188]
    c.esi = R32(c.esp + 0x9Cu);  // 001AB0B1 mov esi, [esp+0x9C]
    Push(c, c.esi);  // 001AB0B8 push esi
    CallAt(c, R32(0x922214u), 0x001AB0BF);  // 001AB0B9 call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 001AB0BF add esp, 0x1C
    if (c.eax != 0) {  // 001AB0C4 jz 0x001AB0D5
        Push(c, 0x6730AE8u);  // 001AB0C6 push 0x6730AE8
        Push(c, c.esi);  // 001AB0CB push esi
        CallAt(c, R32(0x922188u), 0x001AB0D2);  // 001AB0CC call [0x00922188]
        c.esp = c.esp + 0x8u;  // 001AB0D2 add esp, 0x08
    }
    Push(c, c.ecx);  // 001AB0D5 push ecx
    c.eax = c.esp;  // 001AB0D6 mov eax, esp
    c.ecx = c.esp + 0x74u;  // 001AB0D8 lea ecx, [esp+0x74]
    W32(c.esp + 0x74u, c.esp);  // 001AB0DC mov [esp+0x74], esp
    Push(c, c.ecx);  // 001AB0E0 push ecx
    W32(c.eax, c.edi);  // 001AB0E1 mov [eax], edi
    CallAt(c, 0x001A1CE0, 0x001AB0E8);  // 001AB0E3 call 0x001A1CE0
    c.edx = R32(c.esp + 0x80u);  // 001AB0E8 mov edx, [esp+0x80]
    c.eax = 0u;  // 001AB0EF xor eax, eax
    c.esp = c.esp + 0x8u;  // 001AB0F1 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 001AB0F6 setnle al
    W32(c.esp + 0x18u, c.ebx);  // 001AB0F9 mov [esp+0x18], ebx
    if (c.eax == c.ebx) goto loc_001AB4F3;  // 001AB0FF jz 0x001AB4F3
    c.ebp = R32(c.esp + 0x80u);  // 001AB105 mov ebp, [esp+0x80]
    c.ebx = R32(c.esp + 0x70u);  // 001AB10C mov ebx, [esp+0x70]
loc_001AB110:
    Push(c, c.ecx);  // 001AB110 push ecx
    c.eax = c.esp;  // 001AB111 mov eax, esp
    c.edx = c.esp + 0x74u;  // 001AB113 lea edx, [esp+0x74]
    W32(c.esp + 0x28u, c.esp);  // 001AB117 mov [esp+0x28], esp
    Push(c, c.edx);  // 001AB11B push edx
    W32(c.eax, c.edi);  // 001AB11C mov [eax], edi
    CallAt(c, 0x001976A0, 0x001AB123);  // 001AB11E call 0x001976A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001AB123 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001AB125 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001AB1B0;  // 001AB12A jz 0x001AB1B0
    Push(c, c.edi);  // 001AB130 push edi
    CallAt(c, 0x0011DB20, 0x001AB136);  // 001AB131 call 0x0011DB20
    c.esi = c.eax;  // 001AB136 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001AB138 add esp, 0x04
    if (c.esi == 0) {  // 001AB13D jnz 0x001AB144
        c.esi = 0x922E94u;  // 001AB13F mov esi, 0x922E94
    }
    Push(c, 0xA3B8E90Eu);  // 001AB144 push 0xA3B8E90E
    c.ecx = c.esi;  // 001AB149 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001AB150);  // 001AB14B call 0x0011DB70
    if (c.eax == 0) {  // 001AB152 jnz 0x001AB173
        LoadSS(c, 0, R32(0x922EACu));  // 001AB154 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001AB15C movss [esp+0x1C], xmm0
        c.eax = R32(c.esp + 0x1Cu);  // 001AB162 mov eax, [esp+0x1C]
        Push(c, c.eax);  // 001AB166 push eax
        Push(c, 0xA3B8E90Eu);  // 001AB167 push 0xA3B8E90E
        c.ecx = c.esi;  // 001AB16C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001AB173);  // 001AB16E call 0x0011EA10
    }
    c.ecx = R32(0x922EFCu);  // 001AB173 mov ecx, [0x00922EFC]
    c.eax = R32(c.eax);  // 001AB179 mov eax, [eax]
    c.edx = R32(c.ecx + 0x9Cu);  // 001AB17B mov edx, [ecx+0x9C]
    W32(c.esp + 0x20u, c.eax);  // 001AB181 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001AB185 movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x24u, c.edx);  // 001AB18B mov [esp+0x24], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 001AB194 jbe 0x001AB19D
        c.eax = 0x1u;  // 001AB196 mov eax, 0x01
        goto loc_001AB19F;  // 001AB19B jmp 0x001AB19F
    }
    c.eax = 0u;  // 001AB19D xor eax, eax
loc_001AB19F:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001AB19F cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001AB1AA lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001AB1CA;  // 001AB1AE jp 0x001AB1CA
loc_001AB1B0:
    c.ecx = c.esp + 0x7Cu;  // 001AB1B0 lea ecx, [esp+0x7C]
    Push(c, 0x7F63F0u);  // 001AB1B4 push 0x7F63F0
    Push(c, c.ecx);  // 001AB1B9 push ecx
    CallAt(c, 0x0011D7C0, 0x001AB1BF);  // 001AB1BA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001AB1BF add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001AB4F3;  // 001AB1C4 jz 0x001AB4F3
loc_001AB1CA:
    Push(c, c.edi);  // 001AB1CA push edi
    CallAt(c, 0x0011DB20, 0x001AB1D0);  // 001AB1CB call 0x0011DB20
    c.esi = c.eax;  // 001AB1D0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001AB1D2 add esp, 0x04
    if (c.esi == 0) {  // 001AB1D7 jnz 0x001AB1DE
        c.esi = 0x922E94u;  // 001AB1D9 mov esi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001AB1DE push 0xFEDDBEA
    c.ecx = c.esi;  // 001AB1E3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001AB1EA);  // 001AB1E5 call 0x0011DB70
    if (c.eax == 0) {  // 001AB1EC jnz 0x001AB200
        c.eax = R32(0x922EC0u);  // 001AB1EE mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001AB1F3 push eax
        Push(c, 0xFEDDBEAu);  // 001AB1F4 push 0xFEDDBEA
        c.ecx = c.esi;  // 001AB1F9 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001AB200);  // 001AB1FB call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001AB200 mov eax, [eax]
    c.edx = 0u;  // 001AB202 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001AB206 setnle dl
    c.eax = c.edx;  // 001AB209 mov eax, edx
    if (c.eax == 0) goto loc_001AB4F3;  // 001AB20D jz 0x001AB4F3
    LoadSS(c, 0, R32(0x83EB5Cu));  // 001AB213 movss xmm0, dword ptr [0x0083EB5C]
    W32(c.esp + 0x24u, c.ebx);  // 001AB21B mov [esp+0x24], ebx
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 001AB224 jbe 0x001AB22D
        c.eax = 0x1u;  // 001AB226 mov eax, 0x01
        goto loc_001AB22F;  // 001AB22B jmp 0x001AB22F
    }
    c.eax = 0u;  // 001AB22D xor eax, eax
loc_001AB22F:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001AB22F cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001AB23A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001AB4F3;  // 001AB23E jnp 0x001AB4F3
    Push(c, 0x3D4CCCCDu);  // 001AB244 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x001AB24E);  // 001AB249 call 0x0011E4F0
    c.xmm[0] = X86Xmm{};  // 001AB24E xorps xmm0, xmm0
    c.esi = R32(c.esp + 0x88u);  // 001AB251 mov esi, [esp+0x88]
    c.ebx = R32(0x922EC0u);  // 001AB258 mov ebx, [0x00922EC0]
    Push(c, c.esi);  // 001AB25E push esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001AB25F movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001AB265 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001AB26B movss [esp+0x40], xmm0
    CallAt(c, R32(0x922214u), 0x001AB277);  // 001AB271 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 001AB277 add esp, 0x08
    if (c.eax == 0) goto loc_001AB30E;  // 001AB27C jz 0x001AB30E
    Push(c, c.esi);  // 001AB282 push esi
    CallAt(c, R32(0x922220u), 0x001AB289);  // 001AB283 call [0x00922220]
    LoadSS(c, 0, R32(0x922EB8u));  // 001AB289 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x4u;  // 001AB291 add esp, 0x04
    if (c.eax != 0) {  // 001AB296 jz 0x001AB2D0
        c.eax = c.esp + 0x3Cu;  // 001AB298 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 001AB29C push eax
        Push(c, c.esi);  // 001AB29D push esi
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001AB29E movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001AB2A4 movss [esp+0x48], xmm0
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 001AB2AA movss [esp+0x4C], xmm0
        CallAt(c, R32(0x922528u), 0x001AB2B6);  // 001AB2B0 call [0x00922528]
        c.ecx = R32(c.esp + 0x44u);  // 001AB2B6 mov ecx, [esp+0x44]
        c.edx = R32(c.esp + 0x48u);  // 001AB2BA mov edx, [esp+0x48]
        c.eax = R32(c.esp + 0x4Cu);  // 001AB2BE mov eax, [esp+0x4C]
        W32(c.esp + 0x38u, c.ecx);  // 001AB2C2 mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.edx);  // 001AB2C6 mov [esp+0x3C], edx
        W32(c.esp + 0x40u, c.eax);  // 001AB2CA mov [esp+0x40], eax
        goto loc_001AB306;  // 001AB2CE jmp 0x001AB306
    }
    c.ecx = c.esp + 0x48u;  // 001AB2D0 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 001AB2D4 push ecx
    Push(c, c.esi);  // 001AB2D5 push esi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001AB2D6 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 001AB2DC movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 001AB2E2 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922524u), 0x001AB2EE);  // 001AB2E8 call [0x00922524]
    c.edx = R32(c.esp + 0x50u);  // 001AB2EE mov edx, [esp+0x50]
    c.eax = R32(c.esp + 0x54u);  // 001AB2F2 mov eax, [esp+0x54]
    c.ecx = R32(c.esp + 0x58u);  // 001AB2F6 mov ecx, [esp+0x58]
    W32(c.esp + 0x38u, c.edx);  // 001AB2FA mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 001AB2FE mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.ecx);  // 001AB302 mov [esp+0x40], ecx
loc_001AB306:
    c.esp = c.esp + 0x8u;  // 001AB306 add esp, 0x08
    c.ebx = 0x1u;  // 001AB309 mov ebx, 0x01
loc_001AB30E:
    Push(c, c.ecx);  // 001AB30E push ecx
    c.eax = c.esp;  // 001AB30F mov eax, esp
    c.edx = c.esp + 0x17u;  // 001AB311 lea edx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001AB315 mov [esp+0x28], esp
    Push(c, c.edx);  // 001AB319 push edx
    W32(c.eax, c.edi);  // 001AB31A mov [eax], edi
    CallAt(c, 0x00191680, 0x001AB321);  // 001AB31C call 0x00191680
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001AB321 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001AB323 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001AB3EC;  // 001AB328 jz 0x001AB3EC
    Push(c, c.edi);  // 001AB32E push edi
    CallAt(c, 0x0011DB20, 0x001AB334);  // 001AB32F call 0x0011DB20
    c.esi = c.eax;  // 001AB334 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001AB336 add esp, 0x04
    if (c.esi == 0) {  // 001AB33B jnz 0x001AB342
        c.esi = 0x922E94u;  // 001AB33D mov esi, 0x922E94
    }
    Push(c, 0x33A4EA6Cu);  // 001AB342 push 0x33A4EA6C
    c.ecx = c.esi;  // 001AB347 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001AB34E);  // 001AB349 call 0x0011DB70
    if (c.eax == 0) {  // 001AB350 jnz 0x001AB364
        c.eax = R32(0x922EC0u);  // 001AB352 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001AB357 push eax
        Push(c, 0x33A4EA6Cu);  // 001AB358 push 0x33A4EA6C
        c.ecx = c.esi;  // 001AB35D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001AB364);  // 001AB35F call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_001AB3EC;  // 001AB367 jz 0x001AB3EC
    c.eax = R32(0x922EC0u);  // 001AB36D mov eax, [0x00922EC0]
    Push(c, c.ecx);  // 001AB372 push ecx
    ua = c.ebx; ub = c.eax;
    c.eax = c.esp;  // 001AB375 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001AB377 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 001AB37B mov [eax], edi
    if (ua != ub) {  // 001AB37D jz 0x001AB3D0
        CallAt(c, 0x00197350, 0x001AB384);  // 001AB37F call 0x00197350
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 001AB384 movss xmm0, dword ptr [eax+0x08]
        LoadSS(c, 1, R32(c.eax + 0x4u));  // 001AB389 movss xmm1, dword ptr [eax+0x04]
        LoadSS(c, 2, R32(c.eax));  // 001AB38E movss xmm2, dword ptr [eax]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 001AB392 addss xmm0, [esp+0x3C]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x38u));  // 001AB398 addss xmm1, [esp+0x38]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x34u));  // 001AB39E addss xmm2, [esp+0x34]
        W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 001AB3A4 movss [esp+0x58], xmm2
        c.eax = R32(c.esp + 0x58u);  // 001AB3AA mov eax, [esp+0x58]
        W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 001AB3AE movss [esp+0x5C], xmm1
        c.ecx = R32(c.esp + 0x5Cu);  // 001AB3B4 mov ecx, [esp+0x5C]
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 001AB3B8 movss [esp+0x60], xmm0
        c.edx = R32(c.esp + 0x60u);  // 001AB3BE mov edx, [esp+0x60]
        W32(c.esp + 0x34u, c.eax);  // 001AB3C2 mov [esp+0x34], eax
        W32(c.esp + 0x38u, c.ecx);  // 001AB3C6 mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.edx);  // 001AB3CA mov [esp+0x3C], edx
        goto loc_001AB3E9;  // 001AB3CE jmp 0x001AB3E9
    }
    CallAt(c, 0x00197350, 0x001AB3D5);  // 001AB3D0 call 0x00197350
    c.ecx = R32(c.eax);  // 001AB3D5 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 001AB3D7 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 001AB3DB mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 001AB3DE mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 001AB3E2 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.eax);  // 001AB3E5 mov [esp+0x3C], eax
loc_001AB3E9:
    c.esp = c.esp + 0x4u;  // 001AB3E9 add esp, 0x04
loc_001AB3EC:
    if (c.ebx != R32(0x922EC0u)) {  // 001AB3F2 jz 0x001AB40A
        c.ecx = c.esp + 0x30u;  // 001AB3F4 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 001AB3F8 push ecx
        Push(c, 0x3F800000u);  // 001AB3F9 push 0x3F800000
        Push(c, c.edi);  // 001AB3FE push edi
        CallAt(c, R32(0x922698u), 0x001AB405);  // 001AB3FF call [0x00922698]
        c.esp = c.esp + 0xCu;  // 001AB405 add esp, 0x0C
        goto loc_001AB419;  // 001AB408 jmp 0x001AB419
    }
    Push(c, 0x3F800000u);  // 001AB40A push 0x3F800000
    Push(c, c.edi);  // 001AB40F push edi
    CallAt(c, R32(0x92269Cu), 0x001AB416);  // 001AB410 call [0x0092269C]
    c.esp = c.esp + 0x8u;  // 001AB416 add esp, 0x08
loc_001AB419:
    Push(c, c.edi);  // 001AB419 push edi
    CallAt(c, R32(0x922690u), 0x001AB420);  // 001AB41A call [0x00922690]
    FstpF(c, c.esp + 0x18u);  // 001AB420 fstp [esp+0x18]
    c.edx = R32(c.esp + 0x18u);  // 001AB424 mov edx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 001AB428 add esp, 0x04
    W32(c.esp + 0x24u, c.edx);  // 001AB42B mov [esp+0x24], edx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 001AB42F movss xmm0, dword ptr [esp+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001AB43C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001AB440 jp 0x001AB450
        LoadSS(c, 0, R32(0x83EBECu));  // 001AB442 movss xmm0, dword ptr [0x0083EBEC]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001AB44A movss [esp+0x14], xmm0
    }
    Push(c, c.edi);  // 001AB450 push edi
    CallAt(c, 0x0011DB20, 0x001AB456);  // 001AB451 call 0x0011DB20
    c.esi = c.eax;  // 001AB456 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001AB458 add esp, 0x04
    if (c.esi == 0) {  // 001AB45D jnz 0x001AB464
        c.esi = 0x922E94u;  // 001AB45F mov esi, 0x922E94
    }
    Push(c, 0xA3B8E90Eu);  // 001AB464 push 0xA3B8E90E
    c.ecx = c.esi;  // 001AB469 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001AB470);  // 001AB46B call 0x0011DB70
    if (c.eax == 0) {  // 001AB472 jnz 0x001AB493
        LoadSS(c, 0, R32(0x922EACu));  // 001AB474 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001AB47C movss [esp+0x28], xmm0
        c.eax = R32(c.esp + 0x28u);  // 001AB482 mov eax, [esp+0x28]
        Push(c, c.eax);  // 001AB486 push eax
        Push(c, 0xA3B8E90Eu);  // 001AB487 push 0xA3B8E90E
        c.ecx = c.esi;  // 001AB48C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001AB493);  // 001AB48E call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x14u);  // 001AB493 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 001AB497 push ecx
    W32(c.eax, c.ecx);  // 001AB498 mov [eax], ecx
    c.eax = c.esp;  // 001AB49A mov eax, esp
    c.edx = c.esp + 0x30u;  // 001AB49C lea edx, [esp+0x30]
    W32(c.esp + 0x28u, c.esp);  // 001AB4A0 mov [esp+0x28], esp
    Push(c, c.edx);  // 001AB4A4 push edx
    W32(c.eax, c.edi);  // 001AB4A5 mov [eax], edi
    CallAt(c, 0x001A1CE0, 0x001AB4AC);  // 001AB4A7 call 0x001A1CE0
    c.ebx = R32(c.eax);  // 001AB4AC mov ebx, [eax]
    c.eax = R32(0x922EC0u);  // 001AB4AE mov eax, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 001AB4B3 add esp, 0x08
    if (c.ebp == c.eax) goto loc_001AB4D5;  // 001AB4B8 jz 0x001AB4D5
    CallAt(c, R32(0x9223C4u), 0x001AB4C0);  // 001AB4BA call [0x009223C4]
    c.ecx = 0u;  // 001AB4C0 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 001AB4C4 setl cl
    c.eax = c.ecx;  // 001AB4C7 mov eax, ecx
    if (c.eax == 0) goto loc_001AB4D5;  // 001AB4CB jz 0x001AB4D5
    c.edx = R32(c.esp + 0x78u);  // 001AB4CD mov edx, [esp+0x78]
    W32(c.esp + 0x18u, c.edx);  // 001AB4D1 mov [esp+0x18], edx
loc_001AB4D5:
    c.eax = R32(c.esp + 0x18u);  // 001AB4D5 mov eax, [esp+0x18]
    c.edx = R32(c.esp + 0x78u);  // 001AB4D9 mov edx, [esp+0x78]
    c.eax = c.eax + 1u;  // 001AB4DD inc eax
    c.ecx = 0u;  // 001AB4DE xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 001AB4E2 setl cl
    W32(c.esp + 0x18u, c.eax);  // 001AB4E5 mov [esp+0x18], eax
    c.eax = c.ecx;  // 001AB4E9 mov eax, ecx
    if (c.eax != 0) goto loc_001AB110;  // 001AB4ED jnz 0x001AB110
loc_001AB4F3:
    c.edx = R32(c.esp + 0x74u);  // 001AB4F3 mov edx, [esp+0x74]
    Push(c, c.edx);  // 001AB4F7 push edx
    Push(c, c.edi);  // 001AB4F8 push edi
    CallAt(c, R32(0x9221A4u), 0x001AB4FF);  // 001AB4F9 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001AB4FF add esp, 0x08
    c.ecx = c.esp + 0x7Cu;  // 001AB502 lea ecx, [esp+0x7C]
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 001AB506 mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001AB513);  // 001AB50E call 0x0011D640
    c.ecx = R32(c.esp + 0x60u);  // 001AB513 mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 001AB517 pop edi
    c.esi = Pop(c);  // 001AB518 pop esi
    c.ebp = Pop(c);  // 001AB519 pop ebp
    W32(c.fs_base, c.ecx);  // 001AB51A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001AB521 pop ebx
    c.esp = c.esp + 0x5Cu;  // 001AB522 add esp, 0x5C
    return Ret(c);  // 001AB525 ret
}

// BroScr_PlayFaceAnim_3 (001BAD70): the wounded soldier's loop: while his script is wounded, crouch or stand shots, turns and falls by health and the angle to the enemy, then face default again
void BroScr_PlayFaceAnim_3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001BAD70 push 0xFFFFFFFF
    Push(c, 0x37103Au);  // 001BAD72 push 0x37103A
    c.eax = R32(c.fs_base);  // 001BAD77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001BAD7D push eax
    W32(c.fs_base, c.esp);  // 001BAD7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 001BAD85 sub esp, 0x14
    Push(c, c.ebx);  // 001BAD88 push ebx
    Push(c, c.ebp);  // 001BAD89 push ebp
    Push(c, c.esi);  // 001BAD8A push esi
    Push(c, c.edi);  // 001BAD8B push edi
    c.esi = R32(c.esp + 0x34u);  // 001BAD8C mov esi, [esp+0x34]
    Push(c, 0x7B4E7F7u);  // 001BAD90 push 0x7B4E7F7
    c.ebx = 0u;  // 001BAD95 xor ebx, ebx
    Push(c, c.esi);  // 001BAD97 push esi
    W32(c.esp + 0x34u, c.ebx);  // 001BAD98 mov [esp+0x34], ebx
    CallAt(c, R32(0x922188u), 0x001BADA2);  // 001BAD9C call [0x00922188]
    c.xmm[0] = X86Xmm{};  // 001BADA2 xorps xmm0, xmm0
    Push(c, c.esi);  // 001BADA5 push esi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001BADA6 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922DC0u), 0x001BADB2);  // 001BADAC call [0x00922DC0]
    c.esp = c.esp + 0xCu;  // 001BADB2 add esp, 0x0C
    if (c.eax != 0x19669CD9u) goto loc_001BB1CC;  // 001BADBA jnz 0x001BB1CC
loc_001BADC0:
    Push(c, c.esi);  // 001BADC0 push esi
    CallAt(c, 0x0011DB20, 0x001BADC6);  // 001BADC1 call 0x0011DB20
    c.edi = c.eax;  // 001BADC6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001BADC8 add esp, 0x04
    if (c.edi == c.ebx) {  // 001BADCD jnz 0x001BADD4
        c.edi = 0x922E94u;  // 001BADCF mov edi, 0x922E94
    }
    Push(c, 0xB7F3F874u);  // 001BADD4 push 0xB7F3F874
    c.ecx = c.edi;  // 001BADD9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001BADE0);  // 001BADDB call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BADE2 jnz 0x001BADF6
        c.eax = R32(0x922EB4u);  // 001BADE4 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001BADE9 push eax
        Push(c, 0xB7F3F874u);  // 001BADEA push 0xB7F3F874
        c.ecx = c.edi;  // 001BADEF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001BADF6);  // 001BADF1 call 0x0011EA10
    }
    if (R32(c.eax) == 0x6088A8Cu) {  // 001BADFC jnz 0x001BAEB2
        Push(c, 0x83ADECu);  // 001BAE02 push 0x83ADEC
        c.ecx = c.esp + 0x38u;  // 001BAE07 lea ecx, [esp+0x38]
        CallAt(c, 0x0011EB50, 0x001BAE10);  // 001BAE0B call 0x0011EB50
        Push(c, c.ebx);  // 001BAE10 push ebx
        Push(c, c.ebx);  // 001BAE11 push ebx
        c.eax = c.esp + 0x3Cu;  // 001BAE12 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 001BAE16 push eax
        Push(c, c.esi);  // 001BAE17 push esi
        W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 001BAE18 mov byte ptr [esp+0x3C], 0x01
        CallAt(c, R32(0x922740u), 0x001BAE23);  // 001BAE1D call [0x00922740]
        c.esp = c.esp + 0x10u;  // 001BAE23 add esp, 0x10
        c.ecx = c.esp + 0x34u;  // 001BAE26 lea ecx, [esp+0x34]
        W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 001BAE2A mov byte ptr [esp+0x2C], bl
        CallAt(c, 0x0011D640, 0x001BAE33);  // 001BAE2E call 0x0011D640
        c.ecx = R32(0x922EA8u);  // 001BAE33 mov ecx, [0x00922EA8]
        Push(c, c.ecx);  // 001BAE39 push ecx
        Push(c, c.ecx);  // 001BAE3A push ecx
        c.eax = c.esp;  // 001BAE3B mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 001BAE3D mov [esp+0x20], esp
        Push(c, c.ecx);  // 001BAE41 push ecx
        W32(c.eax, 0x1u);  // 001BAE42 mov dword ptr [eax], 0x01
        c.eax = c.esp;  // 001BAE48 mov eax, esp
        W32(c.eax, c.ebx);  // 001BAE4A mov [eax], ebx
        c.edx = R32(0x8CF6F0u);  // 001BAE4C mov edx, [0x008CF6F0]
        W32(c.esp + 0x24u, c.esp);  // 001BAE52 mov [esp+0x24], esp
        c.eax = 0x385D90u;  // 001BAE56 mov eax, 0x385D90
        Push(c, c.eax);  // 001BAE5B push eax
        c.ecx = 0x19669CD9u;  // 001BAE5C mov ecx, 0x19669CD9
        Push(c, c.ecx);  // 001BAE61 push ecx
        Push(c, c.edx);  // 001BAE62 push edx
        Push(c, c.ecx);  // 001BAE63 push ecx
        c.eax = c.esp;  // 001BAE64 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 001BAE66 mov [esp+0x34], esp
        W32(c.eax, c.esi);  // 001BAE6A mov [eax], esi
        CallAt(c, 0x001BA730, 0x001BAE71);  // 001BAE6C call 0x001BA730
        Push(c, c.esi);  // 001BAE71 push esi
        CallAt(c, 0x0011DB20, 0x001BAE77);  // 001BAE72 call 0x0011DB20
        c.edi = c.eax;  // 001BAE77 mov edi, eax
        c.esp = c.esp + 0x20u;  // 001BAE79 add esp, 0x20
        if (c.edi == c.ebx) {  // 001BAE7E jnz 0x001BAE85
            c.edi = 0x922E94u;  // 001BAE80 mov edi, 0x922E94
        }
        Push(c, 0xB7F3F874u);  // 001BAE85 push 0xB7F3F874
        c.ecx = c.edi;  // 001BAE8A mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001BAE91);  // 001BAE8C call 0x0011DB70
        if (c.eax == c.ebx) {  // 001BAE93 jnz 0x001BAEA7
            c.eax = R32(0x922EB4u);  // 001BAE95 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 001BAE9A push eax
            Push(c, 0xB7F3F874u);  // 001BAE9B push 0xB7F3F874
            c.ecx = c.edi;  // 001BAEA0 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001BAEA7);  // 001BAEA2 call 0x0011EA10
        }
        W32(c.eax, 0x68698D3u);  // 001BAEA7 mov dword ptr [eax], 0x68698D3
        goto loc_001BB1B7;  // 001BAEAD jmp 0x001BB1B7
    }
    Push(c, c.esi);  // 001BAEB2 push esi
    CallAt(c, 0x0011DB20, 0x001BAEB8);  // 001BAEB3 call 0x0011DB20
    c.edi = c.eax;  // 001BAEB8 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001BAEBA add esp, 0x04
    if (c.edi == c.ebx) {  // 001BAEBF jnz 0x001BAEC6
        c.edi = 0x922E94u;  // 001BAEC1 mov edi, 0x922E94
    }
    Push(c, 0xB7F3F874u);  // 001BAEC6 push 0xB7F3F874
    c.ecx = c.edi;  // 001BAECB mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001BAED2);  // 001BAECD call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BAED4 jnz 0x001BAEE8
        c.eax = R32(0x922EB4u);  // 001BAED6 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001BAEDB push eax
        Push(c, 0xB7F3F874u);  // 001BAEDC push 0xB7F3F874
        c.ecx = c.edi;  // 001BAEE1 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001BAEE8);  // 001BAEE3 call 0x0011EA10
    }
    ua = R32(c.eax); ub = 0x68698D3u;
    Push(c, c.esi);  // 001BAEEE push esi
    if (ua != ub) goto loc_001BB16B;  // 001BAEEF jnz 0x001BB16B
    CallAt(c, R32(0x922550u), 0x001BAEFB);  // 001BAEF5 call [0x00922550]
    x87_push(c, double(F(0x83ECA0u)));  // 001BAEFB fld [0x0083ECA0]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001BAF01 fxch st1
    c.esp = c.esp + 0x4u;  // 001BAF03 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001BAF06 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001BAF08 fstp st0
    if (da > db) {  // 001BAF0A jbe 0x001BAF16
        Push(c, 0xC1165808u);  // 001BAF0C push 0xC1165808
        goto loc_001BB1AD;  // 001BAF11 jmp 0x001BB1AD
    }
    Push(c, 0x83ADECu);  // 001BAF16 push 0x83ADEC
    c.ecx = c.esp + 0x14u;  // 001BAF1B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001BAF24);  // 001BAF1F call 0x0011EB50
    Push(c, c.ebx);  // 001BAF24 push ebx
    Push(c, c.ebx);  // 001BAF25 push ebx
    c.eax = c.esp + 0x18u;  // 001BAF26 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001BAF2A push eax
    Push(c, c.esi);  // 001BAF2B push esi
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 001BAF2C mov byte ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x922740u), 0x001BAF37);  // 001BAF31 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001BAF37 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001BAF3A lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 001BAF3E mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x001BAF47);  // 001BAF42 call 0x0011D640
    Push(c, c.ecx);  // 001BAF47 push ecx
    c.eax = c.esp;  // 001BAF48 mov eax, esp
    c.ecx = c.esp + 0x24u;  // 001BAF4A lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.esp);  // 001BAF4E mov [esp+0x1C], esp
    Push(c, c.ecx);  // 001BAF52 push ecx
    W32(c.eax, c.esi);  // 001BAF53 mov [eax], esi
    CallAt(c, 0x001A1CE0, 0x001BAF5A);  // 001BAF55 call 0x001A1CE0
    c.edx = R32(c.eax);  // 001BAF5A mov edx, [eax]
    LoadSS(c, 0, R32(0x83EBC4u));  // 001BAF5C movss xmm0, dword ptr [0x0083EBC4]
    c.esp = c.esp + 0x8u;  // 001BAF64 add esp, 0x08
    W32(c.esp + 0x18u, c.edx);  // 001BAF67 mov [esp+0x18], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 001BAF70 jbe 0x001BAF79
        c.eax = 0x1u;  // 001BAF72 mov eax, 0x01
        goto loc_001BAF7B;  // 001BAF77 jmp 0x001BAF7B
    }
    c.eax = 0u;  // 001BAF79 xor eax, eax
loc_001BAF7B:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001BAF7B cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001BAF86 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001BAF8A jnp 0x001BB073
        c.eax = R32(0x8CD7DCu);  // 001BAF90 mov eax, [0x008CD7DC]
        c.ecx = R32(0x8CF738u);  // 001BAF95 mov ecx, [0x008CF738]
        Push(c, 0x1u);  // 001BAF9B push 0x01
        Push(c, 0x3F800000u);  // 001BAF9D push 0x3F800000
        Push(c, 0x3D4CCCCDu);  // 001BAFA2 push 0x3D4CCCCD
        Push(c, 0x3F800000u);  // 001BAFA7 push 0x3F800000
        Push(c, c.eax);  // 001BAFAC push eax
        Push(c, c.ecx);  // 001BAFAD push ecx
        Push(c, 0xB5377CADu);  // 001BAFAE push 0xB5377CAD
        Push(c, c.esi);  // 001BAFB3 push esi
        CallAt(c, R32(0x9225E4u), 0x001BAFBA);  // 001BAFB4 call [0x009225E4]
        Push(c, 0x3F800000u);  // 001BAFBA push 0x3F800000
        Push(c, c.esi);  // 001BAFBF push esi
        CallAt(c, R32(0x92269Cu), 0x001BAFC6);  // 001BAFC0 call [0x0092269C]
        Push(c, c.esi);  // 001BAFC6 push esi
        CallAt(c, 0x0011DB20, 0x001BAFCC);  // 001BAFC7 call 0x0011DB20
        c.edi = c.eax;  // 001BAFCC mov edi, eax
        c.esp = c.esp + 0x2Cu;  // 001BAFCE add esp, 0x2C
        if (c.edi == c.ebx) {  // 001BAFD3 jnz 0x001BAFDA
            c.edi = 0x922E94u;  // 001BAFD5 mov edi, 0x922E94
        }
        Push(c, 0xFEDDBEAu);  // 001BAFDA push 0xFEDDBEA
        c.ecx = c.edi;  // 001BAFDF mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001BAFE6);  // 001BAFE1 call 0x0011DB70
        if (c.eax == c.ebx) {  // 001BAFE8 jnz 0x001BAFFC
            c.eax = R32(0x922EC0u);  // 001BAFEA mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001BAFEF push eax
            Push(c, 0xFEDDBEAu);  // 001BAFF0 push 0xFEDDBEA
            c.ecx = c.edi;  // 001BAFF5 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001BAFFC);  // 001BAFF7 call 0x0011EA10
        }
        c.ebp = R32(c.eax);  // 001BAFFC mov ebp, [eax]
        Push(c, c.esi);  // 001BAFFE push esi
        CallAt(c, 0x0011DB20, 0x001BB004);  // 001BAFFF call 0x0011DB20
        c.edi = c.eax;  // 001BB004 mov edi, eax
        c.esp = c.esp + 0x4u;  // 001BB006 add esp, 0x04
        if (c.edi == c.ebx) {  // 001BB00B jnz 0x001BB012
            c.edi = 0x922E94u;  // 001BB00D mov edi, 0x922E94
        }
        Push(c, 0xFEDDBEAu);  // 001BB012 push 0xFEDDBEA
        c.ecx = c.edi;  // 001BB017 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001BB01E);  // 001BB019 call 0x0011DB70
        if (c.eax == c.ebx) {  // 001BB020 jnz 0x001BB034
            c.eax = R32(0x922EC0u);  // 001BB022 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001BB027 push eax
            Push(c, 0xFEDDBEAu);  // 001BB028 push 0xFEDDBEA
            c.ecx = c.edi;  // 001BB02D mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001BB034);  // 001BB02F call 0x0011EA10
        }
        Push(c, c.ecx);  // 001BB034 push ecx
        c.ecx = c.esp;  // 001BB035 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 001BB037 mov [esp+0x1C], esp
        c.ebp = c.ebp - 1u;  // 001BB03B dec ebp
        Push(c, 0x922E90u);  // 001BB03C push 0x922E90
        W32(c.eax, c.ebp);  // 001BB041 mov [eax], ebp
        CallAt(c, 0x0011D5E0, 0x001BB048);  // 001BB043 call 0x0011D5E0
        Push(c, c.ebx);  // 001BB048 push ebx
        c.eax = 0xB5377CADu;  // 001BB049 mov eax, 0xB5377CAD
        Push(c, c.eax);  // 001BB04E push eax
        Push(c, c.ecx);  // 001BB04F push ecx
        c.eax = c.esp;  // 001BB050 mov eax, esp
        c.edx = c.esp + 0x2Cu;  // 001BB052 lea edx, [esp+0x2C]
        W32(c.esp + 0x28u, c.esp);  // 001BB056 mov [esp+0x28], esp
        Push(c, c.edx);  // 001BB05A push edx
        W32(c.eax, c.esi);  // 001BB05B mov [eax], esi
        CallAt(c, 0x001ADA20, 0x001BB062);  // 001BB05D call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 001BB062 add esp, 0x14
        c.ecx = c.esp + 0x1Cu;  // 001BB065 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011D640, 0x001BB06E);  // 001BB069 call 0x0011D640
        goto loc_001BB1B7;  // 001BB06E jmp 0x001BB1B7
    }
    c.edi = R32(c.esp + 0x14u);  // 001BB073 mov edi, [esp+0x14]
    W32(c.esp + 0x18u, c.edi);  // 001BB077 mov [esp+0x18], edi
    x87_push(c, double(F(c.esp + 0x18u)));  // 001BB07B fld [esp+0x18]
    { uint32_t ea = (uint32_t)(0x7BD0C8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001BB07F fmul [0x007BD0C8]
    Push(c, c.esi);  // 001BB085 push esi
    FstpF(c, c.esp + 0x1Cu);  // 001BB086 fstp [esp+0x1C]
    CallAt(c, R32(0x922550u), 0x001BB090);  // 001BB08A call [0x00922550]
    x87_push(c, double(F(0x83EB24u)));  // 001BB090 fld [0x0083EB24]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001BB096 fsub [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001BB09A add esp, 0x04
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001BB09D fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001BB09F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001BB0A1 fstp st0
    if (da > db) {  // 001BB0A3 jbe 0x001BB0EA
        c.eax = R32(0x922EA8u);  // 001BB0A5 mov eax, [0x00922EA8]
        Push(c, c.eax);  // 001BB0AA push eax
        Push(c, c.ecx);  // 001BB0AB push ecx
        c.eax = c.esp;  // 001BB0AC mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 001BB0AE mov [esp+0x20], esp
        Push(c, c.ecx);  // 001BB0B2 push ecx
        W32(c.eax, 0x1u);  // 001BB0B3 mov dword ptr [eax], 0x01
        c.eax = c.esp;  // 001BB0B9 mov eax, esp
        W32(c.eax, c.ebx);  // 001BB0BB mov [eax], ebx
        W32(c.esp + 0x24u, c.esp);  // 001BB0BD mov [esp+0x24], esp
        c.eax = 0x385D90u;  // 001BB0C1 mov eax, 0x385D90
        Push(c, c.eax);  // 001BB0C6 push eax
        c.ecx = 0x70B89A4u;  // 001BB0C7 mov ecx, 0x70B89A4
        Push(c, c.ecx);  // 001BB0CC push ecx
        c.ecx = R32(0x8CF720u);  // 001BB0CD mov ecx, [0x008CF720]
        Push(c, c.ecx);  // 001BB0D3 push ecx
        Push(c, c.ecx);  // 001BB0D4 push ecx
        c.eax = c.esp;  // 001BB0D5 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 001BB0D7 mov [esp+0x34], esp
        W32(c.eax, c.esi);  // 001BB0DB mov [eax], esi
        CallAt(c, 0x001BA730, 0x001BB0E2);  // 001BB0DD call 0x001BA730
        c.esp = c.esp + 0x1Cu;  // 001BB0E2 add esp, 0x1C
        goto loc_001BB1B7;  // 001BB0E5 jmp 0x001BB1B7
    }
    c.edx = R32(0x8CD7DCu);  // 001BB0EA mov edx, [0x008CD7DC]
    c.eax = R32(0x8CF72Cu);  // 001BB0F0 mov eax, [0x008CF72C]
    Push(c, c.ebx);  // 001BB0F5 push ebx
    Push(c, 0x3F800000u);  // 001BB0F6 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001BB0FB push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001BB100 push 0x3F800000
    Push(c, c.edx);  // 001BB105 push edx
    Push(c, c.eax);  // 001BB106 push eax
    Push(c, 0xCDA48B8Cu);  // 001BB107 push 0xCDA48B8C
    Push(c, c.esi);  // 001BB10C push esi
    CallAt(c, R32(0x9225E4u), 0x001BB113);  // 001BB10D call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 001BB113 add esp, 0x1C
    c.ecx = c.esp;  // 001BB116 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001BB118 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 001BB11C push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001BB126);  // 001BB121 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83ECA0u));  // 001BB126 movss xmm0, dword ptr [0x0083ECA0]
    Push(c, c.ebx);  // 001BB12E push ebx
    c.eax = 0xCDA48B8Cu;  // 001BB12F mov eax, 0xCDA48B8C
    Push(c, c.eax);  // 001BB134 push eax
    Push(c, c.ecx);  // 001BB135 push ecx
    c.eax = c.esp;  // 001BB136 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001BB138 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001BB13C push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001BB13D movss [eax], xmm0
    c.eax = c.esp;  // 001BB141 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001BB143 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001BB147 mov [eax], esi
    CallAt(c, 0x001AECA0, 0x001BB14E);  // 001BB149 call 0x001AECA0
    W32(c.esp + 0x2Cu, c.edi);  // 001BB14E mov [esp+0x2C], edi
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001BB152 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECA0u));  // 001BB158 addss xmm0, [0x0083ECA0]
    c.esp = c.esp + 0x14u;  // 001BB160 add esp, 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001BB163 movss [esp+0x14], xmm0
    goto loc_001BB1B7;  // 001BB169 jmp 0x001BB1B7
loc_001BB16B:
    CallAt(c, 0x0011DB20, 0x001BB170);  // 001BB16B call 0x0011DB20
    c.edi = c.eax;  // 001BB170 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001BB172 add esp, 0x04
    if (c.edi == c.ebx) {  // 001BB177 jnz 0x001BB17E
        c.edi = 0x922E94u;  // 001BB179 mov edi, 0x922E94
    }
    Push(c, 0xB7F3F874u);  // 001BB17E push 0xB7F3F874
    c.ecx = c.edi;  // 001BB183 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001BB18A);  // 001BB185 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BB18C jnz 0x001BB1A0
        c.eax = R32(0x922EB4u);  // 001BB18E mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001BB193 push eax
        Push(c, 0xB7F3F874u);  // 001BB194 push 0xB7F3F874
        c.ecx = c.edi;  // 001BB199 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001BB1A0);  // 001BB19B call 0x0011EA10
    }
    if (R32(c.eax) != 0x70B89A4u) goto loc_001BB1B7;  // 001BB1A6 jnz 0x001BB1B7
    Push(c, 0x70B89A4u);  // 001BB1A8 push 0x70B89A4
loc_001BB1AD:
    Push(c, c.esi);  // 001BB1AD push esi
    CallAt(c, R32(0x922DC4u), 0x001BB1B4);  // 001BB1AE call [0x00922DC4]
    c.esp = c.esp + 0x8u;  // 001BB1B4 add esp, 0x08
loc_001BB1B7:
    Push(c, c.esi);  // 001BB1B7 push esi
    CallAt(c, R32(0x922DC0u), 0x001BB1BE);  // 001BB1B8 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001BB1BE add esp, 0x04
    if (c.eax == 0x19669CD9u) goto loc_001BADC0;  // 001BB1C6 jz 0x001BADC0
loc_001BB1CC:
    Push(c, 0x83ADDCu);  // 001BB1CC push 0x83ADDC
    c.ecx = c.esp + 0x38u;  // 001BB1D1 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x001BB1DA);  // 001BB1D5 call 0x0011EB50
    Push(c, c.ebx);  // 001BB1DA push ebx
    Push(c, c.ebx);  // 001BB1DB push ebx
    c.ecx = c.esp + 0x3Cu;  // 001BB1DC lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001BB1E0 push ecx
    Push(c, c.esi);  // 001BB1E1 push esi
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 001BB1E2 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x922740u), 0x001BB1ED);  // 001BB1E7 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001BB1ED add esp, 0x10
    c.ecx = c.esp + 0x34u;  // 001BB1F0 lea ecx, [esp+0x34]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 001BB1F4 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x001BB1FD);  // 001BB1F8 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 001BB1FD lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 001BB201 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001BB20E);  // 001BB209 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 001BB20E mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 001BB212 pop edi
    c.esi = Pop(c);  // 001BB213 pop esi
    c.ebp = Pop(c);  // 001BB214 pop ebp
    W32(c.fs_base, c.ecx);  // 001BB215 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001BB21C pop ebx
    c.esp = c.esp + 0x20u;  // 001BB21D add esp, 0x20
    return Ret(c);  // 001BB220 ret
}

// BroScr_ForceShootAtPoint (001CB310): the forced shooting thread: aims at its entity or point, plays the aim anim, waits for the aim, shoots, and waits for the shot interval
void BroScr_ForceShootAtPoint(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001CB310 push 0xFFFFFFFF
    Push(c, 0x371756u);  // 001CB312 push 0x371756
    c.eax = R32(c.fs_base);  // 001CB317 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001CB31D push eax
    W32(c.fs_base, c.esp);  // 001CB31E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 001CB325 sub esp, 0x18
    Push(c, c.ebx);  // 001CB328 push ebx
    Push(c, c.ebp);  // 001CB329 push ebp
    Push(c, c.esi);  // 001CB32A push esi
    Push(c, c.edi);  // 001CB32B push edi
    c.esi = R32(c.esp + 0x38u);  // 001CB32C mov esi, [esp+0x38]
    Push(c, 0x6730AE8u);  // 001CB330 push 0x6730AE8
    c.ebx = 0u;  // 001CB335 xor ebx, ebx
    Push(c, c.esi);  // 001CB337 push esi
    W32(c.esp + 0x38u, c.ebx);  // 001CB338 mov [esp+0x38], ebx
    CallAt(c, R32(0x922188u), 0x001CB342);  // 001CB33C call [0x00922188]
    Push(c, 0x39894Eu);  // 001CB342 push 0x39894E
    Push(c, c.esi);  // 001CB347 push esi
    CallAt(c, R32(0x922188u), 0x001CB34E);  // 001CB348 call [0x00922188]
    Push(c, 0x2CF20DE4u);  // 001CB34E push 0x2CF20DE4
    Push(c, c.esi);  // 001CB353 push esi
    CallAt(c, R32(0x922188u), 0x001CB35A);  // 001CB354 call [0x00922188]
    Push(c, c.esi);  // 001CB35A push esi
    CallAt(c, 0x0011DB20, 0x001CB360);  // 001CB35B call 0x0011DB20
    c.edi = c.eax;  // 001CB360 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 001CB362 add esp, 0x1C
    if (c.edi == c.ebx) {  // 001CB367 jnz 0x001CB36E
        c.edi = 0x922E94u;  // 001CB369 mov edi, 0x922E94
    }
    Push(c, 0x88C31FB5u);  // 001CB36E push 0x88C31FB5
    c.ecx = c.edi;  // 001CB373 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CB37A);  // 001CB375 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001CB37C jnz 0x001CB390
        c.eax = R32(0x922EC0u);  // 001CB37E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CB383 push eax
        Push(c, 0x88C31FB5u);  // 001CB384 push 0x88C31FB5
        c.ecx = c.edi;  // 001CB389 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CB390);  // 001CB38B call 0x0011EA10
    }
    Push(c, c.esi);  // 001CB390 push esi
    W32(c.eax, 0x1u);  // 001CB391 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x001CB39C);  // 001CB397 call 0x0011DB20
    c.edi = c.eax;  // 001CB39C mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CB39E add esp, 0x04
    if (c.edi == c.ebx) {  // 001CB3A3 jnz 0x001CB3AA
        c.edi = 0x922E94u;  // 001CB3A5 mov edi, 0x922E94
    }
    Push(c, 0x60D7DF22u);  // 001CB3AA push 0x60D7DF22
    c.ecx = c.edi;  // 001CB3AF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CB3B6);  // 001CB3B1 call 0x0011DB70
    c.ebp = c.eax;  // 001CB3B6 mov ebp, eax
    if (c.ebp == c.ebx) {  // 001CB3BA jnz 0x001CB3D0
        c.eax = R32(0x922EC0u);  // 001CB3BC mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CB3C1 push eax
        Push(c, 0x60D7DF22u);  // 001CB3C2 push 0x60D7DF22
        c.ecx = c.edi;  // 001CB3C7 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CB3CE);  // 001CB3C9 call 0x0011EA10
        c.ebp = c.eax;  // 001CB3CE mov ebp, eax
    }
    CallAt(c, R32(0x92219Cu), 0x001CB3D6);  // 001CB3D0 call [0x0092219C]
    Push(c, c.ebx);  // 001CB3D6 push ebx
    W32(c.ebp, c.eax);  // 001CB3D7 mov [ebp], eax
    CallAt(c, 0x0011E540, 0x001CB3DF);  // 001CB3DA call 0x0011E540
    c.eax = c.esp;  // 001CB3DF mov eax, esp
    W32(c.eax, c.esi);  // 001CB3E1 mov [eax], esi
    c.eax = c.esp + 0x3Cu;  // 001CB3E3 lea eax, [esp+0x3C]
    W32(c.esp + 0x3Cu, c.esp);  // 001CB3E7 mov [esp+0x3C], esp
    Push(c, c.eax);  // 001CB3EB push eax
    CallAt(c, 0x001A0F70, 0x001CB3F1);  // 001CB3EC call 0x001A0F70
    Push(c, c.esi);  // 001CB3F1 push esi
    CallAt(c, R32(0x922DC0u), 0x001CB3F8);  // 001CB3F2 call [0x00922DC0]
    c.esp = c.esp + 0xCu;  // 001CB3F8 add esp, 0x0C
    if (c.eax == 0x70B89A4u) {  // 001CB400 jnz 0x001CB40A
        c.ebx = R32(0x8CF504u);  // 001CB402 mov ebx, [0x008CF504]
        goto loc_001CB421;  // 001CB408 jmp 0x001CB421
    }
    Push(c, c.esi);  // 001CB40A push esi
    CallAt(c, R32(0x922DC0u), 0x001CB411);  // 001CB40B call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001CB411 add esp, 0x04
    if (c.eax != 0xC1165808u) goto loc_001CB421;  // 001CB419 jnz 0x001CB421
    c.ebx = R32(0x8CE5F8u);  // 001CB41B mov ebx, [0x008CE5F8]
loc_001CB421:
    c.ecx = R32(0x8CF318u);  // 001CB421 mov ecx, [0x008CF318]
    Push(c, 0x0u);  // 001CB427 push 0x00
    Push(c, 0x3F800000u);  // 001CB429 push 0x3F800000
    Push(c, 0x3E19999Au);  // 001CB42E push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CB433 push 0x3F800000
    Push(c, c.ecx);  // 001CB438 push ecx
    Push(c, c.esi);  // 001CB439 push esi
    CallAt(c, R32(0x9225D8u), 0x001CB440);  // 001CB43A call [0x009225D8]
    Push(c, 0x3C77A48Bu);  // 001CB440 push 0x3C77A48B
    Push(c, c.esi);  // 001CB445 push esi
    CallAt(c, R32(0x9221A4u), 0x001CB44C);  // 001CB446 call [0x009221A4]
    c.ebp = R32(c.esp + 0x74u);  // 001CB44C mov ebp, [esp+0x74]
    Push(c, c.ebp);  // 001CB450 push ebp
    CallAt(c, R32(0x922214u), 0x001CB457);  // 001CB451 call [0x00922214]
    c.esp = c.esp + 0x24u;  // 001CB457 add esp, 0x24
    if (c.eax != 0) {  // 001CB45C jz 0x001CB4C9
        c.edx = c.esp + 0x54u;  // 001CB45E lea edx, [esp+0x54]
        Push(c, c.edx);  // 001CB462 push edx
        Push(c, c.ecx);  // 001CB463 push ecx
        c.eax = c.esp;  // 001CB464 mov eax, esp
        W32(c.esp + 0x40u, c.esp);  // 001CB466 mov [esp+0x40], esp
        Push(c, 0x1C02D0u);  // 001CB46A push 0x1C02D0
        Push(c, 0x0u);  // 001CB46F push 0x00
        Push(c, 0x0u);  // 001CB471 push 0x00
        Push(c, 0x0u);  // 001CB473 push 0x00
        Push(c, 0x0u);  // 001CB475 push 0x00
        W32(c.eax, c.esi);  // 001CB477 mov [eax], esi
        CallAt(c, 0x004B09E0, 0x001CB47E);  // 001CB479 call 0x004B09E0
        c.esp = c.esp + 0x1Cu;  // 001CB47E add esp, 0x1C
        c.eax = c.esp + 0x54u;  // 001CB481 lea eax, [esp+0x54]
        Push(c, c.eax);  // 001CB485 push eax
        Push(c, c.ecx);  // 001CB486 push ecx
        c.eax = c.esp;  // 001CB487 mov eax, esp
        W32(c.esp + 0x40u, c.esp);  // 001CB489 mov [esp+0x40], esp
        Push(c, 0x1ABE30u);  // 001CB48D push 0x1ABE30
        Push(c, 0x0u);  // 001CB492 push 0x00
        Push(c, 0x0u);  // 001CB494 push 0x00
        Push(c, 0x0u);  // 001CB496 push 0x00
        Push(c, 0x0u);  // 001CB498 push 0x00
        W32(c.eax, c.esi);  // 001CB49A mov [eax], esi
        CallAt(c, 0x004B09E0, 0x001CB4A1);  // 001CB49C call 0x004B09E0
        c.esp = c.esp + 0x1Cu;  // 001CB4A1 add esp, 0x1C
        c.ecx = c.esp + 0x54u;  // 001CB4A4 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 001CB4A8 push ecx
        Push(c, c.ecx);  // 001CB4A9 push ecx
        c.eax = c.esp;  // 001CB4AA mov eax, esp
        W32(c.esp + 0x40u, c.esp);  // 001CB4AC mov [esp+0x40], esp
        Push(c, 0x1C6BA0u);  // 001CB4B0 push 0x1C6BA0
        Push(c, 0x0u);  // 001CB4B5 push 0x00
        Push(c, 0x0u);  // 001CB4B7 push 0x00
        Push(c, 0x0u);  // 001CB4B9 push 0x00
        Push(c, 0x0u);  // 001CB4BB push 0x00
        W32(c.eax, c.esi);  // 001CB4BD mov [eax], esi
        CallAt(c, 0x004B09E0, 0x001CB4C4);  // 001CB4BF call 0x004B09E0
        c.esp = c.esp + 0x1Cu;  // 001CB4C4 add esp, 0x1C
        goto loc_001CB523;  // 001CB4C7 jmp 0x001CB523
    }
    c.edx = c.esp + 0x3Cu;  // 001CB4C9 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 001CB4CD push edx
    Push(c, c.ecx);  // 001CB4CE push ecx
    c.eax = c.esp;  // 001CB4CF mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 001CB4D1 mov [esp+0x5C], esp
    Push(c, 0x1C0130u);  // 001CB4D5 push 0x1C0130
    Push(c, 0x0u);  // 001CB4DA push 0x00
    Push(c, 0x0u);  // 001CB4DC push 0x00
    Push(c, 0x0u);  // 001CB4DE push 0x00
    Push(c, 0x0u);  // 001CB4E0 push 0x00
    W32(c.eax, c.esi);  // 001CB4E2 mov [eax], esi
    CallAt(c, 0x001E4F00, 0x001CB4E9);  // 001CB4E4 call 0x001E4F00
    c.esp = c.esp + 0x1Cu;  // 001CB4E9 add esp, 0x1C
    Push(c, 0x83AD6Cu);  // 001CB4EC push 0x83AD6C
    c.ecx = c.esp + 0x58u;  // 001CB4F1 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x001CB4FA);  // 001CB4F5 call 0x0011EB50
    c.eax = c.esp + 0x3Cu;  // 001CB4FA lea eax, [esp+0x3C]
    Push(c, c.eax);  // 001CB4FE push eax
    Push(c, 0x0u);  // 001CB4FF push 0x00
    c.ecx = c.esp + 0x5Cu;  // 001CB501 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 001CB505 push ecx
    Push(c, c.esi);  // 001CB506 push esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 001CB507 mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x922740u), 0x001CB512);  // 001CB50C call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001CB512 add esp, 0x10
    c.ecx = c.esp + 0x54u;  // 001CB515 lea ecx, [esp+0x54]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 001CB519 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x001CB523);  // 001CB51E call 0x0011D640
loc_001CB523:
    Push(c, c.esi);  // 001CB523 push esi
    CallAt(c, 0x0011DB20, 0x001CB529);  // 001CB524 call 0x0011DB20
    c.edi = c.eax;  // 001CB529 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CB52B add esp, 0x04
    if (c.edi == 0) {  // 001CB530 jnz 0x001CB537
        c.edi = 0x922E94u;  // 001CB532 mov edi, 0x922E94
    }
    Push(c, 0x27CC2178u);  // 001CB537 push 0x27CC2178
    c.ecx = c.edi;  // 001CB53C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CB543);  // 001CB53E call 0x0011DB70
    if (c.eax == 0) {  // 001CB545 jnz 0x001CB554
        Push(c, c.eax);  // 001CB547 push eax
        Push(c, 0x27CC2178u);  // 001CB548 push 0x27CC2178
        c.ecx = c.edi;  // 001CB54D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CB554);  // 001CB54F call 0x0011EA10
    }
    Push(c, c.ecx);  // 001CB554 push ecx
    W32(c.eax, c.ebp);  // 001CB555 mov [eax], ebp
    c.eax = c.esp;  // 001CB557 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 001CB559 mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 001CB55D mov [eax], esi
    CallAt(c, 0x00197350, 0x001CB564);  // 001CB55F call 0x00197350
    c.edx = R32(c.esp + 0x40u);  // 001CB564 mov edx, [esp+0x40]
    W32(c.eax, c.edx);  // 001CB568 mov [eax], edx
    c.ecx = R32(c.esp + 0x44u);  // 001CB56A mov ecx, [esp+0x44]
    W32(c.eax + 0x4u, c.ecx);  // 001CB56E mov [eax+0x04], ecx
    c.edx = R32(c.esp + 0x48u);  // 001CB571 mov edx, [esp+0x48]
    W32(c.eax + 0x8u, c.edx);  // 001CB575 mov [eax+0x08], edx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 001CB578 movss xmm1, dword ptr [esp+0x40]
    LoadSS(c, 0, R32(0x922EB8u));  // 001CB57E movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x4u;  // 001CB586 add esp, 0x04
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001CB58C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001CB5B0;  // 001CB590 jp 0x001CB5B0
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 001CB592 movss xmm1, dword ptr [esp+0x40]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001CB59B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001CB5B0;  // 001CB59F jp 0x001CB5B0
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 001CB5A1 movss xmm1, dword ptr [esp+0x44]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001CB5AA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001CB5EC;  // 001CB5AE jnp 0x001CB5EC
loc_001CB5B0:
    Push(c, c.esi);  // 001CB5B0 push esi
    CallAt(c, 0x0011DB20, 0x001CB5B6);  // 001CB5B1 call 0x0011DB20
    c.edi = c.eax;  // 001CB5B6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CB5B8 add esp, 0x04
    if (c.edi == 0) {  // 001CB5BD jnz 0x001CB5C4
        c.edi = 0x922E94u;  // 001CB5BF mov edi, 0x922E94
    }
    Push(c, 0x33A4EA6Cu);  // 001CB5C4 push 0x33A4EA6C
    c.ecx = c.edi;  // 001CB5C9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CB5D0);  // 001CB5CB call 0x0011DB70
    if (c.eax == 0) {  // 001CB5D2 jnz 0x001CB5E6
        c.eax = R32(0x922EC0u);  // 001CB5D4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CB5D9 push eax
        Push(c, 0x33A4EA6Cu);  // 001CB5DA push 0x33A4EA6C
        c.ecx = c.edi;  // 001CB5DF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CB5E6);  // 001CB5E1 call 0x0011EA10
    }
    W32(c.eax, 0x1u);  // 001CB5E6 mov dword ptr [eax], 0x01
loc_001CB5EC:
    LoadSS(c, 0, R32(0x83EB24u));  // 001CB5EC movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x922EA4u);  // 001CB5F4 push 0x922EA4
    c.eax = c.esp + 0x58u;  // 001CB5F9 lea eax, [esp+0x58]
    Push(c, c.eax);  // 001CB5FD push eax
    Push(c, c.ecx);  // 001CB5FE push ecx
    c.eax = c.esp;  // 001CB5FF mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001CB601 mov [esp+0x44], esp
    Push(c, 0x1C9890u);  // 001CB605 push 0x1C9890
    Push(c, 0x0u);  // 001CB60A push 0x00
    Push(c, 0x0u);  // 001CB60C push 0x00
    Push(c, 0x0u);  // 001CB60E push 0x00
    Push(c, 0x0u);  // 001CB610 push 0x00
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 001CB612 movss [esp+0x74], xmm0
    W32(c.eax, c.esi);  // 001CB618 mov [eax], esi
    CallAt(c, 0x001E4F80, 0x001CB61F);  // 001CB61A call 0x001E4F80
    c.esp = c.esp + 0x20u;  // 001CB61F add esp, 0x20
    c.eax = 0xF378E0C7u;  // 001CB622 mov eax, 0xF378E0C7
    Push(c, c.eax);  // 001CB627 push eax
    Push(c, c.ecx);  // 001CB628 push ecx
    c.eax = c.esp;  // 001CB629 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 001CB62B mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 001CB62F mov [eax], esi
    CallAt(c, 0x0011E570, 0x001CB636);  // 001CB631 call 0x0011E570
    c.ecx = R32(0x922EFCu);  // 001CB636 mov ecx, [0x00922EFC]
    c.ecx = c.ecx + 0x194u;  // 001CB63C add ecx, 0x194
    c.esp = c.esp + 0x8u;  // 001CB642 add esp, 0x08
    Push(c, c.ecx);  // 001CB645 push ecx
    c.ecx = c.esp + 0x58u;  // 001CB646 lea ecx, [esp+0x58]
    CallAt(c, 0x0011D5E0, 0x001CB64F);  // 001CB64A call 0x0011D5E0
    c.ecx = c.esp + 0x54u;  // 001CB64F lea ecx, [esp+0x54]
    CallAt(c, 0x0011D640, 0x001CB658);  // 001CB653 call 0x0011D640
    c.edx = R32(c.esp + 0x48u);  // 001CB658 mov edx, [esp+0x48]
    Push(c, c.edx);  // 001CB65C push edx
    CallAt(c, 0x0011E4F0, 0x001CB662);  // 001CB65D call 0x0011E4F0
    Push(c, 0x0u);  // 001CB662 push 0x00
    Push(c, 0x0u);  // 001CB664 push 0x00
    Push(c, 0x3E19999Au);  // 001CB666 push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CB66B push 0x3F800000
    Push(c, c.ebx);  // 001CB670 push ebx
    Push(c, c.esi);  // 001CB671 push esi
    CallAt(c, R32(0x9225D8u), 0x001CB678);  // 001CB672 call [0x009225D8]
    Push(c, 0x3F000000u);  // 001CB678 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x001CB682);  // 001CB67D call 0x0011E4F0
    Push(c, 0x1u);  // 001CB682 push 0x01
    Push(c, 0x3F800000u);  // 001CB684 push 0x3F800000
    Push(c, 0x0u);  // 001CB689 push 0x00
    Push(c, 0x3F800000u);  // 001CB68B push 0x3F800000
    Push(c, c.ebx);  // 001CB690 push ebx
    Push(c, 0x1973C1FEu);  // 001CB691 push 0x1973C1FE
    Push(c, c.esi);  // 001CB696 push esi
    CallAt(c, R32(0x9225E0u), 0x001CB69D);  // 001CB697 call [0x009225E0]
    Push(c, c.ebp);  // 001CB69D push ebp
    CallAt(c, R32(0x922214u), 0x001CB6A4);  // 001CB69E call [0x00922214]
    c.esp = c.esp + 0x40u;  // 001CB6A4 add esp, 0x40
    if (c.eax != 0) {  // 001CB6A9 jz 0x001CB749
        LoadSS(c, 0, R32(0x922EB8u));  // 001CB6AF movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.ebp);  // 001CB6B7 push ebp
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001CB6B8 movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001CB6BE movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001CB6C4 movss [esp+0x1C], xmm0
        CallAt(c, R32(0x922220u), 0x001CB6D0);  // 001CB6CA call [0x00922220]
        c.esp = c.esp + 0x4u;  // 001CB6D0 add esp, 0x04
        if (c.eax != 0) {  // 001CB6D5 jz 0x001CB71F
            LoadSS(c, 0, R32(0x922EB8u));  // 001CB6D7 movss xmm0, dword ptr [0x00922EB8]
            c.eax = c.esp + 0x1Cu;  // 001CB6DF lea eax, [esp+0x1C]
            Push(c, c.eax);  // 001CB6E3 push eax
            Push(c, c.ebp);  // 001CB6E4 push ebp
            W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001CB6E5 movss [esp+0x24], xmm0
            W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001CB6EB movss [esp+0x28], xmm0
            W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001CB6F1 movss [esp+0x2C], xmm0
            CallAt(c, R32(0x922528u), 0x001CB6FD);  // 001CB6F7 call [0x00922528]
            c.eax = R32(c.esp + 0x2Cu);  // 001CB6FD mov eax, [esp+0x2C]
            c.ecx = R32(c.esp + 0x24u);  // 001CB701 mov ecx, [esp+0x24]
            c.edx = R32(c.esp + 0x28u);  // 001CB705 mov edx, [esp+0x28]
            W32(c.esp + 0x20u, c.eax);  // 001CB709 mov [esp+0x20], eax
            c.esp = c.esp + 0x8u;  // 001CB70D add esp, 0x08
            c.eax = c.esp + 0x10u;  // 001CB710 lea eax, [esp+0x10]
            W32(c.esp + 0x10u, c.ecx);  // 001CB714 mov [esp+0x10], ecx
            W32(c.esp + 0x14u, c.edx);  // 001CB718 mov [esp+0x14], edx
            Push(c, c.eax);  // 001CB71C push eax
            goto loc_001CB74E;  // 001CB71D jmp 0x001CB74E
        }
        c.ecx = c.esp + 0x1Cu;  // 001CB71F lea ecx, [esp+0x1C]
        Push(c, c.ebp);  // 001CB723 push ebp
        Push(c, c.ecx);  // 001CB724 push ecx
        CallAt(c, R32(0x922B20u), 0x001CB72B);  // 001CB725 call [0x00922B20]
        c.edx = R32(c.eax);  // 001CB72B mov edx, [eax]
        W32(c.esp + 0x18u, c.edx);  // 001CB72D mov [esp+0x18], edx
        c.ecx = R32(c.eax + 0x4u);  // 001CB731 mov ecx, [eax+0x04]
        W32(c.esp + 0x1Cu, c.ecx);  // 001CB734 mov [esp+0x1C], ecx
        c.edx = R32(c.eax + 0x8u);  // 001CB738 mov edx, [eax+0x08]
        c.esp = c.esp + 0x8u;  // 001CB73B add esp, 0x08
        c.eax = c.esp + 0x10u;  // 001CB73E lea eax, [esp+0x10]
        W32(c.esp + 0x18u, c.edx);  // 001CB742 mov [esp+0x18], edx
        Push(c, c.eax);  // 001CB746 push eax
        goto loc_001CB74E;  // 001CB747 jmp 0x001CB74E
    }
    c.ecx = c.esp + 0x3Cu;  // 001CB749 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001CB74D push ecx
loc_001CB74E:
    Push(c, 0x3F800000u);  // 001CB74E push 0x3F800000
    Push(c, c.esi);  // 001CB753 push esi
    CallAt(c, R32(0x922698u), 0x001CB75A);  // 001CB754 call [0x00922698]
    c.esp = c.esp + 0xCu;  // 001CB75A add esp, 0x0C
    Push(c, c.ecx);  // 001CB75D push ecx
    W32(c.esp + 0x58u, c.esp);  // 001CB75E mov [esp+0x58], esp
    c.eax = c.esp;  // 001CB762 mov eax, esp
    c.edx = c.esp + 0x58u;  // 001CB764 lea edx, [esp+0x58]
    Push(c, c.edx);  // 001CB768 push edx
    W32(c.eax, c.esi);  // 001CB769 mov [eax], esi
    CallAt(c, 0x001A2840, 0x001CB770);  // 001CB76B call 0x001A2840
    W32(c.esp + 0x5Cu, 0x3E800000u);  // 001CB770 mov dword ptr [esp+0x5C], 0x3E800000
    c.eax = R32(c.esp + 0x5Cu);  // 001CB778 mov eax, [esp+0x5C]
    Push(c, c.eax);  // 001CB77C push eax
    CallAt(c, 0x0011E4F0, 0x001CB782);  // 001CB77D call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 001CB782 add esp, 0x0C
    c.ecx = c.esp + 0x4Cu;  // 001CB785 lea ecx, [esp+0x4C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 001CB789 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001CB796);  // 001CB791 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 001CB796 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 001CB79A pop edi
    c.esi = Pop(c);  // 001CB79B pop esi
    c.ebp = Pop(c);  // 001CB79C pop ebp
    W32(c.fs_base, c.ecx);  // 001CB79D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001CB7A4 pop ebx
    c.esp = c.esp + 0x24u;  // 001CB7A5 add esp, 0x24
    return Ret(c);  // 001CB7A8 ret
}

// BroScr_ChooseFlankOrCoverMe (001D5F70): a soldier's call when suppressed: picks flankLeft, flankRight or coverme by the timers of his team and himself and says it (BroScr_BattleChatter), then sets the next times
void BroScr_ChooseFlankOrCoverMe(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001D5F70 push 0xFFFFFFFF
    Push(c, 0x3719B3u);  // 001D5F72 push 0x3719B3
    c.eax = R32(c.fs_base);  // 001D5F77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001D5F7D push eax
    W32(c.fs_base, c.esp);  // 001D5F7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 001D5F85 sub esp, 0x30
    Push(c, c.ebx);  // 001D5F88 push ebx
    Push(c, c.ebp);  // 001D5F89 push ebp
    Push(c, c.esi);  // 001D5F8A push esi
    c.ebx = 0u;  // 001D5F8B xor ebx, ebx
    Push(c, c.edi);  // 001D5F8D push edi
    W32(c.esp + 0x18u, c.ebx);  // 001D5F8E mov [esp+0x18], ebx
    c.esi = R32(c.esp + 0x50u);  // 001D5F92 mov esi, [esp+0x50]
    Push(c, c.ecx);  // 001D5F96 push ecx
    c.eax = c.esp;  // 001D5F97 mov eax, esp
    W32(c.esp + 0x4Cu, c.ebx);  // 001D5F99 mov [esp+0x4C], ebx
    W32(c.esp + 0x20u, c.esp);  // 001D5F9D mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001D5FA1 mov [eax], esi
    CallAt(c, 0x001D5A50, 0x001D5FA8);  // 001D5FA3 call 0x001D5A50
    c.eax = c.esp;  // 001D5FA8 mov eax, esp
    W32(c.eax, c.esi);  // 001D5FAA mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001D5FAC lea eax, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 001D5FB0 mov [esp+0x20], esp
    Push(c, c.eax);  // 001D5FB4 push eax
    CallAt(c, 0x001A1510, 0x001D5FBA);  // 001D5FB5 call 0x001A1510
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D5FBA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D5FBC add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 001D5FC1 jnz 0x001D601C
        CallAt(c, R32(0x9223C4u), 0x001D5FC9);  // 001D5FC3 call [0x009223C4]
        Push(c, c.esi);  // 001D5FC9 push esi
        c.ebp = c.eax;  // 001D5FCA mov ebp, eax
        CallAt(c, 0x0011DB20, 0x001D5FD1);  // 001D5FCC call 0x0011DB20
        c.edi = c.eax;  // 001D5FD1 mov edi, eax
        c.esp = c.esp + 0x4u;  // 001D5FD3 add esp, 0x04
        if (c.edi == c.ebx) {  // 001D5FD8 jnz 0x001D5FDF
            c.edi = 0x922E94u;  // 001D5FDA mov edi, 0x922E94
        }
        Push(c, 0xAD8F34A0u);  // 001D5FDF push 0xAD8F34A0
        c.ecx = c.edi;  // 001D5FE4 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001D5FEB);  // 001D5FE6 call 0x0011DB70
        if (c.eax == c.ebx) {  // 001D5FED jnz 0x001D6001
            c.eax = R32(0x922EC0u);  // 001D5FEF mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001D5FF4 push eax
            Push(c, 0xAD8F34A0u);  // 001D5FF5 push 0xAD8F34A0
            c.ecx = c.edi;  // 001D5FFA mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001D6001);  // 001D5FFC call 0x0011EA10
        }
        Push(c, c.ecx);  // 001D6001 push ecx
        W32(c.eax, c.ebp);  // 001D6002 mov [eax], ebp
        c.eax = c.esp;  // 001D6004 mov eax, esp
        W32(c.esp + 0x54u, c.esp);  // 001D6006 mov [esp+0x54], esp
        W32(c.eax, c.esi);  // 001D600A mov [eax], esi
        CallAt(c, 0x001950A0, 0x001D6011);  // 001D600C call 0x001950A0
        c.esp = c.esp + 0x4u;  // 001D6011 add esp, 0x04
        W8(c.eax, uint8_t(0x0u));  // 001D6014 mov byte ptr [eax], 0x00
        goto loc_001D63F3;  // 001D6017 jmp 0x001D63F3
    }
    Push(c, c.ecx);  // 001D601C push ecx
    c.eax = c.esp;  // 001D601D mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001D601F lea ecx, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 001D6023 mov [esp+0x20], esp
    Push(c, c.ecx);  // 001D6027 push ecx
    W32(c.eax, c.esi);  // 001D6028 mov [eax], esi
    CallAt(c, 0x001CB7B0, 0x001D602F);  // 001D602A call 0x001CB7B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D602F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D6031 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_001D63F3;  // 001D6036 jnz 0x001D63F3
    c.edx = R32(0x922EC0u);  // 001D603C mov edx, [0x00922EC0]
    c.eax = c.esp + 0x54u;  // 001D6042 lea eax, [esp+0x54]
    Push(c, 0x826968u);  // 001D6046 push 0x826968
    Push(c, c.eax);  // 001D604B push eax
    W32(c.esp + 0x1Cu, c.edx);  // 001D604C mov [esp+0x1C], edx
    CallAt(c, 0x0011D7C0, 0x001D6055);  // 001D6050 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001D6055 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001D6312;  // 001D605A jnz 0x001D6312
    c.ecx = c.esp + 0x54u;  // 001D6060 lea ecx, [esp+0x54]
    Push(c, 0x82695Cu);  // 001D6064 push 0x82695C
    Push(c, c.ecx);  // 001D6069 push ecx
    CallAt(c, 0x0011D7C0, 0x001D606F);  // 001D606A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001D606F add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001D6312;  // 001D6074 jnz 0x001D6312
    c.edx = c.esp + 0x54u;  // 001D607A lea edx, [esp+0x54]
    Push(c, 0x826954u);  // 001D607E push 0x826954
    Push(c, c.edx);  // 001D6083 push edx
    CallAt(c, 0x0011D7C0, 0x001D6089);  // 001D6084 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001D6089 add esp, 0x08
    Push(c, c.ecx);  // 001D608C push ecx
    ua = (c.eax & 0xFF);
    c.eax = c.esp;  // 001D608F mov eax, esp
    W32(c.eax, c.esi);  // 001D6091 mov [eax], esi
    if (ua == 0) goto loc_001D624B;  // 001D6093 jz 0x001D624B
    W32(c.esp + 0x20u, c.esp);  // 001D6099 mov [esp+0x20], esp
    CallAt(c, 0x001923A0, 0x001D60A2);  // 001D609D call 0x001923A0
    c.eax = R32(c.eax);  // 001D60A2 mov eax, [eax]
    W32(c.esp + 0x20u, c.eax);  // 001D60A4 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001D60A8 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7F6A60u));  // 001D60AE mulss xmm0, [0x007F6A60]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x805688u));  // 001D60B6 addss xmm0, [0x00805688]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001D60BE movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 001D60C4 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 001D60C8 add esp, 0x04
    Push(c, c.ecx);  // 001D60CB push ecx
    c.ecx = c.esp + 0x18u;  // 001D60CC lea ecx, [esp+0x18]
    CallAt(c, 0x0011A750, 0x001D60D5);  // 001D60D0 call 0x0011A750
    Push(c, c.ecx);  // 001D60D5 push ecx
    c.eax = c.esp;  // 001D60D6 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001D60D8 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001D60DC mov [eax], esi
    CallAt(c, 0x00197990, 0x001D60E3);  // 001D60DE call 0x00197990
    c.eax = R32(c.eax);  // 001D60E3 mov eax, [eax]
    c.edx = R32(c.esp + 0x18u);  // 001D60E5 mov edx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 001D60E9 add esp, 0x04
    c.edi = c.eax + c.edx * 1;  // 001D60EC lea edi, [eax+edx*1]
    CallAt(c, R32(0x9223C4u), 0x001D60F5);  // 001D60EF call [0x009223C4]
    c.ecx = 0u;  // 001D60F5 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 001D60F9 setnle cl
    c.eax = c.ecx;  // 001D60FC mov eax, ecx
    if (c.eax == c.ebx) goto loc_001D617B;  // 001D6100 jz 0x001D617B
    c.edx = c.esp + 0x20u;  // 001D6102 lea edx, [esp+0x20]
    Push(c, c.edx);  // 001D6106 push edx
    c.ecx = c.esp + 0x54u;  // 001D6107 lea ecx, [esp+0x54]
    CallAt(c, 0x001814C0, 0x001D6110);  // 001D610B call 0x001814C0
    Push(c, c.eax);  // 001D6110 push eax
    CallAt(c, 0x0011A860, 0x001D6116);  // 001D6111 call 0x0011A860
    c.esp = c.esp + 0x4u;  // 001D6116 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 001D611B jnz 0x001D614A
        c.eax = c.esp + 0x1Cu;  // 001D611D lea eax, [esp+0x1C]
        Push(c, c.eax);  // 001D6121 push eax
        c.ecx = c.esp + 0x54u;  // 001D6122 lea ecx, [esp+0x54]
        CallAt(c, 0x0011B2D0, 0x001D612B);  // 001D6126 call 0x0011B2D0
        Push(c, 0x83208Cu);  // 001D612B push 0x83208C
        Push(c, c.eax);  // 001D6130 push eax
        W8(c.esp + 0x50u, uint8_t(0x1u));  // 001D6131 mov byte ptr [esp+0x50], 0x01
        W32(c.esp + 0x20u, 0x1u);  // 001D6136 mov dword ptr [esp+0x20], 0x01
        CallAt(c, 0x0011D7C0, 0x001D6143);  // 001D613E call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001D6143 add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_001D617B;  // 001D6148 jz 0x001D617B
    }
    Push(c, c.ecx);  // 001D614A push ecx
    c.eax = c.esp;  // 001D614B mov eax, esp
    c.ecx = c.esp + 0x28u;  // 001D614D lea ecx, [esp+0x28]
    W32(c.esp + 0x18u, c.esp);  // 001D6151 mov [esp+0x18], esp
    Push(c, c.ecx);  // 001D6155 push ecx
    W32(c.eax, c.esi);  // 001D6156 mov [eax], esi
    CallAt(c, 0x00182950, 0x001D615D);  // 001D6158 call 0x00182950
    c.esp = c.esp + 0x8u;  // 001D615D add esp, 0x08
    c.edi = c.eax;  // 001D6160 mov edi, eax
    CallAt(c, R32(0x9223C4u), 0x001D6168);  // 001D6162 call [0x009223C4]
    c.edi = R32(c.edi);  // 001D6168 mov edi, [edi]
    c.edx = 0u;  // 001D616A xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 001D616E setnle dl
    c.eax = c.edx;  // 001D6171 mov eax, edx
    if (c.eax == c.ebx) goto loc_001D617B;  // 001D6175 jz 0x001D617B
    SetLow8(c.ebx, 0x1u);  // 001D6177 mov bl, 0x01
    goto loc_001D617D;  // 001D6179 jmp 0x001D617D
loc_001D617B:
    SetLow8(c.ebx, 0u);  // 001D617B xor bl, bl
loc_001D617D:
    ua = uint32_t(R8(c.esp + 0x18u)); ub = 0x1u;
    W32(c.esp + 0x48u, 0x0u);  // 001D6182 mov dword ptr [esp+0x48], 0x00
    if ((ua & ub) != 0) {  // 001D618A jz 0x001D6195
        c.ecx = c.esp + 0x1Cu;  // 001D618C lea ecx, [esp+0x1C]
        CallAt(c, 0x0011D640, 0x001D6195);  // 001D6190 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_001D63F3;  // 001D6197 jz 0x001D63F3
    c.eax = c.esp + 0x28u;  // 001D619D lea eax, [esp+0x28]
    Push(c, c.eax);  // 001D61A1 push eax
    c.ecx = 0x9236DCu;  // 001D61A2 mov ecx, 0x9236DC
    CallAt(c, 0x00119DA0, 0x001D61AC);  // 001D61A7 call 0x00119DA0
    Push(c, c.eax);  // 001D61AC push eax
    c.ecx = c.esp + 0x38u;  // 001D61AD lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 001D61B1 push ecx
    c.ecx = c.esp + 0x58u;  // 001D61B2 lea ecx, [esp+0x58]
    CallAt(c, 0x00119DA0, 0x001D61BB);  // 001D61B6 call 0x00119DA0
    Push(c, c.eax);  // 001D61BB push eax
    CallAt(c, 0x0011A5F0, 0x001D61C1);  // 001D61BC call 0x0011A5F0
    x87_push(c, double(F(0x83EE50u)));  // 001D61C1 fld [0x0083EE50]
    c.esp = c.esp + 0x8u;  // 001D61C7 add esp, 0x08
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001D61CA fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001D61CC fstp st0
    if (!(da > db)) goto loc_001D63F3;  // 001D61CE jbe 0x001D63F3
    Push(c, c.ecx);  // 001D61D4 push ecx
    c.edx = c.esp + 0x58u;  // 001D61D5 lea edx, [esp+0x58]
    c.ecx = c.esp;  // 001D61D9 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 001D61DB mov [esp+0x54], esp
    Push(c, c.edx);  // 001D61DF push edx
    CallAt(c, 0x0011D5E0, 0x001D61E5);  // 001D61E0 call 0x0011D5E0
    Push(c, c.ecx);  // 001D61E5 push ecx
    c.eax = c.esp;  // 001D61E6 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 001D61E8 mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 001D61EC mov [eax], esi
    CallAt(c, 0x001C70A0, 0x001D61F3);  // 001D61EE call 0x001C70A0
    CallAt(c, R32(0x9223C4u), 0x001D61F9);  // 001D61F3 call [0x009223C4]
    c.esp = c.esp + 0x4u;  // 001D61F9 add esp, 0x04
    c.edi = c.eax;  // 001D61FC mov edi, eax
    c.eax = c.esp;  // 001D61FE mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 001D6200 mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 001D6204 mov [eax], esi
    CallAt(c, 0x00197990, 0x001D620B);  // 001D6206 call 0x00197990
    W32(c.eax, c.edi);  // 001D620B mov [eax], edi
    c.eax = c.esp;  // 001D620D mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 001D620F mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 001D6213 mov [eax], esi
    CallAt(c, 0x001923A0, 0x001D621A);  // 001D6215 call 0x001923A0
    Push(c, 0x3F800000u);  // 001D621A push 0x3F800000
    c.edi = c.eax;  // 001D621F mov edi, eax
    CallAt(c, R32(0x922230u), 0x001D6227);  // 001D6221 call [0x00922230]
    c.esp = c.esp + 0x8u;  // 001D6227 add esp, 0x08
    FstpF(c, c.edi);  // 001D622A fstp [edi]
    CallAt(c, R32(0x9223C4u), 0x001D6232);  // 001D622C call [0x009223C4]
    c.eax = c.eax + 0xBB8u;  // 001D6232 add eax, 0xBB8
    Push(c, c.eax);  // 001D6237 push eax
    Push(c, c.ecx);  // 001D6238 push ecx
    c.eax = c.esp;  // 001D6239 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 001D623B mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 001D623F mov [eax], esi
    CallAt(c, 0x00182E90, 0x001D6246);  // 001D6241 call 0x00182E90
    goto loc_001D63F0;  // 001D6246 jmp 0x001D63F0
loc_001D624B:
    W32(c.esp + 0x54u, c.esp);  // 001D624B mov [esp+0x54], esp
    CallAt(c, 0x001923A0, 0x001D6254);  // 001D624F call 0x001923A0
    c.eax = R32(c.eax);  // 001D6254 mov eax, [eax]
    W32(c.esp + 0x54u, c.eax);  // 001D6256 mov [esp+0x54], eax
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 001D625A movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7F6A60u));  // 001D6260 mulss xmm0, [0x007F6A60]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x805688u));  // 001D6268 addss xmm0, [0x00805688]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 001D6270 movss [esp+0x54], xmm0
    c.ecx = R32(c.esp + 0x54u);  // 001D6276 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x4u;  // 001D627A add esp, 0x04
    Push(c, c.ecx);  // 001D627D push ecx
    c.ecx = c.esp + 0x18u;  // 001D627E lea ecx, [esp+0x18]
    CallAt(c, 0x0011A750, 0x001D6287);  // 001D6282 call 0x0011A750
    Push(c, c.ecx);  // 001D6287 push ecx
    c.eax = c.esp;  // 001D6288 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 001D628A mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 001D628E mov [eax], esi
    CallAt(c, 0x00197990, 0x001D6295);  // 001D6290 call 0x00197990
    c.eax = R32(c.eax);  // 001D6295 mov eax, [eax]
    c.edx = R32(c.esp + 0x18u);  // 001D6297 mov edx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 001D629B add esp, 0x04
    c.edi = c.eax + c.edx * 1;  // 001D629E lea edi, [eax+edx*1]
    CallAt(c, R32(0x9223C4u), 0x001D62A7);  // 001D62A1 call [0x009223C4]
    c.ecx = 0u;  // 001D62A7 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 001D62AB setnle cl
    c.eax = c.ecx;  // 001D62AE mov eax, ecx
    if (c.eax == c.ebx) goto loc_001D63F3;  // 001D62B2 jz 0x001D63F3
    Push(c, c.ecx);  // 001D62B8 push ecx
    c.edx = c.esp + 0x58u;  // 001D62B9 lea edx, [esp+0x58]
    c.ecx = c.esp;  // 001D62BD mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 001D62BF mov [esp+0x54], esp
    Push(c, c.edx);  // 001D62C3 push edx
    CallAt(c, 0x0011D5E0, 0x001D62C9);  // 001D62C4 call 0x0011D5E0
    Push(c, c.ecx);  // 001D62C9 push ecx
    c.eax = c.esp;  // 001D62CA mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 001D62CC mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 001D62D0 mov [eax], esi
    CallAt(c, 0x001C70A0, 0x001D62D7);  // 001D62D2 call 0x001C70A0
    CallAt(c, R32(0x9223C4u), 0x001D62DD);  // 001D62D7 call [0x009223C4]
    c.esp = c.esp + 0x4u;  // 001D62DD add esp, 0x04
    c.edi = c.eax;  // 001D62E0 mov edi, eax
    c.eax = c.esp;  // 001D62E2 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 001D62E4 mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 001D62E8 mov [eax], esi
    CallAt(c, 0x00197990, 0x001D62EF);  // 001D62EA call 0x00197990
    W32(c.eax, c.edi);  // 001D62EF mov [eax], edi
    c.eax = c.esp;  // 001D62F1 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 001D62F3 mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 001D62F7 mov [eax], esi
    CallAt(c, 0x001923A0, 0x001D62FE);  // 001D62F9 call 0x001923A0
    Push(c, 0x3F800000u);  // 001D62FE push 0x3F800000
    c.esi = c.eax;  // 001D6303 mov esi, eax
    CallAt(c, R32(0x922230u), 0x001D630B);  // 001D6305 call [0x00922230]
    FstpF(c, c.esi);  // 001D630B fstp [esi]
    goto loc_001D63F0;  // 001D630D jmp 0x001D63F0
loc_001D6312:
    Push(c, c.ecx);  // 001D6312 push ecx
    c.eax = c.esp;  // 001D6313 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 001D6315 mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 001D6319 mov [eax], esi
    CallAt(c, 0x001923A0, 0x001D6320);  // 001D631B call 0x001923A0
    c.eax = R32(c.eax);  // 001D6320 mov eax, [eax]
    LoadSS(c, 1, R32(0x83EDE0u));  // 001D6322 movss xmm1, dword ptr [0x0083EDE0]
    W32(c.esp + 0x54u, c.eax);  // 001D632A mov [esp+0x54], eax
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 001D632E movss xmm0, dword ptr [esp+0x54]
    c.esp = c.esp + 0x4u;  // 001D6334 add esp, 0x04
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001D6337 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001D633B addss xmm0, xmm1
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001D6346 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001D634A cvttss2si edi, xmm0
    if (!EvenParity(ua & ub)) {  // 001D634E jp 0x001D6356
        c.edi = R32(0x922EC0u);  // 001D6350 mov edi, [0x00922EC0]
    }
    Push(c, c.ecx);  // 001D6356 push ecx
    W32(c.esp + 0x54u, c.esp);  // 001D6357 mov [esp+0x54], esp
    c.eax = c.esp;  // 001D635B mov eax, esp
    c.ecx = c.esp + 0x54u;  // 001D635D lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 001D6361 push ecx
    W32(c.eax, c.esi);  // 001D6362 mov [eax], esi
    CallAt(c, 0x00182C90, 0x001D6369);  // 001D6364 call 0x00182C90
    c.eax = R32(c.eax);  // 001D6369 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 001D636B add esp, 0x08
    c.edi = c.edi + c.eax;  // 001D636E add edi, eax
    CallAt(c, R32(0x9223C4u), 0x001D6376);  // 001D6370 call [0x009223C4]
    c.edx = 0u;  // 001D6376 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 001D637A setnle dl
    c.eax = c.edx;  // 001D637D mov eax, edx
    if (c.eax == c.ebx) goto loc_001D63F3;  // 001D6381 jz 0x001D63F3
    Push(c, c.ecx);  // 001D6383 push ecx
    c.eax = c.esp + 0x58u;  // 001D6384 lea eax, [esp+0x58]
    c.ecx = c.esp;  // 001D6388 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 001D638A mov [esp+0x54], esp
    Push(c, c.eax);  // 001D638E push eax
    CallAt(c, 0x0011D5E0, 0x001D6394);  // 001D638F call 0x0011D5E0
    Push(c, c.ecx);  // 001D6394 push ecx
    c.eax = c.esp;  // 001D6395 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 001D6397 mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 001D639B mov [eax], esi
    CallAt(c, 0x001C70A0, 0x001D63A2);  // 001D639D call 0x001C70A0
    CallAt(c, R32(0x9223C4u), 0x001D63A8);  // 001D63A2 call [0x009223C4]
    c.esp = c.esp + 0x4u;  // 001D63A8 add esp, 0x04
    c.edi = c.eax;  // 001D63AB mov edi, eax
    c.eax = c.esp;  // 001D63AD mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 001D63AF mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 001D63B3 mov [eax], esi
    CallAt(c, 0x00197990, 0x001D63BA);  // 001D63B5 call 0x00197990
    W32(c.eax, c.edi);  // 001D63BA mov [eax], edi
    c.eax = c.esp;  // 001D63BC mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 001D63BE mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 001D63C2 mov [eax], esi
    CallAt(c, 0x001923A0, 0x001D63C9);  // 001D63C4 call 0x001923A0
    Push(c, 0x3F800000u);  // 001D63C9 push 0x3F800000
    c.edi = c.eax;  // 001D63CE mov edi, eax
    CallAt(c, R32(0x922230u), 0x001D63D6);  // 001D63D0 call [0x00922230]
    c.esp = c.esp + 0x8u;  // 001D63D6 add esp, 0x08
    FstpF(c, c.edi);  // 001D63D9 fstp [edi]
    CallAt(c, R32(0x9223C4u), 0x001D63E1);  // 001D63DB call [0x009223C4]
    Push(c, c.eax);  // 001D63E1 push eax
    Push(c, c.ecx);  // 001D63E2 push ecx
    c.eax = c.esp;  // 001D63E3 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 001D63E5 mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 001D63E9 mov [eax], esi
    CallAt(c, 0x00182DA0, 0x001D63F0);  // 001D63EB call 0x00182DA0
loc_001D63F0:
    c.esp = c.esp + 0x8u;  // 001D63F0 add esp, 0x08
loc_001D63F3:
    c.ecx = c.esp + 0x54u;  // 001D63F3 lea ecx, [esp+0x54]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 001D63F7 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D6404);  // 001D63FF call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 001D6404 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 001D6408 pop edi
    c.esi = Pop(c);  // 001D6409 pop esi
    c.ebp = Pop(c);  // 001D640A pop ebp
    W32(c.fs_base, c.ecx);  // 001D640B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001D6412 pop ebx
    c.esp = c.esp + 0x3Cu;  // 001D6413 add esp, 0x3C
    return Ret(c);  // 001D6416 ret
}

// GScr_Vehicle_FireWeapon (00308150): script call: a vehicle's weapon fired from its barrel or flash tags, aimed at its target within 10 degrees: bullet, projectile or spread projectile, the fire event, the push back and the reload time
void GScr_Vehicle_FireWeapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00308150 push ebp
    c.ebp = c.esp;  // 00308151 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00308153 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x114u;  // 00308156 sub esp, 0x114
    c.ecx = R32(c.ebp + 0x8u);  // 0030815C mov ecx, [ebp+0x08]
    Push(c, c.ebx);  // 0030815F push ebx
    c.eax = c.ecx;  // 00308160 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308162 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 0030816C push esi
    Push(c, c.edi);  // 0030816D push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00308710;  // 0030816E jnl 0x00308710
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308174 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030817B shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308710;  // 00308180 jnz 0x00308710
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 00308186 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_00308710;  // 0030818F jz 0x00308710
    c.edi = R32(c.ebx + 0x248u);  // 00308195 mov edi, [ebx+0x248]
    ua = c.edi;
    W32(c.esp + 0x8Cu, c.edi);  // 0030819D mov [esp+0x8C], edi
    if (ua == 0) goto loc_00308710;  // 003081A4 jz 0x00308710
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x178u)))));  // 003081AA movsx eax, word ptr [edi+0x178]
    c.xmm[0].f[0] = float(int32_t(R32(c.ebx + 0x350u)));  // 003081B1 cvtsi2ss xmm0, [ebx+0x350]
    c.xmm[1] = X86Xmm{};  // 003081B9 xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.esi = R32(c.eax * 4 + 0x950A28u);  // 003081BF mov esi, [eax*4+0x950A28]
    if (fa >= fb) {  // 003081C6 jb 0x003081D5
        Push(c, 0x831938u);  // 003081C8 push 0x831938
        CallAt(c, 0x002A93D0, 0x003081D2);  // 003081CD call 0x002A93D0
        c.esp = c.esp + 0x4u;  // 003081D2 add esp, 0x04
    }
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x3u)));  // 003081D5 mov al, byte ptr [ebx+0x03]
    if ((c.eax & 0xFF) == 0) {  // 003081DA jnz 0x00308215
        c.ebx = R32(c.ebx + 0x264u);  // 003081DC mov ebx, [ebx+0x264]
        if (c.ebx != 0) {  // 003081E4 jz 0x003081FE
            c.eax = c.ebx + 0x6u;  // 003081E6 lea eax, [ebx+0x06]
            Push(c, c.eax);  // 003081E9 push eax
            Push(c, 0x831918u);  // 003081EA push 0x831918
            CallAt(c, 0x002A93D0, 0x003081F4);  // 003081EF call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 003081F4 add esp, 0x08
            c.edi = Pop(c);  // 003081F7 pop edi
            c.esi = Pop(c);  // 003081F8 pop esi
            c.ebx = Pop(c);  // 003081F9 pop ebx
            c.esp = c.ebp;  // 003081FA mov esp, ebp
            c.ebp = Pop(c);  // 003081FC pop ebp
            return Ret(c);  // 003081FD ret
        }
        c.eax = 0u;  // 003081FE xor eax, eax
        Push(c, c.eax);  // 00308200 push eax
        Push(c, 0x831918u);  // 00308201 push 0x831918
        CallAt(c, 0x002A93D0, 0x0030820B);  // 00308206 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 0030820B add esp, 0x08
        c.edi = Pop(c);  // 0030820E pop edi
        c.esi = Pop(c);  // 0030820F pop esi
        c.ebx = Pop(c);  // 00308210 pop ebx
        c.esp = c.ebp;  // 00308211 mov esp, ebp
        c.ebp = Pop(c);  // 00308213 pop ebp
        return Ret(c);  // 00308214 ret
    }
    c.edx = R32(0x95F4D8u);  // 00308215 mov edx, [0x0095F4D8]
    c.ecx = (c.eax & 0xFF);  // 0030821B movzx ecx, al
    c.eax = R32(c.edx + c.ecx * 4);  // 0030821E mov eax, [edx+ecx*4]
    W32(c.esp + 0x84u, c.eax);  // 00308221 mov [esp+0x84], eax
    c.eax = R32(c.eax + 0x94u);  // 00308228 mov eax, [eax+0x94]
    if (c.eax == 0) goto loc_00308244;  // 00308230 jz 0x00308244
    if (c.eax == 0x2u) goto loc_00308244;  // 00308235 jz 0x00308244
    Push(c, 0x8318E0u);  // 00308237 push 0x8318E0
    CallAt(c, 0x002A93D0, 0x00308241);  // 0030823C call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 00308241 add esp, 0x04
loc_00308244:
    c.eax = R32(c.edi + 0x2C4u);  // 00308244 mov eax, [edi+0x2C4]
    if (int32_t(c.eax) < 0) {  // 0030824C jnl 0x00308287
        c.ebx = R32(c.ebx + 0x264u);  // 0030824E mov ebx, [ebx+0x264]
        if (c.ebx != 0) {  // 00308256 jz 0x00308270
            c.eax = c.ebx + 0x6u;  // 00308258 lea eax, [ebx+0x06]
            Push(c, c.eax);  // 0030825B push eax
            Push(c, 0x8318C8u);  // 0030825C push 0x8318C8
            CallAt(c, 0x002A93D0, 0x00308266);  // 00308261 call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 00308266 add esp, 0x08
            c.edi = Pop(c);  // 00308269 pop edi
            c.esi = Pop(c);  // 0030826A pop esi
            c.ebx = Pop(c);  // 0030826B pop ebx
            c.esp = c.ebp;  // 0030826C mov esp, ebp
            c.ebp = Pop(c);  // 0030826E pop ebp
            return Ret(c);  // 0030826F ret
        }
        c.eax = 0u;  // 00308270 xor eax, eax
        Push(c, c.eax);  // 00308272 push eax
        Push(c, 0x8318C8u);  // 00308273 push 0x8318C8
        CallAt(c, 0x002A93D0, 0x0030827D);  // 00308278 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 0030827D add esp, 0x08
        c.edi = Pop(c);  // 00308280 pop edi
        c.esi = Pop(c);  // 00308281 pop esi
        c.ebx = Pop(c);  // 00308282 pop ebx
        c.esp = c.ebp;  // 00308283 mov esp, ebp
        c.ebp = Pop(c);  // 00308285 pop ebp
        return Ret(c);  // 00308286 ret
    }
    c.ecx = c.esp + 0xE0u;  // 00308287 lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 0030828E push ecx
    Push(c, c.eax);  // 0030828F push eax
    Push(c, c.ebx);  // 00308290 push ebx
    CallAt(c, 0x002E3780, 0x00308296);  // 00308291 call 0x002E3780
    c.eax = R32(c.esi + 0x2Cu);  // 00308296 mov eax, [esi+0x2C]
    c.esp = c.esp + 0xCu;  // 00308299 add esp, 0x0C
    if (c.eax != 0) {  // 0030829E jz 0x003082CA
        c.esi = R32(c.edi + 0x188u);  // 003082A0 mov esi, [edi+0x188]
        c.eax = c.esi;  // 003082A6 mov eax, esi
        ua = 0u; ub = c.eax;
        c.eax = 0u - c.eax;  // 003082A8 neg eax
        c.eax = (ua < ub) ? 0xFFFFFFFFu : 0u;  // 003082AA sbb eax, eax
        c.ecx = 0x2u;  // 003082AC mov ecx, 0x02
        c.edx = 0u;  // 003082B1 xor edx, edx
        c.eax = c.eax & c.ecx;  // 003082B3 and eax, ecx
        SetLow8(c.edx, (c.esi != 0) ? 1u : 0u);  // 003082B7 setnz dl
        W32(c.esp + 0x14u, c.ecx);  // 003082BA mov [esp+0x14], ecx
        c.edx = c.edx + 0xAEu;  // 003082BE add edx, 0xAE
        W32(c.esp + 0x1Cu, c.edx);  // 003082C4 mov [esp+0x1C], edx
        goto loc_003082E0;  // 003082C8 jmp 0x003082E0
    }
    W32(c.esp + 0x14u, 0x1u);  // 003082CA mov dword ptr [esp+0x14], 0x01
    c.ecx = R32(c.esp + 0x14u);  // 003082D2 mov ecx, [esp+0x14]
    c.eax = 0u;  // 003082D6 xor eax, eax
    W32(c.esp + 0x1Cu, 0xA3u);  // 003082D8 mov dword ptr [esp+0x1C], 0xA3
loc_003082E0:
    if (int32_t(c.ecx) <= 0) goto loc_0030867A;  // 003082E2 jle 0x0030867A
    c.eax = c.eax * 4 + 0x9886E8u;  // 003082E8 lea eax, [eax*4+0x9886E8]
    W32(c.esp + 0x10u, c.eax);  // 003082EF mov [esp+0x10], eax
    W32(c.esp + 0x18u, c.ecx);  // 003082F3 mov [esp+0x18], ecx
    goto loc_00308300;  // 003082F7 jmp 0x00308300
loc_00308300:
    c.eax = R32(c.ebx + 0x22Cu);  // 00308300 mov eax, [ebx+0x22C]
    if (c.eax == 0) goto loc_0030832A;  // 00308308 jz 0x0030832A
    c.ecx = R32(c.esp + 0x10u);  // 0030830A mov ecx, [esp+0x10]
    c.esi = R32(c.ecx);  // 0030830E mov esi, [ecx]
    CallAt(c, 0x0023AEA0, 0x00308315);  // 00308310 call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_0030832A;  // 00308317 jl 0x0030832A
    c.edx = c.esp + 0x90u;  // 00308319 lea edx, [esp+0x90]
    Push(c, c.edx);  // 00308320 push edx
    Push(c, c.eax);  // 00308321 push eax
    Push(c, c.ebx);  // 00308322 push ebx
    CallAt(c, 0x002E3780, 0x00308328);  // 00308323 call 0x002E3780
    goto loc_0030834D;  // 00308328 jmp 0x0030834D
loc_0030832A:
    c.eax = R32(c.ebx + 0x264u);  // 0030832A mov eax, [ebx+0x264]
    if (c.eax != 0) {  // 00308332 jz 0x00308339
        c.eax = c.eax + 0x6u;  // 00308334 add eax, 0x06
        goto loc_0030833B;  // 00308337 jmp 0x0030833B
    }
    c.eax = 0u;  // 00308339 xor eax, eax
loc_0030833B:
    Push(c, c.eax);  // 0030833B push eax
    c.eax = R32(c.esp + 0x14u);  // 0030833C mov eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 00308340 mov ecx, [eax]
    Push(c, c.ecx);  // 00308342 push ecx
    Push(c, 0x8318B8u);  // 00308343 push 0x8318B8
    CallAt(c, 0x002A93D0, 0x0030834D);  // 00308348 call 0x002A93D0
loc_0030834D:
    c.eax = R32(c.ebx + 0x1A0u);  // 0030834D mov eax, [ebx+0x1A0]
    c.esp = c.esp + 0xCu;  // 00308353 add esp, 0x0C
    if (c.eax == 0) goto loc_003084D1;  // 00308358 jz 0x003084D1
    if (R32(c.esp + 0x14u) != 0x1u) goto loc_003084D1;  // 00308363 jnz 0x003084D1
    c.eax = R32(c.edi + 0x1ACu);  // 00308369 mov eax, [edi+0x1AC]
    if (c.eax != 0) goto loc_003084D1;  // 00308371 jnz 0x003084D1
    LoadSS(c, 0, R32(c.edi + 0x1D0u));  // 00308377 movss xmm0, dword ptr [edi+0x1D0]
    c.xmm[3] = X86Xmm{};  // 0030837F xorps xmm3, xmm3
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 00308385 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_003083B1;  // 00308389 jp 0x003083B1
    LoadSS(c, 0, R32(c.edi + 0x1D4u));  // 0030838B movss xmm0, dword ptr [edi+0x1D4]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 00308396 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_003083B1;  // 0030839A jp 0x003083B1
    LoadSS(c, 0, R32(c.edi + 0x1D8u));  // 0030839C movss xmm0, dword ptr [edi+0x1D8]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 003083A7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_003084D4;  // 003083AB jnp 0x003084D4
loc_003083B1:
    LoadSS(c, 0, R32(c.edi + 0x1D0u));  // 003083B1 movss xmm0, dword ptr [edi+0x1D0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xC0u);  // 003083B9 subss xmm0, [esp+0xC0]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 003083C2 movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(c.edi + 0x1D4u));  // 003083C8 movss xmm0, dword ptr [edi+0x1D4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xC4u);  // 003083D0 subss xmm0, [esp+0xC4]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 003083D9 movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x1D8u));  // 003083DF movss xmm0, dword ptr [edi+0x1D8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xC8u);  // 003083E7 subss xmm0, [esp+0xC8]
    c.esi = c.esp + 0x78u;  // 003083F0 lea esi, [esp+0x78]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 003083F4 movss [esp+0x80], xmm0
    CallAt(c, 0x00297770, 0x00308402);  // 003083FD call 0x00297770
    c.edx = c.esp + 0x30u;  // 00308402 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00308406 push edx
    c.esi = c.esp + 0x94u;  // 00308407 lea esi, [esp+0x94]
    CallAt(c, 0x002A2C40, 0x00308413);  // 0030840E call 0x002A2C40
    c.eax = c.esp + 0xD4u;  // 00308413 lea eax, [esp+0xD4]
    Push(c, c.eax);  // 0030841A push eax
    c.esi = c.esp + 0x80u;  // 0030841B lea esi, [esp+0x80]
    CallAt(c, 0x002A2C40, 0x00308427);  // 00308422 call 0x002A2C40
    c.ecx = c.esp + 0x28u;  // 00308427 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0030842B push ecx
    c.esi = c.esp + 0xDCu;  // 0030842C lea esi, [esp+0xDC]
    c.edi = c.esp + 0x3Cu;  // 00308433 lea edi, [esp+0x3C]
    CallAt(c, 0x0029A060, 0x0030843C);  // 00308437 call 0x0029A060
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0030843C movss xmm0, dword ptr [esp+0x2C]
    LoadSS(c, 1, R32(0x83ED10u));  // 00308442 movss xmm1, dword ptr [0x0083ED10]
    LoadSS(c, 2, R32(0x83EB98u));  // 0030844A movss xmm2, dword ptr [0x0083EB98]
    c.esp = c.esp + 0xCu;  // 00308452 add esp, 0x0C
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00308458 jbe 0x00308462
        W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0030845A movss [esp+0x20], xmm1
        goto loc_0030846D;  // 00308460 jmp 0x0030846D
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_0030846D;  // 00308465 jbe 0x0030846D
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 00308467 movss [esp+0x20], xmm2
loc_0030846D:
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0030846D movss xmm0, dword ptr [esp+0x24]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00308476 jbe 0x00308480
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00308478 movss [esp+0x24], xmm1
        goto loc_0030848B;  // 0030847E jmp 0x0030848B
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_0030848B;  // 00308483 jbe 0x0030848B
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 00308485 movss [esp+0x24], xmm2
loc_0030848B:
    c.xmm[0] = X86Xmm{};  // 0030848B xorps xmm0, xmm0
    c.edx = c.esp + 0x30u;  // 0030848E lea edx, [esp+0x30]
    Push(c, c.edx);  // 00308492 push edx
    c.esi = c.esp + 0x24u;  // 00308493 lea esi, [esp+0x24]
    c.edi = c.edx;  // 00308497 mov edi, edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00308499 movss [esp+0x2C], xmm0
    CallAt(c, 0x0029A060, 0x003084A4);  // 0030849F call 0x0029A060
    c.esp = c.esp + 0x4u;  // 003084A4 add esp, 0x04
    c.esi = c.esp + 0x78u;  // 003084A7 lea esi, [esp+0x78]
    CallAt(c, 0x00013C60, 0x003084B0);  // 003084AB call 0x00013C60
    LoadSS(c, 2, R32(c.esp + 0x80u));  // 003084B0 movss xmm2, dword ptr [esp+0x80]
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 003084B9 movss xmm1, dword ptr [esp+0x7C]
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 003084BF movss xmm0, dword ptr [esp+0x78]
    c.xmm[3] = X86Xmm{};  // 003084C5 xorps xmm3, xmm3
    c.edi = R32(c.esp + 0x8Cu);  // 003084C8 mov edi, [esp+0x8C]
    goto loc_00308504;  // 003084CF jmp 0x00308504
loc_003084D1:
    c.xmm[3] = X86Xmm{};  // 003084D1 xorps xmm3, xmm3
loc_003084D4:
    LoadSS(c, 0, R32(c.esp + 0x90u));  // 003084D4 movss xmm0, dword ptr [esp+0x90]
    LoadSS(c, 1, R32(c.esp + 0x94u));  // 003084DD movss xmm1, dword ptr [esp+0x94]
    LoadSS(c, 2, R32(c.esp + 0x98u));  // 003084E6 movss xmm2, dword ptr [esp+0x98]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 003084EF movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 003084F5 movss [esp+0x7C], xmm1
    W32(c.esp + 0x80u, c.xmm[2].u[0]);  // 003084FB movss [esp+0x80], xmm2
loc_00308504:
    LoadSS(c, 4, R32(c.esp + 0xA0u));  // 00308504 movss xmm4, dword ptr [esp+0xA0]
    W32(c.esp + 0x54u, c.xmm[4].u[0]);  // 0030850D movss [esp+0x54], xmm4
    LoadSS(c, 4, R32(c.esp + 0xA4u));  // 00308513 movss xmm4, dword ptr [esp+0xA4]
    W32(c.esp + 0x58u, c.xmm[4].u[0]);  // 0030851C movss [esp+0x58], xmm4
    LoadSS(c, 4, R32(c.esp + 0xA8u));  // 00308522 movss xmm4, dword ptr [esp+0xA8]
    W32(c.esp + 0x5Cu, c.xmm[4].u[0]);  // 0030852B movss [esp+0x5C], xmm4
    LoadSS(c, 4, R32(c.esp + 0xB0u));  // 00308531 movss xmm4, dword ptr [esp+0xB0]
    W32(c.esp + 0x60u, c.xmm[4].u[0]);  // 0030853A movss [esp+0x60], xmm4
    LoadSS(c, 4, R32(c.esp + 0xB4u));  // 00308540 movss xmm4, dword ptr [esp+0xB4]
    W32(c.esp + 0x64u, c.xmm[4].u[0]);  // 00308549 movss [esp+0x64], xmm4
    LoadSS(c, 4, R32(c.esp + 0xB8u));  // 0030854F movss xmm4, dword ptr [esp+0xB8]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00308558 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0030855E movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 00308564 movss [esp+0x50], xmm2
    W32(c.esp + 0x68u, c.xmm[4].u[0]);  // 0030856A movss [esp+0x68], xmm4
    c.eax = R32(c.edi + 0x1ACu);  // 00308570 mov eax, [edi+0x1AC]
    if (c.eax != 0) {  // 00308578 jz 0x003085D3
        c.xmm[4] = c.xmm[3];  // 0030857A movaps xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.edi + 0x1A8u);  // 0030857D subss xmm4, [edi+0x1A8]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00308585 mulss xmm4, xmm0
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.esp + 0xC0u));  // 00308589 addss xmm4, [esp+0xC0]
        c.xmm[0] = c.xmm[3];  // 00308592 movaps xmm0, xmm3
        W32(c.esp + 0x6Cu, c.xmm[4].u[0]);  // 00308595 movss [esp+0x6C], xmm4
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x1A8u);  // 0030859B subss xmm0, [edi+0x1A8]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 003085A3 mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xC4u));  // 003085A7 addss xmm0, [esp+0xC4]
        W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 003085B0 movss [esp+0x70], xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.edi + 0x1A8u);  // 003085B6 subss xmm3, [edi+0x1A8]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 003085BE mulss xmm3, xmm2
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.esp + 0xC8u));  // 003085C2 addss xmm3, [esp+0xC8]
        W32(c.esp + 0x74u, c.xmm[3].u[0]);  // 003085CB movss [esp+0x74], xmm3
        goto loc_00308600;  // 003085D1 jmp 0x00308600
    }
    LoadSS(c, 0, R32(c.esp + 0xC0u));  // 003085D3 movss xmm0, dword ptr [esp+0xC0]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 003085DC movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.esp + 0xC4u));  // 003085E2 movss xmm0, dword ptr [esp+0xC4]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 003085EB movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.esp + 0xC8u));  // 003085F1 movss xmm0, dword ptr [esp+0xC8]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 003085FA movss [esp+0x74], xmm0
loc_00308600:
    c.eax = R32(c.esp + 0x84u);  // 00308600 mov eax, [esp+0x84]
    c.ecx = R32(c.eax + 0x94u);  // 00308607 mov ecx, [eax+0x94]
    if (c.ecx == 0) {  // 0030860F jnz 0x0030862F
        c.eax = R32(c.eax + 0x5B8u);  // 00308611 mov eax, [eax+0x5B8]
        Push(c, 0x0u);  // 00308617 push 0x00
        Push(c, c.ebx);  // 00308619 push ebx
        Push(c, c.eax);  // 0030861A push eax
        Push(c, 0x3F800000u);  // 0030861B push 0x3F800000
        Push(c, c.ebx);  // 00308620 push ebx
        c.eax = c.esp + 0x5Cu;  // 00308621 lea eax, [esp+0x5C]
        CallAt(c, 0x002704C0, 0x0030862A);  // 00308625 call 0x002704C0
        c.esp = c.esp + 0x14u;  // 0030862A add esp, 0x14
        goto loc_00308660;  // 0030862D jmp 0x00308660
    }
    ua = uint32_t(R8(c.ebx + 0x297u)); ub = 0x2u;
    c.esi = c.esp + 0x48u;  // 00308636 lea esi, [esp+0x48]
    c.eax = c.ebx;  // 0030863A mov eax, ebx
    if (ua != ub) {  // 0030863C jz 0x00308651
        Push(c, 0x1u);  // 0030863E push 0x01
        Push(c, 0x41200000u);  // 00308640 push 0x41200000
        Push(c, 0x0u);  // 00308645 push 0x00
        CallAt(c, 0x00269A30, 0x0030864C);  // 00308647 call 0x00269A30
        c.esp = c.esp + 0xCu;  // 0030864C add esp, 0x0C
        goto loc_00308660;  // 0030864F jmp 0x00308660
    }
    Push(c, 0x41200000u);  // 00308651 push 0x41200000
    Push(c, 0x0u);  // 00308656 push 0x00
    CallAt(c, 0x002697C0, 0x0030865D);  // 00308658 call 0x002697C0
    c.esp = c.esp + 0x8u;  // 0030865D add esp, 0x08
loc_00308660:
    c.ecx = R32(c.esp + 0x10u);  // 00308660 mov ecx, [esp+0x10]
    c.eax = R32(c.esp + 0x18u);  // 00308664 mov eax, [esp+0x18]
    c.ecx = c.ecx + 0x4u;  // 00308668 add ecx, 0x04
    c.eax = c.eax - 1u;  // 0030866B dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 0030866C mov [esp+0x10], ecx
    W32(c.esp + 0x18u, c.eax);  // 00308670 mov [esp+0x18], eax
    if (ua != 0) goto loc_00308300;  // 00308674 jnz 0x00308300
loc_0030867A:
    c.ecx = R32(c.esp + 0x1Cu);  // 0030867A mov ecx, [esp+0x1C]
    Push(c, 0x0u);  // 0030867E push 0x00
    Push(c, c.ecx);  // 00308680 push ecx
    c.eax = c.ebx;  // 00308681 mov eax, ebx
    CallAt(c, 0x002A80B0, 0x00308688);  // 00308683 call 0x002A80B0
    c.edx = R32(c.esp + 0x8Cu);  // 00308688 mov edx, [esp+0x8C]
    c.eax = R32(c.edx + 0x94u);  // 0030868F mov eax, [edx+0x94]
    c.esp = c.esp + 0x8u;  // 00308695 add esp, 0x08
    if (c.eax == 0x2u) {  // 0030869B jnz 0x003086EA
        c.xmm[0] = X86Xmm{};  // 0030869D xorps xmm0, xmm0
        Push(c, 0x0u);  // 003086A0 push 0x00
        Push(c, 0x0u);  // 003086A2 push 0x00
        c.xmm[1] = c.xmm[0];  // 003086A4 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xE8u);  // 003086A7 subss xmm1, [esp+0xE8]
        Push(c, 0x3F800000u);  // 003086B0 push 0x3F800000
        c.eax = c.esp + 0x3Cu;  // 003086B5 lea eax, [esp+0x3C]
        W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 003086B9 movss [esp+0x3C], xmm1
        c.xmm[1] = c.xmm[0];  // 003086BF movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xF0u);  // 003086C2 subss xmm1, [esp+0xF0]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xF4u);  // 003086CB subss xmm0, [esp+0xF4]
        Push(c, c.eax);  // 003086D4 push eax
        Push(c, c.ebx);  // 003086D5 push ebx
        W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 003086D6 movss [esp+0x48], xmm1
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 003086DC movss [esp+0x4C], xmm0
        CallAt(c, 0x0025A400, 0x003086E7);  // 003086E2 call 0x0025A400
        c.esp = c.esp + 0x14u;  // 003086E7 add esp, 0x14
    }
    c.ecx = R32(c.esp + 0x84u);  // 003086EA mov ecx, [esp+0x84]
    c.edx = R32(c.ecx + 0x5DCu);  // 003086F1 mov edx, [ecx+0x5DC]
    c.ecx = R32(c.edi + 0x188u);  // 003086F7 mov ecx, [edi+0x188]
    c.eax = 0u;  // 003086FD xor eax, eax
    SetLow8(c.eax, (c.ecx == 0) ? 1u : 0u);  // 00308701 setz al
    W32(c.edi + 0x180u, c.edx);  // 00308704 mov [edi+0x180], edx
    W32(c.edi + 0x188u, c.eax);  // 0030870A mov [edi+0x188], eax
loc_00308710:
    c.edi = Pop(c);  // 00308710 pop edi
    c.esi = Pop(c);  // 00308711 pop esi
    c.ebx = Pop(c);  // 00308712 pop ebx
    c.esp = c.ebp;  // 00308713 mov esp, ebp
    c.ebp = Pop(c);  // 00308715 pop ebp
    return Ret(c);  // 00308716 ret
}

// BroScr_StopStandIdle (001DABF0): a standing soldier's idle: turns to the enemy's direction, reload, the pistol or rifle idle anims by random, or a twitch (BroScr_StandIdleTwitch_1 to 3) when it is due
void BroScr_StopStandIdle(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 001DABF0 sub esp, 0x0C
    Push(c, c.ebx);  // 001DABF3 push ebx
    Push(c, c.esi);  // 001DABF4 push esi
    c.esi = R32(c.esp + 0x18u);  // 001DABF5 mov esi, [esp+0x18]
    Push(c, c.edi);  // 001DABF9 push edi
    Push(c, c.ecx);  // 001DABFA push ecx
    c.eax = c.esp;  // 001DABFB mov eax, esp
    W32(c.eax, c.esi);  // 001DABFD mov [eax], esi
    c.eax = c.esp + 0x14u;  // 001DABFF lea eax, [esp+0x14]
    W32(c.esp + 0x18u, c.esp);  // 001DAC03 mov [esp+0x18], esp
    Push(c, c.eax);  // 001DAC07 push eax
    CallAt(c, 0x001A0F70, 0x001DAC0D);  // 001DAC08 call 0x001A0F70
    c.esp = c.esp + 0x4u;  // 001DAC0D add esp, 0x04
    c.eax = c.esp;  // 001DAC10 mov eax, esp
    c.ecx = c.esp + 0x13u;  // 001DAC12 lea ecx, [esp+0x13]
    W32(c.esp + 0x18u, c.esp);  // 001DAC16 mov [esp+0x18], esp
    Push(c, c.ecx);  // 001DAC1A push ecx
    W32(c.eax, c.esi);  // 001DAC1B mov [eax], esi
    CallAt(c, 0x001A1510, 0x001DAC22);  // 001DAC1D call 0x001A1510
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001DAC22 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001DAC24 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001DAE2A;  // 001DAC29 jz 0x001DAE2A
    Push(c, c.ecx);  // 001DAC2F push ecx
    W32(c.esp + 0x18u, c.esp);  // 001DAC30 mov [esp+0x18], esp
    c.eax = c.esp;  // 001DAC34 mov eax, esp
    c.edx = c.esp + 0x18u;  // 001DAC36 lea edx, [esp+0x18]
    Push(c, c.edx);  // 001DAC3A push edx
    W32(c.eax, c.esi);  // 001DAC3B mov [eax], esi
    CallAt(c, 0x001A1CE0, 0x001DAC42);  // 001DAC3D call 0x001A1CE0
    c.eax = R32(c.eax);  // 001DAC42 mov eax, [eax]
    LoadSS(c, 0, R32(0x83EBC4u));  // 001DAC44 movss xmm0, dword ptr [0x0083EBC4]
    c.esp = c.esp + 0x8u;  // 001DAC4C add esp, 0x08
    W32(c.esp + 0x14u, c.eax);  // 001DAC4F mov [esp+0x14], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 001DAC58 jbe 0x001DAC61
        c.eax = 0x1u;  // 001DAC5A mov eax, 0x01
        goto loc_001DAC63;  // 001DAC5F jmp 0x001DAC63
    }
    c.eax = 0u;  // 001DAC61 xor eax, eax
loc_001DAC63:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DAC63 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DAC6E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DAE2A;  // 001DAC72 jnp 0x001DAE2A
    c.eax = 0x385D90u;  // 001DAC78 mov eax, 0x385D90
    Push(c, c.eax);  // 001DAC7D push eax
    c.ecx = 0x70B89A4u;  // 001DAC7E mov ecx, 0x70B89A4
    Push(c, c.ecx);  // 001DAC83 push ecx
    Push(c, c.ecx);  // 001DAC84 push ecx
    c.eax = c.esp;  // 001DAC85 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DAC87 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DAC8B mov [eax], esi
    CallAt(c, 0x001A00C0, 0x001DAC92);  // 001DAC8D call 0x001A00C0
    c.ecx = R32(0x922EA8u);  // 001DAC92 mov ecx, [0x00922EA8]
    LoadSS(c, 0, R32(0x7C6490u));  // 001DAC98 movss xmm0, dword ptr [0x007C6490]
    c.esp = c.esp + 0xCu;  // 001DACA0 add esp, 0x0C
    Push(c, c.ecx);  // 001DACA3 push ecx
    Push(c, c.ecx);  // 001DACA4 push ecx
    c.eax = c.esp;  // 001DACA5 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001DACA7 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 001DACAB push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001DACAC movss [eax], xmm0
    c.eax = c.esp;  // 001DACB0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DACB2 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DACB6 mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001DACBD);  // 001DACB8 call 0x001C99F0
    c.eax = R32(c.esp + 0x1Cu);  // 001DACBD mov eax, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 001DACC1 add esp, 0x0C
    if (c.eax != 0xE6A85D8Cu) goto loc_001DAD36;  // 001DACC9 jnz 0x001DAD36
    c.edx = R32(0x8CD7DCu);  // 001DACCB mov edx, [0x008CD7DC]
    c.eax = R32(0x8CF078u);  // 001DACD1 mov eax, [0x008CF078]
    Push(c, 0x1u);  // 001DACD6 push 0x01
    Push(c, 0x3F800000u);  // 001DACD8 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001DACDD push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001DACE2 push 0x3F800000
    Push(c, c.edx);  // 001DACE7 push edx
    Push(c, c.eax);  // 001DACE8 push eax
    Push(c, 0xDE61361Cu);  // 001DACE9 push 0xDE61361C
    Push(c, c.esi);  // 001DACEE push esi
    CallAt(c, R32(0x9225E4u), 0x001DACF5);  // 001DACEF call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 001DACF5 add esp, 0x1C
    c.ecx = c.esp;  // 001DACF8 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 001DACFA mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 001DACFE push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001DAD08);  // 001DAD03 call 0x0011D5E0
    Push(c, 0x0u);  // 001DAD08 push 0x00
    c.eax = 0xDE61361Cu;  // 001DAD0A mov eax, 0xDE61361C
    Push(c, c.eax);  // 001DAD0F push eax
    Push(c, c.ecx);  // 001DAD10 push ecx
    c.ecx = c.esp + 0x2Cu;  // 001DAD11 lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, c.esp);  // 001DAD15 mov [esp+0x24], esp
    c.eax = c.esp;  // 001DAD19 mov eax, esp
    Push(c, c.ecx);  // 001DAD1B push ecx
loc_001DAD1C:
    W32(c.eax, c.esi);  // 001DAD1C mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001DAD23);  // 001DAD1E call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001DAD23 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 001DAD26 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x001DAD2F);  // 001DAD2A call 0x0011D640
    c.edi = Pop(c);  // 001DAD2F pop edi
    c.esi = Pop(c);  // 001DAD30 pop esi
    c.ebx = Pop(c);  // 001DAD31 pop ebx
    c.esp = c.esp + 0xCu;  // 001DAD32 add esp, 0x0C
    return Ret(c);  // 001DAD35 ret
loc_001DAD36:
    Push(c, 0x64u);  // 001DAD36 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001DAD3E);  // 001DAD38 call [0x0092222C]
    c.ecx = 0u;  // 001DAD3E xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001DAD40 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x19u)) ? 1u : 0u);  // 001DAD46 setl cl
    if (c.ecx != 0) {  // 001DAD4B jz 0x001DAD7F
        c.edx = R32(0x8CD7DCu);  // 001DAD4D mov edx, [0x008CD7DC]
        c.eax = R32(0x8CF39Cu);  // 001DAD53 mov eax, [0x008CF39C]
        Push(c, 0x1u);  // 001DAD58 push 0x01
        Push(c, 0x3F800000u);  // 001DAD5A push 0x3F800000
        Push(c, 0x3DCCCCCDu);  // 001DAD5F push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001DAD64 push 0x3F800000
        Push(c, c.edx);  // 001DAD69 push edx
        Push(c, c.eax);  // 001DAD6A push eax
        Push(c, 0xDE61361Cu);  // 001DAD6B push 0xDE61361C
        Push(c, c.esi);  // 001DAD70 push esi
        CallAt(c, R32(0x9225E4u), 0x001DAD77);  // 001DAD71 call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001DAD77 add esp, 0x20
        goto loc_001DAE00;  // 001DAD7A jmp 0x001DAE00
    }
    c.ecx = 0u;  // 001DAD7F xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x32u)) ? 1u : 0u);  // 001DAD84 setl cl
    if (c.ecx != 0) {  // 001DAD89 jz 0x001DAD93
        c.edx = R32(0x8CF3A8u);  // 001DAD8B mov edx, [0x008CF3A8]
        goto loc_001DADCF;  // 001DAD91 jmp 0x001DADCF
    }
    c.edx = 0u;  // 001DAD93 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x4Bu)) ? 1u : 0u);  // 001DAD98 setl dl
    c.eax = c.edx;  // 001DAD9B mov eax, edx
    if (c.eax != 0) {  // 001DAD9F jz 0x001DADC9
        c.eax = R32(0x8CD7DCu);  // 001DADA1 mov eax, [0x008CD7DC]
        c.ecx = R32(0x8CF3B4u);  // 001DADA6 mov ecx, [0x008CF3B4]
        Push(c, 0x3F800000u);  // 001DADAC push 0x3F800000
        Push(c, 0x3DCCCCCDu);  // 001DADB1 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001DADB6 push 0x3F800000
        Push(c, c.eax);  // 001DADBB push eax
        Push(c, c.ecx);  // 001DADBC push ecx
        c.edx = c.esp + 0x28u;  // 001DADBD lea edx, [esp+0x28]
        Push(c, c.edx);  // 001DADC1 push edx
        c.eax = c.esp + 0x34u;  // 001DADC2 lea eax, [esp+0x34]
        Push(c, c.eax);  // 001DADC6 push eax
        goto loc_001DADF0;  // 001DADC7 jmp 0x001DADF0
    }
    c.edx = R32(0x8CF3C0u);  // 001DADC9 mov edx, [0x008CF3C0]
loc_001DADCF:
    c.ecx = R32(0x8CD7DCu);  // 001DADCF mov ecx, [0x008CD7DC]
    Push(c, 0x3F800000u);  // 001DADD5 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001DADDA push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001DADDF push 0x3F800000
    Push(c, c.ecx);  // 001DADE4 push ecx
    Push(c, c.edx);  // 001DADE5 push edx
    c.eax = c.esp + 0x28u;  // 001DADE6 lea eax, [esp+0x28]
    c.ecx = c.esp + 0x30u;  // 001DADEA lea ecx, [esp+0x30]
    Push(c, c.eax);  // 001DADEE push eax
    Push(c, c.ecx);  // 001DADEF push ecx
loc_001DADF0:
    W32(c.esp + 0x30u, 0xDE61361Cu);  // 001DADF0 mov dword ptr [esp+0x30], 0xDE61361C
    CallAt(c, 0x0011A460, 0x001DADFD);  // 001DADF8 call 0x0011A460
    c.esp = c.esp + 0x1Cu;  // 001DADFD add esp, 0x1C
loc_001DAE00:
    Push(c, c.ecx);  // 001DAE00 push ecx
    c.ecx = c.esp;  // 001DAE01 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 001DAE03 mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 001DAE07 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001DAE11);  // 001DAE0C call 0x0011D5E0
    Push(c, 0x0u);  // 001DAE11 push 0x00
    c.eax = 0xDE61361Cu;  // 001DAE13 mov eax, 0xDE61361C
    Push(c, c.eax);  // 001DAE18 push eax
    Push(c, c.ecx);  // 001DAE19 push ecx
    c.edx = c.esp + 0x2Cu;  // 001DAE1A lea edx, [esp+0x2C]
    W32(c.esp + 0x24u, c.esp);  // 001DAE1E mov [esp+0x24], esp
    c.eax = c.esp;  // 001DAE22 mov eax, esp
    Push(c, c.edx);  // 001DAE24 push edx
    goto loc_001DAD1C;  // 001DAE25 jmp 0x001DAD1C
loc_001DAE2A:
    CallAt(c, R32(0x9223C4u), 0x001DAE30);  // 001DAE2A call [0x009223C4]
    Push(c, c.ecx);  // 001DAE30 push ecx
    c.ebx = c.eax;  // 001DAE31 mov ebx, eax
    c.eax = c.esp;  // 001DAE33 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DAE35 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DAE39 mov [eax], esi
    c.eax = c.esp + 0x20u;  // 001DAE3B lea eax, [esp+0x20]
    Push(c, c.eax);  // 001DAE3F push eax
    CallAt(c, 0x001A43A0, 0x001DAE45);  // 001DAE40 call 0x001A43A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DAE45 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001DAE47 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001DAE4C jz 0x001DAED6
        Push(c, c.esi);  // 001DAE52 push esi
        CallAt(c, 0x0011DB20, 0x001DAE58);  // 001DAE53 call 0x0011DB20
        c.edi = c.eax;  // 001DAE58 mov edi, eax
        c.esp = c.esp + 0x4u;  // 001DAE5A add esp, 0x04
        if (c.edi == 0) {  // 001DAE5F jnz 0x001DAE66
            c.edi = 0x922E94u;  // 001DAE61 mov edi, 0x922E94
        }
        Push(c, 0x9A7145F5u);  // 001DAE66 push 0x9A7145F5
        c.ecx = c.edi;  // 001DAE6B mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001DAE72);  // 001DAE6D call 0x0011DB70
        if (c.eax == 0) {  // 001DAE74 jnz 0x001DAE83
            Push(c, c.eax);  // 001DAE76 push eax
            Push(c, 0x9A7145F5u);  // 001DAE77 push 0x9A7145F5
            c.ecx = c.edi;  // 001DAE7C mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001DAE83);  // 001DAE7E call 0x0011EA10
        }
        c.ecx = R32(0x8CD7DCu);  // 001DAE83 mov ecx, [0x008CD7DC]
        c.eax = R32(c.eax);  // 001DAE89 mov eax, [eax]
        Push(c, 0x1u);  // 001DAE8B push 0x01
        Push(c, 0x3F800000u);  // 001DAE8D push 0x3F800000
        Push(c, 0x3DCCCCCDu);  // 001DAE92 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001DAE97 push 0x3F800000
        Push(c, c.ecx);  // 001DAE9C push ecx
        Push(c, c.eax);  // 001DAE9D push eax
        Push(c, 0xDE61361Cu);  // 001DAE9E push 0xDE61361C
        Push(c, c.esi);  // 001DAEA3 push esi
        CallAt(c, R32(0x9225E4u), 0x001DAEAA);  // 001DAEA4 call [0x009225E4]
        c.esp = c.esp + 0x1Cu;  // 001DAEAA add esp, 0x1C
        c.ecx = c.esp;  // 001DAEAD mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 001DAEAF mov [esp+0x20], esp
        Push(c, 0x922E90u);  // 001DAEB3 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001DAEBD);  // 001DAEB8 call 0x0011D5E0
        Push(c, 0x0u);  // 001DAEBD push 0x00
        c.eax = 0xDE61361Cu;  // 001DAEBF mov eax, 0xDE61361C
        Push(c, c.eax);  // 001DAEC4 push eax
        Push(c, c.ecx);  // 001DAEC5 push ecx
        c.edx = c.esp + 0x2Cu;  // 001DAEC6 lea edx, [esp+0x2C]
        W32(c.esp + 0x24u, c.esp);  // 001DAECA mov [esp+0x24], esp
        c.eax = c.esp;  // 001DAECE mov eax, esp
        Push(c, c.edx);  // 001DAED0 push edx
        goto loc_001DAD1C;  // 001DAED1 jmp 0x001DAD1C
    }
    if (R32(c.esp + 0x10u) == 0xE6A85D8Cu) {  // 001DAEDE jnz 0x001DAF36
        c.eax = R32(0x8CD7DCu);  // 001DAEE0 mov eax, [0x008CD7DC]
        c.ecx = R32(0x8CF078u);  // 001DAEE5 mov ecx, [0x008CF078]
        Push(c, 0x1u);  // 001DAEEB push 0x01
        Push(c, 0x3F800000u);  // 001DAEED push 0x3F800000
        Push(c, 0x3DCCCCCDu);  // 001DAEF2 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001DAEF7 push 0x3F800000
        Push(c, c.eax);  // 001DAEFC push eax
        Push(c, c.ecx);  // 001DAEFD push ecx
        Push(c, 0xDE61361Cu);  // 001DAEFE push 0xDE61361C
        Push(c, c.esi);  // 001DAF03 push esi
        CallAt(c, R32(0x9225E4u), 0x001DAF0A);  // 001DAF04 call [0x009225E4]
        c.esp = c.esp + 0x1Cu;  // 001DAF0A add esp, 0x1C
        c.ecx = c.esp;  // 001DAF0D mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 001DAF0F mov [esp+0x20], esp
        Push(c, 0x922E90u);  // 001DAF13 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001DAF1D);  // 001DAF18 call 0x0011D5E0
        Push(c, 0x0u);  // 001DAF1D push 0x00
        c.eax = 0xDE61361Cu;  // 001DAF1F mov eax, 0xDE61361C
        Push(c, c.eax);  // 001DAF24 push eax
        Push(c, c.ecx);  // 001DAF25 push ecx
        c.edx = c.esp + 0x2Cu;  // 001DAF26 lea edx, [esp+0x2C]
        W32(c.esp + 0x24u, c.esp);  // 001DAF2A mov [esp+0x24], esp
        c.eax = c.esp;  // 001DAF2E mov eax, esp
        Push(c, c.edx);  // 001DAF30 push edx
        goto loc_001DAD1C;  // 001DAF31 jmp 0x001DAD1C
    }
    Push(c, c.ecx);  // 001DAF36 push ecx
    c.eax = c.esp;  // 001DAF37 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DAF39 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DAF3D mov [eax], esi
    CallAt(c, 0x00197F50, 0x001DAF44);  // 001DAF3F call 0x00197F50
    c.esp = c.esp + 0x4u;  // 001DAF44 add esp, 0x04
    c.edi = c.eax;  // 001DAF47 mov edi, eax
    CallAt(c, R32(0x9223C4u), 0x001DAF4F);  // 001DAF49 call [0x009223C4]
    if (int32_t(c.eax) < int32_t(R32(c.edi))) goto loc_001DB075;  // 001DAF51 jl 0x001DB075
    Push(c, c.ecx);  // 001DAF57 push ecx
    c.eax = c.esp;  // 001DAF58 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DAF5A mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DAF5E mov [eax], esi
    CallAt(c, 0x0018E820, 0x001DAF65);  // 001DAF60 call 0x0018E820
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001DAF65 cvtsi2ss xmm0, [eax]
    c.esp = c.esp + 0x4u;  // 001DAF69 add esp, 0x04
    if (c.xmm[0].f[0] > F(0x83EB24u)) {  // 001DAF73 jbe 0x001DAF7C
        c.eax = 0x1u;  // 001DAF75 mov eax, 0x01
        goto loc_001DAF7E;  // 001DAF7A jmp 0x001DAF7E
    }
    c.eax = 0u;  // 001DAF7C xor eax, eax
loc_001DAF7E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DAF7E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DAF89 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DB075;  // 001DAF8D jp 0x001DB075
    Push(c, c.esi);  // 001DAF93 push esi
    CallAt(c, R32(0x922DC0u), 0x001DAF9A);  // 001DAF94 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001DAF9A add esp, 0x04
    if (c.eax != 0x70B89A4u) goto loc_001DB036;  // 001DAFA2 jnz 0x001DB036
    Push(c, c.ecx);  // 001DAFA8 push ecx
    c.eax = c.esp;  // 001DAFA9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DAFAB mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DAFAF mov [eax], esi
    CallAt(c, 0x00190DD0, 0x001DAFB6);  // 001DAFB1 call 0x00190DD0
    c.ecx = R32(c.eax);  // 001DAFB6 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001DAFB8 add esp, 0x04
    if (c.ecx != 0x385D90u) goto loc_001DB036;  // 001DAFC1 jnz 0x001DB036
    Push(c, c.ecx);  // 001DAFC3 push ecx
    c.eax = c.esp;  // 001DAFC4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DAFC6 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DAFCA mov [eax], esi
    CallAt(c, 0x00190070, 0x001DAFD1);  // 001DAFCC call 0x00190070
    c.ecx = R32(c.eax);  // 001DAFD1 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001DAFD3 add esp, 0x04
    if (c.ecx == 0xC4A729A7u) goto loc_001DB036;  // 001DAFDC jz 0x001DB036
    Push(c, c.ecx);  // 001DAFDE push ecx
    c.eax = c.esp;  // 001DAFDF mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DAFE1 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DAFE5 mov [eax], esi
    CallAt(c, 0x00191D10, 0x001DAFEC);  // 001DAFE7 call 0x00191D10
    c.ecx = R32(c.eax);  // 001DAFEC mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001DAFEE add esp, 0x04
    if (c.ecx != 0x61u) {  // 001DAFF4 jz 0x001DB00E
        Push(c, c.ecx);  // 001DAFF6 push ecx
        c.eax = c.esp;  // 001DAFF7 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 001DAFF9 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 001DAFFD mov [eax], esi
        CallAt(c, 0x00191D10, 0x001DB004);  // 001DAFFF call 0x00191D10
        c.ecx = R32(c.eax);  // 001DB004 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001DB006 add esp, 0x04
        if (c.ecx != 0x62u) goto loc_001DB036;  // 001DB00C jnz 0x001DB036
    }
    Push(c, c.ecx);  // 001DB00E push ecx
    c.eax = c.esp;  // 001DB00F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DB011 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DB015 mov [eax], esi
    CallAt(c, 0x00191D10, 0x001DB01C);  // 001DB017 call 0x00191D10
    c.eax = R32(c.eax);  // 001DB01C mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 001DB01E add esp, 0x04
    if (c.eax != 0x61u) goto loc_001DB046;  // 001DB024 jnz 0x001DB046
loc_001DB026:
    Push(c, c.ecx);  // 001DB026 push ecx
    c.eax = c.esp;  // 001DB027 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DB029 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DB02D mov [eax], esi
    CallAt(c, 0x001CEFA0, 0x001DB034);  // 001DB02F call 0x001CEFA0
    goto loc_001DB054;  // 001DB034 jmp 0x001DB054
loc_001DB036:
    Push(c, 0x64u);  // 001DB036 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001DB03E);  // 001DB038 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001DB03E add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x32u)) goto loc_001DB026;  // 001DB044 jl 0x001DB026
loc_001DB046:
    Push(c, c.ecx);  // 001DB046 push ecx
    c.eax = c.esp;  // 001DB047 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DB049 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DB04D mov [eax], esi
    CallAt(c, 0x001CF120, 0x001DB054);  // 001DB04F call 0x001CF120
loc_001DB054:
    c.esp = c.esp + 0x4u;  // 001DB054 add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x001DB05D);  // 001DB057 call [0x009223C4]
    if (c.ebx != c.eax) goto loc_001DB086;  // 001DB05F jnz 0x001DB086
    Push(c, 0x3E4CCCCDu);  // 001DB061 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001DB06B);  // 001DB066 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001DB06B add esp, 0x04
    c.edi = Pop(c);  // 001DB06E pop edi
    c.esi = Pop(c);  // 001DB06F pop esi
    c.ebx = Pop(c);  // 001DB070 pop ebx
    c.esp = c.esp + 0xCu;  // 001DB071 add esp, 0x0C
    return Ret(c);  // 001DB074 ret
loc_001DB075:
    Push(c, c.ecx);  // 001DB075 push ecx
    c.eax = c.esp;  // 001DB076 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DB078 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DB07C mov [eax], esi
    CallAt(c, 0x001CEE30, 0x001DB083);  // 001DB07E call 0x001CEE30
    c.esp = c.esp + 0x4u;  // 001DB083 add esp, 0x04
loc_001DB086:
    c.edi = Pop(c);  // 001DB086 pop edi
    c.esi = Pop(c);  // 001DB087 pop esi
    c.ebx = Pop(c);  // 001DB088 pop ebx
    c.esp = c.esp + 0xCu;  // 001DB089 add esp, 0x0C
    return Ret(c);  // 001DB08C ret
}

// BroScr_BattleChatter (001C70A0): (self, what is said) a soldier's battle chatter: a line name from his country, number and the event, its priority by a switch on the event's hash, said through a BroScr_AnimFaceWait thread
void BroScr_BattleChatter(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001C70A0 push 0xFFFFFFFF
    Push(c, 0x37166Eu);  // 001C70A2 push 0x37166E
    c.eax = R32(c.fs_base);  // 001C70A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001C70AD push eax
    W32(c.fs_base, c.esp);  // 001C70AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 001C70B5 sub esp, 0x2C
    Push(c, c.ebx);  // 001C70B8 push ebx
    Push(c, c.ebp);  // 001C70B9 push ebp
    Push(c, c.esi);  // 001C70BA push esi
    c.ebp = 0u;  // 001C70BB xor ebp, ebp
    Push(c, c.edi);  // 001C70BD push edi
    W32(c.esp + 0x18u, c.ebp);  // 001C70BE mov [esp+0x18], ebp
    c.edi = R32(c.esp + 0x4Cu);  // 001C70C2 mov edi, [esp+0x4C]
    Push(c, c.edi);  // 001C70C6 push edi
    W32(c.esp + 0x48u, c.ebp);  // 001C70C7 mov [esp+0x48], ebp
    W32(c.esp + 0x24u, c.ebp);  // 001C70CB mov [esp+0x24], ebp
    CallAt(c, R32(0x922210u), 0x001C70D5);  // 001C70CF call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001C70D5 add esp, 0x04
    if (c.eax == 0) {  // 001C70DA jnz 0x001C70F6
        c.eax = c.esp + 0x50u;  // 001C70DC lea eax, [esp+0x50]
        Push(c, 0x831F60u);  // 001C70E0 push 0x831F60
        Push(c, c.eax);  // 001C70E5 push eax
        CallAt(c, 0x0011D7C0, 0x001C70EB);  // 001C70E6 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001C70EB add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_001C75D8;  // 001C70F0 jz 0x001C75D8
    }
    Push(c, c.ecx);  // 001C70F6 push ecx
    c.eax = c.esp;  // 001C70F7 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001C70F9 lea ecx, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 001C70FD mov [esp+0x2C], esp
    Push(c, c.ecx);  // 001C7101 push ecx
    W32(c.eax, c.edi);  // 001C7102 mov [eax], edi
    CallAt(c, 0x00197930, 0x001C7109);  // 001C7104 call 0x00197930
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001C7109 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001C710B add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001C7110 jz 0x001C7150
        Push(c, c.edi);  // 001C7112 push edi
        CallAt(c, 0x0011DB20, 0x001C7118);  // 001C7113 call 0x0011DB20
        c.esi = c.eax;  // 001C7118 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001C711A add esp, 0x04
        if (c.esi == c.ebp) {  // 001C711F jnz 0x001C7126
            c.esi = 0x922E94u;  // 001C7121 mov esi, 0x922E94
        }
        Push(c, 0xEC5D0F65u);  // 001C7126 push 0xEC5D0F65
        c.ecx = c.esi;  // 001C712B mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001C7132);  // 001C712D call 0x0011DB70
        if (c.eax == c.ebp) {  // 001C7134 jnz 0x001C7148
            c.eax = R32(0x922EC0u);  // 001C7136 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001C713B push eax
            Push(c, 0xEC5D0F65u);  // 001C713C push 0xEC5D0F65
            c.ecx = c.esi;  // 001C7141 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001C7148);  // 001C7143 call 0x0011EA10
        }
        if (R32(c.eax) == c.ebp) goto loc_001C75D8;  // 001C714A jz 0x001C75D8
    }
    c.edx = c.esp + 0x24u;  // 001C7150 lea edx, [esp+0x24]
    Push(c, c.edx);  // 001C7154 push edx
    c.ecx = c.esp + 0x50u;  // 001C7155 lea ecx, [esp+0x50]
    CallAt(c, 0x00181450, 0x001C715E);  // 001C7159 call 0x00181450
    c.ebx = 0x1u;  // 001C715E mov ebx, 0x01
    Push(c, 0x833508u);  // 001C7163 push 0x833508
    Push(c, c.eax);  // 001C7168 push eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 001C7169 mov byte ptr [esp+0x4C], bl
    W32(c.esp + 0x20u, c.ebx);  // 001C716D mov [esp+0x20], ebx
    CallAt(c, 0x0011D7C0, 0x001C7176);  // 001C7171 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001C7176 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001C717B jz 0x001C7193
        c.eax = c.esp + 0x50u;  // 001C717D lea eax, [esp+0x50]
        Push(c, 0x8267A4u);  // 001C7181 push 0x8267A4
        Push(c, c.eax);  // 001C7186 push eax
        CallAt(c, 0x0011D7C0, 0x001C718C);  // 001C7187 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001C718C add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_001C7195;  // 001C7191 jnz 0x001C7195
    }
    SetLow8(c.ebx, 0u);  // 001C7193 xor bl, bl
loc_001C7195:
    c.ecx = c.esp + 0x24u;  // 001C7195 lea ecx, [esp+0x24]
    W32(c.esp + 0x44u, c.ebp);  // 001C7199 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x001C71A2);  // 001C719D call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_001C75D8;  // 001C71A4 jnz 0x001C75D8
    c.ecx = c.esp + 0x14u;  // 001C71AA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 001C71AE push ecx
    c.ecx = c.esp + 0x50u;  // 001C71AF lea ecx, [esp+0x50]
    CallAt(c, 0x00181450, 0x001C71B8);  // 001C71B3 call 0x00181450
    c.edx = c.esp + 0x14u;  // 001C71B8 lea edx, [esp+0x14]
    Push(c, 0x8236B8u);  // 001C71BC push 0x8236B8
    Push(c, c.edx);  // 001C71C1 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 001C71C2 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D7C0, 0x001C71CC);  // 001C71C7 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001C71CC add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001C71D1 jz 0x001C71E0
        c.eax = R32(0x922EFCu);  // 001C71D3 mov eax, [0x00922EFC]
        c.esi = R32(c.eax + 0xECu);  // 001C71D8 mov esi, [eax+0xEC]
        goto loc_001C7246;  // 001C71DE jmp 0x001C7246
    }
    c.ecx = c.esp + 0x14u;  // 001C71E0 lea ecx, [esp+0x14]
    Push(c, 0x833510u);  // 001C71E4 push 0x833510
    Push(c, c.ecx);  // 001C71E9 push ecx
    CallAt(c, 0x0011D7C0, 0x001C71EF);  // 001C71EA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001C71EF add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001C71F4 jz 0x001C7201
        c.edx = R32(0x922EFCu);  // 001C71F6 mov edx, [0x00922EFC]
        c.esi = R32(c.edx + 0x5Cu);  // 001C71FC mov esi, [edx+0x5C]
        goto loc_001C7246;  // 001C71FF jmp 0x001C7246
    }
    c.eax = c.esp + 0x14u;  // 001C7201 lea eax, [esp+0x14]
    Push(c, 0x833500u);  // 001C7205 push 0x833500
    Push(c, c.eax);  // 001C720A push eax
    CallAt(c, 0x0011D7C0, 0x001C7210);  // 001C720B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001C7210 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001C7215 jz 0x001C7225
        c.ecx = R32(0x922EFCu);  // 001C7217 mov ecx, [0x00922EFC]
        c.esi = R32(c.ecx + 0xC4u);  // 001C721D mov esi, [ecx+0xC4]
        goto loc_001C7246;  // 001C7223 jmp 0x001C7246
    }
    c.edx = c.esp + 0x14u;  // 001C7225 lea edx, [esp+0x14]
    Push(c, 0x833508u);  // 001C7229 push 0x833508
    Push(c, c.edx);  // 001C722E push edx
    CallAt(c, 0x0011D7C0, 0x001C7234);  // 001C722F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001C7234 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001C726E;  // 001C7239 jz 0x001C726E
    c.eax = R32(0x922EFCu);  // 001C723B mov eax, [0x00922EFC]
    c.esi = R32(c.eax + 0x12Cu);  // 001C7240 mov esi, [eax+0x12C]
loc_001C7246:
    Push(c, c.edi);  // 001C7246 push edi
    CallAt(c, R32(0x922640u), 0x001C724D);  // 001C7247 call [0x00922640]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001C724D cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x1C724E, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1C724E, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1C724E, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001C724E idiv esi
    c.esp = c.esp + 0x4u;  // 001C7250 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 001C7253 lea ecx, [esp+0x14]
    Push(c, 0x82B1B8u);  // 001C7257 push 0x82B1B8
    c.esi = c.edx;  // 001C725C mov esi, edx
    c.esi = c.esi + 1u;  // 001C725E inc esi
    CallAt(c, 0x0011EBC0, 0x001C7264);  // 001C725F call 0x0011EBC0
    c.ecx = c.esp + 0x14u;  // 001C7264 lea ecx, [esp+0x14]
    Push(c, c.esi);  // 001C7268 push esi
    CallAt(c, 0x0011EC30, 0x001C726E);  // 001C7269 call 0x0011EC30
loc_001C726E:
    c.ecx = c.esp + 0x50u;  // 001C726E lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 001C7272 push ecx
    c.edx = c.esp + 0x30u;  // 001C7273 lea edx, [esp+0x30]
    Push(c, c.edx);  // 001C7277 push edx
    CallAt(c, 0x0011D8B0, 0x001C727D);  // 001C7278 call 0x0011D8B0
    c.eax = R32(c.eax);  // 001C727D mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 001C727F add esp, 0x08
    if (c.eax > 0x84C3473Au) goto loc_001C743B;  // 001C7287 jnbe 0x001C743B
    if (c.eax == 0x84C3473Au) goto loc_001C737F;  // 001C728D jz 0x001C737F
    if (c.eax > 0x25C9495Cu) goto loc_001C7366;  // 001C7298 jnbe 0x001C7366
    if (c.eax == 0x25C9495Cu) goto loc_001C7359;  // 001C729E jz 0x001C7359
    if (c.eax <= 0x6730AE8u) {  // 001C72A9 jnbe 0x001C734E
        if (c.eax != 0x6730AE8u) {  // 001C72AF jz 0x001C730E
            if (c.eax != 0x39894Eu) {  // 001C72B6 jz 0x001C72D0
                if (c.eax == 0xCACED4u) goto loc_001C747B;  // 001C72BD jz 0x001C747B
                LoadSS(c, 0, R32(0x7C6490u));  // 001C72C3 movss xmm0, dword ptr [0x007C6490]
                goto loc_001C752E;  // 001C72CB jmp 0x001C752E
            }
            c.eax = R32(0x922EFCu);  // 001C72D0 mov eax, [0x00922EFC]
            Push(c, c.ecx);  // 001C72D5 push ecx
            c.eax = c.eax + 0x64u;  // 001C72D6 add eax, 0x64
            c.ecx = c.esp;  // 001C72D9 mov ecx, esp
            W32(c.esp + 0x24u, c.esp);  // 001C72DB mov [esp+0x24], esp
            Push(c, c.eax);  // 001C72DF push eax
            CallAt(c, 0x0011D5E0, 0x001C72E5);  // 001C72E0 call 0x0011D5E0
            Push(c, c.ecx);  // 001C72E5 push ecx
            c.eax = c.esp;  // 001C72E6 mov eax, esp
            c.ecx = c.esp + 0x38u;  // 001C72E8 lea ecx, [esp+0x38]
            W32(c.esp + 0x28u, c.esp);  // 001C72EC mov [esp+0x28], esp
            Push(c, c.ecx);  // 001C72F0 push ecx
            W32(c.eax, c.edi);  // 001C72F1 mov [eax], edi
            CallAt(c, 0x00183710, 0x001C72F8);  // 001C72F3 call 0x00183710
            c.edx = R32(c.eax);  // 001C72F8 mov edx, [eax]
            LoadSS(c, 0, R32(0x83EC18u));  // 001C72FA movss xmm0, dword ptr [0x0083EC18]
            c.esp = c.esp + 0xCu;  // 001C7302 add esp, 0x0C
            W32(c.esp + 0x20u, c.edx);  // 001C7305 mov [esp+0x20], edx
            goto loc_001C752E;  // 001C7309 jmp 0x001C752E
        }
        c.eax = R32(0x922EFCu);  // 001C730E mov eax, [0x00922EFC]
        Push(c, c.ecx);  // 001C7313 push ecx
        c.eax = c.eax + 0xA4u;  // 001C7314 add eax, 0xA4
        c.ecx = c.esp;  // 001C7319 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 001C731B mov [esp+0x24], esp
        Push(c, c.eax);  // 001C731F push eax
        CallAt(c, 0x0011D5E0, 0x001C7325);  // 001C7320 call 0x0011D5E0
        Push(c, c.ecx);  // 001C7325 push ecx
        c.eax = c.esp;  // 001C7326 mov eax, esp
        c.ecx = c.esp + 0x3Cu;  // 001C7328 lea ecx, [esp+0x3C]
        W32(c.esp + 0x28u, c.esp);  // 001C732C mov [esp+0x28], esp
        Push(c, c.ecx);  // 001C7330 push ecx
        W32(c.eax, c.edi);  // 001C7331 mov [eax], edi
        CallAt(c, 0x00183710, 0x001C7338);  // 001C7333 call 0x00183710
        c.edx = R32(c.eax);  // 001C7338 mov edx, [eax]
        LoadSS(c, 0, R32(0x83EB20u));  // 001C733A movss xmm0, dword ptr [0x0083EB20]
        c.esp = c.esp + 0xCu;  // 001C7342 add esp, 0x0C
        W32(c.esp + 0x20u, c.edx);  // 001C7345 mov [esp+0x20], edx
        goto loc_001C752E;  // 001C7349 jmp 0x001C752E
    }
    if (c.eax != 0x195345DDu) goto loc_001C749D;  // 001C7353 jnz 0x001C749D
loc_001C7359:
    LoadSS(c, 0, R32(0x83ECA0u));  // 001C7359 movss xmm0, dword ptr [0x0083ECA0]
    goto loc_001C752E;  // 001C7361 jmp 0x001C752E
loc_001C7366:
    if (c.eax == 0x27711210u) goto loc_001C73BE;  // 001C736B jz 0x001C73BE
    if (c.eax == 0x5119BE67u) goto loc_001C7359;  // 001C7372 jz 0x001C7359
    if (c.eax != 0x81098BB4u) goto loc_001C749D;  // 001C7379 jnz 0x001C749D
loc_001C737F:
    c.edx = R32(0x922EFCu);  // 001C737F mov edx, [0x00922EFC]
    Push(c, c.ecx);  // 001C7385 push ecx
    c.edx = c.edx + 0x10u;  // 001C7386 add edx, 0x10
    c.ecx = c.esp;  // 001C7389 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001C738B mov [esp+0x24], esp
    Push(c, c.edx);  // 001C738F push edx
    CallAt(c, 0x0011D5E0, 0x001C7395);  // 001C7390 call 0x0011D5E0
    Push(c, c.ecx);  // 001C7395 push ecx
    c.eax = c.esp;  // 001C7396 mov eax, esp
    W32(c.eax, c.edi);  // 001C7398 mov [eax], edi
    c.eax = c.esp + 0x40u;  // 001C739A lea eax, [esp+0x40]
    W32(c.esp + 0x28u, c.esp);  // 001C739E mov [esp+0x28], esp
    Push(c, c.eax);  // 001C73A2 push eax
    CallAt(c, 0x00183710, 0x001C73A8);  // 001C73A3 call 0x00183710
    c.ecx = R32(c.eax);  // 001C73A8 mov ecx, [eax]
    LoadSS(c, 0, R32(0x83EB24u));  // 001C73AA movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0xCu;  // 001C73B2 add esp, 0x0C
    W32(c.esp + 0x20u, c.ecx);  // 001C73B5 mov [esp+0x20], ecx
    goto loc_001C752E;  // 001C73B9 jmp 0x001C752E
loc_001C73BE:
    c.eax = c.esp + 0x24u;  // 001C73BE lea eax, [esp+0x24]
    Push(c, c.eax);  // 001C73C2 push eax
    c.ecx = c.esp + 0x50u;  // 001C73C3 lea ecx, [esp+0x50]
    CallAt(c, 0x0011B2D0, 0x001C73CC);  // 001C73C7 call 0x0011B2D0
    Push(c, 0x83208Cu);  // 001C73CC push 0x83208C
    Push(c, c.eax);  // 001C73D1 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 001C73D2 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011D7C0, 0x001C73DC);  // 001C73D7 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001C73DC add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 001C73DF lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001C73E3 mov bl, al
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 001C73E5 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x001C73EF);  // 001C73EA call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001C73F1 jz 0x001C742E
        c.ecx = R32(0x922EF8u);  // 001C73F3 mov ecx, [0x00922EF8]
        c.eax = R32(c.ecx + 0x64u);  // 001C73F9 mov eax, [ecx+0x64]
        c.ecx = c.ecx + 0x64u;  // 001C73FC add ecx, 0x64
        if (c.eax == c.ebp) {  // 001C7401 jnz 0x001C740D
            Push(c, 0x8236B8u);  // 001C7403 push 0x8236B8
            CallAt(c, 0x0011DD20, 0x001C740D);  // 001C7408 call 0x0011DD20
        }
        Push(c, 0x41853Cu);  // 001C740D push 0x41853C
        c.ecx = c.esp + 0x18u;  // 001C7412 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EBC0, 0x001C741B);  // 001C7416 call 0x0011EBC0
        c.ecx = R32(0x922EF8u);  // 001C741B mov ecx, [0x00922EF8]
        c.ecx = c.ecx + 0x64u;  // 001C7421 add ecx, 0x64
        Push(c, c.ecx);  // 001C7424 push ecx
        c.ecx = c.esp + 0x18u;  // 001C7425 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EBF0, 0x001C742E);  // 001C7429 call 0x0011EBF0
    }
    LoadSS(c, 0, R32(0x83EBF8u));  // 001C742E movss xmm0, dword ptr [0x0083EBF8]
    goto loc_001C752E;  // 001C7436 jmp 0x001C752E
loc_001C743B:
    if (c.eax > 0xC6BF32EDu) goto loc_001C7488;  // 001C7440 jnbe 0x001C7488
    if (c.eax == 0xC6BF32EDu) goto loc_001C74E9;  // 001C7442 jz 0x001C74E9
    if (c.eax <= 0x9A87FDCCu) {  // 001C744D jnbe 0x001C7474
        if (c.eax == 0x9A87FDCCu) goto loc_001C7359;  // 001C744F jz 0x001C7359
        if (c.eax == 0x8A317ADDu) goto loc_001C7526;  // 001C745A jz 0x001C7526
        if (c.eax == 0x913E1AB2u) goto loc_001C747B;  // 001C7465 jz 0x001C747B
        LoadSS(c, 0, R32(0x7C6490u));  // 001C7467 movss xmm0, dword ptr [0x007C6490]
        goto loc_001C752E;  // 001C746F jmp 0x001C752E
    }
    if (c.eax != 0x9F49C106u) goto loc_001C749D;  // 001C7479 jnz 0x001C749D
loc_001C747B:
    LoadSS(c, 0, R32(0x83EBF8u));  // 001C747B movss xmm0, dword ptr [0x0083EBF8]
    goto loc_001C752E;  // 001C7483 jmp 0x001C752E
loc_001C7488:
    if (c.eax == 0xC8E5EE49u) goto loc_001C74E9;  // 001C748D jz 0x001C74E9
    if (c.eax == 0xCDE22A34u) goto loc_001C74AA;  // 001C7494 jz 0x001C74AA
    if (c.eax == 0xEE49C4F0u) goto loc_001C74E9;  // 001C749B jz 0x001C74E9
loc_001C749D:
    LoadSS(c, 0, R32(0x7C6490u));  // 001C749D movss xmm0, dword ptr [0x007C6490]
    goto loc_001C752E;  // 001C74A5 jmp 0x001C752E
loc_001C74AA:
    c.edx = c.esp + 0x18u;  // 001C74AA lea edx, [esp+0x18]
    Push(c, c.edx);  // 001C74AE push edx
    c.ecx = c.esp + 0x50u;  // 001C74AF lea ecx, [esp+0x50]
    CallAt(c, 0x0011B2D0, 0x001C74B8);  // 001C74B3 call 0x0011B2D0
    Push(c, 0x83208Cu);  // 001C74B8 push 0x83208C
    Push(c, c.eax);  // 001C74BD push eax
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 001C74BE mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011D7C0, 0x001C74C8);  // 001C74C3 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001C74C8 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 001C74CB lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001C74CF mov bl, al
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 001C74D1 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x001C74DB);  // 001C74D6 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_001C7526;  // 001C74DD jnz 0x001C7526
    LoadSS(c, 0, R32(0x7C6490u));  // 001C74DF movss xmm0, dword ptr [0x007C6490]
    goto loc_001C752E;  // 001C74E7 jmp 0x001C752E
loc_001C74E9:
    c.eax = c.esp + 0x28u;  // 001C74E9 lea eax, [esp+0x28]
    Push(c, c.eax);  // 001C74ED push eax
    c.ecx = c.esp + 0x50u;  // 001C74EE lea ecx, [esp+0x50]
    CallAt(c, 0x0011B2D0, 0x001C74F7);  // 001C74F2 call 0x0011B2D0
    Push(c, 0x83208Cu);  // 001C74F7 push 0x83208C
    Push(c, c.eax);  // 001C74FC push eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 001C74FD mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D7C0, 0x001C7507);  // 001C7502 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001C7507 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 001C750A lea ecx, [esp+0x28]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001C750E mov bl, al
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 001C7510 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x001C751A);  // 001C7515 call 0x0011D640
    ua = (c.ebx & 0xFF);
    LoadSS(c, 0, R32(0x7C6490u));  // 001C751C movss xmm0, dword ptr [0x007C6490]
    if (ua != 0) goto loc_001C752E;  // 001C7524 jnz 0x001C752E
loc_001C7526:
    LoadSS(c, 0, R32(0x83EC44u));  // 001C7526 movss xmm0, dword ptr [0x0083EC44]
loc_001C752E:
    Push(c, 0x826798u);  // 001C752E push 0x826798
    c.ecx = c.esp + 0x20u;  // 001C7533 lea ecx, [esp+0x20]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001C7537 movss [esp+0x1C], xmm0
    CallAt(c, 0x0011EB50, 0x001C7542);  // 001C753D call 0x0011EB50
    c.ecx = c.esp + 0x50u;  // 001C7542 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 001C7546 push ecx
    c.ecx = c.esp + 0x20u;  // 001C7547 lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 001C754B mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011EBF0, 0x001C7555);  // 001C7550 call 0x0011EBF0
    Push(c, 0x82B1B8u);  // 001C7555 push 0x82B1B8
    c.ecx = c.esp + 0x20u;  // 001C755A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EBC0, 0x001C7563);  // 001C755E call 0x0011EBC0
    c.edx = c.esp + 0x14u;  // 001C7563 lea edx, [esp+0x14]
    Push(c, c.edx);  // 001C7567 push edx
    c.ecx = c.esp + 0x20u;  // 001C7568 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EBF0, 0x001C7571);  // 001C756C call 0x0011EBF0
    c.eax = R32(0x922EB4u);  // 001C7571 mov eax, [0x00922EB4]
    c.ecx = c.esp + 0x13u;  // 001C7576 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 001C757A push ecx
    Push(c, 0x922EA4u);  // 001C757B push 0x922EA4
    Push(c, 0x922E90u);  // 001C7580 push 0x922E90
    W32(c.esp + 0x34u, c.eax);  // 001C7585 mov [esp+0x34], eax
    c.edx = c.esp + 0x34u;  // 001C7589 lea edx, [esp+0x34]
    Push(c, c.edx);  // 001C758D push edx
    c.eax = c.esp + 0x28u;  // 001C758E lea eax, [esp+0x28]
    Push(c, c.eax);  // 001C7592 push eax
    c.ecx = c.esp + 0x30u;  // 001C7593 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 001C7597 push ecx
    c.edx = c.esp + 0x38u;  // 001C7598 lea edx, [esp+0x38]
    Push(c, c.edx);  // 001C759C push edx
    Push(c, c.ecx);  // 001C759D push ecx
    c.eax = c.esp;  // 001C759E mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 001C75A0 mov [esp+0x58], esp
    Push(c, 0x1C1860u);  // 001C75A4 push 0x1C1860
    Push(c, c.ebp);  // 001C75A9 push ebp
    Push(c, c.ebp);  // 001C75AA push ebp
    Push(c, c.ebp);  // 001C75AB push ebp
    Push(c, c.ebp);  // 001C75AC push ebp
    W8(c.esp + 0x47u, uint8_t(0x0u));  // 001C75AD mov byte ptr [esp+0x47], 0x00
    W32(c.eax, c.edi);  // 001C75B2 mov [eax], edi
    CallAt(c, 0x001E5100, 0x001C75B9);  // 001C75B4 call 0x001E5100
    c.esp = c.esp + 0x34u;  // 001C75B9 add esp, 0x34
    c.ecx = c.esp + 0x1Cu;  // 001C75BC lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 001C75C0 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x001C75CA);  // 001C75C5 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 001C75CA lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 001C75CE mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x001C75D8);  // 001C75D3 call 0x0011D640
loc_001C75D8:
    c.ecx = c.esp + 0x50u;  // 001C75D8 lea ecx, [esp+0x50]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 001C75DC mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001C75E9);  // 001C75E4 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 001C75E9 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 001C75ED pop edi
    c.esi = Pop(c);  // 001C75EE pop esi
    c.ebp = Pop(c);  // 001C75EF pop ebp
    W32(c.fs_base, c.ecx);  // 001C75F0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001C75F7 pop ebx
    c.esp = c.esp + 0x38u;  // 001C75F8 add esp, 0x38
    return Ret(c);  // 001C75FB ret
}

// BroScr_SpawnedThink (001E25D0): a spawner's thread: for each soldier it spawns, the friendly fire and debug threads, others with the same key deleted (0xe22c955), drophealth passed on once, his spawn function called and the spawn finished (BroScr_SpawnerFinishSpawn)
void BroScr_SpawnedThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001E25D0 push 0xFFFFFFFF
    Push(c, 0x372086u);  // 001E25D2 push 0x372086
    c.eax = R32(c.fs_base);  // 001E25D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E25DD push eax
    W32(c.fs_base, c.esp);  // 001E25DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 001E25E5 sub esp, 0x2C
    Push(c, c.ebx);  // 001E25E8 push ebx
    Push(c, c.ebp);  // 001E25E9 push ebp
    c.ebp = R32(c.esp + 0x48u);  // 001E25EA mov ebp, [esp+0x48]
    Push(c, c.esi);  // 001E25EE push esi
    Push(c, c.edi);  // 001E25EF push edi
    Push(c, c.ecx);  // 001E25F0 push ecx
    c.eax = c.esp;  // 001E25F1 mov eax, esp
    W32(c.eax, c.ebp);  // 001E25F3 mov [eax], ebp
    c.eax = c.esp + 0x17u;  // 001E25F5 lea eax, [esp+0x17]
    W32(c.esp + 0x1Cu, c.esp);  // 001E25F9 mov [esp+0x1C], esp
    Push(c, c.eax);  // 001E25FD push eax
    CallAt(c, 0x00198570, 0x001E2603);  // 001E25FE call 0x00198570
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001E2603 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E2605 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001E2681;  // 001E260A jz 0x001E2681
    Push(c, c.ebp);  // 001E260C push ebp
    CallAt(c, 0x0011DB20, 0x001E2612);  // 001E260D call 0x0011DB20
    c.esi = c.eax;  // 001E2612 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E2614 add esp, 0x04
    if (c.esi == 0) {  // 001E2619 jnz 0x001E2620
        c.esi = 0x922E94u;  // 001E261B mov esi, 0x922E94
    }
    Push(c, 0xEC070BE6u);  // 001E2620 push 0xEC070BE6
    c.ecx = c.esi;  // 001E2625 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E262C);  // 001E2627 call 0x0011DB70
    c.edi = c.eax;  // 001E262C mov edi, eax
    if (c.edi == 0) {  // 001E2630 jnz 0x001E2646
        c.eax = R32(0x922EC0u);  // 001E2632 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001E2637 push eax
        Push(c, 0xEC070BE6u);  // 001E2638 push 0xEC070BE6
        c.ecx = c.esi;  // 001E263D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E2644);  // 001E263F call 0x0011EA10
        c.edi = c.eax;  // 001E2644 mov edi, eax
    }
    Push(c, 0x10u);  // 001E2646 push 0x10
    CallAt(c, R32(0x922928u), 0x001E264E);  // 001E2648 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E264E add esp, 0x04
    if (c.eax != 0) {  // 001E2653 jz 0x001E266C
        W32(c.eax, 0x7F4A1Cu);  // 001E2655 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x1A63A0u);  // 001E265B mov dword ptr [eax+0x04], 0x1A63A0
        W32(c.eax + 0x8u, c.ebp);  // 001E2662 mov [eax+0x08], ebp
        c.ecx = R32(c.edi);  // 001E2665 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 001E2667 mov [eax+0x0C], ecx
        goto loc_001E266E;  // 001E266A jmp 0x001E266E
    }
    c.eax = 0u;  // 001E266C xor eax, eax
loc_001E266E:
    Push(c, 0x0u);  // 001E266E push 0x00
    Push(c, c.eax);  // 001E2670 push eax
    Push(c, c.ebp);  // 001E2671 push ebp
    Push(c, 0x0u);  // 001E2672 push 0x00
    Push(c, 0x0u);  // 001E2674 push 0x00
    Push(c, 0x0u);  // 001E2676 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001E267E);  // 001E2678 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001E267E add esp, 0x18
loc_001E2681:
    Push(c, c.ecx);  // 001E2681 push ecx
    c.eax = c.esp;  // 001E2682 mov eax, esp
    c.edx = c.esp + 0x17u;  // 001E2684 lea edx, [esp+0x17]
    W32(c.esp + 0x1Cu, c.esp);  // 001E2688 mov [esp+0x1C], esp
    Push(c, c.edx);  // 001E268C push edx
    W32(c.eax, c.ebp);  // 001E268D mov [eax], ebp
    CallAt(c, 0x00194930, 0x001E2694);  // 001E268F call 0x00194930
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001E2694 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E2696 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001E269B jz 0x001E26E7
        Push(c, c.ebp);  // 001E269D push ebp
        CallAt(c, 0x0011DB20, 0x001E26A3);  // 001E269E call 0x0011DB20
        c.esi = c.eax;  // 001E26A3 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001E26A5 add esp, 0x04
        if (c.esi == 0) {  // 001E26AA jnz 0x001E26B1
            c.esi = 0x922E94u;  // 001E26AC mov esi, 0x922E94
        }
        Push(c, 0xE22C955u);  // 001E26B1 push 0xE22C955
        c.ecx = c.esi;  // 001E26B6 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001E26BD);  // 001E26B8 call 0x0011DB70
        if (c.eax == 0) {  // 001E26BF jnz 0x001E26D3
            c.eax = R32(0x922EC0u);  // 001E26C1 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001E26C6 push eax
            Push(c, 0xE22C955u);  // 001E26C7 push 0xE22C955
            c.ecx = c.esi;  // 001E26CC mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001E26D3);  // 001E26CE call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 001E26D3 mov eax, [eax]
        Push(c, c.eax);  // 001E26D5 push eax
        Push(c, c.ecx);  // 001E26D6 push ecx
        c.eax = c.esp;  // 001E26D7 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 001E26D9 mov [esp+0x20], esp
        W32(c.eax, c.ebp);  // 001E26DD mov [eax], ebp
        CallAt(c, 0x00199B50, 0x001E26E4);  // 001E26DF call 0x00199B50
        c.esp = c.esp + 0x8u;  // 001E26E4 add esp, 0x08
    }
    W32(c.esp + 0x14u, 0x0u);  // 001E26E7 mov dword ptr [esp+0x14], 0x00
loc_001E26F0:
    c.ecx = c.esp + 0x14u;  // 001E26F0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 001E26F4 push ecx
    c.eax = 0x262A34D8u;  // 001E26F5 mov eax, 0x262A34D8
    Push(c, c.eax);  // 001E26FA push eax
    Push(c, c.ecx);  // 001E26FB push ecx
    c.eax = c.esp;  // 001E26FC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001E26FE mov [esp+0x2C], esp
    W32(c.eax, c.ebp);  // 001E2702 mov [eax], ebp
    CallAt(c, 0x004B1590, 0x001E2709);  // 001E2704 call 0x004B1590
    c.ebx = R32(c.esp + 0x20u);  // 001E2709 mov ebx, [esp+0x20]
    Push(c, c.ebx);  // 001E270D push ebx
    CallAt(c, R32(0x922220u), 0x001E2714);  // 001E270E call [0x00922220]
    c.esp = c.esp + 0x10u;  // 001E2714 add esp, 0x10
    if (c.eax == 0) goto loc_001E2A4D;  // 001E2719 jz 0x001E2A4D
    Push(c, c.ebx);  // 001E271F push ebx
    CallAt(c, R32(0x922210u), 0x001E2726);  // 001E2720 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001E2726 add esp, 0x04
    if (c.eax == 0) goto loc_001E2A4D;  // 001E272B jz 0x001E2A4D
    c.ecx = R32(0x922EF8u);  // 001E2731 mov ecx, [0x00922EF8]
    if (c.ecx != 0) {  // 001E2739 jz 0x001E2740
        c.ecx = c.ecx + 0x4u;  // 001E273B add ecx, 0x04
        goto loc_001E2742;  // 001E273E jmp 0x001E2742
    }
    c.ecx = 0u;  // 001E2740 xor ecx, ecx
loc_001E2742:
    Push(c, 0x922E90u);  // 001E2742 push 0x922E90
    Push(c, 0x922EBCu);  // 001E2747 push 0x922EBC
    c.edx = c.esp + 0x1Cu;  // 001E274C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001E2750 push edx
    Push(c, c.ecx);  // 001E2751 push ecx
    c.ecx = R32(c.ecx);  // 001E2752 mov ecx, [ecx]
    c.eax = c.esp;  // 001E2754 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001E2756 mov [esp+0x30], esp
    Push(c, 0x1A7010u);  // 001E275A push 0x1A7010
    Push(c, 0x0u);  // 001E275F push 0x00
    Push(c, 0x0u);  // 001E2761 push 0x00
    Push(c, 0x0u);  // 001E2763 push 0x00
    Push(c, 0x0u);  // 001E2765 push 0x00
    W32(c.eax, c.ecx);  // 001E2767 mov [eax], ecx
    CallAt(c, 0x0052C6D0, 0x001E276E);  // 001E2769 call 0x0052C6D0
    c.eax = R32(0x922EF8u);  // 001E276E mov eax, [0x00922EF8]
    c.esp = c.esp + 0x24u;  // 001E2773 add esp, 0x24
    if (c.eax != 0) {  // 001E2778 jz 0x001E277F
        c.edi = c.eax + 0x4u;  // 001E277A lea edi, [eax+0x04]
        goto loc_001E2781;  // 001E277D jmp 0x001E2781
    }
    c.edi = 0u;  // 001E277F xor edi, edi
loc_001E2781:
    Push(c, 0x826ED4u);  // 001E2781 push 0x826ED4
    c.ecx = c.esp + 0x1Cu;  // 001E2786 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x001E278F);  // 001E278A call 0x0011EB50
    c.esi = c.eax;  // 001E278F mov esi, eax
    c.edx = c.esp + 0x30u;  // 001E2791 lea edx, [esp+0x30]
    Push(c, c.ebx);  // 001E2795 push ebx
    Push(c, c.edx);  // 001E2796 push edx
    W32(c.esp + 0x4Cu, 0x0u);  // 001E2797 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x922B20u), 0x001E27A5);  // 001E279F call [0x00922B20]
    c.ecx = R32(c.eax);  // 001E27A5 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001E27A7 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001E27AA mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 001E27AD add esp, 0x08
    W32(c.esp + 0x24u, c.ecx);  // 001E27B0 mov [esp+0x24], ecx
    c.ecx = c.esp + 0x24u;  // 001E27B4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 001E27B8 push ecx
    Push(c, c.esi);  // 001E27B9 push esi
    Push(c, c.ecx);  // 001E27BA push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 001E27BB mov [esp+0x2C], esp
    W32(c.esp + 0x38u, c.eax);  // 001E27BF mov [esp+0x38], eax
    c.eax = c.esp;  // 001E27C3 mov eax, esp
    Push(c, 0x18BF00u);  // 001E27C5 push 0x18BF00
    Push(c, 0x0u);  // 001E27CA push 0x00
    Push(c, 0x0u);  // 001E27CC push 0x00
    W32(c.esp + 0x40u, c.edx);  // 001E27CE mov [esp+0x40], edx
    c.edx = R32(c.edi);  // 001E27D2 mov edx, [edi]
    Push(c, 0x0u);  // 001E27D4 push 0x00
    Push(c, 0x0u);  // 001E27D6 push 0x00
    W32(c.eax, c.edx);  // 001E27D8 mov [eax], edx
    CallAt(c, 0x0017B150, 0x001E27DF);  // 001E27DA call 0x0017B150
    c.esp = c.esp + 0x20u;  // 001E27DF add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 001E27E2 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 001E27E6 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001E27F3);  // 001E27EE call 0x0011D640
    Push(c, c.ebp);  // 001E27F3 push ebp
    CallAt(c, R32(0x922214u), 0x001E27FA);  // 001E27F4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001E27FA add esp, 0x04
    if (c.eax == 0) goto loc_001E287D;  // 001E27FF jz 0x001E287D
    Push(c, c.ebp);  // 001E2801 push ebp
    CallAt(c, 0x0011DB20, 0x001E2807);  // 001E2802 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001E2807 add esp, 0x04
    if (c.eax == 0) goto loc_001E287D;  // 001E280C jz 0x001E287D
    Push(c, 0xE22C955u);  // 001E280E push 0xE22C955
    c.ecx = c.eax;  // 001E2813 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001E281A);  // 001E2815 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001E281C mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001E2822 jz 0x001E2828
        c.eax = R32(c.eax);  // 001E2824 mov eax, [eax]
        goto loc_001E282A;  // 001E2826 jmp 0x001E282A
    }
    c.eax = c.ecx;  // 001E2828 mov eax, ecx
loc_001E282A:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001E282C setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001E287D;  // 001E2831 jz 0x001E287D
    Push(c, c.ebp);  // 001E2833 push ebp
    CallAt(c, 0x0011DB20, 0x001E2839);  // 001E2834 call 0x0011DB20
    c.esi = c.eax;  // 001E2839 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E283B add esp, 0x04
    if (c.esi == 0) {  // 001E2840 jnz 0x001E2847
        c.esi = 0x922E94u;  // 001E2842 mov esi, 0x922E94
    }
    Push(c, 0xE22C955u);  // 001E2847 push 0xE22C955
    c.ecx = c.esi;  // 001E284C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E2853);  // 001E284E call 0x0011DB70
    if (c.eax == 0) {  // 001E2855 jnz 0x001E2869
        c.eax = R32(0x922EC0u);  // 001E2857 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001E285C push eax
        Push(c, 0xE22C955u);  // 001E285D push 0xE22C955
        c.ecx = c.esi;  // 001E2862 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E2869);  // 001E2864 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001E2869 mov eax, [eax]
    Push(c, c.eax);  // 001E286B push eax
    Push(c, c.ecx);  // 001E286C push ecx
    c.eax = c.esp;  // 001E286D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001E286F mov [esp+0x28], esp
    W32(c.eax, c.ebp);  // 001E2873 mov [eax], ebp
    CallAt(c, 0x0018BE00, 0x001E287A);  // 001E2875 call 0x0018BE00
    c.esp = c.esp + 0x8u;  // 001E287A add esp, 0x08
loc_001E287D:
    Push(c, c.ebp);  // 001E287D push ebp
    CallAt(c, R32(0x922214u), 0x001E2884);  // 001E287E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001E2884 add esp, 0x04
    if (c.eax == 0) goto loc_001E29C7;  // 001E2889 jz 0x001E29C7
    Push(c, c.ebp);  // 001E288F push ebp
    CallAt(c, 0x0011DB20, 0x001E2895);  // 001E2890 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001E2895 add esp, 0x04
    if (c.eax == 0) goto loc_001E29C7;  // 001E289A jz 0x001E29C7
    Push(c, 0xD66DCF8Cu);  // 001E28A0 push 0xD66DCF8C
    c.ecx = c.eax;  // 001E28A5 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001E28AC);  // 001E28A7 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001E28AE mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001E28B4 jz 0x001E28BA
        c.eax = R32(c.eax);  // 001E28B6 mov eax, [eax]
        goto loc_001E28BC;  // 001E28B8 jmp 0x001E28BC
    }
    c.eax = c.ecx;  // 001E28BA mov eax, ecx
loc_001E28BC:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001E28BE setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001E29C7;  // 001E28C3 jz 0x001E29C7
    Push(c, c.ebp);  // 001E28C9 push ebp
    CallAt(c, R32(0x922214u), 0x001E28D0);  // 001E28CA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001E28D0 add esp, 0x04
    if (c.eax == 0) goto loc_001E29C7;  // 001E28D5 jz 0x001E29C7
    Push(c, c.ebp);  // 001E28DB push ebp
    CallAt(c, 0x0011DB20, 0x001E28E1);  // 001E28DC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001E28E1 add esp, 0x04
    if (c.eax == 0) goto loc_001E29C7;  // 001E28E6 jz 0x001E29C7
    Push(c, 0xB5EA7CDFu);  // 001E28EC push 0xB5EA7CDF
    c.ecx = c.eax;  // 001E28F1 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001E28F8);  // 001E28F3 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001E28FA mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001E2900 jz 0x001E2906
        c.eax = R32(c.eax);  // 001E2902 mov eax, [eax]
        goto loc_001E2908;  // 001E2904 jmp 0x001E2908
    }
    c.eax = c.ecx;  // 001E2906 mov eax, ecx
loc_001E2908:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001E290A setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001E29C7;  // 001E290F jz 0x001E29C7
    Push(c, c.ebp);  // 001E2915 push ebp
    CallAt(c, 0x0011DB20, 0x001E291B);  // 001E2916 call 0x0011DB20
    c.esi = c.eax;  // 001E291B mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E291D add esp, 0x04
    if (c.esi == 0) {  // 001E2922 jnz 0x001E2929
        c.esi = 0x922E94u;  // 001E2924 mov esi, 0x922E94
    }
    Push(c, 0xD66DCF8Cu);  // 001E2929 push 0xD66DCF8C
    c.ecx = c.esi;  // 001E292E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E2935);  // 001E2930 call 0x0011DB70
    if (c.eax == 0) {  // 001E2937 jnz 0x001E294B
        c.eax = R32(0x922EC0u);  // 001E2939 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001E293E push eax
        Push(c, 0xD66DCF8Cu);  // 001E293F push 0xD66DCF8C
        c.ecx = c.esi;  // 001E2944 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E294B);  // 001E2946 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_001E29C7;  // 001E294E jz 0x001E29C7
    Push(c, c.ebp);  // 001E2950 push ebp
    CallAt(c, 0x0011DB20, 0x001E2956);  // 001E2951 call 0x0011DB20
    c.esi = c.eax;  // 001E2956 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E2958 add esp, 0x04
    if (c.esi == 0) {  // 001E295D jnz 0x001E2964
        c.esi = 0x922E94u;  // 001E295F mov esi, 0x922E94
    }
    Push(c, 0xB5EA7CDFu);  // 001E2964 push 0xB5EA7CDF
    c.ecx = c.esi;  // 001E2969 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E2970);  // 001E296B call 0x0011DB70
    if (c.eax == 0) {  // 001E2972 jnz 0x001E2986
        c.eax = R32(0x922EC0u);  // 001E2974 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001E2979 push eax
        Push(c, 0xB5EA7CDFu);  // 001E297A push 0xB5EA7CDF
        c.ecx = c.esi;  // 001E297F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E2986);  // 001E2981 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_001E29C7;  // 001E2989 jz 0x001E29C7
    Push(c, c.ebp);  // 001E298B push ebp
    CallAt(c, 0x0011DB20, 0x001E2991);  // 001E298C call 0x0011DB20
    c.esi = c.eax;  // 001E2991 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E2993 add esp, 0x04
    if (c.esi == 0) {  // 001E2998 jnz 0x001E299F
        c.esi = 0x922E94u;  // 001E299A mov esi, 0x922E94
    }
    Push(c, 0xD66DCF8Cu);  // 001E299F push 0xD66DCF8C
    c.ecx = c.esi;  // 001E29A4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E29AB);  // 001E29A6 call 0x0011DB70
    if (c.eax == 0) {  // 001E29AD jnz 0x001E29C1
        c.eax = R32(0x922EC0u);  // 001E29AF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001E29B4 push eax
        Push(c, 0xD66DCF8Cu);  // 001E29B5 push 0xD66DCF8C
        c.ecx = c.esi;  // 001E29BA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E29C1);  // 001E29BC call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 001E29C1 mov dword ptr [eax], 0x00
loc_001E29C7:
    c.ecx = c.esp + 0x1Cu;  // 001E29C7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001E29CB push ecx
    c.ecx = c.esp + 0x54u;  // 001E29CC lea ecx, [esp+0x54]
    CallAt(c, 0x00119EF0, 0x001E29D5);  // 001E29D0 call 0x00119EF0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x1Cu;  // 001E29D8 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 001E29DC setnz bl
    CallAt(c, 0x0011D640, 0x001E29E4);  // 001E29DF call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.esi = R32(0x922EF8u);  // 001E29E6 mov esi, [0x00922EF8]
    if (ua == 0) goto loc_001E2A2F;  // 001E29EC jz 0x001E2A2F
    if (c.esi != 0) {  // 001E29F0 jz 0x001E29F7
        c.esi = c.esi + 0x4u;  // 001E29F2 add esi, 0x04
        goto loc_001E29F9;  // 001E29F5 jmp 0x001E29F9
    }
    c.esi = 0u;  // 001E29F7 xor esi, esi
loc_001E29F9:
    Push(c, c.ecx);  // 001E29F9 push ecx
    c.edx = c.esp;  // 001E29FA mov edx, esp
    W32(c.esp + 0x24u, c.esp);  // 001E29FC mov [esp+0x24], esp
    Push(c, c.edx);  // 001E2A00 push edx
    c.ecx = c.esp + 0x58u;  // 001E2A01 lea ecx, [esp+0x58]
    CallAt(c, 0x00119EF0, 0x001E2A0A);  // 001E2A05 call 0x00119EF0
loc_001E2A0A:
    Push(c, c.ecx);  // 001E2A0A push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 001E2A0B mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 001E2A0F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001E2A11 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 001E2A15 mov [eax], ecx
    c.edx = R32(c.esi);  // 001E2A17 mov edx, [esi]
    Push(c, c.ecx);  // 001E2A19 push ecx
    c.eax = c.esp;  // 001E2A1A mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001E2A1C mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 001E2A20 mov [eax], edx
    CallAt(c, 0x001E1F60, 0x001E2A27);  // 001E2A22 call 0x001E1F60
    c.esp = c.esp + 0xCu;  // 001E2A27 add esp, 0x0C
    goto loc_001E26F0;  // 001E2A2A jmp 0x001E26F0
loc_001E2A2F:
    if (c.esi != 0) {  // 001E2A31 jz 0x001E2A38
        c.esi = c.esi + 0x4u;  // 001E2A33 add esi, 0x04
        goto loc_001E2A3A;  // 001E2A36 jmp 0x001E2A3A
    }
    c.esi = 0u;  // 001E2A38 xor esi, esi
loc_001E2A3A:
    Push(c, c.ecx);  // 001E2A3A push ecx
    c.ecx = c.esp;  // 001E2A3B mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001E2A3D mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 001E2A41 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001E2A4B);  // 001E2A46 call 0x0011D5E0
    goto loc_001E2A0A;  // 001E2A4B jmp 0x001E2A0A
loc_001E2A4D:
    c.ecx = R32(c.esp + 0x3Cu);  // 001E2A4D mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 001E2A51 pop edi
    c.esi = Pop(c);  // 001E2A52 pop esi
    c.ebp = Pop(c);  // 001E2A53 pop ebp
    W32(c.fs_base, c.ecx);  // 001E2A54 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001E2A5B pop ebx
    c.esp = c.esp + 0x38u;  // 001E2A5C add esp, 0x38
    return Ret(c);  // 001E2A5F ret
}

// BroScr_PutGunInHand (001AD3F0): (self, which hand) a soldier's gun put in his left or right hand or taken away: the model detached from the old tag and attached to the new one, anim_gunhand and gunInHand time kept
void BroScr_PutGunInHand(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001AD3F0 push 0xFFFFFFFF
    Push(c, 0x3708E0u);  // 001AD3F2 push 0x3708E0
    c.eax = R32(c.fs_base);  // 001AD3F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001AD3FD push eax
    W32(c.fs_base, c.esp);  // 001AD3FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 001AD405 sub esp, 0x0C
    Push(c, c.ebx);  // 001AD408 push ebx
    Push(c, c.ebp);  // 001AD409 push ebp
    Push(c, c.esi);  // 001AD40A push esi
    Push(c, c.edi);  // 001AD40B push edi
    Push(c, 0x82DFEBu);  // 001AD40C push 0x82DFEB
    c.ecx = c.esp + 0x18u;  // 001AD411 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x001AD41A);  // 001AD415 call 0x0011EB50
    c.eax = R32(c.esp + 0x2Cu);  // 001AD41A mov eax, [esp+0x2C]
    c.ebx = 0u;  // 001AD41E xor ebx, ebx
    Push(c, c.eax);  // 001AD420 push eax
    W32(c.esp + 0x28u, c.ebx);  // 001AD421 mov [esp+0x28], ebx
    CallAt(c, R32(0x922D30u), 0x001AD42B);  // 001AD425 call [0x00922D30]
    c.esp = c.esp + 0x4u;  // 001AD42B add esp, 0x04
    if (c.eax != c.ebx) {  // 001AD430 jz 0x001AD467
        c.ecx = R32(c.esp + 0x2Cu);  // 001AD432 mov ecx, [esp+0x2C]
        Push(c, c.ecx);  // 001AD436 push ecx
        CallAt(c, R32(0x922D30u), 0x001AD43D);  // 001AD437 call [0x00922D30]
        Push(c, c.eax);  // 001AD43D push eax
        c.edx = c.esp + 0x20u;  // 001AD43E lea edx, [esp+0x20]
        Push(c, c.edx);  // 001AD442 push edx
        CallAt(c, 0x001815A0, 0x001AD448);  // 001AD443 call 0x001815A0
        c.esp = c.esp + 0xCu;  // 001AD448 add esp, 0x0C
        Push(c, c.eax);  // 001AD44B push eax
        c.ecx = c.esp + 0x18u;  // 001AD44C lea ecx, [esp+0x18]
        W8(c.esp + 0x28u, uint8_t(0x1u));  // 001AD450 mov byte ptr [esp+0x28], 0x01
        CallAt(c, 0x0011D600, 0x001AD45A);  // 001AD455 call 0x0011D600
        c.ecx = c.esp + 0x18u;  // 001AD45A lea ecx, [esp+0x18]
        W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 001AD45E mov byte ptr [esp+0x24], bl
        CallAt(c, 0x0011D640, 0x001AD467);  // 001AD462 call 0x0011D640
    }
    Push(c, c.ecx);  // 001AD467 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 001AD468 mov ecx, [esp+0x30]
    c.eax = c.esp;  // 001AD46C mov eax, esp
    c.edx = c.esp + 0x17u;  // 001AD46E lea edx, [esp+0x17]
    W32(c.esp + 0x1Cu, c.esp);  // 001AD472 mov [esp+0x1C], esp
    Push(c, c.edx);  // 001AD476 push edx
    W32(c.eax, c.ecx);  // 001AD477 mov [eax], ecx
    CallAt(c, 0x00195230, 0x001AD47E);  // 001AD479 call 0x00195230
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001AD47E mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001AD480 add esp, 0x08
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 001AD485 jz 0x001AD4C5
        c.eax = R32(c.esp + 0x2Cu);  // 001AD487 mov eax, [esp+0x2C]
        Push(c, c.eax);  // 001AD48B push eax
        CallAt(c, 0x0011DB20, 0x001AD491);  // 001AD48C call 0x0011DB20
        c.esi = c.eax;  // 001AD491 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001AD493 add esp, 0x04
        if (c.esi == c.ebx) {  // 001AD498 jnz 0x001AD49F
            c.esi = 0x922E94u;  // 001AD49A mov esi, 0x922E94
        }
        Push(c, 0x2861269Au);  // 001AD49F push 0x2861269A
        c.ecx = c.esi;  // 001AD4A4 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001AD4AB);  // 001AD4A6 call 0x0011DB70
        if (c.eax == c.ebx) {  // 001AD4AD jnz 0x001AD4C1
            c.eax = R32(0x922EC0u);  // 001AD4AF mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001AD4B4 push eax
            Push(c, 0x2861269Au);  // 001AD4B5 push 0x2861269A
            c.ecx = c.esi;  // 001AD4BA mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001AD4C1);  // 001AD4BC call 0x0011EA10
        }
        if (R32(c.eax) == c.ebx) goto loc_001AD4EB;  // 001AD4C3 jz 0x001AD4EB
    }
    c.eax = R32(c.esp + 0x14u);  // 001AD4C5 mov eax, [esp+0x14]
    if (c.eax == c.ebx) goto loc_001AD4EB;  // 001AD4CB jz 0x001AD4EB
    c.eax = uint32_t(R16(c.eax + 0x2u));  // 001AD4CD movzx eax, word ptr [eax+0x02]
    if (c.eax == c.ebx) goto loc_001AD4EB;  // 001AD4D3 jz 0x001AD4EB
    c.ecx = c.esp + 0x14u;  // 001AD4D5 lea ecx, [esp+0x14]
    Push(c, 0x82DFEBu);  // 001AD4D9 push 0x82DFEB
    Push(c, c.ecx);  // 001AD4DE push ecx
    CallAt(c, 0x0011D7C0, 0x001AD4E4);  // 001AD4DF call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001AD4E4 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001AD4F2;  // 001AD4E9 jz 0x001AD4F2
loc_001AD4EB:
    c.ebp = 0x36B1A5u;  // 001AD4EB mov ebp, 0x36B1A5
    goto loc_001AD4F6;  // 001AD4F0 jmp 0x001AD4F6
loc_001AD4F2:
    c.ebp = R32(c.esp + 0x30u);  // 001AD4F2 mov ebp, [esp+0x30]
loc_001AD4F6:
    c.edx = R32(c.esp + 0x2Cu);  // 001AD4F6 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 001AD4FA push ecx
    c.eax = c.esp;  // 001AD4FB mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001AD4FD mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 001AD501 mov [eax], edx
    c.eax = c.esp + 0x34u;  // 001AD503 lea eax, [esp+0x34]
    Push(c, c.eax);  // 001AD507 push eax
    CallAt(c, 0x00193AD0, 0x001AD50D);  // 001AD508 call 0x00193AD0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001AD50D mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001AD50F add esp, 0x08
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) {  // 001AD514 jnz 0x001AD544
        c.ecx = R32(c.esp + 0x2Cu);  // 001AD516 mov ecx, [esp+0x2C]
        Push(c, 0x832430u);  // 001AD51A push 0x832430
        Push(c, c.ecx);  // 001AD51F push ecx
        CallAt(c, 0x0011DB20, 0x001AD525);  // 001AD520 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001AD525 add esp, 0x04
        if (c.eax == c.ebx) {  // 001AD52A jnz 0x001AD531
            c.eax = 0x922E94u;  // 001AD52C mov eax, 0x922E94
        }
        Push(c, 0x81EA0DD3u);  // 001AD531 push 0x81EA0DD3
        c.ecx = c.eax;  // 001AD536 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x001AD53D);  // 001AD538 call 0x00458DA0
        c.ecx = c.eax;  // 001AD53D mov ecx, eax
        CallAt(c, 0x0011DD20, 0x001AD544);  // 001AD53F call 0x0011DD20
    }
    c.edx = R32(c.esp + 0x2Cu);  // 001AD544 mov edx, [esp+0x2C]
    Push(c, c.edx);  // 001AD548 push edx
    CallAt(c, 0x0011DB20, 0x001AD54E);  // 001AD549 call 0x0011DB20
    c.esi = c.eax;  // 001AD54E mov esi, eax
    c.esp = c.esp + 0x4u;  // 001AD550 add esp, 0x04
    if (c.esi == c.ebx) {  // 001AD555 jnz 0x001AD55C
        c.esi = 0x922E94u;  // 001AD557 mov esi, 0x922E94
    }
    Push(c, 0x1DE0C645u);  // 001AD55C push 0x1DE0C645
    c.ecx = c.esi;  // 001AD561 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001AD568);  // 001AD563 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001AD56A jnz 0x001AD57E
        c.eax = R32(0x922EB4u);  // 001AD56C mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AD571 push eax
        Push(c, 0x1DE0C645u);  // 001AD572 push 0x1DE0C645
        c.ecx = c.esi;  // 001AD577 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001AD57E);  // 001AD579 call 0x0011EA10
    }
    if (c.ebp == R32(c.eax)) {  // 001AD580 jnz 0x001AD5BA
        c.eax = R32(c.esp + 0x2Cu);  // 001AD582 mov eax, [esp+0x2C]
        Push(c, c.eax);  // 001AD586 push eax
        CallAt(c, 0x0011DB20, 0x001AD58C);  // 001AD587 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001AD58C add esp, 0x04
        if (c.eax == c.ebx) {  // 001AD591 jnz 0x001AD598
            c.eax = 0x922E94u;  // 001AD593 mov eax, 0x922E94
        }
        Push(c, 0x81EA0DD3u);  // 001AD598 push 0x81EA0DD3
        c.ecx = c.eax;  // 001AD59D mov ecx, eax
        CallAt(c, 0x00458DA0, 0x001AD5A4);  // 001AD59F call 0x00458DA0
        Push(c, c.eax);  // 001AD5A4 push eax
        c.ecx = c.esp + 0x18u;  // 001AD5A5 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 001AD5A9 push ecx
        CallAt(c, 0x0011D820, 0x001AD5AF);  // 001AD5AA call 0x0011D820
        c.esp = c.esp + 0x8u;  // 001AD5AF add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_001AD8E1;  // 001AD5B4 jnz 0x001AD8E1
    }
    CallAt(c, R32(0x9223C4u), 0x001AD5C0);  // 001AD5BA call [0x009223C4]
    c.edx = R32(c.esp + 0x2Cu);  // 001AD5C0 mov edx, [esp+0x2C]
    Push(c, c.edx);  // 001AD5C4 push edx
    c.edi = c.eax;  // 001AD5C5 mov edi, eax
    CallAt(c, 0x0011DB20, 0x001AD5CC);  // 001AD5C7 call 0x0011DB20
    c.esi = c.eax;  // 001AD5CC mov esi, eax
    c.esp = c.esp + 0x4u;  // 001AD5CE add esp, 0x04
    if (c.esi == c.ebx) {  // 001AD5D3 jnz 0x001AD5DA
        c.esi = 0x922E94u;  // 001AD5D5 mov esi, 0x922E94
    }
    Push(c, 0x77F1E6FAu);  // 001AD5DA push 0x77F1E6FA
    c.ecx = c.esi;  // 001AD5DF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001AD5E6);  // 001AD5E1 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001AD5E8 jnz 0x001AD5FC
        c.eax = R32(0x922EC0u);  // 001AD5EA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001AD5EF push eax
        Push(c, 0x77F1E6FAu);  // 001AD5F0 push 0x77F1E6FA
        c.ecx = c.esi;  // 001AD5F5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001AD5FC);  // 001AD5F7 call 0x0011EA10
    }
    if (R32(c.eax) != c.edi) {  // 001AD5FE jz 0x001AD63C
        c.eax = R32(c.esp + 0x2Cu);  // 001AD600 mov eax, [esp+0x2C]
        Push(c, c.eax);  // 001AD604 push eax
        CallAt(c, 0x0011DB20, 0x001AD60A);  // 001AD605 call 0x0011DB20
        c.esi = c.eax;  // 001AD60A mov esi, eax
        c.esp = c.esp + 0x4u;  // 001AD60C add esp, 0x04
        if (c.esi == c.ebx) {  // 001AD611 jnz 0x001AD618
            c.esi = 0x922E94u;  // 001AD613 mov esi, 0x922E94
        }
        Push(c, 0x77F1E6FAu);  // 001AD618 push 0x77F1E6FA
        c.ecx = c.esi;  // 001AD61D mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001AD624);  // 001AD61F call 0x0011DB70
        if (c.eax == c.ebx) {  // 001AD626 jnz 0x001AD63A
            c.eax = R32(0x922EC0u);  // 001AD628 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001AD62D push eax
            Push(c, 0x77F1E6FAu);  // 001AD62E push 0x77F1E6FA
            c.ecx = c.esi;  // 001AD633 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001AD63A);  // 001AD635 call 0x0011EA10
        }
        W32(c.eax, c.edi);  // 001AD63A mov [eax], edi
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 001AD63C mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001AD640 push ecx
    CallAt(c, 0x0011DB20, 0x001AD646);  // 001AD641 call 0x0011DB20
    c.esi = c.eax;  // 001AD646 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001AD648 add esp, 0x04
    if (c.esi == c.ebx) {  // 001AD64D jnz 0x001AD654
        c.esi = 0x922E94u;  // 001AD64F mov esi, 0x922E94
    }
    Push(c, 0x1DE0C645u);  // 001AD654 push 0x1DE0C645
    c.ecx = c.esi;  // 001AD659 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001AD660);  // 001AD65B call 0x0011DB70
    if (c.eax == c.ebx) {  // 001AD662 jnz 0x001AD676
        c.eax = R32(0x922EB4u);  // 001AD664 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AD669 push eax
        Push(c, 0x1DE0C645u);  // 001AD66A push 0x1DE0C645
        c.ecx = c.esi;  // 001AD66F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001AD676);  // 001AD671 call 0x0011EA10
    }
    if (R32(c.eax) == 0x3798B4u) {  // 001AD67C jnz 0x001AD6C3
        Push(c, 0x831E28u);  // 001AD67E push 0x831E28
        c.ecx = c.esp + 0x34u;  // 001AD683 lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x001AD68C);  // 001AD687 call 0x0011EB50
        c.edx = R32(c.esp + 0x2Cu);  // 001AD68C mov edx, [esp+0x2C]
        Push(c, c.edx);  // 001AD690 push edx
        W8(c.esp + 0x28u, uint8_t(0x2u));  // 001AD691 mov byte ptr [esp+0x28], 0x02
        CallAt(c, 0x0011DB20, 0x001AD69B);  // 001AD696 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001AD69B add esp, 0x04
        if (c.eax == c.ebx) {  // 001AD6A0 jnz 0x001AD6A7
            c.eax = 0x922E94u;  // 001AD6A2 mov eax, 0x922E94
        }
        Push(c, 0x81EA0DD3u);  // 001AD6A7 push 0x81EA0DD3
        c.ecx = c.eax;  // 001AD6AC mov ecx, eax
        CallAt(c, 0x00458DA0, 0x001AD6B3);  // 001AD6AE call 0x00458DA0
        c.edx = R32(c.esp + 0x2Cu);  // 001AD6B3 mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 001AD6B7 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 001AD6BB push ecx
        Push(c, c.eax);  // 001AD6BC push eax
        Push(c, c.edx);  // 001AD6BD push edx
        goto loc_001AD745;  // 001AD6BE jmp 0x001AD745
    }
    c.eax = R32(c.esp + 0x2Cu);  // 001AD6C3 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 001AD6C7 push eax
    CallAt(c, 0x0011DB20, 0x001AD6CD);  // 001AD6C8 call 0x0011DB20
    c.esi = c.eax;  // 001AD6CD mov esi, eax
    c.esp = c.esp + 0x4u;  // 001AD6CF add esp, 0x04
    if (c.esi == c.ebx) {  // 001AD6D4 jnz 0x001AD6DB
        c.esi = 0x922E94u;  // 001AD6D6 mov esi, 0x922E94
    }
    Push(c, 0x1DE0C645u);  // 001AD6DB push 0x1DE0C645
    c.ecx = c.esi;  // 001AD6E0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001AD6E7);  // 001AD6E2 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001AD6E9 jnz 0x001AD6FD
        c.eax = R32(0x922EB4u);  // 001AD6EB mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AD6F0 push eax
        Push(c, 0x1DE0C645u);  // 001AD6F1 push 0x1DE0C645
        c.ecx = c.esi;  // 001AD6F6 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001AD6FD);  // 001AD6F8 call 0x0011EA10
    }
    if (R32(c.eax) != 0x7151174u) goto loc_001AD75B;  // 001AD703 jnz 0x001AD75B
    Push(c, 0x831E14u);  // 001AD705 push 0x831E14
    c.ecx = c.esp + 0x34u;  // 001AD70A lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x001AD713);  // 001AD70E call 0x0011EB50
    c.ecx = R32(c.esp + 0x2Cu);  // 001AD713 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001AD717 push ecx
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 001AD718 mov byte ptr [esp+0x28], 0x03
    CallAt(c, 0x0011DB20, 0x001AD722);  // 001AD71D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001AD722 add esp, 0x04
    if (c.eax == c.ebx) {  // 001AD727 jnz 0x001AD72E
        c.eax = 0x922E94u;  // 001AD729 mov eax, 0x922E94
    }
    Push(c, 0x81EA0DD3u);  // 001AD72E push 0x81EA0DD3
    c.ecx = c.eax;  // 001AD733 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001AD73A);  // 001AD735 call 0x00458DA0
    c.edx = c.esp + 0x30u;  // 001AD73A lea edx, [esp+0x30]
    Push(c, c.edx);  // 001AD73E push edx
    Push(c, c.eax);  // 001AD73F push eax
    c.eax = R32(c.esp + 0x34u);  // 001AD740 mov eax, [esp+0x34]
    Push(c, c.eax);  // 001AD744 push eax
loc_001AD745:
    CallAt(c, R32(0x9224D8u), 0x001AD74B);  // 001AD745 call [0x009224D8]
    c.ecx = c.esp + 0x3Cu;  // 001AD74B lea ecx, [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 001AD74F add esp, 0x0C
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 001AD752 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x001AD75B);  // 001AD756 call 0x0011D640
loc_001AD75B:
    if (c.ebp == 0x3798B4u) {  // 001AD761 jnz 0x001AD813
        Push(c, 0x831E28u);  // 001AD767 push 0x831E28
        c.ecx = c.esp + 0x34u;  // 001AD76C lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x001AD775);  // 001AD770 call 0x0011EB50
        c.eax = R32(c.esp + 0x2Cu);  // 001AD775 mov eax, [esp+0x2C]
        Push(c, c.ebx);  // 001AD779 push ebx
        c.ecx = c.esp + 0x34u;  // 001AD77A lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 001AD77E push ecx
        c.edx = c.esp + 0x1Cu;  // 001AD77F lea edx, [esp+0x1C]
        Push(c, c.edx);  // 001AD783 push edx
        Push(c, c.eax);  // 001AD784 push eax
        W8(c.esp + 0x34u, uint8_t(0x4u));  // 001AD785 mov byte ptr [esp+0x34], 0x04
        CallAt(c, R32(0x9224D0u), 0x001AD790);  // 001AD78A call [0x009224D0]
        c.esp = c.esp + 0x10u;  // 001AD790 add esp, 0x10
        c.ecx = c.esp + 0x30u;  // 001AD793 lea ecx, [esp+0x30]
        W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 001AD797 mov byte ptr [esp+0x24], bl
        CallAt(c, 0x0011D640, 0x001AD7A0);  // 001AD79B call 0x0011D640
        c.edx = R32(c.esp + 0x2Cu);  // 001AD7A0 mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x14u;  // 001AD7A4 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 001AD7A8 push ecx
        Push(c, c.edx);  // 001AD7A9 push edx
        CallAt(c, 0x0011DB20, 0x001AD7AF);  // 001AD7AA call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001AD7AF add esp, 0x04
        if (c.eax == c.ebx) {  // 001AD7B4 jnz 0x001AD7BB
            c.eax = 0x922E94u;  // 001AD7B6 mov eax, 0x922E94
        }
        Push(c, 0x81EA0DD3u);  // 001AD7BB push 0x81EA0DD3
        c.ecx = c.eax;  // 001AD7C0 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x001AD7C7);  // 001AD7C2 call 0x00458DA0
        c.ecx = c.eax;  // 001AD7C7 mov ecx, eax
        CallAt(c, 0x0011D600, 0x001AD7CE);  // 001AD7C9 call 0x0011D600
        c.eax = R32(c.esp + 0x2Cu);  // 001AD7CE mov eax, [esp+0x2C]
        Push(c, c.eax);  // 001AD7D2 push eax
        CallAt(c, 0x0011DB20, 0x001AD7D8);  // 001AD7D3 call 0x0011DB20
        c.esi = c.eax;  // 001AD7D8 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001AD7DA add esp, 0x04
        if (c.esi == c.ebx) {  // 001AD7DF jnz 0x001AD7E6
            c.esi = 0x922E94u;  // 001AD7E1 mov esi, 0x922E94
        }
        Push(c, 0x1DE0C645u);  // 001AD7E6 push 0x1DE0C645
        c.ecx = c.esi;  // 001AD7EB mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001AD7F2);  // 001AD7ED call 0x0011DB70
        if (c.eax == c.ebx) {  // 001AD7F4 jnz 0x001AD808
            c.eax = R32(0x922EB4u);  // 001AD7F6 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 001AD7FB push eax
            Push(c, 0x1DE0C645u);  // 001AD7FC push 0x1DE0C645
            c.ecx = c.esi;  // 001AD801 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001AD808);  // 001AD803 call 0x0011EA10
        }
        W32(c.eax, 0x3798B4u);  // 001AD808 mov dword ptr [eax], 0x3798B4
        goto loc_001AD8CC;  // 001AD80E jmp 0x001AD8CC
    }
    if (c.ebp == 0x7151174u) {  // 001AD819 jnz 0x001AD8A3
        Push(c, 0x831E14u);  // 001AD81F push 0x831E14
        c.ecx = c.esp + 0x34u;  // 001AD824 lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x001AD82D);  // 001AD828 call 0x0011EB50
        c.eax = R32(c.esp + 0x2Cu);  // 001AD82D mov eax, [esp+0x2C]
        Push(c, c.ebx);  // 001AD831 push ebx
        c.ecx = c.esp + 0x34u;  // 001AD832 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 001AD836 push ecx
        c.edx = c.esp + 0x1Cu;  // 001AD837 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 001AD83B push edx
        Push(c, c.eax);  // 001AD83C push eax
        W8(c.esp + 0x34u, uint8_t(0x5u));  // 001AD83D mov byte ptr [esp+0x34], 0x05
        CallAt(c, R32(0x9224D0u), 0x001AD848);  // 001AD842 call [0x009224D0]
        c.esp = c.esp + 0x10u;  // 001AD848 add esp, 0x10
        c.ecx = c.esp + 0x30u;  // 001AD84B lea ecx, [esp+0x30]
        W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 001AD84F mov byte ptr [esp+0x24], bl
        CallAt(c, 0x0011D640, 0x001AD858);  // 001AD853 call 0x0011D640
        c.edx = R32(c.esp + 0x2Cu);  // 001AD858 mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x14u;  // 001AD85C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 001AD860 push ecx
        Push(c, c.edx);  // 001AD861 push edx
        CallAt(c, 0x0011DB20, 0x001AD867);  // 001AD862 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001AD867 add esp, 0x04
        if (c.eax == c.ebx) {  // 001AD86C jnz 0x001AD873
            c.eax = 0x922E94u;  // 001AD86E mov eax, 0x922E94
        }
        Push(c, 0x81EA0DD3u);  // 001AD873 push 0x81EA0DD3
        c.ecx = c.eax;  // 001AD878 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x001AD87F);  // 001AD87A call 0x00458DA0
        c.ecx = c.eax;  // 001AD87F mov ecx, eax
        CallAt(c, 0x0011D600, 0x001AD886);  // 001AD881 call 0x0011D600
        Push(c, c.ecx);  // 001AD886 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 001AD887 mov ecx, [esp+0x30]
        c.eax = c.esp;  // 001AD88B mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 001AD88D mov [esp+0x34], esp
        W32(c.eax, c.ecx);  // 001AD891 mov [eax], ecx
        CallAt(c, 0x00196060, 0x001AD898);  // 001AD893 call 0x00196060
        c.esp = c.esp + 0x4u;  // 001AD898 add esp, 0x04
        W32(c.eax, 0x7151174u);  // 001AD89B mov dword ptr [eax], 0x7151174
        goto loc_001AD8CC;  // 001AD8A1 jmp 0x001AD8CC
    }
    c.edx = R32(c.esp + 0x2Cu);  // 001AD8A3 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 001AD8A7 push ecx
    c.eax = c.esp;  // 001AD8A8 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001AD8AA mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 001AD8AE mov [eax], edx
    CallAt(c, 0x00196060, 0x001AD8B5);  // 001AD8B0 call 0x00196060
    c.esp = c.esp + 0x4u;  // 001AD8B5 add esp, 0x04
    Push(c, 0x81EA0DD3u);  // 001AD8B8 push 0x81EA0DD3
    c.ecx = c.esp + 0x30u;  // 001AD8BD lea ecx, [esp+0x30]
    W32(c.eax, 0x36B1A5u);  // 001AD8C1 mov dword ptr [eax], 0x36B1A5
    CallAt(c, 0x0011EB30, 0x001AD8CC);  // 001AD8C7 call 0x0011EB30
loc_001AD8CC:
    Push(c, c.ecx);  // 001AD8CC push ecx
    c.ecx = R32(c.esp + 0x30u);  // 001AD8CD mov ecx, [esp+0x30]
    c.eax = c.esp;  // 001AD8D1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001AD8D3 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 001AD8D7 mov [eax], ecx
    CallAt(c, 0x001AC470, 0x001AD8DE);  // 001AD8D9 call 0x001AC470
    c.esp = c.esp + 0x4u;  // 001AD8DE add esp, 0x04
loc_001AD8E1:
    c.ecx = c.esp + 0x14u;  // 001AD8E1 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 001AD8E5 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001AD8F2);  // 001AD8ED call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 001AD8F2 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 001AD8F6 pop edi
    c.esi = Pop(c);  // 001AD8F7 pop esi
    c.ebp = Pop(c);  // 001AD8F8 pop ebp
    W32(c.fs_base, c.ecx);  // 001AD8F9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001AD900 pop ebx
    c.esp = c.esp + 0x18u;  // 001AD901 add esp, 0x18
    return Ret(c);  // 001AD904 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(001A81B0) { decomp::BroScr_WaitAiInVolumeKilled(ctx); }
DECOMP_FUNC(001AFC40) { decomp::BroScr_Traverse_11(ctx); }
DECOMP_FUNC(001BA0D0) { decomp::BroScr_PickWeightedAnim3(ctx); }
DECOMP_FUNC(001D6610) { decomp::BroScr_CornerBehavior(ctx); }
DECOMP_FUNC(001D5410) { decomp::BroScr_ForceShoot(ctx); }
DECOMP_FUNC(001A4910) { decomp::BroScr_Mg42AutoTriggerThink(ctx); }
DECOMP_FUNC(00304880) { decomp::GScr_ActorBlendAimToPoint(ctx); }
DECOMP_FUNC(0019DB90) { decomp::BroScr_HelmetPop(ctx); }
DECOMP_FUNC(001B6600) { decomp::BroScr_AnimScript_Turret_2(ctx); }
DECOMP_FUNC(001B8EC0) { decomp::BroScr_AnimScript_Turret_3(ctx); }
DECOMP_FUNC(001AB050) { decomp::BroScr_ShootAtTarget(ctx); }
DECOMP_FUNC(001BAD70) { decomp::BroScr_PlayFaceAnim_3(ctx); }
DECOMP_FUNC(001CB310) { decomp::BroScr_ForceShootAtPoint(ctx); }
DECOMP_FUNC(001D5F70) { decomp::BroScr_ChooseFlankOrCoverMe(ctx); }
DECOMP_FUNC(00308150) { decomp::GScr_Vehicle_FireWeapon(ctx); }
DECOMP_FUNC(001DABF0) { decomp::BroScr_StopStandIdle(ctx); }
DECOMP_FUNC(001C70A0) { decomp::BroScr_BattleChatter(ctx); }
DECOMP_FUNC(001E25D0) { decomp::BroScr_SpawnedThink(ctx); }
DECOMP_FUNC(001AD3F0) { decomp::BroScr_PutGunInHand(ctx); }
