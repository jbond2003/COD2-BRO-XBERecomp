// script / MONS1 mission section, agent 2 round 34: mons1 level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_mons1_PlaySoundWithNotify_WaitTill (006D4040): calls the script interface's GScr_PlaySoundWithNotify, Scr_WaitTill; sets to 1 the byte +0xA30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_PlaySoundWithNotify_WaitTill(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006D4040 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006D4046 push 0xFFFFFFFF
    Push(c, 0x35F922u);  // 006D4048 push 0x35F922
    Push(c, c.eax);  // 006D404D push eax
    W32(c.fs_base, c.esp);  // 006D404E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006D4055 push esi
    c.eax = R32(0x921FDCu);  // 006D4056 mov eax, [0x00921FDC]
    c.esi = R32(c.esp + 0x14u);  // 006D405B mov esi, [esp+0x14]
    Push(c, 0x0u);  // 006D405F push 0x00
    Push(c, 0x75C3B1BCu);  // 006D4061 push 0x75C3B1BC
    c.edx = c.esp + 0x20u;  // 006D4066 lea edx, [esp+0x20]
    W32(c.eax + 0xA88u, c.esi);  // 006D406A mov [eax+0xA88], esi
    c.ecx = R32(0x921FDCu);  // 006D4070 mov ecx, [0x00921FDC]
    Push(c, c.edx);  // 006D4076 push edx
    Push(c, c.esi);  // 006D4077 push esi
    W32(c.esp + 0x1Cu, 0x0u);  // 006D4078 mov dword ptr [esp+0x1C], 0x00
    W8(c.ecx + 0xA30u, uint8_t(0x1u));  // 006D4080 mov byte ptr [ecx+0xA30], 0x01
    CallAt(c, R32(0x92220Cu), 0x006D408D);  // 006D4087 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D408D add esp, 0x10
    c.eax = 0x75C3B1BCu;  // 006D4090 mov eax, 0x75C3B1BC
    Push(c, c.eax);  // 006D4095 push eax
    Push(c, c.ecx);  // 006D4096 push ecx
    c.eax = c.esp;  // 006D4097 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006D4099 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006D409D mov [eax], esi
    CallAt(c, 0x0011E570, 0x006D40A4);  // 006D409F call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006D40A4 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006D40A9 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006D40AC lea ecx, [esp+0x18]
    W8(c.eax + 0xA30u, uint8_t(0x0u));  // 006D40B0 mov byte ptr [eax+0xA30], 0x00
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006D40B7 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D40C4);  // 006D40BF call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006D40C4 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D40C8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D40CF pop esi
    c.esp = c.esp + 0xCu;  // 006D40D0 add esp, 0x0C
    return Ret(c);  // 006D40D3 ret
}

// BroLvl_mons1_RandomFloatRange_Wait (006DA700): calls the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's GScr_PlaySound, Scr_WaitTill, the script interface's Vehicle_SetStopFlag; in an SEH frame, its script strings released
void BroLvl_mons1_RandomFloatRange_Wait(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006DA700 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006DA706 push 0xFFFFFFFF
    Push(c, 0x35FDE2u);  // 006DA708 push 0x35FDE2
    Push(c, c.eax);  // 006DA70D push eax
    W32(c.fs_base, c.esp);  // 006DA70E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006DA715 push esi
    Push(c, 0x3FC00000u);  // 006DA716 push 0x3FC00000
    Push(c, 0x3F333333u);  // 006DA71B push 0x3F333333
    W32(c.esp + 0x14u, 0x0u);  // 006DA720 mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922238u), 0x006DA72E);  // 006DA728 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 006DA72E fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 006DA732 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x006DA73A);  // 006DA735 call 0x0011E4F0
    c.esi = R32(c.esp + 0x1Cu);  // 006DA73A mov esi, [esp+0x1C]
    Push(c, 0x0u);  // 006DA73E push 0x00
    Push(c, 0x0u);  // 006DA740 push 0x00
    Push(c, 0x9A73C1C0u);  // 006DA742 push 0x9A73C1C0
    c.eax = c.esp + 0x2Cu;  // 006DA747 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006DA74B push eax
    Push(c, c.esi);  // 006DA74C push esi
    CallAt(c, R32(0x9221DCu), 0x006DA753);  // 006DA74D call [0x009221DC]
    c.esp = c.esp + 0x18u;  // 006DA753 add esp, 0x18
    c.eax = 0x9A73C1C0u;  // 006DA756 mov eax, 0x9A73C1C0
    Push(c, c.eax);  // 006DA75B push eax
    Push(c, c.ecx);  // 006DA75C push ecx
    c.eax = c.esp;  // 006DA75D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006DA75F mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006DA763 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006DA76A);  // 006DA765 call 0x0011E570
    Push(c, c.esi);  // 006DA76A push esi
    CallAt(c, R32(0x9228ACu), 0x006DA771);  // 006DA76B call [0x009228AC]
    c.esp = c.esp + 0xCu;  // 006DA771 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 006DA774 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006DA778 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DA785);  // 006DA780 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006DA785 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006DA789 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DA790 pop esi
    c.esp = c.esp + 0xCu;  // 006DA791 add esp, 0x0C
    return Ret(c);  // 006DA794 ret
}

// BroLvl_mons1_WaitTill_GetOrigin (006DA920): calls Scr_WaitTill, the script interface's ScrEnt_GetOrigin, the script interface's GScr_SetGoalPos
void BroLvl_mons1_WaitTill_GetOrigin(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921FDCu);  // 006DA920 mov eax, [0x00921FDC]
    c.esp = c.esp - 0x18u;  // 006DA925 sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 006DA92A push esi
    if (ua != 0) {  // 006DA92B jz 0x006DA932
        c.ecx = c.eax + 0x4u;  // 006DA92D lea ecx, [eax+0x04]
        goto loc_006DA934;  // 006DA930 jmp 0x006DA934
    }
    c.ecx = 0u;  // 006DA932 xor ecx, ecx
