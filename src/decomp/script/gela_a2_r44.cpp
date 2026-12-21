// script / GELA mission section, agent 2 round 44: gela level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_gela_Event1DukwLanding (005C9EB0): calls the script interface's GScr_GetEntArray ("entDukw_evnt01_A"), ScrWait_NotifyName ("reached_end_node"), the script interface's GScr_MusicPlay, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, the script interface's GScr_GetEntArray ("dukw_driver_spawner") (2 times), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("Saunders"), the script interface's GScr_ForceSpawn, DynArray_Resize, the script interface's GScr_GetEntArray ("Blackburn"), the script interface's GScr_ForceSpawn, DynArray_Resize, Scr_WaitFrames, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, the script interface's GScr_PlaySoundWithNotify ("GEL_E01L08_HAW_DismountMo"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("GEL_E02L01a_HAW_WeNeedToT"), Scr_WaitTill, DynArray_Resize ("active"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddLocalizedWithPosition, DynArray_Resize ("active"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddWithPosition, DynArray_Resize ("active"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddWithPosition, DynArray_Resize ("active"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddWithPosition, the script interface's Scr_SetObjectiveState ("active"), the script interface's Scr_SetObjectiveState ("current") (4 times), the script interface's Objective_ToggleRing, the script interface's GScr_PlaySoundWithNotify ("GEL_E02L01_HAW_KeepMoving"), Scr_WaitTill; threads of BroScr_MagicBulletShieldDefault; in an SEH frame, its script strings released
void BroLvl_gela_Event1DukwLanding(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C9EB0 push 0xFFFFFFFF
    Push(c, 0x34FCB5u);  // 005C9EB2 push 0x34FCB5
    c.eax = R32(c.fs_base);  // 005C9EB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C9EBD push eax
    W32(c.fs_base, c.esp);  // 005C9EBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005C9EC5 sub esp, 0x24
    Push(c, c.ebx);  // 005C9EC8 push ebx
    Push(c, c.ebp);  // 005C9EC9 push ebp
    Push(c, c.esi);  // 005C9ECA push esi
    Push(c, c.edi);  // 005C9ECB push edi
    Push(c, 0x80A5F4u);  // 005C9ECC push 0x80A5F4
    c.ecx = c.esp + 0x14u;  // 005C9ED1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C9EDA);  // 005C9ED5 call 0x0011EB50
    Push(c, 0x0u);  // 005C9EDA push 0x00
    Push(c, 0x0u);  // 005C9EDC push 0x00
    Push(c, 0x0u);  // 005C9EDE push 0x00
    c.eax = c.esp + 0x1Cu;  // 005C9EE0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005C9EE4 push 0xD786B4C
    Push(c, c.eax);  // 005C9EE9 push eax
    W32(c.esp + 0x50u, 0x0u);  // 005C9EEA mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x005C9EF8);  // 005C9EF2 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005C9EF8 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005C9EFB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C9EFE lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005C9F02 mov esi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 005C9F04 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005C9F0D);  // 005C9F08 call 0x0011D640
    Push(c, c.esi);  // 005C9F0D push esi
    CallAt(c, R32(0x922214u), 0x005C9F14);  // 005C9F0E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005C9F14 add esp, 0x04
    if (c.eax == 0) goto loc_005CA6E1;  // 005C9F19 jz 0x005CA6E1
    Push(c, 0x83ABFCu);  // 005C9F1F push 0x83ABFC
    Push(c, c.ecx);  // 005C9F24 push ecx
    c.eax = c.esp;  // 005C9F25 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005C9F27 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005C9F2B mov [eax], esi
    CallAt(c, 0x0011E750, 0x005C9F32);  // 005C9F2D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005C9F32 add esp, 0x08
    Push(c, 0x80A5E4u);  // 005C9F35 push 0x80A5E4
    c.ecx = c.esp + 0x14u;  // 005C9F3A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C9F43);  // 005C9F3E call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 005C9F43 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005C9F47 push ecx
    W32(c.esp + 0x40u, 0x1u);  // 005C9F48 mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x922308u), 0x005C9F56);  // 005C9F50 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 005C9F56 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005C9F59 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005C9F5D mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005C9F66);  // 005C9F61 call 0x0011D640
    c.edi = R32(0x921EBCu);  // 005C9F66 mov edi, [0x00921EBC]
    c.eax = R32(c.edi + 0x8B4u);  // 005C9F6C mov eax, [edi+0x8B4]
    c.edx = 0u;  // 005C9F72 xor edx, edx
    c.esi = 0u;  // 005C9F74 xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005C9F78 setnle dl
    c.eax = c.edx;  // 005C9F7B mov eax, edx
    if (c.eax == 0) goto loc_005C9FD4;  // 005C9F7F jz 0x005C9FD4
loc_005C9F81:
    c.eax = R32(c.edi + 0x8B4u);  // 005C9F81 mov eax, [edi+0x8B4]
    c.edi = c.edi + 0x8ACu;  // 005C9F87 add edi, 0x8AC
    if (c.esi < c.eax) {  // 005C9F8F jnb 0x005C9F98
        c.eax = R32(c.edi);  // 005C9F91 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005C9F93 lea eax, [eax+esi*4]
        goto loc_005C9FAC;  // 005C9F96 jmp 0x005C9FAC
    }
    c.eax = c.esi + 0x1u;  // 005C9F98 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005C9F9B lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005C9F9E push ecx
    Push(c, c.eax);  // 005C9F9F push eax
    c.ecx = c.edi;  // 005C9FA0 mov ecx, edi
    CallAt(c, 0x00015A90, 0x005C9FA7);  // 005C9FA2 call 0x00015A90
    c.edx = R32(c.edi);  // 005C9FA7 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005C9FA9 lea eax, [edx+esi*4]
loc_005C9FAC:
    c.eax = R32(c.eax);  // 005C9FAC mov eax, [eax]
    Push(c, 0x0u);  // 005C9FAE push 0x00
    Push(c, c.eax);  // 005C9FB0 push eax
    CallAt(c, R32(0x922D14u), 0x005C9FB7);  // 005C9FB1 call [0x00922D14]
    c.edi = R32(0x921EBCu);  // 005C9FB7 mov edi, [0x00921EBC]
    c.eax = R32(c.edi + 0x8B4u);  // 005C9FBD mov eax, [edi+0x8B4]
    c.esp = c.esp + 0x8u;  // 005C9FC3 add esp, 0x08
    c.ecx = 0u;  // 005C9FC6 xor ecx, ecx
    c.esi = c.esi + 1u;  // 005C9FC8 inc esi
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005C9FCB setl cl
    c.eax = c.ecx;  // 005C9FCE mov eax, ecx
    if (c.eax != 0) goto loc_005C9F81;  // 005C9FD2 jnz 0x005C9F81
loc_005C9FD4:
    Push(c, 0x80A5D0u);  // 005C9FD4 push 0x80A5D0
    c.ecx = c.esp + 0x14u;  // 005C9FD9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C9FE2);  // 005C9FDD call 0x0011EB50
    Push(c, 0x0u);  // 005C9FE2 push 0x00
    Push(c, 0x0u);  // 005C9FE4 push 0x00
    Push(c, 0x0u);  // 005C9FE6 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005C9FE8 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005C9FEC push 0xD786B4C
    Push(c, c.edx);  // 005C9FF1 push edx
    W32(c.esp + 0x50u, 0x2u);  // 005C9FF2 mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221C4u), 0x005CA000);  // 005C9FFA call [0x009221C4]
    Push(c, c.eax);  // 005CA000 push eax
    CallAt(c, R32(0x922214u), 0x005CA007);  // 005CA001 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 005CA007 add esp, 0x18
    ua = c.eax;
    c.ecx = c.esp + 0x10u;  // 005CA00C lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != 0) ? 1u : 0u);  // 005CA010 setnz bl
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA013 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA01C);  // 005CA017 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005CA01E jz 0x005CA063
        Push(c, 0x80A5D0u);  // 005CA020 push 0x80A5D0
        c.ecx = c.esp + 0x14u;  // 005CA025 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x005CA02E);  // 005CA029 call 0x0011EB50
        Push(c, 0x0u);  // 005CA02E push 0x00
        Push(c, 0x0u);  // 005CA030 push 0x00
        Push(c, 0x0u);  // 005CA032 push 0x00
        c.eax = c.esp + 0x1Cu;  // 005CA034 lea eax, [esp+0x1C]
        Push(c, 0xD786B4Cu);  // 005CA038 push 0xD786B4C
        Push(c, c.eax);  // 005CA03D push eax
        W32(c.esp + 0x50u, 0x3u);  // 005CA03E mov dword ptr [esp+0x50], 0x03
        CallAt(c, R32(0x9221C4u), 0x005CA04C);  // 005CA046 call [0x009221C4]
        Push(c, c.eax);  // 005CA04C push eax
        CallAt(c, R32(0x922540u), 0x005CA053);  // 005CA04D call [0x00922540]
        c.esp = c.esp + 0x18u;  // 005CA053 add esp, 0x18
        c.ecx = c.esp + 0x10u;  // 005CA056 lea ecx, [esp+0x10]
        W32(c.esp + 0x3Cu, c.ebp);  // 005CA05A mov [esp+0x3C], ebp
        CallAt(c, 0x0011D640, 0x005CA063);  // 005CA05E call 0x0011D640
    }
    Push(c, 0x80A5C4u);  // 005CA063 push 0x80A5C4
    c.ecx = c.esp + 0x14u;  // 005CA068 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA071);  // 005CA06C call 0x0011EB50
    Push(c, 0x0u);  // 005CA071 push 0x00
    Push(c, 0x0u);  // 005CA073 push 0x00
    Push(c, 0x0u);  // 005CA075 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005CA077 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CA07B push 0xD786B4C
    Push(c, c.ecx);  // 005CA080 push ecx
    W32(c.esp + 0x50u, 0x4u);  // 005CA081 mov dword ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9221C4u), 0x005CA08F);  // 005CA089 call [0x009221C4]
    Push(c, 0x0u);  // 005CA08F push 0x00
    Push(c, c.eax);  // 005CA091 push eax
    CallAt(c, R32(0x922520u), 0x005CA098);  // 005CA092 call [0x00922520]
    c.esi = R32(0x921EBCu);  // 005CA098 mov esi, [0x00921EBC]
    c.esi = c.esi + 0x870u;  // 005CA09E add esi, 0x870
    c.edi = c.eax;  // 005CA0A4 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005CA0A6 mov eax, [esi+0x08]
    c.esp = c.esp + 0x1Cu;  // 005CA0A9 add esp, 0x1C
    if (int32_t(c.eax) == 0) {  // 005CA0AE jnbe 0x005CA0BB
        Push(c, 0x4u);  // 005CA0B0 push 0x04
        Push(c, 0x1u);  // 005CA0B2 push 0x01
        c.ecx = c.esi;  // 005CA0B4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CA0BB);  // 005CA0B6 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005CA0BB mov esi, [esi]
    c.ecx = c.esp + 0x10u;  // 005CA0BD lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 005CA0C1 mov [esi], edi
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA0C3 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA0CC);  // 005CA0C7 call 0x0011D640
    Push(c, 0x80A5B8u);  // 005CA0CC push 0x80A5B8
    c.ecx = c.esp + 0x14u;  // 005CA0D1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA0DA);  // 005CA0D5 call 0x0011EB50
    Push(c, 0x0u);  // 005CA0DA push 0x00
    Push(c, 0x0u);  // 005CA0DC push 0x00
    Push(c, 0x0u);  // 005CA0DE push 0x00
    c.edx = c.esp + 0x1Cu;  // 005CA0E0 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CA0E4 push 0xD786B4C
    Push(c, c.edx);  // 005CA0E9 push edx
    W32(c.esp + 0x50u, 0x5u);  // 005CA0EA mov dword ptr [esp+0x50], 0x05
    CallAt(c, R32(0x9221C4u), 0x005CA0F8);  // 005CA0F2 call [0x009221C4]
    Push(c, 0x0u);  // 005CA0F8 push 0x00
    Push(c, c.eax);  // 005CA0FA push eax
    CallAt(c, R32(0x922520u), 0x005CA101);  // 005CA0FB call [0x00922520]
    c.esi = R32(0x921EBCu);  // 005CA101 mov esi, [0x00921EBC]
    c.esi = c.esi + 0x870u;  // 005CA107 add esi, 0x870
    c.edi = c.eax;  // 005CA10D mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005CA10F mov eax, [esi+0x08]
    c.esp = c.esp + 0x1Cu;  // 005CA112 add esp, 0x1C
    if (c.eax <= 0x1u) {  // 005CA118 jnbe 0x005CA125
        Push(c, 0x5u);  // 005CA11A push 0x05
        Push(c, 0x2u);  // 005CA11C push 0x02
        c.ecx = c.esi;  // 005CA11E mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CA125);  // 005CA120 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005CA125 mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 005CA127 add esi, 0x04
    c.ecx = c.esp + 0x10u;  // 005CA12A lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 005CA12E mov [esi], edi
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA130 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA139);  // 005CA134 call 0x0011D640
    Push(c, 0x0u);  // 005CA139 push 0x00
    CallAt(c, 0x0011E540, 0x005CA140);  // 005CA13B call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005CA140 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x878u);  // 005CA146 mov eax, [ecx+0x878]
    c.edx = 0u;  // 005CA14C xor edx, edx
    c.esp = c.esp + 0x4u;  // 005CA14E add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005CA153 setnle dl
    c.eax = c.edx;  // 005CA156 mov eax, edx
    if (c.eax == 0) goto loc_005CA22D;  // 005CA15A jz 0x005CA22D
    c.ebx = 0u;  // 005CA160 xor ebx, ebx
    c.esi = 0x1u;  // 005CA162 mov esi, 0x01
    goto loc_005CA170;  // 005CA167 jmp 0x005CA170
loc_005CA170:
    c.edi = c.ecx + 0x870u;  // 005CA170 lea edi, [ecx+0x870]
    c.ecx = R32(c.edi + 0x8u);  // 005CA176 mov ecx, [edi+0x08]
    c.eax = c.esi - 0x1u;  // 005CA179 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 005CA17E jb 0x005CA18C
        c.eax = c.esi + 0x3u;  // 005CA180 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005CA183 push eax
        Push(c, c.esi);  // 005CA184 push esi
        c.ecx = c.edi;  // 005CA185 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005CA18C);  // 005CA187 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005CA18C mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 005CA18E mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005CA191 add eax, ebx
    Push(c, 0xCu);  // 005CA193 push 0x0C
    CallAt(c, R32(0x922928u), 0x005CA19B);  // 005CA195 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005CA19B add esp, 0x04
    if (c.eax != 0) {  // 005CA1A0 jz 0x005CA1B4
        W32(c.eax, 0x7F5BA0u);  // 005CA1A2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005CA1A8 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.edi);  // 005CA1AF mov [eax+0x08], edi
        goto loc_005CA1B6;  // 005CA1B2 jmp 0x005CA1B6
    }
    c.eax = 0u;  // 005CA1B4 xor eax, eax
