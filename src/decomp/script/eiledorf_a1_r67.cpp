// script / EILEDORF mission section, agent 1 round 67: eiledorf functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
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

// BroLvl_eiledorf_NotifyFEF5FC68 (0073E1B0): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x60CF69FF) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x0073E1B0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_eiledorf_NotifyFEF5FC68(X86Context& c) {
    c.eax = R32(0x922030u);  // 0073E1B0 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0073E1B7 jz 0x0073E1BE
        c.eax = c.eax + 0x4u;  // 0073E1B9 add eax, 0x04
        goto loc_0073E1C0;  // 0073E1BC jmp 0x0073E1C0
    }
    c.eax = 0u;  // 0073E1BE xor eax, eax
loc_0073E1C0:
    c.eax = R32(c.eax);  // 0073E1C0 mov eax, [eax]
    W32(c.esp + 0x8u, 0x60CF69FFu);  // 0073E1C2 mov dword ptr [esp+0x08], 0x60CF69FF
    W32(c.esp + 0x4u, c.eax);  // 0073E1CA mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 0073E1CE jmp [0x009221A4]
}

// Bro_omaha_depot__StaircaseGuyLowDeath_EILEDORF (0073F5D0): calls Scr_HashName ("omaha_depot::StaircaseGuyLowDeath"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (2 times) (notify hash 0xA6158348) (the same code as Bro_omaha_depot__StaircaseGuyLowDeath, 0x00698850, of OMAHEACH) (the same code as Bro_omaha_depot__StaircaseGuyLowDeath_OMAHEACH, 0x0073F5D0, of OMAHEACH) (the same code as Bro_omaha_depot__StaircaseGuyLowDeath_OMAHEACH, 0x006988B0, of OMAHEACH)
void Bro_omaha_depot__StaircaseGuyLowDeath_EILEDORF(X86Context& c) {
    Push(c, c.ecx);  // 0073F5D0 push ecx
    c.eax = c.esp;  // 0073F5D1 lea eax, [esp]
    Push(c, 0x81E29Cu);  // 0073F5D4 push 0x81E29C
    Push(c, c.eax);  // 0073F5D9 push eax
    CallAt(c, 0x0011D890, 0x0073F5DF);  // 0073F5DA call 0x0011D890
    c.eax = R32(c.eax);  // 0073F5DF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0073F5E1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0073F5E5 push eax
    Push(c, 0xE2A210CFu);  // 0073F5E6 push 0xE2A210CF
    Push(c, c.ecx);  // 0073F5EB push ecx
    CallAt(c, R32(0x9221C0u), 0x0073F5F2);  // 0073F5EC call [0x009221C0]
    c.eax = R32(0x922030u);  // 0073F5F2 mov eax, [0x00922030]
    c.esp = c.esp + 0x14u;  // 0073F5F7 add esp, 0x14
    if (c.eax != 0) {  // 0073F5FC jz 0x0073F614
        c.edx = R32(c.eax + 0x4u);  // 0073F5FE mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 0073F601 add eax, 0x04
        Push(c, 0xA6158348u);  // 0073F604 push 0xA6158348
        Push(c, c.edx);  // 0073F609 push edx
        CallAt(c, R32(0x9221A4u), 0x0073F610);  // 0073F60A call [0x009221A4]
        c.esp = c.esp + 0xCu;  // 0073F610 add esp, 0x0C
        return Ret(c);  // 0073F613 ret
    }
    c.eax = 0u;  // 0073F614 xor eax, eax
    c.edx = R32(c.eax);  // 0073F616 mov edx, [eax]
    Push(c, 0xA6158348u);  // 0073F618 push 0xA6158348
    Push(c, c.edx);  // 0073F61D push edx
    CallAt(c, R32(0x9221A4u), 0x0073F624);  // 0073F61E call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0073F624 add esp, 0x0C
    return Ret(c);  // 0073F627 ret
}

// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_EILEDORF (00742EF0): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, 0x004ED000, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_EILEDORF(X86Context& c) {
    if (c.ecx != 0x48873823u) {  // 00742EF6 jz 0x00742EFB
        c.eax = 0u;  // 00742EF8 xor eax, eax
        return Ret(c);  // 00742EFA ret
    }
    if (c.eax != 0) {  // 00742EFD jz 0x00742F0D
        c.ecx = R32(0x8CC350u);  // 00742EFF mov ecx, [0x008CC350]
        W32(c.eax, c.ecx);  // 00742F05 mov [eax], ecx
        c.eax = R32(0x8CC350u);  // 00742F07 mov eax, [0x008CC350]
        return Ret(c);  // 00742F0C ret
    }
    W32(0x8CC350u, c.edx);  // 00742F0D mov [0x008CC350], edx
    c.eax = c.edx;  // 00742F13 mov eax, edx
    return Ret(c);  // 00742F15 ret
}

// LevelScript_kasserine_pass_AnimHandles_eiledorf_walk_drones (00742F20): (key in ecx, out* in eax, value in edx) the kasspass_walk_drones anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_walk_drones, 0x004ECF40, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_eiledorf_walk_drones(X86Context& c) {
    if (c.ecx <= 0x669AC74Au) {  // 00742F26 jnbe 0x00742F8B
        if (c.ecx != 0x669AC74Au) {  // 00742F28 jz 0x00742F70
            if (c.ecx != 0x38B194u) {  // 00742F30 jz 0x00742F55
                if (c.ecx != 0x497F4344u) goto loc_00742F9B;  // 00742F38 jnz 0x00742F9B
                if (c.eax != 0) {  // 00742F3C jz 0x00742F4C
                    c.ecx = R32(0x8CC35Cu);  // 00742F3E mov ecx, [0x008CC35C]
                    W32(c.eax, c.ecx);  // 00742F44 mov [eax], ecx
                    c.eax = R32(0x8CC35Cu);  // 00742F46 mov eax, [0x008CC35C]
                    return Ret(c);  // 00742F4B ret
                }
                W32(0x8CC35Cu, c.edx);  // 00742F4C mov [0x008CC35C], edx
                c.eax = c.edx;  // 00742F52 mov eax, edx
                return Ret(c);  // 00742F54 ret
            }
            if (c.eax != 0) {  // 00742F57 jz 0x00742F67
                c.edx = R32(0x8CC38Cu);  // 00742F59 mov edx, [0x008CC38C]
                W32(c.eax, c.edx);  // 00742F5F mov [eax], edx
                c.eax = R32(0x8CC38Cu);  // 00742F61 mov eax, [0x008CC38C]
                return Ret(c);  // 00742F66 ret
            }
            W32(0x8CC38Cu, c.edx);  // 00742F67 mov [0x008CC38C], edx
            c.eax = c.edx;  // 00742F6D mov eax, edx
            return Ret(c);  // 00742F6F ret
        }
        if (c.eax != 0) {  // 00742F72 jz 0x00742F82
            c.ecx = R32(0x8CC380u);  // 00742F74 mov ecx, [0x008CC380]
            W32(c.eax, c.ecx);  // 00742F7A mov [eax], ecx
            c.eax = R32(0x8CC380u);  // 00742F7C mov eax, [0x008CC380]
            return Ret(c);  // 00742F81 ret
        }
        W32(0x8CC380u, c.edx);  // 00742F82 mov [0x008CC380], edx
        c.eax = c.edx;  // 00742F88 mov eax, edx
        return Ret(c);  // 00742F8A ret
    }
    if (c.ecx == 0xB78DA9E2u) goto loc_00742FB9;  // 00742F91 jz 0x00742FB9
    if (c.ecx == 0xE34B069Fu) goto loc_00742F9E;  // 00742F99 jz 0x00742F9E
loc_00742F9B:
    c.eax = 0u;  // 00742F9B xor eax, eax
    return Ret(c);  // 00742F9D ret
loc_00742F9E:
    if (c.eax != 0) {  // 00742FA0 jz 0x00742FB0
        c.edx = R32(0x8CC374u);  // 00742FA2 mov edx, [0x008CC374]
        W32(c.eax, c.edx);  // 00742FA8 mov [eax], edx
        c.eax = R32(0x8CC374u);  // 00742FAA mov eax, [0x008CC374]
        return Ret(c);  // 00742FAF ret
    }
    W32(0x8CC374u, c.edx);  // 00742FB0 mov [0x008CC374], edx
    c.eax = c.edx;  // 00742FB6 mov eax, edx
    return Ret(c);  // 00742FB8 ret
loc_00742FB9:
    if (c.eax != 0) {  // 00742FBB jz 0x00742FCB
        c.ecx = R32(0x8CC368u);  // 00742FBD mov ecx, [0x008CC368]
        W32(c.eax, c.ecx);  // 00742FC3 mov [eax], ecx
        c.eax = R32(0x8CC368u);  // 00742FC5 mov eax, [0x008CC368]
        return Ret(c);  // 00742FCA ret
    }
    W32(0x8CC368u, c.edx);  // 00742FCB mov [0x008CC368], edx
    c.eax = c.edx;  // 00742FD1 mov eax, edx
    return Ret(c);  // 00742FD3 ret
}

// BroLvl_eiledorf_AnimCallByNames (00743170): (a, b) both names hashed (Scr_HashName) and passed with 0 to BroLvl_prologue_AnimCallByType; the result made a mask (-1 when it is not 0) and anded with the first hash (the same code as BroLvl_prologue_AnimCallByNames, 0x0041BA00, of PROLOGUE)
void BroLvl_eiledorf_AnimCallByNames(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00743170 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 00743173 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 00743177 push esi
    Push(c, c.eax);  // 00743178 push eax
    c.ecx = c.esp + 0xCu;  // 00743179 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0074317D push ecx
    W32(c.esp + 0xCu, 0x0u);  // 0074317E mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D890, 0x0074318B);  // 00743186 call 0x0011D890
    c.edx = R32(c.esp + 0x1Cu);  // 0074318B mov edx, [esp+0x1C]
    c.esi = R32(c.eax);  // 0074318F mov esi, [eax]
    Push(c, c.edx);  // 00743191 push edx
    c.eax = c.esp + 0x14u;  // 00743192 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00743196 push eax
    CallAt(c, 0x0011D890, 0x0074319C);  // 00743197 call 0x0011D890
    c.eax = R32(c.eax);  // 0074319C mov eax, [eax]
    Push(c, 0x0u);  // 0074319E push 0x00
    c.ecx = c.esp + 0x18u;  // 007431A0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007431A4 push ecx
    Push(c, c.eax);  // 007431A5 push eax
    Push(c, c.esi);  // 007431A6 push esi
    CallAt(c, 0x00742FE0, 0x007431AC);  // 007431A7 call 0x00742FE0
    c.ecx = R32(c.esp + 0x24u);  // 007431AC mov ecx, [esp+0x24]
    c.esp = c.esp + 0x20u;  // 007431B0 add esp, 0x20
    c.eax = 0u - c.eax;  // 007431B3 neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 007431B5 sbb eax, eax (the carry of the neg: the value was not 0)
    c.eax = c.eax & c.ecx;  // 007431B7 and eax, ecx
    c.esi = Pop(c);  // 007431B9 pop esi
    c.esp = c.esp + 0x8u;  // 007431BA add esp, 0x08
    return Ret(c);  // 007431BD ret
}

