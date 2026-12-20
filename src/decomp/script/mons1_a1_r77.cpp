// script / MONS1 mission section, agent 1 round 77: mons1 level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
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

// BroLvl_mons1_WaitFramesLoop_6D39DA (006D39DA): a piece of FUN_006d3860 (+0x17A); calls Scr_WaitFrames; the script interface's 0x922800, 0x922BA0, 0x9227FC; a loop; no return of its own (runs on or jumps on)
void BroLvl_mons1_WaitFramesLoop_6D39DA(X86Context& c) {
    float fa = 0, fb = 0;
    c.ebx = c.ebx;  // 006D39DA lea ebx, [ebx]
loc_006D39E0:
    c.eax = R32(0x921FDCu);  // 006D39E0 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x7F8u);  // 006D39E5 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 006D39EB push eax
    c.ecx = c.esp + 0x48u;  // 006D39EC lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006D39F0 push ecx
    CallAt(c, R32(0x922800u), 0x006D39F7);  // 006D39F1 call [0x00922800]
    c.edx = R32(c.eax);  // 006D39F7 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 006D39F9 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 006D39FD mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 006D3A00 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 006D3A04 mov edx, [eax+0x08]
    c.eax = R32(0x921FDCu);  // 006D3A07 mov eax, [0x00921FDC]
    W32(c.esp + 0x18u, c.edx);  // 006D3A0C mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x7F8u);  // 006D3A10 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 006D3A16 push ecx
    c.edx = c.esp + 0x5Cu;  // 006D3A17 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 006D3A1B push edx
    CallAt(c, R32(0x922BA0u), 0x006D3A22);  // 006D3A1C call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 006D3A22 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 006D3A25 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 006D3A27 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.edx);  // 006D3A2A mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006D3A2E movss xmm0, dword ptr [esp+0x28]
    c.esp = c.esp + 0x10u;  // 006D3A34 add esp, 0x10
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esp + 0x14u, c.ecx);  // 006D3A3E mov [esp+0x14], ecx
    W32(c.esp + 0x1Cu, c.eax);  // 006D3A42 mov [esp+0x1C], eax
    if (fa > fb) {  // 006D3A46 jbe 0x006D3A86
        c.ecx = R32(0x921FDCu);  // 006D3A48 mov ecx, [0x00921FDC]
        c.edx = R32(c.ecx + 0x7F8u);  // 006D3A4E mov edx, [ecx+0x7F8]
        Push(c, c.edx);  // 006D3A54 push edx
        c.eax = c.esp + 0x60u;  // 006D3A55 lea eax, [esp+0x60]
        Push(c, c.eax);  // 006D3A59 push eax
        CallAt(c, R32(0x922BA0u), 0x006D3A60);  // 006D3A5A call [0x00922BA0]
        c.edx = R32(c.eax + 0x4u);  // 006D3A60 mov edx, [eax+0x04]
        c.ecx = R32(c.eax);  // 006D3A63 mov ecx, [eax]
        c.eax = R32(c.eax + 0x8u);  // 006D3A65 mov eax, [eax+0x08]
        LoadSS(c, 0, R32(0x83EDCCu));  // 006D3A68 movss xmm0, dword ptr [0x0083EDCC]
        c.esp = c.esp + 0x8u;  // 006D3A70 add esp, 0x08
        W32(c.esp + 0x24u, c.edx);  // 006D3A73 mov [esp+0x24], edx
        fa = c.xmm[0].f[0]; fb = F(c.esp + 0x24u);
        W32(c.esp + 0x20u, c.ecx);  // 006D3A7C mov [esp+0x20], ecx
        W32(c.esp + 0x28u, c.eax);  // 006D3A80 mov [esp+0x28], eax
        if (fa > fb) goto loc_006D3B01;  // 006D3A84 jnbe 0x006D3B01
    }
    c.ecx = R32(0x921FDCu);  // 006D3A86 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x7F8u);  // 006D3A8C mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 006D3A92 push edx
    c.eax = c.esp + 0x6Cu;  // 006D3A93 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 006D3A97 push eax
    CallAt(c, R32(0x922BA0u), 0x006D3A9E);  // 006D3A98 call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 006D3A9E mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 006D3AA1 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 006D3AA3 mov eax, [eax+0x08]
    c.xmm[0] = X86Xmm{};  // 006D3AA6 xorps xmm0, xmm0
    c.esp = c.esp + 0x8u;  // 006D3AA9 add esp, 0x08
    W32(c.esp + 0x30u, c.edx);  // 006D3AAC mov [esp+0x30], edx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x30u);
    W32(c.esp + 0x2Cu, c.ecx);  // 006D3AB5 mov [esp+0x2C], ecx
    W32(c.esp + 0x34u, c.eax);  // 006D3AB9 mov [esp+0x34], eax
    if (!(fa > fb)) goto loc_006D3B22;  // 006D3ABD jbe 0x006D3B22
    c.ecx = R32(0x921FDCu);  // 006D3ABF mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x7F8u);  // 006D3AC5 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 006D3ACB push edx
    c.eax = c.esp + 0x78u;  // 006D3ACC lea eax, [esp+0x78]
    Push(c, c.eax);  // 006D3AD0 push eax
    CallAt(c, R32(0x922BA0u), 0x006D3AD7);  // 006D3AD1 call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 006D3AD7 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 006D3ADA mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 006D3ADC mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x808750u));  // 006D3ADF movss xmm0, dword ptr [0x00808750]
    W32(c.esp + 0x44u, c.edx);  // 006D3AE7 mov [esp+0x44], edx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 006D3AEB movss xmm1, dword ptr [esp+0x44]
    c.esp = c.esp + 0x8u;  // 006D3AF1 add esp, 0x08
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x38u, c.ecx);  // 006D3AF7 mov [esp+0x38], ecx
    W32(c.esp + 0x40u, c.eax);  // 006D3AFB mov [esp+0x40], eax
    if (!(fa > fb)) goto loc_006D3B22;  // 006D3AFF jbe 0x006D3B22
loc_006D3B01:
    c.edx = R32(0x921FDCu);  // 006D3B01 mov edx, [0x00921FDC]
    c.ecx = c.esp + 0x8u;  // 006D3B07 lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006D3B0B movss [esp+0x0C], xmm0
    c.eax = R32(c.edx + 0x7F8u);  // 006D3B11 mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 006D3B17 push ecx
    Push(c, c.eax);  // 006D3B18 push eax
    CallAt(c, R32(0x9227FCu), 0x006D3B1F);  // 006D3B19 call [0x009227FC]
    c.esp = c.esp + 0x8u;  // 006D3B1F add esp, 0x08
loc_006D3B22:
    Push(c, 0x0u);  // 006D3B22 push 0x00
    CallAt(c, 0x0011E540, 0x006D3B29);  // 006D3B24 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006D3B29 add esp, 0x04
    goto loc_006D39E0;  // 006D3B2C jmp 0x006D39E0
}

// BroLvl_mons1_HouseFence_WaitNotify_6D3D90 (006D3D90): the texts house_fence_trig, house_fence_fx, trigger, vehicle_fence_impact; calls ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2B48, ScrWait_NotifyName, Scr_Wait; the script interface's 0x9221C4, 0x922540, 0x9221DC, 0x9221EC; an SEH frame
void BroLvl_mons1_HouseFence_WaitNotify_6D3D90(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D3D90 push 0xFFFFFFFF
    Push(c, 0x35F8F6u);  // 006D3D92 push 0x35F8F6
    c.eax = R32(c.fs_base);  // 006D3D97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D3D9D push eax
    W32(c.fs_base, c.esp);  // 006D3D9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006D3DA5 sub esp, 0x0C
    Push(c, c.ebx);  // 006D3DA8 push ebx
    Push(c, c.ebp);  // 006D3DA9 push ebp
    Push(c, c.esi);  // 006D3DAA push esi
    Push(c, c.edi);  // 006D3DAB push edi
    Push(c, 0x819BC4u);  // 006D3DAC push 0x819BC4
    c.ecx = c.esp + 0x14u;  // 006D3DB1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D3DBA);  // 006D3DB5 call 0x0011EB50
    Push(c, 0x0u);  // 006D3DBA push 0x00
    Push(c, 0x0u);  // 006D3DBC push 0x00
    Push(c, 0x0u);  // 006D3DBE push 0x00
    c.eax = c.esp + 0x1Cu;  // 006D3DC0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006D3DC4 push 0xD786B4C
    Push(c, c.eax);  // 006D3DC9 push eax
    W32(c.esp + 0x38u, 0x0u);  // 006D3DCA mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x006D3DD8);  // 006D3DD2 call [0x009221C4]
    c.edi = c.eax;  // 006D3DD8 mov edi, eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006D3DDA or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006D3DDD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D3DE0 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.edi);  // 006D3DE4 mov [esp+0x18], edi
    W32(c.esp + 0x24u, c.ebp);  // 006D3DE8 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x006D3DF1);  // 006D3DEC call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006D3DF1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006D3DF5 push ecx
    c.ecx = c.esp + 0x1Cu;  // 006D3DF6 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119E50, 0x006D3DFF);  // 006D3DFA call 0x00119E50
    Push(c, 0x0u);  // 006D3DFF push 0x00
    Push(c, 0x0u);  // 006D3E01 push 0x00
    Push(c, 0x0u);  // 006D3E03 push 0x00
    Push(c, 0xD786B4Cu);  // 006D3E05 push 0xD786B4C
    Push(c, c.eax);  // 006D3E0A push eax
    W32(c.esp + 0x38u, 0x1u);  // 006D3E0B mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x006D3E19);  // 006D3E13 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D3E19 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D3E1C lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006D3E20 mov ebx, eax
    W32(c.esp + 0x24u, c.ebp);  // 006D3E22 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x006D3E2B);  // 006D3E26 call 0x0011D640
    Push(c, 0x819BB4u);  // 006D3E2B push 0x819BB4
    c.ecx = c.esp + 0x14u;  // 006D3E30 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D3E39);  // 006D3E34 call 0x0011EB50
    Push(c, 0x0u);  // 006D3E39 push 0x00
    Push(c, 0x0u);  // 006D3E3B push 0x00
    Push(c, 0x0u);  // 006D3E3D push 0x00
    c.edx = c.esp + 0x1Cu;  // 006D3E3F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006D3E43 push 0xD786B4C
    Push(c, c.edx);  // 006D3E48 push edx
    W32(c.esp + 0x38u, 0x2u);  // 006D3E49 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x006D3E57);  // 006D3E51 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D3E57 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D3E5A lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006D3E5E mov esi, eax
    W32(c.esp + 0x24u, c.ebp);  // 006D3E60 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x006D3E69);  // 006D3E64 call 0x0011D640
    Push(c, 0x83AA58u);  // 006D3E69 push 0x83AA58
    Push(c, c.ecx);  // 006D3E6E push ecx
    c.eax = c.esp;  // 006D3E6F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006D3E71 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 006D3E75 mov [eax], edi
    CallAt(c, 0x0011E750, 0x006D3E7C);  // 006D3E77 call 0x0011E750
    Push(c, c.ebx);  // 006D3E7C push ebx
    CallAt(c, R32(0x922540u), 0x006D3E83);  // 006D3E7D call [0x00922540]
    c.esp = c.esp + 0xCu;  // 006D3E83 add esp, 0x0C
    Push(c, 0x819B64u);  // 006D3E86 push 0x819B64
    c.ecx = c.esp + 0x18u;  // 006D3E8B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006D3E94);  // 006D3E8F call 0x0011EB50
    Push(c, 0x0u);  // 006D3E94 push 0x00
    Push(c, 0x0u);  // 006D3E96 push 0x00
    Push(c, 0x0u);  // 006D3E98 push 0x00
    c.eax = c.esp + 0x20u;  // 006D3E9A lea eax, [esp+0x20]
    Push(c, c.eax);  // 006D3E9E push eax
    Push(c, c.esi);  // 006D3E9F push esi
    W32(c.esp + 0x38u, 0x3u);  // 006D3EA0 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221DCu), 0x006D3EAE);  // 006D3EA8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006D3EAE add esp, 0x14
    W32(c.esp + 0x24u, c.ebp);  // 006D3EB1 mov [esp+0x24], ebp
    c.ecx = c.esp + 0x14u;  // 006D3EB5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x006D3EBE);  // 006D3EB9 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 006D3EBE mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x854u);  // 006D3EC4 mov edx, [ecx+0x854]
    Push(c, c.edx);  // 006D3ECA push edx
    CallAt(c, R32(0x9221ECu), 0x006D3ED1);  // 006D3ECB call [0x009221EC]
    Push(c, 0x40A00000u);  // 006D3ED1 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006D3EDB);  // 006D3ED6 call 0x0011E4F0
    Push(c, c.esi);  // 006D3EDB push esi
    CallAt(c, R32(0x922540u), 0x006D3EE2);  // 006D3EDC call [0x00922540]
    c.ecx = R32(c.esp + 0x28u);  // 006D3EE2 mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 006D3EE6 add esp, 0x0C
    c.edi = Pop(c);  // 006D3EE9 pop edi
    c.esi = Pop(c);  // 006D3EEA pop esi
    c.ebp = Pop(c);  // 006D3EEB pop ebp
    W32(c.fs_base, c.ecx);  // 006D3EEC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006D3EF3 pop ebx
    c.esp = c.esp + 0x18u;  // 006D3EF4 add esp, 0x18
    return Ret(c);  // 006D3EF7 ret
}

// BroLvl_mons1_IndianaJonesRotate_WaitLoop_6D4860 (006D4860): a piece of BroLvl_mons1_IndianaJonesRotate (+0x2E0); the texts jeep crash, generic_undersuppression_american_2, generic_undersuppression_american_1, generic_doingsuppression_american_1, generic_doingsuppression_american_2; calls Scr_EndOnString, Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x92222C, 0x922238, 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_mons1_IndianaJonesRotate_WaitLoop_6D4860(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006D4860 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006D4866 push 0xFFFFFFFF
    Push(c, 0x35F9D2u);  // 006D4868 push 0x35F9D2
    Push(c, c.eax);  // 006D486D push eax
    c.eax = R32(0x921FDCu);  // 006D486E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006D4873 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006D487A sub esp, 0x10
    ua = c.eax;
    Push(c, c.ebx);  // 006D487F push ebx
    Push(c, c.esi);  // 006D4880 push esi
    Push(c, c.edi);  // 006D4881 push edi
    if (ua != 0) {  // 006D4882 jz 0x006D4889
        c.eax = c.eax + 0x4u;  // 006D4884 add eax, 0x04
        goto loc_006D488B;  // 006D4887 jmp 0x006D488B
    }
    c.eax = 0u;  // 006D4889 xor eax, eax
