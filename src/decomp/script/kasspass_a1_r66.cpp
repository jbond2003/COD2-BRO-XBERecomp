// script / KASSPASS mission section, agent 1 round 66: kasspass functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// LevelScript_kasspass_AnimHandles_oran_halftrack_gunner (004ED030): (key in ecx, out* in eax, value in edx) the oran_halftrack_gunner anim handle table of tunisia (the same code as LevelScript_tunisia_AnimHandles_oran_halftrack_gunner, 0x004B94D0, of TUNISIA)
void LevelScript_kasspass_AnimHandles_oran_halftrack_gunner(X86Context& c) {
    if (c.ecx != 0x60D11A2Eu) {  // 004ED036 jz 0x004ED081
        if (c.ecx != 0x66022405u) {  // 004ED03E jz 0x004ED066
            if (c.ecx != 0x9C25A0BEu) {  // 004ED046 jz 0x004ED04B
                c.eax = 0u;  // 004ED048 xor eax, eax
                return Ret(c);  // 004ED04A ret
            }
            if (c.eax != 0) {  // 004ED04D jz 0x004ED05D
                c.ecx = R32(0x8C8744u);  // 004ED04F mov ecx, [0x008C8744]
                W32(c.eax, c.ecx);  // 004ED055 mov [eax], ecx
                c.eax = R32(0x8C8744u);  // 004ED057 mov eax, [0x008C8744]
                return Ret(c);  // 004ED05C ret
            }
            W32(0x8C8744u, c.edx);  // 004ED05D mov [0x008C8744], edx
            c.eax = c.edx;  // 004ED063 mov eax, edx
            return Ret(c);  // 004ED065 ret
        }
        if (c.eax != 0) {  // 004ED068 jz 0x004ED078
            c.edx = R32(0x8C8738u);  // 004ED06A mov edx, [0x008C8738]
            W32(c.eax, c.edx);  // 004ED070 mov [eax], edx
            c.eax = R32(0x8C8738u);  // 004ED072 mov eax, [0x008C8738]
            return Ret(c);  // 004ED077 ret
        }
        W32(0x8C8738u, c.edx);  // 004ED078 mov [0x008C8738], edx
        c.eax = c.edx;  // 004ED07E mov eax, edx
        return Ret(c);  // 004ED080 ret
    }
    if (c.eax != 0) {  // 004ED083 jz 0x004ED093
        c.ecx = R32(0x8C872Cu);  // 004ED085 mov ecx, [0x008C872C]
        W32(c.eax, c.ecx);  // 004ED08B mov [eax], ecx
        c.eax = R32(0x8C872Cu);  // 004ED08D mov eax, [0x008C872C]
        return Ret(c);  // 004ED092 ret
    }
    W32(0x8C872Cu, c.edx);  // 004ED093 mov [0x008C872C], edx
    c.eax = c.edx;  // 004ED099 mov eax, edx
    return Ret(c);  // 004ED09B ret
}

// LevelScript_kasspass_AnimHandles_oran_halftrack_gunner_4ED0A0 (004ED0A0): (key in ecx, out* in eax, value in edx) the oran_halftrack_gunner anim handle table of tunisia (the same code as LevelScript_tunisia_AnimHandles_oran_halftrack_gunner, 0x004B94D0, of TUNISIA)
void LevelScript_kasspass_AnimHandles_oran_halftrack_gunner_4ED0A0(X86Context& c) {
    if (c.ecx != 0x60D11A2Eu) {  // 004ED0A6 jz 0x004ED0F1
        if (c.ecx != 0x66022405u) {  // 004ED0AE jz 0x004ED0D6
            if (c.ecx != 0x9C25A0BEu) {  // 004ED0B6 jz 0x004ED0BB
                c.eax = 0u;  // 004ED0B8 xor eax, eax
                return Ret(c);  // 004ED0BA ret
            }
            if (c.eax != 0) {  // 004ED0BD jz 0x004ED0CD
                c.ecx = R32(0x8C8768u);  // 004ED0BF mov ecx, [0x008C8768]
                W32(c.eax, c.ecx);  // 004ED0C5 mov [eax], ecx
                c.eax = R32(0x8C8768u);  // 004ED0C7 mov eax, [0x008C8768]
                return Ret(c);  // 004ED0CC ret
            }
            W32(0x8C8768u, c.edx);  // 004ED0CD mov [0x008C8768], edx
            c.eax = c.edx;  // 004ED0D3 mov eax, edx
            return Ret(c);  // 004ED0D5 ret
        }
        if (c.eax != 0) {  // 004ED0D8 jz 0x004ED0E8
            c.edx = R32(0x8C875Cu);  // 004ED0DA mov edx, [0x008C875C]
            W32(c.eax, c.edx);  // 004ED0E0 mov [eax], edx
            c.eax = R32(0x8C875Cu);  // 004ED0E2 mov eax, [0x008C875C]
            return Ret(c);  // 004ED0E7 ret
        }
        W32(0x8C875Cu, c.edx);  // 004ED0E8 mov [0x008C875C], edx
        c.eax = c.edx;  // 004ED0EE mov eax, edx
        return Ret(c);  // 004ED0F0 ret
    }
    if (c.eax != 0) {  // 004ED0F3 jz 0x004ED103
        c.ecx = R32(0x8C8750u);  // 004ED0F5 mov ecx, [0x008C8750]
        W32(c.eax, c.ecx);  // 004ED0FB mov [eax], ecx
        c.eax = R32(0x8C8750u);  // 004ED0FD mov eax, [0x008C8750]
        return Ret(c);  // 004ED102 ret
    }
    W32(0x8C8750u, c.edx);  // 004ED103 mov [0x008C8750], edx
    c.eax = c.edx;  // 004ED109 mov eax, edx
    return Ret(c);  // 004ED10B ret
}

// LevelScript_kasserine_pass_AnimHandles_kasspass_walk_drones (004ED110): (key in ecx, out* in eax, value in edx) the kasspass_walk_drones anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_walk_drones, 0x004ECF40, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_kasspass_walk_drones(X86Context& c) {
    if (c.ecx <= 0x97001153u) {  // 004ED116 jnbe 0x004ED17B
        if (c.ecx != 0x97001153u) {  // 004ED118 jz 0x004ED160
            if (c.ecx != 0x38B194u) {  // 004ED120 jz 0x004ED145
                if (c.ecx != 0x5256B1B5u) goto loc_004ED18B;  // 004ED128 jnz 0x004ED18B
                if (c.eax != 0) {  // 004ED12C jz 0x004ED13C
                    c.ecx = R32(0x8C87A4u);  // 004ED12E mov ecx, [0x008C87A4]
                    W32(c.eax, c.ecx);  // 004ED134 mov [eax], ecx
                    c.eax = R32(0x8C87A4u);  // 004ED136 mov eax, [0x008C87A4]
                    return Ret(c);  // 004ED13B ret
                }
                W32(0x8C87A4u, c.edx);  // 004ED13C mov [0x008C87A4], edx
                c.eax = c.edx;  // 004ED142 mov eax, edx
                return Ret(c);  // 004ED144 ret
            }
            if (c.eax != 0) {  // 004ED147 jz 0x004ED157
                c.edx = R32(0x8C8774u);  // 004ED149 mov edx, [0x008C8774]
                W32(c.eax, c.edx);  // 004ED14F mov [eax], edx
                c.eax = R32(0x8C8774u);  // 004ED151 mov eax, [0x008C8774]
                return Ret(c);  // 004ED156 ret
            }
            W32(0x8C8774u, c.edx);  // 004ED157 mov [0x008C8774], edx
            c.eax = c.edx;  // 004ED15D mov eax, edx
            return Ret(c);  // 004ED15F ret
        }
        if (c.eax != 0) {  // 004ED162 jz 0x004ED172
            c.ecx = R32(0x8C8780u);  // 004ED164 mov ecx, [0x008C8780]
            W32(c.eax, c.ecx);  // 004ED16A mov [eax], ecx
            c.eax = R32(0x8C8780u);  // 004ED16C mov eax, [0x008C8780]
            return Ret(c);  // 004ED171 ret
        }
        W32(0x8C8780u, c.edx);  // 004ED172 mov [0x008C8780], edx
        c.eax = c.edx;  // 004ED178 mov eax, edx
        return Ret(c);  // 004ED17A ret
    }
    if (c.ecx == 0xC74CF208u) goto loc_004ED1A9;  // 004ED181 jz 0x004ED1A9
    if (c.ecx == 0xC74CF216u) goto loc_004ED18E;  // 004ED189 jz 0x004ED18E
loc_004ED18B:
    c.eax = 0u;  // 004ED18B xor eax, eax
    return Ret(c);  // 004ED18D ret
loc_004ED18E:
    if (c.eax != 0) {  // 004ED190 jz 0x004ED1A0
        c.edx = R32(0x8C878Cu);  // 004ED192 mov edx, [0x008C878C]
        W32(c.eax, c.edx);  // 004ED198 mov [eax], edx
        c.eax = R32(0x8C878Cu);  // 004ED19A mov eax, [0x008C878C]
        return Ret(c);  // 004ED19F ret
    }
    W32(0x8C878Cu, c.edx);  // 004ED1A0 mov [0x008C878C], edx
    c.eax = c.edx;  // 004ED1A6 mov eax, edx
    return Ret(c);  // 004ED1A8 ret
loc_004ED1A9:
    if (c.eax != 0) {  // 004ED1AB jz 0x004ED1BB
        c.ecx = R32(0x8C8798u);  // 004ED1AD mov ecx, [0x008C8798]
        W32(c.eax, c.ecx);  // 004ED1B3 mov [eax], ecx
        c.eax = R32(0x8C8798u);  // 004ED1B5 mov eax, [0x008C8798]
        return Ret(c);  // 004ED1BA ret
    }
    W32(0x8C8798u, c.edx);  // 004ED1BB mov [0x008C8798], edx
    c.eax = c.edx;  // 004ED1C1 mov eax, edx
    return Ret(c);  // 004ED1C3 ret
}

// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_KASSPASS (004ED1D0): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, 0x004ED000, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_KASSPASS(X86Context& c) {
    if (c.ecx != 0xA8185A84u) {  // 004ED1D6 jz 0x004ED1DB
        c.eax = 0u;  // 004ED1D8 xor eax, eax
        return Ret(c);  // 004ED1DA ret
    }
    if (c.eax != 0) {  // 004ED1DD jz 0x004ED1ED
        c.ecx = R32(0x8C87B0u);  // 004ED1DF mov ecx, [0x008C87B0]
        W32(c.eax, c.ecx);  // 004ED1E5 mov [eax], ecx
        c.eax = R32(0x8C87B0u);  // 004ED1E7 mov eax, [0x008C87B0]
        return Ret(c);  // 004ED1EC ret
    }
    W32(0x8C87B0u, c.edx);  // 004ED1ED mov [0x008C87B0], edx
    c.eax = c.edx;  // 004ED1F3 mov eax, edx
    return Ret(c);  // 004ED1F5 ret
}

// BroLvl_kasspass_AnimCallByNames (004ED7B0): (a, b) both names hashed (Scr_HashName) and passed with 0 to BroLvl_prologue_AnimCallByType; the result made a mask (-1 when it is not 0) and anded with the first hash (the same code as BroLvl_prologue_AnimCallByNames, 0x0041BA00, of PROLOGUE)
void BroLvl_kasspass_AnimCallByNames(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 004ED7B0 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 004ED7B3 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 004ED7B7 push esi
    Push(c, c.eax);  // 004ED7B8 push eax
    c.ecx = c.esp + 0xCu;  // 004ED7B9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004ED7BD push ecx
    W32(c.esp + 0xCu, 0x0u);  // 004ED7BE mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D890, 0x004ED7CB);  // 004ED7C6 call 0x0011D890
    c.edx = R32(c.esp + 0x1Cu);  // 004ED7CB mov edx, [esp+0x1C]
    c.esi = R32(c.eax);  // 004ED7CF mov esi, [eax]
    Push(c, c.edx);  // 004ED7D1 push edx
    c.eax = c.esp + 0x14u;  // 004ED7D2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004ED7D6 push eax
    CallAt(c, 0x0011D890, 0x004ED7DC);  // 004ED7D7 call 0x0011D890
    c.eax = R32(c.eax);  // 004ED7DC mov eax, [eax]
    Push(c, 0x0u);  // 004ED7DE push 0x00
    c.ecx = c.esp + 0x18u;  // 004ED7E0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004ED7E4 push ecx
    Push(c, c.eax);  // 004ED7E5 push eax
    Push(c, c.esi);  // 004ED7E6 push esi
    CallAt(c, 0x004ED360, 0x004ED7EC);  // 004ED7E7 call 0x004ED360
    c.ecx = R32(c.esp + 0x24u);  // 004ED7EC mov ecx, [esp+0x24]
    c.esp = c.esp + 0x20u;  // 004ED7F0 add esp, 0x20
    c.eax = 0u - c.eax;  // 004ED7F3 neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 004ED7F5 sbb eax, eax (the carry of the neg: the value was not 0)
    c.eax = c.eax & c.ecx;  // 004ED7F7 and eax, ecx
    c.esi = Pop(c);  // 004ED7F9 pop esi
    c.esp = c.esp + 0x8u;  // 004ED7FA add esp, 0x08
    return Ret(c);  // 004ED7FD ret
}

// BroLvl_kasspass_SetGoalAndCall9228D4 (004EDB90): 0x922B90 and 0x9228D4 on the entity; the script interface's 0x922B90, 0x9228D4 (the same code as BroLvl_kasspass_SetGoalAndCall9228D4, 0x004ED830, of KASSPASS)
void BroLvl_kasspass_SetGoalAndCall9228D4(X86Context& c) {
    Push(c, c.esi);  // 004EDB90 push esi
    c.esi = R32(c.esp + 0x8u);  // 004EDB91 mov esi, [esp+0x08]
    Push(c, c.esi);  // 004EDB95 push esi
    CallAt(c, R32(0x922B90u), 0x004EDB9C);  // 004EDB96 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004EDB9C add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 004EDBA1 jle 0x004EDBAD
        Push(c, c.esi);  // 004EDBA3 push esi
        CallAt(c, R32(0x9228D4u), 0x004EDBAA);  // 004EDBA4 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 004EDBAA add esp, 0x04
    }
    c.esi = Pop(c);  // 004EDBAD pop esi
    return Ret(c);  // 004EDBAE ret
}

// BroLvl_kasspass_Event3TankwaitFlak2_Notify (004EF850): a piece of FUN_004b4f10 (+0xA0); 0x9221A4 on the level object; the script interface's 0x9221A4 (the same code as BroLvl_tunisia_Event3TankwaitFlak2_Notify, 0x004B4FB0, of TUNISIA)
void BroLvl_kasspass_Event3TankwaitFlak2_Notify(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 004EF850 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004EF857 jz 0x004EF86E
        c.eax = c.eax + 0x4u;  // 004EF859 add eax, 0x04
        c.eax = R32(c.eax);  // 004EF85C mov eax, [eax]
        Push(c, 0xD50893A0u);  // 004EF85E push 0xD50893A0
        Push(c, c.eax);  // 004EF863 push eax
        CallAt(c, R32(0x9221A4u), 0x004EF86A);  // 004EF864 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004EF86A add esp, 0x08
        return Ret(c);  // 004EF86D ret
    }
    c.eax = 0u;  // 004EF86E xor eax, eax
    c.eax = R32(c.eax);  // 004EF870 mov eax, [eax]
    Push(c, 0xD50893A0u);  // 004EF872 push 0xD50893A0
    Push(c, c.eax);  // 004EF877 push eax
    CallAt(c, R32(0x9221A4u), 0x004EF87E);  // 004EF878 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004EF87E add esp, 0x08
    return Ret(c);  // 004EF881 ret
}

// BroLvl_kasspass_Event3TankwaitFlak2_Notify_4F0F90 (004F0F90): a piece of FUN_004b4f10 (+0xA0); 0x9221A4 on the level object; the script interface's 0x9221A4 (the same code as BroLvl_tunisia_Event3TankwaitFlak2_Notify, 0x004B4FB0, of TUNISIA)
void BroLvl_kasspass_Event3TankwaitFlak2_Notify_4F0F90(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 004F0F90 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F0F97 jz 0x004F0FAE
        c.eax = c.eax + 0x4u;  // 004F0F99 add eax, 0x04
        c.eax = R32(c.eax);  // 004F0F9C mov eax, [eax]
        Push(c, 0xF59758F2u);  // 004F0F9E push 0xF59758F2
        Push(c, c.eax);  // 004F0FA3 push eax
        CallAt(c, R32(0x9221A4u), 0x004F0FAA);  // 004F0FA4 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004F0FAA add esp, 0x08
        return Ret(c);  // 004F0FAD ret
    }
    c.eax = 0u;  // 004F0FAE xor eax, eax
    c.eax = R32(c.eax);  // 004F0FB0 mov eax, [eax]
    Push(c, 0xF59758F2u);  // 004F0FB2 push 0xF59758F2
    Push(c, c.eax);  // 004F0FB7 push eax
    CallAt(c, R32(0x9221A4u), 0x004F0FBE);  // 004F0FB8 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F0FBE add esp, 0x08
    return Ret(c);  // 004F0FC1 ret
}

// BroLvl_kasspass_Event3TankwaitFlak2_Notify_4F2500 (004F2500): a piece of FUN_004b4f10 (+0xA0); 0x9221A4 on the level object; the script interface's 0x9221A4 (the same code as BroLvl_tunisia_Event3TankwaitFlak2_Notify, 0x004B4FB0, of TUNISIA)
void BroLvl_kasspass_Event3TankwaitFlak2_Notify_4F2500(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 004F2500 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F2507 jz 0x004F251E
        c.eax = c.eax + 0x4u;  // 004F2509 add eax, 0x04
        c.eax = R32(c.eax);  // 004F250C mov eax, [eax]
        Push(c, 0xA1767B13u);  // 004F250E push 0xA1767B13
        Push(c, c.eax);  // 004F2513 push eax
        CallAt(c, R32(0x9221A4u), 0x004F251A);  // 004F2514 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004F251A add esp, 0x08
        return Ret(c);  // 004F251D ret
    }
    c.eax = 0u;  // 004F251E xor eax, eax
    c.eax = R32(c.eax);  // 004F2520 mov eax, [eax]
    Push(c, 0xA1767B13u);  // 004F2522 push 0xA1767B13
    Push(c, c.eax);  // 004F2527 push eax
    CallAt(c, R32(0x9221A4u), 0x004F252E);  // 004F2528 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F252E add esp, 0x08
    return Ret(c);  // 004F2531 ret
}

// AllocAndConstruct_Catch_KASSPASS (0052FE28): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_KASSPASS(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 0052FE28 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 0052FE2B push eax
    CallAt(c, 0x002F5E10, 0x0052FE31);  // 0052FE2C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0052FE31 add esp, 0x04
    Push(c, 0x0u);  // 0052FE34 push 0x00
    Push(c, 0x0u);  // 0052FE36 push 0x00
    CallAt(c, 0x001F2302, 0x0052FE3D);  // 0052FE38 call 0x001F2302
    x86_trap(c, 0x52FE3D, "int3");  // 0052FE3D int3
}

