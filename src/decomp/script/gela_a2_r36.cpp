// script / GELA mission section, agent 2 round 36: gela level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_gela_Spawn_WaitFrames_script_origin (005B7E10): calls the script interface's GScr_Spawn ("script_origin") (3 times), Scr_WaitFrames; in an SEH frame, its script strings released
void BroLvl_gela_Spawn_WaitFrames_script_origin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B7E10 push 0xFFFFFFFF
    Push(c, 0x34E918u);  // 005B7E12 push 0x34E918
    c.eax = R32(c.fs_base);  // 005B7E17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B7E1D push eax
    W32(c.fs_base, c.esp);  // 005B7E1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005B7E25 sub esp, 0x20
    Push(c, 0x83AB88u);  // 005B7E28 push 0x83AB88
    c.ecx = c.esp + 0x4u;  // 005B7E2D lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005B7E36);  // 005B7E31 call 0x0011EB50
    LoadSS(c, 0, R32(0x808758u));  // 005B7E36 movss xmm0, dword ptr [0x00808758]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 005B7E3E movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x808754u));  // 005B7E44 movss xmm0, dword ptr [0x00808754]
    Push(c, 0x0u);  // 005B7E4C push 0x00
    c.eax = c.esp + 0xCu;  // 005B7E4E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005B7E52 push eax
    c.ecx = c.esp + 0x8u;  // 005B7E53 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005B7E57 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x808750u));  // 005B7E5D movss xmm0, dword ptr [0x00808750]
    Push(c, c.ecx);  // 005B7E65 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 005B7E66 mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005B7E6E movss [esp+0x1C], xmm0
    CallAt(c, R32(0x9222F0u), 0x005B7E7A);  // 005B7E74 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005B7E7A add esp, 0x0C
    c.ecx = c.esp;  // 005B7E7D lea ecx, [esp]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005B7E80 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B7E8D);  // 005B7E88 call 0x0011D640
    Push(c, 0x83AB88u);  // 005B7E8D push 0x83AB88
    c.ecx = c.esp + 0x4u;  // 005B7E92 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005B7E9B);  // 005B7E96 call 0x0011EB50
    LoadSS(c, 0, R32(0x80874Cu));  // 005B7E9B movss xmm0, dword ptr [0x0080874C]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 005B7EA3 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x808748u));  // 005B7EA9 movss xmm0, dword ptr [0x00808748]
    Push(c, 0x0u);  // 005B7EB1 push 0x00
    c.edx = c.esp + 0xCu;  // 005B7EB3 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005B7EB7 push edx
    c.eax = c.esp + 0x8u;  // 005B7EB8 lea eax, [esp+0x08]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005B7EBC movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83F014u));  // 005B7EC2 movss xmm0, dword ptr [0x0083F014]
    Push(c, c.eax);  // 005B7ECA push eax
    W32(c.esp + 0x34u, 0x1u);  // 005B7ECB mov dword ptr [esp+0x34], 0x01
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005B7ED3 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x9222F0u), 0x005B7EDF);  // 005B7ED9 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005B7EDF add esp, 0x0C
    c.ecx = c.esp;  // 005B7EE2 lea ecx, [esp]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005B7EE5 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B7EF2);  // 005B7EED call 0x0011D640
    Push(c, 0x83AB88u);  // 005B7EF2 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 005B7EF7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B7F00);  // 005B7EFB call 0x0011EB50
    LoadSS(c, 0, R32(0x808744u));  // 005B7F00 movss xmm0, dword ptr [0x00808744]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005B7F08 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x808740u));  // 005B7F0E movss xmm0, dword ptr [0x00808740]
    Push(c, 0x0u);  // 005B7F16 push 0x00
    c.ecx = c.esp + 0x18u;  // 005B7F18 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005B7F1C push ecx
    c.edx = c.esp + 0xCu;  // 005B7F1D lea edx, [esp+0x0C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005B7F21 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x7F7688u));  // 005B7F27 movss xmm0, dword ptr [0x007F7688]
    Push(c, c.edx);  // 005B7F2F push edx
    W32(c.esp + 0x34u, 0x2u);  // 005B7F30 mov dword ptr [esp+0x34], 0x02
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005B7F38 movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222F0u), 0x005B7F44);  // 005B7F3E call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005B7F44 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 005B7F47 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005B7F4B mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B7F58);  // 005B7F53 call 0x0011D640
    Push(c, 0x1u);  // 005B7F58 push 0x01
    CallAt(c, 0x0011E540, 0x005B7F5F);  // 005B7F5A call 0x0011E540
    c.ecx = R32(c.esp + 0x24u);  // 005B7F5F mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 005B7F63 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 005B7F6A add esp, 0x30
    return Ret(c);  // 005B7F6D ret
}

// BroLvl_gela_EndOn_RandomFloatRange (005B81D0): calls the script interface's Scr_EndOn, the script interface's Scr_RandomFloatRange, BroScr_StartAnimFaceWait, Scr_WaitTill, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_gela_EndOn_RandomFloatRange(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B81D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005B81D6 push 0xFFFFFFFF
    Push(c, 0x34E95Eu);  // 005B81D8 push 0x34E95E
    Push(c, c.eax);  // 005B81DD push eax
    c.eax = R32(0x921EBCu);  // 005B81DE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005B81E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005B81EA sub esp, 0x08
    ua = c.eax;
    Push(c, c.ebx);  // 005B81EF push ebx
    Push(c, c.ebp);  // 005B81F0 push ebp
    Push(c, c.esi);  // 005B81F1 push esi
    Push(c, c.edi);  // 005B81F2 push edi
    if (ua != 0) {  // 005B81F3 jz 0x005B81FA
        c.eax = c.eax + 0x4u;  // 005B81F5 add eax, 0x04
        goto loc_005B81FC;  // 005B81F8 jmp 0x005B81FC
    }
    c.eax = 0u;  // 005B81FA xor eax, eax
loc_005B81FC:
    c.eax = R32(c.eax);  // 005B81FC mov eax, [eax]
    Push(c, 0xA2CE57Bu);  // 005B81FE push 0xA2CE57B
    Push(c, c.eax);  // 005B8203 push eax
    CallAt(c, R32(0x922188u), 0x005B820A);  // 005B8204 call [0x00922188]
    c.edi = R32(0x8C98FCu);  // 005B820A mov edi, [0x008C98FC]
    c.esi = R32(c.esp + 0x30u);  // 005B8210 mov esi, [esp+0x30]
    c.ebx = 0x9C57F1F5u;  // 005B8214 mov ebx, 0x9C57F1F5
    c.esp = c.esp + 0x8u;  // 005B8219 add esp, 0x08
    c.ebp = c.ebx;  // 005B821C mov ebp, ebx
    c.edi = c.edi;  // 005B821E mov edi, edi
loc_005B8220:
    Push(c, 0x3F400000u);  // 005B8220 push 0x3F400000
    Push(c, 0x3E800000u);  // 005B8225 push 0x3E800000
    CallAt(c, R32(0x922238u), 0x005B8230);  // 005B822A call [0x00922238]
    c.eax = R32(0x922EA4u);  // 005B8230 mov eax, [0x00922EA4]
    c.esp = c.esp + 0x8u;  // 005B8235 add esp, 0x08
    Push(c, c.eax);  // 005B8238 push eax
    Push(c, c.ecx);  // 005B8239 push ecx
    c.ecx = c.esp;  // 005B823A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005B823C mov [esp+0x18], esp
    FstpF(c, c.esp + 0x30u);  // 005B8240 fstp [esp+0x30]
    Push(c, 0x922E90u);  // 005B8244 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x005B824E);  // 005B8249 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EB20u));  // 005B824E movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 005B8256 push ebx
    Push(c, c.ecx);  // 005B8257 push ecx
    W32(c.esp + 0x24u, c.esp);  // 005B8258 mov [esp+0x24], esp
    c.eax = c.esp;  // 005B825C mov eax, esp
    Push(c, c.ecx);  // 005B825E push ecx
    c.ecx = c.esp;  // 005B825F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005B8261 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 005B8265 push 0x922E90
    W32(c.esp + 0x38u, 0x0u);  // 005B826A mov dword ptr [esp+0x38], 0x00
    W32(c.eax, c.xmm[0].u[0]);  // 005B8272 movss [eax], xmm0
    CallAt(c, 0x0011D5E0, 0x005B827B);  // 005B8276 call 0x0011D5E0
    Push(c, c.edi);  // 005B827B push edi
    Push(c, c.ecx);  // 005B827C push ecx
    c.eax = c.esp;  // 005B827D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005B827F mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005B8283 mov [eax], esi
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005B8285 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x001C7600, 0x005B8292);  // 005B828D call 0x001C7600
    c.esp = c.esp + 0x1Cu;  // 005B8292 add esp, 0x1C
    Push(c, c.ebp);  // 005B8295 push ebp
    Push(c, c.ecx);  // 005B8296 push ecx
    c.eax = c.esp;  // 005B8297 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005B8299 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005B829D mov [eax], esi
    CallAt(c, 0x0011E570, 0x005B82A4);  // 005B829F call 0x0011E570
    c.ecx = R32(c.esp + 0x30u);  // 005B82A4 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 005B82A8 push ecx
    CallAt(c, 0x0011E4F0, 0x005B82AE);  // 005B82A9 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005B82AE add esp, 0x0C
    goto loc_005B8220;  // 005B82B1 jmp 0x005B8220
}

// BroLvl_gela_GetNode_EndOn_targetname (005B82C0): calls the script interface's GScr_GetNode ("targetname", "jl311"), the script interface's Scr_EndOn, the script interface's ScrPathNode_GetAngles, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the byte +0x4C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_GetNode_EndOn_targetname(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B82C0 push 0xFFFFFFFF
    Push(c, 0x34E978u);  // 005B82C2 push 0x34E978
    c.eax = R32(c.fs_base);  // 005B82C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B82CD push eax
    W32(c.fs_base, c.esp);  // 005B82CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 005B82D5 sub esp, 0x2C
    Push(c, c.esi);  // 005B82D8 push esi
    Push(c, c.edi);  // 005B82D9 push edi
    Push(c, 0x82DDA8u);  // 005B82DA push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 005B82DF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B82E8);  // 005B82E3 call 0x0011EB50
    Push(c, 0x808788u);  // 005B82E8 push 0x808788
    c.ecx = c.esp + 0xCu;  // 005B82ED lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0x0u);  // 005B82F1 mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011EB50, 0x005B82FE);  // 005B82F9 call 0x0011EB50
    Push(c, 0x0u);  // 005B82FE push 0x00
    Push(c, 0x0u);  // 005B8300 push 0x00
    c.eax = c.esp + 0x14u;  // 005B8302 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005B8306 push eax
    c.ecx = c.esp + 0x14u;  // 005B8307 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005B830B push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005B830C mov byte ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221CCu), 0x005B8317);  // 005B8311 call [0x009221CC]
    c.edi = c.eax;  // 005B8317 mov edi, eax
    c.esp = c.esp + 0x10u;  // 005B8319 add esp, 0x10
    if (c.edi == 0xFFFFFFFFu) {  // 005B831F jnz 0x005B8323
        c.edi = 0u;  // 005B8321 xor edi, edi
    }
    c.ecx = c.esp + 0x8u;  // 005B8323 lea ecx, [esp+0x08]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 005B8327 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x005B8331);  // 005B832C call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005B8331 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005B8335 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8342);  // 005B833D call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005B8342 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005B8349 jz 0x005B8350
        c.eax = c.eax + 0x4u;  // 005B834B add eax, 0x04
        goto loc_005B8352;  // 005B834E jmp 0x005B8352
    }
    c.eax = 0u;  // 005B8350 xor eax, eax
loc_005B8352:
    c.eax = R32(c.eax);  // 005B8352 mov eax, [eax]
    Push(c, 0xE1048244u);  // 005B8354 push 0xE1048244
    Push(c, c.eax);  // 005B8359 push eax
    CallAt(c, R32(0x922188u), 0x005B8360);  // 005B835A call [0x00922188]
    LoadSS(c, 0, R32(0x808784u));  // 005B8360 movss xmm0, dword ptr [0x00808784]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005B8368 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x808780u));  // 005B836E movss xmm0, dword ptr [0x00808780]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005B8376 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x80877Cu));  // 005B837C movss xmm0, dword ptr [0x0080877C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005B8384 movss [esp+0x2C], xmm0
    c.esi = 0x54E3B2B6u;  // 005B838A mov esi, 0x54E3B2B6
loc_005B838F:
    c.esp = c.esp + 0x8u;  // 005B838F add esp, 0x08
    c.edx = c.esp + 0x28u;  // 005B8392 lea edx, [esp+0x28]
    Push(c, c.edi);  // 005B8396 push edi
    Push(c, c.edx);  // 005B8397 push edx
    CallAt(c, R32(0x922AC0u), 0x005B839E);  // 005B8398 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 005B839E mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 005B83A0 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 005B83A4 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005B83A7 mov ecx, [0x00921EBC]
    W32(c.esp + 0x1Cu, c.edx);  // 005B83AD mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 005B83B1 mov eax, [eax+0x08]
    c.edx = R32(0x8C98D8u);  // 005B83B4 mov edx, [0x008C98D8]
    Push(c, c.edx);  // 005B83BA push edx
    W32(c.esp + 0x24u, c.eax);  // 005B83BB mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0x8B8u);  // 005B83BF mov eax, [ecx+0x8B8]
    c.ecx = c.esp + 0x1Cu;  // 005B83C5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005B83C9 push ecx
    c.edx = c.esp + 0x2Cu;  // 005B83CA lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005B83CE push edx
    Push(c, 0x54E3B2B6u);  // 005B83CF push 0x54E3B2B6
    Push(c, c.eax);  // 005B83D4 push eax
    CallAt(c, R32(0x9224C0u), 0x005B83DB);  // 005B83D5 call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 005B83DB add esp, 0x1C
    Push(c, c.esi);  // 005B83DE push esi
    Push(c, c.ecx);  // 005B83DF push ecx
    c.ecx = R32(0x921EBCu);  // 005B83E0 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x8B8u);  // 005B83E6 mov edx, [ecx+0x8B8]
    c.eax = c.esp;  // 005B83EC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B83EE mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 005B83F2 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005B83F9);  // 005B83F4 call 0x0011E570
    goto loc_005B838F;  // 005B83F9 jmp 0x005B838F
}