loc_006D488B:
    c.eax = R32(c.eax);  // 006D488B mov eax, [eax]
    Push(c, 0x812CA0u);  // 006D488D push 0x812CA0
    Push(c, c.ecx);  // 006D4892 push ecx
    c.ecx = c.esp;  // 006D4893 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006D4895 mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 006D4899 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x006D48A0);  // 006D489B call 0x0011D930
    c.edi = R32(c.esp + 0x34u);  // 006D48A0 mov edi, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 006D48A4 add esp, 0x08
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006D48A7 or ebx, 0xFFFFFFFF
    c.ebx = c.ebx;  // 006D48AA lea ebx, [ebx]
loc_006D48B0:
    Push(c, 0x4u);  // 006D48B0 push 0x04
    CallAt(c, R32(0x92222Cu), 0x006D48B8);  // 006D48B2 call [0x0092222C]
    Push(c, 0x41100000u);  // 006D48B8 push 0x41100000
    Push(c, 0x40400000u);  // 006D48BD push 0x40400000
    c.esi = c.eax;  // 006D48C2 mov esi, eax
    CallAt(c, R32(0x922238u), 0x006D48CA);  // 006D48C4 call [0x00922238]
    FstpF(c, c.esp + 0x8u);  // 006D48CA fstp [esp+0x08]
    c.esp = c.esp + 0x8u;  // 006D48CE add esp, 0x08
    CallAt(c, 0x0011E4F0, 0x006D48D6);  // 006D48D1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006D48D6 add esp, 0x04
    if (c.esi == 0) {  // 006D48DB jnz 0x006D4910
        Push(c, 0x819D1Cu);  // 006D48DD push 0x819D1C
        c.ecx = c.esp + 0x10u;  // 006D48E2 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006D48EB);  // 006D48E6 call 0x0011EB50
        Push(c, c.esi);  // 006D48EB push esi
        Push(c, c.esi);  // 006D48EC push esi
        Push(c, c.esi);  // 006D48ED push esi
        c.ecx = c.esp + 0x18u;  // 006D48EE lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006D48F2 push ecx
        Push(c, c.edi);  // 006D48F3 push edi
        W32(c.esp + 0x38u, c.esi);  // 006D48F4 mov [esp+0x38], esi
        CallAt(c, R32(0x9221DCu), 0x006D48FE);  // 006D48F8 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006D48FE add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 006D4901 lea ecx, [esp+0x0C]
        W32(c.esp + 0x24u, c.ebx);  // 006D4905 mov [esp+0x24], ebx
        CallAt(c, 0x0011D640, 0x006D490E);  // 006D4909 call 0x0011D640
        goto loc_006D48B0;  // 006D490E jmp 0x006D48B0
    }
    if (c.esi == 0x1u) {  // 006D4913 jnz 0x006D494E
        Push(c, 0x819CF8u);  // 006D4915 push 0x819CF8
        c.ecx = c.esp + 0x14u;  // 006D491A lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006D4923);  // 006D491E call 0x0011EB50
        Push(c, 0x0u);  // 006D4923 push 0x00
        Push(c, 0x0u);  // 006D4925 push 0x00
        Push(c, 0x0u);  // 006D4927 push 0x00
        c.edx = c.esp + 0x1Cu;  // 006D4929 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 006D492D push edx
        Push(c, c.edi);  // 006D492E push edi
        W32(c.esp + 0x38u, c.esi);  // 006D492F mov [esp+0x38], esi
        CallAt(c, R32(0x9221DCu), 0x006D4939);  // 006D4933 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006D4939 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 006D493C lea ecx, [esp+0x10]
        W32(c.esp + 0x24u, c.ebx);  // 006D4940 mov [esp+0x24], ebx
        CallAt(c, 0x0011D640, 0x006D4949);  // 006D4944 call 0x0011D640
        goto loc_006D48B0;  // 006D4949 jmp 0x006D48B0
    }
    if (c.esi == 0x2u) {  // 006D4951 jnz 0x006D498C
        Push(c, 0x819CD4u);  // 006D4953 push 0x819CD4
        c.ecx = c.esp + 0x18u;  // 006D4958 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x006D4961);  // 006D495C call 0x0011EB50
        Push(c, 0x0u);  // 006D4961 push 0x00
        Push(c, 0x0u);  // 006D4963 push 0x00
        Push(c, 0x0u);  // 006D4965 push 0x00
        c.eax = c.esp + 0x20u;  // 006D4967 lea eax, [esp+0x20]
        Push(c, c.eax);  // 006D496B push eax
        Push(c, c.edi);  // 006D496C push edi
        W32(c.esp + 0x38u, c.esi);  // 006D496D mov [esp+0x38], esi
        CallAt(c, R32(0x9221DCu), 0x006D4977);  // 006D4971 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006D4977 add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 006D497A lea ecx, [esp+0x14]
        W32(c.esp + 0x24u, c.ebx);  // 006D497E mov [esp+0x24], ebx
        CallAt(c, 0x0011D640, 0x006D4987);  // 006D4982 call 0x0011D640
        goto loc_006D48B0;  // 006D4987 jmp 0x006D48B0
    }
    if (c.esi != 0x3u) goto loc_006D48B0;  // 006D498F jnz 0x006D48B0
    Push(c, 0x819CB0u);  // 006D4995 push 0x819CB0
    c.ecx = c.esp + 0x1Cu;  // 006D499A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006D49A3);  // 006D499E call 0x0011EB50
    Push(c, 0x0u);  // 006D49A3 push 0x00
    Push(c, 0x0u);  // 006D49A5 push 0x00
    Push(c, 0x0u);  // 006D49A7 push 0x00
    c.ecx = c.esp + 0x24u;  // 006D49A9 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006D49AD push ecx
    Push(c, c.edi);  // 006D49AE push edi
    W32(c.esp + 0x38u, c.esi);  // 006D49AF mov [esp+0x38], esi
    CallAt(c, R32(0x9221DCu), 0x006D49B9);  // 006D49B3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006D49B9 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006D49BC lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.ebx);  // 006D49C0 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x006D49C9);  // 006D49C4 call 0x0011D640
    goto loc_006D48B0;  // 006D49C9 jmp 0x006D48B0
}

// BroLvl_mons1_Event5Lines_WaitTill_6DD1A0 (006DD1A0): the texts SQD_SMI_SIT_16_WatchTheWi, MON_E05LAD_HAW_SergentTak, MON_E06L01_HAW_WereTakinT; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x92220C, 0x9222C4; an SEH frame
void BroLvl_mons1_Event5Lines_WaitTill_6DD1A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DD1A0 push 0xFFFFFFFF
    Push(c, 0x3600D1u);  // 006DD1A2 push 0x3600D1
    c.eax = R32(c.fs_base);  // 006DD1A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DD1AD push eax
    W32(c.fs_base, c.esp);  // 006DD1AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006DD1B5 sub esp, 0x08
    Push(c, 0x81A6ECu);  // 006DD1B8 push 0x81A6EC
    c.ecx = c.esp + 0x4u;  // 006DD1BD lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006DD1C6);  // 006DD1C1 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006DD1C6 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x858u);  // 006DD1CB mov eax, [eax+0x858]
    Push(c, 0x0u);  // 006DD1D1 push 0x00
    Push(c, 0xF7458E42u);  // 006DD1D3 push 0xF7458E42
    c.ecx = c.esp + 0x8u;  // 006DD1D8 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006DD1DC push ecx
    Push(c, c.eax);  // 006DD1DD push eax
    W32(c.esp + 0x20u, 0x0u);  // 006DD1DE mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x006DD1EC);  // 006DD1E6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DD1EC add esp, 0x10
    c.ecx = c.esp;  // 006DD1EF lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006DD1F2 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DD1FF);  // 006DD1FA call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DD1FF mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DD205 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DD20A push eax
    Push(c, c.ecx);  // 006DD20B push ecx
    c.ecx = R32(c.edx + 0x858u);  // 006DD20C mov ecx, [edx+0x858]
    c.eax = c.esp;  // 006DD212 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006DD214 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 006DD218 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DD21F);  // 006DD21A call 0x0011E570
    Push(c, 0x0u);  // 006DD21F push 0x00
    Push(c, 0xE4B915E4u);  // 006DD221 push 0xE4B915E4
    Push(c, 0x3u);  // 006DD226 push 0x03
    CallAt(c, R32(0x9222C4u), 0x006DD22E);  // 006DD228 call [0x009222C4]
    c.esp = c.esp + 0x14u;  // 006DD22E add esp, 0x14
    Push(c, 0x81A6D0u);  // 006DD231 push 0x81A6D0
    c.ecx = c.esp + 0x4u;  // 006DD236 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006DD23F);  // 006DD23A call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DD23F mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 006DD245 mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 006DD24B push 0x00
    Push(c, 0x0u);  // 006DD24D push 0x00
    c.ecx = c.esp + 0x8u;  // 006DD24F lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006DD253 push ecx
    Push(c, c.eax);  // 006DD254 push eax
    W32(c.esp + 0x20u, 0x1u);  // 006DD255 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x006DD263);  // 006DD25D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DD263 add esp, 0x10
    c.ecx = c.esp;  // 006DD266 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006DD269 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DD276);  // 006DD271 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DD276 mov edx, [0x00921FDC]
    W8(c.edx + 0x85Cu, uint8_t(0x1u));  // 006DD27C mov byte ptr [edx+0x85C], 0x01
    c.eax = R32(0x921FDCu);  // 006DD283 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006DD28A jz 0x006DD291
        c.ecx = c.eax + 0x4u;  // 006DD28C lea ecx, [eax+0x04]
        goto loc_006DD293;  // 006DD28F jmp 0x006DD293
    }
    c.ecx = 0u;  // 006DD291 xor ecx, ecx
loc_006DD293:
    c.eax = 0xEA7F440Fu;  // 006DD293 mov eax, 0xEA7F440F
    Push(c, c.eax);  // 006DD298 push eax
    Push(c, c.ecx);  // 006DD299 push ecx
    c.ecx = R32(c.ecx);  // 006DD29A mov ecx, [ecx]
    c.eax = c.esp;  // 006DD29C mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006DD29E mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 006DD2A2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DD2A9);  // 006DD2A4 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006DD2A9 add esp, 0x08
    Push(c, 0x81A6B4u);  // 006DD2AC push 0x81A6B4
    c.ecx = c.esp + 0x8u;  // 006DD2B1 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DD2BA);  // 006DD2B5 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DD2BA mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 006DD2C0 mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 006DD2C6 push 0x00
    Push(c, 0x0u);  // 006DD2C8 push 0x00
    c.ecx = c.esp + 0xCu;  // 006DD2CA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DD2CE push ecx
    Push(c, c.eax);  // 006DD2CF push eax
    W32(c.esp + 0x20u, 0x2u);  // 006DD2D0 mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x92220Cu), 0x006DD2DE);  // 006DD2D8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DD2DE add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006DD2E1 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006DD2E5 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DD2F2);  // 006DD2ED call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006DD2F2 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 006DD2F6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006DD2FD add esp, 0x14
    return Ret(c);  // 006DD300 ret
}

// BroLvl_mons1_Event6CompanyLines_Wait_6DDCF0 (006DDCF0): the texts MON_E06L09_SMI_WeGotCompa, MON_E06L10_KEL_LookAlive, MON_E06L11_HAW_SomeoneGet; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x92220C; an SEH frame
void BroLvl_mons1_Event6CompanyLines_Wait_6DDCF0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DDCF0 push 0xFFFFFFFF
    Push(c, 0x3601CFu);  // 006DDCF2 push 0x3601CF
    c.eax = R32(c.fs_base);  // 006DDCF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DDCFD push eax
    W32(c.fs_base, c.esp);  // 006DDCFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006DDD05 sub esp, 0x08
    Push(c, 0x41100000u);  // 006DDD08 push 0x41100000
    CallAt(c, 0x0011E4F0, 0x006DDD12);  // 006DDD0D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DDD12 add esp, 0x04
    Push(c, 0x81A858u);  // 006DDD15 push 0x81A858
    c.ecx = c.esp + 0x4u;  // 006DDD1A lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006DDD23);  // 006DDD1E call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006DDD23 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x938u);  // 006DDD28 mov eax, [eax+0x938]
    Push(c, 0x0u);  // 006DDD2E push 0x00
    Push(c, 0xF7458E42u);  // 006DDD30 push 0xF7458E42
    c.ecx = c.esp + 0x8u;  // 006DDD35 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006DDD39 push ecx
    Push(c, c.eax);  // 006DDD3A push eax
    W32(c.esp + 0x20u, 0x0u);  // 006DDD3B mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x006DDD49);  // 006DDD43 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DDD49 add esp, 0x10
    c.ecx = c.esp;  // 006DDD4C lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006DDD4F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DDD5C);  // 006DDD57 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DDD5C mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DDD62 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DDD67 push eax
    Push(c, c.ecx);  // 006DDD68 push ecx
    c.ecx = R32(c.edx + 0x938u);  // 006DDD69 mov ecx, [edx+0x938]
    c.eax = c.esp;  // 006DDD6F mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006DDD71 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 006DDD75 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DDD7C);  // 006DDD77 call 0x0011E570
    Push(c, 0x3F000000u);  // 006DDD7C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006DDD86);  // 006DDD81 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006DDD86 add esp, 0x0C
    Push(c, 0x81A83Cu);  // 006DDD89 push 0x81A83C
    c.ecx = c.esp + 0x4u;  // 006DDD8E lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006DDD97);  // 006DDD92 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DDD97 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x858u);  // 006DDD9D mov eax, [edx+0x858]
    Push(c, 0x0u);  // 006DDDA3 push 0x00
    Push(c, 0xF7458E42u);  // 006DDDA5 push 0xF7458E42
    c.ecx = c.esp + 0x8u;  // 006DDDAA lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006DDDAE push ecx
    Push(c, c.eax);  // 006DDDAF push eax
    W32(c.esp + 0x20u, 0x1u);  // 006DDDB0 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x006DDDBE);  // 006DDDB8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DDDBE add esp, 0x10
    c.ecx = c.esp;  // 006DDDC1 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006DDDC4 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DDDD1);  // 006DDDCC call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DDDD1 mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DDDD7 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DDDDC push eax
    Push(c, c.ecx);  // 006DDDDD push ecx
    c.ecx = R32(c.edx + 0x858u);  // 006DDDDE mov ecx, [edx+0x858]
    c.eax = c.esp;  // 006DDDE4 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006DDDE6 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 006DDDEA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DDDF1);  // 006DDDEC call 0x0011E570
    Push(c, 0x3F000000u);  // 006DDDF1 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006DDDFB);  // 006DDDF6 call 0x0011E4F0
    c.edx = R32(0x921FDCu);  // 006DDDFB mov edx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x970u)));  // 006DDE01 mov al, byte ptr [edx+0x970]
    c.esp = c.esp + 0xCu;  // 006DDE07 add esp, 0x0C
    if ((c.eax & 0xFF) == 0) {  // 006DDE0C jnz 0x006DDE79
        Push(c, 0x81A820u);  // 006DDE0E push 0x81A820
        c.ecx = c.esp + 0x8u;  // 006DDE13 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006DDE1C);  // 006DDE17 call 0x0011EB50
        c.eax = R32(0x921FDCu);  // 006DDE1C mov eax, [0x00921FDC]
        c.eax = R32(c.eax + 0xA78u);  // 006DDE21 mov eax, [eax+0xA78]
        Push(c, 0x0u);  // 006DDE27 push 0x00
        Push(c, 0xF7458E42u);  // 006DDE29 push 0xF7458E42
        c.ecx = c.esp + 0xCu;  // 006DDE2E lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 006DDE32 push ecx
        Push(c, c.eax);  // 006DDE33 push eax
        W32(c.esp + 0x20u, 0x2u);  // 006DDE34 mov dword ptr [esp+0x20], 0x02
        CallAt(c, R32(0x92220Cu), 0x006DDE42);  // 006DDE3C call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 006DDE42 add esp, 0x10
        c.ecx = c.esp + 0x4u;  // 006DDE45 lea ecx, [esp+0x04]
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006DDE49 mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006DDE56);  // 006DDE51 call 0x0011D640
        c.edx = R32(0x921FDCu);  // 006DDE56 mov edx, [0x00921FDC]
        c.eax = 0xF7458E42u;  // 006DDE5C mov eax, 0xF7458E42
        Push(c, c.eax);  // 006DDE61 push eax
        Push(c, c.ecx);  // 006DDE62 push ecx
        c.ecx = R32(c.edx + 0xA78u);  // 006DDE63 mov ecx, [edx+0xA78]
        c.eax = c.esp;  // 006DDE69 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 006DDE6B mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 006DDE6F mov [eax], ecx
        CallAt(c, 0x0011E570, 0x006DDE76);  // 006DDE71 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006DDE76 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x8u);  // 006DDE79 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 006DDE7D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006DDE84 add esp, 0x14
    return Ret(c);  // 006DDE87 ret
}