// LevelScript_kasspass_ModuleEntry (0052B580): the level module's entry: the engine's interface table (the second argument) called to register it, the script interface slots (0x922140) and the object callbacks set (Scr_SetObjectCallbacks), the level's functions stored in the table and the anim names (anim_main_*) registered (the same code as LevelScript_prologue_ModuleEntry, 0x004588D0, of PROLOGUE)
void LevelScript_kasspass_ModuleEntry(X86Context& c) {
    Push(c, c.esi);  // 0052B580 push esi
    c.esi = R32(c.esp + 0xCu);  // 0052B581 mov esi, [esp+0x0C]
    CallAt(c, R32(c.esi + 0x90u), 0x0052B58B);  // 0052B585 call [esi+0x90]
    c.eax = R32(c.esp + 0x8u);  // 0052B58B mov eax, [esp+0x08]
    Push(c, 0x9Cu);  // 0052B58F push 0x9C
    W32(c.eax, 0x922140u);  // 0052B594 mov dword ptr [eax], 0x922140
    Push(c, 0xD1Cu);  // 0052B59A push 0xD1C
    W8(0x922164u, uint8_t(0x0u));  // 0052B59F mov byte ptr [0x00922164], 0x00
    CallAt(c, R32(c.esi), 0x0052B5A8);  // 0052B5A6 call [esi]
    Push(c, c.esi);  // 0052B5A8 push esi
    W32(0x922E70u, 0x511860u);  // 0052B5A9 mov dword ptr [0x00922E70], 0x511860
    CallAt(c, 0x0011F180, 0x0052B5B8);  // 0052B5B3 call 0x0011F180
    Push(c, c.esi);  // 0052B5B8 push esi
    CallAt(c, 0x00520260, 0x0052B5BE);  // 0052B5B9 call 0x00520260
    Push(c, 0x1DCCA0u);  // 0052B5BE push 0x1DCCA0
    Push(c, 0x83A884u);  // 0052B5C3 push 0x83A884
    W32(c.esi + 0x74u, 0x4ED350u);  // 0052B5C8 mov dword ptr [esi+0x74], 0x4ED350
    W32(c.esi + 0x58u, 0x4ED760u);  // 0052B5CF mov dword ptr [esi+0x58], 0x4ED760
    W32(c.esi + 0x5Cu, 0x4ED4F0u);  // 0052B5D6 mov dword ptr [esi+0x5C], 0x4ED4F0
    W32(c.esi + 0x60u, 0x4ED680u);  // 0052B5DD mov dword ptr [esi+0x60], 0x4ED680
    W32(c.esi + 0x54u, 0x4ED500u);  // 0052B5E4 mov dword ptr [esi+0x54], 0x4ED500
    W32(c.esi + 0x68u, 0x4ED790u);  // 0052B5EB mov dword ptr [esi+0x68], 0x4ED790
    W32(c.esi + 0x64u, 0x4ED7A0u);  // 0052B5F2 mov dword ptr [esi+0x64], 0x4ED7A0
    W32(c.esi + 0x6Cu, 0x4ED7B0u);  // 0052B5F9 mov dword ptr [esi+0x6C], 0x4ED7B0
    W32(c.esi + 0x70u, 0x4ED4E0u);  // 0052B600 mov dword ptr [esi+0x70], 0x4ED4E0
    W32(c.esi + 0x88u, 0x4ED800u);  // 0052B607 mov dword ptr [esi+0x88], 0x4ED800
    W32(c.esi + 0x8Cu, 0x520D90u);  // 0052B611 mov dword ptr [esi+0x8C], 0x520D90
    W32(c.esi + 0x84u, 0x1ACC10u);  // 0052B61B mov dword ptr [esi+0x84], 0x1ACC10
    W32(c.esi + 0x80u, 0x52A470u);  // 0052B625 mov dword ptr [esi+0x80], 0x52A470
    CallAt(c, R32(c.esi + 0x94u), 0x0052B635);  // 0052B62F call [esi+0x94]
    Push(c, 0x1DD850u);  // 0052B635 push 0x1DD850
    Push(c, 0x83A870u);  // 0052B63A push 0x83A870
    CallAt(c, R32(c.esi + 0x94u), 0x0052B645);  // 0052B63F call [esi+0x94]
    Push(c, 0x1DCCD0u);  // 0052B645 push 0x1DCCD0
    Push(c, 0x83A850u);  // 0052B64A push 0x83A850
    CallAt(c, R32(c.esi + 0x94u), 0x0052B655);  // 0052B64F call [esi+0x94]
    Push(c, 0x1DE940u);  // 0052B655 push 0x1DE940
    Push(c, 0x83A834u);  // 0052B65A push 0x83A834
    CallAt(c, R32(c.esi + 0x94u), 0x0052B665);  // 0052B65F call [esi+0x94]
    Push(c, 0x1D96D0u);  // 0052B665 push 0x1D96D0
    Push(c, 0x83A818u);  // 0052B66A push 0x83A818
    CallAt(c, R32(c.esi + 0x94u), 0x0052B675);  // 0052B66F call [esi+0x94]
    Push(c, 0x1DCCF0u);  // 0052B675 push 0x1DCCF0
    Push(c, 0x83A800u);  // 0052B67A push 0x83A800
    CallAt(c, R32(c.esi + 0x94u), 0x0052B685);  // 0052B67F call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0052B685 add esp, 0x40
    Push(c, 0x1DD870u);  // 0052B688 push 0x1DD870
    Push(c, 0x83A7E8u);  // 0052B68D push 0x83A7E8
    CallAt(c, R32(c.esi + 0x94u), 0x0052B698);  // 0052B692 call [esi+0x94]
    Push(c, 0x1DE960u);  // 0052B698 push 0x1DE960
    Push(c, 0x83A7D0u);  // 0052B69D push 0x83A7D0
    CallAt(c, R32(c.esi + 0x94u), 0x0052B6A8);  // 0052B6A2 call [esi+0x94]
    Push(c, 0x1DD890u);  // 0052B6A8 push 0x1DD890
    Push(c, 0x83A7B8u);  // 0052B6AD push 0x83A7B8
    CallAt(c, R32(c.esi + 0x94u), 0x0052B6B8);  // 0052B6B2 call [esi+0x94]
    Push(c, 0x1DD8B0u);  // 0052B6B8 push 0x1DD8B0
    Push(c, 0x83A7A0u);  // 0052B6BD push 0x83A7A0
    CallAt(c, R32(c.esi + 0x94u), 0x0052B6C8);  // 0052B6C2 call [esi+0x94]
    Push(c, 0x1D96F0u);  // 0052B6C8 push 0x1D96F0
    Push(c, 0x83A784u);  // 0052B6CD push 0x83A784
    CallAt(c, R32(c.esi + 0x94u), 0x0052B6D8);  // 0052B6D2 call [esi+0x94]
    Push(c, 0x1D9710u);  // 0052B6D8 push 0x1D9710
    Push(c, 0x83A768u);  // 0052B6DD push 0x83A768
    CallAt(c, R32(c.esi + 0x94u), 0x0052B6E8);  // 0052B6E2 call [esi+0x94]
    Push(c, 0x1D9730u);  // 0052B6E8 push 0x1D9730
    Push(c, 0x83A758u);  // 0052B6ED push 0x83A758
    CallAt(c, R32(c.esi + 0x94u), 0x0052B6F8);  // 0052B6F2 call [esi+0x94]
    Push(c, 0x1C79E0u);  // 0052B6F8 push 0x1C79E0
    Push(c, 0x83A738u);  // 0052B6FD push 0x83A738
    CallAt(c, R32(c.esi + 0x94u), 0x0052B708);  // 0052B702 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0052B708 add esp, 0x40
    Push(c, 0x1CDB10u);  // 0052B70B push 0x1CDB10
    Push(c, 0x83A728u);  // 0052B710 push 0x83A728
    CallAt(c, R32(c.esi + 0x94u), 0x0052B71B);  // 0052B715 call [esi+0x94]
    Push(c, 0x1E3DA0u);  // 0052B71B push 0x1E3DA0
    Push(c, 0x83A714u);  // 0052B720 push 0x83A714
    CallAt(c, R32(c.esi + 0x94u), 0x0052B72B);  // 0052B725 call [esi+0x94]
    Push(c, 0x1E3C60u);  // 0052B72B push 0x1E3C60
    Push(c, 0x83A704u);  // 0052B730 push 0x83A704
    CallAt(c, R32(c.esi + 0x94u), 0x0052B73B);  // 0052B735 call [esi+0x94]
    Push(c, 0x1DCD10u);  // 0052B73B push 0x1DCD10
    Push(c, 0x83A6F4u);  // 0052B740 push 0x83A6F4
    CallAt(c, R32(c.esi + 0x94u), 0x0052B74B);  // 0052B745 call [esi+0x94]
    Push(c, 0x1CDB30u);  // 0052B74B push 0x1CDB30
    Push(c, 0x83A6E0u);  // 0052B750 push 0x83A6E0
    CallAt(c, R32(c.esi + 0x94u), 0x0052B75B);  // 0052B755 call [esi+0x94]
    Push(c, 0x1C25F0u);  // 0052B75B push 0x1C25F0
    Push(c, 0x83A6C8u);  // 0052B760 push 0x83A6C8
    CallAt(c, R32(c.esi + 0x94u), 0x0052B76B);  // 0052B765 call [esi+0x94]
    Push(c, 0x1ACAC0u);  // 0052B76B push 0x1ACAC0
    Push(c, 0x83A6ACu);  // 0052B770 push 0x83A6AC
    CallAt(c, R32(c.esi + 0x94u), 0x0052B77B);  // 0052B775 call [esi+0x94]
    Push(c, 0x1C7A00u);  // 0052B77B push 0x1C7A00
    Push(c, 0x83A69Cu);  // 0052B780 push 0x83A69C
    CallAt(c, R32(c.esi + 0x94u), 0x0052B78B);  // 0052B785 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0052B78B add esp, 0x40
    Push(c, 0x1C7A40u);  // 0052B78E push 0x1C7A40
    Push(c, 0x7F8C78u);  // 0052B793 push 0x7F8C78
    CallAt(c, R32(c.esi + 0x94u), 0x0052B79E);  // 0052B798 call [esi+0x94]
    Push(c, 0x1C7A70u);  // 0052B79E push 0x1C7A70
    Push(c, 0x7F8C6Cu);  // 0052B7A3 push 0x7F8C6C
    CallAt(c, R32(c.esi + 0x94u), 0x0052B7AE);  // 0052B7A8 call [esi+0x94]
    Push(c, 0x1C2610u);  // 0052B7AE push 0x1C2610
    Push(c, 0x7F8C5Cu);  // 0052B7B3 push 0x7F8C5C
    CallAt(c, R32(c.esi + 0x94u), 0x0052B7BE);  // 0052B7B8 call [esi+0x94]
    Push(c, 0x1C2640u);  // 0052B7BE push 0x1C2640
    Push(c, 0x7F8C4Cu);  // 0052B7C3 push 0x7F8C4C
    CallAt(c, R32(c.esi + 0x94u), 0x0052B7CE);  // 0052B7C8 call [esi+0x94]
    Push(c, 0x1C7AA0u);  // 0052B7CE push 0x1C7AA0
    Push(c, 0x7F8C3Cu);  // 0052B7D3 push 0x7F8C3C
    CallAt(c, R32(c.esi + 0x94u), 0x0052B7DE);  // 0052B7D8 call [esi+0x94]
    Push(c, 0x1836A0u);  // 0052B7DE push 0x1836A0
    Push(c, 0x83A5F0u);  // 0052B7E3 push 0x83A5F0
    CallAt(c, R32(c.esi + 0x94u), 0x0052B7EE);  // 0052B7E8 call [esi+0x94]
    Push(c, 0x1836C0u);  // 0052B7EE push 0x1836C0
    Push(c, 0x83A5C0u);  // 0052B7F3 push 0x83A5C0
    CallAt(c, R32(c.esi + 0x94u), 0x0052B7FE);  // 0052B7F8 call [esi+0x94]
    Push(c, 0x1836E0u);  // 0052B7FE push 0x1836E0
    Push(c, 0x83A4FCu);  // 0052B803 push 0x83A4FC
    CallAt(c, R32(c.esi + 0x94u), 0x0052B80E);  // 0052B808 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0052B80E add esp, 0x40
    Push(c, 0x1B8D80u);  // 0052B811 push 0x1B8D80
    Push(c, 0x7F8C30u);  // 0052B816 push 0x7F8C30
    CallAt(c, R32(c.esi + 0x94u), 0x0052B821);  // 0052B81B call [esi+0x94]
    Push(c, 0x1B8D60u);  // 0052B821 push 0x1B8D60
    Push(c, 0x7F8C24u);  // 0052B826 push 0x7F8C24
    CallAt(c, R32(c.esi + 0x94u), 0x0052B831);  // 0052B82B call [esi+0x94]
    Push(c, 0x1B8C80u);  // 0052B831 push 0x1B8C80
    Push(c, 0x7F8C18u);  // 0052B836 push 0x7F8C18
    CallAt(c, R32(c.esi + 0x94u), 0x0052B841);  // 0052B83B call [esi+0x94]
    Push(c, 0x1B8CA0u);  // 0052B841 push 0x1B8CA0
    Push(c, 0x7F8C08u);  // 0052B846 push 0x7F8C08
    CallAt(c, R32(c.esi + 0x94u), 0x0052B851);  // 0052B84B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 0052B851 push 0x1B8D00
    Push(c, 0x7F8BFCu);  // 0052B856 push 0x7F8BFC
    CallAt(c, R32(c.esi + 0x94u), 0x0052B861);  // 0052B85B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 0052B861 push 0x1B8D00
    Push(c, 0x7F8BECu);  // 0052B866 push 0x7F8BEC
    CallAt(c, R32(c.esi + 0x94u), 0x0052B871);  // 0052B86B call [esi+0x94]
    Push(c, 0x1B8D20u);  // 0052B871 push 0x1B8D20
    Push(c, 0x7F8BDCu);  // 0052B876 push 0x7F8BDC
    CallAt(c, R32(c.esi + 0x94u), 0x0052B881);  // 0052B87B call [esi+0x94]
    Push(c, 0x1B8D40u);  // 0052B881 push 0x1B8D40
    Push(c, 0x7F8BC8u);  // 0052B886 push 0x7F8BC8
    CallAt(c, R32(c.esi + 0x94u), 0x0052B891);  // 0052B88B call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0052B891 add esp, 0x40
    Push(c, 0x1B8E00u);  // 0052B894 push 0x1B8E00
    Push(c, 0x7F8BBCu);  // 0052B899 push 0x7F8BBC
    CallAt(c, R32(c.esi + 0x94u), 0x0052B8A4);  // 0052B89E call [esi+0x94]
    Push(c, 0x1B8C60u);  // 0052B8A4 push 0x1B8C60
    Push(c, 0x7F8BACu);  // 0052B8A9 push 0x7F8BAC
    CallAt(c, R32(c.esi + 0x94u), 0x0052B8B4);  // 0052B8AE call [esi+0x94]
    Push(c, 0x1B8E80u);  // 0052B8B4 push 0x1B8E80
    Push(c, 0x7F8BA0u);  // 0052B8B9 push 0x7F8BA0
    CallAt(c, R32(c.esi + 0x94u), 0x0052B8C4);  // 0052B8BE call [esi+0x94]
    Push(c, 0x1B8CC0u);  // 0052B8C4 push 0x1B8CC0
    Push(c, 0x7F8B90u);  // 0052B8C9 push 0x7F8B90
    CallAt(c, R32(c.esi + 0x94u), 0x0052B8D4);  // 0052B8CE call [esi+0x94]
    Push(c, 0x1B8CE0u);  // 0052B8D4 push 0x1B8CE0
    Push(c, 0x7F8B80u);  // 0052B8D9 push 0x7F8B80
    CallAt(c, R32(c.esi + 0x94u), 0x0052B8E4);  // 0052B8DE call [esi+0x94]
    Push(c, 0x1B8DC0u);  // 0052B8E4 push 0x1B8DC0
    Push(c, 0x7F8B74u);  // 0052B8E9 push 0x7F8B74
    CallAt(c, R32(c.esi + 0x94u), 0x0052B8F4);  // 0052B8EE call [esi+0x94]
    Push(c, 0x1B8DE0u);  // 0052B8F4 push 0x1B8DE0
    Push(c, 0x7F8B68u);  // 0052B8F9 push 0x7F8B68
    CallAt(c, R32(c.esi + 0x94u), 0x0052B904);  // 0052B8FE call [esi+0x94]
    Push(c, 0x1B8E60u);  // 0052B904 push 0x1B8E60
    Push(c, 0x7F8B5Cu);  // 0052B909 push 0x7F8B5C
    CallAt(c, R32(c.esi + 0x94u), 0x0052B914);  // 0052B90E call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0052B914 add esp, 0x40
    Push(c, 0x1B8E20u);  // 0052B917 push 0x1B8E20
    Push(c, 0x7F8B54u);  // 0052B91C push 0x7F8B54
    CallAt(c, R32(c.esi + 0x94u), 0x0052B927);  // 0052B921 call [esi+0x94]
    Push(c, 0x1B8DA0u);  // 0052B927 push 0x1B8DA0
    Push(c, 0x7F8B44u);  // 0052B92C push 0x7F8B44
    CallAt(c, R32(c.esi + 0x94u), 0x0052B937);  // 0052B931 call [esi+0x94]
    Push(c, 0x1B8E40u);  // 0052B937 push 0x1B8E40
    Push(c, 0x7F8B38u);  // 0052B93C push 0x7F8B38
    CallAt(c, R32(c.esi + 0x94u), 0x0052B947);  // 0052B941 call [esi+0x94]
    Push(c, 0x1B8EA0u);  // 0052B947 push 0x1B8EA0
    Push(c, 0x7F8B2Cu);  // 0052B94C push 0x7F8B2C
    CallAt(c, R32(c.esi + 0x94u), 0x0052B957);  // 0052B951 call [esi+0x94]
    c.esp = c.esp + 0x20u;  // 0052B957 add esp, 0x20
    c.eax = 0x52B440u;  // 0052B95A mov eax, 0x52B440
    c.esi = Pop(c);  // 0052B95F pop esi
    return Ret(c);  // 0052B960 ret
}

// AllocAndConstruct_Catch_KASSPASS_52D838 (0052D838): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_KASSPASS_52D838(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 0052D838 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 0052D83B push eax
    CallAt(c, 0x002F5E10, 0x0052D841);  // 0052D83C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0052D841 add esp, 0x04
    Push(c, 0x0u);  // 0052D844 push 0x00
    Push(c, 0x0u);  // 0052D846 push 0x00
    CallAt(c, 0x001F2302, 0x0052D84D);  // 0052D848 call 0x001F2302
    x86_trap(c, 0x52D84D, "int3");  // 0052D84D int3
}

