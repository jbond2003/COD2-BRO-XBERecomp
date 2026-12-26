// script / EILEDORF mission section, agent 2 round 39: eiledorf level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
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

// BroLvl_eiledorf_ForceSpawn_Wait_Lt_Hubert (00744E8D): calls the script interface's GScr_ForceSpawn, Scr_Wait, the script interface's ScrActor_SetString_ec ("Lt. Hubert"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrEnt_SetHealth, the script interface's ScrEnt_SetAnimname ("redshirt"), the script interface's ScrEnt_SetTargetname ("outro_spawned_guy"), the script interface's GScr_GetNode ("targetname", "outro_redshirt_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's Ent_SetSightFlags, Scr_WaitTill, the script interface's Scr_QueueNotify (notify hashes 0x3DCCCCCD, 0x42000000, 0x6AC4AFB5); sets to 1 the byte +0x854 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eiledorf_ForceSpawn_Wait_Lt_Hubert(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 00744E8D lea ecx, [ecx]
loc_00744E90:
    Push(c, 0x0u);  // 00744E90 push 0x00
    Push(c, c.esi);  // 00744E92 push esi
    CallAt(c, R32(0x922520u), 0x00744E99);  // 00744E93 call [0x00922520]
    c.ecx = R32(0x922030u);  // 00744E99 mov ecx, [0x00922030]
    Push(c, 0x3DCCCCCDu);  // 00744E9F push 0x3DCCCCCD
    W32(c.ecx + 0x974u, c.eax);  // 00744EA4 mov [ecx+0x974], eax
    CallAt(c, 0x0011E4F0, 0x00744EAF);  // 00744EAA call 0x0011E4F0
    c.edx = R32(0x922030u);  // 00744EAF mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x974u);  // 00744EB5 mov eax, [edx+0x974]
    Push(c, c.eax);  // 00744EBB push eax
    CallAt(c, R32(0x922214u), 0x00744EC2);  // 00744EBC call [0x00922214]
    c.esp = c.esp + 0x10u;  // 00744EC2 add esp, 0x10
    if (c.eax == 0) goto loc_00744E90;  // 00744EC7 jz 0x00744E90
    Push(c, 0x81EBBCu);  // 00744EC9 push 0x81EBBC
    c.ecx = c.esp + 0xCu;  // 00744ECE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00744ED7);  // 00744ED2 call 0x0011EB50
    c.esi = R32(0x922030u);  // 00744ED7 mov esi, [0x00922030]
    Push(c, c.ecx);  // 00744EDD push ecx
    c.edx = c.esp + 0xCu;  // 00744EDE lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00744EE2 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00744EE4 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00744EE8 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 00744EE9 mov dword ptr [esp+0x2C], 0x01
    c.esi = c.esi + 0x974u;  // 00744EF1 add esi, 0x974
    CallAt(c, 0x0011D5E0, 0x00744EFC);  // 00744EF7 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00744EFC mov eax, [esi]
    Push(c, c.eax);  // 00744EFE push eax
    CallAt(c, R32(0x922D2Cu), 0x00744F05);  // 00744EFF call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 00744F05 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00744F08 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edi);  // 00744F0C mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00744F15);  // 00744F10 call 0x0011D640
    c.ecx = R32(0x922030u);  // 00744F15 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x974u);  // 00744F1B mov edx, [ecx+0x974]
    Push(c, 0x42000000u);  // 00744F21 push 0x42000000
    Push(c, c.edx);  // 00744F26 push edx
    CallAt(c, R32(0x922DF4u), 0x00744F2D);  // 00744F27 call [0x00922DF4]
    c.eax = R32(0x922030u);  // 00744F2D mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x974u);  // 00744F32 mov ecx, [eax+0x974]
    Push(c, 0x186A0u);  // 00744F38 push 0x186A0
    Push(c, c.ecx);  // 00744F3D push ecx
    CallAt(c, R32(0x922B94u), 0x00744F44);  // 00744F3E call [0x00922B94]
    c.esp = c.esp + 0x10u;  // 00744F44 add esp, 0x10
    Push(c, 0x80C900u);  // 00744F47 push 0x80C900
    c.ecx = c.esp + 0xCu;  // 00744F4C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00744F55);  // 00744F50 call 0x0011EB50
    c.esi = R32(0x922030u);  // 00744F55 mov esi, [0x00922030]
    Push(c, c.ecx);  // 00744F5B push ecx
    c.edx = c.esp + 0xCu;  // 00744F5C lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00744F60 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00744F62 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00744F66 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 00744F67 mov dword ptr [esp+0x2C], 0x02
    c.esi = c.esi + 0x974u;  // 00744F6F add esi, 0x974
    CallAt(c, 0x0011D5E0, 0x00744F7A);  // 00744F75 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00744F7A mov eax, [esi]
    Push(c, c.eax);  // 00744F7C push eax
    CallAt(c, R32(0x922C44u), 0x00744F83);  // 00744F7D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00744F83 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00744F86 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edi);  // 00744F8A mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00744F93);  // 00744F8E call 0x0011D640
    Push(c, 0x81EBA8u);  // 00744F93 push 0x81EBA8
    c.ecx = c.esp + 0xCu;  // 00744F98 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00744FA1);  // 00744F9C call 0x0011EB50
    c.esi = R32(0x922030u);  // 00744FA1 mov esi, [0x00922030]
    Push(c, c.ecx);  // 00744FA7 push ecx
    c.edx = c.esp + 0xCu;  // 00744FA8 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00744FAC mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00744FAE mov [esp+0x1C], esp
    Push(c, c.edx);  // 00744FB2 push edx
    W32(c.esp + 0x2Cu, 0x3u);  // 00744FB3 mov dword ptr [esp+0x2C], 0x03
    c.esi = c.esi + 0x974u;  // 00744FBB add esi, 0x974
    CallAt(c, 0x0011D5E0, 0x00744FC6);  // 00744FC1 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00744FC6 mov eax, [esi]
    Push(c, c.eax);  // 00744FC8 push eax
    CallAt(c, R32(0x922B54u), 0x00744FCF);  // 00744FC9 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00744FCF add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00744FD2 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edi);  // 00744FD6 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00744FDF);  // 00744FDA call 0x0011D640
    Push(c, 0x82DDA8u);  // 00744FDF push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00744FE4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00744FED);  // 00744FE8 call 0x0011EB50
    Push(c, 0x81EB94u);  // 00744FED push 0x81EB94
    c.ecx = c.esp + 0x14u;  // 00744FF2 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, 0x4u);  // 00744FF6 mov dword ptr [esp+0x28], 0x04
    CallAt(c, 0x0011EB50, 0x00745003);  // 00744FFE call 0x0011EB50
    W8(c.esp + 0x24u, uint8_t(0x5u));  // 00745003 mov byte ptr [esp+0x24], 0x05
    Push(c, 0x0u);  // 00745008 push 0x00
    Push(c, 0x0u);  // 0074500A push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0074500C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00745010 push ecx
    c.edx = c.esp + 0x1Cu;  // 00745011 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00745015 push edx
    CallAt(c, R32(0x9221CCu), 0x0074501C);  // 00745016 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074501C add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0xCu, c.eax);  // 00745021 mov [esp+0x0C], eax
    if (ua == ub) {  // 00745025 jnz 0x0074502F
        W32(c.esp + 0xCu, 0x0u);  // 00745027 mov dword ptr [esp+0x0C], 0x00
    }
    c.eax = R32(0x922030u);  // 0074502F mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x974u);  // 00745034 mov eax, [eax+0x974]
    c.ecx = c.esp + 0xCu;  // 0074503A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0074503E push ecx
    Push(c, c.eax);  // 0074503F push eax
    CallAt(c, R32(0x922688u), 0x00745046);  // 00745040 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00745046 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00745049 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x4u));  // 0074504D mov byte ptr [esp+0x24], 0x04
    CallAt(c, 0x0011D640, 0x00745057);  // 00745052 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00745057 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 0074505B mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00745064);  // 0074505F call 0x0011D640
    c.edx = R32(0x922030u);  // 00745064 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x974u);  // 0074506A mov eax, [edx+0x974]
    Push(c, 0x1u);  // 00745070 push 0x01
    Push(c, 0x1u);  // 00745072 push 0x01
    Push(c, 0x1u);  // 00745074 push 0x01
    Push(c, c.eax);  // 00745076 push eax
    CallAt(c, R32(0x9223A0u), 0x0074507D);  // 00745077 call [0x009223A0]
    c.esp = c.esp + 0x10u;  // 0074507D add esp, 0x10
    c.eax = 0x32304Cu;  // 00745080 mov eax, 0x32304C
    Push(c, c.eax);  // 00745085 push eax
    Push(c, c.ecx);  // 00745086 push ecx
    c.ecx = R32(0x922030u);  // 00745087 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x974u);  // 0074508D mov edx, [ecx+0x974]
    c.eax = c.esp;  // 00745093 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00745095 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00745099 mov [eax], edx
    CallAt(c, 0x0011E570, 0x007450A0);  // 0074509B call 0x0011E570
    c.eax = R32(0x922030u);  // 007450A0 mov eax, [0x00922030]
    W8(c.eax + 0x854u, uint8_t(0x1u));  // 007450A5 mov byte ptr [eax+0x854], 0x01
    c.ecx = R32(0x922030u);  // 007450AC mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x4u);  // 007450B2 mov edx, [ecx+0x04]
    Push(c, 0x6AC4AFB5u);  // 007450B5 push 0x6AC4AFB5
    Push(c, c.edx);  // 007450BA push edx
    CallAt(c, R32(0x9221A4u), 0x007450C1);  // 007450BB call [0x009221A4]
    c.ecx = R32(c.esp + 0x2Cu);  // 007450C1 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 007450C5 add esp, 0x10
    c.edi = Pop(c);  // 007450C8 pop edi
    W32(c.fs_base, c.ecx);  // 007450C9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007450D0 pop esi
    c.esp = c.esp + 0x20u;  // 007450D1 add esp, 0x20
    return Ret(c);  // 007450D4 ret
}

