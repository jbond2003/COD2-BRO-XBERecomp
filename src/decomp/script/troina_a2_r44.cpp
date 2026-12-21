// script / TROINA mission section, agent 2 round 44: troina level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_KellySidePath (0066B870): calls ScrWait_NotifyName ("kelly_show_player"), Scr_EndOnString ("stop_side_path"), the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_7e8, the script interface's ScrActor_SetInt_7b0, the script interface's ScrActor_SetInt_7b4, the script interface's ScrActor_SetFloat_82c, the script interface's GScr_GetNode ("targetname", "jl22"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_HashName ("next_node"), the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "jl58"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_HashName ("next_node"), the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "kelly_path_b2"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrActor_SetFloat_82c, Scr_WaitTill, Scr_HashName ("next_node"), the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "jl63"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitFrames, Scr_WaitTill (2 times), Scr_HashName ("next_node"), the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "jl59"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitFrames, Scr_WaitTill, Scr_HashName ("next_node"), the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "jl60"), the script interface's GScr_SetGoalPosFromNode, the script interface's ScrActor_SetInt_7e8, Scr_WaitTill (2 times), Scr_HashName ("next_node"), the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "jl61"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitFrames, ScrWait_NotifyName ("mg_gunner_dead"), Scr_HashName ("next_node"), the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "kelly_kick_node"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("blockade_germans_dead") (notify hashes 0xFFFFFFFF, 0x43960000, 0x4B095440); sets to 1 the byte +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_KellySidePath(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0066B870 push 0xFFFFFFFF
    Push(c, 0x3593DEu);  // 0066B872 push 0x3593DE
    c.eax = R32(c.fs_base);  // 0066B877 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066B87D push eax
    W32(c.fs_base, c.esp);  // 0066B87E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0066B885 sub esp, 0x14
    c.eax = R32(0x921F4Cu);  // 0066B888 mov eax, [0x00921F4C]
    Push(c, c.ebx);  // 0066B88D push ebx
    Push(c, c.ebp);  // 0066B88E push ebp
    c.ebx = 0u;  // 0066B88F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0066B893 push esi
    Push(c, c.edi);  // 0066B894 push edi
    W32(c.esp + 0x10u, c.ebx);  // 0066B895 mov [esp+0x10], ebx
    if (ua != ub) {  // 0066B899 jz 0x0066B8A0
        c.ecx = c.eax + 0x4u;  // 0066B89B lea ecx, [eax+0x04]
        goto loc_0066B8A2;  // 0066B89E jmp 0x0066B8A2
    }
    c.ecx = 0u;  // 0066B8A0 xor ecx, ecx
loc_0066B8A2:
    Push(c, 0x813DF8u);  // 0066B8A2 push 0x813DF8
    Push(c, c.ecx);  // 0066B8A7 push ecx
    c.ecx = R32(c.ecx);  // 0066B8A8 mov ecx, [ecx]
    c.eax = c.esp;  // 0066B8AA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0066B8AC mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0066B8B0 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0066B8B7);  // 0066B8B2 call 0x0011E750
    c.ecx = R32(0x921F4Cu);  // 0066B8B7 mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0066B8BD add esp, 0x08
    if (c.ecx != c.ebx) {  // 0066B8C2 jz 0x0066B8C9
        c.ecx = c.ecx + 0x4u;  // 0066B8C4 add ecx, 0x04
        goto loc_0066B8CB;  // 0066B8C7 jmp 0x0066B8CB
    }
    c.ecx = 0u;  // 0066B8C9 xor ecx, ecx
loc_0066B8CB:
    c.edx = R32(c.ecx);  // 0066B8CB mov edx, [ecx]
    Push(c, 0x813DE8u);  // 0066B8CD push 0x813DE8
    Push(c, c.ecx);  // 0066B8D2 push ecx
    c.eax = c.esp;  // 0066B8D3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0066B8D5 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0066B8D9 mov [eax], edx
    CallAt(c, 0x0011D930, 0x0066B8E0);  // 0066B8DB call 0x0011D930
    c.eax = R32(0x921F4Cu);  // 0066B8E0 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x840u);  // 0066B8E5 mov ecx, [eax+0x840]
    Push(c, 0x1u);  // 0066B8EB push 0x01
    Push(c, c.ecx);  // 0066B8ED push ecx
    CallAt(c, R32(0x922E0Cu), 0x0066B8F4);  // 0066B8EE call [0x00922E0C]
    c.edx = R32(0x921F4Cu);  // 0066B8F4 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x840u);  // 0066B8FA mov eax, [edx+0x840]
    Push(c, 0x1u);  // 0066B900 push 0x01
    Push(c, c.eax);  // 0066B902 push eax
    CallAt(c, R32(0x922D14u), 0x0066B909);  // 0066B903 call [0x00922D14]
    c.ecx = R32(0x921F4Cu);  // 0066B909 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 0066B90F mov edx, [ecx+0x840]
    Push(c, c.ebx);  // 0066B915 push ebx
    Push(c, c.edx);  // 0066B916 push edx
    CallAt(c, R32(0x922CA4u), 0x0066B91D);  // 0066B917 call [0x00922CA4]
    c.eax = R32(0x921F4Cu);  // 0066B91D mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x840u);  // 0066B922 mov ecx, [eax+0x840]
    Push(c, 0x3u);  // 0066B928 push 0x03
    Push(c, c.ecx);  // 0066B92A push ecx
    CallAt(c, R32(0x922CACu), 0x0066B931);  // 0066B92B call [0x00922CAC]
    c.edx = R32(0x921F4Cu);  // 0066B931 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x840u);  // 0066B937 mov eax, [edx+0x840]
    Push(c, 0x43960000u);  // 0066B93D push 0x43960000
    Push(c, c.eax);  // 0066B942 push eax
    CallAt(c, R32(0x922C8Cu), 0x0066B949);  // 0066B943 call [0x00922C8C]
    c.edi = R32(0x8CA618u);  // 0066B949 mov edi, [0x008CA618]
    c.esp = c.esp + 0x30u;  // 0066B94F add esp, 0x30
    Push(c, 0x82DDA8u);  // 0066B952 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0066B957 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0066B960);  // 0066B95B call 0x0011EB50
    Push(c, 0x813DE0u);  // 0066B960 push 0x813DE0
    c.ecx = c.esp + 0x18u;  // 0066B965 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 0066B969 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0066B972);  // 0066B96D call 0x0011EB50
    Push(c, c.ebx);  // 0066B972 push ebx
    Push(c, c.ebx);  // 0066B973 push ebx
    c.ecx = c.esp + 0x20u;  // 0066B974 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0066B978 push ecx
    c.edx = c.esp + 0x20u;  // 0066B979 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0066B97D push edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0066B97E mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221CCu), 0x0066B989);  // 0066B983 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0066B989 add esp, 0x10
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0066B98C or ebp, 0xFFFFFFFF
    zf = c.eax == c.ebp;  // 0066B98F cmp eax, ebp
    if (zf) c.eax = c.ebx;  // 0066B991 cmovz eax, ebx
    c.ecx = c.esp + 0x14u;  // 0066B994 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 0066B998 mov [esp+0x10], eax
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0066B99C mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0066B9A6);  // 0066B9A1 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0066B9A6 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebp);  // 0066B9AA mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0066B9B3);  // 0066B9AE call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0066B9B3 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 0066B9B8 mov eax, [eax+0x840]
    c.ecx = c.esp + 0x10u;  // 0066B9BE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0066B9C2 push ecx
    Push(c, c.eax);  // 0066B9C3 push eax
    CallAt(c, R32(0x922688u), 0x0066B9CA);  // 0066B9C4 call [0x00922688]
    Push(c, c.ebx);  // 0066B9CA push ebx
    CallAt(c, 0x0011E540, 0x0066B9D0);  // 0066B9CB call 0x0011E540
    c.edx = R32(0x921F4Cu);  // 0066B9D0 mov edx, [0x00921F4C]
    c.esi = R32(c.edx + 0x840u);  // 0066B9D6 mov esi, [edx+0x840]
    Push(c, 0x10u);  // 0066B9DC push 0x10
    CallAt(c, R32(0x922928u), 0x0066B9E4);  // 0066B9DE call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0066B9E4 add esp, 0x10
    if (c.eax != c.ebx) {  // 0066B9E9 jz 0x0066BA00
        W32(c.eax, 0x7FFB54u);  // 0066B9EB mov dword ptr [eax], 0x7FFB54
        W32(c.eax + 0x4u, 0x6652F0u);  // 0066B9F1 mov dword ptr [eax+0x04], 0x6652F0
        W32(c.eax + 0x8u, c.esi);  // 0066B9F8 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0066B9FB mov [eax+0x0C], edi
        goto loc_0066BA02;  // 0066B9FE jmp 0x0066BA02
    }
    c.eax = 0u;  // 0066BA00 xor eax, eax
loc_0066BA02:
    Push(c, c.ebx);  // 0066BA02 push ebx
    Push(c, c.eax);  // 0066BA03 push eax
    Push(c, c.esi);  // 0066BA04 push esi
    Push(c, c.ebx);  // 0066BA05 push ebx
    Push(c, c.ebx);  // 0066BA06 push ebx
    Push(c, c.ebx);  // 0066BA07 push ebx
    CallAt(c, R32(0x92216Cu), 0x0066BA0E);  // 0066BA08 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0066BA0E mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x89Du)));  // 0066BA13 mov cl, byte ptr [eax+0x89D]
    c.esp = c.esp + 0x18u;  // 0066BA19 add esp, 0x18
    if ((c.ecx & 0xFF) == 0) {  // 0066BA1E jnz 0x0066BA3F
        c.eax = R32(c.eax + 0x4u);  // 0066BA20 mov eax, [eax+0x04]
        c.ecx = 0xE245CED5u;  // 0066BA23 mov ecx, 0xE245CED5
        Push(c, c.ecx);  // 0066BA28 push ecx
        Push(c, c.ecx);  // 0066BA29 push ecx
        c.ecx = c.esp;  // 0066BA2A mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0066BA2C mov [esp+0x20], esp
        W32(c.ecx, c.eax);  // 0066BA30 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0066BA37);  // 0066BA32 call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0066BA37 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0066BA3C add esp, 0x08
    }
    c.ecx = c.esp + 0x18u;  // 0066BA3F lea ecx, [esp+0x18]
    Push(c, 0x813A60u);  // 0066BA43 push 0x813A60
    Push(c, c.ecx);  // 0066BA48 push ecx
    c.esi = c.eax + 0x840u;  // 0066BA49 lea esi, [eax+0x840]
    CallAt(c, 0x0011D890, 0x0066BA54);  // 0066BA4F call 0x0011D890
    c.eax = R32(c.eax);  // 0066BA54 mov eax, [eax]
    c.esi = R32(c.esi);  // 0066BA56 mov esi, [esi]
    Push(c, c.eax);  // 0066BA58 push eax
    Push(c, c.esi);  // 0066BA59 push esi
    CallAt(c, R32(0x9221A4u), 0x0066BA60);  // 0066BA5A call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0066BA60 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0066BA63 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0066BA68 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066BA71);  // 0066BA6C call 0x0011EB50
    c.ebx = 0x2u;  // 0066BA71 mov ebx, 0x02
    Push(c, 0x813DD8u);  // 0066BA76 push 0x813DD8
    c.ecx = c.esp + 0x1Cu;  // 0066BA7B lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 0066BA7F mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0066BA88);  // 0066BA83 call 0x0011EB50
    Push(c, 0x0u);  // 0066BA88 push 0x00
    Push(c, 0x0u);  // 0066BA8A push 0x00
    c.edx = c.esp + 0x1Cu;  // 0066BA8C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0066BA90 push edx
    c.eax = c.esp + 0x24u;  // 0066BA91 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0066BA95 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 0066BA96 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221CCu), 0x0066BAA1);  // 0066BA9B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0066BAA1 add esp, 0x10
    if (c.eax == c.ebp) {  // 0066BAA6 jnz 0x0066BAAA
        c.eax = 0u;  // 0066BAA8 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 0066BAAA lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0066BAAE mov [esp+0x10], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0066BAB2 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0066BABB);  // 0066BAB6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066BABB lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 0066BABF mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0066BAC8);  // 0066BAC3 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0066BAC8 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x840u);  // 0066BACE mov eax, [ecx+0x840]
    c.edx = c.esp + 0x10u;  // 0066BAD4 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0066BAD8 push edx
    Push(c, c.eax);  // 0066BAD9 push eax
    CallAt(c, R32(0x922688u), 0x0066BAE0);  // 0066BADA call [0x00922688]
    Push(c, 0x0u);  // 0066BAE0 push 0x00
    CallAt(c, 0x0011E540, 0x0066BAE7);  // 0066BAE2 call 0x0011E540
    c.eax = R32(0x921F4Cu);  // 0066BAE7 mov eax, [0x00921F4C]
    c.esi = R32(c.eax + 0x840u);  // 0066BAEC mov esi, [eax+0x840]
    Push(c, 0x10u);  // 0066BAF2 push 0x10
    CallAt(c, R32(0x922928u), 0x0066BAFA);  // 0066BAF4 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0066BAFA add esp, 0x10
    if (c.eax != 0) {  // 0066BAFF jz 0x0066BB16
        W32(c.eax, 0x7FFB54u);  // 0066BB01 mov dword ptr [eax], 0x7FFB54
        W32(c.eax + 0x4u, 0x6652F0u);  // 0066BB07 mov dword ptr [eax+0x04], 0x6652F0
        W32(c.eax + 0x8u, c.esi);  // 0066BB0E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0066BB11 mov [eax+0x0C], edi
        goto loc_0066BB18;  // 0066BB14 jmp 0x0066BB18
    }
    c.eax = 0u;  // 0066BB16 xor eax, eax
loc_0066BB18:
    Push(c, 0x0u);  // 0066BB18 push 0x00
    Push(c, c.eax);  // 0066BB1A push eax
    Push(c, c.esi);  // 0066BB1B push esi
    Push(c, 0x0u);  // 0066BB1C push 0x00
    Push(c, 0x0u);  // 0066BB1E push 0x00
    Push(c, 0x0u);  // 0066BB20 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0066BB28);  // 0066BB22 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0066BB28 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8B4u)));  // 0066BB2D mov cl, byte ptr [eax+0x8B4]
    c.esp = c.esp + 0x18u;  // 0066BB33 add esp, 0x18
    if ((c.ecx & 0xFF) == 0) {  // 0066BB38 jnz 0x0066BB59
        c.edx = R32(c.eax + 0x4u);  // 0066BB3A mov edx, [eax+0x04]
        c.ecx = 0xE245CED6u;  // 0066BB3D mov ecx, 0xE245CED6
        Push(c, c.ecx);  // 0066BB42 push ecx
        Push(c, c.ecx);  // 0066BB43 push ecx
        c.ecx = c.esp;  // 0066BB44 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0066BB46 mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 0066BB4A mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0066BB51);  // 0066BB4C call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0066BB51 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0066BB56 add esp, 0x08
    }
    c.esi = c.eax + 0x840u;  // 0066BB59 lea esi, [eax+0x840]
    c.eax = c.esp + 0x18u;  // 0066BB5F lea eax, [esp+0x18]
    Push(c, 0x813A60u);  // 0066BB63 push 0x813A60
    Push(c, c.eax);  // 0066BB68 push eax
    CallAt(c, 0x0011D890, 0x0066BB6E);  // 0066BB69 call 0x0011D890
    c.eax = R32(c.eax);  // 0066BB6E mov eax, [eax]
    c.esi = R32(c.esi);  // 0066BB70 mov esi, [esi]
    Push(c, c.eax);  // 0066BB72 push eax
    Push(c, c.esi);  // 0066BB73 push esi
    CallAt(c, R32(0x9221A4u), 0x0066BB7A);  // 0066BB74 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0066BB7A add esp, 0x10
    Push(c, 0x82DDA8u);  // 0066BB7D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0066BB82 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066BB8B);  // 0066BB86 call 0x0011EB50
    c.ebx = 0x4u;  // 0066BB8B mov ebx, 0x04
    Push(c, 0x813DC8u);  // 0066BB90 push 0x813DC8
    c.ecx = c.esp + 0x1Cu;  // 0066BB95 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 0066BB99 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0066BBA2);  // 0066BB9D call 0x0011EB50
    Push(c, 0x0u);  // 0066BBA2 push 0x00
    Push(c, 0x0u);  // 0066BBA4 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0066BBA6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0066BBAA push ecx
    c.edx = c.esp + 0x24u;  // 0066BBAB lea edx, [esp+0x24]
    Push(c, c.edx);  // 0066BBAF push edx
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 0066BBB0 mov byte ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221CCu), 0x0066BBBB);  // 0066BBB5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0066BBBB add esp, 0x10
    if (c.eax == c.ebp) {  // 0066BBC0 jnz 0x0066BBC4
        c.eax = 0u;  // 0066BBC2 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 0066BBC4 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0066BBC8 mov [esp+0x10], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0066BBCC mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0066BBD5);  // 0066BBD0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066BBD5 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 0066BBD9 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0066BBE2);  // 0066BBDD call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0066BBE2 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 0066BBE7 mov eax, [eax+0x840]
    c.ecx = c.esp + 0x10u;  // 0066BBED lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0066BBF1 push ecx
    Push(c, c.eax);  // 0066BBF2 push eax
    CallAt(c, R32(0x922688u), 0x0066BBF9);  // 0066BBF3 call [0x00922688]
    Push(c, 0x0u);  // 0066BBF9 push 0x00
    CallAt(c, 0x0011E540, 0x0066BC00);  // 0066BBFB call 0x0011E540
    c.edx = R32(0x921F4Cu);  // 0066BC00 mov edx, [0x00921F4C]
    c.esi = R32(c.edx + 0x840u);  // 0066BC06 mov esi, [edx+0x840]
    Push(c, 0x10u);  // 0066BC0C push 0x10
    CallAt(c, R32(0x922928u), 0x0066BC14);  // 0066BC0E call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0066BC14 add esp, 0x10
    if (c.eax != 0) {  // 0066BC19 jz 0x0066BC30
        W32(c.eax, 0x7FFB54u);  // 0066BC1B mov dword ptr [eax], 0x7FFB54
        W32(c.eax + 0x4u, 0x6652F0u);  // 0066BC21 mov dword ptr [eax+0x04], 0x6652F0
        W32(c.eax + 0x8u, c.esi);  // 0066BC28 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0066BC2B mov [eax+0x0C], edi
        goto loc_0066BC32;  // 0066BC2E jmp 0x0066BC32
    }
    c.eax = 0u;  // 0066BC30 xor eax, eax
loc_0066BC32:
    Push(c, 0x0u);  // 0066BC32 push 0x00
    Push(c, c.eax);  // 0066BC34 push eax
    Push(c, c.esi);  // 0066BC35 push esi
    Push(c, 0x0u);  // 0066BC36 push 0x00
    Push(c, 0x0u);  // 0066BC38 push 0x00
    Push(c, 0x0u);  // 0066BC3A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0066BC42);  // 0066BC3C call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0066BC42 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x840u);  // 0066BC47 mov ecx, [eax+0x840]
    Push(c, 0x4B095440u);  // 0066BC4D push 0x4B095440
    Push(c, c.ecx);  // 0066BC52 push ecx
    CallAt(c, R32(0x922C8Cu), 0x0066BC59);  // 0066BC53 call [0x00922C8C]
    c.eax = R32(0x921F4Cu);  // 0066BC59 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x884u)));  // 0066BC5E mov cl, byte ptr [eax+0x884]
    c.esp = c.esp + 0x20u;  // 0066BC64 add esp, 0x20
    if ((c.ecx & 0xFF) == 0) {  // 0066BC69 jnz 0x0066BC8A
        c.edx = R32(c.eax + 0x4u);  // 0066BC6B mov edx, [eax+0x04]
        c.ecx = 0x173E5E95u;  // 0066BC6E mov ecx, 0x173E5E95
        Push(c, c.ecx);  // 0066BC73 push ecx
        Push(c, c.ecx);  // 0066BC74 push ecx
        c.ecx = c.esp;  // 0066BC75 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0066BC77 mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 0066BC7B mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0066BC82);  // 0066BC7D call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0066BC82 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0066BC87 add esp, 0x08
    }
    c.esi = c.eax + 0x840u;  // 0066BC8A lea esi, [eax+0x840]
    c.eax = c.esp + 0x18u;  // 0066BC90 lea eax, [esp+0x18]
    Push(c, 0x813A60u);  // 0066BC94 push 0x813A60
    Push(c, c.eax);  // 0066BC99 push eax
    CallAt(c, 0x0011D890, 0x0066BC9F);  // 0066BC9A call 0x0011D890
    c.eax = R32(c.eax);  // 0066BC9F mov eax, [eax]
    c.esi = R32(c.esi);  // 0066BCA1 mov esi, [esi]
    Push(c, c.eax);  // 0066BCA3 push eax
    Push(c, c.esi);  // 0066BCA4 push esi
    CallAt(c, R32(0x9221A4u), 0x0066BCAB);  // 0066BCA5 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0066BCAB add esp, 0x10
    Push(c, 0x82DDA8u);  // 0066BCAE push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0066BCB3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066BCBC);  // 0066BCB7 call 0x0011EB50
    c.ebx = 0x6u;  // 0066BCBC mov ebx, 0x06
    Push(c, 0x813DC0u);  // 0066BCC1 push 0x813DC0
    c.ecx = c.esp + 0x1Cu;  // 0066BCC6 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 0066BCCA mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0066BCD3);  // 0066BCCE call 0x0011EB50
    Push(c, 0x0u);  // 0066BCD3 push 0x00
    Push(c, 0x0u);  // 0066BCD5 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0066BCD7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0066BCDB push ecx
    c.edx = c.esp + 0x24u;  // 0066BCDC lea edx, [esp+0x24]
    Push(c, c.edx);  // 0066BCE0 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 0066BCE1 mov byte ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9221CCu), 0x0066BCEC);  // 0066BCE6 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0066BCEC add esp, 0x10
    if (c.eax == c.ebp) {  // 0066BCF1 jnz 0x0066BCF5
        c.eax = 0u;  // 0066BCF3 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 0066BCF5 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0066BCF9 mov [esp+0x10], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0066BCFD mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0066BD06);  // 0066BD01 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066BD06 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 0066BD0A mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0066BD13);  // 0066BD0E call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0066BD13 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 0066BD18 mov eax, [eax+0x840]
    c.ecx = c.esp + 0x10u;  // 0066BD1E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0066BD22 push ecx
    Push(c, c.eax);  // 0066BD23 push eax
    CallAt(c, R32(0x922688u), 0x0066BD2A);  // 0066BD24 call [0x00922688]
    Push(c, 0x0u);  // 0066BD2A push 0x00
    CallAt(c, 0x0011E540, 0x0066BD31);  // 0066BD2C call 0x0011E540
    c.eax = R32(0x921F4Cu);  // 0066BD31 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x910u)));  // 0066BD36 mov cl, byte ptr [eax+0x910]
    c.esp = c.esp + 0xCu;  // 0066BD3C add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) {  // 0066BD41 jnz 0x0066BD62
        c.edx = R32(c.eax + 0x4u);  // 0066BD43 mov edx, [eax+0x04]
        c.ecx = 0xE245CED7u;  // 0066BD46 mov ecx, 0xE245CED7
        Push(c, c.ecx);  // 0066BD4B push ecx
        Push(c, c.ecx);  // 0066BD4C push ecx
        c.ecx = c.esp;  // 0066BD4D mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0066BD4F mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 0066BD53 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0066BD5A);  // 0066BD55 call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0066BD5A mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0066BD5F add esp, 0x08
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x941u)));  // 0066BD62 mov cl, byte ptr [eax+0x941]
    if ((c.ecx & 0xFF) == 0) {  // 0066BD6A jnz 0x0066BD8B
        c.eax = R32(c.eax + 0x4u);  // 0066BD6C mov eax, [eax+0x04]
        c.ecx = 0xEE9E5B0Bu;  // 0066BD6F mov ecx, 0xEE9E5B0B
        Push(c, c.ecx);  // 0066BD74 push ecx
        Push(c, c.ecx);  // 0066BD75 push ecx
        c.ecx = c.esp;  // 0066BD76 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0066BD78 mov [esp+0x20], esp
        W32(c.ecx, c.eax);  // 0066BD7C mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0066BD83);  // 0066BD7E call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0066BD83 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0066BD88 add esp, 0x08
    }
    c.ecx = c.esp + 0x18u;  // 0066BD8B lea ecx, [esp+0x18]
    Push(c, 0x813A60u);  // 0066BD8F push 0x813A60
    Push(c, c.ecx);  // 0066BD94 push ecx
    c.esi = c.eax + 0x840u;  // 0066BD95 lea esi, [eax+0x840]
    CallAt(c, 0x0011D890, 0x0066BDA0);  // 0066BD9B call 0x0011D890
    c.eax = R32(c.eax);  // 0066BDA0 mov eax, [eax]
    c.esi = R32(c.esi);  // 0066BDA2 mov esi, [esi]
    Push(c, c.eax);  // 0066BDA4 push eax
    Push(c, c.esi);  // 0066BDA5 push esi
    CallAt(c, R32(0x9221A4u), 0x0066BDAC);  // 0066BDA6 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0066BDAC add esp, 0x10
    Push(c, 0x82DDA8u);  // 0066BDAF push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0066BDB4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066BDBD);  // 0066BDB8 call 0x0011EB50
    c.ebx = 0x8u;  // 0066BDBD mov ebx, 0x08
    Push(c, 0x813DB8u);  // 0066BDC2 push 0x813DB8
    c.ecx = c.esp + 0x1Cu;  // 0066BDC7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 0066BDCB mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0066BDD4);  // 0066BDCF call 0x0011EB50
    Push(c, 0x0u);  // 0066BDD4 push 0x00
    Push(c, 0x0u);  // 0066BDD6 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0066BDD8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0066BDDC push edx
    c.eax = c.esp + 0x24u;  // 0066BDDD lea eax, [esp+0x24]
    Push(c, c.eax);  // 0066BDE1 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x9u));  // 0066BDE2 mov byte ptr [esp+0x3C], 0x09
    CallAt(c, R32(0x9221CCu), 0x0066BDED);  // 0066BDE7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0066BDED add esp, 0x10
    if (c.eax == c.ebp) {  // 0066BDF2 jnz 0x0066BDF6
        c.eax = 0u;  // 0066BDF4 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 0066BDF6 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0066BDFA mov [esp+0x10], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0066BDFE mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0066BE07);  // 0066BE02 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066BE07 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 0066BE0B mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0066BE14);  // 0066BE0F call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0066BE14 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x840u);  // 0066BE1A mov eax, [ecx+0x840]
    c.edx = c.esp + 0x10u;  // 0066BE20 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0066BE24 push edx
    Push(c, c.eax);  // 0066BE25 push eax
    CallAt(c, R32(0x922688u), 0x0066BE2C);  // 0066BE26 call [0x00922688]
    Push(c, 0x0u);  // 0066BE2C push 0x00
    CallAt(c, 0x0011E540, 0x0066BE33);  // 0066BE2E call 0x0011E540
    c.eax = R32(0x921F4Cu);  // 0066BE33 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x93Cu)));  // 0066BE38 mov cl, byte ptr [eax+0x93C]
    c.esp = c.esp + 0xCu;  // 0066BE3E add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) {  // 0066BE43 jnz 0x0066BE64
        c.eax = R32(c.eax + 0x4u);  // 0066BE45 mov eax, [eax+0x04]
        c.ecx = 0xE245CED0u;  // 0066BE48 mov ecx, 0xE245CED0
        Push(c, c.ecx);  // 0066BE4D push ecx
        Push(c, c.ecx);  // 0066BE4E push ecx
        c.ecx = c.esp;  // 0066BE4F mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0066BE51 mov [esp+0x20], esp
        W32(c.ecx, c.eax);  // 0066BE55 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0066BE5C);  // 0066BE57 call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0066BE5C mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0066BE61 add esp, 0x08
    }
    c.ecx = c.esp + 0x18u;  // 0066BE64 lea ecx, [esp+0x18]
    Push(c, 0x813A60u);  // 0066BE68 push 0x813A60
    Push(c, c.ecx);  // 0066BE6D push ecx
    c.esi = c.eax + 0x840u;  // 0066BE6E lea esi, [eax+0x840]
    CallAt(c, 0x0011D890, 0x0066BE79);  // 0066BE74 call 0x0011D890
    c.eax = R32(c.eax);  // 0066BE79 mov eax, [eax]
    c.esi = R32(c.esi);  // 0066BE7B mov esi, [esi]
    Push(c, c.eax);  // 0066BE7D push eax
    Push(c, c.esi);  // 0066BE7E push esi
    CallAt(c, R32(0x9221A4u), 0x0066BE85);  // 0066BE7F call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0066BE85 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0066BE88 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0066BE8D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066BE96);  // 0066BE91 call 0x0011EB50
    c.ebx = 0xAu;  // 0066BE96 mov ebx, 0x0A
    Push(c, 0x813DB0u);  // 0066BE9B push 0x813DB0
    c.ecx = c.esp + 0x1Cu;  // 0066BEA0 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 0066BEA4 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0066BEAD);  // 0066BEA8 call 0x0011EB50
    Push(c, 0x0u);  // 0066BEAD push 0x00
    Push(c, 0x0u);  // 0066BEAF push 0x00
    c.edx = c.esp + 0x1Cu;  // 0066BEB1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0066BEB5 push edx
    c.eax = c.esp + 0x24u;  // 0066BEB6 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0066BEBA push eax
    W8(c.esp + 0x3Cu, uint8_t(0xBu));  // 0066BEBB mov byte ptr [esp+0x3C], 0x0B
    CallAt(c, R32(0x9221CCu), 0x0066BEC6);  // 0066BEC0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0066BEC6 add esp, 0x10
    if (c.eax == c.ebp) {  // 0066BECB jnz 0x0066BECF
        c.eax = 0u;  // 0066BECD xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 0066BECF lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0066BED3 mov [esp+0x10], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0066BED7 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0066BEE0);  // 0066BEDB call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066BEE0 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 0066BEE4 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0066BEED);  // 0066BEE8 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0066BEED mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x840u);  // 0066BEF3 mov eax, [ecx+0x840]
    c.edx = c.esp + 0x10u;  // 0066BEF9 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0066BEFD push edx
    Push(c, c.eax);  // 0066BEFE push eax
    CallAt(c, R32(0x922688u), 0x0066BF05);  // 0066BEFF call [0x00922688]
    c.eax = R32(0x921F4Cu);  // 0066BF05 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x840u);  // 0066BF0A mov ecx, [eax+0x840]
    Push(c, 0x0u);  // 0066BF10 push 0x00
    Push(c, c.ecx);  // 0066BF12 push ecx
    CallAt(c, R32(0x922D14u), 0x0066BF19);  // 0066BF13 call [0x00922D14]
    c.eax = R32(0x921F4Cu);  // 0066BF19 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x894u)));  // 0066BF1E mov cl, byte ptr [eax+0x894]
    c.esp = c.esp + 0x10u;  // 0066BF24 add esp, 0x10
    if ((c.ecx & 0xFF) == 0) {  // 0066BF29 jnz 0x0066BF4A
        c.edx = R32(c.eax + 0x4u);  // 0066BF2B mov edx, [eax+0x04]
        c.ecx = 0xE245CED1u;  // 0066BF2E mov ecx, 0xE245CED1
        Push(c, c.ecx);  // 0066BF33 push ecx
        Push(c, c.ecx);  // 0066BF34 push ecx
        c.ecx = c.esp;  // 0066BF35 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0066BF37 mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 0066BF3B mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0066BF42);  // 0066BF3D call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0066BF42 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0066BF47 add esp, 0x08
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x940u)));  // 0066BF4A mov cl, byte ptr [eax+0x940]
    if ((c.ecx & 0xFF) == 0) {  // 0066BF52 jnz 0x0066BF73
        c.eax = R32(c.eax + 0x4u);  // 0066BF54 mov eax, [eax+0x04]
        c.ecx = 0xCD57DADu;  // 0066BF57 mov ecx, 0xCD57DAD
        Push(c, c.ecx);  // 0066BF5C push ecx
        Push(c, c.ecx);  // 0066BF5D push ecx
        c.ecx = c.esp;  // 0066BF5E mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0066BF60 mov [esp+0x20], esp
        W32(c.ecx, c.eax);  // 0066BF64 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0066BF6B);  // 0066BF66 call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0066BF6B mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0066BF70 add esp, 0x08
    }
    c.ecx = c.esp + 0x18u;  // 0066BF73 lea ecx, [esp+0x18]
    Push(c, 0x813A60u);  // 0066BF77 push 0x813A60
    Push(c, c.ecx);  // 0066BF7C push ecx
    c.esi = c.eax + 0x840u;  // 0066BF7D lea esi, [eax+0x840]
    CallAt(c, 0x0011D890, 0x0066BF88);  // 0066BF83 call 0x0011D890
    c.eax = R32(c.eax);  // 0066BF88 mov eax, [eax]
    c.esi = R32(c.esi);  // 0066BF8A mov esi, [esi]
    Push(c, c.eax);  // 0066BF8C push eax
    Push(c, c.esi);  // 0066BF8D push esi
    CallAt(c, R32(0x9221A4u), 0x0066BF94);  // 0066BF8E call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0066BF94 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0066BF97 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0066BF9C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066BFA5);  // 0066BFA0 call 0x0011EB50
    c.ebx = 0xCu;  // 0066BFA5 mov ebx, 0x0C
    Push(c, 0x813DA8u);  // 0066BFAA push 0x813DA8
    c.ecx = c.esp + 0x1Cu;  // 0066BFAF lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 0066BFB3 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0066BFBC);  // 0066BFB7 call 0x0011EB50
    Push(c, 0x0u);  // 0066BFBC push 0x00
    Push(c, 0x0u);  // 0066BFBE push 0x00
    c.edx = c.esp + 0x1Cu;  // 0066BFC0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0066BFC4 push edx
    c.eax = c.esp + 0x24u;  // 0066BFC5 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0066BFC9 push eax
    W8(c.esp + 0x3Cu, uint8_t(0xDu));  // 0066BFCA mov byte ptr [esp+0x3C], 0x0D
    CallAt(c, R32(0x9221CCu), 0x0066BFD5);  // 0066BFCF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0066BFD5 add esp, 0x10
    if (c.eax == c.ebp) {  // 0066BFDA jnz 0x0066BFDE
        c.eax = 0u;  // 0066BFDC xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 0066BFDE lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0066BFE2 mov [esp+0x10], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0066BFE6 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0066BFEF);  // 0066BFEA call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066BFEF lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 0066BFF3 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0066BFFC);  // 0066BFF7 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0066BFFC mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x840u);  // 0066C002 mov eax, [ecx+0x840]
    c.edx = c.esp + 0x10u;  // 0066C008 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0066C00C push edx
    Push(c, c.eax);  // 0066C00D push eax
    CallAt(c, R32(0x922688u), 0x0066C014);  // 0066C00E call [0x00922688]
    Push(c, 0x0u);  // 0066C014 push 0x00
    CallAt(c, 0x0011E540, 0x0066C01B);  // 0066C016 call 0x0011E540
    c.ecx = R32(0x921F4Cu);  // 0066C01B mov ecx, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0066C021 add esp, 0x0C
    if (c.ecx != 0) {  // 0066C026 jz 0x0066C02D
        c.ecx = c.ecx + 0x4u;  // 0066C028 add ecx, 0x04
        goto loc_0066C02F;  // 0066C02B jmp 0x0066C02F
    }
    c.ecx = 0u;  // 0066C02D xor ecx, ecx
loc_0066C02F:
    Push(c, 0x813D98u);  // 0066C02F push 0x813D98
    Push(c, c.ecx);  // 0066C034 push ecx
    c.ecx = R32(c.ecx);  // 0066C035 mov ecx, [ecx]
    c.eax = c.esp;  // 0066C037 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0066C039 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0066C03D mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0066C044);  // 0066C03F call 0x0011E750
    c.esi = R32(0x921F4Cu);  // 0066C044 mov esi, [0x00921F4C]
    c.edx = c.esp + 0x20u;  // 0066C04A lea edx, [esp+0x20]
    Push(c, 0x813A60u);  // 0066C04E push 0x813A60
    Push(c, c.edx);  // 0066C053 push edx
    c.esi = c.esi + 0x840u;  // 0066C054 add esi, 0x840
    CallAt(c, 0x0011D890, 0x0066C05F);  // 0066C05A call 0x0011D890
    c.eax = R32(c.eax);  // 0066C05F mov eax, [eax]
    c.esi = R32(c.esi);  // 0066C061 mov esi, [esi]
    Push(c, c.eax);  // 0066C063 push eax
    Push(c, c.esi);  // 0066C064 push esi
    CallAt(c, R32(0x9221A4u), 0x0066C06B);  // 0066C065 call [0x009221A4]
    c.esp = c.esp + 0x18u;  // 0066C06B add esp, 0x18
    Push(c, 0x82DDA8u);  // 0066C06E push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0066C073 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0066C07C);  // 0066C077 call 0x0011EB50
    c.ebx = 0xEu;  // 0066C07C mov ebx, 0x0E
    Push(c, 0x813D88u);  // 0066C081 push 0x813D88
    c.ecx = c.esp + 0x20u;  // 0066C086 lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.ebx);  // 0066C08A mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0066C093);  // 0066C08E call 0x0011EB50
    Push(c, 0x0u);  // 0066C093 push 0x00
    Push(c, 0x0u);  // 0066C095 push 0x00
    c.eax = c.esp + 0x28u;  // 0066C097 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0066C09B push eax
    c.ecx = c.esp + 0x28u;  // 0066C09C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0066C0A0 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0xFu));  // 0066C0A1 mov byte ptr [esp+0x3C], 0x0F
    CallAt(c, R32(0x9221CCu), 0x0066C0AC);  // 0066C0A6 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0066C0AC add esp, 0x10
    if (c.eax == c.ebp) {  // 0066C0B1 jnz 0x0066C0B5
        c.eax = 0u;  // 0066C0B3 xor eax, eax
    }
    c.ecx = c.esp + 0x1Cu;  // 0066C0B5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 0066C0B9 mov [esp+0x10], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0066C0BD mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0066C0C6);  // 0066C0C1 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0066C0C6 lea ecx, [esp+0x20]
    W32(c.esp + 0x2Cu, c.ebp);  // 0066C0CA mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0066C0D3);  // 0066C0CE call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0066C0D3 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x840u);  // 0066C0D9 mov eax, [edx+0x840]
    c.ecx = c.esp + 0x10u;  // 0066C0DF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0066C0E3 push ecx
    Push(c, c.eax);  // 0066C0E4 push eax
    CallAt(c, R32(0x922688u), 0x0066C0EB);  // 0066C0E5 call [0x00922688]
    c.eax = R32(0x921F4Cu);  // 0066C0EB mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0066C0F0 add esp, 0x08
    if (c.eax != 0) {  // 0066C0F5 jz 0x0066C0FC
        c.eax = c.eax + 0x4u;  // 0066C0F7 add eax, 0x04
        goto loc_0066C0FE;  // 0066C0FA jmp 0x0066C0FE
    }
    c.eax = 0u;  // 0066C0FC xor eax, eax
loc_0066C0FE:
    c.edx = R32(c.eax);  // 0066C0FE mov edx, [eax]
    Push(c, 0x813D70u);  // 0066C100 push 0x813D70
    Push(c, c.ecx);  // 0066C105 push ecx
    c.ecx = c.esp;  // 0066C106 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0066C108 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0066C10C mov [ecx], edx
    CallAt(c, 0x0011E750, 0x0066C113);  // 0066C10E call 0x0011E750
    c.ecx = R32(c.esp + 0x2Cu);  // 0066C113 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0066C117 add esp, 0x08
    c.edi = Pop(c);  // 0066C11A pop edi
    c.esi = Pop(c);  // 0066C11B pop esi
    c.ebp = Pop(c);  // 0066C11C pop ebp
    W32(c.fs_base, c.ecx);  // 0066C11D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0066C124 pop ebx
    c.esp = c.esp + 0x20u;  // 0066C125 add esp, 0x20
    return Ret(c);  // 0066C128 ret
}

