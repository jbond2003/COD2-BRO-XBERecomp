// script / GELA mission section, agent 1 round 84: gela level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// BroLvl_gela_Event9RangerPatrol_WaitLoop_5F4780 (005F4780): the texts ent_evnt09_ranger_patrol, gela_zone18, event9_deleny, ranger_talker, c_1stInfafr_Lod1_01, GEL_E09L02_LEA_YouGuysFro, GEL_E09L03_HAW_NoFox, GEL_E09L04_LEA_TheresALtD, targetname, node_evnt09_ranger_report, node_evnt09_ranger_defend, goal; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrField_h0c4d3fa0_IsDefined, ScrField_h0c4d3fa0, ScriptString_Equals, ScriptString_Copy, Scr_Wait, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitFrames, ScrArray_AppendEntityList, DynArray_ReserveInt0_PROLOGUE, PtrVector_Assign_PROLOGUE_45C270, Scr_WaitTill, ScrWait_NotifyName, Scr_Free; the script interface's 0x922494, 0x922520, 0x922DF4, 0x922D4C, 0x9223A0, 0x92255C, 0x922928, 0x92216C, 0x922C44, 0x922548, 0x922B20, 0x922524, 0x922268, 0x92220C, 0x9221A4, 0x922210, 0x922688, 0x922540; a loop; an SEH frame
void BroLvl_gela_Event9RangerPatrol_WaitLoop_5F4780(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005F4780 push 0xFFFFFFFF
    Push(c, 0x352536u);  // 005F4782 push 0x352536
    c.eax = R32(c.fs_base);  // 005F4787 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F478D push eax
    W32(c.fs_base, c.esp);  // 005F478E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 005F4795 sub esp, 0x6C
    Push(c, c.ebx);  // 005F4798 push ebx
    Push(c, c.ebp);  // 005F4799 push ebp
    Push(c, c.esi);  // 005F479A push esi
    c.esi = 0u;  // 005F479B xor esi, esi
    Push(c, c.edi);  // 005F479D push edi
    W32(c.esp + 0x40u, c.esi);  // 005F479E mov [esp+0x40], esi
    W32(c.esp + 0x44u, c.esi);  // 005F47A2 mov [esp+0x44], esi
    W32(c.esp + 0x48u, c.esi);  // 005F47A6 mov [esp+0x48], esi
    W32(c.esp + 0x84u, c.esi);  // 005F47AA mov [esp+0x84], esi
    W32(c.esp + 0x34u, c.esi);  // 005F47B1 mov [esp+0x34], esi
    W32(c.esp + 0x38u, c.esi);  // 005F47B5 mov [esp+0x38], esi
    W32(c.esp + 0x3Cu, c.esi);  // 005F47B9 mov [esp+0x3C], esi
    Push(c, 0x80D400u);  // 005F47BD push 0x80D400
    c.ecx = c.esp + 0x18u;  // 005F47C2 lea ecx, [esp+0x18]
    W8(c.esp + 0x88u, uint8_t(0x1u));  // 005F47C6 mov byte ptr [esp+0x88], 0x01
    CallAt(c, 0x0011EB50, 0x005F47D3);  // 005F47CE call 0x0011EB50
    Push(c, c.esi);  // 005F47D3 push esi
    c.ecx = c.esp + 0x44u;  // 005F47D4 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 005F47D8 push ecx
    c.eax = 0x2D36ED4Eu;  // 005F47D9 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005F47DE push eax
    c.edx = c.esp + 0x20u;  // 005F47DF lea edx, [esp+0x20]
    Push(c, c.edx);  // 005F47E3 push edx
    W8(c.esp + 0x94u, uint8_t(0x2u));  // 005F47E4 mov byte ptr [esp+0x94], 0x02
    CallAt(c, 0x0011F5D0, 0x005F47F1);  // 005F47EC call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005F47F1 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005F47F4 lea ecx, [esp+0x14]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 005F47F8 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x005F4805);  // 005F4800 call 0x0011D640
    Push(c, 0x8091D0u);  // 005F4805 push 0x8091D0
    c.ecx = c.esp + 0x18u;  // 005F480A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F4813);  // 005F480E call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 005F4813 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005F4817 push eax
    W8(c.esp + 0x88u, uint8_t(0x3u));  // 005F4818 mov byte ptr [esp+0x88], 0x03
    CallAt(c, R32(0x922494u), 0x005F4826);  // 005F4820 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 005F4826 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 005F4829 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 005F482D mov [esp+0x1C], eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 005F4831 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x005F483E);  // 005F4839 call 0x0011D640
    c.eax = R32(c.esp + 0x48u);  // 005F483E mov eax, [esp+0x48]
    c.ecx = 0u;  // 005F4842 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 005F4846 setnle cl
    if (c.ecx == c.esi) goto loc_005F4B59;  // 005F484B jz 0x005F4B59
    c.edi = 0u;  // 005F4851 xor edi, edi
    c.esi = 0x1u;  // 005F4853 mov esi, 0x01
loc_005F4858:
    c.ebx = c.esi - 0x1u;  // 005F4858 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 005F485D jnb 0x005F4868
        c.ecx = R32(c.esp + 0x40u);  // 005F485F mov ecx, [esp+0x40]
        c.eax = c.edi + c.ecx * 1;  // 005F4863 lea eax, [edi+ecx*1]
        goto loc_005F487C;  // 005F4866 jmp 0x005F487C
    }
    c.edx = c.esi + 0x3u;  // 005F4868 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F486B push edx
    Push(c, c.esi);  // 005F486C push esi
    c.ecx = c.esp + 0x48u;  // 005F486D lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x005F4876);  // 005F4871 call 0x00015A90
    c.eax = R32(c.esp + 0x40u);  // 005F4876 mov eax, [esp+0x40]
    c.eax = c.eax + c.edi;  // 005F487A add eax, edi
loc_005F487C:
    c.eax = R32(c.eax);  // 005F487C mov eax, [eax]
    Push(c, 0x0u);  // 005F487E push 0x00
    Push(c, c.eax);  // 005F4880 push eax
    CallAt(c, R32(0x922520u), 0x005F4887);  // 005F4881 call [0x00922520]
    c.ebp = c.eax;  // 005F4887 mov ebp, eax
    c.eax = R32(c.esp + 0x44u);  // 005F4889 mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 005F488D add esp, 0x08
    if (c.ebx < c.eax) {  // 005F4892 jnb 0x005F489D
        c.ecx = R32(c.esp + 0x34u);  // 005F4894 mov ecx, [esp+0x34]
        c.eax = c.edi + c.ecx * 1;  // 005F4898 lea eax, [edi+ecx*1]
        goto loc_005F48B1;  // 005F489B jmp 0x005F48B1
    }
    c.edx = c.esi + 0x3u;  // 005F489D lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F48A0 push edx
    Push(c, c.esi);  // 005F48A1 push esi
    c.ecx = c.esp + 0x3Cu;  // 005F48A2 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F48AB);  // 005F48A6 call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 005F48AB mov eax, [esp+0x34]
    c.eax = c.eax + c.edi;  // 005F48AF add eax, edi
loc_005F48B1:
    W32(c.eax, c.ebp);  // 005F48B1 mov [eax], ebp
    if (c.ebx < R32(c.esp + 0x3Cu)) {  // 005F48B7 jnb 0x005F48C2
        c.ecx = R32(c.esp + 0x34u);  // 005F48B9 mov ecx, [esp+0x34]
        c.eax = c.edi + c.ecx * 1;  // 005F48BD lea eax, [edi+ecx*1]
        goto loc_005F48D6;  // 005F48C0 jmp 0x005F48D6
    }
    c.edx = c.esi + 0x3u;  // 005F48C2 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F48C5 push edx
    Push(c, c.esi);  // 005F48C6 push esi
    c.ecx = c.esp + 0x3Cu;  // 005F48C7 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F48D0);  // 005F48CB call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 005F48D0 mov eax, [esp+0x34]
    c.eax = c.eax + c.edi;  // 005F48D4 add eax, edi
loc_005F48D6:
    c.ecx = R32(c.eax);  // 005F48D6 mov ecx, [eax]
    Push(c, 0x41200000u);  // 005F48D8 push 0x41200000
    Push(c, c.ecx);  // 005F48DD push ecx
    CallAt(c, R32(0x922DF4u), 0x005F48E4);  // 005F48DE call [0x00922DF4]
    c.eax = R32(c.esp + 0x44u);  // 005F48E4 mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 005F48E8 add esp, 0x08
    if (c.ebx < c.eax) {  // 005F48ED jnb 0x005F48F8
        c.edx = R32(c.esp + 0x34u);  // 005F48EF mov edx, [esp+0x34]
        c.eax = c.edi + c.edx * 1;  // 005F48F3 lea eax, [edi+edx*1]
        goto loc_005F490D;  // 005F48F6 jmp 0x005F490D
    }
    c.eax = c.esi + 0x3u;  // 005F48F8 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005F48FB push eax
    Push(c, c.esi);  // 005F48FC push esi
    c.ecx = c.esp + 0x3Cu;  // 005F48FD lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F4906);  // 005F4901 call 0x00015A90
    c.ecx = R32(c.esp + 0x34u);  // 005F4906 mov ecx, [esp+0x34]
    c.eax = c.edi + c.ecx * 1;  // 005F490A lea eax, [edi+ecx*1]
loc_005F490D:
    c.edx = R32(c.eax);  // 005F490D mov edx, [eax]
    Push(c, 0x1u);  // 005F490F push 0x01
    Push(c, c.edx);  // 005F4911 push edx
    CallAt(c, R32(0x922D4Cu), 0x005F4918);  // 005F4912 call [0x00922D4C]
    c.eax = R32(c.esp + 0x44u);  // 005F4918 mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 005F491C add esp, 0x08
    if (c.ebx < c.eax) {  // 005F4921 jnb 0x005F492B
        c.eax = R32(c.esp + 0x34u);  // 005F4923 mov eax, [esp+0x34]
        c.eax = c.eax + c.edi;  // 005F4927 add eax, edi
        goto loc_005F4940;  // 005F4929 jmp 0x005F4940
    }
    c.ecx = c.esi + 0x3u;  // 005F492B lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005F492E push ecx
    Push(c, c.esi);  // 005F492F push esi
    c.ecx = c.esp + 0x3Cu;  // 005F4930 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F4939);  // 005F4934 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 005F4939 mov edx, [esp+0x34]
    c.eax = c.edi + c.edx * 1;  // 005F493D lea eax, [edi+edx*1]
loc_005F4940:
    c.eax = R32(c.eax);  // 005F4940 mov eax, [eax]
    Push(c, 0x0u);  // 005F4942 push 0x00
    Push(c, 0x1u);  // 005F4944 push 0x01
    Push(c, 0x1u);  // 005F4946 push 0x01
    Push(c, c.eax);  // 005F4948 push eax
    CallAt(c, R32(0x9223A0u), 0x005F494F);  // 005F4949 call [0x009223A0]
    c.eax = R32(c.esp + 0x4Cu);  // 005F494F mov eax, [esp+0x4C]
    c.esp = c.esp + 0x10u;  // 005F4953 add esp, 0x10
    if (c.ebx < c.eax) {  // 005F4958 jnb 0x005F4962
        c.eax = R32(c.esp + 0x34u);  // 005F495A mov eax, [esp+0x34]
        c.eax = c.eax + c.edi;  // 005F495E add eax, edi
        goto loc_005F4977;  // 005F4960 jmp 0x005F4977
    }
    c.ecx = c.esi + 0x3u;  // 005F4962 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005F4965 push ecx
    Push(c, c.esi);  // 005F4966 push esi
    c.ecx = c.esp + 0x3Cu;  // 005F4967 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F4970);  // 005F496B call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 005F4970 mov edx, [esp+0x34]
    c.eax = c.edi + c.edx * 1;  // 005F4974 lea eax, [edi+edx*1]
loc_005F4977:
    c.eax = R32(c.eax);  // 005F4977 mov eax, [eax]
    Push(c, 0x0u);  // 005F4979 push 0x00
    Push(c, c.eax);  // 005F497B push eax
    CallAt(c, R32(0x92255Cu), 0x005F4982);  // 005F497C call [0x0092255C]
    c.eax = R32(c.esp + 0x44u);  // 005F4982 mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 005F4986 add esp, 0x08
    if (c.ebx < c.eax) {  // 005F498B jnb 0x005F4995
        c.eax = R32(c.esp + 0x34u);  // 005F498D mov eax, [esp+0x34]
        c.eax = c.eax + c.edi;  // 005F4991 add eax, edi
        goto loc_005F49AA;  // 005F4993 jmp 0x005F49AA
    }
    c.ecx = c.esi + 0x3u;  // 005F4995 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005F4998 push ecx
    Push(c, c.esi);  // 005F4999 push esi
    c.ecx = c.esp + 0x3Cu;  // 005F499A lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F49A3);  // 005F499E call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 005F49A3 mov edx, [esp+0x34]
    c.eax = c.edi + c.edx * 1;  // 005F49A7 lea eax, [edi+edx*1]
loc_005F49AA:
    c.ebp = R32(c.eax);  // 005F49AA mov ebp, [eax]
    Push(c, 0xCu);  // 005F49AC push 0x0C
    CallAt(c, R32(0x922928u), 0x005F49B4);  // 005F49AE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F49B4 add esp, 0x04
    if (c.eax != 0) {  // 005F49B9 jz 0x005F49CD
        W32(c.eax, 0x7F5BA0u);  // 005F49BB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005F49C1 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.ebp);  // 005F49C8 mov [eax+0x08], ebp
        goto loc_005F49CF;  // 005F49CB jmp 0x005F49CF
    }
    c.eax = 0u;  // 005F49CD xor eax, eax
loc_005F49CF:
    Push(c, 0x0u);  // 005F49CF push 0x00
    Push(c, c.eax);  // 005F49D1 push eax
    Push(c, c.ebp);  // 005F49D2 push ebp
    Push(c, 0x0u);  // 005F49D3 push 0x00
    Push(c, 0x0u);  // 005F49D5 push 0x00
    Push(c, 0x0u);  // 005F49D7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F49DF);  // 005F49D9 call [0x0092216C]
    c.eax = R32(c.esp + 0x54u);  // 005F49DF mov eax, [esp+0x54]
    c.esp = c.esp + 0x18u;  // 005F49E3 add esp, 0x18
    if (c.ebx < c.eax) {  // 005F49E8 jnb 0x005F49F2
        c.eax = R32(c.esp + 0x34u);  // 005F49EA mov eax, [esp+0x34]
        c.eax = c.eax + c.edi;  // 005F49EE add eax, edi
        goto loc_005F4A07;  // 005F49F0 jmp 0x005F4A07
    }
    c.ecx = c.esi + 0x3u;  // 005F49F2 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005F49F5 push ecx
    Push(c, c.esi);  // 005F49F6 push esi
    c.ecx = c.esp + 0x3Cu;  // 005F49F7 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F4A00);  // 005F49FB call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 005F4A00 mov edx, [esp+0x34]
    c.eax = c.edi + c.edx * 1;  // 005F4A04 lea eax, [edi+edx*1]
loc_005F4A07:
    c.eax = R32(c.eax);  // 005F4A07 mov eax, [eax]
    Push(c, c.ecx);  // 005F4A09 push ecx
    c.ecx = c.esp;  // 005F4A0A mov ecx, esp
    W32(c.ecx, c.eax);  // 005F4A0C mov [ecx], eax
    c.ecx = c.esp + 0x17u;  // 005F4A0E lea ecx, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 005F4A12 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 005F4A16 push ecx
    CallAt(c, 0x00190AD0, 0x005F4A1C);  // 005F4A17 call 0x00190AD0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005F4A1C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 005F4A1E add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_005F4B3F;  // 005F4A23 jz 0x005F4B3F
    if (c.ebx < R32(c.esp + 0x3Cu)) {  // 005F4A2D jnb 0x005F4A38
        c.edx = R32(c.esp + 0x34u);  // 005F4A2F mov edx, [esp+0x34]
        c.eax = c.edi + c.edx * 1;  // 005F4A33 lea eax, [edi+edx*1]
        goto loc_005F4A4D;  // 005F4A36 jmp 0x005F4A4D
    }
    c.eax = c.esi + 0x3u;  // 005F4A38 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005F4A3B push eax
    Push(c, c.esi);  // 005F4A3C push esi
    c.ecx = c.esp + 0x3Cu;  // 005F4A3D lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F4A46);  // 005F4A41 call 0x00015A90
    c.ecx = R32(c.esp + 0x34u);  // 005F4A46 mov ecx, [esp+0x34]
    c.eax = c.edi + c.ecx * 1;  // 005F4A4A lea eax, [edi+ecx*1]
loc_005F4A4D:
    c.edx = R32(c.eax);  // 005F4A4D mov edx, [eax]
    Push(c, 0x80D3F0u);  // 005F4A4F push 0x80D3F0
    Push(c, c.ecx);  // 005F4A54 push ecx
    c.ecx = c.esp;  // 005F4A55 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 005F4A57 mov [esp+0x30], esp
    W32(c.ecx, c.edx);  // 005F4A5B mov [ecx], edx
    CallAt(c, 0x00190AA0, 0x005F4A62);  // 005F4A5D call 0x00190AA0
    c.esp = c.esp + 0x4u;  // 005F4A62 add esp, 0x04
    Push(c, c.eax);  // 005F4A65 push eax
    CallAt(c, 0x0011D7C0, 0x005F4A6B);  // 005F4A66 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005F4A6B add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_005F4B3F;  // 005F4A70 jz 0x005F4B3F
    if (c.ebx < R32(c.esp + 0x3Cu)) {  // 005F4A7A jnb 0x005F4A84
        c.eax = R32(c.esp + 0x34u);  // 005F4A7C mov eax, [esp+0x34]
        c.eax = c.eax + c.edi;  // 005F4A80 add eax, edi
        goto loc_005F4A99;  // 005F4A82 jmp 0x005F4A99
    }
    c.ecx = c.esi + 0x3u;  // 005F4A84 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005F4A87 push ecx
    Push(c, c.esi);  // 005F4A88 push esi
    c.ecx = c.esp + 0x3Cu;  // 005F4A89 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F4A92);  // 005F4A8D call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 005F4A92 mov edx, [esp+0x34]
    c.eax = c.edi + c.edx * 1;  // 005F4A96 lea eax, [edi+edx*1]
loc_005F4A99:
    c.ecx = R32(0x921EBCu);  // 005F4A99 mov ecx, [0x00921EBC]
    c.eax = R32(c.eax);  // 005F4A9F mov eax, [eax]
    W32(c.ecx + 0x8BCu, c.eax);  // 005F4AA1 mov [ecx+0x8BC], eax
    Push(c, 0x80D3E0u);  // 005F4AA7 push 0x80D3E0
    c.ecx = c.esp + 0x18u;  // 005F4AAC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F4AB5);  // 005F4AB0 call 0x0011EB50
    c.ebp = R32(0x921EBCu);  // 005F4AB5 mov ebp, [0x00921EBC]
    Push(c, c.ecx);  // 005F4ABB push ecx
    c.edx = c.esp + 0x18u;  // 005F4ABC lea edx, [esp+0x18]
    c.ecx = c.esp;  // 005F4AC0 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005F4AC2 mov [esp+0x2C], esp
    Push(c, c.edx);  // 005F4AC6 push edx
    W8(c.esp + 0x8Cu, uint8_t(0x4u));  // 005F4AC7 mov byte ptr [esp+0x8C], 0x04
    c.ebp = c.ebp + 0x8BCu;  // 005F4ACF add ebp, 0x8BC
    CallAt(c, 0x0011D5E0, 0x005F4ADA);  // 005F4AD5 call 0x0011D5E0
    c.eax = R32(c.ebp);  // 005F4ADA mov eax, [ebp]
    Push(c, c.eax);  // 005F4ADD push eax
    CallAt(c, R32(0x922C44u), 0x005F4AE4);  // 005F4ADE call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005F4AE4 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005F4AE7 lea ecx, [esp+0x14]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 005F4AEB mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x005F4AF8);  // 005F4AF3 call 0x0011D640
    Push(c, 0x80D3CCu);  // 005F4AF8 push 0x80D3CC
    c.ecx = c.esp + 0x1Cu;  // 005F4AFD lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005F4B06);  // 005F4B01 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005F4B06 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8BCu);  // 005F4B0C mov eax, [ecx+0x8BC]
    c.edx = R32(c.esp + 0x1Cu);  // 005F4B12 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 005F4B16 push edx
    c.ecx = c.esp + 0x1Cu;  // 005F4B17 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F4B1B push ecx
    Push(c, c.eax);  // 005F4B1C push eax
    W8(c.esp + 0x90u, uint8_t(0x5u));  // 005F4B1D mov byte ptr [esp+0x90], 0x05
    CallAt(c, R32(0x922548u), 0x005F4B2B);  // 005F4B25 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F4B2B add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 005F4B2E lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 005F4B32 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x005F4B3F);  // 005F4B3A call 0x0011D640
