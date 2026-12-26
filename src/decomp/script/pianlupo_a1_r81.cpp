// script / PIANLUPO mission section, agent 1 round 81: pianlupo level script functions (one per code shape; the functions of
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

// BroLvl_piano_lupo_Wait_60FB40 (0060FB40): a piece of FUN_0060fa80 (+0xC0); the texts targetname, ev6_sceneanim_node2, ev6_sceneanim_node3, ev6_sceneanim_node4, ev6_naval_goal3; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x9221CC, 0x922AC0, 0x922AB8, 0x9226F8; an SEH frame
void BroLvl_piano_lupo_Wait_60FB40(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0060FB40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0060FB46 push 0xFFFFFFFF
    Push(c, 0x353DF8u);  // 0060FB48 push 0x353DF8
    Push(c, c.eax);  // 0060FB4D push eax
    c.eax = R32(0x921F04u);  // 0060FB4E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0060FB53 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 0060FB5A sub esp, 0x68
    ua = c.eax;
    Push(c, c.ebx);  // 0060FB5F push ebx
    Push(c, c.ebp);  // 0060FB60 push ebp
    Push(c, c.esi);  // 0060FB61 push esi
    Push(c, c.edi);  // 0060FB62 push edi
    if (ua != 0) {  // 0060FB63 jz 0x0060FB6A
        c.eax = c.eax + 0x4u;  // 0060FB65 add eax, 0x04
        goto loc_0060FB6C;  // 0060FB68 jmp 0x0060FB6C
    }
    c.eax = 0u;  // 0060FB6A xor eax, eax
loc_0060FB6C:
    c.eax = R32(c.eax);  // 0060FB6C mov eax, [eax]
    Push(c, 0xD7E78ABDu);  // 0060FB6E push 0xD7E78ABD
    Push(c, c.eax);  // 0060FB73 push eax
    CallAt(c, R32(0x922188u), 0x0060FB7A);  // 0060FB74 call [0x00922188]
    Push(c, 0x41700000u);  // 0060FB7A push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0060FB84);  // 0060FB7F call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0060FB84 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0060FB87 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0060FB8C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0060FB95);  // 0060FB90 call 0x0011EB50
    Push(c, 0x80EDB8u);  // 0060FB95 push 0x80EDB8
    c.ecx = c.esp + 0x14u;  // 0060FB9A lea ecx, [esp+0x14]
    W32(c.esp + 0x84u, 0x0u);  // 0060FB9E mov dword ptr [esp+0x84], 0x00
    CallAt(c, 0x0011EB50, 0x0060FBAE);  // 0060FBA9 call 0x0011EB50
    Push(c, 0x0u);  // 0060FBAE push 0x00
    Push(c, 0x0u);  // 0060FBB0 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060FBB2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0060FBB6 push eax
    c.ecx = c.esp + 0x1Cu;  // 0060FBB7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0060FBBB push ecx
    W8(c.esp + 0x90u, uint8_t(0x1u));  // 0060FBBC mov byte ptr [esp+0x90], 0x01
    CallAt(c, R32(0x9221CCu), 0x0060FBCA);  // 0060FBC4 call [0x009221CC]
    c.ebp = c.eax;  // 0060FBCA mov ebp, eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 0060FBCC or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0060FBCF add esp, 0x10
    if (c.ebp == c.esi) {  // 0060FBD4 jnz 0x0060FBD8
        c.ebp = 0u;  // 0060FBD6 xor ebp, ebp
    }
    c.ecx = c.esp + 0x10u;  // 0060FBD8 lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 0060FBDC mov byte ptr [esp+0x80], 0x00
    CallAt(c, 0x0011D640, 0x0060FBE9);  // 0060FBE4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0060FBE9 lea ecx, [esp+0x14]
    W32(c.esp + 0x80u, c.esi);  // 0060FBED mov [esp+0x80], esi
    CallAt(c, 0x0011D640, 0x0060FBF9);  // 0060FBF4 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0060FBF9 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0060FBFE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060FC07);  // 0060FC02 call 0x0011EB50
    Push(c, 0x80EDA4u);  // 0060FC07 push 0x80EDA4
    c.ecx = c.esp + 0x18u;  // 0060FC0C lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, 0x2u);  // 0060FC10 mov dword ptr [esp+0x84], 0x02
    CallAt(c, 0x0011EB50, 0x0060FC20);  // 0060FC1B call 0x0011EB50
    Push(c, 0x0u);  // 0060FC20 push 0x00
    Push(c, 0x0u);  // 0060FC22 push 0x00
    c.edx = c.esp + 0x18u;  // 0060FC24 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0060FC28 push edx
    c.eax = c.esp + 0x20u;  // 0060FC29 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0060FC2D push eax
    W8(c.esp + 0x90u, uint8_t(0x3u));  // 0060FC2E mov byte ptr [esp+0x90], 0x03
    CallAt(c, R32(0x9221CCu), 0x0060FC3C);  // 0060FC36 call [0x009221CC]
    c.ebx = c.eax;  // 0060FC3C mov ebx, eax
    c.esp = c.esp + 0x10u;  // 0060FC3E add esp, 0x10
    if (c.ebx == c.esi) {  // 0060FC43 jnz 0x0060FC47
        c.ebx = 0u;  // 0060FC45 xor ebx, ebx
    }
    c.ecx = c.esp + 0x14u;  // 0060FC47 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 0060FC4B mov byte ptr [esp+0x80], 0x02
    CallAt(c, 0x0011D640, 0x0060FC58);  // 0060FC53 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0060FC58 lea ecx, [esp+0x10]
    W32(c.esp + 0x80u, c.esi);  // 0060FC5C mov [esp+0x80], esi
    CallAt(c, 0x0011D640, 0x0060FC68);  // 0060FC63 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0060FC68 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0060FC6D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060FC76);  // 0060FC71 call 0x0011EB50
    Push(c, 0x80ED90u);  // 0060FC76 push 0x80ED90
    c.ecx = c.esp + 0x18u;  // 0060FC7B lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, 0x4u);  // 0060FC7F mov dword ptr [esp+0x84], 0x04
    CallAt(c, 0x0011EB50, 0x0060FC8F);  // 0060FC8A call 0x0011EB50
    Push(c, 0x0u);  // 0060FC8F push 0x00
    Push(c, 0x0u);  // 0060FC91 push 0x00
    c.ecx = c.esp + 0x18u;  // 0060FC93 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0060FC97 push ecx
    c.edx = c.esp + 0x20u;  // 0060FC98 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0060FC9C push edx
    W8(c.esp + 0x90u, uint8_t(0x5u));  // 0060FC9D mov byte ptr [esp+0x90], 0x05
    CallAt(c, R32(0x9221CCu), 0x0060FCAB);  // 0060FCA5 call [0x009221CC]
    c.edi = c.eax;  // 0060FCAB mov edi, eax
    c.esp = c.esp + 0x10u;  // 0060FCAD add esp, 0x10
    if (c.edi == c.esi) {  // 0060FCB2 jnz 0x0060FCB6
        c.edi = 0u;  // 0060FCB4 xor edi, edi
    }
    c.ecx = c.esp + 0x14u;  // 0060FCB6 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t(0x4u));  // 0060FCBA mov byte ptr [esp+0x80], 0x04
    CallAt(c, 0x0011D640, 0x0060FCC7);  // 0060FCC2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0060FCC7 lea ecx, [esp+0x10]
    W32(c.esp + 0x80u, c.esi);  // 0060FCCB mov [esp+0x80], esi
    CallAt(c, 0x0011D640, 0x0060FCD7);  // 0060FCD2 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0060FCD7 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0060FCDC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060FCE5);  // 0060FCE0 call 0x0011EB50
    Push(c, 0x80E26Cu);  // 0060FCE5 push 0x80E26C
    c.ecx = c.esp + 0x18u;  // 0060FCEA lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, 0x6u);  // 0060FCEE mov dword ptr [esp+0x84], 0x06
    CallAt(c, 0x0011EB50, 0x0060FCFE);  // 0060FCF9 call 0x0011EB50
    Push(c, 0x0u);  // 0060FCFE push 0x00
    Push(c, 0x0u);  // 0060FD00 push 0x00
    c.eax = c.esp + 0x18u;  // 0060FD02 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0060FD06 push eax
    c.ecx = c.esp + 0x20u;  // 0060FD07 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0060FD0B push ecx
    W8(c.esp + 0x90u, uint8_t(0x7u));  // 0060FD0C mov byte ptr [esp+0x90], 0x07
    CallAt(c, R32(0x9221CCu), 0x0060FD1A);  // 0060FD14 call [0x009221CC]
    c.esi = c.eax;  // 0060FD1A mov esi, eax
    c.esp = c.esp + 0x10u;  // 0060FD1C add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0060FD22 jnz 0x0060FD26
        c.esi = 0u;  // 0060FD24 xor esi, esi
    }
    c.ecx = c.esp + 0x14u;  // 0060FD26 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t(0x6u));  // 0060FD2A mov byte ptr [esp+0x80], 0x06
    CallAt(c, 0x0011D640, 0x0060FD37);  // 0060FD32 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0060FD37 lea ecx, [esp+0x10]
    W32(c.esp + 0x80u, 0xFFFFFFFFu);  // 0060FD3B mov dword ptr [esp+0x80], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060FD4B);  // 0060FD46 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0060FD4B mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x938u);  // 0060FD51 mov eax, [edx+0x938]
    if (int32_t(c.eax) > 0) {  // 0060FD59 jle 0x0060FEE5
        c.eax = c.esp + 0x48u;  // 0060FD5F lea eax, [esp+0x48]
        Push(c, c.ebp);  // 0060FD63 push ebp
        Push(c, c.eax);  // 0060FD64 push eax
        CallAt(c, R32(0x922AC0u), 0x0060FD6B);  // 0060FD65 call [0x00922AC0]
        c.ecx = R32(c.eax);  // 0060FD6B mov ecx, [eax]
        W32(c.esp + 0x20u, c.ecx);  // 0060FD6D mov [esp+0x20], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060FD71 mov edx, [eax+0x04]
        W32(c.esp + 0x24u, c.edx);  // 0060FD74 mov [esp+0x24], edx
        c.eax = R32(c.eax + 0x8u);  // 0060FD78 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x5Cu;  // 0060FD7B lea ecx, [esp+0x5C]
        Push(c, c.ebp);  // 0060FD7F push ebp
        Push(c, c.ecx);  // 0060FD80 push ecx
        W32(c.esp + 0x30u, c.eax);  // 0060FD81 mov [esp+0x30], eax
        CallAt(c, R32(0x922AB8u), 0x0060FD8B);  // 0060FD85 call [0x00922AB8]
        c.edx = R32(c.eax);  // 0060FD8B mov edx, [eax]
        W32(c.esp + 0x34u, c.edx);  // 0060FD8D mov [esp+0x34], edx
        c.ecx = R32(c.eax + 0x4u);  // 0060FD91 mov ecx, [eax+0x04]
        W32(c.esp + 0x38u, c.ecx);  // 0060FD94 mov [esp+0x38], ecx
        c.edx = R32(c.eax + 0x8u);  // 0060FD98 mov edx, [eax+0x08]
        Push(c, 0x1u);  // 0060FD9B push 0x01
        W32(c.esp + 0x40u, c.edx);  // 0060FD9D mov [esp+0x40], edx
        c.edx = R32(0x921F04u);  // 0060FDA1 mov edx, [0x00921F04]
        c.eax = c.esp + 0x2Cu;  // 0060FDA7 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0060FDAB push eax
        c.eax = R32(c.edx + 0x880u);  // 0060FDAC mov eax, [edx+0x880]
        c.ecx = c.esp + 0x3Cu;  // 0060FDB2 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0060FDB6 push ecx
        Push(c, c.eax);  // 0060FDB7 push eax
        CallAt(c, R32(0x9226F8u), 0x0060FDBE);  // 0060FDB8 call [0x009226F8]
        c.ecx = c.esp + 0x74u;  // 0060FDBE lea ecx, [esp+0x74]
        Push(c, c.ebx);  // 0060FDC2 push ebx
        Push(c, c.ecx);  // 0060FDC3 push ecx
        CallAt(c, R32(0x922AC0u), 0x0060FDCA);  // 0060FDC4 call [0x00922AC0]
        c.edx = R32(c.eax);  // 0060FDCA mov edx, [eax]
        W32(c.esp + 0x4Cu, c.edx);  // 0060FDCC mov [esp+0x4C], edx
        c.ecx = R32(c.eax + 0x4u);  // 0060FDD0 mov ecx, [eax+0x04]
        W32(c.esp + 0x50u, c.ecx);  // 0060FDD3 mov [esp+0x50], ecx
        c.edx = R32(c.eax + 0x8u);  // 0060FDD7 mov edx, [eax+0x08]
        c.eax = c.esp + 0x70u;  // 0060FDDA lea eax, [esp+0x70]
        Push(c, c.ebx);  // 0060FDDE push ebx
        Push(c, c.eax);  // 0060FDDF push eax
        W32(c.esp + 0x5Cu, c.edx);  // 0060FDE0 mov [esp+0x5C], edx
        CallAt(c, R32(0x922AB8u), 0x0060FDEA);  // 0060FDE4 call [0x00922AB8]
        c.ecx = R32(c.eax);  // 0060FDEA mov ecx, [eax]
        W32(c.esp + 0x48u, c.ecx);  // 0060FDEC mov [esp+0x48], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060FDF0 mov edx, [eax+0x04]
        W32(c.esp + 0x4Cu, c.edx);  // 0060FDF3 mov [esp+0x4C], edx
        c.eax = R32(c.eax + 0x8u);  // 0060FDF7 mov eax, [eax+0x08]
        Push(c, 0x1u);  // 0060FDFA push 0x01
        W32(c.esp + 0x54u, c.eax);  // 0060FDFC mov [esp+0x54], eax
        c.eax = R32(0x921F04u);  // 0060FE00 mov eax, [0x00921F04]
        c.ecx = c.esp + 0x58u;  // 0060FE05 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0060FE09 push ecx
        c.ecx = R32(c.eax + 0x854u);  // 0060FE0A mov ecx, [eax+0x854]
        c.edx = c.esp + 0x50u;  // 0060FE10 lea edx, [esp+0x50]
        Push(c, c.edx);  // 0060FE14 push edx
        Push(c, c.ecx);  // 0060FE15 push ecx
        CallAt(c, R32(0x9226F8u), 0x0060FE1C);  // 0060FE16 call [0x009226F8]
        c.esp = c.esp + 0x40u;  // 0060FE1C add esp, 0x40
        c.edx = c.esp + 0x54u;  // 0060FE1F lea edx, [esp+0x54]
        Push(c, c.edi);  // 0060FE23 push edi
        Push(c, c.edx);  // 0060FE24 push edx
        CallAt(c, R32(0x922AC0u), 0x0060FE2B);  // 0060FE25 call [0x00922AC0]
        c.ecx = R32(c.eax);  // 0060FE2B mov ecx, [eax]
        W32(c.esp + 0x2Cu, c.ecx);  // 0060FE2D mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060FE31 mov edx, [eax+0x04]
        W32(c.esp + 0x30u, c.edx);  // 0060FE34 mov [esp+0x30], edx
        c.eax = R32(c.eax + 0x8u);  // 0060FE38 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x50u;  // 0060FE3B lea ecx, [esp+0x50]
        Push(c, c.edi);  // 0060FE3F push edi
        Push(c, c.ecx);  // 0060FE40 push ecx
        W32(c.esp + 0x3Cu, c.eax);  // 0060FE41 mov [esp+0x3C], eax
        CallAt(c, R32(0x922AB8u), 0x0060FE4B);  // 0060FE45 call [0x00922AB8]
        c.edx = R32(c.eax);  // 0060FE4B mov edx, [eax]
        W32(c.esp + 0x28u, c.edx);  // 0060FE4D mov [esp+0x28], edx
        c.ecx = R32(c.eax + 0x4u);  // 0060FE51 mov ecx, [eax+0x04]
        W32(c.esp + 0x2Cu, c.ecx);  // 0060FE54 mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x8u);  // 0060FE58 mov edx, [eax+0x08]
        W32(c.esp + 0x30u, c.edx);  // 0060FE5B mov [esp+0x30], edx
        Push(c, 0x1u);  // 0060FE5F push 0x01
        c.eax = c.esp + 0x38u;  // 0060FE61 lea eax, [esp+0x38]
        c.edx = R32(0x921F04u);  // 0060FE65 mov edx, [0x00921F04]
        Push(c, c.eax);  // 0060FE6B push eax
        c.eax = R32(c.edx + 0x960u);  // 0060FE6C mov eax, [edx+0x960]
        c.ecx = c.esp + 0x30u;  // 0060FE72 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0060FE76 push ecx
        Push(c, c.eax);  // 0060FE77 push eax
        CallAt(c, R32(0x9226F8u), 0x0060FE7E);  // 0060FE78 call [0x009226F8]
        c.ecx = c.esp + 0x80u;  // 0060FE7E lea ecx, [esp+0x80]
        Push(c, c.esi);  // 0060FE85 push esi
        Push(c, c.ecx);  // 0060FE86 push ecx
        CallAt(c, R32(0x922AC0u), 0x0060FE8D);  // 0060FE87 call [0x00922AC0]
        c.edx = R32(c.eax);  // 0060FE8D mov edx, [eax]
        W32(c.esp + 0x58u, c.edx);  // 0060FE8F mov [esp+0x58], edx
        c.ecx = R32(c.eax + 0x4u);  // 0060FE93 mov ecx, [eax+0x04]
        W32(c.esp + 0x5Cu, c.ecx);  // 0060FE96 mov [esp+0x5C], ecx
        c.edx = R32(c.eax + 0x8u);  // 0060FE9A mov edx, [eax+0x08]
        c.eax = c.esp + 0x94u;  // 0060FE9D lea eax, [esp+0x94]
        Push(c, c.esi);  // 0060FEA4 push esi
        Push(c, c.eax);  // 0060FEA5 push eax
        W32(c.esp + 0x68u, c.edx);  // 0060FEA6 mov [esp+0x68], edx
        CallAt(c, R32(0x922AB8u), 0x0060FEB0);  // 0060FEAA call [0x00922AB8]
        c.ecx = R32(c.eax);  // 0060FEB0 mov ecx, [eax]
        W32(c.esp + 0x6Cu, c.ecx);  // 0060FEB2 mov [esp+0x6C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060FEB6 mov edx, [eax+0x04]
        W32(c.esp + 0x70u, c.edx);  // 0060FEB9 mov [esp+0x70], edx
        c.eax = R32(c.eax + 0x8u);  // 0060FEBD mov eax, [eax+0x08]
        Push(c, 0x1u);  // 0060FEC0 push 0x01
        W32(c.esp + 0x78u, c.eax);  // 0060FEC2 mov [esp+0x78], eax
        c.eax = R32(0x921F04u);  // 0060FEC6 mov eax, [0x00921F04]
        c.ecx = c.esp + 0x64u;  // 0060FECB lea ecx, [esp+0x64]
        Push(c, c.ecx);  // 0060FECF push ecx
        c.ecx = R32(c.eax + 0x95Cu);  // 0060FED0 mov ecx, [eax+0x95C]
        c.edx = c.esp + 0x74u;  // 0060FED6 lea edx, [esp+0x74]
        Push(c, c.edx);  // 0060FEDA push edx
        Push(c, c.ecx);  // 0060FEDB push ecx
        CallAt(c, R32(0x9226F8u), 0x0060FEE2);  // 0060FEDC call [0x009226F8]
        c.esp = c.esp + 0x40u;  // 0060FEE2 add esp, 0x40
    }
    c.ecx = R32(c.esp + 0x78u);  // 0060FEE5 mov ecx, [esp+0x78]
    c.edi = Pop(c);  // 0060FEE9 pop edi
    c.esi = Pop(c);  // 0060FEEA pop esi
    c.ebp = Pop(c);  // 0060FEEB pop ebp
    W32(c.fs_base, c.ecx);  // 0060FEEC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0060FEF3 pop ebx
    c.esp = c.esp + 0x74u;  // 0060FEF4 add esp, 0x74
    return Ret(c);  // 0060FEF7 ret
}

