// script / EILEDORF mission section, agent 2 round 44: eiledorf level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eiledorf_GetNode_SetGoalNode_targetname (00752130): calls the script interface's GScr_GetNode ("targetname", "last_bunker_chain4"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetNode ("targetname", "pgm420"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "pgm421"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, BroLvl_eiledorf_DamageAliveInArray ("lb_germans0"), BroLvl_eiledorf_DamageAliveInArray ("lb_germans1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "last_bunker_chain5"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetNode ("targetname"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, BroLvl_eiledorf_DamageAliveInArray ("lb_down_germans1"), the script interface's GScr_GetNode ("targetname", "fight_center_nb_chain1"), the script interface's GScr_SetGoalNode, the script interface's ScrSentient_SetFloat_18 (2 times), the script interface's GScr_GetNode ("targetname", "outro_kelly_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "outro_smith_spot"), the script interface's GScr_SetGoalPosFromNode, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 ("center_nb_germans1"), the script interface's GScr_GetNode ("targetname", "fight_center_nb_chain2"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetNode ("targetname", "pgm587"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "pgm588"), the script interface's GScr_SetGoalPosFromNode, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 ("center_nb_germans2") (notify hashes 0xFFFFFFFF, 0x799F38C6, 0x43800000); sets to 1 the byte +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eiledorf_GetNode_SetGoalNode_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00752130 push 0xFFFFFFFF
    Push(c, 0x366BA0u);  // 00752132 push 0x366BA0
    c.eax = R32(c.fs_base);  // 00752137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075213D push eax
    W32(c.fs_base, c.esp);  // 0075213E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00752145 sub esp, 0x18
    Push(c, c.ebx);  // 00752148 push ebx
    Push(c, c.ebp);  // 00752149 push ebp
    Push(c, c.esi);  // 0075214A push esi
    Push(c, c.edi);  // 0075214B push edi
    Push(c, 0x82DDA8u);  // 0075214C push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00752151 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075215A);  // 00752155 call 0x0011EB50
    c.edi = 0u;  // 0075215A xor edi, edi
    Push(c, 0x81F8C0u);  // 0075215C push 0x81F8C0
    c.ecx = c.esp + 0x18u;  // 00752161 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.edi);  // 00752165 mov [esp+0x34], edi
    CallAt(c, 0x0011EB50, 0x0075216E);  // 00752169 call 0x0011EB50
    Push(c, c.edi);  // 0075216E push edi
    Push(c, c.edi);  // 0075216F push edi
    c.eax = c.esp + 0x20u;  // 00752170 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00752174 push eax
    c.ecx = c.esp + 0x20u;  // 00752175 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00752179 push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0075217A mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221CCu), 0x00752185);  // 0075217F call [0x009221CC]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00752185 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00752188 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x10u, c.eax);  // 0075218D mov [esp+0x10], eax
    if (ua == ub) {  // 00752191 jnz 0x00752197
        W32(c.esp + 0x10u, c.edi);  // 00752193 mov [esp+0x10], edi
    }
    c.eax = R32(0x922044u);  // 00752197 mov eax, [0x00922044]
    c.edx = c.esp + 0x10u;  // 0075219C lea edx, [esp+0x10]
    Push(c, c.edx);  // 007521A0 push edx
    Push(c, c.eax);  // 007521A1 push eax
    CallAt(c, R32(0x922618u), 0x007521A8);  // 007521A2 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007521A8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007521AB lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 007521AF mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x007521B9);  // 007521B4 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 007521B9 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebp);  // 007521BD mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x007521C6);  // 007521C1 call 0x0011D640
    Push(c, 0x82DDA8u);  // 007521C6 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007521CB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007521D4);  // 007521CF call 0x0011EB50
    Push(c, 0x81F8B8u);  // 007521D4 push 0x81F8B8
    c.ecx = c.esp + 0x18u;  // 007521D9 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x2u);  // 007521DD mov dword ptr [esp+0x34], 0x02
    CallAt(c, 0x0011EB50, 0x007521EA);  // 007521E5 call 0x0011EB50
    Push(c, c.edi);  // 007521EA push edi
    Push(c, c.edi);  // 007521EB push edi
    c.ecx = c.esp + 0x18u;  // 007521EC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007521F0 push ecx
    c.edx = c.esp + 0x20u;  // 007521F1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 007521F5 push edx
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 007521F6 mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221CCu), 0x00752201);  // 007521FB call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00752201 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 00752206 mov [esp+0x18], eax
    if (ua == ub) {  // 0075220A jnz 0x00752210
        W32(c.esp + 0x18u, c.edi);  // 0075220C mov [esp+0x18], edi
    }
    c.eax = R32(0x922030u);  // 00752210 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 00752215 mov eax, [eax+0x848]
    c.ecx = c.esp + 0x18u;  // 0075221B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075221F push ecx
    Push(c, c.eax);  // 00752220 push eax
    CallAt(c, R32(0x922688u), 0x00752227);  // 00752221 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00752227 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075222A lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0075222E mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x00752238);  // 00752233 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00752238 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0075223C mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x00752245);  // 00752240 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00752245 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075224A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00752253);  // 0075224E call 0x0011EB50
    c.ebx = 0x4u;  // 00752253 mov ebx, 0x04
    Push(c, 0x81F8B0u);  // 00752258 push 0x81F8B0
    c.ecx = c.esp + 0x18u;  // 0075225D lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00752261 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0075226A);  // 00752265 call 0x0011EB50
    Push(c, c.edi);  // 0075226A push edi
    Push(c, c.edi);  // 0075226B push edi
    c.edx = c.esp + 0x18u;  // 0075226C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00752270 push edx
    c.eax = c.esp + 0x20u;  // 00752271 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00752275 push eax
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 00752276 mov byte ptr [esp+0x40], 0x05
    CallAt(c, R32(0x9221CCu), 0x00752281);  // 0075227B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00752281 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 00752286 mov [esp+0x18], eax
    if (ua == ub) {  // 0075228A jnz 0x00752290
        W32(c.esp + 0x18u, c.edi);  // 0075228C mov [esp+0x18], edi
    }
    c.ecx = R32(0x922030u);  // 00752290 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 00752296 mov eax, [ecx+0x908]
    c.edx = c.esp + 0x18u;  // 0075229C lea edx, [esp+0x18]
    Push(c, c.edx);  // 007522A0 push edx
    Push(c, c.eax);  // 007522A1 push eax
    CallAt(c, R32(0x922688u), 0x007522A8);  // 007522A2 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 007522A8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007522AB lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 007522AF mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x007522B8);  // 007522B3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007522B8 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 007522BC mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x007522C5);  // 007522C0 call 0x0011D640
    c.eax = R32(0x922030u);  // 007522C5 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x93Cu)));  // 007522CA mov cl, byte ptr [eax+0x93C]
    if ((c.ecx & 0xFF) == 0) {  // 007522D2 jnz 0x007522EE
        c.eax = R32(c.eax + 0x4u);  // 007522D4 mov eax, [eax+0x04]
        c.ecx = 0xE1985AFEu;  // 007522D7 mov ecx, 0xE1985AFE
        Push(c, c.ecx);  // 007522DC push ecx
        Push(c, c.ecx);  // 007522DD push ecx
        c.ecx = c.esp;  // 007522DE mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 007522E0 mov [esp+0x20], esp
        W32(c.ecx, c.eax);  // 007522E4 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x007522EB);  // 007522E6 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 007522EB add esp, 0x08
    }
    Push(c, c.ecx);  // 007522EE push ecx
    c.ecx = c.esp;  // 007522EF mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007522F1 mov [esp+0x1C], esp
    Push(c, 0x81F37Cu);  // 007522F5 push 0x81F37C
    CallAt(c, 0x0011EB50, 0x007522FF);  // 007522FA call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x00752304);  // 007522FF call 0x00749AE0
    c.ecx = c.esp;  // 00752304 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00752306 mov [esp+0x1C], esp
    Push(c, 0x81F8A4u);  // 0075230A push 0x81F8A4
    CallAt(c, 0x0011EB50, 0x00752314);  // 0075230F call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x00752319);  // 00752314 call 0x00749AE0
    c.eax = R32(0x922030u);  // 00752319 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075231E add esp, 0x04
    if (c.eax != c.edi) {  // 00752323 jz 0x0075232A
        c.eax = c.eax + 0x4u;  // 00752325 add eax, 0x04
        goto loc_0075232C;  // 00752328 jmp 0x0075232C
    }
    c.eax = 0u;  // 0075232A xor eax, eax
loc_0075232C:
    c.esi = R32(c.eax);  // 0075232C mov esi, [eax]
    Push(c, 0xCu);  // 0075232E push 0x0C
    CallAt(c, R32(0x922928u), 0x00752336);  // 00752330 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00752336 add esp, 0x04
    if (c.eax != c.edi) {  // 0075233B jz 0x0075234F
        W32(c.eax, 0x7F5BA0u);  // 0075233D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x73DF70u);  // 00752343 mov dword ptr [eax+0x04], 0x73DF70
        W32(c.eax + 0x8u, c.esi);  // 0075234A mov [eax+0x08], esi
        goto loc_00752351;  // 0075234D jmp 0x00752351
    }
    c.eax = 0u;  // 0075234F xor eax, eax
loc_00752351:
    Push(c, c.edi);  // 00752351 push edi
    Push(c, c.eax);  // 00752352 push eax
    Push(c, c.esi);  // 00752353 push esi
    Push(c, c.edi);  // 00752354 push edi
    Push(c, c.edi);  // 00752355 push edi
    Push(c, c.edi);  // 00752356 push edi
    CallAt(c, R32(0x92216Cu), 0x0075235D);  // 00752357 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0075235D mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 00752362 add esp, 0x18
    if (c.eax != c.edi) {  // 00752367 jz 0x0075236E
        c.eax = c.eax + 0x4u;  // 00752369 add eax, 0x04
        goto loc_00752370;  // 0075236C jmp 0x00752370
    }
    c.eax = 0u;  // 0075236E xor eax, eax
loc_00752370:
    c.esi = R32(c.eax);  // 00752370 mov esi, [eax]
    Push(c, 0xCu);  // 00752372 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075237A);  // 00752374 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075237A add esp, 0x04
    if (c.eax != c.edi) {  // 0075237F jz 0x00752393
        W32(c.eax, 0x7F5BA0u);  // 00752381 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74F460u);  // 00752387 mov dword ptr [eax+0x04], 0x74F460
        W32(c.eax + 0x8u, c.esi);  // 0075238E mov [eax+0x08], esi
        goto loc_00752395;  // 00752391 jmp 0x00752395
    }
    c.eax = 0u;  // 00752393 xor eax, eax
loc_00752395:
    Push(c, c.edi);  // 00752395 push edi
    Push(c, c.eax);  // 00752396 push eax
    Push(c, c.esi);  // 00752397 push esi
    Push(c, c.edi);  // 00752398 push edi
    Push(c, c.edi);  // 00752399 push edi
    Push(c, c.edi);  // 0075239A push edi
    CallAt(c, R32(0x92216Cu), 0x007523A1);  // 0075239B call [0x0092216C]
    c.eax = R32(0x922030u);  // 007523A1 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 007523A6 add esp, 0x18
    if (c.eax != c.edi) {  // 007523AB jz 0x007523B2
        c.eax = c.eax + 0x4u;  // 007523AD add eax, 0x04
        goto loc_007523B4;  // 007523B0 jmp 0x007523B4
    }
    c.eax = 0u;  // 007523B2 xor eax, eax
loc_007523B4:
    c.esi = R32(c.eax);  // 007523B4 mov esi, [eax]
    Push(c, 0xCu);  // 007523B6 push 0x0C
    CallAt(c, R32(0x922928u), 0x007523BE);  // 007523B8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007523BE add esp, 0x04
    if (c.eax != c.edi) {  // 007523C3 jz 0x007523D7
        W32(c.eax, 0x7F5BA0u);  // 007523C5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74CEB0u);  // 007523CB mov dword ptr [eax+0x04], 0x74CEB0
        W32(c.eax + 0x8u, c.esi);  // 007523D2 mov [eax+0x08], esi
        goto loc_007523D9;  // 007523D5 jmp 0x007523D9
    }
    c.eax = 0u;  // 007523D7 xor eax, eax
loc_007523D9:
    Push(c, c.edi);  // 007523D9 push edi
    Push(c, c.eax);  // 007523DA push eax
    Push(c, c.esi);  // 007523DB push esi
    Push(c, c.edi);  // 007523DC push edi
    Push(c, c.edi);  // 007523DD push edi
    Push(c, c.edi);  // 007523DE push edi
    CallAt(c, R32(0x92216Cu), 0x007523E5);  // 007523DF call [0x0092216C]
    c.eax = R32(0x922030u);  // 007523E5 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 007523EA add esp, 0x18
    if (c.eax != c.edi) {  // 007523EF jz 0x007523F6
        c.eax = c.eax + 0x4u;  // 007523F1 add eax, 0x04
        goto loc_007523F8;  // 007523F4 jmp 0x007523F8
    }
    c.eax = 0u;  // 007523F6 xor eax, eax
loc_007523F8:
    c.esi = R32(c.eax);  // 007523F8 mov esi, [eax]
    Push(c, 0xCu);  // 007523FA push 0x0C
    CallAt(c, R32(0x922928u), 0x00752402);  // 007523FC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00752402 add esp, 0x04
    if (c.eax != c.edi) {  // 00752407 jz 0x0075241B
        W32(c.eax, 0x7F5BA0u);  // 00752409 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74F9C0u);  // 0075240F mov dword ptr [eax+0x04], 0x74F9C0
        W32(c.eax + 0x8u, c.esi);  // 00752416 mov [eax+0x08], esi
        goto loc_0075241D;  // 00752419 jmp 0x0075241D
    }
    c.eax = 0u;  // 0075241B xor eax, eax
loc_0075241D:
    Push(c, c.edi);  // 0075241D push edi
    Push(c, c.eax);  // 0075241E push eax
    Push(c, c.esi);  // 0075241F push esi
    Push(c, c.edi);  // 00752420 push edi
    Push(c, c.edi);  // 00752421 push edi
    Push(c, c.edi);  // 00752422 push edi
    CallAt(c, R32(0x92216Cu), 0x00752429);  // 00752423 call [0x0092216C]
    c.eax = R32(0x922030u);  // 00752429 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0075242E add esp, 0x18
    if (c.eax != c.edi) {  // 00752433 jz 0x0075243A
        c.eax = c.eax + 0x4u;  // 00752435 add eax, 0x04
        goto loc_0075243C;  // 00752438 jmp 0x0075243C
    }
    c.eax = 0u;  // 0075243A xor eax, eax
loc_0075243C:
    c.esi = R32(c.eax);  // 0075243C mov esi, [eax]
    Push(c, 0xCu);  // 0075243E push 0x0C
    CallAt(c, R32(0x922928u), 0x00752446);  // 00752440 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00752446 add esp, 0x04
    if (c.eax != c.edi) {  // 0075244B jz 0x0075245F
        W32(c.eax, 0x7F5BA0u);  // 0075244D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74FF50u);  // 00752453 mov dword ptr [eax+0x04], 0x74FF50
        W32(c.eax + 0x8u, c.esi);  // 0075245A mov [eax+0x08], esi
        goto loc_00752461;  // 0075245D jmp 0x00752461
    }
    c.eax = 0u;  // 0075245F xor eax, eax
loc_00752461:
    Push(c, c.edi);  // 00752461 push edi
    Push(c, c.eax);  // 00752462 push eax
    Push(c, c.esi);  // 00752463 push esi
    Push(c, c.edi);  // 00752464 push edi
    Push(c, c.edi);  // 00752465 push edi
    Push(c, c.edi);  // 00752466 push edi
    CallAt(c, R32(0x92216Cu), 0x0075246D);  // 00752467 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0075246D mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 00752472 add esp, 0x18
    if (c.eax != c.edi) {  // 00752477 jz 0x0075247E
        c.eax = c.eax + 0x4u;  // 00752479 add eax, 0x04
        goto loc_00752480;  // 0075247C jmp 0x00752480
    }
    c.eax = 0u;  // 0075247E xor eax, eax
loc_00752480:
    c.esi = R32(c.eax);  // 00752480 mov esi, [eax]
    Push(c, 0xCu);  // 00752482 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075248A);  // 00752484 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075248A add esp, 0x04
    if (c.eax != c.edi) {  // 0075248F jz 0x007524A3
        W32(c.eax, 0x7F5BA0u);  // 00752491 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74D3E0u);  // 00752497 mov dword ptr [eax+0x04], 0x74D3E0
        W32(c.eax + 0x8u, c.esi);  // 0075249E mov [eax+0x08], esi
        goto loc_007524A5;  // 007524A1 jmp 0x007524A5
    }
    c.eax = 0u;  // 007524A3 xor eax, eax
loc_007524A5:
    Push(c, c.edi);  // 007524A5 push edi
    Push(c, c.eax);  // 007524A6 push eax
    Push(c, c.esi);  // 007524A7 push esi
    Push(c, c.edi);  // 007524A8 push edi
    Push(c, c.edi);  // 007524A9 push edi
    Push(c, c.edi);  // 007524AA push edi
    CallAt(c, R32(0x92216Cu), 0x007524B1);  // 007524AB call [0x0092216C]
    c.eax = R32(0x922030u);  // 007524B1 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8D1u)));  // 007524B6 mov cl, byte ptr [eax+0x8D1]
    c.esp = c.esp + 0x18u;  // 007524BC add esp, 0x18
    if ((c.ecx & 0xFF) == 0) {  // 007524C1 jnz 0x007524E2
        c.edx = R32(c.eax + 0x4u);  // 007524C3 mov edx, [eax+0x04]
        c.ecx = 0xCFC6D8B4u;  // 007524C6 mov ecx, 0xCFC6D8B4
        Push(c, c.ecx);  // 007524CB push ecx
        Push(c, c.ecx);  // 007524CC push ecx
        c.ecx = c.esp;  // 007524CD mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 007524CF mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 007524D3 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x007524DA);  // 007524D5 call 0x0011E570
        c.eax = R32(0x922030u);  // 007524DA mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 007524DF add esp, 0x08
    }
    if (c.eax != c.edi) {  // 007524E4 jz 0x007524EB
        c.eax = c.eax + 0x4u;  // 007524E6 add eax, 0x04
        goto loc_007524ED;  // 007524E9 jmp 0x007524ED
    }
    c.eax = 0u;  // 007524EB xor eax, eax
