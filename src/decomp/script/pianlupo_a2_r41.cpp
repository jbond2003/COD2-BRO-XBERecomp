// script / PIANLUPO mission section, agent 2 round 41: pianlupo level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_pianlupo_EndOn_Wait_targetname (0060C1F0): calls the script interface's Scr_EndOn, Scr_Wait, the script interface's GScr_GetNode ("targetname", "ev4_sceneanim_node1"), the script interface's GScr_GetNode ("targetname", "ev4_sceneanim_node2"), the script interface's GScr_GetNode ("targetname", "ev4_sceneanim_node3"), the script interface's GScr_GetNode ("targetname", "ev4_sceneanim_node4"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport; sets to 1 the byte +0x90 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOn_Wait_targetname(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0060C1F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0060C1F6 push 0xFFFFFFFF
    Push(c, 0x3539C4u);  // 0060C1F8 push 0x3539C4
    Push(c, c.eax);  // 0060C1FD push eax
    c.eax = R32(0x921F04u);  // 0060C1FE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0060C203 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 0060C20A sub esp, 0x68
    ua = c.eax;
    Push(c, c.ebx);  // 0060C20F push ebx
    Push(c, c.ebp);  // 0060C210 push ebp
    Push(c, c.esi);  // 0060C211 push esi
    Push(c, c.edi);  // 0060C212 push edi
    if (ua != 0) {  // 0060C213 jz 0x0060C21A
        c.eax = c.eax + 0x4u;  // 0060C215 add eax, 0x04
        goto loc_0060C21C;  // 0060C218 jmp 0x0060C21C
    }
    c.eax = 0u;  // 0060C21A xor eax, eax
loc_0060C21C:
    c.eax = R32(c.eax);  // 0060C21C mov eax, [eax]
    Push(c, 0xD7E78ABDu);  // 0060C21E push 0xD7E78ABD
    Push(c, c.eax);  // 0060C223 push eax
    CallAt(c, R32(0x922188u), 0x0060C22A);  // 0060C224 call [0x00922188]
    Push(c, 0x41700000u);  // 0060C22A push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0060C234);  // 0060C22F call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0060C234 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0060C237 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0060C23C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0060C245);  // 0060C240 call 0x0011EB50
    Push(c, 0x80E7CCu);  // 0060C245 push 0x80E7CC
    c.ecx = c.esp + 0x14u;  // 0060C24A lea ecx, [esp+0x14]
    W32(c.esp + 0x84u, 0x0u);  // 0060C24E mov dword ptr [esp+0x84], 0x00
    CallAt(c, 0x0011EB50, 0x0060C25E);  // 0060C259 call 0x0011EB50
    Push(c, 0x0u);  // 0060C25E push 0x00
    Push(c, 0x0u);  // 0060C260 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060C262 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0060C266 push eax
    c.ecx = c.esp + 0x1Cu;  // 0060C267 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0060C26B push ecx
    W8(c.esp + 0x90u, uint8_t(0x1u));  // 0060C26C mov byte ptr [esp+0x90], 0x01
    CallAt(c, R32(0x9221CCu), 0x0060C27A);  // 0060C274 call [0x009221CC]
    c.ebp = c.eax;  // 0060C27A mov ebp, eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 0060C27C or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0060C27F add esp, 0x10
    if (c.ebp == c.esi) {  // 0060C284 jnz 0x0060C288
        c.ebp = 0u;  // 0060C286 xor ebp, ebp
    }
    c.ecx = c.esp + 0x10u;  // 0060C288 lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 0060C28C mov byte ptr [esp+0x80], 0x00
    CallAt(c, 0x0011D640, 0x0060C299);  // 0060C294 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0060C299 lea ecx, [esp+0x14]
    W32(c.esp + 0x80u, c.esi);  // 0060C29D mov [esp+0x80], esi
    CallAt(c, 0x0011D640, 0x0060C2A9);  // 0060C2A4 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0060C2A9 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0060C2AE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060C2B7);  // 0060C2B2 call 0x0011EB50
    Push(c, 0x80E7B8u);  // 0060C2B7 push 0x80E7B8
    c.ecx = c.esp + 0x18u;  // 0060C2BC lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, 0x2u);  // 0060C2C0 mov dword ptr [esp+0x84], 0x02
    CallAt(c, 0x0011EB50, 0x0060C2D0);  // 0060C2CB call 0x0011EB50
    Push(c, 0x0u);  // 0060C2D0 push 0x00
    Push(c, 0x0u);  // 0060C2D2 push 0x00
    c.edx = c.esp + 0x18u;  // 0060C2D4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0060C2D8 push edx
    c.eax = c.esp + 0x20u;  // 0060C2D9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0060C2DD push eax
    W8(c.esp + 0x90u, uint8_t(0x3u));  // 0060C2DE mov byte ptr [esp+0x90], 0x03
    CallAt(c, R32(0x9221CCu), 0x0060C2EC);  // 0060C2E6 call [0x009221CC]
    c.ebx = c.eax;  // 0060C2EC mov ebx, eax
    c.esp = c.esp + 0x10u;  // 0060C2EE add esp, 0x10
    if (c.ebx == c.esi) {  // 0060C2F3 jnz 0x0060C2F7
        c.ebx = 0u;  // 0060C2F5 xor ebx, ebx
    }
    c.ecx = c.esp + 0x14u;  // 0060C2F7 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 0060C2FB mov byte ptr [esp+0x80], 0x02
    CallAt(c, 0x0011D640, 0x0060C308);  // 0060C303 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0060C308 lea ecx, [esp+0x10]
    W32(c.esp + 0x80u, c.esi);  // 0060C30C mov [esp+0x80], esi
    CallAt(c, 0x0011D640, 0x0060C318);  // 0060C313 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0060C318 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0060C31D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060C326);  // 0060C321 call 0x0011EB50
    Push(c, 0x80E7A4u);  // 0060C326 push 0x80E7A4
    c.ecx = c.esp + 0x18u;  // 0060C32B lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, 0x4u);  // 0060C32F mov dword ptr [esp+0x84], 0x04
    CallAt(c, 0x0011EB50, 0x0060C33F);  // 0060C33A call 0x0011EB50
    Push(c, 0x0u);  // 0060C33F push 0x00
    Push(c, 0x0u);  // 0060C341 push 0x00
    c.ecx = c.esp + 0x18u;  // 0060C343 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0060C347 push ecx
    c.edx = c.esp + 0x20u;  // 0060C348 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0060C34C push edx
    W8(c.esp + 0x90u, uint8_t(0x5u));  // 0060C34D mov byte ptr [esp+0x90], 0x05
    CallAt(c, R32(0x9221CCu), 0x0060C35B);  // 0060C355 call [0x009221CC]
    c.edi = c.eax;  // 0060C35B mov edi, eax
    c.esp = c.esp + 0x10u;  // 0060C35D add esp, 0x10
    if (c.edi == c.esi) {  // 0060C362 jnz 0x0060C366
        c.edi = 0u;  // 0060C364 xor edi, edi
    }
    c.ecx = c.esp + 0x14u;  // 0060C366 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t(0x4u));  // 0060C36A mov byte ptr [esp+0x80], 0x04
    CallAt(c, 0x0011D640, 0x0060C377);  // 0060C372 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0060C377 lea ecx, [esp+0x10]
    W32(c.esp + 0x80u, c.esi);  // 0060C37B mov [esp+0x80], esi
    CallAt(c, 0x0011D640, 0x0060C387);  // 0060C382 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0060C387 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0060C38C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060C395);  // 0060C390 call 0x0011EB50
    Push(c, 0x80E790u);  // 0060C395 push 0x80E790
    c.ecx = c.esp + 0x18u;  // 0060C39A lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, 0x6u);  // 0060C39E mov dword ptr [esp+0x84], 0x06
    CallAt(c, 0x0011EB50, 0x0060C3AE);  // 0060C3A9 call 0x0011EB50
    Push(c, 0x0u);  // 0060C3AE push 0x00
    Push(c, 0x0u);  // 0060C3B0 push 0x00
    c.eax = c.esp + 0x18u;  // 0060C3B2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0060C3B6 push eax
    c.ecx = c.esp + 0x20u;  // 0060C3B7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0060C3BB push ecx
    W8(c.esp + 0x90u, uint8_t(0x7u));  // 0060C3BC mov byte ptr [esp+0x90], 0x07
    CallAt(c, R32(0x9221CCu), 0x0060C3CA);  // 0060C3C4 call [0x009221CC]
    c.esi = c.eax;  // 0060C3CA mov esi, eax
    c.esp = c.esp + 0x10u;  // 0060C3CC add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0060C3D2 jnz 0x0060C3D6
        c.esi = 0u;  // 0060C3D4 xor esi, esi
    }
    c.ecx = c.esp + 0x14u;  // 0060C3D6 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t(0x6u));  // 0060C3DA mov byte ptr [esp+0x80], 0x06
    CallAt(c, 0x0011D640, 0x0060C3E7);  // 0060C3E2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0060C3E7 lea ecx, [esp+0x10]
    W32(c.esp + 0x80u, 0xFFFFFFFFu);  // 0060C3EB mov dword ptr [esp+0x80], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060C3FB);  // 0060C3F6 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0060C3FB mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x938u);  // 0060C401 mov eax, [edx+0x938]
    if (int32_t(c.eax) > 0) {  // 0060C409 jle 0x0060C595
        c.eax = c.esp + 0x48u;  // 0060C40F lea eax, [esp+0x48]
        Push(c, c.ebp);  // 0060C413 push ebp
        Push(c, c.eax);  // 0060C414 push eax
        CallAt(c, R32(0x922AC0u), 0x0060C41B);  // 0060C415 call [0x00922AC0]
        c.ecx = R32(c.eax);  // 0060C41B mov ecx, [eax]
        W32(c.esp + 0x20u, c.ecx);  // 0060C41D mov [esp+0x20], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060C421 mov edx, [eax+0x04]
        W32(c.esp + 0x24u, c.edx);  // 0060C424 mov [esp+0x24], edx
        c.eax = R32(c.eax + 0x8u);  // 0060C428 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x5Cu;  // 0060C42B lea ecx, [esp+0x5C]
        Push(c, c.ebp);  // 0060C42F push ebp
        Push(c, c.ecx);  // 0060C430 push ecx
        W32(c.esp + 0x30u, c.eax);  // 0060C431 mov [esp+0x30], eax
        CallAt(c, R32(0x922AB8u), 0x0060C43B);  // 0060C435 call [0x00922AB8]
        c.edx = R32(c.eax);  // 0060C43B mov edx, [eax]
        W32(c.esp + 0x34u, c.edx);  // 0060C43D mov [esp+0x34], edx
        c.ecx = R32(c.eax + 0x4u);  // 0060C441 mov ecx, [eax+0x04]
        W32(c.esp + 0x38u, c.ecx);  // 0060C444 mov [esp+0x38], ecx
        c.edx = R32(c.eax + 0x8u);  // 0060C448 mov edx, [eax+0x08]
        Push(c, 0x1u);  // 0060C44B push 0x01
        W32(c.esp + 0x40u, c.edx);  // 0060C44D mov [esp+0x40], edx
        c.edx = R32(0x921F04u);  // 0060C451 mov edx, [0x00921F04]
        c.eax = c.esp + 0x2Cu;  // 0060C457 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0060C45B push eax
        c.eax = R32(c.edx + 0x8B8u);  // 0060C45C mov eax, [edx+0x8B8]
        c.ecx = c.esp + 0x3Cu;  // 0060C462 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0060C466 push ecx
        Push(c, c.eax);  // 0060C467 push eax
        CallAt(c, R32(0x9226F8u), 0x0060C46E);  // 0060C468 call [0x009226F8]
        c.ecx = c.esp + 0x74u;  // 0060C46E lea ecx, [esp+0x74]
        Push(c, c.ebx);  // 0060C472 push ebx
        Push(c, c.ecx);  // 0060C473 push ecx
        CallAt(c, R32(0x922AC0u), 0x0060C47A);  // 0060C474 call [0x00922AC0]
        c.edx = R32(c.eax);  // 0060C47A mov edx, [eax]
        W32(c.esp + 0x4Cu, c.edx);  // 0060C47C mov [esp+0x4C], edx
        c.ecx = R32(c.eax + 0x4u);  // 0060C480 mov ecx, [eax+0x04]
        W32(c.esp + 0x50u, c.ecx);  // 0060C483 mov [esp+0x50], ecx
        c.edx = R32(c.eax + 0x8u);  // 0060C487 mov edx, [eax+0x08]
        c.eax = c.esp + 0x70u;  // 0060C48A lea eax, [esp+0x70]
        Push(c, c.ebx);  // 0060C48E push ebx
        Push(c, c.eax);  // 0060C48F push eax
        W32(c.esp + 0x5Cu, c.edx);  // 0060C490 mov [esp+0x5C], edx
        CallAt(c, R32(0x922AB8u), 0x0060C49A);  // 0060C494 call [0x00922AB8]
        c.ecx = R32(c.eax);  // 0060C49A mov ecx, [eax]
        W32(c.esp + 0x48u, c.ecx);  // 0060C49C mov [esp+0x48], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060C4A0 mov edx, [eax+0x04]
        W32(c.esp + 0x4Cu, c.edx);  // 0060C4A3 mov [esp+0x4C], edx
        c.eax = R32(c.eax + 0x8u);  // 0060C4A7 mov eax, [eax+0x08]
        Push(c, 0x1u);  // 0060C4AA push 0x01
        W32(c.esp + 0x54u, c.eax);  // 0060C4AC mov [esp+0x54], eax
        c.eax = R32(0x921F04u);  // 0060C4B0 mov eax, [0x00921F04]
        c.ecx = c.esp + 0x58u;  // 0060C4B5 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0060C4B9 push ecx
        c.ecx = R32(c.eax + 0x880u);  // 0060C4BA mov ecx, [eax+0x880]
        c.edx = c.esp + 0x50u;  // 0060C4C0 lea edx, [esp+0x50]
        Push(c, c.edx);  // 0060C4C4 push edx
        Push(c, c.ecx);  // 0060C4C5 push ecx
        CallAt(c, R32(0x9226F8u), 0x0060C4CC);  // 0060C4C6 call [0x009226F8]
        c.esp = c.esp + 0x40u;  // 0060C4CC add esp, 0x40
        c.edx = c.esp + 0x54u;  // 0060C4CF lea edx, [esp+0x54]
        Push(c, c.edi);  // 0060C4D3 push edi
        Push(c, c.edx);  // 0060C4D4 push edx
        CallAt(c, R32(0x922AC0u), 0x0060C4DB);  // 0060C4D5 call [0x00922AC0]
        c.ecx = R32(c.eax);  // 0060C4DB mov ecx, [eax]
        W32(c.esp + 0x2Cu, c.ecx);  // 0060C4DD mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060C4E1 mov edx, [eax+0x04]
        W32(c.esp + 0x30u, c.edx);  // 0060C4E4 mov [esp+0x30], edx
        c.eax = R32(c.eax + 0x8u);  // 0060C4E8 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x50u;  // 0060C4EB lea ecx, [esp+0x50]
        Push(c, c.edi);  // 0060C4EF push edi
        Push(c, c.ecx);  // 0060C4F0 push ecx
        W32(c.esp + 0x3Cu, c.eax);  // 0060C4F1 mov [esp+0x3C], eax
        CallAt(c, R32(0x922AB8u), 0x0060C4FB);  // 0060C4F5 call [0x00922AB8]
        c.edx = R32(c.eax);  // 0060C4FB mov edx, [eax]
        W32(c.esp + 0x28u, c.edx);  // 0060C4FD mov [esp+0x28], edx
        c.ecx = R32(c.eax + 0x4u);  // 0060C501 mov ecx, [eax+0x04]
        W32(c.esp + 0x2Cu, c.ecx);  // 0060C504 mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x8u);  // 0060C508 mov edx, [eax+0x08]
        W32(c.esp + 0x30u, c.edx);  // 0060C50B mov [esp+0x30], edx
        Push(c, 0x1u);  // 0060C50F push 0x01
        c.eax = c.esp + 0x38u;  // 0060C511 lea eax, [esp+0x38]
        c.edx = R32(0x921F04u);  // 0060C515 mov edx, [0x00921F04]
        Push(c, c.eax);  // 0060C51B push eax
        c.eax = R32(c.edx + 0x854u);  // 0060C51C mov eax, [edx+0x854]
        c.ecx = c.esp + 0x30u;  // 0060C522 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0060C526 push ecx
        Push(c, c.eax);  // 0060C527 push eax
        CallAt(c, R32(0x9226F8u), 0x0060C52E);  // 0060C528 call [0x009226F8]
        c.ecx = c.esp + 0x80u;  // 0060C52E lea ecx, [esp+0x80]
        Push(c, c.esi);  // 0060C535 push esi
        Push(c, c.ecx);  // 0060C536 push ecx
        CallAt(c, R32(0x922AC0u), 0x0060C53D);  // 0060C537 call [0x00922AC0]
        c.edx = R32(c.eax);  // 0060C53D mov edx, [eax]
        W32(c.esp + 0x58u, c.edx);  // 0060C53F mov [esp+0x58], edx
        c.ecx = R32(c.eax + 0x4u);  // 0060C543 mov ecx, [eax+0x04]
        W32(c.esp + 0x5Cu, c.ecx);  // 0060C546 mov [esp+0x5C], ecx
        c.edx = R32(c.eax + 0x8u);  // 0060C54A mov edx, [eax+0x08]
        c.eax = c.esp + 0x94u;  // 0060C54D lea eax, [esp+0x94]
        Push(c, c.esi);  // 0060C554 push esi
        Push(c, c.eax);  // 0060C555 push eax
        W32(c.esp + 0x68u, c.edx);  // 0060C556 mov [esp+0x68], edx
        CallAt(c, R32(0x922AB8u), 0x0060C560);  // 0060C55A call [0x00922AB8]
        c.ecx = R32(c.eax);  // 0060C560 mov ecx, [eax]
        W32(c.esp + 0x6Cu, c.ecx);  // 0060C562 mov [esp+0x6C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060C566 mov edx, [eax+0x04]
        W32(c.esp + 0x70u, c.edx);  // 0060C569 mov [esp+0x70], edx
        c.eax = R32(c.eax + 0x8u);  // 0060C56D mov eax, [eax+0x08]
        Push(c, 0x1u);  // 0060C570 push 0x01
        W32(c.esp + 0x78u, c.eax);  // 0060C572 mov [esp+0x78], eax
        c.eax = R32(0x921F04u);  // 0060C576 mov eax, [0x00921F04]
        c.ecx = c.esp + 0x64u;  // 0060C57B lea ecx, [esp+0x64]
        Push(c, c.ecx);  // 0060C57F push ecx
        c.ecx = R32(c.eax + 0x960u);  // 0060C580 mov ecx, [eax+0x960]
        c.edx = c.esp + 0x74u;  // 0060C586 lea edx, [esp+0x74]
        Push(c, c.edx);  // 0060C58A push edx
        Push(c, c.ecx);  // 0060C58B push ecx
        CallAt(c, R32(0x9226F8u), 0x0060C592);  // 0060C58C call [0x009226F8]
        c.esp = c.esp + 0x40u;  // 0060C592 add esp, 0x40
    }
    c.ecx = R32(c.esp + 0x78u);  // 0060C595 mov ecx, [esp+0x78]
    c.edi = Pop(c);  // 0060C599 pop edi
    c.esi = Pop(c);  // 0060C59A pop esi
    c.ebp = Pop(c);  // 0060C59B pop ebp
    W32(c.fs_base, c.ecx);  // 0060C59C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0060C5A3 pop ebx
    c.esp = c.esp + 0x74u;  // 0060C5A4 add esp, 0x74
    return Ret(c);  // 0060C5A7 ret
}

// BroLvl_pianlupo_Ev8HawkinsHit (006163B0): calls the script interface's GScr_GetNode ("targetname", "ev8_bunker_mg_node_rear"), the script interface's GScr_GetEntArray ("ev8_hawkins_hit_fx"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, the script interface's Ent_PlaySoundWithNotify ("artillery_dirt"), the script interface's GScr_SetGoalPosFromNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev8_bunker_trig3", "trigger"), ScrWait_NotifyName, the script interface's GScr_PlaySoundWithNotify, the script interface's GScr_GetEntArray ("ev8_hawkins_line", "trigger"), ScrWait_NotifyName; sets to 1 the byte +0x7C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev8HawkinsHit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006163B0 push 0xFFFFFFFF
    Push(c, 0x354456u);  // 006163B2 push 0x354456
    c.eax = R32(c.fs_base);  // 006163B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006163BD push eax
    W32(c.fs_base, c.esp);  // 006163BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 006163C5 sub esp, 0x58
    Push(c, c.ebp);  // 006163C8 push ebp
    Push(c, c.esi);  // 006163C9 push esi
    Push(c, c.edi);  // 006163CA push edi
    Push(c, 0x82DDA8u);  // 006163CB push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006163D0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006163D9);  // 006163D4 call 0x0011EB50
    Push(c, 0x80F684u);  // 006163D9 push 0x80F684
    c.ecx = c.esp + 0x14u;  // 006163DE lea ecx, [esp+0x14]
    W32(c.esp + 0x70u, 0x0u);  // 006163E2 mov dword ptr [esp+0x70], 0x00
    CallAt(c, 0x0011EB50, 0x006163EF);  // 006163EA call 0x0011EB50
    Push(c, 0x0u);  // 006163EF push 0x00
    Push(c, 0x0u);  // 006163F1 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006163F3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006163F7 push eax
    c.ecx = c.esp + 0x1Cu;  // 006163F8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006163FC push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 006163FD mov byte ptr [esp+0x7C], 0x01
    CallAt(c, R32(0x9221CCu), 0x00616408);  // 00616402 call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00616408 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0061640B add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.eax);  // 00616410 mov [esp+0x0C], eax
    if (ua == ub) {  // 00616414 jnz 0x0061641E
        W32(c.esp + 0xCu, 0x0u);  // 00616416 mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0x10u;  // 0061641E lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 00616422 mov byte ptr [esp+0x6C], 0x00
    CallAt(c, 0x0011D640, 0x0061642C);  // 00616427 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0061642C lea ecx, [esp+0x14]
    W32(c.esp + 0x6Cu, c.esi);  // 00616430 mov [esp+0x6C], esi
    CallAt(c, 0x0011D640, 0x00616439);  // 00616434 call 0x0011D640
    Push(c, 0x80F670u);  // 00616439 push 0x80F670
    c.ecx = c.esp + 0x18u;  // 0061643E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00616447);  // 00616442 call 0x0011EB50
    Push(c, 0x0u);  // 00616447 push 0x00
    Push(c, 0x0u);  // 00616449 push 0x00
    Push(c, 0x0u);  // 0061644B push 0x00
    c.edx = c.esp + 0x20u;  // 0061644D lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00616451 push 0xD786B4C
    Push(c, c.edx);  // 00616456 push edx
    W32(c.esp + 0x80u, 0x2u);  // 00616457 mov dword ptr [esp+0x80], 0x02
    CallAt(c, R32(0x9221C4u), 0x00616468);  // 00616462 call [0x009221C4]
    c.edi = c.eax;  // 00616468 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0061646A add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0061646D lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.edi);  // 00616471 mov [esp+0x10], edi
    W32(c.esp + 0x6Cu, c.esi);  // 00616475 mov [esp+0x6C], esi
    CallAt(c, 0x0011D640, 0x0061647E);  // 00616479 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 0061647E lea eax, [esp+0x14]
    Push(c, c.eax);  // 00616482 push eax
    c.ecx = c.esp + 0x14u;  // 00616483 lea ecx, [esp+0x14]
    CallAt(c, 0x00119E50, 0x0061648C);  // 00616487 call 0x00119E50
    Push(c, 0x0u);  // 0061648C push 0x00
    Push(c, 0x0u);  // 0061648E push 0x00
    Push(c, 0x0u);  // 00616490 push 0x00
    Push(c, 0xD786B4Cu);  // 00616492 push 0xD786B4C
    Push(c, c.eax);  // 00616497 push eax
    W32(c.esp + 0x80u, 0x3u);  // 00616498 mov dword ptr [esp+0x80], 0x03
    CallAt(c, R32(0x9221C4u), 0x006164A9);  // 006164A3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006164A9 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006164AC lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006164B0 mov ebp, eax
    W32(c.esp + 0x6Cu, c.esi);  // 006164B2 mov [esp+0x6C], esi
    CallAt(c, 0x0011D640, 0x006164BB);  // 006164B6 call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 006164BB lea ecx, [esp+0x4C]
    Push(c, c.edi);  // 006164BF push edi
    Push(c, c.ecx);  // 006164C0 push ecx
    CallAt(c, R32(0x922B20u), 0x006164C7);  // 006164C1 call [0x00922B20]
    c.edx = R32(c.eax);  // 006164C7 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006164C9 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 006164CC mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 006164D0 mov edx, [eax+0x08]
    c.eax = c.esp + 0x60u;  // 006164D3 lea eax, [esp+0x60]
    Push(c, c.ebp);  // 006164D7 push ebp
    Push(c, c.eax);  // 006164D8 push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 006164D9 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 006164DD mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x006164E7);  // 006164E1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006164E7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006164E9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006164EC mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 006164EF mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 006164F3 movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x38u);  // 006164F9 subss xmm2, [esp+0x38]
    W32(c.esp + 0x30u, c.edx);  // 006164FF mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00616503 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x3Cu);  // 00616509 subss xmm1, [esp+0x3C]
    W32(c.esp + 0x34u, c.eax);  // 0061650F mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00616513 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 00616519 subss xmm0, [esp+0x40]
    c.ecx = c.esp + 0x44u;  // 0061651F lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00616523 push ecx
    c.edx = c.esp + 0x30u;  // 00616524 lea edx, [esp+0x30]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00616528 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0061652E movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00616536 push edx
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 00616537 movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0061653D movss [esp+0x50], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00616543 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00616549 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0061654F movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922284u), 0x0061655B);  // 00616555 call [0x00922284]
    c.eax = R32(c.esp + 0x34u);  // 0061655B mov eax, [esp+0x34]
    W32(c.esp + 0x58u, c.eax);  // 0061655F mov [esp+0x58], eax
    c.ecx = R32(c.esp + 0x38u);  // 00616563 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00616567 mov edx, [esp+0x3C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0061656B movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x58u;  // 00616573 lea eax, [esp+0x58]
    W32(c.esp + 0x5Cu, c.ecx);  // 00616577 mov [esp+0x5C], ecx
    Push(c, c.eax);  // 0061657B push eax
    c.ecx = c.esp + 0x38u;  // 0061657C lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00616580 push ecx
    W32(c.esp + 0x68u, c.edx);  // 00616581 mov [esp+0x68], edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00616585 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0061658B movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00616591 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922290u), 0x0061659D);  // 00616597 call [0x00922290]
    c.esp = c.esp + 0x20u;  // 0061659D add esp, 0x20
    Push(c, 0x7F7C7Cu);  // 006165A0 push 0x7F7C7C
    c.ecx = c.esp + 0x18u;  // 006165A5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006165AE);  // 006165A9 call 0x0011EB50
    c.edx = R32(c.esp + 0x1Cu);  // 006165AE mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 006165B2 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 006165B6 mov ecx, [esp+0x24]
    Push(c, 0x0u);  // 006165BA push 0x00
    W32(c.esp + 0x38u, c.edx);  // 006165BC mov [esp+0x38], edx
    Push(c, 0x0u);  // 006165C0 push 0x00
    c.edx = c.esp + 0x3Cu;  // 006165C2 lea edx, [esp+0x3C]
    W32(c.esp + 0x40u, c.eax);  // 006165C6 mov [esp+0x40], eax
    Push(c, c.edx);  // 006165CA push edx
    c.eax = c.esp + 0x20u;  // 006165CB lea eax, [esp+0x20]
    Push(c, c.eax);  // 006165CF push eax
    Push(c, c.edi);  // 006165D0 push edi
    W32(c.esp + 0x80u, 0x4u);  // 006165D1 mov dword ptr [esp+0x80], 0x04
    W32(c.esp + 0x50u, c.ecx);  // 006165DC mov [esp+0x50], ecx
    CallAt(c, R32(0x9221E0u), 0x006165E6);  // 006165E0 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 006165E6 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006165E9 lea ecx, [esp+0x14]
    W32(c.esp + 0x6Cu, c.esi);  // 006165ED mov [esp+0x6C], esi
    CallAt(c, 0x0011D640, 0x006165F6);  // 006165F1 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 006165F6 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x880u);  // 006165FC mov eax, [ecx+0x880]
    c.edx = c.esp + 0xCu;  // 00616602 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00616606 push edx
    Push(c, c.eax);  // 00616607 push eax
    CallAt(c, R32(0x922688u), 0x0061660E);  // 00616608 call [0x00922688]
    c.eax = R32(0x921F04u);  // 0061660E mov eax, [0x00921F04]
    c.edi = R32(c.eax + 0x880u);  // 00616613 mov edi, [eax+0x880]
    Push(c, 0x10u);  // 00616619 push 0x10
    CallAt(c, R32(0x922928u), 0x00616621);  // 0061661B call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00616621 add esp, 0x0C
    if (c.eax != 0) {  // 00616626 jz 0x00616641
        W32(c.eax, 0x7F4AACu);  // 00616628 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x605490u);  // 0061662E mov dword ptr [eax+0x04], 0x605490
        W32(c.eax + 0x8u, c.edi);  // 00616635 mov [eax+0x08], edi
        c.ecx = R32(c.esp + 0xCu);  // 00616638 mov ecx, [esp+0x0C]
        W32(c.eax + 0xCu, c.ecx);  // 0061663C mov [eax+0x0C], ecx
        goto loc_00616643;  // 0061663F jmp 0x00616643
    }
    c.eax = 0u;  // 00616641 xor eax, eax
