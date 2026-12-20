// script / BUCHHOLZ mission section, agent 2 round 31: buchholz level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_buchholz_HouseCrashPlayerClip (00773860): calls the script interface's GScr_FindZone ("buchholz_zone01"), the script interface's GameApi_SetFloat34AndBump, BroScr_Exploder, the script interface's GScr_StopSound, DynArray_Resize, ScrField_hce29c482, DynArray_Resize, ScrField_hce29c482, DynArray_Resize, ScrField_hce29c482, DynArray_Resize, ScrField_hce29c482, DynArray_Resize, the script interface's Ent_ClearFlag400, DynArray_Resize, the script interface's ScrEnt_GetAngles, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_AnimScriptedNoNotify, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, BroLvl_buchholz_GetEntArrayFirst ("ev3_house_player_clip"), BroScr_TriggerOn, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, Scr_Free; sets to 1 the byte +0x50 of an object it holds (the level object for a notify); threads of BroLvl_buchholz_Ev3HouseChunks; in an SEH frame, its script strings released
void BroLvl_buchholz_HouseCrashPlayerClip(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00773860 push 0xFFFFFFFF
    Push(c, 0x368953u);  // 00773862 push 0x368953
    c.eax = R32(c.fs_base);  // 00773867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077386D push eax
    W32(c.fs_base, c.esp);  // 0077386E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00773875 sub esp, 0x34
    Push(c, c.ebx);  // 00773878 push ebx
    Push(c, c.ebp);  // 00773879 push ebp
    Push(c, c.esi);  // 0077387A push esi
    Push(c, c.edi);  // 0077387B push edi
    c.ebp = 0u;  // 0077387C xor ebp, ebp
    Push(c, 0x820F9Cu);  // 0077387E push 0x820F9C
    c.ecx = c.esp + 0x14u;  // 00773883 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.ebp);  // 00773887 mov [esp+0x50], ebp
    CallAt(c, 0x0011EB50, 0x00773890);  // 0077388B call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00773890 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00773894 push eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00773895 mov byte ptr [esp+0x50], 0x01
    CallAt(c, R32(0x922494u), 0x007738A0);  // 0077389A call [0x00922494]
    c.esp = c.esp + 0x4u;  // 007738A0 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 007738A3 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 007738A7 mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 007738A9 mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x007738B3);  // 007738AE call 0x0011D640
    Push(c, 0xBF800000u);  // 007738B3 push 0xBF800000
    Push(c, c.esi);  // 007738B8 push esi
    CallAt(c, R32(0x9224A4u), 0x007738BF);  // 007738B9 call [0x009224A4]
    c.eax = R32(0x922078u);  // 007738BF mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 007738C4 add esp, 0x08
    if (c.eax != c.ebp) {  // 007738C9 jz 0x007738D0
        c.ecx = c.eax + 0x4u;  // 007738CB lea ecx, [eax+0x04]
        goto loc_007738D2;  // 007738CE jmp 0x007738D2
    }
    c.ecx = 0u;  // 007738D0 xor ecx, ecx
loc_007738D2:
    Push(c, c.ecx);  // 007738D2 push ecx
    c.eax = c.esp;  // 007738D3 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007738D5 mov [esp+0x14], esp
    Push(c, c.ecx);  // 007738D9 push ecx
    W32(c.eax, 0x2u);  // 007738DA mov dword ptr [eax], 0x02
    c.ecx = R32(c.ecx);  // 007738E0 mov ecx, [ecx]
    c.eax = c.esp;  // 007738E2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007738E4 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 007738E8 mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x007738EF);  // 007738EA call 0x001A9BF0
    c.eax = R32(c.esp + 0x6Cu);  // 007738EF mov eax, [esp+0x6C]
    c.ecx = R32(0x922EC0u);  // 007738F3 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 007738F9 add esp, 0x08
    if (c.eax != c.ecx) {  // 007738FE jz 0x0077390A
        Push(c, c.eax);  // 00773900 push eax
        CallAt(c, R32(0x9221ECu), 0x00773907);  // 00773901 call [0x009221EC]
        c.esp = c.esp + 0x4u;  // 00773907 add esp, 0x04
    }
    c.edx = R32(c.esp + 0x60u);  // 0077390A mov edx, [esp+0x60]
    c.eax = 0u;  // 0077390E xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 00773912 setnle al
    if (c.eax == c.ebp) goto loc_00773BBA;  // 00773917 jz 0x00773BBA
    c.edi = 0x1u;  // 0077391D mov edi, 0x01
loc_00773922:
    c.eax = R32(c.esp + 0x5Cu);  // 00773922 mov eax, [esp+0x5C]
    c.ebx = c.edi - 0x1u;  // 00773926 lea ebx, [edi-0x01]
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x64u, 0x0u);  // 0077392B mov dword ptr [esp+0x64], 0x00
    if (ua < ub) {  // 00773933 jnb 0x0077393E
        c.edx = R32(c.esp + 0x54u);  // 00773935 mov edx, [esp+0x54]
        c.esi = c.edx + c.ebp * 1;  // 00773939 lea esi, [edx+ebp*1]
        goto loc_00773953;  // 0077393C jmp 0x00773953
    }
    c.eax = c.edi + 0x3u;  // 0077393E lea eax, [edi+0x03]
    Push(c, c.eax);  // 00773941 push eax
    Push(c, c.edi);  // 00773942 push edi
    c.ecx = c.esp + 0x5Cu;  // 00773943 lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x0077394C);  // 00773947 call 0x00015A90
    c.ecx = R32(c.esp + 0x54u);  // 0077394C mov ecx, [esp+0x54]
    c.esi = c.ecx + c.ebp * 1;  // 00773950 lea esi, [ecx+ebp*1]
