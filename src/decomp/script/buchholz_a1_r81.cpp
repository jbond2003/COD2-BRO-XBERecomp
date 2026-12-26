// script / BUCHHOLZ mission section, agent 1 round 81: buchholz level script functions (one per code shape; the functions of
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

// BroLvl_buchholz_ShermanFireAtTarget_WaitNotify_762230 (00762230): the texts turret_on_target, tag_flash, script_origin, BUC_SHERMAN_FIRE, Building_explo; calls ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x9228CC, 0x92261C, 0x922620, 0x9222F0, 0x922B24, 0x922BA4, 0x9221DC, 0x922BA0, 0x922290, 0x922898, 0x922B20, 0x922428, 0x922444, 0x9228D0; an SEH frame
void BroLvl_buchholz_ShermanFireAtTarget_WaitNotify_762230(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00762230 push 0xFFFFFFFF
    Push(c, 0x367BCEu);  // 00762232 push 0x367BCE
    c.eax = R32(c.fs_base);  // 00762237 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076223D push eax
    W32(c.fs_base, c.esp);  // 0076223E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 00762245 sub esp, 0x54
    c.xmm[0] = X86Xmm{};  // 00762248 xorps xmm0, xmm0
    Push(c, c.ebx);  // 0076224B push ebx
    Push(c, c.ebp);  // 0076224C push ebp
    c.ebp = R32(c.esp + 0x70u);  // 0076224D mov ebp, [esp+0x70]
    Push(c, c.esi);  // 00762251 push esi
    c.esi = R32(c.esp + 0x70u);  // 00762252 mov esi, [esp+0x70]
    Push(c, c.edi);  // 00762256 push edi
    c.eax = c.esp + 0x1Cu;  // 00762257 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0076225B push eax
    Push(c, c.ebp);  // 0076225C push ebp
    Push(c, c.esi);  // 0076225D push esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0076225E movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00762264 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0076226A movss [esp+0x30], xmm0
    CallAt(c, R32(0x9228CCu), 0x00762276);  // 00762270 call [0x009228CC]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x88u)));  // 00762276 mov al, byte ptr [esp+0x88]
    c.esp = c.esp + 0xCu;  // 0076227D add esp, 0x0C
    if ((c.eax & 0xFF) != 0) {  // 00762282 jz 0x0076229D
        Push(c, 0x83A9F0u);  // 00762284 push 0x83A9F0
        Push(c, c.ecx);  // 00762289 push ecx
        c.eax = c.esp;  // 0076228A mov eax, esp
        W32(c.esp + 0x84u, c.esp);  // 0076228C mov [esp+0x84], esp
        W32(c.eax, c.esi);  // 00762293 mov [eax], esi
        CallAt(c, 0x0011E750, 0x0076229A);  // 00762295 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 0076229A add esp, 0x08
    }
    Push(c, 0x8389C0u);  // 0076229D push 0x8389C0
    c.ecx = c.esp + 0x80u;  // 007622A2 lea ecx, [esp+0x80]
    CallAt(c, 0x0011EB50, 0x007622AE);  // 007622A9 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 007622AE movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x7Cu;  // 007622B6 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 007622BA push ecx
    c.edx = c.esp + 0x20u;  // 007622BB lea edx, [esp+0x20]
    Push(c, c.edx);  // 007622BF push edx
    Push(c, c.esi);  // 007622C0 push esi
    W32(c.esp + 0x78u, 0x0u);  // 007622C1 mov dword ptr [esp+0x78], 0x00
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007622C9 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007622CF movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 007622D5 movss [esp+0x30], xmm0
    CallAt(c, R32(0x92261Cu), 0x007622E1);  // 007622DB call [0x0092261C]
    c.ecx = R32(c.esp + 0x2Cu);  // 007622E1 mov ecx, [esp+0x2C]
    c.eax = R32(c.esp + 0x28u);  // 007622E5 mov eax, [esp+0x28]
    c.edx = R32(c.esp + 0x30u);  // 007622E9 mov edx, [esp+0x30]
    W32(c.esp + 0x38u, c.ecx);  // 007622ED mov [esp+0x38], ecx
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 007622F1 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 007622F4 add esp, 0x0C
    c.ecx = c.esp + 0x7Cu;  // 007622F7 lea ecx, [esp+0x7C]
    W32(c.esp + 0x28u, c.eax);  // 007622FB mov [esp+0x28], eax
    W32(c.esp + 0x30u, c.edx);  // 007622FF mov [esp+0x30], edx
    W32(c.esp + 0x6Cu, c.ebx);  // 00762303 mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x0076230C);  // 00762307 call 0x0011D640
    Push(c, 0x8389C0u);  // 0076230C push 0x8389C0
    c.ecx = c.esp + 0x80u;  // 00762311 lea ecx, [esp+0x80]
    CallAt(c, 0x0011EB50, 0x0076231D);  // 00762318 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0076231D movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x7Cu;  // 00762325 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 00762329 push eax
    c.ecx = c.esp + 0x20u;  // 0076232A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0076232E push ecx
    Push(c, c.esi);  // 0076232F push esi
    W32(c.esp + 0x78u, 0x1u);  // 00762330 mov dword ptr [esp+0x78], 0x01
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00762338 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0076233E movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00762344 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922620u), 0x00762350);  // 0076234A call [0x00922620]
    c.esp = c.esp + 0xCu;  // 00762350 add esp, 0x0C
    c.ecx = c.esp + 0x7Cu;  // 00762353 lea ecx, [esp+0x7C]
    W32(c.esp + 0x6Cu, c.ebx);  // 00762357 mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x00762360);  // 0076235B call 0x0011D640
    Push(c, 0x83AB88u);  // 00762360 push 0x83AB88
    c.ecx = c.esp + 0x80u;  // 00762365 lea ecx, [esp+0x80]
    CallAt(c, 0x0011EB50, 0x00762371);  // 0076236C call 0x0011EB50
    Push(c, 0x0u);  // 00762371 push 0x00
    c.edx = c.esp + 0x2Cu;  // 00762373 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00762377 push edx
    c.eax = c.esp + 0x84u;  // 00762378 lea eax, [esp+0x84]
    Push(c, c.eax);  // 0076237F push eax
    W32(c.esp + 0x78u, 0x2u);  // 00762380 mov dword ptr [esp+0x78], 0x02
    CallAt(c, R32(0x9222F0u), 0x0076238E);  // 00762388 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0076238E add esp, 0x0C
    c.ecx = c.esp + 0x7Cu;  // 00762391 lea ecx, [esp+0x7C]
    c.edi = c.eax;  // 00762395 mov edi, eax
    W32(c.esp + 0x6Cu, c.ebx);  // 00762397 mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x007623A0);  // 0076239B call 0x0011D640
    c.edx = R32(c.esp + 0x28u);  // 007623A0 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 007623A4 mov eax, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 007623A8 sub esp, 0x0C
    c.ecx = c.esp;  // 007623AB mov ecx, esp
    W32(c.ecx, c.edx);  // 007623AD mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 007623AF mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 007623B3 mov [ecx+0x04], eax
    Push(c, c.edi);  // 007623B6 push edi
    W32(c.ecx + 0x8u, c.edx);  // 007623B7 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x007623C0);  // 007623BA call [0x00922B24]
    c.ecx = R32(c.esp + 0x2Cu);  // 007623C0 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 007623C4 mov edx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 007623C8 add esp, 0x04
    c.eax = c.esp;  // 007623CB mov eax, esp
    W32(c.eax, c.ecx);  // 007623CD mov [eax], ecx
    c.ecx = R32(c.esp + 0x30u);  // 007623CF mov ecx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 007623D3 mov [eax+0x04], edx
    Push(c, c.edi);  // 007623D6 push edi
    W32(c.eax + 0x8u, c.ecx);  // 007623D7 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x007623E0);  // 007623DA call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 007623E0 add esp, 0x10
    Push(c, 0x820748u);  // 007623E3 push 0x820748
    c.ecx = c.esp + 0x80u;  // 007623E8 lea ecx, [esp+0x80]
    CallAt(c, 0x0011EB50, 0x007623F4);  // 007623EF call 0x0011EB50
    Push(c, 0x0u);  // 007623F4 push 0x00
    Push(c, 0x0u);  // 007623F6 push 0x00
    Push(c, 0x0u);  // 007623F8 push 0x00
    c.edx = c.esp + 0x88u;  // 007623FA lea edx, [esp+0x88]
    Push(c, c.edx);  // 00762401 push edx
    Push(c, c.edi);  // 00762402 push edi
    W32(c.esp + 0x80u, 0x3u);  // 00762403 mov dword ptr [esp+0x80], 0x03
    CallAt(c, R32(0x9221DCu), 0x00762414);  // 0076240E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00762414 add esp, 0x14
    c.ecx = c.esp + 0x7Cu;  // 00762417 lea ecx, [esp+0x7C]
    W32(c.esp + 0x6Cu, c.ebx);  // 0076241B mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x00762424);  // 0076241F call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 00762424 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x4Cu;  // 0076242C lea eax, [esp+0x4C]
    Push(c, c.esi);  // 00762430 push esi
    Push(c, c.eax);  // 00762431 push eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00762432 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00762438 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0076243E movss [esp+0x20], xmm0
    CallAt(c, R32(0x922BA0u), 0x0076244A);  // 00762444 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0076244A mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0076244C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x3Cu, c.ecx);  // 00762454 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00762458 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0076245B mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0076245F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 00762462 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00762466 push ecx
    c.edx = c.esp + 0x28u;  // 00762467 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0076246B push edx
    W32(c.esp + 0x4Cu, c.eax);  // 0076246C mov [esp+0x4C], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00762470 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00762476 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0076247C movss [esp+0x34], xmm0
    CallAt(c, R32(0x922290u), 0x00762488);  // 00762482 call [0x00922290]
    c.eax = R32(c.esp + 0x2Cu);  // 00762488 mov eax, [esp+0x2C]
    LoadSS(c, 2, R32(0x83EB90u));  // 0076248C movss xmm2, dword ptr [0x0083EB90]
    c.ecx = R32(c.esp + 0x30u);  // 00762494 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00762498 mov edx, [esp+0x34]
    W32(c.esp + 0x20u, c.eax);  // 0076249C mov [esp+0x20], eax
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 007624A0 movss xmm3, dword ptr [esp+0x20]
    Push(c, 0x0u);  // 007624A6 push 0x00
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 007624A8 mulss xmm3, xmm2
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 007624AC movss [esp+0x30], xmm3
    c.eax = R32(c.esp + 0x30u);  // 007624B2 mov eax, [esp+0x30]
    W32(c.esp + 0x28u, c.ecx);  // 007624B6 mov [esp+0x28], ecx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 007624BA movss xmm1, dword ptr [esp+0x28]
    W32(c.esp + 0x2Cu, c.edx);  // 007624C0 mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 007624C4 movss xmm0, dword ptr [esp+0x2C]
    Push(c, 0x0u);  // 007624CA push 0x00
    W32(c.esp + 0x28u, c.eax);  // 007624CC mov [esp+0x28], eax
    Push(c, 0x3F800000u);  // 007624D0 push 0x3F800000
    c.eax = c.esp + 0x2Cu;  // 007624D5 lea eax, [esp+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 007624D9 mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 007624DD mulss xmm1, xmm2
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 007624E1 movss [esp+0x3C], xmm1
    c.ecx = R32(c.esp + 0x3Cu);  // 007624E7 mov ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 007624EB movss [esp+0x40], xmm0
    c.edx = R32(c.esp + 0x40u);  // 007624F1 mov edx, [esp+0x40]
    Push(c, c.eax);  // 007624F5 push eax
    Push(c, c.esi);  // 007624F6 push esi
    W32(c.esp + 0x38u, c.ecx);  // 007624F7 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 007624FB mov [esp+0x3C], edx
    CallAt(c, R32(0x922898u), 0x00762505);  // 007624FF call [0x00922898]
    Push(c, 0x3F000000u);  // 00762505 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0076250F);  // 0076250A call 0x0011E4F0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xACu)));  // 0076250F mov al, byte ptr [esp+0xAC]
    c.esp = c.esp + 0x28u;  // 00762516 add esp, 0x28
    if ((c.eax & 0xFF) != 0) {  // 0076251B jz 0x0076253C
        c.ecx = R32(0x922078u);  // 0076251D mov ecx, [0x00922078]
        Push(c, 0x0u);  // 00762523 push 0x00
        Push(c, 0x0u);  // 00762525 push 0x00
        Push(c, 0x0u);  // 00762527 push 0x00
        c.ecx = c.ecx + 0x6E8u;  // 00762529 add ecx, 0x6E8
        Push(c, c.ecx);  // 0076252F push ecx
        Push(c, c.ebp);  // 00762530 push ebp
        CallAt(c, R32(0x9221DCu), 0x00762537);  // 00762531 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00762537 add esp, 0x14
        goto loc_0076257D;  // 0076253A jmp 0x0076257D
    }
    Push(c, 0x802C68u);  // 0076253C push 0x802C68
    c.ecx = c.esp + 0x80u;  // 00762541 lea ecx, [esp+0x80]
    CallAt(c, 0x0011EB50, 0x0076254D);  // 00762548 call 0x0011EB50
    Push(c, 0x0u);  // 0076254D push 0x00
    Push(c, 0x0u);  // 0076254F push 0x00
    Push(c, 0x0u);  // 00762551 push 0x00
    c.edx = c.esp + 0x88u;  // 00762553 lea edx, [esp+0x88]
    Push(c, c.edx);  // 0076255A push edx
    Push(c, c.ebp);  // 0076255B push ebp
    W32(c.esp + 0x80u, 0x4u);  // 0076255C mov dword ptr [esp+0x80], 0x04
    CallAt(c, R32(0x9221DCu), 0x0076256D);  // 00762567 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0076256D add esp, 0x14
    c.ecx = c.esp + 0x7Cu;  // 00762570 lea ecx, [esp+0x7C]
    W32(c.esp + 0x6Cu, c.ebx);  // 00762574 mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x0076257D);  // 00762578 call 0x0011D640
loc_0076257D:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x80u)));  // 0076257D mov al, byte ptr [esp+0x80]
    if ((c.eax & 0xFF) != 0) {  // 00762586 jz 0x007625F1
        c.eax = c.esp + 0x4Cu;  // 00762588 lea eax, [esp+0x4C]
        Push(c, c.ebp);  // 0076258C push ebp
        Push(c, c.eax);  // 0076258D push eax
        CallAt(c, R32(0x922B20u), 0x00762594);  // 0076258E call [0x00922B20]
        c.ecx = R32(c.eax);  // 00762594 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 00762596 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 00762599 mov eax, [eax+0x08]
        W32(c.esp + 0x24u, c.ecx);  // 0076259C mov [esp+0x24], ecx
        LoadSS(c, 0, R32(c.esp + 0x24u));  // 007625A0 movss xmm0, dword ptr [esp+0x24]
        Push(c, 0x43FA8000u);  // 007625A6 push 0x43FA8000
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 007625AB movss [esp+0x40], xmm0
        W32(c.esp + 0x2Cu, c.edx);  // 007625B1 mov [esp+0x2C], edx
        LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 007625B5 movss xmm0, dword ptr [esp+0x2C]
        Push(c, 0x43FA8000u);  // 007625BB push 0x43FA8000
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 007625C0 movss [esp+0x48], xmm0
        W32(c.esp + 0x34u, c.eax);  // 007625C6 mov [esp+0x34], eax
        LoadSS(c, 0, R32(c.esp + 0x34u));  // 007625CA movss xmm0, dword ptr [esp+0x34]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB98u));  // 007625D0 addss xmm0, [0x0083EB98]
        c.ecx = c.esp + 0x44u;  // 007625D8 lea ecx, [esp+0x44]
        Push(c, 0x43FA0000u);  // 007625DC push 0x43FA0000
        Push(c, c.ecx);  // 007625E1 push ecx
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 007625E2 movss [esp+0x54], xmm0
        CallAt(c, R32(0x922428u), 0x007625EE);  // 007625E8 call [0x00922428]
        c.esp = c.esp + 0x18u;  // 007625EE add esp, 0x18
    }
    c.edx = c.esp + 0x58u;  // 007625F1 lea edx, [esp+0x58]
    Push(c, c.ebp);  // 007625F5 push ebp
    Push(c, c.edx);  // 007625F6 push edx
    CallAt(c, R32(0x922B20u), 0x007625FD);  // 007625F7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007625FD mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 007625FF mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 00762603 mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 00762606 push 0x44834000
    c.ecx = c.esp + 0x4Cu;  // 0076260B lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0076260F push ecx
    W32(c.esp + 0x54u, c.edx);  // 00762610 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 00762614 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 00762617 push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 0076261C push 0x3ECCCCCD
    W32(c.esp + 0x60u, c.eax);  // 00762621 mov [esp+0x60], eax
    CallAt(c, R32(0x922444u), 0x0076262B);  // 00762625 call [0x00922444]
    Push(c, c.esi);  // 0076262B push esi
    CallAt(c, R32(0x9228D0u), 0x00762632);  // 0076262C call [0x009228D0]
    c.ecx = R32(c.esp + 0x80u);  // 00762632 mov ecx, [esp+0x80]
    c.esp = c.esp + 0x1Cu;  // 00762639 add esp, 0x1C
    c.edi = Pop(c);  // 0076263C pop edi
    c.esi = Pop(c);  // 0076263D pop esi
    c.ebp = Pop(c);  // 0076263E pop ebp
    W32(c.fs_base, c.ecx);  // 0076263F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00762646 pop ebx
    c.esp = c.esp + 0x60u;  // 00762647 add esp, 0x60
    return Ret(c);  // 0076264A ret
}

// BroLvl_buchholz_WaitTill_764110 (00764110): the texts _area_cleared; calls ScriptString_ConcatText, Scr_HashScriptString, ScriptString_Release, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrField_21023515_IsDefined_BUCHHOLZ; the script interface's 0x922188, 0x9221A4; an SEH frame
void BroLvl_buchholz_WaitTill_764110(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00764110 push 0xFFFFFFFF
    Push(c, 0x367C52u);  // 00764112 push 0x367C52
    c.eax = R32(c.fs_base);  // 00764117 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076411D push eax
    W32(c.fs_base, c.esp);  // 0076411E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00764125 push ecx
    Push(c, c.ebx);  // 00764126 push ebx
    Push(c, c.ebp);  // 00764127 push ebp
    Push(c, c.esi);  // 00764128 push esi
    Push(c, c.edi);  // 00764129 push edi
    c.ebp = R32(c.esp + 0x2Cu);  // 0076412A mov ebp, [esp+0x2C]
    Push(c, 0x2F258724u);  // 0076412E push 0x2F258724
    c.ebx = 0u;  // 00764133 xor ebx, ebx
    Push(c, c.ebp);  // 00764135 push ebp
    W32(c.esp + 0x24u, c.ebx);  // 00764136 mov [esp+0x24], ebx
    CallAt(c, R32(0x922188u), 0x00764140);  // 0076413A call [0x00922188]
    Push(c, 0xF35AC459u);  // 00764140 push 0xF35AC459
    Push(c, c.ebp);  // 00764145 push ebp
    CallAt(c, R32(0x922188u), 0x0076414C);  // 00764146 call [0x00922188]
    c.eax = R32(0x922078u);  // 0076414C mov eax, [0x00922078]
    c.esp = c.esp + 0x10u;  // 00764151 add esp, 0x10
    if (c.eax != c.ebx) {  // 00764156 jz 0x0076415D
        c.esi = c.eax + 0x4u;  // 00764158 lea esi, [eax+0x04]
        goto loc_0076415F;  // 0076415B jmp 0x0076415F
    }
    c.esi = 0u;  // 0076415D xor esi, esi
loc_0076415F:
    Push(c, 0x82075Cu);  // 0076415F push 0x82075C
    c.eax = c.esp + 0x34u;  // 00764164 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00764168 push eax
    c.ecx = c.esp + 0x34u;  // 00764169 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0076416D push ecx
    CallAt(c, 0x0011EEC0, 0x00764173);  // 0076416E call 0x0011EEC0
    c.esi = R32(c.esi);  // 00764173 mov esi, [esi]
    Push(c, c.eax);  // 00764175 push eax
    c.edx = c.esp + 0x20u;  // 00764176 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0076417A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0076417B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D8B0, 0x00764185);  // 00764180 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00764185 mov eax, [eax]
    Push(c, c.eax);  // 00764187 push eax
    Push(c, c.esi);  // 00764188 push esi
    CallAt(c, R32(0x922188u), 0x0076418F);  // 00764189 call [0x00922188]
    c.esp = c.esp + 0x1Cu;  // 0076418F add esp, 0x1C
    c.ecx = c.esp + 0x2Cu;  // 00764192 lea ecx, [esp+0x2C]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00764196 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x0076419F);  // 0076419A call 0x0011D640
    c.esi = R32(c.esp + 0x28u);  // 0076419F mov esi, [esp+0x28]
    Push(c, 0xFAFCE2DCu);  // 007641A3 push 0xFAFCE2DC
    Push(c, c.esi);  // 007641A8 push esi
    CallAt(c, R32(0x922188u), 0x007641AF);  // 007641A9 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 007641AF add esp, 0x08
    c.eax = 0x6730AE8u;  // 007641B2 mov eax, 0x6730AE8
    Push(c, c.eax);  // 007641B7 push eax
    Push(c, c.ecx);  // 007641B8 push ecx
    c.eax = c.esp;  // 007641B9 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 007641BB mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 007641BF mov [eax], esi
    CallAt(c, 0x0011E570, 0x007641C6);  // 007641C1 call 0x0011E570
    Push(c, c.esi);  // 007641C6 push esi
    CallAt(c, 0x0011DB20, 0x007641CC);  // 007641C7 call 0x0011DB20
    c.edi = c.eax;  // 007641CC mov edi, eax
    c.esp = c.esp + 0xCu;  // 007641CE add esp, 0x0C
    if (c.edi == c.ebx) {  // 007641D3 jnz 0x007641DA
        c.edi = 0x922E94u;  // 007641D5 mov edi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 007641DA push 0x4C202FDE
    c.ecx = c.edi;  // 007641DF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x007641E6);  // 007641E1 call 0x0011DB70
    if (c.eax == c.ebx) {  // 007641E8 jnz 0x00764204
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 007641EA mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x2Cu, uint8_t((c.eax & 0xFF)));  // 007641EF mov byte ptr [esp+0x2C], al
        c.ecx = R32(c.esp + 0x2Cu);  // 007641F3 mov ecx, [esp+0x2C]
        Push(c, c.ecx);  // 007641F7 push ecx
        Push(c, 0x4C202FDEu);  // 007641F8 push 0x4C202FDE
        c.ecx = c.edi;  // 007641FD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00764204);  // 007641FF call 0x0011EA10
    }
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00764204 mov dl, byte ptr [eax]
    Push(c, c.esi);  // 00764206 push esi
    W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 00764207 mov byte ptr [esp+0x14], dl
    CallAt(c, 0x0011DB20, 0x00764210);  // 0076420B call 0x0011DB20
    c.esi = c.eax;  // 00764210 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00764212 add esp, 0x04
    if (c.esi == c.ebx) {  // 00764217 jnz 0x0076421E
        c.esi = 0x922E94u;  // 00764219 mov esi, 0x922E94
    }
    Push(c, 0xDF26A293u);  // 0076421E push 0xDF26A293
    c.ecx = c.esi;  // 00764223 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0076422A);  // 00764225 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0076422C jnz 0x00764248
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0076422E mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x2Cu, uint8_t((c.eax & 0xFF)));  // 00764233 mov byte ptr [esp+0x2C], al
        c.ecx = R32(c.esp + 0x2Cu);  // 00764237 mov ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0076423B push ecx
        Push(c, 0xDF26A293u);  // 0076423C push 0xDF26A293
        c.ecx = c.esi;  // 00764241 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00764248);  // 00764243 call 0x0011EA10
    }
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00764248 mov dl, byte ptr [eax]
    Push(c, c.ebp);  // 0076424A push ebp
    W8(c.esp + 0x2Cu, uint8_t((c.edx & 0xFF)));  // 0076424B mov byte ptr [esp+0x2C], dl
    CallAt(c, 0x0011DB20, 0x00764254);  // 0076424F call 0x0011DB20
    c.esi = c.eax;  // 00764254 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00764256 add esp, 0x04
    if (c.esi == c.ebx) {  // 0076425B jnz 0x00764262
        c.esi = 0x922E94u;  // 0076425D mov esi, 0x922E94
    }
    Push(c, 0xF8063D02u);  // 00764262 push 0xF8063D02
    c.ecx = c.esi;  // 00764267 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0076426E);  // 00764269 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00764270 jnz 0x00764284
        c.eax = R32(0x922EC0u);  // 00764272 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00764277 push eax
        Push(c, 0xF8063D02u);  // 00764278 push 0xF8063D02
        c.ecx = c.esi;  // 0076427D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00764284);  // 0076427F call 0x0011EA10
    }
    c.edi = R32(c.eax);  // 00764284 mov edi, [eax]
    Push(c, c.ecx);  // 00764286 push ecx
    c.edi = c.edi - 1u;  // 00764287 dec edi
    W32(c.eax, c.edi);  // 00764288 mov [eax], edi
    c.eax = c.esp;  // 0076428A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0076428C mov [esp+0x30], esp
    c.esi = c.esp + 0x30u;  // 00764290 lea esi, [esp+0x30]
    W32(c.eax, c.ebp);  // 00764294 mov [eax], ebp
    CallAt(c, 0x007638A0, 0x0076429B);  // 00764296 call 0x007638A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0076429B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0076429D add esp, 0x04
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_0076432D;  // 007642A2 jz 0x0076432D
    Push(c, c.ebp);  // 007642A8 push ebp
    CallAt(c, 0x0011DB20, 0x007642AE);  // 007642A9 call 0x0011DB20
    c.esi = c.eax;  // 007642AE mov esi, eax
    c.esp = c.esp + 0x4u;  // 007642B0 add esp, 0x04
    if (c.esi == c.ebx) {  // 007642B5 jnz 0x007642BC
        c.esi = 0x922E94u;  // 007642B7 mov esi, 0x922E94
    }
    Push(c, 0xF8063D02u);  // 007642BC push 0xF8063D02
    c.ecx = c.esi;  // 007642C1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007642C8);  // 007642C3 call 0x0011DB70
    c.edi = c.eax;  // 007642C8 mov edi, eax
    if (c.edi == c.ebx) {  // 007642CC jnz 0x007642E2
        c.eax = R32(0x922EC0u);  // 007642CE mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007642D3 push eax
        Push(c, 0xF8063D02u);  // 007642D4 push 0xF8063D02
        c.ecx = c.esi;  // 007642D9 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x007642E0);  // 007642DB call 0x0011EA10
        c.edi = c.eax;  // 007642E0 mov edi, eax
    }
    Push(c, c.ebp);  // 007642E2 push ebp
    CallAt(c, 0x0011DB20, 0x007642E8);  // 007642E3 call 0x0011DB20
    c.esi = c.eax;  // 007642E8 mov esi, eax
    c.esp = c.esp + 0x4u;  // 007642EA add esp, 0x04
    if (c.esi == c.ebx) {  // 007642EF jnz 0x007642F6
        c.esi = 0x922E94u;  // 007642F1 mov esi, 0x922E94
    }
    Push(c, 0x21023515u);  // 007642F6 push 0x21023515
    c.ecx = c.esi;  // 007642FB mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00764302);  // 007642FD call 0x0011DB70
    if (c.eax == c.ebx) {  // 00764304 jnz 0x00764318
        c.eax = R32(0x922EC0u);  // 00764306 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0076430B push eax
        Push(c, 0x21023515u);  // 0076430C push 0x21023515
        c.ecx = c.esi;  // 00764311 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00764318);  // 00764313 call 0x0011EA10
    }
    c.edi = R32(c.edi);  // 00764318 mov edi, [edi]
    if (R32(c.eax) != c.edi) goto loc_0076432D;  // 0076431C jnz 0x0076432D
    Push(c, 0x51871234u);  // 0076431E push 0x51871234
    Push(c, c.ebp);  // 00764323 push ebp
    CallAt(c, R32(0x9221A4u), 0x0076432A);  // 00764324 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0076432A add esp, 0x08