// BroLvl_eiledorf_ThreadImport7439A0 (007439A0): a piece of BroLvl_kasserine_pass_Event7ConvoyVehicles (+0x6F0); a thread import; calls Scr_AddThreadImport (the same code as BroLvl_kasspass_ThreadImport526000, 0x00526000, of KASSPASS)
void BroLvl_eiledorf_ThreadImport7439A0(X86Context& c) {
    c.eax = R32(0x922030u);  // 007439A0 mov eax, [0x00922030]
    if (c.eax != 0) {  // 007439A7 jz 0x007439AE
        c.ecx = c.eax + 0x4u;  // 007439A9 lea ecx, [eax+0x04]
        goto loc_007439B0;  // 007439AC jmp 0x007439B0
    }
    c.ecx = 0u;  // 007439AE xor ecx, ecx
loc_007439B0:
    Push(c, c.ecx);  // 007439B0 push ecx
    c.ecx = R32(c.ecx);  // 007439B1 mov ecx, [ecx]
    c.eax = c.esp;  // 007439B3 mov eax, esp
    Push(c, 0x73FCF0u);  // 007439B5 push 0x73FCF0
    Push(c, 0x0u);  // 007439BA push 0x00
    Push(c, 0x0u);  // 007439BC push 0x00
    Push(c, 0x0u);  // 007439BE push 0x00
    Push(c, 0x0u);  // 007439C0 push 0x00
    W32(c.eax, c.ecx);  // 007439C2 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x007439C9);  // 007439C4 call 0x0011A910
    c.eax = R32(0x922030u);  // 007439C9 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 007439CE add esp, 0x18
    if (c.eax != 0) {  // 007439D3 jz 0x007439DA
        c.ecx = c.eax + 0x4u;  // 007439D5 lea ecx, [eax+0x04]
        goto loc_007439DC;  // 007439D8 jmp 0x007439DC
    }
    c.ecx = 0u;  // 007439DA xor ecx, ecx
loc_007439DC:
    c.edx = R32(c.ecx);  // 007439DC mov edx, [ecx]
    Push(c, c.ecx);  // 007439DE push ecx
    c.eax = c.esp;  // 007439DF mov eax, esp
    Push(c, 0x7401F0u);  // 007439E1 push 0x7401F0
    Push(c, 0x0u);  // 007439E6 push 0x00
    Push(c, 0x0u);  // 007439E8 push 0x00
    Push(c, 0x0u);  // 007439EA push 0x00
    Push(c, 0x0u);  // 007439EC push 0x00
    W32(c.eax, c.edx);  // 007439EE mov [eax], edx
    CallAt(c, 0x0011A910, 0x007439F5);  // 007439F0 call 0x0011A910
    c.eax = R32(0x922030u);  // 007439F5 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 007439FA add esp, 0x18
    if (c.eax != 0) {  // 007439FF jz 0x00743A06
        c.eax = c.eax + 0x4u;  // 00743A01 add eax, 0x04
        goto loc_00743A08;  // 00743A04 jmp 0x00743A08
    }
    c.eax = 0u;  // 00743A06 xor eax, eax
loc_00743A08:
    c.eax = R32(c.eax);  // 00743A08 mov eax, [eax]
    Push(c, c.ecx);  // 00743A0A push ecx
    c.ecx = c.esp;  // 00743A0B mov ecx, esp
    Push(c, 0x740270u);  // 00743A0D push 0x740270
    Push(c, 0x0u);  // 00743A12 push 0x00
    Push(c, 0x0u);  // 00743A14 push 0x00
    Push(c, 0x0u);  // 00743A16 push 0x00
    Push(c, 0x0u);  // 00743A18 push 0x00
    W32(c.ecx, c.eax);  // 00743A1A mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00743A21);  // 00743A1C call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00743A21 add esp, 0x18
    return Ret(c);  // 00743A24 ret
}

// BroLvl_eiledorf_RunWithOneEntryArray (00748580): a one-entry array made (DynArray_Resize) holding the argument, copied (PtrVector_Assign_PROLOGUE_45C270) and passed to Array_SetFlag1, then freed; in an SEH frame (the same code as BroLvl_oran_RunWithOneEntryArray, 0x00473870, of ORAN)
void BroLvl_eiledorf_RunWithOneEntryArray(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00748580 push 0xFFFFFFFF
    Push(c, 0x36628Au);  // 00748582 push 0x36628A
    c.eax = R32(c.fs_base);  // 00748587 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074858D push eax
    W32(c.fs_base, c.esp);  // 0074858E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00748595 sub esp, 0x0C
    Push(c, c.esi);  // 00748598 push esi
    c.esi = 0u;  // 00748599 xor esi, esi
    Push(c, c.edi);  // 0074859B push edi
    W32(c.esp + 0x8u, c.esi);  // 0074859C mov [esp+0x08], esi
    W32(c.esp + 0xCu, c.esi);  // 007485A0 mov [esp+0x0C], esi
    W32(c.esp + 0x10u, c.esi);  // 007485A4 mov [esp+0x10], esi
    Push(c, 0x4u);  // 007485A8 push 0x04
    Push(c, 0x1u);  // 007485AA push 0x01
    c.ecx = c.esp + 0x10u;  // 007485AC lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 007485B0 mov [esp+0x24], esi
    CallAt(c, 0x00015A90, 0x007485B9);  // 007485B4 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 007485B9 mov eax, [esp+0x24]
    c.edi = R32(c.esp + 0x8u);  // 007485BD mov edi, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 007485C1 sub esp, 0x0C
    c.ecx = c.esp;  // 007485C4 mov ecx, esp
    W32(c.edi, c.eax);  // 007485C6 mov [edi], eax
    c.edx = c.esp + 0x14u;  // 007485C8 lea edx, [esp+0x14]
    W32(c.esp + 0x30u, c.esp);  // 007485CC mov [esp+0x30], esp
    Push(c, c.edx);  // 007485D0 push edx
    W32(c.ecx, c.esi);  // 007485D1 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 007485D3 mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 007485D6 mov [ecx+0x08], esi
    CallAt(c, 0x0045C270, 0x007485DE);  // 007485D9 call 0x0045C270
    CallAt(c, 0x00135590, 0x007485E3);  // 007485DE call 0x00135590
    Push(c, c.edi);  // 007485E3 push edi
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 007485E4 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x007485F1);  // 007485EC call 0x002F5E10
    c.ecx = R32(c.esp + 0x24u);  // 007485F1 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 007485F5 add esp, 0x10
    c.edi = Pop(c);  // 007485F8 pop edi
    W32(c.fs_base, c.ecx);  // 007485F9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00748600 pop esi
    c.esp = c.esp + 0x18u;  // 00748601 add esp, 0x18
    return Ret(c);  // 00748604 ret
}

// BroLvl_eiledorf_RunWithOneEntryArray_748610 (00748610): a one-entry array made (DynArray_Resize) holding the argument, copied (PtrVector_Assign_PROLOGUE_45C270) and passed to Array_SetFlag1, then freed; in an SEH frame (the same code as BroLvl_oran_RunWithOneEntryArray, 0x00473870, of ORAN)
void BroLvl_eiledorf_RunWithOneEntryArray_748610(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00748610 push 0xFFFFFFFF
    Push(c, 0x36629Cu);  // 00748612 push 0x36629C
    c.eax = R32(c.fs_base);  // 00748617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074861D push eax
    W32(c.fs_base, c.esp);  // 0074861E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00748625 sub esp, 0x0C
    Push(c, c.esi);  // 00748628 push esi
    c.esi = 0u;  // 00748629 xor esi, esi
    Push(c, c.edi);  // 0074862B push edi
    W32(c.esp + 0x8u, c.esi);  // 0074862C mov [esp+0x08], esi
    W32(c.esp + 0xCu, c.esi);  // 00748630 mov [esp+0x0C], esi
    W32(c.esp + 0x10u, c.esi);  // 00748634 mov [esp+0x10], esi
    Push(c, 0x4u);  // 00748638 push 0x04
    Push(c, 0x1u);  // 0074863A push 0x01
    c.ecx = c.esp + 0x10u;  // 0074863C lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 00748640 mov [esp+0x24], esi
    CallAt(c, 0x00015A90, 0x00748649);  // 00748644 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00748649 mov eax, [esp+0x24]
    c.edi = R32(c.esp + 0x8u);  // 0074864D mov edi, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 00748651 sub esp, 0x0C
    c.ecx = c.esp;  // 00748654 mov ecx, esp
    W32(c.edi, c.eax);  // 00748656 mov [edi], eax
    c.edx = c.esp + 0x14u;  // 00748658 lea edx, [esp+0x14]
    W32(c.esp + 0x30u, c.esp);  // 0074865C mov [esp+0x30], esp
    Push(c, c.edx);  // 00748660 push edx
    W32(c.ecx, c.esi);  // 00748661 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 00748663 mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 00748666 mov [ecx+0x08], esi
    CallAt(c, 0x0045C270, 0x0074866E);  // 00748669 call 0x0045C270
    CallAt(c, 0x001354F0, 0x00748673);  // 0074866E call 0x001354F0
    Push(c, c.edi);  // 00748673 push edi
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00748674 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x00748681);  // 0074867C call 0x002F5E10
    c.ecx = R32(c.esp + 0x24u);  // 00748681 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 00748685 add esp, 0x10
    c.edi = Pop(c);  // 00748688 pop edi
    W32(c.fs_base, c.ecx);  // 00748689 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00748690 pop esi
    c.esp = c.esp + 0x18u;  // 00748691 add esp, 0x18
    return Ret(c);  // 00748694 ret
}

