// script / KASSPASS mission section, agent 1 round 64: kasspass level script functions (one per code shape; the functions of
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

// BroLvl_kasserine_pass_HowitzerFire (004EADE0): the texts tag_flash, script_origin, howitzer_turret, howitzer_fire; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x92261C, 0x922620, 0x9222F0, 0x922B24, 0x922BA4, 0x9221DC; an SEH frame
void BroLvl_kasserine_pass_HowitzerFire(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EADE0 push 0xFFFFFFFF
    Push(c, 0x345EAAu);  // 004EADE2 push 0x345EAA
    c.eax = R32(c.fs_base);  // 004EADE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EADED push eax
    W32(c.fs_base, c.esp);  // 004EADEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004EADF5 sub esp, 0x20
    Push(c, c.esi);  // 004EADF8 push esi
    Push(c, c.edi);  // 004EADF9 push edi
    Push(c, 0x8389C0u);  // 004EADFA push 0x8389C0
    c.ecx = c.esp + 0xCu;  // 004EADFF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EAE08);  // 004EAE03 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004EAE08 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x38u);  // 004EAE10 mov esi, [esp+0x38]
    c.eax = c.esp + 0x8u;  // 004EAE14 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004EAE18 push eax
    c.ecx = c.esp + 0x14u;  // 004EAE19 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004EAE1D push ecx
    Push(c, c.esi);  // 004EAE1E push esi
    W32(c.esp + 0x3Cu, 0x0u);  // 004EAE1F mov dword ptr [esp+0x3C], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004EAE27 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004EAE2D movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004EAE33 movss [esp+0x24], xmm0
    CallAt(c, R32(0x92261Cu), 0x004EAE3F);  // 004EAE39 call [0x0092261C]
    c.ecx = R32(c.esp + 0x24u);  // 004EAE3F mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x1Cu);  // 004EAE43 mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 004EAE47 mov eax, [esp+0x20]
    W32(c.esp + 0x30u, c.ecx);  // 004EAE4B mov [esp+0x30], ecx
    c.edi = c.edi | 0xFFFFFFFFu;  // 004EAE4F or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 004EAE52 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004EAE55 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edx);  // 004EAE59 mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.eax);  // 004EAE5D mov [esp+0x20], eax
    W32(c.esp + 0x30u, c.edi);  // 004EAE61 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004EAE6A);  // 004EAE65 call 0x0011D640
    Push(c, 0x8389C0u);  // 004EAE6A push 0x8389C0
    c.ecx = c.esp + 0xCu;  // 004EAE6F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EAE78);  // 004EAE73 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004EAE78 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x8u;  // 004EAE80 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004EAE84 push edx
    c.eax = c.esp + 0x14u;  // 004EAE85 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004EAE89 push eax
    Push(c, c.esi);  // 004EAE8A push esi
    W32(c.esp + 0x3Cu, 0x1u);  // 004EAE8B mov dword ptr [esp+0x3C], 0x01
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004EAE93 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004EAE99 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004EAE9F movss [esp+0x24], xmm0
    CallAt(c, R32(0x922620u), 0x004EAEAB);  // 004EAEA5 call [0x00922620]
    c.esp = c.esp + 0xCu;  // 004EAEAB add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004EAEAE lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, c.edi);  // 004EAEB2 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004EAEBB);  // 004EAEB6 call 0x0011D640
    Push(c, 0x83AB88u);  // 004EAEBB push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 004EAEC0 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EAEC9);  // 004EAEC4 call 0x0011EB50
    Push(c, 0x0u);  // 004EAEC9 push 0x00
    c.ecx = c.esp + 0x20u;  // 004EAECB lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004EAECF push ecx
    c.edx = c.esp + 0x10u;  // 004EAED0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004EAED4 push edx
    W32(c.esp + 0x3Cu, 0x2u);  // 004EAED5 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9222F0u), 0x004EAEE3);  // 004EAEDD call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 004EAEE3 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004EAEE6 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004EAEEA mov esi, eax
    W32(c.esp + 0x30u, c.edi);  // 004EAEEC mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004EAEF5);  // 004EAEF0 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 004EAEF5 mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 004EAEF9 mov edx, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 004EAEFD sub esp, 0x0C
    c.eax = c.esp;  // 004EAF00 mov eax, esp
    W32(c.eax, c.ecx);  // 004EAF02 mov [eax], ecx
    c.ecx = R32(c.esp + 0x30u);  // 004EAF04 mov ecx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 004EAF08 mov [eax+0x04], edx
    Push(c, c.esi);  // 004EAF0B push esi
    W32(c.eax + 0x8u, c.ecx);  // 004EAF0C mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x004EAF15);  // 004EAF0F call [0x00922B24]
    c.eax = R32(c.esp + 0x20u);  // 004EAF15 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 004EAF19 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 004EAF1D add esp, 0x04
    c.edx = c.esp;  // 004EAF20 mov edx, esp
    W32(c.edx, c.eax);  // 004EAF22 mov [edx], eax
    c.eax = R32(c.esp + 0x24u);  // 004EAF24 mov eax, [esp+0x24]
    W32(c.edx + 0x4u, c.ecx);  // 004EAF28 mov [edx+0x04], ecx
    Push(c, c.esi);  // 004EAF2B push esi
    W32(c.edx + 0x8u, c.eax);  // 004EAF2C mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x004EAF35);  // 004EAF2F call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 004EAF35 add esp, 0x10
    Push(c, 0x7FF7E8u);  // 004EAF38 push 0x7FF7E8
    c.ecx = c.esp + 0xCu;  // 004EAF3D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EAF46);  // 004EAF41 call 0x0011EB50
    Push(c, 0x0u);  // 004EAF46 push 0x00
    Push(c, 0x0u);  // 004EAF48 push 0x00
    Push(c, 0x0u);  // 004EAF4A push 0x00
    c.ecx = c.esp + 0x14u;  // 004EAF4C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004EAF50 push ecx
    Push(c, c.esi);  // 004EAF51 push esi
    W32(c.esp + 0x44u, 0x3u);  // 004EAF52 mov dword ptr [esp+0x44], 0x03
    CallAt(c, R32(0x9221DCu), 0x004EAF60);  // 004EAF5A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004EAF60 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004EAF63 lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, c.edi);  // 004EAF67 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004EAF70);  // 004EAF6B call 0x0011D640
    Push(c, 0x7FF7D8u);  // 004EAF70 push 0x7FF7D8
    c.ecx = c.esp + 0x10u;  // 004EAF75 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004EAF7E);  // 004EAF79 call 0x0011EB50
    Push(c, 0x0u);  // 004EAF7E push 0x00
    Push(c, 0x0u);  // 004EAF80 push 0x00
    Push(c, 0x0u);  // 004EAF82 push 0x00
    c.edx = c.esp + 0x18u;  // 004EAF84 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004EAF88 push edx
    Push(c, c.esi);  // 004EAF89 push esi
    W32(c.esp + 0x44u, 0x4u);  // 004EAF8A mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9221DCu), 0x004EAF98);  // 004EAF92 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004EAF98 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004EAF9B lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.edi);  // 004EAF9F mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004EAFA8);  // 004EAFA3 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 004EAFA8 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 004EAFAC pop edi
    W32(c.fs_base, c.ecx);  // 004EAFAD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EAFB4 pop esi
    c.esp = c.esp + 0x2Cu;  // 004EAFB5 add esp, 0x2C
    return Ret(c);  // 004EAFB8 ret
}

// BroLvl_kasserine_pass_PanzerIVFakeFire (004EBBD0): the texts death, tag_flash, script_origin, panzerIV_turret, PanzerIV_Fake_Fire, PanzerIV_Fake_Fire_Ringoff, artillery_generic; calls Scr_EndOnString, ScriptString_FromText, ScriptString_Release; the script interface's 0x9228CC, 0x92261C, 0x922620, 0x9222F0, 0x922B24, 0x922BA4, 0x9221DC, 0x922B20, 0x922428; an SEH frame
void BroLvl_kasserine_pass_PanzerIVFakeFire(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EBBD0 push 0xFFFFFFFF
    Push(c, 0x345F56u);  // 004EBBD2 push 0x345F56
    c.eax = R32(c.fs_base);  // 004EBBD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EBBDD push eax
    W32(c.fs_base, c.esp);  // 004EBBDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 004EBBE5 sub esp, 0x34
    Push(c, c.ebx);  // 004EBBE8 push ebx
    Push(c, c.esi);  // 004EBBE9 push esi
    c.esi = R32(c.esp + 0x4Cu);  // 004EBBEA mov esi, [esp+0x4C]
    Push(c, c.edi);  // 004EBBEE push edi
    Push(c, 0x831F60u);  // 004EBBEF push 0x831F60
    Push(c, c.ecx);  // 004EBBF4 push ecx
    c.eax = c.esp;  // 004EBBF5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004EBBF7 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004EBBFB mov [eax], esi
    CallAt(c, 0x0011D930, 0x004EBC02);  // 004EBBFD call 0x0011D930
    c.xmm[0] = X86Xmm{};  // 004EBC02 xorps xmm0, xmm0
    c.ebx = R32(c.esp + 0x5Cu);  // 004EBC05 mov ebx, [esp+0x5C]
    c.eax = c.esp + 0x18u;  // 004EBC09 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004EBC0D push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004EBC0E movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004EBC14 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 004EBC1A movss xmm0, dword ptr [0x007E5BF0]
    Push(c, c.ebx);  // 004EBC22 push ebx
    Push(c, c.esi);  // 004EBC23 push esi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004EBC24 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x9228CCu), 0x004EBC30);  // 004EBC2A call [0x009228CC]
    c.esp = c.esp + 0x14u;  // 004EBC30 add esp, 0x14
    Push(c, 0x8389C0u);  // 004EBC33 push 0x8389C0
    c.ecx = c.esp + 0x54u;  // 004EBC38 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x004EBC41);  // 004EBC3C call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004EBC41 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x50u;  // 004EBC49 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 004EBC4D push ecx
    c.edx = c.esp + 0x14u;  // 004EBC4E lea edx, [esp+0x14]
    Push(c, c.edx);  // 004EBC52 push edx
    Push(c, c.esi);  // 004EBC53 push esi
    W32(c.esp + 0x54u, 0x0u);  // 004EBC54 mov dword ptr [esp+0x54], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004EBC5C movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004EBC62 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004EBC68 movss [esp+0x24], xmm0
    CallAt(c, R32(0x92261Cu), 0x004EBC74);  // 004EBC6E call [0x0092261C]
    c.ecx = R32(c.esp + 0x20u);  // 004EBC74 mov ecx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 004EBC78 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x24u);  // 004EBC7C mov edx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.ecx);  // 004EBC80 mov [esp+0x2C], ecx
    c.edi = c.edi | 0xFFFFFFFFu;  // 004EBC84 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 004EBC87 add esp, 0x0C
    c.ecx = c.esp + 0x50u;  // 004EBC8A lea ecx, [esp+0x50]
    W32(c.esp + 0x1Cu, c.eax);  // 004EBC8E mov [esp+0x1C], eax
    W32(c.esp + 0x24u, c.edx);  // 004EBC92 mov [esp+0x24], edx
    W32(c.esp + 0x48u, c.edi);  // 004EBC96 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x004EBC9F);  // 004EBC9A call 0x0011D640
    Push(c, 0x8389C0u);  // 004EBC9F push 0x8389C0
    c.ecx = c.esp + 0x54u;  // 004EBCA4 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x004EBCAD);  // 004EBCA8 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004EBCAD movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x50u;  // 004EBCB5 lea eax, [esp+0x50]
    Push(c, c.eax);  // 004EBCB9 push eax
    c.ecx = c.esp + 0x14u;  // 004EBCBA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004EBCBE push ecx
    Push(c, c.esi);  // 004EBCBF push esi
    W32(c.esp + 0x54u, 0x1u);  // 004EBCC0 mov dword ptr [esp+0x54], 0x01
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004EBCC8 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004EBCCE movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004EBCD4 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922620u), 0x004EBCE0);  // 004EBCDA call [0x00922620]
    c.esp = c.esp + 0xCu;  // 004EBCE0 add esp, 0x0C
    c.ecx = c.esp + 0x50u;  // 004EBCE3 lea ecx, [esp+0x50]
    W32(c.esp + 0x48u, c.edi);  // 004EBCE7 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x004EBCF0);  // 004EBCEB call 0x0011D640
    Push(c, 0x83AB88u);  // 004EBCF0 push 0x83AB88
    c.ecx = c.esp + 0x54u;  // 004EBCF5 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x004EBCFE);  // 004EBCF9 call 0x0011EB50
    Push(c, 0x0u);  // 004EBCFE push 0x00
    c.edx = c.esp + 0x20u;  // 004EBD00 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004EBD04 push edx
    c.eax = c.esp + 0x58u;  // 004EBD05 lea eax, [esp+0x58]
    Push(c, c.eax);  // 004EBD09 push eax
    W32(c.esp + 0x54u, 0x2u);  // 004EBD0A mov dword ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9222F0u), 0x004EBD18);  // 004EBD12 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 004EBD18 add esp, 0x0C
    c.esi = c.eax;  // 004EBD1B mov esi, eax
    W32(c.esp + 0x48u, c.edi);  // 004EBD1D mov [esp+0x48], edi
    c.ecx = c.esp + 0x50u;  // 004EBD21 lea ecx, [esp+0x50]
    CallAt(c, 0x0011D640, 0x004EBD2A);  // 004EBD25 call 0x0011D640
    c.edx = R32(c.esp + 0x1Cu);  // 004EBD2A mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 004EBD2E mov eax, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 004EBD32 sub esp, 0x0C
    c.ecx = c.esp;  // 004EBD35 mov ecx, esp
    W32(c.ecx, c.edx);  // 004EBD37 mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 004EBD39 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 004EBD3D mov [ecx+0x04], eax
    Push(c, c.esi);  // 004EBD40 push esi
    W32(c.ecx + 0x8u, c.edx);  // 004EBD41 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x004EBD4A);  // 004EBD44 call [0x00922B24]
    c.ecx = R32(c.esp + 0x20u);  // 004EBD4A mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 004EBD4E mov edx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 004EBD52 add esp, 0x04
    c.eax = c.esp;  // 004EBD55 mov eax, esp
    W32(c.eax, c.ecx);  // 004EBD57 mov [eax], ecx
    c.ecx = R32(c.esp + 0x24u);  // 004EBD59 mov ecx, [esp+0x24]
    W32(c.eax + 0x4u, c.edx);  // 004EBD5D mov [eax+0x04], edx
    Push(c, c.esi);  // 004EBD60 push esi
    W32(c.eax + 0x8u, c.ecx);  // 004EBD61 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x004EBD6A);  // 004EBD64 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 004EBD6A add esp, 0x10
    Push(c, 0x7FFA00u);  // 004EBD6D push 0x7FFA00
    c.ecx = c.esp + 0x54u;  // 004EBD72 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x004EBD7B);  // 004EBD76 call 0x0011EB50
    Push(c, 0x0u);  // 004EBD7B push 0x00
    Push(c, 0x0u);  // 004EBD7D push 0x00
    Push(c, 0x0u);  // 004EBD7F push 0x00
    c.edx = c.esp + 0x5Cu;  // 004EBD81 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 004EBD85 push edx
    Push(c, c.esi);  // 004EBD86 push esi
    W32(c.esp + 0x5Cu, 0x3u);  // 004EBD87 mov dword ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221DCu), 0x004EBD95);  // 004EBD8F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004EBD95 add esp, 0x14
    c.ecx = c.esp + 0x50u;  // 004EBD98 lea ecx, [esp+0x50]
    W32(c.esp + 0x48u, c.edi);  // 004EBD9C mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x004EBDA5);  // 004EBDA0 call 0x0011D640
    Push(c, 0x7FF9ECu);  // 004EBDA5 push 0x7FF9EC
    c.ecx = c.esp + 0x54u;  // 004EBDAA lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x004EBDB3);  // 004EBDAE call 0x0011EB50
    Push(c, 0x0u);  // 004EBDB3 push 0x00
    Push(c, 0x0u);  // 004EBDB5 push 0x00
    Push(c, 0x0u);  // 004EBDB7 push 0x00
    c.eax = c.esp + 0x5Cu;  // 004EBDB9 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 004EBDBD push eax
    Push(c, c.esi);  // 004EBDBE push esi
    W32(c.esp + 0x5Cu, 0x4u);  // 004EBDBF mov dword ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x9221DCu), 0x004EBDCD);  // 004EBDC7 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004EBDCD add esp, 0x14
    c.ecx = c.esp + 0x50u;  // 004EBDD0 lea ecx, [esp+0x50]
    W32(c.esp + 0x48u, c.edi);  // 004EBDD4 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x004EBDDD);  // 004EBDD8 call 0x0011D640
    Push(c, 0x7FF9D0u);  // 004EBDDD push 0x7FF9D0
    c.ecx = c.esp + 0x54u;  // 004EBDE2 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x004EBDEB);  // 004EBDE6 call 0x0011EB50
    Push(c, 0x0u);  // 004EBDEB push 0x00
    Push(c, 0x0u);  // 004EBDED push 0x00
    Push(c, 0x0u);  // 004EBDEF push 0x00
    c.ecx = c.esp + 0x5Cu;  // 004EBDF1 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 004EBDF5 push ecx
    Push(c, c.esi);  // 004EBDF6 push esi
    W32(c.esp + 0x5Cu, 0x5u);  // 004EBDF7 mov dword ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9221DCu), 0x004EBE05);  // 004EBDFF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004EBE05 add esp, 0x14
    c.ecx = c.esp + 0x50u;  // 004EBE08 lea ecx, [esp+0x50]
    W32(c.esp + 0x48u, c.edi);  // 004EBE0C mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x004EBE15);  // 004EBE10 call 0x0011D640
    Push(c, 0x7F50F0u);  // 004EBE15 push 0x7F50F0
    c.ecx = c.esp + 0x54u;  // 004EBE1A lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x004EBE23);  // 004EBE1E call 0x0011EB50
    Push(c, 0x0u);  // 004EBE23 push 0x00
    Push(c, 0x0u);  // 004EBE25 push 0x00
    Push(c, 0x0u);  // 004EBE27 push 0x00
    c.edx = c.esp + 0x5Cu;  // 004EBE29 lea edx, [esp+0x5C]
    W32(c.esp + 0x54u, 0x6u);  // 004EBE2D mov dword ptr [esp+0x54], 0x06
    Push(c, c.edx);  // 004EBE35 push edx
    Push(c, c.ebx);  // 004EBE36 push ebx
    CallAt(c, R32(0x9221DCu), 0x004EBE3D);  // 004EBE37 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004EBE3D add esp, 0x14
    c.ecx = c.esp + 0x50u;  // 004EBE40 lea ecx, [esp+0x50]
    W32(c.esp + 0x48u, c.edi);  // 004EBE44 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x004EBE4D);  // 004EBE48 call 0x0011D640
    c.eax = c.esp + 0x34u;  // 004EBE4D lea eax, [esp+0x34]
    Push(c, c.ebx);  // 004EBE51 push ebx
    Push(c, c.eax);  // 004EBE52 push eax
    CallAt(c, R32(0x922B20u), 0x004EBE59);  // 004EBE53 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004EBE59 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004EBE5B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004EBE5E mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 004EBE61 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 004EBE65 movss xmm0, dword ptr [esp+0x18]
    Push(c, 0x41C80000u);  // 004EBE6B push 0x41C80000
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004EBE70 movss [esp+0x34], xmm0
    W32(c.esp + 0x20u, c.edx);  // 004EBE76 mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 004EBE7A movss xmm0, dword ptr [esp+0x20]
    Push(c, 0x43C80000u);  // 004EBE80 push 0x43C80000
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004EBE85 movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.eax);  // 004EBE8B mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 004EBE8F movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB98u));  // 004EBE95 addss xmm0, [0x0083EB98]
    c.ecx = c.esp + 0x38u;  // 004EBE9D lea ecx, [esp+0x38]
    Push(c, 0x43960000u);  // 004EBEA1 push 0x43960000
    Push(c, c.ecx);  // 004EBEA6 push ecx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004EBEA7 movss [esp+0x48], xmm0
    CallAt(c, R32(0x922428u), 0x004EBEB3);  // 004EBEAD call [0x00922428]
    c.ecx = R32(c.esp + 0x58u);  // 004EBEB3 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 004EBEB7 add esp, 0x18
    c.edi = Pop(c);  // 004EBEBA pop edi
    c.esi = Pop(c);  // 004EBEBB pop esi
    W32(c.fs_base, c.ecx);  // 004EBEBC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004EBEC3 pop ebx
    c.esp = c.esp + 0x40u;  // 004EBEC4 add esp, 0x40
    return Ret(c);  // 004EBEC7 ret
}

// LevelScript_kasserine_pass_AnimHandles_kasspass_e9_drones (004ECDC0): (key in ecx, out* in eax, value in edx) the kasspass_e9_drones anim handle table
void LevelScript_kasserine_pass_AnimHandles_kasspass_e9_drones(X86Context& c) {
    if (c.ecx <= 0xA93D9EF3u) {  // 004ECDC6 jnbe 0x004ECEA6
        if (c.ecx != 0xA93D9EF3u) {  // 004ECDCC jz 0x004ECE8B
            if (c.ecx <= 0x37F34A02u) {  // 004ECDD8 jnbe 0x004ECE41
                if (c.ecx != 0x37F34A02u) {  // 004ECDDA jz 0x004ECE26
                    if (c.ecx != 0x38B194u) {  // 004ECDE2 jz 0x004ECE0B
                        if (c.ecx != 0x189124F2u) goto loc_004ECF19;  // 004ECDEA jnz 0x004ECF19
                        if (c.eax != 0) {  // 004ECDF2 jz 0x004ECE02
                            c.ecx = R32(0x8C86C0u);  // 004ECDF4 mov ecx, [0x008C86C0]
                            W32(c.eax, c.ecx);  // 004ECDFA mov [eax], ecx
                            c.eax = R32(0x8C86C0u);  // 004ECDFC mov eax, [0x008C86C0]
                            return Ret(c);  // 004ECE01 ret
                        }
                        W32(0x8C86C0u, c.edx);  // 004ECE02 mov [0x008C86C0], edx
                        c.eax = c.edx;  // 004ECE08 mov eax, edx
                        return Ret(c);  // 004ECE0A ret
                    }
                    if (c.eax != 0) {  // 004ECE0D jz 0x004ECE1D
                        c.edx = R32(0x8C86D8u);  // 004ECE0F mov edx, [0x008C86D8]
                        W32(c.eax, c.edx);  // 004ECE15 mov [eax], edx
                        c.eax = R32(0x8C86D8u);  // 004ECE17 mov eax, [0x008C86D8]
                        return Ret(c);  // 004ECE1C ret
                    }
                    W32(0x8C86D8u, c.edx);  // 004ECE1D mov [0x008C86D8], edx
                    c.eax = c.edx;  // 004ECE23 mov eax, edx
                    return Ret(c);  // 004ECE25 ret
                }
                if (c.eax != 0) {  // 004ECE28 jz 0x004ECE38
                    c.ecx = R32(0x8C86A8u);  // 004ECE2A mov ecx, [0x008C86A8]
                    W32(c.eax, c.ecx);  // 004ECE30 mov [eax], ecx
                    c.eax = R32(0x8C86A8u);  // 004ECE32 mov eax, [0x008C86A8]
                    return Ret(c);  // 004ECE37 ret
                }
                W32(0x8C86A8u, c.edx);  // 004ECE38 mov [0x008C86A8], edx
                c.eax = c.edx;  // 004ECE3E mov eax, edx
                return Ret(c);  // 004ECE40 ret
            }
            if (c.ecx != 0x3821817Du) {  // 004ECE47 jz 0x004ECE70
                if (c.ecx != 0x7DE0D586u) goto loc_004ECF19;  // 004ECE4F jnz 0x004ECF19
                if (c.eax != 0) {  // 004ECE57 jz 0x004ECE67
                    c.edx = R32(0x8C86CCu);  // 004ECE59 mov edx, [0x008C86CC]
                    W32(c.eax, c.edx);  // 004ECE5F mov [eax], edx
                    c.eax = R32(0x8C86CCu);  // 004ECE61 mov eax, [0x008C86CC]
                    return Ret(c);  // 004ECE66 ret
                }
                W32(0x8C86CCu, c.edx);  // 004ECE67 mov [0x008C86CC], edx
                c.eax = c.edx;  // 004ECE6D mov eax, edx
                return Ret(c);  // 004ECE6F ret
            }
            if (c.eax != 0) {  // 004ECE72 jz 0x004ECE82
                c.ecx = R32(0x8C86B4u);  // 004ECE74 mov ecx, [0x008C86B4]
                W32(c.eax, c.ecx);  // 004ECE7A mov [eax], ecx
                c.eax = R32(0x8C86B4u);  // 004ECE7C mov eax, [0x008C86B4]
                return Ret(c);  // 004ECE81 ret
            }
            W32(0x8C86B4u, c.edx);  // 004ECE82 mov [0x008C86B4], edx
            c.eax = c.edx;  // 004ECE88 mov eax, edx
            return Ret(c);  // 004ECE8A ret
        }
        if (c.eax != 0) {  // 004ECE8D jz 0x004ECE9D
            c.edx = R32(0x8C8684u);  // 004ECE8F mov edx, [0x008C8684]
            W32(c.eax, c.edx);  // 004ECE95 mov [eax], edx
            c.eax = R32(0x8C8684u);  // 004ECE97 mov eax, [0x008C8684]
            return Ret(c);  // 004ECE9C ret
        }
        W32(0x8C8684u, c.edx);  // 004ECE9D mov [0x008C8684], edx
        c.eax = c.edx;  // 004ECEA3 mov eax, edx
        return Ret(c);  // 004ECEA5 ret
    }
    if (c.ecx <= 0xF2951618u) {  // 004ECEAC jnbe 0x004ECF11
        if (c.ecx != 0xF2951618u) {  // 004ECEAE jz 0x004ECEF6
            if (c.ecx != 0xB258C6F9u) {  // 004ECEB6 jz 0x004ECEDB
                if (c.ecx != 0xB57F62F1u) goto loc_004ECF19;  // 004ECEBE jnz 0x004ECF19
                if (c.eax != 0) {  // 004ECEC2 jz 0x004ECED2
                    c.ecx = R32(0x8C869Cu);  // 004ECEC4 mov ecx, [0x008C869C]
                    W32(c.eax, c.ecx);  // 004ECECA mov [eax], ecx
                    c.eax = R32(0x8C869Cu);  // 004ECECC mov eax, [0x008C869C]
                    return Ret(c);  // 004ECED1 ret
                }
                W32(0x8C869Cu, c.edx);  // 004ECED2 mov [0x008C869C], edx
                c.eax = c.edx;  // 004ECED8 mov eax, edx
                return Ret(c);  // 004ECEDA ret
            }
            if (c.eax != 0) {  // 004ECEDD jz 0x004ECEED
                c.edx = R32(0x8C8690u);  // 004ECEDF mov edx, [0x008C8690]
                W32(c.eax, c.edx);  // 004ECEE5 mov [eax], edx
                c.eax = R32(0x8C8690u);  // 004ECEE7 mov eax, [0x008C8690]
                return Ret(c);  // 004ECEEC ret
            }
            W32(0x8C8690u, c.edx);  // 004ECEED mov [0x008C8690], edx
            c.eax = c.edx;  // 004ECEF3 mov eax, edx
            return Ret(c);  // 004ECEF5 ret
        }
        if (c.eax != 0) {  // 004ECEF8 jz 0x004ECF08
            c.ecx = R32(0x8C8678u);  // 004ECEFA mov ecx, [0x008C8678]
            W32(c.eax, c.ecx);  // 004ECF00 mov [eax], ecx
            c.eax = R32(0x8C8678u);  // 004ECF02 mov eax, [0x008C8678]
            return Ret(c);  // 004ECF07 ret
        }
        W32(0x8C8678u, c.edx);  // 004ECF08 mov [0x008C8678], edx
        c.eax = c.edx;  // 004ECF0E mov eax, edx
        return Ret(c);  // 004ECF10 ret
    }
    if (c.ecx == 0xF295161Bu) goto loc_004ECF1C;  // 004ECF17 jz 0x004ECF1C
loc_004ECF19:
    c.eax = 0u;  // 004ECF19 xor eax, eax
    return Ret(c);  // 004ECF1B ret
loc_004ECF1C:
    if (c.eax != 0) {  // 004ECF1E jz 0x004ECF2E
        c.edx = R32(0x8C866Cu);  // 004ECF20 mov edx, [0x008C866C]
        W32(c.eax, c.edx);  // 004ECF26 mov [eax], edx
        c.eax = R32(0x8C866Cu);  // 004ECF28 mov eax, [0x008C866C]
        return Ret(c);  // 004ECF2D ret
    }
    W32(0x8C866Cu, c.edx);  // 004ECF2E mov [0x008C866C], edx
    c.eax = c.edx;  // 004ECF34 mov eax, edx
    return Ret(c);  // 004ECF36 ret
}

// LevelScript_kasserine_pass_AnimHandle_GetSet (004ED360): (key, name, ...) the kasserine_pass anim handle lookup: the dispatcher first, then the anim table picked by key; calls Scr_Dispatch18B090, LevelScript_kasserine_pass_AnimHandles_kasspass_jeep_drones, LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, LevelScript_kasserine_pass_AnimHandles_kasspass_wounded, LevelScript_kasserine_pass_AnimHandles_kasspass_walk_drones, BroLvl_kasspass_StaticByKey, LevelScript_kasserine_pass_AnimHandles_kasspass_e9_drones, LevelScript_kasserine_pass_AnimHandles_convoy_stuart_drones, LevelScript_kasserine_pass_AnimHandles_convoy_jeep_drones, LevelScript_kasserine_pass_AnimHandles_kasspass_stuart_drones, LevelScript_kasserine_pass_AnimHandles_generic_human, LevelScript_kasserine_pass_AnimHandles_willyjeep, LevelScript_kasserine_pass_AnimHandles_kasspass_willyjeep_sniper, LevelScript_kasserine_pass_AnimHandles_kasspass_truck_loaders
void LevelScript_kasserine_pass_AnimHandle_GetSet(X86Context& c) {
    Push(c, c.ebx);  // 004ED360 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 004ED361 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 004ED365 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 004ED366 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 004ED36A push esi
    c.esi = R32(c.esp + 0x1Cu);  // 004ED36B mov esi, [esp+0x1C]
    Push(c, c.edi);  // 004ED36F push edi
    c.edi = R32(c.esp + 0x1Cu);  // 004ED370 mov edi, [esp+0x1C]
    Push(c, c.esi);  // 004ED374 push esi
    Push(c, c.edi);  // 004ED375 push edi
    Push(c, c.ebx);  // 004ED376 push ebx
    Push(c, c.ebp);  // 004ED377 push ebp
    CallAt(c, 0x00124AB0, 0x004ED37D);  // 004ED378 call 0x00124AB0
    c.esp = c.esp + 0x10u;  // 004ED37D add esp, 0x10
    if (c.eax != 0) {  // 004ED382 jz 0x004ED38E
        c.edi = Pop(c);  // 004ED384 pop edi
        c.esi = Pop(c);  // 004ED385 pop esi
        c.ebp = Pop(c);  // 004ED386 pop ebp
        c.eax = 0x1u;  // 004ED387 mov eax, 0x01
        c.ebx = Pop(c);  // 004ED38C pop ebx
        return Ret(c);  // 004ED38D ret
    }
    if (c.ebp <= 0x357B03ADu) {  // 004ED394 jnbe 0x004ED443
        if (c.ebp != 0x357B03ADu) {  // 004ED39A jz 0x004ED434
            if (c.ebp <= 0x1B56E309u) {  // 004ED3A6 jnbe 0x004ED402
                if (c.ebp != 0x1B56E309u) {  // 004ED3A8 jz 0x004ED3F3
                    if (c.ebp != 0x10EFCD80u) {  // 004ED3B0 jz 0x004ED3E4
                        if (c.ebp != 0x179713DEu) {  // 004ED3B8 jz 0x004ED3D5
                            if (c.ebp != 0x1B226AD1u) goto loc_004ED4B1;  // 004ED3C0 jnz 0x004ED4B1
                            c.eax = c.edi;  // 004ED3C6 mov eax, edi
                            c.edi = Pop(c);  // 004ED3C8 pop edi
                            c.edx = c.esi;  // 004ED3C9 mov edx, esi
                            c.esi = Pop(c);  // 004ED3CB pop esi
                            c.ebp = Pop(c);  // 004ED3CC pop ebp
                            c.ecx = c.ebx;  // 004ED3CD mov ecx, ebx
                            c.ebx = Pop(c);  // 004ED3CF pop ebx
                            return Jump(c, 0x004ED0A0);  // 004ED3D0 jmp 0x004ED0A0
                        }
                        c.eax = c.edi;  // 004ED3D5 mov eax, edi
                        c.edi = Pop(c);  // 004ED3D7 pop edi
                        c.edx = c.esi;  // 004ED3D8 mov edx, esi
                        c.esi = Pop(c);  // 004ED3DA pop esi
                        c.ebp = Pop(c);  // 004ED3DB pop ebp
                        c.ecx = c.ebx;  // 004ED3DC mov ecx, ebx
                        c.ebx = Pop(c);  // 004ED3DE pop ebx
                        return Jump(c, 0x004ED000);  // 004ED3DF jmp 0x004ED000
                    }
                    c.ecx = c.edi;  // 004ED3E4 mov ecx, edi
                    c.edi = Pop(c);  // 004ED3E6 pop edi
                    c.edx = c.esi;  // 004ED3E7 mov edx, esi
                    c.esi = Pop(c);  // 004ED3E9 pop esi
                    c.ebp = Pop(c);  // 004ED3EA pop ebp
                    c.eax = c.ebx;  // 004ED3EB mov eax, ebx
                    c.ebx = Pop(c);  // 004ED3ED pop ebx
                    return Jump(c, 0x004ED200);  // 004ED3EE jmp 0x004ED200
                }
                c.eax = c.edi;  // 004ED3F3 mov eax, edi
                c.edi = Pop(c);  // 004ED3F5 pop edi
                c.edx = c.esi;  // 004ED3F6 mov edx, esi
                c.esi = Pop(c);  // 004ED3F8 pop esi
                c.ebp = Pop(c);  // 004ED3F9 pop ebp
                c.ecx = c.ebx;  // 004ED3FA mov ecx, ebx
                c.ebx = Pop(c);  // 004ED3FC pop ebx
                return Jump(c, 0x004ECF40);  // 004ED3FD jmp 0x004ECF40
            }
            if (c.ebp != 0x2A53342Au) {  // 004ED408 jz 0x004ED425
                if (c.ebp != 0x34E112C6u) goto loc_004ED4B1;  // 004ED410 jnz 0x004ED4B1
                c.eax = c.edi;  // 004ED416 mov eax, edi
                c.edi = Pop(c);  // 004ED418 pop edi
                c.edx = c.esi;  // 004ED419 mov edx, esi
                c.esi = Pop(c);  // 004ED41B pop esi
                c.ebp = Pop(c);  // 004ED41C pop ebp
                c.ecx = c.ebx;  // 004ED41D mov ecx, ebx
                c.ebx = Pop(c);  // 004ED41F pop ebx
                return Jump(c, 0x004EBFC0);  // 004ED420 jmp 0x004EBFC0
            }
            c.eax = c.edi;  // 004ED425 mov eax, edi
            c.edi = Pop(c);  // 004ED427 pop edi
            c.edx = c.esi;  // 004ED428 mov edx, esi
            c.esi = Pop(c);  // 004ED42A pop esi
            c.ebp = Pop(c);  // 004ED42B pop ebp
            c.ecx = c.ebx;  // 004ED42C mov ecx, ebx
            c.ebx = Pop(c);  // 004ED42E pop ebx
            return Jump(c, 0x004ECDC0);  // 004ED42F jmp 0x004ECDC0
        }
        c.eax = c.edi;  // 004ED434 mov eax, edi
        c.edi = Pop(c);  // 004ED436 pop edi
        c.edx = c.esi;  // 004ED437 mov edx, esi
        c.esi = Pop(c);  // 004ED439 pop esi
        c.ebp = Pop(c);  // 004ED43A pop ebp
        c.ecx = c.ebx;  // 004ED43B mov ecx, ebx
        c.ebx = Pop(c);  // 004ED43D pop ebx
        return Jump(c, 0x004EC1A0);  // 004ED43E jmp 0x004EC1A0
    }
    if (c.ebp <= 0xDFA4EC83u) {  // 004ED449 jnbe 0x004ED4A1
        if (c.ebp != 0xDFA4EC83u) {  // 004ED44B jz 0x004ED492
            if (c.ebp != 0x3B8FE918u) {  // 004ED453 jz 0x004ED483
                if (c.ebp != 0x46AC3135u) {  // 004ED45B jz 0x004ED474
                    if (c.ebp != 0xBD3E9F1Du) goto loc_004ED4B1;  // 004ED463 jnz 0x004ED4B1
                    c.eax = c.edi;  // 004ED465 mov eax, edi
                    c.edi = Pop(c);  // 004ED467 pop edi
                    c.edx = c.esi;  // 004ED468 mov edx, esi
                    c.esi = Pop(c);  // 004ED46A pop esi
                    c.ebp = Pop(c);  // 004ED46B pop ebp
                    c.ecx = c.ebx;  // 004ED46C mov ecx, ebx
                    c.ebx = Pop(c);  // 004ED46E pop ebx
                    return Jump(c, 0x004ED030);  // 004ED46F jmp 0x004ED030
                }
                c.eax = c.edi;  // 004ED474 mov eax, edi
                c.edi = Pop(c);  // 004ED476 pop edi
                c.edx = c.esi;  // 004ED477 mov edx, esi
                c.esi = Pop(c);  // 004ED479 pop esi
                c.ebp = Pop(c);  // 004ED47A pop ebp
                c.ecx = c.ebx;  // 004ED47B mov ecx, ebx
                c.ebx = Pop(c);  // 004ED47D pop ebx
                return Jump(c, 0x004EC060);  // 004ED47E jmp 0x004EC060
            }
            c.ecx = c.edi;  // 004ED483 mov ecx, edi
            c.edi = Pop(c);  // 004ED485 pop edi
            c.edx = c.esi;  // 004ED486 mov edx, esi
            c.esi = Pop(c);  // 004ED488 pop esi
            c.ebp = Pop(c);  // 004ED489 pop ebp
            c.eax = c.ebx;  // 004ED48A mov eax, ebx
            c.ebx = Pop(c);  // 004ED48C pop ebx
            return Jump(c, 0x004EC2B0);  // 004ED48D jmp 0x004EC2B0
        }
        c.eax = c.edi;  // 004ED492 mov eax, edi
        c.edi = Pop(c);  // 004ED494 pop edi
        c.edx = c.esi;  // 004ED495 mov edx, esi
        c.esi = Pop(c);  // 004ED497 pop esi
        c.ebp = Pop(c);  // 004ED498 pop ebp
        c.ecx = c.ebx;  // 004ED499 mov ecx, ebx
        c.ebx = Pop(c);  // 004ED49B pop ebx
        return Jump(c, 0x004ED110);  // 004ED49C jmp 0x004ED110
    }
    if (c.ebp == 0xE299C781u) goto loc_004ED4C7;  // 004ED4A7 jz 0x004ED4C7
    if (c.ebp == 0xF7D909EAu) goto loc_004ED4B8;  // 004ED4AF jz 0x004ED4B8
loc_004ED4B1:
    c.edi = Pop(c);  // 004ED4B1 pop edi
    c.esi = Pop(c);  // 004ED4B2 pop esi
    c.ebp = Pop(c);  // 004ED4B3 pop ebp
    c.eax = 0u;  // 004ED4B4 xor eax, eax
    c.ebx = Pop(c);  // 004ED4B6 pop ebx
    return Ret(c);  // 004ED4B7 ret
loc_004ED4B8:
    c.eax = c.edi;  // 004ED4B8 mov eax, edi
    c.edi = Pop(c);  // 004ED4BA pop edi
    c.edx = c.esi;  // 004ED4BB mov edx, esi
    c.esi = Pop(c);  // 004ED4BD pop esi
    c.ebp = Pop(c);  // 004ED4BE pop ebp
    c.ecx = c.ebx;  // 004ED4BF mov ecx, ebx
    c.ebx = Pop(c);  // 004ED4C1 pop ebx
    return Jump(c, 0x004ED1D0);  // 004ED4C2 jmp 0x004ED1D0
loc_004ED4C7:
    c.eax = c.edi;  // 004ED4C7 mov eax, edi
    c.edi = Pop(c);  // 004ED4C9 pop edi
    c.edx = c.esi;  // 004ED4CA mov edx, esi
    c.esi = Pop(c);  // 004ED4CC pop esi
    c.ebp = Pop(c);  // 004ED4CD pop ebp
    c.ecx = c.ebx;  // 004ED4CE mov ecx, ebx
    c.ebx = Pop(c);  // 004ED4D0 pop ebx
    return Jump(c, 0x004EC150);  // 004ED4D1 jmp 0x004EC150
}

// LevelScript_kasserine_pass_AnimHandle_GetSet_Lookup (004ED500): a piece of LevelScript_kasserine_pass_AnimHandle_GetSet (+0x1A0); unless BroScr_AnimHandle_Lookup finds it, the anim table picked by key asked for the name; calls BroScr_AnimHandle_Lookup, LevelScript_kasserine_pass_AnimHandles_kasspass_jeep_drones, LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, LevelScript_kasserine_pass_AnimHandles_kasspass_wounded, LevelScript_kasserine_pass_AnimHandles_kasspass_walk_drones, BroLvl_kasspass_StaticByKey, LevelScript_kasserine_pass_AnimHandles_kasspass_e9_drones, LevelScript_kasserine_pass_AnimHandles_convoy_stuart_drones, LevelScript_kasserine_pass_AnimHandles_convoy_jeep_drones, LevelScript_kasserine_pass_AnimHandles_kasspass_stuart_drones, LevelScript_kasserine_pass_AnimHandles_generic_human, LevelScript_kasserine_pass_AnimHandles_willyjeep, LevelScript_kasserine_pass_AnimHandles_kasspass_willyjeep_sniper, LevelScript_kasserine_pass_AnimHandles_kasspass_truck_loaders
void LevelScript_kasserine_pass_AnimHandle_GetSet_Lookup(X86Context& c) {
    Push(c, c.ecx);  // 004ED500 push ecx
    Push(c, c.esi);  // 004ED501 push esi
    c.esi = R32(c.esp + 0xCu);  // 004ED502 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 004ED506 push edi
    c.edi = R32(c.esp + 0x14u);  // 004ED507 mov edi, [esp+0x14]
    Push(c, c.edi);  // 004ED50B push edi
    Push(c, c.esi);  // 004ED50C push esi
    CallAt(c, 0x00124BE0, 0x004ED512);  // 004ED50D call 0x00124BE0
    c.esp = c.esp + 0x8u;  // 004ED512 add esp, 0x08
    if (c.eax != 0) goto loc_004ED67A;  // 004ED517 jnz 0x004ED67A
    if (c.esi <= 0x357B03ADu) {  // 004ED523 jnbe 0x004ED5E0
        if (c.esi != 0x357B03ADu) {  // 004ED529 jz 0x004ED5CF
            if (c.esi <= 0x1B56E309u) {  // 004ED535 jnbe 0x004ED599
                if (c.esi != 0x1B56E309u) {  // 004ED537 jz 0x004ED588
                    if (c.esi != 0x10EFCD80u) {  // 004ED53F jz 0x004ED577
                        if (c.esi != 0x179713DEu) {  // 004ED547 jz 0x004ED566
                            if (c.esi != 0x1B226AD1u) goto loc_004ED656;  // 004ED54F jnz 0x004ED656
                            c.edx = 0u;  // 004ED555 xor edx, edx
                            c.eax = c.esp + 0x8u;  // 004ED557 lea eax, [esp+0x08]
                            c.ecx = c.edi;  // 004ED55B mov ecx, edi
                            CallAt(c, 0x004ED0A0, 0x004ED562);  // 004ED55D call 0x004ED0A0
                            c.edi = Pop(c);  // 004ED562 pop edi
                            c.esi = Pop(c);  // 004ED563 pop esi
                            c.ecx = Pop(c);  // 004ED564 pop ecx
                            return Ret(c);  // 004ED565 ret
                        }
                        c.edx = 0u;  // 004ED566 xor edx, edx
                        c.eax = c.esp + 0x8u;  // 004ED568 lea eax, [esp+0x08]
                        c.ecx = c.edi;  // 004ED56C mov ecx, edi
                        CallAt(c, 0x004ED000, 0x004ED573);  // 004ED56E call 0x004ED000
                        c.edi = Pop(c);  // 004ED573 pop edi
                        c.esi = Pop(c);  // 004ED574 pop esi
                        c.ecx = Pop(c);  // 004ED575 pop ecx
                        return Ret(c);  // 004ED576 ret
                    }
                    c.edx = 0u;  // 004ED577 xor edx, edx
                    c.ecx = c.esp + 0x8u;  // 004ED579 lea ecx, [esp+0x08]
                    c.eax = c.edi;  // 004ED57D mov eax, edi
                    CallAt(c, 0x004ED200, 0x004ED584);  // 004ED57F call 0x004ED200
                    c.edi = Pop(c);  // 004ED584 pop edi
                    c.esi = Pop(c);  // 004ED585 pop esi
                    c.ecx = Pop(c);  // 004ED586 pop ecx
                    return Ret(c);  // 004ED587 ret
                }
                c.edx = 0u;  // 004ED588 xor edx, edx
                c.eax = c.esp + 0x8u;  // 004ED58A lea eax, [esp+0x08]
                c.ecx = c.edi;  // 004ED58E mov ecx, edi
                CallAt(c, 0x004ECF40, 0x004ED595);  // 004ED590 call 0x004ECF40
                c.edi = Pop(c);  // 004ED595 pop edi
                c.esi = Pop(c);  // 004ED596 pop esi
                c.ecx = Pop(c);  // 004ED597 pop ecx
                return Ret(c);  // 004ED598 ret
            }
            if (c.esi != 0x2A53342Au) {  // 004ED59F jz 0x004ED5BE
                if (c.esi != 0x34E112C6u) goto loc_004ED656;  // 004ED5A7 jnz 0x004ED656
                c.edx = 0u;  // 004ED5AD xor edx, edx
                c.eax = c.esp + 0x8u;  // 004ED5AF lea eax, [esp+0x08]
                c.ecx = c.edi;  // 004ED5B3 mov ecx, edi
                CallAt(c, 0x004EBFC0, 0x004ED5BA);  // 004ED5B5 call 0x004EBFC0
                c.edi = Pop(c);  // 004ED5BA pop edi
                c.esi = Pop(c);  // 004ED5BB pop esi
                c.ecx = Pop(c);  // 004ED5BC pop ecx
                return Ret(c);  // 004ED5BD ret
            }
            c.edx = 0u;  // 004ED5BE xor edx, edx
            c.eax = c.esp + 0x8u;  // 004ED5C0 lea eax, [esp+0x08]
            c.ecx = c.edi;  // 004ED5C4 mov ecx, edi
            CallAt(c, 0x004ECDC0, 0x004ED5CB);  // 004ED5C6 call 0x004ECDC0
            c.edi = Pop(c);  // 004ED5CB pop edi
            c.esi = Pop(c);  // 004ED5CC pop esi
            c.ecx = Pop(c);  // 004ED5CD pop ecx
            return Ret(c);  // 004ED5CE ret
        }
        c.edx = 0u;  // 004ED5CF xor edx, edx
        c.eax = c.esp + 0x8u;  // 004ED5D1 lea eax, [esp+0x08]
        c.ecx = c.edi;  // 004ED5D5 mov ecx, edi
        CallAt(c, 0x004EC1A0, 0x004ED5DC);  // 004ED5D7 call 0x004EC1A0
        c.edi = Pop(c);  // 004ED5DC pop edi
        c.esi = Pop(c);  // 004ED5DD pop esi
        c.ecx = Pop(c);  // 004ED5DE pop ecx
        return Ret(c);  // 004ED5DF ret
    }
    if (c.esi <= 0xDFA4EC83u) {  // 004ED5E6 jnbe 0x004ED646
        if (c.esi != 0xDFA4EC83u) {  // 004ED5E8 jz 0x004ED635
            if (c.esi != 0x3B8FE918u) {  // 004ED5F0 jz 0x004ED624
                if (c.esi != 0x46AC3135u) {  // 004ED5F8 jz 0x004ED613
                    if (c.esi != 0xBD3E9F1Du) goto loc_004ED656;  // 004ED600 jnz 0x004ED656
                    c.edx = 0u;  // 004ED602 xor edx, edx
                    c.eax = c.esp + 0x8u;  // 004ED604 lea eax, [esp+0x08]
                    c.ecx = c.edi;  // 004ED608 mov ecx, edi
                    CallAt(c, 0x004ED030, 0x004ED60F);  // 004ED60A call 0x004ED030
                    c.edi = Pop(c);  // 004ED60F pop edi
                    c.esi = Pop(c);  // 004ED610 pop esi
                    c.ecx = Pop(c);  // 004ED611 pop ecx
                    return Ret(c);  // 004ED612 ret
                }
                c.edx = 0u;  // 004ED613 xor edx, edx
                c.eax = c.esp + 0x8u;  // 004ED615 lea eax, [esp+0x08]
                c.ecx = c.edi;  // 004ED619 mov ecx, edi
                CallAt(c, 0x004EC060, 0x004ED620);  // 004ED61B call 0x004EC060
                c.edi = Pop(c);  // 004ED620 pop edi
                c.esi = Pop(c);  // 004ED621 pop esi
                c.ecx = Pop(c);  // 004ED622 pop ecx
                return Ret(c);  // 004ED623 ret
            }
            c.edx = 0u;  // 004ED624 xor edx, edx
            c.ecx = c.esp + 0x8u;  // 004ED626 lea ecx, [esp+0x08]
            c.eax = c.edi;  // 004ED62A mov eax, edi
            CallAt(c, 0x004EC2B0, 0x004ED631);  // 004ED62C call 0x004EC2B0
            c.edi = Pop(c);  // 004ED631 pop edi
            c.esi = Pop(c);  // 004ED632 pop esi
            c.ecx = Pop(c);  // 004ED633 pop ecx
            return Ret(c);  // 004ED634 ret
        }
        c.edx = 0u;  // 004ED635 xor edx, edx
        c.eax = c.esp + 0x8u;  // 004ED637 lea eax, [esp+0x08]
        c.ecx = c.edi;  // 004ED63B mov ecx, edi
        CallAt(c, 0x004ED110, 0x004ED642);  // 004ED63D call 0x004ED110
        c.edi = Pop(c);  // 004ED642 pop edi
        c.esi = Pop(c);  // 004ED643 pop esi
        c.ecx = Pop(c);  // 004ED644 pop ecx
        return Ret(c);  // 004ED645 ret
    }
    if (c.esi == 0xE299C781u) goto loc_004ED66D;  // 004ED64C jz 0x004ED66D
    if (c.esi == 0xF7D909EAu) goto loc_004ED65C;  // 004ED654 jz 0x004ED65C
loc_004ED656:
    c.edi = Pop(c);  // 004ED656 pop edi
    c.eax = 0u;  // 004ED657 xor eax, eax
    c.esi = Pop(c);  // 004ED659 pop esi
    c.ecx = Pop(c);  // 004ED65A pop ecx
    return Ret(c);  // 004ED65B ret
loc_004ED65C:
    c.edx = 0u;  // 004ED65C xor edx, edx
    c.eax = c.esp + 0x8u;  // 004ED65E lea eax, [esp+0x08]
    c.ecx = c.edi;  // 004ED662 mov ecx, edi
    CallAt(c, 0x004ED1D0, 0x004ED669);  // 004ED664 call 0x004ED1D0
    c.edi = Pop(c);  // 004ED669 pop edi
    c.esi = Pop(c);  // 004ED66A pop esi
    c.ecx = Pop(c);  // 004ED66B pop ecx
    return Ret(c);  // 004ED66C ret
loc_004ED66D:
    c.edx = 0u;  // 004ED66D xor edx, edx
    c.eax = c.esp + 0x8u;  // 004ED66F lea eax, [esp+0x08]
    c.ecx = c.edi;  // 004ED673 mov ecx, edi
    CallAt(c, 0x004EC150, 0x004ED67A);  // 004ED675 call 0x004EC150
loc_004ED67A:
    c.edi = Pop(c);  // 004ED67A pop edi
    c.esi = Pop(c);  // 004ED67B pop esi
    c.ecx = Pop(c);  // 004ED67C pop ecx
    return Ret(c);  // 004ED67D ret
}

// BroLvl_kasserine_pass_Event3TigerDeath (004EECA0): the texts tiger, e3_tiger, v_tiger_desert, v_tiger_desert_d1, smk_thick_plume_medium_black_a; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x922328, 0x9222FC, 0x9228B0, 0x922548, 0x9221DC; an SEH frame
void BroLvl_kasserine_pass_Event3TigerDeath(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EECA0 push 0xFFFFFFFF
    Push(c, 0x3460D8u);  // 004EECA2 push 0x3460D8
    c.eax = R32(c.fs_base);  // 004EECA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EECAD push eax
    W32(c.fs_base, c.esp);  // 004EECAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 004EECB5 sub esp, 0x34
    LoadSS(c, 0, R32(0x922EB8u));  // 004EECB8 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 004EECC0 push esi
    c.eax = c.esp + 0x2Cu;  // 004EECC1 lea eax, [esp+0x2C]
    Push(c, 0xD2BD8EE8u);  // 004EECC5 push 0xD2BD8EE8
    Push(c, c.eax);  // 004EECCA push eax
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004EECCB movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004EECD1 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004EECD7 movss [esp+0x30], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004EECDD movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004EECE3 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004EECE9 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922328u), 0x004EECF5);  // 004EECEF call [0x00922328]
    c.ecx = R32(c.eax);  // 004EECF5 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 004EECF7 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 004EECFB mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 004EECFE mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 004EED02 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 004EED05 lea ecx, [esp+0x34]
    Push(c, 0xCF7AA375u);  // 004EED09 push 0xCF7AA375
    Push(c, c.ecx);  // 004EED0E push ecx
    W32(c.esp + 0x38u, c.eax);  // 004EED0F mov [esp+0x38], eax
    CallAt(c, R32(0x922328u), 0x004EED19);  // 004EED13 call [0x00922328]
    c.edx = R32(c.eax);  // 004EED19 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 004EED1B mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 004EED1F mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 004EED22 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 004EED26 mov edx, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 004EED29 add esp, 0x10
    Push(c, 0x7FFE20u);  // 004EED2C push 0x7FFE20
    c.ecx = c.esp + 0x10u;  // 004EED31 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edx);  // 004EED35 mov [esp+0x20], edx
    CallAt(c, 0x0011EB50, 0x004EED3E);  // 004EED39 call 0x0011EB50
    Push(c, 0x7FFE14u);  // 004EED3E push 0x7FFE14
    c.ecx = c.esp + 0xCu;  // 004EED43 lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, 0x0u);  // 004EED47 mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011EB50, 0x004EED54);  // 004EED4F call 0x0011EB50
    Push(c, 0x7FFE04u);  // 004EED54 push 0x7FFE04
    c.ecx = c.esp + 0x8u;  // 004EED59 lea ecx, [esp+0x08]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 004EED5D mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EB50, 0x004EED67);  // 004EED62 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004EED67 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x844u);  // 004EED6C mov eax, [eax+0x844]
    Push(c, c.eax);  // 004EED72 push eax
    c.ecx = c.esp + 0x18u;  // 004EED73 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004EED77 push ecx
    c.edx = c.esp + 0x28u;  // 004EED78 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004EED7C push edx
    c.eax = c.esp + 0x18u;  // 004EED7D lea eax, [esp+0x18]
    Push(c, c.eax);  // 004EED81 push eax
    c.ecx = c.esp + 0x18u;  // 004EED82 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004EED86 push ecx
    c.edx = c.esp + 0x18u;  // 004EED87 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004EED8B push edx
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 004EED8C mov byte ptr [esp+0x58], 0x02
    CallAt(c, R32(0x9222FCu), 0x004EED97);  // 004EED91 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 004EED97 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 004EED9A lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004EED9E mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 004EEDA0 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x004EEDAA);  // 004EEDA5 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 004EEDAA lea ecx, [esp+0x08]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 004EEDAE mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x004EEDB8);  // 004EEDB3 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004EEDB8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 004EEDBC mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EEDC9);  // 004EEDC4 call 0x0011D640
    Push(c, c.esi);  // 004EEDC9 push esi
    CallAt(c, R32(0x9228B0u), 0x004EEDD0);  // 004EEDCA call [0x009228B0]
    c.esp = c.esp + 0x4u;  // 004EEDD0 add esp, 0x04
    Push(c, 0x7FFDF0u);  // 004EEDD3 push 0x7FFDF0
    c.ecx = c.esp + 0x10u;  // 004EEDD8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004EEDE1);  // 004EEDDC call 0x0011EB50
    Push(c, 0x0u);  // 004EEDE1 push 0x00
    c.eax = c.esp + 0x10u;  // 004EEDE3 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004EEDE7 push eax
    W32(c.esp + 0x48u, 0x3u);  // 004EEDE8 mov dword ptr [esp+0x48], 0x03
    Push(c, c.esi);  // 004EEDF0 push esi
    CallAt(c, R32(0x922548u), 0x004EEDF7);  // 004EEDF1 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004EEDF7 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004EEDFA lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 004EEDFE mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EEE0B);  // 004EEE06 call 0x0011D640
    Push(c, 0x7FFDD0u);  // 004EEE0B push 0x7FFDD0
    c.ecx = c.esp + 0x14u;  // 004EEE10 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004EEE19);  // 004EEE14 call 0x0011EB50
    Push(c, 0x0u);  // 004EEE19 push 0x00
    Push(c, 0x0u);  // 004EEE1B push 0x00
    Push(c, 0x2C5B1495u);  // 004EEE1D push 0x2C5B1495
    c.ecx = c.esp + 0x1Cu;  // 004EEE22 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004EEE26 push ecx
    Push(c, c.esi);  // 004EEE27 push esi
    W32(c.esp + 0x54u, 0x4u);  // 004EEE28 mov dword ptr [esp+0x54], 0x04
    CallAt(c, R32(0x9221DCu), 0x004EEE36);  // 004EEE30 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004EEE36 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004EEE39 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 004EEE3D mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EEE4A);  // 004EEE45 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 004EEE4A mov ecx, [esp+0x38]
    c.esi = Pop(c);  // 004EEE4E pop esi
    W32(c.fs_base, c.ecx);  // 004EEE4F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x40u;  // 004EEE56 add esp, 0x40
    return Ret(c);  // 004EEE59 ret
}

// BroLvl_kasserine_pass_PanzerIVTurretFlash (004EF890): the texts tag_flash, script_origin, panzerIV_turret; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x92261C, 0x922620, 0x9222F0, 0x922B24, 0x922BA4, 0x9221DC; an SEH frame
void BroLvl_kasserine_pass_PanzerIVTurretFlash(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EF890 push 0xFFFFFFFF
    Push(c, 0x346194u);  // 004EF892 push 0x346194
    c.eax = R32(c.fs_base);  // 004EF897 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EF89D push eax
    W32(c.fs_base, c.esp);  // 004EF89E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004EF8A5 sub esp, 0x20
    Push(c, c.esi);  // 004EF8A8 push esi
    Push(c, c.edi);  // 004EF8A9 push edi
    Push(c, 0x8389C0u);  // 004EF8AA push 0x8389C0
    c.ecx = c.esp + 0xCu;  // 004EF8AF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EF8B8);  // 004EF8B3 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004EF8B8 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x38u);  // 004EF8C0 mov esi, [esp+0x38]
    c.eax = c.esp + 0x8u;  // 004EF8C4 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004EF8C8 push eax
    c.ecx = c.esp + 0x14u;  // 004EF8C9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004EF8CD push ecx
    Push(c, c.esi);  // 004EF8CE push esi
    W32(c.esp + 0x3Cu, 0x0u);  // 004EF8CF mov dword ptr [esp+0x3C], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004EF8D7 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004EF8DD movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004EF8E3 movss [esp+0x24], xmm0
    CallAt(c, R32(0x92261Cu), 0x004EF8EF);  // 004EF8E9 call [0x0092261C]
    c.ecx = R32(c.esp + 0x24u);  // 004EF8EF mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x1Cu);  // 004EF8F3 mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 004EF8F7 mov eax, [esp+0x20]
    W32(c.esp + 0x30u, c.ecx);  // 004EF8FB mov [esp+0x30], ecx
    c.edi = c.edi | 0xFFFFFFFFu;  // 004EF8FF or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 004EF902 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004EF905 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edx);  // 004EF909 mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.eax);  // 004EF90D mov [esp+0x20], eax
    W32(c.esp + 0x30u, c.edi);  // 004EF911 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004EF91A);  // 004EF915 call 0x0011D640
    Push(c, 0x8389C0u);  // 004EF91A push 0x8389C0
    c.ecx = c.esp + 0xCu;  // 004EF91F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EF928);  // 004EF923 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004EF928 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x8u;  // 004EF930 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004EF934 push edx
    c.eax = c.esp + 0x14u;  // 004EF935 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004EF939 push eax
    Push(c, c.esi);  // 004EF93A push esi
    W32(c.esp + 0x3Cu, 0x1u);  // 004EF93B mov dword ptr [esp+0x3C], 0x01
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004EF943 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004EF949 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004EF94F movss [esp+0x24], xmm0
    CallAt(c, R32(0x922620u), 0x004EF95B);  // 004EF955 call [0x00922620]
    c.esp = c.esp + 0xCu;  // 004EF95B add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004EF95E lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, c.edi);  // 004EF962 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004EF96B);  // 004EF966 call 0x0011D640
    Push(c, 0x83AB88u);  // 004EF96B push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 004EF970 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EF979);  // 004EF974 call 0x0011EB50
    Push(c, 0x0u);  // 004EF979 push 0x00
    c.ecx = c.esp + 0x20u;  // 004EF97B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004EF97F push ecx
    c.edx = c.esp + 0x10u;  // 004EF980 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004EF984 push edx
    W32(c.esp + 0x3Cu, 0x2u);  // 004EF985 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9222F0u), 0x004EF993);  // 004EF98D call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 004EF993 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004EF996 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004EF99A mov esi, eax
    W32(c.esp + 0x30u, c.edi);  // 004EF99C mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004EF9A5);  // 004EF9A0 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 004EF9A5 mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 004EF9A9 mov edx, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 004EF9AD sub esp, 0x0C
    c.eax = c.esp;  // 004EF9B0 mov eax, esp
    W32(c.eax, c.ecx);  // 004EF9B2 mov [eax], ecx
    c.ecx = R32(c.esp + 0x30u);  // 004EF9B4 mov ecx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 004EF9B8 mov [eax+0x04], edx
    Push(c, c.esi);  // 004EF9BB push esi
    W32(c.eax + 0x8u, c.ecx);  // 004EF9BC mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x004EF9C5);  // 004EF9BF call [0x00922B24]
    c.eax = R32(c.esp + 0x20u);  // 004EF9C5 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 004EF9C9 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 004EF9CD add esp, 0x04
    c.edx = c.esp;  // 004EF9D0 mov edx, esp
    W32(c.edx, c.eax);  // 004EF9D2 mov [edx], eax
    c.eax = R32(c.esp + 0x24u);  // 004EF9D4 mov eax, [esp+0x24]
    W32(c.edx + 0x4u, c.ecx);  // 004EF9D8 mov [edx+0x04], ecx
    Push(c, c.esi);  // 004EF9DB push esi
    W32(c.edx + 0x8u, c.eax);  // 004EF9DC mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x004EF9E5);  // 004EF9DF call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 004EF9E5 add esp, 0x10
    Push(c, 0x7FFA00u);  // 004EF9E8 push 0x7FFA00
    c.ecx = c.esp + 0x10u;  // 004EF9ED lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004EF9F6);  // 004EF9F1 call 0x0011EB50
    Push(c, 0x0u);  // 004EF9F6 push 0x00
    Push(c, 0x0u);  // 004EF9F8 push 0x00
    Push(c, 0x0u);  // 004EF9FA push 0x00
    c.ecx = c.esp + 0x18u;  // 004EF9FC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004EFA00 push ecx
    Push(c, c.esi);  // 004EFA01 push esi
    W32(c.esp + 0x44u, 0x3u);  // 004EFA02 mov dword ptr [esp+0x44], 0x03
    CallAt(c, R32(0x9221DCu), 0x004EFA10);  // 004EFA0A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004EFA10 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004EFA13 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.edi);  // 004EFA17 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004EFA20);  // 004EFA1B call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 004EFA20 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 004EFA24 pop edi
    W32(c.fs_base, c.ecx);  // 004EFA25 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EFA2C pop esi
    c.esp = c.esp + 0x2Cu;  // 004EFA2D add esp, 0x2C
    return Ret(c);  // 004EFA30 ret
}

// BroLvl_kasspass_TurnToPosition (004F1340): angles and positions read (0x922244, 0x922BA0, 0x922B20) and the entity turned and moved (0x922290, 0x922794, 0x9227B8); the script interface's 0x922244, 0x922BA0, 0x922290, 0x922B20, 0x922794, 0x9227B8
void BroLvl_kasspass_TurnToPosition(X86Context& c) {
    c.esp = c.esp - 0x3Cu;  // 004F1340 sub esp, 0x3C
    c.eax = R32(c.esp + 0x48u);  // 004F1343 mov eax, [esp+0x48]
    W32(c.esp + 0x48u, c.eax);  // 004F1347 mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 004F134B movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED04u));  // 004F1351 mulss xmm0, [0x0083ED04]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004F1359 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 004F135F movss xmm0, dword ptr [0x0083EBF8]
    c.edx = R32(c.esp + 0x48u);  // 004F1367 mov edx, [esp+0x48]
    W32(c.esp, c.xmm[0].u[0]);  // 004F136B movss [esp], xmm0
    c.ecx = R32(c.esp);  // 004F1370 mov ecx, [esp]
    LoadSS(c, 0, R32(0x83EE48u));  // 004F1373 movss xmm0, dword ptr [0x0083EE48]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 004F137B movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 004F1381 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004F1385 push esi
    W32(c.esp + 0x4u, c.ecx);  // 004F1386 mov [esp+0x04], ecx
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 004F138A movss xmm0, dword ptr [esp+0x04]
    W32(c.esp + 0xCu, c.edx);  // 004F1390 mov [esp+0x0C], edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 004F1394 mulss xmm0, [esp+0x0C]
    Push(c, c.ecx);  // 004F139A push ecx
    W32(c.esp + 0xCu, c.eax);  // 004F139B mov [esp+0x0C], eax
    W32(c.esp, c.xmm[0].u[0]);  // 004F139F movss [esp], xmm0
    CallAt(c, R32(0x922244u), 0x004F13AA);  // 004F13A4 call [0x00922244]
    c.esi = R32(c.esp + 0x48u);  // 004F13AA mov esi, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 004F13AE movss xmm0, dword ptr [0x00922EB8]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F13B6 fmul [esp+0x0C]
    c.ecx = c.esp + 0x2Cu;  // 004F13BA lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 004F13BE push esi
    FstpF(c, c.esp + 0x14u);  // 004F13BF fstp [esp+0x14]
    Push(c, c.ecx);  // 004F13C3 push ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004F13C4 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004F13CA movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004F13D0 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922BA0u), 0x004F13DC);  // 004F13D6 call [0x00922BA0]
    c.edx = R32(c.eax);  // 004F13DC mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 004F13DE movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x40u, c.edx);  // 004F13E6 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F13EA mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 004F13ED mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F13F1 mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 004F13F4 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004F13F8 push eax
    c.ecx = c.esp + 0x2Cu;  // 004F13F9 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004F13FD push ecx
    W32(c.esp + 0x50u, c.edx);  // 004F13FE mov [esp+0x50], edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F1402 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004F1408 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004F140E movss [esp+0x38], xmm0
    CallAt(c, R32(0x922290u), 0x004F141A);  // 004F1414 call [0x00922290]
    c.eax = R32(c.esp + 0x34u);  // 004F141A mov eax, [esp+0x34]
    c.edx = R32(c.esp + 0x30u);  // 004F141E mov edx, [esp+0x30]
    c.ecx = R32(c.esp + 0x38u);  // 004F1422 mov ecx, [esp+0x38]
    W32(c.esp + 0x4Cu, c.eax);  // 004F1426 mov [esp+0x4C], eax
    c.eax = R32(c.esp + 0x20u);  // 004F142A mov eax, [esp+0x20]
    W32(c.esp + 0x48u, c.edx);  // 004F142E mov [esp+0x48], edx
    W32(c.esp + 0x20u, c.eax);  // 004F1432 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 004F1436 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x48u));  // 004F143C mulss xmm0, [esp+0x48]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F1442 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 004F1448 movss xmm0, dword ptr [esp+0x4C]
    c.edx = R32(c.esp + 0x30u);  // 004F144E mov edx, [esp+0x30]
    W32(c.esp + 0x1Cu, c.eax);  // 004F1452 mov [esp+0x1C], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 004F1456 mulss xmm0, [esp+0x1C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004F145C movss [esp+0x34], xmm0
    c.xmm[0] = X86Xmm{};  // 004F1462 xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x34u);  // 004F1465 mov eax, [esp+0x34]
    W32(c.esp + 0x3Cu, c.edx);  // 004F1469 mov [esp+0x3C], edx
    W32(c.esp + 0x50u, c.ecx);  // 004F146D mov [esp+0x50], ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004F1471 movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 004F1477 mov ecx, [esp+0x38]
    c.edx = c.esp + 0x48u;  // 004F147B lea edx, [esp+0x48]
    Push(c, c.esi);  // 004F147F push esi
    Push(c, c.edx);  // 004F1480 push edx
    W32(c.esp + 0x48u, c.eax);  // 004F1481 mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.ecx);  // 004F1485 mov [esp+0x4C], ecx
    CallAt(c, R32(0x922B20u), 0x004F148F);  // 004F1489 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004F148F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004F1491 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F1494 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 004F1497 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 004F149B mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 004F149F movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 004F14A5 addss xmm0, [esp+0x44]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004F14AB movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 004F14B1 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x48u));  // 004F14B7 addss xmm0, [esp+0x48]
    c.ecx = R32(c.esp + 0x50u);  // 004F14BD mov ecx, [esp+0x50]
    Push(c, 0x0u);  // 004F14C1 push 0x00
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004F14C3 movss [esp+0x58], xmm0
    c.edx = R32(c.esp + 0x58u);  // 004F14C9 mov edx, [esp+0x58]
    Push(c, 0x0u);  // 004F14CD push 0x00
    W32(c.esp + 0x48u, c.eax);  // 004F14CF mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 004F14D3 movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x54u));  // 004F14D9 addss xmm0, [esp+0x54]
    W32(c.esp + 0x34u, c.ecx);  // 004F14DF mov [esp+0x34], ecx
    Push(c, 0x3DCCCCCDu);  // 004F14E3 push 0x3DCCCCCD
    c.ecx = c.esp + 0x38u;  // 004F14E8 lea ecx, [esp+0x38]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004F14EC movss [esp+0x64], xmm0
    c.eax = R32(c.esp + 0x64u);  // 004F14F2 mov eax, [esp+0x64]
    Push(c, c.ecx);  // 004F14F6 push ecx
    Push(c, c.esi);  // 004F14F7 push esi
    W32(c.esp + 0x44u, c.edx);  // 004F14F8 mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 004F14FC mov [esp+0x48], eax
    CallAt(c, R32(0x922794u), 0x004F1506);  // 004F1500 call [0x00922794]
    LoadSS(c, 0, R32(0x83ECE8u));  // 004F1506 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, 0x0u);  // 004F150E push 0x00
    Push(c, 0x0u);  // 004F1510 push 0x00
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004F1512 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 004F1518 movss xmm0, dword ptr [esp+0x84]
    Push(c, 0x3DCCCCCDu);  // 004F1521 push 0x3DCCCCCD
    c.edx = c.esp + 0x70u;  // 004F1526 lea edx, [esp+0x70]
    Push(c, c.edx);  // 004F152A push edx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 004F152B movss [esp+0x78], xmm0
    c.xmm[0] = X86Xmm{};  // 004F1531 xorps xmm0, xmm0
    Push(c, c.esi);  // 004F1534 push esi
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 004F1535 movss [esp+0x80], xmm0
    CallAt(c, R32(0x9227B8u), 0x004F1544);  // 004F153E call [0x009227B8]
    c.esi = R32(c.esp + 0x8Cu);  // 004F1544 mov esi, [esp+0x8C]
    c.esp = c.esp + 0x44u;  // 004F154B add esp, 0x44
    Push(c, 0x0u);  // 004F154E push 0x00
    Push(c, 0x0u);  // 004F1550 push 0x00
    Push(c, 0x3DCCCCCDu);  // 004F1552 push 0x3DCCCCCD
    c.eax = c.esp + 0x1Cu;  // 004F1557 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004F155B push eax
    Push(c, c.esi);  // 004F155C push esi
    CallAt(c, R32(0x922794u), 0x004F1563);  // 004F155D call [0x00922794]
    LoadSS(c, 0, R32(0x83ECE8u));  // 004F1563 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, 0x0u);  // 004F156B push 0x00
    Push(c, 0x0u);  // 004F156D push 0x00
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004F156F movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 004F1575 movss xmm0, dword ptr [esp+0x68]
    Push(c, 0x3DCCCCCDu);  // 004F157B push 0x3DCCCCCD
    c.ecx = c.esp + 0x54u;  // 004F1580 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 004F1584 push ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004F1585 movss [esp+0x5C], xmm0
    c.xmm[0] = X86Xmm{};  // 004F158B xorps xmm0, xmm0
    Push(c, c.esi);  // 004F158E push esi
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004F158F movss [esp+0x64], xmm0
    CallAt(c, R32(0x9227B8u), 0x004F159B);  // 004F1595 call [0x009227B8]
    c.esp = c.esp + 0x28u;  // 004F159B add esp, 0x28
    c.esi = Pop(c);  // 004F159E pop esi
    c.esp = c.esp + 0x3Cu;  // 004F159F add esp, 0x3C
    return Ret(c);  // 004F15A2 ret
}

// BroLvl_kasserine_pass_SpawnDestroyMeVehicles (004F3EB0): the texts destroyme_halftrack_spawner, destroyme_halftrack, destroyme_stuart_spawner, destroyme_stuart, useme_halftrack_spawner, player_tank, 75MM_Fire; calls ScriptString_FromText, ScriptString_Release, BroScr_SpawnVehicleFromEnt, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_SetText; the script interface's 0x9221C4, 0x922B94; an SEH frame
void BroLvl_kasserine_pass_SpawnDestroyMeVehicles(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F3EB0 push 0xFFFFFFFF
    Push(c, 0x346500u);  // 004F3EB2 push 0x346500
    c.eax = R32(c.fs_base);  // 004F3EB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F3EBD push eax
    W32(c.fs_base, c.esp);  // 004F3EBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004F3EC5 sub esp, 0x08
    Push(c, c.esi);  // 004F3EC8 push esi
    Push(c, 0x800164u);  // 004F3EC9 push 0x800164
    c.ecx = c.esp + 0x8u;  // 004F3ECE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F3ED7);  // 004F3ED2 call 0x0011EB50
    Push(c, 0x0u);  // 004F3ED7 push 0x00
    Push(c, 0x0u);  // 004F3ED9 push 0x00
    Push(c, 0x0u);  // 004F3EDB push 0x00
    c.eax = c.esp + 0x10u;  // 004F3EDD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004F3EE1 push 0xD786B4C
    Push(c, c.eax);  // 004F3EE6 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004F3EE7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F3EF5);  // 004F3EEF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F3EF5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004F3EF8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004F3EFC mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F3EFE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F3F0B);  // 004F3F06 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F3F0B mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x844u);  // 004F3F11 mov edx, [ecx+0x844]
    Push(c, c.edx);  // 004F3F17 push edx
    Push(c, c.ecx);  // 004F3F18 push ecx
    c.ecx = c.esp;  // 004F3F19 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004F3F1B mov [esp+0x0C], esp
    Push(c, 0x800150u);  // 004F3F1F push 0x800150
    CallAt(c, 0x0011EB50, 0x004F3F29);  // 004F3F24 call 0x0011EB50
    Push(c, c.ecx);  // 004F3F29 push ecx
    c.eax = c.esp;  // 004F3F2A mov eax, esp
    W32(c.eax, c.esi);  // 004F3F2C mov [eax], esi
    c.eax = c.esp + 0x14u;  // 004F3F2E lea eax, [esp+0x14]
    W32(c.esp + 0x10u, c.esp);  // 004F3F32 mov [esp+0x10], esp
    Push(c, c.eax);  // 004F3F36 push eax
    CallAt(c, 0x00133EB0, 0x004F3F3C);  // 004F3F37 call 0x00133EB0
    c.esp = c.esp + 0x10u;  // 004F3F3C add esp, 0x10
    Push(c, 0x800134u);  // 004F3F3F push 0x800134
    c.ecx = c.esp + 0x8u;  // 004F3F44 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F3F4D);  // 004F3F48 call 0x0011EB50
    Push(c, 0x0u);  // 004F3F4D push 0x00
    Push(c, 0x0u);  // 004F3F4F push 0x00
    Push(c, 0x0u);  // 004F3F51 push 0x00
    c.ecx = c.esp + 0x10u;  // 004F3F53 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004F3F57 push 0xD786B4C
    Push(c, c.ecx);  // 004F3F5C push ecx
    W32(c.esp + 0x28u, 0x1u);  // 004F3F5D mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x004F3F6B);  // 004F3F65 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F3F6B add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004F3F6E lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004F3F72 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F3F74 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F3F81);  // 004F3F7C call 0x0011D640
    c.edx = R32(0x921DBCu);  // 004F3F81 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x844u);  // 004F3F87 mov eax, [edx+0x844]
    Push(c, c.eax);  // 004F3F8D push eax
    Push(c, c.ecx);  // 004F3F8E push ecx
    c.ecx = c.esp;  // 004F3F8F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004F3F91 mov [esp+0x10], esp
    Push(c, 0x800120u);  // 004F3F95 push 0x800120
    CallAt(c, 0x0011EB50, 0x004F3F9F);  // 004F3F9A call 0x0011EB50
    Push(c, c.ecx);  // 004F3F9F push ecx
    c.eax = c.esp;  // 004F3FA0 mov eax, esp
    c.ecx = c.esp + 0x10u;  // 004F3FA2 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.esp);  // 004F3FA6 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004F3FAA push ecx
    W32(c.eax, c.esi);  // 004F3FAB mov [eax], esi
    CallAt(c, 0x00133EB0, 0x004F3FB2);  // 004F3FAD call 0x00133EB0
    c.eax = R32(c.eax);  // 004F3FB2 mov eax, [eax]
    Push(c, 0x2710u);  // 004F3FB4 push 0x2710
    Push(c, c.eax);  // 004F3FB9 push eax
    CallAt(c, R32(0x922B94u), 0x004F3FC0);  // 004F3FBA call [0x00922B94]
    c.esp = c.esp + 0x18u;  // 004F3FC0 add esp, 0x18
    Push(c, 0x800108u);  // 004F3FC3 push 0x800108
    c.ecx = c.esp + 0x8u;  // 004F3FC8 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F3FD1);  // 004F3FCC call 0x0011EB50
    Push(c, 0x0u);  // 004F3FD1 push 0x00
    Push(c, 0x0u);  // 004F3FD3 push 0x00
    Push(c, 0x0u);  // 004F3FD5 push 0x00
    W32(c.esp + 0x20u, 0x2u);  // 004F3FD7 mov dword ptr [esp+0x20], 0x02
    Push(c, 0xD786B4Cu);  // 004F3FDF push 0xD786B4C
    c.edx = c.esp + 0x14u;  // 004F3FE4 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004F3FE8 push edx
    CallAt(c, R32(0x9221C4u), 0x004F3FEF);  // 004F3FE9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F3FEF add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004F3FF2 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004F3FF6 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F3FF8 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F4005);  // 004F4000 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F4005 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x844u);  // 004F400A mov ecx, [eax+0x844]
    Push(c, c.ecx);  // 004F4010 push ecx
    Push(c, c.ecx);  // 004F4011 push ecx
    c.ecx = c.esp;  // 004F4012 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004F4014 mov [esp+0x10], esp
    Push(c, 0x82DD9Cu);  // 004F4018 push 0x82DD9C
    CallAt(c, 0x0011EB50, 0x004F4022);  // 004F401D call 0x0011EB50
    Push(c, c.ecx);  // 004F4022 push ecx
    c.eax = c.esp;  // 004F4023 mov eax, esp
    c.edx = c.esp + 0x10u;  // 004F4025 lea edx, [esp+0x10]
    W32(c.esp + 0x14u, c.esp);  // 004F4029 mov [esp+0x14], esp
    Push(c, c.edx);  // 004F402D push edx
    W32(c.eax, c.esi);  // 004F402E mov [eax], esi
    CallAt(c, 0x00133EB0, 0x004F4035);  // 004F4030 call 0x00133EB0
    c.eax = R32(c.eax);  // 004F4035 mov eax, [eax]
    c.ecx = R32(0x921DBCu);  // 004F4037 mov ecx, [0x00921DBC]
    W32(c.ecx + 0x984u, c.eax);  // 004F403D mov [ecx+0x984], eax
    c.edx = R32(0x921DBCu);  // 004F4043 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x984u);  // 004F4049 mov eax, [edx+0x984]
    c.esp = c.esp + 0x10u;  // 004F404F add esp, 0x10
    Push(c, 0x8000FCu);  // 004F4052 push 0x8000FC
    Push(c, c.eax);  // 004F4057 push eax
    CallAt(c, 0x0011DB20, 0x004F405D);  // 004F4058 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004F405D add esp, 0x04
    if (c.eax == 0) {  // 004F4062 jnz 0x004F4069
        c.eax = 0x922E94u;  // 004F4064 mov eax, 0x922E94
    }
    Push(c, 0xF90AF32Du);  // 004F4069 push 0xF90AF32D
    c.ecx = c.eax;  // 004F406E mov ecx, eax
    CallAt(c, 0x00458DA0, 0x004F4075);  // 004F4070 call 0x00458DA0
    c.ecx = c.eax;  // 004F4075 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004F407C);  // 004F4077 call 0x0011DD20
    c.ecx = R32(c.esp + 0xCu);  // 004F407C mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004F4080 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F4087 pop esi
    c.esp = c.esp + 0x14u;  // 004F4088 add esp, 0x14
    return Ret(c);  // 004F408B ret
}

// BroLvl_kasserine_pass_DestroyMeHalftrackDeath (004F4A10): the texts destroyme_halftrack, v_M3A1_Halftrack_75mm_d1, smk_thick_plume_medium_black_a, player_tank; calls BroLvl_kasserine_pass_SpawnDestroyMeVehicles, ScriptString_FromText, ScriptString_Release, ScrField_Slot_D6EAFAD9, ScriptString_SetText, ScrField_Slot_CC2BACA1; the script interface's 0x9221C4, 0x9228B0, 0x922548, 0x9221DC; an SEH frame
void BroLvl_kasserine_pass_DestroyMeHalftrackDeath(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004F4A10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F4A16 push 0xFFFFFFFF
    Push(c, 0x34656Au);  // 004F4A18 push 0x34656A
    Push(c, c.eax);  // 004F4A1D push eax
    c.eax = R32(0x921DBCu);  // 004F4A1E mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 004F4A23 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004F4A2A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 004F4A2F push esi
    if (ua != 0) {  // 004F4A30 jz 0x004F4A37
        c.ecx = c.eax + 0x4u;  // 004F4A32 lea ecx, [eax+0x04]
        goto loc_004F4A39;  // 004F4A35 jmp 0x004F4A39
    }
    c.ecx = 0u;  // 004F4A37 xor ecx, ecx
loc_004F4A39:
    Push(c, c.ecx);  // 004F4A39 push ecx
    c.ecx = R32(c.ecx);  // 004F4A3A mov ecx, [ecx]
    c.eax = c.esp;  // 004F4A3C mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F4A3E mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 004F4A42 mov [eax], ecx
    CallAt(c, 0x004F3EB0, 0x004F4A49);  // 004F4A44 call 0x004F3EB0
    c.esp = c.esp + 0x4u;  // 004F4A49 add esp, 0x04
    Push(c, 0x800150u);  // 004F4A4C push 0x800150
    c.ecx = c.esp + 0x8u;  // 004F4A51 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F4A5A);  // 004F4A55 call 0x0011EB50
    Push(c, 0x0u);  // 004F4A5A push 0x00
    Push(c, 0x0u);  // 004F4A5C push 0x00
    Push(c, 0x0u);  // 004F4A5E push 0x00
    c.edx = c.esp + 0x10u;  // 004F4A60 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004F4A64 push 0xD786B4C
    Push(c, c.edx);  // 004F4A69 push edx
    W32(c.esp + 0x28u, 0x0u);  // 004F4A6A mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F4A78);  // 004F4A72 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F4A78 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004F4A7B lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004F4A7F mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F4A81 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F4A8E);  // 004F4A89 call 0x0011D640
    Push(c, c.esi);  // 004F4A8E push esi
    CallAt(c, R32(0x9228B0u), 0x004F4A95);  // 004F4A8F call [0x009228B0]
    c.esp = c.esp + 0x4u;  // 004F4A95 add esp, 0x04
    Push(c, 0x7FA26Cu);  // 004F4A98 push 0x7FA26C
    Push(c, c.ecx);  // 004F4A9D push ecx
    c.eax = c.esp;  // 004F4A9E mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F4AA0 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 004F4AA4 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004F4AAB);  // 004F4AA6 call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 004F4AAB add esp, 0x04
    c.ecx = c.eax;  // 004F4AAE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004F4AB5);  // 004F4AB0 call 0x0011DD20
    Push(c, 0x7FFDD0u);  // 004F4AB5 push 0x7FFDD0
    Push(c, c.ecx);  // 004F4ABA push ecx
    c.eax = c.esp;  // 004F4ABB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F4ABD mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 004F4AC1 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x004F4AC8);  // 004F4AC3 call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 004F4AC8 add esp, 0x04
    c.ecx = c.eax;  // 004F4ACB mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004F4AD2);  // 004F4ACD call 0x0011DD20
    Push(c, c.ecx);  // 004F4AD2 push ecx
    c.eax = c.esp;  // 004F4AD3 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F4AD5 mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 004F4AD9 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004F4AE0);  // 004F4ADB call 0x0012CF80
    Push(c, 0x0u);  // 004F4AE0 push 0x00
    Push(c, c.eax);  // 004F4AE2 push eax
    Push(c, c.esi);  // 004F4AE3 push esi
    CallAt(c, R32(0x922548u), 0x004F4AEA);  // 004F4AE4 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004F4AEA add esp, 0x0C
    c.eax = c.esp;  // 004F4AED mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F4AEF mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 004F4AF3 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x004F4AFA);  // 004F4AF5 call 0x0012BC60
    Push(c, 0x0u);  // 004F4AFA push 0x00
    Push(c, 0x0u);  // 004F4AFC push 0x00
    Push(c, 0x2C5B1495u);  // 004F4AFE push 0x2C5B1495
    Push(c, c.eax);  // 004F4B03 push eax
    Push(c, c.esi);  // 004F4B04 push esi
    CallAt(c, R32(0x9221DCu), 0x004F4B0B);  // 004F4B05 call [0x009221DC]
    c.esp = c.esp + 0x18u;  // 004F4B0B add esp, 0x18
    Push(c, 0x82DD9Cu);  // 004F4B0E push 0x82DD9C
    c.ecx = c.esp + 0xCu;  // 004F4B13 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004F4B1C);  // 004F4B17 call 0x0011EB50
    Push(c, 0x0u);  // 004F4B1C push 0x00
    Push(c, 0x0u);  // 004F4B1E push 0x00
    Push(c, 0x0u);  // 004F4B20 push 0x00
    c.eax = c.esp + 0x14u;  // 004F4B22 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004F4B26 push 0xD786B4C
    Push(c, c.eax);  // 004F4B2B push eax
    W32(c.esp + 0x28u, 0x1u);  // 004F4B2C mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x004F4B3A);  // 004F4B34 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F4B3A add esp, 0x14
    c.esi = c.eax;  // 004F4B3D mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F4B3F mov dword ptr [esp+0x14], 0xFFFFFFFF
    c.ecx = c.esp + 0x8u;  // 004F4B47 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x004F4B50);  // 004F4B4B call 0x0011D640
    Push(c, c.esi);  // 004F4B50 push esi
    CallAt(c, R32(0x9228B0u), 0x004F4B57);  // 004F4B51 call [0x009228B0]
    c.esp = c.esp + 0x4u;  // 004F4B57 add esp, 0x04
    Push(c, 0x7FA26Cu);  // 004F4B5A push 0x7FA26C
    Push(c, c.ecx);  // 004F4B5F push ecx
    c.eax = c.esp;  // 004F4B60 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F4B62 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 004F4B66 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004F4B6D);  // 004F4B68 call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 004F4B6D add esp, 0x04
    c.ecx = c.eax;  // 004F4B70 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004F4B77);  // 004F4B72 call 0x0011DD20
    Push(c, 0x7FFDD0u);  // 004F4B77 push 0x7FFDD0
    Push(c, c.ecx);  // 004F4B7C push ecx
    c.eax = c.esp;  // 004F4B7D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F4B7F mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 004F4B83 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x004F4B8A);  // 004F4B85 call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 004F4B8A add esp, 0x04
    c.ecx = c.eax;  // 004F4B8D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004F4B94);  // 004F4B8F call 0x0011DD20
    Push(c, c.ecx);  // 004F4B94 push ecx
    c.eax = c.esp;  // 004F4B95 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F4B97 mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 004F4B9B mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004F4BA2);  // 004F4B9D call 0x0012CF80
    Push(c, 0x0u);  // 004F4BA2 push 0x00
    Push(c, c.eax);  // 004F4BA4 push eax
    Push(c, c.esi);  // 004F4BA5 push esi
    CallAt(c, R32(0x922548u), 0x004F4BAC);  // 004F4BA6 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004F4BAC add esp, 0x0C
    c.eax = c.esp;  // 004F4BAF mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F4BB1 mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 004F4BB5 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x004F4BBC);  // 004F4BB7 call 0x0012BC60
    Push(c, 0x0u);  // 004F4BBC push 0x00
    Push(c, 0x0u);  // 004F4BBE push 0x00
    Push(c, 0x2C5B1495u);  // 004F4BC0 push 0x2C5B1495
    Push(c, c.eax);  // 004F4BC5 push eax
    Push(c, c.esi);  // 004F4BC6 push esi
    CallAt(c, R32(0x9221DCu), 0x004F4BCD);  // 004F4BC7 call [0x009221DC]
    c.ecx = R32(c.esp + 0x24u);  // 004F4BCD mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 004F4BD1 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 004F4BD4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F4BDB pop esi
    c.esp = c.esp + 0x14u;  // 004F4BDC add esp, 0x14
    return Ret(c);  // 004F4BDF ret
}

// BroLvl_kasserine_pass_DestroyMeVehicleDeath (004F4BE0): the texts destroyme_halftrack, v_M3A1_Halftrack_75mm_d1, smk_thick_plume_medium_black_a, player_tank, destroyme_stuart, _d1; calls BroLvl_kasserine_pass_SpawnDestroyMeVehicles, ScriptString_FromText, ScriptString_Release, ScrField_Slot_D6EAFAD9, ScriptString_SetText, ScrField_Slot_CC2BACA1, ScrHandle_GetString2B28, ScriptString_ConcatText, ScriptString_Assign; the script interface's 0x9221C4, 0x9228B0, 0x922548; an SEH frame
void BroLvl_kasserine_pass_DestroyMeVehicleDeath(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004F4BE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F4BE6 push 0xFFFFFFFF
    Push(c, 0x34659Cu);  // 004F4BE8 push 0x34659C
    Push(c, c.eax);  // 004F4BED push eax
    c.eax = R32(0x921DBCu);  // 004F4BEE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 004F4BF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004F4BFA sub esp, 0x10
    ua = c.eax;
    Push(c, c.esi);  // 004F4BFF push esi
    Push(c, c.edi);  // 004F4C00 push edi
    if (ua != 0) {  // 004F4C01 jz 0x004F4C08
        c.ecx = c.eax + 0x4u;  // 004F4C03 lea ecx, [eax+0x04]
        goto loc_004F4C0A;  // 004F4C06 jmp 0x004F4C0A
    }
    c.ecx = 0u;  // 004F4C08 xor ecx, ecx
loc_004F4C0A:
    Push(c, c.ecx);  // 004F4C0A push ecx
    c.ecx = R32(c.ecx);  // 004F4C0B mov ecx, [ecx]
    c.eax = c.esp;  // 004F4C0D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F4C0F mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004F4C13 mov [eax], ecx
    CallAt(c, 0x004F3EB0, 0x004F4C1A);  // 004F4C15 call 0x004F3EB0
    c.esp = c.esp + 0x4u;  // 004F4C1A add esp, 0x04
    Push(c, 0x800150u);  // 004F4C1D push 0x800150
    c.ecx = c.esp + 0xCu;  // 004F4C22 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004F4C2B);  // 004F4C26 call 0x0011EB50
    Push(c, 0x0u);  // 004F4C2B push 0x00
    Push(c, 0x0u);  // 004F4C2D push 0x00
    Push(c, 0x0u);  // 004F4C2F push 0x00
    c.edx = c.esp + 0x14u;  // 004F4C31 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004F4C35 push 0xD786B4C
    Push(c, c.edx);  // 004F4C3A push edx
    W32(c.esp + 0x34u, 0x0u);  // 004F4C3B mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F4C49);  // 004F4C43 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004F4C49 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004F4C4C add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004F4C4F lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004F4C53 mov esi, eax
    W32(c.esp + 0x20u, c.edi);  // 004F4C55 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x004F4C5E);  // 004F4C59 call 0x0011D640
    Push(c, c.esi);  // 004F4C5E push esi
    CallAt(c, R32(0x9228B0u), 0x004F4C65);  // 004F4C5F call [0x009228B0]
    c.esp = c.esp + 0x4u;  // 004F4C65 add esp, 0x04
    Push(c, 0x7FA26Cu);  // 004F4C68 push 0x7FA26C
    Push(c, c.ecx);  // 004F4C6D push ecx
    c.eax = c.esp;  // 004F4C6E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004F4C70 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004F4C74 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004F4C7B);  // 004F4C76 call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 004F4C7B add esp, 0x04
    c.ecx = c.eax;  // 004F4C7E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004F4C85);  // 004F4C80 call 0x0011DD20
    Push(c, 0x7FFDD0u);  // 004F4C85 push 0x7FFDD0
    Push(c, c.ecx);  // 004F4C8A push ecx
    c.eax = c.esp;  // 004F4C8B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004F4C8D mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004F4C91 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x004F4C98);  // 004F4C93 call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 004F4C98 add esp, 0x04
    c.ecx = c.eax;  // 004F4C9B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004F4CA2);  // 004F4C9D call 0x0011DD20
    Push(c, c.ecx);  // 004F4CA2 push ecx
    c.eax = c.esp;  // 004F4CA3 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F4CA5 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 004F4CA9 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004F4CB0);  // 004F4CAB call 0x0012CF80
    Push(c, 0x0u);  // 004F4CB0 push 0x00
    Push(c, c.eax);  // 004F4CB2 push eax
    Push(c, c.esi);  // 004F4CB3 push esi
    CallAt(c, R32(0x922548u), 0x004F4CBA);  // 004F4CB4 call [0x00922548]
    c.esp = c.esp + 0x10u;  // 004F4CBA add esp, 0x10
    Push(c, 0x82DD9Cu);  // 004F4CBD push 0x82DD9C
    c.ecx = c.esp + 0xCu;  // 004F4CC2 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004F4CCB);  // 004F4CC6 call 0x0011EB50
    Push(c, 0x0u);  // 004F4CCB push 0x00
    Push(c, 0x0u);  // 004F4CCD push 0x00
    Push(c, 0x0u);  // 004F4CCF push 0x00
    c.eax = c.esp + 0x14u;  // 004F4CD1 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004F4CD5 push 0xD786B4C
    Push(c, c.eax);  // 004F4CDA push eax
    W32(c.esp + 0x34u, 0x1u);  // 004F4CDB mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x004F4CE9);  // 004F4CE3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F4CE9 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004F4CEC lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004F4CF0 mov esi, eax
    W32(c.esp + 0x20u, c.edi);  // 004F4CF2 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x004F4CFB);  // 004F4CF6 call 0x0011D640
    Push(c, c.esi);  // 004F4CFB push esi
    CallAt(c, R32(0x9228B0u), 0x004F4D02);  // 004F4CFC call [0x009228B0]
    c.esp = c.esp + 0x4u;  // 004F4D02 add esp, 0x04
    Push(c, 0x7FA26Cu);  // 004F4D05 push 0x7FA26C
    Push(c, c.ecx);  // 004F4D0A push ecx
    c.eax = c.esp;  // 004F4D0B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004F4D0D mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004F4D11 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004F4D18);  // 004F4D13 call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 004F4D18 add esp, 0x04
    c.ecx = c.eax;  // 004F4D1B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004F4D22);  // 004F4D1D call 0x0011DD20
    Push(c, 0x7FFDD0u);  // 004F4D22 push 0x7FFDD0
    Push(c, c.ecx);  // 004F4D27 push ecx
    c.eax = c.esp;  // 004F4D28 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004F4D2A mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004F4D2E mov [eax], esi
    CallAt(c, 0x0012BC60, 0x004F4D35);  // 004F4D30 call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 004F4D35 add esp, 0x04
    c.ecx = c.eax;  // 004F4D38 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004F4D3F);  // 004F4D3A call 0x0011DD20
    Push(c, c.ecx);  // 004F4D3F push ecx
    c.eax = c.esp;  // 004F4D40 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F4D42 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 004F4D46 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004F4D4D);  // 004F4D48 call 0x0012CF80
    Push(c, 0x0u);  // 004F4D4D push 0x00
    Push(c, c.eax);  // 004F4D4F push eax
    Push(c, c.esi);  // 004F4D50 push esi
    CallAt(c, R32(0x922548u), 0x004F4D57);  // 004F4D51 call [0x00922548]
    c.esp = c.esp + 0x10u;  // 004F4D57 add esp, 0x10
    Push(c, 0x800120u);  // 004F4D5A push 0x800120
    c.ecx = c.esp + 0xCu;  // 004F4D5F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004F4D68);  // 004F4D63 call 0x0011EB50
    Push(c, 0x0u);  // 004F4D68 push 0x00
    Push(c, 0x0u);  // 004F4D6A push 0x00
    Push(c, 0x0u);  // 004F4D6C push 0x00
    c.ecx = c.esp + 0x14u;  // 004F4D6E lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004F4D72 push 0xD786B4C
    Push(c, c.ecx);  // 004F4D77 push ecx
    W32(c.esp + 0x34u, 0x2u);  // 004F4D78 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221C4u), 0x004F4D86);  // 004F4D80 call [0x009221C4]
    c.esi = c.eax;  // 004F4D86 mov esi, eax
    c.esp = c.esp + 0x14u;  // 004F4D88 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004F4D8B lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.esi);  // 004F4D8F mov [esp+0x0C], esi
    W32(c.esp + 0x20u, c.edi);  // 004F4D93 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x004F4D9C);  // 004F4D97 call 0x0011D640
    Push(c, c.esi);  // 004F4D9C push esi
    CallAt(c, R32(0x9228B0u), 0x004F4DA3);  // 004F4D9D call [0x009228B0]
    c.esp = c.esp + 0x4u;  // 004F4DA3 add esp, 0x04
    c.edx = c.esp + 0x14u;  // 004F4DA6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004F4DAA push edx
    c.ecx = c.esp + 0x10u;  // 004F4DAB lea ecx, [esp+0x10]
    CallAt(c, 0x00119DE0, 0x004F4DB4);  // 004F4DAF call 0x00119DE0
    Push(c, 0x800180u);  // 004F4DB4 push 0x800180
    Push(c, c.eax);  // 004F4DB9 push eax
    c.eax = c.esp + 0x18u;  // 004F4DBA lea eax, [esp+0x18]
    Push(c, c.eax);  // 004F4DBE push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 004F4DBF mov dword ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011EEC0, 0x004F4DCC);  // 004F4DC7 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 004F4DCC add esp, 0x0C
    Push(c, c.eax);  // 004F4DCF push eax
    Push(c, c.ecx);  // 004F4DD0 push ecx
    c.eax = c.esp;  // 004F4DD1 mov eax, esp
    W8(c.esp + 0x28u, uint8_t(0x4u));  // 004F4DD3 mov byte ptr [esp+0x28], 0x04
    W32(c.esp + 0x14u, c.esp);  // 004F4DD8 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004F4DDC mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004F4DE3);  // 004F4DDE call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 004F4DE3 add esp, 0x04
    c.ecx = c.eax;  // 004F4DE6 mov ecx, eax
    CallAt(c, 0x0011D600, 0x004F4DED);  // 004F4DE8 call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 004F4DED lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t(0x3u));  // 004F4DF1 mov byte ptr [esp+0x20], 0x03
    CallAt(c, 0x0011D640, 0x004F4DFB);  // 004F4DF6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004F4DFB lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.edi);  // 004F4DFF mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x004F4E08);  // 004F4E03 call 0x0011D640
    Push(c, 0x7FFDD0u);  // 004F4E08 push 0x7FFDD0
    Push(c, c.ecx);  // 004F4E0D push ecx
    c.eax = c.esp;  // 004F4E0E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004F4E10 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004F4E14 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x004F4E1B);  // 004F4E16 call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 004F4E1B add esp, 0x04
    c.ecx = c.eax;  // 004F4E1E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004F4E25);  // 004F4E20 call 0x0011DD20
    Push(c, c.ecx);  // 004F4E25 push ecx
    c.eax = c.esp;  // 004F4E26 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F4E28 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 004F4E2C mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004F4E33);  // 004F4E2E call 0x0012CF80
    Push(c, 0x0u);  // 004F4E33 push 0x00
    Push(c, c.eax);  // 004F4E35 push eax
    Push(c, c.esi);  // 004F4E36 push esi
    CallAt(c, R32(0x922548u), 0x004F4E3D);  // 004F4E37 call [0x00922548]
    c.ecx = R32(c.esp + 0x28u);  // 004F4E3D mov ecx, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 004F4E41 add esp, 0x10
    c.edi = Pop(c);  // 004F4E44 pop edi
    W32(c.fs_base, c.ecx);  // 004F4E45 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F4E4C pop esi
    c.esp = c.esp + 0x1Cu;  // 004F4E4D add esp, 0x1C
    return Ret(c);  // 004F4E50 ret
}

// BroLvl_kasspass_StartArgThreads9 (004FB600): the argument entities read and a nine-argument thread started on each (Scr_StartThread_ent_ent_str_i_f_f_f_f_b_KASSPASS); calls Scr_GetArgStrings, DynArray_Resize, Scr_StartThread_ent_ent_str_i_f_f_f_f_b_KASSPASS, Scr_Free, ScriptString_Release; a loop; an SEH frame
void BroLvl_kasspass_StartArgThreads9(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004FB600 push 0xFFFFFFFF
    Push(c, 0x346AE8u);  // 004FB602 push 0x346AE8
    c.eax = R32(c.fs_base);  // 004FB607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FB60D push eax
    W32(c.fs_base, c.esp);  // 004FB60E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 004FB615 sub esp, 0x28
    Push(c, c.ebx);  // 004FB618 push ebx
    Push(c, c.esi);  // 004FB619 push esi
    Push(c, c.edi);  // 004FB61A push edi
    c.ebx = 0u;  // 004FB61B xor ebx, ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 004FB61D mov [esp+0x3C], ebx
    W32(c.esp + 0x28u, c.ebx);  // 004FB621 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 004FB625 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 004FB629 mov [esp+0x30], ebx
    Push(c, c.ebx);  // 004FB62D push ebx
    c.ecx = c.esp + 0x2Cu;  // 004FB62E lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004FB632 push ecx
    c.eax = 0x2D36ED4Eu;  // 004FB633 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004FB638 push eax
    c.edx = c.esp + 0x54u;  // 004FB639 lea edx, [esp+0x54]
    Push(c, c.edx);  // 004FB63D push edx
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 004FB63E mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011F5D0, 0x004FB648);  // 004FB643 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x40u);  // 004FB648 mov ecx, [esp+0x40]
    c.eax = 0u;  // 004FB64C xor eax, eax
    c.esp = c.esp + 0x10u;  // 004FB64E add esp, 0x10
    c.esi = 0u;  // 004FB651 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004FB655 setnle al
    if (c.eax == c.ebx) goto loc_004FB71A;  // 004FB65A jz 0x004FB71A
    c.xmm[0] = X86Xmm{};  // 004FB660 xorps xmm0, xmm0
    W8(c.esp + 0xFu, uint8_t(0x1u));  // 004FB663 mov byte ptr [esp+0x0F], 0x01
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004FB668 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004FB66E movss [esp+0x1C], xmm0
loc_004FB674:
    c.eax = R32(0x921DBCu);  // 004FB674 mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 004FB67B jz 0x004FB682
        c.edi = c.eax + 0x4u;  // 004FB67D lea edi, [eax+0x04]
        goto loc_004FB684;  // 004FB680 jmp 0x004FB684
    }
    c.edi = 0u;  // 004FB682 xor edi, edi
loc_004FB684:
    ua = c.esi; ub = c.ecx;
    LoadSS(c, 0, R32(0x922EACu));  // 004FB686 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EC0u);  // 004FB68E mov eax, [0x00922EC0]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004FB693 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004FB699 movss [esp+0x14], xmm0
    W32(c.esp + 0x20u, c.eax);  // 004FB69F mov [esp+0x20], eax
    if (ua < ub) {  // 004FB6A3 jnb 0x004FB6AE
        c.ecx = R32(c.esp + 0x28u);  // 004FB6A5 mov ecx, [esp+0x28]
        c.eax = c.ecx + c.esi * 4;  // 004FB6A9 lea eax, [ecx+esi*4]
        goto loc_004FB6C6;  // 004FB6AC jmp 0x004FB6C6
    }
    c.eax = c.esi + 0x1u;  // 004FB6AE lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 004FB6B1 lea edx, [eax+0x03]
    Push(c, c.edx);  // 004FB6B4 push edx
    Push(c, c.eax);  // 004FB6B5 push eax
    c.ecx = c.esp + 0x30u;  // 004FB6B6 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x004FB6BF);  // 004FB6BA call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 004FB6BF mov eax, [esp+0x28]
    c.eax = c.eax + c.esi * 4;  // 004FB6C3 lea eax, [eax+esi*4]
loc_004FB6C6:
    c.ecx = c.esp + 0xFu;  // 004FB6C6 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 004FB6CA push ecx
    c.edx = c.esp + 0x14u;  // 004FB6CB lea edx, [esp+0x14]
    Push(c, c.edx);  // 004FB6CF push edx
    c.ecx = c.esp + 0x1Cu;  // 004FB6D0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004FB6D4 push ecx
    c.edx = c.esp + 0x24u;  // 004FB6D5 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004FB6D9 push edx
    c.ecx = c.esp + 0x2Cu;  // 004FB6DA lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004FB6DE push ecx
    c.edx = c.esp + 0x34u;  // 004FB6DF lea edx, [esp+0x34]
    Push(c, c.edx);  // 004FB6E3 push edx
    c.edx = R32(c.edi);  // 004FB6E4 mov edx, [edi]
    c.ecx = c.esp + 0x64u;  // 004FB6E6 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 004FB6EA push ecx
    Push(c, c.eax);  // 004FB6EB push eax
    Push(c, c.ecx);  // 004FB6EC push ecx
    c.eax = c.esp;  // 004FB6ED mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 004FB6EF mov [esp+0x48], esp
    Push(c, 0x1706B0u);  // 004FB6F3 push 0x1706B0
    Push(c, c.ebx);  // 004FB6F8 push ebx
    Push(c, c.ebx);  // 004FB6F9 push ebx
    Push(c, c.ebx);  // 004FB6FA push ebx
    Push(c, c.ebx);  // 004FB6FB push ebx
    W32(c.eax, c.edx);  // 004FB6FC mov [eax], edx
    CallAt(c, 0x0052C7F0, 0x004FB703);  // 004FB6FE call 0x0052C7F0
    c.ecx = R32(c.esp + 0x68u);  // 004FB703 mov ecx, [esp+0x68]
    c.esp = c.esp + 0x38u;  // 004FB707 add esp, 0x38
    c.esi = c.esi + 1u;  // 004FB70A inc esi
    c.eax = 0u;  // 004FB70B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004FB70F setl al
    if (c.eax != c.ebx) goto loc_004FB674;  // 004FB714 jnz 0x004FB674
loc_004FB71A:
    c.eax = R32(c.esp + 0x28u);  // 004FB71A mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 004FB720 mov byte ptr [esp+0x3C], 0x01
    if (ua != ub) {  // 004FB725 jz 0x004FB730
        Push(c, c.eax);  // 004FB727 push eax
        CallAt(c, 0x002F5E10, 0x004FB72D);  // 004FB728 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FB72D add esp, 0x04
    }
    c.ecx = c.esp + 0x48u;  // 004FB730 lea ecx, [esp+0x48]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004FB734 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004FB73D);  // 004FB738 call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 004FB73D lea ecx, [esp+0x4C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004FB741 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FB74E);  // 004FB749 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 004FB74E mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 004FB752 pop edi
    c.esi = Pop(c);  // 004FB753 pop esi
    W32(c.fs_base, c.ecx);  // 004FB754 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FB75B pop ebx
    c.esp = c.esp + 0x34u;  // 004FB75C add esp, 0x34
    return Ret(c);  // 004FB75F ret
}

// BroLvl_kasserine_pass_SpawnEvent2Panzers (004FC430): the texts e2_panzer_, origin, angles, panzeriv, v_panzeriv_desert, event2_tank, _d1, smk_thick_plume_medium_black_a; calls ScrString_AppendInt, ScriptString_ConcatText, ScriptString_Release, Scr_HashScriptString, ScriptString_FromText, ScrHandle_GetString2B28, ScrField_Slot_D6EAFAD9, ScriptString_Assign, ScrField_Slot_CC2BACA1, ScriptString_SetText, DynArray_Resize; the script interface's 0x922328, 0x9222FC, 0x9228B0, 0x922548, 0x9221DC, 0x922570; a loop; an SEH frame
void BroLvl_kasserine_pass_SpawnEvent2Panzers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004FC430 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004FC436 push 0xFFFFFFFF
    Push(c, 0x346C02u);  // 004FC438 push 0x346C02
    Push(c, c.eax);  // 004FC43D push eax
    W32(c.fs_base, c.esp);  // 004FC43E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 004FC445 sub esp, 0x60
    Push(c, c.ebx);  // 004FC448 push ebx
    Push(c, c.ebp);  // 004FC449 push ebp
    Push(c, c.esi);  // 004FC44A push esi
    Push(c, c.edi);  // 004FC44B push edi
    c.edi = 0u;  // 004FC44C xor edi, edi
    SetLow8(c.ebx, 0x2u);  // 004FC44E mov bl, 0x02
loc_004FC450:
    Push(c, c.edi);  // 004FC450 push edi
    c.eax = c.esp + 0x20u;  // 004FC451 lea eax, [esp+0x20]
    Push(c, 0x80092Cu);  // 004FC455 push 0x80092C
    Push(c, c.eax);  // 004FC45A push eax
    c.ebp = c.edi + 0x1u;  // 004FC45B lea ebp, [edi+0x01]
    CallAt(c, 0x0011A7D0, 0x004FC463);  // 004FC45E call 0x0011A7D0
    Push(c, 0x82B1B8u);  // 004FC463 push 0x82B1B8
    Push(c, c.eax);  // 004FC468 push eax
    c.ecx = c.esp + 0x24u;  // 004FC469 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004FC46D push ecx
    W32(c.esp + 0x90u, 0x0u);  // 004FC46E mov dword ptr [esp+0x90], 0x00
    CallAt(c, 0x0011EEC0, 0x004FC47E);  // 004FC479 call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 004FC47E add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 004FC481 lea ecx, [esp+0x1C]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 004FC485 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x004FC48E);  // 004FC489 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 004FC48E movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x833AA8u);  // 004FC496 push 0x833AA8
    c.edx = c.esp + 0x14u;  // 004FC49B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004FC49F push edx
    c.eax = c.esp + 0x28u;  // 004FC4A0 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004FC4A4 push eax
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004FC4A5 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004FC4AB movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004FC4B1 movss [esp+0x60], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004FC4B7 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004FC4BD movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004FC4C3 movss [esp+0x54], xmm0
    CallAt(c, 0x0011EEC0, 0x004FC4CE);  // 004FC4C9 call 0x0011EEC0
    Push(c, c.eax);  // 004FC4CE push eax
    c.ecx = c.esp + 0x48u;  // 004FC4CF lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 004FC4D3 push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x3u));  // 004FC4D4 mov byte ptr [esp+0x8C], 0x03
    CallAt(c, 0x0011D8B0, 0x004FC4E1);  // 004FC4DC call 0x0011D8B0
    c.eax = R32(c.eax);  // 004FC4E1 mov eax, [eax]
    Push(c, c.eax);  // 004FC4E3 push eax
    c.edx = c.esp + 0x70u;  // 004FC4E4 lea edx, [esp+0x70]
    Push(c, c.edx);  // 004FC4E8 push edx
    CallAt(c, R32(0x922328u), 0x004FC4EF);  // 004FC4E9 call [0x00922328]
    c.ecx = R32(c.eax);  // 004FC4EF mov ecx, [eax]
    W32(c.esp + 0x68u, c.ecx);  // 004FC4F1 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FC4F5 mov edx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 004FC4F8 mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 004FC4FC mov eax, [eax+0x08]
    c.esp = c.esp + 0x1Cu;  // 004FC4FF add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004FC502 lea ecx, [esp+0x20]
    W32(c.esp + 0x54u, c.eax);  // 004FC506 mov [esp+0x54], eax
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 004FC50A mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x004FC513);  // 004FC50E call 0x0011D640
    Push(c, 0x833AA0u);  // 004FC513 push 0x833AA0
    c.ecx = c.esp + 0x14u;  // 004FC518 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004FC51C push ecx
    c.edx = c.esp + 0x2Cu;  // 004FC51D lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004FC521 push edx
    CallAt(c, 0x0011EEC0, 0x004FC527);  // 004FC522 call 0x0011EEC0
    Push(c, c.eax);  // 004FC527 push eax
    c.eax = c.esp + 0x4Cu;  // 004FC528 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 004FC52C push eax
    W8(c.esp + 0x8Cu, uint8_t(0x4u));  // 004FC52D mov byte ptr [esp+0x8C], 0x04
    CallAt(c, 0x0011D8B0, 0x004FC53A);  // 004FC535 call 0x0011D8B0
    c.eax = R32(c.eax);  // 004FC53A mov eax, [eax]
    Push(c, c.eax);  // 004FC53C push eax
    c.ecx = c.esp + 0x7Cu;  // 004FC53D lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 004FC541 push ecx
    CallAt(c, R32(0x922328u), 0x004FC548);  // 004FC542 call [0x00922328]
    c.edx = R32(c.eax);  // 004FC548 mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 004FC54A mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FC54E mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 004FC551 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FC555 mov edx, [eax+0x08]
    c.esp = c.esp + 0x1Cu;  // 004FC558 add esp, 0x1C
    c.ecx = c.esp + 0x24u;  // 004FC55B lea ecx, [esp+0x24]
    W32(c.esp + 0x48u, c.edx);  // 004FC55F mov [esp+0x48], edx
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 004FC563 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x004FC56C);  // 004FC567 call 0x0011D640
    Push(c, 0x7F755Cu);  // 004FC56C push 0x7F755C
    c.ecx = c.esp + 0x1Cu;  // 004FC571 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004FC57A);  // 004FC575 call 0x0011EB50
    Push(c, 0x7FE6F8u);  // 004FC57A push 0x7FE6F8
    c.ecx = c.esp + 0x18u;  // 004FC57F lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 004FC583 mov byte ptr [esp+0x7C], 0x05
    CallAt(c, 0x0011EB50, 0x004FC58D);  // 004FC588 call 0x0011EB50
    Push(c, c.ebp);  // 004FC58D push ebp
    c.eax = c.esp + 0x2Cu;  // 004FC58E lea eax, [esp+0x2C]
    Push(c, 0x800920u);  // 004FC592 push 0x800920
    Push(c, c.eax);  // 004FC597 push eax
    W8(c.esp + 0x84u, uint8_t(0x6u));  // 004FC598 mov byte ptr [esp+0x84], 0x06
    CallAt(c, 0x0011A7D0, 0x004FC5A5);  // 004FC5A0 call 0x0011A7D0
    c.ecx = R32(0x921DBCu);  // 004FC5A5 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x844u);  // 004FC5AB mov ecx, [ecx+0x844]
    Push(c, c.ecx);  // 004FC5B1 push ecx
    c.edx = c.esp + 0x50u;  // 004FC5B2 lea edx, [esp+0x50]
    Push(c, c.edx);  // 004FC5B6 push edx
    c.ecx = c.esp + 0x60u;  // 004FC5B7 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 004FC5BB push ecx
    c.edx = c.esp + 0x30u;  // 004FC5BC lea edx, [esp+0x30]
    Push(c, c.edx);  // 004FC5C0 push edx
    Push(c, c.eax);  // 004FC5C1 push eax
    c.eax = c.esp + 0x34u;  // 004FC5C2 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004FC5C6 push eax
    W8(c.esp + 0x9Cu, uint8_t(0x7u));  // 004FC5C7 mov byte ptr [esp+0x9C], 0x07
    CallAt(c, R32(0x9222FCu), 0x004FC5D5);  // 004FC5CF call [0x009222FC]
    c.esi = c.eax;  // 004FC5D5 mov esi, eax
    c.esp = c.esp + 0x24u;  // 004FC5D7 add esp, 0x24
    c.ecx = c.esp + 0x28u;  // 004FC5DA lea ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.esi);  // 004FC5DE mov [esp+0x2C], esi
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 004FC5E2 mov byte ptr [esp+0x78], 0x06
    CallAt(c, 0x0011D640, 0x004FC5EC);  // 004FC5E7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004FC5EC lea ecx, [esp+0x14]
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 004FC5F0 mov byte ptr [esp+0x78], 0x05
    CallAt(c, 0x0011D640, 0x004FC5FA);  // 004FC5F5 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004FC5FA lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 004FC5FE mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x004FC607);  // 004FC602 call 0x0011D640
    Push(c, c.esi);  // 004FC607 push esi
    CallAt(c, R32(0x9228B0u), 0x004FC60E);  // 004FC608 call [0x009228B0]
    c.esp = c.esp + 0x4u;  // 004FC60E add esp, 0x04
    c.ecx = c.esp + 0x34u;  // 004FC611 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004FC615 push ecx
    c.ecx = c.esp + 0x30u;  // 004FC616 lea ecx, [esp+0x30]
    CallAt(c, 0x00119DE0, 0x004FC61F);  // 004FC61A call 0x00119DE0
    Push(c, 0x800180u);  // 004FC61F push 0x800180
    Push(c, c.eax);  // 004FC624 push eax
    c.edx = c.esp + 0x38u;  // 004FC625 lea edx, [esp+0x38]
    Push(c, c.edx);  // 004FC629 push edx
    W8(c.esp + 0x84u, uint8_t(0x8u));  // 004FC62A mov byte ptr [esp+0x84], 0x08
    CallAt(c, 0x0011EEC0, 0x004FC637);  // 004FC632 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 004FC637 add esp, 0x0C
    Push(c, c.eax);  // 004FC63A push eax
    Push(c, c.ecx);  // 004FC63B push ecx
    c.eax = c.esp;  // 004FC63C mov eax, esp
    W8(c.esp + 0x80u, uint8_t(0x9u));  // 004FC63E mov byte ptr [esp+0x80], 0x09
    W32(c.esp + 0x34u, c.esp);  // 004FC646 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004FC64A mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004FC651);  // 004FC64C call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 004FC651 add esp, 0x04
    c.ecx = c.eax;  // 004FC654 mov ecx, eax
    CallAt(c, 0x0011D600, 0x004FC65B);  // 004FC656 call 0x0011D600
    c.ecx = c.esp + 0x30u;  // 004FC65B lea ecx, [esp+0x30]
    W8(c.esp + 0x78u, uint8_t(0x8u));  // 004FC65F mov byte ptr [esp+0x78], 0x08
    CallAt(c, 0x0011D640, 0x004FC669);  // 004FC664 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 004FC669 lea ecx, [esp+0x34]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 004FC66D mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x004FC676);  // 004FC671 call 0x0011D640
    Push(c, 0x7FFDD0u);  // 004FC676 push 0x7FFDD0
    Push(c, c.ecx);  // 004FC67B push ecx
    c.eax = c.esp;  // 004FC67C mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004FC67E mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004FC682 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x004FC689);  // 004FC684 call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 004FC689 add esp, 0x04
    c.ecx = c.eax;  // 004FC68C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004FC693);  // 004FC68E call 0x0011DD20
    Push(c, c.ecx);  // 004FC693 push ecx
    c.eax = c.esp;  // 004FC694 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004FC696 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 004FC69A mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004FC6A1);  // 004FC69C call 0x0012CF80
    Push(c, 0x0u);  // 004FC6A1 push 0x00
    Push(c, c.eax);  // 004FC6A3 push eax
    Push(c, c.esi);  // 004FC6A4 push esi
    CallAt(c, R32(0x922548u), 0x004FC6AB);  // 004FC6A5 call [0x00922548]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x90u)));  // 004FC6AB mov al, byte ptr [esp+0x90]
    c.esp = c.esp + 0x10u;  // 004FC6B2 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 004FC6B7 jz 0x004FC6DB
        Push(c, c.ecx);  // 004FC6B9 push ecx
        c.eax = c.esp;  // 004FC6BA mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 004FC6BC mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 004FC6C0 mov [eax], esi
        CallAt(c, 0x0012BC60, 0x004FC6C7);  // 004FC6C2 call 0x0012BC60
        Push(c, 0x0u);  // 004FC6C7 push 0x00
        Push(c, 0x0u);  // 004FC6C9 push 0x00
        Push(c, 0x2C5B1495u);  // 004FC6CB push 0x2C5B1495
        Push(c, c.eax);  // 004FC6D0 push eax
        Push(c, c.esi);  // 004FC6D1 push esi
        CallAt(c, R32(0x9221DCu), 0x004FC6D8);  // 004FC6D2 call [0x009221DC]
        c.esp = c.esp + 0x18u;  // 004FC6D8 add esp, 0x18
    }
    Push(c, c.esi);  // 004FC6DB push esi
    CallAt(c, R32(0x922570u), 0x004FC6E2);  // 004FC6DC call [0x00922570]
    c.ecx = R32(0x921DBCu);  // 004FC6E2 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x890u);  // 004FC6E8 mov eax, [ecx+0x890]
    c.ecx = c.ecx + 0x888u;  // 004FC6EE add ecx, 0x888
    c.esp = c.esp + 0x4u;  // 004FC6F4 add esp, 0x04
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x2Cu, c.ecx);  // 004FC6F9 mov [esp+0x2C], ecx
    if (ua < ub) {  // 004FC6FD jnb 0x004FC706
        c.eax = R32(c.ecx);  // 004FC6FF mov eax, [ecx]
        c.edi = c.eax + c.edi * 4;  // 004FC701 lea edi, [eax+edi*4]
        goto loc_004FC719;  // 004FC704 jmp 0x004FC719
    }
    c.edx = c.edi + 0x4u;  // 004FC706 lea edx, [edi+0x04]
    Push(c, c.edx);  // 004FC709 push edx
    Push(c, c.ebp);  // 004FC70A push ebp
    CallAt(c, 0x00015A90, 0x004FC710);  // 004FC70B call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 004FC710 mov eax, [esp+0x2C]
    c.ecx = R32(c.eax);  // 004FC714 mov ecx, [eax]
    c.edi = c.ecx + c.edi * 4;  // 004FC716 lea edi, [ecx+edi*4]
loc_004FC719:
    c.ecx = c.esp + 0x10u;  // 004FC719 lea ecx, [esp+0x10]
    W32(c.edi, c.esi);  // 004FC71D mov [edi], esi
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 004FC71F mov dword ptr [esp+0x78], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FC72C);  // 004FC727 call 0x0011D640
    c.edi = c.ebp;  // 004FC72C mov edi, ebp
    if (int32_t(c.edi) < int32_t(0x5u)) goto loc_004FC450;  // 004FC731 jl 0x004FC450
    c.ecx = R32(c.esp + 0x70u);  // 004FC737 mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 004FC73B pop edi
    c.esi = Pop(c);  // 004FC73C pop esi
    c.ebp = Pop(c);  // 004FC73D pop ebp
    W32(c.fs_base, c.ecx);  // 004FC73E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FC745 pop ebx
    c.esp = c.esp + 0x6Cu;  // 004FC746 add esp, 0x6C
    return Ret(c);  // 004FC749 ret
}

// BroLvl_kasserine_pass_SpawnEvent2Stuarts (004FC750): the texts e2_stuart_, origin, angles, stuart, v_stuart, us_tank, health, _d1, smk_thick_plume_medium_black_a; calls ScrString_AppendInt, ScriptString_ConcatText, ScriptString_Release, Scr_HashScriptString, ScriptString_FromText, ScrHandle_GetString2B28, ScrField_Slot_D6EAFAD9, ScriptString_Assign, ScrField_Slot_CC2BACA1, ScriptString_SetText, DynArray_Resize; the script interface's 0x922328, 0x9222FC, 0x92232C, 0x9228B0, 0x922548, 0x9221DC; a loop; an SEH frame
void BroLvl_kasserine_pass_SpawnEvent2Stuarts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004FC750 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004FC756 push 0xFFFFFFFF
    Push(c, 0x346C5Cu);  // 004FC758 push 0x346C5C
    Push(c, c.eax);  // 004FC75D push eax
    W32(c.fs_base, c.esp);  // 004FC75E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 004FC765 sub esp, 0x6C
    Push(c, c.ebx);  // 004FC768 push ebx
    Push(c, c.ebp);  // 004FC769 push ebp
    Push(c, c.esi);  // 004FC76A push esi
    Push(c, c.edi);  // 004FC76B push edi
    c.edi = 0u;  // 004FC76C xor edi, edi
    SetLow8(c.ebx, 0x2u);  // 004FC76E mov bl, 0x02
loc_004FC770:
    Push(c, c.edi);  // 004FC770 push edi
    c.eax = c.esp + 0x24u;  // 004FC771 lea eax, [esp+0x24]
    Push(c, 0x800948u);  // 004FC775 push 0x800948
    Push(c, c.eax);  // 004FC77A push eax
    c.ebp = c.edi + 0x1u;  // 004FC77B lea ebp, [edi+0x01]
    CallAt(c, 0x0011A7D0, 0x004FC783);  // 004FC77E call 0x0011A7D0
    Push(c, 0x82B1B8u);  // 004FC783 push 0x82B1B8
    Push(c, c.eax);  // 004FC788 push eax
    c.ecx = c.esp + 0x28u;  // 004FC789 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004FC78D push ecx
    W32(c.esp + 0x9Cu, 0x0u);  // 004FC78E mov dword ptr [esp+0x9C], 0x00
    CallAt(c, 0x0011EEC0, 0x004FC79E);  // 004FC799 call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 004FC79E add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 004FC7A1 lea ecx, [esp+0x20]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 004FC7A5 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x004FC7B1);  // 004FC7AC call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 004FC7B1 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x833AA8u);  // 004FC7B9 push 0x833AA8
    c.edx = c.esp + 0x18u;  // 004FC7BE lea edx, [esp+0x18]
    Push(c, c.edx);  // 004FC7C2 push edx
    c.eax = c.esp + 0x2Cu;  // 004FC7C3 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004FC7C7 push eax
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004FC7C8 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004FC7CE movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004FC7D4 movss [esp+0x6C], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004FC7DA movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004FC7E0 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004FC7E6 movss [esp+0x60], xmm0
    CallAt(c, 0x0011EEC0, 0x004FC7F1);  // 004FC7EC call 0x0011EEC0
    Push(c, c.eax);  // 004FC7F1 push eax
    c.ecx = c.esp + 0x50u;  // 004FC7F2 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 004FC7F6 push ecx
    W8(c.esp + 0x98u, uint8_t(0x3u));  // 004FC7F7 mov byte ptr [esp+0x98], 0x03
    CallAt(c, 0x0011D8B0, 0x004FC804);  // 004FC7FF call 0x0011D8B0
    c.eax = R32(c.eax);  // 004FC804 mov eax, [eax]
    Push(c, c.eax);  // 004FC806 push eax
    c.edx = c.esp + 0x7Cu;  // 004FC807 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 004FC80B push edx
    CallAt(c, R32(0x922328u), 0x004FC812);  // 004FC80C call [0x00922328]
    c.ecx = R32(c.eax);  // 004FC812 mov ecx, [eax]
    W32(c.esp + 0x74u, c.ecx);  // 004FC814 mov [esp+0x74], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FC818 mov edx, [eax+0x04]
    W32(c.esp + 0x78u, c.edx);  // 004FC81B mov [esp+0x78], edx
    c.eax = R32(c.eax + 0x8u);  // 004FC81F mov eax, [eax+0x08]
    c.esp = c.esp + 0x1Cu;  // 004FC822 add esp, 0x1C
    c.ecx = c.esp + 0x24u;  // 004FC825 lea ecx, [esp+0x24]
    W32(c.esp + 0x60u, c.eax);  // 004FC829 mov [esp+0x60], eax
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 004FC82D mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x004FC839);  // 004FC834 call 0x0011D640
    Push(c, 0x833AA0u);  // 004FC839 push 0x833AA0
    c.ecx = c.esp + 0x18u;  // 004FC83E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004FC842 push ecx
    c.edx = c.esp + 0x30u;  // 004FC843 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004FC847 push edx
    CallAt(c, 0x0011EEC0, 0x004FC84D);  // 004FC848 call 0x0011EEC0
    Push(c, c.eax);  // 004FC84D push eax
    c.eax = c.esp + 0x54u;  // 004FC84E lea eax, [esp+0x54]
    Push(c, c.eax);  // 004FC852 push eax
    W8(c.esp + 0x98u, uint8_t(0x4u));  // 004FC853 mov byte ptr [esp+0x98], 0x04
    CallAt(c, 0x0011D8B0, 0x004FC860);  // 004FC85B call 0x0011D8B0
    c.eax = R32(c.eax);  // 004FC860 mov eax, [eax]
    Push(c, c.eax);  // 004FC862 push eax
    c.ecx = c.esp + 0x88u;  // 004FC863 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 004FC86A push ecx
    CallAt(c, R32(0x922328u), 0x004FC871);  // 004FC86B call [0x00922328]
    c.edx = R32(c.eax);  // 004FC871 mov edx, [eax]
    W32(c.esp + 0x68u, c.edx);  // 004FC873 mov [esp+0x68], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FC877 mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.ecx);  // 004FC87A mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FC87E mov edx, [eax+0x08]
    c.esp = c.esp + 0x1Cu;  // 004FC881 add esp, 0x1C
    c.ecx = c.esp + 0x28u;  // 004FC884 lea ecx, [esp+0x28]
    W32(c.esp + 0x54u, c.edx);  // 004FC888 mov [esp+0x54], edx
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 004FC88C mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x004FC898);  // 004FC893 call 0x0011D640
    Push(c, 0x800940u);  // 004FC898 push 0x800940
    c.ecx = c.esp + 0x20u;  // 004FC89D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004FC8A6);  // 004FC8A1 call 0x0011EB50
    Push(c, 0x7FF18Cu);  // 004FC8A6 push 0x7FF18C
    c.ecx = c.esp + 0x1Cu;  // 004FC8AB lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t(0x5u));  // 004FC8AF mov byte ptr [esp+0x88], 0x05
    CallAt(c, 0x0011EB50, 0x004FC8BC);  // 004FC8B7 call 0x0011EB50
    Push(c, c.ebp);  // 004FC8BC push ebp
    c.eax = c.esp + 0x30u;  // 004FC8BD lea eax, [esp+0x30]
    Push(c, 0x800938u);  // 004FC8C1 push 0x800938
    Push(c, c.eax);  // 004FC8C6 push eax
    W8(c.esp + 0x90u, uint8_t(0x6u));  // 004FC8C7 mov byte ptr [esp+0x90], 0x06
    CallAt(c, 0x0011A7D0, 0x004FC8D4);  // 004FC8CF call 0x0011A7D0
    c.ecx = R32(0x921DBCu);  // 004FC8D4 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x844u);  // 004FC8DA mov ecx, [ecx+0x844]
    Push(c, c.ecx);  // 004FC8E0 push ecx
    c.edx = c.esp + 0x5Cu;  // 004FC8E1 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 004FC8E5 push edx
    c.ecx = c.esp + 0x6Cu;  // 004FC8E6 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 004FC8EA push ecx
    c.edx = c.esp + 0x34u;  // 004FC8EB lea edx, [esp+0x34]
    Push(c, c.edx);  // 004FC8EF push edx
    Push(c, c.eax);  // 004FC8F0 push eax
    c.eax = c.esp + 0x38u;  // 004FC8F1 lea eax, [esp+0x38]
    Push(c, c.eax);  // 004FC8F5 push eax
    W8(c.esp + 0xA8u, uint8_t(0x7u));  // 004FC8F6 mov byte ptr [esp+0xA8], 0x07
    CallAt(c, R32(0x9222FCu), 0x004FC904);  // 004FC8FE call [0x009222FC]
    c.esi = c.eax;  // 004FC904 mov esi, eax
    c.esp = c.esp + 0x24u;  // 004FC906 add esp, 0x24
    c.ecx = c.esp + 0x2Cu;  // 004FC909 lea ecx, [esp+0x2C]
    W32(c.esp + 0x34u, c.esi);  // 004FC90D mov [esp+0x34], esi
    W8(c.esp + 0x84u, uint8_t(0x6u));  // 004FC911 mov byte ptr [esp+0x84], 0x06
    CallAt(c, 0x0011D640, 0x004FC91E);  // 004FC919 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004FC91E lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t(0x5u));  // 004FC922 mov byte ptr [esp+0x84], 0x05
    CallAt(c, 0x0011D640, 0x004FC92F);  // 004FC92A call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004FC92F lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 004FC933 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x004FC93F);  // 004FC93A call 0x0011D640
    Push(c, 0x8367C8u);  // 004FC93F push 0x8367C8
    c.ecx = c.esp + 0x18u;  // 004FC944 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004FC948 push ecx
    c.edx = c.esp + 0x38u;  // 004FC949 lea edx, [esp+0x38]
    Push(c, c.edx);  // 004FC94D push edx
    CallAt(c, 0x0011EEC0, 0x004FC953);  // 004FC94E call 0x0011EEC0
    Push(c, c.eax);  // 004FC953 push eax
    c.eax = c.esp + 0x58u;  // 004FC954 lea eax, [esp+0x58]
    Push(c, c.eax);  // 004FC958 push eax
    W8(c.esp + 0x98u, uint8_t(0x8u));  // 004FC959 mov byte ptr [esp+0x98], 0x08
    CallAt(c, 0x0011D8B0, 0x004FC966);  // 004FC961 call 0x0011D8B0
    c.eax = R32(c.eax);  // 004FC966 mov eax, [eax]
    Push(c, c.eax);  // 004FC968 push eax
    CallAt(c, R32(0x92232Cu), 0x004FC96F);  // 004FC969 call [0x0092232C]
    c.esp = c.esp + 0x18u;  // 004FC96F add esp, 0x18
    ua = c.eax;
    c.ecx = c.esp + 0x30u;  // 004FC974 lea ecx, [esp+0x30]
    W8(c.esp + 0x13u, uint8_t((int32_t(ua) < 0) ? 1u : 0u));  // 004FC978 setl byte ptr [esp+0x13]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 004FC97D mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x004FC989);  // 004FC984 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 004FC989 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 004FC98F jz 0x004FCA63
        Push(c, c.esi);  // 004FC995 push esi
        CallAt(c, R32(0x9228B0u), 0x004FC99C);  // 004FC996 call [0x009228B0]
        c.esp = c.esp + 0x4u;  // 004FC99C add esp, 0x04
        c.ecx = c.esp + 0x3Cu;  // 004FC99F lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 004FC9A3 push ecx
        c.ecx = c.esp + 0x38u;  // 004FC9A4 lea ecx, [esp+0x38]
        CallAt(c, 0x00119DE0, 0x004FC9AD);  // 004FC9A8 call 0x00119DE0
        Push(c, 0x800180u);  // 004FC9AD push 0x800180
        Push(c, c.eax);  // 004FC9B2 push eax
        c.edx = c.esp + 0x40u;  // 004FC9B3 lea edx, [esp+0x40]
        Push(c, c.edx);  // 004FC9B7 push edx
        W8(c.esp + 0x90u, uint8_t(0x9u));  // 004FC9B8 mov byte ptr [esp+0x90], 0x09
        CallAt(c, 0x0011EEC0, 0x004FC9C5);  // 004FC9C0 call 0x0011EEC0
        c.esp = c.esp + 0xCu;  // 004FC9C5 add esp, 0x0C
        Push(c, c.eax);  // 004FC9C8 push eax
        Push(c, c.ecx);  // 004FC9C9 push ecx
        c.eax = c.esp;  // 004FC9CA mov eax, esp
        W8(c.esp + 0x8Cu, uint8_t(0xAu));  // 004FC9CC mov byte ptr [esp+0x8C], 0x0A
        W32(c.esp + 0x3Cu, c.esp);  // 004FC9D4 mov [esp+0x3C], esp
        W32(c.eax, c.esi);  // 004FC9D8 mov [eax], esi
        CallAt(c, 0x0012CF80, 0x004FC9DF);  // 004FC9DA call 0x0012CF80
        c.esp = c.esp + 0x4u;  // 004FC9DF add esp, 0x04
        c.ecx = c.eax;  // 004FC9E2 mov ecx, eax
        CallAt(c, 0x0011D600, 0x004FC9E9);  // 004FC9E4 call 0x0011D600
        c.ecx = c.esp + 0x38u;  // 004FC9E9 lea ecx, [esp+0x38]
        W8(c.esp + 0x84u, uint8_t(0x9u));  // 004FC9ED mov byte ptr [esp+0x84], 0x09
        CallAt(c, 0x0011D640, 0x004FC9FA);  // 004FC9F5 call 0x0011D640
        c.ecx = c.esp + 0x3Cu;  // 004FC9FA lea ecx, [esp+0x3C]
        W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 004FC9FE mov byte ptr [esp+0x84], bl
        CallAt(c, 0x0011D640, 0x004FCA0A);  // 004FCA05 call 0x0011D640
        Push(c, 0x7FFDD0u);  // 004FCA0A push 0x7FFDD0
        Push(c, c.ecx);  // 004FCA0F push ecx
        c.eax = c.esp;  // 004FCA10 mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 004FCA12 mov [esp+0x3C], esp
        W32(c.eax, c.esi);  // 004FCA16 mov [eax], esi
        CallAt(c, 0x0012BC60, 0x004FCA1D);  // 004FCA18 call 0x0012BC60
        c.esp = c.esp + 0x4u;  // 004FCA1D add esp, 0x04
        c.ecx = c.eax;  // 004FCA20 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x004FCA27);  // 004FCA22 call 0x0011DD20
        Push(c, c.ecx);  // 004FCA27 push ecx
        c.eax = c.esp;  // 004FCA28 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 004FCA2A mov [esp+0x38], esp
        W32(c.eax, c.esi);  // 004FCA2E mov [eax], esi
        CallAt(c, 0x0012CF80, 0x004FCA35);  // 004FCA30 call 0x0012CF80
        Push(c, 0x0u);  // 004FCA35 push 0x00
        Push(c, c.eax);  // 004FCA37 push eax
        Push(c, c.esi);  // 004FCA38 push esi
        CallAt(c, R32(0x922548u), 0x004FCA3F);  // 004FCA39 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 004FCA3F add esp, 0x0C
        c.eax = c.esp;  // 004FCA42 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 004FCA44 mov [esp+0x38], esp
        W32(c.eax, c.esi);  // 004FCA48 mov [eax], esi
        CallAt(c, 0x0012BC60, 0x004FCA4F);  // 004FCA4A call 0x0012BC60
        Push(c, 0x0u);  // 004FCA4F push 0x00
        Push(c, 0x0u);  // 004FCA51 push 0x00
        Push(c, 0x2C5B1495u);  // 004FCA53 push 0x2C5B1495
        Push(c, c.eax);  // 004FCA58 push eax
        Push(c, c.esi);  // 004FCA59 push esi
        CallAt(c, R32(0x9221DCu), 0x004FCA60);  // 004FCA5A call [0x009221DC]
        c.esp = c.esp + 0x18u;  // 004FCA60 add esp, 0x18
    }
    c.ecx = R32(0x921DBCu);  // 004FCA63 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x968u);  // 004FCA69 mov eax, [ecx+0x968]
    c.ecx = c.ecx + 0x960u;  // 004FCA6F add ecx, 0x960
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x34u, c.ecx);  // 004FCA77 mov [esp+0x34], ecx
    if (ua < ub) {  // 004FCA7B jnb 0x004FCA84
        c.eax = R32(c.ecx);  // 004FCA7D mov eax, [ecx]
        c.edi = c.eax + c.edi * 4;  // 004FCA7F lea edi, [eax+edi*4]
        goto loc_004FCA97;  // 004FCA82 jmp 0x004FCA97
    }
    c.edx = c.edi + 0x4u;  // 004FCA84 lea edx, [edi+0x04]
    Push(c, c.edx);  // 004FCA87 push edx
    Push(c, c.ebp);  // 004FCA88 push ebp
    CallAt(c, 0x00015A90, 0x004FCA8E);  // 004FCA89 call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 004FCA8E mov eax, [esp+0x34]
    c.ecx = R32(c.eax);  // 004FCA92 mov ecx, [eax]
    c.edi = c.ecx + c.edi * 4;  // 004FCA94 lea edi, [ecx+edi*4]
loc_004FCA97:
    c.ecx = c.esp + 0x14u;  // 004FCA97 lea ecx, [esp+0x14]
    W32(c.edi, c.esi);  // 004FCA9B mov [edi], esi
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 004FCA9D mov dword ptr [esp+0x84], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FCAAD);  // 004FCAA8 call 0x0011D640
    c.edi = c.ebp;  // 004FCAAD mov edi, ebp
    if (int32_t(c.edi) < int32_t(0x4u)) goto loc_004FC770;  // 004FCAB2 jl 0x004FC770
    c.ecx = R32(c.esp + 0x7Cu);  // 004FCAB8 mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 004FCABC pop edi
    c.esi = Pop(c);  // 004FCABD pop esi
    c.ebp = Pop(c);  // 004FCABE pop ebp
    W32(c.fs_base, c.ecx);  // 004FCABF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FCAC6 pop ebx
    c.esp = c.esp + 0x78u;  // 004FCAC7 add esp, 0x78
    return Ret(c);  // 004FCACA ret
}

// BroLvl_kasspass_SpawnEvent5Panzers_Sdkfz (004FCE46): a piece of BroLvl_kasserine_pass_SpawnEvent5Panzers (+0x376); the Sdkfz222_kpass part of BroLvl_kasserine_pass_SpawnEvent5Panzers; the texts targetname, Sdkfz222_kpass, sdk, v_Sdkfz222_desert, _d1, smk_thick_plume_medium_black_a; calls ScriptString_FromText, ScrHandle_GetString2AE8, ScriptString_Release, ScrHandle_GetString2B28, ScriptString_ConcatText, ScrField_Slot_D6EAFAD9, ScriptString_Assign, ScrField_Slot_CC2BACA1, ScriptString_SetText; the script interface's 0x9221D0, 0x922AF8, 0x922AF0, 0x9222FC, 0x9228B0, 0x922548; a loop
void BroLvl_kasspass_SpawnEvent5Panzers_Sdkfz(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 004FCE46 lea esp, [esp]
    c.ecx = c.ecx;  // 004FCE4D lea ecx, [ecx]
loc_004FCE50:
    Push(c, 0x82DDA8u);  // 004FCE50 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004FCE55 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004FCE5E);  // 004FCE59 call 0x0011EB50
    c.eax = c.esp + 0x34u;  // 004FCE5E lea eax, [esp+0x34]
    Push(c, c.eax);  // 004FCE62 push eax
    c.ecx = c.esp + 0x14u;  // 004FCE63 lea ecx, [esp+0x14]
    W32(c.esp + 0x84u, 0xCu);  // 004FCE67 mov dword ptr [esp+0x84], 0x0C
    CallAt(c, 0x00119BE0, 0x004FCE77);  // 004FCE72 call 0x00119BE0
    Push(c, 0x0u);  // 004FCE77 push 0x00
    Push(c, 0x0u);  // 004FCE79 push 0x00
    c.ecx = c.esp + 0x20u;  // 004FCE7B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004FCE7F push ecx
    Push(c, c.eax);  // 004FCE80 push eax
    W8(c.esp + 0x90u, uint8_t(0xDu));  // 004FCE81 mov byte ptr [esp+0x90], 0x0D
    CallAt(c, R32(0x9221D0u), 0x004FCE8F);  // 004FCE89 call [0x009221D0]
    c.esi = c.eax;  // 004FCE8F mov esi, eax
    c.esp = c.esp + 0x10u;  // 004FCE91 add esp, 0x10
    c.ecx = c.esp + 0x34u;  // 004FCE94 lea ecx, [esp+0x34]
    W32(c.esp + 0x10u, c.esi);  // 004FCE98 mov [esp+0x10], esi
    W8(c.esp + 0x80u, uint8_t(0xCu));  // 004FCE9C mov byte ptr [esp+0x80], 0x0C
    CallAt(c, 0x0011D640, 0x004FCEA9);  // 004FCEA4 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004FCEA9 lea ecx, [esp+0x18]
    W32(c.esp + 0x80u, c.ebp);  // 004FCEAD mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x004FCEB9);  // 004FCEB4 call 0x0011D640
    c.edx = c.esp + 0x14u;  // 004FCEB9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004FCEBD push edx
    c.ecx = c.esp + 0x14u;  // 004FCEBE lea ecx, [esp+0x14]
    CallAt(c, 0x00119BE0, 0x004FCEC7);  // 004FCEC2 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 004FCECA lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004FCECE setnz bl
    CallAt(c, 0x0011D640, 0x004FCED6);  // 004FCED1 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_004FCE50;  // 004FCED8 jnz 0x004FCE50
    Push(c, 0x80096Cu);  // 004FCEDE push 0x80096C
    c.ecx = c.esp + 0x14u;  // 004FCEE3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004FCEEC);  // 004FCEE7 call 0x0011EB50
    Push(c, 0x800968u);  // 004FCEEC push 0x800968
    c.ecx = c.esp + 0x18u;  // 004FCEF1 lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, 0xEu);  // 004FCEF5 mov dword ptr [esp+0x84], 0x0E
    CallAt(c, 0x0011EB50, 0x004FCF05);  // 004FCF00 call 0x0011EB50
    SetLow8(c.ebx, 0xFu);  // 004FCF05 mov bl, 0x0F
    Push(c, 0x800954u);  // 004FCF07 push 0x800954
    c.ecx = c.esp + 0x1Cu;  // 004FCF0C lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 004FCF10 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011EB50, 0x004FCF1C);  // 004FCF17 call 0x0011EB50
    c.eax = c.esp + 0x6Cu;  // 004FCF1C lea eax, [esp+0x6C]
    Push(c, c.esi);  // 004FCF20 push esi
    Push(c, c.eax);  // 004FCF21 push eax
    W8(c.esp + 0x88u, uint8_t(0x10u));  // 004FCF22 mov byte ptr [esp+0x88], 0x10
    CallAt(c, R32(0x922AF8u), 0x004FCF30);  // 004FCF2A call [0x00922AF8]
    c.ecx = R32(c.eax);  // 004FCF30 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 004FCF32 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FCF36 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 004FCF39 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 004FCF3D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x68u;  // 004FCF40 lea ecx, [esp+0x68]
    Push(c, c.esi);  // 004FCF44 push esi
    Push(c, c.ecx);  // 004FCF45 push ecx
    W32(c.esp + 0x6Cu, c.eax);  // 004FCF46 mov [esp+0x6C], eax
    CallAt(c, R32(0x922AF0u), 0x004FCF50);  // 004FCF4A call [0x00922AF0]
    c.edx = R32(c.eax);  // 004FCF50 mov edx, [eax]
    W32(c.esp + 0x58u, c.edx);  // 004FCF52 mov [esp+0x58], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FCF56 mov ecx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 004FCF59 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FCF5D mov edx, [eax+0x08]
    c.eax = R32(0x921DBCu);  // 004FCF60 mov eax, [0x00921DBC]
    W32(c.esp + 0x60u, c.edx);  // 004FCF65 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x844u);  // 004FCF69 mov eax, [eax+0x844]
    Push(c, c.eax);  // 004FCF6F push eax
    c.ecx = c.esp + 0x68u;  // 004FCF70 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 004FCF74 push ecx
    c.edx = c.esp + 0x60u;  // 004FCF75 lea edx, [esp+0x60]
    Push(c, c.edx);  // 004FCF79 push edx
    c.eax = c.esp + 0x2Cu;  // 004FCF7A lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004FCF7E push eax
    c.ecx = c.esp + 0x34u;  // 004FCF7F lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004FCF83 push ecx
    c.edx = c.esp + 0x3Cu;  // 004FCF84 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004FCF88 push edx
    CallAt(c, R32(0x9222FCu), 0x004FCF8F);  // 004FCF89 call [0x009222FC]
    c.esi = c.eax;  // 004FCF8F mov esi, eax
    c.esp = c.esp + 0x28u;  // 004FCF91 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 004FCF94 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.esi);  // 004FCF98 mov [esp+0x34], esi
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FCF9C mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x004FCFA8);  // 004FCFA3 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004FCFA8 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t(0xEu));  // 004FCFAC mov byte ptr [esp+0x80], 0x0E
    CallAt(c, 0x0011D640, 0x004FCFB9);  // 004FCFB4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004FCFB9 lea ecx, [esp+0x10]
    W32(c.esp + 0x80u, c.ebp);  // 004FCFBD mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x004FCFC9);  // 004FCFC4 call 0x0011D640
    Push(c, c.esi);  // 004FCFC9 push esi
    CallAt(c, R32(0x9228B0u), 0x004FCFD0);  // 004FCFCA call [0x009228B0]
    c.esp = c.esp + 0x4u;  // 004FCFD0 add esp, 0x04
    c.eax = c.esp + 0x3Cu;  // 004FCFD3 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 004FCFD7 push eax
    c.ecx = c.esp + 0x38u;  // 004FCFD8 lea ecx, [esp+0x38]
    CallAt(c, 0x00119DE0, 0x004FCFE1);  // 004FCFDC call 0x00119DE0
    Push(c, 0x800180u);  // 004FCFE1 push 0x800180
    Push(c, c.eax);  // 004FCFE6 push eax
    c.ecx = c.esp + 0x40u;  // 004FCFE7 lea ecx, [esp+0x40]
    c.ebx = 0x11u;  // 004FCFEB mov ebx, 0x11
    Push(c, c.ecx);  // 004FCFF0 push ecx
    W32(c.esp + 0x8Cu, c.ebx);  // 004FCFF1 mov [esp+0x8C], ebx
    CallAt(c, 0x0011EEC0, 0x004FCFFD);  // 004FCFF8 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 004FCFFD add esp, 0x0C
    W8(c.esp + 0x80u, uint8_t(0x12u));  // 004FD000 mov byte ptr [esp+0x80], 0x12
    Push(c, c.eax);  // 004FD008 push eax
    Push(c, c.ecx);  // 004FD009 push ecx
    c.eax = c.esp;  // 004FD00A mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004FD00C mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 004FD010 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004FD017);  // 004FD012 call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 004FD017 add esp, 0x04
    c.ecx = c.eax;  // 004FD01A mov ecx, eax
    CallAt(c, 0x0011D600, 0x004FD021);  // 004FD01C call 0x0011D600
    c.ecx = c.esp + 0x38u;  // 004FD021 lea ecx, [esp+0x38]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FD025 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x004FD031);  // 004FD02C call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 004FD031 lea ecx, [esp+0x3C]
    W32(c.esp + 0x80u, c.ebp);  // 004FD035 mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x004FD041);  // 004FD03C call 0x0011D640
    Push(c, 0x7FFDD0u);  // 004FD041 push 0x7FFDD0
    Push(c, c.ecx);  // 004FD046 push ecx
    c.eax = c.esp;  // 004FD047 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004FD049 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 004FD04D mov [eax], esi
    CallAt(c, 0x0012BC60, 0x004FD054);  // 004FD04F call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 004FD054 add esp, 0x04
    c.ecx = c.eax;  // 004FD057 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004FD05E);  // 004FD059 call 0x0011DD20
    Push(c, c.ecx);  // 004FD05E push ecx
    c.eax = c.esp;  // 004FD05F mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 004FD061 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 004FD065 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004FD06C);  // 004FD067 call 0x0012CF80
    Push(c, 0x0u);  // 004FD06C push 0x00
    Push(c, c.eax);  // 004FD06E push eax
    Push(c, c.esi);  // 004FD06F push esi
    CallAt(c, R32(0x922548u), 0x004FD076);  // 004FD070 call [0x00922548]
    c.ecx = R32(c.esp + 0x88u);  // 004FD076 mov ecx, [esp+0x88]
    c.esp = c.esp + 0x10u;  // 004FD07D add esp, 0x10
    c.edi = Pop(c);  // 004FD080 pop edi
    c.esi = Pop(c);  // 004FD081 pop esi
    c.ebp = Pop(c);  // 004FD082 pop ebp
    W32(c.fs_base, c.ecx);  // 004FD083 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FD08A pop ebx
    c.esp = c.esp + 0x74u;  // 004FD08B add esp, 0x74
    return Ret(c);  // 004FD08E ret
}

// BroLvl_kasserine_pass_SaveEngineers (004FD4A0): the texts engineer_, _health, _origin, _angles; calls ScriptString_FromRep, ScrString_AppendInt, ScriptString_Assign, ScriptString_Release, ScriptString_ConcatText, Scr_HashScriptString, DynArray_Resize; the script interface's 0x922210, 0x922B90, 0x922338, 0x922B20, 0x922334, 0x922BA0; a loop; an SEH frame
void BroLvl_kasserine_pass_SaveEngineers(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004FD4A0 push 0xFFFFFFFF
    Push(c, 0x346D72u);  // 004FD4A2 push 0x346D72
    c.eax = R32(c.fs_base);  // 004FD4A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FD4AD push eax
    W32(c.fs_base, c.esp);  // 004FD4AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 004FD4B5 sub esp, 0x58
    Push(c, c.esi);  // 004FD4B8 push esi
    c.esi = 0u;  // 004FD4B9 xor esi, esi
    Push(c, c.esi);  // 004FD4BB push esi
    c.ecx = c.esp + 0x8u;  // 004FD4BC lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x004FD4C5);  // 004FD4C0 call 0x0011D5D0
    c.eax = R32(0x921DBCu);  // 004FD4C5 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x868u);  // 004FD4CA mov eax, [eax+0x868]
    c.ecx = 0u;  // 004FD4D0 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 004FD4D4 setnle cl
    W32(c.esp + 0x64u, c.esi);  // 004FD4D7 mov [esp+0x64], esi
    c.eax = c.ecx;  // 004FD4DB mov eax, ecx
    if (c.eax == c.esi) goto loc_004FD742;  // 004FD4DF jz 0x004FD742
    Push(c, c.ebx);  // 004FD4E5 push ebx
    Push(c, c.ebp);  // 004FD4E6 push ebp
    Push(c, c.edi);  // 004FD4E7 push edi
    goto loc_004FD4F0;  // 004FD4E8 jmp 0x004FD4F0
loc_004FD4F0:
    Push(c, c.esi);  // 004FD4F0 push esi
    c.edx = c.esp + 0x18u;  // 004FD4F1 lea edx, [esp+0x18]
    Push(c, 0x8009D4u);  // 004FD4F5 push 0x8009D4
    Push(c, c.edx);  // 004FD4FA push edx
    CallAt(c, 0x0011A7D0, 0x004FD500);  // 004FD4FB call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 004FD500 add esp, 0x0C
    Push(c, c.eax);  // 004FD503 push eax
    c.ecx = c.esp + 0x14u;  // 004FD504 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 004FD508 mov byte ptr [esp+0x74], 0x01
    CallAt(c, 0x0011D600, 0x004FD512);  // 004FD50D call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 004FD512 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 004FD516 mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x004FD520);  // 004FD51B call 0x0011D640
    Push(c, 0x8009CCu);  // 004FD520 push 0x8009CC
    c.eax = c.esp + 0x14u;  // 004FD525 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004FD529 push eax
    c.ecx = c.esp + 0x20u;  // 004FD52A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004FD52E push ecx
    CallAt(c, 0x0011EEC0, 0x004FD534);  // 004FD52F call 0x0011EEC0
    Push(c, c.eax);  // 004FD534 push eax
    c.edx = c.esp + 0x3Cu;  // 004FD535 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004FD539 push edx
    W8(c.esp + 0x84u, uint8_t(0x2u));  // 004FD53A mov byte ptr [esp+0x84], 0x02
    CallAt(c, 0x0011D8B0, 0x004FD547);  // 004FD542 call 0x0011D8B0
    c.ebx = R32(c.eax);  // 004FD547 mov ebx, [eax]
    c.esp = c.esp + 0x14u;  // 004FD549 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004FD54C lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 004FD550 mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x004FD55A);  // 004FD555 call 0x0011D640
    Push(c, 0x8009C4u);  // 004FD55A push 0x8009C4
    c.eax = c.esp + 0x14u;  // 004FD55F lea eax, [esp+0x14]
    Push(c, c.eax);  // 004FD563 push eax
    c.ecx = c.esp + 0x24u;  // 004FD564 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004FD568 push ecx
    CallAt(c, 0x0011EEC0, 0x004FD56E);  // 004FD569 call 0x0011EEC0
    Push(c, c.eax);  // 004FD56E push eax
    c.edx = c.esp + 0x40u;  // 004FD56F lea edx, [esp+0x40]
    Push(c, c.edx);  // 004FD573 push edx
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 004FD574 mov byte ptr [esp+0x84], 0x03
    CallAt(c, 0x0011D8B0, 0x004FD581);  // 004FD57C call 0x0011D8B0
    c.eax = R32(c.eax);  // 004FD581 mov eax, [eax]
    c.esp = c.esp + 0x14u;  // 004FD583 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004FD586 lea ecx, [esp+0x1C]
    W32(c.esp + 0x24u, c.eax);  // 004FD58A mov [esp+0x24], eax
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 004FD58E mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x004FD598);  // 004FD593 call 0x0011D640
    Push(c, 0x8009BCu);  // 004FD598 push 0x8009BC
    c.ecx = c.esp + 0x14u;  // 004FD59D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004FD5A1 push ecx
    c.edx = c.esp + 0x28u;  // 004FD5A2 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004FD5A6 push edx
    CallAt(c, 0x0011EEC0, 0x004FD5AC);  // 004FD5A7 call 0x0011EEC0
    Push(c, c.eax);  // 004FD5AC push eax
    c.eax = c.esp + 0x44u;  // 004FD5AD lea eax, [esp+0x44]
    Push(c, c.eax);  // 004FD5B1 push eax
    W8(c.esp + 0x84u, uint8_t(0x4u));  // 004FD5B2 mov byte ptr [esp+0x84], 0x04
    CallAt(c, 0x0011D8B0, 0x004FD5BF);  // 004FD5BA call 0x0011D8B0
    c.ecx = R32(c.eax);  // 004FD5BF mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 004FD5C1 mov [esp+0x3C], ecx
    c.esp = c.esp + 0x14u;  // 004FD5C5 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 004FD5C8 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 004FD5CC mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x004FD5D6);  // 004FD5D1 call 0x0011D640
    c.edi = R32(0x921DBCu);  // 004FD5D6 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 004FD5DC mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 004FD5E2 add edi, 0x860
    if (c.esi >= c.eax) {  // 004FD5EA jb 0x004FD5FB
        c.edx = c.esi + 0x4u;  // 004FD5EC lea edx, [esi+0x04]
        Push(c, c.edx);  // 004FD5EF push edx
        c.eax = c.esi + 0x1u;  // 004FD5F0 lea eax, [esi+0x01]
        Push(c, c.eax);  // 004FD5F3 push eax
        c.ecx = c.edi;  // 004FD5F4 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004FD5FB);  // 004FD5F6 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004FD5FB mov edi, [edi]
    c.ebp = c.esi * 4;  // 004FD5FD lea ebp, [esi*4]
    c.edi = c.edi + c.ebp;  // 004FD604 add edi, ebp
    c.edi = R32(c.edi);  // 004FD606 mov edi, [edi]
    Push(c, c.edi);  // 004FD608 push edi
    CallAt(c, R32(0x922210u), 0x004FD60F);  // 004FD609 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004FD60F add esp, 0x04
    if (c.eax != 0) {  // 004FD614 jz 0x004FD716
        c.edi = R32(0x921DBCu);  // 004FD61A mov edi, [0x00921DBC]
        c.eax = R32(c.edi + 0x868u);  // 004FD620 mov eax, [edi+0x868]
        c.edi = c.edi + 0x860u;  // 004FD626 add edi, 0x860
        if (c.esi >= c.eax) {  // 004FD62E jb 0x004FD63F
            c.ecx = c.esi + 0x4u;  // 004FD630 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 004FD633 push ecx
            c.edx = c.esi + 0x1u;  // 004FD634 lea edx, [esi+0x01]
            Push(c, c.edx);  // 004FD637 push edx
            c.ecx = c.edi;  // 004FD638 mov ecx, edi
            CallAt(c, 0x00015A90, 0x004FD63F);  // 004FD63A call 0x00015A90
        }
        c.eax = R32(c.edi);  // 004FD63F mov eax, [edi]
        c.eax = c.eax + c.ebp;  // 004FD641 add eax, ebp
        c.eax = R32(c.eax);  // 004FD643 mov eax, [eax]
        Push(c, c.eax);  // 004FD645 push eax
        CallAt(c, R32(0x922B90u), 0x004FD64C);  // 004FD646 call [0x00922B90]
        Push(c, c.eax);  // 004FD64C push eax
        Push(c, c.ebx);  // 004FD64D push ebx
        CallAt(c, R32(0x922338u), 0x004FD654);  // 004FD64E call [0x00922338]
        c.edi = R32(0x921DBCu);  // 004FD654 mov edi, [0x00921DBC]
        c.eax = R32(c.edi + 0x868u);  // 004FD65A mov eax, [edi+0x868]
        c.edi = c.edi + 0x860u;  // 004FD660 add edi, 0x860
        c.esp = c.esp + 0xCu;  // 004FD666 add esp, 0x0C
        if (c.esi >= c.eax) {  // 004FD66B jb 0x004FD67C
            c.ecx = c.esi + 0x4u;  // 004FD66D lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 004FD670 push ecx
            c.edx = c.esi + 0x1u;  // 004FD671 lea edx, [esi+0x01]
            Push(c, c.edx);  // 004FD674 push edx
            c.ecx = c.edi;  // 004FD675 mov ecx, edi
            CallAt(c, 0x00015A90, 0x004FD67C);  // 004FD677 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 004FD67C mov eax, [edi]
        c.eax = c.eax + c.ebp;  // 004FD67E add eax, ebp
        c.eax = R32(c.eax);  // 004FD680 mov eax, [eax]
        Push(c, c.eax);  // 004FD682 push eax
        c.ecx = c.esp + 0x54u;  // 004FD683 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 004FD687 push ecx
        CallAt(c, R32(0x922B20u), 0x004FD68E);  // 004FD688 call [0x00922B20]
        c.edx = R32(c.eax);  // 004FD68E mov edx, [eax]
        W32(c.esp + 0x40u, c.edx);  // 004FD690 mov [esp+0x40], edx
        c.ecx = R32(c.eax + 0x4u);  // 004FD694 mov ecx, [eax+0x04]
        W32(c.esp + 0x44u, c.ecx);  // 004FD697 mov [esp+0x44], ecx
        c.edx = R32(c.eax + 0x8u);  // 004FD69B mov edx, [eax+0x08]
        c.ecx = R32(c.esp + 0x2Cu);  // 004FD69E mov ecx, [esp+0x2C]
        c.eax = c.esp + 0x40u;  // 004FD6A2 lea eax, [esp+0x40]
        Push(c, c.eax);  // 004FD6A6 push eax
        Push(c, c.ecx);  // 004FD6A7 push ecx
        W32(c.esp + 0x50u, c.edx);  // 004FD6A8 mov [esp+0x50], edx
        CallAt(c, R32(0x922334u), 0x004FD6B2);  // 004FD6AC call [0x00922334]
        c.edi = R32(0x921DBCu);  // 004FD6B2 mov edi, [0x00921DBC]
        c.eax = R32(c.edi + 0x868u);  // 004FD6B8 mov eax, [edi+0x868]
        c.edi = c.edi + 0x860u;  // 004FD6BE add edi, 0x860
        c.esp = c.esp + 0x10u;  // 004FD6C4 add esp, 0x10
        if (c.esi >= c.eax) {  // 004FD6C9 jb 0x004FD6DA
            c.edx = c.esi + 0x4u;  // 004FD6CB lea edx, [esi+0x04]
            Push(c, c.edx);  // 004FD6CE push edx
            c.eax = c.esi + 0x1u;  // 004FD6CF lea eax, [esi+0x01]
            Push(c, c.eax);  // 004FD6D2 push eax
            c.ecx = c.edi;  // 004FD6D3 mov ecx, edi
            CallAt(c, 0x00015A90, 0x004FD6DA);  // 004FD6D5 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 004FD6DA mov eax, [edi]
        c.ecx = R32(c.eax + c.ebp * 1);  // 004FD6DC mov ecx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 004FD6DF add eax, ebp
        Push(c, c.ecx);  // 004FD6E1 push ecx
        c.edx = c.esp + 0x60u;  // 004FD6E2 lea edx, [esp+0x60]
        Push(c, c.edx);  // 004FD6E6 push edx
        CallAt(c, R32(0x922BA0u), 0x004FD6ED);  // 004FD6E7 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 004FD6ED mov ecx, [eax]
        W32(c.esp + 0x4Cu, c.ecx);  // 004FD6EF mov [esp+0x4C], ecx
        c.edx = R32(c.eax + 0x4u);  // 004FD6F3 mov edx, [eax+0x04]
        W32(c.esp + 0x50u, c.edx);  // 004FD6F6 mov [esp+0x50], edx
        c.edx = R32(c.esp + 0x30u);  // 004FD6FA mov edx, [esp+0x30]
        c.eax = R32(c.eax + 0x8u);  // 004FD6FE mov eax, [eax+0x08]
        c.ecx = c.esp + 0x4Cu;  // 004FD701 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 004FD705 push ecx
        Push(c, c.edx);  // 004FD706 push edx
        W32(c.esp + 0x5Cu, c.eax);  // 004FD707 mov [esp+0x5C], eax
        CallAt(c, R32(0x922334u), 0x004FD711);  // 004FD70B call [0x00922334]
        c.esp = c.esp + 0x10u;  // 004FD711 add esp, 0x10
        goto loc_004FD722;  // 004FD714 jmp 0x004FD722
    }
    Push(c, 0xFFFFFFFFu);  // 004FD716 push 0xFFFFFFFF
    Push(c, c.ebx);  // 004FD718 push ebx
    CallAt(c, R32(0x922338u), 0x004FD71F);  // 004FD719 call [0x00922338]
    c.esp = c.esp + 0x8u;  // 004FD71F add esp, 0x08
loc_004FD722:
    c.eax = R32(0x921DBCu);  // 004FD722 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x868u);  // 004FD727 mov eax, [eax+0x868]
    c.ecx = 0u;  // 004FD72D xor ecx, ecx
    c.esi = c.esi + 1u;  // 004FD72F inc esi
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004FD732 setl cl
    c.eax = c.ecx;  // 004FD735 mov eax, ecx
    if (c.eax != 0) goto loc_004FD4F0;  // 004FD739 jnz 0x004FD4F0
    c.edi = Pop(c);  // 004FD73F pop edi
    c.ebp = Pop(c);  // 004FD740 pop ebp
    c.ebx = Pop(c);  // 004FD741 pop ebx
loc_004FD742:
    c.ecx = c.esp + 0x4u;  // 004FD742 lea ecx, [esp+0x04]
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 004FD746 mov dword ptr [esp+0x64], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FD753);  // 004FD74E call 0x0011D640
    c.ecx = R32(c.esp + 0x5Cu);  // 004FD753 mov ecx, [esp+0x5C]
    c.esi = Pop(c);  // 004FD757 pop esi
    W32(c.fs_base, c.ecx);  // 004FD758 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x64u;  // 004FD75F add esp, 0x64
    return Ret(c);  // 004FD762 ret
}

// BroLvl_kasserine_pass_SaveEngineers_Loop (004FD4EA): a piece of BroLvl_kasserine_pass_SaveEngineers (+0x4A); the loop of BroLvl_kasserine_pass_SaveEngineers; the texts engineer_, _health, _origin, _angles; calls ScrString_AppendInt, ScriptString_Assign, ScriptString_Release, ScriptString_ConcatText, Scr_HashScriptString, DynArray_Resize; the script interface's 0x922210, 0x922B90, 0x922338, 0x922B20, 0x922334, 0x922BA0; a loop
void BroLvl_kasserine_pass_SaveEngineers_Loop(X86Context& c) {
    c.ebx = c.ebx;  // 004FD4EA lea ebx, [ebx]
loc_004FD4F0:
    Push(c, c.esi);  // 004FD4F0 push esi
    c.edx = c.esp + 0x18u;  // 004FD4F1 lea edx, [esp+0x18]
    Push(c, 0x8009D4u);  // 004FD4F5 push 0x8009D4
    Push(c, c.edx);  // 004FD4FA push edx
    CallAt(c, 0x0011A7D0, 0x004FD500);  // 004FD4FB call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 004FD500 add esp, 0x0C
    Push(c, c.eax);  // 004FD503 push eax
    c.ecx = c.esp + 0x14u;  // 004FD504 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 004FD508 mov byte ptr [esp+0x74], 0x01
    CallAt(c, 0x0011D600, 0x004FD512);  // 004FD50D call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 004FD512 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 004FD516 mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x004FD520);  // 004FD51B call 0x0011D640
    Push(c, 0x8009CCu);  // 004FD520 push 0x8009CC
    c.eax = c.esp + 0x14u;  // 004FD525 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004FD529 push eax
    c.ecx = c.esp + 0x20u;  // 004FD52A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004FD52E push ecx
    CallAt(c, 0x0011EEC0, 0x004FD534);  // 004FD52F call 0x0011EEC0
    Push(c, c.eax);  // 004FD534 push eax
    c.edx = c.esp + 0x3Cu;  // 004FD535 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004FD539 push edx
    W8(c.esp + 0x84u, uint8_t(0x2u));  // 004FD53A mov byte ptr [esp+0x84], 0x02
    CallAt(c, 0x0011D8B0, 0x004FD547);  // 004FD542 call 0x0011D8B0
    c.ebx = R32(c.eax);  // 004FD547 mov ebx, [eax]
    c.esp = c.esp + 0x14u;  // 004FD549 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004FD54C lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 004FD550 mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x004FD55A);  // 004FD555 call 0x0011D640
    Push(c, 0x8009C4u);  // 004FD55A push 0x8009C4
    c.eax = c.esp + 0x14u;  // 004FD55F lea eax, [esp+0x14]
    Push(c, c.eax);  // 004FD563 push eax
    c.ecx = c.esp + 0x24u;  // 004FD564 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004FD568 push ecx
    CallAt(c, 0x0011EEC0, 0x004FD56E);  // 004FD569 call 0x0011EEC0
    Push(c, c.eax);  // 004FD56E push eax
    c.edx = c.esp + 0x40u;  // 004FD56F lea edx, [esp+0x40]
    Push(c, c.edx);  // 004FD573 push edx
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 004FD574 mov byte ptr [esp+0x84], 0x03
    CallAt(c, 0x0011D8B0, 0x004FD581);  // 004FD57C call 0x0011D8B0
    c.eax = R32(c.eax);  // 004FD581 mov eax, [eax]
    c.esp = c.esp + 0x14u;  // 004FD583 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004FD586 lea ecx, [esp+0x1C]
    W32(c.esp + 0x24u, c.eax);  // 004FD58A mov [esp+0x24], eax
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 004FD58E mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x004FD598);  // 004FD593 call 0x0011D640
    Push(c, 0x8009BCu);  // 004FD598 push 0x8009BC
    c.ecx = c.esp + 0x14u;  // 004FD59D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004FD5A1 push ecx
    c.edx = c.esp + 0x28u;  // 004FD5A2 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004FD5A6 push edx
    CallAt(c, 0x0011EEC0, 0x004FD5AC);  // 004FD5A7 call 0x0011EEC0
    Push(c, c.eax);  // 004FD5AC push eax
    c.eax = c.esp + 0x44u;  // 004FD5AD lea eax, [esp+0x44]
    Push(c, c.eax);  // 004FD5B1 push eax
    W8(c.esp + 0x84u, uint8_t(0x4u));  // 004FD5B2 mov byte ptr [esp+0x84], 0x04
    CallAt(c, 0x0011D8B0, 0x004FD5BF);  // 004FD5BA call 0x0011D8B0
    c.ecx = R32(c.eax);  // 004FD5BF mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 004FD5C1 mov [esp+0x3C], ecx
    c.esp = c.esp + 0x14u;  // 004FD5C5 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 004FD5C8 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 004FD5CC mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x004FD5D6);  // 004FD5D1 call 0x0011D640
    c.edi = R32(0x921DBCu);  // 004FD5D6 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 004FD5DC mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 004FD5E2 add edi, 0x860
    if (c.esi >= c.eax) {  // 004FD5EA jb 0x004FD5FB
        c.edx = c.esi + 0x4u;  // 004FD5EC lea edx, [esi+0x04]
        Push(c, c.edx);  // 004FD5EF push edx
        c.eax = c.esi + 0x1u;  // 004FD5F0 lea eax, [esi+0x01]
        Push(c, c.eax);  // 004FD5F3 push eax
        c.ecx = c.edi;  // 004FD5F4 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004FD5FB);  // 004FD5F6 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004FD5FB mov edi, [edi]
    c.ebp = c.esi * 4;  // 004FD5FD lea ebp, [esi*4]
    c.edi = c.edi + c.ebp;  // 004FD604 add edi, ebp
    c.edi = R32(c.edi);  // 004FD606 mov edi, [edi]
    Push(c, c.edi);  // 004FD608 push edi
    CallAt(c, R32(0x922210u), 0x004FD60F);  // 004FD609 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004FD60F add esp, 0x04
    if (c.eax != 0) {  // 004FD614 jz 0x004FD716
        c.edi = R32(0x921DBCu);  // 004FD61A mov edi, [0x00921DBC]
        c.eax = R32(c.edi + 0x868u);  // 004FD620 mov eax, [edi+0x868]
        c.edi = c.edi + 0x860u;  // 004FD626 add edi, 0x860
        if (c.esi >= c.eax) {  // 004FD62E jb 0x004FD63F
            c.ecx = c.esi + 0x4u;  // 004FD630 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 004FD633 push ecx
            c.edx = c.esi + 0x1u;  // 004FD634 lea edx, [esi+0x01]
            Push(c, c.edx);  // 004FD637 push edx
            c.ecx = c.edi;  // 004FD638 mov ecx, edi
            CallAt(c, 0x00015A90, 0x004FD63F);  // 004FD63A call 0x00015A90
        }
        c.eax = R32(c.edi);  // 004FD63F mov eax, [edi]
        c.eax = c.eax + c.ebp;  // 004FD641 add eax, ebp
        c.eax = R32(c.eax);  // 004FD643 mov eax, [eax]
        Push(c, c.eax);  // 004FD645 push eax
        CallAt(c, R32(0x922B90u), 0x004FD64C);  // 004FD646 call [0x00922B90]
        Push(c, c.eax);  // 004FD64C push eax
        Push(c, c.ebx);  // 004FD64D push ebx
        CallAt(c, R32(0x922338u), 0x004FD654);  // 004FD64E call [0x00922338]
        c.edi = R32(0x921DBCu);  // 004FD654 mov edi, [0x00921DBC]
        c.eax = R32(c.edi + 0x868u);  // 004FD65A mov eax, [edi+0x868]
        c.edi = c.edi + 0x860u;  // 004FD660 add edi, 0x860
        c.esp = c.esp + 0xCu;  // 004FD666 add esp, 0x0C
        if (c.esi >= c.eax) {  // 004FD66B jb 0x004FD67C
            c.ecx = c.esi + 0x4u;  // 004FD66D lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 004FD670 push ecx
            c.edx = c.esi + 0x1u;  // 004FD671 lea edx, [esi+0x01]
            Push(c, c.edx);  // 004FD674 push edx
            c.ecx = c.edi;  // 004FD675 mov ecx, edi
            CallAt(c, 0x00015A90, 0x004FD67C);  // 004FD677 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 004FD67C mov eax, [edi]
        c.eax = c.eax + c.ebp;  // 004FD67E add eax, ebp
        c.eax = R32(c.eax);  // 004FD680 mov eax, [eax]
        Push(c, c.eax);  // 004FD682 push eax
        c.ecx = c.esp + 0x54u;  // 004FD683 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 004FD687 push ecx
        CallAt(c, R32(0x922B20u), 0x004FD68E);  // 004FD688 call [0x00922B20]
        c.edx = R32(c.eax);  // 004FD68E mov edx, [eax]
        W32(c.esp + 0x40u, c.edx);  // 004FD690 mov [esp+0x40], edx
        c.ecx = R32(c.eax + 0x4u);  // 004FD694 mov ecx, [eax+0x04]
        W32(c.esp + 0x44u, c.ecx);  // 004FD697 mov [esp+0x44], ecx
        c.edx = R32(c.eax + 0x8u);  // 004FD69B mov edx, [eax+0x08]
        c.ecx = R32(c.esp + 0x2Cu);  // 004FD69E mov ecx, [esp+0x2C]
        c.eax = c.esp + 0x40u;  // 004FD6A2 lea eax, [esp+0x40]
        Push(c, c.eax);  // 004FD6A6 push eax
        Push(c, c.ecx);  // 004FD6A7 push ecx
        W32(c.esp + 0x50u, c.edx);  // 004FD6A8 mov [esp+0x50], edx
        CallAt(c, R32(0x922334u), 0x004FD6B2);  // 004FD6AC call [0x00922334]
        c.edi = R32(0x921DBCu);  // 004FD6B2 mov edi, [0x00921DBC]
        c.eax = R32(c.edi + 0x868u);  // 004FD6B8 mov eax, [edi+0x868]
        c.edi = c.edi + 0x860u;  // 004FD6BE add edi, 0x860
        c.esp = c.esp + 0x10u;  // 004FD6C4 add esp, 0x10
        if (c.esi >= c.eax) {  // 004FD6C9 jb 0x004FD6DA
            c.edx = c.esi + 0x4u;  // 004FD6CB lea edx, [esi+0x04]
            Push(c, c.edx);  // 004FD6CE push edx
            c.eax = c.esi + 0x1u;  // 004FD6CF lea eax, [esi+0x01]
            Push(c, c.eax);  // 004FD6D2 push eax
            c.ecx = c.edi;  // 004FD6D3 mov ecx, edi
            CallAt(c, 0x00015A90, 0x004FD6DA);  // 004FD6D5 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 004FD6DA mov eax, [edi]
        c.ecx = R32(c.eax + c.ebp * 1);  // 004FD6DC mov ecx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 004FD6DF add eax, ebp
        Push(c, c.ecx);  // 004FD6E1 push ecx
        c.edx = c.esp + 0x60u;  // 004FD6E2 lea edx, [esp+0x60]
        Push(c, c.edx);  // 004FD6E6 push edx
        CallAt(c, R32(0x922BA0u), 0x004FD6ED);  // 004FD6E7 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 004FD6ED mov ecx, [eax]
        W32(c.esp + 0x4Cu, c.ecx);  // 004FD6EF mov [esp+0x4C], ecx
        c.edx = R32(c.eax + 0x4u);  // 004FD6F3 mov edx, [eax+0x04]
        W32(c.esp + 0x50u, c.edx);  // 004FD6F6 mov [esp+0x50], edx
        c.edx = R32(c.esp + 0x30u);  // 004FD6FA mov edx, [esp+0x30]
        c.eax = R32(c.eax + 0x8u);  // 004FD6FE mov eax, [eax+0x08]
        c.ecx = c.esp + 0x4Cu;  // 004FD701 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 004FD705 push ecx
        Push(c, c.edx);  // 004FD706 push edx
        W32(c.esp + 0x5Cu, c.eax);  // 004FD707 mov [esp+0x5C], eax
        CallAt(c, R32(0x922334u), 0x004FD711);  // 004FD70B call [0x00922334]
        c.esp = c.esp + 0x10u;  // 004FD711 add esp, 0x10
        goto loc_004FD722;  // 004FD714 jmp 0x004FD722
    }
    Push(c, 0xFFFFFFFFu);  // 004FD716 push 0xFFFFFFFF
    Push(c, c.ebx);  // 004FD718 push ebx
    CallAt(c, R32(0x922338u), 0x004FD71F);  // 004FD719 call [0x00922338]
    c.esp = c.esp + 0x8u;  // 004FD71F add esp, 0x08
loc_004FD722:
    c.eax = R32(0x921DBCu);  // 004FD722 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x868u);  // 004FD727 mov eax, [eax+0x868]
    c.ecx = 0u;  // 004FD72D xor ecx, ecx
    c.esi = c.esi + 1u;  // 004FD72F inc esi
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004FD732 setl cl
    c.eax = c.ecx;  // 004FD735 mov eax, ecx
    if (c.eax != 0) goto loc_004FD4F0;  // 004FD739 jnz 0x004FD4F0
    c.edi = Pop(c);  // 004FD73F pop edi
    c.ebp = Pop(c);  // 004FD740 pop ebp
    c.ebx = Pop(c);  // 004FD741 pop ebx
    c.ecx = c.esp + 0x4u;  // 004FD742 lea ecx, [esp+0x04]
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 004FD746 mov dword ptr [esp+0x64], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FD753);  // 004FD74E call 0x0011D640
    c.ecx = R32(c.esp + 0x5Cu);  // 004FD753 mov ecx, [esp+0x5C]
    c.esi = Pop(c);  // 004FD757 pop esi
    W32(c.fs_base, c.ecx);  // 004FD758 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x64u;  // 004FD75F add esp, 0x64
    return Ret(c);  // 004FD762 ret
}

// BroLvl_kasserine_pass_RestoreEngineers (004FD770): the texts engineer_, _health, _origin, _angles; calls ScriptString_FromRep, ScrString_AppendInt, ScriptString_Assign, ScriptString_Release, ScriptString_ConcatText, Scr_HashScriptString, DynArray_Resize; the script interface's 0x92232C, 0x922B90, 0x922558, 0x922B94, 0x922328, 0x9226F8; a loop; an SEH frame
void BroLvl_kasserine_pass_RestoreEngineers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004FD770 push 0xFFFFFFFF
    Push(c, 0x346DA4u);  // 004FD772 push 0x346DA4
    c.eax = R32(c.fs_base);  // 004FD777 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FD77D push eax
    W32(c.fs_base, c.esp);  // 004FD77E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 004FD785 sub esp, 0x60
    Push(c, c.esi);  // 004FD788 push esi
    c.esi = 0u;  // 004FD789 xor esi, esi
    Push(c, c.esi);  // 004FD78B push esi
    c.ecx = c.esp + 0x8u;  // 004FD78C lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x004FD795);  // 004FD790 call 0x0011D5D0
    c.eax = R32(0x921DBCu);  // 004FD795 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x868u);  // 004FD79A mov eax, [eax+0x868]
    c.ecx = 0u;  // 004FD7A0 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 004FD7A4 setnle cl
    W32(c.esp + 0x6Cu, c.esi);  // 004FD7A7 mov [esp+0x6C], esi
    c.eax = c.ecx;  // 004FD7AB mov eax, ecx
    if (c.eax == c.esi) goto loc_004FDA46;  // 004FD7AF jz 0x004FDA46
    Push(c, c.ebx);  // 004FD7B5 push ebx
    Push(c, c.ebp);  // 004FD7B6 push ebp
    Push(c, c.edi);  // 004FD7B7 push edi
    goto loc_004FD7C0;  // 004FD7B8 jmp 0x004FD7C0
loc_004FD7C0:
    Push(c, c.esi);  // 004FD7C0 push esi
    c.edx = c.esp + 0x18u;  // 004FD7C1 lea edx, [esp+0x18]
    Push(c, 0x8009D4u);  // 004FD7C5 push 0x8009D4
    Push(c, c.edx);  // 004FD7CA push edx
    CallAt(c, 0x0011A7D0, 0x004FD7D0);  // 004FD7CB call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 004FD7D0 add esp, 0x0C
    Push(c, c.eax);  // 004FD7D3 push eax
    c.ecx = c.esp + 0x14u;  // 004FD7D4 lea ecx, [esp+0x14]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 004FD7D8 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D600, 0x004FD7E2);  // 004FD7DD call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 004FD7E2 lea ecx, [esp+0x14]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 004FD7E6 mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x004FD7F0);  // 004FD7EB call 0x0011D640
    Push(c, 0x8009CCu);  // 004FD7F0 push 0x8009CC
    c.eax = c.esp + 0x14u;  // 004FD7F5 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004FD7F9 push eax
    c.ecx = c.esp + 0x20u;  // 004FD7FA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004FD7FE push ecx
    CallAt(c, 0x0011EEC0, 0x004FD804);  // 004FD7FF call 0x0011EEC0
    Push(c, c.eax);  // 004FD804 push eax
    c.edx = c.esp + 0x38u;  // 004FD805 lea edx, [esp+0x38]
    Push(c, c.edx);  // 004FD809 push edx
    W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 004FD80A mov byte ptr [esp+0x8C], 0x02
    CallAt(c, 0x0011D8B0, 0x004FD817);  // 004FD812 call 0x0011D8B0
    c.edi = R32(c.eax);  // 004FD817 mov edi, [eax]
    c.esp = c.esp + 0x14u;  // 004FD819 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004FD81C lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 004FD820 mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x004FD82A);  // 004FD825 call 0x0011D640
    Push(c, 0x8009C4u);  // 004FD82A push 0x8009C4
    c.eax = c.esp + 0x14u;  // 004FD82F lea eax, [esp+0x14]
    Push(c, c.eax);  // 004FD833 push eax
    c.ecx = c.esp + 0x24u;  // 004FD834 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004FD838 push ecx
    CallAt(c, 0x0011EEC0, 0x004FD83E);  // 004FD839 call 0x0011EEC0
    Push(c, c.eax);  // 004FD83E push eax
    c.edx = c.esp + 0x3Cu;  // 004FD83F lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004FD843 push edx
    W8(c.esp + 0x8Cu, uint8_t(0x3u));  // 004FD844 mov byte ptr [esp+0x8C], 0x03
    CallAt(c, 0x0011D8B0, 0x004FD851);  // 004FD84C call 0x0011D8B0
    c.ebp = R32(c.eax);  // 004FD851 mov ebp, [eax]
    c.esp = c.esp + 0x14u;  // 004FD853 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004FD856 lea ecx, [esp+0x1C]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 004FD85A mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x004FD864);  // 004FD85F call 0x0011D640
    Push(c, 0x8009BCu);  // 004FD864 push 0x8009BC
    c.eax = c.esp + 0x14u;  // 004FD869 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004FD86D push eax
    c.ecx = c.esp + 0x28u;  // 004FD86E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004FD872 push ecx
    CallAt(c, 0x0011EEC0, 0x004FD878);  // 004FD873 call 0x0011EEC0
    Push(c, c.eax);  // 004FD878 push eax
    c.edx = c.esp + 0x40u;  // 004FD879 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004FD87D push edx
    W8(c.esp + 0x8Cu, uint8_t(0x4u));  // 004FD87E mov byte ptr [esp+0x8C], 0x04
    CallAt(c, 0x0011D8B0, 0x004FD88B);  // 004FD886 call 0x0011D8B0
    c.ebx = R32(c.eax);  // 004FD88B mov ebx, [eax]
    c.esp = c.esp + 0x14u;  // 004FD88D add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 004FD890 lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 004FD894 mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x004FD89E);  // 004FD899 call 0x0011D640
    Push(c, c.edi);  // 004FD89E push edi
    CallAt(c, R32(0x92232Cu), 0x004FD8A5);  // 004FD89F call [0x0092232C]
    c.edi = c.eax;  // 004FD8A5 mov edi, eax
    c.esp = c.esp + 0x4u;  // 004FD8A7 add esp, 0x04
    if (c.edi == 0xFFFFFFFFu) {  // 004FD8AD jnz 0x004FD950
        c.xmm[0] = X86Xmm{};  // 004FD8B3 xorps xmm0, xmm0
        c.edi = R32(0x921DBCu);  // 004FD8B6 mov edi, [0x00921DBC]
        c.edi = c.edi + 0x860u;  // 004FD8BC add edi, 0x860
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004FD8C2 movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004FD8C8 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004FD8CE movss [esp+0x3C], xmm0
        if (c.esi >= R32(c.edi + 0x8u)) {  // 004FD8D7 jb 0x004FD8E8
            c.eax = c.esi + 0x4u;  // 004FD8D9 lea eax, [esi+0x04]
            Push(c, c.eax);  // 004FD8DC push eax
            c.ecx = c.esi + 0x1u;  // 004FD8DD lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 004FD8E0 push ecx
            c.ecx = c.edi;  // 004FD8E1 mov ecx, edi
            CallAt(c, 0x00015A90, 0x004FD8E8);  // 004FD8E3 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 004FD8E8 mov eax, [edi]
        c.ebx = c.esi * 4;  // 004FD8EA lea ebx, [esi*4]
        c.edx = R32(c.eax + c.ebx * 1);  // 004FD8F1 mov edx, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 004FD8F4 add eax, ebx
        Push(c, c.edx);  // 004FD8F6 push edx
        CallAt(c, R32(0x922B90u), 0x004FD8FD);  // 004FD8F7 call [0x00922B90]
        c.edi = R32(0x921DBCu);  // 004FD8FD mov edi, [0x00921DBC]
        c.eax = c.eax + 0xAu;  // 004FD903 add eax, 0x0A
        c.edi = c.edi + 0x860u;  // 004FD906 add edi, 0x860
        W32(c.esp + 0x28u, c.eax);  // 004FD90C mov [esp+0x28], eax
        c.eax = R32(c.edi + 0x8u);  // 004FD910 mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 004FD913 add esp, 0x04
        if (c.esi >= c.eax) {  // 004FD918 jb 0x004FD929
            c.eax = c.esi + 0x4u;  // 004FD91A lea eax, [esi+0x04]
            Push(c, c.eax);  // 004FD91D push eax
            c.ecx = c.esi + 0x1u;  // 004FD91E lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 004FD921 push ecx
            c.ecx = c.edi;  // 004FD922 mov ecx, edi
            CallAt(c, 0x00015A90, 0x004FD929);  // 004FD924 call 0x00015A90
        }
        { uint32_t ea = (uint32_t)(c.esp + 0x24u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004FD929 fild [esp+0x24]
        c.eax = R32(c.edi);  // 004FD92D mov eax, [edi]
        c.edx = c.esp + 0x34u;  // 004FD92F lea edx, [esp+0x34]
        Push(c, c.edx);  // 004FD933 push edx
        FstpF(c, c.esp + 0x28u);  // 004FD934 fstp [esp+0x28]
        c.eax = c.eax + c.ebx;  // 004FD938 add eax, ebx
        c.ecx = R32(c.esp + 0x28u);  // 004FD93A mov ecx, [esp+0x28]
        c.eax = R32(c.eax);  // 004FD93E mov eax, [eax]
        Push(c, c.ecx);  // 004FD940 push ecx
        Push(c, c.eax);  // 004FD941 push eax
        CallAt(c, R32(0x922558u), 0x004FD948);  // 004FD942 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 004FD948 add esp, 0x0C
        goto loc_004FDA25;  // 004FD94B jmp 0x004FDA25
    }
    c.ecx = R32(0x921DBCu);  // 004FD950 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x868u);  // 004FD956 mov eax, [ecx+0x868]
    c.ecx = c.ecx + 0x860u;  // 004FD95C add ecx, 0x860
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x24u, c.ecx);  // 004FD964 mov [esp+0x24], ecx
    if (ua < ub) {  // 004FD968 jnb 0x004FD977
        c.eax = R32(c.ecx);  // 004FD96A mov eax, [ecx]
        c.edx = c.esi * 4;  // 004FD96C lea edx, [esi*4]
        c.eax = c.eax + c.edx;  // 004FD973 add eax, edx
        goto loc_004FD993;  // 004FD975 jmp 0x004FD993
    }
    c.edx = c.esi + 0x4u;  // 004FD977 lea edx, [esi+0x04]
    Push(c, c.edx);  // 004FD97A push edx
    c.eax = c.esi + 0x1u;  // 004FD97B lea eax, [esi+0x01]
    Push(c, c.eax);  // 004FD97E push eax
    CallAt(c, 0x00015A90, 0x004FD984);  // 004FD97F call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 004FD984 mov edx, [esp+0x24]
    c.eax = R32(c.edx);  // 004FD988 mov eax, [edx]
    c.ecx = c.esi * 4;  // 004FD98A lea ecx, [esi*4]
    c.eax = c.eax + c.ecx;  // 004FD991 add eax, ecx
loc_004FD993:
    c.eax = R32(c.eax);  // 004FD993 mov eax, [eax]
    Push(c, c.edi);  // 004FD995 push edi
    Push(c, c.eax);  // 004FD996 push eax
    CallAt(c, R32(0x922B94u), 0x004FD99D);  // 004FD997 call [0x00922B94]
    c.ecx = c.esp + 0x60u;  // 004FD99D lea ecx, [esp+0x60]
    Push(c, c.ebx);  // 004FD9A1 push ebx
    Push(c, c.ecx);  // 004FD9A2 push ecx
    CallAt(c, R32(0x922328u), 0x004FD9A9);  // 004FD9A3 call [0x00922328]
    c.edx = R32(c.eax);  // 004FD9A9 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 004FD9AB mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FD9AF mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 004FD9B2 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FD9B6 mov edx, [eax+0x08]
    c.eax = c.esp + 0x74u;  // 004FD9B9 lea eax, [esp+0x74]
    Push(c, c.ebp);  // 004FD9BD push ebp
    Push(c, c.eax);  // 004FD9BE push eax
    W32(c.esp + 0x60u, c.edx);  // 004FD9BF mov [esp+0x60], edx
    CallAt(c, R32(0x922328u), 0x004FD9C9);  // 004FD9C3 call [0x00922328]
    c.ecx = R32(c.eax);  // 004FD9C9 mov ecx, [eax]
    c.edi = R32(0x921DBCu);  // 004FD9CB mov edi, [0x00921DBC]
    W32(c.esp + 0x64u, c.ecx);  // 004FD9D1 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FD9D5 mov edx, [eax+0x04]
    W32(c.esp + 0x68u, c.edx);  // 004FD9D8 mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 004FD9DC mov eax, [eax+0x08]
    c.edi = c.edi + 0x860u;  // 004FD9DF add edi, 0x860
    W32(c.esp + 0x6Cu, c.eax);  // 004FD9E5 mov [esp+0x6C], eax
    c.eax = R32(c.edi + 0x8u);  // 004FD9E9 mov eax, [edi+0x08]
    c.esp = c.esp + 0x18u;  // 004FD9EC add esp, 0x18
    if (c.esi >= c.eax) {  // 004FD9F1 jb 0x004FDA02
        c.ecx = c.esi + 0x4u;  // 004FD9F3 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004FD9F6 push ecx
        c.edx = c.esi + 0x1u;  // 004FD9F7 lea edx, [esi+0x01]
        Push(c, c.edx);  // 004FD9FA push edx
        c.ecx = c.edi;  // 004FD9FB mov ecx, edi
        CallAt(c, 0x00015A90, 0x004FDA02);  // 004FD9FD call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004FDA02 mov edi, [edi]
    c.eax = c.esi * 4;  // 004FDA04 lea eax, [esi*4]
    c.edi = c.edi + c.eax;  // 004FDA0B add edi, eax
    c.edi = R32(c.edi);  // 004FDA0D mov edi, [edi]
    Push(c, 0x1u);  // 004FDA0F push 0x01
    c.eax = c.esp + 0x44u;  // 004FDA11 lea eax, [esp+0x44]
    Push(c, c.eax);  // 004FDA15 push eax
    c.ecx = c.esp + 0x54u;  // 004FDA16 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 004FDA1A push ecx
    Push(c, c.edi);  // 004FDA1B push edi
    CallAt(c, R32(0x9226F8u), 0x004FDA22);  // 004FDA1C call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 004FDA22 add esp, 0x10
loc_004FDA25:
    c.edx = R32(0x921DBCu);  // 004FDA25 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x868u);  // 004FDA2B mov eax, [edx+0x868]
    c.ecx = 0u;  // 004FDA31 xor ecx, ecx
    c.esi = c.esi + 1u;  // 004FDA33 inc esi
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004FDA36 setl cl
    c.eax = c.ecx;  // 004FDA39 mov eax, ecx
    if (c.eax != 0) goto loc_004FD7C0;  // 004FDA3D jnz 0x004FD7C0
    c.edi = Pop(c);  // 004FDA43 pop edi
    c.ebp = Pop(c);  // 004FDA44 pop ebp
    c.ebx = Pop(c);  // 004FDA45 pop ebx
loc_004FDA46:
    c.ecx = c.esp + 0x4u;  // 004FDA46 lea ecx, [esp+0x04]
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 004FDA4A mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FDA57);  // 004FDA52 call 0x0011D640
    c.ecx = R32(c.esp + 0x64u);  // 004FDA57 mov ecx, [esp+0x64]
    c.esi = Pop(c);  // 004FDA5B pop esi
    W32(c.fs_base, c.ecx);  // 004FDA5C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x6Cu;  // 004FDA63 add esp, 0x6C
    return Ret(c);  // 004FDA66 ret
}

// BroLvl_kasserine_pass_RestoreEngineers_Loop (004FD7BA): a piece of BroLvl_kasserine_pass_RestoreEngineers (+0x4A); the loop of BroLvl_kasserine_pass_RestoreEngineers; the texts engineer_, _health, _origin, _angles; calls ScrString_AppendInt, ScriptString_Assign, ScriptString_Release, ScriptString_ConcatText, Scr_HashScriptString, DynArray_Resize; the script interface's 0x92232C, 0x922B90, 0x922558, 0x922B94, 0x922328, 0x9226F8; a loop
void BroLvl_kasserine_pass_RestoreEngineers_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 004FD7BA lea ebx, [ebx]
loc_004FD7C0:
    Push(c, c.esi);  // 004FD7C0 push esi
    c.edx = c.esp + 0x18u;  // 004FD7C1 lea edx, [esp+0x18]
    Push(c, 0x8009D4u);  // 004FD7C5 push 0x8009D4
    Push(c, c.edx);  // 004FD7CA push edx
    CallAt(c, 0x0011A7D0, 0x004FD7D0);  // 004FD7CB call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 004FD7D0 add esp, 0x0C
    Push(c, c.eax);  // 004FD7D3 push eax
    c.ecx = c.esp + 0x14u;  // 004FD7D4 lea ecx, [esp+0x14]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 004FD7D8 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D600, 0x004FD7E2);  // 004FD7DD call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 004FD7E2 lea ecx, [esp+0x14]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 004FD7E6 mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x004FD7F0);  // 004FD7EB call 0x0011D640
    Push(c, 0x8009CCu);  // 004FD7F0 push 0x8009CC
    c.eax = c.esp + 0x14u;  // 004FD7F5 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004FD7F9 push eax
    c.ecx = c.esp + 0x20u;  // 004FD7FA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004FD7FE push ecx
    CallAt(c, 0x0011EEC0, 0x004FD804);  // 004FD7FF call 0x0011EEC0
    Push(c, c.eax);  // 004FD804 push eax
    c.edx = c.esp + 0x38u;  // 004FD805 lea edx, [esp+0x38]
    Push(c, c.edx);  // 004FD809 push edx
    W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 004FD80A mov byte ptr [esp+0x8C], 0x02
    CallAt(c, 0x0011D8B0, 0x004FD817);  // 004FD812 call 0x0011D8B0
    c.edi = R32(c.eax);  // 004FD817 mov edi, [eax]
    c.esp = c.esp + 0x14u;  // 004FD819 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004FD81C lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 004FD820 mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x004FD82A);  // 004FD825 call 0x0011D640
    Push(c, 0x8009C4u);  // 004FD82A push 0x8009C4
    c.eax = c.esp + 0x14u;  // 004FD82F lea eax, [esp+0x14]
    Push(c, c.eax);  // 004FD833 push eax
    c.ecx = c.esp + 0x24u;  // 004FD834 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004FD838 push ecx
    CallAt(c, 0x0011EEC0, 0x004FD83E);  // 004FD839 call 0x0011EEC0
    Push(c, c.eax);  // 004FD83E push eax
    c.edx = c.esp + 0x3Cu;  // 004FD83F lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004FD843 push edx
    W8(c.esp + 0x8Cu, uint8_t(0x3u));  // 004FD844 mov byte ptr [esp+0x8C], 0x03
    CallAt(c, 0x0011D8B0, 0x004FD851);  // 004FD84C call 0x0011D8B0
    c.ebp = R32(c.eax);  // 004FD851 mov ebp, [eax]
    c.esp = c.esp + 0x14u;  // 004FD853 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004FD856 lea ecx, [esp+0x1C]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 004FD85A mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x004FD864);  // 004FD85F call 0x0011D640
    Push(c, 0x8009BCu);  // 004FD864 push 0x8009BC
    c.eax = c.esp + 0x14u;  // 004FD869 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004FD86D push eax
    c.ecx = c.esp + 0x28u;  // 004FD86E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004FD872 push ecx
    CallAt(c, 0x0011EEC0, 0x004FD878);  // 004FD873 call 0x0011EEC0
    Push(c, c.eax);  // 004FD878 push eax
    c.edx = c.esp + 0x40u;  // 004FD879 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004FD87D push edx
    W8(c.esp + 0x8Cu, uint8_t(0x4u));  // 004FD87E mov byte ptr [esp+0x8C], 0x04
    CallAt(c, 0x0011D8B0, 0x004FD88B);  // 004FD886 call 0x0011D8B0
    c.ebx = R32(c.eax);  // 004FD88B mov ebx, [eax]
    c.esp = c.esp + 0x14u;  // 004FD88D add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 004FD890 lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 004FD894 mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x004FD89E);  // 004FD899 call 0x0011D640
    Push(c, c.edi);  // 004FD89E push edi
    CallAt(c, R32(0x92232Cu), 0x004FD8A5);  // 004FD89F call [0x0092232C]
    c.edi = c.eax;  // 004FD8A5 mov edi, eax
    c.esp = c.esp + 0x4u;  // 004FD8A7 add esp, 0x04
    if (c.edi == 0xFFFFFFFFu) {  // 004FD8AD jnz 0x004FD950
        c.xmm[0] = X86Xmm{};  // 004FD8B3 xorps xmm0, xmm0
        c.edi = R32(0x921DBCu);  // 004FD8B6 mov edi, [0x00921DBC]
        c.edi = c.edi + 0x860u;  // 004FD8BC add edi, 0x860
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004FD8C2 movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004FD8C8 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004FD8CE movss [esp+0x3C], xmm0
        if (c.esi >= R32(c.edi + 0x8u)) {  // 004FD8D7 jb 0x004FD8E8
            c.eax = c.esi + 0x4u;  // 004FD8D9 lea eax, [esi+0x04]
            Push(c, c.eax);  // 004FD8DC push eax
            c.ecx = c.esi + 0x1u;  // 004FD8DD lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 004FD8E0 push ecx
            c.ecx = c.edi;  // 004FD8E1 mov ecx, edi
            CallAt(c, 0x00015A90, 0x004FD8E8);  // 004FD8E3 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 004FD8E8 mov eax, [edi]
        c.ebx = c.esi * 4;  // 004FD8EA lea ebx, [esi*4]
        c.edx = R32(c.eax + c.ebx * 1);  // 004FD8F1 mov edx, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 004FD8F4 add eax, ebx
        Push(c, c.edx);  // 004FD8F6 push edx
        CallAt(c, R32(0x922B90u), 0x004FD8FD);  // 004FD8F7 call [0x00922B90]
        c.edi = R32(0x921DBCu);  // 004FD8FD mov edi, [0x00921DBC]
        c.eax = c.eax + 0xAu;  // 004FD903 add eax, 0x0A
        c.edi = c.edi + 0x860u;  // 004FD906 add edi, 0x860
        W32(c.esp + 0x28u, c.eax);  // 004FD90C mov [esp+0x28], eax
        c.eax = R32(c.edi + 0x8u);  // 004FD910 mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 004FD913 add esp, 0x04
        if (c.esi >= c.eax) {  // 004FD918 jb 0x004FD929
            c.eax = c.esi + 0x4u;  // 004FD91A lea eax, [esi+0x04]
            Push(c, c.eax);  // 004FD91D push eax
            c.ecx = c.esi + 0x1u;  // 004FD91E lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 004FD921 push ecx
            c.ecx = c.edi;  // 004FD922 mov ecx, edi
            CallAt(c, 0x00015A90, 0x004FD929);  // 004FD924 call 0x00015A90
        }
        { uint32_t ea = (uint32_t)(c.esp + 0x24u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004FD929 fild [esp+0x24]
        c.eax = R32(c.edi);  // 004FD92D mov eax, [edi]
        c.edx = c.esp + 0x34u;  // 004FD92F lea edx, [esp+0x34]
        Push(c, c.edx);  // 004FD933 push edx
        FstpF(c, c.esp + 0x28u);  // 004FD934 fstp [esp+0x28]
        c.eax = c.eax + c.ebx;  // 004FD938 add eax, ebx
        c.ecx = R32(c.esp + 0x28u);  // 004FD93A mov ecx, [esp+0x28]
        c.eax = R32(c.eax);  // 004FD93E mov eax, [eax]
        Push(c, c.ecx);  // 004FD940 push ecx
        Push(c, c.eax);  // 004FD941 push eax
        CallAt(c, R32(0x922558u), 0x004FD948);  // 004FD942 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 004FD948 add esp, 0x0C
        goto loc_004FDA25;  // 004FD94B jmp 0x004FDA25
    }
    c.ecx = R32(0x921DBCu);  // 004FD950 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x868u);  // 004FD956 mov eax, [ecx+0x868]
    c.ecx = c.ecx + 0x860u;  // 004FD95C add ecx, 0x860
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x24u, c.ecx);  // 004FD964 mov [esp+0x24], ecx
    if (ua < ub) {  // 004FD968 jnb 0x004FD977
        c.eax = R32(c.ecx);  // 004FD96A mov eax, [ecx]
        c.edx = c.esi * 4;  // 004FD96C lea edx, [esi*4]
        c.eax = c.eax + c.edx;  // 004FD973 add eax, edx
        goto loc_004FD993;  // 004FD975 jmp 0x004FD993
    }
    c.edx = c.esi + 0x4u;  // 004FD977 lea edx, [esi+0x04]
    Push(c, c.edx);  // 004FD97A push edx
    c.eax = c.esi + 0x1u;  // 004FD97B lea eax, [esi+0x01]
    Push(c, c.eax);  // 004FD97E push eax
    CallAt(c, 0x00015A90, 0x004FD984);  // 004FD97F call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 004FD984 mov edx, [esp+0x24]
    c.eax = R32(c.edx);  // 004FD988 mov eax, [edx]
    c.ecx = c.esi * 4;  // 004FD98A lea ecx, [esi*4]
    c.eax = c.eax + c.ecx;  // 004FD991 add eax, ecx
loc_004FD993:
    c.eax = R32(c.eax);  // 004FD993 mov eax, [eax]
    Push(c, c.edi);  // 004FD995 push edi
    Push(c, c.eax);  // 004FD996 push eax
    CallAt(c, R32(0x922B94u), 0x004FD99D);  // 004FD997 call [0x00922B94]
    c.ecx = c.esp + 0x60u;  // 004FD99D lea ecx, [esp+0x60]
    Push(c, c.ebx);  // 004FD9A1 push ebx
    Push(c, c.ecx);  // 004FD9A2 push ecx
    CallAt(c, R32(0x922328u), 0x004FD9A9);  // 004FD9A3 call [0x00922328]
    c.edx = R32(c.eax);  // 004FD9A9 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 004FD9AB mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FD9AF mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 004FD9B2 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FD9B6 mov edx, [eax+0x08]
    c.eax = c.esp + 0x74u;  // 004FD9B9 lea eax, [esp+0x74]
    Push(c, c.ebp);  // 004FD9BD push ebp
    Push(c, c.eax);  // 004FD9BE push eax
    W32(c.esp + 0x60u, c.edx);  // 004FD9BF mov [esp+0x60], edx
    CallAt(c, R32(0x922328u), 0x004FD9C9);  // 004FD9C3 call [0x00922328]
    c.ecx = R32(c.eax);  // 004FD9C9 mov ecx, [eax]
    c.edi = R32(0x921DBCu);  // 004FD9CB mov edi, [0x00921DBC]
    W32(c.esp + 0x64u, c.ecx);  // 004FD9D1 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FD9D5 mov edx, [eax+0x04]
    W32(c.esp + 0x68u, c.edx);  // 004FD9D8 mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 004FD9DC mov eax, [eax+0x08]
    c.edi = c.edi + 0x860u;  // 004FD9DF add edi, 0x860
    W32(c.esp + 0x6Cu, c.eax);  // 004FD9E5 mov [esp+0x6C], eax
    c.eax = R32(c.edi + 0x8u);  // 004FD9E9 mov eax, [edi+0x08]
    c.esp = c.esp + 0x18u;  // 004FD9EC add esp, 0x18
    if (c.esi >= c.eax) {  // 004FD9F1 jb 0x004FDA02
        c.ecx = c.esi + 0x4u;  // 004FD9F3 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004FD9F6 push ecx
        c.edx = c.esi + 0x1u;  // 004FD9F7 lea edx, [esi+0x01]
        Push(c, c.edx);  // 004FD9FA push edx
        c.ecx = c.edi;  // 004FD9FB mov ecx, edi
        CallAt(c, 0x00015A90, 0x004FDA02);  // 004FD9FD call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004FDA02 mov edi, [edi]
    c.eax = c.esi * 4;  // 004FDA04 lea eax, [esi*4]
    c.edi = c.edi + c.eax;  // 004FDA0B add edi, eax
    c.edi = R32(c.edi);  // 004FDA0D mov edi, [edi]
    Push(c, 0x1u);  // 004FDA0F push 0x01
    c.eax = c.esp + 0x44u;  // 004FDA11 lea eax, [esp+0x44]
    Push(c, c.eax);  // 004FDA15 push eax
    c.ecx = c.esp + 0x54u;  // 004FDA16 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 004FDA1A push ecx
    Push(c, c.edi);  // 004FDA1B push edi
    CallAt(c, R32(0x9226F8u), 0x004FDA22);  // 004FDA1C call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 004FDA22 add esp, 0x10
loc_004FDA25:
    c.edx = R32(0x921DBCu);  // 004FDA25 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x868u);  // 004FDA2B mov eax, [edx+0x868]
    c.ecx = 0u;  // 004FDA31 xor ecx, ecx
    c.esi = c.esi + 1u;  // 004FDA33 inc esi
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004FDA36 setl cl
    c.eax = c.ecx;  // 004FDA39 mov eax, ecx
    if (c.eax != 0) goto loc_004FD7C0;  // 004FDA3D jnz 0x004FD7C0
    c.edi = Pop(c);  // 004FDA43 pop edi
    c.ebp = Pop(c);  // 004FDA44 pop ebp
    c.ebx = Pop(c);  // 004FDA45 pop ebx
    c.ecx = c.esp + 0x4u;  // 004FDA46 lea ecx, [esp+0x04]
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 004FDA4A mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FDA57);  // 004FDA52 call 0x0011D640
    c.ecx = R32(c.esp + 0x64u);  // 004FDA57 mov ecx, [esp+0x64]
    c.esi = Pop(c);  // 004FDA5B pop esi
    W32(c.fs_base, c.ecx);  // 004FDA5C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x6Cu;  // 004FDA63 add esp, 0x6C
    return Ret(c);  // 004FDA66 ret
}

// BroLvl_kasserine_pass_SpawnEvent2Stuarts_2 (004FDA70): the texts e2_stuart_, origin, angles, stuart, v_stuart, us_tank; calls ScrString_AppendInt, ScriptString_ConcatText, ScriptString_Release, Scr_HashScriptString, ScriptString_FromText, DynArray_Resize; the script interface's 0x922328, 0x9222FC; a loop; an SEH frame
void BroLvl_kasserine_pass_SpawnEvent2Stuarts_2(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004FDA70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004FDA76 push 0xFFFFFFFF
    Push(c, 0x346DE6u);  // 004FDA78 push 0x346DE6
    Push(c, c.eax);  // 004FDA7D push eax
    W32(c.fs_base, c.esp);  // 004FDA7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 004FDA85 sub esp, 0x58
    Push(c, c.ebx);  // 004FDA88 push ebx
    Push(c, c.ebp);  // 004FDA89 push ebp
    Push(c, c.esi);  // 004FDA8A push esi
    Push(c, c.edi);  // 004FDA8B push edi
    c.esi = 0u;  // 004FDA8C xor esi, esi
    SetLow8(c.ebx, 0x2u);  // 004FDA8E mov bl, 0x02
loc_004FDA90:
    Push(c, c.esi);  // 004FDA90 push esi
    c.eax = c.esp + 0x20u;  // 004FDA91 lea eax, [esp+0x20]
    Push(c, 0x800948u);  // 004FDA95 push 0x800948
    Push(c, c.eax);  // 004FDA9A push eax
    c.ebp = c.esi + 0x1u;  // 004FDA9B lea ebp, [esi+0x01]
    CallAt(c, 0x0011A7D0, 0x004FDAA3);  // 004FDA9E call 0x0011A7D0
    Push(c, 0x82B1B8u);  // 004FDAA3 push 0x82B1B8
    Push(c, c.eax);  // 004FDAA8 push eax
    c.ecx = c.esp + 0x24u;  // 004FDAA9 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004FDAAD push ecx
    W32(c.esp + 0x88u, 0x0u);  // 004FDAAE mov dword ptr [esp+0x88], 0x00
    CallAt(c, 0x0011EEC0, 0x004FDABE);  // 004FDAB9 call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 004FDABE add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 004FDAC1 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004FDAC5 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004FDACE);  // 004FDAC9 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 004FDACE movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x833AA8u);  // 004FDAD6 push 0x833AA8
    c.edx = c.esp + 0x14u;  // 004FDADB lea edx, [esp+0x14]
    Push(c, c.edx);  // 004FDADF push edx
    c.eax = c.esp + 0x28u;  // 004FDAE0 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004FDAE4 push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004FDAE5 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004FDAEB movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004FDAF1 movss [esp+0x58], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004FDAF7 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004FDAFD movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004FDB03 movss [esp+0x4C], xmm0
    CallAt(c, 0x0011EEC0, 0x004FDB0E);  // 004FDB09 call 0x0011EEC0
    Push(c, c.eax);  // 004FDB0E push eax
    c.ecx = c.esp + 0x40u;  // 004FDB0F lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004FDB13 push ecx
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 004FDB14 mov byte ptr [esp+0x84], 0x03
    CallAt(c, 0x0011D8B0, 0x004FDB21);  // 004FDB1C call 0x0011D8B0
    c.eax = R32(c.eax);  // 004FDB21 mov eax, [eax]
    Push(c, c.eax);  // 004FDB23 push eax
    c.edx = c.esp + 0x68u;  // 004FDB24 lea edx, [esp+0x68]
    Push(c, c.edx);  // 004FDB28 push edx
    CallAt(c, R32(0x922328u), 0x004FDB2F);  // 004FDB29 call [0x00922328]
    c.ecx = R32(c.eax);  // 004FDB2F mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 004FDB31 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FDB35 mov edx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 004FDB38 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 004FDB3C mov eax, [eax+0x08]
    c.esp = c.esp + 0x1Cu;  // 004FDB3F add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004FDB42 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.eax);  // 004FDB46 mov [esp+0x4C], eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004FDB4A mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004FDB53);  // 004FDB4E call 0x0011D640
    Push(c, 0x833AA0u);  // 004FDB53 push 0x833AA0
    c.ecx = c.esp + 0x14u;  // 004FDB58 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004FDB5C push ecx
    c.edx = c.esp + 0x2Cu;  // 004FDB5D lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004FDB61 push edx
    CallAt(c, 0x0011EEC0, 0x004FDB67);  // 004FDB62 call 0x0011EEC0
    Push(c, c.eax);  // 004FDB67 push eax
    c.eax = c.esp + 0x44u;  // 004FDB68 lea eax, [esp+0x44]
    Push(c, c.eax);  // 004FDB6C push eax
    W8(c.esp + 0x84u, uint8_t(0x4u));  // 004FDB6D mov byte ptr [esp+0x84], 0x04
    CallAt(c, 0x0011D8B0, 0x004FDB7A);  // 004FDB75 call 0x0011D8B0
    c.eax = R32(c.eax);  // 004FDB7A mov eax, [eax]
    Push(c, c.eax);  // 004FDB7C push eax
    c.ecx = c.esp + 0x74u;  // 004FDB7D lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 004FDB81 push ecx
    CallAt(c, R32(0x922328u), 0x004FDB88);  // 004FDB82 call [0x00922328]
    c.edx = R32(c.eax);  // 004FDB88 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 004FDB8A mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FDB8E mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 004FDB91 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FDB95 mov edx, [eax+0x08]
    c.esp = c.esp + 0x1Cu;  // 004FDB98 add esp, 0x1C
    c.ecx = c.esp + 0x24u;  // 004FDB9B lea ecx, [esp+0x24]
    W32(c.esp + 0x40u, c.edx);  // 004FDB9F mov [esp+0x40], edx
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004FDBA3 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004FDBAC);  // 004FDBA7 call 0x0011D640
    Push(c, 0x800940u);  // 004FDBAC push 0x800940
    c.ecx = c.esp + 0x1Cu;  // 004FDBB1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004FDBBA);  // 004FDBB5 call 0x0011EB50
    Push(c, 0x7FF18Cu);  // 004FDBBA push 0x7FF18C
    c.ecx = c.esp + 0x18u;  // 004FDBBF lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 004FDBC3 mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011EB50, 0x004FDBCD);  // 004FDBC8 call 0x0011EB50
    Push(c, c.ebp);  // 004FDBCD push ebp
    c.eax = c.esp + 0x2Cu;  // 004FDBCE lea eax, [esp+0x2C]
    Push(c, 0x800938u);  // 004FDBD2 push 0x800938
    Push(c, c.eax);  // 004FDBD7 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x6u));  // 004FDBD8 mov byte ptr [esp+0x7C], 0x06
    CallAt(c, 0x0011A7D0, 0x004FDBE2);  // 004FDBDD call 0x0011A7D0
    c.ecx = R32(0x921DBCu);  // 004FDBE2 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x844u);  // 004FDBE8 mov ecx, [ecx+0x844]
    Push(c, c.ecx);  // 004FDBEE push ecx
    c.edx = c.esp + 0x48u;  // 004FDBEF lea edx, [esp+0x48]
    Push(c, c.edx);  // 004FDBF3 push edx
    c.ecx = c.esp + 0x58u;  // 004FDBF4 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 004FDBF8 push ecx
    c.edx = c.esp + 0x30u;  // 004FDBF9 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004FDBFD push edx
    Push(c, c.eax);  // 004FDBFE push eax
    c.eax = c.esp + 0x34u;  // 004FDBFF lea eax, [esp+0x34]
    Push(c, c.eax);  // 004FDC03 push eax
    W8(c.esp + 0x94u, uint8_t(0x7u));  // 004FDC04 mov byte ptr [esp+0x94], 0x07
    CallAt(c, R32(0x9222FCu), 0x004FDC12);  // 004FDC0C call [0x009222FC]
    c.esp = c.esp + 0x24u;  // 004FDC12 add esp, 0x24
    c.ecx = c.esp + 0x28u;  // 004FDC15 lea ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.eax);  // 004FDC19 mov [esp+0x2C], eax
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 004FDC1D mov byte ptr [esp+0x70], 0x06
    CallAt(c, 0x0011D640, 0x004FDC27);  // 004FDC22 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004FDC27 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x5u));  // 004FDC2B mov byte ptr [esp+0x70], 0x05
    CallAt(c, 0x0011D640, 0x004FDC35);  // 004FDC30 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004FDC35 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004FDC39 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004FDC42);  // 004FDC3D call 0x0011D640
    c.edi = R32(0x921DBCu);  // 004FDC42 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x968u);  // 004FDC48 mov eax, [edi+0x968]
    c.edi = c.edi + 0x960u;  // 004FDC4E add edi, 0x960
    if (c.esi < c.eax) {  // 004FDC56 jnb 0x004FDC5F
        c.ecx = R32(c.edi);  // 004FDC58 mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 004FDC5A lea eax, [ecx+esi*4]
        goto loc_004FDC70;  // 004FDC5D jmp 0x004FDC70
    }
    c.edx = c.esi + 0x4u;  // 004FDC5F lea edx, [esi+0x04]
    Push(c, c.edx);  // 004FDC62 push edx
    Push(c, c.ebp);  // 004FDC63 push ebp
    c.ecx = c.edi;  // 004FDC64 mov ecx, edi
    CallAt(c, 0x00015A90, 0x004FDC6B);  // 004FDC66 call 0x00015A90
    c.eax = R32(c.edi);  // 004FDC6B mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 004FDC6D lea eax, [eax+esi*4]
loc_004FDC70:
    c.ecx = R32(c.esp + 0x2Cu);  // 004FDC70 mov ecx, [esp+0x2C]
    W32(c.eax, c.ecx);  // 004FDC74 mov [eax], ecx
    c.ecx = c.esp + 0x10u;  // 004FDC76 lea ecx, [esp+0x10]
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 004FDC7A mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FDC87);  // 004FDC82 call 0x0011D640
    c.esi = c.ebp;  // 004FDC87 mov esi, ebp
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_004FDA90;  // 004FDC8C jl 0x004FDA90
    c.ecx = R32(c.esp + 0x68u);  // 004FDC92 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 004FDC96 pop edi
    c.esi = Pop(c);  // 004FDC97 pop esi
    c.ebp = Pop(c);  // 004FDC98 pop ebp
    c.ebx = Pop(c);  // 004FDC99 pop ebx
    W32(c.fs_base, c.ecx);  // 004FDC9A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x64u;  // 004FDCA1 add esp, 0x64
    return Ret(c);  // 004FDCA4 ret
}

// BroLvl_kasserine_pass_SaveRedshirts (004FDCB0): the texts redshirts_, event8and9redshirts, _health, _origin, _angles; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrString_CopyAppendInt, ScriptString_ConcatText, Scr_HashScriptString, Scr_Free; the script interface's 0x922210, 0x922B90, 0x922338, 0x922B20, 0x922334, 0x922BA0; a loop; an SEH frame
void BroLvl_kasserine_pass_SaveRedshirts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004FDCB0 push 0xFFFFFFFF
    Push(c, 0x346E48u);  // 004FDCB2 push 0x346E48
    c.eax = R32(c.fs_base);  // 004FDCB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FDCBD push eax
    W32(c.fs_base, c.esp);  // 004FDCBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 004FDCC5 sub esp, 0x68
    Push(c, c.ebx);  // 004FDCC8 push ebx
    Push(c, c.esi);  // 004FDCC9 push esi
    Push(c, c.edi);  // 004FDCCA push edi
    c.edi = 0u;  // 004FDCCB xor edi, edi
    c.esi = 0u;  // 004FDCCD xor esi, esi
    W32(c.esp + 0x38u, c.edi);  // 004FDCCF mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 004FDCD3 mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 004FDCD7 mov [esp+0x40], edi
    Push(c, 0x8009F4u);  // 004FDCDB push 0x8009F4
    c.ecx = c.esp + 0x10u;  // 004FDCE0 lea ecx, [esp+0x10]
    W32(c.esp + 0x80u, c.edi);  // 004FDCE4 mov [esp+0x80], edi
    CallAt(c, 0x0011EB50, 0x004FDCF0);  // 004FDCEB call 0x0011EB50
    Push(c, 0x8009E0u);  // 004FDCF0 push 0x8009E0
    c.ecx = c.esp + 0x14u;  // 004FDCF5 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 004FDCF9 mov byte ptr [esp+0x80], 0x01
    CallAt(c, 0x0011EB50, 0x004FDD06);  // 004FDD01 call 0x0011EB50
    Push(c, c.edi);  // 004FDD06 push edi
    c.ecx = c.esp + 0x3Cu;  // 004FDD07 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004FDD0B push ecx
    c.eax = 0x2D36ED4Eu;  // 004FDD0C mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004FDD11 push eax
    c.edx = c.esp + 0x1Cu;  // 004FDD12 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004FDD16 push edx
    W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 004FDD17 mov byte ptr [esp+0x8C], 0x02
    CallAt(c, 0x0011F5D0, 0x004FDD24);  // 004FDD1F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004FDD24 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004FDD27 lea ecx, [esp+0x10]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 004FDD2B mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x004FDD35);  // 004FDD30 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 004FDD35 mov ecx, [esp+0x40]
    c.eax = 0u;  // 004FDD39 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 004FDD3D setnle al
    if (c.eax == c.edi) goto loc_004FDFB6;  // 004FDD42 jz 0x004FDFB6
    c.ebx = 0u;  // 004FDD48 xor ebx, ebx
    c.edi = 0x1u;  // 004FDD4A mov edi, 0x01
    Push(c, c.ebp);  // 004FDD4F push ebp
loc_004FDD50:
    c.ebp = c.edi - 0x1u;  // 004FDD50 lea ebp, [edi-0x01]
    if (c.ebp < c.ecx) {  // 004FDD55 jnb 0x004FDD5F
        c.eax = R32(c.esp + 0x3Cu);  // 004FDD57 mov eax, [esp+0x3C]
        c.eax = c.eax + c.ebx;  // 004FDD5B add eax, ebx
        goto loc_004FDD74;  // 004FDD5D jmp 0x004FDD74
    }
    c.ecx = c.edi + 0x3u;  // 004FDD5F lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 004FDD62 push ecx
    Push(c, c.edi);  // 004FDD63 push edi
    c.ecx = c.esp + 0x44u;  // 004FDD64 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x004FDD6D);  // 004FDD68 call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 004FDD6D mov edx, [esp+0x3C]
    c.eax = c.ebx + c.edx * 1;  // 004FDD71 lea eax, [ebx+edx*1]
loc_004FDD74:
    c.eax = R32(c.eax);  // 004FDD74 mov eax, [eax]
    Push(c, c.eax);  // 004FDD76 push eax
    CallAt(c, R32(0x922210u), 0x004FDD7D);  // 004FDD77 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004FDD7D add esp, 0x04
    if (c.eax == 0) goto loc_004FDF99;  // 004FDD82 jz 0x004FDF99
    Push(c, c.esi);  // 004FDD88 push esi
    c.eax = c.esp + 0x14u;  // 004FDD89 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004FDD8D push eax
    c.ecx = c.esp + 0x20u;  // 004FDD8E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004FDD92 push ecx
    CallAt(c, 0x0011B1C0, 0x004FDD98);  // 004FDD93 call 0x0011B1C0
    Push(c, 0x8009CCu);  // 004FDD98 push 0x8009CC
    Push(c, c.eax);  // 004FDD9D push eax
    c.edx = c.esp + 0x28u;  // 004FDD9E lea edx, [esp+0x28]
    Push(c, c.edx);  // 004FDDA2 push edx
    W8(c.esp + 0x98u, uint8_t(0x3u));  // 004FDDA3 mov byte ptr [esp+0x98], 0x03
    CallAt(c, 0x0011EEC0, 0x004FDDB0);  // 004FDDAB call 0x0011EEC0
    Push(c, c.eax);  // 004FDDB0 push eax
    c.eax = c.esp + 0x48u;  // 004FDDB1 lea eax, [esp+0x48]
    Push(c, c.eax);  // 004FDDB5 push eax
    W8(c.esp + 0xA0u, uint8_t(0x4u));  // 004FDDB6 mov byte ptr [esp+0xA0], 0x04
    CallAt(c, 0x0011D8B0, 0x004FDDC3);  // 004FDDBE call 0x0011D8B0
    c.esp = c.esp + 0x20u;  // 004FDDC3 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 004FDDC6 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t(0x3u));  // 004FDDCA mov byte ptr [esp+0x80], 0x03
    CallAt(c, 0x0011D640, 0x004FDDD7);  // 004FDDD2 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004FDDD7 lea ecx, [esp+0x18]
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 004FDDDB mov byte ptr [esp+0x80], 0x01
    CallAt(c, 0x0011D640, 0x004FDDE8);  // 004FDDE3 call 0x0011D640
    Push(c, c.esi);  // 004FDDE8 push esi
    c.ecx = c.esp + 0x14u;  // 004FDDE9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004FDDED push ecx
    c.edx = c.esp + 0x28u;  // 004FDDEE lea edx, [esp+0x28]
    Push(c, c.edx);  // 004FDDF2 push edx
    CallAt(c, 0x0011B1C0, 0x004FDDF8);  // 004FDDF3 call 0x0011B1C0
    Push(c, 0x8009C4u);  // 004FDDF8 push 0x8009C4
    Push(c, c.eax);  // 004FDDFD push eax
    c.eax = c.esp + 0x30u;  // 004FDDFE lea eax, [esp+0x30]
    Push(c, c.eax);  // 004FDE02 push eax
    W8(c.esp + 0x98u, uint8_t(0x5u));  // 004FDE03 mov byte ptr [esp+0x98], 0x05
    CallAt(c, 0x0011EEC0, 0x004FDE10);  // 004FDE0B call 0x0011EEC0
    Push(c, c.eax);  // 004FDE10 push eax
    c.ecx = c.esp + 0x4Cu;  // 004FDE11 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 004FDE15 push ecx
    W8(c.esp + 0xA0u, uint8_t(0x6u));  // 004FDE16 mov byte ptr [esp+0xA0], 0x06
    CallAt(c, 0x0011D8B0, 0x004FDE23);  // 004FDE1E call 0x0011D8B0
    c.esp = c.esp + 0x20u;  // 004FDE23 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 004FDE26 lea ecx, [esp+0x1C]
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 004FDE2A mov byte ptr [esp+0x80], 0x05
    CallAt(c, 0x0011D640, 0x004FDE37);  // 004FDE32 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 004FDE37 lea ecx, [esp+0x20]
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 004FDE3B mov byte ptr [esp+0x80], 0x01
    CallAt(c, 0x0011D640, 0x004FDE48);  // 004FDE43 call 0x0011D640
    Push(c, c.esi);  // 004FDE48 push esi
    c.edx = c.esp + 0x14u;  // 004FDE49 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004FDE4D push edx
    c.eax = c.esp + 0x30u;  // 004FDE4E lea eax, [esp+0x30]
    Push(c, c.eax);  // 004FDE52 push eax
    CallAt(c, 0x0011B1C0, 0x004FDE58);  // 004FDE53 call 0x0011B1C0
    Push(c, 0x8009BCu);  // 004FDE58 push 0x8009BC
    Push(c, c.eax);  // 004FDE5D push eax
    c.ecx = c.esp + 0x38u;  // 004FDE5E lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004FDE62 push ecx
    W8(c.esp + 0x98u, uint8_t(0x7u));  // 004FDE63 mov byte ptr [esp+0x98], 0x07
    CallAt(c, 0x0011EEC0, 0x004FDE70);  // 004FDE6B call 0x0011EEC0
    Push(c, c.eax);  // 004FDE70 push eax
    c.edx = c.esp + 0x50u;  // 004FDE71 lea edx, [esp+0x50]
    Push(c, c.edx);  // 004FDE75 push edx
    W8(c.esp + 0xA0u, uint8_t(0x8u));  // 004FDE76 mov byte ptr [esp+0xA0], 0x08
    CallAt(c, 0x0011D8B0, 0x004FDE83);  // 004FDE7E call 0x0011D8B0
    c.esp = c.esp + 0x20u;  // 004FDE83 add esp, 0x20
    c.ecx = c.esp + 0x24u;  // 004FDE86 lea ecx, [esp+0x24]
    W8(c.esp + 0x80u, uint8_t(0x7u));  // 004FDE8A mov byte ptr [esp+0x80], 0x07
    CallAt(c, 0x0011D640, 0x004FDE97);  // 004FDE92 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 004FDE97 lea ecx, [esp+0x28]
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 004FDE9B mov byte ptr [esp+0x80], 0x01
    CallAt(c, 0x0011D640, 0x004FDEA8);  // 004FDEA3 call 0x0011D640
    if (c.ebp < R32(c.esp + 0x44u)) {  // 004FDEAC jnb 0x004FDEB6
        c.eax = R32(c.esp + 0x3Cu);  // 004FDEAE mov eax, [esp+0x3C]
        c.eax = c.eax + c.ebx;  // 004FDEB2 add eax, ebx
        goto loc_004FDECB;  // 004FDEB4 jmp 0x004FDECB
    }
    c.ecx = c.edi + 0x3u;  // 004FDEB6 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 004FDEB9 push ecx
    Push(c, c.edi);  // 004FDEBA push edi
    c.ecx = c.esp + 0x44u;  // 004FDEBB lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x004FDEC4);  // 004FDEBF call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 004FDEC4 mov edx, [esp+0x3C]
    c.eax = c.ebx + c.edx * 1;  // 004FDEC8 lea eax, [ebx+edx*1]
loc_004FDECB:
    c.eax = R32(c.eax);  // 004FDECB mov eax, [eax]
    Push(c, c.eax);  // 004FDECD push eax
    CallAt(c, R32(0x922B90u), 0x004FDED4);  // 004FDECE call [0x00922B90]
    c.ecx = R32(c.esp + 0x30u);  // 004FDED4 mov ecx, [esp+0x30]
    Push(c, c.eax);  // 004FDED8 push eax
    Push(c, c.ecx);  // 004FDED9 push ecx
    CallAt(c, R32(0x922338u), 0x004FDEE0);  // 004FDEDA call [0x00922338]
    c.eax = R32(c.esp + 0x50u);  // 004FDEE0 mov eax, [esp+0x50]
    c.esp = c.esp + 0xCu;  // 004FDEE4 add esp, 0x0C
    if (c.ebp < c.eax) {  // 004FDEE9 jnb 0x004FDEF4
        c.edx = R32(c.esp + 0x3Cu);  // 004FDEEB mov edx, [esp+0x3C]
        c.eax = c.ebx + c.edx * 1;  // 004FDEEF lea eax, [ebx+edx*1]
        goto loc_004FDF09;  // 004FDEF2 jmp 0x004FDF09
    }
    c.eax = c.edi + 0x3u;  // 004FDEF4 lea eax, [edi+0x03]
    Push(c, c.eax);  // 004FDEF7 push eax
    Push(c, c.edi);  // 004FDEF8 push edi
    c.ecx = c.esp + 0x44u;  // 004FDEF9 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x004FDF02);  // 004FDEFD call 0x00015A90
    c.ecx = R32(c.esp + 0x3Cu);  // 004FDF02 mov ecx, [esp+0x3C]
    c.eax = c.ebx + c.ecx * 1;  // 004FDF06 lea eax, [ebx+ecx*1]
loc_004FDF09:
    c.edx = R32(c.eax);  // 004FDF09 mov edx, [eax]
    Push(c, c.edx);  // 004FDF0B push edx
    c.eax = c.esp + 0x64u;  // 004FDF0C lea eax, [esp+0x64]
    Push(c, c.eax);  // 004FDF10 push eax
    CallAt(c, R32(0x922B20u), 0x004FDF17);  // 004FDF11 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004FDF17 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 004FDF19 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FDF1D mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 004FDF20 mov [esp+0x54], edx
    c.edx = R32(c.esp + 0x38u);  // 004FDF24 mov edx, [esp+0x38]
    c.eax = R32(c.eax + 0x8u);  // 004FDF28 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x50u;  // 004FDF2B lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 004FDF2F push ecx
    Push(c, c.edx);  // 004FDF30 push edx
    W32(c.esp + 0x60u, c.eax);  // 004FDF31 mov [esp+0x60], eax
    CallAt(c, R32(0x922334u), 0x004FDF3B);  // 004FDF35 call [0x00922334]
    c.eax = R32(c.esp + 0x54u);  // 004FDF3B mov eax, [esp+0x54]
    c.esp = c.esp + 0x10u;  // 004FDF3F add esp, 0x10
    if (c.ebp < c.eax) {  // 004FDF44 jnb 0x004FDF4E
        c.eax = R32(c.esp + 0x3Cu);  // 004FDF46 mov eax, [esp+0x3C]
        c.eax = c.eax + c.ebx;  // 004FDF4A add eax, ebx
        goto loc_004FDF63;  // 004FDF4C jmp 0x004FDF63
    }
    c.ecx = c.edi + 0x3u;  // 004FDF4E lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 004FDF51 push ecx
    Push(c, c.edi);  // 004FDF52 push edi
    c.ecx = c.esp + 0x44u;  // 004FDF53 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x004FDF5C);  // 004FDF57 call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 004FDF5C mov edx, [esp+0x3C]
    c.eax = c.ebx + c.edx * 1;  // 004FDF60 lea eax, [ebx+edx*1]
loc_004FDF63:
    c.eax = R32(c.eax);  // 004FDF63 mov eax, [eax]
    Push(c, c.eax);  // 004FDF65 push eax
    c.ecx = c.esp + 0x70u;  // 004FDF66 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 004FDF6A push ecx
    CallAt(c, R32(0x922BA0u), 0x004FDF71);  // 004FDF6B call [0x00922BA0]
    c.edx = R32(c.eax);  // 004FDF71 mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 004FDF73 mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FDF77 mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 004FDF7A mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FDF7E mov edx, [eax+0x08]
    c.ecx = R32(c.esp + 0x3Cu);  // 004FDF81 mov ecx, [esp+0x3C]
    c.eax = c.esp + 0x5Cu;  // 004FDF85 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 004FDF89 push eax
    Push(c, c.ecx);  // 004FDF8A push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 004FDF8B mov [esp+0x6C], edx
    CallAt(c, R32(0x922334u), 0x004FDF95);  // 004FDF8F call [0x00922334]
    c.esp = c.esp + 0x10u;  // 004FDF95 add esp, 0x10
    c.esi = c.esi + 1u;  // 004FDF98 inc esi
loc_004FDF99:
    c.ecx = R32(c.esp + 0x44u);  // 004FDF99 mov ecx, [esp+0x44]
    c.edi = c.edi + 1u;  // 004FDF9D inc edi
    c.eax = 0u;  // 004FDF9E xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 004FDFA0 add ebx, 0x04
    c.edx = c.edi - 0x1u;  // 004FDFA3 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 004FDFA8 setl al
    if (c.eax != 0) goto loc_004FDD50;  // 004FDFAD jnz 0x004FDD50
    c.edi = 0u;  // 004FDFB3 xor edi, edi
    c.ebp = Pop(c);  // 004FDFB5 pop ebp
loc_004FDFB6:
    Push(c, c.esi);  // 004FDFB6 push esi
    c.eax = c.esp + 0x10u;  // 004FDFB7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004FDFBB push eax
    c.ecx = c.esp + 0x34u;  // 004FDFBC lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004FDFC0 push ecx
    CallAt(c, 0x0011B1C0, 0x004FDFC6);  // 004FDFC1 call 0x0011B1C0
    Push(c, 0x8009CCu);  // 004FDFC6 push 0x8009CC
    Push(c, c.eax);  // 004FDFCB push eax
    c.edx = c.esp + 0x44u;  // 004FDFCC lea edx, [esp+0x44]
    SetLow8(c.ebx, 0x9u);  // 004FDFD0 mov bl, 0x09
    Push(c, c.edx);  // 004FDFD2 push edx
    W8(c.esp + 0x94u, uint8_t((c.ebx & 0xFF)));  // 004FDFD3 mov byte ptr [esp+0x94], bl
    CallAt(c, 0x0011EEC0, 0x004FDFDF);  // 004FDFDA call 0x0011EEC0
    Push(c, c.eax);  // 004FDFDF push eax
    c.eax = c.esp + 0x50u;  // 004FDFE0 lea eax, [esp+0x50]
    Push(c, c.eax);  // 004FDFE4 push eax
    W8(c.esp + 0x9Cu, uint8_t(0xAu));  // 004FDFE5 mov byte ptr [esp+0x9C], 0x0A
    CallAt(c, 0x0011D8B0, 0x004FDFF2);  // 004FDFED call 0x0011D8B0
    c.esp = c.esp + 0x20u;  // 004FDFF2 add esp, 0x20
    c.ecx = c.esp + 0x30u;  // 004FDFF5 lea ecx, [esp+0x30]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 004FDFF9 mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x004FE002);  // 004FDFFD call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 004FE002 lea ecx, [esp+0x2C]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 004FE006 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D640, 0x004FE010);  // 004FE00B call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 004FE010 mov ecx, [esp+0x34]
    Push(c, 0xFFFFFFFFu);  // 004FE014 push 0xFFFFFFFF
    Push(c, c.ecx);  // 004FE016 push ecx
    CallAt(c, R32(0x922338u), 0x004FE01D);  // 004FE017 call [0x00922338]
    c.esp = c.esp + 0x8u;  // 004FE01D add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 004FE020 lea ecx, [esp+0x0C]
    W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 004FE024 mov byte ptr [esp+0x7C], 0x00
    CallAt(c, 0x0011D640, 0x004FE02E);  // 004FE029 call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 004FE02E mov eax, [esp+0x38]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 004FE034 pop edi
    c.esi = Pop(c);  // 004FE035 pop esi
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 004FE036 mov dword ptr [esp+0x74], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004FE03E pop ebx
    if (ua != ub) {  // 004FE03F jz 0x004FE04A
        Push(c, c.eax);  // 004FE041 push eax
        CallAt(c, 0x002F5E10, 0x004FE047);  // 004FE042 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FE047 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x68u);  // 004FE04A mov ecx, [esp+0x68]
    W32(c.fs_base, c.ecx);  // 004FE04E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x74u;  // 004FE055 add esp, 0x74
    return Ret(c);  // 004FE058 ret
}

// BroLvl_kasserine_pass_SpawnEvent2Panzer (004FF1D0): the texts targetname, event2_path_tank1, panzeriv, e1_panzer0, v_panzeriv_desert; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize; the script interface's 0x9221D0, 0x922AF8, 0x922AF0, 0x9222FC; an SEH frame
void BroLvl_kasserine_pass_SpawnEvent2Panzer(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004FF1D0 push 0xFFFFFFFF
    Push(c, 0x34702Au);  // 004FF1D2 push 0x34702A
    c.eax = R32(c.fs_base);  // 004FF1D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FF1DD push eax
    W32(c.fs_base, c.esp);  // 004FF1DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 004FF1E5 sub esp, 0x44
    Push(c, c.esi);  // 004FF1E8 push esi
    Push(c, c.edi);  // 004FF1E9 push edi
    Push(c, 0x82DDA8u);  // 004FF1EA push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004FF1EF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004FF1F8);  // 004FF1F3 call 0x0011EB50
    Push(c, 0x800B5Cu);  // 004FF1F8 push 0x800B5C
    c.ecx = c.esp + 0xCu;  // 004FF1FD lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, 0x0u);  // 004FF201 mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x0011EB50, 0x004FF20E);  // 004FF209 call 0x0011EB50
    Push(c, 0x0u);  // 004FF20E push 0x00
    Push(c, 0x0u);  // 004FF210 push 0x00
    c.eax = c.esp + 0x14u;  // 004FF212 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004FF216 push eax
    c.ecx = c.esp + 0x14u;  // 004FF217 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004FF21B push ecx
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 004FF21C mov byte ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221D0u), 0x004FF227);  // 004FF221 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004FF227 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004FF22A lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004FF22E mov esi, eax
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 004FF230 mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x004FF23A);  // 004FF235 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004FF23A lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 004FF23E mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FF24B);  // 004FF246 call 0x0011D640
    Push(c, 0x7F755Cu);  // 004FF24B push 0x7F755C
    c.ecx = c.esp + 0x1Cu;  // 004FF250 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004FF259);  // 004FF254 call 0x0011EB50
    Push(c, 0x800B50u);  // 004FF259 push 0x800B50
    c.ecx = c.esp + 0x18u;  // 004FF25E lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0x2u);  // 004FF262 mov dword ptr [esp+0x58], 0x02
    CallAt(c, 0x0011EB50, 0x004FF26F);  // 004FF26A call 0x0011EB50
    Push(c, 0x7FE6F8u);  // 004FF26F push 0x7FE6F8
    c.ecx = c.esp + 0x14u;  // 004FF274 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 004FF278 mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011EB50, 0x004FF282);  // 004FF27D call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 004FF282 lea edx, [esp+0x34]
    Push(c, c.esi);  // 004FF286 push esi
    Push(c, c.edx);  // 004FF287 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 004FF288 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x922AF8u), 0x004FF293);  // 004FF28D call [0x00922AF8]
    c.ecx = R32(c.eax);  // 004FF293 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 004FF295 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FF299 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 004FF29C mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 004FF2A0 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 004FF2A3 lea ecx, [esp+0x48]
    Push(c, c.esi);  // 004FF2A7 push esi
    Push(c, c.ecx);  // 004FF2A8 push ecx
    W32(c.esp + 0x34u, c.eax);  // 004FF2A9 mov [esp+0x34], eax
    CallAt(c, R32(0x922AF0u), 0x004FF2B3);  // 004FF2AD call [0x00922AF0]
    c.edx = R32(c.eax);  // 004FF2B3 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 004FF2B5 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FF2B9 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 004FF2BC mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FF2C0 mov edx, [eax+0x08]
    c.eax = R32(0x921DBCu);  // 004FF2C3 mov eax, [0x00921DBC]
    W32(c.esp + 0x40u, c.edx);  // 004FF2C8 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x844u);  // 004FF2CC mov eax, [eax+0x844]
    Push(c, c.eax);  // 004FF2D2 push eax
    c.ecx = c.esp + 0x30u;  // 004FF2D3 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004FF2D7 push ecx
    c.edx = c.esp + 0x40u;  // 004FF2D8 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004FF2DC push edx
    c.eax = c.esp + 0x34u;  // 004FF2DD lea eax, [esp+0x34]
    Push(c, c.eax);  // 004FF2E1 push eax
    c.ecx = c.esp + 0x34u;  // 004FF2E2 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004FF2E6 push ecx
    c.edx = c.esp + 0x34u;  // 004FF2E7 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004FF2EB push edx
    CallAt(c, R32(0x9222FCu), 0x004FF2F2);  // 004FF2EC call [0x009222FC]
    c.esi = R32(0x921DBCu);  // 004FF2F2 mov esi, [0x00921DBC]
    c.esp = c.esp + 0x28u;  // 004FF2F8 add esp, 0x28
    c.esi = c.esi + 0x888u;  // 004FF2FB add esi, 0x888
    c.edi = c.eax;  // 004FF301 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004FF303 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 004FF308 jnbe 0x004FF315
        Push(c, 0x4u);  // 004FF30A push 0x04
        Push(c, 0x1u);  // 004FF30C push 0x01
        c.ecx = c.esi;  // 004FF30E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004FF315);  // 004FF310 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004FF315 mov esi, [esi]
    c.ecx = c.esp + 0x10u;  // 004FF317 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 004FF31B mov [esi], edi
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 004FF31D mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x004FF327);  // 004FF322 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004FF327 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 004FF32B mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x004FF335);  // 004FF330 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004FF335 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 004FF339 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FF346);  // 004FF341 call 0x0011D640
    c.ecx = R32(c.esp + 0x4Cu);  // 004FF346 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 004FF34A pop edi
    c.esi = Pop(c);  // 004FF34B pop esi
    W32(c.fs_base, c.ecx);  // 004FF34C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 004FF353 add esp, 0x50
    return Ret(c);  // 004FF356 ret
}

// BroLvl_kasspass_SaveEvent2Panzers (00501520): a piece of Bro_kasserine_pass_ev3__KillEmplacedStuart (+0x100); the event 2 Panzers' origins and angles saved for checkpoint chk2; the texts e2_panzer_, origin, angles, chk2; calls ScrString_AppendInt, ScriptString_ConcatText, ScriptString_Release, DynArray_Resize, Scr_HashScriptString, ScriptString_FromText; the script interface's 0x922B20, 0x922334, 0x922BA0, 0x922320; a loop; an SEH frame
void BroLvl_kasspass_SaveEvent2Panzers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00501520 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00501526 push 0xFFFFFFFF
    Push(c, 0x3471ECu);  // 00501528 push 0x3471EC
    Push(c, c.eax);  // 0050152D push eax
    c.eax = R32(0x921DBCu);  // 0050152E mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 00501533 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0x890u);  // 0050153A mov eax, [eax+0x890]
    c.esp = c.esp - 0x48u;  // 00501540 sub esp, 0x48
    c.ecx = 0u;  // 00501543 xor ecx, ecx
    Push(c, c.esi);  // 00501545 push esi
    c.esi = 0u;  // 00501546 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0050154A setnle cl
    c.eax = c.ecx;  // 0050154D mov eax, ecx
    if (c.eax == 0) goto loc_005016F9;  // 00501551 jz 0x005016F9
    Push(c, c.ebx);  // 00501557 push ebx
    Push(c, c.ebp);  // 00501558 push ebp
    Push(c, c.edi);  // 00501559 push edi
    c.ebx = c.ebx;  // 0050155A lea ebx, [ebx]
loc_00501560:
    Push(c, c.esi);  // 00501560 push esi
    c.edx = c.esp + 0x1Cu;  // 00501561 lea edx, [esp+0x1C]
    Push(c, 0x80092Cu);  // 00501565 push 0x80092C
    Push(c, c.edx);  // 0050156A push edx
    CallAt(c, 0x0011A7D0, 0x00501570);  // 0050156B call 0x0011A7D0
    Push(c, 0x82B1B8u);  // 00501570 push 0x82B1B8
    Push(c, c.eax);  // 00501575 push eax
    c.eax = c.esp + 0x24u;  // 00501576 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0050157A push eax
    W32(c.esp + 0x78u, 0x0u);  // 0050157B mov dword ptr [esp+0x78], 0x00
    CallAt(c, 0x0011EEC0, 0x00501588);  // 00501583 call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 00501588 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0050158B lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0050158F mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x00501599);  // 00501594 call 0x0011D640
    Push(c, 0x833AA8u);  // 00501599 push 0x833AA8
    c.ecx = c.esp + 0x14u;  // 0050159E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005015A2 push ecx
    c.edx = c.esp + 0x1Cu;  // 005015A3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005015A7 push edx
    CallAt(c, 0x0011EEC0, 0x005015AD);  // 005015A8 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 005015AD add esp, 0x0C
    c.ebp = c.eax;  // 005015B0 mov ebp, eax
    c.edi = R32(0x921DBCu);  // 005015B2 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x890u);  // 005015B8 mov eax, [edi+0x890]
    c.edi = c.edi + 0x888u;  // 005015BE add edi, 0x888
    ua = c.esi; ub = c.eax;
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 005015C6 mov byte ptr [esp+0x60], 0x03
    if (ua >= ub) {  // 005015CB jb 0x005015DC
        c.eax = c.esi + 0x4u;  // 005015CD lea eax, [esi+0x04]
        Push(c, c.eax);  // 005015D0 push eax
        c.ecx = c.esi + 0x1u;  // 005015D1 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005015D4 push ecx
        c.ecx = c.edi;  // 005015D5 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005015DC);  // 005015D7 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005015DC mov eax, [edi]
    c.ebx = c.esi * 4;  // 005015DE lea ebx, [esi*4]
    c.edx = R32(c.eax + c.ebx * 1);  // 005015E5 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005015E8 add eax, ebx
    Push(c, c.edx);  // 005015EA push edx
    c.eax = c.esp + 0x44u;  // 005015EB lea eax, [esp+0x44]
    Push(c, c.eax);  // 005015EF push eax
    CallAt(c, R32(0x922B20u), 0x005015F6);  // 005015F0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005015F6 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 005015F8 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 005015FC mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 005015FF mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00501603 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x28u;  // 00501606 lea ecx, [esp+0x28]
    Push(c, c.ebp);  // 0050160A push ebp
    Push(c, c.ecx);  // 0050160B push ecx
    W32(c.esp + 0x40u, c.eax);  // 0050160C mov [esp+0x40], eax
    CallAt(c, 0x0011D8B0, 0x00501615);  // 00501610 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00501615 mov eax, [eax]
    c.edx = c.esp + 0x38u;  // 00501617 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0050161B push edx
    Push(c, c.eax);  // 0050161C push eax
    CallAt(c, R32(0x922334u), 0x00501623);  // 0050161D call [0x00922334]
    c.esp = c.esp + 0x18u;  // 00501623 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00501626 lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0050162A mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x00501634);  // 0050162F call 0x0011D640
    Push(c, 0x833AA0u);  // 00501634 push 0x833AA0
    c.eax = c.esp + 0x14u;  // 00501639 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0050163D push eax
    c.ecx = c.esp + 0x24u;  // 0050163E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00501642 push ecx
    CallAt(c, 0x0011EEC0, 0x00501648);  // 00501643 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 00501648 add esp, 0x0C
    c.ebp = c.eax;  // 0050164B mov ebp, eax
    c.edi = R32(0x921DBCu);  // 0050164D mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x890u);  // 00501653 mov eax, [edi+0x890]
    c.edi = c.edi + 0x888u;  // 00501659 add edi, 0x888
    ua = c.esi; ub = c.eax;
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 00501661 mov byte ptr [esp+0x60], 0x04
    if (ua >= ub) {  // 00501666 jb 0x00501677
        c.edx = c.esi + 0x4u;  // 00501668 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0050166B push edx
        c.eax = c.esi + 0x1u;  // 0050166C lea eax, [esi+0x01]
        Push(c, c.eax);  // 0050166F push eax
        c.ecx = c.edi;  // 00501670 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00501677);  // 00501672 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 00501677 mov edi, [edi]
    c.ecx = R32(c.edi + c.ebx * 1);  // 00501679 mov ecx, [edi+ebx*1]
    c.edi = c.edi + c.ebx;  // 0050167C add edi, ebx
    Push(c, c.ecx);  // 0050167E push ecx
    c.edx = c.esp + 0x50u;  // 0050167F lea edx, [esp+0x50]
    Push(c, c.edx);  // 00501683 push edx
    CallAt(c, R32(0x922BA0u), 0x0050168A);  // 00501684 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0050168A mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0050168C mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00501690 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00501693 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00501697 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 0050169A lea ecx, [esp+0x2C]
    Push(c, c.ebp);  // 0050169E push ebp
    Push(c, c.ecx);  // 0050169F push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 005016A0 mov [esp+0x4C], eax
    CallAt(c, 0x0011D8B0, 0x005016A9);  // 005016A4 call 0x0011D8B0
    c.eax = R32(c.eax);  // 005016A9 mov eax, [eax]
    c.edx = c.esp + 0x44u;  // 005016AB lea edx, [esp+0x44]
    Push(c, c.edx);  // 005016AF push edx
    Push(c, c.eax);  // 005016B0 push eax
    CallAt(c, R32(0x922334u), 0x005016B7);  // 005016B1 call [0x00922334]
    c.esp = c.esp + 0x18u;  // 005016B7 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 005016BA lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 005016BE mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x005016C8);  // 005016C3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005016C8 lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 005016CC mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005016D9);  // 005016D4 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 005016D9 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x890u);  // 005016DE mov eax, [eax+0x890]
    c.ecx = 0u;  // 005016E4 xor ecx, ecx
    c.esi = c.esi + 1u;  // 005016E6 inc esi
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005016E9 setl cl
    c.eax = c.ecx;  // 005016EC mov eax, ecx
    if (c.eax != 0) goto loc_00501560;  // 005016F0 jnz 0x00501560
    c.edi = Pop(c);  // 005016F6 pop edi
    c.ebp = Pop(c);  // 005016F7 pop ebp
    c.ebx = Pop(c);  // 005016F8 pop ebx
loc_005016F9:
    Push(c, 0x800C98u);  // 005016F9 push 0x800C98
    c.ecx = c.esp + 0xCu;  // 005016FE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00501707);  // 00501702 call 0x0011EB50
    c.eax = R32(c.esp + 0x8u);  // 00501707 mov eax, [esp+0x08]
    ua = c.eax;
    W32(c.esp + 0x54u, 0x5u);  // 0050170D mov dword ptr [esp+0x54], 0x05
    c.esi = Pop(c);  // 00501715 pop esi
    if (ua != 0) {  // 00501716 jz 0x0050171D
        c.eax = c.eax + 0x6u;  // 00501718 add eax, 0x06
        goto loc_0050171F;  // 0050171B jmp 0x0050171F
    }
    c.eax = 0u;  // 0050171D xor eax, eax
loc_0050171F:
    Push(c, c.eax);  // 0050171F push eax
    CallAt(c, R32(0x922320u), 0x00501726);  // 00501720 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00501726 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 00501729 lea ecx, [esp+0x04]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 0050172D mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050173A);  // 00501735 call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 0050173A mov ecx, [esp+0x48]
    W32(c.fs_base, c.ecx);  // 0050173E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x54u;  // 00501745 add esp, 0x54
    return Ret(c);  // 00501748 ret
}

// BroLvl_kasserine_pass_Event4RuinsGuys (00501800): the texts e4_ramp_guys, e4_ruins_guys_a1, e4_ruins_guys_1, e4_ruins_guys_2, e4_ruins_guys_3, e4_mgnest_guys_1; calls DynArray_ReserveString_PROLOGUE, ScriptString_SetText, Scr_GetArgStrings, DynArray_Resize, Scr_Free, ScriptString_Release; the script interface's 0x922210, 0x922B90, 0x922558; a loop; an SEH frame
void BroLvl_kasserine_pass_Event4RuinsGuys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00501800 push 0xFFFFFFFF
    Push(c, 0x347206u);  // 00501802 push 0x347206
    c.eax = R32(c.fs_base);  // 00501807 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050180D push eax
    W32(c.fs_base, c.esp);  // 0050180E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00501815 sub esp, 0x28
    Push(c, c.ebp);  // 00501818 push ebp
    Push(c, c.esi);  // 00501819 push esi
    c.esi = 0u;  // 0050181A xor esi, esi
    Push(c, c.edi);  // 0050181C push edi
    W32(c.esp + 0x10u, c.esi);  // 0050181D mov [esp+0x10], esi
    W32(c.esp + 0x14u, c.esi);  // 00501821 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.esi);  // 00501825 mov [esp+0x18], esi
    Push(c, 0x4u);  // 00501829 push 0x04
    Push(c, 0x1u);  // 0050182B push 0x01
    c.ecx = c.esp + 0x18u;  // 0050182D lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.esi);  // 00501831 mov [esp+0x44], esi
    CallAt(c, 0x0045C2E0, 0x0050183A);  // 00501835 call 0x0045C2E0
    c.ebp = R32(c.esp + 0x10u);  // 0050183A mov ebp, [esp+0x10]
    Push(c, 0x800D1Cu);  // 0050183E push 0x800D1C
    c.ecx = c.ebp;  // 00501843 mov ecx, ebp
    CallAt(c, 0x0011DD20, 0x0050184A);  // 00501845 call 0x0011DD20
    c.edi = R32(c.esp + 0x18u);  // 0050184A mov edi, [esp+0x18]
    if (c.edi > 0x1u) {  // 00501851 jbe 0x00501858
        c.ecx = c.ebp + 0x4u;  // 00501853 lea ecx, [ebp+0x04]
        goto loc_00501874;  // 00501856 jmp 0x00501874
    }
    Push(c, 0x5u);  // 00501858 push 0x05
    Push(c, 0x2u);  // 0050185A push 0x02
    c.ecx = c.esp + 0x18u;  // 0050185C lea ecx, [esp+0x18]
    CallAt(c, 0x0045C2E0, 0x00501865);  // 00501860 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x10u);  // 00501865 mov ecx, [esp+0x10]
    c.edi = R32(c.esp + 0x18u);  // 00501869 mov edi, [esp+0x18]
    c.ebp = R32(c.esp + 0x10u);  // 0050186D mov ebp, [esp+0x10]
    c.ecx = c.ecx + 0x4u;  // 00501871 add ecx, 0x04
loc_00501874:
    Push(c, 0x800D08u);  // 00501874 push 0x800D08
    CallAt(c, 0x0011DD20, 0x0050187E);  // 00501879 call 0x0011DD20
    if (c.edi > 0x2u) {  // 00501881 jbe 0x00501888
        c.ecx = c.ebp + 0x8u;  // 00501883 lea ecx, [ebp+0x08]
        goto loc_005018A4;  // 00501886 jmp 0x005018A4
    }
    Push(c, 0x6u);  // 00501888 push 0x06
    Push(c, 0x3u);  // 0050188A push 0x03
    c.ecx = c.esp + 0x18u;  // 0050188C lea ecx, [esp+0x18]
    CallAt(c, 0x0045C2E0, 0x00501895);  // 00501890 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x10u);  // 00501895 mov ecx, [esp+0x10]
    c.edi = R32(c.esp + 0x18u);  // 00501899 mov edi, [esp+0x18]
    c.ebp = R32(c.esp + 0x10u);  // 0050189D mov ebp, [esp+0x10]
    c.ecx = c.ecx + 0x8u;  // 005018A1 add ecx, 0x08
loc_005018A4:
    Push(c, 0x800CF8u);  // 005018A4 push 0x800CF8
    CallAt(c, 0x0011DD20, 0x005018AE);  // 005018A9 call 0x0011DD20
    if (c.edi > 0x3u) {  // 005018B1 jbe 0x005018B8
        c.ecx = c.ebp + 0xCu;  // 005018B3 lea ecx, [ebp+0x0C]
        goto loc_005018D4;  // 005018B6 jmp 0x005018D4
    }
    Push(c, 0x7u);  // 005018B8 push 0x07
    Push(c, 0x4u);  // 005018BA push 0x04
    c.ecx = c.esp + 0x18u;  // 005018BC lea ecx, [esp+0x18]
    CallAt(c, 0x0045C2E0, 0x005018C5);  // 005018C0 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x10u);  // 005018C5 mov ecx, [esp+0x10]
    c.edi = R32(c.esp + 0x18u);  // 005018C9 mov edi, [esp+0x18]
    c.ebp = R32(c.esp + 0x10u);  // 005018CD mov ebp, [esp+0x10]
    c.ecx = c.ecx + 0xCu;  // 005018D1 add ecx, 0x0C
loc_005018D4:
    Push(c, 0x800CE8u);  // 005018D4 push 0x800CE8
    CallAt(c, 0x0011DD20, 0x005018DE);  // 005018D9 call 0x0011DD20
    if (c.edi > 0x4u) {  // 005018E1 jbe 0x005018E8
        c.ecx = c.ebp + 0x10u;  // 005018E3 lea ecx, [ebp+0x10]
        goto loc_00501904;  // 005018E6 jmp 0x00501904
    }
    Push(c, 0x8u);  // 005018E8 push 0x08
    Push(c, 0x5u);  // 005018EA push 0x05
    c.ecx = c.esp + 0x18u;  // 005018EC lea ecx, [esp+0x18]
    CallAt(c, 0x0045C2E0, 0x005018F5);  // 005018F0 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x10u);  // 005018F5 mov ecx, [esp+0x10]
    c.edi = R32(c.esp + 0x18u);  // 005018F9 mov edi, [esp+0x18]
    c.ebp = R32(c.esp + 0x10u);  // 005018FD mov ebp, [esp+0x10]
    c.ecx = c.ecx + 0x10u;  // 00501901 add ecx, 0x10
loc_00501904:
    Push(c, 0x800CD8u);  // 00501904 push 0x800CD8
    CallAt(c, 0x0011DD20, 0x0050190E);  // 00501909 call 0x0011DD20
    if (c.edi > 0x5u) {  // 00501911 jbe 0x00501918
        c.ecx = c.ebp + 0x14u;  // 00501913 lea ecx, [ebp+0x14]
        goto loc_00501934;  // 00501916 jmp 0x00501934
    }
    Push(c, 0x9u);  // 00501918 push 0x09
    Push(c, 0x6u);  // 0050191A push 0x06
    c.ecx = c.esp + 0x18u;  // 0050191C lea ecx, [esp+0x18]
    CallAt(c, 0x0045C2E0, 0x00501925);  // 00501920 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x10u);  // 00501925 mov ecx, [esp+0x10]
    c.edi = R32(c.esp + 0x18u);  // 00501929 mov edi, [esp+0x18]
    c.ebp = R32(c.esp + 0x10u);  // 0050192D mov ebp, [esp+0x10]
    c.ecx = c.ecx + 0x14u;  // 00501931 add ecx, 0x14
loc_00501934:
    Push(c, c.ebx);  // 00501934 push ebx
    Push(c, 0x800CC4u);  // 00501935 push 0x800CC4
    CallAt(c, 0x0011DD20, 0x0050193F);  // 0050193A call 0x0011DD20
    c.eax = 0u;  // 0050193F xor eax, eax
    c.ebx = 0u;  // 00501941 xor ebx, ebx
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 00501945 setnle al
    if (c.eax == c.esi) goto loc_00501ACE;  // 0050194A jz 0x00501ACE
loc_00501950:
    W32(c.esp + 0x20u, c.esi);  // 00501950 mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 00501954 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 00501958 mov [esp+0x28], esi
    ua = c.ebx; ub = c.edi;
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0050195E mov byte ptr [esp+0x40], 0x01
    if (ua < ub) {  // 00501963 jnb 0x0050196B
        c.eax = c.ebp + c.ebx * 4;  // 00501965 lea eax, [ebp+ebx*4]
        goto loc_00501989;  // 00501969 jmp 0x00501989
    }
    c.eax = c.ebx + 0x1u;  // 0050196B lea eax, [ebx+0x01]
    c.ecx = c.eax + 0x3u;  // 0050196E lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00501971 push ecx
    Push(c, c.eax);  // 00501972 push eax
    c.ecx = c.esp + 0x1Cu;  // 00501973 lea ecx, [esp+0x1C]
    CallAt(c, 0x0045C2E0, 0x0050197C);  // 00501977 call 0x0045C2E0
    c.edx = R32(c.esp + 0x14u);  // 0050197C mov edx, [esp+0x14]
    c.edi = R32(c.esp + 0x1Cu);  // 00501980 mov edi, [esp+0x1C]
    c.eax = c.edx + c.ebx * 4;  // 00501984 lea eax, [edx+ebx*4]
    c.ebp = c.edx;  // 00501987 mov ebp, edx
loc_00501989:
    Push(c, c.esi);  // 00501989 push esi
    c.ecx = c.esp + 0x24u;  // 0050198A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0050198E push ecx
    c.ecx = 0x2D36ED4Eu;  // 0050198F mov ecx, 0x2D36ED4E
    Push(c, c.ecx);  // 00501994 push ecx
    Push(c, c.eax);  // 00501995 push eax
    CallAt(c, 0x0011F5D0, 0x0050199B);  // 00501996 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x38u);  // 0050199B mov ecx, [esp+0x38]
    c.eax = 0u;  // 0050199F xor eax, eax
    c.esp = c.esp + 0x10u;  // 005019A1 add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 005019A6 setnle al
    if (c.eax == c.esi) goto loc_00501AA8;  // 005019AB jz 0x00501AA8
    c.edi = 0u;  // 005019B1 xor edi, edi
    c.esi = 0x1u;  // 005019B3 mov esi, 0x01
loc_005019B8:
    c.ebp = c.esi - 0x1u;  // 005019B8 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 005019BD jnb 0x005019C8
        c.edx = R32(c.esp + 0x20u);  // 005019BF mov edx, [esp+0x20]
        c.eax = c.edi + c.edx * 1;  // 005019C3 lea eax, [edi+edx*1]
        goto loc_005019DD;  // 005019C6 jmp 0x005019DD
    }
    c.eax = c.esi + 0x3u;  // 005019C8 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005019CB push eax
    Push(c, c.esi);  // 005019CC push esi
    c.ecx = c.esp + 0x28u;  // 005019CD lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005019D6);  // 005019D1 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 005019D6 mov ecx, [esp+0x20]
    c.eax = c.edi + c.ecx * 1;  // 005019DA lea eax, [edi+ecx*1]
loc_005019DD:
    c.eax = R32(c.eax);  // 005019DD mov eax, [eax]
    Push(c, c.eax);  // 005019DF push eax
    CallAt(c, R32(0x922210u), 0x005019E6);  // 005019E0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005019E6 add esp, 0x04
    if (c.eax == 0) goto loc_00501A82;  // 005019EB jz 0x00501A82
    c.xmm[0] = X86Xmm{};  // 005019F1 xorps xmm0, xmm0
    ua = c.ebp; ub = R32(c.esp + 0x28u);
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005019F8 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005019FE movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00501A04 movss [esp+0x34], xmm0
    if (ua < ub) {  // 00501A0A jnb 0x00501A15
        c.edx = R32(c.esp + 0x20u);  // 00501A0C mov edx, [esp+0x20]
        c.eax = c.edi + c.edx * 1;  // 00501A10 lea eax, [edi+edx*1]
        goto loc_00501A2A;  // 00501A13 jmp 0x00501A2A
    }
    c.eax = c.esi + 0x3u;  // 00501A15 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00501A18 push eax
    Push(c, c.esi);  // 00501A19 push esi
    c.ecx = c.esp + 0x28u;  // 00501A1A lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00501A23);  // 00501A1E call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 00501A23 mov ecx, [esp+0x20]
    c.eax = c.edi + c.ecx * 1;  // 00501A27 lea eax, [edi+ecx*1]
loc_00501A2A:
    c.edx = R32(c.eax);  // 00501A2A mov edx, [eax]
    Push(c, c.edx);  // 00501A2C push edx
    CallAt(c, R32(0x922B90u), 0x00501A33);  // 00501A2D call [0x00922B90]
    c.eax = c.eax + 0x1F8A8u;  // 00501A33 add eax, 0x1F8A8
    W32(c.esp + 0x14u, c.eax);  // 00501A38 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x2Cu);  // 00501A3C mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00501A40 add esp, 0x04
    if (c.ebp < c.eax) {  // 00501A45 jnb 0x00501A4F
        c.eax = R32(c.esp + 0x20u);  // 00501A47 mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 00501A4B add eax, edi
        goto loc_00501A64;  // 00501A4D jmp 0x00501A64
    }
    c.ecx = c.esi + 0x3u;  // 00501A4F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00501A52 push ecx
    Push(c, c.esi);  // 00501A53 push esi
    c.ecx = c.esp + 0x28u;  // 00501A54 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00501A5D);  // 00501A58 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 00501A5D mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 00501A61 lea eax, [edi+edx*1]
loc_00501A64:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00501A64 fild [esp+0x10]
    c.eax = R32(c.eax);  // 00501A68 mov eax, [eax]
    c.ecx = c.esp + 0x2Cu;  // 00501A6A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00501A6E push ecx
    FstpF(c, c.esp + 0x14u);  // 00501A6F fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 00501A73 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00501A77 push edx
    Push(c, c.eax);  // 00501A78 push eax
    CallAt(c, R32(0x922558u), 0x00501A7F);  // 00501A79 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 00501A7F add esp, 0x0C
loc_00501A82:
    c.ecx = R32(c.esp + 0x28u);  // 00501A82 mov ecx, [esp+0x28]
    c.esi = c.esi + 1u;  // 00501A86 inc esi
    c.edx = 0u;  // 00501A87 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00501A89 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00501A8C add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00501A91 setl dl
    c.eax = c.edx;  // 00501A94 mov eax, edx
    if (c.eax != 0) goto loc_005019B8;  // 00501A98 jnz 0x005019B8
    c.edi = R32(c.esp + 0x1Cu);  // 00501A9E mov edi, [esp+0x1C]
    c.ebp = R32(c.esp + 0x14u);  // 00501AA2 mov ebp, [esp+0x14]
    c.esi = 0u;  // 00501AA6 xor esi, esi
loc_00501AA8:
    c.eax = R32(c.esp + 0x20u);  // 00501AA8 mov eax, [esp+0x20]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 00501AAE mov byte ptr [esp+0x40], 0x00
    if (ua != ub) {  // 00501AB3 jz 0x00501ABE
        Push(c, c.eax);  // 00501AB5 push eax
        CallAt(c, 0x002F5E10, 0x00501ABB);  // 00501AB6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00501ABB add esp, 0x04
    }
    c.ebx = c.ebx + 1u;  // 00501ABE inc ebx
    c.eax = 0u;  // 00501ABF xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(c.edi)) ? 1u : 0u);  // 00501AC3 setl al
    if (c.eax != c.esi) goto loc_00501950;  // 00501AC8 jnz 0x00501950
loc_00501ACE:
    ua = c.ebp; ub = c.esi;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00501AD0 mov dword ptr [esp+0x40], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00501AD8 pop ebx
    if (ua == ub) goto loc_00501AFC;  // 00501AD9 jz 0x00501AFC
    c.edi = c.ebp + c.edi * 4;  // 00501ADB lea edi, [ebp+edi*4]
    ua = c.ebp; ub = c.edi;
    c.esi = c.ebp;  // 00501AE1 mov esi, ebp
    if (ua == ub) goto loc_00501AF3;  // 00501AE3 jz 0x00501AF3
loc_00501AE5:
    c.ecx = c.esi;  // 00501AE5 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00501AEC);  // 00501AE7 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00501AEC add esi, 0x04
    if (c.esi != c.edi) goto loc_00501AE5;  // 00501AF1 jnz 0x00501AE5
loc_00501AF3:
    Push(c, c.ebp);  // 00501AF3 push ebp
    CallAt(c, 0x002F5E10, 0x00501AF9);  // 00501AF4 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00501AF9 add esp, 0x04
loc_00501AFC:
    c.ecx = R32(c.esp + 0x34u);  // 00501AFC mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 00501B00 pop edi
    c.esi = Pop(c);  // 00501B01 pop esi
    c.ebp = Pop(c);  // 00501B02 pop ebp
    W32(c.fs_base, c.ecx);  // 00501B03 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 00501B0A add esp, 0x34
    return Ret(c);  // 00501B0D ret
}

// BroLvl_kasspass_E4SecondMgNestGermans (00502860): the e4_second_mg_nest_germans_0 entity and its target found by targetname; the texts e4_second_mg_nest_germans_0, targetname; calls ScriptString_FromText, ScrHandle_GetString2B48, ScriptString_Release, ScrHandle_GetString2AA0; the script interface's 0x9221C4, 0x9221CC, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasspass_E4SecondMgNestGermans(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00502860 push 0xFFFFFFFF
    Push(c, 0x347310u);  // 00502862 push 0x347310
    c.eax = R32(c.fs_base);  // 00502867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050286D push eax
    W32(c.fs_base, c.esp);  // 0050286E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00502875 sub esp, 0x10
    Push(c, 0x800430u);  // 00502878 push 0x800430
    c.ecx = c.esp + 0x8u;  // 0050287D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00502886);  // 00502881 call 0x0011EB50
    Push(c, 0x0u);  // 00502886 push 0x00
    Push(c, 0x0u);  // 00502888 push 0x00
    Push(c, 0x0u);  // 0050288A push 0x00
    c.eax = c.esp + 0x10u;  // 0050288C lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00502890 push 0xD786B4C
    Push(c, c.eax);  // 00502895 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00502896 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005028A4);  // 0050289E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005028A4 add esp, 0x14
    Push(c, 0x82DDA8u);  // 005028A7 push 0x82DDA8
    c.ecx = c.esp + 0x4u;  // 005028AC lea ecx, [esp+0x04]
    W32(c.esp + 0xCu, c.eax);  // 005028B0 mov [esp+0x0C], eax
    CallAt(c, 0x0011EB50, 0x005028B9);  // 005028B4 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 005028B9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005028BD push ecx
    c.ecx = c.esp + 0xCu;  // 005028BE lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 005028C2 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x00119E50, 0x005028CC);  // 005028C7 call 0x00119E50
    Push(c, 0x0u);  // 005028CC push 0x00
    Push(c, 0x0u);  // 005028CE push 0x00
    c.edx = c.esp + 0x8u;  // 005028D0 lea edx, [esp+0x08]
    Push(c, c.edx);  // 005028D4 push edx
    Push(c, c.eax);  // 005028D5 push eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 005028D6 mov byte ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221CCu), 0x005028E1);  // 005028DB call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005028E1 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 005028E7 jnz 0x005028EB
        c.eax = 0u;  // 005028E9 xor eax, eax
    }
    Push(c, c.edi);  // 005028EB push edi
    c.ecx = c.esp + 0x10u;  // 005028EC lea ecx, [esp+0x10]
    W32(c.esp + 0xCu, c.eax);  // 005028F0 mov [esp+0x0C], eax
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 005028F4 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D640, 0x005028FE);  // 005028F9 call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 005028FE lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00502902 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0050290C);  // 00502907 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 0050290C lea eax, [esp+0x10]
    Push(c, c.eax);  // 00502910 push eax
    c.ecx = c.esp + 0x10u;  // 00502911 lea ecx, [esp+0x10]
    CallAt(c, 0x00119A80, 0x0050291A);  // 00502915 call 0x00119A80
    Push(c, 0x0u);  // 0050291A push 0x00
    Push(c, 0x0u);  // 0050291C push 0x00
    Push(c, 0x0u);  // 0050291E push 0x00
    Push(c, 0xD786B4Cu);  // 00502920 push 0xD786B4C
    Push(c, c.eax);  // 00502925 push eax
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 00502926 mov byte ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221C4u), 0x00502931);  // 0050292B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00502931 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00502934 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00502938 mov edi, eax
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0050293A mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x00502944);  // 0050293F call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00502944 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 0050294B jz 0x00502952
        c.eax = c.eax + 0x4u;  // 0050294D add eax, 0x04
        goto loc_00502954;  // 00502950 jmp 0x00502954
    }
    c.eax = 0u;  // 00502952 xor eax, eax
loc_00502954:
    Push(c, c.esi);  // 00502954 push esi
    c.esi = R32(c.eax);  // 00502955 mov esi, [eax]
    Push(c, 0xCu);  // 00502957 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050295F);  // 00502959 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050295F add esp, 0x04
    if (c.eax != 0) {  // 00502964 jz 0x00502978
        W32(c.eax, 0x7F5BA0u);  // 00502966 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F5BE0u);  // 0050296C mov dword ptr [eax+0x04], 0x4F5BE0
        W32(c.eax + 0x8u, c.esi);  // 00502973 mov [eax+0x08], esi
        goto loc_0050297A;  // 00502976 jmp 0x0050297A
    }
    c.eax = 0u;  // 00502978 xor eax, eax
loc_0050297A:
    Push(c, 0x0u);  // 0050297A push 0x00
    Push(c, c.eax);  // 0050297C push eax
    Push(c, c.esi);  // 0050297D push esi
    Push(c, 0x0u);  // 0050297E push 0x00
    Push(c, 0x0u);  // 00502980 push 0x00
    Push(c, 0x0u);  // 00502982 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050298A);  // 00502984 call [0x0092216C]
    Push(c, 0xCu);  // 0050298A push 0x0C
    CallAt(c, R32(0x922928u), 0x00502992);  // 0050298C call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00502992 add esp, 0x1C
    ua = c.eax;
    c.esi = Pop(c);  // 00502997 pop esi
    if (ua != 0) {  // 00502998 jz 0x005029AC
        W32(c.eax, 0x7F5BA0u);  // 0050299A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4FB930u);  // 005029A0 mov dword ptr [eax+0x04], 0x4FB930
        W32(c.eax + 0x8u, c.edi);  // 005029A7 mov [eax+0x08], edi
        goto loc_005029AE;  // 005029AA jmp 0x005029AE
    }
    c.eax = 0u;  // 005029AC xor eax, eax
loc_005029AE:
    Push(c, 0x0u);  // 005029AE push 0x00
    Push(c, c.eax);  // 005029B0 push eax
    Push(c, c.edi);  // 005029B1 push edi
    Push(c, 0x0u);  // 005029B2 push 0x00
    Push(c, 0x0u);  // 005029B4 push 0x00
    Push(c, 0x0u);  // 005029B6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005029BE);  // 005029B8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005029BE add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 005029C1 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005029C5 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005029D2);  // 005029CD call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 005029D2 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 005029D6 pop edi
    W32(c.fs_base, c.ecx);  // 005029D7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 005029DE add esp, 0x1C
    return Ret(c);  // 005029E1 ret
}

// BroLvl_kasserine_pass_SaveEvent2Stuarts (00502A60): the texts e2_stuart_, origin, angles, health, chk3; calls ScrString_AppendInt, ScriptString_ConcatText, ScriptString_Release, DynArray_Resize, Scr_HashScriptString, ScriptString_FromText; the script interface's 0x922B20, 0x922334, 0x922BA0, 0x922B90, 0x922338, 0x922320; a loop; an SEH frame
void BroLvl_kasserine_pass_SaveEvent2Stuarts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00502A60 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921DBCu);  // 00502A66 mov ecx, [0x00921DBC]
    Push(c, 0xFFFFFFFFu);  // 00502A6C push 0xFFFFFFFF
    Push(c, 0x34735Cu);  // 00502A6E push 0x34735C
    Push(c, c.eax);  // 00502A73 push eax
    W32(c.fs_base, c.esp);  // 00502A74 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x968u);  // 00502A7B mov eax, [ecx+0x968]
    c.esp = c.esp - 0x50u;  // 00502A81 sub esp, 0x50
    c.edx = 0u;  // 00502A84 xor edx, edx
    Push(c, c.esi);  // 00502A86 push esi
    c.esi = 0u;  // 00502A87 xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00502A8B setnle dl
    c.eax = c.edx;  // 00502A8E mov eax, edx
    if (c.eax == 0) goto loc_00502CB5;  // 00502A92 jz 0x00502CB5
    Push(c, c.ebx);  // 00502A98 push ebx
    Push(c, c.ebp);  // 00502A99 push ebp
    Push(c, c.edi);  // 00502A9A push edi
    goto loc_00502AA0;  // 00502A9B jmp 0x00502AA0
loc_00502AA0:
    Push(c, c.esi);  // 00502AA0 push esi
    c.eax = c.esp + 0x1Cu;  // 00502AA1 lea eax, [esp+0x1C]
    Push(c, 0x800948u);  // 00502AA5 push 0x800948
    Push(c, c.eax);  // 00502AAA push eax
    CallAt(c, 0x0011A7D0, 0x00502AB0);  // 00502AAB call 0x0011A7D0
    Push(c, 0x82B1B8u);  // 00502AB0 push 0x82B1B8
    Push(c, c.eax);  // 00502AB5 push eax
    c.ecx = c.esp + 0x24u;  // 00502AB6 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00502ABA push ecx
    W32(c.esp + 0x80u, 0x0u);  // 00502ABB mov dword ptr [esp+0x80], 0x00
    CallAt(c, 0x0011EEC0, 0x00502ACB);  // 00502AC6 call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 00502ACB add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 00502ACE lea ecx, [esp+0x18]
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00502AD2 mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011D640, 0x00502ADC);  // 00502AD7 call 0x0011D640
    Push(c, 0x833AA8u);  // 00502ADC push 0x833AA8
    c.edx = c.esp + 0x14u;  // 00502AE1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00502AE5 push edx
    c.eax = c.esp + 0x1Cu;  // 00502AE6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00502AEA push eax
    CallAt(c, 0x0011EEC0, 0x00502AF0);  // 00502AEB call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 00502AF0 add esp, 0x0C
    c.ebp = c.eax;  // 00502AF3 mov ebp, eax
    c.edi = R32(0x921DBCu);  // 00502AF5 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x968u);  // 00502AFB mov eax, [edi+0x968]
    c.edi = c.edi + 0x960u;  // 00502B01 add edi, 0x960
    ua = c.esi; ub = c.eax;
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 00502B09 mov byte ptr [esp+0x68], 0x03
    if (ua >= ub) {  // 00502B0E jb 0x00502B1F
        c.ecx = c.esi + 0x4u;  // 00502B10 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00502B13 push ecx
        c.edx = c.esi + 0x1u;  // 00502B14 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00502B17 push edx
        c.ecx = c.edi;  // 00502B18 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00502B1F);  // 00502B1A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00502B1F mov eax, [edi]
    c.ebx = c.esi * 4;  // 00502B21 lea ebx, [esi*4]
    c.eax = c.eax + c.ebx;  // 00502B28 add eax, ebx
    c.eax = R32(c.eax);  // 00502B2A mov eax, [eax]
    Push(c, c.eax);  // 00502B2C push eax
    c.ecx = c.esp + 0x4Cu;  // 00502B2D lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00502B31 push ecx
    CallAt(c, R32(0x922B20u), 0x00502B38);  // 00502B32 call [0x00922B20]
    c.edx = R32(c.eax);  // 00502B38 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00502B3A mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00502B3E mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00502B41 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00502B45 mov edx, [eax+0x08]
    c.eax = c.esp + 0x2Cu;  // 00502B48 lea eax, [esp+0x2C]
    Push(c, c.ebp);  // 00502B4C push ebp
    Push(c, c.eax);  // 00502B4D push eax
    W32(c.esp + 0x48u, c.edx);  // 00502B4E mov [esp+0x48], edx
    CallAt(c, 0x0011D8B0, 0x00502B57);  // 00502B52 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00502B57 mov eax, [eax]
    c.ecx = c.esp + 0x40u;  // 00502B59 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00502B5D push ecx
    Push(c, c.eax);  // 00502B5E push eax
    CallAt(c, R32(0x922334u), 0x00502B65);  // 00502B5F call [0x00922334]
    c.esp = c.esp + 0x18u;  // 00502B65 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00502B68 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00502B6C mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011D640, 0x00502B76);  // 00502B71 call 0x0011D640
    Push(c, 0x833AA0u);  // 00502B76 push 0x833AA0
    c.edx = c.esp + 0x14u;  // 00502B7B lea edx, [esp+0x14]
    Push(c, c.edx);  // 00502B7F push edx
    c.eax = c.esp + 0x24u;  // 00502B80 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00502B84 push eax
    CallAt(c, 0x0011EEC0, 0x00502B8A);  // 00502B85 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 00502B8A add esp, 0x0C
    c.ebp = c.eax;  // 00502B8D mov ebp, eax
    c.edi = R32(0x921DBCu);  // 00502B8F mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x968u);  // 00502B95 mov eax, [edi+0x968]
    c.edi = c.edi + 0x960u;  // 00502B9B add edi, 0x960
    ua = c.esi; ub = c.eax;
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 00502BA3 mov byte ptr [esp+0x68], 0x04
    if (ua >= ub) {  // 00502BA8 jb 0x00502BB9
        c.ecx = c.esi + 0x4u;  // 00502BAA lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00502BAD push ecx
        c.edx = c.esi + 0x1u;  // 00502BAE lea edx, [esi+0x01]
        Push(c, c.edx);  // 00502BB1 push edx
        c.ecx = c.edi;  // 00502BB2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00502BB9);  // 00502BB4 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 00502BB9 mov edi, [edi]
    c.eax = R32(c.edi + c.ebx * 1);  // 00502BBB mov eax, [edi+ebx*1]
    c.edi = c.edi + c.ebx;  // 00502BBE add edi, ebx
    Push(c, c.eax);  // 00502BC0 push eax
    c.ecx = c.esp + 0x58u;  // 00502BC1 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00502BC5 push ecx
    CallAt(c, R32(0x922BA0u), 0x00502BCC);  // 00502BC6 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00502BCC mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 00502BCE mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 00502BD2 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 00502BD5 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 00502BD9 mov edx, [eax+0x08]
    c.eax = c.esp + 0x30u;  // 00502BDC lea eax, [esp+0x30]
    Push(c, c.ebp);  // 00502BE0 push ebp
    Push(c, c.eax);  // 00502BE1 push eax
    W32(c.esp + 0x54u, c.edx);  // 00502BE2 mov [esp+0x54], edx
    CallAt(c, 0x0011D8B0, 0x00502BEB);  // 00502BE6 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00502BEB mov eax, [eax]
    c.ecx = c.esp + 0x4Cu;  // 00502BED lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00502BF1 push ecx
    Push(c, c.eax);  // 00502BF2 push eax
    CallAt(c, R32(0x922334u), 0x00502BF9);  // 00502BF3 call [0x00922334]
    c.esp = c.esp + 0x18u;  // 00502BF9 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00502BFC lea ecx, [esp+0x1C]
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00502C00 mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011D640, 0x00502C0A);  // 00502C05 call 0x0011D640
    Push(c, 0x8367C8u);  // 00502C0A push 0x8367C8
    c.edx = c.esp + 0x14u;  // 00502C0F lea edx, [esp+0x14]
    Push(c, c.edx);  // 00502C13 push edx
    c.eax = c.esp + 0x28u;  // 00502C14 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00502C18 push eax
    CallAt(c, 0x0011EEC0, 0x00502C1E);  // 00502C19 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 00502C1E add esp, 0x0C
    c.ebp = c.eax;  // 00502C21 mov ebp, eax
    c.edi = R32(0x921DBCu);  // 00502C23 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x968u);  // 00502C29 mov eax, [edi+0x968]
    c.edi = c.edi + 0x960u;  // 00502C2F add edi, 0x960
    ua = c.esi; ub = c.eax;
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 00502C37 mov byte ptr [esp+0x68], 0x05
    if (ua >= ub) {  // 00502C3C jb 0x00502C4D
        c.ecx = c.esi + 0x4u;  // 00502C3E lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00502C41 push ecx
        c.edx = c.esi + 0x1u;  // 00502C42 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00502C45 push edx
        c.ecx = c.edi;  // 00502C46 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00502C4D);  // 00502C48 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 00502C4D mov edi, [edi]
    c.eax = R32(c.edi + c.ebx * 1);  // 00502C4F mov eax, [edi+ebx*1]
    c.edi = c.edi + c.ebx;  // 00502C52 add edi, ebx
    Push(c, c.eax);  // 00502C54 push eax
    CallAt(c, R32(0x922B90u), 0x00502C5B);  // 00502C55 call [0x00922B90]
    c.ecx = c.esp + 0x30u;  // 00502C5B lea ecx, [esp+0x30]
    Push(c, c.ebp);  // 00502C5F push ebp
    Push(c, c.ecx);  // 00502C60 push ecx
    c.edi = c.eax;  // 00502C61 mov edi, eax
    CallAt(c, 0x0011D8B0, 0x00502C68);  // 00502C63 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00502C68 mov eax, [eax]
    Push(c, c.edi);  // 00502C6A push edi
    Push(c, c.eax);  // 00502C6B push eax
    CallAt(c, R32(0x922338u), 0x00502C72);  // 00502C6C call [0x00922338]
    c.esp = c.esp + 0x14u;  // 00502C72 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00502C75 lea ecx, [esp+0x20]
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00502C79 mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011D640, 0x00502C83);  // 00502C7E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00502C83 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 00502C87 mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00502C94);  // 00502C8F call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 00502C94 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x968u);  // 00502C9A mov eax, [ecx+0x968]
    c.edx = 0u;  // 00502CA0 xor edx, edx
    c.esi = c.esi + 1u;  // 00502CA2 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00502CA5 setl dl
    c.eax = c.edx;  // 00502CA8 mov eax, edx
    if (c.eax != 0) goto loc_00502AA0;  // 00502CAC jnz 0x00502AA0
    c.edi = Pop(c);  // 00502CB2 pop edi
    c.ebp = Pop(c);  // 00502CB3 pop ebp
    c.ebx = Pop(c);  // 00502CB4 pop ebx
loc_00502CB5:
    c.eax = R32(c.ecx + 0x9B4u);  // 00502CB5 mov eax, [ecx+0x9B4]
    Push(c, c.eax);  // 00502CBB push eax
    c.ecx = c.esp + 0x4Cu;  // 00502CBC lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00502CC0 push ecx
    CallAt(c, R32(0x922B20u), 0x00502CC7);  // 00502CC1 call [0x00922B20]
    c.edx = R32(c.eax);  // 00502CC7 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00502CC9 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00502CCD mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00502CD0 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00502CD4 mov edx, [eax+0x08]
    c.eax = c.esp + 0x38u;  // 00502CD7 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00502CDB push eax
    Push(c, 0xD2BD8EE8u);  // 00502CDC push 0xD2BD8EE8
    W32(c.esp + 0x48u, c.edx);  // 00502CE1 mov [esp+0x48], edx
    CallAt(c, R32(0x922334u), 0x00502CEB);  // 00502CE5 call [0x00922334]
    c.ecx = R32(0x921DBCu);  // 00502CEB mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9B4u);  // 00502CF1 mov edx, [ecx+0x9B4]
    Push(c, c.edx);  // 00502CF7 push edx
    c.eax = c.esp + 0x5Cu;  // 00502CF8 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00502CFC push eax
    CallAt(c, R32(0x922BA0u), 0x00502D03);  // 00502CFD call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00502D03 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 00502D05 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 00502D09 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x48u;  // 00502D0C lea ecx, [esp+0x48]
    W32(c.esp + 0x4Cu, c.edx);  // 00502D10 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 00502D14 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00502D17 push ecx
    Push(c, 0xCF7AA375u);  // 00502D18 push 0xCF7AA375
    W32(c.esp + 0x58u, c.eax);  // 00502D1D mov [esp+0x58], eax
    CallAt(c, R32(0x922334u), 0x00502D27);  // 00502D21 call [0x00922334]
    c.esp = c.esp + 0x20u;  // 00502D27 add esp, 0x20
    Push(c, 0x800E5Cu);  // 00502D2A push 0x800E5C
    c.ecx = c.esp + 0xCu;  // 00502D2F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00502D38);  // 00502D33 call 0x0011EB50
    c.eax = R32(c.esp + 0x8u);  // 00502D38 mov eax, [esp+0x08]
    ua = c.eax;
    W32(c.esp + 0x5Cu, 0x6u);  // 00502D3E mov dword ptr [esp+0x5C], 0x06
    c.esi = Pop(c);  // 00502D46 pop esi
    if (ua != 0) {  // 00502D47 jz 0x00502D4E
        c.eax = c.eax + 0x6u;  // 00502D49 add eax, 0x06
        goto loc_00502D50;  // 00502D4C jmp 0x00502D50
    }
    c.eax = 0u;  // 00502D4E xor eax, eax
loc_00502D50:
    Push(c, c.eax);  // 00502D50 push eax
    CallAt(c, R32(0x922320u), 0x00502D57);  // 00502D51 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00502D57 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 00502D5A lea ecx, [esp+0x04]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 00502D5E mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00502D6B);  // 00502D66 call 0x0011D640
    c.ecx = R32(c.esp + 0x50u);  // 00502D6B mov ecx, [esp+0x50]
    W32(c.fs_base, c.ecx);  // 00502D6F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x5Cu;  // 00502D76 add esp, 0x5C
    return Ret(c);  // 00502D79 ret
}

// BroLvl_kasserine_pass_SaveEvent2Stuarts_Loop (00502A9D): a piece of BroLvl_kasserine_pass_SaveEvent2Stuarts (+0x3D); the loop of BroLvl_kasserine_pass_SaveEvent2Stuarts; the texts e2_stuart_, origin, angles, health, chk3; calls ScrString_AppendInt, ScriptString_ConcatText, ScriptString_Release, DynArray_Resize, Scr_HashScriptString, ScriptString_FromText; the script interface's 0x922B20, 0x922334, 0x922BA0, 0x922B90, 0x922338, 0x922320; a loop
void BroLvl_kasserine_pass_SaveEvent2Stuarts_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 00502A9D lea ecx, [ecx]
loc_00502AA0:
    Push(c, c.esi);  // 00502AA0 push esi
    c.eax = c.esp + 0x1Cu;  // 00502AA1 lea eax, [esp+0x1C]
    Push(c, 0x800948u);  // 00502AA5 push 0x800948
    Push(c, c.eax);  // 00502AAA push eax
    CallAt(c, 0x0011A7D0, 0x00502AB0);  // 00502AAB call 0x0011A7D0
    Push(c, 0x82B1B8u);  // 00502AB0 push 0x82B1B8
    Push(c, c.eax);  // 00502AB5 push eax
    c.ecx = c.esp + 0x24u;  // 00502AB6 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00502ABA push ecx
    W32(c.esp + 0x80u, 0x0u);  // 00502ABB mov dword ptr [esp+0x80], 0x00
    CallAt(c, 0x0011EEC0, 0x00502ACB);  // 00502AC6 call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 00502ACB add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 00502ACE lea ecx, [esp+0x18]
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00502AD2 mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011D640, 0x00502ADC);  // 00502AD7 call 0x0011D640
    Push(c, 0x833AA8u);  // 00502ADC push 0x833AA8
    c.edx = c.esp + 0x14u;  // 00502AE1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00502AE5 push edx
    c.eax = c.esp + 0x1Cu;  // 00502AE6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00502AEA push eax
    CallAt(c, 0x0011EEC0, 0x00502AF0);  // 00502AEB call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 00502AF0 add esp, 0x0C
    c.ebp = c.eax;  // 00502AF3 mov ebp, eax
    c.edi = R32(0x921DBCu);  // 00502AF5 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x968u);  // 00502AFB mov eax, [edi+0x968]
    c.edi = c.edi + 0x960u;  // 00502B01 add edi, 0x960
    ua = c.esi; ub = c.eax;
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 00502B09 mov byte ptr [esp+0x68], 0x03
    if (ua >= ub) {  // 00502B0E jb 0x00502B1F
        c.ecx = c.esi + 0x4u;  // 00502B10 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00502B13 push ecx
        c.edx = c.esi + 0x1u;  // 00502B14 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00502B17 push edx
        c.ecx = c.edi;  // 00502B18 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00502B1F);  // 00502B1A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00502B1F mov eax, [edi]
    c.ebx = c.esi * 4;  // 00502B21 lea ebx, [esi*4]
    c.eax = c.eax + c.ebx;  // 00502B28 add eax, ebx
    c.eax = R32(c.eax);  // 00502B2A mov eax, [eax]
    Push(c, c.eax);  // 00502B2C push eax
    c.ecx = c.esp + 0x4Cu;  // 00502B2D lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00502B31 push ecx
    CallAt(c, R32(0x922B20u), 0x00502B38);  // 00502B32 call [0x00922B20]
    c.edx = R32(c.eax);  // 00502B38 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00502B3A mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00502B3E mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00502B41 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00502B45 mov edx, [eax+0x08]
    c.eax = c.esp + 0x2Cu;  // 00502B48 lea eax, [esp+0x2C]
    Push(c, c.ebp);  // 00502B4C push ebp
    Push(c, c.eax);  // 00502B4D push eax
    W32(c.esp + 0x48u, c.edx);  // 00502B4E mov [esp+0x48], edx
    CallAt(c, 0x0011D8B0, 0x00502B57);  // 00502B52 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00502B57 mov eax, [eax]
    c.ecx = c.esp + 0x40u;  // 00502B59 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00502B5D push ecx
    Push(c, c.eax);  // 00502B5E push eax
    CallAt(c, R32(0x922334u), 0x00502B65);  // 00502B5F call [0x00922334]
    c.esp = c.esp + 0x18u;  // 00502B65 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00502B68 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00502B6C mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011D640, 0x00502B76);  // 00502B71 call 0x0011D640
    Push(c, 0x833AA0u);  // 00502B76 push 0x833AA0
    c.edx = c.esp + 0x14u;  // 00502B7B lea edx, [esp+0x14]
    Push(c, c.edx);  // 00502B7F push edx
    c.eax = c.esp + 0x24u;  // 00502B80 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00502B84 push eax
    CallAt(c, 0x0011EEC0, 0x00502B8A);  // 00502B85 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 00502B8A add esp, 0x0C
    c.ebp = c.eax;  // 00502B8D mov ebp, eax
    c.edi = R32(0x921DBCu);  // 00502B8F mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x968u);  // 00502B95 mov eax, [edi+0x968]
    c.edi = c.edi + 0x960u;  // 00502B9B add edi, 0x960
    ua = c.esi; ub = c.eax;
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 00502BA3 mov byte ptr [esp+0x68], 0x04
    if (ua >= ub) {  // 00502BA8 jb 0x00502BB9
        c.ecx = c.esi + 0x4u;  // 00502BAA lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00502BAD push ecx
        c.edx = c.esi + 0x1u;  // 00502BAE lea edx, [esi+0x01]
        Push(c, c.edx);  // 00502BB1 push edx
        c.ecx = c.edi;  // 00502BB2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00502BB9);  // 00502BB4 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 00502BB9 mov edi, [edi]
    c.eax = R32(c.edi + c.ebx * 1);  // 00502BBB mov eax, [edi+ebx*1]
    c.edi = c.edi + c.ebx;  // 00502BBE add edi, ebx
    Push(c, c.eax);  // 00502BC0 push eax
    c.ecx = c.esp + 0x58u;  // 00502BC1 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00502BC5 push ecx
    CallAt(c, R32(0x922BA0u), 0x00502BCC);  // 00502BC6 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00502BCC mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 00502BCE mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 00502BD2 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 00502BD5 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 00502BD9 mov edx, [eax+0x08]
    c.eax = c.esp + 0x30u;  // 00502BDC lea eax, [esp+0x30]
    Push(c, c.ebp);  // 00502BE0 push ebp
    Push(c, c.eax);  // 00502BE1 push eax
    W32(c.esp + 0x54u, c.edx);  // 00502BE2 mov [esp+0x54], edx
    CallAt(c, 0x0011D8B0, 0x00502BEB);  // 00502BE6 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00502BEB mov eax, [eax]
    c.ecx = c.esp + 0x4Cu;  // 00502BED lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00502BF1 push ecx
    Push(c, c.eax);  // 00502BF2 push eax
    CallAt(c, R32(0x922334u), 0x00502BF9);  // 00502BF3 call [0x00922334]
    c.esp = c.esp + 0x18u;  // 00502BF9 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00502BFC lea ecx, [esp+0x1C]
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00502C00 mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011D640, 0x00502C0A);  // 00502C05 call 0x0011D640
    Push(c, 0x8367C8u);  // 00502C0A push 0x8367C8
    c.edx = c.esp + 0x14u;  // 00502C0F lea edx, [esp+0x14]
    Push(c, c.edx);  // 00502C13 push edx
    c.eax = c.esp + 0x28u;  // 00502C14 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00502C18 push eax
    CallAt(c, 0x0011EEC0, 0x00502C1E);  // 00502C19 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 00502C1E add esp, 0x0C
    c.ebp = c.eax;  // 00502C21 mov ebp, eax
    c.edi = R32(0x921DBCu);  // 00502C23 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x968u);  // 00502C29 mov eax, [edi+0x968]
    c.edi = c.edi + 0x960u;  // 00502C2F add edi, 0x960
    ua = c.esi; ub = c.eax;
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 00502C37 mov byte ptr [esp+0x68], 0x05
    if (ua >= ub) {  // 00502C3C jb 0x00502C4D
        c.ecx = c.esi + 0x4u;  // 00502C3E lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00502C41 push ecx
        c.edx = c.esi + 0x1u;  // 00502C42 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00502C45 push edx
        c.ecx = c.edi;  // 00502C46 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00502C4D);  // 00502C48 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 00502C4D mov edi, [edi]
    c.eax = R32(c.edi + c.ebx * 1);  // 00502C4F mov eax, [edi+ebx*1]
    c.edi = c.edi + c.ebx;  // 00502C52 add edi, ebx
    Push(c, c.eax);  // 00502C54 push eax
    CallAt(c, R32(0x922B90u), 0x00502C5B);  // 00502C55 call [0x00922B90]
    c.ecx = c.esp + 0x30u;  // 00502C5B lea ecx, [esp+0x30]
    Push(c, c.ebp);  // 00502C5F push ebp
    Push(c, c.ecx);  // 00502C60 push ecx
    c.edi = c.eax;  // 00502C61 mov edi, eax
    CallAt(c, 0x0011D8B0, 0x00502C68);  // 00502C63 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00502C68 mov eax, [eax]
    Push(c, c.edi);  // 00502C6A push edi
    Push(c, c.eax);  // 00502C6B push eax
    CallAt(c, R32(0x922338u), 0x00502C72);  // 00502C6C call [0x00922338]
    c.esp = c.esp + 0x14u;  // 00502C72 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00502C75 lea ecx, [esp+0x20]
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00502C79 mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011D640, 0x00502C83);  // 00502C7E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00502C83 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 00502C87 mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00502C94);  // 00502C8F call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 00502C94 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x968u);  // 00502C9A mov eax, [ecx+0x968]
    c.edx = 0u;  // 00502CA0 xor edx, edx
    c.esi = c.esi + 1u;  // 00502CA2 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00502CA5 setl dl
    c.eax = c.edx;  // 00502CA8 mov eax, edx
    if (c.eax != 0) goto loc_00502AA0;  // 00502CAC jnz 0x00502AA0
    c.edi = Pop(c);  // 00502CB2 pop edi
    c.ebp = Pop(c);  // 00502CB3 pop ebp
    c.ebx = Pop(c);  // 00502CB4 pop ebx
    c.eax = R32(c.ecx + 0x9B4u);  // 00502CB5 mov eax, [ecx+0x9B4]
    Push(c, c.eax);  // 00502CBB push eax
    c.ecx = c.esp + 0x4Cu;  // 00502CBC lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00502CC0 push ecx
    CallAt(c, R32(0x922B20u), 0x00502CC7);  // 00502CC1 call [0x00922B20]
    c.edx = R32(c.eax);  // 00502CC7 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00502CC9 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00502CCD mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00502CD0 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00502CD4 mov edx, [eax+0x08]
    c.eax = c.esp + 0x38u;  // 00502CD7 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00502CDB push eax
    Push(c, 0xD2BD8EE8u);  // 00502CDC push 0xD2BD8EE8
    W32(c.esp + 0x48u, c.edx);  // 00502CE1 mov [esp+0x48], edx
    CallAt(c, R32(0x922334u), 0x00502CEB);  // 00502CE5 call [0x00922334]
    c.ecx = R32(0x921DBCu);  // 00502CEB mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9B4u);  // 00502CF1 mov edx, [ecx+0x9B4]
    Push(c, c.edx);  // 00502CF7 push edx
    c.eax = c.esp + 0x5Cu;  // 00502CF8 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00502CFC push eax
    CallAt(c, R32(0x922BA0u), 0x00502D03);  // 00502CFD call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00502D03 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 00502D05 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 00502D09 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x48u;  // 00502D0C lea ecx, [esp+0x48]
    W32(c.esp + 0x4Cu, c.edx);  // 00502D10 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 00502D14 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00502D17 push ecx
    Push(c, 0xCF7AA375u);  // 00502D18 push 0xCF7AA375
    W32(c.esp + 0x58u, c.eax);  // 00502D1D mov [esp+0x58], eax
    CallAt(c, R32(0x922334u), 0x00502D27);  // 00502D21 call [0x00922334]
    c.esp = c.esp + 0x20u;  // 00502D27 add esp, 0x20
    Push(c, 0x800E5Cu);  // 00502D2A push 0x800E5C
    c.ecx = c.esp + 0xCu;  // 00502D2F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00502D38);  // 00502D33 call 0x0011EB50
    c.eax = R32(c.esp + 0x8u);  // 00502D38 mov eax, [esp+0x08]
    ua = c.eax;
    W32(c.esp + 0x5Cu, 0x6u);  // 00502D3E mov dword ptr [esp+0x5C], 0x06
    c.esi = Pop(c);  // 00502D46 pop esi
    if (ua != 0) {  // 00502D47 jz 0x00502D4E
        c.eax = c.eax + 0x6u;  // 00502D49 add eax, 0x06
        goto loc_00502D50;  // 00502D4C jmp 0x00502D50
    }
    c.eax = 0u;  // 00502D4E xor eax, eax
loc_00502D50:
    Push(c, c.eax);  // 00502D50 push eax
    CallAt(c, R32(0x922320u), 0x00502D57);  // 00502D51 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00502D57 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 00502D5A lea ecx, [esp+0x04]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 00502D5E mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00502D6B);  // 00502D66 call 0x0011D640
    c.ecx = R32(c.esp + 0x50u);  // 00502D6B mov ecx, [esp+0x50]
    W32(c.fs_base, c.ecx);  // 00502D6F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x5Cu;  // 00502D76 add esp, 0x5C
    return Ret(c);  // 00502D79 ret
}

// BroLvl_kasspass_AlliesThreads (00503080): a thread started for each of the allies team's entities (0x922D14, 0x922E0C); the texts allies; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x9223D0, 0x922D14, 0x922E0C, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_kasspass_AlliesThreads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00503080 push 0xFFFFFFFF
    Push(c, 0x347398u);  // 00503082 push 0x347398
    c.eax = R32(c.fs_base);  // 00503087 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050308D push eax
    W32(c.fs_base, c.esp);  // 0050308E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00503095 sub esp, 0x10
    Push(c, c.ebx);  // 00503098 push ebx
    c.ebx = 0u;  // 00503099 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 0050309B mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0050309F mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 005030A3 mov [esp+0x10], ebx
    Push(c, 0x832084u);  // 005030A7 push 0x832084
    c.ecx = c.esp + 0x8u;  // 005030AC lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.ebx);  // 005030B0 mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x005030B9);  // 005030B4 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 005030B9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 005030BD push eax
    c.ecx = c.esp + 0xCu;  // 005030BE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005030C2 push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 005030C3 mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9223D0u), 0x005030CE);  // 005030C8 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 005030CE add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 005030D1 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 005030D5 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x005030DE);  // 005030D9 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 005030DE mov ecx, [esp+0x10]
    c.eax = 0u;  // 005030E2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005030E6 setnle al
    if (c.eax == c.ebx) goto loc_005031DC;  // 005030EB jz 0x005031DC
    Push(c, c.ebp);  // 005030F1 push ebp
    Push(c, c.esi);  // 005030F2 push esi
    Push(c, c.edi);  // 005030F3 push edi
    c.edi = 0u;  // 005030F4 xor edi, edi
    c.esi = 0x1u;  // 005030F6 mov esi, 0x01
    goto loc_00503100;  // 005030FB jmp 0x00503100
loc_00503100:
    c.ebp = c.esi - 0x1u;  // 00503100 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00503105 jnb 0x00503110
        c.edx = R32(c.esp + 0x14u);  // 00503107 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0050310B lea eax, [edi+edx*1]
        goto loc_00503125;  // 0050310E jmp 0x00503125
    }
    c.eax = c.esi + 0x3u;  // 00503110 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00503113 push eax
    Push(c, c.esi);  // 00503114 push esi
    c.ecx = c.esp + 0x1Cu;  // 00503115 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0050311E);  // 00503119 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0050311E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00503122 lea eax, [edi+ecx*1]
loc_00503125:
    c.edx = R32(c.eax);  // 00503125 mov edx, [eax]
    Push(c, 0x1u);  // 00503127 push 0x01
    Push(c, c.edx);  // 00503129 push edx
    CallAt(c, R32(0x922D14u), 0x00503130);  // 0050312A call [0x00922D14]
    c.eax = R32(c.esp + 0x24u);  // 00503130 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00503134 add esp, 0x08
    if (c.ebp < c.eax) {  // 00503139 jnb 0x00503143
        c.eax = R32(c.esp + 0x14u);  // 0050313B mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 0050313F add eax, edi
        goto loc_00503158;  // 00503141 jmp 0x00503158
    }
    c.ecx = c.esi + 0x3u;  // 00503143 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00503146 push ecx
    Push(c, c.esi);  // 00503147 push esi
    c.ecx = c.esp + 0x1Cu;  // 00503148 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00503151);  // 0050314C call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00503151 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00503155 lea eax, [edi+edx*1]
loc_00503158:
    c.eax = R32(c.eax);  // 00503158 mov eax, [eax]
    Push(c, 0x1u);  // 0050315A push 0x01
    Push(c, c.eax);  // 0050315C push eax
    CallAt(c, R32(0x922E0Cu), 0x00503163);  // 0050315D call [0x00922E0C]
    c.eax = R32(c.esp + 0x24u);  // 00503163 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00503167 add esp, 0x08
    if (c.ebp < c.eax) {  // 0050316C jnb 0x00503177
        c.ecx = R32(c.esp + 0x14u);  // 0050316E mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00503172 lea eax, [edi+ecx*1]
        goto loc_0050318B;  // 00503175 jmp 0x0050318B
    }
    c.edx = c.esi + 0x3u;  // 00503177 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0050317A push edx
    Push(c, c.esi);  // 0050317B push esi
    c.ecx = c.esp + 0x1Cu;  // 0050317C lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00503185);  // 00503180 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00503185 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 00503189 add eax, edi
loc_0050318B:
    c.ebp = R32(c.eax);  // 0050318B mov ebp, [eax]
    Push(c, 0xCu);  // 0050318D push 0x0C
    CallAt(c, R32(0x922928u), 0x00503195);  // 0050318F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00503195 add esp, 0x04
    if (c.eax != c.ebx) {  // 0050319A jz 0x005031AE
        W32(c.eax, 0x7F5BA0u);  // 0050319C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDE40u);  // 005031A2 mov dword ptr [eax+0x04], 0x4EDE40
        W32(c.eax + 0x8u, c.ebp);  // 005031A9 mov [eax+0x08], ebp
        goto loc_005031B0;  // 005031AC jmp 0x005031B0
    }
    c.eax = 0u;  // 005031AE xor eax, eax
loc_005031B0:
    Push(c, c.ebx);  // 005031B0 push ebx
    Push(c, c.eax);  // 005031B1 push eax
    Push(c, c.ebp);  // 005031B2 push ebp
    Push(c, c.ebx);  // 005031B3 push ebx
    Push(c, c.ebx);  // 005031B4 push ebx
    Push(c, c.ebx);  // 005031B5 push ebx
    CallAt(c, R32(0x92216Cu), 0x005031BC);  // 005031B6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 005031BC mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005031C0 add esp, 0x18
    c.esi = c.esi + 1u;  // 005031C3 inc esi
    c.eax = 0u;  // 005031C4 xor eax, eax
    c.edi = c.edi + 0x4u;  // 005031C6 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005031C9 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005031CE setl al
    if (c.eax != c.ebx) goto loc_00503100;  // 005031D3 jnz 0x00503100
    c.edi = Pop(c);  // 005031D9 pop edi
    c.esi = Pop(c);  // 005031DA pop esi
    c.ebp = Pop(c);  // 005031DB pop ebp
loc_005031DC:
    c.eax = R32(c.esp + 0x8u);  // 005031DC mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005031E2 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 005031EA pop ebx
    if (ua != ub) {  // 005031EB jz 0x005031F6
        Push(c, c.eax);  // 005031ED push eax
        CallAt(c, 0x002F5E10, 0x005031F3);  // 005031EE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005031F3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 005031F6 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005031FA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00503201 add esp, 0x1C
    return Ret(c);  // 00503204 ret
}

// BroLvl_kasserine_pass_SaveEvent5Panzers (005039E0): the texts e5_panzeriv_, origin, angles, chk5; calls ScrString_AppendInt, ScriptString_ConcatText, ScriptString_Release, Scr_HashScriptString, BroLvl_kasserine_pass_SaveEngineers, ScriptString_FromText; the script interface's 0x9221C4, 0x9228B0, 0x922B20, 0x922334, 0x922BA0, 0x922320; a loop; an SEH frame
void BroLvl_kasserine_pass_SaveEvent5Panzers(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005039E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005039E6 push 0xFFFFFFFF
    Push(c, 0x34744Au);  // 005039E8 push 0x34744A
    Push(c, c.eax);  // 005039ED push eax
    W32(c.fs_base, c.esp);  // 005039EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 005039F5 sub esp, 0x50
    Push(c, c.ebx);  // 005039F8 push ebx
    Push(c, c.ebp);  // 005039F9 push ebp
    Push(c, c.esi);  // 005039FA push esi
    Push(c, c.edi);  // 005039FB push edi
    c.edi = 0u;  // 005039FC xor edi, edi
    SetLow8(c.ebx, 0x2u);  // 005039FE mov bl, 0x02
loc_00503A00:
    Push(c, c.edi);  // 00503A00 push edi
    c.eax = c.esp + 0x1Cu;  // 00503A01 lea eax, [esp+0x1C]
    Push(c, 0x80098Cu);  // 00503A05 push 0x80098C
    Push(c, c.eax);  // 00503A0A push eax
    CallAt(c, 0x0011A7D0, 0x00503A10);  // 00503A0B call 0x0011A7D0
    Push(c, 0x82B1B8u);  // 00503A10 push 0x82B1B8
    Push(c, c.eax);  // 00503A15 push eax
    c.ecx = c.esp + 0x24u;  // 00503A16 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00503A1A push ecx
    W32(c.esp + 0x80u, 0x0u);  // 00503A1B mov dword ptr [esp+0x80], 0x00
    CallAt(c, 0x0011EEC0, 0x00503A2B);  // 00503A26 call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 00503A2B add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 00503A2E lea ecx, [esp+0x18]
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 00503A32 mov byte ptr [esp+0x68], bl
    CallAt(c, 0x0011D640, 0x00503A3B);  // 00503A36 call 0x0011D640
    Push(c, c.edi);  // 00503A3B push edi
    c.edx = c.esp + 0x20u;  // 00503A3C lea edx, [esp+0x20]
    Push(c, 0x80098Cu);  // 00503A40 push 0x80098C
    Push(c, c.edx);  // 00503A45 push edx
    CallAt(c, 0x0011A7D0, 0x00503A4B);  // 00503A46 call 0x0011A7D0
    Push(c, 0x0u);  // 00503A4B push 0x00
    Push(c, 0x0u);  // 00503A4D push 0x00
    Push(c, 0x0u);  // 00503A4F push 0x00
    Push(c, 0xD786B4Cu);  // 00503A51 push 0xD786B4C
    Push(c, c.eax);  // 00503A56 push eax
    W8(c.esp + 0x88u, uint8_t(0x3u));  // 00503A57 mov byte ptr [esp+0x88], 0x03
    CallAt(c, R32(0x9221C4u), 0x00503A65);  // 00503A5F call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 00503A65 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 00503A68 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 00503A6C mov esi, eax
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 00503A6E mov byte ptr [esp+0x68], bl
    CallAt(c, 0x0011D640, 0x00503A77);  // 00503A72 call 0x0011D640
    Push(c, c.esi);  // 00503A77 push esi
    CallAt(c, R32(0x9228B0u), 0x00503A7E);  // 00503A78 call [0x009228B0]
    Push(c, 0x833AA8u);  // 00503A7E push 0x833AA8
    c.eax = c.esp + 0x18u;  // 00503A83 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00503A87 push eax
    c.ecx = c.esp + 0x2Cu;  // 00503A88 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00503A8C push ecx
    CallAt(c, 0x0011EEC0, 0x00503A92);  // 00503A8D call 0x0011EEC0
    c.ebp = c.eax;  // 00503A92 mov ebp, eax
    c.edx = c.esp + 0x58u;  // 00503A94 lea edx, [esp+0x58]
    Push(c, c.esi);  // 00503A98 push esi
    Push(c, c.edx);  // 00503A99 push edx
    W8(c.esp + 0x80u, uint8_t(0x4u));  // 00503A9A mov byte ptr [esp+0x80], 0x04
    CallAt(c, R32(0x922B20u), 0x00503AA8);  // 00503AA2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00503AA8 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 00503AAA mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 00503AAE mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 00503AB1 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 00503AB5 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 00503AB8 lea ecx, [esp+0x40]
    Push(c, c.ebp);  // 00503ABC push ebp
    Push(c, c.ecx);  // 00503ABD push ecx
    W32(c.esp + 0x58u, c.eax);  // 00503ABE mov [esp+0x58], eax
    CallAt(c, 0x0011D8B0, 0x00503AC7);  // 00503AC2 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00503AC7 mov eax, [eax]
    c.edx = c.esp + 0x50u;  // 00503AC9 lea edx, [esp+0x50]
    Push(c, c.edx);  // 00503ACD push edx
    Push(c, c.eax);  // 00503ACE push eax
    CallAt(c, R32(0x922334u), 0x00503AD5);  // 00503ACF call [0x00922334]
    c.esp = c.esp + 0x28u;  // 00503AD5 add esp, 0x28
    c.ecx = c.esp + 0x20u;  // 00503AD8 lea ecx, [esp+0x20]
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 00503ADC mov byte ptr [esp+0x68], bl
    CallAt(c, 0x0011D640, 0x00503AE5);  // 00503AE0 call 0x0011D640
    Push(c, 0x833AA0u);  // 00503AE5 push 0x833AA0
    c.eax = c.esp + 0x14u;  // 00503AEA lea eax, [esp+0x14]
    Push(c, c.eax);  // 00503AEE push eax
    c.ecx = c.esp + 0x2Cu;  // 00503AEF lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00503AF3 push ecx
    CallAt(c, 0x0011EEC0, 0x00503AF9);  // 00503AF4 call 0x0011EEC0
    c.ebp = c.eax;  // 00503AF9 mov ebp, eax
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 00503AFB mov byte ptr [esp+0x74], 0x05
    Push(c, c.esi);  // 00503B00 push esi
    c.edx = c.esp + 0x64u;  // 00503B01 lea edx, [esp+0x64]
    Push(c, c.edx);  // 00503B05 push edx
    CallAt(c, R32(0x922BA0u), 0x00503B0C);  // 00503B06 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00503B0C mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 00503B0E mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 00503B12 mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 00503B15 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 00503B19 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 00503B1C lea ecx, [esp+0x40]
    Push(c, c.ebp);  // 00503B20 push ebp
    Push(c, c.ecx);  // 00503B21 push ecx
    W32(c.esp + 0x60u, c.eax);  // 00503B22 mov [esp+0x60], eax
    CallAt(c, 0x0011D8B0, 0x00503B2B);  // 00503B26 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00503B2B mov eax, [eax]
    c.edx = c.esp + 0x58u;  // 00503B2D lea edx, [esp+0x58]
    Push(c, c.edx);  // 00503B31 push edx
    Push(c, c.eax);  // 00503B32 push eax
    CallAt(c, R32(0x922334u), 0x00503B39);  // 00503B33 call [0x00922334]
    c.esp = c.esp + 0x24u;  // 00503B39 add esp, 0x24
    c.ecx = c.esp + 0x24u;  // 00503B3C lea ecx, [esp+0x24]
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 00503B40 mov byte ptr [esp+0x68], bl
    CallAt(c, 0x0011D640, 0x00503B49);  // 00503B44 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00503B49 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 00503B4D mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00503B5A);  // 00503B55 call 0x0011D640
    c.edi = c.edi + 1u;  // 00503B5A inc edi
    c.eax = 0u;  // 00503B5B xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x3u)) ? 1u : 0u);  // 00503B60 setl al
    if (c.eax != 0) goto loc_00503A00;  // 00503B65 jnz 0x00503A00
    CallAt(c, 0x004FD4A0, 0x00503B70);  // 00503B6B call 0x004FD4A0
    Push(c, 0x800F40u);  // 00503B70 push 0x800F40
    c.ecx = c.esp + 0x18u;  // 00503B75 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00503B7E);  // 00503B79 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 00503B7E mov eax, [esp+0x14]
    ua = c.eax;
    c.edi = Pop(c);  // 00503B84 pop edi
    c.esi = Pop(c);  // 00503B85 pop esi
    c.ebp = Pop(c);  // 00503B86 pop ebp
    W32(c.esp + 0x5Cu, 0x6u);  // 00503B87 mov dword ptr [esp+0x5C], 0x06
    c.ebx = Pop(c);  // 00503B8F pop ebx
    if (ua != 0) {  // 00503B90 jz 0x00503B97
        c.eax = c.eax + 0x6u;  // 00503B92 add eax, 0x06
        goto loc_00503B99;  // 00503B95 jmp 0x00503B99
    }
    c.eax = 0u;  // 00503B97 xor eax, eax
loc_00503B99:
    Push(c, c.eax);  // 00503B99 push eax
    CallAt(c, R32(0x922320u), 0x00503BA0);  // 00503B9A call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00503BA0 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 00503BA3 lea ecx, [esp+0x04]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 00503BA7 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00503BB4);  // 00503BAF call 0x0011D640
    c.ecx = R32(c.esp + 0x50u);  // 00503BB4 mov ecx, [esp+0x50]
    W32(c.fs_base, c.ecx);  // 00503BB8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x5Cu;  // 00503BBF add esp, 0x5C
    return Ret(c);  // 00503BC2 ret
}

// BroLvl_kasserine_pass_SaveEvent2StuartsPos (005054F0): the texts e2_stuart_, origin, angles, chk6; calls BroLvl_kasserine_pass_SaveJeepPosition, FUN_004ef0a0, BroLvl_kasserine_pass_SaveEngineers, ScrString_AppendInt, ScriptString_ConcatText, ScriptString_Release, DynArray_Resize, Scr_HashScriptString, ScriptString_FromText; the script interface's 0x922B20, 0x922334, 0x922BA0, 0x922320; a loop; an SEH frame
void BroLvl_kasserine_pass_SaveEvent2StuartsPos(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005054F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005054F6 push 0xFFFFFFFF
    Push(c, 0x3475FEu);  // 005054F8 push 0x3475FE
    Push(c, c.eax);  // 005054FD push eax
    W32(c.fs_base, c.esp);  // 005054FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00505505 sub esp, 0x48
    Push(c, c.ebx);  // 00505508 push ebx
    Push(c, c.ebp);  // 00505509 push ebp
    Push(c, c.esi);  // 0050550A push esi
    Push(c, c.edi);  // 0050550B push edi
    CallAt(c, 0x004EEE60, 0x00505511);  // 0050550C call 0x004EEE60
    CallAt(c, 0x004EF0A0, 0x00505516);  // 00505511 call 0x004EF0A0
    CallAt(c, 0x004FD4A0, 0x0050551B);  // 00505516 call 0x004FD4A0
    c.esi = 0u;  // 0050551B xor esi, esi
    c.ecx = c.ecx;  // 0050551D lea ecx, [ecx]
loc_00505520:
    Push(c, c.esi);  // 00505520 push esi
    c.eax = c.esp + 0x1Cu;  // 00505521 lea eax, [esp+0x1C]
    Push(c, 0x800948u);  // 00505525 push 0x800948
    Push(c, c.eax);  // 0050552A push eax
    CallAt(c, 0x0011A7D0, 0x00505530);  // 0050552B call 0x0011A7D0
    Push(c, 0x82B1B8u);  // 00505530 push 0x82B1B8
    Push(c, c.eax);  // 00505535 push eax
    c.ecx = c.esp + 0x24u;  // 00505536 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0050553A push ecx
    W32(c.esp + 0x78u, 0x0u);  // 0050553B mov dword ptr [esp+0x78], 0x00
    CallAt(c, 0x0011EEC0, 0x00505548);  // 00505543 call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 00505548 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0050554B lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0050554F mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x00505559);  // 00505554 call 0x0011D640
    Push(c, 0x833AA8u);  // 00505559 push 0x833AA8
    c.edx = c.esp + 0x14u;  // 0050555E lea edx, [esp+0x14]
    Push(c, c.edx);  // 00505562 push edx
    c.eax = c.esp + 0x1Cu;  // 00505563 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00505567 push eax
    CallAt(c, 0x0011EEC0, 0x0050556D);  // 00505568 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 0050556D add esp, 0x0C
    c.ebp = c.eax;  // 00505570 mov ebp, eax
    c.edi = R32(0x921DBCu);  // 00505572 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x968u);  // 00505578 mov eax, [edi+0x968]
    c.edi = c.edi + 0x960u;  // 0050557E add edi, 0x960
    ua = c.esi; ub = c.eax;
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 00505586 mov byte ptr [esp+0x60], 0x03
    if (ua >= ub) {  // 0050558B jb 0x0050559C
        c.ecx = c.esi + 0x4u;  // 0050558D lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00505590 push ecx
        c.edx = c.esi + 0x1u;  // 00505591 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00505594 push edx
        c.ecx = c.edi;  // 00505595 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0050559C);  // 00505597 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0050559C mov eax, [edi]
    c.ebx = c.esi * 4;  // 0050559E lea ebx, [esi*4]
    c.eax = c.eax + c.ebx;  // 005055A5 add eax, ebx
    c.eax = R32(c.eax);  // 005055A7 mov eax, [eax]
    Push(c, c.eax);  // 005055A9 push eax
    c.ecx = c.esp + 0x44u;  // 005055AA lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 005055AE push ecx
    CallAt(c, R32(0x922B20u), 0x005055B5);  // 005055AF call [0x00922B20]
    c.edx = R32(c.eax);  // 005055B5 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 005055B7 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 005055BB mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 005055BE mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 005055C2 mov edx, [eax+0x08]
    c.eax = c.esp + 0x28u;  // 005055C5 lea eax, [esp+0x28]
    Push(c, c.ebp);  // 005055C9 push ebp
    Push(c, c.eax);  // 005055CA push eax
    W32(c.esp + 0x40u, c.edx);  // 005055CB mov [esp+0x40], edx
    CallAt(c, 0x0011D8B0, 0x005055D4);  // 005055CF call 0x0011D8B0
    c.eax = R32(c.eax);  // 005055D4 mov eax, [eax]
    c.ecx = c.esp + 0x38u;  // 005055D6 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005055DA push ecx
    Push(c, c.eax);  // 005055DB push eax
    CallAt(c, R32(0x922334u), 0x005055E2);  // 005055DC call [0x00922334]
    c.esp = c.esp + 0x18u;  // 005055E2 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005055E5 lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 005055E9 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x005055F3);  // 005055EE call 0x0011D640
    Push(c, 0x833AA0u);  // 005055F3 push 0x833AA0
    c.edx = c.esp + 0x14u;  // 005055F8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005055FC push edx
    c.eax = c.esp + 0x24u;  // 005055FD lea eax, [esp+0x24]
    Push(c, c.eax);  // 00505601 push eax
    CallAt(c, 0x0011EEC0, 0x00505607);  // 00505602 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 00505607 add esp, 0x0C
    c.ebp = c.eax;  // 0050560A mov ebp, eax
    c.edi = R32(0x921DBCu);  // 0050560C mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x968u);  // 00505612 mov eax, [edi+0x968]
    c.edi = c.edi + 0x960u;  // 00505618 add edi, 0x960
    ua = c.esi; ub = c.eax;
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 00505620 mov byte ptr [esp+0x60], 0x04
    if (ua >= ub) {  // 00505625 jb 0x00505636
        c.ecx = c.esi + 0x4u;  // 00505627 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0050562A push ecx
        c.edx = c.esi + 0x1u;  // 0050562B lea edx, [esi+0x01]
        Push(c, c.edx);  // 0050562E push edx
        c.ecx = c.edi;  // 0050562F mov ecx, edi
        CallAt(c, 0x00015A90, 0x00505636);  // 00505631 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 00505636 mov edi, [edi]
    c.eax = R32(c.edi + c.ebx * 1);  // 00505638 mov eax, [edi+ebx*1]
    c.edi = c.edi + c.ebx;  // 0050563B add edi, ebx
    Push(c, c.eax);  // 0050563D push eax
    c.ecx = c.esp + 0x50u;  // 0050563E lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00505642 push ecx
    CallAt(c, R32(0x922BA0u), 0x00505649);  // 00505643 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00505649 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0050564B mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050564F mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00505652 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00505656 mov edx, [eax+0x08]
    c.eax = c.esp + 0x2Cu;  // 00505659 lea eax, [esp+0x2C]
    Push(c, c.ebp);  // 0050565D push ebp
    Push(c, c.eax);  // 0050565E push eax
    W32(c.esp + 0x4Cu, c.edx);  // 0050565F mov [esp+0x4C], edx
    CallAt(c, 0x0011D8B0, 0x00505668);  // 00505663 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00505668 mov eax, [eax]
    c.ecx = c.esp + 0x44u;  // 0050566A lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0050566E push ecx
    Push(c, c.eax);  // 0050566F push eax
    CallAt(c, R32(0x922334u), 0x00505676);  // 00505670 call [0x00922334]
    c.esp = c.esp + 0x18u;  // 00505676 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00505679 lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0050567D mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x00505687);  // 00505682 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00505687 lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 0050568B mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00505698);  // 00505693 call 0x0011D640
    c.esi = c.esi + 1u;  // 00505698 inc esi
    c.eax = 0u;  // 00505699 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x4u)) ? 1u : 0u);  // 0050569E setl al
    if (c.eax != 0) goto loc_00505520;  // 005056A3 jnz 0x00505520
    Push(c, 0x801174u);  // 005056A9 push 0x801174
    c.ecx = c.esp + 0x18u;  // 005056AE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005056B7);  // 005056B2 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 005056B7 mov eax, [esp+0x14]
    ua = c.eax;
    c.edi = Pop(c);  // 005056BD pop edi
    c.esi = Pop(c);  // 005056BE pop esi
    c.ebp = Pop(c);  // 005056BF pop ebp
    W32(c.esp + 0x54u, 0x5u);  // 005056C0 mov dword ptr [esp+0x54], 0x05
    c.ebx = Pop(c);  // 005056C8 pop ebx
    if (ua != 0) {  // 005056C9 jz 0x005056D0
        c.eax = c.eax + 0x6u;  // 005056CB add eax, 0x06
        goto loc_005056D2;  // 005056CE jmp 0x005056D2
    }
    c.eax = 0u;  // 005056D0 xor eax, eax
loc_005056D2:
    Push(c, c.eax);  // 005056D2 push eax
    CallAt(c, R32(0x922320u), 0x005056D9);  // 005056D3 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 005056D9 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 005056DC lea ecx, [esp+0x04]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 005056E0 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005056ED);  // 005056E8 call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 005056ED mov ecx, [esp+0x48]
    W32(c.fs_base, c.ecx);  // 005056F1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x54u;  // 005056F8 add esp, 0x54
    return Ret(c);  // 005056FB ret
}

// BroLvl_kasserine_pass_P38CrasherGuys (00505700): the texts p38crasherguystarget, p38crasherguys, axis, e9_p38_fire; calls ScriptString_FromText, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, Scr_Free; the script interface's 0x9221C4, 0x922210, 0x922928, 0x92216C, 0x9223D0, 0x922B20, 0x92226C; a loop; an SEH frame
void BroLvl_kasserine_pass_P38CrasherGuys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00505700 push 0xFFFFFFFF
    Push(c, 0x347630u);  // 00505702 push 0x347630
    c.eax = R32(c.fs_base);  // 00505707 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050570D push eax
    W32(c.fs_base, c.esp);  // 0050570E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00505715 sub esp, 0x38
    Push(c, c.ebx);  // 00505718 push ebx
    Push(c, c.ebp);  // 00505719 push ebp
    c.ebx = 0u;  // 0050571A xor ebx, ebx
    Push(c, c.esi);  // 0050571C push esi
    Push(c, c.edi);  // 0050571D push edi
    W32(c.esp + 0x18u, c.ebx);  // 0050571E mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00505722 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00505726 mov [esp+0x20], ebx
    Push(c, 0x801198u);  // 0050572A push 0x801198
    c.ecx = c.esp + 0x14u;  // 0050572F lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 00505733 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x0050573C);  // 00505737 call 0x0011EB50
    Push(c, c.ebx);  // 0050573C push ebx
    Push(c, c.ebx);  // 0050573D push ebx
    Push(c, c.ebx);  // 0050573E push ebx
    c.eax = c.esp + 0x1Cu;  // 0050573F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00505743 push 0xD786B4C
    Push(c, c.eax);  // 00505748 push eax
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00505749 mov byte ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221C4u), 0x00505754);  // 0050574E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00505754 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00505757 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 0050575B mov [esp+0x14], eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 0050575F mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00505768);  // 00505763 call 0x0011D640
    Push(c, 0x801188u);  // 00505768 push 0x801188
    c.ecx = c.esp + 0x14u;  // 0050576D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00505776);  // 00505771 call 0x0011EB50
    Push(c, c.ebx);  // 00505776 push ebx
    c.ecx = c.esp + 0x1Cu;  // 00505777 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0050577B push ecx
    c.eax = 0x2D36ED4Eu;  // 0050577C mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00505781 push eax
    c.edx = c.esp + 0x1Cu;  // 00505782 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00505786 push edx
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 00505787 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011F5D0, 0x00505791);  // 0050578C call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00505791 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00505794 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00505798 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x005057A1);  // 0050579C call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 005057A1 mov eax, [esp+0x20]
    c.ecx = 0u;  // 005057A5 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 005057A9 setnle cl
    if (c.ecx == c.ebx) goto loc_00505883;  // 005057AE jz 0x00505883
    c.ebp = 0u;  // 005057B4 xor ebp, ebp
    c.esi = 0x1u;  // 005057B6 mov esi, 0x01
    goto loc_005057C0;  // 005057BB jmp 0x005057C0
loc_005057C0:
    c.edi = c.esi - 0x1u;  // 005057C0 lea edi, [esi-0x01]
    if (c.edi < c.eax) {  // 005057C5 jnb 0x005057CF
        c.eax = R32(c.esp + 0x18u);  // 005057C7 mov eax, [esp+0x18]
        c.eax = c.eax + c.ebp;  // 005057CB add eax, ebp
        goto loc_005057E4;  // 005057CD jmp 0x005057E4
    }
    c.ecx = c.esi + 0x3u;  // 005057CF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005057D2 push ecx
    Push(c, c.esi);  // 005057D3 push esi
    c.ecx = c.esp + 0x20u;  // 005057D4 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005057DD);  // 005057D8 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005057DD mov edx, [esp+0x18]
    c.eax = c.edx + c.ebp * 1;  // 005057E1 lea eax, [edx+ebp*1]
loc_005057E4:
    c.eax = R32(c.eax);  // 005057E4 mov eax, [eax]
    Push(c, c.eax);  // 005057E6 push eax
    CallAt(c, R32(0x922210u), 0x005057ED);  // 005057E7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005057ED add esp, 0x04
    if (c.eax == 0) goto loc_00505867;  // 005057F2 jz 0x00505867
    ua = c.edi; ub = R32(c.esp + 0x20u);
    LoadSS(c, 0, R32(0x83ED04u));  // 005057F8 movss xmm0, dword ptr [0x0083ED04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00505800 movss [esp+0x10], xmm0
    if (ua < ub) {  // 00505806 jnb 0x00505810
        c.eax = R32(c.esp + 0x18u);  // 00505808 mov eax, [esp+0x18]
        c.eax = c.eax + c.ebp;  // 0050580C add eax, ebp
        goto loc_00505825;  // 0050580E jmp 0x00505825
    }
    c.ecx = c.esi + 0x3u;  // 00505810 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00505813 push ecx
    Push(c, c.esi);  // 00505814 push esi
    c.ecx = c.esp + 0x20u;  // 00505815 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0050581E);  // 00505819 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0050581E mov edx, [esp+0x18]
    c.eax = c.edx + c.ebp * 1;  // 00505822 lea eax, [edx+ebp*1]
loc_00505825:
    c.edi = R32(c.eax);  // 00505825 mov edi, [eax]
    Push(c, 0x14u);  // 00505827 push 0x14
    CallAt(c, R32(0x922928u), 0x0050582F);  // 00505829 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050582F add esp, 0x04
    if (c.eax != c.ebx) {  // 00505834 jz 0x00505856
        c.ecx = R32(c.esp + 0x14u);  // 00505836 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x10u);  // 0050583A mov edx, [esp+0x10]
        W32(c.eax, 0x7F4BCCu);  // 0050583E mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x4u, 0x1285E0u);  // 00505844 mov dword ptr [eax+0x04], 0x1285E0
        W32(c.eax + 0x8u, c.edi);  // 0050584B mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0050584E mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00505851 mov [eax+0x10], edx
        goto loc_00505858;  // 00505854 jmp 0x00505858
    }
    c.eax = 0u;  // 00505856 xor eax, eax
loc_00505858:
    Push(c, c.ebx);  // 00505858 push ebx
    Push(c, c.eax);  // 00505859 push eax
    Push(c, c.edi);  // 0050585A push edi
    Push(c, c.ebx);  // 0050585B push ebx
    Push(c, c.ebx);  // 0050585C push ebx
    Push(c, c.ebx);  // 0050585D push ebx
    CallAt(c, R32(0x92216Cu), 0x00505864);  // 0050585E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00505864 add esp, 0x18
loc_00505867:
    c.eax = R32(c.esp + 0x20u);  // 00505867 mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 0050586B inc esi
    c.edx = 0u;  // 0050586C xor edx, edx
    c.ecx = c.esi - 0x1u;  // 0050586E lea ecx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00505871 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00505876 setl dl
    c.ecx = c.edx;  // 00505879 mov ecx, edx
    if (c.ecx != c.ebx) goto loc_005057C0;  // 0050587D jnz 0x005057C0
loc_00505883:
    Push(c, 0x83208Cu);  // 00505883 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 00505888 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00505891);  // 0050588C call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00505891 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00505895 push eax
    c.ecx = c.esp + 0x1Cu;  // 00505896 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0050589A push ecx
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 0050589B mov byte ptr [esp+0x58], 0x03
    CallAt(c, R32(0x9223D0u), 0x005058A6);  // 005058A0 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 005058A6 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005058A9 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 005058AD mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x005058B6);  // 005058B1 call 0x0011D640
    Push(c, 0x80117Cu);  // 005058B6 push 0x80117C
    c.ecx = c.esp + 0x14u;  // 005058BB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005058C4);  // 005058BF call 0x0011EB50
    Push(c, c.ebx);  // 005058C4 push ebx
    Push(c, c.ebx);  // 005058C5 push ebx
    Push(c, c.ebx);  // 005058C6 push ebx
    c.edx = c.esp + 0x1Cu;  // 005058C7 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005058CB push 0xD786B4C
    Push(c, c.edx);  // 005058D0 push edx
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 005058D1 mov byte ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221C4u), 0x005058DC);  // 005058D6 call [0x009221C4]
    Push(c, c.eax);  // 005058DC push eax
    c.eax = c.esp + 0x48u;  // 005058DD lea eax, [esp+0x48]
    Push(c, c.eax);  // 005058E1 push eax
    CallAt(c, R32(0x922B20u), 0x005058E8);  // 005058E2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005058E8 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 005058EA mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 005058EE mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 005058F1 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 005058F5 mov eax, [eax+0x08]
    c.esp = c.esp + 0x1Cu;  // 005058F8 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 005058FB lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.eax);  // 005058FF mov [esp+0x2C], eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00505903 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x0050590C);  // 00505907 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0050590C mov ecx, [esp+0x20]
    c.eax = 0u;  // 00505910 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00505914 setnle al
    if (c.eax == c.ebx) goto loc_00505A51;  // 00505919 jz 0x00505A51
    c.edi = 0u;  // 0050591F xor edi, edi
    c.esi = 0x1u;  // 00505921 mov esi, 0x01
loc_00505926:
    c.ebp = c.esi - 0x1u;  // 00505926 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0050592B jnb 0x00505936
        c.ecx = R32(c.esp + 0x18u);  // 0050592D mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 00505931 lea eax, [edi+ecx*1]
        goto loc_0050594A;  // 00505934 jmp 0x0050594A
    }
    c.edx = c.esi + 0x3u;  // 00505936 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00505939 push edx
    Push(c, c.esi);  // 0050593A push esi
    c.ecx = c.esp + 0x20u;  // 0050593B lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00505944);  // 0050593F call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00505944 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 00505948 add eax, edi
loc_0050594A:
    c.eax = R32(c.eax);  // 0050594A mov eax, [eax]
    Push(c, c.eax);  // 0050594C push eax
    CallAt(c, R32(0x922210u), 0x00505953);  // 0050594D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00505953 add esp, 0x04
    if (c.eax == 0) goto loc_00505A35;  // 00505958 jz 0x00505A35
    if (c.ebp < R32(c.esp + 0x20u)) {  // 00505962 jnb 0x0050596D
        c.ecx = R32(c.esp + 0x18u);  // 00505964 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 00505968 lea eax, [edi+ecx*1]
        goto loc_00505981;  // 0050596B jmp 0x00505981
    }
    c.edx = c.esi + 0x3u;  // 0050596D lea edx, [esi+0x03]
    Push(c, c.edx);  // 00505970 push edx
    Push(c, c.esi);  // 00505971 push esi
    c.ecx = c.esp + 0x20u;  // 00505972 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0050597B);  // 00505976 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0050597B mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0050597F add eax, edi
loc_00505981:
    c.ecx = R32(c.eax);  // 00505981 mov ecx, [eax]
    Push(c, c.ecx);  // 00505983 push ecx
    c.edx = c.esp + 0x40u;  // 00505984 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00505988 push edx
    CallAt(c, R32(0x922B20u), 0x0050598F);  // 00505989 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0050598F mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00505991 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00505995 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00505998 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0050599C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 0050599F lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005059A3 push ecx
    c.edx = c.esp + 0x3Cu;  // 005059A4 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 005059A8 push edx
    W32(c.esp + 0x48u, c.eax);  // 005059A9 mov [esp+0x48], eax
    CallAt(c, R32(0x92226Cu), 0x005059B3);  // 005059AD call [0x0092226C]
    x87_push(c, double(F(0x7F51CCu)));  // 005059B3 fld [0x007F51CC]
    c.esp = c.esp + 0x10u;  // 005059B9 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005059BC fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005059BE fstp st0
    if (!(da > db)) goto loc_00505A35;  // 005059C0 jbe 0x00505A35
    ua = c.ebp; ub = R32(c.esp + 0x20u);
    LoadSS(c, 0, R32(0x83ED04u));  // 005059C6 movss xmm0, dword ptr [0x0083ED04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005059CE movss [esp+0x10], xmm0
    if (ua < ub) {  // 005059D4 jnb 0x005059DE
        c.eax = R32(c.esp + 0x18u);  // 005059D6 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005059DA add eax, edi
        goto loc_005059F3;  // 005059DC jmp 0x005059F3
    }
    c.ecx = c.esi + 0x3u;  // 005059DE lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005059E1 push ecx
    Push(c, c.esi);  // 005059E2 push esi
    c.ecx = c.esp + 0x20u;  // 005059E3 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005059EC);  // 005059E7 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005059EC mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005059F0 lea eax, [edi+edx*1]
loc_005059F3:
    c.ebp = R32(c.eax);  // 005059F3 mov ebp, [eax]
    Push(c, 0x14u);  // 005059F5 push 0x14
    CallAt(c, R32(0x922928u), 0x005059FD);  // 005059F7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005059FD add esp, 0x04
    if (c.eax != c.ebx) {  // 00505A02 jz 0x00505A24
        c.ecx = R32(c.esp + 0x14u);  // 00505A04 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x10u);  // 00505A08 mov edx, [esp+0x10]
        W32(c.eax, 0x7F4BCCu);  // 00505A0C mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x4u, 0x1285E0u);  // 00505A12 mov dword ptr [eax+0x04], 0x1285E0
        W32(c.eax + 0x8u, c.ebp);  // 00505A19 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ecx);  // 00505A1C mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00505A1F mov [eax+0x10], edx
        goto loc_00505A26;  // 00505A22 jmp 0x00505A26
    }
    c.eax = 0u;  // 00505A24 xor eax, eax
loc_00505A26:
    Push(c, c.ebx);  // 00505A26 push ebx
    Push(c, c.eax);  // 00505A27 push eax
    Push(c, c.ebp);  // 00505A28 push ebp
    Push(c, c.ebx);  // 00505A29 push ebx
    Push(c, c.ebx);  // 00505A2A push ebx
    Push(c, c.ebx);  // 00505A2B push ebx
    CallAt(c, R32(0x92216Cu), 0x00505A32);  // 00505A2C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00505A32 add esp, 0x18
loc_00505A35:
    c.ecx = R32(c.esp + 0x20u);  // 00505A35 mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 00505A39 inc esi
    c.edx = 0u;  // 00505A3A xor edx, edx
    c.eax = c.esi - 0x1u;  // 00505A3C lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00505A3F add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00505A44 setl dl
    c.eax = c.edx;  // 00505A47 mov eax, edx
    if (c.eax != c.ebx) goto loc_00505926;  // 00505A4B jnz 0x00505926
loc_00505A51:
    c.eax = R32(c.esp + 0x18u);  // 00505A51 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00505A57 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 00505A5F jz 0x00505A6A
        Push(c, c.eax);  // 00505A61 push eax
        CallAt(c, 0x002F5E10, 0x00505A67);  // 00505A62 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00505A67 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 00505A6A mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00505A6E pop edi
    c.esi = Pop(c);  // 00505A6F pop esi
    c.ebp = Pop(c);  // 00505A70 pop ebp
    W32(c.fs_base, c.ecx);  // 00505A71 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00505A78 pop ebx
    c.esp = c.esp + 0x44u;  // 00505A79 add esp, 0x44
    return Ret(c);  // 00505A7C ret
}

// BroLvl_kasserine_pass_P38CrasherGuys_Loop (005057BD): a piece of BroLvl_kasserine_pass_P38CrasherGuys (+0xBD); the loop of BroLvl_kasserine_pass_P38CrasherGuys; the texts axis, e9_p38_fire; calls DynArray_Resize, ScriptString_FromText, ScriptString_Release, Scr_Free; the script interface's 0x922210, 0x922928, 0x92216C, 0x9223D0, 0x9221C4, 0x922B20, 0x92226C; a loop
void BroLvl_kasserine_pass_P38CrasherGuys_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.ecx = c.ecx;  // 005057BD lea ecx, [ecx]
loc_005057C0:
    c.edi = c.esi - 0x1u;  // 005057C0 lea edi, [esi-0x01]
    if (c.edi < c.eax) {  // 005057C5 jnb 0x005057CF
        c.eax = R32(c.esp + 0x18u);  // 005057C7 mov eax, [esp+0x18]
        c.eax = c.eax + c.ebp;  // 005057CB add eax, ebp
        goto loc_005057E4;  // 005057CD jmp 0x005057E4
    }
    c.ecx = c.esi + 0x3u;  // 005057CF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005057D2 push ecx
    Push(c, c.esi);  // 005057D3 push esi
    c.ecx = c.esp + 0x20u;  // 005057D4 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005057DD);  // 005057D8 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005057DD mov edx, [esp+0x18]
    c.eax = c.edx + c.ebp * 1;  // 005057E1 lea eax, [edx+ebp*1]
loc_005057E4:
    c.eax = R32(c.eax);  // 005057E4 mov eax, [eax]
    Push(c, c.eax);  // 005057E6 push eax
    CallAt(c, R32(0x922210u), 0x005057ED);  // 005057E7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005057ED add esp, 0x04
    if (c.eax == 0) goto loc_00505867;  // 005057F2 jz 0x00505867
    ua = c.edi; ub = R32(c.esp + 0x20u);
    LoadSS(c, 0, R32(0x83ED04u));  // 005057F8 movss xmm0, dword ptr [0x0083ED04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00505800 movss [esp+0x10], xmm0
    if (ua < ub) {  // 00505806 jnb 0x00505810
        c.eax = R32(c.esp + 0x18u);  // 00505808 mov eax, [esp+0x18]
        c.eax = c.eax + c.ebp;  // 0050580C add eax, ebp
        goto loc_00505825;  // 0050580E jmp 0x00505825
    }
    c.ecx = c.esi + 0x3u;  // 00505810 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00505813 push ecx
    Push(c, c.esi);  // 00505814 push esi
    c.ecx = c.esp + 0x20u;  // 00505815 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0050581E);  // 00505819 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0050581E mov edx, [esp+0x18]
    c.eax = c.edx + c.ebp * 1;  // 00505822 lea eax, [edx+ebp*1]
loc_00505825:
    c.edi = R32(c.eax);  // 00505825 mov edi, [eax]
    Push(c, 0x14u);  // 00505827 push 0x14
    CallAt(c, R32(0x922928u), 0x0050582F);  // 00505829 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050582F add esp, 0x04
    if (c.eax != c.ebx) {  // 00505834 jz 0x00505856
        c.ecx = R32(c.esp + 0x14u);  // 00505836 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x10u);  // 0050583A mov edx, [esp+0x10]
        W32(c.eax, 0x7F4BCCu);  // 0050583E mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x4u, 0x1285E0u);  // 00505844 mov dword ptr [eax+0x04], 0x1285E0
        W32(c.eax + 0x8u, c.edi);  // 0050584B mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0050584E mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00505851 mov [eax+0x10], edx
        goto loc_00505858;  // 00505854 jmp 0x00505858
    }
    c.eax = 0u;  // 00505856 xor eax, eax
loc_00505858:
    Push(c, c.ebx);  // 00505858 push ebx
    Push(c, c.eax);  // 00505859 push eax
    Push(c, c.edi);  // 0050585A push edi
    Push(c, c.ebx);  // 0050585B push ebx
    Push(c, c.ebx);  // 0050585C push ebx
    Push(c, c.ebx);  // 0050585D push ebx
    CallAt(c, R32(0x92216Cu), 0x00505864);  // 0050585E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00505864 add esp, 0x18
loc_00505867:
    c.eax = R32(c.esp + 0x20u);  // 00505867 mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 0050586B inc esi
    c.edx = 0u;  // 0050586C xor edx, edx
    c.ecx = c.esi - 0x1u;  // 0050586E lea ecx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00505871 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00505876 setl dl
    c.ecx = c.edx;  // 00505879 mov ecx, edx
    if (c.ecx != c.ebx) goto loc_005057C0;  // 0050587D jnz 0x005057C0
    Push(c, 0x83208Cu);  // 00505883 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 00505888 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00505891);  // 0050588C call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00505891 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00505895 push eax
    c.ecx = c.esp + 0x1Cu;  // 00505896 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0050589A push ecx
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 0050589B mov byte ptr [esp+0x58], 0x03
    CallAt(c, R32(0x9223D0u), 0x005058A6);  // 005058A0 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 005058A6 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005058A9 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 005058AD mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x005058B6);  // 005058B1 call 0x0011D640
    Push(c, 0x80117Cu);  // 005058B6 push 0x80117C
    c.ecx = c.esp + 0x14u;  // 005058BB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005058C4);  // 005058BF call 0x0011EB50
    Push(c, c.ebx);  // 005058C4 push ebx
    Push(c, c.ebx);  // 005058C5 push ebx
    Push(c, c.ebx);  // 005058C6 push ebx
    c.edx = c.esp + 0x1Cu;  // 005058C7 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005058CB push 0xD786B4C
    Push(c, c.edx);  // 005058D0 push edx
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 005058D1 mov byte ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221C4u), 0x005058DC);  // 005058D6 call [0x009221C4]
    Push(c, c.eax);  // 005058DC push eax
    c.eax = c.esp + 0x48u;  // 005058DD lea eax, [esp+0x48]
    Push(c, c.eax);  // 005058E1 push eax
    CallAt(c, R32(0x922B20u), 0x005058E8);  // 005058E2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005058E8 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 005058EA mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 005058EE mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 005058F1 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 005058F5 mov eax, [eax+0x08]
    c.esp = c.esp + 0x1Cu;  // 005058F8 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 005058FB lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.eax);  // 005058FF mov [esp+0x2C], eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00505903 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x0050590C);  // 00505907 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0050590C mov ecx, [esp+0x20]
    c.eax = 0u;  // 00505910 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00505914 setnle al
    if (c.eax == c.ebx) goto loc_00505A51;  // 00505919 jz 0x00505A51
    c.edi = 0u;  // 0050591F xor edi, edi
    c.esi = 0x1u;  // 00505921 mov esi, 0x01
loc_00505926:
    c.ebp = c.esi - 0x1u;  // 00505926 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0050592B jnb 0x00505936
        c.ecx = R32(c.esp + 0x18u);  // 0050592D mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 00505931 lea eax, [edi+ecx*1]
        goto loc_0050594A;  // 00505934 jmp 0x0050594A
    }
    c.edx = c.esi + 0x3u;  // 00505936 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00505939 push edx
    Push(c, c.esi);  // 0050593A push esi
    c.ecx = c.esp + 0x20u;  // 0050593B lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00505944);  // 0050593F call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00505944 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 00505948 add eax, edi
loc_0050594A:
    c.eax = R32(c.eax);  // 0050594A mov eax, [eax]
    Push(c, c.eax);  // 0050594C push eax
    CallAt(c, R32(0x922210u), 0x00505953);  // 0050594D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00505953 add esp, 0x04
    if (c.eax == 0) goto loc_00505A35;  // 00505958 jz 0x00505A35
    if (c.ebp < R32(c.esp + 0x20u)) {  // 00505962 jnb 0x0050596D
        c.ecx = R32(c.esp + 0x18u);  // 00505964 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 00505968 lea eax, [edi+ecx*1]
        goto loc_00505981;  // 0050596B jmp 0x00505981
    }
    c.edx = c.esi + 0x3u;  // 0050596D lea edx, [esi+0x03]
    Push(c, c.edx);  // 00505970 push edx
    Push(c, c.esi);  // 00505971 push esi
    c.ecx = c.esp + 0x20u;  // 00505972 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0050597B);  // 00505976 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0050597B mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0050597F add eax, edi
loc_00505981:
    c.ecx = R32(c.eax);  // 00505981 mov ecx, [eax]
    Push(c, c.ecx);  // 00505983 push ecx
    c.edx = c.esp + 0x40u;  // 00505984 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00505988 push edx
    CallAt(c, R32(0x922B20u), 0x0050598F);  // 00505989 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0050598F mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00505991 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00505995 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00505998 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0050599C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 0050599F lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005059A3 push ecx
    c.edx = c.esp + 0x3Cu;  // 005059A4 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 005059A8 push edx
    W32(c.esp + 0x48u, c.eax);  // 005059A9 mov [esp+0x48], eax
    CallAt(c, R32(0x92226Cu), 0x005059B3);  // 005059AD call [0x0092226C]
    x87_push(c, double(F(0x7F51CCu)));  // 005059B3 fld [0x007F51CC]
    c.esp = c.esp + 0x10u;  // 005059B9 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005059BC fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005059BE fstp st0
    if (!(da > db)) goto loc_00505A35;  // 005059C0 jbe 0x00505A35
    ua = c.ebp; ub = R32(c.esp + 0x20u);
    LoadSS(c, 0, R32(0x83ED04u));  // 005059C6 movss xmm0, dword ptr [0x0083ED04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005059CE movss [esp+0x10], xmm0
    if (ua < ub) {  // 005059D4 jnb 0x005059DE
        c.eax = R32(c.esp + 0x18u);  // 005059D6 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005059DA add eax, edi
        goto loc_005059F3;  // 005059DC jmp 0x005059F3
    }
    c.ecx = c.esi + 0x3u;  // 005059DE lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005059E1 push ecx
    Push(c, c.esi);  // 005059E2 push esi
    c.ecx = c.esp + 0x20u;  // 005059E3 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005059EC);  // 005059E7 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005059EC mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005059F0 lea eax, [edi+edx*1]
loc_005059F3:
    c.ebp = R32(c.eax);  // 005059F3 mov ebp, [eax]
    Push(c, 0x14u);  // 005059F5 push 0x14
    CallAt(c, R32(0x922928u), 0x005059FD);  // 005059F7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005059FD add esp, 0x04
    if (c.eax != c.ebx) {  // 00505A02 jz 0x00505A24
        c.ecx = R32(c.esp + 0x14u);  // 00505A04 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x10u);  // 00505A08 mov edx, [esp+0x10]
        W32(c.eax, 0x7F4BCCu);  // 00505A0C mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x4u, 0x1285E0u);  // 00505A12 mov dword ptr [eax+0x04], 0x1285E0
        W32(c.eax + 0x8u, c.ebp);  // 00505A19 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ecx);  // 00505A1C mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00505A1F mov [eax+0x10], edx
        goto loc_00505A26;  // 00505A22 jmp 0x00505A26
    }
    c.eax = 0u;  // 00505A24 xor eax, eax
loc_00505A26:
    Push(c, c.ebx);  // 00505A26 push ebx
    Push(c, c.eax);  // 00505A27 push eax
    Push(c, c.ebp);  // 00505A28 push ebp
    Push(c, c.ebx);  // 00505A29 push ebx
    Push(c, c.ebx);  // 00505A2A push ebx
    Push(c, c.ebx);  // 00505A2B push ebx
    CallAt(c, R32(0x92216Cu), 0x00505A32);  // 00505A2C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00505A32 add esp, 0x18
loc_00505A35:
    c.ecx = R32(c.esp + 0x20u);  // 00505A35 mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 00505A39 inc esi
    c.edx = 0u;  // 00505A3A xor edx, edx
    c.eax = c.esi - 0x1u;  // 00505A3C lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00505A3F add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00505A44 setl dl
    c.eax = c.edx;  // 00505A47 mov eax, edx
    if (c.eax != c.ebx) goto loc_00505926;  // 00505A4B jnz 0x00505926
loc_00505A51:
    c.eax = R32(c.esp + 0x18u);  // 00505A51 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00505A57 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 00505A5F jz 0x00505A6A
        Push(c, c.eax);  // 00505A61 push eax
        CallAt(c, 0x002F5E10, 0x00505A67);  // 00505A62 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00505A67 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 00505A6A mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00505A6E pop edi
    c.esi = Pop(c);  // 00505A6F pop esi
    c.ebp = Pop(c);  // 00505A70 pop ebp
    W32(c.fs_base, c.ecx);  // 00505A71 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00505A78 pop ebx
    c.esp = c.esp + 0x44u;  // 00505A79 add esp, 0x44
    return Ret(c);  // 00505A7C ret
}

// BroLvl_kasspass_SpawnEvent8and9Redshirts (00507F00): the event8and9redshirts spawners read and each spawned (0x922210); the texts event8and9redshirts; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x922210, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_kasspass_SpawnEvent8and9Redshirts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00507F00 push 0xFFFFFFFF
    Push(c, 0x347857u);  // 00507F02 push 0x347857
    c.eax = R32(c.fs_base);  // 00507F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00507F0D push eax
    W32(c.fs_base, c.esp);  // 00507F0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00507F15 sub esp, 0x10
    Push(c, c.ebx);  // 00507F18 push ebx
    c.ebx = 0u;  // 00507F19 xor ebx, ebx
    Push(c, c.esi);  // 00507F1B push esi
    W32(c.esp + 0xCu, c.ebx);  // 00507F1C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00507F20 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00507F24 mov [esp+0x14], ebx
    Push(c, 0x8009E0u);  // 00507F28 push 0x8009E0
    c.ecx = c.esp + 0xCu;  // 00507F2D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 00507F31 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x00507F3A);  // 00507F35 call 0x0011EB50
    Push(c, c.ebx);  // 00507F3A push ebx
    c.ecx = c.esp + 0x10u;  // 00507F3B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00507F3F push ecx
    c.eax = 0x2D36ED4Eu;  // 00507F40 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00507F45 push eax
    c.edx = c.esp + 0x14u;  // 00507F46 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00507F4A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00507F4B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x00507F55);  // 00507F50 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00507F55 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00507F58 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00507F5C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00507F65);  // 00507F60 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00507F65 mov ecx, [esp+0x14]
    c.eax = 0u;  // 00507F69 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00507F6D setnle al
    if (c.eax == c.ebx) goto loc_0050802A;  // 00507F72 jz 0x0050802A
    Push(c, c.ebp);  // 00507F78 push ebp
    Push(c, c.edi);  // 00507F79 push edi
    c.ebp = 0u;  // 00507F7A xor ebp, ebp
    c.esi = 0x1u;  // 00507F7C mov esi, 0x01
loc_00507F81:
    c.edi = c.esi - 0x1u;  // 00507F81 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 00507F86 jnb 0x00507F90
        c.eax = R32(c.esp + 0x14u);  // 00507F88 mov eax, [esp+0x14]
        c.eax = c.eax + c.ebp;  // 00507F8C add eax, ebp
        goto loc_00507FA5;  // 00507F8E jmp 0x00507FA5
    }
    c.ecx = c.esi + 0x3u;  // 00507F90 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00507F93 push ecx
    Push(c, c.esi);  // 00507F94 push esi
    c.ecx = c.esp + 0x1Cu;  // 00507F95 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00507F9E);  // 00507F99 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00507F9E mov edx, [esp+0x14]
    c.eax = c.edx + c.ebp * 1;  // 00507FA2 lea eax, [edx+ebp*1]
loc_00507FA5:
    c.eax = R32(c.eax);  // 00507FA5 mov eax, [eax]
    Push(c, c.eax);  // 00507FA7 push eax
    CallAt(c, R32(0x922210u), 0x00507FAE);  // 00507FA8 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00507FAE add esp, 0x04
    if (c.eax == 0) goto loc_0050800C;  // 00507FB3 jz 0x0050800C
    if (c.edi < R32(c.esp + 0x1Cu)) {  // 00507FB9 jnb 0x00507FC3
        c.eax = R32(c.esp + 0x14u);  // 00507FBB mov eax, [esp+0x14]
        c.eax = c.eax + c.ebp;  // 00507FBF add eax, ebp
        goto loc_00507FD8;  // 00507FC1 jmp 0x00507FD8
    }
    c.ecx = c.esi + 0x3u;  // 00507FC3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00507FC6 push ecx
    Push(c, c.esi);  // 00507FC7 push esi
    c.ecx = c.esp + 0x1Cu;  // 00507FC8 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00507FD1);  // 00507FCC call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00507FD1 mov edx, [esp+0x14]
    c.eax = c.edx + c.ebp * 1;  // 00507FD5 lea eax, [edx+ebp*1]
loc_00507FD8:
    c.edi = R32(c.eax);  // 00507FD8 mov edi, [eax]
    Push(c, 0xCu);  // 00507FDA push 0x0C
    CallAt(c, R32(0x922928u), 0x00507FE2);  // 00507FDC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00507FE2 add esp, 0x04
    if (c.eax != c.ebx) {  // 00507FE7 jz 0x00507FFB
        W32(c.eax, 0x7F5BA0u);  // 00507FE9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4FBF60u);  // 00507FEF mov dword ptr [eax+0x04], 0x4FBF60
        W32(c.eax + 0x8u, c.edi);  // 00507FF6 mov [eax+0x08], edi
        goto loc_00507FFD;  // 00507FF9 jmp 0x00507FFD
    }
    c.eax = 0u;  // 00507FFB xor eax, eax
loc_00507FFD:
    Push(c, c.ebx);  // 00507FFD push ebx
    Push(c, c.eax);  // 00507FFE push eax
    Push(c, c.edi);  // 00507FFF push edi
    Push(c, c.ebx);  // 00508000 push ebx
    Push(c, c.ebx);  // 00508001 push ebx
    Push(c, c.ebx);  // 00508002 push ebx
    CallAt(c, R32(0x92216Cu), 0x00508009);  // 00508003 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00508009 add esp, 0x18
loc_0050800C:
    c.ecx = R32(c.esp + 0x1Cu);  // 0050800C mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 00508010 inc esi
    c.edx = 0u;  // 00508011 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00508013 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00508016 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0050801B setl dl
    c.eax = c.edx;  // 0050801E mov eax, edx
    if (c.eax != c.ebx) goto loc_00507F81;  // 00508022 jnz 0x00507F81
    c.edi = Pop(c);  // 00508028 pop edi
    c.ebp = Pop(c);  // 00508029 pop ebp
loc_0050802A:
    c.eax = R32(0x921DBCu);  // 0050802A mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 00508031 jz 0x00508038
        c.eax = c.eax + 0x4u;  // 00508033 add eax, 0x04
        goto loc_0050803A;  // 00508036 jmp 0x0050803A
    }
    c.eax = 0u;  // 00508038 xor eax, eax
loc_0050803A:
    c.esi = R32(c.eax);  // 0050803A mov esi, [eax]
    Push(c, 0xCu);  // 0050803C push 0x0C
    CallAt(c, R32(0x922928u), 0x00508044);  // 0050803E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00508044 add esp, 0x04
    if (c.eax != c.ebx) {  // 00508049 jz 0x0050805D
        W32(c.eax, 0x7F5BA0u);  // 0050804B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4FC040u);  // 00508051 mov dword ptr [eax+0x04], 0x4FC040
        W32(c.eax + 0x8u, c.esi);  // 00508058 mov [eax+0x08], esi
        goto loc_0050805F;  // 0050805B jmp 0x0050805F
    }
    c.eax = 0u;  // 0050805D xor eax, eax
loc_0050805F:
    Push(c, c.ebx);  // 0050805F push ebx
    Push(c, c.eax);  // 00508060 push eax
    Push(c, c.esi);  // 00508061 push esi
    Push(c, c.ebx);  // 00508062 push ebx
    Push(c, c.ebx);  // 00508063 push ebx
    Push(c, c.ebx);  // 00508064 push ebx
    CallAt(c, R32(0x92216Cu), 0x0050806B);  // 00508065 call [0x0092216C]
    c.eax = R32(c.esp + 0x24u);  // 0050806B mov eax, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 0050806F add esp, 0x18
    c.esi = Pop(c);  // 00508072 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00508075 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0050807D pop ebx
    if (ua != ub) {  // 0050807E jz 0x00508089
        Push(c, c.eax);  // 00508080 push eax
        CallAt(c, 0x002F5E10, 0x00508086);  // 00508081 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00508086 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00508089 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0050808D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00508094 add esp, 0x1C
    return Ret(c);  // 00508097 ret
}

// BroLvl_kasspass_EndTruckLoading (005088F0): a piece of FUN_005085a0 (+0x350); ends on end_truck_loading and the arrays copied and passed on; the texts end_truck_loading; calls Scr_HashName, DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, DynArray_Resize4_PROLOGUE, BroLvl_kasserine_pass_SpawnEvent2Panzer; the script interface's 0x9221A4, 0x922214, 0x922540, 0x9221F4; a loop; an SEH frame
void BroLvl_kasspass_EndTruckLoading(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005088F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005088F6 push 0xFFFFFFFF
    Push(c, 0x3478C5u);  // 005088F8 push 0x3478C5
    Push(c, c.eax);  // 005088FD push eax
    c.eax = R32(0x921DBCu);  // 005088FE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 00508903 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0050890A sub esp, 0x10
    Push(c, c.ebx);  // 0050890D push ebx
    Push(c, c.ebp);  // 0050890E push ebp
    Push(c, c.esi);  // 0050890F push esi
    c.esi = 0u;  // 00508910 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 00508914 push edi
    if (ua != ub) {  // 00508915 jz 0x0050891C
        c.edi = c.eax + 0x4u;  // 00508917 lea edi, [eax+0x04]
        goto loc_0050891E;  // 0050891A jmp 0x0050891E
    }
    c.edi = 0u;  // 0050891C xor edi, edi
loc_0050891E:
    c.eax = c.esp + 0x10u;  // 0050891E lea eax, [esp+0x10]
    Push(c, 0x801388u);  // 00508922 push 0x801388
    Push(c, c.eax);  // 00508927 push eax
    CallAt(c, 0x0011D890, 0x0050892D);  // 00508928 call 0x0011D890
    c.eax = R32(c.eax);  // 0050892D mov eax, [eax]
    c.ecx = R32(c.edi);  // 0050892F mov ecx, [edi]
    Push(c, c.eax);  // 00508931 push eax
    Push(c, c.ecx);  // 00508932 push ecx
    CallAt(c, R32(0x9221A4u), 0x00508939);  // 00508933 call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 00508939 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9C0u);  // 0050893E mov ecx, [eax+0x9C0]
    c.edx = 0u;  // 00508944 xor edx, edx
    c.esp = c.esp + 0x10u;  // 00508946 add esp, 0x10
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 0050894B setnle dl
    c.ecx = c.edx;  // 0050894E mov ecx, edx
    if (c.ecx == c.esi) goto loc_005089E8;  // 00508952 jz 0x005089E8
    c.ebx = 0u;  // 00508958 xor ebx, ebx
    c.esi = 0x1u;  // 0050895A mov esi, 0x01
loc_00508960:
    c.edi = c.eax + 0x9B8u;  // 00508960 lea edi, [eax+0x9B8]
    c.eax = R32(c.edi + 0x8u);  // 00508966 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 00508969 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 0050896E jb 0x0050897C
        c.eax = c.esi + 0x3u;  // 00508970 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00508973 push eax
        Push(c, c.esi);  // 00508974 push esi
        c.ecx = c.edi;  // 00508975 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0050897C);  // 00508977 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0050897C mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0050897E mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00508981 add eax, ebx
    Push(c, c.ecx);  // 00508983 push ecx
    CallAt(c, R32(0x922214u), 0x0050898A);  // 00508984 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0050898A add esp, 0x04
    if (c.eax != 0) {  // 0050898F jz 0x005089C3
        c.edi = R32(0x921DBCu);  // 00508991 mov edi, [0x00921DBC]
        c.eax = R32(c.edi + 0x9C0u);  // 00508997 mov eax, [edi+0x9C0]
        c.edi = c.edi + 0x9B8u;  // 0050899D add edi, 0x9B8
        if (c.ebp >= c.eax) {  // 005089A5 jb 0x005089B3
            c.edx = c.esi + 0x3u;  // 005089A7 lea edx, [esi+0x03]
            Push(c, c.edx);  // 005089AA push edx
            Push(c, c.esi);  // 005089AB push esi
            c.ecx = c.edi;  // 005089AC mov ecx, edi
            CallAt(c, 0x00015A90, 0x005089B3);  // 005089AE call 0x00015A90
        }
        c.eax = R32(c.edi);  // 005089B3 mov eax, [edi]
        c.eax = c.eax + c.ebx;  // 005089B5 add eax, ebx
        c.eax = R32(c.eax);  // 005089B7 mov eax, [eax]
        Push(c, c.eax);  // 005089B9 push eax
        CallAt(c, R32(0x922540u), 0x005089C0);  // 005089BA call [0x00922540]
        c.esp = c.esp + 0x4u;  // 005089C0 add esp, 0x04
    }
    c.eax = R32(0x921DBCu);  // 005089C3 mov eax, [0x00921DBC]
    c.edi = R32(c.eax + 0x9C0u);  // 005089C8 mov edi, [eax+0x9C0]
    c.esi = c.esi + 1u;  // 005089CE inc esi
    c.edx = 0u;  // 005089CF xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005089D1 lea ecx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 005089D4 add ebx, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.edi)) ? 1u : 0u);  // 005089D9 setl dl
    c.ecx = c.edx;  // 005089DC mov ecx, edx
    if (c.ecx != 0) goto loc_00508960;  // 005089E0 jnz 0x00508960
    c.esi = 0u;  // 005089E6 xor esi, esi
loc_005089E8:
    W32(c.esp + 0x14u, c.esi);  // 005089E8 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.esi);  // 005089EC mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 005089F0 mov [esp+0x1C], esi
    c.ecx = c.esp + 0x14u;  // 005089F4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005089F8 push ecx
    c.ecx = c.eax + 0x9B8u;  // 005089F9 lea ecx, [eax+0x9B8]
    W32(c.esp + 0x2Cu, c.esi);  // 005089FF mov [esp+0x2C], esi
    CallAt(c, 0x0045C270, 0x00508A08);  // 00508A03 call 0x0045C270
    c.eax = R32(0x921DBCu);  // 00508A08 mov eax, [0x00921DBC]
    ua = R32(c.eax + 0x8B8u); ub = c.esi;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00508A13 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (int32_t(ua) <= int32_t(ub)) goto loc_00508A5B;  // 00508A1B jle 0x00508A5B
    c.ecx = c.ecx;  // 00508A1D lea ecx, [ecx]
loc_00508A20:
    c.edi = c.eax + 0x8B0u;  // 00508A20 lea edi, [eax+0x8B0]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00508A29 jb 0x00508A3A
        c.eax = c.esi + 0x1u;  // 00508A2B lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00508A2E lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00508A31 push ecx
        Push(c, c.eax);  // 00508A32 push eax
        c.ecx = c.edi;  // 00508A33 mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x00508A3A);  // 00508A35 call 0x0045CAD0
    }
    c.edx = R32(c.edi);  // 00508A3A mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00508A3C lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00508A3F mov eax, [eax]
    Push(c, c.eax);  // 00508A41 push eax
    CallAt(c, R32(0x9221F4u), 0x00508A48);  // 00508A42 call [0x009221F4]
    c.eax = R32(0x921DBCu);  // 00508A48 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x8B8u);  // 00508A4D mov ecx, [eax+0x8B8]
    c.esp = c.esp + 0x4u;  // 00508A53 add esp, 0x04
    c.esi = c.esi + 1u;  // 00508A56 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00508A20;  // 00508A59 jl 0x00508A20
loc_00508A5B:
    Push(c, c.ecx);  // 00508A5B push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00508A5C mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00508A60 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00508A62 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00508A66 mov [eax], ecx
    CallAt(c, 0x004FF1D0, 0x00508A6D);  // 00508A68 call 0x004FF1D0
    c.ecx = R32(c.esp + 0x24u);  // 00508A6D mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00508A71 add esp, 0x04
    c.edi = Pop(c);  // 00508A74 pop edi
    c.esi = Pop(c);  // 00508A75 pop esi
    c.ebp = Pop(c);  // 00508A76 pop ebp
    W32(c.fs_base, c.ecx);  // 00508A77 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00508A7E pop ebx
    c.esp = c.esp + 0x1Cu;  // 00508A7F add esp, 0x1C
    return Ret(c);  // 00508A82 ret
}

// BroLvl_kasserine_pass_CanyonDust (0050BFB0): the texts script_origin, canyon_dust, duststorm_heavy_lc; calls ScriptString_FromText, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, PtrArray_PushBack_ORAN, Scr_Free; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x922928, 0x92216C, 0x9221DC; a loop; an SEH frame
void BroLvl_kasserine_pass_CanyonDust(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0050BFB0 push 0xFFFFFFFF
    Push(c, 0x347B45u);  // 0050BFB2 push 0x347B45
    c.eax = R32(c.fs_base);  // 0050BFB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050BFBD push eax
    W32(c.fs_base, c.esp);  // 0050BFBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0050BFC5 sub esp, 0x28
    c.eax = R32(0x921DBCu);  // 0050BFC8 mov eax, [0x00921DBC]
    Push(c, c.ebx);  // 0050BFCD push ebx
    c.ebx = 0u;  // 0050BFCE xor ebx, ebx
    W8(c.eax + 0x96Cu, uint8_t((c.ebx & 0xFF)));  // 0050BFD0 mov byte ptr [eax+0x96C], bl
    Push(c, c.esi);  // 0050BFD6 push esi
    W32(c.esp + 0xCu, c.ebx);  // 0050BFD7 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0050BFDB mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0050BFDF mov [esp+0x14], ebx
    Push(c, 0x83AB88u);  // 0050BFE3 push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 0050BFE8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebx);  // 0050BFEC mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x0050BFF5);  // 0050BFF0 call 0x0011EB50
    c.ecx = R32(0x921DD0u);  // 0050BFF5 mov ecx, [0x00921DD0]
    Push(c, c.ecx);  // 0050BFFB push ecx
    c.edx = c.esp + 0x28u;  // 0050BFFC lea edx, [esp+0x28]
    Push(c, c.edx);  // 0050C000 push edx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0050C001 mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x922B20u), 0x0050C00C);  // 0050C006 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0050C00C mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 0050C00E mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050C012 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0050C015 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0050C019 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 0050C01C push ebx
    c.ecx = c.esp + 0x24u;  // 0050C01D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0050C021 push ecx
    c.edx = c.esp + 0x18u;  // 0050C022 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0050C026 push edx
    W32(c.esp + 0x34u, c.eax);  // 0050C027 mov [esp+0x34], eax
    CallAt(c, R32(0x9222F0u), 0x0050C031);  // 0050C02B call [0x009222F0]
    c.ecx = R32(0x921DBCu);  // 0050C031 mov ecx, [0x00921DBC]
    W32(c.ecx + 0x8ACu, c.eax);  // 0050C037 mov [ecx+0x8AC], eax
    c.esp = c.esp + 0x14u;  // 0050C03D add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0050C040 lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0050C044 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0050C04D);  // 0050C048 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 0050C04D mov edx, [0x00921DBC]
    c.ecx = R32(0x921DD0u);  // 0050C053 mov ecx, [0x00921DD0]
    c.eax = R32(c.edx + 0x8ACu);  // 0050C059 mov eax, [edx+0x8AC]
    Push(c, c.ecx);  // 0050C05F push ecx
    Push(c, c.eax);  // 0050C060 push eax
    CallAt(c, R32(0x9224FCu), 0x0050C067);  // 0050C061 call [0x009224FC]
    Push(c, 0xCu);  // 0050C067 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050C06F);  // 0050C069 call [0x00922928]
    c.esi = R32(c.esp + 0x4Cu);  // 0050C06F mov esi, [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 0050C073 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0050C078 jz 0x0050C08C
        W32(c.eax, 0x7F5BA0u);  // 0050C07A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x507B30u);  // 0050C080 mov dword ptr [eax+0x04], 0x507B30
        W32(c.eax + 0x8u, c.esi);  // 0050C087 mov [eax+0x08], esi
        goto loc_0050C08E;  // 0050C08A jmp 0x0050C08E
    }
    c.eax = 0u;  // 0050C08C xor eax, eax
loc_0050C08E:
    Push(c, c.ebx);  // 0050C08E push ebx
    Push(c, c.eax);  // 0050C08F push eax
    Push(c, c.esi);  // 0050C090 push esi
    Push(c, c.ebx);  // 0050C091 push ebx
    Push(c, c.ebx);  // 0050C092 push ebx
    Push(c, c.ebx);  // 0050C093 push ebx
    CallAt(c, R32(0x92216Cu), 0x0050C09A);  // 0050C094 call [0x0092216C]
    Push(c, 0xCu);  // 0050C09A push 0x0C
    CallAt(c, R32(0x922928u), 0x0050C0A2);  // 0050C09C call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0050C0A2 add esp, 0x1C
    if (c.eax != c.ebx) {  // 0050C0A7 jz 0x0050C0BB
        W32(c.eax, 0x7F5BA0u);  // 0050C0A9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x507A20u);  // 0050C0AF mov dword ptr [eax+0x04], 0x507A20
        W32(c.eax + 0x8u, c.esi);  // 0050C0B6 mov [eax+0x08], esi
        goto loc_0050C0BD;  // 0050C0B9 jmp 0x0050C0BD
    }
    c.eax = 0u;  // 0050C0BB xor eax, eax
loc_0050C0BD:
    Push(c, c.ebx);  // 0050C0BD push ebx
    Push(c, c.eax);  // 0050C0BE push eax
    Push(c, c.esi);  // 0050C0BF push esi
    Push(c, c.ebx);  // 0050C0C0 push ebx
    Push(c, c.ebx);  // 0050C0C1 push ebx
    Push(c, c.ebx);  // 0050C0C2 push ebx
    CallAt(c, R32(0x92216Cu), 0x0050C0C9);  // 0050C0C3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0050C0C9 add esp, 0x18
    Push(c, 0x801574u);  // 0050C0CC push 0x801574
    c.ecx = c.esp + 0x44u;  // 0050C0D1 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0050C0DA);  // 0050C0D5 call 0x0011EB50
    Push(c, c.ebx);  // 0050C0DA push ebx
    c.edx = c.esp + 0x10u;  // 0050C0DB lea edx, [esp+0x10]
    Push(c, c.edx);  // 0050C0DF push edx
    c.eax = 0xD786B4Cu;  // 0050C0E0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0050C0E5 push eax
    c.eax = c.esp + 0x4Cu;  // 0050C0E6 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0050C0EA push eax
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0050C0EB mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011F5D0, 0x0050C0F5);  // 0050C0F0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0050C0F5 add esp, 0x10
    c.ecx = c.esp + 0x40u;  // 0050C0F8 lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0050C0FC mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0050C105);  // 0050C100 call 0x0011D640
    c.edx = R32(c.esp + 0x14u);  // 0050C105 mov edx, [esp+0x14]
    c.eax = 0u;  // 0050C109 xor eax, eax
    c.esi = 0u;  // 0050C10B xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 0050C10F setnle al
    if (c.eax == c.ebx) goto loc_0050C1AC;  // 0050C114 jz 0x0050C1AC
    Push(c, c.edi);  // 0050C11A push edi
    goto loc_0050C120;  // 0050C11B jmp 0x0050C120
loc_0050C120:
    Push(c, 0x7FCF50u);  // 0050C120 push 0x7FCF50
    c.ecx = c.esp + 0x48u;  // 0050C125 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0050C12E);  // 0050C129 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x18u);
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 0050C132 mov byte ptr [esp+0x3C], 0x03
    if (ua < ub) {  // 0050C137 jnb 0x0050C142
        c.ecx = R32(c.esp + 0x10u);  // 0050C139 mov ecx, [esp+0x10]
        c.eax = c.ecx + c.esi * 4;  // 0050C13D lea eax, [ecx+esi*4]
        goto loc_0050C15A;  // 0050C140 jmp 0x0050C15A
    }
    c.eax = c.esi + 0x1u;  // 0050C142 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0050C145 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0050C148 push edx
    Push(c, c.eax);  // 0050C149 push eax
    c.ecx = c.esp + 0x18u;  // 0050C14A lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0050C153);  // 0050C14E call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 0050C153 mov eax, [esp+0x10]
    c.eax = c.eax + c.esi * 4;  // 0050C157 lea eax, [eax+esi*4]
loc_0050C15A:
    c.eax = R32(c.eax);  // 0050C15A mov eax, [eax]
    Push(c, c.ebx);  // 0050C15C push ebx
    Push(c, c.ebx);  // 0050C15D push ebx
    Push(c, c.ebx);  // 0050C15E push ebx
    c.ecx = c.esp + 0x50u;  // 0050C15F lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0050C163 push ecx
    Push(c, c.eax);  // 0050C164 push eax
    CallAt(c, R32(0x9221DCu), 0x0050C16B);  // 0050C165 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0050C16B add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 0050C16E lea ecx, [esp+0x44]
    c.edi = c.eax;  // 0050C172 mov edi, eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0050C174 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0050C17D);  // 0050C178 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 0050C17D mov ecx, [0x00921DBC]
    c.edx = c.esp + 0xCu;  // 0050C183 lea edx, [esp+0x0C]
    c.ecx = c.ecx + 0x8B0u;  // 0050C187 add ecx, 0x8B0
    Push(c, c.edx);  // 0050C18D push edx
    W32(c.esp + 0x10u, c.edi);  // 0050C18E mov [esp+0x10], edi
    CallAt(c, 0x004B1370, 0x0050C197);  // 0050C192 call 0x004B1370
    c.edx = R32(c.esp + 0x18u);  // 0050C197 mov edx, [esp+0x18]
    c.esi = c.esi + 1u;  // 0050C19B inc esi
    c.eax = 0u;  // 0050C19C xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0050C1A0 setl al
    if (c.eax != c.ebx) goto loc_0050C120;  // 0050C1A5 jnz 0x0050C120
    c.edi = Pop(c);  // 0050C1AB pop edi
loc_0050C1AC:
    c.eax = R32(c.esp + 0xCu);  // 0050C1AC mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 0050C1B0 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0050C1B3 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0050C1BB pop ebx
    if (ua != ub) {  // 0050C1BC jz 0x0050C1C7
        Push(c, c.eax);  // 0050C1BE push eax
        CallAt(c, 0x002F5E10, 0x0050C1C4);  // 0050C1BF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050C1C4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 0050C1C7 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 0050C1CB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 0050C1D2 add esp, 0x34
    return Ret(c);  // 0050C1D5 ret
}

// BroLvl_kasspass_SecondFoxholeTriggerOff (0050CB90): the trigger e3_player_in_second_foxhole found and turned off and a thread started; the texts e3_player_in_second_foxhole; calls ScriptString_FromText, ScriptString_Release, BroScr_TriggerOff; the script interface's 0x9221C4, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasspass_SecondFoxholeTriggerOff(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0050CB90 push 0xFFFFFFFF
    Push(c, 0x347BD3u);  // 0050CB92 push 0x347BD3
    c.eax = R32(c.fs_base);  // 0050CB97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050CB9D push eax
    W32(c.fs_base, c.esp);  // 0050CB9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0050CBA5 push ecx
    Push(c, c.esi);  // 0050CBA6 push esi
    Push(c, 0x7FFF1Cu);  // 0050CBA7 push 0x7FFF1C
    c.ecx = c.esp + 0x8u;  // 0050CBAC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0050CBB5);  // 0050CBB0 call 0x0011EB50
    Push(c, 0x0u);  // 0050CBB5 push 0x00
    Push(c, 0x0u);  // 0050CBB7 push 0x00
    Push(c, 0x0u);  // 0050CBB9 push 0x00
    c.eax = c.esp + 0x10u;  // 0050CBBB lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0050CBBF push 0xD786B4C
    Push(c, c.eax);  // 0050CBC4 push eax
    W32(c.esp + 0x24u, 0x0u);  // 0050CBC5 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x0050CBD3);  // 0050CBCD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0050CBD3 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0050CBD6 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0050CBDA mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0050CBDC mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050CBE9);  // 0050CBE4 call 0x0011D640
    Push(c, c.ecx);  // 0050CBE9 push ecx
    c.eax = c.esp;  // 0050CBEA mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0050CBEC mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 0050CBF0 mov [eax], esi
    CallAt(c, 0x0019B830, 0x0050CBF7);  // 0050CBF2 call 0x0019B830
    c.eax = R32(0x921DBCu);  // 0050CBF7 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 0050CBFC add esp, 0x04
    if (c.eax != 0) {  // 0050CC01 jz 0x0050CC08
        c.eax = c.eax + 0x4u;  // 0050CC03 add eax, 0x04
        goto loc_0050CC0A;  // 0050CC06 jmp 0x0050CC0A
    }
    c.eax = 0u;  // 0050CC08 xor eax, eax
loc_0050CC0A:
    c.esi = R32(c.eax);  // 0050CC0A mov esi, [eax]
    Push(c, 0xCu);  // 0050CC0C push 0x0C
    CallAt(c, R32(0x922928u), 0x0050CC14);  // 0050CC0E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050CC14 add esp, 0x04
    if (c.eax != 0) {  // 0050CC19 jz 0x0050CC2D
        W32(c.eax, 0x7F5BA0u);  // 0050CC1B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x508B80u);  // 0050CC21 mov dword ptr [eax+0x04], 0x508B80
        W32(c.eax + 0x8u, c.esi);  // 0050CC28 mov [eax+0x08], esi
        goto loc_0050CC2F;  // 0050CC2B jmp 0x0050CC2F
    }
    c.eax = 0u;  // 0050CC2D xor eax, eax
loc_0050CC2F:
    Push(c, 0x0u);  // 0050CC2F push 0x00
    Push(c, c.eax);  // 0050CC31 push eax
    Push(c, c.esi);  // 0050CC32 push esi
    Push(c, 0x0u);  // 0050CC33 push 0x00
    Push(c, 0x0u);  // 0050CC35 push 0x00
    Push(c, 0x0u);  // 0050CC37 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050CC3F);  // 0050CC39 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0050CC3F mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0050CC44 add esp, 0x18
    if (c.eax != 0) {  // 0050CC49 jz 0x0050CC50
        c.eax = c.eax + 0x4u;  // 0050CC4B add eax, 0x04
        goto loc_0050CC52;  // 0050CC4E jmp 0x0050CC52
    }
    c.eax = 0u;  // 0050CC50 xor eax, eax
loc_0050CC52:
    c.esi = R32(c.eax);  // 0050CC52 mov esi, [eax]
    Push(c, 0xCu);  // 0050CC54 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050CC5C);  // 0050CC56 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050CC5C add esp, 0x04
    if (c.eax != 0) {  // 0050CC61 jz 0x0050CC75
        W32(c.eax, 0x7F5BA0u);  // 0050CC63 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5010A0u);  // 0050CC69 mov dword ptr [eax+0x04], 0x5010A0
        W32(c.eax + 0x8u, c.esi);  // 0050CC70 mov [eax+0x08], esi
        goto loc_0050CC77;  // 0050CC73 jmp 0x0050CC77
    }
    c.eax = 0u;  // 0050CC75 xor eax, eax
loc_0050CC77:
    Push(c, 0x0u);  // 0050CC77 push 0x00
    Push(c, c.eax);  // 0050CC79 push eax
    Push(c, c.esi);  // 0050CC7A push esi
    Push(c, 0x0u);  // 0050CC7B push 0x00
    Push(c, 0x0u);  // 0050CC7D push 0x00
    Push(c, 0x0u);  // 0050CC7F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050CC87);  // 0050CC81 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0050CC87 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0050CC8C add esp, 0x18
    if (c.eax != 0) {  // 0050CC91 jz 0x0050CC98
        c.eax = c.eax + 0x4u;  // 0050CC93 add eax, 0x04
        goto loc_0050CC9A;  // 0050CC96 jmp 0x0050CC9A
    }
    c.eax = 0u;  // 0050CC98 xor eax, eax
loc_0050CC9A:
    c.esi = R32(c.eax);  // 0050CC9A mov esi, [eax]
    Push(c, 0xCu);  // 0050CC9C push 0x0C
    CallAt(c, R32(0x922928u), 0x0050CCA4);  // 0050CC9E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050CCA4 add esp, 0x04
    if (c.eax != 0) {  // 0050CCA9 jz 0x0050CCBD
        W32(c.eax, 0x7F5BA0u);  // 0050CCAB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EFE20u);  // 0050CCB1 mov dword ptr [eax+0x04], 0x4EFE20
        W32(c.eax + 0x8u, c.esi);  // 0050CCB8 mov [eax+0x08], esi
        goto loc_0050CCBF;  // 0050CCBB jmp 0x0050CCBF
    }
    c.eax = 0u;  // 0050CCBD xor eax, eax
loc_0050CCBF:
    Push(c, 0x0u);  // 0050CCBF push 0x00
    Push(c, c.eax);  // 0050CCC1 push eax
    Push(c, c.esi);  // 0050CCC2 push esi
    Push(c, 0x0u);  // 0050CCC3 push 0x00
    Push(c, 0x0u);  // 0050CCC5 push 0x00
    Push(c, 0x0u);  // 0050CCC7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050CCCF);  // 0050CCC9 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 0050CCCF mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 0050CCD3 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0050CCD6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0050CCDD pop esi
    c.esp = c.esp + 0x10u;  // 0050CCDE add esp, 0x10
    return Ret(c);  // 0050CCE1 ret
}

// BroLvl_kasserine_pass_SetupSquad (0050E460): the texts r_znear, hawkins, denley, Pvt. Denley, Sgt. Hawkins; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy; the script interface's 0x9222E4, 0x9221C4, 0x922D2C, 0x922B94, 0x922928, 0x92216C, 0x92255C, 0x922200; an SEH frame
void BroLvl_kasserine_pass_SetupSquad(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0050E460 push 0xFFFFFFFF
    Push(c, 0x347D3Fu);  // 0050E462 push 0x347D3F
    c.eax = R32(c.fs_base);  // 0050E467 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050E46D push eax
    W32(c.fs_base, c.esp);  // 0050E46E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0050E475 sub esp, 0x08
    Push(c, c.esi);  // 0050E478 push esi
    Push(c, c.edi);  // 0050E479 push edi
    Push(c, 0x8351BCu);  // 0050E47A push 0x8351BC
    Push(c, 0x83C35Cu);  // 0050E47F push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x0050E48A);  // 0050E484 call [0x009222E4]
    c.eax = R32(0x921DBCu);  // 0050E48A mov eax, [0x00921DBC]
    W32(c.eax + 0x508u, 0x0u);  // 0050E48F mov dword ptr [eax+0x508], 0x00
    c.ecx = R32(0x921DBCu);  // 0050E499 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0050E49F add esp, 0x08
    W32(c.ecx + 0x5A8u, 0x80u);  // 0050E4A2 mov dword ptr [ecx+0x5A8], 0x80
    Push(c, 0x7F96D8u);  // 0050E4AC push 0x7F96D8
    c.ecx = c.esp + 0xCu;  // 0050E4B1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0050E4BA);  // 0050E4B5 call 0x0011EB50
    Push(c, 0x0u);  // 0050E4BA push 0x00
    Push(c, 0x0u);  // 0050E4BC push 0x00
    Push(c, 0x0u);  // 0050E4BE push 0x00
    c.edx = c.esp + 0x14u;  // 0050E4C0 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0050E4C4 push 0xD786B4C
    Push(c, c.edx);  // 0050E4C9 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 0050E4CA mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0050E4D8);  // 0050E4D2 call [0x009221C4]
    c.ecx = R32(0x921DBCu);  // 0050E4D8 mov ecx, [0x00921DBC]
    W32(c.ecx + 0x880u, c.eax);  // 0050E4DE mov [ecx+0x880], eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 0050E4E4 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0050E4E7 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0050E4EA lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 0050E4EE mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0050E4F7);  // 0050E4F2 call 0x0011D640
    Push(c, 0x7F96C0u);  // 0050E4F7 push 0x7F96C0
    c.ecx = c.esp + 0xCu;  // 0050E4FC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0050E505);  // 0050E500 call 0x0011EB50
    Push(c, 0x0u);  // 0050E505 push 0x00
    Push(c, 0x0u);  // 0050E507 push 0x00
    Push(c, 0x0u);  // 0050E509 push 0x00
    c.edx = c.esp + 0x14u;  // 0050E50B lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0050E50F push 0xD786B4C
    Push(c, c.edx);  // 0050E514 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 0050E515 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0050E523);  // 0050E51D call [0x009221C4]
    c.ecx = R32(0x921DBCu);  // 0050E523 mov ecx, [0x00921DBC]
    W32(c.ecx + 0x974u, c.eax);  // 0050E529 mov [ecx+0x974], eax
    c.esp = c.esp + 0x14u;  // 0050E52F add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0050E532 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 0050E536 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0050E53F);  // 0050E53A call 0x0011D640
    Push(c, 0x7F9674u);  // 0050E53F push 0x7F9674
    c.ecx = c.esp + 0xCu;  // 0050E544 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0050E54D);  // 0050E548 call 0x0011EB50
    c.esi = R32(0x921DBCu);  // 0050E54D mov esi, [0x00921DBC]
    Push(c, c.ecx);  // 0050E553 push ecx
    c.edx = c.esp + 0xCu;  // 0050E554 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0050E558 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0050E55A mov [esp+0x10], esp
    Push(c, c.edx);  // 0050E55E push edx
    W32(c.esp + 0x20u, 0x2u);  // 0050E55F mov dword ptr [esp+0x20], 0x02
    c.esi = c.esi + 0x974u;  // 0050E567 add esi, 0x974
    CallAt(c, 0x0011D5E0, 0x0050E572);  // 0050E56D call 0x0011D5E0
    c.eax = R32(c.esi);  // 0050E572 mov eax, [esi]
    Push(c, c.eax);  // 0050E574 push eax
    CallAt(c, R32(0x922D2Cu), 0x0050E57B);  // 0050E575 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 0050E57B add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0050E57E lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 0050E582 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0050E58B);  // 0050E586 call 0x0011D640
    Push(c, 0x7F9680u);  // 0050E58B push 0x7F9680
    c.ecx = c.esp + 0xCu;  // 0050E590 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0050E599);  // 0050E594 call 0x0011EB50
    c.esi = R32(0x921DBCu);  // 0050E599 mov esi, [0x00921DBC]
    Push(c, c.ecx);  // 0050E59F push ecx
    c.edx = c.esp + 0xCu;  // 0050E5A0 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0050E5A4 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0050E5A6 mov [esp+0x10], esp
    Push(c, c.edx);  // 0050E5AA push edx
    W32(c.esp + 0x20u, 0x3u);  // 0050E5AB mov dword ptr [esp+0x20], 0x03
    c.esi = c.esi + 0x880u;  // 0050E5B3 add esi, 0x880
    CallAt(c, 0x0011D5E0, 0x0050E5BE);  // 0050E5B9 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0050E5BE mov eax, [esi]
    Push(c, c.eax);  // 0050E5C0 push eax
    CallAt(c, R32(0x922D2Cu), 0x0050E5C7);  // 0050E5C1 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 0050E5C7 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0050E5CA lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 0050E5CE mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0050E5D7);  // 0050E5D2 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 0050E5D7 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 0050E5DD mov edx, [ecx+0x974]
    Push(c, 0x3E8u);  // 0050E5E3 push 0x3E8
    Push(c, c.edx);  // 0050E5E8 push edx
    CallAt(c, R32(0x922B94u), 0x0050E5EF);  // 0050E5E9 call [0x00922B94]
    c.eax = R32(0x921DBCu);  // 0050E5EF mov eax, [0x00921DBC]
    c.esi = R32(c.eax + 0x880u);  // 0050E5F4 mov esi, [eax+0x880]
    Push(c, 0xCu);  // 0050E5FA push 0x0C
    CallAt(c, R32(0x922928u), 0x0050E602);  // 0050E5FC call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0050E602 add esp, 0x0C
    ua = c.eax;
    c.edi = 0x1A95A0u;  // 0050E607 mov edi, 0x1A95A0
    if (ua != 0) {  // 0050E60C jz 0x0050E61C
        W32(c.eax, 0x7F5BA0u);  // 0050E60E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0050E614 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0050E617 mov [eax+0x08], esi
        goto loc_0050E61E;  // 0050E61A jmp 0x0050E61E
    }
    c.eax = 0u;  // 0050E61C xor eax, eax
loc_0050E61E:
    Push(c, 0x0u);  // 0050E61E push 0x00
    Push(c, c.eax);  // 0050E620 push eax
    Push(c, c.esi);  // 0050E621 push esi
    Push(c, 0x0u);  // 0050E622 push 0x00
    Push(c, 0x0u);  // 0050E624 push 0x00
    Push(c, 0x0u);  // 0050E626 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050E62E);  // 0050E628 call [0x0092216C]
    c.ecx = R32(0x921DBCu);  // 0050E62E mov ecx, [0x00921DBC]
    c.esi = R32(c.ecx + 0x974u);  // 0050E634 mov esi, [ecx+0x974]
    Push(c, 0xCu);  // 0050E63A push 0x0C
    CallAt(c, R32(0x922928u), 0x0050E642);  // 0050E63C call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0050E642 add esp, 0x1C
    if (c.eax != 0) {  // 0050E647 jz 0x0050E657
        W32(c.eax, 0x7F5BA0u);  // 0050E649 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0050E64F mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0050E652 mov [eax+0x08], esi
        goto loc_0050E659;  // 0050E655 jmp 0x0050E659
    }
    c.eax = 0u;  // 0050E657 xor eax, eax
loc_0050E659:
    Push(c, 0x0u);  // 0050E659 push 0x00
    Push(c, c.eax);  // 0050E65B push eax
    Push(c, c.esi);  // 0050E65C push esi
    Push(c, 0x0u);  // 0050E65D push 0x00
    Push(c, 0x0u);  // 0050E65F push 0x00
    Push(c, 0x0u);  // 0050E661 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050E669);  // 0050E663 call [0x0092216C]
    c.edx = R32(0x921DBCu);  // 0050E669 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 0050E66F mov eax, [edx+0x880]
    Push(c, 0x0u);  // 0050E675 push 0x00
    Push(c, c.eax);  // 0050E677 push eax
    CallAt(c, R32(0x92255Cu), 0x0050E67E);  // 0050E678 call [0x0092255C]
    c.ecx = R32(0x921DBCu);  // 0050E67E mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 0050E684 mov edx, [ecx+0x974]
    Push(c, 0x0u);  // 0050E68A push 0x00
    Push(c, c.edx);  // 0050E68C push edx
    CallAt(c, R32(0x92255Cu), 0x0050E693);  // 0050E68D call [0x0092255C]
    c.eax = R32(0x921DBCu);  // 0050E693 mov eax, [0x00921DBC]
    W32(c.eax + 0x930u, 0x2710u);  // 0050E698 mov dword ptr [eax+0x930], 0x2710
    c.ecx = R32(0x921DBCu);  // 0050E6A2 mov ecx, [0x00921DBC]
    c.esi = R32(c.ecx + 0x4u);  // 0050E6A8 mov esi, [ecx+0x04]
    Push(c, 0xCu);  // 0050E6AB push 0x0C
    CallAt(c, R32(0x922928u), 0x0050E6B3);  // 0050E6AD call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 0050E6B3 add esp, 0x2C
    if (c.eax != 0) {  // 0050E6B8 jz 0x0050E6CC
        W32(c.eax, 0x7F5BA0u);  // 0050E6BA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x50BFB0u);  // 0050E6C0 mov dword ptr [eax+0x04], 0x50BFB0
        W32(c.eax + 0x8u, c.esi);  // 0050E6C7 mov [eax+0x08], esi
        goto loc_0050E6CE;  // 0050E6CA jmp 0x0050E6CE
    }
    c.eax = 0u;  // 0050E6CC xor eax, eax
loc_0050E6CE:
    Push(c, 0x0u);  // 0050E6CE push 0x00
    Push(c, c.eax);  // 0050E6D0 push eax
    Push(c, c.esi);  // 0050E6D1 push esi
    Push(c, 0x0u);  // 0050E6D2 push 0x00
    Push(c, 0x0u);  // 0050E6D4 push 0x00
    Push(c, 0x0u);  // 0050E6D6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050E6DE);  // 0050E6D8 call [0x0092216C]
    Push(c, 0xBF834F76u);  // 0050E6DE push 0xBF834F76
    CallAt(c, R32(0x922200u), 0x0050E6E9);  // 0050E6E3 call [0x00922200]
    c.ecx = R32(c.esp + 0x2Cu);  // 0050E6E9 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x1Cu;  // 0050E6ED add esp, 0x1C
    c.edi = Pop(c);  // 0050E6F0 pop edi
    W32(c.fs_base, c.ecx);  // 0050E6F1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0050E6F8 pop esi
    c.esp = c.esp + 0x14u;  // 0050E6F9 add esp, 0x14
    return Ret(c);  // 0050E6FC ret
}

// BroLvl_kasspass_EntArrayByNameCopy (0050EFC0): the entity array of a name (EntArrayMap_Index_KASSPASS) copied and walked; calls Scr_HashScriptString, EntArrayMap_Index_KASSPASS, PtrVector_Assign_PROLOGUE_45C270, DynArray_Resize, Scr_Free, ScriptString_Release; the script interface's 0x922214, 0x922540, 0x9221A4; a loop; an SEH frame
void BroLvl_kasspass_EntArrayByNameCopy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0050EFC0 push 0xFFFFFFFF
    Push(c, 0x347E15u);  // 0050EFC2 push 0x347E15
    c.eax = R32(c.fs_base);  // 0050EFC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050EFCD push eax
    W32(c.fs_base, c.esp);  // 0050EFCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0050EFD5 sub esp, 0x1C
    Push(c, c.ebx);  // 0050EFD8 push ebx
    Push(c, c.ebp);  // 0050EFD9 push ebp
    c.ebp = 0u;  // 0050EFDA xor ebp, ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0050EFDC mov [esp+0x2C], ebp
    W32(c.esp + 0xCu, c.ebp);  // 0050EFE0 mov [esp+0x0C], ebp
    W32(c.esp + 0x10u, c.ebp);  // 0050EFE4 mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.ebp);  // 0050EFE8 mov [esp+0x14], ebp
    c.eax = c.esp + 0x38u;  // 0050EFEC lea eax, [esp+0x38]
    Push(c, c.eax);  // 0050EFF0 push eax
    c.ecx = c.esp + 0xCu;  // 0050EFF1 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0050EFF5 push ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0050EFF6 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D8B0, 0x0050F000);  // 0050EFFB call 0x0011D8B0
    c.ecx = R32(0x921DBCu);  // 0050F000 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0050F006 add esp, 0x08
    c.edx = c.esp + 0x8u;  // 0050F009 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0050F00D push edx
    c.ecx = c.ecx + 0x934u;  // 0050F00E add ecx, 0x934
    CallAt(c, 0x0052F760, 0x0050F019);  // 0050F014 call 0x0052F760
    Push(c, c.eax);  // 0050F019 push eax
    c.ecx = c.esp + 0x10u;  // 0050F01A lea ecx, [esp+0x10]
    CallAt(c, 0x0045C270, 0x0050F023);  // 0050F01E call 0x0045C270
    c.ebx = R32(c.esp + 0x14u);  // 0050F023 mov ebx, [esp+0x14]
    c.eax = 0u;  // 0050F027 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.ebp)) ? 1u : 0u);  // 0050F02B setnle al
    if (c.eax == c.ebp) goto loc_0050F0BF;  // 0050F030 jz 0x0050F0BF
    Push(c, c.esi);  // 0050F036 push esi
    Push(c, c.edi);  // 0050F037 push edi
    c.esi = 0x1u;  // 0050F038 mov esi, 0x01
    c.ecx = c.ecx;  // 0050F03D lea ecx, [ecx]
loc_0050F040:
    c.eax = c.esi - 0x1u;  // 0050F040 lea eax, [esi-0x01]
    if (c.eax < c.ebx) {  // 0050F045 jnb 0x0050F050
        c.eax = R32(c.esp + 0x14u);  // 0050F047 mov eax, [esp+0x14]
        c.edi = c.eax + c.ebp * 1;  // 0050F04B lea edi, [eax+ebp*1]
        goto loc_0050F069;  // 0050F04E jmp 0x0050F069
    }
    c.ecx = c.esi + 0x3u;  // 0050F050 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0050F053 push ecx
    Push(c, c.esi);  // 0050F054 push esi
    c.ecx = c.esp + 0x1Cu;  // 0050F055 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0050F05E);  // 0050F059 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0050F05E mov edx, [esp+0x14]
    c.ebx = R32(c.esp + 0x1Cu);  // 0050F062 mov ebx, [esp+0x1C]
    c.edi = c.edx + c.ebp * 1;  // 0050F066 lea edi, [edx+ebp*1]
loc_0050F069:
    c.eax = c.edi;  // 0050F069 mov eax, edi
    c.eax = R32(c.eax);  // 0050F06B mov eax, [eax]
    Push(c, c.eax);  // 0050F06D push eax
    CallAt(c, R32(0x922214u), 0x0050F074);  // 0050F06E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0050F074 add esp, 0x04
    if (c.eax != 0) {  // 0050F079 jz 0x0050F0A7
        c.eax = c.esi - 0x1u;  // 0050F07B lea eax, [esi-0x01]
        if (c.eax >= c.ebx) {  // 0050F080 jb 0x0050F09B
            c.ecx = c.esi + 0x3u;  // 0050F082 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 0050F085 push ecx
            Push(c, c.esi);  // 0050F086 push esi
            c.ecx = c.esp + 0x1Cu;  // 0050F087 lea ecx, [esp+0x1C]
            CallAt(c, 0x00015A90, 0x0050F090);  // 0050F08B call 0x00015A90
            c.edx = R32(c.esp + 0x14u);  // 0050F090 mov edx, [esp+0x14]
            c.ebx = R32(c.esp + 0x1Cu);  // 0050F094 mov ebx, [esp+0x1C]
            c.edi = c.edx + c.ebp * 1;  // 0050F098 lea edi, [edx+ebp*1]
        }
        c.edi = R32(c.edi);  // 0050F09B mov edi, [edi]
        Push(c, c.edi);  // 0050F09D push edi
        CallAt(c, R32(0x922540u), 0x0050F0A4);  // 0050F09E call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0050F0A4 add esp, 0x04
    }
    c.esi = c.esi + 1u;  // 0050F0A7 inc esi
    c.ecx = 0u;  // 0050F0A8 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0050F0AA lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0050F0AD add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0050F0B2 setl cl
    c.eax = c.ecx;  // 0050F0B5 mov eax, ecx
    if (c.eax != 0) goto loc_0050F040;  // 0050F0B9 jnz 0x0050F040
    c.edi = Pop(c);  // 0050F0BB pop edi
    c.ebp = 0u;  // 0050F0BC xor ebp, ebp
    c.esi = Pop(c);  // 0050F0BE pop esi
loc_0050F0BF:
    W32(c.esp + 0x18u, c.ebp);  // 0050F0BF mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0050F0C3 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 0050F0C7 mov [esp+0x20], ebp
    c.edx = c.esp + 0x18u;  // 0050F0CB lea edx, [esp+0x18]
    Push(c, c.edx);  // 0050F0CF push edx
    c.ecx = c.esp + 0x10u;  // 0050F0D0 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0050F0D4 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0045C270, 0x0050F0DE);  // 0050F0D9 call 0x0045C270
    W32(c.esp + 0x18u, c.ebp);  // 0050F0DE mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0050F0E2 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 0050F0E6 mov [esp+0x20], ebp
    c.eax = c.esp + 0x18u;  // 0050F0EA lea eax, [esp+0x18]
    Push(c, c.eax);  // 0050F0EE push eax
    c.ecx = c.esp + 0xCu;  // 0050F0EF lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0050F0F3 push ecx
    c.ecx = R32(0x921DBCu);  // 0050F0F4 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x934u;  // 0050F0FA add ecx, 0x934
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 0050F100 mov byte ptr [esp+0x34], 0x03
    CallAt(c, 0x0052F760, 0x0050F10A);  // 0050F105 call 0x0052F760
    c.ecx = c.eax;  // 0050F10A mov ecx, eax
    CallAt(c, 0x0045C270, 0x0050F111);  // 0050F10C call 0x0045C270
    c.edx = R32(c.esp + 0x34u);  // 0050F111 mov edx, [esp+0x34]
    Push(c, 0x4DEC9803u);  // 0050F115 push 0x4DEC9803
    Push(c, c.edx);  // 0050F11A push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0050F11B mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221A4u), 0x0050F126);  // 0050F120 call [0x009221A4]
    c.eax = R32(c.esp + 0x14u);  // 0050F126 mov eax, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 0050F12A add esp, 0x08
    ua = c.eax; ub = c.ebp;
    c.ebp = Pop(c);  // 0050F12F pop ebp
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0050F130 mov byte ptr [esp+0x28], 0x00
    c.ebx = Pop(c);  // 0050F135 pop ebx
    if (ua != ub) {  // 0050F136 jz 0x0050F141
        Push(c, c.eax);  // 0050F138 push eax
        CallAt(c, 0x002F5E10, 0x0050F13E);  // 0050F139 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050F13E add esp, 0x04
    }
    c.ecx = c.esp + 0x30u;  // 0050F141 lea ecx, [esp+0x30]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0050F145 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050F152);  // 0050F14D call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0050F152 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0050F156 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0050F15D add esp, 0x28
    return Ret(c);  // 0050F160 ret
}

// BroScr_SetWheelSmokeFxCall_KASSPASS_Allies (0050FFB0): a piece of BroScr_SetWheelSmokeFxCall_KASSPASS (+0x70); the allies team part of BroScr_SetWheelSmokeFxCall_KASSPASS; the texts allies, day; calls ScriptString_FromText, BroScr_NormalizeTeamName, ScrField_Default_8473DD9D, StringMap_Index_PROLOGUE_461120, Scr_SetMenuStrings; the script interface's 0x92222C, 0x922B94, 0x922928, 0x92216C
void BroScr_SetWheelSmokeFxCall_KASSPASS_Allies(X86Context& c) {
    Push(c, c.ecx);  // 0050FFB0 push ecx
    Push(c, c.esi);  // 0050FFB1 push esi
    Push(c, c.ecx);  // 0050FFB2 push ecx
    c.ecx = c.esp;  // 0050FFB3 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0050FFB5 mov [esp+0x08], esp
    Push(c, 0x832084u);  // 0050FFB9 push 0x832084
    CallAt(c, 0x0011EB50, 0x0050FFC3);  // 0050FFBE call 0x0011EB50
    c.esi = R32(c.esp + 0x10u);  // 0050FFC3 mov esi, [esp+0x10]
    Push(c, c.ecx);  // 0050FFC7 push ecx
    c.eax = c.esp;  // 0050FFC8 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0050FFCA mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0050FFCE mov [eax], esi
    CallAt(c, 0x00123470, 0x0050FFD5);  // 0050FFD0 call 0x00123470
    Push(c, 0x3E8u);  // 0050FFD5 push 0x3E8
    CallAt(c, R32(0x92222Cu), 0x0050FFE0);  // 0050FFDA call [0x0092222C]
    c.eax = c.eax + 0x1F4u;  // 0050FFE0 add eax, 0x1F4
    Push(c, c.eax);  // 0050FFE5 push eax
    Push(c, c.esi);  // 0050FFE6 push esi
    CallAt(c, R32(0x922B94u), 0x0050FFED);  // 0050FFE7 call [0x00922B94]
    Push(c, 0xCu);  // 0050FFED push 0x0C
    CallAt(c, R32(0x922928u), 0x0050FFF5);  // 0050FFEF call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0050FFF5 add esp, 0x18
    if (c.eax != 0) {  // 0050FFFA jz 0x0051000E
        W32(c.eax, 0x7F5BA0u);  // 0050FFFC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x14D0A0u);  // 00510002 mov dword ptr [eax+0x04], 0x14D0A0
        W32(c.eax + 0x8u, c.esi);  // 00510009 mov [eax+0x08], esi
        goto loc_00510010;  // 0051000C jmp 0x00510010
    }
    c.eax = 0u;  // 0051000E xor eax, eax
loc_00510010:
    Push(c, 0x0u);  // 00510010 push 0x00
    Push(c, c.eax);  // 00510012 push eax
    Push(c, c.esi);  // 00510013 push esi
    Push(c, 0x0u);  // 00510014 push 0x00
    Push(c, 0x0u);  // 00510016 push 0x00
    Push(c, 0x0u);  // 00510018 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00510020);  // 0051001A call [0x0092216C]
    Push(c, 0xCu);  // 00510020 push 0x0C
    CallAt(c, R32(0x922928u), 0x00510028);  // 00510022 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00510028 add esp, 0x1C
    if (c.eax != 0) {  // 0051002D jz 0x00510041
        W32(c.eax, 0x7F5BA0u);  // 0051002F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4FA950u);  // 00510035 mov dword ptr [eax+0x04], 0x4FA950
        W32(c.eax + 0x8u, c.esi);  // 0051003C mov [eax+0x08], esi
        goto loc_00510043;  // 0051003F jmp 0x00510043
    }
    c.eax = 0u;  // 00510041 xor eax, eax
loc_00510043:
    Push(c, 0x0u);  // 00510043 push 0x00
    Push(c, c.eax);  // 00510045 push eax
    Push(c, c.esi);  // 00510046 push esi
    Push(c, 0x0u);  // 00510047 push 0x00
    Push(c, 0x0u);  // 00510049 push 0x00
    Push(c, 0x0u);  // 0051004B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00510053);  // 0051004D call [0x0092216C]
    Push(c, 0xCu);  // 00510053 push 0x0C
    CallAt(c, R32(0x922928u), 0x0051005B);  // 00510055 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0051005B add esp, 0x1C
    if (c.eax != 0) {  // 00510060 jz 0x00510074
        W32(c.eax, 0x7F5BA0u);  // 00510062 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F3380u);  // 00510068 mov dword ptr [eax+0x04], 0x4F3380
        W32(c.eax + 0x8u, c.esi);  // 0051006F mov [eax+0x08], esi
        goto loc_00510076;  // 00510072 jmp 0x00510076
    }
    c.eax = 0u;  // 00510074 xor eax, eax
loc_00510076:
    Push(c, 0x0u);  // 00510076 push 0x00
    Push(c, c.eax);  // 00510078 push eax
    Push(c, c.esi);  // 00510079 push esi
    Push(c, 0x0u);  // 0051007A push 0x00
    Push(c, 0x0u);  // 0051007C push 0x00
    Push(c, 0x0u);  // 0051007E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00510086);  // 00510080 call [0x0092216C]
    Push(c, 0x10u);  // 00510086 push 0x10
    CallAt(c, R32(0x922928u), 0x0051008E);  // 00510088 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0051008E add esp, 0x1C
    if (c.eax != 0) {  // 00510093 jz 0x005100AE
        W32(c.eax, 0x7F4A1Cu);  // 00510095 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x134A90u);  // 0051009B mov dword ptr [eax+0x04], 0x134A90
        W32(c.eax + 0x8u, c.esi);  // 005100A2 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 005100A5 mov dword ptr [eax+0x0C], 0x01
        goto loc_005100B0;  // 005100AC jmp 0x005100B0
    }
    c.eax = 0u;  // 005100AE xor eax, eax
loc_005100B0:
    Push(c, 0x0u);  // 005100B0 push 0x00
    Push(c, c.eax);  // 005100B2 push eax
    Push(c, c.esi);  // 005100B3 push esi
    Push(c, 0x0u);  // 005100B4 push 0x00
    Push(c, 0x0u);  // 005100B6 push 0x00
    Push(c, 0x0u);  // 005100B8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005100C0);  // 005100BA call [0x0092216C]
    Push(c, 0xCu);  // 005100C0 push 0x0C
    CallAt(c, R32(0x922928u), 0x005100C8);  // 005100C2 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005100C8 add esp, 0x1C
    if (c.eax != 0) {  // 005100CD jz 0x005100E1
        W32(c.eax, 0x7F5BA0u);  // 005100CF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x153210u);  // 005100D5 mov dword ptr [eax+0x04], 0x153210
        W32(c.eax + 0x8u, c.esi);  // 005100DC mov [eax+0x08], esi
        goto loc_005100E3;  // 005100DF jmp 0x005100E3
    }
    c.eax = 0u;  // 005100E1 xor eax, eax
loc_005100E3:
    Push(c, 0x0u);  // 005100E3 push 0x00
    Push(c, c.eax);  // 005100E5 push eax
    Push(c, c.esi);  // 005100E6 push esi
    Push(c, 0x0u);  // 005100E7 push 0x00
    Push(c, 0x0u);  // 005100E9 push 0x00
    Push(c, 0x0u);  // 005100EB push 0x00
    CallAt(c, R32(0x92216Cu), 0x005100F3);  // 005100ED call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005100F3 add esp, 0x14
    c.eax = c.esp;  // 005100F6 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005100F8 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 005100FC mov [eax], esi
    CallAt(c, 0x0012B830, 0x00510103);  // 005100FE call 0x0012B830
    W32(c.eax, 0x10u);  // 00510103 mov dword ptr [eax], 0x10
    c.ecx = R32(0x921DBCu);  // 00510109 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 0051010F add esp, 0x04
    c.eax = c.esp + 0xCu;  // 00510112 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00510116 push eax
    c.ecx = c.ecx + 0x57Cu;  // 00510117 add ecx, 0x57C
    W32(c.esp + 0x10u, 0x438C482Fu);  // 0051011D mov dword ptr [esp+0x10], 0x438C482F
    CallAt(c, 0x00461120, 0x0051012A);  // 00510125 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 0051012D jnz 0x00510151
        Push(c, c.ecx);  // 0051012F push ecx
        c.ecx = c.esp;  // 00510130 mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 00510132 mov [esp+0x10], esp
        Push(c, 0x7FF364u);  // 00510136 push 0x7FF364
        CallAt(c, 0x0011EB50, 0x00510140);  // 0051013B call 0x0011EB50
        Push(c, c.ecx);  // 00510140 push ecx
        c.eax = c.esp;  // 00510141 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 00510143 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 00510147 mov [eax], esi
        CallAt(c, 0x0015D170, 0x0051014E);  // 00510149 call 0x0015D170
        c.esp = c.esp + 0x8u;  // 0051014E add esp, 0x08
    }
    Push(c, 0xCu);  // 00510151 push 0x0C
    CallAt(c, R32(0x922928u), 0x00510159);  // 00510153 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00510159 add esp, 0x04
    if (c.eax != 0) {  // 0051015E jz 0x00510172
        W32(c.eax, 0x7F5BA0u);  // 00510160 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1655F0u);  // 00510166 mov dword ptr [eax+0x04], 0x1655F0
        W32(c.eax + 0x8u, c.esi);  // 0051016D mov [eax+0x08], esi
        goto loc_00510174;  // 00510170 jmp 0x00510174
    }
    c.eax = 0u;  // 00510172 xor eax, eax
loc_00510174:
    Push(c, 0x0u);  // 00510174 push 0x00
    Push(c, c.eax);  // 00510176 push eax
    Push(c, c.esi);  // 00510177 push esi
    Push(c, 0x0u);  // 00510178 push 0x00
    Push(c, 0x0u);  // 0051017A push 0x00
    Push(c, 0x0u);  // 0051017C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00510184);  // 0051017E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00510184 add esp, 0x18
    c.esi = Pop(c);  // 00510187 pop esi
    c.ecx = Pop(c);  // 00510188 pop ecx
    return Ret(c);  // 00510189 ret
}

// BroLvl_kasspass_AxisTankGunner (00510270): the axis team's mg34_german_tank thread started (Scr_StartThread_ent_str_PROLOGUE); the texts axis, mg34_german_tank, day; calls ScriptString_FromText, BroScr_NormalizeTeamName, ScrField_Default_6E688ECD, Scr_StartThread_ent_str_PROLOGUE, ScriptString_Release, ScrField_Default_8473DD9D, StringMap_Index_PROLOGUE_461120, Scr_SetMenuStrings; the script interface's 0x922214, 0x92222C, 0x922B94, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasspass_AxisTankGunner(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00510270 push 0xFFFFFFFF
    Push(c, 0x347F1Cu);  // 00510272 push 0x347F1C
    c.eax = R32(c.fs_base);  // 00510277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051027D push eax
    W32(c.fs_base, c.esp);  // 0051027E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00510285 push ecx
    Push(c, c.esi);  // 00510286 push esi
    Push(c, c.ecx);  // 00510287 push ecx
    c.ecx = c.esp;  // 00510288 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0051028A mov [esp+0x08], esp
    Push(c, 0x83208Cu);  // 0051028E push 0x83208C
    W32(c.esp + 0x18u, 0x0u);  // 00510293 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x005102A0);  // 0051029B call 0x0011EB50
    c.esi = R32(c.esp + 0x1Cu);  // 005102A0 mov esi, [esp+0x1C]
    Push(c, c.ecx);  // 005102A4 push ecx
    c.eax = c.esp;  // 005102A5 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005102A7 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005102AB mov [eax], esi
    CallAt(c, 0x00123470, 0x005102B2);  // 005102AD call 0x00123470
    c.eax = R32(0x921DBCu);  // 005102B2 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x6ECu);  // 005102B7 mov ecx, [eax+0x6EC]
    Push(c, c.ecx);  // 005102BD push ecx
    CallAt(c, R32(0x922214u), 0x005102C4);  // 005102BE call [0x00922214]
    c.esp = c.esp + 0xCu;  // 005102C4 add esp, 0x0C
    if (c.eax != 0) {  // 005102C9 jz 0x005102EA
        Push(c, c.ecx);  // 005102CB push ecx
        c.eax = c.esp;  // 005102CC mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 005102CE mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 005102D2 mov [eax], esi
        CallAt(c, 0x0012A620, 0x005102D9);  // 005102D4 call 0x0012A620
        c.edx = R32(0x921DBCu);  // 005102D9 mov edx, [0x00921DBC]
        c.ecx = R32(c.edx + 0x6ECu);  // 005102DF mov ecx, [edx+0x6EC]
        c.esp = c.esp + 0x4u;  // 005102E5 add esp, 0x04
        W32(c.eax, c.ecx);  // 005102E8 mov [eax], ecx
    }
    Push(c, 0x3E8u);  // 005102EA push 0x3E8
    CallAt(c, R32(0x92222Cu), 0x005102F5);  // 005102EF call [0x0092222C]
    c.eax = c.eax + 0x1F4u;  // 005102F5 add eax, 0x1F4
    Push(c, c.eax);  // 005102FA push eax
    Push(c, c.esi);  // 005102FB push esi
    CallAt(c, R32(0x922B94u), 0x00510302);  // 005102FC call [0x00922B94]
    Push(c, 0xCu);  // 00510302 push 0x0C
    CallAt(c, R32(0x922928u), 0x0051030A);  // 00510304 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0051030A add esp, 0x10
    if (c.eax != 0) {  // 0051030F jz 0x00510323
        W32(c.eax, 0x7F5BA0u);  // 00510311 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x14D0A0u);  // 00510317 mov dword ptr [eax+0x04], 0x14D0A0
        W32(c.eax + 0x8u, c.esi);  // 0051031E mov [eax+0x08], esi
        goto loc_00510325;  // 00510321 jmp 0x00510325
    }
    c.eax = 0u;  // 00510323 xor eax, eax
loc_00510325:
    Push(c, 0x0u);  // 00510325 push 0x00
    Push(c, c.eax);  // 00510327 push eax
    Push(c, c.esi);  // 00510328 push esi
    Push(c, 0x0u);  // 00510329 push 0x00
    Push(c, 0x0u);  // 0051032B push 0x00
    Push(c, 0x0u);  // 0051032D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00510335);  // 0051032F call [0x0092216C]
    Push(c, 0xCu);  // 00510335 push 0x0C
    CallAt(c, R32(0x922928u), 0x0051033D);  // 00510337 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0051033D add esp, 0x1C
    if (c.eax != 0) {  // 00510342 jz 0x00510356
        W32(c.eax, 0x7F5BA0u);  // 00510344 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4FB0E0u);  // 0051034A mov dword ptr [eax+0x04], 0x4FB0E0
        W32(c.eax + 0x8u, c.esi);  // 00510351 mov [eax+0x08], esi
        goto loc_00510358;  // 00510354 jmp 0x00510358
    }
    c.eax = 0u;  // 00510356 xor eax, eax
loc_00510358:
    Push(c, 0x0u);  // 00510358 push 0x00
    Push(c, c.eax);  // 0051035A push eax
    Push(c, c.esi);  // 0051035B push esi
    Push(c, 0x0u);  // 0051035C push 0x00
    Push(c, 0x0u);  // 0051035E push 0x00
    Push(c, 0x0u);  // 00510360 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00510368);  // 00510362 call [0x0092216C]
    Push(c, 0xCu);  // 00510368 push 0x0C
    CallAt(c, R32(0x922928u), 0x00510370);  // 0051036A call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00510370 add esp, 0x1C
    if (c.eax != 0) {  // 00510375 jz 0x00510389
        W32(c.eax, 0x7F5BA0u);  // 00510377 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F3E50u);  // 0051037D mov dword ptr [eax+0x04], 0x4F3E50
        W32(c.eax + 0x8u, c.esi);  // 00510384 mov [eax+0x08], esi
        goto loc_0051038B;  // 00510387 jmp 0x0051038B
    }
    c.eax = 0u;  // 00510389 xor eax, eax
loc_0051038B:
    Push(c, 0x0u);  // 0051038B push 0x00
    Push(c, c.eax);  // 0051038D push eax
    Push(c, c.esi);  // 0051038E push esi
    Push(c, 0x0u);  // 0051038F push 0x00
    Push(c, 0x0u);  // 00510391 push 0x00
    Push(c, 0x0u);  // 00510393 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0051039B);  // 00510395 call [0x0092216C]
    Push(c, 0x10u);  // 0051039B push 0x10
    CallAt(c, R32(0x922928u), 0x005103A3);  // 0051039D call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005103A3 add esp, 0x1C
    if (c.eax != 0) {  // 005103A8 jz 0x005103C3
        W32(c.eax, 0x7F4A1Cu);  // 005103AA mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x134A90u);  // 005103B0 mov dword ptr [eax+0x04], 0x134A90
        W32(c.eax + 0x8u, c.esi);  // 005103B7 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 005103BA mov dword ptr [eax+0x0C], 0x01
        goto loc_005103C5;  // 005103C1 jmp 0x005103C5
    }
    c.eax = 0u;  // 005103C3 xor eax, eax
loc_005103C5:
    Push(c, 0x0u);  // 005103C5 push 0x00
    Push(c, c.eax);  // 005103C7 push eax
    Push(c, c.esi);  // 005103C8 push esi
    Push(c, 0x0u);  // 005103C9 push 0x00
    Push(c, 0x0u);  // 005103CB push 0x00
    Push(c, 0x0u);  // 005103CD push 0x00
    CallAt(c, R32(0x92216Cu), 0x005103D5);  // 005103CF call [0x0092216C]
    c.eax = R32(c.esp + 0x34u);  // 005103D5 mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005103D9 add esp, 0x18
    if (c.eax != 0) {  // 005103DE jz 0x00510405
        c.edx = c.esp + 0x1Cu;  // 005103E0 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 005103E4 push edx
        Push(c, c.ecx);  // 005103E5 push ecx
        c.eax = c.esp;  // 005103E6 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 005103E8 mov [esp+0x20], esp
        Push(c, 0x157AE0u);  // 005103EC push 0x157AE0
        Push(c, 0x0u);  // 005103F1 push 0x00
        Push(c, 0x0u);  // 005103F3 push 0x00
        Push(c, 0x0u);  // 005103F5 push 0x00
        Push(c, 0x0u);  // 005103F7 push 0x00
        W32(c.eax, c.esi);  // 005103F9 mov [eax], esi
        CallAt(c, 0x0045A7C0, 0x00510400);  // 005103FB call 0x0045A7C0
        c.esp = c.esp + 0x1Cu;  // 00510400 add esp, 0x1C
        goto loc_00510445;  // 00510403 jmp 0x00510445
    }
    Push(c, 0x801670u);  // 00510405 push 0x801670
    c.ecx = c.esp + 0x1Cu;  // 0051040A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00510413);  // 0051040E call 0x0011EB50
    Push(c, c.eax);  // 00510413 push eax
    Push(c, c.ecx);  // 00510414 push ecx
    c.eax = c.esp;  // 00510415 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00510417 mov [esp+0x0C], esp
    Push(c, 0x157AE0u);  // 0051041B push 0x157AE0
    Push(c, 0x0u);  // 00510420 push 0x00
    Push(c, 0x0u);  // 00510422 push 0x00
    Push(c, 0x0u);  // 00510424 push 0x00
    Push(c, 0x0u);  // 00510426 push 0x00
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00510428 mov byte ptr [esp+0x2C], 0x01
    W32(c.eax, c.esi);  // 0051042D mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x00510434);  // 0051042F call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00510434 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 00510437 lea ecx, [esp+0x18]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0051043B mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x00510445);  // 00510440 call 0x0011D640
loc_00510445:
    Push(c, c.ecx);  // 00510445 push ecx
    c.eax = c.esp;  // 00510446 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00510448 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0051044C mov [eax], esi
    CallAt(c, 0x0012B830, 0x00510453);  // 0051044E call 0x0012B830
    W32(c.eax, 0x10u);  // 00510453 mov dword ptr [eax], 0x10
    c.ecx = R32(0x921DBCu);  // 00510459 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 0051045F add esp, 0x04
    c.eax = c.esp + 0x18u;  // 00510462 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00510466 push eax
    c.ecx = c.ecx + 0x57Cu;  // 00510467 add ecx, 0x57C
    W32(c.esp + 0x1Cu, 0x438C482Fu);  // 0051046D mov dword ptr [esp+0x1C], 0x438C482F
    CallAt(c, 0x00461120, 0x0051047A);  // 00510475 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 0051047D jnz 0x005104A1
        Push(c, c.ecx);  // 0051047F push ecx
        c.ecx = c.esp;  // 00510480 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00510482 mov [esp+0x1C], esp
        Push(c, 0x7FF364u);  // 00510486 push 0x7FF364
        CallAt(c, 0x0011EB50, 0x00510490);  // 0051048B call 0x0011EB50
        Push(c, c.ecx);  // 00510490 push ecx
        c.eax = c.esp;  // 00510491 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00510493 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 00510497 mov [eax], esi
        CallAt(c, 0x0015D170, 0x0051049E);  // 00510499 call 0x0015D170
        c.esp = c.esp + 0x8u;  // 0051049E add esp, 0x08
    }
    Push(c, 0xCu);  // 005104A1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005104A9);  // 005104A3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005104A9 add esp, 0x04
    if (c.eax != 0) {  // 005104AE jz 0x005104C2
        W32(c.eax, 0x7F5BA0u);  // 005104B0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1655F0u);  // 005104B6 mov dword ptr [eax+0x04], 0x1655F0
        W32(c.eax + 0x8u, c.esi);  // 005104BD mov [eax+0x08], esi
        goto loc_005104C4;  // 005104C0 jmp 0x005104C4
    }
    c.eax = 0u;  // 005104C2 xor eax, eax
loc_005104C4:
    Push(c, 0x0u);  // 005104C4 push 0x00
    Push(c, c.eax);  // 005104C6 push eax
    Push(c, c.esi);  // 005104C7 push esi
    Push(c, 0x0u);  // 005104C8 push 0x00
    Push(c, 0x0u);  // 005104CA push 0x00
    Push(c, 0x0u);  // 005104CC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005104D4);  // 005104CE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005104D4 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 005104D7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005104DB mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005104E8);  // 005104E3 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005104E8 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005104EC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005104F3 pop esi
    c.esp = c.esp + 0x10u;  // 005104F4 add esp, 0x10
    return Ret(c);  // 005104F7 ret
}

// BroLvl_kasserine_pass_GetToFoxholesObjective (005107F0): the texts targetname, event2_foxhole_1_0, event3_co_spot, activate get to foxholes objective; calls ScriptString_FromText, ScriptString_Release, Scr_HashName; the script interface's 0x9221CC, 0x922688, 0x922DF4, 0x9221A4, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasserine_pass_GetToFoxholesObjective(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005107F0 push 0xFFFFFFFF
    Push(c, 0x347F60u);  // 005107F2 push 0x347F60
    c.eax = R32(c.fs_base);  // 005107F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005107FD push eax
    W32(c.fs_base, c.esp);  // 005107FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00510805 sub esp, 0x10
    Push(c, c.esi);  // 00510808 push esi
    Push(c, 0x82DDA8u);  // 00510809 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0051080E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00510817);  // 00510812 call 0x0011EB50
    Push(c, 0x80075Cu);  // 00510817 push 0x80075C
    c.ecx = c.esp + 0x8u;  // 0051081C lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0x0u);  // 00510820 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x0051082D);  // 00510828 call 0x0011EB50
    Push(c, 0x0u);  // 0051082D push 0x00
    Push(c, 0x0u);  // 0051082F push 0x00
    c.eax = c.esp + 0x10u;  // 00510831 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00510835 push eax
    c.ecx = c.esp + 0x10u;  // 00510836 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051083A push ecx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0051083B mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221CCu), 0x00510846);  // 00510840 call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00510846 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00510849 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.eax);  // 0051084E mov [esp+0x0C], eax
    if (ua == ub) {  // 00510852 jnz 0x0051085C
        W32(c.esp + 0xCu, 0x0u);  // 00510854 mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0x4u;  // 0051085C lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00510860 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0051086A);  // 00510865 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0051086A lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 0051086E mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00510877);  // 00510872 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 00510877 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x974u);  // 0051087D mov eax, [edx+0x974]
    c.ecx = c.esp + 0xCu;  // 00510883 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00510887 push ecx
    Push(c, c.eax);  // 00510888 push eax
    CallAt(c, R32(0x922688u), 0x0051088F);  // 00510889 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0051088F add esp, 0x08
    Push(c, 0x82DDA8u);  // 00510892 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 00510897 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005108A0);  // 0051089B call 0x0011EB50
    Push(c, 0x8017C0u);  // 005108A0 push 0x8017C0
    c.ecx = c.esp + 0xCu;  // 005108A5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0x2u);  // 005108A9 mov dword ptr [esp+0x20], 0x02
    CallAt(c, 0x0011EB50, 0x005108B6);  // 005108B1 call 0x0011EB50
    Push(c, 0x0u);  // 005108B6 push 0x00
    Push(c, 0x0u);  // 005108B8 push 0x00
    c.edx = c.esp + 0xCu;  // 005108BA lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005108BE push edx
    c.eax = c.esp + 0x14u;  // 005108BF lea eax, [esp+0x14]
    Push(c, c.eax);  // 005108C3 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 005108C4 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221CCu), 0x005108CF);  // 005108C9 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005108CF add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 005108D4 mov [esp+0x10], eax
    if (ua == ub) {  // 005108D8 jnz 0x005108E2
        W32(c.esp + 0x10u, 0x0u);  // 005108DA mov dword ptr [esp+0x10], 0x00
    }
    c.ecx = c.esp + 0x8u;  // 005108E2 lea ecx, [esp+0x08]
    W8(c.esp + 0x1Cu, uint8_t(0x2u));  // 005108E6 mov byte ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011D640, 0x005108F0);  // 005108EB call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 005108F0 lea ecx, [esp+0x04]
    W32(c.esp + 0x1Cu, c.esi);  // 005108F4 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005108FD);  // 005108F8 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 005108FD mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 00510903 mov eax, [edx+0x880]
    c.ecx = c.esp + 0x10u;  // 00510909 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051090D push ecx
    Push(c, c.eax);  // 0051090E push eax
    CallAt(c, R32(0x922688u), 0x00510915);  // 0051090F call [0x00922688]
    c.ecx = R32(0x921DBCu);  // 00510915 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 0051091B mov edx, [ecx+0x974]
    Push(c, 0x41200000u);  // 00510921 push 0x41200000
    Push(c, c.edx);  // 00510926 push edx
    CallAt(c, R32(0x922DF4u), 0x0051092D);  // 00510927 call [0x00922DF4]
    c.eax = R32(0x921DBCu);  // 0051092D mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x880u);  // 00510932 mov ecx, [eax+0x880]
    Push(c, 0x41200000u);  // 00510938 push 0x41200000
    Push(c, c.ecx);  // 0051093D push ecx
    CallAt(c, R32(0x922DF4u), 0x00510944);  // 0051093E call [0x00922DF4]
    c.eax = R32(0x921DBCu);  // 00510944 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00510949 add esp, 0x18
    if (c.eax != 0) {  // 0051094E jz 0x00510955
        c.esi = c.eax + 0x4u;  // 00510950 lea esi, [eax+0x04]
        goto loc_00510957;  // 00510953 jmp 0x00510957
    }
    c.esi = 0u;  // 00510955 xor esi, esi
loc_00510957:
    c.edx = c.esp + 0x8u;  // 00510957 lea edx, [esp+0x08]
    Push(c, 0x7FF878u);  // 0051095B push 0x7FF878
    Push(c, c.edx);  // 00510960 push edx
    CallAt(c, 0x0011D890, 0x00510966);  // 00510961 call 0x0011D890
    c.eax = R32(c.eax);  // 00510966 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00510968 mov ecx, [esi]
    Push(c, c.eax);  // 0051096A push eax
    Push(c, c.ecx);  // 0051096B push ecx
    CallAt(c, R32(0x9221A4u), 0x00510972);  // 0051096C call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 00510972 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 00510977 add esp, 0x10
    if (c.eax != 0) {  // 0051097C jz 0x00510983
        c.eax = c.eax + 0x4u;  // 0051097E add eax, 0x04
        goto loc_00510985;  // 00510981 jmp 0x00510985
    }
    c.eax = 0u;  // 00510983 xor eax, eax
loc_00510985:
    c.esi = R32(c.eax);  // 00510985 mov esi, [eax]
    Push(c, 0xCu);  // 00510987 push 0x0C
    CallAt(c, R32(0x922928u), 0x0051098F);  // 00510989 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051098F add esp, 0x04
    if (c.eax != 0) {  // 00510994 jz 0x005109A8
        W32(c.eax, 0x7F5BA0u);  // 00510996 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5105E0u);  // 0051099C mov dword ptr [eax+0x04], 0x5105E0
        W32(c.eax + 0x8u, c.esi);  // 005109A3 mov [eax+0x08], esi
        goto loc_005109AA;  // 005109A6 jmp 0x005109AA
    }
    c.eax = 0u;  // 005109A8 xor eax, eax
loc_005109AA:
    Push(c, 0x0u);  // 005109AA push 0x00
    Push(c, c.eax);  // 005109AC push eax
    Push(c, c.esi);  // 005109AD push esi
    Push(c, 0x0u);  // 005109AE push 0x00
    Push(c, 0x0u);  // 005109B0 push 0x00
    Push(c, 0x0u);  // 005109B2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005109BA);  // 005109B4 call [0x0092216C]
    Push(c, 0xCu);  // 005109BA push 0x0C
    CallAt(c, R32(0x922928u), 0x005109C2);  // 005109BC call [0x00922928]
    c.esi = R32(c.esp + 0x40u);  // 005109C2 mov esi, [esp+0x40]
    c.esp = c.esp + 0x1Cu;  // 005109C6 add esp, 0x1C
    if (c.eax != 0) {  // 005109CB jz 0x005109DF
        W32(c.eax, 0x7F5BA0u);  // 005109CD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F5970u);  // 005109D3 mov dword ptr [eax+0x04], 0x4F5970
        W32(c.eax + 0x8u, c.esi);  // 005109DA mov [eax+0x08], esi
        goto loc_005109E1;  // 005109DD jmp 0x005109E1
    }
    c.eax = 0u;  // 005109DF xor eax, eax
loc_005109E1:
    Push(c, 0x0u);  // 005109E1 push 0x00
    Push(c, c.eax);  // 005109E3 push eax
    Push(c, c.esi);  // 005109E4 push esi
    Push(c, 0x0u);  // 005109E5 push 0x00
    Push(c, 0x0u);  // 005109E7 push 0x00
    Push(c, 0x0u);  // 005109E9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005109F1);  // 005109EB call [0x0092216C]
    Push(c, 0xCu);  // 005109F1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005109F9);  // 005109F3 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005109F9 add esp, 0x1C
    if (c.eax != 0) {  // 005109FE jz 0x00510A12
        W32(c.eax, 0x7F5BA0u);  // 00510A00 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4FF800u);  // 00510A06 mov dword ptr [eax+0x04], 0x4FF800
        W32(c.eax + 0x8u, c.esi);  // 00510A0D mov [eax+0x08], esi
        goto loc_00510A14;  // 00510A10 jmp 0x00510A14
    }
    c.eax = 0u;  // 00510A12 xor eax, eax
loc_00510A14:
    Push(c, 0x0u);  // 00510A14 push 0x00
    Push(c, c.eax);  // 00510A16 push eax
    Push(c, c.esi);  // 00510A17 push esi
    Push(c, 0x0u);  // 00510A18 push 0x00
    Push(c, 0x0u);  // 00510A1A push 0x00
    Push(c, 0x0u);  // 00510A1C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00510A24);  // 00510A1E call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00510A24 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00510A29 add esp, 0x18
    if (c.eax != 0) {  // 00510A2E jz 0x00510A35
        c.eax = c.eax + 0x4u;  // 00510A30 add eax, 0x04
        goto loc_00510A37;  // 00510A33 jmp 0x00510A37
    }
    c.eax = 0u;  // 00510A35 xor eax, eax
loc_00510A37:
    c.esi = R32(c.eax);  // 00510A37 mov esi, [eax]
    Push(c, 0xCu);  // 00510A39 push 0x0C
    CallAt(c, R32(0x922928u), 0x00510A41);  // 00510A3B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00510A41 add esp, 0x04
    if (c.eax != 0) {  // 00510A46 jz 0x00510A5A
        W32(c.eax, 0x7F5BA0u);  // 00510A48 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F5460u);  // 00510A4E mov dword ptr [eax+0x04], 0x4F5460
        W32(c.eax + 0x8u, c.esi);  // 00510A55 mov [eax+0x08], esi
        goto loc_00510A5C;  // 00510A58 jmp 0x00510A5C
    }
    c.eax = 0u;  // 00510A5A xor eax, eax
loc_00510A5C:
    Push(c, 0x0u);  // 00510A5C push 0x00
    Push(c, c.eax);  // 00510A5E push eax
    Push(c, c.esi);  // 00510A5F push esi
    Push(c, 0x0u);  // 00510A60 push 0x00
    Push(c, 0x0u);  // 00510A62 push 0x00
    Push(c, 0x0u);  // 00510A64 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00510A6C);  // 00510A66 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00510A6C mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00510A71 add esp, 0x18
    if (c.eax != 0) {  // 00510A76 jz 0x00510A7D
        c.eax = c.eax + 0x4u;  // 00510A78 add eax, 0x04
        goto loc_00510A7F;  // 00510A7B jmp 0x00510A7F
    }
    c.eax = 0u;  // 00510A7D xor eax, eax
loc_00510A7F:
    c.esi = R32(c.eax);  // 00510A7F mov esi, [eax]
    Push(c, 0xCu);  // 00510A81 push 0x0C
    CallAt(c, R32(0x922928u), 0x00510A89);  // 00510A83 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00510A89 add esp, 0x04
    if (c.eax != 0) {  // 00510A8E jz 0x00510AA2
        W32(c.eax, 0x7F5BA0u);  // 00510A90 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x508F80u);  // 00510A96 mov dword ptr [eax+0x04], 0x508F80
        W32(c.eax + 0x8u, c.esi);  // 00510A9D mov [eax+0x08], esi
        goto loc_00510AA4;  // 00510AA0 jmp 0x00510AA4
    }
    c.eax = 0u;  // 00510AA2 xor eax, eax
loc_00510AA4:
    Push(c, 0x0u);  // 00510AA4 push 0x00
    Push(c, c.eax);  // 00510AA6 push eax
    Push(c, c.esi);  // 00510AA7 push esi
    Push(c, 0x0u);  // 00510AA8 push 0x00
    Push(c, 0x0u);  // 00510AAA push 0x00
    Push(c, 0x0u);  // 00510AAC push 0x00
    CallAt(c, R32(0x92216Cu), 0x00510AB4);  // 00510AAE call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00510AB4 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 00510AB8 add esp, 0x18
    c.esi = Pop(c);  // 00510ABB pop esi
    W32(c.fs_base, c.ecx);  // 00510ABC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00510AC3 add esp, 0x1C
    return Ret(c);  // 00510AC6 ret
}

// BroLvl_kasspass_Event7Convoy_Arrays (00510F68): a piece of BroLvl_kasserine_pass_Event7Convoy (+0x2B8); the array copies of BroLvl_kasserine_pass_Event7Convoy; calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, PtrVector_Assign_KASSPASS_52D850, Scr_Free; the script interface's 0x922214, 0x922540, 0x922928, 0x92216C; a loop
void BroLvl_kasspass_Event7Convoy_Arrays(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00510F68 lea esp, [esp]
loc_00510F70:
    c.ecx = R32(c.eax + 0x868u);  // 00510F70 mov ecx, [eax+0x868]
    c.edi = c.eax + 0x860u;  // 00510F76 lea edi, [eax+0x860]
    c.eax = c.esi - 0x1u;  // 00510F7C lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00510F81 jb 0x00510F8F
        c.edx = c.esi + 0x3u;  // 00510F83 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00510F86 push edx
        Push(c, c.esi);  // 00510F87 push esi
        c.ecx = c.edi;  // 00510F88 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00510F8F);  // 00510F8A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00510F8F mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 00510F91 add eax, ebp
    c.eax = R32(c.eax);  // 00510F93 mov eax, [eax]
    Push(c, c.eax);  // 00510F95 push eax
    CallAt(c, R32(0x922214u), 0x00510F9C);  // 00510F96 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00510F9C add esp, 0x04
    if (c.eax != 0) {  // 00510FA1 jz 0x00510FD8
        c.edi = R32(0x921DBCu);  // 00510FA3 mov edi, [0x00921DBC]
        c.ecx = R32(c.edi + 0x868u);  // 00510FA9 mov ecx, [edi+0x868]
        c.edi = c.edi + 0x860u;  // 00510FAF add edi, 0x860
        c.eax = c.esi - 0x1u;  // 00510FB5 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 00510FBA jb 0x00510FC8
            c.ecx = c.esi + 0x3u;  // 00510FBC lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 00510FBF push ecx
            Push(c, c.esi);  // 00510FC0 push esi
            c.ecx = c.edi;  // 00510FC1 mov ecx, edi
            CallAt(c, 0x00015A90, 0x00510FC8);  // 00510FC3 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 00510FC8 mov eax, [edi]
        c.eax = c.eax + c.ebp;  // 00510FCA add eax, ebp
        c.eax = R32(c.eax);  // 00510FCC mov eax, [eax]
        Push(c, c.eax);  // 00510FCE push eax
        CallAt(c, R32(0x922540u), 0x00510FD5);  // 00510FCF call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00510FD5 add esp, 0x04
    }
    c.eax = R32(0x921DBCu);  // 00510FD8 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x868u);  // 00510FDD mov ecx, [eax+0x868]
    c.esi = c.esi + 1u;  // 00510FE3 inc esi
    W32(c.esp + 0x40u, c.eax);  // 00510FE4 mov [esp+0x40], eax
    c.eax = 0u;  // 00510FE8 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 00510FEA add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 00510FED lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00510FF2 setl al
    c.ecx = c.eax;  // 00510FF5 mov ecx, eax
    ua = c.ecx; ub = c.ebx;
    c.eax = R32(c.esp + 0x40u);  // 00510FF9 mov eax, [esp+0x40]
    if (ua != ub) goto loc_00510F70;  // 00510FFD jnz 0x00510F70
    c.eax = R32(c.eax + 0x880u);  // 00511003 mov eax, [eax+0x880]
    Push(c, c.eax);  // 00511009 push eax
    CallAt(c, R32(0x922540u), 0x00511010);  // 0051100A call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00511010 add esp, 0x04
    W32(c.esp + 0x24u, c.ebx);  // 00511013 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00511017 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0051101B mov [esp+0x2C], ebx
    c.ecx = R32(0x921DBCu);  // 0051101F mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x24u;  // 00511025 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00511029 push eax
    c.ecx = c.ecx + 0x860u;  // 0051102A add ecx, 0x860
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 00511030 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0045C270, 0x0051103A);  // 00511035 call 0x0045C270
    W32(c.esp + 0x24u, c.ebx);  // 0051103A mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0051103E mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00511042 mov [esp+0x2C], ebx
    c.ecx = c.esp + 0x24u;  // 00511046 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0051104A push ecx
    c.ecx = R32(0x921DBCu);  // 0051104B mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x960u;  // 00511051 add ecx, 0x960
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 00511057 mov byte ptr [esp+0x3C], 0x05
    CallAt(c, 0x0045C270, 0x00511061);  // 0051105C call 0x0045C270
    W32(c.esp + 0x24u, c.ebx);  // 00511061 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00511065 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00511069 mov [esp+0x2C], ebx
    c.ecx = R32(0x921DBCu);  // 0051106D mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x24u;  // 00511073 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00511077 push edx
    c.ecx = c.ecx + 0x978u;  // 00511078 add ecx, 0x978
    W8(c.esp + 0x3Cu, uint8_t(0x6u));  // 0051107E mov byte ptr [esp+0x3C], 0x06
    CallAt(c, 0x0045C270, 0x00511088);  // 00511083 call 0x0045C270
    W32(c.esp + 0x24u, c.ebx);  // 00511088 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0051108C mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00511090 mov [esp+0x2C], ebx
    c.ecx = R32(0x921DBCu);  // 00511094 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x24u;  // 0051109A lea eax, [esp+0x24]
    Push(c, c.eax);  // 0051109E push eax
    c.ecx = c.ecx + 0x988u;  // 0051109F add ecx, 0x988
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 005110A5 mov byte ptr [esp+0x3C], 0x07
    CallAt(c, 0x0052D850, 0x005110AF);  // 005110AA call 0x0052D850
    c.ecx = R32(0x921DBCu);  // 005110AF mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x884u);  // 005110B5 mov edx, [ecx+0x884]
    Push(c, c.edx);  // 005110BB push edx
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005110BC mov byte ptr [esp+0x3C], bl
    CallAt(c, R32(0x922214u), 0x005110C6);  // 005110C0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005110C6 add esp, 0x04
    if (c.eax != 0) {  // 005110CB jz 0x005110E2
        c.eax = R32(0x921DBCu);  // 005110CD mov eax, [0x00921DBC]
        c.eax = R32(c.eax + 0x884u);  // 005110D2 mov eax, [eax+0x884]
        Push(c, c.eax);  // 005110D8 push eax
        CallAt(c, R32(0x922540u), 0x005110DF);  // 005110D9 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 005110DF add esp, 0x04
    }
    c.eax = R32(0x921DBCu);  // 005110E2 mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 005110E9 jz 0x005110F0
        c.eax = c.eax + 0x4u;  // 005110EB add eax, 0x04
        goto loc_005110F2;  // 005110EE jmp 0x005110F2
    }
    c.eax = 0u;  // 005110F0 xor eax, eax
loc_005110F2:
    c.esi = R32(c.eax);  // 005110F2 mov esi, [eax]
    Push(c, 0xCu);  // 005110F4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005110FC);  // 005110F6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005110FC add esp, 0x04
    if (c.eax != c.ebx) {  // 00511101 jz 0x00511115
        W32(c.eax, 0x7F5BA0u);  // 00511103 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDC40u);  // 00511109 mov dword ptr [eax+0x04], 0x4EDC40
        W32(c.eax + 0x8u, c.esi);  // 00511110 mov [eax+0x08], esi
        goto loc_00511117;  // 00511113 jmp 0x00511117
    }
    c.eax = 0u;  // 00511115 xor eax, eax
loc_00511117:
    Push(c, c.ebx);  // 00511117 push ebx
    Push(c, c.eax);  // 00511118 push eax
    Push(c, c.esi);  // 00511119 push esi
    Push(c, c.ebx);  // 0051111A push ebx
    Push(c, c.ebx);  // 0051111B push ebx
    Push(c, c.ebx);  // 0051111C push ebx
    CallAt(c, R32(0x92216Cu), 0x00511123);  // 0051111D call [0x0092216C]
    c.ecx = R32(0x921DBCu);  // 00511123 mov ecx, [0x00921DBC]
    W8(c.ecx + 0x994u, uint8_t(0x1u));  // 00511129 mov byte ptr [ecx+0x994], 0x01
    c.eax = R32(c.esp + 0x30u);  // 00511130 mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00511134 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00511139 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 00511141 jz 0x0051114C
        Push(c, c.eax);  // 00511143 push eax
        CallAt(c, 0x002F5E10, 0x00511149);  // 00511144 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00511149 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 0051114C mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00511150 pop edi
    c.esi = Pop(c);  // 00511151 pop esi
    c.ebp = Pop(c);  // 00511152 pop ebp
    W32(c.fs_base, c.ecx);  // 00511153 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0051115A pop ebx
    c.esp = c.esp + 0x2Cu;  // 0051115B add esp, 0x2C
    return Ret(c);  // 0051115E ret
}

// BroLvl_kasserine_pass_Event1StuartConvoy (00516400): the texts null, stuart_lean, stuart4, jeep, stuart1, stuart2, stuart3, e1_convoy_start; calls DynArray_ReserveString_PROLOGUE, ScriptString_SetText, ScriptString_FromText, Scr_StartThread_vt0080174c_KASSPASS, ScriptString_Release, Scr_Free; a loop; an SEH frame
void BroLvl_kasserine_pass_Event1StuartConvoy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00516400 push 0xFFFFFFFF
    Push(c, 0x3483DCu);  // 00516402 push 0x3483DC
    c.eax = R32(c.fs_base);  // 00516407 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051640D push eax
    W32(c.fs_base, c.esp);  // 0051640E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00516415 sub esp, 0x14
    Push(c, c.ebx);  // 00516418 push ebx
    c.ebx = 0u;  // 00516419 xor ebx, ebx
    Push(c, c.esi);  // 0051641B push esi
    Push(c, c.edi);  // 0051641C push edi
    W32(c.esp + 0x14u, c.ebx);  // 0051641D mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00516421 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00516425 mov [esp+0x1C], ebx
    Push(c, 0x4u);  // 00516429 push 0x04
    Push(c, 0x1u);  // 0051642B push 0x01
    c.ecx = c.esp + 0x1Cu;  // 0051642D lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 00516431 mov [esp+0x30], ebx
    CallAt(c, 0x0045C2E0, 0x0051643A);  // 00516435 call 0x0045C2E0
    c.esi = R32(c.esp + 0x14u);  // 0051643A mov esi, [esp+0x14]
    Push(c, 0x801940u);  // 0051643E push 0x801940
    c.ecx = c.esi;  // 00516443 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0051644A);  // 00516445 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x1u) {  // 0051644F jnbe 0x00516462
        Push(c, 0x5u);  // 00516451 push 0x05
        Push(c, 0x2u);  // 00516453 push 0x02
        c.ecx = c.esp + 0x1Cu;  // 00516455 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0051645E);  // 00516459 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0051645E mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x4u;  // 00516462 lea ecx, [esi+0x04]
    Push(c, 0x801A48u);  // 00516465 push 0x801A48
    CallAt(c, 0x0011DD20, 0x0051646F);  // 0051646A call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x2u) {  // 00516474 jnbe 0x00516487
        Push(c, 0x6u);  // 00516476 push 0x06
        Push(c, 0x3u);  // 00516478 push 0x03
        c.ecx = c.esp + 0x1Cu;  // 0051647A lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00516483);  // 0051647E call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00516483 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x8u;  // 00516487 lea ecx, [esi+0x08]
    Push(c, 0x801A48u);  // 0051648A push 0x801A48
    CallAt(c, 0x0011DD20, 0x00516494);  // 0051648F call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x3u) {  // 00516499 jnbe 0x005164AC
        Push(c, 0x7u);  // 0051649B push 0x07
        Push(c, 0x4u);  // 0051649D push 0x04
        c.ecx = c.esp + 0x1Cu;  // 0051649F lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005164A8);  // 005164A3 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 005164A8 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0xCu;  // 005164AC lea ecx, [esi+0x0C]
    Push(c, 0x801A48u);  // 005164AF push 0x801A48
    CallAt(c, 0x0011DD20, 0x005164B9);  // 005164B4 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x4u) {  // 005164BE jnbe 0x005164D1
        Push(c, 0x8u);  // 005164C0 push 0x08
        Push(c, 0x5u);  // 005164C2 push 0x05
        c.ecx = c.esp + 0x1Cu;  // 005164C4 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005164CD);  // 005164C8 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 005164CD mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x10u;  // 005164D1 lea ecx, [esi+0x10]
    Push(c, 0x801A48u);  // 005164D4 push 0x801A48
    CallAt(c, 0x0011DD20, 0x005164DE);  // 005164D9 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x5u) {  // 005164E3 jnbe 0x005164F6
        Push(c, 0x9u);  // 005164E5 push 0x09
        Push(c, 0x6u);  // 005164E7 push 0x06
        c.ecx = c.esp + 0x1Cu;  // 005164E9 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005164F2);  // 005164ED call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 005164F2 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x14u;  // 005164F6 lea ecx, [esi+0x14]
    Push(c, 0x801A48u);  // 005164F9 push 0x801A48
    CallAt(c, 0x0011DD20, 0x00516503);  // 005164FE call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x6u) {  // 00516508 jnbe 0x0051651B
        Push(c, 0xAu);  // 0051650A push 0x0A
        Push(c, 0x7u);  // 0051650C push 0x07
        c.ecx = c.esp + 0x1Cu;  // 0051650E lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00516517);  // 00516512 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00516517 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x18u;  // 0051651B lea ecx, [esi+0x18]
    Push(c, 0x801A40u);  // 0051651E push 0x801A40
    CallAt(c, 0x0011DD20, 0x00516528);  // 00516523 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x7u) {  // 0051652D jnbe 0x00516540
        Push(c, 0xBu);  // 0051652F push 0x0B
        Push(c, 0x8u);  // 00516531 push 0x08
        c.ecx = c.esp + 0x1Cu;  // 00516533 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0051653C);  // 00516537 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0051653C mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x1Cu;  // 00516540 lea ecx, [esi+0x1C]
    Push(c, 0x7F82A4u);  // 00516543 push 0x7F82A4
    CallAt(c, 0x0011DD20, 0x0051654D);  // 00516548 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x8u) {  // 00516552 jnbe 0x00516565
        Push(c, 0xCu);  // 00516554 push 0x0C
        Push(c, 0x9u);  // 00516556 push 0x09
        c.ecx = c.esp + 0x1Cu;  // 00516558 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00516561);  // 0051655C call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00516561 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x20u;  // 00516565 lea ecx, [esi+0x20]
    Push(c, 0x801A38u);  // 00516568 push 0x801A38
    CallAt(c, 0x0011DD20, 0x00516572);  // 0051656D call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x9u) {  // 00516577 jnbe 0x0051658A
        Push(c, 0xDu);  // 00516579 push 0x0D
        Push(c, 0xAu);  // 0051657B push 0x0A
        c.ecx = c.esp + 0x1Cu;  // 0051657D lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00516586);  // 00516581 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00516586 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x24u;  // 0051658A lea ecx, [esi+0x24]
    Push(c, 0x801A30u);  // 0051658D push 0x801A30
    CallAt(c, 0x0011DD20, 0x00516597);  // 00516592 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0xAu) {  // 0051659C jnbe 0x005165AF
        Push(c, 0xEu);  // 0051659E push 0x0E
        Push(c, 0xBu);  // 005165A0 push 0x0B
        c.ecx = c.esp + 0x1Cu;  // 005165A2 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005165AB);  // 005165A6 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 005165AB mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x28u;  // 005165AF lea ecx, [esi+0x28]
    Push(c, 0x801A28u);  // 005165B2 push 0x801A28
    CallAt(c, 0x0011DD20, 0x005165BC);  // 005165B7 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0xBu) {  // 005165C1 jnbe 0x005165D4
        Push(c, 0xFu);  // 005165C3 push 0x0F
        Push(c, 0xCu);  // 005165C5 push 0x0C
        c.ecx = c.esp + 0x1Cu;  // 005165C7 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005165D0);  // 005165CB call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 005165D0 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x2Cu;  // 005165D4 lea ecx, [esi+0x2C]
    Push(c, 0x801A28u);  // 005165D7 push 0x801A28
    CallAt(c, 0x0011DD20, 0x005165E1);  // 005165DC call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0xCu) {  // 005165E6 jnbe 0x005165F9
        Push(c, 0x10u);  // 005165E8 push 0x10
        Push(c, 0xDu);  // 005165EA push 0x0D
        c.ecx = c.esp + 0x1Cu;  // 005165EC lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005165F5);  // 005165F0 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 005165F5 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x30u;  // 005165F9 lea ecx, [esi+0x30]
    Push(c, 0x7F82A4u);  // 005165FC push 0x7F82A4
    CallAt(c, 0x0011DD20, 0x00516606);  // 00516601 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0xDu) {  // 0051660B jnbe 0x0051661E
        Push(c, 0x11u);  // 0051660D push 0x11
        Push(c, 0xEu);  // 0051660F push 0x0E
        c.ecx = c.esp + 0x1Cu;  // 00516611 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0051661A);  // 00516615 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0051661A mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x34u;  // 0051661E lea ecx, [esi+0x34]
    Push(c, 0x801A40u);  // 00516621 push 0x801A40
    CallAt(c, 0x0011DD20, 0x0051662B);  // 00516626 call 0x0011DD20
    c.eax = R32(0x921DBCu);  // 0051662B mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 00516632 jz 0x00516639
        c.edi = c.eax + 0x4u;  // 00516634 lea edi, [eax+0x04]
        goto loc_0051663B;  // 00516637 jmp 0x0051663B
    }
    c.edi = 0u;  // 00516639 xor edi, edi
loc_0051663B:
    Push(c, 0x801A18u);  // 0051663B push 0x801A18
    c.ecx = c.esp + 0x10u;  // 00516640 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00516649);  // 00516644 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 00516649 mov ecx, [0x00921DBC]
    c.edx = c.ecx + 0x844u;  // 0051664F lea edx, [ecx+0x844]
    Push(c, c.edx);  // 00516655 push edx
    Push(c, c.eax);  // 00516656 push eax
    c.eax = c.esp + 0x1Cu;  // 00516657 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0051665B push eax
    c.ecx = c.ecx + 0x8C8u;  // 0051665C add ecx, 0x8C8
    Push(c, c.ecx);  // 00516662 push ecx
    Push(c, c.ecx);  // 00516663 push ecx
    c.ecx = R32(c.edi);  // 00516664 mov ecx, [edi]
    c.eax = c.esp;  // 00516666 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00516668 mov [esp+0x24], esp
    Push(c, 0x516300u);  // 0051666C push 0x516300
    Push(c, c.ebx);  // 00516671 push ebx
    Push(c, c.ebx);  // 00516672 push ebx
    Push(c, c.ebx);  // 00516673 push ebx
    Push(c, c.ebx);  // 00516674 push ebx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00516675 mov byte ptr [esp+0x50], 0x01
    W32(c.eax, c.ecx);  // 0051667A mov [eax], ecx
    CallAt(c, 0x0052FC80, 0x00516681);  // 0051667C call 0x0052FC80
    c.esp = c.esp + 0x28u;  // 00516681 add esp, 0x28
    c.ecx = c.esp + 0xCu;  // 00516684 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00516688 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00516691);  // 0051668C call 0x0011D640
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00516693 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua == ub) goto loc_005166C7;  // 0051669B jz 0x005166C7
    c.edx = R32(c.esp + 0x1Cu);  // 0051669D mov edx, [esp+0x1C]
    c.ebx = c.esi + c.edx * 4;  // 005166A1 lea ebx, [esi+edx*4]
    ua = c.esi; ub = c.ebx;
    c.edi = c.esi;  // 005166A6 mov edi, esi
    if (ua == ub) goto loc_005166BE;  // 005166A8 jz 0x005166BE
    c.ebx = c.ebx;  // 005166AA lea ebx, [ebx]
loc_005166B0:
    c.ecx = c.edi;  // 005166B0 mov ecx, edi
    CallAt(c, 0x0011D640, 0x005166B7);  // 005166B2 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 005166B7 add edi, 0x04
    if (c.edi != c.ebx) goto loc_005166B0;  // 005166BC jnz 0x005166B0
loc_005166BE:
    Push(c, c.esi);  // 005166BE push esi
    CallAt(c, 0x002F5E10, 0x005166C4);  // 005166BF call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005166C4 add esp, 0x04
loc_005166C7:
    c.ecx = R32(c.esp + 0x20u);  // 005166C7 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 005166CB pop edi
    c.esi = Pop(c);  // 005166CC pop esi
    W32(c.fs_base, c.ecx);  // 005166CD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005166D4 pop ebx
    c.esp = c.esp + 0x20u;  // 005166D5 add esp, 0x20
    return Ret(c);  // 005166D8 ret
}

// BroLvl_kasserine_pass_SetupConvoyJeepDrones (00518580): the texts convoy_jeep_drones, worldmodel_m1, G_TOMP_World; calls HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, ScriptString_Assign, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScrIface_Jump9E8, KeyTable_GetOrAdd4FCDC42E, ScriptString_Release; an SEH frame
void BroLvl_kasserine_pass_SetupConvoyJeepDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00518580 push 0xFFFFFFFF
    Push(c, 0x34858Au);  // 00518582 push 0x34858A
    c.eax = R32(c.fs_base);  // 00518587 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051858D push eax
    W32(c.fs_base, c.esp);  // 0051858E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00518595 sub esp, 0x08
    Push(c, c.ebx);  // 00518598 push ebx
    Push(c, c.esi);  // 00518599 push esi
    Push(c, c.edi);  // 0051859A push edi
    c.eax = c.esp + 0x24u;  // 0051859B lea eax, [esp+0x24]
    Push(c, c.eax);  // 0051859F push eax
    c.ecx = c.esp + 0x10u;  // 005185A0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005185A4 push ecx
    c.ecx = R32(0x921DBCu);  // 005185A5 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 005185AB lea edx, [esp+0x18]
    c.esi = 0u;  // 005185AF xor esi, esi
    c.edi = 0xCF1554D2u;  // 005185B1 mov edi, 0xCF1554D2
    Push(c, c.edx);  // 005185B6 push edx
    c.ecx = c.ecx + 0x814u;  // 005185B7 add ecx, 0x814
    W32(c.esp + 0x28u, c.esi);  // 005185BD mov [esp+0x28], esi
    W32(c.esp + 0x18u, c.esi);  // 005185C1 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.edi);  // 005185C5 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005185CE);  // 005185C9 call 0x004642B0
    c.ecx = c.eax;  // 005185CE mov ecx, eax
    CallAt(c, 0x00461230, 0x005185D5);  // 005185D0 call 0x00461230
    c.ecx = c.eax;  // 005185D5 mov ecx, eax
    CallAt(c, 0x0011D600, 0x005185DC);  // 005185D7 call 0x0011D600
    c.eax = c.esp + 0x24u;  // 005185DC lea eax, [esp+0x24]
    Push(c, c.eax);  // 005185E0 push eax
    c.ecx = c.esp + 0x14u;  // 005185E1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005185E5 push ecx
    c.ecx = R32(0x921DBCu);  // 005185E6 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x14u;  // 005185EC lea edx, [esp+0x14]
    c.ebx = 0x1u;  // 005185F0 mov ebx, 0x01
    Push(c, c.edx);  // 005185F5 push edx
    c.ecx = c.ecx + 0x814u;  // 005185F6 add ecx, 0x814
    W32(c.esp + 0x1Cu, c.ebx);  // 005185FC mov [esp+0x1C], ebx
    W32(c.esp + 0x18u, c.edi);  // 00518600 mov [esp+0x18], edi
    CallAt(c, 0x004642B0, 0x00518609);  // 00518604 call 0x004642B0
    c.ecx = c.eax;  // 00518609 mov ecx, eax
    CallAt(c, 0x00461230, 0x00518610);  // 0051860B call 0x00461230
    c.ecx = c.eax;  // 00518610 mov ecx, eax
    CallAt(c, 0x0011D600, 0x00518617);  // 00518612 call 0x0011D600
    c.ecx = R32(0x921DBCu);  // 00518617 mov ecx, [0x00921DBC]
    Push(c, 0x7FFAE4u);  // 0051861D push 0x7FFAE4
    c.eax = c.esp + 0x14u;  // 00518622 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00518626 push eax
    c.ecx = c.ecx + 0x238u;  // 00518627 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 0051862D mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x00518636);  // 00518631 call 0x00461120
    c.ecx = c.eax;  // 00518636 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051863D);  // 00518638 call 0x0011DD20
    Push(c, 0x7F8584u);  // 0051863D push 0x7F8584
    c.ecx = c.esp + 0x14u;  // 00518642 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00518646 push ecx
    c.ecx = R32(0x921DBCu);  // 00518647 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x14u;  // 0051864D lea edx, [esp+0x14]
    Push(c, c.edx);  // 00518651 push edx
    c.ecx = c.ecx + 0x274u;  // 00518652 add ecx, 0x274
    W32(c.esp + 0x1Cu, c.esi);  // 00518658 mov [esp+0x1C], esi
    W32(c.esp + 0x18u, c.edi);  // 0051865C mov [esp+0x18], edi
    CallAt(c, 0x004642B0, 0x00518665);  // 00518660 call 0x004642B0
    c.ecx = c.eax;  // 00518665 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051866C);  // 00518667 call 0x00461230
    c.ecx = c.eax;  // 0051866C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518673);  // 0051866E call 0x0011DD20
    Push(c, 0x801B9Cu);  // 00518673 push 0x801B9C
    c.eax = c.esp + 0x14u;  // 00518678 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051867C push eax
    c.ecx = c.esp + 0x14u;  // 0051867D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00518681 push ecx
    c.ecx = R32(0x921DBCu);  // 00518682 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x274u;  // 00518688 add ecx, 0x274
    W32(c.esp + 0x1Cu, c.ebx);  // 0051868E mov [esp+0x1C], ebx
    W32(c.esp + 0x18u, c.edi);  // 00518692 mov [esp+0x18], edi
    CallAt(c, 0x004642B0, 0x0051869B);  // 00518696 call 0x004642B0
    c.ecx = c.eax;  // 0051869B mov ecx, eax
    CallAt(c, 0x00461230, 0x005186A2);  // 0051869D call 0x00461230
    c.ecx = c.eax;  // 005186A2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005186A9);  // 005186A4 call 0x0011DD20
    c.edx = R32(0x921DBCu);  // 005186A9 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x4u);  // 005186AF mov eax, [edx+0x04]
    Push(c, c.eax);  // 005186B2 push eax
    CallAt(c, 0x0011DB20, 0x005186B8);  // 005186B3 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005186B8 add esp, 0x04
    if (c.eax == c.esi) {  // 005186BD jnz 0x005186C4
        c.eax = 0x922E94u;  // 005186BF mov eax, 0x922E94
    }
    Push(c, 0x671D0A9Bu);  // 005186C4 push 0x671D0A9B
    c.ecx = c.eax + 0x14u;  // 005186C9 lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x005186D1);  // 005186CC call 0x0011D0D0
    c.ecx = R32(0x8C872Cu);  // 005186D1 mov ecx, [0x008C872C]
    W32(c.eax, c.ecx);  // 005186D7 mov [eax], ecx
    c.edx = c.esp + 0x24u;  // 005186D9 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005186DD push edx
    c.eax = c.esp + 0x14u;  // 005186DE lea eax, [esp+0x14]
    Push(c, c.eax);  // 005186E2 push eax
    c.ecx = c.esp + 0x14u;  // 005186E3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005186E7 push ecx
    c.ecx = R32(0x921DBCu);  // 005186E8 mov ecx, [0x00921DBC]
    c.edi = 0x2066E3C6u;  // 005186EE mov edi, 0x2066E3C6
    c.ecx = c.ecx + 0x814u;  // 005186F3 add ecx, 0x814
    W32(c.esp + 0x1Cu, c.esi);  // 005186F9 mov [esp+0x1C], esi
    W32(c.esp + 0x18u, c.edi);  // 005186FD mov [esp+0x18], edi
    CallAt(c, 0x004642B0, 0x00518706);  // 00518701 call 0x004642B0
    c.ecx = c.eax;  // 00518706 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051870D);  // 00518708 call 0x00461230
    c.ecx = c.eax;  // 0051870D mov ecx, eax
    CallAt(c, 0x0011D600, 0x00518714);  // 0051870F call 0x0011D600
    c.ecx = R32(0x921DBCu);  // 00518714 mov ecx, [0x00921DBC]
    Push(c, 0x7FFAE4u);  // 0051871A push 0x7FFAE4
    c.edx = c.esp + 0x14u;  // 0051871F lea edx, [esp+0x14]
    Push(c, c.edx);  // 00518723 push edx
    c.ecx = c.ecx + 0x238u;  // 00518724 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 0051872A mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x00518733);  // 0051872E call 0x00461120
    c.ecx = c.eax;  // 00518733 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051873A);  // 00518735 call 0x0011DD20
    Push(c, 0x7F8584u);  // 0051873A push 0x7F8584
    c.eax = c.esp + 0x14u;  // 0051873F lea eax, [esp+0x14]
    Push(c, c.eax);  // 00518743 push eax
    c.ecx = c.esp + 0x14u;  // 00518744 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00518748 push ecx
    c.ecx = R32(0x921DBCu);  // 00518749 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x274u;  // 0051874F add ecx, 0x274
    W32(c.esp + 0x1Cu, c.esi);  // 00518755 mov [esp+0x1C], esi
    W32(c.esp + 0x18u, c.edi);  // 00518759 mov [esp+0x18], edi
    CallAt(c, 0x004642B0, 0x00518762);  // 0051875D call 0x004642B0
    c.ecx = c.eax;  // 00518762 mov ecx, eax
    CallAt(c, 0x00461230, 0x00518769);  // 00518764 call 0x00461230
    c.ecx = c.eax;  // 00518769 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518770);  // 0051876B call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 00518770 mov ecx, [0x00921DBC]
    Push(c, 0x801B9Cu);  // 00518776 push 0x801B9C
    c.edx = c.esp + 0x14u;  // 0051877B lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051877F push edx
    c.eax = c.esp + 0x14u;  // 00518780 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00518784 push eax
    c.ecx = c.ecx + 0x274u;  // 00518785 add ecx, 0x274
    W32(c.esp + 0x1Cu, c.ebx);  // 0051878B mov [esp+0x1C], ebx
    W32(c.esp + 0x18u, c.edi);  // 0051878F mov [esp+0x18], edi
    CallAt(c, 0x004642B0, 0x00518798);  // 00518793 call 0x004642B0
    c.ecx = c.eax;  // 00518798 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051879F);  // 0051879A call 0x00461230
    c.ecx = c.eax;  // 0051879F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005187A6);  // 005187A1 call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 005187A6 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x4u);  // 005187AC mov edx, [ecx+0x04]
    Push(c, c.edx);  // 005187AF push edx
    CallAt(c, 0x0011DB20, 0x005187B5);  // 005187B0 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005187B5 add esp, 0x04
    if (c.eax == c.esi) {  // 005187BA jnz 0x005187C1
        c.eax = 0x922E94u;  // 005187BC mov eax, 0x922E94
    }
    Push(c, 0x94CFE0D8u);  // 005187C1 push 0x94CFE0D8
    c.ecx = c.eax + 0x14u;  // 005187C6 lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x005187CE);  // 005187C9 call 0x0011D0D0
    c.ecx = R32(0x8C8744u);  // 005187CE mov ecx, [0x008C8744]
    W32(c.eax, c.ecx);  // 005187D4 mov [eax], ecx
    c.edx = c.esp + 0x24u;  // 005187D6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005187DA push edx
    c.eax = c.esp + 0x14u;  // 005187DB lea eax, [esp+0x14]
    Push(c, c.eax);  // 005187DF push eax
    c.ecx = c.esp + 0x14u;  // 005187E0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005187E4 push ecx
    c.ecx = R32(0x921DBCu);  // 005187E5 mov ecx, [0x00921DBC]
    c.edi = 0xC966B4D2u;  // 005187EB mov edi, 0xC966B4D2
    c.ecx = c.ecx + 0x814u;  // 005187F0 add ecx, 0x814
    W32(c.esp + 0x1Cu, c.esi);  // 005187F6 mov [esp+0x1C], esi
    W32(c.esp + 0x18u, c.edi);  // 005187FA mov [esp+0x18], edi
    CallAt(c, 0x004642B0, 0x00518803);  // 005187FE call 0x004642B0
    c.ecx = c.eax;  // 00518803 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051880A);  // 00518805 call 0x00461230
    c.ecx = c.eax;  // 0051880A mov ecx, eax
    CallAt(c, 0x0011D600, 0x00518811);  // 0051880C call 0x0011D600
    c.ecx = R32(0x921DBCu);  // 00518811 mov ecx, [0x00921DBC]
    Push(c, 0x7FFAE4u);  // 00518817 push 0x7FFAE4
    c.edx = c.esp + 0x14u;  // 0051881C lea edx, [esp+0x14]
    Push(c, c.edx);  // 00518820 push edx
    c.ecx = c.ecx + 0x238u;  // 00518821 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 00518827 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x00518830);  // 0051882B call 0x00461120
    c.ecx = c.eax;  // 00518830 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518837);  // 00518832 call 0x0011DD20
    Push(c, 0x7F8584u);  // 00518837 push 0x7F8584
    c.eax = c.esp + 0x14u;  // 0051883C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00518840 push eax
    c.ecx = c.esp + 0x14u;  // 00518841 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00518845 push ecx
    c.ecx = R32(0x921DBCu);  // 00518846 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x274u;  // 0051884C add ecx, 0x274
    W32(c.esp + 0x1Cu, c.esi);  // 00518852 mov [esp+0x1C], esi
    W32(c.esp + 0x18u, c.edi);  // 00518856 mov [esp+0x18], edi
    CallAt(c, 0x004642B0, 0x0051885F);  // 0051885A call 0x004642B0
    c.ecx = c.eax;  // 0051885F mov ecx, eax
    CallAt(c, 0x00461230, 0x00518866);  // 00518861 call 0x00461230
    c.ecx = c.eax;  // 00518866 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051886D);  // 00518868 call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 0051886D mov ecx, [0x00921DBC]
    Push(c, 0x801B9Cu);  // 00518873 push 0x801B9C
    c.edx = c.esp + 0x14u;  // 00518878 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051887C push edx
    c.eax = c.esp + 0x14u;  // 0051887D lea eax, [esp+0x14]
    Push(c, c.eax);  // 00518881 push eax
    c.ecx = c.ecx + 0x274u;  // 00518882 add ecx, 0x274
    W32(c.esp + 0x1Cu, c.ebx);  // 00518888 mov [esp+0x1C], ebx
    W32(c.esp + 0x18u, c.edi);  // 0051888C mov [esp+0x18], edi
    CallAt(c, 0x004642B0, 0x00518895);  // 00518890 call 0x004642B0
    c.ecx = c.eax;  // 00518895 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051889C);  // 00518897 call 0x00461230
    c.ecx = c.eax;  // 0051889C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005188A3);  // 0051889E call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 005188A3 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x4u);  // 005188A9 mov edx, [ecx+0x04]
    Push(c, c.edx);  // 005188AC push edx
    CallAt(c, 0x0011DB20, 0x005188B2);  // 005188AD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005188B2 add esp, 0x04
    c.edi = Pop(c);  // 005188B5 pop edi
    ua = c.eax; ub = c.esi;
    c.esi = Pop(c);  // 005188B8 pop esi
    c.ebx = Pop(c);  // 005188B9 pop ebx
    if (ua == ub) {  // 005188BA jnz 0x005188C1
        c.eax = 0x922E94u;  // 005188BC mov eax, 0x922E94
    }
    Push(c, 0x66022405u);  // 005188C1 push 0x66022405
    c.ecx = c.eax + 0x14u;  // 005188C6 lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x005188CE);  // 005188C9 call 0x0011D0D0
    c.ecx = R32(0x8C8738u);  // 005188CE mov ecx, [0x008C8738]
    W32(c.eax, c.ecx);  // 005188D4 mov [eax], ecx
    c.ecx = c.esp + 0x18u;  // 005188D6 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005188DA mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005188E7);  // 005188E2 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005188E7 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005188EB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005188F2 add esp, 0x14
    return Ret(c);  // 005188F5 ret
}

// BroLvl_kasserine_pass_SetupVehicleDrones (00518900): the texts c_1stInfafr_Multi_4, null, v_stuart_lean, stuart, v_stuart, v_willysjeep_ng_desert, willyjeep_nogun; calls ScriptString_FromText, BroLvl_kasserine_pass_SetupConvoyJeepDrones, BroLvl_kasserine_pass_SetupConvoyStuartDrones, FUN_0052f6a0, ScriptString_SetText
void BroLvl_kasserine_pass_SetupVehicleDrones(X86Context& c) {
    Push(c, c.ecx);  // 00518900 push ecx
    Push(c, c.ebx);  // 00518901 push ebx
    Push(c, c.esi);  // 00518902 push esi
    Push(c, c.ecx);  // 00518903 push ecx
    c.ecx = c.esp;  // 00518904 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00518906 mov [esp+0x0C], esp
    Push(c, 0x7F9BD8u);  // 0051890A push 0x7F9BD8
    CallAt(c, 0x0011EB50, 0x00518914);  // 0051890F call 0x0011EB50
    CallAt(c, 0x00518580, 0x00518919);  // 00518914 call 0x00518580
    c.ecx = c.esp;  // 00518919 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0051891B mov [esp+0x0C], esp
    Push(c, 0x7F9BD8u);  // 0051891F push 0x7F9BD8
    CallAt(c, 0x0011EB50, 0x00518929);  // 00518924 call 0x0011EB50
    CallAt(c, 0x005180E0, 0x0051892E);  // 00518929 call 0x005180E0
    c.ecx = R32(0x921DBCu);  // 0051892E mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 00518934 add esp, 0x04
    Push(c, 0x801940u);  // 00518937 push 0x801940
    c.eax = c.esp + 0xCu;  // 0051893C lea eax, [esp+0x0C]
    c.esi = 0x36D9ECu;  // 00518940 mov esi, 0x36D9EC
    Push(c, c.eax);  // 00518945 push eax
    c.ecx = c.ecx + 0x8C8u;  // 00518946 add ecx, 0x8C8
    W32(c.esp + 0x10u, c.esi);  // 0051894C mov [esp+0x10], esi
    CallAt(c, 0x0052F6A0, 0x00518955);  // 00518950 call 0x0052F6A0
    c.ecx = c.eax;  // 00518955 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051895C);  // 00518957 call 0x0011DD20
    Push(c, 0x82DFEBu);  // 0051895C push 0x82DFEB
    c.ecx = c.esp + 0xCu;  // 00518961 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00518965 push ecx
    c.ecx = R32(0x921DBCu);  // 00518966 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x8C8u;  // 0051896C add ecx, 0x8C8
    W32(c.esp + 0x10u, c.esi);  // 00518972 mov [esp+0x10], esi
    CallAt(c, 0x0052F6A0, 0x0051897B);  // 00518976 call 0x0052F6A0
    c.ecx = c.eax;  // 0051897B mov ecx, eax
    c.ecx = c.ecx + 0x4u;  // 0051897D add ecx, 0x04
    CallAt(c, 0x0011DD20, 0x00518985);  // 00518980 call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 00518985 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x8u;  // 0051898B lea edx, [esp+0x08]
    Push(c, c.edx);  // 0051898F push edx
    c.ecx = c.ecx + 0x8C8u;  // 00518990 add ecx, 0x8C8
    W32(c.esp + 0xCu, c.esi);  // 00518996 mov [esp+0x0C], esi
    CallAt(c, 0x0052F6A0, 0x0051899F);  // 0051899A call 0x0052F6A0
    W32(c.eax + 0x8u, 0x0u);  // 0051899F mov dword ptr [eax+0x08], 0x00
    c.ecx = R32(0x921DBCu);  // 005189A6 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x8u;  // 005189AC lea eax, [esp+0x08]
    Push(c, c.eax);  // 005189B0 push eax
    c.ecx = c.ecx + 0x8C8u;  // 005189B1 add ecx, 0x8C8
    W32(c.esp + 0xCu, c.esi);  // 005189B7 mov [esp+0x0C], esi
    CallAt(c, 0x0052F6A0, 0x005189C0);  // 005189BB call 0x0052F6A0
    Push(c, 0x801714u);  // 005189C0 push 0x801714
    c.ecx = c.esp + 0xCu;  // 005189C5 lea ecx, [esp+0x0C]
    c.ebx = 0x1u;  // 005189C9 mov ebx, 0x01
    Push(c, c.ecx);  // 005189CE push ecx
    W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 005189CF mov byte ptr [eax+0x0C], bl
    c.ecx = R32(0x921DBCu);  // 005189D2 mov ecx, [0x00921DBC]
    c.esi = 0x6C056E5Au;  // 005189D8 mov esi, 0x6C056E5A
    c.ecx = c.ecx + 0x8C8u;  // 005189DD add ecx, 0x8C8
    W32(c.esp + 0x10u, c.esi);  // 005189E3 mov [esp+0x10], esi
    CallAt(c, 0x0052F6A0, 0x005189EC);  // 005189E7 call 0x0052F6A0
    c.ecx = c.eax;  // 005189EC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005189F3);  // 005189EE call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 005189F3 mov ecx, [0x00921DBC]
    Push(c, 0x800940u);  // 005189F9 push 0x800940
    c.edx = c.esp + 0xCu;  // 005189FE lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00518A02 push edx
    c.ecx = c.ecx + 0x8C8u;  // 00518A03 add ecx, 0x8C8
    W32(c.esp + 0x10u, c.esi);  // 00518A09 mov [esp+0x10], esi
    CallAt(c, 0x0052F6A0, 0x00518A12);  // 00518A0D call 0x0052F6A0
    c.ecx = c.eax;  // 00518A12 mov ecx, eax
    c.ecx = c.ecx + 0x4u;  // 00518A14 add ecx, 0x04
    CallAt(c, 0x0011DD20, 0x00518A1C);  // 00518A17 call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 00518A1C mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x8u;  // 00518A22 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00518A26 push eax
    c.ecx = c.ecx + 0x8C8u;  // 00518A27 add ecx, 0x8C8
    W32(c.esp + 0xCu, c.esi);  // 00518A2D mov [esp+0x0C], esi
    CallAt(c, 0x0052F6A0, 0x00518A36);  // 00518A31 call 0x0052F6A0
    c.ecx = c.esp + 0x8u;  // 00518A36 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00518A3A push ecx
    W32(c.eax + 0x8u, 0x4u);  // 00518A3B mov dword ptr [eax+0x08], 0x04
    c.ecx = R32(0x921DBCu);  // 00518A42 mov ecx, [0x00921DBC]
    W32(c.esp + 0xCu, c.esi);  // 00518A48 mov [esp+0x0C], esi
    c.ecx = c.ecx + 0x8C8u;  // 00518A4C add ecx, 0x8C8
    CallAt(c, 0x0052F6A0, 0x00518A57);  // 00518A52 call 0x0052F6A0
    W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00518A57 mov byte ptr [eax+0x0C], bl
    c.ecx = R32(0x921DBCu);  // 00518A5A mov ecx, [0x00921DBC]
    Push(c, 0x7FF18Cu);  // 00518A60 push 0x7FF18C
    c.edx = c.esp + 0xCu;  // 00518A65 lea edx, [esp+0x0C]
    c.esi = 0x2F6146ADu;  // 00518A69 mov esi, 0x2F6146AD
    Push(c, c.edx);  // 00518A6E push edx
    c.ecx = c.ecx + 0x8C8u;  // 00518A6F add ecx, 0x8C8
    W32(c.esp + 0x10u, c.esi);  // 00518A75 mov [esp+0x10], esi
    CallAt(c, 0x0052F6A0, 0x00518A7E);  // 00518A79 call 0x0052F6A0
    c.ecx = c.eax;  // 00518A7E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518A85);  // 00518A80 call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 00518A85 mov ecx, [0x00921DBC]
    Push(c, 0x800940u);  // 00518A8B push 0x800940
    c.eax = c.esp + 0xCu;  // 00518A90 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00518A94 push eax
    c.ecx = c.ecx + 0x8C8u;  // 00518A95 add ecx, 0x8C8
    W32(c.esp + 0x10u, c.esi);  // 00518A9B mov [esp+0x10], esi
    CallAt(c, 0x0052F6A0, 0x00518AA4);  // 00518A9F call 0x0052F6A0
    c.ecx = c.eax;  // 00518AA4 mov ecx, eax
    c.ecx = c.ecx + 0x4u;  // 00518AA6 add ecx, 0x04
    CallAt(c, 0x0011DD20, 0x00518AAE);  // 00518AA9 call 0x0011DD20
    c.ecx = c.esp + 0x8u;  // 00518AAE lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00518AB2 push ecx
    c.ecx = R32(0x921DBCu);  // 00518AB3 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x8C8u;  // 00518AB9 add ecx, 0x8C8
    W32(c.esp + 0xCu, c.esi);  // 00518ABF mov [esp+0x0C], esi
    CallAt(c, 0x0052F6A0, 0x00518AC8);  // 00518AC3 call 0x0052F6A0
    W32(c.eax + 0x8u, 0x0u);  // 00518AC8 mov dword ptr [eax+0x08], 0x00
    c.ecx = R32(0x921DBCu);  // 00518ACF mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x8u;  // 00518AD5 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00518AD9 push edx
    c.ecx = c.ecx + 0x8C8u;  // 00518ADA add ecx, 0x8C8
    W32(c.esp + 0xCu, c.esi);  // 00518AE0 mov [esp+0x0C], esi
    CallAt(c, 0x0052F6A0, 0x00518AE9);  // 00518AE4 call 0x0052F6A0
    W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00518AE9 mov byte ptr [eax+0x0C], bl
    c.ecx = R32(0x921DBCu);  // 00518AEC mov ecx, [0x00921DBC]
    Push(c, 0x7FF18Cu);  // 00518AF2 push 0x7FF18C
    c.eax = c.esp + 0xCu;  // 00518AF7 lea eax, [esp+0x0C]
    c.esi = 0x2F6146AEu;  // 00518AFB mov esi, 0x2F6146AE
    Push(c, c.eax);  // 00518B00 push eax
    c.ecx = c.ecx + 0x8C8u;  // 00518B01 add ecx, 0x8C8
    W32(c.esp + 0x10u, c.esi);  // 00518B07 mov [esp+0x10], esi
    CallAt(c, 0x0052F6A0, 0x00518B10);  // 00518B0B call 0x0052F6A0
    c.ecx = c.eax;  // 00518B10 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518B17);  // 00518B12 call 0x0011DD20
    Push(c, 0x800940u);  // 00518B17 push 0x800940
    c.ecx = c.esp + 0xCu;  // 00518B1C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00518B20 push ecx
    c.ecx = R32(0x921DBCu);  // 00518B21 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x8C8u;  // 00518B27 add ecx, 0x8C8
    W32(c.esp + 0x10u, c.esi);  // 00518B2D mov [esp+0x10], esi
    CallAt(c, 0x0052F6A0, 0x00518B36);  // 00518B31 call 0x0052F6A0
    c.ecx = c.eax;  // 00518B36 mov ecx, eax
    c.ecx = c.ecx + 0x4u;  // 00518B38 add ecx, 0x04
    CallAt(c, 0x0011DD20, 0x00518B40);  // 00518B3B call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 00518B40 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x8u;  // 00518B46 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00518B4A push edx
    c.ecx = c.ecx + 0x8C8u;  // 00518B4B add ecx, 0x8C8
    W32(c.esp + 0xCu, c.esi);  // 00518B51 mov [esp+0x0C], esi
    CallAt(c, 0x0052F6A0, 0x00518B5A);  // 00518B55 call 0x0052F6A0
    W32(c.eax + 0x8u, c.ebx);  // 00518B5A mov [eax+0x08], ebx
    c.ecx = R32(0x921DBCu);  // 00518B5D mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x8u;  // 00518B63 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00518B67 push eax
    c.ecx = c.ecx + 0x8C8u;  // 00518B68 add ecx, 0x8C8
    W32(c.esp + 0xCu, c.esi);  // 00518B6E mov [esp+0x0C], esi
    CallAt(c, 0x0052F6A0, 0x00518B77);  // 00518B72 call 0x0052F6A0
    Push(c, 0x7FF18Cu);  // 00518B77 push 0x7FF18C
    c.ecx = c.esp + 0xCu;  // 00518B7C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00518B80 push ecx
    W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00518B81 mov byte ptr [eax+0x0C], bl
    c.ecx = R32(0x921DBCu);  // 00518B84 mov ecx, [0x00921DBC]
    c.esi = 0x2F6146AFu;  // 00518B8A mov esi, 0x2F6146AF
    c.ecx = c.ecx + 0x8C8u;  // 00518B8F add ecx, 0x8C8
    W32(c.esp + 0x10u, c.esi);  // 00518B95 mov [esp+0x10], esi
    CallAt(c, 0x0052F6A0, 0x00518B9E);  // 00518B99 call 0x0052F6A0
    c.ecx = c.eax;  // 00518B9E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518BA5);  // 00518BA0 call 0x0011DD20
    W32(c.esp + 0x8u, c.esi);  // 00518BA5 mov [esp+0x08], esi
    c.ecx = R32(0x921DBCu);  // 00518BA9 mov ecx, [0x00921DBC]
    Push(c, 0x800940u);  // 00518BAF push 0x800940
    c.edx = c.esp + 0xCu;  // 00518BB4 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00518BB8 push edx
    c.ecx = c.ecx + 0x8C8u;  // 00518BB9 add ecx, 0x8C8
    CallAt(c, 0x0052F6A0, 0x00518BC4);  // 00518BBF call 0x0052F6A0
    c.ecx = c.eax;  // 00518BC4 mov ecx, eax
    c.ecx = c.ecx + 0x4u;  // 00518BC6 add ecx, 0x04
    CallAt(c, 0x0011DD20, 0x00518BCE);  // 00518BC9 call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 00518BCE mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x8u;  // 00518BD4 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00518BD8 push eax
    c.ecx = c.ecx + 0x8C8u;  // 00518BD9 add ecx, 0x8C8
    W32(c.esp + 0xCu, c.esi);  // 00518BDF mov [esp+0x0C], esi
    CallAt(c, 0x0052F6A0, 0x00518BE8);  // 00518BE3 call 0x0052F6A0
    c.ecx = c.esp + 0x8u;  // 00518BE8 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00518BEC push ecx
    W32(c.eax + 0x8u, 0x2u);  // 00518BED mov dword ptr [eax+0x08], 0x02
    c.ecx = R32(0x921DBCu);  // 00518BF4 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x8C8u;  // 00518BFA add ecx, 0x8C8
    W32(c.esp + 0xCu, c.esi);  // 00518C00 mov [esp+0x0C], esi
    CallAt(c, 0x0052F6A0, 0x00518C09);  // 00518C04 call 0x0052F6A0
    W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00518C09 mov byte ptr [eax+0x0C], bl
    c.ecx = R32(0x921DBCu);  // 00518C0C mov ecx, [0x00921DBC]
    Push(c, 0x7FF18Cu);  // 00518C12 push 0x7FF18C
    c.edx = c.esp + 0xCu;  // 00518C17 lea edx, [esp+0x0C]
    c.esi = 0x2F6146A8u;  // 00518C1B mov esi, 0x2F6146A8
    Push(c, c.edx);  // 00518C20 push edx
    c.ecx = c.ecx + 0x8C8u;  // 00518C21 add ecx, 0x8C8
    W32(c.esp + 0x10u, c.esi);  // 00518C27 mov [esp+0x10], esi
    CallAt(c, 0x0052F6A0, 0x00518C30);  // 00518C2B call 0x0052F6A0
    c.ecx = c.eax;  // 00518C30 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518C37);  // 00518C32 call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 00518C37 mov ecx, [0x00921DBC]
    Push(c, 0x800940u);  // 00518C3D push 0x800940
    c.eax = c.esp + 0xCu;  // 00518C42 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00518C46 push eax
    c.ecx = c.ecx + 0x8C8u;  // 00518C47 add ecx, 0x8C8
    W32(c.esp + 0x10u, c.esi);  // 00518C4D mov [esp+0x10], esi
    CallAt(c, 0x0052F6A0, 0x00518C56);  // 00518C51 call 0x0052F6A0
    c.ecx = c.eax;  // 00518C56 mov ecx, eax
    c.ecx = c.ecx + 0x4u;  // 00518C58 add ecx, 0x04
    CallAt(c, 0x0011DD20, 0x00518C60);  // 00518C5B call 0x0011DD20
    c.ecx = c.esp + 0x8u;  // 00518C60 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00518C64 push ecx
    c.ecx = R32(0x921DBCu);  // 00518C65 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x8C8u;  // 00518C6B add ecx, 0x8C8
    W32(c.esp + 0xCu, c.esi);  // 00518C71 mov [esp+0x0C], esi
    CallAt(c, 0x0052F6A0, 0x00518C7A);  // 00518C75 call 0x0052F6A0
    W32(c.eax + 0x8u, 0x3u);  // 00518C7A mov dword ptr [eax+0x08], 0x03
    c.ecx = R32(0x921DBCu);  // 00518C81 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x8u;  // 00518C87 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00518C8B push edx
    c.ecx = c.ecx + 0x8C8u;  // 00518C8C add ecx, 0x8C8
    W32(c.esp + 0xCu, c.esi);  // 00518C92 mov [esp+0x0C], esi
    CallAt(c, 0x0052F6A0, 0x00518C9B);  // 00518C96 call 0x0052F6A0
    W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00518C9B mov byte ptr [eax+0x0C], bl
    c.ecx = R32(0x921DBCu);  // 00518C9E mov ecx, [0x00921DBC]
    Push(c, 0x7FF18Cu);  // 00518CA4 push 0x7FF18C
    c.eax = c.esp + 0xCu;  // 00518CA9 lea eax, [esp+0x0C]
    c.esi = 0x2F6146A9u;  // 00518CAD mov esi, 0x2F6146A9
    Push(c, c.eax);  // 00518CB2 push eax
    c.ecx = c.ecx + 0x8C8u;  // 00518CB3 add ecx, 0x8C8
    W32(c.esp + 0x10u, c.esi);  // 00518CB9 mov [esp+0x10], esi
    CallAt(c, 0x0052F6A0, 0x00518CC2);  // 00518CBD call 0x0052F6A0
    c.ecx = c.eax;  // 00518CC2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518CC9);  // 00518CC4 call 0x0011DD20
    Push(c, 0x800940u);  // 00518CC9 push 0x800940
    c.ecx = c.esp + 0xCu;  // 00518CCE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00518CD2 push ecx
    c.ecx = R32(0x921DBCu);  // 00518CD3 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x8C8u;  // 00518CD9 add ecx, 0x8C8
    W32(c.esp + 0x10u, c.esi);  // 00518CDF mov [esp+0x10], esi
    CallAt(c, 0x0052F6A0, 0x00518CE8);  // 00518CE3 call 0x0052F6A0
    c.ecx = c.eax;  // 00518CE8 mov ecx, eax
    c.ecx = c.ecx + 0x4u;  // 00518CEA add ecx, 0x04
    CallAt(c, 0x0011DD20, 0x00518CF2);  // 00518CED call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 00518CF2 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x8u;  // 00518CF8 lea edx, [esp+0x08]
    W32(c.esp + 0x8u, c.esi);  // 00518CFC mov [esp+0x08], esi
    Push(c, c.edx);  // 00518D00 push edx
    c.ecx = c.ecx + 0x8C8u;  // 00518D01 add ecx, 0x8C8
    CallAt(c, 0x0052F6A0, 0x00518D0C);  // 00518D07 call 0x0052F6A0
    W32(c.eax + 0x8u, 0x4u);  // 00518D0C mov dword ptr [eax+0x08], 0x04
    c.ecx = R32(0x921DBCu);  // 00518D13 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x8u;  // 00518D19 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00518D1D push eax
    c.ecx = c.ecx + 0x8C8u;  // 00518D1E add ecx, 0x8C8
    W32(c.esp + 0xCu, c.esi);  // 00518D24 mov [esp+0x0C], esi
    CallAt(c, 0x0052F6A0, 0x00518D2D);  // 00518D28 call 0x0052F6A0
    Push(c, 0x8008F0u);  // 00518D2D push 0x8008F0
    c.ecx = c.esp + 0xCu;  // 00518D32 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00518D36 push ecx
    W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00518D37 mov byte ptr [eax+0x0C], bl
    c.ecx = R32(0x921DBCu);  // 00518D3A mov ecx, [0x00921DBC]
    c.esi = 0x3498D0u;  // 00518D40 mov esi, 0x3498D0
    c.ecx = c.ecx + 0x8C8u;  // 00518D45 add ecx, 0x8C8
    W32(c.esp + 0x10u, c.esi);  // 00518D4B mov [esp+0x10], esi
    CallAt(c, 0x0052F6A0, 0x00518D54);  // 00518D4F call 0x0052F6A0
    c.ecx = c.eax;  // 00518D54 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518D5B);  // 00518D56 call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 00518D5B mov ecx, [0x00921DBC]
    Push(c, 0x800910u);  // 00518D61 push 0x800910
    c.edx = c.esp + 0xCu;  // 00518D66 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00518D6A push edx
    c.ecx = c.ecx + 0x8C8u;  // 00518D6B add ecx, 0x8C8
    W32(c.esp + 0x10u, c.esi);  // 00518D71 mov [esp+0x10], esi
    CallAt(c, 0x0052F6A0, 0x00518D7A);  // 00518D75 call 0x0052F6A0
    c.ecx = c.eax;  // 00518D7A mov ecx, eax
    c.ecx = c.ecx + 0x4u;  // 00518D7C add ecx, 0x04
    CallAt(c, 0x0011DD20, 0x00518D84);  // 00518D7F call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 00518D84 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x8u;  // 00518D8A lea eax, [esp+0x08]
    Push(c, c.eax);  // 00518D8E push eax
    c.ecx = c.ecx + 0x8C8u;  // 00518D8F add ecx, 0x8C8
    W32(c.esp + 0xCu, c.esi);  // 00518D95 mov [esp+0x0C], esi
    CallAt(c, 0x0052F6A0, 0x00518D9E);  // 00518D99 call 0x0052F6A0
    c.ecx = c.esp + 0x8u;  // 00518D9E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00518DA2 push ecx
    W32(c.eax + 0x8u, 0x0u);  // 00518DA3 mov dword ptr [eax+0x08], 0x00
    c.ecx = R32(0x921DBCu);  // 00518DAA mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x8C8u;  // 00518DB0 add ecx, 0x8C8
    W32(c.esp + 0xCu, c.esi);  // 00518DB6 mov [esp+0x0C], esi
    CallAt(c, 0x0052F6A0, 0x00518DBF);  // 00518DBA call 0x0052F6A0
    c.esi = Pop(c);  // 00518DBF pop esi
    W8(c.eax + 0xCu, uint8_t(0x0u));  // 00518DC0 mov byte ptr [eax+0x0C], 0x00
    c.ebx = Pop(c);  // 00518DC4 pop ebx
    c.ecx = Pop(c);  // 00518DC5 pop ecx
    return Ret(c);  // 00518DC6 ret
}

// BroLvl_kasserine_pass_SetupJeepDrones_1 (0051B060): the texts c_1stinfafr_lod1_multi_4, kasspass_jeep_drones, worldmodel_m1, G_TOMP_World; calls HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, ScriptString_SetText, StringMap_Index_PROLOGUE_461120, ScrIface_Jump9E8, KeyTable_GetOrAdd4FCDC42E
void BroLvl_kasserine_pass_SetupJeepDrones_1(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 0051B060 sub esp, 0x08
    Push(c, c.esi);  // 0051B063 push esi
    Push(c, 0x801BACu);  // 0051B064 push 0x801BAC
    c.eax = c.esp + 0x8u;  // 0051B069 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0051B06D push eax
    c.ecx = c.esp + 0x10u;  // 0051B06E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051B072 push ecx
    c.ecx = R32(0x921DBCu);  // 0051B073 mov ecx, [0x00921DBC]
    c.esi = 0xCF1554D2u;  // 0051B079 mov esi, 0xCF1554D2
    c.ecx = c.ecx + 0x814u;  // 0051B07E add ecx, 0x814
    W32(c.esp + 0x10u, 0x0u);  // 0051B084 mov dword ptr [esp+0x10], 0x00
    W32(c.esp + 0x14u, c.esi);  // 0051B08C mov [esp+0x14], esi
    CallAt(c, 0x004642B0, 0x0051B095);  // 0051B090 call 0x004642B0
    c.ecx = c.eax;  // 0051B095 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B09C);  // 0051B097 call 0x00461230
    c.ecx = c.eax;  // 0051B09C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B0A3);  // 0051B09E call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 0051B0A3 mov ecx, [0x00921DBC]
    Push(c, 0x801BACu);  // 0051B0A9 push 0x801BAC
    c.edx = c.esp + 0xCu;  // 0051B0AE lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0051B0B2 push edx
    c.eax = c.esp + 0xCu;  // 0051B0B3 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0051B0B7 push eax
    c.ecx = c.ecx + 0x814u;  // 0051B0B8 add ecx, 0x814
    W32(c.esp + 0x14u, 0x1u);  // 0051B0BE mov dword ptr [esp+0x14], 0x01
    W32(c.esp + 0x10u, c.esi);  // 0051B0C6 mov [esp+0x10], esi
    CallAt(c, 0x004642B0, 0x0051B0CF);  // 0051B0CA call 0x004642B0
    c.ecx = c.eax;  // 0051B0CF mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B0D6);  // 0051B0D1 call 0x00461230
    c.ecx = c.eax;  // 0051B0D6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B0DD);  // 0051B0D8 call 0x0011DD20
    Push(c, 0x7FFAA0u);  // 0051B0DD push 0x7FFAA0
    c.ecx = c.esp + 0xCu;  // 0051B0E2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0051B0E6 push ecx
    c.ecx = R32(0x921DBCu);  // 0051B0E7 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x238u;  // 0051B0ED add ecx, 0x238
    W32(c.esp + 0x10u, c.esi);  // 0051B0F3 mov [esp+0x10], esi
    CallAt(c, 0x00461120, 0x0051B0FC);  // 0051B0F7 call 0x00461120
    c.ecx = c.eax;  // 0051B0FC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B103);  // 0051B0FE call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 0051B103 mov ecx, [0x00921DBC]
    Push(c, 0x7F8584u);  // 0051B109 push 0x7F8584
    c.edx = c.esp + 0xCu;  // 0051B10E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0051B112 push edx
    c.eax = c.esp + 0xCu;  // 0051B113 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0051B117 push eax
    c.ecx = c.ecx + 0x274u;  // 0051B118 add ecx, 0x274
    W32(c.esp + 0x14u, 0x0u);  // 0051B11E mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x10u, c.esi);  // 0051B126 mov [esp+0x10], esi
    CallAt(c, 0x004642B0, 0x0051B12F);  // 0051B12A call 0x004642B0
    c.ecx = c.eax;  // 0051B12F mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B136);  // 0051B131 call 0x00461230
    c.ecx = c.eax;  // 0051B136 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B13D);  // 0051B138 call 0x0011DD20
    Push(c, 0x801B9Cu);  // 0051B13D push 0x801B9C
    c.ecx = c.esp + 0xCu;  // 0051B142 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0051B146 push ecx
    c.ecx = R32(0x921DBCu);  // 0051B147 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0xCu;  // 0051B14D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0051B151 push edx
    c.ecx = c.ecx + 0x274u;  // 0051B152 add ecx, 0x274
    W32(c.esp + 0x14u, 0x1u);  // 0051B158 mov dword ptr [esp+0x14], 0x01
    W32(c.esp + 0x10u, c.esi);  // 0051B160 mov [esp+0x10], esi
    CallAt(c, 0x004642B0, 0x0051B169);  // 0051B164 call 0x004642B0
    c.ecx = c.eax;  // 0051B169 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B170);  // 0051B16B call 0x00461230
    c.ecx = c.eax;  // 0051B170 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B177);  // 0051B172 call 0x0011DD20
    c.eax = R32(0x921DBCu);  // 0051B177 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 0051B17C mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0051B17F push ecx
    CallAt(c, 0x0011DB20, 0x0051B185);  // 0051B180 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051B185 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 0051B18A pop esi
    if (ua == 0) {  // 0051B18B jnz 0x0051B192
        c.eax = 0x922E94u;  // 0051B18D mov eax, 0x922E94
    }
    Push(c, 0x671D0A9Bu);  // 0051B192 push 0x671D0A9B
    c.ecx = c.eax + 0x14u;  // 0051B197 lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x0051B19F);  // 0051B19A call 0x0011D0D0
    c.edx = R32(0x8C8750u);  // 0051B19F mov edx, [0x008C8750]
    W32(c.eax, c.edx);  // 0051B1A5 mov [eax], edx
    c.eax = R32(0x921DBCu);  // 0051B1A7 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 0051B1AC mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0051B1AF push ecx
    CallAt(c, 0x0011DB20, 0x0051B1B5);  // 0051B1B0 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051B1B5 add esp, 0x04
    if (c.eax == 0) {  // 0051B1BA jnz 0x0051B1C1
        c.eax = 0x922E94u;  // 0051B1BC mov eax, 0x922E94
    }
    Push(c, 0x671D0A98u);  // 0051B1C1 push 0x671D0A98
    c.ecx = c.eax + 0x14u;  // 0051B1C6 lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x0051B1CE);  // 0051B1C9 call 0x0011D0D0
    c.edx = R32(0x8C8750u);  // 0051B1CE mov edx, [0x008C8750]
    W32(c.eax, c.edx);  // 0051B1D4 mov [eax], edx
    c.eax = R32(0x921DBCu);  // 0051B1D6 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 0051B1DB mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0051B1DE push ecx
    CallAt(c, 0x0011DB20, 0x0051B1E4);  // 0051B1DF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051B1E4 add esp, 0x04
    if (c.eax == 0) {  // 0051B1E9 jnz 0x0051B1F0
        c.eax = 0x922E94u;  // 0051B1EB mov eax, 0x922E94
    }
    Push(c, 0x671D0A99u);  // 0051B1F0 push 0x671D0A99
    c.ecx = c.eax + 0x14u;  // 0051B1F5 lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x0051B1FD);  // 0051B1F8 call 0x0011D0D0
    c.edx = R32(0x8C8750u);  // 0051B1FD mov edx, [0x008C8750]
    W32(c.eax, c.edx);  // 0051B203 mov [eax], edx
    c.esp = c.esp + 0x8u;  // 0051B205 add esp, 0x08
    return Ret(c);  // 0051B208 ret
}

// BroLvl_kasserine_pass_SetupTruckLoaderDrones (0051B570): the texts kasspass_truck_loaders, worldmodel_m1; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_kasserine_pass_SetupTruckLoaderDrones(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0051B570 sub esp, 0x10
    c.ecx = R32(0x921DBCu);  // 0051B573 mov ecx, [0x00921DBC]
    Push(c, c.esi);  // 0051B579 push esi
    Push(c, c.edi);  // 0051B57A push edi
    Push(c, 0x7FFA58u);  // 0051B57B push 0x7FFA58
    c.eax = c.esp + 0xCu;  // 0051B580 lea eax, [esp+0x0C]
    c.edi = 0x2507DC9Du;  // 0051B584 mov edi, 0x2507DC9D
    Push(c, c.eax);  // 0051B589 push eax
    c.ecx = c.ecx + 0x238u;  // 0051B58A add ecx, 0x238
    W32(c.esp + 0x10u, c.edi);  // 0051B590 mov [esp+0x10], edi
    CallAt(c, 0x00461120, 0x0051B599);  // 0051B594 call 0x00461120
    c.ecx = c.eax;  // 0051B599 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B5A0);  // 0051B59B call 0x0011DD20
    Push(c, 0x7F8584u);  // 0051B5A0 push 0x7F8584
    c.ecx = c.esp + 0xCu;  // 0051B5A5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0051B5A9 push ecx
    c.ecx = R32(0x921DBCu);  // 0051B5AA mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051B5B0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051B5B4 push edx
    c.ecx = c.ecx + 0x274u;  // 0051B5B5 add ecx, 0x274
    W32(c.esp + 0x14u, 0x0u);  // 0051B5BB mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x1Cu, c.edi);  // 0051B5C3 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x0051B5CC);  // 0051B5C7 call 0x004642B0
    c.ecx = c.eax;  // 0051B5CC mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B5D3);  // 0051B5CE call 0x00461230
    c.ecx = c.eax;  // 0051B5D3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B5DA);  // 0051B5D5 call 0x0011DD20
    Push(c, 0x7F8584u);  // 0051B5DA push 0x7F8584
    c.eax = c.esp + 0x14u;  // 0051B5DF lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051B5E3 push eax
    c.ecx = c.esp + 0x10u;  // 0051B5E4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051B5E8 push ecx
    c.ecx = R32(0x921DBCu);  // 0051B5E9 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x274u;  // 0051B5EF add ecx, 0x274
    W32(c.esp + 0x1Cu, 0x1u);  // 0051B5F5 mov dword ptr [esp+0x1C], 0x01
    W32(c.esp + 0x14u, c.edi);  // 0051B5FD mov [esp+0x14], edi
    CallAt(c, 0x004642B0, 0x0051B606);  // 0051B601 call 0x004642B0
    c.ecx = c.eax;  // 0051B606 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B60D);  // 0051B608 call 0x00461230
    c.ecx = c.eax;  // 0051B60D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B614);  // 0051B60F call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 0051B614 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x10u;  // 0051B61A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0051B61E push edx
    c.ecx = c.ecx + 0x19Cu;  // 0051B61F add ecx, 0x19C
    W32(c.esp + 0xCu, 0x41980071u);  // 0051B625 mov dword ptr [esp+0x0C], 0x41980071
    W32(c.esp + 0x14u, c.edi);  // 0051B62D mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x0051B636);  // 0051B631 call 0x004641E0
    c.esi = c.eax;  // 0051B636 mov esi, eax
    c.eax = c.esp + 0x8u;  // 0051B638 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0051B63C push eax
    c.ecx = c.esp + 0x14u;  // 0051B63D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0051B641 push ecx
    c.ecx = c.esi;  // 0051B642 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051B649);  // 0051B644 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0051B649 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051B650 jnz 0x0051B675
        c.edx = c.esp + 0x10u;  // 0051B652 lea edx, [esp+0x10]
        Push(c, c.edx);  // 0051B656 push edx
        c.eax = c.esp + 0xCu;  // 0051B657 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0051B65B push eax
        c.ecx = c.esi;  // 0051B65C mov ecx, esi
        W32(c.esp + 0x18u, 0x41980071u);  // 0051B65E mov dword ptr [esp+0x18], 0x41980071
        W32(c.esp + 0x1Cu, 0x0u);  // 0051B666 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x0051B673);  // 0051B66E call 0x004608A0
        c.eax = R32(c.eax);  // 0051B673 mov eax, [eax]
    }
    c.ecx = R32(0x8C8270u);  // 0051B675 mov ecx, [0x008C8270]
    W32(c.eax + 0xCu, c.ecx);  // 0051B67B mov [eax+0x0C], ecx
    c.ecx = R32(0x921DBCu);  // 0051B67E mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x10u;  // 0051B684 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0051B688 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0051B689 add ecx, 0x19C
    W32(c.esp + 0xCu, 0x6E82942Fu);  // 0051B68F mov dword ptr [esp+0x0C], 0x6E82942F
    W32(c.esp + 0x14u, c.edi);  // 0051B697 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x0051B6A0);  // 0051B69B call 0x004641E0
    c.esi = c.eax;  // 0051B6A0 mov esi, eax
    c.eax = c.esp + 0x8u;  // 0051B6A2 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0051B6A6 push eax
    c.ecx = c.esp + 0x14u;  // 0051B6A7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0051B6AB push ecx
    c.ecx = c.esi;  // 0051B6AC mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051B6B3);  // 0051B6AE call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0051B6B3 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051B6BA jnz 0x0051B6EE
        c.edx = c.esp + 0x10u;  // 0051B6BC lea edx, [esp+0x10]
        Push(c, c.edx);  // 0051B6C0 push edx
        c.eax = c.esp + 0xCu;  // 0051B6C1 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0051B6C5 push eax
        c.ecx = c.esi;  // 0051B6C6 mov ecx, esi
        W32(c.esp + 0x18u, 0x6E82942Fu);  // 0051B6C8 mov dword ptr [esp+0x18], 0x6E82942F
        W32(c.esp + 0x1Cu, 0x0u);  // 0051B6D0 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x0051B6DD);  // 0051B6D8 call 0x004608A0
        c.eax = R32(c.eax);  // 0051B6DD mov eax, [eax]
        c.ecx = R32(0x8C827Cu);  // 0051B6DF mov ecx, [0x008C827C]
        c.edi = Pop(c);  // 0051B6E5 pop edi
        W32(c.eax + 0xCu, c.ecx);  // 0051B6E6 mov [eax+0x0C], ecx
        c.esi = Pop(c);  // 0051B6E9 pop esi
        c.esp = c.esp + 0x10u;  // 0051B6EA add esp, 0x10
        return Ret(c);  // 0051B6ED ret
    }
    c.edx = R32(0x8C827Cu);  // 0051B6EE mov edx, [0x008C827C]
    c.edi = Pop(c);  // 0051B6F4 pop edi
    W32(c.eax + 0xCu, c.edx);  // 0051B6F5 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0051B6F8 pop esi
    c.esp = c.esp + 0x10u;  // 0051B6F9 add esp, 0x10
    return Ret(c);  // 0051B6FC ret
}

// BroLvl_kasspass_GoalsLoop (005206A0): a piece of FUN_00520440 (+0x260); the loop of FUN_00520440: each entity checked (0x922214), given a goal (0x922B90, 0x922B20, 0x922428); calls DynArray_Resize, Scr_AddThreadImport; the script interface's 0x922214, 0x922B90, 0x922B20, 0x922428; a loop
void BroLvl_kasspass_GoalsLoop(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921DBCu);  // 005206A0 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x8A4u);  // 005206A5 mov ecx, [eax+0x8A4]
    c.esp = c.esp - 0x28u;  // 005206AB sub esp, 0x28
    ua = c.ecx;
    Push(c, c.ebx);  // 005206B0 push ebx
    Push(c, c.ebp);  // 005206B1 push ebp
    Push(c, c.esi);  // 005206B2 push esi
    Push(c, c.edi);  // 005206B3 push edi
    if (int32_t(ua) <= 0) goto loc_00520829;  // 005206B4 jle 0x00520829
    c.ebx = 0u;  // 005206BA xor ebx, ebx
    c.esi = 0x1u;  // 005206BC mov esi, 0x01
loc_005206C1:
    c.edi = c.eax + 0x89Cu;  // 005206C1 lea edi, [eax+0x89C]
    c.eax = R32(c.edi + 0x8u);  // 005206C7 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 005206CA lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 005206CF jb 0x005206DD
        c.eax = c.esi + 0x3u;  // 005206D1 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005206D4 push eax
        Push(c, c.esi);  // 005206D5 push esi
        c.ecx = c.edi;  // 005206D6 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005206DD);  // 005206D8 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005206DD mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 005206DF mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005206E2 add eax, ebx
    Push(c, c.ecx);  // 005206E4 push ecx
    CallAt(c, R32(0x922214u), 0x005206EB);  // 005206E5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005206EB add esp, 0x04
    if (c.eax == 0) goto loc_0052080F;  // 005206F0 jz 0x0052080F
    c.edi = R32(0x921DBCu);  // 005206F6 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x8A4u);  // 005206FC mov eax, [edi+0x8A4]
    c.edi = c.edi + 0x89Cu;  // 00520702 add edi, 0x89C
    if (c.ebp >= c.eax) {  // 0052070A jb 0x00520718
        c.edx = c.esi + 0x3u;  // 0052070C lea edx, [esi+0x03]
        Push(c, c.edx);  // 0052070F push edx
        Push(c, c.esi);  // 00520710 push esi
        c.ecx = c.edi;  // 00520711 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00520718);  // 00520713 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00520718 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 0052071A add eax, ebx
    c.eax = R32(c.eax);  // 0052071C mov eax, [eax]
    Push(c, c.eax);  // 0052071E push eax
    CallAt(c, R32(0x922B90u), 0x00520725);  // 0052071F call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00520725 add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_0052080F;  // 0052072A jle 0x0052080F
    c.edi = R32(0x921DBCu);  // 00520730 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x8A4u);  // 00520736 mov eax, [edi+0x8A4]
    c.edi = c.edi + 0x89Cu;  // 0052073C add edi, 0x89C
    if (c.ebp >= c.eax) {  // 00520744 jb 0x00520752
        c.ecx = c.esi + 0x3u;  // 00520746 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00520749 push ecx
        Push(c, c.esi);  // 0052074A push esi
        c.ecx = c.edi;  // 0052074B mov ecx, edi
        CallAt(c, 0x00015A90, 0x00520752);  // 0052074D call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00520752 mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 00520754 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00520757 add eax, ebx
    Push(c, c.edx);  // 00520759 push edx
    CallAt(c, R32(0x922B90u), 0x00520760);  // 0052075A call [0x00922B90]
    c.edi = R32(0x921DBCu);  // 00520760 mov edi, [0x00921DBC]
    c.ecx = R32(c.edi + 0x8A4u);  // 00520766 mov ecx, [edi+0x8A4]
    c.ebp = c.eax + 0x64u;  // 0052076C lea ebp, [eax+0x64]
    c.eax = c.eax + 0xC8u;  // 0052076F add eax, 0xC8
    c.edi = c.edi + 0x89Cu;  // 00520774 add edi, 0x89C
    W32(c.esp + 0x14u, c.eax);  // 0052077A mov [esp+0x14], eax
    c.eax = c.esi - 0x1u;  // 0052077E lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 00520781 add esp, 0x04
    if (c.eax >= c.ecx) {  // 00520786 jb 0x00520794
        c.eax = c.esi + 0x3u;  // 00520788 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0052078B push eax
        Push(c, c.esi);  // 0052078C push esi
        c.ecx = c.edi;  // 0052078D mov ecx, edi
        CallAt(c, 0x00015A90, 0x00520794);  // 0052078F call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00520794 mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00520796 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00520799 add eax, ebx
    Push(c, c.ecx);  // 0052079B push ecx
    c.edx = c.esp + 0x30u;  // 0052079C lea edx, [esp+0x30]
    Push(c, c.edx);  // 005207A0 push edx
    CallAt(c, R32(0x922B20u), 0x005207A7);  // 005207A1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005207A7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005207A9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005207AC mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 005207AF mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 005207B3 movss xmm0, dword ptr [esp+0x1C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005207B9 movss [esp+0x28], xmm0
    W32(c.esp + 0x20u, c.edx);  // 005207BF mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 005207C3 movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005207C9 movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.eax);  // 005207CF mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 005207D3 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB98u));  // 005207D9 addss xmm0, [0x0083EB98]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005207E1 movss [esp+0x30], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 005207E7 cvtsi2ss xmm0, ebp
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 005207EB movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x18u)));  // 005207F1 cvtsi2ss xmm0, [esp+0x18]
    W32(c.esp, c.xmm[0].u[0]);  // 005207F7 movss [esp], xmm0
    c.ecx = c.esp + 0x28u;  // 005207FC lea ecx, [esp+0x28]
    Push(c, 0x43C80000u);  // 00520800 push 0x43C80000
    Push(c, c.ecx);  // 00520805 push ecx
    CallAt(c, R32(0x922428u), 0x0052080C);  // 00520806 call [0x00922428]
    c.esp = c.esp + 0x10u;  // 0052080C add esp, 0x10
loc_0052080F:
    c.eax = R32(0x921DBCu);  // 0052080F mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x8A4u);  // 00520814 mov ecx, [eax+0x8A4]
    c.esi = c.esi + 1u;  // 0052081A inc esi
    c.edx = c.esi - 0x1u;  // 0052081B lea edx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 0052081E add ebx, 0x04
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_005206C1;  // 00520823 jl 0x005206C1
loc_00520829:
    c.eax = R32(c.eax + 0x4u);  // 00520829 mov eax, [eax+0x04]
    Push(c, c.ecx);  // 0052082C push ecx
    c.ecx = c.esp;  // 0052082D mov ecx, esp
    Push(c, 0x51F760u);  // 0052082F push 0x51F760
    Push(c, 0x0u);  // 00520834 push 0x00
    Push(c, 0x0u);  // 00520836 push 0x00
    Push(c, 0x0u);  // 00520838 push 0x00
    Push(c, 0x0u);  // 0052083A push 0x00
    W32(c.ecx, c.eax);  // 0052083C mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00520843);  // 0052083E call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00520843 add esp, 0x18
    c.edi = Pop(c);  // 00520846 pop edi
    c.esi = Pop(c);  // 00520847 pop esi
    c.ebp = Pop(c);  // 00520848 pop ebp
    c.ebx = Pop(c);  // 00520849 pop ebx
    c.esp = c.esp + 0x28u;  // 0052084A add esp, 0x28
    return Ret(c);  // 0052084D ret
}

// BroLvl_kasspass_Event7ConvoyVehicles_Stuarts (00525DC8): a piece of BroLvl_kasserine_pass_Event7ConvoyVehicles (+0x4B8); the stuart part of BroLvl_kasserine_pass_Event7ConvoyVehicles; the texts stuart; calls DynArray_Resize, ScrHandle_GetString2C28, ScriptString_Equals, ScriptString_Release, DynArray_PushBack, ScrField_Default_2F68C7A5, ScrField_ha22fa6ba, Scr_Free; the script interface's 0x922B94, 0x922928, 0x92216C; a loop
void BroLvl_kasspass_Event7ConvoyVehicles_Stuarts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00525DC8 lea esp, [esp]
loc_00525DD0:
    c.ecx = R32(c.eax + 0x968u);  // 00525DD0 mov ecx, [eax+0x968]
    c.ebp = c.eax + 0x960u;  // 00525DD6 lea ebp, [eax+0x960]
    c.eax = c.esi - 0x1u;  // 00525DDC lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00525DE1 jb 0x00525DEF
        c.eax = c.esi + 0x3u;  // 00525DE3 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00525DE6 push eax
        Push(c, c.esi);  // 00525DE7 push esi
        c.ecx = c.ebp;  // 00525DE8 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x00525DEF);  // 00525DEA call 0x00015A90
    }
    c.ecx = R32(c.ebp);  // 00525DEF mov ecx, [ebp]
    c.edx = c.esp + 0x18u;  // 00525DF2 lea edx, [esp+0x18]
    c.ecx = c.ecx + c.edi;  // 00525DF6 add ecx, edi
    Push(c, c.edx);  // 00525DF8 push edx
    CallAt(c, 0x0011A0D0, 0x00525DFE);  // 00525DF9 call 0x0011A0D0
    Push(c, 0x800940u);  // 00525DFE push 0x800940
    Push(c, c.eax);  // 00525E03 push eax
    W8(c.esp + 0x50u, uint8_t(0xBu));  // 00525E04 mov byte ptr [esp+0x50], 0x0B
    CallAt(c, 0x0011D7C0, 0x00525E0E);  // 00525E09 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00525E0E add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00525E11 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00525E15 mov bl, al
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00525E17 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x00525E21);  // 00525E1C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00525E23 jz 0x00525F2B
        c.ebp = R32(0x921DBCu);  // 00525E29 mov ebp, [0x00921DBC]
        c.eax = R32(c.ebp + 0x968u);  // 00525E2F mov eax, [ebp+0x968]
        c.ebp = c.ebp + 0x960u;  // 00525E35 add ebp, 0x960
        c.ebx = c.esi - 0x1u;  // 00525E3B lea ebx, [esi-0x01]
        if (c.ebx >= c.eax) {  // 00525E40 jb 0x00525E4E
            c.eax = c.esi + 0x3u;  // 00525E42 lea eax, [esi+0x03]
            Push(c, c.eax);  // 00525E45 push eax
            Push(c, c.esi);  // 00525E46 push esi
            c.ecx = c.ebp;  // 00525E47 mov ecx, ebp
            CallAt(c, 0x00015A90, 0x00525E4E);  // 00525E49 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 00525E4E mov eax, [ebp]
        c.ecx = R32(c.eax + c.edi * 1);  // 00525E51 mov ecx, [eax+edi*1]
        c.eax = c.eax + c.edi;  // 00525E54 add eax, edi
        Push(c, 0xF4240u);  // 00525E56 push 0xF4240
        Push(c, c.ecx);  // 00525E5B push ecx
        CallAt(c, R32(0x922B94u), 0x00525E62);  // 00525E5C call [0x00922B94]
        c.ecx = R32(0x921DBCu);  // 00525E62 mov ecx, [0x00921DBC]
        c.eax = R32(c.ecx + 0x980u);  // 00525E68 mov eax, [ecx+0x980]
        c.esp = c.esp + 0x8u;  // 00525E6E add esp, 0x08
        if (int32_t(c.eax) < int32_t(0x2u)) {  // 00525E74 jnl 0x00525EAF
            c.eax = R32(c.ecx + 0x968u);  // 00525E76 mov eax, [ecx+0x968]
            ua = c.ebx; ub = c.eax;
            c.ebp = c.ecx + 0x960u;  // 00525E7E lea ebp, [ecx+0x960]
            if (ua >= ub) {  // 00525E84 jb 0x00525E98
                c.edx = c.esi + 0x3u;  // 00525E86 lea edx, [esi+0x03]
                Push(c, c.edx);  // 00525E89 push edx
                Push(c, c.esi);  // 00525E8A push esi
                c.ecx = c.ebp;  // 00525E8B mov ecx, ebp
                CallAt(c, 0x00015A90, 0x00525E92);  // 00525E8D call 0x00015A90
                c.ecx = R32(0x921DBCu);  // 00525E92 mov ecx, [0x00921DBC]
            }
            c.eax = R32(c.ebp);  // 00525E98 mov eax, [ebp]
            c.eax = c.eax + c.edi;  // 00525E9B add eax, edi
            c.ecx = c.ecx + 0x978u;  // 00525E9D add ecx, 0x978
            Push(c, c.eax);  // 00525EA3 push eax
            CallAt(c, 0x00015B50, 0x00525EA9);  // 00525EA4 call 0x00015B50
            c.ecx = R32(0x921DBCu);  // 00525EA9 mov ecx, [0x00921DBC]
        }
        c.eax = R32(c.ecx + 0x968u);  // 00525EAF mov eax, [ecx+0x968]
        ua = c.ebx; ub = c.eax;
        c.ebp = c.ecx + 0x960u;  // 00525EB7 lea ebp, [ecx+0x960]
        if (ua >= ub) {  // 00525EBD jb 0x00525ECB
            c.eax = c.esi + 0x3u;  // 00525EBF lea eax, [esi+0x03]
            Push(c, c.eax);  // 00525EC2 push eax
            Push(c, c.esi);  // 00525EC3 push esi
            c.ecx = c.ebp;  // 00525EC4 mov ecx, ebp
            CallAt(c, 0x00015A90, 0x00525ECB);  // 00525EC6 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 00525ECB mov eax, [ebp]
        c.edx = R32(c.eax + c.edi * 1);  // 00525ECE mov edx, [eax+edi*1]
        Push(c, c.ecx);  // 00525ED1 push ecx
        c.eax = c.eax + c.edi;  // 00525ED2 add eax, edi
        c.ecx = c.esp;  // 00525ED4 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00525ED6 mov [esp+0x18], esp
        W32(c.ecx, c.edx);  // 00525EDA mov [ecx], edx
        CallAt(c, 0x00134E60, 0x00525EE1);  // 00525EDC call 0x00134E60
        c.ebp = R32(0x921DBCu);  // 00525EE1 mov ebp, [0x00921DBC]
        c.eax = R32(c.ebp + 0x968u);  // 00525EE7 mov eax, [ebp+0x968]
        c.ebp = c.ebp + 0x960u;  // 00525EED add ebp, 0x960
        c.esp = c.esp + 0x4u;  // 00525EF3 add esp, 0x04
        if (c.ebx >= c.eax) {  // 00525EF8 jb 0x00525F06
            c.eax = c.esi + 0x3u;  // 00525EFA lea eax, [esi+0x03]
            Push(c, c.eax);  // 00525EFD push eax
            Push(c, c.esi);  // 00525EFE push esi
            c.ecx = c.ebp;  // 00525EFF mov ecx, ebp
            CallAt(c, 0x00015A90, 0x00525F06);  // 00525F01 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 00525F06 mov eax, [ebp]
        c.edx = R32(c.eax + c.edi * 1);  // 00525F09 mov edx, [eax+edi*1]
        Push(c, c.ecx);  // 00525F0C push ecx
        c.eax = c.eax + c.edi;  // 00525F0D add eax, edi
        c.ecx = c.esp;  // 00525F0F mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00525F11 mov [esp+0x18], esp
        W32(c.ecx, c.edx);  // 00525F15 mov [ecx], edx
        CallAt(c, 0x00129ED0, 0x00525F1C);  // 00525F17 call 0x00129ED0
        LoadSS(c, 0, R32(0x83EBECu));  // 00525F1C movss xmm0, dword ptr [0x0083EBEC]
        c.esp = c.esp + 0x4u;  // 00525F24 add esp, 0x04
        W32(c.eax, c.xmm[0].u[0]);  // 00525F27 movss [eax], xmm0
    }
    c.eax = R32(0x921DBCu);  // 00525F2B mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x968u);  // 00525F30 mov ecx, [eax+0x968]
    c.esi = c.esi + 1u;  // 00525F36 inc esi
    c.ebx = 0u;  // 00525F37 xor ebx, ebx
    c.edi = c.edi + 0x4u;  // 00525F39 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00525F3C lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00525F41 setl bl
    c.ecx = c.ebx;  // 00525F44 mov ecx, ebx
    if (c.ecx != 0) goto loc_00525DD0;  // 00525F48 jnz 0x00525DD0
    c.edi = 0u;  // 00525F4E xor edi, edi
    c.esi = R32(c.eax + 0x4u);  // 00525F50 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 00525F53 push 0x0C
    CallAt(c, R32(0x922928u), 0x00525F5B);  // 00525F55 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00525F5B add esp, 0x04
    if (c.eax != c.edi) {  // 00525F60 jz 0x00525F74
        W32(c.eax, 0x7F5BA0u);  // 00525F62 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x522D10u);  // 00525F68 mov dword ptr [eax+0x04], 0x522D10
        W32(c.eax + 0x8u, c.esi);  // 00525F6F mov [eax+0x08], esi
        goto loc_00525F76;  // 00525F72 jmp 0x00525F76
    }
    c.eax = 0u;  // 00525F74 xor eax, eax
loc_00525F76:
    Push(c, c.edi);  // 00525F76 push edi
    Push(c, c.eax);  // 00525F77 push eax
    Push(c, c.esi);  // 00525F78 push esi
    Push(c, c.edi);  // 00525F79 push edi
    Push(c, c.edi);  // 00525F7A push edi
    Push(c, c.edi);  // 00525F7B push edi
    CallAt(c, R32(0x92216Cu), 0x00525F82);  // 00525F7C call [0x0092216C]
    c.ebx = R32(c.esp + 0x34u);  // 00525F82 mov ebx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00525F86 add esp, 0x18
    ua = c.ebx; ub = c.edi;
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 00525F8B mov byte ptr [esp+0x48], 0x00
    if (ua == ub) goto loc_00525FB7;  // 00525F90 jz 0x00525FB7
    c.eax = R32(c.esp + 0x24u);  // 00525F92 mov eax, [esp+0x24]
    c.ebp = c.ebx + c.eax * 4;  // 00525F96 lea ebp, [ebx+eax*4]
    ua = c.ebx; ub = c.ebp;
    c.esi = c.ebx;  // 00525F9B mov esi, ebx
    if (ua == ub) goto loc_00525FAE;  // 00525F9D jz 0x00525FAE
loc_00525FA0:
    c.ecx = c.esi;  // 00525FA0 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00525FA7);  // 00525FA2 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00525FA7 add esi, 0x04
    if (c.esi != c.ebp) goto loc_00525FA0;  // 00525FAC jnz 0x00525FA0
loc_00525FAE:
    Push(c, c.ebx);  // 00525FAE push ebx
    CallAt(c, 0x002F5E10, 0x00525FB4);  // 00525FAF call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00525FB4 add esp, 0x04
loc_00525FB7:
    c.ebx = R32(c.esp + 0x28u);  // 00525FB7 mov ebx, [esp+0x28]
    ua = c.ebx; ub = c.edi;
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00525FBD mov dword ptr [esp+0x48], 0xFFFFFFFF
    if (ua == ub) goto loc_00525FEB;  // 00525FC5 jz 0x00525FEB
    c.ecx = R32(c.esp + 0x30u);  // 00525FC7 mov ecx, [esp+0x30]
    c.edi = c.ebx + c.ecx * 4;  // 00525FCB lea edi, [ebx+ecx*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 00525FD0 mov esi, ebx
    if (ua == ub) goto loc_00525FE2;  // 00525FD2 jz 0x00525FE2
loc_00525FD4:
    c.ecx = c.esi;  // 00525FD4 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00525FDB);  // 00525FD6 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00525FDB add esi, 0x04
    if (c.esi != c.edi) goto loc_00525FD4;  // 00525FE0 jnz 0x00525FD4
loc_00525FE2:
    Push(c, c.ebx);  // 00525FE2 push ebx
    CallAt(c, 0x002F5E10, 0x00525FE8);  // 00525FE3 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00525FE8 add esp, 0x04
loc_00525FEB:
    c.ecx = R32(c.esp + 0x40u);  // 00525FEB mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 00525FEF pop edi
    c.esi = Pop(c);  // 00525FF0 pop esi
    c.ebp = Pop(c);  // 00525FF1 pop ebp
    W32(c.fs_base, c.ecx);  // 00525FF2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00525FF9 pop ebx
    c.esp = c.esp + 0x3Cu;  // 00525FFA add esp, 0x3C
    return Ret(c);  // 00525FFD ret
}

// BroLvl_kasspass_CopyStringBA50 (0052BA50): a string copied; calls ScriptString_Copy; an SEH frame; ret 0x4
void BroLvl_kasspass_CopyStringBA50(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052BA50 push 0xFFFFFFFF
    Push(c, 0x349108u);  // 0052BA52 push 0x349108
    c.eax = R32(c.fs_base);  // 0052BA57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052BA5D push eax
    W32(c.fs_base, c.esp);  // 0052BA5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052BA65 push ecx
    Push(c, c.esi);  // 0052BA66 push esi
    Push(c, c.edi);  // 0052BA67 push edi
    c.esi = c.ecx;  // 0052BA68 mov esi, ecx
    W32(c.esp + 0x8u, c.esi);  // 0052BA6A mov [esp+0x08], esi
    c.edi = R32(c.esp + 0x1Cu);  // 0052BA6E mov edi, [esp+0x1C]
    c.eax = R32(c.edi);  // 0052BA72 mov eax, [edi]
    W32(c.esi, c.eax);  // 0052BA74 mov [esi], eax
    c.ecx = R32(c.edi + 0x4u);  // 0052BA76 mov ecx, [edi+0x04]
    W32(c.esi + 0x4u, c.ecx);  // 0052BA79 mov [esi+0x04], ecx
    c.edx = c.edi + 0x8u;  // 0052BA7C lea edx, [edi+0x08]
    c.ecx = R32(c.edx);  // 0052BA7F mov ecx, [edx]
    c.eax = c.esi + 0x8u;  // 0052BA81 lea eax, [esi+0x08]
    W32(c.eax, c.ecx);  // 0052BA84 mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0052BA86 mov ecx, [edx+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 0052BA89 mov [eax+0x04], ecx
    c.edx = R32(c.edx + 0x8u);  // 0052BA8C mov edx, [edx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 0052BA8F mov [eax+0x08], edx
    c.eax = c.edi + 0x14u;  // 0052BA92 lea eax, [edi+0x14]
    c.edx = R32(c.eax);  // 0052BA95 mov edx, [eax]
    c.ecx = c.esi + 0x14u;  // 0052BA97 lea ecx, [esi+0x14]
    W32(c.ecx, c.edx);  // 0052BA9A mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0052BA9C mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0052BA9F mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 0052BAA2 mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 0052BAA5 mov [ecx+0x08], eax
    c.ecx = c.edi + 0x20u;  // 0052BAA8 lea ecx, [edi+0x20]
    c.eax = R32(c.ecx);  // 0052BAAB mov eax, [ecx]
    c.edx = c.esi + 0x20u;  // 0052BAAD lea edx, [esi+0x20]
    W32(c.edx, c.eax);  // 0052BAB0 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 0052BAB2 mov eax, [ecx+0x04]
    W32(c.edx + 0x4u, c.eax);  // 0052BAB5 mov [edx+0x04], eax
    c.ecx = R32(c.ecx + 0x8u);  // 0052BAB8 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0052BABB mov [edx+0x08], ecx
    c.edx = R32(c.edi + 0x2Cu);  // 0052BABE mov edx, [edi+0x2C]
    W32(c.esi + 0x2Cu, c.edx);  // 0052BAC1 mov [esi+0x2C], edx
    c.eax = R32(c.edi + 0x30u);  // 0052BAC4 mov eax, [edi+0x30]
    W32(c.esi + 0x30u, c.eax);  // 0052BAC7 mov [esi+0x30], eax
    c.ecx = R32(c.edi + 0x34u);  // 0052BACA mov ecx, [edi+0x34]
    W32(c.esi + 0x34u, c.ecx);  // 0052BACD mov [esi+0x34], ecx
    c.edx = R32(c.edi + 0x38u);  // 0052BAD0 mov edx, [edi+0x38]
    W32(c.esi + 0x38u, c.edx);  // 0052BAD3 mov [esi+0x38], edx
    c.eax = R32(c.edi + 0x3Cu);  // 0052BAD6 mov eax, [edi+0x3C]
    W32(c.esi + 0x3Cu, c.eax);  // 0052BAD9 mov [esi+0x3C], eax
    c.ecx = R32(c.edi + 0x40u);  // 0052BADC mov ecx, [edi+0x40]
    W32(c.esi + 0x40u, c.ecx);  // 0052BADF mov [esi+0x40], ecx
    c.edx = R32(c.edi + 0x44u);  // 0052BAE2 mov edx, [edi+0x44]
    W32(c.esi + 0x44u, c.edx);  // 0052BAE5 mov [esi+0x44], edx
    c.eax = R32(c.edi + 0x48u);  // 0052BAE8 mov eax, [edi+0x48]
    W32(c.esi + 0x48u, c.eax);  // 0052BAEB mov [esi+0x48], eax
    c.ecx = R32(c.edi + 0x4Cu);  // 0052BAEE mov ecx, [edi+0x4C]
    W32(c.esi + 0x4Cu, c.ecx);  // 0052BAF1 mov [esi+0x4C], ecx
    c.edx = R32(c.edi + 0x50u);  // 0052BAF4 mov edx, [edi+0x50]
    W32(c.esi + 0x50u, c.edx);  // 0052BAF7 mov [esi+0x50], edx
    c.eax = c.edi + 0x54u;  // 0052BAFA lea eax, [edi+0x54]
    c.edx = R32(c.eax);  // 0052BAFD mov edx, [eax]
    c.ecx = c.esi + 0x54u;  // 0052BAFF lea ecx, [esi+0x54]
    W32(c.ecx, c.edx);  // 0052BB02 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0052BB04 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0052BB07 mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 0052BB0A mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 0052BB0D mov [ecx+0x08], eax
    c.ecx = R32(c.edi + 0x60u);  // 0052BB10 mov ecx, [edi+0x60]
    W32(c.esi + 0x60u, c.ecx);  // 0052BB13 mov [esi+0x60], ecx
    c.edx = R32(c.edi + 0x64u);  // 0052BB16 mov edx, [edi+0x64]
    W32(c.esi + 0x64u, c.edx);  // 0052BB19 mov [esi+0x64], edx
    c.eax = R32(c.edi + 0x68u);  // 0052BB1C mov eax, [edi+0x68]
    W32(c.esi + 0x68u, c.eax);  // 0052BB1F mov [esi+0x68], eax
    c.ecx = R32(c.edi + 0x6Cu);  // 0052BB22 mov ecx, [edi+0x6C]
    W32(c.esi + 0x6Cu, c.ecx);  // 0052BB25 mov [esi+0x6C], ecx
    c.edx = R32(c.edi + 0x70u);  // 0052BB28 mov edx, [edi+0x70]
    W32(c.esi + 0x70u, c.edx);  // 0052BB2B mov [esi+0x70], edx
    c.eax = R32(c.edi + 0x74u);  // 0052BB2E mov eax, [edi+0x74]
    W32(c.esi + 0x74u, c.eax);  // 0052BB31 mov [esi+0x74], eax
    c.ecx = R32(c.edi + 0x78u);  // 0052BB34 mov ecx, [edi+0x78]
    W32(c.esi + 0x78u, c.ecx);  // 0052BB37 mov [esi+0x78], ecx
    c.edx = R32(c.edi + 0x7Cu);  // 0052BB3A mov edx, [edi+0x7C]
    W32(c.esi + 0x7Cu, c.edx);  // 0052BB3D mov [esi+0x7C], edx
    c.eax = R32(c.edi + 0x80u);  // 0052BB40 mov eax, [edi+0x80]
    c.ecx = c.edi + 0x84u;  // 0052BB46 lea ecx, [edi+0x84]
    W32(c.esi + 0x80u, c.eax);  // 0052BB4C mov [esi+0x80], eax
    Push(c, c.ecx);  // 0052BB52 push ecx
    c.ecx = c.esi + 0x84u;  // 0052BB53 lea ecx, [esi+0x84]
    CallAt(c, 0x0011D5E0, 0x0052BB5E);  // 0052BB59 call 0x0011D5E0
    c.edx = R32(c.edi + 0x88u);  // 0052BB5E mov edx, [edi+0x88]
    W32(c.esi + 0x88u, c.edx);  // 0052BB64 mov [esi+0x88], edx
    c.eax = R32(c.edi + 0x8Cu);  // 0052BB6A mov eax, [edi+0x8C]
    W32(c.esi + 0x8Cu, c.eax);  // 0052BB70 mov [esi+0x8C], eax
    c.ecx = R32(c.edi + 0x90u);  // 0052BB76 mov ecx, [edi+0x90]
    W32(c.esi + 0x90u, c.ecx);  // 0052BB7C mov [esi+0x90], ecx
    c.edx = R32(c.edi + 0x94u);  // 0052BB82 mov edx, [edi+0x94]
    W32(c.esi + 0x94u, c.edx);  // 0052BB88 mov [esi+0x94], edx
    c.eax = R32(c.edi + 0x98u);  // 0052BB8E mov eax, [edi+0x98]
    W32(c.esi + 0x98u, c.eax);  // 0052BB94 mov [esi+0x98], eax
    c.ecx = R32(c.edi + 0x9Cu);  // 0052BB9A mov ecx, [edi+0x9C]
    W32(c.esi + 0x9Cu, c.ecx);  // 0052BBA0 mov [esi+0x9C], ecx
    c.edx = R32(c.edi + 0xA0u);  // 0052BBA6 mov edx, [edi+0xA0]
    W32(c.esi + 0xA0u, c.edx);  // 0052BBAC mov [esi+0xA0], edx
    c.eax = R32(c.edi + 0xA4u);  // 0052BBB2 mov eax, [edi+0xA4]
    W32(c.esi + 0xA4u, c.eax);  // 0052BBB8 mov [esi+0xA4], eax
    c.ecx = R32(c.edi + 0xA8u);  // 0052BBBE mov ecx, [edi+0xA8]
    W32(c.esi + 0xA8u, c.ecx);  // 0052BBC4 mov [esi+0xA8], ecx
    c.edx = R32(c.edi + 0xACu);  // 0052BBCA mov edx, [edi+0xAC]
    W32(c.esi + 0xACu, c.edx);  // 0052BBD0 mov [esi+0xAC], edx
    c.eax = R32(c.edi + 0xB0u);  // 0052BBD6 mov eax, [edi+0xB0]
    W32(c.esi + 0xB0u, c.eax);  // 0052BBDC mov [esi+0xB0], eax
    c.ecx = R32(c.edi + 0xB4u);  // 0052BBE2 mov ecx, [edi+0xB4]
    W32(c.esi + 0xB4u, c.ecx);  // 0052BBE8 mov [esi+0xB4], ecx
    c.edx = R32(c.edi + 0xB8u);  // 0052BBEE mov edx, [edi+0xB8]
    c.eax = c.edi + 0xBCu;  // 0052BBF4 lea eax, [edi+0xBC]
    Push(c, c.eax);  // 0052BBFA push eax
    c.ecx = c.esi + 0xBCu;  // 0052BBFB lea ecx, [esi+0xBC]
    W32(c.esp + 0x18u, 0x0u);  // 0052BC01 mov dword ptr [esp+0x18], 0x00
    W32(c.esi + 0xB8u, c.edx);  // 0052BC09 mov [esi+0xB8], edx
    CallAt(c, 0x0011D5E0, 0x0052BC14);  // 0052BC0F call 0x0011D5E0
    c.ecx = c.edi + 0xC0u;  // 0052BC14 lea ecx, [edi+0xC0]
    Push(c, c.ecx);  // 0052BC1A push ecx
    c.ecx = c.esi + 0xC0u;  // 0052BC1B lea ecx, [esi+0xC0]
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 0052BC21 mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0052BC2B);  // 0052BC26 call 0x0011D5E0
    c.edx = c.edi + 0xC4u;  // 0052BC2B lea edx, [edi+0xC4]
    Push(c, c.edx);  // 0052BC31 push edx
    c.ecx = c.esi + 0xC4u;  // 0052BC32 lea ecx, [esi+0xC4]
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 0052BC38 mov byte ptr [esp+0x18], 0x02
    CallAt(c, 0x0011D5E0, 0x0052BC42);  // 0052BC3D call 0x0011D5E0
    c.eax = c.edi + 0xC8u;  // 0052BC42 lea eax, [edi+0xC8]
    Push(c, c.eax);  // 0052BC48 push eax
    c.ecx = c.esi + 0xC8u;  // 0052BC49 lea ecx, [esi+0xC8]
    W8(c.esp + 0x18u, uint8_t(0x3u));  // 0052BC4F mov byte ptr [esp+0x18], 0x03
    CallAt(c, 0x0011D5E0, 0x0052BC59);  // 0052BC54 call 0x0011D5E0
    c.ecx = R32(c.edi + 0xCCu);  // 0052BC59 mov ecx, [edi+0xCC]
    W32(c.esi + 0xCCu, c.ecx);  // 0052BC5F mov [esi+0xCC], ecx
    c.edx = R32(c.edi + 0xD0u);  // 0052BC65 mov edx, [edi+0xD0]
    W32(c.esi + 0xD0u, c.edx);  // 0052BC6B mov [esi+0xD0], edx
    c.eax = R32(c.edi + 0xD4u);  // 0052BC71 mov eax, [edi+0xD4]
    W32(c.esi + 0xD4u, c.eax);  // 0052BC77 mov [esi+0xD4], eax
    c.ecx = R32(c.edi + 0xD8u);  // 0052BC7D mov ecx, [edi+0xD8]
    W32(c.esi + 0xD8u, c.ecx);  // 0052BC83 mov [esi+0xD8], ecx
    c.edx = R32(c.edi + 0xDCu);  // 0052BC89 mov edx, [edi+0xDC]
    c.ecx = R32(c.esp + 0xCu);  // 0052BC8F mov ecx, [esp+0x0C]
    W32(c.esi + 0xDCu, c.edx);  // 0052BC93 mov [esi+0xDC], edx
    c.edi = Pop(c);  // 0052BC99 pop edi
    c.eax = c.esi;  // 0052BC9A mov eax, esi
    c.esi = Pop(c);  // 0052BC9C pop esi
    W32(c.fs_base, c.ecx);  // 0052BC9D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052BCA4 add esp, 0x10
    return Ret(c, 0x4);  // 0052BCA7 ret 0x04
}

// BroLvl_kasspass_Level_Ctor (00530F20): the kasserine_pass level object built: the shared level part (util_wad_Level_Ctor_PROLOGUE), its maps and name strings; calls util_wad_Level_Ctor_PROLOGUE, HashMap_Ctor_KASSPASS, HashMap_Ctor_PROLOGUE_4, ScriptString_FromRep, HashMap_Ctor_KASSPASS_52ECC0; an SEH frame
void BroLvl_kasspass_Level_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00530F20 push 0xFFFFFFFF
    Push(c, 0x3495E2u);  // 00530F22 push 0x3495E2
    c.eax = R32(c.fs_base);  // 00530F27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00530F2D push eax
    W32(c.fs_base, c.esp);  // 00530F2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00530F35 sub esp, 0x08
    Push(c, c.esi);  // 00530F38 push esi
    c.esi = c.ecx;  // 00530F39 mov esi, ecx
    Push(c, c.edi);  // 00530F3B push edi
    W32(c.esp + 0xCu, c.esi);  // 00530F3C mov [esp+0x0C], esi
    CallAt(c, 0x00465BD0, 0x00530F45);  // 00530F40 call 0x00465BD0
    W32(c.esi, 0x802298u);  // 00530F45 mov dword ptr [esi], 0x802298
    c.edi = 0u;  // 00530F4B xor edi, edi
    W32(c.esi + 0x840u, c.edi);  // 00530F4D mov [esi+0x840], edi
    W32(c.esi + 0x848u, c.edi);  // 00530F53 mov [esi+0x848], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00530F59 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x84Cu, uint8_t((c.eax & 0xFF)));  // 00530F5E mov byte ptr [esi+0x84C], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00530F64 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x84Du, uint8_t((c.ecx & 0xFF)));  // 00530F6A mov byte ptr [esi+0x84D], cl
    W32(c.esp + 0x18u, c.edi);  // 00530F70 mov [esp+0x18], edi
    W32(c.esi + 0x850u, c.edi);  // 00530F74 mov [esi+0x850], edi
    W32(c.esi + 0x854u, c.edi);  // 00530F7A mov [esi+0x854], edi
    W32(c.esi + 0x858u, c.edi);  // 00530F80 mov [esi+0x858], edi
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00530F86 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x85Cu, uint8_t((c.edx & 0xFF)));  // 00530F8C mov byte ptr [esi+0x85C], dl
    W32(c.esi + 0x860u, c.edi);  // 00530F92 mov [esi+0x860], edi
    W32(c.esi + 0x864u, c.edi);  // 00530F98 mov [esi+0x864], edi
    W32(c.esi + 0x868u, c.edi);  // 00530F9E mov [esi+0x868], edi
    W32(c.esi + 0x86Cu, c.edi);  // 00530FA4 mov [esi+0x86C], edi
    W32(c.esi + 0x870u, c.edi);  // 00530FAA mov [esi+0x870], edi
    W32(c.esi + 0x874u, c.edi);  // 00530FB0 mov [esi+0x874], edi
    W32(c.esi + 0x878u, c.edi);  // 00530FB6 mov [esi+0x878], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00530FBC mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x87Cu, uint8_t((c.eax & 0xFF)));  // 00530FC1 mov byte ptr [esi+0x87C], al
    W32(c.esi + 0x880u, c.edi);  // 00530FC7 mov [esi+0x880], edi
    W32(c.esi + 0x884u, c.edi);  // 00530FCD mov [esi+0x884], edi
    W32(c.esi + 0x888u, c.edi);  // 00530FD3 mov [esi+0x888], edi
    W32(c.esi + 0x88Cu, c.edi);  // 00530FD9 mov [esi+0x88C], edi
    W32(c.esi + 0x890u, c.edi);  // 00530FDF mov [esi+0x890], edi
    LoadSS(c, 0, R32(0x922EACu));  // 00530FE5 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x894u, c.xmm[0].u[0]);  // 00530FED movss [esi+0x894], xmm0
    W32(c.esi + 0x898u, c.edi);  // 00530FF5 mov [esi+0x898], edi
    W32(c.esi + 0x89Cu, c.edi);  // 00530FFB mov [esi+0x89C], edi
    W32(c.esi + 0x8A0u, c.edi);  // 00531001 mov [esi+0x8A0], edi
    W32(c.esi + 0x8A4u, c.edi);  // 00531007 mov [esi+0x8A4], edi
    W32(c.esi + 0x8A8u, c.edi);  // 0053100D mov [esi+0x8A8], edi
    W32(c.esi + 0x8ACu, c.edi);  // 00531013 mov [esi+0x8AC], edi
    W32(c.esi + 0x8B0u, c.edi);  // 00531019 mov [esi+0x8B0], edi
    W32(c.esi + 0x8B4u, c.edi);  // 0053101F mov [esi+0x8B4], edi
    W32(c.esi + 0x8B8u, c.edi);  // 00531025 mov [esi+0x8B8], edi
    W32(c.esi + 0x8BCu, c.edi);  // 0053102B mov [esi+0x8BC], edi
    c.ecx = R32(0x922EC0u);  // 00531031 mov ecx, [0x00922EC0]
    c.edx = c.esp + 0xBu;  // 00531037 lea edx, [esp+0x0B]
    W32(c.esi + 0x8C0u, c.ecx);  // 0053103B mov [esi+0x8C0], ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00531041 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.edx);  // 00531049 push edx
    c.eax = c.esp + 0xFu;  // 0053104A lea eax, [esp+0x0F]
    c.ecx = c.esi + 0x8C8u;  // 0053104E lea ecx, [esi+0x8C8]
    Push(c, c.eax);  // 00531054 push eax
    W8(c.esp + 0x20u, uint8_t(0x6u));  // 00531055 mov byte ptr [esp+0x20], 0x06
    W32(c.esi + 0x8C4u, c.xmm[0].u[0]);  // 0053105A movss [esi+0x8C4], xmm0
    CallAt(c, 0x0052EB30, 0x00531067);  // 00531062 call 0x0052EB30
    LoadSS(c, 0, R32(0x922EACu));  // 00531067 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x8F0u, c.xmm[0].u[0]);  // 0053106F movss [esi+0x8F0], xmm0
    c.ecx = R32(0x922EC0u);  // 00531077 mov ecx, [0x00922EC0]
    c.edx = c.esp + 0xBu;  // 0053107D lea edx, [esp+0x0B]
    Push(c, c.edx);  // 00531081 push edx
    c.eax = c.esp + 0xFu;  // 00531082 lea eax, [esp+0x0F]
    W32(c.esi + 0x8F4u, c.ecx);  // 00531086 mov [esi+0x8F4], ecx
    c.ecx = c.esi + 0x8F8u;  // 0053108C lea ecx, [esi+0x8F8]
    Push(c, c.eax);  // 00531092 push eax
    W8(c.esp + 0x20u, uint8_t(0x7u));  // 00531093 mov byte ptr [esp+0x20], 0x07
    CallAt(c, 0x0045FA30, 0x0053109D);  // 00531098 call 0x0045FA30
    c.ecx = R32(0x922EC0u);  // 0053109D mov ecx, [0x00922EC0]
    W32(c.esi + 0x920u, c.ecx);  // 005310A3 mov [esi+0x920], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005310A9 mov dl, byte ptr [0x00922ED0]
    W8(c.esp + 0x18u, uint8_t(0x8u));  // 005310AF mov byte ptr [esp+0x18], 0x08
    W8(c.esi + 0x924u, uint8_t((c.edx & 0xFF)));  // 005310B4 mov byte ptr [esi+0x924], dl
    Push(c, c.edi);  // 005310BA push edi
    c.ecx = c.esi + 0x928u;  // 005310BB lea ecx, [esi+0x928]
    CallAt(c, 0x0011D5D0, 0x005310C6);  // 005310C1 call 0x0011D5D0
    W32(c.esi + 0x92Cu, c.edi);  // 005310C6 mov [esi+0x92C], edi
    c.eax = R32(0x922EC0u);  // 005310CC mov eax, [0x00922EC0]
    c.edx = c.esp + 0xBu;  // 005310D1 lea edx, [esp+0x0B]
    W32(c.esi + 0x930u, c.eax);  // 005310D5 mov [esi+0x930], eax
    Push(c, c.edx);  // 005310DB push edx
    c.eax = c.esp + 0xFu;  // 005310DC lea eax, [esp+0x0F]
    c.ecx = c.esi + 0x934u;  // 005310E0 lea ecx, [esi+0x934]
    Push(c, c.eax);  // 005310E6 push eax
    W8(c.esp + 0x20u, uint8_t(0x9u));  // 005310E7 mov byte ptr [esp+0x20], 0x09
    CallAt(c, 0x0052ECC0, 0x005310F1);  // 005310EC call 0x0052ECC0
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005310F1 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x95Cu, uint8_t((c.ecx & 0xFF)));  // 005310F7 mov byte ptr [esi+0x95C], cl
    W32(c.esi + 0x960u, c.edi);  // 005310FD mov [esi+0x960], edi
    W32(c.esi + 0x964u, c.edi);  // 00531103 mov [esi+0x964], edi
    W32(c.esi + 0x968u, c.edi);  // 00531109 mov [esi+0x968], edi
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0053110F mov dl, byte ptr [0x00922ED0]
    Push(c, c.edi);  // 00531115 push edi
    c.ecx = c.esi + 0x970u;  // 00531116 lea ecx, [esi+0x970]
    W8(c.esp + 0x1Cu, uint8_t(0xBu));  // 0053111C mov byte ptr [esp+0x1C], 0x0B
    W8(c.esi + 0x96Cu, uint8_t((c.edx & 0xFF)));  // 00531121 mov byte ptr [esi+0x96C], dl
    CallAt(c, 0x0011D5D0, 0x0053112C);  // 00531127 call 0x0011D5D0
    W32(c.esi + 0x974u, c.edi);  // 0053112C mov [esi+0x974], edi
    W32(c.esi + 0x978u, c.edi);  // 00531132 mov [esi+0x978], edi
    W32(c.esi + 0x97Cu, c.edi);  // 00531138 mov [esi+0x97C], edi
    W32(c.esi + 0x980u, c.edi);  // 0053113E mov [esi+0x980], edi
    W32(c.esi + 0x984u, c.edi);  // 00531144 mov [esi+0x984], edi
    W32(c.esi + 0x988u, c.edi);  // 0053114A mov [esi+0x988], edi
    W32(c.esi + 0x98Cu, c.edi);  // 00531150 mov [esi+0x98C], edi
    W32(c.esi + 0x990u, c.edi);  // 00531156 mov [esi+0x990], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0053115C mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x994u, uint8_t((c.eax & 0xFF)));  // 00531161 mov byte ptr [esi+0x994], al
    W32(c.esi + 0x998u, c.edi);  // 00531167 mov [esi+0x998], edi
    c.ecx = R32(0x922EC0u);  // 0053116D mov ecx, [0x00922EC0]
    W32(c.esi + 0x99Cu, c.ecx);  // 00531173 mov [esi+0x99C], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00531179 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x9A0u, uint8_t((c.edx & 0xFF)));  // 0053117F mov byte ptr [esi+0x9A0], dl
    c.eax = R32(0x922EC0u);  // 00531185 mov eax, [0x00922EC0]
    W32(c.esi + 0x9A4u, c.eax);  // 0053118A mov [esi+0x9A4], eax
    W32(c.esi + 0x9A8u, c.edi);  // 00531190 mov [esi+0x9A8], edi
    W32(c.esi + 0x9ACu, c.edi);  // 00531196 mov [esi+0x9AC], edi
    W32(c.esi + 0x9B0u, c.edi);  // 0053119C mov [esi+0x9B0], edi
    W32(c.esi + 0x9B4u, c.edi);  // 005311A2 mov [esi+0x9B4], edi
    W32(c.esi + 0x9B8u, c.edi);  // 005311A8 mov [esi+0x9B8], edi
    W32(c.esi + 0x9BCu, c.edi);  // 005311AE mov [esi+0x9BC], edi
    W32(c.esi + 0x9C0u, c.edi);  // 005311B4 mov [esi+0x9C0], edi
    W32(c.esi + 0x9C4u, c.edi);  // 005311BA mov [esi+0x9C4], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005311C0 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x9C8u, uint8_t((c.ecx & 0xFF)));  // 005311C6 mov byte ptr [esi+0x9C8], cl
    c.edx = R32(0x922EC0u);  // 005311CC mov edx, [0x00922EC0]
    W32(c.esi + 0x9D0u, c.edx);  // 005311D2 mov [esi+0x9D0], edx
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005311D8 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x9D4u, uint8_t((c.eax & 0xFF)));  // 005311DD mov byte ptr [esi+0x9D4], al
    W32(c.esi + 0x9D8u, c.edi);  // 005311E3 mov [esi+0x9D8], edi
    W32(c.esi + 0x9DCu, c.edi);  // 005311E9 mov [esi+0x9DC], edi
    W32(c.esi + 0x9E0u, c.edi);  // 005311EF mov [esi+0x9E0], edi
    c.ecx = R32(0x922EC0u);  // 005311F5 mov ecx, [0x00922EC0]
    W32(c.esi + 0x9E4u, c.ecx);  // 005311FB mov [esi+0x9E4], ecx
    c.ecx = R32(c.esp + 0x10u);  // 00531201 mov ecx, [esp+0x10]
    W32(c.esi + 0x9E8u, c.edi);  // 00531205 mov [esi+0x9E8], edi
    c.edx = R32(0x922EC0u);  // 0053120B mov edx, [0x00922EC0]
    W32(c.esi + 0x9ECu, c.edx);  // 00531211 mov [esi+0x9EC], edx
    c.edi = Pop(c);  // 00531217 pop edi
    c.eax = c.esi;  // 00531218 mov eax, esi
    c.esi = Pop(c);  // 0053121A pop esi
    W32(c.fs_base, c.ecx);  // 0053121B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00531222 add esp, 0x14
    return Ret(c);  // 00531225 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EADE0) { decomp::BroLvl_kasserine_pass_HowitzerFire(ctx); }
DECOMP_FUNC(004EBBD0) { decomp::BroLvl_kasserine_pass_PanzerIVFakeFire(ctx); }
DECOMP_FUNC(004ECDC0) { decomp::LevelScript_kasserine_pass_AnimHandles_kasspass_e9_drones(ctx); }
DECOMP_FUNC(004ED360) { decomp::LevelScript_kasserine_pass_AnimHandle_GetSet(ctx); }
DECOMP_FUNC(004ED500) { decomp::LevelScript_kasserine_pass_AnimHandle_GetSet_Lookup(ctx); }
DECOMP_FUNC(004EECA0) { decomp::BroLvl_kasserine_pass_Event3TigerDeath(ctx); }
DECOMP_FUNC(004EF890) { decomp::BroLvl_kasserine_pass_PanzerIVTurretFlash(ctx); }
DECOMP_FUNC(004F1340) { decomp::BroLvl_kasspass_TurnToPosition(ctx); }
DECOMP_FUNC(004F3EB0) { decomp::BroLvl_kasserine_pass_SpawnDestroyMeVehicles(ctx); }
DECOMP_FUNC(004F4A10) { decomp::BroLvl_kasserine_pass_DestroyMeHalftrackDeath(ctx); }
DECOMP_FUNC(004F4BE0) { decomp::BroLvl_kasserine_pass_DestroyMeVehicleDeath(ctx); }
DECOMP_FUNC(004FB600) { decomp::BroLvl_kasspass_StartArgThreads9(ctx); }
DECOMP_FUNC(004FC430) { decomp::BroLvl_kasserine_pass_SpawnEvent2Panzers(ctx); }
DECOMP_FUNC(004FC750) { decomp::BroLvl_kasserine_pass_SpawnEvent2Stuarts(ctx); }
DECOMP_FUNC(004FCE46) { decomp::BroLvl_kasspass_SpawnEvent5Panzers_Sdkfz(ctx); }
DECOMP_FUNC(004FD4A0) { decomp::BroLvl_kasserine_pass_SaveEngineers(ctx); }
DECOMP_FUNC(004FD4EA) { decomp::BroLvl_kasserine_pass_SaveEngineers_Loop(ctx); }
DECOMP_FUNC(004FD770) { decomp::BroLvl_kasserine_pass_RestoreEngineers(ctx); }
DECOMP_FUNC(004FD7BA) { decomp::BroLvl_kasserine_pass_RestoreEngineers_Loop(ctx); }
DECOMP_FUNC(004FDA70) { decomp::BroLvl_kasserine_pass_SpawnEvent2Stuarts_2(ctx); }
DECOMP_FUNC(004FDCB0) { decomp::BroLvl_kasserine_pass_SaveRedshirts(ctx); }
DECOMP_FUNC(004FF1D0) { decomp::BroLvl_kasserine_pass_SpawnEvent2Panzer(ctx); }
DECOMP_FUNC(00501520) { decomp::BroLvl_kasspass_SaveEvent2Panzers(ctx); }
DECOMP_FUNC(00501800) { decomp::BroLvl_kasserine_pass_Event4RuinsGuys(ctx); }
DECOMP_FUNC(00502860) { decomp::BroLvl_kasspass_E4SecondMgNestGermans(ctx); }
DECOMP_FUNC(00502A60) { decomp::BroLvl_kasserine_pass_SaveEvent2Stuarts(ctx); }
DECOMP_FUNC(00502A9D) { decomp::BroLvl_kasserine_pass_SaveEvent2Stuarts_Loop(ctx); }
DECOMP_FUNC(00503080) { decomp::BroLvl_kasspass_AlliesThreads(ctx); }
DECOMP_FUNC(005039E0) { decomp::BroLvl_kasserine_pass_SaveEvent5Panzers(ctx); }
DECOMP_FUNC(005054F0) { decomp::BroLvl_kasserine_pass_SaveEvent2StuartsPos(ctx); }
DECOMP_FUNC(00505700) { decomp::BroLvl_kasserine_pass_P38CrasherGuys(ctx); }
DECOMP_FUNC(005057BD) { decomp::BroLvl_kasserine_pass_P38CrasherGuys_Loop(ctx); }
DECOMP_FUNC(00507F00) { decomp::BroLvl_kasspass_SpawnEvent8and9Redshirts(ctx); }
DECOMP_FUNC(005088F0) { decomp::BroLvl_kasspass_EndTruckLoading(ctx); }
DECOMP_FUNC(0050BFB0) { decomp::BroLvl_kasserine_pass_CanyonDust(ctx); }
DECOMP_FUNC(0050CB90) { decomp::BroLvl_kasspass_SecondFoxholeTriggerOff(ctx); }
DECOMP_FUNC(0050E460) { decomp::BroLvl_kasserine_pass_SetupSquad(ctx); }
DECOMP_FUNC(0050EFC0) { decomp::BroLvl_kasspass_EntArrayByNameCopy(ctx); }
DECOMP_FUNC(0050FFB0) { decomp::BroScr_SetWheelSmokeFxCall_KASSPASS_Allies(ctx); }
DECOMP_FUNC(00510270) { decomp::BroLvl_kasspass_AxisTankGunner(ctx); }
DECOMP_FUNC(005107F0) { decomp::BroLvl_kasserine_pass_GetToFoxholesObjective(ctx); }
DECOMP_FUNC(00510F68) { decomp::BroLvl_kasspass_Event7Convoy_Arrays(ctx); }
DECOMP_FUNC(00516400) { decomp::BroLvl_kasserine_pass_Event1StuartConvoy(ctx); }
DECOMP_FUNC(00518580) { decomp::BroLvl_kasserine_pass_SetupConvoyJeepDrones(ctx); }
DECOMP_FUNC(00518900) { decomp::BroLvl_kasserine_pass_SetupVehicleDrones(ctx); }
DECOMP_FUNC(0051B060) { decomp::BroLvl_kasserine_pass_SetupJeepDrones_1(ctx); }
DECOMP_FUNC(0051B570) { decomp::BroLvl_kasserine_pass_SetupTruckLoaderDrones(ctx); }
DECOMP_FUNC(005206A0) { decomp::BroLvl_kasspass_GoalsLoop(ctx); }
DECOMP_FUNC(00525DC8) { decomp::BroLvl_kasspass_Event7ConvoyVehicles_Stuarts(ctx); }
DECOMP_FUNC(0052BA50) { decomp::BroLvl_kasspass_CopyStringBA50(ctx); }
DECOMP_FUNC(00530F20) { decomp::BroLvl_kasspass_Level_Ctor(ctx); }
