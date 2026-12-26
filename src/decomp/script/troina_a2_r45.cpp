// script / TROINA mission section, agent 2 round 45: troina level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_troina_Event3NestAllies (0067A940): calls ScrWait_NotifyName ("kelly_show_player"), Scr_GetEntArray ("event3_nest_allies"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetGroupname ("flank_allies"), DynArray_Resize, ScrCall_ScrEnt_GetTargetname, the script interface's ScrEnt_SetTargetname ("_guy"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_d4, the script interface's ScrActor_SetInt_1308, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetEntArray ("event3_nest_allies_dead"), the script interface's GScr_ForceSpawn, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_GetEntArray ("event3_allyway_axis"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize, ScrCall_ScrEnt_GetTargetname, the script interface's ScrEnt_SetTargetname ("_guy"), the script interface's ScrEnt_SetGroupname ("event3_alley_axis"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_WaitTill, Scr_GetEntArray ("event3_alley_axis"), DynArray_Resize, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, Scr_GetEntArray ("flank_allies"), DynArray_Resize, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, Scr_GetEntArray ("event3_downstairs_axis"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event3_dowstairs_german"), the script interface's ScrEnt_SetGroupname ("event3_dowstairs_axis"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, Scr_Wait, the script interface's GScr_GetEntArray ("event3_nest_ally_c_guy"), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, the script interface's Ent_PlaySoundWithNotify ("denley_flesh") (2 times), the script interface's GScr_PlaySound ("Script_KAR98_Fire"), the script interface's GScr_PlaySound ("Script_KAR98_Ring"), the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_WaitFrames, the script interface's GScr_Delete, Scr_WaitTill, Scr_Wait, the script interface's GScr_GetEntArray ("event3_nest_ally_b_guy"), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, the script interface's Ent_PlaySoundWithNotify ("denley_flesh") (2 times), the script interface's GScr_PlaySound ("Script_KAR98_Fire"), the script interface's GScr_PlaySound ("Script_KAR98_Ring"), the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_WaitFrames, the script interface's GScr_Delete, BroLvl_troina_WaitLoop_67A560 ("event3_alley_dead", "event3_alley_axis"), the script interface's Scr_QueueNotify, BroLvl_troina_WaitLoop_67A560 ("event3_downstairs_dead", "event3_dowstairs_axis"), the script interface's Scr_QueueNotify, Scr_WaitTill, Scr_GetEntArray ("flank_allies"), DynArray_Resize, the script interface's GScr_Delete, Scr_Free (3 times) (notify hashes 0xFFFFFFFF, 0x42000000, 0x3EB33333, 0x3DCCCCCD, 0x2D36ED4E, 0x3ECCCCCD, 0x41800000, 0x3EE66666, 0x3F000000, 0xEE9E5B0B); sets to 1 the bytes +0x941, +0x940, +0x74 of an object it holds (the level object for a notify); threads of BroScr_MagicBulletShield; in an SEH frame, its script strings released
void BroLvl_troina_Event3NestAllies(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0067A940 push 0xFFFFFFFF
    Push(c, 0x35A4D9u);  // 0067A942 push 0x35A4D9
    c.eax = R32(c.fs_base);  // 0067A947 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067A94D push eax
    W32(c.fs_base, c.esp);  // 0067A94E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 0067A955 sub esp, 0x5C
    Push(c, c.ebx);  // 0067A958 push ebx
    Push(c, c.ebp);  // 0067A959 push ebp
    c.ebp = 0u;  // 0067A95A xor ebp, ebp
    Push(c, c.esi);  // 0067A95C push esi
    Push(c, c.edi);  // 0067A95D push edi
    W32(c.esp + 0x30u, c.ebp);  // 0067A95E mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 0067A962 mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 0067A966 mov [esp+0x38], ebp
    W32(c.esp + 0x74u, c.ebp);  // 0067A96A mov [esp+0x74], ebp
    W32(c.esp + 0x24u, c.ebp);  // 0067A96E mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 0067A972 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0067A976 mov [esp+0x2C], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 0067A97A mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 0067A97E mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 0067A982 mov [esp+0x44], ebp
    W32(c.esp + 0x60u, c.ebp);  // 0067A986 mov [esp+0x60], ebp
    W32(c.esp + 0x64u, c.ebp);  // 0067A98A mov [esp+0x64], ebp
    W32(c.esp + 0x68u, c.ebp);  // 0067A98E mov [esp+0x68], ebp
    c.ecx = R32(0x921F4Cu);  // 0067A992 mov ecx, [0x00921F4C]
    ua = c.ecx; ub = c.ebp;
    SetLow8(c.ebx, 0x3u);  // 0067A99A mov bl, 0x03
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067A99C mov byte ptr [esp+0x74], bl
    if (ua != ub) {  // 0067A9A0 jz 0x0067A9A7
        c.ecx = c.ecx + 0x4u;  // 0067A9A2 add ecx, 0x04
        goto loc_0067A9A9;  // 0067A9A5 jmp 0x0067A9A9
    }
    c.ecx = 0u;  // 0067A9A7 xor ecx, ecx
loc_0067A9A9:
    Push(c, 0x813DF8u);  // 0067A9A9 push 0x813DF8
    Push(c, c.ecx);  // 0067A9AE push ecx
    c.ecx = R32(c.ecx);  // 0067A9AF mov ecx, [ecx]
    c.eax = c.esp;  // 0067A9B1 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0067A9B3 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0067A9B7 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0067A9BE);  // 0067A9B9 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0067A9BE add esp, 0x08
    Push(c, 0x814BE8u);  // 0067A9C1 push 0x814BE8
    c.ecx = c.esp + 0x14u;  // 0067A9C6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067A9CF);  // 0067A9CA call 0x0011EB50
    Push(c, c.ebp);  // 0067A9CF push ebp
    c.edx = c.esp + 0x34u;  // 0067A9D0 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0067A9D4 push edx
    c.eax = 0x2D36ED4Eu;  // 0067A9D5 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067A9DA push eax
    c.eax = c.esp + 0x1Cu;  // 0067A9DB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0067A9DF push eax
    W8(c.esp + 0x84u, uint8_t(0x4u));  // 0067A9E0 mov byte ptr [esp+0x84], 0x04
    CallAt(c, 0x0011F5D0, 0x0067A9ED);  // 0067A9E8 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067A9ED add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0067A9F0 lea ecx, [esp+0x10]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067A9F4 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067A9FD);  // 0067A9F8 call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 0067A9FD mov eax, [esp+0x38]
    c.ecx = 0u;  // 0067AA01 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0067AA05 setnle cl
    if (c.ecx == c.ebp) goto loc_0067ABB4;  // 0067AA0A jz 0x0067ABB4
    c.esi = 0u;  // 0067AA10 xor esi, esi
    W32(c.esp + 0x10u, c.esi);  // 0067AA12 mov [esp+0x10], esi
    c.edi = 0x1u;  // 0067AA16 mov edi, 0x01
    goto loc_0067AA21;  // 0067AA1B jmp 0x0067AA21
loc_0067AA1D:
    c.esi = R32(c.esp + 0x10u);  // 0067AA1D mov esi, [esp+0x10]
loc_0067AA21:
    c.ebp = c.edi - 0x1u;  // 0067AA21 lea ebp, [edi-0x01]
    if (c.ebp < c.eax) {  // 0067AA26 jnb 0x0067AA31
        c.ecx = R32(c.esp + 0x30u);  // 0067AA28 mov ecx, [esp+0x30]
        c.eax = c.esi + c.ecx * 1;  // 0067AA2C lea eax, [esi+ecx*1]
        goto loc_0067AA45;  // 0067AA2F jmp 0x0067AA45
    }
    c.edx = c.edi + 0x3u;  // 0067AA31 lea edx, [edi+0x03]
    Push(c, c.edx);  // 0067AA34 push edx
    Push(c, c.edi);  // 0067AA35 push edi
    c.ecx = c.esp + 0x38u;  // 0067AA36 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0067AA3F);  // 0067AA3A call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 0067AA3F mov eax, [esp+0x30]
    c.eax = c.eax + c.esi;  // 0067AA43 add eax, esi
loc_0067AA45:
    c.eax = R32(c.eax);  // 0067AA45 mov eax, [eax]
    Push(c, 0x0u);  // 0067AA47 push 0x00
    Push(c, c.eax);  // 0067AA49 push eax
    CallAt(c, R32(0x922520u), 0x0067AA50);  // 0067AA4A call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0067AA50 add esp, 0x08
    Push(c, 0x814BD8u);  // 0067AA53 push 0x814BD8
    c.ecx = c.esp + 0x18u;  // 0067AA58 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0067AA5C mov esi, eax
    CallAt(c, 0x0011EB50, 0x0067AA63);  // 0067AA5E call 0x0011EB50
    Push(c, c.ecx);  // 0067AA63 push ecx
    c.edx = c.esp + 0x18u;  // 0067AA64 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0067AA68 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067AA6A mov [esp+0x24], esp
    Push(c, c.edx);  // 0067AA6E push edx
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 0067AA6F mov byte ptr [esp+0x7C], 0x05
    CallAt(c, 0x0011D5E0, 0x0067AA79);  // 0067AA74 call 0x0011D5E0
    Push(c, c.esi);  // 0067AA79 push esi
    CallAt(c, R32(0x922C1Cu), 0x0067AA80);  // 0067AA7A call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0067AA80 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0067AA83 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067AA87 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067AA90);  // 0067AA8B call 0x0011D640
    if (c.ebp >= R32(c.esp + 0x38u)) {  // 0067AA94 jb 0x0067AAA4
        c.edx = c.edi + 0x3u;  // 0067AA96 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0067AA99 push edx
        Push(c, c.edi);  // 0067AA9A push edi
        c.ecx = c.esp + 0x38u;  // 0067AA9B lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x0067AAA4);  // 0067AA9F call 0x00015A90
    }
    c.eax = R32(c.esp + 0x30u);  // 0067AAA4 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x10u);  // 0067AAA8 mov ecx, [esp+0x10]
    c.edx = c.esp + 0x1Cu;  // 0067AAAC lea edx, [esp+0x1C]
    c.ecx = c.ecx + c.eax;  // 0067AAB0 add ecx, eax
    Push(c, c.edx);  // 0067AAB2 push edx
    CallAt(c, 0x00119EF0, 0x0067AAB8);  // 0067AAB3 call 0x00119EF0
    Push(c, 0x7FCFE4u);  // 0067AAB8 push 0x7FCFE4
    Push(c, c.eax);  // 0067AABD push eax
    c.eax = c.esp + 0x20u;  // 0067AABE lea eax, [esp+0x20]
    Push(c, c.eax);  // 0067AAC2 push eax
    W8(c.esp + 0x80u, uint8_t(0x6u));  // 0067AAC3 mov byte ptr [esp+0x80], 0x06
    CallAt(c, 0x0011EEC0, 0x0067AAD0);  // 0067AACB call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 0067AAD0 add esp, 0x08
    c.ecx = c.esp;  // 0067AAD3 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067AAD5 mov [esp+0x24], esp
    Push(c, c.eax);  // 0067AAD9 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 0067AADA mov byte ptr [esp+0x7C], 0x07
    CallAt(c, 0x0011D5E0, 0x0067AAE4);  // 0067AADF call 0x0011D5E0
    Push(c, c.esi);  // 0067AAE4 push esi
    CallAt(c, R32(0x922B54u), 0x0067AAEB);  // 0067AAE5 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0067AAEB add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0067AAEE lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x6u));  // 0067AAF2 mov byte ptr [esp+0x74], 0x06
    CallAt(c, 0x0011D640, 0x0067AAFC);  // 0067AAF7 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0067AAFC lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067AB00 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067AB09);  // 0067AB04 call 0x0011D640
    Push(c, 0x42000000u);  // 0067AB09 push 0x42000000
    Push(c, c.esi);  // 0067AB0E push esi
    CallAt(c, R32(0x922DF4u), 0x0067AB15);  // 0067AB0F call [0x00922DF4]
    Push(c, 0x3EB33333u);  // 0067AB15 push 0x3EB33333
    Push(c, c.esi);  // 0067AB1A push esi
    CallAt(c, R32(0x922C5Cu), 0x0067AB21);  // 0067AB1B call [0x00922C5C]
    Push(c, 0x0u);  // 0067AB21 push 0x00
    Push(c, c.esi);  // 0067AB23 push esi
    CallAt(c, R32(0x922D24u), 0x0067AB2A);  // 0067AB24 call [0x00922D24]
    Push(c, 0x1Cu);  // 0067AB2A push 0x1C
    CallAt(c, R32(0x922928u), 0x0067AB32);  // 0067AB2C call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0067AB32 add esp, 0x1C
    if (c.eax != 0) {  // 0067AB37 jz 0x0067AB6F
        W32(c.eax, 0x7F49F8u);  // 0067AB39 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0067AB3F mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 0067AB46 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 0067AB49 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 0067AB4F mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 0067AB52 mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 0067AB58 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 0067AB5B mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 0067AB61 mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 0067AB64 mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 0067AB6A mov [eax+0x18], edx
        goto loc_0067AB71;  // 0067AB6D jmp 0x0067AB71
    }
    c.eax = 0u;  // 0067AB6F xor eax, eax
loc_0067AB71:
    Push(c, 0x0u);  // 0067AB71 push 0x00
    Push(c, c.eax);  // 0067AB73 push eax
    Push(c, c.esi);  // 0067AB74 push esi
    Push(c, 0x0u);  // 0067AB75 push 0x00
    Push(c, 0x0u);  // 0067AB77 push 0x00
    Push(c, 0x0u);  // 0067AB79 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067AB81);  // 0067AB7B call [0x0092216C]
    Push(c, 0x3DCCCCCDu);  // 0067AB81 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0067AB8B);  // 0067AB86 call 0x0011E4F0
    c.ebp = R32(c.esp + 0x2Cu);  // 0067AB8B mov ebp, [esp+0x2C]
    c.eax = R32(c.esp + 0x54u);  // 0067AB8F mov eax, [esp+0x54]
    c.esp = c.esp + 0x1Cu;  // 0067AB93 add esp, 0x1C
    c.edi = c.edi + 1u;  // 0067AB96 inc edi
    c.edx = 0u;  // 0067AB97 xor edx, edx
    c.ebp = c.ebp + 0x4u;  // 0067AB99 add ebp, 0x04
    c.ecx = c.edi - 0x1u;  // 0067AB9C lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0067ABA1 setl dl
    W32(c.esp + 0x10u, c.ebp);  // 0067ABA4 mov [esp+0x10], ebp
    c.ecx = c.edx;  // 0067ABA8 mov ecx, edx
    if (c.ecx != 0) goto loc_0067AA1D;  // 0067ABAC jnz 0x0067AA1D
    c.ebp = 0u;  // 0067ABB2 xor ebp, ebp
loc_0067ABB4:
    Push(c, 0x814BC0u);  // 0067ABB4 push 0x814BC0
    c.ecx = c.esp + 0x18u;  // 0067ABB9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067ABC2);  // 0067ABBD call 0x0011EB50
    Push(c, c.ebp);  // 0067ABC2 push ebp
    Push(c, c.ebp);  // 0067ABC3 push ebp
    Push(c, c.ebp);  // 0067ABC4 push ebp
    c.eax = c.esp + 0x20u;  // 0067ABC5 lea eax, [esp+0x20]
    Push(c, 0x2D36ED4Eu);  // 0067ABC9 push 0x2D36ED4E
    Push(c, c.eax);  // 0067ABCE push eax
    W8(c.esp + 0x88u, uint8_t(0x8u));  // 0067ABCF mov byte ptr [esp+0x88], 0x08
    CallAt(c, R32(0x9221C4u), 0x0067ABDD);  // 0067ABD7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0067ABDD add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0067ABE0 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0067ABE4 mov esi, eax
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067ABE6 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067ABEF);  // 0067ABEA call 0x0011D640
    Push(c, c.ebp);  // 0067ABEF push ebp
    Push(c, c.esi);  // 0067ABF0 push esi
    CallAt(c, R32(0x922520u), 0x0067ABF7);  // 0067ABF1 call [0x00922520]
    c.xmm[0] = X86Xmm{};  // 0067ABF7 xorps xmm0, xmm0
    c.esi = c.eax;  // 0067ABFA mov esi, eax
    Push(c, c.esi);  // 0067ABFC push esi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0067ABFD movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0067AC03 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0067AC09 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922B90u), 0x0067AC15);  // 0067AC0F call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 0067AC15 add eax, 0x64
    W32(c.esp + 0x28u, c.eax);  // 0067AC18 mov [esp+0x28], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0067AC1C fild [esp+0x28]
    c.ecx = c.esp + 0x54u;  // 0067AC20 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0067AC24 push ecx
    FstpF(c, c.esp + 0x2Cu);  // 0067AC25 fstp [esp+0x2C]
    c.edx = R32(c.esp + 0x2Cu);  // 0067AC29 mov edx, [esp+0x2C]
    Push(c, c.edx);  // 0067AC2D push edx
    Push(c, c.esi);  // 0067AC2E push esi
    CallAt(c, R32(0x922558u), 0x0067AC35);  // 0067AC2F call [0x00922558]
    c.esp = c.esp + 0x18u;  // 0067AC35 add esp, 0x18
    Push(c, 0x814BACu);  // 0067AC38 push 0x814BAC
    c.ecx = c.esp + 0x18u;  // 0067AC3D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067AC46);  // 0067AC41 call 0x0011EB50
    Push(c, c.ebp);  // 0067AC46 push ebp
    c.ecx = c.esp + 0x28u;  // 0067AC47 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0067AC4B push ecx
    c.eax = 0x2D36ED4Eu;  // 0067AC4C mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067AC51 push eax
    c.edx = c.esp + 0x20u;  // 0067AC52 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0067AC56 push edx
    W8(c.esp + 0x84u, uint8_t(0x9u));  // 0067AC57 mov byte ptr [esp+0x84], 0x09
    CallAt(c, 0x0011F5D0, 0x0067AC64);  // 0067AC5F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067AC64 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067AC67 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067AC6B mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067AC74);  // 0067AC6F call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 0067AC74 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0067AC78 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0067AC7C setnle al
    if (c.eax == c.ebp) goto loc_0067AE26;  // 0067AC81 jz 0x0067AE26
    c.edi = 0x1u;  // 0067AC87 mov edi, 0x01
    c.esp = c.esp;  // 0067AC8C lea esp, [esp]
loc_0067AC90:
    c.eax = c.edi - 0x1u;  // 0067AC90 lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 0067AC95 jnb 0x0067AC9F
        c.eax = R32(c.esp + 0x24u);  // 0067AC97 mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 0067AC9B add eax, ebp
        goto loc_0067ACB4;  // 0067AC9D jmp 0x0067ACB4
    }
    c.ecx = c.edi + 0x3u;  // 0067AC9F lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0067ACA2 push ecx
    Push(c, c.edi);  // 0067ACA3 push edi
    c.ecx = c.esp + 0x2Cu;  // 0067ACA4 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0067ACAD);  // 0067ACA8 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0067ACAD mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 0067ACB1 lea eax, [edx+ebp*1]
loc_0067ACB4:
    c.eax = R32(c.eax);  // 0067ACB4 mov eax, [eax]
    Push(c, 0x0u);  // 0067ACB6 push 0x00
    Push(c, c.eax);  // 0067ACB8 push eax
    CallAt(c, R32(0x922520u), 0x0067ACBF);  // 0067ACB9 call [0x00922520]
    c.ecx = R32(c.esp + 0x34u);  // 0067ACBF mov ecx, [esp+0x34]
    c.esi = c.eax;  // 0067ACC3 mov esi, eax
    c.eax = c.edi - 0x1u;  // 0067ACC5 lea eax, [edi-0x01]
    c.esp = c.esp + 0x8u;  // 0067ACC8 add esp, 0x08
    if (c.eax < c.ecx) {  // 0067ACCD jnb 0x0067ACD8
        c.eax = R32(c.esp + 0x24u);  // 0067ACCF mov eax, [esp+0x24]
        c.ecx = c.eax + c.ebp * 1;  // 0067ACD3 lea ecx, [eax+ebp*1]
        goto loc_0067ACED;  // 0067ACD6 jmp 0x0067ACED
    }
    c.ecx = c.edi + 0x3u;  // 0067ACD8 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0067ACDB push ecx
    Push(c, c.edi);  // 0067ACDC push edi
    c.ecx = c.esp + 0x2Cu;  // 0067ACDD lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0067ACE6);  // 0067ACE1 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0067ACE6 mov edx, [esp+0x24]
    c.ecx = c.edx + c.ebp * 1;  // 0067ACEA lea ecx, [edx+ebp*1]
loc_0067ACED:
    c.eax = c.esp + 0x18u;  // 0067ACED lea eax, [esp+0x18]
    Push(c, c.eax);  // 0067ACF1 push eax
    CallAt(c, 0x00119EF0, 0x0067ACF7);  // 0067ACF2 call 0x00119EF0
    Push(c, 0x7FCFE4u);  // 0067ACF7 push 0x7FCFE4
    Push(c, c.eax);  // 0067ACFC push eax
    c.ecx = c.esp + 0x24u;  // 0067ACFD lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0067AD01 push ecx
    W8(c.esp + 0x80u, uint8_t(0xAu));  // 0067AD02 mov byte ptr [esp+0x80], 0x0A
    CallAt(c, 0x0011EEC0, 0x0067AD0F);  // 0067AD0A call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 0067AD0F add esp, 0x08
    c.ecx = c.esp;  // 0067AD12 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067AD14 mov [esp+0x24], esp
    Push(c, c.eax);  // 0067AD18 push eax
    W8(c.esp + 0x7Cu, uint8_t(0xBu));  // 0067AD19 mov byte ptr [esp+0x7C], 0x0B
    CallAt(c, 0x0011D5E0, 0x0067AD23);  // 0067AD1E call 0x0011D5E0
    Push(c, c.esi);  // 0067AD23 push esi
    CallAt(c, R32(0x922B54u), 0x0067AD2A);  // 0067AD24 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0067AD2A add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0067AD2D lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0xAu));  // 0067AD31 mov byte ptr [esp+0x74], 0x0A
    CallAt(c, 0x0011D640, 0x0067AD3B);  // 0067AD36 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0067AD3B lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067AD3F mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067AD48);  // 0067AD43 call 0x0011D640
    Push(c, 0x814B98u);  // 0067AD48 push 0x814B98
    c.ecx = c.esp + 0x18u;  // 0067AD4D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067AD56);  // 0067AD51 call 0x0011EB50
    Push(c, c.ecx);  // 0067AD56 push ecx
    c.edx = c.esp + 0x18u;  // 0067AD57 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0067AD5B mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067AD5D mov [esp+0x24], esp
    Push(c, c.edx);  // 0067AD61 push edx
    W8(c.esp + 0x7Cu, uint8_t(0xCu));  // 0067AD62 mov byte ptr [esp+0x7C], 0x0C
    CallAt(c, 0x0011D5E0, 0x0067AD6C);  // 0067AD67 call 0x0011D5E0
    Push(c, c.esi);  // 0067AD6C push esi
    CallAt(c, R32(0x922C1Cu), 0x0067AD73);  // 0067AD6D call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0067AD73 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0067AD76 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067AD7A mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067AD83);  // 0067AD7E call 0x0011D640
    Push(c, 0x42000000u);  // 0067AD83 push 0x42000000
    Push(c, c.esi);  // 0067AD88 push esi
    CallAt(c, R32(0x922DF4u), 0x0067AD8F);  // 0067AD89 call [0x00922DF4]
    Push(c, 0x0u);  // 0067AD8F push 0x00
    Push(c, c.esi);  // 0067AD91 push esi
    CallAt(c, R32(0x922D24u), 0x0067AD98);  // 0067AD92 call [0x00922D24]
    Push(c, 0x3ECCCCCDu);  // 0067AD98 push 0x3ECCCCCD
    Push(c, c.esi);  // 0067AD9D push esi
    CallAt(c, R32(0x922C5Cu), 0x0067ADA4);  // 0067AD9E call [0x00922C5C]
    Push(c, 0x1Cu);  // 0067ADA4 push 0x1C
    CallAt(c, R32(0x922928u), 0x0067ADAC);  // 0067ADA6 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0067ADAC add esp, 0x1C
    if (c.eax != 0) {  // 0067ADB1 jz 0x0067ADE9
        W32(c.eax, 0x7F49F8u);  // 0067ADB3 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0067ADB9 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 0067ADC0 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 0067ADC3 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 0067ADC9 mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 0067ADCC mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 0067ADD2 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 0067ADD5 mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 0067ADDB mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 0067ADDE mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 0067ADE4 mov [eax+0x18], edx
        goto loc_0067ADEB;  // 0067ADE7 jmp 0x0067ADEB
    }
    c.eax = 0u;  // 0067ADE9 xor eax, eax
loc_0067ADEB:
    Push(c, 0x0u);  // 0067ADEB push 0x00
    Push(c, c.eax);  // 0067ADED push eax
    Push(c, c.esi);  // 0067ADEE push esi
    Push(c, 0x0u);  // 0067ADEF push 0x00
    Push(c, 0x0u);  // 0067ADF1 push 0x00
    Push(c, 0x0u);  // 0067ADF3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067ADFB);  // 0067ADF5 call [0x0092216C]
    Push(c, 0x3DCCCCCDu);  // 0067ADFB push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0067AE05);  // 0067AE00 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x48u);  // 0067AE05 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x1Cu;  // 0067AE09 add esp, 0x1C
    c.edi = c.edi + 1u;  // 0067AE0C inc edi
    c.edx = 0u;  // 0067AE0D xor edx, edx
    c.eax = c.edi - 0x1u;  // 0067AE0F lea eax, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0067AE12 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0067AE17 setl dl
    c.eax = c.edx;  // 0067AE1A mov eax, edx
    if (c.eax != 0) goto loc_0067AC90;  // 0067AE1E jnz 0x0067AC90
    c.ebp = 0u;  // 0067AE24 xor ebp, ebp
loc_0067AE26:
    c.ecx = R32(0x921F4Cu);  // 0067AE26 mov ecx, [0x00921F4C]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x910u)));  // 0067AE2C mov al, byte ptr [ecx+0x910]
    if ((c.eax & 0xFF) == 0) {  // 0067AE34 jnz 0x0067AE50
        c.eax = 0xE245CED7u;  // 0067AE36 mov eax, 0xE245CED7
        Push(c, c.eax);  // 0067AE3B push eax
        Push(c, c.ecx);  // 0067AE3C push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0067AE3D mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 0067AE40 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0067AE42 mov [esp+0x28], esp
        W32(c.eax, c.ecx);  // 0067AE46 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0067AE4D);  // 0067AE48 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0067AE4D add esp, 0x08
    }
    Push(c, 0x814B98u);  // 0067AE50 push 0x814B98
    c.ecx = c.esp + 0x18u;  // 0067AE55 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067AE5E);  // 0067AE59 call 0x0011EB50
    Push(c, c.ebp);  // 0067AE5E push ebp
    c.edx = c.esp + 0x40u;  // 0067AE5F lea edx, [esp+0x40]
    Push(c, c.edx);  // 0067AE63 push edx
    c.eax = 0x2D36ED4Eu;  // 0067AE64 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067AE69 push eax
    c.eax = c.esp + 0x20u;  // 0067AE6A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0067AE6E push eax
    W8(c.esp + 0x84u, uint8_t(0xDu));  // 0067AE6F mov byte ptr [esp+0x84], 0x0D
    CallAt(c, 0x0011F5D0, 0x0067AE7C);  // 0067AE77 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067AE7C add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067AE7F lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067AE83 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067AE8C);  // 0067AE87 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 0067AE8C mov ecx, [esp+0x44]
    c.eax = 0u;  // 0067AE90 xor eax, eax
    c.esi = 0u;  // 0067AE92 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0067AE96 setnle al
    if (c.eax == c.ebp) goto loc_0067AEF3;  // 0067AE9B jz 0x0067AEF3
    c.ecx = c.ecx;  // 0067AE9D lea ecx, [ecx]
loc_0067AEA0:
    if (c.esi < c.ecx) {  // 0067AEA2 jnb 0x0067AEAD
        c.ecx = R32(c.esp + 0x3Cu);  // 0067AEA4 mov ecx, [esp+0x3C]
        c.edi = c.ecx + c.esi * 4;  // 0067AEA8 lea edi, [ecx+esi*4]
        goto loc_0067AEC5;  // 0067AEAB jmp 0x0067AEC5
    }
    c.eax = c.esi + 0x1u;  // 0067AEAD lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0067AEB0 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0067AEB3 push edx
    Push(c, c.eax);  // 0067AEB4 push eax
    c.ecx = c.esp + 0x44u;  // 0067AEB5 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x0067AEBE);  // 0067AEB9 call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 0067AEBE mov eax, [esp+0x3C]
    c.edi = c.eax + c.esi * 4;  // 0067AEC2 lea edi, [eax+esi*4]
loc_0067AEC5:
    c.ecx = c.esp + 0x20u;  // 0067AEC5 lea ecx, [esp+0x20]
    Push(c, 0x7F64F4u);  // 0067AEC9 push 0x7F64F4
    Push(c, c.ecx);  // 0067AECE push ecx
    CallAt(c, 0x0011D890, 0x0067AED4);  // 0067AECF call 0x0011D890
    c.eax = R32(c.eax);  // 0067AED4 mov eax, [eax]
    c.ecx = R32(c.edi);  // 0067AED6 mov ecx, [edi]
    Push(c, c.eax);  // 0067AED8 push eax
    Push(c, c.ecx);  // 0067AED9 push ecx
    CallAt(c, R32(0x9221A4u), 0x0067AEE0);  // 0067AEDA call [0x009221A4]
    c.ecx = R32(c.esp + 0x54u);  // 0067AEE0 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x10u;  // 0067AEE4 add esp, 0x10
    c.esi = c.esi + 1u;  // 0067AEE7 inc esi
    c.eax = 0u;  // 0067AEE8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0067AEEC setl al
    if (c.eax != c.ebp) goto loc_0067AEA0;  // 0067AEF1 jnz 0x0067AEA0
loc_0067AEF3:
    Push(c, 0x814BD8u);  // 0067AEF3 push 0x814BD8
    c.ecx = c.esp + 0x18u;  // 0067AEF8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067AF01);  // 0067AEFC call 0x0011EB50
    Push(c, c.ebp);  // 0067AF01 push ebp
    c.edx = c.esp + 0x40u;  // 0067AF02 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0067AF06 push edx
    c.eax = 0x2D36ED4Eu;  // 0067AF07 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067AF0C push eax
    c.eax = c.esp + 0x20u;  // 0067AF0D lea eax, [esp+0x20]
    Push(c, c.eax);  // 0067AF11 push eax
    W8(c.esp + 0x84u, uint8_t(0xEu));  // 0067AF12 mov byte ptr [esp+0x84], 0x0E
    CallAt(c, 0x0011F5D0, 0x0067AF1F);  // 0067AF1A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067AF1F add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067AF22 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067AF26 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067AF2F);  // 0067AF2A call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 0067AF2F mov ecx, [esp+0x44]
    c.eax = 0u;  // 0067AF33 xor eax, eax
    c.esi = 0u;  // 0067AF35 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0067AF39 setnle al
    if (c.eax == c.ebp) goto loc_0067AF93;  // 0067AF3E jz 0x0067AF93
loc_0067AF40:
    if (c.esi < c.ecx) {  // 0067AF42 jnb 0x0067AF4D
        c.ecx = R32(c.esp + 0x3Cu);  // 0067AF44 mov ecx, [esp+0x3C]
        c.edi = c.ecx + c.esi * 4;  // 0067AF48 lea edi, [ecx+esi*4]
        goto loc_0067AF65;  // 0067AF4B jmp 0x0067AF65
    }
    c.eax = c.esi + 0x1u;  // 0067AF4D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0067AF50 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0067AF53 push edx
    Push(c, c.eax);  // 0067AF54 push eax
    c.ecx = c.esp + 0x44u;  // 0067AF55 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x0067AF5E);  // 0067AF59 call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 0067AF5E mov eax, [esp+0x3C]
    c.edi = c.eax + c.esi * 4;  // 0067AF62 lea edi, [eax+esi*4]
loc_0067AF65:
    c.ecx = c.esp + 0x20u;  // 0067AF65 lea ecx, [esp+0x20]
    Push(c, 0x7F64F4u);  // 0067AF69 push 0x7F64F4
    Push(c, c.ecx);  // 0067AF6E push ecx
    CallAt(c, 0x0011D890, 0x0067AF74);  // 0067AF6F call 0x0011D890
    c.eax = R32(c.eax);  // 0067AF74 mov eax, [eax]
    c.ecx = R32(c.edi);  // 0067AF76 mov ecx, [edi]
    Push(c, c.eax);  // 0067AF78 push eax
    Push(c, c.ecx);  // 0067AF79 push ecx
    CallAt(c, R32(0x9221A4u), 0x0067AF80);  // 0067AF7A call [0x009221A4]
    c.ecx = R32(c.esp + 0x54u);  // 0067AF80 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x10u;  // 0067AF84 add esp, 0x10
    c.esi = c.esi + 1u;  // 0067AF87 inc esi
    c.eax = 0u;  // 0067AF88 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0067AF8C setl al
    if (c.eax != c.ebp) goto loc_0067AF40;  // 0067AF91 jnz 0x0067AF40
loc_0067AF93:
    Push(c, 0x814B80u);  // 0067AF93 push 0x814B80
    c.ecx = c.esp + 0x18u;  // 0067AF98 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067AFA1);  // 0067AF9C call 0x0011EB50
    Push(c, c.ebp);  // 0067AFA1 push ebp
    c.edx = c.esp + 0x28u;  // 0067AFA2 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0067AFA6 push edx
    c.eax = 0x2D36ED4Eu;  // 0067AFA7 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067AFAC push eax
    c.eax = c.esp + 0x20u;  // 0067AFAD lea eax, [esp+0x20]
    Push(c, c.eax);  // 0067AFB1 push eax
    W8(c.esp + 0x84u, uint8_t(0xFu));  // 0067AFB2 mov byte ptr [esp+0x84], 0x0F
    CallAt(c, 0x0011F5D0, 0x0067AFBF);  // 0067AFBA call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067AFBF add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067AFC2 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067AFC6 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067AFCF);  // 0067AFCA call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 0067AFCF mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0067AFD3 xor eax, eax
    c.edi = 0u;  // 0067AFD5 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0067AFD9 setnle al
    if (c.eax == c.ebp) goto loc_0067B0CF;  // 0067AFDE jz 0x0067B0CF
loc_0067AFE4:
    if (c.edi < c.ecx) {  // 0067AFE6 jnb 0x0067AFF1
        c.ecx = R32(c.esp + 0x24u);  // 0067AFE8 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.edi * 4;  // 0067AFEC lea eax, [ecx+edi*4]
        goto loc_0067B009;  // 0067AFEF jmp 0x0067B009
    }
    c.eax = c.edi + 0x1u;  // 0067AFF1 lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 0067AFF4 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0067AFF7 push edx
    Push(c, c.eax);  // 0067AFF8 push eax
    c.ecx = c.esp + 0x2Cu;  // 0067AFF9 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0067B002);  // 0067AFFD call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 0067B002 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi * 4;  // 0067B006 lea eax, [eax+edi*4]
loc_0067B009:
    c.eax = R32(c.eax);  // 0067B009 mov eax, [eax]
    Push(c, c.ebp);  // 0067B00B push ebp
    Push(c, c.eax);  // 0067B00C push eax
    CallAt(c, R32(0x922520u), 0x0067B013);  // 0067B00D call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0067B013 add esp, 0x08
    Push(c, 0x814B68u);  // 0067B016 push 0x814B68
    c.ecx = c.esp + 0x18u;  // 0067B01B lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0067B01F mov esi, eax
    CallAt(c, 0x0011EB50, 0x0067B026);  // 0067B021 call 0x0011EB50
    Push(c, c.ecx);  // 0067B026 push ecx
    c.edx = c.esp + 0x18u;  // 0067B027 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0067B02B mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067B02D mov [esp+0x24], esp
    Push(c, c.edx);  // 0067B031 push edx
    W8(c.esp + 0x7Cu, uint8_t(0x10u));  // 0067B032 mov byte ptr [esp+0x7C], 0x10
    CallAt(c, 0x0011D5E0, 0x0067B03C);  // 0067B037 call 0x0011D5E0
    Push(c, c.esi);  // 0067B03C push esi
    CallAt(c, R32(0x922B54u), 0x0067B043);  // 0067B03D call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0067B043 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0067B046 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067B04A mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067B053);  // 0067B04E call 0x0011D640
    Push(c, 0x814B50u);  // 0067B053 push 0x814B50
    c.ecx = c.esp + 0x14u;  // 0067B058 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067B061);  // 0067B05C call 0x0011EB50
    Push(c, c.ecx);  // 0067B061 push ecx
    c.eax = c.esp + 0x14u;  // 0067B062 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0067B066 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067B068 mov [esp+0x24], esp
    Push(c, c.eax);  // 0067B06C push eax
    W8(c.esp + 0x7Cu, uint8_t(0x11u));  // 0067B06D mov byte ptr [esp+0x7C], 0x11
    CallAt(c, 0x0011D5E0, 0x0067B077);  // 0067B072 call 0x0011D5E0
    Push(c, c.esi);  // 0067B077 push esi
    CallAt(c, R32(0x922C1Cu), 0x0067B07E);  // 0067B078 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0067B07E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0067B081 lea ecx, [esp+0x10]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067B085 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067B08E);  // 0067B089 call 0x0011D640
    Push(c, 0x41800000u);  // 0067B08E push 0x41800000
    Push(c, c.esi);  // 0067B093 push esi
    CallAt(c, R32(0x922DF4u), 0x0067B09A);  // 0067B094 call [0x00922DF4]
    Push(c, c.ebp);  // 0067B09A push ebp
    Push(c, c.esi);  // 0067B09B push esi
    CallAt(c, R32(0x922D24u), 0x0067B0A2);  // 0067B09C call [0x00922D24]
    Push(c, 0x3EE66666u);  // 0067B0A2 push 0x3EE66666
    Push(c, c.esi);  // 0067B0A7 push esi
    CallAt(c, R32(0x922C5Cu), 0x0067B0AE);  // 0067B0A8 call [0x00922C5C]
    Push(c, 0x3DCCCCCDu);  // 0067B0AE push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0067B0B8);  // 0067B0B3 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x48u);  // 0067B0B8 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x1Cu;  // 0067B0BC add esp, 0x1C
    c.edi = c.edi + 1u;  // 0067B0BF inc edi
    c.eax = 0u;  // 0067B0C0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 0067B0C4 setl al
    if (c.eax != c.ebp) goto loc_0067AFE4;  // 0067B0C9 jnz 0x0067AFE4