// BroLvl_gela_EndOn_Wait_BAN_BLO_Thatsrightrun (005B8D50): calls the script interface's Scr_EndOn, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_Thatsrightrun"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_HAW_BLO_Watchout"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_KEL_ALC_06_Clear"); in an SEH frame, its script strings released
void BroLvl_gela_EndOn_Wait_BAN_BLO_Thatsrightrun(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005B8D50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005B8D56 push 0xFFFFFFFF
    Push(c, 0x34EA60u);  // 005B8D58 push 0x34EA60
    Push(c, c.eax);  // 005B8D5D push eax
    c.eax = R32(0x921EBCu);  // 005B8D5E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005B8D63 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005B8D6A sub esp, 0x08
    if (c.eax != 0) {  // 005B8D6F jz 0x005B8D76
        c.eax = c.eax + 0x4u;  // 005B8D71 add eax, 0x04
        goto loc_005B8D78;  // 005B8D74 jmp 0x005B8D78
    }
    c.eax = 0u;  // 005B8D76 xor eax, eax
loc_005B8D78:
    c.eax = R32(c.eax);  // 005B8D78 mov eax, [eax]
    Push(c, 0x1DA5DB7Eu);  // 005B8D7A push 0x1DA5DB7E
    Push(c, c.eax);  // 005B8D7F push eax
    CallAt(c, R32(0x922188u), 0x005B8D86);  // 005B8D80 call [0x00922188]
    Push(c, 0x40A00000u);  // 005B8D86 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005B8D90);  // 005B8D8B call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005B8D90 add esp, 0x0C
    Push(c, 0x808884u);  // 005B8D93 push 0x808884
    c.ecx = c.esp + 0x4u;  // 005B8D98 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005B8DA1);  // 005B8D9C call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005B8DA1 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005B8DA6 mov eax, [eax+0x848]
    Push(c, 0x0u);  // 005B8DAC push 0x00
    Push(c, 0x0u);  // 005B8DAE push 0x00
    c.ecx = c.esp + 0x8u;  // 005B8DB0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005B8DB4 push ecx
    Push(c, c.eax);  // 005B8DB5 push eax
    W32(c.esp + 0x20u, 0x0u);  // 005B8DB6 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x005B8DC4);  // 005B8DBE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B8DC4 add esp, 0x10
    c.ecx = c.esp;  // 005B8DC7 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005B8DCA mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8DD7);  // 005B8DD2 call 0x0011D640
    Push(c, 0x3F800000u);  // 005B8DD7 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B8DE2);  // 005B8DDC call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B8DE2 fadd [0x00808880]
    FstpF(c, c.esp);  // 005B8DE8 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B8DF0);  // 005B8DEB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B8DF0 add esp, 0x04
    Push(c, 0x808868u);  // 005B8DF3 push 0x808868
    c.ecx = c.esp + 0x4u;  // 005B8DF8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005B8E01);  // 005B8DFC call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B8E01 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005B8E07 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005B8E0D push 0x00
    Push(c, 0x0u);  // 005B8E0F push 0x00
    c.ecx = c.esp + 0x8u;  // 005B8E11 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005B8E15 push ecx
    Push(c, c.eax);  // 005B8E16 push eax
    W32(c.esp + 0x20u, 0x1u);  // 005B8E17 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x005B8E25);  // 005B8E1F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B8E25 add esp, 0x10
    c.ecx = c.esp;  // 005B8E28 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005B8E2B mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8E38);  // 005B8E33 call 0x0011D640
    Push(c, 0x40000000u);  // 005B8E38 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005B8E43);  // 005B8E3D call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B8E43 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005B8E49 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B8E51);  // 005B8E4C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B8E51 add esp, 0x04
    Push(c, 0x7F56E0u);  // 005B8E54 push 0x7F56E0
    c.ecx = c.esp + 0x8u;  // 005B8E59 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B8E62);  // 005B8E5D call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005B8E62 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005B8E68 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005B8E6E push 0x00
    Push(c, 0x0u);  // 005B8E70 push 0x00
    c.ecx = c.esp + 0xCu;  // 005B8E72 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B8E76 push ecx
    Push(c, c.eax);  // 005B8E77 push eax
    W32(c.esp + 0x20u, 0x2u);  // 005B8E78 mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x92220Cu), 0x005B8E86);  // 005B8E80 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005B8E86 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005B8E89 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005B8E8D mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B8E9A);  // 005B8E95 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005B8E9A mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005B8E9E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005B8EA5 add esp, 0x14
    return Ret(c);  // 005B8EA8 ret
}

// BroLvl_gela_WaitTill_PlaySound_building1_exp2 (005BAF20): calls Scr_WaitTill, the script interface's GScr_PlaySound ("building1_exp2"), Mission_StartThread13D650; in an SEH frame, its script strings released
void BroLvl_gela_WaitTill_PlaySound_building1_exp2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BAF20 push 0xFFFFFFFF
    Push(c, 0x34ED10u);  // 005BAF22 push 0x34ED10
    c.eax = R32(c.fs_base);  // 005BAF27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BAF2D push eax
    W32(c.fs_base, c.esp);  // 005BAF2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005BAF35 push ecx
    c.eax = 0xE2A210CFu;  // 005BAF36 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005BAF3B push eax
    Push(c, c.ecx);  // 005BAF3C push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 005BAF3D mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 005BAF41 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005BAF43 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 005BAF47 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005BAF4E);  // 005BAF49 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005BAF4E add esp, 0x08
    Push(c, 0x808AE0u);  // 005BAF51 push 0x808AE0
    c.ecx = c.esp + 0x18u;  // 005BAF56 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005BAF5F);  // 005BAF5A call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 005BAF5F mov eax, [esp+0x18]
    Push(c, 0x0u);  // 005BAF63 push 0x00
    Push(c, 0x0u);  // 005BAF65 push 0x00
    Push(c, 0x0u);  // 005BAF67 push 0x00
    c.edx = c.esp + 0x20u;  // 005BAF69 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005BAF6D push edx
    Push(c, c.eax);  // 005BAF6E push eax
    W32(c.esp + 0x20u, 0x0u);  // 005BAF6F mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221DCu), 0x005BAF7D);  // 005BAF77 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BAF7D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005BAF80 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005BAF84 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BAF91);  // 005BAF8C call 0x0011D640
    Push(c, c.ecx);  // 005BAF91 push ecx
    c.ecx = c.esp;  // 005BAF92 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005BAF94 mov [esp+0x04], esp
    Push(c, 0x922E90u);  // 005BAF98 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x005BAFA2);  // 005BAF9D call 0x0011D5E0
    Push(c, c.ecx);  // 005BAFA2 push ecx
    c.eax = c.esp;  // 005BAFA3 mov eax, esp
    W32(c.eax, 0x1u);  // 005BAFA5 mov dword ptr [eax], 0x01
    W32(c.esp + 0x8u, c.esp);  // 005BAFAB mov [esp+0x08], esp
    Push(c, c.ecx);  // 005BAFAF push ecx
    c.eax = c.esp;  // 005BAFB0 mov eax, esp
    W32(c.eax, 0x1u);  // 005BAFB2 mov dword ptr [eax], 0x01
    W32(c.esp + 0xCu, c.esp);  // 005BAFB8 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 005BAFBC push ecx
    c.eax = c.esp;  // 005BAFBD mov eax, esp
    W32(c.eax, 0x2u);  // 005BAFBF mov dword ptr [eax], 0x02
    W32(c.esp + 0x10u, c.esp);  // 005BAFC5 mov [esp+0x10], esp
    Push(c, c.ecx);  // 005BAFC9 push ecx
    c.eax = c.esp;  // 005BAFCA mov eax, esp
    W32(c.eax, 0x1u);  // 005BAFCC mov dword ptr [eax], 0x01
    W32(c.esp + 0x14u, c.esp);  // 005BAFD2 mov [esp+0x14], esp
    Push(c, c.ecx);  // 005BAFD6 push ecx
    c.eax = c.esp;  // 005BAFD7 mov eax, esp
    W32(c.eax, 0x4u);  // 005BAFD9 mov dword ptr [eax], 0x04
    W32(c.esp + 0x18u, c.esp);  // 005BAFDF mov [esp+0x18], esp
    Push(c, c.ecx);  // 005BAFE3 push ecx
    c.ecx = R32(0x921EBCu);  // 005BAFE4 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x7F8u);  // 005BAFEA mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 005BAFF0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005BAFF2 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005BAFF6 mov [eax], edx
    CallAt(c, 0x00145000, 0x005BAFFD);  // 005BAFF8 call 0x00145000
    c.ecx = R32(c.esp + 0x20u);  // 005BAFFD mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 005BB001 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 005BB008 add esp, 0x2C
    return Ret(c);  // 005BB00B ret
}

// BroLvl_gela_ScrWait_NotifyName_Call2FE3B0ByName_obj_1_mg_nest_cleared (005BD480): calls ScrWait_NotifyName ("obj 1 - mg nest cleared"), the script interface's Scr_Call2FE3B0ByName, the script interface's Objective_ToggleRing, ScrWait_NotifyName ("obj 1 - mg nest cleared"), the script interface's Scr_Call2FE3B0ByName, the script interface's Objective_ToggleRing, ScrWait_NotifyName ("obj 1 - mg nest cleared"), BroLvl_gela_ObjectiveThread; sets to 1 the byte +0x8A8 of an object it holds (the level object for a notify)
void BroLvl_gela_ScrWait_NotifyName_Call2FE3B0ByName_obj_1_mg_nest_cleared(X86Context& c) {
    c.eax = R32(0x921EBCu);  // 005BD480 mov eax, [0x00921EBC]
    W8(c.eax + 0x8A8u, uint8_t(0x0u));  // 005BD485 mov byte ptr [eax+0x8A8], 0x00
    c.eax = R32(0x921EBCu);  // 005BD48C mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005BD493 jz 0x005BD49A
        c.ecx = c.eax + 0x4u;  // 005BD495 lea ecx, [eax+0x04]
        goto loc_005BD49C;  // 005BD498 jmp 0x005BD49C
    }
    c.ecx = 0u;  // 005BD49A xor ecx, ecx
loc_005BD49C:
    Push(c, 0x808C88u);  // 005BD49C push 0x808C88
    Push(c, c.ecx);  // 005BD4A1 push ecx
    c.ecx = R32(c.ecx);  // 005BD4A2 mov ecx, [ecx]
    c.eax = c.esp;  // 005BD4A4 mov eax, esp
    W32(c.eax, c.ecx);  // 005BD4A6 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005BD4AD);  // 005BD4A8 call 0x0011E750
    c.edx = R32(0x922EC0u);  // 005BD4AD mov edx, [0x00922EC0]
    Push(c, c.edx);  // 005BD4B3 push edx
    Push(c, 0x11794201u);  // 005BD4B4 push 0x11794201
    Push(c, 0x2u);  // 005BD4B9 push 0x02
    CallAt(c, R32(0x9222C4u), 0x005BD4C1);  // 005BD4BB call [0x009222C4]
    Push(c, 0x2u);  // 005BD4C1 push 0x02
    CallAt(c, R32(0x9222D4u), 0x005BD4C9);  // 005BD4C3 call [0x009222D4]
    c.eax = R32(0x921EBCu);  // 005BD4C9 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005BD4CE add esp, 0x18
    if (c.eax != 0) {  // 005BD4D3 jz 0x005BD4DA
        c.ecx = c.eax + 0x4u;  // 005BD4D5 lea ecx, [eax+0x04]
        goto loc_005BD4DC;  // 005BD4D8 jmp 0x005BD4DC
    }
    c.ecx = 0u;  // 005BD4DA xor ecx, ecx
loc_005BD4DC:
    Push(c, 0x808C88u);  // 005BD4DC push 0x808C88
    Push(c, c.ecx);  // 005BD4E1 push ecx
    c.ecx = R32(c.ecx);  // 005BD4E2 mov ecx, [ecx]
    c.eax = c.esp;  // 005BD4E4 mov eax, esp
    W32(c.eax, c.ecx);  // 005BD4E6 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005BD4ED);  // 005BD4E8 call 0x0011E750
    c.edx = R32(0x922EC0u);  // 005BD4ED mov edx, [0x00922EC0]
    Push(c, c.edx);  // 005BD4F3 push edx
    Push(c, 0x11795A01u);  // 005BD4F4 push 0x11795A01
    Push(c, 0x2u);  // 005BD4F9 push 0x02
    CallAt(c, R32(0x9222C4u), 0x005BD501);  // 005BD4FB call [0x009222C4]
    Push(c, 0x2u);  // 005BD501 push 0x02
    CallAt(c, R32(0x9222D4u), 0x005BD509);  // 005BD503 call [0x009222D4]
    c.eax = R32(0x921EBCu);  // 005BD509 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005BD50E add esp, 0x18
    if (c.eax != 0) {  // 005BD513 jz 0x005BD51A
        c.ecx = c.eax + 0x4u;  // 005BD515 lea ecx, [eax+0x04]
        goto loc_005BD51C;  // 005BD518 jmp 0x005BD51C
    }
    c.ecx = 0u;  // 005BD51A xor ecx, ecx