// BroLvl_eilendorf_Flakvierling1Bomb (00747B00): calls the script interface's GScr_GetEntArray ("fv1_use_trig"), Scr_WaitTill, the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("fv1_bomb"), the script interface's Ent_SetRefFlagEF, the script interface's GScr_PlaySound ("plant_bomb"), BroLvl_eiledorf_Wait_742AD0, the script interface's GScr_Delete, Scr_HashName ("leaving_fv1_bunker"), the script interface's Scr_QueueNotify, Scr_HashName ("killed_vierling1"), the script interface's Scr_QueueNotify, BroLvl_eilendorf_FlakvierlingExplode, the script interface's Ent_Set29C, the script interface's GScr_GetEntArray ("fv1_hurt"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin (notify hash 0xFFFFFFFF); sets to 1 the byte +0x93D of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eilendorf_Flakvierling1Bomb(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00747B00 push 0xFFFFFFFF
    Push(c, 0x3661D8u);  // 00747B02 push 0x3661D8
    c.eax = R32(c.fs_base);  // 00747B07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00747B0D push eax
    W32(c.fs_base, c.esp);  // 00747B0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00747B15 sub esp, 0x28
    Push(c, c.esi);  // 00747B18 push esi
    Push(c, c.edi);  // 00747B19 push edi
    Push(c, 0x81ED88u);  // 00747B1A push 0x81ED88
    c.ecx = c.esp + 0xCu;  // 00747B1F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00747B28);  // 00747B23 call 0x0011EB50
    Push(c, 0x0u);  // 00747B28 push 0x00
    Push(c, 0x0u);  // 00747B2A push 0x00
    Push(c, 0x0u);  // 00747B2C push 0x00
    c.eax = c.esp + 0x14u;  // 00747B2E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00747B32 push 0xD786B4C
    Push(c, c.eax);  // 00747B37 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 00747B38 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00747B46);  // 00747B40 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00747B46 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00747B49 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00747B4C lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00747B50 mov esi, eax
    W32(c.esp + 0x38u, c.edi);  // 00747B52 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00747B5B);  // 00747B56 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00747B5B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00747B60 push eax
    Push(c, c.ecx);  // 00747B61 push ecx
    c.eax = c.esp;  // 00747B62 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00747B64 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00747B68 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00747B6F);  // 00747B6A call 0x0011E570
    Push(c, c.esi);  // 00747B6F push esi
    CallAt(c, R32(0x922540u), 0x00747B76);  // 00747B70 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 00747B76 add esp, 0x0C
    Push(c, 0x81ED7Cu);  // 00747B79 push 0x81ED7C
    c.ecx = c.esp + 0xCu;  // 00747B7E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00747B87);  // 00747B82 call 0x0011EB50
    Push(c, 0x0u);  // 00747B87 push 0x00
    Push(c, 0x0u);  // 00747B89 push 0x00
    Push(c, 0x0u);  // 00747B8B push 0x00
    c.ecx = c.esp + 0x14u;  // 00747B8D lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00747B91 push 0xD786B4C
    Push(c, c.ecx);  // 00747B96 push ecx
    W32(c.esp + 0x4Cu, 0x1u);  // 00747B97 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00747BA5);  // 00747B9F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00747BA5 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00747BA8 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00747BAC mov esi, eax
    W32(c.esp + 0x38u, c.edi);  // 00747BAE mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00747BB7);  // 00747BB2 call 0x0011D640
    Push(c, 0x0u);  // 00747BB7 push 0x00
    Push(c, c.esi);  // 00747BB9 push esi
    CallAt(c, R32(0x922544u), 0x00747BC0);  // 00747BBA call [0x00922544]
    c.esp = c.esp + 0x8u;  // 00747BC0 add esp, 0x08
    Push(c, 0x7FFCB4u);  // 00747BC3 push 0x7FFCB4
    c.ecx = c.esp + 0xCu;  // 00747BC8 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00747BD1);  // 00747BCC call 0x0011EB50
    Push(c, 0x0u);  // 00747BD1 push 0x00
    Push(c, 0x0u);  // 00747BD3 push 0x00
    Push(c, 0x0u);  // 00747BD5 push 0x00
    c.edx = c.esp + 0x14u;  // 00747BD7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00747BDB push edx
    Push(c, c.esi);  // 00747BDC push esi
    W32(c.esp + 0x4Cu, 0x2u);  // 00747BDD mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221DCu), 0x00747BEB);  // 00747BE5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00747BEB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00747BEE lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, c.edi);  // 00747BF2 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00747BFB);  // 00747BF6 call 0x0011D640
    Push(c, c.ecx);  // 00747BFB push ecx
    c.eax = c.esp;  // 00747BFC mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00747BFE mov [esp+0x0C], esp
    W32(c.eax, 0x8u);  // 00747C02 mov dword ptr [eax], 0x08
    CallAt(c, 0x00742AD0, 0x00747C0D);  // 00747C08 call 0x00742AD0
    Push(c, c.esi);  // 00747C0D push esi
    CallAt(c, R32(0x922540u), 0x00747C14);  // 00747C0E call [0x00922540]
    c.eax = R32(0x922030u);  // 00747C14 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 00747C19 add esp, 0x08
    if (c.eax != 0) {  // 00747C1E jz 0x00747C25
        c.esi = c.eax + 0x4u;  // 00747C20 lea esi, [eax+0x04]
        goto loc_00747C27;  // 00747C23 jmp 0x00747C27
    }
    c.esi = 0u;  // 00747C25 xor esi, esi