loc_00616643:
    Push(c, 0x0u);  // 00616643 push 0x00
    Push(c, c.eax);  // 00616645 push eax
    Push(c, c.edi);  // 00616646 push edi
    Push(c, 0x0u);  // 00616647 push 0x00
    Push(c, 0x0u);  // 00616649 push 0x00
    Push(c, 0x0u);  // 0061664B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00616653);  // 0061664D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00616653 add esp, 0x18
    Push(c, 0x80F65Cu);  // 00616656 push 0x80F65C
    c.ecx = c.esp + 0x18u;  // 0061665B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00616664);  // 0061665F call 0x0011EB50
    Push(c, 0x83AA58u);  // 00616664 push 0x83AA58
    Push(c, c.ecx);  // 00616669 push ecx
    W32(c.esp + 0x18u, c.esp);  // 0061666A mov [esp+0x18], esp
    c.edi = c.esp;  // 0061666E mov edi, esp
    Push(c, 0x0u);  // 00616670 push 0x00
    Push(c, 0x0u);  // 00616672 push 0x00
    Push(c, 0x0u);  // 00616674 push 0x00
    c.edx = c.esp + 0x28u;  // 00616676 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0061667A push 0xD786B4C
    Push(c, c.edx);  // 0061667F push edx
    W32(c.esp + 0x88u, 0x5u);  // 00616680 mov dword ptr [esp+0x88], 0x05
    CallAt(c, R32(0x9221C4u), 0x00616691);  // 0061668B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00616691 add esp, 0x14
    W32(c.edi, c.eax);  // 00616694 mov [edi], eax
    CallAt(c, 0x0011E750, 0x0061669B);  // 00616696 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0061669B add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0061669E lea ecx, [esp+0x14]
    W32(c.esp + 0x6Cu, c.esi);  // 006166A2 mov [esp+0x6C], esi
    CallAt(c, 0x0011D640, 0x006166AB);  // 006166A6 call 0x0011D640
    Push(c, 0x80F640u);  // 006166AB push 0x80F640
    c.ecx = c.esp + 0x18u;  // 006166B0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006166B9);  // 006166B4 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 006166B9 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x960u);  // 006166BE mov eax, [eax+0x960]
    Push(c, 0x0u);  // 006166C4 push 0x00
    Push(c, 0x0u);  // 006166C6 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006166C8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006166CC push ecx
    Push(c, c.eax);  // 006166CD push eax
    W32(c.esp + 0x7Cu, 0x6u);  // 006166CE mov dword ptr [esp+0x7C], 0x06
    CallAt(c, R32(0x92220Cu), 0x006166DC);  // 006166D6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006166DC add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006166DF lea ecx, [esp+0x14]
    W32(c.esp + 0x6Cu, c.esi);  // 006166E3 mov [esp+0x6C], esi
    CallAt(c, 0x0011D640, 0x006166EC);  // 006166E7 call 0x0011D640
    Push(c, 0x80F62Cu);  // 006166EC push 0x80F62C
    c.ecx = c.esp + 0x1Cu;  // 006166F1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006166FA);  // 006166F5 call 0x0011EB50
    Push(c, 0x83AA58u);  // 006166FA push 0x83AA58
    Push(c, c.ecx);  // 006166FF push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00616700 mov [esp+0x1C], esp
    c.edi = c.esp;  // 00616704 mov edi, esp
    Push(c, 0x0u);  // 00616706 push 0x00
    Push(c, 0x0u);  // 00616708 push 0x00
    Push(c, 0x0u);  // 0061670A push 0x00
    c.edx = c.esp + 0x2Cu;  // 0061670C lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 00616710 push 0xD786B4C
    Push(c, c.edx);  // 00616715 push edx
    W32(c.esp + 0x88u, 0x7u);  // 00616716 mov dword ptr [esp+0x88], 0x07
    CallAt(c, R32(0x9221C4u), 0x00616727);  // 00616721 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00616727 add esp, 0x14
    W32(c.edi, c.eax);  // 0061672A mov [edi], eax
    CallAt(c, 0x0011E750, 0x00616731);  // 0061672C call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00616731 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00616734 lea ecx, [esp+0x18]
    W32(c.esp + 0x6Cu, c.esi);  // 00616738 mov [esp+0x6C], esi
    CallAt(c, 0x0011D640, 0x00616741);  // 0061673C call 0x0011D640
    c.eax = R32(0x921F04u);  // 00616741 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x83Cu);  // 00616746 mov ecx, [eax+0x83C]
    c.ecx = c.ecx & 0xFFFFFFFDu;  // 0061674C and ecx, 0xFFFFFFFD
    c.edi = Pop(c);  // 0061674F pop edi
    W32(c.eax + 0x83Cu, c.ecx);  // 00616750 mov [eax+0x83C], ecx
    c.ecx = R32(c.esp + 0x60u);  // 00616756 mov ecx, [esp+0x60]
    c.esi = Pop(c);  // 0061675A pop esi
    W32(c.fs_base, c.ecx);  // 0061675B mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00616762 pop ebp
    c.esp = c.esp + 0x64u;  // 00616763 add esp, 0x64
    return Ret(c);  // 00616766 ret
}

// BroLvl_pianlupo_WaitTill_Wait_look1 (00619BF0): calls Scr_WaitTill, Scr_Wait, ScrCall_ScrEnt_GetScriptNoteworthy, the script interface's GScr_GetEntArray ("look1", "convoy_artillery1_org"), the script interface's ScrEnt_GetOrigin ("active"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_ObjectiveAddWithPosition, ScrCall_ScrEnt_GetScriptNoteworthy, the script interface's GScr_GetEntArray ("look2", "convoy_artillery2_org"), the script interface's ScrEnt_GetOrigin ("active"), ScrField_028E36D6_PIANLUPO, the script interface's GScr_ObjectiveAddWithPosition, ScrCall_ScrEnt_GetScriptNoteworthy, the script interface's GScr_GetEntArray ("look3", "convoy_artillery3_org"), ScrField_028E36D6_PIANLUPO ("active"), ScrCall_ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddWithPosition, ScrIface_Jump9E8 ("current"), ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_SetObjectiveState; in an SEH frame, its script strings released
void BroLvl_pianlupo_WaitTill_Wait_look1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00619BF0 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921F04u);  // 00619BF6 mov ecx, [0x00921F04]
    Push(c, 0xFFFFFFFFu);  // 00619BFC push 0xFFFFFFFF
    Push(c, 0x35485Cu);  // 00619BFE push 0x35485C
    Push(c, c.eax);  // 00619C03 push eax
    W32(c.fs_base, c.esp);  // 00619C04 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00619C0B sub esp, 0x38
    ua = c.ecx;
    Push(c, c.ebx);  // 00619C10 push ebx
    Push(c, c.ebp);  // 00619C11 push ebp
    Push(c, c.esi);  // 00619C12 push esi
    Push(c, c.edi);  // 00619C13 push edi
    if (ua != 0) {  // 00619C14 jz 0x00619C1B
        c.ecx = c.ecx + 0x4u;  // 00619C16 add ecx, 0x04
        goto loc_00619C1D;  // 00619C19 jmp 0x00619C1D
    }
    c.ecx = 0u;  // 00619C1B xor ecx, ecx
loc_00619C1D:
    c.eax = 0xCA17A090u;  // 00619C1D mov eax, 0xCA17A090
    Push(c, c.eax);  // 00619C22 push eax
    Push(c, c.ecx);  // 00619C23 push ecx
    c.ecx = R32(c.ecx);  // 00619C24 mov ecx, [ecx]
    c.eax = c.esp;  // 00619C26 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00619C28 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00619C2C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00619C33);  // 00619C2E call 0x0011E570
    Push(c, 0x3F800000u);  // 00619C33 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00619C3D);  // 00619C38 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00619C3D add esp, 0x0C
    c.edx = c.esp + 0x14u;  // 00619C40 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00619C44 push edx
    c.ecx = c.esp + 0x5Cu;  // 00619C45 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011A0D0, 0x00619C4E);  // 00619C49 call 0x0011A0D0
    Push(c, 0x80F9D4u);  // 00619C4E push 0x80F9D4
    Push(c, c.eax);  // 00619C53 push eax
    W32(c.esp + 0x58u, 0x0u);  // 00619C54 mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D7C0, 0x00619C61);  // 00619C5C call 0x0011D7C0
    c.edi = c.edi | 0xFFFFFFFFu;  // 00619C61 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00619C64 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00619C67 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00619C6B mov bl, al
    W32(c.esp + 0x50u, c.edi);  // 00619C6D mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00619C76);  // 00619C71 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00619C78 jz 0x00619D79
        Push(c, 0x80F9BCu);  // 00619C7E push 0x80F9BC
        c.ecx = c.esp + 0x14u;  // 00619C83 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00619C8C);  // 00619C87 call 0x0011EB50
        Push(c, 0x0u);  // 00619C8C push 0x00
        Push(c, 0x0u);  // 00619C8E push 0x00
        Push(c, 0x0u);  // 00619C90 push 0x00
        c.eax = c.esp + 0x1Cu;  // 00619C92 lea eax, [esp+0x1C]
        Push(c, 0xD786B4Cu);  // 00619C96 push 0xD786B4C
        Push(c, c.eax);  // 00619C9B push eax
        W32(c.esp + 0x64u, 0x1u);  // 00619C9C mov dword ptr [esp+0x64], 0x01
        CallAt(c, R32(0x9221C4u), 0x00619CAA);  // 00619CA4 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 00619CAA add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 00619CAD lea ecx, [esp+0x10]
        c.esi = c.eax;  // 00619CB1 mov esi, eax
        W32(c.esp + 0x50u, c.edi);  // 00619CB3 mov [esp+0x50], edi
        CallAt(c, 0x0011D640, 0x00619CBC);  // 00619CB7 call 0x0011D640
        Push(c, 0x82DFEBu);  // 00619CBC push 0x82DFEB
        c.ecx = c.esp + 0x18u;  // 00619CC1 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x00619CCA);  // 00619CC5 call 0x0011EB50
        Push(c, 0x83AECCu);  // 00619CCA push 0x83AECC
        c.ecx = c.esp + 0x14u;  // 00619CCF lea ecx, [esp+0x14]
        W32(c.esp + 0x54u, 0x2u);  // 00619CD3 mov dword ptr [esp+0x54], 0x02
        CallAt(c, 0x0011EB50, 0x00619CE0);  // 00619CDB call 0x0011EB50
        c.ecx = c.esp + 0x3Cu;  // 00619CE0 lea ecx, [esp+0x3C]
        Push(c, c.esi);  // 00619CE4 push esi
        Push(c, c.ecx);  // 00619CE5 push ecx
        W8(c.esp + 0x58u, uint8_t(0x3u));  // 00619CE6 mov byte ptr [esp+0x58], 0x03
        CallAt(c, R32(0x922B20u), 0x00619CF1);  // 00619CEB call [0x00922B20]
        c.edx = R32(c.eax + 0x8u);  // 00619CF1 mov edx, [eax+0x08]
        c.ebp = R32(c.eax);  // 00619CF4 mov ebp, [eax]
        c.ebx = R32(c.eax + 0x4u);  // 00619CF6 mov ebx, [eax+0x04]
        c.eax = R32(c.esp + 0x60u);  // 00619CF9 mov eax, [esp+0x60]
        Push(c, c.eax);  // 00619CFD push eax
        W32(c.esp + 0x44u, c.edx);  // 00619CFE mov [esp+0x44], edx
        CallAt(c, 0x0011DB20, 0x00619D07);  // 00619D02 call 0x0011DB20
        c.esi = c.eax;  // 00619D07 mov esi, eax
        c.esp = c.esp + 0xCu;  // 00619D09 add esp, 0x0C
        if (c.esi == 0) {  // 00619D0E jnz 0x00619D15
            c.esi = 0x922E94u;  // 00619D10 mov esi, 0x922E94
        }
        Push(c, 0x28E36D6u);  // 00619D15 push 0x28E36D6
        c.ecx = c.esi;  // 00619D1A mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00619D21);  // 00619D1C call 0x0011DB70
        if (c.eax == 0) {  // 00619D23 jnz 0x00619D37
            c.eax = R32(0x922EC0u);  // 00619D25 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00619D2A push eax
            Push(c, 0x28E36D6u);  // 00619D2B push 0x28E36D6
            c.ecx = c.esi;  // 00619D30 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00619D37);  // 00619D32 call 0x0011EA10
        }
        c.ecx = R32(c.esp + 0x38u);  // 00619D37 mov ecx, [esp+0x38]
        c.eax = R32(c.eax);  // 00619D3B mov eax, [eax]
        c.edx = c.esp + 0x24u;  // 00619D3D lea edx, [esp+0x24]
        Push(c, c.edx);  // 00619D41 push edx
        W32(c.esp + 0x30u, c.ecx);  // 00619D42 mov [esp+0x30], ecx
        c.ecx = c.esp + 0x18u;  // 00619D46 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00619D4A push ecx
        c.edx = c.esp + 0x18u;  // 00619D4B lea edx, [esp+0x18]
        Push(c, c.edx);  // 00619D4F push edx
        Push(c, c.eax);  // 00619D50 push eax
        W32(c.esp + 0x34u, c.ebp);  // 00619D51 mov [esp+0x34], ebp
        W32(c.esp + 0x38u, c.ebx);  // 00619D55 mov [esp+0x38], ebx
        CallAt(c, R32(0x9222ACu), 0x00619D5F);  // 00619D59 call [0x009222AC]
        c.esp = c.esp + 0x10u;  // 00619D5F add esp, 0x10
        c.ecx = c.esp + 0x10u;  // 00619D62 lea ecx, [esp+0x10]
        W8(c.esp + 0x50u, uint8_t(0x2u));  // 00619D66 mov byte ptr [esp+0x50], 0x02
        CallAt(c, 0x0011D640, 0x00619D70);  // 00619D6B call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 00619D70 lea ecx, [esp+0x14]
        goto loc_00619F7C;  // 00619D74 jmp 0x00619F7C
    }
    c.eax = c.esp + 0x14u;  // 00619D79 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00619D7D push eax
    c.ecx = c.esp + 0x5Cu;  // 00619D7E lea ecx, [esp+0x5C]
    CallAt(c, 0x0011A0D0, 0x00619D87);  // 00619D82 call 0x0011A0D0
    Push(c, 0x80F9B4u);  // 00619D87 push 0x80F9B4
    Push(c, c.eax);  // 00619D8C push eax
    W32(c.esp + 0x58u, 0x4u);  // 00619D8D mov dword ptr [esp+0x58], 0x04
    CallAt(c, 0x0011D7C0, 0x00619D9A);  // 00619D95 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00619D9A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00619D9D lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00619DA1 mov bl, al
    W32(c.esp + 0x50u, c.edi);  // 00619DA3 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00619DAC);  // 00619DA7 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00619DAE jz 0x00619E74
        Push(c, 0x80F99Cu);  // 00619DB4 push 0x80F99C
        c.ecx = c.esp + 0x18u;  // 00619DB9 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x00619DC2);  // 00619DBD call 0x0011EB50
        Push(c, 0x0u);  // 00619DC2 push 0x00
        Push(c, 0x0u);  // 00619DC4 push 0x00
        Push(c, 0x0u);  // 00619DC6 push 0x00
        c.ecx = c.esp + 0x20u;  // 00619DC8 lea ecx, [esp+0x20]
        Push(c, 0xD786B4Cu);  // 00619DCC push 0xD786B4C
        Push(c, c.ecx);  // 00619DD1 push ecx
        W32(c.esp + 0x64u, 0x5u);  // 00619DD2 mov dword ptr [esp+0x64], 0x05
        CallAt(c, R32(0x9221C4u), 0x00619DE0);  // 00619DDA call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 00619DE0 add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 00619DE3 lea ecx, [esp+0x14]
        c.esi = c.eax;  // 00619DE7 mov esi, eax
        W32(c.esp + 0x50u, c.edi);  // 00619DE9 mov [esp+0x50], edi
        CallAt(c, 0x0011D640, 0x00619DF2);  // 00619DED call 0x0011D640
        Push(c, 0x82DFEBu);  // 00619DF2 push 0x82DFEB
        c.ecx = c.esp + 0x14u;  // 00619DF7 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00619E00);  // 00619DFB call 0x0011EB50
        Push(c, 0x83AECCu);  // 00619E00 push 0x83AECC
        c.ecx = c.esp + 0x18u;  // 00619E05 lea ecx, [esp+0x18]
        W32(c.esp + 0x54u, 0x6u);  // 00619E09 mov dword ptr [esp+0x54], 0x06
        CallAt(c, 0x0011EB50, 0x00619E16);  // 00619E11 call 0x0011EB50
        c.edx = c.esp + 0x3Cu;  // 00619E16 lea edx, [esp+0x3C]
        Push(c, c.esi);  // 00619E1A push esi
        Push(c, c.edx);  // 00619E1B push edx
        W8(c.esp + 0x58u, uint8_t(0x7u));  // 00619E1C mov byte ptr [esp+0x58], 0x07
        CallAt(c, R32(0x922B20u), 0x00619E27);  // 00619E21 call [0x00922B20]
        c.esi = R32(c.eax);  // 00619E27 mov esi, [eax]
        c.ebp = R32(c.eax + 0x4u);  // 00619E29 mov ebp, [eax+0x04]
        c.ebx = R32(c.eax + 0x8u);  // 00619E2C mov ebx, [eax+0x08]
        c.ecx = R32(c.esp + 0x60u);  // 00619E2F mov ecx, [esp+0x60]
        c.esp = c.esp + 0x4u;  // 00619E33 add esp, 0x04
        c.eax = c.esp;  // 00619E36 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00619E38 mov [esp+0x20], esp
        W32(c.eax, c.ecx);  // 00619E3C mov [eax], ecx
        CallAt(c, 0x00612920, 0x00619E43);  // 00619E3E call 0x00612920
        c.eax = R32(c.eax);  // 00619E43 mov eax, [eax]
        c.edx = c.esp + 0x28u;  // 00619E45 lea edx, [esp+0x28]
        Push(c, c.edx);  // 00619E49 push edx
        c.ecx = c.esp + 0x18u;  // 00619E4A lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00619E4E push ecx
        c.edx = c.esp + 0x20u;  // 00619E4F lea edx, [esp+0x20]
        Push(c, c.edx);  // 00619E53 push edx
        Push(c, c.eax);  // 00619E54 push eax
        W32(c.esp + 0x38u, c.esi);  // 00619E55 mov [esp+0x38], esi
        W32(c.esp + 0x3Cu, c.ebp);  // 00619E59 mov [esp+0x3C], ebp
        W32(c.esp + 0x40u, c.ebx);  // 00619E5D mov [esp+0x40], ebx
        CallAt(c, R32(0x9222ACu), 0x00619E67);  // 00619E61 call [0x009222AC]
        c.esp = c.esp + 0x14u;  // 00619E67 add esp, 0x14
        W8(c.esp + 0x50u, uint8_t(0x6u));  // 00619E6A mov byte ptr [esp+0x50], 0x06
        goto loc_00619F6F;  // 00619E6F jmp 0x00619F6F
    }
    c.eax = c.esp + 0x14u;  // 00619E74 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00619E78 push eax
    c.ecx = c.esp + 0x5Cu;  // 00619E79 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011A0D0, 0x00619E82);  // 00619E7D call 0x0011A0D0
    Push(c, 0x80F994u);  // 00619E82 push 0x80F994
    Push(c, c.eax);  // 00619E87 push eax
    W32(c.esp + 0x58u, 0x8u);  // 00619E88 mov dword ptr [esp+0x58], 0x08
    CallAt(c, 0x0011D7C0, 0x00619E95);  // 00619E90 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00619E95 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00619E98 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00619E9C mov bl, al
    W32(c.esp + 0x50u, c.edi);  // 00619E9E mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00619EA7);  // 00619EA2 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00619F85;  // 00619EA9 jz 0x00619F85
    Push(c, 0x80F97Cu);  // 00619EAF push 0x80F97C
    c.ecx = c.esp + 0x18u;  // 00619EB4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00619EBD);  // 00619EB8 call 0x0011EB50
    Push(c, 0x0u);  // 00619EBD push 0x00
    Push(c, 0x0u);  // 00619EBF push 0x00
    Push(c, 0x0u);  // 00619EC1 push 0x00
    c.ecx = c.esp + 0x20u;  // 00619EC3 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00619EC7 push 0xD786B4C
    Push(c, c.ecx);  // 00619ECC push ecx
    W32(c.esp + 0x64u, 0x9u);  // 00619ECD mov dword ptr [esp+0x64], 0x09
    CallAt(c, R32(0x9221C4u), 0x00619EDB);  // 00619ED5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00619EDB add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00619EDE lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 00619EE2 mov [esp+0x1C], eax
    W32(c.esp + 0x50u, c.edi);  // 00619EE6 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00619EEF);  // 00619EEA call 0x0011D640
    Push(c, 0x82DFEBu);  // 00619EEF push 0x82DFEB
    c.ecx = c.esp + 0x14u;  // 00619EF4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00619EFD);  // 00619EF8 call 0x0011EB50
    c.ebx = 0xAu;  // 00619EFD mov ebx, 0x0A
    Push(c, 0x83AECCu);  // 00619F02 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 00619F07 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebx);  // 00619F0B mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x00619F14);  // 00619F0F call 0x0011EB50
    c.edx = R32(c.esp + 0x58u);  // 00619F14 mov edx, [esp+0x58]
    Push(c, c.ecx);  // 00619F18 push ecx
    c.eax = c.esp;  // 00619F19 mov eax, esp
    W8(c.esp + 0x54u, uint8_t(0xBu));  // 00619F1B mov byte ptr [esp+0x54], 0x0B
    W32(c.esp + 0x24u, c.esp);  // 00619F20 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00619F24 mov [eax], edx
    CallAt(c, 0x00612920, 0x00619F2B);  // 00619F26 call 0x00612920
    c.esi = R32(c.eax);  // 00619F2B mov esi, [eax]
    c.esp = c.esp + 0x4u;  // 00619F2D add esp, 0x04
    c.eax = c.esp + 0x3Cu;  // 00619F30 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00619F34 push eax
    c.ecx = c.esp + 0x20u;  // 00619F35 lea ecx, [esp+0x20]
    CallAt(c, 0x00119DA0, 0x00619F3E);  // 00619F39 call 0x00119DA0
    c.ecx = R32(c.eax);  // 00619F3E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00619F40 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00619F43 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 00619F46 mov [esp+0x24], ecx
    c.ecx = c.esp + 0x24u;  // 00619F4A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00619F4E push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 00619F4F mov [esp+0x2C], edx
    c.edx = c.esp + 0x14u;  // 00619F53 lea edx, [esp+0x14]
    W32(c.esp + 0x30u, c.eax);  // 00619F57 mov [esp+0x30], eax
    Push(c, c.edx);  // 00619F5B push edx
    c.eax = c.esp + 0x1Cu;  // 00619F5C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00619F60 push eax
    Push(c, c.esi);  // 00619F61 push esi
    CallAt(c, R32(0x9222ACu), 0x00619F68);  // 00619F62 call [0x009222AC]
    c.esp = c.esp + 0x10u;  // 00619F68 add esp, 0x10
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00619F6B mov byte ptr [esp+0x50], bl
loc_00619F6F:
    c.ecx = c.esp + 0x14u;  // 00619F6F lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x00619F78);  // 00619F73 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00619F78 lea ecx, [esp+0x10]
loc_00619F7C:
    W32(c.esp + 0x50u, c.edi);  // 00619F7C mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00619F85);  // 00619F80 call 0x0011D640
