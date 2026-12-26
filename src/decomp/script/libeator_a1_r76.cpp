// script / LIBEATOR mission section, agent 1 round 76: libeator level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_liberator_Wait_567B20 (00567B20): a piece of FUN_00567ac0 (+0x60); the texts script_origin, liberator_generator_ground; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x9222F0, 0x9221DC, 0x9221A4, 0x9221F8; an SEH frame
void BroLvl_liberator_Wait_567B20(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00567B20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00567B26 push 0xFFFFFFFF
    Push(c, 0x34C046u);  // 00567B28 push 0x34C046
    Push(c, c.eax);  // 00567B2D push eax
    c.eax = R32(0x921E54u);  // 00567B2E mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 00567B33 mov fs:[0x00000000], esp
    SetLow8(c.eax, uint32_t(R8(c.eax + 0xB28u)));  // 00567B3A mov al, byte ptr [eax+0xB28]
    c.esp = c.esp - 0x14u;  // 00567B40 sub esp, 0x14
    if ((c.eax & 0xFF) != 0) goto loc_00567C59;  // 00567B45 jnz 0x00567C59
    Push(c, c.ebx);  // 00567B4B push ebx
    Push(c, c.esi);  // 00567B4C push esi
    Push(c, 0x83AB88u);  // 00567B4D push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 00567B52 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00567B5B);  // 00567B56 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00567B5B mov ecx, [0x00921E54]
    c.ecx = R32(c.ecx + 0xCD0u);  // 00567B61 mov ecx, [ecx+0xCD0]
    c.xmm[0] = X86Xmm{};  // 00567B67 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00567B6A push 0x00
    c.edx = c.esp + 0x14u;  // 00567B6C lea edx, [esp+0x14]
    Push(c, c.edx);  // 00567B70 push edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00567B71 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00567B77 movss [esp+0x1C], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00567B7D cvtsi2ss xmm0, ecx
    Push(c, c.eax);  // 00567B81 push eax
    W32(c.esp + 0x30u, 0x0u);  // 00567B82 mov dword ptr [esp+0x30], 0x00
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00567B8A movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222F0u), 0x00567B96);  // 00567B90 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00567B96 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00567B99 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00567B9D mov esi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00567B9F mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00567BAC);  // 00567BA7 call 0x0011D640
    Push(c, 0x80545Cu);  // 00567BAC push 0x80545C
    c.ecx = c.esp + 0xCu;  // 00567BB1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00567BBA);  // 00567BB5 call 0x0011EB50
    Push(c, 0x0u);  // 00567BBA push 0x00
    Push(c, 0x0u);  // 00567BBC push 0x00
    Push(c, 0x0u);  // 00567BBE push 0x00
    c.eax = c.esp + 0x14u;  // 00567BC0 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00567BC4 push eax
    c.ebx = 0x1u;  // 00567BC5 mov ebx, 0x01
    Push(c, c.esi);  // 00567BCA push esi
    W32(c.esp + 0x38u, c.ebx);  // 00567BCB mov [esp+0x38], ebx
    CallAt(c, R32(0x9221DCu), 0x00567BD5);  // 00567BCF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00567BD5 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00567BD8 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00567BDC mov esi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00567BDE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00567BEB);  // 00567BE6 call 0x0011D640
    c.eax = R32(0x921E54u);  // 00567BEB mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00567BF2 jz 0x00567BF9
        c.eax = c.eax + 0x4u;  // 00567BF4 add eax, 0x04
        goto loc_00567BFB;  // 00567BF7 jmp 0x00567BFB
    }
    c.eax = 0u;  // 00567BF9 xor eax, eax
loc_00567BFB:
    c.ecx = R32(c.eax);  // 00567BFB mov ecx, [eax]
    Push(c, 0xB8CE0F2Au);  // 00567BFD push 0xB8CE0F2A
    Push(c, c.ecx);  // 00567C02 push ecx
    CallAt(c, R32(0x9221A4u), 0x00567C09);  // 00567C03 call [0x009221A4]
    Push(c, 0x3F000000u);  // 00567C09 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00567C13);  // 00567C0E call 0x0011E4F0
    SetLow8(c.eax, uint32_t(R8(0x921E70u)));  // 00567C13 mov al, byte ptr [0x00921E70]
    c.esp = c.esp + 0xCu;  // 00567C18 add esp, 0x0C
    if (((c.ebx & 0xFF) & (c.eax & 0xFF)) == 0) {  // 00567C1D jnz 0x00567C3B
        c.eax = R32(0x921E70u);  // 00567C1F mov eax, [0x00921E70]
        LoadSS(c, 0, R32(0x83EBCCu));  // 00567C24 movss xmm0, dword ptr [0x0083EBCC]
        c.eax = c.eax | c.ebx;  // 00567C2C or eax, ebx
        W32(0x921E70u, c.eax);  // 00567C2E mov [0x00921E70], eax
        W32(0x921E6Cu, c.xmm[0].u[0]);  // 00567C33 movss [0x00921E6C], xmm0
    }
    c.edx = R32(0x921E6Cu);  // 00567C3B mov edx, [0x00921E6C]
    Push(c, c.edx);  // 00567C41 push edx
    Push(c, c.esi);  // 00567C42 push esi
    CallAt(c, R32(0x9221F8u), 0x00567C49);  // 00567C43 call [0x009221F8]
    c.eax = R32(0x921E54u);  // 00567C49 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00567C4E add esp, 0x08
    c.esi = Pop(c);  // 00567C51 pop esi
    W8(c.eax + 0xB28u, uint8_t((c.ebx & 0xFF)));  // 00567C52 mov byte ptr [eax+0xB28], bl
    c.ebx = Pop(c);  // 00567C58 pop ebx
loc_00567C59:
    c.ecx = R32(c.esp + 0x14u);  // 00567C59 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 00567C5D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 00567C64 add esp, 0x20
    return Ret(c);  // 00567C67 ret
}

// BroLvl_liberator_WaitFramesLoop_567F7D (00567F7D): a piece of FUN_00567f00 (+0x7D); the texts tag_hatch; calls ScriptString_FromText, ScriptString_Release, Scr_WaitFrames; the script interface's 0x922BA0, 0x922BA4, 0x92261C, 0x922B24, 0x9224FC; a loop
void BroLvl_liberator_WaitFramesLoop_567F7D(X86Context& c) {
    c.ecx = c.ecx;  // 00567F7D lea ecx, [ecx]
loc_00567F80:
    c.eax = R32(0x921E54u);  // 00567F80 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xDE4u);  // 00567F85 mov ecx, [eax+0xDE4]
    Push(c, c.ecx);  // 00567F8B push ecx
    c.edx = c.esp + 0x34u;  // 00567F8C lea edx, [esp+0x34]
    Push(c, c.edx);  // 00567F90 push edx
    CallAt(c, R32(0x922BA0u), 0x00567F97);  // 00567F91 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00567F97 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00567F99 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00567F9C mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 00567F9F mov [esp+0x20], ecx
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 00567FA3 movss xmm2, dword ptr [esp+0x20]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EBA8u));  // 00567FA9 addss xmm2, [0x0083EBA8]
    Push(c, c.ecx);  // 00567FB1 push ecx
    W32(c.esp + 0x28u, c.edx);  // 00567FB2 mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00567FB6 movss xmm1, dword ptr [esp+0x28]
    W32(c.esp + 0x2Cu, c.eax);  // 00567FBC mov [esp+0x2C], eax
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00567FC0 movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 00567FC6 movss [esp+0x30], xmm2
    c.edx = R32(c.esp + 0x30u);  // 00567FCC mov edx, [esp+0x30]
    c.ecx = c.esp;  // 00567FD0 mov ecx, esp
    W32(c.ecx, c.edx);  // 00567FD2 mov [ecx], edx
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00567FD4 movss [esp+0x34], xmm1
    c.eax = R32(c.esp + 0x34u);  // 00567FDA mov eax, [esp+0x34]
    W32(c.ecx + 0x4u, c.eax);  // 00567FDE mov [ecx+0x04], eax
    c.eax = R32(0x921E54u);  // 00567FE1 mov eax, [0x00921E54]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00567FE6 movss [esp+0x38], xmm0
    c.edx = R32(c.esp + 0x38u);  // 00567FEC mov edx, [esp+0x38]
    W32(c.ecx + 0x8u, c.edx);  // 00567FF0 mov [ecx+0x08], edx
    c.ecx = R32(c.eax + 0xDE4u);  // 00567FF3 mov ecx, [eax+0xDE4]
    Push(c, c.ecx);  // 00567FF9 push ecx
    CallAt(c, R32(0x922BA4u), 0x00568000);  // 00567FFA call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00568000 add esp, 0x10
    Push(c, 0x8007C4u);  // 00568003 push 0x8007C4
    c.ecx = c.esp + 0xCu;  // 00568008 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00568011);  // 0056800C call 0x0011EB50
    c.edx = R32(0x921E54u);  // 00568011 mov edx, [0x00921E54]
    LoadSS(c, 0, R32(0x922EB8u));  // 00568017 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.edx + 0xBDCu);  // 0056801F mov ecx, [edx+0xBDC]
    Push(c, c.eax);  // 00568025 push eax
    c.eax = c.esp + 0x10u;  // 00568026 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0056802A push eax
    Push(c, c.ecx);  // 0056802B push ecx
    W32(c.esp + 0x50u, 0x1u);  // 0056802C mov dword ptr [esp+0x50], 0x01
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00568034 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0056803A movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00568040 movss [esp+0x20], xmm0
    CallAt(c, R32(0x92261Cu), 0x0056804C);  // 00568046 call [0x0092261C]
    c.edx = R32(c.esp + 0x18u);  // 0056804C mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x1Cu);  // 00568050 mov eax, [esp+0x1C]
    c.ecx = c.esp;  // 00568054 mov ecx, esp
    W32(c.ecx, c.edx);  // 00568056 mov [ecx], edx
    c.edx = R32(c.esp + 0x20u);  // 00568058 mov edx, [esp+0x20]
    W32(c.ecx + 0x4u, c.eax);  // 0056805C mov [ecx+0x04], eax
    c.eax = R32(0x921E54u);  // 0056805F mov eax, [0x00921E54]
    W32(c.ecx + 0x8u, c.edx);  // 00568064 mov [ecx+0x08], edx
    c.ecx = R32(c.eax + 0xDE4u);  // 00568067 mov ecx, [eax+0xDE4]
    Push(c, c.ecx);  // 0056806D push ecx
    CallAt(c, R32(0x922B24u), 0x00568074);  // 0056806E call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00568074 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00568077 lea ecx, [esp+0x08]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0056807B mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00568088);  // 00568083 call 0x0011D640
    Push(c, 0x0u);  // 00568088 push 0x00
    CallAt(c, 0x0011E540, 0x0056808F);  // 0056808A call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0056808F add esp, 0x04
    c.esi = c.esi - 1u;  // 00568092 dec esi
    if (c.esi != 0) goto loc_00567F80;  // 00568093 jnz 0x00567F80
    c.eax = R32(0x921E54u);  // 00568099 mov eax, [0x00921E54]
    c.edx = R32(c.eax + 0xA20u);  // 0056809E mov edx, [eax+0xA20]
    c.eax = R32(c.eax + 0xDE4u);  // 005680A4 mov eax, [eax+0xDE4]
    Push(c, c.edx);  // 005680AA push edx
    Push(c, c.eax);  // 005680AB push eax
    CallAt(c, R32(0x9224FCu), 0x005680B2);  // 005680AC call [0x009224FC]
    c.ecx = R32(c.esp + 0x44u);  // 005680B2 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 005680B6 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 005680B9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005680C0 pop esi
    c.esp = c.esp + 0x44u;  // 005680C1 add esp, 0x44
    return Ret(c);  // 005680C4 ret
}