loc_005F4B3F:
    c.eax = R32(c.esp + 0x48u);  // 005F4B3F mov eax, [esp+0x48]
    c.esi = c.esi + 1u;  // 005F4B43 inc esi
    c.ecx = 0u;  // 005F4B44 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 005F4B46 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005F4B49 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 005F4B4E setl cl
    if (c.ecx != 0) goto loc_005F4858;  // 005F4B53 jnz 0x005F4858
loc_005F4B59:
    Push(c, 0x3F800000u);  // 005F4B59 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005F4B63);  // 005F4B5E call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F4B63 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8BCu);  // 005F4B68 mov ecx, [eax+0x8BC]
    Push(c, c.ecx);  // 005F4B6E push ecx
    c.edx = c.esp + 0x78u;  // 005F4B6F lea edx, [esp+0x78]
    Push(c, c.edx);  // 005F4B73 push edx
    CallAt(c, R32(0x922B20u), 0x005F4B7A);  // 005F4B74 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F4B7A mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005F4B7C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x28u, c.ecx);  // 005F4B84 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F4B88 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005F4B8B mov ecx, [0x00921EBC]
    W32(c.esp + 0x2Cu, c.edx);  // 005F4B91 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 005F4B95 mov eax, [eax+0x08]
    c.edx = c.esp + 0x34u;  // 005F4B98 lea edx, [esp+0x34]
    W32(c.esp + 0x30u, c.eax);  // 005F4B9C mov [esp+0x30], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 005F4BA0 mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 005F4BA6 push edx
    Push(c, c.eax);  // 005F4BA7 push eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F4BA8 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F4BAE movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F4BB4 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922524u), 0x005F4BC0);  // 005F4BBA call [0x00922524]
    c.eax = R32(c.esp + 0x3Cu);  // 005F4BC0 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 005F4BC4 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 005F4BC8 mov edx, [esp+0x44]
    W32(c.esp + 0x78u, c.eax);  // 005F4BCC mov [esp+0x78], eax
    c.eax = c.esp + 0x30u;  // 005F4BD0 lea eax, [esp+0x30]
    W32(c.esp + 0x7Cu, c.ecx);  // 005F4BD4 mov [esp+0x7C], ecx
    Push(c, c.eax);  // 005F4BD8 push eax
    c.ecx = c.esp + 0x7Cu;  // 005F4BD9 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 005F4BDD push ecx
    W32(c.esp + 0x88u, c.edx);  // 005F4BDE mov [esp+0x88], edx
    CallAt(c, R32(0x922268u), 0x005F4BEB);  // 005F4BE5 call [0x00922268]
    x87_push(c, double(F(0x83EB68u)));  // 005F4BEB fld [0x0083EB68]
    c.esp = c.esp + 0x1Cu;  // 005F4BF1 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005F4BF4 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005F4BF6 fstp st0
    if (da > db) goto loc_005F4CA5;  // 005F4BF8 jnbe 0x005F4CA5
    c.edi = c.edi;  // 005F4BFE mov edi, edi
loc_005F4C00:
    Push(c, 0x3F800000u);  // 005F4C00 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005F4C0A);  // 005F4C05 call 0x0011E4F0
    c.edx = R32(0x921EBCu);  // 005F4C0A mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8BCu);  // 005F4C10 mov eax, [edx+0x8BC]
    Push(c, c.eax);  // 005F4C16 push eax
    c.ecx = c.esp + 0x78u;  // 005F4C17 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 005F4C1B push ecx
    CallAt(c, R32(0x922B20u), 0x005F4C22);  // 005F4C1C call [0x00922B20]
    c.edx = R32(c.eax);  // 005F4C22 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005F4C24 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x28u, c.edx);  // 005F4C2C mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F4C30 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 005F4C33 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F4C37 mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005F4C3A mov eax, [0x00921EBC]
    c.ecx = c.esp + 0x34u;  // 005F4C3F lea ecx, [esp+0x34]
    W32(c.esp + 0x30u, c.edx);  // 005F4C43 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x7F8u);  // 005F4C47 mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 005F4C4D push ecx
    Push(c, c.eax);  // 005F4C4E push eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F4C4F movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F4C55 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F4C5B movss [esp+0x44], xmm0
    CallAt(c, R32(0x922524u), 0x005F4C67);  // 005F4C61 call [0x00922524]
    c.edx = R32(c.esp + 0x3Cu);  // 005F4C67 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 005F4C6B mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 005F4C6F mov ecx, [esp+0x44]
    W32(c.esp + 0x78u, c.edx);  // 005F4C73 mov [esp+0x78], edx
    c.edx = c.esp + 0x30u;  // 005F4C77 lea edx, [esp+0x30]
    W32(c.esp + 0x7Cu, c.eax);  // 005F4C7B mov [esp+0x7C], eax
    Push(c, c.edx);  // 005F4C7F push edx
    c.eax = c.esp + 0x7Cu;  // 005F4C80 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 005F4C84 push eax
    W32(c.esp + 0x88u, c.ecx);  // 005F4C85 mov [esp+0x88], ecx
    CallAt(c, R32(0x922268u), 0x005F4C92);  // 005F4C8C call [0x00922268]
    x87_push(c, double(F(0x83EB68u)));  // 005F4C92 fld [0x0083EB68]
    c.esp = c.esp + 0x1Cu;  // 005F4C98 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005F4C9B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005F4C9D fstp st0
    if (!(da > db)) goto loc_005F4C00;  // 005F4C9F jbe 0x005F4C00
loc_005F4CA5:
    Push(c, 0x80D3B0u);  // 005F4CA5 push 0x80D3B0
    c.ecx = c.esp + 0x1Cu;  // 005F4CAA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005F4CB3);  // 005F4CAE call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005F4CB3 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8BCu);  // 005F4CB9 mov eax, [ecx+0x8BC]
    Push(c, 0x0u);  // 005F4CBF push 0x00
    Push(c, 0x0u);  // 005F4CC1 push 0x00
    c.edx = c.esp + 0x20u;  // 005F4CC3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005F4CC7 push edx
    Push(c, c.eax);  // 005F4CC8 push eax
    W8(c.esp + 0x94u, uint8_t(0x6u));  // 005F4CC9 mov byte ptr [esp+0x94], 0x06
    CallAt(c, R32(0x92220Cu), 0x005F4CD7);  // 005F4CD1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F4CD7 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005F4CDA lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 005F4CDE mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x005F4CEB);  // 005F4CE6 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005F4CEB mov eax, [0x00921EBC]
    c.esi = R32(c.eax + 0x8BCu);  // 005F4CF0 mov esi, [eax+0x8BC]
    Push(c, 0xCu);  // 005F4CF6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F4CFE);  // 005F4CF8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F4CFE add esp, 0x04
    ua = c.eax;
    c.edi = 0x5B81D0u;  // 005F4D03 mov edi, 0x5B81D0
    if (ua != 0) {  // 005F4D08 jz 0x005F4D18
        W32(c.eax, 0x7F5BA0u);  // 005F4D0A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005F4D10 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005F4D13 mov [eax+0x08], esi
        goto loc_005F4D1A;  // 005F4D16 jmp 0x005F4D1A
    }
    c.eax = 0u;  // 005F4D18 xor eax, eax
loc_005F4D1A:
    Push(c, 0x0u);  // 005F4D1A push 0x00
    Push(c, c.eax);  // 005F4D1C push eax
    Push(c, c.esi);  // 005F4D1D push esi
    Push(c, 0x0u);  // 005F4D1E push 0x00
    Push(c, 0x0u);  // 005F4D20 push 0x00
    Push(c, 0x0u);  // 005F4D22 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F4D2A);  // 005F4D24 call [0x0092216C]
    Push(c, 0x3FCCCCCDu);  // 005F4D2A push 0x3FCCCCCD
    CallAt(c, 0x0011E4F0, 0x005F4D34);  // 005F4D2F call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F4D34 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005F4D39 add esp, 0x1C
    if (c.eax != 0) {  // 005F4D3E jz 0x005F4D45
        c.eax = c.eax + 0x4u;  // 005F4D40 add eax, 0x04
        goto loc_005F4D47;  // 005F4D43 jmp 0x005F4D47
    }
    c.eax = 0u;  // 005F4D45 xor eax, eax
loc_005F4D47:
    c.eax = R32(c.eax);  // 005F4D47 mov eax, [eax]
    Push(c, 0xA2CE57Bu);  // 005F4D49 push 0xA2CE57B
    Push(c, c.eax);  // 005F4D4E push eax
    CallAt(c, R32(0x9221A4u), 0x005F4D55);  // 005F4D4F call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005F4D55 add esp, 0x08
    Push(c, 0x80D398u);  // 005F4D58 push 0x80D398
    c.ecx = c.esp + 0x1Cu;  // 005F4D5D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005F4D66);  // 005F4D61 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005F4D66 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x848u);  // 005F4D6C mov eax, [ecx+0x848]
    Push(c, 0x0u);  // 005F4D72 push 0x00
    Push(c, 0x0u);  // 005F4D74 push 0x00
    c.edx = c.esp + 0x20u;  // 005F4D76 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005F4D7A push edx
    Push(c, c.eax);  // 005F4D7B push eax
    W8(c.esp + 0x94u, uint8_t(0x7u));  // 005F4D7C mov byte ptr [esp+0x94], 0x07
    CallAt(c, R32(0x92220Cu), 0x005F4D8A);  // 005F4D84 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F4D8A add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005F4D8D lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 005F4D91 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x005F4D9E);  // 005F4D99 call 0x0011D640
    Push(c, 0x3FC00000u);  // 005F4D9E push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x005F4DA8);  // 005F4DA3 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005F4DA8 add esp, 0x04
    Push(c, 0x80D37Cu);  // 005F4DAB push 0x80D37C
    c.ecx = c.esp + 0x1Cu;  // 005F4DB0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005F4DB9);  // 005F4DB4 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F4DB9 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x8BCu);  // 005F4DBE mov eax, [eax+0x8BC]
    Push(c, 0x0u);  // 005F4DC4 push 0x00
    Push(c, 0x0u);  // 005F4DC6 push 0x00
    c.ecx = c.esp + 0x20u;  // 005F4DC8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005F4DCC push ecx
    Push(c, c.eax);  // 005F4DCD push eax
    W8(c.esp + 0x94u, uint8_t(0x8u));  // 005F4DCE mov byte ptr [esp+0x94], 0x08
    CallAt(c, R32(0x92220Cu), 0x005F4DDC);  // 005F4DD6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F4DDC add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005F4DDF lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 005F4DE3 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x005F4DF0);  // 005F4DEB call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005F4DF0 mov edx, [0x00921EBC]
    c.esi = R32(c.edx + 0x8BCu);  // 005F4DF6 mov esi, [edx+0x8BC]
    Push(c, 0xCu);  // 005F4DFC push 0x0C
    CallAt(c, R32(0x922928u), 0x005F4E04);  // 005F4DFE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F4E04 add esp, 0x04
    if (c.eax != 0) {  // 005F4E09 jz 0x005F4E19
        W32(c.eax, 0x7F5BA0u);  // 005F4E0B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005F4E11 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005F4E14 mov [eax+0x08], esi
        goto loc_005F4E1B;  // 005F4E17 jmp 0x005F4E1B
    }
    c.eax = 0u;  // 005F4E19 xor eax, eax
loc_005F4E1B:
    Push(c, 0x0u);  // 005F4E1B push 0x00
    Push(c, c.eax);  // 005F4E1D push eax
    Push(c, c.esi);  // 005F4E1E push esi
    Push(c, 0x0u);  // 005F4E1F push 0x00
    Push(c, 0x0u);  // 005F4E21 push 0x00
    Push(c, 0x0u);  // 005F4E23 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F4E2B);  // 005F4E25 call [0x0092216C]
    Push(c, 0x3F4CCCCDu);  // 005F4E2B push 0x3F4CCCCD
    CallAt(c, 0x0011E4F0, 0x005F4E35);  // 005F4E30 call 0x0011E4F0
    c.ecx = R32(0x921EBCu);  // 005F4E35 mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005F4E3B add esp, 0x1C
    c.eax = c.esp + 0x1Cu;  // 005F4E3E lea eax, [esp+0x1C]
    c.edi = 0x7713D51u;  // 005F4E42 mov edi, 0x7713D51
    Push(c, c.eax);  // 005F4E47 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005F4E48 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.edi);  // 005F4E4E mov [esp+0x1C], edi
    W32(c.esp + 0x20u, 0x3F132652u);  // 005F4E52 mov dword ptr [esp+0x20], 0x3F132652
    CallAt(c, 0x004641E0, 0x005F4E5F);  // 005F4E5A call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 005F4E5F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F4E63 push ecx
    c.esi = c.eax;  // 005F4E64 mov esi, eax
    c.edx = c.esp + 0x20u;  // 005F4E66 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005F4E6A push edx
    c.ecx = c.esi;  // 005F4E6B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005F4E72);  // 005F4E6D call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005F4E72 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 005F4E75 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 005F4E7B jnz 0x005F4E9C
        c.eax = c.esp + 0x28u;  // 005F4E7D lea eax, [esp+0x28]
        Push(c, c.eax);  // 005F4E81 push eax
        c.ecx = c.esp + 0x20u;  // 005F4E82 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 005F4E86 push ecx
        c.ecx = c.esi;  // 005F4E87 mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 005F4E89 mov [esp+0x30], edi
        W32(c.esp + 0x34u, 0x0u);  // 005F4E8D mov dword ptr [esp+0x34], 0x00
        CallAt(c, 0x004608A0, 0x005F4E9A);  // 005F4E95 call 0x004608A0
        c.eax = R32(c.eax);  // 005F4E9A mov eax, [eax]
    }
    c.edx = R32(0x8C98A8u);  // 005F4E9C mov edx, [0x008C98A8]
    Push(c, 0x1u);  // 005F4EA2 push 0x01
    W32(c.eax + 0xCu, c.edx);  // 005F4EA4 mov [eax+0x0C], edx
    CallAt(c, 0x0011E540, 0x005F4EAC);  // 005F4EA7 call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005F4EAC mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F4EB1 add esp, 0x04
    if (c.eax != 0) {  // 005F4EB6 jz 0x005F4EBD
        c.eax = c.eax + 0x4u;  // 005F4EB8 add eax, 0x04
        goto loc_005F4EBF;  // 005F4EBB jmp 0x005F4EBF
    }
    c.eax = 0u;  // 005F4EBD xor eax, eax
loc_005F4EBF:
    c.esi = R32(c.eax);  // 005F4EBF mov esi, [eax]
    Push(c, 0x10u);  // 005F4EC1 push 0x10
    CallAt(c, R32(0x922928u), 0x005F4EC9);  // 005F4EC3 call [0x00922928]
    c.ebp = 0u;  // 005F4EC9 xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 005F4ECB add esp, 0x04
    ua = c.eax; ub = c.ebp;
    c.ebx = 0xAu;  // 005F4ED0 mov ebx, 0x0A
    if (ua != ub) {  // 005F4ED5 jz 0x005F4EEC
        W32(c.eax, 0x7F4A1Cu);  // 005F4ED7 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5BCA20u);  // 005F4EDD mov dword ptr [eax+0x04], 0x5BCA20
        W32(c.eax + 0x8u, c.esi);  // 005F4EE4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 005F4EE7 mov [eax+0x0C], ebx
        goto loc_005F4EEE;  // 005F4EEA jmp 0x005F4EEE
    }
    c.eax = 0u;  // 005F4EEC xor eax, eax
loc_005F4EEE:
    Push(c, c.ebp);  // 005F4EEE push ebp
    Push(c, c.eax);  // 005F4EEF push eax
    Push(c, c.esi);  // 005F4EF0 push esi
    Push(c, c.ebp);  // 005F4EF1 push ebp
    Push(c, c.ebp);  // 005F4EF2 push ebp
    Push(c, c.ebp);  // 005F4EF3 push ebp
    CallAt(c, R32(0x92216Cu), 0x005F4EFA);  // 005F4EF4 call [0x0092216C]
    Push(c, 0x40000000u);  // 005F4EFA push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005F4F04);  // 005F4EFF call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F4F04 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005F4F09 add esp, 0x1C
    if (c.eax != c.ebp) {  // 005F4F0E jz 0x005F4F15
        c.eax = c.eax + 0x4u;  // 005F4F10 add eax, 0x04
        goto loc_005F4F17;  // 005F4F13 jmp 0x005F4F17
    }
    c.eax = 0u;  // 005F4F15 xor eax, eax
loc_005F4F17:
    c.eax = R32(c.eax);  // 005F4F17 mov eax, [eax]
    Push(c, 0xA2CE57Bu);  // 005F4F19 push 0xA2CE57B
    Push(c, c.eax);  // 005F4F1E push eax
    CallAt(c, R32(0x9221A4u), 0x005F4F25);  // 005F4F1F call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005F4F25 add esp, 0x08
    W32(c.esp + 0x58u, c.ebp);  // 005F4F28 mov [esp+0x58], ebp
    W32(c.esp + 0x5Cu, c.ebp);  // 005F4F2C mov [esp+0x5C], ebp
    W32(c.esp + 0x60u, c.ebp);  // 005F4F30 mov [esp+0x60], ebp
    Push(c, 0x82DDA8u);  // 005F4F34 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005F4F39 lea ecx, [esp+0x18]
    W8(c.esp + 0x88u, uint8_t(0x9u));  // 005F4F3D mov byte ptr [esp+0x88], 0x09
    CallAt(c, 0x0011EB50, 0x005F4F4A);  // 005F4F45 call 0x0011EB50
    Push(c, 0x80D360u);  // 005F4F4A push 0x80D360
    c.ecx = c.esp + 0x1Cu;  // 005F4F4F lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 005F4F53 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x005F4F5F);  // 005F4F5A call 0x0011EB50
    c.eax = c.esp + 0x58u;  // 005F4F5F lea eax, [esp+0x58]
    Push(c, c.eax);  // 005F4F63 push eax
    c.ecx = c.esp + 0x18u;  // 005F4F64 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F4F68 push ecx
    c.edx = c.esp + 0x20u;  // 005F4F69 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005F4F6D push edx
    W8(c.esp + 0x90u, uint8_t(0xBu));  // 005F4F6E mov byte ptr [esp+0x90], 0x0B
    CallAt(c, 0x0011F1B0, 0x005F4F7B);  // 005F4F76 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 005F4F7B add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 005F4F7E lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 005F4F82 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x005F4F8E);  // 005F4F89 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005F4F8E lea ecx, [esp+0x14]
    W8(c.esp + 0x84u, uint8_t(0x9u));  // 005F4F92 mov byte ptr [esp+0x84], 0x09
    CallAt(c, 0x0011D640, 0x005F4F9F);  // 005F4F9A call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 005F4F9F mov eax, [esp+0x3C]
    c.ecx = 0u;  // 005F4FA3 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005F4FA7 setnle cl
    if (c.ecx == c.ebp) goto loc_005F509C;  // 005F4FAC jz 0x005F509C
    c.edi = 0u;  // 005F4FB2 xor edi, edi
    c.esi = 0x1u;  // 005F4FB4 mov esi, 0x01
    c.esp = c.esp;  // 005F4FB9 lea esp, [esp]
loc_005F4FC0:
    c.ebx = c.esi - 0x1u;  // 005F4FC0 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 005F4FC5 jnb 0x005F4FCF
        c.eax = R32(c.esp + 0x34u);  // 005F4FC7 mov eax, [esp+0x34]
        c.eax = c.eax + c.edi;  // 005F4FCB add eax, edi
        goto loc_005F4FE4;  // 005F4FCD jmp 0x005F4FE4
    }
    c.ecx = c.esi + 0x3u;  // 005F4FCF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005F4FD2 push ecx
    Push(c, c.esi);  // 005F4FD3 push esi
    c.ecx = c.esp + 0x3Cu;  // 005F4FD4 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F4FDD);  // 005F4FD8 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 005F4FDD mov edx, [esp+0x34]
    c.eax = c.edi + c.edx * 1;  // 005F4FE1 lea eax, [edi+edx*1]