// BroLvl_piano_lupo_Ev6BazookaMan_WaitNotify_610D20 (00610D20): the texts ev6_baz_man, finished spawning, get_crunk, forceShoot, v_m13_d1, vehicle_explode, PIA_E06L17_DEN_GetOnThatM, PIA_E07L02_HAW_IWantABase, targetname, ev6_baz_hax, goal; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_WaitTill, BroScr_ForceShoot; the script interface's 0x9221C4, 0x922520, 0x922DF4, 0x922D0C, 0x922C5C, 0x92255C, 0x922188, 0x922B20, 0x922B90, 0x922558, 0x922548, 0x9221DC, 0x9221A4, 0x92220C, 0x9221CC, 0x922688, 0x922540; an SEH frame
void BroLvl_piano_lupo_Ev6BazookaMan_WaitNotify_610D20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00610D20 push 0xFFFFFFFF
    Push(c, 0x353EF6u);  // 00610D22 push 0x353EF6
    c.eax = R32(c.fs_base);  // 00610D27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00610D2D push eax
    W32(c.fs_base, c.esp);  // 00610D2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00610D35 sub esp, 0x30
    Push(c, c.ebx);  // 00610D38 push ebx
    Push(c, c.ebp);  // 00610D39 push ebp
    Push(c, c.esi);  // 00610D3A push esi
    Push(c, c.edi);  // 00610D3B push edi
    Push(c, 0x80EF3Cu);  // 00610D3C push 0x80EF3C
    c.ecx = c.esp + 0x14u;  // 00610D41 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00610D4A);  // 00610D45 call 0x0011EB50
    Push(c, 0x0u);  // 00610D4A push 0x00
    Push(c, 0x0u);  // 00610D4C push 0x00
    Push(c, 0x0u);  // 00610D4E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00610D50 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00610D54 push 0xD786B4C
    Push(c, c.eax);  // 00610D59 push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 00610D5A mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00610D68);  // 00610D62 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00610D68 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00610D6B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00610D6E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00610D72 mov esi, eax
    W32(c.esp + 0x48u, c.ebp);  // 00610D74 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x00610D7D);  // 00610D78 call 0x0011D640
    Push(c, 0x0u);  // 00610D7D push 0x00
    Push(c, c.esi);  // 00610D7F push esi
    CallAt(c, R32(0x922520u), 0x00610D86);  // 00610D80 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00610D86 add esp, 0x08
    Push(c, 0x7F6000u);  // 00610D89 push 0x7F6000
    Push(c, c.ecx);  // 00610D8E push ecx
    c.edi = c.eax;  // 00610D8F mov edi, eax
    c.eax = c.esp;  // 00610D91 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00610D93 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 00610D97 mov [eax], edi
    CallAt(c, 0x0011E750, 0x00610D9E);  // 00610D99 call 0x0011E750
    Push(c, 0x40800000u);  // 00610D9E push 0x40800000
    Push(c, c.edi);  // 00610DA3 push edi
    CallAt(c, R32(0x922DF4u), 0x00610DAA);  // 00610DA4 call [0x00922DF4]
    Push(c, 0x461C4000u);  // 00610DAA push 0x461C4000
    Push(c, c.edi);  // 00610DAF push edi
    CallAt(c, R32(0x922D0Cu), 0x00610DB6);  // 00610DB0 call [0x00922D0C]
    Push(c, 0x0u);  // 00610DB6 push 0x00
    Push(c, c.edi);  // 00610DB8 push edi
    CallAt(c, R32(0x922C5Cu), 0x00610DBF);  // 00610DB9 call [0x00922C5C]
    Push(c, 0x0u);  // 00610DBF push 0x00
    Push(c, c.edi);  // 00610DC1 push edi
    CallAt(c, R32(0x92255Cu), 0x00610DC8);  // 00610DC2 call [0x0092255C]
    Push(c, 0x6730AE8u);  // 00610DC8 push 0x6730AE8
    Push(c, c.edi);  // 00610DCD push edi
    CallAt(c, R32(0x922188u), 0x00610DD4);  // 00610DCE call [0x00922188]
    c.eax = R32(0x921F04u);  // 00610DD4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 00610DD9 add esp, 0x30
    if (c.eax != 0) {  // 00610DDE jz 0x00610DE5
        c.ecx = c.eax + 0x4u;  // 00610DE0 lea ecx, [eax+0x04]
        goto loc_00610DE7;  // 00610DE3 jmp 0x00610DE7
    }
    c.ecx = 0u;  // 00610DE5 xor ecx, ecx
loc_00610DE7:
    c.eax = 0x9F61AE4Bu;  // 00610DE7 mov eax, 0x9F61AE4B
    Push(c, c.eax);  // 00610DEC push eax
    Push(c, c.ecx);  // 00610DED push ecx
    c.ecx = R32(c.ecx);  // 00610DEE mov ecx, [ecx]
    c.eax = c.esp;  // 00610DF0 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00610DF2 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00610DF6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00610DFD);  // 00610DF8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00610DFD add esp, 0x08
    Push(c, 0x80EF30u);  // 00610E00 push 0x80EF30
    c.ecx = c.esp + 0x14u;  // 00610E05 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00610E0E);  // 00610E09 call 0x0011EB50
    Push(c, 0x0u);  // 00610E0E push 0x00
    Push(c, 0x0u);  // 00610E10 push 0x00
    Push(c, 0x0u);  // 00610E12 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00610E14 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00610E18 push 0xD786B4C
    Push(c, c.edx);  // 00610E1D push edx
    W32(c.esp + 0x5Cu, 0x1u);  // 00610E1E mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00610E2C);  // 00610E26 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00610E2C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00610E2F lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00610E33 mov esi, eax
    W32(c.esp + 0x48u, c.ebp);  // 00610E35 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x00610E3E);  // 00610E39 call 0x0011D640
    c.eax = 0x1u;  // 00610E3E mov eax, 0x01
    Push(c, c.eax);  // 00610E43 push eax
    Push(c, c.ecx);  // 00610E44 push ecx
    c.eax = c.esp;  // 00610E45 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00610E47 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00610E4B mov [eax], esi
    c.eax = 0x1u;  // 00610E4D mov eax, 0x01
    Push(c, c.eax);  // 00610E52 push eax
    Push(c, c.ecx);  // 00610E53 push ecx
    c.ecx = c.esp;  // 00610E54 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00610E56 mov [esp+0x30], esp
    Push(c, 0x7F63F0u);  // 00610E5A push 0x7F63F0
    CallAt(c, 0x0011EB50, 0x00610E64);  // 00610E5F call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00610E64 movss xmm0, dword ptr [0x0083EC9C]
    c.eax = c.esp + 0x44u;  // 00610E6C lea eax, [esp+0x44]
    Push(c, c.esi);  // 00610E70 push esi
    Push(c, c.eax);  // 00610E71 push eax
    W32(c.esp + 0x60u, 0x2u);  // 00610E72 mov dword ptr [esp+0x60], 0x02
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00610E7A movss [esp+0x28], xmm0
    CallAt(c, R32(0x922B20u), 0x00610E86);  // 00610E80 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00610E86 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00610E88 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00610E8B mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.ecx);  // 00610E8E mov [esp+0x40], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00610E92 mov ecx, [esp+0x28]
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 00610E96 movss xmm2, dword ptr [esp+0x40]
    c.esp = c.esp + 0x8u;  // 00610E9C add esp, 0x08
    Push(c, c.ecx);  // 00610E9F push ecx
    W32(c.esp + 0x40u, c.edx);  // 00610EA0 mov [esp+0x40], edx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 00610EA4 movss xmm1, dword ptr [esp+0x40]
    W32(c.esp + 0x44u, c.eax);  // 00610EAA mov [esp+0x44], eax
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00610EAE movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 00610EB4 addss xmm0, [0x007E5BF0]
    c.esp = c.esp - 0xCu;  // 00610EBC sub esp, 0x0C
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00610EBF movss [esp+0x48], xmm2
    c.eax = R32(c.esp + 0x48u);  // 00610EC5 mov eax, [esp+0x48]
    c.edx = c.esp;  // 00610EC9 mov edx, esp
    W32(c.edx, c.eax);  // 00610ECB mov [edx], eax
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00610ECD movss [esp+0x4C], xmm1
    c.ecx = R32(c.esp + 0x4Cu);  // 00610ED3 mov ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00610ED7 push ecx
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00610ED8 movss [esp+0x54], xmm0
    c.eax = R32(c.esp + 0x54u);  // 00610EDE mov eax, [esp+0x54]
    W32(c.edx + 0x4u, c.ecx);  // 00610EE2 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 00610EE5 mov [edx+0x08], eax
    c.eax = c.esp;  // 00610EE8 mov eax, esp
    c.ecx = c.esp + 0x48u;  // 00610EEA lea ecx, [esp+0x48]
    W32(c.esp + 0x44u, c.esp);  // 00610EEE mov [esp+0x44], esp
    Push(c, c.ecx);  // 00610EF2 push ecx
    W32(c.eax, c.edi);  // 00610EF3 mov [eax], edi
    W32(c.esp + 0x70u, c.ebp);  // 00610EF5 mov [esp+0x70], ebp
    CallAt(c, 0x001D5410, 0x00610EFE);  // 00610EF9 call 0x001D5410
    c.xmm[0] = X86Xmm{};  // 00610EFE xorps xmm0, xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00610F01 movss [esp+0x50], xmm0
    c.edx = R32(c.esp + 0x78u);  // 00610F07 mov edx, [esp+0x78]
    Push(c, c.edx);  // 00610F0B push edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00610F0C movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00610F12 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922B90u), 0x00610F1E);  // 00610F18 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 00610F1E add eax, 0x64
    W32(c.esp + 0x3Cu, c.eax);  // 00610F21 mov [esp+0x3C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00610F25 fild [esp+0x3C]
    c.eax = c.esp + 0x54u;  // 00610F29 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00610F2D push eax
    FstpF(c, c.esp + 0x40u);  // 00610F2E fstp [esp+0x40]
    c.ecx = R32(c.esp + 0x40u);  // 00610F32 mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 00610F36 push ecx
    Push(c, c.esi);  // 00610F37 push esi
    CallAt(c, R32(0x922558u), 0x00610F3E);  // 00610F38 call [0x00922558]
    c.esp = c.esp + 0x38u;  // 00610F3E add esp, 0x38
    Push(c, 0x7FDA48u);  // 00610F41 push 0x7FDA48
    c.ecx = c.esp + 0x14u;  // 00610F46 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00610F4F);  // 00610F4A call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00610F4F mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x844u);  // 00610F55 mov eax, [edx+0x844]
    Push(c, c.eax);  // 00610F5B push eax
    c.eax = c.esp + 0x14u;  // 00610F5C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00610F60 push eax
    Push(c, c.esi);  // 00610F61 push esi
    W32(c.esp + 0x54u, 0x3u);  // 00610F62 mov dword ptr [esp+0x54], 0x03
    CallAt(c, R32(0x922548u), 0x00610F70);  // 00610F6A call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00610F70 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00610F73 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.ebp);  // 00610F77 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x00610F80);  // 00610F7B call 0x0011D640
    Push(c, 0x7F4E40u);  // 00610F80 push 0x7F4E40
    c.ecx = c.esp + 0x14u;  // 00610F85 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00610F8E);  // 00610F89 call 0x0011EB50
    Push(c, 0x0u);  // 00610F8E push 0x00
    Push(c, 0x0u);  // 00610F90 push 0x00
    Push(c, 0x0u);  // 00610F92 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00610F94 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00610F98 push ecx
    Push(c, c.esi);  // 00610F99 push esi
    W32(c.esp + 0x5Cu, 0x4u);  // 00610F9A mov dword ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x9221DCu), 0x00610FA8);  // 00610FA2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00610FA8 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00610FAB lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.ebp);  // 00610FAF mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x00610FB8);  // 00610FB3 call 0x0011D640
    Push(c, 0x201E84Fu);  // 00610FB8 push 0x201E84F
    Push(c, c.esi);  // 00610FBD push esi
    CallAt(c, R32(0x9221A4u), 0x00610FC4);  // 00610FBE call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00610FC4 add esp, 0x08
    Push(c, 0x80EF14u);  // 00610FC7 push 0x80EF14
    c.ecx = c.esp + 0x14u;  // 00610FCC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00610FD5);  // 00610FD0 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00610FD5 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 00610FDB mov eax, [edx+0x880]
    Push(c, 0x0u);  // 00610FE1 push 0x00
    Push(c, 0x87C3B29Fu);  // 00610FE3 push 0x87C3B29F
    c.ecx = c.esp + 0x18u;  // 00610FE8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00610FEC push ecx
    Push(c, c.eax);  // 00610FED push eax
    W32(c.esp + 0x58u, 0x5u);  // 00610FEE mov dword ptr [esp+0x58], 0x05
    CallAt(c, R32(0x92220Cu), 0x00610FFC);  // 00610FF6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00610FFC add esp, 0x10
    ua = c.eax; ub = c.ebp;
    c.ecx = c.esp + 0x10u;  // 00611001 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00611005 setnz bl
    W32(c.esp + 0x48u, c.ebp);  // 00611008 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x00611011);  // 0061100C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00611013 jz 0x00611038
        c.edx = R32(0x921F04u);  // 00611015 mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 0061101B mov eax, 0x87C3B29F
        Push(c, c.eax);  // 00611020 push eax
        Push(c, c.ecx);  // 00611021 push ecx
        c.ecx = R32(c.edx + 0x880u);  // 00611022 mov ecx, [edx+0x880]
        c.eax = c.esp;  // 00611028 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0061102A mov [esp+0x28], esp
        W32(c.eax, c.ecx);  // 0061102E mov [eax], ecx
        CallAt(c, 0x0011E570, 0x00611035);  // 00611030 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00611035 add esp, 0x08
    }
    Push(c, 0x80EEF8u);  // 00611038 push 0x80EEF8
    c.ecx = c.esp + 0x14u;  // 0061103D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00611046);  // 00611041 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00611046 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0061104C mov eax, [edx+0x880]
    Push(c, 0x0u);  // 00611052 push 0x00
    Push(c, 0x0u);  // 00611054 push 0x00
    c.ecx = c.esp + 0x18u;  // 00611056 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0061105A push ecx
    Push(c, c.eax);  // 0061105B push eax
    W32(c.esp + 0x58u, 0x6u);  // 0061105C mov dword ptr [esp+0x58], 0x06
    CallAt(c, R32(0x92220Cu), 0x0061106A);  // 00611064 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0061106A add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0061106D lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.ebp);  // 00611071 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x0061107A);  // 00611075 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0061107A push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0061107F lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00611088);  // 00611083 call 0x0011EB50
    c.ebx = 0x7u;  // 00611088 mov ebx, 0x07
    Push(c, 0x80EEECu);  // 0061108D push 0x80EEEC
    c.ecx = c.esp + 0x1Cu;  // 00611092 lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, c.ebx);  // 00611096 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x0061109F);  // 0061109A call 0x0011EB50
    Push(c, 0x0u);  // 0061109F push 0x00
    Push(c, 0x0u);  // 006110A1 push 0x00
    c.edx = c.esp + 0x24u;  // 006110A3 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006110A7 push edx
    c.eax = c.esp + 0x24u;  // 006110A8 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006110AC push eax
    W8(c.esp + 0x58u, uint8_t(0x8u));  // 006110AD mov byte ptr [esp+0x58], 0x08
    CallAt(c, R32(0x9221CCu), 0x006110B8);  // 006110B2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006110B8 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x14u, c.eax);  // 006110BD mov [esp+0x14], eax
    if (ua == ub) {  // 006110C1 jnz 0x006110CB
        W32(c.esp + 0x14u, 0x0u);  // 006110C3 mov dword ptr [esp+0x14], 0x00
    }
    c.ecx = c.esp + 0x14u;  // 006110CB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006110CF push ecx
    Push(c, c.edi);  // 006110D0 push edi
    CallAt(c, R32(0x922688u), 0x006110D7);  // 006110D1 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006110D7 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006110DA lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 006110DE mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x006110E7);  // 006110E2 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006110E7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.ebp);  // 006110EB mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x006110F4);  // 006110EF call 0x0011D640
    Push(c, 0x83AD18u);  // 006110F4 push 0x83AD18
    Push(c, c.ecx);  // 006110F9 push ecx
    c.eax = c.esp;  // 006110FA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006110FC mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 00611100 mov [eax], edi
    CallAt(c, 0x0011E750, 0x00611107);  // 00611102 call 0x0011E750
    Push(c, c.edi);  // 00611107 push edi
    CallAt(c, R32(0x922540u), 0x0061110E);  // 00611108 call [0x00922540]
    c.ecx = R32(c.esp + 0x4Cu);  // 0061110E mov ecx, [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 00611112 add esp, 0x0C
    c.edi = Pop(c);  // 00611115 pop edi
    c.esi = Pop(c);  // 00611116 pop esi
    c.ebp = Pop(c);  // 00611117 pop ebp
    W32(c.fs_base, c.ecx);  // 00611118 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061111F pop ebx
    c.esp = c.esp + 0x3Cu;  // 00611120 add esp, 0x3C
    return Ret(c);  // 00611123 ret
}

// BroLvl_piano_lupo_Ev8DoorOpenGoals_WaitTill_615C90 (00615C90): a piece of BroLvl_piano_lupo_Ev8DoorOpenGoals (+0x8C0); the texts ev8_hole1, ev8_hole2, artillery_dirt, ev8_wall1, ev8_wall2; calls ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2B48, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitTill; the script interface's 0x9221C4, 0x922568, 0x922564, 0x922574, 0x9221DC, 0x922B20, 0x922444, 0x922794; an SEH frame
void BroLvl_piano_lupo_Ev8DoorOpenGoals_WaitTill_615C90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00615C90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00615C96 push 0xFFFFFFFF
    Push(c, 0x3543E2u);  // 00615C98 push 0x3543E2
    Push(c, c.eax);  // 00615C9D push eax
    c.eax = R32(c.esp + 0x14u);  // 00615C9E mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 00615CA2 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00615CA9 sub esp, 0x3C
    Push(c, c.ebx);  // 00615CAC push ebx
    Push(c, c.esi);  // 00615CAD push esi
    c.esi = 0x1u;  // 00615CAE mov esi, 0x01
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 00615CB5 push edi
    c.ecx = c.esp + 0xCu;  // 00615CB6 lea ecx, [esp+0x0C]
    if (ua == ub) {  // 00615CBA jnz 0x00615CEF
        c.eax = R32(0x921F04u);  // 00615CBC mov eax, [0x00921F04]
        Push(c, 0x80F60Cu);  // 00615CC1 push 0x80F60C
        W32(c.eax + 0x938u, 0x0u);  // 00615CC6 mov dword ptr [eax+0x938], 0x00
        CallAt(c, 0x0011EB50, 0x00615CD5);  // 00615CD0 call 0x0011EB50
        Push(c, 0x0u);  // 00615CD5 push 0x00
        Push(c, 0x0u);  // 00615CD7 push 0x00
        Push(c, 0x0u);  // 00615CD9 push 0x00
        Push(c, 0xD786B4Cu);  // 00615CDB push 0xD786B4C
        c.ecx = c.esp + 0x1Cu;  // 00615CE0 lea ecx, [esp+0x1C]
        W32(c.esp + 0x60u, 0x0u);  // 00615CE4 mov dword ptr [esp+0x60], 0x00
        Push(c, c.ecx);  // 00615CEC push ecx
        goto loc_00615D1D;  // 00615CED jmp 0x00615D1D
    }
    c.edx = R32(0x921F04u);  // 00615CEF mov edx, [0x00921F04]
    Push(c, 0x80F600u);  // 00615CF5 push 0x80F600
    W32(c.edx + 0x85Cu, 0x0u);  // 00615CFA mov dword ptr [edx+0x85C], 0x00
    CallAt(c, 0x0011EB50, 0x00615D09);  // 00615D04 call 0x0011EB50
    Push(c, 0x0u);  // 00615D09 push 0x00
    Push(c, 0x0u);  // 00615D0B push 0x00
    Push(c, 0x0u);  // 00615D0D push 0x00
    Push(c, 0xD786B4Cu);  // 00615D0F push 0xD786B4C
    c.eax = c.esp + 0x1Cu;  // 00615D14 lea eax, [esp+0x1C]
    W32(c.esp + 0x60u, c.esi);  // 00615D18 mov [esp+0x60], esi
    Push(c, c.eax);  // 00615D1C push eax