loc_007524ED:
    c.eax = R32(c.eax);  // 007524ED mov eax, [eax]
    Push(c, 0x799F38C6u);  // 007524EF push 0x799F38C6
    Push(c, c.eax);  // 007524F4 push eax
    CallAt(c, R32(0x9221A4u), 0x007524FB);  // 007524F5 call [0x009221A4]
    c.eax = R32(0x922030u);  // 007524FB mov eax, [0x00922030]
    c.xmm[0] = X86Xmm{};  // 00752500 xorps xmm0, xmm0
    c.esp = c.esp + 0x8u;  // 00752503 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00752506 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075250B lea ecx, [esp+0x14]
    W32(c.eax + 0x950u, c.xmm[0].u[0]);  // 0075250F movss [eax+0x950], xmm0
    CallAt(c, 0x0011EB50, 0x0075251C);  // 00752517 call 0x0011EB50
    c.ebx = 0x6u;  // 0075251C mov ebx, 0x06
    Push(c, 0x81F890u);  // 00752521 push 0x81F890
    c.ecx = c.esp + 0x18u;  // 00752526 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0075252A mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00752533);  // 0075252E call 0x0011EB50
    Push(c, c.edi);  // 00752533 push edi
    Push(c, c.edi);  // 00752534 push edi
    c.ecx = c.esp + 0x18u;  // 00752535 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00752539 push ecx
    c.edx = c.esp + 0x20u;  // 0075253A lea edx, [esp+0x20]
    Push(c, c.edx);  // 0075253E push edx
    W8(c.esp + 0x40u, uint8_t(0x7u));  // 0075253F mov byte ptr [esp+0x40], 0x07
    CallAt(c, R32(0x9221CCu), 0x0075254A);  // 00752544 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075254A add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 0075254F mov [esp+0x18], eax
    if (ua == ub) {  // 00752553 jnz 0x00752559
        W32(c.esp + 0x18u, c.edi);  // 00752555 mov [esp+0x18], edi
    }
    c.ecx = R32(0x922044u);  // 00752559 mov ecx, [0x00922044]
    c.eax = c.esp + 0x18u;  // 0075255F lea eax, [esp+0x18]
    Push(c, c.eax);  // 00752563 push eax
    Push(c, c.ecx);  // 00752564 push ecx
    CallAt(c, R32(0x922618u), 0x0075256B);  // 00752565 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0075256B add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075256E lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00752572 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075257B);  // 00752576 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075257B lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0075257F mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x00752588);  // 00752583 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00752588 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075258D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00752596);  // 00752591 call 0x0011EB50
    c.ebx = 0x8u;  // 00752596 mov ebx, 0x08
    Push(c, 0x81F888u);  // 0075259B push 0x81F888
    c.ecx = c.esp + 0x18u;  // 007525A0 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 007525A4 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x007525AD);  // 007525A8 call 0x0011EB50
    Push(c, c.edi);  // 007525AD push edi
    Push(c, c.edi);  // 007525AE push edi
    c.edx = c.esp + 0x18u;  // 007525AF lea edx, [esp+0x18]
    Push(c, c.edx);  // 007525B3 push edx
    c.eax = c.esp + 0x20u;  // 007525B4 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007525B8 push eax
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 007525B9 mov byte ptr [esp+0x40], 0x09
    CallAt(c, R32(0x9221CCu), 0x007525C4);  // 007525BE call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007525C4 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 007525C9 mov [esp+0x18], eax
    if (ua == ub) {  // 007525CD jnz 0x007525D3
        W32(c.esp + 0x18u, c.edi);  // 007525CF mov [esp+0x18], edi
    }
    c.ecx = R32(0x922030u);  // 007525D3 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x848u);  // 007525D9 mov eax, [ecx+0x848]
    c.edx = c.esp + 0x18u;  // 007525DF lea edx, [esp+0x18]
    Push(c, c.edx);  // 007525E3 push edx
    Push(c, c.eax);  // 007525E4 push eax
    CallAt(c, R32(0x922688u), 0x007525EB);  // 007525E5 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 007525EB add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007525EE lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 007525F2 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x007525FB);  // 007525F6 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007525FB lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 007525FF mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x00752608);  // 00752603 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00752608 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075260D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00752616);  // 00752611 call 0x0011EB50
    c.ebx = 0xAu;  // 00752616 mov ebx, 0x0A
    Push(c, 0x81F880u);  // 0075261B push 0x81F880
    c.ecx = c.esp + 0x18u;  // 00752620 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00752624 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0075262D);  // 00752628 call 0x0011EB50
    Push(c, c.edi);  // 0075262D push edi
    Push(c, c.edi);  // 0075262E push edi
    c.eax = c.esp + 0x18u;  // 0075262F lea eax, [esp+0x18]
    Push(c, c.eax);  // 00752633 push eax
    c.ecx = c.esp + 0x20u;  // 00752634 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00752638 push ecx
    W8(c.esp + 0x40u, uint8_t(0xBu));  // 00752639 mov byte ptr [esp+0x40], 0x0B
    CallAt(c, R32(0x9221CCu), 0x00752644);  // 0075263E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00752644 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 00752649 mov [esp+0x18], eax
    if (ua == ub) {  // 0075264D jnz 0x00752653
        W32(c.esp + 0x18u, c.edi);  // 0075264F mov [esp+0x18], edi
    }
    c.edx = R32(0x922030u);  // 00752653 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 00752659 mov eax, [edx+0x908]
    c.ecx = c.esp + 0x18u;  // 0075265F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00752663 push ecx
    Push(c, c.eax);  // 00752664 push eax
    CallAt(c, R32(0x922688u), 0x0075266B);  // 00752665 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0075266B add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075266E lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00752672 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075267B);  // 00752676 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075267B lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0075267F mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x00752688);  // 00752683 call 0x0011D640
    c.eax = R32(0x922030u);  // 00752688 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x96Bu)));  // 0075268D mov cl, byte ptr [eax+0x96B]
    if ((c.ecx & 0xFF) == 0) {  // 00752695 jnz 0x007526B1
        c.edx = R32(c.eax + 0x4u);  // 00752697 mov edx, [eax+0x04]
        c.ecx = 0xE52479D1u;  // 0075269A mov ecx, 0xE52479D1
        Push(c, c.ecx);  // 0075269F push ecx
        Push(c, c.ecx);  // 007526A0 push ecx
        c.ecx = c.esp;  // 007526A1 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 007526A3 mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 007526A7 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x007526AE);  // 007526A9 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 007526AE add esp, 0x08
    }
    Push(c, c.ecx);  // 007526B1 push ecx
    c.ecx = c.esp;  // 007526B2 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007526B4 mov [esp+0x1C], esp
    Push(c, 0x81F3D4u);  // 007526B8 push 0x81F3D4
    CallAt(c, 0x0011EB50, 0x007526C2);  // 007526BD call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x007526C7);  // 007526C2 call 0x00749AE0
    c.esp = c.esp + 0x4u;  // 007526C7 add esp, 0x04
    Push(c, 0x82DDA8u);  // 007526CA push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007526CF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007526D8);  // 007526D3 call 0x0011EB50
    Push(c, 0x81F868u);  // 007526D8 push 0x81F868
    c.ecx = c.esp + 0x18u;  // 007526DD lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0xCu);  // 007526E1 mov dword ptr [esp+0x34], 0x0C
    CallAt(c, 0x0011EB50, 0x007526EE);  // 007526E9 call 0x0011EB50
    Push(c, c.edi);  // 007526EE push edi
    Push(c, c.edi);  // 007526EF push edi
    c.eax = c.esp + 0x18u;  // 007526F0 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007526F4 push eax
    c.ecx = c.esp + 0x20u;  // 007526F5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 007526F9 push ecx
    W8(c.esp + 0x40u, uint8_t(0xDu));  // 007526FA mov byte ptr [esp+0x40], 0x0D
    CallAt(c, R32(0x9221CCu), 0x00752705);  // 007526FF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00752705 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 0075270A mov [esp+0x18], eax
    if (ua == ub) {  // 0075270E jnz 0x00752714
        W32(c.esp + 0x18u, c.edi);  // 00752710 mov [esp+0x18], edi
    }
    c.eax = R32(0x922044u);  // 00752714 mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 00752719 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075271D push edx
    Push(c, c.eax);  // 0075271E push eax
    CallAt(c, R32(0x922618u), 0x00752725);  // 0075271F call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00752725 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00752728 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0xCu));  // 0075272C mov byte ptr [esp+0x30], 0x0C
    CallAt(c, 0x0011D640, 0x00752736);  // 00752731 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00752736 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0075273A mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x00752743);  // 0075273E call 0x0011D640
    c.ecx = R32(0x922030u);  // 00752743 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x848u);  // 00752749 mov edx, [ecx+0x848]
    Push(c, 0x43800000u);  // 0075274F push 0x43800000
    Push(c, c.edx);  // 00752754 push edx
    CallAt(c, R32(0x922DF4u), 0x0075275B);  // 00752755 call [0x00922DF4]
    c.eax = R32(0x922030u);  // 0075275B mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x908u);  // 00752760 mov ecx, [eax+0x908]
    Push(c, 0x43800000u);  // 00752766 push 0x43800000
    Push(c, c.ecx);  // 0075276B push ecx
    CallAt(c, R32(0x922DF4u), 0x00752772);  // 0075276C call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 00752772 add esp, 0x10
    Push(c, 0x82DDA8u);  // 00752775 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075277A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00752783);  // 0075277E call 0x0011EB50
    c.ebx = 0xEu;  // 00752783 mov ebx, 0x0E
    Push(c, 0x81EE34u);  // 00752788 push 0x81EE34
    c.ecx = c.esp + 0x18u;  // 0075278D lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00752791 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0075279A);  // 00752795 call 0x0011EB50
    Push(c, c.edi);  // 0075279A push edi
    Push(c, c.edi);  // 0075279B push edi
    c.edx = c.esp + 0x18u;  // 0075279C lea edx, [esp+0x18]
    Push(c, c.edx);  // 007527A0 push edx
    c.eax = c.esp + 0x20u;  // 007527A1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007527A5 push eax
    W8(c.esp + 0x40u, uint8_t(0xFu));  // 007527A6 mov byte ptr [esp+0x40], 0x0F
    CallAt(c, R32(0x9221CCu), 0x007527B1);  // 007527AB call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007527B1 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 007527B6 mov [esp+0x18], eax
    if (ua == ub) {  // 007527BA jnz 0x007527C0
        W32(c.esp + 0x18u, c.edi);  // 007527BC mov [esp+0x18], edi
    }
    c.ecx = R32(0x922030u);  // 007527C0 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x848u);  // 007527C6 mov eax, [ecx+0x848]
    c.edx = c.esp + 0x18u;  // 007527CC lea edx, [esp+0x18]
    Push(c, c.edx);  // 007527D0 push edx
    Push(c, c.eax);  // 007527D1 push eax
    CallAt(c, R32(0x922688u), 0x007527D8);  // 007527D2 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 007527D8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007527DB lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 007527DF mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x007527E8);  // 007527E3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007527E8 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 007527EC mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x007527F5);  // 007527F0 call 0x0011D640
    Push(c, 0x82DDA8u);  // 007527F5 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007527FA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00752803);  // 007527FE call 0x0011EB50
    c.ebx = 0x10u;  // 00752803 mov ebx, 0x10
    Push(c, 0x81EE20u);  // 00752808 push 0x81EE20
    c.ecx = c.esp + 0x18u;  // 0075280D lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00752811 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0075281A);  // 00752815 call 0x0011EB50
    Push(c, c.edi);  // 0075281A push edi
    Push(c, c.edi);  // 0075281B push edi
    c.eax = c.esp + 0x18u;  // 0075281C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00752820 push eax
    c.ecx = c.esp + 0x20u;  // 00752821 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00752825 push ecx
    W8(c.esp + 0x40u, uint8_t(0x11u));  // 00752826 mov byte ptr [esp+0x40], 0x11
    CallAt(c, R32(0x9221CCu), 0x00752831);  // 0075282B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00752831 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 00752836 mov [esp+0x18], eax
    if (ua == ub) {  // 0075283A jnz 0x00752840
        W32(c.esp + 0x18u, c.edi);  // 0075283C mov [esp+0x18], edi
    }
    c.edx = R32(0x922030u);  // 00752840 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 00752846 mov eax, [edx+0x908]
    c.ecx = c.esp + 0x18u;  // 0075284C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00752850 push ecx
    Push(c, c.eax);  // 00752851 push eax
    CallAt(c, R32(0x922688u), 0x00752858);  // 00752852 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00752858 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075285B lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075285F mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00752868);  // 00752863 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00752868 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0075286C mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x00752875);  // 00752870 call 0x0011D640
    c.eax = R32(0x922030u);  // 00752875 mov eax, [0x00922030]
    if (c.eax != c.edi) {  // 0075287C jz 0x00752883
        c.esi = c.eax + 0x4u;  // 0075287E lea esi, [eax+0x04]
        goto loc_00752885;  // 00752881 jmp 0x00752885
    }
    c.esi = 0u;  // 00752883 xor esi, esi
loc_00752885:
    c.eax = 0xA0D347BDu;  // 00752885 mov eax, 0xA0D347BD
    Push(c, c.eax);  // 0075288A push eax
    Push(c, c.ecx);  // 0075288B push ecx
    W32(c.esp + 0x20u, c.esp);  // 0075288C mov [esp+0x20], esp
    c.eax = c.esp;  // 00752890 mov eax, esp
    Push(c, c.ecx);  // 00752892 push ecx
    c.ecx = c.esp;  // 00752893 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00752895 mov [esp+0x24], esp
    Push(c, 0x81F724u);  // 00752899 push 0x81F724
    W32(c.eax, 0x2u);  // 0075289E mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x007528A9);  // 007528A4 call 0x0011EB50
    c.edx = R32(c.esi);  // 007528A9 mov edx, [esi]
    Push(c, c.ecx);  // 007528AB push ecx
    c.eax = c.esp;  // 007528AC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 007528AE mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 007528B2 mov [eax], edx
    CallAt(c, 0x007497F0, 0x007528B9);  // 007528B4 call 0x007497F0
    c.esp = c.esp + 0x10u;  // 007528B9 add esp, 0x10
    Push(c, 0x82DDA8u);  // 007528BC push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007528C1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007528CA);  // 007528C5 call 0x0011EB50
    c.ebx = 0x12u;  // 007528CA mov ebx, 0x12
    Push(c, 0x81F850u);  // 007528CF push 0x81F850
    c.ecx = c.esp + 0x18u;  // 007528D4 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 007528D8 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x007528E1);  // 007528DC call 0x0011EB50
    Push(c, c.edi);  // 007528E1 push edi
    Push(c, c.edi);  // 007528E2 push edi
    c.eax = c.esp + 0x18u;  // 007528E3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007528E7 push eax
    c.ecx = c.esp + 0x20u;  // 007528E8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 007528EC push ecx
    W8(c.esp + 0x40u, uint8_t(0x13u));  // 007528ED mov byte ptr [esp+0x40], 0x13
    CallAt(c, R32(0x9221CCu), 0x007528F8);  // 007528F2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007528F8 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 007528FD mov [esp+0x18], eax
    if (ua == ub) {  // 00752901 jnz 0x00752907
        W32(c.esp + 0x18u, c.edi);  // 00752903 mov [esp+0x18], edi
    }
    c.eax = R32(0x922044u);  // 00752907 mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 0075290C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00752910 push edx
    Push(c, c.eax);  // 00752911 push eax
    CallAt(c, R32(0x922618u), 0x00752918);  // 00752912 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00752918 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075291B lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075291F mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00752928);  // 00752923 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00752928 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0075292C mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x00752935);  // 00752930 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00752935 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075293A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00752943);  // 0075293E call 0x0011EB50
    c.ebx = 0x14u;  // 00752943 mov ebx, 0x14
    Push(c, 0x81F848u);  // 00752948 push 0x81F848
    c.ecx = c.esp + 0x18u;  // 0075294D lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00752951 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0075295A);  // 00752955 call 0x0011EB50
    Push(c, c.edi);  // 0075295A push edi
    Push(c, c.edi);  // 0075295B push edi
    c.ecx = c.esp + 0x18u;  // 0075295C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00752960 push ecx
    c.edx = c.esp + 0x20u;  // 00752961 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00752965 push edx
    W8(c.esp + 0x40u, uint8_t(0x15u));  // 00752966 mov byte ptr [esp+0x40], 0x15
    CallAt(c, R32(0x9221CCu), 0x00752971);  // 0075296B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00752971 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 00752976 mov [esp+0x18], eax
    if (ua == ub) {  // 0075297A jnz 0x00752980
        W32(c.esp + 0x18u, c.edi);  // 0075297C mov [esp+0x18], edi
    }
    c.eax = R32(0x922030u);  // 00752980 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 00752985 mov eax, [eax+0x848]
    c.ecx = c.esp + 0x18u;  // 0075298B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075298F push ecx
    Push(c, c.eax);  // 00752990 push eax
    CallAt(c, R32(0x922688u), 0x00752997);  // 00752991 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00752997 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075299A lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075299E mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x007529A7);  // 007529A2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007529A7 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 007529AB mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x007529B4);  // 007529AF call 0x0011D640
    Push(c, 0x82DDA8u);  // 007529B4 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 007529B9 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x007529C2);  // 007529BD call 0x0011EB50
    c.ebx = 0x16u;  // 007529C2 mov ebx, 0x16
    Push(c, 0x81F840u);  // 007529C7 push 0x81F840
    c.ecx = c.esp + 0x24u;  // 007529CC lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.ebx);  // 007529D0 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x007529D9);  // 007529D4 call 0x0011EB50
    Push(c, c.edi);  // 007529D9 push edi
    Push(c, c.edi);  // 007529DA push edi
    c.edx = c.esp + 0x2Cu;  // 007529DB lea edx, [esp+0x2C]
    Push(c, c.edx);  // 007529DF push edx
    c.eax = c.esp + 0x2Cu;  // 007529E0 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 007529E4 push eax
    W8(c.esp + 0x40u, uint8_t(0x17u));  // 007529E5 mov byte ptr [esp+0x40], 0x17
    CallAt(c, R32(0x9221CCu), 0x007529F0);  // 007529EA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007529F0 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x1Cu, c.eax);  // 007529F5 mov [esp+0x1C], eax
    if (ua == ub) {  // 007529F9 jnz 0x007529FF
        W32(c.esp + 0x1Cu, c.edi);  // 007529FB mov [esp+0x1C], edi
    }
    c.ecx = R32(0x922030u);  // 007529FF mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 00752A05 mov eax, [ecx+0x908]
    c.edx = c.esp + 0x1Cu;  // 00752A0B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00752A0F push edx
    Push(c, c.eax);  // 00752A10 push eax
    CallAt(c, R32(0x922688u), 0x00752A17);  // 00752A11 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00752A17 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00752A1A lea ecx, [esp+0x20]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00752A1E mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00752A27);  // 00752A22 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00752A27 lea ecx, [esp+0x24]
    W32(c.esp + 0x30u, c.ebp);  // 00752A2B mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x00752A34);  // 00752A2F call 0x0011D640
    c.eax = R32(0x922030u);  // 00752A34 mov eax, [0x00922030]
    if (c.eax != c.edi) {  // 00752A3B jz 0x00752A42
        c.esi = c.eax + 0x4u;  // 00752A3D lea esi, [eax+0x04]
        goto loc_00752A44;  // 00752A40 jmp 0x00752A44
    }
    c.esi = 0u;  // 00752A42 xor esi, esi
loc_00752A44:
    c.eax = 0xA0D347BEu;  // 00752A44 mov eax, 0xA0D347BE
    Push(c, c.eax);  // 00752A49 push eax
    Push(c, c.ecx);  // 00752A4A push ecx
    W32(c.esp + 0x20u, c.esp);  // 00752A4B mov [esp+0x20], esp
    c.eax = c.esp;  // 00752A4F mov eax, esp
    Push(c, c.ecx);  // 00752A51 push ecx
    c.ecx = c.esp;  // 00752A52 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00752A54 mov [esp+0x24], esp
    Push(c, 0x81F710u);  // 00752A58 push 0x81F710
    W32(c.eax, 0x2u);  // 00752A5D mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x00752A68);  // 00752A63 call 0x0011EB50
    Push(c, c.ecx);  // 00752A68 push ecx
    c.ecx = R32(c.esi);  // 00752A69 mov ecx, [esi]
    c.eax = c.esp;  // 00752A6B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00752A6D mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00752A71 mov [eax], ecx
    CallAt(c, 0x007497F0, 0x00752A78);  // 00752A73 call 0x007497F0
    c.ecx = R32(c.esp + 0x38u);  // 00752A78 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x10u;  // 00752A7C add esp, 0x10
    c.edi = Pop(c);  // 00752A7F pop edi
    c.esi = Pop(c);  // 00752A80 pop esi
    c.ebp = Pop(c);  // 00752A81 pop ebp
    W32(c.fs_base, c.ecx);  // 00752A82 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00752A89 pop ebx
    c.esp = c.esp + 0x24u;  // 00752A8A add esp, 0x24
    return Ret(c);  // 00752A8D ret
}

// BroLvl_eilendorf_NorthTrenchLastBunker (007531D0): calls the script interface's GScr_GetEntArray ("north_trench_trig8"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("nb_walk7"), the script interface's GScr_GetNode ("targetname", "north_trench_chain9"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("last_bunker_approach"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("EIL_ADDL11_SMI_Thatmustbe"), BroLvl_eiledorf_DamageAliveInArray ("north_trench_germans5"), the script interface's GScr_GetEntArray ("last_bunker_entry"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "last_bunker_chain2"), the script interface's GScr_SetGoalNode, Scr_StartThread_ent_str_PROLOGUE ("nb_walk8"), Scr_StartThread_ent_str_f_f_EILEDORF ("lb_germans1"), Scr_StartThread_ent_str_f_ORAN ("spawn_lb_up_germans"), Scr_WaitTill, BroLvl_eilendorf_SpawnGroupByTargetname ("lb_up_germans"), the script interface's GScr_GetNode ("targetname", "last_bunker_chain2b"), the script interface's GScr_SetGoalNode, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 ("lb_germans1"), the script interface's GScr_GetEntArray ("inside_last_bunker"), Scr_WaitTill, BroLvl_eiledorf_DamageAliveInArray ("north_trench_germans6"), BroLvl_eiledorf_DamageAliveInArray ("last_trench_germans"), Scr_Wait, BroLvl_eilendorf_SpawnGroupByTargetname ("lb_stair_germans"), Scr_Wait, the script interface's GScr_GetEntArray ("lb_door"), BroLvl_eiledorf_Ent_RotateYaw_PlaySound_Door_Kick_Metal, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_749A00 ("lb_germans1"), the script interface's GScr_GetNode ("targetname", "last_bunker_chain2a"), the script interface's GScr_SetGoalNode, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "last_bunker_chain3"), the script interface's GScr_SetGoalNode, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_eilendorf_NorthTrenchLastBunker(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007531D0 push 0xFFFFFFFF
    Push(c, 0x366CA6u);  // 007531D2 push 0x366CA6
    c.eax = R32(c.fs_base);  // 007531D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007531DD push eax
    W32(c.fs_base, c.esp);  // 007531DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 007531E5 sub esp, 0x10
    Push(c, c.ebx);  // 007531E8 push ebx
    Push(c, c.ebp);  // 007531E9 push ebp
    Push(c, c.esi);  // 007531EA push esi
    Push(c, c.edi);  // 007531EB push edi
    Push(c, 0x81FA38u);  // 007531EC push 0x81FA38
    c.ecx = c.esp + 0x14u;  // 007531F1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007531FA);  // 007531F5 call 0x0011EB50
    Push(c, 0x1u);  // 007531FA push 0x01
    c.ebp = 0u;  // 007531FC xor ebp, ebp
    Push(c, c.ebp);  // 007531FE push ebp
    Push(c, c.ebp);  // 007531FF push ebp
    c.eax = c.esp + 0x1Cu;  // 00753200 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00753204 push 0xD786B4C
    Push(c, c.eax);  // 00753209 push eax
    W32(c.esp + 0x3Cu, c.ebp);  // 0075320A mov [esp+0x3C], ebp
    CallAt(c, R32(0x9221C4u), 0x00753214);  // 0075320E call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00753214 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00753217 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0075321A lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0075321E mov esi, eax
    W32(c.esp + 0x28u, c.edi);  // 00753220 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00753229);  // 00753224 call 0x0011D640
    Push(c, c.esi);  // 00753229 push esi
    CallAt(c, R32(0x922214u), 0x00753230);  // 0075322A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00753230 add esp, 0x04
    if (c.eax != 0) {  // 00753235 jz 0x0075324E
        c.eax = 0xE2A210CFu;  // 00753237 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0075323C push eax
        Push(c, c.ecx);  // 0075323D push ecx
        c.eax = c.esp;  // 0075323E mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00753240 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 00753244 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0075324B);  // 00753246 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0075324B add esp, 0x08
    }
    c.ecx = R32(0x922030u);  // 0075324E mov ecx, [0x00922030]
    LoadSS(c, 0, R32(0x83ECD0u));  // 00753254 movss xmm0, dword ptr [0x0083ECD0]
    W32(c.ecx + 0x99Cu, c.xmm[0].u[0]);  // 0075325C movss [ecx+0x99C], xmm0
    c.edx = R32(0x922030u);  // 00753264 mov edx, [0x00922030]
    LoadSS(c, 0, R32(0x83EB98u));  // 0075326A movss xmm0, dword ptr [0x0083EB98]
    W32(c.edx + 0x888u, c.xmm[0].u[0]);  // 00753272 movss [edx+0x888], xmm0
    c.eax = R32(0x922030u);  // 0075327A mov eax, [0x00922030]
    LoadSS(c, 0, R32(0x8137B0u));  // 0075327F movss xmm0, dword ptr [0x008137B0]
    W32(c.eax + 0x97Cu, c.xmm[0].u[0]);  // 00753287 movss [eax+0x97C], xmm0
    c.eax = R32(0x922030u);  // 0075328F mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 00753296 jz 0x0075329D
        c.esi = c.eax + 0x4u;  // 00753298 lea esi, [eax+0x04]
        goto loc_0075329F;  // 0075329B jmp 0x0075329F
    }
    c.esi = 0u;  // 0075329D xor esi, esi