// HashMap_Find_KASSPASS (0052DB90): (ecx map, out, key; ret 8) the node holding key, or the end when there is none (the same code as HashMap_Find_PROLOGUE, 0x0045E6D0, of PROLOGUE)
void HashMap_Find_KASSPASS(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0052DB90 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0052DB91 mov eax, [esp+0x0C]
    c.edx = R32(c.ecx + 0x20u);  // 0052DB95 mov edx, [ecx+0x20]
    Push(c, c.esi);  // 0052DB98 push esi
    c.esi = R32(c.eax);  // 0052DB99 mov esi, [eax]
    c.eax = c.esi;  // 0052DB9B mov eax, esi
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0052DB9D xor eax, 0xDEADBEEF
    Push(c, c.edi);  // 0052DBA2 push edi
    c.edi = R32(c.ecx + 0x24u);  // 0052DBA3 mov edi, [ecx+0x24]
    c.eax = c.eax & c.edx;  // 0052DBA6 and eax, edx
    if (c.edi <= c.eax) {  // 0052DBAA jnbe 0x0052DBB5
        c.edx = c.edx >> 1u;  // 0052DBAC shr edx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0052DBAE or edi, 0xFFFFFFFF
        c.edi = c.edi - c.edx;  // 0052DBB1 sub edi, edx
        c.eax = c.eax + c.edi;  // 0052DBB3 add eax, edi
    }
    c.edx = R32(c.ecx + 0x14u);  // 0052DBB5 mov edx, [ecx+0x14]
    c.edi = R32(c.edx + c.eax * 4 + 0x4u);  // 0052DBB8 mov edi, [edx+eax*4+0x04]
    c.edx = c.edx + c.eax * 4;  // 0052DBBC lea edx, [edx+eax*4]
    c.eax = R32(c.edx);  // 0052DBBF mov eax, [edx]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 0052DBC3 mov [esp+0x14], eax
    if (ua == ub) goto loc_0052DBDF;  // 0052DBC7 jz 0x0052DBDF
    c.edx = c.edi;  // 0052DBC9 mov edx, edi
    goto loc_0052DBD0;  // 0052DBCB jmp 0x0052DBD0
loc_0052DBD0:
    if (R32(c.eax + 0x8u) >= c.esi) goto loc_0052DBEE;  // 0052DBD3 jnb 0x0052DBEE
    c.eax = R32(c.eax);  // 0052DBD5 mov eax, [eax]
    if (c.eax != c.edx) goto loc_0052DBD0;  // 0052DBD9 jnz 0x0052DBD0
    W32(c.esp + 0x14u, c.eax);  // 0052DBDB mov [esp+0x14], eax
loc_0052DBDF:
    c.edx = R32(c.ecx + 0x8u);  // 0052DBDF mov edx, [ecx+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0052DBE2 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0052DBE6 pop edi
    W32(c.eax, c.edx);  // 0052DBE7 mov [eax], edx
    c.esi = Pop(c);  // 0052DBE9 pop esi
    c.ecx = Pop(c);  // 0052DBEA pop ecx
    return Ret(c, 0x8);  // 0052DBEB ret 0x08
loc_0052DBEE:
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 0052DBF1 mov [esp+0x14], eax
    if (ua < ub) {  // 0052DBF5 jnb 0x0052DC10
        c.eax = R32(c.ecx + 0x8u);  // 0052DBF7 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 0052DBFA mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 0052DBFE lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 0052DC02 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 0052DC04 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0052DC08 pop edi
        W32(c.eax, c.ecx);  // 0052DC09 mov [eax], ecx
        c.esi = Pop(c);  // 0052DC0B pop esi
        c.ecx = Pop(c);  // 0052DC0C pop ecx
        return Ret(c, 0x8);  // 0052DC0D ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 0052DC10 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 0052DC14 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 0052DC16 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0052DC1A pop edi
    W32(c.eax, c.ecx);  // 0052DC1B mov [eax], ecx
    c.esi = Pop(c);  // 0052DC1D pop esi
    c.ecx = Pop(c);  // 0052DC1E pop ecx
    return Ret(c, 0x8);  // 0052DC1F ret 0x08
}

// HashMap_Find_KASSPASS_Loop (0052DBCD): the loop of HashMap_Find_PROLOGUE: the bucket's nodes walked while their key is less than esi, then the key checked (the same code as HashMap_Find_PROLOGUE_Loop, 0x0045E70D, of PROLOGUE)
void HashMap_Find_KASSPASS_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0052DBCD lea ecx, [ecx]
loc_0052DBD0:
    if (R32(c.eax + 0x8u) < c.esi) {  // 0052DBD3 jnb 0x0052DBEE
        c.eax = R32(c.eax);  // 0052DBD5 mov eax, [eax]
        if (c.eax != c.edx) goto loc_0052DBD0;  // 0052DBD9 jnz 0x0052DBD0
        W32(c.esp + 0x14u, c.eax);  // 0052DBDB mov [esp+0x14], eax
        c.edx = R32(c.ecx + 0x8u);  // 0052DBDF mov edx, [ecx+0x08]
        c.eax = R32(c.esp + 0x10u);  // 0052DBE2 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0052DBE6 pop edi
        W32(c.eax, c.edx);  // 0052DBE7 mov [eax], edx
        c.esi = Pop(c);  // 0052DBE9 pop esi
        c.ecx = Pop(c);  // 0052DBEA pop ecx
        return Ret(c, 0x8);  // 0052DBEB ret 0x08
    }
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 0052DBF1 mov [esp+0x14], eax
    if (ua < ub) {  // 0052DBF5 jnb 0x0052DC10
        c.eax = R32(c.ecx + 0x8u);  // 0052DBF7 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 0052DBFA mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 0052DBFE lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 0052DC02 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 0052DC04 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0052DC08 pop edi
        W32(c.eax, c.ecx);  // 0052DC09 mov [eax], ecx
        c.esi = Pop(c);  // 0052DC0B pop esi
        c.ecx = Pop(c);  // 0052DC0C pop ecx
        return Ret(c, 0x8);  // 0052DC0D ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 0052DC10 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 0052DC14 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 0052DC16 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0052DC1A pop edi
    W32(c.eax, c.ecx);  // 0052DC1B mov [eax], ecx
    c.esi = Pop(c);  // 0052DC1D pop esi
    c.ecx = Pop(c);  // 0052DC1E pop ecx
    return Ret(c, 0x8);  // 0052DC1F ret 0x08
}

// std_list_BuyNodeKeyArray_Catch_KASSPASS (0052DE5E): a catch block of std_list_BuyNodeKeyArray_PROLOGUE: the node freed (Scr_Free) and the exception thrown on (the same code as std_list_BuyNodeKeyArray_Catch, 0x0045EAAE, of PROLOGUE)
void std_list_BuyNodeKeyArray_Catch_KASSPASS(X86Context& c) {
    c.edx = R32(c.ebp - 0x14u);  // 0052DE5E mov edx, [ebp-0x14]
    Push(c, c.edx);  // 0052DE61 push edx
    CallAt(c, 0x002F5E10, 0x0052DE67);  // 0052DE62 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0052DE67 add esp, 0x04
    c.edx = 0u;  // 0052DE6A xor edx, edx
    Push(c, c.edx);  // 0052DE6C push edx
    Push(c, c.edx);  // 0052DE6D push edx
    CallAt(c, 0x001F2302, 0x0052DE73);  // 0052DE6E call 0x001F2302
    x86_trap(c, 0x52DE73, "int3");  // 0052DE73 int3
}

// std_list_BuyNodeKeyArray_Catch_KASSPASS_52DF3E (0052DF3E): a catch block of std_list_BuyNodeKeyArray_PROLOGUE: the node freed (Scr_Free) and the exception thrown on (the same code as std_list_BuyNodeKeyArray_Catch, 0x0045EAAE, of PROLOGUE)
void std_list_BuyNodeKeyArray_Catch_KASSPASS_52DF3E(X86Context& c) {
    c.edx = R32(c.ebp - 0x14u);  // 0052DF3E mov edx, [ebp-0x14]
    Push(c, c.edx);  // 0052DF41 push edx
    CallAt(c, 0x002F5E10, 0x0052DF47);  // 0052DF42 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0052DF47 add esp, 0x04
    c.edx = 0u;  // 0052DF4A xor edx, edx
    Push(c, c.edx);  // 0052DF4C push edx
    Push(c, c.edx);  // 0052DF4D push edx
    CallAt(c, 0x001F2302, 0x0052DF53);  // 0052DF4E call 0x001F2302
    x86_trap(c, 0x52DF53, "int3");  // 0052DF53 int3
}

// std_vector_InsertN4_KASSPASS (0052E0E0): (ecx vector of words, where, n, value*; ret 0xC) n copies of the value inserted at where, the block regrown when needed (std_vector_Xlen_PROLOGUE past the maximum) (the same code as std_vector_InsertN4_PROLOGUE, 0x0045ECC0, of PROLOGUE)
void std_vector_InsertN4_KASSPASS(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0052E0E0 push ebp
    c.ebp = c.esp;  // 0052E0E1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0052E0E3 push 0xFFFFFFFF
    Push(c, 0x349280u);  // 0052E0E5 push 0x349280
    c.eax = R32(c.fs_base);  // 0052E0EA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052E0F0 push eax
    W32(c.fs_base, c.esp);  // 0052E0F1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0052E0F8 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 0052E0FB mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 0052E0FE push ebx
    Push(c, c.esi);  // 0052E0FF push esi
    c.esi = c.ecx;  // 0052E100 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 0052E102 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 0052E107 mov ecx, [eax]
    Push(c, c.edi);  // 0052E109 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0052E10A mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 0052E10D mov [ebp+0x10], ecx
    if (ua == 0) {  // 0052E110 jnz 0x0052E116
        c.eax = 0u;  // 0052E112 xor eax, eax
        goto loc_0052E11E;  // 0052E114 jmp 0x0052E11E
    }
    c.eax = R32(c.esi + 0xCu);  // 0052E116 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 0052E119 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052E11B sar eax, 0x02
loc_0052E11E:
    c.ebx = R32(c.ebp + 0xCu);  // 0052E11E mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_0052E313;  // 0052E123 jz 0x0052E313
    if (c.edx == 0) {  // 0052E12B jnz 0x0052E131
        c.ecx = 0u;  // 0052E12D xor ecx, ecx
        goto loc_0052E139;  // 0052E12F jmp 0x0052E139
    }
    c.ecx = R32(c.esi + 0x8u);  // 0052E131 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0052E134 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0052E136 sar ecx, 0x02
loc_0052E139:
    c.edi = 0x3FFFFFFFu;  // 0052E139 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0052E13E sub edi, ecx
    if (c.edi < c.ebx) {  // 0052E142 jnb 0x0052E14B
        c.ecx = c.esi;  // 0052E144 mov ecx, esi
        CallAt(c, 0x0045EB70, 0x0052E14B);  // 0052E146 call 0x0045EB70
    }
    if (c.edx == 0) {  // 0052E14D jnz 0x0052E153
        c.ecx = 0u;  // 0052E14F xor ecx, ecx
        goto loc_0052E15B;  // 0052E151 jmp 0x0052E15B
    }
    c.ecx = R32(c.esi + 0x8u);  // 0052E153 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0052E156 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0052E158 sar ecx, 0x02
loc_0052E15B:
    c.ecx = c.ecx + c.ebx;  // 0052E15B add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0052E266;  // 0052E15F jnb 0x0052E266
    c.ecx = c.eax;  // 0052E165 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 0052E167 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 0052E169 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0052E16E sub edi, ecx
    if (c.edi < c.eax) {  // 0052E172 jnb 0x0052E178
        c.eax = 0u;  // 0052E174 xor eax, eax
        goto loc_0052E17A;  // 0052E176 jmp 0x0052E17A
    }
    c.eax = c.eax + c.ecx;  // 0052E178 add eax, ecx
loc_0052E17A:
    if (c.edx == 0) {  // 0052E17C jnz 0x0052E182
        c.ecx = 0u;  // 0052E17E xor ecx, ecx
        goto loc_0052E18A;  // 0052E180 jmp 0x0052E18A
    }
    c.ecx = R32(c.esi + 0x8u);  // 0052E182 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0052E185 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0052E187 sar ecx, 0x02
loc_0052E18A:
    c.ecx = c.ecx + c.ebx;  // 0052E18A add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0052E1A2;  // 0052E18E jnb 0x0052E1A2
    if (c.edx == 0) {  // 0052E192 jnz 0x0052E198
        c.eax = 0u;  // 0052E194 xor eax, eax
        goto loc_0052E1A0;  // 0052E196 jmp 0x0052E1A0
    }
    c.eax = R32(c.esi + 0x8u);  // 0052E198 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 0052E19B sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052E19D sar eax, 0x02
loc_0052E1A0:
    c.eax = c.eax + c.ebx;  // 0052E1A0 add eax, ebx
loc_0052E1A2:
    c.eax = c.eax << 2u;  // 0052E1A2 shl eax, 0x02
    Push(c, 0x4u);  // 0052E1A5 push 0x04
    Push(c, c.eax);  // 0052E1A7 push eax
    W32(c.ebp - 0x14u, c.eax);  // 0052E1A8 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x0052E1B0);  // 0052E1AB call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 0052E1B0 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 0052E1B3 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 0052E1B6 push edx
    c.edi = c.eax;  // 0052E1B7 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 0052E1B9 mov eax, [esi+0x04]
    Push(c, c.esi);  // 0052E1BC push esi
    Push(c, c.edi);  // 0052E1BD push edi
    Push(c, c.ecx);  // 0052E1BE push ecx
    Push(c, c.eax);  // 0052E1BF push eax
    W32(c.ebp - 0x18u, c.edi);  // 0052E1C0 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 0052E1C3 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0052D6E0, 0x0052E1CF);  // 0052E1CA call 0x0052D6E0
    c.edx = R32(c.ebp + 0x8u);  // 0052E1CF mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 0052E1D2 add esp, 0x1C
    Push(c, c.edx);  // 0052E1D5 push edx
    Push(c, c.esi);  // 0052E1D6 push esi
    c.ecx = c.ebp + 0x10u;  // 0052E1D7 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0052E1DA push ecx
    Push(c, c.ebx);  // 0052E1DB push ebx
    Push(c, c.eax);  // 0052E1DC push eax
    W32(c.ebp + 0xCu, c.eax);  // 0052E1DD mov [ebp+0x0C], eax
    CallAt(c, 0x0045D6E0, 0x0052E1E5);  // 0052E1E0 call 0x0045D6E0
    c.edx = R32(c.ebp + 0xCu);  // 0052E1E5 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 0052E1E8 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0052E1EB add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 0052E1EE lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 0052E1F1 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0052E1F4 push edx
    Push(c, c.esi);  // 0052E1F5 push esi
    Push(c, c.eax);  // 0052E1F6 push eax
    c.eax = R32(c.ebp + 0x8u);  // 0052E1F7 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 0052E1FA push ecx
    Push(c, c.eax);  // 0052E1FB push eax
    CallAt(c, 0x0052D6E0, 0x0052E201);  // 0052E1FC call 0x0052D6E0
    c.ecx = R32(c.esi + 0x4u);  // 0052E201 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0052E204 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0052E209 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 0052E210 jnz 0x0052E216
        c.eax = 0u;  // 0052E212 xor eax, eax
        goto loc_0052E21E;  // 0052E214 jmp 0x0052E21E
    }
    c.eax = R32(c.esi + 0x8u);  // 0052E216 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 0052E219 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052E21B sar eax, 0x02
loc_0052E21E:
    c.ebx = c.ebx + c.eax;  // 0052E21E add ebx, eax
    if (c.ecx != 0) {  // 0052E222 jz 0x0052E22D
        Push(c, c.ecx);  // 0052E224 push ecx
        CallAt(c, 0x002F5E10, 0x0052E22A);  // 0052E225 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0052E22A add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 0052E22D mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 0052E230 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 0052E232 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 0052E235 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 0052E238 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 0052E23B mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 0052E23E mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0052E241 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0052E248 pop edi
    c.esi = Pop(c);  // 0052E249 pop esi
    c.ebx = Pop(c);  // 0052E24A pop ebx
    c.esp = c.ebp;  // 0052E24B mov esp, ebp
    c.ebp = Pop(c);  // 0052E24D pop ebp
    return Ret(c, 0xC);  // 0052E24E ret 0x0C
loc_0052E266:
    c.eax = R32(c.esi + 0x8u);  // 0052E266 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0052E269 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0052E26C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0052E26E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0052E270 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0052E275 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0052E27C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0052E27F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0052E282 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0052E283 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0052E286 push esi
    if (ua < ub) {  // 0052E287 jnb 0x0052E2E6
        c.ecx = c.ecx + c.edi;  // 0052E289 add ecx, edi
        Push(c, c.ecx);  // 0052E28B push ecx
        Push(c, c.eax);  // 0052E28C push eax
        Push(c, c.edi);  // 0052E28D push edi
        CallAt(c, 0x0052D6E0, 0x0052E293);  // 0052E28E call 0x0052D6E0
        c.eax = R32(c.esi + 0x8u);  // 0052E293 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0052E296 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0052E298 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0052E29B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0052E29D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0052E2A0 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0052E2A1 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0052E2A4 sub ebx, edx
        Push(c, c.ebx);  // 0052E2A6 push ebx
        Push(c, c.eax);  // 0052E2A7 push eax
        c.ecx = c.esi;  // 0052E2A8 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0052E2AA mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0052E2B6);  // 0052E2B1 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0052E2B6 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0052E2B9 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0052E2BC add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0052E2BE mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0052E2C1 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0052E2C4 mov esi, ebx
        Push(c, c.ecx);  // 0052E2C6 push ecx
        c.esi = c.esi - c.eax;  // 0052E2C7 sub esi, eax
        Push(c, c.esi);  // 0052E2C9 push esi
        Push(c, c.edi);  // 0052E2CA push edi
        CallAt(c, 0x0052BD50, 0x0052E2D0);  // 0052E2CB call 0x0052BD50
        c.esp = c.esp + 0xCu;  // 0052E2D0 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0052E2D3 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0052E2D6 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0052E2DD pop edi
        c.esi = Pop(c);  // 0052E2DE pop esi
        c.ebx = Pop(c);  // 0052E2DF pop ebx
        c.esp = c.ebp;  // 0052E2E0 mov esp, ebp
        c.ebp = Pop(c);  // 0052E2E2 pop ebp
        return Ret(c, 0xC);  // 0052E2E3 ret 0x0C
    }
    Push(c, c.eax);  // 0052E2E6 push eax
    c.ebx = c.eax;  // 0052E2E7 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0052E2E9 sub ebx, ecx
    Push(c, c.eax);  // 0052E2EB push eax
    Push(c, c.ebx);  // 0052E2EC push ebx
    CallAt(c, 0x0052D6E0, 0x0052E2F2);  // 0052E2ED call 0x0052D6E0
    W32(c.esi + 0x8u, c.eax);  // 0052E2F2 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0052E2F5 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0052E2F8 push eax
    Push(c, c.ebx);  // 0052E2F9 push ebx
    Push(c, c.edi);  // 0052E2FA push edi
    CallAt(c, 0x0052D1D0, 0x0052E300);  // 0052E2FB call 0x0052D1D0
    c.edx = R32(c.ebp + 0x8u);  // 0052E300 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0052E303 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0052E306 push ecx
    c.edx = c.edx + c.edi;  // 0052E307 add edx, edi
    Push(c, c.edx);  // 0052E309 push edx
    Push(c, c.edi);  // 0052E30A push edi
    CallAt(c, 0x0052BD50, 0x0052E310);  // 0052E30B call 0x0052BD50
    c.esp = c.esp + 0x2Cu;  // 0052E310 add esp, 0x2C
loc_0052E313:
    c.ecx = R32(c.ebp - 0xCu);  // 0052E313 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052E316 pop edi
    c.esi = Pop(c);  // 0052E317 pop esi
    W32(c.fs_base, c.ecx);  // 0052E318 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052E31F pop ebx
    c.esp = c.ebp;  // 0052E320 mov esp, ebp
    c.ebp = Pop(c);  // 0052E322 pop ebp
    return Ret(c, 0xC);  // 0052E323 ret 0x0C
}

// std_vector_InsertN4_Catch_KASSPASS (0052E251): a catch block of std_vector_InsertN4_PROLOGUE: the new block freed (Scr_Free) (the same code as std_vector_InsertN4_Catch, 0x0045EE31, of PROLOGUE)
void std_vector_InsertN4_Catch_KASSPASS(X86Context& c) {
    c.eax = R32(c.ebp - 0x18u);  // 0052E251 mov eax, [ebp-0x18]
    Push(c, c.eax);  // 0052E254 push eax
    CallAt(c, 0x002F5E10, 0x0052E25A);  // 0052E255 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0052E25A add esp, 0x04
    return Jump(c, 0x0052E25D);  // 0052E25A runs on into 0052E25D
}

// std_vector_InsertN4_KASSPASS_InPlace (0052E25D): the part of std_vector_InsertN4_PROLOGUE that inserts within the capacity: the tail moved (std_copy_backward_u32, std_uninitialized_copy_u32) and the gap filled (std_fill_u32, BroLvl_prologue_UninitFillN); ret 0xC (the same code as std_vector_InsertN4_PROLOGUE_InPlace, 0x0045EE3D, of PROLOGUE)
void std_vector_InsertN4_KASSPASS_InPlace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0052E25D push 0x00
    Push(c, 0x0u);  // 0052E25F push 0x00
    CallAt(c, 0x001F2302, 0x0052E266);  // 0052E261 call 0x001F2302
    c.eax = R32(c.esi + 0x8u);  // 0052E266 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0052E269 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0052E26C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0052E26E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0052E270 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0052E275 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0052E27C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0052E27F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0052E282 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0052E283 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0052E286 push esi
    if (ua < ub) {  // 0052E287 jnb 0x0052E2E6
        c.ecx = c.ecx + c.edi;  // 0052E289 add ecx, edi
        Push(c, c.ecx);  // 0052E28B push ecx
        Push(c, c.eax);  // 0052E28C push eax
        Push(c, c.edi);  // 0052E28D push edi
        CallAt(c, 0x0052D6E0, 0x0052E293);  // 0052E28E call 0x0052D6E0
        c.eax = R32(c.esi + 0x8u);  // 0052E293 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0052E296 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0052E298 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0052E29B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0052E29D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0052E2A0 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0052E2A1 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0052E2A4 sub ebx, edx
        Push(c, c.ebx);  // 0052E2A6 push ebx
        Push(c, c.eax);  // 0052E2A7 push eax
        c.ecx = c.esi;  // 0052E2A8 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0052E2AA mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0052E2B6);  // 0052E2B1 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0052E2B6 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0052E2B9 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0052E2BC add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0052E2BE mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0052E2C1 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0052E2C4 mov esi, ebx
        Push(c, c.ecx);  // 0052E2C6 push ecx
        c.esi = c.esi - c.eax;  // 0052E2C7 sub esi, eax
        Push(c, c.esi);  // 0052E2C9 push esi
        Push(c, c.edi);  // 0052E2CA push edi
        CallAt(c, 0x0052BD50, 0x0052E2D0);  // 0052E2CB call 0x0052BD50
        c.esp = c.esp + 0xCu;  // 0052E2D0 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0052E2D3 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0052E2D6 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0052E2DD pop edi
        c.esi = Pop(c);  // 0052E2DE pop esi
        c.ebx = Pop(c);  // 0052E2DF pop ebx
        c.esp = c.ebp;  // 0052E2E0 mov esp, ebp
        c.ebp = Pop(c);  // 0052E2E2 pop ebp
        return Ret(c, 0xC);  // 0052E2E3 ret 0x0C
    }
    Push(c, c.eax);  // 0052E2E6 push eax
    c.ebx = c.eax;  // 0052E2E7 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0052E2E9 sub ebx, ecx
    Push(c, c.eax);  // 0052E2EB push eax
    Push(c, c.ebx);  // 0052E2EC push ebx
    CallAt(c, 0x0052D6E0, 0x0052E2F2);  // 0052E2ED call 0x0052D6E0
    W32(c.esi + 0x8u, c.eax);  // 0052E2F2 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0052E2F5 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0052E2F8 push eax
    Push(c, c.ebx);  // 0052E2F9 push ebx
    Push(c, c.edi);  // 0052E2FA push edi
    CallAt(c, 0x0052D1D0, 0x0052E300);  // 0052E2FB call 0x0052D1D0
    c.edx = R32(c.ebp + 0x8u);  // 0052E300 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0052E303 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0052E306 push ecx
    c.edx = c.edx + c.edi;  // 0052E307 add edx, edi
    Push(c, c.edx);  // 0052E309 push edx
    Push(c, c.edi);  // 0052E30A push edi
    CallAt(c, 0x0052BD50, 0x0052E310);  // 0052E30B call 0x0052BD50
    c.esp = c.esp + 0x2Cu;  // 0052E310 add esp, 0x2C
    c.ecx = R32(c.ebp - 0xCu);  // 0052E313 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052E316 pop edi
    c.esi = Pop(c);  // 0052E317 pop esi
    W32(c.fs_base, c.ecx);  // 0052E318 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052E31F pop ebx
    c.esp = c.ebp;  // 0052E320 mov esp, ebp
    c.ebp = Pop(c);  // 0052E322 pop ebp
    return Ret(c, 0xC);  // 0052E323 ret 0x0C
}

// std_vector_InsertN4_KASSPASS_52E3D0 (0052E3D0): (ecx vector of words, where, n, value*; ret 0xC) n copies of the value inserted at where, the block regrown when needed (std_vector_Xlen_PROLOGUE past the maximum) (the same code as std_vector_InsertN4_PROLOGUE, 0x0045ECC0, of PROLOGUE)
void std_vector_InsertN4_KASSPASS_52E3D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0052E3D0 push ebp
    c.ebp = c.esp;  // 0052E3D1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0052E3D3 push 0xFFFFFFFF
    Push(c, 0x349290u);  // 0052E3D5 push 0x349290
    c.eax = R32(c.fs_base);  // 0052E3DA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052E3E0 push eax
    W32(c.fs_base, c.esp);  // 0052E3E1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0052E3E8 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 0052E3EB mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 0052E3EE push ebx
    Push(c, c.esi);  // 0052E3EF push esi
    c.esi = c.ecx;  // 0052E3F0 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 0052E3F2 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 0052E3F7 mov ecx, [eax]
    Push(c, c.edi);  // 0052E3F9 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0052E3FA mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 0052E3FD mov [ebp+0x10], ecx
    if (ua == 0) {  // 0052E400 jnz 0x0052E406
        c.eax = 0u;  // 0052E402 xor eax, eax
        goto loc_0052E40E;  // 0052E404 jmp 0x0052E40E
    }
    c.eax = R32(c.esi + 0xCu);  // 0052E406 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 0052E409 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052E40B sar eax, 0x02
loc_0052E40E:
    c.ebx = R32(c.ebp + 0xCu);  // 0052E40E mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_0052E603;  // 0052E413 jz 0x0052E603
    if (c.edx == 0) {  // 0052E41B jnz 0x0052E421
        c.ecx = 0u;  // 0052E41D xor ecx, ecx
        goto loc_0052E429;  // 0052E41F jmp 0x0052E429
    }
    c.ecx = R32(c.esi + 0x8u);  // 0052E421 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0052E424 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0052E426 sar ecx, 0x02
loc_0052E429:
    c.edi = 0x3FFFFFFFu;  // 0052E429 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0052E42E sub edi, ecx
    if (c.edi < c.ebx) {  // 0052E432 jnb 0x0052E43B
        c.ecx = c.esi;  // 0052E434 mov ecx, esi
        CallAt(c, 0x0052DF60, 0x0052E43B);  // 0052E436 call 0x0052DF60
    }
    if (c.edx == 0) {  // 0052E43D jnz 0x0052E443
        c.ecx = 0u;  // 0052E43F xor ecx, ecx
        goto loc_0052E44B;  // 0052E441 jmp 0x0052E44B
    }
    c.ecx = R32(c.esi + 0x8u);  // 0052E443 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0052E446 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0052E448 sar ecx, 0x02
loc_0052E44B:
    c.ecx = c.ecx + c.ebx;  // 0052E44B add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0052E556;  // 0052E44F jnb 0x0052E556
    c.ecx = c.eax;  // 0052E455 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 0052E457 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 0052E459 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0052E45E sub edi, ecx
    if (c.edi < c.eax) {  // 0052E462 jnb 0x0052E468
        c.eax = 0u;  // 0052E464 xor eax, eax
        goto loc_0052E46A;  // 0052E466 jmp 0x0052E46A
    }
    c.eax = c.eax + c.ecx;  // 0052E468 add eax, ecx
loc_0052E46A:
    if (c.edx == 0) {  // 0052E46C jnz 0x0052E472
        c.ecx = 0u;  // 0052E46E xor ecx, ecx
        goto loc_0052E47A;  // 0052E470 jmp 0x0052E47A
    }
    c.ecx = R32(c.esi + 0x8u);  // 0052E472 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0052E475 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0052E477 sar ecx, 0x02
loc_0052E47A:
    c.ecx = c.ecx + c.ebx;  // 0052E47A add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0052E492;  // 0052E47E jnb 0x0052E492
    if (c.edx == 0) {  // 0052E482 jnz 0x0052E488
        c.eax = 0u;  // 0052E484 xor eax, eax
        goto loc_0052E490;  // 0052E486 jmp 0x0052E490
    }
    c.eax = R32(c.esi + 0x8u);  // 0052E488 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 0052E48B sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052E48D sar eax, 0x02
loc_0052E490:
    c.eax = c.eax + c.ebx;  // 0052E490 add eax, ebx
loc_0052E492:
    c.eax = c.eax << 2u;  // 0052E492 shl eax, 0x02
    Push(c, 0x4u);  // 0052E495 push 0x04
    Push(c, c.eax);  // 0052E497 push eax
    W32(c.ebp - 0x14u, c.eax);  // 0052E498 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x0052E4A0);  // 0052E49B call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 0052E4A0 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 0052E4A3 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 0052E4A6 push edx
    c.edi = c.eax;  // 0052E4A7 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 0052E4A9 mov eax, [esi+0x04]
    Push(c, c.esi);  // 0052E4AC push esi
    Push(c, c.edi);  // 0052E4AD push edi
    Push(c, c.ecx);  // 0052E4AE push ecx
    Push(c, c.eax);  // 0052E4AF push eax
    W32(c.ebp - 0x18u, c.edi);  // 0052E4B0 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 0052E4B3 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0052D6E0, 0x0052E4BF);  // 0052E4BA call 0x0052D6E0
    c.edx = R32(c.ebp + 0x8u);  // 0052E4BF mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 0052E4C2 add esp, 0x1C
    Push(c, c.edx);  // 0052E4C5 push edx
    Push(c, c.esi);  // 0052E4C6 push esi
    c.ecx = c.ebp + 0x10u;  // 0052E4C7 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0052E4CA push ecx
    Push(c, c.ebx);  // 0052E4CB push ebx
    Push(c, c.eax);  // 0052E4CC push eax
    W32(c.ebp + 0xCu, c.eax);  // 0052E4CD mov [ebp+0x0C], eax
    CallAt(c, 0x0052D950, 0x0052E4D5);  // 0052E4D0 call 0x0052D950
    c.edx = R32(c.ebp + 0xCu);  // 0052E4D5 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 0052E4D8 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0052E4DB add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 0052E4DE lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 0052E4E1 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0052E4E4 push edx
    Push(c, c.esi);  // 0052E4E5 push esi
    Push(c, c.eax);  // 0052E4E6 push eax
    c.eax = R32(c.ebp + 0x8u);  // 0052E4E7 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 0052E4EA push ecx
    Push(c, c.eax);  // 0052E4EB push eax
    CallAt(c, 0x0052D6E0, 0x0052E4F1);  // 0052E4EC call 0x0052D6E0
    c.ecx = R32(c.esi + 0x4u);  // 0052E4F1 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0052E4F4 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0052E4F9 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 0052E500 jnz 0x0052E506
        c.eax = 0u;  // 0052E502 xor eax, eax
        goto loc_0052E50E;  // 0052E504 jmp 0x0052E50E
    }
    c.eax = R32(c.esi + 0x8u);  // 0052E506 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 0052E509 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052E50B sar eax, 0x02