loc_0067B0CF:
    Push(c, 0x814B38u);  // 0067B0CF push 0x814B38
    c.ecx = c.esp + 0x18u;  // 0067B0D4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067B0DD);  // 0067B0D8 call 0x0011EB50
    Push(c, c.ebp);  // 0067B0DD push ebp
    Push(c, c.ebp);  // 0067B0DE push ebp
    Push(c, c.ebp);  // 0067B0DF push ebp
    c.ecx = c.esp + 0x20u;  // 0067B0E0 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0067B0E4 push 0xD786B4C
    Push(c, c.ecx);  // 0067B0E9 push ecx
    W8(c.esp + 0x88u, uint8_t(0x12u));  // 0067B0EA mov byte ptr [esp+0x88], 0x12
    CallAt(c, R32(0x9221C4u), 0x0067B0F8);  // 0067B0F2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0067B0F8 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0067B0FB lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0067B0FF mov edi, eax
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067B101 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067B10A);  // 0067B105 call 0x0011D640
    Push(c, 0x83AB88u);  // 0067B10A push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0067B10F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067B118);  // 0067B113 call 0x0011EB50
    c.edx = c.esp + 0x54u;  // 0067B118 lea edx, [esp+0x54]
    Push(c, c.edi);  // 0067B11C push edi
    Push(c, c.edx);  // 0067B11D push edx
    W8(c.esp + 0x7Cu, uint8_t(0x13u));  // 0067B11E mov byte ptr [esp+0x7C], 0x13
    CallAt(c, R32(0x922B20u), 0x0067B129);  // 0067B123 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0067B129 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 0067B12B mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 0067B12F mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 0067B132 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 0067B136 mov eax, [eax+0x08]
    Push(c, c.ebp);  // 0067B139 push ebp
    c.ecx = c.esp + 0x54u;  // 0067B13A lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0067B13E push ecx
    c.edx = c.esp + 0x24u;  // 0067B13F lea edx, [esp+0x24]
    Push(c, c.edx);  // 0067B143 push edx
    W32(c.esp + 0x64u, c.eax);  // 0067B144 mov [esp+0x64], eax
    CallAt(c, R32(0x9222F0u), 0x0067B14E);  // 0067B148 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0067B14E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0067B151 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0067B155 mov esi, eax
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067B157 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067B160);  // 0067B15B call 0x0011D640
    c.eax = c.esp + 0x54u;  // 0067B160 lea eax, [esp+0x54]
    Push(c, c.edi);  // 0067B164 push edi
    Push(c, c.eax);  // 0067B165 push eax
    CallAt(c, R32(0x922B20u), 0x0067B16C);  // 0067B166 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0067B16C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0067B16E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0067B171 mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.ecx);  // 0067B174 mov [esp+0x50], ecx
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 0067B178 movss xmm2, dword ptr [esp+0x50]
    Push(c, c.ecx);  // 0067B17E push ecx
    W32(c.esp + 0x58u, c.edx);  // 0067B17F mov [esp+0x58], edx
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 0067B183 movss xmm1, dword ptr [esp+0x58]
    W32(c.esp + 0x5Cu, c.eax);  // 0067B189 mov [esp+0x5C], eax
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 0067B18D movss xmm0, dword ptr [esp+0x5C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F09Cu));  // 0067B193 addss xmm0, [0x0083F09C]
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 0067B19B movss [esp+0x54], xmm2
    c.edx = R32(c.esp + 0x54u);  // 0067B1A1 mov edx, [esp+0x54]
    c.ecx = c.esp;  // 0067B1A5 mov ecx, esp
    W32(c.ecx, c.edx);  // 0067B1A7 mov [ecx], edx
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0067B1A9 movss [esp+0x58], xmm1
    c.eax = R32(c.esp + 0x58u);  // 0067B1AF mov eax, [esp+0x58]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0067B1B3 movss [esp+0x5C], xmm0
    c.edx = R32(c.esp + 0x5Cu);  // 0067B1B9 mov edx, [esp+0x5C]
    W32(c.ecx + 0x4u, c.eax);  // 0067B1BD mov [ecx+0x04], eax
    Push(c, c.esi);  // 0067B1C0 push esi
    W32(c.ecx + 0x8u, c.edx);  // 0067B1C1 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0067B1CA);  // 0067B1C4 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0067B1CA add esp, 0x10
    Push(c, 0x813C38u);  // 0067B1CD push 0x813C38
    c.ecx = c.esp + 0x18u;  // 0067B1D2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067B1DB);  // 0067B1D6 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0067B1DB xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 0067B1DE movss xmm1, dword ptr [0x0083EB34]
    W8(c.esp + 0x74u, uint8_t(0x14u));  // 0067B1E6 mov byte ptr [esp+0x74], 0x14
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0067B1EB movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0067B1F1 movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0067B1F7 movss [esp+0x50], xmm0
    c.eax = R32(c.esp + 0x48u);  // 0067B1FD mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x4Cu);  // 0067B201 mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x50u);  // 0067B205 mov edx, [esp+0x50]
    Push(c, c.ebp);  // 0067B209 push ebp
    W32(c.esp + 0x58u, c.eax);  // 0067B20A mov [esp+0x58], eax
    Push(c, c.ebp);  // 0067B20E push ebp
    c.eax = c.esp + 0x5Cu;  // 0067B20F lea eax, [esp+0x5C]
    W32(c.esp + 0x60u, c.ecx);  // 0067B213 mov [esp+0x60], ecx
    Push(c, c.eax);  // 0067B217 push eax
    c.ecx = c.esp + 0x20u;  // 0067B218 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0067B21C push ecx
    Push(c, c.esi);  // 0067B21D push esi
    W32(c.esp + 0x70u, c.edx);  // 0067B21E mov [esp+0x70], edx
    CallAt(c, R32(0x9221E0u), 0x0067B228);  // 0067B222 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 0067B228 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0067B22B lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067B22F mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067B238);  // 0067B233 call 0x0011D640
    Push(c, 0x813C38u);  // 0067B238 push 0x813C38
    c.ecx = c.esp + 0x18u;  // 0067B23D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067B246);  // 0067B241 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0067B246 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 0067B249 movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0067B251 movss [esp+0x48], xmm0
    c.edx = R32(c.esp + 0x48u);  // 0067B257 mov edx, [esp+0x48]
    Push(c, c.ebp);  // 0067B25B push ebp
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0067B25C movss [esp+0x50], xmm1
    c.eax = R32(c.esp + 0x50u);  // 0067B262 mov eax, [esp+0x50]
    W32(c.esp + 0x58u, c.edx);  // 0067B266 mov [esp+0x58], edx
    Push(c, c.ebp);  // 0067B26A push ebp
    c.edx = c.esp + 0x5Cu;  // 0067B26B lea edx, [esp+0x5C]
    W32(c.esp + 0x60u, c.eax);  // 0067B26F mov [esp+0x60], eax
    Push(c, c.edx);  // 0067B273 push edx
    c.eax = c.esp + 0x20u;  // 0067B274 lea eax, [esp+0x20]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0067B278 movss [esp+0x5C], xmm0
    c.ecx = R32(c.esp + 0x5Cu);  // 0067B27E mov ecx, [esp+0x5C]
    Push(c, c.eax);  // 0067B282 push eax
    Push(c, c.esi);  // 0067B283 push esi
    W8(c.esp + 0x88u, uint8_t(0x15u));  // 0067B284 mov byte ptr [esp+0x88], 0x15
    W32(c.esp + 0x70u, c.ecx);  // 0067B28C mov [esp+0x70], ecx
    CallAt(c, R32(0x9221E0u), 0x0067B296);  // 0067B290 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 0067B296 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0067B299 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067B29D mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067B2A6);  // 0067B2A1 call 0x0011D640
    Push(c, 0x813C24u);  // 0067B2A6 push 0x813C24
    c.ecx = c.esp + 0x18u;  // 0067B2AB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067B2B4);  // 0067B2AF call 0x0011EB50
    Push(c, c.ebp);  // 0067B2B4 push ebp
    Push(c, c.ebp);  // 0067B2B5 push ebp
    Push(c, c.ebp);  // 0067B2B6 push ebp
    c.ecx = c.esp + 0x20u;  // 0067B2B7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0067B2BB push ecx
    Push(c, c.esi);  // 0067B2BC push esi
    W8(c.esp + 0x88u, uint8_t(0x16u));  // 0067B2BD mov byte ptr [esp+0x88], 0x16
    CallAt(c, R32(0x9221DCu), 0x0067B2CB);  // 0067B2C5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0067B2CB add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0067B2CE lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067B2D2 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067B2DB);  // 0067B2D6 call 0x0011D640
    Push(c, 0x813C10u);  // 0067B2DB push 0x813C10
    c.ecx = c.esp + 0x18u;  // 0067B2E0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067B2E9);  // 0067B2E4 call 0x0011EB50
    Push(c, c.ebp);  // 0067B2E9 push ebp
    Push(c, c.ebp);  // 0067B2EA push ebp
    Push(c, c.ebp);  // 0067B2EB push ebp
    c.edx = c.esp + 0x20u;  // 0067B2EC lea edx, [esp+0x20]
    Push(c, c.edx);  // 0067B2F0 push edx
    Push(c, c.esi);  // 0067B2F1 push esi
    W8(c.esp + 0x88u, uint8_t(0x17u));  // 0067B2F2 mov byte ptr [esp+0x88], 0x17
    CallAt(c, R32(0x9221DCu), 0x0067B300);  // 0067B2FA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0067B300 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0067B303 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067B307 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067B310);  // 0067B30B call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0067B310 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 0067B313 movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0067B31B movss [esp+0x54], xmm0
    Push(c, c.edi);  // 0067B321 push edi
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 0067B322 movss [esp+0x5C], xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0067B328 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922B90u), 0x0067B334);  // 0067B32E call [0x00922B90]
    W32(c.esp + 0x20u, c.eax);  // 0067B334 mov [esp+0x20], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0067B338 fild [esp+0x20]
    c.eax = c.esp + 0x58u;  // 0067B33C lea eax, [esp+0x58]
    Push(c, c.eax);  // 0067B340 push eax
    { uint32_t ea = (uint32_t)(0x83EB90u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0067B341 fadd [0x0083EB90]
    FstpF(c, c.esp + 0x24u);  // 0067B347 fstp [esp+0x24]
    c.ecx = R32(c.esp + 0x24u);  // 0067B34B mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0067B34F push ecx
    Push(c, c.edi);  // 0067B350 push edi
    CallAt(c, R32(0x922558u), 0x0067B357);  // 0067B351 call [0x00922558]
    Push(c, c.ebp);  // 0067B357 push ebp
    CallAt(c, 0x0011E540, 0x0067B35D);  // 0067B358 call 0x0011E540
    Push(c, c.esi);  // 0067B35D push esi
    CallAt(c, R32(0x922540u), 0x0067B364);  // 0067B35E call [0x00922540]
    c.eax = R32(0x921F4Cu);  // 0067B364 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x93Eu)));  // 0067B369 mov cl, byte ptr [eax+0x93E]
    c.esp = c.esp + 0x18u;  // 0067B36F add esp, 0x18
    if ((c.ecx & 0xFF) == 0) {  // 0067B374 jnz 0x0067B390
        c.edx = R32(c.eax + 0x4u);  // 0067B376 mov edx, [eax+0x04]
        c.ecx = 0xA4B188FEu;  // 0067B379 mov ecx, 0xA4B188FE
        Push(c, c.ecx);  // 0067B37E push ecx
        Push(c, c.ecx);  // 0067B37F push ecx
        c.ecx = c.esp;  // 0067B380 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 0067B382 mov [esp+0x28], esp
        W32(c.ecx, c.edx);  // 0067B386 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0067B38D);  // 0067B388 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0067B38D add esp, 0x08
    }
    Push(c, 0x3F000000u);  // 0067B390 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0067B39A);  // 0067B395 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0067B39A add esp, 0x04
    Push(c, 0x814B20u);  // 0067B39D push 0x814B20
    c.ecx = c.esp + 0x18u;  // 0067B3A2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067B3AB);  // 0067B3A6 call 0x0011EB50
    Push(c, c.ebp);  // 0067B3AB push ebp
    Push(c, c.ebp);  // 0067B3AC push ebp
    Push(c, c.ebp);  // 0067B3AD push ebp
    c.eax = c.esp + 0x20u;  // 0067B3AE lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0067B3B2 push 0xD786B4C
    Push(c, c.eax);  // 0067B3B7 push eax
    W8(c.esp + 0x88u, uint8_t(0x18u));  // 0067B3B8 mov byte ptr [esp+0x88], 0x18
    CallAt(c, R32(0x9221C4u), 0x0067B3C6);  // 0067B3C0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0067B3C6 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0067B3C9 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0067B3CD mov edi, eax
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067B3CF mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067B3D8);  // 0067B3D3 call 0x0011D640
    Push(c, 0x83AB88u);  // 0067B3D8 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0067B3DD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067B3E6);  // 0067B3E1 call 0x0011EB50
    c.ecx = c.esp + 0x48u;  // 0067B3E6 lea ecx, [esp+0x48]
    Push(c, c.edi);  // 0067B3EA push edi
    Push(c, c.ecx);  // 0067B3EB push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x19u));  // 0067B3EC mov byte ptr [esp+0x7C], 0x19
    CallAt(c, R32(0x922B20u), 0x0067B3F7);  // 0067B3F1 call [0x00922B20]
    c.edx = R32(c.eax);  // 0067B3F7 mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 0067B3F9 mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0067B3FD mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 0067B400 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 0067B404 mov edx, [eax+0x08]
    Push(c, c.ebp);  // 0067B407 push ebp
    c.eax = c.esp + 0x60u;  // 0067B408 lea eax, [esp+0x60]
    Push(c, c.eax);  // 0067B40C push eax
    c.ecx = c.esp + 0x24u;  // 0067B40D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0067B411 push ecx
    W32(c.esp + 0x70u, c.edx);  // 0067B412 mov [esp+0x70], edx
    CallAt(c, R32(0x9222F0u), 0x0067B41C);  // 0067B416 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0067B41C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0067B41F lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0067B423 mov esi, eax
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067B425 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067B42E);  // 0067B429 call 0x0011D640
    c.edx = c.esp + 0x54u;  // 0067B42E lea edx, [esp+0x54]
    Push(c, c.edi);  // 0067B432 push edi
    Push(c, c.edx);  // 0067B433 push edx
    CallAt(c, R32(0x922B20u), 0x0067B43A);  // 0067B434 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0067B43A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0067B43C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0067B43F mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.ecx);  // 0067B442 mov [esp+0x50], ecx
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 0067B446 movss xmm2, dword ptr [esp+0x50]
    Push(c, c.ecx);  // 0067B44C push ecx
    W32(c.esp + 0x58u, c.edx);  // 0067B44D mov [esp+0x58], edx
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 0067B451 movss xmm1, dword ptr [esp+0x58]
    W32(c.esp + 0x5Cu, c.eax);  // 0067B457 mov [esp+0x5C], eax
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 0067B45B movss xmm0, dword ptr [esp+0x5C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F09Cu));  // 0067B461 addss xmm0, [0x0083F09C]
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 0067B469 movss [esp+0x54], xmm2
    c.edx = R32(c.esp + 0x54u);  // 0067B46F mov edx, [esp+0x54]
    c.ecx = c.esp;  // 0067B473 mov ecx, esp
    W32(c.ecx, c.edx);  // 0067B475 mov [ecx], edx
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0067B477 movss [esp+0x58], xmm1
    c.eax = R32(c.esp + 0x58u);  // 0067B47D mov eax, [esp+0x58]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0067B481 movss [esp+0x5C], xmm0
    c.edx = R32(c.esp + 0x5Cu);  // 0067B487 mov edx, [esp+0x5C]
    W32(c.ecx + 0x4u, c.eax);  // 0067B48B mov [ecx+0x04], eax
    Push(c, c.esi);  // 0067B48E push esi
    W32(c.ecx + 0x8u, c.edx);  // 0067B48F mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0067B498);  // 0067B492 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0067B498 add esp, 0x10
    Push(c, 0x813C38u);  // 0067B49B push 0x813C38
    c.ecx = c.esp + 0x18u;  // 0067B4A0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067B4A9);  // 0067B4A4 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0067B4A9 xorps xmm0, xmm0
    W8(c.esp + 0x74u, uint8_t(0x1Au));  // 0067B4AC mov byte ptr [esp+0x74], 0x1A
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0067B4B1 movss [esp+0x48], xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 0067B4B7 movss xmm1, dword ptr [0x0083EB34]
    c.eax = R32(c.esp + 0x48u);  // 0067B4BF mov eax, [esp+0x48]
    Push(c, c.ebp);  // 0067B4C3 push ebp
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0067B4C4 movss [esp+0x50], xmm1
    c.ecx = R32(c.esp + 0x50u);  // 0067B4CA mov ecx, [esp+0x50]
    W32(c.esp + 0x58u, c.eax);  // 0067B4CE mov [esp+0x58], eax
    Push(c, c.ebp);  // 0067B4D2 push ebp
    c.eax = c.esp + 0x5Cu;  // 0067B4D3 lea eax, [esp+0x5C]
    W32(c.esp + 0x60u, c.ecx);  // 0067B4D7 mov [esp+0x60], ecx
    Push(c, c.eax);  // 0067B4DB push eax
    c.ecx = c.esp + 0x20u;  // 0067B4DC lea ecx, [esp+0x20]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0067B4E0 movss [esp+0x5C], xmm0
    c.edx = R32(c.esp + 0x5Cu);  // 0067B4E6 mov edx, [esp+0x5C]
    Push(c, c.ecx);  // 0067B4EA push ecx
    Push(c, c.esi);  // 0067B4EB push esi
    W32(c.esp + 0x70u, c.edx);  // 0067B4EC mov [esp+0x70], edx
    CallAt(c, R32(0x9221E0u), 0x0067B4F6);  // 0067B4F0 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 0067B4F6 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0067B4F9 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067B4FD mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067B506);  // 0067B501 call 0x0011D640
    Push(c, 0x813C38u);  // 0067B506 push 0x813C38
    c.ecx = c.esp + 0x18u;  // 0067B50B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067B514);  // 0067B50F call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0067B514 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 0067B517 movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0067B51F movss [esp+0x48], xmm0
    c.edx = R32(c.esp + 0x48u);  // 0067B525 mov edx, [esp+0x48]
    Push(c, c.ebp);  // 0067B529 push ebp
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0067B52A movss [esp+0x50], xmm1
    c.eax = R32(c.esp + 0x50u);  // 0067B530 mov eax, [esp+0x50]
    W32(c.esp + 0x58u, c.edx);  // 0067B534 mov [esp+0x58], edx
    Push(c, c.ebp);  // 0067B538 push ebp
    c.edx = c.esp + 0x5Cu;  // 0067B539 lea edx, [esp+0x5C]
    W32(c.esp + 0x60u, c.eax);  // 0067B53D mov [esp+0x60], eax
    Push(c, c.edx);  // 0067B541 push edx
    c.eax = c.esp + 0x20u;  // 0067B542 lea eax, [esp+0x20]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0067B546 movss [esp+0x5C], xmm0
    c.ecx = R32(c.esp + 0x5Cu);  // 0067B54C mov ecx, [esp+0x5C]
    Push(c, c.eax);  // 0067B550 push eax
    Push(c, c.esi);  // 0067B551 push esi
    W8(c.esp + 0x88u, uint8_t(0x1Bu));  // 0067B552 mov byte ptr [esp+0x88], 0x1B
    W32(c.esp + 0x70u, c.ecx);  // 0067B55A mov [esp+0x70], ecx
    CallAt(c, R32(0x9221E0u), 0x0067B564);  // 0067B55E call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 0067B564 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0067B567 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067B56B mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067B574);  // 0067B56F call 0x0011D640
    Push(c, 0x813C24u);  // 0067B574 push 0x813C24
    c.ecx = c.esp + 0x18u;  // 0067B579 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067B582);  // 0067B57D call 0x0011EB50
    Push(c, c.ebp);  // 0067B582 push ebp
    Push(c, c.ebp);  // 0067B583 push ebp
    Push(c, c.ebp);  // 0067B584 push ebp
    c.ecx = c.esp + 0x20u;  // 0067B585 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0067B589 push ecx
    Push(c, c.esi);  // 0067B58A push esi
    W8(c.esp + 0x88u, uint8_t(0x1Cu));  // 0067B58B mov byte ptr [esp+0x88], 0x1C
    CallAt(c, R32(0x9221DCu), 0x0067B599);  // 0067B593 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0067B599 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0067B59C lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067B5A0 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067B5A9);  // 0067B5A4 call 0x0011D640
    Push(c, 0x813C10u);  // 0067B5A9 push 0x813C10
    c.ecx = c.esp + 0x18u;  // 0067B5AE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067B5B7);  // 0067B5B2 call 0x0011EB50
    Push(c, c.ebp);  // 0067B5B7 push ebp
    Push(c, c.ebp);  // 0067B5B8 push ebp
    Push(c, c.ebp);  // 0067B5B9 push ebp
    c.edx = c.esp + 0x20u;  // 0067B5BA lea edx, [esp+0x20]
    Push(c, c.edx);  // 0067B5BE push edx
    Push(c, c.esi);  // 0067B5BF push esi
    W8(c.esp + 0x88u, uint8_t(0x1Du));  // 0067B5C0 mov byte ptr [esp+0x88], 0x1D
    CallAt(c, R32(0x9221DCu), 0x0067B5CE);  // 0067B5C8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0067B5CE add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0067B5D1 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067B5D5 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067B5DE);  // 0067B5D9 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0067B5DE xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 0067B5E1 movss xmm1, dword ptr [0x0083EB34]
    Push(c, c.edi);  // 0067B5E9 push edi
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0067B5EA movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 0067B5F0 movss [esp+0x5C], xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0067B5F6 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922B90u), 0x0067B602);  // 0067B5FC call [0x00922B90]
    W32(c.esp + 0x20u, c.eax);  // 0067B602 mov [esp+0x20], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0067B606 fild [esp+0x20]
    c.eax = c.esp + 0x58u;  // 0067B60A lea eax, [esp+0x58]
    Push(c, c.eax);  // 0067B60E push eax
    { uint32_t ea = (uint32_t)(0x83EB90u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0067B60F fadd [0x0083EB90]
    FstpF(c, c.esp + 0x24u);  // 0067B615 fstp [esp+0x24]
    c.ecx = R32(c.esp + 0x24u);  // 0067B619 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0067B61D push ecx
    Push(c, c.edi);  // 0067B61E push edi
    CallAt(c, R32(0x922558u), 0x0067B625);  // 0067B61F call [0x00922558]
    Push(c, c.ebp);  // 0067B625 push ebp
    CallAt(c, 0x0011E540, 0x0067B62B);  // 0067B626 call 0x0011E540
    Push(c, c.esi);  // 0067B62B push esi
    CallAt(c, R32(0x922540u), 0x0067B632);  // 0067B62C call [0x00922540]
    c.eax = R32(0x921F4Cu);  // 0067B632 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0067B637 add esp, 0x18
    if (c.eax != c.ebp) {  // 0067B63C jz 0x0067B643
        c.esi = c.eax + 0x4u;  // 0067B63E lea esi, [eax+0x04]
        goto loc_0067B645;  // 0067B641 jmp 0x0067B645
    }
    c.esi = 0u;  // 0067B643 xor esi, esi
loc_0067B645:
    Push(c, c.ecx);  // 0067B645 push ecx
    c.ecx = c.esp;  // 0067B646 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067B648 mov [esp+0x24], esp
    Push(c, 0x814B0Cu);  // 0067B64C push 0x814B0C
    CallAt(c, 0x0011EB50, 0x0067B656);  // 0067B651 call 0x0011EB50
    Push(c, c.ecx);  // 0067B656 push ecx
    W32(c.esp + 0x24u, c.esp);  // 0067B657 mov [esp+0x24], esp
    c.eax = c.esp;  // 0067B65B mov eax, esp
    Push(c, c.ecx);  // 0067B65D push ecx
    c.ecx = c.esp;  // 0067B65E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067B660 mov [esp+0x28], esp
    Push(c, 0x814B98u);  // 0067B664 push 0x814B98
    W8(c.esp + 0x84u, uint8_t(0x1Eu));  // 0067B669 mov byte ptr [esp+0x84], 0x1E
    W32(c.eax, 0x2u);  // 0067B671 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0067B67C);  // 0067B677 call 0x0011EB50
    c.edx = R32(c.esi);  // 0067B67C mov edx, [esi]
    Push(c, c.ecx);  // 0067B67E push ecx
    c.eax = c.esp;  // 0067B67F mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067B681 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 0067B685 mov [eax], edx
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0067B687 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0067A560, 0x0067B693);  // 0067B68E call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067B693 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067B698 add esp, 0x10
    if (c.eax != c.ebp) {  // 0067B69D jz 0x0067B6A4
        c.eax = c.eax + 0x4u;  // 0067B69F add eax, 0x04
        goto loc_0067B6A6;  // 0067B6A2 jmp 0x0067B6A6
    }
    c.eax = 0u;  // 0067B6A4 xor eax, eax
loc_0067B6A6:
    c.eax = R32(c.eax);  // 0067B6A6 mov eax, [eax]
    Push(c, 0xEE9E5B0Bu);  // 0067B6A8 push 0xEE9E5B0B
    Push(c, c.eax);  // 0067B6AD push eax
    CallAt(c, R32(0x9221A4u), 0x0067B6B4);  // 0067B6AE call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0067B6B4 mov eax, [0x00921F4C]
    W8(c.eax + 0x941u, uint8_t(0x1u));  // 0067B6B9 mov byte ptr [eax+0x941], 0x01
    c.eax = R32(0x921F4Cu);  // 0067B6C0 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067B6C5 add esp, 0x08
    if (c.eax != c.ebp) {  // 0067B6CA jz 0x0067B6D1
        c.esi = c.eax + 0x4u;  // 0067B6CC lea esi, [eax+0x04]
        goto loc_0067B6D3;  // 0067B6CF jmp 0x0067B6D3
    }
    c.esi = 0u;  // 0067B6D1 xor esi, esi
loc_0067B6D3:
    Push(c, c.ecx);  // 0067B6D3 push ecx
    c.ecx = c.esp;  // 0067B6D4 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067B6D6 mov [esp+0x24], esp
    Push(c, 0x814AF4u);  // 0067B6DA push 0x814AF4
    CallAt(c, 0x0011EB50, 0x0067B6E4);  // 0067B6DF call 0x0011EB50
    Push(c, c.ecx);  // 0067B6E4 push ecx
    W32(c.esp + 0x24u, c.esp);  // 0067B6E5 mov [esp+0x24], esp
    c.eax = c.esp;  // 0067B6E9 mov eax, esp
    Push(c, c.ecx);  // 0067B6EB push ecx
    c.ecx = c.esp;  // 0067B6EC mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067B6EE mov [esp+0x28], esp
    Push(c, 0x814B50u);  // 0067B6F2 push 0x814B50
    W8(c.esp + 0x84u, uint8_t(0x1Fu));  // 0067B6F7 mov byte ptr [esp+0x84], 0x1F
    W32(c.eax, 0x1u);  // 0067B6FF mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0067B70A);  // 0067B705 call 0x0011EB50
    Push(c, c.ecx);  // 0067B70A push ecx
    c.ecx = R32(c.esi);  // 0067B70B mov ecx, [esi]
    c.eax = c.esp;  // 0067B70D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067B70F mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0067B713 mov [eax], ecx
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0067B715 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0067A560, 0x0067B721);  // 0067B71C call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067B721 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067B726 add esp, 0x10
    if (c.eax != c.ebp) {  // 0067B72B jz 0x0067B732
        c.eax = c.eax + 0x4u;  // 0067B72D add eax, 0x04
        goto loc_0067B734;  // 0067B730 jmp 0x0067B734
    }
    c.eax = 0u;  // 0067B732 xor eax, eax
loc_0067B734:
    c.eax = R32(c.eax);  // 0067B734 mov eax, [eax]
    Push(c, 0xCD57DADu);  // 0067B736 push 0xCD57DAD
    Push(c, c.eax);  // 0067B73B push eax
    CallAt(c, R32(0x9221A4u), 0x0067B742);  // 0067B73C call [0x009221A4]
    c.edx = R32(0x921F4Cu);  // 0067B742 mov edx, [0x00921F4C]
    W8(c.edx + 0x940u, uint8_t(0x1u));  // 0067B748 mov byte ptr [edx+0x940], 0x01
    c.eax = R32(0x921F4Cu);  // 0067B74F mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067B754 add esp, 0x08
    if (c.eax != c.ebp) {  // 0067B759 jz 0x0067B760
        c.ecx = c.eax + 0x4u;  // 0067B75B lea ecx, [eax+0x04]
        goto loc_0067B762;  // 0067B75E jmp 0x0067B762
    }
    c.ecx = 0u;  // 0067B760 xor ecx, ecx
loc_0067B762:
    c.eax = 0x42540B79u;  // 0067B762 mov eax, 0x42540B79
    Push(c, c.eax);  // 0067B767 push eax
    Push(c, c.ecx);  // 0067B768 push ecx
    c.ecx = R32(c.ecx);  // 0067B769 mov ecx, [ecx]
    c.eax = c.esp;  // 0067B76B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0067B76D mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0067B771 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0067B778);  // 0067B773 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0067B778 add esp, 0x08
    Push(c, 0x814BD8u);  // 0067B77B push 0x814BD8
    c.ecx = c.esp + 0x18u;  // 0067B780 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067B789);  // 0067B784 call 0x0011EB50
    Push(c, c.ebp);  // 0067B789 push ebp
    c.edx = c.esp + 0x34u;  // 0067B78A lea edx, [esp+0x34]
    Push(c, c.edx);  // 0067B78E push edx
    c.eax = 0x2D36ED4Eu;  // 0067B78F mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067B794 push eax
    c.eax = c.esp + 0x20u;  // 0067B795 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0067B799 push eax
    W8(c.esp + 0x84u, uint8_t(0x20u));  // 0067B79A mov byte ptr [esp+0x84], 0x20
    CallAt(c, 0x0011F5D0, 0x0067B7A7);  // 0067B7A2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067B7A7 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067B7AA lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067B7AE mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067B7B7);  // 0067B7B2 call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 0067B7B7 mov eax, [esp+0x38]
    c.ecx = 0u;  // 0067B7BB xor ecx, ecx
    c.esi = 0u;  // 0067B7BD xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0067B7C1 setnle cl
    if (c.ecx == c.ebp) goto loc_0067B809;  // 0067B7C6 jz 0x0067B809
loc_0067B7C8:
    if (c.esi < c.eax) {  // 0067B7CA jnb 0x0067B7D5
        c.ecx = R32(c.esp + 0x30u);  // 0067B7CC mov ecx, [esp+0x30]
        c.eax = c.ecx + c.esi * 4;  // 0067B7D0 lea eax, [ecx+esi*4]
        goto loc_0067B7ED;  // 0067B7D3 jmp 0x0067B7ED
    }
    c.eax = c.esi + 0x1u;  // 0067B7D5 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0067B7D8 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0067B7DB push edx
    Push(c, c.eax);  // 0067B7DC push eax
    c.ecx = c.esp + 0x38u;  // 0067B7DD lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0067B7E6);  // 0067B7E1 call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 0067B7E6 mov eax, [esp+0x30]
    c.eax = c.eax + c.esi * 4;  // 0067B7EA lea eax, [eax+esi*4]
loc_0067B7ED:
    c.eax = R32(c.eax);  // 0067B7ED mov eax, [eax]
    Push(c, c.eax);  // 0067B7EF push eax
    CallAt(c, R32(0x922540u), 0x0067B7F6);  // 0067B7F0 call [0x00922540]
    c.eax = R32(c.esp + 0x3Cu);  // 0067B7F6 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 0067B7FA add esp, 0x04
    c.esi = c.esi + 1u;  // 0067B7FD inc esi
    c.ecx = 0u;  // 0067B7FE xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0067B802 setl cl
    if (c.ecx != c.ebp) goto loc_0067B7C8;  // 0067B807 jnz 0x0067B7C8