loc_00615D1D:
    CallAt(c, R32(0x9221C4u), 0x00615D23);  // 00615D1D call [0x009221C4]
    Push(c, c.eax);  // 00615D23 push eax
    CallAt(c, R32(0x922568u), 0x00615D2A);  // 00615D24 call [0x00922568]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00615D2A or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x24u;  // 00615D2D lea ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 00615D31 add esp, 0x18
    W32(c.esp + 0x50u, c.esi);  // 00615D34 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00615D3D);  // 00615D38 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00615D3D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00615D41 push ecx
    c.ecx = c.esp + 0x5Cu;  // 00615D42 lea ecx, [esp+0x5C]
    CallAt(c, 0x00119E50, 0x00615D4B);  // 00615D46 call 0x00119E50
    Push(c, 0x0u);  // 00615D4B push 0x00
    Push(c, 0x0u);  // 00615D4D push 0x00
    Push(c, 0x0u);  // 00615D4F push 0x00
    Push(c, 0xD786B4Cu);  // 00615D51 push 0xD786B4C
    Push(c, c.eax);  // 00615D56 push eax
    W32(c.esp + 0x64u, 0x2u);  // 00615D57 mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221C4u), 0x00615D65);  // 00615D5F call [0x009221C4]
    c.ebx = c.eax;  // 00615D65 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 00615D67 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00615D6A lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.ebx);  // 00615D6E mov [esp+0x14], ebx
    W32(c.esp + 0x50u, c.esi);  // 00615D72 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00615D7B);  // 00615D76 call 0x0011D640
    Push(c, c.ebx);  // 00615D7B push ebx
    CallAt(c, 0x0011DB20, 0x00615D81);  // 00615D7C call 0x0011DB20
    c.edi = c.eax;  // 00615D81 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00615D83 add esp, 0x04
    if (c.edi == 0) {  // 00615D88 jnz 0x00615D8F
        c.edi = 0x922E94u;  // 00615D8A mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 00615D8F push 0x9D222D1
    c.ecx = c.edi;  // 00615D94 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00615D9B);  // 00615D96 call 0x0011DB70
    if (c.eax == 0) {  // 00615D9D jnz 0x00615DB1
        c.eax = R32(0x922EC0u);  // 00615D9F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00615DA4 push eax
        Push(c, 0x9D222D1u);  // 00615DA5 push 0x9D222D1
        c.ecx = c.edi;  // 00615DAA mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00615DB1);  // 00615DAC call 0x0011EA10
    }
    c.edi = R32(c.esp + 0x5Cu);  // 00615DB1 mov edi, [esp+0x5C]
    ua = c.edi; ub = 0x1u;
    W32(c.eax, 0x0u);  // 00615DB8 mov dword ptr [eax], 0x00
    if (ua != ub) goto loc_00615EDA;  // 00615DBE jnz 0x00615EDA
    c.eax = R32(0x921F04u);  // 00615DC4 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00615DCB jz 0x00615DD2
        c.ecx = c.eax + 0x4u;  // 00615DCD lea ecx, [eax+0x04]
        goto loc_00615DD4;  // 00615DD0 jmp 0x00615DD4
    }
    c.ecx = 0u;  // 00615DD2 xor ecx, ecx
loc_00615DD4:
    c.edx = R32(c.ecx);  // 00615DD4 mov edx, [ecx]
    c.eax = 0x8C36767Fu;  // 00615DD6 mov eax, 0x8C36767F
    Push(c, c.eax);  // 00615DDB push eax
    Push(c, c.ecx);  // 00615DDC push ecx
    c.eax = c.esp;  // 00615DDD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00615DDF mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00615DE3 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00615DEA);  // 00615DE5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00615DEA add esp, 0x08
    Push(c, 0x80F60Cu);  // 00615DED push 0x80F60C
    c.ecx = c.esp + 0x10u;  // 00615DF2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00615DFB);  // 00615DF6 call 0x0011EB50
    Push(c, 0x0u);  // 00615DFB push 0x00
    Push(c, 0x0u);  // 00615DFD push 0x00
    Push(c, 0x0u);  // 00615DFF push 0x00
    c.eax = c.esp + 0x18u;  // 00615E01 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00615E05 push 0xD786B4C
    Push(c, c.eax);  // 00615E0A push eax
    W32(c.esp + 0x64u, 0x3u);  // 00615E0B mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x00615E19);  // 00615E13 call [0x009221C4]
    Push(c, c.eax);  // 00615E19 push eax
    CallAt(c, R32(0x922564u), 0x00615E20);  // 00615E1A call [0x00922564]
    c.esp = c.esp + 0x18u;  // 00615E20 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 00615E23 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 00615E27 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00615E30);  // 00615E2B call 0x0011D640
    Push(c, 0x80F60Cu);  // 00615E30 push 0x80F60C
    c.ecx = c.esp + 0x10u;  // 00615E35 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00615E3E);  // 00615E39 call 0x0011EB50
    Push(c, 0x0u);  // 00615E3E push 0x00
    Push(c, 0x0u);  // 00615E40 push 0x00
    Push(c, 0x0u);  // 00615E42 push 0x00
    c.ecx = c.esp + 0x18u;  // 00615E44 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00615E48 push 0xD786B4C
    Push(c, c.ecx);  // 00615E4D push ecx
    W32(c.esp + 0x64u, 0x4u);  // 00615E4E mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221C4u), 0x00615E5C);  // 00615E56 call [0x009221C4]
    Push(c, c.eax);  // 00615E5C push eax
    CallAt(c, R32(0x922574u), 0x00615E63);  // 00615E5D call [0x00922574]
    c.esp = c.esp + 0x18u;  // 00615E63 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 00615E66 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 00615E6A mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00615E73);  // 00615E6E call 0x0011D640
    Push(c, 0x7F7C7Cu);  // 00615E73 push 0x7F7C7C
    c.ecx = c.esp + 0x14u;  // 00615E78 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00615E81);  // 00615E7C call 0x0011EB50
    c.ebx = 0x5u;  // 00615E81 mov ebx, 0x05
    Push(c, 0x80F5F4u);  // 00615E86 push 0x80F5F4
    c.ecx = c.esp + 0x10u;  // 00615E8B lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebx);  // 00615E8F mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x00615E98);  // 00615E93 call 0x0011EB50
    Push(c, 0x0u);  // 00615E98 push 0x00
    Push(c, 0x0u);  // 00615E9A push 0x00
    Push(c, 0x0u);  // 00615E9C push 0x00
    c.edx = c.esp + 0x18u;  // 00615E9E lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00615EA2 push 0xD786B4C
    Push(c, c.edx);  // 00615EA7 push edx
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 00615EA8 mov byte ptr [esp+0x64], 0x06
    CallAt(c, R32(0x9221C4u), 0x00615EB3);  // 00615EAD call [0x009221C4]
    Push(c, 0x0u);  // 00615EB3 push 0x00
    Push(c, 0x0u);  // 00615EB5 push 0x00
    Push(c, 0x0u);  // 00615EB7 push 0x00
    c.ecx = c.esp + 0x30u;  // 00615EB9 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00615EBD push ecx
    Push(c, c.eax);  // 00615EBE push eax
    CallAt(c, R32(0x9221DCu), 0x00615EC5);  // 00615EBF call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 00615EC5 add esp, 0x28
    c.ecx = c.esp + 0xCu;  // 00615EC8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00615ECC mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00615ED5);  // 00615ED0 call 0x0011D640
    goto loc_00615FF4;  // 00615ED5 jmp 0x00615FF4
loc_00615EDA:
    if (c.edi != 0x2u) goto loc_00616009;  // 00615EDD jnz 0x00616009
    c.eax = R32(0x921F04u);  // 00615EE3 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00615EEA jz 0x00615EF1
        c.ecx = c.eax + 0x4u;  // 00615EEC lea ecx, [eax+0x04]
        goto loc_00615EF3;  // 00615EEF jmp 0x00615EF3
    }
    c.ecx = 0u;  // 00615EF1 xor ecx, ecx
loc_00615EF3:
    c.edx = R32(c.ecx);  // 00615EF3 mov edx, [ecx]
    c.eax = 0x8C36757Fu;  // 00615EF5 mov eax, 0x8C36757F
    Push(c, c.eax);  // 00615EFA push eax
    Push(c, c.ecx);  // 00615EFB push ecx
    c.eax = c.esp;  // 00615EFC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00615EFE mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00615F02 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00615F09);  // 00615F04 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00615F09 add esp, 0x08
    Push(c, 0x80F600u);  // 00615F0C push 0x80F600
    c.ecx = c.esp + 0x14u;  // 00615F11 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00615F1A);  // 00615F15 call 0x0011EB50
    Push(c, 0x0u);  // 00615F1A push 0x00
    Push(c, 0x0u);  // 00615F1C push 0x00
    Push(c, 0x0u);  // 00615F1E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00615F20 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00615F24 push 0xD786B4C
    Push(c, c.eax);  // 00615F29 push eax
    W32(c.esp + 0x64u, 0x7u);  // 00615F2A mov dword ptr [esp+0x64], 0x07
    CallAt(c, R32(0x9221C4u), 0x00615F38);  // 00615F32 call [0x009221C4]
    Push(c, c.eax);  // 00615F38 push eax
    CallAt(c, R32(0x922564u), 0x00615F3F);  // 00615F39 call [0x00922564]
    c.esp = c.esp + 0x18u;  // 00615F3F add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00615F42 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00615F46 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00615F4F);  // 00615F4A call 0x0011D640
    Push(c, 0x7F7C7Cu);  // 00615F4F push 0x7F7C7C
    c.ecx = c.esp + 0x10u;  // 00615F54 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00615F5D);  // 00615F58 call 0x0011EB50
    c.ebx = 0x8u;  // 00615F5D mov ebx, 0x08
    Push(c, 0x80F5E8u);  // 00615F62 push 0x80F5E8
    c.ecx = c.esp + 0x14u;  // 00615F67 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 00615F6B mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x00615F74);  // 00615F6F call 0x0011EB50
    Push(c, 0x0u);  // 00615F74 push 0x00
    Push(c, 0x0u);  // 00615F76 push 0x00
    Push(c, 0x0u);  // 00615F78 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00615F7A lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00615F7E push 0xD786B4C
    Push(c, c.ecx);  // 00615F83 push ecx
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 00615F84 mov byte ptr [esp+0x64], 0x09
    CallAt(c, R32(0x9221C4u), 0x00615F8F);  // 00615F89 call [0x009221C4]
    Push(c, 0x0u);  // 00615F8F push 0x00
    Push(c, 0x0u);  // 00615F91 push 0x00
    Push(c, 0x0u);  // 00615F93 push 0x00
    c.edx = c.esp + 0x2Cu;  // 00615F95 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00615F99 push edx
    Push(c, c.eax);  // 00615F9A push eax
    CallAt(c, R32(0x9221DCu), 0x00615FA1);  // 00615F9B call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 00615FA1 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 00615FA4 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00615FA8 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00615FB1);  // 00615FAC call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00615FB1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 00615FB5 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00615FBE);  // 00615FB9 call 0x0011D640
    Push(c, 0x80F600u);  // 00615FBE push 0x80F600
    c.ecx = c.esp + 0x14u;  // 00615FC3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00615FCC);  // 00615FC7 call 0x0011EB50
    Push(c, 0x0u);  // 00615FCC push 0x00
    Push(c, 0x0u);  // 00615FCE push 0x00
    Push(c, 0x0u);  // 00615FD0 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00615FD2 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00615FD6 push 0xD786B4C
    Push(c, c.eax);  // 00615FDB push eax
    W32(c.esp + 0x64u, 0xAu);  // 00615FDC mov dword ptr [esp+0x64], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00615FEA);  // 00615FE4 call [0x009221C4]
    Push(c, c.eax);  // 00615FEA push eax
    CallAt(c, R32(0x922574u), 0x00615FF1);  // 00615FEB call [0x00922574]
    c.esp = c.esp + 0x18u;  // 00615FF1 add esp, 0x18
loc_00615FF4:
    c.ecx = c.esp + 0x10u;  // 00615FF4 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00615FF8 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00616001);  // 00615FFC call 0x0011D640
    c.ebx = R32(c.esp + 0x14u);  // 00616001 mov ebx, [esp+0x14]
    c.edi = R32(c.esp + 0x5Cu);  // 00616005 mov edi, [esp+0x5C]
loc_00616009:
    c.ecx = c.esp + 0x30u;  // 00616009 lea ecx, [esp+0x30]
    Push(c, c.ebx);  // 0061600D push ebx
    Push(c, c.ecx);  // 0061600E push ecx
    CallAt(c, R32(0x922B20u), 0x00616015);  // 0061600F call [0x00922B20]
    c.edx = R32(c.eax);  // 00616015 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 00616017 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061601B mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0061601E mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 00616022 mov edx, [eax+0x08]
    Push(c, 0x44FA0000u);  // 00616025 push 0x44FA0000
    c.eax = c.esp + 0x24u;  // 0061602A lea eax, [esp+0x24]
    Push(c, c.eax);  // 0061602E push eax
    Push(c, 0x40000000u);  // 0061602F push 0x40000000
    Push(c, 0x3EB33333u);  // 00616034 push 0x3EB33333
    W32(c.esp + 0x38u, c.edx);  // 00616039 mov [esp+0x38], edx
    CallAt(c, R32(0x922444u), 0x00616043);  // 0061603D call [0x00922444]
    Push(c, c.ebx);  // 00616043 push ebx
    CallAt(c, 0x0011DB20, 0x00616049);  // 00616044 call 0x0011DB20
    c.esi = c.eax;  // 00616049 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 0061604B add esp, 0x1C
    if (c.esi == 0) {  // 00616050 jnz 0x00616057
        c.esi = 0x922E94u;  // 00616052 mov esi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 00616057 push 0x9D222D1
    c.ecx = c.esi;  // 0061605C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00616063);  // 0061605E call 0x0011DB70
    if (c.eax == 0) {  // 00616065 jnz 0x00616079
        c.eax = R32(0x922EC0u);  // 00616067 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0061606C push eax
        Push(c, 0x9D222D1u);  // 0061606D push 0x9D222D1
        c.ecx = c.esi;  // 00616072 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00616079);  // 00616074 call 0x0011EA10
    }
    W32(c.eax, R32(c.eax) + 1u);  // 00616079 inc [eax]
    c.eax = 0x1u;  // 0061607B mov eax, 0x01
    if (c.edi == c.eax) {  // 00616082 jnz 0x00616092
        c.ecx = R32(0x921F04u);  // 00616084 mov ecx, [0x00921F04]
        W32(c.ecx + 0x938u, c.eax);  // 0061608A mov [ecx+0x938], eax
        goto loc_006160A3;  // 00616090 jmp 0x006160A3
    }
    if (c.edi != 0x2u) goto loc_006160A3;  // 00616095 jnz 0x006160A3
    c.edx = R32(0x921F04u);  // 00616097 mov edx, [0x00921F04]
    W32(c.edx + 0x85Cu, c.eax);  // 0061609D mov [edx+0x85C], eax
loc_006160A3:
    Push(c, c.ebx);  // 006160A3 push ebx
    CallAt(c, R32(0x922574u), 0x006160AA);  // 006160A4 call [0x00922574]
    c.eax = c.esp + 0x40u;  // 006160AA lea eax, [esp+0x40]
    Push(c, c.ebx);  // 006160AE push ebx
    Push(c, c.eax);  // 006160AF push eax
    CallAt(c, R32(0x922B20u), 0x006160B6);  // 006160B0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006160B6 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006160B8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006160BB mov eax, [eax+0x08]
    Push(c, 0x3DCCCCCDu);  // 006160BE push 0x3DCCCCCD
    W32(c.esp + 0x28u, c.ecx);  // 006160C3 mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006160C7 movss xmm0, dword ptr [esp+0x28]
    Push(c, 0x3DCCCCCDu);  // 006160CD push 0x3DCCCCCD
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006160D2 movss [esp+0x38], xmm0
    W32(c.esp + 0x30u, c.edx);  // 006160D8 mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 006160DC movss xmm0, dword ptr [esp+0x30]
    Push(c, 0x3DCCCCCDu);  // 006160E2 push 0x3DCCCCCD
    c.ecx = c.esp + 0x3Cu;  // 006160E7 lea ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006160EB movss [esp+0x40], xmm0
    W32(c.esp + 0x38u, c.eax);  // 006160F1 mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006160F5 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x80E5ECu);  // 006160FB subss xmm0, [0x0080E5EC]
    Push(c, c.ecx);  // 00616103 push ecx
    Push(c, c.ebx);  // 00616104 push ebx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00616105 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922794u), 0x00616111);  // 0061610B call [0x00922794]
    c.ecx = R32(c.esp + 0x68u);  // 00616111 mov ecx, [esp+0x68]
    c.esp = c.esp + 0x20u;  // 00616115 add esp, 0x20
    c.edi = Pop(c);  // 00616118 pop edi
    c.esi = Pop(c);  // 00616119 pop esi
    W32(c.fs_base, c.ecx);  // 0061611A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00616121 pop ebx
    c.esp = c.esp + 0x48u;  // 00616122 add esp, 0x48
    return Ret(c);  // 00616125 ret
}