// BroLvl_troina_Event6ChurchSherman_2 (006728B0): calls the script interface's GScr_SpawnVehicle ("Troina_ChurchSherman2", "event6_sherman2", "v_sherman"), the script interface's ScrEnt_SetHealth, Scr_StartThread_ent_str_PROLOGUE ("no_turret"), Scr_GetEntArray ("ev6_tank_ally"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize, DynArray_Resize ("tank_friendly_"), the script interface's ScrEnt_SetTargetname, DynArray_Resize ("even6_starting_battle_2"), the script interface's ScrEnt_SetGroupname, DynArray_Resize, the script interface's ScrActor_SetInt_1308, DynArray_Resize, the script interface's ScrActor_SetFloat_d4, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, DynArray_Resize ("tag_passenger1"), the script interface's GScr_LinkToTagWithOffset, DynArray_Resize ("tag_passenger1"), Scr_StartThread_ent_str_str_u_u_TROINA, DynArray_Resize ("ev6_dismount_1", "tag_passenger1"), Scr_StartThread_ent_str_str_u_u_TROINA_690D20, DynArray_Resize ("tag_passenger2"), the script interface's GScr_LinkToTagWithOffset, DynArray_Resize ("tag_passenger2"), Scr_StartThread_ent_str_str_u_u_TROINA, DynArray_Resize ("ev6_dismount_2", "tag_passenger2"), Scr_StartThread_ent_str_str_u_u_TROINA_690D20, DynArray_Resize ("tag_passenger3"), the script interface's GScr_LinkToTagWithOffset, DynArray_Resize ("tag_passenger3"), Scr_StartThread_ent_str_str_u_u_TROINA, DynArray_Resize ("ev6_dismount_3", "tag_passenger3"), Scr_StartThread_ent_str_str_u_u_TROINA_690D20, the script interface's GScr_GetVehicleNode ("targetname", "event6_tank_path_b"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_Vehicle_SetSpeed, the script interface's GScr_GetVehicleNode ("targetname", "day_908"), the script interface's GScr_Vehicle_SetWaitNode, ScrWait_NotifyName ("reached_wait_node"), the script interface's GScr_Vehicle_SetSpeed, Scr_Wait, Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_Wait, DynArray_Resize, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, PtrVector_Assign_PROLOGUE_45C270, BroLvl_troina_AlliesFriendlyWave, Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0x3E800000, 0x42000000, 0x3DCCCCCD, 0x41F00000, 0x40400000, 0xE4453987, 0x40A00000); threads of BroScr_TankInit_2, BroScr_MagicBulletShield; in an SEH frame, its script strings released
void BroLvl_troina_Event6ChurchSherman_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006728B0 push 0xFFFFFFFF
    Push(c, 0x359C0Cu);  // 006728B2 push 0x359C0C
    c.eax = R32(c.fs_base);  // 006728B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006728BD push eax
    W32(c.fs_base, c.esp);  // 006728BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 006728C5 sub esp, 0x5C
    Push(c, c.ebx);  // 006728C8 push ebx
    Push(c, c.ebp);  // 006728C9 push ebp
    Push(c, c.esi);  // 006728CA push esi
    Push(c, c.edi);  // 006728CB push edi
    c.edi = 0u;  // 006728CC xor edi, edi
    W32(c.esp + 0x30u, c.edi);  // 006728CE mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 006728D2 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 006728D6 mov [esp+0x38], edi
    c.ebp = 0u;  // 006728DA xor ebp, ebp
    W32(c.esp + 0x74u, c.edi);  // 006728DC mov [esp+0x74], edi
    W32(c.esp + 0x24u, c.ebp);  // 006728E0 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.edi);  // 006728E4 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 006728E8 mov [esp+0x2C], edi
    c.ecx = R32(0x8CA51Cu);  // 006728EC mov ecx, [0x008CA51C]
    c.eax = R32(0x8CA504u);  // 006728F2 mov eax, [0x008CA504]
    c.edx = R32(0x8CA534u);  // 006728F7 mov edx, [0x008CA534]
    W32(c.esp + 0x4Cu, c.ecx);  // 006728FD mov [esp+0x4C], ecx
    c.ecx = R32(0x8CA528u);  // 00672901 mov ecx, [0x008CA528]
    W32(c.esp + 0x48u, c.eax);  // 00672907 mov [esp+0x48], eax
    c.eax = R32(0x8CA510u);  // 0067290B mov eax, [0x008CA510]
    W32(c.esp + 0x50u, c.edx);  // 00672910 mov [esp+0x50], edx
    c.edx = R32(0x8CA540u);  // 00672914 mov edx, [0x008CA540]
    W32(c.esp + 0x40u, c.ecx);  // 0067291A mov [esp+0x40], ecx
    c.ebx = 0x1u;  // 0067291E mov ebx, 0x01
    Push(c, 0x8145A4u);  // 00672923 push 0x8145A4
    c.ecx = c.esp + 0x20u;  // 00672928 lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 0067292C mov byte ptr [esp+0x78], bl
    W32(c.esp + 0x40u, c.eax);  // 00672930 mov [esp+0x40], eax
    W32(c.esp + 0x48u, c.edx);  // 00672934 mov [esp+0x48], edx
    CallAt(c, 0x0011EB50, 0x0067293D);  // 00672938 call 0x0011EB50
    Push(c, 0x813E78u);  // 0067293D push 0x813E78
    c.ecx = c.esp + 0x1Cu;  // 00672942 lea ecx, [esp+0x1C]
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 00672946 mov byte ptr [esp+0x78], 0x02
    CallAt(c, 0x0011EB50, 0x00672950);  // 0067294B call 0x0011EB50
    Push(c, 0x7F790Cu);  // 00672950 push 0x7F790C
    c.ecx = c.esp + 0x18u;  // 00672955 lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 00672959 mov byte ptr [esp+0x78], 0x03
    CallAt(c, 0x0011EB50, 0x00672963);  // 0067295E call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00672963 xorps xmm0, xmm0
    Push(c, c.edi);  // 00672966 push edi
    c.eax = c.esp + 0x58u;  // 00672967 lea eax, [esp+0x58]
    Push(c, c.eax);  // 0067296B push eax
    c.ecx = c.esp + 0x68u;  // 0067296C lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00672970 push ecx
    c.edx = c.esp + 0x28u;  // 00672971 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00672975 push edx
    c.eax = c.esp + 0x28u;  // 00672976 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0067297A push eax
    c.ecx = c.esp + 0x28u;  // 0067297B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0067297F push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x4u));  // 00672980 mov byte ptr [esp+0x8C], 0x04
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00672988 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0067298E movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00672994 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0067299A movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 006729A0 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 006729A6 movss [esp+0x80], xmm0
    CallAt(c, R32(0x9222FCu), 0x006729B5);  // 006729AF call [0x009222FC]
    c.edx = R32(0x921F4Cu);  // 006729B5 mov edx, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 006729BB add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 006729BE lea ecx, [esp+0x14]
    W32(c.edx + 0x8FCu, c.eax);  // 006729C2 mov [edx+0x8FC], eax
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 006729C8 mov byte ptr [esp+0x74], 0x03
    CallAt(c, 0x0011D640, 0x006729D2);  // 006729CD call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006729D2 lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 006729D6 mov byte ptr [esp+0x74], 0x02
    CallAt(c, 0x0011D640, 0x006729E0);  // 006729DB call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006729E0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 006729E4 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x006729ED);  // 006729E8 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 006729ED mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8FCu);  // 006729F2 mov ecx, [eax+0x8FC]
    Push(c, 0x186A0u);  // 006729F8 push 0x186A0
    Push(c, c.ecx);  // 006729FD push ecx
    CallAt(c, R32(0x922B94u), 0x00672A04);  // 006729FE call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00672A04 add esp, 0x08
    Push(c, 0x7F7820u);  // 00672A07 push 0x7F7820
    c.ecx = c.esp + 0x20u;  // 00672A0C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00672A15);  // 00672A10 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 00672A15 mov edx, [0x00921F4C]
    Push(c, c.eax);  // 00672A1B push eax
    Push(c, c.ecx);  // 00672A1C push ecx
    c.ecx = R32(c.edx + 0x8FCu);  // 00672A1D mov ecx, [edx+0x8FC]
    c.eax = c.esp;  // 00672A23 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00672A25 mov [esp+0x20], esp
    Push(c, 0x1673C0u);  // 00672A29 push 0x1673C0
    Push(c, c.edi);  // 00672A2E push edi
    Push(c, c.edi);  // 00672A2F push edi
    Push(c, c.edi);  // 00672A30 push edi
    Push(c, c.edi);  // 00672A31 push edi
    W8(c.esp + 0x90u, uint8_t(0x5u));  // 00672A32 mov byte ptr [esp+0x90], 0x05
    W32(c.eax, c.ecx);  // 00672A3A mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00672A41);  // 00672A3C call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00672A41 add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 00672A44 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00672A48 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x00672A51);  // 00672A4C call 0x0011D640
    Push(c, 0x814594u);  // 00672A51 push 0x814594
    c.ecx = c.esp + 0x20u;  // 00672A56 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00672A5F);  // 00672A5A call 0x0011EB50
    Push(c, c.edi);  // 00672A5F push edi
    c.edx = c.esp + 0x34u;  // 00672A60 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00672A64 push edx
    c.eax = 0x2D36ED4Eu;  // 00672A65 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00672A6A push eax
    c.eax = c.esp + 0x28u;  // 00672A6B lea eax, [esp+0x28]
    Push(c, c.eax);  // 00672A6F push eax
    W8(c.esp + 0x84u, uint8_t(0x6u));  // 00672A70 mov byte ptr [esp+0x84], 0x06
    CallAt(c, 0x0011F5D0, 0x00672A7D);  // 00672A78 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00672A7D add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 00672A80 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00672A84 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x00672A8D);  // 00672A88 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 00672A8D mov ecx, [esp+0x38]
    c.eax = 0u;  // 00672A91 xor eax, eax
    c.esi = 0u;  // 00672A93 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00672A97 setnle al
    if (c.eax == c.edi) goto loc_00672CE2;  // 00672A9C jz 0x00672CE2
loc_00672AA2:
    if (c.esi >= c.ecx) {  // 00672AA4 jb 0x00672AB7
        c.edx = c.esi + 0x4u;  // 00672AA6 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00672AA9 push edx
        c.eax = c.esi + 0x1u;  // 00672AAA lea eax, [esi+0x01]
        Push(c, c.eax);  // 00672AAD push eax
        c.ecx = c.esp + 0x38u;  // 00672AAE lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x00672AB7);  // 00672AB2 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x30u);  // 00672AB7 mov ecx, [esp+0x30]
    c.eax = c.ecx + c.esi * 4;  // 00672ABB lea eax, [ecx+esi*4]
    c.eax = R32(c.eax);  // 00672ABE mov eax, [eax]
    Push(c, c.edi);  // 00672AC0 push edi
    Push(c, c.eax);  // 00672AC1 push eax
    CallAt(c, R32(0x922520u), 0x00672AC8);  // 00672AC2 call [0x00922520]
    c.ebx = c.eax;  // 00672AC8 mov ebx, eax
    c.eax = R32(c.esp + 0x34u);  // 00672ACA mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00672ACE add esp, 0x08
    if (c.esi >= c.eax) {  // 00672AD3 jb 0x00672AEA
        c.edx = c.esi + 0x4u;  // 00672AD5 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00672AD8 push edx
        c.eax = c.esi + 0x1u;  // 00672AD9 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00672ADC push eax
        c.ecx = c.esp + 0x2Cu;  // 00672ADD lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00672AE6);  // 00672AE1 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 00672AE6 mov ebp, [esp+0x24]
    }
    Push(c, c.esi);  // 00672AEA push esi
    c.edi = c.ebp + c.esi * 4;  // 00672AEB lea edi, [ebp+esi*4]
    c.ecx = c.esp + 0x1Cu;  // 00672AEF lea ecx, [esp+0x1C]
    c.eax = c.edi;  // 00672AF3 mov eax, edi
    Push(c, 0x814584u);  // 00672AF5 push 0x814584
    Push(c, c.ecx);  // 00672AFA push ecx
    W32(c.eax, c.ebx);  // 00672AFB mov [eax], ebx
    CallAt(c, 0x0011A7D0, 0x00672B02);  // 00672AFD call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 00672B02 add esp, 0x0C
    c.ebx = c.eax;  // 00672B05 mov ebx, eax
    ua = c.esi; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x74u, uint8_t(0x7u));  // 00672B0B mov byte ptr [esp+0x74], 0x07
    if (ua >= ub) {  // 00672B10 jb 0x00672B2B
        c.edx = c.esi + 0x4u;  // 00672B12 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00672B15 push edx
        c.eax = c.esi + 0x1u;  // 00672B16 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00672B19 push eax
        c.ecx = c.esp + 0x2Cu;  // 00672B1A lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00672B23);  // 00672B1E call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 00672B23 mov ebp, [esp+0x24]
        c.edi = c.ebp + c.esi * 4;  // 00672B27 lea edi, [ebp+esi*4]
    }
    Push(c, c.ecx);  // 00672B2B push ecx
    c.ecx = c.esp;  // 00672B2C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00672B2E mov [esp+0x18], esp
    Push(c, c.ebx);  // 00672B32 push ebx
    CallAt(c, 0x0011D5E0, 0x00672B38);  // 00672B33 call 0x0011D5E0
    c.ecx = R32(c.edi);  // 00672B38 mov ecx, [edi]
    Push(c, c.ecx);  // 00672B3A push ecx
    CallAt(c, R32(0x922B54u), 0x00672B41);  // 00672B3B call [0x00922B54]
    c.ebx = 0x1u;  // 00672B41 mov ebx, 0x01
    c.esp = c.esp + 0x8u;  // 00672B46 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00672B49 lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00672B4D mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x00672B56);  // 00672B51 call 0x0011D640
    Push(c, 0x81456Cu);  // 00672B56 push 0x81456C
    c.ecx = c.esp + 0x20u;  // 00672B5B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00672B64);  // 00672B5F call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x74u, uint8_t(0x8u));  // 00672B68 mov byte ptr [esp+0x74], 0x08
    if (ua >= ub) {  // 00672B6D jb 0x00672B88
        c.edx = c.esi + 0x4u;  // 00672B6F lea edx, [esi+0x04]
        Push(c, c.edx);  // 00672B72 push edx
        c.eax = c.esi + 0x1u;  // 00672B73 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00672B76 push eax
        c.ecx = c.esp + 0x2Cu;  // 00672B77 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00672B80);  // 00672B7B call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 00672B80 mov ebp, [esp+0x24]
        c.edi = c.ebp + c.esi * 4;  // 00672B84 lea edi, [ebp+esi*4]
    }
    Push(c, c.ecx);  // 00672B88 push ecx
    c.edx = c.esp + 0x20u;  // 00672B89 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 00672B8D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00672B8F mov [esp+0x18], esp
    Push(c, c.edx);  // 00672B93 push edx
    CallAt(c, 0x0011D5E0, 0x00672B99);  // 00672B94 call 0x0011D5E0
    c.eax = c.edi;  // 00672B99 mov eax, edi
    c.eax = R32(c.eax);  // 00672B9B mov eax, [eax]
    Push(c, c.eax);  // 00672B9D push eax
    CallAt(c, R32(0x922C1Cu), 0x00672BA4);  // 00672B9E call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00672BA4 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00672BA7 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00672BAB mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x00672BB4);  // 00672BAF call 0x0011D640
    if (c.esi >= R32(c.esp + 0x2Cu)) {  // 00672BB8 jb 0x00672BD3
        c.ecx = c.esi + 0x4u;  // 00672BBA lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00672BBD push ecx
        c.edx = c.esi + 0x1u;  // 00672BBE lea edx, [esi+0x01]
        Push(c, c.edx);  // 00672BC1 push edx
        c.ecx = c.esp + 0x2Cu;  // 00672BC2 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00672BCB);  // 00672BC6 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 00672BCB mov ebp, [esp+0x24]
        c.edi = c.ebp + c.esi * 4;  // 00672BCF lea edi, [ebp+esi*4]
    }
    c.eax = R32(c.edi);  // 00672BD3 mov eax, [edi]
    Push(c, 0x0u);  // 00672BD5 push 0x00
    Push(c, c.eax);  // 00672BD7 push eax
    CallAt(c, R32(0x922D24u), 0x00672BDE);  // 00672BD8 call [0x00922D24]
    c.eax = R32(c.esp + 0x34u);  // 00672BDE mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00672BE2 add esp, 0x08
    if (c.esi >= c.eax) {  // 00672BE7 jb 0x00672C02
        c.ecx = c.esi + 0x4u;  // 00672BE9 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00672BEC push ecx
        c.edx = c.esi + 0x1u;  // 00672BED lea edx, [esi+0x01]
        Push(c, c.edx);  // 00672BF0 push edx
        c.ecx = c.esp + 0x2Cu;  // 00672BF1 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00672BFA);  // 00672BF5 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 00672BFA mov ebp, [esp+0x24]
        c.edi = c.ebp + c.esi * 4;  // 00672BFE lea edi, [ebp+esi*4]
    }
    c.eax = R32(c.edi);  // 00672C02 mov eax, [edi]
    Push(c, 0x3E800000u);  // 00672C04 push 0x3E800000
    Push(c, c.eax);  // 00672C09 push eax
    CallAt(c, R32(0x922C5Cu), 0x00672C10);  // 00672C0A call [0x00922C5C]
    c.eax = R32(c.esp + 0x34u);  // 00672C10 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00672C14 add esp, 0x08
    if (c.esi >= c.eax) {  // 00672C19 jb 0x00672C34
        c.ecx = c.esi + 0x4u;  // 00672C1B lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00672C1E push ecx
        c.edx = c.esi + 0x1u;  // 00672C1F lea edx, [esi+0x01]
        Push(c, c.edx);  // 00672C22 push edx
        c.ecx = c.esp + 0x2Cu;  // 00672C23 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00672C2C);  // 00672C27 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 00672C2C mov ebp, [esp+0x24]
        c.edi = c.ebp + c.esi * 4;  // 00672C30 lea edi, [ebp+esi*4]
    }
    c.eax = R32(c.edi);  // 00672C34 mov eax, [edi]
    Push(c, 0x42000000u);  // 00672C36 push 0x42000000
    Push(c, c.eax);  // 00672C3B push eax
    CallAt(c, R32(0x922DF4u), 0x00672C42);  // 00672C3C call [0x00922DF4]
    c.eax = R32(c.esp + 0x34u);  // 00672C42 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00672C46 add esp, 0x08
    if (c.esi >= c.eax) {  // 00672C4B jb 0x00672C66
        c.ecx = c.esi + 0x4u;  // 00672C4D lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00672C50 push ecx
        c.edx = c.esi + 0x1u;  // 00672C51 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00672C54 push edx
        c.ecx = c.esp + 0x2Cu;  // 00672C55 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00672C5E);  // 00672C59 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 00672C5E mov ebp, [esp+0x24]
        c.edi = c.ebp + c.esi * 4;  // 00672C62 lea edi, [ebp+esi*4]
    }
    c.edi = R32(c.edi);  // 00672C66 mov edi, [edi]
    Push(c, 0x1Cu);  // 00672C68 push 0x1C
    CallAt(c, R32(0x922928u), 0x00672C70);  // 00672C6A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00672C70 add esp, 0x04
    if (c.eax != 0) {  // 00672C75 jz 0x00672CAD
        W32(c.eax, 0x7F49F8u);  // 00672C77 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 00672C7D mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.edi);  // 00672C84 mov [eax+0x08], edi
        c.ecx = R32(0x922EBCu);  // 00672C87 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 00672C8D mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 00672C90 mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 00672C96 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 00672C99 mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 00672C9F mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 00672CA2 mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 00672CA8 mov [eax+0x18], edx
        goto loc_00672CAF;  // 00672CAB jmp 0x00672CAF
    }
    c.eax = 0u;  // 00672CAD xor eax, eax
loc_00672CAF:
    Push(c, 0x0u);  // 00672CAF push 0x00
    Push(c, c.eax);  // 00672CB1 push eax
    Push(c, c.edi);  // 00672CB2 push edi
    Push(c, 0x0u);  // 00672CB3 push 0x00
    Push(c, 0x0u);  // 00672CB5 push 0x00
    Push(c, 0x0u);  // 00672CB7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00672CBF);  // 00672CB9 call [0x0092216C]
    Push(c, 0x3DCCCCCDu);  // 00672CBF push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00672CC9);  // 00672CC4 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x54u);  // 00672CC9 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x1Cu;  // 00672CCD add esp, 0x1C
    c.esi = c.esi + 1u;  // 00672CD0 inc esi
    c.eax = 0u;  // 00672CD1 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00672CD5 setl al
    c.edi = 0u;  // 00672CD8 xor edi, edi
    if (c.eax != 0) goto loc_00672AA2;  // 00672CDC jnz 0x00672AA2