loc_0067B809:
    c.eax = R32(c.esp + 0x3Cu);  // 0067B809 mov eax, [esp+0x3C]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 0067B80F mov byte ptr [esp+0x74], 0x01
    if (ua != ub) {  // 0067B814 jz 0x0067B81F
        Push(c, c.eax);  // 0067B816 push eax
        CallAt(c, 0x002F5E10, 0x0067B81C);  // 0067B817 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067B81C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 0067B81F mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 0067B825 mov byte ptr [esp+0x74], 0x00
    if (ua != ub) {  // 0067B82A jz 0x0067B835
        Push(c, c.eax);  // 0067B82C push eax
        CallAt(c, 0x002F5E10, 0x0067B832);  // 0067B82D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067B832 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 0067B835 mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 0067B83B mov dword ptr [esp+0x74], 0xFFFFFFFF
    if (ua != ub) {  // 0067B843 jz 0x0067B84E
        Push(c, c.eax);  // 0067B845 push eax
        CallAt(c, 0x002F5E10, 0x0067B84B);  // 0067B846 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067B84B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 0067B84E mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 0067B852 pop edi
    c.esi = Pop(c);  // 0067B853 pop esi
    c.ebp = Pop(c);  // 0067B854 pop ebp
    W32(c.fs_base, c.ecx);  // 0067B855 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067B85C pop ebx
    c.esp = c.esp + 0x68u;  // 0067B85D add esp, 0x68
    return Ret(c);  // 0067B860 ret
}

// BroLvl_troina_Event5Market (00687450): calls Scr_WaitTill, Scr_GetEntArray ("ev5_market_ally"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetGroupname ("market_allies"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_d4, the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_82c, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("ev5_market_ally_redshirt"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_GetEntArray ("event5_w1a"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event5_wave1a"), the script interface's ScrEnt_SetGroupname ("event5_wave1a_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_WaitTill, Scr_GetEntArray ("event5_wave1a_guys"), DynArray_Resize, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, the script interface's GScr_GetAI ("allies"), DynArray_Resize, ScrField_hed6f4ccc, Scr_GetEntArray ("market_allies"), DynArray_Resize, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, ScrField_hed6f4ccc, BroLvl_troina_SetupFriendlyWaveActor, the script interface's GScr_SetGoalEntity, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_troina_WaitLoop_67A560 ("wave1a_dead", "event5_wave1a_guys"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event5_wave1a"), the script interface's ScrEnt_SetGroupname ("event5_wave1a_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_d4, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_troina_WaitLoop_67A560 ("wave1a_dead", "event5_wave1a_guys"), Scr_GetEntArray ("event5_w1b"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event5_wave1b"), the script interface's ScrEnt_SetGroupname ("event5_wave1b_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_troina_WaitLoop_67A560 ("wave1b_dead", "event5_wave1b_guys"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event5_wave1b"), the script interface's ScrEnt_SetGroupname ("event5_wave1b_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_d4, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_troina_WaitLoop_67A560 ("wave2a_dead", "event5_wave1b_guys"), Scr_GetEntArray ("event5_w1c"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event5_wave1c"), the script interface's ScrEnt_SetGroupname ("event5_wave1c_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's ScrActor_SetInt_1308, the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_WaitTill, Scr_GetEntArray ("event5_w2a"), PtrVector_Assign_PROLOGUE_45C270, BroScr_SetTargetnamesFromOrigins, Scr_Wait, Scr_WaitTill, BroScr_KillSpawners, Scr_Wait, Scr_GetEntArray ("event5_w2b"), PtrVector_Assign_PROLOGUE_45C270, BroScr_SetTargetnamesFromOrigins, the script interface's ScrIface_Alloc, a tail jump to 0x688451, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_GetEntArray ("ev5_wave3_grp"), PtrVector_Assign_PROLOGUE_45C270, BroScr_SetTargetnamesFromOrigins, Scr_Wait, BroScr_KillSpawners, Scr_Wait, a tail jump to 0x68853B, the script interface's Scr_QueueNotify, a tail jump to 0x68855C, BroLvl_troina_WaitLoop_67A560 ("e6_starting_battle_done", "ev5_wave3_grp"), a tail jump to 0x6885B8, the script interface's ScrIface_Alloc, a tail jump to 0x6885DD, the script interface's Scr_CreateThread, Scr_Free (3 times) (notify hashes 0xFFFFFFFF, 0x42000000, 0x3E800000, 0x4B095440, 0x3EB33333, 0x3E4CCCCD, 0x3F400000, 0x40000000, 0x41E80000, 0x40800000, 0x7294FCF1); sets to 1 the bytes +0x8F0, +0x8B1, +0x54 of an object it holds (the level object for a notify); threads of BroScr_MagicBulletShield, BroLvl_troina_Event5Wave1a, BroLvl_troina_Event5Sherman; in an SEH frame, its script strings released
void BroLvl_troina_Event5Market(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00687450 push 0xFFFFFFFF
    Push(c, 0x35AEC3u);  // 00687452 push 0x35AEC3
    c.eax = R32(c.fs_base);  // 00687457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0068745D push eax
    W32(c.fs_base, c.esp);  // 0068745E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00687465 sub esp, 0x3C
    Push(c, c.ebx);  // 00687468 push ebx
    Push(c, c.ebp);  // 00687469 push ebp
    c.ebp = 0u;  // 0068746A xor ebp, ebp
    Push(c, c.esi);  // 0068746C push esi
    Push(c, c.edi);  // 0068746D push edi
    W32(c.esp + 0x1Cu, c.ebp);  // 0068746E mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00687472 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 00687476 mov [esp+0x24], ebp
    W32(c.esp + 0x54u, c.ebp);  // 0068747A mov [esp+0x54], ebp
    c.esi = 0u;  // 0068747E xor esi, esi
    W32(c.esp + 0x28u, c.ebp);  // 00687480 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00687484 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 00687488 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 0068748C mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 00687490 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 00687494 mov [esp+0x3C], ebp
    c.eax = R32(0x921F4Cu);  // 00687498 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8B8u)));  // 0068749D mov cl, byte ptr [eax+0x8B8]
    ua = (c.ecx & 0xFF);
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006874A5 mov byte ptr [esp+0x54], 0x02
    if (ua == 0) {  // 006874AA jnz 0x006874C6
        c.eax = R32(c.eax + 0x4u);  // 006874AC mov eax, [eax+0x04]
        c.ecx = 0xCA15993Cu;  // 006874AF mov ecx, 0xCA15993C
        Push(c, c.ecx);  // 006874B4 push ecx
        Push(c, c.ecx);  // 006874B5 push ecx
        c.ecx = c.esp;  // 006874B6 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 006874B8 mov [esp+0x1C], esp
        W32(c.ecx, c.eax);  // 006874BC mov [ecx], eax
        CallAt(c, 0x0011E570, 0x006874C3);  // 006874BE call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006874C3 add esp, 0x08
    }
    Push(c, 0x81564Cu);  // 006874C6 push 0x81564C
    c.ecx = c.esp + 0x14u;  // 006874CB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006874D4);  // 006874CF call 0x0011EB50
    Push(c, c.ebp);  // 006874D4 push ebp
    c.ecx = c.esp + 0x20u;  // 006874D5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006874D9 push ecx
    c.eax = 0x2D36ED4Eu;  // 006874DA mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006874DF push eax
    c.edx = c.esp + 0x1Cu;  // 006874E0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006874E4 push edx
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 006874E5 mov byte ptr [esp+0x64], 0x03
    CallAt(c, 0x0011F5D0, 0x006874EF);  // 006874EA call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006874EF add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006874F2 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006874F6 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687500);  // 006874FB call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00687500 mov eax, [esp+0x24]
    c.ecx = 0u;  // 00687504 xor ecx, ecx
    c.edi = 0u;  // 00687506 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0068750A setnle cl
    if (c.ecx == c.ebp) goto loc_0068761C;  // 0068750F jz 0x0068761C
    SetLow8(c.ebx, 0x4u);  // 00687515 mov bl, 0x04
loc_00687517:
    if (c.edi < c.eax) {  // 00687519 jnb 0x00687524
        c.eax = R32(c.esp + 0x1Cu);  // 0068751B mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi * 4;  // 0068751F lea eax, [eax+edi*4]
        goto loc_0068753C;  // 00687522 jmp 0x0068753C
    }
    c.eax = c.edi + 0x1u;  // 00687524 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00687527 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0068752A push ecx
    Push(c, c.eax);  // 0068752B push eax
    c.ecx = c.esp + 0x24u;  // 0068752C lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00687535);  // 00687530 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00687535 mov edx, [esp+0x1C]
    c.eax = c.edx + c.edi * 4;  // 00687539 lea eax, [edx+edi*4]
loc_0068753C:
    c.eax = R32(c.eax);  // 0068753C mov eax, [eax]
    Push(c, c.ebp);  // 0068753E push ebp
    Push(c, c.eax);  // 0068753F push eax
    CallAt(c, R32(0x922520u), 0x00687546);  // 00687540 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00687546 add esp, 0x08
    Push(c, 0x81563Cu);  // 00687549 push 0x81563C
    c.ecx = c.esp + 0x14u;  // 0068754E lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00687552 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00687559);  // 00687554 call 0x0011EB50
    Push(c, c.ecx);  // 00687559 push ecx
    c.eax = c.esp + 0x14u;  // 0068755A lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0068755E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00687560 mov [esp+0x18], esp
    Push(c, c.eax);  // 00687564 push eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00687565 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D5E0, 0x0068756E);  // 00687569 call 0x0011D5E0
    Push(c, c.esi);  // 0068756E push esi
    CallAt(c, R32(0x922C1Cu), 0x00687575);  // 0068756F call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00687575 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00687578 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0068757C mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687586);  // 00687581 call 0x0011D640
    Push(c, 0x42000000u);  // 00687586 push 0x42000000
    Push(c, c.esi);  // 0068758B push esi
    CallAt(c, R32(0x922DF4u), 0x00687592);  // 0068758C call [0x00922DF4]
    Push(c, 0x3E800000u);  // 00687592 push 0x3E800000
    Push(c, c.esi);  // 00687597 push esi
    CallAt(c, R32(0x922C5Cu), 0x0068759E);  // 00687598 call [0x00922C5C]
    Push(c, c.ebp);  // 0068759E push ebp
    Push(c, c.esi);  // 0068759F push esi
    CallAt(c, R32(0x922D24u), 0x006875A6);  // 006875A0 call [0x00922D24]
    Push(c, 0x4B095440u);  // 006875A6 push 0x4B095440
    Push(c, c.esi);  // 006875AB push esi
    CallAt(c, R32(0x922C8Cu), 0x006875B2);  // 006875AC call [0x00922C8C]
    Push(c, 0x1Cu);  // 006875B2 push 0x1C
    CallAt(c, R32(0x922928u), 0x006875BA);  // 006875B4 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 006875BA add esp, 0x24
    if (c.eax != c.ebp) {  // 006875BF jz 0x006875F7
        W32(c.eax, 0x7F49F8u);  // 006875C1 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 006875C7 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 006875CE mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 006875D1 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 006875D7 mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 006875DA mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 006875E0 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 006875E3 mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 006875E9 mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 006875EC mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 006875F2 mov [eax+0x18], edx
        goto loc_006875F9;  // 006875F5 jmp 0x006875F9
    }
    c.eax = 0u;  // 006875F7 xor eax, eax
loc_006875F9:
    Push(c, c.ebp);  // 006875F9 push ebp
    Push(c, c.eax);  // 006875FA push eax
    Push(c, c.esi);  // 006875FB push esi
    Push(c, c.ebp);  // 006875FC push ebp
    Push(c, c.ebp);  // 006875FD push ebp
    Push(c, c.ebp);  // 006875FE push ebp
    CallAt(c, R32(0x92216Cu), 0x00687605);  // 006875FF call [0x0092216C]
    c.eax = R32(c.esp + 0x3Cu);  // 00687605 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 00687609 add esp, 0x18
    c.edi = c.edi + 1u;  // 0068760C inc edi
    c.ecx = 0u;  // 0068760D xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 00687611 setl cl
    if (c.ecx != c.ebp) goto loc_00687517;  // 00687616 jnz 0x00687517
loc_0068761C:
    Push(c, 0x815620u);  // 0068761C push 0x815620
    c.ecx = c.esp + 0x14u;  // 00687621 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068762A);  // 00687625 call 0x0011EB50
    Push(c, c.ebp);  // 0068762A push ebp
    c.ecx = c.esp + 0x20u;  // 0068762B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068762F push ecx
    c.eax = 0x2D36ED4Eu;  // 00687630 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00687635 push eax
    c.edx = c.esp + 0x1Cu;  // 00687636 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0068763A push edx
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 0068763B mov byte ptr [esp+0x64], 0x05
    CallAt(c, 0x0011F5D0, 0x00687645);  // 00687640 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00687645 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00687648 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0068764C mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687656);  // 00687651 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00687656 mov ecx, [esp+0x24]
    c.eax = 0u;  // 0068765A xor eax, eax
    c.edi = 0u;  // 0068765C xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00687660 setnle al
    if (c.eax == c.ebp) goto loc_006876F0;  // 00687665 jz 0x006876F0
    goto loc_00687670;  // 0068766B jmp 0x00687670
loc_00687670:
    if (c.edi < c.ecx) {  // 00687672 jnb 0x0068767D
        c.eax = R32(c.esp + 0x1Cu);  // 00687674 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi * 4;  // 00687678 lea eax, [eax+edi*4]
        goto loc_00687695;  // 0068767B jmp 0x00687695
    }
    c.eax = c.edi + 0x1u;  // 0068767D lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00687680 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00687683 push ecx
    Push(c, c.eax);  // 00687684 push eax
    c.ecx = c.esp + 0x24u;  // 00687685 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0068768E);  // 00687689 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 0068768E mov edx, [esp+0x1C]
    c.eax = c.edx + c.edi * 4;  // 00687692 lea eax, [edx+edi*4]
loc_00687695:
    c.eax = R32(c.eax);  // 00687695 mov eax, [eax]
    Push(c, c.ebp);  // 00687697 push ebp
    Push(c, c.eax);  // 00687698 push eax
    CallAt(c, R32(0x922520u), 0x0068769F);  // 00687699 call [0x00922520]
    c.xmm[0] = X86Xmm{};  // 0068769F xorps xmm0, xmm0
    c.esi = c.eax;  // 006876A2 mov esi, eax
    Push(c, c.esi);  // 006876A4 push esi
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006876A5 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006876AB movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006876B1 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922B90u), 0x006876BD);  // 006876B7 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 006876BD add eax, 0x64
    W32(c.esp + 0x20u, c.eax);  // 006876C0 mov [esp+0x20], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006876C4 fild [esp+0x20]
    c.eax = c.esp + 0x4Cu;  // 006876C8 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 006876CC push eax
    FstpF(c, c.esp + 0x24u);  // 006876CD fstp [esp+0x24]
    c.ecx = R32(c.esp + 0x24u);  // 006876D1 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 006876D5 push ecx
    Push(c, c.esi);  // 006876D6 push esi
    CallAt(c, R32(0x922558u), 0x006876DD);  // 006876D7 call [0x00922558]
    c.ecx = R32(c.esp + 0x3Cu);  // 006876DD mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 006876E1 add esp, 0x18
    c.edi = c.edi + 1u;  // 006876E4 inc edi
    c.eax = 0u;  // 006876E5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 006876E9 setl al
    if (c.eax != c.ebp) goto loc_00687670;  // 006876EE jnz 0x00687670
loc_006876F0:
    Push(c, 0x815614u);  // 006876F0 push 0x815614
    c.ecx = c.esp + 0x14u;  // 006876F5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006876FE);  // 006876F9 call 0x0011EB50
    Push(c, c.ebp);  // 006876FE push ebp
    c.edx = c.esp + 0x20u;  // 006876FF lea edx, [esp+0x20]
    Push(c, c.edx);  // 00687703 push edx
    c.eax = 0xD786B4Cu;  // 00687704 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00687709 push eax
    c.eax = c.esp + 0x1Cu;  // 0068770A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068770E push eax
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 0068770F mov byte ptr [esp+0x64], 0x06
    CallAt(c, 0x0011F5D0, 0x00687719);  // 00687714 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00687719 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0068771C lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687720 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x0068772A);  // 00687725 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 0068772A mov eax, [esp+0x24]
    c.ecx = 0u;  // 0068772E xor ecx, ecx
    c.edi = 0u;  // 00687730 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00687734 setnle cl
    if (c.ecx == c.ebp) goto loc_006878AF;  // 00687739 jz 0x006878AF
    SetLow8(c.ebx, 0x8u);  // 0068773F mov bl, 0x08
loc_00687741:
    if (c.edi < c.eax) {  // 00687743 jnb 0x0068774E
        c.ecx = R32(c.esp + 0x1Cu);  // 00687745 mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.edi * 4;  // 00687749 lea eax, [ecx+edi*4]
        goto loc_00687766;  // 0068774C jmp 0x00687766
    }
    c.eax = c.edi + 0x1u;  // 0068774E lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 00687751 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00687754 push edx
    Push(c, c.eax);  // 00687755 push eax
    c.ecx = c.esp + 0x24u;  // 00687756 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0068775F);  // 0068775A call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 0068775F mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi * 4;  // 00687763 lea eax, [eax+edi*4]
loc_00687766:
    c.eax = R32(c.eax);  // 00687766 mov eax, [eax]
    Push(c, c.ebp);  // 00687768 push ebp
    Push(c, c.eax);  // 00687769 push eax
    CallAt(c, R32(0x922520u), 0x00687770);  // 0068776A call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00687770 add esp, 0x08
    Push(c, 0x815604u);  // 00687773 push 0x815604
    c.ecx = c.esp + 0x14u;  // 00687778 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0068777C mov esi, eax
    CallAt(c, 0x0011EB50, 0x00687783);  // 0068777E call 0x0011EB50
    Push(c, c.ecx);  // 00687783 push ecx
    c.edx = c.esp + 0x14u;  // 00687784 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00687788 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068778A mov [esp+0x1C], esp
    Push(c, c.edx);  // 0068778E push edx
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 0068778F mov byte ptr [esp+0x5C], 0x07
    CallAt(c, 0x0011D5E0, 0x00687799);  // 00687794 call 0x0011D5E0
    Push(c, c.esi);  // 00687799 push esi
    CallAt(c, R32(0x922B54u), 0x006877A0);  // 0068779A call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006877A0 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006877A3 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006877A7 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006877B1);  // 006877AC call 0x0011D640
    Push(c, 0x8144F0u);  // 006877B1 push 0x8144F0
    c.ecx = c.esp + 0x18u;  // 006877B6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006877BF);  // 006877BA call 0x0011EB50
    Push(c, c.ecx);  // 006877BF push ecx
    c.eax = c.esp + 0x18u;  // 006877C0 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 006877C4 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006877C6 mov [esp+0x1C], esp
    Push(c, c.eax);  // 006877CA push eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 006877CB mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D5E0, 0x006877D4);  // 006877CF call 0x0011D5E0
    Push(c, c.esi);  // 006877D4 push esi
    CallAt(c, R32(0x922C1Cu), 0x006877DB);  // 006877D5 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 006877DB add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006877DE lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006877E2 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006877EC);  // 006877E7 call 0x0011D640
    Push(c, c.ebp);  // 006877EC push ebp
    Push(c, c.esi);  // 006877ED push esi
    CallAt(c, R32(0x922D24u), 0x006877F4);  // 006877EE call [0x00922D24]
    Push(c, 0x3EB33333u);  // 006877F4 push 0x3EB33333
    Push(c, c.esi);  // 006877F9 push esi
    CallAt(c, R32(0x922C5Cu), 0x00687800);  // 006877FA call [0x00922C5C]
    Push(c, 0x42000000u);  // 00687800 push 0x42000000
    Push(c, c.esi);  // 00687805 push esi
    CallAt(c, R32(0x922DF4u), 0x0068780C);  // 00687806 call [0x00922DF4]
    Push(c, 0x1Cu);  // 0068780C push 0x1C
    CallAt(c, R32(0x922928u), 0x00687814);  // 0068780E call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00687814 add esp, 0x1C
    if (c.eax != c.ebp) {  // 00687819 jz 0x00687851
        W32(c.eax, 0x7F49F8u);  // 0068781B mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 00687821 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 00687828 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 0068782B mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 00687831 mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 00687834 mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 0068783A mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 0068783D mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 00687843 mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 00687846 mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 0068784C mov [eax+0x18], edx
        goto loc_00687853;  // 0068784F jmp 0x00687853
    }
    c.eax = 0u;  // 00687851 xor eax, eax
loc_00687853:
    Push(c, c.ebp);  // 00687853 push ebp
    Push(c, c.eax);  // 00687854 push eax
    Push(c, c.esi);  // 00687855 push esi
    Push(c, c.ebp);  // 00687856 push ebp
    Push(c, c.ebp);  // 00687857 push ebp
    Push(c, c.ebp);  // 00687858 push ebp
    CallAt(c, R32(0x92216Cu), 0x0068785F);  // 00687859 call [0x0092216C]
    Push(c, 0xCu);  // 0068785F push 0x0C
    CallAt(c, R32(0x922928u), 0x00687867);  // 00687861 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00687867 add esp, 0x1C
    if (c.eax != c.ebp) {  // 0068786C jz 0x00687880
        W32(c.eax, 0x7F5BA0u);  // 0068786E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67CA80u);  // 00687874 mov dword ptr [eax+0x04], 0x67CA80
        W32(c.eax + 0x8u, c.esi);  // 0068787B mov [eax+0x08], esi
        goto loc_00687882;  // 0068787E jmp 0x00687882
    }
    c.eax = 0u;  // 00687880 xor eax, eax
loc_00687882:
    Push(c, c.ebp);  // 00687882 push ebp
    Push(c, c.eax);  // 00687883 push eax
    Push(c, c.esi);  // 00687884 push esi
    Push(c, c.ebp);  // 00687885 push ebp
    Push(c, c.ebp);  // 00687886 push ebp
    Push(c, c.ebp);  // 00687887 push ebp
    CallAt(c, R32(0x92216Cu), 0x0068788E);  // 00687888 call [0x0092216C]
    Push(c, 0x3E4CCCCDu);  // 0068788E push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00687898);  // 00687893 call 0x0011E4F0
    c.eax = R32(c.esp + 0x40u);  // 00687898 mov eax, [esp+0x40]
    c.esp = c.esp + 0x1Cu;  // 0068789C add esp, 0x1C
    c.edi = c.edi + 1u;  // 0068789F inc edi
    c.ecx = 0u;  // 006878A0 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 006878A4 setl cl
    if (c.ecx != c.ebp) goto loc_00687741;  // 006878A9 jnz 0x00687741
loc_006878AF:
    c.ecx = R32(0x921F4Cu);  // 006878AF mov ecx, [0x00921F4C]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8B7u)));  // 006878B5 mov al, byte ptr [ecx+0x8B7]
    if ((c.eax & 0xFF) == 0) {  // 006878BD jnz 0x006878D9
        c.eax = 0xFDEB6703u;  // 006878BF mov eax, 0xFDEB6703
        Push(c, c.eax);  // 006878C4 push eax
        Push(c, c.ecx);  // 006878C5 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 006878C6 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 006878C9 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 006878CB mov [esp+0x20], esp
        W32(c.eax, c.ecx);  // 006878CF mov [eax], ecx
        CallAt(c, 0x0011E570, 0x006878D6);  // 006878D1 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006878D6 add esp, 0x08
    }
    Push(c, 0x8144F0u);  // 006878D9 push 0x8144F0
    c.ecx = c.esp + 0x18u;  // 006878DE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006878E7);  // 006878E2 call 0x0011EB50
    Push(c, c.ebp);  // 006878E7 push ebp
    c.edx = c.esp + 0x2Cu;  // 006878E8 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006878EC push edx
    c.eax = 0x2D36ED4Eu;  // 006878ED mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006878F2 push eax
    c.eax = c.esp + 0x20u;  // 006878F3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006878F7 push eax
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 006878F8 mov byte ptr [esp+0x64], 0x09
    CallAt(c, 0x0011F5D0, 0x00687902);  // 006878FD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00687902 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00687905 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687909 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687913);  // 0068790E call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 00687913 mov ecx, [esp+0x30]
    c.eax = 0u;  // 00687917 xor eax, eax
    c.edi = 0u;  // 00687919 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0068791D setnle al
    if (c.eax == c.ebp) goto loc_00687978;  // 00687922 jz 0x00687978
loc_00687924:
    if (c.edi < c.ecx) {  // 00687926 jnb 0x00687931
        c.ecx = R32(c.esp + 0x28u);  // 00687928 mov ecx, [esp+0x28]
        c.ebp = c.ecx + c.edi * 4;  // 0068792C lea ebp, [ecx+edi*4]
        goto loc_00687949;  // 0068792F jmp 0x00687949
    }
    c.eax = c.edi + 0x1u;  // 00687931 lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 00687934 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00687937 push edx
    Push(c, c.eax);  // 00687938 push eax
    c.ecx = c.esp + 0x30u;  // 00687939 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00687942);  // 0068793D call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 00687942 mov eax, [esp+0x28]
    c.ebp = c.eax + c.edi * 4;  // 00687946 lea ebp, [eax+edi*4]
loc_00687949:
    c.ecx = c.esp + 0x18u;  // 00687949 lea ecx, [esp+0x18]
    Push(c, 0x7F64F4u);  // 0068794D push 0x7F64F4
    Push(c, c.ecx);  // 00687952 push ecx
    CallAt(c, 0x0011D890, 0x00687958);  // 00687953 call 0x0011D890
    c.eax = R32(c.eax);  // 00687958 mov eax, [eax]
    c.ecx = R32(c.ebp);  // 0068795A mov ecx, [ebp]
    Push(c, c.eax);  // 0068795D push eax
    Push(c, c.ecx);  // 0068795E push ecx
    CallAt(c, R32(0x9221A4u), 0x00687965);  // 0068795F call [0x009221A4]
    c.ecx = R32(c.esp + 0x40u);  // 00687965 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x10u;  // 00687969 add esp, 0x10
    c.edi = c.edi + 1u;  // 0068796C inc edi
    c.eax = 0u;  // 0068796D xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 00687971 setl al
    if (c.eax != 0) goto loc_00687924;  // 00687976 jnz 0x00687924
loc_00687978:
    c.edx = R32(0x921F4Cu);  // 00687978 mov edx, [0x00921F4C]
    W32(c.edx + 0x158u, 0x2u);  // 0068797E mov dword ptr [edx+0x158], 0x02
    c.eax = R32(0x921F4Cu);  // 00687988 mov eax, [0x00921F4C]
    W8(c.eax + 0x8F0u, uint8_t(0x1u));  // 0068798D mov byte ptr [eax+0x8F0], 0x01
    c.ecx = R32(0x921F4Cu);  // 00687994 mov ecx, [0x00921F4C]
    W32(c.ecx + 0xF8u, 0x0u);  // 0068799A mov dword ptr [ecx+0xF8], 0x00
    Push(c, 0x832084u);  // 006879A4 push 0x832084
    c.ecx = c.esp + 0x18u;  // 006879A9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006879B2);  // 006879AD call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 006879B2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006879B6 push edx
    c.eax = c.esp + 0x38u;  // 006879B7 lea eax, [esp+0x38]
    Push(c, c.eax);  // 006879BB push eax
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 006879BC mov byte ptr [esp+0x5C], 0x0A
    CallAt(c, R32(0x9223D0u), 0x006879C7);  // 006879C1 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 006879C7 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006879CA lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006879CE mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006879D8);  // 006879D3 call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 006879D8 mov eax, [esp+0x3C]
    c.ecx = 0u;  // 006879DC xor ecx, ecx
    c.edi = 0u;  // 006879DE xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006879E2 setnle cl
    if (c.ecx == 0) goto loc_00687A49;  // 006879E7 jz 0x00687A49
    c.esp = c.esp;  // 006879E9 lea esp, [esp]
loc_006879F0:
    if (c.edi < c.eax) {  // 006879F2 jnb 0x006879FD
        c.ecx = R32(c.esp + 0x34u);  // 006879F4 mov ecx, [esp+0x34]
        c.eax = c.ecx + c.edi * 4;  // 006879F8 lea eax, [ecx+edi*4]
        goto loc_00687A15;  // 006879FB jmp 0x00687A15
    }
    c.eax = c.edi + 0x1u;  // 006879FD lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 00687A00 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00687A03 push edx
    Push(c, c.eax);  // 00687A04 push eax
    c.ecx = c.esp + 0x3Cu;  // 00687A05 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x00687A0E);  // 00687A09 call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 00687A0E mov eax, [esp+0x34]
    c.eax = c.eax + c.edi * 4;  // 00687A12 lea eax, [eax+edi*4]
loc_00687A15:
    c.edx = R32(c.eax);  // 00687A15 mov edx, [eax]
    Push(c, c.ecx);  // 00687A17 push ecx
    c.ecx = c.esp;  // 00687A18 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687A1A mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 00687A1E mov [ecx], edx
    CallAt(c, 0x001929D0, 0x00687A25);  // 00687A20 call 0x001929D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00687A25 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00687A27 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00687A2C jz 0x00687A39
        c.eax = R32(0x921F4Cu);  // 00687A2E mov eax, [0x00921F4C]
        W32(c.eax + 0xF8u, R32(c.eax + 0xF8u) + 1u);  // 00687A33 inc [eax+0xF8]
    }
    c.eax = R32(c.esp + 0x3Cu);  // 00687A39 mov eax, [esp+0x3C]
    c.edi = c.edi + 1u;  // 00687A3D inc edi
    c.ecx = 0u;  // 00687A3E xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 00687A42 setl cl
    if (c.ecx != 0) goto loc_006879F0;  // 00687A47 jnz 0x006879F0
loc_00687A49:
    Push(c, 0x81563Cu);  // 00687A49 push 0x81563C
    c.ecx = c.esp + 0x18u;  // 00687A4E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00687A57);  // 00687A52 call 0x0011EB50
    Push(c, 0x0u);  // 00687A57 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 00687A59 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00687A5D push ecx
    c.eax = 0x2D36ED4Eu;  // 00687A5E mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00687A63 push eax
    c.edx = c.esp + 0x20u;  // 00687A64 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00687A68 push edx
    W8(c.esp + 0x64u, uint8_t(0xBu));  // 00687A69 mov byte ptr [esp+0x64], 0x0B
    CallAt(c, 0x0011F5D0, 0x00687A73);  // 00687A6E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00687A73 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00687A76 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687A7A mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687A84);  // 00687A7F call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 00687A84 mov ecx, [esp+0x30]
    c.eax = 0u;  // 00687A88 xor eax, eax
    c.ebp = 0u;  // 00687A8A xor ebp, ebp
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00687A8E setnle al
    if (c.eax == 0) goto loc_00687B7F;  // 00687A93 jz 0x00687B7F
    c.esp = c.esp;  // 00687A99 lea esp, [esp]
loc_00687AA0:
    if (c.ebp < c.ecx) {  // 00687AA2 jnb 0x00687AAD
        c.eax = R32(c.esp + 0x28u);  // 00687AA4 mov eax, [esp+0x28]
        c.edi = c.eax + c.ebp * 4;  // 00687AA8 lea edi, [eax+ebp*4]
        goto loc_00687AC5;  // 00687AAB jmp 0x00687AC5
    }
    c.eax = c.ebp + 0x1u;  // 00687AAD lea eax, [ebp+0x01]
    c.ecx = c.eax + 0x3u;  // 00687AB0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00687AB3 push ecx
    Push(c, c.eax);  // 00687AB4 push eax
    c.ecx = c.esp + 0x30u;  // 00687AB5 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00687ABE);  // 00687AB9 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 00687ABE mov edx, [esp+0x28]
    c.edi = c.edx + c.ebp * 4;  // 00687AC2 lea edi, [edx+ebp*4]
loc_00687AC5:
    c.eax = c.esp + 0x18u;  // 00687AC5 lea eax, [esp+0x18]
    Push(c, 0x7F64F4u);  // 00687AC9 push 0x7F64F4
    Push(c, c.eax);  // 00687ACE push eax
    CallAt(c, 0x0011D890, 0x00687AD4);  // 00687ACF call 0x0011D890
    c.eax = R32(c.eax);  // 00687AD4 mov eax, [eax]
    c.ecx = R32(c.edi);  // 00687AD6 mov ecx, [edi]
    Push(c, c.eax);  // 00687AD8 push eax
    Push(c, c.ecx);  // 00687AD9 push ecx
    CallAt(c, R32(0x9221A4u), 0x00687AE0);  // 00687ADA call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 00687AE0 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x158u);  // 00687AE6 mov eax, [ecx+0x158]
    c.eax = c.eax - R32(c.ecx + 0xF8u);  // 00687AEC sub eax, [ecx+0xF8]
    c.edx = 0u;  // 00687AF2 xor edx, edx
    c.esp = c.esp + 0x10u;  // 00687AF4 add esp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00687AF9 setnle dl
    c.eax = c.edx;  // 00687AFC mov eax, edx
    if (c.eax == 0) goto loc_00687B5A;  // 00687B00 jz 0x00687B5A
    Push(c, c.ecx);  // 00687B02 push ecx
    c.eax = c.esp;  // 00687B03 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00687B05 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00687B09 mov [eax], esi
    CallAt(c, 0x001929D0, 0x00687B10);  // 00687B0B call 0x001929D0
    W8(c.eax, uint8_t(0x1u));  // 00687B10 mov byte ptr [eax], 0x01
    c.eax = R32(0x921F4Cu);  // 00687B13 mov eax, [0x00921F4C]
    c.edx = R32(c.eax + 0xF8u);  // 00687B18 mov edx, [eax+0xF8]
    c.esp = c.esp + 0x4u;  // 00687B1E add esp, 0x04
    c.edx = c.edx + 1u;  // 00687B21 inc edx
    W32(c.eax + 0xF8u, c.edx);  // 00687B22 mov [eax+0xF8], edx
    c.eax = R32(0x921F4Cu);  // 00687B28 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00687B2F jz 0x00687B36
        c.ecx = c.eax + 0x4u;  // 00687B31 lea ecx, [eax+0x04]
        goto loc_00687B38;  // 00687B34 jmp 0x00687B38
    }
    c.ecx = 0u;  // 00687B36 xor ecx, ecx
loc_00687B38:
    Push(c, c.ecx);  // 00687B38 push ecx
    c.eax = c.esp;  // 00687B39 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00687B3B mov [esp+0x18], esp
    Push(c, c.ecx);  // 00687B3F push ecx
    W32(c.eax, c.esi);  // 00687B40 mov [eax], esi
    c.ecx = R32(c.ecx);  // 00687B42 mov ecx, [ecx]
    c.eax = c.esp;  // 00687B44 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687B46 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00687B4A mov [eax], ecx
    CallAt(c, 0x00662250, 0x00687B51);  // 00687B4C call 0x00662250
    c.ecx = R32(0x921F4Cu);  // 00687B51 mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00687B57 add esp, 0x08
loc_00687B5A:
    c.ecx = R32(c.ecx + 0x8E8u);  // 00687B5A mov ecx, [ecx+0x8E8]
    Push(c, c.ecx);  // 00687B60 push ecx
    Push(c, c.esi);  // 00687B61 push esi
    CallAt(c, R32(0x92268Cu), 0x00687B68);  // 00687B62 call [0x0092268C]
    c.ecx = R32(c.esp + 0x38u);  // 00687B68 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 00687B6C add esp, 0x08
    c.ebp = c.ebp + 1u;  // 00687B6F inc ebp
    c.eax = 0u;  // 00687B70 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.ecx)) ? 1u : 0u);  // 00687B74 setl al
    if (c.eax != 0) goto loc_00687AA0;  // 00687B79 jnz 0x00687AA0
loc_00687B7F:
    c.eax = R32(0x921F4Cu);  // 00687B7F mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00687B86 jz 0x00687B8D
        c.eax = c.eax + 0x4u;  // 00687B88 add eax, 0x04
        goto loc_00687B8F;  // 00687B8B jmp 0x00687B8F
    }
    c.eax = 0u;  // 00687B8D xor eax, eax
loc_00687B8F:
    LoadSS(c, 0, R32(0x83EF10u));  // 00687B8F movss xmm0, dword ptr [0x0083EF10]
    c.esi = R32(c.eax);  // 00687B97 mov esi, [eax]
    Push(c, 0x10u);  // 00687B99 push 0x10
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00687B9B movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x00687BA7);  // 00687BA1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00687BA7 add esp, 0x04
    ua = c.eax;
    c.ebp = 0x678530u;  // 00687BAC mov ebp, 0x678530
    if (ua != 0) {  // 00687BB1 jz 0x00687BC8
        c.edx = R32(c.esp + 0x14u);  // 00687BB3 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 00687BB7 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, c.ebp);  // 00687BBD mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00687BC0 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 00687BC3 mov [eax+0x0C], edx
        goto loc_00687BCA;  // 00687BC6 jmp 0x00687BCA
    }
    c.eax = 0u;  // 00687BC8 xor eax, eax
loc_00687BCA:
    Push(c, 0x0u);  // 00687BCA push 0x00
    Push(c, c.eax);  // 00687BCC push eax
    Push(c, c.esi);  // 00687BCD push esi
    Push(c, 0x0u);  // 00687BCE push 0x00
    Push(c, 0x0u);  // 00687BD0 push 0x00
    Push(c, 0x0u);  // 00687BD2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00687BDA);  // 00687BD4 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00687BDA mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00687BDF add esp, 0x18
    if (c.eax != 0) {  // 00687BE4 jz 0x00687BEB
        c.esi = c.eax + 0x4u;  // 00687BE6 lea esi, [eax+0x04]
        goto loc_00687BED;  // 00687BE9 jmp 0x00687BED
    }
    c.esi = 0u;  // 00687BEB xor esi, esi
loc_00687BED:
    Push(c, c.ecx);  // 00687BED push ecx
    c.ecx = c.esp;  // 00687BEE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687BF0 mov [esp+0x1C], esp
    Push(c, 0x814EF8u);  // 00687BF4 push 0x814EF8
    CallAt(c, 0x0011EB50, 0x00687BFE);  // 00687BF9 call 0x0011EB50
    Push(c, c.ecx);  // 00687BFE push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00687BFF mov [esp+0x1C], esp
    c.eax = c.esp;  // 00687C03 mov eax, esp
    Push(c, c.ecx);  // 00687C05 push ecx
    c.ecx = c.esp;  // 00687C06 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00687C08 mov [esp+0x20], esp
    Push(c, 0x8144F0u);  // 00687C0C push 0x8144F0
    W8(c.esp + 0x64u, uint8_t(0xCu));  // 00687C11 mov byte ptr [esp+0x64], 0x0C
    W32(c.eax, 0x5u);  // 00687C16 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x00687C21);  // 00687C1C call 0x0011EB50
    Push(c, c.ecx);  // 00687C21 push ecx
    c.ecx = R32(c.esi);  // 00687C22 mov ecx, [esi]
    c.eax = c.esp;  // 00687C24 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00687C26 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00687C2A mov [eax], ecx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00687C2C mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0067A560, 0x00687C36);  // 00687C31 call 0x0067A560
    c.eax = R32(c.esp + 0x34u);  // 00687C36 mov eax, [esp+0x34]
    c.ecx = 0u;  // 00687C3A xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 00687C3C add esp, 0x10
    c.edi = 0u;  // 00687C3F xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00687C43 setnle cl
    if (c.ecx == 0) goto loc_00687D68;  // 00687C48 jz 0x00687D68
    SetLow8(c.ebx, 0xEu);  // 00687C4E mov bl, 0x0E
loc_00687C50:
    if (c.edi >= c.eax) {  // 00687C52 jb 0x00687C65
        c.eax = c.edi + 0x1u;  // 00687C54 lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 00687C57 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00687C5A push ecx
        Push(c, c.eax);  // 00687C5B push eax
        c.ecx = c.esp + 0x24u;  // 00687C5C lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00687C65);  // 00687C60 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x1Cu);  // 00687C65 mov edx, [esp+0x1C]
    c.eax = c.edx + c.edi * 4;  // 00687C69 lea eax, [edx+edi*4]
    c.eax = R32(c.eax);  // 00687C6C mov eax, [eax]
    Push(c, 0x0u);  // 00687C6E push 0x00
    Push(c, c.eax);  // 00687C70 push eax
    CallAt(c, R32(0x922520u), 0x00687C77);  // 00687C71 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00687C77 add esp, 0x08
    Push(c, 0x815604u);  // 00687C7A push 0x815604
    c.ecx = c.esp + 0x18u;  // 00687C7F lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00687C83 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00687C8A);  // 00687C85 call 0x0011EB50
    Push(c, c.ecx);  // 00687C8A push ecx
    c.eax = c.esp + 0x18u;  // 00687C8B lea eax, [esp+0x18]
    c.ecx = c.esp;  // 00687C8F mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687C91 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00687C95 push eax
    W8(c.esp + 0x5Cu, uint8_t(0xDu));  // 00687C96 mov byte ptr [esp+0x5C], 0x0D
    CallAt(c, 0x0011D5E0, 0x00687CA0);  // 00687C9B call 0x0011D5E0
    Push(c, c.esi);  // 00687CA0 push esi
    CallAt(c, R32(0x922B54u), 0x00687CA7);  // 00687CA1 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00687CA7 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00687CAA lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687CAE mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687CB8);  // 00687CB3 call 0x0011D640
    Push(c, 0x8144F0u);  // 00687CB8 push 0x8144F0
    c.ecx = c.esp + 0x14u;  // 00687CBD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00687CC6);  // 00687CC1 call 0x0011EB50
    Push(c, c.ecx);  // 00687CC6 push ecx
    c.edx = c.esp + 0x14u;  // 00687CC7 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00687CCB mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687CCD mov [esp+0x1C], esp
    Push(c, c.edx);  // 00687CD1 push edx
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00687CD2 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D5E0, 0x00687CDB);  // 00687CD6 call 0x0011D5E0
    Push(c, c.esi);  // 00687CDB push esi
    CallAt(c, R32(0x922C1Cu), 0x00687CE2);  // 00687CDC call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00687CE2 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00687CE5 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687CE9 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687CF3);  // 00687CEE call 0x0011D640
    Push(c, 0x0u);  // 00687CF3 push 0x00
    Push(c, c.esi);  // 00687CF5 push esi
    CallAt(c, R32(0x922D24u), 0x00687CFC);  // 00687CF6 call [0x00922D24]
    Push(c, 0x42000000u);  // 00687CFC push 0x42000000
    Push(c, c.esi);  // 00687D01 push esi
    CallAt(c, R32(0x922DF4u), 0x00687D08);  // 00687D02 call [0x00922DF4]
    Push(c, 0x3EB33333u);  // 00687D08 push 0x3EB33333
    Push(c, c.esi);  // 00687D0D push esi
    CallAt(c, R32(0x922C5Cu), 0x00687D14);  // 00687D0E call [0x00922C5C]
    Push(c, 0xCu);  // 00687D14 push 0x0C
    CallAt(c, R32(0x922928u), 0x00687D1C);  // 00687D16 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00687D1C add esp, 0x1C
    if (c.eax != 0) {  // 00687D21 jz 0x00687D35
        W32(c.eax, 0x7F5BA0u);  // 00687D23 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67CA80u);  // 00687D29 mov dword ptr [eax+0x04], 0x67CA80
        W32(c.eax + 0x8u, c.esi);  // 00687D30 mov [eax+0x08], esi
        goto loc_00687D37;  // 00687D33 jmp 0x00687D37
    }
    c.eax = 0u;  // 00687D35 xor eax, eax
loc_00687D37:
    Push(c, 0x0u);  // 00687D37 push 0x00
    Push(c, c.eax);  // 00687D39 push eax
    Push(c, c.esi);  // 00687D3A push esi
    Push(c, 0x0u);  // 00687D3B push 0x00
    Push(c, 0x0u);  // 00687D3D push 0x00
    Push(c, 0x0u);  // 00687D3F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00687D47);  // 00687D41 call [0x0092216C]
    Push(c, 0x3E4CCCCDu);  // 00687D47 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00687D51);  // 00687D4C call 0x0011E4F0
    c.eax = R32(c.esp + 0x40u);  // 00687D51 mov eax, [esp+0x40]
    c.esp = c.esp + 0x1Cu;  // 00687D55 add esp, 0x1C
    c.edi = c.edi + 1u;  // 00687D58 inc edi
    c.ecx = 0u;  // 00687D59 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 00687D5D setl cl
    if (c.ecx != 0) goto loc_00687C50;  // 00687D62 jnz 0x00687C50