loc_00619F85:
    Push(c, 0x83AE6Cu);  // 00619F85 push 0x83AE6C
    c.ecx = c.esp + 0x1Cu;  // 00619F8A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00619F93);  // 00619F8E call 0x0011EB50
    c.ecx = R32(c.esp + 0x58u);  // 00619F93 mov ecx, [esp+0x58]
    Push(c, c.ecx);  // 00619F97 push ecx
    W32(c.esp + 0x54u, 0xCu);  // 00619F98 mov dword ptr [esp+0x54], 0x0C
    CallAt(c, 0x0011DB20, 0x00619FA5);  // 00619FA0 call 0x0011DB20
    c.esi = c.eax;  // 00619FA5 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00619FA7 add esp, 0x04
    if (c.esi == 0) {  // 00619FAC jnz 0x00619FB3
        c.esi = 0x922E94u;  // 00619FAE mov esi, 0x922E94
    }
    Push(c, 0x28E36D6u);  // 00619FB3 push 0x28E36D6
    c.ecx = c.esi;  // 00619FB8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00619FBF);  // 00619FBA call 0x0011DB70
    if (c.eax == 0) {  // 00619FC1 jnz 0x00619FD5
        c.eax = R32(0x922EC0u);  // 00619FC3 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00619FC8 push eax
        Push(c, 0x28E36D6u);  // 00619FC9 push 0x28E36D6
        c.ecx = c.esi;  // 00619FCE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00619FD5);  // 00619FD0 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00619FD5 mov eax, [eax]
    c.edx = c.esp + 0x18u;  // 00619FD7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00619FDB push edx
    Push(c, c.eax);  // 00619FDC push eax
    CallAt(c, R32(0x9222BCu), 0x00619FE3);  // 00619FDD call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00619FE3 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00619FE6 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.edi);  // 00619FEA mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00619FF3);  // 00619FEE call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 00619FF3 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00619FF7 pop edi
    c.esi = Pop(c);  // 00619FF8 pop esi
    c.ebp = Pop(c);  // 00619FF9 pop ebp
    W32(c.fs_base, c.ecx);  // 00619FFA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061A001 pop ebx
    c.esp = c.esp + 0x44u;  // 0061A002 add esp, 0x44
    return Ret(c);  // 0061A005 ret
}

// BroLvl_pianlupo_WaitTill_Wait_look1_61A010 (0061A010): calls Scr_WaitTill, Scr_Wait, ScrCall_ScrEnt_GetScriptNoteworthy, the script interface's GScr_GetEntArray ("look1", "convoy_artillery_end1_org"), the script interface's ScrEnt_GetOrigin ("active"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_ObjectiveAddWithPosition, ScrCall_ScrEnt_GetScriptNoteworthy, the script interface's GScr_GetEntArray ("look2", "convoy_artillery_end2_org"), the script interface's ScrEnt_GetOrigin ("active"), ScrField_028E36D6_PIANLUPO, the script interface's GScr_ObjectiveAddWithPosition, ScrCall_ScrEnt_GetScriptNoteworthy, the script interface's GScr_GetEntArray ("look3", "convoy_artillery_end3_org"), ScrField_028E36D6_PIANLUPO ("active"), ScrCall_ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddWithPosition, ScrIface_Jump9E8 ("current"), ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_SetObjectiveState; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_WaitTill_Wait_look1, 0x00619BF0, of PIANLUPO)
void BroLvl_pianlupo_WaitTill_Wait_look1_61A010(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0061A010 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921F04u);  // 0061A016 mov ecx, [0x00921F04]
    Push(c, 0xFFFFFFFFu);  // 0061A01C push 0xFFFFFFFF
    Push(c, 0x3548CEu);  // 0061A01E push 0x3548CE
    Push(c, c.eax);  // 0061A023 push eax
    W32(c.fs_base, c.esp);  // 0061A024 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 0061A02B sub esp, 0x38
    ua = c.ecx;
    Push(c, c.ebx);  // 0061A030 push ebx
    Push(c, c.ebp);  // 0061A031 push ebp
    Push(c, c.esi);  // 0061A032 push esi
    Push(c, c.edi);  // 0061A033 push edi
    if (ua != 0) {  // 0061A034 jz 0x0061A03B
        c.ecx = c.ecx + 0x4u;  // 0061A036 add ecx, 0x04
        goto loc_0061A03D;  // 0061A039 jmp 0x0061A03D
    }
    c.ecx = 0u;  // 0061A03B xor ecx, ecx
loc_0061A03D:
    c.eax = 0x286DC139u;  // 0061A03D mov eax, 0x286DC139
    Push(c, c.eax);  // 0061A042 push eax
    Push(c, c.ecx);  // 0061A043 push ecx
    c.ecx = R32(c.ecx);  // 0061A044 mov ecx, [ecx]
    c.eax = c.esp;  // 0061A046 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0061A048 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0061A04C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0061A053);  // 0061A04E call 0x0011E570
    Push(c, 0x3F800000u);  // 0061A053 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0061A05D);  // 0061A058 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0061A05D add esp, 0x0C
    c.edx = c.esp + 0x14u;  // 0061A060 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0061A064 push edx
    c.ecx = c.esp + 0x5Cu;  // 0061A065 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011A0D0, 0x0061A06E);  // 0061A069 call 0x0011A0D0
    Push(c, 0x80F9D4u);  // 0061A06E push 0x80F9D4
    Push(c, c.eax);  // 0061A073 push eax
    W32(c.esp + 0x58u, 0x0u);  // 0061A074 mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D7C0, 0x0061A081);  // 0061A07C call 0x0011D7C0
    c.edi = c.edi | 0xFFFFFFFFu;  // 0061A081 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0061A084 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0061A087 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0061A08B mov bl, al
    W32(c.esp + 0x50u, c.edi);  // 0061A08D mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0061A096);  // 0061A091 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0061A098 jz 0x0061A199
        Push(c, 0x80FA14u);  // 0061A09E push 0x80FA14
        c.ecx = c.esp + 0x14u;  // 0061A0A3 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0061A0AC);  // 0061A0A7 call 0x0011EB50
        Push(c, 0x0u);  // 0061A0AC push 0x00
        Push(c, 0x0u);  // 0061A0AE push 0x00
        Push(c, 0x0u);  // 0061A0B0 push 0x00
        c.eax = c.esp + 0x1Cu;  // 0061A0B2 lea eax, [esp+0x1C]
        Push(c, 0xD786B4Cu);  // 0061A0B6 push 0xD786B4C
        Push(c, c.eax);  // 0061A0BB push eax
        W32(c.esp + 0x64u, 0x1u);  // 0061A0BC mov dword ptr [esp+0x64], 0x01
        CallAt(c, R32(0x9221C4u), 0x0061A0CA);  // 0061A0C4 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0061A0CA add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 0061A0CD lea ecx, [esp+0x10]
        c.esi = c.eax;  // 0061A0D1 mov esi, eax
        W32(c.esp + 0x50u, c.edi);  // 0061A0D3 mov [esp+0x50], edi
        CallAt(c, 0x0011D640, 0x0061A0DC);  // 0061A0D7 call 0x0011D640
        Push(c, 0x82DFEBu);  // 0061A0DC push 0x82DFEB
        c.ecx = c.esp + 0x18u;  // 0061A0E1 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0061A0EA);  // 0061A0E5 call 0x0011EB50
        Push(c, 0x83AECCu);  // 0061A0EA push 0x83AECC
        c.ecx = c.esp + 0x14u;  // 0061A0EF lea ecx, [esp+0x14]
        W32(c.esp + 0x54u, 0x2u);  // 0061A0F3 mov dword ptr [esp+0x54], 0x02
        CallAt(c, 0x0011EB50, 0x0061A100);  // 0061A0FB call 0x0011EB50
        c.ecx = c.esp + 0x3Cu;  // 0061A100 lea ecx, [esp+0x3C]
        Push(c, c.esi);  // 0061A104 push esi
        Push(c, c.ecx);  // 0061A105 push ecx
        W8(c.esp + 0x58u, uint8_t(0x3u));  // 0061A106 mov byte ptr [esp+0x58], 0x03
        CallAt(c, R32(0x922B20u), 0x0061A111);  // 0061A10B call [0x00922B20]
        c.edx = R32(c.eax + 0x8u);  // 0061A111 mov edx, [eax+0x08]
        c.ebp = R32(c.eax);  // 0061A114 mov ebp, [eax]
        c.ebx = R32(c.eax + 0x4u);  // 0061A116 mov ebx, [eax+0x04]
        c.eax = R32(c.esp + 0x60u);  // 0061A119 mov eax, [esp+0x60]
        Push(c, c.eax);  // 0061A11D push eax
        W32(c.esp + 0x44u, c.edx);  // 0061A11E mov [esp+0x44], edx
        CallAt(c, 0x0011DB20, 0x0061A127);  // 0061A122 call 0x0011DB20
        c.esi = c.eax;  // 0061A127 mov esi, eax
        c.esp = c.esp + 0xCu;  // 0061A129 add esp, 0x0C
        if (c.esi == 0) {  // 0061A12E jnz 0x0061A135
            c.esi = 0x922E94u;  // 0061A130 mov esi, 0x922E94
        }
        Push(c, 0x28E36D6u);  // 0061A135 push 0x28E36D6
        c.ecx = c.esi;  // 0061A13A mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0061A141);  // 0061A13C call 0x0011DB70
        if (c.eax == 0) {  // 0061A143 jnz 0x0061A157
            c.eax = R32(0x922EC0u);  // 0061A145 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0061A14A push eax
            Push(c, 0x28E36D6u);  // 0061A14B push 0x28E36D6
            c.ecx = c.esi;  // 0061A150 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0061A157);  // 0061A152 call 0x0011EA10
        }
        c.ecx = R32(c.esp + 0x38u);  // 0061A157 mov ecx, [esp+0x38]
        c.eax = R32(c.eax);  // 0061A15B mov eax, [eax]
        c.edx = c.esp + 0x24u;  // 0061A15D lea edx, [esp+0x24]
        Push(c, c.edx);  // 0061A161 push edx
        W32(c.esp + 0x30u, c.ecx);  // 0061A162 mov [esp+0x30], ecx
        c.ecx = c.esp + 0x18u;  // 0061A166 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0061A16A push ecx
        c.edx = c.esp + 0x18u;  // 0061A16B lea edx, [esp+0x18]
        Push(c, c.edx);  // 0061A16F push edx
        Push(c, c.eax);  // 0061A170 push eax
        W32(c.esp + 0x34u, c.ebp);  // 0061A171 mov [esp+0x34], ebp
        W32(c.esp + 0x38u, c.ebx);  // 0061A175 mov [esp+0x38], ebx
        CallAt(c, R32(0x9222ACu), 0x0061A17F);  // 0061A179 call [0x009222AC]
        c.esp = c.esp + 0x10u;  // 0061A17F add esp, 0x10
        c.ecx = c.esp + 0x10u;  // 0061A182 lea ecx, [esp+0x10]
        W8(c.esp + 0x50u, uint8_t(0x2u));  // 0061A186 mov byte ptr [esp+0x50], 0x02
        CallAt(c, 0x0011D640, 0x0061A190);  // 0061A18B call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 0061A190 lea ecx, [esp+0x14]
        goto loc_0061A39C;  // 0061A194 jmp 0x0061A39C
    }
    c.eax = c.esp + 0x14u;  // 0061A199 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0061A19D push eax
    c.ecx = c.esp + 0x5Cu;  // 0061A19E lea ecx, [esp+0x5C]
    CallAt(c, 0x0011A0D0, 0x0061A1A7);  // 0061A1A2 call 0x0011A0D0
    Push(c, 0x80F9B4u);  // 0061A1A7 push 0x80F9B4
    Push(c, c.eax);  // 0061A1AC push eax
    W32(c.esp + 0x58u, 0x4u);  // 0061A1AD mov dword ptr [esp+0x58], 0x04
    CallAt(c, 0x0011D7C0, 0x0061A1BA);  // 0061A1B5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061A1BA add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0061A1BD lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0061A1C1 mov bl, al
    W32(c.esp + 0x50u, c.edi);  // 0061A1C3 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0061A1CC);  // 0061A1C7 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0061A1CE jz 0x0061A294
        Push(c, 0x80F9F8u);  // 0061A1D4 push 0x80F9F8
        c.ecx = c.esp + 0x18u;  // 0061A1D9 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0061A1E2);  // 0061A1DD call 0x0011EB50
        Push(c, 0x0u);  // 0061A1E2 push 0x00
        Push(c, 0x0u);  // 0061A1E4 push 0x00
        Push(c, 0x0u);  // 0061A1E6 push 0x00
        c.ecx = c.esp + 0x20u;  // 0061A1E8 lea ecx, [esp+0x20]
        Push(c, 0xD786B4Cu);  // 0061A1EC push 0xD786B4C
        Push(c, c.ecx);  // 0061A1F1 push ecx
        W32(c.esp + 0x64u, 0x5u);  // 0061A1F2 mov dword ptr [esp+0x64], 0x05
        CallAt(c, R32(0x9221C4u), 0x0061A200);  // 0061A1FA call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0061A200 add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 0061A203 lea ecx, [esp+0x14]
        c.esi = c.eax;  // 0061A207 mov esi, eax
        W32(c.esp + 0x50u, c.edi);  // 0061A209 mov [esp+0x50], edi
        CallAt(c, 0x0011D640, 0x0061A212);  // 0061A20D call 0x0011D640
        Push(c, 0x82DFEBu);  // 0061A212 push 0x82DFEB
        c.ecx = c.esp + 0x14u;  // 0061A217 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0061A220);  // 0061A21B call 0x0011EB50
        Push(c, 0x83AECCu);  // 0061A220 push 0x83AECC
        c.ecx = c.esp + 0x18u;  // 0061A225 lea ecx, [esp+0x18]
        W32(c.esp + 0x54u, 0x6u);  // 0061A229 mov dword ptr [esp+0x54], 0x06
        CallAt(c, 0x0011EB50, 0x0061A236);  // 0061A231 call 0x0011EB50
        c.edx = c.esp + 0x3Cu;  // 0061A236 lea edx, [esp+0x3C]
        Push(c, c.esi);  // 0061A23A push esi
        Push(c, c.edx);  // 0061A23B push edx
        W8(c.esp + 0x58u, uint8_t(0x7u));  // 0061A23C mov byte ptr [esp+0x58], 0x07
        CallAt(c, R32(0x922B20u), 0x0061A247);  // 0061A241 call [0x00922B20]
        c.esi = R32(c.eax);  // 0061A247 mov esi, [eax]
        c.ebp = R32(c.eax + 0x4u);  // 0061A249 mov ebp, [eax+0x04]
        c.ebx = R32(c.eax + 0x8u);  // 0061A24C mov ebx, [eax+0x08]
        c.ecx = R32(c.esp + 0x60u);  // 0061A24F mov ecx, [esp+0x60]
        c.esp = c.esp + 0x4u;  // 0061A253 add esp, 0x04
        c.eax = c.esp;  // 0061A256 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 0061A258 mov [esp+0x20], esp
        W32(c.eax, c.ecx);  // 0061A25C mov [eax], ecx
        CallAt(c, 0x00612920, 0x0061A263);  // 0061A25E call 0x00612920
        c.eax = R32(c.eax);  // 0061A263 mov eax, [eax]
        c.edx = c.esp + 0x28u;  // 0061A265 lea edx, [esp+0x28]
        Push(c, c.edx);  // 0061A269 push edx
        c.ecx = c.esp + 0x18u;  // 0061A26A lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0061A26E push ecx
        c.edx = c.esp + 0x20u;  // 0061A26F lea edx, [esp+0x20]
        Push(c, c.edx);  // 0061A273 push edx
        Push(c, c.eax);  // 0061A274 push eax
        W32(c.esp + 0x38u, c.esi);  // 0061A275 mov [esp+0x38], esi
        W32(c.esp + 0x3Cu, c.ebp);  // 0061A279 mov [esp+0x3C], ebp
        W32(c.esp + 0x40u, c.ebx);  // 0061A27D mov [esp+0x40], ebx
        CallAt(c, R32(0x9222ACu), 0x0061A287);  // 0061A281 call [0x009222AC]
        c.esp = c.esp + 0x14u;  // 0061A287 add esp, 0x14
        W8(c.esp + 0x50u, uint8_t(0x6u));  // 0061A28A mov byte ptr [esp+0x50], 0x06
        goto loc_0061A38F;  // 0061A28F jmp 0x0061A38F
    }
    c.eax = c.esp + 0x14u;  // 0061A294 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0061A298 push eax
    c.ecx = c.esp + 0x5Cu;  // 0061A299 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011A0D0, 0x0061A2A2);  // 0061A29D call 0x0011A0D0
    Push(c, 0x80F994u);  // 0061A2A2 push 0x80F994
    Push(c, c.eax);  // 0061A2A7 push eax
    W32(c.esp + 0x58u, 0x8u);  // 0061A2A8 mov dword ptr [esp+0x58], 0x08
    CallAt(c, 0x0011D7C0, 0x0061A2B5);  // 0061A2B0 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061A2B5 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0061A2B8 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0061A2BC mov bl, al
    W32(c.esp + 0x50u, c.edi);  // 0061A2BE mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0061A2C7);  // 0061A2C2 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0061A3A5;  // 0061A2C9 jz 0x0061A3A5
    Push(c, 0x80F9DCu);  // 0061A2CF push 0x80F9DC
    c.ecx = c.esp + 0x18u;  // 0061A2D4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061A2DD);  // 0061A2D8 call 0x0011EB50
    Push(c, 0x0u);  // 0061A2DD push 0x00
    Push(c, 0x0u);  // 0061A2DF push 0x00
    Push(c, 0x0u);  // 0061A2E1 push 0x00
    c.ecx = c.esp + 0x20u;  // 0061A2E3 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0061A2E7 push 0xD786B4C
    Push(c, c.ecx);  // 0061A2EC push ecx
    W32(c.esp + 0x64u, 0x9u);  // 0061A2ED mov dword ptr [esp+0x64], 0x09
    CallAt(c, R32(0x9221C4u), 0x0061A2FB);  // 0061A2F5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061A2FB add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0061A2FE lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 0061A302 mov [esp+0x1C], eax
    W32(c.esp + 0x50u, c.edi);  // 0061A306 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0061A30F);  // 0061A30A call 0x0011D640
    Push(c, 0x82DFEBu);  // 0061A30F push 0x82DFEB
    c.ecx = c.esp + 0x14u;  // 0061A314 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061A31D);  // 0061A318 call 0x0011EB50
    c.ebx = 0xAu;  // 0061A31D mov ebx, 0x0A
    Push(c, 0x83AECCu);  // 0061A322 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 0061A327 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebx);  // 0061A32B mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x0061A334);  // 0061A32F call 0x0011EB50
    c.edx = R32(c.esp + 0x58u);  // 0061A334 mov edx, [esp+0x58]
    Push(c, c.ecx);  // 0061A338 push ecx
    c.eax = c.esp;  // 0061A339 mov eax, esp
    W8(c.esp + 0x54u, uint8_t(0xBu));  // 0061A33B mov byte ptr [esp+0x54], 0x0B
    W32(c.esp + 0x24u, c.esp);  // 0061A340 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0061A344 mov [eax], edx
    CallAt(c, 0x00612920, 0x0061A34B);  // 0061A346 call 0x00612920
    c.esi = R32(c.eax);  // 0061A34B mov esi, [eax]
    c.esp = c.esp + 0x4u;  // 0061A34D add esp, 0x04
    c.eax = c.esp + 0x3Cu;  // 0061A350 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0061A354 push eax
    c.ecx = c.esp + 0x20u;  // 0061A355 lea ecx, [esp+0x20]
    CallAt(c, 0x00119DA0, 0x0061A35E);  // 0061A359 call 0x00119DA0
    c.ecx = R32(c.eax);  // 0061A35E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0061A360 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0061A363 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 0061A366 mov [esp+0x24], ecx
    c.ecx = c.esp + 0x24u;  // 0061A36A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0061A36E push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0061A36F mov [esp+0x2C], edx
    c.edx = c.esp + 0x14u;  // 0061A373 lea edx, [esp+0x14]
    W32(c.esp + 0x30u, c.eax);  // 0061A377 mov [esp+0x30], eax
    Push(c, c.edx);  // 0061A37B push edx
    c.eax = c.esp + 0x1Cu;  // 0061A37C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0061A380 push eax
    Push(c, c.esi);  // 0061A381 push esi
    CallAt(c, R32(0x9222ACu), 0x0061A388);  // 0061A382 call [0x009222AC]
    c.esp = c.esp + 0x10u;  // 0061A388 add esp, 0x10
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 0061A38B mov byte ptr [esp+0x50], bl
loc_0061A38F:
    c.ecx = c.esp + 0x14u;  // 0061A38F lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x0061A398);  // 0061A393 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0061A398 lea ecx, [esp+0x10]
loc_0061A39C:
    W32(c.esp + 0x50u, c.edi);  // 0061A39C mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0061A3A5);  // 0061A3A0 call 0x0011D640
loc_0061A3A5:
    Push(c, 0x83AE6Cu);  // 0061A3A5 push 0x83AE6C
    c.ecx = c.esp + 0x1Cu;  // 0061A3AA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0061A3B3);  // 0061A3AE call 0x0011EB50
    c.ecx = R32(c.esp + 0x58u);  // 0061A3B3 mov ecx, [esp+0x58]
    Push(c, c.ecx);  // 0061A3B7 push ecx
    W32(c.esp + 0x54u, 0xCu);  // 0061A3B8 mov dword ptr [esp+0x54], 0x0C
    CallAt(c, 0x0011DB20, 0x0061A3C5);  // 0061A3C0 call 0x0011DB20
    c.esi = c.eax;  // 0061A3C5 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061A3C7 add esp, 0x04
    if (c.esi == 0) {  // 0061A3CC jnz 0x0061A3D3
        c.esi = 0x922E94u;  // 0061A3CE mov esi, 0x922E94
    }
    Push(c, 0x28E36D6u);  // 0061A3D3 push 0x28E36D6
    c.ecx = c.esi;  // 0061A3D8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0061A3DF);  // 0061A3DA call 0x0011DB70
    if (c.eax == 0) {  // 0061A3E1 jnz 0x0061A3F5
        c.eax = R32(0x922EC0u);  // 0061A3E3 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0061A3E8 push eax
        Push(c, 0x28E36D6u);  // 0061A3E9 push 0x28E36D6
        c.ecx = c.esi;  // 0061A3EE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0061A3F5);  // 0061A3F0 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0061A3F5 mov eax, [eax]
    c.edx = c.esp + 0x18u;  // 0061A3F7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0061A3FB push edx
    Push(c, c.eax);  // 0061A3FC push eax
    CallAt(c, R32(0x9222BCu), 0x0061A403);  // 0061A3FD call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0061A403 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0061A406 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.edi);  // 0061A40A mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0061A413);  // 0061A40E call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 0061A413 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 0061A417 pop edi
    c.esi = Pop(c);  // 0061A418 pop esi
    c.ebp = Pop(c);  // 0061A419 pop ebp
    W32(c.fs_base, c.ecx);  // 0061A41A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061A421 pop ebx
    c.esp = c.esp + 0x44u;  // 0061A422 add esp, 0x44
    return Ret(c);  // 0061A425 ret
}

// BroLvl_pianlupo_Event5RuinsWave3 (0062A990): calls the script interface's GScr_GetEntArray ("ev5_ruins_spawn_trig3", "trigger"), ScrWait_NotifyName, Scr_HashName ("got past wave 2"), the script interface's Scr_QueueNotify, the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_ALC_05_ClearUp"), Scr_GetEntArray ("ev5_ruins_spawners3"), DynArray_Resize, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_f_PROLOGUE ("SQD_DEN_ALC_06_Clear"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_DEN_HAW_Watchout"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_IgothimDidjasee"), Scr_Free (notify hashes 0xFFFFFFFF, 0x40800000, 0x461C4000, 0x40400000); sets to 1 the bytes +0x30, +0x30, +0x30, +0x30, +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_Event5RuinsWave3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0062A990 push 0xFFFFFFFF
    Push(c, 0x355897u);  // 0062A992 push 0x355897
    c.eax = R32(c.fs_base);  // 0062A997 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062A99D push eax
    W32(c.fs_base, c.esp);  // 0062A99E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0062A9A5 sub esp, 0x18
    Push(c, c.ebx);  // 0062A9A8 push ebx
    Push(c, c.ebp);  // 0062A9A9 push ebp
    Push(c, c.esi);  // 0062A9AA push esi
    Push(c, c.edi);  // 0062A9AB push edi
    Push(c, 0x80F158u);  // 0062A9AC push 0x80F158
    c.ecx = c.esp + 0x14u;  // 0062A9B1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062A9BA);  // 0062A9B5 call 0x0011EB50
    Push(c, 0x83AA58u);  // 0062A9BA push 0x83AA58
    Push(c, c.ecx);  // 0062A9BF push ecx
    c.esi = 0u;  // 0062A9C0 xor esi, esi
    W32(c.esp + 0x20u, c.esp);  // 0062A9C2 mov [esp+0x20], esp
    c.edi = c.esp;  // 0062A9C6 mov edi, esp
    Push(c, c.esi);  // 0062A9C8 push esi
    Push(c, c.esi);  // 0062A9C9 push esi
    Push(c, c.esi);  // 0062A9CA push esi
    c.eax = c.esp + 0x24u;  // 0062A9CB lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0062A9CF push 0xD786B4C
    Push(c, c.eax);  // 0062A9D4 push eax
    W32(c.esp + 0x4Cu, c.esi);  // 0062A9D5 mov [esp+0x4C], esi
    CallAt(c, R32(0x9221C4u), 0x0062A9DF);  // 0062A9D9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062A9DF add esp, 0x14
    W32(c.edi, c.eax);  // 0062A9E2 mov [edi], eax
    CallAt(c, 0x0011E750, 0x0062A9E9);  // 0062A9E4 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0062A9E9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0062A9EC lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0062A9F0 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062A9FD);  // 0062A9F8 call 0x0011D640
    W32(c.esp + 0x1Cu, c.esi);  // 0062A9FD mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 0062AA01 mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 0062AA05 mov [esp+0x24], esi
    c.ecx = R32(0x921F04u);  // 0062AA09 mov ecx, [0x00921F04]
    W32(c.ecx + 0x91Cu, c.esi);  // 0062AA0F mov [ecx+0x91C], esi
    c.eax = R32(0x921F04u);  // 0062AA15 mov eax, [0x00921F04]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x30u, 0x1u);  // 0062AA1C mov dword ptr [esp+0x30], 0x01
    if (ua != ub) {  // 0062AA24 jz 0x0062AA2B
        c.edi = c.eax + 0x4u;  // 0062AA26 lea edi, [eax+0x04]
        goto loc_0062AA2D;  // 0062AA29 jmp 0x0062AA2D
    }
    c.edi = 0u;  // 0062AA2B xor edi, edi