loc_00672CE2:
    Push(c, 0x7FC0BCu);  // 00672CE2 push 0x7FC0BC
    c.ecx = c.esp + 0x20u;  // 00672CE7 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00672CF0);  // 00672CEB call 0x0011EB50
    c.esi = c.eax;  // 00672CF0 mov esi, eax
    c.xmm[0] = X86Xmm{};  // 00672CF2 xorps xmm0, xmm0
    ua = R32(c.esp + 0x2Cu); ub = c.edi;
    W8(c.esp + 0x74u, uint8_t(0x9u));  // 00672CF9 mov byte ptr [esp+0x74], 0x09
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00672CFE movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00672D04 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00672D0A movss [esp+0x68], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00672D10 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00672D16 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00672D1C movss [esp+0x5C], xmm0
    if (ua <= ub) {  // 00672D22 jnbe 0x00672D34
        Push(c, 0x4u);  // 00672D24 push 0x04
        Push(c, c.ebx);  // 00672D26 push ebx
        c.ecx = c.esp + 0x2Cu;  // 00672D27 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00672D30);  // 00672D2B call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 00672D30 mov ebp, [esp+0x24]
    }
    c.eax = R32(0x921F4Cu);  // 00672D34 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8FCu);  // 00672D39 mov eax, [eax+0x8FC]
    c.ecx = R32(c.ebp);  // 00672D3F mov ecx, [ebp]
    Push(c, c.edi);  // 00672D42 push edi
    c.edx = c.esp + 0x64u;  // 00672D43 lea edx, [esp+0x64]
    Push(c, c.edx);  // 00672D47 push edx
    c.edx = c.esp + 0x5Cu;  // 00672D48 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00672D4C push edx
    Push(c, c.esi);  // 00672D4D push esi
    Push(c, c.eax);  // 00672D4E push eax
    Push(c, c.ecx);  // 00672D4F push ecx
    CallAt(c, R32(0x9224F4u), 0x00672D56);  // 00672D50 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00672D56 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00672D59 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00672D5D mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x00672D66);  // 00672D61 call 0x0011D640
    Push(c, 0x7FC0BCu);  // 00672D66 push 0x7FC0BC
    c.ecx = c.esp + 0x20u;  // 00672D6B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00672D74);  // 00672D6F call 0x0011EB50
    c.esi = c.eax;  // 00672D74 mov esi, eax
    ua = R32(c.esp + 0x2Cu); ub = c.edi;
    W8(c.esp + 0x74u, uint8_t(0xAu));  // 00672D7A mov byte ptr [esp+0x74], 0x0A
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 00672D7F mov byte ptr [esp+0x13], 0x00
    if (ua <= ub) {  // 00672D84 jnbe 0x00672D96
        Push(c, 0x4u);  // 00672D86 push 0x04
        Push(c, c.ebx);  // 00672D88 push ebx
        c.ecx = c.esp + 0x2Cu;  // 00672D89 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00672D92);  // 00672D8D call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 00672D92 mov ebp, [esp+0x24]
    }
    c.edx = R32(0x921F4Cu);  // 00672D96 mov edx, [0x00921F4C]
    c.eax = c.esp + 0x13u;  // 00672D9C lea eax, [esp+0x13]
    Push(c, c.eax);  // 00672DA0 push eax
    c.ecx = c.esp + 0x40u;  // 00672DA1 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00672DA5 push ecx
    Push(c, c.esi);  // 00672DA6 push esi
    Push(c, c.ebp);  // 00672DA7 push ebp
    Push(c, c.ecx);  // 00672DA8 push ecx
    c.ecx = R32(c.edx + 0x8FCu);  // 00672DA9 mov ecx, [edx+0x8FC]
    c.eax = c.esp;  // 00672DAF mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00672DB1 mov [esp+0x2C], esp
    Push(c, 0x668910u);  // 00672DB5 push 0x668910
    Push(c, c.edi);  // 00672DBA push edi
    Push(c, c.edi);  // 00672DBB push edi
    Push(c, c.edi);  // 00672DBC push edi
    Push(c, c.edi);  // 00672DBD push edi
    W32(c.eax, c.ecx);  // 00672DBE mov [eax], ecx
    CallAt(c, 0x00690C90, 0x00672DC5);  // 00672DC0 call 0x00690C90
    c.esp = c.esp + 0x28u;  // 00672DC5 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 00672DC8 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00672DCC mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x00672DD5);  // 00672DD0 call 0x0011D640
    Push(c, 0x81455Cu);  // 00672DD5 push 0x81455C
    c.ecx = c.esp + 0x1Cu;  // 00672DDA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00672DE3);  // 00672DDE call 0x0011EB50
    c.esi = c.eax;  // 00672DE3 mov esi, eax
    Push(c, 0x7FC0BCu);  // 00672DE5 push 0x7FC0BC
    c.ecx = c.esp + 0x20u;  // 00672DEA lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0xBu));  // 00672DEE mov byte ptr [esp+0x78], 0x0B
    CallAt(c, 0x0011EB50, 0x00672DF8);  // 00672DF3 call 0x0011EB50
    c.edi = c.eax;  // 00672DF8 mov edi, eax
    c.eax = R32(c.esp + 0x2Cu);  // 00672DFA mov eax, [esp+0x2C]
    ua = c.eax;
    W8(c.esp + 0x74u, uint8_t(0xCu));  // 00672E00 mov byte ptr [esp+0x74], 0x0C
    if (int32_t(ua) == 0) {  // 00672E05 jnbe 0x00672E17
        Push(c, 0x4u);  // 00672E07 push 0x04
        Push(c, c.ebx);  // 00672E09 push ebx
        c.ecx = c.esp + 0x2Cu;  // 00672E0A lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00672E13);  // 00672E0E call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 00672E13 mov ebp, [esp+0x24]
    }
    Push(c, c.esi);  // 00672E17 push esi
    c.edx = c.esp + 0x4Cu;  // 00672E18 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00672E1C push edx
    Push(c, c.edi);  // 00672E1D push edi
    Push(c, c.ebp);  // 00672E1E push ebp
    Push(c, c.ecx);  // 00672E1F push ecx
    c.ecx = R32(0x921F4Cu);  // 00672E20 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8FCu);  // 00672E26 mov edx, [ecx+0x8FC]
    c.eax = c.esp;  // 00672E2C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00672E2E mov [esp+0x28], esp
    Push(c, 0x66D6A0u);  // 00672E32 push 0x66D6A0
    Push(c, 0x0u);  // 00672E37 push 0x00
    Push(c, 0x0u);  // 00672E39 push 0x00
    Push(c, 0x0u);  // 00672E3B push 0x00
    Push(c, 0x0u);  // 00672E3D push 0x00
    W32(c.eax, c.edx);  // 00672E3F mov [eax], edx
    CallAt(c, 0x00690D20, 0x00672E46);  // 00672E41 call 0x00690D20
    c.esp = c.esp + 0x28u;  // 00672E46 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 00672E49 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0xBu));  // 00672E4D mov byte ptr [esp+0x74], 0x0B
    CallAt(c, 0x0011D640, 0x00672E57);  // 00672E52 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00672E57 lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00672E5B mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x00672E64);  // 00672E5F call 0x0011D640
    Push(c, 0x7F5C08u);  // 00672E64 push 0x7F5C08
    c.ecx = c.esp + 0x20u;  // 00672E69 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00672E72);  // 00672E6D call 0x0011EB50
    c.edi = c.eax;  // 00672E72 mov edi, eax
    c.xmm[0] = X86Xmm{};  // 00672E74 xorps xmm0, xmm0
    ua = R32(c.esp + 0x2Cu); ub = c.ebx;
    W8(c.esp + 0x74u, uint8_t(0xDu));  // 00672E7B mov byte ptr [esp+0x74], 0x0D
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00672E80 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00672E86 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00672E8C movss [esp+0x68], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00672E92 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00672E98 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00672E9E movss [esp+0x5C], xmm0
    if (ua <= ub) {  // 00672EA4 jnbe 0x00672EB7
        Push(c, 0x5u);  // 00672EA6 push 0x05
        Push(c, 0x2u);  // 00672EA8 push 0x02
        c.ecx = c.esp + 0x2Cu;  // 00672EAA lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00672EB3);  // 00672EAE call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 00672EB3 mov ebp, [esp+0x24]
    }
    c.eax = R32(0x921F4Cu);  // 00672EB7 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8FCu);  // 00672EBC mov eax, [eax+0x8FC]
    c.ecx = R32(c.ebp + 0x4u);  // 00672EC2 mov ecx, [ebp+0x04]
    Push(c, 0x0u);  // 00672EC5 push 0x00
    c.edx = c.esp + 0x64u;  // 00672EC7 lea edx, [esp+0x64]
    Push(c, c.edx);  // 00672ECB push edx
    c.edx = c.esp + 0x5Cu;  // 00672ECC lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00672ED0 push edx
    Push(c, c.edi);  // 00672ED1 push edi
    c.esi = c.ebp + 0x4u;  // 00672ED2 lea esi, [ebp+0x04]
    Push(c, c.eax);  // 00672ED5 push eax
    Push(c, c.ecx);  // 00672ED6 push ecx
    CallAt(c, R32(0x9224F4u), 0x00672EDD);  // 00672ED7 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00672EDD add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00672EE0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00672EE4 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x00672EED);  // 00672EE8 call 0x0011D640
    Push(c, 0x7F5C08u);  // 00672EED push 0x7F5C08
    c.ecx = c.esp + 0x20u;  // 00672EF2 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00672EFB);  // 00672EF6 call 0x0011EB50
    c.edi = c.eax;  // 00672EFB mov edi, eax
    ua = R32(c.esp + 0x2Cu); ub = c.ebx;
    W8(c.esp + 0x74u, uint8_t(0xEu));  // 00672F01 mov byte ptr [esp+0x74], 0x0E
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 00672F06 mov byte ptr [esp+0x13], 0x00
    if (ua <= ub) {  // 00672F0B jnbe 0x00672F21
        Push(c, 0x5u);  // 00672F0D push 0x05
        Push(c, 0x2u);  // 00672F0F push 0x02
        c.ecx = c.esp + 0x2Cu;  // 00672F11 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00672F1A);  // 00672F15 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 00672F1A mov ebp, [esp+0x24]
        c.esi = c.ebp + 0x4u;  // 00672F1E lea esi, [ebp+0x04]
    }
    c.edx = R32(0x921F4Cu);  // 00672F21 mov edx, [0x00921F4C]
    c.eax = c.esp + 0x13u;  // 00672F27 lea eax, [esp+0x13]
    Push(c, c.eax);  // 00672F2B push eax
    c.ecx = c.esp + 0x44u;  // 00672F2C lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00672F30 push ecx
    Push(c, c.edi);  // 00672F31 push edi
    Push(c, c.esi);  // 00672F32 push esi
    Push(c, c.ecx);  // 00672F33 push ecx
    c.ecx = R32(c.edx + 0x8FCu);  // 00672F34 mov ecx, [edx+0x8FC]
    c.eax = c.esp;  // 00672F3A mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00672F3C mov [esp+0x2C], esp
    Push(c, 0x668910u);  // 00672F40 push 0x668910
    Push(c, 0x0u);  // 00672F45 push 0x00
    Push(c, 0x0u);  // 00672F47 push 0x00
    Push(c, 0x0u);  // 00672F49 push 0x00
    Push(c, 0x0u);  // 00672F4B push 0x00
    W32(c.eax, c.ecx);  // 00672F4D mov [eax], ecx
    CallAt(c, 0x00690C90, 0x00672F54);  // 00672F4F call 0x00690C90
    c.esp = c.esp + 0x28u;  // 00672F54 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 00672F57 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00672F5B mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x00672F64);  // 00672F5F call 0x0011D640
    Push(c, 0x81454Cu);  // 00672F64 push 0x81454C
    c.ecx = c.esp + 0x18u;  // 00672F69 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00672F72);  // 00672F6D call 0x0011EB50
    c.edi = c.eax;  // 00672F72 mov edi, eax
    Push(c, 0x7F5C08u);  // 00672F74 push 0x7F5C08
    c.ecx = c.esp + 0x1Cu;  // 00672F79 lea ecx, [esp+0x1C]
    W8(c.esp + 0x78u, uint8_t(0xFu));  // 00672F7D mov byte ptr [esp+0x78], 0x0F
    CallAt(c, 0x0011EB50, 0x00672F87);  // 00672F82 call 0x0011EB50
    W32(c.esp + 0x1Cu, c.eax);  // 00672F87 mov [esp+0x1C], eax
    ua = R32(c.esp + 0x2Cu); ub = c.ebx;
    W8(c.esp + 0x74u, uint8_t(0x10u));  // 00672F8F mov byte ptr [esp+0x74], 0x10
    if (ua <= ub) {  // 00672F94 jnbe 0x00672FAA
        Push(c, 0x5u);  // 00672F96 push 0x05
        Push(c, 0x2u);  // 00672F98 push 0x02
        c.ecx = c.esp + 0x2Cu;  // 00672F9A lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00672FA3);  // 00672F9E call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 00672FA3 mov ebp, [esp+0x24]
        c.esi = c.ebp + 0x4u;  // 00672FA7 lea esi, [ebp+0x04]
    }
    c.eax = R32(c.esp + 0x1Cu);  // 00672FAA mov eax, [esp+0x1C]
    Push(c, c.edi);  // 00672FAE push edi
    c.edx = c.esp + 0x50u;  // 00672FAF lea edx, [esp+0x50]
    Push(c, c.edx);  // 00672FB3 push edx
    Push(c, c.eax);  // 00672FB4 push eax
    Push(c, c.esi);  // 00672FB5 push esi
    Push(c, c.ecx);  // 00672FB6 push ecx
    c.ecx = R32(0x921F4Cu);  // 00672FB7 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8FCu);  // 00672FBD mov edx, [ecx+0x8FC]
    c.eax = c.esp;  // 00672FC3 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00672FC5 mov [esp+0x30], esp
    Push(c, 0x66D6A0u);  // 00672FC9 push 0x66D6A0
    Push(c, 0x0u);  // 00672FCE push 0x00
    Push(c, 0x0u);  // 00672FD0 push 0x00
    Push(c, 0x0u);  // 00672FD2 push 0x00
    Push(c, 0x0u);  // 00672FD4 push 0x00
    W32(c.eax, c.edx);  // 00672FD6 mov [eax], edx
    CallAt(c, 0x00690D20, 0x00672FDD);  // 00672FD8 call 0x00690D20
    c.esp = c.esp + 0x28u;  // 00672FDD add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 00672FE0 lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0xFu));  // 00672FE4 mov byte ptr [esp+0x74], 0x0F
    CallAt(c, 0x0011D640, 0x00672FEE);  // 00672FE9 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00672FEE lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00672FF2 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x00672FFB);  // 00672FF6 call 0x0011D640
    Push(c, 0x7FC094u);  // 00672FFB push 0x7FC094
    c.ecx = c.esp + 0x20u;  // 00673000 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00673009);  // 00673004 call 0x0011EB50
    c.esi = c.eax;  // 00673009 mov esi, eax
    c.xmm[0] = X86Xmm{};  // 0067300B xorps xmm0, xmm0
    ua = R32(c.esp + 0x2Cu); ub = 0x2u;
    W8(c.esp + 0x74u, uint8_t(0x11u));  // 00673013 mov byte ptr [esp+0x74], 0x11
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00673018 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0067301E movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00673024 movss [esp+0x68], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0067302A movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00673030 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00673036 movss [esp+0x5C], xmm0
    if (ua <= ub) {  // 0067303C jnbe 0x0067304F
        Push(c, 0x6u);  // 0067303E push 0x06
        Push(c, 0x3u);  // 00673040 push 0x03
        c.ecx = c.esp + 0x2Cu;  // 00673042 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0067304B);  // 00673046 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 0067304B mov ebp, [esp+0x24]
    }
    c.eax = R32(0x921F4Cu);  // 0067304F mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8FCu);  // 00673054 mov eax, [eax+0x8FC]
    Push(c, 0x0u);  // 0067305A push 0x00
    c.edx = c.esp + 0x64u;  // 0067305C lea edx, [esp+0x64]
    Push(c, c.edx);  // 00673060 push edx
    c.edx = c.esp + 0x5Cu;  // 00673061 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00673065 push edx
    c.ecx = c.ebp + 0x8u;  // 00673066 lea ecx, [ebp+0x08]
    c.ecx = R32(c.ecx);  // 00673069 mov ecx, [ecx]
    Push(c, c.esi);  // 0067306B push esi
    Push(c, c.eax);  // 0067306C push eax
    Push(c, c.ecx);  // 0067306D push ecx
    CallAt(c, R32(0x9224F4u), 0x00673074);  // 0067306E call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00673074 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00673077 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067307B mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x00673084);  // 0067307F call 0x0011D640
    Push(c, 0x7FC094u);  // 00673084 push 0x7FC094
    c.ecx = c.esp + 0x20u;  // 00673089 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00673092);  // 0067308D call 0x0011EB50
    c.esi = c.eax;  // 00673092 mov esi, eax
    ua = R32(c.esp + 0x2Cu); ub = 0x2u;
    W8(c.esp + 0x74u, uint8_t(0x12u));  // 00673099 mov byte ptr [esp+0x74], 0x12
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 0067309E mov byte ptr [esp+0x13], 0x00
    if (ua <= ub) {  // 006730A3 jnbe 0x006730B6
        Push(c, 0x6u);  // 006730A5 push 0x06
        Push(c, 0x3u);  // 006730A7 push 0x03
        c.ecx = c.esp + 0x2Cu;  // 006730A9 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006730B2);  // 006730AD call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006730B2 mov ebp, [esp+0x24]
    }
    c.ecx = c.esp + 0x13u;  // 006730B6 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 006730BA push ecx
    c.edx = c.esp + 0x48u;  // 006730BB lea edx, [esp+0x48]
    Push(c, c.edx);  // 006730BF push edx
    Push(c, c.esi);  // 006730C0 push esi
    c.eax = c.ebp + 0x8u;  // 006730C1 lea eax, [ebp+0x08]
    Push(c, c.eax);  // 006730C4 push eax
    Push(c, c.ecx);  // 006730C5 push ecx
    c.ecx = R32(0x921F4Cu);  // 006730C6 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8FCu);  // 006730CC mov edx, [ecx+0x8FC]
    c.eax = c.esp;  // 006730D2 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006730D4 mov [esp+0x2C], esp
    Push(c, 0x668910u);  // 006730D8 push 0x668910
    Push(c, 0x0u);  // 006730DD push 0x00
    Push(c, 0x0u);  // 006730DF push 0x00
    Push(c, 0x0u);  // 006730E1 push 0x00
    Push(c, 0x0u);  // 006730E3 push 0x00
    W32(c.eax, c.edx);  // 006730E5 mov [eax], edx
    CallAt(c, 0x00690C90, 0x006730EC);  // 006730E7 call 0x00690C90
    c.esp = c.esp + 0x28u;  // 006730EC add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 006730EF lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 006730F3 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x006730FC);  // 006730F7 call 0x0011D640
    Push(c, 0x81453Cu);  // 006730FC push 0x81453C
    c.ecx = c.esp + 0x1Cu;  // 00673101 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0067310A);  // 00673105 call 0x0011EB50
    c.esi = c.eax;  // 0067310A mov esi, eax
    Push(c, 0x7FC094u);  // 0067310C push 0x7FC094
    c.ecx = c.esp + 0x20u;  // 00673111 lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0x13u));  // 00673115 mov byte ptr [esp+0x78], 0x13
    CallAt(c, 0x0011EB50, 0x0067311F);  // 0067311A call 0x0011EB50
    c.edi = c.eax;  // 0067311F mov edi, eax
    ua = R32(c.esp + 0x2Cu); ub = 0x2u;
    W8(c.esp + 0x74u, uint8_t(0x14u));  // 00673126 mov byte ptr [esp+0x74], 0x14
    if (ua <= ub) {  // 0067312B jnbe 0x0067313E
        Push(c, 0x6u);  // 0067312D push 0x06
        Push(c, 0x3u);  // 0067312F push 0x03
        c.ecx = c.esp + 0x2Cu;  // 00673131 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0067313A);  // 00673135 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 0067313A mov ebp, [esp+0x24]
    }
    c.edx = R32(0x921F4Cu);  // 0067313E mov edx, [0x00921F4C]
    Push(c, c.esi);  // 00673144 push esi
    c.ecx = c.esp + 0x54u;  // 00673145 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00673149 push ecx
    Push(c, c.edi);  // 0067314A push edi
    c.eax = c.ebp + 0x8u;  // 0067314B lea eax, [ebp+0x08]
    Push(c, c.eax);  // 0067314E push eax
    Push(c, c.ecx);  // 0067314F push ecx
    c.ecx = R32(c.edx + 0x8FCu);  // 00673150 mov ecx, [edx+0x8FC]
    c.eax = c.esp;  // 00673156 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00673158 mov [esp+0x28], esp
    Push(c, 0x66D6A0u);  // 0067315C push 0x66D6A0
    c.edi = 0u;  // 00673161 xor edi, edi
    Push(c, c.edi);  // 00673163 push edi
    Push(c, c.edi);  // 00673164 push edi
    Push(c, c.edi);  // 00673165 push edi
    Push(c, c.edi);  // 00673166 push edi
    W32(c.eax, c.ecx);  // 00673167 mov [eax], ecx
    CallAt(c, 0x00690D20, 0x0067316E);  // 00673169 call 0x00690D20
    c.esp = c.esp + 0x28u;  // 0067316E add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 00673171 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x13u));  // 00673175 mov byte ptr [esp+0x74], 0x13
    CallAt(c, 0x0011D640, 0x0067317F);  // 0067317A call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0067317F lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00673183 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x0067318C);  // 00673187 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0067318C push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00673191 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0067319A);  // 00673195 call 0x0011EB50
    Push(c, 0x814528u);  // 0067319A push 0x814528
    c.ecx = c.esp + 0x20u;  // 0067319F lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0x15u));  // 006731A3 mov byte ptr [esp+0x78], 0x15
    CallAt(c, 0x0011EB50, 0x006731AD);  // 006731A8 call 0x0011EB50
    Push(c, c.edi);  // 006731AD push edi
    Push(c, c.edi);  // 006731AE push edi
    c.edx = c.esp + 0x20u;  // 006731AF lea edx, [esp+0x20]
    Push(c, c.edx);  // 006731B3 push edx
    c.eax = c.esp + 0x28u;  // 006731B4 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006731B8 push eax
    W8(c.esp + 0x84u, uint8_t(0x16u));  // 006731B9 mov byte ptr [esp+0x84], 0x16
    CallAt(c, R32(0x9221D0u), 0x006731C7);  // 006731C1 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006731C7 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 006731CA lea ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.eax);  // 006731CE mov [esp+0x20], eax
    W8(c.esp + 0x74u, uint8_t(0x15u));  // 006731D2 mov byte ptr [esp+0x74], 0x15
    CallAt(c, 0x0011D640, 0x006731DC);  // 006731D7 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006731DC lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 006731E0 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x006731E9);  // 006731E4 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 006731E9 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8FCu);  // 006731EF mov eax, [ecx+0x8FC]
    c.edx = c.esp + 0x20u;  // 006731F5 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006731F9 push edx
    Push(c, c.eax);  // 006731FA push eax
    CallAt(c, R32(0x92287Cu), 0x00673201);  // 006731FB call [0x0092287C]
    c.eax = R32(0x921F4Cu);  // 00673201 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8FCu);  // 00673206 mov eax, [eax+0x8FC]
    Push(c, c.eax);  // 0067320C push eax
    CallAt(c, R32(0x922880u), 0x00673213);  // 0067320D call [0x00922880]
    c.ecx = R32(0x921F4Cu);  // 00673213 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8FCu);  // 00673219 mov eax, [ecx+0x8FC]
    Push(c, 0x41F00000u);  // 0067321F push 0x41F00000
    Push(c, 0x40400000u);  // 00673224 push 0x40400000
    Push(c, c.eax);  // 00673229 push eax
    CallAt(c, R32(0x922890u), 0x00673230);  // 0067322A call [0x00922890]
    c.esp = c.esp + 0x18u;  // 00673230 add esp, 0x18
    Push(c, 0x82DDA8u);  // 00673233 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00673238 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00673241);  // 0067323C call 0x0011EB50
    Push(c, 0x813E88u);  // 00673241 push 0x813E88
    c.ecx = c.esp + 0x20u;  // 00673246 lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0x17u));  // 0067324A mov byte ptr [esp+0x78], 0x17
    CallAt(c, 0x0011EB50, 0x00673254);  // 0067324F call 0x0011EB50
    Push(c, c.edi);  // 00673254 push edi
    W8(c.esp + 0x78u, uint8_t(0x18u));  // 00673255 mov byte ptr [esp+0x78], 0x18
    Push(c, c.edi);  // 0067325A push edi
    c.edx = c.esp + 0x20u;  // 0067325B lea edx, [esp+0x20]
    Push(c, c.edx);  // 0067325F push edx
    c.eax = c.esp + 0x28u;  // 00673260 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00673264 push eax
    CallAt(c, R32(0x9221D0u), 0x0067326B);  // 00673265 call [0x009221D0]
    c.ecx = R32(0x921F4Cu);  // 0067326B mov ecx, [0x00921F4C]
    c.edx = c.esp + 0x24u;  // 00673271 lea edx, [esp+0x24]
    W32(c.esp + 0x24u, c.eax);  // 00673275 mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0x8FCu);  // 00673279 mov eax, [ecx+0x8FC]
    Push(c, c.edx);  // 0067327F push edx
    Push(c, c.eax);  // 00673280 push eax
    CallAt(c, R32(0x922888u), 0x00673287);  // 00673281 call [0x00922888]
    c.esp = c.esp + 0x18u;  // 00673287 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 0067328A lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x17u));  // 0067328E mov byte ptr [esp+0x74], 0x17
    CallAt(c, 0x0011D640, 0x00673298);  // 00673293 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00673298 lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0067329C mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x006732A5);  // 006732A0 call 0x0011D640
    Push(c, 0x83ABE8u);  // 006732A5 push 0x83ABE8
    Push(c, c.ecx);  // 006732AA push ecx
    c.ecx = R32(0x921F4Cu);  // 006732AB mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8FCu);  // 006732B1 mov edx, [ecx+0x8FC]
    c.eax = c.esp;  // 006732B7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006732B9 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 006732BD mov [eax], edx
    CallAt(c, 0x0011E750, 0x006732C4);  // 006732BF call 0x0011E750
    c.eax = R32(0x921F4Cu);  // 006732C4 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8FCu);  // 006732C9 mov eax, [eax+0x8FC]
    Push(c, 0x41F00000u);  // 006732CF push 0x41F00000
    Push(c, c.edi);  // 006732D4 push edi
    Push(c, c.eax);  // 006732D5 push eax
    CallAt(c, R32(0x922890u), 0x006732DC);  // 006732D6 call [0x00922890]
    Push(c, 0x3DCCCCCDu);  // 006732DC push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006732E6);  // 006732E1 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 006732E6 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x927u)));  // 006732EB mov cl, byte ptr [eax+0x927]
    c.esp = c.esp + 0x18u;  // 006732F1 add esp, 0x18
    if ((c.ecx & 0xFF) == 0) {  // 006732F6 jnz 0x00673317
        c.edx = R32(c.eax + 0x4u);  // 006732F8 mov edx, [eax+0x04]
        c.ecx = 0xD1D040B7u;  // 006732FB mov ecx, 0xD1D040B7
        Push(c, c.ecx);  // 00673300 push ecx
        Push(c, c.ecx);  // 00673301 push ecx
        c.ecx = c.esp;  // 00673302 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 00673304 mov [esp+0x24], esp
        W32(c.ecx, c.edx);  // 00673308 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0067330F);  // 0067330A call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0067330F mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 00673314 add esp, 0x08
    }
    if (c.eax != c.edi) {  // 00673319 jz 0x00673320
        c.eax = c.eax + 0x4u;  // 0067331B add eax, 0x04
        goto loc_00673322;  // 0067331E jmp 0x00673322
    }
    c.eax = 0u;  // 00673320 xor eax, eax
loc_00673322:
    c.eax = R32(c.eax);  // 00673322 mov eax, [eax]
    Push(c, 0xE4453987u);  // 00673324 push 0xE4453987
    Push(c, c.eax);  // 00673329 push eax
    CallAt(c, R32(0x9221A4u), 0x00673330);  // 0067332A call [0x009221A4]
    Push(c, 0x40A00000u);  // 00673330 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0067333A);  // 00673335 call 0x0011E4F0
    c.edx = R32(c.esp + 0x44u);  // 0067333A mov edx, [esp+0x44]
    c.eax = 0u;  // 0067333E xor eax, eax
    c.esp = c.esp + 0xCu;  // 00673340 add esp, 0x0C
    c.esi = 0u;  // 00673343 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.edi)) ? 1u : 0u);  // 00673347 setnle al
    if (c.eax == c.edi) goto loc_0067339B;  // 0067334C jz 0x0067339B
    c.edi = c.edi;  // 0067334E mov edi, edi
loc_00673350:
    if (c.esi >= R32(c.esp + 0x2Cu)) {  // 00673354 jb 0x0067336B
        c.eax = c.esi + 0x1u;  // 00673356 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00673359 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0067335C push ecx
        Push(c, c.eax);  // 0067335D push eax
        c.ecx = c.esp + 0x2Cu;  // 0067335E lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00673367);  // 00673362 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 00673367 mov ebp, [esp+0x24]
    }
    c.edx = c.esp + 0x1Cu;  // 0067336B lea edx, [esp+0x1C]
    Push(c, 0x7F64F4u);  // 0067336F push 0x7F64F4
    Push(c, c.edx);  // 00673374 push edx
    CallAt(c, 0x0011D890, 0x0067337A);  // 00673375 call 0x0011D890
    c.eax = R32(c.eax);  // 0067337A mov eax, [eax]
    c.ecx = R32(c.ebp + c.esi * 4);  // 0067337C mov ecx, [ebp+esi*4]
    Push(c, c.eax);  // 00673380 push eax
    Push(c, c.ecx);  // 00673381 push ecx
    CallAt(c, R32(0x9221A4u), 0x00673388);  // 00673382 call [0x009221A4]
    c.edx = R32(c.esp + 0x48u);  // 00673388 mov edx, [esp+0x48]
    c.esp = c.esp + 0x10u;  // 0067338C add esp, 0x10
    c.esi = c.esi + 1u;  // 0067338F inc esi
    c.eax = 0u;  // 00673390 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00673394 setl al
    if (c.eax != c.edi) goto loc_00673350;  // 00673399 jnz 0x00673350
loc_0067339B:
    c.eax = R32(0x921F4Cu);  // 0067339B mov eax, [0x00921F4C]
    if (c.eax != c.edi) {  // 006733A2 jz 0x006733A9
        c.esi = c.eax + 0x4u;  // 006733A4 lea esi, [eax+0x04]
        goto loc_006733AB;  // 006733A7 jmp 0x006733AB
    }
    c.esi = 0u;  // 006733A9 xor esi, esi