loc_005BD51C:
    Push(c, 0x808C88u);  // 005BD51C push 0x808C88
    Push(c, c.ecx);  // 005BD521 push ecx
    c.ecx = R32(c.ecx);  // 005BD522 mov ecx, [ecx]
    c.eax = c.esp;  // 005BD524 mov eax, esp
    W32(c.eax, c.ecx);  // 005BD526 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005BD52D);  // 005BD528 call 0x0011E750
    c.edx = R32(0x921EBCu);  // 005BD52D mov edx, [0x00921EBC]
    W8(c.edx + 0x8A8u, uint8_t(0x1u));  // 005BD533 mov byte ptr [edx+0x8A8], 0x01
    c.eax = R32(0x921EBCu);  // 005BD53A mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005BD53F add esp, 0x08
    if (c.eax != 0) {  // 005BD544 jz 0x005BD54B
        c.ecx = c.eax + 0x4u;  // 005BD546 lea ecx, [eax+0x04]
        goto loc_005BD54D;  // 005BD549 jmp 0x005BD54D
    }
    c.ecx = 0u;  // 005BD54B xor ecx, ecx
loc_005BD54D:
    Push(c, c.ecx);  // 005BD54D push ecx
    c.eax = c.esp;  // 005BD54E mov eax, esp
    W32(c.eax, 0x1u);  // 005BD550 mov dword ptr [eax], 0x01
    Push(c, c.ecx);  // 005BD556 push ecx
    c.ecx = R32(c.ecx);  // 005BD557 mov ecx, [ecx]
    c.eax = c.esp;  // 005BD559 mov eax, esp
    W32(c.eax, c.ecx);  // 005BD55B mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005BD562);  // 005BD55D call 0x005BCA20
    c.esp = c.esp + 0x8u;  // 005BD562 add esp, 0x08
    return Ret(c);  // 005BD565 ret
}

// BroLvl_gela_StopwatchCountdown (005BD9B0): calls the script interface's GScr_GetCurrentZoneId, the script interface's ScrHudElem_Set_04, the script interface's ScrHudElem_Set_08, the script interface's ScrHudElem_Set_14, the script interface's ScrHudElem_Set_18, the script interface's HudElem_SetShaderTimer8 ("stopwatch"), Scr_Wait, the script interface's GScr_HudDestroy, Scr_HashName ("stopwatch countdown complete"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x42700000); in an SEH frame, its script strings released
void BroLvl_gela_StopwatchCountdown(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BD9B0 push 0xFFFFFFFF
    Push(c, 0x34EEEDu);  // 005BD9B2 push 0x34EEED
    c.eax = R32(c.fs_base);  // 005BD9B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BD9BD push eax
    W32(c.fs_base, c.esp);  // 005BD9BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BD9C5 sub esp, 0x08
    c.eax = c.esp + 0x4u;  // 005BD9C8 lea eax, [esp+0x04]
    Push(c, c.esi);  // 005BD9CC push esi
    Push(c, c.eax);  // 005BD9CD push eax
    CallAt(c, R32(0x92248Cu), 0x005BD9D4);  // 005BD9CE call [0x0092248C]
    c.eax = R32(c.eax);  // 005BD9D4 mov eax, [eax]
    Push(c, 0x32u);  // 005BD9D6 push 0x32
    Push(c, c.eax);  // 005BD9D8 push eax
    W32(c.esp + 0x10u, c.eax);  // 005BD9D9 mov [esp+0x10], eax
    CallAt(c, R32(0x922A48u), 0x005BD9E3);  // 005BD9DD call [0x00922A48]
    c.ecx = R32(c.esp + 0x10u);  // 005BD9E3 mov ecx, [esp+0x10]
    Push(c, 0xF0u);  // 005BD9E7 push 0xF0
    Push(c, c.ecx);  // 005BD9EC push ecx
    CallAt(c, R32(0x922A50u), 0x005BD9F3);  // 005BD9ED call [0x00922A50]
    c.edx = R32(c.esp + 0x18u);  // 005BD9F3 mov edx, [esp+0x18]
    Push(c, 0x1u);  // 005BD9F7 push 0x01
    Push(c, c.edx);  // 005BD9F9 push edx
    CallAt(c, R32(0x922A58u), 0x005BDA00);  // 005BD9FA call [0x00922A58]
    c.eax = R32(c.esp + 0x20u);  // 005BDA00 mov eax, [esp+0x20]
    Push(c, 0x1u);  // 005BDA04 push 0x01
    Push(c, c.eax);  // 005BDA06 push eax
    CallAt(c, R32(0x922A60u), 0x005BDA0D);  // 005BDA07 call [0x00922A60]
    c.esp = c.esp + 0x24u;  // 005BDA0D add esp, 0x24
    Push(c, 0x7F6484u);  // 005BDA10 push 0x7F6484
    c.ecx = c.esp + 0xCu;  // 005BDA15 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005BDA1E);  // 005BDA19 call 0x0011EB50
    c.esi = R32(c.esp + 0x20u);  // 005BDA1E mov esi, [esp+0x20]
    Push(c, 0x40u);  // 005BDA22 push 0x40
    Push(c, 0x40u);  // 005BDA24 push 0x40
    c.ecx = c.esp + 0x10u;  // 005BDA26 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005BDA2A push ecx
    Push(c, 0x42700000u);  // 005BDA2B push 0x42700000
    c.edx = c.esp + 0x14u;  // 005BDA30 lea edx, [esp+0x14]
    Push(c, c.esi);  // 005BDA34 push esi
    Push(c, c.edx);  // 005BDA35 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 005BDA36 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x922900u), 0x005BDA44);  // 005BDA3E call [0x00922900]
    c.esp = c.esp + 0x18u;  // 005BDA44 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 005BDA47 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005BDA4B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BDA58);  // 005BDA53 call 0x0011D640
    Push(c, c.esi);  // 005BDA58 push esi
    CallAt(c, 0x0011E4F0, 0x005BDA5E);  // 005BDA59 call 0x0011E4F0
    c.eax = c.esp + 0x8u;  // 005BDA5E lea eax, [esp+0x08]
    Push(c, c.eax);  // 005BDA62 push eax
    CallAt(c, R32(0x92291Cu), 0x005BDA69);  // 005BDA63 call [0x0092291C]
    c.ecx = c.esp + 0x28u;  // 005BDA69 lea ecx, [esp+0x28]
    Push(c, 0x808CA0u);  // 005BDA6D push 0x808CA0
    Push(c, c.ecx);  // 005BDA72 push ecx
    CallAt(c, 0x0011D890, 0x005BDA78);  // 005BDA73 call 0x0011D890
    c.edx = R32(c.eax);  // 005BDA78 mov edx, [eax]
    c.eax = R32(c.esp + 0x2Cu);  // 005BDA7A mov eax, [esp+0x2C]
    Push(c, c.edx);  // 005BDA7E push edx
    Push(c, c.eax);  // 005BDA7F push eax
    CallAt(c, R32(0x9221A4u), 0x005BDA86);  // 005BDA80 call [0x009221A4]
    c.ecx = R32(c.esp + 0x24u);  // 005BDA86 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 005BDA8A add esp, 0x18
    c.esi = Pop(c);  // 005BDA8D pop esi
    W32(c.fs_base, c.ecx);  // 005BDA8E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005BDA95 add esp, 0x14
    return Ret(c);  // 005BDA98 ret
}

// BroLvl_gela_EndOn_RandomFloatRange_mf_star_10_30_w (005BE4C0): calls the script interface's Scr_EndOn, the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's GScr_PlaySound ("mf_star_10_30_w"), Scr_Wait, the script interface's GScr_PlaySound ("mf_star_10_30_w"), Scr_Wait, the script interface's GScr_PlaySound ("mf_star_10_30_w"); in an SEH frame, its script strings released
void BroLvl_gela_EndOn_RandomFloatRange_mf_star_10_30_w(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005BE4C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005BE4C6 push 0xFFFFFFFF
    Push(c, 0x34EFF1u);  // 005BE4C8 push 0x34EFF1
    Push(c, c.eax);  // 005BE4CD push eax
    c.eax = R32(0x921EBCu);  // 005BE4CE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005BE4D3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005BE4DA sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 005BE4DF push esi
    Push(c, c.edi);  // 005BE4E0 push edi
    if (ua != 0) {  // 005BE4E1 jz 0x005BE4E8
        c.eax = c.eax + 0x4u;  // 005BE4E3 add eax, 0x04
        goto loc_005BE4EA;  // 005BE4E6 jmp 0x005BE4EA
    }
    c.eax = 0u;  // 005BE4E8 xor eax, eax
loc_005BE4EA:
    c.eax = R32(c.eax);  // 005BE4EA mov eax, [eax]
    Push(c, 0xDEA493B5u);  // 005BE4EC push 0xDEA493B5
    Push(c, c.eax);  // 005BE4F1 push eax
    CallAt(c, R32(0x922188u), 0x005BE4F8);  // 005BE4F2 call [0x00922188]
    c.esi = R32(c.esp + 0x2Cu);  // 005BE4F8 mov esi, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 005BE4FC add esp, 0x08
    c.edi = c.edi | 0xFFFFFFFFu;  // 005BE4FF or edi, 0xFFFFFFFF
    goto loc_005BE510;  // 005BE502 jmp 0x005BE510
loc_005BE510:
    Push(c, 0x40A00000u);  // 005BE510 push 0x40A00000
    Push(c, 0x3FC00000u);  // 005BE515 push 0x3FC00000
    CallAt(c, R32(0x922238u), 0x005BE520);  // 005BE51A call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 005BE520 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 005BE524 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x005BE52C);  // 005BE527 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE52C add esp, 0x04
    Push(c, 0x808CD8u);  // 005BE52F push 0x808CD8
    c.ecx = c.esp + 0xCu;  // 005BE534 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005BE53D);  // 005BE538 call 0x0011EB50
    Push(c, 0x0u);  // 005BE53D push 0x00
    Push(c, 0x0u);  // 005BE53F push 0x00
    Push(c, 0x0u);  // 005BE541 push 0x00
    c.eax = c.esp + 0x14u;  // 005BE543 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005BE547 push eax
    Push(c, c.esi);  // 005BE548 push esi
    W32(c.esp + 0x30u, 0x0u);  // 005BE549 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221DCu), 0x005BE557);  // 005BE551 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE557 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005BE55A lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 005BE55E mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x005BE567);  // 005BE562 call 0x0011D640
    Push(c, 0x3E051EB8u);  // 005BE567 push 0x3E051EB8
    CallAt(c, 0x0011E4F0, 0x005BE571);  // 005BE56C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE571 add esp, 0x04
    Push(c, 0x808CD8u);  // 005BE574 push 0x808CD8
    c.ecx = c.esp + 0x10u;  // 005BE579 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BE582);  // 005BE57D call 0x0011EB50
    Push(c, 0x0u);  // 005BE582 push 0x00
    Push(c, 0x0u);  // 005BE584 push 0x00
    Push(c, 0x0u);  // 005BE586 push 0x00
    c.ecx = c.esp + 0x18u;  // 005BE588 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005BE58C push ecx
    Push(c, c.esi);  // 005BE58D push esi
    W32(c.esp + 0x30u, 0x1u);  // 005BE58E mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221DCu), 0x005BE59C);  // 005BE596 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE59C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005BE59F lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 005BE5A3 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x005BE5AC);  // 005BE5A7 call 0x0011D640
    Push(c, 0x3E051EB8u);  // 005BE5AC push 0x3E051EB8
    CallAt(c, 0x0011E4F0, 0x005BE5B6);  // 005BE5B1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE5B6 add esp, 0x04
    Push(c, 0x808CD8u);  // 005BE5B9 push 0x808CD8
    c.ecx = c.esp + 0x14u;  // 005BE5BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005BE5C7);  // 005BE5C2 call 0x0011EB50
    Push(c, 0x0u);  // 005BE5C7 push 0x00
    Push(c, 0x0u);  // 005BE5C9 push 0x00
    Push(c, 0x0u);  // 005BE5CB push 0x00
    c.edx = c.esp + 0x1Cu;  // 005BE5CD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005BE5D1 push edx
    Push(c, c.esi);  // 005BE5D2 push esi
    W32(c.esp + 0x30u, 0x2u);  // 005BE5D3 mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221DCu), 0x005BE5E1);  // 005BE5DB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BE5E1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005BE5E4 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.edi);  // 005BE5E8 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x005BE5F1);  // 005BE5EC call 0x0011D640
    goto loc_005BE510;  // 005BE5F1 jmp 0x005BE510
}