// BroLvl_mons1_CheckGarandBazooka_WaitLoop_6DEAB0 (006DEAB0): a piece of BroLvl_mons1_CheckGarandBazooka (+0x3B0); calls Scr_Wait; the script interface's 0x922220, 0x922210, 0x922B20, 0x922268; a loop
void BroLvl_mons1_CheckGarandBazooka_WaitLoop_6DEAB0(X86Context& c) {
    double da = 0, db = 0;
    c.eax = R32(0x922EC0u);  // 006DEAB0 mov eax, [0x00922EC0]
    c.esp = c.esp - 0x78u;  // 006DEAB5 sub esp, 0x78
    Push(c, c.esi);  // 006DEAB8 push esi
    Push(c, c.edi);  // 006DEAB9 push edi
    c.edi = R32(c.esp + 0x8Cu);  // 006DEABA mov edi, [esp+0x8C]
    if (c.edi == c.eax) {  // 006DEAC3 jnz 0x006DEACA
        c.edi = 0x1u;  // 006DEAC5 mov edi, 0x01
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 006DEACA movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x84u);  // 006DEAD2 mov esi, [esp+0x84]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 006DEAD9 movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006DEADF movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006DEAE5 movss [esp+0x10], xmm0
    goto loc_006DEAF0;  // 006DEAEB jmp 0x006DEAF0
loc_006DEAF0:
    Push(c, c.esi);  // 006DEAF0 push esi
    CallAt(c, R32(0x922220u), 0x006DEAF7);  // 006DEAF1 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006DEAF7 add esp, 0x04
    if (c.eax != 0) {  // 006DEAFC jz 0x006DEB10
        Push(c, c.esi);  // 006DEAFE push esi
        CallAt(c, R32(0x922210u), 0x006DEB05);  // 006DEAFF call [0x00922210]
        c.esp = c.esp + 0x4u;  // 006DEB05 add esp, 0x04
        if (c.eax == 0) goto loc_006DEC12;  // 006DEB0A jz 0x006DEC12
    }
    c.eax = c.esp + 0x50u;  // 006DEB10 lea eax, [esp+0x50]
    Push(c, c.esi);  // 006DEB14 push esi
    Push(c, c.eax);  // 006DEB15 push eax
    CallAt(c, R32(0x922B20u), 0x006DEB1C);  // 006DEB16 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DEB1C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006DEB1E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006DEB21 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.ecx);  // 006DEB24 mov [esp+0x40], ecx
    c.ecx = R32(0x921FFCu);  // 006DEB28 mov ecx, [0x00921FFC]
    W32(c.esp + 0x44u, c.edx);  // 006DEB2E mov [esp+0x44], edx
    Push(c, c.ecx);  // 006DEB32 push ecx
    c.edx = c.esp + 0x68u;  // 006DEB33 lea edx, [esp+0x68]
    Push(c, c.edx);  // 006DEB37 push edx
    W32(c.esp + 0x50u, c.eax);  // 006DEB38 mov [esp+0x50], eax
    CallAt(c, R32(0x922B20u), 0x006DEB42);  // 006DEB3C call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DEB42 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006DEB44 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006DEB47 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 006DEB4A mov [esp+0x3C], ecx
    c.ecx = R32(0x921FFCu);  // 006DEB4E mov ecx, [0x00921FFC]
    W32(c.esp + 0x40u, c.edx);  // 006DEB54 mov [esp+0x40], edx
    Push(c, c.ecx);  // 006DEB58 push ecx
    c.edx = c.esp + 0x7Cu;  // 006DEB59 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 006DEB5D push edx
    W32(c.esp + 0x4Cu, c.eax);  // 006DEB5E mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x006DEB68);  // 006DEB62 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DEB68 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006DEB6A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006DEB6D mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 006DEB70 mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006DEB74 movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006DEB7A movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 006DEB80 movss xmm0, dword ptr [esp+0x48]
    c.ecx = R32(c.esp + 0x2Cu);  // 006DEB86 mov ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006DEB8A movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 006DEB90 movss xmm0, dword ptr [esp+0x58]
    W32(c.esp + 0x20u, c.ecx);  // 006DEB96 mov [esp+0x20], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 006DEB9A mov [esp+0x3C], edx
    c.edx = R32(c.esp + 0x30u);  // 006DEB9E mov edx, [esp+0x30]
    W32(c.esp + 0x40u, c.eax);  // 006DEBA2 mov [esp+0x40], eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006DEBA6 movss [esp+0x34], xmm0
    c.eax = R32(c.esp + 0x34u);  // 006DEBAC mov eax, [esp+0x34]
    c.ecx = c.esp + 0x8Cu;  // 006DEBB0 lea ecx, [esp+0x8C]
    Push(c, c.esi);  // 006DEBB7 push esi
    Push(c, c.ecx);  // 006DEBB8 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 006DEBB9 mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.eax);  // 006DEBBD mov [esp+0x30], eax
    CallAt(c, R32(0x922B20u), 0x006DEBC7);  // 006DEBC1 call [0x00922B20]
    c.edx = R32(c.eax);  // 006DEBC7 mov edx, [eax]
    W32(c.esp + 0x64u, c.edx);  // 006DEBC9 mov [esp+0x64], edx
    c.ecx = R32(c.eax + 0x4u);  // 006DEBCD mov ecx, [eax+0x04]
    W32(c.esp + 0x68u, c.ecx);  // 006DEBD0 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x8u);  // 006DEBD4 mov edx, [eax+0x08]
    c.eax = c.esp + 0x28u;  // 006DEBD7 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006DEBDB push eax
    c.ecx = c.esp + 0x68u;  // 006DEBDC lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 006DEBE0 push ecx
    W32(c.esp + 0x74u, c.edx);  // 006DEBE1 mov [esp+0x74], edx
    CallAt(c, R32(0x922268u), 0x006DEBEB);  // 006DEBE5 call [0x00922268]
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006DEBEB fild [esp+0xB0]
    c.esp = c.esp + 0x28u;  // 006DEBF2 add esp, 0x28
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006DEBF5 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006DEBF7 fstp st0
    if (da >= db) goto loc_006DEC12;  // 006DEBF9 jnb 0x006DEC12
    Push(c, c.ecx);  // 006DEBFB push ecx
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 006DEBFC cvtsi2ss xmm0, edi
    W32(c.esp, c.xmm[0].u[0]);  // 006DEC00 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x006DEC0A);  // 006DEC05 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DEC0A add esp, 0x04
    goto loc_006DEAF0;  // 006DEC0D jmp 0x006DEAF0
loc_006DEC12:
    c.edi = Pop(c);  // 006DEC12 pop edi
    c.esi = Pop(c);  // 006DEC13 pop esi
    c.esp = c.esp + 0x78u;  // 006DEC14 add esp, 0x78
    return Ret(c);  // 006DEC17 ret
}

// BroLvl_mons1_WaitLoop_6DED20 (006DED20): a piece of FUN_006decd0 (+0x50); the texts death, end of path; calls Scr_EndOnString, Scr_Wait; the script interface's 0x922234, 0x922238, 0x922214, 0x9228CC, 0x9228D4; a loop; no return of its own (runs on or jumps on)
void BroLvl_mons1_WaitLoop_6DED20(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x1Cu;  // 006DED20 sub esp, 0x1C
    Push(c, c.ebx);  // 006DED23 push ebx
    Push(c, c.ebp);  // 006DED24 push ebp
    c.ebp = R32(c.esp + 0x28u);  // 006DED25 mov ebp, [esp+0x28]
    Push(c, c.esi);  // 006DED29 push esi
    Push(c, c.edi);  // 006DED2A push edi
    Push(c, 0x831F60u);  // 006DED2B push 0x831F60
    Push(c, c.ecx);  // 006DED30 push ecx
    c.eax = c.esp;  // 006DED31 mov eax, esp
    W32(c.eax, c.ebp);  // 006DED33 mov [eax], ebp
    CallAt(c, 0x0011D930, 0x006DED3A);  // 006DED35 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006DED3A add esp, 0x08
    Push(c, 0x81A938u);  // 006DED3D push 0x81A938
    Push(c, c.ecx);  // 006DED42 push ecx
    c.eax = c.esp;  // 006DED43 mov eax, esp
    W32(c.eax, c.ebp);  // 006DED45 mov [eax], ebp
    CallAt(c, 0x0011D930, 0x006DED4C);  // 006DED47 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006DED4C add esp, 0x08
loc_006DED50:
    Push(c, 0x4u);  // 006DED50 push 0x04
    Push(c, 0x2u);  // 006DED52 push 0x02
    CallAt(c, R32(0x922234u), 0x006DED5A);  // 006DED54 call [0x00922234]
    Push(c, 0x40000000u);  // 006DED5A push 0x40000000
    Push(c, 0x3F400000u);  // 006DED5F push 0x3F400000
    c.esi = c.eax;  // 006DED64 mov esi, eax
    CallAt(c, R32(0x922238u), 0x006DED6C);  // 006DED66 call [0x00922238]
    c.esp = c.esp + 0x10u;  // 006DED6C add esp, 0x10
    ua = c.esi;
    FstpF(c, c.esp + 0x10u);  // 006DED71 fstp [esp+0x10]
    if (int32_t(ua) <= 0) goto loc_006DEE49;  // 006DED75 jle 0x006DEE49
    W32(c.esp + 0x30u, c.esi);  // 006DED7B mov [esp+0x30], esi
loc_006DED80:
    Push(c, 0x80u);  // 006DED80 push 0x80
    Push(c, 0xFFFFFF80u);  // 006DED85 push 0xFFFFFF80
    CallAt(c, R32(0x922234u), 0x006DED8D);  // 006DED87 call [0x00922234]
    Push(c, 0x80u);  // 006DED8D push 0x80
    Push(c, 0xFFFFFF80u);  // 006DED92 push 0xFFFFFF80
    c.esi = c.eax;  // 006DED94 mov esi, eax
    CallAt(c, R32(0x922234u), 0x006DED9C);  // 006DED96 call [0x00922234]
    Push(c, 0x40u);  // 006DED9C push 0x40
    Push(c, 0xFFFFFFC0u);  // 006DED9E push 0xFFFFFFC0
    c.edi = c.eax;  // 006DEDA0 mov edi, eax
    CallAt(c, R32(0x922234u), 0x006DEDA8);  // 006DEDA2 call [0x00922234]
    c.ebx = c.eax;  // 006DEDA8 mov ebx, eax
    c.eax = R32(c.esp + 0x4Cu);  // 006DEDAA mov eax, [esp+0x4C]
    Push(c, c.eax);  // 006DEDAE push eax
    CallAt(c, R32(0x922214u), 0x006DEDB5);  // 006DEDAF call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 006DEDB5 add esp, 0x1C
    ua = c.eax;
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 006DEDBA cvtsi2ss xmm0, esi
    if (ua != 0) {  // 006DEDBE jz 0x006DEDE6
        c.edx = R32(c.esp + 0x34u);  // 006DEDC0 mov edx, [esp+0x34]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006DEDC4 movss [esp+0x14], xmm0
        c.xmm[0].f[0] = float(int32_t(c.edi));  // 006DEDCA cvtsi2ss xmm0, edi
        c.ecx = c.esp + 0x14u;  // 006DEDCE lea ecx, [esp+0x14]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006DEDD2 movss [esp+0x18], xmm0
        Push(c, c.ecx);  // 006DEDD8 push ecx
        c.xmm[0].f[0] = float(int32_t(c.ebx));  // 006DEDD9 cvtsi2ss xmm0, ebx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006DEDDD movss [esp+0x20], xmm0
        Push(c, c.edx);  // 006DEDE3 push edx
        goto loc_006DEE0A;  // 006DEDE4 jmp 0x006DEE0A
    }
    c.ecx = R32(c.esp + 0x38u);  // 006DEDE6 mov ecx, [esp+0x38]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006DEDEA movss [esp+0x20], xmm0
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 006DEDF0 cvtsi2ss xmm0, edi
    c.eax = c.esp + 0x20u;  // 006DEDF4 lea eax, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006DEDF8 movss [esp+0x24], xmm0
    Push(c, c.eax);  // 006DEDFE push eax
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 006DEDFF cvtsi2ss xmm0, ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006DEE03 movss [esp+0x2C], xmm0
    Push(c, c.ecx);  // 006DEE09 push ecx
loc_006DEE0A:
    Push(c, c.ebp);  // 006DEE0A push ebp
    CallAt(c, R32(0x9228CCu), 0x006DEE11);  // 006DEE0B call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 006DEE11 add esp, 0x0C
    Push(c, 0x3E99999Au);  // 006DEE14 push 0x3E99999A
    Push(c, 0x3DCCCCCDu);  // 006DEE19 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x006DEE24);  // 006DEE1E call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 006DEE24 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 006DEE28 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x006DEE30);  // 006DEE2B call 0x0011E4F0
    Push(c, c.ebp);  // 006DEE30 push ebp
    CallAt(c, R32(0x9228D4u), 0x006DEE37);  // 006DEE31 call [0x009228D4]
    c.eax = R32(c.esp + 0x38u);  // 006DEE37 mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 006DEE3B add esp, 0x08
    c.eax = c.eax - 1u;  // 006DEE3E dec eax
    ua = c.eax;
    W32(c.esp + 0x30u, c.eax);  // 006DEE3F mov [esp+0x30], eax
    if (ua != 0) goto loc_006DED80;  // 006DEE43 jnz 0x006DED80
loc_006DEE49:
    c.edx = R32(c.esp + 0x10u);  // 006DEE49 mov edx, [esp+0x10]
    Push(c, c.edx);  // 006DEE4D push edx
    CallAt(c, 0x0011E4F0, 0x006DEE53);  // 006DEE4E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DEE53 add esp, 0x04
    goto loc_006DED50;  // 006DEE56 jmp 0x006DED50
}