// BroLvl_eiledorf_Event3MgHideTrigger (00749040): the event3_mg_hidetrigger entities read (Scr_GetArgStrings) and a thread started on each (0x922928, 0x92216C) (the same code as BroLvl_prologue_Event3MgHideTrigger, 0x0042D1A0, of PROLOGUE)
void BroLvl_eiledorf_Event3MgHideTrigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00749040 push 0xFFFFFFFF
    Push(c, 0x36637Cu);  // 00749042 push 0x36637C
    c.eax = R32(c.fs_base);  // 00749047 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074904D push eax
    W32(c.fs_base, c.esp);  // 0074904E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00749055 sub esp, 0x10
    Push(c, c.ebx);  // 00749058 push ebx
    c.ebx = 0u;  // 00749059 xor ebx, ebx
    Push(c, c.esi);  // 0074905B push esi
    W32(c.esp + 0xCu, c.ebx);  // 0074905C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00749060 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00749064 mov [esp+0x14], ebx
    Push(c, 0x81EE14u);  // 00749068 push 0x81EE14
    c.ecx = c.esp + 0xCu;  // 0074906D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 00749071 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0074907A);  // 00749075 call 0x0011EB50
    Push(c, c.ebx);  // 0074907A push ebx
    c.ecx = c.esp + 0x10u;  // 0074907B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0074907F push ecx
    c.eax = 0xD786B4Cu;  // 00749080 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00749085 push eax
    c.edx = c.esp + 0x14u;  // 00749086 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0074908A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0074908B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x00749095);  // 00749090 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00749095 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00749098 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0074909C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x007490A5);  // 007490A0 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 007490A5 mov ecx, [esp+0x14]
    c.eax = 0u;  // 007490A9 xor eax, eax
    c.esi = 0u;  // 007490AB xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 007490AF setnle al
    if (c.eax == c.ebx) goto loc_00749121;  // 007490B4 jz 0x00749121
    Push(c, c.edi);  // 007490B6 push edi
loc_007490B7:
    if (c.esi < c.ecx) {  // 007490B9 jnb 0x007490C4
        c.eax = R32(c.esp + 0x10u);  // 007490BB mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 007490BF lea eax, [eax+esi*4]
        goto loc_007490DC;  // 007490C2 jmp 0x007490DC
    }
    c.eax = c.esi + 0x1u;  // 007490C4 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 007490C7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 007490CA push ecx
    Push(c, c.eax);  // 007490CB push eax
    c.ecx = c.esp + 0x18u;  // 007490CC lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x007490D5);  // 007490D0 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 007490D5 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 007490D9 lea eax, [edx+esi*4]
loc_007490DC:
    c.edi = R32(c.eax);  // 007490DC mov edi, [eax]
    Push(c, 0xCu);  // 007490DE push 0x0C
    CallAt(c, R32(0x922928u), 0x007490E6);  // 007490E0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007490E6 add esp, 0x04
    if (c.eax != c.ebx) {  // 007490EB jz 0x007490FF
        W32(c.eax, 0x7F5BA0u);  // 007490ED mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x748BC0u);  // 007490F3 mov dword ptr [eax+0x04], 0x748BC0
        W32(c.eax + 0x8u, c.edi);  // 007490FA mov [eax+0x08], edi
        goto loc_00749101;  // 007490FD jmp 0x00749101
    }
    c.eax = 0u;  // 007490FF xor eax, eax
loc_00749101:
    Push(c, c.ebx);  // 00749101 push ebx
    Push(c, c.eax);  // 00749102 push eax
    Push(c, c.edi);  // 00749103 push edi
    Push(c, c.ebx);  // 00749104 push ebx
    Push(c, c.ebx);  // 00749105 push ebx
    Push(c, c.ebx);  // 00749106 push ebx
    CallAt(c, R32(0x92216Cu), 0x0074910D);  // 00749107 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 0074910D mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00749111 add esp, 0x18
    c.esi = c.esi + 1u;  // 00749114 inc esi
    c.eax = 0u;  // 00749115 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00749119 setl al
    if (c.eax != c.ebx) goto loc_007490B7;  // 0074911E jnz 0x007490B7
    c.edi = Pop(c);  // 00749120 pop edi
loc_00749121:
    c.eax = R32(c.esp + 0xCu);  // 00749121 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 00749125 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00749128 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00749130 pop ebx
    if (ua != ub) {  // 00749131 jz 0x0074913C
        Push(c, c.eax);  // 00749133 push eax
        CallAt(c, 0x002F5E10, 0x00749139);  // 00749134 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00749139 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0074913C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00749140 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00749147 add esp, 0x1C
    return Ret(c);  // 0074914A ret
}

// BroLvl_eiledorf_AxisDamageAll (00749480): calls the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_AxisDamageAll, 0x00620660, of PIANLUPO) (the same code as BroLvl_eiledorf_AxisDamageAll, 0x00749480, of EILEDORF) (the same code as BroLvl_eiledorf_AxisDamageAll, 0x00749480, of EILEDORF)
void BroLvl_eiledorf_AxisDamageAll(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00749480 push 0xFFFFFFFF
    Push(c, 0x3663DAu);  // 00749482 push 0x3663DA
    c.eax = R32(c.fs_base);  // 00749487 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074948D push eax
    W32(c.fs_base, c.esp);  // 0074948E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00749495 sub esp, 0x28
    Push(c, c.ebx);  // 00749498 push ebx
    c.ebx = 0u;  // 00749499 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 0074949B mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0074949F mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 007494A3 mov [esp+0x10], ebx
    Push(c, 0x83208Cu);  // 007494A7 push 0x83208C
    c.ecx = c.esp + 0x8u;  // 007494AC lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, c.ebx);  // 007494B0 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x007494B9);  // 007494B4 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 007494B9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 007494BD push eax
    c.ecx = c.esp + 0xCu;  // 007494BE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007494C2 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 007494C3 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9223D0u), 0x007494CE);  // 007494C8 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 007494CE add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 007494D1 lea ecx, [esp+0x04]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 007494D5 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x007494DE);  // 007494D9 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 007494DE mov ecx, [esp+0x10]
    c.eax = 0u;  // 007494E2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 007494E6 setnle al
    if (c.eax == c.ebx) goto loc_007495E3;  // 007494EB jz 0x007495E3
    Push(c, c.ebp);  // 007494F1 push ebp
    Push(c, c.esi);  // 007494F2 push esi
    Push(c, c.edi);  // 007494F3 push edi
    c.edi = 0u;  // 007494F4 xor edi, edi
    c.esi = 0x1u;  // 007494F6 mov esi, 0x01
    goto loc_00749500;  // 007494FB jmp 0x00749500
loc_00749500:
    c.ebp = c.esi - 0x1u;  // 00749500 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00749505 jnb 0x00749510
        c.edx = R32(c.esp + 0x14u);  // 00749507 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0074950B lea eax, [edi+edx*1]
        goto loc_00749525;  // 0074950E jmp 0x00749525
    }
    c.eax = c.esi + 0x3u;  // 00749510 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00749513 push eax
    Push(c, c.esi);  // 00749514 push esi
    c.ecx = c.esp + 0x1Cu;  // 00749515 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0074951E);  // 00749519 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0074951E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00749522 lea eax, [edi+ecx*1]
loc_00749525:
    c.edx = R32(c.eax);  // 00749525 mov edx, [eax]
    Push(c, c.edx);  // 00749527 push edx
    c.eax = c.esp + 0x30u;  // 00749528 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0074952C push eax
    CallAt(c, R32(0x922B20u), 0x00749533);  // 0074952D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00749533 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00749535 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00749539 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0074953C mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00749540 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 00749543 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x24u);  // 00749547 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0074954B add esp, 0x08
    if (c.ebp < c.eax) {  // 00749550 jnb 0x0074955B
        c.ecx = R32(c.esp + 0x14u);  // 00749552 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00749556 lea eax, [edi+ecx*1]
        goto loc_0074956F;  // 00749559 jmp 0x0074956F
    }
    c.edx = c.esi + 0x3u;  // 0074955B lea edx, [esi+0x03]
    Push(c, c.edx);  // 0074955E push edx
    Push(c, c.esi);  // 0074955F push esi
    c.ecx = c.esp + 0x1Cu;  // 00749560 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00749569);  // 00749564 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00749569 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0074956D add eax, edi
loc_0074956F:
    c.ecx = R32(c.eax);  // 0074956F mov ecx, [eax]
    Push(c, c.ecx);  // 00749571 push ecx
    CallAt(c, R32(0x922B90u), 0x00749578);  // 00749572 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 00749578 add eax, 0x32
    W32(c.esp + 0x14u, c.eax);  // 0074957B mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 0074957F mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00749583 add esp, 0x04
    if (c.ebp < c.eax) {  // 00749588 jnb 0x00749593
        c.edx = R32(c.esp + 0x14u);  // 0074958A mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0074958E lea eax, [edi+edx*1]
        goto loc_007495A8;  // 00749591 jmp 0x007495A8
    }
    c.eax = c.esi + 0x3u;  // 00749593 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00749596 push eax
    Push(c, c.esi);  // 00749597 push esi
    c.ecx = c.esp + 0x1Cu;  // 00749598 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x007495A1);  // 0074959C call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 007495A1 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 007495A5 lea eax, [edi+ecx*1]
loc_007495A8:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 007495A8 fild [esp+0x10]
    c.eax = R32(c.eax);  // 007495AC mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 007495AE lea edx, [esp+0x20]
    Push(c, c.edx);  // 007495B2 push edx
    FstpF(c, c.esp + 0x14u);  // 007495B3 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 007495B7 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 007495BB push ecx
    Push(c, c.eax);  // 007495BC push eax
    CallAt(c, R32(0x922558u), 0x007495C3);  // 007495BD call [0x00922558]
    c.ecx = R32(c.esp + 0x28u);  // 007495C3 mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 007495C7 add esp, 0x0C
    c.esi = c.esi + 1u;  // 007495CA inc esi
    c.eax = 0u;  // 007495CB xor eax, eax
    c.edi = c.edi + 0x4u;  // 007495CD add edi, 0x04
    c.edx = c.esi - 0x1u;  // 007495D0 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 007495D5 setl al
    if (c.eax != c.ebx) goto loc_00749500;  // 007495DA jnz 0x00749500
    c.edi = Pop(c);  // 007495E0 pop edi
    c.esi = Pop(c);  // 007495E1 pop esi
    c.ebp = Pop(c);  // 007495E2 pop ebp