loc_00773953:
    Push(c, c.ecx);  // 00773953 push ecx
    c.eax = c.esi;  // 00773954 mov eax, esi
    c.edx = R32(c.eax);  // 00773956 mov edx, [eax]
    c.ecx = c.esp;  // 00773958 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0077395A mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 0077395E mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00773965);  // 00773960 call 0x0018F890
    c.ecx = R32(c.eax);  // 00773965 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00773967 add esp, 0x04
    if (c.ecx == 0x1u) {  // 0077396D jnz 0x0077397D
        c.eax = R32(0x8CC8A8u);  // 0077396F mov eax, [0x008CC8A8]
        W32(c.esp + 0x64u, c.eax);  // 00773974 mov [esp+0x64], eax
        goto loc_00773A39;  // 00773978 jmp 0x00773A39
    }
    if (c.ebx >= R32(c.esp + 0x5Cu)) {  // 00773981 jb 0x00773998
        c.ecx = c.edi + 0x3u;  // 00773983 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 00773986 push ecx
        Push(c, c.edi);  // 00773987 push edi
        c.ecx = c.esp + 0x5Cu;  // 00773988 lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x00773991);  // 0077398C call 0x00015A90
        c.edx = R32(c.esp + 0x54u);  // 00773991 mov edx, [esp+0x54]
        c.esi = c.edx + c.ebp * 1;  // 00773995 lea esi, [edx+ebp*1]
    }
    Push(c, c.ecx);  // 00773998 push ecx
    c.ecx = R32(c.esi);  // 00773999 mov ecx, [esi]
    c.eax = c.esp;  // 0077399B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0077399D mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 007739A1 mov [eax], ecx
    CallAt(c, 0x0018F890, 0x007739A8);  // 007739A3 call 0x0018F890
    c.ecx = R32(c.eax);  // 007739A8 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 007739AA add esp, 0x04
    if (c.ecx == 0x2u) {  // 007739B0 jnz 0x007739BA
        c.edx = R32(0x8CC8B4u);  // 007739B2 mov edx, [0x008CC8B4]
        goto loc_00773A35;  // 007739B8 jmp 0x00773A35
    }
    if (c.ebx >= R32(c.esp + 0x5Cu)) {  // 007739BE jb 0x007739D5
        c.eax = c.edi + 0x3u;  // 007739C0 lea eax, [edi+0x03]
        Push(c, c.eax);  // 007739C3 push eax
        Push(c, c.edi);  // 007739C4 push edi
        c.ecx = c.esp + 0x5Cu;  // 007739C5 lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x007739CE);  // 007739C9 call 0x00015A90
        c.ecx = R32(c.esp + 0x54u);  // 007739CE mov ecx, [esp+0x54]
        c.esi = c.ecx + c.ebp * 1;  // 007739D2 lea esi, [ecx+ebp*1]
    }
    c.edx = R32(c.esi);  // 007739D5 mov edx, [esi]
    Push(c, c.ecx);  // 007739D7 push ecx
    c.eax = c.esp;  // 007739D8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007739DA mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 007739DE mov [eax], edx
    CallAt(c, 0x0018F890, 0x007739E5);  // 007739E0 call 0x0018F890
    c.ecx = R32(c.eax);  // 007739E5 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 007739E7 add esp, 0x04
    if (c.ecx == 0x3u) {  // 007739ED jnz 0x007739FA
        c.eax = R32(0x8CC8C0u);  // 007739EF mov eax, [0x008CC8C0]
        W32(c.esp + 0x64u, c.eax);  // 007739F4 mov [esp+0x64], eax
        goto loc_00773A39;  // 007739F8 jmp 0x00773A39
    }
    if (c.ebx >= R32(c.esp + 0x5Cu)) {  // 007739FE jb 0x00773A15
        c.ecx = c.edi + 0x3u;  // 00773A00 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 00773A03 push ecx
        Push(c, c.edi);  // 00773A04 push edi
        c.ecx = c.esp + 0x5Cu;  // 00773A05 lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x00773A0E);  // 00773A09 call 0x00015A90
        c.edx = R32(c.esp + 0x54u);  // 00773A0E mov edx, [esp+0x54]
        c.esi = c.edx + c.ebp * 1;  // 00773A12 lea esi, [edx+ebp*1]
    }
    Push(c, c.ecx);  // 00773A15 push ecx
    c.ecx = R32(c.esi);  // 00773A16 mov ecx, [esi]
    c.eax = c.esp;  // 00773A18 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00773A1A mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00773A1E mov [eax], ecx
    CallAt(c, 0x0018F890, 0x00773A25);  // 00773A20 call 0x0018F890
    c.ecx = R32(c.eax);  // 00773A25 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00773A27 add esp, 0x04
    if (c.ecx != 0x4u) goto loc_00773A39;  // 00773A2D jnz 0x00773A39
    c.edx = R32(0x8CC8CCu);  // 00773A2F mov edx, [0x008CC8CC]