loc_006DA934:
    c.eax = 0xADF7FAAu;  // 006DA934 mov eax, 0xADF7FAA
    Push(c, c.eax);  // 006DA939 push eax
    Push(c, c.ecx);  // 006DA93A push ecx
    c.ecx = R32(c.ecx);  // 006DA93B mov ecx, [ecx]
    c.eax = c.esp;  // 006DA93D mov eax, esp
    W32(c.eax, c.ecx);  // 006DA93F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DA946);  // 006DA941 call 0x0011E570
    c.esi = R32(c.esp + 0x28u);  // 006DA946 mov esi, [esp+0x28]
    c.edx = c.esp + 0x18u;  // 006DA94A lea edx, [esp+0x18]
    Push(c, c.esi);  // 006DA94E push esi
    Push(c, c.edx);  // 006DA94F push edx
    CallAt(c, R32(0x922B20u), 0x006DA956);  // 006DA950 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DA956 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 006DA958 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DA95C mov edx, [eax+0x04]
    c.ecx = c.esp + 0x14u;  // 006DA95F lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.edx);  // 006DA963 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 006DA967 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006DA96A push ecx
    Push(c, c.esi);  // 006DA96B push esi
    W32(c.esp + 0x24u, c.eax);  // 006DA96C mov [esp+0x24], eax
    CallAt(c, R32(0x922684u), 0x006DA976);  // 006DA970 call [0x00922684]
    c.esp = c.esp + 0x18u;  // 006DA976 add esp, 0x18
    c.esi = Pop(c);  // 006DA979 pop esi
    c.esp = c.esp + 0x18u;  // 006DA97A add esp, 0x18
    return Ret(c);  // 006DA97D ret
}

// BroLvl_mons1_Wait_GetOrigin (006DBD30): calls Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake
void BroLvl_mons1_Wait_GetOrigin(X86Context& c) {
    c.eax = R32(0x921FDCu);  // 006DBD30 mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA38u)));  // 006DBD35 mov cl, byte ptr [eax+0xA38]
    c.esp = c.esp - 0x18u;  // 006DBD3B sub esp, 0x18
    if ((c.ecx & 0xFF) != 0) goto loc_006DBDA3;  // 006DBD40 jnz 0x006DBDA3
    Push(c, c.esi);  // 006DBD42 push esi
    c.esi = R32(c.esp + 0x24u);  // 006DBD43 mov esi, [esp+0x24]
    Push(c, c.edi);  // 006DBD47 push edi
    c.edi = R32(c.esp + 0x2Cu);  // 006DBD48 mov edi, [esp+0x2C]
    c.esp = c.esp;  // 006DBD4C lea esp, [esp]
loc_006DBD50:
    Push(c, c.esi);  // 006DBD50 push esi
    CallAt(c, 0x0011E4F0, 0x006DBD56);  // 006DBD51 call 0x0011E4F0
    c.ecx = R32(0x921FFCu);  // 006DBD56 mov ecx, [0x00921FFC]
    Push(c, c.ecx);  // 006DBD5C push ecx
    c.edx = c.esp + 0x1Cu;  // 006DBD5D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006DBD61 push edx
    CallAt(c, R32(0x922B20u), 0x006DBD68);  // 006DBD62 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DBD68 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 006DBD6A mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DBD6E mov edx, [eax+0x04]
    Push(c, 0x44400000u);  // 006DBD71 push 0x44400000
    c.ecx = c.esp + 0x18u;  // 006DBD76 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006DBD7A push ecx
    W32(c.esp + 0x20u, c.edx);  // 006DBD7B mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 006DBD7F mov eax, [eax+0x08]
    Push(c, c.esi);  // 006DBD82 push esi
    Push(c, c.edi);  // 006DBD83 push edi
    W32(c.esp + 0x2Cu, c.eax);  // 006DBD84 mov [esp+0x2C], eax
    CallAt(c, R32(0x922444u), 0x006DBD8E);  // 006DBD88 call [0x00922444]
    c.edx = R32(0x921FDCu);  // 006DBD8E mov edx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0xA38u)));  // 006DBD94 mov al, byte ptr [edx+0xA38]
    c.esp = c.esp + 0x1Cu;  // 006DBD9A add esp, 0x1C
    if ((c.eax & 0xFF) == 0) goto loc_006DBD50;  // 006DBD9F jz 0x006DBD50
    c.edi = Pop(c);  // 006DBDA1 pop edi
    c.esi = Pop(c);  // 006DBDA2 pop esi
loc_006DBDA3:
    c.esp = c.esp + 0x18u;  // 006DBDA3 add esp, 0x18
    return Ret(c);  // 006DBDA6 ret
}

// BroLvl_mons1_Ent_SetSightFlags_SetGoalPosFromNode (006DF3E0): calls the script interface's Ent_SetSightFlags, the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's Ent_SetSightFlags, the script interface's Scr_QueueNotify
void BroLvl_mons1_Ent_SetSightFlags_SetGoalPosFromNode(X86Context& c) {
    Push(c, c.esi);  // 006DF3E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 006DF3E1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 006DF3E5 push esi
    CallAt(c, R32(0x922214u), 0x006DF3EC);  // 006DF3E6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DF3EC add esp, 0x04
    if (c.eax == 0) goto loc_006DF448;  // 006DF3F1 jz 0x006DF448
    c.eax = R32(c.esp + 0xCu);  // 006DF3F3 mov eax, [esp+0x0C]
    if (c.eax == 0) goto loc_006DF448;  // 006DF3F9 jz 0x006DF448
    if (c.eax == 0xFFFFFFFFu) goto loc_006DF448;  // 006DF3FE jz 0x006DF448
    Push(c, 0x0u);  // 006DF400 push 0x00
    Push(c, 0x1u);  // 006DF402 push 0x01
    Push(c, 0x1u);  // 006DF404 push 0x01
    Push(c, c.esi);  // 006DF406 push esi
    CallAt(c, R32(0x9223A0u), 0x006DF40D);  // 006DF407 call [0x009223A0]
    c.eax = c.esp + 0x1Cu;  // 006DF40D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006DF411 push eax
    Push(c, c.esi);  // 006DF412 push esi
    CallAt(c, R32(0x922688u), 0x006DF419);  // 006DF413 call [0x00922688]
    c.esp = c.esp + 0x18u;  // 006DF419 add esp, 0x18
    c.eax = 0x32304Cu;  // 006DF41C mov eax, 0x32304C
    Push(c, c.eax);  // 006DF421 push eax
    Push(c, c.ecx);  // 006DF422 push ecx
    c.eax = c.esp;  // 006DF423 mov eax, esp
    W32(c.eax, c.esi);  // 006DF425 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006DF42C);  // 006DF427 call 0x0011E570
    Push(c, 0x0u);  // 006DF42C push 0x00
    Push(c, 0x0u);  // 006DF42E push 0x00
    Push(c, 0x0u);  // 006DF430 push 0x00
    Push(c, c.esi);  // 006DF432 push esi
    CallAt(c, R32(0x9223A0u), 0x006DF439);  // 006DF433 call [0x009223A0]
    Push(c, 0xE42D32Cu);  // 006DF439 push 0xE42D32C
    Push(c, c.esi);  // 006DF43E push esi
    CallAt(c, R32(0x9221A4u), 0x006DF445);  // 006DF43F call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 006DF445 add esp, 0x20
loc_006DF448:
    c.esi = Pop(c);  // 006DF448 pop esi
    return Ret(c);  // 006DF449 ret
}