loc_005F4FE4:
    c.eax = R32(c.eax);  // 005F4FE4 mov eax, [eax]
    Push(c, c.eax);  // 005F4FE6 push eax
    CallAt(c, R32(0x922210u), 0x005F4FED);  // 005F4FE7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005F4FED add esp, 0x04
    if (c.eax == 0) goto loc_005F5080;  // 005F4FF2 jz 0x005F5080
    if (c.ebx < R32(c.esp + 0x3Cu)) {  // 005F4FFC jnb 0x005F5006
        c.eax = R32(c.esp + 0x34u);  // 005F4FFE mov eax, [esp+0x34]
        c.eax = c.eax + c.edi;  // 005F5002 add eax, edi
        goto loc_005F501B;  // 005F5004 jmp 0x005F501B
    }
    c.ecx = c.esi + 0x3u;  // 005F5006 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005F5009 push ecx
    Push(c, c.esi);  // 005F500A push esi
    c.ecx = c.esp + 0x3Cu;  // 005F500B lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F5014);  // 005F500F call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 005F5014 mov edx, [esp+0x34]
    c.eax = c.edi + c.edx * 1;  // 005F5018 lea eax, [edi+edx*1]
loc_005F501B:
    c.eax = R32(c.eax);  // 005F501B mov eax, [eax]
    Push(c, c.ebp);  // 005F501D push ebp
    Push(c, c.eax);  // 005F501E push eax
    CallAt(c, R32(0x922D4Cu), 0x005F5025);  // 005F501F call [0x00922D4C]
    c.eax = R32(c.esp + 0x68u);  // 005F5025 mov eax, [esp+0x68]
    c.esp = c.esp + 0x8u;  // 005F5029 add esp, 0x08
    if (c.ebx < c.eax) {  // 005F502E jnb 0x005F5039
        c.ecx = R32(c.esp + 0x58u);  // 005F5030 mov ecx, [esp+0x58]
        c.ebp = c.edi + c.ecx * 1;  // 005F5034 lea ebp, [edi+ecx*1]
        goto loc_005F504E;  // 005F5037 jmp 0x005F504E
    }
    c.edx = c.esi + 0x3u;  // 005F5039 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F503C push edx
    Push(c, c.esi);  // 005F503D push esi
    c.ecx = c.esp + 0x60u;  // 005F503E lea ecx, [esp+0x60]
    CallAt(c, 0x0045D480, 0x005F5047);  // 005F5042 call 0x0045D480
    c.eax = R32(c.esp + 0x58u);  // 005F5047 mov eax, [esp+0x58]
    c.ebp = c.edi + c.eax * 1;  // 005F504B lea ebp, [edi+eax*1]
loc_005F504E:
    if (c.ebx < R32(c.esp + 0x3Cu)) {  // 005F5052 jnb 0x005F505D
        c.ecx = R32(c.esp + 0x34u);  // 005F5054 mov ecx, [esp+0x34]
        c.eax = c.edi + c.ecx * 1;  // 005F5058 lea eax, [edi+ecx*1]
        goto loc_005F5071;  // 005F505B jmp 0x005F5071
    }
    c.edx = c.esi + 0x3u;  // 005F505D lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F5060 push edx
    Push(c, c.esi);  // 005F5061 push esi
    c.ecx = c.esp + 0x3Cu;  // 005F5062 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F506B);  // 005F5066 call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 005F506B mov eax, [esp+0x34]
    c.eax = c.eax + c.edi;  // 005F506F add eax, edi
loc_005F5071:
    c.eax = R32(c.eax);  // 005F5071 mov eax, [eax]
    Push(c, c.ebp);  // 005F5073 push ebp
    Push(c, c.eax);  // 005F5074 push eax
    CallAt(c, R32(0x922688u), 0x005F507B);  // 005F5075 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005F507B add esp, 0x08
    c.ebp = 0u;  // 005F507E xor ebp, ebp
loc_005F5080:
    c.eax = R32(c.esp + 0x3Cu);  // 005F5080 mov eax, [esp+0x3C]
    c.esi = c.esi + 1u;  // 005F5084 inc esi
    c.edx = 0u;  // 005F5085 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005F5087 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005F508A add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005F508F setl dl
    c.ecx = c.edx;  // 005F5092 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005F4FC0;  // 005F5096 jnz 0x005F4FC0
loc_005F509C:
    c.eax = R32(0x921EBCu);  // 005F509C mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005F50A3 jz 0x005F50AA
        c.eax = c.eax + 0x4u;  // 005F50A5 add eax, 0x04
        goto loc_005F50AC;  // 005F50A8 jmp 0x005F50AC
    }
    c.eax = 0u;  // 005F50AA xor eax, eax
loc_005F50AC:
    c.edi = R32(c.eax);  // 005F50AC mov edi, [eax]
    Push(c, 0x18u);  // 005F50AE push 0x18
    CallAt(c, R32(0x922928u), 0x005F50B6);  // 005F50B0 call [0x00922928]
    c.esi = c.eax;  // 005F50B6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005F50B8 add esp, 0x04
    W32(c.esp + 0x28u, c.esi);  // 005F50BB mov [esp+0x28], esi
    if (c.esi != c.ebp) {  // 005F50C1 jz 0x005F50F2
        W32(c.esi, 0x7F9A78u);  // 005F50C3 mov dword ptr [esi], 0x7F9A78
        W32(c.esi + 0x4u, 0x5D2A60u);  // 005F50C9 mov dword ptr [esi+0x04], 0x5D2A60
        c.ecx = c.esi + 0xCu;  // 005F50D0 lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.edi);  // 005F50D3 mov [esi+0x08], edi
        c.eax = c.esp + 0x34u;  // 005F50D6 lea eax, [esp+0x34]
        Push(c, c.eax);  // 005F50DA push eax
        W8(c.esp + 0x88u, uint8_t(0xDu));  // 005F50DB mov byte ptr [esp+0x88], 0x0D
        W32(c.ecx, c.ebp);  // 005F50E3 mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebp);  // 005F50E5 mov [ecx+0x04], ebp
        W32(c.ecx + 0x8u, c.ebp);  // 005F50E8 mov [ecx+0x08], ebp
        CallAt(c, 0x0045C270, 0x005F50F0);  // 005F50EB call 0x0045C270
        goto loc_005F50F4;  // 005F50F0 jmp 0x005F50F4
    }
    c.esi = 0u;  // 005F50F2 xor esi, esi
loc_005F50F4:
    Push(c, c.ebp);  // 005F50F4 push ebp
    Push(c, c.esi);  // 005F50F5 push esi
    Push(c, c.edi);  // 005F50F6 push edi
    Push(c, c.ebp);  // 005F50F7 push ebp
    Push(c, c.ebp);  // 005F50F8 push ebp
    Push(c, c.ebp);  // 005F50F9 push ebp
    W8(c.esp + 0x9Cu, uint8_t(0x9u));  // 005F50FA mov byte ptr [esp+0x9C], 0x09
    CallAt(c, R32(0x92216Cu), 0x005F5108);  // 005F5102 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005F5108 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005F510D add esp, 0x18
    if (c.eax != c.ebp) {  // 005F5112 jz 0x005F5119
        c.eax = c.eax + 0x4u;  // 005F5114 add eax, 0x04
        goto loc_005F511B;  // 005F5117 jmp 0x005F511B
    }
    c.eax = 0u;  // 005F5119 xor eax, eax
loc_005F511B:
    c.esi = R32(c.eax);  // 005F511B mov esi, [eax]
    Push(c, 0xCu);  // 005F511D push 0x0C
    CallAt(c, R32(0x922928u), 0x005F5125);  // 005F511F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F5125 add esp, 0x04
    if (c.eax != c.ebp) {  // 005F512A jz 0x005F513E
        W32(c.eax, 0x7F5BA0u);  // 005F512C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C4AC0u);  // 005F5132 mov dword ptr [eax+0x04], 0x5C4AC0
        W32(c.eax + 0x8u, c.esi);  // 005F5139 mov [eax+0x08], esi
        goto loc_005F5140;  // 005F513C jmp 0x005F5140
    }
    c.eax = 0u;  // 005F513E xor eax, eax
loc_005F5140:
    Push(c, c.ebp);  // 005F5140 push ebp
    Push(c, c.eax);  // 005F5141 push eax
    Push(c, c.esi);  // 005F5142 push esi
    Push(c, c.ebp);  // 005F5143 push ebp
    Push(c, c.ebp);  // 005F5144 push ebp
    Push(c, c.ebp);  // 005F5145 push ebp
    CallAt(c, R32(0x92216Cu), 0x005F514C);  // 005F5146 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005F514C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005F5151 add esp, 0x18
    if (c.eax != c.ebp) {  // 005F5156 jz 0x005F515D
        c.eax = c.eax + 0x4u;  // 005F5158 add eax, 0x04
        goto loc_005F515F;  // 005F515B jmp 0x005F515F
    }
    c.eax = 0u;  // 005F515D xor eax, eax
loc_005F515F:
    c.esi = R32(c.eax);  // 005F515F mov esi, [eax]
    Push(c, 0xCu);  // 005F5161 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F5169);  // 005F5163 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F5169 add esp, 0x04
    if (c.eax != c.ebp) {  // 005F516E jz 0x005F5182
        W32(c.eax, 0x7F5BA0u);  // 005F5170 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C4BC0u);  // 005F5176 mov dword ptr [eax+0x04], 0x5C4BC0
        W32(c.eax + 0x8u, c.esi);  // 005F517D mov [eax+0x08], esi
        goto loc_005F5184;  // 005F5180 jmp 0x005F5184
    }
    c.eax = 0u;  // 005F5182 xor eax, eax
loc_005F5184:
    Push(c, c.ebp);  // 005F5184 push ebp
    Push(c, c.eax);  // 005F5185 push eax
    Push(c, c.esi);  // 005F5186 push esi
    Push(c, c.ebp);  // 005F5187 push ebp
    Push(c, c.ebp);  // 005F5188 push ebp
    Push(c, c.ebp);  // 005F5189 push ebp
    CallAt(c, R32(0x92216Cu), 0x005F5190);  // 005F518A call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005F5190 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005F5195 add esp, 0x18
    if (c.eax != c.ebp) {  // 005F519A jz 0x005F51A1
        c.eax = c.eax + 0x4u;  // 005F519C add eax, 0x04
        goto loc_005F51A3;  // 005F519F jmp 0x005F51A3
    }
    c.eax = 0u;  // 005F51A1 xor eax, eax
loc_005F51A3:
    c.esi = R32(c.eax);  // 005F51A3 mov esi, [eax]
    Push(c, 0xCu);  // 005F51A5 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F51AD);  // 005F51A7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F51AD add esp, 0x04
    if (c.eax != c.ebp) {  // 005F51B2 jz 0x005F51C6
        W32(c.eax, 0x7F5BA0u);  // 005F51B4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C4CC0u);  // 005F51BA mov dword ptr [eax+0x04], 0x5C4CC0
        W32(c.eax + 0x8u, c.esi);  // 005F51C1 mov [eax+0x08], esi
        goto loc_005F51C8;  // 005F51C4 jmp 0x005F51C8
    }
    c.eax = 0u;  // 005F51C6 xor eax, eax
loc_005F51C8:
    Push(c, c.ebp);  // 005F51C8 push ebp
    Push(c, c.eax);  // 005F51C9 push eax
    Push(c, c.esi);  // 005F51CA push esi
    Push(c, c.ebp);  // 005F51CB push ebp
    Push(c, c.ebp);  // 005F51CC push ebp
    Push(c, c.ebp);  // 005F51CD push ebp
    CallAt(c, R32(0x92216Cu), 0x005F51D4);  // 005F51CE call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005F51D4 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005F51D9 add esp, 0x18
    if (c.eax != c.ebp) {  // 005F51DE jz 0x005F51E5
        c.ecx = c.eax + 0x4u;  // 005F51E0 lea ecx, [eax+0x04]
        goto loc_005F51E7;  // 005F51E3 jmp 0x005F51E7
    }
    c.ecx = 0u;  // 005F51E5 xor ecx, ecx
loc_005F51E7:
    c.eax = 0x8C577AEAu;  // 005F51E7 mov eax, 0x8C577AEA
    Push(c, c.eax);  // 005F51EC push eax
    Push(c, c.ecx);  // 005F51ED push ecx
    c.ecx = R32(c.ecx);  // 005F51EE mov ecx, [ecx]
    c.eax = c.esp;  // 005F51F0 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005F51F2 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 005F51F6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005F51FD);  // 005F51F8 call 0x0011E570
    Push(c, 0x40000000u);  // 005F51FD push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005F5207);  // 005F5202 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005F5207 add esp, 0x0C
    W32(c.esp + 0x4Cu, c.ebp);  // 005F520A mov [esp+0x4C], ebp
    W32(c.esp + 0x50u, c.ebp);  // 005F520E mov [esp+0x50], ebp
    W32(c.esp + 0x54u, c.ebp);  // 005F5212 mov [esp+0x54], ebp
    Push(c, 0x80D400u);  // 005F5216 push 0x80D400
    c.ecx = c.esp + 0x1Cu;  // 005F521B lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t(0xEu));  // 005F521F mov byte ptr [esp+0x88], 0x0E
    CallAt(c, 0x0011EB50, 0x005F522C);  // 005F5227 call 0x0011EB50
    Push(c, c.ebp);  // 005F522C push ebp
    c.edx = c.esp + 0x38u;  // 005F522D lea edx, [esp+0x38]
    Push(c, c.edx);  // 005F5231 push edx
    c.eax = 0x2D36ED4Eu;  // 005F5232 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005F5237 push eax
    c.eax = c.esp + 0x24u;  // 005F5238 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005F523C push eax
    W8(c.esp + 0x94u, uint8_t(0xFu));  // 005F523D mov byte ptr [esp+0x94], 0x0F
    CallAt(c, 0x0011F5D0, 0x005F524A);  // 005F5245 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005F524A add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005F524D lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t(0xEu));  // 005F5251 mov byte ptr [esp+0x84], 0x0E
    CallAt(c, 0x0011D640, 0x005F525E);  // 005F5259 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005F525E push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005F5263 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F526C);  // 005F5267 call 0x0011EB50
    Push(c, 0x80D344u);  // 005F526C push 0x80D344
    c.ecx = c.esp + 0x1Cu;  // 005F5271 lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t(0x10u));  // 005F5275 mov byte ptr [esp+0x88], 0x10
    CallAt(c, 0x0011EB50, 0x005F5282);  // 005F527D call 0x0011EB50
    c.ecx = c.esp + 0x4Cu;  // 005F5282 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005F5286 push ecx
    c.edx = c.esp + 0x18u;  // 005F5287 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005F528B push edx
    c.eax = c.esp + 0x20u;  // 005F528C lea eax, [esp+0x20]
    Push(c, c.eax);  // 005F5290 push eax
    W8(c.esp + 0x90u, uint8_t(0x11u));  // 005F5291 mov byte ptr [esp+0x90], 0x11
    CallAt(c, 0x0011F1B0, 0x005F529E);  // 005F5299 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 005F529E add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 005F52A1 lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t(0x10u));  // 005F52A5 mov byte ptr [esp+0x84], 0x10
    CallAt(c, 0x0011D640, 0x005F52B2);  // 005F52AD call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005F52B2 lea ecx, [esp+0x14]
    W8(c.esp + 0x84u, uint8_t(0xEu));  // 005F52B6 mov byte ptr [esp+0x84], 0x0E
    CallAt(c, 0x0011D640, 0x005F52C3);  // 005F52BE call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 005F52C3 mov eax, [esp+0x3C]
    c.ecx = 0u;  // 005F52C7 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005F52CB setnle cl
    if (c.ecx == c.ebp) goto loc_005F53C7;  // 005F52D0 jz 0x005F53C7
    c.edi = 0u;  // 005F52D6 xor edi, edi
    c.esi = 0x1u;  // 005F52D8 mov esi, 0x01
    c.ecx = c.ecx;  // 005F52DD lea ecx, [ecx]
loc_005F52E0:
    c.ebx = c.esi - 0x1u;  // 005F52E0 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 005F52E5 jnb 0x005F52F0
        c.ecx = R32(c.esp + 0x34u);  // 005F52E7 mov ecx, [esp+0x34]
        c.eax = c.edi + c.ecx * 1;  // 005F52EB lea eax, [edi+ecx*1]
        goto loc_005F5304;  // 005F52EE jmp 0x005F5304
    }
    c.edx = c.esi + 0x3u;  // 005F52F0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F52F3 push edx
    Push(c, c.esi);  // 005F52F4 push esi
    c.ecx = c.esp + 0x3Cu;  // 005F52F5 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F52FE);  // 005F52F9 call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 005F52FE mov eax, [esp+0x34]
    c.eax = c.eax + c.edi;  // 005F5302 add eax, edi
loc_005F5304:
    c.eax = R32(c.eax);  // 005F5304 mov eax, [eax]
    Push(c, c.eax);  // 005F5306 push eax
    CallAt(c, R32(0x922210u), 0x005F530D);  // 005F5307 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005F530D add esp, 0x04
    if (c.eax == 0) goto loc_005F53AB;  // 005F5312 jz 0x005F53AB
    if (c.ebx < R32(c.esp + 0x54u)) {  // 005F531C jnb 0x005F5327
        c.ecx = R32(c.esp + 0x4Cu);  // 005F531E mov ecx, [esp+0x4C]
        c.ebp = c.edi + c.ecx * 1;  // 005F5322 lea ebp, [edi+ecx*1]
        goto loc_005F533C;  // 005F5325 jmp 0x005F533C
    }
    c.edx = c.esi + 0x3u;  // 005F5327 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F532A push edx
    Push(c, c.esi);  // 005F532B push esi
    c.ecx = c.esp + 0x54u;  // 005F532C lea ecx, [esp+0x54]
    CallAt(c, 0x0045D480, 0x005F5335);  // 005F5330 call 0x0045D480
    c.eax = R32(c.esp + 0x4Cu);  // 005F5335 mov eax, [esp+0x4C]
    c.ebp = c.edi + c.eax * 1;  // 005F5339 lea ebp, [edi+eax*1]
loc_005F533C:
    if (c.ebx < R32(c.esp + 0x3Cu)) {  // 005F5340 jnb 0x005F534B
        c.ecx = R32(c.esp + 0x34u);  // 005F5342 mov ecx, [esp+0x34]
        c.eax = c.edi + c.ecx * 1;  // 005F5346 lea eax, [edi+ecx*1]
        goto loc_005F535F;  // 005F5349 jmp 0x005F535F
    }
    c.edx = c.esi + 0x3u;  // 005F534B lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F534E push edx
    Push(c, c.esi);  // 005F534F push esi
    c.ecx = c.esp + 0x3Cu;  // 005F5350 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F5359);  // 005F5354 call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 005F5359 mov eax, [esp+0x34]
    c.eax = c.eax + c.edi;  // 005F535D add eax, edi
loc_005F535F:
    c.eax = R32(c.eax);  // 005F535F mov eax, [eax]
    Push(c, c.ebp);  // 005F5361 push ebp
    Push(c, c.eax);  // 005F5362 push eax
    CallAt(c, R32(0x922688u), 0x005F5369);  // 005F5363 call [0x00922688]
    c.eax = R32(c.esp + 0x44u);  // 005F5369 mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 005F536D add esp, 0x08
    if (c.ebx < c.eax) {  // 005F5372 jnb 0x005F537D
        c.ecx = R32(c.esp + 0x34u);  // 005F5374 mov ecx, [esp+0x34]
        c.eax = c.edi + c.ecx * 1;  // 005F5378 lea eax, [edi+ecx*1]
        goto loc_005F5391;  // 005F537B jmp 0x005F5391
    }
    c.edx = c.esi + 0x3u;  // 005F537D lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F5380 push edx
    Push(c, c.esi);  // 005F5381 push esi
    c.ecx = c.esp + 0x3Cu;  // 005F5382 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F538B);  // 005F5386 call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 005F538B mov eax, [esp+0x34]
    c.eax = c.eax + c.edi;  // 005F538F add eax, edi