loc_0062AA2D:
    c.edx = c.esp + 0x18u;  // 0062AA2D lea edx, [esp+0x18]
    Push(c, 0x80EB9Cu);  // 0062AA31 push 0x80EB9C
    Push(c, c.edx);  // 0062AA36 push edx
    CallAt(c, 0x0011D890, 0x0062AA3C);  // 0062AA37 call 0x0011D890
    c.eax = R32(c.eax);  // 0062AA3C mov eax, [eax]
    c.ecx = R32(c.edi);  // 0062AA3E mov ecx, [edi]
    Push(c, c.eax);  // 0062AA40 push eax
    Push(c, c.ecx);  // 0062AA41 push ecx
    CallAt(c, R32(0x9221A4u), 0x0062AA48);  // 0062AA42 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0062AA48 add esp, 0x10
    Push(c, 0x7F5A70u);  // 0062AA4B push 0x7F5A70
    c.ecx = c.esp + 0x14u;  // 0062AA50 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062AA59);  // 0062AA54 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0062AA59 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x854u);  // 0062AA5E mov eax, [eax+0x854]
    Push(c, c.esi);  // 0062AA64 push esi
    Push(c, c.esi);  // 0062AA65 push esi
    c.ecx = c.esp + 0x18u;  // 0062AA66 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0062AA6A push ecx
    Push(c, c.eax);  // 0062AA6B push eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0062AA6C mov byte ptr [esp+0x40], 0x02
    CallAt(c, R32(0x92220Cu), 0x0062AA77);  // 0062AA71 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0062AA77 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0062AA7A lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0062AA7E mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x0062AA88);  // 0062AA83 call 0x0011D640
    Push(c, 0x810D38u);  // 0062AA88 push 0x810D38
    c.ecx = c.esp + 0x14u;  // 0062AA8D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062AA96);  // 0062AA91 call 0x0011EB50
    Push(c, c.esi);  // 0062AA96 push esi
    c.edx = c.esp + 0x20u;  // 0062AA97 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0062AA9B push edx
    c.eax = 0xD786B4Cu;  // 0062AA9C mov eax, 0xD786B4C
    Push(c, c.eax);  // 0062AAA1 push eax
    c.eax = c.esp + 0x1Cu;  // 0062AAA2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0062AAA6 push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 0062AAA7 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011F5D0, 0x0062AAB1);  // 0062AAAC call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0062AAB1 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0062AAB4 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0062AAB8 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x0062AAC2);  // 0062AABD call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 0062AAC2 mov ecx, [esp+0x24]
    c.eax = 0u;  // 0062AAC6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 0062AACA setnle al
    if (c.eax == c.esi) goto loc_0062ABBF;  // 0062AACF jz 0x0062ABBF
    c.ebx = 0u;  // 0062AAD5 xor ebx, ebx
    c.edi = 0x1u;  // 0062AAD7 mov edi, 0x01
    c.esp = c.esp;  // 0062AADC lea esp, [esp]
loc_0062AAE0:
    c.ebp = c.edi - 0x1u;  // 0062AAE0 lea ebp, [edi-0x01]
    if (c.ebp < c.ecx) {  // 0062AAE5 jnb 0x0062AAF0
        c.ecx = R32(c.esp + 0x1Cu);  // 0062AAE7 mov ecx, [esp+0x1C]
        c.eax = c.ebx + c.ecx * 1;  // 0062AAEB lea eax, [ebx+ecx*1]
        goto loc_0062AB04;  // 0062AAEE jmp 0x0062AB04
    }
    c.edx = c.edi + 0x3u;  // 0062AAF0 lea edx, [edi+0x03]
    Push(c, c.edx);  // 0062AAF3 push edx
    Push(c, c.edi);  // 0062AAF4 push edi
    c.ecx = c.esp + 0x24u;  // 0062AAF5 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0062AAFE);  // 0062AAF9 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 0062AAFE mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebx;  // 0062AB02 add eax, ebx
loc_0062AB04:
    c.eax = R32(c.eax);  // 0062AB04 mov eax, [eax]
    Push(c, c.esi);  // 0062AB06 push esi
    Push(c, c.eax);  // 0062AB07 push eax
    CallAt(c, R32(0x922520u), 0x0062AB0E);  // 0062AB08 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0062AB0E add esp, 0x08
    Push(c, 0x7F6000u);  // 0062AB11 push 0x7F6000
    Push(c, c.ecx);  // 0062AB16 push ecx
    c.esi = c.eax;  // 0062AB17 mov esi, eax
    c.eax = c.esp;  // 0062AB19 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0062AB1B mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0062AB1F mov [eax], esi
    CallAt(c, 0x0011E750, 0x0062AB26);  // 0062AB21 call 0x0011E750
    Push(c, 0x40800000u);  // 0062AB26 push 0x40800000
    Push(c, c.esi);  // 0062AB2B push esi
    CallAt(c, R32(0x922DF4u), 0x0062AB32);  // 0062AB2C call [0x00922DF4]
    Push(c, 0x461C4000u);  // 0062AB32 push 0x461C4000
    Push(c, c.esi);  // 0062AB37 push esi
    CallAt(c, R32(0x922D0Cu), 0x0062AB3E);  // 0062AB38 call [0x00922D0C]
    c.eax = R32(c.esp + 0x3Cu);  // 0062AB3E mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 0062AB42 add esp, 0x18
    if (c.ebp < c.eax) {  // 0062AB47 jnb 0x0062AB52
        c.ecx = R32(c.esp + 0x1Cu);  // 0062AB49 mov ecx, [esp+0x1C]
        c.ebp = c.ebx + c.ecx * 1;  // 0062AB4D lea ebp, [ebx+ecx*1]
        goto loc_0062AB67;  // 0062AB50 jmp 0x0062AB67
    }
    c.edx = c.edi + 0x3u;  // 0062AB52 lea edx, [edi+0x03]
    Push(c, c.edx);  // 0062AB55 push edx
    Push(c, c.edi);  // 0062AB56 push edi
    c.ecx = c.esp + 0x24u;  // 0062AB57 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0062AB60);  // 0062AB5B call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 0062AB60 mov eax, [esp+0x1C]
    c.ebp = c.ebx + c.eax * 1;  // 0062AB64 lea ebp, [ebx+eax*1]
loc_0062AB67:
    Push(c, 0x10u);  // 0062AB67 push 0x10
    CallAt(c, R32(0x922928u), 0x0062AB6F);  // 0062AB69 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062AB6F add esp, 0x04
    if (c.eax != 0) {  // 0062AB74 jz 0x0062AB8E
        W32(c.eax, 0x7F4A28u);  // 0062AB76 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x613B50u);  // 0062AB7C mov dword ptr [eax+0x04], 0x613B50
        W32(c.eax + 0x8u, c.esi);  // 0062AB83 mov [eax+0x08], esi
        c.ecx = R32(c.ebp);  // 0062AB86 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 0062AB89 mov [eax+0x0C], ecx
        goto loc_0062AB90;  // 0062AB8C jmp 0x0062AB90
    }
    c.eax = 0u;  // 0062AB8E xor eax, eax
loc_0062AB90:
    Push(c, 0x0u);  // 0062AB90 push 0x00
    Push(c, c.eax);  // 0062AB92 push eax
    Push(c, c.esi);  // 0062AB93 push esi
    Push(c, 0x0u);  // 0062AB94 push 0x00
    Push(c, 0x0u);  // 0062AB96 push 0x00
    Push(c, 0x0u);  // 0062AB98 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062ABA0);  // 0062AB9A call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 0062ABA0 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 0062ABA4 add esp, 0x18
    c.edi = c.edi + 1u;  // 0062ABA7 inc edi
    c.eax = 0u;  // 0062ABA8 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 0062ABAA add ebx, 0x04
    c.edx = c.edi - 0x1u;  // 0062ABAD lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0062ABB2 setl al
    c.esi = 0u;  // 0062ABB5 xor esi, esi
    if (c.eax != 0) goto loc_0062AAE0;  // 0062ABB9 jnz 0x0062AAE0
loc_0062ABBF:
    Push(c, 0x801E8Cu);  // 0062ABBF push 0x801E8C
    c.ecx = c.esp + 0x14u;  // 0062ABC4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062ABCD);  // 0062ABC8 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0062ABCD mov edx, [0x00921F04]
    LoadSS(c, 0, R32(0x83EAF4u));  // 0062ABD3 movss xmm0, dword ptr [0x0083EAF4]
    c.ecx = c.esp + 0x14u;  // 0062ABDB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0062ABDF push ecx
    Push(c, c.eax);  // 0062ABE0 push eax
    Push(c, c.ecx);  // 0062ABE1 push ecx
    c.ecx = R32(c.edx + 0x960u);  // 0062ABE2 mov ecx, [edx+0x960]
    c.eax = c.esp;  // 0062ABE8 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0062ABEA mov [esp+0x24], esp
    Push(c, 0x625AD0u);  // 0062ABEE push 0x625AD0
    Push(c, c.esi);  // 0062ABF3 push esi
    Push(c, c.esi);  // 0062ABF4 push esi
    Push(c, c.esi);  // 0062ABF5 push esi
    Push(c, c.esi);  // 0062ABF6 push esi
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 0062ABF7 mov byte ptr [esp+0x50], 0x04
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0062ABFC movss [esp+0x34], xmm0
    W32(c.eax, c.ecx);  // 0062AC02 mov [eax], ecx
    CallAt(c, 0x0045AC20, 0x0062AC09);  // 0062AC04 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 0062AC09 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 0062AC0C lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0062AC10 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x0062AC1A);  // 0062AC15 call 0x0011D640
    Push(c, 0x40400000u);  // 0062AC1A push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0062AC24);  // 0062AC1F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0062AC24 add esp, 0x04
    Push(c, 0x810D20u);  // 0062AC27 push 0x810D20
    c.ecx = c.esp + 0x14u;  // 0062AC2C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062AC35);  // 0062AC30 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0062AC35 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 0062AC3B mov eax, [edx+0x960]
    Push(c, c.esi);  // 0062AC41 push esi
    Push(c, c.esi);  // 0062AC42 push esi
    c.ecx = c.esp + 0x18u;  // 0062AC43 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0062AC47 push ecx
    Push(c, c.eax);  // 0062AC48 push eax
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 0062AC49 mov byte ptr [esp+0x40], 0x05
    CallAt(c, R32(0x92220Cu), 0x0062AC54);  // 0062AC4E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0062AC54 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0062AC57 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0062AC5B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x0062AC65);  // 0062AC60 call 0x0011D640
    Push(c, 0x40400000u);  // 0062AC65 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0062AC6F);  // 0062AC6A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0062AC6F add esp, 0x04
    Push(c, 0x8093DCu);  // 0062AC72 push 0x8093DC
    c.ecx = c.esp + 0x18u;  // 0062AC77 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0062AC80);  // 0062AC7B call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0062AC80 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0062AC86 mov eax, [edx+0x854]
    Push(c, c.esi);  // 0062AC8C push esi
    Push(c, c.esi);  // 0062AC8D push esi
    c.ecx = c.esp + 0x1Cu;  // 0062AC8E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0062AC92 push ecx
    Push(c, c.eax);  // 0062AC93 push eax
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 0062AC94 mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x92220Cu), 0x0062AC9F);  // 0062AC99 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0062AC9F add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0062ACA2 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0062ACA6 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x0062ACB0);  // 0062ACAB call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 0062ACB0 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0062ACB6 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 0062ACBE jz 0x0062ACC9
        Push(c, c.eax);  // 0062ACC0 push eax
        CallAt(c, 0x002F5E10, 0x0062ACC6);  // 0062ACC1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062ACC6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 0062ACC9 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0062ACCD pop edi
    c.esi = Pop(c);  // 0062ACCE pop esi
    c.ebp = Pop(c);  // 0062ACCF pop ebp
    W32(c.fs_base, c.ecx);  // 0062ACD0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062ACD7 pop ebx
    c.esp = c.esp + 0x24u;  // 0062ACD8 add esp, 0x24
    return Ret(c);  // 0062ACDB ret
}

// BroLvl_pianlupo_Event5RuinsWave2 (00631E00): calls the script interface's GScr_GetEntArray ("ev5_ruins_spawn_trig2", "trigger"), ScrWait_NotifyName, Scr_HashName ("got past wave 1"), the script interface's Scr_QueueNotify, the script interface's GScr_PlaySoundWithNotify ("SQD_DEN_SPD_10_TakeCover"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("ev5_ruins_spawners2"), DynArray_Resize, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_Igothim"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_HAW_Firethatriflepr"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_DEN_Icouldusea"), Scr_Free (notify hashes 0xFFFFFFFF, 0x40800000, 0x461C4000, 0x40400000, 0x40000000); sets to 1 the bytes +0x30, +0x30, +0x30, +0x30, +0x30 of an object it holds (the level object for a notify); threads of BroLvl_piano_lupo_Event5RuinsWave3, BroLvl_piano_lupo_Event5RuinsWave3Trigger; in an SEH frame, its script strings released
void BroLvl_pianlupo_Event5RuinsWave2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00631E00 push 0xFFFFFFFF
    Push(c, 0x3560F9u);  // 00631E02 push 0x3560F9
    c.eax = R32(c.fs_base);  // 00631E07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00631E0D push eax
    W32(c.fs_base, c.esp);  // 00631E0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00631E15 sub esp, 0x18
    Push(c, c.ebx);  // 00631E18 push ebx
    Push(c, c.ebp);  // 00631E19 push ebp
    Push(c, c.esi);  // 00631E1A push esi
    Push(c, c.edi);  // 00631E1B push edi
    Push(c, 0x80F134u);  // 00631E1C push 0x80F134
    c.ecx = c.esp + 0x14u;  // 00631E21 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00631E2A);  // 00631E25 call 0x0011EB50
    Push(c, 0x83AA58u);  // 00631E2A push 0x83AA58
    Push(c, c.ecx);  // 00631E2F push ecx
    c.ebx = 0u;  // 00631E30 xor ebx, ebx
    W32(c.esp + 0x20u, c.esp);  // 00631E32 mov [esp+0x20], esp
    c.esi = c.esp;  // 00631E36 mov esi, esp
    Push(c, c.ebx);  // 00631E38 push ebx
    Push(c, c.ebx);  // 00631E39 push ebx
    Push(c, c.ebx);  // 00631E3A push ebx
    c.eax = c.esp + 0x24u;  // 00631E3B lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00631E3F push 0xD786B4C
    Push(c, c.eax);  // 00631E44 push eax
    W32(c.esp + 0x4Cu, c.ebx);  // 00631E45 mov [esp+0x4C], ebx
    CallAt(c, R32(0x9221C4u), 0x00631E4F);  // 00631E49 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00631E4F add esp, 0x14
    W32(c.esi, c.eax);  // 00631E52 mov [esi], eax
    CallAt(c, 0x0011E750, 0x00631E59);  // 00631E54 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00631E59 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00631E5C lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00631E60 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00631E6D);  // 00631E68 call 0x0011D640
    W32(c.esp + 0x1Cu, c.ebx);  // 00631E6D mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00631E71 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00631E75 mov [esp+0x24], ebx
    c.eax = R32(0x921F04u);  // 00631E79 mov eax, [0x00921F04]
    ua = c.eax; ub = c.ebx;
    c.edi = 0x1u;  // 00631E80 mov edi, 0x01
    W32(c.esp + 0x30u, c.edi);  // 00631E85 mov [esp+0x30], edi
    if (ua != ub) {  // 00631E89 jz 0x00631E90
        c.esi = c.eax + 0x4u;  // 00631E8B lea esi, [eax+0x04]
        goto loc_00631E92;  // 00631E8E jmp 0x00631E92
    }
    c.esi = 0u;  // 00631E90 xor esi, esi
loc_00631E92:
    c.ecx = c.esp + 0x18u;  // 00631E92 lea ecx, [esp+0x18]
    Push(c, 0x80EBB0u);  // 00631E96 push 0x80EBB0
    Push(c, c.ecx);  // 00631E9B push ecx
    CallAt(c, 0x0011D890, 0x00631EA1);  // 00631E9C call 0x0011D890
    c.eax = R32(c.eax);  // 00631EA1 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00631EA3 mov ecx, [esi]
    Push(c, c.eax);  // 00631EA5 push eax
    Push(c, c.ecx);  // 00631EA6 push ecx
    CallAt(c, R32(0x9221A4u), 0x00631EAD);  // 00631EA7 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00631EAD add esp, 0x10
    Push(c, 0x811404u);  // 00631EB0 push 0x811404
    c.ecx = c.esp + 0x14u;  // 00631EB5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00631EBE);  // 00631EB9 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00631EBE mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00631EC4 mov eax, [edx+0x854]
    Push(c, c.ebx);  // 00631ECA push ebx
    Push(c, c.ebx);  // 00631ECB push ebx
    c.ecx = c.esp + 0x18u;  // 00631ECC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00631ED0 push ecx
    Push(c, c.eax);  // 00631ED1 push eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00631ED2 mov byte ptr [esp+0x40], 0x02
    CallAt(c, R32(0x92220Cu), 0x00631EDD);  // 00631ED7 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00631EDD add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00631EE0 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00631EE4 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x00631EEE);  // 00631EE9 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00631EEE mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 00631EF5 jz 0x00631EFC
        c.eax = c.eax + 0x4u;  // 00631EF7 add eax, 0x04
        goto loc_00631EFE;  // 00631EFA jmp 0x00631EFE
    }
    c.eax = 0u;  // 00631EFC xor eax, eax
loc_00631EFE:
    c.esi = R32(c.eax);  // 00631EFE mov esi, [eax]
    Push(c, 0xCu);  // 00631F00 push 0x0C
    CallAt(c, R32(0x922928u), 0x00631F08);  // 00631F02 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00631F08 add esp, 0x04
    if (c.eax != c.ebx) {  // 00631F0D jz 0x00631F21
        W32(c.eax, 0x7F5BA0u);  // 00631F0F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62A990u);  // 00631F15 mov dword ptr [eax+0x04], 0x62A990
        W32(c.eax + 0x8u, c.esi);  // 00631F1C mov [eax+0x08], esi
        goto loc_00631F23;  // 00631F1F jmp 0x00631F23
    }
    c.eax = 0u;  // 00631F21 xor eax, eax
loc_00631F23:
    Push(c, c.ebx);  // 00631F23 push ebx
    Push(c, c.eax);  // 00631F24 push eax
    Push(c, c.esi);  // 00631F25 push esi
    Push(c, c.ebx);  // 00631F26 push ebx
    Push(c, c.ebx);  // 00631F27 push ebx
    Push(c, c.ebx);  // 00631F28 push ebx
    CallAt(c, R32(0x92216Cu), 0x00631F2F);  // 00631F29 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00631F2F add esp, 0x18
    Push(c, 0x8113F0u);  // 00631F32 push 0x8113F0
    c.ecx = c.esp + 0x14u;  // 00631F37 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00631F40);  // 00631F3B call 0x0011EB50
    Push(c, c.ebx);  // 00631F40 push ebx
    c.edx = c.esp + 0x20u;  // 00631F41 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00631F45 push edx
    c.eax = 0xD786B4Cu;  // 00631F46 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00631F4B push eax
    c.eax = c.esp + 0x1Cu;  // 00631F4C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00631F50 push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 00631F51 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011F5D0, 0x00631F5B);  // 00631F56 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00631F5B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00631F5E lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00631F62 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x00631F6C);  // 00631F67 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00631F6C mov ecx, [esp+0x24]
    c.eax = 0u;  // 00631F70 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00631F74 setnle al
    if (c.eax == c.ebx) goto loc_00632060;  // 00631F79 jz 0x00632060
loc_00631F80:
    c.ebp = c.edi - 0x1u;  // 00631F80 lea ebp, [edi-0x01]
    if (c.ebp < c.ecx) {  // 00631F85 jnb 0x00631F90
        c.ecx = R32(c.esp + 0x1Cu);  // 00631F87 mov ecx, [esp+0x1C]
        c.eax = c.ebx + c.ecx * 1;  // 00631F8B lea eax, [ebx+ecx*1]
        goto loc_00631FA4;  // 00631F8E jmp 0x00631FA4
    }
    c.edx = c.edi + 0x3u;  // 00631F90 lea edx, [edi+0x03]
    Push(c, c.edx);  // 00631F93 push edx
    Push(c, c.edi);  // 00631F94 push edi
    c.ecx = c.esp + 0x24u;  // 00631F95 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00631F9E);  // 00631F99 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00631F9E mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebx;  // 00631FA2 add eax, ebx
loc_00631FA4:
    c.eax = R32(c.eax);  // 00631FA4 mov eax, [eax]
    Push(c, 0x0u);  // 00631FA6 push 0x00
    Push(c, c.eax);  // 00631FA8 push eax
    CallAt(c, R32(0x922520u), 0x00631FAF);  // 00631FA9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00631FAF add esp, 0x08
    Push(c, 0x7F6000u);  // 00631FB2 push 0x7F6000
    Push(c, c.ecx);  // 00631FB7 push ecx
    c.esi = c.eax;  // 00631FB8 mov esi, eax
    c.eax = c.esp;  // 00631FBA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00631FBC mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00631FC0 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00631FC7);  // 00631FC2 call 0x0011E750
    Push(c, 0x40800000u);  // 00631FC7 push 0x40800000
    Push(c, c.esi);  // 00631FCC push esi
    CallAt(c, R32(0x922DF4u), 0x00631FD3);  // 00631FCD call [0x00922DF4]
    Push(c, 0x461C4000u);  // 00631FD3 push 0x461C4000
    Push(c, c.esi);  // 00631FD8 push esi
    CallAt(c, R32(0x922D0Cu), 0x00631FDF);  // 00631FD9 call [0x00922D0C]
    c.eax = R32(c.esp + 0x3Cu);  // 00631FDF mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 00631FE3 add esp, 0x18
    if (c.ebp < c.eax) {  // 00631FE8 jnb 0x00631FF3
        c.ecx = R32(c.esp + 0x1Cu);  // 00631FEA mov ecx, [esp+0x1C]
        c.ebp = c.ebx + c.ecx * 1;  // 00631FEE lea ebp, [ebx+ecx*1]
        goto loc_00632008;  // 00631FF1 jmp 0x00632008
    }
    c.edx = c.edi + 0x3u;  // 00631FF3 lea edx, [edi+0x03]
    Push(c, c.edx);  // 00631FF6 push edx
    Push(c, c.edi);  // 00631FF7 push edi
    c.ecx = c.esp + 0x24u;  // 00631FF8 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00632001);  // 00631FFC call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00632001 mov eax, [esp+0x1C]
    c.ebp = c.ebx + c.eax * 1;  // 00632005 lea ebp, [ebx+eax*1]
loc_00632008:
    Push(c, 0x10u);  // 00632008 push 0x10
    CallAt(c, R32(0x922928u), 0x00632010);  // 0063200A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00632010 add esp, 0x04
    if (c.eax != 0) {  // 00632015 jz 0x0063202F
        W32(c.eax, 0x7F4A28u);  // 00632017 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x6139A0u);  // 0063201D mov dword ptr [eax+0x04], 0x6139A0
        W32(c.eax + 0x8u, c.esi);  // 00632024 mov [eax+0x08], esi
        c.ecx = R32(c.ebp);  // 00632027 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 0063202A mov [eax+0x0C], ecx
        goto loc_00632031;  // 0063202D jmp 0x00632031
    }
    c.eax = 0u;  // 0063202F xor eax, eax
loc_00632031:
    Push(c, 0x0u);  // 00632031 push 0x00
    Push(c, c.eax);  // 00632033 push eax
    Push(c, c.esi);  // 00632034 push esi
    Push(c, 0x0u);  // 00632035 push 0x00
    Push(c, 0x0u);  // 00632037 push 0x00
    Push(c, 0x0u);  // 00632039 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00632041);  // 0063203B call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 00632041 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 00632045 add esp, 0x18
    c.edi = c.edi + 1u;  // 00632048 inc edi
    c.eax = 0u;  // 00632049 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 0063204B add ebx, 0x04
    c.edx = c.edi - 0x1u;  // 0063204E lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00632053 setl al
    if (c.eax != 0) goto loc_00631F80;  // 00632058 jnz 0x00631F80
    c.ebx = 0u;  // 0063205E xor ebx, ebx
loc_00632060:
    Push(c, 0x40400000u);  // 00632060 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0063206A);  // 00632065 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063206A add esp, 0x04
    Push(c, 0x8113E0u);  // 0063206D push 0x8113E0
    c.ecx = c.esp + 0x14u;  // 00632072 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063207B);  // 00632076 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0063207B mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x854u);  // 00632080 mov eax, [eax+0x854]
    Push(c, c.ebx);  // 00632086 push ebx
    Push(c, c.ebx);  // 00632087 push ebx
    c.ecx = c.esp + 0x18u;  // 00632088 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0063208C push ecx
    Push(c, c.eax);  // 0063208D push eax
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 0063208E mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x92220Cu), 0x00632099);  // 00632093 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00632099 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0063209C lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006320A0 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x006320AA);  // 006320A5 call 0x0011D640
    Push(c, 0x40000000u);  // 006320AA push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006320B4);  // 006320AF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006320B4 add esp, 0x04
    Push(c, 0x808A80u);  // 006320B7 push 0x808A80
    c.ecx = c.esp + 0x14u;  // 006320BC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006320C5);  // 006320C0 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006320C5 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 006320CB mov eax, [edx+0x880]
    Push(c, c.ebx);  // 006320D1 push ebx
    Push(c, c.ebx);  // 006320D2 push ebx
    c.ecx = c.esp + 0x18u;  // 006320D3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006320D7 push ecx
    Push(c, c.eax);  // 006320D8 push eax
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 006320D9 mov byte ptr [esp+0x40], 0x05
    CallAt(c, R32(0x92220Cu), 0x006320E4);  // 006320DE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006320E4 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006320E7 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006320EB mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x006320F5);  // 006320F0 call 0x0011D640
    Push(c, 0x40400000u);  // 006320F5 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006320FF);  // 006320FA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006320FF add esp, 0x04
    Push(c, 0x8113C8u);  // 00632102 push 0x8113C8
    c.ecx = c.esp + 0x18u;  // 00632107 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00632110);  // 0063210B call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00632110 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 00632116 mov eax, [edx+0x960]
    Push(c, c.ebx);  // 0063211C push ebx
    Push(c, c.ebx);  // 0063211D push ebx
    c.ecx = c.esp + 0x1Cu;  // 0063211E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00632122 push ecx
    Push(c, c.eax);  // 00632123 push eax
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 00632124 mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x92220Cu), 0x0063212F);  // 00632129 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063212F add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00632132 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00632136 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x00632140);  // 0063213B call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 00632140 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00632146 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 0063214E jz 0x00632159
        Push(c, c.eax);  // 00632150 push eax
        CallAt(c, 0x002F5E10, 0x00632156);  // 00632151 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00632156 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 00632159 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0063215D pop edi
    c.esi = Pop(c);  // 0063215E pop esi
    c.ebp = Pop(c);  // 0063215F pop ebp
    W32(c.fs_base, c.ecx);  // 00632160 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00632167 pop ebx
    c.esp = c.esp + 0x24u;  // 00632168 add esp, 0x24
    return Ret(c);  // 0063216B ret
}