loc_0075329F:
    Push(c, 0x81FA2Cu);  // 0075329F push 0x81FA2C
    c.ecx = c.esp + 0x1Cu;  // 007532A4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007532AD);  // 007532A8 call 0x0011EB50
    Push(c, c.eax);  // 007532AD push eax
    Push(c, c.ecx);  // 007532AE push ecx
    c.ecx = R32(c.esi);  // 007532AF mov ecx, [esi]
    c.eax = c.esp;  // 007532B1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007532B3 mov [esp+0x1C], esp
    Push(c, 0x74A330u);  // 007532B7 push 0x74A330
    Push(c, c.ebp);  // 007532BC push ebp
    Push(c, c.ebp);  // 007532BD push ebp
    Push(c, c.ebp);  // 007532BE push ebp
    Push(c, c.ebp);  // 007532BF push ebp
    W32(c.esp + 0x44u, 0x1u);  // 007532C0 mov dword ptr [esp+0x44], 0x01
    W32(c.eax, c.ecx);  // 007532C8 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x007532CF);  // 007532CA call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 007532CF add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 007532D2 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 007532D6 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x007532DF);  // 007532DA call 0x0011D640
    Push(c, 0x82DDA8u);  // 007532DF push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 007532E4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007532ED);  // 007532E8 call 0x0011EB50
    Push(c, 0x81FA18u);  // 007532ED push 0x81FA18
    c.ecx = c.esp + 0x18u;  // 007532F2 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x2u);  // 007532F6 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011EB50, 0x00753303);  // 007532FE call 0x0011EB50
    Push(c, c.ebp);  // 00753303 push ebp
    Push(c, c.ebp);  // 00753304 push ebp
    c.edx = c.esp + 0x20u;  // 00753305 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00753309 push edx
    c.eax = c.esp + 0x20u;  // 0075330A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0075330E push eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0075330F mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221CCu), 0x0075331A);  // 00753314 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075331A add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 0075331F mov [esp+0x10], eax
    if (ua == ub) {  // 00753323 jnz 0x00753329
        W32(c.esp + 0x10u, c.ebp);  // 00753325 mov [esp+0x10], ebp
    }
    c.edx = R32(0x922044u);  // 00753329 mov edx, [0x00922044]
    c.ecx = c.esp + 0x10u;  // 0075332F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00753333 push ecx
    Push(c, c.edx);  // 00753334 push edx
    CallAt(c, R32(0x922618u), 0x0075333B);  // 00753335 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0075333B add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075333E lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 00753342 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D640, 0x0075334C);  // 00753347 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0075334C lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 00753350 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00753359);  // 00753354 call 0x0011D640
    Push(c, 0x81FA00u);  // 00753359 push 0x81FA00
    c.ecx = c.esp + 0x1Cu;  // 0075335E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00753367);  // 00753362 call 0x0011EB50
    Push(c, 0x1u);  // 00753367 push 0x01
    Push(c, c.ebp);  // 00753369 push ebp
    Push(c, c.ebp);  // 0075336A push ebp
    c.eax = c.esp + 0x24u;  // 0075336B lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0075336F push 0xD786B4C
    Push(c, c.eax);  // 00753374 push eax
    W32(c.esp + 0x3Cu, 0x4u);  // 00753375 mov dword ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9221C4u), 0x00753383);  // 0075337D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00753383 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00753386 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0075338A mov esi, eax
    W32(c.esp + 0x28u, c.edi);  // 0075338C mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00753395);  // 00753390 call 0x0011D640
    Push(c, c.esi);  // 00753395 push esi
    CallAt(c, R32(0x922214u), 0x0075339C);  // 00753396 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0075339C add esp, 0x04
    if (c.eax != 0) {  // 007533A1 jz 0x007533BA
        c.eax = 0xE2A210CFu;  // 007533A3 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 007533A8 push eax
        Push(c, c.ecx);  // 007533A9 push ecx
        c.eax = c.esp;  // 007533AA mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 007533AC mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 007533B0 mov [eax], esi
        CallAt(c, 0x0011E570, 0x007533B7);  // 007533B2 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 007533B7 add esp, 0x08
    }
    Push(c, 0x81F9E4u);  // 007533BA push 0x81F9E4
    c.ecx = c.esp + 0x1Cu;  // 007533BF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007533C8);  // 007533C3 call 0x0011EB50
    c.ecx = R32(0x922030u);  // 007533C8 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 007533CE mov eax, [ecx+0x908]
    Push(c, c.ebp);  // 007533D4 push ebp
    Push(c, c.ebp);  // 007533D5 push ebp
    c.edx = c.esp + 0x20u;  // 007533D6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 007533DA push edx
    Push(c, c.eax);  // 007533DB push eax
    W32(c.esp + 0x38u, 0x5u);  // 007533DC mov dword ptr [esp+0x38], 0x05
    CallAt(c, R32(0x92220Cu), 0x007533EA);  // 007533E4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 007533EA add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 007533ED lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 007533F1 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x007533FA);  // 007533F5 call 0x0011D640
    Push(c, c.ecx);  // 007533FA push ecx
    c.ecx = c.esp;  // 007533FB mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007533FD mov [esp+0x1C], esp
    Push(c, 0x81F2D8u);  // 00753401 push 0x81F2D8
    CallAt(c, 0x0011EB50, 0x0075340B);  // 00753406 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x00753410);  // 0075340B call 0x00749AE0
    c.esp = c.esp + 0x4u;  // 00753410 add esp, 0x04
    Push(c, 0x81F9D0u);  // 00753413 push 0x81F9D0
    c.ecx = c.esp + 0x1Cu;  // 00753418 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00753421);  // 0075341C call 0x0011EB50
    Push(c, 0x1u);  // 00753421 push 0x01
    Push(c, c.ebp);  // 00753423 push ebp
    Push(c, c.ebp);  // 00753424 push ebp
    c.eax = c.esp + 0x24u;  // 00753425 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00753429 push 0xD786B4C
    Push(c, c.eax);  // 0075342E push eax
    W32(c.esp + 0x3Cu, 0x6u);  // 0075342F mov dword ptr [esp+0x3C], 0x06
    CallAt(c, R32(0x9221C4u), 0x0075343D);  // 00753437 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075343D add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00753440 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00753444 mov esi, eax
    W32(c.esp + 0x28u, c.edi);  // 00753446 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0075344F);  // 0075344A call 0x0011D640
    Push(c, c.esi);  // 0075344F push esi
    CallAt(c, R32(0x922214u), 0x00753456);  // 00753450 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00753456 add esp, 0x04
    if (c.eax != 0) {  // 0075345B jz 0x00753474
        c.eax = 0xE2A210CFu;  // 0075345D mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00753462 push eax
        Push(c, c.ecx);  // 00753463 push ecx
        c.eax = c.esp;  // 00753464 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00753466 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 0075346A mov [eax], esi
        CallAt(c, 0x0011E570, 0x00753471);  // 0075346C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00753471 add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 00753474 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00753479 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00753482);  // 0075347D call 0x0011EB50
    c.ebx = 0x7u;  // 00753482 mov ebx, 0x07
    Push(c, 0x81F9BCu);  // 00753487 push 0x81F9BC
    c.ecx = c.esp + 0x18u;  // 0075348C lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00753490 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00753499);  // 00753494 call 0x0011EB50
    Push(c, c.ebp);  // 00753499 push ebp
    Push(c, c.ebp);  // 0075349A push ebp
    c.ecx = c.esp + 0x18u;  // 0075349B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075349F push ecx
    c.edx = c.esp + 0x20u;  // 007534A0 lea edx, [esp+0x20]
    Push(c, c.edx);  // 007534A4 push edx
    W8(c.esp + 0x38u, uint8_t(0x8u));  // 007534A5 mov byte ptr [esp+0x38], 0x08
    CallAt(c, R32(0x9221CCu), 0x007534B0);  // 007534AA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007534B0 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 007534B5 mov [esp+0x18], eax
    if (ua == ub) {  // 007534B9 jnz 0x007534BF
        W32(c.esp + 0x18u, c.ebp);  // 007534BB mov [esp+0x18], ebp
    }
    c.ecx = R32(0x922044u);  // 007534BF mov ecx, [0x00922044]
    c.eax = c.esp + 0x18u;  // 007534C5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007534C9 push eax
    Push(c, c.ecx);  // 007534CA push ecx
    CallAt(c, R32(0x922618u), 0x007534D1);  // 007534CB call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007534D1 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007534D4 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 007534D8 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x007534E1);  // 007534DC call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007534E1 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 007534E5 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x007534EE);  // 007534E9 call 0x0011D640
    c.edx = R32(0x922030u);  // 007534EE mov edx, [0x00922030]
    LoadSS(c, 0, R32(0x83ECD0u));  // 007534F4 movss xmm0, dword ptr [0x0083ECD0]
    W32(c.edx + 0x99Cu, c.xmm[0].u[0]);  // 007534FC movss [edx+0x99C], xmm0
    c.eax = R32(0x922030u);  // 00753504 mov eax, [0x00922030]
    LoadSS(c, 0, R32(0x83EB98u));  // 00753509 movss xmm0, dword ptr [0x0083EB98]
    W32(c.eax + 0x888u, c.xmm[0].u[0]);  // 00753511 movss [eax+0x888], xmm0
    c.ecx = R32(0x922030u);  // 00753519 mov ecx, [0x00922030]
    LoadSS(c, 0, R32(0x8137B0u));  // 0075351F movss xmm0, dword ptr [0x008137B0]
    W32(c.ecx + 0x97Cu, c.xmm[0].u[0]);  // 00753527 movss [ecx+0x97C], xmm0
    c.eax = R32(0x922030u);  // 0075352F mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 00753536 jz 0x0075353D
        c.esi = c.eax + 0x4u;  // 00753538 lea esi, [eax+0x04]
        goto loc_0075353F;  // 0075353B jmp 0x0075353F
    }
    c.esi = 0u;  // 0075353D xor esi, esi
loc_0075353F:
    Push(c, 0x81F9B0u);  // 0075353F push 0x81F9B0
    c.ecx = c.esp + 0x1Cu;  // 00753544 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075354D);  // 00753548 call 0x0011EB50
    c.edx = R32(c.esi);  // 0075354D mov edx, [esi]
    Push(c, c.eax);  // 0075354F push eax
    Push(c, c.ecx);  // 00753550 push ecx
    c.eax = c.esp;  // 00753551 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00753553 mov [esp+0x1C], esp
    Push(c, 0x74A330u);  // 00753557 push 0x74A330
    Push(c, c.ebp);  // 0075355C push ebp
    Push(c, c.ebp);  // 0075355D push ebp
    Push(c, c.ebp);  // 0075355E push ebp
    Push(c, c.ebp);  // 0075355F push ebp
    W32(c.esp + 0x44u, 0x9u);  // 00753560 mov dword ptr [esp+0x44], 0x09
    W32(c.eax, c.edx);  // 00753568 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0075356F);  // 0075356A call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0075356F add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 00753572 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 00753576 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0075357F);  // 0075357A call 0x0011D640
    c.eax = R32(0x922030u);  // 0075357F mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 00753586 jz 0x0075358D
        c.esi = c.eax + 0x4u;  // 00753588 lea esi, [eax+0x04]
        goto loc_0075358F;  // 0075358B jmp 0x0075358F
    }
    c.esi = 0u;  // 0075358D xor esi, esi
loc_0075358F:
    Push(c, 0x81F8A4u);  // 0075358F push 0x81F8A4
    c.ecx = c.esp + 0x14u;  // 00753594 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075359D);  // 00753598 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 0075359D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007535A1 push ecx
    c.edx = c.esp + 0x18u;  // 007535A2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007535A6 push edx
    Push(c, c.eax);  // 007535A7 push eax
    Push(c, c.ecx);  // 007535A8 push ecx
    c.ecx = R32(c.esi);  // 007535A9 mov ecx, [esi]
    c.eax = c.esp;  // 007535AB mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007535AD mov [esp+0x2C], esp
    Push(c, 0x7497F0u);  // 007535B1 push 0x7497F0
    Push(c, c.ebp);  // 007535B6 push ebp
    Push(c, c.ebp);  // 007535B7 push ebp
    Push(c, c.ebp);  // 007535B8 push ebp
    c.ebx = 0x3F07786Bu;  // 007535B9 mov ebx, 0x3F07786B
    Push(c, c.ebp);  // 007535BE push ebp
    W32(c.esp + 0x4Cu, 0xAu);  // 007535BF mov dword ptr [esp+0x4C], 0x0A
    W32(c.esp + 0x3Cu, c.ebx);  // 007535C7 mov [esp+0x3C], ebx
    W32(c.esp + 0x38u, 0x3u);  // 007535CB mov dword ptr [esp+0x38], 0x03
    W32(c.eax, c.ecx);  // 007535D3 mov [eax], ecx
    CallAt(c, 0x0075ECA0, 0x007535DA);  // 007535D5 call 0x0075ECA0
    c.esp = c.esp + 0x24u;  // 007535DA add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 007535DD lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 007535E1 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x007535EA);  // 007535E5 call 0x0011D640
    c.eax = R32(0x922030u);  // 007535EA mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 007535F1 jz 0x007535F8
        c.esi = c.eax + 0x4u;  // 007535F3 lea esi, [eax+0x04]
        goto loc_007535FA;  // 007535F6 jmp 0x007535FA
    }
    c.esi = 0u;  // 007535F8 xor esi, esi
loc_007535FA:
    Push(c, 0x81F99Cu);  // 007535FA push 0x81F99C
    c.ecx = c.esp + 0x18u;  // 007535FF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00753608);  // 00753603 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 00753608 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075360C push edx
    Push(c, c.eax);  // 0075360D push eax
    Push(c, c.ecx);  // 0075360E push ecx
    c.ecx = R32(c.esi);  // 0075360F mov ecx, [esi]
    c.eax = c.esp;  // 00753611 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00753613 mov [esp+0x28], esp
    Push(c, 0x7452D0u);  // 00753617 push 0x7452D0
    Push(c, c.ebp);  // 0075361C push ebp
    Push(c, c.ebp);  // 0075361D push ebp
    Push(c, c.ebp);  // 0075361E push ebp
    Push(c, c.ebp);  // 0075361F push ebp
    W32(c.esp + 0x48u, 0xBu);  // 00753620 mov dword ptr [esp+0x48], 0x0B
    W32(c.esp + 0x38u, c.ebx);  // 00753628 mov [esp+0x38], ebx
    W32(c.eax, c.ecx);  // 0075362C mov [eax], ecx
    CallAt(c, 0x004B0850, 0x00753633);  // 0075362E call 0x004B0850
    c.esp = c.esp + 0x20u;  // 00753633 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 00753636 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 0075363A mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00753643);  // 0075363E call 0x0011D640
    c.eax = R32(0x922030u);  // 00753643 mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 0075364A jz 0x00753651
        c.ecx = c.eax + 0x4u;  // 0075364C lea ecx, [eax+0x04]
        goto loc_00753653;  // 0075364F jmp 0x00753653
    }
    c.ecx = 0u;  // 00753651 xor ecx, ecx
loc_00753653:
    c.edx = R32(c.ecx);  // 00753653 mov edx, [ecx]
    c.eax = c.ebx;  // 00753655 mov eax, ebx
    Push(c, c.eax);  // 00753657 push eax
    Push(c, c.ecx);  // 00753658 push ecx
    c.eax = c.esp;  // 00753659 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0075365B mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0075365F mov [eax], edx
    CallAt(c, 0x0011E570, 0x00753666);  // 00753661 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00753666 add esp, 0x04
    W32(c.esp + 0x20u, c.esp);  // 00753669 mov [esp+0x20], esp
    c.eax = c.esp;  // 0075366D mov eax, esp
    Push(c, c.ecx);  // 0075366F push ecx
    c.ecx = c.esp;  // 00753670 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00753672 mov [esp+0x24], esp
    Push(c, 0x81F98Cu);  // 00753676 push 0x81F98C
    W8(c.eax, uint8_t(0x0u));  // 0075367B mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x00753683);  // 0075367E call 0x0011EB50
    CallAt(c, 0x0074A5D0, 0x00753688);  // 00753683 call 0x0074A5D0
    c.esp = c.esp + 0x8u;  // 00753688 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0075368B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00753690 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00753699);  // 00753694 call 0x0011EB50
    Push(c, 0x81F978u);  // 00753699 push 0x81F978
    c.ecx = c.esp + 0x18u;  // 0075369E lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0xCu);  // 007536A2 mov dword ptr [esp+0x2C], 0x0C
    CallAt(c, 0x0011EB50, 0x007536AF);  // 007536AA call 0x0011EB50
    Push(c, c.ebp);  // 007536AF push ebp
    Push(c, c.ebp);  // 007536B0 push ebp
    c.eax = c.esp + 0x18u;  // 007536B1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007536B5 push eax
    c.ecx = c.esp + 0x20u;  // 007536B6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 007536BA push ecx
    W8(c.esp + 0x38u, uint8_t(0xDu));  // 007536BB mov byte ptr [esp+0x38], 0x0D
    CallAt(c, R32(0x9221CCu), 0x007536C6);  // 007536C0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007536C6 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 007536CB mov [esp+0x18], eax
    if (ua == ub) {  // 007536CF jnz 0x007536D5
        W32(c.esp + 0x18u, c.ebp);  // 007536D1 mov [esp+0x18], ebp
    }
    c.eax = R32(0x922044u);  // 007536D5 mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 007536DA lea edx, [esp+0x18]
    Push(c, c.edx);  // 007536DE push edx
    Push(c, c.eax);  // 007536DF push eax
    CallAt(c, R32(0x922618u), 0x007536E6);  // 007536E0 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007536E6 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007536E9 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0xCu));  // 007536ED mov byte ptr [esp+0x28], 0x0C
    CallAt(c, 0x0011D640, 0x007536F7);  // 007536F2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007536F7 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 007536FB mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00753704);  // 007536FF call 0x0011D640
    c.esi = R32(0x922030u);  // 00753704 mov esi, [0x00922030]
    if (c.esi != c.ebp) {  // 0075370C jz 0x00753713
        c.esi = c.esi + 0x4u;  // 0075370E add esi, 0x04
        goto loc_00753715;  // 00753711 jmp 0x00753715
    }
    c.esi = 0u;  // 00753713 xor esi, esi
loc_00753715:
    c.eax = c.ebx;  // 00753715 mov eax, ebx
    Push(c, c.eax);  // 00753717 push eax
    Push(c, c.ecx);  // 00753718 push ecx
    W32(c.esp + 0x24u, c.esp);  // 00753719 mov [esp+0x24], esp
    c.eax = c.esp;  // 0075371D mov eax, esp
    Push(c, c.ecx);  // 0075371F push ecx
    c.ecx = c.esp;  // 00753720 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00753722 mov [esp+0x28], esp
    Push(c, 0x81F8A4u);  // 00753726 push 0x81F8A4
    W32(c.eax, 0x2u);  // 0075372B mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x00753736);  // 00753731 call 0x0011EB50
    Push(c, c.ecx);  // 00753736 push ecx
    c.ecx = R32(c.esi);  // 00753737 mov ecx, [esi]
    c.eax = c.esp;  // 00753739 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0075373B mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0075373F mov [eax], ecx
    CallAt(c, 0x007497F0, 0x00753746);  // 00753741 call 0x007497F0
    c.esp = c.esp + 0x10u;  // 00753746 add esp, 0x10
    Push(c, 0x81F964u);  // 00753749 push 0x81F964
    c.ecx = c.esp + 0x1Cu;  // 0075374E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00753757);  // 00753752 call 0x0011EB50
    Push(c, c.ebp);  // 00753757 push ebp
    Push(c, c.ebp);  // 00753758 push ebp
    Push(c, c.ebp);  // 00753759 push ebp
    c.edx = c.esp + 0x24u;  // 0075375A lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0075375E push 0xD786B4C
    Push(c, c.edx);  // 00753763 push edx
    W32(c.esp + 0x3Cu, 0xEu);  // 00753764 mov dword ptr [esp+0x3C], 0x0E
    CallAt(c, R32(0x9221C4u), 0x00753772);  // 0075376C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00753772 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00753775 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00753779 mov esi, eax
    W32(c.esp + 0x28u, c.edi);  // 0075377B mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00753784);  // 0075377F call 0x0011D640
    Push(c, c.esi);  // 00753784 push esi
    CallAt(c, R32(0x922214u), 0x0075378B);  // 00753785 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0075378B add esp, 0x04
    if (c.eax != 0) {  // 00753790 jz 0x007537A9
        c.eax = 0xE2A210CFu;  // 00753792 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00753797 push eax
        Push(c, c.ecx);  // 00753798 push ecx
        c.eax = c.esp;  // 00753799 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0075379B mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 0075379F mov [eax], esi
        CallAt(c, 0x0011E570, 0x007537A6);  // 007537A1 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 007537A6 add esp, 0x08
    }
    Push(c, c.ecx);  // 007537A9 push ecx
    c.ecx = c.esp;  // 007537AA mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 007537AC mov [esp+0x20], esp
    Push(c, 0x81F310u);  // 007537B0 push 0x81F310
    CallAt(c, 0x0011EB50, 0x007537BA);  // 007537B5 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x007537BF);  // 007537BA call 0x00749AE0
    c.ecx = c.esp;  // 007537BF mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 007537C1 mov [esp+0x20], esp
    Push(c, 0x81F348u);  // 007537C5 push 0x81F348
    CallAt(c, 0x0011EB50, 0x007537CF);  // 007537CA call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x007537D4);  // 007537CF call 0x00749AE0
    Push(c, 0x40000000u);  // 007537D4 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x007537DE);  // 007537D9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007537DE add esp, 0x04
    W32(c.esp + 0x20u, c.esp);  // 007537E1 mov [esp+0x20], esp
    c.eax = c.esp;  // 007537E5 mov eax, esp
    Push(c, c.ecx);  // 007537E7 push ecx
    c.ecx = c.esp;  // 007537E8 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 007537EA mov [esp+0x24], esp
    Push(c, 0x81F950u);  // 007537EE push 0x81F950
    W8(c.eax, uint8_t(0x0u));  // 007537F3 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x007537FB);  // 007537F6 call 0x0011EB50
    CallAt(c, 0x0074A5D0, 0x00753800);  // 007537FB call 0x0074A5D0
    Push(c, 0x3DCCCCCDu);  // 00753800 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0075380A);  // 00753805 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0075380A add esp, 0x0C
    Push(c, 0x81F948u);  // 0075380D push 0x81F948
    c.ecx = c.esp + 0x1Cu;  // 00753812 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075381B);  // 00753816 call 0x0011EB50
    Push(c, c.ebp);  // 0075381B push ebp
    Push(c, c.ebp);  // 0075381C push ebp
    Push(c, c.ebp);  // 0075381D push ebp
    c.eax = c.esp + 0x24u;  // 0075381E lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00753822 push 0xD786B4C
    Push(c, c.eax);  // 00753827 push eax
    W32(c.esp + 0x3Cu, 0xFu);  // 00753828 mov dword ptr [esp+0x3C], 0x0F
    CallAt(c, R32(0x9221C4u), 0x00753836);  // 00753830 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00753836 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00753839 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0075383D mov esi, eax
    W32(c.esp + 0x28u, c.edi);  // 0075383F mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00753848);  // 00753843 call 0x0011D640
    LoadSS(c, 0, R32(0x83EFC8u));  // 00753848 movss xmm0, dword ptr [0x0083EFC8]
    Push(c, c.ecx);  // 00753850 push ecx
    c.eax = c.esp;  // 00753851 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00753853 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00753857 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00753858 movss [eax], xmm0
    c.eax = c.esp;  // 0075385C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0075385E mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00753862 mov [eax], esi
    CallAt(c, 0x00745480, 0x00753869);  // 00753864 call 0x00745480
    c.eax = R32(0x922030u);  // 00753869 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0075386E add esp, 0x08
    if (c.eax != c.ebp) {  // 00753873 jz 0x0075387A
        c.esi = c.eax + 0x4u;  // 00753875 lea esi, [eax+0x04]
        goto loc_0075387C;  // 00753878 jmp 0x0075387C
    }
    c.esi = 0u;  // 0075387A xor esi, esi