// BroLvl_mons1_WaitTillLoop_6DF880 (006DF880): a piece of FUN_006df850 (+0x30); calls Scr_WaitTill, Scr_Wait; the script interface's 0x922188, 0x9221DC, 0x922238; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_mons1_WaitTillLoop_6DF880(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 006DF880 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006DF886 push 0xFFFFFFFF
    Push(c, 0x36038Du);  // 006DF888 push 0x36038D
    Push(c, c.eax);  // 006DF88D push eax
    W32(c.fs_base, c.esp);  // 006DF88E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 006DF895 push ebx
    Push(c, c.ebp);  // 006DF896 push ebp
    Push(c, c.esi);  // 006DF897 push esi
    Push(c, c.edi);  // 006DF898 push edi
    c.eax = R32(0x921FDCu);  // 006DF899 mov eax, [0x00921FDC]
    ua = c.eax;
    W32(c.esp + 0x18u, 0x0u);  // 006DF8A0 mov dword ptr [esp+0x18], 0x00
    if (ua != 0) {  // 006DF8A8 jz 0x006DF8AF
        c.eax = c.eax + 0x4u;  // 006DF8AA add eax, 0x04
        goto loc_006DF8B1;  // 006DF8AD jmp 0x006DF8B1
    }
    c.eax = 0u;  // 006DF8AF xor eax, eax
loc_006DF8B1:
    c.ecx = R32(c.esp + 0x28u);  // 006DF8B1 mov ecx, [esp+0x28]
    c.eax = R32(c.eax);  // 006DF8B5 mov eax, [eax]
    Push(c, c.ecx);  // 006DF8B7 push ecx
    Push(c, c.eax);  // 006DF8B8 push eax
    CallAt(c, R32(0x922188u), 0x006DF8BF);  // 006DF8B9 call [0x00922188]
    c.ebp = R32(c.esp + 0x34u);  // 006DF8BF mov ebp, [esp+0x34]
    LoadSS(c, 2, R32(0x922EACu));  // 006DF8C3 movss xmm2, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x8u;  // 006DF8CB add esp, 0x08
    W32(c.esp + 0x28u, c.ebp);  // 006DF8CE mov [esp+0x28], ebp
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006DF8D2 movss xmm0, dword ptr [esp+0x28]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    c.xmm[0] = X86Xmm{};  // 006DF8DB xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(fa, fb));  // 006DF8DE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006DF905;  // 006DF8E2 jnp 0x006DF905
    W32(c.esp + 0x28u, c.ebp);  // 006DF8E4 mov [esp+0x28], ebp
    if (c.xmm[0].f[0] > F(c.esp + 0x28u)) {  // 006DF8ED jbe 0x006DF8F6
        c.eax = 0x1u;  // 006DF8EF mov eax, 0x01
        goto loc_006DF8F8;  // 006DF8F4 jmp 0x006DF8F8
    }
    c.eax = 0u;  // 006DF8F6 xor eax, eax
loc_006DF8F8:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006DF8F8 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006DF8FF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006DF917;  // 006DF903 jnp 0x006DF917
loc_006DF905:
    LoadSS(c, 1, R32(0x83EBA8u));  // 006DF905 movss xmm1, dword ptr [0x0083EBA8]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 006DF90D movss [esp+0x2C], xmm1
    c.ebp = R32(c.esp + 0x2Cu);  // 006DF913 mov ebp, [esp+0x2C]
loc_006DF917:
    c.ebx = R32(c.esp + 0x30u);  // 006DF917 mov ebx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.ebx);  // 006DF91B mov [esp+0x2C], ebx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 006DF91F movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 006DF928 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006DF94F;  // 006DF92C jnp 0x006DF94F
    W32(c.esp + 0x2Cu, c.ebx);  // 006DF92E mov [esp+0x2C], ebx
    if (c.xmm[0].f[0] > F(c.esp + 0x2Cu)) {  // 006DF937 jbe 0x006DF940
        c.eax = 0x1u;  // 006DF939 mov eax, 0x01
        goto loc_006DF942;  // 006DF93E jmp 0x006DF942
    }
    c.eax = 0u;  // 006DF940 xor eax, eax
loc_006DF942:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006DF942 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006DF949 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006DF961;  // 006DF94D jnp 0x006DF961
loc_006DF94F:
    LoadSS(c, 0, R32(0x83ECE8u));  // 006DF94F movss xmm0, dword ptr [0x0083ECE8]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006DF957 movss [esp+0x30], xmm0
    c.ebx = R32(c.esp + 0x30u);  // 006DF95D mov ebx, [esp+0x30]
loc_006DF961:
    c.esi = R32(c.esp + 0x20u);  // 006DF961 mov esi, [esp+0x20]
    c.edi = 0xCBB3B1A5u;  // 006DF965 mov edi, 0xCBB3B1A5
    c.ebx = c.ebx;  // 006DF96A lea ebx, [ebx]
loc_006DF970:
    Push(c, 0x0u);  // 006DF970 push 0x00
    Push(c, 0x0u);  // 006DF972 push 0x00
    Push(c, 0xCBB3B1A5u);  // 006DF974 push 0xCBB3B1A5
    c.edx = c.esp + 0x30u;  // 006DF979 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006DF97D push edx
    Push(c, c.esi);  // 006DF97E push esi
    CallAt(c, R32(0x9221DCu), 0x006DF985);  // 006DF97F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006DF985 add esp, 0x14
    Push(c, c.edi);  // 006DF988 push edi
    Push(c, c.ecx);  // 006DF989 push ecx
    c.eax = c.esp;  // 006DF98A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006DF98C mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 006DF990 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006DF997);  // 006DF992 call 0x0011E570
    Push(c, c.ebx);  // 006DF997 push ebx
    Push(c, c.ebp);  // 006DF998 push ebp
    CallAt(c, R32(0x922238u), 0x006DF99F);  // 006DF999 call [0x00922238]
    FstpF(c, c.esp + 0x3Cu);  // 006DF99F fstp [esp+0x3C]
    c.eax = R32(c.esp + 0x3Cu);  // 006DF9A3 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 006DF9A7 push eax
    CallAt(c, 0x0011E4F0, 0x006DF9AD);  // 006DF9A8 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 006DF9AD add esp, 0x14
    goto loc_006DF970;  // 006DF9B0 jmp 0x006DF970
}

// BroLvl_mons1_SniperAreaMood_WaitNotifyLoop_6EB698 (006EB698): a piece of BroLvl_mons1_SniperAreaMood (+0x78); the texts event3_sniper_areaDust, kill_mood_fx; calls ScriptString_FromText, DynArray_Resize, ScriptString_Release, ScrWait_NotifyName, Scr_Free; the script interface's 0x9221DC, 0x922540; a loop
void BroLvl_mons1_SniperAreaMood_WaitNotifyLoop_6EB698(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 006EB698 lea esp, [esp]
loc_006EB6A0:
    Push(c, 0x81B00Cu);  // 006EB6A0 push 0x81B00C
    c.ecx = c.esp + 0xCu;  // 006EB6A5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006EB6AE);  // 006EB6A9 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x18u);
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 006EB6B2 mov byte ptr [esp+0x24], 0x02
    if (ua < ub) {  // 006EB6B7 jnb 0x006EB6C2
        c.eax = R32(c.esp + 0x10u);  // 006EB6B9 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 006EB6BD lea eax, [eax+esi*4]
        goto loc_006EB6DA;  // 006EB6C0 jmp 0x006EB6DA
    }
    c.eax = c.esi + 0x1u;  // 006EB6C2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006EB6C5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006EB6C8 push ecx
    Push(c, c.eax);  // 006EB6C9 push eax
    c.ecx = c.esp + 0x18u;  // 006EB6CA lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x006EB6D3);  // 006EB6CE call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 006EB6D3 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 006EB6D7 lea eax, [edx+esi*4]
loc_006EB6DA:
    c.eax = R32(c.eax);  // 006EB6DA mov eax, [eax]
    Push(c, c.ebx);  // 006EB6DC push ebx
    Push(c, c.ebx);  // 006EB6DD push ebx
    Push(c, c.ebx);  // 006EB6DE push ebx
    c.ecx = c.esp + 0x14u;  // 006EB6DF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006EB6E3 push ecx
    Push(c, c.eax);  // 006EB6E4 push eax
    CallAt(c, R32(0x9221DCu), 0x006EB6EB);  // 006EB6E5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006EB6EB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006EB6EE lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 006EB6F2 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x006EB6FB);  // 006EB6F6 call 0x0011D640
    c.edx = R32(c.esp + 0x18u);  // 006EB6FB mov edx, [esp+0x18]
    c.esi = c.esi + 1u;  // 006EB6FF inc esi
    c.eax = 0u;  // 006EB700 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 006EB704 setl al
    if (c.eax != c.ebx) goto loc_006EB6A0;  // 006EB709 jnz 0x006EB6A0
    c.eax = R32(0x921FDCu);  // 006EB70B mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EB712 jz 0x006EB719
        c.ecx = c.eax + 0x4u;  // 006EB714 lea ecx, [eax+0x04]
        goto loc_006EB71B;  // 006EB717 jmp 0x006EB71B
    }
    c.ecx = 0u;  // 006EB719 xor ecx, ecx
loc_006EB71B:
    c.edx = R32(c.ecx);  // 006EB71B mov edx, [ecx]
    Push(c, 0x81AFFCu);  // 006EB71D push 0x81AFFC
    Push(c, c.ecx);  // 006EB722 push ecx
    c.eax = c.esp;  // 006EB723 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006EB725 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006EB729 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006EB730);  // 006EB72B call 0x0011E750
    c.ecx = R32(c.esp + 0x20u);  // 006EB730 mov ecx, [esp+0x20]
    c.eax = 0u;  // 006EB734 xor eax, eax
    c.esp = c.esp + 0x8u;  // 006EB736 add esp, 0x08
    c.esi = 0u;  // 006EB739 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EB73D setnle al
    if (c.eax == c.ebx) goto loc_006EB785;  // 006EB742 jz 0x006EB785
loc_006EB744:
    if (c.esi < c.ecx) {  // 006EB746 jnb 0x006EB751
        c.eax = R32(c.esp + 0x10u);  // 006EB748 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 006EB74C lea eax, [eax+esi*4]
        goto loc_006EB769;  // 006EB74F jmp 0x006EB769
    }
    c.eax = c.esi + 0x1u;  // 006EB751 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006EB754 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006EB757 push ecx
    Push(c, c.eax);  // 006EB758 push eax
    c.ecx = c.esp + 0x18u;  // 006EB759 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x006EB762);  // 006EB75D call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 006EB762 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 006EB766 lea eax, [edx+esi*4]
loc_006EB769:
    c.eax = R32(c.eax);  // 006EB769 mov eax, [eax]
    Push(c, c.eax);  // 006EB76B push eax
    CallAt(c, R32(0x922540u), 0x006EB772);  // 006EB76C call [0x00922540]
    c.ecx = R32(c.esp + 0x1Cu);  // 006EB772 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 006EB776 add esp, 0x04
    c.esi = c.esi + 1u;  // 006EB779 inc esi
    c.eax = 0u;  // 006EB77A xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006EB77E setl al
    if (c.eax != c.ebx) goto loc_006EB744;  // 006EB783 jnz 0x006EB744
loc_006EB785:
    c.eax = R32(c.esp + 0x10u);  // 006EB785 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006EB78B mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 006EB793 jz 0x006EB79E
        Push(c, c.eax);  // 006EB795 push eax
        CallAt(c, 0x002F5E10, 0x006EB79B);  // 006EB796 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EB79B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 006EB79E mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 006EB7A2 pop esi
    W32(c.fs_base, c.ecx);  // 006EB7A3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EB7AA pop ebx
    c.esp = c.esp + 0x20u;  // 006EB7AB add esp, 0x20
    return Ret(c);  // 006EB7AE ret
}

// BroLvl_mons1_WaitLoop_6F1500 (006F1500): the texts stop_stay_with_squad; calls Scr_EndOnString, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_DebugSquadRadius, BroLvl_mons1_CopyEntArrayLoop, Scr_Wait; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_mons1_WaitLoop_6F1500(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006F1500 push 0xFFFFFFFF
    Push(c, 0x361487u);  // 006F1502 push 0x361487
    c.eax = R32(c.fs_base);  // 006F1507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F150D push eax
    W32(c.fs_base, c.esp);  // 006F150E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006F1515 push ecx
    Push(c, c.ebx);  // 006F1516 push ebx
    Push(c, c.ebp);  // 006F1517 push ebp
    Push(c, c.esi);  // 006F1518 push esi
    Push(c, c.edi);  // 006F1519 push edi
    c.eax = R32(0x921FDCu);  // 006F151A mov eax, [0x00921FDC]
    c.ebx = 0u;  // 006F151F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, c.ebx);  // 006F1523 mov [esp+0x1C], ebx
    if (ua != ub) {  // 006F1527 jz 0x006F152E
        c.ecx = c.eax + 0x4u;  // 006F1529 lea ecx, [eax+0x04]
        goto loc_006F1530;  // 006F152C jmp 0x006F1530
    }
    c.ecx = 0u;  // 006F152E xor ecx, ecx