// BroLvl_pianlupo_ScrIface_Jump9E8_ScriptKeyTable_Find_kick_gate (006340E0): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's ScrEnt_SetAnimname ("kick_gate"), BroLvl_pianlupo_RunWithOneEntryArray ("gate_kick"), BroLvl_pianlupo_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_62F7F0, BroLvl_pianlupo_RunWithOneEntryArray_62FB20, Scr_StartThread_ent_str_f_f_ORAN, Scr_HashName ("kick"), Scr_HashName ("single_anim"), Scr_WaitTillArgs, the script interface's Scr_QueueNotify, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's ScrEnt_SetAnimname, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Ent_RotateYaw, the script interface's GScr_PlaySound, the script interface's Ent_RotateYaw, the script interface's GScr_PlaySound, ScrWait_NotifyName ("rotatedone", "rotatedone", "rotatedone"), the script interface's GScr_ConnectPaths (2 times) (notify hashes 0xFFFFFFFF, 0x4C202FDE, 0x555635D6, 0x13C3D9C2, 0xF3E42C21, 0x3F000000, 0xC2B40000, 0x42B40000); in an SEH frame, its script strings released
void BroLvl_pianlupo_ScrIface_Jump9E8_ScriptKeyTable_Find_kick_gate(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006340E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006340E6 push 0xFFFFFFFF
    Push(c, 0x356303u);  // 006340E8 push 0x356303
    Push(c, c.eax);  // 006340ED push eax
    W32(c.fs_base, c.esp);  // 006340EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006340F5 sub esp, 0x08
    Push(c, c.esi);  // 006340F8 push esi
    c.esi = R32(c.esp + 0x20u);  // 006340F9 mov esi, [esp+0x20]
    Push(c, c.edi);  // 006340FD push edi
    Push(c, c.esi);  // 006340FE push esi
    CallAt(c, 0x0011DB20, 0x00634104);  // 006340FF call 0x0011DB20
    c.edi = c.eax;  // 00634104 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00634106 add esp, 0x04
    if (c.edi == 0) {  // 0063410B jnz 0x00634112
        c.edi = 0x922E94u;  // 0063410D mov edi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 00634112 push 0x4C202FDE
    c.ecx = c.edi;  // 00634117 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0063411E);  // 00634119 call 0x0011DB70
    if (c.eax == 0) {  // 00634120 jnz 0x0063413C
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00634122 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 00634127 mov byte ptr [esp+0x08], al
        c.ecx = R32(c.esp + 0x8u);  // 0063412B mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 0063412F push ecx
        Push(c, 0x4C202FDEu);  // 00634130 push 0x4C202FDE
        c.ecx = c.edi;  // 00634135 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0063413C);  // 00634137 call 0x0011EA10
    }
    c.edx = c.esp + 0xCu;  // 0063413C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00634140 push edx
    c.ecx = c.esp + 0xCu;  // 00634141 lea ecx, [esp+0x0C]
    W8(c.eax, uint8_t(0x1u));  // 00634145 mov byte ptr [eax], 0x01
    W32(c.esp + 0xCu, c.esi);  // 00634148 mov [esp+0x0C], esi
    CallAt(c, 0x0011A170, 0x00634151);  // 0063414C call 0x0011A170
    Push(c, c.eax);  // 00634151 push eax
    Push(c, c.esi);  // 00634152 push esi
    W32(c.esp + 0x20u, 0x0u);  // 00634153 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011DB20, 0x00634160);  // 0063415B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00634160 add esp, 0x04
    if (c.eax == 0) {  // 00634165 jnz 0x0063416C
        c.eax = 0x922E94u;  // 00634167 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 0063416C push 0x555635D6
    c.ecx = c.eax;  // 00634171 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00634178);  // 00634173 call 0x00458DA0
    c.ecx = c.eax;  // 00634178 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0063417F);  // 0063417A call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 0063417F lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00634183 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00634190);  // 0063418B call 0x0011D640
    Push(c, 0x8115E4u);  // 00634190 push 0x8115E4
    c.ecx = c.esp + 0xCu;  // 00634195 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0063419E);  // 00634199 call 0x0011EB50
    Push(c, c.ecx);  // 0063419E push ecx
    c.eax = c.esp + 0xCu;  // 0063419F lea eax, [esp+0x0C]
    c.ecx = c.esp;  // 006341A3 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006341A5 mov [esp+0x10], esp
    Push(c, c.eax);  // 006341A9 push eax
    W32(c.esp + 0x20u, 0x1u);  // 006341AA mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x006341B7);  // 006341B2 call 0x0011D5E0
    Push(c, c.esi);  // 006341B7 push esi
    CallAt(c, R32(0x922C44u), 0x006341BE);  // 006341B8 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006341BE add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006341C1 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006341C5 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006341D2);  // 006341CD call 0x0011D640
    Push(c, 0x8115D8u);  // 006341D2 push 0x8115D8
    c.ecx = c.esp + 0x28u;  // 006341D7 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006341E0);  // 006341DB call 0x0011EB50
    Push(c, c.ecx);  // 006341E0 push ecx
    c.eax = c.esp;  // 006341E1 mov eax, esp
    W32(c.esp + 0x1Cu, 0x2u);  // 006341E3 mov dword ptr [esp+0x1C], 0x02
    W32(c.esp + 0x10u, c.esp);  // 006341EB mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006341EF mov [eax], esi
    CallAt(c, 0x0062FA90, 0x006341F6);  // 006341F1 call 0x0062FA90
    c.ecx = R32(c.esp + 0x2Cu);  // 006341F6 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 006341FA add esp, 0x04
    Push(c, c.ecx);  // 006341FD push ecx
    Push(c, c.ecx);  // 006341FE push ecx
    c.ecx = c.esp;  // 006341FF mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00634201 mov [esp+0x14], esp
    Push(c, 0x922E90u);  // 00634205 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0063420F);  // 0063420A call 0x0011D5E0
    c.eax = 0x13C3D9C2u;  // 0063420F mov eax, 0x13C3D9C2
    Push(c, c.eax);  // 00634214 push eax
    Push(c, c.ecx);  // 00634215 push ecx
    c.eax = c.esp;  // 00634216 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00634218 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0063421C mov [eax], esi
    CallAt(c, 0x0062F7F0, 0x00634223);  // 0063421E call 0x0062F7F0
    c.esp = c.esp + 0xCu;  // 00634223 add esp, 0x0C
    c.eax = c.esp;  // 00634226 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00634228 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0063422C mov [eax], esi
    CallAt(c, 0x0062FB20, 0x00634233);  // 0063422E call 0x0062FB20
    c.esp = c.esp + 0x4u;  // 00634233 add esp, 0x04
    c.edx = c.esp + 0x28u;  // 00634236 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0063423A push edx
    Push(c, 0x922E90u);  // 0063423B push 0x922E90
    c.eax = c.esp + 0x14u;  // 00634240 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00634244 push eax
    Push(c, c.ecx);  // 00634245 push ecx
    c.eax = c.esp;  // 00634246 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00634248 mov [esp+0x18], esp
    Push(c, 0x626F50u);  // 0063424C push 0x626F50
    Push(c, 0x0u);  // 00634251 push 0x00
    Push(c, 0x0u);  // 00634253 push 0x00
    Push(c, 0x0u);  // 00634255 push 0x00
    Push(c, 0x0u);  // 00634257 push 0x00
    W32(c.esp + 0x30u, 0x13C3D9C2u);  // 00634259 mov dword ptr [esp+0x30], 0x13C3D9C2
    W32(c.eax, c.esi);  // 00634261 mov [eax], esi
    CallAt(c, 0x004B05C0, 0x00634268);  // 00634263 call 0x004B05C0
    c.esp = c.esp + 0x20u;  // 00634268 add esp, 0x20
    c.eax = c.esp;  // 0063426B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0063426D mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00634271 push ecx
    W32(c.eax, 0x0u);  // 00634272 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00634278 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0063427A mov [esp+0x30], esp
    W32(c.eax, 0x0u);  // 0063427E mov dword ptr [eax], 0x00
    Push(c, 0x7FADECu);  // 00634284 push 0x7FADEC
    c.ecx = c.esp + 0x18u;  // 00634289 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0063428D push ecx
    CallAt(c, 0x0011D890, 0x00634293);  // 0063428E call 0x0011D890
    c.edx = R32(c.eax);  // 00634293 mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 00634295 add esp, 0x08
    Push(c, c.edx);  // 00634298 push edx
    c.eax = c.esp + 0x14u;  // 00634299 lea eax, [esp+0x14]
    Push(c, 0x83CE88u);  // 0063429D push 0x83CE88
    Push(c, c.eax);  // 006342A2 push eax
    CallAt(c, 0x0011D890, 0x006342A8);  // 006342A3 call 0x0011D890
    c.ecx = R32(c.eax);  // 006342A8 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 006342AA add esp, 0x08
    Push(c, c.ecx);  // 006342AD push ecx
    Push(c, c.ecx);  // 006342AE push ecx
    c.eax = c.esp;  // 006342AF mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006342B1 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 006342B5 mov [eax], esi
    CallAt(c, 0x0011E650, 0x006342BC);  // 006342B7 call 0x0011E650
    c.eax = R32(0x921F04u);  // 006342BC mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 006342C1 add esp, 0x14
    if (c.eax != 0) {  // 006342C6 jz 0x006342CD
        c.eax = c.eax + 0x4u;  // 006342C8 add eax, 0x04
        goto loc_006342CF;  // 006342CB jmp 0x006342CF
    }
    c.eax = 0u;  // 006342CD xor eax, eax
loc_006342CF:
    c.eax = R32(c.eax);  // 006342CF mov eax, [eax]
    Push(c, 0xF3E42C21u);  // 006342D1 push 0xF3E42C21
    Push(c, c.eax);  // 006342D6 push eax
    CallAt(c, R32(0x9221A4u), 0x006342DD);  // 006342D7 call [0x009221A4]
    Push(c, c.esi);  // 006342DD push esi
    CallAt(c, 0x0011DB20, 0x006342E3);  // 006342DE call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 006342E3 add esp, 0x0C
    if (c.eax == 0) {  // 006342E8 jnz 0x006342EF
        c.eax = 0x922E94u;  // 006342EA mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 006342EF push 0x555635D6
    c.ecx = c.eax;  // 006342F4 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006342FB);  // 006342F6 call 0x00458DA0
    Push(c, c.ecx);  // 006342FB push ecx
    c.ecx = c.esp;  // 006342FC mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006342FE mov [esp+0x2C], esp
    Push(c, c.eax);  // 00634302 push eax
    CallAt(c, 0x0011D5E0, 0x00634308);  // 00634303 call 0x0011D5E0
    Push(c, c.esi);  // 00634308 push esi
    CallAt(c, R32(0x922C44u), 0x0063430F);  // 00634309 call [0x00922C44]
    Push(c, c.esi);  // 0063430F push esi
    CallAt(c, 0x0011DB20, 0x00634315);  // 00634310 call 0x0011DB20
    c.esi = c.eax;  // 00634315 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00634317 add esp, 0x0C
    if (c.esi == 0) {  // 0063431C jnz 0x00634323
        c.esi = 0x922E94u;  // 0063431E mov esi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 00634323 push 0x4C202FDE
    c.ecx = c.esi;  // 00634328 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0063432F);  // 0063432A call 0x0011DB70
    if (c.eax == 0) {  // 00634331 jnz 0x0063434E
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00634333 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.edx & 0xFF)));  // 00634339 mov byte ptr [esp+0x28], dl
        c.eax = R32(c.esp + 0x28u);  // 0063433D mov eax, [esp+0x28]
        Push(c, c.eax);  // 00634341 push eax
        Push(c, 0x4C202FDEu);  // 00634342 push 0x4C202FDE
        c.ecx = c.esi;  // 00634347 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0063434E);  // 00634349 call 0x0011EA10
    }
    c.esi = R32(c.esp + 0x30u);  // 0063434E mov esi, [esp+0x30]
    Push(c, c.esi);  // 00634352 push esi
    W8(c.eax, uint8_t(0x0u));  // 00634353 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922214u), 0x0063435C);  // 00634356 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0063435C add esp, 0x04
    if (c.eax != 0) {  // 00634361 jz 0x0063438D
        Push(c, 0x0u);  // 00634363 push 0x00
        Push(c, 0x0u);  // 00634365 push 0x00
        Push(c, 0x3F000000u);  // 00634367 push 0x3F000000
        Push(c, 0xC2B40000u);  // 0063436C push 0xC2B40000
        Push(c, c.esi);  // 00634371 push esi
        CallAt(c, R32(0x9227B0u), 0x00634378);  // 00634372 call [0x009227B0]
        Push(c, 0x0u);  // 00634378 push 0x00
        Push(c, 0x0u);  // 0063437A push 0x00
        Push(c, 0x0u);  // 0063437C push 0x00
        c.ecx = c.esp + 0x44u;  // 0063437E lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 00634382 push ecx
        Push(c, c.esi);  // 00634383 push esi
        CallAt(c, R32(0x9221DCu), 0x0063438A);  // 00634384 call [0x009221DC]
        c.esp = c.esp + 0x28u;  // 0063438A add esp, 0x28
    }
    c.edi = R32(c.esp + 0x2Cu);  // 0063438D mov edi, [esp+0x2C]
    Push(c, c.edi);  // 00634391 push edi
    CallAt(c, R32(0x922214u), 0x00634398);  // 00634392 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00634398 add esp, 0x04
    if (c.eax != 0) {  // 0063439D jz 0x006343C9
        Push(c, 0x0u);  // 0063439F push 0x00
        Push(c, 0x0u);  // 006343A1 push 0x00
        Push(c, 0x3F000000u);  // 006343A3 push 0x3F000000
        Push(c, 0x42B40000u);  // 006343A8 push 0x42B40000
        Push(c, c.edi);  // 006343AD push edi
        CallAt(c, R32(0x9227B0u), 0x006343B4);  // 006343AE call [0x009227B0]
        Push(c, 0x0u);  // 006343B4 push 0x00
        Push(c, 0x0u);  // 006343B6 push 0x00
        Push(c, 0x0u);  // 006343B8 push 0x00
        c.edx = c.esp + 0x44u;  // 006343BA lea edx, [esp+0x44]
        Push(c, c.edx);  // 006343BE push edx
        Push(c, c.edi);  // 006343BF push edi
        CallAt(c, R32(0x9221DCu), 0x006343C6);  // 006343C0 call [0x009221DC]
        c.esp = c.esp + 0x28u;  // 006343C6 add esp, 0x28
    }
    Push(c, c.esi);  // 006343C9 push esi
    CallAt(c, R32(0x922214u), 0x006343D0);  // 006343CA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006343D0 add esp, 0x04
    if (c.eax == 0) goto loc_006343F1;  // 006343D5 jz 0x006343F1
    Push(c, c.edi);  // 006343D7 push edi
    CallAt(c, R32(0x922214u), 0x006343DE);  // 006343D8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006343DE add esp, 0x04
    if (c.eax == 0) goto loc_006343F1;  // 006343E3 jz 0x006343F1
    Push(c, 0x83ABC8u);  // 006343E5 push 0x83ABC8
    Push(c, c.ecx);  // 006343EA push ecx
    c.eax = c.esp;  // 006343EB mov eax, esp
    W32(c.eax, c.esi);  // 006343ED mov [eax], esi
    goto loc_00634423;  // 006343EF jmp 0x00634423
loc_006343F1:
    Push(c, c.esi);  // 006343F1 push esi
    CallAt(c, R32(0x922214u), 0x006343F8);  // 006343F2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006343F8 add esp, 0x04
    if (c.eax != 0) {  // 006343FD jz 0x0063440B
        Push(c, 0x83ABC8u);  // 006343FF push 0x83ABC8
        Push(c, c.ecx);  // 00634404 push ecx
        c.eax = c.esp;  // 00634405 mov eax, esp
        W32(c.eax, c.esi);  // 00634407 mov [eax], esi
        goto loc_00634423;  // 00634409 jmp 0x00634423
    }
    Push(c, c.edi);  // 0063440B push edi
    CallAt(c, R32(0x922214u), 0x00634412);  // 0063440C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00634412 add esp, 0x04
    if (c.eax == 0) goto loc_0063442F;  // 00634417 jz 0x0063442F
    Push(c, 0x83ABC8u);  // 00634419 push 0x83ABC8
    Push(c, c.ecx);  // 0063441E push ecx
    c.eax = c.esp;  // 0063441F mov eax, esp
    W32(c.eax, c.edi);  // 00634421 mov [eax], edi
loc_00634423:
    W32(c.esp + 0x30u, c.esp);  // 00634423 mov [esp+0x30], esp
    CallAt(c, 0x0011E750, 0x0063442C);  // 00634427 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0063442C add esp, 0x08
loc_0063442F:
    Push(c, c.esi);  // 0063442F push esi
    CallAt(c, R32(0x922214u), 0x00634436);  // 00634430 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00634436 add esp, 0x04
    if (c.eax != 0) {  // 0063443B jz 0x00634447
        Push(c, c.esi);  // 0063443D push esi
        CallAt(c, R32(0x922574u), 0x00634444);  // 0063443E call [0x00922574]
        c.esp = c.esp + 0x4u;  // 00634444 add esp, 0x04
    }
    Push(c, c.edi);  // 00634447 push edi
    CallAt(c, R32(0x922214u), 0x0063444E);  // 00634448 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0063444E add esp, 0x04
    if (c.eax != 0) {  // 00634453 jz 0x0063445F
        Push(c, c.edi);  // 00634455 push edi
        CallAt(c, R32(0x922574u), 0x0063445C);  // 00634456 call [0x00922574]
        c.esp = c.esp + 0x4u;  // 0063445C add esp, 0x04
    }
    c.ecx = c.esp + 0x24u;  // 0063445F lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00634463 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00634470);  // 0063446B call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00634470 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00634474 pop edi
    W32(c.fs_base, c.ecx);  // 00634475 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0063447C pop esi
    c.esp = c.esp + 0x14u;  // 0063447D add esp, 0x14
    return Ret(c);  // 00634480 ret
}

// BroLvl_pianlupo_Wait_lupo_VehicleEventThread_ev5_m13 (0063C990): calls Scr_Wait, BroLvl_piano_lupo_VehicleEventThread ("ev5_m13", "ev5_tank_mover", "m13"), the script interface's ScrEnt_SetTargetname ("ev5_live_tank_hax"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("blow up tank"), the script interface's ScrEnt_GetHealth (2 times), the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's GScr_SetModel ("v_m13_d1"), the script interface's GScr_PlaySound ("vehicle_explode"), Scr_HashName ("ev5_tank_dead"), the script interface's Scr_QueueNotify (2 times), the script interface's GScr_FindZone ("piano_lupo_zone10"), Scr_WaitOnObject, the script interface's GScr_GetEntArray ("ev5_ruins_spawn_trig1", "trigger"), ScrWait_NotifyName, the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0x40400000, 0x43800000); sets to 1 the byte +0x64 of an object it holds (the level object for a notify); threads of BroLvl_piano_lupo_Ev5TankFire; in an SEH frame, its script strings released
void BroLvl_pianlupo_Wait_lupo_VehicleEventThread_ev5_m13(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0063C990 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0063C996 push 0xFFFFFFFF
    Push(c, 0x356B8Fu);  // 0063C998 push 0x356B8F
    Push(c, c.eax);  // 0063C99D push eax
    W32(c.fs_base, c.esp);  // 0063C99E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0063C9A5 sub esp, 0x2C
    Push(c, c.ebx);  // 0063C9A8 push ebx
    Push(c, c.esi);  // 0063C9A9 push esi
    Push(c, c.edi);  // 0063C9AA push edi
    Push(c, 0x40400000u);  // 0063C9AB push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0063C9B5);  // 0063C9B0 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0063C9B5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0063C9BA add esp, 0x04
    if (c.eax != 0) {  // 0063C9BF jz 0x0063C9C6
        c.esi = c.eax + 0x4u;  // 0063C9C1 lea esi, [eax+0x04]
        goto loc_0063C9C8;  // 0063C9C4 jmp 0x0063C9C8
    }
    c.esi = 0u;  // 0063C9C6 xor esi, esi
loc_0063C9C8:
    Push(c, c.ecx);  // 0063C9C8 push ecx
    W32(c.esp + 0x18u, c.esp);  // 0063C9C9 mov [esp+0x18], esp
    c.eax = c.esp;  // 0063C9CD mov eax, esp
    Push(c, c.ecx);  // 0063C9CF push ecx
    c.ecx = c.esp;  // 0063C9D0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0063C9D2 mov [esp+0x1C], esp
    Push(c, 0x811BC4u);  // 0063C9D6 push 0x811BC4
    W32(c.eax, 0x3u);  // 0063C9DB mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0063C9E6);  // 0063C9E1 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063C9E6 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063C9EB mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063C9F1 push eax
    Push(c, c.ecx);  // 0063C9F2 push ecx
    Push(c, c.ecx);  // 0063C9F3 push ecx
    c.ecx = c.esp;  // 0063C9F4 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063C9F6 mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 0063C9FA push 0x922E90
    W32(c.esp + 0x58u, 0x0u);  // 0063C9FF mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D5E0, 0x0063CA0C);  // 0063CA07 call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0063CA0C xorps xmm0, xmm0
    Push(c, c.ecx);  // 0063CA0F push ecx
    c.eax = c.esp;  // 0063CA10 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0063CA12 mov [esp+0x30], esp
    Push(c, c.ecx);  // 0063CA16 push ecx
    W32(c.eax, 0x2710u);  // 0063CA17 mov dword ptr [eax], 0x2710
    W32(c.esp + 0x34u, c.esp);  // 0063CA1D mov [esp+0x34], esp
    c.eax = c.esp;  // 0063CA21 mov eax, esp
    Push(c, c.ecx);  // 0063CA23 push ecx
    c.ecx = c.esp;  // 0063CA24 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0063CA26 mov [esp+0x38], esp
    Push(c, 0x811C9Cu);  // 0063CA2A push 0x811C9C
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0063CA2F mov byte ptr [esp+0x64], 0x01
    W32(c.eax, c.xmm[0].u[0]);  // 0063CA34 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063CA3D);  // 0063CA38 call 0x0011EB50
    Push(c, c.ecx);  // 0063CA3D push ecx
    c.ecx = c.esp;  // 0063CA3E mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0063CA40 mov [esp+0x40], esp
    Push(c, 0x80E9E8u);  // 0063CA44 push 0x80E9E8
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 0063CA49 mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011EB50, 0x0063CA53);  // 0063CA4E call 0x0011EB50
    c.edx = R32(c.esi);  // 0063CA53 mov edx, [esi]
    Push(c, c.ecx);  // 0063CA55 push ecx
    c.eax = c.esp;  // 0063CA56 mov eax, esp
    W32(c.eax, c.edx);  // 0063CA58 mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 0063CA5A lea eax, [esp+0x3C]
    W32(c.esp + 0x44u, c.esp);  // 0063CA5E mov [esp+0x44], esp
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0063CA62 or ebx, 0xFFFFFFFF
    Push(c, c.eax);  // 0063CA65 push eax
    W32(c.esp + 0x6Cu, c.ebx);  // 0063CA66 mov [esp+0x6C], ebx
    CallAt(c, 0x006397F0, 0x0063CA6F);  // 0063CA6A call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063CA6F add esp, 0x2C
    Push(c, 0x810390u);  // 0063CA72 push 0x810390
    c.ecx = c.esp + 0x10u;  // 0063CA77 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0063CA80);  // 0063CA7B call 0x0011EB50
    Push(c, c.ecx);  // 0063CA80 push ecx
    c.edx = c.esp + 0x10u;  // 0063CA81 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 0063CA85 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0063CA87 mov [esp+0x20], esp
    Push(c, c.edx);  // 0063CA8B push edx
    W32(c.esp + 0x48u, 0x3u);  // 0063CA8C mov dword ptr [esp+0x48], 0x03
    CallAt(c, 0x0011D5E0, 0x0063CA99);  // 0063CA94 call 0x0011D5E0
    c.esi = R32(c.esp + 0x18u);  // 0063CA99 mov esi, [esp+0x18]
    Push(c, c.esi);  // 0063CA9D push esi
    CallAt(c, R32(0x922B54u), 0x0063CAA4);  // 0063CA9E call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0063CAA4 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0063CAA7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebx);  // 0063CAAB mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x0063CAB4);  // 0063CAAF call 0x0011D640
    Push(c, 0xCu);  // 0063CAB4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0063CABC);  // 0063CAB6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063CABC add esp, 0x04
    if (c.eax != 0) {  // 0063CAC1 jz 0x0063CAD5
        W32(c.eax, 0x7F5BA0u);  // 0063CAC3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60E310u);  // 0063CAC9 mov dword ptr [eax+0x04], 0x60E310
        W32(c.eax + 0x8u, c.esi);  // 0063CAD0 mov [eax+0x08], esi
        goto loc_0063CAD7;  // 0063CAD3 jmp 0x0063CAD7
    }
    c.eax = 0u;  // 0063CAD5 xor eax, eax
loc_0063CAD7:
    Push(c, 0x0u);  // 0063CAD7 push 0x00
    Push(c, c.eax);  // 0063CAD9 push eax
    Push(c, c.esi);  // 0063CADA push esi
    Push(c, 0x0u);  // 0063CADB push 0x00
    Push(c, 0x0u);  // 0063CADD push 0x00
    Push(c, 0x0u);  // 0063CADF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063CAE7);  // 0063CAE1 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0063CAE7 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063CAEC add esp, 0x18
    if (c.eax != 0) {  // 0063CAF1 jz 0x0063CAF8
        c.ecx = c.eax + 0x4u;  // 0063CAF3 lea ecx, [eax+0x04]
        goto loc_0063CAFA;  // 0063CAF6 jmp 0x0063CAFA
    }
    c.ecx = 0u;  // 0063CAF8 xor ecx, ecx
loc_0063CAFA:
    Push(c, 0x810380u);  // 0063CAFA push 0x810380
    Push(c, c.ecx);  // 0063CAFF push ecx
    c.ecx = R32(c.ecx);  // 0063CB00 mov ecx, [ecx]
    c.eax = c.esp;  // 0063CB02 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0063CB04 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0063CB08 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0063CB0F);  // 0063CB0A call 0x0011E750
    c.edi = R32(c.esp + 0x50u);  // 0063CB0F mov edi, [esp+0x50]
    Push(c, c.edi);  // 0063CB13 push edi
    CallAt(c, R32(0x922B90u), 0x0063CB1A);  // 0063CB14 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 0063CB1A add eax, 0x64
    Push(c, c.edi);  // 0063CB1D push edi
    W32(c.esp + 0x24u, c.eax);  // 0063CB1E mov [esp+0x24], eax
    CallAt(c, R32(0x922B90u), 0x0063CB28);  // 0063CB22 call [0x00922B90]
    c.edx = c.esp + 0x3Cu;  // 0063CB28 lea edx, [esp+0x3C]
    c.eax = c.eax + 0x3E8u;  // 0063CB2C add eax, 0x3E8
    Push(c, c.esi);  // 0063CB31 push esi
    Push(c, c.edx);  // 0063CB32 push edx
    W32(c.esp + 0x24u, c.eax);  // 0063CB33 mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x0063CB3D);  // 0063CB37 call [0x00922B20]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0063CB3D fild [esp+0x2C]
    c.ecx = R32(c.eax);  // 0063CB41 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0063CB43 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0063CB47 mov edx, [eax+0x04]
    FstpF(c, c.esp + 0x2Cu);  // 0063CB4A fstp [esp+0x2C]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0063CB4E fild [esp+0x24]
    c.ecx = R32(c.esp + 0x2Cu);  // 0063CB52 mov ecx, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.edx);  // 0063CB56 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0063CB5A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0063CB5D push ecx
    FstpF(c, c.esp + 0x28u);  // 0063CB5E fstp [esp+0x28]
    c.edx = R32(c.esp + 0x28u);  // 0063CB62 mov edx, [esp+0x28]
    Push(c, c.edx);  // 0063CB66 push edx
    W32(c.esp + 0x48u, c.eax);  // 0063CB67 mov [esp+0x48], eax
    c.eax = c.esp + 0x40u;  // 0063CB6B lea eax, [esp+0x40]
    Push(c, 0x43800000u);  // 0063CB6F push 0x43800000
    Push(c, c.eax);  // 0063CB74 push eax
    CallAt(c, R32(0x922428u), 0x0063CB7B);  // 0063CB75 call [0x00922428]
    c.esp = c.esp + 0x28u;  // 0063CB7B add esp, 0x28
    Push(c, 0x7FDA48u);  // 0063CB7E push 0x7FDA48
    c.ecx = c.esp + 0x10u;  // 0063CB83 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0063CB8C);  // 0063CB87 call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 0063CB8C mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x844u);  // 0063CB92 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 0063CB98 push eax
    c.edx = c.esp + 0x10u;  // 0063CB99 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0063CB9D push edx
    Push(c, c.esi);  // 0063CB9E push esi
    W32(c.esp + 0x4Cu, 0x4u);  // 0063CB9F mov dword ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x922548u), 0x0063CBAD);  // 0063CBA7 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0063CBAD add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0063CBB0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebx);  // 0063CBB4 mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x0063CBBD);  // 0063CBB8 call 0x0011D640
    Push(c, 0x7F4E40u);  // 0063CBBD push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 0063CBC2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0063CBCB);  // 0063CBC6 call 0x0011EB50
    Push(c, 0x0u);  // 0063CBCB push 0x00
    Push(c, 0x0u);  // 0063CBCD push 0x00
    Push(c, 0x0u);  // 0063CBCF push 0x00
    c.eax = c.esp + 0x18u;  // 0063CBD1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0063CBD5 push eax
    Push(c, c.esi);  // 0063CBD6 push esi
    W32(c.esp + 0x54u, 0x5u);  // 0063CBD7 mov dword ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9221DCu), 0x0063CBE5);  // 0063CBDF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0063CBE5 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0063CBE8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebx);  // 0063CBEC mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x0063CBF5);  // 0063CBF0 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0063CBF5 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063CBFC jz 0x0063CC03
        c.edi = c.eax + 0x4u;  // 0063CBFE lea edi, [eax+0x04]
        goto loc_0063CC05;  // 0063CC01 jmp 0x0063CC05
    }
    c.edi = 0u;  // 0063CC03 xor edi, edi