loc_005CA1B6:
    Push(c, 0x0u);  // 005CA1B6 push 0x00
    Push(c, c.eax);  // 005CA1B8 push eax
    Push(c, c.edi);  // 005CA1B9 push edi
    Push(c, 0x0u);  // 005CA1BA push 0x00
    Push(c, 0x0u);  // 005CA1BC push 0x00
    Push(c, 0x0u);  // 005CA1BE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005CA1C6);  // 005CA1C0 call [0x0092216C]
    c.edi = R32(0x921EBCu);  // 005CA1C6 mov edi, [0x00921EBC]
    c.ecx = R32(c.edi + 0x878u);  // 005CA1CC mov ecx, [edi+0x878]
    c.edi = c.edi + 0x870u;  // 005CA1D2 add edi, 0x870
    c.eax = c.esi - 0x1u;  // 005CA1D8 lea eax, [esi-0x01]
    c.esp = c.esp + 0x18u;  // 005CA1DB add esp, 0x18
    if (c.eax >= c.ecx) {  // 005CA1E0 jb 0x005CA1EE
        c.ecx = c.esi + 0x3u;  // 005CA1E2 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005CA1E5 push ecx
        Push(c, c.esi);  // 005CA1E6 push esi
        c.ecx = c.edi;  // 005CA1E7 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005CA1EE);  // 005CA1E9 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005CA1EE mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 005CA1F0 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005CA1F3 add eax, ebx
    Push(c, 0x1u);  // 005CA1F5 push 0x01
    Push(c, c.edx);  // 005CA1F7 push edx
    CallAt(c, R32(0x922D14u), 0x005CA1FE);  // 005CA1F8 call [0x00922D14]
    c.ecx = R32(0x921EBCu);  // 005CA1FE mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x878u);  // 005CA204 mov eax, [ecx+0x878]
    c.esp = c.esp + 0x8u;  // 005CA20A add esp, 0x08
    c.esi = c.esi + 1u;  // 005CA20D inc esi
    W32(c.esp + 0x14u, c.ecx);  // 005CA20E mov [esp+0x14], ecx
    c.ecx = 0u;  // 005CA212 xor ecx, ecx
    c.ebx = c.ebx + 0x4u;  // 005CA214 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 005CA217 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 005CA21C setl cl
    c.eax = c.ecx;  // 005CA21F mov eax, ecx
    ua = c.eax;
    c.ecx = R32(c.esp + 0x14u);  // 005CA223 mov ecx, [esp+0x14]
    if (ua != 0) goto loc_005CA170;  // 005CA227 jnz 0x005CA170
loc_005CA22D:
    Push(c, 0x80A59Cu);  // 005CA22D push 0x80A59C
    c.ecx = c.esp + 0x14u;  // 005CA232 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA23B);  // 005CA236 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CA23B mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CA240 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005CA246 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CA248 push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CA24D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CA251 push ecx
    Push(c, c.eax);  // 005CA252 push eax
    W32(c.esp + 0x4Cu, 0x6u);  // 005CA253 mov dword ptr [esp+0x4C], 0x06
    CallAt(c, R32(0x92220Cu), 0x005CA261);  // 005CA25B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CA261 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CA264 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA268 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA271);  // 005CA26C call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CA271 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CA277 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CA27C push eax
    Push(c, c.ecx);  // 005CA27D push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CA27E mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CA284 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005CA286 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005CA28A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CA291);  // 005CA28C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CA291 add esp, 0x08
    Push(c, 0x80A580u);  // 005CA294 push 0x80A580
    c.ecx = c.esp + 0x14u;  // 005CA299 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA2A2);  // 005CA29D call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CA2A2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005CA2A8 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005CA2AE push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CA2B0 push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CA2B5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CA2B9 push ecx
    Push(c, c.eax);  // 005CA2BA push eax
    W32(c.esp + 0x4Cu, 0x7u);  // 005CA2BB mov dword ptr [esp+0x4C], 0x07
    CallAt(c, R32(0x92220Cu), 0x005CA2C9);  // 005CA2C3 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CA2C9 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CA2CC lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA2D0 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA2D9);  // 005CA2D4 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CA2D9 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CA2DF mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CA2E4 push eax
    Push(c, c.ecx);  // 005CA2E5 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CA2E6 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CA2EC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005CA2EE mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005CA2F2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CA2F9);  // 005CA2F4 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CA2F9 add esp, 0x08
    Push(c, 0x83AECCu);  // 005CA2FC push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 005CA301 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA30A);  // 005CA305 call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005CA30A mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x888u);  // 005CA310 mov eax, [esi+0x888]
    c.esi = c.esi + 0x880u;  // 005CA316 add esi, 0x880
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x3Cu, 0x8u);  // 005CA31F mov dword ptr [esp+0x3C], 0x08
    if (ua <= ub) {  // 005CA327 jnbe 0x005CA334
        Push(c, 0x6u);  // 005CA329 push 0x06
        Push(c, 0x3u);  // 005CA32B push 0x03
        c.ecx = c.esi;  // 005CA32D mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CA334);  // 005CA32F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005CA334 mov esi, [esi]
    c.edx = R32(c.esi + 0x8u);  // 005CA336 mov edx, [esi+0x08]
    c.esi = c.esi + 0x8u;  // 005CA339 add esi, 0x08
    Push(c, c.edx);  // 005CA33C push edx
    c.eax = c.esp + 0x2Cu;  // 005CA33D lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005CA341 push eax
    CallAt(c, R32(0x922B20u), 0x005CA348);  // 005CA342 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CA348 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005CA34A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005CA34D mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 005CA350 mov [esp+0x24], ecx
    c.ecx = c.esp + 0x24u;  // 005CA354 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005CA358 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 005CA359 mov [esp+0x2C], edx
    Push(c, 0x11794A01u);  // 005CA35D push 0x11794A01
    c.edx = c.esp + 0x20u;  // 005CA362 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005CA366 push edx
    Push(c, 0x2u);  // 005CA367 push 0x02
    W32(c.esp + 0x3Cu, c.eax);  // 005CA369 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222B4u), 0x005CA373);  // 005CA36D call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 005CA373 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005CA376 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA37A mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA383);  // 005CA37E call 0x0011D640
    Push(c, 0x83AECCu);  // 005CA383 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 005CA388 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA391);  // 005CA38C call 0x0011EB50
    c.ebx = 0x9u;  // 005CA391 mov ebx, 0x09
    Push(c, 0x82DFEBu);  // 005CA396 push 0x82DFEB
    c.ecx = c.esp + 0x1Cu;  // 005CA39B lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, c.ebx);  // 005CA39F mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x005CA3A8);  // 005CA3A3 call 0x0011EB50
    c.edi = c.eax;  // 005CA3A8 mov edi, eax
    c.esi = R32(0x921EBCu);  // 005CA3AA mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x888u);  // 005CA3B0 mov eax, [esi+0x888]
    c.esi = c.esi + 0x880u;  // 005CA3B6 add esi, 0x880
    ua = c.eax;
    W8(c.esp + 0x3Cu, uint8_t(0xAu));  // 005CA3BE mov byte ptr [esp+0x3C], 0x0A
    if (int32_t(ua) == 0) {  // 005CA3C3 jnbe 0x005CA3D0
        Push(c, 0x4u);  // 005CA3C5 push 0x04
        Push(c, 0x1u);  // 005CA3C7 push 0x01
        c.ecx = c.esi;  // 005CA3C9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CA3D0);  // 005CA3CB call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005CA3D0 mov esi, [esi]
    c.eax = R32(c.esi);  // 005CA3D2 mov eax, [esi]
    Push(c, c.eax);  // 005CA3D4 push eax
    c.ecx = c.esp + 0x2Cu;  // 005CA3D5 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005CA3D9 push ecx
    CallAt(c, R32(0x922B20u), 0x005CA3E0);  // 005CA3DA call [0x00922B20]
    c.edx = R32(c.eax);  // 005CA3E0 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005CA3E2 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 005CA3E5 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 005CA3E9 mov edx, [eax+0x08]
    c.eax = c.esp + 0x24u;  // 005CA3EC lea eax, [esp+0x24]
    Push(c, c.eax);  // 005CA3F0 push eax
    W32(c.esp + 0x2Cu, c.ecx);  // 005CA3F1 mov [esp+0x2C], ecx
    Push(c, c.edi);  // 005CA3F5 push edi
    c.ecx = c.esp + 0x20u;  // 005CA3F6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005CA3FA push ecx
    Push(c, 0x3u);  // 005CA3FB push 0x03
    W32(c.esp + 0x3Cu, c.edx);  // 005CA3FD mov [esp+0x3C], edx
    CallAt(c, R32(0x9222ACu), 0x005CA407);  // 005CA401 call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 005CA407 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 005CA40A lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005CA40E mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x005CA417);  // 005CA412 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005CA417 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA41B mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA424);  // 005CA41F call 0x0011D640
    Push(c, 0x83AECCu);  // 005CA424 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 005CA429 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA432);  // 005CA42D call 0x0011EB50
    c.ebx = 0xBu;  // 005CA432 mov ebx, 0x0B
    Push(c, 0x82DFEBu);  // 005CA437 push 0x82DFEB
    c.ecx = c.esp + 0x1Cu;  // 005CA43C lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, c.ebx);  // 005CA440 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x005CA449);  // 005CA444 call 0x0011EB50
    c.edi = c.eax;  // 005CA449 mov edi, eax
    c.esi = R32(0x921EBCu);  // 005CA44B mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x888u);  // 005CA451 mov eax, [esi+0x888]
    c.esi = c.esi + 0x880u;  // 005CA457 add esi, 0x880
    ua = c.eax; ub = 0x1u;
    W8(c.esp + 0x3Cu, uint8_t(0xCu));  // 005CA460 mov byte ptr [esp+0x3C], 0x0C
    if (ua <= ub) {  // 005CA465 jnbe 0x005CA472
        Push(c, 0x5u);  // 005CA467 push 0x05
        Push(c, 0x2u);  // 005CA469 push 0x02
        c.ecx = c.esi;  // 005CA46B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CA472);  // 005CA46D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005CA472 mov esi, [esi]
    c.edx = R32(c.esi + 0x4u);  // 005CA474 mov edx, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 005CA477 add esi, 0x04
    Push(c, c.edx);  // 005CA47A push edx
    c.eax = c.esp + 0x2Cu;  // 005CA47B lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005CA47F push eax
    CallAt(c, R32(0x922B20u), 0x005CA486);  // 005CA480 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CA486 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005CA488 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005CA48B mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 005CA48E mov [esp+0x24], ecx
    c.ecx = c.esp + 0x24u;  // 005CA492 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005CA496 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 005CA497 mov [esp+0x2C], edx
    Push(c, c.edi);  // 005CA49B push edi
    c.edx = c.esp + 0x20u;  // 005CA49C lea edx, [esp+0x20]
    Push(c, c.edx);  // 005CA4A0 push edx
    Push(c, 0x4u);  // 005CA4A1 push 0x04
    W32(c.esp + 0x3Cu, c.eax);  // 005CA4A3 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222ACu), 0x005CA4AD);  // 005CA4A7 call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 005CA4AD add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 005CA4B0 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005CA4B4 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x005CA4BD);  // 005CA4B8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005CA4BD lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA4C1 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA4CA);  // 005CA4C5 call 0x0011D640
    Push(c, 0x83AECCu);  // 005CA4CA push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 005CA4CF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA4D8);  // 005CA4D3 call 0x0011EB50
    c.ebx = 0xDu;  // 005CA4D8 mov ebx, 0x0D
    Push(c, 0x82DFEBu);  // 005CA4DD push 0x82DFEB
    c.ecx = c.esp + 0x1Cu;  // 005CA4E2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, c.ebx);  // 005CA4E6 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x005CA4EF);  // 005CA4EA call 0x0011EB50
    c.edi = c.eax;  // 005CA4EF mov edi, eax
    c.esi = R32(0x921EBCu);  // 005CA4F1 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x888u);  // 005CA4F7 mov eax, [esi+0x888]
    c.esi = c.esi + 0x880u;  // 005CA4FD add esi, 0x880
    ua = c.eax; ub = 0x2u;
    W8(c.esp + 0x3Cu, uint8_t(0xEu));  // 005CA506 mov byte ptr [esp+0x3C], 0x0E
    if (ua <= ub) {  // 005CA50B jnbe 0x005CA518
        Push(c, 0x6u);  // 005CA50D push 0x06
        Push(c, 0x3u);  // 005CA50F push 0x03
        c.ecx = c.esi;  // 005CA511 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CA518);  // 005CA513 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005CA518 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005CA51A add eax, 0x08
    c.eax = R32(c.eax);  // 005CA51D mov eax, [eax]
    Push(c, c.eax);  // 005CA51F push eax
    c.ecx = c.esp + 0x2Cu;  // 005CA520 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005CA524 push ecx
    CallAt(c, R32(0x922B20u), 0x005CA52B);  // 005CA525 call [0x00922B20]
    c.edx = R32(c.eax);  // 005CA52B mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005CA52D mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 005CA530 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 005CA534 mov edx, [eax+0x08]
    c.eax = c.esp + 0x24u;  // 005CA537 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005CA53B push eax
    W32(c.esp + 0x2Cu, c.ecx);  // 005CA53C mov [esp+0x2C], ecx
    Push(c, c.edi);  // 005CA540 push edi
    c.ecx = c.esp + 0x20u;  // 005CA541 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005CA545 push ecx
    Push(c, 0x5u);  // 005CA546 push 0x05
    W32(c.esp + 0x3Cu, c.edx);  // 005CA548 mov [esp+0x3C], edx
    CallAt(c, R32(0x9222ACu), 0x005CA552);  // 005CA54C call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 005CA552 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 005CA555 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005CA559 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x005CA562);  // 005CA55D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005CA562 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA566 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA56F);  // 005CA56A call 0x0011D640
    Push(c, 0x83AECCu);  // 005CA56F push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 005CA574 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA57D);  // 005CA578 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 005CA57D lea edx, [esp+0x10]
    Push(c, c.edx);  // 005CA581 push edx
    Push(c, 0x1u);  // 005CA582 push 0x01
    W32(c.esp + 0x44u, 0xFu);  // 005CA584 mov dword ptr [esp+0x44], 0x0F
    CallAt(c, R32(0x9222BCu), 0x005CA592);  // 005CA58C call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CA592 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005CA595 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA599 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA5A2);  // 005CA59D call 0x0011D640
    Push(c, 0x83AE6Cu);  // 005CA5A2 push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 005CA5A7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA5B0);  // 005CA5AB call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005CA5B0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005CA5B4 push eax
    Push(c, 0x2u);  // 005CA5B5 push 0x02
    W32(c.esp + 0x44u, 0x10u);  // 005CA5B7 mov dword ptr [esp+0x44], 0x10
    CallAt(c, R32(0x9222BCu), 0x005CA5C5);  // 005CA5BF call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CA5C5 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005CA5C8 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA5CC mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA5D5);  // 005CA5D0 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 005CA5D5 push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 005CA5DA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA5E3);  // 005CA5DE call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 005CA5E3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005CA5E7 push ecx
    Push(c, 0x3u);  // 005CA5E8 push 0x03
    W32(c.esp + 0x44u, 0x11u);  // 005CA5EA mov dword ptr [esp+0x44], 0x11
    CallAt(c, R32(0x9222BCu), 0x005CA5F8);  // 005CA5F2 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CA5F8 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005CA5FB lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA5FF mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA608);  // 005CA603 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 005CA608 push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 005CA60D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA616);  // 005CA611 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 005CA616 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005CA61A push edx
    Push(c, 0x4u);  // 005CA61B push 0x04
    W32(c.esp + 0x44u, 0x12u);  // 005CA61D mov dword ptr [esp+0x44], 0x12
    CallAt(c, R32(0x9222BCu), 0x005CA62B);  // 005CA625 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CA62B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005CA62E lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA632 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA63B);  // 005CA636 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 005CA63B push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 005CA640 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CA649);  // 005CA644 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005CA649 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005CA64D push eax
    Push(c, 0x5u);  // 005CA64E push 0x05
    W32(c.esp + 0x44u, 0x13u);  // 005CA650 mov dword ptr [esp+0x44], 0x13
    CallAt(c, R32(0x9222BCu), 0x005CA65E);  // 005CA658 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CA65E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005CA661 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA665 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA66E);  // 005CA669 call 0x0011D640
    Push(c, 0x2u);  // 005CA66E push 0x02
    CallAt(c, R32(0x9222D4u), 0x005CA676);  // 005CA670 call [0x009222D4]
    c.esp = c.esp + 0x4u;  // 005CA676 add esp, 0x04
    Push(c, 0x80A564u);  // 005CA679 push 0x80A564
    c.ecx = c.esp + 0x18u;  // 005CA67E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CA687);  // 005CA682 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005CA687 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005CA68D mov eax, [ecx+0x864]
    Push(c, 0x0u);  // 005CA693 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CA695 push 0x9BCFE79F
    c.edx = c.esp + 0x1Cu;  // 005CA69A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CA69E push edx
    Push(c, c.eax);  // 005CA69F push eax
    W32(c.esp + 0x4Cu, 0x14u);  // 005CA6A0 mov dword ptr [esp+0x4C], 0x14
    CallAt(c, R32(0x92220Cu), 0x005CA6AE);  // 005CA6A8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CA6AE add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CA6B1 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 005CA6B5 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005CA6BE);  // 005CA6B9 call 0x0011D640
    c.eax = 0x9BCFE79Fu;  // 005CA6BE mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CA6C3 push eax
    Push(c, c.ecx);  // 005CA6C4 push ecx
    c.ecx = R32(0x921EBCu);  // 005CA6C5 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005CA6CB mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005CA6D1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005CA6D3 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005CA6D7 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005CA6DE);  // 005CA6D9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CA6DE add esp, 0x08
loc_005CA6E1:
    c.ecx = R32(c.esp + 0x34u);  // 005CA6E1 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 005CA6E5 pop edi
    c.esi = Pop(c);  // 005CA6E6 pop esi
    c.ebp = Pop(c);  // 005CA6E7 pop ebp
    W32(c.fs_base, c.ecx);  // 005CA6E8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CA6EF pop ebx
    c.esp = c.esp + 0x30u;  // 005CA6F0 add esp, 0x30
    return Ret(c);  // 005CA6F3 ret
}

// BroLvl_gela_Event3BunkerBEnd (005CDC90): calls BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0 ("gela_zone08"), BroLvl_gela_WaitTriggerOff ("trig_evnt03_bunkerB_end"), Scr_WaitTill, DynArray_Resize, the script interface's Ent_SetSightFlags, the script interface's Ent_Set29C, the script interface's GScr_PlaySoundWithNotify ("GEL_E04L01_HAW_WereNotGoi"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("GEL_E04L01a_HAW_YouStillH"), Scr_WaitTill, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("GEL_E04L02_HAW_MakeUsADoo"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's Ent_Set29C, the script interface's GScr_GetEntArray ("trig_evnt03_bunkerB_bomb"), BroScr_TriggerOn, the script interface's GScr_GetEntArray ("ent_event03_bunkerB_bomb"), the script interface's Ent_ClearFlag400, BroLvl_gela_ObjectiveThread, BroLvl_gela_SetFriendlyChain, BroLvl_gela_WaitTriggerOff ("trig_evnt03_bunkerB_bomb"), the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_SPD_10_TakeCover"), the script interface's GScr_GetEntArray ("ent_evnt03_bunkerB_pipes_wall"), the script interface's GScr_GetEntArray ("ent_evnt03_bunkerB_pipes_wall_d"), the script interface's Ent_SetRefFlagEF, the script interface's GScr_PlaySound ("plant_bomb"), BroLvl_gela_StopwatchCountdown, BroLvl_gela_ObjectiveThread, the script interface's GScr_GetEntArray ("pos_event03_bunkerB_bomb"), the script interface's GScr_GetEntArray ("pos_event03_bunkerB_bomb_exp"), the script interface's GScr_GetEntArray ("pos_event03_bunkerB_pipefx"), the script interface's GScr_PlaySound ("bunker_wall_exp"), the script interface's ScrEnt_GetOrigin, the script interface's Scr_RadiusDamage, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, Mission_StartThread13D650, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SetEntFlag400 (2 times), the script interface's Ent_ClearFlag400, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, Scr_WaitFrames, the script interface's GScr_ConnectPaths (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("pos_event1_searchlight"), DynArray_Resize, the script interface's GScr_Delete, the script interface's GScr_PlaySoundWithNotify ("GEL_E04L03_HAW_EverybodyT"), Scr_WaitTill, Scr_Free; in an SEH frame, its script strings released
void BroLvl_gela_Event3BunkerBEnd(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005CDC90 push 0xFFFFFFFF
    Push(c, 0x35009Du);  // 005CDC92 push 0x35009D
    c.eax = R32(c.fs_base);  // 005CDC97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CDC9D push eax
    W32(c.fs_base, c.esp);  // 005CDC9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 005CDCA5 sub esp, 0x5C
    Push(c, c.ebx);  // 005CDCA8 push ebx
    Push(c, c.ebp);  // 005CDCA9 push ebp
    Push(c, c.esi);  // 005CDCAA push esi
    Push(c, c.edi);  // 005CDCAB push edi
    Push(c, c.ecx);  // 005CDCAC push ecx
    c.ecx = c.esp;  // 005CDCAD mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005CDCAF mov [esp+0x24], esp
    Push(c, 0x808FC4u);  // 005CDCB3 push 0x808FC4
    CallAt(c, 0x0011EB50, 0x005CDCBD);  // 005CDCB8 call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005CDCC2);  // 005CDCBD call 0x005BD7B0
    c.ecx = c.esp;  // 005CDCC2 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005CDCC4 mov [esp+0x24], esp
    Push(c, 0x80AD00u);  // 005CDCC8 push 0x80AD00
    CallAt(c, 0x0011EB50, 0x005CDCD2);  // 005CDCCD call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005CDCD7);  // 005CDCD2 call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005CDCD7 add esp, 0x04
    c.eax = 0x32304Cu;  // 005CDCDA mov eax, 0x32304C
    Push(c, c.eax);  // 005CDCDF push eax
    Push(c, c.ecx);  // 005CDCE0 push ecx
    c.ecx = R32(0x921EBCu);  // 005CDCE1 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005CDCE7 mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005CDCED mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005CDCEF mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005CDCF3 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005CDCFA);  // 005CDCF5 call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005CDCFA mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005CDCFF mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005CDD05 xor edx, edx
    c.esp = c.esp + 0x8u;  // 005CDD07 add esp, 0x08
    c.esi = 0u;  // 005CDD0A xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005CDD0E setnle dl
    c.ecx = c.edx;  // 005CDD11 mov ecx, edx
    if (c.ecx == 0) goto loc_005CDD71;  // 005CDD15 jz 0x005CDD71
    goto loc_005CDD20;  // 005CDD17 jmp 0x005CDD20
loc_005CDD20:
    c.edi = c.eax + 0x8ACu;  // 005CDD20 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005CDD29 jnb 0x005CDD32
        c.eax = R32(c.edi);  // 005CDD2B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005CDD2D lea eax, [eax+esi*4]
        goto loc_005CDD46;  // 005CDD30 jmp 0x005CDD46
    }
    c.eax = c.esi + 0x1u;  // 005CDD32 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005CDD35 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005CDD38 push ecx
    Push(c, c.eax);  // 005CDD39 push eax
    c.ecx = c.edi;  // 005CDD3A mov ecx, edi
    CallAt(c, 0x00015A90, 0x005CDD41);  // 005CDD3C call 0x00015A90
    c.edx = R32(c.edi);  // 005CDD41 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005CDD43 lea eax, [edx+esi*4]
loc_005CDD46:
    c.eax = R32(c.eax);  // 005CDD46 mov eax, [eax]
    Push(c, 0x0u);  // 005CDD48 push 0x00
    Push(c, 0x0u);  // 005CDD4A push 0x00
    Push(c, 0x0u);  // 005CDD4C push 0x00
    Push(c, c.eax);  // 005CDD4E push eax
    CallAt(c, R32(0x9223A0u), 0x005CDD55);  // 005CDD4F call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005CDD55 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005CDD5A mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005CDD60 add esp, 0x10
    c.edx = 0u;  // 005CDD63 xor edx, edx
    c.esi = c.esi + 1u;  // 005CDD65 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005CDD68 setl dl
    c.ecx = c.edx;  // 005CDD6B mov ecx, edx
    if (c.ecx != 0) goto loc_005CDD20;  // 005CDD6F jnz 0x005CDD20
loc_005CDD71:
    c.eax = R32(c.eax + 0x864u);  // 005CDD71 mov eax, [eax+0x864]
    c.edi = R32(0x8C98C0u);  // 005CDD77 mov edi, [0x008C98C0]
    Push(c, 0x0u);  // 005CDD7D push 0x00
    Push(c, c.eax);  // 005CDD7F push eax
    CallAt(c, R32(0x92255Cu), 0x005CDD86);  // 005CDD80 call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 005CDD86 add esp, 0x08
    Push(c, 0x80ACE4u);  // 005CDD89 push 0x80ACE4
    c.ecx = c.esp + 0x14u;  // 005CDD8E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CDD97);  // 005CDD92 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CDD97 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CDD9C mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005CDDA2 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CDDA4 push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CDDA9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CDDAD push ecx
    Push(c, c.eax);  // 005CDDAE push eax
    W32(c.esp + 0x84u, 0x0u);  // 005CDDAF mov dword ptr [esp+0x84], 0x00
    CallAt(c, R32(0x92220Cu), 0x005CDDC0);  // 005CDDBA call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005CDDC0 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005CDDC3 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CDDC6 lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.esi);  // 005CDDCA mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CDDD3);  // 005CDDCE call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005CDDD3 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 005CDDD6 movss xmm1, dword ptr [0x0083EB60]
    c.edx = R32(0x921EBCu);  // 005CDDDE mov edx, [0x00921EBC]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005CDDE4 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 005CDDEA movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005CDDF0 movss [esp+0x44], xmm0
    c.eax = R32(c.edx + 0x864u);  // 005CDDF6 mov eax, [edx+0x864]
    Push(c, c.eax);  // 005CDDFC push eax
    c.ecx = c.esp + 0x58u;  // 005CDDFD lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 005CDE01 push ecx
    CallAt(c, R32(0x922B20u), 0x005CDE08);  // 005CDE02 call [0x00922B20]
    c.edx = R32(c.eax);  // 005CDE08 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 005CDE0A mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 005CDE0E mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 005CDE11 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 005CDE15 mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005CDE18 mov eax, [0x00921EBC]
    Push(c, c.edi);  // 005CDE1D push edi
    W32(c.esp + 0x5Cu, c.edx);  // 005CDE1E mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x864u);  // 005CDE22 mov eax, [eax+0x864]
    c.ecx = c.esp + 0x48u;  // 005CDE28 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005CDE2C push ecx
    c.edx = c.esp + 0x58u;  // 005CDE2D lea edx, [esp+0x58]
    Push(c, c.edx);  // 005CDE31 push edx
    Push(c, 0x54E3B2B6u);  // 005CDE32 push 0x54E3B2B6
    Push(c, c.eax);  // 005CDE37 push eax
    CallAt(c, R32(0x9224C0u), 0x005CDE3E);  // 005CDE38 call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 005CDE3E add esp, 0x1C
    c.eax = 0x54E3B2B6u;  // 005CDE41 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005CDE46 push eax
    Push(c, c.ecx);  // 005CDE47 push ecx
    c.ecx = R32(0x921EBCu);  // 005CDE48 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005CDE4E mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005CDE54 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005CDE56 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005CDE5A mov [eax], edx
    CallAt(c, 0x0011E570, 0x005CDE61);  // 005CDE5C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CDE61 add esp, 0x08
    Push(c, 0x80ACC8u);  // 005CDE64 push 0x80ACC8
    c.ecx = c.esp + 0x14u;  // 005CDE69 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CDE72);  // 005CDE6D call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CDE72 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CDE77 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005CDE7D push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CDE7F push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CDE84 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CDE88 push ecx
    Push(c, c.eax);  // 005CDE89 push eax
    W32(c.esp + 0x84u, 0x1u);  // 005CDE8A mov dword ptr [esp+0x84], 0x01
    CallAt(c, R32(0x92220Cu), 0x005CDE9B);  // 005CDE95 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CDE9B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CDE9E lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.esi);  // 005CDEA2 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CDEAB);  // 005CDEA6 call 0x0011D640
    c.eax = 0x9BCFE79Fu;  // 005CDEAB mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CDEB0 push eax
    c.edx = R32(0x921EBCu);  // 005CDEB1 mov edx, [0x00921EBC]
    Push(c, c.ecx);  // 005CDEB7 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CDEB8 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CDEBE mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005CDEC0 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 005CDEC4 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CDECB);  // 005CDEC6 call 0x0011E570
    Push(c, 0x3F800000u);  // 005CDECB push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005CDED5);  // 005CDED0 call 0x0011E4F0
    c.edi = R32(0x8C98B4u);  // 005CDED5 mov edi, [0x008C98B4]
    c.esp = c.esp + 0xCu;  // 005CDEDB add esp, 0x0C
    Push(c, 0x80ACACu);  // 005CDEDE push 0x80ACAC
    c.ecx = c.esp + 0x14u;  // 005CDEE3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CDEEC);  // 005CDEE7 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CDEEC mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005CDEF2 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005CDEF8 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CDEFA push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CDEFF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CDF03 push ecx
    Push(c, c.eax);  // 005CDF04 push eax
    W32(c.esp + 0x84u, 0x2u);  // 005CDF05 mov dword ptr [esp+0x84], 0x02
    CallAt(c, R32(0x92220Cu), 0x005CDF16);  // 005CDF10 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CDF16 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CDF19 lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.esi);  // 005CDF1D mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CDF26);  // 005CDF21 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005CDF26 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 005CDF29 movss xmm1, dword ptr [0x0083EB60]
    c.edx = R32(0x921EBCu);  // 005CDF31 mov edx, [0x00921EBC]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005CDF37 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 005CDF3D movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005CDF43 movss [esp+0x50], xmm0
    c.eax = R32(c.edx + 0x864u);  // 005CDF49 mov eax, [edx+0x864]
    Push(c, c.eax);  // 005CDF4F push eax
    c.ecx = c.esp + 0x58u;  // 005CDF50 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 005CDF54 push ecx
    CallAt(c, R32(0x922B20u), 0x005CDF5B);  // 005CDF55 call [0x00922B20]
    c.edx = R32(c.eax);  // 005CDF5B mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 005CDF5D mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 005CDF61 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 005CDF64 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 005CDF68 mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005CDF6B mov eax, [0x00921EBC]
    Push(c, c.edi);  // 005CDF70 push edi
    W32(c.esp + 0x50u, c.edx);  // 005CDF71 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x864u);  // 005CDF75 mov eax, [eax+0x864]
    c.ecx = c.esp + 0x54u;  // 005CDF7B lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005CDF7F push ecx
    c.edx = c.esp + 0x4Cu;  // 005CDF80 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005CDF84 push edx
    Push(c, 0x54E3B2B6u);  // 005CDF85 push 0x54E3B2B6
    Push(c, c.eax);  // 005CDF8A push eax
    CallAt(c, R32(0x9224C0u), 0x005CDF91);  // 005CDF8B call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 005CDF91 add esp, 0x1C
    c.eax = 0x54E3B2B6u;  // 005CDF94 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005CDF99 push eax
    Push(c, c.ecx);  // 005CDF9A push ecx
    c.ecx = R32(0x921EBCu);  // 005CDF9B mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005CDFA1 mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005CDFA7 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005CDFA9 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005CDFAD mov [eax], edx
    CallAt(c, 0x0011E570, 0x005CDFB4);  // 005CDFAF call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005CDFB4 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CDFB9 mov eax, [eax+0x864]
    Push(c, 0x1u);  // 005CDFBF push 0x01
    Push(c, c.eax);  // 005CDFC1 push eax
    CallAt(c, R32(0x92255Cu), 0x005CDFC8);  // 005CDFC2 call [0x0092255C]
    c.esp = c.esp + 0x10u;  // 005CDFC8 add esp, 0x10
    Push(c, 0x80AC90u);  // 005CDFCB push 0x80AC90
    c.ecx = c.esp + 0x14u;  // 005CDFD0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CDFD9);  // 005CDFD4 call 0x0011EB50
    Push(c, c.ecx);  // 005CDFD9 push ecx
    W32(c.esp + 0x24u, c.esp);  // 005CDFDA mov [esp+0x24], esp
    c.edi = c.esp;  // 005CDFDE mov edi, esp
    Push(c, 0x0u);  // 005CDFE0 push 0x00
    W32(c.esp + 0x7Cu, 0x3u);  // 005CDFE2 mov dword ptr [esp+0x7C], 0x03
    Push(c, 0x0u);  // 005CDFEA push 0x00
    Push(c, 0x0u);  // 005CDFEC push 0x00
    c.ecx = c.esp + 0x20u;  // 005CDFEE lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005CDFF2 push 0xD786B4C
    Push(c, c.ecx);  // 005CDFF7 push ecx
    CallAt(c, R32(0x9221C4u), 0x005CDFFE);  // 005CDFF8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CDFFE add esp, 0x14
    W32(c.edi, c.eax);  // 005CE001 mov [edi], eax
    CallAt(c, 0x0019B940, 0x005CE008);  // 005CE003 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 005CE008 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005CE00B lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.esi);  // 005CE00F mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE018);  // 005CE013 call 0x0011D640
    Push(c, 0x80AC74u);  // 005CE018 push 0x80AC74
    c.ecx = c.esp + 0x14u;  // 005CE01D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE026);  // 005CE021 call 0x0011EB50
    Push(c, 0x0u);  // 005CE026 push 0x00
    Push(c, 0x0u);  // 005CE028 push 0x00
    Push(c, 0x0u);  // 005CE02A push 0x00
    c.edx = c.esp + 0x1Cu;  // 005CE02C lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CE030 push 0xD786B4C
    Push(c, c.edx);  // 005CE035 push edx
    W32(c.esp + 0x88u, 0x4u);  // 005CE036 mov dword ptr [esp+0x88], 0x04
    CallAt(c, R32(0x9221C4u), 0x005CE047);  // 005CE041 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CE047 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE04A lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005CE04E mov edi, eax
    W32(c.esp + 0x74u, c.esi);  // 005CE050 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE059);  // 005CE054 call 0x0011D640
    Push(c, c.edi);  // 005CE059 push edi
    CallAt(c, R32(0x922564u), 0x005CE060);  // 005CE05A call [0x00922564]
    c.eax = R32(0x921EBCu);  // 005CE060 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005CE065 add esp, 0x04
    if (c.eax != 0) {  // 005CE06A jz 0x005CE071
        c.ecx = c.eax + 0x4u;  // 005CE06C lea ecx, [eax+0x04]
        goto loc_005CE073;  // 005CE06F jmp 0x005CE073
    }
    c.ecx = 0u;  // 005CE071 xor ecx, ecx
loc_005CE073:
    Push(c, c.ecx);  // 005CE073 push ecx
    c.eax = c.esp;  // 005CE074 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005CE076 mov [esp+0x24], esp
    Push(c, c.ecx);  // 005CE07A push ecx
    W32(c.eax, 0x5u);  // 005CE07B mov dword ptr [eax], 0x05
    c.ecx = R32(c.ecx);  // 005CE081 mov ecx, [ecx]
    c.eax = c.esp;  // 005CE083 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005CE085 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 005CE089 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005CE090);  // 005CE08B call 0x005BCA20
    c.esp = c.esp + 0x4u;  // 005CE090 add esp, 0x04
    c.ecx = c.esp;  // 005CE093 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005CE095 mov [esp+0x24], esp
    Push(c, 0x80AC70u);  // 005CE099 push 0x80AC70
    CallAt(c, 0x0011EB50, 0x005CE0A3);  // 005CE09E call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CE0A8);  // 005CE0A3 call 0x005BD570
    c.ecx = c.esp;  // 005CE0A8 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005CE0AA mov [esp+0x24], esp
    Push(c, 0x80AC90u);  // 005CE0AE push 0x80AC90
    CallAt(c, 0x0011EB50, 0x005CE0B8);  // 005CE0B3 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005CE0BD);  // 005CE0B8 call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005CE0BD add esp, 0x04
    Push(c, 0x80AC54u);  // 005CE0C0 push 0x80AC54
    c.ecx = c.esp + 0x14u;  // 005CE0C5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE0CE);  // 005CE0C9 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CE0CE mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005CE0D4 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005CE0DA push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CE0DC push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CE0E1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CE0E5 push ecx
    Push(c, c.eax);  // 005CE0E6 push eax
    W32(c.esp + 0x84u, 0x5u);  // 005CE0E7 mov dword ptr [esp+0x84], 0x05
    CallAt(c, R32(0x92220Cu), 0x005CE0F8);  // 005CE0F2 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CE0F8 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CE0FB lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.esi);  // 005CE0FF mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE108);  // 005CE103 call 0x0011D640
    Push(c, 0x80AB8Cu);  // 005CE108 push 0x80AB8C
    c.ecx = c.esp + 0x14u;  // 005CE10D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE116);  // 005CE111 call 0x0011EB50
    Push(c, 0x0u);  // 005CE116 push 0x00
    Push(c, 0x0u);  // 005CE118 push 0x00
    Push(c, 0x0u);  // 005CE11A push 0x00
    c.edx = c.esp + 0x1Cu;  // 005CE11C lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CE120 push 0xD786B4C
    Push(c, c.edx);  // 005CE125 push edx
    W32(c.esp + 0x88u, 0x6u);  // 005CE126 mov dword ptr [esp+0x88], 0x06
    CallAt(c, R32(0x9221C4u), 0x005CE137);  // 005CE131 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CE137 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE13A lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 005CE13E mov [esp+0x1C], eax
    W32(c.esp + 0x74u, c.esi);  // 005CE142 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE14B);  // 005CE146 call 0x0011D640
    Push(c, 0x80AB6Cu);  // 005CE14B push 0x80AB6C
    c.ecx = c.esp + 0x14u;  // 005CE150 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE159);  // 005CE154 call 0x0011EB50
    Push(c, 0x0u);  // 005CE159 push 0x00
    Push(c, 0x0u);  // 005CE15B push 0x00
    Push(c, 0x0u);  // 005CE15D push 0x00
    c.eax = c.esp + 0x1Cu;  // 005CE15F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CE163 push 0xD786B4C
    Push(c, c.eax);  // 005CE168 push eax
    W32(c.esp + 0x88u, 0x7u);  // 005CE169 mov dword ptr [esp+0x88], 0x07
    CallAt(c, R32(0x9221C4u), 0x005CE17A);  // 005CE174 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CE17A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE17D lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 005CE181 mov [esp+0x20], eax
    W32(c.esp + 0x74u, c.esi);  // 005CE185 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE18E);  // 005CE189 call 0x0011D640
    Push(c, 0x0u);  // 005CE18E push 0x00
    Push(c, c.edi);  // 005CE190 push edi
    CallAt(c, R32(0x922544u), 0x005CE197);  // 005CE191 call [0x00922544]
    c.esp = c.esp + 0x8u;  // 005CE197 add esp, 0x08
    Push(c, 0x7FFCB4u);  // 005CE19A push 0x7FFCB4
    c.ecx = c.esp + 0x14u;  // 005CE19F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE1A8);  // 005CE1A3 call 0x0011EB50
    Push(c, 0x0u);  // 005CE1A8 push 0x00
    Push(c, 0x0u);  // 005CE1AA push 0x00
    Push(c, 0x0u);  // 005CE1AC push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005CE1AE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CE1B2 push ecx
    Push(c, c.edi);  // 005CE1B3 push edi
    W32(c.esp + 0x88u, 0x8u);  // 005CE1B4 mov dword ptr [esp+0x88], 0x08
    CallAt(c, R32(0x9221DCu), 0x005CE1C5);  // 005CE1BF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005CE1C5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE1C8 lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.esi);  // 005CE1CC mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE1D5);  // 005CE1D0 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005CE1D5 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005CE1DC jz 0x005CE1E3
        c.ecx = c.eax + 0x4u;  // 005CE1DE lea ecx, [eax+0x04]
        goto loc_005CE1E5;  // 005CE1E1 jmp 0x005CE1E5
    }
    c.ecx = 0u;  // 005CE1E3 xor ecx, ecx
loc_005CE1E5:
    LoadSS(c, 0, R32(0x83ECE8u));  // 005CE1E5 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ecx);  // 005CE1ED push ecx
    c.eax = c.esp;  // 005CE1EE mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005CE1F0 mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005CE1F4 movss [eax], xmm0
    c.edx = R32(c.ecx);  // 005CE1F8 mov edx, [ecx]
    Push(c, c.ecx);  // 005CE1FA push ecx
    c.eax = c.esp;  // 005CE1FB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CE1FD mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005CE201 mov [eax], edx
    CallAt(c, 0x005BD9B0, 0x005CE208);  // 005CE203 call 0x005BD9B0
    c.eax = R32(0x921EBCu);  // 005CE208 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005CE20D add esp, 0x08
    if (c.eax != 0) {  // 005CE212 jz 0x005CE219
        c.ecx = c.eax + 0x4u;  // 005CE214 lea ecx, [eax+0x04]
        goto loc_005CE21B;  // 005CE217 jmp 0x005CE21B
    }
    c.ecx = 0u;  // 005CE219 xor ecx, ecx
loc_005CE21B:
    Push(c, c.ecx);  // 005CE21B push ecx
    c.eax = c.esp;  // 005CE21C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005CE21E mov [esp+0x18], esp
    Push(c, c.ecx);  // 005CE222 push ecx
    W32(c.eax, 0x6u);  // 005CE223 mov dword ptr [eax], 0x06
    c.ecx = R32(c.ecx);  // 005CE229 mov ecx, [ecx]
    c.eax = c.esp;  // 005CE22B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CE22D mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CE231 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005CE238);  // 005CE233 call 0x005BCA20
    c.esp = c.esp + 0x8u;  // 005CE238 add esp, 0x08
    Push(c, 0x80AC38u);  // 005CE23B push 0x80AC38
    c.ecx = c.esp + 0x14u;  // 005CE240 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE249);  // 005CE244 call 0x0011EB50
    Push(c, 0x0u);  // 005CE249 push 0x00
    Push(c, 0x0u);  // 005CE24B push 0x00
    Push(c, 0x0u);  // 005CE24D push 0x00
    c.edx = c.esp + 0x1Cu;  // 005CE24F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CE253 push 0xD786B4C
    Push(c, c.edx);  // 005CE258 push edx
    W32(c.esp + 0x88u, 0x9u);  // 005CE259 mov dword ptr [esp+0x88], 0x09
    CallAt(c, R32(0x9221C4u), 0x005CE26A);  // 005CE264 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CE26A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE26D lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 005CE271 mov ebp, eax
    W32(c.esp + 0x74u, c.esi);  // 005CE273 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE27C);  // 005CE277 call 0x0011D640
    Push(c, 0x80AC18u);  // 005CE27C push 0x80AC18
    c.ecx = c.esp + 0x14u;  // 005CE281 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE28A);  // 005CE285 call 0x0011EB50
    Push(c, 0x0u);  // 005CE28A push 0x00
    Push(c, 0x0u);  // 005CE28C push 0x00
    Push(c, 0x0u);  // 005CE28E push 0x00
    c.eax = c.esp + 0x1Cu;  // 005CE290 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CE294 push 0xD786B4C
    Push(c, c.eax);  // 005CE299 push eax
    W32(c.esp + 0x88u, 0xAu);  // 005CE29A mov dword ptr [esp+0x88], 0x0A
    CallAt(c, R32(0x9221C4u), 0x005CE2AB);  // 005CE2A5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CE2AB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE2AE lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005CE2B2 mov ebx, eax
    W32(c.esp + 0x74u, c.esi);  // 005CE2B4 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE2BD);  // 005CE2B8 call 0x0011D640
    Push(c, 0x80ABFCu);  // 005CE2BD push 0x80ABFC
    c.ecx = c.esp + 0x14u;  // 005CE2C2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE2CB);  // 005CE2C6 call 0x0011EB50
    Push(c, 0x0u);  // 005CE2CB push 0x00
    Push(c, 0x0u);  // 005CE2CD push 0x00
    Push(c, 0x0u);  // 005CE2CF push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005CE2D1 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CE2D5 push 0xD786B4C
    Push(c, c.ecx);  // 005CE2DA push ecx
    W32(c.esp + 0x88u, 0xBu);  // 005CE2DB mov dword ptr [esp+0x88], 0x0B
    CallAt(c, R32(0x9221C4u), 0x005CE2EC);  // 005CE2E6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CE2EC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE2EF lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 005CE2F3 mov [esp+0x14], eax
    W32(c.esp + 0x74u, c.esi);  // 005CE2F7 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE300);  // 005CE2FB call 0x0011D640
    Push(c, 0x80ABECu);  // 005CE300 push 0x80ABEC
    c.ecx = c.esp + 0x14u;  // 005CE305 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE30E);  // 005CE309 call 0x0011EB50
    Push(c, 0x0u);  // 005CE30E push 0x00
    Push(c, 0x0u);  // 005CE310 push 0x00
    Push(c, 0x0u);  // 005CE312 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005CE314 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CE318 push edx
    Push(c, c.ebp);  // 005CE319 push ebp
    W32(c.esp + 0x88u, 0xCu);  // 005CE31A mov dword ptr [esp+0x88], 0x0C
    CallAt(c, R32(0x9221DCu), 0x005CE32B);  // 005CE325 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005CE32B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE32E lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.esi);  // 005CE332 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE33B);  // 005CE336 call 0x0011D640
    Push(c, c.ebx);  // 005CE33B push ebx
    c.eax = c.esp + 0x58u;  // 005CE33C lea eax, [esp+0x58]
    Push(c, c.eax);  // 005CE340 push eax
    CallAt(c, R32(0x922B20u), 0x005CE347);  // 005CE341 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CE347 mov ecx, [eax]
    Push(c, 0x44160000u);  // 005CE349 push 0x44160000
    W32(c.esp + 0x54u, c.ecx);  // 005CE34E mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 005CE352 mov edx, [eax+0x04]
    Push(c, 0x44FA0000u);  // 005CE355 push 0x44FA0000
    Push(c, 0x43480000u);  // 005CE35A push 0x43480000
    c.ecx = c.esp + 0x5Cu;  // 005CE35F lea ecx, [esp+0x5C]
    W32(c.esp + 0x60u, c.edx);  // 005CE363 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 005CE367 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005CE36A push ecx
    Push(c, c.ebx);  // 005CE36B push ebx
    W32(c.esp + 0x6Cu, c.eax);  // 005CE36C mov [esp+0x6C], eax
    CallAt(c, R32(0x92242Cu), 0x005CE376);  // 005CE370 call [0x0092242C]
    c.edx = c.esp + 0x70u;  // 005CE376 lea edx, [esp+0x70]
    Push(c, c.ebx);  // 005CE37A push ebx
    Push(c, c.edx);  // 005CE37B push edx
    CallAt(c, R32(0x922B20u), 0x005CE382);  // 005CE37C call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CE382 mov ecx, [eax]
    W32(c.esp + 0x6Cu, c.ecx);  // 005CE384 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005CE388 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005CE38B mov ecx, [0x00921EBC]
    W32(c.esp + 0x70u, c.edx);  // 005CE391 mov [esp+0x70], edx
    c.eax = R32(c.eax + 0x8u);  // 005CE395 mov eax, [eax+0x08]
    W32(c.esp + 0x74u, c.eax);  // 005CE398 mov [esp+0x74], eax
    c.edx = R32(c.ecx + 0x7F8u);  // 005CE39C mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 005CE3A2 push edx
    c.eax = c.esp + 0x88u;  // 005CE3A3 lea eax, [esp+0x88]
    Push(c, c.eax);  // 005CE3AA push eax
    CallAt(c, R32(0x922B20u), 0x005CE3B1);  // 005CE3AB call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CE3B1 mov ecx, [eax]
    W32(c.esp + 0x68u, c.ecx);  // 005CE3B3 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 005CE3B7 mov edx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 005CE3BA mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 005CE3BE mov eax, [eax+0x08]
    c.ecx = c.esp + 0x74u;  // 005CE3C1 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 005CE3C5 push ecx
    c.edx = c.esp + 0x6Cu;  // 005CE3C6 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 005CE3CA push edx
    W32(c.esp + 0x78u, c.eax);  // 005CE3CB mov [esp+0x78], eax
    CallAt(c, R32(0x92226Cu), 0x005CE3D5);  // 005CE3CF call [0x0092226C]
    x87_push(c, double(F(0x7F71FCu)));  // 005CE3D5 fld [0x007F71FC]
    c.esp = c.esp + 0x34u;  // 005CE3DB add esp, 0x34
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005CE3DE fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005CE3E0 fstp st0
    if (da > db) {  // 005CE3E2 jbe 0x005CE453
        Push(c, c.ecx);  // 005CE3E4 push ecx
        c.ecx = c.esp;  // 005CE3E5 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 005CE3E7 mov [esp+0x14], esp
        Push(c, 0x922E90u);  // 005CE3EB push 0x922E90
        CallAt(c, 0x0011D5E0, 0x005CE3F5);  // 005CE3F0 call 0x0011D5E0
        Push(c, c.ecx);  // 005CE3F5 push ecx
        c.eax = c.esp;  // 005CE3F6 mov eax, esp
        W32(c.eax, 0x1u);  // 005CE3F8 mov dword ptr [eax], 0x01
        W32(c.esp + 0x18u, c.esp);  // 005CE3FE mov [esp+0x18], esp
        Push(c, c.ecx);  // 005CE402 push ecx
        c.eax = c.esp;  // 005CE403 mov eax, esp
        W32(c.eax, 0x1u);  // 005CE405 mov dword ptr [eax], 0x01
        W32(c.esp + 0x1Cu, c.esp);  // 005CE40B mov [esp+0x1C], esp
        Push(c, c.ecx);  // 005CE40F push ecx
        c.eax = c.esp;  // 005CE410 mov eax, esp
        W32(c.eax, 0x2u);  // 005CE412 mov dword ptr [eax], 0x02
        W32(c.esp + 0x20u, c.esp);  // 005CE418 mov [esp+0x20], esp
        Push(c, c.ecx);  // 005CE41C push ecx
        c.eax = c.esp;  // 005CE41D mov eax, esp
        W32(c.eax, 0x1u);  // 005CE41F mov dword ptr [eax], 0x01
        W32(c.esp + 0x24u, c.esp);  // 005CE425 mov [esp+0x24], esp
        Push(c, c.ecx);  // 005CE429 push ecx
        c.eax = c.esp;  // 005CE42A mov eax, esp
        W32(c.eax, 0x3u);  // 005CE42C mov dword ptr [eax], 0x03
        W32(c.esp + 0x28u, c.esp);  // 005CE432 mov [esp+0x28], esp
        Push(c, c.ecx);  // 005CE436 push ecx
        c.ecx = R32(0x921EBCu);  // 005CE437 mov ecx, [0x00921EBC]
        c.edx = R32(c.ecx + 0x7F8u);  // 005CE43D mov edx, [ecx+0x7F8]
        c.eax = c.esp;  // 005CE443 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 005CE445 mov [esp+0x2C], esp
        W32(c.eax, c.edx);  // 005CE449 mov [eax], edx
        CallAt(c, 0x00145000, 0x005CE450);  // 005CE44B call 0x00145000
        c.esp = c.esp + 0x1Cu;  // 005CE450 add esp, 0x1C
    }
    Push(c, 0xCu);  // 005CE453 push 0x0C
    CallAt(c, R32(0x922928u), 0x005CE45B);  // 005CE455 call [0x00922928]
    c.ebp = 0u;  // 005CE45B xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 005CE45D add esp, 0x04
    if (c.eax != c.ebp) {  // 005CE462 jz 0x005CE47A
        c.ecx = R32(c.esp + 0x14u);  // 005CE464 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F5BA0u);  // 005CE468 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BFC00u);  // 005CE46E mov dword ptr [eax+0x04], 0x5BFC00
        W32(c.eax + 0x8u, c.ecx);  // 005CE475 mov [eax+0x08], ecx
        goto loc_005CE47C;  // 005CE478 jmp 0x005CE47C
    }
    c.eax = 0u;  // 005CE47A xor eax, eax
loc_005CE47C:
    c.edx = R32(c.esp + 0x14u);  // 005CE47C mov edx, [esp+0x14]
    Push(c, c.ebp);  // 005CE480 push ebp
    Push(c, c.eax);  // 005CE481 push eax
    Push(c, c.edx);  // 005CE482 push edx
    Push(c, c.ebp);  // 005CE483 push ebp
    Push(c, c.ebp);  // 005CE484 push ebp
    Push(c, c.ebp);  // 005CE485 push ebp
    CallAt(c, R32(0x92216Cu), 0x005CE48C);  // 005CE486 call [0x0092216C]
    Push(c, c.edi);  // 005CE48C push edi
    CallAt(c, R32(0x922568u), 0x005CE493);  // 005CE48D call [0x00922568]
    c.edi = R32(c.esp + 0x38u);  // 005CE493 mov edi, [esp+0x38]
    Push(c, c.edi);  // 005CE497 push edi
    CallAt(c, R32(0x922568u), 0x005CE49E);  // 005CE498 call [0x00922568]
    c.ebx = R32(c.esp + 0x40u);  // 005CE49E mov ebx, [esp+0x40]
    Push(c, c.ebx);  // 005CE4A2 push ebx
    CallAt(c, R32(0x922564u), 0x005CE4A9);  // 005CE4A3 call [0x00922564]
    c.eax = c.esp + 0x84u;  // 005CE4A9 lea eax, [esp+0x84]
    Push(c, c.edi);  // 005CE4B0 push edi
    Push(c, c.eax);  // 005CE4B1 push eax
    CallAt(c, R32(0x922B20u), 0x005CE4B8);  // 005CE4B2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CE4B8 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 005CE4BA mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005CE4BE mov edx, [eax+0x04]
    Push(c, c.ebp);  // 005CE4C1 push ebp
    Push(c, c.ebp);  // 005CE4C2 push ebp
    W32(c.esp + 0x68u, c.edx);  // 005CE4C3 mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 005CE4C7 mov eax, [eax+0x08]
    Push(c, 0x3C23D70Au);  // 005CE4CA push 0x3C23D70A
    c.ecx = c.esp + 0x68u;  // 005CE4CF lea ecx, [esp+0x68]
    W32(c.esp + 0x70u, c.eax);  // 005CE4D3 mov [esp+0x70], eax
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 005CE4D7 movss xmm0, dword ptr [esp+0x70]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB9Cu);  // 005CE4DD subss xmm0, [0x0083EB9C]
    Push(c, c.ecx);  // 005CE4E5 push ecx
    Push(c, c.edi);  // 005CE4E6 push edi
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 005CE4E7 movss [esp+0x78], xmm0
    CallAt(c, R32(0x922794u), 0x005CE4F3);  // 005CE4ED call [0x00922794]
    c.esp = c.esp + 0x40u;  // 005CE4F3 add esp, 0x40
    Push(c, c.ebp);  // 005CE4F6 push ebp
    CallAt(c, 0x0011E540, 0x005CE4FC);  // 005CE4F7 call 0x0011E540
    Push(c, c.edi);  // 005CE4FC push edi
    CallAt(c, R32(0x922574u), 0x005CE503);  // 005CE4FD call [0x00922574]
    Push(c, c.ebx);  // 005CE503 push ebx
    CallAt(c, R32(0x922574u), 0x005CE50A);  // 005CE504 call [0x00922574]
    c.eax = R32(0x921EBCu);  // 005CE50A mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005CE50F add esp, 0x0C
    if (c.eax != c.ebp) {  // 005CE514 jz 0x005CE51B
        c.eax = c.eax + 0x4u;  // 005CE516 add eax, 0x04
        goto loc_005CE51D;  // 005CE519 jmp 0x005CE51D
    }
    c.eax = 0u;  // 005CE51B xor eax, eax
loc_005CE51D:
    c.edi = R32(c.eax);  // 005CE51D mov edi, [eax]
    Push(c, 0xCu);  // 005CE51F push 0x0C
    CallAt(c, R32(0x922928u), 0x005CE527);  // 005CE521 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005CE527 add esp, 0x04
    if (c.eax != c.ebp) {  // 005CE52C jz 0x005CE540
        W32(c.eax, 0x7F5BA0u);  // 005CE52E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BFB90u);  // 005CE534 mov dword ptr [eax+0x04], 0x5BFB90
        W32(c.eax + 0x8u, c.edi);  // 005CE53B mov [eax+0x08], edi
        goto loc_005CE542;  // 005CE53E jmp 0x005CE542
    }
    c.eax = 0u;  // 005CE540 xor eax, eax
loc_005CE542:
    Push(c, c.ebp);  // 005CE542 push ebp
    Push(c, c.eax);  // 005CE543 push eax
    Push(c, c.edi);  // 005CE544 push edi
    Push(c, c.ebp);  // 005CE545 push ebp
    Push(c, c.ebp);  // 005CE546 push ebp
    Push(c, c.ebp);  // 005CE547 push ebp
    CallAt(c, R32(0x92216Cu), 0x005CE54E);  // 005CE548 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005CE54E add esp, 0x18
    W32(c.esp + 0x24u, c.ebp);  // 005CE551 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005CE555 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 005CE559 mov [esp+0x2C], ebp
    c.ebx = 0xDu;  // 005CE55D mov ebx, 0x0D
    Push(c, 0x80A518u);  // 005CE562 push 0x80A518
    c.ecx = c.esp + 0x18u;  // 005CE567 lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, c.ebx);  // 005CE56B mov [esp+0x78], ebx
    CallAt(c, 0x0011EB50, 0x005CE574);  // 005CE56F call 0x0011EB50
    Push(c, c.ebp);  // 005CE574 push ebp
    c.edx = c.esp + 0x28u;  // 005CE575 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005CE579 push edx
    c.eax = 0x2D36ED4Eu;  // 005CE57A mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CE57F push eax
    c.eax = c.esp + 0x20u;  // 005CE580 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005CE584 push eax
    W8(c.esp + 0x84u, uint8_t(0xEu));  // 005CE585 mov byte ptr [esp+0x84], 0x0E
    CallAt(c, 0x0011F5D0, 0x005CE592);  // 005CE58D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CE592 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CE595 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 005CE599 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x005CE5A2);  // 005CE59D call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 005CE5A2 mov eax, [esp+0x2C]
    c.ecx = 0u;  // 005CE5A6 xor ecx, ecx
    c.edi = 0u;  // 005CE5A8 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005CE5AC setnle cl
    if (c.ecx == c.ebp) goto loc_005CE5F4;  // 005CE5B1 jz 0x005CE5F4
loc_005CE5B3:
    if (c.edi < c.eax) {  // 005CE5B5 jnb 0x005CE5C0
        c.ecx = R32(c.esp + 0x24u);  // 005CE5B7 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.edi * 4;  // 005CE5BB lea eax, [ecx+edi*4]
        goto loc_005CE5D8;  // 005CE5BE jmp 0x005CE5D8
    }
    c.eax = c.edi + 0x1u;  // 005CE5C0 lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 005CE5C3 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005CE5C6 push edx
    Push(c, c.eax);  // 005CE5C7 push eax
    c.ecx = c.esp + 0x2Cu;  // 005CE5C8 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x005CE5D1);  // 005CE5CC call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 005CE5D1 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi * 4;  // 005CE5D5 lea eax, [eax+edi*4]
loc_005CE5D8:
    c.eax = R32(c.eax);  // 005CE5D8 mov eax, [eax]
    Push(c, c.eax);  // 005CE5DA push eax
    CallAt(c, R32(0x922540u), 0x005CE5E1);  // 005CE5DB call [0x00922540]
    c.eax = R32(c.esp + 0x30u);  // 005CE5E1 mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 005CE5E5 add esp, 0x04
    c.edi = c.edi + 1u;  // 005CE5E8 inc edi
    c.ecx = 0u;  // 005CE5E9 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 005CE5ED setl cl
    if (c.ecx != c.ebp) goto loc_005CE5B3;  // 005CE5F2 jnz 0x005CE5B3
loc_005CE5F4:
    Push(c, 0x80ABD0u);  // 005CE5F4 push 0x80ABD0
    c.ecx = c.esp + 0x1Cu;  // 005CE5F9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005CE602);  // 005CE5FD call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005CE602 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005CE608 mov eax, [ecx+0x864]
    Push(c, c.ebp);  // 005CE60E push ebp
    Push(c, 0x9BCFE79Fu);  // 005CE60F push 0x9BCFE79F
    c.edx = c.esp + 0x20u;  // 005CE614 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005CE618 push edx
    Push(c, c.eax);  // 005CE619 push eax
    W8(c.esp + 0x84u, uint8_t(0xFu));  // 005CE61A mov byte ptr [esp+0x84], 0x0F
    CallAt(c, R32(0x92220Cu), 0x005CE628);  // 005CE622 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CE628 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005CE62B lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 005CE62F mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x005CE638);  // 005CE633 call 0x0011D640
    c.eax = 0x9BCFE79Fu;  // 005CE638 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CE63D push eax
    Push(c, c.ecx);  // 005CE63E push ecx
    c.ecx = R32(0x921EBCu);  // 005CE63F mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005CE645 mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005CE64B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005CE64D mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005CE651 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005CE658);  // 005CE653 call 0x0011E570
    c.eax = R32(c.esp + 0x2Cu);  // 005CE658 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 005CE65C add esp, 0x08
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x74u, c.esi);  // 005CE661 mov [esp+0x74], esi
    if (ua != ub) {  // 005CE665 jz 0x005CE670
        Push(c, c.eax);  // 005CE667 push eax
        CallAt(c, 0x002F5E10, 0x005CE66D);  // 005CE668 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CE66D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 005CE670 mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 005CE674 pop edi
    c.esi = Pop(c);  // 005CE675 pop esi
    c.ebp = Pop(c);  // 005CE676 pop ebp
    W32(c.fs_base, c.ecx);  // 005CE677 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CE67E pop ebx
    c.esp = c.esp + 0x68u;  // 005CE67F add esp, 0x68
    return Ret(c);  // 005CE682 ret
}