loc_0075387C:
    Push(c, c.ecx);  // 0075387C push ecx
    W32(c.esp + 0x20u, c.esp);  // 0075387D mov [esp+0x20], esp
    c.eax = c.esp;  // 00753881 mov eax, esp
    Push(c, c.ecx);  // 00753883 push ecx
    c.ecx = c.esp;  // 00753884 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00753886 mov [esp+0x24], esp
    Push(c, 0x81F8A4u);  // 0075388A push 0x81F8A4
    W32(c.eax, 0x2u);  // 0075388F mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0075389A);  // 00753895 call 0x0011EB50
    Push(c, c.ecx);  // 0075389A push ecx
    c.ecx = R32(c.esi);  // 0075389B mov ecx, [esi]
    c.eax = c.esp;  // 0075389D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0075389F mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 007538A3 mov [eax], ecx
    CallAt(c, 0x00749A00, 0x007538AA);  // 007538A5 call 0x00749A00
    c.esp = c.esp + 0xCu;  // 007538AA add esp, 0x0C
    Push(c, 0x82DDA8u);  // 007538AD push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007538B2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007538BB);  // 007538B6 call 0x0011EB50
    c.ebx = 0x10u;  // 007538BB mov ebx, 0x10
    Push(c, 0x81F934u);  // 007538C0 push 0x81F934
    c.ecx = c.esp + 0x18u;  // 007538C5 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 007538C9 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x007538D2);  // 007538CD call 0x0011EB50
    Push(c, c.ebp);  // 007538D2 push ebp
    Push(c, c.ebp);  // 007538D3 push ebp
    c.edx = c.esp + 0x18u;  // 007538D4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007538D8 push edx
    c.eax = c.esp + 0x20u;  // 007538D9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007538DD push eax
    W8(c.esp + 0x38u, uint8_t(0x11u));  // 007538DE mov byte ptr [esp+0x38], 0x11
    CallAt(c, R32(0x9221CCu), 0x007538E9);  // 007538E3 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007538E9 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 007538EE mov [esp+0x18], eax
    if (ua == ub) {  // 007538F2 jnz 0x007538F8
        W32(c.esp + 0x18u, c.ebp);  // 007538F4 mov [esp+0x18], ebp
    }
    c.edx = R32(0x922044u);  // 007538F8 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 007538FE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00753902 push ecx
    Push(c, c.edx);  // 00753903 push edx
    CallAt(c, R32(0x922618u), 0x0075390A);  // 00753904 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0075390A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075390D lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00753911 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0075391A);  // 00753915 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075391A lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 0075391E mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00753927);  // 00753922 call 0x0011D640
    c.eax = R32(0x922030u);  // 00753927 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x940u)));  // 0075392C mov cl, byte ptr [eax+0x940]
    if ((c.ecx & 0xFF) == 0) {  // 00753934 jnz 0x00753950
        c.eax = R32(c.eax + 0x4u);  // 00753936 mov eax, [eax+0x04]
        c.ecx = 0x5280ABE8u;  // 00753939 mov ecx, 0x5280ABE8
        Push(c, c.ecx);  // 0075393E push ecx
        Push(c, c.ecx);  // 0075393F push ecx
        c.ecx = c.esp;  // 00753940 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 00753942 mov [esp+0x24], esp
        W32(c.ecx, c.eax);  // 00753946 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0075394D);  // 00753948 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0075394D add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 00753950 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00753955 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075395E);  // 00753959 call 0x0011EB50
    c.ebx = 0x12u;  // 0075395E mov ebx, 0x12
    Push(c, 0x81F920u);  // 00753963 push 0x81F920
    c.ecx = c.esp + 0x18u;  // 00753968 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0075396C mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00753975);  // 00753970 call 0x0011EB50
    Push(c, c.ebp);  // 00753975 push ebp
    Push(c, c.ebp);  // 00753976 push ebp
    c.ecx = c.esp + 0x18u;  // 00753977 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075397B push ecx
    c.edx = c.esp + 0x20u;  // 0075397C lea edx, [esp+0x20]
    Push(c, c.edx);  // 00753980 push edx
    W8(c.esp + 0x38u, uint8_t(0x13u));  // 00753981 mov byte ptr [esp+0x38], 0x13
    CallAt(c, R32(0x9221CCu), 0x0075398C);  // 00753986 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075398C add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 00753991 mov [esp+0x18], eax
    if (ua == ub) {  // 00753995 jnz 0x0075399B
        W32(c.esp + 0x18u, c.ebp);  // 00753997 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x922044u);  // 0075399B mov ecx, [0x00922044]
    c.eax = c.esp + 0x18u;  // 007539A1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007539A5 push eax
    Push(c, c.ecx);  // 007539A6 push ecx
    CallAt(c, R32(0x922618u), 0x007539AD);  // 007539A7 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007539AD add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007539B0 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 007539B4 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x007539BD);  // 007539B8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007539BD lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 007539C1 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x007539CA);  // 007539C5 call 0x0011D640
    c.eax = R32(0x922030u);  // 007539CA mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x884u)));  // 007539CF mov cl, byte ptr [eax+0x884]
    if ((c.ecx & 0xFF) == 0) {  // 007539D7 jnz 0x007539F8
        c.edx = R32(c.eax + 0x4u);  // 007539D9 mov edx, [eax+0x04]
        c.ecx = 0x50157D38u;  // 007539DC mov ecx, 0x50157D38
        Push(c, c.ecx);  // 007539E1 push ecx
        Push(c, c.ecx);  // 007539E2 push ecx
        c.ecx = c.esp;  // 007539E3 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 007539E5 mov [esp+0x24], esp
        W32(c.ecx, c.edx);  // 007539E9 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x007539F0);  // 007539EB call 0x0011E570
        c.eax = R32(0x922030u);  // 007539F0 mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 007539F5 add esp, 0x08
    }
    if (c.eax != c.ebp) {  // 007539FA jz 0x00753A01
        c.eax = c.eax + 0x4u;  // 007539FC add eax, 0x04
        goto loc_00753A03;  // 007539FF jmp 0x00753A03
    }
    c.eax = 0u;  // 00753A01 xor eax, eax
loc_00753A03:
    c.esi = R32(c.eax);  // 00753A03 mov esi, [eax]
    Push(c, 0xCu);  // 00753A05 push 0x0C
    CallAt(c, R32(0x922928u), 0x00753A0D);  // 00753A07 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00753A0D add esp, 0x04
    if (c.eax != c.ebp) {  // 00753A12 jz 0x00753A26
        W32(c.eax, 0x7F5BA0u);  // 00753A14 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x752130u);  // 00753A1A mov dword ptr [eax+0x04], 0x752130
        W32(c.eax + 0x8u, c.esi);  // 00753A21 mov [eax+0x08], esi
        goto loc_00753A28;  // 00753A24 jmp 0x00753A28
    }
    c.eax = 0u;  // 00753A26 xor eax, eax
loc_00753A28:
    Push(c, c.ebp);  // 00753A28 push ebp
    Push(c, c.eax);  // 00753A29 push eax
    Push(c, c.esi);  // 00753A2A push esi
    Push(c, c.ebp);  // 00753A2B push ebp
    Push(c, c.ebp);  // 00753A2C push ebp
    Push(c, c.ebp);  // 00753A2D push ebp
    CallAt(c, R32(0x92216Cu), 0x00753A34);  // 00753A2E call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 00753A34 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00753A38 add esp, 0x18
    c.edi = Pop(c);  // 00753A3B pop edi
    c.esi = Pop(c);  // 00753A3C pop esi
    c.ebp = Pop(c);  // 00753A3D pop ebp
    W32(c.fs_base, c.ecx);  // 00753A3E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00753A45 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00753A46 add esp, 0x1C
    return Ret(c);  // 00753A49 ret
}

// BroLvl_eilendorf_CommBunkerDoor (00754B70): calls the script interface's GScr_SaveCheckpoint ("chk4"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "comm_door_node"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "kelly_comm_spot1"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "comm_door_chain"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("pgm455"), BroScr_TriggerOff, the script interface's GScr_GetEntArray ("door_kick_proximity"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "comm_door_node"), the script interface's GScr_GetEntArray ("comm_bunker_door"), BroLvl_eilendorf_SoldierKickMetalDoor, the script interface's GScr_GetNode ("targetname", "smith_comm_spot1"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "kelly_comm_spot1"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_PlaySoundWithNotify ("SQD_KEL_MVT_10_SquadMoveI"), BroLvl_eilendorf_SpawnGroupByTargetname ("comm_germans1"), Scr_Wait, BroLvl_eiledorf_DamageAliveInArray ("fv3_outside_germans"), the script interface's GScr_GetNode ("targetname", "comm_bunker_chain1"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("enter_comm_bunker"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("mid_comm_bunker"), Scr_WaitTill, BroLvl_eiledorf_DamageAliveInArray ("midbunker_germans1"), BroLvl_eiledorf_DamageAliveInArray ("pre_comm_germans"), BroLvl_eiledorf_DamageAliveInArray ("north_trench_early_mg"), the script interface's GScr_GetNode ("targetname", "comm_bunker_chain2"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetNode ("targetname", "smith_comm_spot3"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "kelly_comm_spot3"), the script interface's GScr_SetGoalPosFromNode, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 ("comm_germans2"), the script interface's GScr_SetGoalEntity (2 times), the script interface's GScr_GetEntArray ("exit_comm_bunker"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("nb_walk4"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xEE2890D4, 0x3DCCCCCD, 0x4BEB4305); sets to 1 the byte +0x28 of an object it holds (the level object for a notify); threads of BroLvl_eilendorf_NorthTrenchChains; in an SEH frame, its script strings released
void BroLvl_eilendorf_CommBunkerDoor(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00754B70 push 0xFFFFFFFF
    Push(c, 0x366ECCu);  // 00754B72 push 0x366ECC
    c.eax = R32(c.fs_base);  // 00754B77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00754B7D push eax
    W32(c.fs_base, c.esp);  // 00754B7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00754B85 sub esp, 0x10
    Push(c, c.ebx);  // 00754B88 push ebx
    Push(c, c.ebp);  // 00754B89 push ebp
    Push(c, c.esi);  // 00754B8A push esi
    Push(c, c.edi);  // 00754B8B push edi
    Push(c, 0x800E54u);  // 00754B8C push 0x800E54
    c.ecx = c.esp + 0x14u;  // 00754B91 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00754B9A);  // 00754B95 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 00754B9A mov eax, [esp+0x10]
    c.ebp = 0u;  // 00754B9E xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x28u, c.ebp);  // 00754BA2 mov [esp+0x28], ebp
    if (ua != ub) {  // 00754BA6 jz 0x00754BAD
        c.eax = c.eax + 0x6u;  // 00754BA8 add eax, 0x06
        goto loc_00754BAF;  // 00754BAB jmp 0x00754BAF
    }
    c.eax = 0u;  // 00754BAD xor eax, eax
loc_00754BAF:
    Push(c, c.eax);  // 00754BAF push eax
    CallAt(c, R32(0x922320u), 0x00754BB6);  // 00754BB0 call [0x00922320]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00754BB6 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00754BB9 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00754BBC lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00754BC0 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00754BC9);  // 00754BC4 call 0x0011D640
    c.eax = R32(0x922030u);  // 00754BC9 mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 00754BD0 jz 0x00754BD7
        c.eax = c.eax + 0x4u;  // 00754BD2 add eax, 0x04
        goto loc_00754BD9;  // 00754BD5 jmp 0x00754BD9
    }
    c.eax = 0u;  // 00754BD7 xor eax, eax
loc_00754BD9:
    c.edi = R32(c.eax);  // 00754BD9 mov edi, [eax]
    Push(c, 0xCu);  // 00754BDB push 0x0C
    CallAt(c, R32(0x922928u), 0x00754BE3);  // 00754BDD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00754BE3 add esp, 0x04
    if (c.eax != c.ebp) {  // 00754BE8 jz 0x00754BFC
        W32(c.eax, 0x7F5BA0u);  // 00754BEA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7438B0u);  // 00754BF0 mov dword ptr [eax+0x04], 0x7438B0
        W32(c.eax + 0x8u, c.edi);  // 00754BF7 mov [eax+0x08], edi
        goto loc_00754BFE;  // 00754BFA jmp 0x00754BFE
    }
    c.eax = 0u;  // 00754BFC xor eax, eax
loc_00754BFE:
    Push(c, c.ebp);  // 00754BFE push ebp
    Push(c, c.eax);  // 00754BFF push eax
    Push(c, c.edi);  // 00754C00 push edi
    Push(c, c.ebp);  // 00754C01 push ebp
    Push(c, c.ebp);  // 00754C02 push ebp
    Push(c, c.ebp);  // 00754C03 push ebp
    CallAt(c, R32(0x92216Cu), 0x00754C0A);  // 00754C04 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00754C0A add esp, 0x18
    Push(c, 0x82DDA8u);  // 00754C0D push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00754C12 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00754C1B);  // 00754C16 call 0x0011EB50
    Push(c, 0x81FCF4u);  // 00754C1B push 0x81FCF4
    c.ecx = c.esp + 0x18u;  // 00754C20 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x1u);  // 00754C24 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011EB50, 0x00754C31);  // 00754C2C call 0x0011EB50
    Push(c, c.ebp);  // 00754C31 push ebp
    Push(c, c.ebp);  // 00754C32 push ebp
    c.eax = c.esp + 0x20u;  // 00754C33 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00754C37 push eax
    c.ecx = c.esp + 0x20u;  // 00754C38 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00754C3C push ecx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00754C3D mov byte ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221CCu), 0x00754C48);  // 00754C42 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00754C48 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 00754C4D mov [esp+0x10], eax
    if (ua == ub) {  // 00754C51 jnz 0x00754C57
        W32(c.esp + 0x10u, c.ebp);  // 00754C53 mov [esp+0x10], ebp
    }
    c.edx = R32(0x922030u);  // 00754C57 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 00754C5D mov eax, [edx+0x908]
    c.ecx = c.esp + 0x10u;  // 00754C63 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00754C67 push ecx
    Push(c, c.eax);  // 00754C68 push eax
    CallAt(c, R32(0x922688u), 0x00754C6F);  // 00754C69 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00754C6F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00754C72 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00754C76 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D640, 0x00754C80);  // 00754C7B call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00754C80 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 00754C84 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00754C8D);  // 00754C88 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00754C8D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00754C92 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00754C9B);  // 00754C96 call 0x0011EB50
    c.ebx = 0x3u;  // 00754C9B mov ebx, 0x03
    Push(c, 0x81FCE0u);  // 00754CA0 push 0x81FCE0
    c.ecx = c.esp + 0x18u;  // 00754CA5 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00754CA9 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00754CB2);  // 00754CAD call 0x0011EB50
    Push(c, c.ebp);  // 00754CB2 push ebp
    Push(c, c.ebp);  // 00754CB3 push ebp
    c.edx = c.esp + 0x18u;  // 00754CB4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00754CB8 push edx
    c.eax = c.esp + 0x20u;  // 00754CB9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00754CBD push eax
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 00754CBE mov byte ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221CCu), 0x00754CC9);  // 00754CC3 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00754CC9 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00754CCE mov [esp+0x18], eax
    if (ua == ub) {  // 00754CD2 jnz 0x00754CD8
        W32(c.esp + 0x18u, c.ebp);  // 00754CD4 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x922030u);  // 00754CD8 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x848u);  // 00754CDE mov eax, [ecx+0x848]
    c.edx = c.esp + 0x18u;  // 00754CE4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00754CE8 push edx
    Push(c, c.eax);  // 00754CE9 push eax
    CallAt(c, R32(0x922688u), 0x00754CF0);  // 00754CEA call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00754CF0 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00754CF3 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00754CF7 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00754D00);  // 00754CFB call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00754D00 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00754D04 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00754D0D);  // 00754D08 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00754D0D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00754D12 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00754D1B);  // 00754D16 call 0x0011EB50
    c.ebx = 0x5u;  // 00754D1B mov ebx, 0x05
    Push(c, 0x81FCD0u);  // 00754D20 push 0x81FCD0
    c.ecx = c.esp + 0x18u;  // 00754D25 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00754D29 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00754D32);  // 00754D2D call 0x0011EB50
    Push(c, c.ebp);  // 00754D32 push ebp
    Push(c, c.ebp);  // 00754D33 push ebp
    c.eax = c.esp + 0x18u;  // 00754D34 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00754D38 push eax
    c.ecx = c.esp + 0x20u;  // 00754D39 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00754D3D push ecx
    W8(c.esp + 0x38u, uint8_t(0x6u));  // 00754D3E mov byte ptr [esp+0x38], 0x06
    CallAt(c, R32(0x9221CCu), 0x00754D49);  // 00754D43 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00754D49 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00754D4E mov [esp+0x18], eax
    if (ua == ub) {  // 00754D52 jnz 0x00754D58
        W32(c.esp + 0x18u, c.ebp);  // 00754D54 mov [esp+0x18], ebp
    }
    c.eax = R32(0x922044u);  // 00754D58 mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 00754D5D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00754D61 push edx
    Push(c, c.eax);  // 00754D62 push eax
    CallAt(c, R32(0x922618u), 0x00754D69);  // 00754D63 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00754D69 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00754D6C lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00754D70 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00754D79);  // 00754D74 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00754D79 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00754D7D mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00754D86);  // 00754D81 call 0x0011D640
    Push(c, 0x81FCC8u);  // 00754D86 push 0x81FCC8
    c.ecx = c.esp + 0x1Cu;  // 00754D8B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00754D94);  // 00754D8F call 0x0011EB50
    Push(c, c.ebp);  // 00754D94 push ebp
    Push(c, c.ebp);  // 00754D95 push ebp
    Push(c, c.ebp);  // 00754D96 push ebp
    c.ecx = c.esp + 0x24u;  // 00754D97 lea ecx, [esp+0x24]
    Push(c, 0xEE2890D4u);  // 00754D9B push 0xEE2890D4
    Push(c, c.ecx);  // 00754DA0 push ecx
    W32(c.esp + 0x3Cu, 0x7u);  // 00754DA1 mov dword ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9221C4u), 0x00754DAF);  // 00754DA9 call [0x009221C4]
    c.edi = c.eax;  // 00754DAF mov edi, eax
    c.esp = c.esp + 0x14u;  // 00754DB1 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00754DB4 lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.edi);  // 00754DB8 mov [esp+0x1C], edi
    W32(c.esp + 0x28u, c.esi);  // 00754DBC mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00754DC5);  // 00754DC0 call 0x0011D640
    Push(c, c.edi);  // 00754DC5 push edi
    CallAt(c, R32(0x922214u), 0x00754DCC);  // 00754DC6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00754DCC add esp, 0x04
    if (c.eax != 0) {  // 00754DD1 jz 0x00754DE4
        Push(c, c.ecx);  // 00754DD3 push ecx
        c.eax = c.esp;  // 00754DD4 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00754DD6 mov [esp+0x1C], esp
        W32(c.eax, c.edi);  // 00754DDA mov [eax], edi
        CallAt(c, 0x0019B830, 0x00754DE1);  // 00754DDC call 0x0019B830
        c.esp = c.esp + 0x4u;  // 00754DE1 add esp, 0x04
    }
    Push(c, 0x81FCB4u);  // 00754DE4 push 0x81FCB4
    c.ecx = c.esp + 0x1Cu;  // 00754DE9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00754DF2);  // 00754DED call 0x0011EB50
    Push(c, c.ebp);  // 00754DF2 push ebp
    Push(c, c.ebp);  // 00754DF3 push ebp
    Push(c, c.ebp);  // 00754DF4 push ebp
    c.edx = c.esp + 0x24u;  // 00754DF5 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00754DF9 push 0xD786B4C
    Push(c, c.edx);  // 00754DFE push edx
    W32(c.esp + 0x3Cu, 0x8u);  // 00754DFF mov dword ptr [esp+0x3C], 0x08
    CallAt(c, R32(0x9221C4u), 0x00754E0D);  // 00754E07 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00754E0D add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00754E10 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00754E14 mov edi, eax
    W32(c.esp + 0x28u, c.esi);  // 00754E16 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00754E1F);  // 00754E1A call 0x0011D640
    Push(c, c.edi);  // 00754E1F push edi
    CallAt(c, R32(0x922214u), 0x00754E26);  // 00754E20 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00754E26 add esp, 0x04
    if (c.eax != 0) {  // 00754E2B jz 0x00754E44
        c.eax = 0xE2A210CFu;  // 00754E2D mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00754E32 push eax
        Push(c, c.ecx);  // 00754E33 push ecx
        c.eax = c.esp;  // 00754E34 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00754E36 mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 00754E3A mov [eax], edi
        CallAt(c, 0x0011E570, 0x00754E41);  // 00754E3C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00754E41 add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 00754E44 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00754E49 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00754E52);  // 00754E4D call 0x0011EB50
    c.ebx = 0x9u;  // 00754E52 mov ebx, 0x09
    Push(c, 0x81FCF4u);  // 00754E57 push 0x81FCF4
    c.ecx = c.esp + 0x1Cu;  // 00754E5C lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.ebx);  // 00754E60 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00754E69);  // 00754E64 call 0x0011EB50
    Push(c, c.ebp);  // 00754E69 push ebp
    Push(c, c.ebp);  // 00754E6A push ebp
    c.eax = c.esp + 0x1Cu;  // 00754E6B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00754E6F push eax
    c.ecx = c.esp + 0x24u;  // 00754E70 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00754E74 push ecx
    W8(c.esp + 0x38u, uint8_t(0xAu));  // 00754E75 mov byte ptr [esp+0x38], 0x0A
    CallAt(c, R32(0x9221CCu), 0x00754E80);  // 00754E7A call [0x009221CC]
    c.edi = c.eax;  // 00754E80 mov edi, eax
    c.esp = c.esp + 0x10u;  // 00754E82 add esp, 0x10
    zf = c.edi == c.esi;  // 00754E85 cmp edi, esi
    c.ecx = c.esp + 0x18u;  // 00754E87 lea ecx, [esp+0x18]
    if (zf) c.edi = c.ebp;  // 00754E8B cmovz edi, ebp
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00754E8E mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00754E97);  // 00754E92 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00754E97 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.esi);  // 00754E9B mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00754EA4);  // 00754E9F call 0x0011D640
    Push(c, 0x81EAF4u);  // 00754EA4 push 0x81EAF4
    c.ecx = c.esp + 0x1Cu;  // 00754EA9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00754EB2);  // 00754EAD call 0x0011EB50
    Push(c, c.ebp);  // 00754EB2 push ebp
    Push(c, c.ebp);  // 00754EB3 push ebp
    Push(c, c.ebp);  // 00754EB4 push ebp
    c.edx = c.esp + 0x24u;  // 00754EB5 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00754EB9 push 0xD786B4C
    Push(c, c.edx);  // 00754EBE push edx
    W32(c.esp + 0x3Cu, 0xBu);  // 00754EBF mov dword ptr [esp+0x3C], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00754ECD);  // 00754EC7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00754ECD add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00754ED0 lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 00754ED4 mov ebp, eax
    W32(c.esp + 0x28u, c.esi);  // 00754ED6 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00754EDF);  // 00754EDA call 0x0011D640
    LoadSS(c, 0, R32(0x83EB64u));  // 00754EDF movss xmm0, dword ptr [0x0083EB64]
    Push(c, c.ecx);  // 00754EE7 push ecx
    c.eax = c.esp;  // 00754EE8 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00754EEA movss [eax], xmm0
    W32(c.esp + 0x1Cu, c.esp);  // 00754EEE mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00754EF2 push ecx
    c.eax = c.esp;  // 00754EF3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00754EF5 mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 00754EF9 mov [eax], ebp
    Push(c, c.edi);  // 00754EFB push edi
    Push(c, c.ecx);  // 00754EFC push ecx
    c.ecx = R32(0x922030u);  // 00754EFD mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x908u);  // 00754F03 mov edx, [ecx+0x908]
    c.eax = c.esp;  // 00754F09 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00754F0B mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00754F0F mov [eax], edx
    CallAt(c, 0x007486A0, 0x00754F16);  // 00754F11 call 0x007486A0
    c.esp = c.esp + 0x10u;  // 00754F16 add esp, 0x10
    Push(c, 0x82DDA8u);  // 00754F19 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00754F1E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00754F27);  // 00754F22 call 0x0011EB50
    Push(c, 0x81FCA0u);  // 00754F27 push 0x81FCA0
    c.ecx = c.esp + 0x18u;  // 00754F2C lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0xCu);  // 00754F30 mov dword ptr [esp+0x2C], 0x0C
    CallAt(c, 0x0011EB50, 0x00754F3D);  // 00754F38 call 0x0011EB50
    Push(c, 0x0u);  // 00754F3D push 0x00
    Push(c, 0x0u);  // 00754F3F push 0x00
    c.eax = c.esp + 0x18u;  // 00754F41 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00754F45 push eax
    c.ecx = c.esp + 0x20u;  // 00754F46 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00754F4A push ecx
    W8(c.esp + 0x38u, uint8_t(0xDu));  // 00754F4B mov byte ptr [esp+0x38], 0x0D
    CallAt(c, R32(0x9221CCu), 0x00754F56);  // 00754F50 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00754F56 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00754F5B mov [esp+0x18], eax
    if (ua == ub) {  // 00754F5F jnz 0x00754F69
        W32(c.esp + 0x18u, 0x0u);  // 00754F61 mov dword ptr [esp+0x18], 0x00
    }
    c.edx = R32(0x922030u);  // 00754F69 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 00754F6F mov eax, [edx+0x908]
    c.ecx = c.esp + 0x18u;  // 00754F75 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00754F79 push ecx
    Push(c, c.eax);  // 00754F7A push eax
    CallAt(c, R32(0x922688u), 0x00754F81);  // 00754F7B call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00754F81 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00754F84 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0xCu));  // 00754F88 mov byte ptr [esp+0x28], 0x0C
    CallAt(c, 0x0011D640, 0x00754F92);  // 00754F8D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00754F92 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00754F96 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00754F9F);  // 00754F9A call 0x0011D640
    Push(c, 0x82DDA8u);  // 00754F9F push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00754FA4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00754FAD);  // 00754FA8 call 0x0011EB50
    c.ebx = 0xEu;  // 00754FAD mov ebx, 0x0E
    Push(c, 0x81FCE0u);  // 00754FB2 push 0x81FCE0
    c.ecx = c.esp + 0x18u;  // 00754FB7 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00754FBB mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00754FC4);  // 00754FBF call 0x0011EB50
    c.ebp = 0u;  // 00754FC4 xor ebp, ebp
    Push(c, c.ebp);  // 00754FC6 push ebp
    Push(c, c.ebp);  // 00754FC7 push ebp
    c.edx = c.esp + 0x18u;  // 00754FC8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00754FCC push edx
    c.eax = c.esp + 0x20u;  // 00754FCD lea eax, [esp+0x20]
    Push(c, c.eax);  // 00754FD1 push eax
    W8(c.esp + 0x38u, uint8_t(0xFu));  // 00754FD2 mov byte ptr [esp+0x38], 0x0F
    CallAt(c, R32(0x9221CCu), 0x00754FDD);  // 00754FD7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00754FDD add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00754FE2 mov [esp+0x18], eax
    if (ua == ub) {  // 00754FE6 jnz 0x00754FEC
        W32(c.esp + 0x18u, c.ebp);  // 00754FE8 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x922030u);  // 00754FEC mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x848u);  // 00754FF2 mov eax, [ecx+0x848]
    c.edx = c.esp + 0x18u;  // 00754FF8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00754FFC push edx
    Push(c, c.eax);  // 00754FFD push eax
    CallAt(c, R32(0x922688u), 0x00755004);  // 00754FFE call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00755004 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00755007 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0075500B mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00755014);  // 0075500F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00755014 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00755018 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00755021);  // 0075501C call 0x0011D640
    Push(c, 0x81FC84u);  // 00755021 push 0x81FC84
    c.ecx = c.esp + 0x1Cu;  // 00755026 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075502F);  // 0075502A call 0x0011EB50
    c.eax = R32(0x922030u);  // 0075502F mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 00755034 mov eax, [eax+0x848]
    Push(c, c.ebp);  // 0075503A push ebp
    Push(c, c.ebp);  // 0075503B push ebp
    c.ecx = c.esp + 0x20u;  // 0075503C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00755040 push ecx
    Push(c, c.eax);  // 00755041 push eax
    W32(c.esp + 0x38u, 0x10u);  // 00755042 mov dword ptr [esp+0x38], 0x10
    CallAt(c, R32(0x92220Cu), 0x00755050);  // 0075504A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00755050 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00755053 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 00755057 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00755060);  // 0075505B call 0x0011D640
    Push(c, c.ecx);  // 00755060 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00755061 mov [esp+0x1C], esp
    c.eax = c.esp;  // 00755065 mov eax, esp
    Push(c, c.ecx);  // 00755067 push ecx
    c.ecx = c.esp;  // 00755068 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0075506A mov [esp+0x20], esp
    Push(c, 0x81F1F4u);  // 0075506E push 0x81F1F4
    W8(c.eax, uint8_t(0x1u));  // 00755073 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0075507B);  // 00755076 call 0x0011EB50
    CallAt(c, 0x0074A5D0, 0x00755080);  // 0075507B call 0x0074A5D0
    Push(c, 0x3DCCCCCDu);  // 00755080 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0075508A);  // 00755085 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0075508A add esp, 0x08
    c.ecx = c.esp;  // 0075508D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0075508F mov [esp+0x1C], esp
    Push(c, 0x81FC70u);  // 00755093 push 0x81FC70
    CallAt(c, 0x0011EB50, 0x0075509D);  // 00755098 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x007550A2);  // 0075509D call 0x00749AE0
    c.esp = c.esp + 0x4u;  // 007550A2 add esp, 0x04
    Push(c, 0x82DDA8u);  // 007550A5 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007550AA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007550B3);  // 007550AE call 0x0011EB50
    c.ebx = 0x11u;  // 007550B3 mov ebx, 0x11
    Push(c, 0x81FC5Cu);  // 007550B8 push 0x81FC5C
    c.ecx = c.esp + 0x18u;  // 007550BD lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 007550C1 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x007550CA);  // 007550C5 call 0x0011EB50
    Push(c, c.ebp);  // 007550CA push ebp
    Push(c, c.ebp);  // 007550CB push ebp
    c.edx = c.esp + 0x18u;  // 007550CC lea edx, [esp+0x18]
    Push(c, c.edx);  // 007550D0 push edx
    c.eax = c.esp + 0x20u;  // 007550D1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007550D5 push eax
    W8(c.esp + 0x38u, uint8_t(0x12u));  // 007550D6 mov byte ptr [esp+0x38], 0x12
    CallAt(c, R32(0x9221CCu), 0x007550E1);  // 007550DB call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007550E1 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 007550E6 mov [esp+0x18], eax
    if (ua == ub) {  // 007550EA jnz 0x007550F0
        W32(c.esp + 0x18u, c.ebp);  // 007550EC mov [esp+0x18], ebp
    }
    c.edx = R32(0x922044u);  // 007550F0 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 007550F6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007550FA push ecx
    Push(c, c.edx);  // 007550FB push edx
    CallAt(c, R32(0x922618u), 0x00755102);  // 007550FC call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00755102 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00755105 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00755109 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00755112);  // 0075510D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00755112 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00755116 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0075511F);  // 0075511A call 0x0011D640
    Push(c, 0x81E850u);  // 0075511F push 0x81E850
    c.ecx = c.esp + 0x1Cu;  // 00755124 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075512D);  // 00755128 call 0x0011EB50
    Push(c, 0x1u);  // 0075512D push 0x01
    Push(c, c.ebp);  // 0075512F push ebp
    Push(c, c.ebp);  // 00755130 push ebp
    c.eax = c.esp + 0x24u;  // 00755131 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00755135 push 0xD786B4C
    Push(c, c.eax);  // 0075513A push eax
    W32(c.esp + 0x3Cu, 0x13u);  // 0075513B mov dword ptr [esp+0x3C], 0x13
    CallAt(c, R32(0x9221C4u), 0x00755149);  // 00755143 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00755149 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075514C lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00755150 mov edi, eax
    W32(c.esp + 0x28u, c.esi);  // 00755152 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0075515B);  // 00755156 call 0x0011D640
    Push(c, c.edi);  // 0075515B push edi
    CallAt(c, R32(0x922214u), 0x00755162);  // 0075515C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00755162 add esp, 0x04
    if (c.eax != 0) {  // 00755167 jz 0x00755180
        c.eax = 0xE2A210CFu;  // 00755169 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0075516E push eax
        Push(c, c.ecx);  // 0075516F push ecx
        c.eax = c.esp;  // 00755170 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00755172 mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 00755176 mov [eax], edi
        CallAt(c, 0x0011E570, 0x0075517D);  // 00755178 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0075517D add esp, 0x08
    }
    c.edi = R32(c.esp + 0x1Cu);  // 00755180 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 00755184 push edi
    CallAt(c, R32(0x922214u), 0x0075518B);  // 00755185 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0075518B add esp, 0x04
    if (c.eax == 0) goto loc_007551C4;  // 00755190 jz 0x007551C4
    Push(c, 0xCu);  // 00755192 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075519A);  // 00755194 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075519A add esp, 0x04
    if (c.eax != c.ebp) {  // 0075519F jz 0x007551B3
        W32(c.eax, 0x7F5BA0u);  // 007551A1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74C7D0u);  // 007551A7 mov dword ptr [eax+0x04], 0x74C7D0
        W32(c.eax + 0x8u, c.edi);  // 007551AE mov [eax+0x08], edi
        goto loc_007551B5;  // 007551B1 jmp 0x007551B5
    }
    c.eax = 0u;  // 007551B3 xor eax, eax
loc_007551B5:
    Push(c, c.ebp);  // 007551B5 push ebp
    Push(c, c.eax);  // 007551B6 push eax
    Push(c, c.edi);  // 007551B7 push edi
    Push(c, c.ebp);  // 007551B8 push ebp
    Push(c, c.ebp);  // 007551B9 push ebp
    Push(c, c.ebp);  // 007551BA push ebp
    CallAt(c, R32(0x92216Cu), 0x007551C1);  // 007551BB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007551C1 add esp, 0x18
loc_007551C4:
    Push(c, 0x81E840u);  // 007551C4 push 0x81E840
    c.ecx = c.esp + 0x1Cu;  // 007551C9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007551D2);  // 007551CD call 0x0011EB50
    Push(c, 0x1u);  // 007551D2 push 0x01
    Push(c, c.ebp);  // 007551D4 push ebp
    Push(c, c.ebp);  // 007551D5 push ebp
    c.ecx = c.esp + 0x24u;  // 007551D6 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 007551DA push 0xD786B4C
    Push(c, c.ecx);  // 007551DF push ecx
    W32(c.esp + 0x3Cu, 0x14u);  // 007551E0 mov dword ptr [esp+0x3C], 0x14
    CallAt(c, R32(0x9221C4u), 0x007551EE);  // 007551E8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007551EE add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 007551F1 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 007551F5 mov edi, eax
    W32(c.esp + 0x28u, c.esi);  // 007551F7 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00755200);  // 007551FB call 0x0011D640
    Push(c, c.edi);  // 00755200 push edi
    CallAt(c, R32(0x922214u), 0x00755207);  // 00755201 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00755207 add esp, 0x04
    if (c.eax != 0) {  // 0075520C jz 0x00755225
        c.eax = 0xE2A210CFu;  // 0075520E mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00755213 push eax
        Push(c, c.ecx);  // 00755214 push ecx
        c.eax = c.esp;  // 00755215 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00755217 mov [esp+0x24], esp
        W32(c.eax, c.edi);  // 0075521B mov [eax], edi
        CallAt(c, 0x0011E570, 0x00755222);  // 0075521D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00755222 add esp, 0x08
    }
    Push(c, c.ecx);  // 00755225 push ecx
    c.ecx = c.esp;  // 00755226 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00755228 mov [esp+0x20], esp
    Push(c, 0x81FC48u);  // 0075522C push 0x81FC48
    CallAt(c, 0x0011EB50, 0x00755236);  // 00755231 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0075523B);  // 00755236 call 0x00749AE0
    c.ecx = c.esp;  // 0075523B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0075523D mov [esp+0x20], esp
    Push(c, 0x81FC34u);  // 00755241 push 0x81FC34
    CallAt(c, 0x0011EB50, 0x0075524B);  // 00755246 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x00755250);  // 0075524B call 0x00749AE0
    c.ecx = c.esp;  // 00755250 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00755252 mov [esp+0x20], esp
    Push(c, 0x81FC1Cu);  // 00755256 push 0x81FC1C
    CallAt(c, 0x0011EB50, 0x00755260);  // 0075525B call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x00755265);  // 00755260 call 0x00749AE0
    c.esp = c.esp + 0x4u;  // 00755265 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00755268 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075526D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00755276);  // 00755271 call 0x0011EB50
    c.ebx = 0x15u;  // 00755276 mov ebx, 0x15
    Push(c, 0x81FC08u);  // 0075527B push 0x81FC08
    c.ecx = c.esp + 0x18u;  // 00755280 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00755284 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0075528D);  // 00755288 call 0x0011EB50
    Push(c, c.ebp);  // 0075528D push ebp
    Push(c, c.ebp);  // 0075528E push ebp
    c.edx = c.esp + 0x18u;  // 0075528F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00755293 push edx
    c.eax = c.esp + 0x20u;  // 00755294 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00755298 push eax
    W8(c.esp + 0x38u, uint8_t(0x16u));  // 00755299 mov byte ptr [esp+0x38], 0x16
    CallAt(c, R32(0x9221CCu), 0x007552A4);  // 0075529E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007552A4 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 007552A9 mov [esp+0x18], eax
    if (ua == ub) {  // 007552AD jnz 0x007552B3
        W32(c.esp + 0x18u, c.ebp);  // 007552AF mov [esp+0x18], ebp
    }
    c.edx = R32(0x922044u);  // 007552B3 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 007552B9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007552BD push ecx
    Push(c, c.edx);  // 007552BE push edx
    CallAt(c, R32(0x922618u), 0x007552C5);  // 007552BF call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007552C5 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007552C8 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 007552CC mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x007552D5);  // 007552D0 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007552D5 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 007552D9 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x007552E2);  // 007552DD call 0x0011D640
    Push(c, 0x82DDA8u);  // 007552E2 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007552E7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007552F0);  // 007552EB call 0x0011EB50
    c.ebx = 0x17u;  // 007552F0 mov ebx, 0x17
    Push(c, 0x81FBF4u);  // 007552F5 push 0x81FBF4
    c.ecx = c.esp + 0x18u;  // 007552FA lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 007552FE mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00755307);  // 00755302 call 0x0011EB50
    Push(c, c.ebp);  // 00755307 push ebp
    Push(c, c.ebp);  // 00755308 push ebp
    c.eax = c.esp + 0x18u;  // 00755309 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0075530D push eax
    c.ecx = c.esp + 0x20u;  // 0075530E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00755312 push ecx
    W8(c.esp + 0x38u, uint8_t(0x18u));  // 00755313 mov byte ptr [esp+0x38], 0x18
    CallAt(c, R32(0x9221CCu), 0x0075531E);  // 00755318 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075531E add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00755323 mov [esp+0x18], eax
    if (ua == ub) {  // 00755327 jnz 0x0075532D
        W32(c.esp + 0x18u, c.ebp);  // 00755329 mov [esp+0x18], ebp
    }
    c.edx = R32(0x922030u);  // 0075532D mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 00755333 mov eax, [edx+0x908]
    c.ecx = c.esp + 0x18u;  // 00755339 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075533D push ecx
    Push(c, c.eax);  // 0075533E push eax
    CallAt(c, R32(0x922688u), 0x00755345);  // 0075533F call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00755345 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00755348 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0075534C mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00755355);  // 00755350 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00755355 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00755359 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00755362);  // 0075535D call 0x0011D640
    Push(c, 0x82DDA8u);  // 00755362 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00755367 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00755370);  // 0075536B call 0x0011EB50
    c.ebx = 0x19u;  // 00755370 mov ebx, 0x19
    Push(c, 0x81FBE0u);  // 00755375 push 0x81FBE0
    c.ecx = c.esp + 0x18u;  // 0075537A lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0075537E mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00755387);  // 00755382 call 0x0011EB50
    Push(c, c.ebp);  // 00755387 push ebp
    Push(c, c.ebp);  // 00755388 push ebp
    c.edx = c.esp + 0x18u;  // 00755389 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075538D push edx
    c.eax = c.esp + 0x20u;  // 0075538E lea eax, [esp+0x20]
    Push(c, c.eax);  // 00755392 push eax
    W8(c.esp + 0x38u, uint8_t(0x1Au));  // 00755393 mov byte ptr [esp+0x38], 0x1A
    CallAt(c, R32(0x9221CCu), 0x0075539E);  // 00755398 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075539E add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 007553A3 mov [esp+0x18], eax
    if (ua == ub) {  // 007553A7 jnz 0x007553AD
        W32(c.esp + 0x18u, c.ebp);  // 007553A9 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x922030u);  // 007553AD mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x848u);  // 007553B3 mov eax, [ecx+0x848]
    c.edx = c.esp + 0x18u;  // 007553B9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007553BD push edx
    Push(c, c.eax);  // 007553BE push eax
    CallAt(c, R32(0x922688u), 0x007553C5);  // 007553BF call [0x00922688]
    c.esp = c.esp + 0x8u;  // 007553C5 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007553C8 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 007553CC mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x007553D5);  // 007553D0 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007553D5 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 007553D9 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x007553E2);  // 007553DD call 0x0011D640
    c.edi = R32(0x922030u);  // 007553E2 mov edi, [0x00922030]
    if (c.edi != c.ebp) {  // 007553EA jz 0x007553F1
        c.edi = c.edi + 0x4u;  // 007553EC add edi, 0x04
        goto loc_007553F3;  // 007553EF jmp 0x007553F3
    }
    c.edi = 0u;  // 007553F1 xor edi, edi
loc_007553F3:
    c.eax = 0xA4D8CA75u;  // 007553F3 mov eax, 0xA4D8CA75
    Push(c, c.eax);  // 007553F8 push eax
    Push(c, c.ecx);  // 007553F9 push ecx
    W32(c.esp + 0x24u, c.esp);  // 007553FA mov [esp+0x24], esp
    c.eax = c.esp;  // 007553FE mov eax, esp
    Push(c, c.ecx);  // 00755400 push ecx
    c.ecx = c.esp;  // 00755401 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00755403 mov [esp+0x28], esp
    Push(c, 0x81F204u);  // 00755407 push 0x81F204
    W32(c.eax, 0x2u);  // 0075540C mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x00755417);  // 00755412 call 0x0011EB50
    Push(c, c.ecx);  // 00755417 push ecx
    c.ecx = R32(c.edi);  // 00755418 mov ecx, [edi]
    c.eax = c.esp;  // 0075541A mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0075541C mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00755420 mov [eax], ecx
    CallAt(c, 0x007497F0, 0x00755427);  // 00755422 call 0x007497F0
    c.edx = R32(0x922030u);  // 00755427 mov edx, [0x00922030]
    c.ecx = R32(0x922044u);  // 0075542D mov ecx, [0x00922044]
    c.eax = R32(c.edx + 0x908u);  // 00755433 mov eax, [edx+0x908]
    Push(c, c.ecx);  // 00755439 push ecx
    Push(c, c.eax);  // 0075543A push eax
    CallAt(c, R32(0x92268Cu), 0x00755441);  // 0075543B call [0x0092268C]
    c.edx = R32(0x922030u);  // 00755441 mov edx, [0x00922030]
    c.ecx = R32(0x922044u);  // 00755447 mov ecx, [0x00922044]
    c.eax = R32(c.edx + 0x848u);  // 0075544D mov eax, [edx+0x848]
    Push(c, c.ecx);  // 00755453 push ecx
    Push(c, c.eax);  // 00755454 push eax
    CallAt(c, R32(0x92268Cu), 0x0075545B);  // 00755455 call [0x0092268C]
    c.esp = c.esp + 0x20u;  // 0075545B add esp, 0x20
    Push(c, 0x81E82Cu);  // 0075545E push 0x81E82C
    c.ecx = c.esp + 0x1Cu;  // 00755463 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075546C);  // 00755467 call 0x0011EB50
    Push(c, 0x1u);  // 0075546C push 0x01
    Push(c, c.ebp);  // 0075546E push ebp
    Push(c, c.ebp);  // 0075546F push ebp
    c.edx = c.esp + 0x24u;  // 00755470 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00755474 push 0xD786B4C
    Push(c, c.edx);  // 00755479 push edx
    W32(c.esp + 0x3Cu, 0x1Bu);  // 0075547A mov dword ptr [esp+0x3C], 0x1B
    CallAt(c, R32(0x9221C4u), 0x00755488);  // 00755482 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00755488 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075548B lea ecx, [esp+0x18]
    c.edi = c.eax;  // 0075548F mov edi, eax
    W32(c.esp + 0x28u, c.esi);  // 00755491 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0075549A);  // 00755495 call 0x0011D640
    Push(c, c.edi);  // 0075549A push edi
    CallAt(c, R32(0x922214u), 0x007554A1);  // 0075549B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007554A1 add esp, 0x04
    if (c.eax != 0) {  // 007554A6 jz 0x007554BF
        c.eax = 0xE2A210CFu;  // 007554A8 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 007554AD push eax
        Push(c, c.ecx);  // 007554AE push ecx
        c.eax = c.esp;  // 007554AF mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 007554B1 mov [esp+0x24], esp
        W32(c.eax, c.edi);  // 007554B5 mov [eax], edi
        CallAt(c, 0x0011E570, 0x007554BC);  // 007554B7 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 007554BC add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 007554BF mov eax, [0x00922030]
    LoadSS(c, 0, R32(0x83ECD0u));  // 007554C4 movss xmm0, dword ptr [0x0083ECD0]
    W32(c.eax + 0x99Cu, c.xmm[0].u[0]);  // 007554CC movss [eax+0x99C], xmm0
    c.ecx = R32(0x922030u);  // 007554D4 mov ecx, [0x00922030]
    LoadSS(c, 0, R32(0x83EB98u));  // 007554DA movss xmm0, dword ptr [0x0083EB98]
    W32(c.ecx + 0x888u, c.xmm[0].u[0]);  // 007554E2 movss [ecx+0x888], xmm0
    c.edx = R32(0x922030u);  // 007554EA mov edx, [0x00922030]
    LoadSS(c, 0, R32(0x8137B0u));  // 007554F0 movss xmm0, dword ptr [0x008137B0]
    W32(c.edx + 0x97Cu, c.xmm[0].u[0]);  // 007554F8 movss [edx+0x97C], xmm0
    c.edi = R32(0x922030u);  // 00755500 mov edi, [0x00922030]
    if (c.edi != c.ebp) {  // 00755508 jz 0x0075550F
        c.edi = c.edi + 0x4u;  // 0075550A add edi, 0x04
        goto loc_00755511;  // 0075550D jmp 0x00755511
    }
    c.edi = 0u;  // 0075550F xor edi, edi
loc_00755511:
    Push(c, 0x81FBD4u);  // 00755511 push 0x81FBD4
    c.ecx = c.esp + 0x20u;  // 00755516 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0075551F);  // 0075551A call 0x0011EB50
    Push(c, c.eax);  // 0075551F push eax
    Push(c, c.ecx);  // 00755520 push ecx
    c.ecx = R32(c.edi);  // 00755521 mov ecx, [edi]
    c.eax = c.esp;  // 00755523 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00755525 mov [esp+0x20], esp
    Push(c, 0x74A330u);  // 00755529 push 0x74A330
    Push(c, c.ebp);  // 0075552E push ebp
    Push(c, c.ebp);  // 0075552F push ebp
    Push(c, c.ebp);  // 00755530 push ebp
    Push(c, c.ebp);  // 00755531 push ebp
    W32(c.esp + 0x44u, 0x1Cu);  // 00755532 mov dword ptr [esp+0x44], 0x1C
    W32(c.eax, c.ecx);  // 0075553A mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00755541);  // 0075553C call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00755541 add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 00755544 lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.esi);  // 00755548 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00755551);  // 0075554C call 0x0011D640
    c.eax = R32(0x922030u);  // 00755551 mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 00755558 jz 0x0075555F
        c.eax = c.eax + 0x4u;  // 0075555A add eax, 0x04
        goto loc_00755561;  // 0075555D jmp 0x00755561
    }
    c.eax = 0u;  // 0075555F xor eax, eax
loc_00755561:
    c.edx = R32(c.eax);  // 00755561 mov edx, [eax]
    Push(c, 0x4BEB4305u);  // 00755563 push 0x4BEB4305
    Push(c, c.edx);  // 00755568 push edx
    CallAt(c, R32(0x9221A4u), 0x0075556F);  // 00755569 call [0x009221A4]
    c.eax = R32(0x922030u);  // 0075556F mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 00755574 add esp, 0x08
    if (c.eax != c.ebp) {  // 00755579 jz 0x00755580
        c.eax = c.eax + 0x4u;  // 0075557B add eax, 0x04
        goto loc_00755582;  // 0075557E jmp 0x00755582
    }
    c.eax = 0u;  // 00755580 xor eax, eax
loc_00755582:
    c.esi = R32(c.eax);  // 00755582 mov esi, [eax]
    Push(c, 0xCu);  // 00755584 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075558C);  // 00755586 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075558C add esp, 0x04
    if (c.eax != c.ebp) {  // 00755591 jz 0x007555A5
        W32(c.eax, 0x7F5BA0u);  // 00755593 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x753F00u);  // 00755599 mov dword ptr [eax+0x04], 0x753F00
        W32(c.eax + 0x8u, c.esi);  // 007555A0 mov [eax+0x08], esi
        goto loc_007555A7;  // 007555A3 jmp 0x007555A7
    }
    c.eax = 0u;  // 007555A5 xor eax, eax
loc_007555A7:
    Push(c, c.ebp);  // 007555A7 push ebp
    Push(c, c.eax);  // 007555A8 push eax
    Push(c, c.esi);  // 007555A9 push esi
    Push(c, c.ebp);  // 007555AA push ebp
    Push(c, c.ebp);  // 007555AB push ebp
    Push(c, c.ebp);  // 007555AC push ebp
    CallAt(c, R32(0x92216Cu), 0x007555B3);  // 007555AD call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 007555B3 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 007555B7 add esp, 0x18
    c.edi = Pop(c);  // 007555BA pop edi
    c.esi = Pop(c);  // 007555BB pop esi
    c.ebp = Pop(c);  // 007555BC pop ebp
    W32(c.fs_base, c.ecx);  // 007555BD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007555C4 pop ebx
    c.esp = c.esp + 0x1Cu;  // 007555C5 add esp, 0x1C
    return Ret(c);  // 007555C8 ret
}

// BroLvl_eiledorf_DynArray_Resize_ForceSpawn_spawned (0075789D): calls DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize, ScrCall_ScrEnt_GetTargetname, the script interface's ScrEnt_SetTargetname ("_spawned"), the script interface's GScr_GetNode ("targetname", "fv1_exit_chain"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("post_fv1_branch"), Scr_WaitTill, Scr_GetEntArray ("fv2_mg_gunner"), DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize ("fv2_outside_germans"), the script interface's ScrEnt_SetGroupname, DynArray_Resize, the script interface's Scr_ActorStopUseTurret, the script interface's GScr_GetNode ("targetname", "pgm481"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "post_fv1_chain1"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("leaving_fv2"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "post_fv2_chain"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("approaching_fv3"), Scr_WaitTill, BroScr_KillSpawners, the script interface's GScr_GetNode ("targetname", "kelly_fv3_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "smith_fv3_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "fv3_chain"), the script interface's GScr_SetGoalNode, Scr_GetEntArray ("fv3_bunker_mg_guys"), DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's Scr_ActorStopUseTurret, DynArray_Resize ("fv3_outside_germans"), the script interface's ScrEnt_SetGroupname, the script interface's GScr_GetEntArray ("close_to_fv3"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "kelly_fv3_moveup_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "smith_fv3_moveup_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "fv3_moveup_chain"), the script interface's GScr_SetGoalNode, Scr_Free; sets to 1 the bytes +0x962, +0x998 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eiledorf_DynArray_Resize_ForceSpawn_spawned(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0075789D lea ecx, [ecx]
loc_007578A0:
    c.ebx = c.esi - 0x1u;  // 007578A0 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 007578A5 jnb 0x007578B0
        c.ecx = R32(c.esp + 0x24u);  // 007578A7 mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 007578AB lea eax, [edi+ecx*1]
        goto loc_007578C4;  // 007578AE jmp 0x007578C4
    }
    c.edx = c.esi + 0x3u;  // 007578B0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 007578B3 push edx
    Push(c, c.esi);  // 007578B4 push esi
    c.ecx = c.esp + 0x2Cu;  // 007578B5 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x007578BE);  // 007578B9 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 007578BE mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 007578C2 add eax, edi
loc_007578C4:
    c.eax = R32(c.eax);  // 007578C4 mov eax, [eax]
    Push(c, 0x0u);  // 007578C6 push 0x00
    Push(c, c.eax);  // 007578C8 push eax
    CallAt(c, R32(0x922520u), 0x007578CF);  // 007578C9 call [0x00922520]
    c.ebp = c.eax;  // 007578CF mov ebp, eax
    Push(c, c.ebp);  // 007578D1 push ebp
    CallAt(c, R32(0x922214u), 0x007578D8);  // 007578D2 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 007578D8 add esp, 0x0C
    if (c.eax == 0) goto loc_0075795B;  // 007578DD jz 0x0075795B
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 007578E3 jnb 0x007578ED
        c.ecx = R32(c.esp + 0x24u);  // 007578E5 mov ecx, [esp+0x24]
        c.ecx = c.ecx + c.edi;  // 007578E9 add ecx, edi
        goto loc_00757902;  // 007578EB jmp 0x00757902
    }
    c.edx = c.esi + 0x3u;  // 007578ED lea edx, [esi+0x03]
    Push(c, c.edx);  // 007578F0 push edx
    Push(c, c.esi);  // 007578F1 push esi
    c.ecx = c.esp + 0x2Cu;  // 007578F2 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x007578FB);  // 007578F6 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 007578FB mov eax, [esp+0x24]
    c.ecx = c.edi + c.eax * 1;  // 007578FF lea ecx, [edi+eax*1]