loc_005F5391:
    c.edx = R32(c.eax);  // 005F5391 mov edx, [eax]
    Push(c, 0x83AD18u);  // 005F5393 push 0x83AD18
    Push(c, c.ecx);  // 005F5398 push ecx
    c.ecx = c.esp;  // 005F5399 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 005F539B mov [esp+0x30], esp
    W32(c.ecx, c.edx);  // 005F539F mov [ecx], edx
    CallAt(c, 0x0011E750, 0x005F53A6);  // 005F53A1 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005F53A6 add esp, 0x08
    c.ebp = 0u;  // 005F53A9 xor ebp, ebp
loc_005F53AB:
    c.eax = R32(c.esp + 0x3Cu);  // 005F53AB mov eax, [esp+0x3C]
    c.esi = c.esi + 1u;  // 005F53AF inc esi
    c.edx = 0u;  // 005F53B0 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005F53B2 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005F53B5 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005F53BA setl dl
    c.ecx = c.edx;  // 005F53BD mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005F52E0;  // 005F53C1 jnz 0x005F52E0
loc_005F53C7:
    c.ecx = R32(0x921EBCu);  // 005F53C7 mov ecx, [0x00921EBC]
    if (c.ecx != c.ebp) {  // 005F53CF jz 0x005F53D6
        c.ecx = c.ecx + 0x4u;  // 005F53D1 add ecx, 0x04
        goto loc_005F53D8;  // 005F53D4 jmp 0x005F53D8
    }
    c.ecx = 0u;  // 005F53D6 xor ecx, ecx
loc_005F53D8:
    c.eax = 0x1A5D99A1u;  // 005F53D8 mov eax, 0x1A5D99A1
    Push(c, c.eax);  // 005F53DD push eax
    Push(c, c.ecx);  // 005F53DE push ecx
    c.ecx = R32(c.ecx);  // 005F53DF mov ecx, [ecx]
    c.eax = c.esp;  // 005F53E1 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005F53E3 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 005F53E7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005F53EE);  // 005F53E9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F53EE add esp, 0x08
    Push(c, 0x80D400u);  // 005F53F1 push 0x80D400
    c.ecx = c.esp + 0x1Cu;  // 005F53F6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005F53FF);  // 005F53FA call 0x0011EB50
    Push(c, c.ebp);  // 005F53FF push ebp
    c.edx = c.esp + 0x38u;  // 005F5400 lea edx, [esp+0x38]
    Push(c, c.edx);  // 005F5404 push edx
    c.eax = 0x2D36ED4Eu;  // 005F5405 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005F540A push eax
    c.eax = c.esp + 0x24u;  // 005F540B lea eax, [esp+0x24]
    Push(c, c.eax);  // 005F540F push eax
    W8(c.esp + 0x94u, uint8_t(0x12u));  // 005F5410 mov byte ptr [esp+0x94], 0x12
    CallAt(c, 0x0011F5D0, 0x005F541D);  // 005F5418 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005F541D add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005F5420 lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t(0xEu));  // 005F5424 mov byte ptr [esp+0x84], 0x0E
    CallAt(c, 0x0011D640, 0x005F5431);  // 005F542C call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 005F5431 mov eax, [esp+0x3C]
    c.ecx = 0u;  // 005F5435 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005F5439 setnle cl
    if (c.ecx == c.ebp) goto loc_005F54CB;  // 005F543E jz 0x005F54CB
    c.edi = 0u;  // 005F5444 xor edi, edi
    c.esi = 0x1u;  // 005F5446 mov esi, 0x01
    goto loc_005F5450;  // 005F544B jmp 0x005F5450
loc_005F5450:
    c.ebx = c.esi - 0x1u;  // 005F5450 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 005F5455 jnb 0x005F5460
        c.ecx = R32(c.esp + 0x34u);  // 005F5457 mov ecx, [esp+0x34]
        c.eax = c.edi + c.ecx * 1;  // 005F545B lea eax, [edi+ecx*1]
        goto loc_005F5474;  // 005F545E jmp 0x005F5474
    }
    c.edx = c.esi + 0x3u;  // 005F5460 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F5463 push edx
    Push(c, c.esi);  // 005F5464 push esi
    c.ecx = c.esp + 0x3Cu;  // 005F5465 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F546E);  // 005F5469 call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 005F546E mov eax, [esp+0x34]
    c.eax = c.eax + c.edi;  // 005F5472 add eax, edi
loc_005F5474:
    c.eax = R32(c.eax);  // 005F5474 mov eax, [eax]
    Push(c, c.eax);  // 005F5476 push eax
    CallAt(c, R32(0x922210u), 0x005F547D);  // 005F5477 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005F547D add esp, 0x04
    if (c.eax == 0) goto loc_005F54B3;  // 005F5482 jz 0x005F54B3
    if (c.ebx < R32(c.esp + 0x3Cu)) {  // 005F5488 jnb 0x005F5493
        c.ecx = R32(c.esp + 0x34u);  // 005F548A mov ecx, [esp+0x34]
        c.eax = c.edi + c.ecx * 1;  // 005F548E lea eax, [edi+ecx*1]
        goto loc_005F54A7;  // 005F5491 jmp 0x005F54A7
    }
    c.edx = c.esi + 0x3u;  // 005F5493 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F5496 push edx
    Push(c, c.esi);  // 005F5497 push esi
    c.ecx = c.esp + 0x3Cu;  // 005F5498 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F54A1);  // 005F549C call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 005F54A1 mov eax, [esp+0x34]
    c.eax = c.eax + c.edi;  // 005F54A5 add eax, edi
loc_005F54A7:
    c.eax = R32(c.eax);  // 005F54A7 mov eax, [eax]
    Push(c, c.eax);  // 005F54A9 push eax
    CallAt(c, R32(0x922540u), 0x005F54B0);  // 005F54AA call [0x00922540]
    c.esp = c.esp + 0x4u;  // 005F54B0 add esp, 0x04
loc_005F54B3:
    c.eax = R32(c.esp + 0x3Cu);  // 005F54B3 mov eax, [esp+0x3C]
    c.esi = c.esi + 1u;  // 005F54B7 inc esi
    c.edx = 0u;  // 005F54B8 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005F54BA lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005F54BD add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005F54C2 setl dl
    c.ecx = c.edx;  // 005F54C5 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005F5450;  // 005F54C9 jnz 0x005F5450