loc_0052E50E:
    c.ebx = c.ebx + c.eax;  // 0052E50E add ebx, eax
    if (c.ecx != 0) {  // 0052E512 jz 0x0052E51D
        Push(c, c.ecx);  // 0052E514 push ecx
        CallAt(c, 0x002F5E10, 0x0052E51A);  // 0052E515 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0052E51A add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 0052E51D mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 0052E520 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 0052E522 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 0052E525 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 0052E528 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 0052E52B mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 0052E52E mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0052E531 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0052E538 pop edi
    c.esi = Pop(c);  // 0052E539 pop esi
    c.ebx = Pop(c);  // 0052E53A pop ebx
    c.esp = c.ebp;  // 0052E53B mov esp, ebp
    c.ebp = Pop(c);  // 0052E53D pop ebp
    return Ret(c, 0xC);  // 0052E53E ret 0x0C
loc_0052E556:
    c.eax = R32(c.esi + 0x8u);  // 0052E556 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0052E559 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0052E55C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0052E55E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0052E560 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0052E565 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0052E56C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0052E56F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0052E572 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0052E573 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0052E576 push esi
    if (ua < ub) {  // 0052E577 jnb 0x0052E5D6
        c.ecx = c.ecx + c.edi;  // 0052E579 add ecx, edi
        Push(c, c.ecx);  // 0052E57B push ecx
        Push(c, c.eax);  // 0052E57C push eax
        Push(c, c.edi);  // 0052E57D push edi
        CallAt(c, 0x0052D6E0, 0x0052E583);  // 0052E57E call 0x0052D6E0
        c.eax = R32(c.esi + 0x8u);  // 0052E583 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0052E586 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0052E588 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0052E58B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0052E58D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0052E590 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0052E591 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0052E594 sub ebx, edx
        Push(c, c.ebx);  // 0052E596 push ebx
        Push(c, c.eax);  // 0052E597 push eax
        c.ecx = c.esi;  // 0052E598 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0052E59A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0052DC70, 0x0052E5A6);  // 0052E5A1 call 0x0052DC70
        c.ebx = R32(c.esi + 0x8u);  // 0052E5A6 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0052E5A9 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0052E5AC add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0052E5AE mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0052E5B1 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0052E5B4 mov esi, ebx
        Push(c, c.ecx);  // 0052E5B6 push ecx
        c.esi = c.esi - c.eax;  // 0052E5B7 sub esi, eax
        Push(c, c.esi);  // 0052E5B9 push esi
        Push(c, c.edi);  // 0052E5BA push edi
        CallAt(c, 0x0052BD50, 0x0052E5C0);  // 0052E5BB call 0x0052BD50
        c.esp = c.esp + 0xCu;  // 0052E5C0 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0052E5C3 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0052E5C6 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0052E5CD pop edi
        c.esi = Pop(c);  // 0052E5CE pop esi
        c.ebx = Pop(c);  // 0052E5CF pop ebx
        c.esp = c.ebp;  // 0052E5D0 mov esp, ebp
        c.ebp = Pop(c);  // 0052E5D2 pop ebp
        return Ret(c, 0xC);  // 0052E5D3 ret 0x0C
    }
    Push(c, c.eax);  // 0052E5D6 push eax
    c.ebx = c.eax;  // 0052E5D7 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0052E5D9 sub ebx, ecx
    Push(c, c.eax);  // 0052E5DB push eax
    Push(c, c.ebx);  // 0052E5DC push ebx
    CallAt(c, 0x0052D6E0, 0x0052E5E2);  // 0052E5DD call 0x0052D6E0
    W32(c.esi + 0x8u, c.eax);  // 0052E5E2 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0052E5E5 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0052E5E8 push eax
    Push(c, c.ebx);  // 0052E5E9 push ebx
    Push(c, c.edi);  // 0052E5EA push edi
    CallAt(c, 0x0052D1D0, 0x0052E5F0);  // 0052E5EB call 0x0052D1D0
    c.edx = R32(c.ebp + 0x8u);  // 0052E5F0 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0052E5F3 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0052E5F6 push ecx
    c.edx = c.edx + c.edi;  // 0052E5F7 add edx, edi
    Push(c, c.edx);  // 0052E5F9 push edx
    Push(c, c.edi);  // 0052E5FA push edi
    CallAt(c, 0x0052BD50, 0x0052E600);  // 0052E5FB call 0x0052BD50
    c.esp = c.esp + 0x2Cu;  // 0052E600 add esp, 0x2C
loc_0052E603:
    c.ecx = R32(c.ebp - 0xCu);  // 0052E603 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052E606 pop edi
    c.esi = Pop(c);  // 0052E607 pop esi
    W32(c.fs_base, c.ecx);  // 0052E608 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052E60F pop ebx
    c.esp = c.ebp;  // 0052E610 mov esp, ebp
    c.ebp = Pop(c);  // 0052E612 pop ebp
    return Ret(c, 0xC);  // 0052E613 ret 0x0C
}

// std_vector_InsertN4_Catch_KASSPASS_52E541 (0052E541): a catch block of std_vector_InsertN4_PROLOGUE: the new block freed (Scr_Free) (the same code as std_vector_InsertN4_Catch, 0x0045EE31, of PROLOGUE)
void std_vector_InsertN4_Catch_KASSPASS_52E541(X86Context& c) {
    c.eax = R32(c.ebp - 0x18u);  // 0052E541 mov eax, [ebp-0x18]
    Push(c, c.eax);  // 0052E544 push eax
    CallAt(c, 0x002F5E10, 0x0052E54A);  // 0052E545 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0052E54A add esp, 0x04
    return Jump(c, 0x0052E54D);  // 0052E54A runs on into 0052E54D
}

// std_vector_InsertN4_KASSPASS_InPlace_52E54D (0052E54D): the part of std_vector_InsertN4_PROLOGUE that inserts within the capacity: the tail moved (std_copy_backward_u32, std_uninitialized_copy_u32) and the gap filled (std_fill_u32, BroLvl_prologue_UninitFillN); ret 0xC (the same code as std_vector_InsertN4_PROLOGUE_InPlace, 0x0045EE3D, of PROLOGUE)
void std_vector_InsertN4_KASSPASS_InPlace_52E54D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0052E54D push 0x00
    Push(c, 0x0u);  // 0052E54F push 0x00
    CallAt(c, 0x001F2302, 0x0052E556);  // 0052E551 call 0x001F2302
    c.eax = R32(c.esi + 0x8u);  // 0052E556 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0052E559 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0052E55C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0052E55E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0052E560 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0052E565 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0052E56C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0052E56F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0052E572 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0052E573 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0052E576 push esi
    if (ua < ub) {  // 0052E577 jnb 0x0052E5D6
        c.ecx = c.ecx + c.edi;  // 0052E579 add ecx, edi
        Push(c, c.ecx);  // 0052E57B push ecx
        Push(c, c.eax);  // 0052E57C push eax
        Push(c, c.edi);  // 0052E57D push edi
        CallAt(c, 0x0052D6E0, 0x0052E583);  // 0052E57E call 0x0052D6E0
        c.eax = R32(c.esi + 0x8u);  // 0052E583 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0052E586 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0052E588 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0052E58B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0052E58D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0052E590 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0052E591 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0052E594 sub ebx, edx
        Push(c, c.ebx);  // 0052E596 push ebx
        Push(c, c.eax);  // 0052E597 push eax
        c.ecx = c.esi;  // 0052E598 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0052E59A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0052DC70, 0x0052E5A6);  // 0052E5A1 call 0x0052DC70
        c.ebx = R32(c.esi + 0x8u);  // 0052E5A6 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0052E5A9 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0052E5AC add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0052E5AE mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0052E5B1 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0052E5B4 mov esi, ebx
        Push(c, c.ecx);  // 0052E5B6 push ecx
        c.esi = c.esi - c.eax;  // 0052E5B7 sub esi, eax
        Push(c, c.esi);  // 0052E5B9 push esi
        Push(c, c.edi);  // 0052E5BA push edi
        CallAt(c, 0x0052BD50, 0x0052E5C0);  // 0052E5BB call 0x0052BD50
        c.esp = c.esp + 0xCu;  // 0052E5C0 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0052E5C3 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0052E5C6 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0052E5CD pop edi
        c.esi = Pop(c);  // 0052E5CE pop esi
        c.ebx = Pop(c);  // 0052E5CF pop ebx
        c.esp = c.ebp;  // 0052E5D0 mov esp, ebp
        c.ebp = Pop(c);  // 0052E5D2 pop ebp
        return Ret(c, 0xC);  // 0052E5D3 ret 0x0C
    }
    Push(c, c.eax);  // 0052E5D6 push eax
    c.ebx = c.eax;  // 0052E5D7 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0052E5D9 sub ebx, ecx
    Push(c, c.eax);  // 0052E5DB push eax
    Push(c, c.ebx);  // 0052E5DC push ebx
    CallAt(c, 0x0052D6E0, 0x0052E5E2);  // 0052E5DD call 0x0052D6E0
    W32(c.esi + 0x8u, c.eax);  // 0052E5E2 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0052E5E5 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0052E5E8 push eax
    Push(c, c.ebx);  // 0052E5E9 push ebx
    Push(c, c.edi);  // 0052E5EA push edi
    CallAt(c, 0x0052D1D0, 0x0052E5F0);  // 0052E5EB call 0x0052D1D0
    c.edx = R32(c.ebp + 0x8u);  // 0052E5F0 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0052E5F3 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0052E5F6 push ecx
    c.edx = c.edx + c.edi;  // 0052E5F7 add edx, edi
    Push(c, c.edx);  // 0052E5F9 push edx
    Push(c, c.edi);  // 0052E5FA push edi
    CallAt(c, 0x0052BD50, 0x0052E600);  // 0052E5FB call 0x0052BD50
    c.esp = c.esp + 0x2Cu;  // 0052E600 add esp, 0x2C
    c.ecx = R32(c.ebp - 0xCu);  // 0052E603 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052E606 pop edi
    c.esi = Pop(c);  // 0052E607 pop esi
    W32(c.fs_base, c.ecx);  // 0052E608 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052E60F pop ebx
    c.esp = c.ebp;  // 0052E610 mov esp, ebp
    c.ebp = Pop(c);  // 0052E612 pop ebp
    return Ret(c, 0xC);  // 0052E613 ret 0x0C
}

// std_vector_ConstructN4_Catch_KASSPASS (0052E8C9): a catch block of std_vector_ConstructN4_PROLOGUE: the vector cleared (BroLvl_prologue_DynArray_Clear) and the exception thrown on (the same code as std_vector_ConstructN4_Catch, 0x0045F329, of PROLOGUE)
void std_vector_ConstructN4_Catch_KASSPASS(X86Context& c) {
    c.ecx = R32(c.ebp - 0x14u);  // 0052E8C9 mov ecx, [ebp-0x14]
    CallAt(c, 0x0052DD70, 0x0052E8D1);  // 0052E8CC call 0x0052DD70
    Push(c, 0x0u);  // 0052E8D1 push 0x00
    Push(c, 0x0u);  // 0052E8D3 push 0x00
    CallAt(c, 0x001F2302, 0x0052E8DA);  // 0052E8D5 call 0x001F2302
    x86_trap(c, 0x52E8DA, "int3");  // 0052E8DA int3
}

// std_vector_ConstructN4_Catch_KASSPASS_52E949 (0052E949): a catch block of std_vector_ConstructN4_PROLOGUE: the vector cleared (BroLvl_prologue_DynArray_Clear) and the exception thrown on (the same code as std_vector_ConstructN4_Catch, 0x0045F329, of PROLOGUE)
void std_vector_ConstructN4_Catch_KASSPASS_52E949(X86Context& c) {
    c.ecx = R32(c.ebp - 0x14u);  // 0052E949 mov ecx, [ebp-0x14]
    CallAt(c, 0x0045E780, 0x0052E951);  // 0052E94C call 0x0045E780
    Push(c, 0x0u);  // 0052E951 push 0x00
    Push(c, 0x0u);  // 0052E953 push 0x00
    CallAt(c, 0x001F2302, 0x0052E95A);  // 0052E955 call 0x001F2302
    x86_trap(c, 0x52E95A, "int3");  // 0052E95A int3
}

// std_list_InsertRange_KASSPASS_52E960 (0052E960): (ecx list, where, first, last, ?; ret 0x10) each node from first up to last: a new node holding its value (+8) linked before where (BroLvl_prologue_NewPairNode), the size raised (std_list_IncSize_PROLOGUE) and the links fixed, in an SEH try frame (the same code as std_list_InsertRange_PROLOGUE_45F490, 0x0045F490, of PROLOGUE)
void std_list_InsertRange_KASSPASS_52E960(X86Context& c) {
    Push(c, c.ebp);  // 0052E960 push ebp
    c.ebp = c.esp;  // 0052E961 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0052E963 push 0xFFFFFFFF
    Push(c, 0x3492F0u);  // 0052E965 push 0x3492F0
    c.eax = R32(c.fs_base);  // 0052E96A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052E970 push eax
    W32(c.fs_base, c.esp);  // 0052E971 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0052E978 sub esp, 0x0C
    Push(c, c.ebx);  // 0052E97B push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0052E97C mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0052E97F push esi
    c.esi = R32(c.ebp + 0xCu);  // 0052E980 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0052E983 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0052E984 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 0052E987 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 0052E98A mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0052E98D mov dword ptr [ebp-0x04], 0x00
loc_0052E994:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 0052E997 jz 0x0052E9F3
        c.ecx = R32(c.ebp - 0x14u);  // 0052E999 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 0052E99C lea eax, [esi+0x08]
        Push(c, c.eax);  // 0052E99F push eax
        c.eax = R32(c.ebx + 0x4u);  // 0052E9A0 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0052E9A3 push eax
        Push(c, c.ebx);  // 0052E9A4 push ebx
        CallAt(c, 0x0052D7C0, 0x0052E9AA);  // 0052E9A5 call 0x0052D7C0
        c.ecx = R32(c.ebp - 0x14u);  // 0052E9AA mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 0052E9AD push 0x01
        c.edi = c.eax;  // 0052E9AF mov edi, eax
        CallAt(c, 0x0052E330, 0x0052E9B6);  // 0052E9B1 call 0x0052E330
        W32(c.ebx + 0x4u, c.edi);  // 0052E9B6 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 0052E9B9 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 0052E9BC mov [ecx], edi
        c.esi = R32(c.esi);  // 0052E9BE mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 0052E9C0 mov [ebp+0x0C], esi
        goto loc_0052E994;  // 0052E9C3 jmp 0x0052E994
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0052E9F3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052E9F6 pop edi
    c.esi = Pop(c);  // 0052E9F7 pop esi
    W32(c.fs_base, c.ecx);  // 0052E9F8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052E9FF pop ebx
    c.esp = c.ebp;  // 0052EA00 mov esp, ebp
    c.ebp = Pop(c);  // 0052EA02 pop ebp
    return Ret(c, 0x10);  // 0052EA03 ret 0x10
}

// std_list_InsertRange_Catch_KASSPASS (0052E9C5): a catch block of std_list_InsertRange_PROLOGUE: the nodes inserted so far erased (BroLvl_prologue_StringList_Erase) and the exception thrown on; ret 0x10 (the same code as std_list_InsertRange_Catch, 0x0045F445, of PROLOGUE)
void std_list_InsertRange_Catch_KASSPASS(X86Context& c) {
    c.esi = R32(c.ebp - 0x18u);  // 0052E9C5 mov esi, [ebp-0x18]
    c.edi = R32(c.ebp + 0xCu);  // 0052E9C8 mov edi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_0052E9EA;  // 0052E9CD jz 0x0052E9EA
    c.ebx = R32(c.ebp - 0x14u);  // 0052E9CF mov ebx, [ebp-0x14]
loc_0052E9D2:
    c.edx = R32(c.ebp + 0x8u);  // 0052E9D2 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x4u);  // 0052E9D5 mov eax, [edx+0x04]
    Push(c, c.eax);  // 0052E9D8 push eax
    c.eax = c.ebp + 0xCu;  // 0052E9D9 lea eax, [ebp+0x0C]
    Push(c, c.eax);  // 0052E9DC push eax
    c.ecx = c.ebx;  // 0052E9DD mov ecx, ebx
    CallAt(c, 0x0052D980, 0x0052E9E4);  // 0052E9DF call 0x0052D980
    c.esi = R32(c.esi);  // 0052E9E4 mov esi, [esi]
    if (c.esi != c.edi) goto loc_0052E9D2;  // 0052E9E8 jnz 0x0052E9D2
loc_0052E9EA:
    Push(c, 0x0u);  // 0052E9EA push 0x00
    Push(c, 0x0u);  // 0052E9EC push 0x00
    CallAt(c, 0x001F2302, 0x0052E9F3);  // 0052E9EE call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0052E9F3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052E9F6 pop edi
    c.esi = Pop(c);  // 0052E9F7 pop esi
    W32(c.fs_base, c.ecx);  // 0052E9F8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052E9FF pop ebx
    c.esp = c.ebp;  // 0052EA00 mov esp, ebp
    c.ebp = Pop(c);  // 0052EA02 pop ebp
    return Ret(c, 0x10);  // 0052EA03 ret 0x10
}

// std_list_InsertRange_KASSPASS_52EA10 (0052EA10): (ecx list, where, first, last, ?; ret 0x10) each node from first up to last: a new node holding its value (+8) linked before where (BroLvl_prologue_NewPairNode), the size raised (std_list_IncSize_PROLOGUE) and the links fixed, in an SEH try frame (the same code as std_list_InsertRange_PROLOGUE_45F490, 0x0045F490, of PROLOGUE)
void std_list_InsertRange_KASSPASS_52EA10(X86Context& c) {
    Push(c, c.ebp);  // 0052EA10 push ebp
    c.ebp = c.esp;  // 0052EA11 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0052EA13 push 0xFFFFFFFF
    Push(c, 0x349300u);  // 0052EA15 push 0x349300
    c.eax = R32(c.fs_base);  // 0052EA1A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052EA20 push eax
    W32(c.fs_base, c.esp);  // 0052EA21 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0052EA28 sub esp, 0x0C
    Push(c, c.ebx);  // 0052EA2B push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0052EA2C mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0052EA2F push esi
    c.esi = R32(c.ebp + 0xCu);  // 0052EA30 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0052EA33 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0052EA34 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 0052EA37 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 0052EA3A mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0052EA3D mov dword ptr [ebp-0x04], 0x00
loc_0052EA44:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 0052EA47 jz 0x0052EAA3
        c.ecx = R32(c.ebp - 0x14u);  // 0052EA49 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 0052EA4C lea eax, [esi+0x08]
        Push(c, c.eax);  // 0052EA4F push eax
        c.eax = R32(c.ebx + 0x4u);  // 0052EA50 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0052EA53 push eax
        Push(c, c.ebx);  // 0052EA54 push ebx
        CallAt(c, 0x0052DDE0, 0x0052EA5A);  // 0052EA55 call 0x0052DDE0
        c.ecx = R32(c.ebp - 0x14u);  // 0052EA5A mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 0052EA5D push 0x01
        c.edi = c.eax;  // 0052EA5F mov edi, eax
        CallAt(c, 0x0052E620, 0x0052EA66);  // 0052EA61 call 0x0052E620
        W32(c.ebx + 0x4u, c.edi);  // 0052EA66 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 0052EA69 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 0052EA6C mov [ecx], edi
        c.esi = R32(c.esi);  // 0052EA6E mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 0052EA70 mov [ebp+0x0C], esi
        goto loc_0052EA44;  // 0052EA73 jmp 0x0052EA44
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0052EAA3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052EAA6 pop edi
    c.esi = Pop(c);  // 0052EAA7 pop esi
    W32(c.fs_base, c.ecx);  // 0052EAA8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052EAAF pop ebx
    c.esp = c.ebp;  // 0052EAB0 mov esp, ebp
    c.ebp = Pop(c);  // 0052EAB2 pop ebp
    return Ret(c, 0x10);  // 0052EAB3 ret 0x10
}

// std_list_InsertRange_Catch_KASSPASS_52EA75 (0052EA75): a catch block of std_list_InsertRange_PROLOGUE: the nodes inserted so far erased (BroLvl_prologue_StringList_Erase) and the exception thrown on; ret 0x10 (the same code as std_list_InsertRange_Catch, 0x0045F445, of PROLOGUE)
void std_list_InsertRange_Catch_KASSPASS_52EA75(X86Context& c) {
    c.esi = R32(c.ebp - 0x18u);  // 0052EA75 mov esi, [ebp-0x18]
    c.edi = R32(c.ebp + 0xCu);  // 0052EA78 mov edi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_0052EA9A;  // 0052EA7D jz 0x0052EA9A
    c.ebx = R32(c.ebp - 0x14u);  // 0052EA7F mov ebx, [ebp-0x14]
loc_0052EA82:
    c.edx = R32(c.ebp + 0x8u);  // 0052EA82 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x4u);  // 0052EA85 mov eax, [edx+0x04]
    Push(c, c.eax);  // 0052EA88 push eax
    c.eax = c.ebp + 0xCu;  // 0052EA89 lea eax, [ebp+0x0C]
    Push(c, c.eax);  // 0052EA8C push eax
    c.ecx = c.ebx;  // 0052EA8D mov ecx, ebx
    CallAt(c, 0x0052E6C0, 0x0052EA94);  // 0052EA8F call 0x0052E6C0
    c.esi = R32(c.esi);  // 0052EA94 mov esi, [esi]
    if (c.esi != c.edi) goto loc_0052EA82;  // 0052EA98 jnz 0x0052EA82
loc_0052EA9A:
    Push(c, 0x0u);  // 0052EA9A push 0x00
    Push(c, 0x0u);  // 0052EA9C push 0x00
    CallAt(c, 0x001F2302, 0x0052EAA3);  // 0052EA9E call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0052EAA3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052EAA6 pop edi
    c.esi = Pop(c);  // 0052EAA7 pop esi
    W32(c.fs_base, c.ecx);  // 0052EAA8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052EAAF pop ebx
    c.esp = c.ebp;  // 0052EAB0 mov esp, ebp
    c.ebp = Pop(c);  // 0052EAB2 pop ebp
    return Ret(c, 0x10);  // 0052EAB3 ret 0x10
}

// HashMap_CopyFrom_KASSPASS (0052EBB0): (ecx map, other; ret 4) other's bucket vector size, traits and list copied (WordVector_Resize_PROLOGUE, std_list_InsertRange_PROLOGUE) and the buckets pointed at the copied nodes (the same code as HashMap_CopyFrom_PROLOGUE, 0x0045F650, of PROLOGUE)
void HashMap_CopyFrom_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0052EBB0 push ebp
    c.ebp = c.esp;  // 0052EBB1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0052EBB3 push 0xFFFFFFFF
    Push(c, 0x349330u);  // 0052EBB5 push 0x349330
    c.eax = R32(c.fs_base);  // 0052EBBA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052EBC0 push eax
    W32(c.fs_base, c.esp);  // 0052EBC1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0052EBC8 sub esp, 0x08
    Push(c, c.ebx);  // 0052EBCB push ebx
    Push(c, c.esi);  // 0052EBCC push esi
    Push(c, c.edi);  // 0052EBCD push edi
    c.edi = R32(c.ebp + 0x8u);  // 0052EBCE mov edi, [ebp+0x08]
    c.esi = c.ecx;  // 0052EBD1 mov esi, ecx
    c.ecx = R32(c.edi + 0x14u);  // 0052EBD3 mov ecx, [edi+0x14]
    ua = c.ecx;
    c.edx = R32(c.esi + 0x8u);  // 0052EBD8 mov edx, [esi+0x08]
    W32(c.ebp - 0x10u, c.esp);  // 0052EBDB mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.esi);  // 0052EBDE mov [ebp-0x14], esi
    if (ua == 0) {  // 0052EBE1 jnz 0x0052EBE7
        c.eax = 0u;  // 0052EBE3 xor eax, eax
        goto loc_0052EBEF;  // 0052EBE5 jmp 0x0052EBEF
    }
    c.eax = R32(c.edi + 0x18u);  // 0052EBE7 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 0052EBEA sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052EBEC sar eax, 0x02