loc_0076432D:
    Push(c, c.ebp);  // 0076432D push ebp
    CallAt(c, 0x0011DB20, 0x00764333);  // 0076432E call 0x0011DB20
    c.esi = c.eax;  // 00764333 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00764335 add esp, 0x04
    if (c.esi == c.ebx) {  // 0076433A jnz 0x00764341
        c.esi = 0x922E94u;  // 0076433C mov esi, 0x922E94
    }
    Push(c, 0x2F258724u);  // 00764341 push 0x2F258724
    c.ecx = c.esi;  // 00764346 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0076434D);  // 00764348 call 0x0011DB70
    c.edi = c.eax;  // 0076434D mov edi, eax
    if (c.edi == c.ebx) {  // 00764351 jnz 0x00764367
        c.eax = R32(0x922EC0u);  // 00764353 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00764358 push eax
        Push(c, 0x2F258724u);  // 00764359 push 0x2F258724
        c.ecx = c.esi;  // 0076435E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00764365);  // 00764360 call 0x0011EA10
        c.edi = c.eax;  // 00764365 mov edi, eax
    }
    Push(c, c.ebp);  // 00764367 push ebp
    CallAt(c, 0x0011DB20, 0x0076436D);  // 00764368 call 0x0011DB20
    c.esi = c.eax;  // 0076436D mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076436F add esp, 0x04
    if (c.esi == c.ebx) {  // 00764374 jnz 0x0076437B
        c.esi = 0x922E94u;  // 00764376 mov esi, 0x922E94
    }
    Push(c, 0xF8063D02u);  // 0076437B push 0xF8063D02
    c.ecx = c.esi;  // 00764380 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00764387);  // 00764382 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00764389 jnz 0x0076439D
        c.eax = R32(0x922EC0u);  // 0076438B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00764390 push eax
        Push(c, 0xF8063D02u);  // 00764391 push 0xF8063D02
        c.ecx = c.esi;  // 00764396 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0076439D);  // 00764398 call 0x0011EA10
    }
    c.edi = R32(c.edi);  // 0076439D mov edi, [edi]
    if (R32(c.eax) != c.edi) goto loc_007643F9;  // 007643A1 jnz 0x007643F9
    if (uint32_t(R8(c.esp + 0x28u)) != (c.ebx & 0xFF)) goto loc_007643F9;  // 007643A7 jnz 0x007643F9
    c.eax = R32(0x922078u);  // 007643A9 mov eax, [0x00922078]
    if (c.eax != c.ebx) {  // 007643B0 jz 0x007643B7
        c.esi = c.eax + 0x4u;  // 007643B2 lea esi, [eax+0x04]
        goto loc_007643B9;  // 007643B5 jmp 0x007643B9
    }
    c.esi = 0u;  // 007643B7 xor esi, esi
loc_007643B9:
    Push(c, 0x82075Cu);  // 007643B9 push 0x82075C
    c.eax = c.esp + 0x34u;  // 007643BE lea eax, [esp+0x34]
    Push(c, c.eax);  // 007643C2 push eax
    c.ecx = c.esp + 0x34u;  // 007643C3 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 007643C7 push ecx
    CallAt(c, 0x0011EEC0, 0x007643CD);  // 007643C8 call 0x0011EEC0
    Push(c, c.eax);  // 007643CD push eax
    c.edx = c.esp + 0x38u;  // 007643CE lea edx, [esp+0x38]
    Push(c, c.edx);  // 007643D2 push edx
    W8(c.esp + 0x30u, uint8_t(0x6u));  // 007643D3 mov byte ptr [esp+0x30], 0x06
    CallAt(c, 0x0011D8B0, 0x007643DD);  // 007643D8 call 0x0011D8B0
    c.eax = R32(c.eax);  // 007643DD mov eax, [eax]
    c.ecx = R32(c.esi);  // 007643DF mov ecx, [esi]
    Push(c, c.eax);  // 007643E1 push eax
    Push(c, c.ecx);  // 007643E2 push ecx
    CallAt(c, R32(0x9221A4u), 0x007643E9);  // 007643E3 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 007643E9 add esp, 0x1C
    c.ecx = c.esp + 0x2Cu;  // 007643EC lea ecx, [esp+0x2C]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 007643F0 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x007643F9);  // 007643F4 call 0x0011D640
loc_007643F9:
    if (uint32_t(R8(c.esp + 0x10u)) == (c.ebx & 0xFF)) goto loc_0076444F;  // 007643FD jz 0x0076444F
    c.eax = R32(0x922078u);  // 007643FF mov eax, [0x00922078]
    if (c.eax != c.ebx) {  // 00764406 jz 0x0076440D
        c.esi = c.eax + 0x4u;  // 00764408 lea esi, [eax+0x04]
        goto loc_0076440F;  // 0076440B jmp 0x0076440F
    }
    c.esi = 0u;  // 0076440D xor esi, esi
loc_0076440F:
    Push(c, 0x82075Cu);  // 0076440F push 0x82075C
    c.eax = c.esp + 0x34u;  // 00764414 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00764418 push eax
    c.ecx = c.esp + 0x34u;  // 00764419 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0076441D push ecx
    CallAt(c, 0x0011EEC0, 0x00764423);  // 0076441E call 0x0011EEC0
    Push(c, c.eax);  // 00764423 push eax
    c.edx = c.esp + 0x38u;  // 00764424 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00764428 push edx
    W8(c.esp + 0x30u, uint8_t(0x7u));  // 00764429 mov byte ptr [esp+0x30], 0x07
    CallAt(c, 0x0011D8B0, 0x00764433);  // 0076442E call 0x0011D8B0
    c.eax = R32(c.eax);  // 00764433 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00764435 mov ecx, [esi]
    Push(c, c.eax);  // 00764437 push eax
    Push(c, c.ecx);  // 00764438 push ecx
    CallAt(c, R32(0x9221A4u), 0x0076443F);  // 00764439 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 0076443F add esp, 0x1C
    c.ecx = c.esp + 0x2Cu;  // 00764442 lea ecx, [esp+0x2C]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00764446 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x0076444F);  // 0076444A call 0x0011D640
loc_0076444F:
    Push(c, c.ebp);  // 0076444F push ebp
    CallAt(c, 0x0011DB20, 0x00764455);  // 00764450 call 0x0011DB20
    c.esi = c.eax;  // 00764455 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00764457 add esp, 0x04
    if (c.esi == c.ebx) {  // 0076445C jnz 0x00764463
        c.esi = 0x922E94u;  // 0076445E mov esi, 0x922E94
    }
    Push(c, 0xF8063D02u);  // 00764463 push 0xF8063D02
    c.ecx = c.esi;  // 00764468 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0076446F);  // 0076446A call 0x0011DB70
    if (c.eax == c.ebx) {  // 00764471 jnz 0x00764485
        c.eax = R32(0x922EC0u);  // 00764473 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00764478 push eax
        Push(c, 0xF8063D02u);  // 00764479 push 0xF8063D02
        c.ecx = c.esi;  // 0076447E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00764485);  // 00764480 call 0x0011EA10
    }
    if (R32(c.eax) == c.ebx) {  // 00764487 jnz 0x00764498
        Push(c, 0xF35AC459u);  // 00764489 push 0xF35AC459
        Push(c, c.ebp);  // 0076448E push ebp
        CallAt(c, R32(0x9221A4u), 0x00764495);  // 0076448F call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00764495 add esp, 0x08
    }
    c.ecx = c.esp + 0x30u;  // 00764498 lea ecx, [esp+0x30]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0076449C mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007644A9);  // 007644A4 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 007644A9 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 007644AD pop edi
    c.esi = Pop(c);  // 007644AE pop esi
    c.ebp = Pop(c);  // 007644AF pop ebp
    W32(c.fs_base, c.ecx);  // 007644B0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007644B7 pop ebx
    c.esp = c.esp + 0x10u;  // 007644B8 add esp, 0x10
    return Ret(c);  // 007644BB ret
}