loc_006733AB:
    c.esp = c.esp - 0xCu;  // 006733AB sub esp, 0x0C
    c.ecx = c.esp;  // 006733AE mov ecx, esp
    c.eax = c.esp + 0x30u;  // 006733B0 lea eax, [esp+0x30]
    W32(c.esp + 0x24u, c.esp);  // 006733B4 mov [esp+0x24], esp
    Push(c, c.eax);  // 006733B8 push eax
    W32(c.ecx, c.edi);  // 006733B9 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 006733BB mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 006733BE mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x006733C6);  // 006733C1 call 0x0045C270
    Push(c, c.ecx);  // 006733C6 push ecx
    c.ecx = R32(c.esi);  // 006733C7 mov ecx, [esi]
    c.eax = c.esp;  // 006733C9 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006733CB mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006733CF mov [eax], ecx
    CallAt(c, 0x006725D0, 0x006733D6);  // 006733D1 call 0x006725D0
    c.esp = c.esp + 0x10u;  // 006733D6 add esp, 0x10
    ua = c.ebp; ub = c.edi;
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 006733DB mov byte ptr [esp+0x74], 0x00
    if (ua != ub) {  // 006733E0 jz 0x006733EB
        Push(c, c.ebp);  // 006733E2 push ebp
        CallAt(c, 0x002F5E10, 0x006733E8);  // 006733E3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006733E8 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 006733EB mov eax, [esp+0x30]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 006733F1 mov dword ptr [esp+0x74], 0xFFFFFFFF
    if (ua != ub) {  // 006733F9 jz 0x00673404
        Push(c, c.eax);  // 006733FB push eax
        CallAt(c, 0x002F5E10, 0x00673401);  // 006733FC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00673401 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 00673404 mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 00673408 pop edi
    c.esi = Pop(c);  // 00673409 pop esi
    c.ebp = Pop(c);  // 0067340A pop ebp
    W32(c.fs_base, c.ecx);  // 0067340B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00673412 pop ebx
    c.esp = c.esp + 0x68u;  // 00673413 add esp, 0x68
    return Ret(c);  // 00673416 ret
}

// BroLvl_troina_Event5Bonus (0067B870): calls Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("event5_bonus_guys"), DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize ("bonus_axis"), the script interface's GScr_ForceSpawn, DynArray_Resize, DynArray_Resize ("bonus_axis"), the script interface's ScrEnt_SetGroupname, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize ("bonus_allies"), the script interface's GScr_ForceSpawn, DynArray_Resize, DynArray_Resize ("bonus_ally"), the script interface's ScrEnt_SetGroupname, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, DynArray_Resize, the script interface's ScrActor_SetFloat_d4, Scr_WaitTill, DynArray_Resize, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, DynArray_Resize, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, BroLvl_troina_WaitLoop_67A560 ("event5_bonus_completed", "bonus_axis"), the script interface's Scr_QueueNotify, the script interface's GScr_Spawn ("script_origin"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySoundWithNotify, Scr_Free (3 times) (notify hashes 0xFFFFFFFF, 0x3E19999A, 0xE57C235F, 0x3F800000, 0x3A873F32, 0x40000000); sets to 1 the bytes +0x13, +0x80 of an object it holds (the level object for a notify); threads of BroLvl_troina_BonusAxisGrenade, BroScr_MagicBulletShieldDefault, BroLvl_troina_Event5BonusDrones; in an SEH frame, its script strings released
void BroLvl_troina_Event5Bonus(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0067B870 push 0xFFFFFFFF
    Push(c, 0x35A597u);  // 0067B872 push 0x35A597
    c.eax = R32(c.fs_base);  // 0067B877 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067B87D push eax
    W32(c.fs_base, c.esp);  // 0067B87E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 0067B885 sub esp, 0x68
    Push(c, c.ebx);  // 0067B888 push ebx
    Push(c, c.ebp);  // 0067B889 push ebp
    Push(c, c.esi);  // 0067B88A push esi
    Push(c, c.edi);  // 0067B88B push edi
    c.edi = 0u;  // 0067B88C xor edi, edi
    c.ebx = 0u;  // 0067B88E xor ebx, ebx
    W32(c.esp + 0x14u, c.ebx);  // 0067B890 mov [esp+0x14], ebx
    W32(c.esp + 0x48u, c.edi);  // 0067B894 mov [esp+0x48], edi
    W32(c.esp + 0x4Cu, c.edi);  // 0067B898 mov [esp+0x4C], edi
    W32(c.esp + 0x50u, c.edi);  // 0067B89C mov [esp+0x50], edi
    W32(c.esp + 0x80u, c.edi);  // 0067B8A0 mov [esp+0x80], edi
    W32(c.esp + 0x60u, c.edi);  // 0067B8A7 mov [esp+0x60], edi
    W32(c.esp + 0x64u, c.edi);  // 0067B8AB mov [esp+0x64], edi
    W32(c.esp + 0x68u, c.edi);  // 0067B8AF mov [esp+0x68], edi
    W32(c.esp + 0x54u, c.edi);  // 0067B8B3 mov [esp+0x54], edi
    W32(c.esp + 0x58u, c.edi);  // 0067B8B7 mov [esp+0x58], edi
    W32(c.esp + 0x5Cu, c.edi);  // 0067B8BB mov [esp+0x5C], edi
    c.eax = R32(0x921F4Cu);  // 0067B8BF mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x912u)));  // 0067B8C4 mov cl, byte ptr [eax+0x912]
    ua = (c.ecx & 0xFF);
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 0067B8CC mov byte ptr [esp+0x80], 0x02
    if (ua == 0) {  // 0067B8D4 jnz 0x0067B8F5
        c.eax = R32(c.eax + 0x4u);  // 0067B8D6 mov eax, [eax+0x04]
        c.ecx = 0xCB42FB7Eu;  // 0067B8D9 mov ecx, 0xCB42FB7E
        Push(c, c.ecx);  // 0067B8DE push ecx
        Push(c, c.ecx);  // 0067B8DF push ecx
        c.ecx = c.esp;  // 0067B8E0 mov ecx, esp
        W32(c.esp + 0x4Cu, c.esp);  // 0067B8E2 mov [esp+0x4C], esp
        W32(c.ecx, c.eax);  // 0067B8E6 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0067B8ED);  // 0067B8E8 call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0067B8ED mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0067B8F2 add esp, 0x08
    }
    if (c.eax != c.edi) {  // 0067B8F7 jz 0x0067B8FE
        c.eax = c.eax + 0x4u;  // 0067B8F9 add eax, 0x04
        goto loc_0067B900;  // 0067B8FC jmp 0x0067B900
    }
    c.eax = 0u;  // 0067B8FE xor eax, eax
loc_0067B900:
    c.esi = R32(c.eax);  // 0067B900 mov esi, [eax]
    Push(c, 0xCu);  // 0067B902 push 0x0C
    CallAt(c, R32(0x922928u), 0x0067B90A);  // 0067B904 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0067B90A add esp, 0x04
    if (c.eax != c.edi) {  // 0067B90F jz 0x0067B923
        W32(c.eax, 0x7F5BA0u);  // 0067B911 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x678310u);  // 0067B917 mov dword ptr [eax+0x04], 0x678310
        W32(c.eax + 0x8u, c.esi);  // 0067B91E mov [eax+0x08], esi
        goto loc_0067B925;  // 0067B921 jmp 0x0067B925
    }
    c.eax = 0u;  // 0067B923 xor eax, eax
loc_0067B925:
    Push(c, c.edi);  // 0067B925 push edi
    Push(c, c.eax);  // 0067B926 push eax
    Push(c, c.esi);  // 0067B927 push esi
    Push(c, c.edi);  // 0067B928 push edi
    Push(c, c.edi);  // 0067B929 push edi
    Push(c, c.edi);  // 0067B92A push edi
    CallAt(c, R32(0x92216Cu), 0x0067B931);  // 0067B92B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0067B931 add esp, 0x18
    Push(c, 0x814C54u);  // 0067B934 push 0x814C54
    c.ecx = c.esp + 0x2Cu;  // 0067B939 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0067B942);  // 0067B93D call 0x0011EB50
    Push(c, c.edi);  // 0067B942 push edi
    c.ecx = c.esp + 0x4Cu;  // 0067B943 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0067B947 push ecx
    c.eax = 0xD786B4Cu;  // 0067B948 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0067B94D push eax
    c.edx = c.esp + 0x34u;  // 0067B94E lea edx, [esp+0x34]
    Push(c, c.edx);  // 0067B952 push edx
    W8(c.esp + 0x90u, uint8_t(0x3u));  // 0067B953 mov byte ptr [esp+0x90], 0x03
    CallAt(c, 0x0011F5D0, 0x0067B960);  // 0067B95B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067B960 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 0067B963 lea ecx, [esp+0x28]
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 0067B967 mov byte ptr [esp+0x80], 0x02
    CallAt(c, 0x0011D640, 0x0067B974);  // 0067B96F call 0x0011D640
    c.ecx = R32(c.esp + 0x50u);  // 0067B974 mov ecx, [esp+0x50]
    c.eax = 0u;  // 0067B978 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0067B97C setnle al
    if (c.eax == c.edi) goto loc_0067BE70;  // 0067B981 jz 0x0067BE70
    c.edx = 0u;  // 0067B987 xor edx, edx
    c.eax = 0x1u;  // 0067B989 mov eax, 0x01
    W32(c.esp + 0x18u, c.edx);  // 0067B98E mov [esp+0x18], edx
    W32(c.esp + 0x24u, c.eax);  // 0067B992 mov [esp+0x24], eax
    W32(c.esp + 0x20u, c.edx);  // 0067B996 mov [esp+0x20], edx
    W32(c.esp + 0x28u, c.eax);  // 0067B99A mov [esp+0x28], eax
    W32(c.esp + 0x1Cu, c.edx);  // 0067B99E mov [esp+0x1C], edx
    W32(c.esp + 0x30u, c.eax);  // 0067B9A2 mov [esp+0x30], eax
    goto loc_0067B9B0;  // 0067B9A6 jmp 0x0067B9B0
loc_0067B9A8:
    c.ebx = R32(c.esp + 0x14u);  // 0067B9A8 mov ebx, [esp+0x14]
    c.esp = c.esp;  // 0067B9AC lea esp, [esp]
loc_0067B9B0:
    c.esi = R32(c.esp + 0x28u);  // 0067B9B0 mov esi, [esp+0x28]
    c.ebp = c.esi - 0x1u;  // 0067B9B4 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0067B9B9 jnb 0x0067B9C8
        c.eax = R32(c.esp + 0x48u);  // 0067B9BB mov eax, [esp+0x48]
        c.edi = R32(c.esp + 0x20u);  // 0067B9BF mov edi, [esp+0x20]
        c.ecx = c.edi + c.eax * 1;  // 0067B9C3 lea ecx, [edi+eax*1]
        goto loc_0067B9E1;  // 0067B9C6 jmp 0x0067B9E1
    }
    c.ecx = c.esi + 0x3u;  // 0067B9C8 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0067B9CB push ecx
    Push(c, c.esi);  // 0067B9CC push esi
    c.ecx = c.esp + 0x50u;  // 0067B9CD lea ecx, [esp+0x50]
    CallAt(c, 0x00015A90, 0x0067B9D6);  // 0067B9D1 call 0x00015A90
    c.edx = R32(c.esp + 0x48u);  // 0067B9D6 mov edx, [esp+0x48]
    c.edi = R32(c.esp + 0x20u);  // 0067B9DA mov edi, [esp+0x20]
    c.ecx = c.edi + c.edx * 1;  // 0067B9DE lea ecx, [edi+edx*1]
loc_0067B9E1:
    c.eax = c.esp + 0x3Cu;  // 0067B9E1 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0067B9E5 push eax
    CallAt(c, 0x0011A0D0, 0x0067B9EB);  // 0067B9E6 call 0x0011A0D0
    c.ecx = R32(c.eax);  // 0067B9EB mov ecx, [eax]
    c.ebx = c.ebx | 0x1u;  // 0067B9ED or ebx, 0x01
    ua = c.ecx;
    W8(c.esp + 0x80u, uint8_t(0x4u));  // 0067B9F2 mov byte ptr [esp+0x80], 0x04
    W32(c.esp + 0x14u, c.ebx);  // 0067B9FA mov [esp+0x14], ebx
    if (ua == 0) goto loc_0067BA56;  // 0067B9FE jz 0x0067BA56
    if (c.ebp < R32(c.esp + 0x50u)) {  // 0067BA04 jnb 0x0067BA0E
        c.ecx = R32(c.esp + 0x48u);  // 0067BA06 mov ecx, [esp+0x48]
        c.ecx = c.ecx + c.edi;  // 0067BA0A add ecx, edi
        goto loc_0067BA23;  // 0067BA0C jmp 0x0067BA23
    }
    c.edx = c.esi + 0x3u;  // 0067BA0E lea edx, [esi+0x03]
    Push(c, c.edx);  // 0067BA11 push edx
    Push(c, c.esi);  // 0067BA12 push esi
    c.ecx = c.esp + 0x50u;  // 0067BA13 lea ecx, [esp+0x50]
    CallAt(c, 0x00015A90, 0x0067BA1C);  // 0067BA17 call 0x00015A90
    c.eax = R32(c.esp + 0x48u);  // 0067BA1C mov eax, [esp+0x48]
    c.ecx = c.edi + c.eax * 1;  // 0067BA20 lea ecx, [edi+eax*1]
loc_0067BA23:
    c.edx = c.esp + 0x38u;  // 0067BA23 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0067BA27 push edx
    CallAt(c, 0x0011A0D0, 0x0067BA2D);  // 0067BA28 call 0x0011A0D0
    Push(c, 0x814A04u);  // 0067BA2D push 0x814A04
    c.ebx = c.ebx | 0x2u;  // 0067BA32 or ebx, 0x02
    Push(c, c.eax);  // 0067BA35 push eax
    W32(c.esp + 0x88u, 0x5u);  // 0067BA36 mov dword ptr [esp+0x88], 0x05
    W32(c.esp + 0x1Cu, c.ebx);  // 0067BA41 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x0067BA4A);  // 0067BA45 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0067BA4A add esp, 0x08
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0067BA4F mov byte ptr [esp+0x13], 0x01
    if (ua != 0) goto loc_0067BA5B;  // 0067BA54 jnz 0x0067BA5B
loc_0067BA56:
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 0067BA56 mov byte ptr [esp+0x13], 0x00
loc_0067BA5B:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x80u, 0x4u);  // 0067BA5E mov dword ptr [esp+0x80], 0x04
    if ((ua & ub) != 0) {  // 0067BA69 jz 0x0067BA7B
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0067BA6B and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x38u;  // 0067BA6E lea ecx, [esp+0x38]
        W32(c.esp + 0x14u, c.ebx);  // 0067BA72 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0067BA7B);  // 0067BA76 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x80u, 0x2u);  // 0067BA7E mov dword ptr [esp+0x80], 0x02
    if ((ua & ub) != 0) {  // 0067BA89 jz 0x0067BA9B
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 0067BA8B and ebx, 0xFFFFFFFE
        c.ecx = c.esp + 0x3Cu;  // 0067BA8E lea ecx, [esp+0x3C]
        W32(c.esp + 0x14u, c.ebx);  // 0067BA92 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0067BA9B);  // 0067BA96 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0067BA9B mov al, byte ptr [esp+0x13]
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x50u);  // 0067BAA1 mov eax, [esp+0x50]
    if (ua == 0) goto loc_0067BBD7;  // 0067BAA5 jz 0x0067BBD7
    if (c.ebp < c.eax) {  // 0067BAAD jnb 0x0067BAB7
        c.eax = R32(c.esp + 0x48u);  // 0067BAAF mov eax, [esp+0x48]
        c.eax = c.eax + c.edi;  // 0067BAB3 add eax, edi
        goto loc_0067BACC;  // 0067BAB5 jmp 0x0067BACC
    }
    c.ecx = c.esi + 0x3u;  // 0067BAB7 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0067BABA push ecx
    Push(c, c.esi);  // 0067BABB push esi
    c.ecx = c.esp + 0x50u;  // 0067BABC lea ecx, [esp+0x50]
    CallAt(c, 0x00015A90, 0x0067BAC5);  // 0067BAC0 call 0x00015A90
    c.edx = R32(c.esp + 0x48u);  // 0067BAC5 mov edx, [esp+0x48]
    c.eax = c.edi + c.edx * 1;  // 0067BAC9 lea eax, [edi+edx*1]
loc_0067BACC:
    c.eax = R32(c.eax);  // 0067BACC mov eax, [eax]
    Push(c, 0x0u);  // 0067BACE push 0x00
    Push(c, c.eax);  // 0067BAD0 push eax
    CallAt(c, R32(0x922520u), 0x0067BAD7);  // 0067BAD1 call [0x00922520]
    c.ebx = R32(c.esp + 0x38u);  // 0067BAD7 mov ebx, [esp+0x38]
    c.ebp = c.eax;  // 0067BADB mov ebp, eax
    c.eax = R32(c.esp + 0x70u);  // 0067BADD mov eax, [esp+0x70]
    c.edi = c.ebx - 0x1u;  // 0067BAE1 lea edi, [ebx-0x01]
    c.esp = c.esp + 0x8u;  // 0067BAE4 add esp, 0x08
    if (c.edi >= c.eax) {  // 0067BAE9 jb 0x0067BAF9
        c.edx = c.ebx + 0x3u;  // 0067BAEB lea edx, [ebx+0x03]
        Push(c, c.edx);  // 0067BAEE push edx
        Push(c, c.ebx);  // 0067BAEF push ebx
        c.ecx = c.esp + 0x68u;  // 0067BAF0 lea ecx, [esp+0x68]
        CallAt(c, 0x00015A90, 0x0067BAF9);  // 0067BAF4 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0067BAF9 mov ecx, [esp+0x1C]
    c.eax = R32(c.esp + 0x60u);  // 0067BAFD mov eax, [esp+0x60]
    c.esi = c.ecx + c.eax * 1;  // 0067BB01 lea esi, [ecx+eax*1]
    c.eax = c.esi;  // 0067BB04 mov eax, esi
    Push(c, 0x814A04u);  // 0067BB06 push 0x814A04
    c.ecx = c.esp + 0x30u;  // 0067BB0B lea ecx, [esp+0x30]
    W32(c.eax, c.ebp);  // 0067BB0F mov [eax], ebp
    CallAt(c, 0x0011EB50, 0x0067BB16);  // 0067BB11 call 0x0011EB50
    ua = c.edi; ub = R32(c.esp + 0x68u);
    W8(c.esp + 0x80u, uint8_t(0x6u));  // 0067BB1A mov byte ptr [esp+0x80], 0x06
    if (ua >= ub) {  // 0067BB22 jb 0x0067BB3D
        c.edx = c.ebx + 0x3u;  // 0067BB24 lea edx, [ebx+0x03]
        Push(c, c.edx);  // 0067BB27 push edx
        Push(c, c.ebx);  // 0067BB28 push ebx
        c.ecx = c.esp + 0x68u;  // 0067BB29 lea ecx, [esp+0x68]
        CallAt(c, 0x00015A90, 0x0067BB32);  // 0067BB2D call 0x00015A90
        c.eax = R32(c.esp + 0x60u);  // 0067BB32 mov eax, [esp+0x60]
        c.ecx = R32(c.esp + 0x1Cu);  // 0067BB36 mov ecx, [esp+0x1C]
        c.esi = c.ecx + c.eax * 1;  // 0067BB3A lea esi, [ecx+eax*1]
    }
    Push(c, c.ecx);  // 0067BB3D push ecx
    c.edx = c.esp + 0x30u;  // 0067BB3E lea edx, [esp+0x30]
    c.ecx = c.esp;  // 0067BB42 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0067BB44 mov [esp+0x34], esp
    Push(c, c.edx);  // 0067BB48 push edx
    CallAt(c, 0x0011D5E0, 0x0067BB4E);  // 0067BB49 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0067BB4E mov eax, [esi]
    Push(c, c.eax);  // 0067BB50 push eax
    CallAt(c, R32(0x922C1Cu), 0x0067BB57);  // 0067BB51 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0067BB57 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0067BB5A lea ecx, [esp+0x2C]
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 0067BB5E mov byte ptr [esp+0x80], 0x02
    CallAt(c, 0x0011D640, 0x0067BB6B);  // 0067BB66 call 0x0011D640
    if (c.edi >= R32(c.esp + 0x68u)) {  // 0067BB6F jb 0x0067BB8A
        c.ecx = c.ebx + 0x3u;  // 0067BB71 lea ecx, [ebx+0x03]
        Push(c, c.ecx);  // 0067BB74 push ecx
        Push(c, c.ebx);  // 0067BB75 push ebx
        c.ecx = c.esp + 0x68u;  // 0067BB76 lea ecx, [esp+0x68]
        CallAt(c, 0x00015A90, 0x0067BB7F);  // 0067BB7A call 0x00015A90
        c.edx = R32(c.esp + 0x60u);  // 0067BB7F mov edx, [esp+0x60]
        c.eax = R32(c.esp + 0x1Cu);  // 0067BB83 mov eax, [esp+0x1C]
        c.esi = c.eax + c.edx * 1;  // 0067BB87 lea esi, [eax+edx*1]
    }
    c.esi = R32(c.esi);  // 0067BB8A mov esi, [esi]
    Push(c, 0xCu);  // 0067BB8C push 0x0C
    CallAt(c, R32(0x922928u), 0x0067BB94);  // 0067BB8E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0067BB94 add esp, 0x04
    if (c.eax != 0) {  // 0067BB99 jz 0x0067BBAD
        W32(c.eax, 0x7F5BA0u);  // 0067BB9B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 0067BBA1 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 0067BBA8 mov [eax+0x08], esi
        goto loc_0067BBAF;  // 0067BBAB jmp 0x0067BBAF
    }
    c.eax = 0u;  // 0067BBAD xor eax, eax
loc_0067BBAF:
    Push(c, 0x0u);  // 0067BBAF push 0x00
    Push(c, c.eax);  // 0067BBB1 push eax
    Push(c, c.esi);  // 0067BBB2 push esi
    Push(c, 0x0u);  // 0067BBB3 push 0x00
    Push(c, 0x0u);  // 0067BBB5 push 0x00
    Push(c, 0x0u);  // 0067BBB7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067BBBF);  // 0067BBB9 call [0x0092216C]
    c.eax = R32(c.esp + 0x34u);  // 0067BBBF mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0067BBC3 add esp, 0x18
    c.ebx = c.ebx + 1u;  // 0067BBC6 inc ebx
    c.eax = c.eax + 0x4u;  // 0067BBC7 add eax, 0x04
    W32(c.esp + 0x30u, c.ebx);  // 0067BBCA mov [esp+0x30], ebx
    W32(c.esp + 0x1Cu, c.eax);  // 0067BBCE mov [esp+0x1C], eax
    goto loc_0067BE46;  // 0067BBD2 jmp 0x0067BE46
loc_0067BBD7:
    if (c.ebp < c.eax) {  // 0067BBD9 jnb 0x0067BBE3
        c.ecx = R32(c.esp + 0x48u);  // 0067BBDB mov ecx, [esp+0x48]
        c.ecx = c.ecx + c.edi;  // 0067BBDF add ecx, edi
        goto loc_0067BBF8;  // 0067BBE1 jmp 0x0067BBF8
    }
    c.edx = c.esi + 0x3u;  // 0067BBE3 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0067BBE6 push edx
    Push(c, c.esi);  // 0067BBE7 push esi
    c.ecx = c.esp + 0x50u;  // 0067BBE8 lea ecx, [esp+0x50]
    CallAt(c, 0x00015A90, 0x0067BBF1);  // 0067BBEC call 0x00015A90
    c.eax = R32(c.esp + 0x48u);  // 0067BBF1 mov eax, [esp+0x48]
    c.ecx = c.edi + c.eax * 1;  // 0067BBF5 lea ecx, [edi+eax*1]
loc_0067BBF8:
    c.edx = c.esp + 0x44u;  // 0067BBF8 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0067BBFC push edx
    CallAt(c, 0x0011A0D0, 0x0067BC02);  // 0067BBFD call 0x0011A0D0
    c.ecx = R32(c.eax);  // 0067BC02 mov ecx, [eax]
    c.ebx = c.ebx | 0x4u;  // 0067BC04 or ebx, 0x04
    ua = c.ecx;
    W8(c.esp + 0x80u, uint8_t(0x7u));  // 0067BC09 mov byte ptr [esp+0x80], 0x07
    W32(c.esp + 0x14u, c.ebx);  // 0067BC11 mov [esp+0x14], ebx
    if (ua == 0) goto loc_0067BC6D;  // 0067BC15 jz 0x0067BC6D
    if (c.ebp < R32(c.esp + 0x50u)) {  // 0067BC1B jnb 0x0067BC26
        c.eax = R32(c.esp + 0x48u);  // 0067BC1D mov eax, [esp+0x48]
        c.ecx = c.edi + c.eax * 1;  // 0067BC21 lea ecx, [edi+eax*1]
        goto loc_0067BC3B;  // 0067BC24 jmp 0x0067BC3B
    }
    c.ecx = c.esi + 0x3u;  // 0067BC26 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0067BC29 push ecx
    Push(c, c.esi);  // 0067BC2A push esi
    c.ecx = c.esp + 0x50u;  // 0067BC2B lea ecx, [esp+0x50]
    CallAt(c, 0x00015A90, 0x0067BC34);  // 0067BC2F call 0x00015A90
    c.edx = R32(c.esp + 0x48u);  // 0067BC34 mov edx, [esp+0x48]
    c.ecx = c.edi + c.edx * 1;  // 0067BC38 lea ecx, [edi+edx*1]
loc_0067BC3B:
    c.eax = c.esp + 0x40u;  // 0067BC3B lea eax, [esp+0x40]
    Push(c, c.eax);  // 0067BC3F push eax
    CallAt(c, 0x0011A0D0, 0x0067BC45);  // 0067BC40 call 0x0011A0D0
    Push(c, 0x814C44u);  // 0067BC45 push 0x814C44
    c.ebx = c.ebx | 0x8u;  // 0067BC4A or ebx, 0x08
    Push(c, c.eax);  // 0067BC4D push eax
    W32(c.esp + 0x88u, 0x8u);  // 0067BC4E mov dword ptr [esp+0x88], 0x08
    W32(c.esp + 0x1Cu, c.ebx);  // 0067BC59 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x0067BC62);  // 0067BC5D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0067BC62 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0067BC6D;  // 0067BC67 jz 0x0067BC6D
    SetLow8(c.ebx, 0x1u);  // 0067BC69 mov bl, 0x01
    goto loc_0067BC6F;  // 0067BC6B jmp 0x0067BC6F
loc_0067BC6D:
    SetLow8(c.ebx, 0u);  // 0067BC6D xor bl, bl
loc_0067BC6F:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x8u;
    W32(c.esp + 0x80u, 0x7u);  // 0067BC74 mov dword ptr [esp+0x80], 0x07
    if ((ua & ub) != 0) {  // 0067BC7F jz 0x0067BC95
        c.eax = R32(c.esp + 0x14u);  // 0067BC81 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFF7u;  // 0067BC85 and eax, 0xFFFFFFF7
        c.ecx = c.esp + 0x40u;  // 0067BC88 lea ecx, [esp+0x40]
        W32(c.esp + 0x14u, c.eax);  // 0067BC8C mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x0067BC95);  // 0067BC90 call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x4u;
    W32(c.esp + 0x80u, 0x2u);  // 0067BC9A mov dword ptr [esp+0x80], 0x02
    if ((ua & ub) != 0) {  // 0067BCA5 jz 0x0067BCBB
        c.eax = R32(c.esp + 0x14u);  // 0067BCA7 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFBu;  // 0067BCAB and eax, 0xFFFFFFFB
        c.ecx = c.esp + 0x44u;  // 0067BCAE lea ecx, [esp+0x44]
        W32(c.esp + 0x14u, c.eax);  // 0067BCB2 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x0067BCBB);  // 0067BCB6 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_0067BE46;  // 0067BCBD jz 0x0067BE46
    if (c.ebp < R32(c.esp + 0x50u)) {  // 0067BCC7 jnb 0x0067BCD6
        c.ecx = R32(c.esp + 0x48u);  // 0067BCC9 mov ecx, [esp+0x48]
        c.edx = R32(c.esp + 0x20u);  // 0067BCCD mov edx, [esp+0x20]
        c.eax = c.edx + c.ecx * 1;  // 0067BCD1 lea eax, [edx+ecx*1]
        goto loc_0067BCF2;  // 0067BCD4 jmp 0x0067BCF2
    }
    c.eax = R32(c.esp + 0x28u);  // 0067BCD6 mov eax, [esp+0x28]
    c.ecx = c.eax + 0x3u;  // 0067BCDA lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0067BCDD push ecx
    Push(c, c.eax);  // 0067BCDE push eax
    c.ecx = c.esp + 0x50u;  // 0067BCDF lea ecx, [esp+0x50]
    CallAt(c, 0x00015A90, 0x0067BCE8);  // 0067BCE3 call 0x00015A90
    c.edx = R32(c.esp + 0x48u);  // 0067BCE8 mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x20u);  // 0067BCEC mov eax, [esp+0x20]
    c.eax = c.eax + c.edx;  // 0067BCF0 add eax, edx
loc_0067BCF2:
    c.eax = R32(c.eax);  // 0067BCF2 mov eax, [eax]
    Push(c, 0x0u);  // 0067BCF4 push 0x00
    Push(c, c.eax);  // 0067BCF6 push eax
    CallAt(c, R32(0x922520u), 0x0067BCFD);  // 0067BCF7 call [0x00922520]
    c.ebp = R32(c.esp + 0x2Cu);  // 0067BCFD mov ebp, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0067BD01 add esp, 0x08
    c.edi = c.eax;  // 0067BD04 mov edi, eax
    c.eax = R32(c.esp + 0x5Cu);  // 0067BD06 mov eax, [esp+0x5C]
    c.ebp = c.ebp - 1u;  // 0067BD0A dec ebp
    if (c.ebp < c.eax) {  // 0067BD0D jnb 0x0067BD1C
        c.ecx = R32(c.esp + 0x54u);  // 0067BD0F mov ecx, [esp+0x54]
        c.edx = R32(c.esp + 0x18u);  // 0067BD13 mov edx, [esp+0x18]
        c.esi = c.edx + c.ecx * 1;  // 0067BD17 lea esi, [edx+ecx*1]
        goto loc_0067BD39;  // 0067BD1A jmp 0x0067BD39
    }
    c.eax = R32(c.esp + 0x24u);  // 0067BD1C mov eax, [esp+0x24]
    c.ecx = c.eax + 0x3u;  // 0067BD20 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0067BD23 push ecx
    Push(c, c.eax);  // 0067BD24 push eax
    c.ecx = c.esp + 0x5Cu;  // 0067BD25 lea ecx, [esp+0x5C]
    CallAt(c, 0x00015A90, 0x0067BD2E);  // 0067BD29 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0067BD2E mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x54u);  // 0067BD32 mov eax, [esp+0x54]
    c.esi = c.edx + c.eax * 1;  // 0067BD36 lea esi, [edx+eax*1]
loc_0067BD39:
    c.eax = c.esi;  // 0067BD39 mov eax, esi
    Push(c, 0x814C38u);  // 0067BD3B push 0x814C38
    c.ecx = c.esp + 0x38u;  // 0067BD40 lea ecx, [esp+0x38]
    W32(c.eax, c.edi);  // 0067BD44 mov [eax], edi
    CallAt(c, 0x0011EB50, 0x0067BD4B);  // 0067BD46 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x5Cu);
    c.ebx = R32(c.esp + 0x24u);  // 0067BD4F mov ebx, [esp+0x24]
    W8(c.esp + 0x80u, uint8_t(0x9u));  // 0067BD53 mov byte ptr [esp+0x80], 0x09
    if (ua >= ub) {  // 0067BD5B jb 0x0067BD76
        c.ecx = c.ebx + 0x3u;  // 0067BD5D lea ecx, [ebx+0x03]
        Push(c, c.ecx);  // 0067BD60 push ecx
        Push(c, c.ebx);  // 0067BD61 push ebx
        c.ecx = c.esp + 0x5Cu;  // 0067BD62 lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x0067BD6B);  // 0067BD66 call 0x00015A90
        c.edx = R32(c.esp + 0x54u);  // 0067BD6B mov edx, [esp+0x54]
        c.eax = R32(c.esp + 0x18u);  // 0067BD6F mov eax, [esp+0x18]
        c.esi = c.eax + c.edx * 1;  // 0067BD73 lea esi, [eax+edx*1]
    }
    Push(c, c.ecx);  // 0067BD76 push ecx
    c.edx = c.esp + 0x38u;  // 0067BD77 lea edx, [esp+0x38]
    c.ecx = c.esp;  // 0067BD7B mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067BD7D mov [esp+0x28], esp
    Push(c, c.edx);  // 0067BD81 push edx
    CallAt(c, 0x0011D5E0, 0x0067BD87);  // 0067BD82 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0067BD87 mov eax, [esi]
    Push(c, c.eax);  // 0067BD89 push eax
    CallAt(c, R32(0x922C1Cu), 0x0067BD90);  // 0067BD8A call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0067BD90 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 0067BD93 lea ecx, [esp+0x34]
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 0067BD97 mov byte ptr [esp+0x80], 0x02
    CallAt(c, 0x0011D640, 0x0067BDA4);  // 0067BD9F call 0x0011D640
    if (c.ebp >= R32(c.esp + 0x5Cu)) {  // 0067BDA8 jb 0x0067BDC3
        c.ecx = c.ebx + 0x3u;  // 0067BDAA lea ecx, [ebx+0x03]
        Push(c, c.ecx);  // 0067BDAD push ecx
        Push(c, c.ebx);  // 0067BDAE push ebx
        c.ecx = c.esp + 0x5Cu;  // 0067BDAF lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x0067BDB8);  // 0067BDB3 call 0x00015A90
        c.edx = R32(c.esp + 0x54u);  // 0067BDB8 mov edx, [esp+0x54]
        c.eax = R32(c.esp + 0x18u);  // 0067BDBC mov eax, [esp+0x18]
        c.esi = c.eax + c.edx * 1;  // 0067BDC0 lea esi, [eax+edx*1]
    }
    c.eax = c.esi;  // 0067BDC3 mov eax, esi
    c.edi = R32(c.eax);  // 0067BDC5 mov edi, [eax]
    Push(c, 0xCu);  // 0067BDC7 push 0x0C
    CallAt(c, R32(0x922928u), 0x0067BDCF);  // 0067BDC9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0067BDCF add esp, 0x04
    if (c.eax != 0) {  // 0067BDD4 jz 0x0067BDE8
        W32(c.eax, 0x7F5BA0u);  // 0067BDD6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 0067BDDC mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.edi);  // 0067BDE3 mov [eax+0x08], edi
        goto loc_0067BDEA;  // 0067BDE6 jmp 0x0067BDEA
    }
    c.eax = 0u;  // 0067BDE8 xor eax, eax
loc_0067BDEA:
    Push(c, 0x0u);  // 0067BDEA push 0x00
    Push(c, c.eax);  // 0067BDEC push eax
    Push(c, c.edi);  // 0067BDED push edi
    Push(c, 0x0u);  // 0067BDEE push 0x00
    Push(c, 0x0u);  // 0067BDF0 push 0x00
    Push(c, 0x0u);  // 0067BDF2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067BDFA);  // 0067BDF4 call [0x0092216C]
    Push(c, 0x3E19999Au);  // 0067BDFA push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x0067BE04);  // 0067BDFF call 0x0011E4F0
    c.eax = R32(c.esp + 0x78u);  // 0067BE04 mov eax, [esp+0x78]
    c.esp = c.esp + 0x1Cu;  // 0067BE08 add esp, 0x1C
    if (c.ebp >= c.eax) {  // 0067BE0D jb 0x0067BE28
        c.ecx = c.ebx + 0x3u;  // 0067BE0F lea ecx, [ebx+0x03]
        Push(c, c.ecx);  // 0067BE12 push ecx
        Push(c, c.ebx);  // 0067BE13 push ebx
        c.ecx = c.esp + 0x5Cu;  // 0067BE14 lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x0067BE1D);  // 0067BE18 call 0x00015A90
        c.edx = R32(c.esp + 0x54u);  // 0067BE1D mov edx, [esp+0x54]
        c.eax = R32(c.esp + 0x18u);  // 0067BE21 mov eax, [esp+0x18]
        c.esi = c.eax + c.edx * 1;  // 0067BE25 lea esi, [eax+edx*1]
    }
    c.ecx = R32(c.esi);  // 0067BE28 mov ecx, [esi]
    Push(c, 0x0u);  // 0067BE2A push 0x00
    Push(c, c.ecx);  // 0067BE2C push ecx
    CallAt(c, R32(0x922C5Cu), 0x0067BE33);  // 0067BE2D call [0x00922C5C]
    c.eax = R32(c.esp + 0x20u);  // 0067BE33 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0067BE37 add esp, 0x08
    c.ebx = c.ebx + 1u;  // 0067BE3A inc ebx
    c.eax = c.eax + 0x4u;  // 0067BE3B add eax, 0x04
    W32(c.esp + 0x24u, c.ebx);  // 0067BE3E mov [esp+0x24], ebx
    W32(c.esp + 0x18u, c.eax);  // 0067BE42 mov [esp+0x18], eax
loc_0067BE46:
    c.eax = R32(c.esp + 0x28u);  // 0067BE46 mov eax, [esp+0x28]
    c.edi = R32(c.esp + 0x20u);  // 0067BE4A mov edi, [esp+0x20]
    c.ecx = R32(c.esp + 0x50u);  // 0067BE4E mov ecx, [esp+0x50]
    c.eax = c.eax + 1u;  // 0067BE52 inc eax
    c.edi = c.edi + 0x4u;  // 0067BE53 add edi, 0x04
    W32(c.esp + 0x28u, c.eax);  // 0067BE56 mov [esp+0x28], eax
    c.eax = c.eax - 1u;  // 0067BE5A dec eax
    c.edx = 0u;  // 0067BE5B xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0067BE5F setl dl
    W32(c.esp + 0x20u, c.edi);  // 0067BE62 mov [esp+0x20], edi
    c.eax = c.edx;  // 0067BE66 mov eax, edx
    if (c.eax != 0) goto loc_0067B9A8;  // 0067BE6A jnz 0x0067B9A8
loc_0067BE70:
    c.ecx = R32(0x921F4Cu);  // 0067BE70 mov ecx, [0x00921F4C]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x876u)));  // 0067BE76 mov al, byte ptr [ecx+0x876]
    if ((c.eax & 0xFF) == 0) {  // 0067BE7E jnz 0x0067BE9A
        c.eax = 0xDDE343DBu;  // 0067BE80 mov eax, 0xDDE343DB
        Push(c, c.eax);  // 0067BE85 push eax
        Push(c, c.ecx);  // 0067BE86 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0067BE87 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 0067BE8A mov eax, esp
        W32(c.esp + 0x4Cu, c.esp);  // 0067BE8C mov [esp+0x4C], esp
        W32(c.eax, c.ecx);  // 0067BE90 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0067BE97);  // 0067BE92 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0067BE97 add esp, 0x08
    }
    c.eax = R32(c.esp + 0x68u);  // 0067BE9A mov eax, [esp+0x68]
    if (int32_t(c.eax) == 0) {  // 0067BEA0 jnbe 0x0067BEAF
        Push(c, 0x4u);  // 0067BEA2 push 0x04
        Push(c, 0x1u);  // 0067BEA4 push 0x01
        c.ecx = c.esp + 0x68u;  // 0067BEA6 lea ecx, [esp+0x68]
        CallAt(c, 0x00015A90, 0x0067BEAF);  // 0067BEAA call 0x00015A90
    }
    c.edx = c.esp + 0x44u;  // 0067BEAF lea edx, [esp+0x44]
    Push(c, 0x7F64F4u);  // 0067BEB3 push 0x7F64F4
    Push(c, c.edx);  // 0067BEB8 push edx
    CallAt(c, 0x0011D890, 0x0067BEBE);  // 0067BEB9 call 0x0011D890
    c.eax = R32(c.eax);  // 0067BEBE mov eax, [eax]
    c.esi = R32(c.esp + 0x68u);  // 0067BEC0 mov esi, [esp+0x68]
    c.ecx = R32(c.esi);  // 0067BEC4 mov ecx, [esi]
    Push(c, c.eax);  // 0067BEC6 push eax
    Push(c, c.ecx);  // 0067BEC7 push ecx
    CallAt(c, R32(0x9221A4u), 0x0067BECE);  // 0067BEC8 call [0x009221A4]
    c.eax = R32(c.esp + 0x78u);  // 0067BECE mov eax, [esp+0x78]
    c.esp = c.esp + 0x10u;  // 0067BED2 add esp, 0x10
    if (c.eax <= 0x1u) {  // 0067BED8 jnbe 0x0067BEEB
        Push(c, 0x5u);  // 0067BEDA push 0x05
        Push(c, 0x2u);  // 0067BEDC push 0x02
        c.ecx = c.esp + 0x68u;  // 0067BEDE lea ecx, [esp+0x68]
        CallAt(c, 0x00015A90, 0x0067BEE7);  // 0067BEE2 call 0x00015A90
        c.esi = R32(c.esp + 0x60u);  // 0067BEE7 mov esi, [esp+0x60]
    }
    c.eax = c.esp + 0x44u;  // 0067BEEB lea eax, [esp+0x44]
    Push(c, 0x7F64F4u);  // 0067BEEF push 0x7F64F4
    Push(c, c.eax);  // 0067BEF4 push eax
    c.esi = c.esi + 0x4u;  // 0067BEF5 add esi, 0x04
    CallAt(c, 0x0011D890, 0x0067BEFD);  // 0067BEF8 call 0x0011D890
    c.eax = R32(c.eax);  // 0067BEFD mov eax, [eax]
    c.ecx = R32(c.esi);  // 0067BEFF mov ecx, [esi]
    Push(c, c.eax);  // 0067BF01 push eax
    Push(c, c.ecx);  // 0067BF02 push ecx
    CallAt(c, R32(0x9221A4u), 0x0067BF09);  // 0067BF03 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0067BF09 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067BF0E add esp, 0x10
    if (c.eax != 0) {  // 0067BF13 jz 0x0067BF1A
        c.esi = c.eax + 0x4u;  // 0067BF15 lea esi, [eax+0x04]
        goto loc_0067BF1C;  // 0067BF18 jmp 0x0067BF1C
    }
    c.esi = 0u;  // 0067BF1A xor esi, esi
loc_0067BF1C:
    Push(c, c.ecx);  // 0067BF1C push ecx
    c.ecx = c.esp;  // 0067BF1D mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0067BF1F mov [esp+0x48], esp
    Push(c, 0x814C20u);  // 0067BF23 push 0x814C20
    CallAt(c, 0x0011EB50, 0x0067BF2D);  // 0067BF28 call 0x0011EB50
    Push(c, c.ecx);  // 0067BF2D push ecx
    W32(c.esp + 0x48u, c.esp);  // 0067BF2E mov [esp+0x48], esp
    c.eax = c.esp;  // 0067BF32 mov eax, esp
    Push(c, c.ecx);  // 0067BF34 push ecx
    c.ecx = c.esp;  // 0067BF35 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0067BF37 mov [esp+0x4C], esp
    Push(c, 0x814A04u);  // 0067BF3B push 0x814A04
    W8(c.esp + 0x90u, uint8_t(0xAu));  // 0067BF40 mov byte ptr [esp+0x90], 0x0A
    W32(c.eax, 0x1u);  // 0067BF48 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0067BF53);  // 0067BF4E call 0x0011EB50
    Push(c, c.ecx);  // 0067BF53 push ecx
    c.ecx = R32(c.esi);  // 0067BF54 mov ecx, [esi]
    c.eax = c.esp;  // 0067BF56 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0067BF58 mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 0067BF5C mov [eax], ecx
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 0067BF5E mov byte ptr [esp+0x90], 0x02
    CallAt(c, 0x0067A560, 0x0067BF6B);  // 0067BF66 call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067BF6B mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067BF70 add esp, 0x10
    if (c.eax != 0) {  // 0067BF75 jz 0x0067BF7C
        c.eax = c.eax + 0x4u;  // 0067BF77 add eax, 0x04
        goto loc_0067BF7E;  // 0067BF7A jmp 0x0067BF7E
    }
    c.eax = 0u;  // 0067BF7C xor eax, eax
loc_0067BF7E:
    c.eax = R32(c.eax);  // 0067BF7E mov eax, [eax]
    Push(c, 0xE57C235Fu);  // 0067BF80 push 0xE57C235F
    Push(c, c.eax);  // 0067BF85 push eax
    CallAt(c, R32(0x9221A4u), 0x0067BF8C);  // 0067BF86 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0067BF8C add esp, 0x08
    Push(c, 0x83AB88u);  // 0067BF8F push 0x83AB88
    c.ecx = c.esp + 0x38u;  // 0067BF94 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0067BF9D);  // 0067BF98 call 0x0011EB50
    LoadSS(c, 0, R32(0x814C1Cu));  // 0067BF9D movss xmm0, dword ptr [0x00814C1C]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0067BFA5 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(0x814C18u));  // 0067BFAB movss xmm0, dword ptr [0x00814C18]
    Push(c, 0x0u);  // 0067BFB3 push 0x00
    c.edx = c.esp + 0x70u;  // 0067BFB5 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0067BFB9 push edx
    c.eax = c.esp + 0x3Cu;  // 0067BFBA lea eax, [esp+0x3C]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0067BFBE movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(0x814C14u));  // 0067BFC4 movss xmm0, dword ptr [0x00814C14]
    Push(c, c.eax);  // 0067BFCC push eax
    W8(c.esp + 0x8Cu, uint8_t(0xBu));  // 0067BFCD mov byte ptr [esp+0x8C], 0x0B
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0067BFD5 movss [esp+0x80], xmm0
    CallAt(c, R32(0x9222F0u), 0x0067BFE4);  // 0067BFDE call [0x009222F0]
    c.edi = c.eax;  // 0067BFE4 mov edi, eax
    c.esp = c.esp + 0xCu;  // 0067BFE6 add esp, 0x0C
    c.ecx = c.esp + 0x34u;  // 0067BFE9 lea ecx, [esp+0x34]
    W32(c.esp + 0x44u, c.edi);  // 0067BFED mov [esp+0x44], edi
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 0067BFF1 mov byte ptr [esp+0x80], 0x02
    CallAt(c, 0x0011D640, 0x0067BFFE);  // 0067BFF9 call 0x0011D640
    Push(c, 0x3F800000u);  // 0067BFFE push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0067C008);  // 0067C003 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0067C008 add esp, 0x04
    Push(c, 0x814BFCu);  // 0067C00B push 0x814BFC
    c.ecx = c.esp + 0x38u;  // 0067C010 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0067C019);  // 0067C014 call 0x0011EB50
    Push(c, 0x0u);  // 0067C019 push 0x00
    Push(c, 0x3A873F32u);  // 0067C01B push 0x3A873F32
    c.ecx = c.esp + 0x3Cu;  // 0067C020 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0067C024 push ecx
    Push(c, c.edi);  // 0067C025 push edi
    W8(c.esp + 0x90u, uint8_t(0xCu));  // 0067C026 mov byte ptr [esp+0x90], 0x0C
    CallAt(c, R32(0x92220Cu), 0x0067C034);  // 0067C02E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067C034 add esp, 0x10
    c.ecx = c.esp + 0x34u;  // 0067C037 lea ecx, [esp+0x34]
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 0067C03B mov byte ptr [esp+0x80], 0x02
    CallAt(c, 0x0011D640, 0x0067C048);  // 0067C043 call 0x0011D640
    c.ebx = R32(c.esp + 0x5Cu);  // 0067C048 mov ebx, [esp+0x5C]
    c.ebp = R32(c.esp + 0x54u);  // 0067C04C mov ebp, [esp+0x54]
    c.eax = 0u;  // 0067C050 xor eax, eax
    c.esi = 0u;  // 0067C052 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 0067C056 setnle al
    if (c.eax == 0) goto loc_0067C0C7;  // 0067C05B jz 0x0067C0C7
    c.ecx = c.ecx;  // 0067C05D lea ecx, [ecx]
loc_0067C060:
    if (c.esi >= c.ebx) {  // 0067C062 jb 0x0067C07D
        c.eax = c.esi + 0x1u;  // 0067C064 lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 0067C067 lea edx, [eax+0x03]
        Push(c, c.edx);  // 0067C06A push edx
        Push(c, c.eax);  // 0067C06B push eax
        c.ecx = c.esp + 0x5Cu;  // 0067C06C lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x0067C075);  // 0067C070 call 0x00015A90
        c.ebp = R32(c.esp + 0x54u);  // 0067C075 mov ebp, [esp+0x54]
        c.ebx = R32(c.esp + 0x5Cu);  // 0067C079 mov ebx, [esp+0x5C]
    }
    c.edi = R32(c.ebp + c.esi * 4);  // 0067C07D mov edi, [ebp+esi*4]
    Push(c, 0xCu);  // 0067C081 push 0x0C
    CallAt(c, R32(0x922928u), 0x0067C089);  // 0067C083 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0067C089 add esp, 0x04
    if (c.eax != 0) {  // 0067C08E jz 0x0067C0A2
        W32(c.eax, 0x7F5BA0u);  // 0067C090 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6672B0u);  // 0067C096 mov dword ptr [eax+0x04], 0x6672B0
        W32(c.eax + 0x8u, c.edi);  // 0067C09D mov [eax+0x08], edi
        goto loc_0067C0A4;  // 0067C0A0 jmp 0x0067C0A4
    }
    c.eax = 0u;  // 0067C0A2 xor eax, eax
loc_0067C0A4:
    Push(c, 0x0u);  // 0067C0A4 push 0x00
    Push(c, c.eax);  // 0067C0A6 push eax
    Push(c, c.edi);  // 0067C0A7 push edi
    Push(c, 0x0u);  // 0067C0A8 push 0x00
    Push(c, 0x0u);  // 0067C0AA push 0x00
    Push(c, 0x0u);  // 0067C0AC push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067C0B4);  // 0067C0AE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0067C0B4 add esp, 0x18
    c.esi = c.esi + 1u;  // 0067C0B7 inc esi
    c.eax = 0u;  // 0067C0B8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 0067C0BC setl al
    if (c.eax != 0) goto loc_0067C060;  // 0067C0C1 jnz 0x0067C060
    c.edi = R32(c.esp + 0x44u);  // 0067C0C3 mov edi, [esp+0x44]
loc_0067C0C7:
    c.eax = R32(0x921F4Cu);  // 0067C0C7 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067C0CE jz 0x0067C0D5
        c.eax = c.eax + 0x4u;  // 0067C0D0 add eax, 0x04
        goto loc_0067C0D7;  // 0067C0D3 jmp 0x0067C0D7
    }
    c.eax = 0u;  // 0067C0D5 xor eax, eax
loc_0067C0D7:
    c.esi = R32(c.eax);  // 0067C0D7 mov esi, [eax]
    Push(c, 0xCu);  // 0067C0D9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0067C0E1);  // 0067C0DB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0067C0E1 add esp, 0x04
    if (c.eax != 0) {  // 0067C0E6 jz 0x0067C0FA
        W32(c.eax, 0x7F5BA0u);  // 0067C0E8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6781D0u);  // 0067C0EE mov dword ptr [eax+0x04], 0x6781D0
        W32(c.eax + 0x8u, c.esi);  // 0067C0F5 mov [eax+0x08], esi
        goto loc_0067C0FC;  // 0067C0F8 jmp 0x0067C0FC
    }
    c.eax = 0u;  // 0067C0FA xor eax, eax
loc_0067C0FC:
    Push(c, 0x0u);  // 0067C0FC push 0x00
    Push(c, c.eax);  // 0067C0FE push eax
    Push(c, c.esi);  // 0067C0FF push esi
    Push(c, 0x0u);  // 0067C100 push 0x00
    Push(c, 0x0u);  // 0067C102 push 0x00
    Push(c, 0x0u);  // 0067C104 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067C10C);  // 0067C106 call [0x0092216C]
    Push(c, 0x40000000u);  // 0067C10C push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0067C116);  // 0067C111 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0067C116 add esp, 0x1C
    Push(c, 0x80FC20u);  // 0067C119 push 0x80FC20
    c.ecx = c.esp + 0x38u;  // 0067C11E lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0067C127);  // 0067C122 call 0x0011EB50
    Push(c, 0x0u);  // 0067C127 push 0x00
    Push(c, 0x3A873F32u);  // 0067C129 push 0x3A873F32
    c.eax = c.esp + 0x3Cu;  // 0067C12E lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0067C132 push eax
    Push(c, c.edi);  // 0067C133 push edi
    W8(c.esp + 0x90u, uint8_t(0xDu));  // 0067C134 mov byte ptr [esp+0x90], 0x0D
    CallAt(c, R32(0x92220Cu), 0x0067C142);  // 0067C13C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067C142 add esp, 0x10
    c.ecx = c.esp + 0x34u;  // 0067C145 lea ecx, [esp+0x34]
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 0067C149 mov byte ptr [esp+0x80], 0x02
    CallAt(c, 0x0011D640, 0x0067C156);  // 0067C151 call 0x0011D640
    ua = c.ebp;
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 0067C158 mov byte ptr [esp+0x80], 0x01
    if (ua != 0) {  // 0067C160 jz 0x0067C16B
        Push(c, c.ebp);  // 0067C162 push ebp
        CallAt(c, 0x002F5E10, 0x0067C168);  // 0067C163 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067C168 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x60u);  // 0067C16B mov eax, [esp+0x60]
    ua = c.eax;
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 0067C171 mov byte ptr [esp+0x80], 0x00
    if (ua != 0) {  // 0067C179 jz 0x0067C184
        Push(c, c.eax);  // 0067C17B push eax
        CallAt(c, 0x002F5E10, 0x0067C181);  // 0067C17C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067C181 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x48u);  // 0067C184 mov eax, [esp+0x48]
    ua = c.eax;
    W32(c.esp + 0x80u, 0xFFFFFFFFu);  // 0067C18A mov dword ptr [esp+0x80], 0xFFFFFFFF
    if (ua != 0) {  // 0067C195 jz 0x0067C1A0
        Push(c, c.eax);  // 0067C197 push eax
        CallAt(c, 0x002F5E10, 0x0067C19D);  // 0067C198 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067C19D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x78u);  // 0067C1A0 mov ecx, [esp+0x78]
    c.edi = Pop(c);  // 0067C1A4 pop edi
    c.esi = Pop(c);  // 0067C1A5 pop esi
    c.ebp = Pop(c);  // 0067C1A6 pop ebp
    W32(c.fs_base, c.ecx);  // 0067C1A7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067C1AE pop ebx
    c.esp = c.esp + 0x74u;  // 0067C1AF add esp, 0x74
    return Ret(c);  // 0067C1B2 ret
}

// BroLvl_troina_Event6ChurchInterior (0067F560): calls Scr_WaitOnObject, ScrWait_NotifyName ("church_2_germans_dead"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("TRO_E13L03_HAW_PlantAChar"), Scr_HashName ("start_church_interior"), the script interface's Scr_QueueNotify, Scr_WaitTill, Scr_GetEntArray ("event6_church_3a"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("event6_church_3a_guy"), the script interface's ScrEnt_SetGroupname ("church_battle_3"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_troina_WaitLoop_67A560 ("church_3_germans_dead", "church_battle_3"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_GetNode ("targetname", "final_hawkins"), the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "final_bloomfield"), the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "final_kelly"), the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "final_redshirt2"), the script interface's GScr_IsAlive, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "final_hawkins"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "final_bloomfield"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "final_kelly"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "final_redshirt2"), the script interface's GScr_IsAlive, the script interface's GScr_SetGoalPosFromNode, Scr_Free (notify hashes 0xFFFFFFFF, 0x40000000, 0x3A873F32, 0x42000000, 0x3DCCCCCD, 0xFCC71074, 0x3F800000); sets to 1 the byte +0x6C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_Event6ChurchInterior(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0067F560 push 0xFFFFFFFF
    Push(c, 0x35AA73u);  // 0067F562 push 0x35AA73
    c.eax = R32(c.fs_base);  // 0067F567 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067F56D push eax
    W32(c.fs_base, c.esp);  // 0067F56E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 0067F575 sub esp, 0x44
    Push(c, c.ebx);  // 0067F578 push ebx
    Push(c, c.ebp);  // 0067F579 push ebp
    c.ebx = 0u;  // 0067F57A xor ebx, ebx
    Push(c, c.esi);  // 0067F57C push esi
    Push(c, c.edi);  // 0067F57D push edi
    W32(c.esp + 0x24u, c.ebx);  // 0067F57E mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0067F582 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0067F586 mov [esp+0x2C], ebx
    c.eax = R32(0x921F4Cu);  // 0067F58A mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x914u);  // 0067F58F mov ecx, [eax+0x914]
    Push(c, c.ecx);  // 0067F595 push ecx
    W32(c.esp + 0x60u, c.ebx);  // 0067F596 mov [esp+0x60], ebx
    CallAt(c, 0x0011E780, 0x0067F59F);  // 0067F59A call 0x0011E780
    c.eax = R32(0x921F4Cu);  // 0067F59F mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067F5A4 add esp, 0x04
    if (c.eax != c.ebx) {  // 0067F5A9 jz 0x0067F5B0
        c.ecx = c.eax + 0x4u;  // 0067F5AB lea ecx, [eax+0x04]
        goto loc_0067F5B2;  // 0067F5AE jmp 0x0067F5B2
    }
    c.ecx = 0u;  // 0067F5B0 xor ecx, ecx
loc_0067F5B2:
    c.edx = R32(c.ecx);  // 0067F5B2 mov edx, [ecx]
    Push(c, 0x8151B4u);  // 0067F5B4 push 0x8151B4
    Push(c, c.ecx);  // 0067F5B9 push ecx
    c.eax = c.esp;  // 0067F5BA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0067F5BC mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0067F5C0 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0067F5C7);  // 0067F5C2 call 0x0011E750
    Push(c, 0x40000000u);  // 0067F5C7 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0067F5D1);  // 0067F5CC call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0067F5D1 add esp, 0x0C
    Push(c, 0x81526Cu);  // 0067F5D4 push 0x81526C
    c.ecx = c.esp + 0x18u;  // 0067F5D9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067F5E2);  // 0067F5DD call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0067F5E2 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 0067F5E7 mov eax, [eax+0x8E8]
    Push(c, c.ebx);  // 0067F5ED push ebx
    Push(c, 0x3A873F32u);  // 0067F5EE push 0x3A873F32
    c.ecx = c.esp + 0x1Cu;  // 0067F5F3 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0067F5F7 push ecx
    Push(c, c.eax);  // 0067F5F8 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 0067F5F9 mov byte ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x92220Cu), 0x0067F604);  // 0067F5FE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067F604 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067F607 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0067F60B mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0067F614);  // 0067F60F call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067F614 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 0067F61B jz 0x0067F622
        c.esi = c.eax + 0x4u;  // 0067F61D lea esi, [eax+0x04]
        goto loc_0067F624;  // 0067F620 jmp 0x0067F624
    }
    c.esi = 0u;  // 0067F622 xor esi, esi
loc_0067F624:
    c.edx = c.esp + 0x18u;  // 0067F624 lea edx, [esp+0x18]
    Push(c, 0x81373Cu);  // 0067F628 push 0x81373C
    Push(c, c.edx);  // 0067F62D push edx
    CallAt(c, 0x0011D890, 0x0067F633);  // 0067F62E call 0x0011D890
    c.eax = R32(c.eax);  // 0067F633 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0067F635 mov ecx, [esi]
    Push(c, c.eax);  // 0067F637 push eax
    Push(c, c.ecx);  // 0067F638 push ecx
    CallAt(c, R32(0x9221A4u), 0x0067F63F);  // 0067F639 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0067F63F mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x905u)));  // 0067F644 mov cl, byte ptr [eax+0x905]
    c.esp = c.esp + 0x10u;  // 0067F64A add esp, 0x10
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 0067F64F jnz 0x0067F66B
        c.eax = R32(c.eax + 0x4u);  // 0067F651 mov eax, [eax+0x04]
        c.ecx = 0x460BA9BBu;  // 0067F654 mov ecx, 0x460BA9BB
        Push(c, c.ecx);  // 0067F659 push ecx
        Push(c, c.ecx);  // 0067F65A push ecx
        c.ecx = c.esp;  // 0067F65B mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0067F65D mov [esp+0x20], esp
        W32(c.ecx, c.eax);  // 0067F661 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0067F668);  // 0067F663 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0067F668 add esp, 0x08
    }
    Push(c, 0x815258u);  // 0067F66B push 0x815258
    c.ecx = c.esp + 0x18u;  // 0067F670 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067F679);  // 0067F674 call 0x0011EB50
    Push(c, c.ebx);  // 0067F679 push ebx
    c.ecx = c.esp + 0x28u;  // 0067F67A lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0067F67E push ecx
    c.eax = 0x2D36ED4Eu;  // 0067F67F mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067F684 push eax
    c.edx = c.esp + 0x20u;  // 0067F685 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0067F689 push edx
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 0067F68A mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011F5D0, 0x0067F694);  // 0067F68F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067F694 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067F697 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0067F69B mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0067F6A4);  // 0067F69F call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067F6A4 mov eax, [0x00921F4C]
    if (uint32_t(R8(c.eax + 0x924u)) != (c.ebx & 0xFF)) goto loc_0067F848;  // 0067F6AF jnz 0x0067F848
    c.ebp = 0x67CA80u;  // 0067F6B5 mov ebp, 0x67CA80
    c.ebx = c.ebx;  // 0067F6BA lea ebx, [ebx]
loc_0067F6C0:
    c.ecx = R32(c.esp + 0x2Cu);  // 0067F6C0 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0067F6C4 xor eax, eax
    c.edi = 0u;  // 0067F6C6 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0067F6CA setnle al
    if (c.eax == c.ebx) goto loc_0067F7CD;  // 0067F6CF jz 0x0067F7CD
loc_0067F6D5:
    if (c.edi < c.ecx) {  // 0067F6D7 jnb 0x0067F6E2
        c.eax = R32(c.esp + 0x24u);  // 0067F6D9 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi * 4;  // 0067F6DD lea eax, [eax+edi*4]
        goto loc_0067F6FA;  // 0067F6E0 jmp 0x0067F6FA
    }
    c.eax = c.edi + 0x1u;  // 0067F6E2 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 0067F6E5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0067F6E8 push ecx
    Push(c, c.eax);  // 0067F6E9 push eax
    c.ecx = c.esp + 0x2Cu;  // 0067F6EA lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0067F6F3);  // 0067F6EE call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0067F6F3 mov edx, [esp+0x24]
    c.eax = c.edx + c.edi * 4;  // 0067F6F7 lea eax, [edx+edi*4]
loc_0067F6FA:
    c.eax = R32(c.eax);  // 0067F6FA mov eax, [eax]
    Push(c, c.ebx);  // 0067F6FC push ebx
    Push(c, c.eax);  // 0067F6FD push eax
    CallAt(c, R32(0x922520u), 0x0067F704);  // 0067F6FE call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0067F704 add esp, 0x08
    Push(c, 0x815240u);  // 0067F707 push 0x815240
    c.ecx = c.esp + 0x18u;  // 0067F70C lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0067F710 mov esi, eax
    CallAt(c, 0x0011EB50, 0x0067F717);  // 0067F712 call 0x0011EB50
    Push(c, c.ecx);  // 0067F717 push ecx
    c.eax = c.esp + 0x18u;  // 0067F718 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0067F71C mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0067F71E mov [esp+0x20], esp
    Push(c, c.eax);  // 0067F722 push eax
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 0067F723 mov byte ptr [esp+0x64], 0x03
    CallAt(c, 0x0011D5E0, 0x0067F72D);  // 0067F728 call 0x0011D5E0
    Push(c, c.esi);  // 0067F72D push esi
    CallAt(c, R32(0x922B54u), 0x0067F734);  // 0067F72E call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0067F734 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0067F737 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0067F73B mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0067F744);  // 0067F73F call 0x0011D640
    Push(c, 0x8145BCu);  // 0067F744 push 0x8145BC
    c.ecx = c.esp + 0x1Cu;  // 0067F749 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0067F752);  // 0067F74D call 0x0011EB50
    Push(c, c.ecx);  // 0067F752 push ecx
    c.edx = c.esp + 0x1Cu;  // 0067F753 lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 0067F757 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0067F759 mov [esp+0x20], esp
    Push(c, c.edx);  // 0067F75D push edx
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 0067F75E mov byte ptr [esp+0x64], 0x04
    CallAt(c, 0x0011D5E0, 0x0067F768);  // 0067F763 call 0x0011D5E0
    Push(c, c.esi);  // 0067F768 push esi
    CallAt(c, R32(0x922C1Cu), 0x0067F76F);  // 0067F769 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0067F76F add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0067F772 lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0067F776 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0067F77F);  // 0067F77A call 0x0011D640
    Push(c, 0x42000000u);  // 0067F77F push 0x42000000
    Push(c, c.esi);  // 0067F784 push esi
    CallAt(c, R32(0x922DF4u), 0x0067F78B);  // 0067F785 call [0x00922DF4]
    Push(c, 0xCu);  // 0067F78B push 0x0C
    CallAt(c, R32(0x922928u), 0x0067F793);  // 0067F78D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0067F793 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0067F798 jz 0x0067F7A8
        W32(c.eax, 0x7F5BA0u);  // 0067F79A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 0067F7A0 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0067F7A3 mov [eax+0x08], esi
        goto loc_0067F7AA;  // 0067F7A6 jmp 0x0067F7AA
    }
    c.eax = 0u;  // 0067F7A8 xor eax, eax
loc_0067F7AA:
    Push(c, c.ebx);  // 0067F7AA push ebx
    Push(c, c.eax);  // 0067F7AB push eax
    Push(c, c.esi);  // 0067F7AC push esi
    Push(c, c.ebx);  // 0067F7AD push ebx
    Push(c, c.ebx);  // 0067F7AE push ebx
    Push(c, c.ebx);  // 0067F7AF push ebx
    CallAt(c, R32(0x92216Cu), 0x0067F7B6);  // 0067F7B0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x44u);  // 0067F7B6 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 0067F7BA add esp, 0x18
    c.edi = c.edi + 1u;  // 0067F7BD inc edi
    c.eax = 0u;  // 0067F7BE xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 0067F7C2 setl al
    if (c.eax != c.ebx) goto loc_0067F6D5;  // 0067F7C7 jnz 0x0067F6D5
loc_0067F7CD:
    Push(c, 0x3DCCCCCDu);  // 0067F7CD push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0067F7D7);  // 0067F7D2 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0067F7D7 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067F7DC add esp, 0x04
    if (c.eax != c.ebx) {  // 0067F7E1 jz 0x0067F7E8
        c.esi = c.eax + 0x4u;  // 0067F7E3 lea esi, [eax+0x04]
        goto loc_0067F7EA;  // 0067F7E6 jmp 0x0067F7EA
    }
    c.esi = 0u;  // 0067F7E8 xor esi, esi
loc_0067F7EA:
    Push(c, c.ecx);  // 0067F7EA push ecx
    c.ecx = c.esp;  // 0067F7EB mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0067F7ED mov [esp+0x20], esp
    Push(c, 0x815228u);  // 0067F7F1 push 0x815228
    CallAt(c, 0x0011EB50, 0x0067F7FB);  // 0067F7F6 call 0x0011EB50
    Push(c, c.ecx);  // 0067F7FB push ecx
    W32(c.esp + 0x28u, c.esp);  // 0067F7FC mov [esp+0x28], esp
    c.eax = c.esp;  // 0067F800 mov eax, esp
    Push(c, c.ecx);  // 0067F802 push ecx
    c.ecx = c.esp;  // 0067F803 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0067F805 mov [esp+0x2C], esp
    Push(c, 0x8145BCu);  // 0067F809 push 0x8145BC
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 0067F80E mov byte ptr [esp+0x6C], 0x05
    W32(c.eax, 0x2u);  // 0067F813 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0067F81E);  // 0067F819 call 0x0011EB50
    Push(c, c.ecx);  // 0067F81E push ecx
    c.ecx = R32(c.esi);  // 0067F81F mov ecx, [esi]
    c.eax = c.esp;  // 0067F821 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067F823 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0067F827 mov [eax], ecx
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 0067F829 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0067A560, 0x0067F832);  // 0067F82D call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067F832 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x924u)));  // 0067F837 mov cl, byte ptr [eax+0x924]
    c.esp = c.esp + 0x10u;  // 0067F83D add esp, 0x10
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_0067F6C0;  // 0067F842 jz 0x0067F6C0
loc_0067F848:
    W32(c.esp + 0x10u, c.ebx);  // 0067F848 mov [esp+0x10], ebx
    if (uint32_t(R8(c.eax + 0x862u)) != (c.ebx & 0xFF)) goto loc_0067FB7A;  // 0067F852 jnz 0x0067FB7A
    c.eax = R32(c.eax + 0x4u);  // 0067F858 mov eax, [eax+0x04]
    Push(c, 0xFCC71074u);  // 0067F85B push 0xFCC71074
    Push(c, c.eax);  // 0067F860 push eax
    CallAt(c, R32(0x9221A4u), 0x0067F867);  // 0067F861 call [0x009221A4]
    Push(c, 0x3F800000u);  // 0067F867 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0067F871);  // 0067F86C call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0067F871 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0067F874 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067F879 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067F882);  // 0067F87D call 0x0011EB50
    Push(c, 0x81467Cu);  // 0067F882 push 0x81467C
    c.ecx = c.esp + 0x1Cu;  // 0067F887 lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0x6u));  // 0067F88B mov byte ptr [esp+0x60], 0x06
    CallAt(c, 0x0011EB50, 0x0067F895);  // 0067F890 call 0x0011EB50
    Push(c, c.ebx);  // 0067F895 push ebx
    Push(c, c.ebx);  // 0067F896 push ebx
    c.edx = c.esp + 0x1Cu;  // 0067F897 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0067F89B push edx
    c.eax = c.esp + 0x24u;  // 0067F89C lea eax, [esp+0x24]
    Push(c, c.eax);  // 0067F8A0 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x7u));  // 0067F8A1 mov byte ptr [esp+0x6C], 0x07
    CallAt(c, R32(0x9221CCu), 0x0067F8AC);  // 0067F8A6 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067F8AC add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 0067F8AF cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebx;  // 0067F8B2 cmovz eax, ebx
    c.ecx = c.esp + 0x18u;  // 0067F8B5 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0067F8B9 mov [esp+0x10], eax
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 0067F8BD mov byte ptr [esp+0x5C], 0x06
    CallAt(c, 0x0011D640, 0x0067F8C7);  // 0067F8C2 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067F8C7 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0067F8CB mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0067F8D4);  // 0067F8CF call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0067F8D4 mov ecx, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 0067F8D8 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0067F8DB push ecx
    c.edx = c.esp + 0x4Cu;  // 0067F8DC lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0067F8E0 push edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0067F8E1 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0067F8E7 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0067F8ED movss [esp+0x40], xmm0
    CallAt(c, R32(0x922AB8u), 0x0067F8F9);  // 0067F8F3 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0067F8F9 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0067F8FB mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0067F8FF mov edx, [eax+0x04]
    c.ecx = R32(0x921F4Cu);  // 0067F902 mov ecx, [0x00921F4C]
    W32(c.esp + 0x48u, c.edx);  // 0067F908 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0067F90C mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0067F90F push 0x01
    W32(c.esp + 0x50u, c.eax);  // 0067F911 mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x8E8u);  // 0067F915 mov eax, [ecx+0x8E8]
    c.edx = c.esp + 0x3Cu;  // 0067F91B lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0067F91F push edx
    c.ecx = c.esp + 0x4Cu;  // 0067F920 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0067F924 push ecx
    Push(c, c.eax);  // 0067F925 push eax
    CallAt(c, R32(0x9226F8u), 0x0067F92C);  // 0067F926 call [0x009226F8]
    c.esp = c.esp + 0x18u;  // 0067F92C add esp, 0x18
    Push(c, 0x82DDA8u);  // 0067F92F push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067F934 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067F93D);  // 0067F938 call 0x0011EB50
    Push(c, 0x815214u);  // 0067F93D push 0x815214
    c.ecx = c.esp + 0x1Cu;  // 0067F942 lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0x8u));  // 0067F946 mov byte ptr [esp+0x60], 0x08
    CallAt(c, 0x0011EB50, 0x0067F950);  // 0067F94B call 0x0011EB50
    Push(c, c.ebx);  // 0067F950 push ebx
    Push(c, c.ebx);  // 0067F951 push ebx
    c.edx = c.esp + 0x1Cu;  // 0067F952 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0067F956 push edx
    c.eax = c.esp + 0x24u;  // 0067F957 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0067F95B push eax
    W8(c.esp + 0x6Cu, uint8_t(0x9u));  // 0067F95C mov byte ptr [esp+0x6C], 0x09
    CallAt(c, R32(0x9221CCu), 0x0067F967);  // 0067F961 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067F967 add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 0067F96A cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebx;  // 0067F96D cmovz eax, ebx
    W32(c.esp + 0x10u, c.eax);  // 0067F970 mov [esp+0x10], eax
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 0067F974 mov byte ptr [esp+0x5C], 0x08
    c.ecx = c.esp + 0x18u;  // 0067F979 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x0067F982);  // 0067F97D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067F982 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0067F986 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0067F98F);  // 0067F98A call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0067F98F mov ecx, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 0067F993 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0067F996 push ecx
    c.edx = c.esp + 0x4Cu;  // 0067F997 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0067F99B push edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0067F99C movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0067F9A2 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0067F9A8 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922AB8u), 0x0067F9B4);  // 0067F9AE call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0067F9B4 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0067F9B6 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0067F9BA mov edx, [eax+0x04]
    c.ecx = R32(0x921F4Cu);  // 0067F9BD mov ecx, [0x00921F4C]
    W32(c.esp + 0x3Cu, c.edx);  // 0067F9C3 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0067F9C7 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0067F9CA push 0x01
    W32(c.esp + 0x44u, c.eax);  // 0067F9CC mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0x854u);  // 0067F9D0 mov eax, [ecx+0x854]
    c.edx = c.esp + 0x48u;  // 0067F9D6 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0067F9DA push edx
    c.ecx = c.esp + 0x40u;  // 0067F9DB lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0067F9DF push ecx
    Push(c, c.eax);  // 0067F9E0 push eax
    CallAt(c, R32(0x9226F8u), 0x0067F9E7);  // 0067F9E1 call [0x009226F8]
    c.esp = c.esp + 0x18u;  // 0067F9E7 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0067F9EA push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067F9EF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067F9F8);  // 0067F9F3 call 0x0011EB50
    Push(c, 0x815208u);  // 0067F9F8 push 0x815208
    c.ecx = c.esp + 0x1Cu;  // 0067F9FD lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0xAu));  // 0067FA01 mov byte ptr [esp+0x60], 0x0A
    CallAt(c, 0x0011EB50, 0x0067FA0B);  // 0067FA06 call 0x0011EB50
    Push(c, c.ebx);  // 0067FA0B push ebx
    Push(c, c.ebx);  // 0067FA0C push ebx
    c.edx = c.esp + 0x1Cu;  // 0067FA0D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0067FA11 push edx
    c.eax = c.esp + 0x24u;  // 0067FA12 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0067FA16 push eax
    W8(c.esp + 0x6Cu, uint8_t(0xBu));  // 0067FA17 mov byte ptr [esp+0x6C], 0x0B
    CallAt(c, R32(0x9221CCu), 0x0067FA22);  // 0067FA1C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067FA22 add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 0067FA25 cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebx;  // 0067FA28 cmovz eax, ebx
    c.ecx = c.esp + 0x18u;  // 0067FA2B lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0067FA2F mov [esp+0x10], eax
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 0067FA33 mov byte ptr [esp+0x5C], 0x0A
    CallAt(c, 0x0011D640, 0x0067FA3D);  // 0067FA38 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067FA3D lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0067FA41 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0067FA4A);  // 0067FA45 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0067FA4A mov ecx, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 0067FA4E xorps xmm0, xmm0
    Push(c, c.ecx);  // 0067FA51 push ecx
    c.edx = c.esp + 0x4Cu;  // 0067FA52 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0067FA56 push edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0067FA57 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0067FA5D movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0067FA63 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922AB8u), 0x0067FA6F);  // 0067FA69 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0067FA6F mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0067FA71 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0067FA75 mov edx, [eax+0x04]
    c.ecx = R32(0x921F4Cu);  // 0067FA78 mov ecx, [0x00921F4C]
    W32(c.esp + 0x3Cu, c.edx);  // 0067FA7E mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0067FA82 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0067FA85 push 0x01
    W32(c.esp + 0x44u, c.eax);  // 0067FA87 mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0x840u);  // 0067FA8B mov eax, [ecx+0x840]
    c.edx = c.esp + 0x48u;  // 0067FA91 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0067FA95 push edx
    c.ecx = c.esp + 0x40u;  // 0067FA96 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0067FA9A push ecx
    Push(c, c.eax);  // 0067FA9B push eax
    CallAt(c, R32(0x9226F8u), 0x0067FAA2);  // 0067FA9C call [0x009226F8]
    c.esp = c.esp + 0x18u;  // 0067FAA2 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0067FAA5 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067FAAA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067FAB3);  // 0067FAAE call 0x0011EB50
    Push(c, 0x8151F8u);  // 0067FAB3 push 0x8151F8
    c.ecx = c.esp + 0x1Cu;  // 0067FAB8 lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0xCu));  // 0067FABC mov byte ptr [esp+0x60], 0x0C
    CallAt(c, 0x0011EB50, 0x0067FAC6);  // 0067FAC1 call 0x0011EB50
    Push(c, c.ebx);  // 0067FAC6 push ebx
    Push(c, c.ebx);  // 0067FAC7 push ebx
    c.edx = c.esp + 0x1Cu;  // 0067FAC8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0067FACC push edx
    c.eax = c.esp + 0x24u;  // 0067FACD lea eax, [esp+0x24]
    Push(c, c.eax);  // 0067FAD1 push eax
    W8(c.esp + 0x6Cu, uint8_t(0xDu));  // 0067FAD2 mov byte ptr [esp+0x6C], 0x0D
    CallAt(c, R32(0x9221CCu), 0x0067FADD);  // 0067FAD7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067FADD add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 0067FAE0 cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebx;  // 0067FAE3 cmovz eax, ebx
    c.ecx = c.esp + 0x18u;  // 0067FAE6 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0067FAEA mov [esp+0x10], eax
    W8(c.esp + 0x5Cu, uint8_t(0xCu));  // 0067FAEE mov byte ptr [esp+0x5C], 0x0C
    CallAt(c, 0x0011D640, 0x0067FAF8);  // 0067FAF3 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067FAF8 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0067FAFC mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0067FB05);  // 0067FB00 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0067FB05 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x900u);  // 0067FB0B mov eax, [ecx+0x900]
    Push(c, c.eax);  // 0067FB11 push eax
    CallAt(c, R32(0x922210u), 0x0067FB18);  // 0067FB12 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0067FB18 add esp, 0x04
    if (c.eax == 0) goto loc_0067FB7A;  // 0067FB1D jz 0x0067FB7A
    c.edx = R32(c.esp + 0x10u);  // 0067FB1F mov edx, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 0067FB23 xorps xmm0, xmm0
    Push(c, c.edx);  // 0067FB26 push edx
    c.eax = c.esp + 0x4Cu;  // 0067FB27 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0067FB2B push eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0067FB2C movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0067FB32 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0067FB38 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922AB8u), 0x0067FB44);  // 0067FB3E call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0067FB44 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0067FB46 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0067FB4A mov edx, [eax+0x04]
    c.ecx = R32(0x921F4Cu);  // 0067FB4D mov ecx, [0x00921F4C]
    W32(c.esp + 0x3Cu, c.edx);  // 0067FB53 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0067FB57 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0067FB5A push 0x01
    W32(c.esp + 0x44u, c.eax);  // 0067FB5C mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0x900u);  // 0067FB60 mov eax, [ecx+0x900]
    c.edx = c.esp + 0x48u;  // 0067FB66 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0067FB6A push edx
    c.ecx = c.esp + 0x40u;  // 0067FB6B lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0067FB6F push ecx
    Push(c, c.eax);  // 0067FB70 push eax
    CallAt(c, R32(0x9226F8u), 0x0067FB77);  // 0067FB71 call [0x009226F8]
    c.esp = c.esp + 0x18u;  // 0067FB77 add esp, 0x18
