// script / KASSRINE mission section, agent 2 round 33: kassrine level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kassrine_WaitTillArgs (00531310): calls Scr_WaitTillArgs; sets to 1 the byte +0x864 of an object it holds (the level object for a notify)
void BroLvl_kassrine_WaitTillArgs(X86Context& c) {
    Push(c, c.ecx);  // 00531310 push ecx
    c.eax = c.esp;  // 00531311 mov eax, esp
    W32(c.eax, 0x0u);  // 00531313 mov dword ptr [eax], 0x00
    Push(c, c.ecx);  // 00531319 push ecx
    c.eax = c.esp;  // 0053131A mov eax, esp
    W32(c.eax, 0x0u);  // 0053131C mov dword ptr [eax], 0x00
    c.eax = 0x199A4u;  // 00531322 mov eax, 0x199A4
    Push(c, c.eax);  // 00531327 push eax
    c.ecx = 0x7C70A61Eu;  // 00531328 mov ecx, 0x7C70A61E
    Push(c, c.ecx);  // 0053132D push ecx
    Push(c, c.ecx);  // 0053132E push ecx
    c.ecx = R32(0x921E04u);  // 0053132F mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 00531335 mov edx, [ecx+0x890]
    c.eax = c.esp;  // 0053133B mov eax, esp
    W32(c.eax, c.edx);  // 0053133D mov [eax], edx
    CallAt(c, 0x0011E650, 0x00531344);  // 0053133F call 0x0011E650
    c.eax = R32(0x921E04u);  // 00531344 mov eax, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00531349 add esp, 0x14
    W8(c.eax + 0x864u, uint8_t(0x1u));  // 0053134C mov byte ptr [eax+0x864], 0x01
    return Ret(c);  // 00531353 ret
}

// BroLvl_kassrine_Wait_Default_59CB9DD1 (00531360): calls Scr_Wait, ScrField_Default_59CB9DD1, Scr_Wait, ScrField_Default_59CB9DD1
void BroLvl_kassrine_Wait_Default_59CB9DD1(X86Context& c) {
    Push(c, c.esi);  // 00531360 push esi
    Push(c, 0x41700000u);  // 00531361 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0053136B);  // 00531366 call 0x0011E4F0
    c.esi = R32(c.esp + 0xCu);  // 0053136B mov esi, [esp+0x0C]
    c.eax = c.esp;  // 0053136F mov eax, esp
    W32(c.eax, c.esi);  // 00531371 mov [eax], esi
    CallAt(c, 0x00129400, 0x00531378);  // 00531373 call 0x00129400
    Push(c, 0x40D80000u);  // 00531378 push 0x40D80000
    W32(c.eax, 0x7151174u);  // 0053137D mov dword ptr [eax], 0x7151174
    CallAt(c, 0x0011E4F0, 0x00531388);  // 00531383 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00531388 add esp, 0x04
    c.eax = c.esp;  // 0053138B mov eax, esp
    W32(c.eax, c.esi);  // 0053138D mov [eax], esi
    CallAt(c, 0x00129400, 0x00531394);  // 0053138F call 0x00129400
    c.esp = c.esp + 0x4u;  // 00531394 add esp, 0x04
    W32(c.eax, 0xE22512F1u);  // 00531397 mov dword ptr [eax], 0xE22512F1
    c.esi = Pop(c);  // 0053139D pop esi
    return Ret(c);  // 0053139E ret
}

// BroLvl_kassrine_EndOn_Wait_531F40 (00531F40): calls the script interface's Scr_EndOn, Scr_Wait, a tail jump to the script interface's Scr_QueueNotify (notify hashes 0x1884384B, 0x3F000000)
void BroLvl_kassrine_EndOn_Wait_531F40(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E04u);  // 00531F40 mov eax, [0x00921E04]
    ua = c.eax;
    Push(c, c.esi);  // 00531F47 push esi
    if (ua != 0) {  // 00531F48 jz 0x00531F4F
        c.eax = c.eax + 0x4u;  // 00531F4A add eax, 0x04
        goto loc_00531F51;  // 00531F4D jmp 0x00531F51
    }
    c.eax = 0u;  // 00531F4F xor eax, eax
loc_00531F51:
    c.eax = R32(c.eax);  // 00531F51 mov eax, [eax]
    Push(c, 0x1884384Bu);  // 00531F53 push 0x1884384B
    Push(c, c.eax);  // 00531F58 push eax
    CallAt(c, R32(0x922188u), 0x00531F5F);  // 00531F59 call [0x00922188]
    c.eax = R32(0x921E04u);  // 00531F5F mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x874u);  // 00531F64 mov ecx, [eax+0x874]
    c.esi = R32(c.esp + 0x14u);  // 00531F6A mov esi, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 00531F6E add esp, 0x08
    if (int32_t(c.ecx) >= int32_t(c.esi)) goto loc_00531F91;  // 00531F73 jnl 0x00531F91