// BroLvl_mons1_GetNode_targetname (006DF580): calls the script interface's GScr_GetNode ("targetname"), 0x6DF3E0; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_GetNode_targetname(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DF580 push 0xFFFFFFFF
    Push(c, 0x36037Bu);  // 006DF582 push 0x36037B
    c.eax = R32(c.fs_base);  // 006DF587 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DF58D push eax
    W32(c.fs_base, c.esp);  // 006DF58E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006DF595 sub esp, 0x08
    Push(c, c.esi);  // 006DF598 push esi
    Push(c, 0x82DDA8u);  // 006DF599 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 006DF59E lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0x0u);  // 006DF5A2 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x006DF5AF);  // 006DF5AA call 0x0011EB50
    Push(c, 0x0u);  // 006DF5AF push 0x00
    Push(c, 0x0u);  // 006DF5B1 push 0x00
    c.eax = c.esp + 0xCu;  // 006DF5B3 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006DF5B7 push eax
    c.ecx = c.esp + 0x2Cu;  // 006DF5B8 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006DF5BC push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 006DF5BD mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221CCu), 0x006DF5C8);  // 006DF5C2 call [0x009221CC]
    c.esi = c.eax;  // 006DF5C8 mov esi, eax
    c.esp = c.esp + 0x10u;  // 006DF5CA add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 006DF5D0 jnz 0x006DF5D4
        c.esi = 0u;  // 006DF5D2 xor esi, esi
    }
    c.ecx = c.esp + 0x4u;  // 006DF5D4 lea ecx, [esp+0x04]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 006DF5D8 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x006DF5E2);  // 006DF5DD call 0x0011D640
    c.edx = R32(c.esp + 0x1Cu);  // 006DF5E2 mov edx, [esp+0x1C]
    Push(c, c.esi);  // 006DF5E6 push esi
    Push(c, c.ecx);  // 006DF5E7 push ecx
    c.eax = c.esp;  // 006DF5E8 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006DF5EA mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 006DF5EE mov [eax], edx
    CallAt(c, 0x006DF3E0, 0x006DF5F5);  // 006DF5F0 call 0x006DF3E0
    c.esp = c.esp + 0x8u;  // 006DF5F5 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 006DF5F8 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006DF5FC mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DF609);  // 006DF604 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006DF609 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006DF60D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DF614 pop esi
    c.esp = c.esp + 0x14u;  // 006DF615 add esp, 0x14
    return Ret(c);  // 006DF618 ret
}

// BroLvl_mons1_Call_6E3140 (006E3140): calls 0x6DB450; in an SEH frame, its script strings released (the same code as BroLvl_troina_Call, 0x0066DDF0, of TROINA)
void BroLvl_mons1_Call_6E3140(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006E3140 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006E3146 push 0xFFFFFFFF
    Push(c, 0x3606B9u);  // 006E3148 push 0x3606B9
    Push(c, c.eax);  // 006E314D push eax
    W32(c.fs_base, c.esp);  // 006E314E mov fs:[0x00000000], esp
    c.eax = R32(0x922EB4u);  // 006E3155 mov eax, [0x00922EB4]
    c.ecx = R32(c.esp + 0x30u);  // 006E315A mov ecx, [esp+0x30]
    Push(c, c.eax);  // 006E315E push eax
    c.eax = R32(c.esp + 0x28u);  // 006E315F mov eax, [esp+0x28]
    Push(c, c.ecx);  // 006E3163 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 006E3164 mov ecx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 006E3168 sub esp, 0x0C
    c.edx = c.esp;  // 006E316B mov edx, esp
    W32(c.edx, c.eax);  // 006E316D mov [edx], eax
    c.eax = R32(c.esp + 0x40u);  // 006E316F mov eax, [esp+0x40]
    W32(c.edx + 0x4u, c.ecx);  // 006E3173 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 006E3176 push ecx
    W32(c.edx + 0x8u, c.eax);  // 006E3177 mov [edx+0x08], eax
    c.edx = c.esp + 0x38u;  // 006E317A lea edx, [esp+0x38]
    c.ecx = c.esp;  // 006E317E mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 006E3180 mov [esp+0x48], esp
    Push(c, c.edx);  // 006E3184 push edx
    W32(c.esp + 0x24u, 0x0u);  // 006E3185 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x006E3192);  // 006E318D call 0x0011D5E0
    c.ecx = R32(c.esp + 0x2Cu);  // 006E3192 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 006E3196 mov edx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 006E319A sub esp, 0x0C
    c.eax = c.esp;  // 006E319D mov eax, esp
    W32(c.eax, c.ecx);  // 006E319F mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 006E31A1 mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 006E31A5 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x34u);  // 006E31A8 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 006E31AC push ecx
    W32(c.eax + 0x8u, c.ecx);  // 006E31AD mov [eax+0x08], ecx
    c.eax = c.esp;  // 006E31B0 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 006E31B2 mov [esp+0x58], esp
    W32(c.eax, c.edx);  // 006E31B6 mov [eax], edx
    CallAt(c, 0x006DB450, 0x006E31BD);  // 006E31B8 call 0x006DB450
    x86_trap(c, 0x6E31BD, "int3");  // 006E31BD int3
}