// BroLvl_gela_Wait_GetOrigin_movedone (005C0649): calls Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's Ent_GetCenter, the script interface's Scr_Distance, the script interface's GScr_MoveTo, the script interface's GScr_RotatePitch, ScrWait_NotifyName ("movedone"); in an SEH frame, its script strings released
void BroLvl_gela_Wait_GetOrigin_movedone(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp;  // 005C0649 lea esp, [esp]
loc_005C0650:
    Push(c, 0x3F800000u);  // 005C0650 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005C065A);  // 005C0655 call 0x0011E4F0
    c.ecx = c.esp + 0x3Cu;  // 005C065A lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 005C065E push esi
    Push(c, c.ecx);  // 005C065F push ecx
    CallAt(c, R32(0x922B20u), 0x005C0666);  // 005C0660 call [0x00922B20]
    c.edx = R32(c.eax);  // 005C0666 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005C0668 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x20u, c.edx);  // 005C0670 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 005C0674 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 005C0677 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 005C067B mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005C067E mov eax, [0x00921EBC]
    c.ecx = c.esp + 0x14u;  // 005C0683 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edx);  // 005C0687 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x7F8u);  // 005C068B mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 005C0691 push ecx
    Push(c, c.eax);  // 005C0692 push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005C0693 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005C0699 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005C069F movss [esp+0x24], xmm0
    CallAt(c, R32(0x922524u), 0x005C06AB);  // 005C06A5 call [0x00922524]
    c.edx = R32(c.esp + 0x1Cu);  // 005C06AB mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 005C06AF mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 005C06B3 mov ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.edx);  // 005C06B7 mov [esp+0x34], edx
    c.edx = c.esp + 0x28u;  // 005C06BB lea edx, [esp+0x28]
    W32(c.esp + 0x38u, c.eax);  // 005C06BF mov [esp+0x38], eax
    Push(c, c.edx);  // 005C06C3 push edx
    c.eax = c.esp + 0x38u;  // 005C06C4 lea eax, [esp+0x38]
    Push(c, c.eax);  // 005C06C8 push eax
    W32(c.esp + 0x44u, c.ecx);  // 005C06C9 mov [esp+0x44], ecx
    CallAt(c, R32(0x922268u), 0x005C06D3);  // 005C06CD call [0x00922268]
    x87_push(c, double(F(0x83EFCCu)));  // 005C06D3 fld [0x0083EFCC]
    c.esp = c.esp + 0x1Cu;  // 005C06D9 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005C06DC fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005C06DE fstp st0
    if (!(da > db)) goto loc_005C0650;  // 005C06E0 jbe 0x005C0650
    LoadSS(c, 0, R32(0x80910Cu));  // 005C06E6 movss xmm0, dword ptr [0x0080910C]
    Push(c, 0x0u);  // 005C06EE push 0x00
    Push(c, 0x3F000000u);  // 005C06F0 push 0x3F000000
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005C06F5 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x809108u));  // 005C06FB movss xmm0, dword ptr [0x00809108]
    Push(c, 0x40400000u);  // 005C0703 push 0x40400000
    c.ecx = c.esp + 0x38u;  // 005C0708 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005C070C push ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005C070D movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EBB8u));  // 005C0713 movss xmm0, dword ptr [0x0083EBB8]
    Push(c, c.esi);  // 005C071B push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005C071C movss [esp+0x48], xmm0
    CallAt(c, R32(0x922794u), 0x005C0728);  // 005C0722 call [0x00922794]
    Push(c, 0x0u);  // 005C0728 push 0x00
    Push(c, 0x3DCCCCCDu);  // 005C072A push 0x3DCCCCCD
    Push(c, 0x3FC00000u);  // 005C072F push 0x3FC00000
    Push(c, 0x3FC00000u);  // 005C0734 push 0x3FC00000
    Push(c, c.esi);  // 005C0739 push esi
    CallAt(c, R32(0x9227ACu), 0x005C0740);  // 005C073A call [0x009227AC]
    c.esp = c.esp + 0x28u;  // 005C0740 add esp, 0x28
    Push(c, 0x83AC7Cu);  // 005C0743 push 0x83AC7C
    Push(c, c.ecx);  // 005C0748 push ecx
    c.eax = c.esp;  // 005C0749 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005C074B mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005C074F mov [eax], esi
    CallAt(c, 0x0011E750, 0x005C0756);  // 005C0751 call 0x0011E750
    c.ecx = R32(c.esp + 0x4Cu);  // 005C0756 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 005C075A add esp, 0x08
    W32(c.fs_base, c.ecx);  // 005C075D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C0764 pop esi
    c.esp = c.esp + 0x4Cu;  // 005C0765 add esp, 0x4C
    return Ret(c);  // 005C0768 ret
}

// BroLvl_gela_RandomInt_PlaySoundWithNotify_GEL_E05L02_HAW_GoodWorkRa (005C0B10): calls the script interface's Scr_RandomInt, the script interface's GScr_PlaySoundWithNotify ("GEL_E05L02_HAW_GoodWorkRa") (4 times), the script interface's Scr_RandomFloat, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_gela_RandomInt_PlaySoundWithNotify_GEL_E05L02_HAW_GoodWorkRa(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005C0B10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005C0B16 push 0xFFFFFFFF
    Push(c, 0x34F2FBu);  // 005C0B18 push 0x34F2FB
    Push(c, c.eax);  // 005C0B1D push eax
    W32(c.fs_base, c.esp);  // 005C0B1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005C0B25 sub esp, 0x10
    Push(c, c.esi);  // 005C0B28 push esi
    c.esi = c.esi | 0xFFFFFFFFu;  // 005C0B29 or esi, 0xFFFFFFFF
    c.esp = c.esp;  // 005C0B2C lea esp, [esp]
loc_005C0B30:
    Push(c, 0x4u);  // 005C0B30 push 0x04
    CallAt(c, R32(0x92222Cu), 0x005C0B38);  // 005C0B32 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 005C0B38 add esp, 0x04
    if (c.eax == 0) {  // 005C0B3D jnz 0x005C0B79
        Push(c, 0x80918Cu);  // 005C0B3F push 0x80918C
        c.ecx = c.esp + 0x8u;  // 005C0B44 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x005C0B4D);  // 005C0B48 call 0x0011EB50
        c.eax = R32(0x921EBCu);  // 005C0B4D mov eax, [0x00921EBC]
        c.eax = R32(c.eax + 0x864u);  // 005C0B52 mov eax, [eax+0x864]
        Push(c, 0x0u);  // 005C0B58 push 0x00
        Push(c, 0x0u);  // 005C0B5A push 0x00
        c.ecx = c.esp + 0xCu;  // 005C0B5C lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005C0B60 push ecx
        Push(c, c.eax);  // 005C0B61 push eax
        W32(c.esp + 0x2Cu, 0x0u);  // 005C0B62 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, R32(0x92220Cu), 0x005C0B70);  // 005C0B6A call [0x0092220C]
        c.ecx = c.esp + 0x14u;  // 005C0B70 lea ecx, [esp+0x14]
        goto loc_005C0C2E;  // 005C0B74 jmp 0x005C0C2E
    }
    if (c.eax == 0x1u) {  // 005C0B7C jnz 0x005C0BB6
        Push(c, 0x80918Cu);  // 005C0B7E push 0x80918C
        c.ecx = c.esp + 0xCu;  // 005C0B83 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x005C0B8C);  // 005C0B87 call 0x0011EB50
        c.edx = R32(0x921EBCu);  // 005C0B8C mov edx, [0x00921EBC]
        c.eax = R32(c.edx + 0x864u);  // 005C0B92 mov eax, [edx+0x864]
        Push(c, 0x0u);  // 005C0B98 push 0x00
        Push(c, 0x0u);  // 005C0B9A push 0x00
        c.ecx = c.esp + 0x10u;  // 005C0B9C lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005C0BA0 push ecx
        Push(c, c.eax);  // 005C0BA1 push eax
        W32(c.esp + 0x2Cu, 0x1u);  // 005C0BA2 mov dword ptr [esp+0x2C], 0x01
        CallAt(c, R32(0x92220Cu), 0x005C0BB0);  // 005C0BAA call [0x0092220C]
        c.ecx = c.esp + 0x18u;  // 005C0BB0 lea ecx, [esp+0x18]
        goto loc_005C0C2E;  // 005C0BB4 jmp 0x005C0C2E
    }
    if (c.eax == 0x2u) {  // 005C0BB9 jnz 0x005C0BF3
        Push(c, 0x80918Cu);  // 005C0BBB push 0x80918C
        c.ecx = c.esp + 0x10u;  // 005C0BC0 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x005C0BC9);  // 005C0BC4 call 0x0011EB50
        c.edx = R32(0x921EBCu);  // 005C0BC9 mov edx, [0x00921EBC]
        c.eax = R32(c.edx + 0x864u);  // 005C0BCF mov eax, [edx+0x864]
        Push(c, 0x0u);  // 005C0BD5 push 0x00
        Push(c, 0x0u);  // 005C0BD7 push 0x00
        c.ecx = c.esp + 0x14u;  // 005C0BD9 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005C0BDD push ecx
        Push(c, c.eax);  // 005C0BDE push eax
        W32(c.esp + 0x2Cu, 0x2u);  // 005C0BDF mov dword ptr [esp+0x2C], 0x02
        CallAt(c, R32(0x92220Cu), 0x005C0BED);  // 005C0BE7 call [0x0092220C]
        c.ecx = c.esp + 0x1Cu;  // 005C0BED lea ecx, [esp+0x1C]
        goto loc_005C0C2E;  // 005C0BF1 jmp 0x005C0C2E
    }
    if (c.eax != 0x3u) goto loc_005C0C3A;  // 005C0BF6 jnz 0x005C0C3A
    Push(c, 0x80918Cu);  // 005C0BF8 push 0x80918C
    c.ecx = c.esp + 0x14u;  // 005C0BFD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C0C06);  // 005C0C01 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C0C06 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005C0C0C mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005C0C12 push 0x00
    Push(c, 0x0u);  // 005C0C14 push 0x00
    c.ecx = c.esp + 0x18u;  // 005C0C16 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005C0C1A push ecx
    Push(c, c.eax);  // 005C0C1B push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 005C0C1C mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x92220Cu), 0x005C0C2A);  // 005C0C24 call [0x0092220C]
    c.ecx = c.esp + 0x20u;  // 005C0C2A lea ecx, [esp+0x20]
loc_005C0C2E:
    c.esp = c.esp + 0x10u;  // 005C0C2E add esp, 0x10
    W32(c.esp + 0x1Cu, c.esi);  // 005C0C31 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005C0C3A);  // 005C0C35 call 0x0011D640
loc_005C0C3A:
    Push(c, 0x3F800000u);  // 005C0C3A push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C0C45);  // 005C0C3F call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C0C45 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005C0C4B fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C0C53);  // 005C0C4E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C0C53 add esp, 0x04
    goto loc_005C0B30;  // 005C0C56 jmp 0x005C0B30
}

// BroLvl_gela_Wait_GetOrigin_movedone_5C11A9 (005C11A9): calls Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's Ent_GetCenter, the script interface's Scr_Distance, the script interface's GScr_MoveTo, the script interface's GScr_RotatePitch, ScrWait_NotifyName ("movedone"); in an SEH frame, its script strings released (the same code as BroLvl_gela_Wait_GetOrigin_movedone, 0x005C0649, of GELA)
void BroLvl_gela_Wait_GetOrigin_movedone_5C11A9(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp;  // 005C11A9 lea esp, [esp]
loc_005C11B0:
    Push(c, 0x3F800000u);  // 005C11B0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005C11BA);  // 005C11B5 call 0x0011E4F0
    c.ecx = c.esp + 0x3Cu;  // 005C11BA lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 005C11BE push esi
    Push(c, c.ecx);  // 005C11BF push ecx
    CallAt(c, R32(0x922B20u), 0x005C11C6);  // 005C11C0 call [0x00922B20]
    c.edx = R32(c.eax);  // 005C11C6 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005C11C8 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x20u, c.edx);  // 005C11D0 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 005C11D4 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 005C11D7 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 005C11DB mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005C11DE mov eax, [0x00921EBC]
    c.ecx = c.esp + 0x14u;  // 005C11E3 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edx);  // 005C11E7 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x7F8u);  // 005C11EB mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 005C11F1 push ecx
    Push(c, c.eax);  // 005C11F2 push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005C11F3 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005C11F9 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005C11FF movss [esp+0x24], xmm0
    CallAt(c, R32(0x922524u), 0x005C120B);  // 005C1205 call [0x00922524]
    c.edx = R32(c.esp + 0x1Cu);  // 005C120B mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 005C120F mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 005C1213 mov ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.edx);  // 005C1217 mov [esp+0x34], edx
    c.edx = c.esp + 0x28u;  // 005C121B lea edx, [esp+0x28]
    W32(c.esp + 0x38u, c.eax);  // 005C121F mov [esp+0x38], eax
    Push(c, c.edx);  // 005C1223 push edx
    c.eax = c.esp + 0x38u;  // 005C1224 lea eax, [esp+0x38]
    Push(c, c.eax);  // 005C1228 push eax
    W32(c.esp + 0x44u, c.ecx);  // 005C1229 mov [esp+0x44], ecx
    CallAt(c, R32(0x922268u), 0x005C1233);  // 005C122D call [0x00922268]
    x87_push(c, double(F(0x83EFCCu)));  // 005C1233 fld [0x0083EFCC]
    c.esp = c.esp + 0x1Cu;  // 005C1239 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005C123C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005C123E fstp st0
    if (!(da > db)) goto loc_005C11B0;  // 005C1240 jbe 0x005C11B0
    LoadSS(c, 0, R32(0x809228u));  // 005C1246 movss xmm0, dword ptr [0x00809228]
    Push(c, 0x0u);  // 005C124E push 0x00
    Push(c, 0x3F000000u);  // 005C1250 push 0x3F000000
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005C1255 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x809224u));  // 005C125B movss xmm0, dword ptr [0x00809224]
    Push(c, 0x40400000u);  // 005C1263 push 0x40400000
    c.ecx = c.esp + 0x38u;  // 005C1268 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005C126C push ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005C126D movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EF04u));  // 005C1273 movss xmm0, dword ptr [0x0083EF04]
    Push(c, c.esi);  // 005C127B push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005C127C movss [esp+0x48], xmm0
    CallAt(c, R32(0x922794u), 0x005C1288);  // 005C1282 call [0x00922794]
    Push(c, 0x0u);  // 005C1288 push 0x00
    Push(c, 0x3DCCCCCDu);  // 005C128A push 0x3DCCCCCD
    Push(c, 0x3FC00000u);  // 005C128F push 0x3FC00000
    Push(c, 0x3FC00000u);  // 005C1294 push 0x3FC00000
    Push(c, c.esi);  // 005C1299 push esi
    CallAt(c, R32(0x9227ACu), 0x005C12A0);  // 005C129A call [0x009227AC]
    c.esp = c.esp + 0x28u;  // 005C12A0 add esp, 0x28
    Push(c, 0x83AC7Cu);  // 005C12A3 push 0x83AC7C
    Push(c, c.ecx);  // 005C12A8 push ecx
    c.eax = c.esp;  // 005C12A9 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005C12AB mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005C12AF mov [eax], esi
    CallAt(c, 0x0011E750, 0x005C12B6);  // 005C12B1 call 0x0011E750
    c.ecx = R32(c.esp + 0x4Cu);  // 005C12B6 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 005C12BA add esp, 0x08
    W32(c.fs_base, c.ecx);  // 005C12BD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C12C4 pop esi
    c.esp = c.esp + 0x4Cu;  // 005C12C5 add esp, 0x4C
    return Ret(c);  // 005C12C8 ret
}