loc_00757902:
    c.edx = c.esp + 0x18u;  // 00757902 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00757906 push edx
    CallAt(c, 0x00119EF0, 0x0075790C);  // 00757907 call 0x00119EF0
    Push(c, 0x814268u);  // 0075790C push 0x814268
    Push(c, c.eax);  // 00757911 push eax
    c.eax = c.esp + 0x24u;  // 00757912 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00757916 push eax
    W8(c.esp + 0x44u, uint8_t(0xAu));  // 00757917 mov byte ptr [esp+0x44], 0x0A
    CallAt(c, 0x0011EEC0, 0x00757921);  // 0075791C call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 00757921 add esp, 0x08
    c.ecx = c.esp;  // 00757924 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00757926 mov [esp+0x18], esp
    Push(c, c.eax);  // 0075792A push eax
    W8(c.esp + 0x40u, uint8_t(0xBu));  // 0075792B mov byte ptr [esp+0x40], 0x0B
    CallAt(c, 0x0011D5E0, 0x00757935);  // 00757930 call 0x0011D5E0
    Push(c, c.ebp);  // 00757935 push ebp
    CallAt(c, R32(0x922B54u), 0x0075793C);  // 00757936 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0075793C add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0075793F lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0xAu));  // 00757943 mov byte ptr [esp+0x38], 0x0A
    CallAt(c, 0x0011D640, 0x0075794D);  // 00757948 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0075794D lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757951 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x0075795B);  // 00757956 call 0x0011D640