// BroLvl_buchholz_Ev4Mg42Nest2_RunOnLoop_76EA00 (0076EA00): a piece of BroLvl_buchholz_Ev4Mg42Nest2 (+0x590); calls ScrField_5E241A2A_IsDefined_BUCHHOLZ, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Mission_Call128430_Undef; the script interface's 0x922210, 0x92255C, 0x922E0C, 0x922B94, 0x92250C, 0x922B20, 0x922280; a loop
void BroLvl_buchholz_Ev4Mg42Nest2_RunOnLoop_76EA00(X86Context& c) {
    c.esp = c.esp - 0x58u;  // 0076EA00 sub esp, 0x58
    Push(c, c.ebx);  // 0076EA03 push ebx
    Push(c, c.ebp);  // 0076EA04 push ebp
    Push(c, c.esi);  // 0076EA05 push esi
    Push(c, c.edi);  // 0076EA06 push edi
    c.edi = R32(c.esp + 0x6Cu);  // 0076EA07 mov edi, [esp+0x6C]
    Push(c, c.ecx);  // 0076EA0B push ecx
    c.eax = c.esp;  // 0076EA0C mov eax, esp
    c.esi = c.esp + 0x17u;  // 0076EA0E lea esi, [esp+0x17]
    W32(c.eax, c.edi);  // 0076EA12 mov [eax], edi
    CallAt(c, 0x0076DB80, 0x0076EA19);  // 0076EA14 call 0x0076DB80
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0076EA19 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0076EA1B add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0076ED57;  // 0076EA20 jz 0x0076ED57
    LoadSS(c, 0, R32(0x922EB8u));  // 0076EA26 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0076EA2E movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0076EA34 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0076EA3A movss [esp+0x1C], xmm0
    c.ebx = 0u;  // 0076EA40 xor ebx, ebx
    c.esi = 0x1u;  // 0076EA42 mov esi, 0x01
loc_0076EA47:
    Push(c, c.edi);  // 0076EA47 push edi
    CallAt(c, 0x0011DB20, 0x0076EA4D);  // 0076EA48 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0076EA4D add esp, 0x04
    if (c.eax == 0) {  // 0076EA52 jnz 0x0076EA59
        c.eax = 0x922E94u;  // 0076EA54 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 0076EA59 push 0x5E241A2A
    c.ecx = c.eax;  // 0076EA5E mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0076EA65);  // 0076EA60 call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 0076EA65 mov eax, [eax+0x08]
    c.edx = 0u;  // 0076EA68 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 0076EA6A lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0076EA6F setl dl
    c.eax = c.edx;  // 0076EA72 mov eax, edx
    if (c.eax == 0) goto loc_0076ED57;  // 0076EA76 jz 0x0076ED57
    Push(c, c.edi);  // 0076EA7C push edi
    CallAt(c, 0x0011DB20, 0x0076EA82);  // 0076EA7D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0076EA82 add esp, 0x04
    if (c.eax == 0) {  // 0076EA87 jnz 0x0076EA8E
        c.eax = 0x922E94u;  // 0076EA89 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 0076EA8E push 0x5E241A2A
    c.ecx = c.eax;  // 0076EA93 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0076EA9A);  // 0076EA95 call 0x0045CD50
    c.edi = c.eax;  // 0076EA9A mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 0076EA9C mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 0076EA9F lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 0076EAA4 jb 0x0076EAB2
        c.eax = c.esi + 0x3u;  // 0076EAA6 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0076EAA9 push eax
        Push(c, c.esi);  // 0076EAAA push esi
        c.ecx = c.edi;  // 0076EAAB mov ecx, edi
        CallAt(c, 0x00015A90, 0x0076EAB2);  // 0076EAAD call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0076EAB2 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 0076EAB4 add eax, ebx
    c.eax = R32(c.eax);  // 0076EAB6 mov eax, [eax]
    Push(c, c.eax);  // 0076EAB8 push eax
    CallAt(c, R32(0x922210u), 0x0076EABF);  // 0076EAB9 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0076EABF add esp, 0x04
    if (c.eax != 0) {  // 0076EAC4 jz 0x0076ED4A
        c.ecx = R32(c.esp + 0x6Cu);  // 0076EACA mov ecx, [esp+0x6C]
        Push(c, c.ecx);  // 0076EACE push ecx
        CallAt(c, 0x0011DB20, 0x0076EAD4);  // 0076EACF call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0076EAD4 add esp, 0x04
        if (c.eax == 0) {  // 0076EAD9 jnz 0x0076EAE0
            c.eax = 0x922E94u;  // 0076EADB mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 0076EAE0 push 0x5E241A2A
        c.ecx = c.eax;  // 0076EAE5 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0076EAEC);  // 0076EAE7 call 0x0045CD50
        c.edi = c.eax;  // 0076EAEC mov edi, eax
        if (c.ebp >= R32(c.edi + 0x8u)) {  // 0076EAF1 jb 0x0076EAFF
            c.edx = c.esi + 0x3u;  // 0076EAF3 lea edx, [esi+0x03]
            Push(c, c.edx);  // 0076EAF6 push edx
            Push(c, c.esi);  // 0076EAF7 push esi
            c.ecx = c.edi;  // 0076EAF8 mov ecx, edi
            CallAt(c, 0x00015A90, 0x0076EAFF);  // 0076EAFA call 0x00015A90
        }
        c.eax = R32(c.edi);  // 0076EAFF mov eax, [edi]
        c.eax = c.eax + c.ebx;  // 0076EB01 add eax, ebx
        c.eax = R32(c.eax);  // 0076EB03 mov eax, [eax]
        Push(c, 0x1u);  // 0076EB05 push 0x01
        Push(c, c.eax);  // 0076EB07 push eax
        CallAt(c, R32(0x92255Cu), 0x0076EB0E);  // 0076EB08 call [0x0092255C]
        c.eax = R32(c.esp + 0x74u);  // 0076EB0E mov eax, [esp+0x74]
        Push(c, c.eax);  // 0076EB12 push eax
        CallAt(c, 0x0011DB20, 0x0076EB18);  // 0076EB13 call 0x0011DB20
        c.esp = c.esp + 0xCu;  // 0076EB18 add esp, 0x0C
        if (c.eax == 0) {  // 0076EB1D jnz 0x0076EB24
            c.eax = 0x922E94u;  // 0076EB1F mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 0076EB24 push 0x5E241A2A
        c.ecx = c.eax;  // 0076EB29 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0076EB30);  // 0076EB2B call 0x0045CD50
        c.edi = c.eax;  // 0076EB30 mov edi, eax
        if (c.ebp >= R32(c.edi + 0x8u)) {  // 0076EB35 jb 0x0076EB43
            c.ecx = c.esi + 0x3u;  // 0076EB37 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 0076EB3A push ecx
            Push(c, c.esi);  // 0076EB3B push esi
            c.ecx = c.edi;  // 0076EB3C mov ecx, edi
            CallAt(c, 0x00015A90, 0x0076EB43);  // 0076EB3E call 0x00015A90
        }
        c.eax = R32(c.edi);  // 0076EB43 mov eax, [edi]
        c.edx = R32(c.eax + c.ebx * 1);  // 0076EB45 mov edx, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 0076EB48 add eax, ebx
        Push(c, 0x1u);  // 0076EB4A push 0x01
        Push(c, c.edx);  // 0076EB4C push edx
        CallAt(c, R32(0x922E0Cu), 0x0076EB53);  // 0076EB4D call [0x00922E0C]
        c.eax = R32(c.esp + 0x74u);  // 0076EB53 mov eax, [esp+0x74]
        Push(c, c.eax);  // 0076EB57 push eax
        CallAt(c, 0x0011DB20, 0x0076EB5D);  // 0076EB58 call 0x0011DB20
        c.esp = c.esp + 0xCu;  // 0076EB5D add esp, 0x0C
        if (c.eax == 0) {  // 0076EB62 jnz 0x0076EB69
            c.eax = 0x922E94u;  // 0076EB64 mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 0076EB69 push 0x5E241A2A
        c.ecx = c.eax;  // 0076EB6E mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0076EB75);  // 0076EB70 call 0x0045CD50
        c.edi = c.eax;  // 0076EB75 mov edi, eax
        if (c.ebp >= R32(c.edi + 0x8u)) {  // 0076EB7A jb 0x0076EB88
            c.ecx = c.esi + 0x3u;  // 0076EB7C lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 0076EB7F push ecx
            Push(c, c.esi);  // 0076EB80 push esi
            c.ecx = c.edi;  // 0076EB81 mov ecx, edi
            CallAt(c, 0x00015A90, 0x0076EB88);  // 0076EB83 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 0076EB88 mov eax, [edi]
        c.edx = R32(c.eax + c.ebx * 1);  // 0076EB8A mov edx, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 0076EB8D add eax, ebx
        Push(c, 0x19u);  // 0076EB8F push 0x19
        Push(c, c.edx);  // 0076EB91 push edx
        CallAt(c, R32(0x922B94u), 0x0076EB98);  // 0076EB92 call [0x00922B94]
        c.eax = R32(c.esp + 0x74u);  // 0076EB98 mov eax, [esp+0x74]
        Push(c, c.eax);  // 0076EB9C push eax
        CallAt(c, 0x0011DB20, 0x0076EBA2);  // 0076EB9D call 0x0011DB20
        c.esp = c.esp + 0xCu;  // 0076EBA2 add esp, 0x0C
        if (c.eax == 0) {  // 0076EBA7 jnz 0x0076EBAE
            c.eax = 0x922E94u;  // 0076EBA9 mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 0076EBAE push 0x5E241A2A
        c.ecx = c.eax;  // 0076EBB3 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0076EBBA);  // 0076EBB5 call 0x0045CD50
        c.edi = c.eax;  // 0076EBBA mov edi, eax
        if (c.ebp >= R32(c.edi + 0x8u)) {  // 0076EBBF jb 0x0076EBCD
            c.ecx = c.esi + 0x3u;  // 0076EBC1 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 0076EBC4 push ecx
            Push(c, c.esi);  // 0076EBC5 push esi
            c.ecx = c.edi;  // 0076EBC6 mov ecx, edi
            CallAt(c, 0x00015A90, 0x0076EBCD);  // 0076EBC8 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 0076EBCD mov eax, [edi]
        c.eax = c.eax + c.ebx;  // 0076EBCF add eax, ebx
        c.eax = R32(c.eax);  // 0076EBD1 mov eax, [eax]
        Push(c, c.eax);  // 0076EBD3 push eax
        CallAt(c, R32(0x92250Cu), 0x0076EBDA);  // 0076EBD4 call [0x0092250C]
        c.edi = R32(c.esp + 0x70u);  // 0076EBDA mov edi, [esp+0x70]
        c.edx = c.esp + 0x54u;  // 0076EBDE lea edx, [esp+0x54]
        Push(c, c.edi);  // 0076EBE2 push edi
        Push(c, c.edx);  // 0076EBE3 push edx
        CallAt(c, R32(0x922B20u), 0x0076EBEA);  // 0076EBE4 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0076EBEA mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0076EBEC mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0076EBEF mov eax, [eax+0x08]
        Push(c, c.edi);  // 0076EBF2 push edi
        W32(c.esp + 0x3Cu, c.ecx);  // 0076EBF3 mov [esp+0x3C], ecx
        W32(c.esp + 0x40u, c.edx);  // 0076EBF7 mov [esp+0x40], edx
        W32(c.esp + 0x44u, c.eax);  // 0076EBFB mov [esp+0x44], eax
        CallAt(c, 0x0011DB20, 0x0076EC04);  // 0076EBFF call 0x0011DB20
        c.esp = c.esp + 0x10u;  // 0076EC04 add esp, 0x10
        if (c.eax == 0) {  // 0076EC09 jnz 0x0076EC10
            c.eax = 0x922E94u;  // 0076EC0B mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 0076EC10 push 0x5E241A2A
        c.ecx = c.eax;  // 0076EC15 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0076EC1C);  // 0076EC17 call 0x0045CD50
        c.edi = c.eax;  // 0076EC1C mov edi, eax
        if (c.ebp >= R32(c.edi + 0x8u)) {  // 0076EC21 jb 0x0076EC2F
            c.ecx = c.esi + 0x3u;  // 0076EC23 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 0076EC26 push ecx
            Push(c, c.esi);  // 0076EC27 push esi
            c.ecx = c.edi;  // 0076EC28 mov ecx, edi
            CallAt(c, 0x00015A90, 0x0076EC2F);  // 0076EC2A call 0x00015A90
        }
        c.eax = R32(c.edi);  // 0076EC2F mov eax, [edi]
        c.edx = R32(c.eax + c.ebx * 1);  // 0076EC31 mov edx, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 0076EC34 add eax, ebx
        Push(c, c.edx);  // 0076EC36 push edx
        c.eax = c.esp + 0x60u;  // 0076EC37 lea eax, [esp+0x60]
        Push(c, c.eax);  // 0076EC3B push eax
        CallAt(c, R32(0x922B20u), 0x0076EC42);  // 0076EC3C call [0x00922B20]
        c.ecx = R32(c.eax);  // 0076EC42 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0076EC44 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0076EC47 mov eax, [eax+0x08]
        W32(c.esp + 0x28u, c.ecx);  // 0076EC4A mov [esp+0x28], ecx
        LoadSS(c, 2, R32(c.esp + 0x28u));  // 0076EC4E movss xmm2, dword ptr [esp+0x28]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x34u);  // 0076EC54 subss xmm2, [esp+0x34]
        W32(c.esp + 0x2Cu, c.edx);  // 0076EC5A mov [esp+0x2C], edx
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0076EC5E movss xmm1, dword ptr [esp+0x2C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 0076EC64 subss xmm1, [esp+0x38]
        W32(c.esp + 0x30u, c.eax);  // 0076EC6A mov [esp+0x30], eax
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 0076EC6E movss xmm0, dword ptr [esp+0x30]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 0076EC74 subss xmm0, [esp+0x3C]
        W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0076EC7A movss [esp+0x40], xmm2
        c.ecx = R32(c.esp + 0x40u);  // 0076EC80 mov ecx, [esp+0x40]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0076EC84 movss [esp+0x48], xmm0
        c.eax = R32(c.esp + 0x48u);  // 0076EC8A mov eax, [esp+0x48]
        c.xmm[0] = X86Xmm{};  // 0076EC8E xorps xmm0, xmm0
        W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0076EC91 movss [esp+0x44], xmm1
        c.edx = R32(c.esp + 0x44u);  // 0076EC97 mov edx, [esp+0x44]
        W32(c.esp + 0x1Cu, c.ecx);  // 0076EC9B mov [esp+0x1C], ecx
        c.ecx = c.esp + 0x1Cu;  // 0076EC9F lea ecx, [esp+0x1C]
        W32(c.esp + 0x20u, c.edx);  // 0076ECA3 mov [esp+0x20], edx
        W32(c.esp + 0x24u, c.eax);  // 0076ECA7 mov [esp+0x24], eax
        Push(c, c.ecx);  // 0076ECAB push ecx
        c.edx = c.esp + 0x50u;  // 0076ECAC lea edx, [esp+0x50]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0076ECB0 movss [esp+0x28], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0076ECB6 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.edx);  // 0076ECBE push edx
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0076ECBF movss [esp+0x54], xmm0
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0076ECC5 movss [esp+0x58], xmm0
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0076ECCB movss [esp+0x5C], xmm0
        CallAt(c, R32(0x922280u), 0x0076ECD7);  // 0076ECD1 call [0x00922280]
        LoadSS(c, 0, R32(0x7F6180u));  // 0076ECD7 movss xmm0, dword ptr [0x007F6180]
        c.esp = c.esp + 0xCu;  // 0076ECDF add esp, 0x0C
        c.eax = c.esp;  // 0076ECE2 mov eax, esp
        W32(c.eax, c.xmm[0].u[0]);  // 0076ECE4 movss [eax], xmm0
        c.ecx = R32(c.esp + 0x18u);  // 0076ECE8 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x1Cu);  // 0076ECEC mov edx, [esp+0x1C]
        c.esp = c.esp - 0xCu;  // 0076ECF0 sub esp, 0x0C
        c.eax = c.esp;  // 0076ECF3 mov eax, esp
        W32(c.eax, c.ecx);  // 0076ECF5 mov [eax], ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0076ECF7 mov ecx, [esp+0x2C]
        W32(c.eax + 0x4u, c.edx);  // 0076ECFB mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x7Cu);  // 0076ECFE mov edx, [esp+0x7C]
        Push(c, c.edx);  // 0076ED02 push edx
        W32(c.eax + 0x8u, c.ecx);  // 0076ED03 mov [eax+0x08], ecx
        CallAt(c, 0x0011DB20, 0x0076ED0B);  // 0076ED06 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0076ED0B add esp, 0x04
        if (c.eax == 0) {  // 0076ED10 jnz 0x0076ED17
            c.eax = 0x922E94u;  // 0076ED12 mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 0076ED17 push 0x5E241A2A
        c.ecx = c.eax;  // 0076ED1C mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0076ED23);  // 0076ED1E call 0x0045CD50
        c.edi = c.eax;  // 0076ED23 mov edi, eax
        if (c.ebp >= R32(c.edi + 0x8u)) {  // 0076ED28 jb 0x0076ED36
            c.eax = c.esi + 0x3u;  // 0076ED2A lea eax, [esi+0x03]
            Push(c, c.eax);  // 0076ED2D push eax
            Push(c, c.esi);  // 0076ED2E push esi
            c.ecx = c.edi;  // 0076ED2F mov ecx, edi
            CallAt(c, 0x00015A90, 0x0076ED36);  // 0076ED31 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 0076ED36 mov eax, [edi]
        c.edx = R32(c.eax + c.ebx * 1);  // 0076ED38 mov edx, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 0076ED3B add eax, ebx
        Push(c, c.ecx);  // 0076ED3D push ecx
        c.ecx = c.esp;  // 0076ED3E mov ecx, esp
        W32(c.ecx, c.edx);  // 0076ED40 mov [ecx], edx
        CallAt(c, 0x00132B40, 0x0076ED47);  // 0076ED42 call 0x00132B40
        c.esp = c.esp + 0x14u;  // 0076ED47 add esp, 0x14
    }
    c.edi = R32(c.esp + 0x6Cu);  // 0076ED4A mov edi, [esp+0x6C]
    c.esi = c.esi + 1u;  // 0076ED4E inc esi
    c.ebx = c.ebx + 0x4u;  // 0076ED4F add ebx, 0x04
    goto loc_0076EA47;  // 0076ED52 jmp 0x0076EA47
loc_0076ED57:
    c.edi = Pop(c);  // 0076ED57 pop edi
    c.esi = Pop(c);  // 0076ED58 pop esi
    c.ebp = Pop(c);  // 0076ED59 pop ebp
    c.ebx = Pop(c);  // 0076ED5A pop ebx
    c.esp = c.esp + 0x58u;  // 0076ED5B add esp, 0x58
    return Ret(c);  // 0076ED5E ret
}

// BroLvl_buchholz_WaitTill_76F940 (0076F940): a piece of FUN_0076f8c0 (+0x80); the texts soldier; calls ScrHandle_GetString2B48, ScriptString_Copy, BroLvl_buchholz_GetNodeByTargetname, BroLvl_buchholz_SetSightFlagsAndFloat18, Scr_WaitTill, DynArray_Resize, ScriptString_FromText, ScriptString_Release, ScrField_script_wait_IsDefined, ScrField_script_wait, BroLvl_buchholz_StartThread_ent_i_f_i_i_BUCHHOLZ_WaitTillTimeout, BroLvl_buchholz_RunOn_7654E0, Scr_StartThread_ent_arrent_str_i_f_f_b_BUCHHOLZ, Scr_WaitTillArgs, ScrHandle_GetString2AA0, Scr_StartThread_ent_i_f_f_BUCHHOLZ_2, Scr_Free; the script interface's 0x922220, 0x92255C, 0x922D14, 0x922E0C, 0x922C44, 0x9221A4; an SEH frame
void BroLvl_buchholz_WaitTill_76F940(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0076F940 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0076F946 push 0xFFFFFFFF
    Push(c, 0x3686C1u);  // 0076F948 push 0x3686C1
    Push(c, c.eax);  // 0076F94D push eax
    W32(c.fs_base, c.esp);  // 0076F94E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0076F955 sub esp, 0x24
    Push(c, c.ebx);  // 0076F958 push ebx
    Push(c, c.ebp);  // 0076F959 push ebp
    Push(c, c.esi);  // 0076F95A push esi
    c.esi = R32(c.esp + 0x40u);  // 0076F95B mov esi, [esp+0x40]
    Push(c, c.edi);  // 0076F95F push edi
    Push(c, c.esi);  // 0076F960 push esi
    CallAt(c, R32(0x922220u), 0x0076F967);  // 0076F961 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 0076F967 add esp, 0x04
    if (c.eax == 0) goto loc_0076FC76;  // 0076F96C jz 0x0076FC76
    c.ebx = 0u;  // 0076F972 xor ebx, ebx
    Push(c, c.ebx);  // 0076F974 push ebx
    Push(c, c.esi);  // 0076F975 push esi
    CallAt(c, R32(0x92255Cu), 0x0076F97C);  // 0076F976 call [0x0092255C]
    Push(c, 0x1u);  // 0076F97C push 0x01
    Push(c, c.esi);  // 0076F97E push esi
    CallAt(c, R32(0x922D14u), 0x0076F985);  // 0076F97F call [0x00922D14]
    Push(c, 0x1u);  // 0076F985 push 0x01
    Push(c, c.esi);  // 0076F987 push esi
    CallAt(c, R32(0x922E0Cu), 0x0076F98E);  // 0076F988 call [0x00922E0C]
    c.esp = c.esp + 0x18u;  // 0076F98E add esp, 0x18
    c.eax = c.esp + 0x20u;  // 0076F991 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0076F995 push eax
    c.ecx = c.esp + 0x48u;  // 0076F996 lea ecx, [esp+0x48]
    CallAt(c, 0x00119E50, 0x0076F99F);  // 0076F99A call 0x00119E50
    Push(c, c.ecx);  // 0076F99F push ecx
    c.edx = c.esp + 0x24u;  // 0076F9A0 lea edx, [esp+0x24]
    c.ecx = c.esp;  // 0076F9A4 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0076F9A6 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0076F9AA push edx
    W32(c.esp + 0x44u, c.ebx);  // 0076F9AB mov [esp+0x44], ebx
    CallAt(c, 0x0011D5E0, 0x0076F9B4);  // 0076F9AF call 0x0011D5E0
    c.eax = c.esp + 0x18u;  // 0076F9B4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0076F9B8 push eax
    CallAt(c, 0x00764EB0, 0x0076F9BE);  // 0076F9B9 call 0x00764EB0
    c.ecx = R32(c.esp + 0x1Cu);  // 0076F9BE mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 0076F9C2 add esp, 0x08
    Push(c, c.ecx);  // 0076F9C5 push ecx
    Push(c, c.ecx);  // 0076F9C6 push ecx
    c.eax = c.esp;  // 0076F9C7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0076F9C9 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0076F9CD mov [eax], esi
    CallAt(c, 0x00766BA0, 0x0076F9D4);  // 0076F9CF call 0x00766BA0
    c.esp = c.esp + 0x8u;  // 0076F9D4 add esp, 0x08
    c.eax = 0x32304Cu;  // 0076F9D7 mov eax, 0x32304C
    Push(c, c.eax);  // 0076F9DC push eax
    Push(c, c.ecx);  // 0076F9DD push ecx
    c.eax = c.esp;  // 0076F9DE mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0076F9E0 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0076F9E4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0076F9EB);  // 0076F9E6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0076F9EB add esp, 0x08
    W32(c.esp + 0x28u, c.ebx);  // 0076F9EE mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0076F9F2 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 0076F9F6 mov [esp+0x30], ebx
    Push(c, 0x4u);  // 0076F9FA push 0x04
    Push(c, 0x1u);  // 0076F9FC push 0x01
    c.ecx = c.esp + 0x30u;  // 0076F9FE lea ecx, [esp+0x30]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0076FA02 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x00015A90, 0x0076FA0C);  // 0076FA07 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 0076FA0C mov edx, [esp+0x28]
    Push(c, 0x7FA40Cu);  // 0076FA10 push 0x7FA40C
    c.ecx = c.esp + 0x1Cu;  // 0076FA15 lea ecx, [esp+0x1C]
    W32(c.edx, c.esi);  // 0076FA19 mov [edx], esi
    CallAt(c, 0x0011EB50, 0x0076FA20);  // 0076FA1B call 0x0011EB50
    ua = R32(c.esp + 0x30u); ub = c.ebx;
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0076FA24 mov byte ptr [esp+0x3C], 0x02
    if (ua <= ub) {  // 0076FA29 jnbe 0x0076FA38
        Push(c, 0x4u);  // 0076FA2B push 0x04
        Push(c, 0x1u);  // 0076FA2D push 0x01
        c.ecx = c.esp + 0x30u;  // 0076FA2F lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0076FA38);  // 0076FA33 call 0x00015A90
    }
    Push(c, c.ecx);  // 0076FA38 push ecx
    c.eax = c.esp + 0x1Cu;  // 0076FA39 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 0076FA3D mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0076FA3F mov [esp+0x28], esp
    Push(c, c.eax);  // 0076FA43 push eax
    CallAt(c, 0x0011D5E0, 0x0076FA49);  // 0076FA44 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x2Cu);  // 0076FA49 mov ecx, [esp+0x2C]
    c.edx = R32(c.ecx);  // 0076FA4D mov edx, [ecx]
    Push(c, c.edx);  // 0076FA4F push edx
    CallAt(c, R32(0x922C44u), 0x0076FA56);  // 0076FA50 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0076FA56 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0076FA59 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0076FA5D mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x0076FA67);  // 0076FA62 call 0x0011D640
    c.eax = R32(0x922078u);  // 0076FA67 mov eax, [0x00922078]
    if (c.eax != c.ebx) {  // 0076FA6E jz 0x0076FA75
        c.eax = c.eax + 0x4u;  // 0076FA70 add eax, 0x04
        goto loc_0076FA77;  // 0076FA73 jmp 0x0076FA77
    }
    c.eax = 0u;  // 0076FA75 xor eax, eax
loc_0076FA77:
    c.eax = R32(c.eax);  // 0076FA77 mov eax, [eax]
    Push(c, 0x5C522CFCu);  // 0076FA79 push 0x5C522CFC
    Push(c, c.eax);  // 0076FA7E push eax
    CallAt(c, R32(0x9221A4u), 0x0076FA85);  // 0076FA7F call [0x009221A4]
    Push(c, 0x5C522CFCu);  // 0076FA85 push 0x5C522CFC
    Push(c, c.esi);  // 0076FA8A push esi
    CallAt(c, R32(0x9221A4u), 0x0076FA91);  // 0076FA8B call [0x009221A4]
    c.ecx = R32(c.esp + 0x58u);  // 0076FA91 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x10u;  // 0076FA95 add esp, 0x10
    if (c.ecx == c.ebx) goto loc_0076FB44;  // 0076FA9A jz 0x0076FB44
    if (c.ecx == 0xA00A535Au) {  // 0076FAA6 jnz 0x0076FB20
        Push(c, c.ecx);  // 0076FAA8 push ecx
        c.eax = c.esp;  // 0076FAA9 mov eax, esp
        W32(c.eax, c.esi);  // 0076FAAB mov [eax], esi
        c.eax = c.esp + 0x17u;  // 0076FAAD lea eax, [esp+0x17]
        W32(c.esp + 0x28u, c.esp);  // 0076FAB1 mov [esp+0x28], esp
        Push(c, c.eax);  // 0076FAB5 push eax
        CallAt(c, 0x00198360, 0x0076FABB);  // 0076FAB6 call 0x00198360
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0076FABB mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 0076FABD add esp, 0x08
        ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
        Push(c, c.ecx);  // 0076FAC2 push ecx
        W32(c.esp + 0x28u, c.esp);  // 0076FAC3 mov [esp+0x28], esp
        c.eax = c.esp;  // 0076FAC7 mov eax, esp
        Push(c, c.ecx);  // 0076FAC9 push ecx
        W32(c.esp + 0x2Cu, c.esp);  // 0076FACA mov [esp+0x2C], esp
        if (ua != ub) {  // 0076FACE jz 0x0076FB0D
            LoadSS(c, 0, R32(0x83EBC0u));  // 0076FAD0 movss xmm0, dword ptr [0x0083EBC0]
            W32(c.eax, c.xmm[0].u[0]);  // 0076FAD8 movss [eax], xmm0
            c.eax = c.esp;  // 0076FADC mov eax, esp
            W32(c.eax, c.esi);  // 0076FADE mov [eax], esi
            CallAt(c, 0x00198310, 0x0076FAE5);  // 0076FAE0 call 0x00198310
            c.ecx = R32(c.eax);  // 0076FAE5 mov ecx, [eax]
            c.esp = c.esp + 0x4u;  // 0076FAE7 add esp, 0x04
            Push(c, c.ecx);  // 0076FAEA push ecx
            Push(c, c.ecx);  // 0076FAEB push ecx
            c.eax = c.esp;  // 0076FAEC mov eax, esp
            W32(c.esp + 0x30u, c.esp);  // 0076FAEE mov [esp+0x30], esp
            W32(c.eax, c.esi);  // 0076FAF2 mov [eax], esi
            c.edx = R32(0x92208Cu);  // 0076FAF4 mov edx, [0x0092208C]
            Push(c, c.ecx);  // 0076FAFA push ecx
            c.eax = c.esp;  // 0076FAFB mov eax, esp
            W32(c.esp + 0x34u, c.esp);  // 0076FAFD mov [esp+0x34], esp
            W32(c.eax, c.edx);  // 0076FB01 mov [eax], edx
            CallAt(c, 0x007653C0, 0x0076FB08);  // 0076FB03 call 0x007653C0
            c.esp = c.esp + 0x10u;  // 0076FB08 add esp, 0x10
            goto loc_0076FB44;  // 0076FB0B jmp 0x0076FB44
        }
        W32(c.eax, c.esi);  // 0076FB0D mov [eax], esi
        c.ecx = R32(0x92208Cu);  // 0076FB0F mov ecx, [0x0092208C]
        c.eax = c.esp;  // 0076FB15 mov eax, esp
        W32(c.eax, c.ecx);  // 0076FB17 mov [eax], ecx
        CallAt(c, 0x007654E0, 0x0076FB1E);  // 0076FB19 call 0x007654E0
        goto loc_0076FB41;  // 0076FB1E jmp 0x0076FB41
    }
    c.eax = R32(0x922078u);  // 0076FB20 mov eax, [0x00922078]
    if (c.eax != c.ebx) {  // 0076FB27 jz 0x0076FB2E
        c.eax = c.eax + 0x4u;  // 0076FB29 add eax, 0x04
        goto loc_0076FB30;  // 0076FB2C jmp 0x0076FB30
    }
    c.eax = 0u;  // 0076FB2E xor eax, eax
loc_0076FB30:
    c.edx = R32(c.eax);  // 0076FB30 mov edx, [eax]
    Push(c, c.ecx);  // 0076FB32 push ecx
    Push(c, c.ecx);  // 0076FB33 push ecx
    c.ecx = c.esp;  // 0076FB34 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0076FB36 mov [esp+0x2C], esp
    W32(c.ecx, c.edx);  // 0076FB3A mov [ecx], edx
    CallAt(c, 0x0011E570, 0x0076FB41);  // 0076FB3C call 0x0011E570
loc_0076FB41:
    c.esp = c.esp + 0x8u;  // 0076FB41 add esp, 0x08
loc_0076FB44:
    c.eax = R32(0x922078u);  // 0076FB44 mov eax, [0x00922078]
    if (c.eax != c.ebx) {  // 0076FB4B jz 0x0076FB52
        c.ecx = c.eax + 0x4u;  // 0076FB4D lea ecx, [eax+0x04]
        goto loc_0076FB54;  // 0076FB50 jmp 0x0076FB54
    }
    c.ecx = 0u;  // 0076FB52 xor ecx, ecx
loc_0076FB54:
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0076FB54 mov al, byte ptr [0x00922ED0]
    c.edx = c.esp + 0x13u;  // 0076FB59 lea edx, [esp+0x13]
    Push(c, c.edx);  // 0076FB5D push edx
    Push(c, 0x922E84u);  // 0076FB5E push 0x922E84
    W8(c.esp + 0x1Bu, uint8_t((c.eax & 0xFF)));  // 0076FB63 mov byte ptr [esp+0x1B], al
    c.eax = c.esp + 0x1Cu;  // 0076FB67 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0076FB6B push eax
    Push(c, 0x922E90u);  // 0076FB6C push 0x922E90
    c.edx = c.esp + 0x28u;  // 0076FB71 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0076FB75 push edx
    c.eax = c.esp + 0x3Cu;  // 0076FB76 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0076FB7A push eax
    Push(c, c.ecx);  // 0076FB7B push ecx
    c.ecx = R32(c.ecx);  // 0076FB7C mov ecx, [ecx]
    c.eax = c.esp;  // 0076FB7E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0076FB80 mov [esp+0x40], esp
    Push(c, 0x767770u);  // 0076FB84 push 0x767770
    Push(c, c.ebx);  // 0076FB89 push ebx
    Push(c, c.ebx);  // 0076FB8A push ebx
    Push(c, c.ebx);  // 0076FB8B push ebx
    Push(c, c.ebx);  // 0076FB8C push ebx
    W32(c.esp + 0x48u, 0x99C3DD0Bu);  // 0076FB8D mov dword ptr [esp+0x48], 0x99C3DD0B
    W32(c.eax, c.ecx);  // 0076FB95 mov [eax], ecx
    CallAt(c, 0x0078B6D0, 0x0076FB9C);  // 0076FB97 call 0x0078B6D0
    c.esp = c.esp + 0x2Cu;  // 0076FB9C add esp, 0x2C
    c.eax = c.esp;  // 0076FB9F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0076FBA1 mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 0076FBA5 mov [eax], ebx
    Push(c, c.ecx);  // 0076FBA7 push ecx
    c.eax = c.esp;  // 0076FBA8 mov eax, esp
    W32(c.eax, c.ebx);  // 0076FBAA mov [eax], ebx
    ua = R32(c.esp + 0x38u); ub = c.ebx;
    W32(c.esp + 0x2Cu, c.esp);  // 0076FBB0 mov [esp+0x2C], esp
    c.edi = 0x364CCEu;  // 0076FBB4 mov edi, 0x364CCE
    c.ebp = 0xCE00786Eu;  // 0076FBB9 mov ebp, 0xCE00786E
    if (ua <= ub) {  // 0076FBBE jnbe 0x0076FBCD
        Push(c, 0x4u);  // 0076FBC0 push 0x04
        Push(c, 0x1u);  // 0076FBC2 push 0x01
        c.ecx = c.esp + 0x38u;  // 0076FBC4 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x0076FBCD);  // 0076FBC8 call 0x00015A90
    }
    Push(c, c.edi);  // 0076FBCD push edi
    c.edi = R32(c.esp + 0x34u);  // 0076FBCE mov edi, [esp+0x34]
    c.edx = R32(c.edi);  // 0076FBD2 mov edx, [edi]
    Push(c, c.ebp);  // 0076FBD4 push ebp
    Push(c, c.ecx);  // 0076FBD5 push ecx
    c.eax = c.esp;  // 0076FBD6 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0076FBD8 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 0076FBDC mov [eax], edx
    CallAt(c, 0x0011E650, 0x0076FBE3);  // 0076FBDE call 0x0011E650
    c.esp = c.esp + 0x14u;  // 0076FBE3 add esp, 0x14
    c.eax = c.esp + 0x1Cu;  // 0076FBE6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0076FBEA push eax
    c.ecx = c.esp + 0x18u;  // 0076FBEB lea ecx, [esp+0x18]
    CallAt(c, 0x00119A80, 0x0076FBF4);  // 0076FBEF call 0x00119A80
    LoadSS(c, 0, R32(0x83EB24u));  // 0076FBF4 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 0076FBFC push ecx
    W32(c.esp + 0x28u, c.esp);  // 0076FBFD mov [esp+0x28], esp
    c.eax = c.esp;  // 0076FC01 mov eax, esp
    Push(c, c.ecx);  // 0076FC03 push ecx
    c.edx = c.esp + 0x24u;  // 0076FC04 lea edx, [esp+0x24]
    c.ecx = c.esp;  // 0076FC08 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0076FC0A mov [esp+0x2C], esp
    Push(c, c.edx);  // 0076FC0E push edx
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 0076FC0F mov byte ptr [esp+0x48], 0x03
    W32(c.eax, c.xmm[0].u[0]);  // 0076FC14 movss [eax], xmm0
    CallAt(c, 0x0011D5E0, 0x0076FC1D);  // 0076FC18 call 0x0011D5E0
    CallAt(c, 0x0076D940, 0x0076FC22);  // 0076FC1D call 0x0076D940
    Push(c, 0xE3C64F9Bu);  // 0076FC22 push 0xE3C64F9B
    Push(c, c.esi);  // 0076FC27 push esi
    CallAt(c, R32(0x9221A4u), 0x0076FC2E);  // 0076FC28 call [0x009221A4]
    Push(c, c.ebx);  // 0076FC2E push ebx
    Push(c, c.esi);  // 0076FC2F push esi
    CallAt(c, R32(0x922D14u), 0x0076FC36);  // 0076FC30 call [0x00922D14]
    Push(c, c.ebx);  // 0076FC36 push ebx
    Push(c, c.esi);  // 0076FC37 push esi
    CallAt(c, R32(0x922E0Cu), 0x0076FC3E);  // 0076FC38 call [0x00922E0C]
    Push(c, 0x1u);  // 0076FC3E push 0x01
    Push(c, c.esi);  // 0076FC40 push esi
    CallAt(c, R32(0x92255Cu), 0x0076FC47);  // 0076FC41 call [0x0092255C]
    c.esp = c.esp + 0x28u;  // 0076FC47 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 0076FC4A lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0076FC4E mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x0076FC58);  // 0076FC53 call 0x0011D640
    Push(c, c.edi);  // 0076FC58 push edi
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0076FC59 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x002F5E10, 0x0076FC62);  // 0076FC5D call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0076FC62 add esp, 0x04
    c.ecx = c.esp + 0x20u;  // 0076FC65 lea ecx, [esp+0x20]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0076FC69 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076FC76);  // 0076FC71 call 0x0011D640
loc_0076FC76:
    c.ecx = R32(c.esp + 0x34u);  // 0076FC76 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0076FC7A pop edi
    c.esi = Pop(c);  // 0076FC7B pop esi
    c.ebp = Pop(c);  // 0076FC7C pop ebp
    W32(c.fs_base, c.ecx);  // 0076FC7D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076FC84 pop ebx
    c.esp = c.esp + 0x30u;  // 0076FC85 add esp, 0x30
    return Ret(c);  // 0076FC88 ret
}

// BroLvl_buchholz_Flak88Fire_Wait_7798D0 (007798D0): the texts mons1_flak88, mf_flak88_ground_snow, tag_barrel, flak_reload; calls ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Wait, ScrField_2E267BEB_IsDefined_BUCHHOLZ, ScriptString_FromRep, ScriptString_Copy, Mission_StartThread13D650; the script interface's 0x922188, 0x9225F0, 0x922214, 0x922238, 0x9221A4, 0x9221DC, 0x9228D4, 0x922B20, 0x92261C, 0x922414, 0x922268, 0x922444, 0x922BA0, 0x9224C0, 0x922928, 0x92216C; an SEH frame
void BroLvl_buchholz_Flak88Fire_Wait_7798D0(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 007798D0 push 0xFFFFFFFF
    Push(c, 0x368C18u);  // 007798D2 push 0x368C18
    c.eax = R32(c.fs_base);  // 007798D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007798DD push eax
    W32(c.fs_base, c.esp);  // 007798DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 007798E5 sub esp, 0x58
    Push(c, c.ebp);  // 007798E8 push ebp
    Push(c, c.esi);  // 007798E9 push esi
    Push(c, c.edi);  // 007798EA push edi
    c.edi = R32(c.esp + 0x78u);  // 007798EB mov edi, [esp+0x78]
    Push(c, 0x6730AE8u);  // 007798EF push 0x6730AE8
    Push(c, c.edi);  // 007798F4 push edi
    CallAt(c, R32(0x922188u), 0x007798FB);  // 007798F5 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 007798FB add esp, 0x08
    Push(c, 0x8134B8u);  // 007798FE push 0x8134B8
    c.ecx = c.esp + 0x7Cu;  // 00779903 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011EB50, 0x0077990C);  // 00779907 call 0x0011EB50
    c.eax = c.esp + 0x78u;  // 0077990C lea eax, [esp+0x78]
    Push(c, c.eax);  // 00779910 push eax
    Push(c, c.edi);  // 00779911 push edi
    W32(c.esp + 0x74u, 0x0u);  // 00779912 mov dword ptr [esp+0x74], 0x00
    CallAt(c, R32(0x9225F0u), 0x00779920);  // 0077991A call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00779920 add esp, 0x08
    c.ecx = c.esp + 0x78u;  // 00779923 lea ecx, [esp+0x78]
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 00779927 mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00779934);  // 0077992F call 0x0011D640
    c.ebp = R32(c.esp + 0x7Cu);  // 00779934 mov ebp, [esp+0x7C]
    Push(c, c.ebp);  // 00779938 push ebp
    CallAt(c, R32(0x922214u), 0x0077993F);  // 00779939 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0077993F add esp, 0x04
    if (c.eax != 0) {  // 00779944 jz 0x0077997B
        Push(c, c.edi);  // 00779946 push edi
        CallAt(c, 0x0011DB20, 0x0077994C);  // 00779947 call 0x0011DB20
        c.esi = c.eax;  // 0077994C mov esi, eax
        c.esp = c.esp + 0x4u;  // 0077994E add esp, 0x04
        if (c.esi == 0) {  // 00779953 jnz 0x0077995A
            c.esi = 0x922E94u;  // 00779955 mov esi, 0x922E94
        }
        Push(c, 0x2E267BEBu);  // 0077995A push 0x2E267BEB
        c.ecx = c.esi;  // 0077995F mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00779966);  // 00779961 call 0x0011DB70
        if (c.eax == 0) {  // 00779968 jnz 0x00779977
            Push(c, c.eax);  // 0077996A push eax
            Push(c, 0x2E267BEBu);  // 0077996B push 0x2E267BEB
            c.ecx = c.esi;  // 00779970 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00779977);  // 00779972 call 0x0011EA10
        }
        W32(c.eax, c.ebp);  // 00779977 mov [eax], ebp
        goto loc_0077999A;  // 00779979 jmp 0x0077999A
    }
    Push(c, 0x40000000u);  // 0077997B push 0x40000000
    Push(c, 0x3F000000u);  // 00779980 push 0x3F000000
    CallAt(c, R32(0x922238u), 0x0077998B);  // 00779985 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 0077998B fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 0077998F add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x00779997);  // 00779992 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00779997 add esp, 0x04
loc_0077999A:
    Push(c, c.ecx);  // 0077999A push ecx
    c.eax = c.esp;  // 0077999B mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 0077999D mov [esp+0x7C], esp
    c.esi = c.esp + 0x7Cu;  // 007799A1 lea esi, [esp+0x7C]
    W32(c.eax, c.edi);  // 007799A5 mov [eax], edi
    CallAt(c, 0x00763B10, 0x007799AC);  // 007799A7 call 0x00763B10
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007799AC mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 007799AE add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00779D5C;  // 007799B3 jz 0x00779D5C
    Push(c, 0x65544C4u);  // 007799B9 push 0x65544C4
    Push(c, c.edi);  // 007799BE push edi
    CallAt(c, R32(0x9221A4u), 0x007799C5);  // 007799BF call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007799C5 add esp, 0x08
    Push(c, 0x821180u);  // 007799C8 push 0x821180
    c.ecx = c.esp + 0x7Cu;  // 007799CD lea ecx, [esp+0x7C]
    CallAt(c, 0x0011EB50, 0x007799D6);  // 007799D1 call 0x0011EB50
    Push(c, 0x0u);  // 007799D6 push 0x00
    Push(c, 0x0u);  // 007799D8 push 0x00
    Push(c, 0x0u);  // 007799DA push 0x00
    c.ecx = c.esp + 0x84u;  // 007799DC lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 007799E3 push ecx
    Push(c, c.edi);  // 007799E4 push edi
    W32(c.esp + 0x80u, 0x1u);  // 007799E5 mov dword ptr [esp+0x80], 0x01
    CallAt(c, R32(0x9221DCu), 0x007799F6);  // 007799F0 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007799F6 add esp, 0x14
    c.ecx = c.esp + 0x78u;  // 007799F9 lea ecx, [esp+0x78]
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 007799FD mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00779A0A);  // 00779A05 call 0x0011D640
    Push(c, c.edi);  // 00779A0A push edi
    CallAt(c, R32(0x9228D4u), 0x00779A11);  // 00779A0B call [0x009228D4]
    LoadSS(c, 0, R32(0x922EB8u));  // 00779A11 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x4u;  // 00779A19 add esp, 0x04
    Push(c, 0x0u);  // 00779A1C push 0x00
    c.ecx = c.esp + 0x64u;  // 00779A1E lea ecx, [esp+0x64]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00779A22 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00779A28 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00779A2E movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, 0x0u);  // 00779A34 mov dword ptr [esp+0x54], 0x00
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00779A3C movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00779A42 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00779A48 movss [esp+0x60], xmm0
    CallAt(c, 0x0011D5D0, 0x00779A53);  // 00779A4E call 0x0011D5D0
    Push(c, 0x838A28u);  // 00779A53 push 0x838A28
    c.ecx = c.esp + 0x7Cu;  // 00779A58 lea ecx, [esp+0x7C]
    W32(c.esp + 0x70u, 0x2u);  // 00779A5C mov dword ptr [esp+0x70], 0x02
    CallAt(c, 0x0011EB50, 0x00779A69);  // 00779A64 call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 00779A69 lea edx, [esp+0x34]
    Push(c, c.ebp);  // 00779A6D push ebp
    Push(c, c.edx);  // 00779A6E push edx
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 00779A6F mov byte ptr [esp+0x74], 0x03
    CallAt(c, R32(0x922B20u), 0x00779A7A);  // 00779A74 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00779A7A mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00779A7C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x24u, c.ecx);  // 00779A84 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00779A88 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00779A8B mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00779A8F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x80u;  // 00779A92 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 00779A99 push ecx
    c.edx = c.esp + 0x1Cu;  // 00779A9A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00779A9E push edx
    Push(c, c.edi);  // 00779A9F push edi
    W32(c.esp + 0x38u, c.eax);  // 00779AA0 mov [esp+0x38], eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00779AA4 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00779AAA movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00779AB0 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00779ABC);  // 00779AB6 call [0x0092261C]
    c.eax = R32(c.esp + 0x24u);  // 00779ABC mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 00779AC0 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 00779AC4 mov edx, [esp+0x2C]
    Push(c, c.edi);  // 00779AC8 push edi
    W32(c.esp + 0x40u, c.eax);  // 00779AC9 mov [esp+0x40], eax
    Push(c, 0x0u);  // 00779ACD push 0x00
    c.eax = c.esp + 0x38u;  // 00779ACF lea eax, [esp+0x38]
    W32(c.esp + 0x48u, c.ecx);  // 00779AD3 mov [esp+0x48], ecx
    Push(c, c.eax);  // 00779AD7 push eax
    c.ecx = c.esp + 0x48u;  // 00779AD8 lea ecx, [esp+0x48]
    W32(c.esp + 0x50u, c.edx);  // 00779ADC mov [esp+0x50], edx
    Push(c, c.ecx);  // 00779AE0 push ecx
    c.edx = c.esp + 0x64u;  // 00779AE1 lea edx, [esp+0x64]
    Push(c, c.edx);  // 00779AE5 push edx
    CallAt(c, R32(0x922414u), 0x00779AEC);  // 00779AE6 call [0x00922414]
    c.esp = c.esp + 0x28u;  // 00779AEC add esp, 0x28
    c.ecx = c.esp + 0x78u;  // 00779AEF lea ecx, [esp+0x78]
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 00779AF3 mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011D640, 0x00779AFD);  // 00779AF8 call 0x0011D640
    W32(c.esp + 0x78u, 0x64u);  // 00779AFD mov dword ptr [esp+0x78], 0x64
    c.eax = R32(0x922078u);  // 00779B05 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x6ECu);  // 00779B0A mov ecx, [eax+0x6EC]
    Push(c, c.ecx);  // 00779B10 push ecx
    CallAt(c, R32(0x922214u), 0x00779B17);  // 00779B11 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00779B17 add esp, 0x04
    if (c.eax != 0) {  // 00779B1C jz 0x00779B26
        W32(c.esp + 0x78u, 0xC8u);  // 00779B1E mov dword ptr [esp+0x78], 0xC8
    }
    c.edx = R32(0x92208Cu);  // 00779B26 mov edx, [0x0092208C]
    Push(c, c.edx);  // 00779B2C push edx
    c.eax = c.esp + 0x38u;  // 00779B2D lea eax, [esp+0x38]
    Push(c, c.eax);  // 00779B31 push eax
    CallAt(c, R32(0x922B20u), 0x00779B38);  // 00779B32 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00779B38 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 00779B3A mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 00779B3E mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00779B41 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00779B45 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 00779B48 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00779B4C push ecx
    c.edx = c.esp + 0x50u;  // 00779B4D lea edx, [esp+0x50]
    Push(c, c.edx);  // 00779B51 push edx
    W32(c.esp + 0x40u, c.eax);  // 00779B52 mov [esp+0x40], eax
    CallAt(c, R32(0x922268u), 0x00779B5C);  // 00779B56 call [0x00922268]
    { uint32_t ea = (uint32_t)(c.esp + 0x88u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00779B5C fild [esp+0x88]
    c.esp = c.esp + 0x10u;  // 00779B63 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00779B66 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00779B68 fstp st0
    if (da >= db) {  // 00779B6A jb 0x00779BE7
        Push(c, c.ecx);  // 00779B6C push ecx
        c.ecx = c.esp;  // 00779B6D mov ecx, esp
        W32(c.esp + 0x7Cu, c.esp);  // 00779B6F mov [esp+0x7C], esp
        Push(c, 0x922E90u);  // 00779B73 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x00779B7D);  // 00779B78 call 0x0011D5E0
        Push(c, c.ecx);  // 00779B7D push ecx
        c.eax = c.esp;  // 00779B7E mov eax, esp
        W32(c.eax, 0x1u);  // 00779B80 mov dword ptr [eax], 0x01
        W32(c.esp + 0x80u, c.esp);  // 00779B86 mov [esp+0x80], esp
        Push(c, c.ecx);  // 00779B8D push ecx
        c.eax = c.esp;  // 00779B8E mov eax, esp
        W32(c.eax, 0x0u);  // 00779B90 mov dword ptr [eax], 0x00
        W32(c.esp + 0x84u, c.esp);  // 00779B96 mov [esp+0x84], esp
        Push(c, c.ecx);  // 00779B9D push ecx
        c.eax = c.esp;  // 00779B9E mov eax, esp
        W32(c.eax, 0x1u);  // 00779BA0 mov dword ptr [eax], 0x01
        W32(c.esp + 0x88u, c.esp);  // 00779BA6 mov [esp+0x88], esp
        Push(c, c.ecx);  // 00779BAD push ecx
        c.eax = c.esp;  // 00779BAE mov eax, esp
        W32(c.eax, 0x1u);  // 00779BB0 mov dword ptr [eax], 0x01
        W32(c.esp + 0x8Cu, c.esp);  // 00779BB6 mov [esp+0x8C], esp
        Push(c, c.ecx);  // 00779BBD push ecx
        c.eax = c.esp;  // 00779BBE mov eax, esp
        W32(c.esp + 0x90u, c.esp);  // 00779BC0 mov [esp+0x90], esp
        Push(c, c.ecx);  // 00779BC7 push ecx
        W32(c.eax, 0x5u);  // 00779BC8 mov dword ptr [eax], 0x05
        c.ecx = R32(0x92208Cu);  // 00779BCE mov ecx, [0x0092208C]
        c.eax = c.esp;  // 00779BD4 mov eax, esp
        W32(c.esp + 0x94u, c.esp);  // 00779BD6 mov [esp+0x94], esp
        W32(c.eax, c.ecx);  // 00779BDD mov [eax], ecx
        CallAt(c, 0x00145000, 0x00779BE4);  // 00779BDF call 0x00145000
        c.esp = c.esp + 0x1Cu;  // 00779BE4 add esp, 0x1C
    }
    Push(c, c.edi);  // 00779BE7 push edi
    CallAt(c, 0x0011DB20, 0x00779BED);  // 00779BE8 call 0x0011DB20
    c.esi = c.eax;  // 00779BED mov esi, eax
    c.esp = c.esp + 0x4u;  // 00779BEF add esp, 0x04
    if (c.esi == 0) {  // 00779BF4 jnz 0x00779BFB
        c.esi = 0x922E94u;  // 00779BF6 mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 00779BFB push 0x2E267BEB
    c.ecx = c.esi;  // 00779C00 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00779C07);  // 00779C02 call 0x0011DB70
    if (c.eax == 0) {  // 00779C09 jnz 0x00779C18
        Push(c, c.eax);  // 00779C0B push eax
        Push(c, 0x2E267BEBu);  // 00779C0C push 0x2E267BEB
        c.ecx = c.esi;  // 00779C11 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00779C18);  // 00779C13 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 00779C18 mov edx, [eax]
    Push(c, c.edx);  // 00779C1A push edx
    c.eax = c.esp + 0x38u;  // 00779C1B lea eax, [esp+0x38]
    Push(c, c.eax);  // 00779C1F push eax
    CallAt(c, R32(0x922B20u), 0x00779C26);  // 00779C20 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00779C26 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 00779C28 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 00779C2C mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 00779C2F push 0x44834000
    c.ecx = c.esp + 0x34u;  // 00779C34 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00779C38 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00779C39 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 00779C3D mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 00779C40 push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 00779C45 push 0x3ECCCCCD
    W32(c.esp + 0x48u, c.eax);  // 00779C4A mov [esp+0x48], eax
    CallAt(c, R32(0x922444u), 0x00779C54);  // 00779C4E call [0x00922444]
    c.edx = c.esp + 0x4Cu;  // 00779C54 lea edx, [esp+0x4C]
    Push(c, c.edi);  // 00779C58 push edi
    Push(c, c.edx);  // 00779C59 push edx
    CallAt(c, R32(0x922BA0u), 0x00779C60);  // 00779C5A call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00779C60 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 00779C62 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 00779C66 mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 00779C69 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 00779C6D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 00779C70 lea ecx, [esp+0x30]
    Push(c, c.edi);  // 00779C74 push edi
    Push(c, c.ecx);  // 00779C75 push ecx
    W32(c.esp + 0x58u, c.eax);  // 00779C76 mov [esp+0x58], eax
    CallAt(c, R32(0x922B20u), 0x00779C80);  // 00779C7A call [0x00922B20]
    c.edx = R32(c.eax);  // 00779C80 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 00779C82 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 00779C86 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 00779C89 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 00779C8D mov edx, [eax+0x08]
    c.eax = R32(0x8CC8D8u);  // 00779C90 mov eax, [0x008CC8D8]
    Push(c, c.eax);  // 00779C95 push eax
    c.ecx = c.esp + 0x54u;  // 00779C96 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00779C9A push ecx
    W32(c.esp + 0x54u, c.edx);  // 00779C9B mov [esp+0x54], edx
    c.edx = c.esp + 0x4Cu;  // 00779C9F lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00779CA3 push edx
    Push(c, 0x54E3B2B6u);  // 00779CA4 push 0x54E3B2B6
    Push(c, c.edi);  // 00779CA9 push edi
    CallAt(c, R32(0x9224C0u), 0x00779CB0);  // 00779CAA call [0x009224C0]
    Push(c, 0x10u);  // 00779CB0 push 0x10
    CallAt(c, R32(0x922928u), 0x00779CB8);  // 00779CB2 call [0x00922928]
    c.esp = c.esp + 0x40u;  // 00779CB8 add esp, 0x40
    if (c.eax != 0) {  // 00779CBD jz 0x00779CD8
        W32(c.eax, 0x7F4B00u);  // 00779CBF mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x779800u);  // 00779CC5 mov dword ptr [eax+0x04], 0x779800
        W32(c.eax + 0x8u, c.edi);  // 00779CCC mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x32AA25u);  // 00779CCF mov dword ptr [eax+0x0C], 0x32AA25
        goto loc_00779CDA;  // 00779CD6 jmp 0x00779CDA
    }
    c.eax = 0u;  // 00779CD8 xor eax, eax
loc_00779CDA:
    Push(c, 0x0u);  // 00779CDA push 0x00
    Push(c, c.eax);  // 00779CDC push eax
    Push(c, c.edi);  // 00779CDD push edi
    Push(c, 0x0u);  // 00779CDE push 0x00
    Push(c, 0x0u);  // 00779CE0 push 0x00
    Push(c, 0x0u);  // 00779CE2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00779CEA);  // 00779CE4 call [0x0092216C]
    Push(c, 0x3F800000u);  // 00779CEA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00779CF4);  // 00779CEF call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00779CF4 add esp, 0x1C
    Push(c, 0x7FF3DCu);  // 00779CF7 push 0x7FF3DC
    c.ecx = c.esp + 0x10u;  // 00779CFC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00779D05);  // 00779D00 call 0x0011EB50
    Push(c, 0x0u);  // 00779D05 push 0x00
    Push(c, 0x0u);  // 00779D07 push 0x00
    Push(c, 0x0u);  // 00779D09 push 0x00
    c.eax = c.esp + 0x18u;  // 00779D0B lea eax, [esp+0x18]
    Push(c, c.eax);  // 00779D0F push eax
    Push(c, c.edi);  // 00779D10 push edi
    W8(c.esp + 0x80u, uint8_t(0x4u));  // 00779D11 mov byte ptr [esp+0x80], 0x04
    CallAt(c, R32(0x9221DCu), 0x00779D1F);  // 00779D19 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00779D1F add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00779D22 lea ecx, [esp+0x0C]
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 00779D26 mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011D640, 0x00779D30);  // 00779D2B call 0x0011D640
    c.esi = R32(c.esp + 0x74u);  // 00779D30 mov esi, [esp+0x74]
    c.ecx = c.esp + 0x60u;  // 00779D34 lea ecx, [esp+0x60]
    W8(c.esi, uint8_t(0x1u));  // 00779D38 mov byte ptr [esi], 0x01
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 00779D3B mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00779D48);  // 00779D43 call 0x0011D640
    c.eax = c.esi;  // 00779D48 mov eax, esi
    c.ecx = R32(c.esp + 0x64u);  // 00779D4A mov ecx, [esp+0x64]
    W32(c.fs_base, c.ecx);  // 00779D4E mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00779D55 pop edi
    c.esi = Pop(c);  // 00779D56 pop esi
    c.ebp = Pop(c);  // 00779D57 pop ebp
    c.esp = c.esp + 0x64u;  // 00779D58 add esp, 0x64
    return Ret(c);  // 00779D5B ret
loc_00779D5C:
    c.eax = R32(c.esp + 0x74u);  // 00779D5C mov eax, [esp+0x74]
    c.ecx = R32(c.esp + 0x64u);  // 00779D60 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00779D64 pop edi
    c.esi = Pop(c);  // 00779D65 pop esi
    W8(c.eax, uint8_t(0x0u));  // 00779D66 mov byte ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 00779D69 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00779D70 pop ebp
    c.esp = c.esp + 0x64u;  // 00779D71 add esp, 0x64
    return Ret(c);  // 00779D74 ret
}

// BroLvl_buchholz_WaitFrames_77D2D0 (0077D2D0): a piece of FUN_0077d260 (+0x70); the texts kill_kill_; calls ScrIface_Jump9E8, ScriptKeyTable_GetString, Scr_HashScriptString, BroLvl_buchholz_HashMapFindRecord, HashMap_Find_BUCHHOLZ, HashMap_Insert_BUCHHOLZ, Scr_WaitFrames, ScriptKeyTable_Find, KeyTable_Set, BroLvl_buchholz_SpawnAndFollowPath, ScriptString_FromText, ScriptString_Concat, ScriptString_Release, Scr_StartThread_ent_str_PROLOGUE; the script interface's 0x9221AC, 0x9221A4; an SEH frame
void BroLvl_buchholz_WaitFrames_77D2D0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0077D2D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0077D2D6 push 0xFFFFFFFF
    Push(c, 0x368DC2u);  // 0077D2D8 push 0x368DC2
    Push(c, c.eax);  // 0077D2DD push eax
    W32(c.fs_base, c.esp);  // 0077D2DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0077D2E5 sub esp, 0x14
    Push(c, c.ebp);  // 0077D2E8 push ebp
    c.ebp = R32(c.esp + 0x28u);  // 0077D2E9 mov ebp, [esp+0x28]
    Push(c, c.esi);  // 0077D2ED push esi
    Push(c, c.ebp);  // 0077D2EE push ebp
    CallAt(c, 0x0011DB20, 0x0077D2F4);  // 0077D2EF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0077D2F4 add esp, 0x04
    if (c.eax == 0) {  // 0077D2F9 jnz 0x0077D300
        c.eax = 0x922E94u;  // 0077D2FB mov eax, 0x922E94
    }
    Push(c, 0xFE0595E6u);  // 0077D300 push 0xFE0595E6
    c.ecx = c.eax;  // 0077D305 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0077D30C);  // 0077D307 call 0x00458DA0
    Push(c, c.eax);  // 0077D30C push eax
    c.eax = c.esp + 0x30u;  // 0077D30D lea eax, [esp+0x30]
    Push(c, c.eax);  // 0077D311 push eax
    CallAt(c, 0x0011D8B0, 0x0077D317);  // 0077D312 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 0077D317 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0077D31A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0077D31E push ecx
    c.ecx = R32(0x922078u);  // 0077D31F mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x938u;  // 0077D325 add ecx, 0x938
    CallAt(c, 0x0078E420, 0x0077D330);  // 0077D32B call 0x0078E420
    c.ecx = R32(0x922078u);  // 0077D330 mov ecx, [0x00922078]
    c.eax = R32(c.eax);  // 0077D336 mov eax, [eax]
    c.edx = c.esp + 0x2Cu;  // 0077D338 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0077D33C push edx
    c.ecx = c.ecx + 0x938u;  // 0077D33D add ecx, 0x938
    c.esi = c.eax - 0x1u;  // 0077D343 lea esi, [eax-0x01]
    CallAt(c, 0x0078E420, 0x0077D34B);  // 0077D346 call 0x0078E420
    W32(c.eax, c.esi);  // 0077D34B mov [eax], esi
    c.eax = R32(0x922078u);  // 0077D34D mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077D354 jz 0x0077D35B
        c.esi = c.eax + 0x4u;  // 0077D356 lea esi, [eax+0x04]
        goto loc_0077D35D;  // 0077D359 jmp 0x0077D35D
    }
    c.esi = 0u;  // 0077D35B xor esi, esi
loc_0077D35D:
    Push(c, c.ebp);  // 0077D35D push ebp
    CallAt(c, 0x0011DB20, 0x0077D363);  // 0077D35E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0077D363 add esp, 0x04
    if (c.eax == 0) {  // 0077D368 jnz 0x0077D36F
        c.eax = 0x922E94u;  // 0077D36A mov eax, 0x922E94
    }
    Push(c, 0xFE0595E6u);  // 0077D36F push 0xFE0595E6
    c.ecx = c.eax;  // 0077D374 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0077D37B);  // 0077D376 call 0x00458DA0
    c.ecx = R32(c.esi);  // 0077D37B mov ecx, [esi]
    Push(c, c.eax);  // 0077D37D push eax
    Push(c, 0xF8736681u);  // 0077D37E push 0xF8736681
    Push(c, c.ecx);  // 0077D383 push ecx
    CallAt(c, R32(0x9221ACu), 0x0077D38A);  // 0077D384 call [0x009221AC]
    c.ecx = R32(0x922078u);  // 0077D38A mov ecx, [0x00922078]
    c.esp = c.esp + 0xCu;  // 0077D390 add esp, 0x0C
    c.eax = c.esp + 0x2Cu;  // 0077D393 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0077D397 push eax
    c.ecx = c.ecx + 0x938u;  // 0077D398 add ecx, 0x938
    W32(c.esp + 0xCu, 0xF8736681u);  // 0077D39E mov dword ptr [esp+0x0C], 0xF8736681
    CallAt(c, 0x0078E420, 0x0077D3AB);  // 0077D3A6 call 0x0078E420
    c.esi = c.eax;  // 0077D3AB mov esi, eax
    c.ecx = c.esp + 0x8u;  // 0077D3AD lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0077D3B1 push ecx
    c.edx = c.esp + 0x10u;  // 0077D3B2 lea edx, [esp+0x10]
    c.esi = c.esi + 0xCu;  // 0077D3B6 add esi, 0x0C
    Push(c, c.edx);  // 0077D3B9 push edx
    c.ecx = c.esi;  // 0077D3BA mov ecx, esi
    CallAt(c, 0x0078B600, 0x0077D3C1);  // 0077D3BC call 0x0078B600
    c.eax = R32(c.esi + 0x8u);  // 0077D3C1 mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0xCu);  // 0077D3C4 mov ecx, [esp+0x0C]
    if (c.ecx == c.eax) {  // 0077D3CA jnz 0x0077D3EF
        c.eax = c.esp + 0x14u;  // 0077D3CC lea eax, [esp+0x14]
        Push(c, c.eax);  // 0077D3D0 push eax
        c.ecx = c.esp + 0x10u;  // 0077D3D1 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0077D3D5 push ecx
        c.ecx = c.esi;  // 0077D3D6 mov ecx, esi
        W32(c.esp + 0x1Cu, 0xF8736681u);  // 0077D3D8 mov dword ptr [esp+0x1C], 0xF8736681
        W32(c.esp + 0x20u, 0x0u);  // 0077D3E0 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x0078CBA0, 0x0077D3ED);  // 0077D3E8 call 0x0078CBA0
        c.ecx = R32(c.eax);  // 0077D3ED mov ecx, [eax]
    }
    c.ecx = R32(c.ecx + 0xCu);  // 0077D3EF mov ecx, [ecx+0x0C]
    if (c.ecx != 0) {  // 0077D3F4 jz 0x0077D40B
        Push(c, c.ecx);  // 0077D3F6 push ecx
        c.eax = c.esp;  // 0077D3F7 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0077D3F9 mov [esp+0x10], esp
        W32(c.eax, c.ebp);  // 0077D3FD mov [eax], ebp
        CallAt(c, c.ecx, 0x0077D401);  // 0077D3FF call ecx
        Push(c, 0x0u);  // 0077D401 push 0x00
        CallAt(c, 0x0011E540, 0x0077D408);  // 0077D403 call 0x0011E540
        c.esp = c.esp + 0x8u;  // 0077D408 add esp, 0x08
    }
    Push(c, c.ebp);  // 0077D40B push ebp
    CallAt(c, 0x0011DB20, 0x0077D411);  // 0077D40C call 0x0011DB20
    c.esi = c.eax;  // 0077D411 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0077D413 add esp, 0x04
    if (c.esi == 0) {  // 0077D418 jnz 0x0077D41F
        c.esi = 0x922E94u;  // 0077D41A mov esi, 0x922E94
    }
    Push(c, 0xF0525EDu);  // 0077D41F push 0xF0525ED
    c.ecx = c.esi;  // 0077D424 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0077D42B);  // 0077D426 call 0x0011DB70
    if (c.eax == 0) {  // 0077D42D jnz 0x0077D44A
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0077D42F mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.edx & 0xFF)));  // 0077D435 mov byte ptr [esp+0x0C], dl
        c.eax = R32(c.esp + 0xCu);  // 0077D439 mov eax, [esp+0x0C]
        Push(c, c.eax);  // 0077D43D push eax
        Push(c, 0xF0525EDu);  // 0077D43E push 0xF0525ED
        c.ecx = c.esi;  // 0077D443 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0077D44A);  // 0077D445 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 0077D44D jz 0x0077D4DA
        Push(c, c.ebp);  // 0077D453 push ebp
        CallAt(c, 0x0011DB20, 0x0077D459);  // 0077D454 call 0x0011DB20
        c.esi = c.eax;  // 0077D459 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0077D45B add esp, 0x04
        if (c.esi == 0) {  // 0077D460 jnz 0x0077D467
            c.esi = 0x922E94u;  // 0077D462 mov esi, 0x922E94
        }
        Push(c, 0xC80D9FF0u);  // 0077D467 push 0xC80D9FF0
        c.ecx = c.esi;  // 0077D46C mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0077D473);  // 0077D46E call 0x0011DB70
        if (c.eax == 0) {  // 0077D475 jnz 0x0077D489
            c.eax = R32(0x922EC0u);  // 0077D477 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0077D47C push eax
            Push(c, 0xC80D9FF0u);  // 0077D47D push 0xC80D9FF0
            c.ecx = c.esi;  // 0077D482 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0077D489);  // 0077D484 call 0x0011EA10
        }
        c.ecx = R32(c.eax);  // 0077D489 mov ecx, [eax]
        Push(c, c.ecx);  // 0077D48B push ecx
        Push(c, c.ebp);  // 0077D48C push ebp
        CallAt(c, 0x0011DB20, 0x0077D492);  // 0077D48D call 0x0011DB20
        c.esi = c.eax;  // 0077D492 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0077D494 add esp, 0x04
        if (c.esi == 0) {  // 0077D499 jnz 0x0077D4A0
            c.esi = 0x922E94u;  // 0077D49B mov esi, 0x922E94
        }
        Push(c, 0x262A34CEu);  // 0077D4A0 push 0x262A34CE
        c.ecx = c.esi;  // 0077D4A5 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0077D4AC);  // 0077D4A7 call 0x0011DB70
        if (c.eax == 0) {  // 0077D4AE jnz 0x0077D4BD
            Push(c, c.eax);  // 0077D4B0 push eax
            Push(c, 0x262A34CEu);  // 0077D4B1 push 0x262A34CE
            c.ecx = c.esi;  // 0077D4B6 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0077D4BD);  // 0077D4B8 call 0x0011EA10
        }
        c.edx = R32(c.eax);  // 0077D4BD mov edx, [eax]
        Push(c, c.ecx);  // 0077D4BF push ecx
        c.ecx = c.esp;  // 0077D4C0 mov ecx, esp
        W32(c.ecx, c.edx);  // 0077D4C2 mov [ecx], edx
        c.eax = R32(c.esp + 0x34u);  // 0077D4C4 mov eax, [esp+0x34]
        W32(c.esp + 0x14u, c.esp);  // 0077D4C8 mov [esp+0x14], esp
        Push(c, c.eax);  // 0077D4CC push eax
        c.ecx = c.esp + 0x14u;  // 0077D4CD lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0077D4D1 push ecx
        CallAt(c, 0x0077D970, 0x0077D4D7);  // 0077D4D2 call 0x0077D970
        c.esp = c.esp + 0x10u;  // 0077D4D7 add esp, 0x10
    }
    c.ecx = R32(0x922078u);  // 0077D4DA mov ecx, [0x00922078]
    c.edx = c.esp + 0x2Cu;  // 0077D4E0 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0077D4E4 push edx
    c.ecx = c.ecx + 0x938u;  // 0077D4E5 add ecx, 0x938
    CallAt(c, 0x0078E420, 0x0077D4F0);  // 0077D4EB call 0x0078E420
    if (R32(c.eax) != 0x0u) goto loc_0077D624;  // 0077D4F3 jnz 0x0077D624
    c.eax = R32(0x922078u);  // 0077D4F9 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077D500 jz 0x0077D507
        c.esi = c.eax + 0x4u;  // 0077D502 lea esi, [eax+0x04]
        goto loc_0077D509;  // 0077D505 jmp 0x0077D509
    }
    c.esi = 0u;  // 0077D507 xor esi, esi
loc_0077D509:
    Push(c, c.ebp);  // 0077D509 push ebp
    CallAt(c, 0x0011DB20, 0x0077D50F);  // 0077D50A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0077D50F add esp, 0x04
    if (c.eax == 0) {  // 0077D514 jnz 0x0077D51B
        c.eax = 0x922E94u;  // 0077D516 mov eax, 0x922E94
    }
    Push(c, 0xFE0595E6u);  // 0077D51B push 0xFE0595E6
    c.ecx = c.eax;  // 0077D520 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0077D527);  // 0077D522 call 0x00458DA0
    c.ecx = R32(c.esi);  // 0077D527 mov ecx, [esi]
    Push(c, c.eax);  // 0077D529 push eax
    Push(c, 0xB9E1265Cu);  // 0077D52A push 0xB9E1265C
    Push(c, c.ecx);  // 0077D52F push ecx
    CallAt(c, R32(0x9221ACu), 0x0077D536);  // 0077D530 call [0x009221AC]
    c.esp = c.esp + 0xCu;  // 0077D536 add esp, 0x0C
    Push(c, 0x8211FCu);  // 0077D539 push 0x8211FC
    c.ecx = c.esp + 0xCu;  // 0077D53E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0077D547);  // 0077D542 call 0x0011EB50
    c.eax = R32(0x922078u);  // 0077D547 mov eax, [0x00922078]
    ua = c.eax;
    W32(c.esp + 0x24u, 0x0u);  // 0077D54E mov dword ptr [esp+0x24], 0x00
    if (ua != 0) {  // 0077D556 jz 0x0077D55D
        c.esi = c.eax + 0x4u;  // 0077D558 lea esi, [eax+0x04]
        goto loc_0077D55F;  // 0077D55B jmp 0x0077D55F
    }
    c.esi = 0u;  // 0077D55D xor esi, esi
loc_0077D55F:
    Push(c, c.ebp);  // 0077D55F push ebp
    CallAt(c, 0x0011DB20, 0x0077D565);  // 0077D560 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0077D565 add esp, 0x04
    if (c.eax == 0) {  // 0077D56A jnz 0x0077D571
        c.eax = 0x922E94u;  // 0077D56C mov eax, 0x922E94
    }
    Push(c, 0xFE0595E6u);  // 0077D571 push 0xFE0595E6
    c.ecx = c.eax;  // 0077D576 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0077D57D);  // 0077D578 call 0x00458DA0
    Push(c, c.eax);  // 0077D57D push eax
    c.eax = c.esp + 0xCu;  // 0077D57E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0077D582 push eax
    c.ecx = c.esp + 0x14u;  // 0077D583 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077D587 push ecx
    CallAt(c, 0x0011E340, 0x0077D58D);  // 0077D588 call 0x0011E340
    Push(c, c.eax);  // 0077D58D push eax
    c.edx = c.esp + 0x24u;  // 0077D58E lea edx, [esp+0x24]
    Push(c, c.edx);  // 0077D592 push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0077D593 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D8B0, 0x0077D59D);  // 0077D598 call 0x0011D8B0
    c.eax = R32(c.eax);  // 0077D59D mov eax, [eax]
    c.ecx = R32(c.esi);  // 0077D59F mov ecx, [esi]
    Push(c, c.eax);  // 0077D5A1 push eax
    Push(c, c.ecx);  // 0077D5A2 push ecx
    CallAt(c, R32(0x9221A4u), 0x0077D5A9);  // 0077D5A3 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 0077D5A9 add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 0077D5AC lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0077D5B0 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0077D5BA);  // 0077D5B5 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0077D5BA lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0077D5BE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077D5CB);  // 0077D5C6 call 0x0011D640
    Push(c, 0x0u);  // 0077D5CB push 0x00
    CallAt(c, 0x0011E540, 0x0077D5D2);  // 0077D5CD call 0x0011E540
    c.eax = R32(0x922078u);  // 0077D5D2 mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 0077D5D7 add esp, 0x04
    if (c.eax != 0) {  // 0077D5DC jz 0x0077D5E3
        c.esi = c.eax + 0x4u;  // 0077D5DE lea esi, [eax+0x04]
        goto loc_0077D5E5;  // 0077D5E1 jmp 0x0077D5E5
    }
    c.esi = 0u;  // 0077D5E3 xor esi, esi
loc_0077D5E5:
    Push(c, c.ebp);  // 0077D5E5 push ebp
    CallAt(c, 0x0011DB20, 0x0077D5EB);  // 0077D5E6 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0077D5EB add esp, 0x04
    if (c.eax == 0) {  // 0077D5F0 jnz 0x0077D5F7
        c.eax = 0x922E94u;  // 0077D5F2 mov eax, 0x922E94
    }
    Push(c, 0xFE0595E6u);  // 0077D5F7 push 0xFE0595E6
    c.ecx = c.eax;  // 0077D5FC mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0077D603);  // 0077D5FE call 0x00458DA0
    Push(c, c.eax);  // 0077D603 push eax
    Push(c, c.ecx);  // 0077D604 push ecx
    c.ecx = R32(c.esi);  // 0077D605 mov ecx, [esi]
    c.eax = c.esp;  // 0077D607 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0077D609 mov [esp+0x1C], esp
    Push(c, 0x77B060u);  // 0077D60D push 0x77B060
    Push(c, 0x0u);  // 0077D612 push 0x00
    Push(c, 0x0u);  // 0077D614 push 0x00
    Push(c, 0x0u);  // 0077D616 push 0x00
    Push(c, 0x0u);  // 0077D618 push 0x00
    W32(c.eax, c.ecx);  // 0077D61A mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0077D621);  // 0077D61C call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0077D621 add esp, 0x1C
loc_0077D624:
    c.ecx = R32(c.esp + 0x1Cu);  // 0077D624 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 0077D628 pop esi
    W32(c.fs_base, c.ecx);  // 0077D629 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0077D630 pop ebp
    c.esp = c.esp + 0x20u;  // 0077D631 add esp, 0x20
    return Ret(c);  // 0077D634 ret
}

// BroLvl_buchholz_PlayerAhead_WaitLoop_780F90 (00780F90): the texts buchholz_event4::PlayerAhead, ev4_panzerguys, ev4_final_wave_guys, axis, Pschreck_Fire, rocket_generic; calls Scr_HashName, ScriptString_FromText, BroLvl_buchholz_SpawnPathFollowersCall_1, Scr_Free, ScriptString_Release, DynArray_Resize, Scr_Wait; the script interface's 0x9221C0, 0x9223D0, 0x922C5C, 0x922D74, 0x9221DC, 0x922B90, 0x922558; a loop; an SEH frame
void BroLvl_buchholz_PlayerAhead_WaitLoop_780F90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00780F90 push 0xFFFFFFFF
    Push(c, 0x36906Fu);  // 00780F92 push 0x36906F
    c.eax = R32(c.fs_base);  // 00780F97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00780F9D push eax
    W32(c.fs_base, c.esp);  // 00780F9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00780FA5 sub esp, 0x28
    Push(c, c.ebx);  // 00780FA8 push ebx
    Push(c, c.ebp);  // 00780FA9 push ebp
    Push(c, c.esi);  // 00780FAA push esi
    Push(c, c.edi);  // 00780FAB push edi
    c.eax = c.esp + 0x10u;  // 00780FAC lea eax, [esp+0x10]
    Push(c, 0x8219F8u);  // 00780FB0 push 0x8219F8
    Push(c, c.eax);  // 00780FB5 push eax
    CallAt(c, 0x0011D890, 0x00780FBB);  // 00780FB6 call 0x0011D890
    c.eax = R32(c.eax);  // 00780FBB mov eax, [eax]
    c.ecx = R32(c.esp + 0x50u);  // 00780FBD mov ecx, [esp+0x50]
    Push(c, c.eax);  // 00780FC1 push eax
    Push(c, 0xE2A210CFu);  // 00780FC2 push 0xE2A210CF
    Push(c, c.ecx);  // 00780FC7 push ecx
    CallAt(c, R32(0x9221C0u), 0x00780FCE);  // 00780FC8 call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 00780FCE add esp, 0x10
    W32(c.esp + 0x14u, c.esp);  // 00780FD1 mov [esp+0x14], esp
    c.eax = c.esp;  // 00780FD5 mov eax, esp
    Push(c, c.ecx);  // 00780FD7 push ecx
    c.ecx = c.esp;  // 00780FD8 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00780FDA mov [esp+0x18], esp
    Push(c, 0x8219E8u);  // 00780FDE push 0x8219E8
    W32(c.eax, 0x2u);  // 00780FE3 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x00780FEE);  // 00780FE9 call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 00780FEE lea edx, [esp+0x34]
    Push(c, c.edx);  // 00780FF2 push edx
    CallAt(c, 0x0077F700, 0x00780FF8);  // 00780FF3 call 0x0077F700
    c.eax = R32(c.esp + 0x38u);  // 00780FF8 mov eax, [esp+0x38]
    c.ebx = 0u;  // 00780FFC xor ebx, ebx
    c.esp = c.esp + 0xCu;  // 00780FFE add esp, 0x0C
    if (c.eax != c.ebx) {  // 00781003 jz 0x0078100E
        Push(c, c.eax);  // 00781005 push eax
        CallAt(c, 0x002F5E10, 0x0078100B);  // 00781006 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078100B add esp, 0x04
    }
    Push(c, c.ecx);  // 0078100E push ecx
    W32(c.esp + 0x14u, c.esp);  // 0078100F mov [esp+0x14], esp
    c.eax = c.esp;  // 00781013 mov eax, esp
    Push(c, c.ecx);  // 00781015 push ecx
    c.ecx = c.esp;  // 00781016 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00781018 mov [esp+0x18], esp
    Push(c, 0x8219D4u);  // 0078101C push 0x8219D4
    W32(c.eax, 0x2u);  // 00781021 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0078102C);  // 00781027 call 0x0011EB50
    c.eax = c.esp + 0x34u;  // 0078102C lea eax, [esp+0x34]
    Push(c, c.eax);  // 00781030 push eax
    CallAt(c, 0x0077F700, 0x00781036);  // 00781031 call 0x0077F700
    c.eax = R32(c.esp + 0x38u);  // 00781036 mov eax, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 0078103A add esp, 0x0C
    if (c.eax != c.ebx) {  // 0078103F jz 0x0078104A
        Push(c, c.eax);  // 00781041 push eax
        CallAt(c, 0x002F5E10, 0x00781047);  // 00781042 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00781047 add esp, 0x04
    }
    W32(c.esp + 0x14u, c.ebx);  // 0078104A mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0078104E mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00781052 mov [esp+0x1C], ebx
    Push(c, 0x83208Cu);  // 00781056 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 0078105B lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebx);  // 0078105F mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x00781068);  // 00781063 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00781068 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0078106C push ecx
    c.edx = c.esp + 0x18u;  // 0078106D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00781071 push edx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00781072 mov byte ptr [esp+0x48], 0x01
    CallAt(c, R32(0x9223D0u), 0x0078107D);  // 00781077 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0078107D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00781080 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00781084 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0078108D);  // 00781088 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0078108D mov ecx, [esp+0x1C]
    c.eax = 0u;  // 00781091 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00781095 setnle al
    if (c.eax == c.ebx) goto loc_00781132;  // 0078109A jz 0x00781132
    c.edi = 0u;  // 007810A0 xor edi, edi
    c.esi = 0x1u;  // 007810A2 mov esi, 0x01
loc_007810A7:
    c.ebp = c.esi - 0x1u;  // 007810A7 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 007810AC jnb 0x007810B6
        c.eax = R32(c.esp + 0x14u);  // 007810AE mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 007810B2 add eax, edi
        goto loc_007810CB;  // 007810B4 jmp 0x007810CB
    }
    c.ecx = c.esi + 0x3u;  // 007810B6 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 007810B9 push ecx
    Push(c, c.esi);  // 007810BA push esi
    c.ecx = c.esp + 0x1Cu;  // 007810BB lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x007810C4);  // 007810BF call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 007810C4 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 007810C8 lea eax, [edi+edx*1]
loc_007810CB:
    c.eax = R32(c.eax);  // 007810CB mov eax, [eax]
    Push(c, 0x3F800000u);  // 007810CD push 0x3F800000
    Push(c, c.eax);  // 007810D2 push eax
    CallAt(c, R32(0x922C5Cu), 0x007810D9);  // 007810D3 call [0x00922C5C]
    c.eax = R32(c.esp + 0x24u);  // 007810D9 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 007810DD add esp, 0x08
    if (c.ebp < c.eax) {  // 007810E2 jnb 0x007810EC
        c.ecx = R32(c.esp + 0x14u);  // 007810E4 mov ecx, [esp+0x14]
        c.ecx = c.ecx + c.edi;  // 007810E8 add ecx, edi
        goto loc_00781101;  // 007810EA jmp 0x00781101
    }
    c.edx = c.esi + 0x3u;  // 007810EC lea edx, [esi+0x03]
    Push(c, c.edx);  // 007810EF push edx
    Push(c, c.esi);  // 007810F0 push esi
    c.ecx = c.esp + 0x1Cu;  // 007810F1 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x007810FA);  // 007810F5 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 007810FA mov eax, [esp+0x14]
    c.ecx = c.edi + c.eax * 1;  // 007810FE lea ecx, [edi+eax*1]
loc_00781101:
    c.edx = R32(0x92208Cu);  // 00781101 mov edx, [0x0092208C]
    Push(c, c.ecx);  // 00781107 push ecx
    c.eax = c.esp;  // 00781108 mov eax, esp
    W32(c.eax, c.edx);  // 0078110A mov [eax], edx
    c.eax = R32(c.ecx);  // 0078110C mov eax, [ecx]
    Push(c, c.eax);  // 0078110E push eax
    CallAt(c, R32(0x922D74u), 0x00781115);  // 0078110F call [0x00922D74]
    c.ecx = R32(c.esp + 0x24u);  // 00781115 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00781119 add esp, 0x08
    c.esi = c.esi + 1u;  // 0078111C inc esi
    c.eax = 0u;  // 0078111D xor eax, eax
    c.edi = c.edi + 0x4u;  // 0078111F add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00781122 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00781127 setl al
    if (c.eax != c.ebx) goto loc_007810A7;  // 0078112C jnz 0x007810A7
loc_00781132:
    c.ecx = R32(0x922078u);  // 00781132 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x924u);  // 00781138 mov eax, [ecx+0x924]
    c.edx = 0u;  // 0078113E xor edx, edx
    c.esi = 0u;  // 00781140 xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00781144 setnle dl
    c.eax = c.edx;  // 00781147 mov eax, edx
    if (c.eax == c.ebx) goto loc_007811A2;  // 0078114B jz 0x007811A2
    c.ecx = c.ecx;  // 0078114D lea ecx, [ecx]
loc_00781150:
    c.eax = R32(c.ecx + 0x924u);  // 00781150 mov eax, [ecx+0x924]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x91Cu;  // 00781158 lea edi, [ecx+0x91C]
    if (ua < ub) {  // 0078115E jnb 0x00781167
        c.eax = R32(c.edi);  // 00781160 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 00781162 lea eax, [eax+esi*4]
        goto loc_0078117B;  // 00781165 jmp 0x0078117B
    }
    c.eax = c.esi + 0x1u;  // 00781167 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0078116A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0078116D push ecx
    Push(c, c.eax);  // 0078116E push eax
    c.ecx = c.edi;  // 0078116F mov ecx, edi
    CallAt(c, 0x00015A90, 0x00781176);  // 00781171 call 0x00015A90
    c.edx = R32(c.edi);  // 00781176 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00781178 lea eax, [edx+esi*4]
loc_0078117B:
    c.eax = R32(c.eax);  // 0078117B mov eax, [eax]
    Push(c, c.ebx);  // 0078117D push ebx
    Push(c, c.eax);  // 0078117E push eax
    CallAt(c, R32(0x922C5Cu), 0x00781185);  // 0078117F call [0x00922C5C]
    c.ecx = R32(0x922078u);  // 00781185 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x924u);  // 0078118B mov eax, [ecx+0x924]
    c.esp = c.esp + 0x8u;  // 00781191 add esp, 0x08
    c.edx = 0u;  // 00781194 xor edx, edx
    c.esi = c.esi + 1u;  // 00781196 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00781199 setl dl
    c.eax = c.edx;  // 0078119C mov eax, edx
    if (c.eax != c.ebx) goto loc_00781150;  // 007811A0 jnz 0x00781150
loc_007811A2:
    Push(c, 0x3FC00000u);  // 007811A2 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x007811AC);  // 007811A7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007811AC add esp, 0x04
    Push(c, 0x8219C4u);  // 007811AF push 0x8219C4
    c.ecx = c.esp + 0x14u;  // 007811B4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007811BD);  // 007811B8 call 0x0011EB50
    c.ecx = R32(0x92208Cu);  // 007811BD mov ecx, [0x0092208C]
    Push(c, c.ebx);  // 007811C3 push ebx
    Push(c, c.ebx);  // 007811C4 push ebx
    Push(c, c.ebx);  // 007811C5 push ebx
    c.eax = c.esp + 0x1Cu;  // 007811C6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007811CA push eax
    Push(c, c.ecx);  // 007811CB push ecx
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 007811CC mov byte ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221DCu), 0x007811D7);  // 007811D1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007811D7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007811DA lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 007811DE mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x007811E7);  // 007811E2 call 0x0011D640
    Push(c, 0x3FC00000u);  // 007811E7 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x007811F1);  // 007811EC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007811F1 add esp, 0x04
    Push(c, 0x815DC0u);  // 007811F4 push 0x815DC0
    c.ecx = c.esp + 0x14u;  // 007811F9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00781202);  // 007811FD call 0x0011EB50
    c.eax = R32(0x92208Cu);  // 00781202 mov eax, [0x0092208C]
    Push(c, c.ebx);  // 00781207 push ebx
    Push(c, c.ebx);  // 00781208 push ebx
    Push(c, c.ebx);  // 00781209 push ebx
    c.edx = c.esp + 0x1Cu;  // 0078120A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0078120E push edx
    Push(c, c.eax);  // 0078120F push eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 00781210 mov byte ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9221DCu), 0x0078121B);  // 00781215 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0078121B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0078121E lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00781222 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0078122B);  // 00781226 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 0078122B movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(0x92208Cu);  // 00781233 mov ecx, [0x0092208C]
    Push(c, c.ecx);  // 00781239 push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0078123A movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00781240 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00781246 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922B90u), 0x00781252);  // 0078124C call [0x00922B90]
    c.edx = c.eax + c.eax * 1;  // 00781252 lea edx, [eax+eax*1]
    W32(c.esp + 0x14u, c.edx);  // 00781255 mov [esp+0x14], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00781259 fild [esp+0x14]
    c.edx = R32(0x92208Cu);  // 0078125D mov edx, [0x0092208C]
    c.eax = c.esp + 0x24u;  // 00781263 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00781267 push eax
    FstpF(c, c.esp + 0x18u);  // 00781268 fstp [esp+0x18]
    c.ecx = R32(c.esp + 0x18u);  // 0078126C mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 00781270 push ecx
    Push(c, c.edx);  // 00781271 push edx
    CallAt(c, R32(0x922558u), 0x00781278);  // 00781272 call [0x00922558]
    c.eax = R32(c.esp + 0x24u);  // 00781278 mov eax, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0078127C add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00781281 mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 00781289 jz 0x00781294
        Push(c, c.eax);  // 0078128B push eax
        CallAt(c, 0x002F5E10, 0x00781291);  // 0078128C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00781291 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 00781294 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 00781298 pop edi
    c.esi = Pop(c);  // 00781299 pop esi
    c.ebp = Pop(c);  // 0078129A pop ebp
    W32(c.fs_base, c.ecx);  // 0078129B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007812A2 pop ebx
    c.esp = c.esp + 0x34u;  // 007812A3 add esp, 0x34
    return Ret(c);  // 007812A6 ret
}