// BroLvl_piano_lupo__event5_bazooka_guy_WaitNotify_61FB50 (0061FB50): the texts ev5_bazooka_guy_trig, piano_lupo::event5_bazooka_guy, ev5_bazooka_guy, finished spawning, goal, ev5_live_tank_hax, forceShoot, blow up tank, ev5_tank_dead, targetname, ev5_end_tank_node; calls ScriptString_FromText, Scr_HashName, ScriptString_Release, ScrWait_NotifyName, BroScr_ForceShoot; the script interface's 0x9221C4, 0x9221C0, 0x922520, 0x922DF4, 0x922D0C, 0x922C5C, 0x92255C, 0x922188, 0x922B20, 0x9221A4, 0x9221CC, 0x922688, 0x922540, 0x922928, 0x92216C; an SEH frame
void BroLvl_piano_lupo__event5_bazooka_guy_WaitNotify_61FB50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0061FB50 push 0xFFFFFFFF
    Push(c, 0x354D62u);  // 0061FB52 push 0x354D62
    c.eax = R32(c.fs_base);  // 0061FB57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061FB5D push eax
    W32(c.fs_base, c.esp);  // 0061FB5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0061FB65 sub esp, 0x2C
    Push(c, c.ebp);  // 0061FB68 push ebp
    Push(c, c.esi);  // 0061FB69 push esi
    Push(c, c.edi);  // 0061FB6A push edi
    Push(c, 0x8103D4u);  // 0061FB6B push 0x8103D4
    c.ecx = c.esp + 0x10u;  // 0061FB70 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0061FB79);  // 0061FB74 call 0x0011EB50
    Push(c, 0x0u);  // 0061FB79 push 0x00
    Push(c, 0x0u);  // 0061FB7B push 0x00
    Push(c, 0x0u);  // 0061FB7D push 0x00
    c.eax = c.esp + 0x18u;  // 0061FB7F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0061FB83 push 0xD786B4C
    Push(c, c.eax);  // 0061FB88 push eax
    W32(c.esp + 0x54u, 0x0u);  // 0061FB89 mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9221C4u), 0x0061FB97);  // 0061FB91 call [0x009221C4]
    c.ecx = c.esp + 0x28u;  // 0061FB97 lea ecx, [esp+0x28]
    Push(c, 0x8103B4u);  // 0061FB9B push 0x8103B4
    Push(c, c.ecx);  // 0061FBA0 push ecx
    c.esi = c.eax;  // 0061FBA1 mov esi, eax
    CallAt(c, 0x0011D890, 0x0061FBA8);  // 0061FBA3 call 0x0011D890
    c.eax = R32(c.eax);  // 0061FBA8 mov eax, [eax]
    Push(c, c.eax);  // 0061FBAA push eax
    Push(c, 0xE2A210CFu);  // 0061FBAB push 0xE2A210CF
    Push(c, c.esi);  // 0061FBB0 push esi
    CallAt(c, R32(0x9221C0u), 0x0061FBB7);  // 0061FBB1 call [0x009221C0]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0061FBB7 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 0061FBBA add esp, 0x28
    c.ecx = c.esp + 0xCu;  // 0061FBBD lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebp);  // 0061FBC1 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0061FBCA);  // 0061FBC5 call 0x0011D640
    Push(c, 0x8103A4u);  // 0061FBCA push 0x8103A4
    c.ecx = c.esp + 0x10u;  // 0061FBCF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0061FBD8);  // 0061FBD3 call 0x0011EB50
    Push(c, 0x0u);  // 0061FBD8 push 0x00
    Push(c, 0x0u);  // 0061FBDA push 0x00
    Push(c, 0x0u);  // 0061FBDC push 0x00
    c.edx = c.esp + 0x18u;  // 0061FBDE lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0061FBE2 push 0xD786B4C
    Push(c, c.edx);  // 0061FBE7 push edx
    W32(c.esp + 0x54u, 0x1u);  // 0061FBE8 mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221C4u), 0x0061FBF6);  // 0061FBF0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061FBF6 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0061FBF9 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0061FBFD mov esi, eax
    W32(c.esp + 0x40u, c.ebp);  // 0061FBFF mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0061FC08);  // 0061FC03 call 0x0011D640
    Push(c, 0x0u);  // 0061FC08 push 0x00
    Push(c, c.esi);  // 0061FC0A push esi
    CallAt(c, R32(0x922520u), 0x0061FC11);  // 0061FC0B call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0061FC11 add esp, 0x08
    Push(c, 0x7F6000u);  // 0061FC14 push 0x7F6000
    Push(c, c.ecx);  // 0061FC19 push ecx
    c.esi = c.eax;  // 0061FC1A mov esi, eax
    c.eax = c.esp;  // 0061FC1C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061FC1E mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061FC22 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0061FC29);  // 0061FC24 call 0x0011E750
    Push(c, 0x40800000u);  // 0061FC29 push 0x40800000
    Push(c, c.esi);  // 0061FC2E push esi
    CallAt(c, R32(0x922DF4u), 0x0061FC35);  // 0061FC2F call [0x00922DF4]
    Push(c, 0x461C4000u);  // 0061FC35 push 0x461C4000
    Push(c, c.esi);  // 0061FC3A push esi
    CallAt(c, R32(0x922D0Cu), 0x0061FC41);  // 0061FC3B call [0x00922D0C]
    Push(c, 0x0u);  // 0061FC41 push 0x00
    Push(c, c.esi);  // 0061FC43 push esi
    CallAt(c, R32(0x922C5Cu), 0x0061FC4A);  // 0061FC44 call [0x00922C5C]
    Push(c, 0x0u);  // 0061FC4A push 0x00
    Push(c, c.esi);  // 0061FC4C push esi
    CallAt(c, R32(0x92255Cu), 0x0061FC53);  // 0061FC4D call [0x0092255C]
    Push(c, 0x6730AE8u);  // 0061FC53 push 0x6730AE8
    Push(c, c.esi);  // 0061FC58 push esi
    CallAt(c, R32(0x922188u), 0x0061FC5F);  // 0061FC59 call [0x00922188]
    c.esp = c.esp + 0x30u;  // 0061FC5F add esp, 0x30
    Push(c, 0x83AD18u);  // 0061FC62 push 0x83AD18
    Push(c, c.ecx);  // 0061FC67 push ecx
    c.eax = c.esp;  // 0061FC68 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061FC6A mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061FC6E mov [eax], esi
    CallAt(c, 0x0011E750, 0x0061FC75);  // 0061FC70 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0061FC75 add esp, 0x08
    Push(c, 0x810390u);  // 0061FC78 push 0x810390
    c.ecx = c.esp + 0x10u;  // 0061FC7D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0061FC86);  // 0061FC81 call 0x0011EB50
    Push(c, 0x0u);  // 0061FC86 push 0x00
    Push(c, 0x0u);  // 0061FC88 push 0x00
    Push(c, 0x0u);  // 0061FC8A push 0x00
    c.eax = c.esp + 0x18u;  // 0061FC8C lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0061FC90 push 0xD786B4C
    Push(c, c.eax);  // 0061FC95 push eax
    W32(c.esp + 0x54u, 0x2u);  // 0061FC96 mov dword ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221C4u), 0x0061FCA4);  // 0061FC9E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061FCA4 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0061FCA7 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0061FCAB mov edi, eax
    W32(c.esp + 0x40u, c.ebp);  // 0061FCAD mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0061FCB6);  // 0061FCB1 call 0x0011D640
    c.eax = 0x1u;  // 0061FCB6 mov eax, 0x01
    Push(c, c.eax);  // 0061FCBB push eax
    Push(c, c.ecx);  // 0061FCBC push ecx
    c.eax = c.esp;  // 0061FCBD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061FCBF mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0061FCC3 mov [eax], edi
    c.eax = 0x1u;  // 0061FCC5 mov eax, 0x01
    Push(c, c.eax);  // 0061FCCA push eax
    Push(c, c.ecx);  // 0061FCCB push ecx
    c.ecx = c.esp;  // 0061FCCC mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0061FCCE mov [esp+0x20], esp
    Push(c, 0x7F63F0u);  // 0061FCD2 push 0x7F63F0
    CallAt(c, 0x0011EB50, 0x0061FCDC);  // 0061FCD7 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0061FCDC movss xmm0, dword ptr [0x0083EC9C]
    c.ecx = c.esp + 0x3Cu;  // 0061FCE4 lea ecx, [esp+0x3C]
    Push(c, c.edi);  // 0061FCE8 push edi
    Push(c, c.ecx);  // 0061FCE9 push ecx
    W32(c.esp + 0x58u, 0x3u);  // 0061FCEA mov dword ptr [esp+0x58], 0x03
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0061FCF2 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922B20u), 0x0061FCFE);  // 0061FCF8 call [0x00922B20]
    c.edx = R32(c.eax);  // 0061FCFE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0061FD00 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0061FD03 mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 0061FD07 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 0061FD0A mov eax, [esp+0x2C]
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 0061FD0E movss xmm2, dword ptr [esp+0x38]
    c.esp = c.esp + 0x8u;  // 0061FD14 add esp, 0x08
    Push(c, c.eax);  // 0061FD17 push eax
    W32(c.esp + 0x38u, c.ecx);  // 0061FD18 mov [esp+0x38], ecx
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0061FD1C movss xmm1, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 0061FD22 mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0061FD26 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 0061FD2C addss xmm0, [0x007E5BF0]
    c.esp = c.esp - 0xCu;  // 0061FD34 sub esp, 0x0C
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0061FD37 movss [esp+0x40], xmm2
    c.edx = R32(c.esp + 0x40u);  // 0061FD3D mov edx, [esp+0x40]
    c.ecx = c.esp;  // 0061FD41 mov ecx, esp
    W32(c.ecx, c.edx);  // 0061FD43 mov [ecx], edx
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0061FD45 movss [esp+0x44], xmm1
    c.eax = R32(c.esp + 0x44u);  // 0061FD4B mov eax, [esp+0x44]
    W32(c.ecx + 0x4u, c.eax);  // 0061FD4F mov [ecx+0x04], eax
    Push(c, c.ecx);  // 0061FD52 push ecx
    c.eax = c.esp;  // 0061FD53 mov eax, esp
    W32(c.eax, c.esi);  // 0061FD55 mov [eax], esi
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0061FD57 movss [esp+0x4C], xmm0
    c.edx = R32(c.esp + 0x4Cu);  // 0061FD5D mov edx, [esp+0x4C]
    c.eax = c.esp + 0x40u;  // 0061FD61 lea eax, [esp+0x40]
    W32(c.esp + 0x38u, c.esp);  // 0061FD65 mov [esp+0x38], esp
    Push(c, c.eax);  // 0061FD69 push eax
    W32(c.ecx + 0x8u, c.edx);  // 0061FD6A mov [ecx+0x08], edx
    W32(c.esp + 0x68u, c.ebp);  // 0061FD6D mov [esp+0x68], ebp
    CallAt(c, 0x001D5410, 0x0061FD76);  // 0061FD71 call 0x001D5410
    c.eax = R32(0x921F04u);  // 0061FD76 mov eax, [0x00921F04]
    c.esp = c.esp + 0x28u;  // 0061FD7B add esp, 0x28
    if (c.eax != 0) {  // 0061FD80 jz 0x0061FD87
        c.edi = c.eax + 0x4u;  // 0061FD82 lea edi, [eax+0x04]
        goto loc_0061FD89;  // 0061FD85 jmp 0x0061FD89
    }
    c.edi = 0u;  // 0061FD87 xor edi, edi
loc_0061FD89:
    c.ecx = c.esp + 0x14u;  // 0061FD89 lea ecx, [esp+0x14]
    Push(c, 0x810380u);  // 0061FD8D push 0x810380
    Push(c, c.ecx);  // 0061FD92 push ecx
    CallAt(c, 0x0011D890, 0x0061FD98);  // 0061FD93 call 0x0011D890
    c.eax = R32(c.eax);  // 0061FD98 mov eax, [eax]
    c.ecx = R32(c.edi);  // 0061FD9A mov ecx, [edi]
    Push(c, c.eax);  // 0061FD9C push eax
    Push(c, c.ecx);  // 0061FD9D push ecx
    CallAt(c, R32(0x9221A4u), 0x0061FDA4);  // 0061FD9E call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0061FDA4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0061FDA9 add esp, 0x10
    if (c.eax != 0) {  // 0061FDAE jz 0x0061FDB5
        c.ecx = c.eax + 0x4u;  // 0061FDB0 lea ecx, [eax+0x04]
        goto loc_0061FDB7;  // 0061FDB3 jmp 0x0061FDB7
    }
    c.ecx = 0u;  // 0061FDB5 xor ecx, ecx
loc_0061FDB7:
    c.edx = R32(c.ecx);  // 0061FDB7 mov edx, [ecx]
    Push(c, 0x80EB58u);  // 0061FDB9 push 0x80EB58
    Push(c, c.ecx);  // 0061FDBE push ecx
    c.eax = c.esp;  // 0061FDBF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061FDC1 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0061FDC5 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0061FDCC);  // 0061FDC7 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0061FDCC add esp, 0x08
    Push(c, 0x82DDA8u);  // 0061FDCF push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0061FDD4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061FDDD);  // 0061FDD8 call 0x0011EB50
    Push(c, 0x80EB44u);  // 0061FDDD push 0x80EB44
    c.ecx = c.esp + 0x14u;  // 0061FDE2 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, 0x4u);  // 0061FDE6 mov dword ptr [esp+0x44], 0x04
    CallAt(c, 0x0011EB50, 0x0061FDF3);  // 0061FDEE call 0x0011EB50
    Push(c, 0x0u);  // 0061FDF3 push 0x00
    Push(c, 0x0u);  // 0061FDF5 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0061FDF7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0061FDFB push eax
    c.ecx = c.esp + 0x1Cu;  // 0061FDFC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0061FE00 push ecx
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 0061FE01 mov byte ptr [esp+0x50], 0x05
    CallAt(c, R32(0x9221CCu), 0x0061FE0C);  // 0061FE06 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061FE0C add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0xCu, c.eax);  // 0061FE11 mov [esp+0x0C], eax
    if (ua == ub) {  // 0061FE15 jnz 0x0061FE1F
        W32(c.esp + 0xCu, 0x0u);  // 0061FE17 mov dword ptr [esp+0x0C], 0x00
    }
    c.edx = c.esp + 0xCu;  // 0061FE1F lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0061FE23 push edx
    Push(c, c.esi);  // 0061FE24 push esi
    CallAt(c, R32(0x922688u), 0x0061FE2B);  // 0061FE25 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0061FE2B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0061FE2E lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 0061FE32 mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x0061FE3C);  // 0061FE37 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0061FE3C lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.ebp);  // 0061FE40 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0061FE49);  // 0061FE44 call 0x0011D640
    Push(c, 0x83AD18u);  // 0061FE49 push 0x83AD18
    Push(c, c.ecx);  // 0061FE4E push ecx
    c.eax = c.esp;  // 0061FE4F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061FE51 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061FE55 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0061FE5C);  // 0061FE57 call 0x0011E750
    Push(c, c.esi);  // 0061FE5C push esi
    CallAt(c, R32(0x922540u), 0x0061FE63);  // 0061FE5D call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0061FE63 add esp, 0x0C
    Push(c, 0x8103D4u);  // 0061FE66 push 0x8103D4
    c.ecx = c.esp + 0x1Cu;  // 0061FE6B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0061FE74);  // 0061FE6F call 0x0011EB50
    Push(c, 0x0u);  // 0061FE74 push 0x00
    Push(c, 0x0u);  // 0061FE76 push 0x00
    Push(c, 0x0u);  // 0061FE78 push 0x00
    c.eax = c.esp + 0x24u;  // 0061FE7A lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0061FE7E push 0xD786B4C
    Push(c, c.eax);  // 0061FE83 push eax
    W32(c.esp + 0x54u, 0x6u);  // 0061FE84 mov dword ptr [esp+0x54], 0x06
    CallAt(c, R32(0x9221C4u), 0x0061FE92);  // 0061FE8C call [0x009221C4]
    Push(c, 0xCu);  // 0061FE92 push 0x0C
    c.esi = c.eax;  // 0061FE94 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0061FE9C);  // 0061FE96 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0061FE9C add esp, 0x18
    if (c.eax != 0) {  // 0061FEA1 jz 0x0061FEB5
        W32(c.eax, 0x7F5BA0u);  // 0061FEA3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0061FEA9 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 0061FEB0 mov [eax+0x08], esi
        goto loc_0061FEB7;  // 0061FEB3 jmp 0x0061FEB7
    }
    c.eax = 0u;  // 0061FEB5 xor eax, eax
loc_0061FEB7:
    Push(c, 0x0u);  // 0061FEB7 push 0x00
    Push(c, c.eax);  // 0061FEB9 push eax
    Push(c, c.esi);  // 0061FEBA push esi
    Push(c, 0x0u);  // 0061FEBB push 0x00
    Push(c, 0x0u);  // 0061FEBD push 0x00
    Push(c, 0x0u);  // 0061FEBF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061FEC7);  // 0061FEC1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0061FEC7 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0061FECA lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.ebp);  // 0061FECE mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0061FED7);  // 0061FED2 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 0061FED7 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0061FEDB pop edi
    c.esi = Pop(c);  // 0061FEDC pop esi
    W32(c.fs_base, c.ecx);  // 0061FEDD mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0061FEE4 pop ebp
    c.esp = c.esp + 0x38u;  // 0061FEE5 add esp, 0x38
    return Ret(c);  // 0061FEE8 ret
}

// BroLvl_piano_lupo_TankMg34Turret_WaitTill_6256E0 (006256E0): the texts mg34_german_tank, misc_turret, axis, v_gunturret, tag_gunhull; calls ScriptString_FromText, ScrNative_GetField2F68C7A5, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrField_script_delay_min, ScrField_script_delay_max, ScrField_script_burst_min, ScrField_script_burst_max, Scr_WaitTill; the script interface's 0x922300, 0x9225A4, 0x922598, 0x922590, 0x9225A0, 0x922584, 0x922548, 0x9224F4, 0x922BA0, 0x922BA4, 0x922928, 0x92216C, 0x922540; an SEH frame
void BroLvl_piano_lupo_TankMg34Turret_WaitTill_6256E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006256E0 push 0xFFFFFFFF
    Push(c, 0x355290u);  // 006256E2 push 0x355290
    c.eax = R32(c.fs_base);  // 006256E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006256ED push eax
    W32(c.fs_base, c.esp);  // 006256EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006256F5 sub esp, 0x24
    Push(c, c.ebx);  // 006256F8 push ebx
    Push(c, c.ebp);  // 006256F9 push ebp
    Push(c, c.esi);  // 006256FA push esi
    Push(c, c.edi);  // 006256FB push edi
    Push(c, 0x801670u);  // 006256FC push 0x801670
    c.ecx = c.esp + 0x18u;  // 00625701 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0062570A);  // 00625705 call 0x0011EB50
    Push(c, 0x839E8Cu);  // 0062570A push 0x839E8C
    c.ecx = c.esp + 0x14u;  // 0062570F lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0x0u);  // 00625713 mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011EB50, 0x00625720);  // 0062571B call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00625720 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00625723 push 0x00
    c.eax = c.esp + 0x18u;  // 00625725 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00625729 push eax
    c.ecx = c.esp + 0x24u;  // 0062572A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0062572E push ecx
    c.edx = c.esp + 0x1Cu;  // 0062572F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00625733 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00625734 mov byte ptr [esp+0x4C], 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00625739 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0062573F movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00625745 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922300u), 0x00625751);  // 0062574B call [0x00922300]
    c.esi = R32(c.esp + 0x54u);  // 00625751 mov esi, [esp+0x54]
    c.esp = c.esp + 0xCu;  // 00625755 add esp, 0x0C
    c.edi = c.eax;  // 00625758 mov edi, eax
    c.eax = c.esp;  // 0062575A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0062575C mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00625760 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00625767);  // 00625762 call 0x0012D8B0
    c.esp = c.esp + 0x4u;  // 00625767 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0062576A lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 0062576E mov [eax], edi
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 00625770 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x0062577A);  // 00625775 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 0062577A or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 0062577D lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 00625781 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0062578A);  // 00625785 call 0x0011D640
    Push(c, c.ecx);  // 0062578A push ecx
    c.eax = c.esp;  // 0062578B mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0062578D mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00625791 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00625798);  // 00625793 call 0x0012D8B0
    c.eax = R32(c.eax);  // 00625798 mov eax, [eax]
    Push(c, c.eax);  // 0062579A push eax
    CallAt(c, 0x0011DB20, 0x006257A0);  // 0062579B call 0x0011DB20
    c.ebx = c.eax;  // 006257A0 mov ebx, eax
    c.esp = c.esp + 0x8u;  // 006257A2 add esp, 0x08
    if (c.ebx == 0) {  // 006257A7 jnz 0x006257AE
        c.ebx = 0x922E94u;  // 006257A9 mov ebx, 0x922E94
    }
    Push(c, 0x33227998u);  // 006257AE push 0x33227998
    c.ecx = c.ebx;  // 006257B3 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x006257BA);  // 006257B5 call 0x0011DB70
    if (c.eax == 0) {  // 006257BC jnz 0x006257D8
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006257BE mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x44u, uint8_t((c.eax & 0xFF)));  // 006257C3 mov byte ptr [esp+0x44], al
        c.ecx = R32(c.esp + 0x44u);  // 006257C7 mov ecx, [esp+0x44]
        Push(c, c.ecx);  // 006257CB push ecx
        Push(c, 0x33227998u);  // 006257CC push 0x33227998
        c.ecx = c.ebx;  // 006257D1 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x006257D8);  // 006257D3 call 0x0011EA10
    }
    Push(c, c.ecx);  // 006257D8 push ecx
    W8(c.eax, uint8_t(0x0u));  // 006257D9 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 006257DC mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006257DE mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006257E2 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x006257E9);  // 006257E4 call 0x0012D8B0
    c.edx = R32(c.eax);  // 006257E9 mov edx, [eax]
    c.ecx = c.esp;  // 006257EB mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 006257ED mov [esp+0x48], esp
    W32(c.ecx, c.edx);  // 006257F1 mov [ecx], edx
    CallAt(c, 0x001904F0, 0x006257F8);  // 006257F3 call 0x001904F0
    LoadSS(c, 0, R32(0x83EB20u));  // 006257F8 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 00625800 movss [eax], xmm0
    c.eax = c.esp;  // 00625804 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00625806 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0062580A mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00625811);  // 0062580C call 0x0012D8B0
    c.eax = R32(c.eax);  // 00625811 mov eax, [eax]
    c.ecx = c.esp;  // 00625813 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00625815 mov [esp+0x48], esp
    W32(c.ecx, c.eax);  // 00625819 mov [ecx], eax
    CallAt(c, 0x0018FB10, 0x00625820);  // 0062581B call 0x0018FB10
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00625820 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.eax, c.xmm[0].u[0]);  // 00625828 movss [eax], xmm0
    c.eax = c.esp;  // 0062582C mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0062582E mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00625832 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00625839);  // 00625834 call 0x0012D8B0
    c.edx = R32(c.eax);  // 00625839 mov edx, [eax]
    c.ecx = c.esp;  // 0062583B mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0062583D mov [esp+0x48], esp
    W32(c.ecx, c.edx);  // 00625841 mov [ecx], edx
    CallAt(c, 0x00194630, 0x00625848);  // 00625843 call 0x00194630
    LoadSS(c, 0, R32(0x83EB20u));  // 00625848 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 00625850 movss [eax], xmm0
    c.eax = c.esp;  // 00625854 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00625856 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0062585A mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00625861);  // 0062585C call 0x0012D8B0
    c.eax = R32(c.eax);  // 00625861 mov eax, [eax]
    c.ecx = c.esp;  // 00625863 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00625865 mov [esp+0x48], esp
    W32(c.ecx, c.eax);  // 00625869 mov [ecx], eax
    CallAt(c, 0x00193310, 0x00625870);  // 0062586B call 0x00193310
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00625870 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.eax, c.xmm[0].u[0]);  // 00625878 movss [eax], xmm0
    c.eax = c.esp;  // 0062587C mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0062587E mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00625882 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00625889);  // 00625884 call 0x0012D8B0
    c.eax = R32(c.eax);  // 00625889 mov eax, [eax]
    Push(c, 0x0u);  // 0062588B push 0x00
    Push(c, c.eax);  // 0062588D push eax
    CallAt(c, R32(0x9225A4u), 0x00625894);  // 0062588E call [0x009225A4]
    c.esp = c.esp + 0xCu;  // 00625894 add esp, 0x0C
    Push(c, 0x83208Cu);  // 00625897 push 0x83208C
    c.ecx = c.esp + 0x48u;  // 0062589C lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x006258A5);  // 006258A0 call 0x0011EB50
    Push(c, c.ecx);  // 006258A5 push ecx
    c.eax = c.esp;  // 006258A6 mov eax, esp
    W32(c.esp + 0x40u, 0x2u);  // 006258A8 mov dword ptr [esp+0x40], 0x02
    W32(c.esp + 0x1Cu, c.esp);  // 006258B0 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006258B4 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x006258BB);  // 006258B6 call 0x0012D8B0
    c.eax = R32(c.eax);  // 006258BB mov eax, [eax]
    c.ecx = c.esp + 0x48u;  // 006258BD lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006258C1 push ecx
    Push(c, c.eax);  // 006258C2 push eax
    CallAt(c, R32(0x922598u), 0x006258C9);  // 006258C3 call [0x00922598]
    c.esp = c.esp + 0xCu;  // 006258C9 add esp, 0x0C
    c.ecx = c.esp + 0x44u;  // 006258CC lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.edi);  // 006258D0 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006258D9);  // 006258D4 call 0x0011D640
    Push(c, c.ecx);  // 006258D9 push ecx
    c.eax = c.esp;  // 006258DA mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006258DC mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006258E0 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x006258E7);  // 006258E2 call 0x0012D8B0
    c.edx = R32(0x921F04u);  // 006258E7 mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x7F8u);  // 006258ED mov ecx, [edx+0x7F8]
    c.eax = R32(c.eax);  // 006258F3 mov eax, [eax]
    Push(c, c.ecx);  // 006258F5 push ecx
    Push(c, c.eax);  // 006258F6 push eax
    CallAt(c, R32(0x922590u), 0x006258FD);  // 006258F7 call [0x00922590]
    c.esp = c.esp + 0x8u;  // 006258FD add esp, 0x08
    c.eax = c.esp;  // 00625900 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00625902 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00625906 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0062590D);  // 00625908 call 0x0012D8B0
    c.eax = R32(c.eax);  // 0062590D mov eax, [eax]
    Push(c, c.eax);  // 0062590F push eax
    CallAt(c, R32(0x9225A0u), 0x00625916);  // 00625910 call [0x009225A0]
    c.esp = c.esp + 0x4u;  // 00625916 add esp, 0x04
    c.eax = c.esp;  // 00625919 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0062591B mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0062591F mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00625926);  // 00625921 call 0x0012D8B0
    c.eax = R32(c.eax);  // 00625926 mov eax, [eax]
    Push(c, 0x78DA62F2u);  // 00625928 push 0x78DA62F2
    Push(c, c.eax);  // 0062592D push eax
    CallAt(c, R32(0x922584u), 0x00625934);  // 0062592E call [0x00922584]
    c.esp = c.esp + 0xCu;  // 00625934 add esp, 0x0C
    Push(c, 0x7F77E8u);  // 00625937 push 0x7F77E8
    c.ecx = c.esp + 0x48u;  // 0062593C lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x00625945);  // 00625940 call 0x0011EB50
    Push(c, c.ecx);  // 00625945 push ecx
    c.eax = c.esp;  // 00625946 mov eax, esp
    W32(c.esp + 0x40u, 0x3u);  // 00625948 mov dword ptr [esp+0x40], 0x03
    W32(c.esp + 0x1Cu, c.esp);  // 00625950 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00625954 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x0062595B);  // 00625956 call 0x0012D8B0
    c.ecx = R32(0x921F04u);  // 0062595B mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x844u);  // 00625961 mov ecx, [ecx+0x844]
    c.eax = R32(c.eax);  // 00625967 mov eax, [eax]
    Push(c, c.ecx);  // 00625969 push ecx
    c.edx = c.esp + 0x4Cu;  // 0062596A lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0062596E push edx
    Push(c, c.eax);  // 0062596F push eax
    CallAt(c, R32(0x922548u), 0x00625976);  // 00625970 call [0x00922548]
    c.esp = c.esp + 0x10u;  // 00625976 add esp, 0x10
    c.ecx = c.esp + 0x44u;  // 00625979 lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.edi);  // 0062597D mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00625986);  // 00625981 call 0x0011D640
    Push(c, 0x7F77F4u);  // 00625986 push 0x7F77F4
    c.ecx = c.esp + 0x48u;  // 0062598B lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x00625994);  // 0062598F call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00625994 xorps xmm0, xmm0
    Push(c, c.ecx);  // 00625997 push ecx
    c.eax = c.esp;  // 00625998 mov eax, esp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0062599A movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006259A0 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006259A6 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006259AC movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006259B2 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006259B8 movss [esp+0x34], xmm0
    W32(c.esp + 0x40u, 0x4u);  // 006259BE mov dword ptr [esp+0x40], 0x04
    W32(c.esp + 0x1Cu, c.esp);  // 006259C6 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006259CA mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x006259D1);  // 006259CC call 0x0012D8B0
    c.eax = R32(c.eax);  // 006259D1 mov eax, [eax]
    Push(c, 0x0u);  // 006259D3 push 0x00
    c.ecx = c.esp + 0x24u;  // 006259D5 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006259D9 push ecx
    c.edx = c.esp + 0x34u;  // 006259DA lea edx, [esp+0x34]
    Push(c, c.edx);  // 006259DE push edx
    c.ecx = c.esp + 0x54u;  // 006259DF lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 006259E3 push ecx
    Push(c, c.esi);  // 006259E4 push esi
    Push(c, c.eax);  // 006259E5 push eax
    CallAt(c, R32(0x9224F4u), 0x006259EC);  // 006259E6 call [0x009224F4]
    c.esp = c.esp + 0x1Cu;  // 006259EC add esp, 0x1C
    c.ecx = c.esp + 0x44u;  // 006259EF lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.edi);  // 006259F3 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006259FC);  // 006259F7 call 0x0011D640
    c.edx = c.esp + 0x28u;  // 006259FC lea edx, [esp+0x28]
    Push(c, c.esi);  // 00625A00 push esi
    Push(c, c.edx);  // 00625A01 push edx
    CallAt(c, R32(0x922BA0u), 0x00625A08);  // 00625A02 call [0x00922BA0]
    c.edi = R32(c.eax);  // 00625A08 mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 00625A0A mov ebp, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 00625A0D mov ebx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 00625A10 add esp, 0x04
    c.eax = c.esp;  // 00625A13 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00625A15 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00625A19 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00625A20);  // 00625A1B call 0x0012D8B0
    c.edx = R32(c.eax);  // 00625A20 mov edx, [eax]
    c.esp = c.esp - 0x8u;  // 00625A22 sub esp, 0x08
    c.ecx = c.esp;  // 00625A25 mov ecx, esp
    W32(c.ecx, c.edi);  // 00625A27 mov [ecx], edi
    W32(c.ecx + 0x4u, c.ebp);  // 00625A29 mov [ecx+0x04], ebp
    Push(c, c.edx);  // 00625A2C push edx
    W32(c.ecx + 0x8u, c.ebx);  // 00625A2D mov [ecx+0x08], ebx
    CallAt(c, R32(0x922BA4u), 0x00625A36);  // 00625A30 call [0x00922BA4]
    c.esp = c.esp + 0xCu;  // 00625A36 add esp, 0x0C
    c.eax = c.esp;  // 00625A39 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00625A3B mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00625A3F mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00625A46);  // 00625A41 call 0x0012D8B0
    c.edi = R32(c.eax);  // 00625A46 mov edi, [eax]
    Push(c, 0x10u);  // 00625A48 push 0x10
    CallAt(c, R32(0x922928u), 0x00625A50);  // 00625A4A call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00625A50 add esp, 0x08
    if (c.eax != 0) {  // 00625A55 jz 0x00625A6C
        W32(c.eax, 0x7F4A28u);  // 00625A57 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x619420u);  // 00625A5D mov dword ptr [eax+0x04], 0x619420
        W32(c.eax + 0x8u, c.edi);  // 00625A64 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00625A67 mov [eax+0x0C], esi
        goto loc_00625A6E;  // 00625A6A jmp 0x00625A6E
    }
    c.eax = 0u;  // 00625A6C xor eax, eax