loc_0075795B:
    c.ecx = R32(c.esp + 0x2Cu);  // 0075795B mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 0075795F inc esi
    c.eax = 0u;  // 00757960 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00757962 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00757965 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0075796A setl al
    if (c.eax != 0) goto loc_007578A0;  // 0075796F jnz 0x007578A0
    Push(c, 0x82DDA8u);  // 00757975 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075797A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00757983);  // 0075797E call 0x0011EB50
    Push(c, 0x820058u);  // 00757983 push 0x820058
    c.ecx = c.esp + 0x18u;  // 00757988 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0xCu));  // 0075798C mov byte ptr [esp+0x3C], 0x0C
    CallAt(c, 0x0011EB50, 0x00757996);  // 00757991 call 0x0011EB50
    c.ebp = 0u;  // 00757996 xor ebp, ebp
    Push(c, c.ebp);  // 00757998 push ebp
    Push(c, c.ebp);  // 00757999 push ebp
    c.eax = c.esp + 0x18u;  // 0075799A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0075799E push eax
    c.ecx = c.esp + 0x20u;  // 0075799F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 007579A3 push ecx
    W8(c.esp + 0x48u, uint8_t(0xDu));  // 007579A4 mov byte ptr [esp+0x48], 0x0D
    CallAt(c, R32(0x9221CCu), 0x007579AF);  // 007579A9 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007579AF add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 007579B5 mov [esp+0x18], eax
    if (ua == ub) {  // 007579B9 jnz 0x007579BF
        W32(c.esp + 0x18u, c.ebp);  // 007579BB mov [esp+0x18], ebp
    }
    c.eax = R32(0x922044u);  // 007579BF mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 007579C4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007579C8 push edx
    Push(c, c.eax);  // 007579C9 push eax
    CallAt(c, R32(0x922618u), 0x007579D0);  // 007579CA call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007579D0 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007579D3 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0xCu));  // 007579D7 mov byte ptr [esp+0x38], 0x0C
    CallAt(c, 0x0011D640, 0x007579E1);  // 007579DC call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007579E1 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 007579E5 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x007579EF);  // 007579EA call 0x0011D640
    Push(c, 0x81E740u);  // 007579EF push 0x81E740
    c.ecx = c.esp + 0x1Cu;  // 007579F4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007579FD);  // 007579F8 call 0x0011EB50
    Push(c, 0x1u);  // 007579FD push 0x01
    Push(c, c.ebp);  // 007579FF push ebp
    Push(c, c.ebp);  // 00757A00 push ebp
    c.ecx = c.esp + 0x24u;  // 00757A01 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00757A05 push 0xD786B4C
    Push(c, c.ecx);  // 00757A0A push ecx
    W8(c.esp + 0x4Cu, uint8_t(0xEu));  // 00757A0B mov byte ptr [esp+0x4C], 0x0E
    CallAt(c, R32(0x9221C4u), 0x00757A16);  // 00757A10 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00757A16 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00757A19 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00757A1D mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757A1F mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757A29);  // 00757A24 call 0x0011D640
    Push(c, c.esi);  // 00757A29 push esi
    CallAt(c, R32(0x922214u), 0x00757A30);  // 00757A2A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00757A30 add esp, 0x04
    if (c.eax != 0) {  // 00757A35 jz 0x00757A4E
        c.eax = 0xE2A210CFu;  // 00757A37 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00757A3C push eax
        Push(c, c.ecx);  // 00757A3D push ecx
        c.eax = c.esp;  // 00757A3E mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00757A40 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 00757A44 mov [eax], esi
        CallAt(c, 0x0011E570, 0x00757A4B);  // 00757A46 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00757A4B add esp, 0x08
    }
    Push(c, 0x820048u);  // 00757A4E push 0x820048
    c.ecx = c.esp + 0x1Cu;  // 00757A53 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00757A5C);  // 00757A57 call 0x0011EB50
    Push(c, c.ebp);  // 00757A5C push ebp
    c.edx = c.esp + 0x28u;  // 00757A5D lea edx, [esp+0x28]
    Push(c, c.edx);  // 00757A61 push edx
    c.eax = 0x2D36ED4Eu;  // 00757A62 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00757A67 push eax
    c.eax = c.esp + 0x24u;  // 00757A68 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00757A6C push eax
    W8(c.esp + 0x48u, uint8_t(0xFu));  // 00757A6D mov byte ptr [esp+0x48], 0x0F
    CallAt(c, 0x0011F5D0, 0x00757A77);  // 00757A72 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00757A77 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00757A7A lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757A7E mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757A88);  // 00757A83 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 00757A88 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 00757A8C xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00757A90 setnle al
    if (c.eax == c.ebp) goto loc_00757C5E;  // 00757A95 jz 0x00757C5E
    c.edi = 0u;  // 00757A9B xor edi, edi
    c.esi = 0x1u;  // 00757A9D mov esi, 0x01
loc_00757AA2:
    c.ebx = c.esi - 0x1u;  // 00757AA2 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00757AA7 jnb 0x00757AB2
        c.ecx = R32(c.esp + 0x24u);  // 00757AA9 mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 00757AAD lea eax, [edi+ecx*1]
        goto loc_00757AC6;  // 00757AB0 jmp 0x00757AC6
    }
    c.edx = c.esi + 0x3u;  // 00757AB2 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00757AB5 push edx
    Push(c, c.esi);  // 00757AB6 push esi
    c.ecx = c.esp + 0x2Cu;  // 00757AB7 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00757AC0);  // 00757ABB call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00757AC0 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 00757AC4 add eax, edi
loc_00757AC6:
    c.ecx = R32(c.eax);  // 00757AC6 mov ecx, [eax]
    Push(c, c.ecx);  // 00757AC8 push ecx
    CallAt(c, R32(0x922214u), 0x00757ACF);  // 00757AC9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00757ACF add esp, 0x04
    if (c.eax == 0) goto loc_00757C44;  // 00757AD4 jz 0x00757C44
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 00757ADE jnb 0x00757AE9
        c.edx = R32(c.esp + 0x24u);  // 00757AE0 mov edx, [esp+0x24]
        c.eax = c.edi + c.edx * 1;  // 00757AE4 lea eax, [edi+edx*1]
        goto loc_00757AFE;  // 00757AE7 jmp 0x00757AFE
    }
    c.eax = c.esi + 0x3u;  // 00757AE9 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00757AEC push eax
    Push(c, c.esi);  // 00757AED push esi
    c.ecx = c.esp + 0x2Cu;  // 00757AEE lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00757AF7);  // 00757AF2 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 00757AF7 mov ecx, [esp+0x24]
    c.eax = c.edi + c.ecx * 1;  // 00757AFB lea eax, [edi+ecx*1]
loc_00757AFE:
    c.eax = R32(c.eax);  // 00757AFE mov eax, [eax]
    Push(c, c.eax);  // 00757B00 push eax
    CallAt(c, R32(0x922210u), 0x00757B07);  // 00757B01 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00757B07 add esp, 0x04
    if (c.eax == 0) goto loc_00757C44;  // 00757B0C jz 0x00757C44
    Push(c, 0x81FEF0u);  // 00757B12 push 0x81FEF0
    c.ecx = c.esp + 0x1Cu;  // 00757B17 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00757B20);  // 00757B1B call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x38u, uint8_t(0x10u));  // 00757B24 mov byte ptr [esp+0x38], 0x10
    if (ua < ub) {  // 00757B29 jnb 0x00757B34
        c.edx = R32(c.esp + 0x24u);  // 00757B2B mov edx, [esp+0x24]
        c.ebp = c.edi + c.edx * 1;  // 00757B2F lea ebp, [edi+edx*1]
        goto loc_00757B49;  // 00757B32 jmp 0x00757B49
    }
    c.eax = c.esi + 0x3u;  // 00757B34 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00757B37 push eax
    Push(c, c.esi);  // 00757B38 push esi
    c.ecx = c.esp + 0x2Cu;  // 00757B39 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00757B42);  // 00757B3D call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 00757B42 mov ecx, [esp+0x24]
    c.ebp = c.edi + c.ecx * 1;  // 00757B46 lea ebp, [edi+ecx*1]
loc_00757B49:
    Push(c, c.ecx);  // 00757B49 push ecx
    c.edx = c.esp + 0x1Cu;  // 00757B4A lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 00757B4E mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00757B50 mov [esp+0x24], esp
    Push(c, c.edx);  // 00757B54 push edx
    CallAt(c, 0x0011D5E0, 0x00757B5A);  // 00757B55 call 0x0011D5E0
    c.eax = R32(c.ebp);  // 00757B5A mov eax, [ebp]
    Push(c, c.eax);  // 00757B5D push eax
    CallAt(c, R32(0x922C1Cu), 0x00757B64);  // 00757B5E call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00757B64 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00757B67 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757B6B mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757B75);  // 00757B70 call 0x0011D640
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 00757B79 jnb 0x00757B84
        c.ecx = R32(c.esp + 0x24u);  // 00757B7B mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 00757B7F lea eax, [edi+ecx*1]
        goto loc_00757B98;  // 00757B82 jmp 0x00757B98
    }
    c.edx = c.esi + 0x3u;  // 00757B84 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00757B87 push edx
    Push(c, c.esi);  // 00757B88 push esi
    c.ecx = c.esp + 0x2Cu;  // 00757B89 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00757B92);  // 00757B8D call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00757B92 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 00757B96 add eax, edi
loc_00757B98:
    c.eax = R32(c.eax);  // 00757B98 mov eax, [eax]
    Push(c, c.eax);  // 00757B9A push eax
    CallAt(c, R32(0x922730u), 0x00757BA1);  // 00757B9B call [0x00922730]
    c.esp = c.esp + 0x4u;  // 00757BA1 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00757BA4 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00757BA9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00757BB2);  // 00757BAD call 0x0011EB50
    Push(c, 0x820040u);  // 00757BB2 push 0x820040
    c.ecx = c.esp + 0x14u;  // 00757BB7 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x11u));  // 00757BBB mov byte ptr [esp+0x3C], 0x11
    CallAt(c, 0x0011EB50, 0x00757BC5);  // 00757BC0 call 0x0011EB50
    Push(c, 0x0u);  // 00757BC5 push 0x00
    Push(c, 0x0u);  // 00757BC7 push 0x00
    c.ecx = c.esp + 0x24u;  // 00757BC9 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00757BCD push ecx
    c.edx = c.esp + 0x1Cu;  // 00757BCE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00757BD2 push edx
    W8(c.esp + 0x48u, uint8_t(0x12u));  // 00757BD3 mov byte ptr [esp+0x48], 0x12
    CallAt(c, R32(0x9221CCu), 0x00757BDE);  // 00757BD8 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00757BDE add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 00757BE4 mov [esp+0x14], eax
    if (ua == ub) {  // 00757BE8 jnz 0x00757BF2
        W32(c.esp + 0x14u, 0x0u);  // 00757BEA mov dword ptr [esp+0x14], 0x00
    }
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 00757BF6 jnb 0x00757C00
        c.eax = R32(c.esp + 0x24u);  // 00757BF8 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 00757BFC add eax, edi
        goto loc_00757C15;  // 00757BFE jmp 0x00757C15
    }
    c.ecx = c.esi + 0x3u;  // 00757C00 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00757C03 push ecx
    Push(c, c.esi);  // 00757C04 push esi
    c.ecx = c.esp + 0x2Cu;  // 00757C05 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00757C0E);  // 00757C09 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00757C0E mov edx, [esp+0x24]
    c.eax = c.edi + c.edx * 1;  // 00757C12 lea eax, [edi+edx*1]
loc_00757C15:
    c.eax = R32(c.eax);  // 00757C15 mov eax, [eax]
    c.ecx = c.esp + 0x14u;  // 00757C17 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00757C1B push ecx
    Push(c, c.eax);  // 00757C1C push eax
    CallAt(c, R32(0x922688u), 0x00757C23);  // 00757C1D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00757C23 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00757C26 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x11u));  // 00757C2A mov byte ptr [esp+0x38], 0x11
    CallAt(c, 0x0011D640, 0x00757C34);  // 00757C2F call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00757C34 lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757C38 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757C42);  // 00757C3D call 0x0011D640
    c.ebp = 0u;  // 00757C42 xor ebp, ebp
loc_00757C44:
    c.ecx = R32(c.esp + 0x2Cu);  // 00757C44 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00757C48 inc esi
    c.eax = 0u;  // 00757C49 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00757C4B add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00757C4E lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00757C53 setl al
    if (c.eax != c.ebp) goto loc_00757AA2;  // 00757C58 jnz 0x00757AA2
loc_00757C5E:
    Push(c, 0x82DDA8u);  // 00757C5E push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00757C63 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00757C6C);  // 00757C67 call 0x0011EB50
    SetLow8(c.ebx, 0x13u);  // 00757C6C mov bl, 0x13
    Push(c, 0x81F174u);  // 00757C6E push 0x81F174
    c.ecx = c.esp + 0x1Cu;  // 00757C73 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00757C77 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x00757C80);  // 00757C7B call 0x0011EB50
    Push(c, c.ebp);  // 00757C80 push ebp
    Push(c, c.ebp);  // 00757C81 push ebp
    c.eax = c.esp + 0x1Cu;  // 00757C82 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00757C86 push eax
    c.ecx = c.esp + 0x24u;  // 00757C87 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00757C8B push ecx
    W8(c.esp + 0x48u, uint8_t(0x14u));  // 00757C8C mov byte ptr [esp+0x48], 0x14
    CallAt(c, R32(0x9221CCu), 0x00757C97);  // 00757C91 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00757C97 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 00757C9D mov [esp+0x1C], eax
    if (ua == ub) {  // 00757CA1 jnz 0x00757CA7
        W32(c.esp + 0x1Cu, c.ebp);  // 00757CA3 mov [esp+0x1C], ebp
    }
    c.eax = R32(0x922044u);  // 00757CA7 mov eax, [0x00922044]
    c.edx = c.esp + 0x1Cu;  // 00757CAC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00757CB0 push edx
    Push(c, c.eax);  // 00757CB1 push eax
    CallAt(c, R32(0x922618u), 0x00757CB8);  // 00757CB2 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00757CB8 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00757CBB lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00757CBF mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00757CC8);  // 00757CC3 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00757CC8 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757CCC mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757CD6);  // 00757CD1 call 0x0011D640
    Push(c, 0x81E724u);  // 00757CD6 push 0x81E724
    c.ecx = c.esp + 0x20u;  // 00757CDB lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00757CE4);  // 00757CDF call 0x0011EB50
    Push(c, 0x1u);  // 00757CE4 push 0x01
    Push(c, c.ebp);  // 00757CE6 push ebp
    Push(c, c.ebp);  // 00757CE7 push ebp
    c.ecx = c.esp + 0x28u;  // 00757CE8 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00757CEC push 0xD786B4C
    Push(c, c.ecx);  // 00757CF1 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x15u));  // 00757CF2 mov byte ptr [esp+0x4C], 0x15
    CallAt(c, R32(0x9221C4u), 0x00757CFD);  // 00757CF7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00757CFD add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00757D00 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 00757D04 mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757D06 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757D10);  // 00757D0B call 0x0011D640
    Push(c, c.esi);  // 00757D10 push esi
    CallAt(c, R32(0x922214u), 0x00757D17);  // 00757D11 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00757D17 add esp, 0x04
    if (c.eax != 0) {  // 00757D1C jz 0x00757D35
        c.eax = 0xE2A210CFu;  // 00757D1E mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00757D23 push eax
        Push(c, c.ecx);  // 00757D24 push ecx
        c.eax = c.esp;  // 00757D25 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00757D27 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 00757D2B mov [eax], esi
        CallAt(c, 0x0011E570, 0x00757D32);  // 00757D2D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00757D32 add esp, 0x08
    }
    c.edx = R32(0x922030u);  // 00757D35 mov edx, [0x00922030]
    Push(c, 0x82DDA8u);  // 00757D3B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00757D40 lea ecx, [esp+0x18]
    W8(c.edx + 0x962u, uint8_t(0x1u));  // 00757D44 mov byte ptr [edx+0x962], 0x01
    CallAt(c, 0x0011EB50, 0x00757D50);  // 00757D4B call 0x0011EB50
    SetLow8(c.ebx, 0x16u);  // 00757D50 mov bl, 0x16
    Push(c, 0x820030u);  // 00757D52 push 0x820030
    c.ecx = c.esp + 0x1Cu;  // 00757D57 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00757D5B mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x00757D64);  // 00757D5F call 0x0011EB50
    Push(c, c.ebp);  // 00757D64 push ebp
    Push(c, c.ebp);  // 00757D65 push ebp
    c.eax = c.esp + 0x1Cu;  // 00757D66 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00757D6A push eax
    c.ecx = c.esp + 0x24u;  // 00757D6B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00757D6F push ecx
    W8(c.esp + 0x48u, uint8_t(0x17u));  // 00757D70 mov byte ptr [esp+0x48], 0x17
    CallAt(c, R32(0x9221CCu), 0x00757D7B);  // 00757D75 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00757D7B add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 00757D81 mov [esp+0x1C], eax
    if (ua == ub) {  // 00757D85 jnz 0x00757D8B
        W32(c.esp + 0x1Cu, c.ebp);  // 00757D87 mov [esp+0x1C], ebp
    }
    c.eax = R32(0x922044u);  // 00757D8B mov eax, [0x00922044]
    c.edx = c.esp + 0x1Cu;  // 00757D90 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00757D94 push edx
    Push(c, c.eax);  // 00757D95 push eax
    CallAt(c, R32(0x922618u), 0x00757D9C);  // 00757D96 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00757D9C add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00757D9F lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00757DA3 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00757DAC);  // 00757DA7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00757DAC lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757DB0 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757DBA);  // 00757DB5 call 0x0011D640
    Push(c, 0x81E81Cu);  // 00757DBA push 0x81E81C
    c.ecx = c.esp + 0x20u;  // 00757DBF lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00757DC8);  // 00757DC3 call 0x0011EB50
    Push(c, 0x1u);  // 00757DC8 push 0x01
    Push(c, c.ebp);  // 00757DCA push ebp
    Push(c, c.ebp);  // 00757DCB push ebp
    c.ecx = c.esp + 0x28u;  // 00757DCC lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00757DD0 push 0xD786B4C
    Push(c, c.ecx);  // 00757DD5 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x18u));  // 00757DD6 mov byte ptr [esp+0x4C], 0x18
    CallAt(c, R32(0x9221C4u), 0x00757DE1);  // 00757DDB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00757DE1 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00757DE4 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 00757DE8 mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757DEA mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757DF4);  // 00757DEF call 0x0011D640
    Push(c, c.esi);  // 00757DF4 push esi
    CallAt(c, R32(0x922214u), 0x00757DFB);  // 00757DF5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00757DFB add esp, 0x04
    if (c.eax != 0) {  // 00757E00 jz 0x00757E19
        c.eax = 0xE2A210CFu;  // 00757E02 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00757E07 push eax
        Push(c, c.ecx);  // 00757E08 push ecx
        c.eax = c.esp;  // 00757E09 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00757E0B mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 00757E0F mov [eax], esi
        CallAt(c, 0x0011E570, 0x00757E16);  // 00757E11 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00757E16 add esp, 0x08
    }
    Push(c, c.ecx);  // 00757E19 push ecx
    c.eax = c.esp;  // 00757E1A mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00757E1C mov [esp+0x24], esp
    W32(c.eax, 0x40Bu);  // 00757E20 mov dword ptr [eax], 0x40B
    CallAt(c, 0x001A61F0, 0x00757E2B);  // 00757E26 call 0x001A61F0
    c.edx = R32(0x922030u);  // 00757E2B mov edx, [0x00922030]
    c.esp = c.esp + 0x4u;  // 00757E31 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00757E34 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00757E39 lea ecx, [esp+0x18]
    W8(c.edx + 0x998u, uint8_t(0x1u));  // 00757E3D mov byte ptr [edx+0x998], 0x01
    CallAt(c, 0x0011EB50, 0x00757E49);  // 00757E44 call 0x0011EB50
    SetLow8(c.ebx, 0x19u);  // 00757E49 mov bl, 0x19
    Push(c, 0x820020u);  // 00757E4B push 0x820020
    c.ecx = c.esp + 0x1Cu;  // 00757E50 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00757E54 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x00757E5D);  // 00757E58 call 0x0011EB50
    Push(c, c.ebp);  // 00757E5D push ebp
    Push(c, c.ebp);  // 00757E5E push ebp
    c.eax = c.esp + 0x1Cu;  // 00757E5F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00757E63 push eax
    c.ecx = c.esp + 0x24u;  // 00757E64 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00757E68 push ecx
    W8(c.esp + 0x48u, uint8_t(0x1Au));  // 00757E69 mov byte ptr [esp+0x48], 0x1A
    CallAt(c, R32(0x9221CCu), 0x00757E74);  // 00757E6E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00757E74 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 00757E7A mov [esp+0x1C], eax
    if (ua == ub) {  // 00757E7E jnz 0x00757E84
        W32(c.esp + 0x1Cu, c.ebp);  // 00757E80 mov [esp+0x1C], ebp
    }
    c.edx = R32(0x922030u);  // 00757E84 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 00757E8A mov eax, [edx+0x848]
    c.ecx = c.esp + 0x1Cu;  // 00757E90 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00757E94 push ecx
    Push(c, c.eax);  // 00757E95 push eax
    CallAt(c, R32(0x922688u), 0x00757E9C);  // 00757E96 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00757E9C add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00757E9F lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00757EA3 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00757EAC);  // 00757EA7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00757EAC lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757EB0 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757EBA);  // 00757EB5 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00757EBA push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00757EBF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00757EC8);  // 00757EC3 call 0x0011EB50
    SetLow8(c.ebx, 0x1Bu);  // 00757EC8 mov bl, 0x1B
    Push(c, 0x820010u);  // 00757ECA push 0x820010
    c.ecx = c.esp + 0x1Cu;  // 00757ECF lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00757ED3 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x00757EDC);  // 00757ED7 call 0x0011EB50
    c.edi = 0u;  // 00757EDC xor edi, edi
    Push(c, c.edi);  // 00757EDE push edi
    Push(c, c.edi);  // 00757EDF push edi
    c.edx = c.esp + 0x1Cu;  // 00757EE0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00757EE4 push edx
    c.eax = c.esp + 0x24u;  // 00757EE5 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00757EE9 push eax
    W8(c.esp + 0x48u, uint8_t(0x1Cu));  // 00757EEA mov byte ptr [esp+0x48], 0x1C
    CallAt(c, R32(0x9221CCu), 0x00757EF5);  // 00757EEF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00757EF5 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 00757EFB mov [esp+0x1C], eax
    if (ua == ub) {  // 00757EFF jnz 0x00757F05
        W32(c.esp + 0x1Cu, c.edi);  // 00757F01 mov [esp+0x1C], edi
    }
    c.ecx = R32(0x922030u);  // 00757F05 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 00757F0B mov eax, [ecx+0x908]
    c.edx = c.esp + 0x1Cu;  // 00757F11 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00757F15 push edx
    Push(c, c.eax);  // 00757F16 push eax
    CallAt(c, R32(0x922688u), 0x00757F1D);  // 00757F17 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00757F1D add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00757F20 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00757F24 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00757F2D);  // 00757F28 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00757F2D lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757F31 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757F3B);  // 00757F36 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00757F3B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00757F40 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00757F49);  // 00757F44 call 0x0011EB50
    SetLow8(c.ebx, 0x1Du);  // 00757F49 mov bl, 0x1D
    Push(c, 0x820004u);  // 00757F4B push 0x820004
    c.ecx = c.esp + 0x1Cu;  // 00757F50 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00757F54 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x00757F5D);  // 00757F58 call 0x0011EB50
    Push(c, c.edi);  // 00757F5D push edi
    Push(c, c.edi);  // 00757F5E push edi
    c.eax = c.esp + 0x1Cu;  // 00757F5F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00757F63 push eax
    c.ecx = c.esp + 0x24u;  // 00757F64 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00757F68 push ecx
    W8(c.esp + 0x48u, uint8_t(0x1Eu));  // 00757F69 mov byte ptr [esp+0x48], 0x1E
    CallAt(c, R32(0x9221CCu), 0x00757F74);  // 00757F6E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00757F74 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 00757F7A mov [esp+0x1C], eax
    if (ua == ub) {  // 00757F7E jnz 0x00757F84
        W32(c.esp + 0x1Cu, c.edi);  // 00757F80 mov [esp+0x1C], edi
    }
    c.eax = R32(0x922044u);  // 00757F84 mov eax, [0x00922044]
    c.edx = c.esp + 0x1Cu;  // 00757F89 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00757F8D push edx
    Push(c, c.eax);  // 00757F8E push eax
    CallAt(c, R32(0x922618u), 0x00757F95);  // 00757F8F call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00757F95 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00757F98 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00757F9C mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00757FA5);  // 00757FA0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00757FA5 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757FA9 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757FB3);  // 00757FAE call 0x0011D640
    Push(c, 0x81FFF0u);  // 00757FB3 push 0x81FFF0
    c.ecx = c.esp + 0x20u;  // 00757FB8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00757FC1);  // 00757FBC call 0x0011EB50
    Push(c, c.edi);  // 00757FC1 push edi
    c.ecx = c.esp + 0x28u;  // 00757FC2 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00757FC6 push ecx
    c.eax = 0x2D36ED4Eu;  // 00757FC7 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00757FCC push eax
    c.edx = c.esp + 0x28u;  // 00757FCD lea edx, [esp+0x28]
    Push(c, c.edx);  // 00757FD1 push edx
    W8(c.esp + 0x48u, uint8_t(0x1Fu));  // 00757FD2 mov byte ptr [esp+0x48], 0x1F
    CallAt(c, 0x0011F5D0, 0x00757FDC);  // 00757FD7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00757FDC add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 00757FDF lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757FE3 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757FED);  // 00757FE8 call 0x0011D640
    if (R32(c.esp + 0x28u) == c.edi) goto loc_0075812D;  // 00757FF1 jz 0x0075812D
    c.ecx = R32(c.esp + 0x2Cu);  // 00757FF7 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 00757FFB xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00757FFF setnle al
    if (c.eax == c.edi) goto loc_0075812D;  // 00758004 jz 0x0075812D
    c.esi = 0x1u;  // 0075800A mov esi, 0x01
    SetLow8(c.ebx, 0x20u);  // 0075800F mov bl, 0x20