loc_00747C27:
    c.eax = c.esp + 0x8u;  // 00747C27 lea eax, [esp+0x08]
    Push(c, 0x81E760u);  // 00747C2B push 0x81E760
    Push(c, c.eax);  // 00747C30 push eax
    CallAt(c, 0x0011D890, 0x00747C36);  // 00747C31 call 0x0011D890
    c.eax = R32(c.eax);  // 00747C36 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00747C38 mov ecx, [esi]
    Push(c, c.eax);  // 00747C3A push eax
    Push(c, c.ecx);  // 00747C3B push ecx
    CallAt(c, R32(0x9221A4u), 0x00747C42);  // 00747C3C call [0x009221A4]
    c.ecx = R32(0x922030u);  // 00747C42 mov ecx, [0x00922030]
    W8(c.ecx + 0x93Du, uint8_t(0x1u));  // 00747C48 mov byte ptr [ecx+0x93D], 0x01
    c.eax = R32(0x922030u);  // 00747C4F mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 00747C54 add esp, 0x10
    if (c.eax != 0) {  // 00747C59 jz 0x00747C60
        c.esi = c.eax + 0x4u;  // 00747C5B lea esi, [eax+0x04]
        goto loc_00747C62;  // 00747C5E jmp 0x00747C62
    }
    c.esi = 0u;  // 00747C60 xor esi, esi