loc_00625A6E:
    Push(c, 0x0u);  // 00625A6E push 0x00
    Push(c, c.eax);  // 00625A70 push eax
    Push(c, c.edi);  // 00625A71 push edi
    Push(c, 0x0u);  // 00625A72 push 0x00
    Push(c, 0x0u);  // 00625A74 push 0x00
    Push(c, 0x0u);  // 00625A76 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00625A7E);  // 00625A78 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00625A7E add esp, 0x18
    c.eax = 0x6730AE8u;  // 00625A81 mov eax, 0x6730AE8
    Push(c, c.eax);  // 00625A86 push eax
    Push(c, c.ecx);  // 00625A87 push ecx
    c.eax = c.esp;  // 00625A88 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00625A8A mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 00625A8E mov [eax], esi
    CallAt(c, 0x0011E570, 0x00625A95);  // 00625A90 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00625A95 add esp, 0x04
    c.eax = c.esp;  // 00625A98 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00625A9A mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00625A9E mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00625AA5);  // 00625AA0 call 0x0012D8B0
    c.eax = R32(c.eax);  // 00625AA5 mov eax, [eax]
    Push(c, c.eax);  // 00625AA7 push eax
    CallAt(c, R32(0x922540u), 0x00625AAE);  // 00625AA8 call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 00625AAE mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 00625AB2 add esp, 0x08
    c.edi = Pop(c);  // 00625AB5 pop edi
    c.esi = Pop(c);  // 00625AB6 pop esi
    c.ebp = Pop(c);  // 00625AB7 pop ebp
    W32(c.fs_base, c.ecx);  // 00625AB8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00625ABF pop ebx
    c.esp = c.esp + 0x30u;  // 00625AC0 add esp, 0x30
    return Ret(c);  // 00625AC3 ret
}