// BroLvl_mons1_Call_6EE880 (006EE880): calls 0x6EE700; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_Call, 0x00626F50, of PIANLUPO)
void BroLvl_mons1_Call_6EE880(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006EE880 push 0xFFFFFFFF
    Push(c, 0x3611A7u);  // 006EE882 push 0x3611A7
    c.eax = R32(c.fs_base);  // 006EE887 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EE88D push eax
    W32(c.fs_base, c.esp);  // 006EE88E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006EE895 push ecx
    c.eax = R32(0x922EA4u);  // 006EE896 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x20u);  // 006EE89B mov edx, [esp+0x20]
    Push(c, c.eax);  // 006EE89F push eax
    Push(c, c.ecx);  // 006EE8A0 push ecx
    c.ecx = R32(0x922E84u);  // 006EE8A1 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 006EE8A7 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006EE8A9 mov [esp+0x08], esp
    Push(c, c.edx);  // 006EE8AD push edx
    Push(c, c.ecx);  // 006EE8AE push ecx
    W32(c.eax, c.ecx);  // 006EE8AF mov [eax], ecx
    c.eax = c.esp + 0x2Cu;  // 006EE8B1 lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 006EE8B5 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 006EE8B7 mov [esp+0x30], esp
    Push(c, c.eax);  // 006EE8BB push eax
    W32(c.esp + 0x20u, 0x0u);  // 006EE8BC mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x006EE8C9);  // 006EE8C4 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 006EE8C9 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 006EE8CD mov edx, [esp+0x24]
    Push(c, c.ecx);  // 006EE8D1 push ecx
    Push(c, c.ecx);  // 006EE8D2 push ecx
    c.eax = c.esp;  // 006EE8D3 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006EE8D5 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 006EE8D9 mov [eax], edx
    CallAt(c, 0x006EE700, 0x006EE8E0);  // 006EE8DB call 0x006EE700
    c.esp = c.esp + 0x18u;  // 006EE8E0 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 006EE8E3 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006EE8E7 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006EE8F4);  // 006EE8EF call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006EE8F4 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006EE8F8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006EE8FF add esp, 0x10
    return Ret(c);  // 006EE902 ret
}

// BroLvl_mons1_Call_6EEB40 (006EEB40): calls 0x6EE9B0; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_Call_6271C0, 0x006271C0, of PIANLUPO)
void BroLvl_mons1_Call_6EEB40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006EEB40 push 0xFFFFFFFF
    Push(c, 0x3611E5u);  // 006EEB42 push 0x3611E5
    c.eax = R32(c.fs_base);  // 006EEB47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EEB4D push eax
    W32(c.fs_base, c.esp);  // 006EEB4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006EEB55 push ecx
    c.eax = R32(0x922EA4u);  // 006EEB56 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x20u);  // 006EEB5B mov edx, [esp+0x20]
    Push(c, c.eax);  // 006EEB5F push eax
    Push(c, c.ecx);  // 006EEB60 push ecx
    c.ecx = R32(0x922E84u);  // 006EEB61 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 006EEB67 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006EEB69 mov [esp+0x08], esp
    Push(c, c.ecx);  // 006EEB6D push ecx
    W32(c.eax, c.ecx);  // 006EEB6E mov [eax], ecx
    c.eax = c.esp;  // 006EEB70 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006EEB72 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 006EEB76 push ecx
    W32(c.eax, c.edx);  // 006EEB77 mov [eax], edx
    c.eax = c.esp + 0x2Cu;  // 006EEB79 lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 006EEB7D mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 006EEB7F mov [esp+0x30], esp
    Push(c, c.eax);  // 006EEB83 push eax
    W32(c.esp + 0x20u, 0x0u);  // 006EEB84 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x006EEB91);  // 006EEB8C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 006EEB91 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 006EEB95 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 006EEB99 push ecx
    Push(c, c.ecx);  // 006EEB9A push ecx
    c.eax = c.esp;  // 006EEB9B mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006EEB9D mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 006EEBA1 mov [eax], edx
    CallAt(c, 0x006EE9B0, 0x006EEBA8);  // 006EEBA3 call 0x006EE9B0
    c.esp = c.esp + 0x18u;  // 006EEBA8 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 006EEBAB lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006EEBAF mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006EEBBC);  // 006EEBB7 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006EEBBC mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006EEBC0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006EEBC7 add esp, 0x10
    return Ret(c);  // 006EEBCA ret
}

// BroLvl_mons1_Vec3Vector_Assign_PROLOGUE_WaitFramesLoop_6E7110 (006EF4D0): calls Vec3Vector_Assign_PROLOGUE, BroLvl_mons1_WaitFramesLoop_6E7110; in an SEH frame, its script strings released
void BroLvl_mons1_Vec3Vector_Assign_PROLOGUE_WaitFramesLoop_6E7110(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006EF4D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006EF4D6 push 0xFFFFFFFF
    Push(c, 0x36129Cu);  // 006EF4D8 push 0x36129C
    Push(c, c.eax);  // 006EF4DD push eax
    W32(c.fs_base, c.esp);  // 006EF4DE mov fs:[0x00000000], esp
    c.edx = R32(0x922EC4u);  // 006EF4E5 mov edx, [0x00922EC4]
    c.esp = c.esp - 0xCu;  // 006EF4EB sub esp, 0x0C
    c.ecx = c.esp;  // 006EF4EE mov ecx, esp
    W32(c.ecx, c.edx);  // 006EF4F0 mov [ecx], edx
    c.edx = R32(0x922EC8u);  // 006EF4F2 mov edx, [0x00922EC8]
    W32(c.ecx + 0x4u, c.edx);  // 006EF4F8 mov [ecx+0x04], edx
    c.edx = R32(0x922ECCu);  // 006EF4FB mov edx, [0x00922ECC]
    W32(c.ecx + 0x8u, c.edx);  // 006EF501 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x2Cu);  // 006EF504 mov edx, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 006EF508 sub esp, 0x0C
    c.ecx = c.esp;  // 006EF50B mov ecx, esp
    W32(c.ecx, c.edx);  // 006EF50D mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 006EF50F mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.edx);  // 006EF513 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x40u);  // 006EF516 mov edx, [esp+0x40]
    c.eax = 0u;  // 006EF51A xor eax, eax
    c.esp = c.esp - 0xCu;  // 006EF51C sub esp, 0x0C
    W32(c.ecx + 0x8u, c.edx);  // 006EF51F mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006EF522 mov ecx, esp
    W32(c.esp + 0x2Cu, c.eax);  // 006EF524 mov [esp+0x2C], eax
    W32(c.ecx, c.eax);  // 006EF528 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 006EF52A mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 006EF52D mov [ecx+0x08], eax
    c.eax = c.esp + 0x38u;  // 006EF530 lea eax, [esp+0x38]
    W32(c.esp + 0x44u, c.esp);  // 006EF534 mov [esp+0x44], esp
    Push(c, c.eax);  // 006EF538 push eax
    CallAt(c, 0x0045C410, 0x006EF53E);  // 006EF539 call 0x0045C410
    Push(c, c.ecx);  // 006EF53E push ecx
    c.ecx = R32(c.esp + 0x38u);  // 006EF53F mov ecx, [esp+0x38]
    c.eax = c.esp;  // 006EF543 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006EF545 mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 006EF549 mov [eax], ecx
    CallAt(c, 0x006E7110, 0x006EF550);  // 006EF54B call 0x006E7110
    x86_trap(c, 0x6EF550, "int3");  // 006EF550 int3
}

// BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_KillTarget (006F24D0): calls PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_KillTarget, Scr_Free; in an SEH frame, its script strings released
void BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_KillTarget(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006F24D0 push 0xFFFFFFFF
    Push(c, 0x3615A8u);  // 006F24D2 push 0x3615A8
    c.eax = R32(c.fs_base);  // 006F24D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F24DD push eax
    W32(c.fs_base, c.esp);  // 006F24DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006F24E5 push ecx
    c.eax = R32(0x922EA4u);  // 006F24E6 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 006F24EB push eax
    c.esp = c.esp - 0xCu;  // 006F24EC sub esp, 0x0C
    c.ecx = c.esp;  // 006F24EF mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006F24F1 lea edx, [esp+0x28]
    W32(c.esp + 0x10u, c.esp);  // 006F24F5 mov [esp+0x10], esp
    Push(c, c.edx);  // 006F24F9 push edx
    W32(c.esp + 0x20u, 0x0u);  // 006F24FA mov dword ptr [esp+0x20], 0x00
    W32(c.ecx, 0x0u);  // 006F2502 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 006F2508 mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 006F250F mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x006F251B);  // 006F2516 call 0x0045C270
    Push(c, c.ecx);  // 006F251B push ecx
    c.ecx = R32(c.esp + 0x28u);  // 006F251C mov ecx, [esp+0x28]
    c.eax = c.esp;  // 006F2520 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006F2522 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006F2526 mov [eax], ecx
    CallAt(c, 0x006F2140, 0x006F252D);  // 006F2528 call 0x006F2140
    c.eax = R32(c.esp + 0x2Cu);  // 006F252D mov eax, [esp+0x2C]
    c.esp = c.esp + 0x14u;  // 006F2531 add esp, 0x14
    ua = c.eax;
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006F2536 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    if (ua != 0) {  // 006F253E jz 0x006F2549
        Push(c, c.eax);  // 006F2540 push eax
        CallAt(c, 0x002F5E10, 0x006F2546);  // 006F2541 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F2546 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4u);  // 006F2549 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006F254D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006F2554 add esp, 0x10
    return Ret(c);  // 006F2557 ret
}

// BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F2690 (006F2690): calls PtrVector_Assign_PROLOGUE_45C270, 0x6EDA80, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free, 0x0062F440, of PIANLUPO)
void BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F2690(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006F2690 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006F2696 push 0xFFFFFFFF
    Push(c, 0x3615DEu);  // 006F2698 push 0x3615DE
    Push(c, c.eax);  // 006F269D push eax
    W32(c.fs_base, c.esp);  // 006F269E mov fs:[0x00000000], esp
    c.eax = R32(0x922EA4u);  // 006F26A5 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x20u);  // 006F26AA mov ecx, [esp+0x20]
    Push(c, c.eax);  // 006F26AE push eax
    Push(c, c.ecx);  // 006F26AF push ecx
    c.esp = c.esp - 0xCu;  // 006F26B0 sub esp, 0x0C
    c.ecx = c.esp;  // 006F26B3 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006F26B5 lea edx, [esp+0x28]
    W32(c.esp + 0x34u, c.esp);  // 006F26B9 mov [esp+0x34], esp
    Push(c, c.edx);  // 006F26BD push edx
    W32(c.esp + 0x20u, 0x0u);  // 006F26BE mov dword ptr [esp+0x20], 0x00
    W32(c.ecx, 0x0u);  // 006F26C6 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 006F26CC mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 006F26D3 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x006F26DF);  // 006F26DA call 0x0045C270
    Push(c, c.ecx);  // 006F26DF push ecx
    c.ecx = R32(c.esp + 0x28u);  // 006F26E0 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 006F26E4 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006F26E6 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 006F26EA mov [eax], ecx
    CallAt(c, 0x006EDA80, 0x006F26F1);  // 006F26EC call 0x006EDA80
    c.eax = R32(c.esp + 0x2Cu);  // 006F26F1 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 006F26F5 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006F26FA mov dword ptr [esp+0x08], 0xFFFFFFFF
    if (ua != 0) {  // 006F2702 jz 0x006F270D
        Push(c, c.eax);  // 006F2704 push eax
        CallAt(c, 0x002F5E10, 0x006F270A);  // 006F2705 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F270A add esp, 0x04
    }
    c.ecx = R32(c.esp);  // 006F270D mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006F2710 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006F2717 add esp, 0x0C
    return Ret(c);  // 006F271A ret
}

// BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F2720 (006F2720): calls PtrVector_Assign_PROLOGUE_45C270, 0x6EDCE0, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free, 0x0062F440, of PIANLUPO)
void BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F2720(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006F2720 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006F2726 push 0xFFFFFFFF
    Push(c, 0x3615F0u);  // 006F2728 push 0x3615F0
    Push(c, c.eax);  // 006F272D push eax
    W32(c.fs_base, c.esp);  // 006F272E mov fs:[0x00000000], esp
    c.eax = R32(0x922EA4u);  // 006F2735 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x20u);  // 006F273A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 006F273E push eax
    Push(c, c.ecx);  // 006F273F push ecx
    c.esp = c.esp - 0xCu;  // 006F2740 sub esp, 0x0C
    c.ecx = c.esp;  // 006F2743 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006F2745 lea edx, [esp+0x28]
    W32(c.esp + 0x34u, c.esp);  // 006F2749 mov [esp+0x34], esp
    Push(c, c.edx);  // 006F274D push edx
    W32(c.esp + 0x20u, 0x0u);  // 006F274E mov dword ptr [esp+0x20], 0x00
    W32(c.ecx, 0x0u);  // 006F2756 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 006F275C mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 006F2763 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x006F276F);  // 006F276A call 0x0045C270
    Push(c, c.ecx);  // 006F276F push ecx
    c.ecx = R32(c.esp + 0x28u);  // 006F2770 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 006F2774 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006F2776 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 006F277A mov [eax], ecx
    CallAt(c, 0x006EDCE0, 0x006F2781);  // 006F277C call 0x006EDCE0
    c.eax = R32(c.esp + 0x2Cu);  // 006F2781 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 006F2785 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006F278A mov dword ptr [esp+0x08], 0xFFFFFFFF
    if (ua != 0) {  // 006F2792 jz 0x006F279D
        Push(c, c.eax);  // 006F2794 push eax
        CallAt(c, 0x002F5E10, 0x006F279A);  // 006F2795 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F279A add esp, 0x04
    }
    c.ecx = R32(c.esp);  // 006F279D mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006F27A0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006F27A7 add esp, 0x0C
    return Ret(c);  // 006F27AA ret
}

// BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F27B0 (006F27B0): calls PtrVector_Assign_PROLOGUE_45C270, 0x6EDDF0, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free, 0x0062F440, of PIANLUPO)
void BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F27B0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006F27B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006F27B6 push 0xFFFFFFFF
    Push(c, 0x361602u);  // 006F27B8 push 0x361602
    Push(c, c.eax);  // 006F27BD push eax
    W32(c.fs_base, c.esp);  // 006F27BE mov fs:[0x00000000], esp
    c.eax = R32(0x922EA4u);  // 006F27C5 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x20u);  // 006F27CA mov ecx, [esp+0x20]
    Push(c, c.eax);  // 006F27CE push eax
    Push(c, c.ecx);  // 006F27CF push ecx
    c.esp = c.esp - 0xCu;  // 006F27D0 sub esp, 0x0C
    c.ecx = c.esp;  // 006F27D3 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006F27D5 lea edx, [esp+0x28]
    W32(c.esp + 0x34u, c.esp);  // 006F27D9 mov [esp+0x34], esp
    Push(c, c.edx);  // 006F27DD push edx
    W32(c.esp + 0x20u, 0x0u);  // 006F27DE mov dword ptr [esp+0x20], 0x00
    W32(c.ecx, 0x0u);  // 006F27E6 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 006F27EC mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 006F27F3 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x006F27FF);  // 006F27FA call 0x0045C270
    Push(c, c.ecx);  // 006F27FF push ecx
    c.ecx = R32(c.esp + 0x28u);  // 006F2800 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 006F2804 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006F2806 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 006F280A mov [eax], ecx
    CallAt(c, 0x006EDDF0, 0x006F2811);  // 006F280C call 0x006EDDF0
    c.eax = R32(c.esp + 0x2Cu);  // 006F2811 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 006F2815 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006F281A mov dword ptr [esp+0x08], 0xFFFFFFFF
    if (ua != 0) {  // 006F2822 jz 0x006F282D
        Push(c, c.eax);  // 006F2824 push eax
        CallAt(c, 0x002F5E10, 0x006F282A);  // 006F2825 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F282A add esp, 0x04
    }
    c.ecx = R32(c.esp);  // 006F282D mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006F2830 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006F2837 add esp, 0x0C
    return Ret(c);  // 006F283A ret
}

// BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F2840 (006F2840): calls PtrVector_Assign_PROLOGUE_45C270, 0x6EDF00, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free, 0x0062F440, of PIANLUPO)
void BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F2840(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006F2840 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006F2846 push 0xFFFFFFFF
    Push(c, 0x361614u);  // 006F2848 push 0x361614
    Push(c, c.eax);  // 006F284D push eax
    W32(c.fs_base, c.esp);  // 006F284E mov fs:[0x00000000], esp
    c.eax = R32(0x922EA4u);  // 006F2855 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x20u);  // 006F285A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 006F285E push eax
    Push(c, c.ecx);  // 006F285F push ecx
    c.esp = c.esp - 0xCu;  // 006F2860 sub esp, 0x0C
    c.ecx = c.esp;  // 006F2863 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006F2865 lea edx, [esp+0x28]
    W32(c.esp + 0x34u, c.esp);  // 006F2869 mov [esp+0x34], esp
    Push(c, c.edx);  // 006F286D push edx
    W32(c.esp + 0x20u, 0x0u);  // 006F286E mov dword ptr [esp+0x20], 0x00
    W32(c.ecx, 0x0u);  // 006F2876 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 006F287C mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 006F2883 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x006F288F);  // 006F288A call 0x0045C270
    Push(c, c.ecx);  // 006F288F push ecx
    c.ecx = R32(c.esp + 0x28u);  // 006F2890 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 006F2894 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006F2896 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 006F289A mov [eax], ecx
    CallAt(c, 0x006EDF00, 0x006F28A1);  // 006F289C call 0x006EDF00
    c.eax = R32(c.esp + 0x2Cu);  // 006F28A1 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 006F28A5 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006F28AA mov dword ptr [esp+0x08], 0xFFFFFFFF
    if (ua != 0) {  // 006F28B2 jz 0x006F28BD
        Push(c, c.eax);  // 006F28B4 push eax
        CallAt(c, 0x002F5E10, 0x006F28BA);  // 006F28B5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F28BA add esp, 0x04
    }
    c.ecx = R32(c.esp);  // 006F28BD mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006F28C0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006F28C7 add esp, 0x0C
    return Ret(c);  // 006F28CA ret
}

// BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F28D0 (006F28D0): calls PtrVector_Assign_PROLOGUE_45C270, 0x6EE010, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_PtrVector_Assign_PROLOGUE_45C270_Free, 0x0062F440, of PIANLUPO)
void BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F28D0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006F28D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006F28D6 push 0xFFFFFFFF
    Push(c, 0x361626u);  // 006F28D8 push 0x361626
    Push(c, c.eax);  // 006F28DD push eax
    W32(c.fs_base, c.esp);  // 006F28DE mov fs:[0x00000000], esp
    c.eax = R32(0x922EA4u);  // 006F28E5 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x20u);  // 006F28EA mov ecx, [esp+0x20]
    Push(c, c.eax);  // 006F28EE push eax
    Push(c, c.ecx);  // 006F28EF push ecx
    c.esp = c.esp - 0xCu;  // 006F28F0 sub esp, 0x0C
    c.ecx = c.esp;  // 006F28F3 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006F28F5 lea edx, [esp+0x28]
    W32(c.esp + 0x34u, c.esp);  // 006F28F9 mov [esp+0x34], esp
    Push(c, c.edx);  // 006F28FD push edx
    W32(c.esp + 0x20u, 0x0u);  // 006F28FE mov dword ptr [esp+0x20], 0x00
    W32(c.ecx, 0x0u);  // 006F2906 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 006F290C mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 006F2913 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x006F291F);  // 006F291A call 0x0045C270
    Push(c, c.ecx);  // 006F291F push ecx
    c.ecx = R32(c.esp + 0x28u);  // 006F2920 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 006F2924 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006F2926 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 006F292A mov [eax], ecx
    CallAt(c, 0x006EE010, 0x006F2931);  // 006F292C call 0x006EE010
    c.eax = R32(c.esp + 0x2Cu);  // 006F2931 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 006F2935 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006F293A mov dword ptr [esp+0x08], 0xFFFFFFFF
    if (ua != 0) {  // 006F2942 jz 0x006F294D
        Push(c, c.eax);  // 006F2944 push eax
        CallAt(c, 0x002F5E10, 0x006F294A);  // 006F2945 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F294A add esp, 0x04
    }
    c.ecx = R32(c.esp);  // 006F294D mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006F2950 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006F2957 add esp, 0x0C
    return Ret(c);  // 006F295A ret
}

// BroLvl_mons1_EndOn_C5121AEE_IsDefined_MONS1_6F3E50 (006F3E50): calls the script interface's Scr_EndOn (2 times), ScrField_C5121AEE_IsDefined_MONS1, ScrIface_Jump9E8, ScriptKeyTable_GetArray, Scr_Wait (the same code as BroLvl_troina_EndOn_C5121AEE_IsDefined_TROINA, 0x0067A0F0, of TROINA)
void BroLvl_mons1_EndOn_C5121AEE_IsDefined_MONS1_6F3E50(X86Context& c) {
    Push(c, c.esi);  // 006F3E50 push esi
    Push(c, c.edi);  // 006F3E51 push edi
    c.edi = R32(c.esp + 0xCu);  // 006F3E52 mov edi, [esp+0x0C]
    Push(c, 0xA79D83C5u);  // 006F3E56 push 0xA79D83C5
    Push(c, c.edi);  // 006F3E5B push edi
    CallAt(c, R32(0x922188u), 0x006F3E62);  // 006F3E5C call [0x00922188]
    Push(c, 0x6730AE8u);  // 006F3E62 push 0x6730AE8
    Push(c, c.edi);  // 006F3E67 push edi
    CallAt(c, R32(0x922188u), 0x006F3E6E);  // 006F3E68 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 006F3E6E add esp, 0x10
loc_006F3E71:
    Push(c, c.ecx);  // 006F3E71 push ecx
    c.eax = c.esp;  // 006F3E72 mov eax, esp
    c.esi = c.esp + 0x10u;  // 006F3E74 lea esi, [esp+0x10]
    W32(c.eax, c.edi);  // 006F3E78 mov [eax], edi
    CallAt(c, 0x006F32C0, 0x006F3E7F);  // 006F3E7A call 0x006F32C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006F3E7F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006F3E81 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_006F3EB6;  // 006F3E86 jz 0x006F3EB6
    c.esi = 0u;  // 006F3E88 xor esi, esi
    c.ebx = c.ebx;  // 006F3E8A lea ebx, [ebx]
loc_006F3E90:
    Push(c, c.edi);  // 006F3E90 push edi
    CallAt(c, 0x0011DB20, 0x006F3E96);  // 006F3E91 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F3E96 add esp, 0x04
    if (c.eax == 0) {  // 006F3E9B jnz 0x006F3EA2
        c.eax = 0x922E94u;  // 006F3E9D mov eax, 0x922E94
    }
    Push(c, 0xC5121AEEu);  // 006F3EA2 push 0xC5121AEE
    c.ecx = c.eax;  // 006F3EA7 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F3EAE);  // 006F3EA9 call 0x0045CD50
    if (int32_t(c.esi) >= int32_t(R32(c.eax + 0x8u))) goto loc_006F3EB6;  // 006F3EB1 jnl 0x006F3EB6
    c.esi = c.esi + 1u;  // 006F3EB3 inc esi
    goto loc_006F3E90;  // 006F3EB4 jmp 0x006F3E90
loc_006F3EB6:
    Push(c, 0x0u);  // 006F3EB6 push 0x00
    CallAt(c, 0x0011E4F0, 0x006F3EBD);  // 006F3EB8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006F3EBD add esp, 0x04
    goto loc_006F3E71;  // 006F3EC0 jmp 0x006F3E71
}