loc_00531F75:
    Push(c, 0x3F000000u);  // 00531F75 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00531F7F);  // 00531F7A call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00531F7F mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x874u);  // 00531F84 mov ecx, [eax+0x874]
    c.esp = c.esp + 0x4u;  // 00531F8A add esp, 0x04
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_00531F75;  // 00531F8F jl 0x00531F75
loc_00531F91:
    c.esi = Pop(c);  // 00531F91 pop esi
    W32(c.esp + 0x8u, 0x1884384Bu);  // 00531F92 mov dword ptr [esp+0x08], 0x1884384B
    c.eax = R32(c.eax + 0x4u);  // 00531F9A mov eax, [eax+0x04]
    W32(c.esp + 0x4u, c.eax);  // 00531F9D mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 00531FA1 jmp [0x009221A4]
}

// BroLvl_kassrine_EndOnString_SetInt_7e8_death (00531FB0): calls Scr_EndOnString ("death"), Scr_EndOnString ("stop_pacifier"), the script interface's ScrActor_SetInt_7e8, the script interface's ScrSentient_SetInt_30, Scr_Wait
void BroLvl_kassrine_EndOnString_SetInt_7e8_death(X86Context& c) {
    Push(c, c.esi);  // 00531FB0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00531FB1 mov esi, [esp+0x08]
    Push(c, 0x831F60u);  // 00531FB5 push 0x831F60
    Push(c, c.ecx);  // 00531FBA push ecx
    c.eax = c.esp;  // 00531FBB mov eax, esp
    W32(c.eax, c.esi);  // 00531FBD mov [eax], esi
    CallAt(c, 0x0011D930, 0x00531FC4);  // 00531FBF call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00531FC4 add esp, 0x08
    Push(c, 0x80243Cu);  // 00531FC7 push 0x80243C
    Push(c, c.ecx);  // 00531FCC push ecx
    c.eax = c.esp;  // 00531FCD mov eax, esp
    W32(c.eax, c.esi);  // 00531FCF mov [eax], esi
    CallAt(c, 0x0011D930, 0x00531FD6);  // 00531FD1 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00531FD6 add esp, 0x08
    c.esp = c.esp;  // 00531FD9 lea esp, [esp]
loc_00531FE0:
    Push(c, 0x1u);  // 00531FE0 push 0x01
    Push(c, c.esi);  // 00531FE2 push esi
    CallAt(c, R32(0x922D14u), 0x00531FE9);  // 00531FE3 call [0x00922D14]
    Push(c, 0x1u);  // 00531FE9 push 0x01
    Push(c, c.esi);  // 00531FEB push esi
    CallAt(c, R32(0x922E0Cu), 0x00531FF2);  // 00531FEC call [0x00922E0C]
    Push(c, 0x3E4CCCCDu);  // 00531FF2 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00531FFC);  // 00531FF7 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00531FFC add esp, 0x14
    goto loc_00531FE0;  // 00531FFF jmp 0x00531FE0
}

// BroLvl_kassrine_Wait_Delete (005320F0): calls Scr_Wait (2 times), a tail jump to the script interface's GScr_Delete
void BroLvl_kassrine_Wait_Delete(X86Context& c) {
    Push(c, 0x3F800000u);  // 005320F0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005320FA);  // 005320F5 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 005320FA mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8C0u);  // 005320FF mov eax, [eax+0x8C0]
    c.esp = c.esp + 0x4u;  // 00532105 add esp, 0x04
    if (int32_t(c.eax) >= int32_t(0x3u)) goto loc_0053212E;  // 0053210B jnl 0x0053212E
    c.ecx = c.ecx;  // 0053210D lea ecx, [ecx]
loc_00532110:
    Push(c, 0x3F800000u);  // 00532110 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053211A);  // 00532115 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 0053211A mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8C0u);  // 00532120 mov eax, [ecx+0x8C0]
    c.esp = c.esp + 0x4u;  // 00532126 add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x3u)) goto loc_00532110;  // 0053212C jl 0x00532110
loc_0053212E:
    return Jump(c, R32(0x922540u));  // 0053212E jmp [0x00922540]
}