loc_0063CC05:
    c.ecx = c.esp + 0x1Cu;  // 0063CC05 lea ecx, [esp+0x1C]
    Push(c, 0x80EB58u);  // 0063CC09 push 0x80EB58
    Push(c, c.ecx);  // 0063CC0E push ecx
    CallAt(c, 0x0011D890, 0x0063CC14);  // 0063CC0F call 0x0011D890
    c.eax = R32(c.eax);  // 0063CC14 mov eax, [eax]
    c.ecx = R32(c.edi);  // 0063CC16 mov ecx, [edi]
    Push(c, c.eax);  // 0063CC18 push eax
    Push(c, c.ecx);  // 0063CC19 push ecx
    CallAt(c, R32(0x9221A4u), 0x0063CC20);  // 0063CC1A call [0x009221A4]
    Push(c, 0x6730AE8u);  // 0063CC20 push 0x6730AE8
    Push(c, c.esi);  // 0063CC25 push esi
    CallAt(c, R32(0x9221A4u), 0x0063CC2C);  // 0063CC26 call [0x009221A4]
    c.esp = c.esp + 0x18u;  // 0063CC2C add esp, 0x18
    Push(c, 0x80E3E4u);  // 0063CC2F push 0x80E3E4
    c.ecx = c.esp + 0x10u;  // 0063CC34 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0063CC3D);  // 0063CC38 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0063CC3D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0063CC41 push edx
    W32(c.esp + 0x44u, 0x6u);  // 0063CC42 mov dword ptr [esp+0x44], 0x06
    CallAt(c, R32(0x922494u), 0x0063CC50);  // 0063CC4A call [0x00922494]
    Push(c, c.eax);  // 0063CC50 push eax
    CallAt(c, 0x0011E780, 0x0063CC56);  // 0063CC51 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 0063CC56 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0063CC59 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebx);  // 0063CC5D mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x0063CC66);  // 0063CC61 call 0x0011D640
    Push(c, 0x80E3CCu);  // 0063CC66 push 0x80E3CC
    c.ecx = c.esp + 0x14u;  // 0063CC6B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063CC74);  // 0063CC6F call 0x0011EB50
    Push(c, 0x83AA58u);  // 0063CC74 push 0x83AA58
    Push(c, c.ecx);  // 0063CC79 push ecx
    W32(c.esp + 0x24u, c.esp);  // 0063CC7A mov [esp+0x24], esp
    c.edi = c.esp;  // 0063CC7E mov edi, esp
    Push(c, 0x0u);  // 0063CC80 push 0x00
    Push(c, 0x0u);  // 0063CC82 push 0x00
    Push(c, 0x0u);  // 0063CC84 push 0x00
    c.eax = c.esp + 0x24u;  // 0063CC86 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0063CC8A push 0xD786B4C
    Push(c, c.eax);  // 0063CC8F push eax
    W32(c.esp + 0x5Cu, 0x7u);  // 0063CC90 mov dword ptr [esp+0x5C], 0x07
    CallAt(c, R32(0x9221C4u), 0x0063CC9E);  // 0063CC98 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063CC9E add esp, 0x14
    W32(c.edi, c.eax);  // 0063CCA1 mov [edi], eax
    CallAt(c, 0x0011E750, 0x0063CCA8);  // 0063CCA3 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0063CCA8 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0063CCAB lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebx);  // 0063CCAF mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x0063CCB8);  // 0063CCB3 call 0x0011D640
    Push(c, c.esi);  // 0063CCB8 push esi
    CallAt(c, R32(0x922540u), 0x0063CCBF);  // 0063CCB9 call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 0063CCBF mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 0063CCC3 add esp, 0x04
    c.edi = Pop(c);  // 0063CCC6 pop edi
    c.esi = Pop(c);  // 0063CCC7 pop esi
    W32(c.fs_base, c.ecx);  // 0063CCC8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0063CCCF pop ebx
    c.esp = c.esp + 0x38u;  // 0063CCD0 add esp, 0x38
    return Ret(c);  // 0063CCD3 ret
}

// BroLvl_pianlupo_AaTruckStart (006426E0): calls BroLvl_piano_lupo_VehicleEventThread ("aa_truck", "truck_start", "aa_truck"), the script interface's Vehicle_MakeUsable, the script interface's GScr_SetEntFlag400, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_SetModel ("v_m3a1_halftrack_qd50_door"), the script interface's ScrEnt_SetAnimname ("qd50"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_piano_lupo_VehicleEventThread ("start_jeep", "jeep_start", "jeep"), the script interface's ScrEnt_SetAnimname ("jeep"); sets to 1 the byte +0x64 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_AaTruckStart(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006426E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006426E6 push 0xFFFFFFFF
    Push(c, 0x357213u);  // 006426E8 push 0x357213
    Push(c, c.eax);  // 006426ED push eax
    c.eax = R32(0x921F04u);  // 006426EE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 006426F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 006426FA sub esp, 0x30
    ua = c.eax;
    Push(c, c.esi);  // 006426FF push esi
    Push(c, c.edi);  // 00642700 push edi
    if (ua != 0) {  // 00642701 jz 0x00642708
        c.esi = c.eax + 0x4u;  // 00642703 lea esi, [eax+0x04]
        goto loc_0064270A;  // 00642706 jmp 0x0064270A
    }
    c.esi = 0u;  // 00642708 xor esi, esi
loc_0064270A:
    Push(c, c.ecx);  // 0064270A push ecx
    W32(c.esp + 0xCu, c.esp);  // 0064270B mov [esp+0x0C], esp
    c.eax = c.esp;  // 0064270F mov eax, esp
    Push(c, c.ecx);  // 00642711 push ecx
    c.ecx = c.esp;  // 00642712 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00642714 mov [esp+0x10], esp
    Push(c, 0x811ABCu);  // 00642718 push 0x811ABC
    W32(c.eax, 0x1u);  // 0064271D mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00642728);  // 00642723 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 00642728 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0064272D mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 00642733 push eax
    Push(c, c.ecx);  // 00642734 push ecx
    Push(c, c.ecx);  // 00642735 push ecx
    c.ecx = c.esp;  // 00642736 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00642738 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 0064273C push 0x922E90
    W32(c.esp + 0x58u, 0x0u);  // 00642741 mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D5E0, 0x0064274E);  // 00642749 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0064274E mov edx, [0x00922EA4]
    c.eax = 0x493E0u;  // 00642754 mov eax, 0x493E0
    Push(c, c.eax);  // 00642759 push eax
    Push(c, c.edx);  // 0064275A push edx
    Push(c, c.ecx);  // 0064275B push ecx
    c.ecx = c.esp;  // 0064275C mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0064275E mov [esp+0x34], esp
    Push(c, 0x81233Cu);  // 00642762 push 0x81233C
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00642767 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011EB50, 0x00642771);  // 0064276C call 0x0011EB50
    Push(c, c.ecx);  // 00642771 push ecx
    c.ecx = c.esp;  // 00642772 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00642774 mov [esp+0x3C], esp
    Push(c, 0x811ABCu);  // 00642778 push 0x811ABC
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 0064277D mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011EB50, 0x00642787);  // 00642782 call 0x0011EB50
    Push(c, c.ecx);  // 00642787 push ecx
    c.ecx = R32(c.esi);  // 00642788 mov ecx, [esi]
    c.eax = c.esp;  // 0064278A mov eax, esp
    c.edx = c.esp + 0x44u;  // 0064278C lea edx, [esp+0x44]
    W32(c.esp + 0x40u, c.esp);  // 00642790 mov [esp+0x40], esp
    c.esi = c.esi | 0xFFFFFFFFu;  // 00642794 or esi, 0xFFFFFFFF
    Push(c, c.edx);  // 00642797 push edx
    W32(c.eax, c.ecx);  // 00642798 mov [eax], ecx
    W32(c.esp + 0x6Cu, c.esi);  // 0064279A mov [esp+0x6C], esi
    CallAt(c, 0x006397F0, 0x006427A3);  // 0064279E call 0x006397F0
    c.eax = R32(c.eax);  // 006427A3 mov eax, [eax]
    c.ecx = R32(0x921F04u);  // 006427A5 mov ecx, [0x00921F04]
    W32(c.ecx + 0x990u, c.eax);  // 006427AB mov [ecx+0x990], eax
    c.edx = R32(0x921F04u);  // 006427B1 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x990u);  // 006427B7 mov eax, [edx+0x990]
    Push(c, c.eax);  // 006427BD push eax
    CallAt(c, R32(0x9228B4u), 0x006427C4);  // 006427BE call [0x009228B4]
    c.eax = R32(0x921F04u);  // 006427C4 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x990u);  // 006427C9 mov eax, [eax+0x990]
    Push(c, c.eax);  // 006427CF push eax
    CallAt(c, R32(0x922568u), 0x006427D6);  // 006427D0 call [0x00922568]
    c.esp = c.esp + 0x34u;  // 006427D6 add esp, 0x34
    Push(c, 0x83AB98u);  // 006427D9 push 0x83AB98
    c.ecx = c.esp + 0xCu;  // 006427DE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006427E7);  // 006427E2 call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 006427E7 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x990u);  // 006427ED mov edx, [ecx+0x990]
    Push(c, c.edx);  // 006427F3 push edx
    c.eax = c.esp + 0x30u;  // 006427F4 lea eax, [esp+0x30]
    Push(c, c.eax);  // 006427F8 push eax
    W32(c.esp + 0x48u, 0x3u);  // 006427F9 mov dword ptr [esp+0x48], 0x03
    CallAt(c, R32(0x922B20u), 0x00642807);  // 00642801 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00642807 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00642809 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064280D mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00642810 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00642814 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00642817 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 00642819 lea ecx, [esp+0x2C]
    W32(c.esp + 0x34u, c.eax);  // 0064281D mov [esp+0x34], eax
    Push(c, c.ecx);  // 00642821 push ecx
    c.edx = c.esp + 0x18u;  // 00642822 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00642826 push edx
    CallAt(c, R32(0x9222F0u), 0x0064282D);  // 00642827 call [0x009222F0]
    c.ecx = R32(0x921F04u);  // 0064282D mov ecx, [0x00921F04]
    W32(c.ecx + 0x988u, c.eax);  // 00642833 mov [ecx+0x988], eax
    c.esp = c.esp + 0x14u;  // 00642839 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0064283C lea ecx, [esp+0x08]
    W32(c.esp + 0x40u, c.esi);  // 00642840 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00642849);  // 00642844 call 0x0011D640
    c.edx = R32(0x921F04u);  // 00642849 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x990u);  // 0064284F mov eax, [edx+0x990]
    Push(c, c.eax);  // 00642855 push eax
    c.ecx = c.esp + 0x30u;  // 00642856 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0064285A push ecx
    CallAt(c, R32(0x922BA0u), 0x00642861);  // 0064285B call [0x00922BA0]
    Push(c, c.ecx);  // 00642861 push ecx
    c.ecx = R32(c.eax);  // 00642862 mov ecx, [eax]
    c.edx = c.esp;  // 00642864 mov edx, esp
    W32(c.edx, c.ecx);  // 00642866 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00642868 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064286B mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0064286E mov [edx+0x04], ecx
    c.ecx = R32(0x921F04u);  // 00642871 mov ecx, [0x00921F04]
    W32(c.edx + 0x8u, c.eax);  // 00642877 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x988u);  // 0064287A mov edx, [ecx+0x988]
    Push(c, c.edx);  // 00642880 push edx
    CallAt(c, R32(0x922BA4u), 0x00642887);  // 00642881 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00642887 add esp, 0x10
    Push(c, 0x810840u);  // 0064288A push 0x810840
    c.ecx = c.esp + 0xCu;  // 0064288F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00642898);  // 00642893 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00642898 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x844u);  // 0064289D mov ecx, [eax+0x844]
    c.eax = R32(c.eax + 0x988u);  // 006428A3 mov eax, [eax+0x988]
    Push(c, c.ecx);  // 006428A9 push ecx
    c.ecx = c.esp + 0xCu;  // 006428AA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006428AE push ecx
    Push(c, c.eax);  // 006428AF push eax
    W32(c.esp + 0x4Cu, 0x4u);  // 006428B0 mov dword ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x922548u), 0x006428BE);  // 006428B8 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006428BE add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006428C1 lea ecx, [esp+0x08]
    W32(c.esp + 0x40u, c.esi);  // 006428C5 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x006428CE);  // 006428C9 call 0x0011D640
    Push(c, 0x812334u);  // 006428CE push 0x812334
    c.ecx = c.esp + 0xCu;  // 006428D3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006428DC);  // 006428D7 call 0x0011EB50
    c.edi = R32(0x921F04u);  // 006428DC mov edi, [0x00921F04]
    Push(c, c.ecx);  // 006428E2 push ecx
    c.edx = c.esp + 0xCu;  // 006428E3 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 006428E7 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006428E9 mov [esp+0x20], esp
    Push(c, c.edx);  // 006428ED push edx
    W32(c.esp + 0x48u, 0x5u);  // 006428EE mov dword ptr [esp+0x48], 0x05
    c.edi = c.edi + 0x988u;  // 006428F6 add edi, 0x988
    CallAt(c, 0x0011D5E0, 0x00642901);  // 006428FC call 0x0011D5E0
    c.eax = R32(c.edi);  // 00642901 mov eax, [edi]
    Push(c, c.eax);  // 00642903 push eax
    CallAt(c, R32(0x922C44u), 0x0064290A);  // 00642904 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0064290A add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0064290D lea ecx, [esp+0x08]
    W32(c.esp + 0x40u, c.esi);  // 00642911 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x0064291A);  // 00642915 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0064291A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0064291E push ecx
    c.ecx = R32(0x921F04u);  // 0064291F mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x988u;  // 00642925 add ecx, 0x988
    CallAt(c, 0x0011A170, 0x00642930);  // 0064292B call 0x0011A170
    Push(c, c.eax);  // 00642930 push eax
    c.edx = c.esp + 0x20u;  // 00642931 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00642935 push edx
    W32(c.esp + 0x48u, 0x6u);  // 00642936 mov dword ptr [esp+0x48], 0x06
    CallAt(c, 0x0011D8B0, 0x00642943);  // 0064293E call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 00642943 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00642949 add esp, 0x08
    Push(c, c.eax);  // 0064294C push eax
    c.ecx = c.ecx + 0x238u;  // 0064294D add ecx, 0x238
    CallAt(c, 0x00461120, 0x00642958);  // 00642953 call 0x00461120
    c.ecx = R32(0x921F04u);  // 00642958 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x988u);  // 0064295E mov ecx, [ecx+0x988]
    Push(c, c.eax);  // 00642964 push eax
    Push(c, c.ecx);  // 00642965 push ecx
    CallAt(c, R32(0x9225F0u), 0x0064296C);  // 00642966 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0064296C add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0064296F lea ecx, [esp+0x08]
    W32(c.esp + 0x40u, c.esi);  // 00642973 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x0064297C);  // 00642977 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0064297C mov edx, [0x00921F04]
    c.edi = R32(c.edx + 0x990u);  // 00642982 mov edi, [edx+0x990]
    Push(c, 0xCu);  // 00642988 push 0x0C
    CallAt(c, R32(0x922928u), 0x00642990);  // 0064298A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00642990 add esp, 0x04
    if (c.eax != 0) {  // 00642995 jz 0x006429A9
        W32(c.eax, 0x7F5BA0u);  // 00642997 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x611D30u);  // 0064299D mov dword ptr [eax+0x04], 0x611D30
        W32(c.eax + 0x8u, c.edi);  // 006429A4 mov [eax+0x08], edi
        goto loc_006429AB;  // 006429A7 jmp 0x006429AB
    }
    c.eax = 0u;  // 006429A9 xor eax, eax
loc_006429AB:
    Push(c, 0x0u);  // 006429AB push 0x00
    Push(c, c.eax);  // 006429AD push eax
    Push(c, c.edi);  // 006429AE push edi
    Push(c, 0x0u);  // 006429AF push 0x00
    Push(c, 0x0u);  // 006429B1 push 0x00
    Push(c, 0x0u);  // 006429B3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006429BB);  // 006429B5 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006429BB mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006429C0 add esp, 0x18
    if (c.eax != 0) {  // 006429C5 jz 0x006429CC
        c.edi = c.eax + 0x4u;  // 006429C7 lea edi, [eax+0x04]
        goto loc_006429CE;  // 006429CA jmp 0x006429CE
    }
    c.edi = 0u;  // 006429CC xor edi, edi
loc_006429CE:
    Push(c, c.ecx);  // 006429CE push ecx
    W32(c.esp + 0x20u, c.esp);  // 006429CF mov [esp+0x20], esp
    c.eax = c.esp;  // 006429D3 mov eax, esp
    Push(c, c.ecx);  // 006429D5 push ecx
    c.ecx = c.esp;  // 006429D6 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006429D8 mov [esp+0x24], esp
    Push(c, 0x811B54u);  // 006429DC push 0x811B54
    W32(c.eax, 0x1u);  // 006429E1 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x006429EC);  // 006429E7 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 006429EC mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 006429F1 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 006429F7 push eax
    Push(c, c.ecx);  // 006429F8 push ecx
    Push(c, c.ecx);  // 006429F9 push ecx
    c.ecx = c.esp;  // 006429FA mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006429FC mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 00642A00 push 0x922E90
    W32(c.esp + 0x58u, 0x7u);  // 00642A05 mov dword ptr [esp+0x58], 0x07
    CallAt(c, 0x0011D5E0, 0x00642A12);  // 00642A0D call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 00642A12 mov edx, [0x00922EA4]
    c.eax = 0x7530u;  // 00642A18 mov eax, 0x7530
    Push(c, c.eax);  // 00642A1D push eax
    Push(c, c.edx);  // 00642A1E push edx
    Push(c, c.ecx);  // 00642A1F push ecx
    c.ecx = c.esp;  // 00642A20 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00642A22 mov [esp+0x34], esp
    Push(c, 0x812328u);  // 00642A26 push 0x812328
    W8(c.esp + 0x64u, uint8_t(0x8u));  // 00642A2B mov byte ptr [esp+0x64], 0x08
    CallAt(c, 0x0011EB50, 0x00642A35);  // 00642A30 call 0x0011EB50
    Push(c, c.ecx);  // 00642A35 push ecx
    c.ecx = c.esp;  // 00642A36 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00642A38 mov [esp+0x34], esp
    Push(c, 0x7F82A4u);  // 00642A3C push 0x7F82A4
    W8(c.esp + 0x68u, uint8_t(0x9u));  // 00642A41 mov byte ptr [esp+0x68], 0x09
    CallAt(c, 0x0011EB50, 0x00642A4B);  // 00642A46 call 0x0011EB50
    Push(c, c.ecx);  // 00642A4B push ecx
    c.ecx = R32(c.edi);  // 00642A4C mov ecx, [edi]
    c.eax = c.esp;  // 00642A4E mov eax, esp
    c.edx = c.esp + 0x30u;  // 00642A50 lea edx, [esp+0x30]
    W32(c.esp + 0x44u, c.esp);  // 00642A54 mov [esp+0x44], esp
    Push(c, c.edx);  // 00642A58 push edx
    W32(c.eax, c.ecx);  // 00642A59 mov [eax], ecx
    W32(c.esp + 0x6Cu, c.esi);  // 00642A5B mov [esp+0x6C], esi
    CallAt(c, 0x006397F0, 0x00642A64);  // 00642A5F call 0x006397F0
    c.ecx = R32(0x921F04u);  // 00642A64 mov ecx, [0x00921F04]
    c.eax = R32(c.eax);  // 00642A6A mov eax, [eax]
    c.esp = c.esp + 0x2Cu;  // 00642A6C add esp, 0x2C
    W32(c.ecx + 0x948u, c.eax);  // 00642A6F mov [ecx+0x948], eax
    Push(c, 0x7F82A4u);  // 00642A75 push 0x7F82A4
    c.ecx = c.esp + 0x10u;  // 00642A7A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00642A83);  // 00642A7E call 0x0011EB50
    c.edi = R32(0x921F04u);  // 00642A83 mov edi, [0x00921F04]
    Push(c, c.ecx);  // 00642A89 push ecx
    c.edx = c.esp + 0x10u;  // 00642A8A lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00642A8E mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00642A90 mov [esp+0x20], esp
    Push(c, c.edx);  // 00642A94 push edx
    W32(c.esp + 0x48u, 0xAu);  // 00642A95 mov dword ptr [esp+0x48], 0x0A
    c.edi = c.edi + 0x948u;  // 00642A9D add edi, 0x948
    CallAt(c, 0x0011D5E0, 0x00642AA8);  // 00642AA3 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00642AA8 mov eax, [edi]
    Push(c, c.eax);  // 00642AAA push eax
    CallAt(c, R32(0x922C44u), 0x00642AB1);  // 00642AAB call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00642AB1 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00642AB4 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.esi);  // 00642AB8 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00642AC1);  // 00642ABC call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 00642AC1 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 00642AC5 pop edi
    W32(c.fs_base, c.ecx);  // 00642AC6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00642ACD pop esi
    c.esp = c.esp + 0x3Cu;  // 00642ACE add esp, 0x3C
    return Ret(c);  // 00642AD1 ret
}