loc_007495E3:
    c.eax = R32(c.esp + 0x8u);  // 007495E3 mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 007495E9 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 007495F1 pop ebx
    if (ua != ub) {  // 007495F2 jz 0x007495FD
        Push(c, c.eax);  // 007495F4 push eax
        CallAt(c, 0x002F5E10, 0x007495FA);  // 007495F5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007495FA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 007495FD mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 00749601 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 00749608 add esp, 0x34
    return Ret(c);  // 0074960B ret
}

// BroLvl_eiledorf_AxisDamageAllLoop (007494FD): calls DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_AxisDamageAllLoop, 0x006206DD, of PIANLUPO) (the same code as BroLvl_eiledorf_AxisDamageAllLoop, 0x007494FD, of EILEDORF) (the same code as BroLvl_eiledorf_AxisDamageAllLoop, 0x007494FD, of EILEDORF)
void BroLvl_eiledorf_AxisDamageAllLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 007494FD lea ecx, [ecx]
loc_00749500:
    c.ebp = c.esi - 0x1u;  // 00749500 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00749505 jnb 0x00749510
        c.edx = R32(c.esp + 0x14u);  // 00749507 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0074950B lea eax, [edi+edx*1]
        goto loc_00749525;  // 0074950E jmp 0x00749525
    }
    c.eax = c.esi + 0x3u;  // 00749510 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00749513 push eax
    Push(c, c.esi);  // 00749514 push esi
    c.ecx = c.esp + 0x1Cu;  // 00749515 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0074951E);  // 00749519 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0074951E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00749522 lea eax, [edi+ecx*1]
loc_00749525:
    c.edx = R32(c.eax);  // 00749525 mov edx, [eax]
    Push(c, c.edx);  // 00749527 push edx
    c.eax = c.esp + 0x30u;  // 00749528 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0074952C push eax
    CallAt(c, R32(0x922B20u), 0x00749533);  // 0074952D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00749533 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00749535 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00749539 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0074953C mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00749540 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 00749543 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x24u);  // 00749547 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0074954B add esp, 0x08
    if (c.ebp < c.eax) {  // 00749550 jnb 0x0074955B
        c.ecx = R32(c.esp + 0x14u);  // 00749552 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00749556 lea eax, [edi+ecx*1]
        goto loc_0074956F;  // 00749559 jmp 0x0074956F
    }
    c.edx = c.esi + 0x3u;  // 0074955B lea edx, [esi+0x03]
    Push(c, c.edx);  // 0074955E push edx
    Push(c, c.esi);  // 0074955F push esi
    c.ecx = c.esp + 0x1Cu;  // 00749560 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00749569);  // 00749564 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00749569 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0074956D add eax, edi
loc_0074956F:
    c.ecx = R32(c.eax);  // 0074956F mov ecx, [eax]
    Push(c, c.ecx);  // 00749571 push ecx
    CallAt(c, R32(0x922B90u), 0x00749578);  // 00749572 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 00749578 add eax, 0x32
    W32(c.esp + 0x14u, c.eax);  // 0074957B mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 0074957F mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00749583 add esp, 0x04
    if (c.ebp < c.eax) {  // 00749588 jnb 0x00749593
        c.edx = R32(c.esp + 0x14u);  // 0074958A mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0074958E lea eax, [edi+edx*1]
        goto loc_007495A8;  // 00749591 jmp 0x007495A8
    }
    c.eax = c.esi + 0x3u;  // 00749593 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00749596 push eax
    Push(c, c.esi);  // 00749597 push esi
    c.ecx = c.esp + 0x1Cu;  // 00749598 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x007495A1);  // 0074959C call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 007495A1 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 007495A5 lea eax, [edi+ecx*1]
loc_007495A8:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 007495A8 fild [esp+0x10]
    c.eax = R32(c.eax);  // 007495AC mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 007495AE lea edx, [esp+0x20]
    Push(c, c.edx);  // 007495B2 push edx
    FstpF(c, c.esp + 0x14u);  // 007495B3 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 007495B7 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 007495BB push ecx
    Push(c, c.eax);  // 007495BC push eax
    CallAt(c, R32(0x922558u), 0x007495C3);  // 007495BD call [0x00922558]
    c.ecx = R32(c.esp + 0x28u);  // 007495C3 mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 007495C7 add esp, 0x0C
    c.esi = c.esi + 1u;  // 007495CA inc esi
    c.eax = 0u;  // 007495CB xor eax, eax
    c.edi = c.edi + 0x4u;  // 007495CD add edi, 0x04
    c.edx = c.esi - 0x1u;  // 007495D0 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 007495D5 setl al
    if (c.eax != c.ebx) goto loc_00749500;  // 007495DA jnz 0x00749500
    c.edi = Pop(c);  // 007495E0 pop edi
    c.esi = Pop(c);  // 007495E1 pop esi
    c.ebp = Pop(c);  // 007495E2 pop ebp
    c.eax = R32(c.esp + 0x8u);  // 007495E3 mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 007495E9 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 007495F1 pop ebx
    if (ua != ub) {  // 007495F2 jz 0x007495FD
        Push(c, c.eax);  // 007495F4 push eax
        CallAt(c, 0x002F5E10, 0x007495FA);  // 007495F5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007495FA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 007495FD mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 00749601 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 00749608 add esp, 0x34
    return Ret(c);  // 0074960B ret
}

// BroLvl_eiledorf_CountAliveSentients (00749610): calls DynArray_Resize (2 times), the script interface's GScr_IsSentient, DynArray_Resize, the script interface's GScr_IsAlive, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_troina_CountAliveSentients, 0x00675620, of TROINA) (the same code as BroLvl_eiledorf_CountAliveSentients, 0x00749610, of EILEDORF) (the same code as BroLvl_eiledorf_CountAliveSentients, 0x00749610, of EILEDORF)
void BroLvl_eiledorf_CountAliveSentients(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00749610 push 0xFFFFFFFF
    Push(c, 0x3663ECu);  // 00749612 push 0x3663EC
    c.eax = R32(c.fs_base);  // 00749617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074961D push eax
    W32(c.fs_base, c.esp);  // 0074961E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00749625 push ecx
    Push(c, c.ebx);  // 00749626 push ebx
    Push(c, c.ebp);  // 00749627 push ebp
    Push(c, c.esi);  // 00749628 push esi
    c.edx = R32(c.esp + 0x2Cu);  // 00749629 mov edx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x24u);  // 0074962D mov ebp, [esp+0x24]
    c.ebx = 0u;  // 00749631 xor ebx, ebx
    c.eax = 0u;  // 00749633 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00749637 setnle al
    W32(c.esp + 0x18u, c.ebx);  // 0074963A mov [esp+0x18], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0074963E mov [esp+0x0C], ebx
    if (c.eax == c.ebx) goto loc_00749703;  // 00749644 jz 0x00749703
    c.esi = 0x1u;  // 0074964A mov esi, 0x01
    Push(c, c.edi);  // 0074964F push edi
loc_00749650:
    c.ecx = R32(c.esp + 0x30u);  // 00749650 mov ecx, [esp+0x30]
    c.eax = c.esi - 0x1u;  // 00749654 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00749659 jb 0x0074966D
        c.eax = c.esi + 0x3u;  // 0074965B lea eax, [esi+0x03]
        Push(c, c.eax);  // 0074965E push eax
        Push(c, c.esi);  // 0074965F push esi
        c.ecx = c.esp + 0x30u;  // 00749660 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x00749669);  // 00749664 call 0x00015A90
        c.ebp = R32(c.esp + 0x28u);  // 00749669 mov ebp, [esp+0x28]
    }
    c.edi = c.ebx + c.ebp * 1;  // 0074966D lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 00749670 mov eax, edi
    c.ecx = R32(c.eax);  // 00749672 mov ecx, [eax]
    Push(c, c.ecx);  // 00749674 push ecx
    CallAt(c, R32(0x922214u), 0x0074967B);  // 00749675 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074967B add esp, 0x04
    if (c.eax == 0) goto loc_007496E8;  // 00749680 jz 0x007496E8
    c.ecx = R32(c.esp + 0x30u);  // 00749682 mov ecx, [esp+0x30]
    c.eax = c.esi - 0x1u;  // 00749686 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0074968B jb 0x007496A2
        c.edx = c.esi + 0x3u;  // 0074968D lea edx, [esi+0x03]
        Push(c, c.edx);  // 00749690 push edx
        Push(c, c.esi);  // 00749691 push esi
        c.ecx = c.esp + 0x30u;  // 00749692 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0074969B);  // 00749696 call 0x00015A90
        c.ebp = R32(c.esp + 0x28u);  // 0074969B mov ebp, [esp+0x28]
        c.edi = c.ebx + c.ebp * 1;  // 0074969F lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 007496A2 mov eax, edi
    c.eax = R32(c.eax);  // 007496A4 mov eax, [eax]
    Push(c, c.eax);  // 007496A6 push eax
    CallAt(c, R32(0x922220u), 0x007496AD);  // 007496A7 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 007496AD add esp, 0x04
    if (c.eax == 0) goto loc_007496E8;  // 007496B2 jz 0x007496E8
    c.ecx = R32(c.esp + 0x30u);  // 007496B4 mov ecx, [esp+0x30]
    c.eax = c.esi - 0x1u;  // 007496B8 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 007496BD jb 0x007496D4
        c.eax = c.esi + 0x3u;  // 007496BF lea eax, [esi+0x03]
        Push(c, c.eax);  // 007496C2 push eax
        Push(c, c.esi);  // 007496C3 push esi
        c.ecx = c.esp + 0x30u;  // 007496C4 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x007496CD);  // 007496C8 call 0x00015A90
        c.ebp = R32(c.esp + 0x28u);  // 007496CD mov ebp, [esp+0x28]
        c.edi = c.ebx + c.ebp * 1;  // 007496D1 lea edi, [ebx+ebp*1]
    }
    c.edi = R32(c.edi);  // 007496D4 mov edi, [edi]
    Push(c, c.edi);  // 007496D6 push edi
    CallAt(c, R32(0x922210u), 0x007496DD);  // 007496D7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 007496DD add esp, 0x04
    if (c.eax == 0) goto loc_007496E8;  // 007496E2 jz 0x007496E8
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 007496E4 inc [esp+0x10]
loc_007496E8:
    c.edx = R32(c.esp + 0x30u);  // 007496E8 mov edx, [esp+0x30]
    c.esi = c.esi + 1u;  // 007496EC inc esi
    c.eax = 0u;  // 007496ED xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 007496EF add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 007496F2 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 007496F7 setl al
    if (c.eax != 0) goto loc_00749650;  // 007496FC jnz 0x00749650
    c.edi = Pop(c);  // 00749702 pop edi