// BroLvl_buchholz_CheckpointEvent4_WaitOnObject_7869B0 (007869B0): the texts buchholz_zone04, targetname, md_325, barnes636, chkpnt_event4; calls BroLvl_buchholz_AddObjectiveC, FUN_00769cd0, ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_buchholz_GetEntArray; the script interface's 0x922494, 0x922928, 0x92216C, 0x9221D0, 0x922320; an SEH frame
void BroLvl_buchholz_CheckpointEvent4_WaitOnObject_7869B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007869B0 push 0xFFFFFFFF
    Push(c, 0x369417u);  // 007869B2 push 0x369417
    c.eax = R32(c.fs_base);  // 007869B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007869BD push eax
    W32(c.fs_base, c.esp);  // 007869BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 007869C5 sub esp, 0x24
    c.edx = R32(0x922EC4u);  // 007869C8 mov edx, [0x00922EC4]
    Push(c, c.ebx);  // 007869CE push ebx
    Push(c, c.ebp);  // 007869CF push ebp
    Push(c, c.esi);  // 007869D0 push esi
    Push(c, c.edi);  // 007869D1 push edi
    c.esp = c.esp - 0xCu;  // 007869D2 sub esp, 0x0C
    c.ecx = c.esp;  // 007869D5 mov ecx, esp
    W32(c.ecx, c.edx);  // 007869D7 mov [ecx], edx
    c.edx = R32(0x922EC8u);  // 007869D9 mov edx, [0x00922EC8]
    W32(c.ecx + 0x4u, c.edx);  // 007869DF mov [ecx+0x04], edx
    c.edx = R32(0x922ECCu);  // 007869E2 mov edx, [0x00922ECC]
    Push(c, c.ecx);  // 007869E8 push ecx
    c.eax = 0x4u;  // 007869E9 mov eax, 0x04
    W32(c.ecx + 0x8u, c.edx);  // 007869EE mov [ecx+0x08], edx
    c.ecx = c.esp;  // 007869F1 mov ecx, esp
    Push(c, c.eax);  // 007869F3 push eax
    W8(c.ecx, uint8_t(0x1u));  // 007869F4 mov byte ptr [ecx], 0x01
    CallAt(c, 0x007792A0, 0x007869FC);  // 007869F7 call 0x007792A0
    LoadSS(c, 0, R32(0x821FA0u));  // 007869FC movss xmm0, dword ptr [0x00821FA0]
    c.eax = R32(0x922078u);  // 00786A04 mov eax, [0x00922078]
    LoadSS(c, 1, R32(0x83EC84u));  // 00786A09 movss xmm1, dword ptr [0x0083EC84]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00786A11 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x821F9Cu));  // 00786A17 movss xmm0, dword ptr [0x00821F9C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00786A1F movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 00786A25 movss xmm0, dword ptr [0x0083ECD8]
    c.ebx = 0u;  // 00786A2D xor ebx, ebx
    c.esp = c.esp + 0x14u;  // 00786A2F add esp, 0x14
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00786A34 movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 00786A3A xorps xmm0, xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00786A3D movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00786A43 movss [esp+0x20], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00786A49 movss [esp+0x24], xmm0
    if (ua != ub) {  // 00786A4F jz 0x00786A56
        c.ecx = c.eax + 0x4u;  // 00786A51 lea ecx, [eax+0x04]
        goto loc_00786A58;  // 00786A54 jmp 0x00786A58
    }
    c.ecx = 0u;  // 00786A56 xor ecx, ecx