// BroLvl_kassrine_Wait_TriggerOff_532140 (00532140): calls Scr_Wait, BroScr_TriggerOff, Scr_Wait, BroScr_TriggerOn
void BroLvl_kassrine_Wait_TriggerOff_532140(X86Context& c) {
    Push(c, c.esi);  // 00532140 push esi
    Push(c, 0x3F800000u);  // 00532141 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053214B);  // 00532146 call 0x0011E4F0
    c.esi = R32(c.esp + 0xCu);  // 0053214B mov esi, [esp+0x0C]
    c.eax = c.esp;  // 0053214F mov eax, esp
    W32(c.eax, c.esi);  // 00532151 mov [eax], esi
    CallAt(c, 0x0019B830, 0x00532158);  // 00532153 call 0x0019B830
    c.eax = R32(0x921E04u);  // 00532158 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8C0u);  // 0053215D mov eax, [eax+0x8C0]
    c.esp = c.esp + 0x4u;  // 00532163 add esp, 0x04
    if (int32_t(c.eax) >= int32_t(0x4u)) goto loc_0053218E;  // 00532169 jnl 0x0053218E
    goto loc_00532170;  // 0053216B jmp 0x00532170
loc_00532170:
    Push(c, 0x3F800000u);  // 00532170 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053217A);  // 00532175 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 0053217A mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8C0u);  // 00532180 mov eax, [ecx+0x8C0]
    c.esp = c.esp + 0x4u;  // 00532186 add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x4u)) goto loc_00532170;  // 0053218C jl 0x00532170
loc_0053218E:
    Push(c, c.ecx);  // 0053218E push ecx
    c.eax = c.esp;  // 0053218F mov eax, esp
    W32(c.eax, c.esi);  // 00532191 mov [eax], esi
    CallAt(c, 0x0019B940, 0x00532198);  // 00532193 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 00532198 add esp, 0x04
    c.esi = Pop(c);  // 0053219B pop esi
    return Ret(c);  // 0053219C ret
}

// BroLvl_kassrine_Wait_ConnectPaths (005321E0): calls Scr_Wait, the script interface's GScr_ConnectPaths, BroScr_TriggerOff, a tail jump to the script interface's GScr_DisconnectPaths
void BroLvl_kassrine_Wait_ConnectPaths(X86Context& c) {
    Push(c, c.esi);  // 005321E0 push esi
    Push(c, 0x3F800000u);  // 005321E1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005321EB);  // 005321E6 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 005321EB mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x930u)));  // 005321F0 mov cl, byte ptr [eax+0x930]
    c.esp = c.esp + 0x4u;  // 005321F6 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 005321FB jz 0x00532216
        c.esi = R32(c.esp + 0x8u);  // 005321FD mov esi, [esp+0x08]
        Push(c, c.esi);  // 00532201 push esi
        CallAt(c, R32(0x922574u), 0x00532208);  // 00532202 call [0x00922574]
        c.eax = c.esp;  // 00532208 mov eax, esp
        W32(c.eax, c.esi);  // 0053220A mov [eax], esi
        CallAt(c, 0x0019B830, 0x00532211);  // 0053220C call 0x0019B830
        c.esp = c.esp + 0x4u;  // 00532211 add esp, 0x04
        c.esi = Pop(c);  // 00532214 pop esi
        return Ret(c);  // 00532215 ret
    }
    c.esi = Pop(c);  // 00532216 pop esi
    return Jump(c, R32(0x922570u));  // 00532217 jmp [0x00922570]
}

// BroLvl_kassrine_Wait_TriggerOn (005322A9): calls Scr_Wait, BroScr_TriggerOn, the script interface's GScr_DisconnectPaths
void BroLvl_kassrine_Wait_TriggerOn(X86Context& c) {
    c.esp = c.esp;  // 005322A9 lea esp, [esp]
loc_005322B0:
    Push(c, 0x40A00000u);  // 005322B0 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005322BA);  // 005322B5 call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 005322BA mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8C0u);  // 005322C0 mov eax, [edx+0x8C0]
    c.esp = c.esp + 0x4u;  // 005322C6 add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x6u)) goto loc_005322B0;  // 005322CC jl 0x005322B0
    Push(c, c.ecx);  // 005322CE push ecx
    c.eax = c.esp;  // 005322CF mov eax, esp
    W32(c.eax, c.esi);  // 005322D1 mov [eax], esi
    CallAt(c, 0x0019B940, 0x005322D8);  // 005322D3 call 0x0019B940
    Push(c, c.esi);  // 005322D8 push esi
    CallAt(c, R32(0x922570u), 0x005322DF);  // 005322D9 call [0x00922570]
    c.esp = c.esp + 0x8u;  // 005322DF add esp, 0x08
    c.esi = Pop(c);  // 005322E2 pop esi
    return Ret(c);  // 005322E3 ret
}

// BroLvl_kassrine_Wait_Delete_532390 (00532390): calls Scr_Wait, a tail jump to the script interface's GScr_Delete (2 times)
void BroLvl_kassrine_Wait_Delete_532390(X86Context& c) {
    Push(c, 0x3F800000u);  // 00532390 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053239A);  // 00532395 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0053239A mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x8C0u);  // 0053239F mov ecx, [eax+0x8C0]
    c.esp = c.esp + 0x4u;  // 005323A5 add esp, 0x04
    if (c.ecx == 0x1u) {  // 005323AB jnz 0x005323C7
        c.ecx = R32(c.eax + 0x89Cu);  // 005323AD mov ecx, [eax+0x89C]
        if (c.ecx == 0) {  // 005323B5 jnz 0x005323C1
            SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84Du)));  // 005323B7 mov cl, byte ptr [eax+0x84D]
            if ((c.ecx & 0xFF) == 0) goto loc_005323CD;  // 005323BF jz 0x005323CD
        }
        return Jump(c, R32(0x922540u));  // 005323C1 jmp [0x00922540]
    }
    return Jump(c, R32(0x922540u));  // 005323C7 jmp [0x00922540]