loc_00749703:
    ua = c.ebp;
    c.esi = R32(c.esp + 0x20u);  // 00749705 mov esi, [esp+0x20]
    c.edx = R32(c.esp + 0xCu);  // 00749709 mov edx, [esp+0x0C]
    W32(c.esi, c.edx);  // 0074970D mov [esi], edx
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0074970F mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 00749717 jz 0x00749722
        Push(c, c.ebp);  // 00749719 push ebp
        CallAt(c, 0x002F5E10, 0x0074971F);  // 0074971A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0074971F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00749722 mov ecx, [esp+0x10]
    c.eax = c.esi;  // 00749726 mov eax, esi
    c.esi = Pop(c);  // 00749728 pop esi
    c.ebp = Pop(c);  // 00749729 pop ebp
    c.ebx = Pop(c);  // 0074972A pop ebx
    W32(c.fs_base, c.ecx);  // 0074972B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00749732 add esp, 0x10
    return Ret(c);  // 00749735 ret
}

// BroLvl_eiledorf_DamageAliveInArray (00749AE0): calls Scr_GetEntArray, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; sets the level object's byte +0x44; in an SEH frame, its script strings released (the same code as BroLvl_troina_DamageAliveInArray, 0x00673420, of TROINA) (the same code as BroLvl_eiledorf_DamageAliveInArray, 0x00749AE0, of EILEDORF) (the same code as BroLvl_eiledorf_DamageAliveInArray, 0x00749AE0, of EILEDORF)
void BroLvl_eiledorf_DamageAliveInArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00749AE0 push 0xFFFFFFFF
    Push(c, 0x366476u);  // 00749AE2 push 0x366476
    c.eax = R32(c.fs_base);  // 00749AE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00749AED push eax
    W32(c.fs_base, c.esp);  // 00749AEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00749AF5 sub esp, 0x28
    Push(c, c.ebx);  // 00749AF8 push ebx
    c.ebx = 0u;  // 00749AF9 xor ebx, ebx
    W32(c.esp + 0x34u, c.ebx);  // 00749AFB mov [esp+0x34], ebx
    W32(c.esp + 0x8u, c.ebx);  // 00749AFF mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00749B03 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00749B07 mov [esp+0x10], ebx
    Push(c, c.ebx);  // 00749B0B push ebx
    c.ecx = c.esp + 0xCu;  // 00749B0C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00749B10 push ecx
    c.eax = 0x2D36ED4Eu;  // 00749B11 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00749B16 push eax
    c.edx = c.esp + 0x48u;  // 00749B17 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00749B1B push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00749B1C mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x00749B26);  // 00749B21 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x20u);  // 00749B26 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00749B2A xor eax, eax
    c.esp = c.esp + 0x10u;  // 00749B2C add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00749B31 setnle al
    if (c.eax == c.ebx) goto loc_00749C96;  // 00749B36 jz 0x00749C96
    Push(c, c.ebp);  // 00749B3C push ebp
    Push(c, c.esi);  // 00749B3D push esi
    Push(c, c.edi);  // 00749B3E push edi
    c.edi = 0u;  // 00749B3F xor edi, edi
    c.esi = 0x1u;  // 00749B41 mov esi, 0x01
loc_00749B46:
    c.ebp = c.esi - 0x1u;  // 00749B46 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00749B4B jnb 0x00749B55
        c.eax = R32(c.esp + 0x14u);  // 00749B4D mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00749B51 add eax, edi
        goto loc_00749B6A;  // 00749B53 jmp 0x00749B6A
    }
    c.ecx = c.esi + 0x3u;  // 00749B55 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00749B58 push ecx
    Push(c, c.esi);  // 00749B59 push esi
    c.ecx = c.esp + 0x1Cu;  // 00749B5A lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00749B63);  // 00749B5E call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00749B63 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00749B67 lea eax, [edi+edx*1]
loc_00749B6A:
    c.eax = R32(c.eax);  // 00749B6A mov eax, [eax]
    Push(c, c.eax);  // 00749B6C push eax
    CallAt(c, R32(0x922214u), 0x00749B73);  // 00749B6D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00749B73 add esp, 0x04
    if (c.eax == 0) goto loc_00749C79;  // 00749B78 jz 0x00749C79
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 00749B82 jnb 0x00749B8D
        c.ecx = R32(c.esp + 0x14u);  // 00749B84 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00749B88 lea eax, [edi+ecx*1]
        goto loc_00749BA1;  // 00749B8B jmp 0x00749BA1
    }
    c.edx = c.esi + 0x3u;  // 00749B8D lea edx, [esi+0x03]
    Push(c, c.edx);  // 00749B90 push edx
    Push(c, c.esi);  // 00749B91 push esi
    c.ecx = c.esp + 0x1Cu;  // 00749B92 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00749B9B);  // 00749B96 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00749B9B mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 00749B9F add eax, edi
loc_00749BA1:
    c.eax = R32(c.eax);  // 00749BA1 mov eax, [eax]
    Push(c, c.eax);  // 00749BA3 push eax
    CallAt(c, R32(0x922210u), 0x00749BAA);  // 00749BA4 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00749BAA add esp, 0x04
    if (c.eax == 0) goto loc_00749C79;  // 00749BAF jz 0x00749C79
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 00749BB9 jnb 0x00749BC4
        c.ecx = R32(c.esp + 0x14u);  // 00749BBB mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00749BBF lea eax, [edi+ecx*1]
        goto loc_00749BD8;  // 00749BC2 jmp 0x00749BD8
    }
    c.edx = c.esi + 0x3u;  // 00749BC4 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00749BC7 push edx
    Push(c, c.esi);  // 00749BC8 push esi
    c.ecx = c.esp + 0x1Cu;  // 00749BC9 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00749BD2);  // 00749BCD call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00749BD2 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 00749BD6 add eax, edi
loc_00749BD8:
    c.ecx = R32(c.eax);  // 00749BD8 mov ecx, [eax]
    Push(c, c.ecx);  // 00749BDA push ecx
    c.edx = c.esp + 0x30u;  // 00749BDB lea edx, [esp+0x30]
    Push(c, c.edx);  // 00749BDF push edx
    CallAt(c, R32(0x922B20u), 0x00749BE6);  // 00749BE0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00749BE6 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00749BE8 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00749BEC mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00749BEF mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00749BF3 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 00749BF6 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x24u);  // 00749BFA mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00749BFE add esp, 0x08
    if (c.ebp < c.eax) {  // 00749C03 jnb 0x00749C0E
        c.ecx = R32(c.esp + 0x14u);  // 00749C05 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00749C09 lea eax, [edi+ecx*1]
        goto loc_00749C22;  // 00749C0C jmp 0x00749C22
    }
    c.edx = c.esi + 0x3u;  // 00749C0E lea edx, [esi+0x03]
    Push(c, c.edx);  // 00749C11 push edx
    Push(c, c.esi);  // 00749C12 push esi
    c.ecx = c.esp + 0x1Cu;  // 00749C13 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00749C1C);  // 00749C17 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00749C1C mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 00749C20 add eax, edi
loc_00749C22:
    c.ecx = R32(c.eax);  // 00749C22 mov ecx, [eax]
    Push(c, c.ecx);  // 00749C24 push ecx
    CallAt(c, R32(0x922B90u), 0x00749C2B);  // 00749C25 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 00749C2B add eax, 0x32
    W32(c.esp + 0x14u, c.eax);  // 00749C2E mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 00749C32 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00749C36 add esp, 0x04
    if (c.ebp < c.eax) {  // 00749C3B jnb 0x00749C46
        c.edx = R32(c.esp + 0x14u);  // 00749C3D mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 00749C41 lea eax, [edi+edx*1]
        goto loc_00749C5B;  // 00749C44 jmp 0x00749C5B
    }
    c.eax = c.esi + 0x3u;  // 00749C46 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00749C49 push eax
    Push(c, c.esi);  // 00749C4A push esi
    c.ecx = c.esp + 0x1Cu;  // 00749C4B lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00749C54);  // 00749C4F call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00749C54 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00749C58 lea eax, [edi+ecx*1]
loc_00749C5B:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00749C5B fild [esp+0x10]
    c.eax = R32(c.eax);  // 00749C5F mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 00749C61 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00749C65 push edx
    FstpF(c, c.esp + 0x14u);  // 00749C66 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 00749C6A mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 00749C6E push ecx
    Push(c, c.eax);  // 00749C6F push eax
    CallAt(c, R32(0x922558u), 0x00749C76);  // 00749C70 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 00749C76 add esp, 0x0C
loc_00749C79:
    c.ecx = R32(c.esp + 0x1Cu);  // 00749C79 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 00749C7D inc esi
    c.eax = 0u;  // 00749C7E xor eax, eax
    c.edi = c.edi + 0x4u;  // 00749C80 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00749C83 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00749C88 setl al
    if (c.eax != c.ebx) goto loc_00749B46;  // 00749C8D jnz 0x00749B46
    c.edi = Pop(c);  // 00749C93 pop edi
    c.esi = Pop(c);  // 00749C94 pop esi
    c.ebp = Pop(c);  // 00749C95 pop ebp
loc_00749C96:
    c.eax = R32(c.esp + 0x8u);  // 00749C96 mov eax, [esp+0x08]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00749C9A mov byte ptr [esp+0x34], bl
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);  // 00749CA0 pop ebx
    if (ua != ub) {  // 00749CA1 jz 0x00749CAC
        Push(c, c.eax);  // 00749CA3 push eax
        CallAt(c, 0x002F5E10, 0x00749CA9);  // 00749CA4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00749CA9 add esp, 0x04
    }
    c.ecx = c.esp + 0x38u;  // 00749CAC lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00749CB0 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00749CBD);  // 00749CB8 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 00749CBD mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 00749CC1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 00749CC8 add esp, 0x34
    return Ret(c);  // 00749CCB ret
}