loc_006F1530:
    Push(c, 0x81B2E0u);  // 006F1530 push 0x81B2E0
    Push(c, c.ecx);  // 006F1535 push ecx
    c.ecx = R32(c.ecx);  // 006F1536 mov ecx, [ecx]
    c.eax = c.esp;  // 006F1538 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006F153A mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006F153E mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006F1545);  // 006F1540 call 0x0011D930
    c.esi = R32(c.esp + 0x40u);  // 006F1545 mov esi, [esp+0x40]
    c.eax = R32(0x922EC0u);  // 006F1549 mov eax, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 006F154E add esp, 0x08
    if (c.esi == c.eax) {  // 006F1553 jnz 0x006F155A
        c.esi = 0x100u;  // 006F1555 mov esi, 0x100
    }
    c.edi = R32(c.esp + 0x3Cu);  // 006F155A mov edi, [esp+0x3C]
    if (c.edi == c.eax) {  // 006F1560 jnz 0x006F1567
        c.edi = 0x1u;  // 006F1562 mov edi, 0x01
    }
    c.ecx = R32(0x921FDCu);  // 006F1567 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x28u;  // 006F156D lea edx, [esp+0x28]
    Push(c, c.edx);  // 006F1571 push edx
    c.ecx = c.ecx + 0x9A4u;  // 006F1572 add ecx, 0x9A4
    CallAt(c, 0x0045C270, 0x006F157D);  // 006F1578 call 0x0045C270
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 006F157D cvtsi2ss xmm0, edi
    c.edi = R32(c.esp + 0x34u);  // 006F1581 mov edi, [esp+0x34]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006F1585 movss [esp+0x38], xmm0
    c.ebp = R32(c.esp + 0x38u);  // 006F158B mov ebp, [esp+0x38]
loc_006F1590:
    c.eax = R32(0x921FDCu);  // 006F1590 mov eax, [0x00921FDC]
    Push(c, c.edi);  // 006F1595 push edi
    c.esp = c.esp - 0xCu;  // 006F1596 sub esp, 0x0C
    c.ecx = c.esp;  // 006F1599 mov ecx, esp
    c.eax = c.eax + 0x9A4u;  // 006F159B add eax, 0x9A4
    W32(c.esp + 0x44u, c.esp);  // 006F15A0 mov [esp+0x44], esp
    Push(c, c.eax);  // 006F15A4 push eax
    W32(c.ecx, c.ebx);  // 006F15A5 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006F15A7 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006F15AA mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006F15B2);  // 006F15AD call 0x0045C270
    c.eax = c.esp + 0x4Cu;  // 006F15B2 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 006F15B6 push eax
    CallAt(c, 0x006EA520, 0x006F15BC);  // 006F15B7 call 0x006EA520
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x50u)));  // 006F15BC mov al, byte ptr [esp+0x50]
    c.esp = c.esp + 0x14u;  // 006F15C0 add esp, 0x14
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) {  // 006F15C5 jnz 0x006F160A
        Push(c, c.ecx);  // 006F15C7 push ecx
        c.eax = c.esp;  // 006F15C8 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 006F15CA mov [esp+0x38], esp
        c.xmm[0].f[0] = float(int32_t(c.esi));  // 006F15CE cvtsi2ss xmm0, esi
        W32(c.eax, c.xmm[0].u[0]);  // 006F15D2 movss [eax], xmm0
        c.eax = R32(0x921FDCu);  // 006F15D6 mov eax, [0x00921FDC]
        c.esp = c.esp - 0xCu;  // 006F15DB sub esp, 0x0C
        c.ecx = c.esp;  // 006F15DE mov ecx, esp
        c.eax = c.eax + 0x9A4u;  // 006F15E0 add eax, 0x9A4
        W32(c.esp + 0x44u, c.esp);  // 006F15E5 mov [esp+0x44], esp
        Push(c, c.eax);  // 006F15E9 push eax
        W32(c.ecx, c.ebx);  // 006F15EA mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 006F15EC mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 006F15EF mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x006F15F7);  // 006F15F2 call 0x0045C270
        c.ecx = c.esp + 0x48u;  // 006F15F7 lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 006F15FB push ecx
        CallAt(c, 0x006EB0D0, 0x006F1601);  // 006F15FC call 0x006EB0D0
        SetLow8(c.edx, uint32_t(R8(c.eax)));  // 006F1601 mov dl, byte ptr [eax]
        c.esp = c.esp + 0x14u;  // 006F1603 add esp, 0x14
        W8(c.esp + 0x3Cu, uint8_t((c.edx & 0xFF)));  // 006F1606 mov byte ptr [esp+0x3C], dl
    }
    Push(c, c.ebp);  // 006F160A push ebp
    CallAt(c, 0x0011E4F0, 0x006F1610);  // 006F160B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006F1610 add esp, 0x04
    goto loc_006F1590;  // 006F1613 jmp 0x006F1590
}