loc_005F54CB:
    c.eax = R32(c.esp + 0x4Cu);  // 005F54CB mov eax, [esp+0x4C]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x84u, uint8_t(0x9u));  // 005F54D1 mov byte ptr [esp+0x84], 0x09
    if (ua != ub) {  // 005F54D9 jz 0x005F54E4
        Push(c, c.eax);  // 005F54DB push eax
        CallAt(c, 0x002F5E10, 0x005F54E1);  // 005F54DC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005F54E1 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x58u);  // 005F54E4 mov eax, [esp+0x58]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 005F54EA mov byte ptr [esp+0x84], 0x01
    if (ua != ub) {  // 005F54F2 jz 0x005F54FD
        Push(c, c.eax);  // 005F54F4 push eax
        CallAt(c, 0x002F5E10, 0x005F54FA);  // 005F54F5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005F54FA add esp, 0x04
    }
    c.eax = R32(c.esp + 0x34u);  // 005F54FD mov eax, [esp+0x34]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x84u, uint8_t(0x0u));  // 005F5503 mov byte ptr [esp+0x84], 0x00
    if (ua != ub) {  // 005F550B jz 0x005F5516
        Push(c, c.eax);  // 005F550D push eax
        CallAt(c, 0x002F5E10, 0x005F5513);  // 005F550E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005F5513 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x40u);  // 005F5516 mov eax, [esp+0x40]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 005F551C mov dword ptr [esp+0x84], 0xFFFFFFFF
    if (ua != ub) {  // 005F5527 jz 0x005F5532
        Push(c, c.eax);  // 005F5529 push eax
        CallAt(c, 0x002F5E10, 0x005F552F);  // 005F552A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005F552F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x7Cu);  // 005F5532 mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 005F5536 pop edi
    c.esi = Pop(c);  // 005F5537 pop esi
    c.ebp = Pop(c);  // 005F5538 pop ebp
    W32(c.fs_base, c.ecx);  // 005F5539 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F5540 pop ebx
    c.esp = c.esp + 0x78u;  // 005F5541 add esp, 0x78
    return Ret(c);  // 005F5544 ret
}

// BroLvl_gela_Event1Dukws_WaitFramesLoop_5F6CE0 (005F6CE0): the texts r_zfar, gela_dyn_vehicles1, posDukw_evnt01_A, dukw, entDukw_evnt01_A, v_dukw, posDukw_evnt01_B, entDukw_evnt01_B, v_dukw_prop_covered, posDukw_evnt01_C_spawn, script_model, entDukw_evnt01_C, targetname, path_evnt01_DukwA, dukw_driver_spawner, dukw_driver, dukw_gunner_spawner, dukw_gunner, tag_player2, tag_driver, tag_gunner, tag_passenger1, tag_passenger2, tag_passenger3, tag_passenger4, tag_passenger5, script_origin, tag_player, pos_igc_tag_player, path_evnt01_DukwB, pos_event01_dukwC; calls ScriptString_FromText, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800, ScriptString_Release, ScriptString_Copy, Scr_WaitFrames, BroScr_PutGunInHand, DynArray_Resize, Scr_Wait; the script interface's 0x9222E8, 0x9221C4, 0x922BA0, 0x922B20, 0x9222FC, 0x9223A4, 0x922B54, 0x9222F0, 0x922548, 0x922BA4, 0x922B94, 0x922928, 0x92216C, 0x9221D0, 0x92287C, 0x922520, 0x92261C, 0x9227F4, 0x922D14, 0x9226F8, 0x9224F4, 0x922C44, 0x922620, 0x9224FC, 0x922A40, 0x922828, 0x922824, 0x922820, 0x92282C, 0x922830, 0x922880, 0x922794; a loop; an SEH frame
void BroLvl_gela_Event1Dukws_WaitFramesLoop_5F6CE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005F6CE0 push 0xFFFFFFFF
    Push(c, 0x35277Du);  // 005F6CE2 push 0x35277D
    c.eax = R32(c.fs_base);  // 005F6CE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F6CED push eax
    W32(c.fs_base, c.esp);  // 005F6CEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 005F6CF5 sub esp, 0x50
    Push(c, c.ebx);  // 005F6CF8 push ebx
    Push(c, c.ebp);  // 005F6CF9 push ebp
    Push(c, c.esi);  // 005F6CFA push esi
    Push(c, c.edi);  // 005F6CFB push edi
    Push(c, 0x3A98u);  // 005F6CFC push 0x3A98
    Push(c, 0x83C34Cu);  // 005F6D01 push 0x83C34C
    CallAt(c, R32(0x9222E8u), 0x005F6D0C);  // 005F6D06 call [0x009222E8]
    c.esp = c.esp + 0x4u;  // 005F6D0C add esp, 0x04
    c.ecx = c.esp;  // 005F6D0F mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 005F6D11 mov [esp+0x30], esp
    Push(c, 0x808F48u);  // 005F6D15 push 0x808F48
    CallAt(c, 0x0011EB50, 0x005F6D1F);  // 005F6D1A call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005F6D24);  // 005F6D1F call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005F6D24 add esp, 0x04
    Push(c, 0x80D518u);  // 005F6D27 push 0x80D518
    c.ecx = c.esp + 0x1Cu;  // 005F6D2C lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 005F6D30 mov ebp, eax
    CallAt(c, 0x0011EB50, 0x005F6D37);  // 005F6D32 call 0x0011EB50
    Push(c, 0x0u);  // 005F6D37 push 0x00
    Push(c, 0x0u);  // 005F6D39 push 0x00
    Push(c, 0x0u);  // 005F6D3B push 0x00
    c.eax = c.esp + 0x24u;  // 005F6D3D lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005F6D41 push 0xD786B4C
    Push(c, c.eax);  // 005F6D46 push eax
    W32(c.esp + 0x7Cu, 0x0u);  // 005F6D47 mov dword ptr [esp+0x7C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005F6D55);  // 005F6D4F call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005F6D55 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005F6D58 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005F6D5B lea ecx, [esp+0x18]
    c.esi = c.eax;  // 005F6D5F mov esi, eax
    W32(c.esp + 0x68u, c.edi);  // 005F6D61 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F6D6A);  // 005F6D65 call 0x0011D640
    Push(c, 0x80D510u);  // 005F6D6A push 0x80D510
    c.ecx = c.esp + 0x28u;  // 005F6D6F lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005F6D78);  // 005F6D73 call 0x0011EB50
    c.ebx = c.eax;  // 005F6D78 mov ebx, eax
    Push(c, 0x80A5F4u);  // 005F6D7A push 0x80A5F4
    c.ecx = c.esp + 0x24u;  // 005F6D7F lea ecx, [esp+0x24]
    W32(c.esp + 0x6Cu, 0x1u);  // 005F6D83 mov dword ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011EB50, 0x005F6D90);  // 005F6D8B call 0x0011EB50
    W32(c.esp + 0x1Cu, c.eax);  // 005F6D90 mov [esp+0x1C], eax
    Push(c, 0x80A370u);  // 005F6D94 push 0x80A370
    c.ecx = c.esp + 0x14u;  // 005F6D99 lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 005F6D9D mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011EB50, 0x005F6DA7);  // 005F6DA2 call 0x0011EB50
    W32(c.esp + 0x18u, c.eax);  // 005F6DA7 mov [esp+0x18], eax
    c.ecx = c.esp + 0x48u;  // 005F6DAB lea ecx, [esp+0x48]
    Push(c, c.esi);  // 005F6DAF push esi
    Push(c, c.ecx);  // 005F6DB0 push ecx
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 005F6DB1 mov byte ptr [esp+0x70], 0x03
    CallAt(c, R32(0x922BA0u), 0x005F6DBC);  // 005F6DB6 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005F6DBC mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 005F6DBE mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F6DC2 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 005F6DC5 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F6DC9 mov edx, [eax+0x08]
    c.eax = c.esp + 0x5Cu;  // 005F6DCC lea eax, [esp+0x5C]
    Push(c, c.esi);  // 005F6DD0 push esi
    Push(c, c.eax);  // 005F6DD1 push eax
    W32(c.esp + 0x48u, c.edx);  // 005F6DD2 mov [esp+0x48], edx
    CallAt(c, R32(0x922B20u), 0x005F6DDC);  // 005F6DD6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F6DDC mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 005F6DDE mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F6DE2 mov edx, [eax+0x04]
    Push(c, c.ebp);  // 005F6DE5 push ebp
    c.ecx = c.esp + 0x44u;  // 005F6DE6 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 005F6DEA push ecx
    c.ecx = R32(c.esp + 0x30u);  // 005F6DEB mov ecx, [esp+0x30]
    W32(c.esp + 0x58u, c.edx);  // 005F6DEF mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 005F6DF3 mov eax, [eax+0x08]
    c.edx = c.esp + 0x54u;  // 005F6DF6 lea edx, [esp+0x54]
    Push(c, c.edx);  // 005F6DFA push edx
    W32(c.esp + 0x60u, c.eax);  // 005F6DFB mov [esp+0x60], eax
    c.eax = R32(c.esp + 0x38u);  // 005F6DFF mov eax, [esp+0x38]
    Push(c, c.ebx);  // 005F6E03 push ebx
    Push(c, c.eax);  // 005F6E04 push eax
    Push(c, c.ecx);  // 005F6E05 push ecx
    CallAt(c, R32(0x9222FCu), 0x005F6E0C);  // 005F6E06 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 005F6E0C add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 005F6E0F lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005F6E13 mov esi, eax
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 005F6E15 mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011D640, 0x005F6E1F);  // 005F6E1A call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 005F6E1F lea ecx, [esp+0x20]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 005F6E23 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x005F6E2D);  // 005F6E28 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 005F6E2D lea ecx, [esp+0x24]
    W32(c.esp + 0x68u, c.edi);  // 005F6E31 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F6E3A);  // 005F6E35 call 0x0011D640
    Push(c, 0x0u);  // 005F6E3A push 0x00
    Push(c, 0x1u);  // 005F6E3C push 0x01
    Push(c, c.esi);  // 005F6E3E push esi
    CallAt(c, R32(0x9223A4u), 0x005F6E45);  // 005F6E3F call [0x009223A4]
    c.esp = c.esp + 0xCu;  // 005F6E45 add esp, 0x0C
    Push(c, 0x80A5F4u);  // 005F6E48 push 0x80A5F4
    c.ecx = c.esp + 0x28u;  // 005F6E4D lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005F6E56);  // 005F6E51 call 0x0011EB50
    Push(c, c.ecx);  // 005F6E56 push ecx
    c.ecx = c.esp;  // 005F6E57 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 005F6E59 mov [esp+0x30], esp
    Push(c, c.eax);  // 005F6E5D push eax
    W32(c.esp + 0x70u, 0x4u);  // 005F6E5E mov dword ptr [esp+0x70], 0x04
    CallAt(c, 0x0011D5E0, 0x005F6E6B);  // 005F6E66 call 0x0011D5E0
    Push(c, c.esi);  // 005F6E6B push esi
    CallAt(c, R32(0x922B54u), 0x005F6E72);  // 005F6E6C call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005F6E72 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 005F6E75 lea ecx, [esp+0x24]
    W32(c.esp + 0x68u, c.edi);  // 005F6E79 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F6E82);  // 005F6E7D call 0x0011D640
    Push(c, 0x0u);  // 005F6E82 push 0x00
    CallAt(c, 0x0011E540, 0x005F6E89);  // 005F6E84 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005F6E89 add esp, 0x04
    Push(c, 0x80D4FCu);  // 005F6E8C push 0x80D4FC
    c.ecx = c.esp + 0x1Cu;  // 005F6E91 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005F6E9A);  // 005F6E95 call 0x0011EB50
    Push(c, 0x0u);  // 005F6E9A push 0x00
    Push(c, 0x0u);  // 005F6E9C push 0x00
    Push(c, 0x0u);  // 005F6E9E push 0x00
    c.edx = c.esp + 0x24u;  // 005F6EA0 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005F6EA4 push 0xD786B4C
    Push(c, c.edx);  // 005F6EA9 push edx
    W32(c.esp + 0x7Cu, 0x5u);  // 005F6EAA mov dword ptr [esp+0x7C], 0x05
    CallAt(c, R32(0x9221C4u), 0x005F6EB8);  // 005F6EB2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F6EB8 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005F6EBB lea ecx, [esp+0x18]
    c.ebx = c.eax;  // 005F6EBF mov ebx, eax
    W32(c.esp + 0x68u, c.edi);  // 005F6EC1 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F6ECA);  // 005F6EC5 call 0x0011D640
    Push(c, 0x80D510u);  // 005F6ECA push 0x80D510
    c.ecx = c.esp + 0x30u;  // 005F6ECF lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005F6ED8);  // 005F6ED3 call 0x0011EB50
    W32(c.esp + 0x24u, c.eax);  // 005F6ED8 mov [esp+0x24], eax
    Push(c, 0x80D4E8u);  // 005F6EDC push 0x80D4E8
    c.ecx = c.esp + 0x2Cu;  // 005F6EE1 lea ecx, [esp+0x2C]
    W32(c.esp + 0x6Cu, 0x6u);  // 005F6EE5 mov dword ptr [esp+0x6C], 0x06
    CallAt(c, 0x0011EB50, 0x005F6EF2);  // 005F6EED call 0x0011EB50
    W32(c.esp + 0x20u, c.eax);  // 005F6EF2 mov [esp+0x20], eax
    Push(c, 0x80A378u);  // 005F6EF6 push 0x80A378
    c.ecx = c.esp + 0x14u;  // 005F6EFB lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t(0x7u));  // 005F6EFF mov byte ptr [esp+0x6C], 0x07
    CallAt(c, 0x0011EB50, 0x005F6F09);  // 005F6F04 call 0x0011EB50
    W32(c.esp + 0x1Cu, c.eax);  // 005F6F09 mov [esp+0x1C], eax
    c.eax = c.esp + 0x54u;  // 005F6F0D lea eax, [esp+0x54]
    Push(c, c.ebx);  // 005F6F11 push ebx
    Push(c, c.eax);  // 005F6F12 push eax
    W8(c.esp + 0x70u, uint8_t(0x8u));  // 005F6F13 mov byte ptr [esp+0x70], 0x08
    CallAt(c, R32(0x922BA0u), 0x005F6F1E);  // 005F6F18 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005F6F1E mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 005F6F20 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F6F24 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 005F6F27 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 005F6F2B mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.eax);  // 005F6F2E mov [esp+0x4C], eax
    c.ecx = c.esp + 0x50u;  // 005F6F32 lea ecx, [esp+0x50]
    Push(c, c.ebx);  // 005F6F36 push ebx
    Push(c, c.ecx);  // 005F6F37 push ecx
    CallAt(c, R32(0x922B20u), 0x005F6F3E);  // 005F6F38 call [0x00922B20]
    c.edx = R32(c.eax);  // 005F6F3E mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 005F6F40 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F6F44 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 005F6F47 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F6F4B mov edx, [eax+0x08]
    Push(c, c.ebp);  // 005F6F4E push ebp
    c.eax = c.esp + 0x50u;  // 005F6F4F lea eax, [esp+0x50]
    Push(c, c.eax);  // 005F6F53 push eax
    c.eax = R32(c.esp + 0x38u);  // 005F6F54 mov eax, [esp+0x38]
    c.ecx = c.esp + 0x48u;  // 005F6F58 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005F6F5C push ecx
    c.ecx = R32(c.esp + 0x38u);  // 005F6F5D mov ecx, [esp+0x38]
    W32(c.esp + 0x54u, c.edx);  // 005F6F61 mov [esp+0x54], edx
    c.edx = R32(c.esp + 0x40u);  // 005F6F65 mov edx, [esp+0x40]
    Push(c, c.edx);  // 005F6F69 push edx
    Push(c, c.eax);  // 005F6F6A push eax
    Push(c, c.ecx);  // 005F6F6B push ecx
    CallAt(c, R32(0x9222FCu), 0x005F6F72);  // 005F6F6C call [0x009222FC]
    c.ebx = c.eax;  // 005F6F72 mov ebx, eax
    c.esp = c.esp + 0x28u;  // 005F6F74 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 005F6F77 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.ebx);  // 005F6F7B mov [esp+0x18], ebx
    W8(c.esp + 0x68u, uint8_t(0x7u));  // 005F6F7F mov byte ptr [esp+0x68], 0x07
    CallAt(c, 0x0011D640, 0x005F6F89);  // 005F6F84 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 005F6F89 lea ecx, [esp+0x28]
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 005F6F8D mov byte ptr [esp+0x68], 0x06
    CallAt(c, 0x0011D640, 0x005F6F97);  // 005F6F92 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 005F6F97 lea ecx, [esp+0x2C]
    W32(c.esp + 0x68u, c.edi);  // 005F6F9B mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F6FA4);  // 005F6F9F call 0x0011D640
    Push(c, 0x80D4E8u);  // 005F6FA4 push 0x80D4E8
    c.ecx = c.esp + 0x30u;  // 005F6FA9 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005F6FB2);  // 005F6FAD call 0x0011EB50
    Push(c, c.ecx);  // 005F6FB2 push ecx
    c.ecx = c.esp;  // 005F6FB3 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005F6FB5 mov [esp+0x2C], esp
    Push(c, c.eax);  // 005F6FB9 push eax
    W32(c.esp + 0x70u, 0x9u);  // 005F6FBA mov dword ptr [esp+0x70], 0x09
    CallAt(c, 0x0011D5E0, 0x005F6FC7);  // 005F6FC2 call 0x0011D5E0
    Push(c, c.ebx);  // 005F6FC7 push ebx
    CallAt(c, R32(0x922B54u), 0x005F6FCE);  // 005F6FC8 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005F6FCE add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 005F6FD1 lea ecx, [esp+0x2C]
    W32(c.esp + 0x68u, c.edi);  // 005F6FD5 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F6FDE);  // 005F6FD9 call 0x0011D640
    Push(c, 0x0u);  // 005F6FDE push 0x00
    CallAt(c, 0x0011E540, 0x005F6FE5);  // 005F6FE0 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005F6FE5 add esp, 0x04
    Push(c, 0x80D4D0u);  // 005F6FE8 push 0x80D4D0
    c.ecx = c.esp + 0x14u;  // 005F6FED lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F6FF6);  // 005F6FF1 call 0x0011EB50
    Push(c, 0x0u);  // 005F6FF6 push 0x00
    Push(c, 0x0u);  // 005F6FF8 push 0x00
    Push(c, 0x0u);  // 005F6FFA push 0x00
    c.edx = c.esp + 0x1Cu;  // 005F6FFC lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005F7000 push 0xD786B4C
    Push(c, c.edx);  // 005F7005 push edx
    W32(c.esp + 0x7Cu, 0xAu);  // 005F7006 mov dword ptr [esp+0x7C], 0x0A
    CallAt(c, R32(0x9221C4u), 0x005F7014);  // 005F700E call [0x009221C4]
    c.ebx = c.eax;  // 005F7014 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 005F7016 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005F7019 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebx);  // 005F701D mov [esp+0x2C], ebx
    W32(c.esp + 0x68u, c.edi);  // 005F7021 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F702A);  // 005F7025 call 0x0011D640
    Push(c, 0x83AB98u);  // 005F702A push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 005F702F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F7038);  // 005F7033 call 0x0011EB50
    c.eax = c.esp + 0x54u;  // 005F7038 lea eax, [esp+0x54]
    Push(c, c.ebx);  // 005F703C push ebx
    Push(c, c.eax);  // 005F703D push eax
    W32(c.esp + 0x70u, 0xBu);  // 005F703E mov dword ptr [esp+0x70], 0x0B
    CallAt(c, R32(0x922B20u), 0x005F704C);  // 005F7046 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F704C mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 005F704E mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F7052 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 005F7055 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 005F7059 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 005F705C push 0x00
    c.ecx = c.esp + 0x48u;  // 005F705E lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005F7062 push ecx
    c.edx = c.esp + 0x20u;  // 005F7063 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005F7067 push edx
    W32(c.esp + 0x58u, c.eax);  // 005F7068 mov [esp+0x58], eax
    CallAt(c, R32(0x9222F0u), 0x005F7072);  // 005F706C call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005F7072 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005F7075 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005F7079 mov ebx, eax
    W32(c.esp + 0x68u, c.edi);  // 005F707B mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7084);  // 005F707F call 0x0011D640
    Push(c, 0x80A378u);  // 005F7084 push 0x80A378
    c.ecx = c.esp + 0x14u;  // 005F7089 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F7092);  // 005F708D call 0x0011EB50
    Push(c, c.ebp);  // 005F7092 push ebp
    c.eax = c.esp + 0x14u;  // 005F7093 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005F7097 push eax
    Push(c, c.ebx);  // 005F7098 push ebx
    W32(c.esp + 0x74u, 0xCu);  // 005F7099 mov dword ptr [esp+0x74], 0x0C
    CallAt(c, R32(0x922548u), 0x005F70A7);  // 005F70A1 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F70A7 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005F70AA lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, c.edi);  // 005F70AE mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F70B7);  // 005F70B2 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 005F70B7 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005F70BB push ecx
    c.edx = c.esp + 0x58u;  // 005F70BC lea edx, [esp+0x58]
    Push(c, c.edx);  // 005F70C0 push edx
    CallAt(c, R32(0x922BA0u), 0x005F70C7);  // 005F70C1 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005F70C7 mov edx, [eax]
    Push(c, c.ecx);  // 005F70C9 push ecx
    c.ecx = c.esp;  // 005F70CA mov ecx, esp
    W32(c.ecx, c.edx);  // 005F70CC mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005F70CE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005F70D1 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005F70D4 mov [ecx+0x04], edx
    Push(c, c.ebx);  // 005F70D7 push ebx
    W32(c.ecx + 0x8u, c.eax);  // 005F70D8 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x005F70E1);  // 005F70DB call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 005F70E1 add esp, 0x10
    Push(c, 0x80A418u);  // 005F70E4 push 0x80A418
    c.ecx = c.esp + 0x30u;  // 005F70E9 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005F70F2);  // 005F70ED call 0x0011EB50
    Push(c, c.ecx);  // 005F70F2 push ecx
    c.ecx = c.esp;  // 005F70F3 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005F70F5 mov [esp+0x2C], esp
    Push(c, c.eax);  // 005F70F9 push eax
    W32(c.esp + 0x70u, 0xDu);  // 005F70FA mov dword ptr [esp+0x70], 0x0D
    CallAt(c, 0x0011D5E0, 0x005F7107);  // 005F7102 call 0x0011D5E0
    Push(c, c.ebx);  // 005F7107 push ebx
    CallAt(c, R32(0x922B54u), 0x005F710E);  // 005F7108 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005F710E add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 005F7111 lea ecx, [esp+0x2C]
    W32(c.esp + 0x68u, c.edi);  // 005F7115 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F711E);  // 005F7119 call 0x0011D640
    Push(c, 0x186A0u);  // 005F711E push 0x186A0
    Push(c, c.esi);  // 005F7123 push esi
    CallAt(c, R32(0x922B94u), 0x005F712A);  // 005F7124 call [0x00922B94]
    Push(c, 0xCu);  // 005F712A push 0x0C
    CallAt(c, R32(0x922928u), 0x005F7132);  // 005F712C call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005F7132 add esp, 0x0C
    ua = c.eax;
    c.ebp = 0x5BC9D0u;  // 005F7137 mov ebp, 0x5BC9D0
    if (ua != 0) {  // 005F713C jz 0x005F714C
        W32(c.eax, 0x7F5BA0u);  // 005F713E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 005F7144 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 005F7147 mov [eax+0x08], esi
        goto loc_005F714E;  // 005F714A jmp 0x005F714E
    }
    c.eax = 0u;  // 005F714C xor eax, eax
loc_005F714E:
    Push(c, 0x0u);  // 005F714E push 0x00
    Push(c, c.eax);  // 005F7150 push eax
    Push(c, c.esi);  // 005F7151 push esi
    Push(c, 0x0u);  // 005F7152 push 0x00
    Push(c, 0x0u);  // 005F7154 push 0x00
    Push(c, 0x0u);  // 005F7156 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F715E);  // 005F7158 call [0x0092216C]
    c.ebx = R32(c.esp + 0x30u);  // 005F715E mov ebx, [esp+0x30]
    Push(c, 0x186A0u);  // 005F7162 push 0x186A0
    Push(c, c.ebx);  // 005F7167 push ebx
    CallAt(c, R32(0x922B94u), 0x005F716E);  // 005F7168 call [0x00922B94]
    Push(c, 0xCu);  // 005F716E push 0x0C
    CallAt(c, R32(0x922928u), 0x005F7176);  // 005F7170 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 005F7176 add esp, 0x24
    if (c.eax != 0) {  // 005F717B jz 0x005F718B
        W32(c.eax, 0x7F5BA0u);  // 005F717D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 005F7183 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.ebx);  // 005F7186 mov [eax+0x08], ebx
        goto loc_005F718D;  // 005F7189 jmp 0x005F718D
    }
    c.eax = 0u;  // 005F718B xor eax, eax
loc_005F718D:
    Push(c, 0x0u);  // 005F718D push 0x00
    Push(c, c.eax);  // 005F718F push eax
    Push(c, c.ebx);  // 005F7190 push ebx
    Push(c, 0x0u);  // 005F7191 push 0x00
    Push(c, 0x0u);  // 005F7193 push 0x00
    Push(c, 0x0u);  // 005F7195 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F719D);  // 005F7197 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005F719D add esp, 0x18
    Push(c, 0x82DDA8u);  // 005F71A0 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 005F71A5 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F71AE);  // 005F71A9 call 0x0011EB50
    c.ebx = 0xEu;  // 005F71AE mov ebx, 0x0E
    Push(c, 0x80D4BCu);  // 005F71B3 push 0x80D4BC
    c.ecx = c.esp + 0x14u;  // 005F71B8 lea ecx, [esp+0x14]
    W32(c.esp + 0x6Cu, c.ebx);  // 005F71BC mov [esp+0x6C], ebx
    CallAt(c, 0x0011EB50, 0x005F71C5);  // 005F71C0 call 0x0011EB50
    Push(c, 0x0u);  // 005F71C5 push 0x00
    Push(c, 0x0u);  // 005F71C7 push 0x00
    c.ecx = c.esp + 0x24u;  // 005F71C9 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005F71CD push ecx
    c.edx = c.esp + 0x1Cu;  // 005F71CE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005F71D2 push edx
    W8(c.esp + 0x78u, uint8_t(0xFu));  // 005F71D3 mov byte ptr [esp+0x78], 0x0F
    CallAt(c, R32(0x9221D0u), 0x005F71DE);  // 005F71D8 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005F71DE add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005F71E1 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 005F71E5 mov [esp+0x14], eax
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 005F71E9 mov byte ptr [esp+0x68], bl
    CallAt(c, 0x0011D640, 0x005F71F2);  // 005F71ED call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005F71F2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x68u, c.edi);  // 005F71F6 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F71FF);  // 005F71FA call 0x0011D640
    c.eax = c.esp + 0x14u;  // 005F71FF lea eax, [esp+0x14]
    Push(c, c.eax);  // 005F7203 push eax
    Push(c, c.esi);  // 005F7204 push esi
    CallAt(c, R32(0x92287Cu), 0x005F720B);  // 005F7205 call [0x0092287C]
    c.esp = c.esp + 0x8u;  // 005F720B add esp, 0x08
    Push(c, 0x80A5D0u);  // 005F720E push 0x80A5D0
    c.ecx = c.esp + 0x20u;  // 005F7213 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F721C);  // 005F7217 call 0x0011EB50
    Push(c, 0x0u);  // 005F721C push 0x00
    Push(c, 0x0u);  // 005F721E push 0x00
    Push(c, 0x0u);  // 005F7220 push 0x00
    c.ecx = c.esp + 0x28u;  // 005F7222 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 005F7226 push 0xD786B4C
    Push(c, c.ecx);  // 005F722B push ecx
    W32(c.esp + 0x7Cu, 0x10u);  // 005F722C mov dword ptr [esp+0x7C], 0x10
    CallAt(c, R32(0x9221C4u), 0x005F723A);  // 005F7234 call [0x009221C4]
    Push(c, 0x0u);  // 005F723A push 0x00
    Push(c, c.eax);  // 005F723C push eax
    CallAt(c, R32(0x922520u), 0x005F7243);  // 005F723D call [0x00922520]
    c.ebp = c.eax;  // 005F7243 mov ebp, eax
    c.esp = c.esp + 0x1Cu;  // 005F7245 add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 005F7248 lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.ebp);  // 005F724C mov [esp+0x28], ebp
    W32(c.esp + 0x68u, c.edi);  // 005F7250 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7259);  // 005F7254 call 0x0011D640
    Push(c, 0x80CFB4u);  // 005F7259 push 0x80CFB4
    c.ecx = c.esp + 0x30u;  // 005F725E lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005F7267);  // 005F7262 call 0x0011EB50
    Push(c, c.ecx);  // 005F7267 push ecx
    c.ecx = c.esp;  // 005F7268 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005F726A mov [esp+0x28], esp
    Push(c, c.eax);  // 005F726E push eax
    W32(c.esp + 0x70u, 0x11u);  // 005F726F mov dword ptr [esp+0x70], 0x11
    CallAt(c, 0x0011D5E0, 0x005F727C);  // 005F7277 call 0x0011D5E0
    Push(c, c.ebp);  // 005F727C push ebp
    CallAt(c, R32(0x922B54u), 0x005F7283);  // 005F727D call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005F7283 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 005F7286 lea ecx, [esp+0x2C]
    W32(c.esp + 0x68u, c.edi);  // 005F728A mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7293);  // 005F728E call 0x0011D640
    Push(c, 0xCu);  // 005F7293 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F729B);  // 005F7295 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F729B add esp, 0x04
    if (c.eax != 0) {  // 005F72A0 jz 0x005F72B4
        W32(c.eax, 0x7F5BA0u);  // 005F72A2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005F72A8 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.ebp);  // 005F72AF mov [eax+0x08], ebp
        goto loc_005F72B6;  // 005F72B2 jmp 0x005F72B6
    }
    c.eax = 0u;  // 005F72B4 xor eax, eax
loc_005F72B6:
    Push(c, 0x0u);  // 005F72B6 push 0x00
    Push(c, c.eax);  // 005F72B8 push eax
    Push(c, c.ebp);  // 005F72B9 push ebp
    Push(c, 0x0u);  // 005F72BA push 0x00
    Push(c, 0x0u);  // 005F72BC push 0x00
    Push(c, 0x0u);  // 005F72BE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F72C6);  // 005F72C0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005F72C6 add esp, 0x18
    Push(c, 0x80D4A8u);  // 005F72C9 push 0x80D4A8
    c.ecx = c.esp + 0x20u;  // 005F72CE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F72D7);  // 005F72D2 call 0x0011EB50
    Push(c, 0x0u);  // 005F72D7 push 0x00
    Push(c, 0x0u);  // 005F72D9 push 0x00
    Push(c, 0x0u);  // 005F72DB push 0x00
    c.edx = c.esp + 0x28u;  // 005F72DD lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 005F72E1 push 0xD786B4C
    Push(c, c.edx);  // 005F72E6 push edx
    W32(c.esp + 0x7Cu, 0x12u);  // 005F72E7 mov dword ptr [esp+0x7C], 0x12
    CallAt(c, R32(0x9221C4u), 0x005F72F5);  // 005F72EF call [0x009221C4]
    Push(c, 0x0u);  // 005F72F5 push 0x00
    Push(c, c.eax);  // 005F72F7 push eax
    CallAt(c, R32(0x922520u), 0x005F72FE);  // 005F72F8 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 005F72FE add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 005F7301 lea ecx, [esp+0x1C]
    c.ebx = c.eax;  // 005F7305 mov ebx, eax
    W32(c.esp + 0x68u, c.edi);  // 005F7307 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7310);  // 005F730B call 0x0011D640
    Push(c, 0x80CFC0u);  // 005F7310 push 0x80CFC0
    c.ecx = c.esp + 0x30u;  // 005F7315 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005F731E);  // 005F7319 call 0x0011EB50
    Push(c, c.ecx);  // 005F731E push ecx
    c.ecx = c.esp;  // 005F731F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005F7321 mov [esp+0x28], esp
    Push(c, c.eax);  // 005F7325 push eax
    W32(c.esp + 0x70u, 0x13u);  // 005F7326 mov dword ptr [esp+0x70], 0x13
    CallAt(c, 0x0011D5E0, 0x005F7333);  // 005F732E call 0x0011D5E0
    Push(c, c.ebx);  // 005F7333 push ebx
    CallAt(c, R32(0x922B54u), 0x005F733A);  // 005F7334 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005F733A add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 005F733D lea ecx, [esp+0x2C]
    W32(c.esp + 0x68u, c.edi);  // 005F7341 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F734A);  // 005F7345 call 0x0011D640
    Push(c, 0xCu);  // 005F734A push 0x0C
    CallAt(c, R32(0x922928u), 0x005F7352);  // 005F734C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F7352 add esp, 0x04
    if (c.eax != 0) {  // 005F7357 jz 0x005F736B
        W32(c.eax, 0x7F5BA0u);  // 005F7359 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005F735F mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.ebx);  // 005F7366 mov [eax+0x08], ebx
        goto loc_005F736D;  // 005F7369 jmp 0x005F736D
    }
    c.eax = 0u;  // 005F736B xor eax, eax
loc_005F736D:
    Push(c, 0x0u);  // 005F736D push 0x00
    Push(c, c.eax);  // 005F736F push eax
    Push(c, c.ebx);  // 005F7370 push ebx
    Push(c, 0x0u);  // 005F7371 push 0x00
    Push(c, 0x0u);  // 005F7373 push 0x00
    Push(c, 0x0u);  // 005F7375 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F737D);  // 005F7377 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005F737D add esp, 0x18
    Push(c, 0x80D49Cu);  // 005F7380 push 0x80D49C
    c.ecx = c.esp + 0x20u;  // 005F7385 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F738E);  // 005F7389 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005F738E movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x1Cu;  // 005F7396 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005F739A push eax
    c.ecx = c.esp + 0x34u;  // 005F739B lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005F739F push ecx
    Push(c, c.esi);  // 005F73A0 push esi
    W32(c.esp + 0x74u, 0x14u);  // 005F73A1 mov dword ptr [esp+0x74], 0x14
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F73A9 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F73AF movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F73B5 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005F73C1);  // 005F73BB call [0x0092261C]
    c.edx = R32(c.esp + 0x3Cu);  // 005F73C1 mov edx, [esp+0x3C]
    c.ecx = R32(c.esp + 0x44u);  // 005F73C5 mov ecx, [esp+0x44]
    c.eax = R32(c.esp + 0x40u);  // 005F73C9 mov eax, [esp+0x40]
    W32(c.esp + 0x48u, c.edx);  // 005F73CD mov [esp+0x48], edx
    c.edx = R32(0x921EBCu);  // 005F73D1 mov edx, [0x00921EBC]
    W32(c.esp + 0x50u, c.ecx);  // 005F73D7 mov [esp+0x50], ecx
    c.ecx = c.esp + 0x48u;  // 005F73DB lea ecx, [esp+0x48]
    W32(c.esp + 0x4Cu, c.eax);  // 005F73DF mov [esp+0x4C], eax
    c.eax = R32(c.edx + 0x7F8u);  // 005F73E3 mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 005F73E9 push ecx
    Push(c, c.eax);  // 005F73EA push eax
    CallAt(c, R32(0x9227F4u), 0x005F73F1);  // 005F73EB call [0x009227F4]
    c.esp = c.esp + 0x14u;  // 005F73F1 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005F73F4 lea ecx, [esp+0x1C]
    W32(c.esp + 0x68u, c.edi);  // 005F73F8 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7401);  // 005F73FC call 0x0011D640
    c.eax = 0x36B1A5u;  // 005F7401 mov eax, 0x36B1A5
    Push(c, c.eax);  // 005F7406 push eax
    Push(c, c.ecx);  // 005F7407 push ecx
    c.eax = c.esp;  // 005F7408 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005F740A mov [esp+0x34], esp
    W32(c.eax, c.ebp);  // 005F740E mov [eax], ebp
    CallAt(c, 0x001AD3F0, 0x005F7415);  // 005F7410 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 005F7415 add esp, 0x08
    c.eax = 0x36B1A5u;  // 005F7418 mov eax, 0x36B1A5
    Push(c, c.eax);  // 005F741D push eax
    Push(c, c.ecx);  // 005F741E push ecx
    c.eax = c.esp;  // 005F741F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005F7421 mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 005F7425 mov [eax], ebx
    CallAt(c, 0x001AD3F0, 0x005F742C);  // 005F7427 call 0x001AD3F0
    c.edx = R32(0x921EBCu);  // 005F742C mov edx, [0x00921EBC]
    c.ecx = R32(c.edx + 0x8B4u);  // 005F7432 mov ecx, [edx+0x8B4]
    c.edx = 0u;  // 005F7438 xor edx, edx
    c.eax = 0u;  // 005F743A xor eax, eax
    c.esp = c.esp + 0x8u;  // 005F743C add esp, 0x08
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005F7441 setnle dl
    W32(c.esp + 0x10u, c.eax);  // 005F7444 mov [esp+0x10], eax
    c.ecx = c.edx;  // 005F7448 mov ecx, edx
    if (c.ecx == 0) goto loc_005F74BD;  // 005F744C jz 0x005F74BD
    goto loc_005F7454;  // 005F744E jmp 0x005F7454