loc_00687D68:
    c.eax = R32(0x921F4Cu);  // 00687D68 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00687D6F jz 0x00687D76
        c.eax = c.eax + 0x4u;  // 00687D71 add eax, 0x04
        goto loc_00687D78;  // 00687D74 jmp 0x00687D78
    }
    c.eax = 0u;  // 00687D76 xor eax, eax
loc_00687D78:
    LoadSS(c, 0, R32(0x83EF10u));  // 00687D78 movss xmm0, dword ptr [0x0083EF10]
    c.esi = R32(c.eax);  // 00687D80 mov esi, [eax]
    Push(c, 0x10u);  // 00687D82 push 0x10
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00687D84 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x00687D90);  // 00687D8A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00687D90 add esp, 0x04
    if (c.eax != 0) {  // 00687D95 jz 0x00687DAC
        c.ecx = R32(c.esp + 0x14u);  // 00687D97 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 00687D9B mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, c.ebp);  // 00687DA1 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00687DA4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00687DA7 mov [eax+0x0C], ecx
        goto loc_00687DAE;  // 00687DAA jmp 0x00687DAE
    }
    c.eax = 0u;  // 00687DAC xor eax, eax
loc_00687DAE:
    Push(c, 0x0u);  // 00687DAE push 0x00
    Push(c, c.eax);  // 00687DB0 push eax
    Push(c, c.esi);  // 00687DB1 push esi
    Push(c, 0x0u);  // 00687DB2 push 0x00
    Push(c, 0x0u);  // 00687DB4 push 0x00
    Push(c, 0x0u);  // 00687DB6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00687DBE);  // 00687DB8 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00687DBE mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00687DC3 add esp, 0x18
    if (c.eax != 0) {  // 00687DC8 jz 0x00687DCF
        c.esi = c.eax + 0x4u;  // 00687DCA lea esi, [eax+0x04]
        goto loc_00687DD1;  // 00687DCD jmp 0x00687DD1
    }
    c.esi = 0u;  // 00687DCF xor esi, esi
loc_00687DD1:
    Push(c, c.ecx);  // 00687DD1 push ecx
    c.ecx = c.esp;  // 00687DD2 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687DD4 mov [esp+0x1C], esp
    Push(c, 0x814EF8u);  // 00687DD8 push 0x814EF8
    CallAt(c, 0x0011EB50, 0x00687DE2);  // 00687DDD call 0x0011EB50
    Push(c, c.ecx);  // 00687DE2 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00687DE3 mov [esp+0x1C], esp
    c.eax = c.esp;  // 00687DE7 mov eax, esp
    Push(c, c.ecx);  // 00687DE9 push ecx
    c.ecx = c.esp;  // 00687DEA mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00687DEC mov [esp+0x20], esp
    Push(c, 0x8144F0u);  // 00687DF0 push 0x8144F0
    W8(c.esp + 0x64u, uint8_t(0xFu));  // 00687DF5 mov byte ptr [esp+0x64], 0x0F
    W32(c.eax, 0x5u);  // 00687DFA mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x00687E05);  // 00687E00 call 0x0011EB50
    c.edx = R32(c.esi);  // 00687E05 mov edx, [esi]
    Push(c, c.ecx);  // 00687E07 push ecx
    c.eax = c.esp;  // 00687E08 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00687E0A mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00687E0E mov [eax], edx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00687E10 mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0067A560, 0x00687E1A);  // 00687E15 call 0x0067A560
    c.esp = c.esp + 0x10u;  // 00687E1A add esp, 0x10
    Push(c, 0x8155F8u);  // 00687E1D push 0x8155F8
    c.ecx = c.esp + 0x18u;  // 00687E22 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00687E2B);  // 00687E26 call 0x0011EB50
    Push(c, 0x0u);  // 00687E2B push 0x00
    c.ecx = c.esp + 0x20u;  // 00687E2D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00687E31 push ecx
    c.eax = 0xD786B4Cu;  // 00687E32 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00687E37 push eax
    c.edx = c.esp + 0x20u;  // 00687E38 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00687E3C push edx
    W8(c.esp + 0x64u, uint8_t(0x10u));  // 00687E3D mov byte ptr [esp+0x64], 0x10
    CallAt(c, 0x0011F5D0, 0x00687E47);  // 00687E42 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00687E47 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00687E4A lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687E4E mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687E58);  // 00687E53 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00687E58 mov eax, [esp+0x24]
    c.ecx = 0u;  // 00687E5C xor ecx, ecx
    c.edi = 0u;  // 00687E5E xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00687E62 setnle cl
    if (c.ecx == 0) goto loc_00687F85;  // 00687E67 jz 0x00687F85
    SetLow8(c.ebx, 0x12u);  // 00687E6D mov bl, 0x12
    c.ebp = 0x67CA80u;  // 00687E6F mov ebp, 0x67CA80
loc_00687E74:
    if (c.edi < c.eax) {  // 00687E76 jnb 0x00687E81
        c.eax = R32(c.esp + 0x1Cu);  // 00687E78 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi * 4;  // 00687E7C lea eax, [eax+edi*4]
        goto loc_00687E99;  // 00687E7F jmp 0x00687E99
    }
    c.eax = c.edi + 0x1u;  // 00687E81 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00687E84 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00687E87 push ecx
    Push(c, c.eax);  // 00687E88 push eax
    c.ecx = c.esp + 0x24u;  // 00687E89 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00687E92);  // 00687E8D call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00687E92 mov edx, [esp+0x1C]
    c.eax = c.edx + c.edi * 4;  // 00687E96 lea eax, [edx+edi*4]
loc_00687E99:
    c.eax = R32(c.eax);  // 00687E99 mov eax, [eax]
    Push(c, 0x0u);  // 00687E9B push 0x00
    Push(c, c.eax);  // 00687E9D push eax
    CallAt(c, R32(0x922520u), 0x00687EA4);  // 00687E9E call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00687EA4 add esp, 0x08
    Push(c, 0x8155E8u);  // 00687EA7 push 0x8155E8
    c.ecx = c.esp + 0x18u;  // 00687EAC lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00687EB0 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00687EB7);  // 00687EB2 call 0x0011EB50
    Push(c, c.ecx);  // 00687EB7 push ecx
    c.eax = c.esp + 0x18u;  // 00687EB8 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 00687EBC mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687EBE mov [esp+0x1C], esp
    Push(c, c.eax);  // 00687EC2 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x11u));  // 00687EC3 mov byte ptr [esp+0x5C], 0x11
    CallAt(c, 0x0011D5E0, 0x00687ECD);  // 00687EC8 call 0x0011D5E0
    Push(c, c.esi);  // 00687ECD push esi
    CallAt(c, R32(0x922B54u), 0x00687ED4);  // 00687ECE call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00687ED4 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00687ED7 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687EDB mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687EE5);  // 00687EE0 call 0x0011D640
    Push(c, 0x8144DCu);  // 00687EE5 push 0x8144DC
    c.ecx = c.esp + 0x14u;  // 00687EEA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00687EF3);  // 00687EEE call 0x0011EB50
    Push(c, c.ecx);  // 00687EF3 push ecx
    c.edx = c.esp + 0x14u;  // 00687EF4 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00687EF8 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687EFA mov [esp+0x1C], esp
    Push(c, c.edx);  // 00687EFE push edx
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00687EFF mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D5E0, 0x00687F08);  // 00687F03 call 0x0011D5E0
    Push(c, c.esi);  // 00687F08 push esi
    CallAt(c, R32(0x922C1Cu), 0x00687F0F);  // 00687F09 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00687F0F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00687F12 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687F16 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687F20);  // 00687F1B call 0x0011D640
    Push(c, 0x0u);  // 00687F20 push 0x00
    Push(c, c.esi);  // 00687F22 push esi
    CallAt(c, R32(0x922D24u), 0x00687F29);  // 00687F23 call [0x00922D24]
    Push(c, 0x42000000u);  // 00687F29 push 0x42000000
    Push(c, c.esi);  // 00687F2E push esi
    CallAt(c, R32(0x922DF4u), 0x00687F35);  // 00687F2F call [0x00922DF4]
    Push(c, 0xCu);  // 00687F35 push 0x0C
    CallAt(c, R32(0x922928u), 0x00687F3D);  // 00687F37 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00687F3D add esp, 0x14
    if (c.eax != 0) {  // 00687F42 jz 0x00687F52
        W32(c.eax, 0x7F5BA0u);  // 00687F44 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00687F4A mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00687F4D mov [eax+0x08], esi
        goto loc_00687F54;  // 00687F50 jmp 0x00687F54
    }
    c.eax = 0u;  // 00687F52 xor eax, eax
loc_00687F54:
    Push(c, 0x0u);  // 00687F54 push 0x00
    Push(c, c.eax);  // 00687F56 push eax
    Push(c, c.esi);  // 00687F57 push esi
    Push(c, 0x0u);  // 00687F58 push 0x00
    Push(c, 0x0u);  // 00687F5A push 0x00
    Push(c, 0x0u);  // 00687F5C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00687F64);  // 00687F5E call [0x0092216C]
    Push(c, 0x3E4CCCCDu);  // 00687F64 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00687F6E);  // 00687F69 call 0x0011E4F0
    c.eax = R32(c.esp + 0x40u);  // 00687F6E mov eax, [esp+0x40]
    c.esp = c.esp + 0x1Cu;  // 00687F72 add esp, 0x1C
    c.edi = c.edi + 1u;  // 00687F75 inc edi
    c.ecx = 0u;  // 00687F76 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 00687F7A setl cl
    if (c.ecx != 0) goto loc_00687E74;  // 00687F7F jnz 0x00687E74
loc_00687F85:
    c.eax = R32(0x921F4Cu);  // 00687F85 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00687F8C jz 0x00687F93
        c.esi = c.eax + 0x4u;  // 00687F8E lea esi, [eax+0x04]
        goto loc_00687F95;  // 00687F91 jmp 0x00687F95
    }
    c.esi = 0u;  // 00687F93 xor esi, esi
loc_00687F95:
    Push(c, c.ecx);  // 00687F95 push ecx
    c.ecx = c.esp;  // 00687F96 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687F98 mov [esp+0x1C], esp
    Push(c, 0x8155DCu);  // 00687F9C push 0x8155DC
    CallAt(c, 0x0011EB50, 0x00687FA6);  // 00687FA1 call 0x0011EB50
    Push(c, c.ecx);  // 00687FA6 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00687FA7 mov [esp+0x1C], esp
    c.eax = c.esp;  // 00687FAB mov eax, esp
    Push(c, c.ecx);  // 00687FAD push ecx
    c.ecx = c.esp;  // 00687FAE mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00687FB0 mov [esp+0x20], esp
    Push(c, 0x8144DCu);  // 00687FB4 push 0x8144DC
    W8(c.esp + 0x64u, uint8_t(0x13u));  // 00687FB9 mov byte ptr [esp+0x64], 0x13
    W32(c.eax, 0x5u);  // 00687FBE mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x00687FC9);  // 00687FC4 call 0x0011EB50
    Push(c, c.ecx);  // 00687FC9 push ecx
    c.ecx = R32(c.esi);  // 00687FCA mov ecx, [esi]
    c.eax = c.esp;  // 00687FCC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00687FCE mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00687FD2 mov [eax], ecx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00687FD4 mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0067A560, 0x00687FDE);  // 00687FD9 call 0x0067A560
    c.eax = R32(c.esp + 0x34u);  // 00687FDE mov eax, [esp+0x34]
    c.ecx = 0u;  // 00687FE2 xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 00687FE4 add esp, 0x10
    c.edi = 0u;  // 00687FE7 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00687FEB setnle cl
    if (c.ecx == 0) goto loc_00688114;  // 00687FF0 jz 0x00688114
    SetLow8(c.ebx, 0x15u);  // 00687FF6 mov bl, 0x15
    c.ebp = 0x67CA80u;  // 00687FF8 mov ebp, 0x67CA80
    c.ecx = c.ecx;  // 00687FFD lea ecx, [ecx]
loc_00688000:
    if (c.edi >= c.eax) {  // 00688002 jb 0x00688015
        c.eax = c.edi + 0x1u;  // 00688004 lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 00688007 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0068800A push ecx
        Push(c, c.eax);  // 0068800B push eax
        c.ecx = c.esp + 0x24u;  // 0068800C lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00688015);  // 00688010 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x1Cu);  // 00688015 mov edx, [esp+0x1C]
    c.eax = c.edx + c.edi * 4;  // 00688019 lea eax, [edx+edi*4]
    c.eax = R32(c.eax);  // 0068801C mov eax, [eax]
    Push(c, 0x0u);  // 0068801E push 0x00
    Push(c, c.eax);  // 00688020 push eax
    CallAt(c, R32(0x922520u), 0x00688027);  // 00688021 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00688027 add esp, 0x08
    Push(c, 0x8155E8u);  // 0068802A push 0x8155E8
    c.ecx = c.esp + 0x18u;  // 0068802F lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00688033 mov esi, eax
    CallAt(c, 0x0011EB50, 0x0068803A);  // 00688035 call 0x0011EB50
    Push(c, c.ecx);  // 0068803A push ecx
    c.eax = c.esp + 0x18u;  // 0068803B lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0068803F mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00688041 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00688045 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x14u));  // 00688046 mov byte ptr [esp+0x5C], 0x14
    CallAt(c, 0x0011D5E0, 0x00688050);  // 0068804B call 0x0011D5E0
    Push(c, c.esi);  // 00688050 push esi
    CallAt(c, R32(0x922B54u), 0x00688057);  // 00688051 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00688057 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068805A lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0068805E mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00688068);  // 00688063 call 0x0011D640
    Push(c, 0x8144DCu);  // 00688068 push 0x8144DC
    c.ecx = c.esp + 0x14u;  // 0068806D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00688076);  // 00688071 call 0x0011EB50
    Push(c, c.ecx);  // 00688076 push ecx
    c.edx = c.esp + 0x14u;  // 00688077 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0068807B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068807D mov [esp+0x1C], esp
    Push(c, c.edx);  // 00688081 push edx
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00688082 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D5E0, 0x0068808B);  // 00688086 call 0x0011D5E0
    Push(c, c.esi);  // 0068808B push esi
    CallAt(c, R32(0x922C1Cu), 0x00688092);  // 0068808C call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00688092 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00688095 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00688099 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006880A3);  // 0068809E call 0x0011D640
    Push(c, 0x0u);  // 006880A3 push 0x00
    Push(c, c.esi);  // 006880A5 push esi
    CallAt(c, R32(0x922D24u), 0x006880AC);  // 006880A6 call [0x00922D24]
    Push(c, 0x42000000u);  // 006880AC push 0x42000000
    Push(c, c.esi);  // 006880B1 push esi
    CallAt(c, R32(0x922DF4u), 0x006880B8);  // 006880B2 call [0x00922DF4]
    Push(c, 0x3F400000u);  // 006880B8 push 0x3F400000
    Push(c, c.esi);  // 006880BD push esi
    CallAt(c, R32(0x922C5Cu), 0x006880C4);  // 006880BE call [0x00922C5C]
    Push(c, 0xCu);  // 006880C4 push 0x0C
    CallAt(c, R32(0x922928u), 0x006880CC);  // 006880C6 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006880CC add esp, 0x1C
    if (c.eax != 0) {  // 006880D1 jz 0x006880E1
        W32(c.eax, 0x7F5BA0u);  // 006880D3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 006880D9 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 006880DC mov [eax+0x08], esi
        goto loc_006880E3;  // 006880DF jmp 0x006880E3
    }
    c.eax = 0u;  // 006880E1 xor eax, eax
loc_006880E3:
    Push(c, 0x0u);  // 006880E3 push 0x00
    Push(c, c.eax);  // 006880E5 push eax
    Push(c, c.esi);  // 006880E6 push esi
    Push(c, 0x0u);  // 006880E7 push 0x00
    Push(c, 0x0u);  // 006880E9 push 0x00
    Push(c, 0x0u);  // 006880EB push 0x00
    CallAt(c, R32(0x92216Cu), 0x006880F3);  // 006880ED call [0x0092216C]
    Push(c, 0x3E4CCCCDu);  // 006880F3 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x006880FD);  // 006880F8 call 0x0011E4F0
    c.eax = R32(c.esp + 0x40u);  // 006880FD mov eax, [esp+0x40]
    c.esp = c.esp + 0x1Cu;  // 00688101 add esp, 0x1C
    c.edi = c.edi + 1u;  // 00688104 inc edi
    c.ecx = 0u;  // 00688105 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 00688109 setl cl
    if (c.ecx != 0) goto loc_00688000;  // 0068810E jnz 0x00688000
loc_00688114:
    c.eax = R32(0x921F4Cu);  // 00688114 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0068811B jz 0x00688122
        c.esi = c.eax + 0x4u;  // 0068811D lea esi, [eax+0x04]
        goto loc_00688124;  // 00688120 jmp 0x00688124
    }
    c.esi = 0u;  // 00688122 xor esi, esi
loc_00688124:
    Push(c, c.ecx);  // 00688124 push ecx
    c.ecx = c.esp;  // 00688125 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00688127 mov [esp+0x1C], esp
    Push(c, 0x814EA8u);  // 0068812B push 0x814EA8
    CallAt(c, 0x0011EB50, 0x00688135);  // 00688130 call 0x0011EB50
    Push(c, c.ecx);  // 00688135 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00688136 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0068813A mov eax, esp
    Push(c, c.ecx);  // 0068813C push ecx
    c.ecx = c.esp;  // 0068813D mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0068813F mov [esp+0x20], esp
    Push(c, 0x8144DCu);  // 00688143 push 0x8144DC
    W8(c.esp + 0x64u, uint8_t(0x16u));  // 00688148 mov byte ptr [esp+0x64], 0x16
    W32(c.eax, 0x5u);  // 0068814D mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x00688158);  // 00688153 call 0x0011EB50
    Push(c, c.ecx);  // 00688158 push ecx
    c.ecx = R32(c.esi);  // 00688159 mov ecx, [esi]
    c.eax = c.esp;  // 0068815B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0068815D mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00688161 mov [eax], ecx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00688163 mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0067A560, 0x0068816D);  // 00688168 call 0x0067A560
    c.esp = c.esp + 0x10u;  // 0068816D add esp, 0x10
    Push(c, 0x8155D0u);  // 00688170 push 0x8155D0
    c.ecx = c.esp + 0x18u;  // 00688175 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068817E);  // 00688179 call 0x0011EB50
    Push(c, 0x0u);  // 0068817E push 0x00
    c.edx = c.esp + 0x20u;  // 00688180 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00688184 push edx
    c.eax = 0xD786B4Cu;  // 00688185 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0068818A push eax
    c.eax = c.esp + 0x20u;  // 0068818B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0068818F push eax
    W8(c.esp + 0x64u, uint8_t(0x17u));  // 00688190 mov byte ptr [esp+0x64], 0x17
    CallAt(c, 0x0011F5D0, 0x0068819A);  // 00688195 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0068819A add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0068819D lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006881A1 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006881AB);  // 006881A6 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 006881AB mov eax, [esp+0x24]
    c.ecx = 0u;  // 006881AF xor ecx, ecx
    c.edi = 0u;  // 006881B1 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006881B5 setnle cl
    c.ebp = 0u;  // 006881B8 xor ebp, ebp
    if (c.ecx == 0) goto loc_006882E7;  // 006881BC jz 0x006882E7
    SetLow8(c.ebx, 0x19u);  // 006881C2 mov bl, 0x19
loc_006881C4:
    if (c.edi < c.eax) {  // 006881C6 jnb 0x006881D1
        c.ecx = R32(c.esp + 0x1Cu);  // 006881C8 mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.edi * 4;  // 006881CC lea eax, [ecx+edi*4]
        goto loc_006881E9;  // 006881CF jmp 0x006881E9
    }
    c.eax = c.edi + 0x1u;  // 006881D1 lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 006881D4 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006881D7 push edx
    Push(c, c.eax);  // 006881D8 push eax
    c.ecx = c.esp + 0x24u;  // 006881D9 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006881E2);  // 006881DD call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006881E2 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi * 4;  // 006881E6 lea eax, [eax+edi*4]
loc_006881E9:
    c.eax = R32(c.eax);  // 006881E9 mov eax, [eax]
    Push(c, c.ebp);  // 006881EB push ebp
    Push(c, c.eax);  // 006881EC push eax
    CallAt(c, R32(0x922520u), 0x006881F3);  // 006881ED call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006881F3 add esp, 0x08
    Push(c, 0x8155C0u);  // 006881F6 push 0x8155C0
    c.ecx = c.esp + 0x18u;  // 006881FB lea ecx, [esp+0x18]
    c.esi = c.eax;  // 006881FF mov esi, eax
    CallAt(c, 0x0011EB50, 0x00688206);  // 00688201 call 0x0011EB50
    Push(c, c.ecx);  // 00688206 push ecx
    c.edx = c.esp + 0x18u;  // 00688207 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0068820B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068820D mov [esp+0x1C], esp
    Push(c, c.edx);  // 00688211 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x18u));  // 00688212 mov byte ptr [esp+0x5C], 0x18
    CallAt(c, 0x0011D5E0, 0x0068821C);  // 00688217 call 0x0011D5E0
    Push(c, c.esi);  // 0068821C push esi
    CallAt(c, R32(0x922B54u), 0x00688223);  // 0068821D call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00688223 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00688226 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0068822A mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00688234);  // 0068822F call 0x0011D640
    Push(c, 0x8144C8u);  // 00688234 push 0x8144C8
    c.ecx = c.esp + 0x14u;  // 00688239 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00688242);  // 0068823D call 0x0011EB50
    Push(c, c.ecx);  // 00688242 push ecx
    c.eax = c.esp + 0x14u;  // 00688243 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00688247 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00688249 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0068824D push eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0068824E mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D5E0, 0x00688257);  // 00688252 call 0x0011D5E0
    Push(c, c.esi);  // 00688257 push esi
    CallAt(c, R32(0x922C1Cu), 0x0068825E);  // 00688258 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0068825E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00688261 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00688265 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x0068826F);  // 0068826A call 0x0011D640
    Push(c, c.ebp);  // 0068826F push ebp
    Push(c, c.esi);  // 00688270 push esi
    CallAt(c, R32(0x922D24u), 0x00688277);  // 00688271 call [0x00922D24]
    Push(c, 0x3F400000u);  // 00688277 push 0x3F400000
    Push(c, c.esi);  // 0068827C push esi
    CallAt(c, R32(0x922C5Cu), 0x00688283);  // 0068827D call [0x00922C5C]
    Push(c, c.ebp);  // 00688283 push ebp
    Push(c, c.esi);  // 00688284 push esi
    CallAt(c, R32(0x922D24u), 0x0068828B);  // 00688285 call [0x00922D24]
    Push(c, 0x42000000u);  // 0068828B push 0x42000000
    Push(c, c.esi);  // 00688290 push esi
    CallAt(c, R32(0x922DF4u), 0x00688297);  // 00688291 call [0x00922DF4]
    Push(c, 0xCu);  // 00688297 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068829F);  // 00688299 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 0068829F add esp, 0x24
    if (c.eax != c.ebp) {  // 006882A4 jz 0x006882B8
        W32(c.eax, 0x7F5BA0u);  // 006882A6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67CA80u);  // 006882AC mov dword ptr [eax+0x04], 0x67CA80
        W32(c.eax + 0x8u, c.esi);  // 006882B3 mov [eax+0x08], esi
        goto loc_006882BA;  // 006882B6 jmp 0x006882BA
    }
    c.eax = 0u;  // 006882B8 xor eax, eax
loc_006882BA:
    Push(c, c.ebp);  // 006882BA push ebp
    Push(c, c.eax);  // 006882BB push eax
    Push(c, c.esi);  // 006882BC push esi
    Push(c, c.ebp);  // 006882BD push ebp
    Push(c, c.ebp);  // 006882BE push ebp
    Push(c, c.ebp);  // 006882BF push ebp
    CallAt(c, R32(0x92216Cu), 0x006882C6);  // 006882C0 call [0x0092216C]
    Push(c, 0x3E4CCCCDu);  // 006882C6 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x006882D0);  // 006882CB call 0x0011E4F0
    c.eax = R32(c.esp + 0x40u);  // 006882D0 mov eax, [esp+0x40]
    c.esp = c.esp + 0x1Cu;  // 006882D4 add esp, 0x1C
    c.edi = c.edi + 1u;  // 006882D7 inc edi
    c.ecx = 0u;  // 006882D8 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 006882DC setl cl
    if (c.ecx != c.ebp) goto loc_006881C4;  // 006882E1 jnz 0x006881C4
loc_006882E7:
    c.eax = R32(0x921F4Cu);  // 006882E7 mov eax, [0x00921F4C]
    if (c.eax != c.ebp) {  // 006882EE jz 0x006882F5
        c.ecx = c.eax + 0x4u;  // 006882F0 lea ecx, [eax+0x04]
        goto loc_006882F7;  // 006882F3 jmp 0x006882F7
    }
    c.ecx = 0u;  // 006882F5 xor ecx, ecx
loc_006882F7:
    c.eax = 0x5CF363AAu;  // 006882F7 mov eax, 0x5CF363AA
    Push(c, c.eax);  // 006882FC push eax
    Push(c, c.ecx);  // 006882FD push ecx
    c.ecx = R32(c.ecx);  // 006882FE mov ecx, [ecx]
    c.eax = c.esp;  // 00688300 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00688302 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00688306 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0068830D);  // 00688308 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0068830D add esp, 0x08
    Push(c, 0x8155B4u);  // 00688310 push 0x8155B4
    c.ecx = c.esp + 0x18u;  // 00688315 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068831E);  // 00688319 call 0x0011EB50
    Push(c, c.ebp);  // 0068831E push ebp
    c.edx = c.esp + 0x20u;  // 0068831F lea edx, [esp+0x20]
    Push(c, c.edx);  // 00688323 push edx
    c.eax = 0xD786B4Cu;  // 00688324 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00688329 push eax
    c.eax = c.esp + 0x20u;  // 0068832A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0068832E push eax
    W8(c.esp + 0x64u, uint8_t(0x1Au));  // 0068832F mov byte ptr [esp+0x64], 0x1A
    CallAt(c, 0x0011F5D0, 0x00688339);  // 00688334 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00688339 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0068833C lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00688340 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x0068834A);  // 00688345 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 0068834A sub esp, 0x0C
    c.ecx = c.esp;  // 0068834D mov ecx, esp
    c.edx = c.esp + 0x28u;  // 0068834F lea edx, [esp+0x28]
    W32(c.esp + 0x24u, c.esp);  // 00688353 mov [esp+0x24], esp
    Push(c, c.edx);  // 00688357 push edx
    W32(c.ecx, c.ebp);  // 00688358 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 0068835A mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0068835D mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x00688365);  // 00688360 call 0x0045C270
    CallAt(c, 0x001B5120, 0x0068836A);  // 00688365 call 0x001B5120
    Push(c, 0x40000000u);  // 0068836A push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00688374);  // 0068836F call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00688374 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8B3u)));  // 00688379 mov cl, byte ptr [eax+0x8B3]
    c.esp = c.esp + 0x10u;  // 0068837F add esp, 0x10
    if ((c.ecx & 0xFF) == 0) {  // 00688384 jnz 0x006883A0
        c.eax = R32(c.eax + 0x4u);  // 00688386 mov eax, [eax+0x04]
        c.ecx = 0x82388976u;  // 00688389 mov ecx, 0x82388976
        Push(c, c.ecx);  // 0068838E push ecx
        Push(c, c.ecx);  // 0068838F push ecx
        c.ecx = c.esp;  // 00688390 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 00688392 mov [esp+0x20], esp
        W32(c.ecx, c.eax);  // 00688396 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0068839D);  // 00688398 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0068839D add esp, 0x08
    }
    Push(c, c.ecx);  // 006883A0 push ecx
    c.eax = c.esp;  // 006883A1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006883A3 mov [esp+0x1C], esp
    W32(c.eax, 0x190u);  // 006883A7 mov dword ptr [eax], 0x190
    CallAt(c, 0x001A61F0, 0x006883B2);  // 006883AD call 0x001A61F0
    Push(c, 0x40000000u);  // 006883B2 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006883BC);  // 006883B7 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 006883BC add esp, 0x08
    Push(c, 0x8155A8u);  // 006883BF push 0x8155A8
    c.ecx = c.esp + 0x18u;  // 006883C4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006883CD);  // 006883C8 call 0x0011EB50
    Push(c, c.ebp);  // 006883CD push ebp
    c.ecx = c.esp + 0x20u;  // 006883CE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006883D2 push ecx
    c.eax = 0xD786B4Cu;  // 006883D3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006883D8 push eax
    c.edx = c.esp + 0x20u;  // 006883D9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006883DD push edx
    W8(c.esp + 0x64u, uint8_t(0x1Bu));  // 006883DE mov byte ptr [esp+0x64], 0x1B
    CallAt(c, 0x0011F5D0, 0x006883E8);  // 006883E3 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006883E8 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006883EB lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006883EF mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006883F9);  // 006883F4 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 006883F9 sub esp, 0x0C
    c.ecx = c.esp;  // 006883FC mov ecx, esp
    c.eax = c.esp + 0x28u;  // 006883FE lea eax, [esp+0x28]
    W32(c.esp + 0x24u, c.esp);  // 00688402 mov [esp+0x24], esp
    Push(c, c.eax);  // 00688406 push eax
    W32(c.ecx, c.ebp);  // 00688407 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 00688409 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0068840C mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x00688414);  // 0068840F call 0x0045C270
    CallAt(c, 0x001B5120, 0x00688419);  // 00688414 call 0x001B5120
    c.eax = R32(0x921F4Cu);  // 00688419 mov eax, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0068841E add esp, 0x0C
    if (c.eax != c.ebp) {  // 00688423 jz 0x0068842A
        c.eax = c.eax + 0x4u;  // 00688425 add eax, 0x04
        goto loc_0068842C;  // 00688428 jmp 0x0068842C
    }
    c.eax = 0u;  // 0068842A xor eax, eax
loc_0068842C:
    c.esi = R32(c.eax);  // 0068842C mov esi, [eax]
    Push(c, 0xCu);  // 0068842E push 0x0C
    CallAt(c, R32(0x922928u), 0x00688436);  // 00688430 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00688436 add esp, 0x04
    if (c.eax != c.ebp) {  // 0068843B jz 0x0068844F
        W32(c.eax, 0x7F5BA0u);  // 0068843D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x671840u);  // 00688443 mov dword ptr [eax+0x04], 0x671840
        W32(c.eax + 0x8u, c.esi);  // 0068844A mov [eax+0x08], esi
        goto loc_00688451;  // 0068844D jmp 0x00688451
    }
    c.eax = 0u;  // 0068844F xor eax, eax
loc_00688451:
    Push(c, c.ebp);  // 00688451 push ebp
    Push(c, c.eax);  // 00688452 push eax
    Push(c, c.esi);  // 00688453 push esi
    Push(c, c.ebp);  // 00688454 push ebp
    Push(c, c.ebp);  // 00688455 push ebp
    Push(c, c.ebp);  // 00688456 push ebp
    CallAt(c, R32(0x92216Cu), 0x0068845D);  // 00688457 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068845D mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x886u)));  // 00688462 mov cl, byte ptr [eax+0x886]
    c.esp = c.esp + 0x18u;  // 00688468 add esp, 0x18
    if ((c.ecx & 0xFF) == 0) {  // 0068846D jnz 0x0068848E
        c.edx = R32(c.eax + 0x4u);  // 0068846F mov edx, [eax+0x04]
        c.ecx = 0x1FDD6F2Au;  // 00688472 mov ecx, 0x1FDD6F2A
        Push(c, c.ecx);  // 00688477 push ecx
        Push(c, c.ecx);  // 00688478 push ecx
        c.ecx = c.esp;  // 00688479 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0068847B mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 0068847F mov [ecx], edx
        CallAt(c, 0x0011E570, 0x00688486);  // 00688481 call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 00688486 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0068848B add esp, 0x08
    }
    c.ecx = R32(0x922E84u);  // 0068848E mov ecx, [0x00922E84]
    W32(c.eax + 0x1D0u, c.ecx);  // 00688494 mov [eax+0x1D0], ecx
    Push(c, 0x814E0Cu);  // 0068849A push 0x814E0C
    c.ecx = c.esp + 0x18u;  // 0068849F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006884A8);  // 006884A3 call 0x0011EB50
    Push(c, c.ebp);  // 006884A8 push ebp
    c.edx = c.esp + 0x20u;  // 006884A9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006884AD push edx
    c.eax = 0x2D36ED4Eu;  // 006884AE mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006884B3 push eax
    c.eax = c.esp + 0x20u;  // 006884B4 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006884B8 push eax
    W8(c.esp + 0x64u, uint8_t(0x1Cu));  // 006884B9 mov byte ptr [esp+0x64], 0x1C
    CallAt(c, 0x0011F5D0, 0x006884C3);  // 006884BE call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006884C3 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006884C6 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006884CA mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006884D4);  // 006884CF call 0x0011D640
    c.esp = c.esp - 0xCu;  // 006884D4 sub esp, 0x0C
    c.ecx = c.esp;  // 006884D7 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006884D9 lea edx, [esp+0x28]
    W32(c.esp + 0x24u, c.esp);  // 006884DD mov [esp+0x24], esp
    Push(c, c.edx);  // 006884E1 push edx
    W32(c.ecx, c.ebp);  // 006884E2 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 006884E4 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 006884E7 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x006884EF);  // 006884EA call 0x0045C270
    CallAt(c, 0x001B5120, 0x006884F4);  // 006884EF call 0x001B5120
    Push(c, 0x41E80000u);  // 006884F4 push 0x41E80000
    CallAt(c, 0x0011E4F0, 0x006884FE);  // 006884F9 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006884FE add esp, 0x0C
    c.eax = c.esp;  // 00688501 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00688503 mov [esp+0x1C], esp
    W32(c.eax, 0x258u);  // 00688507 mov dword ptr [eax], 0x258
    CallAt(c, 0x001A61F0, 0x00688512);  // 0068850D call 0x001A61F0
    Push(c, 0x40800000u);  // 00688512 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0068851C);  // 00688517 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0068851C mov eax, [0x00921F4C]
    W8(c.eax + 0x8B1u, uint8_t(0x1u));  // 00688521 mov byte ptr [eax+0x8B1], 0x01
    c.eax = R32(0x921F4Cu);  // 00688528 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068852D add esp, 0x08
    if (c.eax != c.ebp) {  // 00688532 jz 0x00688539
        c.eax = c.eax + 0x4u;  // 00688534 add eax, 0x04
        goto loc_0068853B;  // 00688537 jmp 0x0068853B
    }
    c.eax = 0u;  // 00688539 xor eax, eax
loc_0068853B:
    c.eax = R32(c.eax);  // 0068853B mov eax, [eax]
    Push(c, 0x7294FCF1u);  // 0068853D push 0x7294FCF1
    Push(c, c.eax);  // 00688542 push eax
    CallAt(c, R32(0x9221A4u), 0x00688549);  // 00688543 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 00688549 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068854E add esp, 0x08
    if (c.eax != c.ebp) {  // 00688553 jz 0x0068855A
        c.esi = c.eax + 0x4u;  // 00688555 lea esi, [eax+0x04]
        goto loc_0068855C;  // 00688558 jmp 0x0068855C
    }
    c.esi = 0u;  // 0068855A xor esi, esi
loc_0068855C:
    Push(c, c.ecx);  // 0068855C push ecx
    c.ecx = c.esp;  // 0068855D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068855F mov [esp+0x1C], esp
    Push(c, 0x814E1Cu);  // 00688563 push 0x814E1C
    CallAt(c, 0x0011EB50, 0x0068856D);  // 00688568 call 0x0011EB50
    Push(c, c.ecx);  // 0068856D push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0068856E mov [esp+0x1C], esp
    c.eax = c.esp;  // 00688572 mov eax, esp
    Push(c, c.ecx);  // 00688574 push ecx
    c.ecx = c.esp;  // 00688575 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00688577 mov [esp+0x20], esp
    Push(c, 0x814E0Cu);  // 0068857B push 0x814E0C
    W8(c.esp + 0x64u, uint8_t(0x1Du));  // 00688580 mov byte ptr [esp+0x64], 0x1D
    W32(c.eax, 0x2u);  // 00688585 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x00688590);  // 0068858B call 0x0011EB50
    Push(c, c.ecx);  // 00688590 push ecx
    c.ecx = R32(c.esi);  // 00688591 mov ecx, [esi]
    c.eax = c.esp;  // 00688593 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00688595 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00688599 mov [eax], ecx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 0068859B mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0067A560, 0x006885A5);  // 006885A0 call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 006885A5 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 006885AA add esp, 0x10
    if (c.eax != c.ebp) {  // 006885AF jz 0x006885B6
        c.eax = c.eax + 0x4u;  // 006885B1 add eax, 0x04
        goto loc_006885B8;  // 006885B4 jmp 0x006885B8
    }
    c.eax = 0u;  // 006885B6 xor eax, eax
loc_006885B8:
    c.esi = R32(c.eax);  // 006885B8 mov esi, [eax]
    Push(c, 0xCu);  // 006885BA push 0x0C
    CallAt(c, R32(0x922928u), 0x006885C2);  // 006885BC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006885C2 add esp, 0x04
    if (c.eax != c.ebp) {  // 006885C7 jz 0x006885DB
        W32(c.eax, 0x7F5BA0u);  // 006885C9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x686CC0u);  // 006885CF mov dword ptr [eax+0x04], 0x686CC0
        W32(c.eax + 0x8u, c.esi);  // 006885D6 mov [eax+0x08], esi
        goto loc_006885DD;  // 006885D9 jmp 0x006885DD
    }
    c.eax = 0u;  // 006885DB xor eax, eax