loc_0052EBEF:
    Push(c, c.edx);  // 0052EBEF push edx
    c.ecx = c.esi + 0x10u;  // 0052EBF0 lea ecx, [esi+0x10]
    Push(c, c.eax);  // 0052EBF3 push eax
    CallAt(c, 0x0052E7F0, 0x0052EBF9);  // 0052EBF4 call 0x0052E7F0
    c.eax = R32(c.edi + 0x20u);  // 0052EBF9 mov eax, [edi+0x20]
    W32(c.esi + 0x20u, c.eax);  // 0052EBFC mov [esi+0x20], eax
    c.ecx = R32(c.edi + 0x24u);  // 0052EBFF mov ecx, [edi+0x24]
    W32(c.esi + 0x24u, c.ecx);  // 0052EC02 mov [esi+0x24], ecx
    c.ebx = c.esi + 0x4u;  // 0052EC05 lea ebx, [esi+0x04]
    c.ecx = c.ebx;  // 0052EC08 mov ecx, ebx
    CallAt(c, 0x0052DC30, 0x0052EC0F);  // 0052EC0A call 0x0052DC30
    c.eax = R32(c.edi + 0x8u);  // 0052EC0F mov eax, [edi+0x08]
    c.edx = R32(c.ebp + 0x8u);  // 0052EC12 mov edx, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0052EC15 mov ecx, [eax]
    Push(c, c.edx);  // 0052EC17 push edx
    Push(c, c.eax);  // 0052EC18 push eax
    c.eax = R32(c.esi + 0x8u);  // 0052EC19 mov eax, [esi+0x08]
    Push(c, c.ecx);  // 0052EC1C push ecx
    Push(c, c.eax);  // 0052EC1D push eax
    c.ecx = c.ebx;  // 0052EC1E mov ecx, ebx
    W32(c.ebp - 0x4u, 0x0u);  // 0052EC20 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0052E960, 0x0052EC2C);  // 0052EC27 call 0x0052E960
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 0052EC2C mov al, byte ptr [edi]
    c.ecx = R32(c.esi + 0x8u);  // 0052EC2E mov ecx, [esi+0x08]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0052EC31 mov byte ptr [esi], al
    c.edx = R32(c.ecx);  // 0052EC33 mov edx, [ecx]
    c.eax = R32(c.edi + 0x8u);  // 0052EC35 mov eax, [edi+0x08]
    c.ebx = R32(c.eax);  // 0052EC38 mov ebx, [eax]
    W32(c.ebp + 0x8u, c.edx);  // 0052EC3A mov [ebp+0x08], edx
    c.edx = 0u;  // 0052EC3D xor edx, edx
loc_0052EC40:
    c.ecx = R32(c.esi + 0x14u);  // 0052EC40 mov ecx, [esi+0x14]
    if (c.ecx == 0) goto loc_0052ECAA;  // 0052EC45 jz 0x0052ECAA
    c.eax = R32(c.esi + 0x18u);  // 0052EC47 mov eax, [esi+0x18]
    c.eax = c.eax - c.ecx;  // 0052EC4A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052EC4C sar eax, 0x02
    if (c.edx >= c.eax) goto loc_0052ECAA;  // 0052EC51 jnb 0x0052ECAA
    c.eax = R32(c.edi + 0x14u);  // 0052EC53 mov eax, [edi+0x14]
    c.ecx = c.edx * 4;  // 0052EC56 lea ecx, [edx*4]
    c.eax = c.eax + c.ecx;  // 0052EC5D add eax, ecx
    if (c.ebx == R32(c.eax)) {  // 0052EC61 jnz 0x0052EC70
        c.eax = R32(c.esi + 0x14u);  // 0052EC63 mov eax, [esi+0x14]
        c.eax = c.eax + c.ecx;  // 0052EC66 add eax, ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0052EC68 mov ecx, [ebp+0x08]
        W32(c.eax, c.ecx);  // 0052EC6B mov [eax], ecx
        c.edx = c.edx + 1u;  // 0052EC6D inc edx
        goto loc_0052EC40;  // 0052EC6E jmp 0x0052EC40
    }
    c.eax = R32(c.ebp + 0x8u);  // 0052EC70 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0052EC73 mov ecx, [eax]
    c.ebx = R32(c.ebx);  // 0052EC75 mov ebx, [ebx]
    W32(c.ebp + 0x8u, c.ecx);  // 0052EC77 mov [ebp+0x08], ecx
    goto loc_0052EC40;  // 0052EC7A jmp 0x0052EC40
loc_0052ECAA:
    c.ecx = R32(c.ebp - 0xCu);  // 0052ECAA mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052ECAD pop edi
    c.esi = Pop(c);  // 0052ECAE pop esi
    W32(c.fs_base, c.ecx);  // 0052ECAF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052ECB6 pop ebx
    c.esp = c.ebp;  // 0052ECB7 mov esp, ebp
    c.ebp = Pop(c);  // 0052ECB9 pop ebp
    return Ret(c, 0x4);  // 0052ECBA ret 0x04
}

// HashMap_CopyFrom_Catch_KASSPASS (0052EC7C): a catch block of HashMap_CopyFrom_PROLOGUE: the list cleared (std_list_Clear_PROLOGUE_45E540), the buckets reset (std_fill_u32_PROLOGUE) and the exception thrown on; ret 4 (the same code as HashMap_CopyFrom_Catch, 0x0045F71C, of PROLOGUE)
void HashMap_CopyFrom_Catch_KASSPASS(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 0052EC7C mov esi, [ebp-0x14]
    c.ecx = c.esi + 0x4u;  // 0052EC7F lea ecx, [esi+0x04]
    CallAt(c, 0x0052DC30, 0x0052EC87);  // 0052EC82 call 0x0052DC30
    c.eax = R32(c.esi + 0x18u);  // 0052EC87 mov eax, [esi+0x18]
    c.edx = R32(c.esi + 0x8u);  // 0052EC8A mov edx, [esi+0x08]
    c.esi = R32(c.esi + 0x14u);  // 0052EC8D mov esi, [esi+0x14]
    c.ecx = c.ebp + 0x8u;  // 0052EC90 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 0052EC93 push ecx
    Push(c, c.eax);  // 0052EC94 push eax
    Push(c, c.esi);  // 0052EC95 push esi
    W32(c.ebp + 0x8u, c.edx);  // 0052EC96 mov [ebp+0x08], edx
    CallAt(c, 0x0052BD50, 0x0052EC9E);  // 0052EC99 call 0x0052BD50
    c.esp = c.esp + 0xCu;  // 0052EC9E add esp, 0x0C
    Push(c, 0x0u);  // 0052ECA1 push 0x00
    Push(c, 0x0u);  // 0052ECA3 push 0x00
    CallAt(c, 0x001F2302, 0x0052ECAA);  // 0052ECA5 call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0052ECAA mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052ECAD pop edi
    c.esi = Pop(c);  // 0052ECAE pop esi
    W32(c.fs_base, c.ecx);  // 0052ECAF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052ECB6 pop ebx
    c.esp = c.ebp;  // 0052ECB7 mov esp, ebp
    c.ebp = Pop(c);  // 0052ECB9 pop ebp
    return Ret(c, 0x4);  // 0052ECBA ret 0x04
}

// HashMap_CopyFrom_KASSPASS_52EDC0 (0052EDC0): (ecx map, other; ret 4) other's bucket vector size, traits and list copied (WordVector_Resize_PROLOGUE, std_list_InsertRange_PROLOGUE) and the buckets pointed at the copied nodes (the same code as HashMap_CopyFrom_PROLOGUE, 0x0045F650, of PROLOGUE)
void HashMap_CopyFrom_KASSPASS_52EDC0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0052EDC0 push ebp
    c.ebp = c.esp;  // 0052EDC1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0052EDC3 push 0xFFFFFFFF
    Push(c, 0x349380u);  // 0052EDC5 push 0x349380
    c.eax = R32(c.fs_base);  // 0052EDCA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052EDD0 push eax
    W32(c.fs_base, c.esp);  // 0052EDD1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0052EDD8 sub esp, 0x08
    Push(c, c.ebx);  // 0052EDDB push ebx
    Push(c, c.esi);  // 0052EDDC push esi
    Push(c, c.edi);  // 0052EDDD push edi
    c.edi = R32(c.ebp + 0x8u);  // 0052EDDE mov edi, [ebp+0x08]
    c.esi = c.ecx;  // 0052EDE1 mov esi, ecx
    c.ecx = R32(c.edi + 0x14u);  // 0052EDE3 mov ecx, [edi+0x14]
    ua = c.ecx;
    c.edx = R32(c.esi + 0x8u);  // 0052EDE8 mov edx, [esi+0x08]
    W32(c.ebp - 0x10u, c.esp);  // 0052EDEB mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.esi);  // 0052EDEE mov [ebp-0x14], esi
    if (ua == 0) {  // 0052EDF1 jnz 0x0052EDF7
        c.eax = 0u;  // 0052EDF3 xor eax, eax
        goto loc_0052EDFF;  // 0052EDF5 jmp 0x0052EDFF
    }
    c.eax = R32(c.edi + 0x18u);  // 0052EDF7 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 0052EDFA sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052EDFC sar eax, 0x02
loc_0052EDFF:
    Push(c, c.edx);  // 0052EDFF push edx
    c.ecx = c.esi + 0x10u;  // 0052EE00 lea ecx, [esi+0x10]
    Push(c, c.eax);  // 0052EE03 push eax
    CallAt(c, 0x0052E7F0, 0x0052EE09);  // 0052EE04 call 0x0052E7F0
    c.eax = R32(c.edi + 0x20u);  // 0052EE09 mov eax, [edi+0x20]
    W32(c.esi + 0x20u, c.eax);  // 0052EE0C mov [esi+0x20], eax
    c.ecx = R32(c.edi + 0x24u);  // 0052EE0F mov ecx, [edi+0x24]
    W32(c.esi + 0x24u, c.ecx);  // 0052EE12 mov [esi+0x24], ecx
    c.ebx = c.esi + 0x4u;  // 0052EE15 lea ebx, [esi+0x04]
    c.ecx = c.ebx;  // 0052EE18 mov ecx, ebx
    CallAt(c, 0x0045F3A0, 0x0052EE1F);  // 0052EE1A call 0x0045F3A0
    c.eax = R32(c.edi + 0x8u);  // 0052EE1F mov eax, [edi+0x08]
    c.edx = R32(c.ebp + 0x8u);  // 0052EE22 mov edx, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0052EE25 mov ecx, [eax]
    Push(c, c.edx);  // 0052EE27 push edx
    Push(c, c.eax);  // 0052EE28 push eax
    c.eax = R32(c.esi + 0x8u);  // 0052EE29 mov eax, [esi+0x08]
    Push(c, c.ecx);  // 0052EE2C push ecx
    Push(c, c.eax);  // 0052EE2D push eax
    c.ecx = c.ebx;  // 0052EE2E mov ecx, ebx
    W32(c.ebp - 0x4u, 0x0u);  // 0052EE30 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0052EA10, 0x0052EE3C);  // 0052EE37 call 0x0052EA10
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 0052EE3C mov al, byte ptr [edi]
    c.ecx = R32(c.esi + 0x8u);  // 0052EE3E mov ecx, [esi+0x08]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0052EE41 mov byte ptr [esi], al
    c.edx = R32(c.ecx);  // 0052EE43 mov edx, [ecx]
    c.eax = R32(c.edi + 0x8u);  // 0052EE45 mov eax, [edi+0x08]
    c.ebx = R32(c.eax);  // 0052EE48 mov ebx, [eax]
    W32(c.ebp + 0x8u, c.edx);  // 0052EE4A mov [ebp+0x08], edx
    c.edx = 0u;  // 0052EE4D xor edx, edx
loc_0052EE50:
    c.ecx = R32(c.esi + 0x14u);  // 0052EE50 mov ecx, [esi+0x14]
    if (c.ecx == 0) goto loc_0052EEBA;  // 0052EE55 jz 0x0052EEBA
    c.eax = R32(c.esi + 0x18u);  // 0052EE57 mov eax, [esi+0x18]
    c.eax = c.eax - c.ecx;  // 0052EE5A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052EE5C sar eax, 0x02
    if (c.edx >= c.eax) goto loc_0052EEBA;  // 0052EE61 jnb 0x0052EEBA
    c.eax = R32(c.edi + 0x14u);  // 0052EE63 mov eax, [edi+0x14]
    c.ecx = c.edx * 4;  // 0052EE66 lea ecx, [edx*4]
    c.eax = c.eax + c.ecx;  // 0052EE6D add eax, ecx
    if (c.ebx == R32(c.eax)) {  // 0052EE71 jnz 0x0052EE80
        c.eax = R32(c.esi + 0x14u);  // 0052EE73 mov eax, [esi+0x14]
        c.eax = c.eax + c.ecx;  // 0052EE76 add eax, ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0052EE78 mov ecx, [ebp+0x08]
        W32(c.eax, c.ecx);  // 0052EE7B mov [eax], ecx
        c.edx = c.edx + 1u;  // 0052EE7D inc edx
        goto loc_0052EE50;  // 0052EE7E jmp 0x0052EE50
    }
    c.eax = R32(c.ebp + 0x8u);  // 0052EE80 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0052EE83 mov ecx, [eax]
    c.ebx = R32(c.ebx);  // 0052EE85 mov ebx, [ebx]
    W32(c.ebp + 0x8u, c.ecx);  // 0052EE87 mov [ebp+0x08], ecx
    goto loc_0052EE50;  // 0052EE8A jmp 0x0052EE50
loc_0052EEBA:
    c.ecx = R32(c.ebp - 0xCu);  // 0052EEBA mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052EEBD pop edi
    c.esi = Pop(c);  // 0052EEBE pop esi
    W32(c.fs_base, c.ecx);  // 0052EEBF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052EEC6 pop ebx
    c.esp = c.ebp;  // 0052EEC7 mov esp, ebp
    c.ebp = Pop(c);  // 0052EEC9 pop ebp
    return Ret(c, 0x4);  // 0052EECA ret 0x04
}

// HashMap_CopyFrom_Catch_KASSPASS_52EE8C (0052EE8C): a catch block of HashMap_CopyFrom_PROLOGUE: the list cleared (std_list_Clear_PROLOGUE_45E540), the buckets reset (std_fill_u32_PROLOGUE) and the exception thrown on; ret 4 (the same code as HashMap_CopyFrom_Catch, 0x0045F71C, of PROLOGUE)
void HashMap_CopyFrom_Catch_KASSPASS_52EE8C(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 0052EE8C mov esi, [ebp-0x14]
    c.ecx = c.esi + 0x4u;  // 0052EE8F lea ecx, [esi+0x04]
    CallAt(c, 0x0045F3A0, 0x0052EE97);  // 0052EE92 call 0x0045F3A0
    c.eax = R32(c.esi + 0x18u);  // 0052EE97 mov eax, [esi+0x18]
    c.edx = R32(c.esi + 0x8u);  // 0052EE9A mov edx, [esi+0x08]
    c.esi = R32(c.esi + 0x14u);  // 0052EE9D mov esi, [esi+0x14]
    c.ecx = c.ebp + 0x8u;  // 0052EEA0 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 0052EEA3 push ecx
    Push(c, c.eax);  // 0052EEA4 push eax
    Push(c, c.esi);  // 0052EEA5 push esi
    W32(c.ebp + 0x8u, c.edx);  // 0052EEA6 mov [ebp+0x08], edx
    CallAt(c, 0x0052BD50, 0x0052EEAE);  // 0052EEA9 call 0x0052BD50
    c.esp = c.esp + 0xCu;  // 0052EEAE add esp, 0x0C
    Push(c, 0x0u);  // 0052EEB1 push 0x00
    Push(c, 0x0u);  // 0052EEB3 push 0x00
    CallAt(c, 0x001F2302, 0x0052EEBA);  // 0052EEB5 call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0052EEBA mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052EEBD pop edi
    c.esi = Pop(c);  // 0052EEBE pop esi
    W32(c.fs_base, c.ecx);  // 0052EEBF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052EEC6 pop ebx
    c.esp = c.ebp;  // 0052EEC7 mov esp, ebp
    c.ebp = Pop(c);  // 0052EEC9 pop ebp
    return Ret(c, 0x4);  // 0052EECA ret 0x04
}

// HashMap_Insert_KASSPASS (0052F190): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_KASSPASS(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0052F190 push ecx
    Push(c, c.ebx);  // 0052F191 push ebx
    Push(c, c.ebp);  // 0052F192 push ebp
    Push(c, c.esi);  // 0052F193 push esi
    c.esi = c.ecx;  // 0052F194 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0052F196 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0052F199 push edi
    c.edi = R32(c.esi + 0x24u);  // 0052F19A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0052F19D shr eax, 0x02
    if (c.edi > c.eax) goto loc_0052F2F9;  // 0052F1A2 jnbe 0x0052F2F9
    c.edx = R32(c.esi + 0x14u);  // 0052F1A8 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0052F1AD lea ecx, [esi+0x10]
    if (ua == 0) {  // 0052F1B0 jnz 0x0052F1B6
        c.eax = 0u;  // 0052F1B2 xor eax, eax
        goto loc_0052F1BE;  // 0052F1B4 jmp 0x0052F1BE
    }
    c.eax = R32(c.ecx + 0x8u);  // 0052F1B6 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0052F1B9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052F1BB sar eax, 0x02
loc_0052F1BE:
    c.eax = c.eax - 1u;  // 0052F1BE dec eax
    if (c.eax > c.edi) goto loc_0052F1EC;  // 0052F1C1 jnbe 0x0052F1EC
    c.edx = R32(c.ecx + 0x4u);  // 0052F1C3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0052F1C8 jnz 0x0052F1CE
        c.eax = 0u;  // 0052F1CA xor eax, eax
        goto loc_0052F1D6;  // 0052F1CC jmp 0x0052F1D6
    }
    c.eax = R32(c.ecx + 0x8u);  // 0052F1CE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0052F1D1 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052F1D3 sar eax, 0x02
loc_0052F1D6:
    c.edx = R32(c.esi + 0x8u);  // 0052F1D6 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0052F1D9 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0052F1DD mov [esi+0x20], eax
    Push(c, c.edx);  // 0052F1E0 push edx
    c.eax = c.eax + 0x2u;  // 0052F1E1 add eax, 0x02
    Push(c, c.eax);  // 0052F1E4 push eax
    CallAt(c, 0x0052E7F0, 0x0052F1EA);  // 0052F1E5 call 0x0052E7F0
    goto loc_0052F1FA;  // 0052F1EA jmp 0x0052F1FA
loc_0052F1EC:
    c.eax = R32(c.esi + 0x20u);  // 0052F1EC mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0052F1FA;  // 0052F1F1 jnb 0x0052F1FA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0052F1F3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0052F1F7 mov [esi+0x20], ecx
loc_0052F1FA:
    c.eax = R32(c.esi + 0x20u);  // 0052F1FA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0052F1FD mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0052F200 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0052F203 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0052F205 sub edx, eax
    c.edx = c.edx - 1u;  // 0052F207 dec edx
    c.ebx = c.edx * 4;  // 0052F208 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0052F20F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0052F212 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0052F218 mov [esp+0x10], edx
    if (ua == ub) goto loc_0052F2F6;  // 0052F21C jz 0x0052F2F6
loc_0052F222:
    c.eax = R32(c.edi + 0x8u);  // 0052F222 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0052F225 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0052F228 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0052F22D and eax, ebp
    if (c.eax == c.edx) {  // 0052F231 jnz 0x0052F23A
        c.edi = R32(c.edi);  // 0052F233 mov edi, [edi]
        goto loc_0052F2DC;  // 0052F235 jmp 0x0052F2DC
    }
    c.ebp = R32(c.edi);  // 0052F23A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0052F2B2;  // 0052F23F jz 0x0052F2B2
    c.ecx = R32(c.esi + 0x14u);  // 0052F241 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0052F244 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0052F248 mov eax, edx
    if (ua != ub) goto loc_0052F26A;  // 0052F24A jnz 0x0052F26A
    c.esp = c.esp;  // 0052F24C lea esp, [esp]
loc_0052F250:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0052F252 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0052F255 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0052F258 mov [ecx], ebp
    if (ua == 0) goto loc_0052F26A;  // 0052F25A jz 0x0052F26A
    c.ecx = R32(c.esi + 0x14u);  // 0052F25C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0052F25F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0052F260 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0052F265 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0052F250;  // 0052F268 jz 0x0052F250
loc_0052F26A:
    c.ebx = R32(c.esi + 0x8u);  // 0052F26A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0052F26D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 0052F272 jz 0x0052F27F
        Push(c, 0x0u);  // 0052F274 push 0x00
        CallAt(c, 0x0052E620, 0x0052F27B);  // 0052F276 call 0x0052E620
        c.edx = R32(c.esp + 0x10u);  // 0052F27B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0052F27F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0052F282 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0052F284 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0052F287 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0052F289 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0052F28C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0052F28E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0052F291 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0052F294 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0052F297 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0052F29A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0052F29D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0052F2A0 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0052F2A3 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0052F2A6 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0052F2A9 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0052F2AC lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0052F2B0 mov [ecx], eax
loc_0052F2B2:
    c.eax = R32(c.esi + 0x24u);  // 0052F2B2 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0052F2D5;  // 0052F2B7 jnb 0x0052F2D5
    c.esp = c.esp;  // 0052F2B9 lea esp, [esp]
loc_0052F2C0:
    c.ecx = R32(c.esi + 0x14u);  // 0052F2C0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0052F2C3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0052F2C9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0052F2D5;  // 0052F2CC jnz 0x0052F2D5
    c.eax = c.eax - 1u;  // 0052F2CE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0052F2D1 mov [ecx], edi
    if (ua < ub) goto loc_0052F2C0;  // 0052F2D3 jb 0x0052F2C0
loc_0052F2D5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0052F2F6;  // 0052F2D8 jz 0x0052F2F6
    c.edi = c.ebp;  // 0052F2DA mov edi, ebp
loc_0052F2DC:
    c.eax = R32(c.esi + 0x14u);  // 0052F2DC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0052F2DF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0052F2E6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0052F2EC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0052F222;  // 0052F2F0 jnz 0x0052F222
loc_0052F2F6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0052F2F6 inc [esi+0x24]
loc_0052F2F9:
    c.ebp = R32(c.esp + 0x1Cu);  // 0052F2F9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0052F2FD mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0052F300 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0052F303 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0052F306 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0052F308 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0052F30D and eax, ecx
    if (c.edi <= c.eax) {  // 0052F311 jnbe 0x0052F31C
        c.ecx = c.ecx >> 1u;  // 0052F313 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0052F315 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0052F318 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0052F31A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0052F31C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0052F31F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0052F326 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0052F32A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0052F32E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0052F349;  // 0052F333 jz 0x0052F349
loc_0052F335:
    c.edi = R32(c.edi + 0x4u);  // 0052F335 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_0052F3B9;  // 0052F33B jbe 0x0052F3B9
    c.eax = R32(c.esi + 0x14u);  // 0052F33D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0052F340 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0052F343 add eax, ebx
    if (c.edi != c.ecx) goto loc_0052F335;  // 0052F347 jnz 0x0052F335
loc_0052F349:
    c.edx = R32(c.edi + 0x4u);  // 0052F349 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0052F34C push ebp
    Push(c, c.edx);  // 0052F34D push edx
    c.ecx = c.esi + 0x4u;  // 0052F34E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 0052F351 push edi
    CallAt(c, 0x0052DEC0, 0x0052F357);  // 0052F352 call 0x0052DEC0
    Push(c, 0x1u);  // 0052F357 push 0x01
    c.ecx = c.esi + 0x4u;  // 0052F359 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0052F35C mov ebp, eax
    CallAt(c, 0x0052E620, 0x0052F363);  // 0052F35E call 0x0052E620
    W32(c.edi + 0x4u, c.ebp);  // 0052F363 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 0052F366 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 0052F369 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0052F36B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0052F36E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0052F371 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0052F374 add eax, ebx
    if (c.edi != c.edx) goto loc_0052F3A7;  // 0052F378 jnz 0x0052F3A7
    c.ebx = c.ebx;  // 0052F37A lea ebx, [ebx]
loc_0052F380:
    c.eax = R32(c.esi + 0x14u);  // 0052F380 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0052F383 add eax, ebx
    W32(c.eax, c.ecx);  // 0052F385 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0052F387 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0052F3A7;  // 0052F38D jz 0x0052F3A7
    c.eax = c.eax - 1u;  // 0052F38F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 0052F390 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 0052F394 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0052F39B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0052F39E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0052F3A1 add eax, ebx
    if (c.edi == c.edx) goto loc_0052F380;  // 0052F3A5 jz 0x0052F380
loc_0052F3A7:
    c.eax = R32(c.esp + 0x18u);  // 0052F3A7 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0052F3AB pop edi
    c.esi = Pop(c);  // 0052F3AC pop esi
    c.ebp = Pop(c);  // 0052F3AD pop ebp
    W32(c.eax, c.ecx);  // 0052F3AE mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 0052F3B0 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0052F3B4 pop ebx
    c.ecx = Pop(c);  // 0052F3B5 pop ecx
    return Ret(c, 0x8);  // 0052F3B6 ret 0x08
loc_0052F3B9:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_0052F3BF;  // 0052F3B9 jnb 0x0052F3BF (reached only from 0052F33B jbe 0x0052F3B9 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0052F3BB mov edi, [edi]
    goto loc_0052F349;  // 0052F3BD jmp 0x0052F349
loc_0052F3BF:
    c.eax = R32(c.esp + 0x18u);  // 0052F3BF mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 0052F3C3 mov [eax], edi
    c.edi = Pop(c);  // 0052F3C5 pop edi
    c.esi = Pop(c);  // 0052F3C6 pop esi
    c.ebp = Pop(c);  // 0052F3C7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0052F3C8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0052F3CC pop ebx
    c.ecx = Pop(c);  // 0052F3CD pop ecx
    return Ret(c, 0x8);  // 0052F3CE ret 0x08
}