loc_00786A58:
    c.esp = c.esp - 0xCu;  // 00786A58 sub esp, 0x0C
    c.eax = c.esp;  // 00786A5B mov eax, esp
    W32(c.eax, c.ebx);  // 00786A5D mov [eax], ebx
    W32(c.eax + 0x4u, c.ebx);  // 00786A5F mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebx);  // 00786A62 mov [eax+0x08], ebx
    c.eax = 0u;  // 00786A65 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00786A67 mov al, byte ptr [0x00922ED0]
    W32(c.esp + 0x20u, c.esp);  // 00786A6C mov [esp+0x20], esp
    Push(c, c.eax);  // 00786A70 push eax
    c.eax = R32(c.esp + 0x2Cu);  // 00786A71 mov eax, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 00786A75 sub esp, 0x0C
    c.edx = c.esp;  // 00786A78 mov edx, esp
    W32(c.edx, c.eax);  // 00786A7A mov [edx], eax
    c.eax = R32(c.esp + 0x3Cu);  // 00786A7C mov eax, [esp+0x3C]
    W32(c.edx + 0x4u, c.eax);  // 00786A80 mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x40u);  // 00786A83 mov eax, [esp+0x40]
    W32(c.edx + 0x8u, c.eax);  // 00786A87 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x44u);  // 00786A8A mov eax, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 00786A8E sub esp, 0x0C
    c.edx = c.esp;  // 00786A91 mov edx, esp
    W32(c.edx, c.eax);  // 00786A93 mov [edx], eax
    c.eax = R32(c.esp + 0x54u);  // 00786A95 mov eax, [esp+0x54]
    W32(c.edx + 0x4u, c.eax);  // 00786A99 mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x58u);  // 00786A9C mov eax, [esp+0x58]
    Push(c, c.ecx);  // 00786AA0 push ecx
    c.ecx = R32(c.ecx);  // 00786AA1 mov ecx, [ecx]
    W32(c.edx + 0x8u, c.eax);  // 00786AA3 mov [edx+0x08], eax
    c.eax = c.esp;  // 00786AA6 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00786AA8 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 00786AAC mov [eax], ecx
    CallAt(c, 0x00769CD0, 0x00786AB3);  // 00786AAE call 0x00769CD0
    c.esp = c.esp + 0x2Cu;  // 00786AB3 add esp, 0x2C
    Push(c, 0x820CD8u);  // 00786AB6 push 0x820CD8
    c.ecx = c.esp + 0x14u;  // 00786ABB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00786AC4);  // 00786ABF call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00786AC4 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00786AC8 push edx
    W32(c.esp + 0x40u, c.ebx);  // 00786AC9 mov [esp+0x40], ebx
    CallAt(c, R32(0x922494u), 0x00786AD3);  // 00786ACD call [0x00922494]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00786AD3 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00786AD6 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00786AD9 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00786ADD mov esi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 00786ADF mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00786AE8);  // 00786AE3 call 0x0011D640
    Push(c, c.esi);  // 00786AE8 push esi
    CallAt(c, 0x0011E780, 0x00786AEE);  // 00786AE9 call 0x0011E780
    c.eax = R32(0x922078u);  // 00786AEE mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 00786AF3 add esp, 0x04
    if (c.eax != c.ebx) {  // 00786AF8 jz 0x00786AFF
        c.eax = c.eax + 0x4u;  // 00786AFA add eax, 0x04
        goto loc_00786B01;  // 00786AFD jmp 0x00786B01
    }
    c.eax = 0u;  // 00786AFF xor eax, eax
