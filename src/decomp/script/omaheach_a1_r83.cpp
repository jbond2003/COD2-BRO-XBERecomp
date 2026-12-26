// script / OMAHEACH mission section, agent 1 round 83: omaheach level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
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
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_omaha_beach_SetupSquad_WaitNotifyLoop_69D2C0 (0069D2C0): the texts in friendly_setup func, friends, targetname, initial_node, finished spawning, spawning guys on beach, allies, smith, Pvt. Smith, hawkins, Sgt. Hawkins, bloomfield, Cpl. Bloomfield, kelly, Cpl. Kelly; calls ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrWait_NotifyName, DynArray_PushBack, ScrHandle_GetString2C28, ScriptString_Equals, ScriptString_Copy, Scr_Free; the script interface's 0x9221CC, 0x922618, 0x922520, 0x922214, 0x922928, 0x92216C, 0x92255C, 0x92268C, 0x922D24, 0x922C8C, 0x9223D0, 0x922D2C, 0x922C44, 0x9221C4; a loop; an SEH frame
void BroLvl_omaha_beach_SetupSquad_WaitNotifyLoop_69D2C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0069D2C0 push 0xFFFFFFFF
    Push(c, 0x35C3AEu);  // 0069D2C2 push 0x35C3AE
    c.eax = R32(c.fs_base);  // 0069D2C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069D2CD push eax
    W32(c.fs_base, c.esp);  // 0069D2CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 0069D2D5 sub esp, 0x44
    Push(c, c.ebx);  // 0069D2D8 push ebx
    Push(c, c.ebp);  // 0069D2D9 push ebp
    Push(c, c.esi);  // 0069D2DA push esi
    Push(c, c.edi);  // 0069D2DB push edi
    Push(c, 0x816AACu);  // 0069D2DC push 0x816AAC
    CallAt(c, 0x005B45B0, 0x0069D2E6);  // 0069D2E1 call 0x005B45B0
    c.edi = 0u;  // 0069D2E6 xor edi, edi
    c.esp = c.esp + 0x4u;  // 0069D2E8 add esp, 0x04
    W32(c.esp + 0x48u, c.edi);  // 0069D2EB mov [esp+0x48], edi
    W32(c.esp + 0x4Cu, c.edi);  // 0069D2EF mov [esp+0x4C], edi
    W32(c.esp + 0x50u, c.edi);  // 0069D2F3 mov [esp+0x50], edi
    Push(c, 0x7F6038u);  // 0069D2F7 push 0x7F6038
    c.ecx = c.esp + 0x14u;  // 0069D2FC lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.edi);  // 0069D300 mov [esp+0x60], edi
    CallAt(c, 0x0011EB50, 0x0069D309);  // 0069D304 call 0x0011EB50
    Push(c, c.edi);  // 0069D309 push edi
    c.ecx = c.esp + 0x4Cu;  // 0069D30A lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0069D30E push ecx
    c.eax = 0xD786B4Cu;  // 0069D30F mov eax, 0xD786B4C
    Push(c, c.eax);  // 0069D314 push eax
    c.edx = c.esp + 0x1Cu;  // 0069D315 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0069D319 push edx
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 0069D31A mov byte ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011F5D0, 0x0069D324);  // 0069D31F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0069D324 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0069D327 lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 0069D32B mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x0069D335);  // 0069D330 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0069D335 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0069D33A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0069D343);  // 0069D33E call 0x0011EB50
    SetLow8(c.ebx, 0x2u);  // 0069D343 mov bl, 0x02
    Push(c, 0x816A9Cu);  // 0069D345 push 0x816A9C
    c.ecx = c.esp + 0x14u;  // 0069D34A lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0069D34E mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011EB50, 0x0069D357);  // 0069D352 call 0x0011EB50
    Push(c, c.edi);  // 0069D357 push edi
    Push(c, c.edi);  // 0069D358 push edi
    c.eax = c.esp + 0x1Cu;  // 0069D359 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0069D35D push eax
    c.ecx = c.esp + 0x1Cu;  // 0069D35E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0069D362 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 0069D363 mov byte ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x9221CCu), 0x0069D36E);  // 0069D368 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0069D36E add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 0069D374 mov [esp+0x18], eax
    if (ua == ub) {  // 0069D378 jnz 0x0069D37E
        W32(c.esp + 0x18u, c.edi);  // 0069D37A mov [esp+0x18], edi
    }
    c.ecx = c.esp + 0x10u;  // 0069D37E lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0069D382 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0069D38B);  // 0069D386 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0069D38B lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 0069D38F mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x0069D399);  // 0069D394 call 0x0011D640
    c.edx = R32(0x921F94u);  // 0069D399 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 0069D39F mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x18u;  // 0069D3A5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0069D3A9 push ecx
    Push(c, c.eax);  // 0069D3AA push eax
    CallAt(c, R32(0x922618u), 0x0069D3B1);  // 0069D3AB call [0x00922618]
    c.ecx = R32(c.esp + 0x58u);  // 0069D3B1 mov ecx, [esp+0x58]
    c.eax = 0u;  // 0069D3B5 xor eax, eax
    c.esp = c.esp + 0x8u;  // 0069D3B7 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0069D3BC setnle al
    if (c.eax == c.edi) goto loc_0069D5DD;  // 0069D3C1 jz 0x0069D5DD
    c.ebp = 0u;  // 0069D3C7 xor ebp, ebp
    c.edi = 0x1u;  // 0069D3C9 mov edi, 0x01
    c.edi = c.edi;  // 0069D3CE mov edi, edi
loc_0069D3D0:
    c.ebx = c.edi - 0x1u;  // 0069D3D0 lea ebx, [edi-0x01]
    if (c.ebx < c.ecx) {  // 0069D3D5 jnb 0x0069D3E0
        c.edx = R32(c.esp + 0x48u);  // 0069D3D7 mov edx, [esp+0x48]
        c.eax = c.edx + c.ebp * 1;  // 0069D3DB lea eax, [edx+ebp*1]
        goto loc_0069D3F5;  // 0069D3DE jmp 0x0069D3F5
    }
    c.eax = c.edi + 0x3u;  // 0069D3E0 lea eax, [edi+0x03]
    Push(c, c.eax);  // 0069D3E3 push eax
    Push(c, c.edi);  // 0069D3E4 push edi
    c.ecx = c.esp + 0x50u;  // 0069D3E5 lea ecx, [esp+0x50]
    CallAt(c, 0x00015A90, 0x0069D3EE);  // 0069D3E9 call 0x00015A90
    c.ecx = R32(c.esp + 0x48u);  // 0069D3EE mov ecx, [esp+0x48]
    c.eax = c.ecx + c.ebp * 1;  // 0069D3F2 lea eax, [ecx+ebp*1]
loc_0069D3F5:
    c.eax = R32(c.eax);  // 0069D3F5 mov eax, [eax]
    Push(c, 0x0u);  // 0069D3F7 push 0x00
    Push(c, c.eax);  // 0069D3F9 push eax
    CallAt(c, R32(0x922520u), 0x0069D400);  // 0069D3FA call [0x00922520]
    c.esi = c.eax;  // 0069D400 mov esi, eax
    Push(c, c.esi);  // 0069D402 push esi
    W32(c.esp + 0x34u, c.esi);  // 0069D403 mov [esp+0x34], esi
    CallAt(c, R32(0x922214u), 0x0069D40D);  // 0069D407 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0069D40D add esp, 0x0C
    if (c.eax == 0) goto loc_0069D5C1;  // 0069D412 jz 0x0069D5C1
    Push(c, 0x7F6000u);  // 0069D418 push 0x7F6000
    Push(c, c.ecx);  // 0069D41D push ecx
    c.eax = c.esp;  // 0069D41E mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0069D420 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0069D424 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069D42B);  // 0069D426 call 0x0011E750
    Push(c, 0x816A84u);  // 0069D42B push 0x816A84
    CallAt(c, 0x005B45B0, 0x0069D435);  // 0069D430 call 0x005B45B0
    c.ecx = R32(0x921F94u);  // 0069D435 mov ecx, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 0069D43B add esp, 0x0C
    c.edx = c.esp + 0x28u;  // 0069D43E lea edx, [esp+0x28]
    Push(c, c.edx);  // 0069D442 push edx
    c.ecx = c.ecx + 0xA3Cu;  // 0069D443 add ecx, 0xA3C
    CallAt(c, 0x00015B50, 0x0069D44E);  // 0069D449 call 0x00015B50
    c.eax = R32(0x922EC0u);  // 0069D44E mov eax, [0x00922EC0]
    c.esi = R32(0x921F94u);  // 0069D453 mov esi, [0x00921F94]
    LoadSS(c, 0, R32(0x922EACu));  // 0069D459 movss xmm0, dword ptr [0x00922EAC]
    c.esi = c.esi + 0xA3Cu;  // 0069D461 add esi, 0xA3C
    W32(c.esp + 0x1Cu, c.eax);  // 0069D467 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.eax);  // 0069D46B mov [esp+0x20], eax
    W32(c.esp + 0x28u, c.eax);  // 0069D46F mov [esp+0x28], eax
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0069D476 movss [esp+0x24], xmm0
    if (ua >= ub) {  // 0069D47C jb 0x0069D48A
        c.eax = c.edi + 0x3u;  // 0069D47E lea eax, [edi+0x03]
        Push(c, c.eax);  // 0069D481 push eax
        Push(c, c.edi);  // 0069D482 push edi
        c.ecx = c.esi;  // 0069D483 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0069D48A);  // 0069D485 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0069D48A mov esi, [esi]
    c.esi = c.esi + c.ebp;  // 0069D48C add esi, ebp
    c.esi = R32(c.esi);  // 0069D48E mov esi, [esi]
    Push(c, 0x1Cu);  // 0069D490 push 0x1C
    CallAt(c, R32(0x922928u), 0x0069D498);  // 0069D492 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0069D498 add esp, 0x04
    if (c.eax != 0) {  // 0069D49D jz 0x0069D4CD
        c.ecx = R32(c.esp + 0x28u);  // 0069D49F mov ecx, [esp+0x28]
        c.edx = R32(c.esp + 0x24u);  // 0069D4A3 mov edx, [esp+0x24]
        W32(c.eax, 0x7F49F8u);  // 0069D4A7 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0069D4AD mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 0069D4B4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0069D4B7 mov [eax+0x0C], ecx
        c.ecx = R32(c.esp + 0x20u);  // 0069D4BA mov ecx, [esp+0x20]
        W32(c.eax + 0x10u, c.edx);  // 0069D4BE mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0069D4C1 mov edx, [esp+0x1C]
        W32(c.eax + 0x14u, c.ecx);  // 0069D4C5 mov [eax+0x14], ecx
        W32(c.eax + 0x18u, c.edx);  // 0069D4C8 mov [eax+0x18], edx
        goto loc_0069D4CF;  // 0069D4CB jmp 0x0069D4CF
    }
    c.eax = 0u;  // 0069D4CD xor eax, eax
loc_0069D4CF:
    Push(c, 0x0u);  // 0069D4CF push 0x00
    Push(c, c.eax);  // 0069D4D1 push eax
    Push(c, c.esi);  // 0069D4D2 push esi
    Push(c, 0x0u);  // 0069D4D3 push 0x00
    Push(c, 0x0u);  // 0069D4D5 push 0x00
    Push(c, 0x0u);  // 0069D4D7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0069D4DF);  // 0069D4D9 call [0x0092216C]
    c.esi = R32(0x921F94u);  // 0069D4DF mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA44u);  // 0069D4E5 mov eax, [esi+0xA44]
    c.esi = c.esi + 0xA3Cu;  // 0069D4EB add esi, 0xA3C
    c.esp = c.esp + 0x18u;  // 0069D4F1 add esp, 0x18
    if (c.ebx >= c.eax) {  // 0069D4F6 jb 0x0069D504
        c.eax = c.edi + 0x3u;  // 0069D4F8 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0069D4FB push eax
        Push(c, c.edi);  // 0069D4FC push edi
        c.ecx = c.esi;  // 0069D4FD mov ecx, esi
        CallAt(c, 0x00015A90, 0x0069D504);  // 0069D4FF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0069D504 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 0069D506 add eax, ebp
    c.eax = R32(c.eax);  // 0069D508 mov eax, [eax]
    Push(c, 0x0u);  // 0069D50A push 0x00
    Push(c, c.eax);  // 0069D50C push eax
    CallAt(c, R32(0x92255Cu), 0x0069D513);  // 0069D50D call [0x0092255C]
    c.esi = R32(0x921F94u);  // 0069D513 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA44u);  // 0069D519 mov eax, [esi+0xA44]
    c.esi = c.esi + 0xA3Cu;  // 0069D51F add esi, 0xA3C
    c.esp = c.esp + 0x8u;  // 0069D525 add esp, 0x08
    if (c.ebx >= c.eax) {  // 0069D52A jb 0x0069D538
        c.ecx = c.edi + 0x3u;  // 0069D52C lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 0069D52F push ecx
        Push(c, c.edi);  // 0069D530 push edi
        c.ecx = c.esi;  // 0069D531 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0069D538);  // 0069D533 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0069D538 mov eax, [esi]
    c.edx = R32(0x921F94u);  // 0069D53A mov edx, [0x00921F94]
    c.ecx = R32(c.edx + 0x7F8u);  // 0069D540 mov ecx, [edx+0x7F8]
    c.eax = c.eax + c.ebp;  // 0069D546 add eax, ebp
    c.eax = R32(c.eax);  // 0069D548 mov eax, [eax]
    Push(c, c.ecx);  // 0069D54A push ecx
    Push(c, c.eax);  // 0069D54B push eax
    CallAt(c, R32(0x92268Cu), 0x0069D552);  // 0069D54C call [0x0092268C]
    c.esi = R32(0x921F94u);  // 0069D552 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA44u);  // 0069D558 mov eax, [esi+0xA44]
    c.esi = c.esi + 0xA3Cu;  // 0069D55E add esi, 0xA3C
    c.esp = c.esp + 0x8u;  // 0069D564 add esp, 0x08
    if (c.ebx >= c.eax) {  // 0069D569 jb 0x0069D577
        c.eax = c.edi + 0x3u;  // 0069D56B lea eax, [edi+0x03]
        Push(c, c.eax);  // 0069D56E push eax
        Push(c, c.edi);  // 0069D56F push edi
        c.ecx = c.esi;  // 0069D570 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0069D577);  // 0069D572 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0069D577 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 0069D579 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0069D57C add eax, ebp
    Push(c, 0x0u);  // 0069D57E push 0x00
    Push(c, c.ecx);  // 0069D580 push ecx
    CallAt(c, R32(0x922D24u), 0x0069D587);  // 0069D581 call [0x00922D24]
    c.esi = R32(0x921F94u);  // 0069D587 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA44u);  // 0069D58D mov eax, [esi+0xA44]
    c.esi = c.esi + 0xA3Cu;  // 0069D593 add esi, 0xA3C
    c.esp = c.esp + 0x8u;  // 0069D599 add esp, 0x08
    if (c.ebx >= c.eax) {  // 0069D59E jb 0x0069D5AC
        c.edx = c.edi + 0x3u;  // 0069D5A0 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0069D5A3 push edx
        Push(c, c.edi);  // 0069D5A4 push edi
        c.ecx = c.esi;  // 0069D5A5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0069D5AC);  // 0069D5A7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0069D5AC mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 0069D5AE add eax, ebp
    c.eax = R32(c.eax);  // 0069D5B0 mov eax, [eax]
    Push(c, 0x49800000u);  // 0069D5B2 push 0x49800000
    Push(c, c.eax);  // 0069D5B7 push eax
    CallAt(c, R32(0x922C8Cu), 0x0069D5BE);  // 0069D5B8 call [0x00922C8C]
    c.esp = c.esp + 0x8u;  // 0069D5BE add esp, 0x08
loc_0069D5C1:
    c.ecx = R32(c.esp + 0x50u);  // 0069D5C1 mov ecx, [esp+0x50]
    c.edi = c.edi + 1u;  // 0069D5C5 inc edi
    c.eax = 0u;  // 0069D5C6 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0069D5C8 add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 0069D5CB lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0069D5D0 setl al
    if (c.eax != 0) goto loc_0069D3D0;  // 0069D5D5 jnz 0x0069D3D0
    c.edi = 0u;  // 0069D5DB xor edi, edi
loc_0069D5DD:
    W32(c.esp + 0x3Cu, c.edi);  // 0069D5DD mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 0069D5E1 mov [esp+0x40], edi
    W32(c.esp + 0x44u, c.edi);  // 0069D5E5 mov [esp+0x44], edi
    Push(c, 0x832084u);  // 0069D5E9 push 0x832084
    c.ecx = c.esp + 0x18u;  // 0069D5EE lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 0069D5F2 mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011EB50, 0x0069D5FC);  // 0069D5F7 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0069D5FC lea eax, [esp+0x14]
    Push(c, c.eax);  // 0069D600 push eax
    c.ecx = c.esp + 0x40u;  // 0069D601 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0069D605 push ecx
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 0069D606 mov byte ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9223D0u), 0x0069D611);  // 0069D60B call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0069D611 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0069D614 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0069D618 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011D640, 0x0069D622);  // 0069D61D call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 0069D622 mov ecx, [esp+0x44]
    c.eax = 0u;  // 0069D626 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0069D62A setnle al
    if (c.eax == c.edi) goto loc_0069D9EC;  // 0069D62F jz 0x0069D9EC
    c.esi = 0x1u;  // 0069D635 mov esi, 0x01
    c.ebx = c.ebx;  // 0069D63A lea ebx, [ebx]
loc_0069D640:
    c.ebp = c.esi - 0x1u;  // 0069D640 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0069D645 jnb 0x0069D650
        c.edx = R32(c.esp + 0x3Cu);  // 0069D647 mov edx, [esp+0x3C]
        c.ecx = c.edi + c.edx * 1;  // 0069D64B lea ecx, [edi+edx*1]
        goto loc_0069D664;  // 0069D64E jmp 0x0069D664
    }
    c.eax = c.esi + 0x3u;  // 0069D650 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0069D653 push eax
    Push(c, c.esi);  // 0069D654 push esi
    c.ecx = c.esp + 0x44u;  // 0069D655 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x0069D65E);  // 0069D659 call 0x00015A90
    c.ecx = R32(c.esp + 0x3Cu);  // 0069D65E mov ecx, [esp+0x3C]
    c.ecx = c.ecx + c.edi;  // 0069D662 add ecx, edi
loc_0069D664:
    c.edx = c.esp + 0x2Cu;  // 0069D664 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0069D668 push edx
    CallAt(c, 0x0011A0D0, 0x0069D66E);  // 0069D669 call 0x0011A0D0
    Push(c, 0x816A7Cu);  // 0069D66E push 0x816A7C
    Push(c, c.eax);  // 0069D673 push eax
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 0069D674 mov byte ptr [esp+0x64], 0x06
    CallAt(c, 0x0011D7C0, 0x0069D67E);  // 0069D679 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0069D67E add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0069D681 lea ecx, [esp+0x2C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0069D685 mov bl, al
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0069D687 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011D640, 0x0069D691);  // 0069D68C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0069D76E;  // 0069D693 jz 0x0069D76E
    Push(c, 0x816A70u);  // 0069D699 push 0x816A70
    c.ecx = c.esp + 0x18u;  // 0069D69E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0069D6A7);  // 0069D6A2 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x44u);
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 0069D6AB mov byte ptr [esp+0x5C], 0x07
    if (ua < ub) {  // 0069D6B0 jnb 0x0069D6BB
        c.eax = R32(c.esp + 0x3Cu);  // 0069D6B2 mov eax, [esp+0x3C]
        c.ebx = c.edi + c.eax * 1;  // 0069D6B6 lea ebx, [edi+eax*1]
        goto loc_0069D6D0;  // 0069D6B9 jmp 0x0069D6D0
    }
    c.ecx = c.esi + 0x3u;  // 0069D6BB lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0069D6BE push ecx
    Push(c, c.esi);  // 0069D6BF push esi
    c.ecx = c.esp + 0x44u;  // 0069D6C0 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x0069D6C9);  // 0069D6C4 call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 0069D6C9 mov edx, [esp+0x3C]
    c.ebx = c.edi + c.edx * 1;  // 0069D6CD lea ebx, [edi+edx*1]
loc_0069D6D0:
    Push(c, c.ecx);  // 0069D6D0 push ecx
    c.eax = c.esp + 0x18u;  // 0069D6D1 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0069D6D5 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0069D6D7 mov [esp+0x3C], esp
    Push(c, c.eax);  // 0069D6DB push eax
    CallAt(c, 0x0011D5E0, 0x0069D6E1);  // 0069D6DC call 0x0011D5E0
    c.ecx = R32(c.ebx);  // 0069D6E1 mov ecx, [ebx]
    Push(c, c.ecx);  // 0069D6E3 push ecx
    CallAt(c, R32(0x922D2Cu), 0x0069D6EA);  // 0069D6E4 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 0069D6EA add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0069D6ED lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0069D6F1 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011D640, 0x0069D6FB);  // 0069D6F6 call 0x0011D640
    if (c.ebp < R32(c.esp + 0x44u)) {  // 0069D6FF jnb 0x0069D70A
        c.edx = R32(c.esp + 0x3Cu);  // 0069D701 mov edx, [esp+0x3C]
        c.eax = c.edi + c.edx * 1;  // 0069D705 lea eax, [edi+edx*1]
        goto loc_0069D71F;  // 0069D708 jmp 0x0069D71F
    }
    c.eax = c.esi + 0x3u;  // 0069D70A lea eax, [esi+0x03]
    Push(c, c.eax);  // 0069D70D push eax
    Push(c, c.esi);  // 0069D70E push esi
    c.ecx = c.esp + 0x44u;  // 0069D70F lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x0069D718);  // 0069D713 call 0x00015A90
    c.ecx = R32(c.esp + 0x3Cu);  // 0069D718 mov ecx, [esp+0x3C]
    c.eax = c.edi + c.ecx * 1;  // 0069D71C lea eax, [edi+ecx*1]
loc_0069D71F:
    c.edx = R32(c.eax);  // 0069D71F mov edx, [eax]
    c.eax = R32(0x921F94u);  // 0069D721 mov eax, [0x00921F94]
    Push(c, 0x816A7Cu);  // 0069D726 push 0x816A7C
    c.ecx = c.esp + 0x14u;  // 0069D72B lea ecx, [esp+0x14]
    W32(c.eax + 0x968u, c.edx);  // 0069D72F mov [eax+0x968], edx
    CallAt(c, 0x0011EB50, 0x0069D73A);  // 0069D735 call 0x0011EB50
    c.ebx = R32(0x921F94u);  // 0069D73A mov ebx, [0x00921F94]
    Push(c, c.ecx);  // 0069D740 push ecx
    c.edx = c.esp + 0x14u;  // 0069D741 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0069D745 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0069D747 mov [esp+0x3C], esp
    Push(c, c.edx);  // 0069D74B push edx
    W8(c.esp + 0x64u, uint8_t(0x8u));  // 0069D74C mov byte ptr [esp+0x64], 0x08
    c.ebx = c.ebx + 0x968u;  // 0069D751 add ebx, 0x968
    CallAt(c, 0x0011D5E0, 0x0069D75C);  // 0069D757 call 0x0011D5E0
    c.eax = R32(c.ebx);  // 0069D75C mov eax, [ebx]
    Push(c, c.eax);  // 0069D75E push eax
    CallAt(c, R32(0x922C44u), 0x0069D765);  // 0069D75F call [0x00922C44]
    c.ecx = c.esp + 0x18u;  // 0069D765 lea ecx, [esp+0x18]
    goto loc_0069D9C3;  // 0069D769 jmp 0x0069D9C3
loc_0069D76E:
    if (c.ebp < R32(c.esp + 0x44u)) {  // 0069D772 jnb 0x0069D77C
        c.ecx = R32(c.esp + 0x3Cu);  // 0069D774 mov ecx, [esp+0x3C]
        c.ecx = c.ecx + c.edi;  // 0069D778 add ecx, edi
        goto loc_0069D791;  // 0069D77A jmp 0x0069D791
    }
    c.edx = c.esi + 0x3u;  // 0069D77C lea edx, [esi+0x03]
    Push(c, c.edx);  // 0069D77F push edx
    Push(c, c.esi);  // 0069D780 push esi
    c.ecx = c.esp + 0x44u;  // 0069D781 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x0069D78A);  // 0069D785 call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 0069D78A mov eax, [esp+0x3C]
    c.ecx = c.edi + c.eax * 1;  // 0069D78E lea ecx, [edi+eax*1]
loc_0069D791:
    c.edx = c.esp + 0x30u;  // 0069D791 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0069D795 push edx
    CallAt(c, 0x0011A0D0, 0x0069D79B);  // 0069D796 call 0x0011A0D0
    Push(c, 0x7F96D8u);  // 0069D79B push 0x7F96D8
    Push(c, c.eax);  // 0069D7A0 push eax
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 0069D7A1 mov byte ptr [esp+0x64], 0x09
    CallAt(c, 0x0011D7C0, 0x0069D7AB);  // 0069D7A6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0069D7AB add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 0069D7AE lea ecx, [esp+0x30]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0069D7B2 mov bl, al
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0069D7B4 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011D640, 0x0069D7BE);  // 0069D7B9 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0069D89B;  // 0069D7C0 jz 0x0069D89B
    Push(c, 0x7F9680u);  // 0069D7C6 push 0x7F9680
    c.ecx = c.esp + 0x20u;  // 0069D7CB lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0069D7D4);  // 0069D7CF call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x44u);
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 0069D7D8 mov byte ptr [esp+0x5C], 0x0A
    if (ua < ub) {  // 0069D7DD jnb 0x0069D7E8
        c.eax = R32(c.esp + 0x3Cu);  // 0069D7DF mov eax, [esp+0x3C]
        c.ebx = c.edi + c.eax * 1;  // 0069D7E3 lea ebx, [edi+eax*1]
        goto loc_0069D7FD;  // 0069D7E6 jmp 0x0069D7FD
    }
    c.ecx = c.esi + 0x3u;  // 0069D7E8 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0069D7EB push ecx
    Push(c, c.esi);  // 0069D7EC push esi
    c.ecx = c.esp + 0x44u;  // 0069D7ED lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x0069D7F6);  // 0069D7F1 call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 0069D7F6 mov edx, [esp+0x3C]
    c.ebx = c.edi + c.edx * 1;  // 0069D7FA lea ebx, [edi+edx*1]
loc_0069D7FD:
    Push(c, c.ecx);  // 0069D7FD push ecx
    c.eax = c.esp + 0x20u;  // 0069D7FE lea eax, [esp+0x20]
    c.ecx = c.esp;  // 0069D802 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0069D804 mov [esp+0x3C], esp
    Push(c, c.eax);  // 0069D808 push eax
    CallAt(c, 0x0011D5E0, 0x0069D80E);  // 0069D809 call 0x0011D5E0
    c.ecx = R32(c.ebx);  // 0069D80E mov ecx, [ebx]
    Push(c, c.ecx);  // 0069D810 push ecx
    CallAt(c, R32(0x922D2Cu), 0x0069D817);  // 0069D811 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 0069D817 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0069D81A lea ecx, [esp+0x1C]
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0069D81E mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011D640, 0x0069D828);  // 0069D823 call 0x0011D640
    if (c.ebp < R32(c.esp + 0x44u)) {  // 0069D82C jnb 0x0069D837
        c.edx = R32(c.esp + 0x3Cu);  // 0069D82E mov edx, [esp+0x3C]
        c.eax = c.edi + c.edx * 1;  // 0069D832 lea eax, [edi+edx*1]
        goto loc_0069D84C;  // 0069D835 jmp 0x0069D84C
    }
    c.eax = c.esi + 0x3u;  // 0069D837 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0069D83A push eax
    Push(c, c.esi);  // 0069D83B push esi
    c.ecx = c.esp + 0x44u;  // 0069D83C lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x0069D845);  // 0069D840 call 0x00015A90
    c.ecx = R32(c.esp + 0x3Cu);  // 0069D845 mov ecx, [esp+0x3C]
    c.eax = c.edi + c.ecx * 1;  // 0069D849 lea eax, [edi+ecx*1]
loc_0069D84C:
    c.edx = R32(c.eax);  // 0069D84C mov edx, [eax]
    c.eax = R32(0x921F94u);  // 0069D84E mov eax, [0x00921F94]
    Push(c, 0x7F96D8u);  // 0069D853 push 0x7F96D8
    c.ecx = c.esp + 0x24u;  // 0069D858 lea ecx, [esp+0x24]
    W32(c.eax + 0x8A0u, c.edx);  // 0069D85C mov [eax+0x8A0], edx
    CallAt(c, 0x0011EB50, 0x0069D867);  // 0069D862 call 0x0011EB50
    c.ebx = R32(0x921F94u);  // 0069D867 mov ebx, [0x00921F94]
    Push(c, c.ecx);  // 0069D86D push ecx
    c.edx = c.esp + 0x24u;  // 0069D86E lea edx, [esp+0x24]
    c.ecx = c.esp;  // 0069D872 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0069D874 mov [esp+0x3C], esp
    Push(c, c.edx);  // 0069D878 push edx
    W8(c.esp + 0x64u, uint8_t(0xBu));  // 0069D879 mov byte ptr [esp+0x64], 0x0B
    c.ebx = c.ebx + 0x8A0u;  // 0069D87E add ebx, 0x8A0
    CallAt(c, 0x0011D5E0, 0x0069D889);  // 0069D884 call 0x0011D5E0
    c.eax = R32(c.ebx);  // 0069D889 mov eax, [ebx]
    Push(c, c.eax);  // 0069D88B push eax
    CallAt(c, R32(0x922C44u), 0x0069D892);  // 0069D88C call [0x00922C44]
    c.ecx = c.esp + 0x28u;  // 0069D892 lea ecx, [esp+0x28]
    goto loc_0069D9C3;  // 0069D896 jmp 0x0069D9C3
loc_0069D89B:
    if (c.ebp < R32(c.esp + 0x44u)) {  // 0069D89F jnb 0x0069D8A9
        c.ecx = R32(c.esp + 0x3Cu);  // 0069D8A1 mov ecx, [esp+0x3C]
        c.ecx = c.ecx + c.edi;  // 0069D8A5 add ecx, edi
        goto loc_0069D8BE;  // 0069D8A7 jmp 0x0069D8BE
    }
    c.edx = c.esi + 0x3u;  // 0069D8A9 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0069D8AC push edx
    Push(c, c.esi);  // 0069D8AD push esi
    c.ecx = c.esp + 0x44u;  // 0069D8AE lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x0069D8B7);  // 0069D8B2 call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 0069D8B7 mov eax, [esp+0x3C]
    c.ecx = c.edi + c.eax * 1;  // 0069D8BB lea ecx, [edi+eax*1]
loc_0069D8BE:
    c.edx = c.esp + 0x34u;  // 0069D8BE lea edx, [esp+0x34]
    Push(c, c.edx);  // 0069D8C2 push edx
    CallAt(c, 0x0011A0D0, 0x0069D8C8);  // 0069D8C3 call 0x0011A0D0
    Push(c, 0x7F602Cu);  // 0069D8C8 push 0x7F602C
    Push(c, c.eax);  // 0069D8CD push eax
    W8(c.esp + 0x64u, uint8_t(0xCu));  // 0069D8CE mov byte ptr [esp+0x64], 0x0C
    CallAt(c, 0x0011D7C0, 0x0069D8D8);  // 0069D8D3 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0069D8D8 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 0069D8DB lea ecx, [esp+0x34]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0069D8DF mov bl, al
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0069D8E1 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011D640, 0x0069D8EB);  // 0069D8E6 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0069D9D0;  // 0069D8ED jz 0x0069D9D0
    Push(c, 0x7F5FC8u);  // 0069D8F3 push 0x7F5FC8
    c.ecx = c.esp + 0x28u;  // 0069D8F8 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0069D901);  // 0069D8FC call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x44u);
    W8(c.esp + 0x5Cu, uint8_t(0xDu));  // 0069D905 mov byte ptr [esp+0x5C], 0x0D
    if (ua < ub) {  // 0069D90A jnb 0x0069D915
        c.eax = R32(c.esp + 0x3Cu);  // 0069D90C mov eax, [esp+0x3C]
        c.ebx = c.edi + c.eax * 1;  // 0069D910 lea ebx, [edi+eax*1]
        goto loc_0069D92A;  // 0069D913 jmp 0x0069D92A
    }
    c.ecx = c.esi + 0x3u;  // 0069D915 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0069D918 push ecx
    Push(c, c.esi);  // 0069D919 push esi
    c.ecx = c.esp + 0x44u;  // 0069D91A lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x0069D923);  // 0069D91E call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 0069D923 mov edx, [esp+0x3C]
    c.ebx = c.edi + c.edx * 1;  // 0069D927 lea ebx, [edi+edx*1]
loc_0069D92A:
    Push(c, c.ecx);  // 0069D92A push ecx
    c.eax = c.esp + 0x28u;  // 0069D92B lea eax, [esp+0x28]
    c.ecx = c.esp;  // 0069D92F mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0069D931 mov [esp+0x3C], esp
    Push(c, c.eax);  // 0069D935 push eax
    CallAt(c, 0x0011D5E0, 0x0069D93B);  // 0069D936 call 0x0011D5E0
    c.ecx = R32(c.ebx);  // 0069D93B mov ecx, [ebx]
    Push(c, c.ecx);  // 0069D93D push ecx
    CallAt(c, R32(0x922D2Cu), 0x0069D944);  // 0069D93E call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 0069D944 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0069D947 lea ecx, [esp+0x24]
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0069D94B mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011D640, 0x0069D955);  // 0069D950 call 0x0011D640
    if (c.ebp < R32(c.esp + 0x44u)) {  // 0069D959 jnb 0x0069D964
        c.edx = R32(c.esp + 0x3Cu);  // 0069D95B mov edx, [esp+0x3C]
        c.eax = c.edi + c.edx * 1;  // 0069D95F lea eax, [edi+edx*1]
        goto loc_0069D979;  // 0069D962 jmp 0x0069D979
    }
    c.eax = c.esi + 0x3u;  // 0069D964 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0069D967 push eax
    Push(c, c.esi);  // 0069D968 push esi
    c.ecx = c.esp + 0x44u;  // 0069D969 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x0069D972);  // 0069D96D call 0x00015A90
    c.ecx = R32(c.esp + 0x3Cu);  // 0069D972 mov ecx, [esp+0x3C]
    c.eax = c.edi + c.ecx * 1;  // 0069D976 lea eax, [edi+ecx*1]
loc_0069D979:
    c.edx = R32(c.eax);  // 0069D979 mov edx, [eax]
    c.eax = R32(0x921F94u);  // 0069D97B mov eax, [0x00921F94]
    Push(c, 0x7F602Cu);  // 0069D980 push 0x7F602C
    c.ecx = c.esp + 0x2Cu;  // 0069D985 lea ecx, [esp+0x2C]
    W32(c.eax + 0x854u, c.edx);  // 0069D989 mov [eax+0x854], edx
    CallAt(c, 0x0011EB50, 0x0069D994);  // 0069D98F call 0x0011EB50
    c.ebx = R32(0x921F94u);  // 0069D994 mov ebx, [0x00921F94]
    Push(c, c.ecx);  // 0069D99A push ecx
    c.edx = c.esp + 0x2Cu;  // 0069D99B lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 0069D99F mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0069D9A1 mov [esp+0x3C], esp
    Push(c, c.edx);  // 0069D9A5 push edx
    W8(c.esp + 0x64u, uint8_t(0xEu));  // 0069D9A6 mov byte ptr [esp+0x64], 0x0E
    c.ebx = c.ebx + 0x854u;  // 0069D9AB add ebx, 0x854
    CallAt(c, 0x0011D5E0, 0x0069D9B6);  // 0069D9B1 call 0x0011D5E0
    c.eax = R32(c.ebx);  // 0069D9B6 mov eax, [ebx]
    Push(c, c.eax);  // 0069D9B8 push eax
    CallAt(c, R32(0x922C44u), 0x0069D9BF);  // 0069D9B9 call [0x00922C44]
    c.ecx = c.esp + 0x30u;  // 0069D9BF lea ecx, [esp+0x30]
loc_0069D9C3:
    c.esp = c.esp + 0x8u;  // 0069D9C3 add esp, 0x08
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0069D9C6 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011D640, 0x0069D9D0);  // 0069D9CB call 0x0011D640
loc_0069D9D0:
    c.ecx = R32(c.esp + 0x44u);  // 0069D9D0 mov ecx, [esp+0x44]
    c.esi = c.esi + 1u;  // 0069D9D4 inc esi
    c.eax = 0u;  // 0069D9D5 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0069D9D7 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0069D9DA lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0069D9DF setl al
    if (c.eax != 0) goto loc_0069D640;  // 0069D9E4 jnz 0x0069D640
    c.edi = 0u;  // 0069D9EA xor edi, edi
loc_0069D9EC:
    c.eax = R32(0x921F94u);  // 0069D9EC mov eax, [0x00921F94]
    if (int32_t(R32(c.eax + 0x844u)) > int32_t(0x1u)) goto loc_0069DB39;  // 0069D9F8 jnle 0x0069DB39
    Push(c, 0x7F6024u);  // 0069D9FE push 0x7F6024
    c.ecx = c.esp + 0x2Cu;  // 0069DA03 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0069DA0C);  // 0069DA07 call 0x0011EB50
    Push(c, c.edi);  // 0069DA0C push edi
    Push(c, c.edi);  // 0069DA0D push edi
    Push(c, c.edi);  // 0069DA0E push edi
    c.ecx = c.esp + 0x34u;  // 0069DA0F lea ecx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 0069DA13 push 0xD786B4C
    Push(c, c.ecx);  // 0069DA18 push ecx
    W8(c.esp + 0x70u, uint8_t(0xFu));  // 0069DA19 mov byte ptr [esp+0x70], 0x0F
    CallAt(c, R32(0x9221C4u), 0x0069DA24);  // 0069DA1E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069DA24 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0069DA27 lea ecx, [esp+0x28]
    c.esi = c.eax;  // 0069DA2B mov esi, eax
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0069DA2D mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011D640, 0x0069DA37);  // 0069DA32 call 0x0011D640
    Push(c, 0x7F5FBCu);  // 0069DA37 push 0x7F5FBC
    c.ecx = c.esp + 0x2Cu;  // 0069DA3C lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0069DA45);  // 0069DA40 call 0x0011EB50
    Push(c, c.ecx);  // 0069DA45 push ecx
    c.edx = c.esp + 0x2Cu;  // 0069DA46 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 0069DA4A mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0069DA4C mov [esp+0x3C], esp
    Push(c, c.edx);  // 0069DA50 push edx
    W8(c.esp + 0x64u, uint8_t(0x10u));  // 0069DA51 mov byte ptr [esp+0x64], 0x10
    CallAt(c, 0x0011D5E0, 0x0069DA5B);  // 0069DA56 call 0x0011D5E0
    Push(c, c.esi);  // 0069DA5B push esi
    CallAt(c, R32(0x922D2Cu), 0x0069DA62);  // 0069DA5C call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 0069DA62 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0069DA65 lea ecx, [esp+0x28]
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0069DA69 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011D640, 0x0069DA73);  // 0069DA6E call 0x0011D640
    c.eax = R32(0x921F94u);  // 0069DA73 mov eax, [0x00921F94]
    Push(c, 0x7F6024u);  // 0069DA78 push 0x7F6024
    c.ecx = c.esp + 0x2Cu;  // 0069DA7D lea ecx, [esp+0x2C]
    W32(c.eax + 0x840u, c.esi);  // 0069DA81 mov [eax+0x840], esi
    CallAt(c, 0x0011EB50, 0x0069DA8C);  // 0069DA87 call 0x0011EB50
    c.esi = R32(0x921F94u);  // 0069DA8C mov esi, [0x00921F94]
    Push(c, c.ecx);  // 0069DA92 push ecx
    c.edx = c.esp + 0x2Cu;  // 0069DA93 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 0069DA97 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0069DA99 mov [esp+0x3C], esp
    Push(c, c.edx);  // 0069DA9D push edx
    W8(c.esp + 0x64u, uint8_t(0x11u));  // 0069DA9E mov byte ptr [esp+0x64], 0x11
    c.esi = c.esi + 0x840u;  // 0069DAA3 add esi, 0x840
    CallAt(c, 0x0011D5E0, 0x0069DAAE);  // 0069DAA9 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0069DAAE mov eax, [esi]
    Push(c, c.eax);  // 0069DAB0 push eax
    CallAt(c, R32(0x922C44u), 0x0069DAB7);  // 0069DAB1 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0069DAB7 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0069DABA lea ecx, [esp+0x28]
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0069DABE mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011D640, 0x0069DAC8);  // 0069DAC3 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 0069DAC8 mov ecx, [0x00921F94]
    c.esi = R32(c.ecx + 0x840u);  // 0069DACE mov esi, [ecx+0x840]
    Push(c, 0xCu);  // 0069DAD4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0069DADC);  // 0069DAD6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0069DADC add esp, 0x04
    if (c.eax != 0) {  // 0069DAE1 jz 0x0069DAF5
        W32(c.eax, 0x7F5BA0u);  // 0069DAE3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 0069DAE9 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 0069DAF0 mov [eax+0x08], esi
        goto loc_0069DAF7;  // 0069DAF3 jmp 0x0069DAF7
    }
    c.eax = 0u;  // 0069DAF5 xor eax, eax
loc_0069DAF7:
    Push(c, 0x0u);  // 0069DAF7 push 0x00
    Push(c, c.eax);  // 0069DAF9 push eax
    Push(c, c.esi);  // 0069DAFA push esi
    Push(c, 0x0u);  // 0069DAFB push 0x00
    Push(c, 0x0u);  // 0069DAFD push 0x00
    Push(c, 0x0u);  // 0069DAFF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0069DB07);  // 0069DB01 call [0x0092216C]
    c.edx = R32(0x921F94u);  // 0069DB07 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x840u);  // 0069DB0D mov eax, [edx+0x840]
    Push(c, 0x0u);  // 0069DB13 push 0x00
    Push(c, c.eax);  // 0069DB15 push eax
    CallAt(c, R32(0x922D24u), 0x0069DB1C);  // 0069DB16 call [0x00922D24]
    c.ecx = R32(0x921F94u);  // 0069DB1C mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x840u);  // 0069DB22 mov edx, [ecx+0x840]
    Push(c, 0x49800000u);  // 0069DB28 push 0x49800000
    Push(c, c.edx);  // 0069DB2D push edx
    CallAt(c, R32(0x922C8Cu), 0x0069DB34);  // 0069DB2E call [0x00922C8C]
    c.esp = c.esp + 0x28u;  // 0069DB34 add esp, 0x28
    c.edi = 0u;  // 0069DB37 xor edi, edi
loc_0069DB39:
    c.eax = R32(c.esp + 0x3Cu);  // 0069DB39 mov eax, [esp+0x3C]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 0069DB3F mov byte ptr [esp+0x5C], 0x00
    if (ua != ub) {  // 0069DB44 jz 0x0069DB4F
        Push(c, c.eax);  // 0069DB46 push eax
        CallAt(c, 0x002F5E10, 0x0069DB4C);  // 0069DB47 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0069DB4C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x48u);  // 0069DB4F mov eax, [esp+0x48]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 0069DB55 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    if (ua != ub) {  // 0069DB5D jz 0x0069DB68
        Push(c, c.eax);  // 0069DB5F push eax
        CallAt(c, 0x002F5E10, 0x0069DB65);  // 0069DB60 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0069DB65 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x54u);  // 0069DB68 mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 0069DB6C pop edi
    c.esi = Pop(c);  // 0069DB6D pop esi
    c.ebp = Pop(c);  // 0069DB6E pop ebp
    W32(c.fs_base, c.ecx);  // 0069DB6F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069DB76 pop ebx
    c.esp = c.esp + 0x50u;  // 0069DB77 add esp, 0x50
    return Ret(c);  // 0069DB7A ret
}

// BroLvl_omaha_beach_SuckerTank_WaitOnObjectLoop_69EB50 (0069EB50): the texts targetname, sucker_tank_start, omaha_beach_zone06, ShermanTank, sucker_tank, v_sherman_bulldozer, engineer_start, trigger, Heads up..., OMA_E04LAA_HAW_HeadsupDoz, sucker_tank_die, reached_wait_node, bend_guy, PLAYER SHOULD BE SHELLSHOCKED!!!, Dammit! We can't send any more tanks..., OMA_E04LAC_HAW_DammitWeca; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, ScriptString_Copy, BroScr_TankInit_2, ScrWait_NotifyName, ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_GetArgStrings, DynArray_Resize, Mission_Call128430_Undef, Scr_Wait, Mission_StartThread13D650, Scr_Free; the script interface's 0x9221D0, 0x922494, 0x9222FC, 0x922B94, 0x92287C, 0x9221C4, 0x922880, 0x922928, 0x92216C, 0x92220C, 0x922888, 0x922210, 0x922B20, 0x92226C, 0x922890, 0x922570, 0x922B90, 0x922558, 0x9221A4, 0x9222C4; a loop; an SEH frame
void BroLvl_omaha_beach_SuckerTank_WaitOnObjectLoop_69EB50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0069EB50 push 0xFFFFFFFF
    Push(c, 0x35C53Cu);  // 0069EB52 push 0x35C53C
    c.eax = R32(c.fs_base);  // 0069EB57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069EB5D push eax
    W32(c.fs_base, c.esp);  // 0069EB5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 0069EB65 sub esp, 0x60
    Push(c, c.ebx);  // 0069EB68 push ebx
    Push(c, c.ebp);  // 0069EB69 push ebp
    Push(c, c.esi);  // 0069EB6A push esi
    Push(c, c.edi);  // 0069EB6B push edi
    Push(c, 0x82DDA8u);  // 0069EB6C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0069EB71 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0069EB7A);  // 0069EB75 call 0x0011EB50
    Push(c, 0x816C44u);  // 0069EB7A push 0x816C44
    c.ecx = c.esp + 0x14u;  // 0069EB7F lea ecx, [esp+0x14]
    W32(c.esp + 0x7Cu, 0x0u);  // 0069EB83 mov dword ptr [esp+0x7C], 0x00
    CallAt(c, 0x0011EB50, 0x0069EB90);  // 0069EB8B call 0x0011EB50
    Push(c, 0x0u);  // 0069EB90 push 0x00
    Push(c, 0x0u);  // 0069EB92 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0069EB94 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0069EB98 push eax
    c.ecx = c.esp + 0x1Cu;  // 0069EB99 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0069EB9D push ecx
    W8(c.esp + 0x88u, uint8_t(0x1u));  // 0069EB9E mov byte ptr [esp+0x88], 0x01
    CallAt(c, R32(0x9221D0u), 0x0069EBAC);  // 0069EBA6 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0069EBAC add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0069EBAF lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 0069EBB3 mov [esp+0x20], eax
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 0069EBB7 mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x0069EBC1);  // 0069EBBC call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0069EBC1 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 0069EBC4 lea ecx, [esp+0x14]
    W32(c.esp + 0x78u, c.ebp);  // 0069EBC8 mov [esp+0x78], ebp
    CallAt(c, 0x0011D640, 0x0069EBD1);  // 0069EBCC call 0x0011D640
    Push(c, 0x816AECu);  // 0069EBD1 push 0x816AEC
    c.ecx = c.esp + 0x18u;  // 0069EBD6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0069EBDF);  // 0069EBDA call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0069EBDF lea edx, [esp+0x14]
    Push(c, c.edx);  // 0069EBE3 push edx
    W32(c.esp + 0x7Cu, 0x2u);  // 0069EBE4 mov dword ptr [esp+0x7C], 0x02
    CallAt(c, R32(0x922494u), 0x0069EBF2);  // 0069EBEC call [0x00922494]
    c.ecx = R32(0x921F94u);  // 0069EBF2 mov ecx, [0x00921F94]
    W32(c.ecx + 0x8C0u, c.eax);  // 0069EBF8 mov [ecx+0x8C0], eax
    c.esp = c.esp + 0x4u;  // 0069EBFE add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0069EC01 lea ecx, [esp+0x14]
    W32(c.esp + 0x78u, c.ebp);  // 0069EC05 mov [esp+0x78], ebp
    CallAt(c, 0x0011D640, 0x0069EC0E);  // 0069EC09 call 0x0011D640
    c.edx = R32(0x921F94u);  // 0069EC0E mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8C0u);  // 0069EC14 mov eax, [edx+0x8C0]
    Push(c, c.eax);  // 0069EC1A push eax
    CallAt(c, 0x0011E780, 0x0069EC20);  // 0069EC1B call 0x0011E780
    c.esp = c.esp + 0x4u;  // 0069EC20 add esp, 0x04
    Push(c, 0x7F7930u);  // 0069EC23 push 0x7F7930
    c.ecx = c.esp + 0x1Cu;  // 0069EC28 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0069EC31);  // 0069EC2C call 0x0011EB50
    Push(c, 0x816C38u);  // 0069EC31 push 0x816C38
    c.ecx = c.esp + 0x14u;  // 0069EC36 lea ecx, [esp+0x14]
    W32(c.esp + 0x7Cu, 0x3u);  // 0069EC3A mov dword ptr [esp+0x7C], 0x03
    CallAt(c, 0x0011EB50, 0x0069EC47);  // 0069EC42 call 0x0011EB50
    Push(c, 0x816ACCu);  // 0069EC47 push 0x816ACC
    c.ecx = c.esp + 0x18u;  // 0069EC4C lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 0069EC50 mov byte ptr [esp+0x7C], 0x04
    CallAt(c, 0x0011EB50, 0x0069EC5A);  // 0069EC55 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0069EC5A xorps xmm0, xmm0
    c.ecx = R32(0x921F94u);  // 0069EC5D mov ecx, [0x00921F94]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0069EC63 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0069EC69 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0069EC6F movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0069EC75 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0069EC7B movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0069EC81 movss [esp+0x48], xmm0
    c.eax = R32(c.ecx + 0x8C0u);  // 0069EC87 mov eax, [ecx+0x8C0]
    Push(c, c.eax);  // 0069EC8D push eax
    c.edx = c.esp + 0x38u;  // 0069EC8E lea edx, [esp+0x38]
    Push(c, c.edx);  // 0069EC92 push edx
    c.eax = c.esp + 0x48u;  // 0069EC93 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0069EC97 push eax
    c.ecx = c.esp + 0x24u;  // 0069EC98 lea ecx, [esp+0x24]
    W8(c.esp + 0x84u, uint8_t(0x5u));  // 0069EC9C mov byte ptr [esp+0x84], 0x05
    Push(c, c.ecx);  // 0069ECA4 push ecx
    c.edx = c.esp + 0x20u;  // 0069ECA5 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0069ECA9 push edx
    c.eax = c.esp + 0x28u;  // 0069ECAA lea eax, [esp+0x28]
    Push(c, c.eax);  // 0069ECAE push eax
    CallAt(c, R32(0x9222FCu), 0x0069ECB5);  // 0069ECAF call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 0069ECB5 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0069ECB8 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0069ECBC mov esi, eax
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 0069ECBE mov byte ptr [esp+0x78], 0x04
    CallAt(c, 0x0011D640, 0x0069ECC8);  // 0069ECC3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0069ECC8 lea ecx, [esp+0x10]
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 0069ECCC mov byte ptr [esp+0x78], 0x03
    CallAt(c, 0x0011D640, 0x0069ECD6);  // 0069ECD1 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0069ECD6 lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, c.ebp);  // 0069ECDA mov [esp+0x78], ebp
    CallAt(c, 0x0011D640, 0x0069ECE3);  // 0069ECDE call 0x0011D640
    Push(c, 0x186A0u);  // 0069ECE3 push 0x186A0
    Push(c, c.esi);  // 0069ECE8 push esi
    CallAt(c, R32(0x922B94u), 0x0069ECEF);  // 0069ECE9 call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 0069ECEF add esp, 0x04
    c.ecx = c.esp;  // 0069ECF2 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0069ECF4 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 0069ECF8 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0069ED02);  // 0069ECFD call 0x0011D5E0
    Push(c, c.ecx);  // 0069ED02 push ecx
    c.eax = c.esp;  // 0069ED03 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0069ED05 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0069ED09 mov [eax], esi
    CallAt(c, 0x001673C0, 0x0069ED10);  // 0069ED0B call 0x001673C0
    c.ecx = c.esp + 0x28u;  // 0069ED10 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0069ED14 push ecx
    Push(c, c.esi);  // 0069ED15 push esi
    CallAt(c, R32(0x92287Cu), 0x0069ED1C);  // 0069ED16 call [0x0092287C]
    c.esp = c.esp + 0x10u;  // 0069ED1C add esp, 0x10
    Push(c, 0x816C28u);  // 0069ED1F push 0x816C28
    c.ecx = c.esp + 0x1Cu;  // 0069ED24 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0069ED2D);  // 0069ED28 call 0x0011EB50
    Push(c, 0x0u);  // 0069ED2D push 0x00
    Push(c, 0x0u);  // 0069ED2F push 0x00
    Push(c, 0x0u);  // 0069ED31 push 0x00
    c.edx = c.esp + 0x24u;  // 0069ED33 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0069ED37 push 0xD786B4C
    Push(c, c.edx);  // 0069ED3C push edx
    W32(c.esp + 0x8Cu, 0x6u);  // 0069ED3D mov dword ptr [esp+0x8C], 0x06
    CallAt(c, R32(0x9221C4u), 0x0069ED4E);  // 0069ED48 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069ED4E add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0069ED51 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 0069ED55 mov edi, eax
    W32(c.esp + 0x78u, c.ebp);  // 0069ED57 mov [esp+0x78], ebp
    CallAt(c, 0x0011D640, 0x0069ED60);  // 0069ED5B call 0x0011D640
    Push(c, 0x83AA58u);  // 0069ED60 push 0x83AA58
    Push(c, c.ecx);  // 0069ED65 push ecx
    c.eax = c.esp;  // 0069ED66 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0069ED68 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 0069ED6C mov [eax], edi
    CallAt(c, 0x0011E750, 0x0069ED73);  // 0069ED6E call 0x0011E750
    Push(c, c.esi);  // 0069ED73 push esi
    CallAt(c, R32(0x922880u), 0x0069ED7A);  // 0069ED74 call [0x00922880]
    LoadSS(c, 0, R32(0x83EB20u));  // 0069ED7A movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0069ED82 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 0069ED88 movss xmm0, dword ptr [0x0083EC24]
    Push(c, 0x14u);  // 0069ED90 push 0x14
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0069ED92 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922928u), 0x0069ED9E);  // 0069ED98 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0069ED9E add esp, 0x10
    if (c.eax != 0) {  // 0069EDA3 jz 0x0069EDC5
        c.ecx = R32(c.esp + 0x18u);  // 0069EDA5 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x14u);  // 0069EDA9 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A64u);  // 0069EDAD mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x13F550u);  // 0069EDB3 mov dword ptr [eax+0x04], 0x13F550
        W32(c.eax + 0x8u, c.esi);  // 0069EDBA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0069EDBD mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 0069EDC0 mov [eax+0x10], edx
        goto loc_0069EDC7;  // 0069EDC3 jmp 0x0069EDC7
    }
    c.eax = 0u;  // 0069EDC5 xor eax, eax
loc_0069EDC7:
    Push(c, 0x0u);  // 0069EDC7 push 0x00
    Push(c, c.eax);  // 0069EDC9 push eax
    Push(c, c.esi);  // 0069EDCA push esi
    Push(c, 0x0u);  // 0069EDCB push 0x00
    Push(c, 0x0u);  // 0069EDCD push 0x00
    Push(c, 0x0u);  // 0069EDCF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0069EDD7);  // 0069EDD1 call [0x0092216C]
    Push(c, 0x816C1Cu);  // 0069EDD7 push 0x816C1C
    CallAt(c, 0x005B45B0, 0x0069EDE1);  // 0069EDDC call 0x005B45B0
    c.esp = c.esp + 0x1Cu;  // 0069EDE1 add esp, 0x1C
    Push(c, 0x816C00u);  // 0069EDE4 push 0x816C00
    c.ecx = c.esp + 0x1Cu;  // 0069EDE9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0069EDF2);  // 0069EDED call 0x0011EB50
    c.eax = R32(0x921F94u);  // 0069EDF2 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 0069EDF7 mov eax, [eax+0x8A0]
    Push(c, 0x0u);  // 0069EDFD push 0x00
    Push(c, 0x0u);  // 0069EDFF push 0x00
    c.ecx = c.esp + 0x20u;  // 0069EE01 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0069EE05 push ecx
    Push(c, c.eax);  // 0069EE06 push eax
    W32(c.esp + 0x88u, 0x7u);  // 0069EE07 mov dword ptr [esp+0x88], 0x07
    CallAt(c, R32(0x92220Cu), 0x0069EE18);  // 0069EE12 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0069EE18 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0069EE1B lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, c.ebp);  // 0069EE1F mov [esp+0x78], ebp
    CallAt(c, 0x0011D640, 0x0069EE28);  // 0069EE23 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0069EE28 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0069EE2D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0069EE36);  // 0069EE31 call 0x0011EB50
    c.ebx = 0x8u;  // 0069EE36 mov ebx, 0x08
    Push(c, 0x816BF0u);  // 0069EE3B push 0x816BF0
    c.ecx = c.esp + 0x1Cu;  // 0069EE40 lea ecx, [esp+0x1C]
    W32(c.esp + 0x7Cu, c.ebx);  // 0069EE44 mov [esp+0x7C], ebx
    CallAt(c, 0x0011EB50, 0x0069EE4D);  // 0069EE48 call 0x0011EB50
    Push(c, 0x0u);  // 0069EE4D push 0x00
    Push(c, 0x0u);  // 0069EE4F push 0x00
    c.edx = c.esp + 0x1Cu;  // 0069EE51 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0069EE55 push edx
    c.eax = c.esp + 0x24u;  // 0069EE56 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0069EE5A push eax
    W8(c.esp + 0x88u, uint8_t(0x9u));  // 0069EE5B mov byte ptr [esp+0x88], 0x09
    CallAt(c, R32(0x9221D0u), 0x0069EE69);  // 0069EE63 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0069EE69 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0069EE6C lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.eax);  // 0069EE70 mov [esp+0x24], eax
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 0069EE74 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x0069EE7D);  // 0069EE78 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0069EE7D lea ecx, [esp+0x14]
    W32(c.esp + 0x78u, c.ebp);  // 0069EE81 mov [esp+0x78], ebp
    CallAt(c, 0x0011D640, 0x0069EE8A);  // 0069EE85 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0069EE8A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0069EE8E push ecx
    Push(c, c.esi);  // 0069EE8F push esi
    CallAt(c, R32(0x922888u), 0x0069EE96);  // 0069EE90 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0069EE96 add esp, 0x08
    Push(c, 0x83ABE8u);  // 0069EE99 push 0x83ABE8
    Push(c, c.ecx);  // 0069EE9E push ecx
    c.eax = c.esp;  // 0069EE9F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0069EEA1 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0069EEA5 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069EEAC);  // 0069EEA7 call 0x0011E750
    c.eax = R32(0x921F94u);  // 0069EEAC mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 0069EEB1 add esp, 0x08
    if (c.eax != 0) {  // 0069EEB6 jz 0x0069EEBD
        c.eax = c.eax + 0x4u;  // 0069EEB8 add eax, 0x04
        goto loc_0069EEBF;  // 0069EEBB jmp 0x0069EEBF
    }
    c.eax = 0u;  // 0069EEBD xor eax, eax
loc_0069EEBF:
    c.edi = R32(c.eax);  // 0069EEBF mov edi, [eax]
    Push(c, 0x10u);  // 0069EEC1 push 0x10
    CallAt(c, R32(0x922928u), 0x0069EEC9);  // 0069EEC3 call [0x00922928]
    c.ebx = 0u;  // 0069EEC9 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0069EECB add esp, 0x04
    if (c.eax != c.ebx) {  // 0069EED0 jz 0x0069EEE7
        W32(c.eax, 0x7F4A28u);  // 0069EED2 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x694FD0u);  // 0069EED8 mov dword ptr [eax+0x04], 0x694FD0
        W32(c.eax + 0x8u, c.edi);  // 0069EEDF mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0069EEE2 mov [eax+0x0C], esi
        goto loc_0069EEE9;  // 0069EEE5 jmp 0x0069EEE9
    }
    c.eax = 0u;  // 0069EEE7 xor eax, eax
loc_0069EEE9:
    Push(c, c.ebx);  // 0069EEE9 push ebx
    Push(c, c.eax);  // 0069EEEA push eax
    Push(c, c.edi);  // 0069EEEB push edi
    Push(c, c.ebx);  // 0069EEEC push ebx
    Push(c, c.ebx);  // 0069EEED push ebx
    Push(c, c.ebx);  // 0069EEEE push ebx
    CallAt(c, R32(0x92216Cu), 0x0069EEF5);  // 0069EEEF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0069EEF5 add esp, 0x18
    W32(c.esp + 0x28u, c.ebx);  // 0069EEF8 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0069EEFC mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 0069EF00 mov [esp+0x30], ebx
    Push(c, 0x816BE4u);  // 0069EF04 push 0x816BE4
    c.ecx = c.esp + 0x1Cu;  // 0069EF09 lea ecx, [esp+0x1C]
    W32(c.esp + 0x7Cu, 0xAu);  // 0069EF0D mov dword ptr [esp+0x7C], 0x0A
    CallAt(c, 0x0011EB50, 0x0069EF1A);  // 0069EF15 call 0x0011EB50
    Push(c, c.ebx);  // 0069EF1A push ebx
    c.edx = c.esp + 0x2Cu;  // 0069EF1B lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0069EF1F push edx
    c.eax = 0xD786B4Cu;  // 0069EF20 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0069EF25 push eax
    c.eax = c.esp + 0x24u;  // 0069EF26 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0069EF2A push eax
    W8(c.esp + 0x88u, uint8_t(0xBu));  // 0069EF2B mov byte ptr [esp+0x88], 0x0B
    CallAt(c, 0x0011F5D0, 0x0069EF38);  // 0069EF33 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0069EF38 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0069EF3B lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t(0xAu));  // 0069EF3F mov byte ptr [esp+0x78], 0x0A
    CallAt(c, 0x0011D640, 0x0069EF49);  // 0069EF44 call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 0069EF49 mov eax, [esp+0x30]
    c.ecx = 0u;  // 0069EF4D xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0069EF51 setnle cl
    if (c.ecx == c.ebx) goto loc_0069F0D1;  // 0069EF56 jz 0x0069F0D1
    c.ebp = 0u;  // 0069EF5C xor ebp, ebp
    c.edi = 0x1u;  // 0069EF5E mov edi, 0x01
loc_0069EF63:
    c.ebx = c.edi - 0x1u;  // 0069EF63 lea ebx, [edi-0x01]
    if (c.ebx < c.eax) {  // 0069EF68 jnb 0x0069EF73
        c.ecx = R32(c.esp + 0x28u);  // 0069EF6A mov ecx, [esp+0x28]
        c.eax = c.ecx + c.ebp * 1;  // 0069EF6E lea eax, [ecx+ebp*1]
        goto loc_0069EF87;  // 0069EF71 jmp 0x0069EF87
    }
    c.edx = c.edi + 0x3u;  // 0069EF73 lea edx, [edi+0x03]
    Push(c, c.edx);  // 0069EF76 push edx
    Push(c, c.edi);  // 0069EF77 push edi
    c.ecx = c.esp + 0x30u;  // 0069EF78 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0069EF81);  // 0069EF7C call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0069EF81 mov eax, [esp+0x28]
    c.eax = c.eax + c.ebp;  // 0069EF85 add eax, ebp
loc_0069EF87:
    c.eax = R32(c.eax);  // 0069EF87 mov eax, [eax]
    Push(c, c.eax);  // 0069EF89 push eax
    CallAt(c, R32(0x922210u), 0x0069EF90);  // 0069EF8A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0069EF90 add esp, 0x04
    if (c.eax == 0) goto loc_0069F0B0;  // 0069EF95 jz 0x0069F0B0
    c.ecx = c.esp + 0x58u;  // 0069EF9B lea ecx, [esp+0x58]
    Push(c, c.esi);  // 0069EF9F push esi
    Push(c, c.ecx);  // 0069EFA0 push ecx
    CallAt(c, R32(0x922B20u), 0x0069EFA7);  // 0069EFA1 call [0x00922B20]
    c.edx = R32(c.eax);  // 0069EFA7 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0069EFA9 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0069EFAD mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 0069EFB0 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0069EFB4 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x38u);  // 0069EFB7 mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 0069EFBB add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x48u, c.edx);  // 0069EFC0 mov [esp+0x48], edx
    if (ua < ub) {  // 0069EFC4 jnb 0x0069EFCE
        c.eax = R32(c.esp + 0x28u);  // 0069EFC6 mov eax, [esp+0x28]
        c.eax = c.eax + c.ebp;  // 0069EFCA add eax, ebp
        goto loc_0069EFE3;  // 0069EFCC jmp 0x0069EFE3
    }
    c.ecx = c.edi + 0x3u;  // 0069EFCE lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0069EFD1 push ecx
    Push(c, c.edi);  // 0069EFD2 push edi
    c.ecx = c.esp + 0x30u;  // 0069EFD3 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0069EFDC);  // 0069EFD7 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 0069EFDC mov edx, [esp+0x28]
    c.eax = c.edx + c.ebp * 1;  // 0069EFE0 lea eax, [edx+ebp*1]
loc_0069EFE3:
    c.eax = R32(c.eax);  // 0069EFE3 mov eax, [eax]
    Push(c, c.eax);  // 0069EFE5 push eax
    c.ecx = c.esp + 0x68u;  // 0069EFE6 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0069EFEA push ecx
    CallAt(c, R32(0x922B20u), 0x0069EFF1);  // 0069EFEB call [0x00922B20]
    c.edx = R32(c.eax);  // 0069EFF1 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 0069EFF3 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0069EFF7 mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0069EFFA mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0069EFFE mov edx, [eax+0x08]
    c.eax = c.esp + 0x48u;  // 0069F001 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0069F005 push eax
    c.ecx = c.esp + 0x58u;  // 0069F006 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0069F00A push ecx
    W32(c.esp + 0x64u, c.edx);  // 0069F00B mov [esp+0x64], edx
    CallAt(c, R32(0x92226Cu), 0x0069F015);  // 0069F00F call [0x0092226C]
    x87_push(c, double(F(0x83EB40u)));  // 0069F015 fld [0x0083EB40]
    c.esp = c.esp + 0x10u;  // 0069F01B add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0069F01E fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0069F020 fstp st0
    if (!(da > db)) goto loc_0069F0B0;  // 0069F022 jbe 0x0069F0B0
    LoadSS(c, 0, R32(0x83EF08u));  // 0069F028 movss xmm0, dword ptr [0x0083EF08]
    ua = c.ebx; ub = R32(c.esp + 0x30u);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0069F034 movss [esp+0x1C], xmm0
    c.xmm[0] = X86Xmm{};  // 0069F03A xorps xmm0, xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0069F03D movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EB64u));  // 0069F043 movss xmm0, dword ptr [0x0083EB64]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0069F04B movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EB3Cu));  // 0069F051 movss xmm0, dword ptr [0x0083EB3C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0069F059 movss [esp+0x3C], xmm0
    if (ua < ub) {  // 0069F05F jnb 0x0069F06A
        c.edx = R32(c.esp + 0x28u);  // 0069F061 mov edx, [esp+0x28]
        c.eax = c.edx + c.ebp * 1;  // 0069F065 lea eax, [edx+ebp*1]
        goto loc_0069F07F;  // 0069F068 jmp 0x0069F07F
    }
    c.eax = c.edi + 0x3u;  // 0069F06A lea eax, [edi+0x03]
    Push(c, c.eax);  // 0069F06D push eax
    Push(c, c.edi);  // 0069F06E push edi
    c.ecx = c.esp + 0x30u;  // 0069F06F lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0069F078);  // 0069F073 call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 0069F078 mov ecx, [esp+0x28]
    c.eax = c.ecx + c.ebp * 1;  // 0069F07C lea eax, [ecx+ebp*1]
loc_0069F07F:
    c.edx = R32(c.esp + 0x1Cu);  // 0069F07F mov edx, [esp+0x1C]
    c.eax = R32(c.eax);  // 0069F083 mov eax, [eax]
    Push(c, c.edx);  // 0069F085 push edx
    c.edx = R32(c.esp + 0x38u);  // 0069F086 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 0069F08A sub esp, 0x0C
    c.ecx = c.esp;  // 0069F08D mov ecx, esp
    W32(c.ecx, c.edx);  // 0069F08F mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 0069F091 mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.edx);  // 0069F095 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x4Cu);  // 0069F098 mov edx, [esp+0x4C]
    Push(c, c.ecx);  // 0069F09C push ecx
    W32(c.ecx + 0x8u, c.edx);  // 0069F09D mov [ecx+0x08], edx
    c.ecx = c.esp;  // 0069F0A0 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0069F0A2 mov [esp+0x2C], esp
    W32(c.ecx, c.eax);  // 0069F0A6 mov [ecx], eax
    CallAt(c, 0x00132B40, 0x0069F0AD);  // 0069F0A8 call 0x00132B40
    c.esp = c.esp + 0x14u;  // 0069F0AD add esp, 0x14
loc_0069F0B0:
    c.eax = R32(c.esp + 0x30u);  // 0069F0B0 mov eax, [esp+0x30]
    c.edi = c.edi + 1u;  // 0069F0B4 inc edi
    c.edx = 0u;  // 0069F0B5 xor edx, edx
    c.ecx = c.edi - 0x1u;  // 0069F0B7 lea ecx, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0069F0BA add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0069F0BF setl dl
    c.ecx = c.edx;  // 0069F0C2 mov ecx, edx
    if (c.ecx != 0) goto loc_0069EF63;  // 0069F0C6 jnz 0x0069EF63
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0069F0CC or ebp, 0xFFFFFFFF
    c.ebx = 0u;  // 0069F0CF xor ebx, ebx
loc_0069F0D1:
    Push(c, 0x3F800000u);  // 0069F0D1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0069F0DB);  // 0069F0D6 call 0x0011E4F0
    Push(c, 0x40A00000u);  // 0069F0DB push 0x40A00000
    Push(c, c.ebx);  // 0069F0E0 push ebx
    Push(c, c.esi);  // 0069F0E1 push esi
    CallAt(c, R32(0x922890u), 0x0069F0E8);  // 0069F0E2 call [0x00922890]
    Push(c, c.esi);  // 0069F0E8 push esi
    CallAt(c, R32(0x922570u), 0x0069F0EF);  // 0069F0E9 call [0x00922570]
    c.eax = c.esp + 0x78u;  // 0069F0EF lea eax, [esp+0x78]
    Push(c, c.esi);  // 0069F0F3 push esi
    Push(c, c.eax);  // 0069F0F4 push eax
    CallAt(c, R32(0x922B20u), 0x0069F0FB);  // 0069F0F5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069F0FB mov ecx, [eax]
    W32(c.esp + 0x68u, c.ecx);  // 0069F0FD mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069F101 mov edx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 0069F104 mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 0069F108 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0069F10B push esi
    W32(c.esp + 0x74u, c.eax);  // 0069F10C mov [esp+0x74], eax
    CallAt(c, R32(0x922B90u), 0x0069F116);  // 0069F110 call [0x00922B90]
    W32(c.esp + 0x3Cu, c.eax);  // 0069F116 mov [esp+0x3C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0069F11A fild [esp+0x3C]
    c.ecx = c.esp + 0x6Cu;  // 0069F11E lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0069F122 push ecx
    FstpF(c, c.esp + 0x40u);  // 0069F123 fstp [esp+0x40]
    c.edx = R32(c.esp + 0x40u);  // 0069F127 mov edx, [esp+0x40]
    Push(c, c.edx);  // 0069F12B push edx
    Push(c, c.esi);  // 0069F12C push esi
    CallAt(c, R32(0x922558u), 0x0069F133);  // 0069F12D call [0x00922558]
    c.eax = R32(0x921F94u);  // 0069F133 mov eax, [0x00921F94]
    c.esp = c.esp + 0x2Cu;  // 0069F138 add esp, 0x2C
    if (c.eax != c.ebx) {  // 0069F13D jz 0x0069F144
        c.eax = c.eax + 0x4u;  // 0069F13F add eax, 0x04
        goto loc_0069F146;  // 0069F142 jmp 0x0069F146
    }
    c.eax = 0u;  // 0069F144 xor eax, eax
loc_0069F146:
    c.eax = R32(c.eax);  // 0069F146 mov eax, [eax]
    Push(c, 0xD0838AD7u);  // 0069F148 push 0xD0838AD7
    Push(c, c.eax);  // 0069F14D push eax
    CallAt(c, R32(0x9221A4u), 0x0069F154);  // 0069F14E call [0x009221A4]
    c.eax = c.esp + 0x6Cu;  // 0069F154 lea eax, [esp+0x6C]
    Push(c, c.esi);  // 0069F158 push esi
    Push(c, c.eax);  // 0069F159 push eax
    CallAt(c, R32(0x922B20u), 0x0069F160);  // 0069F15A call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069F160 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0069F162 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069F166 mov edx, [eax+0x04]
    c.ecx = R32(0x921F94u);  // 0069F169 mov ecx, [0x00921F94]
    W32(c.esp + 0x60u, c.edx);  // 0069F16F mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0069F173 mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.eax);  // 0069F176 mov [esp+0x64], eax
    c.edx = R32(c.ecx + 0x7F8u);  // 0069F17A mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 0069F180 push edx
    c.eax = c.esp + 0x6Cu;  // 0069F181 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 0069F185 push eax
    CallAt(c, R32(0x922B20u), 0x0069F18C);  // 0069F186 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069F18C mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0069F18E mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069F192 mov edx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 0069F195 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 0069F199 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x64u;  // 0069F19C lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0069F1A0 push ecx
    c.edx = c.esp + 0x5Cu;  // 0069F1A1 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0069F1A5 push edx
    W32(c.esp + 0x68u, c.eax);  // 0069F1A6 mov [esp+0x68], eax
    CallAt(c, R32(0x92226Cu), 0x0069F1B0);  // 0069F1AA call [0x0092226C]
    x87_push(c, double(F(0x7F51CCu)));  // 0069F1B0 fld [0x007F51CC]
    c.esp = c.esp + 0x20u;  // 0069F1B6 add esp, 0x20
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0069F1B9 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0069F1BB fstp st0
    if (da > db) {  // 0069F1BD jbe 0x0069F1C6
        c.eax = 0x1u;  // 0069F1BF mov eax, 0x01
        goto loc_0069F1C8;  // 0069F1C4 jmp 0x0069F1C8
    }
    c.eax = 0u;  // 0069F1C6 xor eax, eax
loc_0069F1C8:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0069F1C8 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0069F1D3 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0069F1D7 jnp 0x0069F24B
        Push(c, 0x816BC0u);  // 0069F1D9 push 0x816BC0
        CallAt(c, 0x005B45B0, 0x0069F1E3);  // 0069F1DE call 0x005B45B0
        c.ecx = c.esp;  // 0069F1E3 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0069F1E5 mov [esp+0x20], esp
        Push(c, 0x922E90u);  // 0069F1E9 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x0069F1F3);  // 0069F1EE call 0x0011D5E0
        Push(c, c.ecx);  // 0069F1F3 push ecx
        c.eax = c.esp;  // 0069F1F4 mov eax, esp
        W32(c.eax, 0x1u);  // 0069F1F6 mov dword ptr [eax], 0x01
        W32(c.esp + 0x24u, c.esp);  // 0069F1FC mov [esp+0x24], esp
        Push(c, c.ecx);  // 0069F200 push ecx
        c.eax = c.esp;  // 0069F201 mov eax, esp
        W32(c.eax, 0x5u);  // 0069F203 mov dword ptr [eax], 0x05
        W32(c.esp + 0x28u, c.esp);  // 0069F209 mov [esp+0x28], esp
        Push(c, c.ecx);  // 0069F20D push ecx
        c.eax = c.esp;  // 0069F20E mov eax, esp
        W32(c.eax, 0xAu);  // 0069F210 mov dword ptr [eax], 0x0A
        W32(c.esp + 0x2Cu, c.esp);  // 0069F216 mov [esp+0x2C], esp
        Push(c, c.ecx);  // 0069F21A push ecx
        c.eax = c.esp;  // 0069F21B mov eax, esp
        W32(c.eax, 0x28u);  // 0069F21D mov dword ptr [eax], 0x28
        W32(c.esp + 0x30u, c.esp);  // 0069F223 mov [esp+0x30], esp
        Push(c, c.ecx);  // 0069F227 push ecx
        c.eax = c.esp;  // 0069F228 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 0069F22A mov [esp+0x34], esp
        Push(c, c.ecx);  // 0069F22E push ecx
        W32(c.eax, 0x3u);  // 0069F22F mov dword ptr [eax], 0x03
        c.ecx = R32(0x921FA8u);  // 0069F235 mov ecx, [0x00921FA8]
        c.eax = c.esp;  // 0069F23B mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 0069F23D mov [esp+0x38], esp
        W32(c.eax, c.ecx);  // 0069F241 mov [eax], ecx
        CallAt(c, 0x00145000, 0x0069F248);  // 0069F243 call 0x00145000
        c.esp = c.esp + 0x1Cu;  // 0069F248 add esp, 0x1C
    }
    Push(c, 0x3F800000u);  // 0069F24B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0069F255);  // 0069F250 call 0x0011E4F0
    Push(c, 0x816B98u);  // 0069F255 push 0x816B98
    CallAt(c, 0x005B45B0, 0x0069F25F);  // 0069F25A call 0x005B45B0
    c.esp = c.esp + 0x8u;  // 0069F25F add esp, 0x08
    Push(c, 0x816B7Cu);  // 0069F262 push 0x816B7C
    c.ecx = c.esp + 0x20u;  // 0069F267 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0069F270);  // 0069F26B call 0x0011EB50
    c.edx = R32(0x921F94u);  // 0069F270 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 0069F276 mov eax, [edx+0x8A0]
    Push(c, c.ebx);  // 0069F27C push ebx
    Push(c, c.ebx);  // 0069F27D push ebx
    c.ecx = c.esp + 0x24u;  // 0069F27E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0069F282 push ecx
    Push(c, c.eax);  // 0069F283 push eax
    W8(c.esp + 0x88u, uint8_t(0xCu));  // 0069F284 mov byte ptr [esp+0x88], 0x0C
    CallAt(c, R32(0x92220Cu), 0x0069F292);  // 0069F28C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0069F292 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0069F295 lea ecx, [esp+0x1C]
    W8(c.esp + 0x78u, uint8_t(0xAu));  // 0069F299 mov byte ptr [esp+0x78], 0x0A
    CallAt(c, 0x0011D640, 0x0069F2A3);  // 0069F29E call 0x0011D640
    c.ecx = R32(0x922EC0u);  // 0069F2A3 mov ecx, [0x00922EC0]
    c.edx = R32(0x921F94u);  // 0069F2A9 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 0069F2AF mov eax, [edx+0x850]
    Push(c, c.ecx);  // 0069F2B5 push ecx
    Push(c, 0x3CFD9C5Du);  // 0069F2B6 push 0x3CFD9C5D
    Push(c, c.eax);  // 0069F2BB push eax
    CallAt(c, R32(0x9222C4u), 0x0069F2C2);  // 0069F2BC call [0x009222C4]
    c.eax = R32(c.esp + 0x34u);  // 0069F2C2 mov eax, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 0069F2C6 add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x78u, c.ebp);  // 0069F2CB mov [esp+0x78], ebp
    if (ua != ub) {  // 0069F2CF jz 0x0069F2DA
        Push(c, c.eax);  // 0069F2D1 push eax
        CallAt(c, 0x002F5E10, 0x0069F2D7);  // 0069F2D2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0069F2D7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x70u);  // 0069F2DA mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 0069F2DE pop edi
    c.esi = Pop(c);  // 0069F2DF pop esi
    c.ebp = Pop(c);  // 0069F2E0 pop ebp
    W32(c.fs_base, c.ecx);  // 0069F2E1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069F2E8 pop ebx
    c.esp = c.esp + 0x6Cu;  // 0069F2E9 add esp, 0x6C
    return Ret(c);  // 0069F2EC ret
}

// BroLvl_omaha_beach_Event8dSaveTheDay_WaitNotifyLoop_6A3810 (006A3810): the texts hedgerows_end, trigger, ***EVENT 8D - HEDGEROWS/SAVE THE DAY***, trench_guys, allies, Lt. Officer, area_cleared, targetname, near_hedgerow_gun, hedgerow_plant, goal, hedgerow_bomb, hedgerow_end_gun, artillery_generic, ***GUN DESTROYED***, objective_complete_9, post_gun2; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_GetArgStrings, DynArray_Resize, Scr_Wait, ScrHandle_GetString2D28, ScriptString_Equals, ScriptString_FromRep, ScriptString_SetText, Scr_HashName, Scr_Free; the script interface's 0x9221C4, 0x922520, 0x922DF4, 0x9223D0, 0x922928, 0x92216C, 0x9221CC, 0x922618, 0x922210, 0x92268C, 0x922688, 0x922564, 0x9221DC, 0x922540, 0x92214C, 0x9221A4; a loop; an SEH frame
void BroLvl_omaha_beach_Event8dSaveTheDay_WaitNotifyLoop_6A3810(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A3810 push 0xFFFFFFFF
    Push(c, 0x35CA36u);  // 006A3812 push 0x35CA36
    c.eax = R32(c.fs_base);  // 006A3817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A381D push eax
    W32(c.fs_base, c.esp);  // 006A381E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 006A3825 sub esp, 0x3C
    Push(c, c.ebx);  // 006A3828 push ebx
    Push(c, c.ebp);  // 006A3829 push ebp
    Push(c, c.esi);  // 006A382A push esi
    Push(c, c.edi);  // 006A382B push edi
    Push(c, 0x8171D0u);  // 006A382C push 0x8171D0
    c.ecx = c.esp + 0x18u;  // 006A3831 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A383A);  // 006A3835 call 0x0011EB50
    c.ebp = 0u;  // 006A383A xor ebp, ebp
    Push(c, c.ebp);  // 006A383C push ebp
    Push(c, c.ebp);  // 006A383D push ebp
    Push(c, c.ebp);  // 006A383E push ebp
    c.eax = c.esp + 0x20u;  // 006A383F lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006A3843 push 0xD786B4C
    Push(c, c.eax);  // 006A3848 push eax
    W32(c.esp + 0x68u, c.ebp);  // 006A3849 mov [esp+0x68], ebp
    CallAt(c, R32(0x9221C4u), 0x006A3853);  // 006A384D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A3853 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006A3856 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006A385A mov esi, eax
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 006A385C mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A3869);  // 006A3864 call 0x0011D640
    Push(c, 0x83AA58u);  // 006A3869 push 0x83AA58
    Push(c, c.ecx);  // 006A386E push ecx
    c.eax = c.esp;  // 006A386F mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006A3871 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 006A3875 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A387C);  // 006A3877 call 0x0011E750
    Push(c, 0x8171A8u);  // 006A387C push 0x8171A8
    CallAt(c, 0x005B45B0, 0x006A3886);  // 006A3881 call 0x005B45B0
    c.esp = c.esp + 0xCu;  // 006A3886 add esp, 0x0C
    W32(c.esp + 0x40u, c.ebp);  // 006A3889 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 006A388D mov [esp+0x44], ebp
    W32(c.esp + 0x48u, c.ebp);  // 006A3891 mov [esp+0x48], ebp
    c.esi = 0x1u;  // 006A3895 mov esi, 0x01
    W32(c.esp + 0x54u, c.esi);  // 006A389A mov [esp+0x54], esi
    W32(c.esp + 0x34u, c.ebp);  // 006A389E mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 006A38A2 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 006A38A6 mov [esp+0x3C], ebp
    Push(c, 0x81719Cu);  // 006A38AA push 0x81719C
    c.ecx = c.esp + 0x18u;  // 006A38AF lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 006A38B3 mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011EB50, 0x006A38BD);  // 006A38B8 call 0x0011EB50
    Push(c, c.ebp);  // 006A38BD push ebp
    c.ecx = c.esp + 0x44u;  // 006A38BE lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006A38C2 push ecx
    c.eax = 0xD786B4Cu;  // 006A38C3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006A38C8 push eax
    c.edx = c.esp + 0x20u;  // 006A38C9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006A38CD push edx
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 006A38CE mov byte ptr [esp+0x64], 0x03
    CallAt(c, 0x0011F5D0, 0x006A38D8);  // 006A38D3 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A38D8 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006A38DB lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006A38DF mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006A38E9);  // 006A38E4 call 0x0011D640
    c.eax = R32(c.esp + 0x48u);  // 006A38E9 mov eax, [esp+0x48]
    c.ecx = 0u;  // 006A38ED xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 006A38F1 setnle cl
    if (c.ecx == c.ebp) goto loc_006A39A5;  // 006A38F6 jz 0x006A39A5
    c.edi = 0u;  // 006A38FC xor edi, edi
    c.edi = c.edi;  // 006A38FE mov edi, edi
loc_006A3900:
    c.ebx = c.esi - 0x1u;  // 006A3900 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 006A3905 jnb 0x006A390F
        c.eax = R32(c.esp + 0x40u);  // 006A3907 mov eax, [esp+0x40]
        c.eax = c.eax + c.edi;  // 006A390B add eax, edi
        goto loc_006A3924;  // 006A390D jmp 0x006A3924
    }
    c.ecx = c.esi + 0x3u;  // 006A390F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A3912 push ecx
    Push(c, c.esi);  // 006A3913 push esi
    c.ecx = c.esp + 0x48u;  // 006A3914 lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x006A391D);  // 006A3918 call 0x00015A90
    c.edx = R32(c.esp + 0x40u);  // 006A391D mov edx, [esp+0x40]
    c.eax = c.edi + c.edx * 1;  // 006A3921 lea eax, [edi+edx*1]
loc_006A3924:
    c.eax = R32(c.eax);  // 006A3924 mov eax, [eax]
    Push(c, 0x0u);  // 006A3926 push 0x00
    Push(c, c.eax);  // 006A3928 push eax
    CallAt(c, R32(0x922520u), 0x006A392F);  // 006A3929 call [0x00922520]
    c.ebp = c.eax;  // 006A392F mov ebp, eax
    c.eax = R32(c.esp + 0x44u);  // 006A3931 mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 006A3935 add esp, 0x08
    if (c.ebx < c.eax) {  // 006A393A jnb 0x006A3944
        c.eax = R32(c.esp + 0x34u);  // 006A393C mov eax, [esp+0x34]
        c.eax = c.eax + c.edi;  // 006A3940 add eax, edi
        goto loc_006A3959;  // 006A3942 jmp 0x006A3959
    }
    c.ecx = c.esi + 0x3u;  // 006A3944 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A3947 push ecx
    Push(c, c.esi);  // 006A3948 push esi
    c.ecx = c.esp + 0x3Cu;  // 006A3949 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x006A3952);  // 006A394D call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 006A3952 mov edx, [esp+0x34]
    c.eax = c.edi + c.edx * 1;  // 006A3956 lea eax, [edi+edx*1]
loc_006A3959:
    ua = c.ebx; ub = R32(c.esp + 0x3Cu);
    W32(c.eax, c.ebp);  // 006A395D mov [eax], ebp
    if (ua >= ub) {  // 006A395F jb 0x006A3976
        c.eax = c.esi + 0x3u;  // 006A3961 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006A3964 push eax
        Push(c, c.esi);  // 006A3965 push esi
        c.ecx = c.esp + 0x3Cu;  // 006A3966 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x006A396F);  // 006A396A call 0x00015A90
        c.ecx = R32(c.esp + 0x34u);  // 006A396F mov ecx, [esp+0x34]
        c.eax = c.edi + c.ecx * 1;  // 006A3973 lea eax, [edi+ecx*1]
    }
    c.edx = R32(c.eax);  // 006A3976 mov edx, [eax]
    Push(c, 0x41800000u);  // 006A3978 push 0x41800000
    Push(c, c.edx);  // 006A397D push edx
    CallAt(c, R32(0x922DF4u), 0x006A3984);  // 006A397E call [0x00922DF4]
    c.eax = R32(c.esp + 0x50u);  // 006A3984 mov eax, [esp+0x50]
    c.esp = c.esp + 0x8u;  // 006A3988 add esp, 0x08
    c.esi = c.esi + 1u;  // 006A398B inc esi
    c.edx = 0u;  // 006A398C xor edx, edx
    c.ecx = c.esi - 0x1u;  // 006A398E lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006A3991 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006A3996 setl dl
    c.ecx = c.edx;  // 006A3999 mov ecx, edx
    if (c.ecx != 0) goto loc_006A3900;  // 006A399D jnz 0x006A3900
    c.ebp = 0u;  // 006A39A3 xor ebp, ebp
loc_006A39A5:
    Push(c, 0x3DCCCCCDu);  // 006A39A5 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006A39AF);  // 006A39AA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006A39AF add esp, 0x04
    W32(c.esp + 0x28u, c.ebp);  // 006A39B2 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 006A39B6 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 006A39BA mov [esp+0x30], ebp
    Push(c, 0x832084u);  // 006A39BE push 0x832084
    c.ecx = c.esp + 0x18u;  // 006A39C3 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 006A39C7 mov byte ptr [esp+0x58], 0x04
    CallAt(c, 0x0011EB50, 0x006A39D1);  // 006A39CC call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 006A39D1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006A39D5 push eax
    c.ecx = c.esp + 0x2Cu;  // 006A39D6 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006A39DA push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 006A39DB mov byte ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9223D0u), 0x006A39E6);  // 006A39E0 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 006A39E6 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006A39E9 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 006A39ED mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x006A39F7);  // 006A39F2 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 006A39F7 mov ecx, [esp+0x30]
    c.eax = 0u;  // 006A39FB xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006A39FF setnle al
    if (c.eax == c.ebp) goto loc_006A3B83;  // 006A3A04 jz 0x006A3B83
    c.esi = 0x1u;  // 006A3A0A mov esi, 0x01
loc_006A3A10:
    c.edi = c.esi - 0x1u;  // 006A3A10 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 006A3A15 jnb 0x006A3A20
        c.edx = R32(c.esp + 0x28u);  // 006A3A17 mov edx, [esp+0x28]
        c.eax = c.edx + c.ebp * 1;  // 006A3A1B lea eax, [edx+ebp*1]
        goto loc_006A3A35;  // 006A3A1E jmp 0x006A3A35
    }
    c.eax = c.esi + 0x3u;  // 006A3A20 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006A3A23 push eax
    Push(c, c.esi);  // 006A3A24 push esi
    c.ecx = c.esp + 0x30u;  // 006A3A25 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006A3A2E);  // 006A3A29 call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 006A3A2E mov ecx, [esp+0x28]
    c.eax = c.ecx + c.ebp * 1;  // 006A3A32 lea eax, [ecx+ebp*1]
loc_006A3A35:
    c.edx = R32(c.eax);  // 006A3A35 mov edx, [eax]
    Push(c, 0x42800000u);  // 006A3A37 push 0x42800000
    Push(c, c.edx);  // 006A3A3C push edx
    CallAt(c, R32(0x922DF4u), 0x006A3A43);  // 006A3A3D call [0x00922DF4]
    c.eax = R32(0x922EC0u);  // 006A3A43 mov eax, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 006A3A48 movss xmm0, dword ptr [0x00922EAC]
    c.ebx = c.eax;  // 006A3A50 mov ebx, eax
    W32(c.esp + 0x1Cu, c.eax);  // 006A3A52 mov [esp+0x1C], eax
    W32(c.esp + 0x28u, c.eax);  // 006A3A56 mov [esp+0x28], eax
    c.eax = R32(c.esp + 0x38u);  // 006A3A5A mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 006A3A5E add esp, 0x08
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006A3A63 movss [esp+0x18], xmm0
    if (ua < ub) {  // 006A3A69 jnb 0x006A3A73
        c.eax = R32(c.esp + 0x28u);  // 006A3A6B mov eax, [esp+0x28]
        c.eax = c.eax + c.ebp;  // 006A3A6F add eax, ebp
        goto loc_006A3A88;  // 006A3A71 jmp 0x006A3A88
    }
    c.ecx = c.esi + 0x3u;  // 006A3A73 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A3A76 push ecx
    Push(c, c.esi);  // 006A3A77 push esi
    c.ecx = c.esp + 0x30u;  // 006A3A78 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006A3A81);  // 006A3A7C call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 006A3A81 mov edx, [esp+0x28]
    c.eax = c.edx + c.ebp * 1;  // 006A3A85 lea eax, [edx+ebp*1]
loc_006A3A88:
    c.edi = R32(c.eax);  // 006A3A88 mov edi, [eax]
    Push(c, 0x1Cu);  // 006A3A8A push 0x1C
    CallAt(c, R32(0x922928u), 0x006A3A92);  // 006A3A8C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A3A92 add esp, 0x04
    if (c.eax != 0) {  // 006A3A97 jz 0x006A3AC3
        c.ecx = R32(c.esp + 0x20u);  // 006A3A99 mov ecx, [esp+0x20]
        c.edx = R32(c.esp + 0x18u);  // 006A3A9D mov edx, [esp+0x18]
        W32(c.eax, 0x7F49F8u);  // 006A3AA1 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 006A3AA7 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.edi);  // 006A3AAE mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 006A3AB1 mov [eax+0x0C], ecx
        c.ecx = R32(c.esp + 0x14u);  // 006A3AB4 mov ecx, [esp+0x14]
        W32(c.eax + 0x10u, c.edx);  // 006A3AB8 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 006A3ABB mov [eax+0x14], ecx
        W32(c.eax + 0x18u, c.ebx);  // 006A3ABE mov [eax+0x18], ebx
        goto loc_006A3AC5;  // 006A3AC1 jmp 0x006A3AC5
    }
    c.eax = 0u;  // 006A3AC3 xor eax, eax
loc_006A3AC5:
    Push(c, 0x0u);  // 006A3AC5 push 0x00
    Push(c, c.eax);  // 006A3AC7 push eax
    Push(c, c.edi);  // 006A3AC8 push edi
    Push(c, 0x0u);  // 006A3AC9 push 0x00
    Push(c, 0x0u);  // 006A3ACB push 0x00
    Push(c, 0x0u);  // 006A3ACD push 0x00
    CallAt(c, R32(0x92216Cu), 0x006A3AD5);  // 006A3ACF call [0x0092216C]
    c.ecx = R32(c.esp + 0x48u);  // 006A3AD5 mov ecx, [esp+0x48]
    c.eax = c.esi - 0x1u;  // 006A3AD9 lea eax, [esi-0x01]
    c.esp = c.esp + 0x18u;  // 006A3ADC add esp, 0x18
    if (c.eax < c.ecx) {  // 006A3AE1 jnb 0x006A3AEC
        c.edx = R32(c.esp + 0x28u);  // 006A3AE3 mov edx, [esp+0x28]
        c.ecx = c.edx + c.ebp * 1;  // 006A3AE7 lea ecx, [edx+ebp*1]
        goto loc_006A3B00;  // 006A3AEA jmp 0x006A3B00
    }
    c.eax = c.esi + 0x3u;  // 006A3AEC lea eax, [esi+0x03]
    Push(c, c.eax);  // 006A3AEF push eax
    Push(c, c.esi);  // 006A3AF0 push esi
    c.ecx = c.esp + 0x30u;  // 006A3AF1 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006A3AFA);  // 006A3AF5 call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 006A3AFA mov ecx, [esp+0x28]
    c.ecx = c.ecx + c.ebp;  // 006A3AFE add ecx, ebp
loc_006A3B00:
    c.edx = c.esp + 0x24u;  // 006A3B00 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006A3B04 push edx
    CallAt(c, 0x0011CAE0, 0x006A3B0A);  // 006A3B05 call 0x0011CAE0
    Push(c, 0x817190u);  // 006A3B0A push 0x817190
    Push(c, c.eax);  // 006A3B0F push eax
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 006A3B10 mov byte ptr [esp+0x5C], 0x06
    CallAt(c, 0x0011D7C0, 0x006A3B1A);  // 006A3B15 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A3B1A add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 006A3B1D lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006A3B21 mov bl, al
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 006A3B23 mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x006A3B2D);  // 006A3B28 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006A3B67;  // 006A3B2F jz 0x006A3B67
    c.ecx = R32(c.esp + 0x30u);  // 006A3B31 mov ecx, [esp+0x30]
    c.eax = c.esi - 0x1u;  // 006A3B35 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 006A3B3A jnb 0x006A3B44
        c.eax = R32(c.esp + 0x28u);  // 006A3B3C mov eax, [esp+0x28]
        c.eax = c.eax + c.ebp;  // 006A3B40 add eax, ebp
        goto loc_006A3B59;  // 006A3B42 jmp 0x006A3B59
    }
    c.ecx = c.esi + 0x3u;  // 006A3B44 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A3B47 push ecx
    Push(c, c.esi);  // 006A3B48 push esi
    c.ecx = c.esp + 0x30u;  // 006A3B49 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006A3B52);  // 006A3B4D call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 006A3B52 mov edx, [esp+0x28]
    c.eax = c.edx + c.ebp * 1;  // 006A3B56 lea eax, [edx+ebp*1]
loc_006A3B59:
    c.eax = R32(c.eax);  // 006A3B59 mov eax, [eax]
    c.ecx = R32(0x921F94u);  // 006A3B5B mov ecx, [0x00921F94]
    W32(c.ecx + 0xA34u, c.eax);  // 006A3B61 mov [ecx+0xA34], eax
loc_006A3B67:
    c.ecx = R32(c.esp + 0x30u);  // 006A3B67 mov ecx, [esp+0x30]
    c.esi = c.esi + 1u;  // 006A3B6B inc esi
    c.eax = 0u;  // 006A3B6C xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 006A3B6E add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 006A3B71 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006A3B76 setl al
    if (c.eax != 0) goto loc_006A3A10;  // 006A3B7B jnz 0x006A3A10
    c.ebp = 0u;  // 006A3B81 xor ebp, ebp
loc_006A3B83:
    c.ecx = R32(0x921F94u);  // 006A3B83 mov ecx, [0x00921F94]
    if (c.ecx != c.ebp) {  // 006A3B8B jz 0x006A3B92
        c.ecx = c.ecx + 0x4u;  // 006A3B8D add ecx, 0x04
        goto loc_006A3B94;  // 006A3B90 jmp 0x006A3B94
    }
    c.ecx = 0u;  // 006A3B92 xor ecx, ecx
loc_006A3B94:
    Push(c, 0x817180u);  // 006A3B94 push 0x817180
    Push(c, c.ecx);  // 006A3B99 push ecx
    c.ecx = R32(c.ecx);  // 006A3B9A mov ecx, [ecx]
    c.eax = c.esp;  // 006A3B9C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006A3B9E mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006A3BA2 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006A3BA9);  // 006A3BA4 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006A3BA9 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006A3BAC push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006A3BB1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A3BBA);  // 006A3BB5 call 0x0011EB50
    SetLow8(c.ebx, 0x7u);  // 006A3BBA mov bl, 0x07
    Push(c, 0x81716Cu);  // 006A3BBC push 0x81716C
    c.ecx = c.esp + 0x18u;  // 006A3BC1 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006A3BC5 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011EB50, 0x006A3BCE);  // 006A3BC9 call 0x0011EB50
    Push(c, c.ebp);  // 006A3BCE push ebp
    Push(c, c.ebp);  // 006A3BCF push ebp
    c.edx = c.esp + 0x20u;  // 006A3BD0 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006A3BD4 push edx
    c.eax = c.esp + 0x20u;  // 006A3BD5 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006A3BD9 push eax
    W8(c.esp + 0x64u, uint8_t(0x8u));  // 006A3BDA mov byte ptr [esp+0x64], 0x08
    CallAt(c, R32(0x9221CCu), 0x006A3BE5);  // 006A3BDF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006A3BE5 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 006A3BEB mov [esp+0x10], eax
    if (ua == ub) {  // 006A3BEF jnz 0x006A3BF5
        W32(c.esp + 0x10u, c.ebp);  // 006A3BF1 mov [esp+0x10], ebp
    }
    c.ecx = c.esp + 0x14u;  // 006A3BF5 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006A3BF9 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006A3C02);  // 006A3BFD call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006A3C02 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 006A3C06 mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x006A3C10);  // 006A3C0B call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006A3C10 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x7F8u);  // 006A3C16 mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0x10u;  // 006A3C1C lea edx, [esp+0x10]
    Push(c, c.edx);  // 006A3C20 push edx
    Push(c, c.eax);  // 006A3C21 push eax
    CallAt(c, R32(0x922618u), 0x006A3C28);  // 006A3C22 call [0x00922618]
    c.ecx = R32(c.esp + 0x38u);  // 006A3C28 mov ecx, [esp+0x38]
    c.eax = 0u;  // 006A3C2C xor eax, eax
    c.esp = c.esp + 0x8u;  // 006A3C2E add esp, 0x08
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006A3C33 setnle al
    if (c.eax == c.ebp) goto loc_006A3CCF;  // 006A3C38 jz 0x006A3CCF
    c.edi = 0u;  // 006A3C3E xor edi, edi
    c.esi = 0x1u;  // 006A3C40 mov esi, 0x01
loc_006A3C45:
    c.ebx = c.esi - 0x1u;  // 006A3C45 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006A3C4A jnb 0x006A3C54
        c.eax = R32(c.esp + 0x28u);  // 006A3C4C mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 006A3C50 add eax, edi
        goto loc_006A3C69;  // 006A3C52 jmp 0x006A3C69
    }
    c.ecx = c.esi + 0x3u;  // 006A3C54 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A3C57 push ecx
    Push(c, c.esi);  // 006A3C58 push esi
    c.ecx = c.esp + 0x30u;  // 006A3C59 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006A3C62);  // 006A3C5D call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 006A3C62 mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 006A3C66 lea eax, [edi+edx*1]
loc_006A3C69:
    c.eax = R32(c.eax);  // 006A3C69 mov eax, [eax]
    Push(c, c.eax);  // 006A3C6B push eax
    CallAt(c, R32(0x922210u), 0x006A3C72);  // 006A3C6C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006A3C72 add esp, 0x04
    if (c.eax == 0) goto loc_006A3CB5;  // 006A3C77 jz 0x006A3CB5
    if (c.ebx < R32(c.esp + 0x30u)) {  // 006A3C7D jnb 0x006A3C87
        c.eax = R32(c.esp + 0x28u);  // 006A3C7F mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 006A3C83 add eax, edi
        goto loc_006A3C9C;  // 006A3C85 jmp 0x006A3C9C
    }
    c.ecx = c.esi + 0x3u;  // 006A3C87 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A3C8A push ecx
    Push(c, c.esi);  // 006A3C8B push esi
    c.ecx = c.esp + 0x30u;  // 006A3C8C lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006A3C95);  // 006A3C90 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 006A3C95 mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 006A3C99 lea eax, [edi+edx*1]
loc_006A3C9C:
    c.ecx = R32(0x921F94u);  // 006A3C9C mov ecx, [0x00921F94]
    c.ecx = R32(c.ecx + 0x7F8u);  // 006A3CA2 mov ecx, [ecx+0x7F8]
    c.eax = R32(c.eax);  // 006A3CA8 mov eax, [eax]
    Push(c, c.ecx);  // 006A3CAA push ecx
    Push(c, c.eax);  // 006A3CAB push eax
    CallAt(c, R32(0x92268Cu), 0x006A3CB2);  // 006A3CAC call [0x0092268C]
    c.esp = c.esp + 0x8u;  // 006A3CB2 add esp, 0x08
loc_006A3CB5:
    c.ecx = R32(c.esp + 0x30u);  // 006A3CB5 mov ecx, [esp+0x30]
    c.esi = c.esi + 1u;  // 006A3CB9 inc esi
    c.eax = 0u;  // 006A3CBA xor eax, eax
    c.edi = c.edi + 0x4u;  // 006A3CBC add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006A3CBF lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006A3CC4 setl al
    if (c.eax != c.ebp) goto loc_006A3C45;  // 006A3CC9 jnz 0x006A3C45
loc_006A3CCF:
    Push(c, 0x82DDA8u);  // 006A3CCF push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006A3CD4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A3CDD);  // 006A3CD8 call 0x0011EB50
    SetLow8(c.ebx, 0x9u);  // 006A3CDD mov bl, 0x09
    Push(c, 0x81715Cu);  // 006A3CDF push 0x81715C
    c.ecx = c.esp + 0x1Cu;  // 006A3CE4 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006A3CE8 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011EB50, 0x006A3CF1);  // 006A3CEC call 0x0011EB50
    Push(c, c.ebp);  // 006A3CF1 push ebp
    Push(c, c.ebp);  // 006A3CF2 push ebp
    c.eax = c.esp + 0x1Cu;  // 006A3CF3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006A3CF7 push eax
    c.ecx = c.esp + 0x24u;  // 006A3CF8 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006A3CFC push ecx
    W8(c.esp + 0x64u, uint8_t(0xAu));  // 006A3CFD mov byte ptr [esp+0x64], 0x0A
    CallAt(c, R32(0x9221CCu), 0x006A3D08);  // 006A3D02 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006A3D08 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 006A3D0E mov [esp+0x1C], eax
    if (ua == ub) {  // 006A3D12 jnz 0x006A3D18
        W32(c.esp + 0x1Cu, c.ebp);  // 006A3D14 mov [esp+0x1C], ebp
    }
    c.ecx = c.esp + 0x18u;  // 006A3D18 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006A3D1C mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006A3D25);  // 006A3D20 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006A3D25 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 006A3D29 mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x006A3D33);  // 006A3D2E call 0x0011D640
    c.edx = R32(0x921F94u);  // 006A3D33 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0xA34u);  // 006A3D39 mov eax, [edx+0xA34]
    Push(c, 0x40800000u);  // 006A3D3F push 0x40800000
    Push(c, c.eax);  // 006A3D44 push eax
    CallAt(c, R32(0x922DF4u), 0x006A3D4B);  // 006A3D45 call [0x00922DF4]
    c.ecx = R32(0x921F94u);  // 006A3D4B mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0xA34u);  // 006A3D51 mov eax, [ecx+0xA34]
    c.edx = c.esp + 0x24u;  // 006A3D57 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006A3D5B push edx
    Push(c, c.eax);  // 006A3D5C push eax
    CallAt(c, R32(0x922688u), 0x006A3D63);  // 006A3D5D call [0x00922688]
    c.esp = c.esp + 0x10u;  // 006A3D63 add esp, 0x10
    Push(c, 0x83AD18u);  // 006A3D66 push 0x83AD18
    Push(c, c.ecx);  // 006A3D6B push ecx
    c.ecx = R32(0x921F94u);  // 006A3D6C mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0xA34u);  // 006A3D72 mov edx, [ecx+0xA34]
    c.eax = c.esp;  // 006A3D78 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006A3D7A mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 006A3D7E mov [eax], edx
    CallAt(c, 0x0011E750, 0x006A3D85);  // 006A3D80 call 0x0011E750
    Push(c, 0x3F800000u);  // 006A3D85 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006A3D8F);  // 006A3D8A call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006A3D8F add esp, 0x0C
    Push(c, 0x81714Cu);  // 006A3D92 push 0x81714C
    c.ecx = c.esp + 0x1Cu;  // 006A3D97 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A3DA0);  // 006A3D9B call 0x0011EB50
    Push(c, c.ebp);  // 006A3DA0 push ebp
    Push(c, c.ebp);  // 006A3DA1 push ebp
    Push(c, c.ebp);  // 006A3DA2 push ebp
    c.eax = c.esp + 0x24u;  // 006A3DA3 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006A3DA7 push 0xD786B4C
    Push(c, c.eax);  // 006A3DAC push eax
    W8(c.esp + 0x68u, uint8_t(0xBu));  // 006A3DAD mov byte ptr [esp+0x68], 0x0B
    CallAt(c, R32(0x9221C4u), 0x006A3DB8);  // 006A3DB2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A3DB8 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006A3DBB lea ecx, [esp+0x18]
    c.esi = c.eax;  // 006A3DBF mov esi, eax
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 006A3DC1 mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x006A3DCB);  // 006A3DC6 call 0x0011D640
    Push(c, c.esi);  // 006A3DCB push esi
    CallAt(c, R32(0x922564u), 0x006A3DD2);  // 006A3DCC call [0x00922564]
    c.eax = R32(0x921F94u);  // 006A3DD2 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x7F8u);  // 006A3DD7 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0xA34u);  // 006A3DDD mov eax, [eax+0xA34]
    Push(c, c.ecx);  // 006A3DE3 push ecx
    Push(c, c.eax);  // 006A3DE4 push eax
    CallAt(c, R32(0x92268Cu), 0x006A3DEB);  // 006A3DE5 call [0x0092268C]
    Push(c, 0x40400000u);  // 006A3DEB push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006A3DF5);  // 006A3DF0 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 006A3DF5 add esp, 0x10
    Push(c, 0x817138u);  // 006A3DF8 push 0x817138
    c.ecx = c.esp + 0x1Cu;  // 006A3DFD lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A3E06);  // 006A3E01 call 0x0011EB50
    Push(c, c.ebp);  // 006A3E06 push ebp
    Push(c, c.ebp);  // 006A3E07 push ebp
    Push(c, c.ebp);  // 006A3E08 push ebp
    c.ecx = c.esp + 0x24u;  // 006A3E09 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006A3E0D push 0xD786B4C
    Push(c, c.ecx);  // 006A3E12 push ecx
    W8(c.esp + 0x68u, uint8_t(0xCu));  // 006A3E13 mov byte ptr [esp+0x68], 0x0C
    CallAt(c, R32(0x9221C4u), 0x006A3E1E);  // 006A3E18 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A3E1E add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006A3E21 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 006A3E25 mov edi, eax
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 006A3E27 mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x006A3E31);  // 006A3E2C call 0x0011D640
    Push(c, 0x7F50F0u);  // 006A3E31 push 0x7F50F0
    c.ecx = c.esp + 0x1Cu;  // 006A3E36 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A3E3F);  // 006A3E3A call 0x0011EB50
    Push(c, c.ebp);  // 006A3E3F push ebp
    W8(c.esp + 0x58u, uint8_t(0xDu));  // 006A3E40 mov byte ptr [esp+0x58], 0x0D
    Push(c, c.ebp);  // 006A3E45 push ebp
    Push(c, c.ebp);  // 006A3E46 push ebp
    c.edx = c.esp + 0x24u;  // 006A3E47 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006A3E4B push edx
    Push(c, c.edi);  // 006A3E4C push edi
    CallAt(c, R32(0x9221DCu), 0x006A3E53);  // 006A3E4D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006A3E53 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006A3E56 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 006A3E5A mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x006A3E64);  // 006A3E5F call 0x0011D640
    Push(c, c.esi);  // 006A3E64 push esi
    CallAt(c, R32(0x922540u), 0x006A3E6B);  // 006A3E65 call [0x00922540]
    Push(c, 0x3F000000u);  // 006A3E6B push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006A3E75);  // 006A3E70 call 0x0011E4F0
    Push(c, c.edi);  // 006A3E75 push edi
    CallAt(c, R32(0x922540u), 0x006A3E7C);  // 006A3E76 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 006A3E7C add esp, 0x0C
    Push(c, c.ebp);  // 006A3E7F push ebp
    c.ecx = c.esp + 0x18u;  // 006A3E80 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5D0, 0x006A3E89);  // 006A3E84 call 0x0011D5D0
    Push(c, 0x81664Cu);  // 006A3E89 push 0x81664C
    c.ecx = c.esp + 0x18u;  // 006A3E8E lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0xEu));  // 006A3E92 mov byte ptr [esp+0x58], 0x0E
    CallAt(c, 0x0011DD20, 0x006A3E9C);  // 006A3E97 call 0x0011DD20
    c.eax = R32(c.esp + 0x14u);  // 006A3E9C mov eax, [esp+0x14]
    if (c.eax != c.ebp) {  // 006A3EA2 jz 0x006A3EA9
        c.eax = c.eax + 0x6u;  // 006A3EA4 add eax, 0x06
        goto loc_006A3EAB;  // 006A3EA7 jmp 0x006A3EAB
    }
    c.eax = 0u;  // 006A3EA9 xor eax, eax
loc_006A3EAB:
    Push(c, c.eax);  // 006A3EAB push eax
    CallAt(c, R32(0x92214Cu), 0x006A3EB2);  // 006A3EAC call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006A3EB2 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006A3EB5 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 006A3EB9 mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x006A3EC3);  // 006A3EBE call 0x0011D640
    c.esi = R32(0x921F94u);  // 006A3EC3 mov esi, [0x00921F94]
    if (c.esi != c.ebp) {  // 006A3ECB jz 0x006A3ED2
        c.esi = c.esi + 0x4u;  // 006A3ECD add esi, 0x04
        goto loc_006A3ED4;  // 006A3ED0 jmp 0x006A3ED4
    }
    c.esi = 0u;  // 006A3ED2 xor esi, esi
loc_006A3ED4:
    c.eax = c.esp + 0x24u;  // 006A3ED4 lea eax, [esp+0x24]
    Push(c, 0x817120u);  // 006A3ED8 push 0x817120
    Push(c, c.eax);  // 006A3EDD push eax
    CallAt(c, 0x0011D890, 0x006A3EE3);  // 006A3EDE call 0x0011D890
    c.eax = R32(c.eax);  // 006A3EE3 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006A3EE5 mov ecx, [esi]
    Push(c, c.eax);  // 006A3EE7 push eax
    Push(c, c.ecx);  // 006A3EE8 push ecx
    CallAt(c, R32(0x9221A4u), 0x006A3EEF);  // 006A3EE9 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006A3EEF add esp, 0x10
    Push(c, 0x82DDA8u);  // 006A3EF2 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 006A3EF7 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006A3F00);  // 006A3EFB call 0x0011EB50
    SetLow8(c.ebx, 0xFu);  // 006A3F00 mov bl, 0x0F
    Push(c, 0x817114u);  // 006A3F02 push 0x817114
    c.ecx = c.esp + 0x1Cu;  // 006A3F07 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006A3F0B mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011EB50, 0x006A3F14);  // 006A3F0F call 0x0011EB50
    Push(c, c.ebp);  // 006A3F14 push ebp
    Push(c, c.ebp);  // 006A3F15 push ebp
    c.ecx = c.esp + 0x28u;  // 006A3F16 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006A3F1A push ecx
    c.edx = c.esp + 0x24u;  // 006A3F1B lea edx, [esp+0x24]
    Push(c, c.edx);  // 006A3F1F push edx
    W8(c.esp + 0x64u, uint8_t(0x10u));  // 006A3F20 mov byte ptr [esp+0x64], 0x10
    CallAt(c, R32(0x9221CCu), 0x006A3F2B);  // 006A3F25 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006A3F2B add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.ebp;  // 006A3F31 cmovz eax, ebp (flags of 006A3F2E cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x18u;  // 006A3F34 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 006A3F38 mov [esp+0x10], eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006A3F3C mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006A3F45);  // 006A3F40 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 006A3F45 lea ecx, [esp+0x20]
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 006A3F49 mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x006A3F53);  // 006A3F4E call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A3F53 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x7F8u);  // 006A3F58 mov eax, [eax+0x7F8]
    c.ecx = c.esp + 0x10u;  // 006A3F5E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006A3F62 push ecx
    Push(c, c.eax);  // 006A3F63 push eax
    CallAt(c, R32(0x922618u), 0x006A3F6A);  // 006A3F64 call [0x00922618]
    c.eax = R32(c.esp + 0x30u);  // 006A3F6A mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 006A3F6E add esp, 0x08
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006A3F73 mov byte ptr [esp+0x54], 0x02
    if (ua != ub) {  // 006A3F78 jz 0x006A3F83
        Push(c, c.eax);  // 006A3F7A push eax
        CallAt(c, 0x002F5E10, 0x006A3F80);  // 006A3F7B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A3F80 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x34u);  // 006A3F83 mov eax, [esp+0x34]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006A3F89 mov byte ptr [esp+0x54], 0x01
    if (ua != ub) {  // 006A3F8E jz 0x006A3F99
        Push(c, c.eax);  // 006A3F90 push eax
        CallAt(c, 0x002F5E10, 0x006A3F96);  // 006A3F91 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A3F96 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x40u);  // 006A3F99 mov eax, [esp+0x40]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 006A3F9F mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != ub) {  // 006A3FA7 jz 0x006A3FB2
        Push(c, c.eax);  // 006A3FA9 push eax
        CallAt(c, 0x002F5E10, 0x006A3FAF);  // 006A3FAA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A3FAF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 006A3FB2 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 006A3FB6 pop edi
    c.esi = Pop(c);  // 006A3FB7 pop esi
    c.ebp = Pop(c);  // 006A3FB8 pop ebp
    W32(c.fs_base, c.ecx);  // 006A3FB9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A3FC0 pop ebx
    c.esp = c.esp + 0x48u;  // 006A3FC1 add esp, 0x48
    return Ret(c);  // 006A3FC4 ret
}

// BroLvl_omaha_beach_LciBeachedFallguys_WaitOnObjectLoop_6A4F40 (006A4F40): the texts raft, tag_origin, Raft, lci_beached, lcibeach, omaha_beach_zone02, omaha_beach_zone06, script_model, c_1stInffall_Multi_2E, fallguy, shotsoldier, script_origin, OMA_E03b_L, OMA_E03b_R, oma_ev3b, default, fake_mg, impact_flesh, event3_raft_done; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, Scr_WaitOnObject, Scr_WaitTill, Scr_GetArgStrings, DynArray_Resize, Scr_Wait, Scr_HashName, BroScr_PutGunInHand, Scr_Free; the script interface's 0x9221C4, 0x92261C, 0x922C44, 0x922B20, 0x9227F4, 0x922500, 0x922494, 0x9224A4, 0x9222F0, 0x922674, 0x9221E8, 0x922A30, 0x92290C, 0x922A78, 0x922624, 0x922A34, 0x9221EC, 0x922928, 0x92216C, 0x9221DC, 0x9221A4, 0x922540; a loop; an SEH frame
void BroLvl_omaha_beach_LciBeachedFallguys_WaitOnObjectLoop_6A4F40(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006A4F40 push 0xFFFFFFFF
    Push(c, 0x35CC54u);  // 006A4F42 push 0x35CC54
    c.eax = R32(c.fs_base);  // 006A4F47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A4F4D push eax
    W32(c.fs_base, c.esp);  // 006A4F4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 006A4F55 sub esp, 0x58
    Push(c, c.ebx);  // 006A4F58 push ebx
    Push(c, c.ebp);  // 006A4F59 push ebp
    Push(c, c.esi);  // 006A4F5A push esi
    Push(c, c.edi);  // 006A4F5B push edi
    Push(c, 0x815EC8u);  // 006A4F5C push 0x815EC8
    c.ecx = c.esp + 0x1Cu;  // 006A4F61 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A4F6A);  // 006A4F65 call 0x0011EB50
    Push(c, 0x0u);  // 006A4F6A push 0x00
    Push(c, 0x0u);  // 006A4F6C push 0x00
    Push(c, 0x0u);  // 006A4F6E push 0x00
    c.eax = c.esp + 0x24u;  // 006A4F70 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006A4F74 push 0xD786B4C
    Push(c, c.eax);  // 006A4F79 push eax
    W32(c.esp + 0x84u, 0x0u);  // 006A4F7A mov dword ptr [esp+0x84], 0x00
    CallAt(c, R32(0x9221C4u), 0x006A4F8B);  // 006A4F85 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006A4F8B or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006A4F8E add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006A4F91 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 006A4F95 mov edi, eax
    W32(c.esp + 0x70u, c.esi);  // 006A4F97 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A4FA0);  // 006A4F9B call 0x0011D640
    Push(c, 0x832B04u);  // 006A4FA0 push 0x832B04
    c.ecx = c.esp + 0x1Cu;  // 006A4FA5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A4FAE);  // 006A4FA9 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 006A4FAE movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x18u;  // 006A4FB6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006A4FBA push ecx
    c.edx = c.esp + 0x3Cu;  // 006A4FBB lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006A4FBF push edx
    Push(c, c.edi);  // 006A4FC0 push edi
    W32(c.esp + 0x7Cu, 0x1u);  // 006A4FC1 mov dword ptr [esp+0x7C], 0x01
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006A4FC9 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006A4FCF movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006A4FD5 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x006A4FE1);  // 006A4FDB call [0x0092261C]
    c.ecx = R32(c.esp + 0x48u);  // 006A4FE1 mov ecx, [esp+0x48]
    c.eax = R32(c.esp + 0x44u);  // 006A4FE5 mov eax, [esp+0x44]
    c.edx = R32(c.esp + 0x4Cu);  // 006A4FE9 mov edx, [esp+0x4C]
    W32(c.esp + 0x54u, c.ecx);  // 006A4FED mov [esp+0x54], ecx
    c.esp = c.esp + 0xCu;  // 006A4FF1 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 006A4FF4 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.eax);  // 006A4FF8 mov [esp+0x44], eax
    W32(c.esp + 0x4Cu, c.edx);  // 006A4FFC mov [esp+0x4C], edx
    W32(c.esp + 0x70u, c.esi);  // 006A5000 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A5009);  // 006A5004 call 0x0011D640
    Push(c, 0x817360u);  // 006A5009 push 0x817360
    c.ecx = c.esp + 0x1Cu;  // 006A500E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A5017);  // 006A5012 call 0x0011EB50
    Push(c, c.ecx);  // 006A5017 push ecx
    c.eax = c.esp + 0x1Cu;  // 006A5018 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 006A501C mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006A501E mov [esp+0x2C], esp
    Push(c, c.eax);  // 006A5022 push eax
    W32(c.esp + 0x78u, 0x2u);  // 006A5023 mov dword ptr [esp+0x78], 0x02
    CallAt(c, 0x0011D5E0, 0x006A5030);  // 006A502B call 0x0011D5E0
    Push(c, c.edi);  // 006A5030 push edi
    CallAt(c, R32(0x922C44u), 0x006A5037);  // 006A5031 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006A5037 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006A503A lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, c.esi);  // 006A503E mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A5047);  // 006A5042 call 0x0011D640
    Push(c, 0x817354u);  // 006A5047 push 0x817354
    c.ecx = c.esp + 0x1Cu;  // 006A504C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A5055);  // 006A5050 call 0x0011EB50
    Push(c, 0x0u);  // 006A5055 push 0x00
    Push(c, 0x0u);  // 006A5057 push 0x00
    Push(c, 0x0u);  // 006A5059 push 0x00
    c.ecx = c.esp + 0x24u;  // 006A505B lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006A505F push 0xD786B4C
    Push(c, c.ecx);  // 006A5064 push ecx
    W32(c.esp + 0x84u, 0x3u);  // 006A5065 mov dword ptr [esp+0x84], 0x03
    CallAt(c, R32(0x9221C4u), 0x006A5076);  // 006A5070 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A5076 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006A5079 lea ecx, [esp+0x18]
    c.ebx = c.eax;  // 006A507D mov ebx, eax
    W32(c.esp + 0x70u, c.esi);  // 006A507F mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A5088);  // 006A5083 call 0x0011D640
    Push(c, 0x817348u);  // 006A5088 push 0x817348
    c.ecx = c.esp + 0x1Cu;  // 006A508D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A5096);  // 006A5091 call 0x0011EB50
    Push(c, c.ecx);  // 006A5096 push ecx
    c.edx = c.esp + 0x1Cu;  // 006A5097 lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 006A509B mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006A509D mov [esp+0x2C], esp
    Push(c, c.edx);  // 006A50A1 push edx
    W32(c.esp + 0x78u, 0x4u);  // 006A50A2 mov dword ptr [esp+0x78], 0x04
    CallAt(c, 0x0011D5E0, 0x006A50AF);  // 006A50AA call 0x0011D5E0
    Push(c, c.ebx);  // 006A50AF push ebx
    CallAt(c, R32(0x922C44u), 0x006A50B6);  // 006A50B0 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006A50B6 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006A50B9 lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, c.esi);  // 006A50BD mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A50C6);  // 006A50C1 call 0x0011D640
    c.eax = c.esp + 0x50u;  // 006A50C6 lea eax, [esp+0x50]
    Push(c, c.edi);  // 006A50CA push edi
    Push(c, c.eax);  // 006A50CB push eax
    CallAt(c, R32(0x922B20u), 0x006A50D2);  // 006A50CC call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A50D2 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 006A50D4 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A50D8 mov edx, [eax+0x04]
    c.ecx = R32(0x921F94u);  // 006A50DB mov ecx, [0x00921F94]
    W32(c.esp + 0x44u, c.edx);  // 006A50E1 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 006A50E5 mov eax, [eax+0x08]
    c.edx = c.esp + 0x40u;  // 006A50E8 lea edx, [esp+0x40]
    W32(c.esp + 0x48u, c.eax);  // 006A50EC mov [esp+0x48], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 006A50F0 mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 006A50F6 push edx
    Push(c, c.eax);  // 006A50F7 push eax
    CallAt(c, R32(0x9227F4u), 0x006A50FE);  // 006A50F8 call [0x009227F4]
    c.esp = c.esp + 0x10u;  // 006A50FE add esp, 0x10
    Push(c, 0x832B04u);  // 006A5101 push 0x832B04
    c.ecx = c.esp + 0x1Cu;  // 006A5106 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A510F);  // 006A510A call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006A510F xorps xmm0, xmm0
    c.eax = R32(0x921F94u);  // 006A5112 mov eax, [0x00921F94]
    c.ecx = c.esp + 0x38u;  // 006A5117 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006A511B push ecx
    c.edx = c.esp + 0x1Cu;  // 006A511C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006A5120 push edx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006A5121 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006A5127 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006A512D movss [esp+0x48], xmm0
    c.eax = R32(c.eax + 0x7F8u);  // 006A5133 mov eax, [eax+0x7F8]
    Push(c, c.edi);  // 006A5139 push edi
    Push(c, c.eax);  // 006A513A push eax
    W32(c.esp + 0x80u, 0x5u);  // 006A513B mov dword ptr [esp+0x80], 0x05
    CallAt(c, R32(0x922500u), 0x006A514C);  // 006A5146 call [0x00922500]
    c.esp = c.esp + 0x10u;  // 006A514C add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006A514F lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, c.esi);  // 006A5153 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A515C);  // 006A5157 call 0x0011D640
    Push(c, 0x817334u);  // 006A515C push 0x817334
    c.ecx = c.esp + 0x1Cu;  // 006A5161 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A516A);  // 006A5165 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 006A516A lea eax, [esp+0x18]
    Push(c, c.eax);  // 006A516E push eax
    W32(c.esp + 0x74u, 0x6u);  // 006A516F mov dword ptr [esp+0x74], 0x06
    CallAt(c, R32(0x922494u), 0x006A517D);  // 006A5177 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006A517D add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 006A5180 lea ecx, [esp+0x18]
    c.ebx = c.eax;  // 006A5184 mov ebx, eax
    W32(c.esp + 0x70u, c.esi);  // 006A5186 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A518F);  // 006A518A call 0x0011D640
    Push(c, 0xBF800000u);  // 006A518F push 0xBF800000
    Push(c, c.ebx);  // 006A5194 push ebx
    CallAt(c, R32(0x9224A4u), 0x006A519B);  // 006A5195 call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 006A519B add esp, 0x08
    Push(c, 0x816AECu);  // 006A519E push 0x816AEC
    c.ecx = c.esp + 0x1Cu;  // 006A51A3 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A51AC);  // 006A51A7 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 006A51AC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006A51B0 push ecx
    W32(c.esp + 0x74u, 0x7u);  // 006A51B1 mov dword ptr [esp+0x74], 0x07
    CallAt(c, R32(0x922494u), 0x006A51BF);  // 006A51B9 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006A51BF add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 006A51C2 lea ecx, [esp+0x18]
    c.ebx = c.eax;  // 006A51C6 mov ebx, eax
    W32(c.esp + 0x70u, c.esi);  // 006A51C8 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A51D1);  // 006A51CC call 0x0011D640
    Push(c, 0x0u);  // 006A51D1 push 0x00
    Push(c, c.ebx);  // 006A51D3 push ebx
    CallAt(c, R32(0x9224A4u), 0x006A51DA);  // 006A51D4 call [0x009224A4]
    Push(c, c.ebx);  // 006A51DA push ebx
    CallAt(c, 0x0011E780, 0x006A51E0);  // 006A51DB call 0x0011E780
    c.esp = c.esp + 0xCu;  // 006A51E0 add esp, 0x0C
    Push(c, 0x83AB98u);  // 006A51E3 push 0x83AB98
    c.ecx = c.esp + 0x1Cu;  // 006A51E8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A51F1);  // 006A51EC call 0x0011EB50
    Push(c, 0x0u);  // 006A51F1 push 0x00
    c.edx = c.esp + 0x48u;  // 006A51F3 lea edx, [esp+0x48]
    Push(c, c.edx);  // 006A51F7 push edx
    c.eax = c.esp + 0x20u;  // 006A51F8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006A51FC push eax
    W32(c.esp + 0x7Cu, 0x8u);  // 006A51FD mov dword ptr [esp+0x7C], 0x08
    CallAt(c, R32(0x9222F0u), 0x006A520B);  // 006A5205 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006A520B add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 006A520E lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 006A5212 mov ebp, eax
    W32(c.esp + 0x70u, c.esi);  // 006A5214 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A521D);  // 006A5218 call 0x0011D640
    Push(c, 0x816B30u);  // 006A521D push 0x816B30
    c.ecx = c.esp + 0x1Cu;  // 006A5222 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A522B);  // 006A5226 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 006A522B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006A522F push ecx
    Push(c, c.ebp);  // 006A5230 push ebp
    W32(c.esp + 0x78u, 0x9u);  // 006A5231 mov dword ptr [esp+0x78], 0x09
    CallAt(c, R32(0x922674u), 0x006A523F);  // 006A5239 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 006A523F add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006A5242 lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, c.esi);  // 006A5246 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A524F);  // 006A524A call 0x0011D640
    Push(c, 0x81732Cu);  // 006A524F push 0x81732C
    c.ecx = c.esp + 0x1Cu;  // 006A5254 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A525D);  // 006A5258 call 0x0011EB50
    Push(c, c.ecx);  // 006A525D push ecx
    c.edx = c.esp + 0x1Cu;  // 006A525E lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 006A5262 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006A5264 mov [esp+0x2C], esp
    Push(c, c.edx);  // 006A5268 push edx
    W32(c.esp + 0x78u, 0xAu);  // 006A5269 mov dword ptr [esp+0x78], 0x0A
    CallAt(c, 0x0011D5E0, 0x006A5276);  // 006A5271 call 0x0011D5E0
    Push(c, c.ebp);  // 006A5276 push ebp
    CallAt(c, R32(0x922C44u), 0x006A527D);  // 006A5277 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006A527D add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006A5280 lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, c.esi);  // 006A5284 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A528D);  // 006A5288 call 0x0011D640
    Push(c, 0x83AB98u);  // 006A528D push 0x83AB98
    c.ecx = c.esp + 0x1Cu;  // 006A5292 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A529B);  // 006A5296 call 0x0011EB50
    Push(c, 0x0u);  // 006A529B push 0x00
    c.eax = c.esp + 0x48u;  // 006A529D lea eax, [esp+0x48]
    Push(c, c.eax);  // 006A52A1 push eax
    c.ecx = c.esp + 0x20u;  // 006A52A2 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006A52A6 push ecx
    W32(c.esp + 0x7Cu, 0xBu);  // 006A52A7 mov dword ptr [esp+0x7C], 0x0B
    CallAt(c, R32(0x9222F0u), 0x006A52B5);  // 006A52AF call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006A52B5 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 006A52B8 lea ecx, [esp+0x18]
    c.ebx = c.eax;  // 006A52BC mov ebx, eax
    W32(c.esp + 0x70u, c.esi);  // 006A52BE mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A52C7);  // 006A52C2 call 0x0011D640
    Push(c, 0x816B30u);  // 006A52C7 push 0x816B30
    c.ecx = c.esp + 0x1Cu;  // 006A52CC lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A52D5);  // 006A52D0 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 006A52D5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A52D9 push edx
    W32(c.esp + 0x74u, 0xCu);  // 006A52DA mov dword ptr [esp+0x74], 0x0C
    Push(c, c.ebx);  // 006A52E2 push ebx
    CallAt(c, R32(0x922674u), 0x006A52E9);  // 006A52E3 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 006A52E9 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006A52EC lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, c.esi);  // 006A52F0 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A52F9);  // 006A52F4 call 0x0011D640
    Push(c, 0x817320u);  // 006A52F9 push 0x817320
    c.ecx = c.esp + 0x1Cu;  // 006A52FE lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A5307);  // 006A5302 call 0x0011EB50
    Push(c, c.ecx);  // 006A5307 push ecx
    c.eax = c.esp + 0x1Cu;  // 006A5308 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 006A530C mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006A530E mov [esp+0x2C], esp
    Push(c, c.eax);  // 006A5312 push eax
    W32(c.esp + 0x78u, 0xDu);  // 006A5313 mov dword ptr [esp+0x78], 0x0D
    CallAt(c, 0x0011D5E0, 0x006A5320);  // 006A531B call 0x0011D5E0
    Push(c, c.ebx);  // 006A5320 push ebx
    CallAt(c, R32(0x922C44u), 0x006A5327);  // 006A5321 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006A5327 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006A532A lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, c.esi);  // 006A532E mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A5337);  // 006A5332 call 0x0011D640
    Push(c, 0x83AB88u);  // 006A5337 push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 006A533C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A5345);  // 006A5340 call 0x0011EB50
    c.ecx = R32(0x921FA8u);  // 006A5345 mov ecx, [0x00921FA8]
    Push(c, c.ecx);  // 006A534B push ecx
    c.edx = c.esp + 0x60u;  // 006A534C lea edx, [esp+0x60]
    Push(c, c.edx);  // 006A5350 push edx
    W32(c.esp + 0x78u, 0xEu);  // 006A5351 mov dword ptr [esp+0x78], 0x0E
    CallAt(c, R32(0x922B20u), 0x006A535F);  // 006A5359 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A535F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006A5361 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A5364 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.ecx);  // 006A5367 mov [esp+0x40], ecx
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 006A536B movss xmm2, dword ptr [esp+0x40]
    W32(c.esp + 0x44u, c.edx);  // 006A5371 mov [esp+0x44], edx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 006A5375 movss xmm1, dword ptr [esp+0x44]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x7E5BF0u);  // 006A537B subss xmm1, [0x007E5BF0]
    Push(c, 0x0u);  // 006A5383 push 0x00
    c.ecx = c.esp + 0x5Cu;  // 006A5385 lea ecx, [esp+0x5C]
    W32(c.esp + 0x4Cu, c.eax);  // 006A5389 mov [esp+0x4C], eax
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 006A538D movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 006A5393 addss xmm0, [0x0083EB3C]
    Push(c, c.ecx);  // 006A539B push ecx
    c.edx = c.esp + 0x28u;  // 006A539C lea edx, [esp+0x28]
    Push(c, c.edx);  // 006A53A0 push edx
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 006A53A1 movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 006A53A7 movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006A53AD movss [esp+0x6C], xmm0
    CallAt(c, R32(0x9222F0u), 0x006A53B9);  // 006A53B3 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006A53B9 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006A53BC lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 006A53C0 mov [esp+0x14], eax
    W32(c.esp + 0x70u, c.esi);  // 006A53C4 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A53CD);  // 006A53C8 call 0x0011D640
    Push(c, 0x83AB88u);  // 006A53CD push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 006A53D2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A53DB);  // 006A53D6 call 0x0011EB50
    c.eax = R32(0x921FA8u);  // 006A53DB mov eax, [0x00921FA8]
    Push(c, c.eax);  // 006A53E0 push eax
    c.ecx = c.esp + 0x60u;  // 006A53E1 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 006A53E5 push ecx
    W32(c.esp + 0x78u, 0xFu);  // 006A53E6 mov dword ptr [esp+0x78], 0x0F
    CallAt(c, R32(0x922B20u), 0x006A53F4);  // 006A53EE call [0x00922B20]
    c.edx = R32(c.eax);  // 006A53F4 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006A53F6 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 006A53F9 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 006A53FD mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 006A5400 movss xmm2, dword ptr [esp+0x40]
    W32(c.esp + 0x44u, c.ecx);  // 006A5406 mov [esp+0x44], ecx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 006A540A movss xmm1, dword ptr [esp+0x44]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x7E5BF0u));  // 006A5410 addss xmm1, [0x007E5BF0]
    W32(c.esp + 0x48u, c.edx);  // 006A5418 mov [esp+0x48], edx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 006A541C movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 006A5422 addss xmm0, [0x0083EB3C]
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 006A542A movss [esp+0x58], xmm2
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 006A5430 movss [esp+0x5C], xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006A5436 movss [esp+0x60], xmm0
    Push(c, 0x0u);  // 006A543C push 0x00
    c.eax = c.esp + 0x5Cu;  // 006A543E lea eax, [esp+0x5C]
    Push(c, c.eax);  // 006A5442 push eax
    c.ecx = c.esp + 0x20u;  // 006A5443 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006A5447 push ecx
    CallAt(c, R32(0x9222F0u), 0x006A544E);  // 006A5448 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006A544E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A5451 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 006A5455 mov [esp+0x18], eax
    W32(c.esp + 0x70u, c.esi);  // 006A5459 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A5462);  // 006A545D call 0x0011D640
    Push(c, 0x817314u);  // 006A5462 push 0x817314
    c.ecx = c.esp + 0x14u;  // 006A5467 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A5470);  // 006A546B call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 006A5470 mov eax, [esp+0x14]
    Push(c, 0x0u);  // 006A5474 push 0x00
    Push(c, 0x25635B90u);  // 006A5476 push 0x25635B90
    c.edx = c.esp + 0x18u;  // 006A547B lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A547F push edx
    Push(c, c.eax);  // 006A5480 push eax
    W32(c.esp + 0x80u, 0x10u);  // 006A5481 mov dword ptr [esp+0x80], 0x10
    CallAt(c, R32(0x9221E8u), 0x006A5492);  // 006A548C call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 006A5492 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A5495 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.eax);  // 006A5499 mov [esp+0x24], eax
    W32(c.esp + 0x70u, c.esi);  // 006A549D mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A54A6);  // 006A54A1 call 0x0011D640
    c.eax = 0x25635B90u;  // 006A54A6 mov eax, 0x25635B90
    Push(c, c.eax);  // 006A54AB push eax
    Push(c, c.ecx);  // 006A54AC push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 006A54AD mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 006A54B1 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006A54B3 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 006A54B7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006A54BE);  // 006A54B9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006A54BE add esp, 0x08
    Push(c, 0x817308u);  // 006A54C1 push 0x817308
    c.ecx = c.esp + 0x14u;  // 006A54C6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A54CF);  // 006A54CA call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 006A54CF mov eax, [esp+0x18]
    Push(c, 0x0u);  // 006A54D3 push 0x00
    Push(c, 0x25635B90u);  // 006A54D5 push 0x25635B90
    c.edx = c.esp + 0x18u;  // 006A54DA lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A54DE push edx
    Push(c, c.eax);  // 006A54DF push eax
    W32(c.esp + 0x80u, 0x11u);  // 006A54E0 mov dword ptr [esp+0x80], 0x11
    CallAt(c, R32(0x9221E8u), 0x006A54F1);  // 006A54EB call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 006A54F1 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A54F4 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.eax);  // 006A54F8 mov [esp+0x28], eax
    W32(c.esp + 0x70u, c.esi);  // 006A54FC mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A5505);  // 006A5500 call 0x0011D640
    c.eax = 0x25635B90u;  // 006A5505 mov eax, 0x25635B90
    Push(c, c.eax);  // 006A550A push eax
    Push(c, c.ecx);  // 006A550B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 006A550C mov ecx, [esp+0x20]
    c.eax = c.esp;  // 006A5510 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006A5512 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006A5516 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006A551D);  // 006A5518 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006A551D add esp, 0x08
    Push(c, 0x8172FCu);  // 006A5520 push 0x8172FC
    c.ecx = c.esp + 0x14u;  // 006A5525 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A552E);  // 006A5529 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 006A552E mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x70u, 0x12u);  // 006A5534 mov dword ptr [esp+0x70], 0x12
    if (ua != 0) {  // 006A553C jz 0x006A5543
        c.eax = c.eax + 0x6u;  // 006A553E add eax, 0x06
        goto loc_006A5545;  // 006A5541 jmp 0x006A5545
    }
    c.eax = 0u;  // 006A5543 xor eax, eax
loc_006A5545:
    Push(c, 0x1u);  // 006A5545 push 0x01
    Push(c, 0x0u);  // 006A5547 push 0x00
    Push(c, 0x0u);  // 006A5549 push 0x00
    Push(c, 0x1B79B3DFu);  // 006A554B push 0x1B79B3DF
    Push(c, c.eax);  // 006A5550 push eax
    CallAt(c, R32(0x922A30u), 0x006A5557);  // 006A5551 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 006A5557 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A555A lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 006A555E mov [esp+0x20], eax
    W32(c.esp + 0x70u, c.esi);  // 006A5562 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A556B);  // 006A5566 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A556B mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006A5572 jz 0x006A5579
        c.ecx = c.eax + 0x4u;  // 006A5574 lea ecx, [eax+0x04]
        goto loc_006A557B;  // 006A5577 jmp 0x006A557B
    }
    c.ecx = 0u;  // 006A5579 xor ecx, ecx
loc_006A557B:
    c.edx = R32(c.ecx);  // 006A557B mov edx, [ecx]
    c.eax = 0x1B79B3DFu;  // 006A557D mov eax, 0x1B79B3DF
    Push(c, c.eax);  // 006A5582 push eax
    Push(c, c.ecx);  // 006A5583 push ecx
    c.eax = c.esp;  // 006A5584 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006A5586 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 006A558A mov [eax], edx
    CallAt(c, 0x0011E570, 0x006A5591);  // 006A558C call 0x0011E570
    c.eax = R32(0x921F94u);  // 006A5591 mov eax, [0x00921F94]
    c.eax = c.eax + 0x2E0u;  // 006A5596 add eax, 0x2E0
    Push(c, 0x40000000u);  // 006A559B push 0x40000000
    Push(c, c.eax);  // 006A55A0 push eax
    CallAt(c, R32(0x92290Cu), 0x006A55A7);  // 006A55A1 call [0x0092290C]
    c.eax = R32(0x921F94u);  // 006A55A7 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x2E0u);  // 006A55AC mov ecx, [eax+0x2E0]
    Push(c, 0x0u);  // 006A55B2 push 0x00
    Push(c, c.ecx);  // 006A55B4 push ecx
    CallAt(c, R32(0x922A78u), 0x006A55BB);  // 006A55B5 call [0x00922A78]
    c.esp = c.esp + 0x18u;  // 006A55BB add esp, 0x18
    Push(c, 0x831F70u);  // 006A55BE push 0x831F70
    c.ecx = c.esp + 0x14u;  // 006A55C3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A55CC);  // 006A55C7 call 0x0011EB50
    c.eax = R32(0x921FA8u);  // 006A55CC mov eax, [0x00921FA8]
    Push(c, 0x41A00000u);  // 006A55D1 push 0x41A00000
    c.edx = c.esp + 0x14u;  // 006A55D6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006A55DA push edx
    Push(c, c.eax);  // 006A55DB push eax
    W32(c.esp + 0x7Cu, 0x13u);  // 006A55DC mov dword ptr [esp+0x7C], 0x13
    CallAt(c, R32(0x922624u), 0x006A55EA);  // 006A55E4 call [0x00922624]
    c.esp = c.esp + 0xCu;  // 006A55EA add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006A55ED lea ecx, [esp+0x10]
    W32(c.esp + 0x70u, c.esi);  // 006A55F1 mov [esp+0x70], esi
    CallAt(c, 0x0011D640, 0x006A55FA);  // 006A55F5 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 006A55FA mov ecx, [esp+0x20]
    Push(c, 0x0u);  // 006A55FE push 0x00
    Push(c, 0xC6CC371Fu);  // 006A5600 push 0xC6CC371F
    Push(c, c.ecx);  // 006A5605 push ecx
    CallAt(c, R32(0x922A34u), 0x006A560C);  // 006A5606 call [0x00922A34]
    c.edx = R32(c.esp + 0x30u);  // 006A560C mov edx, [esp+0x30]
    Push(c, c.edx);  // 006A5610 push edx
    CallAt(c, R32(0x9221ECu), 0x006A5617);  // 006A5611 call [0x009221EC]
    c.eax = R32(c.esp + 0x38u);  // 006A5617 mov eax, [esp+0x38]
    Push(c, c.eax);  // 006A561B push eax
    CallAt(c, R32(0x9221ECu), 0x006A5622);  // 006A561C call [0x009221EC]
    Push(c, 0xCu);  // 006A5622 push 0x0C
    CallAt(c, R32(0x922928u), 0x006A562A);  // 006A5624 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 006A562A add esp, 0x18
    if (c.eax != 0) {  // 006A562F jz 0x006A5643
        W32(c.eax, 0x7F5BA0u);  // 006A5631 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x695EE0u);  // 006A5637 mov dword ptr [eax+0x04], 0x695EE0
        W32(c.eax + 0x8u, c.ebp);  // 006A563E mov [eax+0x08], ebp
        goto loc_006A5645;  // 006A5641 jmp 0x006A5645
    }
    c.eax = 0u;  // 006A5643 xor eax, eax
loc_006A5645:
    Push(c, 0x0u);  // 006A5645 push 0x00
    Push(c, c.eax);  // 006A5647 push eax
    Push(c, c.ebp);  // 006A5648 push ebp
    Push(c, 0x0u);  // 006A5649 push 0x00
    Push(c, 0x0u);  // 006A564B push 0x00
    Push(c, 0x0u);  // 006A564D push 0x00
    CallAt(c, R32(0x92216Cu), 0x006A5655);  // 006A564F call [0x0092216C]
    c.eax = 0u;  // 006A5655 xor eax, eax
    c.esp = c.esp + 0x18u;  // 006A5657 add esp, 0x18
    W32(c.esp + 0x2Cu, c.eax);  // 006A565A mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.eax);  // 006A565E mov [esp+0x30], eax
    W32(c.esp + 0x34u, c.eax);  // 006A5662 mov [esp+0x34], eax
    Push(c, 0x8172F4u);  // 006A5666 push 0x8172F4
    c.ecx = c.esp + 0x14u;  // 006A566B lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, 0x14u);  // 006A566F mov dword ptr [esp+0x74], 0x14
    CallAt(c, 0x0011EB50, 0x006A567C);  // 006A5677 call 0x0011EB50
    Push(c, 0x0u);  // 006A567C push 0x00
    c.ecx = c.esp + 0x30u;  // 006A567E lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006A5682 push ecx
    c.eax = 0xD786B4Cu;  // 006A5683 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006A5688 push eax
    c.edx = c.esp + 0x1Cu;  // 006A5689 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006A568D push edx
    W8(c.esp + 0x80u, uint8_t(0x15u));  // 006A568E mov byte ptr [esp+0x80], 0x15
    CallAt(c, 0x0011F5D0, 0x006A569B);  // 006A5696 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A569B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A569E lea ecx, [esp+0x10]
    W8(c.esp + 0x70u, uint8_t(0x14u));  // 006A56A2 mov byte ptr [esp+0x70], 0x14
    CallAt(c, 0x0011D640, 0x006A56AC);  // 006A56A7 call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 006A56AC mov eax, [esp+0x34]
    c.ecx = 0u;  // 006A56B0 xor ecx, ecx
    c.edx = 0u;  // 006A56B2 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006A56B6 setnle dl
    W32(c.esp + 0x10u, c.ecx);  // 006A56B9 mov [esp+0x10], ecx
    if (c.edx == 0) goto loc_006A575B;  // 006A56BF jz 0x006A575B
    goto loc_006A56D0;  // 006A56C5 jmp 0x006A56D0
loc_006A56C7:
    c.ecx = R32(c.esp + 0x10u);  // 006A56C7 mov ecx, [esp+0x10]
    goto loc_006A56D0;  // 006A56CB jmp 0x006A56D0
loc_006A56D0:
    if (c.ecx < c.eax) {  // 006A56D2 jnb 0x006A56DD
        c.eax = R32(c.esp + 0x2Cu);  // 006A56D4 mov eax, [esp+0x2C]
        c.eax = c.eax + c.ecx * 4;  // 006A56D8 lea eax, [eax+ecx*4]
        goto loc_006A56F9;  // 006A56DB jmp 0x006A56F9
    }
    c.eax = c.ecx + 0x1u;  // 006A56DD lea eax, [ecx+0x01]
    c.ecx = c.eax + 0x3u;  // 006A56E0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006A56E3 push ecx
    Push(c, c.eax);  // 006A56E4 push eax
    c.ecx = c.esp + 0x34u;  // 006A56E5 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006A56EE);  // 006A56E9 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006A56EE mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x10u);  // 006A56F2 mov eax, [esp+0x10]
    c.eax = c.edx + c.eax * 4;  // 006A56F6 lea eax, [edx+eax*4]
loc_006A56F9:
    c.ecx = R32(c.eax);  // 006A56F9 mov ecx, [eax]
    Push(c, 0xCu);  // 006A56FB push 0x0C
    W32(c.esp + 0x20u, c.ecx);  // 006A56FD mov [esp+0x20], ecx
    CallAt(c, R32(0x922928u), 0x006A5707);  // 006A5701 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A5707 add esp, 0x04
    if (c.eax != 0) {  // 006A570C jz 0x006A5724
        c.edx = R32(c.esp + 0x1Cu);  // 006A570E mov edx, [esp+0x1C]
        W32(c.eax, 0x7F5BA0u);  // 006A5712 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x696080u);  // 006A5718 mov dword ptr [eax+0x04], 0x696080
        W32(c.eax + 0x8u, c.edx);  // 006A571F mov [eax+0x08], edx
        goto loc_006A5726;  // 006A5722 jmp 0x006A5726
    }
    c.eax = 0u;  // 006A5724 xor eax, eax
loc_006A5726:
    Push(c, 0x0u);  // 006A5726 push 0x00
    Push(c, c.eax);  // 006A5728 push eax
    c.eax = R32(c.esp + 0x24u);  // 006A5729 mov eax, [esp+0x24]
    Push(c, c.eax);  // 006A572D push eax
    Push(c, 0x0u);  // 006A572E push 0x00
    Push(c, 0x0u);  // 006A5730 push 0x00
    Push(c, 0x0u);  // 006A5732 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006A573A);  // 006A5734 call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 006A573A mov ecx, [esp+0x28]
    c.eax = R32(c.esp + 0x4Cu);  // 006A573E mov eax, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 006A5742 add esp, 0x18
    c.ecx = c.ecx + 1u;  // 006A5745 inc ecx
    c.edx = 0u;  // 006A5746 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006A574A setl dl
    W32(c.esp + 0x10u, c.ecx);  // 006A574D mov [esp+0x10], ecx
    c.ecx = c.edx;  // 006A5751 mov ecx, edx
    if (c.ecx != 0) goto loc_006A56C7;  // 006A5755 jnz 0x006A56C7
loc_006A575B:
    c.eax = 0x32AA25u;  // 006A575B mov eax, 0x32AA25
    Push(c, c.eax);  // 006A5760 push eax
    Push(c, c.ecx);  // 006A5761 push ecx
    c.eax = c.esp;  // 006A5762 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006A5764 mov [esp+0x30], esp
    W32(c.eax, c.ebp);  // 006A5768 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x006A576F);  // 006A576A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006A576F add esp, 0x08
    Push(c, 0x7F92ACu);  // 006A5772 push 0x7F92AC
    c.ecx = c.esp + 0x20u;  // 006A5777 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006A5780);  // 006A577B call 0x0011EB50
    Push(c, 0x0u);  // 006A5780 push 0x00
    Push(c, 0x0u);  // 006A5782 push 0x00
    Push(c, 0x0u);  // 006A5784 push 0x00
    c.eax = c.esp + 0x28u;  // 006A5786 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006A578A push eax
    Push(c, c.ebx);  // 006A578B push ebx
    W8(c.esp + 0x84u, uint8_t(0x16u));  // 006A578C mov byte ptr [esp+0x84], 0x16
    CallAt(c, R32(0x9221DCu), 0x006A579A);  // 006A5794 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006A579A add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006A579D lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x14u));  // 006A57A1 mov byte ptr [esp+0x70], 0x14
    CallAt(c, 0x0011D640, 0x006A57AB);  // 006A57A6 call 0x0011D640
    Push(c, 0x3F000000u);  // 006A57AB push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006A57B5);  // 006A57B0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006A57B5 add esp, 0x04
    Push(c, 0x7F92ACu);  // 006A57B8 push 0x7F92AC
    c.ecx = c.esp + 0x20u;  // 006A57BD lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006A57C6);  // 006A57C1 call 0x0011EB50
    Push(c, 0x0u);  // 006A57C6 push 0x00
    Push(c, 0x0u);  // 006A57C8 push 0x00
    Push(c, 0x0u);  // 006A57CA push 0x00
    c.ecx = c.esp + 0x28u;  // 006A57CC lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006A57D0 push ecx
    Push(c, c.ebx);  // 006A57D1 push ebx
    W8(c.esp + 0x84u, uint8_t(0x17u));  // 006A57D2 mov byte ptr [esp+0x84], 0x17
    CallAt(c, R32(0x9221DCu), 0x006A57E0);  // 006A57DA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006A57E0 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006A57E3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x14u));  // 006A57E7 mov byte ptr [esp+0x70], 0x14
    CallAt(c, 0x0011D640, 0x006A57F1);  // 006A57EC call 0x0011D640
    c.eax = 0x3288E5u;  // 006A57F1 mov eax, 0x3288E5
    Push(c, c.eax);  // 006A57F6 push eax
    Push(c, c.ecx);  // 006A57F7 push ecx
    c.eax = c.esp;  // 006A57F8 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006A57FA mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 006A57FE mov [eax], edi
    CallAt(c, 0x0011E570, 0x006A5805);  // 006A5800 call 0x0011E570
    c.eax = R32(0x921F94u);  // 006A5805 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006A580A add esp, 0x08
    if (c.eax != 0) {  // 006A580F jz 0x006A5816
        c.eax = c.eax + 0x4u;  // 006A5811 add eax, 0x04
        goto loc_006A5818;  // 006A5814 jmp 0x006A5818
    }
    c.eax = 0u;  // 006A5816 xor eax, eax
loc_006A5818:
    c.edi = R32(c.eax);  // 006A5818 mov edi, [eax]
    Push(c, 0xCu);  // 006A581A push 0x0C
    CallAt(c, R32(0x922928u), 0x006A5822);  // 006A581C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A5822 add esp, 0x04
    if (c.eax != 0) {  // 006A5827 jz 0x006A583B
        W32(c.eax, 0x7F5BA0u);  // 006A5829 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6963B0u);  // 006A582F mov dword ptr [eax+0x04], 0x6963B0
        W32(c.eax + 0x8u, c.edi);  // 006A5836 mov [eax+0x08], edi
        goto loc_006A583D;  // 006A5839 jmp 0x006A583D
    }
    c.eax = 0u;  // 006A583B xor eax, eax
loc_006A583D:
    Push(c, 0x0u);  // 006A583D push 0x00
    Push(c, c.eax);  // 006A583F push eax
    Push(c, c.edi);  // 006A5840 push edi
    Push(c, 0x0u);  // 006A5841 push 0x00
    Push(c, 0x0u);  // 006A5843 push 0x00
    Push(c, 0x0u);  // 006A5845 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006A584D);  // 006A5847 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006A584D mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006A5852 add esp, 0x18
    if (c.eax != 0) {  // 006A5857 jz 0x006A585E
        c.ecx = c.eax + 0x4u;  // 006A5859 lea ecx, [eax+0x04]
        goto loc_006A5860;  // 006A585C jmp 0x006A5860
    }
    c.ecx = 0u;  // 006A585E xor ecx, ecx
loc_006A5860:
    c.edx = R32(c.ecx);  // 006A5860 mov edx, [ecx]
    c.eax = 0xC6CC371Fu;  // 006A5862 mov eax, 0xC6CC371F
    Push(c, c.eax);  // 006A5867 push eax
    Push(c, c.ecx);  // 006A5868 push ecx
    c.eax = c.esp;  // 006A5869 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006A586B mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 006A586F mov [eax], edx
    CallAt(c, 0x0011E570, 0x006A5876);  // 006A5871 call 0x0011E570
    c.eax = R32(0x921F94u);  // 006A5876 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006A587B add esp, 0x08
    if (c.eax != 0) {  // 006A5880 jz 0x006A5887
        c.edi = c.eax + 0x4u;  // 006A5882 lea edi, [eax+0x04]
        goto loc_006A5889;  // 006A5885 jmp 0x006A5889
    }
    c.edi = 0u;  // 006A5887 xor edi, edi
loc_006A5889:
    c.eax = c.esp + 0x28u;  // 006A5889 lea eax, [esp+0x28]
    Push(c, 0x815ED0u);  // 006A588D push 0x815ED0
    Push(c, c.eax);  // 006A5892 push eax
    CallAt(c, 0x0011D890, 0x006A5898);  // 006A5893 call 0x0011D890
    c.eax = R32(c.eax);  // 006A5898 mov eax, [eax]
    c.ecx = R32(c.edi);  // 006A589A mov ecx, [edi]
    Push(c, c.eax);  // 006A589C push eax
    Push(c, c.ecx);  // 006A589D push ecx
    CallAt(c, R32(0x9221A4u), 0x006A58A4);  // 006A589E call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006A58A4 add esp, 0x10
    Push(c, 0x8172F4u);  // 006A58A7 push 0x8172F4
    c.ecx = c.esp + 0x20u;  // 006A58AC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006A58B5);  // 006A58B0 call 0x0011EB50
    Push(c, 0x0u);  // 006A58B5 push 0x00
    c.ecx = c.esp + 0x30u;  // 006A58B7 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006A58BB push ecx
    c.eax = 0xD786B4Cu;  // 006A58BC mov eax, 0xD786B4C
    Push(c, c.eax);  // 006A58C1 push eax
    c.edx = c.esp + 0x28u;  // 006A58C2 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006A58C6 push edx
    W8(c.esp + 0x80u, uint8_t(0x18u));  // 006A58C7 mov byte ptr [esp+0x80], 0x18
    CallAt(c, 0x0011F5D0, 0x006A58D4);  // 006A58CF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A58D4 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 006A58D7 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x14u));  // 006A58DB mov byte ptr [esp+0x70], 0x14
    CallAt(c, 0x0011D640, 0x006A58E5);  // 006A58E0 call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 006A58E5 mov eax, [esp+0x34]
    c.ecx = 0u;  // 006A58E9 xor ecx, ecx
    c.edi = 0u;  // 006A58EB xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006A58EF setnle cl
    if (c.ecx == 0) goto loc_006A5937;  // 006A58F4 jz 0x006A5937
loc_006A58F6:
    if (c.edi < c.eax) {  // 006A58F8 jnb 0x006A5903
        c.eax = R32(c.esp + 0x2Cu);  // 006A58FA mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi * 4;  // 006A58FE lea eax, [eax+edi*4]
        goto loc_006A591B;  // 006A5901 jmp 0x006A591B
    }
    c.eax = c.edi + 0x1u;  // 006A5903 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 006A5906 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006A5909 push ecx
    Push(c, c.eax);  // 006A590A push eax
    c.ecx = c.esp + 0x34u;  // 006A590B lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006A5914);  // 006A590F call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006A5914 mov edx, [esp+0x2C]
    c.eax = c.edx + c.edi * 4;  // 006A5918 lea eax, [edx+edi*4]
loc_006A591B:
    c.eax = R32(c.eax);  // 006A591B mov eax, [eax]
    Push(c, c.eax);  // 006A591D push eax
    CallAt(c, R32(0x922540u), 0x006A5924);  // 006A591E call [0x00922540]
    c.eax = R32(c.esp + 0x38u);  // 006A5924 mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 006A5928 add esp, 0x04
    c.edi = c.edi + 1u;  // 006A592B inc edi
    c.ecx = 0u;  // 006A592C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 006A5930 setl cl
    if (c.ecx != 0) goto loc_006A58F6;  // 006A5935 jnz 0x006A58F6
loc_006A5937:
    Push(c, c.ebp);  // 006A5937 push ebp
    CallAt(c, R32(0x922540u), 0x006A593E);  // 006A5938 call [0x00922540]
    Push(c, c.ebx);  // 006A593E push ebx
    CallAt(c, R32(0x922540u), 0x006A5945);  // 006A593F call [0x00922540]
    c.eax = R32(0x921F94u);  // 006A5945 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x840u);  // 006A594A mov eax, [eax+0x840]
    Push(c, c.eax);  // 006A5950 push eax
    CallAt(c, R32(0x922540u), 0x006A5957);  // 006A5951 call [0x00922540]
    c.ecx = R32(c.esp + 0x20u);  // 006A5957 mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 006A595B push ecx
    CallAt(c, R32(0x922540u), 0x006A5962);  // 006A595C call [0x00922540]
    c.edx = R32(c.esp + 0x28u);  // 006A5962 mov edx, [esp+0x28]
    Push(c, c.edx);  // 006A5966 push edx
    CallAt(c, R32(0x922540u), 0x006A596D);  // 006A5967 call [0x00922540]
    c.esp = c.esp + 0x14u;  // 006A596D add esp, 0x14
    c.eax = 0x7151174u;  // 006A5970 mov eax, 0x7151174
    Push(c, c.eax);  // 006A5975 push eax
    Push(c, c.ecx);  // 006A5976 push ecx
    c.ecx = R32(0x921F94u);  // 006A5977 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x8A0u);  // 006A597D mov edx, [ecx+0x8A0]
    c.eax = c.esp;  // 006A5983 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006A5985 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 006A5989 mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x006A5990);  // 006A598B call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 006A5990 add esp, 0x08
    c.eax = 0x7151174u;  // 006A5993 mov eax, 0x7151174
    Push(c, c.eax);  // 006A5998 push eax
    Push(c, c.ecx);  // 006A5999 push ecx
    c.ecx = R32(0x921F94u);  // 006A599A mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x854u);  // 006A59A0 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 006A59A6 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006A59A8 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 006A59AC mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x006A59B3);  // 006A59AE call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 006A59B3 add esp, 0x08
    c.eax = 0x7151174u;  // 006A59B6 mov eax, 0x7151174
    Push(c, c.eax);  // 006A59BB push eax
    Push(c, c.ecx);  // 006A59BC push ecx
    c.ecx = R32(0x921F94u);  // 006A59BD mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x968u);  // 006A59C3 mov edx, [ecx+0x968]
    c.eax = c.esp;  // 006A59C9 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006A59CB mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 006A59CF mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x006A59D6);  // 006A59D1 call 0x001AD3F0
    c.eax = R32(c.esp + 0x34u);  // 006A59D6 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 006A59DA add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x70u, c.esi);  // 006A59DF mov [esp+0x70], esi
    if (ua != 0) {  // 006A59E3 jz 0x006A59EE
        Push(c, c.eax);  // 006A59E5 push eax
        CallAt(c, 0x002F5E10, 0x006A59EB);  // 006A59E6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A59EB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x68u);  // 006A59EE mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 006A59F2 pop edi
    c.esi = Pop(c);  // 006A59F3 pop esi
    c.ebp = Pop(c);  // 006A59F4 pop ebp
    W32(c.fs_base, c.ecx);  // 006A59F5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A59FC pop ebx
    c.esp = c.esp + 0x64u;  // 006A59FD add esp, 0x64
    return Ret(c);  // 006A5A00 ret
}

// BroLvl_omaha_beach_WaitOnObjectLoop_6A6EA0 (006A6EA0): a piece of FUN_006a6d80 (+0x120); the texts player_boat_done, omaha_beach_zone02, lci_exp1, script_model, delete_me, tag_top, v_lci_sink_topmesh_d1, tag_mast, v_lci_sink_mast_d1, tag_tower, v_lci_sink_tower_d1, tag_rail, v_lci_sink_rail_d1, lci_exp2, tag_back, v_lci_sink_back_d1, lci_exp3, tag_mid, v_lci_sink_mid_d1, lci_exp4, lci_exp5, lci_exp6, tag_front, v_lci_sink_front_d1; calls Scr_EndOnString, ScriptString_FromRep, ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_Equals, ScriptString_Copy, ScrVec_Call22B20; the script interface's 0x922494, 0x922540, 0x922B20, 0x9222F0, 0x922B54, 0x9224F4, 0x922548, 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_WaitOnObjectLoop_6A6EA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006A6EA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006A6EA6 push 0xFFFFFFFF
    Push(c, 0x35CF30u);  // 006A6EA8 push 0x35CF30
    Push(c, c.eax);  // 006A6EAD push eax
    c.eax = R32(0x921F94u);  // 006A6EAE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006A6EB3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1D4u;  // 006A6EBA sub esp, 0x1D4
    Push(c, c.ebx);  // 006A6EC0 push ebx
    Push(c, c.ebp);  // 006A6EC1 push ebp
    c.ebx = 0u;  // 006A6EC2 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 006A6EC6 push esi
    Push(c, c.edi);  // 006A6EC7 push edi
    if (ua != ub) {  // 006A6EC8 jz 0x006A6ECF
        c.ecx = c.eax + 0x4u;  // 006A6ECA lea ecx, [eax+0x04]
        goto loc_006A6ED1;  // 006A6ECD jmp 0x006A6ED1
    }
    c.ecx = 0u;  // 006A6ECF xor ecx, ecx
loc_006A6ED1:
    Push(c, 0x815F04u);  // 006A6ED1 push 0x815F04
    Push(c, c.ecx);  // 006A6ED6 push ecx
    c.ecx = R32(c.ecx);  // 006A6ED7 mov ecx, [ecx]
    c.eax = c.esp;  // 006A6ED9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006A6EDB mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 006A6EDF mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006A6EE6);  // 006A6EE1 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006A6EE6 add esp, 0x08
    Push(c, c.ebx);  // 006A6EE9 push ebx
    c.ecx = c.esp + 0x14u;  // 006A6EEA lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x006A6EF3);  // 006A6EEE call 0x0011D5D0
    Push(c, 0x817334u);  // 006A6EF3 push 0x817334
    c.ecx = c.esp + 0x1Cu;  // 006A6EF8 lea ecx, [esp+0x1C]
    W32(c.esp + 0x1F0u, c.ebx);  // 006A6EFC mov [esp+0x1F0], ebx
    CallAt(c, 0x0011EB50, 0x006A6F08);  // 006A6F03 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 006A6F08 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A6F0C push edx
    W8(c.esp + 0x1F0u, uint8_t(0x1u));  // 006A6F0D mov byte ptr [esp+0x1F0], 0x01
    CallAt(c, R32(0x922494u), 0x006A6F1B);  // 006A6F15 call [0x00922494]
    c.ecx = R32(0x921F94u);  // 006A6F1B mov ecx, [0x00921F94]
    W32(c.ecx + 0xA24u, c.eax);  // 006A6F21 mov [ecx+0xA24], eax
    c.esp = c.esp + 0x4u;  // 006A6F27 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 006A6F2A lea ecx, [esp+0x18]
    W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A6F2E mov byte ptr [esp+0x1EC], bl
    CallAt(c, 0x0011D640, 0x006A6F3A);  // 006A6F35 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006A6F3A mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0xA24u);  // 006A6F40 mov eax, [edx+0xA24]
    Push(c, c.eax);  // 006A6F46 push eax
    CallAt(c, 0x0011E780, 0x006A6F4C);  // 006A6F47 call 0x0011E780
    c.esi = R32(c.esp + 0x1F8u);  // 006A6F4C mov esi, [esp+0x1F8]
    c.esp = c.esp + 0x4u;  // 006A6F53 add esp, 0x04
    c.ebp = 0x53C1451Eu;  // 006A6F56 mov ebp, 0x53C1451E
    goto loc_006A6F60;  // 006A6F5B jmp 0x006A6F60
loc_006A6F60:
    c.ecx = c.esp + 0x10u;  // 006A6F60 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006A6F64 push ecx
    Push(c, c.ebp);  // 006A6F65 push ebp
    Push(c, c.ecx);  // 006A6F66 push ecx
    c.eax = c.esp;  // 006A6F67 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006A6F69 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006A6F6D mov [eax], esi
    CallAt(c, 0x004B14F0, 0x006A6F74);  // 006A6F6F call 0x004B14F0
    c.edx = c.esp + 0x1Cu;  // 006A6F74 lea edx, [esp+0x1C]
    Push(c, 0x817584u);  // 006A6F78 push 0x817584
    Push(c, c.edx);  // 006A6F7D push edx
    CallAt(c, 0x0011D7C0, 0x006A6F83);  // 006A6F7E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 006A6F83 add esp, 0x14
    if ((c.eax & 0xFF) != 0) {  // 006A6F88 jz 0x006A760A
        c.eax = R32(0x921F94u);  // 006A6F8E mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0x9E8u);  // 006A6F93 mov eax, [eax+0x9E8]
        Push(c, c.eax);  // 006A6F99 push eax
        CallAt(c, R32(0x922540u), 0x006A6FA0);  // 006A6F9A call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006A6FA0 add esp, 0x04
        Push(c, 0x83AB98u);  // 006A6FA3 push 0x83AB98
        c.ecx = c.esp + 0x1Cu;  // 006A6FA8 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x006A6FB1);  // 006A6FAC call 0x0011EB50
        c.ecx = c.esp + 0x190u;  // 006A6FB1 lea ecx, [esp+0x190]
        Push(c, c.esi);  // 006A6FB8 push esi
        Push(c, c.ecx);  // 006A6FB9 push ecx
        W8(c.esp + 0x1F4u, uint8_t(0x2u));  // 006A6FBA mov byte ptr [esp+0x1F4], 0x02
        CallAt(c, R32(0x922B20u), 0x006A6FC8);  // 006A6FC2 call [0x00922B20]
        c.edx = R32(c.eax);  // 006A6FC8 mov edx, [eax]
        W32(c.esp + 0xA8u, c.edx);  // 006A6FCA mov [esp+0xA8], edx
        c.ecx = R32(c.eax + 0x4u);  // 006A6FD1 mov ecx, [eax+0x04]
        W32(c.esp + 0xACu, c.ecx);  // 006A6FD4 mov [esp+0xAC], ecx
        c.edx = R32(c.eax + 0x8u);  // 006A6FDB mov edx, [eax+0x08]
        Push(c, c.ebx);  // 006A6FDE push ebx
        c.eax = c.esp + 0xACu;  // 006A6FDF lea eax, [esp+0xAC]
        Push(c, c.eax);  // 006A6FE6 push eax
        c.ecx = c.esp + 0x28u;  // 006A6FE7 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 006A6FEB push ecx
        W32(c.esp + 0xBCu, c.edx);  // 006A6FEC mov [esp+0xBC], edx
        CallAt(c, R32(0x9222F0u), 0x006A6FF9);  // 006A6FF3 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006A6FF9 add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 006A6FFC lea ecx, [esp+0x18]
        c.edi = c.eax;  // 006A7000 mov edi, eax
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7002 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A700E);  // 006A7009 call 0x0011D640
        Push(c, 0x817578u);  // 006A700E push 0x817578
        c.ecx = c.esp + 0x80u;  // 006A7013 lea ecx, [esp+0x80]
        CallAt(c, 0x0011EB50, 0x006A701F);  // 006A701A call 0x0011EB50
        Push(c, c.ecx);  // 006A701F push ecx
        c.edx = c.esp + 0x80u;  // 006A7020 lea edx, [esp+0x80]
        c.ecx = c.esp;  // 006A7027 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006A7029 mov [esp+0x18], esp
        Push(c, c.edx);  // 006A702D push edx
        W8(c.esp + 0x1F4u, uint8_t(0x3u));  // 006A702E mov byte ptr [esp+0x1F4], 0x03
        CallAt(c, 0x0011D5E0, 0x006A703B);  // 006A7036 call 0x0011D5E0
        Push(c, c.edi);  // 006A703B push edi
        CallAt(c, R32(0x922B54u), 0x006A7042);  // 006A703C call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 006A7042 add esp, 0x08
        c.ecx = c.esp + 0x7Cu;  // 006A7045 lea ecx, [esp+0x7C]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7049 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7055);  // 006A7050 call 0x0011D640
        Push(c, 0x817570u);  // 006A7055 push 0x817570
        c.ecx = c.esp + 0x28u;  // 006A705A lea ecx, [esp+0x28]
        CallAt(c, 0x0011EB50, 0x006A7063);  // 006A705E call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 006A7063 xorps xmm0, xmm0
        Push(c, c.ebx);  // 006A7066 push ebx
        c.eax = c.esp + 0x188u;  // 006A7067 lea eax, [esp+0x188]
        Push(c, c.eax);  // 006A706E push eax
        c.ecx = c.esp + 0xCCu;  // 006A706F lea ecx, [esp+0xCC]
        Push(c, c.ecx);  // 006A7076 push ecx
        c.edx = c.esp + 0x30u;  // 006A7077 lea edx, [esp+0x30]
        Push(c, c.edx);  // 006A707B push edx
        Push(c, c.esi);  // 006A707C push esi
        Push(c, c.edi);  // 006A707D push edi
        W8(c.esp + 0x204u, uint8_t(0x4u));  // 006A707E mov byte ptr [esp+0x204], 0x04
        W32(c.esp + 0x19Cu, c.xmm[0].u[0]);  // 006A7086 movss [esp+0x19C], xmm0
        W32(c.esp + 0x1A0u, c.xmm[0].u[0]);  // 006A708F movss [esp+0x1A0], xmm0
        W32(c.esp + 0x1A4u, c.xmm[0].u[0]);  // 006A7098 movss [esp+0x1A4], xmm0
        W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 006A70A1 movss [esp+0xDC], xmm0
        W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 006A70AA movss [esp+0xE0], xmm0
        W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 006A70B3 movss [esp+0xE4], xmm0
        CallAt(c, R32(0x9224F4u), 0x006A70C2);  // 006A70BC call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 006A70C2 add esp, 0x18
        c.ecx = c.esp + 0x24u;  // 006A70C5 lea ecx, [esp+0x24]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A70C9 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A70D5);  // 006A70D0 call 0x0011D640
        Push(c, 0x817558u);  // 006A70D5 push 0x817558
        c.ecx = c.esp + 0x34u;  // 006A70DA lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x006A70E3);  // 006A70DE call 0x0011EB50
        c.eax = R32(0x921F94u);  // 006A70E3 mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0xA24u);  // 006A70E8 mov eax, [eax+0xA24]
        W8(c.esp + 0x1ECu, uint8_t(0x5u));  // 006A70EE mov byte ptr [esp+0x1EC], 0x05
        Push(c, c.eax);  // 006A70F6 push eax
        c.ecx = c.esp + 0x34u;  // 006A70F7 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 006A70FB push ecx
        Push(c, c.edi);  // 006A70FC push edi
        CallAt(c, R32(0x922548u), 0x006A7103);  // 006A70FD call [0x00922548]
        c.esp = c.esp + 0xCu;  // 006A7103 add esp, 0x0C
        c.ecx = c.esp + 0x30u;  // 006A7106 lea ecx, [esp+0x30]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A710A mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7116);  // 006A7111 call 0x0011D640
        c.edx = R32(0x921F94u);  // 006A7116 mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0xA04u);  // 006A711C mov eax, [edx+0xA04]
        Push(c, c.eax);  // 006A7122 push eax
        CallAt(c, R32(0x922540u), 0x006A7129);  // 006A7123 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006A7129 add esp, 0x04
        Push(c, 0x83AB98u);  // 006A712C push 0x83AB98
        c.ecx = c.esp + 0x90u;  // 006A7131 lea ecx, [esp+0x90]
        CallAt(c, 0x0011EB50, 0x006A713D);  // 006A7138 call 0x0011EB50
        c.eax = c.esp + 0x1CCu;  // 006A713D lea eax, [esp+0x1CC]
        Push(c, c.esi);  // 006A7144 push esi
        Push(c, c.eax);  // 006A7145 push eax
        W8(c.esp + 0x1F4u, uint8_t(0x6u));  // 006A7146 mov byte ptr [esp+0x1F4], 0x06
        CallAt(c, R32(0x922B20u), 0x006A7154);  // 006A714E call [0x00922B20]
        c.ecx = R32(c.eax);  // 006A7154 mov ecx, [eax]
        W32(c.esp + 0x180u, c.ecx);  // 006A7156 mov [esp+0x180], ecx
        c.edx = R32(c.eax + 0x4u);  // 006A715D mov edx, [eax+0x04]
        W32(c.esp + 0x184u, c.edx);  // 006A7160 mov [esp+0x184], edx
        c.eax = R32(c.eax + 0x8u);  // 006A7167 mov eax, [eax+0x08]
        Push(c, c.ebx);  // 006A716A push ebx
        c.ecx = c.esp + 0x184u;  // 006A716B lea ecx, [esp+0x184]
        Push(c, c.ecx);  // 006A7172 push ecx
        c.edx = c.esp + 0x9Cu;  // 006A7173 lea edx, [esp+0x9C]
        Push(c, c.edx);  // 006A717A push edx
        W32(c.esp + 0x194u, c.eax);  // 006A717B mov [esp+0x194], eax
        CallAt(c, R32(0x9222F0u), 0x006A7188);  // 006A7182 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006A7188 add esp, 0x14
        c.ecx = c.esp + 0x8Cu;  // 006A718B lea ecx, [esp+0x8C]
        c.edi = c.eax;  // 006A7192 mov edi, eax
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7194 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A71A0);  // 006A719B call 0x0011D640
        Push(c, 0x817578u);  // 006A71A0 push 0x817578
        c.ecx = c.esp + 0x30u;  // 006A71A5 lea ecx, [esp+0x30]
        CallAt(c, 0x0011EB50, 0x006A71AE);  // 006A71A9 call 0x0011EB50
        Push(c, c.ecx);  // 006A71AE push ecx
        c.eax = c.esp + 0x30u;  // 006A71AF lea eax, [esp+0x30]
        c.ecx = c.esp;  // 006A71B3 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006A71B5 mov [esp+0x18], esp
        Push(c, c.eax);  // 006A71B9 push eax
        W8(c.esp + 0x1F4u, uint8_t(0x7u));  // 006A71BA mov byte ptr [esp+0x1F4], 0x07
        CallAt(c, 0x0011D5E0, 0x006A71C7);  // 006A71C2 call 0x0011D5E0
        Push(c, c.edi);  // 006A71C7 push edi
        CallAt(c, R32(0x922B54u), 0x006A71CE);  // 006A71C8 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 006A71CE add esp, 0x08
        c.ecx = c.esp + 0x2Cu;  // 006A71D1 lea ecx, [esp+0x2C]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A71D5 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A71E1);  // 006A71DC call 0x0011D640
        Push(c, 0x81754Cu);  // 006A71E1 push 0x81754C
        c.ecx = c.esp + 0x98u;  // 006A71E6 lea ecx, [esp+0x98]
        CallAt(c, 0x0011EB50, 0x006A71F2);  // 006A71ED call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 006A71F2 xorps xmm0, xmm0
        Push(c, c.ebx);  // 006A71F5 push ebx
        c.ecx = c.esp + 0xE0u;  // 006A71F6 lea ecx, [esp+0xE0]
        Push(c, c.ecx);  // 006A71FD push ecx
        c.edx = c.esp + 0x168u;  // 006A71FE lea edx, [esp+0x168]
        Push(c, c.edx);  // 006A7205 push edx
        c.eax = c.esp + 0xA0u;  // 006A7206 lea eax, [esp+0xA0]
        Push(c, c.eax);  // 006A720D push eax
        Push(c, c.esi);  // 006A720E push esi
        Push(c, c.edi);  // 006A720F push edi
        W8(c.esp + 0x204u, uint8_t(0x8u));  // 006A7210 mov byte ptr [esp+0x204], 0x08
        W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 006A7218 movss [esp+0xF4], xmm0
        W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 006A7221 movss [esp+0xF8], xmm0
        W32(c.esp + 0xFCu, c.xmm[0].u[0]);  // 006A722A movss [esp+0xFC], xmm0
        W32(c.esp + 0x178u, c.xmm[0].u[0]);  // 006A7233 movss [esp+0x178], xmm0
        W32(c.esp + 0x17Cu, c.xmm[0].u[0]);  // 006A723C movss [esp+0x17C], xmm0
        W32(c.esp + 0x180u, c.xmm[0].u[0]);  // 006A7245 movss [esp+0x180], xmm0
        CallAt(c, R32(0x9224F4u), 0x006A7254);  // 006A724E call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 006A7254 add esp, 0x18
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7257 mov byte ptr [esp+0x1EC], bl
        c.ecx = c.esp + 0x94u;  // 006A725E lea ecx, [esp+0x94]
        CallAt(c, 0x0011D640, 0x006A726A);  // 006A7265 call 0x0011D640
        Push(c, 0x817538u);  // 006A726A push 0x817538
        c.ecx = c.esp + 0x38u;  // 006A726F lea ecx, [esp+0x38]
        CallAt(c, 0x0011EB50, 0x006A7278);  // 006A7273 call 0x0011EB50
        c.ecx = R32(0x921F94u);  // 006A7278 mov ecx, [0x00921F94]
        c.eax = R32(c.ecx + 0xA24u);  // 006A727E mov eax, [ecx+0xA24]
        Push(c, c.eax);  // 006A7284 push eax
        c.edx = c.esp + 0x38u;  // 006A7285 lea edx, [esp+0x38]
        Push(c, c.edx);  // 006A7289 push edx
        Push(c, c.edi);  // 006A728A push edi
        W8(c.esp + 0x1F8u, uint8_t(0x9u));  // 006A728B mov byte ptr [esp+0x1F8], 0x09
        CallAt(c, R32(0x922548u), 0x006A7299);  // 006A7293 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 006A7299 add esp, 0x0C
        c.ecx = c.esp + 0x34u;  // 006A729C lea ecx, [esp+0x34]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A72A0 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A72AC);  // 006A72A7 call 0x0011D640
        c.eax = R32(0x921F94u);  // 006A72AC mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0x9ACu);  // 006A72B1 mov eax, [eax+0x9AC]
        Push(c, c.eax);  // 006A72B7 push eax
        CallAt(c, R32(0x922540u), 0x006A72BE);  // 006A72B8 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006A72BE add esp, 0x04
        Push(c, 0x83AB98u);  // 006A72C1 push 0x83AB98
        c.ecx = c.esp + 0xA0u;  // 006A72C6 lea ecx, [esp+0xA0]
        CallAt(c, 0x0011EB50, 0x006A72D2);  // 006A72CD call 0x0011EB50
        c.ecx = c.esp + 0x1B4u;  // 006A72D2 lea ecx, [esp+0x1B4]
        Push(c, c.esi);  // 006A72D9 push esi
        Push(c, c.ecx);  // 006A72DA push ecx
        W8(c.esp + 0x1F4u, uint8_t(0xAu));  // 006A72DB mov byte ptr [esp+0x1F4], 0x0A
        CallAt(c, R32(0x922B20u), 0x006A72E9);  // 006A72E3 call [0x00922B20]
        c.edx = R32(c.eax);  // 006A72E9 mov edx, [eax]
        W32(c.esp + 0xFCu, c.edx);  // 006A72EB mov [esp+0xFC], edx
        c.ecx = R32(c.eax + 0x4u);  // 006A72F2 mov ecx, [eax+0x04]
        W32(c.esp + 0x100u, c.ecx);  // 006A72F5 mov [esp+0x100], ecx
        c.edx = R32(c.eax + 0x8u);  // 006A72FC mov edx, [eax+0x08]
        Push(c, c.ebx);  // 006A72FF push ebx
        c.eax = c.esp + 0x100u;  // 006A7300 lea eax, [esp+0x100]
        Push(c, c.eax);  // 006A7307 push eax
        c.ecx = c.esp + 0xACu;  // 006A7308 lea ecx, [esp+0xAC]
        Push(c, c.ecx);  // 006A730F push ecx
        W32(c.esp + 0x110u, c.edx);  // 006A7310 mov [esp+0x110], edx
        CallAt(c, R32(0x9222F0u), 0x006A731D);  // 006A7317 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006A731D add esp, 0x14
        c.ecx = c.esp + 0x9Cu;  // 006A7320 lea ecx, [esp+0x9C]
        c.edi = c.eax;  // 006A7327 mov edi, eax
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7329 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7335);  // 006A7330 call 0x0011D640
        Push(c, 0x817578u);  // 006A7335 push 0x817578
        c.ecx = c.esp + 0x94u;  // 006A733A lea ecx, [esp+0x94]
        CallAt(c, 0x0011EB50, 0x006A7346);  // 006A7341 call 0x0011EB50
        Push(c, c.ecx);  // 006A7346 push ecx
        c.edx = c.esp + 0x94u;  // 006A7347 lea edx, [esp+0x94]
        c.ecx = c.esp;  // 006A734E mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006A7350 mov [esp+0x18], esp
        Push(c, c.edx);  // 006A7354 push edx
        W8(c.esp + 0x1F4u, uint8_t(0xBu));  // 006A7355 mov byte ptr [esp+0x1F4], 0x0B
        CallAt(c, 0x0011D5E0, 0x006A7362);  // 006A735D call 0x0011D5E0
        Push(c, c.edi);  // 006A7362 push edi
        CallAt(c, R32(0x922B54u), 0x006A7369);  // 006A7363 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 006A7369 add esp, 0x08
        c.ecx = c.esp + 0x90u;  // 006A736C lea ecx, [esp+0x90]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7373 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A737F);  // 006A737A call 0x0011D640
        Push(c, 0x81752Cu);  // 006A737F push 0x81752C
        c.ecx = c.esp + 0x44u;  // 006A7384 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x006A738D);  // 006A7388 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 006A738D xorps xmm0, xmm0
        Push(c, c.ebx);  // 006A7390 push ebx
        c.eax = c.esp + 0x14Cu;  // 006A7391 lea eax, [esp+0x14C]
        W8(c.esp + 0x1F0u, uint8_t(0xCu));  // 006A7398 mov byte ptr [esp+0x1F0], 0x0C
        W32(c.esp + 0x14Cu, c.xmm[0].u[0]);  // 006A73A0 movss [esp+0x14C], xmm0
        W32(c.esp + 0x150u, c.xmm[0].u[0]);  // 006A73A9 movss [esp+0x150], xmm0
        W32(c.esp + 0x154u, c.xmm[0].u[0]);  // 006A73B2 movss [esp+0x154], xmm0
        W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 006A73BB movss [esp+0x110], xmm0
        W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 006A73C4 movss [esp+0x114], xmm0
        W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 006A73CD movss [esp+0x118], xmm0
        Push(c, c.eax);  // 006A73D6 push eax
        c.ecx = c.esp + 0x114u;  // 006A73D7 lea ecx, [esp+0x114]
        Push(c, c.ecx);  // 006A73DE push ecx
        c.edx = c.esp + 0x4Cu;  // 006A73DF lea edx, [esp+0x4C]
        Push(c, c.edx);  // 006A73E3 push edx
        Push(c, c.esi);  // 006A73E4 push esi
        Push(c, c.edi);  // 006A73E5 push edi
        CallAt(c, R32(0x9224F4u), 0x006A73EC);  // 006A73E6 call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 006A73EC add esp, 0x18
        c.ecx = c.esp + 0x40u;  // 006A73EF lea ecx, [esp+0x40]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A73F3 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A73FF);  // 006A73FA call 0x0011D640
        Push(c, 0x817518u);  // 006A73FF push 0x817518
        c.ecx = c.esp + 0x74u;  // 006A7404 lea ecx, [esp+0x74]
        CallAt(c, 0x0011EB50, 0x006A740D);  // 006A7408 call 0x0011EB50
        c.eax = R32(0x921F94u);  // 006A740D mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0xA24u);  // 006A7412 mov eax, [eax+0xA24]
        Push(c, c.eax);  // 006A7418 push eax
        c.ecx = c.esp + 0x74u;  // 006A7419 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 006A741D push ecx
        Push(c, c.edi);  // 006A741E push edi
        W8(c.esp + 0x1F8u, uint8_t(0xDu));  // 006A741F mov byte ptr [esp+0x1F8], 0x0D
        CallAt(c, R32(0x922548u), 0x006A742D);  // 006A7427 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 006A742D add esp, 0x0C
        c.ecx = c.esp + 0x70u;  // 006A7430 lea ecx, [esp+0x70]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7434 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7440);  // 006A743B call 0x0011D640
        c.edx = R32(0x921F94u);  // 006A7440 mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0xA58u);  // 006A7446 mov eax, [edx+0xA58]
        Push(c, c.eax);  // 006A744C push eax
        CallAt(c, R32(0x922540u), 0x006A7453);  // 006A744D call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006A7453 add esp, 0x04
        Push(c, 0x83AB98u);  // 006A7456 push 0x83AB98
        c.ecx = c.esp + 0x4Cu;  // 006A745B lea ecx, [esp+0x4C]
        CallAt(c, 0x0011EB50, 0x006A7464);  // 006A745F call 0x0011EB50
        c.eax = c.esp + 0x19Cu;  // 006A7464 lea eax, [esp+0x19C]
        Push(c, c.esi);  // 006A746B push esi
        Push(c, c.eax);  // 006A746C push eax
        W8(c.esp + 0x1F4u, uint8_t(0xEu));  // 006A746D mov byte ptr [esp+0x1F4], 0x0E
        CallAt(c, R32(0x922B20u), 0x006A747B);  // 006A7475 call [0x00922B20]
        c.ecx = R32(c.eax);  // 006A747B mov ecx, [eax]
        W32(c.esp + 0x15Cu, c.ecx);  // 006A747D mov [esp+0x15C], ecx
        c.edx = R32(c.eax + 0x4u);  // 006A7484 mov edx, [eax+0x04]
        W32(c.esp + 0x160u, c.edx);  // 006A7487 mov [esp+0x160], edx
        c.eax = R32(c.eax + 0x8u);  // 006A748E mov eax, [eax+0x08]
        Push(c, c.ebx);  // 006A7491 push ebx
        c.ecx = c.esp + 0x160u;  // 006A7492 lea ecx, [esp+0x160]
        Push(c, c.ecx);  // 006A7499 push ecx
        c.edx = c.esp + 0x58u;  // 006A749A lea edx, [esp+0x58]
        Push(c, c.edx);  // 006A749E push edx
        W32(c.esp + 0x170u, c.eax);  // 006A749F mov [esp+0x170], eax
        CallAt(c, R32(0x9222F0u), 0x006A74AC);  // 006A74A6 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006A74AC add esp, 0x14
        c.ecx = c.esp + 0x48u;  // 006A74AF lea ecx, [esp+0x48]
        c.edi = c.eax;  // 006A74B3 mov edi, eax
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A74B5 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A74C1);  // 006A74BC call 0x0011D640
        Push(c, 0x817578u);  // 006A74C1 push 0x817578
        c.ecx = c.esp + 0x8Cu;  // 006A74C6 lea ecx, [esp+0x8C]
        CallAt(c, 0x0011EB50, 0x006A74D2);  // 006A74CD call 0x0011EB50
        Push(c, c.ecx);  // 006A74D2 push ecx
        c.eax = c.esp + 0x8Cu;  // 006A74D3 lea eax, [esp+0x8C]
        c.ecx = c.esp;  // 006A74DA mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006A74DC mov [esp+0x18], esp
        Push(c, c.eax);  // 006A74E0 push eax
        W8(c.esp + 0x1F4u, uint8_t(0xFu));  // 006A74E1 mov byte ptr [esp+0x1F4], 0x0F
        CallAt(c, 0x0011D5E0, 0x006A74EE);  // 006A74E9 call 0x0011D5E0
        Push(c, c.edi);  // 006A74EE push edi
        CallAt(c, R32(0x922B54u), 0x006A74F5);  // 006A74EF call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 006A74F5 add esp, 0x08
        c.ecx = c.esp + 0x88u;  // 006A74F8 lea ecx, [esp+0x88]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A74FF mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A750B);  // 006A7506 call 0x0011D640
        Push(c, 0x81750Cu);  // 006A750B push 0x81750C
        c.ecx = c.esp + 0x54u;  // 006A7510 lea ecx, [esp+0x54]
        CallAt(c, 0x0011EB50, 0x006A7519);  // 006A7514 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 006A7519 xorps xmm0, xmm0
        W8(c.esp + 0x1ECu, uint8_t(0x10u));  // 006A751C mov byte ptr [esp+0x1EC], 0x10
        Push(c, c.ebx);  // 006A7524 push ebx
        c.ecx = c.esp + 0x128u;  // 006A7525 lea ecx, [esp+0x128]
        Push(c, c.ecx);  // 006A752C push ecx
        c.edx = c.esp + 0x174u;  // 006A752D lea edx, [esp+0x174]
        Push(c, c.edx);  // 006A7534 push edx
        c.eax = c.esp + 0x5Cu;  // 006A7535 lea eax, [esp+0x5C]
        Push(c, c.eax);  // 006A7539 push eax
        Push(c, c.esi);  // 006A753A push esi
        Push(c, c.edi);  // 006A753B push edi
        W32(c.esp + 0x13Cu, c.xmm[0].u[0]);  // 006A753C movss [esp+0x13C], xmm0
        W32(c.esp + 0x140u, c.xmm[0].u[0]);  // 006A7545 movss [esp+0x140], xmm0
        W32(c.esp + 0x144u, c.xmm[0].u[0]);  // 006A754E movss [esp+0x144], xmm0
        W32(c.esp + 0x184u, c.xmm[0].u[0]);  // 006A7557 movss [esp+0x184], xmm0
        W32(c.esp + 0x188u, c.xmm[0].u[0]);  // 006A7560 movss [esp+0x188], xmm0
        W32(c.esp + 0x18Cu, c.xmm[0].u[0]);  // 006A7569 movss [esp+0x18C], xmm0
        CallAt(c, R32(0x9224F4u), 0x006A7578);  // 006A7572 call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 006A7578 add esp, 0x18
        c.ecx = c.esp + 0x50u;  // 006A757B lea ecx, [esp+0x50]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A757F mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A758B);  // 006A7586 call 0x0011D640
        Push(c, 0x8174F8u);  // 006A758B push 0x8174F8
        c.ecx = c.esp + 0x7Cu;  // 006A7590 lea ecx, [esp+0x7C]
        CallAt(c, 0x0011EB50, 0x006A7599);  // 006A7594 call 0x0011EB50
        c.ecx = R32(0x921F94u);  // 006A7599 mov ecx, [0x00921F94]
        c.eax = R32(c.ecx + 0xA24u);  // 006A759F mov eax, [ecx+0xA24]
        Push(c, c.eax);  // 006A75A5 push eax
        c.edx = c.esp + 0x7Cu;  // 006A75A6 lea edx, [esp+0x7C]
        Push(c, c.edx);  // 006A75AA push edx
        Push(c, c.edi);  // 006A75AB push edi
        W8(c.esp + 0x1F8u, uint8_t(0x11u));  // 006A75AC mov byte ptr [esp+0x1F8], 0x11
        CallAt(c, R32(0x922548u), 0x006A75BA);  // 006A75B4 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 006A75BA add esp, 0x0C
        c.ecx = c.esp + 0x78u;  // 006A75BD lea ecx, [esp+0x78]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A75C1 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A75CD);  // 006A75C8 call 0x0011D640
        Push(c, 0x817584u);  // 006A75CD push 0x817584
        c.ecx = c.esp + 0x5Cu;  // 006A75D2 lea ecx, [esp+0x5C]
        CallAt(c, 0x0011EB50, 0x006A75DB);  // 006A75D6 call 0x0011EB50
        Push(c, c.ebx);  // 006A75DB push ebx
        Push(c, c.ebx);  // 006A75DC push ebx
        Push(c, c.ebx);  // 006A75DD push ebx
        c.eax = c.esp + 0x64u;  // 006A75DE lea eax, [esp+0x64]
        Push(c, c.eax);  // 006A75E2 push eax
        Push(c, c.esi);  // 006A75E3 push esi
        W8(c.esp + 0x200u, uint8_t(0x12u));  // 006A75E4 mov byte ptr [esp+0x200], 0x12
        CallAt(c, R32(0x9221DCu), 0x006A75F2);  // 006A75EC call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006A75F2 add esp, 0x14
        c.ecx = c.esp + 0x58u;  // 006A75F5 lea ecx, [esp+0x58]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A75F9 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7605);  // 006A7600 call 0x0011D640
        goto loc_006A6F60;  // 006A7605 jmp 0x006A6F60
    }
    c.ecx = c.esp + 0x10u;  // 006A760A lea ecx, [esp+0x10]
    Push(c, 0x8174ECu);  // 006A760E push 0x8174EC
    Push(c, c.ecx);  // 006A7613 push ecx
    CallAt(c, 0x0011D7C0, 0x006A7619);  // 006A7614 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A7619 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006A761E jz 0x006A77F7
        c.edx = R32(0x921F94u);  // 006A7624 mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0xA6Cu);  // 006A762A mov eax, [edx+0xA6C]
        Push(c, c.eax);  // 006A7630 push eax
        CallAt(c, R32(0x922540u), 0x006A7637);  // 006A7631 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006A7637 add esp, 0x04
        Push(c, 0x83AB98u);  // 006A763A push 0x83AB98
        c.ecx = c.esp + 0x9Cu;  // 006A763F lea ecx, [esp+0x9C]
        CallAt(c, 0x0011EB50, 0x006A764B);  // 006A7646 call 0x0011EB50
        c.eax = c.esp + 0x1A8u;  // 006A764B lea eax, [esp+0x1A8]
        Push(c, c.esi);  // 006A7652 push esi
        Push(c, c.eax);  // 006A7653 push eax
        W8(c.esp + 0x1F4u, uint8_t(0x13u));  // 006A7654 mov byte ptr [esp+0x1F4], 0x13
        CallAt(c, R32(0x922B20u), 0x006A7662);  // 006A765C call [0x00922B20]
        c.ecx = R32(c.eax);  // 006A7662 mov ecx, [eax]
        W32(c.esp + 0x144u, c.ecx);  // 006A7664 mov [esp+0x144], ecx
        c.edx = R32(c.eax + 0x4u);  // 006A766B mov edx, [eax+0x04]
        W32(c.esp + 0x148u, c.edx);  // 006A766E mov [esp+0x148], edx
        c.eax = R32(c.eax + 0x8u);  // 006A7675 mov eax, [eax+0x08]
        Push(c, c.ebx);  // 006A7678 push ebx
        c.ecx = c.esp + 0x148u;  // 006A7679 lea ecx, [esp+0x148]
        Push(c, c.ecx);  // 006A7680 push ecx
        c.edx = c.esp + 0xA8u;  // 006A7681 lea edx, [esp+0xA8]
        Push(c, c.edx);  // 006A7688 push edx
        W32(c.esp + 0x158u, c.eax);  // 006A7689 mov [esp+0x158], eax
        CallAt(c, R32(0x9222F0u), 0x006A7696);  // 006A7690 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006A7696 add esp, 0x14
        c.ecx = c.esp + 0x98u;  // 006A7699 lea ecx, [esp+0x98]
        c.edi = c.eax;  // 006A76A0 mov edi, eax
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A76A2 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A76AE);  // 006A76A9 call 0x0011D640
        Push(c, 0x817578u);  // 006A76AE push 0x817578
        c.ecx = c.esp + 0x64u;  // 006A76B3 lea ecx, [esp+0x64]
        CallAt(c, 0x0011EB50, 0x006A76BC);  // 006A76B7 call 0x0011EB50
        Push(c, c.ecx);  // 006A76BC push ecx
        c.eax = c.esp + 0x64u;  // 006A76BD lea eax, [esp+0x64]
        c.ecx = c.esp;  // 006A76C1 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006A76C3 mov [esp+0x18], esp
        Push(c, c.eax);  // 006A76C7 push eax
        W8(c.esp + 0x1F4u, uint8_t(0x14u));  // 006A76C8 mov byte ptr [esp+0x1F4], 0x14
        CallAt(c, 0x0011D5E0, 0x006A76D5);  // 006A76D0 call 0x0011D5E0
        Push(c, c.edi);  // 006A76D5 push edi
        CallAt(c, R32(0x922B54u), 0x006A76DC);  // 006A76D6 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 006A76DC add esp, 0x08
        c.ecx = c.esp + 0x60u;  // 006A76DF lea ecx, [esp+0x60]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A76E3 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A76EF);  // 006A76EA call 0x0011D640
        Push(c, 0x8174E0u);  // 006A76EF push 0x8174E0
        c.ecx = c.esp + 0x84u;  // 006A76F4 lea ecx, [esp+0x84]
        CallAt(c, 0x0011EB50, 0x006A7700);  // 006A76FB call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 006A7700 xorps xmm0, xmm0
        Push(c, c.ebx);  // 006A7703 push ebx
        c.ecx = c.esp + 0xB0u;  // 006A7704 lea ecx, [esp+0xB0]
        Push(c, c.ecx);  // 006A770B push ecx
        c.edx = c.esp + 0xC0u;  // 006A770C lea edx, [esp+0xC0]
        Push(c, c.edx);  // 006A7713 push edx
        c.eax = c.esp + 0x8Cu;  // 006A7714 lea eax, [esp+0x8C]
        Push(c, c.eax);  // 006A771B push eax
        Push(c, c.esi);  // 006A771C push esi
        Push(c, c.edi);  // 006A771D push edi
        W8(c.esp + 0x204u, uint8_t(0x15u));  // 006A771E mov byte ptr [esp+0x204], 0x15
        W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 006A7726 movss [esp+0xC4], xmm0
        W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 006A772F movss [esp+0xC8], xmm0
        W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 006A7738 movss [esp+0xCC], xmm0
        W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 006A7741 movss [esp+0xD0], xmm0
        W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 006A774A movss [esp+0xD4], xmm0
        W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 006A7753 movss [esp+0xD8], xmm0
        CallAt(c, R32(0x9224F4u), 0x006A7762);  // 006A775C call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 006A7762 add esp, 0x18
        c.ecx = c.esp + 0x80u;  // 006A7765 lea ecx, [esp+0x80]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A776C mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7778);  // 006A7773 call 0x0011D640
        Push(c, 0x8174CCu);  // 006A7778 push 0x8174CC
        c.ecx = c.esp + 0x6Cu;  // 006A777D lea ecx, [esp+0x6C]
        CallAt(c, 0x0011EB50, 0x006A7786);  // 006A7781 call 0x0011EB50
        c.ecx = R32(0x921F94u);  // 006A7786 mov ecx, [0x00921F94]
        c.eax = R32(c.ecx + 0xA24u);  // 006A778C mov eax, [ecx+0xA24]
        W8(c.esp + 0x1ECu, uint8_t(0x16u));  // 006A7792 mov byte ptr [esp+0x1EC], 0x16
        Push(c, c.eax);  // 006A779A push eax
        c.edx = c.esp + 0x6Cu;  // 006A779B lea edx, [esp+0x6C]
        Push(c, c.edx);  // 006A779F push edx
        Push(c, c.edi);  // 006A77A0 push edi
        CallAt(c, R32(0x922548u), 0x006A77A7);  // 006A77A1 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 006A77A7 add esp, 0x0C
        c.ecx = c.esp + 0x68u;  // 006A77AA lea ecx, [esp+0x68]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A77AE mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A77BA);  // 006A77B5 call 0x0011D640
        Push(c, 0x8174ECu);  // 006A77BA push 0x8174EC
        c.ecx = c.esp + 0x3Cu;  // 006A77BF lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x006A77C8);  // 006A77C3 call 0x0011EB50
        Push(c, c.ebx);  // 006A77C8 push ebx
        Push(c, c.ebx);  // 006A77C9 push ebx
        Push(c, c.ebx);  // 006A77CA push ebx
        c.eax = c.esp + 0x44u;  // 006A77CB lea eax, [esp+0x44]
        Push(c, c.eax);  // 006A77CF push eax
        Push(c, c.esi);  // 006A77D0 push esi
        W8(c.esp + 0x200u, uint8_t(0x17u));  // 006A77D1 mov byte ptr [esp+0x200], 0x17
        CallAt(c, R32(0x9221DCu), 0x006A77DF);  // 006A77D9 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006A77DF add esp, 0x14
        c.ecx = c.esp + 0x38u;  // 006A77E2 lea ecx, [esp+0x38]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A77E6 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A77F2);  // 006A77ED call 0x0011D640
        goto loc_006A6F60;  // 006A77F2 jmp 0x006A6F60
    }
    c.ecx = c.esp + 0x10u;  // 006A77F7 lea ecx, [esp+0x10]
    Push(c, 0x8174C0u);  // 006A77FB push 0x8174C0
    Push(c, c.ecx);  // 006A7800 push ecx
    CallAt(c, 0x0011D7C0, 0x006A7806);  // 006A7801 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A7806 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006A780B jz 0x006A79D2
        c.edx = R32(0x921F94u);  // 006A7811 mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0x84Cu);  // 006A7817 mov eax, [edx+0x84C]
        Push(c, c.eax);  // 006A781D push eax
        CallAt(c, R32(0x922540u), 0x006A7824);  // 006A781E call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006A7824 add esp, 0x04
        Push(c, 0x83AB98u);  // 006A7827 push 0x83AB98
        c.ecx = c.esp + 0x40u;  // 006A782C lea ecx, [esp+0x40]
        CallAt(c, 0x0011EB50, 0x006A7835);  // 006A7830 call 0x0011EB50
        c.eax = c.esp + 0x1C0u;  // 006A7835 lea eax, [esp+0x1C0]
        Push(c, c.esi);  // 006A783C push esi
        Push(c, c.eax);  // 006A783D push eax
        W8(c.esp + 0x1F4u, uint8_t(0x18u));  // 006A783E mov byte ptr [esp+0x1F4], 0x18
        CallAt(c, R32(0x922B20u), 0x006A784C);  // 006A7846 call [0x00922B20]
        c.ecx = R32(c.eax);  // 006A784C mov ecx, [eax]
        W32(c.esp + 0xD8u, c.ecx);  // 006A784E mov [esp+0xD8], ecx
        c.edx = R32(c.eax + 0x4u);  // 006A7855 mov edx, [eax+0x04]
        W32(c.esp + 0xDCu, c.edx);  // 006A7858 mov [esp+0xDC], edx
        c.eax = R32(c.eax + 0x8u);  // 006A785F mov eax, [eax+0x08]
        Push(c, c.ebx);  // 006A7862 push ebx
        c.ecx = c.esp + 0xDCu;  // 006A7863 lea ecx, [esp+0xDC]
        Push(c, c.ecx);  // 006A786A push ecx
        c.edx = c.esp + 0x4Cu;  // 006A786B lea edx, [esp+0x4C]
        Push(c, c.edx);  // 006A786F push edx
        W32(c.esp + 0xECu, c.eax);  // 006A7870 mov [esp+0xEC], eax
        CallAt(c, R32(0x9222F0u), 0x006A787D);  // 006A7877 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006A787D add esp, 0x14
        c.ecx = c.esp + 0x3Cu;  // 006A7880 lea ecx, [esp+0x3C]
        c.edi = c.eax;  // 006A7884 mov edi, eax
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7886 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7892);  // 006A788D call 0x0011D640
        Push(c, 0x817578u);  // 006A7892 push 0x817578
        c.ecx = c.esp + 0x48u;  // 006A7897 lea ecx, [esp+0x48]
        CallAt(c, 0x0011EB50, 0x006A78A0);  // 006A789B call 0x0011EB50
        Push(c, c.ecx);  // 006A78A0 push ecx
        c.eax = c.esp + 0x48u;  // 006A78A1 lea eax, [esp+0x48]
        c.ecx = c.esp;  // 006A78A5 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006A78A7 mov [esp+0x18], esp
        Push(c, c.eax);  // 006A78AB push eax
        W8(c.esp + 0x1F4u, uint8_t(0x19u));  // 006A78AC mov byte ptr [esp+0x1F4], 0x19
        CallAt(c, 0x0011D5E0, 0x006A78B9);  // 006A78B4 call 0x0011D5E0
        Push(c, c.edi);  // 006A78B9 push edi
        CallAt(c, R32(0x922B54u), 0x006A78C0);  // 006A78BA call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 006A78C0 add esp, 0x08
        c.ecx = c.esp + 0x44u;  // 006A78C3 lea ecx, [esp+0x44]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A78C7 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A78D3);  // 006A78CE call 0x0011D640
        Push(c, 0x8174B8u);  // 006A78D3 push 0x8174B8
        c.ecx = c.esp + 0x50u;  // 006A78D8 lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x006A78E1);  // 006A78DC call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 006A78E1 xorps xmm0, xmm0
        Push(c, c.ebx);  // 006A78E4 push ebx
        c.ecx = c.esp + 0xECu;  // 006A78E5 lea ecx, [esp+0xEC]
        Push(c, c.ecx);  // 006A78EC push ecx
        c.edx = c.esp + 0x108u;  // 006A78ED lea edx, [esp+0x108]
        Push(c, c.edx);  // 006A78F4 push edx
        c.eax = c.esp + 0x58u;  // 006A78F5 lea eax, [esp+0x58]
        Push(c, c.eax);  // 006A78F9 push eax
        Push(c, c.esi);  // 006A78FA push esi
        Push(c, c.edi);  // 006A78FB push edi
        W8(c.esp + 0x204u, uint8_t(0x1Au));  // 006A78FC mov byte ptr [esp+0x204], 0x1A
        W32(c.esp + 0x100u, c.xmm[0].u[0]);  // 006A7904 movss [esp+0x100], xmm0
        W32(c.esp + 0x104u, c.xmm[0].u[0]);  // 006A790D movss [esp+0x104], xmm0
        W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 006A7916 movss [esp+0x108], xmm0
        W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 006A791F movss [esp+0x118], xmm0
        W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 006A7928 movss [esp+0x11C], xmm0
        W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 006A7931 movss [esp+0x120], xmm0
        CallAt(c, R32(0x9224F4u), 0x006A7940);  // 006A793A call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 006A7940 add esp, 0x18
        c.ecx = c.esp + 0x4Cu;  // 006A7943 lea ecx, [esp+0x4C]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7947 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7953);  // 006A794E call 0x0011D640
        Push(c, 0x8174A4u);  // 006A7953 push 0x8174A4
        c.ecx = c.esp + 0x58u;  // 006A7958 lea ecx, [esp+0x58]
        CallAt(c, 0x0011EB50, 0x006A7961);  // 006A795C call 0x0011EB50
        c.ecx = R32(0x921F94u);  // 006A7961 mov ecx, [0x00921F94]
        c.eax = R32(c.ecx + 0xA24u);  // 006A7967 mov eax, [ecx+0xA24]
        W8(c.esp + 0x1ECu, uint8_t(0x1Bu));  // 006A796D mov byte ptr [esp+0x1EC], 0x1B
        Push(c, c.eax);  // 006A7975 push eax
        c.edx = c.esp + 0x58u;  // 006A7976 lea edx, [esp+0x58]
        Push(c, c.edx);  // 006A797A push edx
        Push(c, c.edi);  // 006A797B push edi
        CallAt(c, R32(0x922548u), 0x006A7982);  // 006A797C call [0x00922548]
        c.esp = c.esp + 0xCu;  // 006A7982 add esp, 0x0C
        c.ecx = c.esp + 0x54u;  // 006A7985 lea ecx, [esp+0x54]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7989 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7995);  // 006A7990 call 0x0011D640
        Push(c, 0x8174C0u);  // 006A7995 push 0x8174C0
        c.ecx = c.esp + 0x60u;  // 006A799A lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x006A79A3);  // 006A799E call 0x0011EB50
        Push(c, c.ebx);  // 006A79A3 push ebx
        Push(c, c.ebx);  // 006A79A4 push ebx
        Push(c, c.ebx);  // 006A79A5 push ebx
        c.eax = c.esp + 0x68u;  // 006A79A6 lea eax, [esp+0x68]
        Push(c, c.eax);  // 006A79AA push eax
        Push(c, c.esi);  // 006A79AB push esi
        W8(c.esp + 0x200u, uint8_t(0x1Cu));  // 006A79AC mov byte ptr [esp+0x200], 0x1C
        CallAt(c, R32(0x9221DCu), 0x006A79BA);  // 006A79B4 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006A79BA add esp, 0x14
        c.ecx = c.esp + 0x5Cu;  // 006A79BD lea ecx, [esp+0x5C]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A79C1 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A79CD);  // 006A79C8 call 0x0011D640
        goto loc_006A6F60;  // 006A79CD jmp 0x006A6F60
    }
    c.ecx = c.esp + 0x10u;  // 006A79D2 lea ecx, [esp+0x10]
    Push(c, 0x817498u);  // 006A79D6 push 0x817498
    Push(c, c.ecx);  // 006A79DB push ecx
    CallAt(c, 0x0011D7C0, 0x006A79E1);  // 006A79DC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A79E1 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006A79E6 jz 0x006A7A25
        Push(c, 0x817498u);  // 006A79E8 push 0x817498
        c.ecx = c.esp + 0x68u;  // 006A79ED lea ecx, [esp+0x68]
        CallAt(c, 0x0011EB50, 0x006A79F6);  // 006A79F1 call 0x0011EB50
        Push(c, c.ebx);  // 006A79F6 push ebx
        Push(c, c.ebx);  // 006A79F7 push ebx
        Push(c, c.ebx);  // 006A79F8 push ebx
        c.edx = c.esp + 0x70u;  // 006A79F9 lea edx, [esp+0x70]
        Push(c, c.edx);  // 006A79FD push edx
        Push(c, c.esi);  // 006A79FE push esi
        W8(c.esp + 0x200u, uint8_t(0x1Du));  // 006A79FF mov byte ptr [esp+0x200], 0x1D
        CallAt(c, R32(0x9221DCu), 0x006A7A0D);  // 006A7A07 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006A7A0D add esp, 0x14
        c.ecx = c.esp + 0x64u;  // 006A7A10 lea ecx, [esp+0x64]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7A14 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7A20);  // 006A7A1B call 0x0011D640
        goto loc_006A6F60;  // 006A7A20 jmp 0x006A6F60
    }
    c.eax = c.esp + 0x10u;  // 006A7A25 lea eax, [esp+0x10]
    Push(c, 0x81748Cu);  // 006A7A29 push 0x81748C
    Push(c, c.eax);  // 006A7A2E push eax
    CallAt(c, 0x0011D7C0, 0x006A7A34);  // 006A7A2F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A7A34 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006A7A39 jz 0x006A7A78
        Push(c, 0x81748Cu);  // 006A7A3B push 0x81748C
        c.ecx = c.esp + 0x70u;  // 006A7A40 lea ecx, [esp+0x70]
        CallAt(c, 0x0011EB50, 0x006A7A49);  // 006A7A44 call 0x0011EB50
        Push(c, c.ebx);  // 006A7A49 push ebx
        Push(c, c.ebx);  // 006A7A4A push ebx
        Push(c, c.ebx);  // 006A7A4B push ebx
        c.ecx = c.esp + 0x78u;  // 006A7A4C lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 006A7A50 push ecx
        Push(c, c.esi);  // 006A7A51 push esi
        W8(c.esp + 0x200u, uint8_t(0x1Eu));  // 006A7A52 mov byte ptr [esp+0x200], 0x1E
        CallAt(c, R32(0x9221DCu), 0x006A7A60);  // 006A7A5A call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006A7A60 add esp, 0x14
        c.ecx = c.esp + 0x6Cu;  // 006A7A63 lea ecx, [esp+0x6C]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7A67 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7A73);  // 006A7A6E call 0x0011D640
        goto loc_006A6F60;  // 006A7A73 jmp 0x006A6F60
    }
    c.edx = c.esp + 0x10u;  // 006A7A78 lea edx, [esp+0x10]
    Push(c, 0x817480u);  // 006A7A7C push 0x817480
    Push(c, c.edx);  // 006A7A81 push edx
    CallAt(c, 0x0011D7C0, 0x006A7A87);  // 006A7A82 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A7A87 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006A6F60;  // 006A7A8C jz 0x006A6F60
    c.eax = R32(0x921F94u);  // 006A7A92 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x894u);  // 006A7A97 mov eax, [eax+0x894]
    Push(c, c.eax);  // 006A7A9D push eax
    CallAt(c, R32(0x922540u), 0x006A7AA4);  // 006A7A9E call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006A7AA4 add esp, 0x04
    Push(c, 0x83AB98u);  // 006A7AA7 push 0x83AB98
    c.ecx = c.esp + 0x78u;  // 006A7AAC lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x006A7AB5);  // 006A7AB0 call 0x0011EB50
    c.ecx = c.esp + 0x1D8u;  // 006A7AB5 lea ecx, [esp+0x1D8]
    Push(c, c.ecx);  // 006A7ABC push ecx
    c.ecx = c.esp + 0x1F8u;  // 006A7ABD lea ecx, [esp+0x1F8]
    W8(c.esp + 0x1F0u, uint8_t(0x1Fu));  // 006A7AC4 mov byte ptr [esp+0x1F0], 0x1F
    CallAt(c, 0x00119DA0, 0x006A7AD1);  // 006A7ACC call 0x00119DA0
    Push(c, c.ebx);  // 006A7AD1 push ebx
    Push(c, c.eax);  // 006A7AD2 push eax
    c.edx = c.esp + 0x7Cu;  // 006A7AD3 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 006A7AD7 push edx
    CallAt(c, R32(0x9222F0u), 0x006A7ADE);  // 006A7AD8 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006A7ADE add esp, 0x0C
    c.ecx = c.esp + 0x74u;  // 006A7AE1 lea ecx, [esp+0x74]
    c.edi = c.eax;  // 006A7AE5 mov edi, eax
    W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7AE7 mov byte ptr [esp+0x1EC], bl
    CallAt(c, 0x0011D640, 0x006A7AF3);  // 006A7AEE call 0x0011D640
    Push(c, 0x817578u);  // 006A7AF3 push 0x817578
    c.ecx = c.esp + 0x24u;  // 006A7AF8 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006A7B01);  // 006A7AFC call 0x0011EB50
    Push(c, c.ecx);  // 006A7B01 push ecx
    c.eax = c.esp + 0x24u;  // 006A7B02 lea eax, [esp+0x24]
    c.ecx = c.esp;  // 006A7B06 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006A7B08 mov [esp+0x18], esp
    Push(c, c.eax);  // 006A7B0C push eax
    W8(c.esp + 0x1F4u, uint8_t(0x20u));  // 006A7B0D mov byte ptr [esp+0x1F4], 0x20
    CallAt(c, 0x0011D5E0, 0x006A7B1A);  // 006A7B15 call 0x0011D5E0
    Push(c, c.edi);  // 006A7B1A push edi
    CallAt(c, R32(0x922B54u), 0x006A7B21);  // 006A7B1B call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006A7B21 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 006A7B24 lea ecx, [esp+0x20]
    W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7B28 mov byte ptr [esp+0x1EC], bl
    CallAt(c, 0x0011D640, 0x006A7B34);  // 006A7B2F call 0x0011D640
    Push(c, 0x817474u);  // 006A7B34 push 0x817474
    c.ecx = c.esp + 0x88u;  // 006A7B39 lea ecx, [esp+0x88]
    CallAt(c, 0x0011EB50, 0x006A7B45);  // 006A7B40 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006A7B45 xorps xmm0, xmm0
    Push(c, c.ebx);  // 006A7B48 push ebx
    c.ecx = c.esp + 0x11Cu;  // 006A7B49 lea ecx, [esp+0x11C]
    Push(c, c.ecx);  // 006A7B50 push ecx
    c.edx = c.esp + 0x138u;  // 006A7B51 lea edx, [esp+0x138]
    Push(c, c.edx);  // 006A7B58 push edx
    c.eax = c.esp + 0x90u;  // 006A7B59 lea eax, [esp+0x90]
    Push(c, c.eax);  // 006A7B60 push eax
    Push(c, c.esi);  // 006A7B61 push esi
    Push(c, c.edi);  // 006A7B62 push edi
    W8(c.esp + 0x204u, uint8_t(0x21u));  // 006A7B63 mov byte ptr [esp+0x204], 0x21
    W32(c.esp + 0x130u, c.xmm[0].u[0]);  // 006A7B6B movss [esp+0x130], xmm0
    W32(c.esp + 0x134u, c.xmm[0].u[0]);  // 006A7B74 movss [esp+0x134], xmm0
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 006A7B7D movss [esp+0x138], xmm0
    W32(c.esp + 0x148u, c.xmm[0].u[0]);  // 006A7B86 movss [esp+0x148], xmm0
    W32(c.esp + 0x14Cu, c.xmm[0].u[0]);  // 006A7B8F movss [esp+0x14C], xmm0
    W32(c.esp + 0x150u, c.xmm[0].u[0]);  // 006A7B98 movss [esp+0x150], xmm0
    CallAt(c, R32(0x9224F4u), 0x006A7BA7);  // 006A7BA1 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006A7BA7 add esp, 0x18
    c.ecx = c.esp + 0x84u;  // 006A7BAA lea ecx, [esp+0x84]
    W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7BB1 mov byte ptr [esp+0x1EC], bl
    CallAt(c, 0x0011D640, 0x006A7BBD);  // 006A7BB8 call 0x0011D640
    Push(c, 0x817460u);  // 006A7BBD push 0x817460
    c.ecx = c.esp + 0x20u;  // 006A7BC2 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006A7BCB);  // 006A7BC6 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006A7BCB mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0xA24u);  // 006A7BD1 mov eax, [ecx+0xA24]
    Push(c, c.eax);  // 006A7BD7 push eax
    c.edx = c.esp + 0x20u;  // 006A7BD8 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006A7BDC push edx
    Push(c, c.edi);  // 006A7BDD push edi
    W8(c.esp + 0x1F8u, uint8_t(0x22u));  // 006A7BDE mov byte ptr [esp+0x1F8], 0x22
    CallAt(c, R32(0x922548u), 0x006A7BEC);  // 006A7BE6 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006A7BEC add esp, 0x0C
    W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7BEF mov byte ptr [esp+0x1EC], bl
    c.ecx = c.esp + 0x1Cu;  // 006A7BF6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x006A7BFF);  // 006A7BFA call 0x0011D640
    Push(c, 0x817480u);  // 006A7BFF push 0x817480
    c.ecx = c.esp + 0x2Cu;  // 006A7C04 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006A7C0D);  // 006A7C08 call 0x0011EB50
    Push(c, c.ebx);  // 006A7C0D push ebx
    Push(c, c.ebx);  // 006A7C0E push ebx
    Push(c, c.ebx);  // 006A7C0F push ebx
    c.eax = c.esp + 0x34u;  // 006A7C10 lea eax, [esp+0x34]
    Push(c, c.eax);  // 006A7C14 push eax
    Push(c, c.esi);  // 006A7C15 push esi
    W8(c.esp + 0x200u, uint8_t(0x23u));  // 006A7C16 mov byte ptr [esp+0x200], 0x23
    CallAt(c, R32(0x9221DCu), 0x006A7C24);  // 006A7C1E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006A7C24 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 006A7C27 lea ecx, [esp+0x28]
    W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7C2B mov byte ptr [esp+0x1EC], bl
    CallAt(c, 0x0011D640, 0x006A7C37);  // 006A7C32 call 0x0011D640
    goto loc_006A6F60;  // 006A7C37 jmp 0x006A6F60
}

// BroLvl_omaha_beach_RunOnLoop_6A6F5D (006A6F5D): a piece of FUN_006a6d80 (+0x1DD); the texts lci_exp1, script_model, delete_me, tag_top, v_lci_sink_topmesh_d1, tag_mast, v_lci_sink_mast_d1, tag_tower, v_lci_sink_tower_d1, tag_rail, v_lci_sink_rail_d1, lci_exp2, tag_back, v_lci_sink_back_d1, lci_exp3, tag_mid, v_lci_sink_mid_d1, lci_exp4, lci_exp5, lci_exp6, tag_front, v_lci_sink_front_d1; calls BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_Equals, ScriptString_FromText, ScriptString_Release, ScriptString_Copy, ScrVec_Call22B20; the script interface's 0x922540, 0x922B20, 0x9222F0, 0x922B54, 0x9224F4, 0x922548, 0x9221DC; a loop; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_RunOnLoop_6A6F5D(X86Context& c) {
    c.ecx = c.ecx;  // 006A6F5D lea ecx, [ecx]
loc_006A6F60:
    c.ecx = c.esp + 0x10u;  // 006A6F60 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006A6F64 push ecx
    Push(c, c.ebp);  // 006A6F65 push ebp
    Push(c, c.ecx);  // 006A6F66 push ecx
    c.eax = c.esp;  // 006A6F67 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006A6F69 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006A6F6D mov [eax], esi
    CallAt(c, 0x004B14F0, 0x006A6F74);  // 006A6F6F call 0x004B14F0
    c.edx = c.esp + 0x1Cu;  // 006A6F74 lea edx, [esp+0x1C]
    Push(c, 0x817584u);  // 006A6F78 push 0x817584
    Push(c, c.edx);  // 006A6F7D push edx
    CallAt(c, 0x0011D7C0, 0x006A6F83);  // 006A6F7E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 006A6F83 add esp, 0x14
    if ((c.eax & 0xFF) != 0) {  // 006A6F88 jz 0x006A760A
        c.eax = R32(0x921F94u);  // 006A6F8E mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0x9E8u);  // 006A6F93 mov eax, [eax+0x9E8]
        Push(c, c.eax);  // 006A6F99 push eax
        CallAt(c, R32(0x922540u), 0x006A6FA0);  // 006A6F9A call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006A6FA0 add esp, 0x04
        Push(c, 0x83AB98u);  // 006A6FA3 push 0x83AB98
        c.ecx = c.esp + 0x1Cu;  // 006A6FA8 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x006A6FB1);  // 006A6FAC call 0x0011EB50
        c.ecx = c.esp + 0x190u;  // 006A6FB1 lea ecx, [esp+0x190]
        Push(c, c.esi);  // 006A6FB8 push esi
        Push(c, c.ecx);  // 006A6FB9 push ecx
        W8(c.esp + 0x1F4u, uint8_t(0x2u));  // 006A6FBA mov byte ptr [esp+0x1F4], 0x02
        CallAt(c, R32(0x922B20u), 0x006A6FC8);  // 006A6FC2 call [0x00922B20]
        c.edx = R32(c.eax);  // 006A6FC8 mov edx, [eax]
        W32(c.esp + 0xA8u, c.edx);  // 006A6FCA mov [esp+0xA8], edx
        c.ecx = R32(c.eax + 0x4u);  // 006A6FD1 mov ecx, [eax+0x04]
        W32(c.esp + 0xACu, c.ecx);  // 006A6FD4 mov [esp+0xAC], ecx
        c.edx = R32(c.eax + 0x8u);  // 006A6FDB mov edx, [eax+0x08]
        Push(c, c.ebx);  // 006A6FDE push ebx
        c.eax = c.esp + 0xACu;  // 006A6FDF lea eax, [esp+0xAC]
        Push(c, c.eax);  // 006A6FE6 push eax
        c.ecx = c.esp + 0x28u;  // 006A6FE7 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 006A6FEB push ecx
        W32(c.esp + 0xBCu, c.edx);  // 006A6FEC mov [esp+0xBC], edx
        CallAt(c, R32(0x9222F0u), 0x006A6FF9);  // 006A6FF3 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006A6FF9 add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 006A6FFC lea ecx, [esp+0x18]
        c.edi = c.eax;  // 006A7000 mov edi, eax
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7002 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A700E);  // 006A7009 call 0x0011D640
        Push(c, 0x817578u);  // 006A700E push 0x817578
        c.ecx = c.esp + 0x80u;  // 006A7013 lea ecx, [esp+0x80]
        CallAt(c, 0x0011EB50, 0x006A701F);  // 006A701A call 0x0011EB50
        Push(c, c.ecx);  // 006A701F push ecx
        c.edx = c.esp + 0x80u;  // 006A7020 lea edx, [esp+0x80]
        c.ecx = c.esp;  // 006A7027 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006A7029 mov [esp+0x18], esp
        Push(c, c.edx);  // 006A702D push edx
        W8(c.esp + 0x1F4u, uint8_t(0x3u));  // 006A702E mov byte ptr [esp+0x1F4], 0x03
        CallAt(c, 0x0011D5E0, 0x006A703B);  // 006A7036 call 0x0011D5E0
        Push(c, c.edi);  // 006A703B push edi
        CallAt(c, R32(0x922B54u), 0x006A7042);  // 006A703C call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 006A7042 add esp, 0x08
        c.ecx = c.esp + 0x7Cu;  // 006A7045 lea ecx, [esp+0x7C]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7049 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7055);  // 006A7050 call 0x0011D640
        Push(c, 0x817570u);  // 006A7055 push 0x817570
        c.ecx = c.esp + 0x28u;  // 006A705A lea ecx, [esp+0x28]
        CallAt(c, 0x0011EB50, 0x006A7063);  // 006A705E call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 006A7063 xorps xmm0, xmm0
        Push(c, c.ebx);  // 006A7066 push ebx
        c.eax = c.esp + 0x188u;  // 006A7067 lea eax, [esp+0x188]
        Push(c, c.eax);  // 006A706E push eax
        c.ecx = c.esp + 0xCCu;  // 006A706F lea ecx, [esp+0xCC]
        Push(c, c.ecx);  // 006A7076 push ecx
        c.edx = c.esp + 0x30u;  // 006A7077 lea edx, [esp+0x30]
        Push(c, c.edx);  // 006A707B push edx
        Push(c, c.esi);  // 006A707C push esi
        Push(c, c.edi);  // 006A707D push edi
        W8(c.esp + 0x204u, uint8_t(0x4u));  // 006A707E mov byte ptr [esp+0x204], 0x04
        W32(c.esp + 0x19Cu, c.xmm[0].u[0]);  // 006A7086 movss [esp+0x19C], xmm0
        W32(c.esp + 0x1A0u, c.xmm[0].u[0]);  // 006A708F movss [esp+0x1A0], xmm0
        W32(c.esp + 0x1A4u, c.xmm[0].u[0]);  // 006A7098 movss [esp+0x1A4], xmm0
        W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 006A70A1 movss [esp+0xDC], xmm0
        W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 006A70AA movss [esp+0xE0], xmm0
        W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 006A70B3 movss [esp+0xE4], xmm0
        CallAt(c, R32(0x9224F4u), 0x006A70C2);  // 006A70BC call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 006A70C2 add esp, 0x18
        c.ecx = c.esp + 0x24u;  // 006A70C5 lea ecx, [esp+0x24]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A70C9 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A70D5);  // 006A70D0 call 0x0011D640
        Push(c, 0x817558u);  // 006A70D5 push 0x817558
        c.ecx = c.esp + 0x34u;  // 006A70DA lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x006A70E3);  // 006A70DE call 0x0011EB50
        c.eax = R32(0x921F94u);  // 006A70E3 mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0xA24u);  // 006A70E8 mov eax, [eax+0xA24]
        W8(c.esp + 0x1ECu, uint8_t(0x5u));  // 006A70EE mov byte ptr [esp+0x1EC], 0x05
        Push(c, c.eax);  // 006A70F6 push eax
        c.ecx = c.esp + 0x34u;  // 006A70F7 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 006A70FB push ecx
        Push(c, c.edi);  // 006A70FC push edi
        CallAt(c, R32(0x922548u), 0x006A7103);  // 006A70FD call [0x00922548]
        c.esp = c.esp + 0xCu;  // 006A7103 add esp, 0x0C
        c.ecx = c.esp + 0x30u;  // 006A7106 lea ecx, [esp+0x30]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A710A mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7116);  // 006A7111 call 0x0011D640
        c.edx = R32(0x921F94u);  // 006A7116 mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0xA04u);  // 006A711C mov eax, [edx+0xA04]
        Push(c, c.eax);  // 006A7122 push eax
        CallAt(c, R32(0x922540u), 0x006A7129);  // 006A7123 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006A7129 add esp, 0x04
        Push(c, 0x83AB98u);  // 006A712C push 0x83AB98
        c.ecx = c.esp + 0x90u;  // 006A7131 lea ecx, [esp+0x90]
        CallAt(c, 0x0011EB50, 0x006A713D);  // 006A7138 call 0x0011EB50
        c.eax = c.esp + 0x1CCu;  // 006A713D lea eax, [esp+0x1CC]
        Push(c, c.esi);  // 006A7144 push esi
        Push(c, c.eax);  // 006A7145 push eax
        W8(c.esp + 0x1F4u, uint8_t(0x6u));  // 006A7146 mov byte ptr [esp+0x1F4], 0x06
        CallAt(c, R32(0x922B20u), 0x006A7154);  // 006A714E call [0x00922B20]
        c.ecx = R32(c.eax);  // 006A7154 mov ecx, [eax]
        W32(c.esp + 0x180u, c.ecx);  // 006A7156 mov [esp+0x180], ecx
        c.edx = R32(c.eax + 0x4u);  // 006A715D mov edx, [eax+0x04]
        W32(c.esp + 0x184u, c.edx);  // 006A7160 mov [esp+0x184], edx
        c.eax = R32(c.eax + 0x8u);  // 006A7167 mov eax, [eax+0x08]
        Push(c, c.ebx);  // 006A716A push ebx
        c.ecx = c.esp + 0x184u;  // 006A716B lea ecx, [esp+0x184]
        Push(c, c.ecx);  // 006A7172 push ecx
        c.edx = c.esp + 0x9Cu;  // 006A7173 lea edx, [esp+0x9C]
        Push(c, c.edx);  // 006A717A push edx
        W32(c.esp + 0x194u, c.eax);  // 006A717B mov [esp+0x194], eax
        CallAt(c, R32(0x9222F0u), 0x006A7188);  // 006A7182 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006A7188 add esp, 0x14
        c.ecx = c.esp + 0x8Cu;  // 006A718B lea ecx, [esp+0x8C]
        c.edi = c.eax;  // 006A7192 mov edi, eax
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7194 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A71A0);  // 006A719B call 0x0011D640
        Push(c, 0x817578u);  // 006A71A0 push 0x817578
        c.ecx = c.esp + 0x30u;  // 006A71A5 lea ecx, [esp+0x30]
        CallAt(c, 0x0011EB50, 0x006A71AE);  // 006A71A9 call 0x0011EB50
        Push(c, c.ecx);  // 006A71AE push ecx
        c.eax = c.esp + 0x30u;  // 006A71AF lea eax, [esp+0x30]
        c.ecx = c.esp;  // 006A71B3 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006A71B5 mov [esp+0x18], esp
        Push(c, c.eax);  // 006A71B9 push eax
        W8(c.esp + 0x1F4u, uint8_t(0x7u));  // 006A71BA mov byte ptr [esp+0x1F4], 0x07
        CallAt(c, 0x0011D5E0, 0x006A71C7);  // 006A71C2 call 0x0011D5E0
        Push(c, c.edi);  // 006A71C7 push edi
        CallAt(c, R32(0x922B54u), 0x006A71CE);  // 006A71C8 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 006A71CE add esp, 0x08
        c.ecx = c.esp + 0x2Cu;  // 006A71D1 lea ecx, [esp+0x2C]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A71D5 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A71E1);  // 006A71DC call 0x0011D640
        Push(c, 0x81754Cu);  // 006A71E1 push 0x81754C
        c.ecx = c.esp + 0x98u;  // 006A71E6 lea ecx, [esp+0x98]
        CallAt(c, 0x0011EB50, 0x006A71F2);  // 006A71ED call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 006A71F2 xorps xmm0, xmm0
        Push(c, c.ebx);  // 006A71F5 push ebx
        c.ecx = c.esp + 0xE0u;  // 006A71F6 lea ecx, [esp+0xE0]
        Push(c, c.ecx);  // 006A71FD push ecx
        c.edx = c.esp + 0x168u;  // 006A71FE lea edx, [esp+0x168]
        Push(c, c.edx);  // 006A7205 push edx
        c.eax = c.esp + 0xA0u;  // 006A7206 lea eax, [esp+0xA0]
        Push(c, c.eax);  // 006A720D push eax
        Push(c, c.esi);  // 006A720E push esi
        Push(c, c.edi);  // 006A720F push edi
        W8(c.esp + 0x204u, uint8_t(0x8u));  // 006A7210 mov byte ptr [esp+0x204], 0x08
        W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 006A7218 movss [esp+0xF4], xmm0
        W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 006A7221 movss [esp+0xF8], xmm0
        W32(c.esp + 0xFCu, c.xmm[0].u[0]);  // 006A722A movss [esp+0xFC], xmm0
        W32(c.esp + 0x178u, c.xmm[0].u[0]);  // 006A7233 movss [esp+0x178], xmm0
        W32(c.esp + 0x17Cu, c.xmm[0].u[0]);  // 006A723C movss [esp+0x17C], xmm0
        W32(c.esp + 0x180u, c.xmm[0].u[0]);  // 006A7245 movss [esp+0x180], xmm0
        CallAt(c, R32(0x9224F4u), 0x006A7254);  // 006A724E call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 006A7254 add esp, 0x18
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7257 mov byte ptr [esp+0x1EC], bl
        c.ecx = c.esp + 0x94u;  // 006A725E lea ecx, [esp+0x94]
        CallAt(c, 0x0011D640, 0x006A726A);  // 006A7265 call 0x0011D640
        Push(c, 0x817538u);  // 006A726A push 0x817538
        c.ecx = c.esp + 0x38u;  // 006A726F lea ecx, [esp+0x38]
        CallAt(c, 0x0011EB50, 0x006A7278);  // 006A7273 call 0x0011EB50
        c.ecx = R32(0x921F94u);  // 006A7278 mov ecx, [0x00921F94]
        c.eax = R32(c.ecx + 0xA24u);  // 006A727E mov eax, [ecx+0xA24]
        Push(c, c.eax);  // 006A7284 push eax
        c.edx = c.esp + 0x38u;  // 006A7285 lea edx, [esp+0x38]
        Push(c, c.edx);  // 006A7289 push edx
        Push(c, c.edi);  // 006A728A push edi
        W8(c.esp + 0x1F8u, uint8_t(0x9u));  // 006A728B mov byte ptr [esp+0x1F8], 0x09
        CallAt(c, R32(0x922548u), 0x006A7299);  // 006A7293 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 006A7299 add esp, 0x0C
        c.ecx = c.esp + 0x34u;  // 006A729C lea ecx, [esp+0x34]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A72A0 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A72AC);  // 006A72A7 call 0x0011D640
        c.eax = R32(0x921F94u);  // 006A72AC mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0x9ACu);  // 006A72B1 mov eax, [eax+0x9AC]
        Push(c, c.eax);  // 006A72B7 push eax
        CallAt(c, R32(0x922540u), 0x006A72BE);  // 006A72B8 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006A72BE add esp, 0x04
        Push(c, 0x83AB98u);  // 006A72C1 push 0x83AB98
        c.ecx = c.esp + 0xA0u;  // 006A72C6 lea ecx, [esp+0xA0]
        CallAt(c, 0x0011EB50, 0x006A72D2);  // 006A72CD call 0x0011EB50
        c.ecx = c.esp + 0x1B4u;  // 006A72D2 lea ecx, [esp+0x1B4]
        Push(c, c.esi);  // 006A72D9 push esi
        Push(c, c.ecx);  // 006A72DA push ecx
        W8(c.esp + 0x1F4u, uint8_t(0xAu));  // 006A72DB mov byte ptr [esp+0x1F4], 0x0A
        CallAt(c, R32(0x922B20u), 0x006A72E9);  // 006A72E3 call [0x00922B20]
        c.edx = R32(c.eax);  // 006A72E9 mov edx, [eax]
        W32(c.esp + 0xFCu, c.edx);  // 006A72EB mov [esp+0xFC], edx
        c.ecx = R32(c.eax + 0x4u);  // 006A72F2 mov ecx, [eax+0x04]
        W32(c.esp + 0x100u, c.ecx);  // 006A72F5 mov [esp+0x100], ecx
        c.edx = R32(c.eax + 0x8u);  // 006A72FC mov edx, [eax+0x08]
        Push(c, c.ebx);  // 006A72FF push ebx
        c.eax = c.esp + 0x100u;  // 006A7300 lea eax, [esp+0x100]
        Push(c, c.eax);  // 006A7307 push eax
        c.ecx = c.esp + 0xACu;  // 006A7308 lea ecx, [esp+0xAC]
        Push(c, c.ecx);  // 006A730F push ecx
        W32(c.esp + 0x110u, c.edx);  // 006A7310 mov [esp+0x110], edx
        CallAt(c, R32(0x9222F0u), 0x006A731D);  // 006A7317 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006A731D add esp, 0x14
        c.ecx = c.esp + 0x9Cu;  // 006A7320 lea ecx, [esp+0x9C]
        c.edi = c.eax;  // 006A7327 mov edi, eax
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7329 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7335);  // 006A7330 call 0x0011D640
        Push(c, 0x817578u);  // 006A7335 push 0x817578
        c.ecx = c.esp + 0x94u;  // 006A733A lea ecx, [esp+0x94]
        CallAt(c, 0x0011EB50, 0x006A7346);  // 006A7341 call 0x0011EB50
        Push(c, c.ecx);  // 006A7346 push ecx
        c.edx = c.esp + 0x94u;  // 006A7347 lea edx, [esp+0x94]
        c.ecx = c.esp;  // 006A734E mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006A7350 mov [esp+0x18], esp
        Push(c, c.edx);  // 006A7354 push edx
        W8(c.esp + 0x1F4u, uint8_t(0xBu));  // 006A7355 mov byte ptr [esp+0x1F4], 0x0B
        CallAt(c, 0x0011D5E0, 0x006A7362);  // 006A735D call 0x0011D5E0
        Push(c, c.edi);  // 006A7362 push edi
        CallAt(c, R32(0x922B54u), 0x006A7369);  // 006A7363 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 006A7369 add esp, 0x08
        c.ecx = c.esp + 0x90u;  // 006A736C lea ecx, [esp+0x90]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7373 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A737F);  // 006A737A call 0x0011D640
        Push(c, 0x81752Cu);  // 006A737F push 0x81752C
        c.ecx = c.esp + 0x44u;  // 006A7384 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x006A738D);  // 006A7388 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 006A738D xorps xmm0, xmm0
        Push(c, c.ebx);  // 006A7390 push ebx
        c.eax = c.esp + 0x14Cu;  // 006A7391 lea eax, [esp+0x14C]
        W8(c.esp + 0x1F0u, uint8_t(0xCu));  // 006A7398 mov byte ptr [esp+0x1F0], 0x0C
        W32(c.esp + 0x14Cu, c.xmm[0].u[0]);  // 006A73A0 movss [esp+0x14C], xmm0
        W32(c.esp + 0x150u, c.xmm[0].u[0]);  // 006A73A9 movss [esp+0x150], xmm0
        W32(c.esp + 0x154u, c.xmm[0].u[0]);  // 006A73B2 movss [esp+0x154], xmm0
        W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 006A73BB movss [esp+0x110], xmm0
        W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 006A73C4 movss [esp+0x114], xmm0
        W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 006A73CD movss [esp+0x118], xmm0
        Push(c, c.eax);  // 006A73D6 push eax
        c.ecx = c.esp + 0x114u;  // 006A73D7 lea ecx, [esp+0x114]
        Push(c, c.ecx);  // 006A73DE push ecx
        c.edx = c.esp + 0x4Cu;  // 006A73DF lea edx, [esp+0x4C]
        Push(c, c.edx);  // 006A73E3 push edx
        Push(c, c.esi);  // 006A73E4 push esi
        Push(c, c.edi);  // 006A73E5 push edi
        CallAt(c, R32(0x9224F4u), 0x006A73EC);  // 006A73E6 call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 006A73EC add esp, 0x18
        c.ecx = c.esp + 0x40u;  // 006A73EF lea ecx, [esp+0x40]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A73F3 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A73FF);  // 006A73FA call 0x0011D640
        Push(c, 0x817518u);  // 006A73FF push 0x817518
        c.ecx = c.esp + 0x74u;  // 006A7404 lea ecx, [esp+0x74]
        CallAt(c, 0x0011EB50, 0x006A740D);  // 006A7408 call 0x0011EB50
        c.eax = R32(0x921F94u);  // 006A740D mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0xA24u);  // 006A7412 mov eax, [eax+0xA24]
        Push(c, c.eax);  // 006A7418 push eax
        c.ecx = c.esp + 0x74u;  // 006A7419 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 006A741D push ecx
        Push(c, c.edi);  // 006A741E push edi
        W8(c.esp + 0x1F8u, uint8_t(0xDu));  // 006A741F mov byte ptr [esp+0x1F8], 0x0D
        CallAt(c, R32(0x922548u), 0x006A742D);  // 006A7427 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 006A742D add esp, 0x0C
        c.ecx = c.esp + 0x70u;  // 006A7430 lea ecx, [esp+0x70]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7434 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7440);  // 006A743B call 0x0011D640
        c.edx = R32(0x921F94u);  // 006A7440 mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0xA58u);  // 006A7446 mov eax, [edx+0xA58]
        Push(c, c.eax);  // 006A744C push eax
        CallAt(c, R32(0x922540u), 0x006A7453);  // 006A744D call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006A7453 add esp, 0x04
        Push(c, 0x83AB98u);  // 006A7456 push 0x83AB98
        c.ecx = c.esp + 0x4Cu;  // 006A745B lea ecx, [esp+0x4C]
        CallAt(c, 0x0011EB50, 0x006A7464);  // 006A745F call 0x0011EB50
        c.eax = c.esp + 0x19Cu;  // 006A7464 lea eax, [esp+0x19C]
        Push(c, c.esi);  // 006A746B push esi
        Push(c, c.eax);  // 006A746C push eax
        W8(c.esp + 0x1F4u, uint8_t(0xEu));  // 006A746D mov byte ptr [esp+0x1F4], 0x0E
        CallAt(c, R32(0x922B20u), 0x006A747B);  // 006A7475 call [0x00922B20]
        c.ecx = R32(c.eax);  // 006A747B mov ecx, [eax]
        W32(c.esp + 0x15Cu, c.ecx);  // 006A747D mov [esp+0x15C], ecx
        c.edx = R32(c.eax + 0x4u);  // 006A7484 mov edx, [eax+0x04]
        W32(c.esp + 0x160u, c.edx);  // 006A7487 mov [esp+0x160], edx
        c.eax = R32(c.eax + 0x8u);  // 006A748E mov eax, [eax+0x08]
        Push(c, c.ebx);  // 006A7491 push ebx
        c.ecx = c.esp + 0x160u;  // 006A7492 lea ecx, [esp+0x160]
        Push(c, c.ecx);  // 006A7499 push ecx
        c.edx = c.esp + 0x58u;  // 006A749A lea edx, [esp+0x58]
        Push(c, c.edx);  // 006A749E push edx
        W32(c.esp + 0x170u, c.eax);  // 006A749F mov [esp+0x170], eax
        CallAt(c, R32(0x9222F0u), 0x006A74AC);  // 006A74A6 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006A74AC add esp, 0x14
        c.ecx = c.esp + 0x48u;  // 006A74AF lea ecx, [esp+0x48]
        c.edi = c.eax;  // 006A74B3 mov edi, eax
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A74B5 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A74C1);  // 006A74BC call 0x0011D640
        Push(c, 0x817578u);  // 006A74C1 push 0x817578
        c.ecx = c.esp + 0x8Cu;  // 006A74C6 lea ecx, [esp+0x8C]
        CallAt(c, 0x0011EB50, 0x006A74D2);  // 006A74CD call 0x0011EB50
        Push(c, c.ecx);  // 006A74D2 push ecx
        c.eax = c.esp + 0x8Cu;  // 006A74D3 lea eax, [esp+0x8C]
        c.ecx = c.esp;  // 006A74DA mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006A74DC mov [esp+0x18], esp
        Push(c, c.eax);  // 006A74E0 push eax
        W8(c.esp + 0x1F4u, uint8_t(0xFu));  // 006A74E1 mov byte ptr [esp+0x1F4], 0x0F
        CallAt(c, 0x0011D5E0, 0x006A74EE);  // 006A74E9 call 0x0011D5E0
        Push(c, c.edi);  // 006A74EE push edi
        CallAt(c, R32(0x922B54u), 0x006A74F5);  // 006A74EF call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 006A74F5 add esp, 0x08
        c.ecx = c.esp + 0x88u;  // 006A74F8 lea ecx, [esp+0x88]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A74FF mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A750B);  // 006A7506 call 0x0011D640
        Push(c, 0x81750Cu);  // 006A750B push 0x81750C
        c.ecx = c.esp + 0x54u;  // 006A7510 lea ecx, [esp+0x54]
        CallAt(c, 0x0011EB50, 0x006A7519);  // 006A7514 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 006A7519 xorps xmm0, xmm0
        W8(c.esp + 0x1ECu, uint8_t(0x10u));  // 006A751C mov byte ptr [esp+0x1EC], 0x10
        Push(c, c.ebx);  // 006A7524 push ebx
        c.ecx = c.esp + 0x128u;  // 006A7525 lea ecx, [esp+0x128]
        Push(c, c.ecx);  // 006A752C push ecx
        c.edx = c.esp + 0x174u;  // 006A752D lea edx, [esp+0x174]
        Push(c, c.edx);  // 006A7534 push edx
        c.eax = c.esp + 0x5Cu;  // 006A7535 lea eax, [esp+0x5C]
        Push(c, c.eax);  // 006A7539 push eax
        Push(c, c.esi);  // 006A753A push esi
        Push(c, c.edi);  // 006A753B push edi
        W32(c.esp + 0x13Cu, c.xmm[0].u[0]);  // 006A753C movss [esp+0x13C], xmm0
        W32(c.esp + 0x140u, c.xmm[0].u[0]);  // 006A7545 movss [esp+0x140], xmm0
        W32(c.esp + 0x144u, c.xmm[0].u[0]);  // 006A754E movss [esp+0x144], xmm0
        W32(c.esp + 0x184u, c.xmm[0].u[0]);  // 006A7557 movss [esp+0x184], xmm0
        W32(c.esp + 0x188u, c.xmm[0].u[0]);  // 006A7560 movss [esp+0x188], xmm0
        W32(c.esp + 0x18Cu, c.xmm[0].u[0]);  // 006A7569 movss [esp+0x18C], xmm0
        CallAt(c, R32(0x9224F4u), 0x006A7578);  // 006A7572 call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 006A7578 add esp, 0x18
        c.ecx = c.esp + 0x50u;  // 006A757B lea ecx, [esp+0x50]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A757F mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A758B);  // 006A7586 call 0x0011D640
        Push(c, 0x8174F8u);  // 006A758B push 0x8174F8
        c.ecx = c.esp + 0x7Cu;  // 006A7590 lea ecx, [esp+0x7C]
        CallAt(c, 0x0011EB50, 0x006A7599);  // 006A7594 call 0x0011EB50
        c.ecx = R32(0x921F94u);  // 006A7599 mov ecx, [0x00921F94]
        c.eax = R32(c.ecx + 0xA24u);  // 006A759F mov eax, [ecx+0xA24]
        Push(c, c.eax);  // 006A75A5 push eax
        c.edx = c.esp + 0x7Cu;  // 006A75A6 lea edx, [esp+0x7C]
        Push(c, c.edx);  // 006A75AA push edx
        Push(c, c.edi);  // 006A75AB push edi
        W8(c.esp + 0x1F8u, uint8_t(0x11u));  // 006A75AC mov byte ptr [esp+0x1F8], 0x11
        CallAt(c, R32(0x922548u), 0x006A75BA);  // 006A75B4 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 006A75BA add esp, 0x0C
        c.ecx = c.esp + 0x78u;  // 006A75BD lea ecx, [esp+0x78]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A75C1 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A75CD);  // 006A75C8 call 0x0011D640
        Push(c, 0x817584u);  // 006A75CD push 0x817584
        c.ecx = c.esp + 0x5Cu;  // 006A75D2 lea ecx, [esp+0x5C]
        CallAt(c, 0x0011EB50, 0x006A75DB);  // 006A75D6 call 0x0011EB50
        Push(c, c.ebx);  // 006A75DB push ebx
        Push(c, c.ebx);  // 006A75DC push ebx
        Push(c, c.ebx);  // 006A75DD push ebx
        c.eax = c.esp + 0x64u;  // 006A75DE lea eax, [esp+0x64]
        Push(c, c.eax);  // 006A75E2 push eax
        Push(c, c.esi);  // 006A75E3 push esi
        W8(c.esp + 0x200u, uint8_t(0x12u));  // 006A75E4 mov byte ptr [esp+0x200], 0x12
        CallAt(c, R32(0x9221DCu), 0x006A75F2);  // 006A75EC call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006A75F2 add esp, 0x14
        c.ecx = c.esp + 0x58u;  // 006A75F5 lea ecx, [esp+0x58]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A75F9 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7605);  // 006A7600 call 0x0011D640
        goto loc_006A6F60;  // 006A7605 jmp 0x006A6F60
    }
    c.ecx = c.esp + 0x10u;  // 006A760A lea ecx, [esp+0x10]
    Push(c, 0x8174ECu);  // 006A760E push 0x8174EC
    Push(c, c.ecx);  // 006A7613 push ecx
    CallAt(c, 0x0011D7C0, 0x006A7619);  // 006A7614 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A7619 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006A761E jz 0x006A77F7
        c.edx = R32(0x921F94u);  // 006A7624 mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0xA6Cu);  // 006A762A mov eax, [edx+0xA6C]
        Push(c, c.eax);  // 006A7630 push eax
        CallAt(c, R32(0x922540u), 0x006A7637);  // 006A7631 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006A7637 add esp, 0x04
        Push(c, 0x83AB98u);  // 006A763A push 0x83AB98
        c.ecx = c.esp + 0x9Cu;  // 006A763F lea ecx, [esp+0x9C]
        CallAt(c, 0x0011EB50, 0x006A764B);  // 006A7646 call 0x0011EB50
        c.eax = c.esp + 0x1A8u;  // 006A764B lea eax, [esp+0x1A8]
        Push(c, c.esi);  // 006A7652 push esi
        Push(c, c.eax);  // 006A7653 push eax
        W8(c.esp + 0x1F4u, uint8_t(0x13u));  // 006A7654 mov byte ptr [esp+0x1F4], 0x13
        CallAt(c, R32(0x922B20u), 0x006A7662);  // 006A765C call [0x00922B20]
        c.ecx = R32(c.eax);  // 006A7662 mov ecx, [eax]
        W32(c.esp + 0x144u, c.ecx);  // 006A7664 mov [esp+0x144], ecx
        c.edx = R32(c.eax + 0x4u);  // 006A766B mov edx, [eax+0x04]
        W32(c.esp + 0x148u, c.edx);  // 006A766E mov [esp+0x148], edx
        c.eax = R32(c.eax + 0x8u);  // 006A7675 mov eax, [eax+0x08]
        Push(c, c.ebx);  // 006A7678 push ebx
        c.ecx = c.esp + 0x148u;  // 006A7679 lea ecx, [esp+0x148]
        Push(c, c.ecx);  // 006A7680 push ecx
        c.edx = c.esp + 0xA8u;  // 006A7681 lea edx, [esp+0xA8]
        Push(c, c.edx);  // 006A7688 push edx
        W32(c.esp + 0x158u, c.eax);  // 006A7689 mov [esp+0x158], eax
        CallAt(c, R32(0x9222F0u), 0x006A7696);  // 006A7690 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006A7696 add esp, 0x14
        c.ecx = c.esp + 0x98u;  // 006A7699 lea ecx, [esp+0x98]
        c.edi = c.eax;  // 006A76A0 mov edi, eax
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A76A2 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A76AE);  // 006A76A9 call 0x0011D640
        Push(c, 0x817578u);  // 006A76AE push 0x817578
        c.ecx = c.esp + 0x64u;  // 006A76B3 lea ecx, [esp+0x64]
        CallAt(c, 0x0011EB50, 0x006A76BC);  // 006A76B7 call 0x0011EB50
        Push(c, c.ecx);  // 006A76BC push ecx
        c.eax = c.esp + 0x64u;  // 006A76BD lea eax, [esp+0x64]
        c.ecx = c.esp;  // 006A76C1 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006A76C3 mov [esp+0x18], esp
        Push(c, c.eax);  // 006A76C7 push eax
        W8(c.esp + 0x1F4u, uint8_t(0x14u));  // 006A76C8 mov byte ptr [esp+0x1F4], 0x14
        CallAt(c, 0x0011D5E0, 0x006A76D5);  // 006A76D0 call 0x0011D5E0
        Push(c, c.edi);  // 006A76D5 push edi
        CallAt(c, R32(0x922B54u), 0x006A76DC);  // 006A76D6 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 006A76DC add esp, 0x08
        c.ecx = c.esp + 0x60u;  // 006A76DF lea ecx, [esp+0x60]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A76E3 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A76EF);  // 006A76EA call 0x0011D640
        Push(c, 0x8174E0u);  // 006A76EF push 0x8174E0
        c.ecx = c.esp + 0x84u;  // 006A76F4 lea ecx, [esp+0x84]
        CallAt(c, 0x0011EB50, 0x006A7700);  // 006A76FB call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 006A7700 xorps xmm0, xmm0
        Push(c, c.ebx);  // 006A7703 push ebx
        c.ecx = c.esp + 0xB0u;  // 006A7704 lea ecx, [esp+0xB0]
        Push(c, c.ecx);  // 006A770B push ecx
        c.edx = c.esp + 0xC0u;  // 006A770C lea edx, [esp+0xC0]
        Push(c, c.edx);  // 006A7713 push edx
        c.eax = c.esp + 0x8Cu;  // 006A7714 lea eax, [esp+0x8C]
        Push(c, c.eax);  // 006A771B push eax
        Push(c, c.esi);  // 006A771C push esi
        Push(c, c.edi);  // 006A771D push edi
        W8(c.esp + 0x204u, uint8_t(0x15u));  // 006A771E mov byte ptr [esp+0x204], 0x15
        W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 006A7726 movss [esp+0xC4], xmm0
        W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 006A772F movss [esp+0xC8], xmm0
        W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 006A7738 movss [esp+0xCC], xmm0
        W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 006A7741 movss [esp+0xD0], xmm0
        W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 006A774A movss [esp+0xD4], xmm0
        W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 006A7753 movss [esp+0xD8], xmm0
        CallAt(c, R32(0x9224F4u), 0x006A7762);  // 006A775C call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 006A7762 add esp, 0x18
        c.ecx = c.esp + 0x80u;  // 006A7765 lea ecx, [esp+0x80]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A776C mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7778);  // 006A7773 call 0x0011D640
        Push(c, 0x8174CCu);  // 006A7778 push 0x8174CC
        c.ecx = c.esp + 0x6Cu;  // 006A777D lea ecx, [esp+0x6C]
        CallAt(c, 0x0011EB50, 0x006A7786);  // 006A7781 call 0x0011EB50
        c.ecx = R32(0x921F94u);  // 006A7786 mov ecx, [0x00921F94]
        c.eax = R32(c.ecx + 0xA24u);  // 006A778C mov eax, [ecx+0xA24]
        W8(c.esp + 0x1ECu, uint8_t(0x16u));  // 006A7792 mov byte ptr [esp+0x1EC], 0x16
        Push(c, c.eax);  // 006A779A push eax
        c.edx = c.esp + 0x6Cu;  // 006A779B lea edx, [esp+0x6C]
        Push(c, c.edx);  // 006A779F push edx
        Push(c, c.edi);  // 006A77A0 push edi
        CallAt(c, R32(0x922548u), 0x006A77A7);  // 006A77A1 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 006A77A7 add esp, 0x0C
        c.ecx = c.esp + 0x68u;  // 006A77AA lea ecx, [esp+0x68]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A77AE mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A77BA);  // 006A77B5 call 0x0011D640
        Push(c, 0x8174ECu);  // 006A77BA push 0x8174EC
        c.ecx = c.esp + 0x3Cu;  // 006A77BF lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x006A77C8);  // 006A77C3 call 0x0011EB50
        Push(c, c.ebx);  // 006A77C8 push ebx
        Push(c, c.ebx);  // 006A77C9 push ebx
        Push(c, c.ebx);  // 006A77CA push ebx
        c.eax = c.esp + 0x44u;  // 006A77CB lea eax, [esp+0x44]
        Push(c, c.eax);  // 006A77CF push eax
        Push(c, c.esi);  // 006A77D0 push esi
        W8(c.esp + 0x200u, uint8_t(0x17u));  // 006A77D1 mov byte ptr [esp+0x200], 0x17
        CallAt(c, R32(0x9221DCu), 0x006A77DF);  // 006A77D9 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006A77DF add esp, 0x14
        c.ecx = c.esp + 0x38u;  // 006A77E2 lea ecx, [esp+0x38]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A77E6 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A77F2);  // 006A77ED call 0x0011D640
        goto loc_006A6F60;  // 006A77F2 jmp 0x006A6F60
    }
    c.ecx = c.esp + 0x10u;  // 006A77F7 lea ecx, [esp+0x10]
    Push(c, 0x8174C0u);  // 006A77FB push 0x8174C0
    Push(c, c.ecx);  // 006A7800 push ecx
    CallAt(c, 0x0011D7C0, 0x006A7806);  // 006A7801 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A7806 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006A780B jz 0x006A79D2
        c.edx = R32(0x921F94u);  // 006A7811 mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0x84Cu);  // 006A7817 mov eax, [edx+0x84C]
        Push(c, c.eax);  // 006A781D push eax
        CallAt(c, R32(0x922540u), 0x006A7824);  // 006A781E call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006A7824 add esp, 0x04
        Push(c, 0x83AB98u);  // 006A7827 push 0x83AB98
        c.ecx = c.esp + 0x40u;  // 006A782C lea ecx, [esp+0x40]
        CallAt(c, 0x0011EB50, 0x006A7835);  // 006A7830 call 0x0011EB50
        c.eax = c.esp + 0x1C0u;  // 006A7835 lea eax, [esp+0x1C0]
        Push(c, c.esi);  // 006A783C push esi
        Push(c, c.eax);  // 006A783D push eax
        W8(c.esp + 0x1F4u, uint8_t(0x18u));  // 006A783E mov byte ptr [esp+0x1F4], 0x18
        CallAt(c, R32(0x922B20u), 0x006A784C);  // 006A7846 call [0x00922B20]
        c.ecx = R32(c.eax);  // 006A784C mov ecx, [eax]
        W32(c.esp + 0xD8u, c.ecx);  // 006A784E mov [esp+0xD8], ecx
        c.edx = R32(c.eax + 0x4u);  // 006A7855 mov edx, [eax+0x04]
        W32(c.esp + 0xDCu, c.edx);  // 006A7858 mov [esp+0xDC], edx
        c.eax = R32(c.eax + 0x8u);  // 006A785F mov eax, [eax+0x08]
        Push(c, c.ebx);  // 006A7862 push ebx
        c.ecx = c.esp + 0xDCu;  // 006A7863 lea ecx, [esp+0xDC]
        Push(c, c.ecx);  // 006A786A push ecx
        c.edx = c.esp + 0x4Cu;  // 006A786B lea edx, [esp+0x4C]
        Push(c, c.edx);  // 006A786F push edx
        W32(c.esp + 0xECu, c.eax);  // 006A7870 mov [esp+0xEC], eax
        CallAt(c, R32(0x9222F0u), 0x006A787D);  // 006A7877 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006A787D add esp, 0x14
        c.ecx = c.esp + 0x3Cu;  // 006A7880 lea ecx, [esp+0x3C]
        c.edi = c.eax;  // 006A7884 mov edi, eax
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7886 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7892);  // 006A788D call 0x0011D640
        Push(c, 0x817578u);  // 006A7892 push 0x817578
        c.ecx = c.esp + 0x48u;  // 006A7897 lea ecx, [esp+0x48]
        CallAt(c, 0x0011EB50, 0x006A78A0);  // 006A789B call 0x0011EB50
        Push(c, c.ecx);  // 006A78A0 push ecx
        c.eax = c.esp + 0x48u;  // 006A78A1 lea eax, [esp+0x48]
        c.ecx = c.esp;  // 006A78A5 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006A78A7 mov [esp+0x18], esp
        Push(c, c.eax);  // 006A78AB push eax
        W8(c.esp + 0x1F4u, uint8_t(0x19u));  // 006A78AC mov byte ptr [esp+0x1F4], 0x19
        CallAt(c, 0x0011D5E0, 0x006A78B9);  // 006A78B4 call 0x0011D5E0
        Push(c, c.edi);  // 006A78B9 push edi
        CallAt(c, R32(0x922B54u), 0x006A78C0);  // 006A78BA call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 006A78C0 add esp, 0x08
        c.ecx = c.esp + 0x44u;  // 006A78C3 lea ecx, [esp+0x44]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A78C7 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A78D3);  // 006A78CE call 0x0011D640
        Push(c, 0x8174B8u);  // 006A78D3 push 0x8174B8
        c.ecx = c.esp + 0x50u;  // 006A78D8 lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x006A78E1);  // 006A78DC call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 006A78E1 xorps xmm0, xmm0
        Push(c, c.ebx);  // 006A78E4 push ebx
        c.ecx = c.esp + 0xECu;  // 006A78E5 lea ecx, [esp+0xEC]
        Push(c, c.ecx);  // 006A78EC push ecx
        c.edx = c.esp + 0x108u;  // 006A78ED lea edx, [esp+0x108]
        Push(c, c.edx);  // 006A78F4 push edx
        c.eax = c.esp + 0x58u;  // 006A78F5 lea eax, [esp+0x58]
        Push(c, c.eax);  // 006A78F9 push eax
        Push(c, c.esi);  // 006A78FA push esi
        Push(c, c.edi);  // 006A78FB push edi
        W8(c.esp + 0x204u, uint8_t(0x1Au));  // 006A78FC mov byte ptr [esp+0x204], 0x1A
        W32(c.esp + 0x100u, c.xmm[0].u[0]);  // 006A7904 movss [esp+0x100], xmm0
        W32(c.esp + 0x104u, c.xmm[0].u[0]);  // 006A790D movss [esp+0x104], xmm0
        W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 006A7916 movss [esp+0x108], xmm0
        W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 006A791F movss [esp+0x118], xmm0
        W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 006A7928 movss [esp+0x11C], xmm0
        W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 006A7931 movss [esp+0x120], xmm0
        CallAt(c, R32(0x9224F4u), 0x006A7940);  // 006A793A call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 006A7940 add esp, 0x18
        c.ecx = c.esp + 0x4Cu;  // 006A7943 lea ecx, [esp+0x4C]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7947 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7953);  // 006A794E call 0x0011D640
        Push(c, 0x8174A4u);  // 006A7953 push 0x8174A4
        c.ecx = c.esp + 0x58u;  // 006A7958 lea ecx, [esp+0x58]
        CallAt(c, 0x0011EB50, 0x006A7961);  // 006A795C call 0x0011EB50
        c.ecx = R32(0x921F94u);  // 006A7961 mov ecx, [0x00921F94]
        c.eax = R32(c.ecx + 0xA24u);  // 006A7967 mov eax, [ecx+0xA24]
        W8(c.esp + 0x1ECu, uint8_t(0x1Bu));  // 006A796D mov byte ptr [esp+0x1EC], 0x1B
        Push(c, c.eax);  // 006A7975 push eax
        c.edx = c.esp + 0x58u;  // 006A7976 lea edx, [esp+0x58]
        Push(c, c.edx);  // 006A797A push edx
        Push(c, c.edi);  // 006A797B push edi
        CallAt(c, R32(0x922548u), 0x006A7982);  // 006A797C call [0x00922548]
        c.esp = c.esp + 0xCu;  // 006A7982 add esp, 0x0C
        c.ecx = c.esp + 0x54u;  // 006A7985 lea ecx, [esp+0x54]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7989 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7995);  // 006A7990 call 0x0011D640
        Push(c, 0x8174C0u);  // 006A7995 push 0x8174C0
        c.ecx = c.esp + 0x60u;  // 006A799A lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x006A79A3);  // 006A799E call 0x0011EB50
        Push(c, c.ebx);  // 006A79A3 push ebx
        Push(c, c.ebx);  // 006A79A4 push ebx
        Push(c, c.ebx);  // 006A79A5 push ebx
        c.eax = c.esp + 0x68u;  // 006A79A6 lea eax, [esp+0x68]
        Push(c, c.eax);  // 006A79AA push eax
        Push(c, c.esi);  // 006A79AB push esi
        W8(c.esp + 0x200u, uint8_t(0x1Cu));  // 006A79AC mov byte ptr [esp+0x200], 0x1C
        CallAt(c, R32(0x9221DCu), 0x006A79BA);  // 006A79B4 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006A79BA add esp, 0x14
        c.ecx = c.esp + 0x5Cu;  // 006A79BD lea ecx, [esp+0x5C]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A79C1 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A79CD);  // 006A79C8 call 0x0011D640
        goto loc_006A6F60;  // 006A79CD jmp 0x006A6F60
    }
    c.ecx = c.esp + 0x10u;  // 006A79D2 lea ecx, [esp+0x10]
    Push(c, 0x817498u);  // 006A79D6 push 0x817498
    Push(c, c.ecx);  // 006A79DB push ecx
    CallAt(c, 0x0011D7C0, 0x006A79E1);  // 006A79DC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A79E1 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006A79E6 jz 0x006A7A25
        Push(c, 0x817498u);  // 006A79E8 push 0x817498
        c.ecx = c.esp + 0x68u;  // 006A79ED lea ecx, [esp+0x68]
        CallAt(c, 0x0011EB50, 0x006A79F6);  // 006A79F1 call 0x0011EB50
        Push(c, c.ebx);  // 006A79F6 push ebx
        Push(c, c.ebx);  // 006A79F7 push ebx
        Push(c, c.ebx);  // 006A79F8 push ebx
        c.edx = c.esp + 0x70u;  // 006A79F9 lea edx, [esp+0x70]
        Push(c, c.edx);  // 006A79FD push edx
        Push(c, c.esi);  // 006A79FE push esi
        W8(c.esp + 0x200u, uint8_t(0x1Du));  // 006A79FF mov byte ptr [esp+0x200], 0x1D
        CallAt(c, R32(0x9221DCu), 0x006A7A0D);  // 006A7A07 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006A7A0D add esp, 0x14
        c.ecx = c.esp + 0x64u;  // 006A7A10 lea ecx, [esp+0x64]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7A14 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7A20);  // 006A7A1B call 0x0011D640
        goto loc_006A6F60;  // 006A7A20 jmp 0x006A6F60
    }
    c.eax = c.esp + 0x10u;  // 006A7A25 lea eax, [esp+0x10]
    Push(c, 0x81748Cu);  // 006A7A29 push 0x81748C
    Push(c, c.eax);  // 006A7A2E push eax
    CallAt(c, 0x0011D7C0, 0x006A7A34);  // 006A7A2F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A7A34 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006A7A39 jz 0x006A7A78
        Push(c, 0x81748Cu);  // 006A7A3B push 0x81748C
        c.ecx = c.esp + 0x70u;  // 006A7A40 lea ecx, [esp+0x70]
        CallAt(c, 0x0011EB50, 0x006A7A49);  // 006A7A44 call 0x0011EB50
        Push(c, c.ebx);  // 006A7A49 push ebx
        Push(c, c.ebx);  // 006A7A4A push ebx
        Push(c, c.ebx);  // 006A7A4B push ebx
        c.ecx = c.esp + 0x78u;  // 006A7A4C lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 006A7A50 push ecx
        Push(c, c.esi);  // 006A7A51 push esi
        W8(c.esp + 0x200u, uint8_t(0x1Eu));  // 006A7A52 mov byte ptr [esp+0x200], 0x1E
        CallAt(c, R32(0x9221DCu), 0x006A7A60);  // 006A7A5A call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006A7A60 add esp, 0x14
        c.ecx = c.esp + 0x6Cu;  // 006A7A63 lea ecx, [esp+0x6C]
        W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7A67 mov byte ptr [esp+0x1EC], bl
        CallAt(c, 0x0011D640, 0x006A7A73);  // 006A7A6E call 0x0011D640
        goto loc_006A6F60;  // 006A7A73 jmp 0x006A6F60
    }
    c.edx = c.esp + 0x10u;  // 006A7A78 lea edx, [esp+0x10]
    Push(c, 0x817480u);  // 006A7A7C push 0x817480
    Push(c, c.edx);  // 006A7A81 push edx
    CallAt(c, 0x0011D7C0, 0x006A7A87);  // 006A7A82 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A7A87 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006A6F60;  // 006A7A8C jz 0x006A6F60
    c.eax = R32(0x921F94u);  // 006A7A92 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x894u);  // 006A7A97 mov eax, [eax+0x894]
    Push(c, c.eax);  // 006A7A9D push eax
    CallAt(c, R32(0x922540u), 0x006A7AA4);  // 006A7A9E call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006A7AA4 add esp, 0x04
    Push(c, 0x83AB98u);  // 006A7AA7 push 0x83AB98
    c.ecx = c.esp + 0x78u;  // 006A7AAC lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x006A7AB5);  // 006A7AB0 call 0x0011EB50
    c.ecx = c.esp + 0x1D8u;  // 006A7AB5 lea ecx, [esp+0x1D8]
    Push(c, c.ecx);  // 006A7ABC push ecx
    c.ecx = c.esp + 0x1F8u;  // 006A7ABD lea ecx, [esp+0x1F8]
    W8(c.esp + 0x1F0u, uint8_t(0x1Fu));  // 006A7AC4 mov byte ptr [esp+0x1F0], 0x1F
    CallAt(c, 0x00119DA0, 0x006A7AD1);  // 006A7ACC call 0x00119DA0
    Push(c, c.ebx);  // 006A7AD1 push ebx
    Push(c, c.eax);  // 006A7AD2 push eax
    c.edx = c.esp + 0x7Cu;  // 006A7AD3 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 006A7AD7 push edx
    CallAt(c, R32(0x9222F0u), 0x006A7ADE);  // 006A7AD8 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006A7ADE add esp, 0x0C
    c.ecx = c.esp + 0x74u;  // 006A7AE1 lea ecx, [esp+0x74]
    c.edi = c.eax;  // 006A7AE5 mov edi, eax
    W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7AE7 mov byte ptr [esp+0x1EC], bl
    CallAt(c, 0x0011D640, 0x006A7AF3);  // 006A7AEE call 0x0011D640
    Push(c, 0x817578u);  // 006A7AF3 push 0x817578
    c.ecx = c.esp + 0x24u;  // 006A7AF8 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006A7B01);  // 006A7AFC call 0x0011EB50
    Push(c, c.ecx);  // 006A7B01 push ecx
    c.eax = c.esp + 0x24u;  // 006A7B02 lea eax, [esp+0x24]
    c.ecx = c.esp;  // 006A7B06 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006A7B08 mov [esp+0x18], esp
    Push(c, c.eax);  // 006A7B0C push eax
    W8(c.esp + 0x1F4u, uint8_t(0x20u));  // 006A7B0D mov byte ptr [esp+0x1F4], 0x20
    CallAt(c, 0x0011D5E0, 0x006A7B1A);  // 006A7B15 call 0x0011D5E0
    Push(c, c.edi);  // 006A7B1A push edi
    CallAt(c, R32(0x922B54u), 0x006A7B21);  // 006A7B1B call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006A7B21 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 006A7B24 lea ecx, [esp+0x20]
    W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7B28 mov byte ptr [esp+0x1EC], bl
    CallAt(c, 0x0011D640, 0x006A7B34);  // 006A7B2F call 0x0011D640
    Push(c, 0x817474u);  // 006A7B34 push 0x817474
    c.ecx = c.esp + 0x88u;  // 006A7B39 lea ecx, [esp+0x88]
    CallAt(c, 0x0011EB50, 0x006A7B45);  // 006A7B40 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006A7B45 xorps xmm0, xmm0
    Push(c, c.ebx);  // 006A7B48 push ebx
    c.ecx = c.esp + 0x11Cu;  // 006A7B49 lea ecx, [esp+0x11C]
    Push(c, c.ecx);  // 006A7B50 push ecx
    c.edx = c.esp + 0x138u;  // 006A7B51 lea edx, [esp+0x138]
    Push(c, c.edx);  // 006A7B58 push edx
    c.eax = c.esp + 0x90u;  // 006A7B59 lea eax, [esp+0x90]
    Push(c, c.eax);  // 006A7B60 push eax
    Push(c, c.esi);  // 006A7B61 push esi
    Push(c, c.edi);  // 006A7B62 push edi
    W8(c.esp + 0x204u, uint8_t(0x21u));  // 006A7B63 mov byte ptr [esp+0x204], 0x21
    W32(c.esp + 0x130u, c.xmm[0].u[0]);  // 006A7B6B movss [esp+0x130], xmm0
    W32(c.esp + 0x134u, c.xmm[0].u[0]);  // 006A7B74 movss [esp+0x134], xmm0
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 006A7B7D movss [esp+0x138], xmm0
    W32(c.esp + 0x148u, c.xmm[0].u[0]);  // 006A7B86 movss [esp+0x148], xmm0
    W32(c.esp + 0x14Cu, c.xmm[0].u[0]);  // 006A7B8F movss [esp+0x14C], xmm0
    W32(c.esp + 0x150u, c.xmm[0].u[0]);  // 006A7B98 movss [esp+0x150], xmm0
    CallAt(c, R32(0x9224F4u), 0x006A7BA7);  // 006A7BA1 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006A7BA7 add esp, 0x18
    c.ecx = c.esp + 0x84u;  // 006A7BAA lea ecx, [esp+0x84]
    W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7BB1 mov byte ptr [esp+0x1EC], bl
    CallAt(c, 0x0011D640, 0x006A7BBD);  // 006A7BB8 call 0x0011D640
    Push(c, 0x817460u);  // 006A7BBD push 0x817460
    c.ecx = c.esp + 0x20u;  // 006A7BC2 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006A7BCB);  // 006A7BC6 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006A7BCB mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0xA24u);  // 006A7BD1 mov eax, [ecx+0xA24]
    Push(c, c.eax);  // 006A7BD7 push eax
    c.edx = c.esp + 0x20u;  // 006A7BD8 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006A7BDC push edx
    Push(c, c.edi);  // 006A7BDD push edi
    W8(c.esp + 0x1F8u, uint8_t(0x22u));  // 006A7BDE mov byte ptr [esp+0x1F8], 0x22
    CallAt(c, R32(0x922548u), 0x006A7BEC);  // 006A7BE6 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006A7BEC add esp, 0x0C
    W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7BEF mov byte ptr [esp+0x1EC], bl
    c.ecx = c.esp + 0x1Cu;  // 006A7BF6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x006A7BFF);  // 006A7BFA call 0x0011D640
    Push(c, 0x817480u);  // 006A7BFF push 0x817480
    c.ecx = c.esp + 0x2Cu;  // 006A7C04 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006A7C0D);  // 006A7C08 call 0x0011EB50
    Push(c, c.ebx);  // 006A7C0D push ebx
    Push(c, c.ebx);  // 006A7C0E push ebx
    Push(c, c.ebx);  // 006A7C0F push ebx
    c.eax = c.esp + 0x34u;  // 006A7C10 lea eax, [esp+0x34]
    Push(c, c.eax);  // 006A7C14 push eax
    Push(c, c.esi);  // 006A7C15 push esi
    W8(c.esp + 0x200u, uint8_t(0x23u));  // 006A7C16 mov byte ptr [esp+0x200], 0x23
    CallAt(c, R32(0x9221DCu), 0x006A7C24);  // 006A7C1E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006A7C24 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 006A7C27 lea ecx, [esp+0x28]
    W8(c.esp + 0x1ECu, uint8_t((c.ebx & 0xFF)));  // 006A7C2B mov byte ptr [esp+0x1EC], bl
    CallAt(c, 0x0011D640, 0x006A7C37);  // 006A7C32 call 0x0011D640
    goto loc_006A6F60;  // 006A7C37 jmp 0x006A6F60
}

// BroLvl_omaha_beach_Bunker2Explosions_RunOnLoop_6ABC90 (006ABC90): the texts bunker2_anim3, bunker2_anim4, bunker2_anim5, bunker2_right_delete, depot_exp, origin_bunker_4_exp, fire_fuel_a150_xxlg_a, Building_explo, origin_bunker_1_exp, building_4_dude_1, script_origin, building_4_dude_2, omaha_depot_bunkers, bunker2_rubbleright; calls ScriptString_FromText, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, BroScr_DeathPhysicsLaunchNoForce, Scr_Free; the script interface's 0x9221C4, 0x9221DC, 0x922214, 0x922210, 0x922B20, 0x9222F0, 0x922568, 0x9227C0, 0x9225F0, 0x922BA0, 0x9224C0, 0x922564, 0x9227BC; a loop; an SEH frame
void BroLvl_omaha_beach_Bunker2Explosions_RunOnLoop_6ABC90(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006ABC90 push 0xFFFFFFFF
    Push(c, 0x35D4D0u);  // 006ABC92 push 0x35D4D0
    c.eax = R32(c.fs_base);  // 006ABC97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006ABC9D push eax
    W32(c.fs_base, c.esp);  // 006ABC9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 006ABCA5 sub esp, 0x50
    Push(c, c.ebx);  // 006ABCA8 push ebx
    Push(c, c.ebp);  // 006ABCA9 push ebp
    Push(c, c.esi);  // 006ABCAA push esi
    Push(c, c.edi);  // 006ABCAB push edi
    Push(c, 0x817980u);  // 006ABCAC push 0x817980
    c.ecx = c.esp + 0x14u;  // 006ABCB1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006ABCBA);  // 006ABCB5 call 0x0011EB50
    c.esi = 0u;  // 006ABCBA xor esi, esi
    Push(c, c.esi);  // 006ABCBC push esi
    Push(c, c.esi);  // 006ABCBD push esi
    Push(c, c.esi);  // 006ABCBE push esi
    c.eax = c.esp + 0x1Cu;  // 006ABCBF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006ABCC3 push 0xD786B4C
    Push(c, c.eax);  // 006ABCC8 push eax
    W32(c.esp + 0x7Cu, c.esi);  // 006ABCC9 mov [esp+0x7C], esi
    CallAt(c, R32(0x9221C4u), 0x006ABCD3);  // 006ABCCD call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006ABCD3 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006ABCD6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006ABCD9 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006ABCDD mov ebp, eax
    W32(c.esp + 0x68u, c.edi);  // 006ABCDF mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x006ABCE8);  // 006ABCE3 call 0x0011D640
    Push(c, 0x817970u);  // 006ABCE8 push 0x817970
    c.ecx = c.esp + 0x14u;  // 006ABCED lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006ABCF6);  // 006ABCF1 call 0x0011EB50
    Push(c, c.esi);  // 006ABCF6 push esi
    Push(c, c.esi);  // 006ABCF7 push esi
    Push(c, c.esi);  // 006ABCF8 push esi
    c.ecx = c.esp + 0x1Cu;  // 006ABCF9 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006ABCFD push 0xD786B4C
    Push(c, c.ecx);  // 006ABD02 push ecx
    W32(c.esp + 0x7Cu, 0x1u);  // 006ABD03 mov dword ptr [esp+0x7C], 0x01
    CallAt(c, R32(0x9221C4u), 0x006ABD11);  // 006ABD0B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006ABD11 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006ABD14 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006ABD18 mov ebx, eax
    W32(c.esp + 0x68u, c.edi);  // 006ABD1A mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x006ABD23);  // 006ABD1E call 0x0011D640
    Push(c, 0x817960u);  // 006ABD23 push 0x817960
    c.ecx = c.esp + 0x14u;  // 006ABD28 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006ABD31);  // 006ABD2C call 0x0011EB50
    Push(c, c.esi);  // 006ABD31 push esi
    Push(c, c.esi);  // 006ABD32 push esi
    Push(c, c.esi);  // 006ABD33 push esi
    c.edx = c.esp + 0x1Cu;  // 006ABD34 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006ABD38 push 0xD786B4C
    Push(c, c.edx);  // 006ABD3D push edx
    W32(c.esp + 0x7Cu, 0x2u);  // 006ABD3E mov dword ptr [esp+0x7C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006ABD4C);  // 006ABD46 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006ABD4C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006ABD4F lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 006ABD53 mov [esp+0x20], eax
    W32(c.esp + 0x68u, c.edi);  // 006ABD57 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x006ABD60);  // 006ABD5B call 0x0011D640
    Push(c, 0x817948u);  // 006ABD60 push 0x817948
    c.ecx = c.esp + 0x14u;  // 006ABD65 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006ABD6E);  // 006ABD69 call 0x0011EB50
    Push(c, c.esi);  // 006ABD6E push esi
    Push(c, c.esi);  // 006ABD6F push esi
    Push(c, c.esi);  // 006ABD70 push esi
    c.eax = c.esp + 0x1Cu;  // 006ABD71 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006ABD75 push 0xD786B4C
    Push(c, c.eax);  // 006ABD7A push eax
    W32(c.esp + 0x7Cu, 0x3u);  // 006ABD7B mov dword ptr [esp+0x7C], 0x03
    CallAt(c, R32(0x9221C4u), 0x006ABD89);  // 006ABD83 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006ABD89 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006ABD8C lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 006ABD90 mov [esp+0x1C], eax
    W32(c.esp + 0x68u, c.edi);  // 006ABD94 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x006ABD9D);  // 006ABD98 call 0x0011D640
    Push(c, 0x816048u);  // 006ABD9D push 0x816048
    c.ecx = c.esp + 0x18u;  // 006ABDA2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006ABDAB);  // 006ABDA6 call 0x0011EB50
    W32(c.esp + 0x68u, 0x4u);  // 006ABDAB mov dword ptr [esp+0x68], 0x04
    Push(c, 0x817934u);  // 006ABDB3 push 0x817934
    c.ecx = c.esp + 0x14u;  // 006ABDB8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006ABDC1);  // 006ABDBC call 0x0011EB50
    Push(c, c.esi);  // 006ABDC1 push esi
    Push(c, c.esi);  // 006ABDC2 push esi
    Push(c, c.esi);  // 006ABDC3 push esi
    c.ecx = c.esp + 0x1Cu;  // 006ABDC4 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006ABDC8 push 0xD786B4C
    Push(c, c.ecx);  // 006ABDCD push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 006ABDCE mov byte ptr [esp+0x7C], 0x05
    CallAt(c, R32(0x9221C4u), 0x006ABDD9);  // 006ABDD3 call [0x009221C4]
    Push(c, c.esi);  // 006ABDD9 push esi
    Push(c, c.esi);  // 006ABDDA push esi
    Push(c, c.esi);  // 006ABDDB push esi
    c.edx = c.esp + 0x34u;  // 006ABDDC lea edx, [esp+0x34]
    Push(c, c.edx);  // 006ABDE0 push edx
    Push(c, c.eax);  // 006ABDE1 push eax
    CallAt(c, R32(0x9221DCu), 0x006ABDE8);  // 006ABDE2 call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 006ABDE8 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 006ABDEB lea ecx, [esp+0x10]
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 006ABDEF mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011D640, 0x006ABDF9);  // 006ABDF4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006ABDF9 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 006ABDFD mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x006ABE06);  // 006ABE01 call 0x0011D640
    Push(c, 0x81601Cu);  // 006ABE06 push 0x81601C
    c.ecx = c.esp + 0x14u;  // 006ABE0B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006ABE14);  // 006ABE0F call 0x0011EB50
    Push(c, 0x817934u);  // 006ABE14 push 0x817934
    c.ecx = c.esp + 0x18u;  // 006ABE19 lea ecx, [esp+0x18]
    W32(c.esp + 0x6Cu, 0x6u);  // 006ABE1D mov dword ptr [esp+0x6C], 0x06
    CallAt(c, 0x0011EB50, 0x006ABE2A);  // 006ABE25 call 0x0011EB50
    Push(c, c.esi);  // 006ABE2A push esi
    Push(c, c.esi);  // 006ABE2B push esi
    Push(c, c.esi);  // 006ABE2C push esi
    c.eax = c.esp + 0x20u;  // 006ABE2D lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006ABE31 push 0xD786B4C
    Push(c, c.eax);  // 006ABE36 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 006ABE37 mov byte ptr [esp+0x7C], 0x07
    CallAt(c, R32(0x9221C4u), 0x006ABE42);  // 006ABE3C call [0x009221C4]
    Push(c, c.esi);  // 006ABE42 push esi
    Push(c, c.esi);  // 006ABE43 push esi
    Push(c, c.esi);  // 006ABE44 push esi
    c.ecx = c.esp + 0x30u;  // 006ABE45 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006ABE49 push ecx
    Push(c, c.eax);  // 006ABE4A push eax
    CallAt(c, R32(0x9221DCu), 0x006ABE51);  // 006ABE4B call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 006ABE51 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 006ABE54 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 006ABE58 mov byte ptr [esp+0x68], 0x06
    CallAt(c, 0x0011D640, 0x006ABE62);  // 006ABE5D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006ABE62 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, c.edi);  // 006ABE66 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x006ABE6F);  // 006ABE6A call 0x0011D640
    Push(c, 0x802C68u);  // 006ABE6F push 0x802C68
    c.ecx = c.esp + 0x14u;  // 006ABE74 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006ABE7D);  // 006ABE78 call 0x0011EB50
    Push(c, 0x816008u);  // 006ABE7D push 0x816008
    c.ecx = c.esp + 0x18u;  // 006ABE82 lea ecx, [esp+0x18]
    W32(c.esp + 0x6Cu, 0x8u);  // 006ABE86 mov dword ptr [esp+0x6C], 0x08
    CallAt(c, 0x0011EB50, 0x006ABE93);  // 006ABE8E call 0x0011EB50
    Push(c, c.esi);  // 006ABE93 push esi
    Push(c, c.esi);  // 006ABE94 push esi
    Push(c, c.esi);  // 006ABE95 push esi
    c.edx = c.esp + 0x20u;  // 006ABE96 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006ABE9A push 0xD786B4C
    Push(c, c.edx);  // 006ABE9F push edx
    W8(c.esp + 0x7Cu, uint8_t(0x9u));  // 006ABEA0 mov byte ptr [esp+0x7C], 0x09
    CallAt(c, R32(0x9221C4u), 0x006ABEAB);  // 006ABEA5 call [0x009221C4]
    Push(c, c.esi);  // 006ABEAB push esi
    Push(c, c.esi);  // 006ABEAC push esi
    Push(c, c.esi);  // 006ABEAD push esi
    c.ecx = c.esp + 0x30u;  // 006ABEAE lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006ABEB2 push ecx
    Push(c, c.eax);  // 006ABEB3 push eax
    CallAt(c, R32(0x9221DCu), 0x006ABEBA);  // 006ABEB4 call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 006ABEBA add esp, 0x28
    W8(c.esp + 0x68u, uint8_t(0x8u));  // 006ABEBD mov byte ptr [esp+0x68], 0x08
    c.ecx = c.esp + 0x14u;  // 006ABEC2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x006ABECB);  // 006ABEC6 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006ABECB lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, c.edi);  // 006ABECF mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x006ABED8);  // 006ABED3 call 0x0011D640
    W32(c.esp + 0x24u, c.esi);  // 006ABED8 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 006ABEDC mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.esi);  // 006ABEE0 mov [esp+0x2C], esi
    Push(c, 0x817920u);  // 006ABEE4 push 0x817920
    c.ecx = c.esp + 0x18u;  // 006ABEE9 lea ecx, [esp+0x18]
    W32(c.esp + 0x6Cu, 0xAu);  // 006ABEED mov dword ptr [esp+0x6C], 0x0A
    CallAt(c, 0x0011EB50, 0x006ABEFA);  // 006ABEF5 call 0x0011EB50
    Push(c, c.esi);  // 006ABEFA push esi
    c.edx = c.esp + 0x28u;  // 006ABEFB lea edx, [esp+0x28]
    Push(c, c.edx);  // 006ABEFF push edx
    c.eax = 0xD786B4Cu;  // 006ABF00 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006ABF05 push eax
    c.eax = c.esp + 0x20u;  // 006ABF06 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006ABF0A push eax
    W8(c.esp + 0x78u, uint8_t(0xBu));  // 006ABF0B mov byte ptr [esp+0x78], 0x0B
    CallAt(c, 0x0011F5D0, 0x006ABF15);  // 006ABF10 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006ABF15 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006ABF18 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0xAu));  // 006ABF1C mov byte ptr [esp+0x68], 0x0A
    CallAt(c, 0x0011D640, 0x006ABF26);  // 006ABF21 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 006ABF26 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 006ABF2A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 006ABF2E setnle al
    if (c.eax == 0) goto loc_006AC098;  // 006ABF33 jz 0x006AC098
    c.edi = 0x1u;  // 006ABF39 mov edi, 0x01
    c.edi = c.edi;  // 006ABF3E mov edi, edi
loc_006ABF40:
    if (c.esi < c.ecx) {  // 006ABF42 jnb 0x006ABF4D
        c.ecx = R32(c.esp + 0x24u);  // 006ABF44 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.esi * 4;  // 006ABF48 lea eax, [ecx+esi*4]
        goto loc_006ABF62;  // 006ABF4B jmp 0x006ABF62
    }
    c.edx = c.edi + 0x3u;  // 006ABF4D lea edx, [edi+0x03]
    Push(c, c.edx);  // 006ABF50 push edx
    Push(c, c.edi);  // 006ABF51 push edi
    c.ecx = c.esp + 0x2Cu;  // 006ABF52 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006ABF5B);  // 006ABF56 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 006ABF5B mov eax, [esp+0x24]
    c.eax = c.eax + c.esi * 4;  // 006ABF5F lea eax, [eax+esi*4]
loc_006ABF62:
    c.ecx = R32(c.eax);  // 006ABF62 mov ecx, [eax]
    Push(c, c.ecx);  // 006ABF64 push ecx
    CallAt(c, R32(0x922214u), 0x006ABF6B);  // 006ABF65 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006ABF6B add esp, 0x04
    if (c.eax == 0) goto loc_006ABFA6;  // 006ABF70 jz 0x006ABFA6
    if (c.esi < R32(c.esp + 0x2Cu)) {  // 006ABF76 jnb 0x006ABF81
        c.edx = R32(c.esp + 0x24u);  // 006ABF78 mov edx, [esp+0x24]
        c.eax = c.edx + c.esi * 4;  // 006ABF7C lea eax, [edx+esi*4]
        goto loc_006ABF96;  // 006ABF7F jmp 0x006ABF96
    }
    c.eax = c.edi + 0x3u;  // 006ABF81 lea eax, [edi+0x03]
    Push(c, c.eax);  // 006ABF84 push eax
    Push(c, c.edi);  // 006ABF85 push edi
    c.ecx = c.esp + 0x2Cu;  // 006ABF86 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006ABF8F);  // 006ABF8A call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 006ABF8F mov ecx, [esp+0x24]
    c.eax = c.ecx + c.esi * 4;  // 006ABF93 lea eax, [ecx+esi*4]
loc_006ABF96:
    c.eax = R32(c.eax);  // 006ABF96 mov eax, [eax]
    Push(c, c.eax);  // 006ABF98 push eax
    CallAt(c, R32(0x922210u), 0x006ABF9F);  // 006ABF99 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006ABF9F add esp, 0x04
    if (c.eax != 0) goto loc_006ABFBC;  // 006ABFA4 jnz 0x006ABFBC
loc_006ABFA6:
    c.ecx = R32(c.esp + 0x2Cu);  // 006ABFA6 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 006ABFAA inc esi
    c.eax = 0u;  // 006ABFAB xor eax, eax
    c.edi = c.edi + 1u;  // 006ABFAD inc edi
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006ABFB0 setl al
    if (c.eax != 0) goto loc_006ABF40;  // 006ABFB5 jnz 0x006ABF40
    goto loc_006AC095;  // 006ABFB7 jmp 0x006AC095
loc_006ABFBC:
    if (c.esi >= R32(c.esp + 0x2Cu)) {  // 006ABFC0 jb 0x006ABFD3
        c.eax = c.esi + 0x4u;  // 006ABFC2 lea eax, [esi+0x04]
        Push(c, c.eax);  // 006ABFC5 push eax
        c.ecx = c.esi + 0x1u;  // 006ABFC6 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006ABFC9 push ecx
        c.ecx = c.esp + 0x2Cu;  // 006ABFCA lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006ABFD3);  // 006ABFCE call 0x00015A90
    }
    c.edx = R32(c.esp + 0x24u);  // 006ABFD3 mov edx, [esp+0x24]
    c.eax = c.edx + c.esi * 4;  // 006ABFD7 lea eax, [edx+esi*4]
    c.esi = R32(c.eax);  // 006ABFDA mov esi, [eax]
    Push(c, 0x83AB88u);  // 006ABFDC push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 006ABFE1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006ABFEA);  // 006ABFE5 call 0x0011EB50
    c.eax = c.esp + 0x48u;  // 006ABFEA lea eax, [esp+0x48]
    Push(c, c.esi);  // 006ABFEE push esi
    Push(c, c.eax);  // 006ABFEF push eax
    W8(c.esp + 0x70u, uint8_t(0x11u));  // 006ABFF0 mov byte ptr [esp+0x70], 0x11
    CallAt(c, R32(0x922B20u), 0x006ABFFB);  // 006ABFF5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006ABFFB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006ABFFD mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006AC000 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 006AC003 mov [esp+0x38], ecx
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 006AC007 movss xmm2, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 006AC00D mov [esp+0x3C], edx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 006AC011 movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EB90u);  // 006AC017 subss xmm1, [0x0083EB90]
    Push(c, 0x0u);  // 006AC01F push 0x00
    c.ecx = c.esp + 0x48u;  // 006AC021 lea ecx, [esp+0x48]
    W32(c.esp + 0x44u, c.eax);  // 006AC025 mov [esp+0x44], eax
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 006AC029 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ED80u));  // 006AC02F addss xmm0, [0x0083ED80]
    Push(c, c.ecx);  // 006AC037 push ecx
    c.edx = c.esp + 0x24u;  // 006AC038 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006AC03C push edx
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 006AC03D movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 006AC043 movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006AC049 movss [esp+0x58], xmm0
    CallAt(c, R32(0x9222F0u), 0x006AC055);  // 006AC04F call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006AC055 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AC058 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 006AC05C mov edi, eax
    W8(c.esp + 0x68u, uint8_t(0xAu));  // 006AC05E mov byte ptr [esp+0x68], 0x0A
    CallAt(c, 0x0011D640, 0x006AC068);  // 006AC063 call 0x0011D640
    LoadSS(c, 0, R32(0x83EF08u));  // 006AC068 movss xmm0, dword ptr [0x0083EF08]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006AC070 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 006AC076 mov eax, [esp+0x18]
    Push(c, c.eax);  // 006AC07A push eax
    Push(c, c.ecx);  // 006AC07B push ecx
    c.eax = c.esp;  // 006AC07C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006AC07E mov [esp+0x20], esp
    Push(c, c.ecx);  // 006AC082 push ecx
    W32(c.eax, c.edi);  // 006AC083 mov [eax], edi
    c.eax = c.esp;  // 006AC085 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006AC087 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006AC08B mov [eax], esi
    CallAt(c, 0x001285E0, 0x006AC092);  // 006AC08D call 0x001285E0
    c.esp = c.esp + 0xCu;  // 006AC092 add esp, 0x0C
loc_006AC095:
    c.edi = c.edi | 0xFFFFFFFFu;  // 006AC095 or edi, 0xFFFFFFFF
loc_006AC098:
    Push(c, 0x81790Cu);  // 006AC098 push 0x81790C
    c.ecx = c.esp + 0x18u;  // 006AC09D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AC0A6);  // 006AC0A1 call 0x0011EB50
    Push(c, 0x0u);  // 006AC0A6 push 0x00
    c.ecx = c.esp + 0x28u;  // 006AC0A8 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006AC0AC push ecx
    c.eax = 0xD786B4Cu;  // 006AC0AD mov eax, 0xD786B4C
    Push(c, c.eax);  // 006AC0B2 push eax
    c.edx = c.esp + 0x20u;  // 006AC0B3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006AC0B7 push edx
    W8(c.esp + 0x78u, uint8_t(0x12u));  // 006AC0B8 mov byte ptr [esp+0x78], 0x12
    CallAt(c, 0x0011F5D0, 0x006AC0C2);  // 006AC0BD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006AC0C2 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006AC0C5 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0xAu));  // 006AC0C9 mov byte ptr [esp+0x68], 0x0A
    CallAt(c, 0x0011D640, 0x006AC0D3);  // 006AC0CE call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 006AC0D3 mov eax, [esp+0x2C]
    c.ecx = 0u;  // 006AC0D7 xor ecx, ecx
    c.esi = 0u;  // 006AC0D9 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006AC0DD setnle cl
    if (c.ecx == 0) goto loc_006AC248;  // 006AC0E2 jz 0x006AC248
    c.edi = 0x1u;  // 006AC0E8 mov edi, 0x01
    c.ecx = c.ecx;  // 006AC0ED lea ecx, [ecx]
loc_006AC0F0:
    if (c.esi < c.eax) {  // 006AC0F2 jnb 0x006AC0FD
        c.eax = R32(c.esp + 0x24u);  // 006AC0F4 mov eax, [esp+0x24]
        c.eax = c.eax + c.esi * 4;  // 006AC0F8 lea eax, [eax+esi*4]
        goto loc_006AC112;  // 006AC0FB jmp 0x006AC112
    }
    c.ecx = c.edi + 0x3u;  // 006AC0FD lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 006AC100 push ecx
    Push(c, c.edi);  // 006AC101 push edi
    c.ecx = c.esp + 0x2Cu;  // 006AC102 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006AC10B);  // 006AC106 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 006AC10B mov edx, [esp+0x24]
    c.eax = c.edx + c.esi * 4;  // 006AC10F lea eax, [edx+esi*4]
loc_006AC112:
    c.eax = R32(c.eax);  // 006AC112 mov eax, [eax]
    Push(c, c.eax);  // 006AC114 push eax
    CallAt(c, R32(0x922214u), 0x006AC11B);  // 006AC115 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006AC11B add esp, 0x04
    if (c.eax == 0) goto loc_006AC156;  // 006AC120 jz 0x006AC156
    if (c.esi < R32(c.esp + 0x2Cu)) {  // 006AC126 jnb 0x006AC131
        c.ecx = R32(c.esp + 0x24u);  // 006AC128 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.esi * 4;  // 006AC12C lea eax, [ecx+esi*4]
        goto loc_006AC146;  // 006AC12F jmp 0x006AC146
    }
    c.edx = c.edi + 0x3u;  // 006AC131 lea edx, [edi+0x03]
    Push(c, c.edx);  // 006AC134 push edx
    Push(c, c.edi);  // 006AC135 push edi
    c.ecx = c.esp + 0x2Cu;  // 006AC136 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006AC13F);  // 006AC13A call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 006AC13F mov eax, [esp+0x24]
    c.eax = c.eax + c.esi * 4;  // 006AC143 lea eax, [eax+esi*4]
loc_006AC146:
    c.eax = R32(c.eax);  // 006AC146 mov eax, [eax]
    Push(c, c.eax);  // 006AC148 push eax
    CallAt(c, R32(0x922210u), 0x006AC14F);  // 006AC149 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006AC14F add esp, 0x04
    if (c.eax != 0) goto loc_006AC16C;  // 006AC154 jnz 0x006AC16C
loc_006AC156:
    c.eax = R32(c.esp + 0x2Cu);  // 006AC156 mov eax, [esp+0x2C]
    c.esi = c.esi + 1u;  // 006AC15A inc esi
    c.ecx = 0u;  // 006AC15B xor ecx, ecx
    c.edi = c.edi + 1u;  // 006AC15D inc edi
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006AC160 setl cl
    if (c.ecx != 0) goto loc_006AC0F0;  // 006AC165 jnz 0x006AC0F0
    goto loc_006AC245;  // 006AC167 jmp 0x006AC245
loc_006AC16C:
    if (c.esi >= R32(c.esp + 0x2Cu)) {  // 006AC170 jb 0x006AC183
        c.edx = c.esi + 0x4u;  // 006AC172 lea edx, [esi+0x04]
        Push(c, c.edx);  // 006AC175 push edx
        c.eax = c.esi + 0x1u;  // 006AC176 lea eax, [esi+0x01]
        Push(c, c.eax);  // 006AC179 push eax
        c.ecx = c.esp + 0x2Cu;  // 006AC17A lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006AC183);  // 006AC17E call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x24u);  // 006AC183 mov ecx, [esp+0x24]
    c.eax = c.ecx + c.esi * 4;  // 006AC187 lea eax, [ecx+esi*4]
    c.esi = R32(c.eax);  // 006AC18A mov esi, [eax]
    Push(c, 0x83AB88u);  // 006AC18C push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 006AC191 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AC19A);  // 006AC195 call 0x0011EB50
    c.edx = c.esp + 0x48u;  // 006AC19A lea edx, [esp+0x48]
    Push(c, c.esi);  // 006AC19E push esi
    Push(c, c.edx);  // 006AC19F push edx
    W8(c.esp + 0x70u, uint8_t(0x18u));  // 006AC1A0 mov byte ptr [esp+0x70], 0x18
    CallAt(c, R32(0x922B20u), 0x006AC1AB);  // 006AC1A5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006AC1AB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006AC1AD mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006AC1B0 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 006AC1B3 mov [esp+0x38], ecx
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 006AC1B7 movss xmm2, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 006AC1BD mov [esp+0x3C], edx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 006AC1C1 movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EB90u);  // 006AC1C7 subss xmm1, [0x0083EB90]
    Push(c, 0x0u);  // 006AC1CF push 0x00
    c.ecx = c.esp + 0x48u;  // 006AC1D1 lea ecx, [esp+0x48]
    W32(c.esp + 0x44u, c.eax);  // 006AC1D5 mov [esp+0x44], eax
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 006AC1D9 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ED80u));  // 006AC1DF addss xmm0, [0x0083ED80]
    Push(c, c.ecx);  // 006AC1E7 push ecx
    c.edx = c.esp + 0x24u;  // 006AC1E8 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006AC1EC push edx
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 006AC1ED movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 006AC1F3 movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006AC1F9 movss [esp+0x58], xmm0
    CallAt(c, R32(0x9222F0u), 0x006AC205);  // 006AC1FF call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006AC205 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AC208 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 006AC20C mov edi, eax
    W8(c.esp + 0x68u, uint8_t(0xAu));  // 006AC20E mov byte ptr [esp+0x68], 0x0A
    CallAt(c, 0x0011D640, 0x006AC218);  // 006AC213 call 0x0011D640
    LoadSS(c, 0, R32(0x83EF08u));  // 006AC218 movss xmm0, dword ptr [0x0083EF08]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006AC220 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 006AC226 mov eax, [esp+0x18]
    Push(c, c.eax);  // 006AC22A push eax
    Push(c, c.ecx);  // 006AC22B push ecx
    c.eax = c.esp;  // 006AC22C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006AC22E mov [esp+0x20], esp
    Push(c, c.ecx);  // 006AC232 push ecx
    W32(c.eax, c.edi);  // 006AC233 mov [eax], edi
    c.eax = c.esp;  // 006AC235 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006AC237 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006AC23B mov [eax], esi
    CallAt(c, 0x001285E0, 0x006AC242);  // 006AC23D call 0x001285E0
    c.esp = c.esp + 0xCu;  // 006AC242 add esp, 0x0C
loc_006AC245:
    c.edi = c.edi | 0xFFFFFFFFu;  // 006AC245 or edi, 0xFFFFFFFF
loc_006AC248:
    c.esi = R32(c.esp + 0x1Cu);  // 006AC248 mov esi, [esp+0x1C]
    Push(c, c.esi);  // 006AC24C push esi
    CallAt(c, R32(0x922568u), 0x006AC253);  // 006AC24D call [0x00922568]
    Push(c, c.esi);  // 006AC253 push esi
    CallAt(c, R32(0x9227C0u), 0x006AC25A);  // 006AC254 call [0x009227C0]
    c.esp = c.esp + 0x8u;  // 006AC25A add esp, 0x08
    Push(c, 0x815B50u);  // 006AC25D push 0x815B50
    c.ecx = c.esp + 0x18u;  // 006AC262 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AC26B);  // 006AC266 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 006AC26B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006AC26F push ecx
    Push(c, c.ebp);  // 006AC270 push ebp
    W8(c.esp + 0x70u, uint8_t(0x19u));  // 006AC271 mov byte ptr [esp+0x70], 0x19
    CallAt(c, R32(0x9225F0u), 0x006AC27C);  // 006AC276 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006AC27C add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006AC27F lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0xAu));  // 006AC283 mov byte ptr [esp+0x68], 0x0A
    CallAt(c, 0x0011D640, 0x006AC28D);  // 006AC288 call 0x0011D640
    c.edx = c.esp + 0x48u;  // 006AC28D lea edx, [esp+0x48]
    Push(c, c.ebp);  // 006AC291 push ebp
    Push(c, c.edx);  // 006AC292 push edx
    CallAt(c, R32(0x922BA0u), 0x006AC299);  // 006AC293 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006AC299 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 006AC29B mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 006AC29F mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 006AC2A2 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006AC2A6 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x5Cu;  // 006AC2A9 lea ecx, [esp+0x5C]
    Push(c, c.ebp);  // 006AC2AD push ebp
    Push(c, c.ecx);  // 006AC2AE push ecx
    W32(c.esp + 0x54u, c.eax);  // 006AC2AF mov [esp+0x54], eax
    CallAt(c, R32(0x922B20u), 0x006AC2B9);  // 006AC2B3 call [0x00922B20]
    c.edx = R32(c.eax);  // 006AC2B9 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 006AC2BB mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 006AC2BF mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 006AC2C2 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 006AC2C6 mov edx, [eax+0x08]
    c.eax = R32(0x8CACB8u);  // 006AC2C9 mov eax, [0x008CACB8]
    Push(c, c.eax);  // 006AC2CE push eax
    c.ecx = c.esp + 0x50u;  // 006AC2CF lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 006AC2D3 push ecx
    W32(c.esp + 0x50u, c.edx);  // 006AC2D4 mov [esp+0x50], edx
    c.edx = c.esp + 0x48u;  // 006AC2D8 lea edx, [esp+0x48]
    Push(c, c.edx);  // 006AC2DC push edx
    Push(c, 0x178596FBu);  // 006AC2DD push 0x178596FB
    Push(c, c.ebp);  // 006AC2E2 push ebp
    CallAt(c, R32(0x9224C0u), 0x006AC2E9);  // 006AC2E3 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006AC2E9 add esp, 0x24
    Push(c, 0x815B50u);  // 006AC2EC push 0x815B50
    c.ecx = c.esp + 0x18u;  // 006AC2F1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AC2FA);  // 006AC2F5 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 006AC2FA lea eax, [esp+0x14]
    Push(c, c.eax);  // 006AC2FE push eax
    Push(c, c.ebx);  // 006AC2FF push ebx
    W8(c.esp + 0x70u, uint8_t(0x1Au));  // 006AC300 mov byte ptr [esp+0x70], 0x1A
    CallAt(c, R32(0x9225F0u), 0x006AC30B);  // 006AC305 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006AC30B add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006AC30E lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0xAu));  // 006AC312 mov byte ptr [esp+0x68], 0x0A
    CallAt(c, 0x0011D640, 0x006AC31C);  // 006AC317 call 0x0011D640
    c.ecx = c.esp + 0x54u;  // 006AC31C lea ecx, [esp+0x54]
    Push(c, c.ebx);  // 006AC320 push ebx
    Push(c, c.ecx);  // 006AC321 push ecx
    CallAt(c, R32(0x922BA0u), 0x006AC328);  // 006AC322 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006AC328 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 006AC32A mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 006AC32E mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 006AC331 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 006AC335 mov edx, [eax+0x08]
    c.eax = c.esp + 0x50u;  // 006AC338 lea eax, [esp+0x50]
    Push(c, c.ebx);  // 006AC33C push ebx
    Push(c, c.eax);  // 006AC33D push eax
    W32(c.esp + 0x54u, c.edx);  // 006AC33E mov [esp+0x54], edx
    CallAt(c, R32(0x922B20u), 0x006AC348);  // 006AC342 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006AC348 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 006AC34A mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006AC34E mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 006AC351 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 006AC355 mov eax, [eax+0x08]
    c.ecx = R32(0x8CACC4u);  // 006AC358 mov ecx, [0x008CACC4]
    Push(c, c.ecx);  // 006AC35E push ecx
    c.edx = c.esp + 0x50u;  // 006AC35F lea edx, [esp+0x50]
    Push(c, c.edx);  // 006AC363 push edx
    W32(c.esp + 0x50u, c.eax);  // 006AC364 mov [esp+0x50], eax
    c.eax = c.esp + 0x48u;  // 006AC368 lea eax, [esp+0x48]
    Push(c, c.eax);  // 006AC36C push eax
    Push(c, 0x198596FBu);  // 006AC36D push 0x198596FB
    Push(c, c.ebx);  // 006AC372 push ebx
    CallAt(c, R32(0x9224C0u), 0x006AC379);  // 006AC373 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006AC379 add esp, 0x24
    Push(c, 0x815B50u);  // 006AC37C push 0x815B50
    c.ecx = c.esp + 0x18u;  // 006AC381 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AC38A);  // 006AC385 call 0x0011EB50
    c.esi = R32(c.esp + 0x20u);  // 006AC38A mov esi, [esp+0x20]
    c.ecx = c.esp + 0x14u;  // 006AC38E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006AC392 push ecx
    Push(c, c.esi);  // 006AC393 push esi
    W8(c.esp + 0x70u, uint8_t(0x1Bu));  // 006AC394 mov byte ptr [esp+0x70], 0x1B
    CallAt(c, R32(0x9225F0u), 0x006AC39F);  // 006AC399 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006AC39F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006AC3A2 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0xAu));  // 006AC3A6 mov byte ptr [esp+0x68], 0x0A
    CallAt(c, 0x0011D640, 0x006AC3B0);  // 006AC3AB call 0x0011D640
    c.edx = c.esp + 0x54u;  // 006AC3B0 lea edx, [esp+0x54]
    Push(c, c.esi);  // 006AC3B4 push esi
    Push(c, c.edx);  // 006AC3B5 push edx
    CallAt(c, R32(0x922BA0u), 0x006AC3BC);  // 006AC3B6 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006AC3BC mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 006AC3BE mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 006AC3C2 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 006AC3C5 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006AC3C9 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x50u;  // 006AC3CC lea ecx, [esp+0x50]
    Push(c, c.esi);  // 006AC3D0 push esi
    Push(c, c.ecx);  // 006AC3D1 push ecx
    W32(c.esp + 0x54u, c.eax);  // 006AC3D2 mov [esp+0x54], eax
    CallAt(c, R32(0x922B20u), 0x006AC3DC);  // 006AC3D6 call [0x00922B20]
    c.edx = R32(c.eax);  // 006AC3DC mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 006AC3DE mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 006AC3E2 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 006AC3E5 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 006AC3E9 mov edx, [eax+0x08]
    c.eax = R32(0x8CACD0u);  // 006AC3EC mov eax, [0x008CACD0]
    Push(c, c.eax);  // 006AC3F1 push eax
    c.ecx = c.esp + 0x50u;  // 006AC3F2 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 006AC3F6 push ecx
    W32(c.esp + 0x50u, c.edx);  // 006AC3F7 mov [esp+0x50], edx
    c.edx = c.esp + 0x48u;  // 006AC3FB lea edx, [esp+0x48]
    Push(c, c.edx);  // 006AC3FF push edx
    Push(c, 0x1B8596FBu);  // 006AC400 push 0x1B8596FB
    Push(c, c.esi);  // 006AC405 push esi
    CallAt(c, R32(0x9224C0u), 0x006AC40C);  // 006AC406 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006AC40C add esp, 0x24
    Push(c, 0x815AB4u);  // 006AC40F push 0x815AB4
    c.ecx = c.esp + 0x18u;  // 006AC414 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AC41D);  // 006AC418 call 0x0011EB50
    Push(c, 0x0u);  // 006AC41D push 0x00
    Push(c, 0x0u);  // 006AC41F push 0x00
    Push(c, 0x0u);  // 006AC421 push 0x00
    c.eax = c.esp + 0x20u;  // 006AC423 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AC427 push 0xD786B4C
    Push(c, c.eax);  // 006AC42C push eax
    W8(c.esp + 0x7Cu, uint8_t(0x1Cu));  // 006AC42D mov byte ptr [esp+0x7C], 0x1C
    CallAt(c, R32(0x9221C4u), 0x006AC438);  // 006AC432 call [0x009221C4]
    Push(c, c.eax);  // 006AC438 push eax
    CallAt(c, R32(0x922564u), 0x006AC43F);  // 006AC439 call [0x00922564]
    c.esp = c.esp + 0x18u;  // 006AC43F add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 006AC442 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0xAu));  // 006AC446 mov byte ptr [esp+0x68], 0x0A
    CallAt(c, 0x0011D640, 0x006AC450);  // 006AC44B call 0x0011D640
    Push(c, 0x815AB4u);  // 006AC450 push 0x815AB4
    c.ecx = c.esp + 0x1Cu;  // 006AC455 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006AC45E);  // 006AC459 call 0x0011EB50
    Push(c, 0x0u);  // 006AC45E push 0x00
    Push(c, 0x0u);  // 006AC460 push 0x00
    W8(c.esp + 0x70u, uint8_t(0x1Du));  // 006AC462 mov byte ptr [esp+0x70], 0x1D
    Push(c, 0x0u);  // 006AC467 push 0x00
    c.ecx = c.esp + 0x24u;  // 006AC469 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006AC46D push 0xD786B4C
    Push(c, c.ecx);  // 006AC472 push ecx
    CallAt(c, R32(0x9221C4u), 0x006AC479);  // 006AC473 call [0x009221C4]
    Push(c, c.eax);  // 006AC479 push eax
    CallAt(c, R32(0x9227BCu), 0x006AC480);  // 006AC47A call [0x009227BC]
    c.esp = c.esp + 0x18u;  // 006AC480 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 006AC483 lea ecx, [esp+0x18]
    W8(c.esp + 0x68u, uint8_t(0xAu));  // 006AC487 mov byte ptr [esp+0x68], 0x0A
    CallAt(c, 0x0011D640, 0x006AC491);  // 006AC48C call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 006AC491 mov eax, [esp+0x24]
    ua = c.eax;
    W32(c.esp + 0x68u, c.edi);  // 006AC497 mov [esp+0x68], edi
    if (ua != 0) {  // 006AC49B jz 0x006AC4A6
        Push(c, c.eax);  // 006AC49D push eax
        CallAt(c, 0x002F5E10, 0x006AC4A3);  // 006AC49E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AC4A3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x60u);  // 006AC4A6 mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 006AC4AA pop edi
    c.esi = Pop(c);  // 006AC4AB pop esi
    c.ebp = Pop(c);  // 006AC4AC pop ebp
    W32(c.fs_base, c.ecx);  // 006AC4AD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006AC4B4 pop ebx
    c.esp = c.esp + 0x5Cu;  // 006AC4B5 add esp, 0x5C
    return Ret(c);  // 006AC4B8 ret
}

// BroLvl_omaha_beach_DepotExplosionAnims_RunOnLoop_6AC4C0 (006AC4C0): the texts depot_anim1, depot_anim2, depot_anim3, depot_anim4, depot_anim6, depot_anim7, depot_anim8, depot_anim9, depot_anim10, origin_depot_explosion, origin_depot_audio, OMA_Fuel_Depot_Explo, depot_exp, fire_fuel_a150_xxlg_a, script_origin, omaha_depot_bunkers, depot_delete, depot_barrels, depot_rubble_unhide; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTillTimeout, Scr_GetArgStrings, DynArray_Resize, Scr_Free; the script interface's 0x9221C4, 0x9221E4, 0x9221DC, 0x922B20, 0x9222F0, 0x9221EC, 0x9225F0, 0x922BA0, 0x9224C0, 0x922568, 0x9227C0, 0x922564, 0x9227BC; a loop; an SEH frame
void BroLvl_omaha_beach_DepotExplosionAnims_RunOnLoop_6AC4C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006AC4C0 push 0xFFFFFFFF
    Push(c, 0x35D5CAu);  // 006AC4C2 push 0x35D5CA
    c.eax = R32(c.fs_base);  // 006AC4C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006AC4CD push eax
    W32(c.fs_base, c.esp);  // 006AC4CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 006AC4D5 sub esp, 0x6C
    Push(c, c.ebx);  // 006AC4D8 push ebx
    Push(c, c.ebp);  // 006AC4D9 push ebp
    Push(c, c.esi);  // 006AC4DA push esi
    Push(c, c.edi);  // 006AC4DB push edi
    Push(c, 0x817A2Cu);  // 006AC4DC push 0x817A2C
    c.ecx = c.esp + 0x14u;  // 006AC4E1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AC4EA);  // 006AC4E5 call 0x0011EB50
    Push(c, 0x0u);  // 006AC4EA push 0x00
    Push(c, 0x0u);  // 006AC4EC push 0x00
    Push(c, 0x0u);  // 006AC4EE push 0x00
    c.eax = c.esp + 0x1Cu;  // 006AC4F0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AC4F4 push 0xD786B4C
    Push(c, c.eax);  // 006AC4F9 push eax
    W32(c.esp + 0x98u, 0x0u);  // 006AC4FA mov dword ptr [esp+0x98], 0x00
    CallAt(c, R32(0x9221C4u), 0x006AC50B);  // 006AC505 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006AC50B or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006AC50E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006AC511 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006AC515 mov edi, eax
    W32(c.esp + 0x84u, c.esi);  // 006AC517 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006AC523);  // 006AC51E call 0x0011D640
    Push(c, 0x817A20u);  // 006AC523 push 0x817A20
    c.ecx = c.esp + 0x14u;  // 006AC528 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AC531);  // 006AC52C call 0x0011EB50
    Push(c, 0x0u);  // 006AC531 push 0x00
    Push(c, 0x0u);  // 006AC533 push 0x00
    Push(c, 0x0u);  // 006AC535 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006AC537 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AC53B push 0xD786B4C
    Push(c, c.ecx);  // 006AC540 push ecx
    W32(c.esp + 0x98u, 0x1u);  // 006AC541 mov dword ptr [esp+0x98], 0x01
    CallAt(c, R32(0x9221C4u), 0x006AC552);  // 006AC54C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AC552 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006AC555 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006AC559 mov ebp, eax
    W32(c.esp + 0x84u, c.esi);  // 006AC55B mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006AC567);  // 006AC562 call 0x0011D640
    Push(c, 0x817A14u);  // 006AC567 push 0x817A14
    c.ecx = c.esp + 0x14u;  // 006AC56C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AC575);  // 006AC570 call 0x0011EB50
    Push(c, 0x0u);  // 006AC575 push 0x00
    Push(c, 0x0u);  // 006AC577 push 0x00
    Push(c, 0x0u);  // 006AC579 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006AC57B lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AC57F push 0xD786B4C
    Push(c, c.edx);  // 006AC584 push edx
    W32(c.esp + 0x98u, 0x2u);  // 006AC585 mov dword ptr [esp+0x98], 0x02
    CallAt(c, R32(0x9221C4u), 0x006AC596);  // 006AC590 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AC596 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006AC599 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006AC59D mov ebx, eax
    W32(c.esp + 0x84u, c.esi);  // 006AC59F mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006AC5AB);  // 006AC5A6 call 0x0011D640
    Push(c, 0x817A08u);  // 006AC5AB push 0x817A08
    c.ecx = c.esp + 0x14u;  // 006AC5B0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AC5B9);  // 006AC5B4 call 0x0011EB50
    Push(c, 0x0u);  // 006AC5B9 push 0x00
    Push(c, 0x0u);  // 006AC5BB push 0x00
    Push(c, 0x0u);  // 006AC5BD push 0x00
    c.eax = c.esp + 0x1Cu;  // 006AC5BF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AC5C3 push 0xD786B4C
    Push(c, c.eax);  // 006AC5C8 push eax
    W32(c.esp + 0x98u, 0x3u);  // 006AC5C9 mov dword ptr [esp+0x98], 0x03
    CallAt(c, R32(0x9221C4u), 0x006AC5DA);  // 006AC5D4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AC5DA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006AC5DD lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.eax);  // 006AC5E1 mov [esp+0x28], eax
    W32(c.esp + 0x84u, c.esi);  // 006AC5E5 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006AC5F1);  // 006AC5EC call 0x0011D640
    Push(c, 0x8177D8u);  // 006AC5F1 push 0x8177D8
    c.ecx = c.esp + 0x14u;  // 006AC5F6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AC5FF);  // 006AC5FA call 0x0011EB50
    Push(c, 0x0u);  // 006AC5FF push 0x00
    Push(c, 0x0u);  // 006AC601 push 0x00
    W32(c.esp + 0x8Cu, 0x4u);  // 006AC603 mov dword ptr [esp+0x8C], 0x04
    Push(c, 0x0u);  // 006AC60E push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006AC610 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AC614 push 0xD786B4C
    Push(c, c.ecx);  // 006AC619 push ecx
    CallAt(c, R32(0x9221C4u), 0x006AC620);  // 006AC61A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AC620 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006AC623 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.eax);  // 006AC627 mov [esp+0x2C], eax
    W32(c.esp + 0x84u, c.esi);  // 006AC62B mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006AC637);  // 006AC632 call 0x0011D640
    Push(c, 0x8177CCu);  // 006AC637 push 0x8177CC
    c.ecx = c.esp + 0x14u;  // 006AC63C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AC645);  // 006AC640 call 0x0011EB50
    Push(c, 0x0u);  // 006AC645 push 0x00
    Push(c, 0x0u);  // 006AC647 push 0x00
    Push(c, 0x0u);  // 006AC649 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006AC64B lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AC64F push 0xD786B4C
    Push(c, c.edx);  // 006AC654 push edx
    W32(c.esp + 0x98u, 0x5u);  // 006AC655 mov dword ptr [esp+0x98], 0x05
    CallAt(c, R32(0x9221C4u), 0x006AC666);  // 006AC660 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AC666 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006AC669 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.eax);  // 006AC66D mov [esp+0x30], eax
    W32(c.esp + 0x84u, c.esi);  // 006AC671 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006AC67D);  // 006AC678 call 0x0011D640
    Push(c, 0x8179FCu);  // 006AC67D push 0x8179FC
    c.ecx = c.esp + 0x14u;  // 006AC682 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AC68B);  // 006AC686 call 0x0011EB50
    Push(c, 0x0u);  // 006AC68B push 0x00
    Push(c, 0x0u);  // 006AC68D push 0x00
    Push(c, 0x0u);  // 006AC68F push 0x00
    c.eax = c.esp + 0x1Cu;  // 006AC691 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AC695 push 0xD786B4C
    Push(c, c.eax);  // 006AC69A push eax
    W32(c.esp + 0x98u, 0x6u);  // 006AC69B mov dword ptr [esp+0x98], 0x06
    CallAt(c, R32(0x9221C4u), 0x006AC6AC);  // 006AC6A6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AC6AC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006AC6AF lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.eax);  // 006AC6B3 mov [esp+0x34], eax
    W32(c.esp + 0x84u, c.esi);  // 006AC6B7 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006AC6C3);  // 006AC6BE call 0x0011D640
    Push(c, 0x8179F0u);  // 006AC6C3 push 0x8179F0
    c.ecx = c.esp + 0x14u;  // 006AC6C8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AC6D1);  // 006AC6CC call 0x0011EB50
    Push(c, 0x0u);  // 006AC6D1 push 0x00
    Push(c, 0x0u);  // 006AC6D3 push 0x00
    Push(c, 0x0u);  // 006AC6D5 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006AC6D7 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AC6DB push 0xD786B4C
    Push(c, c.ecx);  // 006AC6E0 push ecx
    W32(c.esp + 0x98u, 0x7u);  // 006AC6E1 mov dword ptr [esp+0x98], 0x07
    CallAt(c, R32(0x9221C4u), 0x006AC6F2);  // 006AC6EC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AC6F2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006AC6F5 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.eax);  // 006AC6F9 mov [esp+0x38], eax
    W32(c.esp + 0x84u, c.esi);  // 006AC6FD mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006AC709);  // 006AC704 call 0x0011D640
    Push(c, 0x8179E0u);  // 006AC709 push 0x8179E0
    c.ecx = c.esp + 0x14u;  // 006AC70E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AC717);  // 006AC712 call 0x0011EB50
    Push(c, 0x0u);  // 006AC717 push 0x00
    Push(c, 0x0u);  // 006AC719 push 0x00
    Push(c, 0x0u);  // 006AC71B push 0x00
    c.edx = c.esp + 0x1Cu;  // 006AC71D lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AC721 push 0xD786B4C
    Push(c, c.edx);  // 006AC726 push edx
    W32(c.esp + 0x98u, 0x8u);  // 006AC727 mov dword ptr [esp+0x98], 0x08
    CallAt(c, R32(0x9221C4u), 0x006AC738);  // 006AC732 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AC738 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006AC73B lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.eax);  // 006AC73F mov [esp+0x3C], eax
    W32(c.esp + 0x84u, c.esi);  // 006AC743 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006AC74F);  // 006AC74A call 0x0011D640
    Push(c, 0x8179C8u);  // 006AC74F push 0x8179C8
    c.ecx = c.esp + 0x18u;  // 006AC754 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AC75D);  // 006AC758 call 0x0011EB50
    Push(c, 0x0u);  // 006AC75D push 0x00
    Push(c, 0x0u);  // 006AC75F push 0x00
    Push(c, 0x0u);  // 006AC761 push 0x00
    c.eax = c.esp + 0x20u;  // 006AC763 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AC767 push 0xD786B4C
    Push(c, c.eax);  // 006AC76C push eax
    W32(c.esp + 0x98u, 0x9u);  // 006AC76D mov dword ptr [esp+0x98], 0x09
    CallAt(c, R32(0x9221C4u), 0x006AC77E);  // 006AC778 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AC77E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AC781 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 006AC785 mov [esp+0x10], eax
    W32(c.esp + 0x84u, c.esi);  // 006AC789 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006AC795);  // 006AC790 call 0x0011D640
    Push(c, 0x81779Cu);  // 006AC795 push 0x81779C
    c.ecx = c.esp + 0x18u;  // 006AC79A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AC7A3);  // 006AC79E call 0x0011EB50
    Push(c, 0x0u);  // 006AC7A3 push 0x00
    Push(c, 0x0u);  // 006AC7A5 push 0x00
    Push(c, 0x0u);  // 006AC7A7 push 0x00
    c.ecx = c.esp + 0x20u;  // 006AC7A9 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AC7AD push 0xD786B4C
    Push(c, c.ecx);  // 006AC7B2 push ecx
    W32(c.esp + 0x98u, 0xAu);  // 006AC7B3 mov dword ptr [esp+0x98], 0x0A
    CallAt(c, R32(0x9221C4u), 0x006AC7C4);  // 006AC7BE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AC7C4 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AC7C7 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 006AC7CB mov [esp+0x1C], eax
    W32(c.esp + 0x84u, c.esi);  // 006AC7CF mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006AC7DB);  // 006AC7D6 call 0x0011D640
    Push(c, 0x8179B0u);  // 006AC7DB push 0x8179B0
    c.ecx = c.esp + 0x18u;  // 006AC7E0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AC7E9);  // 006AC7E4 call 0x0011EB50
    c.eax = R32(c.esp + 0x1Cu);  // 006AC7E9 mov eax, [esp+0x1C]
    Push(c, 0x0u);  // 006AC7ED push 0x00
    Push(c, 0x0u);  // 006AC7EF push 0x00
    Push(c, 0xEE10BAF5u);  // 006AC7F1 push 0xEE10BAF5
    c.edx = c.esp + 0x20u;  // 006AC7F6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006AC7FA push edx
    Push(c, c.eax);  // 006AC7FB push eax
    W32(c.esp + 0x98u, 0xBu);  // 006AC7FC mov dword ptr [esp+0x98], 0x0B
    CallAt(c, R32(0x9221E4u), 0x006AC80D);  // 006AC807 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 006AC80D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AC810 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.eax);  // 006AC814 mov [esp+0x24], eax
    W32(c.esp + 0x84u, c.esi);  // 006AC818 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006AC824);  // 006AC81F call 0x0011D640
    Push(c, 0x816048u);  // 006AC824 push 0x816048
    c.ecx = c.esp + 0x18u;  // 006AC829 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AC832);  // 006AC82D call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 006AC832 mov edx, [esp+0x10]
    Push(c, 0x0u);  // 006AC836 push 0x00
    Push(c, 0x0u);  // 006AC838 push 0x00
    Push(c, 0x0u);  // 006AC83A push 0x00
    c.ecx = c.esp + 0x20u;  // 006AC83C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006AC840 push ecx
    Push(c, c.edx);  // 006AC841 push edx
    W32(c.esp + 0x98u, 0xCu);  // 006AC842 mov dword ptr [esp+0x98], 0x0C
    CallAt(c, R32(0x9221DCu), 0x006AC853);  // 006AC84D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006AC853 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AC856 lea ecx, [esp+0x14]
    W32(c.esp + 0x84u, c.esi);  // 006AC85A mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006AC866);  // 006AC861 call 0x0011D640
    Push(c, 0x81601Cu);  // 006AC866 push 0x81601C
    c.ecx = c.esp + 0x1Cu;  // 006AC86B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006AC874);  // 006AC86F call 0x0011EB50
    Push(c, 0x83AB88u);  // 006AC874 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 006AC879 lea ecx, [esp+0x18]
    W32(c.esp + 0x88u, 0xDu);  // 006AC87D mov dword ptr [esp+0x88], 0x0D
    CallAt(c, 0x0011EB50, 0x006AC88D);  // 006AC888 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 006AC88D mov eax, [esp+0x10]
    Push(c, c.eax);  // 006AC891 push eax
    c.ecx = c.esp + 0x68u;  // 006AC892 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 006AC896 push ecx
    W8(c.esp + 0x8Cu, uint8_t(0xEu));  // 006AC897 mov byte ptr [esp+0x8C], 0x0E
    CallAt(c, R32(0x922B20u), 0x006AC8A5);  // 006AC89F call [0x00922B20]
    c.edx = R32(c.eax);  // 006AC8A5 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006AC8A7 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 006AC8AA mov [esp+0x54], edx
    c.edx = R32(c.eax + 0x8u);  // 006AC8AE mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 006AC8B1 movss xmm2, dword ptr [esp+0x54]
    W32(c.esp + 0x58u, c.ecx);  // 006AC8B7 mov [esp+0x58], ecx
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 006AC8BB movss xmm1, dword ptr [esp+0x58]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EBF0u));  // 006AC8C1 addss xmm1, [0x0083EBF0]
    Push(c, 0x0u);  // 006AC8C9 push 0x00
    c.eax = c.esp + 0x64u;  // 006AC8CB lea eax, [esp+0x64]
    W32(c.esp + 0x60u, c.edx);  // 006AC8CF mov [esp+0x60], edx
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 006AC8D3 movss xmm0, dword ptr [esp+0x60]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB64u);  // 006AC8D9 subss xmm0, [0x0083EB64]
    Push(c, c.eax);  // 006AC8E1 push eax
    c.ecx = c.esp + 0x24u;  // 006AC8E2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006AC8E6 push ecx
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 006AC8E7 movss [esp+0x6C], xmm2
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 006AC8ED movss [esp+0x70], xmm1
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 006AC8F3 movss [esp+0x74], xmm0
    CallAt(c, R32(0x9222F0u), 0x006AC8FF);  // 006AC8F9 call [0x009222F0]
    Push(c, 0x0u);  // 006AC8FF push 0x00
    Push(c, 0x0u);  // 006AC901 push 0x00
    Push(c, 0x0u);  // 006AC903 push 0x00
    c.edx = c.esp + 0x38u;  // 006AC905 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006AC909 push edx
    Push(c, c.eax);  // 006AC90A push eax
    CallAt(c, R32(0x9221DCu), 0x006AC911);  // 006AC90B call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 006AC911 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 006AC914 lea ecx, [esp+0x14]
    W8(c.esp + 0x84u, uint8_t(0xDu));  // 006AC918 mov byte ptr [esp+0x84], 0x0D
    CallAt(c, 0x0011D640, 0x006AC925);  // 006AC920 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006AC925 lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, c.esi);  // 006AC929 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006AC935);  // 006AC930 call 0x0011D640
    Push(c, 0x81601Cu);  // 006AC935 push 0x81601C
    c.ecx = c.esp + 0x18u;  // 006AC93A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AC943);  // 006AC93E call 0x0011EB50
    Push(c, 0x83AB88u);  // 006AC943 push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 006AC948 lea ecx, [esp+0x1C]
    W32(c.esp + 0x88u, 0xFu);  // 006AC94C mov dword ptr [esp+0x88], 0x0F
    CallAt(c, 0x0011EB50, 0x006AC95C);  // 006AC957 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 006AC95C mov eax, [esp+0x10]
    Push(c, c.eax);  // 006AC960 push eax
    c.ecx = c.esp + 0x68u;  // 006AC961 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 006AC965 push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x10u));  // 006AC966 mov byte ptr [esp+0x8C], 0x10
    CallAt(c, R32(0x922B20u), 0x006AC974);  // 006AC96E call [0x00922B20]
    c.edx = R32(c.eax);  // 006AC974 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006AC976 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 006AC979 mov [esp+0x54], edx
    c.edx = R32(c.eax + 0x8u);  // 006AC97D mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 006AC980 movss xmm2, dword ptr [esp+0x54]
    W32(c.esp + 0x58u, c.ecx);  // 006AC986 mov [esp+0x58], ecx
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 006AC98A movss xmm1, dword ptr [esp+0x58]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EBF0u);  // 006AC990 subss xmm1, [0x0083EBF0]
    Push(c, 0x0u);  // 006AC998 push 0x00
    c.eax = c.esp + 0x64u;  // 006AC99A lea eax, [esp+0x64]
    W32(c.esp + 0x60u, c.edx);  // 006AC99E mov [esp+0x60], edx
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 006AC9A2 movss xmm0, dword ptr [esp+0x60]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EDCCu);  // 006AC9A8 subss xmm0, [0x0083EDCC]
    Push(c, c.eax);  // 006AC9B0 push eax
    c.ecx = c.esp + 0x28u;  // 006AC9B1 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006AC9B5 push ecx
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 006AC9B6 movss [esp+0x6C], xmm2
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 006AC9BC movss [esp+0x70], xmm1
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 006AC9C2 movss [esp+0x74], xmm0
    CallAt(c, R32(0x9222F0u), 0x006AC9CE);  // 006AC9C8 call [0x009222F0]
    Push(c, 0x0u);  // 006AC9CE push 0x00
    Push(c, 0x0u);  // 006AC9D0 push 0x00
    Push(c, 0x0u);  // 006AC9D2 push 0x00
    c.edx = c.esp + 0x34u;  // 006AC9D4 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006AC9D8 push edx
    Push(c, c.eax);  // 006AC9D9 push eax
    CallAt(c, R32(0x9221DCu), 0x006AC9E0);  // 006AC9DA call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 006AC9E0 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006AC9E3 lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t(0xFu));  // 006AC9E7 mov byte ptr [esp+0x84], 0x0F
    CallAt(c, 0x0011D640, 0x006AC9F4);  // 006AC9EF call 0x0011D640
    W32(c.esp + 0x84u, c.esi);  // 006AC9F4 mov [esp+0x84], esi
    c.ecx = c.esp + 0x14u;  // 006AC9FB lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x006ACA04);  // 006AC9FF call 0x0011D640
    c.eax = 0xEE10BAF5u;  // 006ACA04 mov eax, 0xEE10BAF5
    Push(c, 0x3F800000u);  // 006ACA09 push 0x3F800000
    Push(c, c.eax);  // 006ACA0E push eax
    Push(c, c.ecx);  // 006ACA0F push ecx
    c.ecx = R32(c.esp + 0x28u);  // 006ACA10 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 006ACA14 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006ACA16 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 006ACA1A mov [eax], ecx
    CallAt(c, 0x0011E5E0, 0x006ACA21);  // 006ACA1C call 0x0011E5E0
    c.edx = R32(c.esp + 0x30u);  // 006ACA21 mov edx, [esp+0x30]
    Push(c, c.edx);  // 006ACA25 push edx
    CallAt(c, R32(0x9221ECu), 0x006ACA2C);  // 006ACA26 call [0x009221EC]
    c.esp = c.esp + 0x10u;  // 006ACA2C add esp, 0x10
    Push(c, 0x815B50u);  // 006ACA2F push 0x815B50
    c.ecx = c.esp + 0x20u;  // 006ACA34 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006ACA3D);  // 006ACA38 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 006ACA3D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006ACA41 push eax
    Push(c, c.edi);  // 006ACA42 push edi
    W32(c.esp + 0x8Cu, 0x11u);  // 006ACA43 mov dword ptr [esp+0x8C], 0x11
    CallAt(c, R32(0x9225F0u), 0x006ACA54);  // 006ACA4E call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006ACA54 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006ACA57 lea ecx, [esp+0x1C]
    W32(c.esp + 0x84u, c.esi);  // 006ACA5B mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006ACA67);  // 006ACA62 call 0x0011D640
    c.ecx = c.esp + 0x64u;  // 006ACA67 lea ecx, [esp+0x64]
    Push(c, c.edi);  // 006ACA6B push edi
    Push(c, c.ecx);  // 006ACA6C push ecx
    CallAt(c, R32(0x922BA0u), 0x006ACA73);  // 006ACA6D call [0x00922BA0]
    c.edx = R32(c.eax);  // 006ACA73 mov edx, [eax]
    W32(c.esp + 0x60u, c.edx);  // 006ACA75 mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x4u);  // 006ACA79 mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 006ACA7C mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x8u);  // 006ACA80 mov edx, [eax+0x08]
    c.eax = c.esp + 0x78u;  // 006ACA83 lea eax, [esp+0x78]
    Push(c, c.edi);  // 006ACA87 push edi
    Push(c, c.eax);  // 006ACA88 push eax
    W32(c.esp + 0x70u, c.edx);  // 006ACA89 mov [esp+0x70], edx
    CallAt(c, R32(0x922B20u), 0x006ACA93);  // 006ACA8D call [0x00922B20]
    c.ecx = R32(c.eax);  // 006ACA93 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 006ACA95 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006ACA99 mov edx, [eax+0x04]
    c.ecx = R32(0x8CACDCu);  // 006ACA9C mov ecx, [0x008CACDC]
    W32(c.esp + 0x60u, c.edx);  // 006ACAA2 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 006ACAA6 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006ACAA9 push ecx
    c.edx = c.esp + 0x6Cu;  // 006ACAAA lea edx, [esp+0x6C]
    Push(c, c.edx);  // 006ACAAE push edx
    W32(c.esp + 0x6Cu, c.eax);  // 006ACAAF mov [esp+0x6C], eax
    c.eax = c.esp + 0x64u;  // 006ACAB3 lea eax, [esp+0x64]
    Push(c, c.eax);  // 006ACAB7 push eax
    Push(c, 0xECB0C550u);  // 006ACAB8 push 0xECB0C550
    Push(c, c.edi);  // 006ACABD push edi
    CallAt(c, R32(0x9224C0u), 0x006ACAC4);  // 006ACABE call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006ACAC4 add esp, 0x24
    Push(c, 0x815B50u);  // 006ACAC7 push 0x815B50
    c.ecx = c.esp + 0x20u;  // 006ACACC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006ACAD5);  // 006ACAD0 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 006ACAD5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006ACAD9 push ecx
    Push(c, c.ebp);  // 006ACADA push ebp
    W32(c.esp + 0x8Cu, 0x12u);  // 006ACADB mov dword ptr [esp+0x8C], 0x12
    CallAt(c, R32(0x9225F0u), 0x006ACAEC);  // 006ACAE6 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006ACAEC add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006ACAEF lea ecx, [esp+0x1C]
    W32(c.esp + 0x84u, c.esi);  // 006ACAF3 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006ACAFF);  // 006ACAFA call 0x0011D640
    c.edx = c.esp + 0x70u;  // 006ACAFF lea edx, [esp+0x70]
    Push(c, c.ebp);  // 006ACB03 push ebp
    Push(c, c.edx);  // 006ACB04 push edx
    CallAt(c, R32(0x922BA0u), 0x006ACB0B);  // 006ACB05 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006ACB0B mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 006ACB0D mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 006ACB11 mov edx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 006ACB14 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 006ACB18 mov eax, [eax+0x08]
    W32(c.esp + 0x68u, c.eax);  // 006ACB1B mov [esp+0x68], eax
    Push(c, c.ebp);  // 006ACB1F push ebp
    c.ecx = c.esp + 0x70u;  // 006ACB20 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 006ACB24 push ecx
    CallAt(c, R32(0x922B20u), 0x006ACB2B);  // 006ACB25 call [0x00922B20]
    c.edx = R32(c.eax);  // 006ACB2B mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 006ACB2D mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006ACB31 mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 006ACB34 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 006ACB38 mov edx, [eax+0x08]
    c.eax = R32(0x8CACF4u);  // 006ACB3B mov eax, [0x008CACF4]
    Push(c, c.eax);  // 006ACB40 push eax
    c.ecx = c.esp + 0x6Cu;  // 006ACB41 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 006ACB45 push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 006ACB46 mov [esp+0x6C], edx
    c.edx = c.esp + 0x64u;  // 006ACB4A lea edx, [esp+0x64]
    Push(c, c.edx);  // 006ACB4E push edx
    Push(c, 0xEAB0C550u);  // 006ACB4F push 0xEAB0C550
    Push(c, c.ebp);  // 006ACB54 push ebp
    CallAt(c, R32(0x9224C0u), 0x006ACB5B);  // 006ACB55 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006ACB5B add esp, 0x24
    Push(c, 0x815B50u);  // 006ACB5E push 0x815B50
    c.ecx = c.esp + 0x20u;  // 006ACB63 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006ACB6C);  // 006ACB67 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 006ACB6C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006ACB70 push eax
    Push(c, c.ebx);  // 006ACB71 push ebx
    W32(c.esp + 0x8Cu, 0x13u);  // 006ACB72 mov dword ptr [esp+0x8C], 0x13
    CallAt(c, R32(0x9225F0u), 0x006ACB83);  // 006ACB7D call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006ACB83 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006ACB86 lea ecx, [esp+0x1C]
    W32(c.esp + 0x84u, c.esi);  // 006ACB8A mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006ACB96);  // 006ACB91 call 0x0011D640
    c.ecx = c.esp + 0x70u;  // 006ACB96 lea ecx, [esp+0x70]
    Push(c, c.ebx);  // 006ACB9A push ebx
    Push(c, c.ecx);  // 006ACB9B push ecx
    CallAt(c, R32(0x922BA0u), 0x006ACBA2);  // 006ACB9C call [0x00922BA0]
    c.edx = R32(c.eax);  // 006ACBA2 mov edx, [eax]
    W32(c.esp + 0x60u, c.edx);  // 006ACBA4 mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x4u);  // 006ACBA8 mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 006ACBAB mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x8u);  // 006ACBAF mov edx, [eax+0x08]
    c.eax = c.esp + 0x6Cu;  // 006ACBB2 lea eax, [esp+0x6C]
    Push(c, c.ebx);  // 006ACBB6 push ebx
    Push(c, c.eax);  // 006ACBB7 push eax
    W32(c.esp + 0x70u, c.edx);  // 006ACBB8 mov [esp+0x70], edx
    CallAt(c, R32(0x922B20u), 0x006ACBC2);  // 006ACBBC call [0x00922B20]
    c.ecx = R32(c.eax);  // 006ACBC2 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 006ACBC4 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006ACBC8 mov edx, [eax+0x04]
    c.ecx = R32(0x8CAD00u);  // 006ACBCB mov ecx, [0x008CAD00]
    W32(c.esp + 0x60u, c.edx);  // 006ACBD1 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 006ACBD5 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006ACBD8 push ecx
    c.edx = c.esp + 0x6Cu;  // 006ACBD9 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 006ACBDD push edx
    W32(c.esp + 0x6Cu, c.eax);  // 006ACBDE mov [esp+0x6C], eax
    c.eax = c.esp + 0x64u;  // 006ACBE2 lea eax, [esp+0x64]
    Push(c, c.eax);  // 006ACBE6 push eax
    Push(c, 0xE8B0C550u);  // 006ACBE7 push 0xE8B0C550
    Push(c, c.ebx);  // 006ACBEC push ebx
    CallAt(c, R32(0x9224C0u), 0x006ACBF3);  // 006ACBED call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006ACBF3 add esp, 0x24
    Push(c, 0x815B50u);  // 006ACBF6 push 0x815B50
    c.ecx = c.esp + 0x20u;  // 006ACBFB lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006ACC04);  // 006ACBFF call 0x0011EB50
    c.edi = R32(c.esp + 0x28u);  // 006ACC04 mov edi, [esp+0x28]
    c.ecx = c.esp + 0x1Cu;  // 006ACC08 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006ACC0C push ecx
    Push(c, c.edi);  // 006ACC0D push edi
    W32(c.esp + 0x8Cu, 0x14u);  // 006ACC0E mov dword ptr [esp+0x8C], 0x14
    CallAt(c, R32(0x9225F0u), 0x006ACC1F);  // 006ACC19 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006ACC1F add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006ACC22 lea ecx, [esp+0x1C]
    W32(c.esp + 0x84u, c.esi);  // 006ACC26 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006ACC32);  // 006ACC2D call 0x0011D640
    c.edx = c.esp + 0x70u;  // 006ACC32 lea edx, [esp+0x70]
    Push(c, c.edi);  // 006ACC36 push edi
    Push(c, c.edx);  // 006ACC37 push edx
    CallAt(c, R32(0x922BA0u), 0x006ACC3E);  // 006ACC38 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006ACC3E mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 006ACC40 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 006ACC44 mov edx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 006ACC47 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 006ACC4B mov eax, [eax+0x08]
    c.ecx = c.esp + 0x6Cu;  // 006ACC4E lea ecx, [esp+0x6C]
    Push(c, c.edi);  // 006ACC52 push edi
    Push(c, c.ecx);  // 006ACC53 push ecx
    W32(c.esp + 0x70u, c.eax);  // 006ACC54 mov [esp+0x70], eax
    CallAt(c, R32(0x922B20u), 0x006ACC5E);  // 006ACC58 call [0x00922B20]
    c.edx = R32(c.eax);  // 006ACC5E mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 006ACC60 mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006ACC64 mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 006ACC67 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 006ACC6B mov edx, [eax+0x08]
    c.eax = R32(0x8CAD0Cu);  // 006ACC6E mov eax, [0x008CAD0C]
    Push(c, c.eax);  // 006ACC73 push eax
    c.ecx = c.esp + 0x6Cu;  // 006ACC74 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 006ACC78 push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 006ACC79 mov [esp+0x6C], edx
    c.edx = c.esp + 0x64u;  // 006ACC7D lea edx, [esp+0x64]
    Push(c, c.edx);  // 006ACC81 push edx
    Push(c, 0xE6B0C550u);  // 006ACC82 push 0xE6B0C550
    Push(c, c.edi);  // 006ACC87 push edi
    CallAt(c, R32(0x9224C0u), 0x006ACC8E);  // 006ACC88 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006ACC8E add esp, 0x24
    Push(c, 0x815B50u);  // 006ACC91 push 0x815B50
    c.ecx = c.esp + 0x20u;  // 006ACC96 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006ACC9F);  // 006ACC9A call 0x0011EB50
    c.edi = R32(c.esp + 0x2Cu);  // 006ACC9F mov edi, [esp+0x2C]
    c.eax = c.esp + 0x1Cu;  // 006ACCA3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006ACCA7 push eax
    Push(c, c.edi);  // 006ACCA8 push edi
    W32(c.esp + 0x8Cu, 0x15u);  // 006ACCA9 mov dword ptr [esp+0x8C], 0x15
    CallAt(c, R32(0x9225F0u), 0x006ACCBA);  // 006ACCB4 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006ACCBA add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006ACCBD lea ecx, [esp+0x1C]
    W32(c.esp + 0x84u, c.esi);  // 006ACCC1 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006ACCCD);  // 006ACCC8 call 0x0011D640
    c.ecx = c.esp + 0x70u;  // 006ACCCD lea ecx, [esp+0x70]
    Push(c, c.edi);  // 006ACCD1 push edi
    Push(c, c.ecx);  // 006ACCD2 push ecx
    CallAt(c, R32(0x922BA0u), 0x006ACCD9);  // 006ACCD3 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006ACCD9 mov edx, [eax]
    W32(c.esp + 0x60u, c.edx);  // 006ACCDB mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x4u);  // 006ACCDF mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 006ACCE2 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x8u);  // 006ACCE6 mov edx, [eax+0x08]
    c.eax = c.esp + 0x6Cu;  // 006ACCE9 lea eax, [esp+0x6C]
    Push(c, c.edi);  // 006ACCED push edi
    Push(c, c.eax);  // 006ACCEE push eax
    W32(c.esp + 0x70u, c.edx);  // 006ACCEF mov [esp+0x70], edx
    CallAt(c, R32(0x922B20u), 0x006ACCF9);  // 006ACCF3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006ACCF9 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 006ACCFB mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006ACCFF mov edx, [eax+0x04]
    c.ecx = R32(0x8CAD18u);  // 006ACD02 mov ecx, [0x008CAD18]
    W32(c.esp + 0x60u, c.edx);  // 006ACD08 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 006ACD0C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006ACD0F push ecx
    c.edx = c.esp + 0x6Cu;  // 006ACD10 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 006ACD14 push edx
    W32(c.esp + 0x6Cu, c.eax);  // 006ACD15 mov [esp+0x6C], eax
    c.eax = c.esp + 0x64u;  // 006ACD19 lea eax, [esp+0x64]
    Push(c, c.eax);  // 006ACD1D push eax
    Push(c, 0xE2B0C550u);  // 006ACD1E push 0xE2B0C550
    Push(c, c.edi);  // 006ACD23 push edi
    CallAt(c, R32(0x9224C0u), 0x006ACD2A);  // 006ACD24 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006ACD2A add esp, 0x24
    Push(c, 0x815B50u);  // 006ACD2D push 0x815B50
    c.ecx = c.esp + 0x20u;  // 006ACD32 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006ACD3B);  // 006ACD36 call 0x0011EB50
    c.edi = R32(c.esp + 0x30u);  // 006ACD3B mov edi, [esp+0x30]
    c.ecx = c.esp + 0x1Cu;  // 006ACD3F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006ACD43 push ecx
    Push(c, c.edi);  // 006ACD44 push edi
    W32(c.esp + 0x8Cu, 0x16u);  // 006ACD45 mov dword ptr [esp+0x8C], 0x16
    CallAt(c, R32(0x9225F0u), 0x006ACD56);  // 006ACD50 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006ACD56 add esp, 0x08
    W32(c.esp + 0x84u, c.esi);  // 006ACD59 mov [esp+0x84], esi
    c.ecx = c.esp + 0x1Cu;  // 006ACD60 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x006ACD69);  // 006ACD64 call 0x0011D640
    c.edx = c.esp + 0x70u;  // 006ACD69 lea edx, [esp+0x70]
    Push(c, c.edi);  // 006ACD6D push edi
    Push(c, c.edx);  // 006ACD6E push edx
    CallAt(c, R32(0x922BA0u), 0x006ACD75);  // 006ACD6F call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006ACD75 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 006ACD77 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 006ACD7B mov edx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 006ACD7E mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 006ACD82 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x6Cu;  // 006ACD85 lea ecx, [esp+0x6C]
    Push(c, c.edi);  // 006ACD89 push edi
    Push(c, c.ecx);  // 006ACD8A push ecx
    W32(c.esp + 0x70u, c.eax);  // 006ACD8B mov [esp+0x70], eax
    CallAt(c, R32(0x922B20u), 0x006ACD95);  // 006ACD8F call [0x00922B20]
    c.edx = R32(c.eax);  // 006ACD95 mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 006ACD97 mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006ACD9B mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 006ACD9E mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 006ACDA2 mov edx, [eax+0x08]
    c.eax = R32(0x8CAD24u);  // 006ACDA5 mov eax, [0x008CAD24]
    Push(c, c.eax);  // 006ACDAA push eax
    c.ecx = c.esp + 0x6Cu;  // 006ACDAB lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 006ACDAF push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 006ACDB0 mov [esp+0x6C], edx
    c.edx = c.esp + 0x64u;  // 006ACDB4 lea edx, [esp+0x64]
    Push(c, c.edx);  // 006ACDB8 push edx
    Push(c, 0xE0B0C550u);  // 006ACDB9 push 0xE0B0C550
    Push(c, c.edi);  // 006ACDBE push edi
    CallAt(c, R32(0x9224C0u), 0x006ACDC5);  // 006ACDBF call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006ACDC5 add esp, 0x24
    Push(c, 0x815B50u);  // 006ACDC8 push 0x815B50
    c.ecx = c.esp + 0x20u;  // 006ACDCD lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006ACDD6);  // 006ACDD1 call 0x0011EB50
    c.edi = R32(c.esp + 0x34u);  // 006ACDD6 mov edi, [esp+0x34]
    c.eax = c.esp + 0x1Cu;  // 006ACDDA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006ACDDE push eax
    Push(c, c.edi);  // 006ACDDF push edi
    W32(c.esp + 0x8Cu, 0x17u);  // 006ACDE0 mov dword ptr [esp+0x8C], 0x17
    CallAt(c, R32(0x9225F0u), 0x006ACDF1);  // 006ACDEB call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006ACDF1 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006ACDF4 lea ecx, [esp+0x1C]
    W32(c.esp + 0x84u, c.esi);  // 006ACDF8 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006ACE04);  // 006ACDFF call 0x0011D640
    c.ecx = c.esp + 0x70u;  // 006ACE04 lea ecx, [esp+0x70]
    Push(c, c.edi);  // 006ACE08 push edi
    Push(c, c.ecx);  // 006ACE09 push ecx
    CallAt(c, R32(0x922BA0u), 0x006ACE10);  // 006ACE0A call [0x00922BA0]
    c.edx = R32(c.eax);  // 006ACE10 mov edx, [eax]
    W32(c.esp + 0x60u, c.edx);  // 006ACE12 mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x4u);  // 006ACE16 mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 006ACE19 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x8u);  // 006ACE1D mov edx, [eax+0x08]
    c.eax = c.esp + 0x6Cu;  // 006ACE20 lea eax, [esp+0x6C]
    Push(c, c.edi);  // 006ACE24 push edi
    Push(c, c.eax);  // 006ACE25 push eax
    W32(c.esp + 0x70u, c.edx);  // 006ACE26 mov [esp+0x70], edx
    CallAt(c, R32(0x922B20u), 0x006ACE30);  // 006ACE2A call [0x00922B20]
    c.ecx = R32(c.eax);  // 006ACE30 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 006ACE32 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006ACE36 mov edx, [eax+0x04]
    c.ecx = R32(0x8CAD30u);  // 006ACE39 mov ecx, [0x008CAD30]
    W32(c.esp + 0x60u, c.edx);  // 006ACE3F mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 006ACE43 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006ACE46 push ecx
    c.edx = c.esp + 0x6Cu;  // 006ACE47 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 006ACE4B push edx
    W32(c.esp + 0x6Cu, c.eax);  // 006ACE4C mov [esp+0x6C], eax
    c.eax = c.esp + 0x64u;  // 006ACE50 lea eax, [esp+0x64]
    Push(c, c.eax);  // 006ACE54 push eax
    Push(c, 0xFEB0C550u);  // 006ACE55 push 0xFEB0C550
    Push(c, c.edi);  // 006ACE5A push edi
    CallAt(c, R32(0x9224C0u), 0x006ACE61);  // 006ACE5B call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006ACE61 add esp, 0x24
    Push(c, 0x815B50u);  // 006ACE64 push 0x815B50
    c.ecx = c.esp + 0x20u;  // 006ACE69 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006ACE72);  // 006ACE6D call 0x0011EB50
    W32(c.esp + 0x84u, 0x18u);  // 006ACE72 mov dword ptr [esp+0x84], 0x18
    c.edi = R32(c.esp + 0x38u);  // 006ACE7D mov edi, [esp+0x38]
    c.ecx = c.esp + 0x1Cu;  // 006ACE81 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006ACE85 push ecx
    Push(c, c.edi);  // 006ACE86 push edi
    CallAt(c, R32(0x9225F0u), 0x006ACE8D);  // 006ACE87 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006ACE8D add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006ACE90 lea ecx, [esp+0x1C]
    W32(c.esp + 0x84u, c.esi);  // 006ACE94 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006ACEA0);  // 006ACE9B call 0x0011D640
    c.edx = c.esp + 0x70u;  // 006ACEA0 lea edx, [esp+0x70]
    Push(c, c.edi);  // 006ACEA4 push edi
    Push(c, c.edx);  // 006ACEA5 push edx
    CallAt(c, R32(0x922BA0u), 0x006ACEAC);  // 006ACEA6 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006ACEAC mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 006ACEAE mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 006ACEB2 mov edx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 006ACEB5 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 006ACEB9 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x6Cu;  // 006ACEBC lea ecx, [esp+0x6C]
    Push(c, c.edi);  // 006ACEC0 push edi
    Push(c, c.ecx);  // 006ACEC1 push ecx
    W32(c.esp + 0x70u, c.eax);  // 006ACEC2 mov [esp+0x70], eax
    CallAt(c, R32(0x922B20u), 0x006ACECC);  // 006ACEC6 call [0x00922B20]
    c.edx = R32(c.eax);  // 006ACECC mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 006ACECE mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006ACED2 mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 006ACED5 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 006ACED9 mov edx, [eax+0x08]
    c.eax = R32(0x8CAD3Cu);  // 006ACEDC mov eax, [0x008CAD3C]
    Push(c, c.eax);  // 006ACEE1 push eax
    c.ecx = c.esp + 0x6Cu;  // 006ACEE2 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 006ACEE6 push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 006ACEE7 mov [esp+0x6C], edx
    c.edx = c.esp + 0x64u;  // 006ACEEB lea edx, [esp+0x64]
    Push(c, c.edx);  // 006ACEEF push edx
    Push(c, 0xFCB0C550u);  // 006ACEF0 push 0xFCB0C550
    Push(c, c.edi);  // 006ACEF5 push edi
    CallAt(c, R32(0x9224C0u), 0x006ACEFC);  // 006ACEF6 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006ACEFC add esp, 0x24
    Push(c, 0x815B50u);  // 006ACEFF push 0x815B50
    c.ecx = c.esp + 0x20u;  // 006ACF04 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006ACF0D);  // 006ACF08 call 0x0011EB50
    c.edi = R32(c.esp + 0x3Cu);  // 006ACF0D mov edi, [esp+0x3C]
    c.eax = c.esp + 0x1Cu;  // 006ACF11 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006ACF15 push eax
    Push(c, c.edi);  // 006ACF16 push edi
    W32(c.esp + 0x8Cu, 0x19u);  // 006ACF17 mov dword ptr [esp+0x8C], 0x19
    CallAt(c, R32(0x9225F0u), 0x006ACF28);  // 006ACF22 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006ACF28 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006ACF2B lea ecx, [esp+0x1C]
    W32(c.esp + 0x84u, c.esi);  // 006ACF2F mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006ACF3B);  // 006ACF36 call 0x0011D640
    c.ecx = c.esp + 0x70u;  // 006ACF3B lea ecx, [esp+0x70]
    Push(c, c.edi);  // 006ACF3F push edi
    Push(c, c.ecx);  // 006ACF40 push ecx
    CallAt(c, R32(0x922BA0u), 0x006ACF47);  // 006ACF41 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006ACF47 mov edx, [eax]
    W32(c.esp + 0x60u, c.edx);  // 006ACF49 mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x4u);  // 006ACF4D mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 006ACF50 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x8u);  // 006ACF54 mov edx, [eax+0x08]
    c.eax = c.esp + 0x6Cu;  // 006ACF57 lea eax, [esp+0x6C]
    Push(c, c.edi);  // 006ACF5B push edi
    Push(c, c.eax);  // 006ACF5C push eax
    W32(c.esp + 0x70u, c.edx);  // 006ACF5D mov [esp+0x70], edx
    CallAt(c, R32(0x922B20u), 0x006ACF67);  // 006ACF61 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006ACF67 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 006ACF69 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006ACF6D mov edx, [eax+0x04]
    c.ecx = R32(0x8CACE8u);  // 006ACF70 mov ecx, [0x008CACE8]
    W32(c.esp + 0x60u, c.edx);  // 006ACF76 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 006ACF7A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006ACF7D push ecx
    c.edx = c.esp + 0x6Cu;  // 006ACF7E lea edx, [esp+0x6C]
    Push(c, c.edx);  // 006ACF82 push edx
    W32(c.esp + 0x6Cu, c.eax);  // 006ACF83 mov [esp+0x6C], eax
    c.eax = c.esp + 0x64u;  // 006ACF87 lea eax, [esp+0x64]
    Push(c, c.eax);  // 006ACF8B push eax
    Push(c, 0x4BAD2F18u);  // 006ACF8C push 0x4BAD2F18
    Push(c, c.edi);  // 006ACF91 push edi
    CallAt(c, R32(0x9224C0u), 0x006ACF98);  // 006ACF92 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006ACF98 add esp, 0x24
    Push(c, 0x8179A0u);  // 006ACF9B push 0x8179A0
    c.ecx = c.esp + 0x20u;  // 006ACFA0 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006ACFA9);  // 006ACFA4 call 0x0011EB50
    c.ebp = 0u;  // 006ACFA9 xor ebp, ebp
    Push(c, c.ebp);  // 006ACFAB push ebp
    Push(c, c.ebp);  // 006ACFAC push ebp
    Push(c, c.ebp);  // 006ACFAD push ebp
    c.ecx = c.esp + 0x28u;  // 006ACFAE lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 006ACFB2 push 0xD786B4C
    Push(c, c.ecx);  // 006ACFB7 push ecx
    W32(c.esp + 0x98u, 0x1Au);  // 006ACFB8 mov dword ptr [esp+0x98], 0x1A
    CallAt(c, R32(0x9221C4u), 0x006ACFC9);  // 006ACFC3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006ACFC9 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006ACFCC lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 006ACFD0 mov edi, eax
    W32(c.esp + 0x84u, c.esi);  // 006ACFD2 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x006ACFDE);  // 006ACFD9 call 0x0011D640
    Push(c, c.edi);  // 006ACFDE push edi
    CallAt(c, R32(0x922568u), 0x006ACFE5);  // 006ACFDF call [0x00922568]
    Push(c, c.edi);  // 006ACFE5 push edi
    CallAt(c, R32(0x9227C0u), 0x006ACFEC);  // 006ACFE6 call [0x009227C0]
    c.esp = c.esp + 0x8u;  // 006ACFEC add esp, 0x08
    W32(c.esp + 0x40u, c.ebp);  // 006ACFEF mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 006ACFF3 mov [esp+0x44], ebp
    W32(c.esp + 0x48u, c.ebp);  // 006ACFF7 mov [esp+0x48], ebp
    Push(c, 0x817990u);  // 006ACFFB push 0x817990
    c.ecx = c.esp + 0x20u;  // 006AD000 lea ecx, [esp+0x20]
    W32(c.esp + 0x88u, 0x1Bu);  // 006AD004 mov dword ptr [esp+0x88], 0x1B
    CallAt(c, 0x0011EB50, 0x006AD014);  // 006AD00F call 0x0011EB50
    Push(c, c.ebp);  // 006AD014 push ebp
    c.edx = c.esp + 0x44u;  // 006AD015 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006AD019 push edx
    c.eax = 0xD786B4Cu;  // 006AD01A mov eax, 0xD786B4C
    Push(c, c.eax);  // 006AD01F push eax
    c.eax = c.esp + 0x28u;  // 006AD020 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006AD024 push eax
    W8(c.esp + 0x94u, uint8_t(0x1Cu));  // 006AD025 mov byte ptr [esp+0x94], 0x1C
    CallAt(c, 0x0011F5D0, 0x006AD032);  // 006AD02D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006AD032 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 006AD035 lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x1Bu));  // 006AD039 mov byte ptr [esp+0x84], 0x1B
    CallAt(c, 0x0011D640, 0x006AD046);  // 006AD041 call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 006AD046 mov ecx, [esp+0x48]
    c.eax = 0u;  // 006AD04A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006AD04E setnle al
    if (c.eax == c.ebp) goto loc_006AD0DA;  // 006AD053 jz 0x006AD0DA
    c.ebx = 0u;  // 006AD059 xor ebx, ebx
    c.edi = 0x1u;  // 006AD05B mov edi, 0x01
loc_006AD060:
    c.eax = c.edi - 0x1u;  // 006AD060 lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 006AD065 jnb 0x006AD070
        c.ecx = R32(c.esp + 0x40u);  // 006AD067 mov ecx, [esp+0x40]
        c.eax = c.ecx + c.ebx * 1;  // 006AD06B lea eax, [ecx+ebx*1]
        goto loc_006AD084;  // 006AD06E jmp 0x006AD084
    }
    c.edx = c.edi + 0x3u;  // 006AD070 lea edx, [edi+0x03]
    Push(c, c.edx);  // 006AD073 push edx
    Push(c, c.edi);  // 006AD074 push edi
    c.ecx = c.esp + 0x48u;  // 006AD075 lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x006AD07E);  // 006AD079 call 0x00015A90
    c.eax = R32(c.esp + 0x40u);  // 006AD07E mov eax, [esp+0x40]
    c.eax = c.eax + c.ebx;  // 006AD082 add eax, ebx
loc_006AD084:
    c.eax = R32(c.eax);  // 006AD084 mov eax, [eax]
    Push(c, c.eax);  // 006AD086 push eax
    CallAt(c, R32(0x922568u), 0x006AD08D);  // 006AD087 call [0x00922568]
    c.ecx = R32(c.esp + 0x4Cu);  // 006AD08D mov ecx, [esp+0x4C]
    c.eax = c.edi - 0x1u;  // 006AD091 lea eax, [edi-0x01]
    c.esp = c.esp + 0x4u;  // 006AD094 add esp, 0x04
    if (c.eax < c.ecx) {  // 006AD099 jnb 0x006AD0A4
        c.ecx = R32(c.esp + 0x40u);  // 006AD09B mov ecx, [esp+0x40]
        c.eax = c.ecx + c.ebx * 1;  // 006AD09F lea eax, [ecx+ebx*1]
        goto loc_006AD0B8;  // 006AD0A2 jmp 0x006AD0B8
    }
    c.edx = c.edi + 0x3u;  // 006AD0A4 lea edx, [edi+0x03]
    Push(c, c.edx);  // 006AD0A7 push edx
    Push(c, c.edi);  // 006AD0A8 push edi
    c.ecx = c.esp + 0x48u;  // 006AD0A9 lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x006AD0B2);  // 006AD0AD call 0x00015A90
    c.eax = R32(c.esp + 0x40u);  // 006AD0B2 mov eax, [esp+0x40]
    c.eax = c.eax + c.ebx;  // 006AD0B6 add eax, ebx
loc_006AD0B8:
    c.eax = R32(c.eax);  // 006AD0B8 mov eax, [eax]
    Push(c, c.eax);  // 006AD0BA push eax
    CallAt(c, R32(0x9227C0u), 0x006AD0C1);  // 006AD0BB call [0x009227C0]
    c.ecx = R32(c.esp + 0x4Cu);  // 006AD0C1 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x4u;  // 006AD0C5 add esp, 0x04
    c.edi = c.edi + 1u;  // 006AD0C8 inc edi
    c.eax = 0u;  // 006AD0C9 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 006AD0CB add ebx, 0x04
    c.edx = c.edi - 0x1u;  // 006AD0CE lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006AD0D3 setl al
    if (c.eax != c.ebp) goto loc_006AD060;  // 006AD0D8 jnz 0x006AD060
loc_006AD0DA:
    Push(c, 0x815A78u);  // 006AD0DA push 0x815A78
    c.ecx = c.esp + 0x24u;  // 006AD0DF lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006AD0E8);  // 006AD0E3 call 0x0011EB50
    Push(c, c.ebp);  // 006AD0E8 push ebp
    Push(c, c.ebp);  // 006AD0E9 push ebp
    Push(c, c.ebp);  // 006AD0EA push ebp
    c.eax = c.esp + 0x2Cu;  // 006AD0EB lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 006AD0EF push 0xD786B4C
    Push(c, c.eax);  // 006AD0F4 push eax
    W8(c.esp + 0x98u, uint8_t(0x1Du));  // 006AD0F5 mov byte ptr [esp+0x98], 0x1D
    CallAt(c, R32(0x9221C4u), 0x006AD103);  // 006AD0FD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AD103 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 006AD106 lea ecx, [esp+0x20]
    c.edi = c.eax;  // 006AD10A mov edi, eax
    W8(c.esp + 0x84u, uint8_t(0x1Bu));  // 006AD10C mov byte ptr [esp+0x84], 0x1B
    CallAt(c, 0x0011D640, 0x006AD119);  // 006AD114 call 0x0011D640
    Push(c, c.edi);  // 006AD119 push edi
    CallAt(c, R32(0x922564u), 0x006AD120);  // 006AD11A call [0x00922564]
    Push(c, c.edi);  // 006AD120 push edi
    CallAt(c, R32(0x9227BCu), 0x006AD127);  // 006AD121 call [0x009227BC]
    c.eax = R32(c.esp + 0x48u);  // 006AD127 mov eax, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 006AD12B add esp, 0x08
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x84u, c.esi);  // 006AD130 mov [esp+0x84], esi
    if (ua != ub) {  // 006AD137 jz 0x006AD142
        Push(c, c.eax);  // 006AD139 push eax
        CallAt(c, 0x002F5E10, 0x006AD13F);  // 006AD13A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AD13F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x7Cu);  // 006AD142 mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 006AD146 pop edi
    c.esi = Pop(c);  // 006AD147 pop esi
    c.ebp = Pop(c);  // 006AD148 pop ebp
    W32(c.fs_base, c.ecx);  // 006AD149 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006AD150 pop ebx
    c.esp = c.esp + 0x78u;  // 006AD151 add esp, 0x78
    return Ret(c);  // 006AD154 ret
}

// BroLvl_omaha_beach_WaitNotifyLoop_6B1660 (006B1660): a piece of FUN_006b0ea0 (+0x7C0); the texts barricade_explode, mortar_beach, barricade_blow_fx1, door_blow, barricade_blow_fx, barricade_bombs, barricade_mg1, targetname, chain_end_barricade, bunker_skip, Takethatyalousy..., BAN_BLO_Takethatyalousy, Keep moving, Brooklyn!, BAN_HAW_BLO_Keepmoving, end_barricade, trigger, entering_bunkers, objective_complete_5, collapse_barricade, barricade_wave1, barricade_wave2, radio_bunker_guys, kill_radio, barricade_radio, radio_dish, jcauto9629; calls ScrWait_NotifyName, ScriptString_FromText, Scr_StartThread_ent_str_f_f_OMAHEACH, ScriptString_Release, BroScr_Exploder, Scr_GetArgStrings, DynArray_Resize, ScrCall_SendGameMessageBoldCStr_GELA, Scr_WaitTill, ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_HashName, BroLvl_omaha_beach_SpawnGroup, Scr_Free; the script interface's 0x9221C4, 0x9221DC, 0x922B20, 0x922428, 0x922444, 0x922540, 0x922928, 0x92216C, 0x9221CC, 0x922618, 0x9222C4, 0x922AB8, 0x9222CC, 0x9222D4, 0x92220C, 0x9221A4; a loop; an SEH frame
void BroLvl_omaha_beach_WaitNotifyLoop_6B1660(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006B1660 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006B1666 push 0xFFFFFFFF
    Push(c, 0x35DAC7u);  // 006B1668 push 0x35DAC7
    Push(c, c.eax);  // 006B166D push eax
    c.eax = R32(0x921F94u);  // 006B166E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006B1673 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 006B167A sub esp, 0x3C
    Push(c, c.ebx);  // 006B167D push ebx
    Push(c, c.esi);  // 006B167E push esi
    Push(c, c.edi);  // 006B167F push edi
    c.edi = 0u;  // 006B1680 xor edi, edi
    if (c.eax != c.edi) {  // 006B1684 jz 0x006B168B
        c.ecx = c.eax + 0x4u;  // 006B1686 lea ecx, [eax+0x04]
        goto loc_006B168D;  // 006B1689 jmp 0x006B168D
    }
    c.ecx = 0u;  // 006B168B xor ecx, ecx
loc_006B168D:
    Push(c, 0x815DA0u);  // 006B168D push 0x815DA0
    Push(c, c.ecx);  // 006B1692 push ecx
    W32(c.esp + 0x20u, c.esp);  // 006B1693 mov [esp+0x20], esp
    c.ecx = R32(c.ecx);  // 006B1697 mov ecx, [ecx]
    c.eax = c.esp;  // 006B1699 mov eax, esp
    W32(c.eax, c.ecx);  // 006B169B mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006B16A2);  // 006B169D call 0x0011E750
    c.eax = R32(0x921F94u);  // 006B16A2 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B16A7 add esp, 0x08
    if (c.eax != c.edi) {  // 006B16AC jz 0x006B16B3
        c.esi = c.eax + 0x4u;  // 006B16AE lea esi, [eax+0x04]
        goto loc_006B16B5;  // 006B16B1 jmp 0x006B16B5
    }
    c.esi = 0u;  // 006B16B3 xor esi, esi
loc_006B16B5:
    Push(c, 0x818068u);  // 006B16B5 push 0x818068
    c.ecx = c.esp + 0x14u;  // 006B16BA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B16C3);  // 006B16BE call 0x0011EB50
    c.edx = c.esp + 0xFu;  // 006B16C3 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 006B16C7 push edx
    c.edx = R32(c.esi);  // 006B16C8 mov edx, [esi]
    c.ecx = c.esp + 0x18u;  // 006B16CA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B16CE push ecx
    Push(c, c.eax);  // 006B16CF push eax
    Push(c, c.ecx);  // 006B16D0 push ecx
    c.eax = c.esp;  // 006B16D1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B16D3 mov [esp+0x2C], esp
    Push(c, 0x6A8FA0u);  // 006B16D7 push 0x6A8FA0
    Push(c, c.edi);  // 006B16DC push edi
    Push(c, c.edi);  // 006B16DD push edi
    Push(c, c.edi);  // 006B16DE push edi
    Push(c, c.edi);  // 006B16DF push edi
    W32(c.esp + 0x74u, c.edi);  // 006B16E0 mov [esp+0x74], edi
    W8(c.esp + 0x33u, uint8_t(0x0u));  // 006B16E4 mov byte ptr [esp+0x33], 0x00
    W32(c.esp + 0x38u, 0xD786B4Cu);  // 006B16E9 mov dword ptr [esp+0x38], 0xD786B4C
    W32(c.eax, c.edx);  // 006B16F1 mov [eax], edx
    CallAt(c, 0x006D0F70, 0x006B16F8);  // 006B16F3 call 0x006D0F70
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006B16F8 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x24u;  // 006B16FB add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 006B16FE lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebx);  // 006B1702 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x006B170B);  // 006B1706 call 0x0011D640
    Push(c, 0x818054u);  // 006B170B push 0x818054
    c.ecx = c.esp + 0x14u;  // 006B1710 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B1719);  // 006B1714 call 0x0011EB50
    Push(c, c.edi);  // 006B1719 push edi
    Push(c, c.edi);  // 006B171A push edi
    Push(c, c.edi);  // 006B171B push edi
    c.eax = c.esp + 0x1Cu;  // 006B171C lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B1720 push 0xD786B4C
    Push(c, c.eax);  // 006B1725 push eax
    W32(c.esp + 0x64u, 0x1u);  // 006B1726 mov dword ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221C4u), 0x006B1734);  // 006B172E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B1734 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B1737 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006B173B mov esi, eax
    W32(c.esp + 0x50u, c.ebx);  // 006B173D mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x006B1746);  // 006B1741 call 0x0011D640
    Push(c, 0x816FDCu);  // 006B1746 push 0x816FDC
    c.ecx = c.esp + 0x14u;  // 006B174B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B1754);  // 006B174F call 0x0011EB50
    Push(c, c.edi);  // 006B1754 push edi
    Push(c, c.edi);  // 006B1755 push edi
    Push(c, c.edi);  // 006B1756 push edi
    c.ecx = c.esp + 0x1Cu;  // 006B1757 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B175B push ecx
    Push(c, c.esi);  // 006B175C push esi
    W32(c.esp + 0x64u, 0x2u);  // 006B175D mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221DCu), 0x006B176B);  // 006B1765 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006B176B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B176E lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebx);  // 006B1772 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x006B177B);  // 006B1776 call 0x0011D640
    Push(c, 0x818040u);  // 006B177B push 0x818040
    c.ecx = c.esp + 0x14u;  // 006B1780 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B1789);  // 006B1784 call 0x0011EB50
    Push(c, c.edi);  // 006B1789 push edi
    Push(c, c.edi);  // 006B178A push edi
    Push(c, c.edi);  // 006B178B push edi
    c.edx = c.esp + 0x1Cu;  // 006B178C lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B1790 push 0xD786B4C
    Push(c, c.edx);  // 006B1795 push edx
    W32(c.esp + 0x64u, 0x3u);  // 006B1796 mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x006B17A4);  // 006B179E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B17A4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B17A7 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006B17AB mov esi, eax
    W32(c.esp + 0x50u, c.ebx);  // 006B17AD mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x006B17B6);  // 006B17B1 call 0x0011D640
    Push(c, 0x816FDCu);  // 006B17B6 push 0x816FDC
    c.ecx = c.esp + 0x14u;  // 006B17BB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B17C4);  // 006B17BF call 0x0011EB50
    Push(c, c.edi);  // 006B17C4 push edi
    Push(c, c.edi);  // 006B17C5 push edi
    Push(c, c.edi);  // 006B17C6 push edi
    c.eax = c.esp + 0x1Cu;  // 006B17C7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006B17CB push eax
    Push(c, c.esi);  // 006B17CC push esi
    W32(c.esp + 0x64u, 0x4u);  // 006B17CD mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221DCu), 0x006B17DB);  // 006B17D5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006B17DB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B17DE lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebx);  // 006B17E2 mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x006B17EB);  // 006B17E6 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 006B17EB lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 006B17EF push esi
    Push(c, c.ecx);  // 006B17F0 push ecx
    CallAt(c, R32(0x922B20u), 0x006B17F7);  // 006B17F1 call [0x00922B20]
    c.edx = R32(c.eax);  // 006B17F7 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 006B17F9 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 006B17FD mov ecx, [eax+0x04]
    Push(c, 0x42C80000u);  // 006B1800 push 0x42C80000
    W32(c.esp + 0x40u, c.ecx);  // 006B1805 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 006B1809 mov edx, [eax+0x08]
    Push(c, 0x43FA0000u);  // 006B180C push 0x43FA0000
    c.eax = c.esp + 0x40u;  // 006B1811 lea eax, [esp+0x40]
    Push(c, 0x43A00000u);  // 006B1815 push 0x43A00000
    Push(c, c.eax);  // 006B181A push eax
    W32(c.esp + 0x50u, c.edx);  // 006B181B mov [esp+0x50], edx
    CallAt(c, R32(0x922428u), 0x006B1825);  // 006B181F call [0x00922428]
    c.ecx = c.esp + 0x54u;  // 006B1825 lea ecx, [esp+0x54]
    Push(c, c.esi);  // 006B1829 push esi
    Push(c, c.ecx);  // 006B182A push ecx
    CallAt(c, R32(0x922B20u), 0x006B1831);  // 006B182B call [0x00922B20]
    c.edx = R32(c.eax);  // 006B1831 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 006B1833 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 006B1837 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 006B183A mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 006B183E mov edx, [eax+0x08]
    Push(c, 0x44834000u);  // 006B1841 push 0x44834000
    c.eax = c.esp + 0x54u;  // 006B1846 lea eax, [esp+0x54]
    Push(c, c.eax);  // 006B184A push eax
    Push(c, 0x40000000u);  // 006B184B push 0x40000000
    Push(c, 0x3E800000u);  // 006B1850 push 0x3E800000
    W32(c.esp + 0x68u, c.edx);  // 006B1855 mov [esp+0x68], edx
    CallAt(c, R32(0x922444u), 0x006B185F);  // 006B1859 call [0x00922444]
    c.eax = R32(0x921F94u);  // 006B185F mov eax, [0x00921F94]
    c.esp = c.esp + 0x30u;  // 006B1864 add esp, 0x30
    if (c.eax != c.edi) {  // 006B1869 jz 0x006B1870
        c.ecx = c.eax + 0x4u;  // 006B186B lea ecx, [eax+0x04]
        goto loc_006B1872;  // 006B186E jmp 0x006B1872
    }
    c.ecx = 0u;  // 006B1870 xor ecx, ecx
loc_006B1872:
    Push(c, c.ecx);  // 006B1872 push ecx
    c.eax = c.esp;  // 006B1873 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006B1875 mov [esp+0x20], esp
    Push(c, c.ecx);  // 006B1879 push ecx
    W32(c.eax, 0x64u);  // 006B187A mov dword ptr [eax], 0x64
    c.ecx = R32(c.ecx);  // 006B1880 mov ecx, [ecx]
    c.eax = c.esp;  // 006B1882 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006B1884 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 006B1888 mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x006B188F);  // 006B188A call 0x001A9BF0
    c.esp = c.esp + 0x8u;  // 006B188F add esp, 0x08
    W32(c.esp + 0x24u, c.edi);  // 006B1892 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 006B1896 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 006B189A mov [esp+0x2C], edi
    c.ebx = 0x5u;  // 006B189E mov ebx, 0x05
    Push(c, 0x818030u);  // 006B18A3 push 0x818030
    c.ecx = c.esp + 0x14u;  // 006B18A8 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 006B18AC mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x006B18B5);  // 006B18B0 call 0x0011EB50
    Push(c, c.edi);  // 006B18B5 push edi
    c.edx = c.esp + 0x28u;  // 006B18B6 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006B18BA push edx
    c.eax = 0x2D36ED4Eu;  // 006B18BB mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006B18C0 push eax
    c.eax = c.esp + 0x1Cu;  // 006B18C1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006B18C5 push eax
    W8(c.esp + 0x60u, uint8_t(0x6u));  // 006B18C6 mov byte ptr [esp+0x60], 0x06
    CallAt(c, 0x0011F5D0, 0x006B18D0);  // 006B18CB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B18D0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006B18D3 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006B18D7 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006B18E0);  // 006B18DB call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 006B18E0 mov eax, [esp+0x2C]
    c.ecx = 0u;  // 006B18E4 xor ecx, ecx
    c.esi = 0u;  // 006B18E6 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 006B18EA setnle cl
    if (c.ecx == c.edi) goto loc_006B1932;  // 006B18EF jz 0x006B1932
loc_006B18F1:
    if (c.esi < c.eax) {  // 006B18F3 jnb 0x006B18FE
        c.ecx = R32(c.esp + 0x24u);  // 006B18F5 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.esi * 4;  // 006B18F9 lea eax, [ecx+esi*4]
        goto loc_006B1916;  // 006B18FC jmp 0x006B1916
    }
    c.eax = c.esi + 0x1u;  // 006B18FE lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 006B1901 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006B1904 push edx
    Push(c, c.eax);  // 006B1905 push eax
    c.ecx = c.esp + 0x2Cu;  // 006B1906 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006B190F);  // 006B190A call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 006B190F mov eax, [esp+0x24]
    c.eax = c.eax + c.esi * 4;  // 006B1913 lea eax, [eax+esi*4]
loc_006B1916:
    c.eax = R32(c.eax);  // 006B1916 mov eax, [eax]
    Push(c, c.eax);  // 006B1918 push eax
    CallAt(c, R32(0x922540u), 0x006B191F);  // 006B1919 call [0x00922540]
    c.eax = R32(c.esp + 0x30u);  // 006B191F mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 006B1923 add esp, 0x04
    c.esi = c.esi + 1u;  // 006B1926 inc esi
    c.ecx = 0u;  // 006B1927 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006B192B setl cl
    if (c.ecx != c.edi) goto loc_006B18F1;  // 006B1930 jnz 0x006B18F1
loc_006B1932:
    Push(c, 0x818020u);  // 006B1932 push 0x818020
    c.ecx = c.esp + 0x14u;  // 006B1937 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B1940);  // 006B193B call 0x0011EB50
    Push(c, c.edi);  // 006B1940 push edi
    Push(c, c.edi);  // 006B1941 push edi
    Push(c, c.edi);  // 006B1942 push edi
    c.ecx = c.esp + 0x1Cu;  // 006B1943 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B1947 push 0xD786B4C
    Push(c, c.ecx);  // 006B194C push ecx
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 006B194D mov byte ptr [esp+0x64], 0x07
    CallAt(c, R32(0x9221C4u), 0x006B1958);  // 006B1952 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B1958 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B195B lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006B195F mov esi, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006B1961 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006B196A);  // 006B1965 call 0x0011D640
    Push(c, c.esi);  // 006B196A push esi
    CallAt(c, R32(0x922540u), 0x006B1971);  // 006B196B call [0x00922540]
    c.eax = R32(0x921F94u);  // 006B1971 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006B1976 add esp, 0x04
    if (c.eax != c.edi) {  // 006B197B jz 0x006B1982
        c.eax = c.eax + 0x4u;  // 006B197D add eax, 0x04
        goto loc_006B1984;  // 006B1980 jmp 0x006B1984
    }
    c.eax = 0u;  // 006B1982 xor eax, eax
loc_006B1984:
    c.esi = R32(c.eax);  // 006B1984 mov esi, [eax]
    Push(c, 0xCu);  // 006B1986 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B198E);  // 006B1988 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B198E add esp, 0x04
    if (c.eax != c.edi) {  // 006B1993 jz 0x006B19A7
        W32(c.eax, 0x7F5BA0u);  // 006B1995 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A2870u);  // 006B199B mov dword ptr [eax+0x04], 0x6A2870
        W32(c.eax + 0x8u, c.esi);  // 006B19A2 mov [eax+0x08], esi
        goto loc_006B19A9;  // 006B19A5 jmp 0x006B19A9
    }
    c.eax = 0u;  // 006B19A7 xor eax, eax
loc_006B19A9:
    Push(c, c.edi);  // 006B19A9 push edi
    Push(c, c.eax);  // 006B19AA push eax
    Push(c, c.esi);  // 006B19AB push esi
    Push(c, c.edi);  // 006B19AC push edi
    Push(c, c.edi);  // 006B19AD push edi
    Push(c, c.edi);  // 006B19AE push edi
    CallAt(c, R32(0x92216Cu), 0x006B19B5);  // 006B19AF call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006B19B5 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006B19BA add esp, 0x18
    if (c.eax != c.edi) {  // 006B19BF jz 0x006B19C6
        c.eax = c.eax + 0x4u;  // 006B19C1 add eax, 0x04
        goto loc_006B19C8;  // 006B19C4 jmp 0x006B19C8
    }
    c.eax = 0u;  // 006B19C6 xor eax, eax
loc_006B19C8:
    c.esi = R32(c.eax);  // 006B19C8 mov esi, [eax]
    Push(c, 0xCu);  // 006B19CA push 0x0C
    CallAt(c, R32(0x922928u), 0x006B19D2);  // 006B19CC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B19D2 add esp, 0x04
    if (c.eax != c.edi) {  // 006B19D7 jz 0x006B19EB
        W32(c.eax, 0x7F5BA0u);  // 006B19D9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A0F40u);  // 006B19DF mov dword ptr [eax+0x04], 0x6A0F40
        W32(c.eax + 0x8u, c.esi);  // 006B19E6 mov [eax+0x08], esi
        goto loc_006B19ED;  // 006B19E9 jmp 0x006B19ED
    }
    c.eax = 0u;  // 006B19EB xor eax, eax
loc_006B19ED:
    Push(c, c.edi);  // 006B19ED push edi
    Push(c, c.eax);  // 006B19EE push eax
    Push(c, c.esi);  // 006B19EF push esi
    Push(c, c.edi);  // 006B19F0 push edi
    Push(c, c.edi);  // 006B19F1 push edi
    Push(c, c.edi);  // 006B19F2 push edi
    CallAt(c, R32(0x92216Cu), 0x006B19F9);  // 006B19F3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B19F9 add esp, 0x18
    Push(c, 0x82DDA8u);  // 006B19FC push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006B1A01 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B1A0A);  // 006B1A05 call 0x0011EB50
    Push(c, 0x81800Cu);  // 006B1A0A push 0x81800C
    c.ecx = c.esp + 0x14u;  // 006B1A0F lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 006B1A13 mov byte ptr [esp+0x54], 0x08
    CallAt(c, 0x0011EB50, 0x006B1A1D);  // 006B1A18 call 0x0011EB50
    Push(c, c.edi);  // 006B1A1D push edi
    Push(c, c.edi);  // 006B1A1E push edi
    c.edx = c.esp + 0x1Cu;  // 006B1A1F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B1A23 push edx
    c.eax = c.esp + 0x1Cu;  // 006B1A24 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006B1A28 push eax
    W8(c.esp + 0x60u, uint8_t(0x9u));  // 006B1A29 mov byte ptr [esp+0x60], 0x09
    CallAt(c, R32(0x9221CCu), 0x006B1A34);  // 006B1A2E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006B1A34 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 006B1A3A mov [esp+0x18], eax
    if (ua == ub) {  // 006B1A3E jnz 0x006B1A44
        W32(c.esp + 0x18u, c.edi);  // 006B1A40 mov [esp+0x18], edi
    }
    c.ecx = c.esp + 0x10u;  // 006B1A44 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 006B1A48 mov byte ptr [esp+0x50], 0x08
    CallAt(c, 0x0011D640, 0x006B1A52);  // 006B1A4D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006B1A52 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006B1A56 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006B1A5F);  // 006B1A5A call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006B1A5F mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x7F8u);  // 006B1A65 mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0x18u;  // 006B1A6B lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B1A6F push edx
    Push(c, c.eax);  // 006B1A70 push eax
    CallAt(c, R32(0x922618u), 0x006B1A77);  // 006B1A71 call [0x00922618]
    c.ecx = R32(0x922EC0u);  // 006B1A77 mov ecx, [0x00922EC0]
    c.eax = R32(0x921F94u);  // 006B1A7D mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006B1A82 mov eax, [eax+0x850]
    Push(c, c.ecx);  // 006B1A88 push ecx
    Push(c, 0x3315D2F1u);  // 006B1A89 push 0x3315D2F1
    Push(c, c.eax);  // 006B1A8E push eax
    CallAt(c, R32(0x9222C4u), 0x006B1A95);  // 006B1A8F call [0x009222C4]
    c.esp = c.esp + 0x14u;  // 006B1A95 add esp, 0x14
    Push(c, 0x82DDA8u);  // 006B1A98 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006B1A9D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B1AA6);  // 006B1AA1 call 0x0011EB50
    Push(c, 0x818000u);  // 006B1AA6 push 0x818000
    c.ecx = c.esp + 0x18u;  // 006B1AAB lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0xAu));  // 006B1AAF mov byte ptr [esp+0x54], 0x0A
    CallAt(c, 0x0011EB50, 0x006B1AB9);  // 006B1AB4 call 0x0011EB50
    Push(c, c.edi);  // 006B1AB9 push edi
    Push(c, c.edi);  // 006B1ABA push edi
    c.edx = c.esp + 0x18u;  // 006B1ABB lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B1ABF push edx
    c.eax = c.esp + 0x20u;  // 006B1AC0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006B1AC4 push eax
    W8(c.esp + 0x60u, uint8_t(0xBu));  // 006B1AC5 mov byte ptr [esp+0x60], 0x0B
    CallAt(c, R32(0x9221CCu), 0x006B1AD0);  // 006B1ACA call [0x009221CC]
    c.esi = c.eax;  // 006B1AD0 mov esi, eax
    c.esp = c.esp + 0x10u;  // 006B1AD2 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006B1AD8 lea ecx, [esp+0x14]
    if (c.esi == 0xFFFFFFFFu) c.esi = c.edi;  // 006B1ADC cmovz esi, edi (flags of 006B1AD5 cmp esi, 0xFFFFFFFF)
    W8(c.esp + 0x50u, uint8_t(0xAu));  // 006B1ADF mov byte ptr [esp+0x50], 0x0A
    CallAt(c, 0x0011D640, 0x006B1AE9);  // 006B1AE4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006B1AE9 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006B1AED mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006B1AF6);  // 006B1AF1 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 006B1AF6 lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 006B1AFA push esi
    Push(c, c.ecx);  // 006B1AFB push ecx
    CallAt(c, R32(0x922AB8u), 0x006B1B02);  // 006B1AFC call [0x00922AB8]
    c.edx = R32(c.eax);  // 006B1B02 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 006B1B04 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 006B1B08 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 006B1B0B mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006B1B0F mov edx, [eax+0x08]
    c.eax = R32(0x921F94u);  // 006B1B12 mov eax, [0x00921F94]
    c.ecx = c.esp + 0x38u;  // 006B1B17 lea ecx, [esp+0x38]
    W32(c.esp + 0x40u, c.edx);  // 006B1B1B mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x850u);  // 006B1B1F mov eax, [eax+0x850]
    Push(c, c.ecx);  // 006B1B25 push ecx
    Push(c, c.eax);  // 006B1B26 push eax
    CallAt(c, R32(0x9222CCu), 0x006B1B2D);  // 006B1B27 call [0x009222CC]
    c.edx = R32(0x921F94u);  // 006B1B2D mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006B1B33 mov eax, [edx+0x850]
    Push(c, c.eax);  // 006B1B39 push eax
    CallAt(c, R32(0x9222D4u), 0x006B1B40);  // 006B1B3A call [0x009222D4]
    Push(c, 0x817FECu);  // 006B1B40 push 0x817FEC
    CallAt(c, 0x006025B0, 0x006B1B4A);  // 006B1B45 call 0x006025B0
    c.esp = c.esp + 0x18u;  // 006B1B4A add esp, 0x18
    Push(c, 0x8088CCu);  // 006B1B4D push 0x8088CC
    c.ecx = c.esp + 0x18u;  // 006B1B52 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B1B5B);  // 006B1B56 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006B1B5B mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x854u);  // 006B1B60 mov eax, [eax+0x854]
    Push(c, c.edi);  // 006B1B66 push edi
    Push(c, 0x4DC7AA96u);  // 006B1B67 push 0x4DC7AA96
    c.ecx = c.esp + 0x1Cu;  // 006B1B6C lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0xCu));  // 006B1B70 mov byte ptr [esp+0x58], 0x0C
    Push(c, c.ecx);  // 006B1B75 push ecx
    Push(c, c.eax);  // 006B1B76 push eax
    CallAt(c, R32(0x92220Cu), 0x006B1B7D);  // 006B1B77 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006B1B7D add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006B1B80 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006B1B84 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006B1B8D);  // 006B1B88 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006B1B8D mov edx, [0x00921F94]
    c.eax = 0x4DC7AA96u;  // 006B1B93 mov eax, 0x4DC7AA96
    Push(c, c.eax);  // 006B1B98 push eax
    Push(c, c.ecx);  // 006B1B99 push ecx
    c.ecx = R32(c.edx + 0x854u);  // 006B1B9A mov ecx, [edx+0x854]
    c.eax = c.esp;  // 006B1BA0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006B1BA2 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 006B1BA6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006B1BAD);  // 006B1BA8 call 0x0011E570
    Push(c, 0x817FD4u);  // 006B1BAD push 0x817FD4
    CallAt(c, 0x005B45B0, 0x006B1BB7);  // 006B1BB2 call 0x005B45B0
    c.esp = c.esp + 0xCu;  // 006B1BB7 add esp, 0x0C
    Push(c, 0x817FBCu);  // 006B1BBA push 0x817FBC
    c.ecx = c.esp + 0x18u;  // 006B1BBF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B1BC8);  // 006B1BC3 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006B1BC8 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006B1BCE mov eax, [edx+0x8A0]
    Push(c, c.edi);  // 006B1BD4 push edi
    Push(c, c.edi);  // 006B1BD5 push edi
    c.ecx = c.esp + 0x1Cu;  // 006B1BD6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B1BDA push ecx
    Push(c, c.eax);  // 006B1BDB push eax
    W8(c.esp + 0x60u, uint8_t(0xDu));  // 006B1BDC mov byte ptr [esp+0x60], 0x0D
    CallAt(c, R32(0x92220Cu), 0x006B1BE7);  // 006B1BE1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006B1BE7 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006B1BEA lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006B1BEE mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006B1BF7);  // 006B1BF2 call 0x0011D640
    Push(c, 0x817FACu);  // 006B1BF7 push 0x817FAC
    c.ecx = c.esp + 0x18u;  // 006B1BFC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B1C05);  // 006B1C00 call 0x0011EB50
    Push(c, c.edi);  // 006B1C05 push edi
    Push(c, c.edi);  // 006B1C06 push edi
    Push(c, c.edi);  // 006B1C07 push edi
    c.edx = c.esp + 0x20u;  // 006B1C08 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006B1C0C push 0xD786B4C
    Push(c, c.edx);  // 006B1C11 push edx
    W8(c.esp + 0x64u, uint8_t(0xEu));  // 006B1C12 mov byte ptr [esp+0x64], 0x0E
    CallAt(c, R32(0x9221C4u), 0x006B1C1D);  // 006B1C17 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B1C1D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B1C20 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006B1C24 mov esi, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006B1C26 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006B1C2F);  // 006B1C2A call 0x0011D640
    Push(c, 0x83AA58u);  // 006B1C2F push 0x83AA58
    Push(c, c.ecx);  // 006B1C34 push ecx
    c.eax = c.esp;  // 006B1C35 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006B1C37 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006B1C3B mov [eax], esi
    CallAt(c, 0x0011E750, 0x006B1C42);  // 006B1C3D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006B1C42 add esp, 0x08
    Push(c, 0x817F98u);  // 006B1C45 push 0x817F98
    c.ecx = c.esp + 0x18u;  // 006B1C4A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B1C53);  // 006B1C4E call 0x0011EB50
    Push(c, c.edi);  // 006B1C53 push edi
    Push(c, c.edi);  // 006B1C54 push edi
    Push(c, c.edi);  // 006B1C55 push edi
    c.eax = c.esp + 0x20u;  // 006B1C56 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006B1C5A push 0xD786B4C
    Push(c, c.eax);  // 006B1C5F push eax
    W8(c.esp + 0x64u, uint8_t(0xFu));  // 006B1C60 mov byte ptr [esp+0x64], 0x0F
    CallAt(c, R32(0x9221C4u), 0x006B1C6B);  // 006B1C65 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B1C6B add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B1C6E lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006B1C72 mov esi, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006B1C74 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006B1C7D);  // 006B1C78 call 0x0011D640
    Push(c, 0x83AA58u);  // 006B1C7D push 0x83AA58
    Push(c, c.ecx);  // 006B1C82 push ecx
    c.eax = c.esp;  // 006B1C83 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006B1C85 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006B1C89 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006B1C90);  // 006B1C8B call 0x0011E750
    c.ecx = R32(0x921F94u);  // 006B1C90 mov ecx, [0x00921F94]
    W32(c.ecx + 0x158u, 0x1u);  // 006B1C96 mov dword ptr [ecx+0x158], 0x01
    c.eax = R32(0x921F94u);  // 006B1CA0 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B1CA5 add esp, 0x08
    if (c.eax != c.edi) {  // 006B1CAA jz 0x006B1CB1
        c.esi = c.eax + 0x4u;  // 006B1CAC lea esi, [eax+0x04]
        goto loc_006B1CB3;  // 006B1CAF jmp 0x006B1CB3
    }
    c.esi = 0u;  // 006B1CB1 xor esi, esi
loc_006B1CB3:
    c.edx = c.esp + 0x1Cu;  // 006B1CB3 lea edx, [esp+0x1C]
    Push(c, 0x815CC4u);  // 006B1CB7 push 0x815CC4
    Push(c, c.edx);  // 006B1CBC push edx
    CallAt(c, 0x0011D890, 0x006B1CC2);  // 006B1CBD call 0x0011D890
    c.eax = R32(c.eax);  // 006B1CC2 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006B1CC4 mov ecx, [esi]
    Push(c, c.eax);  // 006B1CC6 push eax
    Push(c, c.ecx);  // 006B1CC7 push ecx
    CallAt(c, R32(0x9221A4u), 0x006B1CCE);  // 006B1CC8 call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006B1CCE mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B1CD3 add esp, 0x10
    if (c.eax != c.edi) {  // 006B1CD8 jz 0x006B1CDF
        c.esi = c.eax + 0x4u;  // 006B1CDA lea esi, [eax+0x04]
        goto loc_006B1CE1;  // 006B1CDD jmp 0x006B1CE1
    }
    c.esi = 0u;  // 006B1CDF xor esi, esi
loc_006B1CE1:
    c.eax = c.esp + 0x20u;  // 006B1CE1 lea eax, [esp+0x20]
    Push(c, 0x817F84u);  // 006B1CE5 push 0x817F84
    Push(c, c.eax);  // 006B1CEA push eax
    CallAt(c, 0x0011D890, 0x006B1CF0);  // 006B1CEB call 0x0011D890
    c.eax = R32(c.eax);  // 006B1CF0 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006B1CF2 mov ecx, [esi]
    Push(c, c.eax);  // 006B1CF4 push eax
    Push(c, c.ecx);  // 006B1CF5 push ecx
    CallAt(c, R32(0x9221A4u), 0x006B1CFC);  // 006B1CF6 call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006B1CFC mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B1D01 add esp, 0x10
    if (c.eax != c.edi) {  // 006B1D06 jz 0x006B1D0D
        c.esi = c.eax + 0x4u;  // 006B1D08 lea esi, [eax+0x04]
        goto loc_006B1D0F;  // 006B1D0B jmp 0x006B1D0F
    }
    c.esi = 0u;  // 006B1D0D xor esi, esi
loc_006B1D0F:
    Push(c, c.ecx);  // 006B1D0F push ecx
    c.eax = c.esp;  // 006B1D10 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006B1D12 mov [esp+0x20], esp
    W8(c.eax, uint8_t(0x0u));  // 006B1D16 mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B1D19 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B1D1E push eax
    Push(c, c.ecx);  // 006B1D1F push ecx
    c.ecx = c.esp;  // 006B1D20 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006B1D22 mov [esp+0x28], esp
    Push(c, 0x817F74u);  // 006B1D26 push 0x817F74
    CallAt(c, 0x0011EB50, 0x006B1D30);  // 006B1D2B call 0x0011EB50
    Push(c, c.ecx);  // 006B1D30 push ecx
    c.ecx = R32(c.esi);  // 006B1D31 mov ecx, [esi]
    c.eax = c.esp;  // 006B1D33 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B1D35 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006B1D39 mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B1D40);  // 006B1D3B call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B1D40 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B1D45 add esp, 0x10
    if (c.eax != c.edi) {  // 006B1D4A jz 0x006B1D51
        c.esi = c.eax + 0x4u;  // 006B1D4C lea esi, [eax+0x04]
        goto loc_006B1D53;  // 006B1D4F jmp 0x006B1D53
    }
    c.esi = 0u;  // 006B1D51 xor esi, esi
loc_006B1D53:
    Push(c, c.ecx);  // 006B1D53 push ecx
    c.eax = c.esp;  // 006B1D54 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006B1D56 mov [esp+0x20], esp
    W8(c.eax, uint8_t(0x0u));  // 006B1D5A mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B1D5D mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B1D62 push eax
    Push(c, c.ecx);  // 006B1D63 push ecx
    c.ecx = c.esp;  // 006B1D64 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006B1D66 mov [esp+0x28], esp
    Push(c, 0x817F64u);  // 006B1D6A push 0x817F64
    CallAt(c, 0x0011EB50, 0x006B1D74);  // 006B1D6F call 0x0011EB50
    c.edx = R32(c.esi);  // 006B1D74 mov edx, [esi]
    Push(c, c.ecx);  // 006B1D76 push ecx
    c.eax = c.esp;  // 006B1D77 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B1D79 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 006B1D7D mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B1D84);  // 006B1D7F call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B1D84 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B1D89 add esp, 0x10
    if (c.eax != c.edi) {  // 006B1D8E jz 0x006B1D95
        c.esi = c.eax + 0x4u;  // 006B1D90 lea esi, [eax+0x04]
        goto loc_006B1D97;  // 006B1D93 jmp 0x006B1D97
    }
    c.esi = 0u;  // 006B1D95 xor esi, esi
loc_006B1D97:
    Push(c, c.ecx);  // 006B1D97 push ecx
    c.eax = c.esp;  // 006B1D98 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006B1D9A mov [esp+0x20], esp
    W8(c.eax, uint8_t(0x0u));  // 006B1D9E mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B1DA1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B1DA6 push eax
    Push(c, c.ecx);  // 006B1DA7 push ecx
    c.ecx = c.esp;  // 006B1DA8 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006B1DAA mov [esp+0x28], esp
    Push(c, 0x817F50u);  // 006B1DAE push 0x817F50
    CallAt(c, 0x0011EB50, 0x006B1DB8);  // 006B1DB3 call 0x0011EB50
    Push(c, c.ecx);  // 006B1DB8 push ecx
    c.ecx = R32(c.esi);  // 006B1DB9 mov ecx, [esi]
    c.eax = c.esp;  // 006B1DBB mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B1DBD mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006B1DC1 mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B1DC8);  // 006B1DC3 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B1DC8 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B1DCD add esp, 0x10
    if (c.eax != c.edi) {  // 006B1DD2 jz 0x006B1DD9
        c.esi = c.eax + 0x4u;  // 006B1DD4 lea esi, [eax+0x04]
        goto loc_006B1DDB;  // 006B1DD7 jmp 0x006B1DDB
    }
    c.esi = 0u;  // 006B1DD9 xor esi, esi
loc_006B1DDB:
    Push(c, c.ecx);  // 006B1DDB push ecx
    c.eax = c.esp;  // 006B1DDC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006B1DDE mov [esp+0x20], esp
    W8(c.eax, uint8_t(0x0u));  // 006B1DE2 mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B1DE5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B1DEA push eax
    Push(c, c.ecx);  // 006B1DEB push ecx
    c.ecx = c.esp;  // 006B1DEC mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006B1DEE mov [esp+0x28], esp
    Push(c, 0x817F44u);  // 006B1DF2 push 0x817F44
    CallAt(c, 0x0011EB50, 0x006B1DFC);  // 006B1DF7 call 0x0011EB50
    c.edx = R32(c.esi);  // 006B1DFC mov edx, [esi]
    Push(c, c.ecx);  // 006B1DFE push ecx
    c.eax = c.esp;  // 006B1DFF mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B1E01 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 006B1E05 mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B1E0C);  // 006B1E07 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B1E0C mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B1E11 add esp, 0x10
    if (c.eax != c.edi) {  // 006B1E16 jz 0x006B1E1D
        c.esi = c.eax + 0x4u;  // 006B1E18 lea esi, [eax+0x04]
        goto loc_006B1E1F;  // 006B1E1B jmp 0x006B1E1F
    }
    c.esi = 0u;  // 006B1E1D xor esi, esi
loc_006B1E1F:
    Push(c, c.ecx);  // 006B1E1F push ecx
    c.eax = c.esp;  // 006B1E20 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006B1E22 mov [esp+0x20], esp
    W8(c.eax, uint8_t(0x0u));  // 006B1E26 mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B1E29 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B1E2E push eax
    Push(c, c.ecx);  // 006B1E2F push ecx
    c.ecx = c.esp;  // 006B1E30 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006B1E32 mov [esp+0x28], esp
    Push(c, 0x817F34u);  // 006B1E36 push 0x817F34
    CallAt(c, 0x0011EB50, 0x006B1E40);  // 006B1E3B call 0x0011EB50
    Push(c, c.ecx);  // 006B1E40 push ecx
    c.ecx = R32(c.esi);  // 006B1E41 mov ecx, [esi]
    c.eax = c.esp;  // 006B1E43 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B1E45 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006B1E49 mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B1E50);  // 006B1E4B call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B1E50 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B1E55 add esp, 0x10
    if (c.eax != c.edi) {  // 006B1E5A jz 0x006B1E61
        c.esi = c.eax + 0x4u;  // 006B1E5C lea esi, [eax+0x04]
        goto loc_006B1E63;  // 006B1E5F jmp 0x006B1E63
    }
    c.esi = 0u;  // 006B1E61 xor esi, esi
loc_006B1E63:
    Push(c, c.ecx);  // 006B1E63 push ecx
    c.eax = c.esp;  // 006B1E64 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006B1E66 mov [esp+0x20], esp
    W8(c.eax, uint8_t(0x0u));  // 006B1E6A mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B1E6D mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B1E72 push eax
    Push(c, c.ecx);  // 006B1E73 push ecx
    c.ecx = c.esp;  // 006B1E74 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006B1E76 mov [esp+0x28], esp
    Push(c, 0x815D88u);  // 006B1E7A push 0x815D88
    CallAt(c, 0x0011EB50, 0x006B1E84);  // 006B1E7F call 0x0011EB50
    c.edx = R32(c.esi);  // 006B1E84 mov edx, [esi]
    Push(c, c.ecx);  // 006B1E86 push ecx
    c.eax = c.esp;  // 006B1E87 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B1E89 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 006B1E8D mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B1E94);  // 006B1E8F call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B1E94 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B1E99 add esp, 0x10
    if (c.eax != c.edi) {  // 006B1E9E jz 0x006B1EA5
        c.esi = c.eax + 0x4u;  // 006B1EA0 lea esi, [eax+0x04]
        goto loc_006B1EA7;  // 006B1EA3 jmp 0x006B1EA7
    }
    c.esi = 0u;  // 006B1EA5 xor esi, esi
loc_006B1EA7:
    Push(c, c.ecx);  // 006B1EA7 push ecx
    c.eax = c.esp;  // 006B1EA8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006B1EAA mov [esp+0x20], esp
    W8(c.eax, uint8_t(0x0u));  // 006B1EAE mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B1EB1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B1EB6 push eax
    Push(c, c.ecx);  // 006B1EB7 push ecx
    c.ecx = c.esp;  // 006B1EB8 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006B1EBA mov [esp+0x28], esp
    Push(c, 0x817F28u);  // 006B1EBE push 0x817F28
    CallAt(c, 0x0011EB50, 0x006B1EC8);  // 006B1EC3 call 0x0011EB50
    Push(c, c.ecx);  // 006B1EC8 push ecx
    c.ecx = R32(c.esi);  // 006B1EC9 mov ecx, [esi]
    c.eax = c.esp;  // 006B1ECB mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B1ECD mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006B1ED1 mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B1ED8);  // 006B1ED3 call 0x006A8FA0
    c.eax = R32(c.esp + 0x34u);  // 006B1ED8 mov eax, [esp+0x34]
    c.esp = c.esp + 0x10u;  // 006B1EDC add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 006B1EE1 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 006B1EE9 jz 0x006B1EF4
        Push(c, c.eax);  // 006B1EEB push eax
        CallAt(c, 0x002F5E10, 0x006B1EF1);  // 006B1EEC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B1EF1 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 006B1EF4 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 006B1EF8 pop edi
    c.esi = Pop(c);  // 006B1EF9 pop esi
    W32(c.fs_base, c.ecx);  // 006B1EFA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B1F01 pop ebx
    c.esp = c.esp + 0x48u;  // 006B1F02 add esp, 0x48
    return Ret(c);  // 006B1F05 ret
}

// BroLvl_omaha_beach_Event1Spotter_WaitTill_6B32B0 (006B32B0): the texts script_origin, OMA_E01_L, OMA_E01_R, omaha_e1, TAG_WEAPON_LEFT, w_spotter_world, explosion_01, OMA_Big_Water_explo, artillery_water, explosion_02, detach, intro_scene_finished; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, ScrWait_NotifyName, Scr_Wait, Scr_HashName; the script interface's 0x922B20, 0x9222F0, 0x9221E8, 0x922A30, 0x922A34, 0x9221EC, 0x9224D0, 0x922928, 0x92216C, 0x9221DC, 0x922444, 0x9224D8, 0x922A40, 0x9221A4, 0x922540; an SEH frame
void BroLvl_omaha_beach_Event1Spotter_WaitTill_6B32B0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006B32B0 push 0xFFFFFFFF
    Push(c, 0x35DCDBu);  // 006B32B2 push 0x35DCDB
    c.eax = R32(c.fs_base);  // 006B32B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B32BD push eax
    W32(c.fs_base, c.esp);  // 006B32BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 006B32C5 sub esp, 0x38
    Push(c, c.ebx);  // 006B32C8 push ebx
    Push(c, c.ebp);  // 006B32C9 push ebp
    Push(c, c.esi);  // 006B32CA push esi
    Push(c, c.edi);  // 006B32CB push edi
    Push(c, 0x83AB88u);  // 006B32CC push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 006B32D1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B32DA);  // 006B32D5 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006B32DA mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x8A0u);  // 006B32DF mov ecx, [eax+0x8A0]
    Push(c, c.ecx);  // 006B32E5 push ecx
    c.edx = c.esp + 0x34u;  // 006B32E6 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006B32EA push edx
    W32(c.esp + 0x58u, 0x0u);  // 006B32EB mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x922B20u), 0x006B32F9);  // 006B32F3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B32F9 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 006B32FB mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006B32FF mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 006B3302 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 006B3306 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006B3309 push 0x00
    c.ecx = c.esp + 0x30u;  // 006B330B lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006B330F push ecx
    c.edx = c.esp + 0x20u;  // 006B3310 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006B3314 push edx
    W32(c.esp + 0x40u, c.eax);  // 006B3315 mov [esp+0x40], eax
    CallAt(c, R32(0x9222F0u), 0x006B331F);  // 006B3319 call [0x009222F0]
    c.ebx = c.eax;  // 006B331F mov ebx, eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 006B3321 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006B3324 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B3327 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.ebx);  // 006B332B mov [esp+0x18], ebx
    W32(c.esp + 0x50u, c.esi);  // 006B332F mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B3338);  // 006B3333 call 0x0011D640
    Push(c, 0x83AB88u);  // 006B3338 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 006B333D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B3346);  // 006B3341 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006B3346 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x968u);  // 006B334B mov ecx, [eax+0x968]
    Push(c, c.ecx);  // 006B3351 push ecx
    c.edx = c.esp + 0x34u;  // 006B3352 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006B3356 push edx
    W32(c.esp + 0x58u, 0x1u);  // 006B3357 mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x922B20u), 0x006B3365);  // 006B335F call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B3365 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 006B3367 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006B336B mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 006B336E mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 006B3372 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006B3375 push 0x00
    c.ecx = c.esp + 0x30u;  // 006B3377 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006B337B push ecx
    c.edx = c.esp + 0x20u;  // 006B337C lea edx, [esp+0x20]
    Push(c, c.edx);  // 006B3380 push edx
    W32(c.esp + 0x40u, c.eax);  // 006B3381 mov [esp+0x40], eax
    CallAt(c, R32(0x9222F0u), 0x006B338B);  // 006B3385 call [0x009222F0]
    c.ebp = c.eax;  // 006B338B mov ebp, eax
    c.esp = c.esp + 0x14u;  // 006B338D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B3390 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebp);  // 006B3394 mov [esp+0x1C], ebp
    W32(c.esp + 0x50u, c.esi);  // 006B3398 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B33A1);  // 006B339C call 0x0011D640
    Push(c, 0x818334u);  // 006B33A1 push 0x818334
    c.ecx = c.esp + 0x14u;  // 006B33A6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B33AF);  // 006B33AA call 0x0011EB50
    Push(c, 0x0u);  // 006B33AF push 0x00
    Push(c, 0x25635B90u);  // 006B33B1 push 0x25635B90
    c.eax = c.esp + 0x18u;  // 006B33B6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006B33BA push eax
    Push(c, c.ebx);  // 006B33BB push ebx
    W32(c.esp + 0x60u, 0x2u);  // 006B33BC mov dword ptr [esp+0x60], 0x02
    CallAt(c, R32(0x9221E8u), 0x006B33CA);  // 006B33C4 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 006B33CA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006B33CD lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006B33D1 mov edi, eax
    W32(c.esp + 0x50u, c.esi);  // 006B33D3 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B33DC);  // 006B33D7 call 0x0011D640
    c.eax = 0x25635B90u;  // 006B33DC mov eax, 0x25635B90
    Push(c, c.eax);  // 006B33E1 push eax
    Push(c, c.ecx);  // 006B33E2 push ecx
    c.eax = c.esp;  // 006B33E3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B33E5 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 006B33E9 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x006B33F0);  // 006B33EB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006B33F0 add esp, 0x08
    Push(c, 0x818328u);  // 006B33F3 push 0x818328
    c.ecx = c.esp + 0x14u;  // 006B33F8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B3401);  // 006B33FC call 0x0011EB50
    Push(c, 0x0u);  // 006B3401 push 0x00
    Push(c, 0x25635B90u);  // 006B3403 push 0x25635B90
    c.ecx = c.esp + 0x18u;  // 006B3408 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B340C push ecx
    Push(c, c.ebp);  // 006B340D push ebp
    W32(c.esp + 0x60u, 0x3u);  // 006B340E mov dword ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221E8u), 0x006B341C);  // 006B3416 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 006B341C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006B341F lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006B3423 mov ebx, eax
    W32(c.esp + 0x50u, c.esi);  // 006B3425 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B342E);  // 006B3429 call 0x0011D640
    c.eax = 0x25635B90u;  // 006B342E mov eax, 0x25635B90
    Push(c, c.eax);  // 006B3433 push eax
    Push(c, c.ecx);  // 006B3434 push ecx
    c.eax = c.esp;  // 006B3435 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B3437 mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 006B343B mov [eax], ebp
    CallAt(c, 0x0011E570, 0x006B3442);  // 006B343D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006B3442 add esp, 0x08
    Push(c, 0x81831Cu);  // 006B3445 push 0x81831C
    c.ecx = c.esp + 0x14u;  // 006B344A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B3453);  // 006B344E call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 006B3453 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x50u, 0x4u);  // 006B3459 mov dword ptr [esp+0x50], 0x04
    if (ua != 0) {  // 006B3461 jz 0x006B3468
        c.eax = c.eax + 0x6u;  // 006B3463 add eax, 0x06
        goto loc_006B346A;  // 006B3466 jmp 0x006B346A
    }
    c.eax = 0u;  // 006B3468 xor eax, eax
loc_006B346A:
    Push(c, 0x1u);  // 006B346A push 0x01
    Push(c, 0x0u);  // 006B346C push 0x00
    Push(c, 0x0u);  // 006B346E push 0x00
    Push(c, 0xECC747u);  // 006B3470 push 0xECC747
    Push(c, c.eax);  // 006B3475 push eax
    CallAt(c, R32(0x922A30u), 0x006B347C);  // 006B3476 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 006B347C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B347F lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006B3483 mov ebp, eax
    W32(c.esp + 0x50u, c.esi);  // 006B3485 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B348E);  // 006B3489 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B348E mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B3495 jz 0x006B349C
        c.ecx = c.eax + 0x4u;  // 006B3497 lea ecx, [eax+0x04]
        goto loc_006B349E;  // 006B349A jmp 0x006B349E
    }
    c.ecx = 0u;  // 006B349C xor ecx, ecx
loc_006B349E:
    c.edx = R32(c.ecx);  // 006B349E mov edx, [ecx]
    c.eax = 0xECC747u;  // 006B34A0 mov eax, 0xECC747
    Push(c, c.eax);  // 006B34A5 push eax
    Push(c, c.ecx);  // 006B34A6 push ecx
    c.eax = c.esp;  // 006B34A7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B34A9 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 006B34AD mov [eax], edx
    CallAt(c, 0x0011E570, 0x006B34B4);  // 006B34AF call 0x0011E570
    Push(c, 0x0u);  // 006B34B4 push 0x00
    Push(c, 0xE0CAD242u);  // 006B34B6 push 0xE0CAD242
    Push(c, c.ebp);  // 006B34BB push ebp
    CallAt(c, R32(0x922A34u), 0x006B34C2);  // 006B34BC call [0x00922A34]
    Push(c, c.edi);  // 006B34C2 push edi
    CallAt(c, R32(0x9221ECu), 0x006B34C9);  // 006B34C3 call [0x009221EC]
    Push(c, c.ebx);  // 006B34C9 push ebx
    CallAt(c, R32(0x9221ECu), 0x006B34D0);  // 006B34CA call [0x009221EC]
    c.esp = c.esp + 0x1Cu;  // 006B34D0 add esp, 0x1C
    Push(c, 0x7F644Cu);  // 006B34D3 push 0x7F644C
    c.ecx = c.esp + 0x18u;  // 006B34D8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B34E1);  // 006B34DC call 0x0011EB50
    c.ebx = 0x5u;  // 006B34E1 mov ebx, 0x05
    Push(c, 0x80EAC4u);  // 006B34E6 push 0x80EAC4
    c.ecx = c.esp + 0x14u;  // 006B34EB lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 006B34EF mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x006B34F8);  // 006B34F3 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006B34F8 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006B34FD mov eax, [eax+0x8A0]
    Push(c, 0x0u);  // 006B3503 push 0x00
    c.ecx = c.esp + 0x18u;  // 006B3505 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B3509 push ecx
    c.edx = c.esp + 0x18u;  // 006B350A lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B350E push edx
    Push(c, c.eax);  // 006B350F push eax
    W8(c.esp + 0x60u, uint8_t(0x6u));  // 006B3510 mov byte ptr [esp+0x60], 0x06
    CallAt(c, R32(0x9224D0u), 0x006B351B);  // 006B3515 call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 006B351B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006B351E lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006B3522 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006B352B);  // 006B3526 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006B352B lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 006B352F mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B3538);  // 006B3533 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B3538 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B353F jz 0x006B3546
        c.eax = c.eax + 0x4u;  // 006B3541 add eax, 0x04
        goto loc_006B3548;  // 006B3544 jmp 0x006B3548
    }
    c.eax = 0u;  // 006B3546 xor eax, eax
loc_006B3548:
    c.edi = R32(c.eax);  // 006B3548 mov edi, [eax]
    Push(c, 0xCu);  // 006B354A push 0x0C
    CallAt(c, R32(0x922928u), 0x006B3552);  // 006B354C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B3552 add esp, 0x04
    if (c.eax != 0) {  // 006B3557 jz 0x006B356B
        W32(c.eax, 0x7F5BA0u);  // 006B3559 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A8530u);  // 006B355F mov dword ptr [eax+0x04], 0x6A8530
        W32(c.eax + 0x8u, c.edi);  // 006B3566 mov [eax+0x08], edi
        goto loc_006B356D;  // 006B3569 jmp 0x006B356D
    }
    c.eax = 0u;  // 006B356B xor eax, eax
loc_006B356D:
    Push(c, 0x0u);  // 006B356D push 0x00
    Push(c, c.eax);  // 006B356F push eax
    Push(c, c.edi);  // 006B3570 push edi
    Push(c, 0x0u);  // 006B3571 push 0x00
    Push(c, 0x0u);  // 006B3573 push 0x00
    Push(c, 0x0u);  // 006B3575 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B357D);  // 006B3577 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B357D add esp, 0x18
    Push(c, 0x81830Cu);  // 006B3580 push 0x81830C
    Push(c, c.ecx);  // 006B3585 push ecx
    c.ecx = R32(0x921F94u);  // 006B3586 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x8A0u);  // 006B358C mov edx, [ecx+0x8A0]
    c.eax = c.esp;  // 006B3592 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B3594 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 006B3598 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006B359F);  // 006B359A call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006B359F add esp, 0x08
    Push(c, 0x83AB88u);  // 006B35A2 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 006B35A7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B35B0);  // 006B35AB call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006B35B0 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x8BCu);  // 006B35B5 mov ecx, [eax+0x8BC]
    Push(c, c.ecx);  // 006B35BB push ecx
    c.edx = c.esp + 0x40u;  // 006B35BC lea edx, [esp+0x40]
    Push(c, c.edx);  // 006B35C0 push edx
    W32(c.esp + 0x58u, 0x7u);  // 006B35C1 mov dword ptr [esp+0x58], 0x07
    CallAt(c, R32(0x922B20u), 0x006B35CF);  // 006B35C9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B35CF mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B35D1 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B35D4 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 006B35D7 mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 006B35DB movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 006B35E1 mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 006B35E5 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBF4u));  // 006B35EB addss xmm0, [0x0083EBF4]
    Push(c, 0x0u);  // 006B35F3 push 0x00
    c.ecx = c.esp + 0x3Cu;  // 006B35F5 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006B35F9 push ecx
    c.edx = c.esp + 0x24u;  // 006B35FA lea edx, [esp+0x24]
    W32(c.esp + 0x3Cu, c.eax);  // 006B35FE mov [esp+0x3C], eax
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 006B3602 movss xmm1, dword ptr [esp+0x3C]
    Push(c, c.edx);  // 006B3608 push edx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 006B3609 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006B360F movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 006B3615 movss [esp+0x4C], xmm1
    CallAt(c, R32(0x9222F0u), 0x006B3621);  // 006B361B call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006B3621 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B3624 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 006B3628 mov edi, eax
    W32(c.esp + 0x50u, c.esi);  // 006B362A mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B3633);  // 006B362E call 0x0011D640
    Push(c, 0x8169BCu);  // 006B3633 push 0x8169BC
    c.ecx = c.esp + 0x18u;  // 006B3638 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B3641);  // 006B363C call 0x0011EB50
    Push(c, 0x1u);  // 006B3641 push 0x01
    Push(c, 0x0u);  // 006B3643 push 0x00
    Push(c, 0x0u);  // 006B3645 push 0x00
    c.eax = c.esp + 0x20u;  // 006B3647 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006B364B push eax
    Push(c, c.edi);  // 006B364C push edi
    W32(c.esp + 0x64u, 0x8u);  // 006B364D mov dword ptr [esp+0x64], 0x08
    CallAt(c, R32(0x9221DCu), 0x006B365B);  // 006B3655 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006B365B add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B365E lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 006B3662 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B366B);  // 006B3666 call 0x0011D640
    Push(c, 0x3FE00000u);  // 006B366B push 0x3FE00000
    CallAt(c, 0x0011E4F0, 0x006B3675);  // 006B3670 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006B3675 add esp, 0x04
    Push(c, 0x7F7ABCu);  // 006B3678 push 0x7F7ABC
    c.ecx = c.esp + 0x18u;  // 006B367D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B3686);  // 006B3681 call 0x0011EB50
    Push(c, 0x0u);  // 006B3686 push 0x00
    Push(c, 0x0u);  // 006B3688 push 0x00
    Push(c, 0x0u);  // 006B368A push 0x00
    c.ecx = c.esp + 0x20u;  // 006B368C lea ecx, [esp+0x20]
    W32(c.esp + 0x5Cu, 0x9u);  // 006B3690 mov dword ptr [esp+0x5C], 0x09
    Push(c, c.ecx);  // 006B3698 push ecx
    Push(c, c.edi);  // 006B3699 push edi
    CallAt(c, R32(0x9221DCu), 0x006B36A0);  // 006B369A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006B36A0 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B36A3 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 006B36A7 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B36B0);  // 006B36AB call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 006B36B0 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x006B36BA);  // 006B36B5 call 0x0011E4F0
    c.edx = R32(0x921FA8u);  // 006B36BA mov edx, [0x00921FA8]
    Push(c, c.edx);  // 006B36C0 push edx
    c.eax = c.esp + 0x44u;  // 006B36C1 lea eax, [esp+0x44]
    Push(c, c.eax);  // 006B36C5 push eax
    CallAt(c, R32(0x922B20u), 0x006B36CC);  // 006B36C6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B36CC mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 006B36CE mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006B36D2 mov edx, [eax+0x04]
    Push(c, 0x44960000u);  // 006B36D5 push 0x44960000
    c.ecx = c.esp + 0x40u;  // 006B36DA lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006B36DE push ecx
    W32(c.esp + 0x48u, c.edx);  // 006B36DF mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006B36E3 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 006B36E6 push 0x40000000
    Push(c, 0x3EB33333u);  // 006B36EB push 0x3EB33333
    W32(c.esp + 0x54u, c.eax);  // 006B36F0 mov [esp+0x54], eax
    CallAt(c, R32(0x922444u), 0x006B36FA);  // 006B36F4 call [0x00922444]
    c.edx = R32(0x921F94u);  // 006B36FA mov edx, [0x00921F94]
    c.esp = c.esp + 0x1Cu;  // 006B3700 add esp, 0x1C
    Push(c, 0x8182FCu);  // 006B3703 push 0x8182FC
    Push(c, c.ecx);  // 006B3708 push ecx
    c.ecx = R32(c.edx + 0x8A0u);  // 006B3709 mov ecx, [edx+0x8A0]
    c.eax = c.esp;  // 006B370F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B3711 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006B3715 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006B371C);  // 006B3717 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006B371C add esp, 0x08
    Push(c, 0x83AB88u);  // 006B371F push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 006B3724 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B372D);  // 006B3728 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006B372D mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8BCu);  // 006B3733 mov eax, [edx+0x8BC]
    Push(c, c.eax);  // 006B3739 push eax
    c.ecx = c.esp + 0x40u;  // 006B373A lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006B373E push ecx
    W32(c.esp + 0x58u, 0xAu);  // 006B373F mov dword ptr [esp+0x58], 0x0A
    CallAt(c, R32(0x922B20u), 0x006B374D);  // 006B3747 call [0x00922B20]
    c.edx = R32(c.eax);  // 006B374D mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006B374F mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 006B3752 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 006B3756 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 006B3759 movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x7E5BF0u));  // 006B375F addss xmm2, [0x007E5BF0]
    W32(c.esp + 0x30u, c.ecx);  // 006B3767 mov [esp+0x30], ecx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 006B376B movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECF4u);  // 006B3771 subss xmm0, [0x0083ECF4]
    Push(c, 0x0u);  // 006B3779 push 0x00
    c.eax = c.esp + 0x3Cu;  // 006B377B lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006B377F push eax
    c.ecx = c.esp + 0x24u;  // 006B3780 lea ecx, [esp+0x24]
    W32(c.esp + 0x3Cu, c.edx);  // 006B3784 mov [esp+0x3C], edx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 006B3788 movss xmm1, dword ptr [esp+0x3C]
    Push(c, c.ecx);  // 006B378E push ecx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 006B378F movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006B3795 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 006B379B movss [esp+0x4C], xmm1
    CallAt(c, R32(0x9222F0u), 0x006B37A7);  // 006B37A1 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006B37A7 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B37AA lea ecx, [esp+0x14]
    c.edi = c.eax;  // 006B37AE mov edi, eax
    W32(c.esp + 0x50u, c.esi);  // 006B37B0 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B37B9);  // 006B37B4 call 0x0011D640
    Push(c, 0x8169BCu);  // 006B37B9 push 0x8169BC
    c.ecx = c.esp + 0x18u;  // 006B37BE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B37C7);  // 006B37C2 call 0x0011EB50
    Push(c, 0x1u);  // 006B37C7 push 0x01
    Push(c, 0x0u);  // 006B37C9 push 0x00
    Push(c, 0x0u);  // 006B37CB push 0x00
    c.edx = c.esp + 0x20u;  // 006B37CD lea edx, [esp+0x20]
    W32(c.esp + 0x5Cu, 0xBu);  // 006B37D1 mov dword ptr [esp+0x5C], 0x0B
    Push(c, c.edx);  // 006B37D9 push edx
    Push(c, c.edi);  // 006B37DA push edi
    CallAt(c, R32(0x9221DCu), 0x006B37E1);  // 006B37DB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006B37E1 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B37E4 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 006B37E8 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B37F1);  // 006B37EC call 0x0011D640
    Push(c, 0x3FE00000u);  // 006B37F1 push 0x3FE00000
    CallAt(c, 0x0011E4F0, 0x006B37FB);  // 006B37F6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006B37FB add esp, 0x04
    Push(c, 0x7F7ABCu);  // 006B37FE push 0x7F7ABC
    c.ecx = c.esp + 0x18u;  // 006B3803 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B380C);  // 006B3807 call 0x0011EB50
    Push(c, 0x0u);  // 006B380C push 0x00
    Push(c, 0x0u);  // 006B380E push 0x00
    Push(c, 0x0u);  // 006B3810 push 0x00
    c.eax = c.esp + 0x20u;  // 006B3812 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006B3816 push eax
    Push(c, c.edi);  // 006B3817 push edi
    W32(c.esp + 0x64u, 0xCu);  // 006B3818 mov dword ptr [esp+0x64], 0x0C
    CallAt(c, R32(0x9221DCu), 0x006B3826);  // 006B3820 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006B3826 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B3829 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 006B382D mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B3836);  // 006B3831 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 006B3836 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006B3840);  // 006B383B call 0x0011E4F0
    c.ecx = R32(0x921FA8u);  // 006B3840 mov ecx, [0x00921FA8]
    Push(c, c.ecx);  // 006B3846 push ecx
    c.edx = c.esp + 0x44u;  // 006B3847 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006B384B push edx
    CallAt(c, R32(0x922B20u), 0x006B3852);  // 006B384C call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B3852 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 006B3854 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006B3858 mov edx, [eax+0x04]
    Push(c, 0x44960000u);  // 006B385B push 0x44960000
    c.ecx = c.esp + 0x40u;  // 006B3860 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006B3864 push ecx
    W32(c.esp + 0x48u, c.edx);  // 006B3865 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006B3869 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 006B386C push 0x40000000
    Push(c, 0x3EB33333u);  // 006B3871 push 0x3EB33333
    W32(c.esp + 0x54u, c.eax);  // 006B3876 mov [esp+0x54], eax
    CallAt(c, R32(0x922444u), 0x006B3880);  // 006B387A call [0x00922444]
    c.edx = R32(0x921F94u);  // 006B3880 mov edx, [0x00921F94]
    c.esp = c.esp + 0x1Cu;  // 006B3886 add esp, 0x1C
    Push(c, 0x800B1Cu);  // 006B3889 push 0x800B1C
    Push(c, c.ecx);  // 006B388E push ecx
    c.ecx = R32(c.edx + 0x8A0u);  // 006B388F mov ecx, [edx+0x8A0]
    c.eax = c.esp;  // 006B3895 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B3897 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006B389B mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006B38A2);  // 006B389D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006B38A2 add esp, 0x08
    Push(c, 0x7F644Cu);  // 006B38A5 push 0x7F644C
    c.ecx = c.esp + 0x14u;  // 006B38AA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B38B3);  // 006B38AE call 0x0011EB50
    c.ebx = 0xDu;  // 006B38B3 mov ebx, 0x0D
    Push(c, 0x80EAC4u);  // 006B38B8 push 0x80EAC4
    c.ecx = c.esp + 0x18u;  // 006B38BD lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebx);  // 006B38C1 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x006B38CA);  // 006B38C5 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006B38CA mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006B38D0 mov eax, [edx+0x8A0]
    c.ecx = c.esp + 0x10u;  // 006B38D6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006B38DA push ecx
    c.edx = c.esp + 0x18u;  // 006B38DB lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B38DF push edx
    Push(c, c.eax);  // 006B38E0 push eax
    W8(c.esp + 0x5Cu, uint8_t(0xEu));  // 006B38E1 mov byte ptr [esp+0x5C], 0x0E
    CallAt(c, R32(0x9224D8u), 0x006B38EC);  // 006B38E6 call [0x009224D8]
    c.esp = c.esp + 0xCu;  // 006B38EC add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 006B38EF lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006B38F3 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006B38FC);  // 006B38F7 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006B38FC lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 006B3900 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B3909);  // 006B3904 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B3909 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B3910 jz 0x006B3917
        c.eax = c.eax + 0x4u;  // 006B3912 add eax, 0x04
        goto loc_006B3919;  // 006B3915 jmp 0x006B3919
    }
    c.eax = 0u;  // 006B3917 xor eax, eax
loc_006B3919:
    c.eax = R32(c.eax);  // 006B3919 mov eax, [eax]
    c.ecx = 0xE0CAD242u;  // 006B391B mov ecx, 0xE0CAD242
    Push(c, c.ecx);  // 006B3920 push ecx
    Push(c, c.ecx);  // 006B3921 push ecx
    c.ecx = c.esp;  // 006B3922 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B3924 mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 006B3928 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x006B392F);  // 006B392A call 0x0011E570
    c.ecx = R32(0x921F94u);  // 006B392F mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x8A0u);  // 006B3935 mov edx, [ecx+0x8A0]
    Push(c, c.edx);  // 006B393B push edx
    CallAt(c, R32(0x922A40u), 0x006B3942);  // 006B393C call [0x00922A40]
    c.eax = R32(0x921F94u);  // 006B3942 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x854u);  // 006B3947 mov ecx, [eax+0x854]
    Push(c, c.ecx);  // 006B394D push ecx
    CallAt(c, R32(0x922A40u), 0x006B3954);  // 006B394E call [0x00922A40]
    c.edx = R32(0x921F94u);  // 006B3954 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x840u);  // 006B395A mov eax, [edx+0x840]
    Push(c, c.eax);  // 006B3960 push eax
    CallAt(c, R32(0x922A40u), 0x006B3967);  // 006B3961 call [0x00922A40]
    c.ecx = R32(0x921F94u);  // 006B3967 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x968u);  // 006B396D mov edx, [ecx+0x968]
    Push(c, c.edx);  // 006B3973 push edx
    CallAt(c, R32(0x922A40u), 0x006B397A);  // 006B3974 call [0x00922A40]
    c.eax = R32(0x921F94u);  // 006B397A mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006B397F add esp, 0x18
    if (c.eax != 0) {  // 006B3984 jz 0x006B398B
        c.esi = c.eax + 0x4u;  // 006B3986 lea esi, [eax+0x04]
        goto loc_006B398D;  // 006B3989 jmp 0x006B398D
    }
    c.esi = 0u;  // 006B398B xor esi, esi
loc_006B398D:
    c.eax = c.esp + 0x20u;  // 006B398D lea eax, [esp+0x20]
    Push(c, 0x815F24u);  // 006B3991 push 0x815F24
    Push(c, c.eax);  // 006B3996 push eax
    CallAt(c, 0x0011D890, 0x006B399C);  // 006B3997 call 0x0011D890
    c.ecx = R32(c.eax);  // 006B399C mov ecx, [eax]
    c.edx = R32(c.esi);  // 006B399E mov edx, [esi]
    Push(c, c.ecx);  // 006B39A0 push ecx
    Push(c, c.edx);  // 006B39A1 push edx
    CallAt(c, R32(0x9221A4u), 0x006B39A8);  // 006B39A2 call [0x009221A4]
    c.eax = R32(c.esp + 0x28u);  // 006B39A8 mov eax, [esp+0x28]
    Push(c, c.eax);  // 006B39AC push eax
    CallAt(c, R32(0x922540u), 0x006B39B3);  // 006B39AD call [0x00922540]
    c.ecx = R32(c.esp + 0x30u);  // 006B39B3 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 006B39B7 push ecx
    CallAt(c, R32(0x922540u), 0x006B39BE);  // 006B39B8 call [0x00922540]
    c.ecx = R32(c.esp + 0x60u);  // 006B39BE mov ecx, [esp+0x60]
    c.esp = c.esp + 0x18u;  // 006B39C2 add esp, 0x18
    c.edi = Pop(c);  // 006B39C5 pop edi
    c.esi = Pop(c);  // 006B39C6 pop esi
    c.ebp = Pop(c);  // 006B39C7 pop ebp
    W32(c.fs_base, c.ecx);  // 006B39C8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B39CF pop ebx
    c.esp = c.esp + 0x44u;  // 006B39D0 add esp, 0x44
    return Ret(c);  // 006B39D3 ret
}

// BroLvl_omaha_beach_LciSink_WaitNotifyLoop_6B7070 (006B7070): the texts lci_sink, sink_back, tag_back, sink_mid, tag_mid, sink_top, tag_top, sink_tower, tag_tower, sink_mast, tag_mast, sink_rail, tag_rail, sink_front, tag_front, lci_sinking, hit_mines, delete_me; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_GetArgStrings, DynArray_Resize, Scr_Free; the script interface's 0x9221C4, 0x922928, 0x92216C, 0x9224F4, 0x922540; a loop; an SEH frame
void BroLvl_omaha_beach_LciSink_WaitNotifyLoop_6B7070(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B7070 push 0xFFFFFFFF
    Push(c, 0x35E16Bu);  // 006B7072 push 0x35E16B
    c.eax = R32(c.fs_base);  // 006B7077 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B707D push eax
    W32(c.fs_base, c.esp);  // 006B707E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006B7085 sub esp, 0x2C
    Push(c, c.ebx);  // 006B7088 push ebx
    Push(c, c.ebp);  // 006B7089 push ebp
    Push(c, c.esi);  // 006B708A push esi
    Push(c, c.edi);  // 006B708B push edi
    Push(c, 0x8186DCu);  // 006B708C push 0x8186DC
    c.ecx = c.esp + 0x14u;  // 006B7091 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B709A);  // 006B7095 call 0x0011EB50
    c.ebp = 0u;  // 006B709A xor ebp, ebp
    Push(c, c.ebp);  // 006B709C push ebp
    Push(c, c.ebp);  // 006B709D push ebp
    Push(c, c.ebp);  // 006B709E push ebp
    c.eax = c.esp + 0x1Cu;  // 006B709F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B70A3 push 0xD786B4C
    Push(c, c.eax);  // 006B70A8 push eax
    W32(c.esp + 0x58u, c.ebp);  // 006B70A9 mov [esp+0x58], ebp
    CallAt(c, R32(0x9221C4u), 0x006B70B3);  // 006B70AD call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006B70B3 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006B70B6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B70B9 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006B70BD mov esi, eax
    W32(c.esp + 0x44u, c.edi);  // 006B70BF mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006B70C8);  // 006B70C3 call 0x0011D640
    Push(c, 0xCu);  // 006B70C8 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B70D0);  // 006B70CA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B70D0 add esp, 0x04
    if (c.eax != c.ebp) {  // 006B70D5 jz 0x006B70E9
        W32(c.eax, 0x7F5BA0u);  // 006B70D7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B3B20u);  // 006B70DD mov dword ptr [eax+0x04], 0x6B3B20
        W32(c.eax + 0x8u, c.esi);  // 006B70E4 mov [eax+0x08], esi
        goto loc_006B70EB;  // 006B70E7 jmp 0x006B70EB
    }
    c.eax = 0u;  // 006B70E9 xor eax, eax
loc_006B70EB:
    Push(c, c.ebp);  // 006B70EB push ebp
    Push(c, c.eax);  // 006B70EC push eax
    Push(c, c.esi);  // 006B70ED push esi
    Push(c, c.ebp);  // 006B70EE push ebp
    Push(c, c.ebp);  // 006B70EF push ebp
    Push(c, c.ebp);  // 006B70F0 push ebp
    CallAt(c, R32(0x92216Cu), 0x006B70F7);  // 006B70F1 call [0x0092216C]
    Push(c, 0x10u);  // 006B70F7 push 0x10
    CallAt(c, R32(0x922928u), 0x006B70FF);  // 006B70F9 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006B70FF add esp, 0x1C
    if (c.eax != c.ebp) {  // 006B7104 jz 0x006B711F
        W32(c.eax, 0x7F4A1Cu);  // 006B7106 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x6923E0u);  // 006B710C mov dword ptr [eax+0x04], 0x6923E0
        W32(c.eax + 0x8u, c.esi);  // 006B7113 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x186A0u);  // 006B7116 mov dword ptr [eax+0x0C], 0x186A0
        goto loc_006B7121;  // 006B711D jmp 0x006B7121
    }
    c.eax = 0u;  // 006B711F xor eax, eax
loc_006B7121:
    Push(c, c.ebp);  // 006B7121 push ebp
    Push(c, c.eax);  // 006B7122 push eax
    Push(c, c.esi);  // 006B7123 push esi
    Push(c, c.ebp);  // 006B7124 push ebp
    Push(c, c.ebp);  // 006B7125 push ebp
    Push(c, c.ebp);  // 006B7126 push ebp
    CallAt(c, R32(0x92216Cu), 0x006B712D);  // 006B7127 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B712D add esp, 0x18
    Push(c, 0x8186D0u);  // 006B7130 push 0x8186D0
    c.ecx = c.esp + 0x14u;  // 006B7135 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B713E);  // 006B7139 call 0x0011EB50
    Push(c, c.ebp);  // 006B713E push ebp
    Push(c, c.ebp);  // 006B713F push ebp
    Push(c, c.ebp);  // 006B7140 push ebp
    c.ecx = c.esp + 0x1Cu;  // 006B7141 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B7145 push 0xD786B4C
    Push(c, c.ecx);  // 006B714A push ecx
    W32(c.esp + 0x58u, 0x1u);  // 006B714B mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221C4u), 0x006B7159);  // 006B7153 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B7159 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B715C lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006B7160 mov ebx, eax
    W32(c.esp + 0x44u, c.edi);  // 006B7162 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006B716B);  // 006B7166 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006B716B mov edx, [0x00921F94]
    Push(c, 0x8174E0u);  // 006B7171 push 0x8174E0
    c.ecx = c.esp + 0x14u;  // 006B7176 lea ecx, [esp+0x14]
    W32(c.edx + 0xA6Cu, c.ebx);  // 006B717A mov [edx+0xA6C], ebx
    CallAt(c, 0x0011EB50, 0x006B7185);  // 006B7180 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006B7185 xorps xmm0, xmm0
    Push(c, c.ebp);  // 006B7188 push ebp
    c.eax = c.esp + 0x28u;  // 006B7189 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006B718D push eax
    c.ecx = c.esp + 0x38u;  // 006B718E lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006B7192 push ecx
    c.edx = c.esp + 0x1Cu;  // 006B7193 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B7197 push edx
    Push(c, c.esi);  // 006B7198 push esi
    Push(c, c.ebx);  // 006B7199 push ebx
    W32(c.esp + 0x5Cu, 0x2u);  // 006B719A mov dword ptr [esp+0x5C], 0x02
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006B71A2 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006B71A8 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006B71AE movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006B71B4 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006B71BA movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006B71C0 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9224F4u), 0x006B71CC);  // 006B71C6 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006B71CC add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006B71CF lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006B71D3 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006B71DC);  // 006B71D7 call 0x0011D640
    Push(c, 0x8186C4u);  // 006B71DC push 0x8186C4
    c.ecx = c.esp + 0x14u;  // 006B71E1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B71EA);  // 006B71E5 call 0x0011EB50
    Push(c, c.ebp);  // 006B71EA push ebp
    Push(c, c.ebp);  // 006B71EB push ebp
    Push(c, c.ebp);  // 006B71EC push ebp
    c.eax = c.esp + 0x1Cu;  // 006B71ED lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B71F1 push 0xD786B4C
    Push(c, c.eax);  // 006B71F6 push eax
    W32(c.esp + 0x58u, 0x3u);  // 006B71F7 mov dword ptr [esp+0x58], 0x03
    CallAt(c, R32(0x9221C4u), 0x006B7205);  // 006B71FF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B7205 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B7208 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006B720C mov ebx, eax
    W32(c.esp + 0x44u, c.edi);  // 006B720E mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006B7217);  // 006B7212 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006B7217 mov ecx, [0x00921F94]
    W32(c.ecx + 0x84Cu, c.ebx);  // 006B721D mov [ecx+0x84C], ebx
    Push(c, 0x8174B8u);  // 006B7223 push 0x8174B8
    c.ecx = c.esp + 0x14u;  // 006B7228 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B7231);  // 006B722C call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006B7231 xorps xmm0, xmm0
    W32(c.esp + 0x44u, 0x4u);  // 006B7234 mov dword ptr [esp+0x44], 0x04
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006B723C movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006B7242 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006B7248 movss [esp+0x38], xmm0
    Push(c, c.ebp);  // 006B724E push ebp
    c.edx = c.esp + 0x34u;  // 006B724F lea edx, [esp+0x34]
    Push(c, c.edx);  // 006B7253 push edx
    c.eax = c.esp + 0x2Cu;  // 006B7254 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006B7258 push eax
    c.ecx = c.esp + 0x1Cu;  // 006B7259 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B725D push ecx
    Push(c, c.esi);  // 006B725E push esi
    Push(c, c.ebx);  // 006B725F push ebx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006B7260 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006B7266 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006B726C movss [esp+0x44], xmm0
    CallAt(c, R32(0x9224F4u), 0x006B7278);  // 006B7272 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006B7278 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006B727B lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006B727F mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006B7288);  // 006B7283 call 0x0011D640
    Push(c, 0x8186B8u);  // 006B7288 push 0x8186B8
    c.ecx = c.esp + 0x14u;  // 006B728D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B7296);  // 006B7291 call 0x0011EB50
    Push(c, c.ebp);  // 006B7296 push ebp
    Push(c, c.ebp);  // 006B7297 push ebp
    Push(c, c.ebp);  // 006B7298 push ebp
    c.edx = c.esp + 0x1Cu;  // 006B7299 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B729D push 0xD786B4C
    Push(c, c.edx);  // 006B72A2 push edx
    W32(c.esp + 0x58u, 0x5u);  // 006B72A3 mov dword ptr [esp+0x58], 0x05
    CallAt(c, R32(0x9221C4u), 0x006B72B1);  // 006B72AB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B72B1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B72B4 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006B72B8 mov ebx, eax
    W32(c.esp + 0x44u, c.edi);  // 006B72BA mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006B72C3);  // 006B72BE call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B72C3 mov eax, [0x00921F94]
    Push(c, 0x817570u);  // 006B72C8 push 0x817570
    c.ecx = c.esp + 0x14u;  // 006B72CD lea ecx, [esp+0x14]
    W32(c.eax + 0x9E8u, c.ebx);  // 006B72D1 mov [eax+0x9E8], ebx
    CallAt(c, 0x0011EB50, 0x006B72DC);  // 006B72D7 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006B72DC xorps xmm0, xmm0
    Push(c, c.ebp);  // 006B72DF push ebp
    c.ecx = c.esp + 0x34u;  // 006B72E0 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006B72E4 push ecx
    c.edx = c.esp + 0x2Cu;  // 006B72E5 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006B72E9 push edx
    c.eax = c.esp + 0x1Cu;  // 006B72EA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006B72EE push eax
    Push(c, c.esi);  // 006B72EF push esi
    Push(c, c.ebx);  // 006B72F0 push ebx
    W32(c.esp + 0x5Cu, 0x6u);  // 006B72F1 mov dword ptr [esp+0x5C], 0x06
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006B72F9 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006B72FF movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006B7305 movss [esp+0x50], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006B730B movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006B7311 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006B7317 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9224F4u), 0x006B7323);  // 006B731D call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006B7323 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006B7326 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006B732A mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006B7333);  // 006B732E call 0x0011D640
    Push(c, 0x8186ACu);  // 006B7333 push 0x8186AC
    c.ecx = c.esp + 0x14u;  // 006B7338 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B7341);  // 006B733C call 0x0011EB50
    Push(c, c.ebp);  // 006B7341 push ebp
    Push(c, c.ebp);  // 006B7342 push ebp
    Push(c, c.ebp);  // 006B7343 push ebp
    c.ecx = c.esp + 0x1Cu;  // 006B7344 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B7348 push 0xD786B4C
    Push(c, c.ecx);  // 006B734D push ecx
    W32(c.esp + 0x58u, 0x7u);  // 006B734E mov dword ptr [esp+0x58], 0x07
    CallAt(c, R32(0x9221C4u), 0x006B735C);  // 006B7356 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B735C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B735F lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006B7363 mov ebx, eax
    W32(c.esp + 0x44u, c.edi);  // 006B7365 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006B736E);  // 006B7369 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006B736E mov edx, [0x00921F94]
    W32(c.edx + 0x9ACu, c.ebx);  // 006B7374 mov [edx+0x9AC], ebx
    Push(c, 0x81752Cu);  // 006B737A push 0x81752C
    c.ecx = c.esp + 0x14u;  // 006B737F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B7388);  // 006B7383 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006B7388 xorps xmm0, xmm0
    Push(c, c.ebp);  // 006B738B push ebp
    c.eax = c.esp + 0x34u;  // 006B738C lea eax, [esp+0x34]
    Push(c, c.eax);  // 006B7390 push eax
    c.ecx = c.esp + 0x2Cu;  // 006B7391 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006B7395 push ecx
    c.edx = c.esp + 0x1Cu;  // 006B7396 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B739A push edx
    Push(c, c.esi);  // 006B739B push esi
    Push(c, c.ebx);  // 006B739C push ebx
    W32(c.esp + 0x5Cu, 0x8u);  // 006B739D mov dword ptr [esp+0x5C], 0x08
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006B73A5 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006B73AB movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006B73B1 movss [esp+0x50], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006B73B7 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006B73BD movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006B73C3 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9224F4u), 0x006B73CF);  // 006B73C9 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006B73CF add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006B73D2 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006B73D6 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006B73DF);  // 006B73DA call 0x0011D640
    Push(c, 0x8186A0u);  // 006B73DF push 0x8186A0
    c.ecx = c.esp + 0x14u;  // 006B73E4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B73ED);  // 006B73E8 call 0x0011EB50
    Push(c, c.ebp);  // 006B73ED push ebp
    Push(c, c.ebp);  // 006B73EE push ebp
    Push(c, c.ebp);  // 006B73EF push ebp
    c.eax = c.esp + 0x1Cu;  // 006B73F0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B73F4 push 0xD786B4C
    Push(c, c.eax);  // 006B73F9 push eax
    W32(c.esp + 0x58u, 0x9u);  // 006B73FA mov dword ptr [esp+0x58], 0x09
    CallAt(c, R32(0x9221C4u), 0x006B7408);  // 006B7402 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B7408 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B740B lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006B740F mov ebx, eax
    W32(c.esp + 0x44u, c.edi);  // 006B7411 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006B741A);  // 006B7415 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006B741A mov ecx, [0x00921F94]
    W32(c.ecx + 0xA04u, c.ebx);  // 006B7420 mov [ecx+0xA04], ebx
    Push(c, 0x81754Cu);  // 006B7426 push 0x81754C
    c.ecx = c.esp + 0x14u;  // 006B742B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B7434);  // 006B742F call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006B7434 xorps xmm0, xmm0
    Push(c, c.ebp);  // 006B7437 push ebp
    c.edx = c.esp + 0x34u;  // 006B7438 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006B743C push edx
    c.eax = c.esp + 0x2Cu;  // 006B743D lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006B7441 push eax
    c.ecx = c.esp + 0x1Cu;  // 006B7442 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B7446 push ecx
    Push(c, c.esi);  // 006B7447 push esi
    Push(c, c.ebx);  // 006B7448 push ebx
    W32(c.esp + 0x5Cu, 0xAu);  // 006B7449 mov dword ptr [esp+0x5C], 0x0A
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006B7451 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006B7457 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006B745D movss [esp+0x50], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006B7463 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006B7469 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006B746F movss [esp+0x44], xmm0
    CallAt(c, R32(0x9224F4u), 0x006B747B);  // 006B7475 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006B747B add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006B747E lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006B7482 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006B748B);  // 006B7486 call 0x0011D640
    Push(c, 0x818694u);  // 006B748B push 0x818694
    c.ecx = c.esp + 0x14u;  // 006B7490 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B7499);  // 006B7494 call 0x0011EB50
    Push(c, c.ebp);  // 006B7499 push ebp
    Push(c, c.ebp);  // 006B749A push ebp
    Push(c, c.ebp);  // 006B749B push ebp
    W32(c.esp + 0x50u, 0xBu);  // 006B749C mov dword ptr [esp+0x50], 0x0B
    Push(c, 0xD786B4Cu);  // 006B74A4 push 0xD786B4C
    c.edx = c.esp + 0x20u;  // 006B74A9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006B74AD push edx
    CallAt(c, R32(0x9221C4u), 0x006B74B4);  // 006B74AE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B74B4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B74B7 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006B74BB mov ebx, eax
    W32(c.esp + 0x44u, c.edi);  // 006B74BD mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006B74C6);  // 006B74C1 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B74C6 mov eax, [0x00921F94]
    Push(c, 0x81750Cu);  // 006B74CB push 0x81750C
    c.ecx = c.esp + 0x14u;  // 006B74D0 lea ecx, [esp+0x14]
    W32(c.eax + 0xA58u, c.ebx);  // 006B74D4 mov [eax+0xA58], ebx
    CallAt(c, 0x0011EB50, 0x006B74DF);  // 006B74DA call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006B74DF xorps xmm0, xmm0
    Push(c, c.ebp);  // 006B74E2 push ebp
    c.ecx = c.esp + 0x34u;  // 006B74E3 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006B74E7 push ecx
    c.edx = c.esp + 0x2Cu;  // 006B74E8 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006B74EC push edx
    c.eax = c.esp + 0x1Cu;  // 006B74ED lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006B74F1 push eax
    Push(c, c.esi);  // 006B74F2 push esi
    Push(c, c.ebx);  // 006B74F3 push ebx
    W32(c.esp + 0x5Cu, 0xCu);  // 006B74F4 mov dword ptr [esp+0x5C], 0x0C
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006B74FC movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006B7502 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006B7508 movss [esp+0x50], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006B750E movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006B7514 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006B751A movss [esp+0x44], xmm0
    CallAt(c, R32(0x9224F4u), 0x006B7526);  // 006B7520 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006B7526 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006B7529 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006B752D mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006B7536);  // 006B7531 call 0x0011D640
    Push(c, 0x818688u);  // 006B7536 push 0x818688
    c.ecx = c.esp + 0x14u;  // 006B753B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B7544);  // 006B753F call 0x0011EB50
    Push(c, c.ebp);  // 006B7544 push ebp
    Push(c, c.ebp);  // 006B7545 push ebp
    Push(c, c.ebp);  // 006B7546 push ebp
    c.ecx = c.esp + 0x1Cu;  // 006B7547 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B754B push 0xD786B4C
    Push(c, c.ecx);  // 006B7550 push ecx
    W32(c.esp + 0x58u, 0xDu);  // 006B7551 mov dword ptr [esp+0x58], 0x0D
    CallAt(c, R32(0x9221C4u), 0x006B755F);  // 006B7559 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B755F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B7562 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006B7566 mov ebx, eax
    W32(c.esp + 0x44u, c.edi);  // 006B7568 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006B7571);  // 006B756C call 0x0011D640
    c.edx = R32(0x921F94u);  // 006B7571 mov edx, [0x00921F94]
    Push(c, 0x817474u);  // 006B7577 push 0x817474
    c.ecx = c.esp + 0x14u;  // 006B757C lea ecx, [esp+0x14]
    W32(c.edx + 0x894u, c.ebx);  // 006B7580 mov [edx+0x894], ebx
    CallAt(c, 0x0011EB50, 0x006B758B);  // 006B7586 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006B758B xorps xmm0, xmm0
    Push(c, c.ebp);  // 006B758E push ebp
    c.eax = c.esp + 0x34u;  // 006B758F lea eax, [esp+0x34]
    Push(c, c.eax);  // 006B7593 push eax
    c.ecx = c.esp + 0x2Cu;  // 006B7594 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006B7598 push ecx
    c.edx = c.esp + 0x1Cu;  // 006B7599 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B759D push edx
    Push(c, c.esi);  // 006B759E push esi
    Push(c, c.ebx);  // 006B759F push ebx
    W32(c.esp + 0x5Cu, 0xEu);  // 006B75A0 mov dword ptr [esp+0x5C], 0x0E
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006B75A8 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006B75AE movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006B75B4 movss [esp+0x50], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006B75BA movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006B75C0 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006B75C6 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9224F4u), 0x006B75D2);  // 006B75CC call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006B75D2 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006B75D5 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006B75D9 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006B75E2);  // 006B75DD call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B75E2 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B75E9 jz 0x006B75F0
        c.ecx = c.eax + 0x4u;  // 006B75EB lea ecx, [eax+0x04]
        goto loc_006B75F2;  // 006B75EE jmp 0x006B75F2
    }
    c.ecx = 0u;  // 006B75F0 xor ecx, ecx
loc_006B75F2:
    Push(c, 0x815FB0u);  // 006B75F2 push 0x815FB0
    Push(c, c.ecx);  // 006B75F7 push ecx
    c.ecx = R32(c.ecx);  // 006B75F8 mov ecx, [ecx]
    c.eax = c.esp;  // 006B75FA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006B75FC mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006B7600 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006B7607);  // 006B7602 call 0x0011E750
    Push(c, 0xCu);  // 006B7607 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B760F);  // 006B7609 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 006B760F add esp, 0x0C
    if (c.eax != c.ebp) {  // 006B7614 jz 0x006B7628
        W32(c.eax, 0x7F5BA0u);  // 006B7616 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B39E0u);  // 006B761C mov dword ptr [eax+0x04], 0x6B39E0
        W32(c.eax + 0x8u, c.esi);  // 006B7623 mov [eax+0x08], esi
        goto loc_006B762A;  // 006B7626 jmp 0x006B762A
    }
    c.eax = 0u;  // 006B7628 xor eax, eax
loc_006B762A:
    Push(c, c.ebp);  // 006B762A push ebp
    Push(c, c.eax);  // 006B762B push eax
    Push(c, c.esi);  // 006B762C push esi
    Push(c, c.ebp);  // 006B762D push ebp
    Push(c, c.ebp);  // 006B762E push ebp
    Push(c, c.ebp);  // 006B762F push ebp
    CallAt(c, R32(0x92216Cu), 0x006B7636);  // 006B7630 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006B7636 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006B763B add esp, 0x18
    if (c.eax != c.ebp) {  // 006B7640 jz 0x006B7647
        c.ecx = c.eax + 0x4u;  // 006B7642 lea ecx, [eax+0x04]
        goto loc_006B7649;  // 006B7645 jmp 0x006B7649
    }
    c.ecx = 0u;  // 006B7647 xor ecx, ecx
loc_006B7649:
    c.edx = R32(c.ecx);  // 006B7649 mov edx, [ecx]
    Push(c, 0x81694Cu);  // 006B764B push 0x81694C
    Push(c, c.ecx);  // 006B7650 push ecx
    c.eax = c.esp;  // 006B7651 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006B7653 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 006B7657 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006B765E);  // 006B7659 call 0x0011E750
    Push(c, c.esi);  // 006B765E push esi
    CallAt(c, R32(0x922540u), 0x006B7665);  // 006B765F call [0x00922540]
    c.esp = c.esp + 0xCu;  // 006B7665 add esp, 0x0C
    W32(c.esp + 0x18u, c.ebp);  // 006B7668 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 006B766C mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 006B7670 mov [esp+0x20], ebp
    c.ebx = 0xFu;  // 006B7674 mov ebx, 0x0F
    Push(c, 0x817578u);  // 006B7679 push 0x817578
    c.ecx = c.esp + 0x18u;  // 006B767E lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebx);  // 006B7682 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x006B768B);  // 006B7686 call 0x0011EB50
    Push(c, c.ebp);  // 006B768B push ebp
    c.ecx = c.esp + 0x1Cu;  // 006B768C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B7690 push ecx
    c.eax = 0xD786B4Cu;  // 006B7691 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B7696 push eax
    c.edx = c.esp + 0x20u;  // 006B7697 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006B769B push edx
    W8(c.esp + 0x54u, uint8_t(0x10u));  // 006B769C mov byte ptr [esp+0x54], 0x10
    CallAt(c, 0x0011F5D0, 0x006B76A6);  // 006B76A1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B76A6 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006B76A9 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006B76AD mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x006B76B6);  // 006B76B1 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 006B76B6 mov eax, [esp+0x20]
    c.ecx = 0u;  // 006B76BA xor ecx, ecx
    c.esi = 0u;  // 006B76BC xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 006B76C0 setnle cl
    if (c.ecx == c.ebp) goto loc_006B7708;  // 006B76C5 jz 0x006B7708
loc_006B76C7:
    if (c.esi < c.eax) {  // 006B76C9 jnb 0x006B76D4
        c.eax = R32(c.esp + 0x18u);  // 006B76CB mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 006B76CF lea eax, [eax+esi*4]
        goto loc_006B76EC;  // 006B76D2 jmp 0x006B76EC
    }
    c.eax = c.esi + 0x1u;  // 006B76D4 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006B76D7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006B76DA push ecx
    Push(c, c.eax);  // 006B76DB push eax
    c.ecx = c.esp + 0x20u;  // 006B76DC lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006B76E5);  // 006B76E0 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 006B76E5 mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 006B76E9 lea eax, [edx+esi*4]
loc_006B76EC:
    c.eax = R32(c.eax);  // 006B76EC mov eax, [eax]
    Push(c, c.eax);  // 006B76EE push eax
    CallAt(c, R32(0x922540u), 0x006B76F5);  // 006B76EF call [0x00922540]
    c.eax = R32(c.esp + 0x24u);  // 006B76F5 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006B76F9 add esp, 0x04
    c.esi = c.esi + 1u;  // 006B76FC inc esi
    c.ecx = 0u;  // 006B76FD xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006B7701 setl cl
    if (c.ecx != c.ebp) goto loc_006B76C7;  // 006B7706 jnz 0x006B76C7
loc_006B7708:
    c.eax = R32(c.esp + 0x18u);  // 006B7708 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x44u, c.edi);  // 006B770E mov [esp+0x44], edi
    if (ua != ub) {  // 006B7712 jz 0x006B771D
        Push(c, c.eax);  // 006B7714 push eax
        CallAt(c, 0x002F5E10, 0x006B771A);  // 006B7715 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B771A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 006B771D mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 006B7721 pop edi
    c.esi = Pop(c);  // 006B7722 pop esi
    c.ebp = Pop(c);  // 006B7723 pop ebp
    W32(c.fs_base, c.ecx);  // 006B7724 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B772B pop ebx
    c.esp = c.esp + 0x38u;  // 006B772C add esp, 0x38
    return Ret(c);  // 006B772F ret
}

// BroLvl_omaha_beach_SkipToHigginsFloaters_WaitLoop_6BA9B0 (006BA9B0): the texts lci, skipto, higgin, floater, lci_sinking; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrValue_GetString22D8, ScriptString_Equals, Scr_Wait, Scr_Free, Scr_HashName; the script interface's 0x9223A4, 0x922928, 0x92216C, 0x922B94, 0x9221A4; a loop; an SEH frame
void BroLvl_omaha_beach_SkipToHigginsFloaters_WaitLoop_6BA9B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006BA9B0 push 0xFFFFFFFF
    Push(c, 0x35E4EFu);  // 006BA9B2 push 0x35E4EF
    c.eax = R32(c.fs_base);  // 006BA9B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006BA9BD push eax
    W32(c.fs_base, c.esp);  // 006BA9BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 006BA9C5 sub esp, 0x30
    Push(c, c.ebx);  // 006BA9C8 push ebx
    Push(c, c.ebp);  // 006BA9C9 push ebp
    Push(c, c.esi);  // 006BA9CA push esi
    Push(c, c.edi);  // 006BA9CB push edi
    c.edi = 0u;  // 006BA9CC xor edi, edi
    W32(c.esp + 0x18u, c.edi);  // 006BA9CE mov [esp+0x18], edi
    W32(c.esp + 0x28u, c.edi);  // 006BA9D2 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 006BA9D6 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 006BA9DA mov [esp+0x30], edi
    Push(c, 0x817600u);  // 006BA9DE push 0x817600
    c.ecx = c.esp + 0x18u;  // 006BA9E3 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.edi);  // 006BA9E7 mov [esp+0x4C], edi
    CallAt(c, 0x0011EB50, 0x006BA9F0);  // 006BA9EB call 0x0011EB50
    Push(c, c.edi);  // 006BA9F0 push edi
    c.ecx = c.esp + 0x2Cu;  // 006BA9F1 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006BA9F5 push ecx
    c.eax = 0xD786B4Cu;  // 006BA9F6 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006BA9FB push eax
    c.edx = c.esp + 0x20u;  // 006BA9FC lea edx, [esp+0x20]
    Push(c, c.edx);  // 006BAA00 push edx
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 006BAA01 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011F5D0, 0x006BAA0B);  // 006BAA06 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006BAA0B add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006BAA0E lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 006BAA12 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x006BAA1C);  // 006BAA17 call 0x0011D640
    c.edx = R32(c.esp + 0x30u);  // 006BAA1C mov edx, [esp+0x30]
    c.eax = 0u;  // 006BAA20 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.edi)) ? 1u : 0u);  // 006BAA24 setnle al
    if (c.eax == c.edi) goto loc_006BABE6;  // 006BAA29 jz 0x006BABE6
    c.ebp = 0u;  // 006BAA2F xor ebp, ebp
    c.esi = 0x1u;  // 006BAA31 mov esi, 0x01
    goto loc_006BAA40;  // 006BAA36 jmp 0x006BAA40
loc_006BAA40:
    Push(c, 0x817600u);  // 006BAA40 push 0x817600
    c.ecx = c.esp + 0x18u;  // 006BAA45 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006BAA4E);  // 006BAA49 call 0x0011EB50
    c.eax = R32(c.esp + 0x30u);  // 006BAA4E mov eax, [esp+0x30]
    c.ebx = c.esi - 0x1u;  // 006BAA52 lea ebx, [esi-0x01]
    ua = c.ebx; ub = c.eax;
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 006BAA57 mov byte ptr [esp+0x48], 0x02
    if (ua >= ub) {  // 006BAA5C jb 0x006BAA6C
        c.eax = c.esi + 0x3u;  // 006BAA5E lea eax, [esi+0x03]
        Push(c, c.eax);  // 006BAA61 push eax
        Push(c, c.esi);  // 006BAA62 push esi
        c.ecx = c.esp + 0x30u;  // 006BAA63 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006BAA6C);  // 006BAA67 call 0x00015A90
    }
    c.ecx = c.esp + 0x14u;  // 006BAA6C lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 006BAA70 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x006BAA7A);  // 006BAA75 call 0x0011D640
    if (c.ebx < R32(c.esp + 0x30u)) {  // 006BAA7E jnb 0x006BAA89
        c.ecx = R32(c.esp + 0x28u);  // 006BAA80 mov ecx, [esp+0x28]
        c.eax = c.ecx + c.ebp * 1;  // 006BAA84 lea eax, [ecx+ebp*1]
        goto loc_006BAA9D;  // 006BAA87 jmp 0x006BAA9D
    }
    c.edx = c.esi + 0x3u;  // 006BAA89 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BAA8C push edx
    Push(c, c.esi);  // 006BAA8D push esi
    c.ecx = c.esp + 0x30u;  // 006BAA8E lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006BAA97);  // 006BAA92 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006BAA97 mov eax, [esp+0x28]
    c.eax = c.eax + c.ebp;  // 006BAA9B add eax, ebp
loc_006BAA9D:
    c.eax = R32(c.eax);  // 006BAA9D mov eax, [eax]
    Push(c, c.edi);  // 006BAA9F push edi
    Push(c, 0x1u);  // 006BAAA0 push 0x01
    Push(c, c.eax);  // 006BAAA2 push eax
    CallAt(c, R32(0x9223A4u), 0x006BAAA9);  // 006BAAA3 call [0x009223A4]
    c.eax = R32(c.esp + 0x3Cu);  // 006BAAA9 mov eax, [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 006BAAAD add esp, 0x0C
    if (c.ebx < c.eax) {  // 006BAAB2 jnb 0x006BAABD
        c.ecx = R32(c.esp + 0x28u);  // 006BAAB4 mov ecx, [esp+0x28]
        c.eax = c.ecx + c.ebp * 1;  // 006BAAB8 lea eax, [ecx+ebp*1]
        goto loc_006BAAD1;  // 006BAABB jmp 0x006BAAD1
    }
    c.edx = c.esi + 0x3u;  // 006BAABD lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BAAC0 push edx
    Push(c, c.esi);  // 006BAAC1 push esi
    c.ecx = c.esp + 0x30u;  // 006BAAC2 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006BAACB);  // 006BAAC6 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006BAACB mov eax, [esp+0x28]
    c.eax = c.eax + c.ebp;  // 006BAACF add eax, ebp
loc_006BAAD1:
    c.edi = R32(c.eax);  // 006BAAD1 mov edi, [eax]
    Push(c, 0xCu);  // 006BAAD3 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BAADB);  // 006BAAD5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BAADB add esp, 0x04
    if (c.eax != 0) {  // 006BAAE0 jz 0x006BAAF4
        W32(c.eax, 0x7F5BA0u);  // 006BAAE2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B3B20u);  // 006BAAE8 mov dword ptr [eax+0x04], 0x6B3B20
        W32(c.eax + 0x8u, c.edi);  // 006BAAEF mov [eax+0x08], edi
        goto loc_006BAAF6;  // 006BAAF2 jmp 0x006BAAF6
    }
    c.eax = 0u;  // 006BAAF4 xor eax, eax
loc_006BAAF6:
    Push(c, 0x0u);  // 006BAAF6 push 0x00
    Push(c, c.eax);  // 006BAAF8 push eax
    Push(c, c.edi);  // 006BAAF9 push edi
    Push(c, 0x0u);  // 006BAAFA push 0x00
    Push(c, 0x0u);  // 006BAAFC push 0x00
    Push(c, 0x0u);  // 006BAAFE push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BAB06);  // 006BAB00 call [0x0092216C]
    c.eax = R32(c.esp + 0x48u);  // 006BAB06 mov eax, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 006BAB0A add esp, 0x18
    if (c.ebx < c.eax) {  // 006BAB0F jnb 0x006BAB1A
        c.ecx = R32(c.esp + 0x28u);  // 006BAB11 mov ecx, [esp+0x28]
        c.eax = c.ecx + c.ebp * 1;  // 006BAB15 lea eax, [ecx+ebp*1]
        goto loc_006BAB2E;  // 006BAB18 jmp 0x006BAB2E
    }
    c.edx = c.esi + 0x3u;  // 006BAB1A lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BAB1D push edx
    Push(c, c.esi);  // 006BAB1E push esi
    c.ecx = c.esp + 0x30u;  // 006BAB1F lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006BAB28);  // 006BAB23 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006BAB28 mov eax, [esp+0x28]
    c.eax = c.eax + c.ebp;  // 006BAB2C add eax, ebp
loc_006BAB2E:
    c.edi = R32(c.eax);  // 006BAB2E mov edi, [eax]
    Push(c, 0xCu);  // 006BAB30 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BAB38);  // 006BAB32 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BAB38 add esp, 0x04
    if (c.eax != 0) {  // 006BAB3D jz 0x006BAB51
        W32(c.eax, 0x7F5BA0u);  // 006BAB3F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B3E70u);  // 006BAB45 mov dword ptr [eax+0x04], 0x6B3E70
        W32(c.eax + 0x8u, c.edi);  // 006BAB4C mov [eax+0x08], edi
        goto loc_006BAB53;  // 006BAB4F jmp 0x006BAB53
    }
    c.eax = 0u;  // 006BAB51 xor eax, eax
loc_006BAB53:
    Push(c, 0x0u);  // 006BAB53 push 0x00
    Push(c, c.eax);  // 006BAB55 push eax
    Push(c, c.edi);  // 006BAB56 push edi
    Push(c, 0x0u);  // 006BAB57 push 0x00
    Push(c, 0x0u);  // 006BAB59 push 0x00
    Push(c, 0x0u);  // 006BAB5B push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BAB63);  // 006BAB5D call [0x0092216C]
    c.eax = R32(c.esp + 0x48u);  // 006BAB63 mov eax, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 006BAB67 add esp, 0x18
    if (c.ebx < c.eax) {  // 006BAB6C jnb 0x006BAB77
        c.ecx = R32(c.esp + 0x28u);  // 006BAB6E mov ecx, [esp+0x28]
        c.eax = c.ecx + c.ebp * 1;  // 006BAB72 lea eax, [ecx+ebp*1]
        goto loc_006BAB8B;  // 006BAB75 jmp 0x006BAB8B
    }
    c.edx = c.esi + 0x3u;  // 006BAB77 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BAB7A push edx
    Push(c, c.esi);  // 006BAB7B push esi
    c.ecx = c.esp + 0x30u;  // 006BAB7C lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006BAB85);  // 006BAB80 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006BAB85 mov eax, [esp+0x28]
    c.eax = c.eax + c.ebp;  // 006BAB89 add eax, ebp
loc_006BAB8B:
    c.edi = R32(c.eax);  // 006BAB8B mov edi, [eax]
    Push(c, 0x10u);  // 006BAB8D push 0x10
    CallAt(c, R32(0x922928u), 0x006BAB95);  // 006BAB8F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BAB95 add esp, 0x04
    if (c.eax != 0) {  // 006BAB9A jz 0x006BABB5
        W32(c.eax, 0x7F4A1Cu);  // 006BAB9C mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x6923E0u);  // 006BABA2 mov dword ptr [eax+0x04], 0x6923E0
        W32(c.eax + 0x8u, c.edi);  // 006BABA9 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x186A0u);  // 006BABAC mov dword ptr [eax+0x0C], 0x186A0
        goto loc_006BABB7;  // 006BABB3 jmp 0x006BABB7
    }
    c.eax = 0u;  // 006BABB5 xor eax, eax
loc_006BABB7:
    Push(c, 0x0u);  // 006BABB7 push 0x00
    Push(c, c.eax);  // 006BABB9 push eax
    Push(c, c.edi);  // 006BABBA push edi
    Push(c, 0x0u);  // 006BABBB push 0x00
    Push(c, 0x0u);  // 006BABBD push 0x00
    Push(c, 0x0u);  // 006BABBF push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BABC7);  // 006BABC1 call [0x0092216C]
    c.edx = R32(c.esp + 0x48u);  // 006BABC7 mov edx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 006BABCB add esp, 0x18
    c.esi = c.esi + 1u;  // 006BABCE inc esi
    c.eax = 0u;  // 006BABCF xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 006BABD1 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 006BABD4 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 006BABD9 setl al
    c.edi = 0u;  // 006BABDC xor edi, edi
    if (c.eax != 0) goto loc_006BAA40;  // 006BABE0 jnz 0x006BAA40
loc_006BABE6:
    c.edx = R32(0x921F94u);  // 006BABE6 mov edx, [0x00921F94]
    if (R32(c.edx + 0x844u) != c.edi) goto loc_006BAC26;  // 006BABF2 jnz 0x006BAC26
    c.eax = c.esp + 0x14u;  // 006BABF4 lea eax, [esp+0x14]
    Push(c, 0x7F4CCCu);  // 006BABF8 push 0x7F4CCC
    Push(c, c.eax);  // 006BABFD push eax
    CallAt(c, 0x0011A6B0, 0x006BAC03);  // 006BABFE call 0x0011A6B0
    Push(c, 0x82E098u);  // 006BAC03 push 0x82E098
    Push(c, c.eax);  // 006BAC08 push eax
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 006BAC09 mov byte ptr [esp+0x58], 0x03
    W32(c.esp + 0x28u, 0x1u);  // 006BAC0E mov dword ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D7C0, 0x006BAC1B);  // 006BAC16 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006BAC1B add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_006BAC26;  // 006BAC20 jz 0x006BAC26
    SetLow8(c.ebx, 0x1u);  // 006BAC22 mov bl, 0x01
    goto loc_006BAC28;  // 006BAC24 jmp 0x006BAC28
loc_006BAC26:
    SetLow8(c.ebx, 0u);  // 006BAC26 xor bl, bl
loc_006BAC28:
    ua = uint32_t(R8(c.esp + 0x18u)); ub = 0x1u;
    W32(c.esp + 0x48u, c.edi);  // 006BAC2D mov [esp+0x48], edi
    if ((ua & ub) != 0) {  // 006BAC31 jz 0x006BAC3C
        c.ecx = c.esp + 0x14u;  // 006BAC33 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x006BAC3C);  // 006BAC37 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_006BAEB1;  // 006BAC3E jz 0x006BAEB1
    W32(c.esp + 0x1Cu, c.edi);  // 006BAC44 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 006BAC48 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 006BAC4C mov [esp+0x24], edi
    Push(c, 0x8175B0u);  // 006BAC50 push 0x8175B0
    c.ecx = c.esp + 0x1Cu;  // 006BAC55 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 006BAC59 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011EB50, 0x006BAC63);  // 006BAC5E call 0x0011EB50
    Push(c, c.edi);  // 006BAC63 push edi
    c.ecx = c.esp + 0x20u;  // 006BAC64 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006BAC68 push ecx
    c.eax = 0xD786B4Cu;  // 006BAC69 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006BAC6E push eax
    c.edx = c.esp + 0x24u;  // 006BAC6F lea edx, [esp+0x24]
    Push(c, c.edx);  // 006BAC73 push edx
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 006BAC74 mov byte ptr [esp+0x58], 0x05
    CallAt(c, 0x0011F5D0, 0x006BAC7E);  // 006BAC79 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006BAC7E add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006BAC81 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 006BAC85 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011D640, 0x006BAC8F);  // 006BAC8A call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 006BAC8F mov ecx, [esp+0x24]
    c.eax = 0u;  // 006BAC93 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 006BAC97 setnle al
    if (c.eax == c.edi) goto loc_006BAE4D;  // 006BAC9C jz 0x006BAE4D
    c.ebp = 0u;  // 006BACA2 xor ebp, ebp
    c.esi = 0x1u;  // 006BACA4 mov esi, 0x01
    c.esp = c.esp;  // 006BACA9 lea esp, [esp]
loc_006BACB0:
    c.ebx = c.esi - 0x1u;  // 006BACB0 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006BACB5 jnb 0x006BACBF
        c.eax = R32(c.esp + 0x1Cu);  // 006BACB7 mov eax, [esp+0x1C]
        c.eax = c.eax + c.ebp;  // 006BACBB add eax, ebp
        goto loc_006BACD4;  // 006BACBD jmp 0x006BACD4
    }
    c.ecx = c.esi + 0x3u;  // 006BACBF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006BACC2 push ecx
    Push(c, c.esi);  // 006BACC3 push esi
    c.ecx = c.esp + 0x24u;  // 006BACC4 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BACCD);  // 006BACC8 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 006BACCD mov edx, [esp+0x1C]
    c.eax = c.edx + c.ebp * 1;  // 006BACD1 lea eax, [edx+ebp*1]
loc_006BACD4:
    c.eax = R32(c.eax);  // 006BACD4 mov eax, [eax]
    Push(c, 0x186A0u);  // 006BACD6 push 0x186A0
    Push(c, c.eax);  // 006BACDB push eax
    CallAt(c, R32(0x922B94u), 0x006BACE2);  // 006BACDC call [0x00922B94]
    c.eax = R32(c.esp + 0x2Cu);  // 006BACE2 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 006BACE6 add esp, 0x08
    if (c.ebx < c.eax) {  // 006BACEB jnb 0x006BACF6
        c.ecx = R32(c.esp + 0x1Cu);  // 006BACED mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.ebp * 1;  // 006BACF1 lea eax, [ecx+ebp*1]
        goto loc_006BAD0A;  // 006BACF4 jmp 0x006BAD0A
    }
    c.edx = c.esi + 0x3u;  // 006BACF6 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BACF9 push edx
    Push(c, c.esi);  // 006BACFA push esi
    c.ecx = c.esp + 0x24u;  // 006BACFB lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BAD04);  // 006BACFF call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006BAD04 mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebp;  // 006BAD08 add eax, ebp
loc_006BAD0A:
    c.eax = R32(c.eax);  // 006BAD0A mov eax, [eax]
    Push(c, 0xFFFFFFDCu);  // 006BAD0C push 0xFFFFFFDC
    Push(c, 0x1u);  // 006BAD0E push 0x01
    Push(c, c.eax);  // 006BAD10 push eax
    CallAt(c, R32(0x9223A4u), 0x006BAD17);  // 006BAD11 call [0x009223A4]
    c.eax = R32(c.esp + 0x30u);  // 006BAD17 mov eax, [esp+0x30]
    c.esp = c.esp + 0xCu;  // 006BAD1B add esp, 0x0C
    if (c.ebx < c.eax) {  // 006BAD20 jnb 0x006BAD2B
        c.ecx = R32(c.esp + 0x1Cu);  // 006BAD22 mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.ebp * 1;  // 006BAD26 lea eax, [ecx+ebp*1]
        goto loc_006BAD3F;  // 006BAD29 jmp 0x006BAD3F
    }
    c.edx = c.esi + 0x3u;  // 006BAD2B lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BAD2E push edx
    Push(c, c.esi);  // 006BAD2F push esi
    c.ecx = c.esp + 0x24u;  // 006BAD30 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BAD39);  // 006BAD34 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006BAD39 mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebp;  // 006BAD3D add eax, ebp
loc_006BAD3F:
    c.edi = R32(c.eax);  // 006BAD3F mov edi, [eax]
    Push(c, 0xCu);  // 006BAD41 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BAD49);  // 006BAD43 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BAD49 add esp, 0x04
    if (c.eax != 0) {  // 006BAD4E jz 0x006BAD62
        W32(c.eax, 0x7F5BA0u);  // 006BAD50 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6BA6A0u);  // 006BAD56 mov dword ptr [eax+0x04], 0x6BA6A0
        W32(c.eax + 0x8u, c.edi);  // 006BAD5D mov [eax+0x08], edi
        goto loc_006BAD64;  // 006BAD60 jmp 0x006BAD64
    }
    c.eax = 0u;  // 006BAD62 xor eax, eax
loc_006BAD64:
    Push(c, 0x0u);  // 006BAD64 push 0x00
    Push(c, c.eax);  // 006BAD66 push eax
    Push(c, c.edi);  // 006BAD67 push edi
    Push(c, 0x0u);  // 006BAD68 push 0x00
    Push(c, 0x0u);  // 006BAD6A push 0x00
    Push(c, 0x0u);  // 006BAD6C push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BAD74);  // 006BAD6E call [0x0092216C]
    c.eax = R32(c.esp + 0x3Cu);  // 006BAD74 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 006BAD78 add esp, 0x18
    if (c.ebx < c.eax) {  // 006BAD7D jnb 0x006BAD88
        c.ecx = R32(c.esp + 0x1Cu);  // 006BAD7F mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.ebp * 1;  // 006BAD83 lea eax, [ecx+ebp*1]
        goto loc_006BAD9C;  // 006BAD86 jmp 0x006BAD9C
    }
    c.edx = c.esi + 0x3u;  // 006BAD88 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BAD8B push edx
    Push(c, c.esi);  // 006BAD8C push esi
    c.ecx = c.esp + 0x24u;  // 006BAD8D lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BAD96);  // 006BAD91 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006BAD96 mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebp;  // 006BAD9A add eax, ebp
loc_006BAD9C:
    c.edi = R32(c.eax);  // 006BAD9C mov edi, [eax]
    Push(c, 0xCu);  // 006BAD9E push 0x0C
    CallAt(c, R32(0x922928u), 0x006BADA6);  // 006BADA0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BADA6 add esp, 0x04
    if (c.eax != 0) {  // 006BADAB jz 0x006BADBF
        W32(c.eax, 0x7F5BA0u);  // 006BADAD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B3B20u);  // 006BADB3 mov dword ptr [eax+0x04], 0x6B3B20
        W32(c.eax + 0x8u, c.edi);  // 006BADBA mov [eax+0x08], edi
        goto loc_006BADC1;  // 006BADBD jmp 0x006BADC1
    }
    c.eax = 0u;  // 006BADBF xor eax, eax
loc_006BADC1:
    Push(c, 0x0u);  // 006BADC1 push 0x00
    Push(c, c.eax);  // 006BADC3 push eax
    Push(c, c.edi);  // 006BADC4 push edi
    Push(c, 0x0u);  // 006BADC5 push 0x00
    Push(c, 0x0u);  // 006BADC7 push 0x00
    Push(c, 0x0u);  // 006BADC9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BADD1);  // 006BADCB call [0x0092216C]
    c.eax = R32(c.esp + 0x3Cu);  // 006BADD1 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 006BADD5 add esp, 0x18
    if (c.ebx < c.eax) {  // 006BADDA jnb 0x006BADE5
        c.ecx = R32(c.esp + 0x1Cu);  // 006BADDC mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.ebp * 1;  // 006BADE0 lea eax, [ecx+ebp*1]
        goto loc_006BADF9;  // 006BADE3 jmp 0x006BADF9
    }
    c.edx = c.esi + 0x3u;  // 006BADE5 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BADE8 push edx
    Push(c, c.esi);  // 006BADE9 push esi
    c.ecx = c.esp + 0x24u;  // 006BADEA lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BADF3);  // 006BADEE call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006BADF3 mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebp;  // 006BADF7 add eax, ebp
loc_006BADF9:
    c.edi = R32(c.eax);  // 006BADF9 mov edi, [eax]
    Push(c, 0xCu);  // 006BADFB push 0x0C
    CallAt(c, R32(0x922928u), 0x006BAE03);  // 006BADFD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BAE03 add esp, 0x04
    if (c.eax != 0) {  // 006BAE08 jz 0x006BAE1C
        W32(c.eax, 0x7F5BA0u);  // 006BAE0A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B3FB0u);  // 006BAE10 mov dword ptr [eax+0x04], 0x6B3FB0
        W32(c.eax + 0x8u, c.edi);  // 006BAE17 mov [eax+0x08], edi
        goto loc_006BAE1E;  // 006BAE1A jmp 0x006BAE1E
    }
    c.eax = 0u;  // 006BAE1C xor eax, eax
loc_006BAE1E:
    Push(c, 0x0u);  // 006BAE1E push 0x00
    Push(c, c.eax);  // 006BAE20 push eax
    Push(c, c.edi);  // 006BAE21 push edi
    Push(c, 0x0u);  // 006BAE22 push 0x00
    Push(c, 0x0u);  // 006BAE24 push 0x00
    Push(c, 0x0u);  // 006BAE26 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BAE2E);  // 006BAE28 call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 006BAE2E mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 006BAE32 add esp, 0x18
    c.esi = c.esi + 1u;  // 006BAE35 inc esi
    c.eax = 0u;  // 006BAE36 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 006BAE38 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 006BAE3B lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006BAE40 setl al
    if (c.eax != 0) goto loc_006BACB0;  // 006BAE45 jnz 0x006BACB0
    c.edi = 0u;  // 006BAE4B xor edi, edi
loc_006BAE4D:
    c.eax = R32(0x921F94u);  // 006BAE4D mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006BAE54 jz 0x006BAE5B
        c.eax = c.eax + 0x4u;  // 006BAE56 add eax, 0x04
        goto loc_006BAE5D;  // 006BAE59 jmp 0x006BAE5D
    }
    c.eax = 0u;  // 006BAE5B xor eax, eax
loc_006BAE5D:
    c.esi = R32(c.eax);  // 006BAE5D mov esi, [eax]
    Push(c, 0xCu);  // 006BAE5F push 0x0C
    CallAt(c, R32(0x922928u), 0x006BAE67);  // 006BAE61 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BAE67 add esp, 0x04
    if (c.eax != c.edi) {  // 006BAE6C jz 0x006BAE80
        W32(c.eax, 0x7F5BA0u);  // 006BAE6E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B7070u);  // 006BAE74 mov dword ptr [eax+0x04], 0x6B7070
        W32(c.eax + 0x8u, c.esi);  // 006BAE7B mov [eax+0x08], esi
        goto loc_006BAE82;  // 006BAE7E jmp 0x006BAE82
    }
    c.eax = 0u;  // 006BAE80 xor eax, eax
loc_006BAE82:
    Push(c, c.edi);  // 006BAE82 push edi
    Push(c, c.eax);  // 006BAE83 push eax
    Push(c, c.esi);  // 006BAE84 push esi
    Push(c, c.edi);  // 006BAE85 push edi
    Push(c, c.edi);  // 006BAE86 push edi
    Push(c, c.edi);  // 006BAE87 push edi
    CallAt(c, R32(0x92216Cu), 0x006BAE8E);  // 006BAE88 call [0x0092216C]
    Push(c, 0x42280000u);  // 006BAE8E push 0x42280000
    CallAt(c, 0x0011E4F0, 0x006BAE98);  // 006BAE93 call 0x0011E4F0
    c.eax = R32(c.esp + 0x38u);  // 006BAE98 mov eax, [esp+0x38]
    c.esp = c.esp + 0x1Cu;  // 006BAE9C add esp, 0x1C
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 006BAEA1 mov byte ptr [esp+0x48], 0x00
    if (ua == ub) goto loc_006BAEB1;  // 006BAEA6 jz 0x006BAEB1
    Push(c, c.eax);  // 006BAEA8 push eax
    CallAt(c, 0x002F5E10, 0x006BAEAE);  // 006BAEA9 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006BAEAE add esp, 0x04
loc_006BAEB1:
    W32(c.esp + 0x34u, c.edi);  // 006BAEB1 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 006BAEB5 mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 006BAEB9 mov [esp+0x3C], edi
    SetLow8(c.ebx, 0x6u);  // 006BAEBD mov bl, 0x06
    Push(c, 0x818878u);  // 006BAEBF push 0x818878
    c.ecx = c.esp + 0x1Cu;  // 006BAEC4 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006BAEC8 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011EB50, 0x006BAED1);  // 006BAECC call 0x0011EB50
    Push(c, c.edi);  // 006BAED1 push edi
    c.ecx = c.esp + 0x38u;  // 006BAED2 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006BAED6 push ecx
    c.eax = 0xD786B4Cu;  // 006BAED7 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006BAEDC push eax
    c.edx = c.esp + 0x24u;  // 006BAEDD lea edx, [esp+0x24]
    Push(c, c.edx);  // 006BAEE1 push edx
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 006BAEE2 mov byte ptr [esp+0x58], 0x07
    CallAt(c, 0x0011F5D0, 0x006BAEEC);  // 006BAEE7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006BAEEC add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006BAEEF lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 006BAEF3 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x006BAEFC);  // 006BAEF7 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 006BAEFC mov ecx, [esp+0x3C]
    c.eax = 0u;  // 006BAF00 xor eax, eax
    c.esi = 0u;  // 006BAF02 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 006BAF06 setnle al
    if (c.eax == c.edi) goto loc_006BAF54;  // 006BAF0B jz 0x006BAF54
    c.ecx = c.ecx;  // 006BAF0D lea ecx, [ecx]
loc_006BAF10:
    if (c.esi < c.ecx) {  // 006BAF12 jnb 0x006BAF1D
        c.eax = R32(c.esp + 0x34u);  // 006BAF14 mov eax, [esp+0x34]
        c.eax = c.eax + c.esi * 4;  // 006BAF18 lea eax, [eax+esi*4]
        goto loc_006BAF35;  // 006BAF1B jmp 0x006BAF35
    }
    c.eax = c.esi + 0x1u;  // 006BAF1D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006BAF20 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006BAF23 push ecx
    Push(c, c.eax);  // 006BAF24 push eax
    c.ecx = c.esp + 0x3Cu;  // 006BAF25 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x006BAF2E);  // 006BAF29 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 006BAF2E mov edx, [esp+0x34]
    c.eax = c.edx + c.esi * 4;  // 006BAF32 lea eax, [edx+esi*4]
loc_006BAF35:
    c.eax = R32(c.eax);  // 006BAF35 mov eax, [eax]
    Push(c, c.edi);  // 006BAF37 push edi
    Push(c, 0x1u);  // 006BAF38 push 0x01
    Push(c, c.eax);  // 006BAF3A push eax
    CallAt(c, R32(0x9223A4u), 0x006BAF41);  // 006BAF3B call [0x009223A4]
    c.ecx = R32(c.esp + 0x48u);  // 006BAF41 mov ecx, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 006BAF45 add esp, 0x0C
    c.esi = c.esi + 1u;  // 006BAF48 inc esi
    c.eax = 0u;  // 006BAF49 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006BAF4D setl al
    if (c.eax != c.edi) goto loc_006BAF10;  // 006BAF52 jnz 0x006BAF10
loc_006BAF54:
    c.esi = R32(0x921F94u);  // 006BAF54 mov esi, [0x00921F94]
    if (c.esi != c.edi) {  // 006BAF5C jz 0x006BAF63
        c.esi = c.esi + 0x4u;  // 006BAF5E add esi, 0x04
        goto loc_006BAF65;  // 006BAF61 jmp 0x006BAF65
    }
    c.esi = 0u;  // 006BAF63 xor esi, esi
loc_006BAF65:
    c.eax = c.esp + 0x18u;  // 006BAF65 lea eax, [esp+0x18]
    Push(c, 0x815FB0u);  // 006BAF69 push 0x815FB0
    Push(c, c.eax);  // 006BAF6E push eax
    CallAt(c, 0x0011D890, 0x006BAF74);  // 006BAF6F call 0x0011D890
    c.eax = R32(c.eax);  // 006BAF74 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006BAF76 mov ecx, [esi]
    Push(c, c.eax);  // 006BAF78 push eax
    Push(c, c.ecx);  // 006BAF79 push ecx
    CallAt(c, R32(0x9221A4u), 0x006BAF80);  // 006BAF7A call [0x009221A4]
    c.eax = R32(c.esp + 0x44u);  // 006BAF80 mov eax, [esp+0x44]
    c.esp = c.esp + 0x10u;  // 006BAF84 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 006BAF89 mov byte ptr [esp+0x48], 0x00
    if (ua != ub) {  // 006BAF8E jz 0x006BAF99
        Push(c, c.eax);  // 006BAF90 push eax
        CallAt(c, 0x002F5E10, 0x006BAF96);  // 006BAF91 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006BAF96 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 006BAF99 mov eax, [esp+0x28]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 006BAF9F mov dword ptr [esp+0x48], 0xFFFFFFFF
    if (ua != ub) {  // 006BAFA7 jz 0x006BAFB2
        Push(c, c.eax);  // 006BAFA9 push eax
        CallAt(c, 0x002F5E10, 0x006BAFAF);  // 006BAFAA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006BAFAF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x40u);  // 006BAFB2 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 006BAFB6 pop edi
    c.esi = Pop(c);  // 006BAFB7 pop esi
    c.ebp = Pop(c);  // 006BAFB8 pop ebp
    W32(c.fs_base, c.ecx);  // 006BAFB9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006BAFC0 pop ebx
    c.esp = c.esp + 0x3Cu;  // 006BAFC1 add esp, 0x3C
    return Ret(c);  // 006BAFC4 ret
}

// BroLvl_omaha_beach_WaitTillLoop_6C6BB0 (006C6BB0): a piece of FUN_006c6780 (+0x430); the texts Move up!, SQD_HAW_MVT_07_MoveUp, mine2_enemies, targetname, safe_node2, mine_node2, OMA_E06L03_ENG_Planted, BLOOMFIELD, get down!, BAN_HAW_BLO_Getdown; calls Scr_WaitTill, ScrCall_SendGameMessageBoldCStr_OMAHEACH, ScriptString_FromText, ScriptString_Release, Scr_HashName, ScrArray_AppendEntityList, DynArray_Resize, DynArray_ReserveInt0_PROLOGUE, Scr_Wait, ScriptString_FromRep, ScriptString_SetText, Scr_Free; the script interface's 0x92220C, 0x9221A4, 0x922DF4, 0x922D0C, 0x922688, 0x922790, 0x922928, 0x92216C, 0x92214C; a loop; an SEH frame
void BroLvl_omaha_beach_WaitTillLoop_6C6BB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006C6BB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006C6BB6 push 0xFFFFFFFF
    Push(c, 0x35EC2Eu);  // 006C6BB8 push 0x35EC2E
    Push(c, c.eax);  // 006C6BBD push eax
    c.eax = R32(0x921F94u);  // 006C6BBE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006C6BC3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006C6BCA sub esp, 0x14
    Push(c, c.ebx);  // 006C6BCD push ebx
    Push(c, c.ebp);  // 006C6BCE push ebp
    Push(c, c.esi);  // 006C6BCF push esi
    Push(c, c.edi);  // 006C6BD0 push edi
    c.edi = 0u;  // 006C6BD1 xor edi, edi
    if (c.eax != c.edi) {  // 006C6BD5 jz 0x006C6BDC
        c.ecx = c.eax + 0x4u;  // 006C6BD7 lea ecx, [eax+0x04]
        goto loc_006C6BDE;  // 006C6BDA jmp 0x006C6BDE
    }
    c.ecx = 0u;  // 006C6BDC xor ecx, ecx
loc_006C6BDE:
    c.eax = 0x3C3A5032u;  // 006C6BDE mov eax, 0x3C3A5032
    Push(c, c.eax);  // 006C6BE3 push eax
    Push(c, c.ecx);  // 006C6BE4 push ecx
    c.ecx = R32(c.ecx);  // 006C6BE5 mov ecx, [ecx]
    c.eax = c.esp;  // 006C6BE7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006C6BE9 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006C6BED mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006C6BF4);  // 006C6BEF call 0x0011E570
    Push(c, 0x8190D0u);  // 006C6BF4 push 0x8190D0
    CallAt(c, 0x006D1000, 0x006C6BFE);  // 006C6BF9 call 0x006D1000
    c.esp = c.esp + 0xCu;  // 006C6BFE add esp, 0x0C
    Push(c, 0x809448u);  // 006C6C01 push 0x809448
    c.ecx = c.esp + 0x14u;  // 006C6C06 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C6C0F);  // 006C6C0A call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006C6C0F mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006C6C15 mov eax, [edx+0x8A0]
    Push(c, c.edi);  // 006C6C1B push edi
    Push(c, c.edi);  // 006C6C1C push edi
    c.ecx = c.esp + 0x18u;  // 006C6C1D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006C6C21 push ecx
    Push(c, c.eax);  // 006C6C22 push eax
    W32(c.esp + 0x3Cu, c.edi);  // 006C6C23 mov [esp+0x3C], edi
    CallAt(c, R32(0x92220Cu), 0x006C6C2D);  // 006C6C27 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006C6C2D add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006C6C30 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006C6C34 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C6C41);  // 006C6C3C call 0x0011D640
    c.eax = R32(0x921F94u);  // 006C6C41 mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006C6C48 jz 0x006C6C4F
        c.esi = c.eax + 0x4u;  // 006C6C4A lea esi, [eax+0x04]
        goto loc_006C6C51;  // 006C6C4D jmp 0x006C6C51
    }
    c.esi = 0u;  // 006C6C4F xor esi, esi
loc_006C6C51:
    c.edx = c.esp + 0x10u;  // 006C6C51 lea edx, [esp+0x10]
    Push(c, 0x816E44u);  // 006C6C55 push 0x816E44
    Push(c, c.edx);  // 006C6C5A push edx
    CallAt(c, 0x0011D890, 0x006C6C60);  // 006C6C5B call 0x0011D890
    c.eax = R32(c.eax);  // 006C6C60 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006C6C62 mov ecx, [esi]
    Push(c, c.eax);  // 006C6C64 push eax
    Push(c, c.ecx);  // 006C6C65 push ecx
    CallAt(c, R32(0x9221A4u), 0x006C6C6C);  // 006C6C66 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006C6C6C add esp, 0x10
    W32(c.esp + 0x18u, c.edi);  // 006C6C6F mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006C6C73 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 006C6C77 mov [esp+0x20], edi
    Push(c, 0x82DDA8u);  // 006C6C7B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006C6C80 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0x1u);  // 006C6C84 mov dword ptr [esp+0x30], 0x01
    CallAt(c, 0x0011EB50, 0x006C6C91);  // 006C6C8C call 0x0011EB50
    SetLow8(c.ebx, 0x2u);  // 006C6C91 mov bl, 0x02
    Push(c, 0x8190C4u);  // 006C6C93 push 0x8190C4
    c.ecx = c.esp + 0x14u;  // 006C6C98 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 006C6C9C mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011EB50, 0x006C6CA5);  // 006C6CA0 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 006C6CA5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006C6CA9 push eax
    c.ecx = c.esp + 0x18u;  // 006C6CAA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006C6CAE push ecx
    c.edx = c.esp + 0x18u;  // 006C6CAF lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C6CB3 push edx
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 006C6CB4 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011F1B0, 0x006C6CBE);  // 006C6CB9 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 006C6CBE add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006C6CC1 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006C6CC5 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006C6CCE);  // 006C6CC9 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006C6CCE lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006C6CD2 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x006C6CDC);  // 006C6CD7 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006C6CDC mov eax, [0x00921F94]
    W32(c.eax + 0x96Cu, c.edi);  // 006C6CE1 mov [eax+0x96C], edi
    c.edx = R32(c.esp + 0x20u);  // 006C6CE7 mov edx, [esp+0x20]
    c.eax = 0u;  // 006C6CEB xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.edi)) ? 1u : 0u);  // 006C6CEF setnle al
    if (c.eax == c.edi) goto loc_006C6E92;  // 006C6CF4 jz 0x006C6E92
    c.edi = 0u;  // 006C6CFA xor edi, edi
    c.esi = 0x1u;  // 006C6CFC mov esi, 0x01
loc_006C6D01:
    c.ebp = R32(0x921F94u);  // 006C6D01 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C6D07 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C6D0D add ebp, 0x884
    c.ebx = c.esi - 0x1u;  // 006C6D13 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 006C6D18 jb 0x006C6D26
        c.ecx = c.esi + 0x3u;  // 006C6D1A lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C6D1D push ecx
        Push(c, c.esi);  // 006C6D1E push esi
        c.ecx = c.ebp;  // 006C6D1F mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C6D26);  // 006C6D21 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C6D26 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 006C6D29 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C6D2C add eax, edi
    Push(c, 0x42000000u);  // 006C6D2E push 0x42000000
    Push(c, c.edx);  // 006C6D33 push edx
    CallAt(c, R32(0x922DF4u), 0x006C6D3A);  // 006C6D34 call [0x00922DF4]
    c.ebp = R32(0x921F94u);  // 006C6D3A mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C6D40 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C6D46 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C6D4C add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C6D51 jb 0x006C6D5F
        c.eax = c.esi + 0x3u;  // 006C6D53 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C6D56 push eax
        Push(c, c.esi);  // 006C6D57 push esi
        c.ecx = c.ebp;  // 006C6D58 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C6D5F);  // 006C6D5A call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C6D5F mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 006C6D62 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C6D65 add eax, edi
    Push(c, 0x459C4000u);  // 006C6D67 push 0x459C4000
    Push(c, c.ecx);  // 006C6D6C push ecx
    CallAt(c, R32(0x922D0Cu), 0x006C6D73);  // 006C6D6D call [0x00922D0C]
    c.eax = R32(c.esp + 0x28u);  // 006C6D73 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006C6D77 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C6D7C jb 0x006C6D8C
        c.ecx = c.esi + 0x3u;  // 006C6D7E lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C6D81 push ecx
        Push(c, c.esi);  // 006C6D82 push esi
        c.ecx = c.esp + 0x20u;  // 006C6D83 lea ecx, [esp+0x20]
        CallAt(c, 0x0045D480, 0x006C6D8C);  // 006C6D87 call 0x0045D480
    }
    c.edx = R32(c.esp + 0x18u);  // 006C6D8C mov edx, [esp+0x18]
    c.ebp = R32(0x921F94u);  // 006C6D90 mov ebp, [0x00921F94]
    c.eax = c.edi + c.edx * 1;  // 006C6D96 lea eax, [edi+edx*1]
    c.ebp = c.ebp + 0x884u;  // 006C6D99 add ebp, 0x884
    W32(c.esp + 0x14u, c.eax);  // 006C6D9F mov [esp+0x14], eax
    if (c.ebx >= R32(c.ebp + 0x8u)) {  // 006C6DA6 jb 0x006C6DB4
        c.ecx = c.esi + 0x3u;  // 006C6DA8 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C6DAB push ecx
        Push(c, c.esi);  // 006C6DAC push esi
        c.ecx = c.ebp;  // 006C6DAD mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C6DB4);  // 006C6DAF call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C6DB4 mov eax, [ebp]
    c.edx = R32(c.esp + 0x14u);  // 006C6DB7 mov edx, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006C6DBB add eax, edi
    c.eax = R32(c.eax);  // 006C6DBD mov eax, [eax]
    Push(c, c.edx);  // 006C6DBF push edx
    Push(c, c.eax);  // 006C6DC0 push eax
    CallAt(c, R32(0x922688u), 0x006C6DC7);  // 006C6DC1 call [0x00922688]
    c.ebp = R32(0x921F94u);  // 006C6DC7 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C6DCD mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C6DD3 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C6DD9 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C6DDE jb 0x006C6DEC
        c.eax = c.esi + 0x3u;  // 006C6DE0 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C6DE3 push eax
        Push(c, c.esi);  // 006C6DE4 push esi
        c.ecx = c.ebp;  // 006C6DE5 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C6DEC);  // 006C6DE7 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C6DEC mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 006C6DEF add eax, edi
    c.eax = R32(c.eax);  // 006C6DF1 mov eax, [eax]
    Push(c, 0x1u);  // 006C6DF3 push 0x01
    Push(c, c.eax);  // 006C6DF5 push eax
    CallAt(c, R32(0x922790u), 0x006C6DFC);  // 006C6DF6 call [0x00922790]
    c.ebp = R32(0x921F94u);  // 006C6DFC mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C6E02 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C6E08 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C6E0E add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C6E13 jb 0x006C6E21
        c.ecx = c.esi + 0x3u;  // 006C6E15 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C6E18 push ecx
        Push(c, c.esi);  // 006C6E19 push esi
        c.ecx = c.ebp;  // 006C6E1A mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C6E21);  // 006C6E1C call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C6E21 mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 006C6E24 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C6E27 add eax, edi
    Push(c, 0x14u);  // 006C6E29 push 0x14
    CallAt(c, R32(0x922928u), 0x006C6E31);  // 006C6E2B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C6E31 add esp, 0x04
    if (c.eax != 0) {  // 006C6E36 jz 0x006C6E57
        W32(c.eax, 0x815BA4u);  // 006C6E38 mov dword ptr [eax], 0x815BA4
        W32(c.eax + 0x4u, 0x6C6780u);  // 006C6E3E mov dword ptr [eax+0x04], 0x6C6780
        W32(c.eax + 0x8u, c.ebp);  // 006C6E45 mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 006C6E48 mov byte ptr [eax+0x0C], 0x00
        c.edx = R32(0x922EA0u);  // 006C6E4C mov edx, [0x00922EA0]
        W32(c.eax + 0x10u, c.edx);  // 006C6E52 mov [eax+0x10], edx
        goto loc_006C6E59;  // 006C6E55 jmp 0x006C6E59
    }
    c.eax = 0u;  // 006C6E57 xor eax, eax
loc_006C6E59:
    Push(c, 0x0u);  // 006C6E59 push 0x00
    Push(c, c.eax);  // 006C6E5B push eax
    Push(c, c.ebp);  // 006C6E5C push ebp
    Push(c, 0x0u);  // 006C6E5D push 0x00
    Push(c, 0x0u);  // 006C6E5F push 0x00
    Push(c, 0x0u);  // 006C6E61 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C6E69);  // 006C6E63 call [0x0092216C]
    Push(c, 0x3E800000u);  // 006C6E69 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006C6E73);  // 006C6E6E call 0x0011E4F0
    c.edx = R32(c.esp + 0x3Cu);  // 006C6E73 mov edx, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 006C6E77 add esp, 0x1C
    c.esi = c.esi + 1u;  // 006C6E7A inc esi
    c.ecx = 0u;  // 006C6E7B xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 006C6E7D lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006C6E80 add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006C6E85 setl cl
    c.eax = c.ecx;  // 006C6E88 mov eax, ecx
    if (c.eax != 0) goto loc_006C6D01;  // 006C6E8C jnz 0x006C6D01
loc_006C6E92:
    c.eax = R32(0x921F94u);  // 006C6E92 mov eax, [0x00921F94]
    c.edi = 0u;  // 006C6E97 xor edi, edi
    if (c.eax != c.edi) {  // 006C6E9B jz 0x006C6EA2
        c.ecx = c.eax + 0x4u;  // 006C6E9D lea ecx, [eax+0x04]
        goto loc_006C6EA4;  // 006C6EA0 jmp 0x006C6EA4
    }
    c.ecx = 0u;  // 006C6EA2 xor ecx, ecx
loc_006C6EA4:
    c.edx = R32(c.ecx);  // 006C6EA4 mov edx, [ecx]
    c.eax = 0xB062D73Cu;  // 006C6EA6 mov eax, 0xB062D73C
    Push(c, c.eax);  // 006C6EAB push eax
    Push(c, c.ecx);  // 006C6EAC push ecx
    c.eax = c.esp;  // 006C6EAD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006C6EAF mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 006C6EB3 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006C6EBA);  // 006C6EB5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006C6EBA add esp, 0x08
    Push(c, 0x82DDA8u);  // 006C6EBD push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006C6EC2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C6ECB);  // 006C6EC6 call 0x0011EB50
    Push(c, 0x8190B8u);  // 006C6ECB push 0x8190B8
    c.ecx = c.esp + 0x18u;  // 006C6ED0 lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t(0x4u));  // 006C6ED4 mov byte ptr [esp+0x30], 0x04
    CallAt(c, 0x0011EB50, 0x006C6EDE);  // 006C6ED9 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 006C6EDE lea eax, [esp+0x18]
    Push(c, c.eax);  // 006C6EE2 push eax
    c.ecx = c.esp + 0x14u;  // 006C6EE3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006C6EE7 push ecx
    c.edx = c.esp + 0x1Cu;  // 006C6EE8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006C6EEC push edx
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 006C6EED mov byte ptr [esp+0x38], 0x05
    CallAt(c, 0x0011F1B0, 0x006C6EF7);  // 006C6EF2 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 006C6EF7 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 006C6EFA lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 006C6EFE mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D640, 0x006C6F08);  // 006C6F03 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006C6F08 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006C6F0C mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x006C6F16);  // 006C6F11 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006C6F16 mov eax, [0x00921F94]
    W32(c.eax + 0x96Cu, c.edi);  // 006C6F1B mov [eax+0x96C], edi
    c.ecx = R32(c.esp + 0x20u);  // 006C6F21 mov ecx, [esp+0x20]
    c.eax = 0u;  // 006C6F25 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 006C6F29 setnle al
    if (c.eax == c.edi) goto loc_006C70F2;  // 006C6F2E jz 0x006C70F2
    c.esi = 0x1u;  // 006C6F34 mov esi, 0x01
    c.esp = c.esp;  // 006C6F39 lea esp, [esp]
loc_006C6F40:
    c.ebp = R32(0x921F94u);  // 006C6F40 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C6F46 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C6F4C add ebp, 0x884
    c.ebx = c.esi - 0x1u;  // 006C6F52 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 006C6F57 jb 0x006C6F65
        c.ecx = c.esi + 0x3u;  // 006C6F59 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C6F5C push ecx
        Push(c, c.esi);  // 006C6F5D push esi
        c.ecx = c.ebp;  // 006C6F5E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C6F65);  // 006C6F60 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C6F65 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 006C6F68 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C6F6B add eax, edi
    Push(c, 0x42000000u);  // 006C6F6D push 0x42000000
    Push(c, c.edx);  // 006C6F72 push edx
    CallAt(c, R32(0x922DF4u), 0x006C6F79);  // 006C6F73 call [0x00922DF4]
    c.ebp = R32(0x921F94u);  // 006C6F79 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C6F7F mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C6F85 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C6F8B add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C6F90 jb 0x006C6F9E
        c.eax = c.esi + 0x3u;  // 006C6F92 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C6F95 push eax
        Push(c, c.esi);  // 006C6F96 push esi
        c.ecx = c.ebp;  // 006C6F97 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C6F9E);  // 006C6F99 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C6F9E mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 006C6FA1 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C6FA4 add eax, edi
    Push(c, 0x459C4000u);  // 006C6FA6 push 0x459C4000
    Push(c, c.ecx);  // 006C6FAB push ecx
    CallAt(c, R32(0x922D0Cu), 0x006C6FB2);  // 006C6FAC call [0x00922D0C]
    c.eax = R32(c.esp + 0x28u);  // 006C6FB2 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006C6FB6 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C6FBB jb 0x006C6FCB
        c.ecx = c.esi + 0x3u;  // 006C6FBD lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C6FC0 push ecx
        Push(c, c.esi);  // 006C6FC1 push esi
        c.ecx = c.esp + 0x20u;  // 006C6FC2 lea ecx, [esp+0x20]
        CallAt(c, 0x0045D480, 0x006C6FCB);  // 006C6FC6 call 0x0045D480
    }
    c.edx = R32(c.esp + 0x18u);  // 006C6FCB mov edx, [esp+0x18]
    c.ebp = R32(0x921F94u);  // 006C6FCF mov ebp, [0x00921F94]
    c.eax = c.edi + c.edx * 1;  // 006C6FD5 lea eax, [edi+edx*1]
    c.ebp = c.ebp + 0x884u;  // 006C6FD8 add ebp, 0x884
    W32(c.esp + 0x14u, c.eax);  // 006C6FDE mov [esp+0x14], eax
    if (c.ebx >= R32(c.ebp + 0x8u)) {  // 006C6FE5 jb 0x006C6FF3
        c.ecx = c.esi + 0x3u;  // 006C6FE7 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C6FEA push ecx
        Push(c, c.esi);  // 006C6FEB push esi
        c.ecx = c.ebp;  // 006C6FEC mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C6FF3);  // 006C6FEE call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C6FF3 mov eax, [ebp]
    c.edx = R32(c.esp + 0x14u);  // 006C6FF6 mov edx, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006C6FFA add eax, edi
    c.eax = R32(c.eax);  // 006C6FFC mov eax, [eax]
    Push(c, c.edx);  // 006C6FFE push edx
    Push(c, c.eax);  // 006C6FFF push eax
    CallAt(c, R32(0x922688u), 0x006C7006);  // 006C7000 call [0x00922688]
    c.ebp = R32(0x921F94u);  // 006C7006 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C700C mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C7012 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C7018 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C701D jb 0x006C702B
        c.eax = c.esi + 0x3u;  // 006C701F lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C7022 push eax
        Push(c, c.esi);  // 006C7023 push esi
        c.ecx = c.ebp;  // 006C7024 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C702B);  // 006C7026 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C702B mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 006C702E add eax, edi
    c.eax = R32(c.eax);  // 006C7030 mov eax, [eax]
    Push(c, 0x1u);  // 006C7032 push 0x01
    Push(c, c.eax);  // 006C7034 push eax
    CallAt(c, R32(0x922790u), 0x006C703B);  // 006C7035 call [0x00922790]
    c.eax = R32(c.esp + 0x28u);  // 006C703B mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006C703F add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C7044 jb 0x006C7054
        c.eax = c.esi + 0x3u;  // 006C7046 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C7049 push eax
        Push(c, c.esi);  // 006C704A push esi
        c.ecx = c.esp + 0x20u;  // 006C704B lea ecx, [esp+0x20]
        CallAt(c, 0x0045D480, 0x006C7054);  // 006C704F call 0x0045D480
    }
    c.ebp = R32(0x921F94u);  // 006C7054 mov ebp, [0x00921F94]
    c.ecx = R32(c.esp + 0x18u);  // 006C705A mov ecx, [esp+0x18]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C705E mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C7064 add ebp, 0x884
    ua = c.ebx; ub = c.eax;
    c.edx = c.edi + c.ecx * 1;  // 006C706C lea edx, [edi+ecx*1]
    W32(c.esp + 0x14u, c.edx);  // 006C706F mov [esp+0x14], edx
    if (ua >= ub) {  // 006C7073 jb 0x006C7081
        c.eax = c.esi + 0x3u;  // 006C7075 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C7078 push eax
        Push(c, c.esi);  // 006C7079 push esi
        c.ecx = c.ebp;  // 006C707A mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7081);  // 006C707C call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7081 mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 006C7084 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C7087 add eax, edi
    Push(c, 0x14u);  // 006C7089 push 0x14
    CallAt(c, R32(0x922928u), 0x006C7091);  // 006C708B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C7091 add esp, 0x04
    if (c.eax != 0) {  // 006C7096 jz 0x006C70B7
        c.ecx = R32(c.esp + 0x14u);  // 006C7098 mov ecx, [esp+0x14]
        W32(c.eax, 0x815BA4u);  // 006C709C mov dword ptr [eax], 0x815BA4
        W32(c.eax + 0x4u, 0x6C6780u);  // 006C70A2 mov dword ptr [eax+0x04], 0x6C6780
        W32(c.eax + 0x8u, c.ebp);  // 006C70A9 mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 006C70AC mov byte ptr [eax+0x0C], 0x01
        c.edx = R32(c.ecx);  // 006C70B0 mov edx, [ecx]
        W32(c.eax + 0x10u, c.edx);  // 006C70B2 mov [eax+0x10], edx
        goto loc_006C70B9;  // 006C70B5 jmp 0x006C70B9
    }
    c.eax = 0u;  // 006C70B7 xor eax, eax
loc_006C70B9:
    Push(c, 0x0u);  // 006C70B9 push 0x00
    Push(c, c.eax);  // 006C70BB push eax
    Push(c, c.ebp);  // 006C70BC push ebp
    Push(c, 0x0u);  // 006C70BD push 0x00
    Push(c, 0x0u);  // 006C70BF push 0x00
    Push(c, 0x0u);  // 006C70C1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C70C9);  // 006C70C3 call [0x0092216C]
    Push(c, 0x3E800000u);  // 006C70C9 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006C70D3);  // 006C70CE call 0x0011E4F0
    c.ecx = R32(c.esp + 0x3Cu);  // 006C70D3 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 006C70D7 add esp, 0x1C
    c.esi = c.esi + 1u;  // 006C70DA inc esi
    c.edx = 0u;  // 006C70DB xor edx, edx
    c.eax = c.esi - 0x1u;  // 006C70DD lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006C70E0 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006C70E5 setl dl
    c.eax = c.edx;  // 006C70E8 mov eax, edx
    if (c.eax != 0) goto loc_006C6F40;  // 006C70EC jnz 0x006C6F40
loc_006C70F2:
    c.eax = R32(0x921F94u);  // 006C70F2 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x96Cu);  // 006C70F7 mov eax, [eax+0x96C]
    c.edx = 0u;  // 006C70FD xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006C7101 setl dl
    c.eax = c.edx;  // 006C7104 mov eax, edx
    if (c.eax == 0) goto loc_006C7139;  // 006C7108 jz 0x006C7139
    c.ebx = c.ebx;  // 006C710A lea ebx, [ebx]
loc_006C7110:
    Push(c, 0x3F000000u);  // 006C7110 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006C711A);  // 006C7115 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006C711A mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x96Cu);  // 006C711F mov eax, [eax+0x96C]
    c.edx = R32(c.esp + 0x24u);  // 006C7125 mov edx, [esp+0x24]
    c.ecx = 0u;  // 006C7129 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 006C712B add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006C7130 setl cl
    c.eax = c.ecx;  // 006C7133 mov eax, ecx
    if (c.eax != 0) goto loc_006C7110;  // 006C7137 jnz 0x006C7110
loc_006C7139:
    Push(c, 0x8190A0u);  // 006C7139 push 0x8190A0
    c.ecx = c.esp + 0x18u;  // 006C713E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C7147);  // 006C7142 call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006C7147 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x88Cu);  // 006C714D mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 006C7153 add esi, 0x884
    ua = c.eax;
    W8(c.esp + 0x2Cu, uint8_t(0x6u));  // 006C715B mov byte ptr [esp+0x2C], 0x06
    if (int32_t(ua) == 0) {  // 006C7160 jnbe 0x006C716D
        Push(c, 0x4u);  // 006C7162 push 0x04
        Push(c, 0x1u);  // 006C7164 push 0x01
        c.ecx = c.esi;  // 006C7166 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C716D);  // 006C7168 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006C716D mov esi, [esi]
    c.eax = R32(c.esi);  // 006C716F mov eax, [esi]
    Push(c, 0x0u);  // 006C7171 push 0x00
    Push(c, 0x0u);  // 006C7173 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006C7175 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006C7179 push edx
    Push(c, c.eax);  // 006C717A push eax
    CallAt(c, R32(0x92220Cu), 0x006C7181);  // 006C717B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006C7181 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006C7184 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006C7188 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x006C7192);  // 006C718D call 0x0011D640
    Push(c, 0x82DDA8u);  // 006C7192 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006C7197 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C71A0);  // 006C719B call 0x0011EB50
    SetLow8(c.ebx, 0x7u);  // 006C71A0 mov bl, 0x07
    Push(c, 0x8190C4u);  // 006C71A2 push 0x8190C4
    c.ecx = c.esp + 0x18u;  // 006C71A7 lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 006C71AB mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011EB50, 0x006C71B4);  // 006C71AF call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 006C71B4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006C71B8 push eax
    c.ecx = c.esp + 0x14u;  // 006C71B9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006C71BD push ecx
    c.edx = c.esp + 0x1Cu;  // 006C71BE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006C71C2 push edx
    W8(c.esp + 0x38u, uint8_t(0x8u));  // 006C71C3 mov byte ptr [esp+0x38], 0x08
    CallAt(c, 0x0011F1B0, 0x006C71CD);  // 006C71C8 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 006C71CD add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 006C71D0 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006C71D4 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006C71DD);  // 006C71D8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006C71DD lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006C71E1 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x006C71EB);  // 006C71E6 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006C71EB mov eax, [0x00921F94]
    W32(c.eax + 0x96Cu, 0x0u);  // 006C71F0 mov dword ptr [eax+0x96C], 0x00
    c.edx = R32(c.esp + 0x20u);  // 006C71FA mov edx, [esp+0x20]
    c.eax = 0u;  // 006C71FE xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 006C7202 setnle al
    if (c.eax == 0) goto loc_006C73A5;  // 006C7207 jz 0x006C73A5
    c.edi = 0u;  // 006C720D xor edi, edi
    c.esi = 0x1u;  // 006C720F mov esi, 0x01
loc_006C7214:
    c.ebp = R32(0x921F94u);  // 006C7214 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C721A mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C7220 add ebp, 0x884
    c.ebx = c.esi - 0x1u;  // 006C7226 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 006C722B jb 0x006C7239
        c.ecx = c.esi + 0x3u;  // 006C722D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C7230 push ecx
        Push(c, c.esi);  // 006C7231 push esi
        c.ecx = c.ebp;  // 006C7232 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7239);  // 006C7234 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7239 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 006C723C mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C723F add eax, edi
    Push(c, 0x42000000u);  // 006C7241 push 0x42000000
    Push(c, c.edx);  // 006C7246 push edx
    CallAt(c, R32(0x922DF4u), 0x006C724D);  // 006C7247 call [0x00922DF4]
    c.ebp = R32(0x921F94u);  // 006C724D mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7253 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C7259 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C725F add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C7264 jb 0x006C7272
        c.eax = c.esi + 0x3u;  // 006C7266 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C7269 push eax
        Push(c, c.esi);  // 006C726A push esi
        c.ecx = c.ebp;  // 006C726B mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7272);  // 006C726D call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7272 mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 006C7275 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C7278 add eax, edi
    Push(c, 0x459C4000u);  // 006C727A push 0x459C4000
    Push(c, c.ecx);  // 006C727F push ecx
    CallAt(c, R32(0x922D0Cu), 0x006C7286);  // 006C7280 call [0x00922D0C]
    c.eax = R32(c.esp + 0x28u);  // 006C7286 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006C728A add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C728F jb 0x006C729F
        c.ecx = c.esi + 0x3u;  // 006C7291 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C7294 push ecx
        Push(c, c.esi);  // 006C7295 push esi
        c.ecx = c.esp + 0x20u;  // 006C7296 lea ecx, [esp+0x20]
        CallAt(c, 0x0045D480, 0x006C729F);  // 006C729A call 0x0045D480
    }
    c.edx = R32(c.esp + 0x18u);  // 006C729F mov edx, [esp+0x18]
    c.ebp = R32(0x921F94u);  // 006C72A3 mov ebp, [0x00921F94]
    c.eax = c.edi + c.edx * 1;  // 006C72A9 lea eax, [edi+edx*1]
    c.ebp = c.ebp + 0x884u;  // 006C72AC add ebp, 0x884
    W32(c.esp + 0x14u, c.eax);  // 006C72B2 mov [esp+0x14], eax
    if (c.ebx >= R32(c.ebp + 0x8u)) {  // 006C72B9 jb 0x006C72C7
        c.ecx = c.esi + 0x3u;  // 006C72BB lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C72BE push ecx
        Push(c, c.esi);  // 006C72BF push esi
        c.ecx = c.ebp;  // 006C72C0 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C72C7);  // 006C72C2 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C72C7 mov eax, [ebp]
    c.edx = R32(c.esp + 0x14u);  // 006C72CA mov edx, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006C72CE add eax, edi
    c.eax = R32(c.eax);  // 006C72D0 mov eax, [eax]
    Push(c, c.edx);  // 006C72D2 push edx
    Push(c, c.eax);  // 006C72D3 push eax
    CallAt(c, R32(0x922688u), 0x006C72DA);  // 006C72D4 call [0x00922688]
    c.ebp = R32(0x921F94u);  // 006C72DA mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C72E0 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C72E6 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C72EC add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C72F1 jb 0x006C72FF
        c.eax = c.esi + 0x3u;  // 006C72F3 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C72F6 push eax
        Push(c, c.esi);  // 006C72F7 push esi
        c.ecx = c.ebp;  // 006C72F8 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C72FF);  // 006C72FA call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C72FF mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 006C7302 add eax, edi
    c.eax = R32(c.eax);  // 006C7304 mov eax, [eax]
    Push(c, 0x1u);  // 006C7306 push 0x01
    Push(c, c.eax);  // 006C7308 push eax
    CallAt(c, R32(0x922790u), 0x006C730F);  // 006C7309 call [0x00922790]
    c.ebp = R32(0x921F94u);  // 006C730F mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7315 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C731B add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C7321 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C7326 jb 0x006C7334
        c.ecx = c.esi + 0x3u;  // 006C7328 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C732B push ecx
        Push(c, c.esi);  // 006C732C push esi
        c.ecx = c.ebp;  // 006C732D mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7334);  // 006C732F call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7334 mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 006C7337 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C733A add eax, edi
    Push(c, 0x14u);  // 006C733C push 0x14
    CallAt(c, R32(0x922928u), 0x006C7344);  // 006C733E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C7344 add esp, 0x04
    if (c.eax != 0) {  // 006C7349 jz 0x006C736A
        W32(c.eax, 0x815BA4u);  // 006C734B mov dword ptr [eax], 0x815BA4
        W32(c.eax + 0x4u, 0x6C6780u);  // 006C7351 mov dword ptr [eax+0x04], 0x6C6780
        W32(c.eax + 0x8u, c.ebp);  // 006C7358 mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 006C735B mov byte ptr [eax+0x0C], 0x00
        c.edx = R32(0x922EA0u);  // 006C735F mov edx, [0x00922EA0]
        W32(c.eax + 0x10u, c.edx);  // 006C7365 mov [eax+0x10], edx
        goto loc_006C736C;  // 006C7368 jmp 0x006C736C
    }
    c.eax = 0u;  // 006C736A xor eax, eax
loc_006C736C:
    Push(c, 0x0u);  // 006C736C push 0x00
    Push(c, c.eax);  // 006C736E push eax
    Push(c, c.ebp);  // 006C736F push ebp
    Push(c, 0x0u);  // 006C7370 push 0x00
    Push(c, 0x0u);  // 006C7372 push 0x00
    Push(c, 0x0u);  // 006C7374 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C737C);  // 006C7376 call [0x0092216C]
    Push(c, 0x3E800000u);  // 006C737C push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006C7386);  // 006C7381 call 0x0011E4F0
    c.edx = R32(c.esp + 0x3Cu);  // 006C7386 mov edx, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 006C738A add esp, 0x1C
    c.esi = c.esi + 1u;  // 006C738D inc esi
    c.ecx = 0u;  // 006C738E xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 006C7390 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006C7393 add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006C7398 setl cl
    c.eax = c.ecx;  // 006C739B mov eax, ecx
    if (c.eax != 0) goto loc_006C7214;  // 006C739F jnz 0x006C7214
loc_006C73A5:
    Push(c, 0x0u);  // 006C73A5 push 0x00
    c.ecx = c.esp + 0x14u;  // 006C73A7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x006C73B0);  // 006C73AB call 0x0011D5D0
    Push(c, 0x819088u);  // 006C73B0 push 0x819088
    c.ecx = c.esp + 0x14u;  // 006C73B5 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x9u));  // 006C73B9 mov byte ptr [esp+0x30], 0x09
    CallAt(c, 0x0011DD20, 0x006C73C3);  // 006C73BE call 0x0011DD20
    c.eax = R32(c.esp + 0x10u);  // 006C73C3 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006C73C9 jz 0x006C73D0
        c.eax = c.eax + 0x6u;  // 006C73CB add eax, 0x06
        goto loc_006C73D2;  // 006C73CE jmp 0x006C73D2
    }
    c.eax = 0u;  // 006C73D0 xor eax, eax
loc_006C73D2:
    Push(c, c.eax);  // 006C73D2 push eax
    CallAt(c, R32(0x92214Cu), 0x006C73D9);  // 006C73D3 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006C73D9 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006C73DC lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006C73E0 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x006C73EA);  // 006C73E5 call 0x0011D640
    Push(c, 0x8109E4u);  // 006C73EA push 0x8109E4
    c.ecx = c.esp + 0x18u;  // 006C73EF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C73F8);  // 006C73F3 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006C73F8 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006C73FE mov eax, [edx+0x8A0]
    Push(c, 0x0u);  // 006C7404 push 0x00
    Push(c, 0x0u);  // 006C7406 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006C7408 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006C740C push ecx
    Push(c, c.eax);  // 006C740D push eax
    W8(c.esp + 0x3Cu, uint8_t(0xAu));  // 006C740E mov byte ptr [esp+0x3C], 0x0A
    CallAt(c, R32(0x92220Cu), 0x006C7419);  // 006C7413 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006C7419 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006C741C lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006C7420 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x006C742A);  // 006C7425 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006C742A mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x96Cu);  // 006C742F mov ecx, [eax+0x96C]
    c.esi = R32(c.esp + 0x20u);  // 006C7435 mov esi, [esp+0x20]
    c.edx = 0u;  // 006C7439 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.esi)) ? 1u : 0u);  // 006C743D setl dl
    c.ecx = c.edx;  // 006C7440 mov ecx, edx
    if (c.ecx == 0) goto loc_006C746F;  // 006C7444 jz 0x006C746F
loc_006C7446:
    Push(c, 0x3F000000u);  // 006C7446 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006C7450);  // 006C744B call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006C7450 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x96Cu);  // 006C7455 mov ecx, [eax+0x96C]
    c.esi = R32(c.esp + 0x24u);  // 006C745B mov esi, [esp+0x24]
    c.edx = 0u;  // 006C745F xor edx, edx
    c.esp = c.esp + 0x4u;  // 006C7461 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.esi)) ? 1u : 0u);  // 006C7466 setl dl
    c.ecx = c.edx;  // 006C7469 mov ecx, edx
    if (c.ecx != 0) goto loc_006C7446;  // 006C746D jnz 0x006C7446
loc_006C746F:
    c.eax = R32(c.eax + 0x4u);  // 006C746F mov eax, [eax+0x04]
    Push(c, 0x3C3A3032u);  // 006C7472 push 0x3C3A3032
    Push(c, c.eax);  // 006C7477 push eax
    CallAt(c, R32(0x9221A4u), 0x006C747E);  // 006C7478 call [0x009221A4]
    c.eax = R32(c.esp + 0x20u);  // 006C747E mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 006C7482 add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006C7487 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != 0) {  // 006C748F jz 0x006C749A
        Push(c, c.eax);  // 006C7491 push eax
        CallAt(c, 0x002F5E10, 0x006C7497);  // 006C7492 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C7497 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 006C749A mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 006C749E pop edi
    c.esi = Pop(c);  // 006C749F pop esi
    c.ebp = Pop(c);  // 006C74A0 pop ebp
    W32(c.fs_base, c.ecx);  // 006C74A1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C74A8 pop ebx
    c.esp = c.esp + 0x20u;  // 006C74A9 add esp, 0x20
    return Ret(c);  // 006C74AC ret
}

// BroLvl_omaha_beach_WaitTillLoop_6C74B0 (006C74B0): a piece of FUN_006c6780 (+0xD30); the texts targetname, safe_node3, mine3_enemies, mine_node3, Planted!, OMA_E06L03_ENG_Planted, Take Cover!, SQD_SMI_SPD_10_TakeCover, mine3_finished, objective_complete_2, safe_node4; calls Scr_WaitTill, Scr_Wait, ScriptString_FromText, ScrArray_AppendEntityList, ScriptString_Release, DynArray_Resize, DynArray_ReserveInt0_PROLOGUE, Scr_HashName, ScriptString_FromRep, ScriptString_SetText, ScrWait_NotifyName, Scr_Free; the script interface's 0x922DF4, 0x922D0C, 0x922688, 0x922790, 0x922928, 0x92216C, 0x9221A4, 0x92214C, 0x92220C; a loop; an SEH frame
void BroLvl_omaha_beach_WaitTillLoop_6C74B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006C74B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006C74B6 push 0xFFFFFFFF
    Push(c, 0x35ECA0u);  // 006C74B8 push 0x35ECA0
    Push(c, c.eax);  // 006C74BD push eax
    c.eax = R32(0x921F94u);  // 006C74BE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006C74C3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006C74CA sub esp, 0x14
    Push(c, c.ebx);  // 006C74CD push ebx
    Push(c, c.ebp);  // 006C74CE push ebp
    Push(c, c.esi);  // 006C74CF push esi
    c.esi = 0u;  // 006C74D0 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 006C74D4 push edi
    if (ua != ub) {  // 006C74D5 jz 0x006C74DC
        c.ecx = c.eax + 0x4u;  // 006C74D7 lea ecx, [eax+0x04]
        goto loc_006C74DE;  // 006C74DA jmp 0x006C74DE
    }
    c.ecx = 0u;  // 006C74DC xor ecx, ecx
loc_006C74DE:
    c.eax = 0x3C3A3032u;  // 006C74DE mov eax, 0x3C3A3032
    Push(c, c.eax);  // 006C74E3 push eax
    Push(c, c.ecx);  // 006C74E4 push ecx
    c.ecx = R32(c.ecx);  // 006C74E5 mov ecx, [ecx]
    c.eax = c.esp;  // 006C74E7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006C74E9 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006C74ED mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006C74F4);  // 006C74EF call 0x0011E570
    Push(c, 0x3E800000u);  // 006C74F4 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006C74FE);  // 006C74F9 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006C74FE add esp, 0x0C
    W32(c.esp + 0x18u, c.esi);  // 006C7501 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 006C7505 mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 006C7509 mov [esp+0x20], esi
    Push(c, 0x82DDA8u);  // 006C750D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006C7512 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.esi);  // 006C7516 mov [esp+0x30], esi
    CallAt(c, 0x0011EB50, 0x006C751F);  // 006C751A call 0x0011EB50
    Push(c, 0x81911Cu);  // 006C751F push 0x81911C
    c.ecx = c.esp + 0x14u;  // 006C7524 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006C7528 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011EB50, 0x006C7532);  // 006C752D call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 006C7532 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C7536 push edx
    c.eax = c.esp + 0x18u;  // 006C7537 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006C753B push eax
    c.ecx = c.esp + 0x18u;  // 006C753C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006C7540 push ecx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 006C7541 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011F1B0, 0x006C754B);  // 006C7546 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 006C754B add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006C754E lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006C7552 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x006C755C);  // 006C7557 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006C755C lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 006C7560 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x006C756A);  // 006C7565 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006C756A mov edx, [0x00921F94]
    W32(c.edx + 0x96Cu, c.esi);  // 006C7570 mov [edx+0x96C], esi
    c.edx = R32(c.esp + 0x20u);  // 006C7576 mov edx, [esp+0x20]
    c.eax = 0u;  // 006C757A xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.esi)) ? 1u : 0u);  // 006C757E setnle al
    if (c.eax == c.esi) goto loc_006C7723;  // 006C7583 jz 0x006C7723
    c.edi = 0u;  // 006C7589 xor edi, edi
    c.esi = 0x1u;  // 006C758B mov esi, 0x01
loc_006C7590:
    c.ebp = R32(0x921F94u);  // 006C7590 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7596 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C759C add ebp, 0x884
    c.ebx = c.esi - 0x1u;  // 006C75A2 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 006C75A7 jb 0x006C75B5
        c.eax = c.esi + 0x3u;  // 006C75A9 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C75AC push eax
        Push(c, c.esi);  // 006C75AD push esi
        c.ecx = c.ebp;  // 006C75AE mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C75B5);  // 006C75B0 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C75B5 mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 006C75B8 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C75BB add eax, edi
    Push(c, 0x42000000u);  // 006C75BD push 0x42000000
    Push(c, c.ecx);  // 006C75C2 push ecx
    CallAt(c, R32(0x922DF4u), 0x006C75C9);  // 006C75C3 call [0x00922DF4]
    c.ebp = R32(0x921F94u);  // 006C75C9 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C75CF mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C75D5 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C75DB add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C75E0 jb 0x006C75EE
        c.edx = c.esi + 0x3u;  // 006C75E2 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006C75E5 push edx
        Push(c, c.esi);  // 006C75E6 push esi
        c.ecx = c.ebp;  // 006C75E7 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C75EE);  // 006C75E9 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C75EE mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 006C75F1 add eax, edi
    c.eax = R32(c.eax);  // 006C75F3 mov eax, [eax]
    Push(c, 0x459C4000u);  // 006C75F5 push 0x459C4000
    Push(c, c.eax);  // 006C75FA push eax
    CallAt(c, R32(0x922D0Cu), 0x006C7601);  // 006C75FB call [0x00922D0C]
    c.eax = R32(c.esp + 0x28u);  // 006C7601 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006C7605 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C760A jb 0x006C761A
        c.eax = c.esi + 0x3u;  // 006C760C lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C760F push eax
        Push(c, c.esi);  // 006C7610 push esi
        c.ecx = c.esp + 0x20u;  // 006C7611 lea ecx, [esp+0x20]
        CallAt(c, 0x0045D480, 0x006C761A);  // 006C7615 call 0x0045D480
    }
    c.ebp = R32(0x921F94u);  // 006C761A mov ebp, [0x00921F94]
    c.ecx = R32(c.esp + 0x18u);  // 006C7620 mov ecx, [esp+0x18]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7624 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C762A add ebp, 0x884
    ua = c.ebx; ub = c.eax;
    c.edx = c.edi + c.ecx * 1;  // 006C7632 lea edx, [edi+ecx*1]
    W32(c.esp + 0x14u, c.edx);  // 006C7635 mov [esp+0x14], edx
    if (ua >= ub) {  // 006C7639 jb 0x006C7647
        c.eax = c.esi + 0x3u;  // 006C763B lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C763E push eax
        Push(c, c.esi);  // 006C763F push esi
        c.ecx = c.ebp;  // 006C7640 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7647);  // 006C7642 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7647 mov eax, [ebp]
    c.ecx = R32(c.esp + 0x14u);  // 006C764A mov ecx, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006C764E add eax, edi
    c.eax = R32(c.eax);  // 006C7650 mov eax, [eax]
    Push(c, c.ecx);  // 006C7652 push ecx
    Push(c, c.eax);  // 006C7653 push eax
    CallAt(c, R32(0x922688u), 0x006C765A);  // 006C7654 call [0x00922688]
    c.ebp = R32(0x921F94u);  // 006C765A mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7660 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C7666 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C766C add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C7671 jb 0x006C767F
        c.edx = c.esi + 0x3u;  // 006C7673 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006C7676 push edx
        Push(c, c.esi);  // 006C7677 push esi
        c.ecx = c.ebp;  // 006C7678 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C767F);  // 006C767A call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C767F mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 006C7682 add eax, edi
    c.eax = R32(c.eax);  // 006C7684 mov eax, [eax]
    Push(c, 0x1u);  // 006C7686 push 0x01
    Push(c, c.eax);  // 006C7688 push eax
    CallAt(c, R32(0x922790u), 0x006C768F);  // 006C7689 call [0x00922790]
    c.ebp = R32(0x921F94u);  // 006C768F mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7695 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C769B add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C76A1 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C76A6 jb 0x006C76B4
        c.eax = c.esi + 0x3u;  // 006C76A8 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C76AB push eax
        Push(c, c.esi);  // 006C76AC push esi
        c.ecx = c.ebp;  // 006C76AD mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C76B4);  // 006C76AF call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C76B4 mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 006C76B7 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C76BA add eax, edi
    Push(c, 0x14u);  // 006C76BC push 0x14
    CallAt(c, R32(0x922928u), 0x006C76C4);  // 006C76BE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C76C4 add esp, 0x04
    if (c.eax != 0) {  // 006C76C9 jz 0x006C76EA
        W32(c.eax, 0x815BA4u);  // 006C76CB mov dword ptr [eax], 0x815BA4
        W32(c.eax + 0x4u, 0x6C6780u);  // 006C76D1 mov dword ptr [eax+0x04], 0x6C6780
        W32(c.eax + 0x8u, c.ebp);  // 006C76D8 mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 006C76DB mov byte ptr [eax+0x0C], 0x00
        c.ecx = R32(0x922EA0u);  // 006C76DF mov ecx, [0x00922EA0]
        W32(c.eax + 0x10u, c.ecx);  // 006C76E5 mov [eax+0x10], ecx
        goto loc_006C76EC;  // 006C76E8 jmp 0x006C76EC
    }
    c.eax = 0u;  // 006C76EA xor eax, eax
loc_006C76EC:
    Push(c, 0x0u);  // 006C76EC push 0x00
    Push(c, c.eax);  // 006C76EE push eax
    Push(c, c.ebp);  // 006C76EF push ebp
    Push(c, 0x0u);  // 006C76F0 push 0x00
    Push(c, 0x0u);  // 006C76F2 push 0x00
    Push(c, 0x0u);  // 006C76F4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C76FC);  // 006C76F6 call [0x0092216C]
    Push(c, 0x3E800000u);  // 006C76FC push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006C7706);  // 006C7701 call 0x0011E4F0
    c.ebx = R32(c.esp + 0x3Cu);  // 006C7706 mov ebx, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 006C770A add esp, 0x1C
    c.esi = c.esi + 1u;  // 006C770D inc esi
    c.eax = 0u;  // 006C770E xor eax, eax
    c.edi = c.edi + 0x4u;  // 006C7710 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006C7713 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebx)) ? 1u : 0u);  // 006C7718 setl al
    if (c.eax != 0) goto loc_006C7590;  // 006C771D jnz 0x006C7590
loc_006C7723:
    c.eax = R32(0x921F94u);  // 006C7723 mov eax, [0x00921F94]
    c.edi = 0u;  // 006C7728 xor edi, edi
    if (c.eax != c.edi) {  // 006C772C jz 0x006C7733
        c.esi = c.eax + 0x4u;  // 006C772E lea esi, [eax+0x04]
        goto loc_006C7735;  // 006C7731 jmp 0x006C7735
    }
    c.esi = 0u;  // 006C7733 xor esi, esi
loc_006C7735:
    c.eax = c.esp + 0x14u;  // 006C7735 lea eax, [esp+0x14]
    Push(c, 0x816CC4u);  // 006C7739 push 0x816CC4
    Push(c, c.eax);  // 006C773E push eax
    CallAt(c, 0x0011D890, 0x006C7744);  // 006C773F call 0x0011D890
    c.eax = R32(c.eax);  // 006C7744 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006C7746 mov ecx, [esi]
    Push(c, c.eax);  // 006C7748 push eax
    Push(c, c.ecx);  // 006C7749 push ecx
    CallAt(c, R32(0x9221A4u), 0x006C7750);  // 006C774A call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006C7750 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006C7755 add esp, 0x10
    if (c.eax != c.edi) {  // 006C775A jz 0x006C7761
        c.ecx = c.eax + 0x4u;  // 006C775C lea ecx, [eax+0x04]
        goto loc_006C7763;  // 006C775F jmp 0x006C7763
    }
    c.ecx = 0u;  // 006C7761 xor ecx, ecx
loc_006C7763:
    c.eax = 0xB062D73Cu;  // 006C7763 mov eax, 0xB062D73C
    Push(c, c.eax);  // 006C7768 push eax
    Push(c, c.ecx);  // 006C7769 push ecx
    c.ecx = R32(c.ecx);  // 006C776A mov ecx, [ecx]
    c.eax = c.esp;  // 006C776C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006C776E mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006C7772 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006C7779);  // 006C7774 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006C7779 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006C777C push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006C7781 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C778A);  // 006C7785 call 0x0011EB50
    SetLow8(c.ebx, 0x3u);  // 006C778A mov bl, 0x03
    Push(c, 0x819110u);  // 006C778C push 0x819110
    c.ecx = c.esp + 0x18u;  // 006C7791 lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 006C7795 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011EB50, 0x006C779E);  // 006C7799 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 006C779E lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C77A2 push edx
    c.eax = c.esp + 0x14u;  // 006C77A3 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006C77A7 push eax
    c.ecx = c.esp + 0x1Cu;  // 006C77A8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006C77AC push ecx
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 006C77AD mov byte ptr [esp+0x38], 0x04
    CallAt(c, 0x0011F1B0, 0x006C77B7);  // 006C77B2 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 006C77B7 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 006C77BA lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006C77BE mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006C77C7);  // 006C77C2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006C77C7 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 006C77CB mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x006C77D5);  // 006C77D0 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006C77D5 mov edx, [0x00921F94]
    W32(c.edx + 0x96Cu, c.edi);  // 006C77DB mov [edx+0x96C], edi
    c.ecx = R32(c.esp + 0x20u);  // 006C77E1 mov ecx, [esp+0x20]
    c.eax = 0u;  // 006C77E5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 006C77E9 setnle al
    if (c.eax == c.edi) goto loc_006C79B1;  // 006C77EE jz 0x006C79B1
    c.esi = 0x1u;  // 006C77F4 mov esi, 0x01
    c.esp = c.esp;  // 006C77F9 lea esp, [esp]
loc_006C7800:
    c.ebp = R32(0x921F94u);  // 006C7800 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7806 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C780C add ebp, 0x884
    c.ebx = c.esi - 0x1u;  // 006C7812 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 006C7817 jb 0x006C7825
        c.eax = c.esi + 0x3u;  // 006C7819 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C781C push eax
        Push(c, c.esi);  // 006C781D push esi
        c.ecx = c.ebp;  // 006C781E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7825);  // 006C7820 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7825 mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 006C7828 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C782B add eax, edi
    Push(c, 0x42000000u);  // 006C782D push 0x42000000
    Push(c, c.ecx);  // 006C7832 push ecx
    CallAt(c, R32(0x922DF4u), 0x006C7839);  // 006C7833 call [0x00922DF4]
    c.ebp = R32(0x921F94u);  // 006C7839 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C783F mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C7845 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C784B add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C7850 jb 0x006C785E
        c.edx = c.esi + 0x3u;  // 006C7852 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006C7855 push edx
        Push(c, c.esi);  // 006C7856 push esi
        c.ecx = c.ebp;  // 006C7857 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C785E);  // 006C7859 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C785E mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 006C7861 add eax, edi
    c.eax = R32(c.eax);  // 006C7863 mov eax, [eax]
    Push(c, 0x459C4000u);  // 006C7865 push 0x459C4000
    Push(c, c.eax);  // 006C786A push eax
    CallAt(c, R32(0x922D0Cu), 0x006C7871);  // 006C786B call [0x00922D0C]
    c.eax = R32(c.esp + 0x28u);  // 006C7871 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006C7875 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C787A jb 0x006C788A
        c.eax = c.esi + 0x3u;  // 006C787C lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C787F push eax
        Push(c, c.esi);  // 006C7880 push esi
        c.ecx = c.esp + 0x20u;  // 006C7881 lea ecx, [esp+0x20]
        CallAt(c, 0x0045D480, 0x006C788A);  // 006C7885 call 0x0045D480
    }
    c.ebp = R32(0x921F94u);  // 006C788A mov ebp, [0x00921F94]
    c.ecx = R32(c.esp + 0x18u);  // 006C7890 mov ecx, [esp+0x18]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7894 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C789A add ebp, 0x884
    ua = c.ebx; ub = c.eax;
    c.edx = c.edi + c.ecx * 1;  // 006C78A2 lea edx, [edi+ecx*1]
    W32(c.esp + 0x14u, c.edx);  // 006C78A5 mov [esp+0x14], edx
    if (ua >= ub) {  // 006C78A9 jb 0x006C78B7
        c.eax = c.esi + 0x3u;  // 006C78AB lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C78AE push eax
        Push(c, c.esi);  // 006C78AF push esi
        c.ecx = c.ebp;  // 006C78B0 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C78B7);  // 006C78B2 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C78B7 mov eax, [ebp]
    c.ecx = R32(c.esp + 0x14u);  // 006C78BA mov ecx, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006C78BE add eax, edi
    c.eax = R32(c.eax);  // 006C78C0 mov eax, [eax]
    Push(c, c.ecx);  // 006C78C2 push ecx
    Push(c, c.eax);  // 006C78C3 push eax
    CallAt(c, R32(0x922688u), 0x006C78CA);  // 006C78C4 call [0x00922688]
    c.ebp = R32(0x921F94u);  // 006C78CA mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C78D0 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C78D6 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C78DC add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C78E1 jb 0x006C78EF
        c.edx = c.esi + 0x3u;  // 006C78E3 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006C78E6 push edx
        Push(c, c.esi);  // 006C78E7 push esi
        c.ecx = c.ebp;  // 006C78E8 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C78EF);  // 006C78EA call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C78EF mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 006C78F2 add eax, edi
    c.eax = R32(c.eax);  // 006C78F4 mov eax, [eax]
    Push(c, 0x1u);  // 006C78F6 push 0x01
    Push(c, c.eax);  // 006C78F8 push eax
    CallAt(c, R32(0x922790u), 0x006C78FF);  // 006C78F9 call [0x00922790]
    c.eax = R32(c.esp + 0x28u);  // 006C78FF mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006C7903 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C7908 jb 0x006C7918
        c.edx = c.esi + 0x3u;  // 006C790A lea edx, [esi+0x03]
        Push(c, c.edx);  // 006C790D push edx
        Push(c, c.esi);  // 006C790E push esi
        c.ecx = c.esp + 0x20u;  // 006C790F lea ecx, [esp+0x20]
        CallAt(c, 0x0045D480, 0x006C7918);  // 006C7913 call 0x0045D480
    }
    c.eax = R32(c.esp + 0x18u);  // 006C7918 mov eax, [esp+0x18]
    c.ebp = R32(0x921F94u);  // 006C791C mov ebp, [0x00921F94]
    c.ebp = c.ebp + 0x884u;  // 006C7922 add ebp, 0x884
    c.ecx = c.edi + c.eax * 1;  // 006C7928 lea ecx, [edi+eax*1]
    ua = c.ebx; ub = R32(c.ebp + 0x8u);
    W32(c.esp + 0x14u, c.ecx);  // 006C792E mov [esp+0x14], ecx
    if (ua >= ub) {  // 006C7932 jb 0x006C7940
        c.edx = c.esi + 0x3u;  // 006C7934 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006C7937 push edx
        Push(c, c.esi);  // 006C7938 push esi
        c.ecx = c.ebp;  // 006C7939 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7940);  // 006C793B call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7940 mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 006C7943 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C7946 add eax, edi
    Push(c, 0x14u);  // 006C7948 push 0x14
    CallAt(c, R32(0x922928u), 0x006C7950);  // 006C794A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C7950 add esp, 0x04
    if (c.eax != 0) {  // 006C7955 jz 0x006C7976
        c.ecx = R32(c.esp + 0x14u);  // 006C7957 mov ecx, [esp+0x14]
        W32(c.eax, 0x815BA4u);  // 006C795B mov dword ptr [eax], 0x815BA4
        W32(c.eax + 0x4u, 0x6C6780u);  // 006C7961 mov dword ptr [eax+0x04], 0x6C6780
        W32(c.eax + 0x8u, c.ebp);  // 006C7968 mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 006C796B mov byte ptr [eax+0x0C], 0x01
        c.edx = R32(c.ecx);  // 006C796F mov edx, [ecx]
        W32(c.eax + 0x10u, c.edx);  // 006C7971 mov [eax+0x10], edx
        goto loc_006C7978;  // 006C7974 jmp 0x006C7978
    }
    c.eax = 0u;  // 006C7976 xor eax, eax
loc_006C7978:
    Push(c, 0x0u);  // 006C7978 push 0x00
    Push(c, c.eax);  // 006C797A push eax
    Push(c, c.ebp);  // 006C797B push ebp
    Push(c, 0x0u);  // 006C797C push 0x00
    Push(c, 0x0u);  // 006C797E push 0x00
    Push(c, 0x0u);  // 006C7980 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C7988);  // 006C7982 call [0x0092216C]
    Push(c, 0x3E800000u);  // 006C7988 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006C7992);  // 006C798D call 0x0011E4F0
    c.ecx = R32(c.esp + 0x3Cu);  // 006C7992 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 006C7996 add esp, 0x1C
    c.esi = c.esi + 1u;  // 006C7999 inc esi
    c.edx = 0u;  // 006C799A xor edx, edx
    c.eax = c.esi - 0x1u;  // 006C799C lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006C799F add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006C79A4 setl dl
    c.eax = c.edx;  // 006C79A7 mov eax, edx
    if (c.eax != 0) goto loc_006C7800;  // 006C79AB jnz 0x006C7800
loc_006C79B1:
    c.eax = R32(0x921F94u);  // 006C79B1 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x96Cu);  // 006C79B6 mov eax, [eax+0x96C]
    c.edx = 0u;  // 006C79BC xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006C79C0 setl dl
    c.eax = c.edx;  // 006C79C3 mov eax, edx
    if (c.eax == 0) goto loc_006C79F9;  // 006C79C7 jz 0x006C79F9
    c.esp = c.esp;  // 006C79C9 lea esp, [esp]
loc_006C79D0:
    Push(c, 0x3F000000u);  // 006C79D0 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006C79DA);  // 006C79D5 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006C79DA mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x96Cu);  // 006C79DF mov eax, [eax+0x96C]
    c.edx = R32(c.esp + 0x24u);  // 006C79E5 mov edx, [esp+0x24]
    c.ecx = 0u;  // 006C79E9 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 006C79EB add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006C79F0 setl cl
    c.eax = c.ecx;  // 006C79F3 mov eax, ecx
    if (c.eax != 0) goto loc_006C79D0;  // 006C79F7 jnz 0x006C79D0
loc_006C79F9:
    Push(c, 0x0u);  // 006C79F9 push 0x00
    c.ecx = c.esp + 0x14u;  // 006C79FB lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x006C7A04);  // 006C79FF call 0x0011D5D0
    Push(c, 0x819104u);  // 006C7A04 push 0x819104
    c.ecx = c.esp + 0x14u;  // 006C7A09 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 006C7A0D mov byte ptr [esp+0x30], 0x05
    CallAt(c, 0x0011DD20, 0x006C7A17);  // 006C7A12 call 0x0011DD20
    c.eax = R32(c.esp + 0x10u);  // 006C7A17 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006C7A1D jz 0x006C7A24
        c.eax = c.eax + 0x6u;  // 006C7A1F add eax, 0x06
        goto loc_006C7A26;  // 006C7A22 jmp 0x006C7A26
    }
    c.eax = 0u;  // 006C7A24 xor eax, eax
loc_006C7A26:
    Push(c, c.eax);  // 006C7A26 push eax
    CallAt(c, R32(0x92214Cu), 0x006C7A2D);  // 006C7A27 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006C7A2D add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006C7A30 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 006C7A34 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x006C7A3E);  // 006C7A39 call 0x0011D640
    Push(c, 0x8190A0u);  // 006C7A3E push 0x8190A0
    c.ecx = c.esp + 0x18u;  // 006C7A43 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C7A4C);  // 006C7A47 call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006C7A4C mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x88Cu);  // 006C7A52 mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 006C7A58 add esi, 0x884
    ua = c.eax;
    W8(c.esp + 0x2Cu, uint8_t(0x6u));  // 006C7A60 mov byte ptr [esp+0x2C], 0x06
    if (int32_t(ua) == 0) {  // 006C7A65 jnbe 0x006C7A72
        Push(c, 0x4u);  // 006C7A67 push 0x04
        Push(c, 0x1u);  // 006C7A69 push 0x01
        c.ecx = c.esi;  // 006C7A6B mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C7A72);  // 006C7A6D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006C7A72 mov esi, [esi]
    c.eax = R32(c.esi);  // 006C7A74 mov eax, [esi]
    Push(c, 0x0u);  // 006C7A76 push 0x00
    Push(c, 0x4DC7AA96u);  // 006C7A78 push 0x4DC7AA96
    c.edx = c.esp + 0x1Cu;  // 006C7A7D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006C7A81 push edx
    Push(c, c.eax);  // 006C7A82 push eax
    CallAt(c, R32(0x92220Cu), 0x006C7A89);  // 006C7A83 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006C7A89 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006C7A8C lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 006C7A90 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x006C7A9A);  // 006C7A95 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006C7A9A push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006C7A9F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C7AA8);  // 006C7AA3 call 0x0011EB50
    SetLow8(c.ebx, 0x7u);  // 006C7AA8 mov bl, 0x07
    Push(c, 0x81911Cu);  // 006C7AAA push 0x81911C
    c.ecx = c.esp + 0x18u;  // 006C7AAF lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 006C7AB3 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011EB50, 0x006C7ABC);  // 006C7AB7 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 006C7ABC lea eax, [esp+0x18]
    Push(c, c.eax);  // 006C7AC0 push eax
    c.ecx = c.esp + 0x14u;  // 006C7AC1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006C7AC5 push ecx
    c.edx = c.esp + 0x1Cu;  // 006C7AC6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006C7ACA push edx
    W8(c.esp + 0x38u, uint8_t(0x8u));  // 006C7ACB mov byte ptr [esp+0x38], 0x08
    CallAt(c, 0x0011F1B0, 0x006C7AD5);  // 006C7AD0 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 006C7AD5 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 006C7AD8 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006C7ADC mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006C7AE5);  // 006C7AE0 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006C7AE5 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 006C7AE9 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x006C7AF3);  // 006C7AEE call 0x0011D640
    c.eax = R32(0x921F94u);  // 006C7AF3 mov eax, [0x00921F94]
    W32(c.eax + 0x96Cu, 0x0u);  // 006C7AF8 mov dword ptr [eax+0x96C], 0x00
    c.edx = R32(c.esp + 0x20u);  // 006C7B02 mov edx, [esp+0x20]
    c.eax = 0u;  // 006C7B06 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 006C7B0A setnle al
    if (c.eax == 0) goto loc_006C7CB1;  // 006C7B0F jz 0x006C7CB1
    c.edi = 0u;  // 006C7B15 xor edi, edi
    c.esi = 0x1u;  // 006C7B17 mov esi, 0x01
    c.esp = c.esp;  // 006C7B1C lea esp, [esp]
loc_006C7B20:
    c.ebp = R32(0x921F94u);  // 006C7B20 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7B26 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C7B2C add ebp, 0x884
    c.ebx = c.esi - 0x1u;  // 006C7B32 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 006C7B37 jb 0x006C7B45
        c.ecx = c.esi + 0x3u;  // 006C7B39 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C7B3C push ecx
        Push(c, c.esi);  // 006C7B3D push esi
        c.ecx = c.ebp;  // 006C7B3E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7B45);  // 006C7B40 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7B45 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 006C7B48 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C7B4B add eax, edi
    Push(c, 0x42000000u);  // 006C7B4D push 0x42000000
    Push(c, c.edx);  // 006C7B52 push edx
    CallAt(c, R32(0x922DF4u), 0x006C7B59);  // 006C7B53 call [0x00922DF4]
    c.ebp = R32(0x921F94u);  // 006C7B59 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7B5F mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C7B65 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C7B6B add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C7B70 jb 0x006C7B7E
        c.eax = c.esi + 0x3u;  // 006C7B72 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C7B75 push eax
        Push(c, c.esi);  // 006C7B76 push esi
        c.ecx = c.ebp;  // 006C7B77 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7B7E);  // 006C7B79 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7B7E mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 006C7B81 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C7B84 add eax, edi
    Push(c, 0x459C4000u);  // 006C7B86 push 0x459C4000
    Push(c, c.ecx);  // 006C7B8B push ecx
    CallAt(c, R32(0x922D0Cu), 0x006C7B92);  // 006C7B8C call [0x00922D0C]
    c.eax = R32(c.esp + 0x28u);  // 006C7B92 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006C7B96 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C7B9B jb 0x006C7BAB
        c.ecx = c.esi + 0x3u;  // 006C7B9D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C7BA0 push ecx
        Push(c, c.esi);  // 006C7BA1 push esi
        c.ecx = c.esp + 0x20u;  // 006C7BA2 lea ecx, [esp+0x20]
        CallAt(c, 0x0045D480, 0x006C7BAB);  // 006C7BA6 call 0x0045D480
    }
    c.edx = R32(c.esp + 0x18u);  // 006C7BAB mov edx, [esp+0x18]
    c.ebp = R32(0x921F94u);  // 006C7BAF mov ebp, [0x00921F94]
    c.eax = c.edi + c.edx * 1;  // 006C7BB5 lea eax, [edi+edx*1]
    c.ebp = c.ebp + 0x884u;  // 006C7BB8 add ebp, 0x884
    W32(c.esp + 0x14u, c.eax);  // 006C7BBE mov [esp+0x14], eax
    if (c.ebx >= R32(c.ebp + 0x8u)) {  // 006C7BC5 jb 0x006C7BD3
        c.ecx = c.esi + 0x3u;  // 006C7BC7 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C7BCA push ecx
        Push(c, c.esi);  // 006C7BCB push esi
        c.ecx = c.ebp;  // 006C7BCC mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7BD3);  // 006C7BCE call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7BD3 mov eax, [ebp]
    c.edx = R32(c.esp + 0x14u);  // 006C7BD6 mov edx, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006C7BDA add eax, edi
    c.eax = R32(c.eax);  // 006C7BDC mov eax, [eax]
    Push(c, c.edx);  // 006C7BDE push edx
    Push(c, c.eax);  // 006C7BDF push eax
    CallAt(c, R32(0x922688u), 0x006C7BE6);  // 006C7BE0 call [0x00922688]
    c.ebp = R32(0x921F94u);  // 006C7BE6 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7BEC mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C7BF2 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C7BF8 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C7BFD jb 0x006C7C0B
        c.eax = c.esi + 0x3u;  // 006C7BFF lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C7C02 push eax
        Push(c, c.esi);  // 006C7C03 push esi
        c.ecx = c.ebp;  // 006C7C04 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7C0B);  // 006C7C06 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7C0B mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 006C7C0E add eax, edi
    c.eax = R32(c.eax);  // 006C7C10 mov eax, [eax]
    Push(c, 0x1u);  // 006C7C12 push 0x01
    Push(c, c.eax);  // 006C7C14 push eax
    CallAt(c, R32(0x922790u), 0x006C7C1B);  // 006C7C15 call [0x00922790]
    c.ebp = R32(0x921F94u);  // 006C7C1B mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7C21 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C7C27 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C7C2D add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C7C32 jb 0x006C7C40
        c.ecx = c.esi + 0x3u;  // 006C7C34 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C7C37 push ecx
        Push(c, c.esi);  // 006C7C38 push esi
        c.ecx = c.ebp;  // 006C7C39 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7C40);  // 006C7C3B call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7C40 mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 006C7C43 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C7C46 add eax, edi
    Push(c, 0x14u);  // 006C7C48 push 0x14
    CallAt(c, R32(0x922928u), 0x006C7C50);  // 006C7C4A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C7C50 add esp, 0x04
    if (c.eax != 0) {  // 006C7C55 jz 0x006C7C76
        W32(c.eax, 0x815BA4u);  // 006C7C57 mov dword ptr [eax], 0x815BA4
        W32(c.eax + 0x4u, 0x6C6780u);  // 006C7C5D mov dword ptr [eax+0x04], 0x6C6780
        W32(c.eax + 0x8u, c.ebp);  // 006C7C64 mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 006C7C67 mov byte ptr [eax+0x0C], 0x00
        c.edx = R32(0x922EA0u);  // 006C7C6B mov edx, [0x00922EA0]
        W32(c.eax + 0x10u, c.edx);  // 006C7C71 mov [eax+0x10], edx
        goto loc_006C7C78;  // 006C7C74 jmp 0x006C7C78
    }
    c.eax = 0u;  // 006C7C76 xor eax, eax
loc_006C7C78:
    Push(c, 0x0u);  // 006C7C78 push 0x00
    Push(c, c.eax);  // 006C7C7A push eax
    Push(c, c.ebp);  // 006C7C7B push ebp
    Push(c, 0x0u);  // 006C7C7C push 0x00
    Push(c, 0x0u);  // 006C7C7E push 0x00
    Push(c, 0x0u);  // 006C7C80 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C7C88);  // 006C7C82 call [0x0092216C]
    Push(c, 0x3E800000u);  // 006C7C88 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006C7C92);  // 006C7C8D call 0x0011E4F0
    c.edx = R32(c.esp + 0x3Cu);  // 006C7C92 mov edx, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 006C7C96 add esp, 0x1C
    c.esi = c.esi + 1u;  // 006C7C99 inc esi
    c.ecx = 0u;  // 006C7C9A xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 006C7C9C lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006C7C9F add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006C7CA4 setl cl
    c.eax = c.ecx;  // 006C7CA7 mov eax, ecx
    if (c.eax != 0) goto loc_006C7B20;  // 006C7CAB jnz 0x006C7B20
loc_006C7CB1:
    Push(c, 0x0u);  // 006C7CB1 push 0x00
    c.ecx = c.esp + 0x14u;  // 006C7CB3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x006C7CBC);  // 006C7CB7 call 0x0011D5D0
    Push(c, 0x8190F8u);  // 006C7CBC push 0x8190F8
    c.ecx = c.esp + 0x14u;  // 006C7CC1 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x9u));  // 006C7CC5 mov byte ptr [esp+0x30], 0x09
    CallAt(c, 0x0011DD20, 0x006C7CCF);  // 006C7CCA call 0x0011DD20
    c.eax = R32(c.esp + 0x10u);  // 006C7CCF mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006C7CD5 jz 0x006C7CDC
        c.eax = c.eax + 0x6u;  // 006C7CD7 add eax, 0x06
        goto loc_006C7CDE;  // 006C7CDA jmp 0x006C7CDE
    }
    c.eax = 0u;  // 006C7CDC xor eax, eax
loc_006C7CDE:
    Push(c, c.eax);  // 006C7CDE push eax
    CallAt(c, R32(0x92214Cu), 0x006C7CE5);  // 006C7CDF call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006C7CE5 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006C7CE8 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 006C7CEC mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x006C7CF6);  // 006C7CF1 call 0x0011D640
    Push(c, 0x81863Cu);  // 006C7CF6 push 0x81863C
    c.ecx = c.esp + 0x18u;  // 006C7CFB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C7D04);  // 006C7CFF call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006C7D04 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006C7D0A mov eax, [edx+0x968]
    Push(c, 0x0u);  // 006C7D10 push 0x00
    Push(c, 0x0u);  // 006C7D12 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006C7D14 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006C7D18 push ecx
    Push(c, c.eax);  // 006C7D19 push eax
    W8(c.esp + 0x3Cu, uint8_t(0xAu));  // 006C7D1A mov byte ptr [esp+0x3C], 0x0A
    CallAt(c, R32(0x92220Cu), 0x006C7D25);  // 006C7D1F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006C7D25 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006C7D28 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 006C7D2C mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x006C7D36);  // 006C7D31 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006C7D36 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x96Cu);  // 006C7D3C mov eax, [edx+0x96C]
    c.edx = R32(c.esp + 0x20u);  // 006C7D42 mov edx, [esp+0x20]
    c.ecx = 0u;  // 006C7D46 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006C7D4A setl cl
    c.eax = c.ecx;  // 006C7D4D mov eax, ecx
    if (c.eax == 0) goto loc_006C7D7D;  // 006C7D51 jz 0x006C7D7D
loc_006C7D53:
    Push(c, 0x3F000000u);  // 006C7D53 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006C7D5D);  // 006C7D58 call 0x0011E4F0
    c.edx = R32(0x921F94u);  // 006C7D5D mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x96Cu);  // 006C7D63 mov eax, [edx+0x96C]
    c.edx = R32(c.esp + 0x24u);  // 006C7D69 mov edx, [esp+0x24]
    c.ecx = 0u;  // 006C7D6D xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 006C7D6F add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006C7D74 setl cl
    c.eax = c.ecx;  // 006C7D77 mov eax, ecx
    if (c.eax != 0) goto loc_006C7D53;  // 006C7D7B jnz 0x006C7D53
loc_006C7D7D:
    Push(c, 0x3F800000u);  // 006C7D7D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006C7D87);  // 006C7D82 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006C7D87 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006C7D8C add esp, 0x04
    if (c.eax != 0) {  // 006C7D91 jz 0x006C7D98
        c.esi = c.eax + 0x4u;  // 006C7D93 lea esi, [eax+0x04]
        goto loc_006C7D9A;  // 006C7D96 jmp 0x006C7D9A
    }
    c.esi = 0u;  // 006C7D98 xor esi, esi
loc_006C7D9A:
    c.edx = c.esp + 0x14u;  // 006C7D9A lea edx, [esp+0x14]
    Push(c, 0x8190E8u);  // 006C7D9E push 0x8190E8
    Push(c, c.edx);  // 006C7DA3 push edx
    CallAt(c, 0x0011D890, 0x006C7DA9);  // 006C7DA4 call 0x0011D890
    c.eax = R32(c.eax);  // 006C7DA9 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006C7DAB mov ecx, [esi]
    Push(c, c.eax);  // 006C7DAD push eax
    Push(c, c.ecx);  // 006C7DAE push ecx
    CallAt(c, R32(0x9221A4u), 0x006C7DB5);  // 006C7DAF call [0x009221A4]
    Push(c, 0x3F800000u);  // 006C7DB5 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006C7DBF);  // 006C7DBA call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006C7DBF mov eax, [0x00921F94]
    c.esp = c.esp + 0x14u;  // 006C7DC4 add esp, 0x14
    if (c.eax != 0) {  // 006C7DC9 jz 0x006C7DD0
        c.eax = c.eax + 0x4u;  // 006C7DCB add eax, 0x04
        goto loc_006C7DD2;  // 006C7DCE jmp 0x006C7DD2
    }
    c.eax = 0u;  // 006C7DD0 xor eax, eax
loc_006C7DD2:
    c.eax = R32(c.eax);  // 006C7DD2 mov eax, [eax]
    Push(c, 0xC4D4F092u);  // 006C7DD4 push 0xC4D4F092
    Push(c, c.eax);  // 006C7DD9 push eax
    CallAt(c, R32(0x9221A4u), 0x006C7DE0);  // 006C7DDA call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006C7DE0 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006C7DE5 add esp, 0x08
    if (c.eax != 0) {  // 006C7DEA jz 0x006C7DF1
        c.ecx = c.eax + 0x4u;  // 006C7DEC lea ecx, [eax+0x04]
        goto loc_006C7DF3;  // 006C7DEF jmp 0x006C7DF3
    }
    c.ecx = 0u;  // 006C7DF1 xor ecx, ecx
loc_006C7DF3:
    Push(c, 0x815D20u);  // 006C7DF3 push 0x815D20
    Push(c, c.ecx);  // 006C7DF8 push ecx
    c.ecx = R32(c.ecx);  // 006C7DF9 mov ecx, [ecx]
    c.eax = c.esp;  // 006C7DFB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006C7DFD mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006C7E01 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006C7E08);  // 006C7E03 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C7E08 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006C7E0B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006C7E10 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C7E19);  // 006C7E14 call 0x0011EB50
    SetLow8(c.ebx, 0xBu);  // 006C7E19 mov bl, 0x0B
    Push(c, 0x8190DCu);  // 006C7E1B push 0x8190DC
    c.ecx = c.esp + 0x18u;  // 006C7E20 lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 006C7E24 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011EB50, 0x006C7E2D);  // 006C7E28 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 006C7E2D lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C7E31 push edx
    c.eax = c.esp + 0x14u;  // 006C7E32 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006C7E36 push eax
    c.ecx = c.esp + 0x1Cu;  // 006C7E37 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006C7E3B push ecx
    W8(c.esp + 0x38u, uint8_t(0xCu));  // 006C7E3C mov byte ptr [esp+0x38], 0x0C
    CallAt(c, 0x0011F1B0, 0x006C7E46);  // 006C7E41 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 006C7E46 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 006C7E49 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006C7E4D mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006C7E56);  // 006C7E51 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006C7E56 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 006C7E5A mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x006C7E64);  // 006C7E5F call 0x0011D640
    c.edx = R32(0x921F94u);  // 006C7E64 mov edx, [0x00921F94]
    W32(c.edx + 0x96Cu, 0x0u);  // 006C7E6A mov dword ptr [edx+0x96C], 0x00
    c.ecx = R32(c.esp + 0x20u);  // 006C7E74 mov ecx, [esp+0x20]
    c.eax = 0u;  // 006C7E78 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 006C7E7C setnle al
    if (c.eax == 0) goto loc_006C7FEE;  // 006C7E81 jz 0x006C7FEE
    c.edi = 0u;  // 006C7E87 xor edi, edi
    c.esi = 0x1u;  // 006C7E89 mov esi, 0x01
    c.edi = c.edi;  // 006C7E8E mov edi, edi
loc_006C7E90:
    c.ebp = R32(0x921F94u);  // 006C7E90 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7E96 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C7E9C add ebp, 0x884
    c.ebx = c.esi - 0x1u;  // 006C7EA2 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 006C7EA7 jb 0x006C7EB5
        c.eax = c.esi + 0x3u;  // 006C7EA9 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C7EAC push eax
        Push(c, c.esi);  // 006C7EAD push esi
        c.ecx = c.ebp;  // 006C7EAE mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7EB5);  // 006C7EB0 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7EB5 mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 006C7EB8 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C7EBB add eax, edi
    Push(c, 0x42000000u);  // 006C7EBD push 0x42000000
    Push(c, c.ecx);  // 006C7EC2 push ecx
    CallAt(c, R32(0x922DF4u), 0x006C7EC9);  // 006C7EC3 call [0x00922DF4]
    c.ebp = R32(0x921F94u);  // 006C7EC9 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7ECF mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C7ED5 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C7EDB add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C7EE0 jb 0x006C7EEE
        c.edx = c.esi + 0x3u;  // 006C7EE2 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006C7EE5 push edx
        Push(c, c.esi);  // 006C7EE6 push esi
        c.ecx = c.ebp;  // 006C7EE7 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7EEE);  // 006C7EE9 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7EEE mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 006C7EF1 add eax, edi
    c.eax = R32(c.eax);  // 006C7EF3 mov eax, [eax]
    Push(c, 0x459C4000u);  // 006C7EF5 push 0x459C4000
    Push(c, c.eax);  // 006C7EFA push eax
    CallAt(c, R32(0x922D0Cu), 0x006C7F01);  // 006C7EFB call [0x00922D0C]
    c.eax = R32(c.esp + 0x28u);  // 006C7F01 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006C7F05 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C7F0A jb 0x006C7F1A
        c.eax = c.esi + 0x3u;  // 006C7F0C lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C7F0F push eax
        Push(c, c.esi);  // 006C7F10 push esi
        c.ecx = c.esp + 0x20u;  // 006C7F11 lea ecx, [esp+0x20]
        CallAt(c, 0x0045D480, 0x006C7F1A);  // 006C7F15 call 0x0045D480
    }
    c.ebp = R32(0x921F94u);  // 006C7F1A mov ebp, [0x00921F94]
    c.ecx = R32(c.esp + 0x18u);  // 006C7F20 mov ecx, [esp+0x18]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7F24 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C7F2A add ebp, 0x884
    ua = c.ebx; ub = c.eax;
    c.edx = c.edi + c.ecx * 1;  // 006C7F32 lea edx, [edi+ecx*1]
    W32(c.esp + 0x14u, c.edx);  // 006C7F35 mov [esp+0x14], edx
    if (ua >= ub) {  // 006C7F39 jb 0x006C7F47
        c.eax = c.esi + 0x3u;  // 006C7F3B lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C7F3E push eax
        Push(c, c.esi);  // 006C7F3F push esi
        c.ecx = c.ebp;  // 006C7F40 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7F47);  // 006C7F42 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7F47 mov eax, [ebp]
    c.ecx = R32(c.esp + 0x14u);  // 006C7F4A mov ecx, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006C7F4E add eax, edi
    c.eax = R32(c.eax);  // 006C7F50 mov eax, [eax]
    Push(c, c.ecx);  // 006C7F52 push ecx
    Push(c, c.eax);  // 006C7F53 push eax
    CallAt(c, R32(0x922688u), 0x006C7F5A);  // 006C7F54 call [0x00922688]
    c.ebp = R32(0x921F94u);  // 006C7F5A mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C7F60 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C7F66 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C7F6C add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C7F71 jb 0x006C7F7F
        c.edx = c.esi + 0x3u;  // 006C7F73 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006C7F76 push edx
        Push(c, c.esi);  // 006C7F77 push esi
        c.ecx = c.ebp;  // 006C7F78 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C7F7F);  // 006C7F7A call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C7F7F mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 006C7F82 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C7F85 add eax, edi
    Push(c, 0x14u);  // 006C7F87 push 0x14
    CallAt(c, R32(0x922928u), 0x006C7F8F);  // 006C7F89 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C7F8F add esp, 0x04
    if (c.eax != 0) {  // 006C7F94 jz 0x006C7FB5
        W32(c.eax, 0x815BA4u);  // 006C7F96 mov dword ptr [eax], 0x815BA4
        W32(c.eax + 0x4u, 0x6C6780u);  // 006C7F9C mov dword ptr [eax+0x04], 0x6C6780
        W32(c.eax + 0x8u, c.ebp);  // 006C7FA3 mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 006C7FA6 mov byte ptr [eax+0x0C], 0x00
        c.ecx = R32(0x922EA0u);  // 006C7FAA mov ecx, [0x00922EA0]
        W32(c.eax + 0x10u, c.ecx);  // 006C7FB0 mov [eax+0x10], ecx
        goto loc_006C7FB7;  // 006C7FB3 jmp 0x006C7FB7
    }
    c.eax = 0u;  // 006C7FB5 xor eax, eax
loc_006C7FB7:
    Push(c, 0x0u);  // 006C7FB7 push 0x00
    Push(c, c.eax);  // 006C7FB9 push eax
    Push(c, c.ebp);  // 006C7FBA push ebp
    Push(c, 0x0u);  // 006C7FBB push 0x00
    Push(c, 0x0u);  // 006C7FBD push 0x00
    Push(c, 0x0u);  // 006C7FBF push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C7FC7);  // 006C7FC1 call [0x0092216C]
    Push(c, 0x3E800000u);  // 006C7FC7 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006C7FD1);  // 006C7FCC call 0x0011E4F0
    c.ecx = R32(c.esp + 0x3Cu);  // 006C7FD1 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 006C7FD5 add esp, 0x1C
    c.esi = c.esi + 1u;  // 006C7FD8 inc esi
    c.eax = 0u;  // 006C7FD9 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006C7FDB add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006C7FDE lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006C7FE3 setl al
    if (c.eax != 0) goto loc_006C7E90;  // 006C7FE8 jnz 0x006C7E90
loc_006C7FEE:
    c.eax = R32(0x921F94u);  // 006C7FEE mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x96Cu);  // 006C7FF3 mov eax, [eax+0x96C]
    c.edx = 0u;  // 006C7FF9 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006C7FFD setl dl
    c.eax = c.edx;  // 006C8000 mov eax, edx
    if (c.eax == 0) goto loc_006C802F;  // 006C8004 jz 0x006C802F
loc_006C8006:
    Push(c, 0x3F000000u);  // 006C8006 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006C8010);  // 006C800B call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006C8010 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x96Cu);  // 006C8015 mov eax, [eax+0x96C]
    c.edx = R32(c.esp + 0x24u);  // 006C801B mov edx, [esp+0x24]
    c.ecx = 0u;  // 006C801F xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 006C8021 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006C8026 setl cl
    c.eax = c.ecx;  // 006C8029 mov eax, ecx
    if (c.eax != 0) goto loc_006C8006;  // 006C802D jnz 0x006C8006
loc_006C802F:
    c.eax = R32(c.esp + 0x18u);  // 006C802F mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006C8035 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != 0) {  // 006C803D jz 0x006C8048
        Push(c, c.eax);  // 006C803F push eax
        CallAt(c, 0x002F5E10, 0x006C8045);  // 006C8040 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C8045 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 006C8048 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 006C804C pop edi
    c.esi = Pop(c);  // 006C804D pop esi
    c.ebp = Pop(c);  // 006C804E pop ebp
    W32(c.fs_base, c.ecx);  // 006C804F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C8056 pop ebx
    c.esp = c.esp + 0x20u;  // 006C8057 add esp, 0x20
    return Ret(c);  // 006C805A ret
}

// BroLvl_omaha_beach_BarricadeEngineers_WaitNotifyLoop_6C8060 (006C8060): the texts barricade_engineer, finished spawning, targetname, chain_blow_barricade, Cover those engineers, goddammit!, OMA_E04L02_HAW_CoverThose, PROTECT THE ENGINEER, goal, nice shooting!, SQD_SMI_CHA_01_NiceShooti, barricade_explosive, generic_human, engineer, EXPLOSIVES PLANTED, OMA_E06L03_ENG_Planted, ateam, engineer_detonate, GET BACK, I'M GONNA BLOW IT!, OMA_E06L04_ENG_GetBackImG, barricade_explode; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_Wait, ScrCall_SendGameMessageBoldCStr_KASSPASS, ScrHandle_GetString2B48, ScriptString_FromRep, ScriptString_SetText, BroLvl_omaha_beach_AboveBarricadeEnemies, ScrHandle_GetString2AA0, ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScrString_AppendInt, DynArray_ReserveInt0_PROLOGUE, ScriptString_Copy, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, BroLvl_omaheach_RunOn_6A49A0, ScrCall_SendGameMessageBoldCStr_GELA, DynArray_Resize, Scr_WaitTill, Scr_HashName, Mission_Call128430_Undef, Scr_Free; the script interface's 0x9221C4, 0x922520, 0x92254C, 0x922DF4, 0x922D0C, 0x922E0C, 0x922928, 0x92216C, 0x9221CC, 0x922618, 0x92220C, 0x92214C, 0x922688, 0x922790, 0x9225F0, 0x922C44, 0x922564, 0x922D24, 0x9221A4, 0x922210; a loop; an SEH frame
void BroLvl_omaha_beach_BarricadeEngineers_WaitNotifyLoop_6C8060(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006C8060 push 0xFFFFFFFF
    Push(c, 0x35ED62u);  // 006C8062 push 0x35ED62
    c.eax = R32(c.fs_base);  // 006C8067 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C806D push eax
    W32(c.fs_base, c.esp);  // 006C806E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 006C8075 sub esp, 0x54
    Push(c, c.ebx);  // 006C8078 push ebx
    Push(c, c.ebp);  // 006C8079 push ebp
    Push(c, c.esi);  // 006C807A push esi
    Push(c, c.edi);  // 006C807B push edi
    c.ebx = 0u;  // 006C807C xor ebx, ebx
    Push(c, 0x8191E4u);  // 006C807E push 0x8191E4
    c.ecx = c.esp + 0x18u;  // 006C8083 lea ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.ebx);  // 006C8087 mov [esp+0x20], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006C808B mov [esp+0x14], ebx
    CallAt(c, 0x0011EB50, 0x006C8094);  // 006C808F call 0x0011EB50
    Push(c, c.ebx);  // 006C8094 push ebx
    Push(c, c.ebx);  // 006C8095 push ebx
    Push(c, c.ebx);  // 006C8096 push ebx
    c.eax = c.esp + 0x20u;  // 006C8097 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006C809B push 0xD786B4C
    Push(c, c.eax);  // 006C80A0 push eax
    W32(c.esp + 0x80u, c.ebx);  // 006C80A1 mov [esp+0x80], ebx
    CallAt(c, R32(0x9221C4u), 0x006C80AE);  // 006C80A8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C80AE add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006C80B1 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006C80B5 mov esi, eax
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 006C80B7 mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C80C4);  // 006C80BF call 0x0011D640
    Push(c, c.ebx);  // 006C80C4 push ebx
    Push(c, c.esi);  // 006C80C5 push esi
    CallAt(c, R32(0x922520u), 0x006C80CC);  // 006C80C6 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006C80CC add esp, 0x08
    Push(c, 0x7F6000u);  // 006C80CF push 0x7F6000
    Push(c, c.ecx);  // 006C80D4 push ecx
    c.edi = c.eax;  // 006C80D5 mov edi, eax
    c.eax = c.esp;  // 006C80D7 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006C80D9 mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 006C80DD mov [eax], edi
    CallAt(c, 0x0011E750, 0x006C80E4);  // 006C80DF call 0x0011E750
    Push(c, c.ebx);  // 006C80E4 push ebx
    Push(c, c.edi);  // 006C80E5 push edi
    CallAt(c, R32(0x92254Cu), 0x006C80EC);  // 006C80E6 call [0x0092254C]
    Push(c, 0x40800000u);  // 006C80EC push 0x40800000
    Push(c, c.edi);  // 006C80F1 push edi
    CallAt(c, R32(0x922DF4u), 0x006C80F8);  // 006C80F2 call [0x00922DF4]
    Push(c, 0x459C4000u);  // 006C80F8 push 0x459C4000
    Push(c, c.edi);  // 006C80FD push edi
    CallAt(c, R32(0x922D0Cu), 0x006C8104);  // 006C80FE call [0x00922D0C]
    Push(c, 0x1u);  // 006C8104 push 0x01
    Push(c, c.edi);  // 006C8106 push edi
    CallAt(c, R32(0x922E0Cu), 0x006C810D);  // 006C8107 call [0x00922E0C]
    c.eax = R32(0x922EC0u);  // 006C810D mov eax, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 006C8112 movss xmm0, dword ptr [0x00922EAC]
    Push(c, 0x1Cu);  // 006C811A push 0x1C
    c.esi = c.eax;  // 006C811C mov esi, eax
    c.ebx = c.eax;  // 006C811E mov ebx, eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006C8120 movss [esp+0x50], xmm0
    c.ebp = c.eax;  // 006C8126 mov ebp, eax
    CallAt(c, R32(0x922928u), 0x006C812E);  // 006C8128 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 006C812E add esp, 0x2C
    if (c.eax != 0) {  // 006C8133 jz 0x006C8157
        c.ecx = R32(c.esp + 0x24u);  // 006C8135 mov ecx, [esp+0x24]
        W32(c.eax, 0x7F49F8u);  // 006C8139 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 006C813F mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.edi);  // 006C8146 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 006C8149 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.ecx);  // 006C814C mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ebx);  // 006C814F mov [eax+0x14], ebx
        W32(c.eax + 0x18u, c.esi);  // 006C8152 mov [eax+0x18], esi
        goto loc_006C8159;  // 006C8155 jmp 0x006C8159
    }
    c.eax = 0u;  // 006C8157 xor eax, eax
loc_006C8159:
    Push(c, 0x0u);  // 006C8159 push 0x00
    Push(c, c.eax);  // 006C815B push eax
    Push(c, c.edi);  // 006C815C push edi
    Push(c, 0x0u);  // 006C815D push 0x00
    Push(c, 0x0u);  // 006C815F push 0x00
    Push(c, 0x0u);  // 006C8161 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C8169);  // 006C8163 call [0x0092216C]
    Push(c, 0xCu);  // 006C8169 push 0x0C
    CallAt(c, R32(0x922928u), 0x006C8171);  // 006C816B call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006C8171 add esp, 0x1C
    if (c.eax != 0) {  // 006C8176 jz 0x006C818A
        W32(c.eax, 0x7F5BA0u);  // 006C8178 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6952B0u);  // 006C817E mov dword ptr [eax+0x04], 0x6952B0
        W32(c.eax + 0x8u, c.edi);  // 006C8185 mov [eax+0x08], edi
        goto loc_006C818C;  // 006C8188 jmp 0x006C818C
    }
    c.eax = 0u;  // 006C818A xor eax, eax
loc_006C818C:
    Push(c, 0x0u);  // 006C818C push 0x00
    Push(c, c.eax);  // 006C818E push eax
    Push(c, c.edi);  // 006C818F push edi
    Push(c, 0x0u);  // 006C8190 push 0x00
    Push(c, 0x0u);  // 006C8192 push 0x00
    Push(c, 0x0u);  // 006C8194 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C819C);  // 006C8196 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006C819C add esp, 0x18
    Push(c, 0x82DDA8u);  // 006C819F push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006C81A4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006C81AD);  // 006C81A8 call 0x0011EB50
    Push(c, 0x8191CCu);  // 006C81AD push 0x8191CC
    c.ecx = c.esp + 0x18u;  // 006C81B2 lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, 0x1u);  // 006C81B6 mov dword ptr [esp+0x70], 0x01
    CallAt(c, 0x0011EB50, 0x006C81C3);  // 006C81BE call 0x0011EB50
    Push(c, 0x0u);  // 006C81C3 push 0x00
    Push(c, 0x0u);  // 006C81C5 push 0x00
    c.edx = c.esp + 0x20u;  // 006C81C7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006C81CB push edx
    c.eax = c.esp + 0x20u;  // 006C81CC lea eax, [esp+0x20]
    Push(c, c.eax);  // 006C81D0 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x2u));  // 006C81D1 mov byte ptr [esp+0x7C], 0x02
    CallAt(c, R32(0x9221CCu), 0x006C81DC);  // 006C81D6 call [0x009221CC]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006C81DC or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006C81DF add esp, 0x10
    if (c.eax == c.ebp) {  // 006C81E4 jnz 0x006C81E8
        c.eax = 0u;  // 006C81E6 xor eax, eax
    }
    c.ecx = c.esp + 0x14u;  // 006C81E8 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 006C81EC mov [esp+0x1C], eax
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 006C81F0 mov byte ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011D640, 0x006C81FA);  // 006C81F5 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006C81FA lea ecx, [esp+0x18]
    W32(c.esp + 0x6Cu, c.ebp);  // 006C81FE mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x006C8207);  // 006C8202 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006C8207 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x7F8u);  // 006C820D mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0x1Cu;  // 006C8213 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006C8217 push edx
    Push(c, c.eax);  // 006C8218 push eax
    CallAt(c, R32(0x922618u), 0x006C821F);  // 006C8219 call [0x00922618]
    Push(c, 0x41700000u);  // 006C821F push 0x41700000
    CallAt(c, 0x0011E4F0, 0x006C8229);  // 006C8224 call 0x0011E4F0
    Push(c, 0x816E7Cu);  // 006C8229 push 0x816E7C
    CallAt(c, 0x0052CD50, 0x006C8233);  // 006C822E call 0x0052CD50
    c.esp = c.esp + 0x10u;  // 006C8233 add esp, 0x10
    Push(c, 0x816E60u);  // 006C8236 push 0x816E60
    c.ecx = c.esp + 0x1Cu;  // 006C823B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006C8244);  // 006C823F call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006C8244 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006C8249 mov eax, [eax+0x8A0]
    Push(c, 0x0u);  // 006C824F push 0x00
    Push(c, 0x0u);  // 006C8251 push 0x00
    c.ecx = c.esp + 0x20u;  // 006C8253 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006C8257 push ecx
    Push(c, c.eax);  // 006C8258 push eax
    W32(c.esp + 0x7Cu, 0x3u);  // 006C8259 mov dword ptr [esp+0x7C], 0x03
    CallAt(c, R32(0x92220Cu), 0x006C8267);  // 006C8261 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006C8267 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006C826A lea ecx, [esp+0x18]
    W32(c.esp + 0x6Cu, c.ebp);  // 006C826E mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x006C8277);  // 006C8272 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006C8277 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006C827C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006C8285);  // 006C8280 call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 006C8285 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006C8289 push edx
    c.ecx = c.esp + 0x78u;  // 006C828A lea ecx, [esp+0x78]
    W32(c.esp + 0x70u, 0x4u);  // 006C828E mov dword ptr [esp+0x70], 0x04
    CallAt(c, 0x00119E50, 0x006C829B);  // 006C8296 call 0x00119E50
    Push(c, 0x0u);  // 006C829B push 0x00
    Push(c, 0x0u);  // 006C829D push 0x00
    c.ecx = c.esp + 0x20u;  // 006C829F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006C82A3 push ecx
    Push(c, c.eax);  // 006C82A4 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 006C82A5 mov byte ptr [esp+0x7C], 0x05
    CallAt(c, R32(0x9221CCu), 0x006C82B0);  // 006C82AA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006C82B0 add esp, 0x10
    if (c.eax == c.ebp) {  // 006C82B5 jnz 0x006C82B9
        c.eax = 0u;  // 006C82B7 xor eax, eax
    }
    c.ecx = c.esp + 0x24u;  // 006C82B9 lea ecx, [esp+0x24]
    W32(c.esp + 0x10u, c.eax);  // 006C82BD mov [esp+0x10], eax
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 006C82C1 mov byte ptr [esp+0x6C], 0x04
    CallAt(c, 0x0011D640, 0x006C82CB);  // 006C82C6 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006C82CB lea ecx, [esp+0x18]
    W32(c.esp + 0x6Cu, c.ebp);  // 006C82CF mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x006C82D8);  // 006C82D3 call 0x0011D640
loc_006C82D8:
    c.esi = 0u;  // 006C82D8 xor esi, esi
    Push(c, c.esi);  // 006C82DA push esi
    c.ecx = c.esp + 0x18u;  // 006C82DB lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5D0, 0x006C82E4);  // 006C82DF call 0x0011D5D0
    Push(c, 0x8191B4u);  // 006C82E4 push 0x8191B4
    c.ecx = c.esp + 0x18u;  // 006C82E9 lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, 0x6u);  // 006C82ED mov dword ptr [esp+0x70], 0x06
    CallAt(c, 0x0011DD20, 0x006C82FA);  // 006C82F5 call 0x0011DD20
    c.eax = R32(c.esp + 0x14u);  // 006C82FA mov eax, [esp+0x14]
    if (c.eax != c.esi) {  // 006C8300 jz 0x006C8307
        c.eax = c.eax + 0x6u;  // 006C8302 add eax, 0x06
        goto loc_006C8309;  // 006C8305 jmp 0x006C8309
    }
    c.eax = 0u;  // 006C8307 xor eax, eax
loc_006C8309:
    Push(c, c.eax);  // 006C8309 push eax
    CallAt(c, R32(0x92214Cu), 0x006C8310);  // 006C830A call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006C8310 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006C8313 lea ecx, [esp+0x14]
    W32(c.esp + 0x6Cu, c.ebp);  // 006C8317 mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x006C8320);  // 006C831B call 0x0011D640
    c.edx = c.esp + 0x10u;  // 006C8320 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006C8324 push edx
    Push(c, c.edi);  // 006C8325 push edi
    CallAt(c, R32(0x922688u), 0x006C832C);  // 006C8326 call [0x00922688]
    Push(c, 0x1u);  // 006C832C push 0x01
    Push(c, c.edi);  // 006C832E push edi
    CallAt(c, R32(0x922790u), 0x006C8335);  // 006C832F call [0x00922790]
    c.esp = c.esp + 0x10u;  // 006C8335 add esp, 0x10
    Push(c, 0x83AD18u);  // 006C8338 push 0x83AD18
    Push(c, c.ecx);  // 006C833D push ecx
    c.eax = c.esp;  // 006C833E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006C8340 mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 006C8344 mov [eax], edi
    CallAt(c, 0x0011E750, 0x006C834B);  // 006C8346 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C834B add esp, 0x08
    CallAt(c, 0x006A0D60, 0x006C8353);  // 006C834E call 0x006A0D60
    c.eax = c.esp + 0x24u;  // 006C8353 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006C8357 push eax
    c.ecx = c.esp + 0x14u;  // 006C8358 lea ecx, [esp+0x14]
    CallAt(c, 0x00119A80, 0x006C8361);  // 006C835C call 0x00119A80
    ua = R32(c.eax); ub = c.esi;
    c.ecx = c.esp + 0x24u;  // 006C8363 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006C8367 setnz bl
    CallAt(c, 0x0011D640, 0x006C836F);  // 006C836A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006C8371 jz 0x006C83D9
        Push(c, 0x82DDA8u);  // 006C8373 push 0x82DDA8
        c.ecx = c.esp + 0x1Cu;  // 006C8378 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x006C8381);  // 006C837C call 0x0011EB50
        c.ecx = c.esp + 0x20u;  // 006C8381 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 006C8385 push ecx
        c.ecx = c.esp + 0x14u;  // 006C8386 lea ecx, [esp+0x14]
        W32(c.esp + 0x70u, 0x7u);  // 006C838A mov dword ptr [esp+0x70], 0x07
        CallAt(c, 0x00119A80, 0x006C8397);  // 006C8392 call 0x00119A80
        Push(c, c.esi);  // 006C8397 push esi
        Push(c, c.esi);  // 006C8398 push esi
        c.edx = c.esp + 0x20u;  // 006C8399 lea edx, [esp+0x20]
        Push(c, c.edx);  // 006C839D push edx
        Push(c, c.eax);  // 006C839E push eax
        W8(c.esp + 0x7Cu, uint8_t(0x8u));  // 006C839F mov byte ptr [esp+0x7C], 0x08
        CallAt(c, R32(0x9221CCu), 0x006C83AA);  // 006C83A4 call [0x009221CC]
        c.esi = c.eax;  // 006C83AA mov esi, eax
        c.esp = c.esp + 0x10u;  // 006C83AC add esp, 0x10
        if (c.esi == c.ebp) {  // 006C83B1 jnz 0x006C83B5
            c.esi = 0u;  // 006C83B3 xor esi, esi
        }
        c.ecx = c.esp + 0x20u;  // 006C83B5 lea ecx, [esp+0x20]
        W8(c.esp + 0x6Cu, uint8_t(0x7u));  // 006C83B9 mov byte ptr [esp+0x6C], 0x07
        CallAt(c, 0x0011D640, 0x006C83C3);  // 006C83BE call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 006C83C3 lea ecx, [esp+0x18]
        W32(c.esp + 0x6Cu, c.ebp);  // 006C83C7 mov [esp+0x6C], ebp
        CallAt(c, 0x0011D640, 0x006C83D0);  // 006C83CB call 0x0011D640
        W32(c.esp + 0x10u, c.esi);  // 006C83D0 mov [esp+0x10], esi
        goto loc_006C82D8;  // 006C83D4 jmp 0x006C82D8
    }
    Push(c, 0x8163B4u);  // 006C83D9 push 0x8163B4
    CallAt(c, 0x005B45B0, 0x006C83E3);  // 006C83DE call 0x005B45B0
    c.esp = c.esp + 0x4u;  // 006C83E3 add esp, 0x04
    Push(c, 0x816398u);  // 006C83E6 push 0x816398
    c.ecx = c.esp + 0x1Cu;  // 006C83EB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006C83F4);  // 006C83EF call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006C83F4 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x968u);  // 006C83F9 mov eax, [eax+0x968]
    Push(c, c.esi);  // 006C83FF push esi
    Push(c, c.esi);  // 006C8400 push esi
    c.ecx = c.esp + 0x20u;  // 006C8401 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006C8405 push ecx
    Push(c, c.eax);  // 006C8406 push eax
    W32(c.esp + 0x7Cu, 0x9u);  // 006C8407 mov dword ptr [esp+0x7C], 0x09
    CallAt(c, R32(0x92220Cu), 0x006C8415);  // 006C840F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006C8415 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006C8418 lea ecx, [esp+0x18]
    W32(c.esp + 0x6Cu, c.ebp);  // 006C841C mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x006C8425);  // 006C8420 call 0x0011D640
    W32(c.esp + 0x58u, c.esi);  // 006C8425 mov [esp+0x58], esi
    W32(c.esp + 0x5Cu, c.esi);  // 006C8429 mov [esp+0x5C], esi
    W32(c.esp + 0x60u, c.esi);  // 006C842D mov [esp+0x60], esi
    W32(c.esp + 0x6Cu, 0xAu);  // 006C8431 mov dword ptr [esp+0x6C], 0x0A
    c.esi = 0x1u;  // 006C8439 mov esi, 0x01
    W32(c.esp + 0x34u, 0x5E5A79B1u);  // 006C843E mov dword ptr [esp+0x34], 0x5E5A79B1
    W32(c.esp + 0x30u, 0x48A69BE1u);  // 006C8446 mov dword ptr [esp+0x30], 0x48A69BE1
    c.edi = c.edi;  // 006C844E mov edi, edi
loc_006C8450:
    Push(c, 0x82DDA8u);  // 006C8450 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006C8455 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006C845E);  // 006C8459 call 0x0011EB50
    Push(c, c.esi);  // 006C845E push esi
    c.edx = c.esp + 0x30u;  // 006C845F lea edx, [esp+0x30]
    Push(c, 0x8191A0u);  // 006C8463 push 0x8191A0
    Push(c, c.edx);  // 006C8468 push edx
    W8(c.esp + 0x78u, uint8_t(0xBu));  // 006C8469 mov byte ptr [esp+0x78], 0x0B
    CallAt(c, 0x0011A7D0, 0x006C8473);  // 006C846E call 0x0011A7D0
    Push(c, 0x0u);  // 006C8473 push 0x00
    Push(c, 0x0u);  // 006C8475 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 006C8477 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006C847B push ecx
    Push(c, c.eax);  // 006C847C push eax
    W8(c.esp + 0x88u, uint8_t(0xCu));  // 006C847D mov byte ptr [esp+0x88], 0x0C
    CallAt(c, R32(0x9221CCu), 0x006C848B);  // 006C8485 call [0x009221CC]
    c.ebp = c.eax;  // 006C848B mov ebp, eax
    c.esp = c.esp + 0x1Cu;  // 006C848D add esp, 0x1C
    if (c.ebp == 0xFFFFFFFFu) {  // 006C8493 jnz 0x006C8497
        c.ebp = 0u;  // 006C8495 xor ebp, ebp
    }
    c.ecx = c.esp + 0x2Cu;  // 006C8497 lea ecx, [esp+0x2C]
    W8(c.esp + 0x6Cu, uint8_t(0xBu));  // 006C849B mov byte ptr [esp+0x6C], 0x0B
    CallAt(c, 0x0011D640, 0x006C84A5);  // 006C84A0 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006C84A5 lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t(0xAu));  // 006C84A9 mov byte ptr [esp+0x6C], 0x0A
    CallAt(c, 0x0011D640, 0x006C84B3);  // 006C84AE call 0x0011D640
    if (c.esi >= R32(c.esp + 0x60u)) {  // 006C84B7 jb 0x006C84CA
        c.eax = c.esi + 0x4u;  // 006C84B9 lea eax, [esi+0x04]
        Push(c, c.eax);  // 006C84BC push eax
        c.ecx = c.esi + 0x1u;  // 006C84BD lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006C84C0 push ecx
        c.ecx = c.esp + 0x60u;  // 006C84C1 lea ecx, [esp+0x60]
        CallAt(c, 0x0045D480, 0x006C84CA);  // 006C84C5 call 0x0045D480
    }
    c.edx = R32(c.esp + 0x58u);  // 006C84CA mov edx, [esp+0x58]
    ua = c.esi; ub = R32(c.esp + 0x60u);
    c.ebx = c.edx + c.esi * 4;  // 006C84D2 lea ebx, [edx+esi*4]
    W32(c.ebx, c.ebp);  // 006C84D5 mov [ebx], ebp
    if (ua >= ub) {  // 006C84D7 jb 0x006C84F1
        c.eax = c.esi + 0x4u;  // 006C84D9 lea eax, [esi+0x04]
        Push(c, c.eax);  // 006C84DC push eax
        c.ecx = c.esi + 0x1u;  // 006C84DD lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006C84E0 push ecx
        c.ecx = c.esp + 0x60u;  // 006C84E1 lea ecx, [esp+0x60]
        CallAt(c, 0x0045D480, 0x006C84EA);  // 006C84E5 call 0x0045D480
        c.edx = R32(c.esp + 0x58u);  // 006C84EA mov edx, [esp+0x58]
        c.ebx = c.edx + c.esi * 4;  // 006C84EE lea ebx, [edx+esi*4]
    }
    Push(c, c.ebx);  // 006C84F1 push ebx
    Push(c, c.edi);  // 006C84F2 push edi
    CallAt(c, R32(0x922688u), 0x006C84F9);  // 006C84F3 call [0x00922688]
    Push(c, 0x1u);  // 006C84F9 push 0x01
    Push(c, c.edi);  // 006C84FB push edi
    CallAt(c, R32(0x922790u), 0x006C8502);  // 006C84FC call [0x00922790]
    c.esp = c.esp + 0x10u;  // 006C8502 add esp, 0x10
    Push(c, 0x83AD18u);  // 006C8505 push 0x83AD18
    Push(c, c.ecx);  // 006C850A push ecx
    c.eax = c.esp;  // 006C850B mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006C850D mov [esp+0x44], esp
    W32(c.eax, c.edi);  // 006C8511 mov [eax], edi
    CallAt(c, 0x0011E750, 0x006C8518);  // 006C8513 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C8518 add esp, 0x08
    Push(c, 0x83A894u);  // 006C851B push 0x83A894
    c.ecx = c.esp + 0x18u;  // 006C8520 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C8529);  // 006C8524 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 006C8529 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006C852D push eax
    Push(c, c.edi);  // 006C852E push edi
    W8(c.esp + 0x74u, uint8_t(0xDu));  // 006C852F mov byte ptr [esp+0x74], 0x0D
    CallAt(c, R32(0x9225F0u), 0x006C853A);  // 006C8534 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006C853A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006C853D lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t(0xAu));  // 006C8541 mov byte ptr [esp+0x6C], 0x0A
    CallAt(c, 0x0011D640, 0x006C854B);  // 006C8546 call 0x0011D640
    Push(c, 0x819194u);  // 006C854B push 0x819194
    c.ecx = c.esp + 0x24u;  // 006C8550 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006C8559);  // 006C8554 call 0x0011EB50
    Push(c, c.ecx);  // 006C8559 push ecx
    c.edx = c.esp + 0x24u;  // 006C855A lea edx, [esp+0x24]
    c.ecx = c.esp;  // 006C855E mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 006C8560 mov [esp+0x40], esp
    Push(c, c.edx);  // 006C8564 push edx
    W8(c.esp + 0x74u, uint8_t(0xEu));  // 006C8565 mov byte ptr [esp+0x74], 0x0E
    CallAt(c, 0x0011D5E0, 0x006C856F);  // 006C856A call 0x0011D5E0
    Push(c, c.edi);  // 006C856F push edi
    CallAt(c, R32(0x922C44u), 0x006C8576);  // 006C8570 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006C8576 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 006C8579 lea ecx, [esp+0x20]
    W8(c.esp + 0x6Cu, uint8_t(0xAu));  // 006C857D mov byte ptr [esp+0x6C], 0x0A
    CallAt(c, 0x0011D640, 0x006C8587);  // 006C8582 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006C8587 mov ecx, [0x00921F94]
    c.eax = c.esp + 0x30u;  // 006C858D lea eax, [esp+0x30]
    Push(c, c.eax);  // 006C8591 push eax
    c.ecx = c.ecx + 0x19Cu;  // 006C8592 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x006C859D);  // 006C8598 call 0x004641E0
    c.ecx = c.esp + 0x34u;  // 006C859D lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006C85A1 push ecx
    c.ebp = c.eax;  // 006C85A2 mov ebp, eax
    c.edx = c.esp + 0x28u;  // 006C85A4 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006C85A8 push edx
    c.ecx = c.ebp;  // 006C85A9 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x006C85B0);  // 006C85AB call 0x0045E6D0
    c.eax = R32(c.ebp + 0x8u);  // 006C85B0 mov eax, [ebp+0x08]
    c.ecx = R32(c.esp + 0x24u);  // 006C85B3 mov ecx, [esp+0x24]
    if (c.ecx == c.eax) {  // 006C85B9 jnz 0x006C85E2
        c.eax = c.esp + 0x40u;  // 006C85BB lea eax, [esp+0x40]
        Push(c, c.eax);  // 006C85BF push eax
        c.ecx = c.esp + 0x50u;  // 006C85C0 lea ecx, [esp+0x50]
        Push(c, c.ecx);  // 006C85C4 push ecx
        c.ecx = c.ebp;  // 006C85C5 mov ecx, ebp
        W32(c.esp + 0x48u, 0x5E5A79B1u);  // 006C85C7 mov dword ptr [esp+0x48], 0x5E5A79B1
        W32(c.esp + 0x4Cu, 0x0u);  // 006C85CF mov dword ptr [esp+0x4C], 0x00
        CallAt(c, 0x004608A0, 0x006C85DC);  // 006C85D7 call 0x004608A0
        c.ecx = R32(c.eax);  // 006C85DC mov ecx, [eax]
        W32(c.esp + 0x24u, c.ecx);  // 006C85DE mov [esp+0x24], ecx
    }
    c.edx = R32(0x8CAB74u);  // 006C85E2 mov edx, [0x008CAB74]
    W32(c.ecx + 0xCu, c.edx);  // 006C85E8 mov [ecx+0x0C], edx
    c.eax = R32(0x921F94u);  // 006C85EB mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006C85F2 jz 0x006C85F9
        c.ebp = c.eax + 0x4u;  // 006C85F4 lea ebp, [eax+0x04]
        goto loc_006C85FB;  // 006C85F7 jmp 0x006C85FB
    }
    c.ebp = 0u;  // 006C85F9 xor ebp, ebp
loc_006C85FB:
    if (c.esi >= R32(c.esp + 0x60u)) {  // 006C85FF jb 0x006C8619
        c.eax = c.esi + 0x4u;  // 006C8601 lea eax, [esi+0x04]
        Push(c, c.eax);  // 006C8604 push eax
        c.ecx = c.esi + 0x1u;  // 006C8605 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006C8608 push ecx
        c.ecx = c.esp + 0x60u;  // 006C8609 lea ecx, [esp+0x60]
        CallAt(c, 0x0045D480, 0x006C8612);  // 006C860D call 0x0045D480
        c.edx = R32(c.esp + 0x58u);  // 006C8612 mov edx, [esp+0x58]
        c.ebx = c.edx + c.esi * 4;  // 006C8616 lea ebx, [edx+esi*4]
    }
    c.eax = R32(c.ebx);  // 006C8619 mov eax, [ebx]
    Push(c, c.eax);  // 006C861B push eax
    Push(c, c.ecx);  // 006C861C push ecx
    c.ecx = c.esp;  // 006C861D mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 006C861F mov [esp+0x44], esp
    Push(c, 0x922E90u);  // 006C8623 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x006C862D);  // 006C8628 call 0x0011D5E0
    c.eax = 0x5E5A79B1u;  // 006C862D mov eax, 0x5E5A79B1
    Push(c, c.eax);  // 006C8632 push eax
    Push(c, c.ecx);  // 006C8633 push ecx
    c.eax = c.esp;  // 006C8634 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006C8636 mov [esp+0x4C], esp
    Push(c, c.ecx);  // 006C863A push ecx
    W32(c.eax, c.edi);  // 006C863B mov [eax], edi
    c.ecx = R32(c.ebp);  // 006C863D mov ecx, [ebp]
    c.eax = c.esp;  // 006C8640 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 006C8642 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 006C8646 mov [eax], ecx
    CallAt(c, 0x006A49A0, 0x006C864D);  // 006C8648 call 0x006A49A0
    c.eax = R32(c.esp + 0x74u);  // 006C864D mov eax, [esp+0x74]
    c.esp = c.esp + 0x14u;  // 006C8651 add esp, 0x14
    if (c.esi >= c.eax) {  // 006C8656 jb 0x006C8670
        c.edx = c.esi + 0x4u;  // 006C8658 lea edx, [esi+0x04]
        Push(c, c.edx);  // 006C865B push edx
        c.eax = c.esi + 0x1u;  // 006C865C lea eax, [esi+0x01]
        Push(c, c.eax);  // 006C865F push eax
        c.ecx = c.esp + 0x60u;  // 006C8660 lea ecx, [esp+0x60]
        CallAt(c, 0x0045D480, 0x006C8669);  // 006C8664 call 0x0045D480
        c.ecx = R32(c.esp + 0x58u);  // 006C8669 mov ecx, [esp+0x58]
        c.ebx = c.ecx + c.esi * 4;  // 006C866D lea ebx, [ecx+esi*4]
    }
    c.edx = c.esp + 0x38u;  // 006C8670 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006C8674 push edx
    c.ecx = c.ebx;  // 006C8675 mov ecx, ebx
    CallAt(c, 0x00119A80, 0x006C867C);  // 006C8677 call 0x00119A80
    Push(c, 0x0u);  // 006C867C push 0x00
    Push(c, 0x0u);  // 006C867E push 0x00
    Push(c, 0x0u);  // 006C8680 push 0x00
    Push(c, 0xD786B4Cu);  // 006C8682 push 0xD786B4C
    Push(c, c.eax);  // 006C8687 push eax
    W8(c.esp + 0x80u, uint8_t(0xFu));  // 006C8688 mov byte ptr [esp+0x80], 0x0F
    CallAt(c, R32(0x9221C4u), 0x006C8696);  // 006C8690 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C8696 add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 006C8699 lea ecx, [esp+0x38]
    c.ebx = c.eax;  // 006C869D mov ebx, eax
    W8(c.esp + 0x6Cu, uint8_t(0xAu));  // 006C869F mov byte ptr [esp+0x6C], 0x0A
    CallAt(c, 0x0011D640, 0x006C86A9);  // 006C86A4 call 0x0011D640
    Push(c, c.ebx);  // 006C86A9 push ebx
    CallAt(c, R32(0x922564u), 0x006C86B0);  // 006C86AA call [0x00922564]
    c.esp = c.esp + 0x4u;  // 006C86B0 add esp, 0x04
    c.esi = c.esi + 1u;  // 006C86B3 inc esi
    c.eax = 0u;  // 006C86B4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x3u)) ? 1u : 0u);  // 006C86B9 setl al
    if (c.eax != 0) goto loc_006C8450;  // 006C86BE jnz 0x006C8450
    Push(c, 0x819180u);  // 006C86C4 push 0x819180
    CallAt(c, 0x006025B0, 0x006C86CE);  // 006C86C9 call 0x006025B0
    c.esp = c.esp + 0x4u;  // 006C86CE add esp, 0x04
    Push(c, 0x8190A0u);  // 006C86D1 push 0x8190A0
    c.ecx = c.esp + 0x28u;  // 006C86D6 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006C86DF);  // 006C86DA call 0x0011EB50
    c.ebx = 0u;  // 006C86DF xor ebx, ebx
    Push(c, c.ebx);  // 006C86E1 push ebx
    Push(c, c.ebx);  // 006C86E2 push ebx
    c.eax = c.esp + 0x2Cu;  // 006C86E3 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006C86E7 push eax
    Push(c, c.edi);  // 006C86E8 push edi
    W8(c.esp + 0x7Cu, uint8_t(0x10u));  // 006C86E9 mov byte ptr [esp+0x7C], 0x10
    CallAt(c, R32(0x92220Cu), 0x006C86F4);  // 006C86EE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006C86F4 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 006C86F7 lea ecx, [esp+0x24]
    W8(c.esp + 0x6Cu, uint8_t(0xAu));  // 006C86FB mov byte ptr [esp+0x6C], 0x0A
    CallAt(c, 0x0011D640, 0x006C8705);  // 006C8700 call 0x0011D640
    Push(c, 0x819178u);  // 006C8705 push 0x819178
    c.ecx = c.esp + 0x28u;  // 006C870A lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006C8713);  // 006C870E call 0x0011EB50
    Push(c, c.ebx);  // 006C8713 push ebx
    Push(c, c.ebx);  // 006C8714 push ebx
    Push(c, c.ebx);  // 006C8715 push ebx
    c.ecx = c.esp + 0x30u;  // 006C8716 lea ecx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 006C871A push 0xD786B4C
    Push(c, c.ecx);  // 006C871F push ecx
    W8(c.esp + 0x80u, uint8_t(0x11u));  // 006C8720 mov byte ptr [esp+0x80], 0x11
    CallAt(c, R32(0x9221C4u), 0x006C872E);  // 006C8728 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C872E add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 006C8731 lea ecx, [esp+0x24]
    W32(c.esp + 0x38u, c.eax);  // 006C8735 mov [esp+0x38], eax
    W8(c.esp + 0x6Cu, uint8_t(0xAu));  // 006C8739 mov byte ptr [esp+0x6C], 0x0A
    CallAt(c, 0x0011D640, 0x006C8743);  // 006C873E call 0x0011D640
    W32(c.esp + 0x4Cu, c.ebx);  // 006C8743 mov [esp+0x4C], ebx
    W32(c.esp + 0x50u, c.ebx);  // 006C8747 mov [esp+0x50], ebx
    W32(c.esp + 0x54u, c.ebx);  // 006C874B mov [esp+0x54], ebx
    W8(c.esp + 0x6Cu, uint8_t(0x12u));  // 006C874F mov byte ptr [esp+0x6C], 0x12
    c.esi = 0x1u;  // 006C8754 mov esi, 0x01
    c.esp = c.esp;  // 006C8759 lea esp, [esp]
loc_006C8760:
    c.edx = R32(c.esp + 0x38u);  // 006C8760 mov edx, [esp+0x38]
    Push(c, 0x0u);  // 006C8764 push 0x00
    Push(c, c.edx);  // 006C8766 push edx
    CallAt(c, R32(0x922520u), 0x006C876D);  // 006C8767 call [0x00922520]
    c.ecx = R32(c.esp + 0x5Cu);  // 006C876D mov ecx, [esp+0x5C]
    W32(c.esp + 0x3Cu, c.eax);  // 006C8771 mov [esp+0x3C], eax
    c.eax = c.esi - 0x1u;  // 006C8775 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 006C8778 add esp, 0x08
    if (c.eax < c.ecx) {  // 006C877D jnb 0x006C8788
        c.eax = R32(c.esp + 0x4Cu);  // 006C877F mov eax, [esp+0x4C]
        c.ebp = c.ebx + c.eax * 1;  // 006C8783 lea ebp, [ebx+eax*1]
        goto loc_006C879D;  // 006C8786 jmp 0x006C879D
    }
    c.ecx = c.esi + 0x3u;  // 006C8788 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006C878B push ecx
    Push(c, c.esi);  // 006C878C push esi
    c.ecx = c.esp + 0x54u;  // 006C878D lea ecx, [esp+0x54]
    CallAt(c, 0x00015A90, 0x006C8796);  // 006C8791 call 0x00015A90
    c.edx = R32(c.esp + 0x4Cu);  // 006C8796 mov edx, [esp+0x4C]
    c.ebp = c.ebx + c.edx * 1;  // 006C879A lea ebp, [ebx+edx*1]
loc_006C879D:
    c.eax = R32(c.esp + 0x34u);  // 006C879D mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x54u);  // 006C87A1 mov ecx, [esp+0x54]
    W32(c.ebp, c.eax);  // 006C87A5 mov [ebp], eax
    c.eax = c.esi - 0x1u;  // 006C87A8 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006C87AD jb 0x006C87C4
        c.ecx = c.esi + 0x3u;  // 006C87AF lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006C87B2 push ecx
        Push(c, c.esi);  // 006C87B3 push esi
        c.ecx = c.esp + 0x54u;  // 006C87B4 lea ecx, [esp+0x54]
        CallAt(c, 0x00015A90, 0x006C87BD);  // 006C87B8 call 0x00015A90
        c.edx = R32(c.esp + 0x4Cu);  // 006C87BD mov edx, [esp+0x4C]
        c.ebp = c.ebx + c.edx * 1;  // 006C87C1 lea ebp, [ebx+edx*1]
    }
    Push(c, 0x7F6000u);  // 006C87C4 push 0x7F6000
    Push(c, c.ecx);  // 006C87C9 push ecx
    c.ecx = R32(c.ebp);  // 006C87CA mov ecx, [ebp]
    c.eax = c.esp;  // 006C87CD mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006C87CF mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 006C87D3 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006C87DA);  // 006C87D5 call 0x0011E750
    c.ecx = R32(c.esp + 0x5Cu);  // 006C87DA mov ecx, [esp+0x5C]
    c.eax = c.esi - 0x1u;  // 006C87DE lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 006C87E1 add esp, 0x08
    if (c.eax >= c.ecx) {  // 006C87E6 jb 0x006C87FD
        c.edx = c.esi + 0x3u;  // 006C87E8 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006C87EB push edx
        Push(c, c.esi);  // 006C87EC push esi
        c.ecx = c.esp + 0x54u;  // 006C87ED lea ecx, [esp+0x54]
        CallAt(c, 0x00015A90, 0x006C87F6);  // 006C87F1 call 0x00015A90
        c.eax = R32(c.esp + 0x4Cu);  // 006C87F6 mov eax, [esp+0x4C]
        c.ebp = c.ebx + c.eax * 1;  // 006C87FA lea ebp, [ebx+eax*1]
    }
    c.ecx = R32(c.ebp);  // 006C87FD mov ecx, [ebp]
    Push(c, 0x459C4000u);  // 006C8800 push 0x459C4000
    Push(c, c.ecx);  // 006C8805 push ecx
    CallAt(c, R32(0x922D0Cu), 0x006C880C);  // 006C8806 call [0x00922D0C]
    c.ecx = R32(c.esp + 0x5Cu);  // 006C880C mov ecx, [esp+0x5C]
    c.eax = c.esi - 0x1u;  // 006C8810 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 006C8813 add esp, 0x08
    if (c.eax >= c.ecx) {  // 006C8818 jb 0x006C882F
        c.edx = c.esi + 0x3u;  // 006C881A lea edx, [esi+0x03]
        Push(c, c.edx);  // 006C881D push edx
        Push(c, c.esi);  // 006C881E push esi
        c.ecx = c.esp + 0x54u;  // 006C881F lea ecx, [esp+0x54]
        CallAt(c, 0x00015A90, 0x006C8828);  // 006C8823 call 0x00015A90
        c.eax = R32(c.esp + 0x4Cu);  // 006C8828 mov eax, [esp+0x4C]
        c.ebp = c.ebx + c.eax * 1;  // 006C882C lea ebp, [ebx+eax*1]
    }
    c.ecx = R32(c.ebp);  // 006C882F mov ecx, [ebp]
    Push(c, 0x0u);  // 006C8832 push 0x00
    Push(c, c.ecx);  // 006C8834 push ecx
    CallAt(c, R32(0x922D24u), 0x006C883B);  // 006C8835 call [0x00922D24]
    c.ecx = R32(c.esp + 0x5Cu);  // 006C883B mov ecx, [esp+0x5C]
    c.eax = c.esi - 0x1u;  // 006C883F lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 006C8842 add esp, 0x08
    if (c.eax >= c.ecx) {  // 006C8847 jb 0x006C885E
        c.edx = c.esi + 0x3u;  // 006C8849 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006C884C push edx
        Push(c, c.esi);  // 006C884D push esi
        c.ecx = c.esp + 0x54u;  // 006C884E lea ecx, [esp+0x54]
        CallAt(c, 0x00015A90, 0x006C8857);  // 006C8852 call 0x00015A90
        c.eax = R32(c.esp + 0x4Cu);  // 006C8857 mov eax, [esp+0x4C]
        c.ebp = c.ebx + c.eax * 1;  // 006C885B lea ebp, [ebx+eax*1]
    }
    c.ecx = R32(c.ebp);  // 006C885E mov ecx, [ebp]
    Push(c, 0x1u);  // 006C8861 push 0x01
    Push(c, c.ecx);  // 006C8863 push ecx
    CallAt(c, R32(0x922E0Cu), 0x006C886A);  // 006C8864 call [0x00922E0C]
    c.esp = c.esp + 0x8u;  // 006C886A add esp, 0x08
    c.esi = c.esi + 1u;  // 006C886D inc esi
    c.eax = 0u;  // 006C886E xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 006C8870 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 006C8873 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(0x4u)) ? 1u : 0u);  // 006C8879 setl al
    if (c.eax != 0) goto loc_006C8760;  // 006C887E jnz 0x006C8760
    Push(c, 0x82DDA8u);  // 006C8884 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 006C8889 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006C8892);  // 006C888D call 0x0011EB50
    SetLow8(c.ebx, 0x13u);  // 006C8892 mov bl, 0x13
    Push(c, 0x819164u);  // 006C8894 push 0x819164
    c.ecx = c.esp + 0x28u;  // 006C8899 lea ecx, [esp+0x28]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 006C889D mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011EB50, 0x006C88A6);  // 006C88A1 call 0x0011EB50
    Push(c, 0x0u);  // 006C88A6 push 0x00
    Push(c, 0x0u);  // 006C88A8 push 0x00
    c.eax = c.esp + 0x28u;  // 006C88AA lea eax, [esp+0x28]
    Push(c, c.eax);  // 006C88AE push eax
    c.ecx = c.esp + 0x30u;  // 006C88AF lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006C88B3 push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x14u));  // 006C88B4 mov byte ptr [esp+0x7C], 0x14
    CallAt(c, R32(0x9221CCu), 0x006C88BF);  // 006C88B9 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006C88BF add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x28u, c.eax);  // 006C88C5 mov [esp+0x28], eax
    if (ua == ub) {  // 006C88C9 jnz 0x006C88D3
        W32(c.esp + 0x28u, 0x0u);  // 006C88CB mov dword ptr [esp+0x28], 0x00
    }
    c.ecx = c.esp + 0x24u;  // 006C88D3 lea ecx, [esp+0x24]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 006C88D7 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x006C88E0);  // 006C88DB call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 006C88E0 lea ecx, [esp+0x20]
    W8(c.esp + 0x6Cu, uint8_t(0x12u));  // 006C88E4 mov byte ptr [esp+0x6C], 0x12
    CallAt(c, 0x0011D640, 0x006C88EE);  // 006C88E9 call 0x0011D640
    c.edx = c.esp + 0x28u;  // 006C88EE lea edx, [esp+0x28]
    Push(c, c.edx);  // 006C88F2 push edx
    Push(c, c.edi);  // 006C88F3 push edi
    CallAt(c, R32(0x922688u), 0x006C88FA);  // 006C88F4 call [0x00922688]
    Push(c, 0x1u);  // 006C88FA push 0x01
    Push(c, c.edi);  // 006C88FC push edi
    CallAt(c, R32(0x922790u), 0x006C8903);  // 006C88FD call [0x00922790]
    c.esp = c.esp + 0x10u;  // 006C8903 add esp, 0x10
    Push(c, 0x83AD18u);  // 006C8906 push 0x83AD18
    Push(c, c.ecx);  // 006C890B push ecx
    c.eax = c.esp;  // 006C890C mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006C890E mov [esp+0x44], esp
    W32(c.eax, c.edi);  // 006C8912 mov [eax], edi
    CallAt(c, 0x0011E750, 0x006C8919);  // 006C8914 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C8919 add esp, 0x08
    Push(c, 0x0u);  // 006C891C push 0x00
    c.ecx = c.esp + 0x18u;  // 006C891E lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5D0, 0x006C8927);  // 006C8922 call 0x0011D5D0
    Push(c, 0x819144u);  // 006C8927 push 0x819144
    c.ecx = c.esp + 0x18u;  // 006C892C lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x15u));  // 006C8930 mov byte ptr [esp+0x70], 0x15
    CallAt(c, 0x0011DD20, 0x006C893A);  // 006C8935 call 0x0011DD20
    c.eax = R32(c.esp + 0x14u);  // 006C893A mov eax, [esp+0x14]
    if (c.eax != 0) {  // 006C8940 jz 0x006C8947
        c.eax = c.eax + 0x6u;  // 006C8942 add eax, 0x06
        goto loc_006C8949;  // 006C8945 jmp 0x006C8949
    }
    c.eax = 0u;  // 006C8947 xor eax, eax
loc_006C8949:
    Push(c, c.eax);  // 006C8949 push eax
    CallAt(c, R32(0x92214Cu), 0x006C8950);  // 006C894A call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006C8950 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006C8953 lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t(0x12u));  // 006C8957 mov byte ptr [esp+0x6C], 0x12
    CallAt(c, 0x0011D640, 0x006C8961);  // 006C895C call 0x0011D640
    Push(c, 0x819128u);  // 006C8961 push 0x819128
    c.ecx = c.esp + 0x28u;  // 006C8966 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006C896F);  // 006C896A call 0x0011EB50
    Push(c, 0x0u);  // 006C896F push 0x00
    Push(c, 0x4DC7AA96u);  // 006C8971 push 0x4DC7AA96
    c.eax = c.esp + 0x2Cu;  // 006C8976 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006C897A push eax
    Push(c, c.edi);  // 006C897B push edi
    W8(c.esp + 0x7Cu, uint8_t(0x16u));  // 006C897C mov byte ptr [esp+0x7C], 0x16
    CallAt(c, R32(0x92220Cu), 0x006C8987);  // 006C8981 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006C8987 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 006C898A lea ecx, [esp+0x24]
    W8(c.esp + 0x6Cu, uint8_t(0x12u));  // 006C898E mov byte ptr [esp+0x6C], 0x12
    CallAt(c, 0x0011D640, 0x006C8998);  // 006C8993 call 0x0011D640
    c.eax = 0x4DC7AA96u;  // 006C8998 mov eax, 0x4DC7AA96
    Push(c, c.eax);  // 006C899D push eax
    Push(c, c.ecx);  // 006C899E push ecx
    c.eax = c.esp;  // 006C899F mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006C89A1 mov [esp+0x44], esp
    W32(c.eax, c.edi);  // 006C89A5 mov [eax], edi
    CallAt(c, 0x0011E570, 0x006C89AC);  // 006C89A7 call 0x0011E570
    c.eax = R32(0x921F94u);  // 006C89AC mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006C89B1 add esp, 0x08
    if (c.eax != 0) {  // 006C89B6 jz 0x006C89BD
        c.eax = c.eax + 0x4u;  // 006C89B8 add eax, 0x04
        goto loc_006C89BF;  // 006C89BB jmp 0x006C89BF
    }
    c.eax = 0u;  // 006C89BD xor eax, eax
loc_006C89BF:
    c.esi = R32(c.eax);  // 006C89BF mov esi, [eax]
    Push(c, 0xCu);  // 006C89C1 push 0x0C
    CallAt(c, R32(0x922928u), 0x006C89C9);  // 006C89C3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C89C9 add esp, 0x04
    if (c.eax != 0) {  // 006C89CE jz 0x006C89E2
        W32(c.eax, 0x7F5BA0u);  // 006C89D0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B1660u);  // 006C89D6 mov dword ptr [eax+0x04], 0x6B1660
        W32(c.eax + 0x8u, c.esi);  // 006C89DD mov [eax+0x08], esi
        goto loc_006C89E4;  // 006C89E0 jmp 0x006C89E4
    }
    c.eax = 0u;  // 006C89E2 xor eax, eax
loc_006C89E4:
    Push(c, 0x0u);  // 006C89E4 push 0x00
    Push(c, c.eax);  // 006C89E6 push eax
    Push(c, c.esi);  // 006C89E7 push esi
    Push(c, 0x0u);  // 006C89E8 push 0x00
    Push(c, 0x0u);  // 006C89EA push 0x00
    Push(c, 0x0u);  // 006C89EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C89F4);  // 006C89EE call [0x0092216C]
    Push(c, 0x40000000u);  // 006C89F4 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006C89FE);  // 006C89F9 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006C89FE mov eax, [0x00921F94]
    c.esp = c.esp + 0x1Cu;  // 006C8A03 add esp, 0x1C
    if (c.eax != 0) {  // 006C8A08 jz 0x006C8A0F
        c.esi = c.eax + 0x4u;  // 006C8A0A lea esi, [eax+0x04]
        goto loc_006C8A11;  // 006C8A0D jmp 0x006C8A11
    }
    c.esi = 0u;  // 006C8A0F xor esi, esi
loc_006C8A11:
    c.ecx = c.esp + 0x3Cu;  // 006C8A11 lea ecx, [esp+0x3C]
    Push(c, 0x815DA0u);  // 006C8A15 push 0x815DA0
    Push(c, c.ecx);  // 006C8A1A push ecx
    CallAt(c, 0x0011D890, 0x006C8A20);  // 006C8A1B call 0x0011D890
    c.eax = R32(c.eax);  // 006C8A20 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006C8A22 mov ecx, [esi]
    Push(c, c.eax);  // 006C8A24 push eax
    Push(c, c.ecx);  // 006C8A25 push ecx
    CallAt(c, R32(0x9221A4u), 0x006C8A2C);  // 006C8A26 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006C8A2C add esp, 0x10
    c.ebx = 0u;  // 006C8A2F xor ebx, ebx
    c.esi = 0x1u;  // 006C8A31 mov esi, 0x01
loc_006C8A36:
    c.eax = R32(c.esp + 0x54u);  // 006C8A36 mov eax, [esp+0x54]
    c.ebp = c.esi - 0x1u;  // 006C8A3A lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 006C8A3F jnb 0x006C8A4A
        c.edx = R32(c.esp + 0x4Cu);  // 006C8A41 mov edx, [esp+0x4C]
        c.edi = c.ebx + c.edx * 1;  // 006C8A45 lea edi, [ebx+edx*1]
        goto loc_006C8A5F;  // 006C8A48 jmp 0x006C8A5F
    }
    c.eax = c.esi + 0x3u;  // 006C8A4A lea eax, [esi+0x03]
    Push(c, c.eax);  // 006C8A4D push eax
    Push(c, c.esi);  // 006C8A4E push esi
    c.ecx = c.esp + 0x54u;  // 006C8A4F lea ecx, [esp+0x54]
    CallAt(c, 0x00015A90, 0x006C8A58);  // 006C8A53 call 0x00015A90
    c.ecx = R32(c.esp + 0x4Cu);  // 006C8A58 mov ecx, [esp+0x4C]
    c.edi = c.ebx + c.ecx * 1;  // 006C8A5C lea edi, [ebx+ecx*1]
loc_006C8A5F:
    c.eax = c.edi;  // 006C8A5F mov eax, edi
    c.eax = R32(c.eax);  // 006C8A61 mov eax, [eax]
    Push(c, c.eax);  // 006C8A63 push eax
    CallAt(c, R32(0x922210u), 0x006C8A6A);  // 006C8A64 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006C8A6A add esp, 0x04
    if (c.eax != 0) {  // 006C8A6F jz 0x006C8AF0
        LoadSS(c, 0, R32(0x83EF08u));  // 006C8A71 movss xmm0, dword ptr [0x0083EF08]
        ua = c.ebp; ub = R32(c.esp + 0x54u);
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006C8A7D movss [esp+0x38], xmm0
        c.xmm[0] = X86Xmm{};  // 006C8A83 xorps xmm0, xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006C8A86 movss [esp+0x40], xmm0
        LoadSS(c, 0, R32(0x83EB64u));  // 006C8A8C movss xmm0, dword ptr [0x0083EB64]
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006C8A94 movss [esp+0x44], xmm0
        LoadSS(c, 0, R32(0x83EB3Cu));  // 006C8A9A movss xmm0, dword ptr [0x0083EB3C]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006C8AA2 movss [esp+0x48], xmm0
        if (ua >= ub) {  // 006C8AA8 jb 0x006C8ABF
            c.edx = c.esi + 0x3u;  // 006C8AAA lea edx, [esi+0x03]
            Push(c, c.edx);  // 006C8AAD push edx
            Push(c, c.esi);  // 006C8AAE push esi
            c.ecx = c.esp + 0x54u;  // 006C8AAF lea ecx, [esp+0x54]
            CallAt(c, 0x00015A90, 0x006C8AB8);  // 006C8AB3 call 0x00015A90
            c.eax = R32(c.esp + 0x4Cu);  // 006C8AB8 mov eax, [esp+0x4C]
            c.edi = c.ebx + c.eax * 1;  // 006C8ABC lea edi, [ebx+eax*1]
        }
        c.ecx = R32(c.esp + 0x38u);  // 006C8ABF mov ecx, [esp+0x38]
        c.eax = R32(c.esp + 0x40u);  // 006C8AC3 mov eax, [esp+0x40]
        Push(c, c.ecx);  // 006C8AC7 push ecx
        c.ecx = R32(c.esp + 0x48u);  // 006C8AC8 mov ecx, [esp+0x48]
        c.esp = c.esp - 0xCu;  // 006C8ACC sub esp, 0x0C
        c.edx = c.esp;  // 006C8ACF mov edx, esp
        W32(c.edx, c.eax);  // 006C8AD1 mov [edx], eax
        c.eax = R32(c.esp + 0x58u);  // 006C8AD3 mov eax, [esp+0x58]
        W32(c.edx + 0x4u, c.ecx);  // 006C8AD7 mov [edx+0x04], ecx
        Push(c, c.ecx);  // 006C8ADA push ecx
        c.ecx = R32(c.edi);  // 006C8ADB mov ecx, [edi]
        W32(c.edx + 0x8u, c.eax);  // 006C8ADD mov [edx+0x08], eax
        c.eax = c.esp;  // 006C8AE0 mov eax, esp
        W32(c.esp + 0x50u, c.esp);  // 006C8AE2 mov [esp+0x50], esp
        W32(c.eax, c.ecx);  // 006C8AE6 mov [eax], ecx
        CallAt(c, 0x00132B40, 0x006C8AED);  // 006C8AE8 call 0x00132B40
        c.esp = c.esp + 0x14u;  // 006C8AED add esp, 0x14
    }
    c.esi = c.esi + 1u;  // 006C8AF0 inc esi
    c.eax = 0u;  // 006C8AF1 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 006C8AF3 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 006C8AF6 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(0x4u)) ? 1u : 0u);  // 006C8AFC setl al
    if (c.eax != 0) goto loc_006C8A36;  // 006C8B01 jnz 0x006C8A36
    c.eax = R32(c.esp + 0x4Cu);  // 006C8B07 mov eax, [esp+0x4C]
    ua = c.eax;
    W8(c.esp + 0x6Cu, uint8_t(0xAu));  // 006C8B0D mov byte ptr [esp+0x6C], 0x0A
    if (ua != 0) {  // 006C8B12 jz 0x006C8B1D
        Push(c, c.eax);  // 006C8B14 push eax
        CallAt(c, 0x002F5E10, 0x006C8B1A);  // 006C8B15 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C8B1A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x58u);  // 006C8B1D mov eax, [esp+0x58]
    ua = c.eax;
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 006C8B23 mov dword ptr [esp+0x6C], 0xFFFFFFFF
    if (ua != 0) {  // 006C8B2B jz 0x006C8B36
        Push(c, c.eax);  // 006C8B2D push eax
        CallAt(c, 0x002F5E10, 0x006C8B33);  // 006C8B2E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C8B33 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x64u);  // 006C8B36 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 006C8B3A pop edi
    c.esi = Pop(c);  // 006C8B3B pop esi
    c.ebp = Pop(c);  // 006C8B3C pop ebp
    W32(c.fs_base, c.ecx);  // 006C8B3D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C8B44 pop ebx
    c.esp = c.esp + 0x60u;  // 006C8B45 add esp, 0x60
    return Ret(c);  // 006C8B48 ret
}

// BroLvl_omaha_beach_EnteringWarehouse_WaitNotify_6C9050 (006C9050): the texts entering_warehouse, bunker_finish, trigger, entered_warehouse, warehouse_int_right, warehouse_int_left, OMA_Chain_Gate_R, OMA_Chain_Gate_L, Corporal, get up that ladder..., OMA_E07LAC_HAW_Corporalge, open_gate, gate_switch, OMA_Gate_Switch, GATE WILL OPEN!!!, targetname, warehouse_end, script_origin, OMA_E07_L, OMA_E07_R, OhaEvt7, 88_fire, Medic!, SQD_SMI_SIT_09_Medic, objective_complete_7, depot; calls ScriptString_FromText, ScriptString_Release, BroScr_TriggerOn, ScrWait_NotifyName, Scr_HashName, Scr_Wait, ScrCall_SendGameMessageBoldCStr_KASSPASS, BroLvl_omaheach_DeleteBunkers, Mission_Call141890, BroLvl_omaha_beach_WarehouseKelly, Scr_WaitTill, BroLvl_omaha_beach_WarehouseDoorBlow, BroLvl_omaha_beach_RunOn_6C56C0, ScrCall_SendGameMessageBoldCStr_LIBEATOR, DynArray_PushBack; the script interface's 0x9221C4, 0x9221A4, 0x922B20, 0x922794, 0x9221DC, 0x92220C, 0x9222C4, 0x922570, 0x9225C0, 0x922844, 0x922928, 0x92216C, 0x922540, 0x9227B4, 0x922574, 0x9221CC, 0x922618, 0x9222F0, 0x9221E8, 0x922A30, 0x922A34, 0x9221EC, 0x92250C, 0x92268C, 0x922320; an SEH frame
void BroLvl_omaha_beach_EnteringWarehouse_WaitNotify_6C9050(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006C9050 push 0xFFFFFFFF
    Push(c, 0x35EE36u);  // 006C9052 push 0x35EE36
    c.eax = R32(c.fs_base);  // 006C9057 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C905D push eax
    W32(c.fs_base, c.esp);  // 006C905E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 006C9065 sub esp, 0x38
    Push(c, c.ebx);  // 006C9068 push ebx
    Push(c, c.ebp);  // 006C9069 push ebp
    Push(c, c.esi);  // 006C906A push esi
    Push(c, c.edi);  // 006C906B push edi
    Push(c, 0x819364u);  // 006C906C push 0x819364
    c.ecx = c.esp + 0x14u;  // 006C9071 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C907A);  // 006C9075 call 0x0011EB50
    Push(c, 0x0u);  // 006C907A push 0x00
    Push(c, 0x0u);  // 006C907C push 0x00
    Push(c, 0x0u);  // 006C907E push 0x00
    c.eax = c.esp + 0x1Cu;  // 006C9080 lea eax, [esp+0x1C]
    Push(c, 0x93C97595u);  // 006C9084 push 0x93C97595
    Push(c, c.eax);  // 006C9089 push eax
    W32(c.esp + 0x64u, 0x0u);  // 006C908A mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9221C4u), 0x006C9098);  // 006C9092 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006C9098 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006C909B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C909E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006C90A2 mov esi, eax
    W32(c.esp + 0x50u, c.ebp);  // 006C90A4 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C90AD);  // 006C90A8 call 0x0011D640
    Push(c, c.ecx);  // 006C90AD push ecx
    c.eax = c.esp;  // 006C90AE mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006C90B0 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006C90B4 mov [eax], esi
    CallAt(c, 0x0019B940, 0x006C90BB);  // 006C90B6 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 006C90BB add esp, 0x04
    Push(c, 0x819354u);  // 006C90BE push 0x819354
    c.ecx = c.esp + 0x14u;  // 006C90C3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C90CC);  // 006C90C7 call 0x0011EB50
    Push(c, 0x0u);  // 006C90CC push 0x00
    Push(c, 0x0u);  // 006C90CE push 0x00
    Push(c, 0x0u);  // 006C90D0 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006C90D2 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006C90D6 push 0xD786B4C
    Push(c, c.ecx);  // 006C90DB push ecx
    W32(c.esp + 0x64u, 0x1u);  // 006C90DC mov dword ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221C4u), 0x006C90EA);  // 006C90E4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C90EA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C90ED lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006C90F1 mov esi, eax
    W32(c.esp + 0x50u, c.ebp);  // 006C90F3 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C90FC);  // 006C90F7 call 0x0011D640
    Push(c, 0x83AA58u);  // 006C90FC push 0x83AA58
    Push(c, c.ecx);  // 006C9101 push ecx
    c.eax = c.esp;  // 006C9102 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006C9104 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 006C9108 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006C910F);  // 006C910A call 0x0011E750
    c.eax = R32(0x921F94u);  // 006C910F mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006C9114 add esp, 0x08
    if (c.eax != 0) {  // 006C9119 jz 0x006C9120
        c.esi = c.eax + 0x4u;  // 006C911B lea esi, [eax+0x04]
        goto loc_006C9122;  // 006C911E jmp 0x006C9122
    }
    c.esi = 0u;  // 006C9120 xor esi, esi
loc_006C9122:
    c.edx = c.esp + 0x20u;  // 006C9122 lea edx, [esp+0x20]
    Push(c, 0x819340u);  // 006C9126 push 0x819340
    Push(c, c.edx);  // 006C912B push edx
    CallAt(c, 0x0011D890, 0x006C9131);  // 006C912C call 0x0011D890
    c.eax = R32(c.eax);  // 006C9131 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006C9133 mov ecx, [esi]
    Push(c, c.eax);  // 006C9135 push eax
    Push(c, c.ecx);  // 006C9136 push ecx
    CallAt(c, R32(0x9221A4u), 0x006C913D);  // 006C9137 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006C913D add esp, 0x10
    Push(c, 0x81932Cu);  // 006C9140 push 0x81932C
    c.ecx = c.esp + 0x14u;  // 006C9145 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C914E);  // 006C9149 call 0x0011EB50
    Push(c, 0x0u);  // 006C914E push 0x00
    Push(c, 0x0u);  // 006C9150 push 0x00
    Push(c, 0x0u);  // 006C9152 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006C9154 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006C9158 push 0xD786B4C
    Push(c, c.eax);  // 006C915D push eax
    W32(c.esp + 0x64u, 0x2u);  // 006C915E mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221C4u), 0x006C916C);  // 006C9166 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C916C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C916F lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006C9173 mov esi, eax
    W32(c.esp + 0x50u, c.ebp);  // 006C9175 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C917E);  // 006C9179 call 0x0011D640
    Push(c, 0x819318u);  // 006C917E push 0x819318
    c.ecx = c.esp + 0x14u;  // 006C9183 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C918C);  // 006C9187 call 0x0011EB50
    Push(c, 0x0u);  // 006C918C push 0x00
    Push(c, 0x0u);  // 006C918E push 0x00
    Push(c, 0x0u);  // 006C9190 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006C9192 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006C9196 push 0xD786B4C
    Push(c, c.ecx);  // 006C919B push ecx
    W32(c.esp + 0x64u, 0x3u);  // 006C919C mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x006C91AA);  // 006C91A4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C91AA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C91AD lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006C91B1 mov edi, eax
    W32(c.esp + 0x50u, c.ebp);  // 006C91B3 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C91BC);  // 006C91B7 call 0x0011D640
    Push(c, 0x40000000u);  // 006C91BC push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006C91C6);  // 006C91C1 call 0x0011E4F0
    c.edx = c.esp + 0x40u;  // 006C91C6 lea edx, [esp+0x40]
    Push(c, c.esi);  // 006C91CA push esi
    Push(c, c.edx);  // 006C91CB push edx
    CallAt(c, R32(0x922B20u), 0x006C91D2);  // 006C91CC call [0x00922B20]
    c.ecx = R32(c.eax);  // 006C91D2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006C91D4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006C91D7 mov eax, [eax+0x08]
    Push(c, 0x3F000000u);  // 006C91DA push 0x3F000000
    Push(c, 0x3F000000u);  // 006C91DF push 0x3F000000
    W32(c.esp + 0x38u, c.ecx);  // 006C91E4 mov [esp+0x38], ecx
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 006C91E8 movss xmm2, dword ptr [esp+0x38]
    Push(c, 0x40800000u);  // 006C91EE push 0x40800000
    c.ecx = c.esp + 0x48u;  // 006C91F3 lea ecx, [esp+0x48]
    W32(c.esp + 0x40u, c.edx);  // 006C91F7 mov [esp+0x40], edx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 006C91FB movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB68u));  // 006C9201 addss xmm0, [0x0083EB68]
    Push(c, c.ecx);  // 006C9209 push ecx
    W32(c.esp + 0x48u, c.eax);  // 006C920A mov [esp+0x48], eax
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 006C920E movss xmm1, dword ptr [esp+0x48]
    Push(c, c.esi);  // 006C9214 push esi
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 006C9215 movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006C921B movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 006C9221 movss [esp+0x58], xmm1
    CallAt(c, R32(0x922794u), 0x006C922D);  // 006C9227 call [0x00922794]
    c.edx = c.esp + 0x5Cu;  // 006C922D lea edx, [esp+0x5C]
    Push(c, c.edi);  // 006C9231 push edi
    Push(c, c.edx);  // 006C9232 push edx
    CallAt(c, R32(0x922B20u), 0x006C9239);  // 006C9233 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006C9239 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006C923B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006C923E mov eax, [eax+0x08]
    W32(c.esp + 0x54u, c.eax);  // 006C9241 mov [esp+0x54], eax
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 006C9245 movss xmm1, dword ptr [esp+0x54]
    W32(c.esp + 0x4Cu, c.ecx);  // 006C924B mov [esp+0x4C], ecx
    W32(c.esp + 0x50u, c.edx);  // 006C924F mov [esp+0x50], edx
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 006C9253 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB68u);  // 006C9259 subss xmm0, [0x0083EB68]
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 006C9261 movss xmm2, dword ptr [esp+0x4C]
    Push(c, 0x3F000000u);  // 006C9267 push 0x3F000000
    Push(c, 0x3F000000u);  // 006C926C push 0x3F000000
    Push(c, 0x40800000u);  // 006C9271 push 0x40800000
    c.ecx = c.esp + 0x64u;  // 006C9276 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 006C927A push ecx
    Push(c, c.edi);  // 006C927B push edi
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 006C927C movss [esp+0x6C], xmm2
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 006C9282 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 006C9288 movss [esp+0x74], xmm1
    CallAt(c, R32(0x922794u), 0x006C9294);  // 006C928E call [0x00922794]
    c.esp = c.esp + 0x3Cu;  // 006C9294 add esp, 0x3C
    Push(c, 0x819304u);  // 006C9297 push 0x819304
    c.ecx = c.esp + 0x14u;  // 006C929C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C92A5);  // 006C92A0 call 0x0011EB50
    Push(c, 0x0u);  // 006C92A5 push 0x00
    Push(c, 0x0u);  // 006C92A7 push 0x00
    Push(c, 0x0u);  // 006C92A9 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006C92AB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006C92AF push edx
    Push(c, c.esi);  // 006C92B0 push esi
    W32(c.esp + 0x64u, 0x4u);  // 006C92B1 mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221DCu), 0x006C92BF);  // 006C92B9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006C92BF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C92C2 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebp);  // 006C92C6 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C92CF);  // 006C92CA call 0x0011D640
    Push(c, 0x8192F0u);  // 006C92CF push 0x8192F0
    c.ecx = c.esp + 0x14u;  // 006C92D4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C92DD);  // 006C92D8 call 0x0011EB50
    Push(c, 0x0u);  // 006C92DD push 0x00
    Push(c, 0x0u);  // 006C92DF push 0x00
    Push(c, 0x0u);  // 006C92E1 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006C92E3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006C92E7 push eax
    Push(c, c.edi);  // 006C92E8 push edi
    W32(c.esp + 0x64u, 0x5u);  // 006C92E9 mov dword ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221DCu), 0x006C92F7);  // 006C92F1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006C92F7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C92FA lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebp);  // 006C92FE mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C9307);  // 006C9302 call 0x0011D640
    Push(c, 0x40800000u);  // 006C9307 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x006C9311);  // 006C930C call 0x0011E4F0
    Push(c, 0x8192D0u);  // 006C9311 push 0x8192D0
    CallAt(c, 0x0052CD50, 0x006C931B);  // 006C9316 call 0x0052CD50
    c.esp = c.esp + 0x8u;  // 006C931B add esp, 0x08
    Push(c, 0x8192B4u);  // 006C931E push 0x8192B4
    c.ecx = c.esp + 0x14u;  // 006C9323 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C932C);  // 006C9327 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006C932C mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x8A0u);  // 006C9332 mov eax, [ecx+0x8A0]
    Push(c, 0x0u);  // 006C9338 push 0x00
    Push(c, 0x0u);  // 006C933A push 0x00
    c.edx = c.esp + 0x18u;  // 006C933C lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C9340 push edx
    Push(c, c.eax);  // 006C9341 push eax
    W32(c.esp + 0x60u, 0x6u);  // 006C9342 mov dword ptr [esp+0x60], 0x06
    CallAt(c, R32(0x92220Cu), 0x006C9350);  // 006C934A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006C9350 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006C9353 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebp);  // 006C9357 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C9360);  // 006C935B call 0x0011D640
    c.ecx = R32(0x922EC0u);  // 006C9360 mov ecx, [0x00922EC0]
    c.eax = R32(0x921F94u);  // 006C9366 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006C936B mov eax, [eax+0x850]
    Push(c, c.ecx);  // 006C9371 push ecx
    Push(c, 0x69D75EC5u);  // 006C9372 push 0x69D75EC5
    Push(c, c.eax);  // 006C9377 push eax
    CallAt(c, R32(0x9222C4u), 0x006C937E);  // 006C9378 call [0x009222C4]
    Push(c, c.esi);  // 006C937E push esi
    CallAt(c, R32(0x922570u), 0x006C9385);  // 006C937F call [0x00922570]
    Push(c, c.edi);  // 006C9385 push edi
    CallAt(c, R32(0x922570u), 0x006C938C);  // 006C9386 call [0x00922570]
    c.esp = c.esp + 0x14u;  // 006C938C add esp, 0x14
    Push(c, 0x8192A8u);  // 006C938F push 0x8192A8
    c.ecx = c.esp + 0x14u;  // 006C9394 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C939D);  // 006C9398 call 0x0011EB50
    Push(c, 0x0u);  // 006C939D push 0x00
    Push(c, 0x0u);  // 006C939F push 0x00
    Push(c, 0x0u);  // 006C93A1 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006C93A3 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006C93A7 push 0xD786B4C
    Push(c, c.edx);  // 006C93AC push edx
    W32(c.esp + 0x64u, 0x7u);  // 006C93AD mov dword ptr [esp+0x64], 0x07
    CallAt(c, R32(0x9221C4u), 0x006C93BB);  // 006C93B5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C93BB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C93BE lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006C93C2 mov ebx, eax
    W32(c.esp + 0x50u, c.ebp);  // 006C93C4 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C93CD);  // 006C93C8 call 0x0011D640
    Push(c, 0x114C1E85u);  // 006C93CD push 0x114C1E85
    Push(c, c.ebx);  // 006C93D2 push ebx
    CallAt(c, R32(0x9225C0u), 0x006C93D9);  // 006C93D3 call [0x009225C0]
    c.esp = c.esp + 0x8u;  // 006C93D9 add esp, 0x08
    Push(c, 0x83AA58u);  // 006C93DC push 0x83AA58
    Push(c, c.ecx);  // 006C93E1 push ecx
    c.eax = c.esp;  // 006C93E2 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006C93E4 mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 006C93E8 mov [eax], ebx
    CallAt(c, 0x0011E750, 0x006C93EF);  // 006C93EA call 0x0011E750
    c.eax = R32(0x921FA8u);  // 006C93EF mov eax, [0x00921FA8]
    Push(c, 0x1u);  // 006C93F4 push 0x01
    Push(c, c.eax);  // 006C93F6 push eax
    CallAt(c, R32(0x922844u), 0x006C93FD);  // 006C93F7 call [0x00922844]
    c.eax = R32(0x921F94u);  // 006C93FD mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006C9402 add esp, 0x10
    if (c.eax != 0) {  // 006C9407 jz 0x006C940E
        c.eax = c.eax + 0x4u;  // 006C9409 add eax, 0x04
        goto loc_006C9410;  // 006C940C jmp 0x006C9410
    }
    c.eax = 0u;  // 006C940E xor eax, eax
loc_006C9410:
    c.ecx = R32(c.eax);  // 006C9410 mov ecx, [eax]
    Push(c, 0xCu);  // 006C9412 push 0x0C
    W32(c.esp + 0x14u, c.ecx);  // 006C9414 mov [esp+0x14], ecx
    CallAt(c, R32(0x922928u), 0x006C941E);  // 006C9418 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C941E add esp, 0x04
    if (c.eax != 0) {  // 006C9423 jz 0x006C943B
        c.edx = R32(c.esp + 0x10u);  // 006C9425 mov edx, [esp+0x10]
        W32(c.eax, 0x7F5BA0u);  // 006C9429 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A2870u);  // 006C942F mov dword ptr [eax+0x04], 0x6A2870
        W32(c.eax + 0x8u, c.edx);  // 006C9436 mov [eax+0x08], edx
        goto loc_006C943D;  // 006C9439 jmp 0x006C943D
    }
    c.eax = 0u;  // 006C943B xor eax, eax
loc_006C943D:
    Push(c, 0x0u);  // 006C943D push 0x00
    Push(c, c.eax);  // 006C943F push eax
    c.eax = R32(c.esp + 0x18u);  // 006C9440 mov eax, [esp+0x18]
    Push(c, c.eax);  // 006C9444 push eax
    Push(c, 0x0u);  // 006C9445 push 0x00
    Push(c, 0x0u);  // 006C9447 push 0x00
    Push(c, 0x0u);  // 006C9449 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C9451);  // 006C944B call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006C9451 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006C9456 add esp, 0x18
    if (c.eax != 0) {  // 006C945B jz 0x006C9462
        c.ecx = c.eax + 0x4u;  // 006C945D lea ecx, [eax+0x04]
        goto loc_006C9464;  // 006C9460 jmp 0x006C9464
    }
    c.ecx = 0u;  // 006C9462 xor ecx, ecx
loc_006C9464:
    Push(c, c.ecx);  // 006C9464 push ecx
    c.ecx = R32(c.ecx);  // 006C9465 mov ecx, [ecx]
    c.eax = c.esp;  // 006C9467 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006C9469 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 006C946D mov [eax], ecx
    CallAt(c, 0x006B4490, 0x006C9474);  // 006C946F call 0x006B4490
    c.eax = R32(0x921F94u);  // 006C9474 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006C9479 add esp, 0x04
    if (c.eax != 0) {  // 006C947E jz 0x006C9485
        c.ecx = c.eax + 0x4u;  // 006C9480 lea ecx, [eax+0x04]
        goto loc_006C9487;  // 006C9483 jmp 0x006C9487
    }
    c.ecx = 0u;  // 006C9485 xor ecx, ecx
loc_006C9487:
    c.edx = R32(c.ecx);  // 006C9487 mov edx, [ecx]
    Push(c, c.ecx);  // 006C9489 push ecx
    c.eax = c.esp;  // 006C948A mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006C948C mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 006C9490 mov [eax], edx
    CallAt(c, 0x006B4540, 0x006C9497);  // 006C9492 call 0x006B4540
    c.eax = R32(0x921F94u);  // 006C9497 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006C949C add esp, 0x04
    if (c.eax != 0) {  // 006C94A1 jz 0x006C94A8
        c.ecx = c.eax + 0x4u;  // 006C94A3 lea ecx, [eax+0x04]
        goto loc_006C94AA;  // 006C94A6 jmp 0x006C94AA
    }
    c.ecx = 0u;  // 006C94A8 xor ecx, ecx
loc_006C94AA:
    LoadSS(c, 0, R32(0x83EC24u));  // 006C94AA movss xmm0, dword ptr [0x0083EC24]
    Push(c, c.ecx);  // 006C94B2 push ecx
    c.eax = c.esp;  // 006C94B3 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 006C94B5 mov byte ptr [eax], 0x01
    W32(c.esp + 0x24u, c.esp);  // 006C94B8 mov [esp+0x24], esp
    Push(c, c.ecx);  // 006C94BC push ecx
    c.eax = c.esp;  // 006C94BD mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006C94BF mov [esp+0x28], esp
    Push(c, c.ecx);  // 006C94C3 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 006C94C4 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 006C94C8 mov ecx, [ecx]
    c.eax = c.esp;  // 006C94CA mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006C94CC mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006C94D0 mov [eax], ecx
    CallAt(c, 0x00148CE0, 0x006C94D7);  // 006C94D2 call 0x00148CE0
    Push(c, c.ebx);  // 006C94D7 push ebx
    CallAt(c, R32(0x922540u), 0x006C94DE);  // 006C94D8 call [0x00922540]
    c.esp = c.esp + 0x10u;  // 006C94DE add esp, 0x10
    Push(c, 0x81929Cu);  // 006C94E1 push 0x81929C
    c.ecx = c.esp + 0x14u;  // 006C94E6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C94EF);  // 006C94EA call 0x0011EB50
    Push(c, 0x0u);  // 006C94EF push 0x00
    Push(c, 0x0u);  // 006C94F1 push 0x00
    Push(c, 0x0u);  // 006C94F3 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006C94F5 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006C94F9 push 0xD786B4C
    Push(c, c.edx);  // 006C94FE push edx
    W32(c.esp + 0x64u, 0x8u);  // 006C94FF mov dword ptr [esp+0x64], 0x08
    CallAt(c, R32(0x9221C4u), 0x006C950D);  // 006C9507 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C950D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C9510 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006C9514 mov ebx, eax
    W32(c.esp + 0x50u, c.ebp);  // 006C9516 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C951F);  // 006C951A call 0x0011D640
    Push(c, 0x0u);  // 006C951F push 0x00
    Push(c, 0x0u);  // 006C9521 push 0x00
    Push(c, 0x3F800000u);  // 006C9523 push 0x3F800000
    Push(c, 0x432A0000u);  // 006C9528 push 0x432A0000
    Push(c, c.ebx);  // 006C952D push ebx
    CallAt(c, R32(0x9227B4u), 0x006C9534);  // 006C952E call [0x009227B4]
    c.esp = c.esp + 0x14u;  // 006C9534 add esp, 0x14
    Push(c, 0x81928Cu);  // 006C9537 push 0x81928C
    c.ecx = c.esp + 0x14u;  // 006C953C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C9545);  // 006C9540 call 0x0011EB50
    Push(c, 0x0u);  // 006C9545 push 0x00
    Push(c, 0x0u);  // 006C9547 push 0x00
    Push(c, 0x0u);  // 006C9549 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006C954B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006C954F push eax
    Push(c, c.ebx);  // 006C9550 push ebx
    W32(c.esp + 0x64u, 0x9u);  // 006C9551 mov dword ptr [esp+0x64], 0x09
    CallAt(c, R32(0x9221DCu), 0x006C955F);  // 006C9559 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006C955F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C9562 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebp);  // 006C9566 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C956F);  // 006C956A call 0x0011D640
    Push(c, 0x819278u);  // 006C956F push 0x819278
    CallAt(c, 0x0052CD50, 0x006C9579);  // 006C9574 call 0x0052CD50
    c.ecx = c.esp + 0x40u;  // 006C9579 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 006C957D push esi
    Push(c, c.ecx);  // 006C957E push ecx
    CallAt(c, R32(0x922B20u), 0x006C9585);  // 006C957F call [0x00922B20]
    c.edx = R32(c.eax);  // 006C9585 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006C9587 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 006C958A mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 006C958E mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 006C9591 movss xmm2, dword ptr [esp+0x30]
    Push(c, 0x3F000000u);  // 006C9597 push 0x3F000000
    W32(c.esp + 0x38u, c.ecx);  // 006C959C mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006C95A0 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB68u);  // 006C95A6 subss xmm0, [0x0083EB68]
    W32(c.esp + 0x3Cu, c.edx);  // 006C95AE mov [esp+0x3C], edx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 006C95B2 movss xmm1, dword ptr [esp+0x3C]
    Push(c, 0x3F000000u);  // 006C95B8 push 0x3F000000
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 006C95BD movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006C95C3 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 006C95C9 movss [esp+0x4C], xmm1
    Push(c, 0x40400000u);  // 006C95CF push 0x40400000
    c.eax = c.esp + 0x48u;  // 006C95D4 lea eax, [esp+0x48]
    Push(c, c.eax);  // 006C95D8 push eax
    Push(c, c.esi);  // 006C95D9 push esi
    CallAt(c, R32(0x922794u), 0x006C95E0);  // 006C95DA call [0x00922794]
    c.ecx = c.esp + 0x5Cu;  // 006C95E0 lea ecx, [esp+0x5C]
    Push(c, c.edi);  // 006C95E4 push edi
    Push(c, c.ecx);  // 006C95E5 push ecx
    CallAt(c, R32(0x922B20u), 0x006C95EC);  // 006C95E6 call [0x00922B20]
    c.edx = R32(c.eax);  // 006C95EC mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006C95EE mov ecx, [eax+0x04]
    Push(c, 0x3F000000u);  // 006C95F1 push 0x3F000000
    W32(c.esp + 0x50u, c.edx);  // 006C95F6 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 006C95FA mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 006C95FD movss xmm2, dword ptr [esp+0x50]
    Push(c, 0x3F000000u);  // 006C9603 push 0x3F000000
    Push(c, 0x40400000u);  // 006C9608 push 0x40400000
    c.eax = c.esp + 0x64u;  // 006C960D lea eax, [esp+0x64]
    W32(c.esp + 0x5Cu, c.ecx);  // 006C9611 mov [esp+0x5C], ecx
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 006C9615 movss xmm0, dword ptr [esp+0x5C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB68u));  // 006C961B addss xmm0, [0x0083EB68]
    Push(c, c.eax);  // 006C9623 push eax
    W32(c.esp + 0x64u, c.edx);  // 006C9624 mov [esp+0x64], edx
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 006C9628 movss xmm1, dword ptr [esp+0x64]
    Push(c, c.edi);  // 006C962E push edi
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 006C962F movss [esp+0x6C], xmm2
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 006C9635 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 006C963B movss [esp+0x74], xmm1
    CallAt(c, R32(0x922794u), 0x006C9647);  // 006C9641 call [0x00922794]
    c.esp = c.esp + 0x3Cu;  // 006C9647 add esp, 0x3C
    Push(c, 0x819304u);  // 006C964A push 0x819304
    c.ecx = c.esp + 0x14u;  // 006C964F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C9658);  // 006C9653 call 0x0011EB50
    Push(c, 0x0u);  // 006C9658 push 0x00
    Push(c, 0x0u);  // 006C965A push 0x00
    Push(c, 0x0u);  // 006C965C push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006C965E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006C9662 push ecx
    Push(c, c.esi);  // 006C9663 push esi
    W32(c.esp + 0x64u, 0xAu);  // 006C9664 mov dword ptr [esp+0x64], 0x0A
    CallAt(c, R32(0x9221DCu), 0x006C9672);  // 006C966C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006C9672 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C9675 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebp);  // 006C9679 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C9682);  // 006C967D call 0x0011D640
    Push(c, 0x8192F0u);  // 006C9682 push 0x8192F0
    c.ecx = c.esp + 0x14u;  // 006C9687 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C9690);  // 006C968B call 0x0011EB50
    Push(c, 0x0u);  // 006C9690 push 0x00
    Push(c, 0x0u);  // 006C9692 push 0x00
    Push(c, 0x0u);  // 006C9694 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006C9696 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006C969A push edx
    Push(c, c.edi);  // 006C969B push edi
    W32(c.esp + 0x64u, 0xBu);  // 006C969C mov dword ptr [esp+0x64], 0x0B
    CallAt(c, R32(0x9221DCu), 0x006C96AA);  // 006C96A4 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006C96AA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006C96AD lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebp);  // 006C96B1 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C96BA);  // 006C96B5 call 0x0011D640
    Push(c, c.esi);  // 006C96BA push esi
    CallAt(c, R32(0x922574u), 0x006C96C1);  // 006C96BB call [0x00922574]
    Push(c, c.edi);  // 006C96C1 push edi
    CallAt(c, R32(0x922574u), 0x006C96C8);  // 006C96C2 call [0x00922574]
    c.esp = c.esp + 0x8u;  // 006C96C8 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006C96CB push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006C96D0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C96D9);  // 006C96D4 call 0x0011EB50
    Push(c, 0x819268u);  // 006C96D9 push 0x819268
    c.ecx = c.esp + 0x14u;  // 006C96DE lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0xCu);  // 006C96E2 mov dword ptr [esp+0x54], 0x0C
    CallAt(c, 0x0011EB50, 0x006C96EF);  // 006C96EA call 0x0011EB50
    Push(c, 0x0u);  // 006C96EF push 0x00
    Push(c, 0x0u);  // 006C96F1 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006C96F3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006C96F7 push eax
    c.ecx = c.esp + 0x1Cu;  // 006C96F8 lea ecx, [esp+0x1C]
    W8(c.esp + 0x5Cu, uint8_t(0xDu));  // 006C96FC mov byte ptr [esp+0x5C], 0x0D
    Push(c, c.ecx);  // 006C9701 push ecx
    CallAt(c, R32(0x9221CCu), 0x006C9708);  // 006C9702 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006C9708 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 006C970D mov [esp+0x18], eax
    if (ua == ub) {  // 006C9711 jnz 0x006C971B
        W32(c.esp + 0x18u, 0x0u);  // 006C9713 mov dword ptr [esp+0x18], 0x00
    }
    c.ecx = c.esp + 0x10u;  // 006C971B lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 006C971F mov byte ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011D640, 0x006C9729);  // 006C9724 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006C9729 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.ebp);  // 006C972D mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C9736);  // 006C9731 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006C9736 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 006C973C mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x18u;  // 006C9742 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006C9746 push ecx
    Push(c, c.eax);  // 006C9747 push eax
    CallAt(c, R32(0x922618u), 0x006C974E);  // 006C9748 call [0x00922618]
    c.eax = R32(0x921F94u);  // 006C974E mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006C9753 add esp, 0x08
    if (c.eax != 0) {  // 006C9758 jz 0x006C975F
        c.eax = c.eax + 0x4u;  // 006C975A add eax, 0x04
        goto loc_006C9761;  // 006C975D jmp 0x006C9761
    }
    c.eax = 0u;  // 006C975F xor eax, eax
loc_006C9761:
    c.esi = R32(c.eax);  // 006C9761 mov esi, [eax]
    Push(c, 0xCu);  // 006C9763 push 0x0C
    CallAt(c, R32(0x922928u), 0x006C976B);  // 006C9765 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C976B add esp, 0x04
    if (c.eax != 0) {  // 006C9770 jz 0x006C9784
        W32(c.eax, 0x7F5BA0u);  // 006C9772 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69ADE0u);  // 006C9778 mov dword ptr [eax+0x04], 0x69ADE0
        W32(c.eax + 0x8u, c.esi);  // 006C977F mov [eax+0x08], esi
        goto loc_006C9786;  // 006C9782 jmp 0x006C9786
    }
    c.eax = 0u;  // 006C9784 xor eax, eax
loc_006C9786:
    Push(c, 0x0u);  // 006C9786 push 0x00
    Push(c, c.eax);  // 006C9788 push eax
    Push(c, c.esi);  // 006C9789 push esi
    Push(c, 0x0u);  // 006C978A push 0x00
    Push(c, 0x0u);  // 006C978C push 0x00
    Push(c, 0x0u);  // 006C978E push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C9796);  // 006C9790 call [0x0092216C]
    Push(c, 0x40400000u);  // 006C9796 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006C97A0);  // 006C979B call 0x0011E4F0
    c.ecx = R32(0x921F94u);  // 006C97A0 mov ecx, [0x00921F94]
    c.esp = c.esp + 0x1Cu;  // 006C97A6 add esp, 0x1C
    if (c.ecx != 0) {  // 006C97AB jz 0x006C97B2
        c.ecx = c.ecx + 0x4u;  // 006C97AD add ecx, 0x04
        goto loc_006C97B4;  // 006C97B0 jmp 0x006C97B4
    }
    c.ecx = 0u;  // 006C97B2 xor ecx, ecx
loc_006C97B4:
    c.edx = R32(c.ecx);  // 006C97B4 mov edx, [ecx]
    Push(c, c.ecx);  // 006C97B6 push ecx
    c.eax = c.esp;  // 006C97B7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006C97B9 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 006C97BD mov [eax], edx
    CallAt(c, 0x0069B0D0, 0x006C97C4);  // 006C97BF call 0x0069B0D0
    c.esp = c.esp + 0x4u;  // 006C97C4 add esp, 0x04
    Push(c, 0x83AB88u);  // 006C97C7 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 006C97CC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C97D5);  // 006C97D0 call 0x0011EB50
    c.eax = R32(0x921FA8u);  // 006C97D5 mov eax, [0x00921FA8]
    Push(c, c.eax);  // 006C97DA push eax
    c.ecx = c.esp + 0x40u;  // 006C97DB lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006C97DF push ecx
    W32(c.esp + 0x58u, 0xEu);  // 006C97E0 mov dword ptr [esp+0x58], 0x0E
    CallAt(c, R32(0x922B20u), 0x006C97EE);  // 006C97E8 call [0x00922B20]
    c.edx = R32(c.eax);  // 006C97EE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006C97F0 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 006C97F3 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 006C97F7 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 006C97FA movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.ecx);  // 006C9800 mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 006C9804 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x7E5BF0u);  // 006C980A subss xmm1, [0x007E5BF0]
    Push(c, 0x0u);  // 006C9812 push 0x00
    c.eax = c.esp + 0x3Cu;  // 006C9814 lea eax, [esp+0x3C]
    W32(c.esp + 0x38u, c.edx);  // 006C9818 mov [esp+0x38], edx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006C981C movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 006C9822 addss xmm0, [0x0083EB3C]
    Push(c, c.eax);  // 006C982A push eax
    c.ecx = c.esp + 0x24u;  // 006C982B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006C982F push ecx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 006C9830 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 006C9836 movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006C983C movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222F0u), 0x006C9848);  // 006C9842 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006C9848 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006C984B lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006C984F mov esi, eax
    W32(c.esp + 0x50u, c.ebp);  // 006C9851 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C985A);  // 006C9855 call 0x0011D640
    Push(c, 0x83AB88u);  // 006C985A push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 006C985F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C9868);  // 006C9863 call 0x0011EB50
    c.edx = R32(0x921FA8u);  // 006C9868 mov edx, [0x00921FA8]
    Push(c, c.edx);  // 006C986E push edx
    c.eax = c.esp + 0x40u;  // 006C986F lea eax, [esp+0x40]
    Push(c, c.eax);  // 006C9873 push eax
    W32(c.esp + 0x58u, 0xFu);  // 006C9874 mov dword ptr [esp+0x58], 0x0F
    CallAt(c, R32(0x922B20u), 0x006C9882);  // 006C987C call [0x00922B20]
    c.ecx = R32(c.eax);  // 006C9882 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006C9884 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006C9887 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 006C988A mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 006C988E movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 006C9894 mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 006C9898 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x7E5BF0u));  // 006C989E addss xmm1, [0x007E5BF0]
    Push(c, 0x0u);  // 006C98A6 push 0x00
    c.ecx = c.esp + 0x3Cu;  // 006C98A8 lea ecx, [esp+0x3C]
    W32(c.esp + 0x38u, c.eax);  // 006C98AC mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006C98B0 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 006C98B6 addss xmm0, [0x0083EB3C]
    Push(c, c.ecx);  // 006C98BE push ecx
    c.edx = c.esp + 0x24u;  // 006C98BF lea edx, [esp+0x24]
    Push(c, c.edx);  // 006C98C3 push edx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 006C98C4 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 006C98CA movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006C98D0 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222F0u), 0x006C98DC);  // 006C98D6 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006C98DC add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006C98DF lea ecx, [esp+0x14]
    c.edi = c.eax;  // 006C98E3 mov edi, eax
    W32(c.esp + 0x50u, c.ebp);  // 006C98E5 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C98EE);  // 006C98E9 call 0x0011D640
    Push(c, 0x81925Cu);  // 006C98EE push 0x81925C
    c.ecx = c.esp + 0x18u;  // 006C98F3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C98FC);  // 006C98F7 call 0x0011EB50
    Push(c, 0x0u);  // 006C98FC push 0x00
    Push(c, 0x25635B90u);  // 006C98FE push 0x25635B90
    c.eax = c.esp + 0x1Cu;  // 006C9903 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006C9907 push eax
    Push(c, c.esi);  // 006C9908 push esi
    W32(c.esp + 0x60u, 0x10u);  // 006C9909 mov dword ptr [esp+0x60], 0x10
    CallAt(c, R32(0x9221E8u), 0x006C9917);  // 006C9911 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 006C9917 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006C991A lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 006C991E mov ebx, eax
    W32(c.esp + 0x50u, c.ebp);  // 006C9920 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C9929);  // 006C9924 call 0x0011D640
    c.eax = 0x25635B90u;  // 006C9929 mov eax, 0x25635B90
    Push(c, c.eax);  // 006C992E push eax
    Push(c, c.ecx);  // 006C992F push ecx
    c.eax = c.esp;  // 006C9930 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006C9932 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 006C9936 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006C993D);  // 006C9938 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006C993D add esp, 0x08
    Push(c, 0x819250u);  // 006C9940 push 0x819250
    c.ecx = c.esp + 0x18u;  // 006C9945 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C994E);  // 006C9949 call 0x0011EB50
    Push(c, 0x0u);  // 006C994E push 0x00
    Push(c, 0x25635B90u);  // 006C9950 push 0x25635B90
    c.ecx = c.esp + 0x1Cu;  // 006C9955 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006C9959 push ecx
    Push(c, c.edi);  // 006C995A push edi
    W32(c.esp + 0x60u, 0x11u);  // 006C995B mov dword ptr [esp+0x60], 0x11
    CallAt(c, R32(0x9221E8u), 0x006C9969);  // 006C9963 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 006C9969 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006C996C lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 006C9970 mov [esp+0x20], eax
    W32(c.esp + 0x50u, c.ebp);  // 006C9974 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C997D);  // 006C9978 call 0x0011D640
    c.eax = 0x25635B90u;  // 006C997D mov eax, 0x25635B90
    Push(c, c.eax);  // 006C9982 push eax
    Push(c, c.ecx);  // 006C9983 push ecx
    c.eax = c.esp;  // 006C9984 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006C9986 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 006C998A mov [eax], edi
    CallAt(c, 0x0011E570, 0x006C9991);  // 006C998C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006C9991 add esp, 0x08
    Push(c, 0x819248u);  // 006C9994 push 0x819248
    c.ecx = c.esp + 0x18u;  // 006C9999 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C99A2);  // 006C999D call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 006C99A2 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x50u, 0x12u);  // 006C99A8 mov dword ptr [esp+0x50], 0x12
    if (ua != 0) {  // 006C99B0 jz 0x006C99B7
        c.eax = c.eax + 0x6u;  // 006C99B2 add eax, 0x06
        goto loc_006C99B9;  // 006C99B5 jmp 0x006C99B9
    }
    c.eax = 0u;  // 006C99B7 xor eax, eax
loc_006C99B9:
    Push(c, 0x1u);  // 006C99B9 push 0x01
    Push(c, 0x3F000000u);  // 006C99BB push 0x3F000000
    Push(c, 0x0u);  // 006C99C0 push 0x00
    Push(c, 0x9479EDB3u);  // 006C99C2 push 0x9479EDB3
    Push(c, c.eax);  // 006C99C7 push eax
    CallAt(c, R32(0x922A30u), 0x006C99CE);  // 006C99C8 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 006C99CE add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006C99D1 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 006C99D5 mov [esp+0x10], eax
    W32(c.esp + 0x50u, c.ebp);  // 006C99D9 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C99E2);  // 006C99DD call 0x0011D640
    c.eax = R32(0x921F94u);  // 006C99E2 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006C99E9 jz 0x006C99F0
        c.ecx = c.eax + 0x4u;  // 006C99EB lea ecx, [eax+0x04]
        goto loc_006C99F2;  // 006C99EE jmp 0x006C99F2
    }
    c.ecx = 0u;  // 006C99F0 xor ecx, ecx
loc_006C99F2:
    c.edx = R32(c.ecx);  // 006C99F2 mov edx, [ecx]
    c.eax = 0x9479EDB3u;  // 006C99F4 mov eax, 0x9479EDB3
    Push(c, c.eax);  // 006C99F9 push eax
    Push(c, c.ecx);  // 006C99FA push ecx
    c.eax = c.esp;  // 006C99FB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006C99FD mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 006C9A01 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006C9A08);  // 006C9A03 call 0x0011E570
    c.eax = R32(c.esp + 0x18u);  // 006C9A08 mov eax, [esp+0x18]
    Push(c, 0x0u);  // 006C9A0C push 0x00
    Push(c, 0x5DEFF708u);  // 006C9A0E push 0x5DEFF708
    Push(c, c.eax);  // 006C9A13 push eax
    CallAt(c, R32(0x922A34u), 0x006C9A1A);  // 006C9A14 call [0x00922A34]
    Push(c, c.ebx);  // 006C9A1A push ebx
    CallAt(c, R32(0x9221ECu), 0x006C9A21);  // 006C9A1B call [0x009221EC]
    c.ecx = R32(c.esp + 0x38u);  // 006C9A21 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006C9A25 push ecx
    CallAt(c, R32(0x9221ECu), 0x006C9A2C);  // 006C9A26 call [0x009221EC]
    c.eax = R32(0x921F94u);  // 006C9A2C mov eax, [0x00921F94]
    c.esp = c.esp + 0x1Cu;  // 006C9A31 add esp, 0x1C
    if (c.eax != 0) {  // 006C9A36 jz 0x006C9A3D
        c.eax = c.eax + 0x4u;  // 006C9A38 add eax, 0x04
        goto loc_006C9A3F;  // 006C9A3B jmp 0x006C9A3F
    }
    c.eax = 0u;  // 006C9A3D xor eax, eax
loc_006C9A3F:
    c.ebx = R32(c.eax);  // 006C9A3F mov ebx, [eax]
    Push(c, 0xCu);  // 006C9A41 push 0x0C
    CallAt(c, R32(0x922928u), 0x006C9A49);  // 006C9A43 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C9A49 add esp, 0x04
    if (c.eax != 0) {  // 006C9A4E jz 0x006C9A62
        W32(c.eax, 0x7F5BA0u);  // 006C9A50 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6956E0u);  // 006C9A56 mov dword ptr [eax+0x04], 0x6956E0
        W32(c.eax + 0x8u, c.ebx);  // 006C9A5D mov [eax+0x08], ebx
        goto loc_006C9A64;  // 006C9A60 jmp 0x006C9A64
    }
    c.eax = 0u;  // 006C9A62 xor eax, eax
loc_006C9A64:
    Push(c, 0x0u);  // 006C9A64 push 0x00
    Push(c, c.eax);  // 006C9A66 push eax
    Push(c, c.ebx);  // 006C9A67 push ebx
    Push(c, 0x0u);  // 006C9A68 push 0x00
    Push(c, 0x0u);  // 006C9A6A push 0x00
    Push(c, 0x0u);  // 006C9A6C push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C9A74);  // 006C9A6E call [0x0092216C]
    c.edx = R32(0x921F94u);  // 006C9A74 mov edx, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006C9A7A add esp, 0x18
    Push(c, 0x819240u);  // 006C9A7D push 0x819240
    Push(c, c.ecx);  // 006C9A82 push ecx
    c.ecx = R32(c.edx + 0x8A0u);  // 006C9A83 mov ecx, [edx+0x8A0]
    c.eax = c.esp;  // 006C9A89 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006C9A8B mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006C9A8F mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006C9A96);  // 006C9A91 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C9A96 add esp, 0x08
    CallAt(c, 0x006A25D0, 0x006C9A9E);  // 006C9A99 call 0x006A25D0
    CallAt(c, 0x006C56C0, 0x006C9AA3);  // 006C9A9E call 0x006C56C0
    c.ecx = R32(0x921F94u);  // 006C9AA3 mov ecx, [0x00921F94]
    if (c.ecx != 0) {  // 006C9AAB jz 0x006C9AB2
        c.ecx = c.ecx + 0x4u;  // 006C9AAD add ecx, 0x04
        goto loc_006C9AB4;  // 006C9AB0 jmp 0x006C9AB4
    }
    c.ecx = 0u;  // 006C9AB2 xor ecx, ecx
loc_006C9AB4:
    c.edx = R32(c.ecx);  // 006C9AB4 mov edx, [ecx]
    c.eax = 0x5DEFF708u;  // 006C9AB6 mov eax, 0x5DEFF708
    Push(c, c.eax);  // 006C9ABB push eax
    Push(c, c.ecx);  // 006C9ABC push ecx
    c.eax = c.esp;  // 006C9ABD mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006C9ABF mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 006C9AC3 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006C9ACA);  // 006C9AC5 call 0x0011E570
    Push(c, 0x819238u);  // 006C9ACA push 0x819238
    CallAt(c, 0x005B45B0, 0x006C9AD4);  // 006C9ACF call 0x005B45B0
    c.esp = c.esp + 0xCu;  // 006C9AD4 add esp, 0x0C
    Push(c, 0x819220u);  // 006C9AD7 push 0x819220
    c.ecx = c.esp + 0x18u;  // 006C9ADC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C9AE5);  // 006C9AE0 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006C9AE5 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x968u);  // 006C9AEA mov eax, [eax+0x968]
    Push(c, 0x0u);  // 006C9AF0 push 0x00
    Push(c, 0x0u);  // 006C9AF2 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006C9AF4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006C9AF8 push ecx
    Push(c, c.eax);  // 006C9AF9 push eax
    W32(c.esp + 0x60u, 0x13u);  // 006C9AFA mov dword ptr [esp+0x60], 0x13
    CallAt(c, R32(0x92220Cu), 0x006C9B08);  // 006C9B02 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006C9B08 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006C9B0B lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.ebp);  // 006C9B0F mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C9B18);  // 006C9B13 call 0x0011D640
    c.edx = R32(0x921FA8u);  // 006C9B18 mov edx, [0x00921FA8]
    Push(c, c.edx);  // 006C9B1E push edx
    CallAt(c, R32(0x92250Cu), 0x006C9B25);  // 006C9B1F call [0x0092250C]
    Push(c, c.esi);  // 006C9B25 push esi
    CallAt(c, R32(0x922540u), 0x006C9B2C);  // 006C9B26 call [0x00922540]
    Push(c, c.edi);  // 006C9B2C push edi
    CallAt(c, R32(0x922540u), 0x006C9B33);  // 006C9B2D call [0x00922540]
    c.eax = R32(0x921F94u);  // 006C9B33 mov eax, [0x00921F94]
    c.ecx = c.eax + 0x840u;  // 006C9B38 lea ecx, [eax+0x840]
    c.esp = c.esp + 0xCu;  // 006C9B3E add esp, 0x0C
    Push(c, c.ecx);  // 006C9B41 push ecx
    c.ecx = c.eax + 0xA3Cu;  // 006C9B42 lea ecx, [eax+0xA3C]
    CallAt(c, 0x00015B50, 0x006C9B4D);  // 006C9B48 call 0x00015B50
    c.eax = R32(0x921F94u);  // 006C9B4D mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x7F8u);  // 006C9B52 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x840u);  // 006C9B58 mov eax, [eax+0x840]
    Push(c, c.ecx);  // 006C9B5E push ecx
    Push(c, c.eax);  // 006C9B5F push eax
    CallAt(c, R32(0x92268Cu), 0x006C9B66);  // 006C9B60 call [0x0092268C]
    c.eax = R32(0x921F94u);  // 006C9B66 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006C9B6B add esp, 0x08
    if (c.eax != 0) {  // 006C9B70 jz 0x006C9B77
        c.eax = c.eax + 0x4u;  // 006C9B72 add eax, 0x04
        goto loc_006C9B79;  // 006C9B75 jmp 0x006C9B79
    }
    c.eax = 0u;  // 006C9B77 xor eax, eax
loc_006C9B79:
    LoadSS(c, 0, R32(0x83EC24u));  // 006C9B79 movss xmm0, dword ptr [0x0083EC24]
    Push(c, c.ecx);  // 006C9B81 push ecx
    c.ecx = c.esp;  // 006C9B82 mov ecx, esp
    W8(c.ecx, uint8_t(0x0u));  // 006C9B84 mov byte ptr [ecx], 0x00
    W32(c.esp + 0x24u, c.esp);  // 006C9B87 mov [esp+0x24], esp
    Push(c, c.ecx);  // 006C9B8B push ecx
    c.ecx = c.esp;  // 006C9B8C mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006C9B8E mov [esp+0x28], esp
    W32(c.ecx, c.xmm[0].u[0]);  // 006C9B92 movss [ecx], xmm0
    c.edx = R32(c.eax);  // 006C9B96 mov edx, [eax]
    Push(c, c.ecx);  // 006C9B98 push ecx
    c.ecx = c.esp;  // 006C9B99 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006C9B9B mov [esp+0x2C], esp
    W32(c.ecx, c.edx);  // 006C9B9F mov [ecx], edx
    CallAt(c, 0x00148CE0, 0x006C9BA6);  // 006C9BA1 call 0x00148CE0
    c.eax = R32(0x921F94u);  // 006C9BA6 mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 006C9BAB add esp, 0x0C
    if (c.eax != 0) {  // 006C9BB0 jz 0x006C9BB7
        c.esi = c.eax + 0x4u;  // 006C9BB2 lea esi, [eax+0x04]
        goto loc_006C9BB9;  // 006C9BB5 jmp 0x006C9BB9
    }
    c.esi = 0u;  // 006C9BB7 xor esi, esi
loc_006C9BB9:
    c.eax = c.esp + 0x20u;  // 006C9BB9 lea eax, [esp+0x20]
    Push(c, 0x815C7Cu);  // 006C9BBD push 0x815C7C
    Push(c, c.eax);  // 006C9BC2 push eax
    CallAt(c, 0x0011D890, 0x006C9BC8);  // 006C9BC3 call 0x0011D890
    c.eax = R32(c.eax);  // 006C9BC8 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006C9BCA mov ecx, [esi]
    Push(c, c.eax);  // 006C9BCC push eax
    Push(c, c.ecx);  // 006C9BCD push ecx
    CallAt(c, R32(0x9221A4u), 0x006C9BD4);  // 006C9BCE call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006C9BD4 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006C9BD9 add esp, 0x10
    if (c.eax != 0) {  // 006C9BDE jz 0x006C9BE5
        c.ecx = c.eax + 0x4u;  // 006C9BE0 lea ecx, [eax+0x04]
        goto loc_006C9BE7;  // 006C9BE3 jmp 0x006C9BE7
    }
    c.ecx = 0u;  // 006C9BE5 xor ecx, ecx
loc_006C9BE7:
    c.eax = 0x88C7E941u;  // 006C9BE7 mov eax, 0x88C7E941
    Push(c, c.eax);  // 006C9BEC push eax
    Push(c, c.ecx);  // 006C9BED push ecx
    c.ecx = R32(c.ecx);  // 006C9BEE mov ecx, [ecx]
    c.eax = c.esp;  // 006C9BF0 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006C9BF2 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006C9BF6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006C9BFD);  // 006C9BF8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006C9BFD add esp, 0x08
    Push(c, 0x819218u);  // 006C9C00 push 0x819218
    c.ecx = c.esp + 0x20u;  // 006C9C05 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006C9C0E);  // 006C9C09 call 0x0011EB50
    c.eax = R32(c.esp + 0x1Cu);  // 006C9C0E mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x50u, 0x14u);  // 006C9C14 mov dword ptr [esp+0x50], 0x14
    if (ua != 0) {  // 006C9C1C jz 0x006C9C23
        c.eax = c.eax + 0x6u;  // 006C9C1E add eax, 0x06
        goto loc_006C9C25;  // 006C9C21 jmp 0x006C9C25
    }
    c.eax = 0u;  // 006C9C23 xor eax, eax
loc_006C9C25:
    Push(c, c.eax);  // 006C9C25 push eax
    CallAt(c, R32(0x922320u), 0x006C9C2C);  // 006C9C26 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 006C9C2C add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 006C9C2F lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.ebp);  // 006C9C33 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x006C9C3C);  // 006C9C37 call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 006C9C3C mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 006C9C40 pop edi
    c.esi = Pop(c);  // 006C9C41 pop esi
    c.ebp = Pop(c);  // 006C9C42 pop ebp
    W32(c.fs_base, c.ecx);  // 006C9C43 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C9C4A pop ebx
    c.esp = c.esp + 0x44u;  // 006C9C4B add esp, 0x44
    return Ret(c);  // 006C9C4E ret
}

// BroLvl_omaha_beach_BoatHitLines_WaitNotify_6CE310 (006CE310): a piece of BroLvl_omaha_beach_BoatHitLines (+0x180); the texts player_boat, tag_Hawkins, tag_Bloomfield, tag_Kelly, tag_Smith, gameplay_start, lci, mg_beach_trig, trigger, Machine gun nest ahead!!, SQD_SMI_SIT_06_Machinegun, mg_binoc_trigger, targetname, mine_node, reached_wait_node, OMA_LCI_MIne, fire_fuel_a150_xxlg_a, binoculars_seaspray, OMA_88_by, omaha_artillery_dirt, OMA_Warehouse_door_explo, hit_mines; calls Mission_Call141890, BroLvl_omaha_beach_SetCutsceneModels, ScriptString_FromText, Scr_StartThread_ent_str_PROLOGUE, ScriptString_Release, BroLvl_omaha_beach_Event1Spotter, Scr_HashName, Scr_WaitTillTimeout, ScrWait_NotifyName, ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_GetArgStrings, Scr_StartThread_ent_arrent_str_arr_i_OMAHEACH, Scr_Wait, BroLvl_omaha_beach_BoatHitLines, Scr_Free; the script interface's 0x922824, 0x922828, 0x922928, 0x92216C, 0x9224F4, 0x9221A4, 0x922320, 0x922364, 0x9221C4, 0x92220C, 0x9221D0, 0x922888, 0x9221DC, 0x922B20, 0x922444, 0x9227CC; an SEH frame
void BroLvl_omaha_beach_BoatHitLines_WaitNotify_6CE310(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006CE310 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006CE316 push 0xFFFFFFFF
    Push(c, 0x35F244u);  // 006CE318 push 0x35F244
    Push(c, c.eax);  // 006CE31D push eax
    c.eax = R32(0x921F94u);  // 006CE31E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006CE323 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 006CE32A sub esp, 0x34
    Push(c, c.ebx);  // 006CE32D push ebx
    Push(c, c.ebp);  // 006CE32E push ebp
    Push(c, c.esi);  // 006CE32F push esi
    c.esi = 0u;  // 006CE330 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 006CE334 push edi
    if (ua != ub) {  // 006CE335 jz 0x006CE33C
        c.ecx = c.eax + 0x4u;  // 006CE337 lea ecx, [eax+0x04]
        goto loc_006CE33E;  // 006CE33A jmp 0x006CE33E
    }
    c.ecx = 0u;  // 006CE33C xor ecx, ecx
loc_006CE33E:
    c.xmm[0] = X86Xmm{};  // 006CE33E xorps xmm0, xmm0
    Push(c, c.ecx);  // 006CE341 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 006CE342 mov [esp+0x1C], esp
    c.eax = c.esp;  // 006CE346 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 006CE348 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 006CE34B push ecx
    c.eax = c.esp;  // 006CE34C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006CE34E mov [esp+0x1C], esp
    Push(c, c.ecx);  // 006CE352 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 006CE353 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 006CE357 mov ecx, [ecx]
    c.eax = c.esp;  // 006CE359 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006CE35B mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006CE35F mov [eax], ecx
    CallAt(c, 0x00148CE0, 0x006CE366);  // 006CE361 call 0x00148CE0
    c.edx = R32(0x921FA8u);  // 006CE366 mov edx, [0x00921FA8]
    Push(c, c.esi);  // 006CE36C push esi
    Push(c, c.edx);  // 006CE36D push edx
    CallAt(c, R32(0x922824u), 0x006CE374);  // 006CE36E call [0x00922824]
    c.eax = R32(0x921FA8u);  // 006CE374 mov eax, [0x00921FA8]
    Push(c, c.esi);  // 006CE379 push esi
    Push(c, c.eax);  // 006CE37A push eax
    CallAt(c, R32(0x922828u), 0x006CE381);  // 006CE37B call [0x00922828]
    c.eax = R32(0x921F94u);  // 006CE381 mov eax, [0x00921F94]
    c.esp = c.esp + 0x1Cu;  // 006CE386 add esp, 0x1C
    if (c.eax != c.esi) {  // 006CE38B jz 0x006CE392
        c.ecx = c.eax + 0x4u;  // 006CE38D lea ecx, [eax+0x04]
        goto loc_006CE394;  // 006CE390 jmp 0x006CE394
    }
    c.ecx = 0u;  // 006CE392 xor ecx, ecx
loc_006CE394:
    Push(c, c.ecx);  // 006CE394 push ecx
    c.ecx = R32(c.ecx);  // 006CE395 mov ecx, [ecx]
    c.eax = c.esp;  // 006CE397 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006CE399 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006CE39D mov [eax], ecx
    CallAt(c, 0x00693FF0, 0x006CE3A4);  // 006CE39F call 0x00693FF0
    c.esp = c.esp + 0x4u;  // 006CE3A4 add esp, 0x04
    Push(c, 0x817604u);  // 006CE3A7 push 0x817604
    c.ecx = c.esp + 0x18u;  // 006CE3AC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CE3B5);  // 006CE3B0 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006CE3B5 mov edx, [0x00921F94]
    Push(c, c.eax);  // 006CE3BB push eax
    Push(c, c.ecx);  // 006CE3BC push ecx
    c.ecx = R32(c.edx + 0x8BCu);  // 006CE3BD mov ecx, [edx+0x8BC]
    c.eax = c.esp;  // 006CE3C3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006CE3C5 mov [esp+0x18], esp
    Push(c, 0x6B3D60u);  // 006CE3C9 push 0x6B3D60
    Push(c, c.esi);  // 006CE3CE push esi
    Push(c, c.esi);  // 006CE3CF push esi
    Push(c, c.esi);  // 006CE3D0 push esi
    Push(c, c.esi);  // 006CE3D1 push esi
    W32(c.esp + 0x68u, c.esi);  // 006CE3D2 mov [esp+0x68], esi
    W32(c.eax, c.ecx);  // 006CE3D6 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006CE3DD);  // 006CE3D8 call 0x0045A7C0
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006CE3DD or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 006CE3E0 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 006CE3E3 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.ebp);  // 006CE3E7 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x006CE3F0);  // 006CE3EB call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CE3F0 mov eax, [0x00921F94]
    if (c.eax != c.esi) {  // 006CE3F7 jz 0x006CE3FE
        c.eax = c.eax + 0x4u;  // 006CE3F9 add eax, 0x04
        goto loc_006CE400;  // 006CE3FC jmp 0x006CE400
    }
    c.eax = 0u;  // 006CE3FE xor eax, eax
loc_006CE400:
    c.edi = R32(c.eax);  // 006CE400 mov edi, [eax]
    Push(c, 0xCu);  // 006CE402 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CE40A);  // 006CE404 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CE40A add esp, 0x04
    if (c.eax != c.esi) {  // 006CE40F jz 0x006CE423
        W32(c.eax, 0x7F5BA0u);  // 006CE411 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x696B60u);  // 006CE417 mov dword ptr [eax+0x04], 0x696B60
        W32(c.eax + 0x8u, c.edi);  // 006CE41E mov [eax+0x08], edi
        goto loc_006CE425;  // 006CE421 jmp 0x006CE425
    }
    c.eax = 0u;  // 006CE423 xor eax, eax
loc_006CE425:
    Push(c, c.esi);  // 006CE425 push esi
    Push(c, c.eax);  // 006CE426 push eax
    Push(c, c.edi);  // 006CE427 push edi
    Push(c, c.esi);  // 006CE428 push esi
    Push(c, c.esi);  // 006CE429 push esi
    Push(c, c.esi);  // 006CE42A push esi
    CallAt(c, R32(0x92216Cu), 0x006CE431);  // 006CE42B call [0x0092216C]
    c.edx = R32(0x921F94u);  // 006CE431 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x844u);  // 006CE437 mov eax, [edx+0x844]
    c.esp = c.esp + 0x18u;  // 006CE43D add esp, 0x18
    if (c.eax != c.esi) goto loc_006CE48D;  // 006CE442 jnz 0x006CE48D
    CallAt(c, 0x006B32B0, 0x006CE449);  // 006CE444 call 0x006B32B0
    c.eax = R32(0x921F94u);  // 006CE449 mov eax, [0x00921F94]
    if (c.eax != c.esi) {  // 006CE450 jz 0x006CE457
        c.eax = c.eax + 0x4u;  // 006CE452 add eax, 0x04
        goto loc_006CE459;  // 006CE455 jmp 0x006CE459
    }
    c.eax = 0u;  // 006CE457 xor eax, eax
loc_006CE459:
    c.edi = R32(c.eax);  // 006CE459 mov edi, [eax]
    Push(c, 0xCu);  // 006CE45B push 0x0C
    CallAt(c, R32(0x922928u), 0x006CE463);  // 006CE45D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CE463 add esp, 0x04
    if (c.eax != c.esi) {  // 006CE468 jz 0x006CE47C
        W32(c.eax, 0x7F5BA0u);  // 006CE46A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x694410u);  // 006CE470 mov dword ptr [eax+0x04], 0x694410
        W32(c.eax + 0x8u, c.edi);  // 006CE477 mov [eax+0x08], edi
        goto loc_006CE47E;  // 006CE47A jmp 0x006CE47E
    }
    c.eax = 0u;  // 006CE47C xor eax, eax
loc_006CE47E:
    Push(c, c.esi);  // 006CE47E push esi
    Push(c, c.eax);  // 006CE47F push eax
    Push(c, c.edi);  // 006CE480 push edi
    Push(c, c.esi);  // 006CE481 push esi
    Push(c, c.esi);  // 006CE482 push esi
    Push(c, c.esi);  // 006CE483 push esi
    CallAt(c, R32(0x92216Cu), 0x006CE48A);  // 006CE484 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006CE48A add esp, 0x18
loc_006CE48D:
    Push(c, 0x8173E4u);  // 006CE48D push 0x8173E4
    c.ecx = c.esp + 0x14u;  // 006CE492 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CE49B);  // 006CE496 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006CE49B xorps xmm0, xmm0
    c.eax = R32(0x921F94u);  // 006CE49E mov eax, [0x00921F94]
    Push(c, c.esi);  // 006CE4A3 push esi
    c.edx = c.esp + 0x30u;  // 006CE4A4 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006CE4A8 push edx
    c.edx = c.esp + 0x40u;  // 006CE4A9 lea edx, [esp+0x40]
    Push(c, c.edx);  // 006CE4AD push edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006CE4AE movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006CE4B4 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006CE4BA movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006CE4C0 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006CE4C6 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006CE4CC movss [esp+0x4C], xmm0
    c.ecx = R32(c.eax + 0x8BCu);  // 006CE4D2 mov ecx, [eax+0x8BC]
    c.eax = R32(c.eax + 0x8A0u);  // 006CE4D8 mov eax, [eax+0x8A0]
    c.edx = c.esp + 0x1Cu;  // 006CE4DE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006CE4E2 push edx
    Push(c, c.ecx);  // 006CE4E3 push ecx
    Push(c, c.eax);  // 006CE4E4 push eax
    W32(c.esp + 0x64u, 0x1u);  // 006CE4E5 mov dword ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9224F4u), 0x006CE4F3);  // 006CE4ED call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006CE4F3 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006CE4F6 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.ebp);  // 006CE4FA mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x006CE503);  // 006CE4FE call 0x0011D640
    Push(c, 0x8173D4u);  // 006CE503 push 0x8173D4
    c.ecx = c.esp + 0x14u;  // 006CE508 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CE511);  // 006CE50C call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006CE511 xorps xmm0, xmm0
    c.eax = R32(0x921F94u);  // 006CE514 mov eax, [0x00921F94]
    Push(c, c.esi);  // 006CE519 push esi
    c.edx = c.esp + 0x3Cu;  // 006CE51A lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006CE51E push edx
    c.edx = c.esp + 0x34u;  // 006CE51F lea edx, [esp+0x34]
    Push(c, c.edx);  // 006CE523 push edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006CE524 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006CE52A movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006CE530 movss [esp+0x4C], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006CE536 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006CE53C movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006CE542 movss [esp+0x40], xmm0
    c.ecx = R32(c.eax + 0x8BCu);  // 006CE548 mov ecx, [eax+0x8BC]
    c.eax = R32(c.eax + 0x854u);  // 006CE54E mov eax, [eax+0x854]
    c.edx = c.esp + 0x1Cu;  // 006CE554 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006CE558 push edx
    Push(c, c.ecx);  // 006CE559 push ecx
    Push(c, c.eax);  // 006CE55A push eax
    W32(c.esp + 0x64u, 0x2u);  // 006CE55B mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9224F4u), 0x006CE569);  // 006CE563 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006CE569 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006CE56C lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.ebp);  // 006CE570 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x006CE579);  // 006CE574 call 0x0011D640
    Push(c, 0x8173C8u);  // 006CE579 push 0x8173C8
    c.ecx = c.esp + 0x14u;  // 006CE57E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CE587);  // 006CE582 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006CE587 xorps xmm0, xmm0
    c.eax = R32(0x921F94u);  // 006CE58A mov eax, [0x00921F94]
    Push(c, c.esi);  // 006CE58F push esi
    c.edx = c.esp + 0x3Cu;  // 006CE590 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006CE594 push edx
    c.edx = c.esp + 0x34u;  // 006CE595 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006CE599 push edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006CE59A movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006CE5A0 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006CE5A6 movss [esp+0x4C], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006CE5AC movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006CE5B2 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006CE5B8 movss [esp+0x40], xmm0
    c.ecx = R32(c.eax + 0x8BCu);  // 006CE5BE mov ecx, [eax+0x8BC]
    c.eax = R32(c.eax + 0x840u);  // 006CE5C4 mov eax, [eax+0x840]
    c.edx = c.esp + 0x1Cu;  // 006CE5CA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006CE5CE push edx
    W32(c.esp + 0x5Cu, 0x3u);  // 006CE5CF mov dword ptr [esp+0x5C], 0x03
    Push(c, c.ecx);  // 006CE5D7 push ecx
    Push(c, c.eax);  // 006CE5D8 push eax
    CallAt(c, R32(0x9224F4u), 0x006CE5DF);  // 006CE5D9 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006CE5DF add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006CE5E2 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.ebp);  // 006CE5E6 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x006CE5EF);  // 006CE5EA call 0x0011D640
    Push(c, 0x8173BCu);  // 006CE5EF push 0x8173BC
    c.ecx = c.esp + 0x14u;  // 006CE5F4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CE5FD);  // 006CE5F8 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006CE5FD xorps xmm0, xmm0
    c.eax = R32(0x921F94u);  // 006CE600 mov eax, [0x00921F94]
    Push(c, c.esi);  // 006CE605 push esi
    c.edx = c.esp + 0x3Cu;  // 006CE606 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006CE60A push edx
    c.edx = c.esp + 0x34u;  // 006CE60B lea edx, [esp+0x34]
    Push(c, c.edx);  // 006CE60F push edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006CE610 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006CE616 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006CE61C movss [esp+0x4C], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006CE622 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006CE628 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006CE62E movss [esp+0x40], xmm0
    c.ecx = R32(c.eax + 0x8BCu);  // 006CE634 mov ecx, [eax+0x8BC]
    c.eax = R32(c.eax + 0x968u);  // 006CE63A mov eax, [eax+0x968]
    c.edx = c.esp + 0x1Cu;  // 006CE640 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006CE644 push edx
    Push(c, c.ecx);  // 006CE645 push ecx
    Push(c, c.eax);  // 006CE646 push eax
    W32(c.esp + 0x64u, 0x4u);  // 006CE647 mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9224F4u), 0x006CE655);  // 006CE64F call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006CE655 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006CE658 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.ebp);  // 006CE65C mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x006CE665);  // 006CE660 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CE665 mov eax, [0x00921F94]
    if (c.eax != c.esi) {  // 006CE66C jz 0x006CE673
        c.ecx = c.eax + 0x4u;  // 006CE66E lea ecx, [eax+0x04]
        goto loc_006CE675;  // 006CE671 jmp 0x006CE675
    }
    c.ecx = 0u;  // 006CE673 xor ecx, ecx
loc_006CE675:
    LoadSS(c, 0, R32(0x83EC24u));  // 006CE675 movss xmm0, dword ptr [0x0083EC24]
    Push(c, c.ecx);  // 006CE67D push ecx
    c.eax = c.esp;  // 006CE67E mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 006CE680 mov byte ptr [eax], 0x00
    W32(c.esp + 0x18u, c.esp);  // 006CE683 mov [esp+0x18], esp
    Push(c, c.ecx);  // 006CE687 push ecx
    c.eax = c.esp;  // 006CE688 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006CE68A mov [esp+0x1C], esp
    Push(c, c.ecx);  // 006CE68E push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 006CE68F movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 006CE693 mov ecx, [ecx]
    c.eax = c.esp;  // 006CE695 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006CE697 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006CE69B mov [eax], ecx
    CallAt(c, 0x00148CE0, 0x006CE6A2);  // 006CE69D call 0x00148CE0
    c.eax = R32(0x921F94u);  // 006CE6A2 mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 006CE6A7 add esp, 0x0C
    if (c.eax != c.esi) {  // 006CE6AC jz 0x006CE6B3
        c.edi = c.eax + 0x4u;  // 006CE6AE lea edi, [eax+0x04]
        goto loc_006CE6B5;  // 006CE6B1 jmp 0x006CE6B5
    }
    c.edi = 0u;  // 006CE6B3 xor edi, edi
loc_006CE6B5:
    c.edx = c.esp + 0x14u;  // 006CE6B5 lea edx, [esp+0x14]
    Push(c, 0x81693Cu);  // 006CE6B9 push 0x81693C
    Push(c, c.edx);  // 006CE6BE push edx
    CallAt(c, 0x0011D890, 0x006CE6C4);  // 006CE6BF call 0x0011D890
    c.eax = R32(c.eax);  // 006CE6C4 mov eax, [eax]
    c.ecx = R32(c.edi);  // 006CE6C6 mov ecx, [edi]
    Push(c, c.eax);  // 006CE6C8 push eax
    Push(c, c.ecx);  // 006CE6C9 push ecx
    CallAt(c, R32(0x9221A4u), 0x006CE6D0);  // 006CE6CA call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006CE6D0 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006CE6D5 add esp, 0x10
    if (c.eax != c.esi) {  // 006CE6DA jz 0x006CE6E1
        c.ecx = c.eax + 0x4u;  // 006CE6DC lea ecx, [eax+0x04]
        goto loc_006CE6E3;  // 006CE6DF jmp 0x006CE6E3
    }
    c.ecx = 0u;  // 006CE6E1 xor ecx, ecx
loc_006CE6E3:
    c.eax = 0x88C7E941u;  // 006CE6E3 mov eax, 0x88C7E941
    Push(c, 0x40A00000u);  // 006CE6E8 push 0x40A00000
    Push(c, c.eax);  // 006CE6ED push eax
    Push(c, c.ecx);  // 006CE6EE push ecx
    c.ecx = R32(c.ecx);  // 006CE6EF mov ecx, [ecx]
    c.eax = c.esp;  // 006CE6F1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006CE6F3 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006CE6F7 mov [eax], ecx
    CallAt(c, 0x0011E5E0, 0x006CE6FE);  // 006CE6F9 call 0x0011E5E0
    c.esp = c.esp + 0xCu;  // 006CE6FE add esp, 0x0C
    Push(c, 0x817600u);  // 006CE701 push 0x817600
    c.ecx = c.esp + 0x14u;  // 006CE706 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CE70F);  // 006CE70A call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 006CE70F mov eax, [esp+0x10]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x4Cu, 0x5u);  // 006CE715 mov dword ptr [esp+0x4C], 0x05
    if (ua != ub) {  // 006CE71D jz 0x006CE724
        c.eax = c.eax + 0x6u;  // 006CE71F add eax, 0x06
        goto loc_006CE726;  // 006CE722 jmp 0x006CE726
    }
    c.eax = 0u;  // 006CE724 xor eax, eax
loc_006CE726:
    Push(c, c.eax);  // 006CE726 push eax
    CallAt(c, R32(0x922320u), 0x006CE72D);  // 006CE727 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 006CE72D add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006CE730 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.ebp);  // 006CE734 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x006CE73D);  // 006CE738 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CE73D mov eax, [0x00921F94]
    if (c.eax != c.esi) {  // 006CE744 jz 0x006CE74B
        c.eax = c.eax + 0x4u;  // 006CE746 add eax, 0x04
        goto loc_006CE74D;  // 006CE749 jmp 0x006CE74D
    }
    c.eax = 0u;  // 006CE74B xor eax, eax
loc_006CE74D:
    c.edi = R32(c.eax);  // 006CE74D mov edi, [eax]
    Push(c, 0xCu);  // 006CE74F push 0x0C
    CallAt(c, R32(0x922928u), 0x006CE757);  // 006CE751 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CE757 add esp, 0x04
    if (c.eax != c.esi) {  // 006CE75C jz 0x006CE770
        W32(c.eax, 0x7F5BA0u);  // 006CE75E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A6D80u);  // 006CE764 mov dword ptr [eax+0x04], 0x6A6D80
        W32(c.eax + 0x8u, c.edi);  // 006CE76B mov [eax+0x08], edi
        goto loc_006CE772;  // 006CE76E jmp 0x006CE772
    }
    c.eax = 0u;  // 006CE770 xor eax, eax
loc_006CE772:
    Push(c, c.esi);  // 006CE772 push esi
    Push(c, c.eax);  // 006CE773 push eax
    Push(c, c.edi);  // 006CE774 push edi
    Push(c, c.esi);  // 006CE775 push esi
    Push(c, c.esi);  // 006CE776 push esi
    Push(c, c.esi);  // 006CE777 push esi
    CallAt(c, R32(0x92216Cu), 0x006CE77E);  // 006CE778 call [0x0092216C]
    Push(c, 0x71566E95u);  // 006CE77E push 0x71566E95
    CallAt(c, R32(0x922364u), 0x006CE789);  // 006CE783 call [0x00922364]
    c.esp = c.esp + 0x1Cu;  // 006CE789 add esp, 0x1C
    Push(c, 0x817DF0u);  // 006CE78C push 0x817DF0
    c.ecx = c.esp + 0x14u;  // 006CE791 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CE79A);  // 006CE795 call 0x0011EB50
    Push(c, c.esi);  // 006CE79A push esi
    Push(c, c.esi);  // 006CE79B push esi
    Push(c, c.esi);  // 006CE79C push esi
    c.edx = c.esp + 0x1Cu;  // 006CE79D lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006CE7A1 push 0xD786B4C
    Push(c, c.edx);  // 006CE7A6 push edx
    W32(c.esp + 0x60u, 0x6u);  // 006CE7A7 mov dword ptr [esp+0x60], 0x06
    CallAt(c, R32(0x9221C4u), 0x006CE7B5);  // 006CE7AF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006CE7B5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006CE7B8 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006CE7BC mov edi, eax
    W32(c.esp + 0x4Cu, c.ebp);  // 006CE7BE mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x006CE7C7);  // 006CE7C2 call 0x0011D640
    Push(c, 0x83AA58u);  // 006CE7C7 push 0x83AA58
    Push(c, c.ecx);  // 006CE7CC push ecx
    c.eax = c.esp;  // 006CE7CD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006CE7CF mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 006CE7D3 mov [eax], edi
    CallAt(c, 0x0011E750, 0x006CE7DA);  // 006CE7D5 call 0x0011E750
    Push(c, 0x819954u);  // 006CE7DA push 0x819954
    CallAt(c, 0x005B45B0, 0x006CE7E4);  // 006CE7DF call 0x005B45B0
    c.esp = c.esp + 0xCu;  // 006CE7E4 add esp, 0x0C
    Push(c, 0x819938u);  // 006CE7E7 push 0x819938
    c.ecx = c.esp + 0x14u;  // 006CE7EC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CE7F5);  // 006CE7F0 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006CE7F5 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x968u);  // 006CE7FA mov eax, [eax+0x968]
    Push(c, c.esi);  // 006CE800 push esi
    Push(c, c.esi);  // 006CE801 push esi
    c.ecx = c.esp + 0x18u;  // 006CE802 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006CE806 push ecx
    Push(c, c.eax);  // 006CE807 push eax
    W32(c.esp + 0x5Cu, 0x7u);  // 006CE808 mov dword ptr [esp+0x5C], 0x07
    CallAt(c, R32(0x92220Cu), 0x006CE816);  // 006CE810 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006CE816 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006CE819 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.ebp);  // 006CE81D mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x006CE826);  // 006CE821 call 0x0011D640
    W32(c.esp + 0x20u, c.esi);  // 006CE826 mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 006CE82A mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 006CE82E mov [esp+0x28], esi
    c.ebx = 0x8u;  // 006CE832 mov ebx, 0x08
    Push(c, 0x819924u);  // 006CE837 push 0x819924
    c.ecx = c.esp + 0x14u;  // 006CE83C lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.ebx);  // 006CE840 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x006CE849);  // 006CE844 call 0x0011EB50
    Push(c, c.esi);  // 006CE849 push esi
    c.edx = c.esp + 0x24u;  // 006CE84A lea edx, [esp+0x24]
    Push(c, c.edx);  // 006CE84E push edx
    c.eax = 0xD786B4Cu;  // 006CE84F mov eax, 0xD786B4C
    Push(c, c.eax);  // 006CE854 push eax
    c.eax = c.esp + 0x1Cu;  // 006CE855 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006CE859 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 006CE85A mov byte ptr [esp+0x5C], 0x09
    CallAt(c, 0x0011F5D0, 0x006CE864);  // 006CE85F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006CE864 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006CE867 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006CE86B mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x006CE874);  // 006CE86F call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CE874 mov eax, [0x00921F94]
    if (c.eax != c.esi) {  // 006CE87B jz 0x006CE882
        c.ecx = c.eax + 0x4u;  // 006CE87D lea ecx, [eax+0x04]
        goto loc_006CE884;  // 006CE880 jmp 0x006CE884
    }
    c.ecx = 0u;  // 006CE882 xor ecx, ecx
loc_006CE884:
    W32(c.esp + 0x38u, c.esi);  // 006CE884 mov [esp+0x38], esi
    W32(c.esp + 0x3Cu, c.esi);  // 006CE888 mov [esp+0x3C], esi
    W32(c.esp + 0x40u, c.esi);  // 006CE88C mov [esp+0x40], esi
    c.edx = c.esp + 0x14u;  // 006CE890 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006CE894 push edx
    c.eax = c.esp + 0x3Cu;  // 006CE895 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006CE899 push eax
    Push(c, 0x922E90u);  // 006CE89A push 0x922E90
    c.edx = c.esp + 0x2Cu;  // 006CE89F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006CE8A3 push edx
    Push(c, c.ecx);  // 006CE8A4 push ecx
    c.ecx = R32(c.ecx);  // 006CE8A5 mov ecx, [ecx]
    c.eax = c.esp;  // 006CE8A7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006CE8A9 mov [esp+0x24], esp
    Push(c, 0x6C5760u);  // 006CE8AD push 0x6C5760
    Push(c, c.esi);  // 006CE8B2 push esi
    Push(c, c.esi);  // 006CE8B3 push esi
    Push(c, c.esi);  // 006CE8B4 push esi
    Push(c, c.esi);  // 006CE8B5 push esi
    W8(c.esp + 0x74u, uint8_t(0xAu));  // 006CE8B6 mov byte ptr [esp+0x74], 0x0A
    W32(c.esp + 0x3Cu, 0x1u);  // 006CE8BB mov dword ptr [esp+0x3C], 0x01
    W32(c.eax, c.ecx);  // 006CE8C3 mov [eax], ecx
    CallAt(c, 0x006D1A90, 0x006CE8CA);  // 006CE8C5 call 0x006D1A90
    c.esp = c.esp + 0x28u;  // 006CE8CA add esp, 0x28
    Push(c, 0x82DDA8u);  // 006CE8CD push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006CE8D2 lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006CE8D6 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011EB50, 0x006CE8DF);  // 006CE8DA call 0x0011EB50
    Push(c, 0x819918u);  // 006CE8DF push 0x819918
    c.ecx = c.esp + 0x14u;  // 006CE8E4 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0xBu));  // 006CE8E8 mov byte ptr [esp+0x50], 0x0B
    CallAt(c, 0x0011EB50, 0x006CE8F2);  // 006CE8ED call 0x0011EB50
    Push(c, c.esi);  // 006CE8F2 push esi
    Push(c, c.esi);  // 006CE8F3 push esi
    c.edx = c.esp + 0x1Cu;  // 006CE8F4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006CE8F8 push edx
    c.eax = c.esp + 0x1Cu;  // 006CE8F9 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006CE8FD push eax
    W8(c.esp + 0x5Cu, uint8_t(0xCu));  // 006CE8FE mov byte ptr [esp+0x5C], 0x0C
    CallAt(c, R32(0x9221D0u), 0x006CE909);  // 006CE903 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006CE909 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006CE90C lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 006CE910 mov [esp+0x18], eax
    W8(c.esp + 0x4Cu, uint8_t(0xBu));  // 006CE914 mov byte ptr [esp+0x4C], 0x0B
    CallAt(c, 0x0011D640, 0x006CE91E);  // 006CE919 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006CE91E lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006CE922 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x006CE92B);  // 006CE926 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006CE92B mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x8BCu);  // 006CE931 mov eax, [ecx+0x8BC]
    c.edx = c.esp + 0x18u;  // 006CE937 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006CE93B push edx
    Push(c, c.eax);  // 006CE93C push eax
    CallAt(c, R32(0x922888u), 0x006CE943);  // 006CE93D call [0x00922888]
    c.esp = c.esp + 0x8u;  // 006CE943 add esp, 0x08
    Push(c, 0x83ABE8u);  // 006CE946 push 0x83ABE8
    Push(c, c.ecx);  // 006CE94B push ecx
    c.ecx = R32(0x921F94u);  // 006CE94C mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x8BCu);  // 006CE952 mov edx, [ecx+0x8BC]
    c.eax = c.esp;  // 006CE958 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006CE95A mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 006CE95E mov [eax], edx
    CallAt(c, 0x0011E750, 0x006CE965);  // 006CE960 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006CE965 add esp, 0x08
    Push(c, 0x819908u);  // 006CE968 push 0x819908
    c.ecx = c.esp + 0x18u;  // 006CE96D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CE976);  // 006CE971 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006CE976 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8BCu);  // 006CE97B mov eax, [eax+0x8BC]
    Push(c, c.esi);  // 006CE981 push esi
    Push(c, c.esi);  // 006CE982 push esi
    Push(c, c.esi);  // 006CE983 push esi
    c.ecx = c.esp + 0x20u;  // 006CE984 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006CE988 push ecx
    Push(c, c.eax);  // 006CE989 push eax
    W8(c.esp + 0x60u, uint8_t(0xDu));  // 006CE98A mov byte ptr [esp+0x60], 0x0D
    CallAt(c, R32(0x9221DCu), 0x006CE995);  // 006CE98F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006CE995 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006CE998 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006CE99C mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x006CE9A5);  // 006CE9A0 call 0x0011D640
    Push(c, 0x81601Cu);  // 006CE9A5 push 0x81601C
    c.ecx = c.esp + 0x18u;  // 006CE9AA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CE9B3);  // 006CE9AE call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006CE9B3 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8BCu);  // 006CE9B9 mov eax, [edx+0x8BC]
    Push(c, c.esi);  // 006CE9BF push esi
    Push(c, c.esi);  // 006CE9C0 push esi
    Push(c, c.esi);  // 006CE9C1 push esi
    c.ecx = c.esp + 0x20u;  // 006CE9C2 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006CE9C6 push ecx
    Push(c, c.eax);  // 006CE9C7 push eax
    W8(c.esp + 0x60u, uint8_t(0xEu));  // 006CE9C8 mov byte ptr [esp+0x60], 0x0E
    CallAt(c, R32(0x9221DCu), 0x006CE9D3);  // 006CE9CD call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006CE9D3 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006CE9D6 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006CE9DA mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x006CE9E3);  // 006CE9DE call 0x0011D640
    c.edx = R32(0x921FA8u);  // 006CE9E3 mov edx, [0x00921FA8]
    Push(c, c.edx);  // 006CE9E9 push edx
    c.eax = c.esp + 0x30u;  // 006CE9EA lea eax, [esp+0x30]
    Push(c, c.eax);  // 006CE9EE push eax
    CallAt(c, R32(0x922B20u), 0x006CE9F5);  // 006CE9EF call [0x00922B20]
    c.ecx = R32(c.eax);  // 006CE9F5 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 006CE9F7 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006CE9FB mov edx, [eax+0x04]
    Push(c, 0x43A00000u);  // 006CE9FE push 0x43A00000
    c.ecx = c.esp + 0x44u;  // 006CEA03 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006CEA07 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 006CEA08 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 006CEA0C mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 006CEA0F push 0x40400000
    Push(c, 0x3F800000u);  // 006CEA14 push 0x3F800000
    W32(c.esp + 0x58u, c.eax);  // 006CEA19 mov [esp+0x58], eax
    CallAt(c, R32(0x922444u), 0x006CEA23);  // 006CEA1D call [0x00922444]
    c.esp = c.esp + 0x18u;  // 006CEA23 add esp, 0x18
    Push(c, 0x817368u);  // 006CEA26 push 0x817368
    c.ecx = c.esp + 0x18u;  // 006CEA2B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CEA34);  // 006CEA2F call 0x0011EB50
    c.eax = R32(0x921FA8u);  // 006CEA34 mov eax, [0x00921FA8]
    c.edx = c.esp + 0x14u;  // 006CEA39 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006CEA3D push edx
    Push(c, c.eax);  // 006CEA3E push eax
    W8(c.esp + 0x54u, uint8_t(0xFu));  // 006CEA3F mov byte ptr [esp+0x54], 0x0F
    CallAt(c, R32(0x9227CCu), 0x006CEA4A);  // 006CEA44 call [0x009227CC]
    c.esp = c.esp + 0x8u;  // 006CEA4A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006CEA4D lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006CEA51 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x006CEA5A);  // 006CEA55 call 0x0011D640
    Push(c, 0x3F800000u);  // 006CEA5A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006CEA64);  // 006CEA5F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006CEA64 add esp, 0x04
    Push(c, 0x8198FCu);  // 006CEA67 push 0x8198FC
    c.ecx = c.esp + 0x18u;  // 006CEA6C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CEA75);  // 006CEA70 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006CEA75 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x8BCu);  // 006CEA7B mov eax, [ecx+0x8BC]
    Push(c, c.esi);  // 006CEA81 push esi
    Push(c, c.esi);  // 006CEA82 push esi
    Push(c, c.esi);  // 006CEA83 push esi
    c.edx = c.esp + 0x20u;  // 006CEA84 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006CEA88 push edx
    Push(c, c.eax);  // 006CEA89 push eax
    W8(c.esp + 0x60u, uint8_t(0x10u));  // 006CEA8A mov byte ptr [esp+0x60], 0x10
    CallAt(c, R32(0x9221DCu), 0x006CEA95);  // 006CEA8F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006CEA95 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006CEA98 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006CEA9C mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x006CEAA5);  // 006CEAA0 call 0x0011D640
    Push(c, 0x3F800000u);  // 006CEAA5 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006CEAAF);  // 006CEAAA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006CEAAF add esp, 0x04
    Push(c, 0x818600u);  // 006CEAB2 push 0x818600
    c.ecx = c.esp + 0x18u;  // 006CEAB7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CEAC0);  // 006CEABB call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006CEAC0 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8BCu);  // 006CEAC5 mov eax, [eax+0x8BC]
    Push(c, c.esi);  // 006CEACB push esi
    Push(c, c.esi);  // 006CEACC push esi
    Push(c, c.esi);  // 006CEACD push esi
    c.ecx = c.esp + 0x20u;  // 006CEACE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006CEAD2 push ecx
    Push(c, c.eax);  // 006CEAD3 push eax
    W8(c.esp + 0x60u, uint8_t(0x11u));  // 006CEAD4 mov byte ptr [esp+0x60], 0x11
    CallAt(c, R32(0x9221DCu), 0x006CEADF);  // 006CEAD9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006CEADF add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006CEAE2 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006CEAE6 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x006CEAEF);  // 006CEAEA call 0x0011D640
    Push(c, 0x816FE8u);  // 006CEAEF push 0x816FE8
    c.ecx = c.esp + 0x18u;  // 006CEAF4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CEAFD);  // 006CEAF8 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006CEAFD mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8BCu);  // 006CEB03 mov eax, [edx+0x8BC]
    Push(c, c.esi);  // 006CEB09 push esi
    Push(c, c.esi);  // 006CEB0A push esi
    Push(c, c.esi);  // 006CEB0B push esi
    c.ecx = c.esp + 0x20u;  // 006CEB0C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006CEB10 push ecx
    Push(c, c.eax);  // 006CEB11 push eax
    W8(c.esp + 0x60u, uint8_t(0x12u));  // 006CEB12 mov byte ptr [esp+0x60], 0x12
    CallAt(c, R32(0x9221DCu), 0x006CEB1D);  // 006CEB17 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006CEB1D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006CEB20 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006CEB24 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x006CEB2D);  // 006CEB28 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CEB2D mov eax, [0x00921F94]
    if (c.eax != c.esi) {  // 006CEB34 jz 0x006CEB3B
        c.edi = c.eax + 0x4u;  // 006CEB36 lea edi, [eax+0x04]
        goto loc_006CEB3D;  // 006CEB39 jmp 0x006CEB3D
    }
    c.edi = 0u;  // 006CEB3B xor edi, edi
loc_006CEB3D:
    c.edx = c.esp + 0x1Cu;  // 006CEB3D lea edx, [esp+0x1C]
    Push(c, 0x81694Cu);  // 006CEB41 push 0x81694C
    Push(c, c.edx);  // 006CEB46 push edx
    CallAt(c, 0x0011D890, 0x006CEB4C);  // 006CEB47 call 0x0011D890
    c.eax = R32(c.eax);  // 006CEB4C mov eax, [eax]
    c.ecx = R32(c.edi);  // 006CEB4E mov ecx, [edi]
    Push(c, c.eax);  // 006CEB50 push eax
    Push(c, c.ecx);  // 006CEB51 push ecx
    CallAt(c, R32(0x9221A4u), 0x006CEB58);  // 006CEB52 call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006CEB58 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006CEB5D add esp, 0x10
    if (c.eax != c.esi) {  // 006CEB62 jz 0x006CEB69
        c.ecx = c.eax + 0x4u;  // 006CEB64 lea ecx, [eax+0x04]
        goto loc_006CEB6B;  // 006CEB67 jmp 0x006CEB6B
    }
    c.ecx = 0u;  // 006CEB69 xor ecx, ecx
loc_006CEB6B:
    Push(c, c.ecx);  // 006CEB6B push ecx
    c.ecx = R32(c.ecx);  // 006CEB6C mov ecx, [ecx]
    c.eax = c.esp;  // 006CEB6E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006CEB70 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006CEB74 mov [eax], ecx
    CallAt(c, 0x006CE190, 0x006CEB7B);  // 006CEB76 call 0x006CE190
    c.eax = R32(c.esp + 0x24u);  // 006CEB7B mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006CEB7F add esp, 0x04
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x4Cu, c.ebp);  // 006CEB84 mov [esp+0x4C], ebp
    if (ua != ub) {  // 006CEB88 jz 0x006CEB93
        Push(c, c.eax);  // 006CEB8A push eax
        CallAt(c, 0x002F5E10, 0x006CEB90);  // 006CEB8B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006CEB90 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 006CEB93 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 006CEB97 pop edi
    c.esi = Pop(c);  // 006CEB98 pop esi
    c.ebp = Pop(c);  // 006CEB99 pop ebp
    W32(c.fs_base, c.ecx);  // 006CEB9A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006CEBA1 pop ebx
    c.esp = c.esp + 0x40u;  // 006CEBA2 add esp, 0x40
    return Ret(c);  // 006CEBA5 ret
}

// BroLvl_omaha_beach_HandleSkipto_RunOn_6CEDD0 (006CEDD0): the texts skipto, lci, beach, draw, barricade, bunkers, warehouse, depot, end; calls ScrValue_GetString22D8, ScriptString_Equals, ScriptString_Release, Scr_AddThreadImport, ScrThread_StartFunctor168; the script interface's 0x922928, 0x92216C; an SEH frame
void BroLvl_omaha_beach_HandleSkipto_RunOn_6CEDD0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006CEDD0 push 0xFFFFFFFF
    Push(c, 0x35F2A0u);  // 006CEDD2 push 0x35F2A0
    c.eax = R32(c.fs_base);  // 006CEDD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006CEDDD push eax
    W32(c.fs_base, c.esp);  // 006CEDDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006CEDE5 sub esp, 0x0C
    Push(c, c.ebx);  // 006CEDE8 push ebx
    Push(c, c.esi);  // 006CEDE9 push esi
    c.eax = c.esp + 0xCu;  // 006CEDEA lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 006CEDEE push 0x7F4CCC
    Push(c, c.eax);  // 006CEDF3 push eax
    CallAt(c, 0x0011A6B0, 0x006CEDF9);  // 006CEDF4 call 0x0011A6B0
    Push(c, 0x817600u);  // 006CEDF9 push 0x817600
    Push(c, c.eax);  // 006CEDFE push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006CEDFF mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D7C0, 0x006CEE0C);  // 006CEE07 call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 006CEE0C or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006CEE0F add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006CEE12 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006CEE16 mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 006CEE18 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006CEE21);  // 006CEE1C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006CEEBE;  // 006CEE23 jz 0x006CEEBE
    c.ecx = R32(0x921F94u);  // 006CEE29 mov ecx, [0x00921F94]
    c.ebx = 0x1u;  // 006CEE2F mov ebx, 0x01
    W32(c.ecx + 0x844u, c.ebx);  // 006CEE34 mov [ecx+0x844], ebx
    c.edx = R32(0x921F94u);  // 006CEE3A mov edx, [0x00921F94]
    W8(c.edx + 0xA90u, uint8_t((c.ebx & 0xFF)));  // 006CEE40 mov byte ptr [edx+0xA90], bl
    c.eax = R32(0x921F94u);  // 006CEE46 mov eax, [0x00921F94]
    c.esi = R32(c.eax + 0x4u);  // 006CEE4B mov esi, [eax+0x04]
    Push(c, 0xCu);  // 006CEE4E push 0x0C
    CallAt(c, R32(0x922928u), 0x006CEE56);  // 006CEE50 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CEE56 add esp, 0x04
    if (c.eax != 0) {  // 006CEE5B jz 0x006CEE6F
        W32(c.eax, 0x7F5BA0u);  // 006CEE5D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x694410u);  // 006CEE63 mov dword ptr [eax+0x04], 0x694410
        W32(c.eax + 0x8u, c.esi);  // 006CEE6A mov [eax+0x08], esi
        goto loc_006CEE71;  // 006CEE6D jmp 0x006CEE71
    }
    c.eax = 0u;  // 006CEE6F xor eax, eax
loc_006CEE71:
    Push(c, 0x0u);  // 006CEE71 push 0x00
    Push(c, c.eax);  // 006CEE73 push eax
    Push(c, c.esi);  // 006CEE74 push esi
    Push(c, 0x0u);  // 006CEE75 push 0x00
    Push(c, 0x0u);  // 006CEE77 push 0x00
    Push(c, 0x0u);  // 006CEE79 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CEE81);  // 006CEE7B call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CEE81 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CEE86 add esp, 0x18
    if (c.eax != 0) {  // 006CEE8B jz 0x006CEE92
        c.eax = c.eax + 0x4u;  // 006CEE8D add eax, 0x04
        goto loc_006CEE94;  // 006CEE90 jmp 0x006CEE94
    }
    c.eax = 0u;  // 006CEE92 xor eax, eax
loc_006CEE94:
    c.esi = R32(c.eax);  // 006CEE94 mov esi, [eax]
    Push(c, 0xCu);  // 006CEE96 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CEE9E);  // 006CEE98 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CEE9E add esp, 0x04
    if (c.eax == 0) goto loc_006CEFD6;  // 006CEEA3 jz 0x006CEFD6
    W32(c.eax, 0x7F5BA0u);  // 006CEEA9 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x694BC0u);  // 006CEEAF mov dword ptr [eax+0x04], 0x694BC0
    W32(c.eax + 0x8u, c.esi);  // 006CEEB6 mov [eax+0x08], esi
    goto loc_006CEFD8;  // 006CEEB9 jmp 0x006CEFD8
loc_006CEEBE:
    c.ecx = c.esp + 0xCu;  // 006CEEBE lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 006CEEC2 push 0x7F4CCC
    Push(c, c.ecx);  // 006CEEC7 push ecx
    CallAt(c, 0x0011A6B0, 0x006CEECD);  // 006CEEC8 call 0x0011A6B0
    Push(c, 0x818CA4u);  // 006CEECD push 0x818CA4
    c.ebx = 0x1u;  // 006CEED2 mov ebx, 0x01
    Push(c, c.eax);  // 006CEED7 push eax
    W32(c.esp + 0x2Cu, c.ebx);  // 006CEED8 mov [esp+0x2C], ebx
    CallAt(c, 0x0011D7C0, 0x006CEEE1);  // 006CEEDC call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006CEEE1 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006CEEE4 lea ecx, [esp+0x0C]
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 006CEEE8 mov byte ptr [esp+0x0B], al
    W32(c.esp + 0x1Cu, c.esi);  // 006CEEEC mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006CEEF5);  // 006CEEF0 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 006CEEF5 mov al, byte ptr [esp+0x0B]
    if ((c.eax & 0xFF) == 0) goto loc_006CEFFC;  // 006CEEFB jz 0x006CEFFC
    c.edx = R32(0x921F94u);  // 006CEF01 mov edx, [0x00921F94]
    W32(c.edx + 0x844u, 0x2u);  // 006CEF07 mov dword ptr [edx+0x844], 0x02
    c.eax = R32(0x921F94u);  // 006CEF11 mov eax, [0x00921F94]
    W8(c.eax + 0xA90u, uint8_t((c.ebx & 0xFF)));  // 006CEF16 mov byte ptr [eax+0xA90], bl
    c.ecx = R32(0x921F94u);  // 006CEF1C mov ecx, [0x00921F94]
    c.esi = R32(c.ecx + 0x4u);  // 006CEF22 mov esi, [ecx+0x04]
    Push(c, 0xCu);  // 006CEF25 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CEF2D);  // 006CEF27 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CEF2D add esp, 0x04
    if (c.eax != 0) {  // 006CEF32 jz 0x006CEF46
        W32(c.eax, 0x7F5BA0u);  // 006CEF34 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x693EE0u);  // 006CEF3A mov dword ptr [eax+0x04], 0x693EE0
        W32(c.eax + 0x8u, c.esi);  // 006CEF41 mov [eax+0x08], esi
        goto loc_006CEF48;  // 006CEF44 jmp 0x006CEF48
    }
    c.eax = 0u;  // 006CEF46 xor eax, eax
loc_006CEF48:
    Push(c, 0x0u);  // 006CEF48 push 0x00
    Push(c, c.eax);  // 006CEF4A push eax
    Push(c, c.esi);  // 006CEF4B push esi
    Push(c, 0x0u);  // 006CEF4C push 0x00
    Push(c, 0x0u);  // 006CEF4E push 0x00
    Push(c, 0x0u);  // 006CEF50 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CEF58);  // 006CEF52 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CEF58 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CEF5D add esp, 0x18
    if (c.eax != 0) {  // 006CEF62 jz 0x006CEF69
        c.eax = c.eax + 0x4u;  // 006CEF64 add eax, 0x04
        goto loc_006CEF6B;  // 006CEF67 jmp 0x006CEF6B
    }
    c.eax = 0u;  // 006CEF69 xor eax, eax
loc_006CEF6B:
    c.esi = R32(c.eax);  // 006CEF6B mov esi, [eax]
    Push(c, 0xCu);  // 006CEF6D push 0x0C
    CallAt(c, R32(0x922928u), 0x006CEF75);  // 006CEF6F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CEF75 add esp, 0x04
    if (c.eax != 0) {  // 006CEF7A jz 0x006CEF8E
        W32(c.eax, 0x7F5BA0u);  // 006CEF7C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x694410u);  // 006CEF82 mov dword ptr [eax+0x04], 0x694410
        W32(c.eax + 0x8u, c.esi);  // 006CEF89 mov [eax+0x08], esi
        goto loc_006CEF90;  // 006CEF8C jmp 0x006CEF90
    }
    c.eax = 0u;  // 006CEF8E xor eax, eax
loc_006CEF90:
    Push(c, 0x0u);  // 006CEF90 push 0x00
    Push(c, c.eax);  // 006CEF92 push eax
    Push(c, c.esi);  // 006CEF93 push esi
    Push(c, 0x0u);  // 006CEF94 push 0x00
    Push(c, 0x0u);  // 006CEF96 push 0x00
    Push(c, 0x0u);  // 006CEF98 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CEFA0);  // 006CEF9A call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CEFA0 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CEFA5 add esp, 0x18
    if (c.eax != 0) {  // 006CEFAA jz 0x006CEFB1
        c.eax = c.eax + 0x4u;  // 006CEFAC add eax, 0x04
        goto loc_006CEFB3;  // 006CEFAF jmp 0x006CEFB3
    }
    c.eax = 0u;  // 006CEFB1 xor eax, eax
loc_006CEFB3:
    c.esi = R32(c.eax);  // 006CEFB3 mov esi, [eax]
    Push(c, 0xCu);  // 006CEFB5 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CEFBD);  // 006CEFB7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CEFBD add esp, 0x04
    if (c.eax == 0) goto loc_006CEFD6;  // 006CEFC2 jz 0x006CEFD6
    W32(c.eax, 0x7F5BA0u);  // 006CEFC4 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x6CDC60u);  // 006CEFCA mov dword ptr [eax+0x04], 0x6CDC60
    W32(c.eax + 0x8u, c.esi);  // 006CEFD1 mov [eax+0x08], esi
    goto loc_006CEFD8;  // 006CEFD4 jmp 0x006CEFD8
loc_006CEFD6:
    c.eax = 0u;  // 006CEFD6 xor eax, eax
loc_006CEFD8:
    Push(c, 0x0u);  // 006CEFD8 push 0x00
    Push(c, c.eax);  // 006CEFDA push eax
    Push(c, c.esi);  // 006CEFDB push esi
    Push(c, 0x0u);  // 006CEFDC push 0x00
    Push(c, 0x0u);  // 006CEFDE push 0x00
    Push(c, 0x0u);  // 006CEFE0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CEFE8);  // 006CEFE2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006CEFE8 add esp, 0x18
    c.ecx = R32(c.esp + 0x14u);  // 006CEFEB mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 006CEFEF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006CEFF6 pop esi
    c.ebx = Pop(c);  // 006CEFF7 pop ebx
    c.esp = c.esp + 0x18u;  // 006CEFF8 add esp, 0x18
    return Ret(c);  // 006CEFFB ret
loc_006CEFFC:
    c.edx = c.esp + 0xCu;  // 006CEFFC lea edx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 006CF000 push 0x7F4CCC
    Push(c, c.edx);  // 006CF005 push edx
    CallAt(c, 0x0011A6B0, 0x006CF00B);  // 006CF006 call 0x0011A6B0
    Push(c, 0x818498u);  // 006CF00B push 0x818498
    Push(c, c.eax);  // 006CF010 push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 006CF011 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D7C0, 0x006CF01E);  // 006CF019 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006CF01E add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006CF021 lea ecx, [esp+0x0C]
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 006CF025 mov byte ptr [esp+0x0B], al
    W32(c.esp + 0x1Cu, c.esi);  // 006CF029 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006CF032);  // 006CF02D call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 006CF032 mov al, byte ptr [esp+0x0B]
    if ((c.eax & 0xFF) != 0) {  // 006CF038 jz 0x006CF0AC
        c.eax = R32(0x921F94u);  // 006CF03A mov eax, [0x00921F94]
        W32(c.eax + 0x844u, 0x3u);  // 006CF03F mov dword ptr [eax+0x844], 0x03
        c.ecx = R32(0x921F94u);  // 006CF049 mov ecx, [0x00921F94]
        Push(c, c.ecx);  // 006CF04F push ecx
        c.eax = c.esp;  // 006CF050 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 006CF052 mov [esp+0x10], esp
        Push(c, 0x694410u);  // 006CF056 push 0x694410
        Push(c, 0x0u);  // 006CF05B push 0x00
        W8(c.ecx + 0xA90u, uint8_t((c.ebx & 0xFF)));  // 006CF05D mov byte ptr [ecx+0xA90], bl
        c.edx = R32(0x921F94u);  // 006CF063 mov edx, [0x00921F94]
        c.ecx = R32(c.edx + 0x4u);  // 006CF069 mov ecx, [edx+0x04]
        Push(c, 0x0u);  // 006CF06C push 0x00
        Push(c, 0x0u);  // 006CF06E push 0x00
        Push(c, 0x0u);  // 006CF070 push 0x00
        W32(c.eax, c.ecx);  // 006CF072 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x006CF079);  // 006CF074 call 0x0011A910
        c.eax = R32(0x921F94u);  // 006CF079 mov eax, [0x00921F94]
        c.esp = c.esp + 0x18u;  // 006CF07E add esp, 0x18
        if (c.eax != 0) {  // 006CF083 jz 0x006CF099
            Push(c, c.ecx);  // 006CF085 push ecx
            W32(c.esp + 0x10u, c.esp);  // 006CF086 mov [esp+0x10], esp
            c.ecx = c.esp;  // 006CF08A mov ecx, esp
            c.eax = c.eax + 0x4u;  // 006CF08C add eax, 0x04
            Push(c, 0x6B4F80u);  // 006CF08F push 0x6B4F80
            goto loc_006CF4DE;  // 006CF094 jmp 0x006CF4DE
        }
        Push(c, c.ecx);  // 006CF099 push ecx
        W32(c.esp + 0x10u, c.esp);  // 006CF09A mov [esp+0x10], esp
        c.ecx = c.esp;  // 006CF09E mov ecx, esp
        c.eax = 0u;  // 006CF0A0 xor eax, eax
        Push(c, 0x6B4F80u);  // 006CF0A2 push 0x6B4F80
        goto loc_006CF4DE;  // 006CF0A7 jmp 0x006CF4DE
    }
    c.eax = c.esp + 0xCu;  // 006CF0AC lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 006CF0B0 push 0x7F4CCC
    Push(c, c.eax);  // 006CF0B5 push eax
    CallAt(c, 0x0011A6B0, 0x006CF0BB);  // 006CF0B6 call 0x0011A6B0
    Push(c, 0x816C58u);  // 006CF0BB push 0x816C58
    Push(c, c.eax);  // 006CF0C0 push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 006CF0C1 mov dword ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D7C0, 0x006CF0CE);  // 006CF0C9 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006CF0CE add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006CF0D1 lea ecx, [esp+0x0C]
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 006CF0D5 mov byte ptr [esp+0x0B], al
    W32(c.esp + 0x1Cu, c.esi);  // 006CF0D9 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006CF0E2);  // 006CF0DD call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 006CF0E2 mov al, byte ptr [esp+0x0B]
    if ((c.eax & 0xFF) == 0) goto loc_006CF191;  // 006CF0E8 jz 0x006CF191
    c.ecx = R32(0x921F94u);  // 006CF0EE mov ecx, [0x00921F94]
    Push(c, c.ecx);  // 006CF0F4 push ecx
    c.eax = c.esp;  // 006CF0F5 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006CF0F7 mov [esp+0x10], esp
    W32(c.ecx + 0x844u, 0x4u);  // 006CF0FB mov dword ptr [ecx+0x844], 0x04
    c.edx = R32(0x921F94u);  // 006CF105 mov edx, [0x00921F94]
    Push(c, 0x693EE0u);  // 006CF10B push 0x693EE0
    Push(c, 0x0u);  // 006CF110 push 0x00
    W8(c.edx + 0xA90u, uint8_t((c.ebx & 0xFF)));  // 006CF112 mov byte ptr [edx+0xA90], bl
    c.ecx = R32(0x921F94u);  // 006CF118 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x4u);  // 006CF11E mov edx, [ecx+0x04]
    Push(c, 0x0u);  // 006CF121 push 0x00
    Push(c, 0x0u);  // 006CF123 push 0x00
    Push(c, 0x0u);  // 006CF125 push 0x00
    W32(c.eax, c.edx);  // 006CF127 mov [eax], edx
    CallAt(c, 0x0011A910, 0x006CF12E);  // 006CF129 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006CF12E mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CF133 add esp, 0x18
    if (c.eax != 0) {  // 006CF138 jz 0x006CF13F
        c.ecx = c.eax + 0x4u;  // 006CF13A lea ecx, [eax+0x04]
        goto loc_006CF141;  // 006CF13D jmp 0x006CF141
    }
    c.ecx = 0u;  // 006CF13F xor ecx, ecx
loc_006CF141:
    Push(c, c.ecx);  // 006CF141 push ecx
    c.ecx = R32(c.ecx);  // 006CF142 mov ecx, [ecx]
    c.eax = c.esp;  // 006CF144 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006CF146 mov [esp+0x10], esp
    Push(c, 0x694410u);  // 006CF14A push 0x694410
    Push(c, 0x0u);  // 006CF14F push 0x00
    Push(c, 0x0u);  // 006CF151 push 0x00
    Push(c, 0x0u);  // 006CF153 push 0x00
    Push(c, 0x0u);  // 006CF155 push 0x00
    W32(c.eax, c.ecx);  // 006CF157 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006CF15E);  // 006CF159 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006CF15E mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CF163 add esp, 0x18
    if (c.eax != 0) {  // 006CF168 jz 0x006CF17E
        Push(c, c.ecx);  // 006CF16A push ecx
        W32(c.esp + 0x10u, c.esp);  // 006CF16B mov [esp+0x10], esp
        c.ecx = c.esp;  // 006CF16F mov ecx, esp
        c.eax = c.eax + 0x4u;  // 006CF171 add eax, 0x04
        Push(c, 0x6C4F60u);  // 006CF174 push 0x6C4F60
        goto loc_006CF4DE;  // 006CF179 jmp 0x006CF4DE
    }
    Push(c, c.ecx);  // 006CF17E push ecx
    W32(c.esp + 0x10u, c.esp);  // 006CF17F mov [esp+0x10], esp
    c.ecx = c.esp;  // 006CF183 mov ecx, esp
    c.eax = 0u;  // 006CF185 xor eax, eax
    Push(c, 0x6C4F60u);  // 006CF187 push 0x6C4F60
    goto loc_006CF4DE;  // 006CF18C jmp 0x006CF4DE
loc_006CF191:
    c.eax = c.esp + 0xCu;  // 006CF191 lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 006CF195 push 0x7F4CCC
    Push(c, c.eax);  // 006CF19A push eax
    CallAt(c, 0x0011A6B0, 0x006CF1A0);  // 006CF19B call 0x0011A6B0
    Push(c, 0x819970u);  // 006CF1A0 push 0x819970
    Push(c, c.eax);  // 006CF1A5 push eax
    W32(c.esp + 0x2Cu, 0x4u);  // 006CF1A6 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D7C0, 0x006CF1B3);  // 006CF1AE call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006CF1B3 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006CF1B6 lea ecx, [esp+0x0C]
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 006CF1BA mov byte ptr [esp+0x0B], al
    W32(c.esp + 0x1Cu, c.esi);  // 006CF1BE mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006CF1C7);  // 006CF1C2 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 006CF1C7 mov al, byte ptr [esp+0x0B]
    if ((c.eax & 0xFF) == 0) goto loc_006CF276;  // 006CF1CD jz 0x006CF276
    c.ecx = R32(0x921F94u);  // 006CF1D3 mov ecx, [0x00921F94]
    Push(c, c.ecx);  // 006CF1D9 push ecx
    c.eax = c.esp;  // 006CF1DA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006CF1DC mov [esp+0x10], esp
    W32(c.ecx + 0x844u, 0x5u);  // 006CF1E0 mov dword ptr [ecx+0x844], 0x05
    c.edx = R32(0x921F94u);  // 006CF1EA mov edx, [0x00921F94]
    Push(c, 0x693EE0u);  // 006CF1F0 push 0x693EE0
    Push(c, 0x0u);  // 006CF1F5 push 0x00
    W8(c.edx + 0xA90u, uint8_t((c.ebx & 0xFF)));  // 006CF1F7 mov byte ptr [edx+0xA90], bl
    c.ecx = R32(0x921F94u);  // 006CF1FD mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x4u);  // 006CF203 mov edx, [ecx+0x04]
    Push(c, 0x0u);  // 006CF206 push 0x00
    Push(c, 0x0u);  // 006CF208 push 0x00
    Push(c, 0x0u);  // 006CF20A push 0x00
    W32(c.eax, c.edx);  // 006CF20C mov [eax], edx
    CallAt(c, 0x0011A910, 0x006CF213);  // 006CF20E call 0x0011A910
    c.eax = R32(0x921F94u);  // 006CF213 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CF218 add esp, 0x18
    if (c.eax != 0) {  // 006CF21D jz 0x006CF224
        c.ecx = c.eax + 0x4u;  // 006CF21F lea ecx, [eax+0x04]
        goto loc_006CF226;  // 006CF222 jmp 0x006CF226
    }
    c.ecx = 0u;  // 006CF224 xor ecx, ecx
loc_006CF226:
    Push(c, c.ecx);  // 006CF226 push ecx
    c.ecx = R32(c.ecx);  // 006CF227 mov ecx, [ecx]
    c.eax = c.esp;  // 006CF229 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006CF22B mov [esp+0x10], esp
    Push(c, 0x694410u);  // 006CF22F push 0x694410
    Push(c, 0x0u);  // 006CF234 push 0x00
    Push(c, 0x0u);  // 006CF236 push 0x00
    Push(c, 0x0u);  // 006CF238 push 0x00
    Push(c, 0x0u);  // 006CF23A push 0x00
    W32(c.eax, c.ecx);  // 006CF23C mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006CF243);  // 006CF23E call 0x0011A910
    c.eax = R32(0x921F94u);  // 006CF243 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CF248 add esp, 0x18
    if (c.eax != 0) {  // 006CF24D jz 0x006CF263
        Push(c, c.ecx);  // 006CF24F push ecx
        W32(c.esp + 0x10u, c.esp);  // 006CF250 mov [esp+0x10], esp
        c.ecx = c.esp;  // 006CF254 mov ecx, esp
        c.eax = c.eax + 0x4u;  // 006CF256 add eax, 0x04
        Push(c, 0x6B5140u);  // 006CF259 push 0x6B5140
        goto loc_006CF4DE;  // 006CF25E jmp 0x006CF4DE
    }
    Push(c, c.ecx);  // 006CF263 push ecx
    W32(c.esp + 0x10u, c.esp);  // 006CF264 mov [esp+0x10], esp
    c.ecx = c.esp;  // 006CF268 mov ecx, esp
    c.eax = 0u;  // 006CF26A xor eax, eax
    Push(c, 0x6B5140u);  // 006CF26C push 0x6B5140
    goto loc_006CF4DE;  // 006CF271 jmp 0x006CF4DE
loc_006CF276:
    c.eax = c.esp + 0xCu;  // 006CF276 lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 006CF27A push 0x7F4CCC
    Push(c, c.eax);  // 006CF27F push eax
    CallAt(c, 0x0011A6B0, 0x006CF285);  // 006CF280 call 0x0011A6B0
    Push(c, 0x8184C8u);  // 006CF285 push 0x8184C8
    Push(c, c.eax);  // 006CF28A push eax
    W32(c.esp + 0x2Cu, 0x5u);  // 006CF28B mov dword ptr [esp+0x2C], 0x05
    CallAt(c, 0x0011D7C0, 0x006CF298);  // 006CF293 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006CF298 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006CF29B lea ecx, [esp+0x0C]
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 006CF29F mov byte ptr [esp+0x0B], al
    W32(c.esp + 0x1Cu, c.esi);  // 006CF2A3 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006CF2AC);  // 006CF2A7 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 006CF2AC mov al, byte ptr [esp+0x0B]
    if ((c.eax & 0xFF) == 0) goto loc_006CF35C;  // 006CF2B2 jz 0x006CF35C
    c.ecx = R32(0x921F94u);  // 006CF2B8 mov ecx, [0x00921F94]
    Push(c, c.ecx);  // 006CF2BE push ecx
    c.eax = c.esp;  // 006CF2BF mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006CF2C1 mov [esp+0x10], esp
    Push(c, 0x693EE0u);  // 006CF2C5 push 0x693EE0
    Push(c, 0x0u);  // 006CF2CA push 0x00
    W8(c.ecx + 0xA90u, uint8_t((c.ebx & 0xFF)));  // 006CF2CC mov byte ptr [ecx+0xA90], bl
    c.edx = R32(0x921F94u);  // 006CF2D2 mov edx, [0x00921F94]
    c.ecx = R32(c.edx + 0x4u);  // 006CF2D8 mov ecx, [edx+0x04]
    Push(c, 0x0u);  // 006CF2DB push 0x00
    Push(c, 0x0u);  // 006CF2DD push 0x00
    Push(c, 0x0u);  // 006CF2DF push 0x00
    W32(c.eax, c.ecx);  // 006CF2E1 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006CF2E8);  // 006CF2E3 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006CF2E8 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CF2ED add esp, 0x18
    if (c.eax != 0) {  // 006CF2F2 jz 0x006CF2F9
        c.ecx = c.eax + 0x4u;  // 006CF2F4 lea ecx, [eax+0x04]
        goto loc_006CF2FB;  // 006CF2F7 jmp 0x006CF2FB
    }
    c.ecx = 0u;  // 006CF2F9 xor ecx, ecx
loc_006CF2FB:
    c.edx = R32(c.ecx);  // 006CF2FB mov edx, [ecx]
    Push(c, c.ecx);  // 006CF2FD push ecx
    c.eax = c.esp;  // 006CF2FE mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006CF300 mov [esp+0x10], esp
    Push(c, 0x694410u);  // 006CF304 push 0x694410
    Push(c, 0x0u);  // 006CF309 push 0x00
    Push(c, 0x0u);  // 006CF30B push 0x00
    Push(c, 0x0u);  // 006CF30D push 0x00
    Push(c, 0x0u);  // 006CF30F push 0x00
    W32(c.eax, c.edx);  // 006CF311 mov [eax], edx
    CallAt(c, 0x0011A910, 0x006CF318);  // 006CF313 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006CF318 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CF31D add esp, 0x18
    if (c.eax != 0) {  // 006CF322 jz 0x006CF329
        c.eax = c.eax + 0x4u;  // 006CF324 add eax, 0x04
        goto loc_006CF32B;  // 006CF327 jmp 0x006CF32B
    }
    c.eax = 0u;  // 006CF329 xor eax, eax
loc_006CF32B:
    c.eax = R32(c.eax);  // 006CF32B mov eax, [eax]
    Push(c, c.ecx);  // 006CF32D push ecx
    c.ecx = c.esp;  // 006CF32E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006CF330 mov [esp+0x10], esp
    Push(c, 0x6B5440u);  // 006CF334 push 0x6B5440
    Push(c, 0x0u);  // 006CF339 push 0x00
    Push(c, 0x0u);  // 006CF33B push 0x00
    Push(c, 0x0u);  // 006CF33D push 0x00
    Push(c, 0x0u);  // 006CF33F push 0x00
    W32(c.ecx, c.eax);  // 006CF341 mov [ecx], eax
    CallAt(c, 0x0011B4D0, 0x006CF348);  // 006CF343 call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 006CF348 add esp, 0x18
    c.ecx = R32(c.esp + 0x14u);  // 006CF34B mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 006CF34F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006CF356 pop esi
    c.ebx = Pop(c);  // 006CF357 pop ebx
    c.esp = c.esp + 0x18u;  // 006CF358 add esp, 0x18
    return Ret(c);  // 006CF35B ret
loc_006CF35C:
    c.ecx = c.esp + 0xCu;  // 006CF35C lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 006CF360 push 0x7F4CCC
    Push(c, c.ecx);  // 006CF365 push ecx
    CallAt(c, 0x0011A6B0, 0x006CF36B);  // 006CF366 call 0x0011A6B0
    Push(c, 0x819218u);  // 006CF36B push 0x819218
    Push(c, c.eax);  // 006CF370 push eax
    W32(c.esp + 0x2Cu, 0x6u);  // 006CF371 mov dword ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011D7C0, 0x006CF37E);  // 006CF379 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006CF37E add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006CF381 lea ecx, [esp+0x0C]
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 006CF385 mov byte ptr [esp+0x0B], al
    W32(c.esp + 0x1Cu, c.esi);  // 006CF389 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006CF392);  // 006CF38D call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 006CF392 mov al, byte ptr [esp+0x0B]
    if ((c.eax & 0xFF) == 0) goto loc_006CF451;  // 006CF398 jz 0x006CF451
    c.edx = R32(0x921F94u);  // 006CF39E mov edx, [0x00921F94]
    Push(c, c.ecx);  // 006CF3A4 push ecx
    W32(c.edx + 0x844u, 0x6u);  // 006CF3A5 mov dword ptr [edx+0x844], 0x06
    c.eax = R32(0x921F94u);  // 006CF3AF mov eax, [0x00921F94]
    W8(c.eax + 0xA90u, uint8_t((c.ebx & 0xFF)));  // 006CF3B4 mov byte ptr [eax+0xA90], bl
    c.ecx = R32(0x921F94u);  // 006CF3BA mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x4u);  // 006CF3C0 mov edx, [ecx+0x04]
    c.eax = c.esp;  // 006CF3C3 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006CF3C5 mov [esp+0x10], esp
    Push(c, 0x693EE0u);  // 006CF3C9 push 0x693EE0
    Push(c, 0x0u);  // 006CF3CE push 0x00
    Push(c, 0x0u);  // 006CF3D0 push 0x00
    Push(c, 0x0u);  // 006CF3D2 push 0x00
    Push(c, 0x0u);  // 006CF3D4 push 0x00
    W32(c.eax, c.edx);  // 006CF3D6 mov [eax], edx
    CallAt(c, 0x0011A910, 0x006CF3DD);  // 006CF3D8 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006CF3DD mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CF3E2 add esp, 0x18
    if (c.eax != 0) {  // 006CF3E7 jz 0x006CF3EE
        c.ecx = c.eax + 0x4u;  // 006CF3E9 lea ecx, [eax+0x04]
        goto loc_006CF3F0;  // 006CF3EC jmp 0x006CF3F0
    }
    c.ecx = 0u;  // 006CF3EE xor ecx, ecx
loc_006CF3F0:
    Push(c, c.ecx);  // 006CF3F0 push ecx
    c.ecx = R32(c.ecx);  // 006CF3F1 mov ecx, [ecx]
    c.eax = c.esp;  // 006CF3F3 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006CF3F5 mov [esp+0x10], esp
    Push(c, 0x694410u);  // 006CF3F9 push 0x694410
    Push(c, 0x0u);  // 006CF3FE push 0x00
    Push(c, 0x0u);  // 006CF400 push 0x00
    Push(c, 0x0u);  // 006CF402 push 0x00
    Push(c, 0x0u);  // 006CF404 push 0x00
    W32(c.eax, c.ecx);  // 006CF406 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006CF40D);  // 006CF408 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006CF40D mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CF412 add esp, 0x18
    if (c.eax != 0) {  // 006CF417 jz 0x006CF41E
        c.eax = c.eax + 0x4u;  // 006CF419 add eax, 0x04
        goto loc_006CF420;  // 006CF41C jmp 0x006CF420
    }
    c.eax = 0u;  // 006CF41E xor eax, eax
loc_006CF420:
    c.edx = R32(c.eax);  // 006CF420 mov edx, [eax]
    Push(c, c.ecx);  // 006CF422 push ecx
    c.ecx = c.esp;  // 006CF423 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006CF425 mov [esp+0x10], esp
    Push(c, 0x6B5660u);  // 006CF429 push 0x6B5660
    Push(c, 0x0u);  // 006CF42E push 0x00
    Push(c, 0x0u);  // 006CF430 push 0x00
    Push(c, 0x0u);  // 006CF432 push 0x00
    Push(c, 0x0u);  // 006CF434 push 0x00
    W32(c.ecx, c.edx);  // 006CF436 mov [ecx], edx
    CallAt(c, 0x0011B4D0, 0x006CF43D);  // 006CF438 call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 006CF43D add esp, 0x18
    c.ecx = R32(c.esp + 0x14u);  // 006CF440 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 006CF444 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006CF44B pop esi
    c.ebx = Pop(c);  // 006CF44C pop ebx
    c.esp = c.esp + 0x18u;  // 006CF44D add esp, 0x18
    return Ret(c);  // 006CF450 ret
loc_006CF451:
    c.eax = c.esp + 0x10u;  // 006CF451 lea eax, [esp+0x10]
    Push(c, 0x7F4CCCu);  // 006CF455 push 0x7F4CCC
    Push(c, c.eax);  // 006CF45A push eax
    CallAt(c, 0x0011A6B0, 0x006CF460);  // 006CF45B call 0x0011A6B0
    Push(c, 0x832B28u);  // 006CF460 push 0x832B28
    Push(c, c.eax);  // 006CF465 push eax
    W32(c.esp + 0x2Cu, 0x7u);  // 006CF466 mov dword ptr [esp+0x2C], 0x07
    CallAt(c, 0x0011D7C0, 0x006CF473);  // 006CF46E call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006CF473 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006CF476 lea ecx, [esp+0x10]
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 006CF47A mov byte ptr [esp+0x0B], al
    W32(c.esp + 0x1Cu, c.esi);  // 006CF47E mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006CF487);  // 006CF482 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 006CF487 mov al, byte ptr [esp+0x0B]
    if ((c.eax & 0xFF) == 0) goto loc_006CF4F2;  // 006CF48D jz 0x006CF4F2
    c.ecx = R32(0x921F94u);  // 006CF48F mov ecx, [0x00921F94]
    Push(c, c.ecx);  // 006CF495 push ecx
    c.eax = c.esp;  // 006CF496 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006CF498 mov [esp+0x10], esp
    Push(c, 0x694410u);  // 006CF49C push 0x694410
    Push(c, 0x0u);  // 006CF4A1 push 0x00
    W8(c.ecx + 0xA90u, uint8_t((c.ebx & 0xFF)));  // 006CF4A3 mov byte ptr [ecx+0xA90], bl
    c.edx = R32(0x921F94u);  // 006CF4A9 mov edx, [0x00921F94]
    c.ecx = R32(c.edx + 0x4u);  // 006CF4AF mov ecx, [edx+0x04]
    Push(c, 0x0u);  // 006CF4B2 push 0x00
    Push(c, 0x0u);  // 006CF4B4 push 0x00
    Push(c, 0x0u);  // 006CF4B6 push 0x00
    W32(c.eax, c.ecx);  // 006CF4B8 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006CF4BF);  // 006CF4BA call 0x0011A910
    c.eax = R32(0x921F94u);  // 006CF4BF mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CF4C4 add esp, 0x18
    if (c.eax != 0) {  // 006CF4C9 jz 0x006CF4D0
        c.eax = c.eax + 0x4u;  // 006CF4CB add eax, 0x04
        goto loc_006CF4D2;  // 006CF4CE jmp 0x006CF4D2
    }
    c.eax = 0u;  // 006CF4D0 xor eax, eax
loc_006CF4D2:
    Push(c, c.ecx);  // 006CF4D2 push ecx
    W32(c.esp + 0x10u, c.esp);  // 006CF4D3 mov [esp+0x10], esp
    c.ecx = c.esp;  // 006CF4D7 mov ecx, esp
    Push(c, 0x6923C0u);  // 006CF4D9 push 0x6923C0
loc_006CF4DE:
    c.edx = R32(c.eax);  // 006CF4DE mov edx, [eax]
    Push(c, 0x0u);  // 006CF4E0 push 0x00
    Push(c, 0x0u);  // 006CF4E2 push 0x00
    Push(c, 0x0u);  // 006CF4E4 push 0x00
    Push(c, 0x0u);  // 006CF4E6 push 0x00
    W32(c.ecx, c.edx);  // 006CF4E8 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x006CF4EF);  // 006CF4EA call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006CF4EF add esp, 0x18
loc_006CF4F2:
    c.ecx = R32(c.esp + 0x14u);  // 006CF4F2 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 006CF4F6 pop esi
    W32(c.fs_base, c.ecx);  // 006CF4F7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006CF4FE pop ebx
    c.esp = c.esp + 0x18u;  // 006CF4FF add esp, 0x18
    return Ret(c);  // 006CF502 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0069D2C0) { decomp::BroLvl_omaha_beach_SetupSquad_WaitNotifyLoop_69D2C0(ctx); }
DECOMP_FUNC(0069EB50) { decomp::BroLvl_omaha_beach_SuckerTank_WaitOnObjectLoop_69EB50(ctx); }
DECOMP_FUNC(006A3810) { decomp::BroLvl_omaha_beach_Event8dSaveTheDay_WaitNotifyLoop_6A3810(ctx); }
DECOMP_FUNC(006A4F40) { decomp::BroLvl_omaha_beach_LciBeachedFallguys_WaitOnObjectLoop_6A4F40(ctx); }
DECOMP_FUNC(006A6EA0) { decomp::BroLvl_omaha_beach_WaitOnObjectLoop_6A6EA0(ctx); }
DECOMP_FUNC(006A6F5D) { decomp::BroLvl_omaha_beach_RunOnLoop_6A6F5D(ctx); }
DECOMP_FUNC(006ABC90) { decomp::BroLvl_omaha_beach_Bunker2Explosions_RunOnLoop_6ABC90(ctx); }
DECOMP_FUNC(006AC4C0) { decomp::BroLvl_omaha_beach_DepotExplosionAnims_RunOnLoop_6AC4C0(ctx); }
DECOMP_FUNC(006B1660) { decomp::BroLvl_omaha_beach_WaitNotifyLoop_6B1660(ctx); }
DECOMP_FUNC(006B32B0) { decomp::BroLvl_omaha_beach_Event1Spotter_WaitTill_6B32B0(ctx); }
DECOMP_FUNC(006B7070) { decomp::BroLvl_omaha_beach_LciSink_WaitNotifyLoop_6B7070(ctx); }
DECOMP_FUNC(006BA9B0) { decomp::BroLvl_omaha_beach_SkipToHigginsFloaters_WaitLoop_6BA9B0(ctx); }
DECOMP_FUNC(006C6BB0) { decomp::BroLvl_omaha_beach_WaitTillLoop_6C6BB0(ctx); }
DECOMP_FUNC(006C74B0) { decomp::BroLvl_omaha_beach_WaitTillLoop_6C74B0(ctx); }
DECOMP_FUNC(006C8060) { decomp::BroLvl_omaha_beach_BarricadeEngineers_WaitNotifyLoop_6C8060(ctx); }
DECOMP_FUNC(006C9050) { decomp::BroLvl_omaha_beach_EnteringWarehouse_WaitNotify_6C9050(ctx); }
DECOMP_FUNC(006CE310) { decomp::BroLvl_omaha_beach_BoatHitLines_WaitNotify_6CE310(ctx); }
DECOMP_FUNC(006CEDD0) { decomp::BroLvl_omaha_beach_HandleSkipto_RunOn_6CEDD0(ctx); }