loc_00758011:
    c.ebp = c.esi - 0x1u;  // 00758011 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00758016 jnb 0x00758020
        c.eax = R32(c.esp + 0x24u);  // 00758018 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 0075801C add eax, edi
        goto loc_00758035;  // 0075801E jmp 0x00758035
    }
    c.ecx = c.esi + 0x3u;  // 00758020 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00758023 push ecx
    Push(c, c.esi);  // 00758024 push esi
    c.ecx = c.esp + 0x2Cu;  // 00758025 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0075802E);  // 00758029 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0075802E mov edx, [esp+0x24]
    c.eax = c.edi + c.edx * 1;  // 00758032 lea eax, [edi+edx*1]
loc_00758035:
    c.eax = R32(c.eax);  // 00758035 mov eax, [eax]
    Push(c, c.eax);  // 00758037 push eax
    CallAt(c, R32(0x922214u), 0x0075803E);  // 00758038 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0075803E add esp, 0x04
    if (c.eax == 0) goto loc_00758111;  // 00758043 jz 0x00758111
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 0075804D jnb 0x00758058
        c.ecx = R32(c.esp + 0x24u);  // 0075804F mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 00758053 lea eax, [edi+ecx*1]
        goto loc_0075806C;  // 00758056 jmp 0x0075806C
    }
    c.edx = c.esi + 0x3u;  // 00758058 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0075805B push edx
    Push(c, c.esi);  // 0075805C push esi
    c.ecx = c.esp + 0x2Cu;  // 0075805D lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00758066);  // 00758061 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00758066 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 0075806A add eax, edi
loc_0075806C:
    c.eax = R32(c.eax);  // 0075806C mov eax, [eax]
    Push(c, c.eax);  // 0075806E push eax
    CallAt(c, R32(0x922210u), 0x00758075);  // 0075806F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00758075 add esp, 0x04
    if (c.eax == 0) goto loc_00758111;  // 0075807A jz 0x00758111
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 00758084 jnb 0x0075808F
        c.ecx = R32(c.esp + 0x24u);  // 00758086 mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 0075808A lea eax, [edi+ecx*1]
        goto loc_007580A3;  // 0075808D jmp 0x007580A3
    }
    c.edx = c.esi + 0x3u;  // 0075808F lea edx, [esi+0x03]
    Push(c, c.edx);  // 00758092 push edx
    Push(c, c.esi);  // 00758093 push esi
    c.ecx = c.esp + 0x2Cu;  // 00758094 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0075809D);  // 00758098 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 0075809D mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 007580A1 add eax, edi
loc_007580A3:
    c.eax = R32(c.eax);  // 007580A3 mov eax, [eax]
    Push(c, c.eax);  // 007580A5 push eax
    CallAt(c, R32(0x922730u), 0x007580AC);  // 007580A6 call [0x00922730]
    c.esp = c.esp + 0x4u;  // 007580AC add esp, 0x04
    Push(c, 0x81FC70u);  // 007580AF push 0x81FC70
    c.ecx = c.esp + 0x20u;  // 007580B4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x007580BD);  // 007580B8 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 007580C1 mov byte ptr [esp+0x38], bl
    if (ua < ub) {  // 007580C5 jnb 0x007580D0
        c.ecx = R32(c.esp + 0x24u);  // 007580C7 mov ecx, [esp+0x24]
        c.ebp = c.edi + c.ecx * 1;  // 007580CB lea ebp, [edi+ecx*1]
        goto loc_007580E5;  // 007580CE jmp 0x007580E5
    }
    c.edx = c.esi + 0x3u;  // 007580D0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 007580D3 push edx
    Push(c, c.esi);  // 007580D4 push esi
    c.ecx = c.esp + 0x2Cu;  // 007580D5 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x007580DE);  // 007580D9 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 007580DE mov eax, [esp+0x24]
    c.ebp = c.edi + c.eax * 1;  // 007580E2 lea ebp, [edi+eax*1]
loc_007580E5:
    Push(c, c.ecx);  // 007580E5 push ecx
    c.edx = c.esp + 0x20u;  // 007580E6 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 007580EA mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 007580EC mov [esp+0x24], esp
    Push(c, c.edx);  // 007580F0 push edx
    CallAt(c, 0x0011D5E0, 0x007580F6);  // 007580F1 call 0x0011D5E0
    c.eax = R32(c.ebp);  // 007580F6 mov eax, [ebp]
    Push(c, c.eax);  // 007580F9 push eax
    CallAt(c, R32(0x922C1Cu), 0x00758100);  // 007580FA call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00758100 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00758103 lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00758107 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00758111);  // 0075810C call 0x0011D640
loc_00758111:
    c.ecx = R32(c.esp + 0x2Cu);  // 00758111 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00758115 inc esi
    c.eax = 0u;  // 00758116 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00758118 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0075811B lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00758120 setl al
    if (c.eax != 0) goto loc_00758011;  // 00758125 jnz 0x00758011
    c.edi = 0u;  // 0075812B xor edi, edi
loc_0075812D:
    Push(c, 0x81E80Cu);  // 0075812D push 0x81E80C
    c.ecx = c.esp + 0x20u;  // 00758132 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0075813B);  // 00758136 call 0x0011EB50
    Push(c, 0x1u);  // 0075813B push 0x01
    Push(c, c.edi);  // 0075813D push edi
    Push(c, c.edi);  // 0075813E push edi
    c.eax = c.esp + 0x28u;  // 0075813F lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00758143 push 0xD786B4C
    Push(c, c.eax);  // 00758148 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x21u));  // 00758149 mov byte ptr [esp+0x4C], 0x21
    CallAt(c, R32(0x9221C4u), 0x00758154);  // 0075814E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00758154 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00758157 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0075815B mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0075815D mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00758167);  // 00758162 call 0x0011D640
    Push(c, c.esi);  // 00758167 push esi
    CallAt(c, R32(0x922214u), 0x0075816E);  // 00758168 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0075816E add esp, 0x04
    if (c.eax != 0) {  // 00758173 jz 0x0075818C
        c.eax = 0xE2A210CFu;  // 00758175 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0075817A push eax
        Push(c, c.ecx);  // 0075817B push ecx
        c.eax = c.esp;  // 0075817C mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0075817E mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 00758182 mov [eax], esi
        CallAt(c, 0x0011E570, 0x00758189);  // 00758184 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00758189 add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 0075818C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00758191 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0075819A);  // 00758195 call 0x0011EB50
    SetLow8(c.ebx, 0x22u);  // 0075819A mov bl, 0x22
    Push(c, 0x81FFD8u);  // 0075819C push 0x81FFD8
    c.ecx = c.esp + 0x1Cu;  // 007581A1 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 007581A5 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x007581AE);  // 007581A9 call 0x0011EB50
    Push(c, c.edi);  // 007581AE push edi
    Push(c, c.edi);  // 007581AF push edi
    c.ecx = c.esp + 0x1Cu;  // 007581B0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007581B4 push ecx
    c.edx = c.esp + 0x24u;  // 007581B5 lea edx, [esp+0x24]
    Push(c, c.edx);  // 007581B9 push edx
    W8(c.esp + 0x48u, uint8_t(0x23u));  // 007581BA mov byte ptr [esp+0x48], 0x23
    CallAt(c, R32(0x9221CCu), 0x007581C5);  // 007581BF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007581C5 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 007581CB mov [esp+0x1C], eax
    if (ua == ub) {  // 007581CF jnz 0x007581D5
        W32(c.esp + 0x1Cu, c.edi);  // 007581D1 mov [esp+0x1C], edi
    }
    c.eax = R32(0x922030u);  // 007581D5 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 007581DA mov eax, [eax+0x848]
    c.ecx = c.esp + 0x1Cu;  // 007581E0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007581E4 push ecx
    Push(c, c.eax);  // 007581E5 push eax
    CallAt(c, R32(0x922688u), 0x007581EC);  // 007581E6 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 007581EC add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 007581EF lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 007581F3 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x007581FC);  // 007581F7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 007581FC lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00758200 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x0075820A);  // 00758205 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0075820A push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0075820F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00758218);  // 00758213 call 0x0011EB50
    SetLow8(c.ebx, 0x24u);  // 00758218 mov bl, 0x24
    Push(c, 0x81FFC0u);  // 0075821A push 0x81FFC0
    c.ecx = c.esp + 0x1Cu;  // 0075821F lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00758223 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x0075822C);  // 00758227 call 0x0011EB50
    c.esi = 0u;  // 0075822C xor esi, esi
    Push(c, c.esi);  // 0075822E push esi
    Push(c, c.esi);  // 0075822F push esi
    c.edx = c.esp + 0x1Cu;  // 00758230 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00758234 push edx
    c.eax = c.esp + 0x24u;  // 00758235 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00758239 push eax
    W8(c.esp + 0x48u, uint8_t(0x25u));  // 0075823A mov byte ptr [esp+0x48], 0x25
    CallAt(c, R32(0x9221CCu), 0x00758245);  // 0075823F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00758245 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 0075824B mov [esp+0x1C], eax
    if (ua == ub) {  // 0075824F jnz 0x00758255
        W32(c.esp + 0x1Cu, c.esi);  // 00758251 mov [esp+0x1C], esi
    }
    c.ecx = R32(0x922030u);  // 00758255 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 0075825B mov eax, [ecx+0x908]
    c.edx = c.esp + 0x1Cu;  // 00758261 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00758265 push edx
    Push(c, c.eax);  // 00758266 push eax
    CallAt(c, R32(0x922688u), 0x0075826D);  // 00758267 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0075826D add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00758270 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00758274 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0075827D);  // 00758278 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0075827D lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00758281 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x0075828B);  // 00758286 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0075828B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00758290 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00758299);  // 00758294 call 0x0011EB50
    SetLow8(c.ebx, 0x26u);  // 00758299 mov bl, 0x26
    Push(c, 0x81FFACu);  // 0075829B push 0x81FFAC
    c.ecx = c.esp + 0x1Cu;  // 007582A0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 007582A4 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x007582AD);  // 007582A8 call 0x0011EB50
    Push(c, c.esi);  // 007582AD push esi
    Push(c, c.esi);  // 007582AE push esi
    c.eax = c.esp + 0x1Cu;  // 007582AF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007582B3 push eax
    c.ecx = c.esp + 0x24u;  // 007582B4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 007582B8 push ecx
    W8(c.esp + 0x48u, uint8_t(0x27u));  // 007582B9 mov byte ptr [esp+0x48], 0x27
    CallAt(c, R32(0x9221CCu), 0x007582C4);  // 007582BE call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007582C4 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 007582CA mov [esp+0x1C], eax
    if (ua == ub) {  // 007582CE jnz 0x007582D4
        W32(c.esp + 0x1Cu, c.esi);  // 007582D0 mov [esp+0x1C], esi
    }
    c.eax = R32(0x922044u);  // 007582D4 mov eax, [0x00922044]
    c.edx = c.esp + 0x1Cu;  // 007582D9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007582DD push edx
    Push(c, c.eax);  // 007582DE push eax
    CallAt(c, R32(0x922618u), 0x007582E5);  // 007582DF call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007582E5 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 007582E8 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 007582EC mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x007582F5);  // 007582F0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 007582F5 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 007582F9 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00758303);  // 007582FE call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00758303 mov eax, [esp+0x24]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00758309 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 00758311 jz 0x0075831C
        Push(c, c.eax);  // 00758313 push eax
        CallAt(c, 0x002F5E10, 0x00758319);  // 00758314 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00758319 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 0075831C mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00758320 pop edi
    c.esi = Pop(c);  // 00758321 pop esi
    c.ebp = Pop(c);  // 00758322 pop ebp
    W32(c.fs_base, c.ecx);  // 00758323 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0075832A pop ebx
    c.esp = c.esp + 0x2Cu;  // 0075832B add esp, 0x2C
    return Ret(c);  // 0075832E ret
}

// BroLvl_eilendorf_Event1SquadSpots (007597F0): calls the script interface's GScr_GetNode ("targetname", "kelly_intro_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "smith_intro_spot"), the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "kelly_event1_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "smith_event1_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySoundWithNotify ("EIL_E01L08_KEL_MoveUpTheR"), Scr_Wait, Scr_StartThread_ent_i_ent_hash_EILEDORF, the script interface's GScr_GetEntArray ("t_start_bridge_shermans"), Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_StartThread_ent_str_PROLOGUE ("event2_mortar_spots"), the script interface's GScr_GetEntArray ("road_german1"), the script interface's GScr_ForceSpawn, the script interface's GScr_GetEntArray ("road_german2"), the script interface's GScr_ForceSpawn, the script interface's GScr_GetEntArray ("road_german3"), the script interface's GScr_ForceSpawn, Scr_Wait, the script interface's GScr_GetNode ("targetname", "kelly_road_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "smith_road_spot"), the script interface's GScr_SetGoalPosFromNode, BroLvl_eiledorf_WaitLoop_7498F0 ("road_germans_clear", "road_germans"), the script interface's GScr_GetNode ("targetname", "kelly_event2_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "smith_event2_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("tanks_passed_corner"), the script interface's GScr_PlaySoundWithNotify ("EIL_ADDL01_SMI_ShermansLe") (notify hashes 0xFFFFFFFF, 0x3F800000, 0xF7458E42, 0xD6503E69, 0x3DCCCCCD); sets to 1 the byte +0x38 of an object it holds (the level object for a notify); threads of BroLvl_eilendorf_Event3RallyArea; in an SEH frame, its script strings released
void BroLvl_eilendorf_Event1SquadSpots(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007597F0 push 0xFFFFFFFF
    Push(c, 0x3674DCu);  // 007597F2 push 0x3674DC
    c.eax = R32(c.fs_base);  // 007597F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007597FD push eax
    W32(c.fs_base, c.esp);  // 007597FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00759805 sub esp, 0x10
    Push(c, c.ebx);  // 00759808 push ebx
    Push(c, c.ebp);  // 00759809 push ebp
    Push(c, c.esi);  // 0075980A push esi
    Push(c, c.edi);  // 0075980B push edi
    Push(c, 0x82DDA8u);  // 0075980C push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00759811 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075981A);  // 00759815 call 0x0011EB50
    c.ebp = 0u;  // 0075981A xor ebp, ebp
    Push(c, 0x81F60Cu);  // 0075981C push 0x81F60C
    c.ecx = c.esp + 0x18u;  // 00759821 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebp);  // 00759825 mov [esp+0x2C], ebp
    CallAt(c, 0x0011EB50, 0x0075982E);  // 00759829 call 0x0011EB50
    Push(c, c.ebp);  // 0075982E push ebp
    Push(c, c.ebp);  // 0075982F push ebp
    c.eax = c.esp + 0x20u;  // 00759830 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00759834 push eax
    c.ecx = c.esp + 0x20u;  // 00759835 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00759839 push ecx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0075983A mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221CCu), 0x00759845);  // 0075983F call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00759845 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00759848 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 0075984D mov [esp+0x10], eax
    if (ua == ub) {  // 00759851 jnz 0x00759857
        W32(c.esp + 0x10u, c.ebp);  // 00759853 mov [esp+0x10], ebp
    }
    c.edx = R32(0x922030u);  // 00759857 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 0075985D mov eax, [edx+0x848]
    c.ecx = c.esp + 0x10u;  // 00759863 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00759867 push ecx
    Push(c, c.eax);  // 00759868 push eax
    CallAt(c, R32(0x922688u), 0x0075986F);  // 00759869 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0075986F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00759872 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00759876 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x00759880);  // 0075987B call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00759880 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 00759884 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0075988D);  // 00759888 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0075988D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00759892 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075989B);  // 00759896 call 0x0011EB50
    c.ebx = 0x2u;  // 0075989B mov ebx, 0x02
    Push(c, 0x81F5F8u);  // 007598A0 push 0x81F5F8
    c.ecx = c.esp + 0x18u;  // 007598A5 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 007598A9 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x007598B2);  // 007598AD call 0x0011EB50
    Push(c, c.ebp);  // 007598B2 push ebp
    Push(c, c.ebp);  // 007598B3 push ebp
    c.edx = c.esp + 0x18u;  // 007598B4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007598B8 push edx
    c.eax = c.esp + 0x20u;  // 007598B9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007598BD push eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 007598BE mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221CCu), 0x007598C9);  // 007598C3 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007598C9 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 007598CE mov [esp+0x18], eax
    if (ua == ub) {  // 007598D2 jnz 0x007598D8
        W32(c.esp + 0x18u, c.ebp);  // 007598D4 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x922030u);  // 007598D8 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 007598DE mov eax, [ecx+0x908]
    c.edx = c.esp + 0x18u;  // 007598E4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007598E8 push edx
    Push(c, c.eax);  // 007598E9 push eax
    CallAt(c, R32(0x922688u), 0x007598F0);  // 007598EA call [0x00922688]
    c.esp = c.esp + 0x8u;  // 007598F0 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007598F3 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 007598F7 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00759900);  // 007598FB call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00759900 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00759904 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0075990D);  // 00759908 call 0x0011D640
    Push(c, 0x3F800000u);  // 0075990D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00759917);  // 00759912 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00759917 add esp, 0x04
    Push(c, 0x82DDA8u);  // 0075991A push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075991F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00759928);  // 00759923 call 0x0011EB50
    c.ebx = 0x4u;  // 00759928 mov ebx, 0x04
    Push(c, 0x820274u);  // 0075992D push 0x820274
    c.ecx = c.esp + 0x18u;  // 00759932 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00759936 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0075993F);  // 0075993A call 0x0011EB50
    Push(c, c.ebp);  // 0075993F push ebp
    Push(c, c.ebp);  // 00759940 push ebp
    c.eax = c.esp + 0x18u;  // 00759941 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00759945 push eax
    c.ecx = c.esp + 0x20u;  // 00759946 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0075994A push ecx
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 0075994B mov byte ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221CCu), 0x00759956);  // 00759950 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00759956 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0075995B mov [esp+0x18], eax
    if (ua == ub) {  // 0075995F jnz 0x00759965
        W32(c.esp + 0x18u, c.ebp);  // 00759961 mov [esp+0x18], ebp
    }
    c.edx = R32(0x922030u);  // 00759965 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 0075996B mov eax, [edx+0x848]
    c.ecx = c.esp + 0x18u;  // 00759971 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00759975 push ecx
    Push(c, c.eax);  // 00759976 push eax
    CallAt(c, R32(0x922688u), 0x0075997D);  // 00759977 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0075997D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00759980 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00759984 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0075998D);  // 00759988 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075998D lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00759991 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0075999A);  // 00759995 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0075999A push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075999F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007599A8);  // 007599A3 call 0x0011EB50
    c.ebx = 0x6u;  // 007599A8 mov ebx, 0x06
    Push(c, 0x820260u);  // 007599AD push 0x820260
    c.ecx = c.esp + 0x18u;  // 007599B2 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 007599B6 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x007599BF);  // 007599BA call 0x0011EB50
    Push(c, c.ebp);  // 007599BF push ebp
    Push(c, c.ebp);  // 007599C0 push ebp
    c.edx = c.esp + 0x18u;  // 007599C1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007599C5 push edx
    c.eax = c.esp + 0x20u;  // 007599C6 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007599CA push eax
    W8(c.esp + 0x38u, uint8_t(0x7u));  // 007599CB mov byte ptr [esp+0x38], 0x07
    CallAt(c, R32(0x9221CCu), 0x007599D6);  // 007599D0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007599D6 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 007599DB mov [esp+0x18], eax
    if (ua == ub) {  // 007599DF jnz 0x007599E5
        W32(c.esp + 0x18u, c.ebp);  // 007599E1 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x922030u);  // 007599E5 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 007599EB mov eax, [ecx+0x908]
    c.edx = c.esp + 0x18u;  // 007599F1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007599F5 push edx
    Push(c, c.eax);  // 007599F6 push eax
    CallAt(c, R32(0x922688u), 0x007599FD);  // 007599F7 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 007599FD add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00759A00 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00759A04 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00759A0D);  // 00759A08 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00759A0D lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00759A11 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00759A1A);  // 00759A15 call 0x0011D640
    c.eax = R32(0x922030u);  // 00759A1A mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 00759A21 jz 0x00759A28
        c.eax = c.eax + 0x4u;  // 00759A23 add eax, 0x04
        goto loc_00759A2A;  // 00759A26 jmp 0x00759A2A
    }
    c.eax = 0u;  // 00759A28 xor eax, eax
loc_00759A2A:
    c.edi = R32(c.eax);  // 00759A2A mov edi, [eax]
    Push(c, 0xCu);  // 00759A2C push 0x0C
    CallAt(c, R32(0x922928u), 0x00759A34);  // 00759A2E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00759A34 add esp, 0x04
    if (c.eax != c.ebp) {  // 00759A39 jz 0x00759A4D
        W32(c.eax, 0x7F5BA0u);  // 00759A3B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7589F0u);  // 00759A41 mov dword ptr [eax+0x04], 0x7589F0
        W32(c.eax + 0x8u, c.edi);  // 00759A48 mov [eax+0x08], edi
        goto loc_00759A4F;  // 00759A4B jmp 0x00759A4F
    }
    c.eax = 0u;  // 00759A4D xor eax, eax