loc_0067FB7A:
    Push(c, 0x82DDA8u);  // 0067FB7A push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067FB7F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067FB88);  // 0067FB83 call 0x0011EB50
    Push(c, 0x81467Cu);  // 0067FB88 push 0x81467C
    c.ecx = c.esp + 0x1Cu;  // 0067FB8D lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0xEu));  // 0067FB91 mov byte ptr [esp+0x60], 0x0E
    CallAt(c, 0x0011EB50, 0x0067FB9B);  // 0067FB96 call 0x0011EB50
    Push(c, c.ebx);  // 0067FB9B push ebx
    Push(c, c.ebx);  // 0067FB9C push ebx
    c.edx = c.esp + 0x1Cu;  // 0067FB9D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0067FBA1 push edx
    c.eax = c.esp + 0x24u;  // 0067FBA2 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0067FBA6 push eax
    W8(c.esp + 0x6Cu, uint8_t(0xFu));  // 0067FBA7 mov byte ptr [esp+0x6C], 0x0F
    CallAt(c, R32(0x9221CCu), 0x0067FBB2);  // 0067FBAC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067FBB2 add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 0067FBB5 cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebx;  // 0067FBB8 cmovz eax, ebx
    c.ecx = c.esp + 0x18u;  // 0067FBBB lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0067FBBF mov [esp+0x10], eax
    W8(c.esp + 0x5Cu, uint8_t(0xEu));  // 0067FBC3 mov byte ptr [esp+0x5C], 0x0E
    CallAt(c, 0x0011D640, 0x0067FBCD);  // 0067FBC8 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067FBCD lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0067FBD1 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0067FBDA);  // 0067FBD5 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0067FBDA mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 0067FBE0 mov eax, [ecx+0x8E8]
    c.edx = c.esp + 0x10u;  // 0067FBE6 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0067FBEA push edx
    Push(c, c.eax);  // 0067FBEB push eax
    CallAt(c, R32(0x922688u), 0x0067FBF2);  // 0067FBEC call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0067FBF2 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0067FBF5 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067FBFA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067FC03);  // 0067FBFE call 0x0011EB50
    Push(c, 0x815214u);  // 0067FC03 push 0x815214
    c.ecx = c.esp + 0x1Cu;  // 0067FC08 lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0x10u));  // 0067FC0C mov byte ptr [esp+0x60], 0x10
    CallAt(c, 0x0011EB50, 0x0067FC16);  // 0067FC11 call 0x0011EB50
    Push(c, c.ebx);  // 0067FC16 push ebx
    Push(c, c.ebx);  // 0067FC17 push ebx
    c.eax = c.esp + 0x1Cu;  // 0067FC18 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0067FC1C push eax
    c.ecx = c.esp + 0x24u;  // 0067FC1D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0067FC21 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x11u));  // 0067FC22 mov byte ptr [esp+0x6C], 0x11
    CallAt(c, R32(0x9221CCu), 0x0067FC2D);  // 0067FC27 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067FC2D add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 0067FC30 cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebx;  // 0067FC33 cmovz eax, ebx
    c.ecx = c.esp + 0x18u;  // 0067FC36 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0067FC3A mov [esp+0x10], eax
    W8(c.esp + 0x5Cu, uint8_t(0x10u));  // 0067FC3E mov byte ptr [esp+0x5C], 0x10
    CallAt(c, 0x0011D640, 0x0067FC48);  // 0067FC43 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067FC48 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0067FC4C mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0067FC55);  // 0067FC50 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0067FC55 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 0067FC5B mov eax, [edx+0x854]
    c.ecx = c.esp + 0x10u;  // 0067FC61 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0067FC65 push ecx
    Push(c, c.eax);  // 0067FC66 push eax
    CallAt(c, R32(0x922688u), 0x0067FC6D);  // 0067FC67 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0067FC6D add esp, 0x08
    Push(c, 0x82DDA8u);  // 0067FC70 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067FC75 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067FC7E);  // 0067FC79 call 0x0011EB50
    Push(c, 0x815208u);  // 0067FC7E push 0x815208
    c.ecx = c.esp + 0x1Cu;  // 0067FC83 lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0x12u));  // 0067FC87 mov byte ptr [esp+0x60], 0x12
    CallAt(c, 0x0011EB50, 0x0067FC91);  // 0067FC8C call 0x0011EB50
    Push(c, c.ebx);  // 0067FC91 push ebx
    W8(c.esp + 0x60u, uint8_t(0x13u));  // 0067FC92 mov byte ptr [esp+0x60], 0x13
    Push(c, c.ebx);  // 0067FC97 push ebx
    c.edx = c.esp + 0x1Cu;  // 0067FC98 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0067FC9C push edx
    c.eax = c.esp + 0x24u;  // 0067FC9D lea eax, [esp+0x24]
    Push(c, c.eax);  // 0067FCA1 push eax
    CallAt(c, R32(0x9221CCu), 0x0067FCA8);  // 0067FCA2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067FCA8 add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 0067FCAB cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebx;  // 0067FCAE cmovz eax, ebx
    c.ecx = c.esp + 0x18u;  // 0067FCB1 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0067FCB5 mov [esp+0x10], eax
    W8(c.esp + 0x5Cu, uint8_t(0x12u));  // 0067FCB9 mov byte ptr [esp+0x5C], 0x12
    CallAt(c, 0x0011D640, 0x0067FCC3);  // 0067FCBE call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067FCC3 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0067FCC7 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0067FCD0);  // 0067FCCB call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0067FCD0 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x840u);  // 0067FCD6 mov eax, [ecx+0x840]
    c.edx = c.esp + 0x10u;  // 0067FCDC lea edx, [esp+0x10]
    Push(c, c.edx);  // 0067FCE0 push edx
    Push(c, c.eax);  // 0067FCE1 push eax
    CallAt(c, R32(0x922688u), 0x0067FCE8);  // 0067FCE2 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0067FCE8 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0067FCEB push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0067FCF0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0067FCF9);  // 0067FCF4 call 0x0011EB50
    Push(c, 0x8151F8u);  // 0067FCF9 push 0x8151F8
    c.ecx = c.esp + 0x1Cu;  // 0067FCFE lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0x14u));  // 0067FD02 mov byte ptr [esp+0x60], 0x14
    CallAt(c, 0x0011EB50, 0x0067FD0C);  // 0067FD07 call 0x0011EB50
    Push(c, c.ebx);  // 0067FD0C push ebx
    Push(c, c.ebx);  // 0067FD0D push ebx
    c.eax = c.esp + 0x1Cu;  // 0067FD0E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0067FD12 push eax
    c.ecx = c.esp + 0x24u;  // 0067FD13 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0067FD17 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x15u));  // 0067FD18 mov byte ptr [esp+0x6C], 0x15
    CallAt(c, R32(0x9221CCu), 0x0067FD23);  // 0067FD1D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067FD23 add esp, 0x10
    zf = c.eax == 0xFFFFFFFFu;  // 0067FD26 cmp eax, 0xFFFFFFFF
    if (zf) c.eax = c.ebx;  // 0067FD29 cmovz eax, ebx
    c.ecx = c.esp + 0x18u;  // 0067FD2C lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0067FD30 mov [esp+0x10], eax
    W8(c.esp + 0x5Cu, uint8_t(0x14u));  // 0067FD34 mov byte ptr [esp+0x5C], 0x14
    CallAt(c, 0x0011D640, 0x0067FD3E);  // 0067FD39 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0067FD3E lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0067FD42 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0067FD4B);  // 0067FD46 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0067FD4B mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0067FD51 mov eax, [edx+0x900]
    Push(c, c.eax);  // 0067FD57 push eax
    CallAt(c, R32(0x922210u), 0x0067FD5E);  // 0067FD58 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0067FD5E add esp, 0x04
    if (c.eax != 0) {  // 0067FD63 jz 0x0067FD7F
        c.eax = R32(0x921F4Cu);  // 0067FD65 mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x900u);  // 0067FD6A mov eax, [eax+0x900]
        c.ecx = c.esp + 0x10u;  // 0067FD70 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0067FD74 push ecx
        Push(c, c.eax);  // 0067FD75 push eax
        CallAt(c, R32(0x922688u), 0x0067FD7C);  // 0067FD76 call [0x00922688]
        c.esp = c.esp + 0x8u;  // 0067FD7C add esp, 0x08
    }
    c.eax = R32(c.esp + 0x24u);  // 0067FD7F mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 0067FD85 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    if (ua != ub) {  // 0067FD8D jz 0x0067FD98
        Push(c, c.eax);  // 0067FD8F push eax
        CallAt(c, 0x002F5E10, 0x0067FD95);  // 0067FD90 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067FD95 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x54u);  // 0067FD98 mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 0067FD9C pop edi
    c.esi = Pop(c);  // 0067FD9D pop esi
    c.ebp = Pop(c);  // 0067FD9E pop ebp
    W32(c.fs_base, c.ecx);  // 0067FD9F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067FDA6 pop ebx
    c.esp = c.esp + 0x50u;  // 0067FDA7 add esp, 0x50
    return Ret(c);  // 0067FDAA ret
}

// BroLvl_troina_EndOn_WaitOnObject_e6_church_front_1 (00680370): calls the script interface's Scr_EndOn, Scr_WaitOnObject, Scr_WaitTill, Scr_GetEntArray ("e6_church_front_1"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetGroupname ("e6_church_front_1_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_GetEntArray ("e6_church_front_2"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetGroupname ("e6_church_front_2_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_GetEntArray ("event6_grp_6a"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetGroupname ("event6_grp_6a_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_GetEntArray ("event6_grp_6b"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetGroupname ("event6_grp_6b_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_GetEntArray ("event6_grp_6c"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetGroupname ("event6_grp_6c_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's ScrSentient_SetFloat_18, Scr_WaitOnObject, Scr_GetEntArray ("event6_grp_6d"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetGroupname ("event6_grp_6d_guys"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's ScrSentient_SetFloat_18, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_troina_WaitLoop_67A560 ("church_1_germans_dead", "event6_grp_6d_guys"), the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0xFFFFFFFF, 0xFCC71074, 0x3E800000, 0x42000000, 0x3EB33333); sets to 1 the byte +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_EndOn_WaitOnObject_e6_church_front_1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00680370 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00680376 push 0xFFFFFFFF
    Push(c, 0x35AB57u);  // 00680378 push 0x35AB57
    Push(c, c.eax);  // 0068037D push eax
    c.eax = R32(0x921F4Cu);  // 0068037E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 00680383 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0068038A sub esp, 0x14
    Push(c, c.ebx);  // 0068038D push ebx
    Push(c, c.ebp);  // 0068038E push ebp
    c.ebx = 0u;  // 0068038F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 00680393 push esi
    Push(c, c.edi);  // 00680394 push edi
    if (ua != ub) {  // 00680395 jz 0x0068039C
        c.eax = c.eax + 0x4u;  // 00680397 add eax, 0x04
        goto loc_0068039E;  // 0068039A jmp 0x0068039E
    }
    c.eax = 0u;  // 0068039C xor eax, eax