// LevelScript_eiledorf_ModuleEntry (0075E7C0): the level module's entry: the engine's interface table (the second argument) called to register it, the script interface slots (0x922140) and the object callbacks set (Scr_SetObjectCallbacks), the level's functions stored in the table and the anim names (anim_main_*) registered (the same code as LevelScript_prologue_ModuleEntry, 0x004588D0, of PROLOGUE)
void LevelScript_eiledorf_ModuleEntry(X86Context& c) {
    Push(c, c.esi);  // 0075E7C0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0075E7C1 mov esi, [esp+0x0C]
    CallAt(c, R32(c.esi + 0x90u), 0x0075E7CB);  // 0075E7C5 call [esi+0x90]
    c.eax = R32(c.esp + 0x8u);  // 0075E7CB mov eax, [esp+0x08]
    Push(c, 0x9Cu);  // 0075E7CF push 0x9C
    W32(c.eax, 0x922140u);  // 0075E7D4 mov dword ptr [eax], 0x922140
    Push(c, 0xD1Cu);  // 0075E7DA push 0xD1C
    W8(0x922164u, uint8_t(0x0u));  // 0075E7DF mov byte ptr [0x00922164], 0x00
    CallAt(c, R32(c.esi), 0x0075E7E8);  // 0075E7E6 call [esi]
    Push(c, c.esi);  // 0075E7E8 push esi
    W32(0x922E70u, 0x750480u);  // 0075E7E9 mov dword ptr [0x00922E70], 0x750480
    CallAt(c, 0x0011F180, 0x0075E7F8);  // 0075E7F3 call 0x0011F180
    Push(c, c.esi);  // 0075E7F8 push esi
    CallAt(c, 0x0075E550, 0x0075E7FE);  // 0075E7F9 call 0x0075E550
    Push(c, 0x1DCCA0u);  // 0075E7FE push 0x1DCCA0
    Push(c, 0x83A884u);  // 0075E803 push 0x83A884
    W32(c.esi + 0x74u, 0x73D4C0u);  // 0075E808 mov dword ptr [esi+0x74], 0x73D4C0
    W32(c.esi + 0x58u, 0x7430C0u);  // 0075E80F mov dword ptr [esi+0x58], 0x7430C0
    W32(c.esi + 0x5Cu, 0x73D4E0u);  // 0075E816 mov dword ptr [esi+0x5C], 0x73D4E0
    W32(c.esi + 0x60u, 0x73D4F0u);  // 0075E81D mov dword ptr [esi+0x60], 0x73D4F0
    W32(c.esi + 0x54u, 0x743060u);  // 0075E824 mov dword ptr [esi+0x54], 0x743060
    W32(c.esi + 0x68u, 0x73D580u);  // 0075E82B mov dword ptr [esi+0x68], 0x73D580
    W32(c.esi + 0x64u, 0x73D590u);  // 0075E832 mov dword ptr [esi+0x64], 0x73D590
    W32(c.esi + 0x6Cu, 0x743170u);  // 0075E839 mov dword ptr [esi+0x6C], 0x743170
    W32(c.esi + 0x70u, 0x73D4D0u);  // 0075E840 mov dword ptr [esi+0x70], 0x73D4D0
    W32(c.esi + 0x88u, 0x73D5A0u);  // 0075E847 mov dword ptr [esi+0x88], 0x73D5A0
    W32(c.esi + 0x8Cu, 0x75E5D0u);  // 0075E851 mov dword ptr [esi+0x8C], 0x75E5D0
    W32(c.esi + 0x84u, 0x1ACC10u);  // 0075E85B mov dword ptr [esi+0x84], 0x1ACC10
    W32(c.esi + 0x80u, 0x75D7D0u);  // 0075E865 mov dword ptr [esi+0x80], 0x75D7D0
    CallAt(c, R32(c.esi + 0x94u), 0x0075E875);  // 0075E86F call [esi+0x94]
    Push(c, 0x1DD850u);  // 0075E875 push 0x1DD850
    Push(c, 0x83A870u);  // 0075E87A push 0x83A870
    CallAt(c, R32(c.esi + 0x94u), 0x0075E885);  // 0075E87F call [esi+0x94]
    Push(c, 0x1DCCD0u);  // 0075E885 push 0x1DCCD0
    Push(c, 0x83A850u);  // 0075E88A push 0x83A850
    CallAt(c, R32(c.esi + 0x94u), 0x0075E895);  // 0075E88F call [esi+0x94]
    Push(c, 0x1DE940u);  // 0075E895 push 0x1DE940
    Push(c, 0x83A834u);  // 0075E89A push 0x83A834
    CallAt(c, R32(c.esi + 0x94u), 0x0075E8A5);  // 0075E89F call [esi+0x94]
    Push(c, 0x1D96D0u);  // 0075E8A5 push 0x1D96D0
    Push(c, 0x83A818u);  // 0075E8AA push 0x83A818
    CallAt(c, R32(c.esi + 0x94u), 0x0075E8B5);  // 0075E8AF call [esi+0x94]
    Push(c, 0x1DCCF0u);  // 0075E8B5 push 0x1DCCF0
    Push(c, 0x83A800u);  // 0075E8BA push 0x83A800
    CallAt(c, R32(c.esi + 0x94u), 0x0075E8C5);  // 0075E8BF call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0075E8C5 add esp, 0x40
    Push(c, 0x1DD870u);  // 0075E8C8 push 0x1DD870
    Push(c, 0x83A7E8u);  // 0075E8CD push 0x83A7E8
    CallAt(c, R32(c.esi + 0x94u), 0x0075E8D8);  // 0075E8D2 call [esi+0x94]
    Push(c, 0x1DE960u);  // 0075E8D8 push 0x1DE960
    Push(c, 0x83A7D0u);  // 0075E8DD push 0x83A7D0
    CallAt(c, R32(c.esi + 0x94u), 0x0075E8E8);  // 0075E8E2 call [esi+0x94]
    Push(c, 0x1DD890u);  // 0075E8E8 push 0x1DD890
    Push(c, 0x83A7B8u);  // 0075E8ED push 0x83A7B8
    CallAt(c, R32(c.esi + 0x94u), 0x0075E8F8);  // 0075E8F2 call [esi+0x94]
    Push(c, 0x1DD8B0u);  // 0075E8F8 push 0x1DD8B0
    Push(c, 0x83A7A0u);  // 0075E8FD push 0x83A7A0
    CallAt(c, R32(c.esi + 0x94u), 0x0075E908);  // 0075E902 call [esi+0x94]
    Push(c, 0x1D96F0u);  // 0075E908 push 0x1D96F0
    Push(c, 0x83A784u);  // 0075E90D push 0x83A784
    CallAt(c, R32(c.esi + 0x94u), 0x0075E918);  // 0075E912 call [esi+0x94]
    Push(c, 0x1D9710u);  // 0075E918 push 0x1D9710
    Push(c, 0x83A768u);  // 0075E91D push 0x83A768
    CallAt(c, R32(c.esi + 0x94u), 0x0075E928);  // 0075E922 call [esi+0x94]
    Push(c, 0x1D9730u);  // 0075E928 push 0x1D9730
    Push(c, 0x83A758u);  // 0075E92D push 0x83A758
    CallAt(c, R32(c.esi + 0x94u), 0x0075E938);  // 0075E932 call [esi+0x94]
    Push(c, 0x1C79E0u);  // 0075E938 push 0x1C79E0
    Push(c, 0x83A738u);  // 0075E93D push 0x83A738
    CallAt(c, R32(c.esi + 0x94u), 0x0075E948);  // 0075E942 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0075E948 add esp, 0x40
    Push(c, 0x1CDB10u);  // 0075E94B push 0x1CDB10
    Push(c, 0x83A728u);  // 0075E950 push 0x83A728
    CallAt(c, R32(c.esi + 0x94u), 0x0075E95B);  // 0075E955 call [esi+0x94]
    Push(c, 0x1E3DA0u);  // 0075E95B push 0x1E3DA0
    Push(c, 0x83A714u);  // 0075E960 push 0x83A714
    CallAt(c, R32(c.esi + 0x94u), 0x0075E96B);  // 0075E965 call [esi+0x94]
    Push(c, 0x1E3C60u);  // 0075E96B push 0x1E3C60
    Push(c, 0x83A704u);  // 0075E970 push 0x83A704
    CallAt(c, R32(c.esi + 0x94u), 0x0075E97B);  // 0075E975 call [esi+0x94]
    Push(c, 0x1DCD10u);  // 0075E97B push 0x1DCD10
    Push(c, 0x83A6F4u);  // 0075E980 push 0x83A6F4
    CallAt(c, R32(c.esi + 0x94u), 0x0075E98B);  // 0075E985 call [esi+0x94]
    Push(c, 0x1CDB30u);  // 0075E98B push 0x1CDB30
    Push(c, 0x83A6E0u);  // 0075E990 push 0x83A6E0
    CallAt(c, R32(c.esi + 0x94u), 0x0075E99B);  // 0075E995 call [esi+0x94]
    Push(c, 0x1C25F0u);  // 0075E99B push 0x1C25F0
    Push(c, 0x83A6C8u);  // 0075E9A0 push 0x83A6C8
    CallAt(c, R32(c.esi + 0x94u), 0x0075E9AB);  // 0075E9A5 call [esi+0x94]
    Push(c, 0x1ACAC0u);  // 0075E9AB push 0x1ACAC0
    Push(c, 0x83A6ACu);  // 0075E9B0 push 0x83A6AC
    CallAt(c, R32(c.esi + 0x94u), 0x0075E9BB);  // 0075E9B5 call [esi+0x94]
    Push(c, 0x1C7A00u);  // 0075E9BB push 0x1C7A00
    Push(c, 0x83A69Cu);  // 0075E9C0 push 0x83A69C
    CallAt(c, R32(c.esi + 0x94u), 0x0075E9CB);  // 0075E9C5 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0075E9CB add esp, 0x40
    Push(c, 0x1C7A40u);  // 0075E9CE push 0x1C7A40
    Push(c, 0x7F8C78u);  // 0075E9D3 push 0x7F8C78
    CallAt(c, R32(c.esi + 0x94u), 0x0075E9DE);  // 0075E9D8 call [esi+0x94]
    Push(c, 0x1C7A70u);  // 0075E9DE push 0x1C7A70
    Push(c, 0x7F8C6Cu);  // 0075E9E3 push 0x7F8C6C
    CallAt(c, R32(c.esi + 0x94u), 0x0075E9EE);  // 0075E9E8 call [esi+0x94]
    Push(c, 0x1C2610u);  // 0075E9EE push 0x1C2610
    Push(c, 0x7F8C5Cu);  // 0075E9F3 push 0x7F8C5C
    CallAt(c, R32(c.esi + 0x94u), 0x0075E9FE);  // 0075E9F8 call [esi+0x94]
    Push(c, 0x1C2640u);  // 0075E9FE push 0x1C2640
    Push(c, 0x7F8C4Cu);  // 0075EA03 push 0x7F8C4C
    CallAt(c, R32(c.esi + 0x94u), 0x0075EA0E);  // 0075EA08 call [esi+0x94]
    Push(c, 0x1C7AA0u);  // 0075EA0E push 0x1C7AA0
    Push(c, 0x7F8C3Cu);  // 0075EA13 push 0x7F8C3C
    CallAt(c, R32(c.esi + 0x94u), 0x0075EA1E);  // 0075EA18 call [esi+0x94]
    Push(c, 0x1836A0u);  // 0075EA1E push 0x1836A0
    Push(c, 0x83A5F0u);  // 0075EA23 push 0x83A5F0
    CallAt(c, R32(c.esi + 0x94u), 0x0075EA2E);  // 0075EA28 call [esi+0x94]
    Push(c, 0x1836C0u);  // 0075EA2E push 0x1836C0
    Push(c, 0x83A5C0u);  // 0075EA33 push 0x83A5C0
    CallAt(c, R32(c.esi + 0x94u), 0x0075EA3E);  // 0075EA38 call [esi+0x94]
    Push(c, 0x1836E0u);  // 0075EA3E push 0x1836E0
    Push(c, 0x83A4FCu);  // 0075EA43 push 0x83A4FC
    CallAt(c, R32(c.esi + 0x94u), 0x0075EA4E);  // 0075EA48 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0075EA4E add esp, 0x40
    Push(c, 0x1B8D80u);  // 0075EA51 push 0x1B8D80
    Push(c, 0x7F8C30u);  // 0075EA56 push 0x7F8C30
    CallAt(c, R32(c.esi + 0x94u), 0x0075EA61);  // 0075EA5B call [esi+0x94]
    Push(c, 0x1B8D60u);  // 0075EA61 push 0x1B8D60
    Push(c, 0x7F8C24u);  // 0075EA66 push 0x7F8C24
    CallAt(c, R32(c.esi + 0x94u), 0x0075EA71);  // 0075EA6B call [esi+0x94]
    Push(c, 0x1B8C80u);  // 0075EA71 push 0x1B8C80
    Push(c, 0x7F8C18u);  // 0075EA76 push 0x7F8C18
    CallAt(c, R32(c.esi + 0x94u), 0x0075EA81);  // 0075EA7B call [esi+0x94]
    Push(c, 0x1B8CA0u);  // 0075EA81 push 0x1B8CA0
    Push(c, 0x7F8C08u);  // 0075EA86 push 0x7F8C08
    CallAt(c, R32(c.esi + 0x94u), 0x0075EA91);  // 0075EA8B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 0075EA91 push 0x1B8D00
    Push(c, 0x7F8BFCu);  // 0075EA96 push 0x7F8BFC
    CallAt(c, R32(c.esi + 0x94u), 0x0075EAA1);  // 0075EA9B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 0075EAA1 push 0x1B8D00
    Push(c, 0x7F8BECu);  // 0075EAA6 push 0x7F8BEC
    CallAt(c, R32(c.esi + 0x94u), 0x0075EAB1);  // 0075EAAB call [esi+0x94]
    Push(c, 0x1B8D20u);  // 0075EAB1 push 0x1B8D20
    Push(c, 0x7F8BDCu);  // 0075EAB6 push 0x7F8BDC
    CallAt(c, R32(c.esi + 0x94u), 0x0075EAC1);  // 0075EABB call [esi+0x94]
    Push(c, 0x1B8D40u);  // 0075EAC1 push 0x1B8D40
    Push(c, 0x7F8BC8u);  // 0075EAC6 push 0x7F8BC8
    CallAt(c, R32(c.esi + 0x94u), 0x0075EAD1);  // 0075EACB call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0075EAD1 add esp, 0x40
    Push(c, 0x1B8E00u);  // 0075EAD4 push 0x1B8E00
    Push(c, 0x7F8BBCu);  // 0075EAD9 push 0x7F8BBC
    CallAt(c, R32(c.esi + 0x94u), 0x0075EAE4);  // 0075EADE call [esi+0x94]
    Push(c, 0x1B8C60u);  // 0075EAE4 push 0x1B8C60
    Push(c, 0x7F8BACu);  // 0075EAE9 push 0x7F8BAC
    CallAt(c, R32(c.esi + 0x94u), 0x0075EAF4);  // 0075EAEE call [esi+0x94]
    Push(c, 0x1B8E80u);  // 0075EAF4 push 0x1B8E80
    Push(c, 0x7F8BA0u);  // 0075EAF9 push 0x7F8BA0
    CallAt(c, R32(c.esi + 0x94u), 0x0075EB04);  // 0075EAFE call [esi+0x94]
    Push(c, 0x1B8CC0u);  // 0075EB04 push 0x1B8CC0
    Push(c, 0x7F8B90u);  // 0075EB09 push 0x7F8B90
    CallAt(c, R32(c.esi + 0x94u), 0x0075EB14);  // 0075EB0E call [esi+0x94]
    Push(c, 0x1B8CE0u);  // 0075EB14 push 0x1B8CE0
    Push(c, 0x7F8B80u);  // 0075EB19 push 0x7F8B80
    CallAt(c, R32(c.esi + 0x94u), 0x0075EB24);  // 0075EB1E call [esi+0x94]
    Push(c, 0x1B8DC0u);  // 0075EB24 push 0x1B8DC0
    Push(c, 0x7F8B74u);  // 0075EB29 push 0x7F8B74
    CallAt(c, R32(c.esi + 0x94u), 0x0075EB34);  // 0075EB2E call [esi+0x94]
    Push(c, 0x1B8DE0u);  // 0075EB34 push 0x1B8DE0
    Push(c, 0x7F8B68u);  // 0075EB39 push 0x7F8B68
    CallAt(c, R32(c.esi + 0x94u), 0x0075EB44);  // 0075EB3E call [esi+0x94]
    Push(c, 0x1B8E60u);  // 0075EB44 push 0x1B8E60
    Push(c, 0x7F8B5Cu);  // 0075EB49 push 0x7F8B5C
    CallAt(c, R32(c.esi + 0x94u), 0x0075EB54);  // 0075EB4E call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0075EB54 add esp, 0x40
    Push(c, 0x1B8E20u);  // 0075EB57 push 0x1B8E20
    Push(c, 0x7F8B54u);  // 0075EB5C push 0x7F8B54
    CallAt(c, R32(c.esi + 0x94u), 0x0075EB67);  // 0075EB61 call [esi+0x94]
    Push(c, 0x1B8DA0u);  // 0075EB67 push 0x1B8DA0
    Push(c, 0x7F8B44u);  // 0075EB6C push 0x7F8B44
    CallAt(c, R32(c.esi + 0x94u), 0x0075EB77);  // 0075EB71 call [esi+0x94]
    Push(c, 0x1B8E40u);  // 0075EB77 push 0x1B8E40
    Push(c, 0x7F8B38u);  // 0075EB7C push 0x7F8B38
    CallAt(c, R32(c.esi + 0x94u), 0x0075EB87);  // 0075EB81 call [esi+0x94]
    Push(c, 0x1B8EA0u);  // 0075EB87 push 0x1B8EA0
    Push(c, 0x7F8B2Cu);  // 0075EB8C push 0x7F8B2C
    CallAt(c, R32(c.esi + 0x94u), 0x0075EB97);  // 0075EB91 call [esi+0x94]
    c.esp = c.esp + 0x20u;  // 0075EB97 add esp, 0x20
    c.eax = 0x75E680u;  // 0075EB9A mov eax, 0x75E680
    c.esi = Pop(c);  // 0075EB9F pop esi
    return Ret(c);  // 0075EBA0 ret
}