loc_005323CD:
    return Ret(c);  // 005323CD ret
}

// BroLvl_kassrine_EndOn_RandomIntRange (00532660): calls the script interface's Scr_EndOn, the script interface's Scr_RandomIntRange, Scr_Wait
void BroLvl_kassrine_EndOn_RandomIntRange(X86Context& c) {
    c.eax = R32(0x921E04u);  // 00532660 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00532667 jz 0x0053266E
        c.eax = c.eax + 0x4u;  // 00532669 add eax, 0x04
        goto loc_00532670;  // 0053266C jmp 0x00532670
    }
    c.eax = 0u;  // 0053266E xor eax, eax
loc_00532670:
    c.eax = R32(c.eax);  // 00532670 mov eax, [eax]
    Push(c, 0x6F5F7F2Au);  // 00532672 push 0x6F5F7F2A
    Push(c, c.eax);  // 00532677 push eax
    CallAt(c, R32(0x922188u), 0x0053267E);  // 00532678 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0053267E add esp, 0x08
loc_00532681:
    Push(c, 0xEu);  // 00532681 push 0x0E
    Push(c, 0x6u);  // 00532683 push 0x06
    CallAt(c, R32(0x922234u), 0x0053268B);  // 00532685 call [0x00922234]
    c.eax = c.eax + 0x6u;  // 0053268B add eax, 0x06
    c.esp = c.esp + 0x4u;  // 0053268E add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00532691 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00532695 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0053269F);  // 0053269A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0053269F add esp, 0x04
    goto loc_00532681;  // 005326A2 jmp 0x00532681
}

// BroLvl_kassrine_Wait_TriggerOff (00532C40): calls Scr_Wait, BroScr_TriggerOff, the script interface's GScr_ConnectPaths, Scr_Wait, BroScr_TriggerOn, the script interface's GScr_DisconnectPaths, Scr_Wait
void BroLvl_kassrine_Wait_TriggerOff(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00532C40 push esi
    Push(c, 0x3F800000u);  // 00532C41 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00532C4B);  // 00532C46 call 0x0011E4F0
    c.esi = R32(c.esp + 0xCu);  // 00532C4B mov esi, [esp+0x0C]
loc_00532C4F:
    c.eax = R32(0x921E04u);  // 00532C4F mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x928u)));  // 00532C54 mov cl, byte ptr [eax+0x928]
    c.esp = c.esp + 0x4u;  // 00532C5A add esp, 0x04
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 00532C5F push ecx
    c.eax = c.esp;  // 00532C60 mov eax, esp
    W32(c.eax, c.esi);  // 00532C62 mov [eax], esi
    if (ua != 0) {  // 00532C64 jz 0x00532C81
        CallAt(c, 0x0019B830, 0x00532C6B);  // 00532C66 call 0x0019B830
        Push(c, c.esi);  // 00532C6B push esi
        CallAt(c, R32(0x922574u), 0x00532C72);  // 00532C6C call [0x00922574]
        c.esp = c.esp + 0x8u;  // 00532C72 add esp, 0x08
        Push(c, 0x3F800000u);  // 00532C75 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x00532C7F);  // 00532C7A call 0x0011E4F0
        goto loc_00532C4F;  // 00532C7F jmp 0x00532C4F
    }
    CallAt(c, 0x0019B940, 0x00532C86);  // 00532C81 call 0x0019B940
    Push(c, c.esi);  // 00532C86 push esi
    CallAt(c, R32(0x922570u), 0x00532C8D);  // 00532C87 call [0x00922570]
    c.esp = c.esp + 0x8u;  // 00532C8D add esp, 0x08
    Push(c, 0x3F800000u);  // 00532C90 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00532C9A);  // 00532C95 call 0x0011E4F0
    goto loc_00532C4F;  // 00532C9A jmp 0x00532C4F
}

// BroLvl_kassrine_EndOn_ScrSentient_SetInt_30 (00532D70): calls the script interface's Scr_EndOn, the script interface's ScrSentient_SetInt_30, ScrField_mgturret, the script interface's Scr_ActorUseTurret, Scr_Wait
void BroLvl_kassrine_EndOn_ScrSentient_SetInt_30(X86Context& c) {
    c.eax = R32(0x921E04u);  // 00532D70 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x880u);  // 00532D75 mov eax, [eax+0x880]
    Push(c, c.esi);  // 00532D7B push esi
    Push(c, 0x6730AE8u);  // 00532D7C push 0x6730AE8
    Push(c, c.eax);  // 00532D81 push eax
    CallAt(c, R32(0x922188u), 0x00532D88);  // 00532D82 call [0x00922188]
    c.esi = R32(c.esp + 0x10u);  // 00532D88 mov esi, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 00532D8C add esp, 0x08
loc_00532D90:
    c.ecx = R32(0x921E04u);  // 00532D90 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x880u);  // 00532D96 mov edx, [ecx+0x880]
    Push(c, 0x1u);  // 00532D9C push 0x01
    Push(c, c.edx);  // 00532D9E push edx
    CallAt(c, R32(0x922E0Cu), 0x00532DA5);  // 00532D9F call [0x00922E0C]
    c.esp = c.esp + 0x4u;  // 00532DA5 add esp, 0x04
    c.eax = c.esp;  // 00532DA8 mov eax, esp
    W32(c.eax, c.esi);  // 00532DAA mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x00532DB1);  // 00532DAC call 0x0012D8B0
    c.eax = R32(c.eax);  // 00532DB1 mov eax, [eax]
    c.ecx = R32(0x921E04u);  // 00532DB3 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x880u);  // 00532DB9 mov edx, [ecx+0x880]
    Push(c, c.eax);  // 00532DBF push eax
    Push(c, c.edx);  // 00532DC0 push edx
    CallAt(c, R32(0x92272Cu), 0x00532DC7);  // 00532DC1 call [0x0092272C]
    Push(c, 0x3F000000u);  // 00532DC7 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00532DD1);  // 00532DCC call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 00532DD1 add esp, 0x10
    goto loc_00532D90;  // 00532DD4 jmp 0x00532D90
}