// Scr_StartThread_ent_KASSPASS_2 (0050CFB0): calls Scr_GetArgStrings, DynArray_Resize, Scr_Free, ScriptString_Release; the script interface's 0x922928, 0x92216C; a loop; an SEH frame (the same code as Scr_StartThread_ent_KASSPASS_2, 0x00509EE0, of KASSPASS)
void Scr_StartThread_ent_KASSPASS_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0050CFB0 push 0xFFFFFFFF
    Push(c, 0x347C07u);  // 0050CFB2 push 0x347C07
    c.eax = R32(c.fs_base);  // 0050CFB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050CFBD push eax
    W32(c.fs_base, c.esp);  // 0050CFBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0050CFC5 sub esp, 0x0C
    Push(c, c.ebx);  // 0050CFC8 push ebx
    Push(c, c.esi);  // 0050CFC9 push esi
    c.ebx = 0u;  // 0050CFCA xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0050CFCC mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 0050CFD0 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0050CFD4 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0050CFD8 mov [esp+0x10], ebx
    Push(c, c.ebx);  // 0050CFDC push ebx
    c.ecx = c.esp + 0xCu;  // 0050CFDD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0050CFE1 push ecx
    c.eax = 0x2D36ED4Eu;  // 0050CFE2 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0050CFE7 push eax
    c.edx = c.esp + 0x30u;  // 0050CFE8 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0050CFEC push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0050CFED mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x0050CFF7);  // 0050CFF2 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x20u);  // 0050CFF7 mov ecx, [esp+0x20]
    c.eax = 0u;  // 0050CFFB xor eax, eax
    c.esp = c.esp + 0x10u;  // 0050CFFD add esp, 0x10
    c.esi = 0u;  // 0050D000 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0050D004 setnle al
    if (c.eax == c.ebx) goto loc_0050D07A;  // 0050D009 jz 0x0050D07A
    Push(c, c.edi);  // 0050D00B push edi
    c.esp = c.esp;  // 0050D00C lea esp, [esp]
loc_0050D010:
    if (c.esi < c.ecx) {  // 0050D012 jnb 0x0050D01D
        c.eax = R32(c.esp + 0xCu);  // 0050D014 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 0050D018 lea eax, [eax+esi*4]
        goto loc_0050D035;  // 0050D01B jmp 0x0050D035
    }
    c.eax = c.esi + 0x1u;  // 0050D01D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0050D020 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0050D023 push ecx
    Push(c, c.eax);  // 0050D024 push eax
    c.ecx = c.esp + 0x14u;  // 0050D025 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x0050D02E);  // 0050D029 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 0050D02E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 0050D032 lea eax, [edx+esi*4]
loc_0050D035:
    c.edi = R32(c.eax);  // 0050D035 mov edi, [eax]
    Push(c, 0xCu);  // 0050D037 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050D03F);  // 0050D039 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050D03F add esp, 0x04
    if (c.eax != c.ebx) {  // 0050D044 jz 0x0050D058
        W32(c.eax, 0x7F5BA0u);  // 0050D046 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x509430u);  // 0050D04C mov dword ptr [eax+0x04], 0x509430
        W32(c.eax + 0x8u, c.edi);  // 0050D053 mov [eax+0x08], edi
        goto loc_0050D05A;  // 0050D056 jmp 0x0050D05A
    }
    c.eax = 0u;  // 0050D058 xor eax, eax
loc_0050D05A:
    Push(c, c.ebx);  // 0050D05A push ebx
    Push(c, c.eax);  // 0050D05B push eax
    Push(c, c.edi);  // 0050D05C push edi
    Push(c, c.ebx);  // 0050D05D push ebx
    Push(c, c.ebx);  // 0050D05E push ebx
    Push(c, c.ebx);  // 0050D05F push ebx
    CallAt(c, R32(0x92216Cu), 0x0050D066);  // 0050D060 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0050D066 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0050D06A add esp, 0x18
    c.esi = c.esi + 1u;  // 0050D06D inc esi
    c.eax = 0u;  // 0050D06E xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0050D072 setl al
    if (c.eax != c.ebx) goto loc_0050D010;  // 0050D077 jnz 0x0050D010
    c.edi = Pop(c);  // 0050D079 pop edi
loc_0050D07A:
    c.eax = R32(c.esp + 0x8u);  // 0050D07A mov eax, [esp+0x08]
    c.esi = Pop(c);  // 0050D07E pop esi
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 0050D07F mov byte ptr [esp+0x18], bl
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);  // 0050D085 pop ebx
    if (ua != ub) {  // 0050D086 jz 0x0050D091
        Push(c, c.eax);  // 0050D088 push eax
        CallAt(c, 0x002F5E10, 0x0050D08E);  // 0050D089 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050D08E add esp, 0x04
    }
    c.ecx = c.esp + 0x1Cu;  // 0050D091 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0050D095 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050D0A2);  // 0050D09D call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0050D0A2 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0050D0A6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0050D0AD add esp, 0x18
    return Ret(c);  // 0050D0B0 ret
}

// BroScr_SetWheelSmokeFxCall_KASSPASS (00510190): the texts day; calls HashMap_CopyCtor_PROLOGUE_6, HashMap_Dtor_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_FromText, Scr_SetMenuStrings (the same code as BroScr_SetWheelSmokeFxCall_TUNISIA, 0x004D99D0, of TUNISIA)
void BroScr_SetWheelSmokeFxCall_KASSPASS(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 00510190 sub esp, 0x2C
    c.eax = R32(0x921DBCu);  // 00510193 mov eax, [0x00921DBC]
    c.eax = c.eax + 0x57Cu;  // 00510198 add eax, 0x57C
    Push(c, c.eax);  // 0051019D push eax
    c.ecx = c.esp + 0x8u;  // 0051019E lea ecx, [esp+0x08]
    CallAt(c, 0x00460D40, 0x005101A7);  // 005101A2 call 0x00460D40
    c.ecx = c.esp + 0x4u;  // 005101A7 lea ecx, [esp+0x04]
    CallAt(c, 0x0045EBE0, 0x005101B0);  // 005101AB call 0x0045EBE0
    c.ecx = R32(0x921DBCu);  // 005101B0 mov ecx, [0x00921DBC]
    c.eax = c.esp;  // 005101B6 lea eax, [esp]
    Push(c, c.eax);  // 005101B9 push eax
    c.ecx = c.ecx + 0x57Cu;  // 005101BA add ecx, 0x57C
    W32(c.esp + 0x4u, 0x438C482Fu);  // 005101C0 mov dword ptr [esp+0x04], 0x438C482F
    CallAt(c, 0x00461120, 0x005101CD);  // 005101C8 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 005101D0 jnz 0x005101F8
        Push(c, c.ecx);  // 005101D2 push ecx
        c.ecx = c.esp;  // 005101D3 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 005101D5 mov [esp+0x04], esp
        Push(c, 0x7FF364u);  // 005101D9 push 0x7FF364
        CallAt(c, 0x0011EB50, 0x005101E3);  // 005101DE call 0x0011EB50
        Push(c, c.ecx);  // 005101E3 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 005101E4 mov ecx, [esp+0x38]
        c.eax = c.esp;  // 005101E8 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 005101EA mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 005101EE mov [eax], ecx
        CallAt(c, 0x0015D170, 0x005101F5);  // 005101F0 call 0x0015D170
        c.esp = c.esp + 0x8u;  // 005101F5 add esp, 0x08
    }
    c.esp = c.esp + 0x2Cu;  // 005101F8 add esp, 0x2C
    return Ret(c);  // 005101FB ret
}

// BroScr_SetWheelSmokeFxCall_KASSPASS_510200 (00510200): the texts day; calls HashMap_CopyCtor_PROLOGUE_6, HashMap_Dtor_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_FromText, Scr_SetMenuStrings (the same code as BroScr_SetWheelSmokeFxCall_TUNISIA, 0x004D99D0, of TUNISIA)
void BroScr_SetWheelSmokeFxCall_KASSPASS_510200(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 00510200 sub esp, 0x2C
    c.eax = R32(0x921DBCu);  // 00510203 mov eax, [0x00921DBC]
    c.eax = c.eax + 0x57Cu;  // 00510208 add eax, 0x57C
    Push(c, c.eax);  // 0051020D push eax
    c.ecx = c.esp + 0x8u;  // 0051020E lea ecx, [esp+0x08]
    CallAt(c, 0x00460D40, 0x00510217);  // 00510212 call 0x00460D40
    c.ecx = c.esp + 0x4u;  // 00510217 lea ecx, [esp+0x04]
    CallAt(c, 0x0045EBE0, 0x00510220);  // 0051021B call 0x0045EBE0
    c.ecx = R32(0x921DBCu);  // 00510220 mov ecx, [0x00921DBC]
    c.eax = c.esp;  // 00510226 lea eax, [esp]
    Push(c, c.eax);  // 00510229 push eax
    c.ecx = c.ecx + 0x57Cu;  // 0051022A add ecx, 0x57C
    W32(c.esp + 0x4u, 0x438C482Fu);  // 00510230 mov dword ptr [esp+0x04], 0x438C482F
    CallAt(c, 0x00461120, 0x0051023D);  // 00510238 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 00510240 jnz 0x00510268
        Push(c, c.ecx);  // 00510242 push ecx
        c.ecx = c.esp;  // 00510243 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 00510245 mov [esp+0x04], esp
        Push(c, 0x7FF364u);  // 00510249 push 0x7FF364
        CallAt(c, 0x0011EB50, 0x00510253);  // 0051024E call 0x0011EB50
        Push(c, c.ecx);  // 00510253 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 00510254 mov ecx, [esp+0x38]
        c.eax = c.esp;  // 00510258 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 0051025A mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 0051025E mov [eax], ecx
        CallAt(c, 0x0015D170, 0x00510265);  // 00510260 call 0x0015D170
        c.esp = c.esp + 0x8u;  // 00510265 add esp, 0x08
    }
    c.esp = c.esp + 0x2Cu;  // 00510268 add esp, 0x2C
    return Ret(c);  // 0051026B ret
}

// BroLvl_kasspass_ThreadImport520440 (00520440): a thread import; calls Scr_AddThreadImport (the same code as BroLvl_kasspass_ThreadImport516F90, 0x00516F90, of KASSPASS)
void BroLvl_kasspass_ThreadImport520440(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 00520440 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00520447 jz 0x0052044E
        c.ecx = c.eax + 0x4u;  // 00520449 lea ecx, [eax+0x04]
        goto loc_00520450;  // 0052044C jmp 0x00520450
    }
    c.ecx = 0u;  // 0052044E xor ecx, ecx
loc_00520450:
    Push(c, c.ecx);  // 00520450 push ecx
    c.ecx = R32(c.ecx);  // 00520451 mov ecx, [ecx]
    c.eax = c.esp;  // 00520453 mov eax, esp
    Push(c, 0x4FF110u);  // 00520455 push 0x4FF110
    Push(c, 0x0u);  // 0052045A push 0x00
    Push(c, 0x0u);  // 0052045C push 0x00
    Push(c, 0x0u);  // 0052045E push 0x00
    Push(c, 0x0u);  // 00520460 push 0x00
    W32(c.eax, c.ecx);  // 00520462 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00520469);  // 00520464 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00520469 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0052046E add esp, 0x18
    if (c.eax != 0) {  // 00520473 jz 0x0052047A
        c.ecx = c.eax + 0x4u;  // 00520475 lea ecx, [eax+0x04]
        goto loc_0052047C;  // 00520478 jmp 0x0052047C
    }
    c.ecx = 0u;  // 0052047A xor ecx, ecx
loc_0052047C:
    c.edx = R32(c.ecx);  // 0052047C mov edx, [ecx]
    Push(c, c.ecx);  // 0052047E push ecx
    c.eax = c.esp;  // 0052047F mov eax, esp
    Push(c, 0x516400u);  // 00520481 push 0x516400
    Push(c, 0x0u);  // 00520486 push 0x00
    Push(c, 0x0u);  // 00520488 push 0x00
    Push(c, 0x0u);  // 0052048A push 0x00
    Push(c, 0x0u);  // 0052048C push 0x00
    W32(c.eax, c.edx);  // 0052048E mov [eax], edx
    CallAt(c, 0x0011A910, 0x00520495);  // 00520490 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00520495 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0052049A add esp, 0x18
    if (c.eax != 0) {  // 0052049F jz 0x005204A6
        c.ecx = c.eax + 0x4u;  // 005204A1 lea ecx, [eax+0x04]
        goto loc_005204A8;  // 005204A4 jmp 0x005204A8
    }
    c.ecx = 0u;  // 005204A6 xor ecx, ecx
loc_005204A8:
    Push(c, c.ecx);  // 005204A8 push ecx
    c.ecx = R32(c.ecx);  // 005204A9 mov ecx, [ecx]
    c.eax = c.esp;  // 005204AB mov eax, esp
    Push(c, 0x51D940u);  // 005204AD push 0x51D940
    Push(c, 0x0u);  // 005204B2 push 0x00
    Push(c, 0x0u);  // 005204B4 push 0x00
    Push(c, 0x0u);  // 005204B6 push 0x00
    Push(c, 0x0u);  // 005204B8 push 0x00
    W32(c.eax, c.ecx);  // 005204BA mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005204C1);  // 005204BC call 0x0011A910
    c.eax = R32(0x921DBCu);  // 005204C1 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005204C6 add esp, 0x18
    if (c.eax != 0) {  // 005204CB jz 0x005204D2
        c.eax = c.eax + 0x4u;  // 005204CD add eax, 0x04
        goto loc_005204D4;  // 005204D0 jmp 0x005204D4
    }
    c.eax = 0u;  // 005204D2 xor eax, eax
loc_005204D4:
    c.edx = R32(c.eax);  // 005204D4 mov edx, [eax]
    Push(c, c.ecx);  // 005204D6 push ecx
    c.ecx = c.esp;  // 005204D7 mov ecx, esp
    Push(c, 0x51E400u);  // 005204D9 push 0x51E400
    Push(c, 0x0u);  // 005204DE push 0x00
    Push(c, 0x0u);  // 005204E0 push 0x00
    Push(c, 0x0u);  // 005204E2 push 0x00
    Push(c, 0x0u);  // 005204E4 push 0x00
    W32(c.ecx, c.edx);  // 005204E6 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x005204ED);  // 005204E8 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005204ED add esp, 0x18
    return Ret(c);  // 005204F0 ret
}

// BroLvl_kasserine_pass_SetupJeepDrones_1_KASSPASS (0051B210): the texts c_1stinfafr_lod1_multi_4, kasspass_jeep_drones, worldmodel_m1, G_TOMP_World; calls HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, ScriptString_SetText, StringMap_Index_PROLOGUE_461120, ScrIface_Jump9E8, KeyTable_GetOrAdd4FCDC42E (the same code as BroLvl_kasserine_pass_SetupJeepDrones_1, 0x0051B060, of KASSPASS)
void BroLvl_kasserine_pass_SetupJeepDrones_1_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 0051B210 sub esp, 0x08
    Push(c, c.esi);  // 0051B213 push esi
    Push(c, 0x801BACu);  // 0051B214 push 0x801BAC
    c.eax = c.esp + 0x8u;  // 0051B219 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0051B21D push eax
    c.ecx = c.esp + 0x10u;  // 0051B21E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051B222 push ecx
    c.ecx = R32(0x921DBCu);  // 0051B223 mov ecx, [0x00921DBC]
    c.esi = 0x2066E3C6u;  // 0051B229 mov esi, 0x2066E3C6
    c.ecx = c.ecx + 0x814u;  // 0051B22E add ecx, 0x814
    W32(c.esp + 0x10u, 0x0u);  // 0051B234 mov dword ptr [esp+0x10], 0x00
    W32(c.esp + 0x14u, c.esi);  // 0051B23C mov [esp+0x14], esi
    CallAt(c, 0x004642B0, 0x0051B245);  // 0051B240 call 0x004642B0
    c.ecx = c.eax;  // 0051B245 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B24C);  // 0051B247 call 0x00461230
    c.ecx = c.eax;  // 0051B24C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B253);  // 0051B24E call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 0051B253 mov ecx, [0x00921DBC]
    Push(c, 0x801BACu);  // 0051B259 push 0x801BAC
    c.edx = c.esp + 0xCu;  // 0051B25E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0051B262 push edx
    c.eax = c.esp + 0xCu;  // 0051B263 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0051B267 push eax
    c.ecx = c.ecx + 0x814u;  // 0051B268 add ecx, 0x814
    W32(c.esp + 0x14u, 0x1u);  // 0051B26E mov dword ptr [esp+0x14], 0x01
    W32(c.esp + 0x10u, c.esi);  // 0051B276 mov [esp+0x10], esi
    CallAt(c, 0x004642B0, 0x0051B27F);  // 0051B27A call 0x004642B0
    c.ecx = c.eax;  // 0051B27F mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B286);  // 0051B281 call 0x00461230
    c.ecx = c.eax;  // 0051B286 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B28D);  // 0051B288 call 0x0011DD20
    Push(c, 0x7FFAA0u);  // 0051B28D push 0x7FFAA0
    c.ecx = c.esp + 0xCu;  // 0051B292 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0051B296 push ecx
    c.ecx = R32(0x921DBCu);  // 0051B297 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x238u;  // 0051B29D add ecx, 0x238
    W32(c.esp + 0x10u, c.esi);  // 0051B2A3 mov [esp+0x10], esi
    CallAt(c, 0x00461120, 0x0051B2AC);  // 0051B2A7 call 0x00461120
    c.ecx = c.eax;  // 0051B2AC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B2B3);  // 0051B2AE call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 0051B2B3 mov ecx, [0x00921DBC]
    Push(c, 0x7F8584u);  // 0051B2B9 push 0x7F8584
    c.edx = c.esp + 0xCu;  // 0051B2BE lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0051B2C2 push edx
    c.eax = c.esp + 0xCu;  // 0051B2C3 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0051B2C7 push eax
    c.ecx = c.ecx + 0x274u;  // 0051B2C8 add ecx, 0x274
    W32(c.esp + 0x14u, 0x0u);  // 0051B2CE mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x10u, c.esi);  // 0051B2D6 mov [esp+0x10], esi
    CallAt(c, 0x004642B0, 0x0051B2DF);  // 0051B2DA call 0x004642B0
    c.ecx = c.eax;  // 0051B2DF mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B2E6);  // 0051B2E1 call 0x00461230
    c.ecx = c.eax;  // 0051B2E6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B2ED);  // 0051B2E8 call 0x0011DD20
    Push(c, 0x801B9Cu);  // 0051B2ED push 0x801B9C
    c.ecx = c.esp + 0xCu;  // 0051B2F2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0051B2F6 push ecx
    c.ecx = R32(0x921DBCu);  // 0051B2F7 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0xCu;  // 0051B2FD lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0051B301 push edx
    c.ecx = c.ecx + 0x274u;  // 0051B302 add ecx, 0x274
    W32(c.esp + 0x14u, 0x1u);  // 0051B308 mov dword ptr [esp+0x14], 0x01
    W32(c.esp + 0x10u, c.esi);  // 0051B310 mov [esp+0x10], esi
    CallAt(c, 0x004642B0, 0x0051B319);  // 0051B314 call 0x004642B0
    c.ecx = c.eax;  // 0051B319 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B320);  // 0051B31B call 0x00461230
    c.ecx = c.eax;  // 0051B320 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B327);  // 0051B322 call 0x0011DD20
    c.eax = R32(0x921DBCu);  // 0051B327 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 0051B32C mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0051B32F push ecx
    CallAt(c, 0x0011DB20, 0x0051B335);  // 0051B330 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051B335 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 0051B33A pop esi
    if (ua == 0) {  // 0051B33B jnz 0x0051B342
        c.eax = 0x922E94u;  // 0051B33D mov eax, 0x922E94
    }
    Push(c, 0x94CFE0D8u);  // 0051B342 push 0x94CFE0D8
    c.ecx = c.eax + 0x14u;  // 0051B347 lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x0051B34F);  // 0051B34A call 0x0011D0D0
    c.edx = R32(0x8C8768u);  // 0051B34F mov edx, [0x008C8768]
    W32(c.eax, c.edx);  // 0051B355 mov [eax], edx
    c.eax = R32(0x921DBCu);  // 0051B357 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 0051B35C mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0051B35F push ecx
    CallAt(c, 0x0011DB20, 0x0051B365);  // 0051B360 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051B365 add esp, 0x04
    if (c.eax == 0) {  // 0051B36A jnz 0x0051B371
        c.eax = 0x922E94u;  // 0051B36C mov eax, 0x922E94
    }
    Push(c, 0x94CFE0DBu);  // 0051B371 push 0x94CFE0DB
    c.ecx = c.eax + 0x14u;  // 0051B376 lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x0051B37E);  // 0051B379 call 0x0011D0D0
    c.edx = R32(0x8C8768u);  // 0051B37E mov edx, [0x008C8768]
    W32(c.eax, c.edx);  // 0051B384 mov [eax], edx
    c.eax = R32(0x921DBCu);  // 0051B386 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 0051B38B mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0051B38E push ecx
    CallAt(c, 0x0011DB20, 0x0051B394);  // 0051B38F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051B394 add esp, 0x04
    if (c.eax == 0) {  // 0051B399 jnz 0x0051B3A0
        c.eax = 0x922E94u;  // 0051B39B mov eax, 0x922E94
    }
    Push(c, 0x94CFE0DAu);  // 0051B3A0 push 0x94CFE0DA
    c.ecx = c.eax + 0x14u;  // 0051B3A5 lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x0051B3AD);  // 0051B3A8 call 0x0011D0D0
    c.edx = R32(0x8C8768u);  // 0051B3AD mov edx, [0x008C8768]
    W32(c.eax, c.edx);  // 0051B3B3 mov [eax], edx
    c.esp = c.esp + 0x8u;  // 0051B3B5 add esp, 0x08
    return Ret(c);  // 0051B3B8 ret
}