// BroLvl_piano_lupo_Event6CampAi_WaitOnObjectLoop_62C870 (0062C870): a piece of BroLvl_piano_lupo_Event6CampAi (+0x770); the texts script_model, mini_panzerIV_33; calls ScrHandle_GetString2B48, ScriptString_Release, ScriptString_FromText, DynArray_ReserveString_PROLOGUE, Scr_WaitOnObject, Scr_Wait; the script interface's 0x922188, 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x922494, 0x922548, 0x922928, 0x92216C, 0x9221C4, 0x922268, 0x922284, 0x9227A8, 0x922794; a loop; an SEH frame
void BroLvl_piano_lupo_Event6CampAi_WaitOnObjectLoop_62C870(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0062C870 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0062C876 push 0xFFFFFFFF
    Push(c, 0x355A0Fu);  // 0062C878 push 0x355A0F
    Push(c, c.eax);  // 0062C87D push eax
    c.eax = R32(0x921F04u);  // 0062C87E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0062C883 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x104u;  // 0062C88A sub esp, 0x104
    Push(c, c.ebx);  // 0062C890 push ebx
    Push(c, c.ebp);  // 0062C891 push ebp
    Push(c, c.esi);  // 0062C892 push esi
    c.esi = 0u;  // 0062C893 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 0062C897 push edi
    if (ua != ub) {  // 0062C898 jz 0x0062C89F
        c.eax = c.eax + 0x4u;  // 0062C89A add eax, 0x04
        goto loc_0062C8A1;  // 0062C89D jmp 0x0062C8A1
    }
    c.eax = 0u;  // 0062C89F xor eax, eax
loc_0062C8A1:
    c.eax = R32(c.eax);  // 0062C8A1 mov eax, [eax]
    Push(c, 0x52ED8999u);  // 0062C8A3 push 0x52ED8999
    Push(c, c.eax);  // 0062C8A8 push eax
    CallAt(c, R32(0x922188u), 0x0062C8AF);  // 0062C8A9 call [0x00922188]
    c.ebp = R32(c.esp + 0x130u);  // 0062C8AF mov ebp, [esp+0x130]
    c.esp = c.esp + 0x8u;  // 0062C8B6 add esp, 0x08
    W32(c.esp + 0x10u, c.esi);  // 0062C8B9 mov [esp+0x10], esi
    c.ecx = c.ecx;  // 0062C8BD lea ecx, [ecx]
loc_0062C8C0:
    c.eax = R32(c.esp + 0x10u);  // 0062C8C0 mov eax, [esp+0x10]
    ua = c.eax;
    c.ecx = c.esp + 0x128u;  // 0062C8C6 lea ecx, [esp+0x128]
    if (ua != 0) goto loc_0062CA5E;  // 0062C8CD jnz 0x0062CA5E
    c.eax = c.esp + 0x30u;  // 0062C8D3 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0062C8D7 push eax
    CallAt(c, 0x00119E50, 0x0062C8DD);  // 0062C8D8 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x30u;  // 0062C8E0 lea ecx, [esp+0x30]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0062C8E4 setz bl
    CallAt(c, 0x0011D640, 0x0062C8EC);  // 0062C8E7 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0062CD3D;  // 0062C8EE jnz 0x0062CD3D
    Push(c, 0x83AB98u);  // 0062C8F4 push 0x83AB98
    c.ecx = c.esp + 0x20u;  // 0062C8F9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0062C902);  // 0062C8FD call 0x0011EB50
    c.ecx = c.esp + 0xB4u;  // 0062C902 lea ecx, [esp+0xB4]
    Push(c, c.ebp);  // 0062C909 push ebp
    Push(c, c.ecx);  // 0062C90A push ecx
    W32(c.esp + 0x124u, 0x0u);  // 0062C90B mov dword ptr [esp+0x124], 0x00
    CallAt(c, R32(0x922B20u), 0x0062C91C);  // 0062C916 call [0x00922B20]
    c.edx = R32(c.eax);  // 0062C91C mov edx, [eax]
    W32(c.esp + 0xA4u, c.edx);  // 0062C91E mov [esp+0xA4], edx
    c.ecx = R32(c.eax + 0x4u);  // 0062C925 mov ecx, [eax+0x04]
    W32(c.esp + 0xA8u, c.ecx);  // 0062C928 mov [esp+0xA8], ecx
    c.edx = R32(c.eax + 0x8u);  // 0062C92F mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0062C932 push 0x00
    c.eax = c.esp + 0xA8u;  // 0062C934 lea eax, [esp+0xA8]
    Push(c, c.eax);  // 0062C93B push eax
    c.ecx = c.esp + 0x2Cu;  // 0062C93C lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0062C940 push ecx
    W32(c.esp + 0xB8u, c.edx);  // 0062C941 mov [esp+0xB8], edx
    CallAt(c, R32(0x9222F0u), 0x0062C94E);  // 0062C948 call [0x009222F0]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0062C94E or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0062C951 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0062C954 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0062C958 mov esi, eax
    W32(c.esp + 0x11Cu, c.ebx);  // 0062C95A mov [esp+0x11C], ebx
    CallAt(c, 0x0011D640, 0x0062C966);  // 0062C961 call 0x0011D640
    c.edx = c.esp + 0xCCu;  // 0062C966 lea edx, [esp+0xCC]
    Push(c, c.ebp);  // 0062C96D push ebp
    Push(c, c.edx);  // 0062C96E push edx
    CallAt(c, R32(0x922BA0u), 0x0062C975);  // 0062C96F call [0x00922BA0]
    c.edx = R32(c.eax);  // 0062C975 mov edx, [eax]
    Push(c, c.ecx);  // 0062C977 push ecx
    c.ecx = c.esp;  // 0062C978 mov ecx, esp
    W32(c.ecx, c.edx);  // 0062C97A mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0062C97C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0062C97F mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0062C982 mov [ecx+0x04], edx
    Push(c, c.esi);  // 0062C985 push esi
    W32(c.ecx + 0x8u, c.eax);  // 0062C986 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0062C98F);  // 0062C989 call [0x00922BA4]
    c.edi = R32(0x921F04u);  // 0062C98F mov edi, [0x00921F04]
    c.eax = R32(c.edi + 0x984u);  // 0062C995 mov eax, [edi+0x984]
    c.edi = c.edi + 0x97Cu;  // 0062C99B add edi, 0x97C
    c.esp = c.esp + 0x10u;  // 0062C9A1 add esp, 0x10
    if (c.eax <= 0x5u) {  // 0062C9A7 jnbe 0x0062C9B4
        Push(c, 0x9u);  // 0062C9A9 push 0x09
        Push(c, 0x6u);  // 0062C9AB push 0x06
        c.ecx = c.edi;  // 0062C9AD mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x0062C9B4);  // 0062C9AF call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 0062C9B4 mov eax, [edi]
    c.eax = c.eax + 0x14u;  // 0062C9B6 add eax, 0x14
    Push(c, c.eax);  // 0062C9B9 push eax
    CallAt(c, R32(0x922494u), 0x0062C9C0);  // 0062C9BA call [0x00922494]
    c.ecx = R32(0x921F04u);  // 0062C9C0 mov ecx, [0x00921F04]
    W32(c.ecx + 0x844u, c.eax);  // 0062C9C6 mov [ecx+0x844], eax
    c.edx = R32(0x921F04u);  // 0062C9CC mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x844u);  // 0062C9D2 mov eax, [edx+0x844]
    Push(c, c.eax);  // 0062C9D8 push eax
    CallAt(c, 0x0011E780, 0x0062C9DE);  // 0062C9D9 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 0062C9DE add esp, 0x08
    Push(c, 0x810E84u);  // 0062C9E1 push 0x810E84
    c.ecx = c.esp + 0x18u;  // 0062C9E6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0062C9EF);  // 0062C9EA call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 0062C9EF mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x844u);  // 0062C9F5 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 0062C9FB push eax
    c.edx = c.esp + 0x18u;  // 0062C9FC lea edx, [esp+0x18]
    Push(c, c.edx);  // 0062CA00 push edx
    Push(c, c.esi);  // 0062CA01 push esi
    W32(c.esp + 0x128u, 0x1u);  // 0062CA02 mov dword ptr [esp+0x128], 0x01
    CallAt(c, R32(0x922548u), 0x0062CA13);  // 0062CA0D call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0062CA13 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0062CA16 lea ecx, [esp+0x14]
    W32(c.esp + 0x11Cu, c.ebx);  // 0062CA1A mov [esp+0x11C], ebx
    CallAt(c, 0x0011D640, 0x0062CA26);  // 0062CA21 call 0x0011D640
    Push(c, 0xCu);  // 0062CA26 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062CA2E);  // 0062CA28 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062CA2E add esp, 0x04
    if (c.eax != 0) {  // 0062CA33 jz 0x0062CA47
        W32(c.eax, 0x7F5BA0u);  // 0062CA35 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x610A00u);  // 0062CA3B mov dword ptr [eax+0x04], 0x610A00
        W32(c.eax + 0x8u, c.esi);  // 0062CA42 mov [eax+0x08], esi
        goto loc_0062CA49;  // 0062CA45 jmp 0x0062CA49
    }
    c.eax = 0u;  // 0062CA47 xor eax, eax
loc_0062CA49:
    Push(c, 0x0u);  // 0062CA49 push 0x00
    Push(c, c.eax);  // 0062CA4B push eax
    Push(c, c.esi);  // 0062CA4C push esi
    Push(c, 0x0u);  // 0062CA4D push 0x00
    Push(c, 0x0u);  // 0062CA4F push 0x00
    Push(c, 0x0u);  // 0062CA51 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062CA59);  // 0062CA53 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062CA59 add esp, 0x18
    goto loc_0062CAD2;  // 0062CA5C jmp 0x0062CAD2
loc_0062CA5E:
    c.eax = c.esp + 0x2Cu;  // 0062CA5E lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0062CA62 push eax
    CallAt(c, 0x00119E50, 0x0062CA68);  // 0062CA63 call 0x00119E50
    Push(c, 0x0u);  // 0062CA68 push 0x00
    Push(c, 0x0u);  // 0062CA6A push 0x00
    Push(c, 0x0u);  // 0062CA6C push 0x00
    Push(c, 0xD786B4Cu);  // 0062CA6E push 0xD786B4C
    Push(c, c.eax);  // 0062CA73 push eax
    W32(c.esp + 0x130u, 0x2u);  // 0062CA74 mov dword ptr [esp+0x130], 0x02
    CallAt(c, R32(0x9221C4u), 0x0062CA85);  // 0062CA7F call [0x009221C4]
    c.ebp = c.eax;  // 0062CA85 mov ebp, eax
    c.esp = c.esp + 0x14u;  // 0062CA87 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 0062CA8A lea ecx, [esp+0x2C]
    W32(c.esp + 0x128u, c.ebp);  // 0062CA8E mov [esp+0x128], ebp
    W32(c.esp + 0x11Cu, 0xFFFFFFFFu);  // 0062CA95 mov dword ptr [esp+0x11C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062CAA5);  // 0062CAA0 call 0x0011D640
    c.ecx = c.esp + 0x50u;  // 0062CAA5 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0062CAA9 push ecx
    c.ecx = c.esp + 0x12Cu;  // 0062CAAA lea ecx, [esp+0x12C]
    CallAt(c, 0x00119E50, 0x0062CAB6);  // 0062CAB1 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x50u;  // 0062CAB9 lea ecx, [esp+0x50]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0062CABD setz bl
    CallAt(c, 0x0011D640, 0x0062CAC5);  // 0062CAC0 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0062CD3D;  // 0062CAC7 jnz 0x0062CD3D
    c.ebx = 0xFFFFFFFFu;  // 0062CACD mov ebx, 0xFFFFFFFF
loc_0062CAD2:
    c.edx = c.esp + 0x40u;  // 0062CAD2 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0062CAD6 push edx
    c.ecx = c.esp + 0x12Cu;  // 0062CAD7 lea ecx, [esp+0x12C]
    CallAt(c, 0x00119E50, 0x0062CAE3);  // 0062CADE call 0x00119E50
    Push(c, 0x0u);  // 0062CAE3 push 0x00
    Push(c, 0x0u);  // 0062CAE5 push 0x00
    Push(c, 0x0u);  // 0062CAE7 push 0x00
    Push(c, 0xD786B4Cu);  // 0062CAE9 push 0xD786B4C
    Push(c, c.eax);  // 0062CAEE push eax
    W32(c.esp + 0x130u, 0x3u);  // 0062CAEF mov dword ptr [esp+0x130], 0x03
    CallAt(c, R32(0x9221C4u), 0x0062CB00);  // 0062CAFA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062CB00 add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 0062CB03 lea ecx, [esp+0x40]
    c.edi = c.eax;  // 0062CB07 mov edi, eax
    W32(c.esp + 0x11Cu, c.ebx);  // 0062CB09 mov [esp+0x11C], ebx
    CallAt(c, 0x0011D640, 0x0062CB15);  // 0062CB10 call 0x0011D640
    c.eax = c.esp + 0xFCu;  // 0062CB15 lea eax, [esp+0xFC]
    Push(c, c.edi);  // 0062CB1C push edi
    Push(c, c.eax);  // 0062CB1D push eax
    CallAt(c, R32(0x922B20u), 0x0062CB24);  // 0062CB1E call [0x00922B20]
    c.ecx = R32(c.eax);  // 0062CB24 mov ecx, [eax]
    W32(c.esp + 0x68u, c.ecx);  // 0062CB26 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 0062CB2A mov edx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 0062CB2D mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 0062CB31 mov eax, [eax+0x08]
    c.ecx = c.esp + 0xECu;  // 0062CB34 lea ecx, [esp+0xEC]
    Push(c, c.ebp);  // 0062CB3B push ebp
    Push(c, c.ecx);  // 0062CB3C push ecx
    W32(c.esp + 0x78u, c.eax);  // 0062CB3D mov [esp+0x78], eax
    CallAt(c, R32(0x922B20u), 0x0062CB47);  // 0062CB41 call [0x00922B20]
    c.edx = R32(c.eax);  // 0062CB47 mov edx, [eax]
    W32(c.esp + 0x94u, c.edx);  // 0062CB49 mov [esp+0x94], edx
    c.ecx = R32(c.eax + 0x4u);  // 0062CB50 mov ecx, [eax+0x04]
    W32(c.esp + 0x98u, c.ecx);  // 0062CB53 mov [esp+0x98], ecx
    c.edx = R32(c.eax + 0x8u);  // 0062CB5A mov edx, [eax+0x08]
    c.eax = c.esp + 0x70u;  // 0062CB5D lea eax, [esp+0x70]
    Push(c, c.eax);  // 0062CB61 push eax
    c.ecx = c.esp + 0x98u;  // 0062CB62 lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 0062CB69 push ecx
    W32(c.esp + 0xA4u, c.edx);  // 0062CB6A mov [esp+0xA4], edx
    CallAt(c, R32(0x922268u), 0x0062CB77);  // 0062CB71 call [0x00922268]
    { uint32_t ea = (uint32_t)(0x7FA478u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0062CB77 fmul [0x007FA478]
    c.edx = c.esp + 0xD8u;  // 0062CB7D lea edx, [esp+0xD8]
    Push(c, c.ebp);  // 0062CB84 push ebp
    Push(c, c.edx);  // 0062CB85 push edx
    FstpF(c, c.esp + 0x38u);  // 0062CB86 fstp [esp+0x38]
    CallAt(c, R32(0x922B20u), 0x0062CB90);  // 0062CB8A call [0x00922B20]
    c.ecx = R32(c.eax);  // 0062CB90 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0062CB92 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0062CB95 mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 0062CB98 mov [esp+0x64], ecx
    c.ecx = c.esp + 0xF8u;  // 0062CB9C lea ecx, [esp+0xF8]
    Push(c, c.edi);  // 0062CBA3 push edi
    Push(c, c.ecx);  // 0062CBA4 push ecx
    W32(c.esp + 0x70u, c.edx);  // 0062CBA5 mov [esp+0x70], edx
    W32(c.esp + 0x74u, c.eax);  // 0062CBA9 mov [esp+0x74], eax
    CallAt(c, R32(0x922B20u), 0x0062CBB3);  // 0062CBAD call [0x00922B20]
    c.edx = R32(c.eax);  // 0062CBB3 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0062CBB5 mov ecx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 0062CBB8 mov [esp+0x5C], edx
    c.edx = R32(c.eax + 0x8u);  // 0062CBBC mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 0062CBBF movss xmm0, dword ptr [esp+0x5C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x6Cu);  // 0062CBC5 subss xmm0, [esp+0x6C]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0062CBCB movss [esp+0x94], xmm0
    W32(c.esp + 0x60u, c.ecx);  // 0062CBD4 mov [esp+0x60], ecx
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0062CBD8 movss xmm0, dword ptr [esp+0x60]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x70u);  // 0062CBDE subss xmm0, [esp+0x70]
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0062CBE4 movss [esp+0x98], xmm0
    W32(c.esp + 0x64u, c.edx);  // 0062CBED mov [esp+0x64], edx
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 0062CBF1 movss xmm0, dword ptr [esp+0x64]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x74u);  // 0062CBF7 subss xmm0, [esp+0x74]
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 0062CBFD movss [esp+0x9C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0062CC06 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x94u;  // 0062CC0E lea eax, [esp+0x94]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0062CC15 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0062CC1B movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0062CC21 movss [esp+0x50], xmm0
    Push(c, c.eax);  // 0062CC27 push eax
    c.ecx = c.esp + 0x4Cu;  // 0062CC28 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0062CC2C push ecx
    CallAt(c, R32(0x922284u), 0x0062CC33);  // 0062CC2D call [0x00922284]
    c.edx = R32(c.esp + 0x50u);  // 0062CC33 mov edx, [esp+0x50]
    c.eax = R32(c.esp + 0x54u);  // 0062CC37 mov eax, [esp+0x54]
    c.ecx = R32(c.esp + 0x58u);  // 0062CC3B mov ecx, [esp+0x58]
    W32(c.esp + 0x84u, c.edx);  // 0062CC3F mov [esp+0x84], edx
    c.edx = c.esp + 0x120u;  // 0062CC46 lea edx, [esp+0x120]
    Push(c, c.esi);  // 0062CC4D push esi
    Push(c, c.edx);  // 0062CC4E push edx
    W32(c.esp + 0x90u, c.eax);  // 0062CC4F mov [esp+0x90], eax
    W32(c.esp + 0x94u, c.ecx);  // 0062CC56 mov [esp+0x94], ecx
    CallAt(c, R32(0x922BA0u), 0x0062CC63);  // 0062CC5D call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0062CC63 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0062CC65 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0062CC68 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 0062CC6B movss xmm0, dword ptr [esp+0x8C]
    c.ebx = R32(c.esp + 0x50u);  // 0062CC74 mov ebx, [esp+0x50]
    Push(c, 0x0u);  // 0062CC78 push 0x00
    Push(c, 0x0u);  // 0062CC7A push 0x00
    W32(c.esp + 0xB8u, c.ecx);  // 0062CC7C mov [esp+0xB8], ecx
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 0062CC83 movss [esp+0xD0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x98u));  // 0062CC8C movss xmm0, dword ptr [esp+0x98]
    Push(c, c.ebx);  // 0062CC95 push ebx
    c.ecx = c.esp + 0xD4u;  // 0062CC96 lea ecx, [esp+0xD4]
    Push(c, c.ecx);  // 0062CC9D push ecx
    W32(c.esp + 0xC8u, c.eax);  // 0062CC9E mov [esp+0xC8], eax
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 0062CCA5 movss [esp+0xDC], xmm0
    LoadSS(c, 0, R32(c.esp + 0xC8u));  // 0062CCAE movss xmm0, dword ptr [esp+0xC8]
    Push(c, c.esi);  // 0062CCB7 push esi
    W32(c.esp + 0xC8u, c.edx);  // 0062CCB8 mov [esp+0xC8], edx
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 0062CCBF movss [esp+0xE4], xmm0
    CallAt(c, R32(0x9227A8u), 0x0062CCCE);  // 0062CCC8 call [0x009227A8]
    c.esp = c.esp + 0x4Cu;  // 0062CCCE add esp, 0x4C
    c.edx = c.esp + 0x108u;  // 0062CCD1 lea edx, [esp+0x108]
    Push(c, c.edi);  // 0062CCD8 push edi
    Push(c, c.edx);  // 0062CCD9 push edx
    CallAt(c, R32(0x922B20u), 0x0062CCE0);  // 0062CCDA call [0x00922B20]
    c.ecx = R32(c.eax);  // 0062CCE0 mov ecx, [eax]
    Push(c, 0x0u);  // 0062CCE2 push 0x00
    W32(c.esp + 0xB4u, c.ecx);  // 0062CCE4 mov [esp+0xB4], ecx
    c.edx = R32(c.eax + 0x4u);  // 0062CCEB mov edx, [eax+0x04]
    Push(c, 0x0u);  // 0062CCEE push 0x00
    Push(c, c.ebx);  // 0062CCF0 push ebx
    c.ecx = c.esp + 0xBCu;  // 0062CCF1 lea ecx, [esp+0xBC]
    W32(c.esp + 0xC0u, c.edx);  // 0062CCF8 mov [esp+0xC0], edx
    c.eax = R32(c.eax + 0x8u);  // 0062CCFF mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0062CD02 push ecx
    Push(c, c.esi);  // 0062CD03 push esi
    W32(c.esp + 0xCCu, c.eax);  // 0062CD04 mov [esp+0xCC], eax
    CallAt(c, R32(0x922794u), 0x0062CD11);  // 0062CD0B call [0x00922794]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0062CD11 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECA0u);  // 0062CD17 subss xmm0, [0x0083ECA0]
    c.esp = c.esp + 0x18u;  // 0062CD1F add esp, 0x18
    W32(c.esp, c.xmm[0].u[0]);  // 0062CD22 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0062CD2C);  // 0062CD27 call 0x0011E4F0
    c.eax = R32(c.esp + 0x14u);  // 0062CD2C mov eax, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0062CD30 add esp, 0x04
    c.eax = c.eax + 1u;  // 0062CD33 inc eax
    W32(c.esp + 0x10u, c.eax);  // 0062CD34 mov [esp+0x10], eax
    goto loc_0062C8C0;  // 0062CD38 jmp 0x0062C8C0
loc_0062CD3D:
    c.ecx = R32(c.esp + 0x114u);  // 0062CD3D mov ecx, [esp+0x114]
    c.edi = Pop(c);  // 0062CD44 pop edi
    c.esi = Pop(c);  // 0062CD45 pop esi
    c.ebp = Pop(c);  // 0062CD46 pop ebp
    W32(c.fs_base, c.ecx);  // 0062CD47 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062CD4E pop ebx
    c.esp = c.esp + 0x110u;  // 0062CD4F add esp, 0x110
    return Ret(c);  // 0062CD55 ret
}

// BroLvl_piano_lupo_SkipToEvent6PostBattle_WaitLoop_640CA0 (00640CA0): a piece of BroLvl_piano_lupo_SkipToEvent6PostBattle (+0xFC0); the texts objective 3 complete, tag_driver, M3_start_moving; calls Scr_HashName, Scr_Wait, Scr_WaitFrames, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221A4, 0x92281C, 0x922928, 0x92216C, 0x922564, 0x922A08, 0x922A10, 0x922540, 0x92250C, 0x9224F4, 0x9221E4, 0x9221EC, 0x922880; a loop; an SEH frame
void BroLvl_piano_lupo_SkipToEvent6PostBattle_WaitLoop_640CA0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00640CA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00640CA6 push 0xFFFFFFFF
    Push(c, 0x35706Fu);  // 00640CA8 push 0x35706F
    Push(c, c.eax);  // 00640CAD push eax
    c.eax = R32(0x921F04u);  // 00640CAE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 00640CB3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00640CBA sub esp, 0x1C
    ua = c.eax;
    Push(c, c.esi);  // 00640CBF push esi
    if (ua != 0) {  // 00640CC0 jz 0x00640CC7
        c.eax = c.eax + 0x4u;  // 00640CC2 add eax, 0x04
        goto loc_00640CC9;  // 00640CC5 jmp 0x00640CC9
    }
    c.eax = 0u;  // 00640CC7 xor eax, eax
loc_00640CC9:
    c.eax = R32(c.eax);  // 00640CC9 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00640CCB push 0xD52CC6B7
    Push(c, c.eax);  // 00640CD0 push eax
    CallAt(c, R32(0x9221A4u), 0x00640CD7);  // 00640CD1 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00640CD7 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x7F8u);  // 00640CDC mov eax, [eax+0x7F8]
    Push(c, 0x0u);  // 00640CE2 push 0x00
    Push(c, c.eax);  // 00640CE4 push eax
    CallAt(c, R32(0x92281Cu), 0x00640CEB);  // 00640CE5 call [0x0092281C]
    c.eax = R32(0x921F04u);  // 00640CEB mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00640CF0 add esp, 0x10
    if (c.eax != 0) {  // 00640CF5 jz 0x00640CFC
        c.eax = c.eax + 0x4u;  // 00640CF7 add eax, 0x04
        goto loc_00640CFE;  // 00640CFA jmp 0x00640CFE
    }
    c.eax = 0u;  // 00640CFC xor eax, eax
loc_00640CFE:
    c.esi = R32(c.eax);  // 00640CFE mov esi, [eax]
    Push(c, 0xCu);  // 00640D00 push 0x0C
    CallAt(c, R32(0x922928u), 0x00640D08);  // 00640D02 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00640D08 add esp, 0x04
    if (c.eax != 0) {  // 00640D0D jz 0x00640D21
        W32(c.eax, 0x7F5BA0u);  // 00640D0F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6083A0u);  // 00640D15 mov dword ptr [eax+0x04], 0x6083A0
        W32(c.eax + 0x8u, c.esi);  // 00640D1C mov [eax+0x08], esi
        goto loc_00640D23;  // 00640D1F jmp 0x00640D23
    }
    c.eax = 0u;  // 00640D21 xor eax, eax
loc_00640D23:
    Push(c, 0x0u);  // 00640D23 push 0x00
    Push(c, c.eax);  // 00640D25 push eax
    Push(c, c.esi);  // 00640D26 push esi
    Push(c, 0x0u);  // 00640D27 push 0x00
    Push(c, 0x0u);  // 00640D29 push 0x00
    Push(c, 0x0u);  // 00640D2B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00640D33);  // 00640D2D call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 00640D33 mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x7F8u);  // 00640D39 mov esi, [ecx+0x7F8]
    Push(c, 0xCu);  // 00640D3F push 0x0C
    CallAt(c, R32(0x922928u), 0x00640D47);  // 00640D41 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00640D47 add esp, 0x1C
    if (c.eax != 0) {  // 00640D4C jz 0x00640D60
        W32(c.eax, 0x7F5BA0u);  // 00640D4E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x135130u);  // 00640D54 mov dword ptr [eax+0x04], 0x135130
        W32(c.eax + 0x8u, c.esi);  // 00640D5B mov [eax+0x08], esi
        goto loc_00640D62;  // 00640D5E jmp 0x00640D62
    }
    c.eax = 0u;  // 00640D60 xor eax, eax
loc_00640D62:
    Push(c, 0x0u);  // 00640D62 push 0x00
    Push(c, c.eax);  // 00640D64 push eax
    Push(c, c.esi);  // 00640D65 push esi
    Push(c, 0x0u);  // 00640D66 push 0x00
    Push(c, 0x0u);  // 00640D68 push 0x00
    Push(c, 0x0u);  // 00640D6A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00640D72);  // 00640D6C call [0x0092216C]
    c.edx = R32(0x921F04u);  // 00640D72 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x990u);  // 00640D78 mov eax, [edx+0x990]
    Push(c, c.eax);  // 00640D7E push eax
    CallAt(c, R32(0x922564u), 0x00640D85);  // 00640D7F call [0x00922564]
    c.eax = R32(0x921F04u);  // 00640D85 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 00640D8A add esp, 0x1C
    if (c.eax != 0) {  // 00640D8F jz 0x00640D96
        c.esi = c.eax + 0x4u;  // 00640D91 lea esi, [eax+0x04]
        goto loc_00640D98;  // 00640D94 jmp 0x00640D98
    }
    c.esi = 0u;  // 00640D96 xor esi, esi
loc_00640D98:
    c.eax = c.esp + 0x4u;  // 00640D98 lea eax, [esp+0x04]
    Push(c, 0x812160u);  // 00640D9C push 0x812160
    Push(c, c.eax);  // 00640DA1 push eax
    CallAt(c, 0x0011D890, 0x00640DA7);  // 00640DA2 call 0x0011D890
    c.eax = R32(c.eax);  // 00640DA7 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00640DA9 mov ecx, [esi]
    Push(c, c.eax);  // 00640DAB push eax
    Push(c, c.ecx);  // 00640DAC push ecx
    CallAt(c, R32(0x9221A4u), 0x00640DB3);  // 00640DAD call [0x009221A4]
    Push(c, 0x466A6000u);  // 00640DB3 push 0x466A6000
    Push(c, 0x44160000u);  // 00640DB8 push 0x44160000
    CallAt(c, R32(0x922A08u), 0x00640DC3);  // 00640DBD call [0x00922A08]
    Push(c, 0x3F178D50u);  // 00640DC3 push 0x3F178D50
    Push(c, 0x3F05A1CBu);  // 00640DC8 push 0x3F05A1CB
    Push(c, 0x3EEF1AA0u);  // 00640DCD push 0x3EEF1AA0
    CallAt(c, R32(0x922A10u), 0x00640DD8);  // 00640DD2 call [0x00922A10]
    c.eax = R32(0x921F04u);  // 00640DD8 mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x995u)));  // 00640DDD mov cl, byte ptr [eax+0x995]
    c.esp = c.esp + 0x24u;  // 00640DE3 add esp, 0x24
    if ((c.ecx & 0xFF) != 0) goto loc_00640E0C;  // 00640DE8 jnz 0x00640E0C
    c.ebx = c.ebx;  // 00640DEA lea ebx, [ebx]
loc_00640DF0:
    Push(c, 0x3F000000u);  // 00640DF0 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00640DFA);  // 00640DF5 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00640DFA mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x995u)));  // 00640DFF mov cl, byte ptr [eax+0x995]
    c.esp = c.esp + 0x4u;  // 00640E05 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00640DF0;  // 00640E0A jz 0x00640DF0
loc_00640E0C:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8F1u)));  // 00640E0C mov cl, byte ptr [eax+0x8F1]
    if ((c.ecx & 0xFF) != 0) goto loc_00640E32;  // 00640E14 jnz 0x00640E32
loc_00640E16:
    Push(c, 0x3E99999Au);  // 00640E16 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x00640E20);  // 00640E1B call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00640E20 mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8F1u)));  // 00640E25 mov cl, byte ptr [eax+0x8F1]
    c.esp = c.esp + 0x4u;  // 00640E2B add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00640E16;  // 00640E30 jz 0x00640E16
loc_00640E32:
    c.eax = R32(c.eax + 0x988u);  // 00640E32 mov eax, [eax+0x988]
    Push(c, c.eax);  // 00640E38 push eax
    CallAt(c, R32(0x922540u), 0x00640E3F);  // 00640E39 call [0x00922540]
    c.eax = R32(0x921F04u);  // 00640E3F mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00640E44 add esp, 0x04
    if (c.eax != 0) {  // 00640E49 jz 0x00640E50
        c.eax = c.eax + 0x4u;  // 00640E4B add eax, 0x04
        goto loc_00640E52;  // 00640E4E jmp 0x00640E52
    }
    c.eax = 0u;  // 00640E50 xor eax, eax
loc_00640E52:
    c.eax = R32(c.eax);  // 00640E52 mov eax, [eax]
    Push(c, 0x99DA5545u);  // 00640E54 push 0x99DA5545
    Push(c, c.eax);  // 00640E59 push eax
    CallAt(c, R32(0x9221A4u), 0x00640E60);  // 00640E5A call [0x009221A4]
    c.ecx = R32(0x921F04u);  // 00640E60 mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x990u);  // 00640E66 mov esi, [ecx+0x990]
    Push(c, 0xCu);  // 00640E6C push 0x0C
    CallAt(c, R32(0x922928u), 0x00640E74);  // 00640E6E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00640E74 add esp, 0x0C
    if (c.eax != 0) {  // 00640E79 jz 0x00640E8D
        W32(c.eax, 0x7F5BA0u);  // 00640E7B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6081D0u);  // 00640E81 mov dword ptr [eax+0x04], 0x6081D0
        W32(c.eax + 0x8u, c.esi);  // 00640E88 mov [eax+0x08], esi
        goto loc_00640E8F;  // 00640E8B jmp 0x00640E8F
    }
    c.eax = 0u;  // 00640E8D xor eax, eax
loc_00640E8F:
    Push(c, 0x0u);  // 00640E8F push 0x00
    Push(c, c.eax);  // 00640E91 push eax
    Push(c, c.esi);  // 00640E92 push esi
    Push(c, 0x0u);  // 00640E93 push 0x00
    Push(c, 0x0u);  // 00640E95 push 0x00
    Push(c, 0x0u);  // 00640E97 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00640E9F);  // 00640E99 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00640E9F mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00640EA4 add esp, 0x18
    if (c.eax != 0) {  // 00640EA9 jz 0x00640EB0
        c.eax = c.eax + 0x4u;  // 00640EAB add eax, 0x04
        goto loc_00640EB2;  // 00640EAE jmp 0x00640EB2
    }
    c.eax = 0u;  // 00640EB0 xor eax, eax
loc_00640EB2:
    c.esi = R32(c.eax);  // 00640EB2 mov esi, [eax]
    Push(c, 0xCu);  // 00640EB4 push 0x0C
    CallAt(c, R32(0x922928u), 0x00640EBC);  // 00640EB6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00640EBC add esp, 0x04
    if (c.eax != 0) {  // 00640EC1 jz 0x00640ED5
        W32(c.eax, 0x7F5BA0u);  // 00640EC3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x63C340u);  // 00640EC9 mov dword ptr [eax+0x04], 0x63C340
        W32(c.eax + 0x8u, c.esi);  // 00640ED0 mov [eax+0x08], esi
        goto loc_00640ED7;  // 00640ED3 jmp 0x00640ED7
    }
    c.eax = 0u;  // 00640ED5 xor eax, eax