loc_005F7450:
    c.eax = R32(c.esp + 0x10u);  // 005F7450 mov eax, [esp+0x10]
loc_005F7454:
    c.ecx = R32(0x921EBCu);  // 005F7454 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x8B4u);  // 005F745A mov edx, [ecx+0x8B4]
    c.ecx = c.ecx + 0x8ACu;  // 005F7460 add ecx, 0x8AC
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x2Cu, c.ecx);  // 005F7468 mov [esp+0x2C], ecx
    if (ua < ub) {  // 005F746C jnb 0x005F7475
        c.ecx = R32(c.ecx);  // 005F746E mov ecx, [ecx]
        c.eax = c.ecx + c.eax * 4;  // 005F7470 lea eax, [ecx+eax*4]
        goto loc_005F748D;  // 005F7473 jmp 0x005F748D
    }
    c.eax = c.eax + 1u;  // 005F7475 inc eax
    c.edx = c.eax + 0x3u;  // 005F7476 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005F7479 push edx
    Push(c, c.eax);  // 005F747A push eax
    CallAt(c, 0x00015A90, 0x005F7480);  // 005F747B call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 005F7480 mov eax, [esp+0x2C]
    c.ecx = R32(c.eax);  // 005F7484 mov ecx, [eax]
    c.edx = R32(c.esp + 0x10u);  // 005F7486 mov edx, [esp+0x10]
    c.eax = c.ecx + c.edx * 4;  // 005F748A lea eax, [ecx+edx*4]
loc_005F748D:
    c.eax = R32(c.eax);  // 005F748D mov eax, [eax]
    Push(c, 0x1u);  // 005F748F push 0x01
    Push(c, c.eax);  // 005F7491 push eax
    CallAt(c, R32(0x922D14u), 0x005F7498);  // 005F7492 call [0x00922D14]
    c.ecx = R32(c.esp + 0x18u);  // 005F7498 mov ecx, [esp+0x18]
    c.edx = R32(0x921EBCu);  // 005F749C mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8B4u);  // 005F74A2 mov eax, [edx+0x8B4]
    c.esp = c.esp + 0x8u;  // 005F74A8 add esp, 0x08
    c.ecx = c.ecx + 1u;  // 005F74AB inc ecx
    c.edx = 0u;  // 005F74AC xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005F74B0 setl dl
    W32(c.esp + 0x10u, c.ecx);  // 005F74B3 mov [esp+0x10], ecx
    c.eax = c.edx;  // 005F74B7 mov eax, edx
    if (c.eax != 0) goto loc_005F7450;  // 005F74BB jnz 0x005F7450