loc_00773A35:
    W32(c.esp + 0x64u, c.edx);  // 00773A35 mov [esp+0x64], edx
loc_00773A39:
    if (c.ebx >= R32(c.esp + 0x5Cu)) {  // 00773A3D jb 0x00773A54
        c.eax = c.edi + 0x3u;  // 00773A3F lea eax, [edi+0x03]
        Push(c, c.eax);  // 00773A42 push eax
        Push(c, c.edi);  // 00773A43 push edi
        c.ecx = c.esp + 0x5Cu;  // 00773A44 lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x00773A4D);  // 00773A48 call 0x00015A90
        c.ecx = R32(c.esp + 0x54u);  // 00773A4D mov ecx, [esp+0x54]
        c.esi = c.ecx + c.ebp * 1;  // 00773A51 lea esi, [ecx+ebp*1]
    }
    c.eax = R32(c.esi);  // 00773A54 mov eax, [esi]
    Push(c, c.eax);  // 00773A56 push eax
    CallAt(c, R32(0x922564u), 0x00773A5D);  // 00773A57 call [0x00922564]
    c.eax = R32(c.esp + 0x60u);  // 00773A5D mov eax, [esp+0x60]
    c.esp = c.esp + 0x4u;  // 00773A61 add esp, 0x04
    if (c.ebx >= c.eax) {  // 00773A66 jb 0x00773A7D
        c.edx = c.edi + 0x3u;  // 00773A68 lea edx, [edi+0x03]
        Push(c, c.edx);  // 00773A6B push edx
        Push(c, c.edi);  // 00773A6C push edi
        c.ecx = c.esp + 0x5Cu;  // 00773A6D lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x00773A76);  // 00773A71 call 0x00015A90
        c.eax = R32(c.esp + 0x54u);  // 00773A76 mov eax, [esp+0x54]
        c.esi = c.eax + c.ebp * 1;  // 00773A7A lea esi, [eax+ebp*1]
    }
    c.ecx = R32(c.esi);  // 00773A7D mov ecx, [esi]
    Push(c, c.ecx);  // 00773A7F push ecx
    c.edx = c.esp + 0x30u;  // 00773A80 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00773A84 push edx
    CallAt(c, R32(0x922BA0u), 0x00773A8B);  // 00773A85 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00773A8B mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00773A8D mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00773A91 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00773A94 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 00773A98 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.eax);  // 00773A9B mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x64u);  // 00773A9F mov eax, [esp+0x64]
    c.esp = c.esp + 0x8u;  // 00773AA3 add esp, 0x08
    if (c.ebx >= c.eax) {  // 00773AA8 jb 0x00773ABF
        c.ecx = c.edi + 0x3u;  // 00773AAA lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 00773AAD push ecx
        Push(c, c.edi);  // 00773AAE push edi
        c.ecx = c.esp + 0x5Cu;  // 00773AAF lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x00773AB8);  // 00773AB3 call 0x00015A90
        c.edx = R32(c.esp + 0x54u);  // 00773AB8 mov edx, [esp+0x54]
        c.esi = c.edx + c.ebp * 1;  // 00773ABC lea esi, [edx+ebp*1]
    }
    c.eax = R32(c.esi);  // 00773ABF mov eax, [esi]
    Push(c, c.eax);  // 00773AC1 push eax
    c.ecx = c.esp + 0x3Cu;  // 00773AC2 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00773AC6 push ecx
    CallAt(c, R32(0x922B20u), 0x00773ACD);  // 00773AC7 call [0x00922B20]
    c.edx = R32(c.eax);  // 00773ACD mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00773ACF mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00773AD3 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00773AD6 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00773ADA mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x64u);  // 00773ADD mov eax, [esp+0x64]
    c.esp = c.esp + 0x8u;  // 00773AE1 add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x28u, c.edx);  // 00773AE6 mov [esp+0x28], edx
    if (ua >= ub) {  // 00773AEA jb 0x00773B01
        c.eax = c.edi + 0x3u;  // 00773AEC lea eax, [edi+0x03]
        Push(c, c.eax);  // 00773AEF push eax
        Push(c, c.edi);  // 00773AF0 push edi
        c.ecx = c.esp + 0x5Cu;  // 00773AF1 lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x00773AFA);  // 00773AF5 call 0x00015A90
        c.ecx = R32(c.esp + 0x54u);  // 00773AFA mov ecx, [esp+0x54]
        c.esi = c.ecx + c.ebp * 1;  // 00773AFE lea esi, [ecx+ebp*1]
    }
    c.edx = R32(c.esp + 0x64u);  // 00773B01 mov edx, [esp+0x64]
    Push(c, c.edx);  // 00773B05 push edx
    c.ecx = c.esp + 0x18u;  // 00773B06 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00773B0A push ecx
    c.edx = c.esp + 0x28u;  // 00773B0B lea edx, [esp+0x28]
    Push(c, c.edx);  // 00773B0F push edx
    c.eax = c.esi;  // 00773B10 mov eax, esi
    c.eax = R32(c.eax);  // 00773B12 mov eax, [eax]
    Push(c, 0x54E3B2B6u);  // 00773B14 push 0x54E3B2B6
    Push(c, c.eax);  // 00773B19 push eax
    CallAt(c, R32(0x9224C0u), 0x00773B20);  // 00773B1A call [0x009224C0]
    c.eax = R32(c.esp + 0x70u);  // 00773B20 mov eax, [esp+0x70]
    c.esp = c.esp + 0x14u;  // 00773B24 add esp, 0x14
    if (c.ebx >= c.eax) {  // 00773B29 jb 0x00773B40
        c.eax = c.edi + 0x3u;  // 00773B2B lea eax, [edi+0x03]
        Push(c, c.eax);  // 00773B2E push eax
        Push(c, c.edi);  // 00773B2F push edi
        c.ecx = c.esp + 0x5Cu;  // 00773B30 lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x00773B39);  // 00773B34 call 0x00015A90
        c.ecx = R32(c.esp + 0x54u);  // 00773B39 mov ecx, [esp+0x54]
        c.esi = c.ecx + c.ebp * 1;  // 00773B3D lea esi, [ecx+ebp*1]
    }
    c.ecx = R32(c.esp + 0x5Cu);  // 00773B40 mov ecx, [esp+0x5C]
    c.eax = c.esi;  // 00773B44 mov eax, esi
    c.ebx = R32(c.eax);  // 00773B46 mov ebx, [eax]
    c.eax = c.edi - 0x1u;  // 00773B48 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 00773B4D jb 0x00773B64
        c.edx = c.edi + 0x3u;  // 00773B4F lea edx, [edi+0x03]
        Push(c, c.edx);  // 00773B52 push edx
        Push(c, c.edi);  // 00773B53 push edi
        c.ecx = c.esp + 0x5Cu;  // 00773B54 lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x00773B5D);  // 00773B58 call 0x00015A90
        c.eax = R32(c.esp + 0x54u);  // 00773B5D mov eax, [esp+0x54]
        c.esi = c.eax + c.ebp * 1;  // 00773B61 lea esi, [eax+ebp*1]
    }
    c.esi = R32(c.esi);  // 00773B64 mov esi, [esi]
    Push(c, 0xCu);  // 00773B66 push 0x0C
    CallAt(c, R32(0x922928u), 0x00773B6E);  // 00773B68 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00773B6E add esp, 0x04
    if (c.eax != 0) {  // 00773B73 jz 0x00773B87
        W32(c.eax, 0x7F5BA0u);  // 00773B75 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7610C0u);  // 00773B7B mov dword ptr [eax+0x04], 0x7610C0
        W32(c.eax + 0x8u, c.ebx);  // 00773B82 mov [eax+0x08], ebx
        goto loc_00773B89;  // 00773B85 jmp 0x00773B89
    }
    c.eax = 0u;  // 00773B87 xor eax, eax