// Bro_eilendorf__north_trench_trig4b_EILEDORF (0074C9B0): calls Scr_HashName ("eilendorf::north_trench_trig4b"), the script interface's GScr_GetEntVar, BroLvl_eilendorf_SetTargetnamesFromOrigins ("north_trench_germans4a") (the same code as Bro_eilendorf__north_trench_trig4b, 0x0074C950, of EILEDORF) (the same code as Bro_eilendorf__north_trench_trig4b_EILEDORF, 0x0074C9B0, of EILEDORF) (the same code as Bro_eilendorf__north_trench_trig4b_EILEDORF, 0x0074C9B0, of EILEDORF)
void Bro_eilendorf__north_trench_trig4b_EILEDORF(X86Context& c) {
    Push(c, c.ecx);  // 0074C9B0 push ecx
    c.eax = c.esp;  // 0074C9B1 lea eax, [esp]
    Push(c, 0x81F2B8u);  // 0074C9B4 push 0x81F2B8
    Push(c, c.eax);  // 0074C9B9 push eax
    CallAt(c, 0x0011D890, 0x0074C9BF);  // 0074C9BA call 0x0011D890
    c.eax = R32(c.eax);  // 0074C9BF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0074C9C1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0074C9C5 push eax
    Push(c, 0xE2A210CFu);  // 0074C9C6 push 0xE2A210CF
    Push(c, c.ecx);  // 0074C9CB push ecx
    CallAt(c, R32(0x9221C0u), 0x0074C9D2);  // 0074C9CC call [0x009221C0]
    c.edx = R32(0x922030u);  // 0074C9D2 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x938u);  // 0074C9D8 mov eax, [edx+0x938]
    c.esp = c.esp + 0x14u;  // 0074C9DE add esp, 0x14
    if (int32_t(c.eax) < int32_t(0xCu)) {  // 0074C9E4 jnl 0x0074C9FF
        Push(c, c.ecx);  // 0074C9E6 push ecx
        c.ecx = c.esp;  // 0074C9E7 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 0074C9E9 mov [esp+0x04], esp
        Push(c, 0x81F2A0u);  // 0074C9ED push 0x81F2A0
        CallAt(c, 0x0011EB50, 0x0074C9F7);  // 0074C9F2 call 0x0011EB50
        CallAt(c, 0x0074A790, 0x0074C9FC);  // 0074C9F7 call 0x0074A790
        c.esp = c.esp + 0x4u;  // 0074C9FC add esp, 0x04
    }
    c.ecx = Pop(c);  // 0074C9FF pop ecx
    return Ret(c);  // 0074CA00 ret
}