loc_00747C62:
    c.edx = c.esp + 0x8u;  // 00747C62 lea edx, [esp+0x08]
    Push(c, 0x81ED68u);  // 00747C66 push 0x81ED68
    Push(c, c.edx);  // 00747C6B push edx
    CallAt(c, 0x0011D890, 0x00747C71);  // 00747C6C call 0x0011D890
    c.eax = R32(c.eax);  // 00747C71 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00747C73 mov ecx, [esi]
    Push(c, c.eax);  // 00747C75 push eax
    Push(c, c.ecx);  // 00747C76 push ecx
    CallAt(c, R32(0x9221A4u), 0x00747C7D);  // 00747C77 call [0x009221A4]
    c.ecx = R32(0x922030u);  // 00747C7D mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x96Cu);  // 00747C83 mov edx, [ecx+0x96C]
    c.esp = c.esp + 0xCu;  // 00747C89 add esp, 0x0C
    c.eax = c.esp;  // 00747C8C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00747C8E mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00747C92 mov [eax], edx
    CallAt(c, 0x007478E0, 0x00747C99);  // 00747C94 call 0x007478E0
    c.eax = R32(0x922030u);  // 00747C99 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x96Cu);  // 00747C9E mov eax, [eax+0x96C]
    Push(c, 0x0u);  // 00747CA4 push 0x00
    Push(c, c.eax);  // 00747CA6 push eax
    CallAt(c, R32(0x92255Cu), 0x00747CAD);  // 00747CA7 call [0x0092255C]
    c.esp = c.esp + 0xCu;  // 00747CAD add esp, 0x0C
    Push(c, 0x81ED5Cu);  // 00747CB0 push 0x81ED5C
    c.ecx = c.esp + 0xCu;  // 00747CB5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00747CBE);  // 00747CB9 call 0x0011EB50
    Push(c, 0x0u);  // 00747CBE push 0x00
    Push(c, 0x0u);  // 00747CC0 push 0x00
    Push(c, 0x0u);  // 00747CC2 push 0x00
    c.ecx = c.esp + 0x14u;  // 00747CC4 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00747CC8 push 0xD786B4C
    Push(c, c.ecx);  // 00747CCD push ecx
    W32(c.esp + 0x4Cu, 0x3u);  // 00747CCE mov dword ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9221C4u), 0x00747CDC);  // 00747CD6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00747CDC add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00747CDF lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00747CE3 mov esi, eax
    W32(c.esp + 0x38u, c.edi);  // 00747CE5 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00747CEE);  // 00747CE9 call 0x0011D640
    c.edx = c.esp + 0x24u;  // 00747CEE lea edx, [esp+0x24]
    Push(c, c.esi);  // 00747CF2 push esi
    Push(c, c.edx);  // 00747CF3 push edx
    CallAt(c, R32(0x922B20u), 0x00747CFA);  // 00747CF4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00747CFA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00747CFC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00747CFF mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 00747D02 mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00747D06 movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00747D0C movss [esp+0x20], xmm0
    Push(c, c.ecx);  // 00747D12 push ecx
    W32(c.esp + 0x1Cu, c.edx);  // 00747D13 mov [esp+0x1C], edx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00747D17 movss xmm0, dword ptr [esp+0x1C]
    c.edx = R32(c.esp + 0x24u);  // 00747D1D mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00747D21 movss [esp+0x28], xmm0
    W32(c.esp + 0x20u, c.eax);  // 00747D27 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00747D2B movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBE8u));  // 00747D31 addss xmm0, [0x0083EBE8]
    c.eax = R32(c.esp + 0x28u);  // 00747D39 mov eax, [esp+0x28]
    c.ecx = c.esp;  // 00747D3D mov ecx, esp
    W32(c.ecx, c.edx);  // 00747D3F mov [ecx], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00747D41 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 00747D47 mov edx, [esp+0x2C]
    W32(c.ecx + 0x4u, c.eax);  // 00747D4B mov [ecx+0x04], eax
    Push(c, c.esi);  // 00747D4E push esi
    W32(c.ecx + 0x8u, c.edx);  // 00747D4F mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x00747D58);  // 00747D52 call [0x00922B24]
    c.ecx = R32(c.esp + 0x40u);  // 00747D58 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x10u;  // 00747D5C add esp, 0x10
    c.edi = Pop(c);  // 00747D5F pop edi
    W32(c.fs_base, c.ecx);  // 00747D60 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00747D67 pop esi
    c.esp = c.esp + 0x34u;  // 00747D68 add esp, 0x34
    return Ret(c);  // 00747D6B ret
}