// BroLvl_gela_DynArray_Resize_Ent_SetSightFlags_GEL_E04L01_HAW_WereNotGoi (005CDD19): calls DynArray_Resize, the script interface's Ent_SetSightFlags, the script interface's Ent_Set29C, the script interface's GScr_PlaySoundWithNotify ("GEL_E04L01_HAW_WereNotGoi"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("GEL_E04L01a_HAW_YouStillH"), Scr_WaitTill, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("GEL_E04L02_HAW_MakeUsADoo"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's Ent_Set29C, the script interface's GScr_GetEntArray ("trig_evnt03_bunkerB_bomb"), BroScr_TriggerOn, the script interface's GScr_GetEntArray ("ent_event03_bunkerB_bomb"), the script interface's Ent_ClearFlag400, BroLvl_gela_ObjectiveThread, BroLvl_gela_SetFriendlyChain, BroLvl_gela_WaitTriggerOff ("trig_evnt03_bunkerB_bomb"), the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_SPD_10_TakeCover"), the script interface's GScr_GetEntArray ("ent_evnt03_bunkerB_pipes_wall"), the script interface's GScr_GetEntArray ("ent_evnt03_bunkerB_pipes_wall_d"), the script interface's Ent_SetRefFlagEF, the script interface's GScr_PlaySound ("plant_bomb"), BroLvl_gela_StopwatchCountdown, BroLvl_gela_ObjectiveThread, the script interface's GScr_GetEntArray ("pos_event03_bunkerB_bomb"), the script interface's GScr_GetEntArray ("pos_event03_bunkerB_bomb_exp"), the script interface's GScr_GetEntArray ("pos_event03_bunkerB_pipefx"), the script interface's GScr_PlaySound ("bunker_wall_exp"), the script interface's ScrEnt_GetOrigin, the script interface's Scr_RadiusDamage, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, Mission_StartThread13D650, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SetEntFlag400 (2 times), the script interface's Ent_ClearFlag400, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, Scr_WaitFrames, the script interface's GScr_ConnectPaths (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("pos_event1_searchlight"), DynArray_Resize, the script interface's GScr_Delete, the script interface's GScr_PlaySoundWithNotify ("GEL_E04L03_HAW_EverybodyT"), Scr_WaitTill, Scr_Free; in an SEH frame, its script strings released
void BroLvl_gela_DynArray_Resize_Ent_SetSightFlags_GEL_E04L01_HAW_WereNotGoi(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp;  // 005CDD19 lea esp, [esp]
loc_005CDD20:
    c.edi = c.eax + 0x8ACu;  // 005CDD20 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005CDD29 jnb 0x005CDD32
        c.eax = R32(c.edi);  // 005CDD2B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005CDD2D lea eax, [eax+esi*4]
        goto loc_005CDD46;  // 005CDD30 jmp 0x005CDD46
    }
    c.eax = c.esi + 0x1u;  // 005CDD32 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005CDD35 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005CDD38 push ecx
    Push(c, c.eax);  // 005CDD39 push eax
    c.ecx = c.edi;  // 005CDD3A mov ecx, edi
    CallAt(c, 0x00015A90, 0x005CDD41);  // 005CDD3C call 0x00015A90
    c.edx = R32(c.edi);  // 005CDD41 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005CDD43 lea eax, [edx+esi*4]
loc_005CDD46:
    c.eax = R32(c.eax);  // 005CDD46 mov eax, [eax]
    Push(c, 0x0u);  // 005CDD48 push 0x00
    Push(c, 0x0u);  // 005CDD4A push 0x00
    Push(c, 0x0u);  // 005CDD4C push 0x00
    Push(c, c.eax);  // 005CDD4E push eax
    CallAt(c, R32(0x9223A0u), 0x005CDD55);  // 005CDD4F call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005CDD55 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005CDD5A mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005CDD60 add esp, 0x10
    c.edx = 0u;  // 005CDD63 xor edx, edx
    c.esi = c.esi + 1u;  // 005CDD65 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005CDD68 setl dl
    c.ecx = c.edx;  // 005CDD6B mov ecx, edx
    if (c.ecx != 0) goto loc_005CDD20;  // 005CDD6F jnz 0x005CDD20
    c.eax = R32(c.eax + 0x864u);  // 005CDD71 mov eax, [eax+0x864]
    c.edi = R32(0x8C98C0u);  // 005CDD77 mov edi, [0x008C98C0]
    Push(c, 0x0u);  // 005CDD7D push 0x00
    Push(c, c.eax);  // 005CDD7F push eax
    CallAt(c, R32(0x92255Cu), 0x005CDD86);  // 005CDD80 call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 005CDD86 add esp, 0x08
    Push(c, 0x80ACE4u);  // 005CDD89 push 0x80ACE4
    c.ecx = c.esp + 0x14u;  // 005CDD8E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CDD97);  // 005CDD92 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CDD97 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CDD9C mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005CDDA2 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CDDA4 push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CDDA9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CDDAD push ecx
    Push(c, c.eax);  // 005CDDAE push eax
    W32(c.esp + 0x84u, 0x0u);  // 005CDDAF mov dword ptr [esp+0x84], 0x00
    CallAt(c, R32(0x92220Cu), 0x005CDDC0);  // 005CDDBA call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005CDDC0 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005CDDC3 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CDDC6 lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.esi);  // 005CDDCA mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CDDD3);  // 005CDDCE call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005CDDD3 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 005CDDD6 movss xmm1, dword ptr [0x0083EB60]
    c.edx = R32(0x921EBCu);  // 005CDDDE mov edx, [0x00921EBC]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005CDDE4 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 005CDDEA movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005CDDF0 movss [esp+0x44], xmm0
    c.eax = R32(c.edx + 0x864u);  // 005CDDF6 mov eax, [edx+0x864]
    Push(c, c.eax);  // 005CDDFC push eax
    c.ecx = c.esp + 0x58u;  // 005CDDFD lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 005CDE01 push ecx
    CallAt(c, R32(0x922B20u), 0x005CDE08);  // 005CDE02 call [0x00922B20]
    c.edx = R32(c.eax);  // 005CDE08 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 005CDE0A mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 005CDE0E mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 005CDE11 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 005CDE15 mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005CDE18 mov eax, [0x00921EBC]
    Push(c, c.edi);  // 005CDE1D push edi
    W32(c.esp + 0x5Cu, c.edx);  // 005CDE1E mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x864u);  // 005CDE22 mov eax, [eax+0x864]
    c.ecx = c.esp + 0x48u;  // 005CDE28 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005CDE2C push ecx
    c.edx = c.esp + 0x58u;  // 005CDE2D lea edx, [esp+0x58]
    Push(c, c.edx);  // 005CDE31 push edx
    Push(c, 0x54E3B2B6u);  // 005CDE32 push 0x54E3B2B6
    Push(c, c.eax);  // 005CDE37 push eax
    CallAt(c, R32(0x9224C0u), 0x005CDE3E);  // 005CDE38 call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 005CDE3E add esp, 0x1C
    c.eax = 0x54E3B2B6u;  // 005CDE41 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005CDE46 push eax
    Push(c, c.ecx);  // 005CDE47 push ecx
    c.ecx = R32(0x921EBCu);  // 005CDE48 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005CDE4E mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005CDE54 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005CDE56 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005CDE5A mov [eax], edx
    CallAt(c, 0x0011E570, 0x005CDE61);  // 005CDE5C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CDE61 add esp, 0x08
    Push(c, 0x80ACC8u);  // 005CDE64 push 0x80ACC8
    c.ecx = c.esp + 0x14u;  // 005CDE69 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CDE72);  // 005CDE6D call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CDE72 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CDE77 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005CDE7D push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CDE7F push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CDE84 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CDE88 push ecx
    Push(c, c.eax);  // 005CDE89 push eax
    W32(c.esp + 0x84u, 0x1u);  // 005CDE8A mov dword ptr [esp+0x84], 0x01
    CallAt(c, R32(0x92220Cu), 0x005CDE9B);  // 005CDE95 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CDE9B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CDE9E lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.esi);  // 005CDEA2 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CDEAB);  // 005CDEA6 call 0x0011D640
    c.eax = 0x9BCFE79Fu;  // 005CDEAB mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CDEB0 push eax
    c.edx = R32(0x921EBCu);  // 005CDEB1 mov edx, [0x00921EBC]
    Push(c, c.ecx);  // 005CDEB7 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CDEB8 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CDEBE mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005CDEC0 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 005CDEC4 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CDECB);  // 005CDEC6 call 0x0011E570
    Push(c, 0x3F800000u);  // 005CDECB push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005CDED5);  // 005CDED0 call 0x0011E4F0
    c.edi = R32(0x8C98B4u);  // 005CDED5 mov edi, [0x008C98B4]
    c.esp = c.esp + 0xCu;  // 005CDEDB add esp, 0x0C
    Push(c, 0x80ACACu);  // 005CDEDE push 0x80ACAC
    c.ecx = c.esp + 0x14u;  // 005CDEE3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CDEEC);  // 005CDEE7 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CDEEC mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005CDEF2 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005CDEF8 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CDEFA push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CDEFF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CDF03 push ecx
    Push(c, c.eax);  // 005CDF04 push eax
    W32(c.esp + 0x84u, 0x2u);  // 005CDF05 mov dword ptr [esp+0x84], 0x02
    CallAt(c, R32(0x92220Cu), 0x005CDF16);  // 005CDF10 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CDF16 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CDF19 lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.esi);  // 005CDF1D mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CDF26);  // 005CDF21 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005CDF26 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 005CDF29 movss xmm1, dword ptr [0x0083EB60]
    c.edx = R32(0x921EBCu);  // 005CDF31 mov edx, [0x00921EBC]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005CDF37 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 005CDF3D movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005CDF43 movss [esp+0x50], xmm0
    c.eax = R32(c.edx + 0x864u);  // 005CDF49 mov eax, [edx+0x864]
    Push(c, c.eax);  // 005CDF4F push eax
    c.ecx = c.esp + 0x58u;  // 005CDF50 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 005CDF54 push ecx
    CallAt(c, R32(0x922B20u), 0x005CDF5B);  // 005CDF55 call [0x00922B20]
    c.edx = R32(c.eax);  // 005CDF5B mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 005CDF5D mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 005CDF61 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 005CDF64 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 005CDF68 mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005CDF6B mov eax, [0x00921EBC]
    Push(c, c.edi);  // 005CDF70 push edi
    W32(c.esp + 0x50u, c.edx);  // 005CDF71 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x864u);  // 005CDF75 mov eax, [eax+0x864]
    c.ecx = c.esp + 0x54u;  // 005CDF7B lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005CDF7F push ecx
    c.edx = c.esp + 0x4Cu;  // 005CDF80 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005CDF84 push edx
    Push(c, 0x54E3B2B6u);  // 005CDF85 push 0x54E3B2B6
    Push(c, c.eax);  // 005CDF8A push eax
    CallAt(c, R32(0x9224C0u), 0x005CDF91);  // 005CDF8B call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 005CDF91 add esp, 0x1C
    c.eax = 0x54E3B2B6u;  // 005CDF94 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005CDF99 push eax
    Push(c, c.ecx);  // 005CDF9A push ecx
    c.ecx = R32(0x921EBCu);  // 005CDF9B mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005CDFA1 mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005CDFA7 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005CDFA9 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005CDFAD mov [eax], edx
    CallAt(c, 0x0011E570, 0x005CDFB4);  // 005CDFAF call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005CDFB4 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CDFB9 mov eax, [eax+0x864]
    Push(c, 0x1u);  // 005CDFBF push 0x01
    Push(c, c.eax);  // 005CDFC1 push eax
    CallAt(c, R32(0x92255Cu), 0x005CDFC8);  // 005CDFC2 call [0x0092255C]
    c.esp = c.esp + 0x10u;  // 005CDFC8 add esp, 0x10
    Push(c, 0x80AC90u);  // 005CDFCB push 0x80AC90
    c.ecx = c.esp + 0x14u;  // 005CDFD0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CDFD9);  // 005CDFD4 call 0x0011EB50
    Push(c, c.ecx);  // 005CDFD9 push ecx
    W32(c.esp + 0x24u, c.esp);  // 005CDFDA mov [esp+0x24], esp
    c.edi = c.esp;  // 005CDFDE mov edi, esp
    Push(c, 0x0u);  // 005CDFE0 push 0x00
    W32(c.esp + 0x7Cu, 0x3u);  // 005CDFE2 mov dword ptr [esp+0x7C], 0x03
    Push(c, 0x0u);  // 005CDFEA push 0x00
    Push(c, 0x0u);  // 005CDFEC push 0x00
    c.ecx = c.esp + 0x20u;  // 005CDFEE lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005CDFF2 push 0xD786B4C
    Push(c, c.ecx);  // 005CDFF7 push ecx
    CallAt(c, R32(0x9221C4u), 0x005CDFFE);  // 005CDFF8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CDFFE add esp, 0x14
    W32(c.edi, c.eax);  // 005CE001 mov [edi], eax
    CallAt(c, 0x0019B940, 0x005CE008);  // 005CE003 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 005CE008 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005CE00B lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.esi);  // 005CE00F mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE018);  // 005CE013 call 0x0011D640
    Push(c, 0x80AC74u);  // 005CE018 push 0x80AC74
    c.ecx = c.esp + 0x14u;  // 005CE01D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE026);  // 005CE021 call 0x0011EB50
    Push(c, 0x0u);  // 005CE026 push 0x00
    Push(c, 0x0u);  // 005CE028 push 0x00
    Push(c, 0x0u);  // 005CE02A push 0x00
    c.edx = c.esp + 0x1Cu;  // 005CE02C lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CE030 push 0xD786B4C
    Push(c, c.edx);  // 005CE035 push edx
    W32(c.esp + 0x88u, 0x4u);  // 005CE036 mov dword ptr [esp+0x88], 0x04
    CallAt(c, R32(0x9221C4u), 0x005CE047);  // 005CE041 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CE047 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE04A lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005CE04E mov edi, eax
    W32(c.esp + 0x74u, c.esi);  // 005CE050 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE059);  // 005CE054 call 0x0011D640
    Push(c, c.edi);  // 005CE059 push edi
    CallAt(c, R32(0x922564u), 0x005CE060);  // 005CE05A call [0x00922564]
    c.eax = R32(0x921EBCu);  // 005CE060 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005CE065 add esp, 0x04
    if (c.eax != 0) {  // 005CE06A jz 0x005CE071
        c.ecx = c.eax + 0x4u;  // 005CE06C lea ecx, [eax+0x04]
        goto loc_005CE073;  // 005CE06F jmp 0x005CE073
    }
    c.ecx = 0u;  // 005CE071 xor ecx, ecx
loc_005CE073:
    Push(c, c.ecx);  // 005CE073 push ecx
    c.eax = c.esp;  // 005CE074 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005CE076 mov [esp+0x24], esp
    Push(c, c.ecx);  // 005CE07A push ecx
    W32(c.eax, 0x5u);  // 005CE07B mov dword ptr [eax], 0x05
    c.ecx = R32(c.ecx);  // 005CE081 mov ecx, [ecx]
    c.eax = c.esp;  // 005CE083 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005CE085 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 005CE089 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005CE090);  // 005CE08B call 0x005BCA20
    c.esp = c.esp + 0x4u;  // 005CE090 add esp, 0x04
    c.ecx = c.esp;  // 005CE093 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005CE095 mov [esp+0x24], esp
    Push(c, 0x80AC70u);  // 005CE099 push 0x80AC70
    CallAt(c, 0x0011EB50, 0x005CE0A3);  // 005CE09E call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CE0A8);  // 005CE0A3 call 0x005BD570
    c.ecx = c.esp;  // 005CE0A8 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005CE0AA mov [esp+0x24], esp
    Push(c, 0x80AC90u);  // 005CE0AE push 0x80AC90
    CallAt(c, 0x0011EB50, 0x005CE0B8);  // 005CE0B3 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005CE0BD);  // 005CE0B8 call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005CE0BD add esp, 0x04
    Push(c, 0x80AC54u);  // 005CE0C0 push 0x80AC54
    c.ecx = c.esp + 0x14u;  // 005CE0C5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE0CE);  // 005CE0C9 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CE0CE mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005CE0D4 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005CE0DA push 0x00
    Push(c, 0x9BCFE79Fu);  // 005CE0DC push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CE0E1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CE0E5 push ecx
    Push(c, c.eax);  // 005CE0E6 push eax
    W32(c.esp + 0x84u, 0x5u);  // 005CE0E7 mov dword ptr [esp+0x84], 0x05
    CallAt(c, R32(0x92220Cu), 0x005CE0F8);  // 005CE0F2 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CE0F8 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CE0FB lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.esi);  // 005CE0FF mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE108);  // 005CE103 call 0x0011D640
    Push(c, 0x80AB8Cu);  // 005CE108 push 0x80AB8C
    c.ecx = c.esp + 0x14u;  // 005CE10D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE116);  // 005CE111 call 0x0011EB50
    Push(c, 0x0u);  // 005CE116 push 0x00
    Push(c, 0x0u);  // 005CE118 push 0x00
    Push(c, 0x0u);  // 005CE11A push 0x00
    c.edx = c.esp + 0x1Cu;  // 005CE11C lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CE120 push 0xD786B4C
    Push(c, c.edx);  // 005CE125 push edx
    W32(c.esp + 0x88u, 0x6u);  // 005CE126 mov dword ptr [esp+0x88], 0x06
    CallAt(c, R32(0x9221C4u), 0x005CE137);  // 005CE131 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CE137 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE13A lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 005CE13E mov [esp+0x1C], eax
    W32(c.esp + 0x74u, c.esi);  // 005CE142 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE14B);  // 005CE146 call 0x0011D640
    Push(c, 0x80AB6Cu);  // 005CE14B push 0x80AB6C
    c.ecx = c.esp + 0x14u;  // 005CE150 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE159);  // 005CE154 call 0x0011EB50
    Push(c, 0x0u);  // 005CE159 push 0x00
    Push(c, 0x0u);  // 005CE15B push 0x00
    Push(c, 0x0u);  // 005CE15D push 0x00
    c.eax = c.esp + 0x1Cu;  // 005CE15F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CE163 push 0xD786B4C
    Push(c, c.eax);  // 005CE168 push eax
    W32(c.esp + 0x88u, 0x7u);  // 005CE169 mov dword ptr [esp+0x88], 0x07
    CallAt(c, R32(0x9221C4u), 0x005CE17A);  // 005CE174 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CE17A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE17D lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 005CE181 mov [esp+0x20], eax
    W32(c.esp + 0x74u, c.esi);  // 005CE185 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE18E);  // 005CE189 call 0x0011D640
    Push(c, 0x0u);  // 005CE18E push 0x00
    Push(c, c.edi);  // 005CE190 push edi
    CallAt(c, R32(0x922544u), 0x005CE197);  // 005CE191 call [0x00922544]
    c.esp = c.esp + 0x8u;  // 005CE197 add esp, 0x08
    Push(c, 0x7FFCB4u);  // 005CE19A push 0x7FFCB4
    c.ecx = c.esp + 0x14u;  // 005CE19F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE1A8);  // 005CE1A3 call 0x0011EB50
    Push(c, 0x0u);  // 005CE1A8 push 0x00
    Push(c, 0x0u);  // 005CE1AA push 0x00
    Push(c, 0x0u);  // 005CE1AC push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005CE1AE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CE1B2 push ecx
    Push(c, c.edi);  // 005CE1B3 push edi
    W32(c.esp + 0x88u, 0x8u);  // 005CE1B4 mov dword ptr [esp+0x88], 0x08
    CallAt(c, R32(0x9221DCu), 0x005CE1C5);  // 005CE1BF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005CE1C5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE1C8 lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.esi);  // 005CE1CC mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE1D5);  // 005CE1D0 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005CE1D5 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005CE1DC jz 0x005CE1E3
        c.ecx = c.eax + 0x4u;  // 005CE1DE lea ecx, [eax+0x04]
        goto loc_005CE1E5;  // 005CE1E1 jmp 0x005CE1E5
    }
    c.ecx = 0u;  // 005CE1E3 xor ecx, ecx