loc_00640ED7:
    Push(c, 0x0u);  // 00640ED7 push 0x00
    Push(c, c.eax);  // 00640ED9 push eax
    Push(c, c.esi);  // 00640EDA push esi
    Push(c, 0x0u);  // 00640EDB push 0x00
    Push(c, 0x0u);  // 00640EDD push 0x00
    Push(c, 0x0u);  // 00640EDF push 0x00
    CallAt(c, R32(0x92216Cu), 0x00640EE7);  // 00640EE1 call [0x0092216C]
    c.edx = R32(0x921F04u);  // 00640EE7 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 00640EED mov eax, [edx+0x960]
    Push(c, c.eax);  // 00640EF3 push eax
    CallAt(c, R32(0x92250Cu), 0x00640EFA);  // 00640EF4 call [0x0092250C]
    Push(c, 0x0u);  // 00640EFA push 0x00
    CallAt(c, 0x0011E540, 0x00640F01);  // 00640EFC call 0x0011E540
    c.esp = c.esp + 0x20u;  // 00640F01 add esp, 0x20
    Push(c, 0x7F5C28u);  // 00640F04 push 0x7F5C28
    c.ecx = c.esp + 0x8u;  // 00640F09 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00640F12);  // 00640F0D call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00640F12 xorps xmm0, xmm0
    c.ecx = R32(0x921F04u);  // 00640F15 mov ecx, [0x00921F04]
    Push(c, 0x0u);  // 00640F1B push 0x00
    c.esi = c.esp + 0xCu;  // 00640F1D lea esi, [esp+0x0C]
    Push(c, c.esi);  // 00640F21 push esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00640F22 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00640F28 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00640F2E movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00640F34 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00640F3A movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83F180u));  // 00640F40 movss xmm0, dword ptr [0x0083F180]
    c.esi = c.esp + 0x1Cu;  // 00640F48 lea esi, [esp+0x1C]
    Push(c, c.esi);  // 00640F4C push esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00640F4D movss [esp+0x28], xmm0
    c.edx = R32(c.ecx + 0x990u);  // 00640F53 mov edx, [ecx+0x990]
    c.ecx = R32(c.ecx + 0x960u);  // 00640F59 mov ecx, [ecx+0x960]
    Push(c, c.eax);  // 00640F5F push eax
    Push(c, c.edx);  // 00640F60 push edx
    Push(c, c.ecx);  // 00640F61 push ecx
    W32(c.esp + 0x40u, 0x0u);  // 00640F62 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9224F4u), 0x00640F70);  // 00640F6A call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00640F70 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00640F73 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00640F77 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00640F84);  // 00640F7F call 0x0011D640
    Push(c, 0x812150u);  // 00640F84 push 0x812150
    c.ecx = c.esp + 0x8u;  // 00640F89 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00640F92);  // 00640F8D call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00640F92 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x990u);  // 00640F97 mov eax, [eax+0x990]
    Push(c, 0x0u);  // 00640F9D push 0x00
    Push(c, 0x0u);  // 00640F9F push 0x00
    Push(c, 0x25635B90u);  // 00640FA1 push 0x25635B90
    c.ecx = c.esp + 0x10u;  // 00640FA6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00640FAA push ecx
    Push(c, c.eax);  // 00640FAB push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 00640FAC mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221E4u), 0x00640FBA);  // 00640FB4 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00640FBA add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00640FBD lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00640FC1 mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00640FC3 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00640FD0);  // 00640FCB call 0x0011D640
    c.edx = R32(0x921F04u);  // 00640FD0 mov edx, [0x00921F04]
    c.eax = 0x25635B90u;  // 00640FD6 mov eax, 0x25635B90
    Push(c, c.eax);  // 00640FDB push eax
    Push(c, c.ecx);  // 00640FDC push ecx
    c.ecx = R32(c.edx + 0x990u);  // 00640FDD mov ecx, [edx+0x990]
    c.eax = c.esp;  // 00640FE3 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00640FE5 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00640FE9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00640FF0);  // 00640FEB call 0x0011E570
    Push(c, c.esi);  // 00640FF0 push esi
    CallAt(c, R32(0x9221ECu), 0x00640FF7);  // 00640FF1 call [0x009221EC]
    Push(c, 0x3F800000u);  // 00640FF7 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00641001);  // 00640FFC call 0x0011E4F0
    c.edx = R32(0x921F04u);  // 00641001 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x990u);  // 00641007 mov eax, [edx+0x990]
    Push(c, c.eax);  // 0064100D push eax
    CallAt(c, R32(0x922880u), 0x00641014);  // 0064100E call [0x00922880]
    c.ecx = R32(0x921F04u);  // 00641014 mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x990u);  // 0064101A mov esi, [ecx+0x990]
    Push(c, 0xCu);  // 00641020 push 0x0C
    CallAt(c, R32(0x922928u), 0x00641028);  // 00641022 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00641028 add esp, 0x18
    if (c.eax != 0) {  // 0064102D jz 0x00641041
        W32(c.eax, 0x7F5BA0u);  // 0064102F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x638A00u);  // 00641035 mov dword ptr [eax+0x04], 0x638A00
        W32(c.eax + 0x8u, c.esi);  // 0064103C mov [eax+0x08], esi
        goto loc_00641043;  // 0064103F jmp 0x00641043
    }
    c.eax = 0u;  // 00641041 xor eax, eax
loc_00641043:
    Push(c, 0x0u);  // 00641043 push 0x00
    Push(c, c.eax);  // 00641045 push eax
    Push(c, c.esi);  // 00641046 push esi
    Push(c, 0x0u);  // 00641047 push 0x00
    Push(c, 0x0u);  // 00641049 push 0x00
    Push(c, 0x0u);  // 0064104B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00641053);  // 0064104D call [0x0092216C]
    c.edx = R32(0x921F04u);  // 00641053 mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x990u);  // 00641059 mov esi, [edx+0x990]
    Push(c, 0xCu);  // 0064105F push 0x0C
    CallAt(c, R32(0x922928u), 0x00641067);  // 00641061 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00641067 add esp, 0x1C
    if (c.eax != 0) {  // 0064106C jz 0x00641080
        W32(c.eax, 0x7F5BA0u);  // 0064106E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60ADE0u);  // 00641074 mov dword ptr [eax+0x04], 0x60ADE0
        W32(c.eax + 0x8u, c.esi);  // 0064107B mov [eax+0x08], esi
        goto loc_00641082;  // 0064107E jmp 0x00641082
    }
    c.eax = 0u;  // 00641080 xor eax, eax
loc_00641082:
    Push(c, 0x0u);  // 00641082 push 0x00
    Push(c, c.eax);  // 00641084 push eax
    Push(c, c.esi);  // 00641085 push esi
    Push(c, 0x0u);  // 00641086 push 0x00
    Push(c, 0x0u);  // 00641088 push 0x00
    Push(c, 0x0u);  // 0064108A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00641092);  // 0064108C call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 00641092 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00641096 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00641099 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006410A0 pop esi
    c.esp = c.esp + 0x28u;  // 006410A1 add esp, 0x28
    return Ret(c);  // 006410A4 ret
}

// BroLvl_piano_lupo_WaitExact_6539A0 (006539A0): a piece of FUN_006532e0 (+0x6C0); the texts intro_truck2, ev1_truck2, gmc_truck, script_model, c_1stInfsic_01, driver, tag_driver, vehicle_explode, v_GMCtruck_cover_d1; calls Scr_WaitExact, ScriptString_FromText, ScriptString_Copy, BroLvl_piano_lupo_VehicleEventThread, ScriptString_Release, ScrHandle_GetString2C40, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, Scr_WaitTill; the script interface's 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x922674, 0x922C44, 0x9225F0, 0x9224F4, 0x922928, 0x92216C, 0x9221DC, 0x922548, 0x922540; an SEH frame
void BroLvl_piano_lupo_WaitExact_6539A0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006539A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006539A6 push 0xFFFFFFFF
    Push(c, 0x357EEEu);  // 006539A8 push 0x357EEE
    Push(c, c.eax);  // 006539AD push eax
    W32(c.fs_base, c.esp);  // 006539AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006539B5 sub esp, 0x2C
    Push(c, c.ebx);  // 006539B8 push ebx
    Push(c, c.esi);  // 006539B9 push esi
    Push(c, c.edi);  // 006539BA push edi
    Push(c, 0x41FA0000u);  // 006539BB push 0x41FA0000
    CallAt(c, 0x0011E4B0, 0x006539C5);  // 006539C0 call 0x0011E4B0
    c.eax = R32(0x921F04u);  // 006539C5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 006539CA add esp, 0x04
    if (c.eax != 0) {  // 006539CF jz 0x006539D6
        c.esi = c.eax + 0x4u;  // 006539D1 lea esi, [eax+0x04]
        goto loc_006539D8;  // 006539D4 jmp 0x006539D8
    }
    c.esi = 0u;  // 006539D6 xor esi, esi
loc_006539D8:
    Push(c, c.ecx);  // 006539D8 push ecx
    W32(c.esp + 0x18u, c.esp);  // 006539D9 mov [esp+0x18], esp
    c.eax = c.esp;  // 006539DD mov eax, esp
    Push(c, c.ecx);  // 006539DF push ecx
    c.ecx = c.esp;  // 006539E0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006539E2 mov [esp+0x1C], esp
    Push(c, 0x810780u);  // 006539E6 push 0x810780
    W32(c.eax, 0x1u);  // 006539EB mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x006539F6);  // 006539F1 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 006539F6 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 006539FB mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 00653A01 push eax
    Push(c, c.ecx);  // 00653A02 push ecx
    Push(c, c.ecx);  // 00653A03 push ecx
    c.ecx = c.esp;  // 00653A04 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00653A06 mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 00653A0A push 0x922E90
    W32(c.esp + 0x58u, 0x0u);  // 00653A0F mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D5E0, 0x00653A1C);  // 00653A17 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 00653A1C mov edx, [0x00922EA4]
    c.eax = 0x493E0u;  // 00653A22 mov eax, 0x493E0
    Push(c, c.eax);  // 00653A27 push eax
    Push(c, c.edx);  // 00653A28 push edx
    Push(c, c.ecx);  // 00653A29 push ecx
    c.ecx = c.esp;  // 00653A2A mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00653A2C mov [esp+0x38], esp
    Push(c, 0x812CB8u);  // 00653A30 push 0x812CB8
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00653A35 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011EB50, 0x00653A3F);  // 00653A3A call 0x0011EB50
    Push(c, c.ecx);  // 00653A3F push ecx
    c.ecx = c.esp;  // 00653A40 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00653A42 mov [esp+0x40], esp
    Push(c, 0x811A98u);  // 00653A46 push 0x811A98
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00653A4B mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011EB50, 0x00653A55);  // 00653A50 call 0x0011EB50
    Push(c, c.ecx);  // 00653A55 push ecx
    c.ecx = R32(c.esi);  // 00653A56 mov ecx, [esi]
    c.eax = c.esp;  // 00653A58 mov eax, esp
    c.edx = c.esp + 0x3Cu;  // 00653A5A lea edx, [esp+0x3C]
    W32(c.esp + 0x44u, c.esp);  // 00653A5E mov [esp+0x44], esp
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00653A62 or ebx, 0xFFFFFFFF
    Push(c, c.edx);  // 00653A65 push edx
    W32(c.eax, c.ecx);  // 00653A66 mov [eax], ecx
    W32(c.esp + 0x6Cu, c.ebx);  // 00653A68 mov [esp+0x6C], ebx
    CallAt(c, 0x006397F0, 0x00653A71);  // 00653A6C call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 00653A71 add esp, 0x2C
    Push(c, 0x83AB98u);  // 00653A74 push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 00653A79 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00653A82);  // 00653A7D call 0x0011EB50
    c.edi = R32(c.esp + 0x14u);  // 00653A82 mov edi, [esp+0x14]
    c.eax = c.esp + 0x2Cu;  // 00653A86 lea eax, [esp+0x2C]
    Push(c, c.edi);  // 00653A8A push edi
    Push(c, c.eax);  // 00653A8B push eax
    W32(c.esp + 0x48u, 0x3u);  // 00653A8C mov dword ptr [esp+0x48], 0x03
    CallAt(c, R32(0x922B20u), 0x00653A9A);  // 00653A94 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00653A9A mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00653A9C mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00653AA0 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00653AA3 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00653AA7 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00653AAA push 0x00
    c.ecx = c.esp + 0x2Cu;  // 00653AAC lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00653AB0 push ecx
    c.edx = c.esp + 0x1Cu;  // 00653AB1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00653AB5 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 00653AB6 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222F0u), 0x00653AC0);  // 00653ABA call [0x009222F0]
    c.esi = c.eax;  // 00653AC0 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00653AC2 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00653AC5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x14u, c.esi);  // 00653AC9 mov [esp+0x14], esi
    W32(c.esp + 0x40u, c.ebx);  // 00653ACD mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x00653AD6);  // 00653AD1 call 0x0011D640
    c.eax = c.esp + 0x2Cu;  // 00653AD6 lea eax, [esp+0x2C]
    Push(c, c.edi);  // 00653ADA push edi
    Push(c, c.eax);  // 00653ADB push eax
    CallAt(c, R32(0x922BA0u), 0x00653AE2);  // 00653ADC call [0x00922BA0]
    c.edx = R32(c.eax);  // 00653AE2 mov edx, [eax]
    Push(c, c.ecx);  // 00653AE4 push ecx
    c.ecx = c.esp;  // 00653AE5 mov ecx, esp
    W32(c.ecx, c.edx);  // 00653AE7 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00653AE9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00653AEC mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00653AEF mov [ecx+0x04], edx
    Push(c, c.esi);  // 00653AF2 push esi
    W32(c.ecx + 0x8u, c.eax);  // 00653AF3 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00653AFC);  // 00653AF6 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00653AFC add esp, 0x10
    Push(c, 0x80CFF4u);  // 00653AFF push 0x80CFF4
    c.ecx = c.esp + 0x10u;  // 00653B04 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00653B0D);  // 00653B08 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 00653B0D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00653B11 push ecx
    Push(c, c.esi);  // 00653B12 push esi
    W32(c.esp + 0x48u, 0x4u);  // 00653B13 mov dword ptr [esp+0x48], 0x04
    CallAt(c, R32(0x922674u), 0x00653B21);  // 00653B1B call [0x00922674]
    c.esp = c.esp + 0x8u;  // 00653B21 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00653B24 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebx);  // 00653B28 mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x00653B31);  // 00653B2C call 0x0011D640
    Push(c, 0x7FC068u);  // 00653B31 push 0x7FC068
    c.ecx = c.esp + 0x10u;  // 00653B36 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00653B3F);  // 00653B3A call 0x0011EB50
    Push(c, c.ecx);  // 00653B3F push ecx
    c.edx = c.esp + 0x10u;  // 00653B40 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00653B44 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00653B46 mov [esp+0x20], esp
    Push(c, c.edx);  // 00653B4A push edx
    W32(c.esp + 0x48u, 0x5u);  // 00653B4B mov dword ptr [esp+0x48], 0x05
    CallAt(c, 0x0011D5E0, 0x00653B58);  // 00653B53 call 0x0011D5E0
    Push(c, c.esi);  // 00653B58 push esi
    CallAt(c, R32(0x922C44u), 0x00653B5F);  // 00653B59 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00653B5F add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00653B62 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebx);  // 00653B66 mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x00653B6F);  // 00653B6A call 0x0011D640
    c.eax = c.esp + 0xCu;  // 00653B6F lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00653B73 push eax
    c.ecx = c.esp + 0x18u;  // 00653B74 lea ecx, [esp+0x18]
    CallAt(c, 0x0011A170, 0x00653B7D);  // 00653B78 call 0x0011A170
    Push(c, c.eax);  // 00653B7D push eax
    c.ecx = c.esp + 0x20u;  // 00653B7E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00653B82 push ecx
    W32(c.esp + 0x48u, 0x6u);  // 00653B83 mov dword ptr [esp+0x48], 0x06
    CallAt(c, 0x0011D8B0, 0x00653B90);  // 00653B8B call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 00653B90 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00653B96 add esp, 0x08
    Push(c, c.eax);  // 00653B99 push eax
    c.ecx = c.ecx + 0x238u;  // 00653B9A add ecx, 0x238
    CallAt(c, 0x00461120, 0x00653BA5);  // 00653BA0 call 0x00461120
    Push(c, c.eax);  // 00653BA5 push eax
    Push(c, c.esi);  // 00653BA6 push esi
    CallAt(c, R32(0x9225F0u), 0x00653BAD);  // 00653BA7 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00653BAD add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00653BB0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebx);  // 00653BB4 mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x00653BBD);  // 00653BB8 call 0x0011D640
    Push(c, 0x7F5C28u);  // 00653BBD push 0x7F5C28
    c.ecx = c.esp + 0x10u;  // 00653BC2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00653BCB);  // 00653BC6 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00653BCB xorps xmm0, xmm0
    Push(c, 0x0u);  // 00653BCE push 0x00
    c.edx = c.esp + 0x24u;  // 00653BD0 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00653BD4 push edx
    c.eax = c.esp + 0x34u;  // 00653BD5 lea eax, [esp+0x34]
    W32(c.esp + 0x48u, 0x7u);  // 00653BD9 mov dword ptr [esp+0x48], 0x07
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00653BE1 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00653BE7 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00653BED movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00653BF3 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00653BF9 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00653BFF movss [esp+0x3C], xmm0
    Push(c, c.eax);  // 00653C05 push eax
    c.ecx = c.esp + 0x18u;  // 00653C06 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00653C0A push ecx
    Push(c, c.edi);  // 00653C0B push edi
    Push(c, c.esi);  // 00653C0C push esi
    CallAt(c, R32(0x9224F4u), 0x00653C13);  // 00653C0D call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00653C13 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 00653C16 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebx);  // 00653C1A mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x00653C23);  // 00653C1E call 0x0011D640
    Push(c, 0x10u);  // 00653C23 push 0x10
    CallAt(c, R32(0x922928u), 0x00653C2B);  // 00653C25 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00653C2B add esp, 0x04
    if (c.eax != 0) {  // 00653C30 jz 0x00653C47
        W32(c.eax, 0x7F4A28u);  // 00653C32 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x64C310u);  // 00653C38 mov dword ptr [eax+0x04], 0x64C310
        W32(c.eax + 0x8u, c.esi);  // 00653C3F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00653C42 mov [eax+0x0C], edi
        goto loc_00653C49;  // 00653C45 jmp 0x00653C49
    }
    c.eax = 0u;  // 00653C47 xor eax, eax
loc_00653C49:
    Push(c, 0x0u);  // 00653C49 push 0x00
    Push(c, c.eax);  // 00653C4B push eax
    Push(c, c.esi);  // 00653C4C push esi
    Push(c, 0x0u);  // 00653C4D push 0x00
    Push(c, 0x0u);  // 00653C4F push 0x00
    Push(c, 0x0u);  // 00653C51 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00653C59);  // 00653C53 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00653C59 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00653C5E add esp, 0x18
    if (c.eax != 0) {  // 00653C63 jz 0x00653C6A
        c.ecx = c.eax + 0x4u;  // 00653C65 lea ecx, [eax+0x04]
        goto loc_00653C6C;  // 00653C68 jmp 0x00653C6C
    }
    c.ecx = 0u;  // 00653C6A xor ecx, ecx