// BroLvl_kasserine_pass_SetupJeepDrones_1_KASSPASS_51B3C0 (0051B3C0): the texts c_1stinfafr_lod1_multi_4, kasspass_jeep_drones, worldmodel_m1, G_TOMP_World; calls HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, ScriptString_SetText, StringMap_Index_PROLOGUE_461120, ScrIface_Jump9E8, KeyTable_GetOrAdd4FCDC42E (the same code as BroLvl_kasserine_pass_SetupJeepDrones_1, 0x0051B060, of KASSPASS)
void BroLvl_kasserine_pass_SetupJeepDrones_1_KASSPASS_51B3C0(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 0051B3C0 sub esp, 0x08
    Push(c, c.esi);  // 0051B3C3 push esi
    Push(c, 0x801BACu);  // 0051B3C4 push 0x801BAC
    c.eax = c.esp + 0x8u;  // 0051B3C9 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0051B3CD push eax
    c.ecx = c.esp + 0x10u;  // 0051B3CE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051B3D2 push ecx
    c.ecx = R32(0x921DBCu);  // 0051B3D3 mov ecx, [0x00921DBC]
    c.esi = 0xC966B4D2u;  // 0051B3D9 mov esi, 0xC966B4D2
    c.ecx = c.ecx + 0x814u;  // 0051B3DE add ecx, 0x814
    W32(c.esp + 0x10u, 0x0u);  // 0051B3E4 mov dword ptr [esp+0x10], 0x00
    W32(c.esp + 0x14u, c.esi);  // 0051B3EC mov [esp+0x14], esi
    CallAt(c, 0x004642B0, 0x0051B3F5);  // 0051B3F0 call 0x004642B0
    c.ecx = c.eax;  // 0051B3F5 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B3FC);  // 0051B3F7 call 0x00461230
    c.ecx = c.eax;  // 0051B3FC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B403);  // 0051B3FE call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 0051B403 mov ecx, [0x00921DBC]
    Push(c, 0x801BACu);  // 0051B409 push 0x801BAC
    c.edx = c.esp + 0xCu;  // 0051B40E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0051B412 push edx
    c.eax = c.esp + 0xCu;  // 0051B413 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0051B417 push eax
    c.ecx = c.ecx + 0x814u;  // 0051B418 add ecx, 0x814
    W32(c.esp + 0x14u, 0x1u);  // 0051B41E mov dword ptr [esp+0x14], 0x01
    W32(c.esp + 0x10u, c.esi);  // 0051B426 mov [esp+0x10], esi
    CallAt(c, 0x004642B0, 0x0051B42F);  // 0051B42A call 0x004642B0
    c.ecx = c.eax;  // 0051B42F mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B436);  // 0051B431 call 0x00461230
    c.ecx = c.eax;  // 0051B436 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B43D);  // 0051B438 call 0x0011DD20
    Push(c, 0x7FFAA0u);  // 0051B43D push 0x7FFAA0
    c.ecx = c.esp + 0xCu;  // 0051B442 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0051B446 push ecx
    c.ecx = R32(0x921DBCu);  // 0051B447 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x238u;  // 0051B44D add ecx, 0x238
    W32(c.esp + 0x10u, c.esi);  // 0051B453 mov [esp+0x10], esi
    CallAt(c, 0x00461120, 0x0051B45C);  // 0051B457 call 0x00461120
    c.ecx = c.eax;  // 0051B45C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B463);  // 0051B45E call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 0051B463 mov ecx, [0x00921DBC]
    Push(c, 0x7F8584u);  // 0051B469 push 0x7F8584
    c.edx = c.esp + 0xCu;  // 0051B46E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0051B472 push edx
    c.eax = c.esp + 0xCu;  // 0051B473 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0051B477 push eax
    c.ecx = c.ecx + 0x274u;  // 0051B478 add ecx, 0x274
    W32(c.esp + 0x14u, 0x0u);  // 0051B47E mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x10u, c.esi);  // 0051B486 mov [esp+0x10], esi
    CallAt(c, 0x004642B0, 0x0051B48F);  // 0051B48A call 0x004642B0
    c.ecx = c.eax;  // 0051B48F mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B496);  // 0051B491 call 0x00461230
    c.ecx = c.eax;  // 0051B496 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B49D);  // 0051B498 call 0x0011DD20
    Push(c, 0x801B9Cu);  // 0051B49D push 0x801B9C
    c.ecx = c.esp + 0xCu;  // 0051B4A2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0051B4A6 push ecx
    c.ecx = R32(0x921DBCu);  // 0051B4A7 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0xCu;  // 0051B4AD lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0051B4B1 push edx
    c.ecx = c.ecx + 0x274u;  // 0051B4B2 add ecx, 0x274
    W32(c.esp + 0x14u, 0x1u);  // 0051B4B8 mov dword ptr [esp+0x14], 0x01
    W32(c.esp + 0x10u, c.esi);  // 0051B4C0 mov [esp+0x10], esi
    CallAt(c, 0x004642B0, 0x0051B4C9);  // 0051B4C4 call 0x004642B0
    c.ecx = c.eax;  // 0051B4C9 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B4D0);  // 0051B4CB call 0x00461230
    c.ecx = c.eax;  // 0051B4D0 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B4D7);  // 0051B4D2 call 0x0011DD20
    c.eax = R32(0x921DBCu);  // 0051B4D7 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 0051B4DC mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0051B4DF push ecx
    CallAt(c, 0x0011DB20, 0x0051B4E5);  // 0051B4E0 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051B4E5 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 0051B4EA pop esi
    if (ua == 0) {  // 0051B4EB jnz 0x0051B4F2
        c.eax = 0x922E94u;  // 0051B4ED mov eax, 0x922E94
    }
    Push(c, 0x66022405u);  // 0051B4F2 push 0x66022405
    c.ecx = c.eax + 0x14u;  // 0051B4F7 lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x0051B4FF);  // 0051B4FA call 0x0011D0D0
    c.edx = R32(0x8C875Cu);  // 0051B4FF mov edx, [0x008C875C]
    W32(c.eax, c.edx);  // 0051B505 mov [eax], edx
    c.eax = R32(0x921DBCu);  // 0051B507 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 0051B50C mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0051B50F push ecx
    CallAt(c, 0x0011DB20, 0x0051B515);  // 0051B510 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051B515 add esp, 0x04
    if (c.eax == 0) {  // 0051B51A jnz 0x0051B521
        c.eax = 0x922E94u;  // 0051B51C mov eax, 0x922E94
    }
    Push(c, 0x66022406u);  // 0051B521 push 0x66022406
    c.ecx = c.eax + 0x14u;  // 0051B526 lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x0051B52E);  // 0051B529 call 0x0011D0D0
    c.edx = R32(0x8C875Cu);  // 0051B52E mov edx, [0x008C875C]
    W32(c.eax, c.edx);  // 0051B534 mov [eax], edx
    c.eax = R32(0x921DBCu);  // 0051B536 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 0051B53B mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0051B53E push ecx
    CallAt(c, 0x0011DB20, 0x0051B544);  // 0051B53F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051B544 add esp, 0x04
    if (c.eax == 0) {  // 0051B549 jnz 0x0051B550
        c.eax = 0x922E94u;  // 0051B54B mov eax, 0x922E94
    }
    Push(c, 0x66022407u);  // 0051B550 push 0x66022407
    c.ecx = c.eax + 0x14u;  // 0051B555 lea ecx, [eax+0x14]
    CallAt(c, 0x0011D0D0, 0x0051B55D);  // 0051B558 call 0x0011D0D0
    c.edx = R32(0x8C875Cu);  // 0051B55D mov edx, [0x008C875C]
    W32(c.eax, c.edx);  // 0051B563 mov [eax], edx
    c.esp = c.esp + 0x8u;  // 0051B565 add esp, 0x08
    return Ret(c);  // 0051B568 ret
}

// BroLvl_kasspass_SetupConvoyStuartDronesFall (0051D6E0): a piece of FUN_0051cd30 (+0x990); the convoy Stuart drones set up with c_1stInffall; the texts c_1stInffall; calls ScriptString_FromText, BroLvl_kasserine_pass_SetupConvoyStuartDrones (the same code as BroLvl_kasspass_SetupConvoyStuartDronesFall, 0x0051D6C0, of KASSPASS)
void BroLvl_kasspass_SetupConvoyStuartDronesFall(X86Context& c) {
    Push(c, c.ecx);  // 0051D6E0 push ecx
    Push(c, c.ecx);  // 0051D6E1 push ecx
    c.ecx = c.esp;  // 0051D6E2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0051D6E4 mov [esp+0x04], esp
    Push(c, 0x801CB4u);  // 0051D6E8 push 0x801CB4
    CallAt(c, 0x0011EB50, 0x0051D6F2);  // 0051D6ED call 0x0011EB50
    CallAt(c, 0x00518580, 0x0051D6F7);  // 0051D6F2 call 0x00518580
    c.esp = c.esp + 0x8u;  // 0051D6F7 add esp, 0x08
    return Ret(c);  // 0051D6FA ret
}

// BroScr_SetHealthByDifficulty_KASSPASS_Tail (004FB0A0): a piece of BroScr_SetHealthByDifficulty_KASSPASS (+0x170); a random pick (0x92222C) and 0x922B94, then a thread import; calls Scr_AddThreadImport; the script interface's 0x92222C, 0x922B94 (the same code as BroScr_SetHealthByDifficulty_KASSPASS_Tail, 0x004FA7F0, of KASSPASS)
void BroScr_SetHealthByDifficulty_KASSPASS_Tail(X86Context& c) {
    Push(c, c.esi);  // 004FB0A0 push esi
    Push(c, 0x3E8u);  // 004FB0A1 push 0x3E8
    CallAt(c, R32(0x92222Cu), 0x004FB0AC);  // 004FB0A6 call [0x0092222C]
    c.esi = R32(c.esp + 0xCu);  // 004FB0AC mov esi, [esp+0x0C]
    c.eax = c.eax + 0x1F4u;  // 004FB0B0 add eax, 0x1F4
    Push(c, c.eax);  // 004FB0B5 push eax
    Push(c, c.esi);  // 004FB0B6 push esi
    CallAt(c, R32(0x922B94u), 0x004FB0BD);  // 004FB0B7 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 004FB0BD add esp, 0x08
    c.eax = c.esp;  // 004FB0C0 mov eax, esp
    Push(c, 0x14D0A0u);  // 004FB0C2 push 0x14D0A0
    Push(c, 0x0u);  // 004FB0C7 push 0x00
    Push(c, 0x0u);  // 004FB0C9 push 0x00
    Push(c, 0x0u);  // 004FB0CB push 0x00
    Push(c, 0x0u);  // 004FB0CD push 0x00
    W32(c.eax, c.esi);  // 004FB0CF mov [eax], esi
    CallAt(c, 0x0011A910, 0x004FB0D6);  // 004FB0D1 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004FB0D6 add esp, 0x18
    c.esi = Pop(c);  // 004FB0D9 pop esi
    return Ret(c);  // 004FB0DA ret
}

// BroLvl_kasspass_SetHealthThread (00507990): BroScr_SetHealthByDifficulty_KASSPASS, then a thread import; calls BroScr_SetHealthByDifficulty_KASSPASS, Scr_AddThreadImport (the same code as BroLvl_kasspass_SetHealthThread, 0x005078B0, of KASSPASS)
void BroLvl_kasspass_SetHealthThread(X86Context& c) {
    Push(c, c.esi);  // 00507990 push esi
    c.esi = R32(c.esp + 0x8u);  // 00507991 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 00507995 push ecx
    c.eax = c.esp;  // 00507996 mov eax, esp
    W32(c.eax, c.esi);  // 00507998 mov [eax], esi
    CallAt(c, 0x004FB240, 0x0050799F);  // 0050799A call 0x004FB240
    c.eax = c.esp;  // 0050799F mov eax, esp
    Push(c, 0x4FB3B0u);  // 005079A1 push 0x4FB3B0
    Push(c, 0x0u);  // 005079A6 push 0x00
    Push(c, 0x0u);  // 005079A8 push 0x00
    Push(c, 0x0u);  // 005079AA push 0x00
    Push(c, 0x0u);  // 005079AC push 0x00
    W32(c.eax, c.esi);  // 005079AE mov [eax], esi
    CallAt(c, 0x0011A910, 0x005079B5);  // 005079B0 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 005079B5 add esp, 0x14
    c.eax = c.esp;  // 005079B8 mov eax, esp
    Push(c, 0x4EDBB0u);  // 005079BA push 0x4EDBB0
    Push(c, 0x0u);  // 005079BF push 0x00
    Push(c, 0x0u);  // 005079C1 push 0x00
    Push(c, 0x0u);  // 005079C3 push 0x00
    Push(c, 0x0u);  // 005079C5 push 0x00
    W32(c.eax, c.esi);  // 005079C7 mov [eax], esi
    CallAt(c, 0x0011A910, 0x005079CE);  // 005079C9 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005079CE add esp, 0x18
    c.esi = Pop(c);  // 005079D1 pop esi
    return Ret(c);  // 005079D2 ret
}

// BroLvl_kasspass_Event3MgHideTrigger (00507A20): the event3_mg_hidetrigger entities read (Scr_GetArgStrings) and a thread started on each (0x922928, 0x92216C) (the same code as BroLvl_prologue_Event3MgHideTrigger, 0x0042D1A0, of PROLOGUE)
void BroLvl_kasspass_Event3MgHideTrigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00507A20 push 0xFFFFFFFF
    Push(c, 0x347809u);  // 00507A22 push 0x347809
    c.eax = R32(c.fs_base);  // 00507A27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00507A2D push eax
    W32(c.fs_base, c.esp);  // 00507A2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00507A35 sub esp, 0x10
    Push(c, c.ebx);  // 00507A38 push ebx
    c.ebx = 0u;  // 00507A39 xor ebx, ebx
    Push(c, c.esi);  // 00507A3B push esi
    W32(c.esp + 0xCu, c.ebx);  // 00507A3C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00507A40 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00507A44 mov [esp+0x14], ebx
    Push(c, 0x80132Cu);  // 00507A48 push 0x80132C
    c.ecx = c.esp + 0xCu;  // 00507A4D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 00507A51 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x00507A5A);  // 00507A55 call 0x0011EB50
    Push(c, c.ebx);  // 00507A5A push ebx
    c.ecx = c.esp + 0x10u;  // 00507A5B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00507A5F push ecx
    c.eax = 0xD786B4Cu;  // 00507A60 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00507A65 push eax
    c.edx = c.esp + 0x14u;  // 00507A66 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00507A6A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00507A6B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x00507A75);  // 00507A70 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00507A75 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00507A78 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00507A7C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00507A85);  // 00507A80 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00507A85 mov ecx, [esp+0x14]
    c.eax = 0u;  // 00507A89 xor eax, eax
    c.esi = 0u;  // 00507A8B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00507A8F setnle al
    if (c.eax == c.ebx) goto loc_00507B01;  // 00507A94 jz 0x00507B01
    Push(c, c.edi);  // 00507A96 push edi
loc_00507A97:
    if (c.esi < c.ecx) {  // 00507A99 jnb 0x00507AA4
        c.eax = R32(c.esp + 0x10u);  // 00507A9B mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 00507A9F lea eax, [eax+esi*4]
        goto loc_00507ABC;  // 00507AA2 jmp 0x00507ABC
    }
    c.eax = c.esi + 0x1u;  // 00507AA4 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00507AA7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00507AAA push ecx
    Push(c, c.eax);  // 00507AAB push eax
    c.ecx = c.esp + 0x18u;  // 00507AAC lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00507AB5);  // 00507AB0 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00507AB5 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00507AB9 lea eax, [edx+esi*4]
loc_00507ABC:
    c.edi = R32(c.eax);  // 00507ABC mov edi, [eax]
    Push(c, 0xCu);  // 00507ABE push 0x0C
    CallAt(c, R32(0x922928u), 0x00507AC6);  // 00507AC0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00507AC6 add esp, 0x04
    if (c.eax != c.ebx) {  // 00507ACB jz 0x00507ADF
        W32(c.eax, 0x7F5BA0u);  // 00507ACD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4FB760u);  // 00507AD3 mov dword ptr [eax+0x04], 0x4FB760
        W32(c.eax + 0x8u, c.edi);  // 00507ADA mov [eax+0x08], edi
        goto loc_00507AE1;  // 00507ADD jmp 0x00507AE1
    }
    c.eax = 0u;  // 00507ADF xor eax, eax
loc_00507AE1:
    Push(c, c.ebx);  // 00507AE1 push ebx
    Push(c, c.eax);  // 00507AE2 push eax
    Push(c, c.edi);  // 00507AE3 push edi
    Push(c, c.ebx);  // 00507AE4 push ebx
    Push(c, c.ebx);  // 00507AE5 push ebx
    Push(c, c.ebx);  // 00507AE6 push ebx
    CallAt(c, R32(0x92216Cu), 0x00507AED);  // 00507AE7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 00507AED mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00507AF1 add esp, 0x18
    c.esi = c.esi + 1u;  // 00507AF4 inc esi
    c.eax = 0u;  // 00507AF5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00507AF9 setl al
    if (c.eax != c.ebx) goto loc_00507A97;  // 00507AFE jnz 0x00507A97
    c.edi = Pop(c);  // 00507B00 pop edi
loc_00507B01:
    c.eax = R32(c.esp + 0xCu);  // 00507B01 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 00507B05 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00507B08 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00507B10 pop ebx
    if (ua != ub) {  // 00507B11 jz 0x00507B1C
        Push(c, c.eax);  // 00507B13 push eax
        CallAt(c, 0x002F5E10, 0x00507B19);  // 00507B14 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00507B19 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00507B1C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00507B20 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00507B27 add esp, 0x1C
    return Ret(c);  // 00507B2A ret
}

// BroLvl_kasspass_Event3MgHideTrigger_507B30 (00507B30): the event3_mg_hidetrigger entities read (Scr_GetArgStrings) and a thread started on each (0x922928, 0x92216C) (the same code as BroLvl_prologue_Event3MgHideTrigger, 0x0042D1A0, of PROLOGUE)
void BroLvl_kasspass_Event3MgHideTrigger_507B30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00507B30 push 0xFFFFFFFF
    Push(c, 0x347823u);  // 00507B32 push 0x347823
    c.eax = R32(c.fs_base);  // 00507B37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00507B3D push eax
    W32(c.fs_base, c.esp);  // 00507B3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00507B45 sub esp, 0x10
    Push(c, c.ebx);  // 00507B48 push ebx
    c.ebx = 0u;  // 00507B49 xor ebx, ebx
    Push(c, c.esi);  // 00507B4B push esi
    W32(c.esp + 0xCu, c.ebx);  // 00507B4C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00507B50 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00507B54 mov [esp+0x14], ebx
    Push(c, 0x801338u);  // 00507B58 push 0x801338
    c.ecx = c.esp + 0xCu;  // 00507B5D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 00507B61 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x00507B6A);  // 00507B65 call 0x0011EB50
    Push(c, c.ebx);  // 00507B6A push ebx
    c.ecx = c.esp + 0x10u;  // 00507B6B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00507B6F push ecx
    c.eax = 0xD786B4Cu;  // 00507B70 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00507B75 push eax
    c.edx = c.esp + 0x14u;  // 00507B76 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00507B7A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00507B7B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x00507B85);  // 00507B80 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00507B85 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00507B88 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00507B8C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00507B95);  // 00507B90 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00507B95 mov ecx, [esp+0x14]
    c.eax = 0u;  // 00507B99 xor eax, eax
    c.esi = 0u;  // 00507B9B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00507B9F setnle al
    if (c.eax == c.ebx) goto loc_00507C11;  // 00507BA4 jz 0x00507C11
    Push(c, c.edi);  // 00507BA6 push edi
loc_00507BA7:
    if (c.esi < c.ecx) {  // 00507BA9 jnb 0x00507BB4
        c.eax = R32(c.esp + 0x10u);  // 00507BAB mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 00507BAF lea eax, [eax+esi*4]
        goto loc_00507BCC;  // 00507BB2 jmp 0x00507BCC
    }
    c.eax = c.esi + 0x1u;  // 00507BB4 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00507BB7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00507BBA push ecx
    Push(c, c.eax);  // 00507BBB push eax
    c.ecx = c.esp + 0x18u;  // 00507BBC lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00507BC5);  // 00507BC0 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00507BC5 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00507BC9 lea eax, [edx+esi*4]
loc_00507BCC:
    c.edi = R32(c.eax);  // 00507BCC mov edi, [eax]
    Push(c, 0xCu);  // 00507BCE push 0x0C
    CallAt(c, R32(0x922928u), 0x00507BD6);  // 00507BD0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00507BD6 add esp, 0x04
    if (c.eax != c.ebx) {  // 00507BDB jz 0x00507BEF
        W32(c.eax, 0x7F5BA0u);  // 00507BDD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4FB7C0u);  // 00507BE3 mov dword ptr [eax+0x04], 0x4FB7C0
        W32(c.eax + 0x8u, c.edi);  // 00507BEA mov [eax+0x08], edi
        goto loc_00507BF1;  // 00507BED jmp 0x00507BF1
    }
    c.eax = 0u;  // 00507BEF xor eax, eax
loc_00507BF1:
    Push(c, c.ebx);  // 00507BF1 push ebx
    Push(c, c.eax);  // 00507BF2 push eax
    Push(c, c.edi);  // 00507BF3 push edi
    Push(c, c.ebx);  // 00507BF4 push ebx
    Push(c, c.ebx);  // 00507BF5 push ebx
    Push(c, c.ebx);  // 00507BF6 push ebx
    CallAt(c, R32(0x92216Cu), 0x00507BFD);  // 00507BF7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 00507BFD mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00507C01 add esp, 0x18
    c.esi = c.esi + 1u;  // 00507C04 inc esi
    c.eax = 0u;  // 00507C05 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00507C09 setl al
    if (c.eax != c.ebx) goto loc_00507BA7;  // 00507C0E jnz 0x00507BA7
    c.edi = Pop(c);  // 00507C10 pop edi
loc_00507C11:
    c.eax = R32(c.esp + 0xCu);  // 00507C11 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 00507C15 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00507C18 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00507C20 pop ebx
    if (ua != ub) {  // 00507C21 jz 0x00507C2C
        Push(c, c.eax);  // 00507C23 push eax
        CallAt(c, 0x002F5E10, 0x00507C29);  // 00507C24 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00507C29 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00507C2C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00507C30 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00507C37 add esp, 0x1C
    return Ret(c);  // 00507C3A ret
}