// BroLvl_liberator_Wait_569080 (00569080): calls Scr_Wait; the script interface's 0x922188, 0x922444
void BroLvl_liberator_Wait_569080(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 00569080 sub esp, 0x0C
    LoadSS(c, 0, R32(0x922EB8u));  // 00569083 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921E54u);  // 0056908B mov eax, [0x00921E54]
    ua = c.eax;
    W32(c.esp, c.xmm[0].u[0]);  // 00569092 movss [esp], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00569097 movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0056909D movss [esp+0x08], xmm0
    if (ua != 0) {  // 005690A3 jz 0x005690AA
        c.eax = c.eax + 0x4u;  // 005690A5 add eax, 0x04
        goto loc_005690AC;  // 005690A8 jmp 0x005690AC
    }
    c.eax = 0u;  // 005690AA xor eax, eax
loc_005690AC:
    c.eax = R32(c.eax);  // 005690AC mov eax, [eax]
    Push(c, 0x25C2CCF0u);  // 005690AE push 0x25C2CCF0
    Push(c, c.eax);  // 005690B3 push eax
    CallAt(c, R32(0x922188u), 0x005690BA);  // 005690B4 call [0x00922188]
    c.eax = R32(c.esp + 0x20u);  // 005690BA mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 005690BE mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 005690C2 mov edx, [esp+0x28]
    W32(c.esp + 0x8u, c.eax);  // 005690C6 mov [esp+0x08], eax
    c.eax = R32(c.esp + 0x1Cu);  // 005690CA mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 005690CE add esp, 0x08
    c.eax = c.eax - 1u;  // 005690D1 dec eax
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x4u, c.ecx);  // 005690D5 mov [esp+0x04], ecx
    W32(c.esp + 0x8u, c.edx);  // 005690D9 mov [esp+0x08], edx
    if (ua > ub) goto loc_005691BD;  // 005690DD jnbe 0x005691BD
    switch (R32(c.eax * 4 + 0x5691C4u)) {  // 005690E3 jmp [eax*4+0x5691C4]
    case 0x5690EAu: goto loc_005690EA;
    case 0x569115u: goto loc_00569115;
    case 0x569140u: goto loc_00569140;
    case 0x56916Bu: goto loc_0056916B;
    case 0x569196u: goto loc_00569196;
    default: return Jump(c, R32(c.eax * 4 + 0x5691C4u));
    }
loc_005690EA:
    Push(c, 0x43800000u);  // 005690EA push 0x43800000
    c.eax = c.esp + 0x4u;  // 005690EF lea eax, [esp+0x04]
    Push(c, c.eax);  // 005690F3 push eax
    Push(c, 0x3D4CCCCDu);  // 005690F4 push 0x3D4CCCCD
    Push(c, 0x3D4CCCCDu);  // 005690F9 push 0x3D4CCCCD
    CallAt(c, R32(0x922444u), 0x00569104);  // 005690FE call [0x00922444]
    Push(c, 0x3D4CCCCDu);  // 00569104 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0056910E);  // 00569109 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0056910E add esp, 0x14
    c.esp = c.esp + 0xCu;  // 00569111 add esp, 0x0C
    return Ret(c);  // 00569114 ret
loc_00569115:
    Push(c, 0x44000000u);  // 00569115 push 0x44000000
    c.ecx = c.esp + 0x4u;  // 0056911A lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0056911E push ecx
    Push(c, 0x3DCCCCCDu);  // 0056911F push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 00569124 push 0x3DCCCCCD
    CallAt(c, R32(0x922444u), 0x0056912F);  // 00569129 call [0x00922444]
    Push(c, 0x3DCCCCCDu);  // 0056912F push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00569139);  // 00569134 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00569139 add esp, 0x14
    c.esp = c.esp + 0xCu;  // 0056913C add esp, 0x0C
    return Ret(c);  // 0056913F ret
loc_00569140:
    Push(c, 0x44800000u);  // 00569140 push 0x44800000
    c.edx = c.esp + 0x4u;  // 00569145 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00569149 push edx
    Push(c, 0x3E19999Au);  // 0056914A push 0x3E19999A
    Push(c, 0x3E19999Au);  // 0056914F push 0x3E19999A
    CallAt(c, R32(0x922444u), 0x0056915A);  // 00569154 call [0x00922444]
    Push(c, 0x3E19999Au);  // 0056915A push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x00569164);  // 0056915F call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00569164 add esp, 0x14
    c.esp = c.esp + 0xCu;  // 00569167 add esp, 0x0C
    return Ret(c);  // 0056916A ret
loc_0056916B:
    Push(c, 0x44A00000u);  // 0056916B push 0x44A00000
    c.eax = c.esp + 0x4u;  // 00569170 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00569174 push eax
    Push(c, 0x3E4CCCCDu);  // 00569175 push 0x3E4CCCCD
    Push(c, 0x3E4CCCCDu);  // 0056917A push 0x3E4CCCCD
    CallAt(c, R32(0x922444u), 0x00569185);  // 0056917F call [0x00922444]
    Push(c, 0x3E4CCCCDu);  // 00569185 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0056918F);  // 0056918A call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0056918F add esp, 0x14
    c.esp = c.esp + 0xCu;  // 00569192 add esp, 0x0C
    return Ret(c);  // 00569195 ret
loc_00569196:
    Push(c, 0x44BF8000u);  // 00569196 push 0x44BF8000
    c.ecx = c.esp + 0x4u;  // 0056919B lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0056919F push ecx
    Push(c, 0x3E800000u);  // 005691A0 push 0x3E800000
    Push(c, 0x3E800000u);  // 005691A5 push 0x3E800000
    CallAt(c, R32(0x922444u), 0x005691B0);  // 005691AA call [0x00922444]
    Push(c, 0x3E800000u);  // 005691B0 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x005691BA);  // 005691B5 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 005691BA add esp, 0x14
loc_005691BD:
    c.esp = c.esp + 0xCu;  // 005691BD add esp, 0x0C
    return Ret(c);  // 005691C0 ret
}