loc_005CE1E5:
    LoadSS(c, 0, R32(0x83ECE8u));  // 005CE1E5 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ecx);  // 005CE1ED push ecx
    c.eax = c.esp;  // 005CE1EE mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005CE1F0 mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005CE1F4 movss [eax], xmm0
    c.edx = R32(c.ecx);  // 005CE1F8 mov edx, [ecx]
    Push(c, c.ecx);  // 005CE1FA push ecx
    c.eax = c.esp;  // 005CE1FB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CE1FD mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005CE201 mov [eax], edx
    CallAt(c, 0x005BD9B0, 0x005CE208);  // 005CE203 call 0x005BD9B0
    c.eax = R32(0x921EBCu);  // 005CE208 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005CE20D add esp, 0x08
    if (c.eax != 0) {  // 005CE212 jz 0x005CE219
        c.ecx = c.eax + 0x4u;  // 005CE214 lea ecx, [eax+0x04]
        goto loc_005CE21B;  // 005CE217 jmp 0x005CE21B
    }
    c.ecx = 0u;  // 005CE219 xor ecx, ecx
loc_005CE21B:
    Push(c, c.ecx);  // 005CE21B push ecx
    c.eax = c.esp;  // 005CE21C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005CE21E mov [esp+0x18], esp
    Push(c, c.ecx);  // 005CE222 push ecx
    W32(c.eax, 0x6u);  // 005CE223 mov dword ptr [eax], 0x06
    c.ecx = R32(c.ecx);  // 005CE229 mov ecx, [ecx]
    c.eax = c.esp;  // 005CE22B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CE22D mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CE231 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005CE238);  // 005CE233 call 0x005BCA20
    c.esp = c.esp + 0x8u;  // 005CE238 add esp, 0x08
    Push(c, 0x80AC38u);  // 005CE23B push 0x80AC38
    c.ecx = c.esp + 0x14u;  // 005CE240 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE249);  // 005CE244 call 0x0011EB50
    Push(c, 0x0u);  // 005CE249 push 0x00
    Push(c, 0x0u);  // 005CE24B push 0x00
    Push(c, 0x0u);  // 005CE24D push 0x00
    c.edx = c.esp + 0x1Cu;  // 005CE24F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CE253 push 0xD786B4C
    Push(c, c.edx);  // 005CE258 push edx
    W32(c.esp + 0x88u, 0x9u);  // 005CE259 mov dword ptr [esp+0x88], 0x09
    CallAt(c, R32(0x9221C4u), 0x005CE26A);  // 005CE264 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CE26A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE26D lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 005CE271 mov ebp, eax
    W32(c.esp + 0x74u, c.esi);  // 005CE273 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE27C);  // 005CE277 call 0x0011D640
    Push(c, 0x80AC18u);  // 005CE27C push 0x80AC18
    c.ecx = c.esp + 0x14u;  // 005CE281 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE28A);  // 005CE285 call 0x0011EB50
    Push(c, 0x0u);  // 005CE28A push 0x00
    Push(c, 0x0u);  // 005CE28C push 0x00
    Push(c, 0x0u);  // 005CE28E push 0x00
    c.eax = c.esp + 0x1Cu;  // 005CE290 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CE294 push 0xD786B4C
    Push(c, c.eax);  // 005CE299 push eax
    W32(c.esp + 0x88u, 0xAu);  // 005CE29A mov dword ptr [esp+0x88], 0x0A
    CallAt(c, R32(0x9221C4u), 0x005CE2AB);  // 005CE2A5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CE2AB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE2AE lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005CE2B2 mov ebx, eax
    W32(c.esp + 0x74u, c.esi);  // 005CE2B4 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE2BD);  // 005CE2B8 call 0x0011D640
    Push(c, 0x80ABFCu);  // 005CE2BD push 0x80ABFC
    c.ecx = c.esp + 0x14u;  // 005CE2C2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE2CB);  // 005CE2C6 call 0x0011EB50
    Push(c, 0x0u);  // 005CE2CB push 0x00
    Push(c, 0x0u);  // 005CE2CD push 0x00
    Push(c, 0x0u);  // 005CE2CF push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005CE2D1 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CE2D5 push 0xD786B4C
    Push(c, c.ecx);  // 005CE2DA push ecx
    W32(c.esp + 0x88u, 0xBu);  // 005CE2DB mov dword ptr [esp+0x88], 0x0B
    CallAt(c, R32(0x9221C4u), 0x005CE2EC);  // 005CE2E6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CE2EC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE2EF lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 005CE2F3 mov [esp+0x14], eax
    W32(c.esp + 0x74u, c.esi);  // 005CE2F7 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE300);  // 005CE2FB call 0x0011D640
    Push(c, 0x80ABECu);  // 005CE300 push 0x80ABEC
    c.ecx = c.esp + 0x14u;  // 005CE305 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE30E);  // 005CE309 call 0x0011EB50
    Push(c, 0x0u);  // 005CE30E push 0x00
    Push(c, 0x0u);  // 005CE310 push 0x00
    Push(c, 0x0u);  // 005CE312 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005CE314 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CE318 push edx
    Push(c, c.ebp);  // 005CE319 push ebp
    W32(c.esp + 0x88u, 0xCu);  // 005CE31A mov dword ptr [esp+0x88], 0x0C
    CallAt(c, R32(0x9221DCu), 0x005CE32B);  // 005CE325 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005CE32B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CE32E lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.esi);  // 005CE332 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x005CE33B);  // 005CE336 call 0x0011D640
    Push(c, c.ebx);  // 005CE33B push ebx
    c.eax = c.esp + 0x58u;  // 005CE33C lea eax, [esp+0x58]
    Push(c, c.eax);  // 005CE340 push eax
    CallAt(c, R32(0x922B20u), 0x005CE347);  // 005CE341 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CE347 mov ecx, [eax]
    Push(c, 0x44160000u);  // 005CE349 push 0x44160000
    W32(c.esp + 0x54u, c.ecx);  // 005CE34E mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 005CE352 mov edx, [eax+0x04]
    Push(c, 0x44FA0000u);  // 005CE355 push 0x44FA0000
    Push(c, 0x43480000u);  // 005CE35A push 0x43480000
    c.ecx = c.esp + 0x5Cu;  // 005CE35F lea ecx, [esp+0x5C]
    W32(c.esp + 0x60u, c.edx);  // 005CE363 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 005CE367 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005CE36A push ecx
    Push(c, c.ebx);  // 005CE36B push ebx
    W32(c.esp + 0x6Cu, c.eax);  // 005CE36C mov [esp+0x6C], eax
    CallAt(c, R32(0x92242Cu), 0x005CE376);  // 005CE370 call [0x0092242C]
    c.edx = c.esp + 0x70u;  // 005CE376 lea edx, [esp+0x70]
    Push(c, c.ebx);  // 005CE37A push ebx
    Push(c, c.edx);  // 005CE37B push edx
    CallAt(c, R32(0x922B20u), 0x005CE382);  // 005CE37C call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CE382 mov ecx, [eax]
    W32(c.esp + 0x6Cu, c.ecx);  // 005CE384 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005CE388 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005CE38B mov ecx, [0x00921EBC]
    W32(c.esp + 0x70u, c.edx);  // 005CE391 mov [esp+0x70], edx
    c.eax = R32(c.eax + 0x8u);  // 005CE395 mov eax, [eax+0x08]
    W32(c.esp + 0x74u, c.eax);  // 005CE398 mov [esp+0x74], eax
    c.edx = R32(c.ecx + 0x7F8u);  // 005CE39C mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 005CE3A2 push edx
    c.eax = c.esp + 0x88u;  // 005CE3A3 lea eax, [esp+0x88]
    Push(c, c.eax);  // 005CE3AA push eax
    CallAt(c, R32(0x922B20u), 0x005CE3B1);  // 005CE3AB call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CE3B1 mov ecx, [eax]
    W32(c.esp + 0x68u, c.ecx);  // 005CE3B3 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 005CE3B7 mov edx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 005CE3BA mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 005CE3BE mov eax, [eax+0x08]
    c.ecx = c.esp + 0x74u;  // 005CE3C1 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 005CE3C5 push ecx
    c.edx = c.esp + 0x6Cu;  // 005CE3C6 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 005CE3CA push edx
    W32(c.esp + 0x78u, c.eax);  // 005CE3CB mov [esp+0x78], eax
    CallAt(c, R32(0x92226Cu), 0x005CE3D5);  // 005CE3CF call [0x0092226C]
    x87_push(c, double(F(0x7F71FCu)));  // 005CE3D5 fld [0x007F71FC]
    c.esp = c.esp + 0x34u;  // 005CE3DB add esp, 0x34
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005CE3DE fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005CE3E0 fstp st0
    if (da > db) {  // 005CE3E2 jbe 0x005CE453
        Push(c, c.ecx);  // 005CE3E4 push ecx
        c.ecx = c.esp;  // 005CE3E5 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 005CE3E7 mov [esp+0x14], esp
        Push(c, 0x922E90u);  // 005CE3EB push 0x922E90
        CallAt(c, 0x0011D5E0, 0x005CE3F5);  // 005CE3F0 call 0x0011D5E0
        Push(c, c.ecx);  // 005CE3F5 push ecx
        c.eax = c.esp;  // 005CE3F6 mov eax, esp
        W32(c.eax, 0x1u);  // 005CE3F8 mov dword ptr [eax], 0x01
        W32(c.esp + 0x18u, c.esp);  // 005CE3FE mov [esp+0x18], esp
        Push(c, c.ecx);  // 005CE402 push ecx
        c.eax = c.esp;  // 005CE403 mov eax, esp
        W32(c.eax, 0x1u);  // 005CE405 mov dword ptr [eax], 0x01
        W32(c.esp + 0x1Cu, c.esp);  // 005CE40B mov [esp+0x1C], esp
        Push(c, c.ecx);  // 005CE40F push ecx
        c.eax = c.esp;  // 005CE410 mov eax, esp
        W32(c.eax, 0x2u);  // 005CE412 mov dword ptr [eax], 0x02
        W32(c.esp + 0x20u, c.esp);  // 005CE418 mov [esp+0x20], esp
        Push(c, c.ecx);  // 005CE41C push ecx
        c.eax = c.esp;  // 005CE41D mov eax, esp
        W32(c.eax, 0x1u);  // 005CE41F mov dword ptr [eax], 0x01
        W32(c.esp + 0x24u, c.esp);  // 005CE425 mov [esp+0x24], esp
        Push(c, c.ecx);  // 005CE429 push ecx
        c.eax = c.esp;  // 005CE42A mov eax, esp
        W32(c.eax, 0x3u);  // 005CE42C mov dword ptr [eax], 0x03
        W32(c.esp + 0x28u, c.esp);  // 005CE432 mov [esp+0x28], esp
        Push(c, c.ecx);  // 005CE436 push ecx
        c.ecx = R32(0x921EBCu);  // 005CE437 mov ecx, [0x00921EBC]
        c.edx = R32(c.ecx + 0x7F8u);  // 005CE43D mov edx, [ecx+0x7F8]
        c.eax = c.esp;  // 005CE443 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 005CE445 mov [esp+0x2C], esp
        W32(c.eax, c.edx);  // 005CE449 mov [eax], edx
        CallAt(c, 0x00145000, 0x005CE450);  // 005CE44B call 0x00145000
        c.esp = c.esp + 0x1Cu;  // 005CE450 add esp, 0x1C
    }
    Push(c, 0xCu);  // 005CE453 push 0x0C
    CallAt(c, R32(0x922928u), 0x005CE45B);  // 005CE455 call [0x00922928]
    c.ebp = 0u;  // 005CE45B xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 005CE45D add esp, 0x04
    if (c.eax != c.ebp) {  // 005CE462 jz 0x005CE47A
        c.ecx = R32(c.esp + 0x14u);  // 005CE464 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F5BA0u);  // 005CE468 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BFC00u);  // 005CE46E mov dword ptr [eax+0x04], 0x5BFC00
        W32(c.eax + 0x8u, c.ecx);  // 005CE475 mov [eax+0x08], ecx
        goto loc_005CE47C;  // 005CE478 jmp 0x005CE47C
    }
    c.eax = 0u;  // 005CE47A xor eax, eax
loc_005CE47C:
    c.edx = R32(c.esp + 0x14u);  // 005CE47C mov edx, [esp+0x14]
    Push(c, c.ebp);  // 005CE480 push ebp
    Push(c, c.eax);  // 005CE481 push eax
    Push(c, c.edx);  // 005CE482 push edx
    Push(c, c.ebp);  // 005CE483 push ebp
    Push(c, c.ebp);  // 005CE484 push ebp
    Push(c, c.ebp);  // 005CE485 push ebp
    CallAt(c, R32(0x92216Cu), 0x005CE48C);  // 005CE486 call [0x0092216C]
    Push(c, c.edi);  // 005CE48C push edi
    CallAt(c, R32(0x922568u), 0x005CE493);  // 005CE48D call [0x00922568]
    c.edi = R32(c.esp + 0x38u);  // 005CE493 mov edi, [esp+0x38]
    Push(c, c.edi);  // 005CE497 push edi
    CallAt(c, R32(0x922568u), 0x005CE49E);  // 005CE498 call [0x00922568]
    c.ebx = R32(c.esp + 0x40u);  // 005CE49E mov ebx, [esp+0x40]
    Push(c, c.ebx);  // 005CE4A2 push ebx
    CallAt(c, R32(0x922564u), 0x005CE4A9);  // 005CE4A3 call [0x00922564]
    c.eax = c.esp + 0x84u;  // 005CE4A9 lea eax, [esp+0x84]
    Push(c, c.edi);  // 005CE4B0 push edi
    Push(c, c.eax);  // 005CE4B1 push eax
    CallAt(c, R32(0x922B20u), 0x005CE4B8);  // 005CE4B2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CE4B8 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 005CE4BA mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005CE4BE mov edx, [eax+0x04]
    Push(c, c.ebp);  // 005CE4C1 push ebp
    Push(c, c.ebp);  // 005CE4C2 push ebp
    W32(c.esp + 0x68u, c.edx);  // 005CE4C3 mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 005CE4C7 mov eax, [eax+0x08]
    Push(c, 0x3C23D70Au);  // 005CE4CA push 0x3C23D70A
    c.ecx = c.esp + 0x68u;  // 005CE4CF lea ecx, [esp+0x68]
    W32(c.esp + 0x70u, c.eax);  // 005CE4D3 mov [esp+0x70], eax
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 005CE4D7 movss xmm0, dword ptr [esp+0x70]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB9Cu);  // 005CE4DD subss xmm0, [0x0083EB9C]
    Push(c, c.ecx);  // 005CE4E5 push ecx
    Push(c, c.edi);  // 005CE4E6 push edi
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 005CE4E7 movss [esp+0x78], xmm0
    CallAt(c, R32(0x922794u), 0x005CE4F3);  // 005CE4ED call [0x00922794]
    c.esp = c.esp + 0x40u;  // 005CE4F3 add esp, 0x40
    Push(c, c.ebp);  // 005CE4F6 push ebp
    CallAt(c, 0x0011E540, 0x005CE4FC);  // 005CE4F7 call 0x0011E540
    Push(c, c.edi);  // 005CE4FC push edi
    CallAt(c, R32(0x922574u), 0x005CE503);  // 005CE4FD call [0x00922574]
    Push(c, c.ebx);  // 005CE503 push ebx
    CallAt(c, R32(0x922574u), 0x005CE50A);  // 005CE504 call [0x00922574]
    c.eax = R32(0x921EBCu);  // 005CE50A mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005CE50F add esp, 0x0C
    if (c.eax != c.ebp) {  // 005CE514 jz 0x005CE51B
        c.eax = c.eax + 0x4u;  // 005CE516 add eax, 0x04
        goto loc_005CE51D;  // 005CE519 jmp 0x005CE51D
    }
    c.eax = 0u;  // 005CE51B xor eax, eax
loc_005CE51D:
    c.edi = R32(c.eax);  // 005CE51D mov edi, [eax]
    Push(c, 0xCu);  // 005CE51F push 0x0C
    CallAt(c, R32(0x922928u), 0x005CE527);  // 005CE521 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005CE527 add esp, 0x04
    if (c.eax != c.ebp) {  // 005CE52C jz 0x005CE540
        W32(c.eax, 0x7F5BA0u);  // 005CE52E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BFB90u);  // 005CE534 mov dword ptr [eax+0x04], 0x5BFB90
        W32(c.eax + 0x8u, c.edi);  // 005CE53B mov [eax+0x08], edi
        goto loc_005CE542;  // 005CE53E jmp 0x005CE542
    }
    c.eax = 0u;  // 005CE540 xor eax, eax
loc_005CE542:
    Push(c, c.ebp);  // 005CE542 push ebp
    Push(c, c.eax);  // 005CE543 push eax
    Push(c, c.edi);  // 005CE544 push edi
    Push(c, c.ebp);  // 005CE545 push ebp
    Push(c, c.ebp);  // 005CE546 push ebp
    Push(c, c.ebp);  // 005CE547 push ebp
    CallAt(c, R32(0x92216Cu), 0x005CE54E);  // 005CE548 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005CE54E add esp, 0x18
    W32(c.esp + 0x24u, c.ebp);  // 005CE551 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005CE555 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 005CE559 mov [esp+0x2C], ebp
    c.ebx = 0xDu;  // 005CE55D mov ebx, 0x0D
    Push(c, 0x80A518u);  // 005CE562 push 0x80A518
    c.ecx = c.esp + 0x18u;  // 005CE567 lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, c.ebx);  // 005CE56B mov [esp+0x78], ebx
    CallAt(c, 0x0011EB50, 0x005CE574);  // 005CE56F call 0x0011EB50
    Push(c, c.ebp);  // 005CE574 push ebp
    c.edx = c.esp + 0x28u;  // 005CE575 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005CE579 push edx
    c.eax = 0x2D36ED4Eu;  // 005CE57A mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CE57F push eax
    c.eax = c.esp + 0x20u;  // 005CE580 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005CE584 push eax
    W8(c.esp + 0x84u, uint8_t(0xEu));  // 005CE585 mov byte ptr [esp+0x84], 0x0E
    CallAt(c, 0x0011F5D0, 0x005CE592);  // 005CE58D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CE592 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CE595 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 005CE599 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x005CE5A2);  // 005CE59D call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 005CE5A2 mov eax, [esp+0x2C]
    c.ecx = 0u;  // 005CE5A6 xor ecx, ecx
    c.edi = 0u;  // 005CE5A8 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005CE5AC setnle cl
    if (c.ecx == c.ebp) goto loc_005CE5F4;  // 005CE5B1 jz 0x005CE5F4
loc_005CE5B3:
    if (c.edi < c.eax) {  // 005CE5B5 jnb 0x005CE5C0
        c.ecx = R32(c.esp + 0x24u);  // 005CE5B7 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.edi * 4;  // 005CE5BB lea eax, [ecx+edi*4]
        goto loc_005CE5D8;  // 005CE5BE jmp 0x005CE5D8
    }
    c.eax = c.edi + 0x1u;  // 005CE5C0 lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 005CE5C3 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005CE5C6 push edx
    Push(c, c.eax);  // 005CE5C7 push eax
    c.ecx = c.esp + 0x2Cu;  // 005CE5C8 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x005CE5D1);  // 005CE5CC call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 005CE5D1 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi * 4;  // 005CE5D5 lea eax, [eax+edi*4]
loc_005CE5D8:
    c.eax = R32(c.eax);  // 005CE5D8 mov eax, [eax]
    Push(c, c.eax);  // 005CE5DA push eax
    CallAt(c, R32(0x922540u), 0x005CE5E1);  // 005CE5DB call [0x00922540]
    c.eax = R32(c.esp + 0x30u);  // 005CE5E1 mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 005CE5E5 add esp, 0x04
    c.edi = c.edi + 1u;  // 005CE5E8 inc edi
    c.ecx = 0u;  // 005CE5E9 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 005CE5ED setl cl
    if (c.ecx != c.ebp) goto loc_005CE5B3;  // 005CE5F2 jnz 0x005CE5B3
loc_005CE5F4:
    Push(c, 0x80ABD0u);  // 005CE5F4 push 0x80ABD0
    c.ecx = c.esp + 0x1Cu;  // 005CE5F9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005CE602);  // 005CE5FD call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005CE602 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005CE608 mov eax, [ecx+0x864]
    Push(c, c.ebp);  // 005CE60E push ebp
    Push(c, 0x9BCFE79Fu);  // 005CE60F push 0x9BCFE79F
    c.edx = c.esp + 0x20u;  // 005CE614 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005CE618 push edx
    Push(c, c.eax);  // 005CE619 push eax
    W8(c.esp + 0x84u, uint8_t(0xFu));  // 005CE61A mov byte ptr [esp+0x84], 0x0F
    CallAt(c, R32(0x92220Cu), 0x005CE628);  // 005CE622 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CE628 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005CE62B lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 005CE62F mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x005CE638);  // 005CE633 call 0x0011D640
    c.eax = 0x9BCFE79Fu;  // 005CE638 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CE63D push eax
    Push(c, c.ecx);  // 005CE63E push ecx
    c.ecx = R32(0x921EBCu);  // 005CE63F mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005CE645 mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005CE64B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005CE64D mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005CE651 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005CE658);  // 005CE653 call 0x0011E570
    c.eax = R32(c.esp + 0x2Cu);  // 005CE658 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 005CE65C add esp, 0x08
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x74u, c.esi);  // 005CE661 mov [esp+0x74], esi
    if (ua != ub) {  // 005CE665 jz 0x005CE670
        Push(c, c.eax);  // 005CE667 push eax
        CallAt(c, 0x002F5E10, 0x005CE66D);  // 005CE668 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CE66D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 005CE670 mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 005CE674 pop edi
    c.esi = Pop(c);  // 005CE675 pop esi
    c.ebp = Pop(c);  // 005CE676 pop ebp
    W32(c.fs_base, c.ecx);  // 005CE677 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CE67E pop ebx
    c.esp = c.esp + 0x68u;  // 005CE67F add esp, 0x68
    return Ret(c);  // 005CE682 ret
}

// BroLvl_gela_GetCvarInt_SetCvarInt_skipto (005EABE0): calls the script interface's GScr_GetCvarInt ("skipto"), the script interface's GScr_SetCvarInt ("skipto"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's Scr_QueueNotify (2 times), BroLvl_gela_PositionArray, BroLvl_gela_FriendlyChainByNumber, 0x5C2AB0, BroLvl_gela_PositionArray, BroLvl_gela_FriendlyChainByNumber, 0x5C2AB0, Scr_StartThreadFunctor1, BroLvl_gela_Event00VehicleEndNodes_RunOn_5D6620, BroLvl_gela_SpawnDukwProp_5C8930 ("pos_event2_higgins_drone"), BroLvl_gela_PositionArray, the script interface's GScr_FindZone ("gela_zone08"), Scr_WaitOnObject, BroLvl_gela_FriendlyChainByNumber, 0x5C2AB0, BroLvl_gela_PositionArray, BroLvl_gela_FriendlyChainByNumber, 0x5C2AB0, BroLvl_gela_PositionArray, BroLvl_gela_FriendlyChainByNumber, 0x5C2AB0, BroLvl_gela_PositionArray, BroLvl_gela_FriendlyChainByNumber, BroLvl_gela_PositionArray, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone02", "gela_zone15"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone09", "gela_zone16"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone08", "gela_zone18"), 0x5C2AB0, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone09", "gela_zone15"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone08", "gela_zone16"), BroLvl_gela_PositionArray, BroLvl_gela_FriendlyChainByNumber, 0x5C2AB0, BroLvl_gela_PositionArray, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone02", "gela_zone19"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone08", "gela_zone20"), BroLvl_gela_FriendlyChainByNumber, 0x5C2AB0, the script interface's GScr_SetCvarInt ("skipto") (notify hashes 0xFFFFFFFF, 0x3DCCCCCD, 0x2EC03440); threads of BroScr_MagicBulletShieldDefault; in an SEH frame, its script strings released
void BroLvl_gela_GetCvarInt_SetCvarInt_skipto(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005EABE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005EABE6 push 0xFFFFFFFF
    Push(c, 0x351D93u);  // 005EABE8 push 0x351D93
    Push(c, c.eax);  // 005EABED push eax
    W32(c.fs_base, c.esp);  // 005EABEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005EABF5 sub esp, 0x10
    Push(c, c.ebx);  // 005EABF8 push ebx
    Push(c, c.esi);  // 005EABF9 push esi
    Push(c, c.edi);  // 005EABFA push edi
    Push(c, 0x7F4CCCu);  // 005EABFB push 0x7F4CCC
    CallAt(c, R32(0x9222DCu), 0x005EAC06);  // 005EAC00 call [0x009222DC]
    c.ebx = c.eax;  // 005EAC06 mov ebx, eax
    c.eax = R32(0x922EC0u);  // 005EAC08 mov eax, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 005EAC0D add esp, 0x04
    if (c.ebx == c.eax) {  // 005EAC12 jnz 0x005EAC24
        Push(c, 0x0u);  // 005EAC14 push 0x00
        Push(c, 0x7F4CCCu);  // 005EAC16 push 0x7F4CCC
        CallAt(c, R32(0x9222E8u), 0x005EAC21);  // 005EAC1B call [0x009222E8]
        c.esp = c.esp + 0x8u;  // 005EAC21 add esp, 0x08
    }
    c.eax = R32(0x921EBCu);  // 005EAC24 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005EAC29 mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005EAC2F xor edx, edx
    c.esi = 0u;  // 005EAC31 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005EAC35 setnle dl
    c.ecx = c.edx;  // 005EAC38 mov ecx, edx
    if (c.ecx == 0) goto loc_005EACB7;  // 005EAC3C jz 0x005EACB7
    c.edi = c.edi;  // 005EAC3E mov edi, edi
loc_005EAC40:
    c.edi = c.eax + 0x8ACu;  // 005EAC40 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005EAC49 jnb 0x005EAC52
        c.eax = R32(c.edi);  // 005EAC4B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005EAC4D lea eax, [eax+esi*4]
        goto loc_005EAC66;  // 005EAC50 jmp 0x005EAC66
    }
    c.eax = c.esi + 0x1u;  // 005EAC52 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005EAC55 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005EAC58 push ecx
    Push(c, c.eax);  // 005EAC59 push eax
    c.ecx = c.edi;  // 005EAC5A mov ecx, edi
    CallAt(c, 0x00015A90, 0x005EAC61);  // 005EAC5C call 0x00015A90
    c.edx = R32(c.edi);  // 005EAC61 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005EAC63 lea eax, [edx+esi*4]
loc_005EAC66:
    c.edi = R32(c.eax);  // 005EAC66 mov edi, [eax]
    Push(c, 0xCu);  // 005EAC68 push 0x0C
    CallAt(c, R32(0x922928u), 0x005EAC70);  // 005EAC6A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005EAC70 add esp, 0x04
    if (c.eax != 0) {  // 005EAC75 jz 0x005EAC89
        W32(c.eax, 0x7F5BA0u);  // 005EAC77 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005EAC7D mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.edi);  // 005EAC84 mov [eax+0x08], edi
        goto loc_005EAC8B;  // 005EAC87 jmp 0x005EAC8B
    }
    c.eax = 0u;  // 005EAC89 xor eax, eax
loc_005EAC8B:
    Push(c, 0x0u);  // 005EAC8B push 0x00
    Push(c, c.eax);  // 005EAC8D push eax
    Push(c, c.edi);  // 005EAC8E push edi
    Push(c, 0x0u);  // 005EAC8F push 0x00
    Push(c, 0x0u);  // 005EAC91 push 0x00
    Push(c, 0x0u);  // 005EAC93 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005EAC9B);  // 005EAC95 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005EAC9B mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005EACA0 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x18u;  // 005EACA6 add esp, 0x18
    c.edx = 0u;  // 005EACA9 xor edx, edx
    c.esi = c.esi + 1u;  // 005EACAB inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005EACAE setl dl
    c.ecx = c.edx;  // 005EACB1 mov ecx, edx
    if (c.ecx != 0) goto loc_005EAC40;  // 005EACB5 jnz 0x005EAC40
loc_005EACB7:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8C0u)));  // 005EACB7 mov cl, byte ptr [eax+0x8C0]
    if ((c.ecx & 0xFF) != 0) goto loc_005EB5D4;  // 005EACBF jnz 0x005EB5D4
    if (c.ebx > 0xBu) goto loc_005EB5C4;  // 005EACC8 jnbe 0x005EB5C4
    switch (R32(c.ebx * 4 + 0x5EB5E8u)) {  // 005EACCE jmp [ebx*4+0x5EB5E8]
    case 0x5EB5D4u: goto loc_005EB5D4;
    case 0x5EACD5u: goto loc_005EACD5;
    case 0x5EAD36u: goto loc_005EAD36;
    case 0x5EADF8u: goto loc_005EADF8;
    case 0x5EAF04u: goto loc_005EAF04;
    case 0x5EAFFFu: goto loc_005EAFFF;
    case 0x5EB0BEu: goto loc_005EB0BE;
    case 0x5EB17Du: goto loc_005EB17D;
    case 0x5EB20Fu: goto loc_005EB20F;
    case 0x5EB35Cu: goto loc_005EB35C;
    case 0x5EB498u: goto loc_005EB498;
    default: return Jump(c, R32(c.ebx * 4 + 0x5EB5E8u));
    }
loc_005EACD5:
    Push(c, 0x3DCCCCCDu);  // 005EACD5 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005EACDF);  // 005EACDA call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005EACDF mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005EACE4 add esp, 0x04
    if (c.eax != 0) {  // 005EACE9 jz 0x005EAD11
        c.eax = c.eax + 0x4u;  // 005EACEB add eax, 0x04
        c.eax = R32(c.eax);  // 005EACEE mov eax, [eax]
        Push(c, 0x2EC03440u);  // 005EACF0 push 0x2EC03440
        Push(c, c.eax);  // 005EACF5 push eax
        CallAt(c, R32(0x9221A4u), 0x005EACFC);  // 005EACF6 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 005EACFC add esp, 0x08
        c.ecx = R32(c.esp + 0x1Cu);  // 005EACFF mov ecx, [esp+0x1C]
        W32(c.fs_base, c.ecx);  // 005EAD03 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 005EAD0A pop edi
        c.esi = Pop(c);  // 005EAD0B pop esi
        c.ebx = Pop(c);  // 005EAD0C pop ebx
        c.esp = c.esp + 0x1Cu;  // 005EAD0D add esp, 0x1C
        return Ret(c);  // 005EAD10 ret
    }
    c.eax = 0u;  // 005EAD11 xor eax, eax
    c.eax = R32(c.eax);  // 005EAD13 mov eax, [eax]
    Push(c, 0x2EC03440u);  // 005EAD15 push 0x2EC03440
    Push(c, c.eax);  // 005EAD1A push eax
    CallAt(c, R32(0x9221A4u), 0x005EAD21);  // 005EAD1B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005EAD21 add esp, 0x08
    c.ecx = R32(c.esp + 0x1Cu);  // 005EAD24 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 005EAD28 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 005EAD2F pop edi
    c.esi = Pop(c);  // 005EAD30 pop esi
    c.ebx = Pop(c);  // 005EAD31 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005EAD32 add esp, 0x1C
    return Ret(c);  // 005EAD35 ret