// BroLvl_eilendorf_NebelFire (00749CD0): calls the script interface's Scr_EndOn, Scr_GetEntArray, Scr_Free, the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's Scr_RandomInt, DynArray_Resize, DynArray_Resize ("nebel_fire"), the script interface's GScr_PlaySound, DynArray_Resize ("nebelwerfer_muzzleflash"), the script interface's GScr_PlaySound, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake; in an SEH frame, its script strings released
void BroLvl_eilendorf_NebelFire(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00749CD0 push 0xFFFFFFFF
    Push(c, 0x3664A0u);  // 00749CD2 push 0x3664A0
    c.eax = R32(c.fs_base);  // 00749CD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00749CDD push eax
    W32(c.fs_base, c.esp);  // 00749CDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00749CE5 sub esp, 0x2C
    Push(c, c.ebx);  // 00749CE8 push ebx
    Push(c, c.ebp);  // 00749CE9 push ebp
    Push(c, c.esi);  // 00749CEA push esi
    Push(c, c.edi);  // 00749CEB push edi
    c.ebp = 0u;  // 00749CEC xor ebp, ebp
    W32(c.esp + 0x44u, c.ebp);  // 00749CEE mov [esp+0x44], ebp
    W32(c.esp + 0x18u, c.ebp);  // 00749CF2 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00749CF6 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00749CFA mov [esp+0x20], ebp
    c.eax = R32(0x922030u);  // 00749CFE mov eax, [0x00922030]
    ua = c.eax; ub = c.ebp;
    c.ebx = 0x1u;  // 00749D05 mov ebx, 0x01
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00749D0A mov byte ptr [esp+0x44], bl
    if (ua != ub) {  // 00749D0E jz 0x00749D15
        c.eax = c.eax + 0x4u;  // 00749D10 add eax, 0x04
        goto loc_00749D17;  // 00749D13 jmp 0x00749D17
    }
    c.eax = 0u;  // 00749D15 xor eax, eax
loc_00749D17:
    c.ecx = R32(c.esp + 0x54u);  // 00749D17 mov ecx, [esp+0x54]
    c.eax = R32(c.eax);  // 00749D1B mov eax, [eax]
    Push(c, c.ecx);  // 00749D1D push ecx
    Push(c, c.eax);  // 00749D1E push eax
    CallAt(c, R32(0x922188u), 0x00749D25);  // 00749D1F call [0x00922188]
    Push(c, c.ebp);  // 00749D25 push ebp
    c.edx = c.esp + 0x24u;  // 00749D26 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00749D2A push edx
    c.eax = 0xD786B4Cu;  // 00749D2B mov eax, 0xD786B4C
    Push(c, c.eax);  // 00749D30 push eax
    c.eax = c.esp + 0x64u;  // 00749D31 lea eax, [esp+0x64]
    Push(c, c.eax);  // 00749D35 push eax
    CallAt(c, 0x0011F5D0, 0x00749D3B);  // 00749D36 call 0x0011F5D0
    c.eax = R32(c.esp + 0x38u);  // 00749D3B mov eax, [esp+0x38]
    c.ecx = 0u;  // 00749D3F xor ecx, ecx
    c.esp = c.esp + 0x18u;  // 00749D41 add esp, 0x18
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 00749D46 setl cl
    W32(c.esp + 0x14u, c.eax);  // 00749D49 mov [esp+0x14], eax
    c.eax = c.ecx;  // 00749D4D mov eax, ecx
    if (c.eax == c.ebp) goto loc_00749D90;  // 00749D51 jz 0x00749D90
    c.eax = R32(c.esp + 0x18u);  // 00749D53 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 00749D59 mov byte ptr [esp+0x44], 0x00
    if (ua != ub) {  // 00749D5E jz 0x00749D69
        Push(c, c.eax);  // 00749D60 push eax
        CallAt(c, 0x002F5E10, 0x00749D66);  // 00749D61 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00749D66 add esp, 0x04
    }
    c.ecx = c.esp + 0x50u;  // 00749D69 lea ecx, [esp+0x50]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00749D6D mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00749D7A);  // 00749D75 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 00749D7A mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 00749D7E pop edi
    c.esi = Pop(c);  // 00749D7F pop esi
    c.ebp = Pop(c);  // 00749D80 pop ebp
    W32(c.fs_base, c.ecx);  // 00749D81 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00749D88 pop ebx
    c.esp = c.esp + 0x38u;  // 00749D89 add esp, 0x38
    return Ret(c);  // 00749D8C ret
loc_00749D90:
    Push(c, 0x41000000u);  // 00749D90 push 0x41000000
    Push(c, 0x40A00000u);  // 00749D95 push 0x40A00000
    CallAt(c, R32(0x922238u), 0x00749DA0);  // 00749D9A call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 00749DA0 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 00749DA4 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x00749DAC);  // 00749DA7 call 0x0011E4F0
    c.edx = R32(c.esp + 0x18u);  // 00749DAC mov edx, [esp+0x18]
    Push(c, c.edx);  // 00749DB0 push edx
    CallAt(c, R32(0x92222Cu), 0x00749DB7);  // 00749DB1 call [0x0092222C]
    c.esi = c.eax;  // 00749DB7 mov esi, eax
    c.eax = R32(c.esp + 0x28u);  // 00749DB9 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00749DBD add esp, 0x08
    if (c.esi >= c.eax) {  // 00749DC2 jb 0x00749DD5
        c.ecx = c.esi + 0x4u;  // 00749DC4 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00749DC7 push ecx
        c.edx = c.esi + 0x1u;  // 00749DC8 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00749DCB push edx
        c.ecx = c.esp + 0x20u;  // 00749DCC lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00749DD5);  // 00749DD0 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 00749DD5 mov eax, [esp+0x18]
    c.edi = c.esi * 4;  // 00749DD9 lea edi, [esi*4]
    c.ecx = R32(c.eax + c.edi * 1);  // 00749DE0 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00749DE3 add eax, edi
    Push(c, c.ecx);  // 00749DE5 push ecx
    CallAt(c, R32(0x922214u), 0x00749DEC);  // 00749DE6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00749DEC add esp, 0x04
    if (c.eax == 0) goto loc_00749D90;  // 00749DF1 jz 0x00749D90
    Push(c, 0x81EE60u);  // 00749DF3 push 0x81EE60
    c.ecx = c.esp + 0x58u;  // 00749DF8 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x00749E01);  // 00749DFC call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00749E05 mov byte ptr [esp+0x44], 0x02
    if (ua >= ub) {  // 00749E0A jb 0x00749E1D
        c.eax = c.esi + 0x4u;  // 00749E0C lea eax, [esi+0x04]
        Push(c, c.eax);  // 00749E0F push eax
        c.ecx = c.esi + 0x1u;  // 00749E10 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00749E13 push ecx
        c.ecx = c.esp + 0x20u;  // 00749E14 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00749E1D);  // 00749E18 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x18u);  // 00749E1D mov edx, [esp+0x18]
    Push(c, c.ebp);  // 00749E21 push ebp
    Push(c, c.ebp);  // 00749E22 push ebp
    c.eax = c.edi + c.edx * 1;  // 00749E23 lea eax, [edi+edx*1]
    c.eax = R32(c.eax);  // 00749E26 mov eax, [eax]
    Push(c, c.ebp);  // 00749E28 push ebp
    c.ecx = c.esp + 0x60u;  // 00749E29 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00749E2D push ecx
    Push(c, c.eax);  // 00749E2E push eax
    CallAt(c, R32(0x9221DCu), 0x00749E35);  // 00749E2F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00749E35 add esp, 0x14
    c.ecx = c.esp + 0x54u;  // 00749E38 lea ecx, [esp+0x54]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00749E3C mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00749E45);  // 00749E40 call 0x0011D640
    Push(c, 0x81EE48u);  // 00749E45 push 0x81EE48
    c.ecx = c.esp + 0x14u;  // 00749E4A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00749E53);  // 00749E4E call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 00749E57 mov byte ptr [esp+0x44], 0x03
    if (ua >= ub) {  // 00749E5C jb 0x00749E6F
        c.eax = c.esi + 0x4u;  // 00749E5E lea eax, [esi+0x04]
        Push(c, c.eax);  // 00749E61 push eax
        c.ecx = c.esi + 0x1u;  // 00749E62 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00749E65 push ecx
        c.ecx = c.esp + 0x20u;  // 00749E66 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00749E6F);  // 00749E6A call 0x00015A90
    }
    c.edx = R32(c.esp + 0x18u);  // 00749E6F mov edx, [esp+0x18]
    Push(c, c.ebp);  // 00749E73 push ebp
    Push(c, c.ebp);  // 00749E74 push ebp
    c.eax = c.edi + c.edx * 1;  // 00749E75 lea eax, [edi+edx*1]
    c.eax = R32(c.eax);  // 00749E78 mov eax, [eax]
    Push(c, 0xBD1FE198u);  // 00749E7A push 0xBD1FE198
    c.ecx = c.esp + 0x1Cu;  // 00749E7F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00749E83 push ecx
    Push(c, c.eax);  // 00749E84 push eax
    CallAt(c, R32(0x9221DCu), 0x00749E8B);  // 00749E85 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00749E8B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00749E8E lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00749E92 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00749E9B);  // 00749E96 call 0x0011D640
    if (c.esi < R32(c.esp + 0x20u)) {  // 00749E9F jnb 0x00749EAA
        c.edx = R32(c.esp + 0x18u);  // 00749EA1 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 00749EA5 lea eax, [edi+edx*1]
        goto loc_00749EC0;  // 00749EA8 jmp 0x00749EC0
    }
    c.eax = c.esi + 0x4u;  // 00749EAA lea eax, [esi+0x04]
    Push(c, c.eax);  // 00749EAD push eax
    c.esi = c.esi + 1u;  // 00749EAE inc esi
    Push(c, c.esi);  // 00749EAF push esi
    c.ecx = c.esp + 0x20u;  // 00749EB0 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00749EB9);  // 00749EB4 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 00749EB9 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 00749EBD lea eax, [edi+ecx*1]
loc_00749EC0:
    c.edx = R32(c.eax);  // 00749EC0 mov edx, [eax]
    Push(c, c.edx);  // 00749EC2 push edx
    c.eax = c.esp + 0x34u;  // 00749EC3 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00749EC7 push eax
    CallAt(c, R32(0x922B20u), 0x00749ECE);  // 00749EC8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00749ECE mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00749ED0 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00749ED4 mov edx, [eax+0x04]
    Push(c, 0x44800000u);  // 00749ED7 push 0x44800000
    c.ecx = c.esp + 0x30u;  // 00749EDC lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00749EE0 push ecx
    W32(c.esp + 0x38u, c.edx);  // 00749EE1 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00749EE5 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 00749EE8 push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 00749EED push 0x3ECCCCCD
    W32(c.esp + 0x44u, c.eax);  // 00749EF2 mov [esp+0x44], eax
    CallAt(c, R32(0x922444u), 0x00749EFC);  // 00749EF6 call [0x00922444]
    c.esp = c.esp + 0x18u;  // 00749EFC add esp, 0x18
    goto loc_00749D90;  // 00749EFF jmp 0x00749D90
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00744E8D) { decomp::BroLvl_eiledorf_ForceSpawn_Wait_Lt_Hubert(ctx); }
DECOMP_FUNC(00747B00) { decomp::BroLvl_eilendorf_Flakvierling1Bomb(ctx); }
DECOMP_FUNC(00749CD0) { decomp::BroLvl_eilendorf_NebelFire(ctx); }