// BroLvl_gela_Wait_GetEntArray_path_event01_dock_drones (005C3230): calls Scr_Wait, the script interface's GScr_GetEntArray ("path_event01_dock_drones"), Scr_StartThread_ent_ent_hash_str_ent_ent_b_GELA ("drones_running"); threads of BroScr_DronePathSpawnLoopCall_6; in an SEH frame, its script strings released
void BroLvl_gela_Wait_GetEntArray_path_event01_dock_drones(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C3230 push 0xFFFFFFFF
    Push(c, 0x34F46Fu);  // 005C3232 push 0x34F46F
    c.eax = R32(c.fs_base);  // 005C3237 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C323D push eax
    W32(c.fs_base, c.esp);  // 005C323E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005C3245 sub esp, 0x1C
    Push(c, c.esi);  // 005C3248 push esi
    Push(c, 0x40A00000u);  // 005C3249 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005C3253);  // 005C324E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C3253 add esp, 0x04
    Push(c, 0x8093A4u);  // 005C3256 push 0x8093A4
    c.ecx = c.esp + 0xCu;  // 005C325B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C3264);  // 005C325F call 0x0011EB50
    Push(c, 0x0u);  // 005C3264 push 0x00
    Push(c, 0x0u);  // 005C3266 push 0x00
    Push(c, 0x0u);  // 005C3268 push 0x00
    c.eax = c.esp + 0x14u;  // 005C326A lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005C326E push 0xD786B4C
    Push(c, c.eax);  // 005C3273 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 005C3274 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005C3282);  // 005C327C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C3282 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005C3285 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.eax);  // 005C3289 mov [esp+0x14], eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005C328D mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C329A);  // 005C3295 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005C329A mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005C32A1 jz 0x005C32A8
        c.esi = c.eax + 0x4u;  // 005C32A3 lea esi, [eax+0x04]
        goto loc_005C32AA;  // 005C32A6 jmp 0x005C32AA
    }
    c.esi = 0u;  // 005C32A8 xor esi, esi
loc_005C32AA:
    Push(c, 0x809394u);  // 005C32AA push 0x809394
    c.ecx = c.esp + 0x1Cu;  // 005C32AF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005C32B8);  // 005C32B3 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB24u));  // 005C32B8 movss xmm0, dword ptr [0x0083EB24]
    c.ecx = 0x1u;  // 005C32C0 mov ecx, 0x01
    W32(c.esp + 0x28u, c.ecx);  // 005C32C5 mov [esp+0x28], ecx
    W8(c.esp + 0x7u, uint8_t((c.ecx & 0xFF)));  // 005C32C9 mov byte ptr [esp+0x07], cl
    c.ecx = c.esp + 0x7u;  // 005C32CD lea ecx, [esp+0x07]
    Push(c, c.ecx);  // 005C32D1 push ecx
    c.edx = c.esp + 0xCu;  // 005C32D2 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005C32D6 push edx
    c.ecx = c.esp + 0x14u;  // 005C32D7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005C32DB push ecx
    c.edx = c.esp + 0x1Cu;  // 005C32DC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005C32E0 push edx
    Push(c, c.eax);  // 005C32E1 push eax
    c.eax = c.esp + 0x28u;  // 005C32E2 lea eax, [esp+0x28]
    Push(c, c.eax);  // 005C32E6 push eax
    Push(c, c.ecx);  // 005C32E7 push ecx
    c.ecx = R32(c.esi);  // 005C32E8 mov ecx, [esi]
    c.eax = c.esp;  // 005C32EA mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005C32EC mov [esp+0x38], esp
    Push(c, 0x172680u);  // 005C32F0 push 0x172680
    Push(c, 0x0u);  // 005C32F5 push 0x00
    Push(c, 0x0u);  // 005C32F7 push 0x00
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005C32F9 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 005C32FF movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x0u);  // 005C3307 push 0x00
    Push(c, 0x0u);  // 005C3309 push 0x00
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005C330B movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, 0x18u);  // 005C3311 mov dword ptr [esp+0x40], 0x18
    W32(c.eax, c.ecx);  // 005C3319 mov [eax], ecx
    CallAt(c, 0x00602510, 0x005C3320);  // 005C331B call 0x00602510
    c.esp = c.esp + 0x30u;  // 005C3320 add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 005C3323 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005C3327 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C3334);  // 005C332F call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 005C3334 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 005C3338 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C333F pop esi
    c.esp = c.esp + 0x28u;  // 005C3340 add esp, 0x28
    return Ret(c);  // 005C3343 ret
}

// BroLvl_gela_Event8Apc (005C45F0): calls BroLvl_gela_WaitTriggerOff ("trig_evnt08_apc"), ScrCall_SendGameMessageBoldCStr_LIBEATOR ("<Pointman> - We got an APC around the corner!"), Scr_Wait, ScrCall_SendGameMessageBoldCStr_GELA ("Sarge - <Player> plant a satchel charge on it! We'll draw fire."), BroLvl_gela_WaitTriggerOff ("trig_evnt08_apc_bomb"), Scr_Wait, ScrCall_SendGameMessageBoldCStr_GELA ("Fuse on charge burns down... APC blows up!"), the script interface's GScr_GetEntArray ("pos_event06_apc_exp"), the script interface's GScr_PlaySound ("artillery_generic"), BroLvl_gela_SetFriendlyChain; in an SEH frame, its script strings released
void BroLvl_gela_Event8Apc(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C45F0 push 0xFFFFFFFF
    Push(c, 0x34F64Du);  // 005C45F2 push 0x34F64D
    c.eax = R32(c.fs_base);  // 005C45F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C45FD push eax
    W32(c.fs_base, c.esp);  // 005C45FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C4605 sub esp, 0x08
    Push(c, c.esi);  // 005C4608 push esi
    Push(c, c.ecx);  // 005C4609 push ecx
    c.ecx = c.esp;  // 005C460A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C460C mov [esp+0x08], esp
    Push(c, 0x8097A8u);  // 005C4610 push 0x8097A8
    CallAt(c, 0x0011EB50, 0x005C461A);  // 005C4615 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C461F);  // 005C461A call 0x005BD600
    Push(c, 0x809778u);  // 005C461F push 0x809778
    CallAt(c, 0x005B45B0, 0x005C4629);  // 005C4624 call 0x005B45B0
    Push(c, 0x3F000000u);  // 005C4629 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005C4633);  // 005C462E call 0x0011E4F0
    Push(c, 0x809738u);  // 005C4633 push 0x809738
    CallAt(c, 0x006025B0, 0x005C463D);  // 005C4638 call 0x006025B0
    c.esp = c.esp + 0xCu;  // 005C463D add esp, 0x0C
    c.ecx = c.esp;  // 005C4640 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C4642 mov [esp+0x08], esp
    Push(c, 0x809720u);  // 005C4646 push 0x809720
    CallAt(c, 0x0011EB50, 0x005C4650);  // 005C464B call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C4655);  // 005C4650 call 0x005BD600
    Push(c, 0x40400000u);  // 005C4655 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005C465F);  // 005C465A call 0x0011E4F0
    Push(c, 0x8096F4u);  // 005C465F push 0x8096F4
    CallAt(c, 0x006025B0, 0x005C4669);  // 005C4664 call 0x006025B0
    c.esp = c.esp + 0xCu;  // 005C4669 add esp, 0x0C
    Push(c, 0x8096E0u);  // 005C466C push 0x8096E0
    c.ecx = c.esp + 0x8u;  // 005C4671 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C467A);  // 005C4675 call 0x0011EB50
    Push(c, 0x0u);  // 005C467A push 0x00
    Push(c, 0x0u);  // 005C467C push 0x00
    Push(c, 0x0u);  // 005C467E push 0x00
    c.eax = c.esp + 0x10u;  // 005C4680 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005C4684 push 0xD786B4C
    Push(c, c.eax);  // 005C4689 push eax
    W32(c.esp + 0x28u, 0x0u);  // 005C468A mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x005C4698);  // 005C4692 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C4698 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005C469B lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005C469F mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005C46A1 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C46AE);  // 005C46A9 call 0x0011D640
    Push(c, 0x7F50F0u);  // 005C46AE push 0x7F50F0
    c.ecx = c.esp + 0xCu;  // 005C46B3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C46BC);  // 005C46B7 call 0x0011EB50
    Push(c, 0x0u);  // 005C46BC push 0x00
    Push(c, 0x0u);  // 005C46BE push 0x00
    Push(c, 0x0u);  // 005C46C0 push 0x00
    c.ecx = c.esp + 0x14u;  // 005C46C2 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005C46C6 push ecx
    Push(c, c.esi);  // 005C46C7 push esi
    W32(c.esp + 0x28u, 0x1u);  // 005C46C8 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x005C46D6);  // 005C46D0 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C46D6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005C46D9 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005C46DD mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C46EA);  // 005C46E5 call 0x0011D640
    Push(c, c.ecx);  // 005C46EA push ecx
    c.ecx = c.esp;  // 005C46EB mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C46ED mov [esp+0x08], esp
    Push(c, 0x809384u);  // 005C46F1 push 0x809384
    CallAt(c, 0x0011EB50, 0x005C46FB);  // 005C46F6 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C4700);  // 005C46FB call 0x005BD570
    c.ecx = R32(c.esp + 0x10u);  // 005C4700 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 005C4704 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 005C4707 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C470E pop esi
    c.esp = c.esp + 0x14u;  // 005C470F add esp, 0x14
    return Ret(c);  // 005C4712 ret
}

// BroLvl_gela_EndOnString_GetEntArray_stop_cruisers (005C8DD0): calls Scr_EndOnString ("stop cruisers"), Scr_GetEntArray ("pos_event0_cruiser"), the script interface's Scr_RandomInt, DynArray_Resize ("flash_distant_battleship"), the script interface's GScr_PlaySound, the script interface's Scr_RandomFloatRange, Scr_Wait; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_EndOnString_GetEntArray_stop_cruisers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005C8DD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005C8DD6 push 0xFFFFFFFF
    Push(c, 0x34FAB3u);  // 005C8DD8 push 0x34FAB3
    Push(c, c.eax);  // 005C8DDD push eax
    c.eax = R32(0x921EBCu);  // 005C8DDE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005C8DE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005C8DEA sub esp, 0x10
    Push(c, c.ebx);  // 005C8DED push ebx
    Push(c, c.ebp);  // 005C8DEE push ebp
    c.ebx = 0u;  // 005C8DEF xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 005C8DF3 push esi
    Push(c, c.edi);  // 005C8DF4 push edi
    if (ua != ub) {  // 005C8DF5 jz 0x005C8DFC
        c.ecx = c.eax + 0x4u;  // 005C8DF7 lea ecx, [eax+0x04]
        goto loc_005C8DFE;  // 005C8DFA jmp 0x005C8DFE
    }
    c.ecx = 0u;  // 005C8DFC xor ecx, ecx
loc_005C8DFE:
    Push(c, 0x808FB4u);  // 005C8DFE push 0x808FB4
    Push(c, c.ecx);  // 005C8E03 push ecx
    c.ecx = R32(c.ecx);  // 005C8E04 mov ecx, [ecx]
    c.eax = c.esp;  // 005C8E06 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005C8E08 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005C8E0C mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005C8E13);  // 005C8E0E call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005C8E13 add esp, 0x08
    W32(c.esp + 0x14u, c.ebx);  // 005C8E16 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005C8E1A mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005C8E1E mov [esp+0x1C], ebx
    Push(c, 0x80A3F0u);  // 005C8E22 push 0x80A3F0
    c.ecx = c.esp + 0x14u;  // 005C8E27 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebx);  // 005C8E2B mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x005C8E34);  // 005C8E2F call 0x0011EB50
    Push(c, c.ebx);  // 005C8E34 push ebx
    c.edx = c.esp + 0x18u;  // 005C8E35 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005C8E39 push edx
    c.eax = 0x2D36ED4Eu;  // 005C8E3A mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005C8E3F push eax
    c.eax = c.esp + 0x1Cu;  // 005C8E40 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005C8E44 push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005C8E45 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x005C8E4F);  // 005C8E4A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005C8E4F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005C8E52 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005C8E56 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005C8E5F);  // 005C8E5A call 0x0011D640
    c.ebp = R32(c.esp + 0x1Cu);  // 005C8E5F mov ebp, [esp+0x1C]
    c.edi = R32(c.esp + 0x34u);  // 005C8E63 mov edi, [esp+0x34]