loc_00786B01:
    c.esi = R32(c.eax);  // 00786B01 mov esi, [eax]
    Push(c, 0xCu);  // 00786B03 push 0x0C
    CallAt(c, R32(0x922928u), 0x00786B0B);  // 00786B05 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00786B0B add esp, 0x04
    if (c.eax != c.ebx) {  // 00786B10 jz 0x00786B24
        W32(c.eax, 0x7F5BA0u);  // 00786B12 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x76C770u);  // 00786B18 mov dword ptr [eax+0x04], 0x76C770
        W32(c.eax + 0x8u, c.esi);  // 00786B1F mov [eax+0x08], esi
        goto loc_00786B26;  // 00786B22 jmp 0x00786B26
    }
    c.eax = 0u;  // 00786B24 xor eax, eax
loc_00786B26:
    Push(c, c.ebx);  // 00786B26 push ebx
    Push(c, c.eax);  // 00786B27 push eax
    Push(c, c.esi);  // 00786B28 push esi
    Push(c, c.ebx);  // 00786B29 push ebx
    Push(c, c.ebx);  // 00786B2A push ebx
    Push(c, c.ebx);  // 00786B2B push ebx
    CallAt(c, R32(0x92216Cu), 0x00786B32);  // 00786B2C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00786B32 add esp, 0x18
    Push(c, 0x82DDA8u);  // 00786B35 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00786B3A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00786B43);  // 00786B3E call 0x0011EB50
    Push(c, 0x821F78u);  // 00786B43 push 0x821F78
    c.ecx = c.esp + 0x14u;  // 00786B48 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0x1u);  // 00786B4C mov dword ptr [esp+0x40], 0x01
    CallAt(c, 0x0011EB50, 0x00786B59);  // 00786B54 call 0x0011EB50
    Push(c, c.ebx);  // 00786B59 push ebx
    Push(c, c.ebx);  // 00786B5A push ebx
    c.eax = c.esp + 0x1Cu;  // 00786B5B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00786B5F push eax
    c.ecx = c.esp + 0x1Cu;  // 00786B60 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00786B64 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 00786B65 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221D0u), 0x00786B70);  // 00786B6A call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00786B70 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00786B73 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00786B77 mov edi, eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00786B79 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x00786B83);  // 00786B7E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00786B83 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 00786B87 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00786B90);  // 00786B8B call 0x0011D640
    c.eax = R32(0x922078u);  // 00786B90 mov eax, [0x00922078]
    if (c.eax != c.ebx) {  // 00786B97 jz 0x00786B9E
        c.eax = c.eax + 0x4u;  // 00786B99 add eax, 0x04
        goto loc_00786BA0;  // 00786B9C jmp 0x00786BA0
    }
    c.eax = 0u;  // 00786B9E xor eax, eax
loc_00786BA0:
    c.esi = R32(c.eax);  // 00786BA0 mov esi, [eax]
    Push(c, 0x18u);  // 00786BA2 push 0x18
    CallAt(c, R32(0x922928u), 0x00786BAA);  // 00786BA4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00786BAA add esp, 0x04
    if (c.eax != c.ebx) {  // 00786BAF jz 0x00786BCC
        W32(c.eax, 0x8205C0u);  // 00786BB1 mov dword ptr [eax], 0x8205C0
        W32(c.eax + 0x4u, 0x785C20u);  // 00786BB7 mov dword ptr [eax+0x04], 0x785C20
        W32(c.eax + 0x8u, c.esi);  // 00786BBE mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 00786BC1 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.edi);  // 00786BC4 mov [eax+0x10], edi
        W8(c.eax + 0x14u, uint8_t((c.ebx & 0xFF)));  // 00786BC7 mov byte ptr [eax+0x14], bl
        goto loc_00786BCE;  // 00786BCA jmp 0x00786BCE
    }
    c.eax = 0u;  // 00786BCC xor eax, eax
loc_00786BCE:
    Push(c, c.ebx);  // 00786BCE push ebx
    Push(c, c.eax);  // 00786BCF push eax
    Push(c, c.esi);  // 00786BD0 push esi
    Push(c, c.ebx);  // 00786BD1 push ebx
    Push(c, c.ebx);  // 00786BD2 push ebx
    Push(c, c.ebx);  // 00786BD3 push ebx
    CallAt(c, R32(0x92216Cu), 0x00786BDA);  // 00786BD4 call [0x0092216C]
    c.eax = R32(0x922078u);  // 00786BDA mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00786BDF add esp, 0x18
    if (c.eax != c.ebx) {  // 00786BE4 jz 0x00786BEB
        c.ecx = c.eax + 0x4u;  // 00786BE6 lea ecx, [eax+0x04]
        goto loc_00786BED;  // 00786BE9 jmp 0x00786BED
    }
    c.ecx = 0u;  // 00786BEB xor ecx, ecx
loc_00786BED:
    c.edx = R32(c.ecx);  // 00786BED mov edx, [ecx]
    c.eax = 0x4E286D9u;  // 00786BEF mov eax, 0x4E286D9
    Push(c, c.eax);  // 00786BF4 push eax
    Push(c, c.ecx);  // 00786BF5 push ecx
    c.eax = c.esp;  // 00786BF6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00786BF8 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00786BFC mov [eax], edx
    CallAt(c, 0x0011E570, 0x00786C03);  // 00786BFE call 0x0011E570
    c.eax = R32(0x922078u);  // 00786C03 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x878u);  // 00786C08 mov eax, [eax+0x878]
    Push(c, c.eax);  // 00786C0E push eax
    CallAt(c, 0x0011DB20, 0x00786C14);  // 00786C0F call 0x0011DB20
    c.esi = c.eax;  // 00786C14 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00786C16 add esp, 0x0C
    if (c.esi == c.ebx) {  // 00786C1B jnz 0x00786C22
        c.esi = 0x922E94u;  // 00786C1D mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 00786C22 push 0xAA24D8BA
    c.ecx = c.esi;  // 00786C27 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00786C2E);  // 00786C29 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00786C30 jnz 0x00786C44
        c.eax = R32(0x922EC0u);  // 00786C32 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00786C37 push eax
        Push(c, 0xAA24D8BAu);  // 00786C38 push 0xAA24D8BA
        c.ecx = c.esi;  // 00786C3D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00786C44);  // 00786C3F call 0x0011EA10
    }
    W32(c.eax, 0x5u);  // 00786C44 mov dword ptr [eax], 0x05
    c.ecx = R32(0x922078u);  // 00786C4A mov ecx, [0x00922078]
    c.esi = R32(c.ecx + 0x878u);  // 00786C50 mov esi, [ecx+0x878]
    Push(c, 0x10u);  // 00786C56 push 0x10
    CallAt(c, R32(0x922928u), 0x00786C5E);  // 00786C58 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00786C5E add esp, 0x04
    if (c.eax != c.ebx) {  // 00786C63 jz 0x00786C7E
        W32(c.eax, 0x7F4B00u);  // 00786C65 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x77CD50u);  // 00786C6B mov dword ptr [eax+0x04], 0x77CD50
        W32(c.eax + 0x8u, c.esi);  // 00786C72 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A70u);  // 00786C75 mov dword ptr [eax+0x0C], 0xCD170A70
        goto loc_00786C80;  // 00786C7C jmp 0x00786C80
    }
    c.eax = 0u;  // 00786C7E xor eax, eax
loc_00786C80:
    Push(c, c.ebx);  // 00786C80 push ebx
    Push(c, c.eax);  // 00786C81 push eax
    Push(c, c.esi);  // 00786C82 push esi
    Push(c, c.ebx);  // 00786C83 push ebx
    Push(c, c.ebx);  // 00786C84 push ebx
    Push(c, c.ebx);  // 00786C85 push ebx
    CallAt(c, R32(0x92216Cu), 0x00786C8C);  // 00786C86 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00786C8C add esp, 0x18
    c.eax = 0xEE2890D4u;  // 00786C8F mov eax, 0xEE2890D4
    Push(c, c.eax);  // 00786C94 push eax
    Push(c, c.ecx);  // 00786C95 push ecx
    c.ecx = c.esp;  // 00786C96 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00786C98 mov [esp+0x1C], esp
    Push(c, 0x821F64u);  // 00786C9C push 0x821F64
    CallAt(c, 0x0011EB50, 0x00786CA6);  // 00786CA1 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 00786CA6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00786CAA push edx
    CallAt(c, 0x00761B90, 0x00786CB0);  // 00786CAB call 0x00761B90
    c.ecx = R32(0x922078u);  // 00786CB0 mov ecx, [0x00922078]
    c.eax = R32(c.eax);  // 00786CB6 mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 00786CB8 add esp, 0x0C
    W32(c.ecx + 0x1D0u, c.eax);  // 00786CBB mov [ecx+0x1D0], eax
    Push(c, 0x821F8Cu);  // 00786CC1 push 0x821F8C
    c.ecx = c.esp + 0x1Cu;  // 00786CC6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00786CCF);  // 00786CCA call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 00786CCF mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0x3u);  // 00786CD5 mov dword ptr [esp+0x3C], 0x03
    if (ua != ub) {  // 00786CDD jz 0x00786CE4
        c.eax = c.eax + 0x6u;  // 00786CDF add eax, 0x06
        goto loc_00786CE6;  // 00786CE2 jmp 0x00786CE6
    }
    c.eax = 0u;  // 00786CE4 xor eax, eax
loc_00786CE6:
    Push(c, c.eax);  // 00786CE6 push eax
    CallAt(c, R32(0x922320u), 0x00786CED);  // 00786CE7 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00786CED add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 00786CF0 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.ebp);  // 00786CF4 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x00786CFD);  // 00786CF8 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 00786CFD mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 00786D01 pop edi
    c.esi = Pop(c);  // 00786D02 pop esi
    c.ebp = Pop(c);  // 00786D03 pop ebp
    W32(c.fs_base, c.ecx);  // 00786D04 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00786D0B pop ebx
    c.esp = c.esp + 0x30u;  // 00786D0C add esp, 0x30
    return Ret(c);  // 00786D0F ret
}

// BroLvl_buchholz_Barnes359To400_WaitTill_786D10 (00786D10): the texts targetname, barnes359, buchholz_zone05, barnes400; calls BroLvl_buchholz_AddObjectiveC, ScriptString_FromText, ScriptString_Release, BroLvl_buchholz_SpawnSherman, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, FUN_00769cd0, Scr_WaitOnObject, BroLvl_buchholz_SetSightFlagsLoop, BroLvl_buchholz_SentientsInArray, Scr_Wait; the script interface's 0x9221D0, 0x922880, 0x922928, 0x92216C, 0x922494; an SEH frame
void BroLvl_buchholz_Barnes359To400_WaitTill_786D10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00786D10 push 0xFFFFFFFF
    Push(c, 0x369439u);  // 00786D12 push 0x369439
    c.eax = R32(c.fs_base);  // 00786D17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00786D1D push eax
    W32(c.fs_base, c.esp);  // 00786D1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00786D25 sub esp, 0x20
    c.edx = R32(0x922EC4u);  // 00786D28 mov edx, [0x00922EC4]
    Push(c, c.ebx);  // 00786D2E push ebx
    Push(c, c.esi);  // 00786D2F push esi
    c.esp = c.esp - 0xCu;  // 00786D30 sub esp, 0x0C
    c.ecx = c.esp;  // 00786D33 mov ecx, esp
    W32(c.ecx, c.edx);  // 00786D35 mov [ecx], edx
    c.edx = R32(0x922EC8u);  // 00786D37 mov edx, [0x00922EC8]
    W32(c.ecx + 0x4u, c.edx);  // 00786D3D mov [ecx+0x04], edx
    c.edx = R32(0x922ECCu);  // 00786D40 mov edx, [0x00922ECC]
    c.ebx = 0u;  // 00786D46 xor ebx, ebx
    W32(c.ecx + 0x8u, c.edx);  // 00786D48 mov [ecx+0x08], edx
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00786D4B mov byte ptr [esp+0x18], bl
    c.ecx = R32(c.esp + 0x18u);  // 00786D4F mov ecx, [esp+0x18]
    c.eax = 0x6u;  // 00786D53 mov eax, 0x06
    Push(c, c.ecx);  // 00786D58 push ecx
    Push(c, c.eax);  // 00786D59 push eax
    CallAt(c, 0x007792A0, 0x00786D5F);  // 00786D5A call 0x007792A0
    c.esp = c.esp + 0x14u;  // 00786D5F add esp, 0x14
    Push(c, 0x82DDA8u);  // 00786D62 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00786D67 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00786D70);  // 00786D6B call 0x0011EB50
    Push(c, 0x821F80u);  // 00786D70 push 0x821F80
    c.ecx = c.esp + 0xCu;  // 00786D75 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.ebx);  // 00786D79 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00786D82);  // 00786D7D call 0x0011EB50
    Push(c, c.ebx);  // 00786D82 push ebx
    Push(c, c.ebx);  // 00786D83 push ebx
    c.edx = c.esp + 0x14u;  // 00786D84 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00786D88 push edx
    c.eax = c.esp + 0x14u;  // 00786D89 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00786D8D push eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00786D8E mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221D0u), 0x00786D99);  // 00786D93 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00786D99 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00786D9C lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00786DA0 mov esi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00786DA2 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00786DAB);  // 00786DA6 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00786DAB lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00786DAF mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00786DBC);  // 00786DB7 call 0x0011D640
    c.eax = R32(0x922078u);  // 00786DBC mov eax, [0x00922078]
    if (c.eax != c.ebx) {  // 00786DC3 jz 0x00786DCA
        c.ecx = c.eax + 0x4u;  // 00786DC5 lea ecx, [eax+0x04]
        goto loc_00786DCC;  // 00786DC8 jmp 0x00786DCC
    }
    c.ecx = 0u;  // 00786DCA xor ecx, ecx
loc_00786DCC:
    Push(c, c.ecx);  // 00786DCC push ecx
    c.eax = c.esp;  // 00786DCD mov eax, esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00786DCF mov byte ptr [eax], bl
    W32(c.esp + 0x10u, c.esp);  // 00786DD1 mov [esp+0x10], esp
    c.eax = c.eax | 0xFFFFFFFFu;  // 00786DD5 or eax, 0xFFFFFFFF
    Push(c, c.esi);  // 00786DD8 push esi
    Push(c, c.eax);  // 00786DD9 push eax
    Push(c, c.ecx);  // 00786DDA push ecx
    c.ecx = R32(c.ecx);  // 00786DDB mov ecx, [ecx]
    c.eax = c.esp;  // 00786DDD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00786DDF mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00786DE3 mov [eax], ecx
    CallAt(c, 0x00785C20, 0x00786DEA);  // 00786DE5 call 0x00785C20
    c.eax = R32(0x922078u);  // 00786DEA mov eax, [0x00922078]
    c.esp = c.esp + 0x10u;  // 00786DEF add esp, 0x10
    if (c.eax != c.ebx) {  // 00786DF4 jz 0x00786DFB
        c.ecx = c.eax + 0x4u;  // 00786DF6 lea ecx, [eax+0x04]
        goto loc_00786DFD;  // 00786DF9 jmp 0x00786DFD
    }
    c.ecx = 0u;  // 00786DFB xor ecx, ecx
loc_00786DFD:
    c.edx = R32(c.ecx);  // 00786DFD mov edx, [ecx]
    c.eax = 0x4E286D9u;  // 00786DFF mov eax, 0x4E286D9
    Push(c, c.eax);  // 00786E04 push eax
    Push(c, c.ecx);  // 00786E05 push ecx
    c.eax = c.esp;  // 00786E06 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00786E08 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00786E0C mov [eax], edx
    CallAt(c, 0x0011E570, 0x00786E13);  // 00786E0E call 0x0011E570
    c.eax = R32(0x922078u);  // 00786E13 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x878u);  // 00786E18 mov eax, [eax+0x878]
    Push(c, c.eax);  // 00786E1E push eax
    CallAt(c, 0x0011DB20, 0x00786E24);  // 00786E1F call 0x0011DB20
    c.esi = c.eax;  // 00786E24 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00786E26 add esp, 0x0C
    if (c.esi == c.ebx) {  // 00786E2B jnz 0x00786E32
        c.esi = 0x922E94u;  // 00786E2D mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 00786E32 push 0xAA24D8BA
    c.ecx = c.esi;  // 00786E37 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00786E3E);  // 00786E39 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00786E40 jnz 0x00786E54
        c.eax = R32(0x922EC0u);  // 00786E42 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00786E47 push eax
        Push(c, 0xAA24D8BAu);  // 00786E48 push 0xAA24D8BA
        c.ecx = c.esi;  // 00786E4D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00786E54);  // 00786E4F call 0x0011EA10
    }
    W32(c.eax, 0x5u);  // 00786E54 mov dword ptr [eax], 0x05
    c.ecx = R32(0x922078u);  // 00786E5A mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x878u);  // 00786E60 mov eax, [ecx+0x878]
    Push(c, c.eax);  // 00786E66 push eax
    CallAt(c, R32(0x922880u), 0x00786E6D);  // 00786E67 call [0x00922880]
    c.edx = R32(0x922078u);  // 00786E6D mov edx, [0x00922078]
    c.esi = R32(c.edx + 0x878u);  // 00786E73 mov esi, [edx+0x878]
    Push(c, 0x10u);  // 00786E79 push 0x10
    CallAt(c, R32(0x922928u), 0x00786E81);  // 00786E7B call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00786E81 add esp, 0x08
    if (c.eax != c.ebx) {  // 00786E86 jz 0x00786EA1
        W32(c.eax, 0x7F4B00u);  // 00786E88 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x77CD50u);  // 00786E8E mov dword ptr [eax+0x04], 0x77CD50
        W32(c.eax + 0x8u, c.esi);  // 00786E95 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A70u);  // 00786E98 mov dword ptr [eax+0x0C], 0xCD170A70
        goto loc_00786EA3;  // 00786E9F jmp 0x00786EA3
    }
    c.eax = 0u;  // 00786EA1 xor eax, eax
loc_00786EA3:
    Push(c, c.ebx);  // 00786EA3 push ebx
    Push(c, c.eax);  // 00786EA4 push eax
    Push(c, c.esi);  // 00786EA5 push esi
    Push(c, c.ebx);  // 00786EA6 push ebx
    Push(c, c.ebx);  // 00786EA7 push ebx
    Push(c, c.ebx);  // 00786EA8 push ebx
    CallAt(c, R32(0x92216Cu), 0x00786EAF);  // 00786EA9 call [0x0092216C]
    LoadSS(c, 0, R32(0x821FB0u));  // 00786EAF movss xmm0, dword ptr [0x00821FB0]
    c.eax = R32(0x922078u);  // 00786EB7 mov eax, [0x00922078]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00786EBC movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F7C00u));  // 00786EC2 movss xmm0, dword ptr [0x007F7C00]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00786ECA movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 00786ED0 movss xmm0, dword ptr [0x0083ECD8]
    c.esp = c.esp + 0x18u;  // 00786ED8 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00786EDD movss [esp+0x24], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00786EE3 movss [esp+0x10], xmm0
    c.xmm[0] = X86Xmm{};  // 00786EE9 xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00786EEC movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00786EF2 movss [esp+0x18], xmm0
    if (ua != ub) {  // 00786EF8 jz 0x00786EFF
        c.ecx = c.eax + 0x4u;  // 00786EFA lea ecx, [eax+0x04]
        goto loc_00786F01;  // 00786EFD jmp 0x00786F01
    }
    c.ecx = 0u;  // 00786EFF xor ecx, ecx
loc_00786F01:
    c.esp = c.esp - 0xCu;  // 00786F01 sub esp, 0x0C
    c.eax = c.esp;  // 00786F04 mov eax, esp
    W32(c.eax, c.ebx);  // 00786F06 mov [eax], ebx
    W32(c.eax + 0x4u, c.ebx);  // 00786F08 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebx);  // 00786F0B mov [eax+0x08], ebx
    c.eax = 0u;  // 00786F0E xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00786F10 mov al, byte ptr [0x00922ED0]
    W32(c.esp + 0x18u, c.esp);  // 00786F15 mov [esp+0x18], esp
    Push(c, c.eax);  // 00786F19 push eax
    c.eax = R32(c.esp + 0x20u);  // 00786F1A mov eax, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 00786F1E sub esp, 0x0C
    c.edx = c.esp;  // 00786F21 mov edx, esp
    W32(c.edx, c.eax);  // 00786F23 mov [edx], eax
    c.eax = R32(c.esp + 0x30u);  // 00786F25 mov eax, [esp+0x30]
    W32(c.edx + 0x4u, c.eax);  // 00786F29 mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x34u);  // 00786F2C mov eax, [esp+0x34]
    W32(c.edx + 0x8u, c.eax);  // 00786F30 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x38u);  // 00786F33 mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00786F37 sub esp, 0x0C
    c.edx = c.esp;  // 00786F3A mov edx, esp
    W32(c.edx, c.eax);  // 00786F3C mov [edx], eax
    c.eax = R32(c.esp + 0x48u);  // 00786F3E mov eax, [esp+0x48]
    W32(c.edx + 0x4u, c.eax);  // 00786F42 mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x4Cu);  // 00786F45 mov eax, [esp+0x4C]
    Push(c, c.ecx);  // 00786F49 push ecx
    c.ecx = R32(c.ecx);  // 00786F4A mov ecx, [ecx]
    W32(c.edx + 0x8u, c.eax);  // 00786F4C mov [edx+0x08], eax
    c.eax = c.esp;  // 00786F4F mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00786F51 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 00786F55 mov [eax], ecx
    CallAt(c, 0x00769CD0, 0x00786F5C);  // 00786F57 call 0x00769CD0
    c.esp = c.esp + 0x2Cu;  // 00786F5C add esp, 0x2C
    Push(c, 0x820ED8u);  // 00786F5F push 0x820ED8
    c.ecx = c.esp + 0x10u;  // 00786F64 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00786F6D);  // 00786F68 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 00786F6D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00786F71 push edx
    W32(c.esp + 0x34u, 0x2u);  // 00786F72 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x922494u), 0x00786F80);  // 00786F7A call [0x00922494]
    c.esp = c.esp + 0x4u;  // 00786F80 add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 00786F83 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00786F87 mov esi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00786F89 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00786F96);  // 00786F91 call 0x0011D640
    Push(c, c.esi);  // 00786F96 push esi
    CallAt(c, 0x0011E780, 0x00786F9C);  // 00786F97 call 0x0011E780
    c.eax = R32(0x922078u);  // 00786F9C mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 00786FA1 add esp, 0x04
    if (c.eax != c.ebx) {  // 00786FA6 jz 0x00786FAD
        c.eax = c.eax + 0x4u;  // 00786FA8 add eax, 0x04
        goto loc_00786FAF;  // 00786FAB jmp 0x00786FAF
    }
    c.eax = 0u;  // 00786FAD xor eax, eax
loc_00786FAF:
    c.esi = R32(c.eax);  // 00786FAF mov esi, [eax]
    Push(c, 0xCu);  // 00786FB1 push 0x0C
    CallAt(c, R32(0x922928u), 0x00786FB9);  // 00786FB3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00786FB9 add esp, 0x04
    if (c.eax != c.ebx) {  // 00786FBE jz 0x00786FD2
        W32(c.eax, 0x7F5BA0u);  // 00786FC0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x771D50u);  // 00786FC6 mov dword ptr [eax+0x04], 0x771D50
        W32(c.eax + 0x8u, c.esi);  // 00786FCD mov [eax+0x08], esi
        goto loc_00786FD4;  // 00786FD0 jmp 0x00786FD4
    }
    c.eax = 0u;  // 00786FD2 xor eax, eax
loc_00786FD4:
    Push(c, c.ebx);  // 00786FD4 push ebx
    Push(c, c.eax);  // 00786FD5 push eax
    Push(c, c.esi);  // 00786FD6 push esi
    Push(c, c.ebx);  // 00786FD7 push ebx
    Push(c, c.ebx);  // 00786FD8 push ebx
    Push(c, c.ebx);  // 00786FD9 push ebx
    CallAt(c, R32(0x92216Cu), 0x00786FE0);  // 00786FDA call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00786FE0 add esp, 0x14
    c.ecx = c.esp;  // 00786FE3 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00786FE5 mov [esp+0x10], esp
    Push(c, 0x821FA4u);  // 00786FE9 push 0x821FA4
    CallAt(c, 0x0011EB50, 0x00786FF3);  // 00786FEE call 0x0011EB50
    CallAt(c, 0x007669E0, 0x00786FF8);  // 00786FF3 call 0x007669E0
    c.ecx = R32(0x92208Cu);  // 00786FF8 mov ecx, [0x0092208C]
    c.eax = c.esp;  // 00786FFE mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00787000 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00787004 mov [eax], ecx
    CallAt(c, 0x00767300, 0x0078700B);  // 00787006 call 0x00767300
    Push(c, 0x41200000u);  // 0078700B push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00787015);  // 00787010 call 0x0011E4F0
    c.eax = R32(0x922078u);  // 00787015 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0078701A add esp, 0x08
    if (c.eax != c.ebx) {  // 0078701F jz 0x00787026
        c.eax = c.eax + 0x4u;  // 00787021 add eax, 0x04
        goto loc_00787028;  // 00787024 jmp 0x00787028
    }
    c.eax = 0u;  // 00787026 xor eax, eax