loc_005EAD36:
    LoadSS(c, 0, R32(0x80CF54u));  // 005EAD36 movss xmm0, dword ptr [0x0080CF54]
    Push(c, c.ecx);  // 005EAD3E push ecx
    c.ecx = c.esp;  // 005EAD3F mov ecx, esp
    W32(c.ecx, c.xmm[0].u[0]);  // 005EAD41 movss [ecx], xmm0
    LoadSS(c, 0, R32(0x80CF50u));  // 005EAD45 movss xmm0, dword ptr [0x0080CF50]
    W32(c.esp + 0x1Cu, c.esp);  // 005EAD4D mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005EAD51 push ecx
    c.ecx = c.esp;  // 005EAD52 mov ecx, esp
    W32(c.ecx, c.xmm[0].u[0]);  // 005EAD54 movss [ecx], xmm0
    LoadSS(c, 0, R32(0x80CF4Cu));  // 005EAD58 movss xmm0, dword ptr [0x0080CF4C]
    W32(c.esp + 0x20u, c.esp);  // 005EAD60 mov [esp+0x20], esp
    Push(c, c.ecx);  // 005EAD64 push ecx
    c.ecx = c.esp;  // 005EAD65 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005EAD67 mov [esp+0x24], esp
    W32(c.ecx, c.xmm[0].u[0]);  // 005EAD6B movss [ecx], xmm0
    c.edx = R32(c.eax + 0x4u);  // 005EAD6F mov edx, [eax+0x04]
    Push(c, c.ecx);  // 005EAD72 push ecx
    c.eax = c.eax + 0x4u;  // 005EAD73 add eax, 0x04
    c.ecx = c.esp;  // 005EAD76 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005EAD78 mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 005EAD7C mov [ecx], edx
    CallAt(c, 0x005C7440, 0x005EAD83);  // 005EAD7E call 0x005C7440
    c.eax = R32(0x921EBCu);  // 005EAD83 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005EAD88 add esp, 0x10
    if (c.eax != 0) {  // 005EAD8D jz 0x005EAD94
        c.ecx = c.eax + 0x4u;  // 005EAD8F lea ecx, [eax+0x04]
        goto loc_005EAD96;  // 005EAD92 jmp 0x005EAD96
    }
    c.ecx = 0u;  // 005EAD94 xor ecx, ecx
loc_005EAD96:
    Push(c, c.ecx);  // 005EAD96 push ecx
    c.eax = c.esp;  // 005EAD97 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EAD99 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005EAD9D push ecx
    W32(c.eax, 0x2u);  // 005EAD9E mov dword ptr [eax], 0x02
    c.ecx = R32(c.ecx);  // 005EADA4 mov ecx, [ecx]
    c.eax = c.esp;  // 005EADA6 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EADA8 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005EADAC mov [eax], ecx
    CallAt(c, 0x005C2960, 0x005EADB3);  // 005EADAE call 0x005C2960
    c.eax = R32(0x921EBCu);  // 005EADB3 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EADB8 add esp, 0x08
    if (c.eax != 0) {  // 005EADBD jz 0x005EADC4
        c.ecx = c.eax + 0x4u;  // 005EADBF lea ecx, [eax+0x04]
        goto loc_005EADC6;  // 005EADC2 jmp 0x005EADC6
    }
    c.ecx = 0u;  // 005EADC4 xor ecx, ecx
loc_005EADC6:
    Push(c, c.ecx);  // 005EADC6 push ecx
    c.eax = c.esp;  // 005EADC7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EADC9 mov [esp+0x1C], esp
    W32(c.eax, 0x2u);  // 005EADCD mov dword ptr [eax], 0x02
    c.edx = R32(c.ecx);  // 005EADD3 mov edx, [ecx]
    Push(c, c.ecx);  // 005EADD5 push ecx
    c.eax = c.esp;  // 005EADD6 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EADD8 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005EADDC mov [eax], edx
    CallAt(c, 0x005C2AB0, 0x005EADE3);  // 005EADDE call 0x005C2AB0
    c.esp = c.esp + 0x8u;  // 005EADE3 add esp, 0x08
    c.ecx = R32(c.esp + 0x1Cu);  // 005EADE6 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 005EADEA mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 005EADF1 pop edi
    c.esi = Pop(c);  // 005EADF2 pop esi
    c.ebx = Pop(c);  // 005EADF3 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005EADF4 add esp, 0x1C
    return Ret(c);  // 005EADF7 ret
loc_005EADF8:
    LoadSS(c, 0, R32(0x80CF48u));  // 005EADF8 movss xmm0, dword ptr [0x0080CF48]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005EAE00 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x80CF44u));  // 005EAE06 movss xmm0, dword ptr [0x0080CF44]
    c.ecx = R32(c.esp + 0xCu);  // 005EAE0E mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005EAE12 push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EAE13 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x80CF40u));  // 005EAE19 movss xmm0, dword ptr [0x0080CF40]
    c.edx = R32(c.esp + 0x14u);  // 005EAE21 mov edx, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005EAE25 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 005EAE2B mov ecx, [esp+0x18]
    Push(c, c.edx);  // 005EAE2F push edx
    c.edx = R32(c.eax + 0x4u);  // 005EAE30 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 005EAE33 push ecx
    Push(c, c.ecx);  // 005EAE34 push ecx
    c.ecx = c.esp;  // 005EAE35 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005EAE37 mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 005EAE3B mov [ecx], edx
    CallAt(c, 0x005C7440, 0x005EAE42);  // 005EAE3D call 0x005C7440
    c.eax = R32(0x921EBCu);  // 005EAE42 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005EAE47 add esp, 0x10
    if (c.eax != 0) {  // 005EAE4C jz 0x005EAE53
        c.ecx = c.eax + 0x4u;  // 005EAE4E lea ecx, [eax+0x04]
        goto loc_005EAE55;  // 005EAE51 jmp 0x005EAE55
    }
    c.ecx = 0u;  // 005EAE53 xor ecx, ecx
loc_005EAE55:
    Push(c, c.ecx);  // 005EAE55 push ecx
    c.eax = c.esp;  // 005EAE56 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EAE58 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005EAE5C push ecx
    W32(c.eax, 0x3u);  // 005EAE5D mov dword ptr [eax], 0x03
    c.ecx = R32(c.ecx);  // 005EAE63 mov ecx, [ecx]
    c.eax = c.esp;  // 005EAE65 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EAE67 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005EAE6B mov [eax], ecx
    CallAt(c, 0x005C2960, 0x005EAE72);  // 005EAE6D call 0x005C2960
    c.eax = R32(0x921EBCu);  // 005EAE72 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EAE77 add esp, 0x08
    if (c.eax != 0) {  // 005EAE7C jz 0x005EAE83
        c.ecx = c.eax + 0x4u;  // 005EAE7E lea ecx, [eax+0x04]
        goto loc_005EAE85;  // 005EAE81 jmp 0x005EAE85
    }
    c.ecx = 0u;  // 005EAE83 xor ecx, ecx
loc_005EAE85:
    Push(c, c.ecx);  // 005EAE85 push ecx
    c.eax = c.esp;  // 005EAE86 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EAE88 mov [esp+0x1C], esp
    W32(c.eax, 0x3u);  // 005EAE8C mov dword ptr [eax], 0x03
    c.edx = R32(c.ecx);  // 005EAE92 mov edx, [ecx]
    Push(c, c.ecx);  // 005EAE94 push ecx
    c.eax = c.esp;  // 005EAE95 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EAE97 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005EAE9B mov [eax], edx
    CallAt(c, 0x005C2AB0, 0x005EAEA2);  // 005EAE9D call 0x005C2AB0
    c.eax = R32(0x921EBCu);  // 005EAEA2 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EAEA7 add esp, 0x08
    if (c.eax != 0) {  // 005EAEAC jz 0x005EAEB3
        c.eax = c.eax + 0x4u;  // 005EAEAE add eax, 0x04
        goto loc_005EAEB5;  // 005EAEB1 jmp 0x005EAEB5
    }
    c.eax = 0u;  // 005EAEB3 xor eax, eax
loc_005EAEB5:
    c.eax = R32(c.eax);  // 005EAEB5 mov eax, [eax]
    Push(c, c.ecx);  // 005EAEB7 push ecx
    c.ecx = c.esp;  // 005EAEB8 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EAEBA mov [esp+0x1C], esp
    Push(c, 0x5E9C80u);  // 005EAEBE push 0x5E9C80
    Push(c, 0x0u);  // 005EAEC3 push 0x00
    Push(c, 0x0u);  // 005EAEC5 push 0x00
    Push(c, 0x0u);  // 005EAEC7 push 0x00
    Push(c, 0x0u);  // 005EAEC9 push 0x00
    W32(c.ecx, c.eax);  // 005EAECB mov [ecx], eax
    CallAt(c, 0x0011A910, 0x005EAED2);  // 005EAECD call 0x0011A910
    CallAt(c, 0x005D6620, 0x005EAED7);  // 005EAED2 call 0x005D6620
    c.esp = c.esp + 0x14u;  // 005EAED7 add esp, 0x14
    c.ecx = c.esp;  // 005EAEDA mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EAEDC mov [esp+0x1C], esp
    Push(c, 0x80B854u);  // 005EAEE0 push 0x80B854
    CallAt(c, 0x0011EB50, 0x005EAEEA);  // 005EAEE5 call 0x0011EB50
    CallAt(c, 0x005C8930, 0x005EAEEF);  // 005EAEEA call 0x005C8930
    c.esp = c.esp + 0x4u;  // 005EAEEF add esp, 0x04
    c.ecx = R32(c.esp + 0x1Cu);  // 005EAEF2 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 005EAEF6 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 005EAEFD pop edi
    c.esi = Pop(c);  // 005EAEFE pop esi
    c.ebx = Pop(c);  // 005EAEFF pop ebx
    c.esp = c.esp + 0x1Cu;  // 005EAF00 add esp, 0x1C
    return Ret(c);  // 005EAF03 ret
loc_005EAF04:
    LoadSS(c, 0, R32(0x808C74u));  // 005EAF04 movss xmm0, dword ptr [0x00808C74]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EAF0C movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 005EAF12 mov ecx, [esp+0x14]
    LoadSS(c, 0, R32(0x80CF3Cu));  // 005EAF16 movss xmm0, dword ptr [0x0080CF3C]
    Push(c, c.ecx);  // 005EAF1E push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EAF1F movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x80CF38u));  // 005EAF25 movss xmm0, dword ptr [0x0080CF38]
    c.edx = R32(c.esp + 0x14u);  // 005EAF2D mov edx, [esp+0x14]
    Push(c, c.edx);  // 005EAF31 push edx
    c.edx = R32(c.eax + 0x4u);  // 005EAF32 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EAF35 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 005EAF3B mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EAF3F push ecx
    Push(c, c.ecx);  // 005EAF40 push ecx
    c.ecx = c.esp;  // 005EAF41 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005EAF43 mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 005EAF47 mov [ecx], edx
    CallAt(c, 0x005C7440, 0x005EAF4E);  // 005EAF49 call 0x005C7440
    c.esp = c.esp + 0x10u;  // 005EAF4E add esp, 0x10
    Push(c, 0x808FC4u);  // 005EAF51 push 0x808FC4
    c.ecx = c.esp + 0x18u;  // 005EAF56 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005EAF5F);  // 005EAF5A call 0x0011EB50
    Push(c, c.eax);  // 005EAF5F push eax
    W32(c.esp + 0x28u, 0x0u);  // 005EAF60 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x922494u), 0x005EAF6E);  // 005EAF68 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 005EAF6E add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 005EAF71 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 005EAF75 mov esi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005EAF77 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EAF84);  // 005EAF7F call 0x0011D640
    Push(c, c.esi);  // 005EAF84 push esi
    CallAt(c, 0x0011E780, 0x005EAF8A);  // 005EAF85 call 0x0011E780
    c.eax = R32(0x921EBCu);  // 005EAF8A mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005EAF8F add esp, 0x04
    if (c.eax != 0) {  // 005EAF94 jz 0x005EAF9B
        c.ecx = c.eax + 0x4u;  // 005EAF96 lea ecx, [eax+0x04]
        goto loc_005EAF9D;  // 005EAF99 jmp 0x005EAF9D
    }
    c.ecx = 0u;  // 005EAF9B xor ecx, ecx
loc_005EAF9D:
    Push(c, c.ecx);  // 005EAF9D push ecx
    c.eax = c.esp;  // 005EAF9E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EAFA0 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005EAFA4 push ecx
    W32(c.eax, 0x4u);  // 005EAFA5 mov dword ptr [eax], 0x04
    c.ecx = R32(c.ecx);  // 005EAFAB mov ecx, [ecx]
    c.eax = c.esp;  // 005EAFAD mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EAFAF mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005EAFB3 mov [eax], ecx
    CallAt(c, 0x005C2960, 0x005EAFBA);  // 005EAFB5 call 0x005C2960
    c.eax = R32(0x921EBCu);  // 005EAFBA mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EAFBF add esp, 0x08
    if (c.eax != 0) {  // 005EAFC4 jz 0x005EAFCB
        c.ecx = c.eax + 0x4u;  // 005EAFC6 lea ecx, [eax+0x04]
        goto loc_005EAFCD;  // 005EAFC9 jmp 0x005EAFCD
    }
    c.ecx = 0u;  // 005EAFCB xor ecx, ecx
loc_005EAFCD:
    Push(c, c.ecx);  // 005EAFCD push ecx
    c.eax = c.esp;  // 005EAFCE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EAFD0 mov [esp+0x1C], esp
    W32(c.eax, 0x4u);  // 005EAFD4 mov dword ptr [eax], 0x04
    c.edx = R32(c.ecx);  // 005EAFDA mov edx, [ecx]
    Push(c, c.ecx);  // 005EAFDC push ecx
    c.eax = c.esp;  // 005EAFDD mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EAFDF mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005EAFE3 mov [eax], edx
    CallAt(c, 0x005C2AB0, 0x005EAFEA);  // 005EAFE5 call 0x005C2AB0
    c.esp = c.esp + 0x8u;  // 005EAFEA add esp, 0x08
    c.ecx = R32(c.esp + 0x1Cu);  // 005EAFED mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 005EAFF1 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 005EAFF8 pop edi
    c.esi = Pop(c);  // 005EAFF9 pop esi
    c.ebx = Pop(c);  // 005EAFFA pop ebx
    c.esp = c.esp + 0x1Cu;  // 005EAFFB add esp, 0x1C
    return Ret(c);  // 005EAFFE ret
loc_005EAFFF:
    LoadSS(c, 0, R32(0x80CF34u));  // 005EAFFF movss xmm0, dword ptr [0x0080CF34]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EB007 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 005EB00D mov ecx, [esp+0x14]
    LoadSS(c, 0, R32(0x80CF30u));  // 005EB011 movss xmm0, dword ptr [0x0080CF30]
    Push(c, c.ecx);  // 005EB019 push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EB01A movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EB7Cu));  // 005EB020 movss xmm0, dword ptr [0x0083EB7C]
    c.edx = R32(c.esp + 0x14u);  // 005EB028 mov edx, [esp+0x14]
    Push(c, c.edx);  // 005EB02C push edx
    c.edx = R32(c.eax + 0x4u);  // 005EB02D mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EB030 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 005EB036 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EB03A push ecx
    Push(c, c.ecx);  // 005EB03B push ecx
    c.ecx = c.esp;  // 005EB03C mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005EB03E mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 005EB042 mov [ecx], edx
    CallAt(c, 0x005C7440, 0x005EB049);  // 005EB044 call 0x005C7440
    c.eax = R32(0x921EBCu);  // 005EB049 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005EB04E add esp, 0x10
    if (c.eax != 0) {  // 005EB053 jz 0x005EB05A
        c.ecx = c.eax + 0x4u;  // 005EB055 lea ecx, [eax+0x04]
        goto loc_005EB05C;  // 005EB058 jmp 0x005EB05C
    }
    c.ecx = 0u;  // 005EB05A xor ecx, ecx
loc_005EB05C:
    Push(c, c.ecx);  // 005EB05C push ecx
    c.eax = c.esp;  // 005EB05D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB05F mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005EB063 push ecx
    W32(c.eax, 0x5u);  // 005EB064 mov dword ptr [eax], 0x05
    c.ecx = R32(c.ecx);  // 005EB06A mov ecx, [ecx]
    c.eax = c.esp;  // 005EB06C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EB06E mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005EB072 mov [eax], ecx
    CallAt(c, 0x005C2960, 0x005EB079);  // 005EB074 call 0x005C2960
    c.eax = R32(0x921EBCu);  // 005EB079 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EB07E add esp, 0x08
    if (c.eax != 0) {  // 005EB083 jz 0x005EB08A
        c.ecx = c.eax + 0x4u;  // 005EB085 lea ecx, [eax+0x04]
        goto loc_005EB08C;  // 005EB088 jmp 0x005EB08C
    }
    c.ecx = 0u;  // 005EB08A xor ecx, ecx
loc_005EB08C:
    Push(c, c.ecx);  // 005EB08C push ecx
    c.eax = c.esp;  // 005EB08D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB08F mov [esp+0x1C], esp
    W32(c.eax, 0x5u);  // 005EB093 mov dword ptr [eax], 0x05
    c.edx = R32(c.ecx);  // 005EB099 mov edx, [ecx]
    Push(c, c.ecx);  // 005EB09B push ecx
    c.eax = c.esp;  // 005EB09C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EB09E mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005EB0A2 mov [eax], edx
    CallAt(c, 0x005C2AB0, 0x005EB0A9);  // 005EB0A4 call 0x005C2AB0
    c.esp = c.esp + 0x8u;  // 005EB0A9 add esp, 0x08
    c.ecx = R32(c.esp + 0x1Cu);  // 005EB0AC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 005EB0B0 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 005EB0B7 pop edi
    c.esi = Pop(c);  // 005EB0B8 pop esi
    c.ebx = Pop(c);  // 005EB0B9 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005EB0BA add esp, 0x1C
    return Ret(c);  // 005EB0BD ret
loc_005EB0BE:
    LoadSS(c, 0, R32(0x80CF2Cu));  // 005EB0BE movss xmm0, dword ptr [0x0080CF2C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EB0C6 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 005EB0CC mov ecx, [esp+0x14]
    LoadSS(c, 0, R32(0x80CF28u));  // 005EB0D0 movss xmm0, dword ptr [0x0080CF28]
    Push(c, c.ecx);  // 005EB0D8 push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EB0D9 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x80CF24u));  // 005EB0DF movss xmm0, dword ptr [0x0080CF24]
    c.edx = R32(c.esp + 0x14u);  // 005EB0E7 mov edx, [esp+0x14]
    Push(c, c.edx);  // 005EB0EB push edx
    c.edx = R32(c.eax + 0x4u);  // 005EB0EC mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EB0EF movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 005EB0F5 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EB0F9 push ecx
    Push(c, c.ecx);  // 005EB0FA push ecx
    c.ecx = c.esp;  // 005EB0FB mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005EB0FD mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 005EB101 mov [ecx], edx
    CallAt(c, 0x005C7440, 0x005EB108);  // 005EB103 call 0x005C7440
    c.eax = R32(0x921EBCu);  // 005EB108 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005EB10D add esp, 0x10
    if (c.eax != 0) {  // 005EB112 jz 0x005EB119
        c.ecx = c.eax + 0x4u;  // 005EB114 lea ecx, [eax+0x04]
        goto loc_005EB11B;  // 005EB117 jmp 0x005EB11B
    }
    c.ecx = 0u;  // 005EB119 xor ecx, ecx
loc_005EB11B:
    Push(c, c.ecx);  // 005EB11B push ecx
    c.eax = c.esp;  // 005EB11C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB11E mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005EB122 push ecx
    W32(c.eax, 0x6u);  // 005EB123 mov dword ptr [eax], 0x06
    c.ecx = R32(c.ecx);  // 005EB129 mov ecx, [ecx]
    c.eax = c.esp;  // 005EB12B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EB12D mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005EB131 mov [eax], ecx
    CallAt(c, 0x005C2960, 0x005EB138);  // 005EB133 call 0x005C2960
    c.eax = R32(0x921EBCu);  // 005EB138 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EB13D add esp, 0x08
    if (c.eax != 0) {  // 005EB142 jz 0x005EB149
        c.ecx = c.eax + 0x4u;  // 005EB144 lea ecx, [eax+0x04]
        goto loc_005EB14B;  // 005EB147 jmp 0x005EB14B
    }
    c.ecx = 0u;  // 005EB149 xor ecx, ecx
loc_005EB14B:
    Push(c, c.ecx);  // 005EB14B push ecx
    c.eax = c.esp;  // 005EB14C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB14E mov [esp+0x1C], esp
    W32(c.eax, 0x6u);  // 005EB152 mov dword ptr [eax], 0x06
    c.edx = R32(c.ecx);  // 005EB158 mov edx, [ecx]
    Push(c, c.ecx);  // 005EB15A push ecx
    c.eax = c.esp;  // 005EB15B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EB15D mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005EB161 mov [eax], edx
    CallAt(c, 0x005C2AB0, 0x005EB168);  // 005EB163 call 0x005C2AB0
    c.esp = c.esp + 0x8u;  // 005EB168 add esp, 0x08
    c.ecx = R32(c.esp + 0x1Cu);  // 005EB16B mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 005EB16F mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 005EB176 pop edi
    c.esi = Pop(c);  // 005EB177 pop esi
    c.ebx = Pop(c);  // 005EB178 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005EB179 add esp, 0x1C
    return Ret(c);  // 005EB17C ret
loc_005EB17D:
    LoadSS(c, 0, R32(0x83EDD4u));  // 005EB17D movss xmm0, dword ptr [0x0083EDD4]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EB185 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 005EB18B mov ecx, [esp+0x14]
    LoadSS(c, 0, R32(0x80CF20u));  // 005EB18F movss xmm0, dword ptr [0x0080CF20]
    Push(c, c.ecx);  // 005EB197 push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EB198 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x80CF1Cu));  // 005EB19E movss xmm0, dword ptr [0x0080CF1C]
    c.edx = R32(c.esp + 0x14u);  // 005EB1A6 mov edx, [esp+0x14]
    Push(c, c.edx);  // 005EB1AA push edx
    c.edx = R32(c.eax + 0x4u);  // 005EB1AB mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EB1AE movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 005EB1B4 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EB1B8 push ecx
    Push(c, c.ecx);  // 005EB1B9 push ecx
    c.ecx = c.esp;  // 005EB1BA mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005EB1BC mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 005EB1C0 mov [ecx], edx
    CallAt(c, 0x005C7440, 0x005EB1C7);  // 005EB1C2 call 0x005C7440
    c.eax = R32(0x921EBCu);  // 005EB1C7 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005EB1CC add esp, 0x10
    if (c.eax != 0) {  // 005EB1D1 jz 0x005EB1D8
        c.ecx = c.eax + 0x4u;  // 005EB1D3 lea ecx, [eax+0x04]
        goto loc_005EB1DA;  // 005EB1D6 jmp 0x005EB1DA
    }
    c.ecx = 0u;  // 005EB1D8 xor ecx, ecx
loc_005EB1DA:
    Push(c, c.ecx);  // 005EB1DA push ecx
    c.eax = c.esp;  // 005EB1DB mov eax, esp
    W32(c.eax, 0x8u);  // 005EB1DD mov dword ptr [eax], 0x08
loc_005EB1E3:
    W32(c.esp + 0x1Cu, c.esp);  // 005EB1E3 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005EB1E7 push ecx
    c.ecx = R32(c.ecx);  // 005EB1E8 mov ecx, [ecx]
    c.eax = c.esp;  // 005EB1EA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EB1EC mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005EB1F0 mov [eax], ecx
    CallAt(c, 0x005C2960, 0x005EB1F7);  // 005EB1F2 call 0x005C2960
    c.eax = R32(0x921EBCu);  // 005EB1F7 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EB1FC add esp, 0x08
    if (c.eax == 0) goto loc_005EB328;  // 005EB201 jz 0x005EB328
    c.eax = c.eax + 0x4u;  // 005EB207 add eax, 0x04
    goto loc_005EB32A;  // 005EB20A jmp 0x005EB32A
loc_005EB20F:
    LoadSS(c, 0, R32(0x83EE48u));  // 005EB20F movss xmm0, dword ptr [0x0083EE48]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EB217 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 005EB21D mov ecx, [esp+0x14]
    LoadSS(c, 0, R32(0x83EC28u));  // 005EB221 movss xmm0, dword ptr [0x0083EC28]
    Push(c, c.ecx);  // 005EB229 push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EB22A movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x80CF18u));  // 005EB230 movss xmm0, dword ptr [0x0080CF18]
    c.edx = R32(c.esp + 0x14u);  // 005EB238 mov edx, [esp+0x14]
    Push(c, c.edx);  // 005EB23C push edx
    c.edx = R32(c.eax + 0x4u);  // 005EB23D mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EB240 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 005EB246 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EB24A push ecx
    Push(c, c.ecx);  // 005EB24B push ecx
    c.ecx = c.esp;  // 005EB24C mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005EB24E mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 005EB252 mov [ecx], edx
    CallAt(c, 0x005C7440, 0x005EB259);  // 005EB254 call 0x005C7440
    c.esp = c.esp + 0xCu;  // 005EB259 add esp, 0x0C
    c.ecx = c.esp;  // 005EB25C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB25E mov [esp+0x1C], esp
    Push(c, 0x80B920u);  // 005EB262 push 0x80B920
    CallAt(c, 0x0011EB50, 0x005EB26C);  // 005EB267 call 0x0011EB50
    Push(c, c.ecx);  // 005EB26C push ecx
    c.ecx = c.esp;  // 005EB26D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005EB26F mov [esp+0x18], esp
    Push(c, 0x809218u);  // 005EB273 push 0x809218
    W32(c.esp + 0x30u, 0x1u);  // 005EB278 mov dword ptr [esp+0x30], 0x01
    CallAt(c, 0x0011EB50, 0x005EB285);  // 005EB280 call 0x0011EB50
    c.esi = c.esi | 0xFFFFFFFFu;  // 005EB285 or esi, 0xFFFFFFFF
    W32(c.esp + 0x2Cu, c.esi);  // 005EB288 mov [esp+0x2C], esi
    CallAt(c, 0x005BD8D0, 0x005EB291);  // 005EB28C call 0x005BD8D0
    c.esp = c.esp + 0x4u;  // 005EB291 add esp, 0x04
    c.ecx = c.esp;  // 005EB294 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB296 mov [esp+0x1C], esp
    Push(c, 0x8091F4u);  // 005EB29A push 0x8091F4
    CallAt(c, 0x0011EB50, 0x005EB2A4);  // 005EB29F call 0x0011EB50
    Push(c, c.ecx);  // 005EB2A4 push ecx
    c.ecx = c.esp;  // 005EB2A5 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005EB2A7 mov [esp+0x18], esp
    Push(c, 0x8091DCu);  // 005EB2AB push 0x8091DC
    W32(c.esp + 0x30u, 0x2u);  // 005EB2B0 mov dword ptr [esp+0x30], 0x02
    CallAt(c, 0x0011EB50, 0x005EB2BD);  // 005EB2B8 call 0x0011EB50
    W32(c.esp + 0x2Cu, c.esi);  // 005EB2BD mov [esp+0x2C], esi
    CallAt(c, 0x005BD8D0, 0x005EB2C6);  // 005EB2C1 call 0x005BD8D0
    c.esp = c.esp + 0x4u;  // 005EB2C6 add esp, 0x04
    c.ecx = c.esp;  // 005EB2C9 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB2CB mov [esp+0x1C], esp
    Push(c, 0x808FC4u);  // 005EB2CF push 0x808FC4
    CallAt(c, 0x0011EB50, 0x005EB2D9);  // 005EB2D4 call 0x0011EB50
    Push(c, c.ecx);  // 005EB2D9 push ecx
    c.ecx = c.esp;  // 005EB2DA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005EB2DC mov [esp+0x18], esp
    Push(c, 0x8091D0u);  // 005EB2E0 push 0x8091D0
    W32(c.esp + 0x30u, 0x3u);  // 005EB2E5 mov dword ptr [esp+0x30], 0x03
    CallAt(c, 0x0011EB50, 0x005EB2F2);  // 005EB2ED call 0x0011EB50
    W32(c.esp + 0x2Cu, c.esi);  // 005EB2F2 mov [esp+0x2C], esi
    CallAt(c, 0x005BD8D0, 0x005EB2FB);  // 005EB2F6 call 0x005BD8D0
    c.eax = R32(0x921EBCu);  // 005EB2FB mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EB300 add esp, 0x08
    if (c.eax != 0) {  // 005EB305 jz 0x005EB318
        c.ecx = c.eax + 0x4u;  // 005EB307 lea ecx, [eax+0x04]
        Push(c, c.ecx);  // 005EB30A push ecx
        c.eax = c.esp;  // 005EB30B mov eax, esp
        W32(c.eax, 0x9u);  // 005EB30D mov dword ptr [eax], 0x09
        goto loc_005EB1E3;  // 005EB313 jmp 0x005EB1E3
    }
    c.ecx = 0u;  // 005EB318 xor ecx, ecx
    Push(c, c.ecx);  // 005EB31A push ecx
    c.eax = c.esp;  // 005EB31B mov eax, esp
    W32(c.eax, 0x9u);  // 005EB31D mov dword ptr [eax], 0x09
    goto loc_005EB1E3;  // 005EB323 jmp 0x005EB1E3
loc_005EB328:
    c.eax = 0u;  // 005EB328 xor eax, eax
loc_005EB32A:
    Push(c, c.ecx);  // 005EB32A push ecx
    c.ecx = c.esp;  // 005EB32B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB32D mov [esp+0x1C], esp
    W32(c.ecx, 0x7u);  // 005EB331 mov dword ptr [ecx], 0x07
    c.edx = R32(c.eax);  // 005EB337 mov edx, [eax]
    Push(c, c.ecx);  // 005EB339 push ecx
    c.ecx = c.esp;  // 005EB33A mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005EB33C mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 005EB340 mov [ecx], edx
    CallAt(c, 0x005C2AB0, 0x005EB347);  // 005EB342 call 0x005C2AB0
    c.esp = c.esp + 0x8u;  // 005EB347 add esp, 0x08
    c.ecx = R32(c.esp + 0x1Cu);  // 005EB34A mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 005EB34E mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 005EB355 pop edi
    c.esi = Pop(c);  // 005EB356 pop esi
    c.ebx = Pop(c);  // 005EB357 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005EB358 add esp, 0x1C
    return Ret(c);  // 005EB35B ret
loc_005EB35C:
    Push(c, c.ecx);  // 005EB35C push ecx
    c.ecx = c.esp;  // 005EB35D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB35F mov [esp+0x1C], esp
    Push(c, 0x8091F4u);  // 005EB363 push 0x8091F4
    CallAt(c, 0x0011EB50, 0x005EB36D);  // 005EB368 call 0x0011EB50
    Push(c, c.ecx);  // 005EB36D push ecx
    c.ecx = c.esp;  // 005EB36E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005EB370 mov [esp+0x18], esp
    Push(c, 0x809218u);  // 005EB374 push 0x809218
    W32(c.esp + 0x30u, 0x4u);  // 005EB379 mov dword ptr [esp+0x30], 0x04
    CallAt(c, 0x0011EB50, 0x005EB386);  // 005EB381 call 0x0011EB50
    c.esi = c.esi | 0xFFFFFFFFu;  // 005EB386 or esi, 0xFFFFFFFF
    W32(c.esp + 0x2Cu, c.esi);  // 005EB389 mov [esp+0x2C], esi
    CallAt(c, 0x005BD8D0, 0x005EB392);  // 005EB38D call 0x005BD8D0
    c.esp = c.esp + 0x4u;  // 005EB392 add esp, 0x04
    c.ecx = c.esp;  // 005EB395 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB397 mov [esp+0x1C], esp
    Push(c, 0x808FC4u);  // 005EB39B push 0x808FC4
    CallAt(c, 0x0011EB50, 0x005EB3A5);  // 005EB3A0 call 0x0011EB50
    Push(c, c.ecx);  // 005EB3A5 push ecx
    c.ecx = c.esp;  // 005EB3A6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005EB3A8 mov [esp+0x18], esp
    Push(c, 0x8091DCu);  // 005EB3AC push 0x8091DC
    W32(c.esp + 0x30u, 0x5u);  // 005EB3B1 mov dword ptr [esp+0x30], 0x05
    CallAt(c, 0x0011EB50, 0x005EB3BE);  // 005EB3B9 call 0x0011EB50
    W32(c.esp + 0x2Cu, c.esi);  // 005EB3BE mov [esp+0x2C], esi
    CallAt(c, 0x005BD8D0, 0x005EB3C7);  // 005EB3C2 call 0x005BD8D0
    c.eax = R32(0x921EBCu);  // 005EB3C7 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EB3CC add esp, 0x08
    if (c.eax != 0) {  // 005EB3D1 jz 0x005EB3D8
        c.ecx = c.eax + 0x4u;  // 005EB3D3 lea ecx, [eax+0x04]
        goto loc_005EB3DA;  // 005EB3D6 jmp 0x005EB3DA
    }
    c.ecx = 0u;  // 005EB3D8 xor ecx, ecx