// BroLvl_kassrine_ScrWait_NotifyName_death (00534070): calls ScrWait_NotifyName ("death")
void BroLvl_kassrine_ScrWait_NotifyName_death(X86Context& c) {
    Push(c, c.ecx);  // 00534070 push ecx
    Push(c, 0x831F60u);  // 00534071 push 0x831F60
    Push(c, c.ecx);  // 00534076 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 00534077 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 0053407B mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0053407D mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 00534081 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00534088);  // 00534083 call 0x0011E750
    c.eax = R32(0x921E04u);  // 00534088 mov eax, [0x00921E04]
    W32(c.eax + 0x874u, R32(c.eax + 0x874u) + 1u);  // 0053408D inc [eax+0x874]
    c.eax = R32(0x921E04u);  // 00534093 mov eax, [0x00921E04]
    c.ecx = R32(c.esp + 0x14u);  // 00534098 mov ecx, [esp+0x14]
    W32(c.eax + c.ecx * 4 + 0x840u, R32(c.eax + c.ecx * 4 + 0x840u) + 1u);  // 0053409C inc [eax+ecx*4+0x840]
    c.esp = c.esp + 0xCu;  // 005340A3 add esp, 0x0C
    return Ret(c);  // 005340A6 ret
}

// BroLvl_kassrine_EndOn_WaitTill (00534290): calls the script interface's Scr_EndOn, Scr_WaitTill, the script interface's GScr_Delete
void BroLvl_kassrine_EndOn_WaitTill(X86Context& c) {
    Push(c, c.esi);  // 00534290 push esi
    c.esi = R32(c.esp + 0x8u);  // 00534291 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 00534295 push 0x6730AE8
    Push(c, c.esi);  // 0053429A push esi
    CallAt(c, R32(0x922188u), 0x005342A1);  // 0053429B call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005342A1 add esp, 0x08
    c.eax = 0xFFF28E4Au;  // 005342A4 mov eax, 0xFFF28E4A
    Push(c, c.eax);  // 005342A9 push eax
    Push(c, c.ecx);  // 005342AA push ecx
    c.eax = c.esp;  // 005342AB mov eax, esp
    W32(c.eax, c.esi);  // 005342AD mov [eax], esi
    CallAt(c, 0x0011E570, 0x005342B4);  // 005342AF call 0x0011E570
    Push(c, c.esi);  // 005342B4 push esi
    CallAt(c, R32(0x922540u), 0x005342BB);  // 005342B5 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 005342BB add esp, 0x0C
    c.esi = Pop(c);  // 005342BE pop esi
    return Ret(c);  // 005342BF ret
}