loc_005C8E67:
    Push(c, c.ebp);  // 005C8E67 push ebp
    CallAt(c, R32(0x92222Cu), 0x005C8E6E);  // 005C8E68 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 005C8E6E add esp, 0x04
    Push(c, 0x80A3D4u);  // 005C8E71 push 0x80A3D4
    c.ecx = c.esp + 0x38u;  // 005C8E76 lea ecx, [esp+0x38]
    c.esi = c.eax;  // 005C8E7A mov esi, eax
    CallAt(c, 0x0011EB50, 0x005C8E81);  // 005C8E7C call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x1Cu);
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 005C8E85 mov byte ptr [esp+0x28], 0x02
    if (ua >= ub) {  // 005C8E8A jb 0x005C8E9D
        c.edx = c.esi + 0x4u;  // 005C8E8C lea edx, [esi+0x04]
        Push(c, c.edx);  // 005C8E8F push edx
        c.eax = c.esi + 0x1u;  // 005C8E90 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005C8E93 push eax
        c.ecx = c.esp + 0x1Cu;  // 005C8E94 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005C8E9D);  // 005C8E98 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x14u);  // 005C8E9D mov ecx, [esp+0x14]
    Push(c, c.ebx);  // 005C8EA1 push ebx
    Push(c, c.ebx);  // 005C8EA2 push ebx
    c.eax = c.ecx + c.esi * 4;  // 005C8EA3 lea eax, [ecx+esi*4]
    c.eax = R32(c.eax);  // 005C8EA6 mov eax, [eax]
    Push(c, c.ebx);  // 005C8EA8 push ebx
    c.edx = c.esp + 0x40u;  // 005C8EA9 lea edx, [esp+0x40]
    Push(c, c.edx);  // 005C8EAD push edx
    Push(c, c.eax);  // 005C8EAE push eax
    CallAt(c, R32(0x9221DCu), 0x005C8EB5);  // 005C8EAF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C8EB5 add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 005C8EB8 lea ecx, [esp+0x34]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005C8EBC mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005C8EC5);  // 005C8EC0 call 0x0011D640
    Push(c, c.edi);  // 005C8EC5 push edi
    Push(c, 0x3EB33333u);  // 005C8EC6 push 0x3EB33333
    CallAt(c, R32(0x922238u), 0x005C8ED1);  // 005C8ECB call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 005C8ED1 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 005C8ED5 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x005C8EDD);  // 005C8ED8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C8EDD add esp, 0x04
    goto loc_005C8E67;  // 005C8EE0 jmp 0x005C8E67
}

// BroLvl_gela_Wait_DynArray_Resize_5D0AD0 (005D0AD0): calls Scr_Wait, DynArray_Resize, BroScr_AnimSingleAtEnt, Scr_Free; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_prologue_Wait_DynArray_Resize, 0x00430D30, of PROLOGUE)
void BroLvl_gela_Wait_DynArray_Resize_5D0AD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D0AD0 push 0xFFFFFFFF
    Push(c, 0x350405u);  // 005D0AD2 push 0x350405
    c.eax = R32(c.fs_base);  // 005D0AD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D0ADD push eax
    W32(c.fs_base, c.esp);  // 005D0ADE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005D0AE5 sub esp, 0x0C
    Push(c, c.ebx);  // 005D0AE8 push ebx
    c.ecx = R32(c.esp + 0x38u);  // 005D0AE9 mov ecx, [esp+0x38]
    c.ebx = 0u;  // 005D0AED xor ebx, ebx
    W32(c.esp + 0x38u, c.ecx);  // 005D0AEF mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 005D0AF3 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 005D0B00 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 005D0B04 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 005D0B08 jnp 0x005D0B13
        Push(c, c.ecx);  // 005D0B0A push ecx
        CallAt(c, 0x0011E4F0, 0x005D0B10);  // 005D0B0B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005D0B10 add esp, 0x04
    }
    W32(c.esp + 0x4u, c.ebx);  // 005D0B13 mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 005D0B17 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 005D0B1B mov [esp+0x0C], ebx
    Push(c, 0x4u);  // 005D0B1F push 0x04
    Push(c, 0x1u);  // 005D0B21 push 0x01
    c.ecx = c.esp + 0xCu;  // 005D0B23 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 005D0B27 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x00015A90, 0x005D0B31);  // 005D0B2C call 0x00015A90
    c.eax = R32(c.esp + 0x4u);  // 005D0B31 mov eax, [esp+0x04]
    c.edx = R32(c.esp + 0x3Cu);  // 005D0B35 mov edx, [esp+0x3C]
    c.ecx = R32(c.esp + 0x24u);  // 005D0B39 mov ecx, [esp+0x24]
    W32(c.eax, c.ecx);  // 005D0B3D mov [eax], ecx
    Push(c, c.edx);  // 005D0B3F push edx
    c.edx = R32(c.esp + 0x34u);  // 005D0B40 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 005D0B44 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 005D0B45 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 005D0B49 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 005D0B4B mov [esp+0x40], esp
    Push(c, c.ecx);  // 005D0B4F push ecx
    W32(c.eax, c.ecx);  // 005D0B50 mov [eax], ecx
    c.eax = c.esp;  // 005D0B52 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005D0B54 mov [esp+0x44], esp
    Push(c, c.ecx);  // 005D0B58 push ecx
    W32(c.eax, c.edx);  // 005D0B59 mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 005D0B5B lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 005D0B5F mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 005D0B61 mov [esp+0x48], esp
    Push(c, c.eax);  // 005D0B65 push eax
    CallAt(c, 0x0011D5E0, 0x005D0B6B);  // 005D0B66 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 005D0B6B mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 005D0B6F push ecx
    c.edx = c.esp + 0x18u;  // 005D0B70 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005D0B74 push edx
    Push(c, c.ecx);  // 005D0B75 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 005D0B76 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 005D0B7A mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 005D0B7C mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 005D0B80 mov [eax], ecx
    CallAt(c, 0x00178710, 0x005D0B87);  // 005D0B82 call 0x00178710
    c.eax = R32(c.esp + 0x20u);  // 005D0B87 mov eax, [esp+0x20]
    c.esp = c.esp + 0x1Cu;  // 005D0B8B add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 005D0B90 mov byte ptr [esp+0x18], bl
    if (ua != ub) {  // 005D0B94 jz 0x005D0B9F
        Push(c, c.eax);  // 005D0B96 push eax
        CallAt(c, 0x002F5E10, 0x005D0B9C);  // 005D0B97 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D0B9C add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 005D0B9F lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005D0BA3 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D0BB0);  // 005D0BAB call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 005D0BB0 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005D0BB4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D0BBB pop ebx
    c.esp = c.esp + 0x18u;  // 005D0BBC add esp, 0x18
    return Ret(c);  // 005D0BBF ret
}

// BroLvl_gela_DynArray_Resize_Free_5D59F0 (005D59F0): calls DynArray_Resize, 0x5C7BB0, Scr_Free; in an SEH frame, its script strings released
void BroLvl_gela_DynArray_Resize_Free_5D59F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D59F0 push 0xFFFFFFFF
    Push(c, 0x3509D3u);  // 005D59F2 push 0x3509D3
    c.eax = R32(c.fs_base);  // 005D59F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D59FD push eax
    W32(c.fs_base, c.esp);  // 005D59FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005D5A05 push ecx
    Push(c, c.ebx);  // 005D5A06 push ebx
    Push(c, c.ebp);  // 005D5A07 push ebp
    Push(c, c.esi);  // 005D5A08 push esi
    Push(c, c.edi);  // 005D5A09 push edi
    c.edi = R32(c.esp + 0x30u);  // 005D5A0A mov edi, [esp+0x30]
    c.ebx = R32(c.esp + 0x28u);  // 005D5A0E mov ebx, [esp+0x28]
    c.esi = 0u;  // 005D5A12 xor esi, esi
    c.eax = 0u;  // 005D5A14 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 005D5A18 setnle al
    W32(c.esp + 0x1Cu, c.esi);  // 005D5A1B mov [esp+0x1C], esi
    if (c.eax == c.esi) goto loc_005D5A88;  // 005D5A21 jz 0x005D5A88
    c.ebp = R32(c.esp + 0x24u);  // 005D5A23 mov ebp, [esp+0x24]
loc_005D5A27:
    ua = c.esi; ub = c.edi;
    c.xmm[0] = X86Xmm{};  // 005D5A29 xorps xmm0, xmm0
    Push(c, c.ecx);  // 005D5A2C push ecx
    c.eax = c.esp;  // 005D5A2D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D5A2F mov [esp+0x14], esp
    Push(c, c.ecx);  // 005D5A33 push ecx
    W32(c.eax, 0x0u);  // 005D5A34 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 005D5A3A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D5A3C mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005D5A40 movss [eax], xmm0
    if (ua >= ub) {  // 005D5A44 jb 0x005D5A5F
        c.eax = c.esi + 0x1u;  // 005D5A46 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005D5A49 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005D5A4C push ecx
        Push(c, c.eax);  // 005D5A4D push eax
        c.ecx = c.esp + 0x38u;  // 005D5A4E lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D5A57);  // 005D5A52 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D5A57 mov ebx, [esp+0x30]
        c.edi = R32(c.esp + 0x38u);  // 005D5A5B mov edi, [esp+0x38]
    }
    c.edx = R32(c.ebx + c.esi * 4);  // 005D5A5F mov edx, [ebx+esi*4]
    Push(c, c.ecx);  // 005D5A62 push ecx
    c.eax = c.esp;  // 005D5A63 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D5A65 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005D5A69 push ecx
    W32(c.eax, c.edx);  // 005D5A6A mov [eax], edx
    c.eax = c.esp;  // 005D5A6C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D5A6E mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 005D5A72 mov [eax], ebp
    CallAt(c, 0x005C7BB0, 0x005D5A79);  // 005D5A74 call 0x005C7BB0
    c.esp = c.esp + 0x10u;  // 005D5A79 add esp, 0x10
    c.esi = c.esi + 1u;  // 005D5A7C inc esi
    c.eax = 0u;  // 005D5A7D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 005D5A81 setl al
    if (c.eax != 0) goto loc_005D5A27;  // 005D5A86 jnz 0x005D5A27
loc_005D5A88:
    ua = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005D5A8A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua != 0) {  // 005D5A92 jz 0x005D5A9D
        Push(c, c.ebx);  // 005D5A94 push ebx
        CallAt(c, 0x002F5E10, 0x005D5A9A);  // 005D5A95 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D5A9A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 005D5A9D mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 005D5AA1 pop edi
    c.esi = Pop(c);  // 005D5AA2 pop esi
    c.ebp = Pop(c);  // 005D5AA3 pop ebp
    W32(c.fs_base, c.ecx);  // 005D5AA4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D5AAB pop ebx
    c.esp = c.esp + 0x10u;  // 005D5AAC add esp, 0x10
    return Ret(c);  // 005D5AAF ret
}

// BroLvl_gela_DynArray_Resize_Free_5D5B70 (005D5B70): calls DynArray_Resize, 0x5C7BB0, Scr_Free; in an SEH frame, its script strings released
void BroLvl_gela_DynArray_Resize_Free_5D5B70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D5B70 push 0xFFFFFFFF
    Push(c, 0x3509F7u);  // 005D5B72 push 0x3509F7
    c.eax = R32(c.fs_base);  // 005D5B77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D5B7D push eax
    W32(c.fs_base, c.esp);  // 005D5B7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005D5B85 push ecx
    Push(c, c.ebx);  // 005D5B86 push ebx
    Push(c, c.ebp);  // 005D5B87 push ebp
    Push(c, c.esi);  // 005D5B88 push esi
    Push(c, c.edi);  // 005D5B89 push edi
    c.edi = R32(c.esp + 0x30u);  // 005D5B8A mov edi, [esp+0x30]
    c.ebx = R32(c.esp + 0x28u);  // 005D5B8E mov ebx, [esp+0x28]
    c.esi = 0u;  // 005D5B92 xor esi, esi
    c.eax = 0u;  // 005D5B94 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 005D5B98 setnle al
    W32(c.esp + 0x1Cu, c.esi);  // 005D5B9B mov [esp+0x1C], esi
    if (c.eax == c.esi) goto loc_005D5C08;  // 005D5BA1 jz 0x005D5C08
    c.ebp = R32(c.esp + 0x24u);  // 005D5BA3 mov ebp, [esp+0x24]
loc_005D5BA7:
    ua = c.esi; ub = c.edi;
    c.xmm[0] = X86Xmm{};  // 005D5BA9 xorps xmm0, xmm0
    Push(c, c.ecx);  // 005D5BAC push ecx
    c.ecx = R32(c.esp + 0x38u);  // 005D5BAD mov ecx, [esp+0x38]
    c.eax = c.esp;  // 005D5BB1 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D5BB3 mov [esp+0x14], esp
    Push(c, c.ecx);  // 005D5BB7 push ecx
    W32(c.eax, c.ecx);  // 005D5BB8 mov [eax], ecx
    c.eax = c.esp;  // 005D5BBA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D5BBC mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005D5BC0 movss [eax], xmm0
    if (ua >= ub) {  // 005D5BC4 jb 0x005D5BDF
        c.eax = c.esi + 0x1u;  // 005D5BC6 lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 005D5BC9 lea edx, [eax+0x03]
        Push(c, c.edx);  // 005D5BCC push edx
        Push(c, c.eax);  // 005D5BCD push eax
        c.ecx = c.esp + 0x38u;  // 005D5BCE lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D5BD7);  // 005D5BD2 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D5BD7 mov ebx, [esp+0x30]
        c.edi = R32(c.esp + 0x38u);  // 005D5BDB mov edi, [esp+0x38]
    }
    Push(c, c.ecx);  // 005D5BDF push ecx
    c.ecx = R32(c.ebx + c.esi * 4);  // 005D5BE0 mov ecx, [ebx+esi*4]
    c.eax = c.esp;  // 005D5BE3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D5BE5 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005D5BE9 push ecx
    W32(c.eax, c.ecx);  // 005D5BEA mov [eax], ecx
    c.eax = c.esp;  // 005D5BEC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D5BEE mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 005D5BF2 mov [eax], ebp
    CallAt(c, 0x005C7BB0, 0x005D5BF9);  // 005D5BF4 call 0x005C7BB0
    c.esp = c.esp + 0x10u;  // 005D5BF9 add esp, 0x10
    c.esi = c.esi + 1u;  // 005D5BFC inc esi
    c.eax = 0u;  // 005D5BFD xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 005D5C01 setl al
    if (c.eax != 0) goto loc_005D5BA7;  // 005D5C06 jnz 0x005D5BA7