loc_005EB3DA:
    LoadSS(c, 0, R32(0x7FF264u));  // 005EB3DA movss xmm0, dword ptr [0x007FF264]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005EB3E2 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x80CF14u));  // 005EB3E8 movss xmm0, dword ptr [0x0080CF14]
    c.eax = R32(c.esp + 0x10u);  // 005EB3F0 mov eax, [esp+0x10]
    Push(c, c.eax);  // 005EB3F4 push eax
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005EB3F5 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x80CF10u));  // 005EB3FB movss xmm0, dword ptr [0x0080CF10]
    c.edx = R32(c.esp + 0x10u);  // 005EB403 mov edx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005EB407 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 005EB40D mov eax, [esp+0x1C]
    Push(c, c.edx);  // 005EB411 push edx
    Push(c, c.eax);  // 005EB412 push eax
    Push(c, c.ecx);  // 005EB413 push ecx
    c.ecx = R32(c.ecx);  // 005EB414 mov ecx, [ecx]
    c.eax = c.esp;  // 005EB416 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005EB418 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 005EB41C mov [eax], ecx
    CallAt(c, 0x005C7440, 0x005EB423);  // 005EB41E call 0x005C7440
    c.eax = R32(0x921EBCu);  // 005EB423 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005EB428 add esp, 0x10
    if (c.eax != 0) {  // 005EB42D jz 0x005EB434
        c.ecx = c.eax + 0x4u;  // 005EB42F lea ecx, [eax+0x04]
        goto loc_005EB436;  // 005EB432 jmp 0x005EB436
    }
    c.ecx = 0u;  // 005EB434 xor ecx, ecx
loc_005EB436:
    Push(c, c.ecx);  // 005EB436 push ecx
    c.eax = c.esp;  // 005EB437 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB439 mov [esp+0x1C], esp
    W32(c.eax, 0xAu);  // 005EB43D mov dword ptr [eax], 0x0A
    c.edx = R32(c.ecx);  // 005EB443 mov edx, [ecx]
    Push(c, c.ecx);  // 005EB445 push ecx
    c.eax = c.esp;  // 005EB446 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EB448 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005EB44C mov [eax], edx
    CallAt(c, 0x005C2960, 0x005EB453);  // 005EB44E call 0x005C2960
    c.eax = R32(0x921EBCu);  // 005EB453 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EB458 add esp, 0x08
    if (c.eax != 0) {  // 005EB45D jz 0x005EB464
        c.eax = c.eax + 0x4u;  // 005EB45F add eax, 0x04
        goto loc_005EB466;  // 005EB462 jmp 0x005EB466
    }
    c.eax = 0u;  // 005EB464 xor eax, eax
loc_005EB466:
    Push(c, c.ecx);  // 005EB466 push ecx
    c.ecx = c.esp;  // 005EB467 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB469 mov [esp+0x1C], esp
    W32(c.ecx, 0x7u);  // 005EB46D mov dword ptr [ecx], 0x07
    c.eax = R32(c.eax);  // 005EB473 mov eax, [eax]
    Push(c, c.ecx);  // 005EB475 push ecx
    c.ecx = c.esp;  // 005EB476 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005EB478 mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 005EB47C mov [ecx], eax
    CallAt(c, 0x005C2AB0, 0x005EB483);  // 005EB47E call 0x005C2AB0
    c.esp = c.esp + 0x8u;  // 005EB483 add esp, 0x08
    c.ecx = R32(c.esp + 0x1Cu);  // 005EB486 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 005EB48A mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 005EB491 pop edi
    c.esi = Pop(c);  // 005EB492 pop esi
    c.ebx = Pop(c);  // 005EB493 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005EB494 add esp, 0x1C
    return Ret(c);  // 005EB497 ret
loc_005EB498:
    LoadSS(c, 0, R32(0x80CF0Cu));  // 005EB498 movss xmm0, dword ptr [0x0080CF0C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005EB4A0 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x80CF08u));  // 005EB4A6 movss xmm0, dword ptr [0x0080CF08]
    c.ecx = R32(c.esp + 0x18u);  // 005EB4AE mov ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005EB4B2 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 005EB4B8 mov edx, [esp+0x14]
    LoadSS(c, 0, R32(0x80CF04u));  // 005EB4BC movss xmm0, dword ptr [0x0080CF04]
    Push(c, c.ecx);  // 005EB4C4 push ecx
    Push(c, c.edx);  // 005EB4C5 push edx
    c.edx = R32(c.eax + 0x4u);  // 005EB4C6 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005EB4C9 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 005EB4CF mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EB4D3 push ecx
    Push(c, c.ecx);  // 005EB4D4 push ecx
    c.ecx = c.esp;  // 005EB4D5 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005EB4D7 mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 005EB4DB mov [ecx], edx
    CallAt(c, 0x005C7440, 0x005EB4E2);  // 005EB4DD call 0x005C7440
    c.esp = c.esp + 0xCu;  // 005EB4E2 add esp, 0x0C
    c.ecx = c.esp;  // 005EB4E5 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB4E7 mov [esp+0x1C], esp
    Push(c, 0x80B920u);  // 005EB4EB push 0x80B920
    CallAt(c, 0x0011EB50, 0x005EB4F5);  // 005EB4F0 call 0x0011EB50
    Push(c, c.ecx);  // 005EB4F5 push ecx
    c.ecx = c.esp;  // 005EB4F6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005EB4F8 mov [esp+0x18], esp
    Push(c, 0x8092B0u);  // 005EB4FC push 0x8092B0
    W32(c.esp + 0x30u, 0x6u);  // 005EB501 mov dword ptr [esp+0x30], 0x06
    CallAt(c, 0x0011EB50, 0x005EB50E);  // 005EB509 call 0x0011EB50
    c.esi = c.esi | 0xFFFFFFFFu;  // 005EB50E or esi, 0xFFFFFFFF
    W32(c.esp + 0x2Cu, c.esi);  // 005EB511 mov [esp+0x2C], esi
    CallAt(c, 0x005BD8D0, 0x005EB51A);  // 005EB515 call 0x005BD8D0
    c.esp = c.esp + 0x4u;  // 005EB51A add esp, 0x04
    c.ecx = c.esp;  // 005EB51D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB51F mov [esp+0x1C], esp
    Push(c, 0x808FC4u);  // 005EB523 push 0x808FC4
    CallAt(c, 0x0011EB50, 0x005EB52D);  // 005EB528 call 0x0011EB50
    Push(c, c.ecx);  // 005EB52D push ecx
    c.ecx = c.esp;  // 005EB52E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005EB530 mov [esp+0x18], esp
    Push(c, 0x808AB0u);  // 005EB534 push 0x808AB0
    W32(c.esp + 0x30u, 0x7u);  // 005EB539 mov dword ptr [esp+0x30], 0x07
    CallAt(c, 0x0011EB50, 0x005EB546);  // 005EB541 call 0x0011EB50
    W32(c.esp + 0x2Cu, c.esi);  // 005EB546 mov [esp+0x2C], esi
    CallAt(c, 0x005BD8D0, 0x005EB54F);  // 005EB54A call 0x005BD8D0
    c.eax = R32(0x921EBCu);  // 005EB54F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EB554 add esp, 0x08
    if (c.eax != 0) {  // 005EB559 jz 0x005EB560
        c.ecx = c.eax + 0x4u;  // 005EB55B lea ecx, [eax+0x04]
        goto loc_005EB562;  // 005EB55E jmp 0x005EB562
    }
    c.ecx = 0u;  // 005EB560 xor ecx, ecx
loc_005EB562:
    Push(c, c.ecx);  // 005EB562 push ecx
    c.eax = c.esp;  // 005EB563 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB565 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005EB569 push ecx
    W32(c.eax, 0xBu);  // 005EB56A mov dword ptr [eax], 0x0B
    c.ecx = R32(c.ecx);  // 005EB570 mov ecx, [ecx]
    c.eax = c.esp;  // 005EB572 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EB574 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005EB578 mov [eax], ecx
    CallAt(c, 0x005C2960, 0x005EB57F);  // 005EB57A call 0x005C2960
    c.eax = R32(0x921EBCu);  // 005EB57F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EB584 add esp, 0x08
    if (c.eax != 0) {  // 005EB589 jz 0x005EB590
        c.ecx = c.eax + 0x4u;  // 005EB58B lea ecx, [eax+0x04]
        goto loc_005EB592;  // 005EB58E jmp 0x005EB592
    }
    c.ecx = 0u;  // 005EB590 xor ecx, ecx
loc_005EB592:
    Push(c, c.ecx);  // 005EB592 push ecx
    c.eax = c.esp;  // 005EB593 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EB595 mov [esp+0x1C], esp
    W32(c.eax, 0x7u);  // 005EB599 mov dword ptr [eax], 0x07
    c.edx = R32(c.ecx);  // 005EB59F mov edx, [ecx]
    Push(c, c.ecx);  // 005EB5A1 push ecx
    c.eax = c.esp;  // 005EB5A2 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EB5A4 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005EB5A8 mov [eax], edx
    CallAt(c, 0x005C2AB0, 0x005EB5AF);  // 005EB5AA call 0x005C2AB0
    c.esp = c.esp + 0x8u;  // 005EB5AF add esp, 0x08
    c.ecx = R32(c.esp + 0x1Cu);  // 005EB5B2 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 005EB5B6 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 005EB5BD pop edi
    c.esi = Pop(c);  // 005EB5BE pop esi
    c.ebx = Pop(c);  // 005EB5BF pop ebx
    c.esp = c.esp + 0x1Cu;  // 005EB5C0 add esp, 0x1C
    return Ret(c);  // 005EB5C3 ret
loc_005EB5C4:
    Push(c, 0x0u);  // 005EB5C4 push 0x00
    Push(c, 0x7F4CCCu);  // 005EB5C6 push 0x7F4CCC
    CallAt(c, R32(0x9222E8u), 0x005EB5D1);  // 005EB5CB call [0x009222E8]
    c.esp = c.esp + 0x8u;  // 005EB5D1 add esp, 0x08
loc_005EB5D4:
    c.ecx = R32(c.esp + 0x1Cu);  // 005EB5D4 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 005EB5D8 pop edi
    c.esi = Pop(c);  // 005EB5D9 pop esi
    W32(c.fs_base, c.ecx);  // 005EB5DA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005EB5E1 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005EB5E2 add esp, 0x1C
    return Ret(c);  // 005EB5E5 ret
}

// BroLvl_gela_Event1DukwSquad (005F1020): calls the script interface's ScrEnt_SetAnimname ("hawkins"), the script interface's ScrEnt_SetAnimname ("denley"), the script interface's ScrEnt_SetAnimname ("bloomfield"), the script interface's ScrEnt_SetAnimname ("kelly"), the script interface's GScr_GetEntArray ("entDukw_evnt01_A"), the script interface's GScr_GetEntArray ("dukw_driver"), the script interface's GScr_GetEntArray ("dukw_gunner"), the script interface's ScrEnt_SetAnimname ("duckw"), the script interface's ScrEnt_SetAnimname ("driver"), the script interface's ScrEnt_SetAnimname ("gunner"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_Char_lod1"), the script interface's GScr_SetModel ("c_brooksic1_Lod1_BodyA1"), the script interface's GScr_SetModel ("c_kellysic1_Lod1_BodyA1"), the script interface's GScr_SetModel ("c_vicsic1_Lod1_BodyA1"), the script interface's GScr_SetModel ("c_hawksic1_Lod1_BodyA1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_SendGameMessageBoldCStr_KASSPASS ("^2Start intro IGC"), the script interface's G_CreateCodNote ("event_00A"), Scr_WaitTill, the script interface's G_CreateCodNote ("event_00B"), Scr_WaitTill, the script interface's Ent_PlaySoundAlias ("Gel_E00_L"), Scr_WaitTill, the script interface's Ent_PlaySoundAlias ("Gel_E00_R"), Scr_WaitTill, the script interface's GScr_StopSound (2 times), the script interface's G_StartCodNote (2 times), Scr_WaitTillArgs, the script interface's GScr_GetEntArray ("pos_igc_tag_player"), the script interface's GScr_Delete, the script interface's GScr_SetEntFlag4000000 (2 times), DynArray_Resize, the script interface's GScr_SetEntFlag4000000, ScrCall_SendGameMessageBoldCStr_GELA ("^2Intro igc finished"), the script interface's GScr_SetCvarInt ("skipto"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, the script interface's GScr_FindZone ("gela_Characters"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_SetModel ("c_brooksic1_lod2"), the script interface's GScr_SetModel ("c_kellysic1_lod2"), the script interface's GScr_SetModel ("c_hawksic1_lod2"), the script interface's GScr_FindZone ("gela_zone02"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_SetModel ("c_vicsic1_lod2") (notify hashes 0xFFFFFFFF, 0x7655EB16, 0x7655EB0E, 0x1D5195F3, 0x645F2A40, 0x645F2A43, 0x2EC03440); sets to 1 the byte +0x10 of an object it holds (the level object for a notify); threads of BroScr_LetterboxFadeOn, BroLvl_gela_DukwDriver, BroLvl_gela_DukwGunner_2, BroLvl_gela_DukwPassenger1, BroLvl_gela_DukwPassenger2, BroLvl_gela_DukwPassenger3, BroLvl_gela_DukwPassenger4; in an SEH frame, its script strings released
void BroLvl_gela_Event1DukwSquad(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005F1020 push 0xFFFFFFFF
    Push(c, 0x3521D1u);  // 005F1022 push 0x3521D1
    c.eax = R32(c.fs_base);  // 005F1027 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F102D push eax
    W32(c.fs_base, c.esp);  // 005F102E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005F1035 sub esp, 0x1C
    Push(c, c.ebx);  // 005F1038 push ebx
    Push(c, c.ebp);  // 005F1039 push ebp
    Push(c, c.esi);  // 005F103A push esi
    Push(c, c.edi);  // 005F103B push edi
    Push(c, 0x7F96D8u);  // 005F103C push 0x7F96D8
    c.ecx = c.esp + 0x18u;  // 005F1041 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F104A);  // 005F1045 call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005F104A mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005F1050 push ecx
    c.ecx = c.esp;  // 005F1051 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005F1053 mov [esp+0x2C], esp
    Push(c, c.eax);  // 005F1057 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 005F1058 mov dword ptr [esp+0x3C], 0x00
    c.esi = c.esi + 0x864u;  // 005F1060 add esi, 0x864
    CallAt(c, 0x0011D5E0, 0x005F106B);  // 005F1066 call 0x0011D5E0
    c.eax = R32(c.esi);  // 005F106B mov eax, [esi]
    Push(c, c.eax);  // 005F106D push eax
    CallAt(c, R32(0x922C44u), 0x005F1074);  // 005F106E call [0x00922C44]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005F1074 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 005F1077 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005F107A lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 005F107E mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1087);  // 005F1082 call 0x0011D640
    Push(c, 0x7F96C0u);  // 005F1087 push 0x7F96C0
    c.ecx = c.esp + 0x18u;  // 005F108C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F1095);  // 005F1090 call 0x0011EB50
    c.edi = R32(0x921EBCu);  // 005F1095 mov edi, [0x00921EBC]
    Push(c, c.ecx);  // 005F109B push ecx
    c.ecx = c.esp;  // 005F109C mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005F109E mov [esp+0x2C], esp
    Push(c, c.eax);  // 005F10A2 push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 005F10A3 mov dword ptr [esp+0x3C], 0x01
    c.edi = c.edi + 0x8B8u;  // 005F10AB add edi, 0x8B8
    CallAt(c, 0x0011D5E0, 0x005F10B6);  // 005F10B1 call 0x0011D5E0
    c.ecx = R32(c.edi);  // 005F10B6 mov ecx, [edi]
    Push(c, c.ecx);  // 005F10B8 push ecx
    CallAt(c, R32(0x922C44u), 0x005F10BF);  // 005F10B9 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005F10BF add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005F10C2 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 005F10C6 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F10CF);  // 005F10CA call 0x0011D640
    Push(c, 0x7F602Cu);  // 005F10CF push 0x7F602C
    c.ecx = c.esp + 0x18u;  // 005F10D4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F10DD);  // 005F10D8 call 0x0011EB50
    c.edi = R32(0x921EBCu);  // 005F10DD mov edi, [0x00921EBC]
    Push(c, c.ecx);  // 005F10E3 push ecx
    c.ecx = c.esp;  // 005F10E4 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005F10E6 mov [esp+0x2C], esp
    Push(c, c.eax);  // 005F10EA push eax
    W32(c.esp + 0x3Cu, 0x2u);  // 005F10EB mov dword ptr [esp+0x3C], 0x02
    c.edi = c.edi + 0x848u;  // 005F10F3 add edi, 0x848
    CallAt(c, 0x0011D5E0, 0x005F10FE);  // 005F10F9 call 0x0011D5E0
    c.edx = R32(c.edi);  // 005F10FE mov edx, [edi]
    Push(c, c.edx);  // 005F1100 push edx
    CallAt(c, R32(0x922C44u), 0x005F1107);  // 005F1101 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005F1107 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005F110A lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 005F110E mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1117);  // 005F1112 call 0x0011D640
    Push(c, 0x7F6024u);  // 005F1117 push 0x7F6024
    c.ecx = c.esp + 0x18u;  // 005F111C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F1125);  // 005F1120 call 0x0011EB50
    c.edi = R32(0x921EBCu);  // 005F1125 mov edi, [0x00921EBC]
    Push(c, c.ecx);  // 005F112B push ecx
    c.ecx = c.esp;  // 005F112C mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005F112E mov [esp+0x2C], esp
    Push(c, c.eax);  // 005F1132 push eax
    W32(c.esp + 0x3Cu, 0x3u);  // 005F1133 mov dword ptr [esp+0x3C], 0x03
    c.edi = c.edi + 0x840u;  // 005F113B add edi, 0x840
    CallAt(c, 0x0011D5E0, 0x005F1146);  // 005F1141 call 0x0011D5E0
    c.eax = R32(c.edi);  // 005F1146 mov eax, [edi]
    Push(c, c.eax);  // 005F1148 push eax
    CallAt(c, R32(0x922C44u), 0x005F114F);  // 005F1149 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005F114F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005F1152 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 005F1156 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F115F);  // 005F115A call 0x0011D640
    Push(c, 0x80A5F4u);  // 005F115F push 0x80A5F4
    c.ecx = c.esp + 0x14u;  // 005F1164 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F116D);  // 005F1168 call 0x0011EB50
    Push(c, 0x0u);  // 005F116D push 0x00
    Push(c, 0x0u);  // 005F116F push 0x00
    Push(c, 0x0u);  // 005F1171 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005F1173 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005F1177 push 0xD786B4C
    Push(c, c.ecx);  // 005F117C push ecx
    W32(c.esp + 0x48u, 0x4u);  // 005F117D mov dword ptr [esp+0x48], 0x04
    CallAt(c, R32(0x9221C4u), 0x005F118B);  // 005F1185 call [0x009221C4]
    c.edi = c.eax;  // 005F118B mov edi, eax
    c.esp = c.esp + 0x14u;  // 005F118D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005F1190 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edi);  // 005F1194 mov [esp+0x14], edi
    W32(c.esp + 0x34u, c.esi);  // 005F1198 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F11A1);  // 005F119C call 0x0011D640
    Push(c, 0x80CFB4u);  // 005F11A1 push 0x80CFB4
    c.ecx = c.esp + 0x14u;  // 005F11A6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F11AF);  // 005F11AA call 0x0011EB50
    Push(c, 0x0u);  // 005F11AF push 0x00
    Push(c, 0x0u);  // 005F11B1 push 0x00
    Push(c, 0x0u);  // 005F11B3 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005F11B5 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005F11B9 push 0xD786B4C
    Push(c, c.edx);  // 005F11BE push edx
    W32(c.esp + 0x48u, 0x5u);  // 005F11BF mov dword ptr [esp+0x48], 0x05
    CallAt(c, R32(0x9221C4u), 0x005F11CD);  // 005F11C7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F11CD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005F11D0 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005F11D4 mov ebx, eax
    W32(c.esp + 0x34u, c.esi);  // 005F11D6 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F11DF);  // 005F11DA call 0x0011D640
    Push(c, 0x80CFC0u);  // 005F11DF push 0x80CFC0
    c.ecx = c.esp + 0x14u;  // 005F11E4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F11ED);  // 005F11E8 call 0x0011EB50
    Push(c, 0x0u);  // 005F11ED push 0x00
    Push(c, 0x0u);  // 005F11EF push 0x00
    Push(c, 0x0u);  // 005F11F1 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005F11F3 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005F11F7 push 0xD786B4C
    Push(c, c.eax);  // 005F11FC push eax
    W32(c.esp + 0x48u, 0x6u);  // 005F11FD mov dword ptr [esp+0x48], 0x06
    CallAt(c, R32(0x9221C4u), 0x005F120B);  // 005F1205 call [0x009221C4]
    c.ebp = c.eax;  // 005F120B mov ebp, eax
    c.esp = c.esp + 0x14u;  // 005F120D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005F1210 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 005F1214 mov [esp+0x28], ebp
    W32(c.esp + 0x34u, c.esi);  // 005F1218 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1221);  // 005F121C call 0x0011D640
    Push(c, 0x80D0A0u);  // 005F1221 push 0x80D0A0
    c.ecx = c.esp + 0x14u;  // 005F1226 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F122F);  // 005F122A call 0x0011EB50
    Push(c, c.ecx);  // 005F122F push ecx
    c.ecx = c.esp;  // 005F1230 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005F1232 mov [esp+0x28], esp
    Push(c, c.eax);  // 005F1236 push eax
    W32(c.esp + 0x3Cu, 0x7u);  // 005F1237 mov dword ptr [esp+0x3C], 0x07
    CallAt(c, 0x0011D5E0, 0x005F1244);  // 005F123F call 0x0011D5E0
    Push(c, c.edi);  // 005F1244 push edi
    CallAt(c, R32(0x922C44u), 0x005F124B);  // 005F1245 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005F124B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005F124E lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.esi);  // 005F1252 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F125B);  // 005F1256 call 0x0011D640
    Push(c, 0x7FC068u);  // 005F125B push 0x7FC068
    c.ecx = c.esp + 0x14u;  // 005F1260 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F1269);  // 005F1264 call 0x0011EB50
    Push(c, c.ecx);  // 005F1269 push ecx
    c.ecx = c.esp;  // 005F126A mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005F126C mov [esp+0x28], esp
    Push(c, c.eax);  // 005F1270 push eax
    W32(c.esp + 0x3Cu, 0x8u);  // 005F1271 mov dword ptr [esp+0x3C], 0x08
    CallAt(c, 0x0011D5E0, 0x005F127E);  // 005F1279 call 0x0011D5E0
    Push(c, c.ebx);  // 005F127E push ebx
    CallAt(c, R32(0x922C44u), 0x005F1285);  // 005F127F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005F1285 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005F1288 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.esi);  // 005F128C mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1295);  // 005F1290 call 0x0011D640
    Push(c, 0x7FC050u);  // 005F1295 push 0x7FC050
    c.ecx = c.esp + 0x14u;  // 005F129A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F12A3);  // 005F129E call 0x0011EB50
    Push(c, c.ecx);  // 005F12A3 push ecx
    c.ecx = c.esp;  // 005F12A4 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005F12A6 mov [esp+0x28], esp
    Push(c, c.eax);  // 005F12AA push eax
    W32(c.esp + 0x3Cu, 0x9u);  // 005F12AB mov dword ptr [esp+0x3C], 0x09
    CallAt(c, 0x0011D5E0, 0x005F12B8);  // 005F12B3 call 0x0011D5E0
    Push(c, c.ebp);  // 005F12B8 push ebp
    CallAt(c, R32(0x922C44u), 0x005F12BF);  // 005F12B9 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005F12BF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005F12C2 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.esi);  // 005F12C6 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F12CF);  // 005F12CA call 0x0011D640
    Push(c, c.ecx);  // 005F12CF push ecx
    c.ecx = c.esp;  // 005F12D0 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005F12D2 mov [esp+0x28], esp
    Push(c, 0x80C8F0u);  // 005F12D6 push 0x80C8F0
    CallAt(c, 0x0011EB50, 0x005F12E0);  // 005F12DB call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005F12E5);  // 005F12E0 call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005F12E5 add esp, 0x04
    Push(c, 0x80D088u);  // 005F12E8 push 0x80D088
    c.ecx = c.esp + 0x14u;  // 005F12ED lea ecx, [esp+0x14]
    c.edi = c.eax;  // 005F12F1 mov edi, eax
    CallAt(c, 0x0011EB50, 0x005F12F8);  // 005F12F3 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005F12F8 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x848u);  // 005F12FE mov eax, [ecx+0x848]
    Push(c, c.edi);  // 005F1304 push edi
    c.edx = c.esp + 0x14u;  // 005F1305 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005F1309 push edx
    Push(c, c.eax);  // 005F130A push eax
    W32(c.esp + 0x40u, 0xAu);  // 005F130B mov dword ptr [esp+0x40], 0x0A
    CallAt(c, R32(0x922548u), 0x005F1319);  // 005F1313 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F1319 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005F131C lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.esi);  // 005F1320 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1329);  // 005F1324 call 0x0011D640
    Push(c, 0x80D070u);  // 005F1329 push 0x80D070
    c.ecx = c.esp + 0x14u;  // 005F132E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F1337);  // 005F1332 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F1337 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x840u);  // 005F133C mov eax, [eax+0x840]
    Push(c, c.edi);  // 005F1342 push edi
    c.ecx = c.esp + 0x14u;  // 005F1343 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F1347 push ecx
    Push(c, c.eax);  // 005F1348 push eax
    W32(c.esp + 0x40u, 0xBu);  // 005F1349 mov dword ptr [esp+0x40], 0x0B
    CallAt(c, R32(0x922548u), 0x005F1357);  // 005F1351 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F1357 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005F135A lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.esi);  // 005F135E mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1367);  // 005F1362 call 0x0011D640
    Push(c, 0x80C8D8u);  // 005F1367 push 0x80C8D8
    c.ecx = c.esp + 0x14u;  // 005F136C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F1375);  // 005F1370 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005F1375 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8B8u);  // 005F137B mov eax, [edx+0x8B8]
    Push(c, c.edi);  // 005F1381 push edi
    c.ecx = c.esp + 0x14u;  // 005F1382 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F1386 push ecx
    Push(c, c.eax);  // 005F1387 push eax
    W32(c.esp + 0x40u, 0xCu);  // 005F1388 mov dword ptr [esp+0x40], 0x0C
    CallAt(c, R32(0x922548u), 0x005F1396);  // 005F1390 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F1396 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005F1399 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.esi);  // 005F139D mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F13A6);  // 005F13A1 call 0x0011D640
    Push(c, 0x80A268u);  // 005F13A6 push 0x80A268
    c.ecx = c.esp + 0x14u;  // 005F13AB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F13B4);  // 005F13AF call 0x0011EB50
    W32(c.esp + 0x34u, 0xDu);  // 005F13B4 mov dword ptr [esp+0x34], 0x0D
    c.edx = R32(0x921EBCu);  // 005F13BC mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005F13C2 mov eax, [edx+0x864]
    Push(c, c.edi);  // 005F13C8 push edi
    c.ecx = c.esp + 0x14u;  // 005F13C9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F13CD push ecx
    Push(c, c.eax);  // 005F13CE push eax
    CallAt(c, R32(0x922548u), 0x005F13D5);  // 005F13CF call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F13D5 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005F13D8 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.esi);  // 005F13DC mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F13E5);  // 005F13E0 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005F13E5 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005F13EC jz 0x005F13F3
        c.eax = c.eax + 0x4u;  // 005F13EE add eax, 0x04
        goto loc_005F13F5;  // 005F13F1 jmp 0x005F13F5
    }
    c.eax = 0u;  // 005F13F3 xor eax, eax
loc_005F13F5:
    c.xmm[0] = X86Xmm{};  // 005F13F5 xorps xmm0, xmm0
    c.edi = R32(c.eax);  // 005F13F8 mov edi, [eax]
    Push(c, 0x14u);  // 005F13FA push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005F13FC movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x005F1408);  // 005F1402 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F1408 add esp, 0x04
    if (c.eax != 0) {  // 005F140D jz 0x005F142C
        c.edx = R32(c.esp + 0x10u);  // 005F140F mov edx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 005F1413 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 005F1419 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.edi);  // 005F1420 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.edx);  // 005F1423 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 005F1426 mov byte ptr [eax+0x10], 0x01
        goto loc_005F142E;  // 005F142A jmp 0x005F142E
    }
    c.eax = 0u;  // 005F142C xor eax, eax
loc_005F142E:
    Push(c, 0x0u);  // 005F142E push 0x00
    Push(c, c.eax);  // 005F1430 push eax
    Push(c, c.edi);  // 005F1431 push edi
    Push(c, 0x0u);  // 005F1432 push 0x00
    Push(c, 0x0u);  // 005F1434 push 0x00
    Push(c, 0x0u);  // 005F1436 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F143E);  // 005F1438 call [0x0092216C]
    Push(c, 0x80D05Cu);  // 005F143E push 0x80D05C
    CallAt(c, 0x0052CD50, 0x005F1448);  // 005F1443 call 0x0052CD50
    c.esp = c.esp + 0x1Cu;  // 005F1448 add esp, 0x1C
    Push(c, 0x80D050u);  // 005F144B push 0x80D050
    c.ecx = c.esp + 0x14u;  // 005F1450 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F1459);  // 005F1454 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 005F1459 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x34u, 0xEu);  // 005F145F mov dword ptr [esp+0x34], 0x0E
    if (ua != 0) {  // 005F1467 jz 0x005F146E
        c.eax = c.eax + 0x6u;  // 005F1469 add eax, 0x06
        goto loc_005F1470;  // 005F146C jmp 0x005F1470
    }
    c.eax = 0u;  // 005F146E xor eax, eax
loc_005F1470:
    Push(c, 0x1u);  // 005F1470 push 0x01
    Push(c, 0x0u);  // 005F1472 push 0x00
    Push(c, 0x0u);  // 005F1474 push 0x00
    Push(c, 0x7655EB16u);  // 005F1476 push 0x7655EB16
    Push(c, c.eax);  // 005F147B push eax
    CallAt(c, R32(0x922A30u), 0x005F1482);  // 005F147C call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 005F1482 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005F1485 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 005F1489 mov [esp+0x20], eax
    W32(c.esp + 0x34u, c.esi);  // 005F148D mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1496);  // 005F1491 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005F1496 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005F149D jz 0x005F14A4
        c.ecx = c.eax + 0x4u;  // 005F149F lea ecx, [eax+0x04]
        goto loc_005F14A6;  // 005F14A2 jmp 0x005F14A6
    }
    c.ecx = 0u;  // 005F14A4 xor ecx, ecx