loc_0068039E:
    c.eax = R32(c.eax);  // 0068039E mov eax, [eax]
    Push(c, 0xFCC71074u);  // 006803A0 push 0xFCC71074
    Push(c, c.eax);  // 006803A5 push eax
    CallAt(c, R32(0x922188u), 0x006803AC);  // 006803A6 call [0x00922188]
    W32(c.esp + 0x20u, c.ebx);  // 006803AC mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006803B0 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006803B4 mov [esp+0x28], ebx
    c.eax = R32(0x921F4Cu);  // 006803B8 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8ECu);  // 006803BD mov ecx, [eax+0x8EC]
    Push(c, c.ecx);  // 006803C3 push ecx
    W32(c.esp + 0x38u, c.ebx);  // 006803C4 mov [esp+0x38], ebx
    CallAt(c, 0x0011E780, 0x006803CD);  // 006803C8 call 0x0011E780
    c.eax = R32(0x921F4Cu);  // 006803CD mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x93Du)));  // 006803D2 mov cl, byte ptr [eax+0x93D]
    c.esp = c.esp + 0xCu;  // 006803D8 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 006803DD jnz 0x006803F9
        c.edx = R32(c.eax + 0x4u);  // 006803DF mov edx, [eax+0x04]
        c.ecx = 0x87B1517Eu;  // 006803E2 mov ecx, 0x87B1517E
        Push(c, c.ecx);  // 006803E7 push ecx
        Push(c, c.ecx);  // 006803E8 push ecx
        c.ecx = c.esp;  // 006803E9 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006803EB mov [esp+0x18], esp
        W32(c.ecx, c.edx);  // 006803EF mov [ecx], edx
        CallAt(c, 0x0011E570, 0x006803F6);  // 006803F1 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006803F6 add esp, 0x08
    }
    Push(c, 0x815398u);  // 006803F9 push 0x815398
    c.ecx = c.esp + 0x14u;  // 006803FE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00680407);  // 00680402 call 0x0011EB50
    Push(c, c.ebx);  // 00680407 push ebx
    c.ecx = c.esp + 0x1Cu;  // 00680408 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0068040C push ecx
    c.eax = 0x2D36ED4Eu;  // 0068040D mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00680412 push eax
    c.edx = c.esp + 0x1Cu;  // 00680413 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00680417 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00680418 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011F5D0, 0x00680422);  // 0068041D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00680422 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00680425 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00680429 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00680432);  // 0068042D call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 00680432 mov eax, [esp+0x20]
    c.ecx = 0u;  // 00680436 xor ecx, ecx
    c.edi = 0u;  // 00680438 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0068043C setnle cl
    c.ebp = 0x67CA80u;  // 0068043F mov ebp, 0x67CA80
    if (c.ecx == c.ebx) goto loc_00680521;  // 00680446 jz 0x00680521
    c.esp = c.esp;  // 0068044C lea esp, [esp]
loc_00680450:
    if (c.edi < c.eax) {  // 00680452 jnb 0x0068045D
        c.eax = R32(c.esp + 0x18u);  // 00680454 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi * 4;  // 00680458 lea eax, [eax+edi*4]
        goto loc_00680475;  // 0068045B jmp 0x00680475
    }
    c.eax = c.edi + 0x1u;  // 0068045D lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00680460 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00680463 push ecx
    Push(c, c.eax);  // 00680464 push eax
    c.ecx = c.esp + 0x20u;  // 00680465 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0068046E);  // 00680469 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0068046E mov edx, [esp+0x18]
    c.eax = c.edx + c.edi * 4;  // 00680472 lea eax, [edx+edi*4]
loc_00680475:
    c.eax = R32(c.eax);  // 00680475 mov eax, [eax]
    Push(c, c.ebx);  // 00680477 push ebx
    Push(c, c.eax);  // 00680478 push eax
    CallAt(c, R32(0x922520u), 0x0068047F);  // 00680479 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0068047F add esp, 0x08
    Push(c, 0x814654u);  // 00680482 push 0x814654
    c.ecx = c.esp + 0x14u;  // 00680487 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0068048B mov esi, eax
    CallAt(c, 0x0011EB50, 0x00680492);  // 0068048D call 0x0011EB50
    Push(c, c.ecx);  // 00680492 push ecx
    c.eax = c.esp + 0x14u;  // 00680493 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00680497 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00680499 mov [esp+0x18], esp
    Push(c, c.eax);  // 0068049D push eax
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 0068049E mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D5E0, 0x006804A8);  // 006804A3 call 0x0011D5E0
    Push(c, c.esi);  // 006804A8 push esi
    CallAt(c, R32(0x922C1Cu), 0x006804AF);  // 006804A9 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 006804AF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006804B2 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006804B6 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006804BF);  // 006804BA call 0x0011D640
    Push(c, c.ebx);  // 006804BF push ebx
    Push(c, c.esi);  // 006804C0 push esi
    CallAt(c, R32(0x922D24u), 0x006804C7);  // 006804C1 call [0x00922D24]
    Push(c, 0x3E800000u);  // 006804C7 push 0x3E800000
    Push(c, c.esi);  // 006804CC push esi
    CallAt(c, R32(0x922C5Cu), 0x006804D3);  // 006804CD call [0x00922C5C]
    Push(c, 0x42000000u);  // 006804D3 push 0x42000000
    Push(c, c.esi);  // 006804D8 push esi
    CallAt(c, R32(0x922DF4u), 0x006804DF);  // 006804D9 call [0x00922DF4]
    Push(c, 0xCu);  // 006804DF push 0x0C
    CallAt(c, R32(0x922928u), 0x006804E7);  // 006804E1 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006804E7 add esp, 0x1C
    if (c.eax != c.ebx) {  // 006804EC jz 0x006804FC
        W32(c.eax, 0x7F5BA0u);  // 006804EE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 006804F4 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 006804F7 mov [eax+0x08], esi
        goto loc_006804FE;  // 006804FA jmp 0x006804FE
    }
    c.eax = 0u;  // 006804FC xor eax, eax
loc_006804FE:
    Push(c, c.ebx);  // 006804FE push ebx
    Push(c, c.eax);  // 006804FF push eax
    Push(c, c.esi);  // 00680500 push esi
    Push(c, c.ebx);  // 00680501 push ebx
    Push(c, c.ebx);  // 00680502 push ebx
    Push(c, c.ebx);  // 00680503 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068050A);  // 00680504 call [0x0092216C]
    c.eax = R32(c.esp + 0x38u);  // 0068050A mov eax, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 0068050E add esp, 0x18
    c.edi = c.edi + 1u;  // 00680511 inc edi
    c.ecx = 0u;  // 00680512 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 00680516 setl cl
    if (c.ecx != c.ebx) goto loc_00680450;  // 0068051B jnz 0x00680450
loc_00680521:
    c.ecx = R32(0x921F4Cu);  // 00680521 mov ecx, [0x00921F4C]
    if (uint32_t(R8(c.ecx + 0x850u)) == (c.ebx & 0xFF)) {  // 0068052D jnz 0x00680549
        c.eax = 0x87B1517Du;  // 0068052F mov eax, 0x87B1517D
        Push(c, c.eax);  // 00680534 push eax
        Push(c, c.ecx);  // 00680535 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 00680536 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 00680539 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0068053B mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 0068053F mov [eax], ecx
        CallAt(c, 0x0011E570, 0x00680546);  // 00680541 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00680546 add esp, 0x08
    }
    Push(c, 0x815384u);  // 00680549 push 0x815384
    c.ecx = c.esp + 0x14u;  // 0068054E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00680557);  // 00680552 call 0x0011EB50
    Push(c, c.ebx);  // 00680557 push ebx
    c.edx = c.esp + 0x1Cu;  // 00680558 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0068055C push edx
    c.eax = 0x2D36ED4Eu;  // 0068055D mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00680562 push eax
    c.eax = c.esp + 0x1Cu;  // 00680563 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00680567 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00680568 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011F5D0, 0x00680572);  // 0068056D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00680572 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00680575 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00680579 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00680582);  // 0068057D call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00680582 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00680586 xor eax, eax
    c.edi = 0u;  // 00680588 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0068058C setnle al
    if (c.eax == c.ebx) goto loc_00680668;  // 00680591 jz 0x00680668
loc_00680597:
    if (c.edi < c.ecx) {  // 00680599 jnb 0x006805A4
        c.ecx = R32(c.esp + 0x18u);  // 0068059B mov ecx, [esp+0x18]
        c.eax = c.ecx + c.edi * 4;  // 0068059F lea eax, [ecx+edi*4]
        goto loc_006805BC;  // 006805A2 jmp 0x006805BC
    }
    c.eax = c.edi + 0x1u;  // 006805A4 lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 006805A7 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006805AA push edx
    Push(c, c.eax);  // 006805AB push eax
    c.ecx = c.esp + 0x20u;  // 006805AC lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006805B5);  // 006805B0 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006805B5 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi * 4;  // 006805B9 lea eax, [eax+edi*4]
loc_006805BC:
    c.eax = R32(c.eax);  // 006805BC mov eax, [eax]
    Push(c, c.ebx);  // 006805BE push ebx
    Push(c, c.eax);  // 006805BF push eax
    CallAt(c, R32(0x922520u), 0x006805C6);  // 006805C0 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006805C6 add esp, 0x08
    Push(c, 0x81463Cu);  // 006805C9 push 0x81463C
    c.ecx = c.esp + 0x14u;  // 006805CE lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006805D2 mov esi, eax
    CallAt(c, 0x0011EB50, 0x006805D9);  // 006805D4 call 0x0011EB50
    Push(c, c.ecx);  // 006805D9 push ecx
    c.edx = c.esp + 0x14u;  // 006805DA lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006805DE mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006805E0 mov [esp+0x18], esp
    Push(c, c.edx);  // 006805E4 push edx
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 006805E5 mov byte ptr [esp+0x34], 0x04
    CallAt(c, 0x0011D5E0, 0x006805EF);  // 006805EA call 0x0011D5E0
    Push(c, c.esi);  // 006805EF push esi
    CallAt(c, R32(0x922C1Cu), 0x006805F6);  // 006805F0 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 006805F6 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006805F9 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006805FD mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00680606);  // 00680601 call 0x0011D640
    Push(c, c.ebx);  // 00680606 push ebx
    Push(c, c.esi);  // 00680607 push esi
    CallAt(c, R32(0x922D24u), 0x0068060E);  // 00680608 call [0x00922D24]
    Push(c, 0x3E800000u);  // 0068060E push 0x3E800000
    Push(c, c.esi);  // 00680613 push esi
    CallAt(c, R32(0x922C5Cu), 0x0068061A);  // 00680614 call [0x00922C5C]
    Push(c, 0x42000000u);  // 0068061A push 0x42000000
    Push(c, c.esi);  // 0068061F push esi
    CallAt(c, R32(0x922DF4u), 0x00680626);  // 00680620 call [0x00922DF4]
    Push(c, 0xCu);  // 00680626 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068062E);  // 00680628 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0068062E add esp, 0x1C
    if (c.eax != c.ebx) {  // 00680633 jz 0x00680643
        W32(c.eax, 0x7F5BA0u);  // 00680635 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 0068063B mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0068063E mov [eax+0x08], esi
        goto loc_00680645;  // 00680641 jmp 0x00680645
    }
    c.eax = 0u;  // 00680643 xor eax, eax
loc_00680645:
    Push(c, c.ebx);  // 00680645 push ebx
    Push(c, c.eax);  // 00680646 push eax
    Push(c, c.esi);  // 00680647 push esi
    Push(c, c.ebx);  // 00680648 push ebx
    Push(c, c.ebx);  // 00680649 push ebx
    Push(c, c.ebx);  // 0068064A push ebx
    CallAt(c, R32(0x92216Cu), 0x00680651);  // 0068064B call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 00680651 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00680655 add esp, 0x18
    c.edi = c.edi + 1u;  // 00680658 inc edi
    c.eax = 0u;  // 00680659 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 0068065D setl al
    if (c.eax != c.ebx) goto loc_00680597;  // 00680662 jnz 0x00680597
loc_00680668:
    c.ecx = R32(0x921F4Cu);  // 00680668 mov ecx, [0x00921F4C]
    if (uint32_t(R8(c.ecx + 0x911u)) == (c.ebx & 0xFF)) {  // 00680674 jnz 0x00680690
        c.eax = 0xE7CBD229u;  // 00680676 mov eax, 0xE7CBD229
        Push(c, c.eax);  // 0068067B push eax
        Push(c, c.ecx);  // 0068067C push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0068067D mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 00680680 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00680682 mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 00680686 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0068068D);  // 00680688 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0068068D add esp, 0x08
    }
    Push(c, 0x815374u);  // 00680690 push 0x815374
    c.ecx = c.esp + 0x14u;  // 00680695 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068069E);  // 00680699 call 0x0011EB50
    Push(c, c.ebx);  // 0068069E push ebx
    c.edx = c.esp + 0x1Cu;  // 0068069F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006806A3 push edx
    c.eax = 0x2D36ED4Eu;  // 006806A4 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006806A9 push eax
    c.eax = c.esp + 0x1Cu;  // 006806AA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006806AE push eax
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 006806AF mov byte ptr [esp+0x3C], 0x05
    CallAt(c, 0x0011F5D0, 0x006806B9);  // 006806B4 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006806B9 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006806BC lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006806C0 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006806C9);  // 006806C4 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 006806C9 mov ecx, [esp+0x20]
    c.eax = 0u;  // 006806CD xor eax, eax
    c.edi = 0u;  // 006806CF xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006806D3 setnle al
    if (c.eax == c.ebx) goto loc_006807B1;  // 006806D8 jz 0x006807B1
    c.edi = c.edi;  // 006806DE mov edi, edi
loc_006806E0:
    if (c.edi < c.ecx) {  // 006806E2 jnb 0x006806ED
        c.ecx = R32(c.esp + 0x18u);  // 006806E4 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.edi * 4;  // 006806E8 lea eax, [ecx+edi*4]
        goto loc_00680705;  // 006806EB jmp 0x00680705
    }
    c.eax = c.edi + 0x1u;  // 006806ED lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 006806F0 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006806F3 push edx
    Push(c, c.eax);  // 006806F4 push eax
    c.ecx = c.esp + 0x20u;  // 006806F5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006806FE);  // 006806F9 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006806FE mov eax, [esp+0x18]
    c.eax = c.eax + c.edi * 4;  // 00680702 lea eax, [eax+edi*4]
loc_00680705:
    c.eax = R32(c.eax);  // 00680705 mov eax, [eax]
    Push(c, c.ebx);  // 00680707 push ebx
    Push(c, c.eax);  // 00680708 push eax
    CallAt(c, R32(0x922520u), 0x0068070F);  // 00680709 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0068070F add esp, 0x08
    Push(c, 0x814628u);  // 00680712 push 0x814628
    c.ecx = c.esp + 0x14u;  // 00680717 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0068071B mov esi, eax
    CallAt(c, 0x0011EB50, 0x00680722);  // 0068071D call 0x0011EB50
    Push(c, c.ecx);  // 00680722 push ecx
    c.edx = c.esp + 0x14u;  // 00680723 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00680727 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00680729 mov [esp+0x18], esp
    Push(c, c.edx);  // 0068072D push edx
    W8(c.esp + 0x34u, uint8_t(0x6u));  // 0068072E mov byte ptr [esp+0x34], 0x06
    CallAt(c, 0x0011D5E0, 0x00680738);  // 00680733 call 0x0011D5E0
    Push(c, c.esi);  // 00680738 push esi
    CallAt(c, R32(0x922C1Cu), 0x0068073F);  // 00680739 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0068073F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00680742 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00680746 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0068074F);  // 0068074A call 0x0011D640
    Push(c, c.ebx);  // 0068074F push ebx
    Push(c, c.esi);  // 00680750 push esi
    CallAt(c, R32(0x922D24u), 0x00680757);  // 00680751 call [0x00922D24]
    Push(c, 0x3E800000u);  // 00680757 push 0x3E800000
    Push(c, c.esi);  // 0068075C push esi
    CallAt(c, R32(0x922C5Cu), 0x00680763);  // 0068075D call [0x00922C5C]
    Push(c, 0x42000000u);  // 00680763 push 0x42000000
    Push(c, c.esi);  // 00680768 push esi
    CallAt(c, R32(0x922DF4u), 0x0068076F);  // 00680769 call [0x00922DF4]
    Push(c, 0xCu);  // 0068076F push 0x0C
    CallAt(c, R32(0x922928u), 0x00680777);  // 00680771 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00680777 add esp, 0x1C
    if (c.eax != c.ebx) {  // 0068077C jz 0x0068078C
        W32(c.eax, 0x7F5BA0u);  // 0068077E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00680784 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00680787 mov [eax+0x08], esi
        goto loc_0068078E;  // 0068078A jmp 0x0068078E
    }
    c.eax = 0u;  // 0068078C xor eax, eax
loc_0068078E:
    Push(c, c.ebx);  // 0068078E push ebx
    Push(c, c.eax);  // 0068078F push eax
    Push(c, c.esi);  // 00680790 push esi
    Push(c, c.ebx);  // 00680791 push ebx
    Push(c, c.ebx);  // 00680792 push ebx
    Push(c, c.ebx);  // 00680793 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068079A);  // 00680794 call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 0068079A mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 0068079E add esp, 0x18
    c.edi = c.edi + 1u;  // 006807A1 inc edi
    c.eax = 0u;  // 006807A2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 006807A6 setl al
    if (c.eax != c.ebx) goto loc_006806E0;  // 006807AB jnz 0x006806E0
loc_006807B1:
    c.ecx = R32(0x921F4Cu);  // 006807B1 mov ecx, [0x00921F4C]
    if (uint32_t(R8(c.ecx + 0x8D8u)) == (c.ebx & 0xFF)) {  // 006807BD jnz 0x006807D9
        c.eax = 0x526FE2Bu;  // 006807BF mov eax, 0x526FE2B
        Push(c, c.eax);  // 006807C4 push eax
        Push(c, c.ecx);  // 006807C5 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 006807C6 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 006807C9 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 006807CB mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 006807CF mov [eax], ecx
        CallAt(c, 0x0011E570, 0x006807D6);  // 006807D1 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006807D6 add esp, 0x08
    }
    Push(c, 0x815364u);  // 006807D9 push 0x815364
    c.ecx = c.esp + 0x14u;  // 006807DE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006807E7);  // 006807E2 call 0x0011EB50
    Push(c, c.ebx);  // 006807E7 push ebx
    c.edx = c.esp + 0x1Cu;  // 006807E8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006807EC push edx
    c.eax = 0x2D36ED4Eu;  // 006807ED mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006807F2 push eax
    c.eax = c.esp + 0x1Cu;  // 006807F3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006807F7 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 006807F8 mov byte ptr [esp+0x3C], 0x07
    CallAt(c, 0x0011F5D0, 0x00680802);  // 006807FD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00680802 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00680805 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00680809 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00680812);  // 0068080D call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00680812 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00680816 xor eax, eax
    c.edi = 0u;  // 00680818 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0068081C setnle al
    if (c.eax == c.ebx) goto loc_006808F8;  // 00680821 jz 0x006808F8
loc_00680827:
    if (c.edi < c.ecx) {  // 00680829 jnb 0x00680834
        c.ecx = R32(c.esp + 0x18u);  // 0068082B mov ecx, [esp+0x18]
        c.eax = c.ecx + c.edi * 4;  // 0068082F lea eax, [ecx+edi*4]
        goto loc_0068084C;  // 00680832 jmp 0x0068084C
    }
    c.eax = c.edi + 0x1u;  // 00680834 lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 00680837 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0068083A push edx
    Push(c, c.eax);  // 0068083B push eax
    c.ecx = c.esp + 0x20u;  // 0068083C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00680845);  // 00680840 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00680845 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi * 4;  // 00680849 lea eax, [eax+edi*4]
loc_0068084C:
    c.eax = R32(c.eax);  // 0068084C mov eax, [eax]
    Push(c, c.ebx);  // 0068084E push ebx
    Push(c, c.eax);  // 0068084F push eax
    CallAt(c, R32(0x922520u), 0x00680856);  // 00680850 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00680856 add esp, 0x08
    Push(c, 0x814614u);  // 00680859 push 0x814614
    c.ecx = c.esp + 0x14u;  // 0068085E lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00680862 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00680869);  // 00680864 call 0x0011EB50
    Push(c, c.ecx);  // 00680869 push ecx
    c.edx = c.esp + 0x14u;  // 0068086A lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0068086E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00680870 mov [esp+0x18], esp
    Push(c, c.edx);  // 00680874 push edx
    W8(c.esp + 0x34u, uint8_t(0x8u));  // 00680875 mov byte ptr [esp+0x34], 0x08
    CallAt(c, 0x0011D5E0, 0x0068087F);  // 0068087A call 0x0011D5E0
    Push(c, c.esi);  // 0068087F push esi
    CallAt(c, R32(0x922C1Cu), 0x00680886);  // 00680880 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00680886 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00680889 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0068088D mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00680896);  // 00680891 call 0x0011D640
    Push(c, c.ebx);  // 00680896 push ebx
    Push(c, c.esi);  // 00680897 push esi
    CallAt(c, R32(0x922D24u), 0x0068089E);  // 00680898 call [0x00922D24]
    Push(c, 0x3EB33333u);  // 0068089E push 0x3EB33333
    Push(c, c.esi);  // 006808A3 push esi
    CallAt(c, R32(0x922C5Cu), 0x006808AA);  // 006808A4 call [0x00922C5C]
    Push(c, 0x42000000u);  // 006808AA push 0x42000000
    Push(c, c.esi);  // 006808AF push esi
    CallAt(c, R32(0x922DF4u), 0x006808B6);  // 006808B0 call [0x00922DF4]
    Push(c, 0xCu);  // 006808B6 push 0x0C
    CallAt(c, R32(0x922928u), 0x006808BE);  // 006808B8 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006808BE add esp, 0x1C
    if (c.eax != c.ebx) {  // 006808C3 jz 0x006808D3
        W32(c.eax, 0x7F5BA0u);  // 006808C5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 006808CB mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 006808CE mov [eax+0x08], esi
        goto loc_006808D5;  // 006808D1 jmp 0x006808D5
    }
    c.eax = 0u;  // 006808D3 xor eax, eax
loc_006808D5:
    Push(c, c.ebx);  // 006808D5 push ebx
    Push(c, c.eax);  // 006808D6 push eax
    Push(c, c.esi);  // 006808D7 push esi
    Push(c, c.ebx);  // 006808D8 push ebx
    Push(c, c.ebx);  // 006808D9 push ebx
    Push(c, c.ebx);  // 006808DA push ebx
    CallAt(c, R32(0x92216Cu), 0x006808E1);  // 006808DB call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 006808E1 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 006808E5 add esp, 0x18
    c.edi = c.edi + 1u;  // 006808E8 inc edi
    c.eax = 0u;  // 006808E9 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 006808ED setl al
    if (c.eax != c.ebx) goto loc_00680827;  // 006808F2 jnz 0x00680827
loc_006808F8:
    c.ecx = R32(0x921F4Cu);  // 006808F8 mov ecx, [0x00921F4C]
    if (uint32_t(R8(c.ecx + 0x885u)) == (c.ebx & 0xFF)) {  // 00680904 jnz 0x00680920
        c.eax = 0x526FE2Au;  // 00680906 mov eax, 0x526FE2A
        Push(c, c.eax);  // 0068090B push eax
        Push(c, c.ecx);  // 0068090C push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0068090D mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 00680910 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00680912 mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 00680916 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0068091D);  // 00680918 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0068091D add esp, 0x08
    }
    Push(c, 0x815354u);  // 00680920 push 0x815354
    c.ecx = c.esp + 0x14u;  // 00680925 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068092E);  // 00680929 call 0x0011EB50
    Push(c, c.ebx);  // 0068092E push ebx
    c.edx = c.esp + 0x1Cu;  // 0068092F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00680933 push edx
    c.eax = 0x2D36ED4Eu;  // 00680934 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00680939 push eax
    c.eax = c.esp + 0x1Cu;  // 0068093A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068093E push eax
    W8(c.esp + 0x3Cu, uint8_t(0x9u));  // 0068093F mov byte ptr [esp+0x3C], 0x09
    CallAt(c, 0x0011F5D0, 0x00680949);  // 00680944 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00680949 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0068094C lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00680950 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00680959);  // 00680954 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00680959 mov ecx, [esp+0x20]
    c.eax = 0u;  // 0068095D xor eax, eax
    c.edi = 0u;  // 0068095F xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00680963 setnle al
    if (c.eax == c.ebx) goto loc_00680A16;  // 00680968 jz 0x00680A16
    c.edi = c.edi;  // 0068096E mov edi, edi
loc_00680970:
    if (c.edi < c.ecx) {  // 00680972 jnb 0x0068097D
        c.ecx = R32(c.esp + 0x18u);  // 00680974 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.edi * 4;  // 00680978 lea eax, [ecx+edi*4]
        goto loc_00680995;  // 0068097B jmp 0x00680995
    }
    c.eax = c.edi + 0x1u;  // 0068097D lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 00680980 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00680983 push edx
    Push(c, c.eax);  // 00680984 push eax
    c.ecx = c.esp + 0x20u;  // 00680985 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0068098E);  // 00680989 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0068098E mov eax, [esp+0x18]
    c.eax = c.eax + c.edi * 4;  // 00680992 lea eax, [eax+edi*4]
loc_00680995:
    c.eax = R32(c.eax);  // 00680995 mov eax, [eax]
    Push(c, c.ebx);  // 00680997 push ebx
    Push(c, c.eax);  // 00680998 push eax
    CallAt(c, R32(0x922520u), 0x0068099F);  // 00680999 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0068099F add esp, 0x08
    Push(c, 0x814600u);  // 006809A2 push 0x814600
    c.ecx = c.esp + 0x14u;  // 006809A7 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006809AB mov esi, eax
    CallAt(c, 0x0011EB50, 0x006809B2);  // 006809AD call 0x0011EB50
    Push(c, c.ecx);  // 006809B2 push ecx
    c.edx = c.esp + 0x14u;  // 006809B3 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006809B7 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006809B9 mov [esp+0x18], esp
    Push(c, c.edx);  // 006809BD push edx
    W8(c.esp + 0x34u, uint8_t(0xAu));  // 006809BE mov byte ptr [esp+0x34], 0x0A
    CallAt(c, 0x0011D5E0, 0x006809C8);  // 006809C3 call 0x0011D5E0
    Push(c, c.esi);  // 006809C8 push esi
    CallAt(c, R32(0x922C1Cu), 0x006809CF);  // 006809C9 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 006809CF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006809D2 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006809D6 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006809DF);  // 006809DA call 0x0011D640
    Push(c, c.ebx);  // 006809DF push ebx
    Push(c, c.esi);  // 006809E0 push esi
    CallAt(c, R32(0x922D24u), 0x006809E7);  // 006809E1 call [0x00922D24]
    Push(c, 0x3EB33333u);  // 006809E7 push 0x3EB33333
    Push(c, c.esi);  // 006809EC push esi
    CallAt(c, R32(0x922C5Cu), 0x006809F3);  // 006809ED call [0x00922C5C]
    Push(c, 0x42000000u);  // 006809F3 push 0x42000000
    Push(c, c.esi);  // 006809F8 push esi
    CallAt(c, R32(0x922DF4u), 0x006809FF);  // 006809F9 call [0x00922DF4]
    c.ecx = R32(c.esp + 0x38u);  // 006809FF mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00680A03 add esp, 0x18
    c.edi = c.edi + 1u;  // 00680A06 inc edi
    c.eax = 0u;  // 00680A07 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 00680A0B setl al
    if (c.eax != c.ebx) goto loc_00680970;  // 00680A10 jnz 0x00680970
loc_00680A16:
    c.eax = R32(0x921F4Cu);  // 00680A16 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x914u);  // 00680A1B mov ecx, [eax+0x914]
    Push(c, c.ecx);  // 00680A21 push ecx
    CallAt(c, 0x0011E780, 0x00680A27);  // 00680A22 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 00680A27 add esp, 0x04
    Push(c, 0x815344u);  // 00680A2A push 0x815344
    c.ecx = c.esp + 0x14u;  // 00680A2F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00680A38);  // 00680A33 call 0x0011EB50
    Push(c, c.ebx);  // 00680A38 push ebx
    c.edx = c.esp + 0x1Cu;  // 00680A39 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00680A3D push edx
    c.eax = 0x2D36ED4Eu;  // 00680A3E mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00680A43 push eax
    c.eax = c.esp + 0x1Cu;  // 00680A44 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00680A48 push eax
    W8(c.esp + 0x3Cu, uint8_t(0xBu));  // 00680A49 mov byte ptr [esp+0x3C], 0x0B
    CallAt(c, 0x0011F5D0, 0x00680A53);  // 00680A4E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00680A53 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00680A56 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00680A5A mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00680A63);  // 00680A5E call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00680A63 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00680A67 xor eax, eax
    c.edi = 0u;  // 00680A69 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00680A6D setnle al
    if (c.eax == c.ebx) goto loc_00680B1E;  // 00680A72 jz 0x00680B1E
loc_00680A78:
    if (c.edi < c.ecx) {  // 00680A7A jnb 0x00680A85
        c.ecx = R32(c.esp + 0x18u);  // 00680A7C mov ecx, [esp+0x18]
        c.eax = c.ecx + c.edi * 4;  // 00680A80 lea eax, [ecx+edi*4]
        goto loc_00680A9D;  // 00680A83 jmp 0x00680A9D
    }
    c.eax = c.edi + 0x1u;  // 00680A85 lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 00680A88 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00680A8B push edx
    Push(c, c.eax);  // 00680A8C push eax
    c.ecx = c.esp + 0x20u;  // 00680A8D lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00680A96);  // 00680A91 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00680A96 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi * 4;  // 00680A9A lea eax, [eax+edi*4]
loc_00680A9D:
    c.eax = R32(c.eax);  // 00680A9D mov eax, [eax]
    Push(c, c.ebx);  // 00680A9F push ebx
    Push(c, c.eax);  // 00680AA0 push eax
    CallAt(c, R32(0x922520u), 0x00680AA7);  // 00680AA1 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00680AA7 add esp, 0x08
    Push(c, 0x8145ECu);  // 00680AAA push 0x8145EC
    c.ecx = c.esp + 0x14u;  // 00680AAF lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00680AB3 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00680ABA);  // 00680AB5 call 0x0011EB50
    Push(c, c.ecx);  // 00680ABA push ecx
    c.edx = c.esp + 0x14u;  // 00680ABB lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00680ABF mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00680AC1 mov [esp+0x18], esp
    Push(c, c.edx);  // 00680AC5 push edx
    W8(c.esp + 0x34u, uint8_t(0xCu));  // 00680AC6 mov byte ptr [esp+0x34], 0x0C
    CallAt(c, 0x0011D5E0, 0x00680AD0);  // 00680ACB call 0x0011D5E0
    Push(c, c.esi);  // 00680AD0 push esi
    CallAt(c, R32(0x922C1Cu), 0x00680AD7);  // 00680AD1 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00680AD7 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00680ADA lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00680ADE mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00680AE7);  // 00680AE2 call 0x0011D640
    Push(c, c.ebx);  // 00680AE7 push ebx
    Push(c, c.esi);  // 00680AE8 push esi
    CallAt(c, R32(0x922D24u), 0x00680AEF);  // 00680AE9 call [0x00922D24]
    Push(c, 0x3EB33333u);  // 00680AEF push 0x3EB33333
    Push(c, c.esi);  // 00680AF4 push esi
    CallAt(c, R32(0x922C5Cu), 0x00680AFB);  // 00680AF5 call [0x00922C5C]
    Push(c, 0x42000000u);  // 00680AFB push 0x42000000
    Push(c, c.esi);  // 00680B00 push esi
    CallAt(c, R32(0x922DF4u), 0x00680B07);  // 00680B01 call [0x00922DF4]
    c.ecx = R32(c.esp + 0x38u);  // 00680B07 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00680B0B add esp, 0x18
    c.edi = c.edi + 1u;  // 00680B0E inc edi
    c.eax = 0u;  // 00680B0F xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 00680B13 setl al
    if (c.eax != c.ebx) goto loc_00680A78;  // 00680B18 jnz 0x00680A78
loc_00680B1E:
    c.eax = R32(0x921F4Cu);  // 00680B1E mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00680B25 jz 0x00680B2C
        c.eax = c.eax + 0x4u;  // 00680B27 add eax, 0x04
        goto loc_00680B2E;  // 00680B2A jmp 0x00680B2E
    }
    c.eax = 0u;  // 00680B2C xor eax, eax
loc_00680B2E:
    c.esi = R32(c.eax);  // 00680B2E mov esi, [eax]
    Push(c, 0xCu);  // 00680B30 push 0x0C
    CallAt(c, R32(0x922928u), 0x00680B38);  // 00680B32 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00680B38 add esp, 0x04
    if (c.eax != c.ebx) {  // 00680B3D jz 0x00680B51
        W32(c.eax, 0x7F5BA0u);  // 00680B3F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x680260u);  // 00680B45 mov dword ptr [eax+0x04], 0x680260
        W32(c.eax + 0x8u, c.esi);  // 00680B4C mov [eax+0x08], esi
        goto loc_00680B53;  // 00680B4F jmp 0x00680B53
    }
    c.eax = 0u;  // 00680B51 xor eax, eax
loc_00680B53:
    Push(c, c.ebx);  // 00680B53 push ebx
    Push(c, c.eax);  // 00680B54 push eax
    Push(c, c.esi);  // 00680B55 push esi
    Push(c, c.ebx);  // 00680B56 push ebx
    Push(c, c.ebx);  // 00680B57 push ebx
    Push(c, c.ebx);  // 00680B58 push ebx
    CallAt(c, R32(0x92216Cu), 0x00680B5F);  // 00680B59 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00680B5F mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00680B64 add esp, 0x18
    if (c.eax != c.ebx) {  // 00680B69 jz 0x00680B70
        c.esi = c.eax + 0x4u;  // 00680B6B lea esi, [eax+0x04]
        goto loc_00680B72;  // 00680B6E jmp 0x00680B72
    }
    c.esi = 0u;  // 00680B70 xor esi, esi
loc_00680B72:
    Push(c, c.ecx);  // 00680B72 push ecx
    c.ecx = c.esp;  // 00680B73 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00680B75 mov [esp+0x18], esp
    Push(c, 0x81513Cu);  // 00680B79 push 0x81513C
    CallAt(c, 0x0011EB50, 0x00680B83);  // 00680B7E call 0x0011EB50
    Push(c, c.ecx);  // 00680B83 push ecx
    W32(c.esp + 0x18u, c.esp);  // 00680B84 mov [esp+0x18], esp
    c.eax = c.esp;  // 00680B88 mov eax, esp
    Push(c, c.ecx);  // 00680B8A push ecx
    c.ecx = c.esp;  // 00680B8B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00680B8D mov [esp+0x1C], esp
    Push(c, 0x8145ECu);  // 00680B91 push 0x8145EC
    W8(c.esp + 0x3Cu, uint8_t(0xDu));  // 00680B96 mov byte ptr [esp+0x3C], 0x0D
    W32(c.eax, 0x4u);  // 00680B9B mov dword ptr [eax], 0x04
    CallAt(c, 0x0011EB50, 0x00680BA6);  // 00680BA1 call 0x0011EB50
    Push(c, c.ecx);  // 00680BA6 push ecx
    c.ecx = R32(c.esi);  // 00680BA7 mov ecx, [esi]
    c.eax = c.esp;  // 00680BA9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00680BAB mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00680BAF mov [eax], ecx
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00680BB1 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0067A560, 0x00680BBA);  // 00680BB5 call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 00680BBA mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 00680BBF add esp, 0x10
    if (c.eax != c.ebx) {  // 00680BC4 jz 0x00680BCB
        c.eax = c.eax + 0x4u;  // 00680BC6 add eax, 0x04
        goto loc_00680BCD;  // 00680BC9 jmp 0x00680BCD
    }
    c.eax = 0u;  // 00680BCB xor eax, eax
loc_00680BCD:
    c.eax = R32(c.eax);  // 00680BCD mov eax, [eax]
    Push(c, 0x526FE2Du);  // 00680BCF push 0x526FE2D
    Push(c, c.eax);  // 00680BD4 push eax
    CallAt(c, R32(0x9221A4u), 0x00680BDB);  // 00680BD5 call [0x009221A4]
    c.eax = R32(c.esp + 0x20u);  // 00680BDB mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00680BDF add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00680BE4 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 00680BEC jz 0x00680BF7
        Push(c, c.eax);  // 00680BEE push eax
        CallAt(c, 0x002F5E10, 0x00680BF4);  // 00680BEF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00680BF4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 00680BF7 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00680BFB pop edi
    c.esi = Pop(c);  // 00680BFC pop esi
    c.ebp = Pop(c);  // 00680BFD pop ebp
    W32(c.fs_base, c.ecx);  // 00680BFE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00680C05 pop ebx
    c.esp = c.esp + 0x20u;  // 00680C06 add esp, 0x20
    return Ret(c);  // 00680C09 ret
}