// BroLvl_pianlupo_Ev1SceneAnim (00644070): calls BroLvl_piano_lupo_SetupCutsceneActors, the script interface's GScr_GetEntArray ("ev1_sceneanim_L"), the script interface's GScr_GetEntArray ("ev1_sceneanim_R"), the script interface's G_CreateCodNote ("event1"), Scr_WaitTill, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's G_StartCodNote, the script interface's GScr_StopSound (2 times), Scr_WaitTill, BroLvl_piano_lupo_SetupCutsceneActors, the script interface's GScr_Unlink, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Bro_pianlupo__CheckPoint_0 (notify hashes 0xFFFFFFFF, 0x3F000000, 0x5B1AF321, 0x25635B90, 0xF95C2FCF, 0x1955BF52, 0x40000000); threads of BroScr_LetterboxFadeOn, BroLvl_piano_lupo_Event1FlakPuffs; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev1SceneAnim(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00644070 push 0xFFFFFFFF
    Push(c, 0x357349u);  // 00644072 push 0x357349
    c.eax = R32(c.fs_base);  // 00644077 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064407D push eax
    W32(c.fs_base, c.esp);  // 0064407E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00644085 sub esp, 0x08
    Push(c, c.ebx);  // 00644088 push ebx
    Push(c, c.ebp);  // 00644089 push ebp
    Push(c, c.esi);  // 0064408A push esi
    Push(c, c.edi);  // 0064408B push edi
    Push(c, c.ecx);  // 0064408C push ecx
    c.eax = c.esp;  // 0064408D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0064408F mov [esp+0x18], esp
    Push(c, c.ecx);  // 00644093 push ecx
    W8(c.eax, uint8_t(0x1u));  // 00644094 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 00644097 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00644099 mov [esp+0x1C], esp
    W32(c.eax, 0x1u);  // 0064409D mov dword ptr [eax], 0x01
    CallAt(c, 0x00613190, 0x006440A8);  // 006440A3 call 0x00613190
    c.esp = c.esp + 0x8u;  // 006440A8 add esp, 0x08
    Push(c, 0x8124CCu);  // 006440AB push 0x8124CC
    c.ecx = c.esp + 0x14u;  // 006440B0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006440B9);  // 006440B4 call 0x0011EB50
    Push(c, 0x0u);  // 006440B9 push 0x00
    Push(c, 0x0u);  // 006440BB push 0x00
    Push(c, 0x0u);  // 006440BD push 0x00
    c.eax = c.esp + 0x1Cu;  // 006440BF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006440C3 push 0xD786B4C
    Push(c, c.eax);  // 006440C8 push eax
    W32(c.esp + 0x34u, 0x0u);  // 006440C9 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x006440D7);  // 006440D1 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006440D7 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006440DA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006440DD lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006440E1 mov esi, eax
    W32(c.esp + 0x20u, c.ebx);  // 006440E3 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x006440EC);  // 006440E7 call 0x0011D640
    Push(c, 0x8124BCu);  // 006440EC push 0x8124BC
    c.ecx = c.esp + 0x14u;  // 006440F1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006440FA);  // 006440F5 call 0x0011EB50
    Push(c, 0x0u);  // 006440FA push 0x00
    Push(c, 0x0u);  // 006440FC push 0x00
    Push(c, 0x0u);  // 006440FE push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00644100 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00644104 push 0xD786B4C
    Push(c, c.ecx);  // 00644109 push ecx
    W32(c.esp + 0x34u, 0x1u);  // 0064410A mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x00644118);  // 00644112 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00644118 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0064411B lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0064411F mov edi, eax
    W32(c.esp + 0x20u, c.ebx);  // 00644121 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x0064412A);  // 00644125 call 0x0011D640
    Push(c, 0x7FC0E4u);  // 0064412A push 0x7FC0E4
    c.ecx = c.esp + 0x14u;  // 0064412F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00644138);  // 00644133 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 00644138 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x20u, 0x2u);  // 0064413E mov dword ptr [esp+0x20], 0x02
    if (ua != 0) {  // 00644146 jz 0x0064414D
        c.eax = c.eax + 0x6u;  // 00644148 add eax, 0x06
        goto loc_0064414F;  // 0064414B jmp 0x0064414F
    }
    c.eax = 0u;  // 0064414D xor eax, eax
loc_0064414F:
    Push(c, 0x1u);  // 0064414F push 0x01
    Push(c, 0x3F000000u);  // 00644151 push 0x3F000000
    Push(c, 0x3F000000u);  // 00644156 push 0x3F000000
    Push(c, 0x5B1AF321u);  // 0064415B push 0x5B1AF321
    Push(c, c.eax);  // 00644160 push eax
    CallAt(c, R32(0x922A30u), 0x00644167);  // 00644161 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 00644167 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0064416A lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 0064416E mov [esp+0x14], eax
    W32(c.esp + 0x20u, c.ebx);  // 00644172 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x0064417B);  // 00644176 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064417B mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00644182 jz 0x00644189
        c.ecx = c.eax + 0x4u;  // 00644184 lea ecx, [eax+0x04]
        goto loc_0064418B;  // 00644187 jmp 0x0064418B
    }
    c.ecx = 0u;  // 00644189 xor ecx, ecx
loc_0064418B:
    c.edx = R32(c.ecx);  // 0064418B mov edx, [ecx]
    c.eax = 0x5B1AF321u;  // 0064418D mov eax, 0x5B1AF321
    Push(c, c.eax);  // 00644192 push eax
    Push(c, c.ecx);  // 00644193 push ecx
    c.eax = c.esp;  // 00644194 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00644196 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0064419A mov [eax], edx
    CallAt(c, 0x0011E570, 0x006441A1);  // 0064419C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006441A1 add esp, 0x08
    Push(c, 0x8124B0u);  // 006441A4 push 0x8124B0
    c.ecx = c.esp + 0x14u;  // 006441A9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006441B2);  // 006441AD call 0x0011EB50
    Push(c, 0x0u);  // 006441B2 push 0x00
    Push(c, 0x0u);  // 006441B4 push 0x00
    Push(c, 0x25635B90u);  // 006441B6 push 0x25635B90
    c.eax = c.esp + 0x1Cu;  // 006441BB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006441BF push eax
    Push(c, c.esi);  // 006441C0 push esi
    W32(c.esp + 0x34u, 0x3u);  // 006441C1 mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221E4u), 0x006441CF);  // 006441C9 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 006441CF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006441D2 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006441D6 mov ebp, eax
    W32(c.esp + 0x20u, c.ebx);  // 006441D8 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x006441E1);  // 006441DC call 0x0011D640
    c.eax = 0x25635B90u;  // 006441E1 mov eax, 0x25635B90
    Push(c, c.eax);  // 006441E6 push eax
    Push(c, c.ecx);  // 006441E7 push ecx
    c.eax = c.esp;  // 006441E8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006441EA mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006441EE mov [eax], esi
    CallAt(c, 0x0011E570, 0x006441F5);  // 006441F0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006441F5 add esp, 0x08
    Push(c, 0x8124A4u);  // 006441F8 push 0x8124A4
    c.ecx = c.esp + 0x14u;  // 006441FD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00644206);  // 00644201 call 0x0011EB50
    Push(c, 0x0u);  // 00644206 push 0x00
    Push(c, 0x0u);  // 00644208 push 0x00
    Push(c, 0x25635B90u);  // 0064420A push 0x25635B90
    c.ecx = c.esp + 0x1Cu;  // 0064420F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00644213 push ecx
    Push(c, c.edi);  // 00644214 push edi
    W32(c.esp + 0x34u, 0x4u);  // 00644215 mov dword ptr [esp+0x34], 0x04
    CallAt(c, R32(0x9221E4u), 0x00644223);  // 0064421D call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00644223 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00644226 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0064422A mov esi, eax
    W32(c.esp + 0x20u, c.ebx);  // 0064422C mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x00644235);  // 00644230 call 0x0011D640
    c.eax = 0x25635B90u;  // 00644235 mov eax, 0x25635B90
    Push(c, c.eax);  // 0064423A push eax
    Push(c, c.ecx);  // 0064423B push ecx
    c.eax = c.esp;  // 0064423C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0064423E mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 00644242 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00644249);  // 00644244 call 0x0011E570
    c.edx = R32(c.esp + 0x1Cu);  // 00644249 mov edx, [esp+0x1C]
    Push(c, 0x0u);  // 0064424D push 0x00
    Push(c, 0xF95C2FCFu);  // 0064424F push 0xF95C2FCF
    Push(c, c.edx);  // 00644254 push edx
    CallAt(c, R32(0x922A34u), 0x0064425B);  // 00644255 call [0x00922A34]
    Push(c, c.ebp);  // 0064425B push ebp
    CallAt(c, R32(0x9221ECu), 0x00644262);  // 0064425C call [0x009221EC]
    Push(c, c.esi);  // 00644262 push esi
    CallAt(c, R32(0x9221ECu), 0x00644269);  // 00644263 call [0x009221EC]
    c.eax = R32(0x921F04u);  // 00644269 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 0064426E add esp, 0x1C
    if (c.eax != 0) {  // 00644273 jz 0x0064427A
        c.ecx = c.eax + 0x4u;  // 00644275 lea ecx, [eax+0x04]
        goto loc_0064427C;  // 00644278 jmp 0x0064427C
    }
    c.ecx = 0u;  // 0064427A xor ecx, ecx
loc_0064427C:
    c.eax = 0xF95C2FCFu;  // 0064427C mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 00644281 push eax
    Push(c, c.ecx);  // 00644282 push ecx
    c.ecx = R32(c.ecx);  // 00644283 mov ecx, [ecx]
    c.eax = c.esp;  // 00644285 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00644287 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0064428B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00644292);  // 0064428D call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00644292 add esp, 0x04
    c.eax = c.esp;  // 00644295 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00644297 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0064429B push ecx
    W8(c.eax, uint8_t(0x1u));  // 0064429C mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0064429F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006442A1 mov [esp+0x1C], esp
    W32(c.eax, 0x0u);  // 006442A5 mov dword ptr [eax], 0x00
    CallAt(c, 0x00613190, 0x006442B0);  // 006442AB call 0x00613190
    c.edx = R32(0x921F04u);  // 006442B0 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x7F8u);  // 006442B6 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 006442BC push eax
    CallAt(c, R32(0x92250Cu), 0x006442C3);  // 006442BD call [0x0092250C]
    c.eax = R32(0x921F04u);  // 006442C3 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006442C8 add esp, 0x0C
    if (c.eax != 0) {  // 006442CD jz 0x006442D4
        c.eax = c.eax + 0x4u;  // 006442CF add eax, 0x04
        goto loc_006442D6;  // 006442D2 jmp 0x006442D6
    }
    c.eax = 0u;  // 006442D4 xor eax, eax
loc_006442D6:
    LoadSS(c, 0, R32(0x83EB20u));  // 006442D6 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 006442DE mov esi, [eax]
    Push(c, 0x14u);  // 006442E0 push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006442E2 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x006442EE);  // 006442E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006442EE add esp, 0x04
    if (c.eax != 0) {  // 006442F3 jz 0x00644312
        c.ecx = R32(c.esp + 0x14u);  // 006442F5 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4BE4u);  // 006442F9 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 006442FF mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00644306 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00644309 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0064430C mov byte ptr [eax+0x10], 0x00
        goto loc_00644314;  // 00644310 jmp 0x00644314
    }
    c.eax = 0u;  // 00644312 xor eax, eax
loc_00644314:
    Push(c, 0x0u);  // 00644314 push 0x00
    Push(c, c.eax);  // 00644316 push eax
    Push(c, c.esi);  // 00644317 push esi
    Push(c, 0x0u);  // 00644318 push 0x00
    Push(c, 0x0u);  // 0064431A push 0x00
    Push(c, 0x0u);  // 0064431C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00644324);  // 0064431E call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00644324 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00644329 add esp, 0x18
    if (c.eax != 0) {  // 0064432E jz 0x00644335
        c.eax = c.eax + 0x4u;  // 00644330 add eax, 0x04
        goto loc_00644337;  // 00644333 jmp 0x00644337
    }
    c.eax = 0u;  // 00644335 xor eax, eax
loc_00644337:
    c.edx = R32(c.eax);  // 00644337 mov edx, [eax]
    Push(c, 0x1955BF52u);  // 00644339 push 0x1955BF52
    Push(c, c.edx);  // 0064433E push edx
    CallAt(c, R32(0x9221A4u), 0x00644345);  // 0064433F call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00644345 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064434A add esp, 0x08
    if (c.eax != 0) {  // 0064434F jz 0x00644356
        c.eax = c.eax + 0x4u;  // 00644351 add eax, 0x04
        goto loc_00644358;  // 00644354 jmp 0x00644358
    }
    c.eax = 0u;  // 00644356 xor eax, eax
loc_00644358:
    c.esi = R32(c.eax);  // 00644358 mov esi, [eax]
    Push(c, 0xCu);  // 0064435A push 0x0C
    CallAt(c, R32(0x922928u), 0x00644362);  // 0064435C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00644362 add esp, 0x04
    if (c.eax != 0) {  // 00644367 jz 0x0064437B
        W32(c.eax, 0x7F5BA0u);  // 00644369 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x643D30u);  // 0064436F mov dword ptr [eax+0x04], 0x643D30
        W32(c.eax + 0x8u, c.esi);  // 00644376 mov [eax+0x08], esi
        goto loc_0064437D;  // 00644379 jmp 0x0064437D
    }
    c.eax = 0u;  // 0064437B xor eax, eax
loc_0064437D:
    Push(c, 0x0u);  // 0064437D push 0x00
    Push(c, c.eax);  // 0064437F push eax
    Push(c, c.esi);  // 00644380 push esi
    Push(c, 0x0u);  // 00644381 push 0x00
    Push(c, 0x0u);  // 00644383 push 0x00
    Push(c, 0x0u);  // 00644385 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064438D);  // 00644387 call [0x0092216C]
    Push(c, 0x40000000u);  // 0064438D push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00644397);  // 00644392 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00644397 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 0064439C add esp, 0x1C
    if (c.eax != 0) {  // 006443A1 jz 0x006443A8
        c.eax = c.eax + 0x4u;  // 006443A3 add eax, 0x04
        goto loc_006443AA;  // 006443A6 jmp 0x006443AA
    }
    c.eax = 0u;  // 006443A8 xor eax, eax
loc_006443AA:
    c.eax = R32(c.eax);  // 006443AA mov eax, [eax]
    Push(c, c.ecx);  // 006443AC push ecx
    c.ecx = c.esp;  // 006443AD mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006443AF mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 006443B3 mov [ecx], eax
    CallAt(c, 0x00607DD0, 0x006443BA);  // 006443B5 call 0x00607DD0
    c.ecx = R32(c.esp + 0x1Cu);  // 006443BA mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 006443BE add esp, 0x04
    c.edi = Pop(c);  // 006443C1 pop edi
    c.esi = Pop(c);  // 006443C2 pop esi
    c.ebp = Pop(c);  // 006443C3 pop ebp
    W32(c.fs_base, c.ecx);  // 006443C4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006443CB pop ebx
    c.esp = c.esp + 0x14u;  // 006443CC add esp, 0x14
    return Ret(c);  // 006443CF ret
}

// BroLvl_pianlupo_HalftrackStartup (0064C4E0): calls the script interface's ScrSentient_SetFloat_18, the script interface's GScr_GetNode ("targetname"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), the script interface's GScr_GetTagOrigin ("tag_driver"), the script interface's GScr_GetTagAngles, ScrCall_ScrEnt_GetAnimname, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlayLoopSound ("M3_Startup_Sequence"), Scr_WaitTill, the script interface's GScr_StopSound, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_LinkToTagWithOffset, Scr_Wait; sets to 1 the bytes +0x6C, +0x8F1, +0x6C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_HalftrackStartup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0064C4E0 push 0xFFFFFFFF
    Push(c, 0x357A41u);  // 0064C4E2 push 0x357A41
    c.eax = R32(c.fs_base);  // 0064C4E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064C4ED push eax
    W32(c.fs_base, c.esp);  // 0064C4EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 0064C4F5 sub esp, 0x58
    Push(c, c.ebp);  // 0064C4F8 push ebp
    Push(c, c.esi);  // 0064C4F9 push esi
    Push(c, c.edi);  // 0064C4FA push edi
    c.esi = R32(c.esp + 0x74u);  // 0064C4FB mov esi, [esp+0x74]
    Push(c, 0x40800000u);  // 0064C4FF push 0x40800000
    Push(c, c.esi);  // 0064C504 push esi
    W32(c.esp + 0x74u, 0x1u);  // 0064C505 mov dword ptr [esp+0x74], 0x01
    CallAt(c, R32(0x922DF4u), 0x0064C513);  // 0064C50D call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 0064C513 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0064C516 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0064C51B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0064C524);  // 0064C51F call 0x0011EB50
    Push(c, 0x0u);  // 0064C524 push 0x00
    Push(c, 0x0u);  // 0064C526 push 0x00
    c.eax = c.esp + 0x20u;  // 0064C528 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0064C52C push eax
    c.ecx = c.esp + 0x88u;  // 0064C52D lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 0064C534 push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x2u));  // 0064C535 mov byte ptr [esp+0x7C], 0x02
    CallAt(c, R32(0x9221CCu), 0x0064C540);  // 0064C53A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0064C540 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0064C546 mov [esp+0x10], eax
    if (ua == ub) {  // 0064C54A jnz 0x0064C554
        W32(c.esp + 0x10u, 0x0u);  // 0064C54C mov dword ptr [esp+0x10], 0x00
    }
    c.edx = c.esp + 0x10u;  // 0064C554 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0064C558 push edx
    Push(c, c.esi);  // 0064C559 push esi
    CallAt(c, R32(0x922688u), 0x0064C560);  // 0064C55A call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0064C560 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0064C563 lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 0064C567 mov byte ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011D640, 0x0064C571);  // 0064C56C call 0x0011D640
    Push(c, 0x83AD18u);  // 0064C571 push 0x83AD18
    Push(c, c.ecx);  // 0064C576 push ecx
    c.eax = c.esp;  // 0064C577 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0064C579 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0064C57D mov [eax], esi
    CallAt(c, 0x0011E750, 0x0064C584);  // 0064C57F call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0064C584 add esp, 0x08
    Push(c, 0x7F5C28u);  // 0064C587 push 0x7F5C28
    c.ecx = c.esp + 0x10u;  // 0064C58C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064C595);  // 0064C590 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0064C595 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x78u);  // 0064C59D mov edi, [esp+0x78]
    c.eax = c.esp + 0xCu;  // 0064C5A1 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0064C5A5 push eax
    c.ecx = c.esp + 0x1Cu;  // 0064C5A6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0064C5AA push ecx
    Push(c, c.edi);  // 0064C5AB push edi
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 0064C5AC mov byte ptr [esp+0x78], 0x03
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0064C5B1 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0064C5B7 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0064C5BD movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0064C5C9);  // 0064C5C3 call [0x0092261C]
    c.edx = R32(c.esp + 0x24u);  // 0064C5C9 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 0064C5CD mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 0064C5D1 mov ecx, [esp+0x2C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0064C5D5 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.edx);  // 0064C5DD mov [esp+0x34], edx
    c.edx = c.esp + 0x18u;  // 0064C5E1 lea edx, [esp+0x18]
    W32(c.esp + 0x38u, c.eax);  // 0064C5E5 mov [esp+0x38], eax
    Push(c, c.edx);  // 0064C5E9 push edx
    c.eax = c.esp + 0x28u;  // 0064C5EA lea eax, [esp+0x28]
    Push(c, c.eax);  // 0064C5EE push eax
    Push(c, c.edi);  // 0064C5EF push edi
    W32(c.esp + 0x48u, c.ecx);  // 0064C5F0 mov [esp+0x48], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0064C5F4 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0064C5FA movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0064C600 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x0064C60C);  // 0064C606 call [0x00922620]
    c.ecx = R32(c.esp + 0x30u);  // 0064C60C mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 0064C610 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 0064C614 mov eax, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 0064C618 add esp, 0x18
    W32(c.esp + 0x4Cu, c.ecx);  // 0064C61B mov [esp+0x4C], ecx
    Push(c, 0x0u);  // 0064C61F push 0x00
    c.ecx = c.esp + 0x28u;  // 0064C621 lea ecx, [esp+0x28]
    W32(c.esp + 0x54u, c.edx);  // 0064C625 mov [esp+0x54], edx
    W32(c.esp + 0x58u, c.eax);  // 0064C629 mov [esp+0x58], eax
    CallAt(c, 0x0011D5D0, 0x0064C632);  // 0064C62D call 0x0011D5D0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0064C632 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECCCu);  // 0064C638 subss xmm0, [0x0083ECCC]
    c.ecx = c.esp + 0x78u;  // 0064C640 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0064C644 push ecx
    c.ecx = c.esp + 0x78u;  // 0064C645 lea ecx, [esp+0x78]
    W8(c.esp + 0x70u, uint8_t(0x4u));  // 0064C649 mov byte ptr [esp+0x70], 0x04
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0064C64E movss [esp+0x34], xmm0
    CallAt(c, 0x0011A170, 0x0064C659);  // 0064C654 call 0x0011A170
    Push(c, c.eax);  // 0064C659 push eax
    c.ecx = c.esp + 0x28u;  // 0064C65A lea ecx, [esp+0x28]
    W8(c.esp + 0x70u, uint8_t(0x5u));  // 0064C65E mov byte ptr [esp+0x70], 0x05
    CallAt(c, 0x0011D600, 0x0064C668);  // 0064C663 call 0x0011D600
    c.ecx = c.esp + 0x78u;  // 0064C668 lea ecx, [esp+0x78]
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 0064C66C mov byte ptr [esp+0x6C], 0x04
    CallAt(c, 0x0011D640, 0x0064C676);  // 0064C671 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 0064C676 mov ecx, [0x00921F04]
    c.edx = c.esp + 0x74u;  // 0064C67C lea edx, [esp+0x74]
    Push(c, c.edx);  // 0064C680 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0064C681 add ecx, 0x19C
    W32(c.esp + 0x7Cu, 0x666DCD2u);  // 0064C687 mov dword ptr [esp+0x7C], 0x666DCD2
    W32(c.esp + 0x78u, 0x391690u);  // 0064C68F mov dword ptr [esp+0x78], 0x391690
    CallAt(c, 0x004641E0, 0x0064C69C);  // 0064C697 call 0x004641E0
    c.ebp = c.eax;  // 0064C69C mov ebp, eax
    c.eax = c.esp + 0x78u;  // 0064C69E lea eax, [esp+0x78]
    Push(c, c.eax);  // 0064C6A2 push eax
    c.ecx = c.esp + 0x78u;  // 0064C6A3 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0064C6A7 push ecx
    c.ecx = c.ebp;  // 0064C6A8 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0064C6AF);  // 0064C6AA call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0064C6AF mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x74u);  // 0064C6B2 mov eax, [esp+0x74]
    if (c.eax == c.ecx) {  // 0064C6B8 jnz 0x0064C6DD
        c.edx = c.esp + 0x18u;  // 0064C6BA lea edx, [esp+0x18]
        Push(c, c.edx);  // 0064C6BE push edx
        c.eax = c.esp + 0x14u;  // 0064C6BF lea eax, [esp+0x14]
        Push(c, c.eax);  // 0064C6C3 push eax
        c.ecx = c.ebp;  // 0064C6C4 mov ecx, ebp
        W32(c.esp + 0x20u, 0x666DCD2u);  // 0064C6C6 mov dword ptr [esp+0x20], 0x666DCD2
        W32(c.esp + 0x24u, 0x0u);  // 0064C6CE mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x0064C6DB);  // 0064C6D6 call 0x004608A0
        c.eax = R32(c.eax);  // 0064C6DB mov eax, [eax]
    }
    c.ecx = R32(0x921F04u);  // 0064C6DD mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x988u);  // 0064C6E3 mov edx, [ecx+0x988]
    c.ebp = R32(c.eax + 0xCu);  // 0064C6E9 mov ebp, [eax+0x0C]
    Push(c, c.edx);  // 0064C6EC push edx
    c.eax = c.esp + 0x1Cu;  // 0064C6ED lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0064C6F1 push eax
    CallAt(c, R32(0x922BA0u), 0x0064C6F8);  // 0064C6F2 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0064C6F8 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0064C6FA mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064C6FE mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0064C701 mov ecx, [0x00921F04]
    W32(c.esp + 0x40u, c.edx);  // 0064C707 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0064C70B mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 0064C70E mov [esp+0x44], eax
    c.edx = R32(c.ecx + 0x988u);  // 0064C712 mov edx, [ecx+0x988]
    Push(c, c.edx);  // 0064C718 push edx
    c.eax = c.esp + 0x64u;  // 0064C719 lea eax, [esp+0x64]
    Push(c, c.eax);  // 0064C71D push eax
    CallAt(c, R32(0x922B20u), 0x0064C724);  // 0064C71E call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064C724 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 0064C726 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064C72A mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0064C72D mov ecx, [0x00921F04]
    W32(c.esp + 0x54u, c.edx);  // 0064C733 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 0064C737 mov eax, [eax+0x08]
    Push(c, c.ebp);  // 0064C73A push ebp
    W32(c.esp + 0x5Cu, c.eax);  // 0064C73B mov [esp+0x5C], eax
    c.eax = R32(c.ecx + 0x988u);  // 0064C73F mov eax, [ecx+0x988]
    c.edx = c.esp + 0x48u;  // 0064C745 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0064C749 push edx
    c.ecx = c.esp + 0x58u;  // 0064C74A lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0064C74E push ecx
    Push(c, 0x54E3B2B6u);  // 0064C74F push 0x54E3B2B6
    Push(c, c.eax);  // 0064C754 push eax
    CallAt(c, R32(0x9224C0u), 0x0064C75B);  // 0064C755 call [0x009224C0]
    c.edx = R32(0x8C9F68u);  // 0064C75B mov edx, [0x008C9F68]
    Push(c, c.edx);  // 0064C761 push edx
    c.eax = c.esp + 0x74u;  // 0064C762 lea eax, [esp+0x74]
    Push(c, c.eax);  // 0064C766 push eax
    c.ecx = c.esp + 0x54u;  // 0064C767 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0064C76B push ecx
    Push(c, 0x54E3B2B6u);  // 0064C76C push 0x54E3B2B6
    Push(c, c.esi);  // 0064C771 push esi
    CallAt(c, R32(0x9224C0u), 0x0064C778);  // 0064C772 call [0x009224C0]
    c.edx = R32(0x921F04u);  // 0064C778 mov edx, [0x00921F04]
    c.ebp = R32(c.edx + 0x960u);  // 0064C77E mov ebp, [edx+0x960]
    Push(c, 0xCu);  // 0064C784 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064C78C);  // 0064C786 call [0x00922928]
    c.esp = c.esp + 0x3Cu;  // 0064C78C add esp, 0x3C
    if (c.eax != 0) {  // 0064C791 jz 0x0064C7A5
        W32(c.eax, 0x7F5BA0u);  // 0064C793 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x606FF0u);  // 0064C799 mov dword ptr [eax+0x04], 0x606FF0
        W32(c.eax + 0x8u, c.ebp);  // 0064C7A0 mov [eax+0x08], ebp
        goto loc_0064C7A7;  // 0064C7A3 jmp 0x0064C7A7
    }
    c.eax = 0u;  // 0064C7A5 xor eax, eax