loc_00759A4F:
    Push(c, c.ebp);  // 00759A4F push ebp
    Push(c, c.eax);  // 00759A50 push eax
    Push(c, c.edi);  // 00759A51 push edi
    Push(c, c.ebp);  // 00759A52 push ebp
    Push(c, c.ebp);  // 00759A53 push ebp
    Push(c, c.ebp);  // 00759A54 push ebp
    CallAt(c, R32(0x92216Cu), 0x00759A5B);  // 00759A55 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00759A5B add esp, 0x18
    Push(c, 0x820244u);  // 00759A5E push 0x820244
    c.ecx = c.esp + 0x1Cu;  // 00759A63 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00759A6C);  // 00759A67 call 0x0011EB50
    c.eax = R32(0x922030u);  // 00759A6C mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 00759A71 mov eax, [eax+0x848]
    Push(c, c.ebp);  // 00759A77 push ebp
    Push(c, 0xF7458E42u);  // 00759A78 push 0xF7458E42
    c.ecx = c.esp + 0x20u;  // 00759A7D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00759A81 push ecx
    Push(c, c.eax);  // 00759A82 push eax
    W32(c.esp + 0x38u, 0x8u);  // 00759A83 mov dword ptr [esp+0x38], 0x08
    CallAt(c, R32(0x92220Cu), 0x00759A91);  // 00759A8B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00759A91 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00759A94 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 00759A98 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00759AA1);  // 00759A9C call 0x0011D640
    Push(c, 0x3F800000u);  // 00759AA1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00759AAB);  // 00759AA6 call 0x0011E4F0
    c.eax = R32(0x922030u);  // 00759AAB mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 00759AB0 add esp, 0x04
    if (c.eax != c.ebp) {  // 00759AB5 jz 0x00759ABC
        c.ecx = c.eax + 0x4u;  // 00759AB7 lea ecx, [eax+0x04]
        goto loc_00759ABE;  // 00759ABA jmp 0x00759ABE
    }
    c.ecx = 0u;  // 00759ABC xor ecx, ecx
loc_00759ABE:
    c.edx = R32(c.ecx);  // 00759ABE mov edx, [ecx]
    Push(c, c.ecx);  // 00759AC0 push ecx
    c.eax = c.esp;  // 00759AC1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00759AC3 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00759AC7 mov [eax], edx
    CallAt(c, 0x007431C0, 0x00759ACE);  // 00759AC9 call 0x007431C0
    c.esp = c.esp + 0x4u;  // 00759ACE add esp, 0x04
    Push(c, 0x81E568u);  // 00759AD1 push 0x81E568
    c.ecx = c.esp + 0x1Cu;  // 00759AD6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00759ADF);  // 00759ADA call 0x0011EB50
    Push(c, 0x1u);  // 00759ADF push 0x01
    Push(c, c.ebp);  // 00759AE1 push ebp
    Push(c, c.ebp);  // 00759AE2 push ebp
    c.eax = c.esp + 0x24u;  // 00759AE3 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00759AE7 push 0xD786B4C
    Push(c, c.eax);  // 00759AEC push eax
    W32(c.esp + 0x3Cu, 0x9u);  // 00759AED mov dword ptr [esp+0x3C], 0x09
    CallAt(c, R32(0x9221C4u), 0x00759AFB);  // 00759AF5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00759AFB add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00759AFE lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00759B02 mov edi, eax
    W32(c.esp + 0x28u, c.esi);  // 00759B04 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00759B0D);  // 00759B08 call 0x0011D640
    Push(c, c.edi);  // 00759B0D push edi
    CallAt(c, R32(0x922214u), 0x00759B14);  // 00759B0E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00759B14 add esp, 0x04
    if (c.eax != 0) {  // 00759B19 jz 0x00759B32
        c.eax = 0xE2A210CFu;  // 00759B1B mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00759B20 push eax
        Push(c, c.ecx);  // 00759B21 push ecx
        c.eax = c.esp;  // 00759B22 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00759B24 mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 00759B28 mov [eax], edi
        CallAt(c, 0x0011E570, 0x00759B2F);  // 00759B2A call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00759B2F add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 00759B32 mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 00759B39 jz 0x00759B40
        c.eax = c.eax + 0x4u;  // 00759B3B add eax, 0x04
        goto loc_00759B42;  // 00759B3E jmp 0x00759B42
    }
    c.eax = 0u;  // 00759B40 xor eax, eax
loc_00759B42:
    c.eax = R32(c.eax);  // 00759B42 mov eax, [eax]
    Push(c, 0xD6503E69u);  // 00759B44 push 0xD6503E69
    Push(c, c.eax);  // 00759B49 push eax
    CallAt(c, R32(0x9221A4u), 0x00759B50);  // 00759B4A call [0x009221A4]
    c.ecx = R32(0x922030u);  // 00759B50 mov ecx, [0x00922030]
    LoadSS(c, 0, R32(0x83EBA8u));  // 00759B56 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.ecx + 0x99Cu, c.xmm[0].u[0]);  // 00759B5E movss [ecx+0x99C], xmm0
    c.edx = R32(0x922030u);  // 00759B66 mov edx, [0x00922030]
    LoadSS(c, 0, R32(0x83ECE8u));  // 00759B6C movss xmm0, dword ptr [0x0083ECE8]
    W32(c.edx + 0x888u, c.xmm[0].u[0]);  // 00759B74 movss [edx+0x888], xmm0
    c.eax = R32(0x922030u);  // 00759B7C mov eax, [0x00922030]
    LoadSS(c, 0, R32(0x83ED18u));  // 00759B81 movss xmm0, dword ptr [0x0083ED18]
    W32(c.eax + 0x97Cu, c.xmm[0].u[0]);  // 00759B89 movss [eax+0x97C], xmm0
    c.edi = R32(0x922030u);  // 00759B91 mov edi, [0x00922030]
    c.esp = c.esp + 0x8u;  // 00759B97 add esp, 0x08
    if (c.edi != c.ebp) {  // 00759B9C jz 0x00759BA3
        c.edi = c.edi + 0x4u;  // 00759B9E add edi, 0x04
        goto loc_00759BA5;  // 00759BA1 jmp 0x00759BA5
    }
    c.edi = 0u;  // 00759BA3 xor edi, edi
loc_00759BA5:
    Push(c, 0x820230u);  // 00759BA5 push 0x820230
    c.ecx = c.esp + 0x1Cu;  // 00759BAA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00759BB3);  // 00759BAE call 0x0011EB50
    Push(c, c.eax);  // 00759BB3 push eax
    Push(c, c.ecx);  // 00759BB4 push ecx
    c.ecx = R32(c.edi);  // 00759BB5 mov ecx, [edi]
    c.eax = c.esp;  // 00759BB7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00759BB9 mov [esp+0x1C], esp
    Push(c, 0x74A330u);  // 00759BBD push 0x74A330
    Push(c, c.ebp);  // 00759BC2 push ebp
    Push(c, c.ebp);  // 00759BC3 push ebp
    Push(c, c.ebp);  // 00759BC4 push ebp
    Push(c, c.ebp);  // 00759BC5 push ebp
    W32(c.esp + 0x44u, 0xAu);  // 00759BC6 mov dword ptr [esp+0x44], 0x0A
    W32(c.eax, c.ecx);  // 00759BCE mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00759BD5);  // 00759BD0 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00759BD5 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 00759BD8 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 00759BDC mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00759BE5);  // 00759BE0 call 0x0011D640
    Push(c, 0x820220u);  // 00759BE5 push 0x820220
    c.ecx = c.esp + 0x1Cu;  // 00759BEA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00759BF3);  // 00759BEE call 0x0011EB50
    Push(c, c.ebp);  // 00759BF3 push ebp
    Push(c, c.ebp);  // 00759BF4 push ebp
    Push(c, c.ebp);  // 00759BF5 push ebp
    c.edx = c.esp + 0x24u;  // 00759BF6 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00759BFA push 0xD786B4C
    Push(c, c.edx);  // 00759BFF push edx
    W32(c.esp + 0x3Cu, 0xBu);  // 00759C00 mov dword ptr [esp+0x3C], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00759C0E);  // 00759C08 call [0x009221C4]
    Push(c, c.ebp);  // 00759C0E push ebp
    Push(c, c.eax);  // 00759C0F push eax
    CallAt(c, R32(0x922520u), 0x00759C16);  // 00759C10 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 00759C16 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 00759C19 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 00759C1D mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00759C26);  // 00759C21 call 0x0011D640
    Push(c, 0x820210u);  // 00759C26 push 0x820210
    c.ecx = c.esp + 0x1Cu;  // 00759C2B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00759C34);  // 00759C2F call 0x0011EB50
    Push(c, c.ebp);  // 00759C34 push ebp
    Push(c, c.ebp);  // 00759C35 push ebp
    Push(c, c.ebp);  // 00759C36 push ebp
    c.eax = c.esp + 0x24u;  // 00759C37 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00759C3B push 0xD786B4C
    Push(c, c.eax);  // 00759C40 push eax
    W32(c.esp + 0x3Cu, 0xCu);  // 00759C41 mov dword ptr [esp+0x3C], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00759C4F);  // 00759C49 call [0x009221C4]
    Push(c, c.ebp);  // 00759C4F push ebp
    Push(c, c.eax);  // 00759C50 push eax
    CallAt(c, R32(0x922520u), 0x00759C57);  // 00759C51 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 00759C57 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 00759C5A lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 00759C5E mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00759C67);  // 00759C62 call 0x0011D640
    Push(c, 0x820200u);  // 00759C67 push 0x820200
    c.ecx = c.esp + 0x1Cu;  // 00759C6C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00759C75);  // 00759C70 call 0x0011EB50
    Push(c, c.ebp);  // 00759C75 push ebp
    Push(c, c.ebp);  // 00759C76 push ebp
    Push(c, c.ebp);  // 00759C77 push ebp
    c.ecx = c.esp + 0x24u;  // 00759C78 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00759C7C push 0xD786B4C
    Push(c, c.ecx);  // 00759C81 push ecx
    W32(c.esp + 0x3Cu, 0xDu);  // 00759C82 mov dword ptr [esp+0x3C], 0x0D
    CallAt(c, R32(0x9221C4u), 0x00759C90);  // 00759C8A call [0x009221C4]
    Push(c, c.ebp);  // 00759C90 push ebp
    Push(c, c.eax);  // 00759C91 push eax
    CallAt(c, R32(0x922520u), 0x00759C98);  // 00759C92 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 00759C98 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 00759C9B lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.esi);  // 00759C9F mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00759CA8);  // 00759CA3 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00759CA8 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00759CB2);  // 00759CAD call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00759CB2 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00759CB5 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00759CBA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00759CC3);  // 00759CBE call 0x0011EB50
    c.ebx = 0xEu;  // 00759CC3 mov ebx, 0x0E
    Push(c, 0x8201F0u);  // 00759CC8 push 0x8201F0
    c.ecx = c.esp + 0x18u;  // 00759CCD lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00759CD1 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00759CDA);  // 00759CD5 call 0x0011EB50
    Push(c, c.ebp);  // 00759CDA push ebp
    Push(c, c.ebp);  // 00759CDB push ebp
    c.edx = c.esp + 0x18u;  // 00759CDC lea edx, [esp+0x18]
    Push(c, c.edx);  // 00759CE0 push edx
    c.eax = c.esp + 0x20u;  // 00759CE1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00759CE5 push eax
    W8(c.esp + 0x38u, uint8_t(0xFu));  // 00759CE6 mov byte ptr [esp+0x38], 0x0F
    CallAt(c, R32(0x9221CCu), 0x00759CF1);  // 00759CEB call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00759CF1 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00759CF6 mov [esp+0x18], eax
    if (ua == ub) {  // 00759CFA jnz 0x00759D00
        W32(c.esp + 0x18u, c.ebp);  // 00759CFC mov [esp+0x18], ebp
    }
    c.ecx = R32(0x922030u);  // 00759D00 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x848u);  // 00759D06 mov eax, [ecx+0x848]
    c.edx = c.esp + 0x18u;  // 00759D0C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00759D10 push edx
    Push(c, c.eax);  // 00759D11 push eax
    CallAt(c, R32(0x922688u), 0x00759D18);  // 00759D12 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00759D18 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00759D1B lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00759D1F mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00759D28);  // 00759D23 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00759D28 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00759D2C mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00759D35);  // 00759D30 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00759D35 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00759D3A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00759D43);  // 00759D3E call 0x0011EB50
    c.ebx = 0x10u;  // 00759D43 mov ebx, 0x10
    Push(c, 0x8201E0u);  // 00759D48 push 0x8201E0
    c.ecx = c.esp + 0x18u;  // 00759D4D lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00759D51 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00759D5A);  // 00759D55 call 0x0011EB50
    Push(c, c.ebp);  // 00759D5A push ebp
    Push(c, c.ebp);  // 00759D5B push ebp
    c.eax = c.esp + 0x18u;  // 00759D5C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00759D60 push eax
    c.ecx = c.esp + 0x20u;  // 00759D61 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00759D65 push ecx
    W8(c.esp + 0x38u, uint8_t(0x11u));  // 00759D66 mov byte ptr [esp+0x38], 0x11
    CallAt(c, R32(0x9221CCu), 0x00759D71);  // 00759D6B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00759D71 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00759D76 mov [esp+0x18], eax
    if (ua == ub) {  // 00759D7A jnz 0x00759D80
        W32(c.esp + 0x18u, c.ebp);  // 00759D7C mov [esp+0x18], ebp
    }
    c.edx = R32(0x922030u);  // 00759D80 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 00759D86 mov eax, [edx+0x908]
    c.ecx = c.esp + 0x18u;  // 00759D8C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00759D90 push ecx
    Push(c, c.eax);  // 00759D91 push eax
    CallAt(c, R32(0x922688u), 0x00759D98);  // 00759D92 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00759D98 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00759D9B lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00759D9F mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00759DA8);  // 00759DA3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00759DA8 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00759DAC mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00759DB5);  // 00759DB0 call 0x0011D640
    c.edi = R32(0x922030u);  // 00759DB5 mov edi, [0x00922030]
    if (c.edi != c.ebp) {  // 00759DBD jz 0x00759DC4
        c.edi = c.edi + 0x4u;  // 00759DBF add edi, 0x04
        goto loc_00759DC6;  // 00759DC2 jmp 0x00759DC6
    }
    c.edi = 0u;  // 00759DC4 xor edi, edi
loc_00759DC6:
    Push(c, c.ecx);  // 00759DC6 push ecx
    c.ecx = c.esp;  // 00759DC7 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00759DC9 mov [esp+0x1C], esp
    Push(c, 0x8201CCu);  // 00759DCD push 0x8201CC
    CallAt(c, 0x0011EB50, 0x00759DD7);  // 00759DD2 call 0x0011EB50
    Push(c, c.ecx);  // 00759DD7 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00759DD8 mov [esp+0x1C], esp
    c.eax = c.esp;  // 00759DDC mov eax, esp
    Push(c, c.ecx);  // 00759DDE push ecx
    c.ecx = c.esp;  // 00759DDF mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00759DE1 mov [esp+0x20], esp
    Push(c, 0x8201BCu);  // 00759DE5 push 0x8201BC
    W32(c.esp + 0x38u, 0x12u);  // 00759DEA mov dword ptr [esp+0x38], 0x12
    W32(c.eax, 0x1u);  // 00759DF2 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00759DFD);  // 00759DF8 call 0x0011EB50
    c.edx = R32(c.edi);  // 00759DFD mov edx, [edi]
    Push(c, c.ecx);  // 00759DFF push ecx
    c.eax = c.esp;  // 00759E00 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00759E02 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00759E06 mov [eax], edx
    W32(c.esp + 0x38u, c.esi);  // 00759E08 mov [esp+0x38], esi
    CallAt(c, 0x007498F0, 0x00759E11);  // 00759E0C call 0x007498F0
    c.esp = c.esp + 0x10u;  // 00759E11 add esp, 0x10
    Push(c, 0x82DDA8u);  // 00759E14 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00759E19 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00759E22);  // 00759E1D call 0x0011EB50
    c.ebx = 0x13u;  // 00759E22 mov ebx, 0x13
    Push(c, 0x8201A8u);  // 00759E27 push 0x8201A8
    c.ecx = c.esp + 0x18u;  // 00759E2C lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00759E30 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00759E39);  // 00759E34 call 0x0011EB50
    Push(c, c.ebp);  // 00759E39 push ebp
    Push(c, c.ebp);  // 00759E3A push ebp
    c.eax = c.esp + 0x18u;  // 00759E3B lea eax, [esp+0x18]
    Push(c, c.eax);  // 00759E3F push eax
    c.ecx = c.esp + 0x20u;  // 00759E40 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00759E44 push ecx
    W8(c.esp + 0x38u, uint8_t(0x14u));  // 00759E45 mov byte ptr [esp+0x38], 0x14
    CallAt(c, R32(0x9221CCu), 0x00759E50);  // 00759E4A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00759E50 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00759E55 mov [esp+0x18], eax
    if (ua == ub) {  // 00759E59 jnz 0x00759E5F
        W32(c.esp + 0x18u, c.ebp);  // 00759E5B mov [esp+0x18], ebp
    }
    c.edx = R32(0x922030u);  // 00759E5F mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 00759E65 mov eax, [edx+0x848]
    c.ecx = c.esp + 0x18u;  // 00759E6B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00759E6F push ecx
    Push(c, c.eax);  // 00759E70 push eax
    CallAt(c, R32(0x922688u), 0x00759E77);  // 00759E71 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00759E77 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00759E7A lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00759E7E mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00759E87);  // 00759E82 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00759E87 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00759E8B mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00759E94);  // 00759E8F call 0x0011D640
    Push(c, 0x82DDA8u);  // 00759E94 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00759E99 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00759EA2);  // 00759E9D call 0x0011EB50
    c.ebx = 0x15u;  // 00759EA2 mov ebx, 0x15
    Push(c, 0x820194u);  // 00759EA7 push 0x820194
    c.ecx = c.esp + 0x18u;  // 00759EAC lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00759EB0 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00759EB9);  // 00759EB4 call 0x0011EB50
    Push(c, c.ebp);  // 00759EB9 push ebp
    Push(c, c.ebp);  // 00759EBA push ebp
    c.edx = c.esp + 0x18u;  // 00759EBB lea edx, [esp+0x18]
    Push(c, c.edx);  // 00759EBF push edx
    c.eax = c.esp + 0x20u;  // 00759EC0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00759EC4 push eax
    W8(c.esp + 0x38u, uint8_t(0x16u));  // 00759EC5 mov byte ptr [esp+0x38], 0x16
    CallAt(c, R32(0x9221CCu), 0x00759ED0);  // 00759ECA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00759ED0 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00759ED5 mov [esp+0x18], eax
    if (ua == ub) {  // 00759ED9 jnz 0x00759EDF
        W32(c.esp + 0x18u, c.ebp);  // 00759EDB mov [esp+0x18], ebp
    }
    c.ecx = R32(0x922030u);  // 00759EDF mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 00759EE5 mov eax, [ecx+0x908]
    c.edx = c.esp + 0x18u;  // 00759EEB lea edx, [esp+0x18]
    Push(c, c.edx);  // 00759EEF push edx
    Push(c, c.eax);  // 00759EF0 push eax
    CallAt(c, R32(0x922688u), 0x00759EF7);  // 00759EF1 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00759EF7 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00759EFA lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00759EFE mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00759F07);  // 00759F02 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00759F07 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00759F0B mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00759F14);  // 00759F0F call 0x0011D640
    c.eax = R32(0x922030u);  // 00759F14 mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 00759F1B jz 0x00759F22
        c.eax = c.eax + 0x4u;  // 00759F1D add eax, 0x04
        goto loc_00759F24;  // 00759F20 jmp 0x00759F24
    }
    c.eax = 0u;  // 00759F22 xor eax, eax
loc_00759F24:
    c.edi = R32(c.eax);  // 00759F24 mov edi, [eax]
    Push(c, 0xCu);  // 00759F26 push 0x0C
    CallAt(c, R32(0x922928u), 0x00759F2E);  // 00759F28 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00759F2E add esp, 0x04
    if (c.eax != c.ebp) {  // 00759F33 jz 0x00759F47
        W32(c.eax, 0x7F5BA0u);  // 00759F35 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x73E540u);  // 00759F3B mov dword ptr [eax+0x04], 0x73E540
        W32(c.eax + 0x8u, c.edi);  // 00759F42 mov [eax+0x08], edi
        goto loc_00759F49;  // 00759F45 jmp 0x00759F49
    }
    c.eax = 0u;  // 00759F47 xor eax, eax
loc_00759F49:
    Push(c, c.ebp);  // 00759F49 push ebp
    Push(c, c.eax);  // 00759F4A push eax
    Push(c, c.edi);  // 00759F4B push edi
    Push(c, c.ebp);  // 00759F4C push ebp
    Push(c, c.ebp);  // 00759F4D push ebp
    Push(c, c.ebp);  // 00759F4E push ebp
    CallAt(c, R32(0x92216Cu), 0x00759F55);  // 00759F4F call [0x0092216C]
    c.eax = R32(0x922030u);  // 00759F55 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 00759F5A add esp, 0x18
    if (c.eax != c.ebp) {  // 00759F5F jz 0x00759F66
        c.eax = c.eax + 0x4u;  // 00759F61 add eax, 0x04
        goto loc_00759F68;  // 00759F64 jmp 0x00759F68
    }
    c.eax = 0u;  // 00759F66 xor eax, eax
loc_00759F68:
    c.edi = R32(c.eax);  // 00759F68 mov edi, [eax]
    Push(c, 0xCu);  // 00759F6A push 0x0C
    CallAt(c, R32(0x922928u), 0x00759F72);  // 00759F6C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00759F72 add esp, 0x04
    if (c.eax != c.ebp) {  // 00759F77 jz 0x00759F8B
        W32(c.eax, 0x7F5BA0u);  // 00759F79 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74A830u);  // 00759F7F mov dword ptr [eax+0x04], 0x74A830
        W32(c.eax + 0x8u, c.edi);  // 00759F86 mov [eax+0x08], edi
        goto loc_00759F8D;  // 00759F89 jmp 0x00759F8D
    }
    c.eax = 0u;  // 00759F8B xor eax, eax
loc_00759F8D:
    Push(c, c.ebp);  // 00759F8D push ebp
    Push(c, c.eax);  // 00759F8E push eax
    Push(c, c.edi);  // 00759F8F push edi
    Push(c, c.ebp);  // 00759F90 push ebp
    Push(c, c.ebp);  // 00759F91 push ebp
    Push(c, c.ebp);  // 00759F92 push ebp
    CallAt(c, R32(0x92216Cu), 0x00759F99);  // 00759F93 call [0x0092216C]
    c.eax = R32(0x922030u);  // 00759F99 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x970u)));  // 00759F9E mov cl, byte ptr [eax+0x970]
    c.esp = c.esp + 0x18u;  // 00759FA4 add esp, 0x18
    if ((c.ecx & 0xFF) == 0) {  // 00759FA9 jnz 0x00759FC4
        c.eax = R32(c.eax + 0x4u);  // 00759FAB mov eax, [eax+0x04]
        Push(c, 0x81E018u);  // 00759FAE push 0x81E018
        Push(c, c.ecx);  // 00759FB3 push ecx
        c.ecx = c.esp;  // 00759FB4 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 00759FB6 mov [esp+0x20], esp
        W32(c.ecx, c.eax);  // 00759FBA mov [ecx], eax
        CallAt(c, 0x0011E750, 0x00759FC1);  // 00759FBC call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00759FC1 add esp, 0x08
    }
    Push(c, 0x820178u);  // 00759FC4 push 0x820178
    c.ecx = c.esp + 0x20u;  // 00759FC9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00759FD2);  // 00759FCD call 0x0011EB50
    c.ecx = R32(0x922030u);  // 00759FD2 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 00759FD8 mov eax, [ecx+0x908]
    Push(c, c.ebp);  // 00759FDE push ebp
    Push(c, 0xF7458E42u);  // 00759FDF push 0xF7458E42
    c.edx = c.esp + 0x24u;  // 00759FE4 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00759FE8 push edx
    Push(c, c.eax);  // 00759FE9 push eax
    W32(c.esp + 0x38u, 0x17u);  // 00759FEA mov dword ptr [esp+0x38], 0x17
    CallAt(c, R32(0x92220Cu), 0x00759FF8);  // 00759FF2 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00759FF8 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 00759FFB lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.esi);  // 00759FFF mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0075A008);  // 0075A003 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0075A008 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0075A00C pop edi
    c.esi = Pop(c);  // 0075A00D pop esi
    c.ebp = Pop(c);  // 0075A00E pop ebp
    W32(c.fs_base, c.ecx);  // 0075A00F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0075A016 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0075A017 add esp, 0x1C
    return Ret(c);  // 0075A01A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00752130) { decomp::BroLvl_eiledorf_GetNode_SetGoalNode_targetname(ctx); }
DECOMP_FUNC(007531D0) { decomp::BroLvl_eilendorf_NorthTrenchLastBunker(ctx); }
DECOMP_FUNC(00754B70) { decomp::BroLvl_eilendorf_CommBunkerDoor(ctx); }
DECOMP_FUNC(0075789D) { decomp::BroLvl_eiledorf_DynArray_Resize_ForceSpawn_spawned(ctx); }
DECOMP_FUNC(007597F0) { decomp::BroLvl_eilendorf_Event1SquadSpots(ctx); }