// BroLvl_mons1_Call (006FA860): calls 0x6F5BD0; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_Call(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006FA860 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006FA866 push 0xFFFFFFFF
    Push(c, 0x361E41u);  // 006FA868 push 0x361E41
    Push(c, c.eax);  // 006FA86D push eax
    W32(c.fs_base, c.esp);  // 006FA86E mov fs:[0x00000000], esp
    c.eax = R32(0x922EA4u);  // 006FA875 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x20u);  // 006FA87A mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x1Cu);  // 006FA87E mov edx, [esp+0x1C]
    Push(c, c.eax);  // 006FA882 push eax
    Push(c, c.ecx);  // 006FA883 push ecx
    Push(c, c.edx);  // 006FA884 push edx
    Push(c, c.ecx);  // 006FA885 push ecx
    c.eax = c.esp + 0x28u;  // 006FA886 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 006FA88A mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 006FA88C mov [esp+0x30], esp
    Push(c, c.eax);  // 006FA890 push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 006FA891 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x006FA89E);  // 006FA899 call 0x0011D5E0
    Push(c, c.ecx);  // 006FA89E push ecx
    c.edx = c.esp + 0x28u;  // 006FA89F lea edx, [esp+0x28]
    c.ecx = c.esp;  // 006FA8A3 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 006FA8A5 mov [esp+0x30], esp
    Push(c, c.edx);  // 006FA8A9 push edx
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 006FA8AA mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D5E0, 0x006FA8B4);  // 006FA8AF call 0x0011D5E0
    Push(c, c.ecx);  // 006FA8B4 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 006FA8B5 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 006FA8B9 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006FA8BB mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 006FA8BF mov [eax], ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 006FA8C1 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x006F5BD0, 0x006FA8CB);  // 006FA8C6 call 0x006F5BD0
    c.esp = c.esp + 0x18u;  // 006FA8CB add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 006FA8CE lea ecx, [esp+0x14]
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 006FA8D2 mov byte ptr [esp+0x08], 0x00
    CallAt(c, 0x0011D640, 0x006FA8DC);  // 006FA8D7 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006FA8DC lea ecx, [esp+0x18]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006FA8E0 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006FA8ED);  // 006FA8E8 call 0x0011D640
    c.ecx = R32(c.esp);  // 006FA8ED mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006FA8F0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006FA8F7 add esp, 0x0C
    return Ret(c);  // 006FA8FA ret
}

// BroLvl_mons1_DroneAiAnim_2 (00706070): calls BroLvl_mons1_DroneAiAnim_2; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_DroneAiAnim_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00706070 push 0xFFFFFFFF
    Push(c, 0x362750u);  // 00706072 push 0x362750
    c.eax = R32(c.fs_base);  // 00706077 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0070607D push eax
    W32(c.fs_base, c.esp);  // 0070607E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00706085 sub esp, 0x08
    Push(c, c.ecx);  // 00706088 push ecx
    c.ecx = c.esp;  // 00706089 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0070608B mov [esp+0x04], esp
    Push(c, 0x0u);  // 0070608F push 0x00
    W32(c.esp + 0x18u, 0x0u);  // 00706091 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5D0, 0x0070609E);  // 00706099 call 0x0011D5D0
    Push(c, c.ecx);  // 0070609E push ecx
    c.eax = c.esp;  // 0070609F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007060A1 mov [esp+0x0C], esp
    W32(c.eax, 0x0u);  // 007060A5 mov dword ptr [eax], 0x00
    c.eax = R32(c.esp + 0x28u);  // 007060AB mov eax, [esp+0x28]
    Push(c, c.eax);  // 007060AF push eax
    Push(c, c.ecx);  // 007060B0 push ecx
    c.edx = c.esp + 0x2Cu;  // 007060B1 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 007060B5 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 007060B7 mov [esp+0x30], esp
    Push(c, c.edx);  // 007060BB push edx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 007060BC mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D5E0, 0x007060C6);  // 007060C1 call 0x0011D5E0
    Push(c, c.ecx);  // 007060C6 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 007060C7 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 007060CB mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 007060CD mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 007060D1 mov [eax], ecx
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 007060D3 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x00702720, 0x007060DD);  // 007060D8 call 0x00702720
    c.esp = c.esp + 0x14u;  // 007060DD add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 007060E0 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007060E4 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007060F1);  // 007060EC call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 007060F1 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 007060F5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 007060FC add esp, 0x14
    return Ret(c);  // 007060FF ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D4040) { decomp::BroLvl_mons1_PlaySoundWithNotify_WaitTill(ctx); }
DECOMP_FUNC(006DA700) { decomp::BroLvl_mons1_RandomFloatRange_Wait(ctx); }
DECOMP_FUNC(006DA920) { decomp::BroLvl_mons1_WaitTill_GetOrigin(ctx); }
DECOMP_FUNC(006DBD30) { decomp::BroLvl_mons1_Wait_GetOrigin(ctx); }
DECOMP_FUNC(006DF3E0) { decomp::BroLvl_mons1_Ent_SetSightFlags_SetGoalPosFromNode(ctx); }
DECOMP_FUNC(006DF580) { decomp::BroLvl_mons1_GetNode_targetname(ctx); }
DECOMP_FUNC(006E3140) { decomp::BroLvl_mons1_Call_6E3140(ctx); }
DECOMP_FUNC(006EE880) { decomp::BroLvl_mons1_Call_6EE880(ctx); }
DECOMP_FUNC(006EEB40) { decomp::BroLvl_mons1_Call_6EEB40(ctx); }
DECOMP_FUNC(006EF4D0) { decomp::BroLvl_mons1_Vec3Vector_Assign_PROLOGUE_WaitFramesLoop_6E7110(ctx); }
DECOMP_FUNC(006F24D0) { decomp::BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_KillTarget(ctx); }
DECOMP_FUNC(006F2690) { decomp::BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F2690(ctx); }
DECOMP_FUNC(006F2720) { decomp::BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F2720(ctx); }
DECOMP_FUNC(006F27B0) { decomp::BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F27B0(ctx); }
DECOMP_FUNC(006F2840) { decomp::BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F2840(ctx); }
DECOMP_FUNC(006F28D0) { decomp::BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F28D0(ctx); }
DECOMP_FUNC(006F3E50) { decomp::BroLvl_mons1_EndOn_C5121AEE_IsDefined_MONS1_6F3E50(ctx); }
DECOMP_FUNC(006FA860) { decomp::BroLvl_mons1_Call(ctx); }
DECOMP_FUNC(00706070) { decomp::BroLvl_mons1_DroneAiAnim_2(ctx); }