// BroLvl_mons1_event3_reactionDialogue_Wait_6F8140 (006F8140): a piece of Bro_mons1_rail__event3_reactionDialogue (+0x7E0); calls Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_AddThreadImport
void BroLvl_mons1_event3_reactionDialogue_Wait_6F8140(X86Context& c) {
    Push(c, c.esi);  // 006F8140 push esi
    Push(c, 0x41700000u);  // 006F8141 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x006F814B);  // 006F8146 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006F814B mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 006F8150 mov eax, [eax+0xA3C]
    Push(c, c.eax);  // 006F8156 push eax
    CallAt(c, 0x0011DB20, 0x006F815C);  // 006F8157 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 006F815C add esp, 0x08
    if (c.eax == 0) {  // 006F8161 jnz 0x006F8168
        c.eax = 0x922E94u;  // 006F8163 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F8168 push 0x2D315AF3
    c.ecx = c.eax;  // 006F816D mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F8174);  // 006F816F call 0x0045CD50
    c.esi = c.eax;  // 006F8174 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 006F817A jnbe 0x006F8187
        Push(c, 0x6u);  // 006F817C push 0x06
        Push(c, 0x3u);  // 006F817E push 0x03
        c.ecx = c.esi;  // 006F8180 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F8187);  // 006F8182 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F8187 mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 006F8189 mov edx, [eax+0x08]
    Push(c, c.ecx);  // 006F818C push ecx
    c.ecx = c.esp;  // 006F818D mov ecx, esp
    Push(c, 0x6D4860u);  // 006F818F push 0x6D4860
    Push(c, 0x0u);  // 006F8194 push 0x00
    Push(c, 0x0u);  // 006F8196 push 0x00
    c.eax = c.eax + 0x8u;  // 006F8198 add eax, 0x08
    Push(c, 0x0u);  // 006F819B push 0x00
    Push(c, 0x0u);  // 006F819D push 0x00
    W32(c.ecx, c.edx);  // 006F819F mov [ecx], edx
    CallAt(c, 0x0011A910, 0x006F81A6);  // 006F81A1 call 0x0011A910
    c.eax = R32(0x921FDCu);  // 006F81A6 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 006F81AB mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 006F81B1 push eax
    CallAt(c, 0x0011DB20, 0x006F81B7);  // 006F81B2 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 006F81B7 add esp, 0x1C
    if (c.eax == 0) {  // 006F81BC jnz 0x006F81C3
        c.eax = 0x922E94u;  // 006F81BE mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F81C3 push 0x2D315AF3
    c.ecx = c.eax;  // 006F81C8 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F81CF);  // 006F81CA call 0x0045CD50
    c.esi = c.eax;  // 006F81CF mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006F81D1 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 006F81D6 jnbe 0x006F81E3
        Push(c, 0x4u);  // 006F81D8 push 0x04
        Push(c, 0x1u);  // 006F81DA push 0x01
        c.ecx = c.esi;  // 006F81DC mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F81E3);  // 006F81DE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006F81E3 mov esi, [esi]
    Push(c, c.ecx);  // 006F81E5 push ecx
    c.ecx = R32(c.esi);  // 006F81E6 mov ecx, [esi]
    c.eax = c.esp;  // 006F81E8 mov eax, esp
    Push(c, 0x6D4860u);  // 006F81EA push 0x6D4860
    Push(c, 0x0u);  // 006F81EF push 0x00
    Push(c, 0x0u);  // 006F81F1 push 0x00
    Push(c, 0x0u);  // 006F81F3 push 0x00
    Push(c, 0x0u);  // 006F81F5 push 0x00
    W32(c.eax, c.ecx);  // 006F81F7 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006F81FE);  // 006F81F9 call 0x0011A910
    c.edx = R32(0x921FDCu);  // 006F81FE mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x88Cu);  // 006F8204 mov eax, [edx+0x88C]
    Push(c, c.eax);  // 006F820A push eax
    CallAt(c, 0x0011DB20, 0x006F8210);  // 006F820B call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 006F8210 add esp, 0x1C
    if (c.eax == 0) {  // 006F8215 jnz 0x006F821C
        c.eax = 0x922E94u;  // 006F8217 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F821C push 0x2D315AF3
    c.ecx = c.eax;  // 006F8221 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F8228);  // 006F8223 call 0x0045CD50
    c.esi = c.eax;  // 006F8228 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 006F822E jnbe 0x006F823B
        Push(c, 0x5u);  // 006F8230 push 0x05
        Push(c, 0x2u);  // 006F8232 push 0x02
        c.ecx = c.esi;  // 006F8234 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F823B);  // 006F8236 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F823B mov eax, [esi]
    Push(c, c.ecx);  // 006F823D push ecx
    c.ecx = c.esp;  // 006F823E mov ecx, esp
    Push(c, 0x6D4860u);  // 006F8240 push 0x6D4860
    Push(c, 0x0u);  // 006F8245 push 0x00
    Push(c, 0x0u);  // 006F8247 push 0x00
    c.eax = c.eax + 0x4u;  // 006F8249 add eax, 0x04
    c.eax = R32(c.eax);  // 006F824C mov eax, [eax]
    Push(c, 0x0u);  // 006F824E push 0x00
    Push(c, 0x0u);  // 006F8250 push 0x00
    W32(c.ecx, c.eax);  // 006F8252 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x006F8259);  // 006F8254 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006F8259 add esp, 0x18
    c.esi = Pop(c);  // 006F825C pop esi
    return Ret(c);  // 006F825D ret
}

// BroLvl_mons1_DeleteOnTrigger_WaitNotify_6FA720 (006FA720): the texts trigger, delete; calls ScrWait_NotifyName, ScrField_hce29c482_IsDefined, ScrField_hce29c482, ScrHandle_GetString2C28, ScriptString_Release, ScriptString_Equals, Scr_Wait; the script interface's 0x922928, 0x92216C, 0x922540; an SEH frame
void BroLvl_mons1_DeleteOnTrigger_WaitNotify_6FA720(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006FA720 push 0xFFFFFFFF
    Push(c, 0x361E1Fu);  // 006FA722 push 0x361E1F
    c.eax = R32(c.fs_base);  // 006FA727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FA72D push eax
    W32(c.fs_base, c.esp);  // 006FA72E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006FA735 sub esp, 0x0C
    Push(c, c.ebx);  // 006FA738 push ebx
    Push(c, c.ebp);  // 006FA739 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 006FA73A mov ebp, [esp+0x24]
    Push(c, c.esi);  // 006FA73E push esi
    Push(c, c.edi);  // 006FA73F push edi
    Push(c, 0x83AA58u);  // 006FA740 push 0x83AA58
    Push(c, c.ecx);  // 006FA745 push ecx
    c.eax = c.esp;  // 006FA746 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FA748 mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 006FA74C mov [eax], ebp
    CallAt(c, 0x0011E750, 0x006FA753);  // 006FA74E call 0x0011E750
    c.esp = c.esp + 0x4u;  // 006FA753 add esp, 0x04
    c.eax = c.esp;  // 006FA756 mov eax, esp
    W32(c.eax, c.ebp);  // 006FA758 mov [eax], ebp
    c.eax = c.esp + 0x17u;  // 006FA75A lea eax, [esp+0x17]
    W32(c.esp + 0x18u, c.esp);  // 006FA75E mov [esp+0x18], esp
    Push(c, c.eax);  // 006FA762 push eax
    CallAt(c, 0x0018F8D0, 0x006FA768);  // 006FA763 call 0x0018F8D0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 006FA768 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006FA76A add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006FA7D3;  // 006FA76F jz 0x006FA7D3
    c.esi = R32(0x921FDCu);  // 006FA771 mov esi, [0x00921FDC]
    if (c.esi != 0) {  // 006FA779 jz 0x006FA780
        c.esi = c.esi + 0x4u;  // 006FA77B add esi, 0x04
        goto loc_006FA782;  // 006FA77E jmp 0x006FA782
    }
    c.esi = 0u;  // 006FA780 xor esi, esi
loc_006FA782:
    Push(c, c.ecx);  // 006FA782 push ecx
    c.eax = c.esp;  // 006FA783 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006FA785 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 006FA789 mov [eax], ebp
    CallAt(c, 0x0018F890, 0x006FA790);  // 006FA78B call 0x0018F890
    c.esi = R32(c.esi);  // 006FA790 mov esi, [esi]
    Push(c, 0x14u);  // 006FA792 push 0x14
    c.edi = c.eax;  // 006FA794 mov edi, eax
    CallAt(c, R32(0x922928u), 0x006FA79C);  // 006FA796 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 006FA79C add esp, 0x08
    if (c.eax != 0) {  // 006FA7A1 jz 0x006FA7BE
        W32(c.eax, 0x8023C8u);  // 006FA7A3 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x6F5910u);  // 006FA7A9 mov dword ptr [eax+0x04], 0x6F5910
        W32(c.eax + 0x8u, c.esi);  // 006FA7B0 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 006FA7B3 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 006FA7B5 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 006FA7B8 mov byte ptr [eax+0x10], 0x00
        goto loc_006FA7C0;  // 006FA7BC jmp 0x006FA7C0
    }
    c.eax = 0u;  // 006FA7BE xor eax, eax
loc_006FA7C0:
    Push(c, 0x0u);  // 006FA7C0 push 0x00
    Push(c, c.eax);  // 006FA7C2 push eax
    Push(c, c.esi);  // 006FA7C3 push esi
    Push(c, 0x0u);  // 006FA7C4 push 0x00
    Push(c, 0x0u);  // 006FA7C6 push 0x00
    Push(c, 0x0u);  // 006FA7C8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FA7D0);  // 006FA7CA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006FA7D0 add esp, 0x18
loc_006FA7D3:
    c.edx = c.esp + 0x14u;  // 006FA7D3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006FA7D7 push edx
    c.ecx = c.esp + 0x30u;  // 006FA7D8 lea ecx, [esp+0x30]
    CallAt(c, 0x0011A0D0, 0x006FA7E1);  // 006FA7DC call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 006FA7E4 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006FA7E8 setnz bl
    CallAt(c, 0x0011D640, 0x006FA7F0);  // 006FA7EB call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006FA843;  // 006FA7F2 jz 0x006FA843
    c.eax = c.esp + 0x18u;  // 006FA7F4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006FA7F8 push eax
    c.ecx = c.esp + 0x30u;  // 006FA7F9 lea ecx, [esp+0x30]
    CallAt(c, 0x0011A0D0, 0x006FA802);  // 006FA7FD call 0x0011A0D0
    Push(c, 0x7F513Cu);  // 006FA802 push 0x7F513C
    Push(c, c.eax);  // 006FA807 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006FA808 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D7C0, 0x006FA815);  // 006FA810 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006FA815 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006FA818 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006FA81C mov bl, al
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006FA81E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006FA82B);  // 006FA826 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006FA843;  // 006FA82D jz 0x006FA843
    Push(c, 0x3F800000u);  // 006FA82F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006FA839);  // 006FA834 call 0x0011E4F0
    Push(c, c.ebp);  // 006FA839 push ebp
    CallAt(c, R32(0x922540u), 0x006FA840);  // 006FA83A call [0x00922540]
    c.esp = c.esp + 0x8u;  // 006FA840 add esp, 0x08
loc_006FA843:
    c.ecx = R32(c.esp + 0x1Cu);  // 006FA843 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 006FA847 pop edi
    c.esi = Pop(c);  // 006FA848 pop esi
    c.ebp = Pop(c);  // 006FA849 pop ebp
    W32(c.fs_base, c.ecx);  // 006FA84A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FA851 pop ebx
    c.esp = c.esp + 0x18u;  // 006FA852 add esp, 0x18
    return Ret(c);  // 006FA855 ret
}

// BroLvl_mons1_WaitTillLoop_71AAB0 (0071AAB0): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitTill; the script interface's 0x922188, 0x922BA0, 0x922B20, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_mons1_WaitTillLoop_71AAB0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0071AAB0 push ebp
    c.ebp = c.esp;  // 0071AAB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0071AAB3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x4Cu;  // 0071AAB6 sub esp, 0x4C
    c.eax = R32(0x921FDCu);  // 0071AAB9 mov eax, [0x00921FDC]
    ua = c.eax;
    Push(c, c.ebx);  // 0071AAC0 push ebx
    Push(c, c.esi);  // 0071AAC1 push esi
    Push(c, c.edi);  // 0071AAC2 push edi
    if (ua != 0) {  // 0071AAC3 jz 0x0071AACA
        c.eax = c.eax + 0x4u;  // 0071AAC5 add eax, 0x04
        goto loc_0071AACC;  // 0071AAC8 jmp 0x0071AACC
    }
    c.eax = 0u;  // 0071AACA xor eax, eax
loc_0071AACC:
    c.ecx = R32(c.ebp + 0xCu);  // 0071AACC mov ecx, [ebp+0x0C]
    c.eax = R32(c.eax);  // 0071AACF mov eax, [eax]
    Push(c, c.ecx);  // 0071AAD1 push ecx
    Push(c, c.eax);  // 0071AAD2 push eax
    CallAt(c, R32(0x922188u), 0x0071AAD9);  // 0071AAD3 call [0x00922188]
    c.esi = R32(c.ebp + 0x8u);  // 0071AAD9 mov esi, [ebp+0x08]
    W32(c.esp + 0x1Cu, 0x80F26E57u);  // 0071AADC mov dword ptr [esp+0x1C], 0x80F26E57
    W32(c.esp + 0x18u, 0xC54429A9u);  // 0071AAE4 mov dword ptr [esp+0x18], 0xC54429A9
    c.ebx = 0x54E3B2B6u;  // 0071AAEC mov ebx, 0x54E3B2B6
loc_0071AAF1:
    c.ecx = R32(0x921FDCu);  // 0071AAF1 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071AAF7 add esp, 0x08
    c.edx = c.esp + 0x10u;  // 0071AAFA lea edx, [esp+0x10]
    Push(c, c.edx);  // 0071AAFE push edx
    c.ecx = c.ecx + 0x19Cu;  // 0071AAFF add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0071AB0A);  // 0071AB05 call 0x004641E0
    c.edi = c.eax;  // 0071AB0A mov edi, eax
    c.eax = c.esp + 0x14u;  // 0071AB0C lea eax, [esp+0x14]
    Push(c, c.eax);  // 0071AB10 push eax
    c.ecx = c.esp + 0x10u;  // 0071AB11 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0071AB15 push ecx
    c.ecx = c.edi;  // 0071AB16 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0071AB1D);  // 0071AB18 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0071AB1D mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0071AB20 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0071AB26 jnz 0x0071AB4F
        c.edx = c.esp + 0x18u;  // 0071AB28 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0071AB2C push edx
        c.eax = c.esp + 0x24u;  // 0071AB2D lea eax, [esp+0x24]
        Push(c, c.eax);  // 0071AB31 push eax
        c.ecx = c.edi;  // 0071AB32 mov ecx, edi
        W32(c.esp + 0x20u, 0x80F26E57u);  // 0071AB34 mov dword ptr [esp+0x20], 0x80F26E57
        W32(c.esp + 0x24u, 0x0u);  // 0071AB3C mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x0071AB49);  // 0071AB44 call 0x004608A0
        c.eax = R32(c.eax);  // 0071AB49 mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 0071AB4B mov [esp+0x0C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0071AB4F mov edi, [eax+0x0C]
    c.ecx = c.esp + 0x40u;  // 0071AB52 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 0071AB56 push esi
    Push(c, c.ecx);  // 0071AB57 push ecx
    CallAt(c, R32(0x922BA0u), 0x0071AB5E);  // 0071AB58 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0071AB5E mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0071AB60 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0071AB64 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0071AB67 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0071AB6B mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 0071AB6E lea eax, [esp+0x54]
    Push(c, c.esi);  // 0071AB72 push esi
    Push(c, c.eax);  // 0071AB73 push eax
    W32(c.esp + 0x40u, c.edx);  // 0071AB74 mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x0071AB7E);  // 0071AB78 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071AB7E mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0071AB80 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071AB84 mov edx, [eax+0x04]
    Push(c, c.edi);  // 0071AB87 push edi
    W32(c.esp + 0x4Cu, c.edx);  // 0071AB88 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 0071AB8C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 0071AB8F lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0071AB93 push ecx
    c.edx = c.esp + 0x4Cu;  // 0071AB94 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0071AB98 push edx
    Push(c, 0x54E3B2B6u);  // 0071AB99 push 0x54E3B2B6
    Push(c, c.esi);  // 0071AB9E push esi
    W32(c.esp + 0x60u, c.eax);  // 0071AB9F mov [esp+0x60], eax
    CallAt(c, R32(0x9224C0u), 0x0071ABA9);  // 0071ABA3 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0071ABA9 add esp, 0x24
    Push(c, c.ebx);  // 0071ABAC push ebx
    Push(c, c.ecx);  // 0071ABAD push ecx
    c.eax = c.esp;  // 0071ABAE mov eax, esp
    W32(c.eax, c.esi);  // 0071ABB0 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0071ABB7);  // 0071ABB2 call 0x0011E570
    goto loc_0071AAF1;  // 0071ABB7 jmp 0x0071AAF1
}

// BroLvl_mons1_DroneMountVehicle_RunOn_724650 (00724650): the texts tag_driver, tag_enter_driver, tag_enter_passenger, tag_popout; calls ScriptString_Equals, ScriptString_Copy, BroLvl_mons1_JeepPassengerDummies, BroLvl_mons1_JeepGunnerDummies, BroLvl_mons1_JeepDriverGunnerDummies, ScriptString_Release; an SEH frame
void BroLvl_mons1_DroneMountVehicle_RunOn_724650(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00724650 push 0xFFFFFFFF
    Push(c, 0x363E9Bu);  // 00724652 push 0x363E9B
    c.eax = R32(c.fs_base);  // 00724657 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072465D push eax
    W32(c.fs_base, c.esp);  // 0072465E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00724665 push ecx
    c.eax = c.esp + 0x1Cu;  // 00724666 lea eax, [esp+0x1C]
    Push(c, 0x7F5C28u);  // 0072466A push 0x7F5C28
    Push(c, c.eax);  // 0072466F push eax
    W32(c.esp + 0x14u, 0x0u);  // 00724670 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D7C0, 0x0072467D);  // 00724678 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0072467D add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0072472E;  // 00724682 jnz 0x0072472E
    c.ecx = c.esp + 0x1Cu;  // 00724688 lea ecx, [esp+0x1C]
    Push(c, 0x7F5C48u);  // 0072468C push 0x7F5C48
    Push(c, c.ecx);  // 00724691 push ecx
    CallAt(c, 0x0011D7C0, 0x00724697);  // 00724692 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00724697 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0072472E;  // 0072469C jnz 0x0072472E
    c.edx = c.esp + 0x1Cu;  // 007246A2 lea edx, [esp+0x1C]
    Push(c, 0x7F5C34u);  // 007246A6 push 0x7F5C34
    Push(c, c.edx);  // 007246AB push edx
    CallAt(c, 0x0011D7C0, 0x007246B1);  // 007246AC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007246B1 add esp, 0x08
    ua = (c.eax & 0xFF);
    c.eax = c.esp + 0x1Cu;  // 007246B6 lea eax, [esp+0x1C]
    if (ua != 0) {  // 007246BA jz 0x007246EA
        Push(c, c.ecx);  // 007246BC push ecx
        c.ecx = c.esp;  // 007246BD mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 007246BF mov [esp+0x04], esp
        Push(c, c.eax);  // 007246C3 push eax
        CallAt(c, 0x0011D5E0, 0x007246C9);  // 007246C4 call 0x0011D5E0
        c.edx = R32(c.esp + 0x18u);  // 007246C9 mov edx, [esp+0x18]
        Push(c, c.ecx);  // 007246CD push ecx
        c.ecx = R32(c.esp + 0x20u);  // 007246CE mov ecx, [esp+0x20]
        c.eax = c.esp;  // 007246D2 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 007246D4 mov [esp+0x08], esp
        Push(c, c.ecx);  // 007246D8 push ecx
        W32(c.eax, c.ecx);  // 007246D9 mov [eax], ecx
        c.eax = c.esp;  // 007246DB mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 007246DD mov [esp+0x0C], esp
        W32(c.eax, c.edx);  // 007246E1 mov [eax], edx
        CallAt(c, 0x0071D590, 0x007246E8);  // 007246E3 call 0x0071D590
        goto loc_0072475E;  // 007246E8 jmp 0x0072475E
    }
    Push(c, 0x839FD4u);  // 007246EA push 0x839FD4
    Push(c, c.eax);  // 007246EF push eax
    CallAt(c, 0x0011D7C0, 0x007246F5);  // 007246F0 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007246F5 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00724761;  // 007246FA jz 0x00724761
    Push(c, c.ecx);  // 007246FC push ecx
    c.edx = c.esp + 0x20u;  // 007246FD lea edx, [esp+0x20]
    c.ecx = c.esp;  // 00724701 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00724703 mov [esp+0x04], esp
    Push(c, c.edx);  // 00724707 push edx
    CallAt(c, 0x0011D5E0, 0x0072470D);  // 00724708 call 0x0011D5E0
    c.edx = R32(c.esp + 0x18u);  // 0072470D mov edx, [esp+0x18]
    Push(c, c.ecx);  // 00724711 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00724712 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00724716 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00724718 mov [esp+0x08], esp
    Push(c, c.ecx);  // 0072471C push ecx
    W32(c.eax, c.ecx);  // 0072471D mov [eax], ecx
    c.eax = c.esp;  // 0072471F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00724721 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00724725 mov [eax], edx
    CallAt(c, 0x00722130, 0x0072472C);  // 00724727 call 0x00722130
    goto loc_0072475E;  // 0072472C jmp 0x0072475E
loc_0072472E:
    Push(c, c.ecx);  // 0072472E push ecx
    c.eax = c.esp + 0x20u;  // 0072472F lea eax, [esp+0x20]
    c.ecx = c.esp;  // 00724733 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00724735 mov [esp+0x04], esp
    Push(c, c.eax);  // 00724739 push eax
    CallAt(c, 0x0011D5E0, 0x0072473F);  // 0072473A call 0x0011D5E0
    c.edx = R32(c.esp + 0x18u);  // 0072473F mov edx, [esp+0x18]
    Push(c, c.ecx);  // 00724743 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00724744 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00724748 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0072474A mov [esp+0x08], esp
    Push(c, c.ecx);  // 0072474E push ecx
    W32(c.eax, c.ecx);  // 0072474F mov [eax], ecx
    c.eax = c.esp;  // 00724751 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00724753 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00724757 mov [eax], edx
    CallAt(c, 0x0071D290, 0x0072475E);  // 00724759 call 0x0071D290
loc_0072475E:
    c.esp = c.esp + 0xCu;  // 0072475E add esp, 0x0C
loc_00724761:
    c.ecx = c.esp + 0x1Cu;  // 00724761 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00724765 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00724772);  // 0072476D call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00724772 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00724776 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0072477D add esp, 0x10
    return Ret(c);  // 00724780 ret
}

// BroLvl_mons1_Event9Start_WaitNotify_728820 (00728820): the texts event9_start, trigger, objective 7 complete; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_HashName, Scr_Wait; the script interface's 0x9221C4, 0x9221A4, 0x922928, 0x92216C; an SEH frame
void BroLvl_mons1_Event9Start_WaitNotify_728820(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00728820 push 0xFFFFFFFF
    Push(c, 0x3641E9u);  // 00728822 push 0x3641E9
    c.eax = R32(c.fs_base);  // 00728827 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072882D push eax
    W32(c.fs_base, c.esp);  // 0072882E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00728835 push ecx
    Push(c, c.esi);  // 00728836 push esi
    Push(c, 0x81D130u);  // 00728837 push 0x81D130
    c.ecx = c.esp + 0x8u;  // 0072883C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00728845);  // 00728840 call 0x0011EB50
    Push(c, 0x0u);  // 00728845 push 0x00
    Push(c, 0x0u);  // 00728847 push 0x00
    Push(c, 0x0u);  // 00728849 push 0x00
    c.eax = c.esp + 0x10u;  // 0072884B lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0072884F push 0xD786B4C
    Push(c, c.eax);  // 00728854 push eax
    W32(c.esp + 0x24u, 0x0u);  // 00728855 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x00728863);  // 0072885D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00728863 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00728866 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0072886A mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0072886C mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00728879);  // 00728874 call 0x0011D640
    Push(c, 0x83AA58u);  // 00728879 push 0x83AA58
    Push(c, c.ecx);  // 0072887E push ecx
    c.eax = c.esp;  // 0072887F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00728881 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 00728885 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0072888C);  // 00728887 call 0x0011E750
    c.eax = R32(0x921FDCu);  // 0072888C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00728891 add esp, 0x08
    if (c.eax != 0) {  // 00728896 jz 0x0072889D
        c.esi = c.eax + 0x4u;  // 00728898 lea esi, [eax+0x04]
        goto loc_0072889F;  // 0072889B jmp 0x0072889F
    }
    c.esi = 0u;  // 0072889D xor esi, esi
loc_0072889F:
    c.ecx = c.esp + 0x4u;  // 0072889F lea ecx, [esp+0x04]
    Push(c, 0x81AAFCu);  // 007288A3 push 0x81AAFC
    Push(c, c.ecx);  // 007288A8 push ecx
    CallAt(c, 0x0011D890, 0x007288AE);  // 007288A9 call 0x0011D890
    c.eax = R32(c.eax);  // 007288AE mov eax, [eax]
    c.edx = R32(c.esi);  // 007288B0 mov edx, [esi]
    Push(c, c.eax);  // 007288B2 push eax
    Push(c, c.edx);  // 007288B3 push edx
    CallAt(c, R32(0x9221A4u), 0x007288BA);  // 007288B4 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 007288BA mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 007288BF add esp, 0x10
    if (c.eax != 0) {  // 007288C4 jz 0x007288CB
        c.eax = c.eax + 0x4u;  // 007288C6 add eax, 0x04
        goto loc_007288CD;  // 007288C9 jmp 0x007288CD
    }
    c.eax = 0u;  // 007288CB xor eax, eax
loc_007288CD:
    c.esi = R32(c.eax);  // 007288CD mov esi, [eax]
    Push(c, 0xCu);  // 007288CF push 0x0C
    CallAt(c, R32(0x922928u), 0x007288D7);  // 007288D1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007288D7 add esp, 0x04
    if (c.eax != 0) {  // 007288DC jz 0x007288F0
        W32(c.eax, 0x7F5BA0u);  // 007288DE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6ECE00u);  // 007288E4 mov dword ptr [eax+0x04], 0x6ECE00
        W32(c.eax + 0x8u, c.esi);  // 007288EB mov [eax+0x08], esi
        goto loc_007288F2;  // 007288EE jmp 0x007288F2
    }
    c.eax = 0u;  // 007288F0 xor eax, eax
loc_007288F2:
    Push(c, 0x0u);  // 007288F2 push 0x00
    Push(c, c.eax);  // 007288F4 push eax
    Push(c, c.esi);  // 007288F5 push esi
    Push(c, 0x0u);  // 007288F6 push 0x00
    Push(c, 0x0u);  // 007288F8 push 0x00
    Push(c, 0x0u);  // 007288FA push 0x00
    CallAt(c, R32(0x92216Cu), 0x00728902);  // 007288FC call [0x0092216C]
    Push(c, 0x3F800000u);  // 00728902 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072890C);  // 00728907 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0072890C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 00728911 add esp, 0x1C
    if (c.eax != 0) {  // 00728916 jz 0x0072891D
        c.eax = c.eax + 0x4u;  // 00728918 add eax, 0x04
        goto loc_0072891F;  // 0072891B jmp 0x0072891F
    }
    c.eax = 0u;  // 0072891D xor eax, eax
loc_0072891F:
    c.esi = R32(c.eax);  // 0072891F mov esi, [eax]
    Push(c, 0xCu);  // 00728921 push 0x0C
    CallAt(c, R32(0x922928u), 0x00728929);  // 00728923 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00728929 add esp, 0x04
    if (c.eax != 0) {  // 0072892E jz 0x00728942
        W32(c.eax, 0x7F5BA0u);  // 00728930 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x727FC0u);  // 00728936 mov dword ptr [eax+0x04], 0x727FC0
        W32(c.eax + 0x8u, c.esi);  // 0072893D mov [eax+0x08], esi
        goto loc_00728944;  // 00728940 jmp 0x00728944
    }
    c.eax = 0u;  // 00728942 xor eax, eax
loc_00728944:
    Push(c, 0x0u);  // 00728944 push 0x00
    Push(c, c.eax);  // 00728946 push eax
    Push(c, c.esi);  // 00728947 push esi
    Push(c, 0x0u);  // 00728948 push 0x00
    Push(c, 0x0u);  // 0072894A push 0x00
    Push(c, 0x0u);  // 0072894C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00728954);  // 0072894E call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 00728954 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 00728958 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0072895B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00728962 pop esi
    c.esp = c.esp + 0x10u;  // 00728963 add esp, 0x10
    return Ret(c);  // 00728966 ret
}

// BroLvl_kasserine_pass_WaitTillLoop_6E55F0_MONS1 (006E55F0): calls ScrHandle_GetString2AA0, ScriptString_Release, Scr_WaitTill; the script interface's 0x922188, 0x922210, 0x922220, 0x9221C4, 0x922928, 0x92216C, 0x92272C; a loop; an SEH frame (the same code as BroLvl_kasserine_pass_WaitTillLoop_4F4730, 0x004F4730, of KASSPASS)
void BroLvl_kasserine_pass_WaitTillLoop_6E55F0_MONS1(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006E55F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006E55F6 push 0xFFFFFFFF
    Push(c, 0x3608E6u);  // 006E55F8 push 0x3608E6
    Push(c, c.eax);  // 006E55FD push eax
    W32(c.fs_base, c.esp);  // 006E55FE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 006E5605 push ebx
    Push(c, c.ebp);  // 006E5606 push ebp
    Push(c, c.esi);  // 006E5607 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 006E5608 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 006E560C push edi
    Push(c, 0x6730AE8u);  // 006E560D push 0x6730AE8
    Push(c, c.esi);  // 006E5612 push esi
    CallAt(c, R32(0x922188u), 0x006E5619);  // 006E5613 call [0x00922188]
    Push(c, c.esi);  // 006E5619 push esi
    CallAt(c, R32(0x922210u), 0x006E5620);  // 006E561A call [0x00922210]
    c.esp = c.esp + 0xCu;  // 006E5620 add esp, 0x0C
    if (c.eax == 0) goto loc_006E56F0;  // 006E5625 jz 0x006E56F0
    Push(c, c.esi);  // 006E562B push esi
    CallAt(c, R32(0x922220u), 0x006E5632);  // 006E562C call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006E5632 add esp, 0x04
    if (c.eax == 0) goto loc_006E56F0;  // 006E5637 jz 0x006E56F0
    c.eax = c.esp + 0x20u;  // 006E563D lea eax, [esp+0x20]
    Push(c, c.eax);  // 006E5641 push eax
    c.ecx = c.esp + 0x28u;  // 006E5642 lea ecx, [esp+0x28]
    CallAt(c, 0x00119A80, 0x006E564B);  // 006E5646 call 0x00119A80
    Push(c, 0x0u);  // 006E564B push 0x00
    Push(c, 0x0u);  // 006E564D push 0x00
    Push(c, 0x0u);  // 006E564F push 0x00
    Push(c, 0xD786B4Cu);  // 006E5651 push 0xD786B4C
    Push(c, c.eax);  // 006E5656 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006E5657 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006E5665);  // 006E565F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E5665 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 006E5668 lea ecx, [esp+0x20]
    c.edi = c.eax;  // 006E566C mov edi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006E566E mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E567B);  // 006E5676 call 0x0011D640
    c.ebx = 0x32304Cu;  // 006E567B mov ebx, 0x32304C
    c.ebp = 0xCE270885u;  // 006E5680 mov ebp, 0xCE270885
loc_006E5685:
    Push(c, 0x10u);  // 006E5685 push 0x10
    CallAt(c, R32(0x922928u), 0x006E568D);  // 006E5687 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006E568D add esp, 0x04
    if (c.eax != 0) {  // 006E5692 jz 0x006E56AD
        c.ecx = R32(c.esp + 0x24u);  // 006E5694 mov ecx, [esp+0x24]
        W32(c.eax, 0x7F4AACu);  // 006E5698 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x1B5280u);  // 006E569E mov dword ptr [eax+0x04], 0x1B5280
        W32(c.eax + 0x8u, c.esi);  // 006E56A5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 006E56A8 mov [eax+0x0C], ecx
        goto loc_006E56AF;  // 006E56AB jmp 0x006E56AF
    }
    c.eax = 0u;  // 006E56AD xor eax, eax
loc_006E56AF:
    Push(c, 0x0u);  // 006E56AF push 0x00
    Push(c, c.eax);  // 006E56B1 push eax
    Push(c, c.esi);  // 006E56B2 push esi
    Push(c, 0x0u);  // 006E56B3 push 0x00
    Push(c, 0x0u);  // 006E56B5 push 0x00
    Push(c, 0x0u);  // 006E56B7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006E56BF);  // 006E56B9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006E56BF add esp, 0x18
    Push(c, c.ebx);  // 006E56C2 push ebx
    Push(c, c.ecx);  // 006E56C3 push ecx
    c.eax = c.esp;  // 006E56C4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006E56C6 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 006E56CA mov [eax], esi
    CallAt(c, 0x0011E570, 0x006E56D1);  // 006E56CC call 0x0011E570
    Push(c, c.edi);  // 006E56D1 push edi
    Push(c, c.esi);  // 006E56D2 push esi
    CallAt(c, R32(0x92272Cu), 0x006E56D9);  // 006E56D3 call [0x0092272C]
    c.esp = c.esp + 0x10u;  // 006E56D9 add esp, 0x10
    Push(c, c.ebp);  // 006E56DC push ebp
    Push(c, c.ecx);  // 006E56DD push ecx
    c.eax = c.esp;  // 006E56DE mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006E56E0 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 006E56E4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006E56EB);  // 006E56E6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006E56EB add esp, 0x08
    goto loc_006E5685;  // 006E56EE jmp 0x006E5685
loc_006E56F0:
    c.ecx = R32(c.esp + 0x10u);  // 006E56F0 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006E56F4 pop edi
    c.esi = Pop(c);  // 006E56F5 pop esi
    c.ebp = Pop(c);  // 006E56F6 pop ebp
    W32(c.fs_base, c.ecx);  // 006E56F7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E56FE pop ebx
    c.esp = c.esp + 0xCu;  // 006E56FF add esp, 0x0C
    return Ret(c);  // 006E5702 ret
}

// BroLvl_piano_lupo_WaitLoop_6EDCE0_MONS1 (006EDCE0): a piece of FUN_006266a0 (+0xB0); calls Scr_Wait, DynArray_Resize, Scr_Free; the script interface's 0x922210, 0x922B94; a loop; an SEH frame (the same code as BroLvl_piano_lupo_WaitLoop_626750, 0x00626750, of PIANLUPO)
void BroLvl_piano_lupo_WaitLoop_6EDCE0_MONS1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006EDCE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006EDCE6 push 0xFFFFFFFF
    Push(c, 0x3610B3u);  // 006EDCE8 push 0x3610B3
    Push(c, c.eax);  // 006EDCED push eax
    W32(c.fs_base, c.esp);  // 006EDCEE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 006EDCF5 push ebx
    Push(c, c.ebp);  // 006EDCF6 push ebp
    Push(c, c.esi);  // 006EDCF7 push esi
    Push(c, c.edi);  // 006EDCF8 push edi
    c.ecx = R32(c.esp + 0x34u);  // 006EDCF9 mov ecx, [esp+0x34]
    c.ebx = 0u;  // 006EDCFD xor ebx, ebx
    W32(c.esp + 0x34u, c.ecx);  // 006EDCFF mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006EDD03 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006EDD10 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 006EDD14 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 006EDD18 jnp 0x006EDD23
        Push(c, c.ecx);  // 006EDD1A push ecx
        CallAt(c, 0x0011E4F0, 0x006EDD20);  // 006EDD1B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006EDD20 add esp, 0x04
    }
    c.edx = R32(c.esp + 0x2Cu);  // 006EDD23 mov edx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x24u);  // 006EDD27 mov ebp, [esp+0x24]
    c.eax = 0u;  // 006EDD2B xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EDD2F setnle al
    if (c.eax == c.ebx) goto loc_006EDDB9;  // 006EDD34 jz 0x006EDDB9
    c.esi = 0x1u;  // 006EDD3A mov esi, 0x01