loc_005D5C08:
    ua = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005D5C0A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua != 0) {  // 005D5C12 jz 0x005D5C1D
        Push(c, c.ebx);  // 005D5C14 push ebx
        CallAt(c, 0x002F5E10, 0x005D5C1A);  // 005D5C15 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D5C1A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 005D5C1D mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 005D5C21 pop edi
    c.esi = Pop(c);  // 005D5C22 pop esi
    c.ebp = Pop(c);  // 005D5C23 pop ebp
    W32(c.fs_base, c.ecx);  // 005D5C24 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D5C2B pop ebx
    c.esp = c.esp + 0x10u;  // 005D5C2C add esp, 0x10
    return Ret(c);  // 005D5C2F ret
}

// BroLvl_gela_DynArray_Resize_Free (005D5C30): calls DynArray_Resize, 0x5C7BB0, Scr_Free; in an SEH frame, its script strings released
void BroLvl_gela_DynArray_Resize_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D5C30 push 0xFFFFFFFF
    Push(c, 0x350A09u);  // 005D5C32 push 0x350A09
    c.eax = R32(c.fs_base);  // 005D5C37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D5C3D push eax
    W32(c.fs_base, c.esp);  // 005D5C3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005D5C45 push ecx
    Push(c, c.ebx);  // 005D5C46 push ebx
    Push(c, c.ebp);  // 005D5C47 push ebp
    Push(c, c.esi);  // 005D5C48 push esi
    Push(c, c.edi);  // 005D5C49 push edi
    c.edi = R32(c.esp + 0x30u);  // 005D5C4A mov edi, [esp+0x30]
    c.ebx = R32(c.esp + 0x28u);  // 005D5C4E mov ebx, [esp+0x28]
    c.esi = 0u;  // 005D5C52 xor esi, esi
    c.eax = 0u;  // 005D5C54 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 005D5C58 setnle al
    W32(c.esp + 0x1Cu, c.esi);  // 005D5C5B mov [esp+0x1C], esi
    if (c.eax == c.esi) goto loc_005D5CBF;  // 005D5C61 jz 0x005D5CBF
    c.ebp = R32(c.esp + 0x34u);  // 005D5C63 mov ebp, [esp+0x34]
loc_005D5C67:
    ua = c.esi; ub = c.edi;
    Push(c, c.ecx);  // 005D5C69 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 005D5C6A mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 005D5C6E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D5C70 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005D5C74 mov [eax], ecx
    if (ua >= ub) {  // 005D5C76 jb 0x005D5C91
        c.eax = c.esi + 0x1u;  // 005D5C78 lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 005D5C7B lea edx, [eax+0x03]
        Push(c, c.edx);  // 005D5C7E push edx
        Push(c, c.eax);  // 005D5C7F push eax
        c.ecx = c.esp + 0x34u;  // 005D5C80 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x005D5C89);  // 005D5C84 call 0x00015A90
        c.ebx = R32(c.esp + 0x2Cu);  // 005D5C89 mov ebx, [esp+0x2C]
        c.edi = R32(c.esp + 0x34u);  // 005D5C8D mov edi, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x28u);  // 005D5C91 mov edx, [esp+0x28]
    Push(c, c.ebp);  // 005D5C95 push ebp
    Push(c, c.ecx);  // 005D5C96 push ecx
    c.ecx = R32(c.ebx + c.esi * 4);  // 005D5C97 mov ecx, [ebx+esi*4]
    c.eax = c.esp;  // 005D5C9A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D5C9C mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005D5CA0 push ecx
    W32(c.eax, c.ecx);  // 005D5CA1 mov [eax], ecx
    c.eax = c.esp;  // 005D5CA3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D5CA5 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005D5CA9 mov [eax], edx
    CallAt(c, 0x005C7BB0, 0x005D5CB0);  // 005D5CAB call 0x005C7BB0
    c.esp = c.esp + 0x10u;  // 005D5CB0 add esp, 0x10
    c.esi = c.esi + 1u;  // 005D5CB3 inc esi
    c.eax = 0u;  // 005D5CB4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 005D5CB8 setl al
    if (c.eax != 0) goto loc_005D5C67;  // 005D5CBD jnz 0x005D5C67
loc_005D5CBF:
    ua = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005D5CC1 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua != 0) {  // 005D5CC9 jz 0x005D5CD4
        Push(c, c.ebx);  // 005D5CCB push ebx
        CallAt(c, 0x002F5E10, 0x005D5CD1);  // 005D5CCC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D5CD1 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 005D5CD4 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 005D5CD8 pop edi
    c.esi = Pop(c);  // 005D5CD9 pop esi
    c.ebp = Pop(c);  // 005D5CDA pop ebp
    W32(c.fs_base, c.ecx);  // 005D5CDB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D5CE2 pop ebx
    c.esp = c.esp + 0x10u;  // 005D5CE3 add esp, 0x10
    return Ret(c);  // 005D5CE6 ret
}

// BroLvl_gela_QueueNotify_GetEntArray_trig_evnt2_beach_drone_start (005D95D0): calls 0x5BD690 ("trig_evnt2_beach_drone_start"), the script interface's Scr_QueueNotify, Scr_GetEntArray ("path_event02_drone_beach_A"), Scr_StartThread_ent_arrent_i_PROLOGUE, Scr_Free (notify hashes 0xFFFFFFFF, 0x188215A2); sets to 1 the byte +0x30 of an object it holds (the level object for a notify); threads of BroLvl_gela_Event2DronesRunning; in an SEH frame, its script strings released
void BroLvl_gela_QueueNotify_GetEntArray_trig_evnt2_beach_drone_start(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D95D0 push 0xFFFFFFFF
    Push(c, 0x350D7Bu);  // 005D95D2 push 0x350D7B
    c.eax = R32(c.fs_base);  // 005D95D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D95DD push eax
    W32(c.fs_base, c.esp);  // 005D95DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005D95E5 sub esp, 0x14
    Push(c, c.ebx);  // 005D95E8 push ebx
    c.eax = 0xD786B4Cu;  // 005D95E9 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005D95EE push eax
    Push(c, c.ecx);  // 005D95EF push ecx
    c.ecx = c.esp;  // 005D95F0 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005D95F2 mov [esp+0x0C], esp
    Push(c, 0x80BB1Cu);  // 005D95F6 push 0x80BB1C
    CallAt(c, 0x0011EB50, 0x005D9600);  // 005D95FB call 0x0011EB50
    CallAt(c, 0x005BD690, 0x005D9605);  // 005D9600 call 0x005BD690
    c.eax = R32(0x921EBCu);  // 005D9605 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x8A4u);  // 005D960A mov eax, [eax+0x8A4]
    Push(c, 0x188215A2u);  // 005D9610 push 0x188215A2
    Push(c, c.eax);  // 005D9615 push eax
    CallAt(c, R32(0x9221A4u), 0x005D961C);  // 005D9616 call [0x009221A4]
    c.ebx = 0u;  // 005D961C xor ebx, ebx
    c.esp = c.esp + 0x10u;  // 005D961E add esp, 0x10
    W32(c.esp + 0xCu, c.ebx);  // 005D9621 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 005D9625 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 005D9629 mov [esp+0x14], ebx
    Push(c, 0x80BB00u);  // 005D962D push 0x80BB00
    c.ecx = c.esp + 0x8u;  // 005D9632 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.ebx);  // 005D9636 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x005D963F);  // 005D963A call 0x0011EB50
    Push(c, c.ebx);  // 005D963F push ebx
    c.ecx = c.esp + 0x10u;  // 005D9640 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005D9644 push ecx
    c.eax = 0x2D36ED4Eu;  // 005D9645 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D964A push eax
    c.edx = c.esp + 0x10u;  // 005D964B lea edx, [esp+0x10]
    Push(c, c.edx);  // 005D964F push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 005D9650 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x005D965A);  // 005D9655 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D965A add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005D965D lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005D9661 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005D966A);  // 005D9665 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D966A mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005D9671 jz 0x005D9678
        c.ecx = c.eax + 0x4u;  // 005D9673 lea ecx, [eax+0x04]
        goto loc_005D967A;  // 005D9676 jmp 0x005D967A
    }
    c.ecx = 0u;  // 005D9678 xor ecx, ecx
loc_005D967A:
    c.eax = c.esp + 0x4u;  // 005D967A lea eax, [esp+0x04]
    Push(c, c.eax);  // 005D967E push eax
    c.edx = c.esp + 0x10u;  // 005D967F lea edx, [esp+0x10]
    Push(c, c.edx);  // 005D9683 push edx
    Push(c, c.ecx);  // 005D9684 push ecx
    c.ecx = R32(c.ecx);  // 005D9685 mov ecx, [ecx]
    c.eax = c.esp;  // 005D9687 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D9689 mov [esp+0x14], esp
    Push(c, 0x5CCCD0u);  // 005D968D push 0x5CCCD0
    Push(c, c.ebx);  // 005D9692 push ebx
    Push(c, c.ebx);  // 005D9693 push ebx
    Push(c, c.ebx);  // 005D9694 push ebx
    Push(c, c.ebx);  // 005D9695 push ebx
    W32(c.esp + 0x24u, 0x30u);  // 005D9696 mov dword ptr [esp+0x24], 0x30
    W32(c.eax, c.ecx);  // 005D969E mov [eax], ecx
    CallAt(c, 0x0045E0C0, 0x005D96A5);  // 005D96A0 call 0x0045E0C0
    c.eax = R32(c.esp + 0x2Cu);  // 005D96A5 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x20u;  // 005D96A9 add esp, 0x20
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005D96AE mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 005D96B6 jz 0x005D96C1
        Push(c, c.eax);  // 005D96B8 push eax
        CallAt(c, 0x002F5E10, 0x005D96BE);  // 005D96B9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D96BE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 005D96C1 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 005D96C5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D96CC pop ebx
    c.esp = c.esp + 0x20u;  // 005D96CD add esp, 0x20
    return Ret(c);  // 005D96D0 ret
}

// BroLvl_gela_DynArray_Resize_StartThread_ent_ptrvec_ORAN (005D9E80): calls DynArray_Resize (3 times), Scr_StartThread_ent_ptrvec_ORAN, Scr_Wait, the script interface's GScr_SetGoalEntity, Scr_Free; in an SEH frame, its script strings released
void BroLvl_gela_DynArray_Resize_StartThread_ent_ptrvec_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D9E80 push 0xFFFFFFFF
    Push(c, 0x350DEBu);  // 005D9E82 push 0x350DEB
    c.eax = R32(c.fs_base);  // 005D9E87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D9E8D push eax
    W32(c.fs_base, c.esp);  // 005D9E8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005D9E95 sub esp, 0x10
    Push(c, c.esi);  // 005D9E98 push esi
    Push(c, c.edi);  // 005D9E99 push edi
    c.edi = 0u;  // 005D9E9A xor edi, edi
    W32(c.esp + 0xCu, c.edi);  // 005D9E9C mov [esp+0x0C], edi
    W32(c.esp + 0x10u, c.edi);  // 005D9EA0 mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 005D9EA4 mov [esp+0x14], edi
    Push(c, 0x4u);  // 005D9EA8 push 0x04
    Push(c, 0x1u);  // 005D9EAA push 0x01
    c.ecx = c.esp + 0x14u;  // 005D9EAC lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 005D9EB0 mov [esp+0x28], edi
    CallAt(c, 0x00015A90, 0x005D9EB9);  // 005D9EB4 call 0x00015A90
    c.eax = R32(0x921EBCu);  // 005D9EB9 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x864u);  // 005D9EBE mov ecx, [eax+0x864]
    ua = R32(c.esp + 0x14u); ub = 0x1u;
    c.esi = R32(c.esp + 0xCu);  // 005D9EC9 mov esi, [esp+0x0C]
    W32(c.esi, c.ecx);  // 005D9ECD mov [esi], ecx
    if (ua <= ub) {  // 005D9ECF jnbe 0x005D9EE2
        Push(c, 0x5u);  // 005D9ED1 push 0x05
        Push(c, 0x2u);  // 005D9ED3 push 0x02
        c.ecx = c.esp + 0x14u;  // 005D9ED5 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x005D9EDE);  // 005D9ED9 call 0x00015A90
        c.esi = R32(c.esp + 0xCu);  // 005D9EDE mov esi, [esp+0x0C]
    }
    c.edx = R32(0x921EBCu);  // 005D9EE2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005D9EE8 mov eax, [edx+0x840]
    W32(c.esi + 0x4u, c.eax);  // 005D9EEE mov [esi+0x04], eax
    if (R32(c.esp + 0x14u) <= 0x2u) {  // 005D9EF6 jnbe 0x005D9F09
        Push(c, 0x6u);  // 005D9EF8 push 0x06
        Push(c, 0x3u);  // 005D9EFA push 0x03
        c.ecx = c.esp + 0x14u;  // 005D9EFC lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x005D9F05);  // 005D9F00 call 0x00015A90
        c.esi = R32(c.esp + 0xCu);  // 005D9F05 mov esi, [esp+0x0C]
    }
    c.ecx = R32(0x921EBCu);  // 005D9F09 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x8A4u);  // 005D9F0F mov edx, [ecx+0x8A4]
    W32(c.esi + 0x8u, c.edx);  // 005D9F15 mov [esi+0x08], edx
    c.eax = R32(0x921EBCu);  // 005D9F18 mov eax, [0x00921EBC]
    if (c.eax != c.edi) {  // 005D9F1F jz 0x005D9F26
        c.ecx = c.eax + 0x4u;  // 005D9F21 lea ecx, [eax+0x04]
        goto loc_005D9F28;  // 005D9F24 jmp 0x005D9F28
    }
    c.ecx = 0u;  // 005D9F26 xor ecx, ecx