// BroLvl_kassrine_GetZoneAtPoint_IsZoneLoaded (00535990): calls the script interface's GScr_GetZoneAtPoint, the script interface's GScr_IsZoneLoaded, Scr_Wait, the script interface's GScr_GetZoneAtPoint, the script interface's GScr_IsZoneLoaded; sets to 1 the byte +0x920 of an object it holds (the level object for a notify)
void BroLvl_kassrine_GetZoneAtPoint_IsZoneLoaded(X86Context& c) {
    c.eax = R32(0x921E04u);  // 00535990 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x920u)));  // 00535995 mov cl, byte ptr [eax+0x920]
    if ((c.ecx & 0xFF) != 0) goto loc_005359E0;  // 0053599D jnz 0x005359E0
loc_005359A0:
    Push(c, 0x42A40000u);  // 005359A0 push 0x42A40000
    Push(c, 0xC588E000u);  // 005359A5 push 0xC588E000
    Push(c, 0xC592D000u);  // 005359AA push 0xC592D000
    CallAt(c, R32(0x92249Cu), 0x005359B5);  // 005359AF call [0x0092249C]
    Push(c, c.eax);  // 005359B5 push eax
    CallAt(c, R32(0x9224A0u), 0x005359BC);  // 005359B6 call [0x009224A0]
    c.esp = c.esp + 0x10u;  // 005359BC add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_005359E0;  // 005359C1 jz 0x005359E0
    Push(c, 0x3E4CCCCDu);  // 005359C3 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x005359CD);  // 005359C8 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 005359CD mov ecx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x920u)));  // 005359D3 mov al, byte ptr [ecx+0x920]
    c.esp = c.esp + 0x4u;  // 005359D9 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_005359A0;  // 005359DE jz 0x005359A0
loc_005359E0:
    Push(c, 0x42A40000u);  // 005359E0 push 0x42A40000
    Push(c, 0xC588E000u);  // 005359E5 push 0xC588E000
    Push(c, 0xC592D000u);  // 005359EA push 0xC592D000
    CallAt(c, R32(0x92249Cu), 0x005359F5);  // 005359EF call [0x0092249C]
    Push(c, c.eax);  // 005359F5 push eax
    CallAt(c, R32(0x9224A0u), 0x005359FC);  // 005359F6 call [0x009224A0]
    c.edx = R32(0x921E04u);  // 005359FC mov edx, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00535A02 add esp, 0x10
    W8(c.edx + 0x920u, uint8_t(0x1u));  // 00535A05 mov byte ptr [edx+0x920], 0x01
    return Ret(c);  // 00535A0C ret
}

// BroLvl_kassrine_WaitTill_ai_size (00535F50): calls Scr_WaitTill, ScrField_ai_size (2 times), the script interface's Scr_QueueNotify (notify hash 0xDDC0D6B6)
void BroLvl_kassrine_WaitTill_ai_size(X86Context& c) {
    Push(c, c.ecx);  // 00535F50 push ecx
    Push(c, c.esi);  // 00535F51 push esi
    c.eax = 0x6730AE8u;  // 00535F52 mov eax, 0x6730AE8
    Push(c, c.eax);  // 00535F57 push eax
    Push(c, c.ecx);  // 00535F58 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00535F59 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 00535F5D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00535F5F mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00535F63 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00535F6A);  // 00535F65 call 0x0011E570
    c.esi = R32(c.esp + 0x14u);  // 00535F6A mov esi, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00535F6E add esp, 0x04
    c.eax = c.esp;  // 00535F71 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00535F73 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00535F77 mov [eax], esi
    CallAt(c, 0x00196B20, 0x00535F7E);  // 00535F79 call 0x00196B20
    W32(c.eax, R32(c.eax) - 1u);  // 00535F7E dec [eax]
    c.eax = c.esp;  // 00535F80 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00535F82 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00535F86 mov [eax], esi
    CallAt(c, 0x00196B20, 0x00535F8D);  // 00535F88 call 0x00196B20
    c.ecx = R32(c.eax);  // 00535F8D mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00535F8F add esp, 0x04
    if (int32_t(c.ecx) <= 0) {  // 00535F94 jnle 0x00535FA5
        Push(c, 0xDDC0D6B6u);  // 00535F96 push 0xDDC0D6B6
        Push(c, c.esi);  // 00535F9B push esi
        CallAt(c, R32(0x9221A4u), 0x00535FA2);  // 00535F9C call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00535FA2 add esp, 0x08
    }
    c.esi = Pop(c);  // 00535FA5 pop esi
    c.ecx = Pop(c);  // 00535FA6 pop ecx
    return Ret(c);  // 00535FA7 ret
}

// BroLvl_kassrine_WaitTill_QueueNotify (00535FB0): calls Scr_WaitTill, the script interface's Scr_QueueNotify (notify hash 0xC5786C03); sets to 1 the byte +0x871 of an object it holds (the level object for a notify)
void BroLvl_kassrine_WaitTill_QueueNotify(X86Context& c) {
    c.eax = 0xE2A210CFu;  // 00535FB0 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00535FB5 push eax
    Push(c, c.ecx);  // 00535FB6 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00535FB7 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00535FBB mov eax, esp
    W32(c.eax, c.ecx);  // 00535FBD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00535FC4);  // 00535FBF call 0x0011E570
    c.eax = R32(0x921E04u);  // 00535FC4 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00535FC9 add esp, 0x08
    if (c.eax != 0) {  // 00535FCE jz 0x00535FD5
        c.eax = c.eax + 0x4u;  // 00535FD0 add eax, 0x04
        goto loc_00535FD7;  // 00535FD3 jmp 0x00535FD7
    }
    c.eax = 0u;  // 00535FD5 xor eax, eax
loc_00535FD7:
    c.edx = R32(c.eax);  // 00535FD7 mov edx, [eax]
    Push(c, 0xC5786C03u);  // 00535FD9 push 0xC5786C03
    Push(c, c.edx);  // 00535FDE push edx
    CallAt(c, R32(0x9221A4u), 0x00535FE5);  // 00535FDF call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00535FE5 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00535FEA add esp, 0x08
    W8(c.eax + 0x871u, uint8_t(0x1u));  // 00535FED mov byte ptr [eax+0x871], 0x01
    return Ret(c);  // 00535FF4 ret
}