loc_006EDD40:
    c.ecx = R32(c.esp + 0x2Cu);  // 006EDD40 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006EDD44 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006EDD49 jb 0x006EDD5D
        c.eax = c.esi + 0x3u;  // 006EDD4B lea eax, [esi+0x03]
        Push(c, c.eax);  // 006EDD4E push eax
        Push(c, c.esi);  // 006EDD4F push esi
        c.ecx = c.esp + 0x2Cu;  // 006EDD50 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006EDD59);  // 006EDD54 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006EDD59 mov ebp, [esp+0x24]
    }
    c.edi = c.ebx + c.ebp * 1;  // 006EDD5D lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 006EDD60 mov eax, edi
    c.eax = R32(c.eax);  // 006EDD62 mov eax, [eax]
    Push(c, c.eax);  // 006EDD64 push eax
    CallAt(c, R32(0x922210u), 0x006EDD6B);  // 006EDD65 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006EDD6B add esp, 0x04
    if (c.eax != 0) {  // 006EDD70 jz 0x006EDDA3
        c.ecx = R32(c.esp + 0x2Cu);  // 006EDD72 mov ecx, [esp+0x2C]
        c.eax = c.esi - 0x1u;  // 006EDD76 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006EDD7B jb 0x006EDD92
            c.ecx = c.esi + 0x3u;  // 006EDD7D lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 006EDD80 push ecx
            Push(c, c.esi);  // 006EDD81 push esi
            c.ecx = c.esp + 0x2Cu;  // 006EDD82 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x006EDD8B);  // 006EDD86 call 0x00015A90
            c.ebp = R32(c.esp + 0x24u);  // 006EDD8B mov ebp, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 006EDD8F lea edi, [ebx+ebp*1]
        }
        c.edx = R32(c.esp + 0x30u);  // 006EDD92 mov edx, [esp+0x30]
        c.eax = R32(c.edi);  // 006EDD96 mov eax, [edi]
        Push(c, c.edx);  // 006EDD98 push edx
        Push(c, c.eax);  // 006EDD99 push eax
        CallAt(c, R32(0x922B94u), 0x006EDDA0);  // 006EDD9A call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 006EDDA0 add esp, 0x08
    }
    c.edx = R32(c.esp + 0x2Cu);  // 006EDDA3 mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 006EDDA7 inc esi
    c.eax = 0u;  // 006EDDA8 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 006EDDAA add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 006EDDAD lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 006EDDB2 setl al
    if (c.eax != 0) goto loc_006EDD40;  // 006EDDB7 jnz 0x006EDD40