// BroLvl_liberator_GetDirectionNodes_WaitFramesLoop_569B80 (00569B80): a piece of BroLvl_liberator_GetDirectionNodes (+0x160); calls Scr_WaitFrames, ScrString_FromFloat, ScriptString_Release; the script interface's 0x922188, 0x922B20, 0x922268; a loop; an SEH frame
void BroLvl_liberator_GetDirectionNodes_WaitFramesLoop_569B80(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00569B80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00569B86 push 0xFFFFFFFF
    Push(c, 0x34C1BCu);  // 00569B88 push 0x34C1BC
    Push(c, c.eax);  // 00569B8D push eax
    W32(c.fs_base, c.esp);  // 00569B8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00569B95 sub esp, 0x34
    Push(c, c.esi);  // 00569B98 push esi
    c.esi = R32(c.esp + 0x48u);  // 00569B99 mov esi, [esp+0x48]
    Push(c, 0x6730AE8u);  // 00569B9D push 0x6730AE8
    Push(c, c.esi);  // 00569BA2 push esi
    CallAt(c, R32(0x922188u), 0x00569BA9);  // 00569BA3 call [0x00922188]
    Push(c, 0x485DE552u);  // 00569BA9 push 0x485DE552
    Push(c, c.esi);  // 00569BAE push esi
    CallAt(c, R32(0x922188u), 0x00569BB5);  // 00569BAF call [0x00922188]
    Push(c, 0x8C6E48C1u);  // 00569BB5 push 0x8C6E48C1
    Push(c, c.esi);  // 00569BBA push esi
    CallAt(c, R32(0x922188u), 0x00569BC1);  // 00569BBB call [0x00922188]
    Push(c, 0xE1764D54u);  // 00569BC1 push 0xE1764D54
    Push(c, c.esi);  // 00569BC6 push esi
    CallAt(c, R32(0x922188u), 0x00569BCD);  // 00569BC7 call [0x00922188]
    c.eax = R32(0x921E54u);  // 00569BCD mov eax, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0xB68u)));  // 00569BD2 mov al, byte ptr [eax+0xB68]
    c.esp = c.esp + 0x20u;  // 00569BD8 add esp, 0x20
    if ((c.eax & 0xFF) == 0) goto loc_00569C6B;  // 00569BDD jz 0x00569C6B
loc_00569BE3:
    Push(c, 0x0u);  // 00569BE3 push 0x00
    CallAt(c, 0x0011E540, 0x00569BEA);  // 00569BE5 call 0x0011E540
    c.ecx = R32(0x921E68u);  // 00569BEA mov ecx, [0x00921E68]
    Push(c, c.ecx);  // 00569BF0 push ecx
    c.edx = c.esp + 0x28u;  // 00569BF1 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00569BF5 push edx
    CallAt(c, R32(0x922B20u), 0x00569BFC);  // 00569BF6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00569BFC mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 00569BFE mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 00569C02 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 00569C05 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 00569C09 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 00569C0C lea ecx, [esp+0x38]
    Push(c, c.esi);  // 00569C10 push esi
    Push(c, c.ecx);  // 00569C11 push ecx
    W32(c.esp + 0x24u, c.eax);  // 00569C12 mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x00569C1C);  // 00569C16 call [0x00922B20]
    c.edx = R32(c.eax);  // 00569C1C mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00569C1E mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00569C22 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00569C25 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00569C29 mov edx, [eax+0x08]
    c.eax = c.esp + 0x1Cu;  // 00569C2C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00569C30 push eax
    c.ecx = c.esp + 0x2Cu;  // 00569C31 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00569C35 push ecx
    W32(c.esp + 0x38u, c.edx);  // 00569C36 mov [esp+0x38], edx
    CallAt(c, R32(0x922268u), 0x00569C40);  // 00569C3A call [0x00922268]
    FstpF(c, c.esp + 0x64u);  // 00569C40 fstp [esp+0x64]
    c.edx = R32(c.esp + 0x64u);  // 00569C44 mov edx, [esp+0x64]
    c.esp = c.esp + 0x1Cu;  // 00569C48 add esp, 0x1C
    Push(c, c.edx);  // 00569C4B push edx
    c.ecx = c.esp + 0x8u;  // 00569C4C lea ecx, [esp+0x08]
    CallAt(c, 0x0011DFF0, 0x00569C55);  // 00569C50 call 0x0011DFF0
    c.ecx = c.esp + 0x4u;  // 00569C55 lea ecx, [esp+0x04]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00569C59 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00569C66);  // 00569C61 call 0x0011D640
    goto loc_00569BE3;  // 00569C66 jmp 0x00569BE3
loc_00569C6B:
    c.ecx = R32(c.esp + 0x38u);  // 00569C6B mov ecx, [esp+0x38]
    W32(c.fs_base, c.ecx);  // 00569C6F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00569C76 pop esi
    c.esp = c.esp + 0x40u;  // 00569C77 add esp, 0x40
    return Ret(c);  // 00569C7A ret
}

// BroLvl_liberator_WaitTillLoop_56A370 (0056A370): calls Scr_WaitTill; the script interface's 0x922188, 0x922BA0, 0x922B20, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitTillLoop_56A370(X86Context& c) {
    c.esp = c.esp - 0x60u;  // 0056A370 sub esp, 0x60
    Push(c, c.ebx);  // 0056A373 push ebx
    Push(c, c.ebp);  // 0056A374 push ebp
    Push(c, c.esi);  // 0056A375 push esi
    c.esi = R32(c.esp + 0x70u);  // 0056A376 mov esi, [esp+0x70]
    Push(c, c.edi);  // 0056A37A push edi
    Push(c, 0x6730AE8u);  // 0056A37B push 0x6730AE8
    Push(c, c.esi);  // 0056A380 push esi
    CallAt(c, R32(0x922188u), 0x0056A387);  // 0056A381 call [0x00922188]
    c.ebx = 0x6A3BCC1u;  // 0056A387 mov ebx, 0x6A3BCC1
    c.ebp = 0xE8AB817Cu;  // 0056A38C mov ebp, 0xE8AB817C
loc_0056A391:
    c.edi = R32(0x8C9104u);  // 0056A391 mov edi, [0x008C9104]
    c.esp = c.esp + 0x8u;  // 0056A397 add esp, 0x08
    c.eax = c.esp + 0x40u;  // 0056A39A lea eax, [esp+0x40]
    Push(c, c.esi);  // 0056A39E push esi
    Push(c, c.eax);  // 0056A39F push eax
    CallAt(c, R32(0x922BA0u), 0x0056A3A6);  // 0056A3A0 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056A3A6 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 0056A3A8 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 0056A3AC mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 0056A3AF mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 0056A3B3 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 0056A3B6 lea ecx, [esp+0x54]
    Push(c, c.esi);  // 0056A3BA push esi
    Push(c, c.ecx);  // 0056A3BB push ecx
    W32(c.esp + 0x28u, c.eax);  // 0056A3BC mov [esp+0x28], eax
    CallAt(c, R32(0x922B20u), 0x0056A3C6);  // 0056A3C0 call [0x00922B20]
    c.edx = R32(c.eax);  // 0056A3C6 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0056A3C8 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0056A3CC mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0056A3CF mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0056A3D3 mov edx, [eax+0x08]
    Push(c, c.edi);  // 0056A3D6 push edi
    c.eax = c.esp + 0x24u;  // 0056A3D7 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0056A3DB push eax
    c.ecx = c.esp + 0x34u;  // 0056A3DC lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0056A3E0 push ecx
    Push(c, 0x6A3BCC1u);  // 0056A3E1 push 0x6A3BCC1
    Push(c, c.esi);  // 0056A3E6 push esi
    W32(c.esp + 0x48u, c.edx);  // 0056A3E7 mov [esp+0x48], edx
    CallAt(c, R32(0x9224C0u), 0x0056A3F1);  // 0056A3EB call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0056A3F1 add esp, 0x24
    Push(c, c.ebx);  // 0056A3F4 push ebx
    Push(c, c.ecx);  // 0056A3F5 push ecx
    c.eax = c.esp;  // 0056A3F6 mov eax, esp
    W32(c.eax, c.esi);  // 0056A3F8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056A3FF);  // 0056A3FA call 0x0011E570
    c.edi = R32(0x8C9110u);  // 0056A3FF mov edi, [0x008C9110]
    c.edx = c.esp + 0x60u;  // 0056A405 lea edx, [esp+0x60]
    Push(c, c.esi);  // 0056A409 push esi
    Push(c, c.edx);  // 0056A40A push edx
    CallAt(c, R32(0x922BA0u), 0x0056A411);  // 0056A40B call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056A411 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0056A413 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0056A417 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 0056A41A mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0056A41E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x74u;  // 0056A421 lea ecx, [esp+0x74]
    Push(c, c.esi);  // 0056A425 push esi
    Push(c, c.ecx);  // 0056A426 push ecx
    W32(c.esp + 0x48u, c.eax);  // 0056A427 mov [esp+0x48], eax
    CallAt(c, R32(0x922B20u), 0x0056A431);  // 0056A42B call [0x00922B20]
    c.edx = R32(c.eax);  // 0056A431 mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 0056A433 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0056A437 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 0056A43A mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 0056A43E mov edx, [eax+0x08]
    Push(c, c.edi);  // 0056A441 push edi
    c.eax = c.esp + 0x44u;  // 0056A442 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0056A446 push eax
    c.ecx = c.esp + 0x54u;  // 0056A447 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0056A44B push ecx
    Push(c, 0xE8AB817Cu);  // 0056A44C push 0xE8AB817C
    Push(c, c.esi);  // 0056A451 push esi
    W32(c.esp + 0x68u, c.edx);  // 0056A452 mov [esp+0x68], edx
    CallAt(c, R32(0x9224C0u), 0x0056A45C);  // 0056A456 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0056A45C add esp, 0x2C
    Push(c, c.ebp);  // 0056A45F push ebp
    Push(c, c.ecx);  // 0056A460 push ecx
    c.eax = c.esp;  // 0056A461 mov eax, esp
    W32(c.eax, c.esi);  // 0056A463 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056A46A);  // 0056A465 call 0x0011E570
    goto loc_0056A391;  // 0056A46A jmp 0x0056A391
}