loc_005F14A6:
    c.eax = 0x7655EB16u;  // 005F14A6 mov eax, 0x7655EB16
    Push(c, c.eax);  // 005F14AB push eax
    Push(c, c.ecx);  // 005F14AC push ecx
    c.ecx = R32(c.ecx);  // 005F14AD mov ecx, [ecx]
    c.eax = c.esp;  // 005F14AF mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005F14B1 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 005F14B5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005F14BC);  // 005F14B7 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F14BC add esp, 0x08
    Push(c, 0x80D044u);  // 005F14BF push 0x80D044
    c.ecx = c.esp + 0x14u;  // 005F14C4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F14CD);  // 005F14C8 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 005F14CD mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x34u, 0xFu);  // 005F14D3 mov dword ptr [esp+0x34], 0x0F
    if (ua != 0) {  // 005F14DB jz 0x005F14E2
        c.eax = c.eax + 0x6u;  // 005F14DD add eax, 0x06
        goto loc_005F14E4;  // 005F14E0 jmp 0x005F14E4
    }
    c.eax = 0u;  // 005F14E2 xor eax, eax
loc_005F14E4:
    Push(c, 0x1u);  // 005F14E4 push 0x01
    Push(c, 0x0u);  // 005F14E6 push 0x00
    Push(c, 0x0u);  // 005F14E8 push 0x00
    Push(c, 0x7655EB0Eu);  // 005F14EA push 0x7655EB0E
    Push(c, c.eax);  // 005F14EF push eax
    CallAt(c, R32(0x922A30u), 0x005F14F6);  // 005F14F0 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 005F14F6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005F14F9 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.eax);  // 005F14FD mov [esp+0x24], eax
    W32(c.esp + 0x34u, c.esi);  // 005F1501 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F150A);  // 005F1505 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005F150A mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005F1511 jz 0x005F1518
        c.ecx = c.eax + 0x4u;  // 005F1513 lea ecx, [eax+0x04]
        goto loc_005F151A;  // 005F1516 jmp 0x005F151A
    }
    c.ecx = 0u;  // 005F1518 xor ecx, ecx
loc_005F151A:
    c.edx = R32(c.ecx);  // 005F151A mov edx, [ecx]
    c.eax = 0x7655EB0Eu;  // 005F151C mov eax, 0x7655EB0E
    Push(c, c.eax);  // 005F1521 push eax
    Push(c, c.ecx);  // 005F1522 push ecx
    c.eax = c.esp;  // 005F1523 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F1525 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 005F1529 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005F1530);  // 005F152B call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005F1530 mov eax, [0x00921EBC]
    c.edi = R32(c.eax + 0x848u);  // 005F1535 mov edi, [eax+0x848]
    c.ebp = R32(c.eax + 0x840u);  // 005F153B mov ebp, [eax+0x840]
    c.esp = c.esp + 0x8u;  // 005F1541 add esp, 0x08
    Push(c, 0x80D038u);  // 005F1544 push 0x80D038
    c.ecx = c.esp + 0x14u;  // 005F1549 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F1552);  // 005F154D call 0x0011EB50
    Push(c, 0x0u);  // 005F1552 push 0x00
    Push(c, 0x1D5195F3u);  // 005F1554 push 0x1D5195F3
    c.eax = c.esp + 0x18u;  // 005F1559 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F155D push eax
    Push(c, c.edi);  // 005F155E push edi
    W32(c.esp + 0x44u, 0x10u);  // 005F155F mov dword ptr [esp+0x44], 0x10
    CallAt(c, R32(0x9221E8u), 0x005F156D);  // 005F1567 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 005F156D add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005F1570 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 005F1574 mov [esp+0x1C], eax
    W32(c.esp + 0x34u, c.esi);  // 005F1578 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1581);  // 005F157C call 0x0011D640
    c.eax = 0x1D5195F3u;  // 005F1581 mov eax, 0x1D5195F3
    Push(c, c.eax);  // 005F1586 push eax
    Push(c, c.ecx);  // 005F1587 push ecx
    c.eax = c.esp;  // 005F1588 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F158A mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 005F158E mov [eax], edi
    CallAt(c, 0x0011E570, 0x005F1595);  // 005F1590 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F1595 add esp, 0x08
    Push(c, 0x80D02Cu);  // 005F1598 push 0x80D02C
    c.ecx = c.esp + 0x14u;  // 005F159D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F15A6);  // 005F15A1 call 0x0011EB50
    Push(c, 0x0u);  // 005F15A6 push 0x00
    Push(c, 0x1D5195F3u);  // 005F15A8 push 0x1D5195F3
    c.ecx = c.esp + 0x18u;  // 005F15AD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F15B1 push ecx
    Push(c, c.ebp);  // 005F15B2 push ebp
    W32(c.esp + 0x44u, 0x11u);  // 005F15B3 mov dword ptr [esp+0x44], 0x11
    CallAt(c, R32(0x9221E8u), 0x005F15C1);  // 005F15BB call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 005F15C1 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005F15C4 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005F15C8 mov edi, eax
    W32(c.esp + 0x34u, c.esi);  // 005F15CA mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F15D3);  // 005F15CE call 0x0011D640
    c.eax = 0x1D5195F3u;  // 005F15D3 mov eax, 0x1D5195F3
    Push(c, c.eax);  // 005F15D8 push eax
    Push(c, c.ecx);  // 005F15D9 push ecx
    c.eax = c.esp;  // 005F15DA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F15DC mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 005F15E0 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x005F15E7);  // 005F15E2 call 0x0011E570
    c.edx = R32(c.esp + 0x24u);  // 005F15E7 mov edx, [esp+0x24]
    Push(c, c.edx);  // 005F15EB push edx
    CallAt(c, R32(0x9221ECu), 0x005F15F2);  // 005F15EC call [0x009221EC]
    Push(c, c.edi);  // 005F15F2 push edi
    CallAt(c, R32(0x9221ECu), 0x005F15F9);  // 005F15F3 call [0x009221EC]
    c.eax = R32(c.esp + 0x30u);  // 005F15F9 mov eax, [esp+0x30]
    Push(c, 0x0u);  // 005F15FD push 0x00
    Push(c, 0x645F2A40u);  // 005F15FF push 0x645F2A40
    Push(c, c.eax);  // 005F1604 push eax
    CallAt(c, R32(0x922A34u), 0x005F160B);  // 005F1605 call [0x00922A34]
    c.ecx = R32(c.esp + 0x40u);  // 005F160B mov ecx, [esp+0x40]
    Push(c, 0x0u);  // 005F160F push 0x00
    Push(c, 0x645F2A43u);  // 005F1611 push 0x645F2A43
    Push(c, c.ecx);  // 005F1616 push ecx
    CallAt(c, R32(0x922A34u), 0x005F161D);  // 005F1617 call [0x00922A34]
    c.eax = R32(0x921EBCu);  // 005F161D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x28u;  // 005F1622 add esp, 0x28
    if (c.eax != 0) {  // 005F1627 jz 0x005F162E
        c.edx = c.eax + 0x4u;  // 005F1629 lea edx, [eax+0x04]
        goto loc_005F1630;  // 005F162C jmp 0x005F1630
    }
    c.edx = 0u;  // 005F162E xor edx, edx
loc_005F1630:
    Push(c, c.ecx);  // 005F1630 push ecx
    c.eax = c.esp;  // 005F1631 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005F1633 mov [esp+0x28], esp
    Push(c, c.ecx);  // 005F1637 push ecx
    W32(c.eax, 0x0u);  // 005F1638 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 005F163E mov eax, esp
    W32(c.eax, 0x0u);  // 005F1640 mov dword ptr [eax], 0x00
    c.edx = R32(c.edx);  // 005F1646 mov edx, [edx]
    W32(c.esp + 0x2Cu, c.esp);  // 005F1648 mov [esp+0x2C], esp
    c.eax = 0x645F2A43u;  // 005F164C mov eax, 0x645F2A43
    Push(c, c.eax);  // 005F1651 push eax
    c.ecx = 0x645F2A40u;  // 005F1652 mov ecx, 0x645F2A40
    Push(c, c.ecx);  // 005F1657 push ecx
    Push(c, c.ecx);  // 005F1658 push ecx
    c.eax = c.esp;  // 005F1659 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005F165B mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 005F165F mov [eax], edx
    CallAt(c, 0x0011E650, 0x005F1666);  // 005F1661 call 0x0011E650
    c.esp = c.esp + 0x14u;  // 005F1666 add esp, 0x14
    Push(c, 0x80B9A0u);  // 005F1669 push 0x80B9A0
    c.ecx = c.esp + 0x14u;  // 005F166E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F1677);  // 005F1672 call 0x0011EB50
    Push(c, 0x0u);  // 005F1677 push 0x00
    Push(c, 0x0u);  // 005F1679 push 0x00
    Push(c, 0x0u);  // 005F167B push 0x00
    c.eax = c.esp + 0x1Cu;  // 005F167D lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005F1681 push 0xD786B4C
    Push(c, c.eax);  // 005F1686 push eax
    W32(c.esp + 0x48u, 0x12u);  // 005F1687 mov dword ptr [esp+0x48], 0x12
    CallAt(c, R32(0x9221C4u), 0x005F1695);  // 005F168F call [0x009221C4]
    Push(c, c.eax);  // 005F1695 push eax
    CallAt(c, R32(0x922540u), 0x005F169C);  // 005F1696 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 005F169C add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005F169F lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.esi);  // 005F16A3 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F16AC);  // 005F16A7 call 0x0011D640
    Push(c, c.ebx);  // 005F16AC push ebx
    CallAt(c, R32(0x922A40u), 0x005F16B3);  // 005F16AD call [0x00922A40]
    c.ecx = R32(c.esp + 0x2Cu);  // 005F16B3 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005F16B7 push ecx
    CallAt(c, R32(0x922A40u), 0x005F16BE);  // 005F16B8 call [0x00922A40]
    c.eax = R32(0x921EBCu);  // 005F16BE mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005F16C3 mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005F16C9 xor edx, edx
    c.esp = c.esp + 0x8u;  // 005F16CB add esp, 0x08
    c.edi = 0u;  // 005F16CE xor edi, edi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005F16D2 setnle dl
    c.ecx = c.edx;  // 005F16D5 mov ecx, edx
    if (c.ecx == 0) goto loc_005F172B;  // 005F16D9 jz 0x005F172B
    goto loc_005F16E0;  // 005F16DB jmp 0x005F16E0
loc_005F16E0:
    c.ebx = c.eax + 0x8ACu;  // 005F16E0 lea ebx, [eax+0x8AC]
    if (c.edi < R32(c.ebx + 0x8u)) {  // 005F16E9 jnb 0x005F16F2
        c.eax = R32(c.ebx);  // 005F16EB mov eax, [ebx]
        c.eax = c.eax + c.edi * 4;  // 005F16ED lea eax, [eax+edi*4]
        goto loc_005F1706;  // 005F16F0 jmp 0x005F1706
    }
    c.eax = c.edi + 0x1u;  // 005F16F2 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 005F16F5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005F16F8 push ecx
    Push(c, c.eax);  // 005F16F9 push eax
    c.ecx = c.ebx;  // 005F16FA mov ecx, ebx
    CallAt(c, 0x00015A90, 0x005F1701);  // 005F16FC call 0x00015A90
    c.edx = R32(c.ebx);  // 005F1701 mov edx, [ebx]
    c.eax = c.edx + c.edi * 4;  // 005F1703 lea eax, [edx+edi*4]
loc_005F1706:
    c.eax = R32(c.eax);  // 005F1706 mov eax, [eax]
    Push(c, c.eax);  // 005F1708 push eax
    CallAt(c, R32(0x922A40u), 0x005F170F);  // 005F1709 call [0x00922A40]
    c.eax = R32(0x921EBCu);  // 005F170F mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005F1714 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x4u;  // 005F171A add esp, 0x04
    c.edx = 0u;  // 005F171D xor edx, edx
    c.edi = c.edi + 1u;  // 005F171F inc edi
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 005F1722 setl dl
    c.ecx = c.edx;  // 005F1725 mov ecx, edx
    if (c.ecx != 0) goto loc_005F16E0;  // 005F1729 jnz 0x005F16E0
loc_005F172B:
    Push(c, 0x80CFCCu);  // 005F172B push 0x80CFCC
    CallAt(c, 0x006025B0, 0x005F1735);  // 005F1730 call 0x006025B0
    Push(c, 0x1u);  // 005F1735 push 0x01
    Push(c, 0x7F4CCCu);  // 005F1737 push 0x7F4CCC
    CallAt(c, R32(0x9222E8u), 0x005F1742);  // 005F173C call [0x009222E8]
    c.eax = R32(0x921EBCu);  // 005F1742 mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005F1747 add esp, 0x0C
    if (c.eax != 0) {  // 005F174C jz 0x005F1753
        c.eax = c.eax + 0x4u;  // 005F174E add eax, 0x04
        goto loc_005F1755;  // 005F1751 jmp 0x005F1755
    }
    c.eax = 0u;  // 005F1753 xor eax, eax
loc_005F1755:
    c.eax = R32(c.eax);  // 005F1755 mov eax, [eax]
    Push(c, 0x2EC03440u);  // 005F1757 push 0x2EC03440
    Push(c, c.eax);  // 005F175C push eax
    CallAt(c, R32(0x9221A4u), 0x005F1763);  // 005F175D call [0x009221A4]
    Push(c, 0xCu);  // 005F1763 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F176B);  // 005F1765 call [0x00922928]
    c.edi = R32(c.esp + 0x20u);  // 005F176B mov edi, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 005F176F add esp, 0x0C
    if (c.eax != 0) {  // 005F1774 jz 0x005F1788
        W32(c.eax, 0x7F5BA0u);  // 005F1776 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ECD20u);  // 005F177C mov dword ptr [eax+0x04], 0x5ECD20
        W32(c.eax + 0x8u, c.edi);  // 005F1783 mov [eax+0x08], edi
        goto loc_005F178A;  // 005F1786 jmp 0x005F178A
    }
    c.eax = 0u;  // 005F1788 xor eax, eax
loc_005F178A:
    Push(c, 0x0u);  // 005F178A push 0x00
    Push(c, c.eax);  // 005F178C push eax
    Push(c, c.edi);  // 005F178D push edi
    Push(c, 0x0u);  // 005F178E push 0x00
    Push(c, 0x0u);  // 005F1790 push 0x00
    Push(c, 0x0u);  // 005F1792 push 0x00
    CallAt(c, R32(0x922168u), 0x005F179A);  // 005F1794 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005F179A add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005F17A3);  // 005F179D call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005F17A5 jz 0x005F17B1
        Push(c, 0x0u);  // 005F17A7 push 0x00
        CallAt(c, 0x0011E540, 0x005F17AE);  // 005F17A9 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005F17AE add esp, 0x04
    }
    Push(c, 0xCu);  // 005F17B1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F17B9);  // 005F17B3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F17B9 add esp, 0x04
    if (c.eax != 0) {  // 005F17BE jz 0x005F17D2
        W32(c.eax, 0x7F5BA0u);  // 005F17C0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED310u);  // 005F17C6 mov dword ptr [eax+0x04], 0x5ED310
        W32(c.eax + 0x8u, c.edi);  // 005F17CD mov [eax+0x08], edi
        goto loc_005F17D4;  // 005F17D0 jmp 0x005F17D4
    }
    c.eax = 0u;  // 005F17D2 xor eax, eax
loc_005F17D4:
    Push(c, 0x0u);  // 005F17D4 push 0x00
    Push(c, c.eax);  // 005F17D6 push eax
    Push(c, c.edi);  // 005F17D7 push edi
    Push(c, 0x0u);  // 005F17D8 push 0x00
    Push(c, 0x0u);  // 005F17DA push 0x00
    Push(c, 0x0u);  // 005F17DC push 0x00
    CallAt(c, R32(0x922168u), 0x005F17E4);  // 005F17DE call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005F17E4 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005F17ED);  // 005F17E7 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005F17EF jz 0x005F17FB
        Push(c, 0x0u);  // 005F17F1 push 0x00
        CallAt(c, 0x0011E540, 0x005F17F8);  // 005F17F3 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005F17F8 add esp, 0x04
    }
    Push(c, 0xCu);  // 005F17FB push 0x0C
    CallAt(c, R32(0x922928u), 0x005F1803);  // 005F17FD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F1803 add esp, 0x04
    if (c.eax != 0) {  // 005F1808 jz 0x005F181C
        W32(c.eax, 0x7F5BA0u);  // 005F180A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED520u);  // 005F1810 mov dword ptr [eax+0x04], 0x5ED520
        W32(c.eax + 0x8u, c.edi);  // 005F1817 mov [eax+0x08], edi
        goto loc_005F181E;  // 005F181A jmp 0x005F181E
    }
    c.eax = 0u;  // 005F181C xor eax, eax
loc_005F181E:
    Push(c, 0x0u);  // 005F181E push 0x00
    Push(c, c.eax);  // 005F1820 push eax
    Push(c, c.edi);  // 005F1821 push edi
    Push(c, 0x0u);  // 005F1822 push 0x00
    Push(c, 0x0u);  // 005F1824 push 0x00
    Push(c, 0x0u);  // 005F1826 push 0x00
    CallAt(c, R32(0x922168u), 0x005F182E);  // 005F1828 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005F182E add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005F1837);  // 005F1831 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005F1839 jz 0x005F1845
        Push(c, 0x0u);  // 005F183B push 0x00
        CallAt(c, 0x0011E540, 0x005F1842);  // 005F183D call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005F1842 add esp, 0x04
    }
    Push(c, 0xCu);  // 005F1845 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F184D);  // 005F1847 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F184D add esp, 0x04
    if (c.eax != 0) {  // 005F1852 jz 0x005F1866
        W32(c.eax, 0x7F5BA0u);  // 005F1854 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED700u);  // 005F185A mov dword ptr [eax+0x04], 0x5ED700
        W32(c.eax + 0x8u, c.edi);  // 005F1861 mov [eax+0x08], edi
        goto loc_005F1868;  // 005F1864 jmp 0x005F1868
    }
    c.eax = 0u;  // 005F1866 xor eax, eax
loc_005F1868:
    Push(c, 0x0u);  // 005F1868 push 0x00
    Push(c, c.eax);  // 005F186A push eax
    Push(c, c.edi);  // 005F186B push edi
    Push(c, 0x0u);  // 005F186C push 0x00
    Push(c, 0x0u);  // 005F186E push 0x00
    Push(c, 0x0u);  // 005F1870 push 0x00
    CallAt(c, R32(0x922168u), 0x005F1878);  // 005F1872 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005F1878 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005F1881);  // 005F187B call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005F1883 jz 0x005F188F
        Push(c, 0x0u);  // 005F1885 push 0x00
        CallAt(c, 0x0011E540, 0x005F188C);  // 005F1887 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005F188C add esp, 0x04
    }
    Push(c, 0xCu);  // 005F188F push 0x0C
    CallAt(c, R32(0x922928u), 0x005F1897);  // 005F1891 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F1897 add esp, 0x04
    if (c.eax != 0) {  // 005F189C jz 0x005F18B0
        W32(c.eax, 0x7F5BA0u);  // 005F189E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED8E0u);  // 005F18A4 mov dword ptr [eax+0x04], 0x5ED8E0
        W32(c.eax + 0x8u, c.edi);  // 005F18AB mov [eax+0x08], edi
        goto loc_005F18B2;  // 005F18AE jmp 0x005F18B2
    }
    c.eax = 0u;  // 005F18B0 xor eax, eax
loc_005F18B2:
    Push(c, 0x0u);  // 005F18B2 push 0x00
    Push(c, c.eax);  // 005F18B4 push eax
    Push(c, c.edi);  // 005F18B5 push edi
    Push(c, 0x0u);  // 005F18B6 push 0x00
    Push(c, 0x0u);  // 005F18B8 push 0x00
    Push(c, 0x0u);  // 005F18BA push 0x00
    CallAt(c, R32(0x922168u), 0x005F18C2);  // 005F18BC call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005F18C2 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005F18CB);  // 005F18C5 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005F18CD jz 0x005F18D9
        Push(c, 0x0u);  // 005F18CF push 0x00
        CallAt(c, 0x0011E540, 0x005F18D6);  // 005F18D1 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005F18D6 add esp, 0x04
    }
    Push(c, 0xCu);  // 005F18D9 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F18E1);  // 005F18DB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F18E1 add esp, 0x04
    if (c.eax != 0) {  // 005F18E6 jz 0x005F18FA
        W32(c.eax, 0x7F5BA0u);  // 005F18E8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5EDAC0u);  // 005F18EE mov dword ptr [eax+0x04], 0x5EDAC0
        W32(c.eax + 0x8u, c.edi);  // 005F18F5 mov [eax+0x08], edi
        goto loc_005F18FC;  // 005F18F8 jmp 0x005F18FC
    }
    c.eax = 0u;  // 005F18FA xor eax, eax
loc_005F18FC:
    Push(c, 0x0u);  // 005F18FC push 0x00
    Push(c, c.eax);  // 005F18FE push eax
    Push(c, c.edi);  // 005F18FF push edi
    Push(c, 0x0u);  // 005F1900 push 0x00
    Push(c, 0x0u);  // 005F1902 push 0x00
    Push(c, 0x0u);  // 005F1904 push 0x00
    CallAt(c, R32(0x922168u), 0x005F190C);  // 005F1906 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005F190C add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005F1915);  // 005F190F call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005F1917 jz 0x005F1923
        Push(c, 0x0u);  // 005F1919 push 0x00
        CallAt(c, 0x0011E540, 0x005F1920);  // 005F191B call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005F1920 add esp, 0x04
    }
    Push(c, 0x80B9C4u);  // 005F1923 push 0x80B9C4
    c.ecx = c.esp + 0x18u;  // 005F1928 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F1931);  // 005F192C call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 005F1931 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005F1935 push eax
    W32(c.esp + 0x38u, 0x13u);  // 005F1936 mov dword ptr [esp+0x38], 0x13
    CallAt(c, R32(0x922494u), 0x005F1944);  // 005F193E call [0x00922494]
    c.edi = c.eax;  // 005F1944 mov edi, eax
    Push(c, 0x0u);  // 005F1946 push 0x00
    Push(c, c.edi);  // 005F1948 push edi
    CallAt(c, R32(0x9224A4u), 0x005F194F);  // 005F1949 call [0x009224A4]
    Push(c, c.edi);  // 005F194F push edi
    CallAt(c, 0x0011E780, 0x005F1955);  // 005F1950 call 0x0011E780
    c.esp = c.esp + 0x10u;  // 005F1955 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005F1958 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 005F195C mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1965);  // 005F1960 call 0x0011D640
    Push(c, 0x80D018u);  // 005F1965 push 0x80D018
    c.ecx = c.esp + 0x18u;  // 005F196A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F1973);  // 005F196E call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005F1973 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x848u);  // 005F1979 mov eax, [ecx+0x848]
    Push(c, c.edi);  // 005F197F push edi
    c.edx = c.esp + 0x18u;  // 005F1980 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005F1984 push edx
    Push(c, c.eax);  // 005F1985 push eax
    W32(c.esp + 0x40u, 0x14u);  // 005F1986 mov dword ptr [esp+0x40], 0x14
    CallAt(c, R32(0x922548u), 0x005F1994);  // 005F198E call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F1994 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005F1997 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 005F199B mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F19A4);  // 005F199F call 0x0011D640
    Push(c, 0x80D004u);  // 005F19A4 push 0x80D004
    c.ecx = c.esp + 0x18u;  // 005F19A9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F19B2);  // 005F19AD call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F19B2 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x840u);  // 005F19B7 mov eax, [eax+0x840]
    Push(c, c.edi);  // 005F19BD push edi
    c.ecx = c.esp + 0x18u;  // 005F19BE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F19C2 push ecx
    Push(c, c.eax);  // 005F19C3 push eax
    W32(c.esp + 0x40u, 0x15u);  // 005F19C4 mov dword ptr [esp+0x40], 0x15
    CallAt(c, R32(0x922548u), 0x005F19D2);  // 005F19CC call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F19D2 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005F19D5 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 005F19D9 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F19E2);  // 005F19DD call 0x0011D640
    Push(c, 0x80B9B4u);  // 005F19E2 push 0x80B9B4
    c.ecx = c.esp + 0x18u;  // 005F19E7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F19F0);  // 005F19EB call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005F19F0 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005F19F6 mov eax, [edx+0x864]
    Push(c, c.edi);  // 005F19FC push edi
    c.ecx = c.esp + 0x18u;  // 005F19FD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F1A01 push ecx
    Push(c, c.eax);  // 005F1A02 push eax
    W32(c.esp + 0x40u, 0x16u);  // 005F1A03 mov dword ptr [esp+0x40], 0x16
    CallAt(c, R32(0x922548u), 0x005F1A11);  // 005F1A0B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F1A11 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005F1A14 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 005F1A18 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1A21);  // 005F1A1C call 0x0011D640
    Push(c, 0x80B920u);  // 005F1A21 push 0x80B920
    c.ecx = c.esp + 0x18u;  // 005F1A26 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F1A2F);  // 005F1A2A call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 005F1A2F lea edx, [esp+0x14]
    Push(c, c.edx);  // 005F1A33 push edx
    W32(c.esp + 0x38u, 0x17u);  // 005F1A34 mov dword ptr [esp+0x38], 0x17
    CallAt(c, R32(0x922494u), 0x005F1A42);  // 005F1A3C call [0x00922494]
    c.edi = c.eax;  // 005F1A42 mov edi, eax
    Push(c, 0x0u);  // 005F1A44 push 0x00
    Push(c, c.edi);  // 005F1A46 push edi
    CallAt(c, R32(0x9224A4u), 0x005F1A4D);  // 005F1A47 call [0x009224A4]
    Push(c, c.edi);  // 005F1A4D push edi
    CallAt(c, 0x0011E780, 0x005F1A53);  // 005F1A4E call 0x0011E780
    c.esp = c.esp + 0x10u;  // 005F1A53 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005F1A56 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 005F1A5A mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1A63);  // 005F1A5E call 0x0011D640
    Push(c, 0x80B910u);  // 005F1A63 push 0x80B910
    c.ecx = c.esp + 0x1Cu;  // 005F1A68 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005F1A71);  // 005F1A6C call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F1A71 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x8B8u);  // 005F1A76 mov eax, [eax+0x8B8]
    Push(c, c.edi);  // 005F1A7C push edi
    c.ecx = c.esp + 0x1Cu;  // 005F1A7D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F1A81 push ecx
    Push(c, c.eax);  // 005F1A82 push eax
    W32(c.esp + 0x40u, 0x18u);  // 005F1A83 mov dword ptr [esp+0x40], 0x18
    CallAt(c, R32(0x922548u), 0x005F1A91);  // 005F1A8B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F1A91 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 005F1A94 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.esi);  // 005F1A98 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1AA1);  // 005F1A9C call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 005F1AA1 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 005F1AA5 pop edi
    c.esi = Pop(c);  // 005F1AA6 pop esi
    c.ebp = Pop(c);  // 005F1AA7 pop ebp
    W32(c.fs_base, c.ecx);  // 005F1AA8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F1AAF pop ebx
    c.esp = c.esp + 0x28u;  // 005F1AB0 add esp, 0x28
    return Ret(c);  // 005F1AB3 ret
}