loc_005F74BD:
    Push(c, 0x7F5C28u);  // 005F74BD push 0x7F5C28
    c.ecx = c.esp + 0x20u;  // 005F74C2 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F74CB);  // 005F74C6 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005F74CB xorps xmm0, xmm0
    c.eax = c.esp + 0x1Cu;  // 005F74CE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005F74D2 push eax
    c.ecx = c.esp + 0x34u;  // 005F74D3 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005F74D7 push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F74D8 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005F74DE movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005F74E4 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005F74EA movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 005F74F2 push esi
    W32(c.esp + 0x74u, 0x15u);  // 005F74F3 mov dword ptr [esp+0x74], 0x15
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F74FB movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F7501 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F7507 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005F7513);  // 005F750D call [0x0092261C]
    c.edx = R32(c.esp + 0x3Cu);  // 005F7513 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 005F7517 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 005F751B mov ecx, [esp+0x44]
    W32(c.esp + 0x54u, c.edx);  // 005F751F mov [esp+0x54], edx
    Push(c, 0x1u);  // 005F7523 push 0x01
    c.edx = c.esp + 0x4Cu;  // 005F7525 lea edx, [esp+0x4C]
    W32(c.esp + 0x5Cu, c.eax);  // 005F7529 mov [esp+0x5C], eax
    Push(c, c.edx);  // 005F752D push edx
    c.eax = c.esp + 0x5Cu;  // 005F752E lea eax, [esp+0x5C]
    Push(c, c.eax);  // 005F7532 push eax
    Push(c, c.ebp);  // 005F7533 push ebp
    W32(c.esp + 0x6Cu, c.ecx);  // 005F7534 mov [esp+0x6C], ecx
    CallAt(c, R32(0x9226F8u), 0x005F753E);  // 005F7538 call [0x009226F8]
    c.esp = c.esp + 0x1Cu;  // 005F753E add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 005F7541 lea ecx, [esp+0x1C]
    W32(c.esp + 0x68u, c.edi);  // 005F7545 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F754E);  // 005F7549 call 0x0011D640
    Push(c, 0x7F5C28u);  // 005F754E push 0x7F5C28
    c.ecx = c.esp + 0x20u;  // 005F7553 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F755C);  // 005F7557 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005F755C xorps xmm0, xmm0
    Push(c, 0x0u);  // 005F755F push 0x00
    c.ecx = c.esp + 0x4Cu;  // 005F7561 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005F7565 push ecx
    c.edx = c.esp + 0x44u;  // 005F7566 lea edx, [esp+0x44]
    Push(c, c.edx);  // 005F756A push edx
    c.eax = c.esp + 0x28u;  // 005F756B lea eax, [esp+0x28]
    Push(c, c.eax);  // 005F756F push eax
    Push(c, c.esi);  // 005F7570 push esi
    Push(c, c.ebp);  // 005F7571 push ebp
    W32(c.esp + 0x80u, 0x16u);  // 005F7572 mov dword ptr [esp+0x80], 0x16
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005F757D movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005F7583 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005F7589 movss [esp+0x68], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005F758F movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005F7595 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005F759B movss [esp+0x5C], xmm0
    CallAt(c, R32(0x9224F4u), 0x005F75A7);  // 005F75A1 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005F75A7 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 005F75AA lea ecx, [esp+0x1C]
    W32(c.esp + 0x68u, c.edi);  // 005F75AE mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F75B7);  // 005F75B2 call 0x0011D640
    Push(c, 0x7FA47Cu);  // 005F75B7 push 0x7FA47C
    c.ecx = c.esp + 0x20u;  // 005F75BC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F75C5);  // 005F75C0 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005F75C5 xorps xmm0, xmm0
    c.ecx = c.esp + 0x1Cu;  // 005F75C8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F75CC push ecx
    c.edx = c.esp + 0x34u;  // 005F75CD lea edx, [esp+0x34]
    Push(c, c.edx);  // 005F75D1 push edx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005F75D2 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005F75D8 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005F75DE movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005F75E4 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 005F75EC push esi
    W32(c.esp + 0x74u, 0x17u);  // 005F75ED mov dword ptr [esp+0x74], 0x17
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F75F5 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F75FB movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F7601 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005F760D);  // 005F7607 call [0x0092261C]
    c.eax = R32(c.esp + 0x3Cu);  // 005F760D mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 005F7611 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 005F7615 mov edx, [esp+0x44]
    W32(c.esp + 0x48u, c.eax);  // 005F7619 mov [esp+0x48], eax
    Push(c, 0x1u);  // 005F761D push 0x01
    c.eax = c.esp + 0x58u;  // 005F761F lea eax, [esp+0x58]
    W32(c.esp + 0x50u, c.ecx);  // 005F7623 mov [esp+0x50], ecx
    Push(c, c.eax);  // 005F7627 push eax
    c.ecx = c.esp + 0x50u;  // 005F7628 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005F762C push ecx
    Push(c, c.ebx);  // 005F762D push ebx
    W32(c.esp + 0x60u, c.edx);  // 005F762E mov [esp+0x60], edx
    CallAt(c, R32(0x9226F8u), 0x005F7638);  // 005F7632 call [0x009226F8]
    c.esp = c.esp + 0x1Cu;  // 005F7638 add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 005F763B lea ecx, [esp+0x1C]
    W32(c.esp + 0x68u, c.edi);  // 005F763F mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7648);  // 005F7643 call 0x0011D640
    Push(c, 0x7FA47Cu);  // 005F7648 push 0x7FA47C
    c.ecx = c.esp + 0x20u;  // 005F764D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F7656);  // 005F7651 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005F7656 xorps xmm0, xmm0
    Push(c, 0x0u);  // 005F7659 push 0x00
    c.edx = c.esp + 0x4Cu;  // 005F765B lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005F765F push edx
    c.eax = c.esp + 0x44u;  // 005F7660 lea eax, [esp+0x44]
    Push(c, c.eax);  // 005F7664 push eax
    c.ecx = c.esp + 0x28u;  // 005F7665 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005F7669 push ecx
    Push(c, c.esi);  // 005F766A push esi
    Push(c, c.ebx);  // 005F766B push ebx
    W32(c.esp + 0x80u, 0x18u);  // 005F766C mov dword ptr [esp+0x80], 0x18
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005F7677 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005F767D movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005F7683 movss [esp+0x68], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005F7689 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005F768F movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005F7695 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x9224F4u), 0x005F76A1);  // 005F769B call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005F76A1 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 005F76A4 lea ecx, [esp+0x1C]
    W32(c.esp + 0x68u, c.edi);  // 005F76A8 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F76B1);  // 005F76AC call 0x0011D640
    Push(c, 0x7FC0BCu);  // 005F76B1 push 0x7FC0BC
    c.ecx = c.esp + 0x20u;  // 005F76B6 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F76BF);  // 005F76BA call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005F76BF xorps xmm0, xmm0
    c.edx = c.esp + 0x1Cu;  // 005F76C2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005F76C6 push edx
    c.eax = c.esp + 0x34u;  // 005F76C7 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005F76CB push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005F76CC movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005F76D2 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005F76D8 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005F76DE movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 005F76E6 push esi
    W32(c.esp + 0x74u, 0x19u);  // 005F76E7 mov dword ptr [esp+0x74], 0x19
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F76EF movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F76F5 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F76FB movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005F7707);  // 005F7701 call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 005F7707 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 005F770B mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 005F770F mov eax, [esp+0x44]
    W32(c.esp + 0x48u, c.ecx);  // 005F7713 mov [esp+0x48], ecx
    c.ecx = R32(0x921EBCu);  // 005F7717 mov ecx, [0x00921EBC]
    W32(c.esp + 0x4Cu, c.edx);  // 005F771D mov [esp+0x4C], edx
    Push(c, 0x1u);  // 005F7721 push 0x01
    W32(c.esp + 0x54u, c.eax);  // 005F7723 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0x864u);  // 005F7727 mov eax, [ecx+0x864]
    c.edx = c.esp + 0x58u;  // 005F772D lea edx, [esp+0x58]
    Push(c, c.edx);  // 005F7731 push edx
    c.ecx = c.esp + 0x50u;  // 005F7732 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005F7736 push ecx
    Push(c, c.eax);  // 005F7737 push eax
    CallAt(c, R32(0x9226F8u), 0x005F773E);  // 005F7738 call [0x009226F8]
    c.esp = c.esp + 0x1Cu;  // 005F773E add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 005F7741 lea ecx, [esp+0x1C]
    W32(c.esp + 0x68u, c.edi);  // 005F7745 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F774E);  // 005F7749 call 0x0011D640
    Push(c, 0x7FC0BCu);  // 005F774E push 0x7FC0BC
    c.ecx = c.esp + 0x20u;  // 005F7753 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F775C);  // 005F7757 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005F775C xorps xmm0, xmm0
    c.edx = R32(0x921EBCu);  // 005F775F mov edx, [0x00921EBC]
    Push(c, 0x0u);  // 005F7765 push 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005F7767 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005F776D movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005F7773 movss [esp+0x54], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F7779 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F777F movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005F7785 movss [esp+0x48], xmm0
    c.eax = R32(c.edx + 0x864u);  // 005F778B mov eax, [edx+0x864]
    c.ecx = c.esp + 0x4Cu;  // 005F7791 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005F7795 push ecx
    c.edx = c.esp + 0x44u;  // 005F7796 lea edx, [esp+0x44]
    Push(c, c.edx);  // 005F779A push edx
    c.ecx = c.esp + 0x28u;  // 005F779B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005F779F push ecx
    Push(c, c.esi);  // 005F77A0 push esi
    Push(c, c.eax);  // 005F77A1 push eax
    W32(c.esp + 0x80u, 0x1Au);  // 005F77A2 mov dword ptr [esp+0x80], 0x1A
    CallAt(c, R32(0x9224F4u), 0x005F77B3);  // 005F77AD call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005F77B3 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 005F77B6 lea ecx, [esp+0x1C]
    W32(c.esp + 0x68u, c.edi);  // 005F77BA mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F77C3);  // 005F77BE call 0x0011D640
    Push(c, 0x7F5C08u);  // 005F77C3 push 0x7F5C08
    c.ecx = c.esp + 0x20u;  // 005F77C8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F77D1);  // 005F77CC call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005F77D1 xorps xmm0, xmm0
    c.edx = c.esp + 0x1Cu;  // 005F77D4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005F77D8 push edx
    c.eax = c.esp + 0x34u;  // 005F77D9 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005F77DD push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005F77DE movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005F77E4 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005F77EA movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005F77F0 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 005F77F8 push esi
    W32(c.esp + 0x74u, 0x1Bu);  // 005F77F9 mov dword ptr [esp+0x74], 0x1B
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F7801 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F7807 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F780D movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005F7819);  // 005F7813 call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 005F7819 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 005F781D mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 005F7821 mov eax, [esp+0x44]
    W32(c.esp + 0x48u, c.ecx);  // 005F7825 mov [esp+0x48], ecx
    c.ecx = R32(0x921EBCu);  // 005F7829 mov ecx, [0x00921EBC]
    W32(c.esp + 0x4Cu, c.edx);  // 005F782F mov [esp+0x4C], edx
    Push(c, 0x1u);  // 005F7833 push 0x01
    W32(c.esp + 0x54u, c.eax);  // 005F7835 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0x8B8u);  // 005F7839 mov eax, [ecx+0x8B8]
    c.edx = c.esp + 0x58u;  // 005F783F lea edx, [esp+0x58]
    Push(c, c.edx);  // 005F7843 push edx
    c.ecx = c.esp + 0x50u;  // 005F7844 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005F7848 push ecx
    Push(c, c.eax);  // 005F7849 push eax
    CallAt(c, R32(0x9226F8u), 0x005F7850);  // 005F784A call [0x009226F8]
    c.esp = c.esp + 0x1Cu;  // 005F7850 add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 005F7853 lea ecx, [esp+0x1C]
    W32(c.esp + 0x68u, c.edi);  // 005F7857 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7860);  // 005F785B call 0x0011D640
    Push(c, 0x7F5C08u);  // 005F7860 push 0x7F5C08
    c.ecx = c.esp + 0x20u;  // 005F7865 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F786E);  // 005F7869 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005F786E xorps xmm0, xmm0
    c.edx = R32(0x921EBCu);  // 005F7871 mov edx, [0x00921EBC]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005F7877 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005F787D movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005F7883 movss [esp+0x50], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F7889 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F788F movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F7895 movss [esp+0x44], xmm0
    c.eax = R32(c.edx + 0x8B8u);  // 005F789B mov eax, [edx+0x8B8]
    W32(c.esp + 0x68u, 0x1Cu);  // 005F78A1 mov dword ptr [esp+0x68], 0x1C
    Push(c, 0x0u);  // 005F78A9 push 0x00
    c.ecx = c.esp + 0x4Cu;  // 005F78AB lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005F78AF push ecx
    c.edx = c.esp + 0x44u;  // 005F78B0 lea edx, [esp+0x44]
    Push(c, c.edx);  // 005F78B4 push edx
    c.ecx = c.esp + 0x28u;  // 005F78B5 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005F78B9 push ecx
    Push(c, c.esi);  // 005F78BA push esi
    Push(c, c.eax);  // 005F78BB push eax
    CallAt(c, R32(0x9224F4u), 0x005F78C2);  // 005F78BC call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005F78C2 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 005F78C5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x68u, c.edi);  // 005F78C9 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F78D2);  // 005F78CD call 0x0011D640
    Push(c, 0x7FC094u);  // 005F78D2 push 0x7FC094
    c.ecx = c.esp + 0x20u;  // 005F78D7 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F78E0);  // 005F78DB call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005F78E0 xorps xmm0, xmm0
    c.edx = c.esp + 0x1Cu;  // 005F78E3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005F78E7 push edx
    c.eax = c.esp + 0x34u;  // 005F78E8 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005F78EC push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005F78ED movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005F78F3 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005F78F9 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005F78FF movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 005F7907 push esi
    W32(c.esp + 0x74u, 0x1Du);  // 005F7908 mov dword ptr [esp+0x74], 0x1D
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F7910 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F7916 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F791C movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005F7928);  // 005F7922 call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 005F7928 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 005F792C mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 005F7930 mov eax, [esp+0x44]
    W32(c.esp + 0x48u, c.ecx);  // 005F7934 mov [esp+0x48], ecx
    c.ecx = R32(0x921EBCu);  // 005F7938 mov ecx, [0x00921EBC]
    W32(c.esp + 0x4Cu, c.edx);  // 005F793E mov [esp+0x4C], edx
    Push(c, 0x1u);  // 005F7942 push 0x01
    W32(c.esp + 0x54u, c.eax);  // 005F7944 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0x848u);  // 005F7948 mov eax, [ecx+0x848]
    c.edx = c.esp + 0x58u;  // 005F794E lea edx, [esp+0x58]
    Push(c, c.edx);  // 005F7952 push edx
    c.ecx = c.esp + 0x50u;  // 005F7953 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005F7957 push ecx
    Push(c, c.eax);  // 005F7958 push eax
    CallAt(c, R32(0x9226F8u), 0x005F795F);  // 005F7959 call [0x009226F8]
    c.esp = c.esp + 0x1Cu;  // 005F795F add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 005F7962 lea ecx, [esp+0x1C]
    W32(c.esp + 0x68u, c.edi);  // 005F7966 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F796F);  // 005F796A call 0x0011D640
    Push(c, 0x7FC094u);  // 005F796F push 0x7FC094
    c.ecx = c.esp + 0x20u;  // 005F7974 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F797D);  // 005F7978 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005F797D xorps xmm0, xmm0
    c.edx = R32(0x921EBCu);  // 005F7980 mov edx, [0x00921EBC]
    Push(c, 0x0u);  // 005F7986 push 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005F7988 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005F798E movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005F7994 movss [esp+0x54], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F799A movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F79A0 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005F79A6 movss [esp+0x48], xmm0
    c.eax = R32(c.edx + 0x848u);  // 005F79AC mov eax, [edx+0x848]
    c.ecx = c.esp + 0x4Cu;  // 005F79B2 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005F79B6 push ecx
    c.edx = c.esp + 0x44u;  // 005F79B7 lea edx, [esp+0x44]
    Push(c, c.edx);  // 005F79BB push edx
    c.ecx = c.esp + 0x28u;  // 005F79BC lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005F79C0 push ecx
    Push(c, c.esi);  // 005F79C1 push esi
    Push(c, c.eax);  // 005F79C2 push eax
    W32(c.esp + 0x80u, 0x1Eu);  // 005F79C3 mov dword ptr [esp+0x80], 0x1E
    CallAt(c, R32(0x9224F4u), 0x005F79D4);  // 005F79CE call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005F79D4 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 005F79D7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x68u, c.edi);  // 005F79DB mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F79E4);  // 005F79DF call 0x0011D640
    Push(c, 0x7F5BF8u);  // 005F79E4 push 0x7F5BF8
    c.ecx = c.esp + 0x20u;  // 005F79E9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F79F2);  // 005F79ED call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005F79F2 xorps xmm0, xmm0
    c.edx = c.esp + 0x1Cu;  // 005F79F5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005F79F9 push edx
    c.eax = c.esp + 0x34u;  // 005F79FA lea eax, [esp+0x34]
    Push(c, c.eax);  // 005F79FE push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005F79FF movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005F7A05 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005F7A0B movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005F7A11 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 005F7A19 push esi
    W32(c.esp + 0x74u, 0x1Fu);  // 005F7A1A mov dword ptr [esp+0x74], 0x1F
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F7A22 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F7A28 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F7A2E movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005F7A3A);  // 005F7A34 call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 005F7A3A mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 005F7A3E mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 005F7A42 mov eax, [esp+0x44]
    W32(c.esp + 0x48u, c.ecx);  // 005F7A46 mov [esp+0x48], ecx
    c.ecx = R32(0x921EBCu);  // 005F7A4A mov ecx, [0x00921EBC]
    W32(c.esp + 0x4Cu, c.edx);  // 005F7A50 mov [esp+0x4C], edx
    Push(c, 0x1u);  // 005F7A54 push 0x01
    W32(c.esp + 0x54u, c.eax);  // 005F7A56 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0x840u);  // 005F7A5A mov eax, [ecx+0x840]
    c.edx = c.esp + 0x58u;  // 005F7A60 lea edx, [esp+0x58]
    Push(c, c.edx);  // 005F7A64 push edx
    c.ecx = c.esp + 0x50u;  // 005F7A65 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005F7A69 push ecx
    Push(c, c.eax);  // 005F7A6A push eax
    CallAt(c, R32(0x9226F8u), 0x005F7A71);  // 005F7A6B call [0x009226F8]
    c.esp = c.esp + 0x1Cu;  // 005F7A71 add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 005F7A74 lea ecx, [esp+0x1C]
    W32(c.esp + 0x68u, c.edi);  // 005F7A78 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7A81);  // 005F7A7C call 0x0011D640
    Push(c, 0x7F5BF8u);  // 005F7A81 push 0x7F5BF8
    c.ecx = c.esp + 0x20u;  // 005F7A86 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F7A8F);  // 005F7A8A call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005F7A8F xorps xmm0, xmm0
    c.edx = R32(0x921EBCu);  // 005F7A92 mov edx, [0x00921EBC]
    Push(c, 0x0u);  // 005F7A98 push 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005F7A9A movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005F7AA0 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005F7AA6 movss [esp+0x54], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F7AAC movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F7AB2 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005F7AB8 movss [esp+0x48], xmm0
    c.eax = R32(c.edx + 0x840u);  // 005F7ABE mov eax, [edx+0x840]
    c.ecx = c.esp + 0x4Cu;  // 005F7AC4 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005F7AC8 push ecx
    c.edx = c.esp + 0x44u;  // 005F7AC9 lea edx, [esp+0x44]
    Push(c, c.edx);  // 005F7ACD push edx
    c.ecx = c.esp + 0x28u;  // 005F7ACE lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005F7AD2 push ecx
    Push(c, c.esi);  // 005F7AD3 push esi
    Push(c, c.eax);  // 005F7AD4 push eax
    W32(c.esp + 0x80u, 0x20u);  // 005F7AD5 mov dword ptr [esp+0x80], 0x20
    CallAt(c, R32(0x9224F4u), 0x005F7AE6);  // 005F7AE0 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005F7AE6 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 005F7AE9 lea ecx, [esp+0x1C]
    W32(c.esp + 0x68u, c.edi);  // 005F7AED mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7AF6);  // 005F7AF1 call 0x0011D640
    Push(c, 0x7F5BE8u);  // 005F7AF6 push 0x7F5BE8
    c.ecx = c.esp + 0x14u;  // 005F7AFB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F7B04);  // 005F7AFF call 0x0011EB50
    Push(c, 0x83AB88u);  // 005F7B04 push 0x83AB88
    c.ecx = c.esp + 0x20u;  // 005F7B09 lea ecx, [esp+0x20]
    W32(c.esp + 0x6Cu, 0x21u);  // 005F7B0D mov dword ptr [esp+0x6C], 0x21
    CallAt(c, 0x0011EB50, 0x005F7B1A);  // 005F7B15 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005F7B1A movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 005F7B22 lea edx, [esp+0x10]
    W8(c.esp + 0x68u, uint8_t(0x22u));  // 005F7B26 mov byte ptr [esp+0x68], 0x22
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005F7B2B movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F7B31 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005F7B37 movss [esp+0x38], xmm0
    Push(c, c.edx);  // 005F7B3D push edx
    c.eax = c.esp + 0x34u;  // 005F7B3E lea eax, [esp+0x34]
    Push(c, c.eax);  // 005F7B42 push eax
    Push(c, c.esi);  // 005F7B43 push esi
    CallAt(c, R32(0x92261Cu), 0x005F7B4A);  // 005F7B44 call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 005F7B4A mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 005F7B4E mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 005F7B52 mov eax, [esp+0x44]
    W32(c.esp + 0x54u, c.ecx);  // 005F7B56 mov [esp+0x54], ecx
    Push(c, 0x0u);  // 005F7B5A push 0x00
    c.ecx = c.esp + 0x58u;  // 005F7B5C lea ecx, [esp+0x58]
    W32(c.esp + 0x5Cu, c.edx);  // 005F7B60 mov [esp+0x5C], edx
    Push(c, c.ecx);  // 005F7B64 push ecx
    c.edx = c.esp + 0x30u;  // 005F7B65 lea edx, [esp+0x30]
    Push(c, c.edx);  // 005F7B69 push edx
    W32(c.esp + 0x68u, c.eax);  // 005F7B6A mov [esp+0x68], eax
    CallAt(c, R32(0x9222F0u), 0x005F7B74);  // 005F7B6E call [0x009222F0]
    c.esp = c.esp + 0x18u;  // 005F7B74 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 005F7B77 lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 005F7B7B mov ebp, eax
    W8(c.esp + 0x68u, uint8_t(0x21u));  // 005F7B7D mov byte ptr [esp+0x68], 0x21
    CallAt(c, 0x0011D640, 0x005F7B87);  // 005F7B82 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005F7B87 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, c.edi);  // 005F7B8B mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7B94);  // 005F7B8F call 0x0011D640
    Push(c, 0x838A54u);  // 005F7B94 push 0x838A54
    c.ecx = c.esp + 0x30u;  // 005F7B99 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005F7BA2);  // 005F7B9D call 0x0011EB50
    Push(c, c.ecx);  // 005F7BA2 push ecx
    c.ecx = c.esp;  // 005F7BA3 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005F7BA5 mov [esp+0x28], esp
    Push(c, c.eax);  // 005F7BA9 push eax
    W32(c.esp + 0x70u, 0x23u);  // 005F7BAA mov dword ptr [esp+0x70], 0x23
    CallAt(c, 0x0011D5E0, 0x005F7BB7);  // 005F7BB2 call 0x0011D5E0
    Push(c, c.ebp);  // 005F7BB7 push ebp
    CallAt(c, R32(0x922C44u), 0x005F7BBE);  // 005F7BB8 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005F7BBE add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 005F7BC1 lea ecx, [esp+0x2C]
    W32(c.esp + 0x68u, c.edi);  // 005F7BC5 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7BCE);  // 005F7BC9 call 0x0011D640
    Push(c, 0x80B9A0u);  // 005F7BCE push 0x80B9A0
    c.ecx = c.esp + 0x30u;  // 005F7BD3 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005F7BDC);  // 005F7BD7 call 0x0011EB50
    Push(c, c.ecx);  // 005F7BDC push ecx
    c.ecx = c.esp;  // 005F7BDD mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005F7BDF mov [esp+0x28], esp
    Push(c, c.eax);  // 005F7BE3 push eax
    W32(c.esp + 0x70u, 0x24u);  // 005F7BE4 mov dword ptr [esp+0x70], 0x24
    CallAt(c, 0x0011D5E0, 0x005F7BF1);  // 005F7BEC call 0x0011D5E0
    Push(c, c.ebp);  // 005F7BF1 push ebp
    CallAt(c, R32(0x922B54u), 0x005F7BF8);  // 005F7BF2 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005F7BF8 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 005F7BFB lea ecx, [esp+0x2C]
    W32(c.esp + 0x68u, c.edi);  // 005F7BFF mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7C08);  // 005F7C03 call 0x0011D640
    Push(c, 0x7F5BE8u);  // 005F7C08 push 0x7F5BE8
    c.ecx = c.esp + 0x14u;  // 005F7C0D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F7C16);  // 005F7C11 call 0x0011EB50
    Push(c, 0x7F5BE8u);  // 005F7C16 push 0x7F5BE8
    c.ecx = c.esp + 0x20u;  // 005F7C1B lea ecx, [esp+0x20]
    W32(c.esp + 0x6Cu, 0x25u);  // 005F7C1F mov dword ptr [esp+0x6C], 0x25
    CallAt(c, 0x0011EB50, 0x005F7C2C);  // 005F7C27 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005F7C2C movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 005F7C34 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005F7C38 push eax
    c.ecx = c.esp + 0x34u;  // 005F7C39 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005F7C3D push ecx
    Push(c, c.esi);  // 005F7C3E push esi
    W8(c.esp + 0x74u, uint8_t(0x26u));  // 005F7C3F mov byte ptr [esp+0x74], 0x26
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F7C44 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005F7C4A movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F7C50 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922620u), 0x005F7C5C);  // 005F7C56 call [0x00922620]
    c.edx = R32(c.esp + 0x3Cu);  // 005F7C5C mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 005F7C60 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 005F7C64 mov ecx, [esp+0x44]
    W32(c.esp + 0x54u, c.edx);  // 005F7C68 mov [esp+0x54], edx
    W32(c.esp + 0x58u, c.eax);  // 005F7C6C mov [esp+0x58], eax
    W32(c.esp + 0x5Cu, c.ecx);  // 005F7C70 mov [esp+0x5C], ecx
    c.xmm[0] = X86Xmm{};  // 005F7C74 xorps xmm0, xmm0
    Push(c, 0x0u);  // 005F7C77 push 0x00
    c.edx = c.esp + 0x58u;  // 005F7C79 lea edx, [esp+0x58]
    Push(c, c.edx);  // 005F7C7D push edx
    c.eax = c.esp + 0x50u;  // 005F7C7E lea eax, [esp+0x50]
    Push(c, c.eax);  // 005F7C82 push eax
    c.ecx = c.esp + 0x34u;  // 005F7C83 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005F7C87 push ecx
    Push(c, c.esi);  // 005F7C88 push esi
    Push(c, c.ebp);  // 005F7C89 push ebp
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005F7C8A movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005F7C90 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005F7C96 movss [esp+0x68], xmm0
    CallAt(c, R32(0x9224F4u), 0x005F7CA2);  // 005F7C9C call [0x009224F4]
    c.esp = c.esp + 0x24u;  // 005F7CA2 add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 005F7CA5 lea ecx, [esp+0x1C]
    W8(c.esp + 0x68u, uint8_t(0x25u));  // 005F7CA9 mov byte ptr [esp+0x68], 0x25
    CallAt(c, 0x0011D640, 0x005F7CB3);  // 005F7CAE call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005F7CB3 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, c.edi);  // 005F7CB7 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7CC0);  // 005F7CBB call 0x0011D640
    c.edx = c.esp + 0x54u;  // 005F7CC0 lea edx, [esp+0x54]
    Push(c, c.ebp);  // 005F7CC4 push ebp
    Push(c, c.edx);  // 005F7CC5 push edx
    CallAt(c, R32(0x922B20u), 0x005F7CCC);  // 005F7CC6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F7CCC mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 005F7CCE mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F7CD2 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005F7CD5 mov ecx, [0x00921EBC]
    W32(c.esp + 0x54u, c.edx);  // 005F7CDB mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 005F7CDF mov eax, [eax+0x08]
    c.edx = c.esp + 0x50u;  // 005F7CE2 lea edx, [esp+0x50]
    W32(c.esp + 0x58u, c.eax);  // 005F7CE6 mov [esp+0x58], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 005F7CEA mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 005F7CF0 push edx
    Push(c, c.eax);  // 005F7CF1 push eax
    CallAt(c, R32(0x9227F4u), 0x005F7CF8);  // 005F7CF2 call [0x009227F4]
    c.eax = R32(0x921EBCu);  // 005F7CF8 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005F7CFD mov eax, [eax+0x7F8]
    Push(c, c.ebp);  // 005F7D03 push ebp
    Push(c, c.eax);  // 005F7D04 push eax
    CallAt(c, R32(0x9224FCu), 0x005F7D0B);  // 005F7D05 call [0x009224FC]
    c.ecx = R32(c.esp + 0x40u);  // 005F7D0B mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 005F7D0F push ecx
    CallAt(c, R32(0x922A40u), 0x005F7D16);  // 005F7D10 call [0x00922A40]
    Push(c, c.ebx);  // 005F7D16 push ebx
    CallAt(c, R32(0x922A40u), 0x005F7D1D);  // 005F7D17 call [0x00922A40]
    c.ebp = R32(0x921EBCu);  // 005F7D1D mov ebp, [0x00921EBC]
    c.eax = R32(c.ebp + 0x8B4u);  // 005F7D23 mov eax, [ebp+0x8B4]
    c.edx = 0u;  // 005F7D29 xor edx, edx
    c.esp = c.esp + 0x20u;  // 005F7D2B add esp, 0x20
    c.ebx = 0u;  // 005F7D2E xor ebx, ebx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005F7D32 setnle dl
    c.eax = c.edx;  // 005F7D35 mov eax, edx
    if (c.eax == 0) goto loc_005F7D93;  // 005F7D39 jz 0x005F7D93
    goto loc_005F7D40;  // 005F7D3B jmp 0x005F7D40
loc_005F7D40:
    c.eax = R32(c.ebp + 0x8B4u);  // 005F7D40 mov eax, [ebp+0x8B4]
    c.ebp = c.ebp + 0x8ACu;  // 005F7D46 add ebp, 0x8AC
    if (c.ebx < c.eax) {  // 005F7D4E jnb 0x005F7D58
        c.eax = R32(c.ebp);  // 005F7D50 mov eax, [ebp]
        c.eax = c.eax + c.ebx * 4;  // 005F7D53 lea eax, [eax+ebx*4]
        goto loc_005F7D6D;  // 005F7D56 jmp 0x005F7D6D
    }
    c.eax = c.ebx + 0x1u;  // 005F7D58 lea eax, [ebx+0x01]
    c.ecx = c.eax + 0x3u;  // 005F7D5B lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005F7D5E push ecx
    Push(c, c.eax);  // 005F7D5F push eax
    c.ecx = c.ebp;  // 005F7D60 mov ecx, ebp
    CallAt(c, 0x00015A90, 0x005F7D67);  // 005F7D62 call 0x00015A90
    c.edx = R32(c.ebp);  // 005F7D67 mov edx, [ebp]
    c.eax = c.edx + c.ebx * 4;  // 005F7D6A lea eax, [edx+ebx*4]