loc_006885DD:
    Push(c, c.ebp);  // 006885DD push ebp
    Push(c, c.eax);  // 006885DE push eax
    Push(c, c.esi);  // 006885DF push esi
    Push(c, c.ebp);  // 006885E0 push ebp
    Push(c, c.ebp);  // 006885E1 push ebp
    Push(c, c.ebp);  // 006885E2 push ebp
    CallAt(c, R32(0x92216Cu), 0x006885E9);  // 006885E3 call [0x0092216C]
    c.eax = R32(c.esp + 0x4Cu);  // 006885E9 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 006885ED add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006885F2 mov byte ptr [esp+0x54], 0x01
    if (ua != ub) {  // 006885F7 jz 0x00688602
        Push(c, c.eax);  // 006885F9 push eax
        CallAt(c, 0x002F5E10, 0x006885FF);  // 006885FA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006885FF add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 00688602 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 00688608 mov byte ptr [esp+0x54], 0x00
    if (ua != ub) {  // 0068860D jz 0x00688618
        Push(c, c.eax);  // 0068860F push eax
        CallAt(c, 0x002F5E10, 0x00688615);  // 00688610 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00688615 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x1Cu);  // 00688618 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0068861E mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != ub) {  // 00688626 jz 0x00688631
        Push(c, c.eax);  // 00688628 push eax
        CallAt(c, 0x002F5E10, 0x0068862E);  // 00688629 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0068862E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 00688631 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 00688635 pop edi
    c.esi = Pop(c);  // 00688636 pop esi
    c.ebp = Pop(c);  // 00688637 pop ebp
    W32(c.fs_base, c.ecx);  // 00688638 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0068863F pop ebx
    c.esp = c.esp + 0x48u;  // 00688640 add esp, 0x48
    return Ret(c);  // 00688643 ret
}

// BroLvl_troina_DynArray_Resize_ForceSpawn_event5_w1a (0068766D): calls DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_GetEntArray ("event5_w1a"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event5_wave1a"), the script interface's ScrEnt_SetGroupname ("event5_wave1a_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_WaitTill, Scr_GetEntArray ("event5_wave1a_guys"), DynArray_Resize, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, the script interface's GScr_GetAI ("allies"), DynArray_Resize, ScrField_hed6f4ccc, Scr_GetEntArray ("market_allies"), DynArray_Resize, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, ScrField_hed6f4ccc, BroLvl_troina_SetupFriendlyWaveActor, the script interface's GScr_SetGoalEntity, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_troina_WaitLoop_67A560 ("wave1a_dead", "event5_wave1a_guys"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event5_wave1a"), the script interface's ScrEnt_SetGroupname ("event5_wave1a_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_d4, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_troina_WaitLoop_67A560 ("wave1a_dead", "event5_wave1a_guys"), Scr_GetEntArray ("event5_w1b"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event5_wave1b"), the script interface's ScrEnt_SetGroupname ("event5_wave1b_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_troina_WaitLoop_67A560 ("wave1b_dead", "event5_wave1b_guys"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event5_wave1b"), the script interface's ScrEnt_SetGroupname ("event5_wave1b_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_d4, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_troina_WaitLoop_67A560 ("wave2a_dead", "event5_wave1b_guys"), Scr_GetEntArray ("event5_w1c"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event5_wave1c"), the script interface's ScrEnt_SetGroupname ("event5_wave1c_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's ScrActor_SetInt_1308, the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_WaitTill, Scr_GetEntArray ("event5_w2a"), PtrVector_Assign_PROLOGUE_45C270, BroScr_SetTargetnamesFromOrigins, Scr_Wait, Scr_WaitTill, BroScr_KillSpawners, Scr_Wait, Scr_GetEntArray ("event5_w2b"), PtrVector_Assign_PROLOGUE_45C270, BroScr_SetTargetnamesFromOrigins, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_GetEntArray ("ev5_wave3_grp"), PtrVector_Assign_PROLOGUE_45C270, BroScr_SetTargetnamesFromOrigins, Scr_Wait, BroScr_KillSpawners, Scr_Wait, the script interface's Scr_QueueNotify, BroLvl_troina_WaitLoop_67A560 ("e6_starting_battle_done", "ev5_wave3_grp"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (3 times) (notify hashes 0x3EB33333, 0x42000000, 0x3E4CCCCD, 0x3F400000, 0x40000000, 0x41E80000, 0x40800000, 0x7294FCF1, 0xFFFFFFFF); sets to 1 the bytes +0x8F0, +0x8B1, +0x54 of an object it holds (the level object for a notify); threads of BroScr_MagicBulletShield, BroLvl_troina_Event5Wave1a, BroLvl_troina_Event5Sherman; in an SEH frame, its script strings released
void BroLvl_troina_DynArray_Resize_ForceSpawn_event5_w1a(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0068766D lea ecx, [ecx]
loc_00687670:
    if (c.edi < c.ecx) {  // 00687672 jnb 0x0068767D
        c.eax = R32(c.esp + 0x1Cu);  // 00687674 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi * 4;  // 00687678 lea eax, [eax+edi*4]
        goto loc_00687695;  // 0068767B jmp 0x00687695
    }
    c.eax = c.edi + 0x1u;  // 0068767D lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00687680 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00687683 push ecx
    Push(c, c.eax);  // 00687684 push eax
    c.ecx = c.esp + 0x24u;  // 00687685 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0068768E);  // 00687689 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 0068768E mov edx, [esp+0x1C]
    c.eax = c.edx + c.edi * 4;  // 00687692 lea eax, [edx+edi*4]
loc_00687695:
    c.eax = R32(c.eax);  // 00687695 mov eax, [eax]
    Push(c, c.ebp);  // 00687697 push ebp
    Push(c, c.eax);  // 00687698 push eax
    CallAt(c, R32(0x922520u), 0x0068769F);  // 00687699 call [0x00922520]
    c.xmm[0] = X86Xmm{};  // 0068769F xorps xmm0, xmm0
    c.esi = c.eax;  // 006876A2 mov esi, eax
    Push(c, c.esi);  // 006876A4 push esi
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006876A5 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006876AB movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006876B1 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922B90u), 0x006876BD);  // 006876B7 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 006876BD add eax, 0x64
    W32(c.esp + 0x20u, c.eax);  // 006876C0 mov [esp+0x20], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006876C4 fild [esp+0x20]
    c.eax = c.esp + 0x4Cu;  // 006876C8 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 006876CC push eax
    FstpF(c, c.esp + 0x24u);  // 006876CD fstp [esp+0x24]
    c.ecx = R32(c.esp + 0x24u);  // 006876D1 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 006876D5 push ecx
    Push(c, c.esi);  // 006876D6 push esi
    CallAt(c, R32(0x922558u), 0x006876DD);  // 006876D7 call [0x00922558]
    c.ecx = R32(c.esp + 0x3Cu);  // 006876DD mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 006876E1 add esp, 0x18
    c.edi = c.edi + 1u;  // 006876E4 inc edi
    c.eax = 0u;  // 006876E5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 006876E9 setl al
    if (c.eax != c.ebp) goto loc_00687670;  // 006876EE jnz 0x00687670
    Push(c, 0x815614u);  // 006876F0 push 0x815614
    c.ecx = c.esp + 0x14u;  // 006876F5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006876FE);  // 006876F9 call 0x0011EB50
    Push(c, c.ebp);  // 006876FE push ebp
    c.edx = c.esp + 0x20u;  // 006876FF lea edx, [esp+0x20]
    Push(c, c.edx);  // 00687703 push edx
    c.eax = 0xD786B4Cu;  // 00687704 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00687709 push eax
    c.eax = c.esp + 0x1Cu;  // 0068770A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068770E push eax
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 0068770F mov byte ptr [esp+0x64], 0x06
    CallAt(c, 0x0011F5D0, 0x00687719);  // 00687714 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00687719 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0068771C lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687720 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x0068772A);  // 00687725 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 0068772A mov eax, [esp+0x24]
    c.ecx = 0u;  // 0068772E xor ecx, ecx
    c.edi = 0u;  // 00687730 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00687734 setnle cl
    if (c.ecx == c.ebp) goto loc_006878AF;  // 00687739 jz 0x006878AF
    SetLow8(c.ebx, 0x8u);  // 0068773F mov bl, 0x08
loc_00687741:
    if (c.edi < c.eax) {  // 00687743 jnb 0x0068774E
        c.ecx = R32(c.esp + 0x1Cu);  // 00687745 mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.edi * 4;  // 00687749 lea eax, [ecx+edi*4]
        goto loc_00687766;  // 0068774C jmp 0x00687766
    }
    c.eax = c.edi + 0x1u;  // 0068774E lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 00687751 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00687754 push edx
    Push(c, c.eax);  // 00687755 push eax
    c.ecx = c.esp + 0x24u;  // 00687756 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0068775F);  // 0068775A call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 0068775F mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi * 4;  // 00687763 lea eax, [eax+edi*4]
loc_00687766:
    c.eax = R32(c.eax);  // 00687766 mov eax, [eax]
    Push(c, c.ebp);  // 00687768 push ebp
    Push(c, c.eax);  // 00687769 push eax
    CallAt(c, R32(0x922520u), 0x00687770);  // 0068776A call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00687770 add esp, 0x08
    Push(c, 0x815604u);  // 00687773 push 0x815604
    c.ecx = c.esp + 0x14u;  // 00687778 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0068777C mov esi, eax
    CallAt(c, 0x0011EB50, 0x00687783);  // 0068777E call 0x0011EB50
    Push(c, c.ecx);  // 00687783 push ecx
    c.edx = c.esp + 0x14u;  // 00687784 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00687788 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068778A mov [esp+0x1C], esp
    Push(c, c.edx);  // 0068778E push edx
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 0068778F mov byte ptr [esp+0x5C], 0x07
    CallAt(c, 0x0011D5E0, 0x00687799);  // 00687794 call 0x0011D5E0
    Push(c, c.esi);  // 00687799 push esi
    CallAt(c, R32(0x922B54u), 0x006877A0);  // 0068779A call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006877A0 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006877A3 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006877A7 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006877B1);  // 006877AC call 0x0011D640
    Push(c, 0x8144F0u);  // 006877B1 push 0x8144F0
    c.ecx = c.esp + 0x18u;  // 006877B6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006877BF);  // 006877BA call 0x0011EB50
    Push(c, c.ecx);  // 006877BF push ecx
    c.eax = c.esp + 0x18u;  // 006877C0 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 006877C4 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006877C6 mov [esp+0x1C], esp
    Push(c, c.eax);  // 006877CA push eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 006877CB mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D5E0, 0x006877D4);  // 006877CF call 0x0011D5E0
    Push(c, c.esi);  // 006877D4 push esi
    CallAt(c, R32(0x922C1Cu), 0x006877DB);  // 006877D5 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 006877DB add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006877DE lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006877E2 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006877EC);  // 006877E7 call 0x0011D640
    Push(c, c.ebp);  // 006877EC push ebp
    Push(c, c.esi);  // 006877ED push esi
    CallAt(c, R32(0x922D24u), 0x006877F4);  // 006877EE call [0x00922D24]
    Push(c, 0x3EB33333u);  // 006877F4 push 0x3EB33333
    Push(c, c.esi);  // 006877F9 push esi
    CallAt(c, R32(0x922C5Cu), 0x00687800);  // 006877FA call [0x00922C5C]
    Push(c, 0x42000000u);  // 00687800 push 0x42000000
    Push(c, c.esi);  // 00687805 push esi
    CallAt(c, R32(0x922DF4u), 0x0068780C);  // 00687806 call [0x00922DF4]
    Push(c, 0x1Cu);  // 0068780C push 0x1C
    CallAt(c, R32(0x922928u), 0x00687814);  // 0068780E call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00687814 add esp, 0x1C
    if (c.eax != c.ebp) {  // 00687819 jz 0x00687851
        W32(c.eax, 0x7F49F8u);  // 0068781B mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 00687821 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 00687828 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 0068782B mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 00687831 mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 00687834 mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 0068783A mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 0068783D mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 00687843 mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 00687846 mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 0068784C mov [eax+0x18], edx
        goto loc_00687853;  // 0068784F jmp 0x00687853
    }
    c.eax = 0u;  // 00687851 xor eax, eax
loc_00687853:
    Push(c, c.ebp);  // 00687853 push ebp
    Push(c, c.eax);  // 00687854 push eax
    Push(c, c.esi);  // 00687855 push esi
    Push(c, c.ebp);  // 00687856 push ebp
    Push(c, c.ebp);  // 00687857 push ebp
    Push(c, c.ebp);  // 00687858 push ebp
    CallAt(c, R32(0x92216Cu), 0x0068785F);  // 00687859 call [0x0092216C]
    Push(c, 0xCu);  // 0068785F push 0x0C
    CallAt(c, R32(0x922928u), 0x00687867);  // 00687861 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00687867 add esp, 0x1C
    if (c.eax != c.ebp) {  // 0068786C jz 0x00687880
        W32(c.eax, 0x7F5BA0u);  // 0068786E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67CA80u);  // 00687874 mov dword ptr [eax+0x04], 0x67CA80
        W32(c.eax + 0x8u, c.esi);  // 0068787B mov [eax+0x08], esi
        goto loc_00687882;  // 0068787E jmp 0x00687882
    }
    c.eax = 0u;  // 00687880 xor eax, eax
loc_00687882:
    Push(c, c.ebp);  // 00687882 push ebp
    Push(c, c.eax);  // 00687883 push eax
    Push(c, c.esi);  // 00687884 push esi
    Push(c, c.ebp);  // 00687885 push ebp
    Push(c, c.ebp);  // 00687886 push ebp
    Push(c, c.ebp);  // 00687887 push ebp
    CallAt(c, R32(0x92216Cu), 0x0068788E);  // 00687888 call [0x0092216C]
    Push(c, 0x3E4CCCCDu);  // 0068788E push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00687898);  // 00687893 call 0x0011E4F0
    c.eax = R32(c.esp + 0x40u);  // 00687898 mov eax, [esp+0x40]
    c.esp = c.esp + 0x1Cu;  // 0068789C add esp, 0x1C
    c.edi = c.edi + 1u;  // 0068789F inc edi
    c.ecx = 0u;  // 006878A0 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 006878A4 setl cl
    if (c.ecx != c.ebp) goto loc_00687741;  // 006878A9 jnz 0x00687741
loc_006878AF:
    c.ecx = R32(0x921F4Cu);  // 006878AF mov ecx, [0x00921F4C]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8B7u)));  // 006878B5 mov al, byte ptr [ecx+0x8B7]
    if ((c.eax & 0xFF) == 0) {  // 006878BD jnz 0x006878D9
        c.eax = 0xFDEB6703u;  // 006878BF mov eax, 0xFDEB6703
        Push(c, c.eax);  // 006878C4 push eax
        Push(c, c.ecx);  // 006878C5 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 006878C6 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 006878C9 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 006878CB mov [esp+0x20], esp
        W32(c.eax, c.ecx);  // 006878CF mov [eax], ecx
        CallAt(c, 0x0011E570, 0x006878D6);  // 006878D1 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006878D6 add esp, 0x08
    }
    Push(c, 0x8144F0u);  // 006878D9 push 0x8144F0
    c.ecx = c.esp + 0x18u;  // 006878DE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006878E7);  // 006878E2 call 0x0011EB50
    Push(c, c.ebp);  // 006878E7 push ebp
    c.edx = c.esp + 0x2Cu;  // 006878E8 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006878EC push edx
    c.eax = 0x2D36ED4Eu;  // 006878ED mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006878F2 push eax
    c.eax = c.esp + 0x20u;  // 006878F3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006878F7 push eax
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 006878F8 mov byte ptr [esp+0x64], 0x09
    CallAt(c, 0x0011F5D0, 0x00687902);  // 006878FD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00687902 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00687905 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687909 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687913);  // 0068790E call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 00687913 mov ecx, [esp+0x30]
    c.eax = 0u;  // 00687917 xor eax, eax
    c.edi = 0u;  // 00687919 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0068791D setnle al
    if (c.eax == c.ebp) goto loc_00687978;  // 00687922 jz 0x00687978
loc_00687924:
    if (c.edi < c.ecx) {  // 00687926 jnb 0x00687931
        c.ecx = R32(c.esp + 0x28u);  // 00687928 mov ecx, [esp+0x28]
        c.ebp = c.ecx + c.edi * 4;  // 0068792C lea ebp, [ecx+edi*4]
        goto loc_00687949;  // 0068792F jmp 0x00687949
    }
    c.eax = c.edi + 0x1u;  // 00687931 lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 00687934 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00687937 push edx
    Push(c, c.eax);  // 00687938 push eax
    c.ecx = c.esp + 0x30u;  // 00687939 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00687942);  // 0068793D call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 00687942 mov eax, [esp+0x28]
    c.ebp = c.eax + c.edi * 4;  // 00687946 lea ebp, [eax+edi*4]
loc_00687949:
    c.ecx = c.esp + 0x18u;  // 00687949 lea ecx, [esp+0x18]
    Push(c, 0x7F64F4u);  // 0068794D push 0x7F64F4
    Push(c, c.ecx);  // 00687952 push ecx
    CallAt(c, 0x0011D890, 0x00687958);  // 00687953 call 0x0011D890
    c.eax = R32(c.eax);  // 00687958 mov eax, [eax]
    c.ecx = R32(c.ebp);  // 0068795A mov ecx, [ebp]
    Push(c, c.eax);  // 0068795D push eax
    Push(c, c.ecx);  // 0068795E push ecx
    CallAt(c, R32(0x9221A4u), 0x00687965);  // 0068795F call [0x009221A4]
    c.ecx = R32(c.esp + 0x40u);  // 00687965 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x10u;  // 00687969 add esp, 0x10
    c.edi = c.edi + 1u;  // 0068796C inc edi
    c.eax = 0u;  // 0068796D xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 00687971 setl al
    if (c.eax != 0) goto loc_00687924;  // 00687976 jnz 0x00687924
loc_00687978:
    c.edx = R32(0x921F4Cu);  // 00687978 mov edx, [0x00921F4C]
    W32(c.edx + 0x158u, 0x2u);  // 0068797E mov dword ptr [edx+0x158], 0x02
    c.eax = R32(0x921F4Cu);  // 00687988 mov eax, [0x00921F4C]
    W8(c.eax + 0x8F0u, uint8_t(0x1u));  // 0068798D mov byte ptr [eax+0x8F0], 0x01
    c.ecx = R32(0x921F4Cu);  // 00687994 mov ecx, [0x00921F4C]
    W32(c.ecx + 0xF8u, 0x0u);  // 0068799A mov dword ptr [ecx+0xF8], 0x00
    Push(c, 0x832084u);  // 006879A4 push 0x832084
    c.ecx = c.esp + 0x18u;  // 006879A9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006879B2);  // 006879AD call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 006879B2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006879B6 push edx
    c.eax = c.esp + 0x38u;  // 006879B7 lea eax, [esp+0x38]
    Push(c, c.eax);  // 006879BB push eax
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 006879BC mov byte ptr [esp+0x5C], 0x0A
    CallAt(c, R32(0x9223D0u), 0x006879C7);  // 006879C1 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 006879C7 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006879CA lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006879CE mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006879D8);  // 006879D3 call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 006879D8 mov eax, [esp+0x3C]
    c.ecx = 0u;  // 006879DC xor ecx, ecx
    c.edi = 0u;  // 006879DE xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006879E2 setnle cl
    if (c.ecx == 0) goto loc_00687A49;  // 006879E7 jz 0x00687A49
    c.esp = c.esp;  // 006879E9 lea esp, [esp]
loc_006879F0:
    if (c.edi < c.eax) {  // 006879F2 jnb 0x006879FD
        c.ecx = R32(c.esp + 0x34u);  // 006879F4 mov ecx, [esp+0x34]
        c.eax = c.ecx + c.edi * 4;  // 006879F8 lea eax, [ecx+edi*4]
        goto loc_00687A15;  // 006879FB jmp 0x00687A15
    }
    c.eax = c.edi + 0x1u;  // 006879FD lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 00687A00 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00687A03 push edx
    Push(c, c.eax);  // 00687A04 push eax
    c.ecx = c.esp + 0x3Cu;  // 00687A05 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x00687A0E);  // 00687A09 call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 00687A0E mov eax, [esp+0x34]
    c.eax = c.eax + c.edi * 4;  // 00687A12 lea eax, [eax+edi*4]
loc_00687A15:
    c.edx = R32(c.eax);  // 00687A15 mov edx, [eax]
    Push(c, c.ecx);  // 00687A17 push ecx
    c.ecx = c.esp;  // 00687A18 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687A1A mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 00687A1E mov [ecx], edx
    CallAt(c, 0x001929D0, 0x00687A25);  // 00687A20 call 0x001929D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00687A25 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00687A27 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00687A2C jz 0x00687A39
        c.eax = R32(0x921F4Cu);  // 00687A2E mov eax, [0x00921F4C]
        W32(c.eax + 0xF8u, R32(c.eax + 0xF8u) + 1u);  // 00687A33 inc [eax+0xF8]
    }
    c.eax = R32(c.esp + 0x3Cu);  // 00687A39 mov eax, [esp+0x3C]
    c.edi = c.edi + 1u;  // 00687A3D inc edi
    c.ecx = 0u;  // 00687A3E xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 00687A42 setl cl
    if (c.ecx != 0) goto loc_006879F0;  // 00687A47 jnz 0x006879F0
loc_00687A49:
    Push(c, 0x81563Cu);  // 00687A49 push 0x81563C
    c.ecx = c.esp + 0x18u;  // 00687A4E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00687A57);  // 00687A52 call 0x0011EB50
    Push(c, 0x0u);  // 00687A57 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 00687A59 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00687A5D push ecx
    c.eax = 0x2D36ED4Eu;  // 00687A5E mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00687A63 push eax
    c.edx = c.esp + 0x20u;  // 00687A64 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00687A68 push edx
    W8(c.esp + 0x64u, uint8_t(0xBu));  // 00687A69 mov byte ptr [esp+0x64], 0x0B
    CallAt(c, 0x0011F5D0, 0x00687A73);  // 00687A6E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00687A73 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00687A76 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687A7A mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687A84);  // 00687A7F call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 00687A84 mov ecx, [esp+0x30]
    c.eax = 0u;  // 00687A88 xor eax, eax
    c.ebp = 0u;  // 00687A8A xor ebp, ebp
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00687A8E setnle al
    if (c.eax == 0) goto loc_00687B7F;  // 00687A93 jz 0x00687B7F
    c.esp = c.esp;  // 00687A99 lea esp, [esp]
loc_00687AA0:
    if (c.ebp < c.ecx) {  // 00687AA2 jnb 0x00687AAD
        c.eax = R32(c.esp + 0x28u);  // 00687AA4 mov eax, [esp+0x28]
        c.edi = c.eax + c.ebp * 4;  // 00687AA8 lea edi, [eax+ebp*4]
        goto loc_00687AC5;  // 00687AAB jmp 0x00687AC5
    }
    c.eax = c.ebp + 0x1u;  // 00687AAD lea eax, [ebp+0x01]
    c.ecx = c.eax + 0x3u;  // 00687AB0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00687AB3 push ecx
    Push(c, c.eax);  // 00687AB4 push eax
    c.ecx = c.esp + 0x30u;  // 00687AB5 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00687ABE);  // 00687AB9 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 00687ABE mov edx, [esp+0x28]
    c.edi = c.edx + c.ebp * 4;  // 00687AC2 lea edi, [edx+ebp*4]
loc_00687AC5:
    c.eax = c.esp + 0x18u;  // 00687AC5 lea eax, [esp+0x18]
    Push(c, 0x7F64F4u);  // 00687AC9 push 0x7F64F4
    Push(c, c.eax);  // 00687ACE push eax
    CallAt(c, 0x0011D890, 0x00687AD4);  // 00687ACF call 0x0011D890
    c.eax = R32(c.eax);  // 00687AD4 mov eax, [eax]
    c.ecx = R32(c.edi);  // 00687AD6 mov ecx, [edi]
    Push(c, c.eax);  // 00687AD8 push eax
    Push(c, c.ecx);  // 00687AD9 push ecx
    CallAt(c, R32(0x9221A4u), 0x00687AE0);  // 00687ADA call [0x009221A4]
    c.ecx = R32(0x921F4Cu);  // 00687AE0 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x158u);  // 00687AE6 mov eax, [ecx+0x158]
    c.eax = c.eax - R32(c.ecx + 0xF8u);  // 00687AEC sub eax, [ecx+0xF8]
    c.edx = 0u;  // 00687AF2 xor edx, edx
    c.esp = c.esp + 0x10u;  // 00687AF4 add esp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00687AF9 setnle dl
    c.eax = c.edx;  // 00687AFC mov eax, edx
    if (c.eax == 0) goto loc_00687B5A;  // 00687B00 jz 0x00687B5A
    Push(c, c.ecx);  // 00687B02 push ecx
    c.eax = c.esp;  // 00687B03 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00687B05 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00687B09 mov [eax], esi
    CallAt(c, 0x001929D0, 0x00687B10);  // 00687B0B call 0x001929D0
    W8(c.eax, uint8_t(0x1u));  // 00687B10 mov byte ptr [eax], 0x01
    c.eax = R32(0x921F4Cu);  // 00687B13 mov eax, [0x00921F4C]
    c.edx = R32(c.eax + 0xF8u);  // 00687B18 mov edx, [eax+0xF8]
    c.esp = c.esp + 0x4u;  // 00687B1E add esp, 0x04
    c.edx = c.edx + 1u;  // 00687B21 inc edx
    W32(c.eax + 0xF8u, c.edx);  // 00687B22 mov [eax+0xF8], edx
    c.eax = R32(0x921F4Cu);  // 00687B28 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00687B2F jz 0x00687B36
        c.ecx = c.eax + 0x4u;  // 00687B31 lea ecx, [eax+0x04]
        goto loc_00687B38;  // 00687B34 jmp 0x00687B38
    }
    c.ecx = 0u;  // 00687B36 xor ecx, ecx
loc_00687B38:
    Push(c, c.ecx);  // 00687B38 push ecx
    c.eax = c.esp;  // 00687B39 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00687B3B mov [esp+0x18], esp
    Push(c, c.ecx);  // 00687B3F push ecx
    W32(c.eax, c.esi);  // 00687B40 mov [eax], esi
    c.ecx = R32(c.ecx);  // 00687B42 mov ecx, [ecx]
    c.eax = c.esp;  // 00687B44 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687B46 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00687B4A mov [eax], ecx
    CallAt(c, 0x00662250, 0x00687B51);  // 00687B4C call 0x00662250
    c.ecx = R32(0x921F4Cu);  // 00687B51 mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00687B57 add esp, 0x08
loc_00687B5A:
    c.ecx = R32(c.ecx + 0x8E8u);  // 00687B5A mov ecx, [ecx+0x8E8]
    Push(c, c.ecx);  // 00687B60 push ecx
    Push(c, c.esi);  // 00687B61 push esi
    CallAt(c, R32(0x92268Cu), 0x00687B68);  // 00687B62 call [0x0092268C]
    c.ecx = R32(c.esp + 0x38u);  // 00687B68 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 00687B6C add esp, 0x08
    c.ebp = c.ebp + 1u;  // 00687B6F inc ebp
    c.eax = 0u;  // 00687B70 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.ecx)) ? 1u : 0u);  // 00687B74 setl al
    if (c.eax != 0) goto loc_00687AA0;  // 00687B79 jnz 0x00687AA0
loc_00687B7F:
    c.eax = R32(0x921F4Cu);  // 00687B7F mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00687B86 jz 0x00687B8D
        c.eax = c.eax + 0x4u;  // 00687B88 add eax, 0x04
        goto loc_00687B8F;  // 00687B8B jmp 0x00687B8F
    }
    c.eax = 0u;  // 00687B8D xor eax, eax
loc_00687B8F:
    LoadSS(c, 0, R32(0x83EF10u));  // 00687B8F movss xmm0, dword ptr [0x0083EF10]
    c.esi = R32(c.eax);  // 00687B97 mov esi, [eax]
    Push(c, 0x10u);  // 00687B99 push 0x10
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00687B9B movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x00687BA7);  // 00687BA1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00687BA7 add esp, 0x04
    ua = c.eax;
    c.ebp = 0x678530u;  // 00687BAC mov ebp, 0x678530
    if (ua != 0) {  // 00687BB1 jz 0x00687BC8
        c.edx = R32(c.esp + 0x14u);  // 00687BB3 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 00687BB7 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, c.ebp);  // 00687BBD mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00687BC0 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 00687BC3 mov [eax+0x0C], edx
        goto loc_00687BCA;  // 00687BC6 jmp 0x00687BCA
    }
    c.eax = 0u;  // 00687BC8 xor eax, eax
loc_00687BCA:
    Push(c, 0x0u);  // 00687BCA push 0x00
    Push(c, c.eax);  // 00687BCC push eax
    Push(c, c.esi);  // 00687BCD push esi
    Push(c, 0x0u);  // 00687BCE push 0x00
    Push(c, 0x0u);  // 00687BD0 push 0x00
    Push(c, 0x0u);  // 00687BD2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00687BDA);  // 00687BD4 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00687BDA mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00687BDF add esp, 0x18
    if (c.eax != 0) {  // 00687BE4 jz 0x00687BEB
        c.esi = c.eax + 0x4u;  // 00687BE6 lea esi, [eax+0x04]
        goto loc_00687BED;  // 00687BE9 jmp 0x00687BED
    }
    c.esi = 0u;  // 00687BEB xor esi, esi
loc_00687BED:
    Push(c, c.ecx);  // 00687BED push ecx
    c.ecx = c.esp;  // 00687BEE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687BF0 mov [esp+0x1C], esp
    Push(c, 0x814EF8u);  // 00687BF4 push 0x814EF8
    CallAt(c, 0x0011EB50, 0x00687BFE);  // 00687BF9 call 0x0011EB50
    Push(c, c.ecx);  // 00687BFE push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00687BFF mov [esp+0x1C], esp
    c.eax = c.esp;  // 00687C03 mov eax, esp
    Push(c, c.ecx);  // 00687C05 push ecx
    c.ecx = c.esp;  // 00687C06 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00687C08 mov [esp+0x20], esp
    Push(c, 0x8144F0u);  // 00687C0C push 0x8144F0
    W8(c.esp + 0x64u, uint8_t(0xCu));  // 00687C11 mov byte ptr [esp+0x64], 0x0C
    W32(c.eax, 0x5u);  // 00687C16 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x00687C21);  // 00687C1C call 0x0011EB50
    Push(c, c.ecx);  // 00687C21 push ecx
    c.ecx = R32(c.esi);  // 00687C22 mov ecx, [esi]
    c.eax = c.esp;  // 00687C24 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00687C26 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00687C2A mov [eax], ecx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00687C2C mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0067A560, 0x00687C36);  // 00687C31 call 0x0067A560
    c.eax = R32(c.esp + 0x34u);  // 00687C36 mov eax, [esp+0x34]
    c.ecx = 0u;  // 00687C3A xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 00687C3C add esp, 0x10
    c.edi = 0u;  // 00687C3F xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00687C43 setnle cl
    if (c.ecx == 0) goto loc_00687D68;  // 00687C48 jz 0x00687D68
    SetLow8(c.ebx, 0xEu);  // 00687C4E mov bl, 0x0E
loc_00687C50:
    if (c.edi >= c.eax) {  // 00687C52 jb 0x00687C65
        c.eax = c.edi + 0x1u;  // 00687C54 lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 00687C57 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00687C5A push ecx
        Push(c, c.eax);  // 00687C5B push eax
        c.ecx = c.esp + 0x24u;  // 00687C5C lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00687C65);  // 00687C60 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x1Cu);  // 00687C65 mov edx, [esp+0x1C]
    c.eax = c.edx + c.edi * 4;  // 00687C69 lea eax, [edx+edi*4]
    c.eax = R32(c.eax);  // 00687C6C mov eax, [eax]
    Push(c, 0x0u);  // 00687C6E push 0x00
    Push(c, c.eax);  // 00687C70 push eax
    CallAt(c, R32(0x922520u), 0x00687C77);  // 00687C71 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00687C77 add esp, 0x08
    Push(c, 0x815604u);  // 00687C7A push 0x815604
    c.ecx = c.esp + 0x18u;  // 00687C7F lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00687C83 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00687C8A);  // 00687C85 call 0x0011EB50
    Push(c, c.ecx);  // 00687C8A push ecx
    c.eax = c.esp + 0x18u;  // 00687C8B lea eax, [esp+0x18]
    c.ecx = c.esp;  // 00687C8F mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687C91 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00687C95 push eax
    W8(c.esp + 0x5Cu, uint8_t(0xDu));  // 00687C96 mov byte ptr [esp+0x5C], 0x0D
    CallAt(c, 0x0011D5E0, 0x00687CA0);  // 00687C9B call 0x0011D5E0
    Push(c, c.esi);  // 00687CA0 push esi
    CallAt(c, R32(0x922B54u), 0x00687CA7);  // 00687CA1 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00687CA7 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00687CAA lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687CAE mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687CB8);  // 00687CB3 call 0x0011D640
    Push(c, 0x8144F0u);  // 00687CB8 push 0x8144F0
    c.ecx = c.esp + 0x14u;  // 00687CBD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00687CC6);  // 00687CC1 call 0x0011EB50
    Push(c, c.ecx);  // 00687CC6 push ecx
    c.edx = c.esp + 0x14u;  // 00687CC7 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00687CCB mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687CCD mov [esp+0x1C], esp
    Push(c, c.edx);  // 00687CD1 push edx
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00687CD2 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D5E0, 0x00687CDB);  // 00687CD6 call 0x0011D5E0
    Push(c, c.esi);  // 00687CDB push esi
    CallAt(c, R32(0x922C1Cu), 0x00687CE2);  // 00687CDC call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00687CE2 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00687CE5 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687CE9 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687CF3);  // 00687CEE call 0x0011D640
    Push(c, 0x0u);  // 00687CF3 push 0x00
    Push(c, c.esi);  // 00687CF5 push esi
    CallAt(c, R32(0x922D24u), 0x00687CFC);  // 00687CF6 call [0x00922D24]
    Push(c, 0x42000000u);  // 00687CFC push 0x42000000
    Push(c, c.esi);  // 00687D01 push esi
    CallAt(c, R32(0x922DF4u), 0x00687D08);  // 00687D02 call [0x00922DF4]
    Push(c, 0x3EB33333u);  // 00687D08 push 0x3EB33333
    Push(c, c.esi);  // 00687D0D push esi
    CallAt(c, R32(0x922C5Cu), 0x00687D14);  // 00687D0E call [0x00922C5C]
    Push(c, 0xCu);  // 00687D14 push 0x0C
    CallAt(c, R32(0x922928u), 0x00687D1C);  // 00687D16 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00687D1C add esp, 0x1C
    if (c.eax != 0) {  // 00687D21 jz 0x00687D35
        W32(c.eax, 0x7F5BA0u);  // 00687D23 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67CA80u);  // 00687D29 mov dword ptr [eax+0x04], 0x67CA80
        W32(c.eax + 0x8u, c.esi);  // 00687D30 mov [eax+0x08], esi
        goto loc_00687D37;  // 00687D33 jmp 0x00687D37
    }
    c.eax = 0u;  // 00687D35 xor eax, eax
loc_00687D37:
    Push(c, 0x0u);  // 00687D37 push 0x00
    Push(c, c.eax);  // 00687D39 push eax
    Push(c, c.esi);  // 00687D3A push esi
    Push(c, 0x0u);  // 00687D3B push 0x00
    Push(c, 0x0u);  // 00687D3D push 0x00
    Push(c, 0x0u);  // 00687D3F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00687D47);  // 00687D41 call [0x0092216C]
    Push(c, 0x3E4CCCCDu);  // 00687D47 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00687D51);  // 00687D4C call 0x0011E4F0
    c.eax = R32(c.esp + 0x40u);  // 00687D51 mov eax, [esp+0x40]
    c.esp = c.esp + 0x1Cu;  // 00687D55 add esp, 0x1C
    c.edi = c.edi + 1u;  // 00687D58 inc edi
    c.ecx = 0u;  // 00687D59 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 00687D5D setl cl
    if (c.ecx != 0) goto loc_00687C50;  // 00687D62 jnz 0x00687C50
loc_00687D68:
    c.eax = R32(0x921F4Cu);  // 00687D68 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00687D6F jz 0x00687D76
        c.eax = c.eax + 0x4u;  // 00687D71 add eax, 0x04
        goto loc_00687D78;  // 00687D74 jmp 0x00687D78
    }
    c.eax = 0u;  // 00687D76 xor eax, eax
loc_00687D78:
    LoadSS(c, 0, R32(0x83EF10u));  // 00687D78 movss xmm0, dword ptr [0x0083EF10]
    c.esi = R32(c.eax);  // 00687D80 mov esi, [eax]
    Push(c, 0x10u);  // 00687D82 push 0x10
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00687D84 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x00687D90);  // 00687D8A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00687D90 add esp, 0x04
    if (c.eax != 0) {  // 00687D95 jz 0x00687DAC
        c.ecx = R32(c.esp + 0x14u);  // 00687D97 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 00687D9B mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, c.ebp);  // 00687DA1 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00687DA4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00687DA7 mov [eax+0x0C], ecx
        goto loc_00687DAE;  // 00687DAA jmp 0x00687DAE
    }
    c.eax = 0u;  // 00687DAC xor eax, eax
loc_00687DAE:
    Push(c, 0x0u);  // 00687DAE push 0x00
    Push(c, c.eax);  // 00687DB0 push eax
    Push(c, c.esi);  // 00687DB1 push esi
    Push(c, 0x0u);  // 00687DB2 push 0x00
    Push(c, 0x0u);  // 00687DB4 push 0x00
    Push(c, 0x0u);  // 00687DB6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00687DBE);  // 00687DB8 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00687DBE mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00687DC3 add esp, 0x18
    if (c.eax != 0) {  // 00687DC8 jz 0x00687DCF
        c.esi = c.eax + 0x4u;  // 00687DCA lea esi, [eax+0x04]
        goto loc_00687DD1;  // 00687DCD jmp 0x00687DD1
    }
    c.esi = 0u;  // 00687DCF xor esi, esi