loc_00773B89:
    Push(c, c.eax);  // 00773B89 push eax
    Push(c, 0x54E3B2B6u);  // 00773B8A push 0x54E3B2B6
    Push(c, c.esi);  // 00773B8F push esi
    Push(c, c.ebx);  // 00773B90 push ebx
    Push(c, 0x0u);  // 00773B91 push 0x00
    Push(c, 0x0u);  // 00773B93 push 0x00
    Push(c, 0x0u);  // 00773B95 push 0x00
    CallAt(c, R32(0x922170u), 0x00773B9D);  // 00773B97 call [0x00922170]
    c.edx = R32(c.esp + 0x7Cu);  // 00773B9D mov edx, [esp+0x7C]
    c.esp = c.esp + 0x1Cu;  // 00773BA1 add esp, 0x1C
    c.edi = c.edi + 1u;  // 00773BA4 inc edi
    c.eax = 0u;  // 00773BA5 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 00773BA7 add ebp, 0x04
    c.ecx = c.edi - 0x1u;  // 00773BAA lea ecx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 00773BAF setl al
    if (c.eax != 0) goto loc_00773922;  // 00773BB4 jnz 0x00773922
loc_00773BBA:
    Push(c, c.ecx);  // 00773BBA push ecx
    c.ecx = c.esp;  // 00773BBB mov ecx, esp
    W32(c.esp + 0x64u, c.esp);  // 00773BBD mov [esp+0x64], esp
    Push(c, 0x820F84u);  // 00773BC1 push 0x820F84
    CallAt(c, 0x0011EB50, 0x00773BCB);  // 00773BC6 call 0x0011EB50
    c.edx = c.esp + 0x64u;  // 00773BCB lea edx, [esp+0x64]
    Push(c, c.edx);  // 00773BCF push edx
    CallAt(c, 0x00764E40, 0x00773BD5);  // 00773BD0 call 0x00764E40
    c.ecx = R32(c.esp + 0x68u);  // 00773BD5 mov ecx, [esp+0x68]
    c.esp = c.esp + 0x4u;  // 00773BD9 add esp, 0x04
    c.eax = c.esp;  // 00773BDC mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 00773BDE mov [esp+0x68], esp
    W32(c.eax, c.ecx);  // 00773BE2 mov [eax], ecx
    CallAt(c, 0x0019B940, 0x00773BE9);  // 00773BE4 call 0x0019B940
    c.eax = R32(0x922078u);  // 00773BE9 mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 00773BEE add esp, 0x04
    if (c.eax != 0) {  // 00773BF3 jz 0x00773BFA
        c.eax = c.eax + 0x4u;  // 00773BF5 add eax, 0x04
        goto loc_00773BFC;  // 00773BF8 jmp 0x00773BFC
    }
    c.eax = 0u;  // 00773BFA xor eax, eax