loc_005F7D6D:
    c.eax = R32(c.eax);  // 005F7D6D mov eax, [eax]
    Push(c, c.eax);  // 005F7D6F push eax
    CallAt(c, R32(0x922A40u), 0x005F7D76);  // 005F7D70 call [0x00922A40]
    c.ebp = R32(0x921EBCu);  // 005F7D76 mov ebp, [0x00921EBC]
    c.eax = R32(c.ebp + 0x8B4u);  // 005F7D7C mov eax, [ebp+0x8B4]
    c.esp = c.esp + 0x4u;  // 005F7D82 add esp, 0x04
    c.ecx = 0u;  // 005F7D85 xor ecx, ecx
    c.ebx = c.ebx + 1u;  // 005F7D87 inc ebx
    SetLow8(c.ecx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 005F7D8A setl cl
    c.eax = c.ecx;  // 005F7D8D mov eax, ecx
    if (c.eax != 0) goto loc_005F7D40;  // 005F7D91 jnz 0x005F7D40
loc_005F7D93:
    c.ebp = R32(c.ebp + 0x7F8u);  // 005F7D93 mov ebp, [ebp+0x7F8]
    Push(c, 0x0u);  // 005F7D99 push 0x00
    Push(c, c.ebp);  // 005F7D9B push ebp
    CallAt(c, R32(0x922828u), 0x005F7DA2);  // 005F7D9C call [0x00922828]
    c.edx = R32(0x921EBCu);  // 005F7DA2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005F7DA8 mov eax, [edx+0x7F8]
    Push(c, 0x1u);  // 005F7DAE push 0x01
    Push(c, c.eax);  // 005F7DB0 push eax
    CallAt(c, R32(0x922824u), 0x005F7DB7);  // 005F7DB1 call [0x00922824]
    c.eax = R32(0x921EBCu);  // 005F7DB7 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005F7DBC mov eax, [eax+0x7F8]
    Push(c, 0x0u);  // 005F7DC2 push 0x00
    Push(c, c.eax);  // 005F7DC4 push eax
    CallAt(c, R32(0x922820u), 0x005F7DCB);  // 005F7DC5 call [0x00922820]
    c.ecx = R32(0x921EBCu);  // 005F7DCB mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x7F8u);  // 005F7DD1 mov eax, [ecx+0x7F8]
    Push(c, 0x0u);  // 005F7DD7 push 0x00
    Push(c, c.eax);  // 005F7DD9 push eax
    CallAt(c, R32(0x92282Cu), 0x005F7DE0);  // 005F7DDA call [0x0092282C]
    c.edx = R32(0x921EBCu);  // 005F7DE0 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005F7DE6 mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 005F7DEC push 0x00
    Push(c, c.eax);  // 005F7DEE push eax
    CallAt(c, R32(0x922830u), 0x005F7DF5);  // 005F7DEF call [0x00922830]
    Push(c, 0x0u);  // 005F7DF5 push 0x00
    CallAt(c, 0x0011E540, 0x005F7DFC);  // 005F7DF7 call 0x0011E540
    c.esp = c.esp + 0x2Cu;  // 005F7DFC add esp, 0x2C
    Push(c, 0x82DDA8u);  // 005F7DFF push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005F7E04 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F7E0D);  // 005F7E08 call 0x0011EB50
    c.ebx = 0x27u;  // 005F7E0D mov ebx, 0x27
    Push(c, 0x80D488u);  // 005F7E12 push 0x80D488
    c.ecx = c.esp + 0x20u;  // 005F7E17 lea ecx, [esp+0x20]
    W32(c.esp + 0x6Cu, c.ebx);  // 005F7E1B mov [esp+0x6C], ebx
    CallAt(c, 0x0011EB50, 0x005F7E24);  // 005F7E1F call 0x0011EB50
    Push(c, 0x0u);  // 005F7E24 push 0x00
    Push(c, 0x0u);  // 005F7E26 push 0x00
    c.eax = c.esp + 0x18u;  // 005F7E28 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F7E2C push eax
    c.ecx = c.esp + 0x28u;  // 005F7E2D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005F7E31 push ecx
    W8(c.esp + 0x78u, uint8_t(0x28u));  // 005F7E32 mov byte ptr [esp+0x78], 0x28
    CallAt(c, R32(0x9221D0u), 0x005F7E3D);  // 005F7E37 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005F7E3D add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 005F7E40 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 005F7E44 mov [esp+0x14], eax
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 005F7E48 mov byte ptr [esp+0x68], bl
    CallAt(c, 0x0011D640, 0x005F7E51);  // 005F7E4C call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005F7E51 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, c.edi);  // 005F7E55 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7E5E);  // 005F7E59 call 0x0011D640
    Push(c, 0x80D4E8u);  // 005F7E5E push 0x80D4E8
    c.ecx = c.esp + 0x20u;  // 005F7E63 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F7E6C);  // 005F7E67 call 0x0011EB50
    Push(c, 0x0u);  // 005F7E6C push 0x00
    Push(c, 0x0u);  // 005F7E6E push 0x00
    Push(c, 0x0u);  // 005F7E70 push 0x00
    c.edx = c.esp + 0x28u;  // 005F7E72 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 005F7E76 push 0xD786B4C
    Push(c, c.edx);  // 005F7E7B push edx
    W32(c.esp + 0x7Cu, 0x29u);  // 005F7E7C mov dword ptr [esp+0x7C], 0x29
    CallAt(c, R32(0x9221C4u), 0x005F7E8A);  // 005F7E84 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F7E8A add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005F7E8D lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 005F7E91 mov ebp, eax
    W32(c.esp + 0x68u, c.edi);  // 005F7E93 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7E9C);  // 005F7E97 call 0x0011D640
    Push(c, 0x0u);  // 005F7E9C push 0x00
    CallAt(c, 0x0011E540, 0x005F7EA3);  // 005F7E9E call 0x0011E540
    c.eax = c.esp + 0x18u;  // 005F7EA3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F7EA7 push eax
    Push(c, c.ebp);  // 005F7EA8 push ebp
    CallAt(c, R32(0x92287Cu), 0x005F7EAF);  // 005F7EA9 call [0x0092287C]
    Push(c, 0xCu);  // 005F7EAF push 0x0C
    CallAt(c, R32(0x922928u), 0x005F7EB7);  // 005F7EB1 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 005F7EB7 add esp, 0x10
    if (c.eax != 0) {  // 005F7EBC jz 0x005F7ED0
        W32(c.eax, 0x7F5BA0u);  // 005F7EBE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D6230u);  // 005F7EC4 mov dword ptr [eax+0x04], 0x5D6230
        W32(c.eax + 0x8u, c.esi);  // 005F7ECB mov [eax+0x08], esi
        goto loc_005F7ED2;  // 005F7ECE jmp 0x005F7ED2
    }
    c.eax = 0u;  // 005F7ED0 xor eax, eax
loc_005F7ED2:
    Push(c, 0x0u);  // 005F7ED2 push 0x00
    Push(c, c.eax);  // 005F7ED4 push eax
    Push(c, c.esi);  // 005F7ED5 push esi
    Push(c, 0x0u);  // 005F7ED6 push 0x00
    Push(c, 0x0u);  // 005F7ED8 push 0x00
    Push(c, 0x0u);  // 005F7EDA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F7EE2);  // 005F7EDC call [0x0092216C]
    Push(c, 0x3F000000u);  // 005F7EE2 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005F7EEC);  // 005F7EE7 call 0x0011E4F0
    Push(c, c.ebp);  // 005F7EEC push ebp
    CallAt(c, R32(0x922880u), 0x005F7EF3);  // 005F7EED call [0x00922880]
    Push(c, c.esi);  // 005F7EF3 push esi
    CallAt(c, R32(0x922880u), 0x005F7EFA);  // 005F7EF4 call [0x00922880]
    Push(c, 0xCu);  // 005F7EFA push 0x0C
    CallAt(c, R32(0x922928u), 0x005F7F02);  // 005F7EFC call [0x00922928]
    c.ebx = R32(c.esp + 0x40u);  // 005F7F02 mov ebx, [esp+0x40]
    c.esp = c.esp + 0x28u;  // 005F7F06 add esp, 0x28
    if (c.eax != 0) {  // 005F7F0B jz 0x005F7F1F
        W32(c.eax, 0x7F5BA0u);  // 005F7F0D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F1AC0u);  // 005F7F13 mov dword ptr [eax+0x04], 0x5F1AC0
        W32(c.eax + 0x8u, c.ebx);  // 005F7F1A mov [eax+0x08], ebx
        goto loc_005F7F21;  // 005F7F1D jmp 0x005F7F21
    }
    c.eax = 0u;  // 005F7F1F xor eax, eax
loc_005F7F21:
    Push(c, 0x0u);  // 005F7F21 push 0x00
    Push(c, c.eax);  // 005F7F23 push eax
    Push(c, c.ebx);  // 005F7F24 push ebx
    Push(c, 0x0u);  // 005F7F25 push 0x00
    Push(c, 0x0u);  // 005F7F27 push 0x00
    Push(c, 0x0u);  // 005F7F29 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F7F31);  // 005F7F2B call [0x0092216C]
    Push(c, 0xCu);  // 005F7F31 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F7F39);  // 005F7F33 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F7F39 add esp, 0x1C
    if (c.eax != 0) {  // 005F7F3E jz 0x005F7F52
        W32(c.eax, 0x7F5BA0u);  // 005F7F40 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE600u);  // 005F7F46 mov dword ptr [eax+0x04], 0x5BE600
        W32(c.eax + 0x8u, c.ebx);  // 005F7F4D mov [eax+0x08], ebx
        goto loc_005F7F54;  // 005F7F50 jmp 0x005F7F54
    }
    c.eax = 0u;  // 005F7F52 xor eax, eax
loc_005F7F54:
    Push(c, 0x0u);  // 005F7F54 push 0x00
    Push(c, c.eax);  // 005F7F56 push eax
    Push(c, c.ebx);  // 005F7F57 push ebx
    Push(c, 0x0u);  // 005F7F58 push 0x00
    Push(c, 0x0u);  // 005F7F5A push 0x00
    Push(c, 0x0u);  // 005F7F5C push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F7F64);  // 005F7F5E call [0x0092216C]
    Push(c, 0xCu);  // 005F7F64 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F7F6C);  // 005F7F66 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F7F6C add esp, 0x1C
    if (c.eax != 0) {  // 005F7F71 jz 0x005F7F85
        W32(c.eax, 0x7F5BA0u);  // 005F7F73 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D63A0u);  // 005F7F79 mov dword ptr [eax+0x04], 0x5D63A0
        W32(c.eax + 0x8u, c.ebp);  // 005F7F80 mov [eax+0x08], ebp
        goto loc_005F7F87;  // 005F7F83 jmp 0x005F7F87
    }
    c.eax = 0u;  // 005F7F85 xor eax, eax
loc_005F7F87:
    Push(c, 0x0u);  // 005F7F87 push 0x00
    Push(c, c.eax);  // 005F7F89 push eax
    Push(c, c.ebp);  // 005F7F8A push ebp
    Push(c, 0x0u);  // 005F7F8B push 0x00
    Push(c, 0x0u);  // 005F7F8D push 0x00
    Push(c, 0x0u);  // 005F7F8F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F7F97);  // 005F7F91 call [0x0092216C]
    Push(c, 0xCu);  // 005F7F97 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F7F9F);  // 005F7F99 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F7F9F add esp, 0x1C
    if (c.eax != 0) {  // 005F7FA4 jz 0x005F7FB8
        W32(c.eax, 0x7F5BA0u);  // 005F7FA6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE600u);  // 005F7FAC mov dword ptr [eax+0x04], 0x5BE600
        W32(c.eax + 0x8u, c.ebp);  // 005F7FB3 mov [eax+0x08], ebp
        goto loc_005F7FBA;  // 005F7FB6 jmp 0x005F7FBA
    }
    c.eax = 0u;  // 005F7FB8 xor eax, eax
loc_005F7FBA:
    Push(c, 0x0u);  // 005F7FBA push 0x00
    Push(c, c.eax);  // 005F7FBC push eax
    Push(c, c.ebp);  // 005F7FBD push ebp
    Push(c, 0x0u);  // 005F7FBE push 0x00
    Push(c, 0x0u);  // 005F7FC0 push 0x00
    Push(c, 0x0u);  // 005F7FC2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F7FCA);  // 005F7FC4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005F7FCA add esp, 0x18
    Push(c, 0x80A418u);  // 005F7FCD push 0x80A418
    c.ecx = c.esp + 0x20u;  // 005F7FD2 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F7FDB);  // 005F7FD6 call 0x0011EB50
    Push(c, 0x0u);  // 005F7FDB push 0x00
    Push(c, 0x0u);  // 005F7FDD push 0x00
    Push(c, 0x0u);  // 005F7FDF push 0x00
    c.ecx = c.esp + 0x28u;  // 005F7FE1 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 005F7FE5 push 0xD786B4C
    Push(c, c.ecx);  // 005F7FEA push ecx
    W32(c.esp + 0x7Cu, 0x2Au);  // 005F7FEB mov dword ptr [esp+0x7C], 0x2A
    CallAt(c, R32(0x9221C4u), 0x005F7FF9);  // 005F7FF3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F7FF9 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005F7FFC lea ecx, [esp+0x1C]
    c.ebx = c.eax;  // 005F8000 mov ebx, eax
    W32(c.esp + 0x68u, c.edi);  // 005F8002 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F800B);  // 005F8006 call 0x0011D640
    Push(c, 0xCu);  // 005F800B push 0x0C
    CallAt(c, R32(0x922928u), 0x005F8013);  // 005F800D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F8013 add esp, 0x04
    if (c.eax != 0) {  // 005F8018 jz 0x005F802C
        W32(c.eax, 0x7F5BA0u);  // 005F801A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F1AC0u);  // 005F8020 mov dword ptr [eax+0x04], 0x5F1AC0
        W32(c.eax + 0x8u, c.ebx);  // 005F8027 mov [eax+0x08], ebx
        goto loc_005F802E;  // 005F802A jmp 0x005F802E
    }
    c.eax = 0u;  // 005F802C xor eax, eax
loc_005F802E:
    Push(c, 0x0u);  // 005F802E push 0x00
    Push(c, c.eax);  // 005F8030 push eax
    Push(c, c.ebx);  // 005F8031 push ebx
    Push(c, 0x0u);  // 005F8032 push 0x00
    Push(c, 0x0u);  // 005F8034 push 0x00
    Push(c, 0x0u);  // 005F8036 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F803E);  // 005F8038 call [0x0092216C]
    Push(c, 0x0u);  // 005F803E push 0x00
    CallAt(c, 0x0011E540, 0x005F8045);  // 005F8040 call 0x0011E540
    c.esp = c.esp + 0x1Cu;  // 005F8045 add esp, 0x1C
    Push(c, 0x80A404u);  // 005F8048 push 0x80A404
    c.ecx = c.esp + 0x20u;  // 005F804D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F8056);  // 005F8051 call 0x0011EB50
    Push(c, 0x0u);  // 005F8056 push 0x00
    Push(c, 0x0u);  // 005F8058 push 0x00
    Push(c, 0x0u);  // 005F805A push 0x00
    c.edx = c.esp + 0x28u;  // 005F805C lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 005F8060 push 0xD786B4C
    Push(c, c.edx);  // 005F8065 push edx
    W32(c.esp + 0x7Cu, 0x2Bu);  // 005F8066 mov dword ptr [esp+0x7C], 0x2B
    CallAt(c, R32(0x9221C4u), 0x005F8074);  // 005F806E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F8074 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005F8077 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.eax);  // 005F807B mov [esp+0x2C], eax
    W32(c.esp + 0x68u, c.edi);  // 005F807F mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F8088);  // 005F8083 call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 005F8088 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 005F808C push eax
    c.ecx = c.esp + 0x58u;  // 005F808D lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 005F8091 push ecx
    CallAt(c, R32(0x922B20u), 0x005F8098);  // 005F8092 call [0x00922B20]
    c.edx = R32(c.eax);  // 005F8098 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 005F809A mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F809E mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 005F80A1 push 0x00
    Push(c, 0x0u);  // 005F80A3 push 0x00
    W32(c.esp + 0x5Cu, c.ecx);  // 005F80A5 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F80A9 mov edx, [eax+0x08]
    Push(c, 0x42880000u);  // 005F80AC push 0x42880000
    c.eax = c.esp + 0x5Cu;  // 005F80B1 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 005F80B5 push eax
    Push(c, c.ebx);  // 005F80B6 push ebx
    W32(c.esp + 0x6Cu, c.edx);  // 005F80B7 mov [esp+0x6C], edx
    CallAt(c, R32(0x922794u), 0x005F80C1);  // 005F80BB call [0x00922794]
    Push(c, 0xCu);  // 005F80C1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F80C9);  // 005F80C3 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 005F80C9 add esp, 0x20
    if (c.eax != 0) {  // 005F80CE jz 0x005F80E2
        W32(c.eax, 0x7F5BA0u);  // 005F80D0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D63A0u);  // 005F80D6 mov dword ptr [eax+0x04], 0x5D63A0
        W32(c.eax + 0x8u, c.ebx);  // 005F80DD mov [eax+0x08], ebx
        goto loc_005F80E4;  // 005F80E0 jmp 0x005F80E4
    }
    c.eax = 0u;  // 005F80E2 xor eax, eax
loc_005F80E4:
    Push(c, 0x0u);  // 005F80E4 push 0x00
    Push(c, c.eax);  // 005F80E6 push eax
    Push(c, c.ebx);  // 005F80E7 push ebx
    Push(c, 0x0u);  // 005F80E8 push 0x00
    Push(c, 0x0u);  // 005F80EA push 0x00
    Push(c, 0x0u);  // 005F80EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F80F4);  // 005F80EE call [0x0092216C]
    Push(c, 0xCu);  // 005F80F4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F80FC);  // 005F80F6 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F80FC add esp, 0x1C
    if (c.eax != 0) {  // 005F8101 jz 0x005F8115
        W32(c.eax, 0x7F5BA0u);  // 005F8103 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE600u);  // 005F8109 mov dword ptr [eax+0x04], 0x5BE600
        W32(c.eax + 0x8u, c.ebx);  // 005F8110 mov [eax+0x08], ebx
        goto loc_005F8117;  // 005F8113 jmp 0x005F8117
    }
    c.eax = 0u;  // 005F8115 xor eax, eax
loc_005F8117:
    Push(c, 0x0u);  // 005F8117 push 0x00
    Push(c, c.eax);  // 005F8119 push eax
    Push(c, c.ebx);  // 005F811A push ebx
    Push(c, 0x0u);  // 005F811B push 0x00
    Push(c, 0x0u);  // 005F811D push 0x00
    Push(c, 0x0u);  // 005F811F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F8127);  // 005F8121 call [0x0092216C]
    Push(c, 0xCu);  // 005F8127 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F812F);  // 005F8129 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F812F add esp, 0x1C
    ua = c.eax;
    c.edi = 0x5BEF20u;  // 005F8134 mov edi, 0x5BEF20
    if (ua != 0) {  // 005F8139 jz 0x005F8149
        W32(c.eax, 0x7F5BA0u);  // 005F813B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005F8141 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005F8144 mov [eax+0x08], esi
        goto loc_005F814B;  // 005F8147 jmp 0x005F814B
    }
    c.eax = 0u;  // 005F8149 xor eax, eax
loc_005F814B:
    Push(c, 0x0u);  // 005F814B push 0x00
    Push(c, c.eax);  // 005F814D push eax
    Push(c, c.esi);  // 005F814E push esi
    Push(c, 0x0u);  // 005F814F push 0x00
    Push(c, 0x0u);  // 005F8151 push 0x00
    Push(c, 0x0u);  // 005F8153 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F815B);  // 005F8155 call [0x0092216C]
    Push(c, 0xCu);  // 005F815B push 0x0C
    CallAt(c, R32(0x922928u), 0x005F8163);  // 005F815D call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F8163 add esp, 0x1C
    if (c.eax != 0) {  // 005F8168 jz 0x005F8178
        W32(c.eax, 0x7F5BA0u);  // 005F816A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005F8170 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.ebp);  // 005F8173 mov [eax+0x08], ebp
        goto loc_005F817A;  // 005F8176 jmp 0x005F817A
    }
    c.eax = 0u;  // 005F8178 xor eax, eax
loc_005F817A:
    Push(c, 0x0u);  // 005F817A push 0x00
    Push(c, c.eax);  // 005F817C push eax
    Push(c, c.ebp);  // 005F817D push ebp
    Push(c, 0x0u);  // 005F817E push 0x00
    Push(c, 0x0u);  // 005F8180 push 0x00
    Push(c, 0x0u);  // 005F8182 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F818A);  // 005F8184 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005F818A mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005F818F add esp, 0x18
    if (c.eax != 0) {  // 005F8194 jz 0x005F819B
        c.eax = c.eax + 0x4u;  // 005F8196 add eax, 0x04
        goto loc_005F819D;  // 005F8199 jmp 0x005F819D
    }
    c.eax = 0u;  // 005F819B xor eax, eax
loc_005F819D:
    LoadSS(c, 0, R32(0x80D484u));  // 005F819D movss xmm0, dword ptr [0x0080D484]
    c.esi = R32(c.eax);  // 005F81A5 mov esi, [eax]
    Push(c, 0x10u);  // 005F81A7 push 0x10
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005F81A9 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x005F81B5);  // 005F81AF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F81B5 add esp, 0x04
    if (c.eax != 0) {  // 005F81BA jz 0x005F81D5
        c.ecx = R32(c.esp + 0x2Cu);  // 005F81BC mov ecx, [esp+0x2C]
        W32(c.eax, 0x7F4A70u);  // 005F81C0 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x5C9000u);  // 005F81C6 mov dword ptr [eax+0x04], 0x5C9000
        W32(c.eax + 0x8u, c.esi);  // 005F81CD mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005F81D0 mov [eax+0x0C], ecx
        goto loc_005F81D7;  // 005F81D3 jmp 0x005F81D7
    }
    c.eax = 0u;  // 005F81D5 xor eax, eax
loc_005F81D7:
    Push(c, 0x0u);  // 005F81D7 push 0x00
    Push(c, c.eax);  // 005F81D9 push eax
    Push(c, c.esi);  // 005F81DA push esi
    Push(c, 0x0u);  // 005F81DB push 0x00
    Push(c, 0x0u);  // 005F81DD push 0x00
    Push(c, 0x0u);  // 005F81DF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F81E7);  // 005F81E1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x78u);  // 005F81E7 mov ecx, [esp+0x78]
    c.esp = c.esp + 0x18u;  // 005F81EB add esp, 0x18
    c.edi = Pop(c);  // 005F81EE pop edi
    c.esi = Pop(c);  // 005F81EF pop esi
    c.ebp = Pop(c);  // 005F81F0 pop ebp
    W32(c.fs_base, c.ecx);  // 005F81F1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F81F8 pop ebx
    c.esp = c.esp + 0x5Cu;  // 005F81F9 add esp, 0x5C
    return Ret(c);  // 005F81FC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005F4780) { decomp::BroLvl_gela_Event9RangerPatrol_WaitLoop_5F4780(ctx); }
DECOMP_FUNC(005F6CE0) { decomp::BroLvl_gela_Event1Dukws_WaitFramesLoop_5F6CE0(ctx); }