// BroLvl_troina_Event4MortarsObjective (00680C10): calls Scr_WaitOnObject, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, StringMap_Index_PROLOGUE_461120 ("artillery_generic"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("event4_mortars"), Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_WaitTill, Scr_Wait, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag200000, Scr_Wait, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag200000, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_QueueNotify (2 times), Scr_GetEntArray ("event4_mortars_2"), Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, BroLvl_troina_WaitOnObject_66C390, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_HashName ("kill_event4_mortars"), the script interface's Scr_QueueNotify, Scr_GetEntArray ("event4_mortars_3"), Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, ScrWait_NotifyName ("objective 4 complete"), the script interface's Scr_QueueNotify, Scr_Free (3 times) (notify hashes 0xFFFFFFFF, 0xA399C666, 0x3DCCCCCD, 0x443DC4FC, 0x6B624BDC, 0x892F7A7E); sets to 1 the byte +0x50 of an object it holds (the level object for a notify); threads of BroScr_MortarGroupShuffledLoop; in an SEH frame, its script strings released
void BroLvl_troina_Event4MortarsObjective(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00680C10 push 0xFFFFFFFF
    Push(c, 0x35AB91u);  // 00680C12 push 0x35AB91
    c.eax = R32(c.fs_base);  // 00680C17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00680C1D push eax
    W32(c.fs_base, c.esp);  // 00680C1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00680C25 sub esp, 0x3C
    Push(c, c.ebx);  // 00680C28 push ebx
    c.ebx = 0u;  // 00680C29 xor ebx, ebx
    Push(c, c.ebp);  // 00680C2B push ebp
    Push(c, c.esi);  // 00680C2C push esi
    W32(c.esp + 0x3Cu, c.ebx);  // 00680C2D mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 00680C31 mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 00680C35 mov [esp+0x44], ebx
    W32(c.esp + 0x50u, c.ebx);  // 00680C39 mov [esp+0x50], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00680C3D mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00680C41 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 00680C45 mov [esp+0x38], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00680C49 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00680C4D mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00680C51 mov [esp+0x2C], ebx
    c.eax = R32(0x921F4Cu);  // 00680C55 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x90Cu);  // 00680C5A mov ecx, [eax+0x90C]
    Push(c, c.ecx);  // 00680C60 push ecx
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00680C61 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011E780, 0x00680C6B);  // 00680C66 call 0x0011E780
    c.esi = R32(0x921F4Cu);  // 00680C6B mov esi, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 00680C71 add esp, 0x04
    c.edx = c.esp + 0xCu;  // 00680C74 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00680C78 push edx
    c.eax = c.esp + 0x18u;  // 00680C79 lea eax, [esp+0x18]
    c.esi = c.esi + 0x2E8u;  // 00680C7D add esi, 0x2E8
    c.ebp = 0xD4F7F8B4u;  // 00680C83 mov ebp, 0xD4F7F8B4
    Push(c, c.eax);  // 00680C88 push eax
    c.ecx = c.esi;  // 00680C89 mov ecx, esi
    W32(c.esp + 0x14u, c.ebp);  // 00680C8B mov [esp+0x14], ebp
    CallAt(c, 0x0045E6D0, 0x00680C94);  // 00680C8F call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00680C94 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 00680C97 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 00680C9D jnz 0x00680CC0
        c.ecx = R32(0x922EC0u);  // 00680C9F mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 00680CA5 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00680CA9 push edx
        c.eax = c.esp + 0x18u;  // 00680CAA lea eax, [esp+0x18]
        W32(c.esp + 0x24u, c.ecx);  // 00680CAE mov [esp+0x24], ecx
        Push(c, c.eax);  // 00680CB2 push eax
        c.ecx = c.esi;  // 00680CB3 mov ecx, esi
        W32(c.esp + 0x24u, c.ebp);  // 00680CB5 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00680CBE);  // 00680CB9 call 0x004608A0
        c.eax = R32(c.eax);  // 00680CBE mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x2u);  // 00680CC0 mov dword ptr [eax+0x0C], 0x02
    c.esi = R32(0x921F4Cu);  // 00680CC7 mov esi, [0x00921F4C]
    c.ecx = c.esp + 0x14u;  // 00680CCD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00680CD1 push ecx
    c.edx = c.esp + 0x10u;  // 00680CD2 lea edx, [esp+0x10]
    c.esi = c.esi + 0x208u;  // 00680CD6 add esi, 0x208
    Push(c, c.edx);  // 00680CDC push edx
    c.ecx = c.esi;  // 00680CDD mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebp);  // 00680CDF mov [esp+0x1C], ebp
    CallAt(c, 0x0045E6D0, 0x00680CE8);  // 00680CE3 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00680CE8 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00680CEB mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00680CF1 jnz 0x00680D13
        c.eax = R32(0x922EC0u);  // 00680CF3 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 00680CF8 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00680CFC push ecx
        c.edx = c.esp + 0x18u;  // 00680CFD lea edx, [esp+0x18]
        Push(c, c.edx);  // 00680D01 push edx
        c.ecx = c.esi;  // 00680D02 mov ecx, esi
        W32(c.esp + 0x24u, c.ebp);  // 00680D04 mov [esp+0x24], ebp
        W32(c.esp + 0x28u, c.eax);  // 00680D08 mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x00680D11);  // 00680D0C call 0x004608A0
        c.eax = R32(c.eax);  // 00680D11 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 00680D13 mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x921F4Cu);  // 00680D1A mov esi, [0x00921F4C]
    c.eax = c.esp + 0x14u;  // 00680D20 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00680D24 push eax
    c.ecx = c.esp + 0x10u;  // 00680D25 lea ecx, [esp+0x10]
    c.esi = c.esi + 0x71Cu;  // 00680D29 add esi, 0x71C
    Push(c, c.ecx);  // 00680D2F push ecx
    c.ecx = c.esi;  // 00680D30 mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebp);  // 00680D32 mov [esp+0x1C], ebp
    CallAt(c, 0x0045E6D0, 0x00680D3B);  // 00680D36 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00680D3B mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00680D3E mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00680D44 jnz 0x00680D67
        c.edx = R32(0x922EC0u);  // 00680D46 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 00680D4C lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00680D50 push eax
        c.ecx = c.esp + 0x18u;  // 00680D51 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00680D55 push ecx
        c.ecx = c.esi;  // 00680D56 mov ecx, esi
        W32(c.esp + 0x24u, c.ebp);  // 00680D58 mov [esp+0x24], ebp
        W32(c.esp + 0x28u, c.edx);  // 00680D5C mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x00680D65);  // 00680D60 call 0x004608A0
        c.eax = R32(c.eax);  // 00680D65 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 00680D67 mov [eax+0x0C], ebx
    c.esi = R32(0x921F4Cu);  // 00680D6A mov esi, [0x00921F4C]
    c.edx = c.esp + 0x14u;  // 00680D70 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00680D74 push edx
    c.eax = c.esp + 0x10u;  // 00680D75 lea eax, [esp+0x10]
    c.esi = c.esi + 0x65Cu;  // 00680D79 add esi, 0x65C
    Push(c, c.eax);  // 00680D7F push eax
    c.ecx = c.esi;  // 00680D80 mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebp);  // 00680D82 mov [esp+0x1C], ebp
    CallAt(c, 0x004B19E0, 0x00680D8B);  // 00680D86 call 0x004B19E0
    c.ecx = R32(c.esi + 0x8u);  // 00680D8B mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00680D8E mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00680D94 jnz 0x00680DC3
        LoadSS(c, 0, R32(0x922EACu));  // 00680D96 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00680D9E movss [esp+0x14], xmm0
        c.ecx = R32(c.esp + 0x14u);  // 00680DA4 mov ecx, [esp+0x14]
        c.edx = c.esp + 0x1Cu;  // 00680DA8 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00680DAC push edx
        c.eax = c.esp + 0x10u;  // 00680DAD lea eax, [esp+0x10]
        W32(c.esp + 0x24u, c.ecx);  // 00680DB1 mov [esp+0x24], ecx
        Push(c, c.eax);  // 00680DB5 push eax
        c.ecx = c.esi;  // 00680DB6 mov ecx, esi
        W32(c.esp + 0x24u, c.ebp);  // 00680DB8 mov [esp+0x24], ebp
        CallAt(c, 0x004B2620, 0x00680DC1);  // 00680DBC call 0x004B2620
        c.eax = R32(c.eax);  // 00680DC1 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 00680DC3 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00680DC6 movss [eax+0x0C], xmm0
    c.esi = R32(0x921F4Cu);  // 00680DCB mov esi, [0x00921F4C]
    c.ecx = c.esp + 0x14u;  // 00680DD1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00680DD5 push ecx
    c.edx = c.esp + 0x10u;  // 00680DD6 lea edx, [esp+0x10]
    c.esi = c.esi + 0x690u;  // 00680DDA add esi, 0x690
    Push(c, c.edx);  // 00680DE0 push edx
    c.ecx = c.esi;  // 00680DE1 mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebp);  // 00680DE3 mov [esp+0x1C], ebp
    CallAt(c, 0x004B19E0, 0x00680DEC);  // 00680DE7 call 0x004B19E0
    c.ecx = R32(c.esi + 0x8u);  // 00680DEC mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00680DEF mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00680DF5 jnz 0x00680E24
        LoadSS(c, 0, R32(0x922EACu));  // 00680DF7 movss xmm0, dword ptr [0x00922EAC]
        c.ecx = c.esp + 0x1Cu;  // 00680DFF lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00680E03 push ecx
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00680E04 movss [esp+0x18], xmm0
        c.eax = R32(c.esp + 0x18u);  // 00680E0A mov eax, [esp+0x18]
        c.edx = c.esp + 0x10u;  // 00680E0E lea edx, [esp+0x10]
        Push(c, c.edx);  // 00680E12 push edx
        c.ecx = c.esi;  // 00680E13 mov ecx, esi
        W32(c.esp + 0x24u, c.ebp);  // 00680E15 mov [esp+0x24], ebp
        W32(c.esp + 0x28u, c.eax);  // 00680E19 mov [esp+0x28], eax
        CallAt(c, 0x004B2620, 0x00680E22);  // 00680E1D call 0x004B2620
        c.eax = R32(c.eax);  // 00680E22 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 00680E24 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00680E27 movss [eax+0x0C], xmm0
    c.esi = R32(0x921F4Cu);  // 00680E2C mov esi, [0x00921F4C]
    c.eax = c.esp + 0x14u;  // 00680E32 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00680E36 push eax
    c.ecx = c.esp + 0x10u;  // 00680E37 lea ecx, [esp+0x10]
    c.esi = c.esi + 0x7A0u;  // 00680E3B add esi, 0x7A0
    Push(c, c.ecx);  // 00680E41 push ecx
    c.ecx = c.esi;  // 00680E42 mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebp);  // 00680E44 mov [esp+0x1C], ebp
    CallAt(c, 0x004B19E0, 0x00680E4D);  // 00680E48 call 0x004B19E0
    c.ecx = R32(c.esi + 0x8u);  // 00680E4D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00680E50 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00680E56 jnz 0x00680E85
        LoadSS(c, 0, R32(0x922EACu));  // 00680E58 movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x1Cu;  // 00680E60 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00680E64 push eax
        c.ecx = c.esp + 0x10u;  // 00680E65 lea ecx, [esp+0x10]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00680E69 movss [esp+0x18], xmm0
        c.edx = R32(c.esp + 0x18u);  // 00680E6F mov edx, [esp+0x18]
        Push(c, c.ecx);  // 00680E73 push ecx
        c.ecx = c.esi;  // 00680E74 mov ecx, esi
        W32(c.esp + 0x24u, c.ebp);  // 00680E76 mov [esp+0x24], ebp
        W32(c.esp + 0x28u, c.edx);  // 00680E7A mov [esp+0x28], edx
        CallAt(c, 0x004B2620, 0x00680E83);  // 00680E7E call 0x004B2620
        c.eax = R32(c.eax);  // 00680E83 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 00680E85 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00680E88 movss [eax+0x0C], xmm0
    c.ecx = R32(0x921F4Cu);  // 00680E8D mov ecx, [0x00921F4C]
    Push(c, 0x7F50F0u);  // 00680E93 push 0x7F50F0
    c.edx = c.esp + 0x18u;  // 00680E98 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00680E9C push edx
    c.ecx = c.ecx + 0x488u;  // 00680E9D add ecx, 0x488
    W32(c.esp + 0x1Cu, c.ebp);  // 00680EA3 mov [esp+0x1C], ebp
    CallAt(c, 0x00461120, 0x00680EAC);  // 00680EA7 call 0x00461120
    c.ecx = c.eax;  // 00680EAC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00680EB3);  // 00680EAE call 0x0011DD20
    c.eax = R32(0x921F4Cu);  // 00680EB3 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00680EBA jz 0x00680EC1
        c.eax = c.eax + 0x4u;  // 00680EBC add eax, 0x04
        goto loc_00680EC3;  // 00680EBF jmp 0x00680EC3
    }
    c.eax = 0u;  // 00680EC1 xor eax, eax
loc_00680EC3:
    c.esi = R32(c.eax);  // 00680EC3 mov esi, [eax]
    Push(c, 0xCu);  // 00680EC5 push 0x0C
    CallAt(c, R32(0x922928u), 0x00680ECD);  // 00680EC7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00680ECD add esp, 0x04
    if (c.eax != c.ebx) {  // 00680ED2 jz 0x00680EE6
        W32(c.eax, 0x7F5BA0u);  // 00680ED4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x665F80u);  // 00680EDA mov dword ptr [eax+0x04], 0x665F80
        W32(c.eax + 0x8u, c.esi);  // 00680EE1 mov [eax+0x08], esi
        goto loc_00680EE8;  // 00680EE4 jmp 0x00680EE8
    }
    c.eax = 0u;  // 00680EE6 xor eax, eax
loc_00680EE8:
    Push(c, c.ebx);  // 00680EE8 push ebx
    Push(c, c.eax);  // 00680EE9 push eax
    Push(c, c.esi);  // 00680EEA push esi
    Push(c, c.ebx);  // 00680EEB push ebx
    Push(c, c.ebx);  // 00680EEC push ebx
    Push(c, c.ebx);  // 00680EED push ebx
    CallAt(c, R32(0x92216Cu), 0x00680EF4);  // 00680EEE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00680EF4 add esp, 0x18
    Push(c, 0x8153E8u);  // 00680EF7 push 0x8153E8
    c.ecx = c.esp + 0x10u;  // 00680EFC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00680F05);  // 00680F00 call 0x0011EB50
    Push(c, c.ebx);  // 00680F05 push ebx
    c.ecx = c.esp + 0x40u;  // 00680F06 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00680F0A push ecx
    c.eax = 0xD786B4Cu;  // 00680F0B mov eax, 0xD786B4C
    Push(c, c.eax);  // 00680F10 push eax
    c.edx = c.esp + 0x18u;  // 00680F11 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00680F15 push edx
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 00680F16 mov byte ptr [esp+0x60], 0x03
    CallAt(c, 0x0011F5D0, 0x00680F20);  // 00680F1B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00680F20 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00680F23 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00680F27 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x00680F31);  // 00680F2C call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00680F31 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00680F38 jz 0x00680F3F
        c.ecx = c.eax + 0x4u;  // 00680F3A lea ecx, [eax+0x04]
        goto loc_00680F41;  // 00680F3D jmp 0x00680F41
    }
    c.ecx = 0u;  // 00680F3F xor ecx, ecx
loc_00680F41:
    c.eax = c.esp + 0x14u;  // 00680F41 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00680F45 push eax
    c.edx = c.esp + 0x10u;  // 00680F46 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00680F4A push edx
    c.eax = c.esp + 0x44u;  // 00680F4B lea eax, [esp+0x44]
    Push(c, c.eax);  // 00680F4F push eax
    Push(c, c.ecx);  // 00680F50 push ecx
    c.ecx = R32(c.ecx);  // 00680F51 mov ecx, [ecx]
    c.eax = c.esp;  // 00680F53 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00680F55 mov [esp+0x2C], esp
    Push(c, 0x170A90u);  // 00680F59 push 0x170A90
    Push(c, c.ebx);  // 00680F5E push ebx
    Push(c, c.ebx);  // 00680F5F push ebx
    Push(c, c.ebx);  // 00680F60 push ebx
    Push(c, c.ebx);  // 00680F61 push ebx
    W32(c.esp + 0x38u, c.ebp);  // 00680F62 mov [esp+0x38], ebp
    W32(c.esp + 0x30u, 0xA399C666u);  // 00680F66 mov dword ptr [esp+0x30], 0xA399C666
    W32(c.eax, c.ecx);  // 00680F6E mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x00680F75);  // 00680F70 call 0x0045DEF0
    c.eax = R32(0x921F4Cu);  // 00680F75 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8CDu)));  // 00680F7A mov cl, byte ptr [eax+0x8CD]
    c.esp = c.esp + 0x24u;  // 00680F80 add esp, 0x24
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 00680F85 jnz 0x00680FA1
        c.edx = R32(c.eax + 0x4u);  // 00680F87 mov edx, [eax+0x04]
        c.ecx = 0x600CC19Bu;  // 00680F8A mov ecx, 0x600CC19B
        Push(c, c.ecx);  // 00680F8F push ecx
        Push(c, c.ecx);  // 00680F90 push ecx
        c.ecx = c.esp;  // 00680F91 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 00680F93 mov [esp+0x24], esp
        W32(c.ecx, c.edx);  // 00680F97 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x00680F9E);  // 00680F99 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00680F9E add esp, 0x08
    }
    Push(c, 0x3DCCCCCDu);  // 00680FA1 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00680FAB);  // 00680FA6 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00680FAB mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x7F8u);  // 00680FB0 mov eax, [eax+0x7F8]
    Push(c, 0x1u);  // 00680FB6 push 0x01
    Push(c, c.eax);  // 00680FB8 push eax
    CallAt(c, R32(0x922820u), 0x00680FBF);  // 00680FB9 call [0x00922820]
    c.ecx = R32(0x921F4Cu);  // 00680FBF mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x7F8u);  // 00680FC5 mov eax, [ecx+0x7F8]
    Push(c, c.ebx);  // 00680FCB push ebx
    Push(c, c.eax);  // 00680FCC push eax
    CallAt(c, R32(0x922824u), 0x00680FD3);  // 00680FCD call [0x00922824]
    c.edx = R32(0x921F4Cu);  // 00680FD3 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 00680FD9 mov eax, [edx+0x7F8]
    Push(c, c.ebx);  // 00680FDF push ebx
    Push(c, c.eax);  // 00680FE0 push eax
    CallAt(c, R32(0x922828u), 0x00680FE7);  // 00680FE1 call [0x00922828]
    Push(c, 0x3DCCCCCDu);  // 00680FE7 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00680FF1);  // 00680FEC call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00680FF1 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x7F8u);  // 00680FF6 mov eax, [eax+0x7F8]
    Push(c, 0x1u);  // 00680FFC push 0x01
    Push(c, c.eax);  // 00680FFE push eax
    CallAt(c, R32(0x922824u), 0x00681005);  // 00680FFF call [0x00922824]
    c.ecx = R32(0x921F4Cu);  // 00681005 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x7F8u);  // 0068100B mov eax, [ecx+0x7F8]
    Push(c, 0x1u);  // 00681011 push 0x01
    Push(c, c.eax);  // 00681013 push eax
    CallAt(c, R32(0x922828u), 0x0068101A);  // 00681014 call [0x00922828]
    c.eax = R32(0x921F4Cu);  // 0068101A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x30u;  // 0068101F add esp, 0x30
    if (c.eax != c.ebx) {  // 00681024 jz 0x0068102B
        c.eax = c.eax + 0x4u;  // 00681026 add eax, 0x04
        goto loc_0068102D;  // 00681029 jmp 0x0068102D
    }
    c.eax = 0u;  // 0068102B xor eax, eax
loc_0068102D:
    LoadSS(c, 0, R32(0x83EF10u));  // 0068102D movss xmm0, dword ptr [0x0083EF10]
    c.esi = R32(c.eax);  // 00681035 mov esi, [eax]
    Push(c, 0x10u);  // 00681037 push 0x10
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00681039 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x00681045);  // 0068103F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00681045 add esp, 0x04
    if (c.eax != c.ebx) {  // 0068104A jz 0x00681065
        c.edx = R32(c.esp + 0x14u);  // 0068104C mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 00681050 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x665A40u);  // 00681056 mov dword ptr [eax+0x04], 0x665A40
        W32(c.eax + 0x8u, c.esi);  // 0068105D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 00681060 mov [eax+0x0C], edx
        goto loc_00681067;  // 00681063 jmp 0x00681067
    }
    c.eax = 0u;  // 00681065 xor eax, eax
loc_00681067:
    Push(c, c.ebx);  // 00681067 push ebx
    Push(c, c.eax);  // 00681068 push eax
    Push(c, c.esi);  // 00681069 push esi
    Push(c, c.ebx);  // 0068106A push ebx
    Push(c, c.ebx);  // 0068106B push ebx
    Push(c, c.ebx);  // 0068106C push ebx
    CallAt(c, R32(0x92216Cu), 0x00681073);  // 0068106D call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00681073 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00681078 add esp, 0x18
    if (c.eax != c.ebx) {  // 0068107D jz 0x00681084
        c.ecx = c.eax + 0x4u;  // 0068107F lea ecx, [eax+0x04]
        goto loc_00681086;  // 00681082 jmp 0x00681086
    }
    c.ecx = 0u;  // 00681084 xor ecx, ecx
loc_00681086:
    c.eax = 0x4BA165DEu;  // 00681086 mov eax, 0x4BA165DE
    Push(c, c.eax);  // 0068108B push eax
    Push(c, c.ecx);  // 0068108C push ecx
    c.ecx = R32(c.ecx);  // 0068108D mov ecx, [ecx]
    c.eax = c.esp;  // 0068108F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00681091 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00681095 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0068109C);  // 00681097 call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 0068109C mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006810A1 add esp, 0x08
    if (c.eax != c.ebx) {  // 006810A6 jz 0x006810AD
        c.eax = c.eax + 0x4u;  // 006810A8 add eax, 0x04
        goto loc_006810AF;  // 006810AB jmp 0x006810AF
    }
    c.eax = 0u;  // 006810AD xor eax, eax
loc_006810AF:
    c.eax = R32(c.eax);  // 006810AF mov eax, [eax]
    Push(c, 0x443DC4FCu);  // 006810B1 push 0x443DC4FC
    Push(c, c.eax);  // 006810B6 push eax
    CallAt(c, R32(0x9221A4u), 0x006810BD);  // 006810B7 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 006810BD mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006810C2 add esp, 0x08
    if (c.eax != c.ebx) {  // 006810C7 jz 0x006810CE
        c.eax = c.eax + 0x4u;  // 006810C9 add eax, 0x04
        goto loc_006810D0;  // 006810CC jmp 0x006810D0
    }
    c.eax = 0u;  // 006810CE xor eax, eax
loc_006810D0:
    c.eax = R32(c.eax);  // 006810D0 mov eax, [eax]
    Push(c, 0xA399C666u);  // 006810D2 push 0xA399C666
    Push(c, c.eax);  // 006810D7 push eax
    CallAt(c, R32(0x9221A4u), 0x006810DE);  // 006810D8 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006810DE add esp, 0x08
    Push(c, 0x8153D4u);  // 006810E1 push 0x8153D4
    c.ecx = c.esp + 0x10u;  // 006810E6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006810EF);  // 006810EA call 0x0011EB50
    Push(c, c.ebx);  // 006810EF push ebx
    c.edx = c.esp + 0x34u;  // 006810F0 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006810F4 push edx
    c.eax = 0xD786B4Cu;  // 006810F5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006810FA push eax
    c.eax = c.esp + 0x18u;  // 006810FB lea eax, [esp+0x18]
    Push(c, c.eax);  // 006810FF push eax
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 00681100 mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011F5D0, 0x0068110A);  // 00681105 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0068110A add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0068110D lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00681111 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x0068111B);  // 00681116 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0068111B mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00681122 jz 0x00681129
        c.ecx = c.eax + 0x4u;  // 00681124 lea ecx, [eax+0x04]
        goto loc_0068112B;  // 00681127 jmp 0x0068112B
    }
    c.ecx = 0u;  // 00681129 xor ecx, ecx
loc_0068112B:
    c.edx = c.esp + 0x14u;  // 0068112B lea edx, [esp+0x14]
    Push(c, c.edx);  // 0068112F push edx
    c.eax = c.esp + 0x10u;  // 00681130 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00681134 push eax
    c.edx = c.esp + 0x38u;  // 00681135 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00681139 push edx
    Push(c, c.ecx);  // 0068113A push ecx
    c.ecx = R32(c.ecx);  // 0068113B mov ecx, [ecx]
    c.eax = c.esp;  // 0068113D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0068113F mov [esp+0x2C], esp
    Push(c, 0x170A90u);  // 00681143 push 0x170A90
    Push(c, c.ebx);  // 00681148 push ebx
    Push(c, c.ebx);  // 00681149 push ebx
    Push(c, c.ebx);  // 0068114A push ebx
    Push(c, c.ebx);  // 0068114B push ebx
    W32(c.esp + 0x38u, c.ebp);  // 0068114C mov [esp+0x38], ebp
    W32(c.esp + 0x30u, 0x6B624BDCu);  // 00681150 mov dword ptr [esp+0x30], 0x6B624BDC
    W32(c.eax, c.ecx);  // 00681158 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x0068115F);  // 0068115A call 0x0045DEF0
    c.eax = R32(0x921F4Cu);  // 0068115F mov eax, [0x00921F4C]
    c.esp = c.esp + 0x24u;  // 00681164 add esp, 0x24
    if (c.eax != c.ebx) {  // 00681169 jz 0x00681170
        c.ecx = c.eax + 0x4u;  // 0068116B lea ecx, [eax+0x04]
        goto loc_00681172;  // 0068116E jmp 0x00681172
    }
    c.ecx = 0u;  // 00681170 xor ecx, ecx
loc_00681172:
    c.edx = R32(c.ecx);  // 00681172 mov edx, [ecx]
    Push(c, c.ecx);  // 00681174 push ecx
    c.eax = c.esp;  // 00681175 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00681177 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0068117B mov [eax], edx
    CallAt(c, 0x0066C390, 0x00681182);  // 0068117D call 0x0066C390
    c.eax = R32(0x921F4Cu);  // 00681182 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 00681187 add esp, 0x04
    if (c.eax != c.ebx) {  // 0068118C jz 0x00681193
        c.eax = c.eax + 0x4u;  // 0068118E add eax, 0x04
        goto loc_00681195;  // 00681191 jmp 0x00681195
    }
    c.eax = 0u;  // 00681193 xor eax, eax
loc_00681195:
    c.esi = R32(c.eax);  // 00681195 mov esi, [eax]
    Push(c, 0xCu);  // 00681197 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068119F);  // 00681199 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068119F add esp, 0x04
    if (c.eax != c.ebx) {  // 006811A4 jz 0x006811B8
        W32(c.eax, 0x7F5BA0u);  // 006811A6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x66C440u);  // 006811AC mov dword ptr [eax+0x04], 0x66C440
        W32(c.eax + 0x8u, c.esi);  // 006811B3 mov [eax+0x08], esi
        goto loc_006811BA;  // 006811B6 jmp 0x006811BA
    }
    c.eax = 0u;  // 006811B8 xor eax, eax
loc_006811BA:
    Push(c, c.ebx);  // 006811BA push ebx
    Push(c, c.eax);  // 006811BB push eax
    Push(c, c.esi);  // 006811BC push esi
    Push(c, c.ebx);  // 006811BD push ebx
    Push(c, c.ebx);  // 006811BE push ebx
    Push(c, c.ebx);  // 006811BF push ebx
    CallAt(c, R32(0x92216Cu), 0x006811C6);  // 006811C0 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 006811C6 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 006811CB add esp, 0x18
    if (c.eax != c.ebx) {  // 006811D0 jz 0x006811D7
        c.eax = c.eax + 0x4u;  // 006811D2 add eax, 0x04
        goto loc_006811D9;  // 006811D5 jmp 0x006811D9
    }
    c.eax = 0u;  // 006811D7 xor eax, eax
loc_006811D9:
    LoadSS(c, 0, R32(0x83EF10u));  // 006811D9 movss xmm0, dword ptr [0x0083EF10]
    c.esi = R32(c.eax);  // 006811E1 mov esi, [eax]
    Push(c, 0x10u);  // 006811E3 push 0x10
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006811E5 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x006811F1);  // 006811EB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006811F1 add esp, 0x04
    if (c.eax != c.ebx) {  // 006811F6 jz 0x00681211
        c.ecx = R32(c.esp + 0x14u);  // 006811F8 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 006811FC mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x665A40u);  // 00681202 mov dword ptr [eax+0x04], 0x665A40
        W32(c.eax + 0x8u, c.esi);  // 00681209 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0068120C mov [eax+0x0C], ecx
        goto loc_00681213;  // 0068120F jmp 0x00681213
    }
    c.eax = 0u;  // 00681211 xor eax, eax
loc_00681213:
    Push(c, c.ebx);  // 00681213 push ebx
    Push(c, c.eax);  // 00681214 push eax
    Push(c, c.esi);  // 00681215 push esi
    Push(c, c.ebx);  // 00681216 push ebx
    Push(c, c.ebx);  // 00681217 push ebx
    Push(c, c.ebx);  // 00681218 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068121F);  // 00681219 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068121F mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00681224 add esp, 0x18
    if (c.eax != c.ebx) {  // 00681229 jz 0x00681230
        c.ecx = c.eax + 0x4u;  // 0068122B lea ecx, [eax+0x04]
        goto loc_00681232;  // 0068122E jmp 0x00681232
    }
    c.ecx = 0u;  // 00681230 xor ecx, ecx
loc_00681232:
    c.edx = R32(c.ecx);  // 00681232 mov edx, [ecx]
    c.eax = 0x6382E6D1u;  // 00681234 mov eax, 0x6382E6D1
    Push(c, c.eax);  // 00681239 push eax
    Push(c, c.ecx);  // 0068123A push ecx
    c.eax = c.esp;  // 0068123B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0068123D mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00681241 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00681248);  // 00681243 call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 00681248 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068124D add esp, 0x08
    if (c.eax != c.ebx) {  // 00681252 jz 0x00681259
        c.eax = c.eax + 0x4u;  // 00681254 add eax, 0x04
        goto loc_0068125B;  // 00681257 jmp 0x0068125B
    }
    c.eax = 0u;  // 00681259 xor eax, eax
loc_0068125B:
    c.eax = R32(c.eax);  // 0068125B mov eax, [eax]
    Push(c, 0x443DC4FCu);  // 0068125D push 0x443DC4FC
    Push(c, c.eax);  // 00681262 push eax
    CallAt(c, R32(0x9221A4u), 0x00681269);  // 00681263 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 00681269 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068126E add esp, 0x08
    if (c.eax != c.ebx) {  // 00681273 jz 0x0068127A
        c.ecx = c.eax + 0x4u;  // 00681275 lea ecx, [eax+0x04]
        goto loc_0068127C;  // 00681278 jmp 0x0068127C
    }
    c.ecx = 0u;  // 0068127A xor ecx, ecx
loc_0068127C:
    c.eax = 0xA231502Du;  // 0068127C mov eax, 0xA231502D
    Push(c, c.eax);  // 00681281 push eax
    Push(c, c.ecx);  // 00681282 push ecx
    c.ecx = R32(c.ecx);  // 00681283 mov ecx, [ecx]
    c.eax = c.esp;  // 00681285 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00681287 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0068128B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00681292);  // 0068128D call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 00681292 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00681297 add esp, 0x08
    if (c.eax != c.ebx) {  // 0068129C jz 0x006812A3
        c.eax = c.eax + 0x4u;  // 0068129E add eax, 0x04
        goto loc_006812A5;  // 006812A1 jmp 0x006812A5
    }
    c.eax = 0u;  // 006812A3 xor eax, eax
loc_006812A5:
    LoadSS(c, 0, R32(0x83EF10u));  // 006812A5 movss xmm0, dword ptr [0x0083EF10]
    c.esi = R32(c.eax);  // 006812AD mov esi, [eax]
    Push(c, 0x10u);  // 006812AF push 0x10
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006812B1 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x006812BD);  // 006812B7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006812BD add esp, 0x04
    if (c.eax != c.ebx) {  // 006812C2 jz 0x006812DD
        c.edx = R32(c.esp + 0x14u);  // 006812C4 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 006812C8 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x665A40u);  // 006812CE mov dword ptr [eax+0x04], 0x665A40
        W32(c.eax + 0x8u, c.esi);  // 006812D5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 006812D8 mov [eax+0x0C], edx
        goto loc_006812DF;  // 006812DB jmp 0x006812DF
    }
    c.eax = 0u;  // 006812DD xor eax, eax
loc_006812DF:
    Push(c, c.ebx);  // 006812DF push ebx
    Push(c, c.eax);  // 006812E0 push eax
    Push(c, c.esi);  // 006812E1 push esi
    Push(c, c.ebx);  // 006812E2 push ebx
    Push(c, c.ebx);  // 006812E3 push ebx
    Push(c, c.ebx);  // 006812E4 push ebx
    CallAt(c, R32(0x92216Cu), 0x006812EB);  // 006812E5 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 006812EB mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 006812F0 add esp, 0x18
    if (c.eax != c.ebx) {  // 006812F5 jz 0x006812FC
        c.esi = c.eax + 0x4u;  // 006812F7 lea esi, [eax+0x04]
        goto loc_006812FE;  // 006812FA jmp 0x006812FE
    }
    c.esi = 0u;  // 006812FC xor esi, esi
loc_006812FE:
    c.eax = c.esp + 0x1Cu;  // 006812FE lea eax, [esp+0x1C]
    Push(c, 0x8153C0u);  // 00681302 push 0x8153C0
    Push(c, c.eax);  // 00681307 push eax
    CallAt(c, 0x0011D890, 0x0068130D);  // 00681308 call 0x0011D890
    c.eax = R32(c.eax);  // 0068130D mov eax, [eax]
    c.ecx = R32(c.esi);  // 0068130F mov ecx, [esi]
    Push(c, c.eax);  // 00681311 push eax
    Push(c, c.ecx);  // 00681312 push ecx
    CallAt(c, R32(0x9221A4u), 0x00681319);  // 00681313 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00681319 add esp, 0x10
    Push(c, 0x8153ACu);  // 0068131C push 0x8153AC
    c.ecx = c.esp + 0x10u;  // 00681321 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068132A);  // 00681325 call 0x0011EB50
    Push(c, c.ebx);  // 0068132A push ebx
    c.ecx = c.esp + 0x28u;  // 0068132B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0068132F push ecx
    c.eax = 0xD786B4Cu;  // 00681330 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00681335 push eax
    c.edx = c.esp + 0x18u;  // 00681336 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068133A push edx
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 0068133B mov byte ptr [esp+0x60], 0x05
    CallAt(c, 0x0011F5D0, 0x00681345);  // 00681340 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00681345 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00681348 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 0068134C mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x00681356);  // 00681351 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00681356 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 0068135D jz 0x00681364
        c.ecx = c.eax + 0x4u;  // 0068135F lea ecx, [eax+0x04]
        goto loc_00681366;  // 00681362 jmp 0x00681366
    }
    c.ecx = 0u;  // 00681364 xor ecx, ecx
loc_00681366:
    c.eax = c.esp + 0x14u;  // 00681366 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0068136A push eax
    c.edx = c.esp + 0x10u;  // 0068136B lea edx, [esp+0x10]
    Push(c, c.edx);  // 0068136F push edx
    c.eax = c.esp + 0x2Cu;  // 00681370 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00681374 push eax
    Push(c, c.ecx);  // 00681375 push ecx
    c.ecx = R32(c.ecx);  // 00681376 mov ecx, [ecx]
    c.eax = c.esp;  // 00681378 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0068137A mov [esp+0x2C], esp
    Push(c, 0x170A90u);  // 0068137E push 0x170A90
    Push(c, c.ebx);  // 00681383 push ebx
    Push(c, c.ebx);  // 00681384 push ebx
    Push(c, c.ebx);  // 00681385 push ebx
    Push(c, c.ebx);  // 00681386 push ebx
    W32(c.esp + 0x38u, c.ebp);  // 00681387 mov [esp+0x38], ebp
    W32(c.esp + 0x30u, 0x892F7A7Eu);  // 0068138B mov dword ptr [esp+0x30], 0x892F7A7E
    W32(c.eax, c.ecx);  // 00681393 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x0068139A);  // 00681395 call 0x0045DEF0
    c.eax = R32(0x921F4Cu);  // 0068139A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x24u;  // 0068139F add esp, 0x24
    if (c.eax != c.ebx) {  // 006813A4 jz 0x006813AB
        c.ecx = c.eax + 0x4u;  // 006813A6 lea ecx, [eax+0x04]
        goto loc_006813AD;  // 006813A9 jmp 0x006813AD
    }
    c.ecx = 0u;  // 006813AB xor ecx, ecx
loc_006813AD:
    c.edx = R32(c.ecx);  // 006813AD mov edx, [ecx]
    Push(c, 0x8137BCu);  // 006813AF push 0x8137BC
    Push(c, c.ecx);  // 006813B4 push ecx
    c.eax = c.esp;  // 006813B5 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006813B7 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 006813BB mov [eax], edx
    CallAt(c, 0x0011E750, 0x006813C2);  // 006813BD call 0x0011E750
    c.eax = R32(0x921F4Cu);  // 006813C2 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006813C7 add esp, 0x08
    if (c.eax != c.ebx) {  // 006813CC jz 0x006813D3
        c.eax = c.eax + 0x4u;  // 006813CE add eax, 0x04
        goto loc_006813D5;  // 006813D1 jmp 0x006813D5
    }
    c.eax = 0u;  // 006813D3 xor eax, eax