// BroLvl_kassrine_EndOn_WaitTill_5364B0 (005364B0): calls the script interface's Scr_EndOn, Scr_WaitTill; sets to 1 the byte +0x870 of an object it holds (the level object for a notify)
void BroLvl_kassrine_EndOn_WaitTill_5364B0(X86Context& c) {
    c.eax = R32(0x921E04u);  // 005364B0 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 005364B7 jz 0x005364BE
        c.eax = c.eax + 0x4u;  // 005364B9 add eax, 0x04
        goto loc_005364C0;  // 005364BC jmp 0x005364C0
    }
    c.eax = 0u;  // 005364BE xor eax, eax
loc_005364C0:
    c.eax = R32(c.eax);  // 005364C0 mov eax, [eax]
    Push(c, 0xE73BBC6Fu);  // 005364C2 push 0xE73BBC6F
    Push(c, c.eax);  // 005364C7 push eax
    CallAt(c, R32(0x922188u), 0x005364CE);  // 005364C8 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005364CE add esp, 0x08
    c.eax = 0x59B4E0E5u;  // 005364D1 mov eax, 0x59B4E0E5
    Push(c, c.eax);  // 005364D6 push eax
    Push(c, c.ecx);  // 005364D7 push ecx
    c.ecx = R32(0x921E04u);  // 005364D8 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 005364DE mov edx, [ecx+0x860]
    c.eax = c.esp;  // 005364E4 mov eax, esp
    W32(c.eax, c.edx);  // 005364E6 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005364ED);  // 005364E8 call 0x0011E570
    c.eax = R32(0x921E04u);  // 005364ED mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 005364F2 add esp, 0x08
    W8(c.eax + 0x870u, uint8_t(0x1u));  // 005364F5 mov byte ptr [eax+0x870], 0x01
    return Ret(c);  // 005364FC ret
}

// BroLvl_kassrine_EndOn_Wait (00537BB0): calls the script interface's Scr_EndOn, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_kassrine_EndOn_Wait(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00537BB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00537BB6 push 0xFFFFFFFF
    Push(c, 0x349C4Au);  // 00537BB8 push 0x349C4A
    Push(c, c.eax);  // 00537BBD push eax
    W32(c.fs_base, c.esp);  // 00537BBE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00537BC5 push esi
    c.eax = R32(c.esp + 0x14u);  // 00537BC6 mov eax, [esp+0x14]
    Push(c, 0xAF503872u);  // 00537BCA push 0xAF503872
    Push(c, c.eax);  // 00537BCF push eax
    W32(c.esp + 0x14u, 0x0u);  // 00537BD0 mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922188u), 0x00537BDE);  // 00537BD8 call [0x00922188]
    c.esi = R32(c.esp + 0x24u);  // 00537BDE mov esi, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00537BE2 add esp, 0x08
loc_00537BE5:
    Push(c, c.esi);  // 00537BE5 push esi
    CallAt(c, 0x0011E4F0, 0x00537BEB);  // 00537BE6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00537BEB add esp, 0x04
    goto loc_00537BE5;  // 00537BEE jmp 0x00537BE5
}

// BroLvl_kassrine_WaitTillOutputEnt_ORAN_ScrThread_StartFunctor170 (0053B490): calls Scr_WaitTillOutputEnt_ORAN, ScrThread_StartFunctor170; threads of BroScr_DropHealth
void BroLvl_kassrine_WaitTillOutputEnt_ORAN_ScrThread_StartFunctor170(X86Context& c) {
    Push(c, c.ecx);  // 0053B490 push ecx
    c.edx = R32(c.esp + 0x8u);  // 0053B491 mov edx, [esp+0x08]
    c.ecx = c.esp;  // 0053B495 lea ecx, [esp]
    Push(c, c.ecx);  // 0053B498 push ecx
    c.eax = 0x262A34D8u;  // 0053B499 mov eax, 0x262A34D8
    Push(c, c.eax);  // 0053B49E push eax
    Push(c, c.ecx);  // 0053B49F push ecx
    c.eax = c.esp;  // 0053B4A0 mov eax, esp
    W32(c.esp + 0xCu, 0x0u);  // 0053B4A2 mov dword ptr [esp+0x0C], 0x00
    W32(c.eax, c.edx);  // 0053B4AA mov [eax], edx
    CallAt(c, 0x004B1590, 0x0053B4B1);  // 0053B4AC call 0x004B1590
    c.ecx = R32(c.esp + 0xCu);  // 0053B4B1 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 0053B4B5 add esp, 0x08
    c.eax = c.esp;  // 0053B4B8 mov eax, esp
    W32(c.eax, c.ecx);  // 0053B4BA mov [eax], ecx
    Push(c, 0x1E09E0u);  // 0053B4BC push 0x1E09E0
    c.eax = 0x6730AE8u;  // 0053B4C1 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0053B4C6 push eax
    Push(c, c.ecx);  // 0053B4C7 push ecx
    c.eax = c.esp;  // 0053B4C8 mov eax, esp
    Push(c, 0x0u);  // 0053B4CA push 0x00
    Push(c, 0x0u);  // 0053B4CC push 0x00
    Push(c, 0x0u);  // 0053B4CE push 0x00
    W32(c.eax, c.ecx);  // 0053B4D0 mov [eax], ecx
    CallAt(c, 0x0011A960, 0x0053B4D7);  // 0053B4D2 call 0x0011A960
    c.esp = c.esp + 0x20u;  // 0053B4D7 add esp, 0x20
    return Ret(c);  // 0053B4DA ret
}