loc_00687DD1:
    Push(c, c.ecx);  // 00687DD1 push ecx
    c.ecx = c.esp;  // 00687DD2 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687DD4 mov [esp+0x1C], esp
    Push(c, 0x814EF8u);  // 00687DD8 push 0x814EF8
    CallAt(c, 0x0011EB50, 0x00687DE2);  // 00687DDD call 0x0011EB50
    Push(c, c.ecx);  // 00687DE2 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00687DE3 mov [esp+0x1C], esp
    c.eax = c.esp;  // 00687DE7 mov eax, esp
    Push(c, c.ecx);  // 00687DE9 push ecx
    c.ecx = c.esp;  // 00687DEA mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00687DEC mov [esp+0x20], esp
    Push(c, 0x8144F0u);  // 00687DF0 push 0x8144F0
    W8(c.esp + 0x64u, uint8_t(0xFu));  // 00687DF5 mov byte ptr [esp+0x64], 0x0F
    W32(c.eax, 0x5u);  // 00687DFA mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x00687E05);  // 00687E00 call 0x0011EB50
    c.edx = R32(c.esi);  // 00687E05 mov edx, [esi]
    Push(c, c.ecx);  // 00687E07 push ecx
    c.eax = c.esp;  // 00687E08 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00687E0A mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00687E0E mov [eax], edx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00687E10 mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0067A560, 0x00687E1A);  // 00687E15 call 0x0067A560
    c.esp = c.esp + 0x10u;  // 00687E1A add esp, 0x10
    Push(c, 0x8155F8u);  // 00687E1D push 0x8155F8
    c.ecx = c.esp + 0x18u;  // 00687E22 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00687E2B);  // 00687E26 call 0x0011EB50
    Push(c, 0x0u);  // 00687E2B push 0x00
    c.ecx = c.esp + 0x20u;  // 00687E2D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00687E31 push ecx
    c.eax = 0xD786B4Cu;  // 00687E32 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00687E37 push eax
    c.edx = c.esp + 0x20u;  // 00687E38 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00687E3C push edx
    W8(c.esp + 0x64u, uint8_t(0x10u));  // 00687E3D mov byte ptr [esp+0x64], 0x10
    CallAt(c, 0x0011F5D0, 0x00687E47);  // 00687E42 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00687E47 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00687E4A lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687E4E mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687E58);  // 00687E53 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00687E58 mov eax, [esp+0x24]
    c.ecx = 0u;  // 00687E5C xor ecx, ecx
    c.edi = 0u;  // 00687E5E xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00687E62 setnle cl
    if (c.ecx == 0) goto loc_00687F85;  // 00687E67 jz 0x00687F85
    SetLow8(c.ebx, 0x12u);  // 00687E6D mov bl, 0x12
    c.ebp = 0x67CA80u;  // 00687E6F mov ebp, 0x67CA80
loc_00687E74:
    if (c.edi < c.eax) {  // 00687E76 jnb 0x00687E81
        c.eax = R32(c.esp + 0x1Cu);  // 00687E78 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi * 4;  // 00687E7C lea eax, [eax+edi*4]
        goto loc_00687E99;  // 00687E7F jmp 0x00687E99
    }
    c.eax = c.edi + 0x1u;  // 00687E81 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00687E84 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00687E87 push ecx
    Push(c, c.eax);  // 00687E88 push eax
    c.ecx = c.esp + 0x24u;  // 00687E89 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00687E92);  // 00687E8D call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00687E92 mov edx, [esp+0x1C]
    c.eax = c.edx + c.edi * 4;  // 00687E96 lea eax, [edx+edi*4]
loc_00687E99:
    c.eax = R32(c.eax);  // 00687E99 mov eax, [eax]
    Push(c, 0x0u);  // 00687E9B push 0x00
    Push(c, c.eax);  // 00687E9D push eax
    CallAt(c, R32(0x922520u), 0x00687EA4);  // 00687E9E call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00687EA4 add esp, 0x08
    Push(c, 0x8155E8u);  // 00687EA7 push 0x8155E8
    c.ecx = c.esp + 0x18u;  // 00687EAC lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00687EB0 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00687EB7);  // 00687EB2 call 0x0011EB50
    Push(c, c.ecx);  // 00687EB7 push ecx
    c.eax = c.esp + 0x18u;  // 00687EB8 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 00687EBC mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687EBE mov [esp+0x1C], esp
    Push(c, c.eax);  // 00687EC2 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x11u));  // 00687EC3 mov byte ptr [esp+0x5C], 0x11
    CallAt(c, 0x0011D5E0, 0x00687ECD);  // 00687EC8 call 0x0011D5E0
    Push(c, c.esi);  // 00687ECD push esi
    CallAt(c, R32(0x922B54u), 0x00687ED4);  // 00687ECE call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00687ED4 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00687ED7 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687EDB mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687EE5);  // 00687EE0 call 0x0011D640
    Push(c, 0x8144DCu);  // 00687EE5 push 0x8144DC
    c.ecx = c.esp + 0x14u;  // 00687EEA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00687EF3);  // 00687EEE call 0x0011EB50
    Push(c, c.ecx);  // 00687EF3 push ecx
    c.edx = c.esp + 0x14u;  // 00687EF4 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00687EF8 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687EFA mov [esp+0x1C], esp
    Push(c, c.edx);  // 00687EFE push edx
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00687EFF mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D5E0, 0x00687F08);  // 00687F03 call 0x0011D5E0
    Push(c, c.esi);  // 00687F08 push esi
    CallAt(c, R32(0x922C1Cu), 0x00687F0F);  // 00687F09 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00687F0F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00687F12 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00687F16 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00687F20);  // 00687F1B call 0x0011D640
    Push(c, 0x0u);  // 00687F20 push 0x00
    Push(c, c.esi);  // 00687F22 push esi
    CallAt(c, R32(0x922D24u), 0x00687F29);  // 00687F23 call [0x00922D24]
    Push(c, 0x42000000u);  // 00687F29 push 0x42000000
    Push(c, c.esi);  // 00687F2E push esi
    CallAt(c, R32(0x922DF4u), 0x00687F35);  // 00687F2F call [0x00922DF4]
    Push(c, 0xCu);  // 00687F35 push 0x0C
    CallAt(c, R32(0x922928u), 0x00687F3D);  // 00687F37 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00687F3D add esp, 0x14
    if (c.eax != 0) {  // 00687F42 jz 0x00687F52
        W32(c.eax, 0x7F5BA0u);  // 00687F44 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00687F4A mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00687F4D mov [eax+0x08], esi
        goto loc_00687F54;  // 00687F50 jmp 0x00687F54
    }
    c.eax = 0u;  // 00687F52 xor eax, eax
loc_00687F54:
    Push(c, 0x0u);  // 00687F54 push 0x00
    Push(c, c.eax);  // 00687F56 push eax
    Push(c, c.esi);  // 00687F57 push esi
    Push(c, 0x0u);  // 00687F58 push 0x00
    Push(c, 0x0u);  // 00687F5A push 0x00
    Push(c, 0x0u);  // 00687F5C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00687F64);  // 00687F5E call [0x0092216C]
    Push(c, 0x3E4CCCCDu);  // 00687F64 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00687F6E);  // 00687F69 call 0x0011E4F0
    c.eax = R32(c.esp + 0x40u);  // 00687F6E mov eax, [esp+0x40]
    c.esp = c.esp + 0x1Cu;  // 00687F72 add esp, 0x1C
    c.edi = c.edi + 1u;  // 00687F75 inc edi
    c.ecx = 0u;  // 00687F76 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 00687F7A setl cl
    if (c.ecx != 0) goto loc_00687E74;  // 00687F7F jnz 0x00687E74
loc_00687F85:
    c.eax = R32(0x921F4Cu);  // 00687F85 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00687F8C jz 0x00687F93
        c.esi = c.eax + 0x4u;  // 00687F8E lea esi, [eax+0x04]
        goto loc_00687F95;  // 00687F91 jmp 0x00687F95
    }
    c.esi = 0u;  // 00687F93 xor esi, esi
loc_00687F95:
    Push(c, c.ecx);  // 00687F95 push ecx
    c.ecx = c.esp;  // 00687F96 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00687F98 mov [esp+0x1C], esp
    Push(c, 0x8155DCu);  // 00687F9C push 0x8155DC
    CallAt(c, 0x0011EB50, 0x00687FA6);  // 00687FA1 call 0x0011EB50
    Push(c, c.ecx);  // 00687FA6 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00687FA7 mov [esp+0x1C], esp
    c.eax = c.esp;  // 00687FAB mov eax, esp
    Push(c, c.ecx);  // 00687FAD push ecx
    c.ecx = c.esp;  // 00687FAE mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00687FB0 mov [esp+0x20], esp
    Push(c, 0x8144DCu);  // 00687FB4 push 0x8144DC
    W8(c.esp + 0x64u, uint8_t(0x13u));  // 00687FB9 mov byte ptr [esp+0x64], 0x13
    W32(c.eax, 0x5u);  // 00687FBE mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x00687FC9);  // 00687FC4 call 0x0011EB50
    Push(c, c.ecx);  // 00687FC9 push ecx
    c.ecx = R32(c.esi);  // 00687FCA mov ecx, [esi]
    c.eax = c.esp;  // 00687FCC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00687FCE mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00687FD2 mov [eax], ecx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00687FD4 mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0067A560, 0x00687FDE);  // 00687FD9 call 0x0067A560
    c.eax = R32(c.esp + 0x34u);  // 00687FDE mov eax, [esp+0x34]
    c.ecx = 0u;  // 00687FE2 xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 00687FE4 add esp, 0x10
    c.edi = 0u;  // 00687FE7 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00687FEB setnle cl
    if (c.ecx == 0) goto loc_00688114;  // 00687FF0 jz 0x00688114
    SetLow8(c.ebx, 0x15u);  // 00687FF6 mov bl, 0x15
    c.ebp = 0x67CA80u;  // 00687FF8 mov ebp, 0x67CA80
    c.ecx = c.ecx;  // 00687FFD lea ecx, [ecx]
loc_00688000:
    if (c.edi >= c.eax) {  // 00688002 jb 0x00688015
        c.eax = c.edi + 0x1u;  // 00688004 lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 00688007 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0068800A push ecx
        Push(c, c.eax);  // 0068800B push eax
        c.ecx = c.esp + 0x24u;  // 0068800C lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00688015);  // 00688010 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x1Cu);  // 00688015 mov edx, [esp+0x1C]
    c.eax = c.edx + c.edi * 4;  // 00688019 lea eax, [edx+edi*4]
    c.eax = R32(c.eax);  // 0068801C mov eax, [eax]
    Push(c, 0x0u);  // 0068801E push 0x00
    Push(c, c.eax);  // 00688020 push eax
    CallAt(c, R32(0x922520u), 0x00688027);  // 00688021 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00688027 add esp, 0x08
    Push(c, 0x8155E8u);  // 0068802A push 0x8155E8
    c.ecx = c.esp + 0x18u;  // 0068802F lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00688033 mov esi, eax
    CallAt(c, 0x0011EB50, 0x0068803A);  // 00688035 call 0x0011EB50
    Push(c, c.ecx);  // 0068803A push ecx
    c.eax = c.esp + 0x18u;  // 0068803B lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0068803F mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00688041 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00688045 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x14u));  // 00688046 mov byte ptr [esp+0x5C], 0x14
    CallAt(c, 0x0011D5E0, 0x00688050);  // 0068804B call 0x0011D5E0
    Push(c, c.esi);  // 00688050 push esi
    CallAt(c, R32(0x922B54u), 0x00688057);  // 00688051 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00688057 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068805A lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0068805E mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00688068);  // 00688063 call 0x0011D640
    Push(c, 0x8144DCu);  // 00688068 push 0x8144DC
    c.ecx = c.esp + 0x14u;  // 0068806D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00688076);  // 00688071 call 0x0011EB50
    Push(c, c.ecx);  // 00688076 push ecx
    c.edx = c.esp + 0x14u;  // 00688077 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0068807B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068807D mov [esp+0x1C], esp
    Push(c, c.edx);  // 00688081 push edx
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00688082 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D5E0, 0x0068808B);  // 00688086 call 0x0011D5E0
    Push(c, c.esi);  // 0068808B push esi
    CallAt(c, R32(0x922C1Cu), 0x00688092);  // 0068808C call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00688092 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00688095 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00688099 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006880A3);  // 0068809E call 0x0011D640
    Push(c, 0x0u);  // 006880A3 push 0x00
    Push(c, c.esi);  // 006880A5 push esi
    CallAt(c, R32(0x922D24u), 0x006880AC);  // 006880A6 call [0x00922D24]
    Push(c, 0x42000000u);  // 006880AC push 0x42000000
    Push(c, c.esi);  // 006880B1 push esi
    CallAt(c, R32(0x922DF4u), 0x006880B8);  // 006880B2 call [0x00922DF4]
    Push(c, 0x3F400000u);  // 006880B8 push 0x3F400000
    Push(c, c.esi);  // 006880BD push esi
    CallAt(c, R32(0x922C5Cu), 0x006880C4);  // 006880BE call [0x00922C5C]
    Push(c, 0xCu);  // 006880C4 push 0x0C
    CallAt(c, R32(0x922928u), 0x006880CC);  // 006880C6 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006880CC add esp, 0x1C
    if (c.eax != 0) {  // 006880D1 jz 0x006880E1
        W32(c.eax, 0x7F5BA0u);  // 006880D3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 006880D9 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 006880DC mov [eax+0x08], esi
        goto loc_006880E3;  // 006880DF jmp 0x006880E3
    }
    c.eax = 0u;  // 006880E1 xor eax, eax
loc_006880E3:
    Push(c, 0x0u);  // 006880E3 push 0x00
    Push(c, c.eax);  // 006880E5 push eax
    Push(c, c.esi);  // 006880E6 push esi
    Push(c, 0x0u);  // 006880E7 push 0x00
    Push(c, 0x0u);  // 006880E9 push 0x00
    Push(c, 0x0u);  // 006880EB push 0x00
    CallAt(c, R32(0x92216Cu), 0x006880F3);  // 006880ED call [0x0092216C]
    Push(c, 0x3E4CCCCDu);  // 006880F3 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x006880FD);  // 006880F8 call 0x0011E4F0
    c.eax = R32(c.esp + 0x40u);  // 006880FD mov eax, [esp+0x40]
    c.esp = c.esp + 0x1Cu;  // 00688101 add esp, 0x1C
    c.edi = c.edi + 1u;  // 00688104 inc edi
    c.ecx = 0u;  // 00688105 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 00688109 setl cl
    if (c.ecx != 0) goto loc_00688000;  // 0068810E jnz 0x00688000
loc_00688114:
    c.eax = R32(0x921F4Cu);  // 00688114 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0068811B jz 0x00688122
        c.esi = c.eax + 0x4u;  // 0068811D lea esi, [eax+0x04]
        goto loc_00688124;  // 00688120 jmp 0x00688124
    }
    c.esi = 0u;  // 00688122 xor esi, esi
loc_00688124:
    Push(c, c.ecx);  // 00688124 push ecx
    c.ecx = c.esp;  // 00688125 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00688127 mov [esp+0x1C], esp
    Push(c, 0x814EA8u);  // 0068812B push 0x814EA8
    CallAt(c, 0x0011EB50, 0x00688135);  // 00688130 call 0x0011EB50
    Push(c, c.ecx);  // 00688135 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00688136 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0068813A mov eax, esp
    Push(c, c.ecx);  // 0068813C push ecx
    c.ecx = c.esp;  // 0068813D mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0068813F mov [esp+0x20], esp
    Push(c, 0x8144DCu);  // 00688143 push 0x8144DC
    W8(c.esp + 0x64u, uint8_t(0x16u));  // 00688148 mov byte ptr [esp+0x64], 0x16
    W32(c.eax, 0x5u);  // 0068814D mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x00688158);  // 00688153 call 0x0011EB50
    Push(c, c.ecx);  // 00688158 push ecx
    c.ecx = R32(c.esi);  // 00688159 mov ecx, [esi]
    c.eax = c.esp;  // 0068815B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0068815D mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00688161 mov [eax], ecx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00688163 mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0067A560, 0x0068816D);  // 00688168 call 0x0067A560
    c.esp = c.esp + 0x10u;  // 0068816D add esp, 0x10
    Push(c, 0x8155D0u);  // 00688170 push 0x8155D0
    c.ecx = c.esp + 0x18u;  // 00688175 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068817E);  // 00688179 call 0x0011EB50
    Push(c, 0x0u);  // 0068817E push 0x00
    c.edx = c.esp + 0x20u;  // 00688180 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00688184 push edx
    c.eax = 0xD786B4Cu;  // 00688185 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0068818A push eax
    c.eax = c.esp + 0x20u;  // 0068818B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0068818F push eax
    W8(c.esp + 0x64u, uint8_t(0x17u));  // 00688190 mov byte ptr [esp+0x64], 0x17
    CallAt(c, 0x0011F5D0, 0x0068819A);  // 00688195 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0068819A add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0068819D lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006881A1 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006881AB);  // 006881A6 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 006881AB mov eax, [esp+0x24]
    c.ecx = 0u;  // 006881AF xor ecx, ecx
    c.edi = 0u;  // 006881B1 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006881B5 setnle cl
    c.ebp = 0u;  // 006881B8 xor ebp, ebp
    if (c.ecx == 0) goto loc_006882E7;  // 006881BC jz 0x006882E7
    SetLow8(c.ebx, 0x19u);  // 006881C2 mov bl, 0x19
loc_006881C4:
    if (c.edi < c.eax) {  // 006881C6 jnb 0x006881D1
        c.ecx = R32(c.esp + 0x1Cu);  // 006881C8 mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.edi * 4;  // 006881CC lea eax, [ecx+edi*4]
        goto loc_006881E9;  // 006881CF jmp 0x006881E9
    }
    c.eax = c.edi + 0x1u;  // 006881D1 lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 006881D4 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006881D7 push edx
    Push(c, c.eax);  // 006881D8 push eax
    c.ecx = c.esp + 0x24u;  // 006881D9 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006881E2);  // 006881DD call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006881E2 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi * 4;  // 006881E6 lea eax, [eax+edi*4]
loc_006881E9:
    c.eax = R32(c.eax);  // 006881E9 mov eax, [eax]
    Push(c, c.ebp);  // 006881EB push ebp
    Push(c, c.eax);  // 006881EC push eax
    CallAt(c, R32(0x922520u), 0x006881F3);  // 006881ED call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006881F3 add esp, 0x08
    Push(c, 0x8155C0u);  // 006881F6 push 0x8155C0
    c.ecx = c.esp + 0x18u;  // 006881FB lea ecx, [esp+0x18]
    c.esi = c.eax;  // 006881FF mov esi, eax
    CallAt(c, 0x0011EB50, 0x00688206);  // 00688201 call 0x0011EB50
    Push(c, c.ecx);  // 00688206 push ecx
    c.edx = c.esp + 0x18u;  // 00688207 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0068820B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068820D mov [esp+0x1C], esp
    Push(c, c.edx);  // 00688211 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x18u));  // 00688212 mov byte ptr [esp+0x5C], 0x18
    CallAt(c, 0x0011D5E0, 0x0068821C);  // 00688217 call 0x0011D5E0
    Push(c, c.esi);  // 0068821C push esi
    CallAt(c, R32(0x922B54u), 0x00688223);  // 0068821D call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00688223 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00688226 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0068822A mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x00688234);  // 0068822F call 0x0011D640
    Push(c, 0x8144C8u);  // 00688234 push 0x8144C8
    c.ecx = c.esp + 0x14u;  // 00688239 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00688242);  // 0068823D call 0x0011EB50
    Push(c, c.ecx);  // 00688242 push ecx
    c.eax = c.esp + 0x14u;  // 00688243 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00688247 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00688249 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0068824D push eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0068824E mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D5E0, 0x00688257);  // 00688252 call 0x0011D5E0
    Push(c, c.esi);  // 00688257 push esi
    CallAt(c, R32(0x922C1Cu), 0x0068825E);  // 00688258 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0068825E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00688261 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00688265 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x0068826F);  // 0068826A call 0x0011D640
    Push(c, c.ebp);  // 0068826F push ebp
    Push(c, c.esi);  // 00688270 push esi
    CallAt(c, R32(0x922D24u), 0x00688277);  // 00688271 call [0x00922D24]
    Push(c, 0x3F400000u);  // 00688277 push 0x3F400000
    Push(c, c.esi);  // 0068827C push esi
    CallAt(c, R32(0x922C5Cu), 0x00688283);  // 0068827D call [0x00922C5C]
    Push(c, c.ebp);  // 00688283 push ebp
    Push(c, c.esi);  // 00688284 push esi
    CallAt(c, R32(0x922D24u), 0x0068828B);  // 00688285 call [0x00922D24]
    Push(c, 0x42000000u);  // 0068828B push 0x42000000
    Push(c, c.esi);  // 00688290 push esi
    CallAt(c, R32(0x922DF4u), 0x00688297);  // 00688291 call [0x00922DF4]
    Push(c, 0xCu);  // 00688297 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068829F);  // 00688299 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 0068829F add esp, 0x24
    if (c.eax != c.ebp) {  // 006882A4 jz 0x006882B8
        W32(c.eax, 0x7F5BA0u);  // 006882A6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67CA80u);  // 006882AC mov dword ptr [eax+0x04], 0x67CA80
        W32(c.eax + 0x8u, c.esi);  // 006882B3 mov [eax+0x08], esi
        goto loc_006882BA;  // 006882B6 jmp 0x006882BA
    }
    c.eax = 0u;  // 006882B8 xor eax, eax
loc_006882BA:
    Push(c, c.ebp);  // 006882BA push ebp
    Push(c, c.eax);  // 006882BB push eax
    Push(c, c.esi);  // 006882BC push esi
    Push(c, c.ebp);  // 006882BD push ebp
    Push(c, c.ebp);  // 006882BE push ebp
    Push(c, c.ebp);  // 006882BF push ebp
    CallAt(c, R32(0x92216Cu), 0x006882C6);  // 006882C0 call [0x0092216C]
    Push(c, 0x3E4CCCCDu);  // 006882C6 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x006882D0);  // 006882CB call 0x0011E4F0
    c.eax = R32(c.esp + 0x40u);  // 006882D0 mov eax, [esp+0x40]
    c.esp = c.esp + 0x1Cu;  // 006882D4 add esp, 0x1C
    c.edi = c.edi + 1u;  // 006882D7 inc edi
    c.ecx = 0u;  // 006882D8 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 006882DC setl cl
    if (c.ecx != c.ebp) goto loc_006881C4;  // 006882E1 jnz 0x006881C4
loc_006882E7:
    c.eax = R32(0x921F4Cu);  // 006882E7 mov eax, [0x00921F4C]
    if (c.eax != c.ebp) {  // 006882EE jz 0x006882F5
        c.ecx = c.eax + 0x4u;  // 006882F0 lea ecx, [eax+0x04]
        goto loc_006882F7;  // 006882F3 jmp 0x006882F7
    }
    c.ecx = 0u;  // 006882F5 xor ecx, ecx
loc_006882F7:
    c.eax = 0x5CF363AAu;  // 006882F7 mov eax, 0x5CF363AA
    Push(c, c.eax);  // 006882FC push eax
    Push(c, c.ecx);  // 006882FD push ecx
    c.ecx = R32(c.ecx);  // 006882FE mov ecx, [ecx]
    c.eax = c.esp;  // 00688300 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00688302 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00688306 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0068830D);  // 00688308 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0068830D add esp, 0x08
    Push(c, 0x8155B4u);  // 00688310 push 0x8155B4
    c.ecx = c.esp + 0x18u;  // 00688315 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0068831E);  // 00688319 call 0x0011EB50
    Push(c, c.ebp);  // 0068831E push ebp
    c.edx = c.esp + 0x20u;  // 0068831F lea edx, [esp+0x20]
    Push(c, c.edx);  // 00688323 push edx
    c.eax = 0xD786B4Cu;  // 00688324 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00688329 push eax
    c.eax = c.esp + 0x20u;  // 0068832A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0068832E push eax
    W8(c.esp + 0x64u, uint8_t(0x1Au));  // 0068832F mov byte ptr [esp+0x64], 0x1A
    CallAt(c, 0x0011F5D0, 0x00688339);  // 00688334 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00688339 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0068833C lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00688340 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x0068834A);  // 00688345 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 0068834A sub esp, 0x0C
    c.ecx = c.esp;  // 0068834D mov ecx, esp
    c.edx = c.esp + 0x28u;  // 0068834F lea edx, [esp+0x28]
    W32(c.esp + 0x24u, c.esp);  // 00688353 mov [esp+0x24], esp
    Push(c, c.edx);  // 00688357 push edx
    W32(c.ecx, c.ebp);  // 00688358 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 0068835A mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0068835D mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x00688365);  // 00688360 call 0x0045C270
    CallAt(c, 0x001B5120, 0x0068836A);  // 00688365 call 0x001B5120
    Push(c, 0x40000000u);  // 0068836A push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00688374);  // 0068836F call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00688374 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8B3u)));  // 00688379 mov cl, byte ptr [eax+0x8B3]
    c.esp = c.esp + 0x10u;  // 0068837F add esp, 0x10
    if ((c.ecx & 0xFF) == 0) {  // 00688384 jnz 0x006883A0
        c.eax = R32(c.eax + 0x4u);  // 00688386 mov eax, [eax+0x04]
        c.ecx = 0x82388976u;  // 00688389 mov ecx, 0x82388976
        Push(c, c.ecx);  // 0068838E push ecx
        Push(c, c.ecx);  // 0068838F push ecx
        c.ecx = c.esp;  // 00688390 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 00688392 mov [esp+0x20], esp
        W32(c.ecx, c.eax);  // 00688396 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0068839D);  // 00688398 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0068839D add esp, 0x08
    }
    Push(c, c.ecx);  // 006883A0 push ecx
    c.eax = c.esp;  // 006883A1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006883A3 mov [esp+0x1C], esp
    W32(c.eax, 0x190u);  // 006883A7 mov dword ptr [eax], 0x190
    CallAt(c, 0x001A61F0, 0x006883B2);  // 006883AD call 0x001A61F0
    Push(c, 0x40000000u);  // 006883B2 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006883BC);  // 006883B7 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 006883BC add esp, 0x08
    Push(c, 0x8155A8u);  // 006883BF push 0x8155A8
    c.ecx = c.esp + 0x18u;  // 006883C4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006883CD);  // 006883C8 call 0x0011EB50
    Push(c, c.ebp);  // 006883CD push ebp
    c.ecx = c.esp + 0x20u;  // 006883CE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006883D2 push ecx
    c.eax = 0xD786B4Cu;  // 006883D3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006883D8 push eax
    c.edx = c.esp + 0x20u;  // 006883D9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006883DD push edx
    W8(c.esp + 0x64u, uint8_t(0x1Bu));  // 006883DE mov byte ptr [esp+0x64], 0x1B
    CallAt(c, 0x0011F5D0, 0x006883E8);  // 006883E3 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006883E8 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006883EB lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006883EF mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006883F9);  // 006883F4 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 006883F9 sub esp, 0x0C
    c.ecx = c.esp;  // 006883FC mov ecx, esp
    c.eax = c.esp + 0x28u;  // 006883FE lea eax, [esp+0x28]
    W32(c.esp + 0x24u, c.esp);  // 00688402 mov [esp+0x24], esp
    Push(c, c.eax);  // 00688406 push eax
    W32(c.ecx, c.ebp);  // 00688407 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 00688409 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0068840C mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x00688414);  // 0068840F call 0x0045C270
    CallAt(c, 0x001B5120, 0x00688419);  // 00688414 call 0x001B5120
    c.eax = R32(0x921F4Cu);  // 00688419 mov eax, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0068841E add esp, 0x0C
    if (c.eax != c.ebp) {  // 00688423 jz 0x0068842A
        c.eax = c.eax + 0x4u;  // 00688425 add eax, 0x04
        goto loc_0068842C;  // 00688428 jmp 0x0068842C
    }
    c.eax = 0u;  // 0068842A xor eax, eax
loc_0068842C:
    c.esi = R32(c.eax);  // 0068842C mov esi, [eax]
    Push(c, 0xCu);  // 0068842E push 0x0C
    CallAt(c, R32(0x922928u), 0x00688436);  // 00688430 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00688436 add esp, 0x04
    if (c.eax != c.ebp) {  // 0068843B jz 0x0068844F
        W32(c.eax, 0x7F5BA0u);  // 0068843D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x671840u);  // 00688443 mov dword ptr [eax+0x04], 0x671840
        W32(c.eax + 0x8u, c.esi);  // 0068844A mov [eax+0x08], esi
        goto loc_00688451;  // 0068844D jmp 0x00688451
    }
    c.eax = 0u;  // 0068844F xor eax, eax
loc_00688451:
    Push(c, c.ebp);  // 00688451 push ebp
    Push(c, c.eax);  // 00688452 push eax
    Push(c, c.esi);  // 00688453 push esi
    Push(c, c.ebp);  // 00688454 push ebp
    Push(c, c.ebp);  // 00688455 push ebp
    Push(c, c.ebp);  // 00688456 push ebp
    CallAt(c, R32(0x92216Cu), 0x0068845D);  // 00688457 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068845D mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x886u)));  // 00688462 mov cl, byte ptr [eax+0x886]
    c.esp = c.esp + 0x18u;  // 00688468 add esp, 0x18
    if ((c.ecx & 0xFF) == 0) {  // 0068846D jnz 0x0068848E
        c.edx = R32(c.eax + 0x4u);  // 0068846F mov edx, [eax+0x04]
        c.ecx = 0x1FDD6F2Au;  // 00688472 mov ecx, 0x1FDD6F2A
        Push(c, c.ecx);  // 00688477 push ecx
        Push(c, c.ecx);  // 00688478 push ecx
        c.ecx = c.esp;  // 00688479 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0068847B mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 0068847F mov [ecx], edx
        CallAt(c, 0x0011E570, 0x00688486);  // 00688481 call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 00688486 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0068848B add esp, 0x08
    }
    c.ecx = R32(0x922E84u);  // 0068848E mov ecx, [0x00922E84]
    W32(c.eax + 0x1D0u, c.ecx);  // 00688494 mov [eax+0x1D0], ecx
    Push(c, 0x814E0Cu);  // 0068849A push 0x814E0C
    c.ecx = c.esp + 0x18u;  // 0068849F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006884A8);  // 006884A3 call 0x0011EB50
    Push(c, c.ebp);  // 006884A8 push ebp
    c.edx = c.esp + 0x20u;  // 006884A9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006884AD push edx
    c.eax = 0x2D36ED4Eu;  // 006884AE mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006884B3 push eax
    c.eax = c.esp + 0x20u;  // 006884B4 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006884B8 push eax
    W8(c.esp + 0x64u, uint8_t(0x1Cu));  // 006884B9 mov byte ptr [esp+0x64], 0x1C
    CallAt(c, 0x0011F5D0, 0x006884C3);  // 006884BE call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006884C3 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006884C6 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006884CA mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006884D4);  // 006884CF call 0x0011D640
    c.esp = c.esp - 0xCu;  // 006884D4 sub esp, 0x0C
    c.ecx = c.esp;  // 006884D7 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006884D9 lea edx, [esp+0x28]
    W32(c.esp + 0x24u, c.esp);  // 006884DD mov [esp+0x24], esp
    Push(c, c.edx);  // 006884E1 push edx
    W32(c.ecx, c.ebp);  // 006884E2 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 006884E4 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 006884E7 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x006884EF);  // 006884EA call 0x0045C270
    CallAt(c, 0x001B5120, 0x006884F4);  // 006884EF call 0x001B5120
    Push(c, 0x41E80000u);  // 006884F4 push 0x41E80000
    CallAt(c, 0x0011E4F0, 0x006884FE);  // 006884F9 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006884FE add esp, 0x0C
    c.eax = c.esp;  // 00688501 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00688503 mov [esp+0x1C], esp
    W32(c.eax, 0x258u);  // 00688507 mov dword ptr [eax], 0x258
    CallAt(c, 0x001A61F0, 0x00688512);  // 0068850D call 0x001A61F0
    Push(c, 0x40800000u);  // 00688512 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0068851C);  // 00688517 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0068851C mov eax, [0x00921F4C]
    W8(c.eax + 0x8B1u, uint8_t(0x1u));  // 00688521 mov byte ptr [eax+0x8B1], 0x01
    c.eax = R32(0x921F4Cu);  // 00688528 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068852D add esp, 0x08
    if (c.eax != c.ebp) {  // 00688532 jz 0x00688539
        c.eax = c.eax + 0x4u;  // 00688534 add eax, 0x04
        goto loc_0068853B;  // 00688537 jmp 0x0068853B
    }
    c.eax = 0u;  // 00688539 xor eax, eax
loc_0068853B:
    c.eax = R32(c.eax);  // 0068853B mov eax, [eax]
    Push(c, 0x7294FCF1u);  // 0068853D push 0x7294FCF1
    Push(c, c.eax);  // 00688542 push eax
    CallAt(c, R32(0x9221A4u), 0x00688549);  // 00688543 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 00688549 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068854E add esp, 0x08
    if (c.eax != c.ebp) {  // 00688553 jz 0x0068855A
        c.esi = c.eax + 0x4u;  // 00688555 lea esi, [eax+0x04]
        goto loc_0068855C;  // 00688558 jmp 0x0068855C
    }
    c.esi = 0u;  // 0068855A xor esi, esi
loc_0068855C:
    Push(c, c.ecx);  // 0068855C push ecx
    c.ecx = c.esp;  // 0068855D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068855F mov [esp+0x1C], esp
    Push(c, 0x814E1Cu);  // 00688563 push 0x814E1C
    CallAt(c, 0x0011EB50, 0x0068856D);  // 00688568 call 0x0011EB50
    Push(c, c.ecx);  // 0068856D push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0068856E mov [esp+0x1C], esp
    c.eax = c.esp;  // 00688572 mov eax, esp
    Push(c, c.ecx);  // 00688574 push ecx
    c.ecx = c.esp;  // 00688575 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00688577 mov [esp+0x20], esp
    Push(c, 0x814E0Cu);  // 0068857B push 0x814E0C
    W8(c.esp + 0x64u, uint8_t(0x1Du));  // 00688580 mov byte ptr [esp+0x64], 0x1D
    W32(c.eax, 0x2u);  // 00688585 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x00688590);  // 0068858B call 0x0011EB50
    Push(c, c.ecx);  // 00688590 push ecx
    c.ecx = R32(c.esi);  // 00688591 mov ecx, [esi]
    c.eax = c.esp;  // 00688593 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00688595 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00688599 mov [eax], ecx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 0068859B mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0067A560, 0x006885A5);  // 006885A0 call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 006885A5 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 006885AA add esp, 0x10
    if (c.eax != c.ebp) {  // 006885AF jz 0x006885B6
        c.eax = c.eax + 0x4u;  // 006885B1 add eax, 0x04
        goto loc_006885B8;  // 006885B4 jmp 0x006885B8
    }
    c.eax = 0u;  // 006885B6 xor eax, eax
loc_006885B8:
    c.esi = R32(c.eax);  // 006885B8 mov esi, [eax]
    Push(c, 0xCu);  // 006885BA push 0x0C
    CallAt(c, R32(0x922928u), 0x006885C2);  // 006885BC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006885C2 add esp, 0x04
    if (c.eax != c.ebp) {  // 006885C7 jz 0x006885DB
        W32(c.eax, 0x7F5BA0u);  // 006885C9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x686CC0u);  // 006885CF mov dword ptr [eax+0x04], 0x686CC0
        W32(c.eax + 0x8u, c.esi);  // 006885D6 mov [eax+0x08], esi
        goto loc_006885DD;  // 006885D9 jmp 0x006885DD
    }
    c.eax = 0u;  // 006885DB xor eax, eax