loc_0064C7A7:
    Push(c, 0x0u);  // 0064C7A7 push 0x00
    Push(c, c.eax);  // 0064C7A9 push eax
    Push(c, c.ebp);  // 0064C7AA push ebp
    Push(c, 0x0u);  // 0064C7AB push 0x00
    Push(c, 0x0u);  // 0064C7AD push 0x00
    Push(c, 0x0u);  // 0064C7AF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064C7B7);  // 0064C7B1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064C7B7 add esp, 0x18
    Push(c, 0x812B60u);  // 0064C7BA push 0x812B60
    c.ecx = c.esp + 0x78u;  // 0064C7BF lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x0064C7C8);  // 0064C7C3 call 0x0011EB50
    Push(c, 0x0u);  // 0064C7C8 push 0x00
    Push(c, 0x0u);  // 0064C7CA push 0x00
    Push(c, 0x25635B90u);  // 0064C7CC push 0x25635B90
    c.eax = c.esp + 0x80u;  // 0064C7D1 lea eax, [esp+0x80]
    Push(c, c.eax);  // 0064C7D8 push eax
    Push(c, c.edi);  // 0064C7D9 push edi
    W8(c.esp + 0x80u, uint8_t(0x6u));  // 0064C7DA mov byte ptr [esp+0x80], 0x06
    CallAt(c, R32(0x9221E4u), 0x0064C7E8);  // 0064C7E2 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0064C7E8 add esp, 0x14
    c.ecx = c.esp + 0x74u;  // 0064C7EB lea ecx, [esp+0x74]
    c.ebp = c.eax;  // 0064C7EF mov ebp, eax
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 0064C7F1 mov byte ptr [esp+0x6C], 0x04
    CallAt(c, 0x0011D640, 0x0064C7FB);  // 0064C7F6 call 0x0011D640
    c.eax = 0x25635B90u;  // 0064C7FB mov eax, 0x25635B90
    Push(c, c.eax);  // 0064C800 push eax
    Push(c, c.ecx);  // 0064C801 push ecx
    c.eax = c.esp;  // 0064C802 mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 0064C804 mov [esp+0x7C], esp
    W32(c.eax, c.edi);  // 0064C808 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0064C80F);  // 0064C80A call 0x0011E570
    Push(c, c.ebp);  // 0064C80F push ebp
    CallAt(c, R32(0x9221ECu), 0x0064C816);  // 0064C810 call [0x009221EC]
    c.esp = c.esp + 0xCu;  // 0064C816 add esp, 0x0C
    c.eax = 0x54E3B2B6u;  // 0064C819 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0064C81E push eax
    Push(c, c.ecx);  // 0064C81F push ecx
    c.eax = c.esp;  // 0064C820 mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 0064C822 mov [esp+0x7C], esp
    W32(c.eax, c.esi);  // 0064C826 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0064C82D);  // 0064C828 call 0x0011E570
    c.ecx = R32(0x921F04u);  // 0064C82D mov ecx, [0x00921F04]
    c.ebp = R32(c.ecx + 0x960u);  // 0064C833 mov ebp, [ecx+0x960]
    Push(c, 0xCu);  // 0064C839 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064C841);  // 0064C83B call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0064C841 add esp, 0x0C
    if (c.eax != 0) {  // 0064C846 jz 0x0064C85A
        W32(c.eax, 0x7F5BA0u);  // 0064C848 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60B090u);  // 0064C84E mov dword ptr [eax+0x04], 0x60B090
        W32(c.eax + 0x8u, c.ebp);  // 0064C855 mov [eax+0x08], ebp
        goto loc_0064C85C;  // 0064C858 jmp 0x0064C85C
    }
    c.eax = 0u;  // 0064C85A xor eax, eax
loc_0064C85C:
    Push(c, 0x0u);  // 0064C85C push 0x00
    Push(c, c.eax);  // 0064C85E push eax
    Push(c, c.ebp);  // 0064C85F push ebp
    Push(c, 0x0u);  // 0064C860 push 0x00
    Push(c, 0x0u);  // 0064C862 push 0x00
    Push(c, 0x0u);  // 0064C864 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064C86C);  // 0064C866 call [0x0092216C]
    c.edx = R32(0x921F04u);  // 0064C86C mov edx, [0x00921F04]
    c.xmm[0] = X86Xmm{};  // 0064C872 xorps xmm0, xmm0
    Push(c, 0x0u);  // 0064C875 push 0x00
    c.eax = c.esp + 0x5Cu;  // 0064C877 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0064C87B push eax
    c.ecx = c.esp + 0x54u;  // 0064C87C lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0064C880 push ecx
    W8(c.edx + 0x8F1u, uint8_t(0x1u));  // 0064C881 mov byte ptr [edx+0x8F1], 0x01
    c.edx = c.esp + 0x30u;  // 0064C888 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0064C88C push edx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0064C88D movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0064C893 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0064C899 movss [esp+0x70], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0064C89F movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0064C8A5 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x8043E8u));  // 0064C8AB movss xmm0, dword ptr [0x008043E8]
    Push(c, c.edi);  // 0064C8B3 push edi
    Push(c, c.esi);  // 0064C8B4 push esi
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0064C8B5 movss [esp+0x6C], xmm0
    CallAt(c, R32(0x9224F4u), 0x0064C8C1);  // 0064C8BB call [0x009224F4]
    Push(c, 0x3F800000u);  // 0064C8C1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0064C8CB);  // 0064C8C6 call 0x0011E4F0
    c.esp = c.esp + 0x34u;  // 0064C8CB add esp, 0x34
    c.ecx = c.esp + 0x24u;  // 0064C8CE lea ecx, [esp+0x24]
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 0064C8D2 mov byte ptr [esp+0x6C], 0x03
    CallAt(c, 0x0011D640, 0x0064C8DC);  // 0064C8D7 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0064C8DC lea ecx, [esp+0x0C]
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 0064C8E0 mov byte ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011D640, 0x0064C8EA);  // 0064C8E5 call 0x0011D640
    c.ecx = c.esp + 0x7Cu;  // 0064C8EA lea ecx, [esp+0x7C]
    W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 0064C8EE mov byte ptr [esp+0x6C], 0x00
    CallAt(c, 0x0011D640, 0x0064C8F8);  // 0064C8F3 call 0x0011D640
    c.ecx = c.esp + 0x80u;  // 0064C8F8 lea ecx, [esp+0x80]
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0064C8FF mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0064C90C);  // 0064C907 call 0x0011D640
    c.ecx = R32(c.esp + 0x64u);  // 0064C90C mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 0064C910 pop edi
    c.esi = Pop(c);  // 0064C911 pop esi
    W32(c.fs_base, c.ecx);  // 0064C912 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0064C919 pop ebp
    c.esp = c.esp + 0x64u;  // 0064C91A add esp, 0x64
    return Ret(c);  // 0064C91D ret
}

// BroLvl_pianlupo_Ev8LeaveMainBunker (006599B0): calls the script interface's GScr_GetEntArray ("ev8_bunker_trig3", "trigger"), ScrWait_NotifyName, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_IsAlive, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev8_leave_main_bunker_trig", "trigger"), ScrWait_NotifyName, the script interface's GScr_GetEntArray ("ev8_front_door"), the script interface's Ent_RotateYaw, the script interface's GScr_GetEntArray ("ev8_front_door"), the script interface's GScr_DisconnectPaths, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x3DCCCCCD, 0x3F000000, 0x42B40000); threads of BroLvl_piano_lupo_Event8Mortars, BroLvl_piano_lupo_Event8BunkerLines, BroLvl_piano_lupo_Ev8Bunkers; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev8LeaveMainBunker(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006599B0 push 0xFFFFFFFF
    Push(c, 0x3583C4u);  // 006599B2 push 0x3583C4
    c.eax = R32(c.fs_base);  // 006599B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006599BD push eax
    W32(c.fs_base, c.esp);  // 006599BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006599C5 sub esp, 0x08
    Push(c, c.esi);  // 006599C8 push esi
    Push(c, 0x80F65Cu);  // 006599C9 push 0x80F65C
    c.ecx = c.esp + 0x8u;  // 006599CE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006599D7);  // 006599D2 call 0x0011EB50
    Push(c, 0x83AA58u);  // 006599D7 push 0x83AA58
    Push(c, c.ecx);  // 006599DC push ecx
    W32(c.esp + 0x10u, c.esp);  // 006599DD mov [esp+0x10], esp
    c.esi = c.esp;  // 006599E1 mov esi, esp
    Push(c, 0x0u);  // 006599E3 push 0x00
    Push(c, 0x0u);  // 006599E5 push 0x00
    Push(c, 0x0u);  // 006599E7 push 0x00
    c.eax = c.esp + 0x18u;  // 006599E9 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006599ED push 0xD786B4C
    Push(c, c.eax);  // 006599F2 push eax
    W32(c.esp + 0x30u, 0x0u);  // 006599F3 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x00659A01);  // 006599FB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00659A01 add esp, 0x14
    W32(c.esi, c.eax);  // 00659A04 mov [esi], eax
    CallAt(c, 0x0011E750, 0x00659A0B);  // 00659A06 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00659A0B add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00659A0E lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00659A12 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00659A1F);  // 00659A1A call 0x0011D640
    c.eax = R32(0x921F04u);  // 00659A1F mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00659A26 jz 0x00659A2D
        c.eax = c.eax + 0x4u;  // 00659A28 add eax, 0x04
        goto loc_00659A2F;  // 00659A2B jmp 0x00659A2F
    }
    c.eax = 0u;  // 00659A2D xor eax, eax
loc_00659A2F:
    c.esi = R32(c.eax);  // 00659A2F mov esi, [eax]
    Push(c, 0xCu);  // 00659A31 push 0x0C
    CallAt(c, R32(0x922928u), 0x00659A39);  // 00659A33 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00659A39 add esp, 0x04
    if (c.eax != 0) {  // 00659A3E jz 0x00659A52
        W32(c.eax, 0x7F5BA0u);  // 00659A40 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x632F10u);  // 00659A46 mov dword ptr [eax+0x04], 0x632F10
        W32(c.eax + 0x8u, c.esi);  // 00659A4D mov [eax+0x08], esi
        goto loc_00659A54;  // 00659A50 jmp 0x00659A54
    }
    c.eax = 0u;  // 00659A52 xor eax, eax
loc_00659A54:
    Push(c, 0x0u);  // 00659A54 push 0x00
    Push(c, c.eax);  // 00659A56 push eax
    Push(c, c.esi);  // 00659A57 push esi
    Push(c, 0x0u);  // 00659A58 push 0x00
    Push(c, 0x0u);  // 00659A5A push 0x00
    Push(c, 0x0u);  // 00659A5C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00659A64);  // 00659A5E call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00659A64 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00659A69 add esp, 0x18
    if (c.eax != 0) {  // 00659A6E jz 0x00659A75
        c.eax = c.eax + 0x4u;  // 00659A70 add eax, 0x04
        goto loc_00659A77;  // 00659A73 jmp 0x00659A77
    }
    c.eax = 0u;  // 00659A75 xor eax, eax
loc_00659A77:
    c.eax = R32(c.eax);  // 00659A77 mov eax, [eax]
    Push(c, 0xD2791B3u);  // 00659A79 push 0xD2791B3
    Push(c, c.eax);  // 00659A7E push eax
    CallAt(c, R32(0x9221A4u), 0x00659A85);  // 00659A7F call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00659A85 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00659A8A add esp, 0x08
    if (c.eax != 0) {  // 00659A8F jz 0x00659A96
        c.eax = c.eax + 0x4u;  // 00659A91 add eax, 0x04
        goto loc_00659A98;  // 00659A94 jmp 0x00659A98
    }
    c.eax = 0u;  // 00659A96 xor eax, eax
loc_00659A98:
    c.esi = R32(c.eax);  // 00659A98 mov esi, [eax]
    Push(c, 0xCu);  // 00659A9A push 0x0C
    CallAt(c, R32(0x922928u), 0x00659AA2);  // 00659A9C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00659AA2 add esp, 0x04
    if (c.eax != 0) {  // 00659AA7 jz 0x00659ABB
        W32(c.eax, 0x7F5BA0u);  // 00659AA9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x604590u);  // 00659AAF mov dword ptr [eax+0x04], 0x604590
        W32(c.eax + 0x8u, c.esi);  // 00659AB6 mov [eax+0x08], esi
        goto loc_00659ABD;  // 00659AB9 jmp 0x00659ABD
    }
    c.eax = 0u;  // 00659ABB xor eax, eax
loc_00659ABD:
    Push(c, 0x0u);  // 00659ABD push 0x00
    Push(c, c.eax);  // 00659ABF push eax
    Push(c, c.esi);  // 00659AC0 push esi
    Push(c, 0x0u);  // 00659AC1 push 0x00
    Push(c, 0x0u);  // 00659AC3 push 0x00
    Push(c, 0x0u);  // 00659AC5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00659ACD);  // 00659AC7 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00659ACD mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00659AD2 add esp, 0x18
    if (c.eax != 0) {  // 00659AD7 jz 0x00659ADE
        c.eax = c.eax + 0x4u;  // 00659AD9 add eax, 0x04
        goto loc_00659AE0;  // 00659ADC jmp 0x00659AE0
    }
    c.eax = 0u;  // 00659ADE xor eax, eax
loc_00659AE0:
    c.esi = R32(c.eax);  // 00659AE0 mov esi, [eax]
    Push(c, 0xCu);  // 00659AE2 push 0x0C
    CallAt(c, R32(0x922928u), 0x00659AEA);  // 00659AE4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00659AEA add esp, 0x04
    if (c.eax != 0) {  // 00659AEF jz 0x00659B03
        W32(c.eax, 0x7F5BA0u);  // 00659AF1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x64ED50u);  // 00659AF7 mov dword ptr [eax+0x04], 0x64ED50
        W32(c.eax + 0x8u, c.esi);  // 00659AFE mov [eax+0x08], esi
        goto loc_00659B05;  // 00659B01 jmp 0x00659B05
    }
    c.eax = 0u;  // 00659B03 xor eax, eax
loc_00659B05:
    Push(c, 0x0u);  // 00659B05 push 0x00
    Push(c, c.eax);  // 00659B07 push eax
    Push(c, c.esi);  // 00659B08 push esi
    Push(c, 0x0u);  // 00659B09 push 0x00
    Push(c, 0x0u);  // 00659B0B push 0x00
    Push(c, 0x0u);  // 00659B0D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00659B15);  // 00659B0F call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 00659B15 mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x854u);  // 00659B1B mov esi, [ecx+0x854]
    Push(c, 0x10u);  // 00659B21 push 0x10
    CallAt(c, R32(0x922928u), 0x00659B29);  // 00659B23 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00659B29 add esp, 0x1C
    if (c.eax != 0) {  // 00659B2E jz 0x00659B49
        W32(c.eax, 0x7F4A1Cu);  // 00659B30 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x604870u);  // 00659B36 mov dword ptr [eax+0x04], 0x604870
        W32(c.eax + 0x8u, c.esi);  // 00659B3D mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 00659B40 mov dword ptr [eax+0x0C], 0x01
        goto loc_00659B4B;  // 00659B47 jmp 0x00659B4B
    }
    c.eax = 0u;  // 00659B49 xor eax, eax
loc_00659B4B:
    Push(c, 0x0u);  // 00659B4B push 0x00
    Push(c, c.eax);  // 00659B4D push eax
    Push(c, c.esi);  // 00659B4E push esi
    Push(c, 0x0u);  // 00659B4F push 0x00
    Push(c, 0x0u);  // 00659B51 push 0x00
    Push(c, 0x0u);  // 00659B53 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00659B5B);  // 00659B55 call [0x0092216C]
    c.edx = R32(0x921F04u);  // 00659B5B mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x960u);  // 00659B61 mov esi, [edx+0x960]
    Push(c, 0x10u);  // 00659B67 push 0x10
    CallAt(c, R32(0x922928u), 0x00659B6F);  // 00659B69 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00659B6F add esp, 0x1C
    if (c.eax != 0) {  // 00659B74 jz 0x00659B8F
        W32(c.eax, 0x7F4A1Cu);  // 00659B76 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x604870u);  // 00659B7C mov dword ptr [eax+0x04], 0x604870
        W32(c.eax + 0x8u, c.esi);  // 00659B83 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 00659B86 mov dword ptr [eax+0x0C], 0x02
        goto loc_00659B91;  // 00659B8D jmp 0x00659B91
    }
    c.eax = 0u;  // 00659B8F xor eax, eax
loc_00659B91:
    Push(c, 0x0u);  // 00659B91 push 0x00
    Push(c, c.eax);  // 00659B93 push eax
    Push(c, c.esi);  // 00659B94 push esi
    Push(c, 0x0u);  // 00659B95 push 0x00
    Push(c, 0x0u);  // 00659B97 push 0x00
    Push(c, 0x0u);  // 00659B99 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00659BA1);  // 00659B9B call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00659BA1 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B8u);  // 00659BA6 mov ecx, [eax+0x8B8]
    Push(c, c.ecx);  // 00659BAC push ecx
    CallAt(c, R32(0x922214u), 0x00659BB3);  // 00659BAD call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 00659BB3 add esp, 0x1C
    if (c.eax == 0) goto loc_00659C1C;  // 00659BB8 jz 0x00659C1C
    c.edx = R32(0x921F04u);  // 00659BBA mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 00659BC0 mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 00659BC6 push eax
    CallAt(c, R32(0x922210u), 0x00659BCD);  // 00659BC7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00659BCD add esp, 0x04
    if (c.eax == 0) goto loc_00659C1C;  // 00659BD2 jz 0x00659C1C
    c.eax = R32(0x921F04u);  // 00659BD4 mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x8B8u);  // 00659BD9 mov esi, [eax+0x8B8]
    Push(c, 0x10u);  // 00659BDF push 0x10
    CallAt(c, R32(0x922928u), 0x00659BE7);  // 00659BE1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00659BE7 add esp, 0x04
    if (c.eax != 0) {  // 00659BEC jz 0x00659C07
        W32(c.eax, 0x7F4A1Cu);  // 00659BEE mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x604870u);  // 00659BF4 mov dword ptr [eax+0x04], 0x604870
        W32(c.eax + 0x8u, c.esi);  // 00659BFB mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x3u);  // 00659BFE mov dword ptr [eax+0x0C], 0x03
        goto loc_00659C09;  // 00659C05 jmp 0x00659C09
    }
    c.eax = 0u;  // 00659C07 xor eax, eax
loc_00659C09:
    Push(c, 0x0u);  // 00659C09 push 0x00
    Push(c, c.eax);  // 00659C0B push eax
    Push(c, c.esi);  // 00659C0C push esi
    Push(c, 0x0u);  // 00659C0D push 0x00
    Push(c, 0x0u);  // 00659C0F push 0x00
    Push(c, 0x0u);  // 00659C11 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00659C19);  // 00659C13 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00659C19 add esp, 0x18
loc_00659C1C:
    Push(c, 0x8130D8u);  // 00659C1C push 0x8130D8
    c.ecx = c.esp + 0x8u;  // 00659C21 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00659C2A);  // 00659C25 call 0x0011EB50
    Push(c, 0x83AA58u);  // 00659C2A push 0x83AA58
    Push(c, c.ecx);  // 00659C2F push ecx
    W32(c.esp + 0x10u, c.esp);  // 00659C30 mov [esp+0x10], esp
    c.esi = c.esp;  // 00659C34 mov esi, esp
    Push(c, 0x0u);  // 00659C36 push 0x00
    Push(c, 0x0u);  // 00659C38 push 0x00
    Push(c, 0x0u);  // 00659C3A push 0x00
    c.ecx = c.esp + 0x18u;  // 00659C3C lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00659C40 push 0xD786B4C
    Push(c, c.ecx);  // 00659C45 push ecx
    W32(c.esp + 0x30u, 0x1u);  // 00659C46 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x00659C54);  // 00659C4E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00659C54 add esp, 0x14
    W32(c.esi, c.eax);  // 00659C57 mov [esi], eax
    CallAt(c, 0x0011E750, 0x00659C5E);  // 00659C59 call 0x0011E750
    c.esi = c.esi | 0xFFFFFFFFu;  // 00659C5E or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00659C61 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00659C64 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00659C68 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00659C71);  // 00659C6C call 0x0011D640
    Push(c, 0x8129E0u);  // 00659C71 push 0x8129E0
    c.ecx = c.esp + 0x8u;  // 00659C76 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00659C7F);  // 00659C7A call 0x0011EB50
    Push(c, 0x0u);  // 00659C7F push 0x00
    Push(c, 0x0u);  // 00659C81 push 0x00
    Push(c, 0x0u);  // 00659C83 push 0x00
    c.edx = c.esp + 0x10u;  // 00659C85 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00659C89 push 0xD786B4C
    Push(c, c.edx);  // 00659C8E push edx
    W32(c.esp + 0x28u, 0x2u);  // 00659C8F mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221C4u), 0x00659C9D);  // 00659C97 call [0x009221C4]
    Push(c, 0x3DCCCCCDu);  // 00659C9D push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 00659CA2 push 0x3DCCCCCD
    Push(c, 0x3F000000u);  // 00659CA7 push 0x3F000000
    Push(c, 0x42B40000u);  // 00659CAC push 0x42B40000
    Push(c, c.eax);  // 00659CB1 push eax
    CallAt(c, R32(0x9227B0u), 0x00659CB8);  // 00659CB2 call [0x009227B0]
    c.esp = c.esp + 0x28u;  // 00659CB8 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00659CBB lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00659CBF mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00659CC8);  // 00659CC3 call 0x0011D640
    Push(c, 0x8129E0u);  // 00659CC8 push 0x8129E0
    c.ecx = c.esp + 0x8u;  // 00659CCD lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00659CD6);  // 00659CD1 call 0x0011EB50
    Push(c, 0x0u);  // 00659CD6 push 0x00
    Push(c, 0x0u);  // 00659CD8 push 0x00
    Push(c, 0x0u);  // 00659CDA push 0x00
    c.eax = c.esp + 0x10u;  // 00659CDC lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00659CE0 push 0xD786B4C
    Push(c, c.eax);  // 00659CE5 push eax
    W32(c.esp + 0x28u, 0x3u);  // 00659CE6 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9221C4u), 0x00659CF4);  // 00659CEE call [0x009221C4]
    Push(c, c.eax);  // 00659CF4 push eax
    CallAt(c, R32(0x922570u), 0x00659CFB);  // 00659CF5 call [0x00922570]
    c.esp = c.esp + 0x18u;  // 00659CFB add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00659CFE lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00659D02 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00659D0B);  // 00659D06 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00659D0B mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00659D12 jz 0x00659D19
        c.eax = c.eax + 0x4u;  // 00659D14 add eax, 0x04
        goto loc_00659D1B;  // 00659D17 jmp 0x00659D1B
    }
    c.eax = 0u;  // 00659D19 xor eax, eax
loc_00659D1B:
    c.esi = R32(c.eax);  // 00659D1B mov esi, [eax]
    Push(c, 0xCu);  // 00659D1D push 0x0C
    CallAt(c, R32(0x922928u), 0x00659D25);  // 00659D1F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00659D25 add esp, 0x04
    if (c.eax != 0) {  // 00659D2A jz 0x00659D3E
        W32(c.eax, 0x7F5BA0u);  // 00659D2C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x604710u);  // 00659D32 mov dword ptr [eax+0x04], 0x604710
        W32(c.eax + 0x8u, c.esi);  // 00659D39 mov [eax+0x08], esi
        goto loc_00659D40;  // 00659D3C jmp 0x00659D40
    }
    c.eax = 0u;  // 00659D3E xor eax, eax
loc_00659D40:
    Push(c, 0x0u);  // 00659D40 push 0x00
    Push(c, c.eax);  // 00659D42 push eax
    Push(c, c.esi);  // 00659D43 push esi
    Push(c, 0x0u);  // 00659D44 push 0x00
    Push(c, 0x0u);  // 00659D46 push 0x00
    Push(c, 0x0u);  // 00659D48 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00659D50);  // 00659D4A call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00659D50 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00659D55 add esp, 0x18
    if (c.eax != 0) {  // 00659D5A jz 0x00659D61
        c.eax = c.eax + 0x4u;  // 00659D5C add eax, 0x04
        goto loc_00659D63;  // 00659D5F jmp 0x00659D63
    }
    c.eax = 0u;  // 00659D61 xor eax, eax
loc_00659D63:
    c.esi = R32(c.eax);  // 00659D63 mov esi, [eax]
    Push(c, 0xCu);  // 00659D65 push 0x0C
    CallAt(c, R32(0x922928u), 0x00659D6D);  // 00659D67 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00659D6D add esp, 0x04
    if (c.eax != 0) {  // 00659D72 jz 0x00659D86
        W32(c.eax, 0x7F5BA0u);  // 00659D74 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x623B30u);  // 00659D7A mov dword ptr [eax+0x04], 0x623B30
        W32(c.eax + 0x8u, c.esi);  // 00659D81 mov [eax+0x08], esi
        goto loc_00659D88;  // 00659D84 jmp 0x00659D88
    }
    c.eax = 0u;  // 00659D86 xor eax, eax
loc_00659D88:
    Push(c, 0x0u);  // 00659D88 push 0x00
    Push(c, c.eax);  // 00659D8A push eax
    Push(c, c.esi);  // 00659D8B push esi
    Push(c, 0x0u);  // 00659D8C push 0x00
    Push(c, 0x0u);  // 00659D8E push 0x00
    Push(c, 0x0u);  // 00659D90 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00659D98);  // 00659D92 call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 00659D98 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 00659D9C add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00659D9F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00659DA6 pop esi
    c.esp = c.esp + 0x14u;  // 00659DA7 add esp, 0x14
    return Ret(c);  // 00659DAA ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0060C1F0) { decomp::BroLvl_pianlupo_EndOn_Wait_targetname(ctx); }
DECOMP_FUNC(006163B0) { decomp::BroLvl_pianlupo_Ev8HawkinsHit(ctx); }
DECOMP_FUNC(00619BF0) { decomp::BroLvl_pianlupo_WaitTill_Wait_look1(ctx); }
DECOMP_FUNC(0061A010) { decomp::BroLvl_pianlupo_WaitTill_Wait_look1_61A010(ctx); }
DECOMP_FUNC(0062A990) { decomp::BroLvl_pianlupo_Event5RuinsWave3(ctx); }
DECOMP_FUNC(00631E00) { decomp::BroLvl_pianlupo_Event5RuinsWave2(ctx); }
DECOMP_FUNC(006340E0) { decomp::BroLvl_pianlupo_ScrIface_Jump9E8_ScriptKeyTable_Find_kick_gate(ctx); }
DECOMP_FUNC(0063C990) { decomp::BroLvl_pianlupo_Wait_lupo_VehicleEventThread_ev5_m13(ctx); }
DECOMP_FUNC(006426E0) { decomp::BroLvl_pianlupo_AaTruckStart(ctx); }
DECOMP_FUNC(00644070) { decomp::BroLvl_pianlupo_Ev1SceneAnim(ctx); }
DECOMP_FUNC(0064C4E0) { decomp::BroLvl_pianlupo_HalftrackStartup(ctx); }
DECOMP_FUNC(006599B0) { decomp::BroLvl_pianlupo_Ev8LeaveMainBunker(ctx); }