loc_006813D5:
    c.eax = R32(c.eax);  // 006813D5 mov eax, [eax]
    Push(c, 0x443DC4FCu);  // 006813D7 push 0x443DC4FC
    Push(c, c.eax);  // 006813DC push eax
    CallAt(c, R32(0x9221A4u), 0x006813E3);  // 006813DD call [0x009221A4]
    c.eax = R32(c.esp + 0x2Cu);  // 006813E3 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 006813E7 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 006813EC mov byte ptr [esp+0x50], 0x01
    if (ua != ub) {  // 006813F1 jz 0x006813FC
        Push(c, c.eax);  // 006813F3 push eax
        CallAt(c, 0x002F5E10, 0x006813F9);  // 006813F4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006813F9 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 006813FC mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00681402 mov byte ptr [esp+0x50], bl
    if (ua != ub) {  // 00681406 jz 0x00681411
        Push(c, c.eax);  // 00681408 push eax
        CallAt(c, 0x002F5E10, 0x0068140E);  // 00681409 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0068140E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x3Cu);  // 00681411 mov eax, [esp+0x3C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00681417 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 0068141F jz 0x0068142A
        Push(c, c.eax);  // 00681421 push eax
        CallAt(c, 0x002F5E10, 0x00681427);  // 00681422 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00681427 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 0068142A mov ecx, [esp+0x48]
    c.esi = Pop(c);  // 0068142E pop esi
    c.ebp = Pop(c);  // 0068142F pop ebp
    W32(c.fs_base, c.ecx);  // 00681430 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00681437 pop ebx
    c.esp = c.esp + 0x48u;  // 00681438 add esp, 0x48
    return Ret(c);  // 0068143B ret
}

// BroLvl_troina_Delete_WaitTill_66E3D0_targetname (00686230): calls the script interface's GScr_Delete, BroLvl_troina_WaitTill_66E3D0, the script interface's Player_Call24EBF0, the script interface's GScr_GetNode ("targetname", "day_487"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "day_411"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "day_414"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_IsAlive, the script interface's GScr_GetNode ("targetname", "day_413"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_IsAlive, the script interface's GScr_GetNode ("targetname", "day_412"), the script interface's ScrPathNode_GetOrigin, Scr_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_SetGoalPosFromNode, the script interface's ScrSentient_SetFloat_18 (4 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroScr_Exploder, the script interface's GameApi_SetFlag927314; sets to 1 the bytes +0x8F0, +0x5C, +0x860 of an object it holds (the level object for a notify); threads of BroLvl_troina_Event6Shermans, BroLvl_troina_Event6TankDismount; in an SEH frame, its script strings released
void BroLvl_troina_Delete_WaitTill_66E3D0_targetname(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    Push(c, 0xFFFFFFFFu);  // 00686230 push 0xFFFFFFFF
    Push(c, 0x35AD6Fu);  // 00686232 push 0x35AD6F
    c.eax = R32(c.fs_base);  // 00686237 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0068623D push eax
    W32(c.fs_base, c.esp);  // 0068623E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00686245 sub esp, 0x3C
    LoadSS(c, 0, R32(0x922EB8u));  // 00686248 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921F4Cu);  // 00686250 mov eax, [0x00921F4C]
    Push(c, c.ebx);  // 00686255 push ebx
    c.ebx = 0u;  // 00686256 xor ebx, ebx
    W32(c.esp + 0x4u, c.ebx);  // 00686258 mov [esp+0x04], ebx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0068625C movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00686262 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00686268 movss [esp+0x24], xmm0
    c.eax = R32(c.eax + 0x898u);  // 0068626E mov eax, [eax+0x898]
    Push(c, c.esi);  // 00686274 push esi
    Push(c, c.eax);  // 00686275 push eax
    CallAt(c, R32(0x922540u), 0x0068627C);  // 00686276 call [0x00922540]
    LoadSS(c, 0, R32(0x815564u));  // 0068627C movss xmm0, dword ptr [0x00815564]
    c.ecx = R32(0x921F4Cu);  // 00686284 mov ecx, [0x00921F4C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0068628A movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x815560u));  // 00686290 movss xmm0, dword ptr [0x00815560]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00686298 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x81555Cu));  // 0068629E movss xmm0, dword ptr [0x0081555C]
    W8(c.ecx + 0x8F0u, uint8_t(0x1u));  // 006862A6 mov byte ptr [ecx+0x8F0], 0x01
    c.esi = c.esp;  // 006862AD mov esi, esp
    W32(c.esi, c.ebx);  // 006862AF mov [esi], ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006862B1 movss [esp+0x44], xmm0
    c.xmm[0] = X86Xmm{};  // 006862B7 xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.esp);  // 006862BA mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 006862BE sub esp, 0x0C
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006862C1 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 006862C7 mov eax, [esp+0x3C]
    c.esi = c.esp;  // 006862CB mov esi, esp
    W32(c.esi, c.eax);  // 006862CD mov [esi], eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006862CF movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 006862D5 mov ecx, [esp+0x40]
    LoadSS(c, 0, R32(0x83EEACu));  // 006862D9 movss xmm0, dword ptr [0x0083EEAC]
    W32(c.esi + 0x4u, c.ecx);  // 006862E1 mov [esi+0x04], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006862E4 movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 006862EA mov edx, [esp+0x44]
    W32(c.esi + 0x8u, c.edx);  // 006862EE mov [esi+0x08], edx
    W32(c.esp + 0x2Cu, c.edx);  // 006862F1 mov [esp+0x2C], edx
    W32(c.esp + 0x24u, c.eax);  // 006862F5 mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x48u);  // 006862F9 mov eax, [esp+0x48]
    c.esp = c.esp - 0xCu;  // 006862FD sub esp, 0x0C
    W32(c.esp + 0x34u, c.ecx);  // 00686300 mov [esp+0x34], ecx
    c.ecx = R32(c.esp + 0x58u);  // 00686304 mov ecx, [esp+0x58]
    c.edx = c.esp;  // 00686308 mov edx, esp
    W32(c.edx, c.eax);  // 0068630A mov [edx], eax
    c.eax = R32(c.esp + 0x5Cu);  // 0068630C mov eax, [esp+0x5C]
    W32(c.edx + 0x4u, c.ecx);  // 00686310 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00686313 push ecx
    c.ecx = R32(0x921F4Cu);  // 00686314 mov ecx, [0x00921F4C]
    W32(c.edx + 0x8u, c.eax);  // 0068631A mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x7F8u);  // 0068631D mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 00686323 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00686325 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 00686329 mov [eax], edx
    CallAt(c, 0x0066E3D0, 0x00686330);  // 0068632B call 0x0066E3D0
    c.xmm[0] = X86Xmm{};  // 00686330 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF1Cu));  // 00686333 movss xmm1, dword ptr [0x0083EF1C]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0068633B movss [esp+0x58], xmm0
    c.eax = R32(c.esp + 0x58u);  // 00686341 mov eax, [esp+0x58]
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00686345 movss [esp+0x5C], xmm1
    c.ecx = R32(c.esp + 0x5Cu);  // 0068634B mov ecx, [esp+0x5C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0068634F movss [esp+0x60], xmm0
    c.edx = R32(c.esp + 0x60u);  // 00686355 mov edx, [esp+0x60]
    W32(c.esp + 0x40u, c.eax);  // 00686359 mov [esp+0x40], eax
    c.eax = R32(0x921F4Cu);  // 0068635D mov eax, [0x00921F4C]
    W32(c.esp + 0x44u, c.ecx);  // 00686362 mov [esp+0x44], ecx
    c.ecx = c.esp + 0x40u;  // 00686366 lea ecx, [esp+0x40]
    W32(c.esp + 0x48u, c.edx);  // 0068636A mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x7F8u);  // 0068636E mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 00686374 push ecx
    Push(c, c.eax);  // 00686375 push eax
    CallAt(c, R32(0x9227FCu), 0x0068637C);  // 00686376 call [0x009227FC]
    c.esp = c.esp + 0x28u;  // 0068637C add esp, 0x28
    Push(c, 0x82DDA8u);  // 0068637F push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00686384 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068638D);  // 00686388 call 0x0011EB50
    Push(c, 0x815554u);  // 0068638D push 0x815554
    c.ecx = c.esp + 0x10u;  // 00686392 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebx);  // 00686396 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x0068639F);  // 0068639A call 0x0011EB50
    Push(c, c.ebx);  // 0068639F push ebx
    Push(c, c.ebx);  // 006863A0 push ebx
    c.edx = c.esp + 0x18u;  // 006863A1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006863A5 push edx
    c.eax = c.esp + 0x18u;  // 006863A6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006863AA push eax
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 006863AB mov byte ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221CCu), 0x006863B6);  // 006863B0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006863B6 add esp, 0x10
    c.esi = c.esi | 0xFFFFFFFFu;  // 006863B9 or esi, 0xFFFFFFFF
    zf = c.eax == c.esi;  // 006863BC cmp eax, esi
    if (zf) c.eax = c.ebx;  // 006863BE cmovz eax, ebx
    c.ecx = c.esp + 0xCu;  // 006863C1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 006863C5 mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006863C9 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x006863D2);  // 006863CD call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006863D2 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.esi);  // 006863D6 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x006863DF);  // 006863DA call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006863DF mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 006863E3 push ecx
    c.edx = c.esp + 0x30u;  // 006863E4 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006863E8 push edx
    W32(c.esp + 0x18u, c.ebx);  // 006863E9 mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x006863F3);  // 006863ED call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006863F3 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006863F5 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006863F8 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 006863FB add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 006863FE mov [esp+0x38], ecx
    c.ecx = c.esp + 0x10u;  // 00686402 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00686406 push ecx
    W32(c.esp + 0x40u, c.edx);  // 00686407 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 0068640B mov [esp+0x44], eax
    c.edx = c.esp + 0x18u;  // 0068640F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00686413 push edx
    c.eax = c.esp + 0x40u;  // 00686414 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00686418 push eax
    Push(c, c.ecx);  // 00686419 push ecx
    c.ecx = R32(0x921F4Cu);  // 0068641A mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E8u);  // 00686420 mov edx, [ecx+0x8E8]
    c.eax = c.esp;  // 00686426 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00686428 mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 0068642C push 0x66E3D0
    Push(c, c.ebx);  // 00686431 push ebx
    Push(c, c.ebx);  // 00686432 push ebx
    Push(c, c.ebx);  // 00686433 push ebx
    Push(c, c.ebx);  // 00686434 push ebx
    W32(c.eax, c.edx);  // 00686435 mov [eax], edx
    CallAt(c, 0x00690B90, 0x0068643C);  // 00686437 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 0068643C mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 00686441 mov eax, [eax+0x8E8]
    c.ecx = c.esp + 0x2Cu;  // 00686447 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0068644B push ecx
    Push(c, c.eax);  // 0068644C push eax
    CallAt(c, R32(0x922688u), 0x00686453);  // 0068644D call [0x00922688]
    c.esp = c.esp + 0x2Cu;  // 00686453 add esp, 0x2C
    Push(c, 0x82DDA8u);  // 00686456 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0068645B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00686464);  // 0068645F call 0x0011EB50
    Push(c, 0x81554Cu);  // 00686464 push 0x81554C
    c.ecx = c.esp + 0x14u;  // 00686469 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x2u);  // 0068646D mov dword ptr [esp+0x50], 0x02
    CallAt(c, 0x0011EB50, 0x0068647A);  // 00686475 call 0x0011EB50
    Push(c, c.ebx);  // 0068647A push ebx
    Push(c, c.ebx);  // 0068647B push ebx
    c.edx = c.esp + 0x14u;  // 0068647C lea edx, [esp+0x14]
    Push(c, c.edx);  // 00686480 push edx
    c.eax = c.esp + 0x1Cu;  // 00686481 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00686485 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 00686486 mov byte ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221CCu), 0x00686491);  // 0068648B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00686491 add esp, 0x10
    zf = c.eax == c.esi;  // 00686494 cmp eax, esi
    if (zf) c.eax = c.ebx;  // 00686496 cmovz eax, ebx
    c.ecx = c.esp + 0x10u;  // 00686499 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0068649D mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006864A1 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x006864AB);  // 006864A6 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006864AB lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 006864AF mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x006864B8);  // 006864B3 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006864B8 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 006864BC push ecx
    c.edx = c.esp + 0x30u;  // 006864BD lea edx, [esp+0x30]
    Push(c, c.edx);  // 006864C1 push edx
    W32(c.esp + 0x18u, c.ebx);  // 006864C2 mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x006864CC);  // 006864C6 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006864CC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006864CE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006864D1 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 006864D4 add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 006864D7 mov [esp+0x38], ecx
    c.ecx = c.esp + 0x10u;  // 006864DB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006864DF push ecx
    W32(c.esp + 0x40u, c.edx);  // 006864E0 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 006864E4 mov [esp+0x44], eax
    c.edx = c.esp + 0x18u;  // 006864E8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006864EC push edx
    c.eax = c.esp + 0x40u;  // 006864ED lea eax, [esp+0x40]
    Push(c, c.eax);  // 006864F1 push eax
    Push(c, c.ecx);  // 006864F2 push ecx
    c.ecx = R32(0x921F4Cu);  // 006864F3 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 006864F9 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 006864FF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00686501 mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 00686505 push 0x66E3D0
    Push(c, c.ebx);  // 0068650A push ebx
    Push(c, c.ebx);  // 0068650B push ebx
    Push(c, c.ebx);  // 0068650C push ebx
    Push(c, c.ebx);  // 0068650D push ebx
    W32(c.eax, c.edx);  // 0068650E mov [eax], edx
    CallAt(c, 0x00690B90, 0x00686515);  // 00686510 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 00686515 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 0068651A mov eax, [eax+0x840]
    c.ecx = c.esp + 0x2Cu;  // 00686520 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00686524 push ecx
    Push(c, c.eax);  // 00686525 push eax
    CallAt(c, R32(0x922688u), 0x0068652C);  // 00686526 call [0x00922688]
    c.esp = c.esp + 0x2Cu;  // 0068652C add esp, 0x2C
    Push(c, 0x82DDA8u);  // 0068652F push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00686534 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068653D);  // 00686538 call 0x0011EB50
    Push(c, 0x814FD0u);  // 0068653D push 0x814FD0
    c.ecx = c.esp + 0x14u;  // 00686542 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x4u);  // 00686546 mov dword ptr [esp+0x50], 0x04
    CallAt(c, 0x0011EB50, 0x00686553);  // 0068654E call 0x0011EB50
    Push(c, c.ebx);  // 00686553 push ebx
    Push(c, c.ebx);  // 00686554 push ebx
    c.edx = c.esp + 0x14u;  // 00686555 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00686559 push edx
    c.eax = c.esp + 0x1Cu;  // 0068655A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068655E push eax
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 0068655F mov byte ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9221CCu), 0x0068656A);  // 00686564 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068656A add esp, 0x10
    zf = c.eax == c.esi;  // 0068656D cmp eax, esi
    if (zf) c.eax = c.ebx;  // 0068656F cmovz eax, ebx
    c.ecx = c.esp + 0x10u;  // 00686572 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 00686576 mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 0068657A mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D640, 0x00686584);  // 0068657F call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00686584 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 00686588 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00686591);  // 0068658C call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00686591 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00686595 push ecx
    c.edx = c.esp + 0x30u;  // 00686596 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0068659A push edx
    W32(c.esp + 0x18u, c.ebx);  // 0068659B mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x006865A5);  // 0068659F call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006865A5 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006865A7 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006865AA mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 006865AD add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 006865B0 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 006865B4 mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.eax);  // 006865B8 mov [esp+0x40], eax
    c.ecx = c.esp + 0x10u;  // 006865BC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006865C0 push ecx
    c.edx = c.esp + 0x18u;  // 006865C1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006865C5 push edx
    c.eax = c.esp + 0x40u;  // 006865C6 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006865CA push eax
    Push(c, c.ecx);  // 006865CB push ecx
    c.ecx = R32(0x921F4Cu);  // 006865CC mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x854u);  // 006865D2 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 006865D8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006865DA mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 006865DE push 0x66E3D0
    Push(c, c.ebx);  // 006865E3 push ebx
    Push(c, c.ebx);  // 006865E4 push ebx
    Push(c, c.ebx);  // 006865E5 push ebx
    Push(c, c.ebx);  // 006865E6 push ebx
    W32(c.eax, c.edx);  // 006865E7 mov [eax], edx
    CallAt(c, 0x00690B90, 0x006865EE);  // 006865E9 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 006865EE mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x854u);  // 006865F3 mov eax, [eax+0x854]
    c.ecx = c.esp + 0x2Cu;  // 006865F9 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006865FD push ecx
    Push(c, c.eax);  // 006865FE push eax
    CallAt(c, R32(0x922688u), 0x00686605);  // 006865FF call [0x00922688]
    c.edx = R32(0x921F4Cu);  // 00686605 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068660B mov eax, [edx+0x900]
    Push(c, c.eax);  // 00686611 push eax
    CallAt(c, R32(0x922214u), 0x00686618);  // 00686612 call [0x00922214]
    c.esp = c.esp + 0x30u;  // 00686618 add esp, 0x30
    if (c.eax == 0) goto loc_00686732;  // 0068661D jz 0x00686732
    c.ecx = R32(0x921F4Cu);  // 00686623 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x900u);  // 00686629 mov eax, [ecx+0x900]
    Push(c, c.eax);  // 0068662F push eax
    CallAt(c, R32(0x922210u), 0x00686636);  // 00686630 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00686636 add esp, 0x04
    if (c.eax == 0) goto loc_00686732;  // 0068663B jz 0x00686732
    Push(c, 0x82DDA8u);  // 00686641 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00686646 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068664F);  // 0068664A call 0x0011EB50
    Push(c, 0x813EF0u);  // 0068664F push 0x813EF0
    c.ecx = c.esp + 0x14u;  // 00686654 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x6u);  // 00686658 mov dword ptr [esp+0x50], 0x06
    CallAt(c, 0x0011EB50, 0x00686665);  // 00686660 call 0x0011EB50
    Push(c, c.ebx);  // 00686665 push ebx
    Push(c, c.ebx);  // 00686666 push ebx
    c.edx = c.esp + 0x14u;  // 00686667 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0068666B push edx
    c.eax = c.esp + 0x1Cu;  // 0068666C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00686670 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 00686671 mov byte ptr [esp+0x5C], 0x07
    CallAt(c, R32(0x9221CCu), 0x0068667C);  // 00686676 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068667C add esp, 0x10
    zf = c.eax == c.esi;  // 0068667F cmp eax, esi
    if (zf) c.eax = c.ebx;  // 00686681 cmovz eax, ebx
    c.ecx = c.esp + 0x10u;  // 00686684 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 00686688 mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 0068668C mov byte ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011D640, 0x00686696);  // 00686691 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00686696 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 0068669A mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x006866A3);  // 0068669E call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006866A3 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 006866A7 push ecx
    c.edx = c.esp + 0x30u;  // 006866A8 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006866AC push edx
    W32(c.esp + 0x18u, c.ebx);  // 006866AD mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x006866B7);  // 006866B1 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006866B7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006866B9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006866BC mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 006866BF add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 006866C2 mov [esp+0x38], ecx
    c.ecx = c.esp + 0x10u;  // 006866C6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006866CA push ecx
    W32(c.esp + 0x40u, c.edx);  // 006866CB mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 006866CF mov [esp+0x44], eax
    c.edx = c.esp + 0x18u;  // 006866D3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006866D7 push edx
    c.eax = c.esp + 0x40u;  // 006866D8 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006866DC push eax
    Push(c, c.ecx);  // 006866DD push ecx
    c.ecx = R32(0x921F4Cu);  // 006866DE mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x900u);  // 006866E4 mov edx, [ecx+0x900]
    c.eax = c.esp;  // 006866EA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006866EC mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 006866F0 push 0x66E3D0
    Push(c, c.ebx);  // 006866F5 push ebx
    Push(c, c.ebx);  // 006866F6 push ebx
    Push(c, c.ebx);  // 006866F7 push ebx
    Push(c, c.ebx);  // 006866F8 push ebx
    W32(c.eax, c.edx);  // 006866F9 mov [eax], edx
    CallAt(c, 0x00690B90, 0x00686700);  // 006866FB call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 00686700 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 00686705 mov eax, [eax+0x900]
    c.ecx = c.esp + 0x2Cu;  // 0068670B lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0068670F push ecx
    Push(c, c.eax);  // 00686710 push eax
    CallAt(c, R32(0x922688u), 0x00686717);  // 00686711 call [0x00922688]
    c.edx = R32(0x921F4Cu);  // 00686717 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068671D mov eax, [edx+0x900]
    Push(c, 0x42800000u);  // 00686723 push 0x42800000
    Push(c, c.eax);  // 00686728 push eax
    CallAt(c, R32(0x922DF4u), 0x0068672F);  // 00686729 call [0x00922DF4]
    c.esp = c.esp + 0x34u;  // 0068672F add esp, 0x34
loc_00686732:
    c.ecx = R32(0x921F4Cu);  // 00686732 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8BCu);  // 00686738 mov edx, [ecx+0x8BC]
    Push(c, c.edx);  // 0068673E push edx
    CallAt(c, R32(0x922214u), 0x00686745);  // 0068673F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00686745 add esp, 0x04
    if (c.eax == 0) goto loc_0068685E;  // 0068674A jz 0x0068685E
    c.eax = R32(0x921F4Cu);  // 00686750 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8BCu);  // 00686755 mov eax, [eax+0x8BC]
    Push(c, c.eax);  // 0068675B push eax
    CallAt(c, R32(0x922210u), 0x00686762);  // 0068675C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00686762 add esp, 0x04
    if (c.eax == 0) goto loc_0068685E;  // 00686767 jz 0x0068685E
    Push(c, 0x82DDA8u);  // 0068676D push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00686772 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068677B);  // 00686776 call 0x0011EB50
    Push(c, 0x815544u);  // 0068677B push 0x815544
    c.ecx = c.esp + 0x14u;  // 00686780 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x8u);  // 00686784 mov dword ptr [esp+0x50], 0x08
    CallAt(c, 0x0011EB50, 0x00686791);  // 0068678C call 0x0011EB50
    Push(c, c.ebx);  // 00686791 push ebx
    Push(c, c.ebx);  // 00686792 push ebx
    c.ecx = c.esp + 0x14u;  // 00686793 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00686797 push ecx
    c.edx = c.esp + 0x1Cu;  // 00686798 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0068679C push edx
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 0068679D mov byte ptr [esp+0x5C], 0x09
    CallAt(c, R32(0x9221CCu), 0x006867A8);  // 006867A2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006867A8 add esp, 0x10
    zf = c.eax == c.esi;  // 006867AB cmp eax, esi
    if (zf) c.eax = c.ebx;  // 006867AD cmovz eax, ebx
    c.ecx = c.esp + 0x10u;  // 006867B0 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 006867B4 mov [esp+0x08], eax
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 006867B8 mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011D640, 0x006867C2);  // 006867BD call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006867C2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 006867C6 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x006867CF);  // 006867CA call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 006867CF mov eax, [esp+0x08]
    Push(c, c.eax);  // 006867D3 push eax
    c.ecx = c.esp + 0x30u;  // 006867D4 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006867D8 push ecx
    W32(c.esp + 0x18u, c.ebx);  // 006867D9 mov [esp+0x18], ebx
    CallAt(c, R32(0x922AB8u), 0x006867E3);  // 006867DD call [0x00922AB8]
    c.edx = R32(c.eax);  // 006867E3 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006867E5 mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 006867E8 add esp, 0x08
    W32(c.esp + 0x38u, c.edx);  // 006867EB mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 006867EF mov edx, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 006867F2 mov [esp+0x3C], ecx
    c.eax = c.esp + 0x10u;  // 006867F6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006867FA push eax
    c.ecx = c.esp + 0x18u;  // 006867FB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006867FF push ecx
    W32(c.esp + 0x48u, c.edx);  // 00686800 mov [esp+0x48], edx
    c.edx = c.esp + 0x40u;  // 00686804 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00686808 push edx
    Push(c, c.ecx);  // 00686809 push ecx
    c.ecx = R32(0x921F4Cu);  // 0068680A mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8BCu);  // 00686810 mov edx, [ecx+0x8BC]
    c.eax = c.esp;  // 00686816 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00686818 mov [esp+0x1C], esp
    Push(c, 0x66E3D0u);  // 0068681C push 0x66E3D0
    Push(c, c.ebx);  // 00686821 push ebx
    Push(c, c.ebx);  // 00686822 push ebx
    Push(c, c.ebx);  // 00686823 push ebx
    Push(c, c.ebx);  // 00686824 push ebx
    W32(c.eax, c.edx);  // 00686825 mov [eax], edx
    CallAt(c, 0x00690B90, 0x0068682C);  // 00686827 call 0x00690B90
    c.eax = R32(0x921F4Cu);  // 0068682C mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8BCu);  // 00686831 mov eax, [eax+0x8BC]
    c.ecx = c.esp + 0x2Cu;  // 00686837 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0068683B push ecx
    Push(c, c.eax);  // 0068683C push eax
    CallAt(c, R32(0x922688u), 0x00686843);  // 0068683D call [0x00922688]
    c.edx = R32(0x921F4Cu);  // 00686843 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8BCu);  // 00686849 mov eax, [edx+0x8BC]
    Push(c, 0x42800000u);  // 0068684F push 0x42800000
    Push(c, c.eax);  // 00686854 push eax
    CallAt(c, R32(0x922DF4u), 0x0068685B);  // 00686855 call [0x00922DF4]
    c.esp = c.esp + 0x34u;  // 0068685B add esp, 0x34
loc_0068685E:
    c.ecx = R32(0x921F4Cu);  // 0068685E mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E8u);  // 00686864 mov edx, [ecx+0x8E8]
    Push(c, 0x42800000u);  // 0068686A push 0x42800000
    Push(c, c.edx);  // 0068686F push edx
    CallAt(c, R32(0x922DF4u), 0x00686876);  // 00686870 call [0x00922DF4]
    c.eax = R32(0x921F4Cu);  // 00686876 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x840u);  // 0068687B mov ecx, [eax+0x840]
    Push(c, 0x42800000u);  // 00686881 push 0x42800000
    Push(c, c.ecx);  // 00686886 push ecx
    CallAt(c, R32(0x922DF4u), 0x0068688D);  // 00686887 call [0x00922DF4]
    c.edx = R32(0x921F4Cu);  // 0068688D mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 00686893 mov eax, [edx+0x854]
    Push(c, 0x42800000u);  // 00686899 push 0x42800000
    Push(c, c.eax);  // 0068689E push eax
    CallAt(c, R32(0x922DF4u), 0x006868A5);  // 0068689F call [0x00922DF4]
    c.ecx = R32(0x921F4Cu);  // 006868A5 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x860u, uint8_t(0x1u));  // 006868AB mov byte ptr [ecx+0x860], 0x01
    c.eax = R32(0x921F4Cu);  // 006868B2 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 006868B7 add esp, 0x18
    if (c.eax != c.ebx) {  // 006868BC jz 0x006868C3
        c.eax = c.eax + 0x4u;  // 006868BE add eax, 0x04
        goto loc_006868C5;  // 006868C1 jmp 0x006868C5
    }
    c.eax = 0u;  // 006868C3 xor eax, eax
loc_006868C5:
    c.esi = R32(c.eax);  // 006868C5 mov esi, [eax]
    Push(c, 0xCu);  // 006868C7 push 0x0C
    CallAt(c, R32(0x922928u), 0x006868CF);  // 006868C9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006868CF add esp, 0x04
    if (c.eax != c.ebx) {  // 006868D4 jz 0x006868E8
        W32(c.eax, 0x7F5BA0u);  // 006868D6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x66CAF0u);  // 006868DC mov dword ptr [eax+0x04], 0x66CAF0
        W32(c.eax + 0x8u, c.esi);  // 006868E3 mov [eax+0x08], esi
        goto loc_006868EA;  // 006868E6 jmp 0x006868EA
    }
    c.eax = 0u;  // 006868E8 xor eax, eax
loc_006868EA:
    Push(c, c.ebx);  // 006868EA push ebx
    Push(c, c.eax);  // 006868EB push eax
    Push(c, c.esi);  // 006868EC push esi
    Push(c, c.ebx);  // 006868ED push ebx
    Push(c, c.ebx);  // 006868EE push ebx
    Push(c, c.ebx);  // 006868EF push ebx
    CallAt(c, R32(0x92216Cu), 0x006868F6);  // 006868F0 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 006868F6 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 006868FB add esp, 0x18
    if (c.eax != c.ebx) {  // 00686900 jz 0x00686907
        c.eax = c.eax + 0x4u;  // 00686902 add eax, 0x04
        goto loc_00686909;  // 00686905 jmp 0x00686909
    }
    c.eax = 0u;  // 00686907 xor eax, eax
loc_00686909:
    c.esi = R32(c.eax);  // 00686909 mov esi, [eax]
    Push(c, 0xCu);  // 0068690B push 0x0C
    CallAt(c, R32(0x922928u), 0x00686913);  // 0068690D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00686913 add esp, 0x04
    if (c.eax != c.ebx) {  // 00686918 jz 0x0068692C
        W32(c.eax, 0x7F5BA0u);  // 0068691A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x678D70u);  // 00686920 mov dword ptr [eax+0x04], 0x678D70
        W32(c.eax + 0x8u, c.esi);  // 00686927 mov [eax+0x08], esi
        goto loc_0068692E;  // 0068692A jmp 0x0068692E
    }
    c.eax = 0u;  // 0068692C xor eax, eax
loc_0068692E:
    Push(c, c.ebx);  // 0068692E push ebx
    Push(c, c.eax);  // 0068692F push eax
    Push(c, c.esi);  // 00686930 push esi
    Push(c, c.ebx);  // 00686931 push ebx
    Push(c, c.ebx);  // 00686932 push ebx
    Push(c, c.ebx);  // 00686933 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068693A);  // 00686934 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068693A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068693F add esp, 0x18
    if (c.eax != c.ebx) {  // 00686944 jz 0x0068694B
        c.eax = c.eax + 0x4u;  // 00686946 add eax, 0x04
        goto loc_0068694D;  // 00686949 jmp 0x0068694D
    }
    c.eax = 0u;  // 0068694B xor eax, eax
loc_0068694D:
    c.esi = R32(c.eax);  // 0068694D mov esi, [eax]
    Push(c, 0xCu);  // 0068694F push 0x0C
    CallAt(c, R32(0x922928u), 0x00686957);  // 00686951 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00686957 add esp, 0x04
    if (c.eax != c.ebx) {  // 0068695C jz 0x00686970
        W32(c.eax, 0x7F5BA0u);  // 0068695E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6850B0u);  // 00686964 mov dword ptr [eax+0x04], 0x6850B0
        W32(c.eax + 0x8u, c.esi);  // 0068696B mov [eax+0x08], esi
        goto loc_00686972;  // 0068696E jmp 0x00686972
    }
    c.eax = 0u;  // 00686970 xor eax, eax
loc_00686972:
    Push(c, c.ebx);  // 00686972 push ebx
    Push(c, c.eax);  // 00686973 push eax
    Push(c, c.esi);  // 00686974 push esi
    Push(c, c.ebx);  // 00686975 push ebx
    Push(c, c.ebx);  // 00686976 push ebx
    Push(c, c.ebx);  // 00686977 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068697E);  // 00686978 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068697E mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00686983 add esp, 0x18
    if (c.eax != c.ebx) {  // 00686988 jz 0x0068698F
        c.eax = c.eax + 0x4u;  // 0068698A add eax, 0x04
        goto loc_00686991;  // 0068698D jmp 0x00686991
    }
    c.eax = 0u;  // 0068698F xor eax, eax
loc_00686991:
    c.esi = R32(c.eax);  // 00686991 mov esi, [eax]
    Push(c, 0xCu);  // 00686993 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068699B);  // 00686995 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068699B add esp, 0x04
    if (c.eax != c.ebx) {  // 006869A0 jz 0x006869B4
        W32(c.eax, 0x7F5BA0u);  // 006869A2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67C350u);  // 006869A8 mov dword ptr [eax+0x04], 0x67C350
        W32(c.eax + 0x8u, c.esi);  // 006869AF mov [eax+0x08], esi
        goto loc_006869B6;  // 006869B2 jmp 0x006869B6
    }
    c.eax = 0u;  // 006869B4 xor eax, eax
loc_006869B6:
    Push(c, c.ebx);  // 006869B6 push ebx
    Push(c, c.eax);  // 006869B7 push eax
    Push(c, c.esi);  // 006869B8 push esi
    Push(c, c.ebx);  // 006869B9 push ebx
    Push(c, c.ebx);  // 006869BA push ebx
    Push(c, c.ebx);  // 006869BB push ebx
    CallAt(c, R32(0x92216Cu), 0x006869C2);  // 006869BC call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 006869C2 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 006869C7 add esp, 0x18
    if (c.eax != c.ebx) {  // 006869CC jz 0x006869D3
        c.eax = c.eax + 0x4u;  // 006869CE add eax, 0x04
        goto loc_006869D5;  // 006869D1 jmp 0x006869D5
    }
    c.eax = 0u;  // 006869D3 xor eax, eax
loc_006869D5:
    c.esi = R32(c.eax);  // 006869D5 mov esi, [eax]
    Push(c, 0xCu);  // 006869D7 push 0x0C
    CallAt(c, R32(0x922928u), 0x006869DF);  // 006869D9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006869DF add esp, 0x04
    if (c.eax != c.ebx) {  // 006869E4 jz 0x006869F8
        W32(c.eax, 0x7F5BA0u);  // 006869E6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x680370u);  // 006869EC mov dword ptr [eax+0x04], 0x680370
        W32(c.eax + 0x8u, c.esi);  // 006869F3 mov [eax+0x08], esi
        goto loc_006869FA;  // 006869F6 jmp 0x006869FA
    }
    c.eax = 0u;  // 006869F8 xor eax, eax
loc_006869FA:
    Push(c, c.ebx);  // 006869FA push ebx
    Push(c, c.eax);  // 006869FB push eax
    Push(c, c.esi);  // 006869FC push esi
    Push(c, c.ebx);  // 006869FD push ebx
    Push(c, c.ebx);  // 006869FE push ebx
    Push(c, c.ebx);  // 006869FF push ebx
    CallAt(c, R32(0x92216Cu), 0x00686A06);  // 00686A00 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00686A06 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00686A0B add esp, 0x18
    if (c.eax != c.ebx) {  // 00686A10 jz 0x00686A17
        c.ecx = c.eax + 0x4u;  // 00686A12 lea ecx, [eax+0x04]
        goto loc_00686A19;  // 00686A15 jmp 0x00686A19
    }
    c.ecx = 0u;  // 00686A17 xor ecx, ecx
loc_00686A19:
    Push(c, c.ecx);  // 00686A19 push ecx
    c.eax = c.esp;  // 00686A1A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00686A1C mov [esp+0x14], esp
    W32(c.eax, 0xEu);  // 00686A20 mov dword ptr [eax], 0x0E
    c.edx = R32(c.ecx);  // 00686A26 mov edx, [ecx]
    Push(c, c.ecx);  // 00686A28 push ecx
    c.eax = c.esp;  // 00686A29 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00686A2B mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00686A2F mov [eax], edx
    CallAt(c, 0x001A9BF0, 0x00686A36);  // 00686A31 call 0x001A9BF0
    Push(c, c.ebx);  // 00686A36 push ebx
    CallAt(c, R32(0x922848u), 0x00686A3D);  // 00686A37 call [0x00922848]
    c.ecx = R32(c.esp + 0x50u);  // 00686A3D mov ecx, [esp+0x50]
    c.esp = c.esp + 0xCu;  // 00686A41 add esp, 0x0C
    c.esi = Pop(c);  // 00686A44 pop esi
    W32(c.fs_base, c.ecx);  // 00686A45 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00686A4C pop ebx
    c.esp = c.esp + 0x48u;  // 00686A4D add esp, 0x48
    return Ret(c);  // 00686A50 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0066B870) { decomp::BroLvl_troina_KellySidePath(ctx); }
DECOMP_FUNC(006728B0) { decomp::BroLvl_troina_Event6ChurchSherman_2(ctx); }
DECOMP_FUNC(0067B870) { decomp::BroLvl_troina_Event5Bonus(ctx); }
DECOMP_FUNC(0067F560) { decomp::BroLvl_troina_Event6ChurchInterior(ctx); }
DECOMP_FUNC(00680370) { decomp::BroLvl_troina_EndOn_WaitOnObject_e6_church_front_1(ctx); }
DECOMP_FUNC(00680C10) { decomp::BroLvl_troina_Event4MortarsObjective(ctx); }
DECOMP_FUNC(00686230) { decomp::BroLvl_troina_Delete_WaitTill_66E3D0_targetname(ctx); }