// BroLvl_liberator_WaitTill_5739C0 (005739C0): calls Scr_WaitTill, Scr_AddThreadImport; the script interface's 0x922188, 0x9221A4, 0x922BA0, 0x922B20, 0x9224C0
void BroLvl_liberator_WaitTill_5739C0(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 005739C0 sub esp, 0x30
    Push(c, c.esi);  // 005739C3 push esi
    c.esi = R32(c.esp + 0x38u);  // 005739C4 mov esi, [esp+0x38]
    Push(c, c.edi);  // 005739C8 push edi
    Push(c, 0x6730AE8u);  // 005739C9 push 0x6730AE8
    Push(c, c.esi);  // 005739CE push esi
    CallAt(c, R32(0x922188u), 0x005739D5);  // 005739CF call [0x00922188]
    c.eax = R32(0x921E54u);  // 005739D5 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005739DA add esp, 0x08
    if (c.eax != 0) {  // 005739DF jz 0x005739E6
        c.ecx = c.eax + 0x4u;  // 005739E1 lea ecx, [eax+0x04]
        goto loc_005739E8;  // 005739E4 jmp 0x005739E8
    }
    c.ecx = 0u;  // 005739E6 xor ecx, ecx
loc_005739E8:
    c.eax = 0xEC44BF14u;  // 005739E8 mov eax, 0xEC44BF14
    Push(c, c.eax);  // 005739ED push eax
    Push(c, c.ecx);  // 005739EE push ecx
    c.ecx = R32(c.ecx);  // 005739EF mov ecx, [ecx]
    c.eax = c.esp;  // 005739F1 mov eax, esp
    W32(c.eax, c.ecx);  // 005739F3 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005739FA);  // 005739F5 call 0x0011E570
    Push(c, 0x25C145F6u);  // 005739FA push 0x25C145F6
    Push(c, c.esi);  // 005739FF push esi
    CallAt(c, R32(0x9221A4u), 0x00573A06);  // 00573A00 call [0x009221A4]
    c.edi = R32(0x8C9158u);  // 00573A06 mov edi, [0x008C9158]
    c.edx = c.esp + 0x30u;  // 00573A0C lea edx, [esp+0x30]
    Push(c, c.esi);  // 00573A10 push esi
    Push(c, c.edx);  // 00573A11 push edx
    CallAt(c, R32(0x922BA0u), 0x00573A18);  // 00573A12 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00573A18 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00573A1A mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00573A1E mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00573A21 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00573A25 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 00573A28 lea ecx, [esp+0x44]
    Push(c, c.esi);  // 00573A2C push esi
    Push(c, c.ecx);  // 00573A2D push ecx
    W32(c.esp + 0x30u, c.eax);  // 00573A2E mov [esp+0x30], eax
    CallAt(c, R32(0x922B20u), 0x00573A38);  // 00573A32 call [0x00922B20]
    c.edx = R32(c.eax);  // 00573A38 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 00573A3A mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 00573A3E mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 00573A41 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 00573A45 mov edx, [eax+0x08]
    Push(c, c.edi);  // 00573A48 push edi
    c.eax = c.esp + 0x2Cu;  // 00573A49 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00573A4D push eax
    c.ecx = c.esp + 0x3Cu;  // 00573A4E lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00573A52 push ecx
    Push(c, 0x7713D01u);  // 00573A53 push 0x7713D01
    Push(c, c.esi);  // 00573A58 push esi
    W32(c.esp + 0x50u, c.edx);  // 00573A59 mov [esp+0x50], edx
    CallAt(c, R32(0x9224C0u), 0x00573A63);  // 00573A5D call [0x009224C0]
    c.esp = c.esp + 0x34u;  // 00573A63 add esp, 0x34
    c.eax = 0x7713D01u;  // 00573A66 mov eax, 0x7713D01
    Push(c, c.eax);  // 00573A6B push eax
    Push(c, c.ecx);  // 00573A6C push ecx
    c.eax = c.esp;  // 00573A6D mov eax, esp
    W32(c.eax, c.esi);  // 00573A6F mov [eax], esi
    CallAt(c, 0x0011E570, 0x00573A76);  // 00573A71 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00573A76 add esp, 0x04
    c.eax = c.esp;  // 00573A79 mov eax, esp
    Push(c, 0x57E9D0u);  // 00573A7B push 0x57E9D0
    Push(c, 0x0u);  // 00573A80 push 0x00
    Push(c, 0x0u);  // 00573A82 push 0x00
    Push(c, 0x0u);  // 00573A84 push 0x00
    Push(c, 0x0u);  // 00573A86 push 0x00
    W32(c.eax, c.esi);  // 00573A88 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00573A8F);  // 00573A8A call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00573A8F add esp, 0x18
    c.edi = Pop(c);  // 00573A92 pop edi
    c.esi = Pop(c);  // 00573A93 pop esi
    c.esp = c.esp + 0x30u;  // 00573A94 add esp, 0x30
    return Ret(c);  // 00573A97 ret
}

// BroLvl_liberator_Scr_StartThread_ent_LIBEATOR_WaitTill_5753D0 (005753D0): the texts stand; calls ScriptString_FromRep, Scr_WaitTill, ScriptString_Equals, Scr_WaitFrames, ScriptString_Release; the script interface's 0x922600, 0x922820, 0x922824, 0x922928, 0x92216C; an SEH frame
void BroLvl_liberator_Scr_StartThread_ent_LIBEATOR_WaitTill_5753D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005753D0 push 0xFFFFFFFF
    Push(c, 0x34C6F5u);  // 005753D2 push 0x34C6F5
    c.eax = R32(c.fs_base);  // 005753D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005753DD push eax
    W32(c.fs_base, c.esp);  // 005753DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005753E5 sub esp, 0x08
    Push(c, c.esi);  // 005753E8 push esi
    Push(c, 0x0u);  // 005753E9 push 0x00
    c.ecx = c.esp + 0x8u;  // 005753EB lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x005753F4);  // 005753EF call 0x0011D5D0
    c.esi = R32(c.esp + 0x1Cu);  // 005753F4 mov esi, [esp+0x1C]
    c.eax = 0xE2A210CFu;  // 005753F8 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005753FD push eax
    Push(c, c.ecx);  // 005753FE push ecx
    c.eax = c.esp;  // 005753FF mov eax, esp
    W32(c.esp + 0x1Cu, 0x0u);  // 00575401 mov dword ptr [esp+0x1C], 0x00
    W32(c.esp + 0x10u, c.esp);  // 00575409 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0057540D mov [eax], esi
    CallAt(c, 0x0011E570, 0x00575414);  // 0057540F call 0x0011E570
    c.ecx = R32(0x921E68u);  // 00575414 mov ecx, [0x00921E68]
    c.eax = c.esp + 0xCu;  // 0057541A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0057541E push eax
    Push(c, c.ecx);  // 0057541F push ecx
    CallAt(c, R32(0x922600u), 0x00575426);  // 00575420 call [0x00922600]
    c.edx = c.esp + 0x14u;  // 00575426 lea edx, [esp+0x14]
    Push(c, 0x83680Cu);  // 0057542A push 0x83680C
    Push(c, c.edx);  // 0057542F push edx
    CallAt(c, 0x0011D7C0, 0x00575435);  // 00575430 call 0x0011D7C0
    c.esp = c.esp + 0x18u;  // 00575435 add esp, 0x18
    if ((c.eax & 0xFF) == 0) {  // 0057543A jnz 0x0057545C
        c.eax = R32(0x921E68u);  // 0057543C mov eax, [0x00921E68]
        Push(c, 0x1u);  // 00575441 push 0x01
        Push(c, c.eax);  // 00575443 push eax
        CallAt(c, R32(0x922820u), 0x0057544A);  // 00575444 call [0x00922820]
        c.ecx = R32(0x921E68u);  // 0057544A mov ecx, [0x00921E68]
        Push(c, 0x0u);  // 00575450 push 0x00
        Push(c, c.ecx);  // 00575452 push ecx
        CallAt(c, R32(0x922824u), 0x00575459);  // 00575453 call [0x00922824]
        c.esp = c.esp + 0x10u;  // 00575459 add esp, 0x10
    }
    Push(c, 0x0u);  // 0057545C push 0x00
    CallAt(c, 0x0011E540, 0x00575463);  // 0057545E call 0x0011E540
    c.edx = R32(0x921E68u);  // 00575463 mov edx, [0x00921E68]
    Push(c, 0x1u);  // 00575469 push 0x01
    Push(c, c.edx);  // 0057546B push edx
    CallAt(c, R32(0x922824u), 0x00575472);  // 0057546C call [0x00922824]
    Push(c, 0xCu);  // 00575472 push 0x0C
    CallAt(c, R32(0x922928u), 0x0057547A);  // 00575474 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0057547A add esp, 0x10
    if (c.eax != 0) {  // 0057547F jz 0x00575493
        W32(c.eax, 0x7F5BA0u);  // 00575481 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5753D0u);  // 00575487 mov dword ptr [eax+0x04], 0x5753D0
        W32(c.eax + 0x8u, c.esi);  // 0057548E mov [eax+0x08], esi
        goto loc_00575495;  // 00575491 jmp 0x00575495
    }
    c.eax = 0u;  // 00575493 xor eax, eax
loc_00575495:
    Push(c, 0x0u);  // 00575495 push 0x00
    Push(c, c.eax);  // 00575497 push eax
    Push(c, c.esi);  // 00575498 push esi
    Push(c, 0x0u);  // 00575499 push 0x00
    Push(c, 0x0u);  // 0057549B push 0x00
    Push(c, 0x0u);  // 0057549D push 0x00
    CallAt(c, R32(0x92216Cu), 0x005754A5);  // 0057549F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005754A5 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 005754A8 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005754AC mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005754B9);  // 005754B4 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005754B9 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005754BD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005754C4 pop esi
    c.esp = c.esp + 0x14u;  // 005754C5 add esp, 0x14
    return Ret(c);  // 005754C8 ret
}