// BroLvl_kasspass_Event3MgHideTrigger_509320 (00509320): the event3_mg_hidetrigger entities read (Scr_GetArgStrings) and a thread started on each (0x922928, 0x92216C) (the same code as BroLvl_prologue_Event3MgHideTrigger, 0x0042D1A0, of PROLOGUE)
void BroLvl_kasspass_Event3MgHideTrigger_509320(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00509320 push 0xFFFFFFFF
    Push(c, 0x347967u);  // 00509322 push 0x347967
    c.eax = R32(c.fs_base);  // 00509327 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050932D push eax
    W32(c.fs_base, c.esp);  // 0050932E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00509335 sub esp, 0x10
    Push(c, c.ebx);  // 00509338 push ebx
    c.ebx = 0u;  // 00509339 xor ebx, ebx
    Push(c, c.esi);  // 0050933B push esi
    W32(c.esp + 0xCu, c.ebx);  // 0050933C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00509340 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00509344 mov [esp+0x14], ebx
    Push(c, 0x8013FCu);  // 00509348 push 0x8013FC
    c.ecx = c.esp + 0xCu;  // 0050934D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 00509351 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0050935A);  // 00509355 call 0x0011EB50
    Push(c, c.ebx);  // 0050935A push ebx
    c.ecx = c.esp + 0x10u;  // 0050935B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0050935F push ecx
    c.eax = 0xD786B4Cu;  // 00509360 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00509365 push eax
    c.edx = c.esp + 0x14u;  // 00509366 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0050936A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0050936B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x00509375);  // 00509370 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00509375 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00509378 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0050937C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00509385);  // 00509380 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00509385 mov ecx, [esp+0x14]
    c.eax = 0u;  // 00509389 xor eax, eax
    c.esi = 0u;  // 0050938B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0050938F setnle al
    if (c.eax == c.ebx) goto loc_00509401;  // 00509394 jz 0x00509401
    Push(c, c.edi);  // 00509396 push edi
loc_00509397:
    if (c.esi < c.ecx) {  // 00509399 jnb 0x005093A4
        c.eax = R32(c.esp + 0x10u);  // 0050939B mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 0050939F lea eax, [eax+esi*4]
        goto loc_005093BC;  // 005093A2 jmp 0x005093BC
    }
    c.eax = c.esi + 0x1u;  // 005093A4 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005093A7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005093AA push ecx
    Push(c, c.eax);  // 005093AB push eax
    c.ecx = c.esp + 0x18u;  // 005093AC lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x005093B5);  // 005093B0 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 005093B5 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 005093B9 lea eax, [edx+esi*4]
loc_005093BC:
    c.edi = R32(c.eax);  // 005093BC mov edi, [eax]
    Push(c, 0xCu);  // 005093BE push 0x0C
    CallAt(c, R32(0x922928u), 0x005093C6);  // 005093C0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005093C6 add esp, 0x04
    if (c.eax != c.ebx) {  // 005093CB jz 0x005093DF
        W32(c.eax, 0x7F5BA0u);  // 005093CD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4FF970u);  // 005093D3 mov dword ptr [eax+0x04], 0x4FF970
        W32(c.eax + 0x8u, c.edi);  // 005093DA mov [eax+0x08], edi
        goto loc_005093E1;  // 005093DD jmp 0x005093E1
    }
    c.eax = 0u;  // 005093DF xor eax, eax
loc_005093E1:
    Push(c, c.ebx);  // 005093E1 push ebx
    Push(c, c.eax);  // 005093E2 push eax
    Push(c, c.edi);  // 005093E3 push edi
    Push(c, c.ebx);  // 005093E4 push ebx
    Push(c, c.ebx);  // 005093E5 push ebx
    Push(c, c.ebx);  // 005093E6 push ebx
    CallAt(c, R32(0x92216Cu), 0x005093ED);  // 005093E7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 005093ED mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 005093F1 add esp, 0x18
    c.esi = c.esi + 1u;  // 005093F4 inc esi
    c.eax = 0u;  // 005093F5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005093F9 setl al
    if (c.eax != c.ebx) goto loc_00509397;  // 005093FE jnz 0x00509397
    c.edi = Pop(c);  // 00509400 pop edi
loc_00509401:
    c.eax = R32(c.esp + 0xCu);  // 00509401 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 00509405 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00509408 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00509410 pop ebx
    if (ua != ub) {  // 00509411 jz 0x0050941C
        Push(c, c.eax);  // 00509413 push eax
        CallAt(c, 0x002F5E10, 0x00509419);  // 00509414 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00509419 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0050941C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00509420 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00509427 add esp, 0x1C
    return Ret(c);  // 0050942A ret
}

// BroScr_SetHealthByDifficulty_KASSPASS (004FB240): the texts easy, medium, hard, gimp; calls ScriptString_FromRep, ScriptString_Equals, ScrVec_Call22B94, ScriptString_Release; the script interface's 0x9223CC, 0x922B94, 0x922928, 0x92216C; an SEH frame (the same code as BroScr_SetHealthByDifficulty_KASSPASS, 0x004FA680, of KASSPASS)
void BroScr_SetHealthByDifficulty_KASSPASS(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004FB240 push 0xFFFFFFFF
    Push(c, 0x346AB4u);  // 004FB242 push 0x346AB4
    c.eax = R32(c.fs_base);  // 004FB247 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FB24D push eax
    W32(c.fs_base, c.esp);  // 004FB24E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004FB255 sub esp, 0x08
    Push(c, c.esi);  // 004FB258 push esi
    Push(c, 0x0u);  // 004FB259 push 0x00
    c.ecx = c.esp + 0x8u;  // 004FB25B lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x004FB264);  // 004FB25F call 0x0011D5D0
    c.eax = c.esp + 0x4u;  // 004FB264 lea eax, [esp+0x04]
    Push(c, c.eax);  // 004FB268 push eax
    W32(c.esp + 0x18u, 0x0u);  // 004FB269 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9223CCu), 0x004FB277);  // 004FB271 call [0x009223CC]
    c.ecx = c.esp + 0x8u;  // 004FB277 lea ecx, [esp+0x08]
    Push(c, 0x82B244u);  // 004FB27B push 0x82B244
    Push(c, c.ecx);  // 004FB280 push ecx
    CallAt(c, 0x0011D7C0, 0x004FB286);  // 004FB281 call 0x0011D7C0
    c.esi = R32(c.esp + 0x28u);  // 004FB286 mov esi, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 004FB28A add esp, 0x0C
    if ((c.eax & 0xFF) != 0) {  // 004FB28F jz 0x004FB2A5
        Push(c, 0x1964u);  // 004FB291 push 0x1964
        Push(c, c.esi);  // 004FB296 push esi
        CallAt(c, R32(0x922B94u), 0x004FB29D);  // 004FB297 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 004FB29D add esp, 0x08
        goto loc_004FB358;  // 004FB2A0 jmp 0x004FB358
    }
    c.edx = c.esp + 0x4u;  // 004FB2A5 lea edx, [esp+0x04]
    Push(c, 0x82B23Cu);  // 004FB2A9 push 0x82B23C
    Push(c, c.edx);  // 004FB2AE push edx
    CallAt(c, 0x0011D7C0, 0x004FB2B4);  // 004FB2AF call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004FB2B4 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004FB2B9 jz 0x004FB2CF
        Push(c, 0x157Cu);  // 004FB2BB push 0x157C
        Push(c, c.esi);  // 004FB2C0 push esi
        CallAt(c, R32(0x922B94u), 0x004FB2C7);  // 004FB2C1 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 004FB2C7 add esp, 0x08
        goto loc_004FB358;  // 004FB2CA jmp 0x004FB358
    }
    c.eax = c.esp + 0x4u;  // 004FB2CF lea eax, [esp+0x04]
    Push(c, 0x82B234u);  // 004FB2D3 push 0x82B234
    Push(c, c.eax);  // 004FB2D8 push eax
    CallAt(c, 0x0011D7C0, 0x004FB2DE);  // 004FB2D9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004FB2DE add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004FB2E3 jz 0x004FB2F6
        Push(c, 0x1388u);  // 004FB2E5 push 0x1388
        Push(c, c.esi);  // 004FB2EA push esi
        CallAt(c, R32(0x922B94u), 0x004FB2F1);  // 004FB2EB call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 004FB2F1 add esp, 0x08
        goto loc_004FB358;  // 004FB2F4 jmp 0x004FB358
    }
    c.ecx = c.esp + 0x4u;  // 004FB2F6 lea ecx, [esp+0x04]
    Push(c, 0x832594u);  // 004FB2FA push 0x832594
    Push(c, c.ecx);  // 004FB2FF push ecx
    CallAt(c, 0x0011D7C0, 0x004FB305);  // 004FB300 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004FB305 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004FB30A jz 0x004FB31D
        Push(c, 0xDACu);  // 004FB30C push 0xDAC
        Push(c, c.esi);  // 004FB311 push esi
        CallAt(c, R32(0x922B94u), 0x004FB318);  // 004FB312 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 004FB318 add esp, 0x08
        goto loc_004FB358;  // 004FB31B jmp 0x004FB358
    }
    c.edx = c.esp + 0x4u;  // 004FB31D lea edx, [esp+0x04]
    Push(c, 0x8007A0u);  // 004FB321 push 0x8007A0
    Push(c, c.edx);  // 004FB326 push edx
    CallAt(c, 0x0011D7C0, 0x004FB32C);  // 004FB327 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004FB32C add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004FB331 jz 0x004FB342
        c.eax = c.esp + 0x8u;  // 004FB333 lea eax, [esp+0x08]
        W32(c.esp + 0x8u, 0x1D4Cu);  // 004FB337 mov dword ptr [esp+0x08], 0x1D4C
        Push(c, c.eax);  // 004FB33F push eax
        goto loc_004FB34F;  // 004FB340 jmp 0x004FB34F
    }
    c.ecx = c.esp + 0x8u;  // 004FB342 lea ecx, [esp+0x08]
    W32(c.esp + 0x8u, 0x1388u);  // 004FB346 mov dword ptr [esp+0x08], 0x1388
    Push(c, c.ecx);  // 004FB34E push ecx
loc_004FB34F:
    c.ecx = c.esp + 0x20u;  // 004FB34F lea ecx, [esp+0x20]
    CallAt(c, 0x00119F80, 0x004FB358);  // 004FB353 call 0x00119F80
loc_004FB358:
    Push(c, 0xCu);  // 004FB358 push 0x0C
    CallAt(c, R32(0x922928u), 0x004FB360);  // 004FB35A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004FB360 add esp, 0x04
    if (c.eax != 0) {  // 004FB365 jz 0x004FB379
        W32(c.eax, 0x7F5BA0u);  // 004FB367 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x14D0A0u);  // 004FB36D mov dword ptr [eax+0x04], 0x14D0A0
        W32(c.eax + 0x8u, c.esi);  // 004FB374 mov [eax+0x08], esi
        goto loc_004FB37B;  // 004FB377 jmp 0x004FB37B
    }
    c.eax = 0u;  // 004FB379 xor eax, eax
loc_004FB37B:
    Push(c, 0x0u);  // 004FB37B push 0x00
    Push(c, c.eax);  // 004FB37D push eax
    Push(c, c.esi);  // 004FB37E push esi
    Push(c, 0x0u);  // 004FB37F push 0x00
    Push(c, 0x0u);  // 004FB381 push 0x00
    Push(c, 0x0u);  // 004FB383 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FB38B);  // 004FB385 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004FB38B add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 004FB38E lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004FB392 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FB39F);  // 004FB39A call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004FB39F mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 004FB3A3 pop esi
    W32(c.fs_base, c.ecx);  // 004FB3A4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004FB3AB add esp, 0x14
    return Ret(c);  // 004FB3AE ret
}

// BroLvl_kasspass_FriendlyChainTriggersOff (004FBD70): the trigger_friendlychain triggers read and turned off; the texts trigger_friendlychain; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, BroScr_TriggerOff, Scr_Free; a loop; an SEH frame (the same code as BroLvl_kasspass_FriendlyChainTriggersOff, 0x004FBC80, of KASSPASS)
void BroLvl_kasspass_FriendlyChainTriggersOff(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004FBD70 push 0xFFFFFFFF
    Push(c, 0x346B48u);  // 004FBD72 push 0x346B48
    c.eax = R32(c.fs_base);  // 004FBD77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FBD7D push eax
    W32(c.fs_base, c.esp);  // 004FBD7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004FBD85 sub esp, 0x14
    Push(c, c.ebx);  // 004FBD88 push ebx
    c.ebx = 0u;  // 004FBD89 xor ebx, ebx
    Push(c, c.esi);  // 004FBD8B push esi
    W32(c.esp + 0x10u, c.ebx);  // 004FBD8C mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004FBD90 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 004FBD94 mov [esp+0x18], ebx
    Push(c, 0x839E3Cu);  // 004FBD98 push 0x839E3C
    c.ecx = c.esp + 0xCu;  // 004FBD9D lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 004FBDA1 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x004FBDAA);  // 004FBDA5 call 0x0011EB50
    Push(c, c.ebx);  // 004FBDAA push ebx
    c.ecx = c.esp + 0x14u;  // 004FBDAB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004FBDAF push ecx
    c.eax = 0xA106E9BDu;  // 004FBDB0 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 004FBDB5 push eax
    c.edx = c.esp + 0x14u;  // 004FBDB6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004FBDBA push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004FBDBB mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x004FBDC5);  // 004FBDC0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004FBDC5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004FBDC8 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 004FBDCC mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x004FBDD5);  // 004FBDD0 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 004FBDD5 mov ecx, [esp+0x18]
    c.eax = 0u;  // 004FBDD9 xor eax, eax
    c.esi = 0u;  // 004FBDDB xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004FBDDF setnle al
    if (c.eax == c.ebx) goto loc_004FBE2E;  // 004FBDE4 jz 0x004FBE2E
loc_004FBDE6:
    if (c.esi < c.ecx) {  // 004FBDE8 jnb 0x004FBDF3
        c.eax = R32(c.esp + 0x10u);  // 004FBDEA mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 004FBDEE lea eax, [eax+esi*4]
        goto loc_004FBE0B;  // 004FBDF1 jmp 0x004FBE0B
    }
    c.eax = c.esi + 0x1u;  // 004FBDF3 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004FBDF6 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004FBDF9 push ecx
    Push(c, c.eax);  // 004FBDFA push eax
    c.ecx = c.esp + 0x18u;  // 004FBDFB lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x004FBE04);  // 004FBDFF call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 004FBE04 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 004FBE08 lea eax, [edx+esi*4]
loc_004FBE0B:
    c.eax = R32(c.eax);  // 004FBE0B mov eax, [eax]
    Push(c, c.ecx);  // 004FBE0D push ecx
    c.ecx = c.esp;  // 004FBE0E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004FBE10 mov [esp+0x10], esp
    W32(c.ecx, c.eax);  // 004FBE14 mov [ecx], eax
    CallAt(c, 0x0019B940, 0x004FBE1B);  // 004FBE16 call 0x0019B940
    c.ecx = R32(c.esp + 0x1Cu);  // 004FBE1B mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004FBE1F add esp, 0x04
    c.esi = c.esi + 1u;  // 004FBE22 inc esi
    c.eax = 0u;  // 004FBE23 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004FBE27 setl al
    if (c.eax != c.ebx) goto loc_004FBDE6;  // 004FBE2C jnz 0x004FBDE6
loc_004FBE2E:
    c.eax = R32(c.esp + 0x10u);  // 004FBE2E mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004FBE34 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 004FBE3C jz 0x004FBE47
        Push(c, c.eax);  // 004FBE3E push eax
        CallAt(c, 0x002F5E10, 0x004FBE44);  // 004FBE3F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FBE44 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 004FBE47 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 004FBE4B pop esi
    W32(c.fs_base, c.ecx);  // 004FBE4C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FBE53 pop ebx
    c.esp = c.esp + 0x20u;  // 004FBE54 add esp, 0x20
    return Ret(c);  // 004FBE57 ret
}

// BroLvl_kasspass_Event1WalkingDrones (004FF110): the walking drones event1_drones_walking / event1_drones3 started on a thread; the texts event1_drones_walking, event1_drones3; calls ScriptString_FromText, Scr_StartThread_ent_str_str_PROLOGUE, ScriptString_Release; an SEH frame (the same code as BroLvl_kasspass_Event1WalkingDrones, 0x004FE650, of KASSPASS)
void BroLvl_kasspass_Event1WalkingDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004FF110 push 0xFFFFFFFF
    Push(c, 0x346FF8u);  // 004FF112 push 0x346FF8
    c.eax = R32(c.fs_base);  // 004FF117 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FF11D push eax
    W32(c.fs_base, c.esp);  // 004FF11E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004FF125 sub esp, 0x18
    Push(c, c.ebp);  // 004FF128 push ebp
    c.ebp = 0u;  // 004FF129 xor ebp, ebp
    Push(c, c.esi);  // 004FF12B push esi
    Push(c, c.edi);  // 004FF12C push edi
    W32(c.esp + 0x18u, c.ebp);  // 004FF12D mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 004FF131 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 004FF135 mov [esp+0x20], ebp
    c.edi = R32(0x921DBCu);  // 004FF139 mov edi, [0x00921DBC]
    ua = c.edi; ub = c.ebp;
    W32(c.esp + 0x2Cu, c.ebp);  // 004FF141 mov [esp+0x2C], ebp
    if (ua != ub) {  // 004FF145 jz 0x004FF14C
        c.edi = c.edi + 0x4u;  // 004FF147 add edi, 0x04
        goto loc_004FF14E;  // 004FF14A jmp 0x004FF14E
    }
    c.edi = 0u;  // 004FF14C xor edi, edi
loc_004FF14E:
    Push(c, 0x800B38u);  // 004FF14E push 0x800B38
    c.ecx = c.esp + 0x14u;  // 004FF153 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004FF15C);  // 004FF157 call 0x0011EB50
    c.esi = c.eax;  // 004FF15C mov esi, eax
    Push(c, 0x7F754Cu);  // 004FF15E push 0x7F754C
    c.ecx = c.esp + 0x10u;  // 004FF163 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004FF167 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011EB50, 0x004FF171);  // 004FF16C call 0x0011EB50
    Push(c, c.esi);  // 004FF171 push esi
    Push(c, c.eax);  // 004FF172 push eax
    Push(c, c.ecx);  // 004FF173 push ecx
    c.ecx = R32(c.edi);  // 004FF174 mov ecx, [edi]
    c.eax = c.esp;  // 004FF176 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004FF178 mov [esp+0x20], esp
    Push(c, 0x4FB600u);  // 004FF17C push 0x4FB600
    Push(c, c.ebp);  // 004FF181 push ebp
    Push(c, c.ebp);  // 004FF182 push ebp
    Push(c, c.ebp);  // 004FF183 push ebp
    Push(c, c.ebp);  // 004FF184 push ebp
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 004FF185 mov byte ptr [esp+0x4C], 0x02
    W32(c.eax, c.ecx);  // 004FF18A mov [eax], ecx
    CallAt(c, 0x0045AFF0, 0x004FF191);  // 004FF18C call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 004FF191 add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 004FF194 lea ecx, [esp+0x0C]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 004FF198 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x004FF1A2);  // 004FF19D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004FF1A2 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 004FF1A6 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x004FF1B0);  // 004FF1AB call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 004FF1B0 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 004FF1B4 pop edi
    c.esi = Pop(c);  // 004FF1B5 pop esi
    W32(c.fs_base, c.ecx);  // 004FF1B6 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 004FF1BD pop ebp
    c.esp = c.esp + 0x24u;  // 004FF1BE add esp, 0x24
    return Ret(c);  // 004FF1C1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004ED030) { decomp::LevelScript_kasspass_AnimHandles_oran_halftrack_gunner(ctx); }
DECOMP_FUNC(004ED0A0) { decomp::LevelScript_kasspass_AnimHandles_oran_halftrack_gunner_4ED0A0(ctx); }
DECOMP_FUNC(004ED110) { decomp::LevelScript_kasserine_pass_AnimHandles_kasspass_walk_drones(ctx); }
DECOMP_FUNC(004ED1D0) { decomp::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_KASSPASS(ctx); }
DECOMP_FUNC(004ED7B0) { decomp::BroLvl_kasspass_AnimCallByNames(ctx); }
DECOMP_FUNC(004EDB90) { decomp::BroLvl_kasspass_SetGoalAndCall9228D4(ctx); }
DECOMP_FUNC(004EF850) { decomp::BroLvl_kasspass_Event3TankwaitFlak2_Notify(ctx); }
DECOMP_FUNC(004F0F90) { decomp::BroLvl_kasspass_Event3TankwaitFlak2_Notify_4F0F90(ctx); }
DECOMP_FUNC(004F2500) { decomp::BroLvl_kasspass_Event3TankwaitFlak2_Notify_4F2500(ctx); }
DECOMP_FUNC(0052FE28) { decomp::AllocAndConstruct_Catch_KASSPASS(ctx); }
DECOMP_FUNC(0052B580) { decomp::LevelScript_kasspass_ModuleEntry(ctx); }
DECOMP_FUNC(0052D838) { decomp::AllocAndConstruct_Catch_KASSPASS_52D838(ctx); }
DECOMP_FUNC(0052DB90) { decomp::HashMap_Find_KASSPASS(ctx); }
DECOMP_FUNC(0052DBCD) { decomp::HashMap_Find_KASSPASS_Loop(ctx); }
DECOMP_FUNC(0052DE5E) { decomp::std_list_BuyNodeKeyArray_Catch_KASSPASS(ctx); }
DECOMP_FUNC(0052DF3E) { decomp::std_list_BuyNodeKeyArray_Catch_KASSPASS_52DF3E(ctx); }
DECOMP_FUNC(0052E0E0) { decomp::std_vector_InsertN4_KASSPASS(ctx); }
DECOMP_FUNC(0052E251) { decomp::std_vector_InsertN4_Catch_KASSPASS(ctx); }
DECOMP_FUNC(0052E25D) { decomp::std_vector_InsertN4_KASSPASS_InPlace(ctx); }
DECOMP_FUNC(0052E3D0) { decomp::std_vector_InsertN4_KASSPASS_52E3D0(ctx); }
DECOMP_FUNC(0052E541) { decomp::std_vector_InsertN4_Catch_KASSPASS_52E541(ctx); }
DECOMP_FUNC(0052E54D) { decomp::std_vector_InsertN4_KASSPASS_InPlace_52E54D(ctx); }
DECOMP_FUNC(0052E8C9) { decomp::std_vector_ConstructN4_Catch_KASSPASS(ctx); }
DECOMP_FUNC(0052E949) { decomp::std_vector_ConstructN4_Catch_KASSPASS_52E949(ctx); }
DECOMP_FUNC(0052E960) { decomp::std_list_InsertRange_KASSPASS_52E960(ctx); }
DECOMP_FUNC(0052E9C5) { decomp::std_list_InsertRange_Catch_KASSPASS(ctx); }
DECOMP_FUNC(0052EA10) { decomp::std_list_InsertRange_KASSPASS_52EA10(ctx); }
DECOMP_FUNC(0052EA75) { decomp::std_list_InsertRange_Catch_KASSPASS_52EA75(ctx); }
DECOMP_FUNC(0052EBB0) { decomp::HashMap_CopyFrom_KASSPASS(ctx); }
DECOMP_FUNC(0052EC7C) { decomp::HashMap_CopyFrom_Catch_KASSPASS(ctx); }
DECOMP_FUNC(0052EDC0) { decomp::HashMap_CopyFrom_KASSPASS_52EDC0(ctx); }
DECOMP_FUNC(0052EE8C) { decomp::HashMap_CopyFrom_Catch_KASSPASS_52EE8C(ctx); }
DECOMP_FUNC(0052F190) { decomp::HashMap_Insert_KASSPASS(ctx); }
DECOMP_FUNC(0050CFB0) { decomp::Scr_StartThread_ent_KASSPASS_2(ctx); }
DECOMP_FUNC(00510190) { decomp::BroScr_SetWheelSmokeFxCall_KASSPASS(ctx); }
DECOMP_FUNC(00510200) { decomp::BroScr_SetWheelSmokeFxCall_KASSPASS_510200(ctx); }
DECOMP_FUNC(00520440) { decomp::BroLvl_kasspass_ThreadImport520440(ctx); }
DECOMP_FUNC(0051B210) { decomp::BroLvl_kasserine_pass_SetupJeepDrones_1_KASSPASS(ctx); }
DECOMP_FUNC(0051B3C0) { decomp::BroLvl_kasserine_pass_SetupJeepDrones_1_KASSPASS_51B3C0(ctx); }
DECOMP_FUNC(0051D6E0) { decomp::BroLvl_kasspass_SetupConvoyStuartDronesFall(ctx); }
DECOMP_FUNC(004FB0A0) { decomp::BroScr_SetHealthByDifficulty_KASSPASS_Tail(ctx); }
DECOMP_FUNC(00507990) { decomp::BroLvl_kasspass_SetHealthThread(ctx); }
DECOMP_FUNC(00507A20) { decomp::BroLvl_kasspass_Event3MgHideTrigger(ctx); }
DECOMP_FUNC(00507B30) { decomp::BroLvl_kasspass_Event3MgHideTrigger_507B30(ctx); }
DECOMP_FUNC(00509320) { decomp::BroLvl_kasspass_Event3MgHideTrigger_509320(ctx); }
DECOMP_FUNC(004FB240) { decomp::BroScr_SetHealthByDifficulty_KASSPASS(ctx); }
DECOMP_FUNC(004FBD70) { decomp::BroLvl_kasspass_FriendlyChainTriggersOff(ctx); }
DECOMP_FUNC(004FF110) { decomp::BroLvl_kasspass_Event1WalkingDrones(ctx); }