loc_00787028:
    c.esi = R32(c.eax);  // 00787028 mov esi, [eax]
    Push(c, 0xCu);  // 0078702A push 0x0C
    CallAt(c, R32(0x922928u), 0x00787032);  // 0078702C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00787032 add esp, 0x04
    if (c.eax != c.ebx) {  // 00787037 jz 0x0078704B
        W32(c.eax, 0x7F5BA0u);  // 00787039 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7851D0u);  // 0078703F mov dword ptr [eax+0x04], 0x7851D0
        W32(c.eax + 0x8u, c.esi);  // 00787046 mov [eax+0x08], esi
        goto loc_0078704D;  // 00787049 jmp 0x0078704D
    }
    c.eax = 0u;  // 0078704B xor eax, eax
loc_0078704D:
    Push(c, c.ebx);  // 0078704D push ebx
    Push(c, c.eax);  // 0078704E push eax
    Push(c, c.esi);  // 0078704F push esi
    Push(c, c.ebx);  // 00787050 push ebx
    Push(c, c.ebx);  // 00787051 push ebx
    Push(c, c.ebx);  // 00787052 push ebx
    CallAt(c, R32(0x92216Cu), 0x00787059);  // 00787053 call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 00787059 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 0078705D add esp, 0x18
    c.esi = Pop(c);  // 00787060 pop esi
    W32(c.fs_base, c.ecx);  // 00787061 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00787068 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00787069 add esp, 0x2C
    return Ret(c);  // 0078706C ret
}

// BroLvl_buchholz_PlayerPanzerIV_WaitTillLoop_7876C0 (007876C0): the texts targetname, barnes449, panzerIV, player_panzeriv, v_panzeriv_europesnow, buchholz_zone11; calls ScriptString_FromText, ScriptString_Release, BroLvl_buchholz_SpawnSherman, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_StartThread_ent_BUCHHOLZ, Scr_WaitOnObject, BroLvl_buchholz_AddObjectiveC, DynArray_Resize; the script interface's 0x9221D0, 0x922880, 0x922928, 0x92216C, 0x9222FC, 0x92252C, 0x922494, 0x922540; a loop; an SEH frame
void BroLvl_buchholz_PlayerPanzerIV_WaitTillLoop_7876C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007876C0 push 0xFFFFFFFF
    Push(c, 0x3694BFu);  // 007876C2 push 0x3694BF
    c.eax = R32(c.fs_base);  // 007876C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007876CD push eax
    W32(c.fs_base, c.esp);  // 007876CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 007876D5 sub esp, 0x24
    Push(c, c.esi);  // 007876D8 push esi
    Push(c, c.edi);  // 007876D9 push edi
    Push(c, 0x82DDA8u);  // 007876DA push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 007876DF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007876E8);  // 007876E3 call 0x0011EB50
    Push(c, 0x821FCCu);  // 007876E8 push 0x821FCC
    c.ecx = c.esp + 0xCu;  // 007876ED lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, 0x0u);  // 007876F1 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011EB50, 0x007876FE);  // 007876F9 call 0x0011EB50
    Push(c, 0x0u);  // 007876FE push 0x00
    Push(c, 0x0u);  // 00787700 push 0x00
    c.eax = c.esp + 0x14u;  // 00787702 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00787706 push eax
    c.ecx = c.esp + 0x14u;  // 00787707 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0078770B push ecx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0078770C mov byte ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221D0u), 0x00787717);  // 00787711 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00787717 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0078771A lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0078771E mov esi, eax
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 00787720 mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x0078772A);  // 00787725 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 0078772A or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 0078772D lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 00787731 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x0078773A);  // 00787735 call 0x0011D640
    c.ecx = R32(0x922078u);  // 0078773A mov ecx, [0x00922078]
    if (c.ecx != 0) {  // 00787742 jz 0x00787749
        c.ecx = c.ecx + 0x4u;  // 00787744 add ecx, 0x04
        goto loc_0078774B;  // 00787747 jmp 0x0078774B
    }
    c.ecx = 0u;  // 00787749 xor ecx, ecx
loc_0078774B:
    Push(c, c.ecx);  // 0078774B push ecx
    c.eax = c.esp;  // 0078774C mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0078774E mov byte ptr [eax], 0x00
    c.edx = R32(c.ecx);  // 00787751 mov edx, [ecx]
    W32(c.esp + 0x14u, c.esp);  // 00787753 mov [esp+0x14], esp
    c.eax = c.edi;  // 00787757 mov eax, edi
    Push(c, c.esi);  // 00787759 push esi
    Push(c, c.eax);  // 0078775A push eax
    Push(c, c.ecx);  // 0078775B push ecx
    c.eax = c.esp;  // 0078775C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0078775E mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00787762 mov [eax], edx
    CallAt(c, 0x00785C20, 0x00787769);  // 00787764 call 0x00785C20
    c.ecx = R32(0x922078u);  // 00787769 mov ecx, [0x00922078]
    c.esp = c.esp + 0x10u;  // 0078776F add esp, 0x10
    if (c.ecx != 0) {  // 00787774 jz 0x0078777B
        c.ecx = c.ecx + 0x4u;  // 00787776 add ecx, 0x04
        goto loc_0078777D;  // 00787779 jmp 0x0078777D
    }
    c.ecx = 0u;  // 0078777B xor ecx, ecx
loc_0078777D:
    c.eax = 0x4E286D9u;  // 0078777D mov eax, 0x4E286D9
    Push(c, c.eax);  // 00787782 push eax
    Push(c, c.ecx);  // 00787783 push ecx
    c.ecx = R32(c.ecx);  // 00787784 mov ecx, [ecx]
    c.eax = c.esp;  // 00787786 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00787788 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0078778C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00787793);  // 0078778E call 0x0011E570
    c.edx = R32(0x922078u);  // 00787793 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x878u);  // 00787799 mov eax, [edx+0x878]
    Push(c, c.eax);  // 0078779F push eax
    CallAt(c, 0x0011DB20, 0x007877A5);  // 007877A0 call 0x0011DB20
    c.esi = c.eax;  // 007877A5 mov esi, eax
    c.esp = c.esp + 0xCu;  // 007877A7 add esp, 0x0C
    if (c.esi == 0) {  // 007877AC jnz 0x007877B3
        c.esi = 0x922E94u;  // 007877AE mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 007877B3 push 0xAA24D8BA
    c.ecx = c.esi;  // 007877B8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007877BF);  // 007877BA call 0x0011DB70
    if (c.eax == 0) {  // 007877C1 jnz 0x007877D5
        c.eax = R32(0x922EC0u);  // 007877C3 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007877C8 push eax
        Push(c, 0xAA24D8BAu);  // 007877C9 push 0xAA24D8BA
        c.ecx = c.esi;  // 007877CE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x007877D5);  // 007877D0 call 0x0011EA10
    }
    W32(c.eax, 0xAu);  // 007877D5 mov dword ptr [eax], 0x0A
    c.eax = R32(0x922078u);  // 007877DB mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x878u);  // 007877E0 mov eax, [eax+0x878]
    Push(c, c.eax);  // 007877E6 push eax
    CallAt(c, R32(0x922880u), 0x007877ED);  // 007877E7 call [0x00922880]
    c.ecx = R32(0x922078u);  // 007877ED mov ecx, [0x00922078]
    c.esi = R32(c.ecx + 0x878u);  // 007877F3 mov esi, [ecx+0x878]
    Push(c, 0x10u);  // 007877F9 push 0x10
    CallAt(c, R32(0x922928u), 0x00787801);  // 007877FB call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00787801 add esp, 0x08
    if (c.eax != 0) {  // 00787806 jz 0x00787821
        W32(c.eax, 0x7F4B00u);  // 00787808 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x77CD50u);  // 0078780E mov dword ptr [eax+0x04], 0x77CD50
        W32(c.eax + 0x8u, c.esi);  // 00787815 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A70u);  // 00787818 mov dword ptr [eax+0x0C], 0xCD170A70
        goto loc_00787823;  // 0078781F jmp 0x00787823
    }
    c.eax = 0u;  // 00787821 xor eax, eax
loc_00787823:
    Push(c, 0x0u);  // 00787823 push 0x00
    Push(c, c.eax);  // 00787825 push eax
    Push(c, c.esi);  // 00787826 push esi
    Push(c, 0x0u);  // 00787827 push 0x00
    Push(c, 0x0u);  // 00787829 push 0x00
    Push(c, 0x0u);  // 0078782B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00787833);  // 0078782D call [0x0092216C]
    LoadSS(c, 0, R32(0x821FC8u));  // 00787833 movss xmm0, dword ptr [0x00821FC8]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0078783B movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x821FC4u));  // 00787841 movss xmm0, dword ptr [0x00821FC4]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00787849 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EB90u));  // 0078784F movss xmm0, dword ptr [0x0083EB90]
    c.esp = c.esp + 0x18u;  // 00787857 add esp, 0x18
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0078785A movss [esp+0x28], xmm0
    c.xmm[0] = X86Xmm{};  // 00787860 xorps xmm0, xmm0
    Push(c, 0x7F499Cu);  // 00787863 push 0x7F499C
    c.ecx = c.esp + 0x14u;  // 00787868 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0078786C movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00787872 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00787878 movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x00787883);  // 0078787E call 0x0011EB50
    Push(c, 0x821044u);  // 00787883 push 0x821044
    c.ecx = c.esp + 0xCu;  // 00787888 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, 0x2u);  // 0078788C mov dword ptr [esp+0x38], 0x02
    CallAt(c, 0x0011EB50, 0x00787899);  // 00787894 call 0x0011EB50
    Push(c, 0x821054u);  // 00787899 push 0x821054
    c.ecx = c.esp + 0x10u;  // 0078789E lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 007878A2 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011EB50, 0x007878AC);  // 007878A7 call 0x0011EB50
    Push(c, 0x0u);  // 007878AC push 0x00
    c.edx = c.esp + 0x18u;  // 007878AE lea edx, [esp+0x18]
    Push(c, c.edx);  // 007878B2 push edx
    c.eax = c.esp + 0x28u;  // 007878B3 lea eax, [esp+0x28]
    Push(c, c.eax);  // 007878B7 push eax
    c.ecx = c.esp + 0x1Cu;  // 007878B8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007878BC push ecx
    c.edx = c.esp + 0x18u;  // 007878BD lea edx, [esp+0x18]
    Push(c, c.edx);  // 007878C1 push edx
    c.eax = c.esp + 0x20u;  // 007878C2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007878C6 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 007878C7 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x9222FCu), 0x007878D2);  // 007878CC call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 007878D2 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 007878D5 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 007878D9 mov esi, eax
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 007878DB mov byte ptr [esp+0x34], 0x03
    CallAt(c, 0x0011D640, 0x007878E5);  // 007878E0 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 007878E5 lea ecx, [esp+0x08]
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 007878E9 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D640, 0x007878F3);  // 007878EE call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007878F3 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.edi);  // 007878F7 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x00787900);  // 007878FB call 0x0011D640
    Push(c, c.ecx);  // 00787900 push ecx
    c.eax = c.esp;  // 00787901 mov eax, esp
    W32(c.eax, c.esi);  // 00787903 mov [eax], esi
    CallAt(c, 0x0076A350, 0x0078790A);  // 00787905 call 0x0076A350
    Push(c, 0xCu);  // 0078790A push 0x0C
    CallAt(c, R32(0x922928u), 0x00787912);  // 0078790C call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00787912 add esp, 0x08
    if (c.eax != 0) {  // 00787917 jz 0x0078792B
        W32(c.eax, 0x7F5BA0u);  // 00787919 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x76A450u);  // 0078791F mov dword ptr [eax+0x04], 0x76A450
        W32(c.eax + 0x8u, c.esi);  // 00787926 mov [eax+0x08], esi
        goto loc_0078792D;  // 00787929 jmp 0x0078792D
    }
    c.eax = 0u;  // 0078792B xor eax, eax
loc_0078792D:
    Push(c, 0x0u);  // 0078792D push 0x00
    Push(c, c.eax);  // 0078792F push eax
    Push(c, c.esi);  // 00787930 push esi
    Push(c, 0x0u);  // 00787931 push 0x00
    Push(c, 0x0u);  // 00787933 push 0x00
    Push(c, 0x0u);  // 00787935 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0078793D);  // 00787937 call [0x0092216C]
    Push(c, 0xCu);  // 0078793D push 0x0C
    CallAt(c, R32(0x922928u), 0x00787945);  // 0078793F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00787945 add esp, 0x1C
    if (c.eax != 0) {  // 0078794A jz 0x0078795E
        W32(c.eax, 0x7F5BA0u);  // 0078794C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x761B30u);  // 00787952 mov dword ptr [eax+0x04], 0x761B30
        W32(c.eax + 0x8u, c.esi);  // 00787959 mov [eax+0x08], esi
        goto loc_00787960;  // 0078795C jmp 0x00787960
    }
    c.eax = 0u;  // 0078795E xor eax, eax
loc_00787960:
    Push(c, 0x0u);  // 00787960 push 0x00
    Push(c, c.eax);  // 00787962 push eax
    Push(c, c.esi);  // 00787963 push esi
    Push(c, 0x0u);  // 00787964 push 0x00
    Push(c, 0x0u);  // 00787966 push 0x00
    Push(c, 0x0u);  // 00787968 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00787970);  // 0078796A call [0x0092216C]
    c.ecx = R32(0x92208Cu);  // 00787970 mov ecx, [0x0092208C]
    Push(c, c.ecx);  // 00787976 push ecx
    Push(c, c.esi);  // 00787977 push esi
    CallAt(c, R32(0x92252Cu), 0x0078797E);  // 00787978 call [0x0092252C]
    c.edx = R32(0x922078u);  // 0078797E mov edx, [0x00922078]
    c.esp = c.esp + 0x20u;  // 00787984 add esp, 0x20
    Push(c, 0x82097Cu);  // 00787987 push 0x82097C
    c.ecx = c.esp + 0x14u;  // 0078798C lea ecx, [esp+0x14]
    W32(c.edx + 0x6ECu, c.esi);  // 00787990 mov [edx+0x6EC], esi
    CallAt(c, 0x0011EB50, 0x0078799B);  // 00787996 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0078799B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0078799F push eax
    W32(c.esp + 0x38u, 0x5u);  // 007879A0 mov dword ptr [esp+0x38], 0x05
    CallAt(c, R32(0x922494u), 0x007879AE);  // 007879A8 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 007879AE add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 007879B1 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 007879B5 mov esi, eax
    W32(c.esp + 0x34u, c.edi);  // 007879B7 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x007879C0);  // 007879BB call 0x0011D640
    Push(c, c.esi);  // 007879C0 push esi
    CallAt(c, 0x0011E780, 0x007879C6);  // 007879C1 call 0x0011E780
    c.edx = R32(0x922EC4u);  // 007879C6 mov edx, [0x00922EC4]
    c.esp = c.esp - 0x8u;  // 007879CC sub esp, 0x08
    c.ecx = c.esp;  // 007879CF mov ecx, esp
    W32(c.ecx, c.edx);  // 007879D1 mov [ecx], edx
    c.edx = R32(0x922EC8u);  // 007879D3 mov edx, [0x00922EC8]
    W32(c.ecx + 0x4u, c.edx);  // 007879D9 mov [ecx+0x04], edx
    c.edx = R32(0x922ECCu);  // 007879DC mov edx, [0x00922ECC]
    W32(c.ecx + 0x8u, c.edx);  // 007879E2 mov [ecx+0x08], edx
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 007879E5 mov byte ptr [esp+0x1C], 0x00
    c.ecx = R32(c.esp + 0x1Cu);  // 007879EA mov ecx, [esp+0x1C]
    c.eax = 0x9u;  // 007879EE mov eax, 0x09
    Push(c, c.ecx);  // 007879F3 push ecx
    Push(c, c.eax);  // 007879F4 push eax
    CallAt(c, 0x007792A0, 0x007879FA);  // 007879F5 call 0x007792A0
    c.eax = R32(0x922078u);  // 007879FA mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 007879FF mov ecx, [eax+0x924]
    c.esp = c.esp + 0x14u;  // 00787A05 add esp, 0x14
    c.esi = 0u;  // 00787A08 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_00787A4B;  // 00787A0C jle 0x00787A4B
    c.edi = c.edi;  // 00787A0E mov edi, edi
loc_00787A10:
    c.edi = c.eax + 0x91Cu;  // 00787A10 lea edi, [eax+0x91C]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00787A19 jb 0x00787A2A
        c.eax = c.esi + 0x1u;  // 00787A1B lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00787A1E lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00787A21 push ecx
        Push(c, c.eax);  // 00787A22 push eax
        c.ecx = c.edi;  // 00787A23 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00787A2A);  // 00787A25 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 00787A2A mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00787A2C lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00787A2F mov eax, [eax]
    Push(c, c.eax);  // 00787A31 push eax
    CallAt(c, R32(0x922540u), 0x00787A38);  // 00787A32 call [0x00922540]
    c.eax = R32(0x922078u);  // 00787A38 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 00787A3D mov ecx, [eax+0x924]
    c.esp = c.esp + 0x4u;  // 00787A43 add esp, 0x04
    c.esi = c.esi + 1u;  // 00787A46 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00787A10;  // 00787A49 jl 0x00787A10
loc_00787A4B:
    Push(c, 0x0u);  // 00787A4B push 0x00
    Push(c, 0x0u);  // 00787A4D push 0x00
    c.ecx = c.eax + 0x91Cu;  // 00787A4F lea ecx, [eax+0x91C]
    CallAt(c, 0x00015A90, 0x00787A5A);  // 00787A55 call 0x00015A90
    c.eax = R32(0x922078u);  // 00787A5A mov eax, [0x00922078]
    if (c.eax != 0) {  // 00787A61 jz 0x00787A68
        c.eax = c.eax + 0x4u;  // 00787A63 add eax, 0x04
        goto loc_00787A6A;  // 00787A66 jmp 0x00787A6A
    }
    c.eax = 0u;  // 00787A68 xor eax, eax
loc_00787A6A:
    c.esi = R32(c.eax);  // 00787A6A mov esi, [eax]
    Push(c, 0xCu);  // 00787A6C push 0x0C
    CallAt(c, R32(0x922928u), 0x00787A74);  // 00787A6E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00787A74 add esp, 0x04
    if (c.eax != 0) {  // 00787A79 jz 0x00787A8D
        W32(c.eax, 0x7F5BA0u);  // 00787A7B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7814C0u);  // 00787A81 mov dword ptr [eax+0x04], 0x7814C0
        W32(c.eax + 0x8u, c.esi);  // 00787A88 mov [eax+0x08], esi
        goto loc_00787A8F;  // 00787A8B jmp 0x00787A8F
    }
    c.eax = 0u;  // 00787A8D xor eax, eax
loc_00787A8F:
    Push(c, 0x0u);  // 00787A8F push 0x00
    Push(c, c.eax);  // 00787A91 push eax
    Push(c, c.esi);  // 00787A92 push esi
    Push(c, 0x0u);  // 00787A93 push 0x00
    Push(c, 0x0u);  // 00787A95 push 0x00
    Push(c, 0x0u);  // 00787A97 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00787A9F);  // 00787A99 call [0x0092216C]
    c.ecx = R32(c.esp + 0x44u);  // 00787A9F mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 00787AA3 add esp, 0x18
    c.edi = Pop(c);  // 00787AA6 pop edi
    W32(c.fs_base, c.ecx);  // 00787AA7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00787AAE pop esi
    c.esp = c.esp + 0x30u;  // 00787AAF add esp, 0x30
    return Ret(c);  // 00787AB2 ret
}

// BroLvl_buchholz_Ev2Chain0_WaitTill_787AF0 (00787AF0): the texts targetname, md_3, md_12, ev2_chain0; calls ScriptString_FromText, ScriptString_Release, BroLvl_buchholz_SpawnSherman, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Wait, BroLvl_buchholz_SetSightFlagsLoop, BroLvl_buchholz_SentientsInArray; the script interface's 0x922200, 0x9221D0, 0x922880, 0x922928, 0x92216C; an SEH frame
void BroLvl_buchholz_Ev2Chain0_WaitTill_787AF0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00787AF0 push 0xFFFFFFFF
    Push(c, 0x3694E9u);  // 00787AF2 push 0x3694E9
    c.eax = R32(c.fs_base);  // 00787AF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00787AFD push eax
    W32(c.fs_base, c.esp);  // 00787AFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00787B05 sub esp, 0x08
    Push(c, c.esi);  // 00787B08 push esi
    Push(c, c.edi);  // 00787B09 push edi
    Push(c, 0xA6C1AAA8u);  // 00787B0A push 0xA6C1AAA8
    CallAt(c, R32(0x922200u), 0x00787B15);  // 00787B0F call [0x00922200]
    c.esp = c.esp + 0x4u;  // 00787B15 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00787B18 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00787B1D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00787B26);  // 00787B21 call 0x0011EB50
    Push(c, 0x821FD8u);  // 00787B26 push 0x821FD8
    c.ecx = c.esp + 0xCu;  // 00787B2B lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0x0u);  // 00787B2F mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x00787B3C);  // 00787B37 call 0x0011EB50
    Push(c, 0x0u);  // 00787B3C push 0x00
    Push(c, 0x0u);  // 00787B3E push 0x00
    c.eax = c.esp + 0x14u;  // 00787B40 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00787B44 push eax
    c.ecx = c.esp + 0x14u;  // 00787B45 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00787B49 push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00787B4A mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221D0u), 0x00787B55);  // 00787B4F call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00787B55 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00787B58 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00787B5C mov esi, eax
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00787B5E mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x00787B68);  // 00787B63 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00787B68 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00787B6C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00787B79);  // 00787B74 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00787B79 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00787B7E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00787B87);  // 00787B82 call 0x0011EB50
    Push(c, 0x7F81E4u);  // 00787B87 push 0x7F81E4
    c.ecx = c.esp + 0x10u;  // 00787B8C lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0x2u);  // 00787B90 mov dword ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011EB50, 0x00787B9D);  // 00787B98 call 0x0011EB50
    Push(c, 0x0u);  // 00787B9D push 0x00
    Push(c, 0x0u);  // 00787B9F push 0x00
    c.edx = c.esp + 0x10u;  // 00787BA1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00787BA5 push edx
    c.eax = c.esp + 0x18u;  // 00787BA6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00787BAA push eax
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 00787BAB mov byte ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9221D0u), 0x00787BB6);  // 00787BB0 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00787BB6 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00787BB9 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00787BBD mov edi, eax
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 00787BBF mov byte ptr [esp+0x18], 0x02
    CallAt(c, 0x0011D640, 0x00787BC9);  // 00787BC4 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00787BC9 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00787BCD mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00787BDA);  // 00787BD5 call 0x0011D640
    c.eax = R32(0x922078u);  // 00787BDA mov eax, [0x00922078]
    if (c.eax != 0) {  // 00787BE1 jz 0x00787BE8
        c.eax = c.eax + 0x4u;  // 00787BE3 add eax, 0x04
        goto loc_00787BEA;  // 00787BE6 jmp 0x00787BEA
    }
    c.eax = 0u;  // 00787BE8 xor eax, eax
loc_00787BEA:
    c.eax = R32(c.eax);  // 00787BEA mov eax, [eax]
    Push(c, c.ecx);  // 00787BEC push ecx
    c.ecx = c.esp;  // 00787BED mov ecx, esp
    Push(c, c.edi);  // 00787BEF push edi
    Push(c, c.esi);  // 00787BF0 push esi
    W8(c.ecx, uint8_t(0x1u));  // 00787BF1 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 00787BF4 push ecx
    c.ecx = c.esp;  // 00787BF5 mov ecx, esp
    W32(c.ecx, c.eax);  // 00787BF7 mov [ecx], eax
    CallAt(c, 0x00785C20, 0x00787BFE);  // 00787BF9 call 0x00785C20
    c.eax = R32(0x922078u);  // 00787BFE mov eax, [0x00922078]
    c.esp = c.esp + 0x10u;  // 00787C03 add esp, 0x10
    if (c.eax != 0) {  // 00787C08 jz 0x00787C0F
        c.ecx = c.eax + 0x4u;  // 00787C0A lea ecx, [eax+0x04]
        goto loc_00787C11;  // 00787C0D jmp 0x00787C11
    }
    c.ecx = 0u;  // 00787C0F xor ecx, ecx