// BroLvl_liberator_Scr_StartThread_ent_LIBEATOR_WaitFramesLoop_575650 (00575650): a piece of Scr_StartThread_ent_LIBEATOR (+0x280); calls Scr_WaitFrames, DynArray_Resize, Scr_AddThreadImport; the script interface's 0x922588, 0x922564, 0x922568, 0x9221A4; a loop
void BroLvl_liberator_Scr_StartThread_ent_LIBEATOR_WaitFramesLoop_575650(X86Context& c) {
    c.eax = R32(0x921E54u);  // 00575650 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xD7Cu);  // 00575655 mov eax, [eax+0xD7C]
    Push(c, c.esi);  // 0057565B push esi
    Push(c, c.edi);  // 0057565C push edi
    Push(c, c.eax);  // 0057565D push eax
    CallAt(c, R32(0x922588u), 0x00575664);  // 0057565E call [0x00922588]
    c.ecx = R32(0x921E68u);  // 00575664 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 0057566A add esp, 0x04
    if (c.eax != c.ecx) goto loc_00575698;  // 0057566F jnz 0x00575698
loc_00575671:
    Push(c, 0x0u);  // 00575671 push 0x00
    CallAt(c, 0x0011E540, 0x00575678);  // 00575673 call 0x0011E540
    c.ecx = R32(0x921E54u);  // 00575678 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xD7Cu);  // 0057567E mov eax, [ecx+0xD7C]
    Push(c, c.eax);  // 00575684 push eax
    CallAt(c, R32(0x922588u), 0x0057568B);  // 00575685 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0057568B mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 00575691 add esp, 0x08
    if (c.eax == c.ecx) goto loc_00575671;  // 00575696 jz 0x00575671
loc_00575698:
    c.edx = R32(0x921E54u);  // 00575698 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA7Cu);  // 0057569E mov eax, [edx+0xA7C]
    Push(c, c.eax);  // 005756A4 push eax
    CallAt(c, R32(0x922564u), 0x005756AB);  // 005756A5 call [0x00922564]
    c.ecx = R32(0x921E54u);  // 005756AB mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD7Cu);  // 005756B1 mov edx, [ecx+0xD7C]
    Push(c, c.edx);  // 005756B7 push edx
    CallAt(c, R32(0x922568u), 0x005756BE);  // 005756B8 call [0x00922568]
    c.esp = c.esp + 0x8u;  // 005756BE add esp, 0x08
    c.esi = 0x4u;  // 005756C1 mov esi, 0x04
    goto loc_005756D0;  // 005756C6 jmp 0x005756D0
loc_005756D0:
    c.edi = R32(0x921E54u);  // 005756D0 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 005756D6 mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 005756DC add edi, 0xAE0
    if (c.esi < c.eax) {  // 005756E4 jnb 0x005756ED
        c.eax = R32(c.edi);  // 005756E6 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005756E8 lea eax, [eax+esi*4]
        goto loc_00575701;  // 005756EB jmp 0x00575701
    }
    c.eax = c.esi + 0x1u;  // 005756ED lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005756F0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005756F3 push ecx
    Push(c, c.eax);  // 005756F4 push eax
    c.ecx = c.edi;  // 005756F5 mov ecx, edi
    CallAt(c, 0x00015A90, 0x005756FC);  // 005756F7 call 0x00015A90
    c.edx = R32(c.edi);  // 005756FC mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005756FE lea eax, [edx+esi*4]
loc_00575701:
    c.eax = R32(c.eax);  // 00575701 mov eax, [eax]
    Push(c, c.eax);  // 00575703 push eax
    CallAt(c, R32(0x922564u), 0x0057570A);  // 00575704 call [0x00922564]
    c.esp = c.esp + 0x4u;  // 0057570A add esp, 0x04
    c.esi = c.esi + 1u;  // 0057570D inc esi
    if (int32_t(c.esi) < int32_t(0xDu)) goto loc_005756D0;  // 00575711 jl 0x005756D0
    c.eax = R32(0x921E54u);  // 00575713 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0057571A jz 0x00575721
        c.eax = c.eax + 0x4u;  // 0057571C add eax, 0x04
        goto loc_00575723;  // 0057571F jmp 0x00575723
    }
    c.eax = 0u;  // 00575721 xor eax, eax
loc_00575723:
    c.ecx = R32(c.eax);  // 00575723 mov ecx, [eax]
    Push(c, 0x418CF5Eu);  // 00575725 push 0x418CF5E
    Push(c, c.ecx);  // 0057572A push ecx
    CallAt(c, R32(0x9221A4u), 0x00575731);  // 0057572B call [0x009221A4]
    c.eax = R32(0x921E54u);  // 00575731 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00575736 add esp, 0x08
    if (c.eax != 0) {  // 0057573B jz 0x00575742
        c.eax = c.eax + 0x4u;  // 0057573D add eax, 0x04
        goto loc_00575744;  // 00575740 jmp 0x00575744
    }
    c.eax = 0u;  // 00575742 xor eax, eax
loc_00575744:
    c.edx = R32(c.eax);  // 00575744 mov edx, [eax]
    Push(c, c.ecx);  // 00575746 push ecx
    c.ecx = c.esp;  // 00575747 mov ecx, esp
    Push(c, 0x582480u);  // 00575749 push 0x582480
    Push(c, 0x0u);  // 0057574E push 0x00
    Push(c, 0x0u);  // 00575750 push 0x00
    Push(c, 0x0u);  // 00575752 push 0x00
    Push(c, 0x0u);  // 00575754 push 0x00
    W32(c.ecx, c.edx);  // 00575756 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0057575D);  // 00575758 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0057575D add esp, 0x18
    c.edi = Pop(c);  // 00575760 pop edi
    c.esi = Pop(c);  // 00575761 pop esi
    return Ret(c);  // 00575762 ret
}

// BroLvl_liberator_SetupShipsAndTurrets_WaitFramesLoop_57EC40 (0057EC40): a piece of BroLvl_liberator_SetupShipsAndTurrets (+0x1720); calls DynArray_Resize, Scr_WaitFrames; the script interface's 0x922188, 0x922B20, 0x922268, 0x9221A4; a loop
void BroLvl_liberator_SetupShipsAndTurrets_WaitFramesLoop_57EC40(X86Context& c) {
    double da = 0, db = 0;
    c.eax = R32(c.esp + 0x4u);  // 0057EC40 mov eax, [esp+0x04]
    c.esp = c.esp - 0x30u;  // 0057EC44 sub esp, 0x30
    Push(c, c.esi);  // 0057EC47 push esi
    Push(c, 0x6730AE8u);  // 0057EC48 push 0x6730AE8
    Push(c, c.eax);  // 0057EC4D push eax
    CallAt(c, R32(0x922188u), 0x0057EC54);  // 0057EC4E call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0057EC54 add esp, 0x08
    goto loc_0057EC60;  // 0057EC57 jmp 0x0057EC60
loc_0057EC60:
    c.esi = R32(0x921E54u);  // 0057EC60 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057EC66 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057EC6C add esi, 0xCFC
    if (c.eax <= 0x2u) {  // 0057EC75 jnbe 0x0057EC82
        Push(c, 0x6u);  // 0057EC77 push 0x06
        Push(c, 0x3u);  // 0057EC79 push 0x03
        c.ecx = c.esi;  // 0057EC7B mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057EC82);  // 0057EC7D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057EC82 mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 0057EC84 mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 0057EC87 add eax, 0x08
    Push(c, c.ecx);  // 0057EC8A push ecx
    c.edx = c.esp + 0x20u;  // 0057EC8B lea edx, [esp+0x20]
    Push(c, c.edx);  // 0057EC8F push edx
    CallAt(c, R32(0x922B20u), 0x0057EC96);  // 0057EC90 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057EC96 mov ecx, [eax]
    W32(c.esp + 0xCu, c.ecx);  // 0057EC98 mov [esp+0x0C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0057EC9C mov edx, [eax+0x04]
    c.ecx = R32(0x921E68u);  // 0057EC9F mov ecx, [0x00921E68]
    W32(c.esp + 0x10u, c.edx);  // 0057ECA5 mov [esp+0x10], edx
    c.eax = R32(c.eax + 0x8u);  // 0057ECA9 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0057ECAC push ecx
    c.edx = c.esp + 0x34u;  // 0057ECAD lea edx, [esp+0x34]
    Push(c, c.edx);  // 0057ECB1 push edx
    W32(c.esp + 0x1Cu, c.eax);  // 0057ECB2 mov [esp+0x1C], eax
    CallAt(c, R32(0x922B20u), 0x0057ECBC);  // 0057ECB6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057ECBC mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 0057ECBE mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0057ECC2 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0057ECC5 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0057ECC9 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x14u;  // 0057ECCC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0057ECD0 push ecx
    c.edx = c.esp + 0x24u;  // 0057ECD1 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0057ECD5 push edx
    W32(c.esp + 0x30u, c.eax);  // 0057ECD6 mov [esp+0x30], eax
    CallAt(c, R32(0x922268u), 0x0057ECE0);  // 0057ECDA call [0x00922268]
    x87_push(c, double(F(0x805F34u)));  // 0057ECE0 fld [0x00805F34]
    c.esp = c.esp + 0x18u;  // 0057ECE6 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0057ECE9 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057ECEB fstp st0
    if (da > db) {  // 0057ECED jbe 0x0057ECF6
        c.eax = 0x1u;  // 0057ECEF mov eax, 0x01
        goto loc_0057ECF8;  // 0057ECF4 jmp 0x0057ECF8
    }
    c.eax = 0u;  // 0057ECF6 xor eax, eax
loc_0057ECF8:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0057ECF8 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0057ED03 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0057ED07 jp 0x0057ED18
        Push(c, 0x0u);  // 0057ED09 push 0x00
        CallAt(c, 0x0011E540, 0x0057ED10);  // 0057ED0B call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0057ED10 add esp, 0x04
        goto loc_0057EC60;  // 0057ED13 jmp 0x0057EC60
    }
    c.eax = R32(0x921E54u);  // 0057ED18 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0057ED1F jz 0x0057ED26
        c.eax = c.eax + 0x4u;  // 0057ED21 add eax, 0x04
        goto loc_0057ED28;  // 0057ED24 jmp 0x0057ED28
    }
    c.eax = 0u;  // 0057ED26 xor eax, eax
loc_0057ED28:
    c.eax = R32(c.eax);  // 0057ED28 mov eax, [eax]
    Push(c, 0xEC44BF14u);  // 0057ED2A push 0xEC44BF14
    Push(c, c.eax);  // 0057ED2F push eax
    CallAt(c, R32(0x9221A4u), 0x0057ED36);  // 0057ED30 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0057ED36 add esp, 0x08
    c.esi = Pop(c);  // 0057ED39 pop esi
    c.esp = c.esp + 0x30u;  // 0057ED3A add esp, 0x30
    return Ret(c);  // 0057ED3D ret
}