loc_006885DD:
    Push(c, c.ebp);  // 006885DD push ebp
    Push(c, c.eax);  // 006885DE push eax
    Push(c, c.esi);  // 006885DF push esi
    Push(c, c.ebp);  // 006885E0 push ebp
    Push(c, c.ebp);  // 006885E1 push ebp
    Push(c, c.ebp);  // 006885E2 push ebp
    CallAt(c, R32(0x92216Cu), 0x006885E9);  // 006885E3 call [0x0092216C]
    c.eax = R32(c.esp + 0x4Cu);  // 006885E9 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 006885ED add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006885F2 mov byte ptr [esp+0x54], 0x01
    if (ua != ub) {  // 006885F7 jz 0x00688602
        Push(c, c.eax);  // 006885F9 push eax
        CallAt(c, 0x002F5E10, 0x006885FF);  // 006885FA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006885FF add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 00688602 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 00688608 mov byte ptr [esp+0x54], 0x00
    if (ua != ub) {  // 0068860D jz 0x00688618
        Push(c, c.eax);  // 0068860F push eax
        CallAt(c, 0x002F5E10, 0x00688615);  // 00688610 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00688615 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x1Cu);  // 00688618 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0068861E mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != ub) {  // 00688626 jz 0x00688631
        Push(c, c.eax);  // 00688628 push eax
        CallAt(c, 0x002F5E10, 0x0068862E);  // 00688629 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0068862E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 00688631 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 00688635 pop edi
    c.esi = Pop(c);  // 00688636 pop esi
    c.ebp = Pop(c);  // 00688637 pop ebp
    W32(c.fs_base, c.ecx);  // 00688638 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0068863F pop ebx
    c.esp = c.esp + 0x48u;  // 00688640 add esp, 0x48
    return Ret(c);  // 00688643 ret
}

// BroLvl_troina_WaitTill_ScrSentient_SetFloat_18_targetname (0068C450): calls Scr_WaitTill, the script interface's ScrSentient_SetFloat_18 (5 times), the script interface's GScr_GetNode ("targetname", "hawk_ev2_a"), the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "event2_chain1"), the script interface's GScr_SetGoalNode, Scr_Wait, the script interface's GScr_IsAlive, the script interface's GScr_SetGoalEntity, Scr_Wait, the script interface's GScr_SetGoalEntity, Scr_Wait, the script interface's GScr_SetGoalEntity, Scr_Wait, the script interface's GScr_SetGoalEntity, Scr_WaitTill, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_DEN_ENE_06_Germans"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_TAC_04_EstablishA"), BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270 ("event2_axis_0"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_KEL_DEN_Keepyourhe"), the script interface's GScr_GetNode ("targetname", "hawk_ev2_b"), the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "event2_chain2"), the script interface's GScr_SetGoalNode, the script interface's GScr_SetGoalEntity (3 times), the script interface's GScr_IsAlive, the script interface's GScr_SetGoalEntity, BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270 ("event2_axis_1"), the script interface's GScr_PlaySoundWithNotify, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_SUP_01_DontLetUp"), Scr_Wait, the script interface's GScr_GetNode ("targetname", "hawk_ev2_c"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "event2_chain3"), the script interface's GScr_SetGoalNode, the script interface's GScr_SetGoalEntity (3 times), the script interface's GScr_IsAlive, the script interface's GScr_SetGoalEntity, BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270 ("event2_axis_2"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_GetNode ("targetname", "hawk_ev2_d"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "event2_chain4"), the script interface's GScr_SetGoalNode, the script interface's GScr_SetGoalEntity (3 times), the script interface's GScr_IsAlive, the script interface's GScr_SetGoalEntity, BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270 ("event2_axis_2"), BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270 ("event2_axis_3"), the script interface's Scr_QueueNotify, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_Imafrigginonema"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_DEN_BLO_Nevermissa"), Scr_Wait, the script interface's GScr_GetNode ("targetname", "hawk_ev2_e"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "event2_chain5"), the script interface's GScr_SetGoalNode, the script interface's GScr_SetGoalEntity (3 times), the script interface's GScr_IsAlive, the script interface's GScr_SetGoalEntity, BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270 ("event2_axis_3"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySoundWithNotify ("BAN_HAW_Whathappenedtoo"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_DEN_SIT_10_Mg42"), BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270 ("event2_axis_3"), the script interface's ScrSentient_SetFloat_18 (4 times), the script interface's GScr_IsAlive, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_GetNode ("targetname", "event3_mg42_hawkins"), the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "event3_mg42_kelly"), the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "event3_mg42_denley"), the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "event3_mg42_bloomfield"), the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_IsAlive, the script interface's GScr_GetNode ("targetname", "event3_mg42_redshirt"), the script interface's GScr_SetGoalPosFromNode, a tail jump to 0x68D604, BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270 ("event2_axis_3"), a tail jump to 0x68D65A ("CheckPoint_2"), the script interface's GScr_SaveCheckpoint, a tail jump to 0x68D681, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x42800000, 0x3F000000, 0x3F400000, 0x3FC00000, 0x3A873F32, 0x40200000, 0x6F2CF250, 0x40800000, 0x6F2CF253, 0x40000000, 0x6F2CF252, 0x40C00000, 0x42000000, 0x4BEBE305); sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_WaitTill_ScrSentient_SetFloat_18_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0068C450 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921F4Cu);  // 0068C456 mov ecx, [0x00921F4C]
    Push(c, 0xFFFFFFFFu);  // 0068C45C push 0xFFFFFFFF
    Push(c, 0x35B275u);  // 0068C45E push 0x35B275
    Push(c, c.eax);  // 0068C463 push eax
    W32(c.fs_base, c.esp);  // 0068C464 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0068C46B sub esp, 0x10
    Push(c, c.ebx);  // 0068C46E push ebx
    Push(c, c.ebp);  // 0068C46F push ebp
    c.ebp = 0u;  // 0068C470 xor ebp, ebp
    ua = c.ecx; ub = c.ebp;
    Push(c, c.esi);  // 0068C474 push esi
    Push(c, c.edi);  // 0068C475 push edi
    if (ua != ub) {  // 0068C476 jz 0x0068C47D
        c.ecx = c.ecx + 0x4u;  // 0068C478 add ecx, 0x04
        goto loc_0068C47F;  // 0068C47B jmp 0x0068C47F
    }
    c.ecx = 0u;  // 0068C47D xor ecx, ecx
loc_0068C47F:
    c.eax = 0x4787CC35u;  // 0068C47F mov eax, 0x4787CC35
    Push(c, c.eax);  // 0068C484 push eax
    Push(c, c.ecx);  // 0068C485 push ecx
    c.ecx = R32(c.ecx);  // 0068C486 mov ecx, [ecx]
    c.eax = c.esp;  // 0068C488 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0068C48A mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0068C48E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0068C495);  // 0068C490 call 0x0011E570
    c.edx = R32(0x921F4Cu);  // 0068C495 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0068C49B mov eax, [edx+0x8E8]
    Push(c, 0x42800000u);  // 0068C4A1 push 0x42800000
    Push(c, c.eax);  // 0068C4A6 push eax
    CallAt(c, R32(0x922DF4u), 0x0068C4AD);  // 0068C4A7 call [0x00922DF4]
    c.ecx = R32(0x921F4Cu);  // 0068C4AD mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 0068C4B3 mov edx, [ecx+0x840]
    Push(c, 0x42800000u);  // 0068C4B9 push 0x42800000
    Push(c, c.edx);  // 0068C4BE push edx
    CallAt(c, R32(0x922DF4u), 0x0068C4C5);  // 0068C4BF call [0x00922DF4]
    c.eax = R32(0x921F4Cu);  // 0068C4C5 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x898u);  // 0068C4CA mov ecx, [eax+0x898]
    Push(c, 0x42800000u);  // 0068C4D0 push 0x42800000
    Push(c, c.ecx);  // 0068C4D5 push ecx
    CallAt(c, R32(0x922DF4u), 0x0068C4DC);  // 0068C4D6 call [0x00922DF4]
    c.edx = R32(0x921F4Cu);  // 0068C4DC mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068C4E2 mov eax, [edx+0x900]
    Push(c, 0x42800000u);  // 0068C4E8 push 0x42800000
    Push(c, c.eax);  // 0068C4ED push eax
    CallAt(c, R32(0x922DF4u), 0x0068C4F4);  // 0068C4EE call [0x00922DF4]
    c.ecx = R32(0x921F4Cu);  // 0068C4F4 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x854u);  // 0068C4FA mov edx, [ecx+0x854]
    Push(c, 0x42800000u);  // 0068C500 push 0x42800000
    Push(c, c.edx);  // 0068C505 push edx
    CallAt(c, R32(0x922DF4u), 0x0068C50C);  // 0068C506 call [0x00922DF4]
    c.esp = c.esp + 0x30u;  // 0068C50C add esp, 0x30
    Push(c, 0x82DDA8u);  // 0068C50F push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0068C514 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0068C51D);  // 0068C518 call 0x0011EB50
    Push(c, 0x81591Cu);  // 0068C51D push 0x81591C
    c.ecx = c.esp + 0x18u;  // 0068C522 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebp);  // 0068C526 mov [esp+0x2C], ebp
    CallAt(c, 0x0011EB50, 0x0068C52F);  // 0068C52A call 0x0011EB50
    Push(c, c.ebp);  // 0068C52F push ebp
    Push(c, c.ebp);  // 0068C530 push ebp
    c.eax = c.esp + 0x20u;  // 0068C531 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0068C535 push eax
    c.ecx = c.esp + 0x20u;  // 0068C536 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068C53A push ecx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0068C53B mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221CCu), 0x0068C546);  // 0068C540 call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0068C546 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0068C549 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 0068C54E mov [esp+0x10], eax
    if (ua == ub) {  // 0068C552 jnz 0x0068C558
        W32(c.esp + 0x10u, c.ebp);  // 0068C554 mov [esp+0x10], ebp
    }
    c.edx = R32(0x921F4Cu);  // 0068C558 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0068C55E mov eax, [edx+0x8E8]
    c.ecx = c.esp + 0x10u;  // 0068C564 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0068C568 push ecx
    Push(c, c.eax);  // 0068C569 push eax
    CallAt(c, R32(0x922688u), 0x0068C570);  // 0068C56A call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0068C570 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068C573 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0068C577 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x0068C581);  // 0068C57C call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0068C581 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 0068C585 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068C58E);  // 0068C589 call 0x0011D640
    Push(c, 0x3F000000u);  // 0068C58E push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0068C598);  // 0068C593 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0068C598 add esp, 0x04
    Push(c, 0x82DDA8u);  // 0068C59B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068C5A0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068C5A9);  // 0068C5A4 call 0x0011EB50
    c.ebx = 0x2u;  // 0068C5A9 mov ebx, 0x02
    Push(c, 0x7F89D8u);  // 0068C5AE push 0x7F89D8
    c.ecx = c.esp + 0x18u;  // 0068C5B3 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0068C5B7 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0068C5C0);  // 0068C5BB call 0x0011EB50
    Push(c, c.ebp);  // 0068C5C0 push ebp
    Push(c, c.ebp);  // 0068C5C1 push ebp
    c.edx = c.esp + 0x18u;  // 0068C5C2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068C5C6 push edx
    c.eax = c.esp + 0x20u;  // 0068C5C7 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0068C5CB push eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0068C5CC mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221CCu), 0x0068C5D7);  // 0068C5D1 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068C5D7 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0068C5DC mov [esp+0x18], eax
    if (ua == ub) {  // 0068C5E0 jnz 0x0068C5E6
        W32(c.esp + 0x18u, c.ebp);  // 0068C5E2 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x921F4Cu);  // 0068C5E6 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 0068C5EC mov eax, [ecx+0x8E8]
    c.edx = c.esp + 0x18u;  // 0068C5F2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068C5F6 push edx
    Push(c, c.eax);  // 0068C5F7 push eax
    CallAt(c, R32(0x922618u), 0x0068C5FE);  // 0068C5F8 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0068C5FE add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068C601 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0068C605 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0068C60E);  // 0068C609 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068C60E lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0068C612 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068C61B);  // 0068C616 call 0x0011D640
    Push(c, 0x3F400000u);  // 0068C61B push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x0068C625);  // 0068C620 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0068C625 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 0068C62A mov eax, [eax+0x900]
    Push(c, c.eax);  // 0068C630 push eax
    CallAt(c, R32(0x922210u), 0x0068C637);  // 0068C631 call [0x00922210]
    c.esp = c.esp + 0x8u;  // 0068C637 add esp, 0x08
    if (c.eax != 0) {  // 0068C63C jz 0x0068C65A
        c.eax = R32(0x921F4Cu);  // 0068C63E mov eax, [0x00921F4C]
        c.ecx = R32(c.eax + 0x8E8u);  // 0068C643 mov ecx, [eax+0x8E8]
        c.eax = R32(c.eax + 0x900u);  // 0068C649 mov eax, [eax+0x900]
        Push(c, c.ecx);  // 0068C64F push ecx
        Push(c, c.eax);  // 0068C650 push eax
        CallAt(c, R32(0x92268Cu), 0x0068C657);  // 0068C651 call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 0068C657 add esp, 0x08
    }
    Push(c, 0x3F400000u);  // 0068C65A push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x0068C664);  // 0068C65F call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0068C664 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068C669 mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x840u);  // 0068C66F mov eax, [eax+0x840]
    Push(c, c.ecx);  // 0068C675 push ecx
    Push(c, c.eax);  // 0068C676 push eax
    CallAt(c, R32(0x92268Cu), 0x0068C67D);  // 0068C677 call [0x0092268C]
    Push(c, 0x3F400000u);  // 0068C67D push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x0068C687);  // 0068C682 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0068C687 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068C68C mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x898u);  // 0068C692 mov eax, [eax+0x898]
    Push(c, c.ecx);  // 0068C698 push ecx
    Push(c, c.eax);  // 0068C699 push eax
    CallAt(c, R32(0x92268Cu), 0x0068C6A0);  // 0068C69A call [0x0092268C]
    Push(c, 0x3F400000u);  // 0068C6A0 push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x0068C6AA);  // 0068C6A5 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0068C6AA mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068C6AF mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x854u);  // 0068C6B5 mov eax, [eax+0x854]
    Push(c, c.ecx);  // 0068C6BB push ecx
    Push(c, c.eax);  // 0068C6BC push eax
    CallAt(c, R32(0x92268Cu), 0x0068C6C3);  // 0068C6BD call [0x0092268C]
    c.eax = R32(0x921F4Cu);  // 0068C6C3 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x848u)));  // 0068C6C8 mov cl, byte ptr [eax+0x848]
    c.esp = c.esp + 0x24u;  // 0068C6CE add esp, 0x24
    if ((c.ecx & 0xFF) == 0) {  // 0068C6D3 jnz 0x0068C6EF
        c.edx = R32(c.eax + 0x4u);  // 0068C6D5 mov edx, [eax+0x04]
        c.ecx = 0x35D5D3DCu;  // 0068C6D8 mov ecx, 0x35D5D3DC
        Push(c, c.ecx);  // 0068C6DD push ecx
        Push(c, c.ecx);  // 0068C6DE push ecx
        c.ecx = c.esp;  // 0068C6DF mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0068C6E1 mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 0068C6E5 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0068C6EC);  // 0068C6E7 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0068C6EC add esp, 0x08
    }
    Push(c, 0x3FC00000u);  // 0068C6EF push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0068C6F9);  // 0068C6F4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0068C6F9 add esp, 0x04
    Push(c, 0x815904u);  // 0068C6FC push 0x815904
    c.ecx = c.esp + 0x1Cu;  // 0068C701 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0068C70A);  // 0068C705 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0068C70A mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x898u);  // 0068C70F mov eax, [eax+0x898]
    Push(c, c.ebp);  // 0068C715 push ebp
    Push(c, 0x3A873F32u);  // 0068C716 push 0x3A873F32
    c.ecx = c.esp + 0x20u;  // 0068C71B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068C71F push ecx
    Push(c, c.eax);  // 0068C720 push eax
    W32(c.esp + 0x38u, 0x4u);  // 0068C721 mov dword ptr [esp+0x38], 0x04
    CallAt(c, R32(0x92220Cu), 0x0068C72F);  // 0068C729 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0068C72F add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0068C732 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 0068C736 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068C73F);  // 0068C73A call 0x0011D640
    Push(c, 0x40200000u);  // 0068C73F push 0x40200000
    CallAt(c, 0x0011E4F0, 0x0068C749);  // 0068C744 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0068C749 add esp, 0x04
    Push(c, 0x80D7D0u);  // 0068C74C push 0x80D7D0
    c.ecx = c.esp + 0x1Cu;  // 0068C751 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0068C75A);  // 0068C755 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0068C75A mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0068C760 mov eax, [edx+0x8E8]
    Push(c, c.ebp);  // 0068C766 push ebp
    Push(c, 0x3A873F32u);  // 0068C767 push 0x3A873F32
    c.ecx = c.esp + 0x20u;  // 0068C76C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068C770 push ecx
    Push(c, c.eax);  // 0068C771 push eax
    W32(c.esp + 0x38u, 0x5u);  // 0068C772 mov dword ptr [esp+0x38], 0x05
    CallAt(c, R32(0x92220Cu), 0x0068C780);  // 0068C77A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0068C780 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0068C783 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 0068C787 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068C790);  // 0068C78B call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0068C790 mov eax, [0x00921F4C]
    if (c.eax != c.ebp) {  // 0068C797 jz 0x0068C79E
        c.edi = c.eax + 0x4u;  // 0068C799 lea edi, [eax+0x04]
        goto loc_0068C7A0;  // 0068C79C jmp 0x0068C7A0
    }
    c.edi = 0u;  // 0068C79E xor edi, edi
loc_0068C7A0:
    Push(c, c.ecx);  // 0068C7A0 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0068C7A1 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0068C7A5 mov eax, esp
    Push(c, c.ecx);  // 0068C7A7 push ecx
    c.ecx = c.esp;  // 0068C7A8 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0068C7AA mov [esp+0x20], esp
    Push(c, 0x81421Cu);  // 0068C7AE push 0x81421C
    W32(c.eax, 0x3u);  // 0068C7B3 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0068C7BE);  // 0068C7B9 call 0x0011EB50
    c.edx = R32(c.edi);  // 0068C7BE mov edx, [edi]
    Push(c, c.ecx);  // 0068C7C0 push ecx
    c.eax = c.esp;  // 0068C7C1 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0068C7C3 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0068C7C7 mov [eax], edx
    CallAt(c, 0x0067A770, 0x0068C7CE);  // 0068C7C9 call 0x0067A770
    c.eax = R32(0x921F4Cu);  // 0068C7CE mov eax, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0068C7D3 add esp, 0x0C
    if (c.eax != c.ebp) {  // 0068C7D8 jz 0x0068C7DF
        c.eax = c.eax + 0x4u;  // 0068C7DA add eax, 0x04
        goto loc_0068C7E1;  // 0068C7DD jmp 0x0068C7E1
    }
    c.eax = 0u;  // 0068C7DF xor eax, eax
loc_0068C7E1:
    c.eax = R32(c.eax);  // 0068C7E1 mov eax, [eax]
    Push(c, 0x6F2CF250u);  // 0068C7E3 push 0x6F2CF250
    Push(c, c.eax);  // 0068C7E8 push eax
    CallAt(c, R32(0x9221A4u), 0x0068C7EF);  // 0068C7E9 call [0x009221A4]
    Push(c, 0x40800000u);  // 0068C7EF push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0068C7F9);  // 0068C7F4 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0068C7F9 add esp, 0x0C
    Push(c, 0x8158ECu);  // 0068C7FC push 0x8158EC
    c.ecx = c.esp + 0x1Cu;  // 0068C801 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0068C80A);  // 0068C805 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0068C80A mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 0068C80F mov eax, [eax+0x840]
    Push(c, c.ebp);  // 0068C815 push ebp
    Push(c, 0x3A873F32u);  // 0068C816 push 0x3A873F32
    c.ecx = c.esp + 0x20u;  // 0068C81B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068C81F push ecx
    Push(c, c.eax);  // 0068C820 push eax
    W32(c.esp + 0x38u, 0x6u);  // 0068C821 mov dword ptr [esp+0x38], 0x06
    CallAt(c, R32(0x92220Cu), 0x0068C82F);  // 0068C829 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0068C82F add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0068C832 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 0068C836 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068C83F);  // 0068C83A call 0x0011D640
    Push(c, 0x82DDA8u);  // 0068C83F push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068C844 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068C84D);  // 0068C848 call 0x0011EB50
    c.ebx = 0x7u;  // 0068C84D mov ebx, 0x07
    Push(c, 0x8158E0u);  // 0068C852 push 0x8158E0
    c.ecx = c.esp + 0x18u;  // 0068C857 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0068C85B mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0068C864);  // 0068C85F call 0x0011EB50
    Push(c, c.ebp);  // 0068C864 push ebp
    Push(c, c.ebp);  // 0068C865 push ebp
    c.edx = c.esp + 0x18u;  // 0068C866 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068C86A push edx
    c.eax = c.esp + 0x20u;  // 0068C86B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0068C86F push eax
    W8(c.esp + 0x38u, uint8_t(0x8u));  // 0068C870 mov byte ptr [esp+0x38], 0x08
    CallAt(c, R32(0x9221CCu), 0x0068C87B);  // 0068C875 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068C87B add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0068C880 mov [esp+0x18], eax
    if (ua == ub) {  // 0068C884 jnz 0x0068C88A
        W32(c.esp + 0x18u, c.ebp);  // 0068C886 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x921F4Cu);  // 0068C88A mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 0068C890 mov eax, [ecx+0x8E8]
    c.edx = c.esp + 0x18u;  // 0068C896 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068C89A push edx
    Push(c, c.eax);  // 0068C89B push eax
    CallAt(c, R32(0x922688u), 0x0068C8A2);  // 0068C89C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0068C8A2 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068C8A5 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0068C8A9 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0068C8B2);  // 0068C8AD call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068C8B2 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0068C8B6 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068C8BF);  // 0068C8BA call 0x0011D640
    Push(c, 0x3FC00000u);  // 0068C8BF push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0068C8C9);  // 0068C8C4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0068C8C9 add esp, 0x04
    Push(c, 0x82DDA8u);  // 0068C8CC push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068C8D1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068C8DA);  // 0068C8D5 call 0x0011EB50
    c.ebx = 0x9u;  // 0068C8DA mov ebx, 0x09
    Push(c, 0x7F89B0u);  // 0068C8DF push 0x7F89B0
    c.ecx = c.esp + 0x18u;  // 0068C8E4 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0068C8E8 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0068C8F1);  // 0068C8EC call 0x0011EB50
    Push(c, c.ebp);  // 0068C8F1 push ebp
    Push(c, c.ebp);  // 0068C8F2 push ebp
    c.eax = c.esp + 0x18u;  // 0068C8F3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0068C8F7 push eax
    c.ecx = c.esp + 0x20u;  // 0068C8F8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068C8FC push ecx
    W8(c.esp + 0x38u, uint8_t(0xAu));  // 0068C8FD mov byte ptr [esp+0x38], 0x0A
    CallAt(c, R32(0x9221CCu), 0x0068C908);  // 0068C902 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068C908 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0068C90D mov [esp+0x18], eax
    if (ua == ub) {  // 0068C911 jnz 0x0068C917
        W32(c.esp + 0x18u, c.ebp);  // 0068C913 mov [esp+0x18], ebp
    }
    c.edx = R32(0x921F4Cu);  // 0068C917 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0068C91D mov eax, [edx+0x8E8]
    c.ecx = c.esp + 0x18u;  // 0068C923 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068C927 push ecx
    Push(c, c.eax);  // 0068C928 push eax
    CallAt(c, R32(0x922618u), 0x0068C92F);  // 0068C929 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0068C92F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068C932 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0068C936 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0068C93F);  // 0068C93A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068C93F lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0068C943 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068C94C);  // 0068C947 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0068C94C mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068C951 mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x840u);  // 0068C957 mov eax, [eax+0x840]
    Push(c, c.ecx);  // 0068C95D push ecx
    Push(c, c.eax);  // 0068C95E push eax
    CallAt(c, R32(0x92268Cu), 0x0068C965);  // 0068C95F call [0x0092268C]
    c.eax = R32(0x921F4Cu);  // 0068C965 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068C96A mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x898u);  // 0068C970 mov eax, [eax+0x898]
    Push(c, c.ecx);  // 0068C976 push ecx
    Push(c, c.eax);  // 0068C977 push eax
    CallAt(c, R32(0x92268Cu), 0x0068C97E);  // 0068C978 call [0x0092268C]
    c.eax = R32(0x921F4Cu);  // 0068C97E mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068C983 mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x854u);  // 0068C989 mov eax, [eax+0x854]
    Push(c, c.ecx);  // 0068C98F push ecx
    Push(c, c.eax);  // 0068C990 push eax
    CallAt(c, R32(0x92268Cu), 0x0068C997);  // 0068C991 call [0x0092268C]
    c.edx = R32(0x921F4Cu);  // 0068C997 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068C99D mov eax, [edx+0x900]
    Push(c, c.eax);  // 0068C9A3 push eax
    CallAt(c, R32(0x922210u), 0x0068C9AA);  // 0068C9A4 call [0x00922210]
    c.esp = c.esp + 0x1Cu;  // 0068C9AA add esp, 0x1C
    if (c.eax != 0) {  // 0068C9AF jz 0x0068C9CD
        c.eax = R32(0x921F4Cu);  // 0068C9B1 mov eax, [0x00921F4C]
        c.ecx = R32(c.eax + 0x8E8u);  // 0068C9B6 mov ecx, [eax+0x8E8]
        c.eax = R32(c.eax + 0x900u);  // 0068C9BC mov eax, [eax+0x900]
        Push(c, c.ecx);  // 0068C9C2 push ecx
        Push(c, c.eax);  // 0068C9C3 push eax
        CallAt(c, R32(0x92268Cu), 0x0068C9CA);  // 0068C9C4 call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 0068C9CA add esp, 0x08
    }
    c.edi = R32(0x921F4Cu);  // 0068C9CD mov edi, [0x00921F4C]
    if (c.edi != c.ebp) {  // 0068C9D5 jz 0x0068C9DC
        c.edi = c.edi + 0x4u;  // 0068C9D7 add edi, 0x04
        goto loc_0068C9DE;  // 0068C9DA jmp 0x0068C9DE
    }
    c.edi = 0u;  // 0068C9DC xor edi, edi
loc_0068C9DE:
    Push(c, c.ecx);  // 0068C9DE push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0068C9DF mov [esp+0x1C], esp
    c.eax = c.esp;  // 0068C9E3 mov eax, esp
    Push(c, c.ecx);  // 0068C9E5 push ecx
    c.ecx = c.esp;  // 0068C9E6 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0068C9E8 mov [esp+0x20], esp
    Push(c, 0x8141F8u);  // 0068C9EC push 0x8141F8
    W32(c.eax, 0x4u);  // 0068C9F1 mov dword ptr [eax], 0x04
    CallAt(c, 0x0011EB50, 0x0068C9FC);  // 0068C9F7 call 0x0011EB50
    Push(c, c.ecx);  // 0068C9FC push ecx
    c.ecx = R32(c.edi);  // 0068C9FD mov ecx, [edi]
    c.eax = c.esp;  // 0068C9FF mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0068CA01 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0068CA05 mov [eax], ecx
    CallAt(c, 0x0067A770, 0x0068CA0C);  // 0068CA07 call 0x0067A770
    c.esp = c.esp + 0xCu;  // 0068CA0C add esp, 0x0C
    Push(c, 0x8158D0u);  // 0068CA0F push 0x8158D0
    c.ecx = c.esp + 0x1Cu;  // 0068CA14 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0068CA1D);  // 0068CA18 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0068CA1D mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068CA23 mov eax, [edx+0x900]
    Push(c, c.ebp);  // 0068CA29 push ebp
    Push(c, 0x3A873F32u);  // 0068CA2A push 0x3A873F32
    c.ecx = c.esp + 0x20u;  // 0068CA2F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068CA33 push ecx
    Push(c, c.eax);  // 0068CA34 push eax
    W32(c.esp + 0x38u, 0xBu);  // 0068CA35 mov dword ptr [esp+0x38], 0x0B
    CallAt(c, R32(0x92220Cu), 0x0068CA43);  // 0068CA3D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0068CA43 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0068CA46 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 0068CA4A mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068CA53);  // 0068CA4E call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0068CA53 mov eax, [0x00921F4C]
    if (c.eax != c.ebp) {  // 0068CA5A jz 0x0068CA61
        c.eax = c.eax + 0x4u;  // 0068CA5C add eax, 0x04
        goto loc_0068CA63;  // 0068CA5F jmp 0x0068CA63
    }
    c.eax = 0u;  // 0068CA61 xor eax, eax
loc_0068CA63:
    c.eax = R32(c.eax);  // 0068CA63 mov eax, [eax]
    Push(c, 0x6F2CF253u);  // 0068CA65 push 0x6F2CF253
    Push(c, c.eax);  // 0068CA6A push eax
    CallAt(c, R32(0x9221A4u), 0x0068CA71);  // 0068CA6B call [0x009221A4]
    Push(c, 0x40000000u);  // 0068CA71 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0068CA7B);  // 0068CA76 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0068CA7B add esp, 0x0C
    Push(c, 0x8158B4u);  // 0068CA7E push 0x8158B4
    c.ecx = c.esp + 0x1Cu;  // 0068CA83 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0068CA8C);  // 0068CA87 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0068CA8C mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0068CA92 mov eax, [edx+0x8E8]
    Push(c, c.ebp);  // 0068CA98 push ebp
    Push(c, 0x3A873F32u);  // 0068CA99 push 0x3A873F32
    c.ecx = c.esp + 0x20u;  // 0068CA9E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068CAA2 push ecx
    Push(c, c.eax);  // 0068CAA3 push eax
    W32(c.esp + 0x38u, 0xCu);  // 0068CAA4 mov dword ptr [esp+0x38], 0x0C
    CallAt(c, R32(0x92220Cu), 0x0068CAB2);  // 0068CAAC call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0068CAB2 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0068CAB5 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 0068CAB9 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068CAC2);  // 0068CABD call 0x0011D640
    Push(c, 0x40000000u);  // 0068CAC2 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0068CACC);  // 0068CAC7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0068CACC add esp, 0x04
    Push(c, 0x82DDA8u);  // 0068CACF push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068CAD4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068CADD);  // 0068CAD8 call 0x0011EB50
    c.ebx = 0xDu;  // 0068CADD mov ebx, 0x0D
    Push(c, 0x8158A8u);  // 0068CAE2 push 0x8158A8
    c.ecx = c.esp + 0x18u;  // 0068CAE7 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0068CAEB mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0068CAF4);  // 0068CAEF call 0x0011EB50
    Push(c, c.ebp);  // 0068CAF4 push ebp
    Push(c, c.ebp);  // 0068CAF5 push ebp
    c.edx = c.esp + 0x18u;  // 0068CAF6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068CAFA push edx
    c.eax = c.esp + 0x20u;  // 0068CAFB lea eax, [esp+0x20]
    Push(c, c.eax);  // 0068CAFF push eax
    W8(c.esp + 0x38u, uint8_t(0xEu));  // 0068CB00 mov byte ptr [esp+0x38], 0x0E
    CallAt(c, R32(0x9221CCu), 0x0068CB0B);  // 0068CB05 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068CB0B add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0068CB10 mov [esp+0x18], eax
    if (ua == ub) {  // 0068CB14 jnz 0x0068CB1A
        W32(c.esp + 0x18u, c.ebp);  // 0068CB16 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x921F4Cu);  // 0068CB1A mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 0068CB20 mov eax, [ecx+0x8E8]
    c.edx = c.esp + 0x18u;  // 0068CB26 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068CB2A push edx
    Push(c, c.eax);  // 0068CB2B push eax
    CallAt(c, R32(0x922688u), 0x0068CB32);  // 0068CB2C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0068CB32 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068CB35 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0068CB39 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0068CB42);  // 0068CB3D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068CB42 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0068CB46 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068CB4F);  // 0068CB4A call 0x0011D640
    Push(c, 0x82DDA8u);  // 0068CB4F push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068CB54 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068CB5D);  // 0068CB58 call 0x0011EB50
    c.ebx = 0xFu;  // 0068CB5D mov ebx, 0x0F
    Push(c, 0x7F8154u);  // 0068CB62 push 0x7F8154
    c.ecx = c.esp + 0x18u;  // 0068CB67 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0068CB6B mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0068CB74);  // 0068CB6F call 0x0011EB50
    Push(c, c.ebp);  // 0068CB74 push ebp
    Push(c, c.ebp);  // 0068CB75 push ebp
    c.eax = c.esp + 0x18u;  // 0068CB76 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0068CB7A push eax
    c.ecx = c.esp + 0x20u;  // 0068CB7B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068CB7F push ecx
    W8(c.esp + 0x38u, uint8_t(0x10u));  // 0068CB80 mov byte ptr [esp+0x38], 0x10
    CallAt(c, R32(0x9221CCu), 0x0068CB8B);  // 0068CB85 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068CB8B add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0068CB90 mov [esp+0x18], eax
    if (ua == ub) {  // 0068CB94 jnz 0x0068CB9A
        W32(c.esp + 0x18u, c.ebp);  // 0068CB96 mov [esp+0x18], ebp
    }
    c.edx = R32(0x921F4Cu);  // 0068CB9A mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0068CBA0 mov eax, [edx+0x8E8]
    c.ecx = c.esp + 0x18u;  // 0068CBA6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068CBAA push ecx
    Push(c, c.eax);  // 0068CBAB push eax
    CallAt(c, R32(0x922618u), 0x0068CBB2);  // 0068CBAC call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0068CBB2 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068CBB5 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0068CBB9 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0068CBC2);  // 0068CBBD call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068CBC2 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0068CBC6 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068CBCF);  // 0068CBCA call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0068CBCF mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068CBD4 mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x840u);  // 0068CBDA mov eax, [eax+0x840]
    Push(c, c.ecx);  // 0068CBE0 push ecx
    Push(c, c.eax);  // 0068CBE1 push eax
    CallAt(c, R32(0x92268Cu), 0x0068CBE8);  // 0068CBE2 call [0x0092268C]
    c.eax = R32(0x921F4Cu);  // 0068CBE8 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068CBED mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x898u);  // 0068CBF3 mov eax, [eax+0x898]
    Push(c, c.ecx);  // 0068CBF9 push ecx
    Push(c, c.eax);  // 0068CBFA push eax
    CallAt(c, R32(0x92268Cu), 0x0068CC01);  // 0068CBFB call [0x0092268C]
    c.eax = R32(0x921F4Cu);  // 0068CC01 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068CC06 mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x854u);  // 0068CC0C mov eax, [eax+0x854]
    Push(c, c.ecx);  // 0068CC12 push ecx
    Push(c, c.eax);  // 0068CC13 push eax
    CallAt(c, R32(0x92268Cu), 0x0068CC1A);  // 0068CC14 call [0x0092268C]
    c.edx = R32(0x921F4Cu);  // 0068CC1A mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068CC20 mov eax, [edx+0x900]
    Push(c, c.eax);  // 0068CC26 push eax
    CallAt(c, R32(0x922210u), 0x0068CC2D);  // 0068CC27 call [0x00922210]
    c.esp = c.esp + 0x1Cu;  // 0068CC2D add esp, 0x1C
    if (c.eax != 0) {  // 0068CC32 jz 0x0068CC50
        c.eax = R32(0x921F4Cu);  // 0068CC34 mov eax, [0x00921F4C]
        c.ecx = R32(c.eax + 0x8E8u);  // 0068CC39 mov ecx, [eax+0x8E8]
        c.eax = R32(c.eax + 0x900u);  // 0068CC3F mov eax, [eax+0x900]
        Push(c, c.ecx);  // 0068CC45 push ecx
        Push(c, c.eax);  // 0068CC46 push eax
        CallAt(c, R32(0x92268Cu), 0x0068CC4D);  // 0068CC47 call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 0068CC4D add esp, 0x08
    }
    c.eax = R32(0x921F4Cu);  // 0068CC50 mov eax, [0x00921F4C]
    if (c.eax != c.ebp) {  // 0068CC57 jz 0x0068CC5E
        c.edi = c.eax + 0x4u;  // 0068CC59 lea edi, [eax+0x04]
        goto loc_0068CC60;  // 0068CC5C jmp 0x0068CC60
    }
    c.edi = 0u;  // 0068CC5E xor edi, edi
loc_0068CC60:
    Push(c, c.ecx);  // 0068CC60 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0068CC61 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0068CC65 mov eax, esp
    Push(c, c.ecx);  // 0068CC67 push ecx
    c.ecx = c.esp;  // 0068CC68 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0068CC6A mov [esp+0x20], esp
    Push(c, 0x813930u);  // 0068CC6E push 0x813930
    W32(c.eax, 0x3u);  // 0068CC73 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0068CC7E);  // 0068CC79 call 0x0011EB50
    Push(c, c.ecx);  // 0068CC7E push ecx
    c.ecx = R32(c.edi);  // 0068CC7F mov ecx, [edi]
    c.eax = c.esp;  // 0068CC81 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0068CC83 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0068CC87 mov [eax], ecx
    CallAt(c, 0x0067A770, 0x0068CC8E);  // 0068CC89 call 0x0067A770
    c.eax = R32(0x921F4Cu);  // 0068CC8E mov eax, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0068CC93 add esp, 0x0C
    if (c.eax != c.ebp) {  // 0068CC98 jz 0x0068CC9F
        c.eax = c.eax + 0x4u;  // 0068CC9A add eax, 0x04
        goto loc_0068CCA1;  // 0068CC9D jmp 0x0068CCA1
    }
    c.eax = 0u;  // 0068CC9F xor eax, eax
loc_0068CCA1:
    c.eax = R32(c.eax);  // 0068CCA1 mov eax, [eax]
    Push(c, 0x6F2CF252u);  // 0068CCA3 push 0x6F2CF252
    Push(c, c.eax);  // 0068CCA8 push eax
    CallAt(c, R32(0x9221A4u), 0x0068CCAF);  // 0068CCA9 call [0x009221A4]
    Push(c, 0x40800000u);  // 0068CCAF push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0068CCB9);  // 0068CCB4 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0068CCB9 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0068CCBC push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068CCC1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068CCCA);  // 0068CCC5 call 0x0011EB50
    c.ebx = 0x11u;  // 0068CCCA mov ebx, 0x11
    Push(c, 0x81589Cu);  // 0068CCCF push 0x81589C
    c.ecx = c.esp + 0x18u;  // 0068CCD4 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0068CCD8 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0068CCE1);  // 0068CCDC call 0x0011EB50
    Push(c, c.ebp);  // 0068CCE1 push ebp
    Push(c, c.ebp);  // 0068CCE2 push ebp
    c.edx = c.esp + 0x18u;  // 0068CCE3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068CCE7 push edx
    c.eax = c.esp + 0x20u;  // 0068CCE8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0068CCEC push eax
    W8(c.esp + 0x38u, uint8_t(0x12u));  // 0068CCED mov byte ptr [esp+0x38], 0x12
    CallAt(c, R32(0x9221CCu), 0x0068CCF8);  // 0068CCF2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068CCF8 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0068CCFD mov [esp+0x18], eax
    if (ua == ub) {  // 0068CD01 jnz 0x0068CD07
        W32(c.esp + 0x18u, c.ebp);  // 0068CD03 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x921F4Cu);  // 0068CD07 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 0068CD0D mov eax, [ecx+0x8E8]
    c.edx = c.esp + 0x18u;  // 0068CD13 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068CD17 push edx
    Push(c, c.eax);  // 0068CD18 push eax
    CallAt(c, R32(0x922688u), 0x0068CD1F);  // 0068CD19 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0068CD1F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068CD22 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0068CD26 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0068CD2F);  // 0068CD2A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068CD2F lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0068CD33 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068CD3C);  // 0068CD37 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0068CD3C push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068CD41 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068CD4A);  // 0068CD45 call 0x0011EB50
    c.ebx = 0x13u;  // 0068CD4A mov ebx, 0x13
    Push(c, 0x81588Cu);  // 0068CD4F push 0x81588C
    c.ecx = c.esp + 0x18u;  // 0068CD54 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0068CD58 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0068CD61);  // 0068CD5C call 0x0011EB50
    Push(c, c.ebp);  // 0068CD61 push ebp
    Push(c, c.ebp);  // 0068CD62 push ebp
    c.eax = c.esp + 0x18u;  // 0068CD63 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0068CD67 push eax
    c.ecx = c.esp + 0x20u;  // 0068CD68 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068CD6C push ecx
    W8(c.esp + 0x38u, uint8_t(0x14u));  // 0068CD6D mov byte ptr [esp+0x38], 0x14
    CallAt(c, R32(0x9221CCu), 0x0068CD78);  // 0068CD72 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068CD78 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0068CD7D mov [esp+0x18], eax
    if (ua == ub) {  // 0068CD81 jnz 0x0068CD87
        W32(c.esp + 0x18u, c.ebp);  // 0068CD83 mov [esp+0x18], ebp
    }
    c.edx = R32(0x921F4Cu);  // 0068CD87 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0068CD8D mov eax, [edx+0x8E8]
    c.ecx = c.esp + 0x18u;  // 0068CD93 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068CD97 push ecx
    Push(c, c.eax);  // 0068CD98 push eax
    CallAt(c, R32(0x922618u), 0x0068CD9F);  // 0068CD99 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0068CD9F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068CDA2 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0068CDA6 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0068CDAF);  // 0068CDAA call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068CDAF lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0068CDB3 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068CDBC);  // 0068CDB7 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0068CDBC mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068CDC1 mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x840u);  // 0068CDC7 mov eax, [eax+0x840]
    Push(c, c.ecx);  // 0068CDCD push ecx
    Push(c, c.eax);  // 0068CDCE push eax
    CallAt(c, R32(0x92268Cu), 0x0068CDD5);  // 0068CDCF call [0x0092268C]
    c.eax = R32(0x921F4Cu);  // 0068CDD5 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068CDDA mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x898u);  // 0068CDE0 mov eax, [eax+0x898]
    Push(c, c.ecx);  // 0068CDE6 push ecx
    Push(c, c.eax);  // 0068CDE7 push eax
    CallAt(c, R32(0x92268Cu), 0x0068CDEE);  // 0068CDE8 call [0x0092268C]
    c.eax = R32(0x921F4Cu);  // 0068CDEE mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068CDF3 mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x854u);  // 0068CDF9 mov eax, [eax+0x854]
    Push(c, c.ecx);  // 0068CDFF push ecx
    Push(c, c.eax);  // 0068CE00 push eax
    CallAt(c, R32(0x92268Cu), 0x0068CE07);  // 0068CE01 call [0x0092268C]
    c.edx = R32(0x921F4Cu);  // 0068CE07 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068CE0D mov eax, [edx+0x900]
    Push(c, c.eax);  // 0068CE13 push eax
    CallAt(c, R32(0x922210u), 0x0068CE1A);  // 0068CE14 call [0x00922210]
    c.esp = c.esp + 0x1Cu;  // 0068CE1A add esp, 0x1C
    if (c.eax != 0) {  // 0068CE1F jz 0x0068CE3D
        c.eax = R32(0x921F4Cu);  // 0068CE21 mov eax, [0x00921F4C]
        c.ecx = R32(c.eax + 0x8E8u);  // 0068CE26 mov ecx, [eax+0x8E8]
        c.eax = R32(c.eax + 0x900u);  // 0068CE2C mov eax, [eax+0x900]
        Push(c, c.ecx);  // 0068CE32 push ecx
        Push(c, c.eax);  // 0068CE33 push eax
        CallAt(c, R32(0x92268Cu), 0x0068CE3A);  // 0068CE34 call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 0068CE3A add esp, 0x08
    }
    c.eax = R32(0x921F4Cu);  // 0068CE3D mov eax, [0x00921F4C]
    if (c.eax != c.ebp) {  // 0068CE44 jz 0x0068CE4B
        c.edi = c.eax + 0x4u;  // 0068CE46 lea edi, [eax+0x04]
        goto loc_0068CE4D;  // 0068CE49 jmp 0x0068CE4D
    }
    c.edi = 0u;  // 0068CE4B xor edi, edi
loc_0068CE4D:
    Push(c, c.ecx);  // 0068CE4D push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0068CE4E mov [esp+0x1C], esp
    c.eax = c.esp;  // 0068CE52 mov eax, esp
    Push(c, c.ecx);  // 0068CE54 push ecx
    c.ecx = c.esp;  // 0068CE55 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0068CE57 mov [esp+0x20], esp
    Push(c, 0x813930u);  // 0068CE5B push 0x813930
    W32(c.eax, 0x3u);  // 0068CE60 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0068CE6B);  // 0068CE66 call 0x0011EB50
    Push(c, c.ecx);  // 0068CE6B push ecx
    c.ecx = R32(c.edi);  // 0068CE6C mov ecx, [edi]
    c.eax = c.esp;  // 0068CE6E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0068CE70 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0068CE74 mov [eax], ecx
    CallAt(c, 0x0067A770, 0x0068CE7B);  // 0068CE76 call 0x0067A770
    c.eax = R32(0x921F4Cu);  // 0068CE7B mov eax, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0068CE80 add esp, 0x0C
    if (c.eax != c.ebp) {  // 0068CE85 jz 0x0068CE8C
        c.edi = c.eax + 0x4u;  // 0068CE87 lea edi, [eax+0x04]
        goto loc_0068CE8E;  // 0068CE8A jmp 0x0068CE8E
    }
    c.edi = 0u;  // 0068CE8C xor edi, edi
loc_0068CE8E:
    Push(c, c.ecx);  // 0068CE8E push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0068CE8F mov [esp+0x1C], esp
    c.eax = c.esp;  // 0068CE93 mov eax, esp
    Push(c, c.ecx);  // 0068CE95 push ecx
    c.ecx = c.esp;  // 0068CE96 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0068CE98 mov [esp+0x20], esp
    Push(c, 0x813968u);  // 0068CE9C push 0x813968
    W32(c.eax, 0x4u);  // 0068CEA1 mov dword ptr [eax], 0x04
    CallAt(c, 0x0011EB50, 0x0068CEAC);  // 0068CEA7 call 0x0011EB50
    c.edx = R32(c.edi);  // 0068CEAC mov edx, [edi]
    Push(c, c.ecx);  // 0068CEAE push ecx
    c.eax = c.esp;  // 0068CEAF mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0068CEB1 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0068CEB5 mov [eax], edx
    CallAt(c, 0x0067A770, 0x0068CEBC);  // 0068CEB7 call 0x0067A770
    c.eax = R32(0x921F4Cu);  // 0068CEBC mov eax, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0068CEC1 add esp, 0x0C
    if (c.eax != c.ebp) {  // 0068CEC6 jz 0x0068CECD
        c.eax = c.eax + 0x4u;  // 0068CEC8 add eax, 0x04
        goto loc_0068CECF;  // 0068CECB jmp 0x0068CECF
    }
    c.eax = 0u;  // 0068CECD xor eax, eax
loc_0068CECF:
    c.eax = R32(c.eax);  // 0068CECF mov eax, [eax]
    Push(c, 0x6F2CF252u);  // 0068CED1 push 0x6F2CF252
    Push(c, c.eax);  // 0068CED6 push eax
    CallAt(c, R32(0x9221A4u), 0x0068CEDD);  // 0068CED7 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0068CEDD add esp, 0x08
    Push(c, 0x810998u);  // 0068CEE0 push 0x810998
    c.ecx = c.esp + 0x1Cu;  // 0068CEE5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0068CEEE);  // 0068CEE9 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0068CEEE mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x854u);  // 0068CEF3 mov eax, [eax+0x854]
    Push(c, c.ebp);  // 0068CEF9 push ebp
    Push(c, 0x3A873F32u);  // 0068CEFA push 0x3A873F32
    c.ecx = c.esp + 0x20u;  // 0068CEFF lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068CF03 push ecx
    Push(c, c.eax);  // 0068CF04 push eax
    W32(c.esp + 0x38u, 0x15u);  // 0068CF05 mov dword ptr [esp+0x38], 0x15
    CallAt(c, R32(0x92220Cu), 0x0068CF13);  // 0068CF0D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0068CF13 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0068CF16 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 0068CF1A mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068CF23);  // 0068CF1E call 0x0011D640
    Push(c, 0x40000000u);  // 0068CF23 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0068CF2D);  // 0068CF28 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0068CF2D add esp, 0x04
    Push(c, 0x80A6D8u);  // 0068CF30 push 0x80A6D8
    c.ecx = c.esp + 0x1Cu;  // 0068CF35 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0068CF3E);  // 0068CF39 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0068CF3E mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x898u);  // 0068CF44 mov eax, [edx+0x898]
    Push(c, c.ebp);  // 0068CF4A push ebp
    Push(c, 0x3A873F32u);  // 0068CF4B push 0x3A873F32
    c.ecx = c.esp + 0x20u;  // 0068CF50 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068CF54 push ecx
    Push(c, c.eax);  // 0068CF55 push eax
    W32(c.esp + 0x38u, 0x16u);  // 0068CF56 mov dword ptr [esp+0x38], 0x16
    CallAt(c, R32(0x92220Cu), 0x0068CF64);  // 0068CF5E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0068CF64 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0068CF67 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 0068CF6B mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068CF74);  // 0068CF6F call 0x0011D640
    Push(c, 0x40000000u);  // 0068CF74 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0068CF7E);  // 0068CF79 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0068CF7E add esp, 0x04
    Push(c, 0x82DDA8u);  // 0068CF81 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068CF86 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068CF8F);  // 0068CF8A call 0x0011EB50
    c.ebx = 0x17u;  // 0068CF8F mov ebx, 0x17
    Push(c, 0x815880u);  // 0068CF94 push 0x815880
    c.ecx = c.esp + 0x18u;  // 0068CF99 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0068CF9D mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0068CFA6);  // 0068CFA1 call 0x0011EB50
    Push(c, c.ebp);  // 0068CFA6 push ebp
    Push(c, c.ebp);  // 0068CFA7 push ebp
    c.edx = c.esp + 0x18u;  // 0068CFA8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068CFAC push edx
    c.eax = c.esp + 0x20u;  // 0068CFAD lea eax, [esp+0x20]
    Push(c, c.eax);  // 0068CFB1 push eax
    W8(c.esp + 0x38u, uint8_t(0x18u));  // 0068CFB2 mov byte ptr [esp+0x38], 0x18
    CallAt(c, R32(0x9221CCu), 0x0068CFBD);  // 0068CFB7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068CFBD add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0068CFC2 mov [esp+0x18], eax
    if (ua == ub) {  // 0068CFC6 jnz 0x0068CFCC
        W32(c.esp + 0x18u, c.ebp);  // 0068CFC8 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x921F4Cu);  // 0068CFCC mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 0068CFD2 mov eax, [ecx+0x8E8]
    c.edx = c.esp + 0x18u;  // 0068CFD8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068CFDC push edx
    Push(c, c.eax);  // 0068CFDD push eax
    CallAt(c, R32(0x922688u), 0x0068CFE4);  // 0068CFDE call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0068CFE4 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068CFE7 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0068CFEB mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0068CFF4);  // 0068CFEF call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068CFF4 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0068CFF8 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068D001);  // 0068CFFC call 0x0011D640
    Push(c, 0x82DDA8u);  // 0068D001 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068D006 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068D00F);  // 0068D00A call 0x0011EB50
    c.ebx = 0x19u;  // 0068D00F mov ebx, 0x19
    Push(c, 0x815870u);  // 0068D014 push 0x815870
    c.ecx = c.esp + 0x18u;  // 0068D019 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0068D01D mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0068D026);  // 0068D021 call 0x0011EB50
    Push(c, c.ebp);  // 0068D026 push ebp
    Push(c, c.ebp);  // 0068D027 push ebp
    c.eax = c.esp + 0x18u;  // 0068D028 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0068D02C push eax
    c.ecx = c.esp + 0x20u;  // 0068D02D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068D031 push ecx
    W8(c.esp + 0x38u, uint8_t(0x1Au));  // 0068D032 mov byte ptr [esp+0x38], 0x1A
    CallAt(c, R32(0x9221CCu), 0x0068D03D);  // 0068D037 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068D03D add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0068D042 mov [esp+0x18], eax
    if (ua == ub) {  // 0068D046 jnz 0x0068D04C
        W32(c.esp + 0x18u, c.ebp);  // 0068D048 mov [esp+0x18], ebp
    }
    c.edx = R32(0x921F4Cu);  // 0068D04C mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0068D052 mov eax, [edx+0x8E8]
    c.ecx = c.esp + 0x18u;  // 0068D058 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068D05C push ecx
    Push(c, c.eax);  // 0068D05D push eax
    CallAt(c, R32(0x922618u), 0x0068D064);  // 0068D05E call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0068D064 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068D067 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0068D06B mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0068D074);  // 0068D06F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068D074 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0068D078 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068D081);  // 0068D07C call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0068D081 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068D086 mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x840u);  // 0068D08C mov eax, [eax+0x840]
    Push(c, c.ecx);  // 0068D092 push ecx
    Push(c, c.eax);  // 0068D093 push eax
    CallAt(c, R32(0x92268Cu), 0x0068D09A);  // 0068D094 call [0x0092268C]
    c.eax = R32(0x921F4Cu);  // 0068D09A mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068D09F mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x898u);  // 0068D0A5 mov eax, [eax+0x898]
    Push(c, c.ecx);  // 0068D0AB push ecx
    Push(c, c.eax);  // 0068D0AC push eax
    CallAt(c, R32(0x92268Cu), 0x0068D0B3);  // 0068D0AD call [0x0092268C]
    c.eax = R32(0x921F4Cu);  // 0068D0B3 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068D0B8 mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x854u);  // 0068D0BE mov eax, [eax+0x854]
    Push(c, c.ecx);  // 0068D0C4 push ecx
    Push(c, c.eax);  // 0068D0C5 push eax
    CallAt(c, R32(0x92268Cu), 0x0068D0CC);  // 0068D0C6 call [0x0092268C]
    c.edx = R32(0x921F4Cu);  // 0068D0CC mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068D0D2 mov eax, [edx+0x900]
    Push(c, c.eax);  // 0068D0D8 push eax
    CallAt(c, R32(0x922210u), 0x0068D0DF);  // 0068D0D9 call [0x00922210]
    c.esp = c.esp + 0x1Cu;  // 0068D0DF add esp, 0x1C
    if (c.eax != 0) {  // 0068D0E4 jz 0x0068D102
        c.eax = R32(0x921F4Cu);  // 0068D0E6 mov eax, [0x00921F4C]
        c.ecx = R32(c.eax + 0x8E8u);  // 0068D0EB mov ecx, [eax+0x8E8]
        c.eax = R32(c.eax + 0x900u);  // 0068D0F1 mov eax, [eax+0x900]
        Push(c, c.ecx);  // 0068D0F7 push ecx
        Push(c, c.eax);  // 0068D0F8 push eax
        CallAt(c, R32(0x92268Cu), 0x0068D0FF);  // 0068D0F9 call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 0068D0FF add esp, 0x08
    }
    c.eax = R32(0x921F4Cu);  // 0068D102 mov eax, [0x00921F4C]
    if (c.eax != c.ebp) {  // 0068D109 jz 0x0068D110
        c.edi = c.eax + 0x4u;  // 0068D10B lea edi, [eax+0x04]
        goto loc_0068D112;  // 0068D10E jmp 0x0068D112
    }
    c.edi = 0u;  // 0068D110 xor edi, edi
loc_0068D112:
    Push(c, c.ecx);  // 0068D112 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0068D113 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0068D117 mov eax, esp
    Push(c, c.ecx);  // 0068D119 push ecx
    c.ecx = c.esp;  // 0068D11A mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0068D11C mov [esp+0x20], esp
    Push(c, 0x813968u);  // 0068D120 push 0x813968
    W32(c.eax, 0x3u);  // 0068D125 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0068D130);  // 0068D12B call 0x0011EB50
    Push(c, c.ecx);  // 0068D130 push ecx
    c.ecx = R32(c.edi);  // 0068D131 mov ecx, [edi]
    c.eax = c.esp;  // 0068D133 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0068D135 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0068D139 mov [eax], ecx
    CallAt(c, 0x0067A770, 0x0068D140);  // 0068D13B call 0x0067A770
    c.eax = R32(0x921F4Cu);  // 0068D140 mov eax, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0068D145 add esp, 0x0C
    if (c.eax != c.ebp) {  // 0068D14A jz 0x0068D151
        c.eax = c.eax + 0x4u;  // 0068D14C add eax, 0x04
        goto loc_0068D153;  // 0068D14F jmp 0x0068D153
    }
    c.eax = 0u;  // 0068D151 xor eax, eax
loc_0068D153:
    c.edi = R32(c.eax);  // 0068D153 mov edi, [eax]
    Push(c, 0xCu);  // 0068D155 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068D15D);  // 0068D157 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068D15D add esp, 0x04
    if (c.eax != c.ebp) {  // 0068D162 jz 0x0068D176
        W32(c.eax, 0x7F5BA0u);  // 0068D164 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x68C3F0u);  // 0068D16A mov dword ptr [eax+0x04], 0x68C3F0
        W32(c.eax + 0x8u, c.edi);  // 0068D171 mov [eax+0x08], edi
        goto loc_0068D178;  // 0068D174 jmp 0x0068D178
    }
    c.eax = 0u;  // 0068D176 xor eax, eax
loc_0068D178:
    Push(c, c.ebp);  // 0068D178 push ebp
    Push(c, c.eax);  // 0068D179 push eax
    Push(c, c.edi);  // 0068D17A push edi
    Push(c, c.ebp);  // 0068D17B push ebp
    Push(c, c.ebp);  // 0068D17C push ebp
    Push(c, c.ebp);  // 0068D17D push ebp
    CallAt(c, R32(0x92216Cu), 0x0068D184);  // 0068D17E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0068D184 add esp, 0x18
    Push(c, 0x815858u);  // 0068D187 push 0x815858
    c.ecx = c.esp + 0x1Cu;  // 0068D18C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0068D195);  // 0068D190 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0068D195 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0068D19B mov eax, [edx+0x8E8]
    Push(c, c.ebp);  // 0068D1A1 push ebp
    Push(c, 0x3A873F32u);  // 0068D1A2 push 0x3A873F32
    c.ecx = c.esp + 0x20u;  // 0068D1A7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068D1AB push ecx
    Push(c, c.eax);  // 0068D1AC push eax
    W32(c.esp + 0x38u, 0x1Bu);  // 0068D1AD mov dword ptr [esp+0x38], 0x1B
    CallAt(c, R32(0x92220Cu), 0x0068D1BB);  // 0068D1B5 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0068D1BB add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0068D1BE lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 0068D1C2 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068D1CB);  // 0068D1C6 call 0x0011D640
    Push(c, 0x40C00000u);  // 0068D1CB push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x0068D1D5);  // 0068D1D0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0068D1D5 add esp, 0x04
    Push(c, 0x815844u);  // 0068D1D8 push 0x815844
    c.ecx = c.esp + 0x1Cu;  // 0068D1DD lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0068D1E6);  // 0068D1E1 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0068D1E6 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x898u);  // 0068D1EC mov eax, [edx+0x898]
    Push(c, c.ebp);  // 0068D1F2 push ebp
    Push(c, 0x3A873F32u);  // 0068D1F3 push 0x3A873F32
    c.ecx = c.esp + 0x20u;  // 0068D1F8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068D1FC push ecx
    Push(c, c.eax);  // 0068D1FD push eax
    W32(c.esp + 0x38u, 0x1Cu);  // 0068D1FE mov dword ptr [esp+0x38], 0x1C
    CallAt(c, R32(0x92220Cu), 0x0068D20C);  // 0068D206 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0068D20C add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0068D20F lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 0068D213 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068D21C);  // 0068D217 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0068D21C mov eax, [0x00921F4C]
    if (c.eax != c.ebp) {  // 0068D223 jz 0x0068D22A
        c.edi = c.eax + 0x4u;  // 0068D225 lea edi, [eax+0x04]
        goto loc_0068D22C;  // 0068D228 jmp 0x0068D22C
    }
    c.edi = 0u;  // 0068D22A xor edi, edi
loc_0068D22C:
    Push(c, c.ecx);  // 0068D22C push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0068D22D mov [esp+0x1C], esp
    c.eax = c.esp;  // 0068D231 mov eax, esp
    Push(c, c.ecx);  // 0068D233 push ecx
    c.ecx = c.esp;  // 0068D234 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0068D236 mov [esp+0x20], esp
    Push(c, 0x813968u);  // 0068D23A push 0x813968
    W32(c.eax, 0x1u);  // 0068D23F mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0068D24A);  // 0068D245 call 0x0011EB50
    c.edx = R32(c.edi);  // 0068D24A mov edx, [edi]
    Push(c, c.ecx);  // 0068D24C push ecx
    c.eax = c.esp;  // 0068D24D mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0068D24F mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0068D253 mov [eax], edx
    CallAt(c, 0x0067A770, 0x0068D25A);  // 0068D255 call 0x0067A770
    c.eax = R32(0x921F4Cu);  // 0068D25A mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0068D25F mov ecx, [eax+0x8E8]
    Push(c, 0x42000000u);  // 0068D265 push 0x42000000
    Push(c, c.ecx);  // 0068D26A push ecx
    CallAt(c, R32(0x922DF4u), 0x0068D271);  // 0068D26B call [0x00922DF4]
    c.edx = R32(0x921F4Cu);  // 0068D271 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x840u);  // 0068D277 mov eax, [edx+0x840]
    Push(c, 0x42000000u);  // 0068D27D push 0x42000000
    Push(c, c.eax);  // 0068D282 push eax
    CallAt(c, R32(0x922DF4u), 0x0068D289);  // 0068D283 call [0x00922DF4]
    c.ecx = R32(0x921F4Cu);  // 0068D289 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x898u);  // 0068D28F mov edx, [ecx+0x898]
    Push(c, 0x42000000u);  // 0068D295 push 0x42000000
    Push(c, c.edx);  // 0068D29A push edx
    CallAt(c, R32(0x922DF4u), 0x0068D2A1);  // 0068D29B call [0x00922DF4]
    c.eax = R32(0x921F4Cu);  // 0068D2A1 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x854u);  // 0068D2A6 mov ecx, [eax+0x854]
    Push(c, 0x42000000u);  // 0068D2AC push 0x42000000
    Push(c, c.ecx);  // 0068D2B1 push ecx
    CallAt(c, R32(0x922DF4u), 0x0068D2B8);  // 0068D2B2 call [0x00922DF4]
    c.edx = R32(0x921F4Cu);  // 0068D2B8 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068D2BE mov eax, [edx+0x900]
    Push(c, c.eax);  // 0068D2C4 push eax
    CallAt(c, R32(0x922210u), 0x0068D2CB);  // 0068D2C5 call [0x00922210]
    c.esp = c.esp + 0x30u;  // 0068D2CB add esp, 0x30
    if (c.eax != 0) {  // 0068D2D0 jz 0x0068D2EC
        c.eax = R32(0x921F4Cu);  // 0068D2D2 mov eax, [0x00921F4C]
        c.ecx = R32(c.eax + 0x900u);  // 0068D2D7 mov ecx, [eax+0x900]
        Push(c, 0x42000000u);  // 0068D2DD push 0x42000000
        Push(c, c.ecx);  // 0068D2E2 push ecx
        CallAt(c, R32(0x922DF4u), 0x0068D2E9);  // 0068D2E3 call [0x00922DF4]
        c.esp = c.esp + 0x8u;  // 0068D2E9 add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 0068D2EC push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068D2F1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068D2FA);  // 0068D2F5 call 0x0011EB50
    c.ebx = 0x1Du;  // 0068D2FA mov ebx, 0x1D
    Push(c, 0x813A40u);  // 0068D2FF push 0x813A40
    c.ecx = c.esp + 0x18u;  // 0068D304 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0068D308 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0068D311);  // 0068D30C call 0x0011EB50
    Push(c, c.ebp);  // 0068D311 push ebp
    Push(c, c.ebp);  // 0068D312 push ebp
    c.edx = c.esp + 0x18u;  // 0068D313 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068D317 push edx
    c.eax = c.esp + 0x20u;  // 0068D318 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0068D31C push eax
    W8(c.esp + 0x38u, uint8_t(0x1Eu));  // 0068D31D mov byte ptr [esp+0x38], 0x1E
    CallAt(c, R32(0x9221CCu), 0x0068D328);  // 0068D322 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068D328 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0068D32D mov [esp+0x18], eax
    if (ua == ub) {  // 0068D331 jnz 0x0068D337
        W32(c.esp + 0x18u, c.ebp);  // 0068D333 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x921F4Cu);  // 0068D337 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 0068D33D mov eax, [ecx+0x8E8]
    c.edx = c.esp + 0x18u;  // 0068D343 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068D347 push edx
    Push(c, c.eax);  // 0068D348 push eax
    CallAt(c, R32(0x922688u), 0x0068D34F);  // 0068D349 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0068D34F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068D352 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0068D356 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0068D35F);  // 0068D35A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068D35F lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0068D363 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068D36C);  // 0068D367 call 0x0011D640
    Push(c, 0x3F000000u);  // 0068D36C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0068D376);  // 0068D371 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0068D376 mov eax, [0x00921F4C]
    c.edi = R32(c.eax + 0x8E8u);  // 0068D37B mov edi, [eax+0x8E8]
    Push(c, 0xCu);  // 0068D381 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068D389);  // 0068D383 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0068D389 add esp, 0x08
    if (c.eax != c.ebp) {  // 0068D38E jz 0x0068D3A2
        W32(c.eax, 0x7F5BA0u);  // 0068D390 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x664C70u);  // 0068D396 mov dword ptr [eax+0x04], 0x664C70
        W32(c.eax + 0x8u, c.edi);  // 0068D39D mov [eax+0x08], edi
        goto loc_0068D3A4;  // 0068D3A0 jmp 0x0068D3A4
    }
    c.eax = 0u;  // 0068D3A2 xor eax, eax
loc_0068D3A4:
    Push(c, c.ebp);  // 0068D3A4 push ebp
    Push(c, c.eax);  // 0068D3A5 push eax
    Push(c, c.edi);  // 0068D3A6 push edi
    Push(c, c.ebp);  // 0068D3A7 push ebp
    Push(c, c.ebp);  // 0068D3A8 push ebp
    Push(c, c.ebp);  // 0068D3A9 push ebp
    CallAt(c, R32(0x92216Cu), 0x0068D3B0);  // 0068D3AA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0068D3B0 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0068D3B3 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068D3B8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068D3C1);  // 0068D3BC call 0x0011EB50
    c.ebx = 0x1Fu;  // 0068D3C1 mov ebx, 0x1F
    Push(c, 0x813A00u);  // 0068D3C6 push 0x813A00
    c.ecx = c.esp + 0x18u;  // 0068D3CB lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0068D3CF mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0068D3D8);  // 0068D3D3 call 0x0011EB50
    Push(c, c.ebp);  // 0068D3D8 push ebp
    Push(c, c.ebp);  // 0068D3D9 push ebp
    c.ecx = c.esp + 0x18u;  // 0068D3DA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068D3DE push ecx
    c.edx = c.esp + 0x20u;  // 0068D3DF lea edx, [esp+0x20]
    Push(c, c.edx);  // 0068D3E3 push edx
    W8(c.esp + 0x38u, uint8_t(0x20u));  // 0068D3E4 mov byte ptr [esp+0x38], 0x20
    CallAt(c, R32(0x9221CCu), 0x0068D3EF);  // 0068D3E9 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068D3EF add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0068D3F4 mov [esp+0x18], eax
    if (ua == ub) {  // 0068D3F8 jnz 0x0068D3FE
        W32(c.esp + 0x18u, c.ebp);  // 0068D3FA mov [esp+0x18], ebp
    }
    c.eax = R32(0x921F4Cu);  // 0068D3FE mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 0068D403 mov eax, [eax+0x840]
    c.ecx = c.esp + 0x18u;  // 0068D409 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068D40D push ecx
    Push(c, c.eax);  // 0068D40E push eax
    CallAt(c, R32(0x922688u), 0x0068D415);  // 0068D40F call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0068D415 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068D418 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0068D41C mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0068D425);  // 0068D420 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068D425 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0068D429 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068D432);  // 0068D42D call 0x0011D640
    Push(c, 0x3F000000u);  // 0068D432 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0068D43C);  // 0068D437 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0068D43C add esp, 0x04
    Push(c, 0x82DDA8u);  // 0068D43F push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068D444 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068D44D);  // 0068D448 call 0x0011EB50
    c.ebx = 0x21u;  // 0068D44D mov ebx, 0x21
    Push(c, 0x813A2Cu);  // 0068D452 push 0x813A2C
    c.ecx = c.esp + 0x18u;  // 0068D457 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0068D45B mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0068D464);  // 0068D45F call 0x0011EB50
    Push(c, c.ebp);  // 0068D464 push ebp
    Push(c, c.ebp);  // 0068D465 push ebp
    c.edx = c.esp + 0x18u;  // 0068D466 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068D46A push edx
    c.eax = c.esp + 0x20u;  // 0068D46B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0068D46F push eax
    W8(c.esp + 0x38u, uint8_t(0x22u));  // 0068D470 mov byte ptr [esp+0x38], 0x22
    CallAt(c, R32(0x9221CCu), 0x0068D47B);  // 0068D475 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068D47B add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0068D480 mov [esp+0x18], eax
    if (ua == ub) {  // 0068D484 jnz 0x0068D48A
        W32(c.esp + 0x18u, c.ebp);  // 0068D486 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x921F4Cu);  // 0068D48A mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x898u);  // 0068D490 mov eax, [ecx+0x898]
    c.edx = c.esp + 0x18u;  // 0068D496 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068D49A push edx
    Push(c, c.eax);  // 0068D49B push eax
    CallAt(c, R32(0x922688u), 0x0068D4A2);  // 0068D49C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0068D4A2 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068D4A5 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0068D4A9 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0068D4B2);  // 0068D4AD call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068D4B2 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0068D4B6 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068D4BF);  // 0068D4BA call 0x0011D640
    Push(c, 0x3F000000u);  // 0068D4BF push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0068D4C9);  // 0068D4C4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0068D4C9 add esp, 0x04
    Push(c, 0x82DDA8u);  // 0068D4CC push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068D4D1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068D4DA);  // 0068D4D5 call 0x0011EB50
    c.ebx = 0x23u;  // 0068D4DA mov ebx, 0x23
    Push(c, 0x813A14u);  // 0068D4DF push 0x813A14
    c.ecx = c.esp + 0x18u;  // 0068D4E4 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0068D4E8 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0068D4F1);  // 0068D4EC call 0x0011EB50
    Push(c, c.ebp);  // 0068D4F1 push ebp
    Push(c, c.ebp);  // 0068D4F2 push ebp
    c.eax = c.esp + 0x18u;  // 0068D4F3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0068D4F7 push eax
    c.ecx = c.esp + 0x20u;  // 0068D4F8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068D4FC push ecx
    W8(c.esp + 0x38u, uint8_t(0x24u));  // 0068D4FD mov byte ptr [esp+0x38], 0x24
    CallAt(c, R32(0x9221CCu), 0x0068D508);  // 0068D502 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068D508 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0068D50D mov [esp+0x18], eax
    if (ua == ub) {  // 0068D511 jnz 0x0068D517
        W32(c.esp + 0x18u, c.ebp);  // 0068D513 mov [esp+0x18], ebp
    }
    c.edx = R32(0x921F4Cu);  // 0068D517 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 0068D51D mov eax, [edx+0x854]
    c.ecx = c.esp + 0x18u;  // 0068D523 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0068D527 push ecx
    Push(c, c.eax);  // 0068D528 push eax
    CallAt(c, R32(0x922688u), 0x0068D52F);  // 0068D529 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0068D52F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0068D532 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0068D536 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0068D53F);  // 0068D53A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068D53F lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0068D543 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068D54C);  // 0068D547 call 0x0011D640
    Push(c, 0x3F000000u);  // 0068D54C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0068D556);  // 0068D551 call 0x0011E4F0
    c.edx = R32(0x921F4Cu);  // 0068D556 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068D55C mov eax, [edx+0x900]
    Push(c, c.eax);  // 0068D562 push eax
    CallAt(c, R32(0x922210u), 0x0068D569);  // 0068D563 call [0x00922210]
    c.esp = c.esp + 0x8u;  // 0068D569 add esp, 0x08
    if (c.eax != 0) {  // 0068D56E jz 0x0068D5F4
        Push(c, 0x82DDA8u);  // 0068D574 push 0x82DDA8
        c.ecx = c.esp + 0x14u;  // 0068D579 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0068D582);  // 0068D57D call 0x0011EB50
        c.ebx = 0x25u;  // 0068D582 mov ebx, 0x25
        Push(c, 0x8139E8u);  // 0068D587 push 0x8139E8
        c.ecx = c.esp + 0x18u;  // 0068D58C lea ecx, [esp+0x18]
        W32(c.esp + 0x2Cu, c.ebx);  // 0068D590 mov [esp+0x2C], ebx
        CallAt(c, 0x0011EB50, 0x0068D599);  // 0068D594 call 0x0011EB50
        Push(c, c.ebp);  // 0068D599 push ebp
        Push(c, c.ebp);  // 0068D59A push ebp
        c.eax = c.esp + 0x18u;  // 0068D59B lea eax, [esp+0x18]
        Push(c, c.eax);  // 0068D59F push eax
        c.ecx = c.esp + 0x20u;  // 0068D5A0 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0068D5A4 push ecx
        W8(c.esp + 0x38u, uint8_t(0x26u));  // 0068D5A5 mov byte ptr [esp+0x38], 0x26
        CallAt(c, R32(0x9221CCu), 0x0068D5B0);  // 0068D5AA call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 0068D5B0 add esp, 0x10
        ua = c.eax; ub = c.esi;
        W32(c.esp + 0x18u, c.eax);  // 0068D5B5 mov [esp+0x18], eax
        if (ua == ub) {  // 0068D5B9 jnz 0x0068D5BF
            W32(c.esp + 0x18u, c.ebp);  // 0068D5BB mov [esp+0x18], ebp
        }
        c.edx = R32(0x921F4Cu);  // 0068D5BF mov edx, [0x00921F4C]
        c.eax = R32(c.edx + 0x900u);  // 0068D5C5 mov eax, [edx+0x900]
        c.ecx = c.esp + 0x18u;  // 0068D5CB lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0068D5CF push ecx
        Push(c, c.eax);  // 0068D5D0 push eax
        CallAt(c, R32(0x922688u), 0x0068D5D7);  // 0068D5D1 call [0x00922688]
        c.esp = c.esp + 0x8u;  // 0068D5D7 add esp, 0x08
        c.ecx = c.esp + 0x14u;  // 0068D5DA lea ecx, [esp+0x14]
        W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0068D5DE mov byte ptr [esp+0x28], bl
        CallAt(c, 0x0011D640, 0x0068D5E7);  // 0068D5E2 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 0068D5E7 lea ecx, [esp+0x10]
        W32(c.esp + 0x28u, c.esi);  // 0068D5EB mov [esp+0x28], esi
        CallAt(c, 0x0011D640, 0x0068D5F4);  // 0068D5EF call 0x0011D640
    }
    c.eax = R32(0x921F4Cu);  // 0068D5F4 mov eax, [0x00921F4C]
    if (c.eax != c.ebp) {  // 0068D5FB jz 0x0068D602
        c.edi = c.eax + 0x4u;  // 0068D5FD lea edi, [eax+0x04]
        goto loc_0068D604;  // 0068D600 jmp 0x0068D604
    }
    c.edi = 0u;  // 0068D602 xor edi, edi
loc_0068D604:
    Push(c, c.ecx);  // 0068D604 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0068D605 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0068D609 mov eax, esp
    Push(c, c.ecx);  // 0068D60B push ecx
    c.ecx = c.esp;  // 0068D60C mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0068D60E mov [esp+0x20], esp
    Push(c, 0x813968u);  // 0068D612 push 0x813968
    W32(c.eax, 0x1u);  // 0068D617 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0068D622);  // 0068D61D call 0x0011EB50
    c.edx = R32(c.edi);  // 0068D622 mov edx, [edi]
    Push(c, c.ecx);  // 0068D624 push ecx
    c.eax = c.esp;  // 0068D625 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0068D627 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0068D62B mov [eax], edx
    CallAt(c, 0x0067A770, 0x0068D632);  // 0068D62D call 0x0067A770
    c.esp = c.esp + 0xCu;  // 0068D632 add esp, 0x0C
    Push(c, 0x815834u);  // 0068D635 push 0x815834
    c.ecx = c.esp + 0x20u;  // 0068D63A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0068D643);  // 0068D63E call 0x0011EB50
    c.eax = R32(c.esp + 0x1Cu);  // 0068D643 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x28u, 0x27u);  // 0068D649 mov dword ptr [esp+0x28], 0x27
    if (ua != ub) {  // 0068D651 jz 0x0068D658
        c.eax = c.eax + 0x6u;  // 0068D653 add eax, 0x06
        goto loc_0068D65A;  // 0068D656 jmp 0x0068D65A
    }
    c.eax = 0u;  // 0068D658 xor eax, eax
loc_0068D65A:
    Push(c, c.eax);  // 0068D65A push eax
    CallAt(c, R32(0x922320u), 0x0068D661);  // 0068D65B call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0068D661 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0068D664 lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.esi);  // 0068D668 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0068D671);  // 0068D66C call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0068D671 mov eax, [0x00921F4C]
    if (c.eax != c.ebp) {  // 0068D678 jz 0x0068D67F
        c.eax = c.eax + 0x4u;  // 0068D67A add eax, 0x04
        goto loc_0068D681;  // 0068D67D jmp 0x0068D681
    }
    c.eax = 0u;  // 0068D67F xor eax, eax
loc_0068D681:
    c.eax = R32(c.eax);  // 0068D681 mov eax, [eax]
    Push(c, 0x4BEBE305u);  // 0068D683 push 0x4BEBE305
    Push(c, c.eax);  // 0068D688 push eax
    CallAt(c, R32(0x9221A4u), 0x0068D68F);  // 0068D689 call [0x009221A4]
    c.ecx = R32(c.esp + 0x28u);  // 0068D68F mov ecx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0068D693 add esp, 0x08
    c.edi = Pop(c);  // 0068D696 pop edi
    c.esi = Pop(c);  // 0068D697 pop esi
    c.ebp = Pop(c);  // 0068D698 pop ebp
    W32(c.fs_base, c.ecx);  // 0068D699 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0068D6A0 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0068D6A1 add esp, 0x1C
    return Ret(c);  // 0068D6A4 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0067A940) { decomp::BroLvl_troina_Event3NestAllies(ctx); }
DECOMP_FUNC(00687450) { decomp::BroLvl_troina_Event5Market(ctx); }
DECOMP_FUNC(0068766D) { decomp::BroLvl_troina_DynArray_Resize_ForceSpawn_event5_w1a(ctx); }
DECOMP_FUNC(0068C450) { decomp::BroLvl_troina_WaitTill_ScrSentient_SetFloat_18_targetname(ctx); }