loc_006EDDB9:
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006EDDBB mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 006EDDC3 jz 0x006EDDCE
        Push(c, c.ebp);  // 006EDDC5 push ebp
        CallAt(c, 0x002F5E10, 0x006EDDCB);  // 006EDDC6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EDDCB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006EDDCE mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006EDDD2 pop edi
    c.esi = Pop(c);  // 006EDDD3 pop esi
    c.ebp = Pop(c);  // 006EDDD4 pop ebp
    W32(c.fs_base, c.ecx);  // 006EDDD5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EDDDC pop ebx
    c.esp = c.esp + 0xCu;  // 006EDDDD add esp, 0x0C
    return Ret(c);  // 006EDDE0 ret
}

// BroLvl_piano_lupo_WaitLoop_6EDDF0_MONS1 (006EDDF0): a piece of FUN_006266a0 (+0xB0); calls Scr_Wait, DynArray_Resize, Scr_Free; the script interface's 0x922210, 0x922C5C; a loop; an SEH frame (the same code as BroLvl_piano_lupo_WaitLoop_626750, 0x00626750, of PIANLUPO)
void BroLvl_piano_lupo_WaitLoop_6EDDF0_MONS1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006EDDF0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006EDDF6 push 0xFFFFFFFF
    Push(c, 0x3610C5u);  // 006EDDF8 push 0x3610C5
    Push(c, c.eax);  // 006EDDFD push eax
    W32(c.fs_base, c.esp);  // 006EDDFE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 006EDE05 push ebx
    Push(c, c.ebp);  // 006EDE06 push ebp
    Push(c, c.esi);  // 006EDE07 push esi
    Push(c, c.edi);  // 006EDE08 push edi
    c.ecx = R32(c.esp + 0x34u);  // 006EDE09 mov ecx, [esp+0x34]
    c.ebx = 0u;  // 006EDE0D xor ebx, ebx
    W32(c.esp + 0x34u, c.ecx);  // 006EDE0F mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006EDE13 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006EDE20 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 006EDE24 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 006EDE28 jnp 0x006EDE33
        Push(c, c.ecx);  // 006EDE2A push ecx
        CallAt(c, 0x0011E4F0, 0x006EDE30);  // 006EDE2B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006EDE30 add esp, 0x04
    }
    c.edx = R32(c.esp + 0x2Cu);  // 006EDE33 mov edx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x24u);  // 006EDE37 mov ebp, [esp+0x24]
    c.eax = 0u;  // 006EDE3B xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EDE3F setnle al
    if (c.eax == c.ebx) goto loc_006EDEC9;  // 006EDE44 jz 0x006EDEC9
    c.esi = 0x1u;  // 006EDE4A mov esi, 0x01
loc_006EDE50:
    c.ecx = R32(c.esp + 0x2Cu);  // 006EDE50 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006EDE54 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006EDE59 jb 0x006EDE6D
        c.eax = c.esi + 0x3u;  // 006EDE5B lea eax, [esi+0x03]
        Push(c, c.eax);  // 006EDE5E push eax
        Push(c, c.esi);  // 006EDE5F push esi
        c.ecx = c.esp + 0x2Cu;  // 006EDE60 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006EDE69);  // 006EDE64 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006EDE69 mov ebp, [esp+0x24]
    }
    c.edi = c.ebx + c.ebp * 1;  // 006EDE6D lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 006EDE70 mov eax, edi
    c.eax = R32(c.eax);  // 006EDE72 mov eax, [eax]
    Push(c, c.eax);  // 006EDE74 push eax
    CallAt(c, R32(0x922210u), 0x006EDE7B);  // 006EDE75 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006EDE7B add esp, 0x04
    if (c.eax != 0) {  // 006EDE80 jz 0x006EDEB3
        c.ecx = R32(c.esp + 0x2Cu);  // 006EDE82 mov ecx, [esp+0x2C]
        c.eax = c.esi - 0x1u;  // 006EDE86 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006EDE8B jb 0x006EDEA2
            c.ecx = c.esi + 0x3u;  // 006EDE8D lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 006EDE90 push ecx
            Push(c, c.esi);  // 006EDE91 push esi
            c.ecx = c.esp + 0x2Cu;  // 006EDE92 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x006EDE9B);  // 006EDE96 call 0x00015A90
            c.ebp = R32(c.esp + 0x24u);  // 006EDE9B mov ebp, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 006EDE9F lea edi, [ebx+ebp*1]
        }
        c.edx = R32(c.esp + 0x30u);  // 006EDEA2 mov edx, [esp+0x30]
        c.eax = R32(c.edi);  // 006EDEA6 mov eax, [edi]
        Push(c, c.edx);  // 006EDEA8 push edx
        Push(c, c.eax);  // 006EDEA9 push eax
        CallAt(c, R32(0x922C5Cu), 0x006EDEB0);  // 006EDEAA call [0x00922C5C]
        c.esp = c.esp + 0x8u;  // 006EDEB0 add esp, 0x08
    }
    c.edx = R32(c.esp + 0x2Cu);  // 006EDEB3 mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 006EDEB7 inc esi
    c.eax = 0u;  // 006EDEB8 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 006EDEBA add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 006EDEBD lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 006EDEC2 setl al
    if (c.eax != 0) goto loc_006EDE50;  // 006EDEC7 jnz 0x006EDE50
loc_006EDEC9:
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006EDECB mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 006EDED3 jz 0x006EDEDE
        Push(c, c.ebp);  // 006EDED5 push ebp
        CallAt(c, 0x002F5E10, 0x006EDEDB);  // 006EDED6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EDEDB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006EDEDE mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006EDEE2 pop edi
    c.esi = Pop(c);  // 006EDEE3 pop esi
    c.ebp = Pop(c);  // 006EDEE4 pop ebp
    W32(c.fs_base, c.ecx);  // 006EDEE5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EDEEC pop ebx
    c.esp = c.esp + 0xCu;  // 006EDEED add esp, 0x0C
    return Ret(c);  // 006EDEF0 ret
}

// BroLvl_piano_lupo_WaitLoop_6EE010_MONS1 (006EE010): a piece of FUN_006266a0 (+0xB0); calls Scr_Wait, DynArray_Resize, Scr_Free; the script interface's 0x922210, 0x922D0C; a loop; an SEH frame (the same code as BroLvl_piano_lupo_WaitLoop_626750, 0x00626750, of PIANLUPO)
void BroLvl_piano_lupo_WaitLoop_6EE010_MONS1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006EE010 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006EE016 push 0xFFFFFFFF
    Push(c, 0x3610E9u);  // 006EE018 push 0x3610E9
    Push(c, c.eax);  // 006EE01D push eax
    W32(c.fs_base, c.esp);  // 006EE01E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 006EE025 push ebx
    Push(c, c.ebp);  // 006EE026 push ebp
    Push(c, c.esi);  // 006EE027 push esi
    Push(c, c.edi);  // 006EE028 push edi
    c.ecx = R32(c.esp + 0x34u);  // 006EE029 mov ecx, [esp+0x34]
    c.ebx = 0u;  // 006EE02D xor ebx, ebx
    W32(c.esp + 0x34u, c.ecx);  // 006EE02F mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006EE033 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006EE040 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 006EE044 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 006EE048 jnp 0x006EE053
        Push(c, c.ecx);  // 006EE04A push ecx
        CallAt(c, 0x0011E4F0, 0x006EE050);  // 006EE04B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006EE050 add esp, 0x04
    }
    c.edx = R32(c.esp + 0x2Cu);  // 006EE053 mov edx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x24u);  // 006EE057 mov ebp, [esp+0x24]
    c.eax = 0u;  // 006EE05B xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EE05F setnle al
    if (c.eax == c.ebx) goto loc_006EE0E9;  // 006EE064 jz 0x006EE0E9
    c.esi = 0x1u;  // 006EE06A mov esi, 0x01
loc_006EE070:
    c.ecx = R32(c.esp + 0x2Cu);  // 006EE070 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006EE074 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006EE079 jb 0x006EE08D
        c.eax = c.esi + 0x3u;  // 006EE07B lea eax, [esi+0x03]
        Push(c, c.eax);  // 006EE07E push eax
        Push(c, c.esi);  // 006EE07F push esi
        c.ecx = c.esp + 0x2Cu;  // 006EE080 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006EE089);  // 006EE084 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006EE089 mov ebp, [esp+0x24]
    }
    c.edi = c.ebx + c.ebp * 1;  // 006EE08D lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 006EE090 mov eax, edi
    c.eax = R32(c.eax);  // 006EE092 mov eax, [eax]
    Push(c, c.eax);  // 006EE094 push eax
    CallAt(c, R32(0x922210u), 0x006EE09B);  // 006EE095 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006EE09B add esp, 0x04
    if (c.eax != 0) {  // 006EE0A0 jz 0x006EE0D3
        c.ecx = R32(c.esp + 0x2Cu);  // 006EE0A2 mov ecx, [esp+0x2C]
        c.eax = c.esi - 0x1u;  // 006EE0A6 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006EE0AB jb 0x006EE0C2
            c.ecx = c.esi + 0x3u;  // 006EE0AD lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 006EE0B0 push ecx
            Push(c, c.esi);  // 006EE0B1 push esi
            c.ecx = c.esp + 0x2Cu;  // 006EE0B2 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x006EE0BB);  // 006EE0B6 call 0x00015A90
            c.ebp = R32(c.esp + 0x24u);  // 006EE0BB mov ebp, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 006EE0BF lea edi, [ebx+ebp*1]
        }
        c.edx = R32(c.esp + 0x30u);  // 006EE0C2 mov edx, [esp+0x30]
        c.eax = R32(c.edi);  // 006EE0C6 mov eax, [edi]
        Push(c, c.edx);  // 006EE0C8 push edx
        Push(c, c.eax);  // 006EE0C9 push eax
        CallAt(c, R32(0x922D0Cu), 0x006EE0D0);  // 006EE0CA call [0x00922D0C]
        c.esp = c.esp + 0x8u;  // 006EE0D0 add esp, 0x08
    }
    c.edx = R32(c.esp + 0x2Cu);  // 006EE0D3 mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 006EE0D7 inc esi
    c.eax = 0u;  // 006EE0D8 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 006EE0DA add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 006EE0DD lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 006EE0E2 setl al
    if (c.eax != 0) goto loc_006EE070;  // 006EE0E7 jnz 0x006EE070
loc_006EE0E9:
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006EE0EB mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 006EE0F3 jz 0x006EE0FE
        Push(c, c.ebp);  // 006EE0F5 push ebp
        CallAt(c, 0x002F5E10, 0x006EE0FB);  // 006EE0F6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EE0FB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006EE0FE mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006EE102 pop edi
    c.esi = Pop(c);  // 006EE103 pop esi
    c.ebp = Pop(c);  // 006EE104 pop ebp
    W32(c.fs_base, c.ecx);  // 006EE105 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EE10C pop ebx
    c.esp = c.esp + 0xCu;  // 006EE10D add esp, 0x0C
    return Ret(c);  // 006EE110 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D39DA) { decomp::BroLvl_mons1_WaitFramesLoop_6D39DA(ctx); }
DECOMP_FUNC(006D3D90) { decomp::BroLvl_mons1_HouseFence_WaitNotify_6D3D90(ctx); }
DECOMP_FUNC(006D4860) { decomp::BroLvl_mons1_IndianaJonesRotate_WaitLoop_6D4860(ctx); }
DECOMP_FUNC(006DD1A0) { decomp::BroLvl_mons1_Event5Lines_WaitTill_6DD1A0(ctx); }
DECOMP_FUNC(006DDCF0) { decomp::BroLvl_mons1_Event6CompanyLines_Wait_6DDCF0(ctx); }
DECOMP_FUNC(006DEAB0) { decomp::BroLvl_mons1_CheckGarandBazooka_WaitLoop_6DEAB0(ctx); }
DECOMP_FUNC(006DED20) { decomp::BroLvl_mons1_WaitLoop_6DED20(ctx); }
DECOMP_FUNC(006DF880) { decomp::BroLvl_mons1_WaitTillLoop_6DF880(ctx); }
DECOMP_FUNC(006EB698) { decomp::BroLvl_mons1_SniperAreaMood_WaitNotifyLoop_6EB698(ctx); }
DECOMP_FUNC(006F1500) { decomp::BroLvl_mons1_WaitLoop_6F1500(ctx); }
DECOMP_FUNC(006F8140) { decomp::BroLvl_mons1_event3_reactionDialogue_Wait_6F8140(ctx); }
DECOMP_FUNC(006FA720) { decomp::BroLvl_mons1_DeleteOnTrigger_WaitNotify_6FA720(ctx); }
DECOMP_FUNC(0071AAB0) { decomp::BroLvl_mons1_WaitTillLoop_71AAB0(ctx); }
DECOMP_FUNC(00724650) { decomp::BroLvl_mons1_DroneMountVehicle_RunOn_724650(ctx); }
DECOMP_FUNC(00728820) { decomp::BroLvl_mons1_Event9Start_WaitNotify_728820(ctx); }
DECOMP_FUNC(006E55F0) { decomp::BroLvl_kasserine_pass_WaitTillLoop_6E55F0_MONS1(ctx); }
DECOMP_FUNC(006EDCE0) { decomp::BroLvl_piano_lupo_WaitLoop_6EDCE0_MONS1(ctx); }
DECOMP_FUNC(006EDDF0) { decomp::BroLvl_piano_lupo_WaitLoop_6EDDF0_MONS1(ctx); }
DECOMP_FUNC(006EE010) { decomp::BroLvl_piano_lupo_WaitLoop_6EE010_MONS1(ctx); }