// BroLvl_liberator_SetupShipsAndTurrets_WaitFramesLoop_57EC59 (0057EC59): a piece of BroLvl_liberator_SetupShipsAndTurrets (+0x1739); calls DynArray_Resize, Scr_WaitFrames; the script interface's 0x922B20, 0x922268, 0x9221A4; a loop
void BroLvl_liberator_SetupShipsAndTurrets_WaitFramesLoop_57EC59(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp;  // 0057EC59 lea esp, [esp]
loc_0057EC60:
    c.esi = R32(0x921E54u);  // 0057EC60 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057EC66 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057EC6C add esi, 0xCFC
    if (c.eax <= 0x2u) {  // 0057EC75 jnbe 0x0057EC82
        Push(c, 0x6u);  // 0057EC77 push 0x06
        Push(c, 0x3u);  // 0057EC79 push 0x03
        c.ecx = c.esi;  // 0057EC7B mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057EC82);  // 0057EC7D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057EC82 mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 0057EC84 mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 0057EC87 add eax, 0x08
    Push(c, c.ecx);  // 0057EC8A push ecx
    c.edx = c.esp + 0x20u;  // 0057EC8B lea edx, [esp+0x20]
    Push(c, c.edx);  // 0057EC8F push edx
    CallAt(c, R32(0x922B20u), 0x0057EC96);  // 0057EC90 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057EC96 mov ecx, [eax]
    W32(c.esp + 0xCu, c.ecx);  // 0057EC98 mov [esp+0x0C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0057EC9C mov edx, [eax+0x04]
    c.ecx = R32(0x921E68u);  // 0057EC9F mov ecx, [0x00921E68]
    W32(c.esp + 0x10u, c.edx);  // 0057ECA5 mov [esp+0x10], edx
    c.eax = R32(c.eax + 0x8u);  // 0057ECA9 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0057ECAC push ecx
    c.edx = c.esp + 0x34u;  // 0057ECAD lea edx, [esp+0x34]
    Push(c, c.edx);  // 0057ECB1 push edx
    W32(c.esp + 0x1Cu, c.eax);  // 0057ECB2 mov [esp+0x1C], eax
    CallAt(c, R32(0x922B20u), 0x0057ECBC);  // 0057ECB6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057ECBC mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 0057ECBE mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0057ECC2 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0057ECC5 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0057ECC9 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x14u;  // 0057ECCC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0057ECD0 push ecx
    c.edx = c.esp + 0x24u;  // 0057ECD1 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0057ECD5 push edx
    W32(c.esp + 0x30u, c.eax);  // 0057ECD6 mov [esp+0x30], eax
    CallAt(c, R32(0x922268u), 0x0057ECE0);  // 0057ECDA call [0x00922268]
    x87_push(c, double(F(0x805F34u)));  // 0057ECE0 fld [0x00805F34]
    c.esp = c.esp + 0x18u;  // 0057ECE6 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0057ECE9 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057ECEB fstp st0
    if (da > db) {  // 0057ECED jbe 0x0057ECF6
        c.eax = 0x1u;  // 0057ECEF mov eax, 0x01
        goto loc_0057ECF8;  // 0057ECF4 jmp 0x0057ECF8
    }
    c.eax = 0u;  // 0057ECF6 xor eax, eax
loc_0057ECF8:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0057ECF8 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0057ED03 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0057ED07 jp 0x0057ED18
        Push(c, 0x0u);  // 0057ED09 push 0x00
        CallAt(c, 0x0011E540, 0x0057ED10);  // 0057ED0B call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0057ED10 add esp, 0x04
        goto loc_0057EC60;  // 0057ED13 jmp 0x0057EC60
    }
    c.eax = R32(0x921E54u);  // 0057ED18 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0057ED1F jz 0x0057ED26
        c.eax = c.eax + 0x4u;  // 0057ED21 add eax, 0x04
        goto loc_0057ED28;  // 0057ED24 jmp 0x0057ED28
    }
    c.eax = 0u;  // 0057ED26 xor eax, eax
loc_0057ED28:
    c.eax = R32(c.eax);  // 0057ED28 mov eax, [eax]
    Push(c, 0xEC44BF14u);  // 0057ED2A push 0xEC44BF14
    Push(c, c.eax);  // 0057ED2F push eax
    CallAt(c, R32(0x9221A4u), 0x0057ED36);  // 0057ED30 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0057ED36 add esp, 0x08
    c.esi = Pop(c);  // 0057ED39 pop esi
    c.esp = c.esp + 0x30u;  // 0057ED3A add esp, 0x30
    return Ret(c);  // 0057ED3D ret
}

// BroLvl_liberator_WaitTill_5825A0 (005825A0): a piece of FUN_00582220 (+0x380); calls Scr_WaitTill, Scr_AddThreadImport; the script interface's 0x922188, 0x9221A4
void BroLvl_liberator_WaitTill_5825A0(X86Context& c) {
    c.eax = R32(0x921E54u);  // 005825A0 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005825A7 jz 0x005825AE
        c.eax = c.eax + 0x4u;  // 005825A9 add eax, 0x04
        goto loc_005825B0;  // 005825AC jmp 0x005825B0
    }
    c.eax = 0u;  // 005825AE xor eax, eax
loc_005825B0:
    c.eax = R32(c.eax);  // 005825B0 mov eax, [eax]
    Push(c, 0x789C36FFu);  // 005825B2 push 0x789C36FF
    Push(c, c.eax);  // 005825B7 push eax
    CallAt(c, R32(0x922188u), 0x005825BE);  // 005825B8 call [0x00922188]
    c.eax = R32(0x921E54u);  // 005825BE mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA40u);  // 005825C3 mov eax, [eax+0xA40]
    Push(c, 0x6D65A05u);  // 005825C9 push 0x6D65A05
    Push(c, c.eax);  // 005825CE push eax
    CallAt(c, R32(0x922188u), 0x005825D5);  // 005825CF call [0x00922188]
    c.esp = c.esp + 0x10u;  // 005825D5 add esp, 0x10
    c.eax = 0xE2A210CFu;  // 005825D8 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005825DD push eax
    Push(c, c.ecx);  // 005825DE push ecx
    c.ecx = R32(0x921E54u);  // 005825DF mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA40u);  // 005825E5 mov edx, [ecx+0xA40]
    c.eax = c.esp;  // 005825EB mov eax, esp
    W32(c.eax, c.edx);  // 005825ED mov [eax], edx
    CallAt(c, 0x0011E570, 0x005825F4);  // 005825EF call 0x0011E570
    c.eax = R32(0x921E54u);  // 005825F4 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005825F9 add esp, 0x08
    if (c.eax != 0) {  // 005825FE jz 0x00582605
        c.eax = c.eax + 0x4u;  // 00582600 add eax, 0x04
        goto loc_00582607;  // 00582603 jmp 0x00582607
    }
    c.eax = 0u;  // 00582605 xor eax, eax
loc_00582607:
    c.eax = R32(c.eax);  // 00582607 mov eax, [eax]
    Push(c, 0x6A67034u);  // 00582609 push 0x6A67034
    Push(c, c.eax);  // 0058260E push eax
    CallAt(c, R32(0x9221A4u), 0x00582615);  // 0058260F call [0x009221A4]
    c.eax = R32(0x921E54u);  // 00582615 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0058261A add esp, 0x08
    if (c.eax != 0) {  // 0058261F jz 0x00582626
        c.eax = c.eax + 0x4u;  // 00582621 add eax, 0x04
        goto loc_00582628;  // 00582624 jmp 0x00582628
    }
    c.eax = 0u;  // 00582626 xor eax, eax
loc_00582628:
    c.ecx = R32(c.eax);  // 00582628 mov ecx, [eax]
    Push(c, 0xB731ABACu);  // 0058262A push 0xB731ABAC
    Push(c, c.ecx);  // 0058262F push ecx
    CallAt(c, R32(0x9221A4u), 0x00582636);  // 00582630 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 00582636 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0058263B add esp, 0x08
    if (c.eax != 0) {  // 00582640 jz 0x00582647
        c.eax = c.eax + 0x4u;  // 00582642 add eax, 0x04
        goto loc_00582649;  // 00582645 jmp 0x00582649
    }
    c.eax = 0u;  // 00582647 xor eax, eax
loc_00582649:
    c.edx = R32(c.eax);  // 00582649 mov edx, [eax]
    Push(c, c.ecx);  // 0058264B push ecx
    c.ecx = c.esp;  // 0058264C mov ecx, esp
    Push(c, 0x575AE0u);  // 0058264E push 0x575AE0
    Push(c, 0x0u);  // 00582653 push 0x00
    Push(c, 0x0u);  // 00582655 push 0x00
    Push(c, 0x0u);  // 00582657 push 0x00
    Push(c, 0x0u);  // 00582659 push 0x00
    W32(c.ecx, c.edx);  // 0058265B mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00582662);  // 0058265D call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00582662 add esp, 0x18
    return Ret(c);  // 00582665 ret
}

// BroLvl_liberator_WaitLoop_58EBE0 (0058EBE0): a piece of FUN_0058e1a0 (+0xA40); calls BroLvl_liberator_SpawnAllSetFields, FUN_0058dc70, Scr_Wait; the script interface's 0x922214, 0x922230; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitLoop_58EBE0(X86Context& c) {
    c.eax = R32(0x921E54u);  // 0058EBE0 mov eax, [0x00921E54]
    LoadSS(c, 0, R32(0x80568Cu));  // 0058EBE5 movss xmm0, dword ptr [0x0080568C]
    W32(c.eax + 0x888u, 0x4u);  // 0058EBED mov dword ptr [eax+0x888], 0x04
    c.ecx = R32(0x921E54u);  // 0058EBF7 mov ecx, [0x00921E54]
    W32(c.ecx + 0xBB4u, c.xmm[0].u[0]);  // 0058EBFD movss [ecx+0xBB4], xmm0
    c.edx = R32(0x921E54u);  // 0058EC05 mov edx, [0x00921E54]
    LoadSS(c, 0, R32(0x801EF4u));  // 0058EC0B movss xmm0, dword ptr [0x00801EF4]
    Push(c, c.esi);  // 0058EC13 push esi
    Push(c, c.edi);  // 0058EC14 push edi
    c.edi = R32(c.esp + 0xCu);  // 0058EC15 mov edi, [esp+0x0C]
    W32(c.edx + 0xC80u, c.xmm[0].u[0]);  // 0058EC19 movss [edx+0xC80], xmm0