loc_00787C11:
    c.eax = 0x4E286D9u;  // 00787C11 mov eax, 0x4E286D9
    Push(c, c.eax);  // 00787C16 push eax
    Push(c, c.ecx);  // 00787C17 push ecx
    c.ecx = R32(c.ecx);  // 00787C18 mov ecx, [ecx]
    c.eax = c.esp;  // 00787C1A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00787C1C mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00787C20 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00787C27);  // 00787C22 call 0x0011E570
    c.edx = R32(0x922078u);  // 00787C27 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x918u);  // 00787C2D mov eax, [edx+0x918]
    Push(c, c.eax);  // 00787C33 push eax
    CallAt(c, 0x0011DB20, 0x00787C39);  // 00787C34 call 0x0011DB20
    c.esi = c.eax;  // 00787C39 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00787C3B add esp, 0x0C
    if (c.esi == 0) {  // 00787C40 jnz 0x00787C47
        c.esi = 0x922E94u;  // 00787C42 mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 00787C47 push 0xAA24D8BA
    c.ecx = c.esi;  // 00787C4C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00787C53);  // 00787C4E call 0x0011DB70
    if (c.eax == 0) {  // 00787C55 jnz 0x00787C69
        c.eax = R32(0x922EC0u);  // 00787C57 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00787C5C push eax
        Push(c, 0xAA24D8BAu);  // 00787C5D push 0xAA24D8BA
        c.ecx = c.esi;  // 00787C62 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00787C69);  // 00787C64 call 0x0011EA10
    }
    W32(c.eax, 0x5u);  // 00787C69 mov dword ptr [eax], 0x05
    c.eax = R32(0x922078u);  // 00787C6F mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x878u);  // 00787C74 mov eax, [eax+0x878]
    Push(c, c.eax);  // 00787C7A push eax
    CallAt(c, 0x0011DB20, 0x00787C80);  // 00787C7B call 0x0011DB20
    c.esi = c.eax;  // 00787C80 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00787C82 add esp, 0x04
    if (c.esi == 0) {  // 00787C87 jnz 0x00787C8E
        c.esi = 0x922E94u;  // 00787C89 mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 00787C8E push 0xAA24D8BA
    c.ecx = c.esi;  // 00787C93 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00787C9A);  // 00787C95 call 0x0011DB70
    if (c.eax == 0) {  // 00787C9C jnz 0x00787CB0
        c.eax = R32(0x922EC0u);  // 00787C9E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00787CA3 push eax
        Push(c, 0xAA24D8BAu);  // 00787CA4 push 0xAA24D8BA
        c.ecx = c.esi;  // 00787CA9 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00787CB0);  // 00787CAB call 0x0011EA10
    }
    W32(c.eax, 0x5u);  // 00787CB0 mov dword ptr [eax], 0x05
    c.ecx = R32(0x922078u);  // 00787CB6 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x918u);  // 00787CBC mov edx, [ecx+0x918]
    Push(c, c.edx);  // 00787CC2 push edx
    CallAt(c, R32(0x922880u), 0x00787CC9);  // 00787CC3 call [0x00922880]
    c.eax = R32(0x922078u);  // 00787CC9 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x878u);  // 00787CCE mov ecx, [eax+0x878]
    Push(c, c.ecx);  // 00787CD4 push ecx
    CallAt(c, R32(0x922880u), 0x00787CDB);  // 00787CD5 call [0x00922880]
    c.edx = R32(0x922078u);  // 00787CDB mov edx, [0x00922078]
    c.esi = R32(c.edx + 0x918u);  // 00787CE1 mov esi, [edx+0x918]
    Push(c, 0x10u);  // 00787CE7 push 0x10
    CallAt(c, R32(0x922928u), 0x00787CEF);  // 00787CE9 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00787CEF add esp, 0x0C
    ua = c.eax;
    c.edi = 0x77CD50u;  // 00787CF4 mov edi, 0x77CD50
    if (ua != 0) {  // 00787CF9 jz 0x00787D10
        W32(c.eax, 0x7F4B00u);  // 00787CFB mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, c.edi);  // 00787D01 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00787D04 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A73u);  // 00787D07 mov dword ptr [eax+0x0C], 0xCD170A73
        goto loc_00787D12;  // 00787D0E jmp 0x00787D12
    }
    c.eax = 0u;  // 00787D10 xor eax, eax
loc_00787D12:
    Push(c, 0x0u);  // 00787D12 push 0x00
    Push(c, c.eax);  // 00787D14 push eax
    Push(c, c.esi);  // 00787D15 push esi
    Push(c, 0x0u);  // 00787D16 push 0x00
    Push(c, 0x0u);  // 00787D18 push 0x00
    Push(c, 0x0u);  // 00787D1A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00787D22);  // 00787D1C call [0x0092216C]
    c.eax = R32(0x922078u);  // 00787D22 mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x878u);  // 00787D27 mov esi, [eax+0x878]
    Push(c, 0x10u);  // 00787D2D push 0x10
    CallAt(c, R32(0x922928u), 0x00787D35);  // 00787D2F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00787D35 add esp, 0x1C
    if (c.eax != 0) {  // 00787D3A jz 0x00787D51
        W32(c.eax, 0x7F4B00u);  // 00787D3C mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, c.edi);  // 00787D42 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00787D45 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A70u);  // 00787D48 mov dword ptr [eax+0x0C], 0xCD170A70
        goto loc_00787D53;  // 00787D4F jmp 0x00787D53
    }
    c.eax = 0u;  // 00787D51 xor eax, eax
loc_00787D53:
    Push(c, 0x0u);  // 00787D53 push 0x00
    Push(c, c.eax);  // 00787D55 push eax
    Push(c, c.esi);  // 00787D56 push esi
    Push(c, 0x0u);  // 00787D57 push 0x00
    Push(c, 0x0u);  // 00787D59 push 0x00
    Push(c, 0x0u);  // 00787D5B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00787D63);  // 00787D5D call [0x0092216C]
    Push(c, 0x3F800000u);  // 00787D63 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00787D6D);  // 00787D68 call 0x0011E4F0
    c.ecx = R32(0x922078u);  // 00787D6D mov ecx, [0x00922078]
    c.esi = R32(c.ecx + 0x918u);  // 00787D73 mov esi, [ecx+0x918]
    Push(c, 0x10u);  // 00787D79 push 0x10
    CallAt(c, R32(0x922928u), 0x00787D81);  // 00787D7B call [0x00922928]
    c.esp = c.esp + 0x20u;  // 00787D81 add esp, 0x20
    if (c.eax != 0) {  // 00787D86 jz 0x00787D9E
        W32(c.eax, 0x7F4ADCu);  // 00787D88 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x7685C0u);  // 00787D8E mov dword ptr [eax+0x04], 0x7685C0
        W32(c.eax + 0x8u, c.esi);  // 00787D95 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 00787D98 mov byte ptr [eax+0x0C], 0x01
        goto loc_00787DA0;  // 00787D9C jmp 0x00787DA0
    }
    c.eax = 0u;  // 00787D9E xor eax, eax
loc_00787DA0:
    Push(c, 0x0u);  // 00787DA0 push 0x00
    Push(c, c.eax);  // 00787DA2 push eax
    Push(c, c.esi);  // 00787DA3 push esi
    Push(c, 0x0u);  // 00787DA4 push 0x00
    Push(c, 0x0u);  // 00787DA6 push 0x00
    Push(c, 0x0u);  // 00787DA8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00787DB0);  // 00787DAA call [0x0092216C]
    c.eax = R32(0x922078u);  // 00787DB0 mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x878u);  // 00787DB5 mov esi, [eax+0x878]
    Push(c, 0x14u);  // 00787DBB push 0x14
    c.edi = c.eax + 0x918u;  // 00787DBD lea edi, [eax+0x918]
    CallAt(c, R32(0x922928u), 0x00787DC9);  // 00787DC3 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00787DC9 add esp, 0x1C
    if (c.eax != 0) {  // 00787DCE jz 0x00787DEB
        W32(c.eax, 0x802434u);  // 00787DD0 mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, 0x7683E0u);  // 00787DD6 mov dword ptr [eax+0x04], 0x7683E0
        W32(c.eax + 0x8u, c.esi);  // 00787DDD mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 00787DE0 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 00787DE2 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 00787DE5 mov byte ptr [eax+0x10], 0x01
        goto loc_00787DED;  // 00787DE9 jmp 0x00787DED
    }
    c.eax = 0u;  // 00787DEB xor eax, eax
loc_00787DED:
    Push(c, 0x0u);  // 00787DED push 0x00
    Push(c, c.eax);  // 00787DEF push eax
    Push(c, c.esi);  // 00787DF0 push esi
    Push(c, 0x0u);  // 00787DF1 push 0x00
    Push(c, 0x0u);  // 00787DF3 push 0x00
    Push(c, 0x0u);  // 00787DF5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00787DFD);  // 00787DF7 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00787DFD add esp, 0x14
    c.ecx = c.esp;  // 00787E00 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00787E02 mov [esp+0x10], esp
    Push(c, 0x820920u);  // 00787E06 push 0x820920
    CallAt(c, 0x0011EB50, 0x00787E10);  // 00787E0B call 0x0011EB50
    CallAt(c, 0x007669E0, 0x00787E15);  // 00787E10 call 0x007669E0
    c.ecx = R32(0x92208Cu);  // 00787E15 mov ecx, [0x0092208C]
    c.eax = c.esp;  // 00787E1B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00787E1D mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00787E21 mov [eax], ecx
    CallAt(c, 0x00767300, 0x00787E28);  // 00787E23 call 0x00767300
    c.eax = R32(0x922078u);  // 00787E28 mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 00787E2D add esp, 0x04
    if (c.eax != 0) {  // 00787E32 jz 0x00787E39
        c.eax = c.eax + 0x4u;  // 00787E34 add eax, 0x04
        goto loc_00787E3B;  // 00787E37 jmp 0x00787E3B
    }
    c.eax = 0u;  // 00787E39 xor eax, eax
loc_00787E3B:
    c.esi = R32(c.eax);  // 00787E3B mov esi, [eax]
    Push(c, 0xCu);  // 00787E3D push 0x0C
    CallAt(c, R32(0x922928u), 0x00787E45);  // 00787E3F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00787E45 add esp, 0x04
    if (c.eax != 0) {  // 00787E4A jz 0x00787E5E
        W32(c.eax, 0x7F5BA0u);  // 00787E4C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x783BE0u);  // 00787E52 mov dword ptr [eax+0x04], 0x783BE0
        W32(c.eax + 0x8u, c.esi);  // 00787E59 mov [eax+0x08], esi
        goto loc_00787E60;  // 00787E5C jmp 0x00787E60
    }
    c.eax = 0u;  // 00787E5E xor eax, eax
loc_00787E60:
    Push(c, 0x0u);  // 00787E60 push 0x00
    Push(c, c.eax);  // 00787E62 push eax
    Push(c, c.esi);  // 00787E63 push esi
    Push(c, 0x0u);  // 00787E64 push 0x00
    Push(c, 0x0u);  // 00787E66 push 0x00
    Push(c, 0x0u);  // 00787E68 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00787E70);  // 00787E6A call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 00787E70 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00787E74 add esp, 0x18
    c.edi = Pop(c);  // 00787E77 pop edi
    W32(c.fs_base, c.ecx);  // 00787E78 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00787E7F pop esi
    c.esp = c.esp + 0x14u;  // 00787E80 add esp, 0x14
    return Ret(c);  // 00787E83 ret
}

// BroLvl_buchholz_Ev2Chain0_WaitTill_788A40 (00788A40): the texts targetname, md_3, md_12, ev2_chain0; calls ScriptString_FromText, ScriptString_Release, BroLvl_buchholz_SpawnSherman, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Wait, BroLvl_buchholz_SetSightFlagsLoop, BroLvl_buchholz_SentientsInArray; the script interface's 0x922200, 0x9221D0, 0x922880, 0x922928, 0x92216C; an SEH frame (the same code as BroLvl_buchholz_Ev2Chain0_WaitTill_787AF0, 0x00787AF0, of BUCHHOLZ)
void BroLvl_buchholz_Ev2Chain0_WaitTill_788A40(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00788A40 push 0xFFFFFFFF
    Push(c, 0x36953Du);  // 00788A42 push 0x36953D
    c.eax = R32(c.fs_base);  // 00788A47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00788A4D push eax
    W32(c.fs_base, c.esp);  // 00788A4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00788A55 sub esp, 0x08
    Push(c, c.esi);  // 00788A58 push esi
    Push(c, c.edi);  // 00788A59 push edi
    Push(c, 0xA6C1AAA8u);  // 00788A5A push 0xA6C1AAA8
    CallAt(c, R32(0x922200u), 0x00788A65);  // 00788A5F call [0x00922200]
    c.esp = c.esp + 0x4u;  // 00788A65 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00788A68 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00788A6D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00788A76);  // 00788A71 call 0x0011EB50
    Push(c, 0x821FD8u);  // 00788A76 push 0x821FD8
    c.ecx = c.esp + 0xCu;  // 00788A7B lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0x0u);  // 00788A7F mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x00788A8C);  // 00788A87 call 0x0011EB50
    Push(c, 0x0u);  // 00788A8C push 0x00
    Push(c, 0x0u);  // 00788A8E push 0x00
    c.eax = c.esp + 0x14u;  // 00788A90 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00788A94 push eax
    c.ecx = c.esp + 0x14u;  // 00788A95 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00788A99 push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00788A9A mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221D0u), 0x00788AA5);  // 00788A9F call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00788AA5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00788AA8 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00788AAC mov esi, eax
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00788AAE mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x00788AB8);  // 00788AB3 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00788AB8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00788ABC mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00788AC9);  // 00788AC4 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00788AC9 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00788ACE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00788AD7);  // 00788AD2 call 0x0011EB50
    Push(c, 0x7F81E4u);  // 00788AD7 push 0x7F81E4
    c.ecx = c.esp + 0x10u;  // 00788ADC lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0x2u);  // 00788AE0 mov dword ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011EB50, 0x00788AED);  // 00788AE8 call 0x0011EB50
    Push(c, 0x0u);  // 00788AED push 0x00
    Push(c, 0x0u);  // 00788AEF push 0x00
    c.edx = c.esp + 0x10u;  // 00788AF1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00788AF5 push edx
    c.eax = c.esp + 0x18u;  // 00788AF6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00788AFA push eax
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 00788AFB mov byte ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9221D0u), 0x00788B06);  // 00788B00 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00788B06 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00788B09 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00788B0D mov edi, eax
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 00788B0F mov byte ptr [esp+0x18], 0x02
    CallAt(c, 0x0011D640, 0x00788B19);  // 00788B14 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00788B19 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00788B1D mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00788B2A);  // 00788B25 call 0x0011D640
    c.eax = R32(0x922078u);  // 00788B2A mov eax, [0x00922078]
    if (c.eax != 0) {  // 00788B31 jz 0x00788B38
        c.eax = c.eax + 0x4u;  // 00788B33 add eax, 0x04
        goto loc_00788B3A;  // 00788B36 jmp 0x00788B3A
    }
    c.eax = 0u;  // 00788B38 xor eax, eax
loc_00788B3A:
    c.eax = R32(c.eax);  // 00788B3A mov eax, [eax]
    Push(c, c.ecx);  // 00788B3C push ecx
    c.ecx = c.esp;  // 00788B3D mov ecx, esp
    Push(c, c.edi);  // 00788B3F push edi
    Push(c, c.esi);  // 00788B40 push esi
    W8(c.ecx, uint8_t(0x1u));  // 00788B41 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 00788B44 push ecx
    c.ecx = c.esp;  // 00788B45 mov ecx, esp
    W32(c.ecx, c.eax);  // 00788B47 mov [ecx], eax
    CallAt(c, 0x00785C20, 0x00788B4E);  // 00788B49 call 0x00785C20
    c.eax = R32(0x922078u);  // 00788B4E mov eax, [0x00922078]
    c.esp = c.esp + 0x10u;  // 00788B53 add esp, 0x10
    if (c.eax != 0) {  // 00788B58 jz 0x00788B5F
        c.ecx = c.eax + 0x4u;  // 00788B5A lea ecx, [eax+0x04]
        goto loc_00788B61;  // 00788B5D jmp 0x00788B61
    }
    c.ecx = 0u;  // 00788B5F xor ecx, ecx
loc_00788B61:
    c.eax = 0x4E286D9u;  // 00788B61 mov eax, 0x4E286D9
    Push(c, c.eax);  // 00788B66 push eax
    Push(c, c.ecx);  // 00788B67 push ecx
    c.ecx = R32(c.ecx);  // 00788B68 mov ecx, [ecx]
    c.eax = c.esp;  // 00788B6A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00788B6C mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00788B70 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00788B77);  // 00788B72 call 0x0011E570
    c.edx = R32(0x922078u);  // 00788B77 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x918u);  // 00788B7D mov eax, [edx+0x918]
    Push(c, c.eax);  // 00788B83 push eax
    CallAt(c, 0x0011DB20, 0x00788B89);  // 00788B84 call 0x0011DB20
    c.esi = c.eax;  // 00788B89 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00788B8B add esp, 0x0C
    if (c.esi == 0) {  // 00788B90 jnz 0x00788B97
        c.esi = 0x922E94u;  // 00788B92 mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 00788B97 push 0xAA24D8BA
    c.ecx = c.esi;  // 00788B9C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00788BA3);  // 00788B9E call 0x0011DB70
    if (c.eax == 0) {  // 00788BA5 jnz 0x00788BB9
        c.eax = R32(0x922EC0u);  // 00788BA7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00788BAC push eax
        Push(c, 0xAA24D8BAu);  // 00788BAD push 0xAA24D8BA
        c.ecx = c.esi;  // 00788BB2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00788BB9);  // 00788BB4 call 0x0011EA10
    }
    W32(c.eax, 0x5u);  // 00788BB9 mov dword ptr [eax], 0x05
    c.eax = R32(0x922078u);  // 00788BBF mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x878u);  // 00788BC4 mov eax, [eax+0x878]
    Push(c, c.eax);  // 00788BCA push eax
    CallAt(c, 0x0011DB20, 0x00788BD0);  // 00788BCB call 0x0011DB20
    c.esi = c.eax;  // 00788BD0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00788BD2 add esp, 0x04
    if (c.esi == 0) {  // 00788BD7 jnz 0x00788BDE
        c.esi = 0x922E94u;  // 00788BD9 mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 00788BDE push 0xAA24D8BA
    c.ecx = c.esi;  // 00788BE3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00788BEA);  // 00788BE5 call 0x0011DB70
    if (c.eax == 0) {  // 00788BEC jnz 0x00788C00
        c.eax = R32(0x922EC0u);  // 00788BEE mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00788BF3 push eax
        Push(c, 0xAA24D8BAu);  // 00788BF4 push 0xAA24D8BA
        c.ecx = c.esi;  // 00788BF9 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00788C00);  // 00788BFB call 0x0011EA10
    }
    W32(c.eax, 0x5u);  // 00788C00 mov dword ptr [eax], 0x05
    c.ecx = R32(0x922078u);  // 00788C06 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x918u);  // 00788C0C mov edx, [ecx+0x918]
    Push(c, c.edx);  // 00788C12 push edx
    CallAt(c, R32(0x922880u), 0x00788C19);  // 00788C13 call [0x00922880]
    c.eax = R32(0x922078u);  // 00788C19 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x878u);  // 00788C1E mov ecx, [eax+0x878]
    Push(c, c.ecx);  // 00788C24 push ecx
    CallAt(c, R32(0x922880u), 0x00788C2B);  // 00788C25 call [0x00922880]
    c.edx = R32(0x922078u);  // 00788C2B mov edx, [0x00922078]
    c.esi = R32(c.edx + 0x918u);  // 00788C31 mov esi, [edx+0x918]
    Push(c, 0x10u);  // 00788C37 push 0x10
    CallAt(c, R32(0x922928u), 0x00788C3F);  // 00788C39 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00788C3F add esp, 0x0C
    ua = c.eax;
    c.edi = 0x77CD50u;  // 00788C44 mov edi, 0x77CD50
    if (ua != 0) {  // 00788C49 jz 0x00788C60
        W32(c.eax, 0x7F4B00u);  // 00788C4B mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, c.edi);  // 00788C51 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00788C54 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A73u);  // 00788C57 mov dword ptr [eax+0x0C], 0xCD170A73
        goto loc_00788C62;  // 00788C5E jmp 0x00788C62
    }
    c.eax = 0u;  // 00788C60 xor eax, eax
loc_00788C62:
    Push(c, 0x0u);  // 00788C62 push 0x00
    Push(c, c.eax);  // 00788C64 push eax
    Push(c, c.esi);  // 00788C65 push esi
    Push(c, 0x0u);  // 00788C66 push 0x00
    Push(c, 0x0u);  // 00788C68 push 0x00
    Push(c, 0x0u);  // 00788C6A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00788C72);  // 00788C6C call [0x0092216C]
    c.eax = R32(0x922078u);  // 00788C72 mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x878u);  // 00788C77 mov esi, [eax+0x878]
    Push(c, 0x10u);  // 00788C7D push 0x10
    CallAt(c, R32(0x922928u), 0x00788C85);  // 00788C7F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00788C85 add esp, 0x1C
    if (c.eax != 0) {  // 00788C8A jz 0x00788CA1
        W32(c.eax, 0x7F4B00u);  // 00788C8C mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, c.edi);  // 00788C92 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00788C95 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A70u);  // 00788C98 mov dword ptr [eax+0x0C], 0xCD170A70
        goto loc_00788CA3;  // 00788C9F jmp 0x00788CA3
    }
    c.eax = 0u;  // 00788CA1 xor eax, eax
loc_00788CA3:
    Push(c, 0x0u);  // 00788CA3 push 0x00
    Push(c, c.eax);  // 00788CA5 push eax
    Push(c, c.esi);  // 00788CA6 push esi
    Push(c, 0x0u);  // 00788CA7 push 0x00
    Push(c, 0x0u);  // 00788CA9 push 0x00
    Push(c, 0x0u);  // 00788CAB push 0x00
    CallAt(c, R32(0x92216Cu), 0x00788CB3);  // 00788CAD call [0x0092216C]
    Push(c, 0x3F800000u);  // 00788CB3 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00788CBD);  // 00788CB8 call 0x0011E4F0
    c.ecx = R32(0x922078u);  // 00788CBD mov ecx, [0x00922078]
    c.esi = R32(c.ecx + 0x918u);  // 00788CC3 mov esi, [ecx+0x918]
    Push(c, 0x10u);  // 00788CC9 push 0x10
    CallAt(c, R32(0x922928u), 0x00788CD1);  // 00788CCB call [0x00922928]
    c.esp = c.esp + 0x20u;  // 00788CD1 add esp, 0x20
    if (c.eax != 0) {  // 00788CD6 jz 0x00788CEE
        W32(c.eax, 0x7F4ADCu);  // 00788CD8 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x7685C0u);  // 00788CDE mov dword ptr [eax+0x04], 0x7685C0
        W32(c.eax + 0x8u, c.esi);  // 00788CE5 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 00788CE8 mov byte ptr [eax+0x0C], 0x01
        goto loc_00788CF0;  // 00788CEC jmp 0x00788CF0
    }
    c.eax = 0u;  // 00788CEE xor eax, eax
loc_00788CF0:
    Push(c, 0x0u);  // 00788CF0 push 0x00
    Push(c, c.eax);  // 00788CF2 push eax
    Push(c, c.esi);  // 00788CF3 push esi
    Push(c, 0x0u);  // 00788CF4 push 0x00
    Push(c, 0x0u);  // 00788CF6 push 0x00
    Push(c, 0x0u);  // 00788CF8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00788D00);  // 00788CFA call [0x0092216C]
    c.eax = R32(0x922078u);  // 00788D00 mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x878u);  // 00788D05 mov esi, [eax+0x878]
    Push(c, 0x14u);  // 00788D0B push 0x14
    c.edi = c.eax + 0x918u;  // 00788D0D lea edi, [eax+0x918]
    CallAt(c, R32(0x922928u), 0x00788D19);  // 00788D13 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00788D19 add esp, 0x1C
    if (c.eax != 0) {  // 00788D1E jz 0x00788D3B
        W32(c.eax, 0x802434u);  // 00788D20 mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, 0x7683E0u);  // 00788D26 mov dword ptr [eax+0x04], 0x7683E0
        W32(c.eax + 0x8u, c.esi);  // 00788D2D mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 00788D30 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 00788D32 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 00788D35 mov byte ptr [eax+0x10], 0x01
        goto loc_00788D3D;  // 00788D39 jmp 0x00788D3D
    }
    c.eax = 0u;  // 00788D3B xor eax, eax
loc_00788D3D:
    Push(c, 0x0u);  // 00788D3D push 0x00
    Push(c, c.eax);  // 00788D3F push eax
    Push(c, c.esi);  // 00788D40 push esi
    Push(c, 0x0u);  // 00788D41 push 0x00
    Push(c, 0x0u);  // 00788D43 push 0x00
    Push(c, 0x0u);  // 00788D45 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00788D4D);  // 00788D47 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00788D4D add esp, 0x14
    c.ecx = c.esp;  // 00788D50 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00788D52 mov [esp+0x10], esp
    Push(c, 0x820920u);  // 00788D56 push 0x820920
    CallAt(c, 0x0011EB50, 0x00788D60);  // 00788D5B call 0x0011EB50
    CallAt(c, 0x007669E0, 0x00788D65);  // 00788D60 call 0x007669E0
    c.ecx = R32(0x92208Cu);  // 00788D65 mov ecx, [0x0092208C]
    c.eax = c.esp;  // 00788D6B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00788D6D mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00788D71 mov [eax], ecx
    CallAt(c, 0x00767300, 0x00788D78);  // 00788D73 call 0x00767300
    c.eax = R32(0x922078u);  // 00788D78 mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 00788D7D add esp, 0x04
    if (c.eax != 0) {  // 00788D82 jz 0x00788D89
        c.eax = c.eax + 0x4u;  // 00788D84 add eax, 0x04
        goto loc_00788D8B;  // 00788D87 jmp 0x00788D8B
    }
    c.eax = 0u;  // 00788D89 xor eax, eax
loc_00788D8B:
    c.esi = R32(c.eax);  // 00788D8B mov esi, [eax]
    Push(c, 0xCu);  // 00788D8D push 0x0C
    CallAt(c, R32(0x922928u), 0x00788D95);  // 00788D8F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00788D95 add esp, 0x04
    if (c.eax != 0) {  // 00788D9A jz 0x00788DAE
        W32(c.eax, 0x7F5BA0u);  // 00788D9C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x783BE0u);  // 00788DA2 mov dword ptr [eax+0x04], 0x783BE0
        W32(c.eax + 0x8u, c.esi);  // 00788DA9 mov [eax+0x08], esi
        goto loc_00788DB0;  // 00788DAC jmp 0x00788DB0
    }
    c.eax = 0u;  // 00788DAE xor eax, eax
loc_00788DB0:
    Push(c, 0x0u);  // 00788DB0 push 0x00
    Push(c, c.eax);  // 00788DB2 push eax
    Push(c, c.esi);  // 00788DB3 push esi
    Push(c, 0x0u);  // 00788DB4 push 0x00
    Push(c, 0x0u);  // 00788DB6 push 0x00
    Push(c, 0x0u);  // 00788DB8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00788DC0);  // 00788DBA call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 00788DC0 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00788DC4 add esp, 0x18
    c.edi = Pop(c);  // 00788DC7 pop edi
    W32(c.fs_base, c.ecx);  // 00788DC8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00788DCF pop esi
    c.esp = c.esp + 0x14u;  // 00788DD0 add esp, 0x14
    return Ret(c);  // 00788DD3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00762230) { decomp::BroLvl_buchholz_ShermanFireAtTarget_WaitNotify_762230(ctx); }
DECOMP_FUNC(00764110) { decomp::BroLvl_buchholz_WaitTill_764110(ctx); }
DECOMP_FUNC(0076EA00) { decomp::BroLvl_buchholz_Ev4Mg42Nest2_RunOnLoop_76EA00(ctx); }
DECOMP_FUNC(0076F940) { decomp::BroLvl_buchholz_WaitTill_76F940(ctx); }
DECOMP_FUNC(007798D0) { decomp::BroLvl_buchholz_Flak88Fire_Wait_7798D0(ctx); }
DECOMP_FUNC(0077D2D0) { decomp::BroLvl_buchholz_WaitFrames_77D2D0(ctx); }
DECOMP_FUNC(00780F90) { decomp::BroLvl_buchholz_PlayerAhead_WaitLoop_780F90(ctx); }
DECOMP_FUNC(007869B0) { decomp::BroLvl_buchholz_CheckpointEvent4_WaitOnObject_7869B0(ctx); }
DECOMP_FUNC(00786D10) { decomp::BroLvl_buchholz_Barnes359To400_WaitTill_786D10(ctx); }
DECOMP_FUNC(007876C0) { decomp::BroLvl_buchholz_PlayerPanzerIV_WaitTillLoop_7876C0(ctx); }
DECOMP_FUNC(00787AF0) { decomp::BroLvl_buchholz_Ev2Chain0_WaitTill_787AF0(ctx); }
DECOMP_FUNC(00788A40) { decomp::BroLvl_buchholz_Ev2Chain0_WaitTill_788A40(ctx); }