loc_00773BFC:
    c.esi = R32(c.eax);  // 00773BFC mov esi, [eax]
    Push(c, 0xCu);  // 00773BFE push 0x0C
    CallAt(c, R32(0x922928u), 0x00773C06);  // 00773C00 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00773C06 add esp, 0x04
    if (c.eax != 0) {  // 00773C0B jz 0x00773C1F
        W32(c.eax, 0x7F5BA0u);  // 00773C0D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x769180u);  // 00773C13 mov dword ptr [eax+0x04], 0x769180
        W32(c.eax + 0x8u, c.esi);  // 00773C1A mov [eax+0x08], esi
        goto loc_00773C21;  // 00773C1D jmp 0x00773C21
    }
    c.eax = 0u;  // 00773C1F xor eax, eax
loc_00773C21:
    Push(c, 0x0u);  // 00773C21 push 0x00
    Push(c, c.eax);  // 00773C23 push eax
    Push(c, c.esi);  // 00773C24 push esi
    Push(c, 0x0u);  // 00773C25 push 0x00
    Push(c, 0x0u);  // 00773C27 push 0x00
    Push(c, 0x0u);  // 00773C29 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00773C31);  // 00773C2B call [0x0092216C]
    c.eax = R32(0x922078u);  // 00773C31 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00773C36 add esp, 0x18
    if (c.eax != 0) {  // 00773C3B jz 0x00773C44
        c.eax = c.eax + 0x4u;  // 00773C3D add eax, 0x04
        c.ecx = c.eax;  // 00773C40 mov ecx, eax
        goto loc_00773C48;  // 00773C42 jmp 0x00773C48
    }
    c.eax = 0u;  // 00773C44 xor eax, eax
    c.ecx = 0u;  // 00773C46 xor ecx, ecx