loc_00653C6C:
    c.edx = R32(c.ecx);  // 00653C6C mov edx, [ecx]
    c.eax = 0xA581B0E9u;  // 00653C6E mov eax, 0xA581B0E9
    Push(c, c.eax);  // 00653C73 push eax
    Push(c, c.ecx);  // 00653C74 push ecx
    c.eax = c.esp;  // 00653C75 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00653C77 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00653C7B mov [eax], edx
    CallAt(c, 0x0011E570, 0x00653C82);  // 00653C7D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00653C82 add esp, 0x08
    Push(c, 0x7F4E40u);  // 00653C85 push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 00653C8A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00653C93);  // 00653C8E call 0x0011EB50
    Push(c, 0x0u);  // 00653C93 push 0x00
    Push(c, 0x0u);  // 00653C95 push 0x00
    Push(c, 0x0u);  // 00653C97 push 0x00
    c.eax = c.esp + 0x18u;  // 00653C99 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00653C9D push eax
    Push(c, c.edi);  // 00653C9E push edi
    W32(c.esp + 0x54u, 0x8u);  // 00653C9F mov dword ptr [esp+0x54], 0x08
    CallAt(c, R32(0x9221DCu), 0x00653CAD);  // 00653CA7 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00653CAD add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00653CB0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebx);  // 00653CB4 mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x00653CBD);  // 00653CB8 call 0x0011D640
    Push(c, 0x811198u);  // 00653CBD push 0x811198
    c.ecx = c.esp + 0x14u;  // 00653CC2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00653CCB);  // 00653CC6 call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 00653CCB mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x844u);  // 00653CD1 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 00653CD7 push eax
    c.edx = c.esp + 0x14u;  // 00653CD8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00653CDC push edx
    Push(c, c.edi);  // 00653CDD push edi
    W32(c.esp + 0x4Cu, 0x9u);  // 00653CDE mov dword ptr [esp+0x4C], 0x09
    CallAt(c, R32(0x922548u), 0x00653CEC);  // 00653CE6 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00653CEC add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00653CEF lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebx);  // 00653CF3 mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x00653CFC);  // 00653CF7 call 0x0011D640
    Push(c, c.esi);  // 00653CFC push esi
    CallAt(c, R32(0x922540u), 0x00653D03);  // 00653CFD call [0x00922540]
    c.eax = R32(0x921F04u);  // 00653D03 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00653D08 add esp, 0x04
    if (c.eax != 0) {  // 00653D0D jz 0x00653D14
        c.ecx = c.eax + 0x4u;  // 00653D0F lea ecx, [eax+0x04]
        goto loc_00653D16;  // 00653D12 jmp 0x00653D16
    }
    c.ecx = 0u;  // 00653D14 xor ecx, ecx
loc_00653D16:
    c.eax = 0xD981F7EBu;  // 00653D16 mov eax, 0xD981F7EB
    Push(c, c.eax);  // 00653D1B push eax
    Push(c, c.ecx);  // 00653D1C push ecx
    c.ecx = R32(c.ecx);  // 00653D1D mov ecx, [ecx]
    c.eax = c.esp;  // 00653D1F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00653D21 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00653D25 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00653D2C);  // 00653D27 call 0x0011E570
    Push(c, c.edi);  // 00653D2C push edi
    CallAt(c, R32(0x922540u), 0x00653D33);  // 00653D2D call [0x00922540]
    c.ecx = R32(c.esp + 0x44u);  // 00653D33 mov ecx, [esp+0x44]
    c.esp = c.esp + 0xCu;  // 00653D37 add esp, 0x0C
    c.edi = Pop(c);  // 00653D3A pop edi
    c.esi = Pop(c);  // 00653D3B pop esi
    W32(c.fs_base, c.ecx);  // 00653D3C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00653D43 pop ebx
    c.esp = c.esp + 0x38u;  // 00653D44 add esp, 0x38
    return Ret(c);  // 00653D47 ret
}

// BroLvl_piano_lupo_ObjectivesStart_WaitExact_65C1A0 (0065C1A0): the texts truck_killer, truck_killer2, stuka, objectives start, player_on_vehicle, ev1_deserter; calls Scr_WaitExact, ScriptString_FromRep, ScriptString_FromText, ScriptString_Copy, BroLvl_piano_lupo_VehicleEventThread, DynArray_ReserveString_PROLOGUE, ScriptString_Assign, ScrNative_Call4AAA0Empty, Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE, Scr_HashName, ScrWait_NotifyName, ScriptString_Release; the script interface's 0x9221A4, 0x922928, 0x92216C, 0x922568, 0x9221C4, 0x922540; an SEH frame
void BroLvl_piano_lupo_ObjectivesStart_WaitExact_65C1A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0065C1A0 push 0xFFFFFFFF
    Push(c, 0x358548u);  // 0065C1A2 push 0x358548
    c.eax = R32(c.fs_base);  // 0065C1A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065C1AD push eax
    W32(c.fs_base, c.esp);  // 0065C1AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0065C1B5 sub esp, 0x18
    Push(c, c.esi);  // 0065C1B8 push esi
    Push(c, 0x40000000u);  // 0065C1B9 push 0x40000000
    CallAt(c, 0x0011E4B0, 0x0065C1C3);  // 0065C1BE call 0x0011E4B0
    c.esp = c.esp + 0x4u;  // 0065C1C3 add esp, 0x04
    Push(c, 0x0u);  // 0065C1C6 push 0x00
    c.ecx = c.esp + 0x18u;  // 0065C1C8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5D0, 0x0065C1D1);  // 0065C1CC call 0x0011D5D0
    Push(c, c.ecx);  // 0065C1D1 push ecx
    W32(c.esp + 0x14u, c.esp);  // 0065C1D2 mov [esp+0x14], esp
    c.eax = c.esp;  // 0065C1D6 mov eax, esp
    Push(c, c.ecx);  // 0065C1D8 push ecx
    c.ecx = c.esp;  // 0065C1D9 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0065C1DB mov [esp+0x18], esp
    Push(c, 0x810830u);  // 0065C1DF push 0x810830
    W32(c.esp + 0x30u, 0x0u);  // 0065C1E4 mov dword ptr [esp+0x30], 0x00
    W32(c.eax, 0x1u);  // 0065C1EC mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0065C1F7);  // 0065C1F2 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0065C1F7 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0065C1FC mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0065C202 push eax
    Push(c, c.ecx);  // 0065C203 push ecx
    Push(c, c.ecx);  // 0065C204 push ecx
    c.ecx = c.esp;  // 0065C205 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0065C207 mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 0065C20B push 0x922E90
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0065C210 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D5E0, 0x0065C21A);  // 0065C215 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0065C21A mov edx, [0x00922EA4]
    c.eax = 0x2710u;  // 0065C220 mov eax, 0x2710
    Push(c, c.eax);  // 0065C225 push eax
    Push(c, c.edx);  // 0065C226 push edx
    Push(c, c.ecx);  // 0065C227 push ecx
    c.ecx = c.esp;  // 0065C228 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0065C22A mov [esp+0x28], esp
    Push(c, 0x8132CCu);  // 0065C22E push 0x8132CC
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0065C233 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011EB50, 0x0065C23D);  // 0065C238 call 0x0011EB50
    Push(c, c.ecx);  // 0065C23D push ecx
    c.ecx = c.esp;  // 0065C23E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0065C240 mov [esp+0x28], esp
    Push(c, 0x7F4970u);  // 0065C244 push 0x7F4970
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 0065C249 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011EB50, 0x0065C253);  // 0065C24E call 0x0011EB50
    Push(c, c.ecx);  // 0065C253 push ecx
    c.ecx = R32(c.esp + 0x54u);  // 0065C254 mov ecx, [esp+0x54]
    c.eax = c.esp;  // 0065C258 mov eax, esp
    c.edx = c.esp + 0x54u;  // 0065C25A lea edx, [esp+0x54]
    W32(c.esp + 0x38u, c.esp);  // 0065C25E mov [esp+0x38], esp
    Push(c, c.edx);  // 0065C262 push edx
    W32(c.eax, c.ecx);  // 0065C263 mov [eax], ecx
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 0065C265 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x006397F0, 0x0065C26F);  // 0065C26A call 0x006397F0
    c.esi = R32(0x921F04u);  // 0065C26F mov esi, [0x00921F04]
    c.eax = R32(c.esi + 0x984u);  // 0065C275 mov eax, [esi+0x984]
    c.esi = c.esi + 0x97Cu;  // 0065C27B add esi, 0x97C
    c.esp = c.esp + 0x2Cu;  // 0065C281 add esp, 0x2C
    if (c.eax <= 0x1u) {  // 0065C287 jnbe 0x0065C294
        Push(c, 0x5u);  // 0065C289 push 0x05
        Push(c, 0x2u);  // 0065C28B push 0x02
        c.ecx = c.esi;  // 0065C28D mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0065C294);  // 0065C28F call 0x0045C2E0
    }
    c.esi = R32(c.esi);  // 0065C294 mov esi, [esi]
    c.ecx = R32(0x921F04u);  // 0065C296 mov ecx, [0x00921F04]
    c.esi = c.esi + 0x4u;  // 0065C29C add esi, 0x04
    Push(c, c.esi);  // 0065C29F push esi
    c.ecx = c.ecx + 0x4B0u;  // 0065C2A0 add ecx, 0x4B0
    CallAt(c, 0x0011D600, 0x0065C2AB);  // 0065C2A6 call 0x0011D600
    c.esi = R32(0x921F04u);  // 0065C2AB mov esi, [0x00921F04]
    c.eax = R32(c.esi + 0x984u);  // 0065C2B1 mov eax, [esi+0x984]
    c.esi = c.esi + 0x97Cu;  // 0065C2B7 add esi, 0x97C
    if (c.eax <= 0x1u) {  // 0065C2C0 jnbe 0x0065C2CD
        Push(c, 0x5u);  // 0065C2C2 push 0x05
        Push(c, 0x2u);  // 0065C2C4 push 0x02
        c.ecx = c.esi;  // 0065C2C6 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0065C2CD);  // 0065C2C8 call 0x0045C2E0
    }
    c.eax = R32(c.esi);  // 0065C2CD mov eax, [esi]
    c.ecx = R32(0x921F04u);  // 0065C2CF mov ecx, [0x00921F04]
    c.eax = c.eax + 0x4u;  // 0065C2D5 add eax, 0x04
    Push(c, c.eax);  // 0065C2D8 push eax
    c.ecx = c.ecx + 0x358u;  // 0065C2D9 add ecx, 0x358
    CallAt(c, 0x0011D600, 0x0065C2E4);  // 0065C2DF call 0x0011D600
    c.esi = R32(c.esp + 0x2Cu);  // 0065C2E4 mov esi, [esp+0x2C]
    Push(c, c.ecx);  // 0065C2E8 push ecx
    c.eax = c.esp;  // 0065C2E9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0065C2EB mov [esp+0x14], esp
    Push(c, c.ecx);  // 0065C2EF push ecx
    W32(c.eax, 0x2u);  // 0065C2F0 mov dword ptr [eax], 0x02
    c.eax = c.esp;  // 0065C2F6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0065C2F8 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0065C2FC mov [eax], esi
    CallAt(c, 0x001522E0, 0x0065C303);  // 0065C2FE call 0x001522E0
    Push(c, 0x40FB3333u);  // 0065C303 push 0x40FB3333
    CallAt(c, 0x0011E4B0, 0x0065C30D);  // 0065C308 call 0x0011E4B0
    c.eax = R32(0x921F04u);  // 0065C30D mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0065C312 add esp, 0x0C
    if (c.eax != 0) {  // 0065C317 jz 0x0065C31E
        c.eax = c.eax + 0x4u;  // 0065C319 add eax, 0x04
        goto loc_0065C320;  // 0065C31C jmp 0x0065C320
    }
    c.eax = 0u;  // 0065C31E xor eax, eax
loc_0065C320:
    c.eax = R32(c.eax);  // 0065C320 mov eax, [eax]
    Push(c, 0x95AF6204u);  // 0065C322 push 0x95AF6204
    Push(c, c.eax);  // 0065C327 push eax
    CallAt(c, R32(0x9221A4u), 0x0065C32E);  // 0065C328 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0065C32E add esp, 0x08
    LoadSS(c, 0, R32(0x83EB24u));  // 0065C331 movss xmm0, dword ptr [0x0083EB24]
    c.eax = c.esp + 0x2Cu;  // 0065C339 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0065C33D push eax
    c.ecx = c.esp + 0x8u;  // 0065C33E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0065C342 push ecx
    c.edx = c.esp + 0x10u;  // 0065C343 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0065C347 push edx
    c.eax = c.esp + 0x18u;  // 0065C348 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0065C34C push eax
    c.ecx = c.esp + 0x20u;  // 0065C34D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0065C351 push ecx
    Push(c, 0x922EBCu);  // 0065C352 push 0x922EBC
    Push(c, c.ecx);  // 0065C357 push ecx
    c.eax = c.esp;  // 0065C358 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0065C35A mov [esp+0x34], esp
    Push(c, 0x171920u);  // 0065C35E push 0x171920
    Push(c, 0x0u);  // 0065C363 push 0x00
    Push(c, 0x0u);  // 0065C365 push 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0065C367 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EB94u));  // 0065C36D movss xmm0, dword ptr [0x0083EB94]
    Push(c, 0x0u);  // 0065C375 push 0x00
    Push(c, 0x0u);  // 0065C377 push 0x00
    W32(c.esp + 0x5Cu, 0x32u);  // 0065C379 mov dword ptr [esp+0x5C], 0x32
    W32(c.esp + 0x34u, 0x78u);  // 0065C381 mov dword ptr [esp+0x34], 0x78
    W32(c.esp + 0x38u, 0x80u);  // 0065C389 mov dword ptr [esp+0x38], 0x80
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0065C391 movss [esp+0x40], xmm0
    W32(c.eax, c.esi);  // 0065C397 mov [eax], esi
    CallAt(c, 0x0045B8F0, 0x0065C39E);  // 0065C399 call 0x0045B8F0
    c.eax = R32(0x921F04u);  // 0065C39E mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 0065C3A3 add esp, 0x30
    if (c.eax != 0) {  // 0065C3A8 jz 0x0065C3AF
        c.esi = c.eax + 0x4u;  // 0065C3AA lea esi, [eax+0x04]
        goto loc_0065C3B1;  // 0065C3AD jmp 0x0065C3B1
    }
    c.esi = 0u;  // 0065C3AF xor esi, esi
loc_0065C3B1:
    c.edx = c.esp + 0x2Cu;  // 0065C3B1 lea edx, [esp+0x2C]
    Push(c, 0x813294u);  // 0065C3B5 push 0x813294
    Push(c, c.edx);  // 0065C3BA push edx
    CallAt(c, 0x0011D890, 0x0065C3C0);  // 0065C3BB call 0x0011D890
    c.eax = R32(c.eax);  // 0065C3C0 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0065C3C2 mov ecx, [esi]
    Push(c, c.eax);  // 0065C3C4 push eax
    Push(c, c.ecx);  // 0065C3C5 push ecx
    CallAt(c, R32(0x9221A4u), 0x0065C3CC);  // 0065C3C6 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0065C3CC mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0065C3D1 add esp, 0x10
    if (c.eax != 0) {  // 0065C3D6 jz 0x0065C3DD
        c.eax = c.eax + 0x4u;  // 0065C3D8 add eax, 0x04
        goto loc_0065C3DF;  // 0065C3DB jmp 0x0065C3DF
    }
    c.eax = 0u;  // 0065C3DD xor eax, eax
loc_0065C3DF:
    c.esi = R32(c.eax);  // 0065C3DF mov esi, [eax]
    Push(c, 0xCu);  // 0065C3E1 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065C3E9);  // 0065C3E3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065C3E9 add esp, 0x04
    if (c.eax != 0) {  // 0065C3EE jz 0x0065C402
        W32(c.eax, 0x7F5BA0u);  // 0065C3F0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x65A310u);  // 0065C3F6 mov dword ptr [eax+0x04], 0x65A310
        W32(c.eax + 0x8u, c.esi);  // 0065C3FD mov [eax+0x08], esi
        goto loc_0065C404;  // 0065C400 jmp 0x0065C404
    }
    c.eax = 0u;  // 0065C402 xor eax, eax
loc_0065C404:
    Push(c, 0x0u);  // 0065C404 push 0x00
    Push(c, c.eax);  // 0065C406 push eax
    Push(c, c.esi);  // 0065C407 push esi
    Push(c, 0x0u);  // 0065C408 push 0x00
    Push(c, 0x0u);  // 0065C40A push 0x00
    Push(c, 0x0u);  // 0065C40C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065C414);  // 0065C40E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0065C414 add esp, 0x18
    Push(c, 0x83A9DCu);  // 0065C417 push 0x83A9DC
    Push(c, c.ecx);  // 0065C41C push ecx
    c.ecx = R32(0x921F04u);  // 0065C41D mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x990u);  // 0065C423 mov edx, [ecx+0x990]
    c.eax = c.esp;  // 0065C429 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0065C42B mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0065C42F mov [eax], edx
    CallAt(c, 0x0011E750, 0x0065C436);  // 0065C431 call 0x0011E750
    c.eax = R32(0x921F04u);  // 0065C436 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0065C43B add esp, 0x08
    if (c.eax != 0) {  // 0065C440 jz 0x0065C447
        c.eax = c.eax + 0x4u;  // 0065C442 add eax, 0x04
        goto loc_0065C449;  // 0065C445 jmp 0x0065C449
    }
    c.eax = 0u;  // 0065C447 xor eax, eax
loc_0065C449:
    c.eax = R32(c.eax);  // 0065C449 mov eax, [eax]
    Push(c, 0x1462D8B6u);  // 0065C44B push 0x1462D8B6
    Push(c, c.eax);  // 0065C450 push eax
    CallAt(c, R32(0x9221A4u), 0x0065C457);  // 0065C451 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0065C457 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x988u);  // 0065C45C mov eax, [eax+0x988]
    Push(c, c.eax);  // 0065C462 push eax
    CallAt(c, R32(0x922568u), 0x0065C469);  // 0065C463 call [0x00922568]
    c.esp = c.esp + 0xCu;  // 0065C469 add esp, 0x0C
    Push(c, 0x8132A8u);  // 0065C46C push 0x8132A8
    c.ecx = c.esp + 0x30u;  // 0065C471 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0065C47A);  // 0065C475 call 0x0011EB50
    Push(c, 0x0u);  // 0065C47A push 0x00
    Push(c, 0x0u);  // 0065C47C push 0x00
    Push(c, 0x0u);  // 0065C47E push 0x00
    c.ecx = c.esp + 0x38u;  // 0065C480 lea ecx, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 0065C484 push 0xD786B4C
    Push(c, c.ecx);  // 0065C489 push ecx
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 0065C48A mov byte ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221C4u), 0x0065C495);  // 0065C48F call [0x009221C4]
    Push(c, c.eax);  // 0065C495 push eax
    CallAt(c, R32(0x922540u), 0x0065C49C);  // 0065C496 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0065C49C add esp, 0x18
    c.ecx = c.esp + 0x2Cu;  // 0065C49F lea ecx, [esp+0x2C]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0065C4A3 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0065C4AD);  // 0065C4A8 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0065C4AD mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0065C4B4 jz 0x0065C4BB
        c.eax = c.eax + 0x4u;  // 0065C4B6 add eax, 0x04
        goto loc_0065C4BD;  // 0065C4B9 jmp 0x0065C4BD
    }
    c.eax = 0u;  // 0065C4BB xor eax, eax
loc_0065C4BD:
    c.esi = R32(c.eax);  // 0065C4BD mov esi, [eax]
    Push(c, 0xCu);  // 0065C4BF push 0x0C
    CallAt(c, R32(0x922928u), 0x0065C4C7);  // 0065C4C1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065C4C7 add esp, 0x04
    if (c.eax != 0) {  // 0065C4CC jz 0x0065C4E0
        W32(c.eax, 0x7F5BA0u);  // 0065C4CE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x640CA0u);  // 0065C4D4 mov dword ptr [eax+0x04], 0x640CA0
        W32(c.eax + 0x8u, c.esi);  // 0065C4DB mov [eax+0x08], esi
        goto loc_0065C4E2;  // 0065C4DE jmp 0x0065C4E2
    }
    c.eax = 0u;  // 0065C4E0 xor eax, eax
loc_0065C4E2:
    Push(c, 0x0u);  // 0065C4E2 push 0x00
    Push(c, c.eax);  // 0065C4E4 push eax
    Push(c, c.esi);  // 0065C4E5 push esi
    Push(c, 0x0u);  // 0065C4E6 push 0x00
    Push(c, 0x0u);  // 0065C4E8 push 0x00
    Push(c, 0x0u);  // 0065C4EA push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065C4F2);  // 0065C4EC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0065C4F2 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0065C4F5 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0065C4F9 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0065C506);  // 0065C501 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0065C506 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0065C50A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0065C511 pop esi
    c.esp = c.esp + 0x24u;  // 0065C512 add esp, 0x24
    return Ret(c);  // 0065C515 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0060FB40) { decomp::BroLvl_piano_lupo_Wait_60FB40(ctx); }
DECOMP_FUNC(00610D20) { decomp::BroLvl_piano_lupo_Ev6BazookaMan_WaitNotify_610D20(ctx); }
DECOMP_FUNC(00615C90) { decomp::BroLvl_piano_lupo_Ev8DoorOpenGoals_WaitTill_615C90(ctx); }
DECOMP_FUNC(0061FB50) { decomp::BroLvl_piano_lupo__event5_bazooka_guy_WaitNotify_61FB50(ctx); }
DECOMP_FUNC(006256E0) { decomp::BroLvl_piano_lupo_TankMg34Turret_WaitTill_6256E0(ctx); }
DECOMP_FUNC(0062C870) { decomp::BroLvl_piano_lupo_Event6CampAi_WaitOnObjectLoop_62C870(ctx); }
DECOMP_FUNC(00640CA0) { decomp::BroLvl_piano_lupo_SkipToEvent6PostBattle_WaitLoop_640CA0(ctx); }
DECOMP_FUNC(006539A0) { decomp::BroLvl_piano_lupo_WaitExact_6539A0(ctx); }
DECOMP_FUNC(0065C1A0) { decomp::BroLvl_piano_lupo_ObjectivesStart_WaitExact_65C1A0(ctx); }