// Bro_eilendorf__north_trench_trig4b_EILEDORF_74CA10 (0074CA10): calls Scr_HashName ("eilendorf::north_trench_trig4b"), the script interface's GScr_GetEntVar, BroLvl_eilendorf_SetTargetnamesFromOrigins ("north_trench_germans4a") (the same code as Bro_eilendorf__north_trench_trig4b, 0x0074C950, of EILEDORF) (the same code as Bro_eilendorf__north_trench_trig4b_EILEDORF, 0x0074CA10, of EILEDORF) (the same code as Bro_eilendorf__north_trench_trig4b_EILEDORF, 0x0074C9B0, of EILEDORF)
void Bro_eilendorf__north_trench_trig4b_EILEDORF_74CA10(X86Context& c) {
    Push(c, c.ecx);  // 0074CA10 push ecx
    c.eax = c.esp;  // 0074CA11 lea eax, [esp]
    Push(c, 0x81F2F0u);  // 0074CA14 push 0x81F2F0
    Push(c, c.eax);  // 0074CA19 push eax
    CallAt(c, 0x0011D890, 0x0074CA1F);  // 0074CA1A call 0x0011D890
    c.eax = R32(c.eax);  // 0074CA1F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0074CA21 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0074CA25 push eax
    Push(c, 0xE2A210CFu);  // 0074CA26 push 0xE2A210CF
    Push(c, c.ecx);  // 0074CA2B push ecx
    CallAt(c, R32(0x9221C0u), 0x0074CA32);  // 0074CA2C call [0x009221C0]
    c.edx = R32(0x922030u);  // 0074CA32 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x938u);  // 0074CA38 mov eax, [edx+0x938]
    c.esp = c.esp + 0x14u;  // 0074CA3E add esp, 0x14
    if (int32_t(c.eax) < int32_t(0xCu)) {  // 0074CA44 jnl 0x0074CA5F
        Push(c, c.ecx);  // 0074CA46 push ecx
        c.ecx = c.esp;  // 0074CA47 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 0074CA49 mov [esp+0x04], esp
        Push(c, 0x81F2D8u);  // 0074CA4D push 0x81F2D8
        CallAt(c, 0x0011EB50, 0x0074CA57);  // 0074CA52 call 0x0011EB50
        CallAt(c, 0x0074A790, 0x0074CA5C);  // 0074CA57 call 0x0074A790
        c.esp = c.esp + 0x4u;  // 0074CA5C add esp, 0x04
    }
    c.ecx = Pop(c);  // 0074CA5F pop ecx
    return Ret(c);  // 0074CA60 ret
}

// BroLvl_eiledorf_NorthTrenchTrig8 (0074CB50): calls Scr_HashName ("eilendorf::north_trench_trig8"), the script interface's GScr_GetEntVar, BroLvl_eilendorf_SpawnGroupByTargetname ("last_trench_germans") (the same code as BroLvl_eiledorf_NorthTrenchTrig8, 0x0074CAE0, of EILEDORF) (the same code as BroLvl_eiledorf_NorthTrenchTrig8, 0x0074CB50, of EILEDORF) (the same code as BroLvl_eiledorf_NorthTrenchTrig8, 0x0074CB50, of EILEDORF)
void BroLvl_eiledorf_NorthTrenchTrig8(X86Context& c) {
    Push(c, c.ecx);  // 0074CB50 push ecx
    c.eax = c.esp;  // 0074CB51 lea eax, [esp]
    Push(c, 0x81F388u);  // 0074CB54 push 0x81F388
    Push(c, c.eax);  // 0074CB59 push eax
    CallAt(c, 0x0011D890, 0x0074CB5F);  // 0074CB5A call 0x0011D890
    c.eax = R32(c.eax);  // 0074CB5F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0074CB61 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0074CB65 push eax
    Push(c, 0xE2A210CFu);  // 0074CB66 push 0xE2A210CF
    Push(c, c.ecx);  // 0074CB6B push ecx
    CallAt(c, R32(0x9221C0u), 0x0074CB72);  // 0074CB6C call [0x009221C0]
    c.edx = R32(0x922030u);  // 0074CB72 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x938u);  // 0074CB78 mov eax, [edx+0x938]
    c.ecx = 0u;  // 0074CB7E xor ecx, ecx
    c.esp = c.esp + 0x14u;  // 0074CB80 add esp, 0x14
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0xDu)) ? 1u : 0u);  // 0074CB86 setl cl
    c.eax = c.ecx;  // 0074CB89 mov eax, ecx
    if (c.eax != 0) {  // 0074CB8D jz 0x0074CBB2
        Push(c, c.ecx);  // 0074CB8F push ecx
        W32(c.esp + 0x4u, c.esp);  // 0074CB90 mov [esp+0x04], esp
        c.eax = c.esp;  // 0074CB94 mov eax, esp
        Push(c, c.ecx);  // 0074CB96 push ecx
        c.ecx = c.esp;  // 0074CB97 mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 0074CB99 mov [esp+0x08], esp
        Push(c, 0x81F37Cu);  // 0074CB9D push 0x81F37C
        W8(c.eax, uint8_t(0x1u));  // 0074CBA2 mov byte ptr [eax], 0x01
        CallAt(c, 0x0011EB50, 0x0074CBAA);  // 0074CBA5 call 0x0011EB50
        CallAt(c, 0x0074A5D0, 0x0074CBAF);  // 0074CBAA call 0x0074A5D0
        c.esp = c.esp + 0x8u;  // 0074CBAF add esp, 0x08
    }
    c.ecx = Pop(c);  // 0074CBB2 pop ecx
    return Ret(c);  // 0074CBB3 ret
}

// BroLvl_eiledorf_NorthTrenchTrig8_74CBC0 (0074CBC0): calls Scr_HashName ("eilendorf::north_trench_trig8"), the script interface's GScr_GetEntVar, BroLvl_eilendorf_SpawnGroupByTargetname ("last_trench_germans") (the same code as BroLvl_eiledorf_NorthTrenchTrig8, 0x0074CAE0, of EILEDORF) (the same code as BroLvl_eiledorf_NorthTrenchTrig8, 0x0074CBC0, of EILEDORF) (the same code as BroLvl_eiledorf_NorthTrenchTrig8, 0x0074CB50, of EILEDORF)
void BroLvl_eiledorf_NorthTrenchTrig8_74CBC0(X86Context& c) {
    Push(c, c.ecx);  // 0074CBC0 push ecx
    c.eax = c.esp;  // 0074CBC1 lea eax, [esp]
    Push(c, 0x81F3B4u);  // 0074CBC4 push 0x81F3B4
    Push(c, c.eax);  // 0074CBC9 push eax
    CallAt(c, 0x0011D890, 0x0074CBCF);  // 0074CBCA call 0x0011D890
    c.eax = R32(c.eax);  // 0074CBCF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0074CBD1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0074CBD5 push eax
    Push(c, 0xE2A210CFu);  // 0074CBD6 push 0xE2A210CF
    Push(c, c.ecx);  // 0074CBDB push ecx
    CallAt(c, R32(0x9221C0u), 0x0074CBE2);  // 0074CBDC call [0x009221C0]
    c.edx = R32(0x922030u);  // 0074CBE2 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x938u);  // 0074CBE8 mov eax, [edx+0x938]
    c.ecx = 0u;  // 0074CBEE xor ecx, ecx
    c.esp = c.esp + 0x14u;  // 0074CBF0 add esp, 0x14
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0xDu)) ? 1u : 0u);  // 0074CBF6 setl cl
    c.eax = c.ecx;  // 0074CBF9 mov eax, ecx
    if (c.eax != 0) {  // 0074CBFD jz 0x0074CC22
        Push(c, c.ecx);  // 0074CBFF push ecx
        W32(c.esp + 0x4u, c.esp);  // 0074CC00 mov [esp+0x04], esp
        c.eax = c.esp;  // 0074CC04 mov eax, esp
        Push(c, c.ecx);  // 0074CC06 push ecx
        c.ecx = c.esp;  // 0074CC07 mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 0074CC09 mov [esp+0x08], esp
        Push(c, 0x81F3A8u);  // 0074CC0D push 0x81F3A8
        W8(c.eax, uint8_t(0x1u));  // 0074CC12 mov byte ptr [eax], 0x01
        CallAt(c, 0x0011EB50, 0x0074CC1A);  // 0074CC15 call 0x0011EB50
        CallAt(c, 0x0074A5D0, 0x0074CC1F);  // 0074CC1A call 0x0074A5D0
        c.esp = c.esp + 0x8u;  // 0074CC1F add esp, 0x08
    }
    c.ecx = Pop(c);  // 0074CC22 pop ecx
    return Ret(c);  // 0074CC23 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073E1B0) { decomp::BroLvl_eiledorf_NotifyFEF5FC68(ctx); }
DECOMP_FUNC(0073F5D0) { decomp::Bro_omaha_depot__StaircaseGuyLowDeath_EILEDORF(ctx); }
DECOMP_FUNC(00742EF0) { decomp::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_EILEDORF(ctx); }
DECOMP_FUNC(00742F20) { decomp::LevelScript_kasserine_pass_AnimHandles_eiledorf_walk_drones(ctx); }
DECOMP_FUNC(00743170) { decomp::BroLvl_eiledorf_AnimCallByNames(ctx); }
DECOMP_FUNC(007439A0) { decomp::BroLvl_eiledorf_ThreadImport7439A0(ctx); }
DECOMP_FUNC(00748580) { decomp::BroLvl_eiledorf_RunWithOneEntryArray(ctx); }
DECOMP_FUNC(00748610) { decomp::BroLvl_eiledorf_RunWithOneEntryArray_748610(ctx); }
DECOMP_FUNC(00749040) { decomp::BroLvl_eiledorf_Event3MgHideTrigger(ctx); }
DECOMP_FUNC(00749480) { decomp::BroLvl_eiledorf_AxisDamageAll(ctx); }
DECOMP_FUNC(007494FD) { decomp::BroLvl_eiledorf_AxisDamageAllLoop(ctx); }
DECOMP_FUNC(00749610) { decomp::BroLvl_eiledorf_CountAliveSentients(ctx); }
DECOMP_FUNC(00749AE0) { decomp::BroLvl_eiledorf_DamageAliveInArray(ctx); }
DECOMP_FUNC(0075E7C0) { decomp::LevelScript_eiledorf_ModuleEntry(ctx); }
DECOMP_FUNC(0074C9B0) { decomp::Bro_eilendorf__north_trench_trig4b_EILEDORF(ctx); }
DECOMP_FUNC(0074CA10) { decomp::Bro_eilendorf__north_trench_trig4b_EILEDORF_74CA10(ctx); }
DECOMP_FUNC(0074CB50) { decomp::BroLvl_eiledorf_NorthTrenchTrig8(ctx); }
DECOMP_FUNC(0074CBC0) { decomp::BroLvl_eiledorf_NorthTrenchTrig8_74CBC0(ctx); }