loc_005D9F28:
    c.eax = c.esp + 0xCu;  // 005D9F28 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005D9F2C push eax
    Push(c, c.ecx);  // 005D9F2D push ecx
    c.ecx = R32(c.ecx);  // 005D9F2E mov ecx, [ecx]
    c.eax = c.esp;  // 005D9F30 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005D9F32 mov [esp+0x10], esp
    Push(c, 0x5D5E10u);  // 005D9F36 push 0x5D5E10
    Push(c, c.edi);  // 005D9F3B push edi
    Push(c, c.edi);  // 005D9F3C push edi
    Push(c, c.edi);  // 005D9F3D push edi
    Push(c, c.edi);  // 005D9F3E push edi
    W32(c.eax, c.ecx);  // 005D9F3F mov [eax], ecx
    CallAt(c, 0x004B1850, 0x005D9F46);  // 005D9F41 call 0x004B1850
    Push(c, 0x3F800000u);  // 005D9F46 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005D9F50);  // 005D9F4B call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005D9F50 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005D9F55 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x848u);  // 005D9F5B mov eax, [eax+0x848]
    Push(c, c.ecx);  // 005D9F61 push ecx
    Push(c, c.eax);  // 005D9F62 push eax
    CallAt(c, R32(0x92268Cu), 0x005D9F69);  // 005D9F63 call [0x0092268C]
    c.esp = c.esp + 0x28u;  // 005D9F69 add esp, 0x28
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005D9F6E mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 005D9F76 jz 0x005D9F81
        Push(c, c.esi);  // 005D9F78 push esi
        CallAt(c, 0x002F5E10, 0x005D9F7E);  // 005D9F79 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D9F7E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 005D9F81 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 005D9F85 pop edi
    W32(c.fs_base, c.ecx);  // 005D9F86 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005D9F8D pop esi
    c.esp = c.esp + 0x1Cu;  // 005D9F8E add esp, 0x1C
    return Ret(c);  // 005D9F91 ret
}

// Scr_StartThread_ent_ent_GELA_2 (005F8300): calls the script interface's ScrEnt_GetOrigin ("drones_prone"), BroScr_SpawnDrone, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("delete drones"), the script interface's GScr_Delete; in an SEH frame, its script strings released
void Scr_StartThread_ent_ent_GELA_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F8300 push 0xFFFFFFFF
    Push(c, 0x35278Fu);  // 005F8302 push 0x35278F
    c.eax = R32(c.fs_base);  // 005F8307 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F830D push eax
    W32(c.fs_base, c.esp);  // 005F830E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005F8315 sub esp, 0x14
    c.eax = R32(0x922EC0u);  // 005F8318 mov eax, [0x00922EC0]
    Push(c, c.esi);  // 005F831D push esi
    Push(c, c.edi);  // 005F831E push edi
    Push(c, c.eax);  // 005F831F push eax
    Push(c, c.ecx);  // 005F8320 push ecx
    c.ecx = c.esp;  // 005F8321 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F8323 mov [esp+0x14], esp
    Push(c, 0x80D52Cu);  // 005F8327 push 0x80D52C
    CallAt(c, 0x0011EB50, 0x005F8331);  // 005F832C call 0x0011EB50
    c.esi = R32(c.esp + 0x34u);  // 005F8331 mov esi, [esp+0x34]
    c.ecx = c.esp + 0x18u;  // 005F8335 lea ecx, [esp+0x18]
    Push(c, c.esi);  // 005F8339 push esi
    Push(c, c.ecx);  // 005F833A push ecx
    W32(c.esp + 0x34u, 0x0u);  // 005F833B mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922B20u), 0x005F8349);  // 005F8343 call [0x00922B20]
    Push(c, c.ecx);  // 005F8349 push ecx
    c.ecx = R32(c.eax);  // 005F834A mov ecx, [eax]
    c.edx = c.esp;  // 005F834C mov edx, esp
    W32(c.edx, c.ecx);  // 005F834E mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 005F8350 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005F8353 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 005F8356 mov [edx+0x04], ecx
    c.ecx = c.esp + 0x1Cu;  // 005F8359 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F835D push ecx
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005F835E mov dword ptr [esp+0x3C], 0xFFFFFFFF
    W32(c.edx + 0x8u, c.eax);  // 005F8366 mov [edx+0x08], eax
    CallAt(c, 0x00169810, 0x005F836E);  // 005F8369 call 0x00169810
    c.edi = R32(c.esp + 0x20u);  // 005F836E mov edi, [esp+0x20]
    Push(c, 0x10u);  // 005F8372 push 0x10
    CallAt(c, R32(0x922928u), 0x005F837A);  // 005F8374 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F837A add esp, 0x1C
    if (c.eax != 0) {  // 005F837F jz 0x005F8396
        W32(c.eax, 0x7F4A28u);  // 005F8381 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5F6960u);  // 005F8387 mov dword ptr [eax+0x04], 0x5F6960
        W32(c.eax + 0x8u, c.edi);  // 005F838E mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005F8391 mov [eax+0x0C], esi
        goto loc_005F8398;  // 005F8394 jmp 0x005F8398
    }
    c.eax = 0u;  // 005F8396 xor eax, eax
loc_005F8398:
    Push(c, 0x0u);  // 005F8398 push 0x00
    Push(c, c.eax);  // 005F839A push eax
    Push(c, c.edi);  // 005F839B push edi
    Push(c, 0x0u);  // 005F839C push 0x00
    Push(c, 0x0u);  // 005F839E push 0x00
    Push(c, 0x0u);  // 005F83A0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F83A8);  // 005F83A2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005F83A8 add esp, 0x18
    Push(c, 0x808F88u);  // 005F83AB push 0x808F88
    Push(c, c.ecx);  // 005F83B0 push ecx
    c.eax = c.esp;  // 005F83B1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005F83B3 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 005F83B7 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005F83BE);  // 005F83B9 call 0x0011E750
    c.edx = R32(c.esp + 0x10u);  // 005F83BE mov edx, [esp+0x10]
    Push(c, c.edx);  // 005F83C2 push edx
    CallAt(c, R32(0x922540u), 0x005F83C9);  // 005F83C3 call [0x00922540]
    c.ecx = R32(c.esp + 0x28u);  // 005F83C9 mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 005F83CD add esp, 0x0C
    c.edi = Pop(c);  // 005F83D0 pop edi
    W32(c.fs_base, c.ecx);  // 005F83D1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005F83D8 pop esi
    c.esp = c.esp + 0x20u;  // 005F83D9 add esp, 0x20
    return Ret(c);  // 005F83DC ret
}

// Scr_StartThread_ent_GELA_6 (005FD940): calls the script interface's GScr_GetEntArray ("dukw_gunner"), BroLvl_gela_Event1Dukws, the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_ent_GELA_6(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005FD940 push 0xFFFFFFFF
    Push(c, 0x352B2Bu);  // 005FD942 push 0x352B2B
    c.eax = R32(c.fs_base);  // 005FD947 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005FD94D push eax
    W32(c.fs_base, c.esp);  // 005FD94E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005FD955 push ecx
    c.eax = R32(0x921EBCu);  // 005FD956 mov eax, [0x00921EBC]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x8C0u)));  // 005FD95B mov al, byte ptr [eax+0x8C0]
    if ((c.eax & 0xFF) != 0) goto loc_005FDA14;  // 005FD963 jnz 0x005FDA14
    Push(c, c.esi);  // 005FD969 push esi
    Push(c, 0x80CFC0u);  // 005FD96A push 0x80CFC0
    c.ecx = c.esp + 0x8u;  // 005FD96F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005FD978);  // 005FD973 call 0x0011EB50
    Push(c, 0x0u);  // 005FD978 push 0x00
    Push(c, 0x0u);  // 005FD97A push 0x00
    Push(c, 0x0u);  // 005FD97C push 0x00
    c.ecx = c.esp + 0x10u;  // 005FD97E lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005FD982 push 0xD786B4C
    Push(c, c.ecx);  // 005FD987 push ecx
    W32(c.esp + 0x24u, 0x0u);  // 005FD988 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x005FD996);  // 005FD990 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005FD996 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005FD999 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005FD99D mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005FD99F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005FD9AC);  // 005FD9A7 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005FD9AC mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x858u);  // 005FD9B2 mov eax, [edx+0x858]
    if (c.eax == 0) goto loc_005FDA13;  // 005FD9BA jz 0x005FDA13
    CallAt(c, 0x005F6CE0, 0x005FD9C1);  // 005FD9BC call 0x005F6CE0
    Push(c, c.esi);  // 005FD9C1 push esi
    CallAt(c, R32(0x922540u), 0x005FD9C8);  // 005FD9C2 call [0x00922540]
    c.eax = R32(0x921EBCu);  // 005FD9C8 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005FD9CD add esp, 0x04
    if (c.eax != 0) {  // 005FD9D2 jz 0x005FD9D9
        c.eax = c.eax + 0x4u;  // 005FD9D4 add eax, 0x04
        goto loc_005FD9DB;  // 005FD9D7 jmp 0x005FD9DB
    }
    c.eax = 0u;  // 005FD9D9 xor eax, eax
loc_005FD9DB:
    c.esi = R32(c.eax);  // 005FD9DB mov esi, [eax]
    Push(c, 0xCu);  // 005FD9DD push 0x0C
    CallAt(c, R32(0x922928u), 0x005FD9E5);  // 005FD9DF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FD9E5 add esp, 0x04
    if (c.eax != 0) {  // 005FD9EA jz 0x005FD9FE
        W32(c.eax, 0x7F5BA0u);  // 005FD9EC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5FCCE0u);  // 005FD9F2 mov dword ptr [eax+0x04], 0x5FCCE0
        W32(c.eax + 0x8u, c.esi);  // 005FD9F9 mov [eax+0x08], esi
        goto loc_005FDA00;  // 005FD9FC jmp 0x005FDA00
    }
    c.eax = 0u;  // 005FD9FE xor eax, eax
loc_005FDA00:
    Push(c, 0x0u);  // 005FDA00 push 0x00
    Push(c, c.eax);  // 005FDA02 push eax
    Push(c, c.esi);  // 005FDA03 push esi
    Push(c, 0x0u);  // 005FDA04 push 0x00
    Push(c, 0x0u);  // 005FDA06 push 0x00
    Push(c, 0x0u);  // 005FDA08 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FDA10);  // 005FDA0A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FDA10 add esp, 0x18
loc_005FDA13:
    c.esi = Pop(c);  // 005FDA13 pop esi
loc_005FDA14:
    c.ecx = R32(c.esp + 0x4u);  // 005FDA14 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005FDA18 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005FDA1F add esp, 0x10
    return Ret(c);  // 005FDA22 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005B7E10) { decomp::BroLvl_gela_Spawn_WaitFrames_script_origin(ctx); }
DECOMP_FUNC(005B81D0) { decomp::BroLvl_gela_EndOn_RandomFloatRange(ctx); }
DECOMP_FUNC(005B82C0) { decomp::BroLvl_gela_GetNode_EndOn_targetname(ctx); }
DECOMP_FUNC(005B8D50) { decomp::BroLvl_gela_EndOn_Wait_BAN_BLO_Thatsrightrun(ctx); }
DECOMP_FUNC(005BAF20) { decomp::BroLvl_gela_WaitTill_PlaySound_building1_exp2(ctx); }
DECOMP_FUNC(005BD480) { decomp::BroLvl_gela_ScrWait_NotifyName_Call2FE3B0ByName_obj_1_mg_nest_cleared(ctx); }
DECOMP_FUNC(005BD9B0) { decomp::BroLvl_gela_StopwatchCountdown(ctx); }
DECOMP_FUNC(005BE4C0) { decomp::BroLvl_gela_EndOn_RandomFloatRange_mf_star_10_30_w(ctx); }
DECOMP_FUNC(005C0649) { decomp::BroLvl_gela_Wait_GetOrigin_movedone(ctx); }
DECOMP_FUNC(005C0B10) { decomp::BroLvl_gela_RandomInt_PlaySoundWithNotify_GEL_E05L02_HAW_GoodWorkRa(ctx); }
DECOMP_FUNC(005C11A9) { decomp::BroLvl_gela_Wait_GetOrigin_movedone_5C11A9(ctx); }
DECOMP_FUNC(005C3230) { decomp::BroLvl_gela_Wait_GetEntArray_path_event01_dock_drones(ctx); }
DECOMP_FUNC(005C45F0) { decomp::BroLvl_gela_Event8Apc(ctx); }
DECOMP_FUNC(005C8DD0) { decomp::BroLvl_gela_EndOnString_GetEntArray_stop_cruisers(ctx); }
DECOMP_FUNC(005D0AD0) { decomp::BroLvl_gela_Wait_DynArray_Resize_5D0AD0(ctx); }
DECOMP_FUNC(005D59F0) { decomp::BroLvl_gela_DynArray_Resize_Free_5D59F0(ctx); }
DECOMP_FUNC(005D5B70) { decomp::BroLvl_gela_DynArray_Resize_Free_5D5B70(ctx); }
DECOMP_FUNC(005D5C30) { decomp::BroLvl_gela_DynArray_Resize_Free(ctx); }
DECOMP_FUNC(005D95D0) { decomp::BroLvl_gela_QueueNotify_GetEntArray_trig_evnt2_beach_drone_start(ctx); }
DECOMP_FUNC(005D9E80) { decomp::BroLvl_gela_DynArray_Resize_StartThread_ent_ptrvec_ORAN(ctx); }
DECOMP_FUNC(005F8300) { decomp::Scr_StartThread_ent_ent_GELA_2(ctx); }
DECOMP_FUNC(005FD940) { decomp::Scr_StartThread_ent_GELA_6(ctx); }