// BroLvl_gela_GetCvarInt_FindZone_GameApi_SetFloat34AndBump_skipto (005FE110): calls the script interface's GScr_GetCvarInt ("skipto"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_bunkers"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_dyn_vehicles1"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone09"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles2"), the script interface's GScr_GetCvarInt ("skipto"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone09"), the script interface's GScr_GetEntArray ("event6_parker_death_explosion"), the script interface's GScr_GetEntArray ("event6_parker_death_hide"), Scr_GetEntArray ("event6_parker_death_explosion"), the script interface's GScr_ConnectPaths (2 times), Scr_WaitFrames, DynArray_Resize, the script interface's Ent_ClearFlag400, the script interface's GScr_Delete, Scr_Free, the script interface's GScr_FindZone ("gela_zone09"), Scr_WaitOnObject, the script interface's GScr_FindZone ("gela_zone08"), the script interface's GScr_ZoneClearField34, BroLvl_gela_WaitTriggerOff ("trig_evnt08_start"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone13"), the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, ScrCall_SendGameMessageBoldCStr_GELA ("event 8 start trig started"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_SetFriendlyChain, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_gela_Event8SideBattle, BroLvl_gela_Event8ShermanAmbient, BroLvl_gela_Event8EncounterB_2, BroLvl_gela_Event8TunnelRunBy, BroLvl_gela_Event8Tunnel, BroLvl_gela_Event8Apc, BroLvl_gela_Event8Mortars, BroLvl_gela_Event8Searchlight, BroLvl_gela_Event8EncounterA; in an SEH frame, its script strings released
void BroLvl_gela_GetCvarInt_FindZone_GameApi_SetFloat34AndBump_skipto(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005FE110 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005FE116 push 0xFFFFFFFF
    Push(c, 0x352BB7u);  // 005FE118 push 0x352BB7
    Push(c, c.eax);  // 005FE11D push eax
    c.eax = R32(0x921EBCu);  // 005FE11E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005FE123 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005FE12A sub esp, 0x10
    Push(c, c.ebx);  // 005FE12D push ebx
    Push(c, c.ebp);  // 005FE12E push ebp
    Push(c, c.esi);  // 005FE12F push esi
    Push(c, c.edi);  // 005FE130 push edi
    Push(c, 0x7F4CCCu);  // 005FE131 push 0x7F4CCC
    W8(c.eax + 0x89Cu, uint8_t(0x0u));  // 005FE136 mov byte ptr [eax+0x89C], 0x00
    CallAt(c, R32(0x9222DCu), 0x005FE143);  // 005FE13D call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 005FE143 add esp, 0x04
    if (int32_t(c.eax) <= int32_t(0x5u)) goto loc_005FE1B3;  // 005FE149 jle 0x005FE1B3
    c.ecx = R32(0x921EBCu);  // 005FE14B mov ecx, [0x00921EBC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8C0u)));  // 005FE151 mov al, byte ptr [ecx+0x8C0]
    if ((c.eax & 0xFF) != 0) goto loc_005FE1B3;  // 005FE159 jnz 0x005FE1B3
    Push(c, c.ecx);  // 005FE15B push ecx
    c.ecx = c.esp;  // 005FE15C mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FE15E mov [esp+0x14], esp
    Push(c, 0x80A3B0u);  // 005FE162 push 0x80A3B0
    CallAt(c, 0x0011EB50, 0x005FE16C);  // 005FE167 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005FE171);  // 005FE16C call 0x005BD860
    c.ecx = c.esp;  // 005FE171 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FE173 mov [esp+0x14], esp
    Push(c, 0x808F48u);  // 005FE177 push 0x808F48
    CallAt(c, 0x0011EB50, 0x005FE181);  // 005FE17C call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005FE186);  // 005FE181 call 0x005BD860
    c.ecx = c.esp;  // 005FE186 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FE188 mov [esp+0x14], esp
    Push(c, 0x8091F4u);  // 005FE18C push 0x8091F4
    CallAt(c, 0x0011EB50, 0x005FE196);  // 005FE191 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005FE19B);  // 005FE196 call 0x005BD800
    c.ecx = c.esp;  // 005FE19B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FE19D mov [esp+0x14], esp
    Push(c, 0x808F34u);  // 005FE1A1 push 0x808F34
    CallAt(c, 0x0011EB50, 0x005FE1AB);  // 005FE1A6 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005FE1B0);  // 005FE1AB call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005FE1B0 add esp, 0x04
loc_005FE1B3:
    Push(c, 0x7F4CCCu);  // 005FE1B3 push 0x7F4CCC
    CallAt(c, R32(0x9222DCu), 0x005FE1BE);  // 005FE1B8 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 005FE1BE add esp, 0x04
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005FE1C1 or ebp, 0xFFFFFFFF
    if (int32_t(c.eax) <= int32_t(0x6u)) goto loc_005FE346;  // 005FE1C7 jle 0x005FE346
    c.edx = R32(0x921EBCu);  // 005FE1CD mov edx, [0x00921EBC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x8C0u)));  // 005FE1D3 mov al, byte ptr [edx+0x8C0]
    if ((c.eax & 0xFF) != 0) goto loc_005FE346;  // 005FE1DB jnz 0x005FE346
    Push(c, c.ecx);  // 005FE1E1 push ecx
    c.ecx = c.esp;  // 005FE1E2 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FE1E4 mov [esp+0x14], esp
    Push(c, 0x8091F4u);  // 005FE1E8 push 0x8091F4
    CallAt(c, 0x0011EB50, 0x005FE1F2);  // 005FE1ED call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005FE1F7);  // 005FE1F2 call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005FE1F7 add esp, 0x04
    Push(c, 0x80AFE0u);  // 005FE1FA push 0x80AFE0
    c.ecx = c.esp + 0x14u;  // 005FE1FF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005FE208);  // 005FE203 call 0x0011EB50
    c.ebx = 0u;  // 005FE208 xor ebx, ebx
    Push(c, c.ebx);  // 005FE20A push ebx
    Push(c, c.ebx);  // 005FE20B push ebx
    Push(c, c.ebx);  // 005FE20C push ebx
    c.eax = c.esp + 0x1Cu;  // 005FE20D lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005FE211 push 0xD786B4C
    Push(c, c.eax);  // 005FE216 push eax
    W32(c.esp + 0x3Cu, c.ebx);  // 005FE217 mov [esp+0x3C], ebx
    CallAt(c, R32(0x9221C4u), 0x005FE221);  // 005FE21B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005FE221 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005FE224 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005FE228 mov esi, eax
    W32(c.esp + 0x28u, c.ebp);  // 005FE22A mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x005FE233);  // 005FE22E call 0x0011D640
    Push(c, 0x80B064u);  // 005FE233 push 0x80B064
    c.ecx = c.esp + 0x14u;  // 005FE238 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005FE241);  // 005FE23C call 0x0011EB50
    Push(c, c.ebx);  // 005FE241 push ebx
    Push(c, c.ebx);  // 005FE242 push ebx
    Push(c, c.ebx);  // 005FE243 push ebx
    c.ecx = c.esp + 0x1Cu;  // 005FE244 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005FE248 push 0xD786B4C
    Push(c, c.ecx);  // 005FE24D push ecx
    W32(c.esp + 0x3Cu, 0x1u);  // 005FE24E mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221C4u), 0x005FE25C);  // 005FE256 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005FE25C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005FE25F lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005FE263 mov edi, eax
    W32(c.esp + 0x28u, c.ebp);  // 005FE265 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x005FE26E);  // 005FE269 call 0x0011D640
    W32(c.esp + 0x14u, c.ebx);  // 005FE26E mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005FE272 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005FE276 mov [esp+0x1C], ebx
    c.ebx = 0x2u;  // 005FE27A mov ebx, 0x02
    Push(c, 0x80AFE0u);  // 005FE27F push 0x80AFE0
    c.ecx = c.esp + 0x14u;  // 005FE284 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebx);  // 005FE288 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x005FE291);  // 005FE28C call 0x0011EB50
    Push(c, 0x0u);  // 005FE291 push 0x00
    c.edx = c.esp + 0x18u;  // 005FE293 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005FE297 push edx
    c.eax = 0x2D36ED4Eu;  // 005FE298 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005FE29D push eax
    c.eax = c.esp + 0x1Cu;  // 005FE29E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005FE2A2 push eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 005FE2A3 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011F5D0, 0x005FE2AD);  // 005FE2A8 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005FE2AD add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005FE2B0 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005FE2B4 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005FE2BD);  // 005FE2B8 call 0x0011D640
    Push(c, c.esi);  // 005FE2BD push esi
    CallAt(c, R32(0x922574u), 0x005FE2C4);  // 005FE2BE call [0x00922574]
    Push(c, c.edi);  // 005FE2C4 push edi
    CallAt(c, R32(0x922574u), 0x005FE2CB);  // 005FE2C5 call [0x00922574]
    Push(c, 0x0u);  // 005FE2CB push 0x00
    CallAt(c, 0x0011E540, 0x005FE2D2);  // 005FE2CD call 0x0011E540
    c.eax = R32(c.esp + 0x28u);  // 005FE2D2 mov eax, [esp+0x28]
    c.ecx = 0u;  // 005FE2D6 xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 005FE2D8 add esp, 0x0C
    c.esi = 0u;  // 005FE2DB xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005FE2DF setnle cl
    if (c.ecx == 0) goto loc_005FE327;  // 005FE2E4 jz 0x005FE327
loc_005FE2E6:
    if (c.esi < c.eax) {  // 005FE2E8 jnb 0x005FE2F3
        c.ecx = R32(c.esp + 0x14u);  // 005FE2EA mov ecx, [esp+0x14]
        c.eax = c.ecx + c.esi * 4;  // 005FE2EE lea eax, [ecx+esi*4]
        goto loc_005FE30B;  // 005FE2F1 jmp 0x005FE30B
    }
    c.eax = c.esi + 0x1u;  // 005FE2F3 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005FE2F6 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005FE2F9 push edx
    Push(c, c.eax);  // 005FE2FA push eax
    c.ecx = c.esp + 0x1Cu;  // 005FE2FB lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005FE304);  // 005FE2FF call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 005FE304 mov eax, [esp+0x14]
    c.eax = c.eax + c.esi * 4;  // 005FE308 lea eax, [eax+esi*4]
loc_005FE30B:
    c.eax = R32(c.eax);  // 005FE30B mov eax, [eax]
    Push(c, c.eax);  // 005FE30D push eax
    CallAt(c, R32(0x922564u), 0x005FE314);  // 005FE30E call [0x00922564]
    c.eax = R32(c.esp + 0x20u);  // 005FE314 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005FE318 add esp, 0x04
    c.esi = c.esi + 1u;  // 005FE31B inc esi
    c.ecx = 0u;  // 005FE31C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005FE320 setl cl
    if (c.ecx != 0) goto loc_005FE2E6;  // 005FE325 jnz 0x005FE2E6
loc_005FE327:
    Push(c, c.edi);  // 005FE327 push edi
    CallAt(c, R32(0x922540u), 0x005FE32E);  // 005FE328 call [0x00922540]
    c.eax = R32(c.esp + 0x18u);  // 005FE32E mov eax, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 005FE332 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x28u, c.ebp);  // 005FE337 mov [esp+0x28], ebp
    if (ua == 0) goto loc_005FE346;  // 005FE33B jz 0x005FE346
    Push(c, c.eax);  // 005FE33D push eax
    CallAt(c, 0x002F5E10, 0x005FE343);  // 005FE33E call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005FE343 add esp, 0x04
loc_005FE346:
    Push(c, 0x8091F4u);  // 005FE346 push 0x8091F4
    c.ecx = c.esp + 0x14u;  // 005FE34B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005FE354);  // 005FE34F call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 005FE354 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005FE358 push ecx
    W32(c.esp + 0x2Cu, 0x4u);  // 005FE359 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, R32(0x922494u), 0x005FE367);  // 005FE361 call [0x00922494]
    Push(c, c.eax);  // 005FE367 push eax
    CallAt(c, 0x0011E780, 0x005FE36D);  // 005FE368 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 005FE36D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005FE370 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 005FE374 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x005FE37D);  // 005FE378 call 0x0011D640
    Push(c, 0x808FC4u);  // 005FE37D push 0x808FC4
    c.ecx = c.esp + 0x14u;  // 005FE382 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005FE38B);  // 005FE386 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 005FE38B lea edx, [esp+0x10]
    Push(c, c.edx);  // 005FE38F push edx
    W32(c.esp + 0x2Cu, 0x5u);  // 005FE390 mov dword ptr [esp+0x2C], 0x05
    CallAt(c, R32(0x922494u), 0x005FE39E);  // 005FE398 call [0x00922494]
    Push(c, c.eax);  // 005FE39E push eax
    CallAt(c, R32(0x9224A8u), 0x005FE3A5);  // 005FE39F call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 005FE3A5 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005FE3A8 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 005FE3AC mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x005FE3B5);  // 005FE3B0 call 0x0011D640
    Push(c, c.ecx);  // 005FE3B5 push ecx
    c.ecx = c.esp;  // 005FE3B6 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FE3B8 mov [esp+0x14], esp
    Push(c, 0x808CFCu);  // 005FE3BC push 0x808CFC
    CallAt(c, 0x0011EB50, 0x005FE3C6);  // 005FE3C1 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005FE3CB);  // 005FE3C6 call 0x005BD600
    c.ecx = c.esp;  // 005FE3CB mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FE3CD mov [esp+0x14], esp
    Push(c, 0x8091E8u);  // 005FE3D1 push 0x8091E8
    CallAt(c, 0x0011EB50, 0x005FE3DB);  // 005FE3D6 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005FE3E0);  // 005FE3DB call 0x005BD800
    LoadSS(c, 0, R32(0x80D9B4u));  // 005FE3E0 movss xmm0, dword ptr [0x0080D9B4]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005FE3E8 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x80D9B0u));  // 005FE3EE movss xmm0, dword ptr [0x0080D9B0]
    c.eax = c.esp + 0x18u;  // 005FE3F6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005FE3FA push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005FE3FB movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x80D484u));  // 005FE401 movss xmm0, dword ptr [0x0080D484]
    Push(c, 0x1u);  // 005FE409 push 0x01
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005FE40B movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222CCu), 0x005FE417);  // 005FE411 call [0x009222CC]
    Push(c, 0x1u);  // 005FE417 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005FE41F);  // 005FE419 call [0x009222D4]
    Push(c, 0x80D994u);  // 005FE41F push 0x80D994
    CallAt(c, 0x006025B0, 0x005FE429);  // 005FE424 call 0x006025B0
    c.eax = R32(0x921EBCu);  // 005FE429 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005FE42E add esp, 0x14
    if (c.eax != 0) {  // 005FE433 jz 0x005FE43A
        c.eax = c.eax + 0x4u;  // 005FE435 add eax, 0x04
        goto loc_005FE43C;  // 005FE438 jmp 0x005FE43C
    }
    c.eax = 0u;  // 005FE43A xor eax, eax
loc_005FE43C:
    c.esi = R32(c.eax);  // 005FE43C mov esi, [eax]
    Push(c, 0xCu);  // 005FE43E push 0x0C
    CallAt(c, R32(0x922928u), 0x005FE446);  // 005FE440 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE446 add esp, 0x04
    if (c.eax != 0) {  // 005FE44B jz 0x005FE45F
        W32(c.eax, 0x7F5BA0u);  // 005FE44D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DC1A0u);  // 005FE453 mov dword ptr [eax+0x04], 0x5DC1A0
        W32(c.eax + 0x8u, c.esi);  // 005FE45A mov [eax+0x08], esi
        goto loc_005FE461;  // 005FE45D jmp 0x005FE461
    }
    c.eax = 0u;  // 005FE45F xor eax, eax
loc_005FE461:
    Push(c, 0x0u);  // 005FE461 push 0x00
    Push(c, c.eax);  // 005FE463 push eax
    Push(c, c.esi);  // 005FE464 push esi
    Push(c, 0x0u);  // 005FE465 push 0x00
    Push(c, 0x0u);  // 005FE467 push 0x00
    Push(c, 0x0u);  // 005FE469 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE471);  // 005FE46B call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FE471 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FE476 add esp, 0x18
    if (c.eax != 0) {  // 005FE47B jz 0x005FE482
        c.eax = c.eax + 0x4u;  // 005FE47D add eax, 0x04
        goto loc_005FE484;  // 005FE480 jmp 0x005FE484
    }
    c.eax = 0u;  // 005FE482 xor eax, eax
loc_005FE484:
    c.esi = R32(c.eax);  // 005FE484 mov esi, [eax]
    Push(c, 0xCu);  // 005FE486 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FE48E);  // 005FE488 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE48E add esp, 0x04
    if (c.eax != 0) {  // 005FE493 jz 0x005FE4A7
        W32(c.eax, 0x7F5BA0u);  // 005FE495 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D0DF0u);  // 005FE49B mov dword ptr [eax+0x04], 0x5D0DF0
        W32(c.eax + 0x8u, c.esi);  // 005FE4A2 mov [eax+0x08], esi
        goto loc_005FE4A9;  // 005FE4A5 jmp 0x005FE4A9
    }
    c.eax = 0u;  // 005FE4A7 xor eax, eax
loc_005FE4A9:
    Push(c, 0x0u);  // 005FE4A9 push 0x00
    Push(c, c.eax);  // 005FE4AB push eax
    Push(c, c.esi);  // 005FE4AC push esi
    Push(c, 0x0u);  // 005FE4AD push 0x00
    Push(c, 0x0u);  // 005FE4AF push 0x00
    Push(c, 0x0u);  // 005FE4B1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE4B9);  // 005FE4B3 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FE4B9 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FE4BE add esp, 0x18
    if (c.eax != 0) {  // 005FE4C3 jz 0x005FE4CA
        c.eax = c.eax + 0x4u;  // 005FE4C5 add eax, 0x04
        goto loc_005FE4CC;  // 005FE4C8 jmp 0x005FE4CC
    }
    c.eax = 0u;  // 005FE4CA xor eax, eax
loc_005FE4CC:
    c.esi = R32(c.eax);  // 005FE4CC mov esi, [eax]
    Push(c, 0xCu);  // 005FE4CE push 0x0C
    CallAt(c, R32(0x922928u), 0x005FE4D6);  // 005FE4D0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE4D6 add esp, 0x04
    if (c.eax != 0) {  // 005FE4DB jz 0x005FE4EF
        W32(c.eax, 0x7F5BA0u);  // 005FE4DD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B7E10u);  // 005FE4E3 mov dword ptr [eax+0x04], 0x5B7E10
        W32(c.eax + 0x8u, c.esi);  // 005FE4EA mov [eax+0x08], esi
        goto loc_005FE4F1;  // 005FE4ED jmp 0x005FE4F1
    }
    c.eax = 0u;  // 005FE4EF xor eax, eax
loc_005FE4F1:
    Push(c, 0x0u);  // 005FE4F1 push 0x00
    Push(c, c.eax);  // 005FE4F3 push eax
    Push(c, c.esi);  // 005FE4F4 push esi
    Push(c, 0x0u);  // 005FE4F5 push 0x00
    Push(c, 0x0u);  // 005FE4F7 push 0x00
    Push(c, 0x0u);  // 005FE4F9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE501);  // 005FE4FB call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FE501 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FE506 add esp, 0x18
    if (c.eax != 0) {  // 005FE50B jz 0x005FE512
        c.eax = c.eax + 0x4u;  // 005FE50D add eax, 0x04
        goto loc_005FE514;  // 005FE510 jmp 0x005FE514
    }
    c.eax = 0u;  // 005FE512 xor eax, eax
loc_005FE514:
    c.esi = R32(c.eax);  // 005FE514 mov esi, [eax]
    Push(c, 0xCu);  // 005FE516 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FE51E);  // 005FE518 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE51E add esp, 0x04
    if (c.eax != 0) {  // 005FE523 jz 0x005FE537
        W32(c.eax, 0x7F5BA0u);  // 005FE525 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E7200u);  // 005FE52B mov dword ptr [eax+0x04], 0x5E7200
        W32(c.eax + 0x8u, c.esi);  // 005FE532 mov [eax+0x08], esi
        goto loc_005FE539;  // 005FE535 jmp 0x005FE539
    }
    c.eax = 0u;  // 005FE537 xor eax, eax
loc_005FE539:
    Push(c, 0x0u);  // 005FE539 push 0x00
    Push(c, c.eax);  // 005FE53B push eax
    Push(c, c.esi);  // 005FE53C push esi
    Push(c, 0x0u);  // 005FE53D push 0x00
    Push(c, 0x0u);  // 005FE53F push 0x00
    Push(c, 0x0u);  // 005FE541 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE549);  // 005FE543 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FE549 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FE54E add esp, 0x18
    if (c.eax != 0) {  // 005FE553 jz 0x005FE55A
        c.eax = c.eax + 0x4u;  // 005FE555 add eax, 0x04
        goto loc_005FE55C;  // 005FE558 jmp 0x005FE55C
    }
    c.eax = 0u;  // 005FE55A xor eax, eax
loc_005FE55C:
    c.esi = R32(c.eax);  // 005FE55C mov esi, [eax]
    Push(c, 0xCu);  // 005FE55E push 0x0C
    CallAt(c, R32(0x922928u), 0x005FE566);  // 005FE560 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE566 add esp, 0x04
    if (c.eax != 0) {  // 005FE56B jz 0x005FE57F
        W32(c.eax, 0x7F5BA0u);  // 005FE56D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5FB2C0u);  // 005FE573 mov dword ptr [eax+0x04], 0x5FB2C0
        W32(c.eax + 0x8u, c.esi);  // 005FE57A mov [eax+0x08], esi
        goto loc_005FE581;  // 005FE57D jmp 0x005FE581
    }
    c.eax = 0u;  // 005FE57F xor eax, eax
loc_005FE581:
    Push(c, 0x0u);  // 005FE581 push 0x00
    Push(c, c.eax);  // 005FE583 push eax
    Push(c, c.esi);  // 005FE584 push esi
    Push(c, 0x0u);  // 005FE585 push 0x00
    Push(c, 0x0u);  // 005FE587 push 0x00
    Push(c, 0x0u);  // 005FE589 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE591);  // 005FE58B call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FE591 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FE596 add esp, 0x18
    if (c.eax != 0) {  // 005FE59B jz 0x005FE5A2
        c.eax = c.eax + 0x4u;  // 005FE59D add eax, 0x04
        goto loc_005FE5A4;  // 005FE5A0 jmp 0x005FE5A4
    }
    c.eax = 0u;  // 005FE5A2 xor eax, eax
loc_005FE5A4:
    c.esi = R32(c.eax);  // 005FE5A4 mov esi, [eax]
    Push(c, 0xCu);  // 005FE5A6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FE5AE);  // 005FE5A8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE5AE add esp, 0x04
    if (c.eax != 0) {  // 005FE5B3 jz 0x005FE5C7
        W32(c.eax, 0x7F5BA0u);  // 005FE5B5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D1490u);  // 005FE5BB mov dword ptr [eax+0x04], 0x5D1490
        W32(c.eax + 0x8u, c.esi);  // 005FE5C2 mov [eax+0x08], esi
        goto loc_005FE5C9;  // 005FE5C5 jmp 0x005FE5C9
    }
    c.eax = 0u;  // 005FE5C7 xor eax, eax
loc_005FE5C9:
    Push(c, 0x0u);  // 005FE5C9 push 0x00
    Push(c, c.eax);  // 005FE5CB push eax
    Push(c, c.esi);  // 005FE5CC push esi
    Push(c, 0x0u);  // 005FE5CD push 0x00
    Push(c, 0x0u);  // 005FE5CF push 0x00
    Push(c, 0x0u);  // 005FE5D1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE5D9);  // 005FE5D3 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FE5D9 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FE5DE add esp, 0x18
    if (c.eax != 0) {  // 005FE5E3 jz 0x005FE5EA
        c.eax = c.eax + 0x4u;  // 005FE5E5 add eax, 0x04
        goto loc_005FE5EC;  // 005FE5E8 jmp 0x005FE5EC
    }
    c.eax = 0u;  // 005FE5EA xor eax, eax
loc_005FE5EC:
    c.esi = R32(c.eax);  // 005FE5EC mov esi, [eax]
    Push(c, 0xCu);  // 005FE5EE push 0x0C
    CallAt(c, R32(0x922928u), 0x005FE5F6);  // 005FE5F0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE5F6 add esp, 0x04
    if (c.eax != 0) {  // 005FE5FB jz 0x005FE60F
        W32(c.eax, 0x7F5BA0u);  // 005FE5FD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D17E0u);  // 005FE603 mov dword ptr [eax+0x04], 0x5D17E0
        W32(c.eax + 0x8u, c.esi);  // 005FE60A mov [eax+0x08], esi
        goto loc_005FE611;  // 005FE60D jmp 0x005FE611
    }
    c.eax = 0u;  // 005FE60F xor eax, eax
loc_005FE611:
    Push(c, 0x0u);  // 005FE611 push 0x00
    Push(c, c.eax);  // 005FE613 push eax
    Push(c, c.esi);  // 005FE614 push esi
    Push(c, 0x0u);  // 005FE615 push 0x00
    Push(c, 0x0u);  // 005FE617 push 0x00
    Push(c, 0x0u);  // 005FE619 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE621);  // 005FE61B call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FE621 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FE626 add esp, 0x18
    if (c.eax != 0) {  // 005FE62B jz 0x005FE632
        c.eax = c.eax + 0x4u;  // 005FE62D add eax, 0x04
        goto loc_005FE634;  // 005FE630 jmp 0x005FE634
    }
    c.eax = 0u;  // 005FE632 xor eax, eax
loc_005FE634:
    c.esi = R32(c.eax);  // 005FE634 mov esi, [eax]
    Push(c, 0xCu);  // 005FE636 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FE63E);  // 005FE638 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE63E add esp, 0x04
    if (c.eax != 0) {  // 005FE643 jz 0x005FE657
        W32(c.eax, 0x7F5BA0u);  // 005FE645 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DC2C0u);  // 005FE64B mov dword ptr [eax+0x04], 0x5DC2C0
        W32(c.eax + 0x8u, c.esi);  // 005FE652 mov [eax+0x08], esi
        goto loc_005FE659;  // 005FE655 jmp 0x005FE659
    }
    c.eax = 0u;  // 005FE657 xor eax, eax
loc_005FE659:
    Push(c, 0x0u);  // 005FE659 push 0x00
    Push(c, c.eax);  // 005FE65B push eax
    Push(c, c.esi);  // 005FE65C push esi
    Push(c, 0x0u);  // 005FE65D push 0x00
    Push(c, 0x0u);  // 005FE65F push 0x00
    Push(c, 0x0u);  // 005FE661 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE669);  // 005FE663 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FE669 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FE66E add esp, 0x18
    if (c.eax != 0) {  // 005FE673 jz 0x005FE67A
        c.eax = c.eax + 0x4u;  // 005FE675 add eax, 0x04
        goto loc_005FE67C;  // 005FE678 jmp 0x005FE67C
    }
    c.eax = 0u;  // 005FE67A xor eax, eax
loc_005FE67C:
    c.esi = R32(c.eax);  // 005FE67C mov esi, [eax]
    Push(c, 0xCu);  // 005FE67E push 0x0C
    CallAt(c, R32(0x922928u), 0x005FE686);  // 005FE680 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE686 add esp, 0x04
    if (c.eax != 0) {  // 005FE68B jz 0x005FE69F
        W32(c.eax, 0x7F5BA0u);  // 005FE68D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C45F0u);  // 005FE693 mov dword ptr [eax+0x04], 0x5C45F0
        W32(c.eax + 0x8u, c.esi);  // 005FE69A mov [eax+0x08], esi
        goto loc_005FE6A1;  // 005FE69D jmp 0x005FE6A1
    }
    c.eax = 0u;  // 005FE69F xor eax, eax
loc_005FE6A1:
    Push(c, 0x0u);  // 005FE6A1 push 0x00
    Push(c, c.eax);  // 005FE6A3 push eax
    Push(c, c.esi);  // 005FE6A4 push esi
    Push(c, 0x0u);  // 005FE6A5 push 0x00
    Push(c, 0x0u);  // 005FE6A7 push 0x00
    Push(c, 0x0u);  // 005FE6A9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE6B1);  // 005FE6AB call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FE6B1 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FE6B6 add esp, 0x18
    if (c.eax != 0) {  // 005FE6BB jz 0x005FE6C2
        c.eax = c.eax + 0x4u;  // 005FE6BD add eax, 0x04
        goto loc_005FE6C4;  // 005FE6C0 jmp 0x005FE6C4
    }
    c.eax = 0u;  // 005FE6C2 xor eax, eax
loc_005FE6C4:
    c.esi = R32(c.eax);  // 005FE6C4 mov esi, [eax]
    Push(c, 0xCu);  // 005FE6C6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FE6CE);  // 005FE6C8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE6CE add esp, 0x04
    if (c.eax != 0) {  // 005FE6D3 jz 0x005FE6E7
        W32(c.eax, 0x7F5BA0u);  // 005FE6D5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E8C20u);  // 005FE6DB mov dword ptr [eax+0x04], 0x5E8C20
        W32(c.eax + 0x8u, c.esi);  // 005FE6E2 mov [eax+0x08], esi
        goto loc_005FE6E9;  // 005FE6E5 jmp 0x005FE6E9
    }
    c.eax = 0u;  // 005FE6E7 xor eax, eax
loc_005FE6E9:
    Push(c, 0x0u);  // 005FE6E9 push 0x00
    Push(c, c.eax);  // 005FE6EB push eax
    Push(c, c.esi);  // 005FE6EC push esi
    Push(c, 0x0u);  // 005FE6ED push 0x00
    Push(c, 0x0u);  // 005FE6EF push 0x00
    Push(c, 0x0u);  // 005FE6F1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE6F9);  // 005FE6F3 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FE6F9 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FE6FE add esp, 0x18
    if (c.eax != 0) {  // 005FE703 jz 0x005FE70A
        c.eax = c.eax + 0x4u;  // 005FE705 add eax, 0x04
        goto loc_005FE70C;  // 005FE708 jmp 0x005FE70C
    }
    c.eax = 0u;  // 005FE70A xor eax, eax
loc_005FE70C:
    c.esi = R32(c.eax);  // 005FE70C mov esi, [eax]
    Push(c, 0xCu);  // 005FE70E push 0x0C
    CallAt(c, R32(0x922928u), 0x005FE716);  // 005FE710 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE716 add esp, 0x04
    if (c.eax != 0) {  // 005FE71B jz 0x005FE72F
        W32(c.eax, 0x7F5BA0u);  // 005FE71D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D1030u);  // 005FE723 mov dword ptr [eax+0x04], 0x5D1030
        W32(c.eax + 0x8u, c.esi);  // 005FE72A mov [eax+0x08], esi
        goto loc_005FE731;  // 005FE72D jmp 0x005FE731
    }
    c.eax = 0u;  // 005FE72F xor eax, eax
loc_005FE731:
    Push(c, 0x0u);  // 005FE731 push 0x00
    Push(c, c.eax);  // 005FE733 push eax
    Push(c, c.esi);  // 005FE734 push esi
    Push(c, 0x0u);  // 005FE735 push 0x00
    Push(c, 0x0u);  // 005FE737 push 0x00
    Push(c, 0x0u);  // 005FE739 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE741);  // 005FE73B call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FE741 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FE746 add esp, 0x18
    if (c.eax != 0) {  // 005FE74B jz 0x005FE752
        c.eax = c.eax + 0x4u;  // 005FE74D add eax, 0x04
        goto loc_005FE754;  // 005FE750 jmp 0x005FE754
    }
    c.eax = 0u;  // 005FE752 xor eax, eax
loc_005FE754:
    c.esi = R32(c.eax);  // 005FE754 mov esi, [eax]
    Push(c, 0xCu);  // 005FE756 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FE75E);  // 005FE758 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE75E add esp, 0x04
    if (c.eax != 0) {  // 005FE763 jz 0x005FE777
        W32(c.eax, 0x7F5BA0u);  // 005FE765 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D1380u);  // 005FE76B mov dword ptr [eax+0x04], 0x5D1380
        W32(c.eax + 0x8u, c.esi);  // 005FE772 mov [eax+0x08], esi
        goto loc_005FE779;  // 005FE775 jmp 0x005FE779
    }
    c.eax = 0u;  // 005FE777 xor eax, eax
loc_005FE779:
    Push(c, 0x0u);  // 005FE779 push 0x00
    Push(c, c.eax);  // 005FE77B push eax
    Push(c, c.esi);  // 005FE77C push esi
    Push(c, 0x0u);  // 005FE77D push 0x00
    Push(c, 0x0u);  // 005FE77F push 0x00
    Push(c, 0x0u);  // 005FE781 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE789);  // 005FE783 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FE789 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FE78E add esp, 0x18
    if (c.eax != 0) {  // 005FE793 jz 0x005FE79A
        c.eax = c.eax + 0x4u;  // 005FE795 add eax, 0x04
        goto loc_005FE79C;  // 005FE798 jmp 0x005FE79C
    }
    c.eax = 0u;  // 005FE79A xor eax, eax
loc_005FE79C:
    c.esi = R32(c.eax);  // 005FE79C mov esi, [eax]
    Push(c, 0xCu);  // 005FE79E push 0x0C
    CallAt(c, R32(0x922928u), 0x005FE7A6);  // 005FE7A0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE7A6 add esp, 0x04
    if (c.eax != 0) {  // 005FE7AB jz 0x005FE7BF
        W32(c.eax, 0x7F5BA0u);  // 005FE7AD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C1010u);  // 005FE7B3 mov dword ptr [eax+0x04], 0x5C1010
        W32(c.eax + 0x8u, c.esi);  // 005FE7BA mov [eax+0x08], esi
        goto loc_005FE7C1;  // 005FE7BD jmp 0x005FE7C1
    }
    c.eax = 0u;  // 005FE7BF xor eax, eax
loc_005FE7C1:
    Push(c, 0x0u);  // 005FE7C1 push 0x00
    Push(c, c.eax);  // 005FE7C3 push eax
    Push(c, c.esi);  // 005FE7C4 push esi
    Push(c, 0x0u);  // 005FE7C5 push 0x00
    Push(c, 0x0u);  // 005FE7C7 push 0x00
    Push(c, 0x0u);  // 005FE7C9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE7D1);  // 005FE7CB call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005FE7D1 add esp, 0x14
    c.ecx = c.esp;  // 005FE7D4 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FE7D6 mov [esp+0x14], esp
    Push(c, 0x809388u);  // 005FE7DA push 0x809388
    CallAt(c, 0x0011EB50, 0x005FE7E4);  // 005FE7DF call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005FE7E9);  // 005FE7E4 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005FE7E9 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005FE7EE add esp, 0x04
    if (c.eax != 0) {  // 005FE7F3 jz 0x005FE7FA
        c.eax = c.eax + 0x4u;  // 005FE7F5 add eax, 0x04
        goto loc_005FE7FC;  // 005FE7F8 jmp 0x005FE7FC
    }
    c.eax = 0u;  // 005FE7FA xor eax, eax
loc_005FE7FC:
    c.esi = R32(c.eax);  // 005FE7FC mov esi, [eax]
    Push(c, 0xCu);  // 005FE7FE push 0x0C
    CallAt(c, R32(0x922928u), 0x005FE806);  // 005FE800 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE806 add esp, 0x04
    if (c.eax != 0) {  // 005FE80B jz 0x005FE81F
        W32(c.eax, 0x7F5BA0u);  // 005FE80D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F4000u);  // 005FE813 mov dword ptr [eax+0x04], 0x5F4000
        W32(c.eax + 0x8u, c.esi);  // 005FE81A mov [eax+0x08], esi
        goto loc_005FE821;  // 005FE81D jmp 0x005FE821
    }
    c.eax = 0u;  // 005FE81F xor eax, eax
loc_005FE821:
    Push(c, 0x0u);  // 005FE821 push 0x00
    Push(c, c.eax);  // 005FE823 push eax
    Push(c, c.esi);  // 005FE824 push esi
    Push(c, 0x0u);  // 005FE825 push 0x00
    Push(c, 0x0u);  // 005FE827 push 0x00
    Push(c, 0x0u);  // 005FE829 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE831);  // 005FE82B call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 005FE831 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 005FE835 add esp, 0x18
    c.edi = Pop(c);  // 005FE838 pop edi
    c.esi = Pop(c);  // 005FE839 pop esi
    c.ebp = Pop(c);  // 005FE83A pop ebp
    W32(c.fs_base, c.ecx);  // 005FE83B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005FE842 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005FE843 add esp, 0x1C
    return Ret(c);  // 005FE846 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005C9EB0) { decomp::BroLvl_gela_Event1DukwLanding(ctx); }
DECOMP_FUNC(005CDC90) { decomp::BroLvl_gela_Event3BunkerBEnd(ctx); }
DECOMP_FUNC(005CDD19) { decomp::BroLvl_gela_DynArray_Resize_Ent_SetSightFlags_GEL_E04L01_HAW_WereNotGoi(ctx); }
DECOMP_FUNC(005EABE0) { decomp::BroLvl_gela_GetCvarInt_SetCvarInt_skipto(ctx); }
DECOMP_FUNC(005F1020) { decomp::BroLvl_gela_Event1DukwSquad(ctx); }
DECOMP_FUNC(005FE110) { decomp::BroLvl_gela_GetCvarInt_FindZone_GameApi_SetFloat34AndBump_skipto(ctx); }