loc_00773C48:
    c.esi = R32(c.eax);  // 00773C48 mov esi, [eax]
    c.edi = R32(c.ecx);  // 00773C4A mov edi, [ecx]
    Push(c, 0xCu);  // 00773C4C push 0x0C
    CallAt(c, R32(0x922928u), 0x00773C54);  // 00773C4E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00773C54 add esp, 0x04
    if (c.eax != 0) {  // 00773C59 jz 0x00773C6D
        W32(c.eax, 0x7F5BA0u);  // 00773C5B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7717B0u);  // 00773C61 mov dword ptr [eax+0x04], 0x7717B0
        W32(c.eax + 0x8u, c.esi);  // 00773C68 mov [eax+0x08], esi
        goto loc_00773C6F;  // 00773C6B jmp 0x00773C6F
    }
    c.eax = 0u;  // 00773C6D xor eax, eax
loc_00773C6F:
    Push(c, c.eax);  // 00773C6F push eax
    Push(c, 0x281EA358u);  // 00773C70 push 0x281EA358
    Push(c, c.edi);  // 00773C75 push edi
    Push(c, c.esi);  // 00773C76 push esi
    Push(c, 0x0u);  // 00773C77 push 0x00
    Push(c, 0x0u);  // 00773C79 push 0x00
    Push(c, 0x0u);  // 00773C7B push 0x00
    CallAt(c, R32(0x922170u), 0x00773C83);  // 00773C7D call [0x00922170]
    c.eax = R32(c.esp + 0x70u);  // 00773C83 mov eax, [esp+0x70]
    c.esp = c.esp + 0x1Cu;  // 00773C87 add esp, 0x1C
    ua = c.eax;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00773C8C mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != 0) {  // 00773C94 jz 0x00773C9F
        Push(c, c.eax);  // 00773C96 push eax
        CallAt(c, 0x002F5E10, 0x00773C9C);  // 00773C97 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00773C9C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 00773C9F mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 00773CA3 pop edi
    c.esi = Pop(c);  // 00773CA4 pop esi
    c.ebp = Pop(c);  // 00773CA5 pop ebp
    W32(c.fs_base, c.ecx);  // 00773CA6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00773CAD pop ebx
    c.esp = c.esp + 0x40u;  // 00773CAE add esp, 0x40
    return Ret(c);  // 00773CB1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00773860) { decomp::BroLvl_buchholz_HouseCrashPlayerClip(ctx); }