loc_0058EC21:
    c.eax = R32(0x921E54u);  // 0058EC21 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA9Cu);  // 0058EC26 mov ecx, [eax+0xA9C]
    if (int32_t(c.ecx) > 0) {  // 0058EC2E jle 0x0058ECF4
        c.ecx = R32(c.eax + 0xC5Cu);  // 0058EC34 mov ecx, [eax+0xC5C]
        if (int32_t(c.ecx) <= int32_t(R32(c.eax + 0x888u))) {  // 0058EC40 jnle 0x0058ECD3
            Push(c, c.ecx);  // 0058EC46 push ecx
            c.eax = c.esp;  // 0058EC47 mov eax, esp
            W32(c.eax, c.edi);  // 0058EC49 mov [eax], edi
            c.eax = c.esp + 0x10u;  // 0058EC4B lea eax, [esp+0x10]
            Push(c, c.eax);  // 0058EC4F push eax
            CallAt(c, 0x0058DF10, 0x0058EC55);  // 0058EC50 call 0x0058DF10
            c.esi = R32(c.esp + 0x14u);  // 0058EC55 mov esi, [esp+0x14]
            Push(c, c.esi);  // 0058EC59 push esi
            CallAt(c, R32(0x922214u), 0x0058EC60);  // 0058EC5A call [0x00922214]
            c.esp = c.esp + 0xCu;  // 0058EC60 add esp, 0x0C
            if (c.eax != 0) {  // 0058EC65 jz 0x0058ECB2
                c.eax = R32(0x921E54u);  // 0058EC67 mov eax, [0x00921E54]
                W32(c.eax + 0xC5Cu, R32(c.eax + 0xC5Cu) + 1u);  // 0058EC6C inc [eax+0xC5C]
                Push(c, c.ecx);  // 0058EC72 push ecx
                c.eax = c.esp;  // 0058EC73 mov eax, esp
                W32(c.eax, c.esi);  // 0058EC75 mov [eax], esi
                Push(c, c.ecx);  // 0058EC77 push ecx
                c.eax = c.esp;  // 0058EC78 mov eax, esp
                W32(c.eax, c.edi);  // 0058EC7A mov [eax], edi
                CallAt(c, 0x0058DC70, 0x0058EC81);  // 0058EC7C call 0x0058DC70
                c.eax = R32(0x921E54u);  // 0058EC81 mov eax, [0x00921E54]
                c.ecx = R32(c.eax + 0xC5Cu);  // 0058EC86 mov ecx, [eax+0xC5C]
                c.ecx = c.ecx - 1u;  // 0058EC8C dec ecx
                Push(c, 0x3F800000u);  // 0058EC8D push 0x3F800000
                W32(c.eax + 0xC5Cu, c.ecx);  // 0058EC92 mov [eax+0xC5C], ecx
                CallAt(c, R32(0x922230u), 0x0058EC9E);  // 0058EC98 call [0x00922230]
                FstpF(c, c.esp + 0x8u);  // 0058EC9E fstp [esp+0x08]
                c.esp = c.esp + 0x8u;  // 0058ECA2 add esp, 0x08
                CallAt(c, 0x0011E4F0, 0x0058ECAA);  // 0058ECA5 call 0x0011E4F0
                c.esp = c.esp + 0x4u;  // 0058ECAA add esp, 0x04
                goto loc_0058EC21;  // 0058ECAD jmp 0x0058EC21
            }
            Push(c, 0x40000000u);  // 0058ECB2 push 0x40000000
            CallAt(c, R32(0x922230u), 0x0058ECBD);  // 0058ECB7 call [0x00922230]
            { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0058ECBD fadd [0x0083EBA8]
            FstpF(c, c.esp);  // 0058ECC3 fstp [esp]
            CallAt(c, 0x0011E4F0, 0x0058ECCB);  // 0058ECC6 call 0x0011E4F0
            c.esp = c.esp + 0x4u;  // 0058ECCB add esp, 0x04
            goto loc_0058EC21;  // 0058ECCE jmp 0x0058EC21
        }
        Push(c, 0x40000000u);  // 0058ECD3 push 0x40000000
        CallAt(c, R32(0x922230u), 0x0058ECDE);  // 0058ECD8 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EDC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0058ECDE fadd [0x0083EDC8]
        FstpF(c, c.esp);  // 0058ECE4 fstp [esp]
        CallAt(c, 0x0011E4F0, 0x0058ECEC);  // 0058ECE7 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0058ECEC add esp, 0x04
        goto loc_0058EC21;  // 0058ECEF jmp 0x0058EC21
    }
    Push(c, 0x40000000u);  // 0058ECF4 push 0x40000000
    CallAt(c, R32(0x922230u), 0x0058ECFF);  // 0058ECF9 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0058ECFF fadd [0x0083EB20]
    FstpF(c, c.esp);  // 0058ED05 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0058ED0D);  // 0058ED08 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0058ED0D add esp, 0x04
    goto loc_0058EC21;  // 0058ED10 jmp 0x0058EC21
}

// BroLvl_liberator_WaitTill_599960 (00599960): a piece of FUN_00599830 (+0x130); calls Scr_WaitTill, DynArray_Resize, Scr_StartThread_ent_ent_ent_KASSPASS, Scr_WaitFrames; the script interface's 0x9221B4, 0x922188, 0x92238C
void BroLvl_liberator_WaitTill_599960(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E54u);  // 00599960 mov eax, [0x00921E54]
    c.esp = c.esp - 0x8u;  // 00599965 sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0059996A push esi
    if (ua != 0) {  // 0059996B jz 0x00599972
        c.ecx = c.eax + 0x4u;  // 0059996D lea ecx, [eax+0x04]
        goto loc_00599974;  // 00599970 jmp 0x00599974
    }
    c.ecx = 0u;  // 00599972 xor ecx, ecx
loc_00599974:
    c.eax = 0xC7309F8u;  // 00599974 mov eax, 0xC7309F8
    Push(c, c.eax);  // 00599979 push eax
    Push(c, c.ecx);  // 0059997A push ecx
    c.ecx = R32(c.ecx);  // 0059997B mov ecx, [ecx]
    c.eax = c.esp;  // 0059997D mov eax, esp
    W32(c.eax, c.ecx);  // 0059997F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00599986);  // 00599981 call 0x0011E570
    c.eax = R32(0x921E54u);  // 00599986 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xC40u)));  // 0059998B mov cl, byte ptr [eax+0xC40]
    c.esp = c.esp + 0x8u;  // 00599991 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_00599A59;  // 00599996 jnz 0x00599A59
    W8(c.eax + 0xC40u, uint8_t(0x1u));  // 0059999C mov byte ptr [eax+0xC40], 0x01
    c.esi = R32(0x921E54u);  // 005999A3 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005999A9 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005999AF add esi, 0xC94
    ua = c.eax;
    W32(c.esp + 0x4u, 0x9u);  // 005999B7 mov dword ptr [esp+0x04], 0x09
    W32(c.esp + 0x8u, 0x5u);  // 005999BF mov dword ptr [esp+0x08], 0x05
    if (int32_t(ua) == 0) {  // 005999C7 jnbe 0x005999D4
        Push(c, 0x4u);  // 005999C9 push 0x04
        Push(c, 0x1u);  // 005999CB push 0x01
        c.ecx = c.esi;  // 005999CD mov ecx, esi
        CallAt(c, 0x00015A90, 0x005999D4);  // 005999CF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005999D4 mov esi, [esi]
    c.edx = c.esp + 0x4u;  // 005999D6 lea edx, [esp+0x04]
    Push(c, c.edx);  // 005999DA push edx
    c.eax = c.esp + 0xCu;  // 005999DB lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005999DF push eax
    Push(c, c.ecx);  // 005999E0 push ecx
    c.ecx = R32(c.esi);  // 005999E1 mov ecx, [esi]
    c.eax = c.esp;  // 005999E3 mov eax, esp
    Push(c, 0x597C00u);  // 005999E5 push 0x597C00
    Push(c, 0x0u);  // 005999EA push 0x00
    Push(c, 0x0u);  // 005999EC push 0x00
    Push(c, 0x0u);  // 005999EE push 0x00
    Push(c, 0x0u);  // 005999F0 push 0x00
    W32(c.eax, c.ecx);  // 005999F2 mov [eax], ecx
    CallAt(c, 0x0052CBD0, 0x005999F9);  // 005999F4 call 0x0052CBD0
    c.eax = R32(0x921E54u);  // 005999F9 mov eax, [0x00921E54]
    c.esp = c.esp + 0x20u;  // 005999FE add esp, 0x20
    if (c.eax != 0) {  // 00599A03 jz 0x00599A0A
        c.eax = c.eax + 0x4u;  // 00599A05 add eax, 0x04
        goto loc_00599A0C;  // 00599A08 jmp 0x00599A0C
    }
    c.eax = 0u;  // 00599A0A xor eax, eax
loc_00599A0C:
    c.edx = R32(c.eax);  // 00599A0C mov edx, [eax]
    Push(c, 0x1u);  // 00599A0E push 0x01
    Push(c, 0x6DCCBB42u);  // 00599A10 push 0x6DCCBB42
    Push(c, c.edx);  // 00599A15 push edx
    CallAt(c, R32(0x9221B4u), 0x00599A1C);  // 00599A16 call [0x009221B4]
    Push(c, 0x0u);  // 00599A1C push 0x00
    CallAt(c, 0x0011E540, 0x00599A23);  // 00599A1E call 0x0011E540
    c.eax = R32(0x921E54u);  // 00599A23 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 00599A28 add esp, 0x10
    if (c.eax != 0) {  // 00599A2D jz 0x00599A34
        c.eax = c.eax + 0x4u;  // 00599A2F add eax, 0x04
        goto loc_00599A36;  // 00599A32 jmp 0x00599A36
    }
    c.eax = 0u;  // 00599A34 xor eax, eax
loc_00599A36:
    c.eax = R32(c.eax);  // 00599A36 mov eax, [eax]
    Push(c, 0x6DCCBB42u);  // 00599A38 push 0x6DCCBB42
    Push(c, c.eax);  // 00599A3D push eax
    CallAt(c, R32(0x922188u), 0x00599A44);  // 00599A3E call [0x00922188]
    c.eax = R32(0x921E54u);  // 00599A44 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x98Cu);  // 00599A49 mov ecx, [eax+0x98C]
    Push(c, c.ecx);  // 00599A4F push ecx
    CallAt(c, R32(0x92238Cu), 0x00599A56);  // 00599A50 call [0x0092238C]
    c.esp = c.esp + 0xCu;  // 00599A56 add esp, 0x0C
loc_00599A59:
    c.esi = Pop(c);  // 00599A59 pop esi
    c.esp = c.esp + 0x8u;  // 00599A5A add esp, 0x08
    return Ret(c);  // 00599A5D ret
}