// BroLvl_kassrine_StartThreadFunctor1_Wait (00540F20): calls Scr_StartThreadFunctor1, Scr_Wait, the script interface's Scr_QueueNotify (notify hash 0x83DB64C4)
void BroLvl_kassrine_StartThreadFunctor1_Wait(X86Context& c) {
    Push(c, c.esi);  // 00540F20 push esi
    c.esi = R32(c.esp + 0x8u);  // 00540F21 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 00540F25 push ecx
    c.eax = c.esp;  // 00540F26 mov eax, esp
    Push(c, 0x5344F0u);  // 00540F28 push 0x5344F0
    Push(c, 0x0u);  // 00540F2D push 0x00
    Push(c, 0x0u);  // 00540F2F push 0x00
    Push(c, 0x0u);  // 00540F31 push 0x00
    Push(c, 0x0u);  // 00540F33 push 0x00
    W32(c.eax, c.esi);  // 00540F35 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00540F3C);  // 00540F37 call 0x0011A910
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x24u)));  // 00540F3C cvtsi2ss xmm0, [esp+0x24]
    c.esp = c.esp + 0x14u;  // 00540F42 add esp, 0x14
    W32(c.esp, c.xmm[0].u[0]);  // 00540F45 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00540F4F);  // 00540F4A call 0x0011E4F0
    Push(c, 0x83DB64C4u);  // 00540F4F push 0x83DB64C4
    Push(c, c.esi);  // 00540F54 push esi
    CallAt(c, R32(0x9221A4u), 0x00540F5B);  // 00540F55 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 00540F5B add esp, 0x0C
    c.esi = Pop(c);  // 00540F5E pop esi
    return Ret(c);  // 00540F5F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00531310) { decomp::BroLvl_kassrine_WaitTillArgs(ctx); }
DECOMP_FUNC(00531360) { decomp::BroLvl_kassrine_Wait_Default_59CB9DD1(ctx); }
DECOMP_FUNC(00531F40) { decomp::BroLvl_kassrine_EndOn_Wait_531F40(ctx); }
DECOMP_FUNC(00531FB0) { decomp::BroLvl_kassrine_EndOnString_SetInt_7e8_death(ctx); }
DECOMP_FUNC(005320F0) { decomp::BroLvl_kassrine_Wait_Delete(ctx); }
DECOMP_FUNC(00532140) { decomp::BroLvl_kassrine_Wait_TriggerOff_532140(ctx); }
DECOMP_FUNC(005321E0) { decomp::BroLvl_kassrine_Wait_ConnectPaths(ctx); }
DECOMP_FUNC(005322A9) { decomp::BroLvl_kassrine_Wait_TriggerOn(ctx); }
DECOMP_FUNC(00532390) { decomp::BroLvl_kassrine_Wait_Delete_532390(ctx); }
DECOMP_FUNC(00532660) { decomp::BroLvl_kassrine_EndOn_RandomIntRange(ctx); }
DECOMP_FUNC(00532C40) { decomp::BroLvl_kassrine_Wait_TriggerOff(ctx); }
DECOMP_FUNC(00532D70) { decomp::BroLvl_kassrine_EndOn_ScrSentient_SetInt_30(ctx); }
DECOMP_FUNC(00534070) { decomp::BroLvl_kassrine_ScrWait_NotifyName_death(ctx); }
DECOMP_FUNC(00534290) { decomp::BroLvl_kassrine_EndOn_WaitTill(ctx); }
DECOMP_FUNC(00535990) { decomp::BroLvl_kassrine_GetZoneAtPoint_IsZoneLoaded(ctx); }
DECOMP_FUNC(00535F50) { decomp::BroLvl_kassrine_WaitTill_ai_size(ctx); }
DECOMP_FUNC(00535FB0) { decomp::BroLvl_kassrine_WaitTill_QueueNotify(ctx); }
DECOMP_FUNC(005364B0) { decomp::BroLvl_kassrine_EndOn_WaitTill_5364B0(ctx); }
DECOMP_FUNC(00537BB0) { decomp::BroLvl_kassrine_EndOn_Wait(ctx); }
DECOMP_FUNC(0053B490) { decomp::BroLvl_kassrine_WaitTillOutputEnt_ORAN_ScrThread_StartFunctor170(ctx); }
DECOMP_FUNC(00540F20) { decomp::BroLvl_kassrine_StartThreadFunctor1_Wait(ctx); }