// BroLvl_liberator_Wait_569CE0_LIBEATOR (00569CE0): calls Scr_Wait; the script interface's 0x922188, 0x922444 (the same code as BroLvl_liberator_Wait_569080, 0x00569080, of LIBEATOR)
void BroLvl_liberator_Wait_569CE0_LIBEATOR(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 00569CE0 sub esp, 0x0C
    LoadSS(c, 0, R32(0x922EB8u));  // 00569CE3 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921E54u);  // 00569CEB mov eax, [0x00921E54]
    ua = c.eax;
    W32(c.esp, c.xmm[0].u[0]);  // 00569CF2 movss [esp], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00569CF7 movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00569CFD movss [esp+0x08], xmm0
    if (ua != 0) {  // 00569D03 jz 0x00569D0A
        c.eax = c.eax + 0x4u;  // 00569D05 add eax, 0x04
        goto loc_00569D0C;  // 00569D08 jmp 0x00569D0C
    }
    c.eax = 0u;  // 00569D0A xor eax, eax
loc_00569D0C:
    c.eax = R32(c.eax);  // 00569D0C mov eax, [eax]
    Push(c, 0x25C2CCF0u);  // 00569D0E push 0x25C2CCF0
    Push(c, c.eax);  // 00569D13 push eax
    CallAt(c, R32(0x922188u), 0x00569D1A);  // 00569D14 call [0x00922188]
    c.eax = R32(c.esp + 0x20u);  // 00569D1A mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 00569D1E mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00569D22 mov edx, [esp+0x28]
    W32(c.esp + 0x8u, c.eax);  // 00569D26 mov [esp+0x08], eax
    c.eax = R32(c.esp + 0x1Cu);  // 00569D2A mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 00569D2E add esp, 0x08
    c.eax = c.eax - 1u;  // 00569D31 dec eax
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x4u, c.ecx);  // 00569D35 mov [esp+0x04], ecx
    W32(c.esp + 0x8u, c.edx);  // 00569D39 mov [esp+0x08], edx
    if (ua > ub) goto loc_00569E1D;  // 00569D3D jnbe 0x00569E1D
    switch (R32(c.eax * 4 + 0x569E24u)) {  // 00569D43 jmp [eax*4+0x569E24]
    case 0x569D4Au: goto loc_00569D4A;
    case 0x569D75u: goto loc_00569D75;
    case 0x569DA0u: goto loc_00569DA0;
    case 0x569DCBu: goto loc_00569DCB;
    case 0x569DF6u: goto loc_00569DF6;
    default: return Jump(c, R32(c.eax * 4 + 0x569E24u));
    }
loc_00569D4A:
    Push(c, 0x43800000u);  // 00569D4A push 0x43800000
    c.eax = c.esp + 0x4u;  // 00569D4F lea eax, [esp+0x04]
    Push(c, c.eax);  // 00569D53 push eax
    Push(c, 0x3D4CCCCDu);  // 00569D54 push 0x3D4CCCCD
    Push(c, 0x3D4CCCCDu);  // 00569D59 push 0x3D4CCCCD
    CallAt(c, R32(0x922444u), 0x00569D64);  // 00569D5E call [0x00922444]
    Push(c, 0x3D4CCCCDu);  // 00569D64 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00569D6E);  // 00569D69 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00569D6E add esp, 0x14
    c.esp = c.esp + 0xCu;  // 00569D71 add esp, 0x0C
    return Ret(c);  // 00569D74 ret
loc_00569D75:
    Push(c, 0x44000000u);  // 00569D75 push 0x44000000
    c.ecx = c.esp + 0x4u;  // 00569D7A lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00569D7E push ecx
    Push(c, 0x3DCCCCCDu);  // 00569D7F push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 00569D84 push 0x3DCCCCCD
    CallAt(c, R32(0x922444u), 0x00569D8F);  // 00569D89 call [0x00922444]
    Push(c, 0x3DCCCCCDu);  // 00569D8F push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00569D99);  // 00569D94 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00569D99 add esp, 0x14
    c.esp = c.esp + 0xCu;  // 00569D9C add esp, 0x0C
    return Ret(c);  // 00569D9F ret
loc_00569DA0:
    Push(c, 0x44800000u);  // 00569DA0 push 0x44800000
    c.edx = c.esp + 0x4u;  // 00569DA5 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00569DA9 push edx
    Push(c, 0x3E19999Au);  // 00569DAA push 0x3E19999A
    Push(c, 0x3E19999Au);  // 00569DAF push 0x3E19999A
    CallAt(c, R32(0x922444u), 0x00569DBA);  // 00569DB4 call [0x00922444]
    Push(c, 0x3E19999Au);  // 00569DBA push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x00569DC4);  // 00569DBF call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00569DC4 add esp, 0x14
    c.esp = c.esp + 0xCu;  // 00569DC7 add esp, 0x0C
    return Ret(c);  // 00569DCA ret
loc_00569DCB:
    Push(c, 0x44A00000u);  // 00569DCB push 0x44A00000
    c.eax = c.esp + 0x4u;  // 00569DD0 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00569DD4 push eax
    Push(c, 0x3E4CCCCDu);  // 00569DD5 push 0x3E4CCCCD
    Push(c, 0x3E4CCCCDu);  // 00569DDA push 0x3E4CCCCD
    CallAt(c, R32(0x922444u), 0x00569DE5);  // 00569DDF call [0x00922444]
    Push(c, 0x3E4CCCCDu);  // 00569DE5 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00569DEF);  // 00569DEA call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00569DEF add esp, 0x14
    c.esp = c.esp + 0xCu;  // 00569DF2 add esp, 0x0C
    return Ret(c);  // 00569DF5 ret
loc_00569DF6:
    Push(c, 0x44BF8000u);  // 00569DF6 push 0x44BF8000
    c.ecx = c.esp + 0x4u;  // 00569DFB lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00569DFF push ecx
    Push(c, 0x3E800000u);  // 00569E00 push 0x3E800000
    Push(c, 0x3E800000u);  // 00569E05 push 0x3E800000
    CallAt(c, R32(0x922444u), 0x00569E10);  // 00569E0A call [0x00922444]
    Push(c, 0x3E800000u);  // 00569E10 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00569E1A);  // 00569E15 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00569E1A add esp, 0x14
loc_00569E1D:
    c.esp = c.esp + 0xCu;  // 00569E1D add esp, 0x0C
    return Ret(c);  // 00569E20 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00567B20) { decomp::BroLvl_liberator_Wait_567B20(ctx); }
DECOMP_FUNC(00567F7D) { decomp::BroLvl_liberator_WaitFramesLoop_567F7D(ctx); }
DECOMP_FUNC(00569080) { decomp::BroLvl_liberator_Wait_569080(ctx); }
DECOMP_FUNC(00569B80) { decomp::BroLvl_liberator_GetDirectionNodes_WaitFramesLoop_569B80(ctx); }
DECOMP_FUNC(0056A370) { decomp::BroLvl_liberator_WaitTillLoop_56A370(ctx); }
DECOMP_FUNC(005739C0) { decomp::BroLvl_liberator_WaitTill_5739C0(ctx); }
DECOMP_FUNC(005753D0) { decomp::BroLvl_liberator_Scr_StartThread_ent_LIBEATOR_WaitTill_5753D0(ctx); }
DECOMP_FUNC(00575650) { decomp::BroLvl_liberator_Scr_StartThread_ent_LIBEATOR_WaitFramesLoop_575650(ctx); }
DECOMP_FUNC(0057EC40) { decomp::BroLvl_liberator_SetupShipsAndTurrets_WaitFramesLoop_57EC40(ctx); }
DECOMP_FUNC(0057EC59) { decomp::BroLvl_liberator_SetupShipsAndTurrets_WaitFramesLoop_57EC59(ctx); }
DECOMP_FUNC(005825A0) { decomp::BroLvl_liberator_WaitTill_5825A0(ctx); }
DECOMP_FUNC(0058EBE0) { decomp::BroLvl_liberator_WaitLoop_58EBE0(ctx); }
DECOMP_FUNC(00599960) { decomp::BroLvl_liberator_WaitTill_599960(ctx); }
DECOMP_FUNC(00569CE0) { decomp::BroLvl_liberator_Wait_569CE0_LIBEATOR(ctx); }
