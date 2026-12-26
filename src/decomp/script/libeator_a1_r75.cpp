// script / LIBEATOR mission section, agent 1 round 75: libeator level script functions (one per code shape; the functions of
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

// BroLvl_liberator_WaitFramesLoop_5681A0 (005681A0): calls Scr_WaitFrames; the script interface's 0x922BA0, 0x922660, 0x92265C, 0x9221A4; a loop
void BroLvl_liberator_WaitFramesLoop_5681A0(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x18u;  // 005681A0 sub esp, 0x18
    c.eax = R32(0x921E54u);  // 005681A3 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8E8u);  // 005681A8 mov ecx, [eax+0x8E8]
    Push(c, c.esi);  // 005681AE push esi
    Push(c, c.ecx);  // 005681AF push ecx
    c.edx = c.esp + 0x14u;  // 005681B0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005681B4 push edx
    CallAt(c, R32(0x922BA0u), 0x005681BB);  // 005681B5 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005681BB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005681BD mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005681C0 mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.eax);  // 005681C3 mov [esp+0x14], eax
    c.esi = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 005681C7 cvttss2si esi, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 005681CD add esp, 0x08
    ua = c.esi;
    W32(c.esp + 0x4u, c.ecx);  // 005681D2 mov [esp+0x04], ecx
    W32(c.esp + 0x8u, c.edx);  // 005681D6 mov [esp+0x08], edx
    if (int32_t(ua) <= 0) goto loc_0056822D;  // 005681DA jle 0x0056822D
    Push(c, c.edi);  // 005681DC push edi
    c.edi = c.esi;  // 005681DD mov edi, esi
    c.edi = 0u - c.edi;  // 005681DF neg edi
loc_005681E1:
    Push(c, c.ecx);  // 005681E1 push ecx
    c.ecx = R32(0x921E54u);  // 005681E2 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0x8E8u);  // 005681E8 mov edx, [ecx+0x8E8]
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 005681EE cvtsi2ss xmm0, esi
    W32(c.esp, c.xmm[0].u[0]);  // 005681F2 movss [esp], xmm0
    Push(c, c.edx);  // 005681F7 push edx
    CallAt(c, R32(0x922660u), 0x005681FE);  // 005681F8 call [0x00922660]
    c.eax = R32(0x921E54u);  // 005681FE mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8E8u);  // 00568203 mov ecx, [eax+0x8E8]
    c.esp = c.esp + 0x4u;  // 00568209 add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0056820C cvtsi2ss xmm0, edi
    W32(c.esp, c.xmm[0].u[0]);  // 00568210 movss [esp], xmm0
    Push(c, c.ecx);  // 00568215 push ecx
    CallAt(c, R32(0x92265Cu), 0x0056821C);  // 00568216 call [0x0092265C]
    Push(c, 0x0u);  // 0056821C push 0x00
    CallAt(c, 0x0011E540, 0x00568223);  // 0056821E call 0x0011E540
    c.esp = c.esp + 0xCu;  // 00568223 add esp, 0x0C
    c.esi = c.esi - 1u;  // 00568226 dec esi
    c.edi = c.edi + 1u;  // 00568227 inc edi
    if (int32_t(c.esi) > 0) goto loc_005681E1;  // 0056822A jnle 0x005681E1
    c.edi = Pop(c);  // 0056822C pop edi
loc_0056822D:
    c.eax = R32(0x921E54u);  // 0056822D mov eax, [0x00921E54]
    ua = c.eax;
    c.esi = Pop(c);  // 00568234 pop esi
    if (ua != 0) {  // 00568235 jz 0x0056824D
        c.edx = R32(c.eax + 0x4u);  // 00568237 mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 0056823A add eax, 0x04
        Push(c, 0xDAA98D95u);  // 0056823D push 0xDAA98D95
        Push(c, c.edx);  // 00568242 push edx
        CallAt(c, R32(0x9221A4u), 0x00568249);  // 00568243 call [0x009221A4]
        c.esp = c.esp + 0x20u;  // 00568249 add esp, 0x20
        return Ret(c);  // 0056824C ret
    }
    c.eax = 0u;  // 0056824D xor eax, eax
    c.edx = R32(c.eax);  // 0056824F mov edx, [eax]
    Push(c, 0xDAA98D95u);  // 00568251 push 0xDAA98D95
    Push(c, c.edx);  // 00568256 push edx
    CallAt(c, R32(0x9221A4u), 0x0056825D);  // 00568257 call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0056825D add esp, 0x20
    return Ret(c);  // 00568260 ret
}

// BroLvl_liberator_WaitFramesLoop_568A10 (00568A10): the texts HINT_NONE; calls Scr_WaitFrames, ScriptString_FromText, ScriptString_Release; the script interface's 0x922588, 0x9225B4, 0x9225C0, 0x922568; a loop; an SEH frame
void BroLvl_liberator_WaitFramesLoop_568A10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00568A10 push 0xFFFFFFFF
    Push(c, 0x34C0E4u);  // 00568A12 push 0x34C0E4
    c.eax = R32(c.fs_base);  // 00568A17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00568A1D push eax
    W32(c.fs_base, c.esp);  // 00568A1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00568A25 push ecx
    c.eax = R32(0x921E54u);  // 00568A26 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD4u);  // 00568A2B mov eax, [eax+0xCD4]
    Push(c, c.eax);  // 00568A31 push eax
    CallAt(c, R32(0x922588u), 0x00568A38);  // 00568A32 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 00568A38 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 00568A3E add esp, 0x04
    if (c.eax != c.ecx) goto loc_00568A6C;  // 00568A43 jnz 0x00568A6C
loc_00568A45:
    Push(c, 0x0u);  // 00568A45 push 0x00
    CallAt(c, 0x0011E540, 0x00568A4C);  // 00568A47 call 0x0011E540
    c.ecx = R32(0x921E54u);  // 00568A4C mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCD4u);  // 00568A52 mov eax, [ecx+0xCD4]
    Push(c, c.eax);  // 00568A58 push eax
    CallAt(c, R32(0x922588u), 0x00568A5F);  // 00568A59 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 00568A5F mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 00568A65 add esp, 0x08
    if (c.eax == c.ecx) goto loc_00568A45;  // 00568A6A jz 0x00568A45
loc_00568A6C:
    Push(c, 0x83B134u);  // 00568A6C push 0x83B134
    c.ecx = c.esp + 0x4u;  // 00568A71 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00568A7A);  // 00568A75 call 0x0011EB50
    c.edx = R32(0x921E54u);  // 00568A7A mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD8u);  // 00568A80 mov eax, [edx+0xCD8]
    c.ecx = c.esp;  // 00568A86 lea ecx, [esp]
    Push(c, c.ecx);  // 00568A89 push ecx
    Push(c, c.eax);  // 00568A8A push eax
    W32(c.esp + 0x14u, 0x0u);  // 00568A8B mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x9225B4u), 0x00568A99);  // 00568A93 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 00568A99 add esp, 0x08
    c.ecx = c.esp;  // 00568A9C lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00568A9F mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00568AAC);  // 00568AA7 call 0x0011D640
    c.edx = R32(0x921E54u);  // 00568AAC mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD8u);  // 00568AB2 mov eax, [edx+0xCD8]
    Push(c, 0x2B53C51Bu);  // 00568AB8 push 0x2B53C51B
    Push(c, c.eax);  // 00568ABD push eax
    CallAt(c, R32(0x9225C0u), 0x00568AC4);  // 00568ABE call [0x009225C0]
    c.ecx = R32(0x921E54u);  // 00568AC4 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xCD8u);  // 00568ACA mov edx, [ecx+0xCD8]
    Push(c, c.edx);  // 00568AD0 push edx
    CallAt(c, R32(0x922568u), 0x00568AD7);  // 00568AD1 call [0x00922568]
    c.ecx = R32(c.esp + 0x10u);  // 00568AD7 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00568ADB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00568AE2 add esp, 0x1C
    return Ret(c);  // 00568AE5 ret
}

// BroLvl_liberator_WaitTillLoop_56A470 (0056A470): a piece of FUN_0056a370 (+0x100); the texts death; calls Scr_EndOnString, Scr_WaitTill; the script interface's 0x922188, 0x922BA0, 0x922B20, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitTillLoop_56A470(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 0056A470 sub esp, 0x30
    Push(c, c.ebx);  // 0056A473 push ebx
    Push(c, c.esi);  // 0056A474 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 0056A475 mov esi, [esp+0x3C]
    Push(c, c.edi);  // 0056A479 push edi
    Push(c, 0x831F60u);  // 0056A47A push 0x831F60
    Push(c, c.ecx);  // 0056A47F push ecx
    c.eax = c.esp;  // 0056A480 mov eax, esp
    W32(c.eax, c.esi);  // 0056A482 mov [eax], esi
    CallAt(c, 0x0011D930, 0x0056A489);  // 0056A484 call 0x0011D930
    Push(c, 0x25C145F6u);  // 0056A489 push 0x25C145F6
    Push(c, c.esi);  // 0056A48E push esi
    CallAt(c, R32(0x922188u), 0x0056A495);  // 0056A48F call [0x00922188]
    c.esp = c.esp + 0x10u;  // 0056A495 add esp, 0x10
    c.ebx = 0x6A3BCC1u;  // 0056A498 mov ebx, 0x6A3BCC1
    c.ecx = c.ecx;  // 0056A49D lea ecx, [ecx]
loc_0056A4A0:
    c.edi = R32(0x8C9134u);  // 0056A4A0 mov edi, [0x008C9134]
    c.eax = c.esp + 0x24u;  // 0056A4A6 lea eax, [esp+0x24]
    Push(c, c.esi);  // 0056A4AA push esi
    Push(c, c.eax);  // 0056A4AB push eax
    CallAt(c, R32(0x922BA0u), 0x0056A4B2);  // 0056A4AC call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056A4B2 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0056A4B4 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0056A4B8 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 0056A4BB mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 0056A4BF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 0056A4C2 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 0056A4C6 push esi
    Push(c, c.ecx);  // 0056A4C7 push ecx
    W32(c.esp + 0x24u, c.eax);  // 0056A4C8 mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x0056A4D2);  // 0056A4CC call [0x00922B20]
    c.edx = R32(c.eax);  // 0056A4D2 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0056A4D4 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0056A4D8 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0056A4DB mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0056A4DF mov edx, [eax+0x08]
    Push(c, c.edi);  // 0056A4E2 push edi
    c.eax = c.esp + 0x20u;  // 0056A4E3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0056A4E7 push eax
    c.ecx = c.esp + 0x30u;  // 0056A4E8 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0056A4EC push ecx
    Push(c, 0x6A3BCC1u);  // 0056A4ED push 0x6A3BCC1
    Push(c, c.esi);  // 0056A4F2 push esi
    W32(c.esp + 0x44u, c.edx);  // 0056A4F3 mov [esp+0x44], edx
    CallAt(c, R32(0x9224C0u), 0x0056A4FD);  // 0056A4F7 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0056A4FD add esp, 0x24
    Push(c, c.ebx);  // 0056A500 push ebx
    Push(c, c.ecx);  // 0056A501 push ecx
    c.eax = c.esp;  // 0056A502 mov eax, esp
    W32(c.eax, c.esi);  // 0056A504 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056A50B);  // 0056A506 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0056A50B add esp, 0x08
    goto loc_0056A4A0;  // 0056A50E jmp 0x0056A4A0
}

// BroLvl_liberator_WaitTillLoop_56A510 (0056A510): a piece of FUN_0056a370 (+0x1A0); the texts death; calls Scr_EndOnString, Scr_WaitTill; the script interface's 0x922188, 0x922BA0, 0x922B20, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitTillLoop_56A510(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 0056A510 sub esp, 0x30
    Push(c, c.ebx);  // 0056A513 push ebx
    Push(c, c.esi);  // 0056A514 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 0056A515 mov esi, [esp+0x3C]
    Push(c, c.edi);  // 0056A519 push edi
    Push(c, 0x831F60u);  // 0056A51A push 0x831F60
    Push(c, c.ecx);  // 0056A51F push ecx
    c.eax = c.esp;  // 0056A520 mov eax, esp
    W32(c.eax, c.esi);  // 0056A522 mov [eax], esi
    CallAt(c, 0x0011D930, 0x0056A529);  // 0056A524 call 0x0011D930
    Push(c, 0x25C145F6u);  // 0056A529 push 0x25C145F6
    Push(c, c.esi);  // 0056A52E push esi
    CallAt(c, R32(0x922188u), 0x0056A535);  // 0056A52F call [0x00922188]
    c.eax = R32(0x921E54u);  // 0056A535 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 0056A53A add esp, 0x10
    if (c.eax != 0) {  // 0056A53F jz 0x0056A546
        c.eax = c.eax + 0x4u;  // 0056A541 add eax, 0x04
        goto loc_0056A548;  // 0056A544 jmp 0x0056A548
    }
    c.eax = 0u;  // 0056A546 xor eax, eax
loc_0056A548:
    c.eax = R32(c.eax);  // 0056A548 mov eax, [eax]
    Push(c, 0xABC3C85Au);  // 0056A54A push 0xABC3C85A
    Push(c, c.eax);  // 0056A54F push eax
    CallAt(c, R32(0x922188u), 0x0056A556);  // 0056A550 call [0x00922188]
    c.ebx = 0x6A3BCC1u;  // 0056A556 mov ebx, 0x6A3BCC1
loc_0056A55B:
    c.edi = R32(0x8C91B8u);  // 0056A55B mov edi, [0x008C91B8]
    c.esp = c.esp + 0x8u;  // 0056A561 add esp, 0x08
    c.eax = c.esp + 0x24u;  // 0056A564 lea eax, [esp+0x24]
    Push(c, c.esi);  // 0056A568 push esi
    Push(c, c.eax);  // 0056A569 push eax
    CallAt(c, R32(0x922BA0u), 0x0056A570);  // 0056A56A call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056A570 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0056A572 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0056A576 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 0056A579 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 0056A57D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 0056A580 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 0056A584 push esi
    Push(c, c.ecx);  // 0056A585 push ecx
    W32(c.esp + 0x24u, c.eax);  // 0056A586 mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x0056A590);  // 0056A58A call [0x00922B20]
    c.edx = R32(c.eax);  // 0056A590 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0056A592 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0056A596 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0056A599 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0056A59D mov edx, [eax+0x08]
    Push(c, c.edi);  // 0056A5A0 push edi
    c.eax = c.esp + 0x20u;  // 0056A5A1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0056A5A5 push eax
    c.ecx = c.esp + 0x30u;  // 0056A5A6 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0056A5AA push ecx
    Push(c, 0x6A3BCC1u);  // 0056A5AB push 0x6A3BCC1
    Push(c, c.esi);  // 0056A5B0 push esi
    W32(c.esp + 0x44u, c.edx);  // 0056A5B1 mov [esp+0x44], edx
    CallAt(c, R32(0x9224C0u), 0x0056A5BB);  // 0056A5B5 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0056A5BB add esp, 0x24
    Push(c, c.ebx);  // 0056A5BE push ebx
    Push(c, c.ecx);  // 0056A5BF push ecx
    c.eax = c.esp;  // 0056A5C0 mov eax, esp
    W32(c.eax, c.esi);  // 0056A5C2 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056A5C9);  // 0056A5C4 call 0x0011E570
    goto loc_0056A55B;  // 0056A5C9 jmp 0x0056A55B
}

// BroLvl_liberator_CheckNoLock_WaitFramesLoop_56CCA0 (0056CCA0): a piece of BroLvl_liberator_CheckNoLock (+0x4B0); the texts No targetname defined; calls ScrHandle_GetString2B50, ScriptString_Release, ScrCall_SendGameMessageBoldCStr_KASSPASS, Scr_WaitFrames; the script interface's 0x922188; a loop; an SEH frame
void BroLvl_liberator_CheckNoLock_WaitFramesLoop_56CCA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0056CCA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0056CCA6 push 0xFFFFFFFF
    Push(c, 0x34C1CEu);  // 0056CCA8 push 0x34C1CE
    Push(c, c.eax);  // 0056CCAD push eax
    W32(c.fs_base, c.esp);  // 0056CCAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0056CCB5 sub esp, 0x08
    Push(c, c.ebx);  // 0056CCB8 push ebx
    Push(c, c.esi);  // 0056CCB9 push esi
    c.esi = R32(c.esp + 0x20u);  // 0056CCBA mov esi, [esp+0x20]
    Push(c, 0x6730AE8u);  // 0056CCBE push 0x6730AE8
    Push(c, c.esi);  // 0056CCC3 push esi
    CallAt(c, R32(0x922188u), 0x0056CCCA);  // 0056CCC4 call [0x00922188]
    Push(c, 0x485DE552u);  // 0056CCCA push 0x485DE552
    Push(c, c.esi);  // 0056CCCF push esi
    CallAt(c, R32(0x922188u), 0x0056CCD6);  // 0056CCD0 call [0x00922188]
    Push(c, 0x8C6E48C1u);  // 0056CCD6 push 0x8C6E48C1
    Push(c, c.esi);  // 0056CCDB push esi
    CallAt(c, R32(0x922188u), 0x0056CCE2);  // 0056CCDC call [0x00922188]
    c.esp = c.esp + 0x18u;  // 0056CCE2 add esp, 0x18
    c.eax = c.esp + 0x8u;  // 0056CCE5 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0056CCE9 push eax
    c.ecx = c.esp + 0x24u;  // 0056CCEA lea ecx, [esp+0x24]
    CallAt(c, 0x00119EF0, 0x0056CCF3);  // 0056CCEE call 0x00119EF0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x8u;  // 0056CCF6 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0056CCFA setz bl
    CallAt(c, 0x0011D640, 0x0056CD02);  // 0056CCFD call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0056CD04 jz 0x0056CD24
        Push(c, 0x805610u);  // 0056CD06 push 0x805610
        CallAt(c, 0x0052CD50, 0x0056CD10);  // 0056CD0B call 0x0052CD50
        c.ecx = R32(c.esp + 0x14u);  // 0056CD10 mov ecx, [esp+0x14]
        c.esp = c.esp + 0x4u;  // 0056CD14 add esp, 0x04
        c.esi = Pop(c);  // 0056CD17 pop esi
        W32(c.fs_base, c.ecx);  // 0056CD18 mov fs:[0x00000000], ecx
        c.ebx = Pop(c);  // 0056CD1F pop ebx
        c.esp = c.esp + 0x14u;  // 0056CD20 add esp, 0x14
        return Ret(c);  // 0056CD23 ret
    }
    c.ecx = c.esp + 0xCu;  // 0056CD24 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0056CD28 push ecx
    c.ecx = c.esp + 0x24u;  // 0056CD29 lea ecx, [esp+0x24]
    CallAt(c, 0x00119EF0, 0x0056CD32);  // 0056CD2D call 0x00119EF0
    W32(c.esp + 0x18u, 0x0u);  // 0056CD32 mov dword ptr [esp+0x18], 0x00
    c.ebx = c.ebx;  // 0056CD3A lea ebx, [ebx]
loc_0056CD40:
    Push(c, 0x0u);  // 0056CD40 push 0x00
    CallAt(c, 0x0011E540, 0x0056CD47);  // 0056CD42 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0056CD47 add esp, 0x04
    goto loc_0056CD40;  // 0056CD4A jmp 0x0056CD40
}

// BroLvl_liberator_WaitTill_56EB70 (0056EB70): a piece of FUN_0056e770 (+0x400); calls Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_GetString; the script interface's 0x922360, 0x922564, 0x922548, 0x922660, 0x92265C, 0x922664, 0x922668
void BroLvl_liberator_WaitTill_56EB70(X86Context& c) {
    c.eax = R32(0x921E54u);  // 0056EB70 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0056EB77 jz 0x0056EB7E
        c.ecx = c.eax + 0x4u;  // 0056EB79 lea ecx, [eax+0x04]
        goto loc_0056EB80;  // 0056EB7C jmp 0x0056EB80
    }
    c.ecx = 0u;  // 0056EB7E xor ecx, ecx
loc_0056EB80:
    c.eax = 0xF0CF45DDu;  // 0056EB80 mov eax, 0xF0CF45DD
    Push(c, c.eax);  // 0056EB85 push eax
    Push(c, c.ecx);  // 0056EB86 push ecx
    c.ecx = R32(c.ecx);  // 0056EB87 mov ecx, [ecx]
    c.eax = c.esp;  // 0056EB89 mov eax, esp
    W32(c.eax, c.ecx);  // 0056EB8B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0056EB92);  // 0056EB8D call 0x0011E570
    Push(c, 0x2u);  // 0056EB92 push 0x02
    CallAt(c, R32(0x922360u), 0x0056EB9A);  // 0056EB94 call [0x00922360]
    c.edx = R32(0x921E54u);  // 0056EB9A mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD4u);  // 0056EBA0 mov eax, [edx+0xCD4]
    Push(c, c.eax);  // 0056EBA6 push eax
    CallAt(c, R32(0x922564u), 0x0056EBAD);  // 0056EBA7 call [0x00922564]
    c.ecx = R32(0x921E54u);  // 0056EBAD mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCD4u);  // 0056EBB3 mov eax, [ecx+0xCD4]
    Push(c, c.eax);  // 0056EBB9 push eax
    CallAt(c, 0x0011DB20, 0x0056EBBF);  // 0056EBBA call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 0056EBBF add esp, 0x14
    if (c.eax == 0) {  // 0056EBC4 jnz 0x0056EBCB
        c.eax = 0x922E94u;  // 0056EBC6 mov eax, 0x922E94
    }
    Push(c, 0xCE67DD8u);  // 0056EBCB push 0xCE67DD8
    c.ecx = c.eax;  // 0056EBD0 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0056EBD7);  // 0056EBD2 call 0x00458DA0
    c.edx = R32(0x921E54u);  // 0056EBD7 mov edx, [0x00921E54]
    Push(c, 0x0u);  // 0056EBDD push 0x00
    Push(c, c.eax);  // 0056EBDF push eax
    c.eax = R32(c.edx + 0xCD4u);  // 0056EBE0 mov eax, [edx+0xCD4]
    Push(c, c.eax);  // 0056EBE6 push eax
    CallAt(c, R32(0x922548u), 0x0056EBED);  // 0056EBE7 call [0x00922548]
    c.ecx = R32(0x921E54u);  // 0056EBED mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xCD4u);  // 0056EBF3 mov edx, [ecx+0xCD4]
    Push(c, 0x42A00000u);  // 0056EBF9 push 0x42A00000
    Push(c, c.edx);  // 0056EBFE push edx
    CallAt(c, R32(0x922660u), 0x0056EC05);  // 0056EBFF call [0x00922660]
    c.eax = R32(0x921E54u);  // 0056EC05 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xCD4u);  // 0056EC0A mov ecx, [eax+0xCD4]
    Push(c, 0x42A00000u);  // 0056EC10 push 0x42A00000
    Push(c, c.ecx);  // 0056EC15 push ecx
    CallAt(c, R32(0x92265Cu), 0x0056EC1C);  // 0056EC16 call [0x0092265C]
    c.edx = R32(0x921E54u);  // 0056EC1C mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD4u);  // 0056EC22 mov eax, [edx+0xCD4]
    Push(c, 0xC1200000u);  // 0056EC28 push 0xC1200000
    Push(c, c.eax);  // 0056EC2D push eax
    CallAt(c, R32(0x922664u), 0x0056EC34);  // 0056EC2E call [0x00922664]
    c.ecx = R32(0x921E54u);  // 0056EC34 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xCD4u);  // 0056EC3A mov edx, [ecx+0xCD4]
    Push(c, 0x42F00000u);  // 0056EC40 push 0x42F00000
    Push(c, c.edx);  // 0056EC45 push edx
    CallAt(c, R32(0x922668u), 0x0056EC4C);  // 0056EC46 call [0x00922668]
    c.esp = c.esp + 0x2Cu;  // 0056EC4C add esp, 0x2C
    return Ret(c);  // 0056EC4F ret
}

// BroLvl_liberator_CreateFw190WingTurrets_WaitLoop_571F60 (00571F60): a piece of BroLvl_liberator_CreateFw190WingTurrets (+0x970); calls Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr; the script interface's 0x922188, 0x922230, 0x92222C, 0x922580; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_CreateFw190WingTurrets_WaitLoop_571F60(X86Context& c) {
    Push(c, c.ebx);  // 00571F60 push ebx
    Push(c, c.esi);  // 00571F61 push esi
    c.esi = R32(c.esp + 0xCu);  // 00571F62 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00571F66 push edi
    Push(c, 0xB6A4530u);  // 00571F67 push 0xB6A4530
    Push(c, c.esi);  // 00571F6C push esi
    CallAt(c, R32(0x922188u), 0x00571F73);  // 00571F6D call [0x00922188]
    Push(c, 0x6730AE8u);  // 00571F73 push 0x6730AE8
    Push(c, c.esi);  // 00571F78 push esi
    CallAt(c, R32(0x922188u), 0x00571F7F);  // 00571F79 call [0x00922188]
    Push(c, 0x3E800000u);  // 00571F7F push 0x3E800000
    CallAt(c, R32(0x922230u), 0x00571F8A);  // 00571F84 call [0x00922230]
    FstpF(c, c.esp + 0x10u);  // 00571F8A fstp [esp+0x10]
    c.esp = c.esp + 0x10u;  // 00571F8E add esp, 0x10
    CallAt(c, 0x0011E4F0, 0x00571F96);  // 00571F91 call 0x0011E4F0
    Push(c, c.esi);  // 00571F96 push esi
    CallAt(c, 0x0011DB20, 0x00571F9C);  // 00571F97 call 0x0011DB20
    c.esi = c.eax;  // 00571F9C mov esi, eax
    c.esp = c.esp + 0x8u;  // 00571F9E add esp, 0x08
    if (c.esi == 0) {  // 00571FA3 jnz 0x00571FAA
        c.esi = 0x922E94u;  // 00571FA5 mov esi, 0x922E94
    }
    Push(c, 0xAF656855u);  // 00571FAA push 0xAF656855
    c.ecx = c.esi;  // 00571FAF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00571FB6);  // 00571FB1 call 0x0011DB70
    if (c.eax == 0) {  // 00571FB8 jnz 0x00571FCF
        W32(c.esp + 0x10u, c.eax);  // 00571FBA mov [esp+0x10], eax
        c.eax = c.esp + 0x10u;  // 00571FBE lea eax, [esp+0x10]
        Push(c, c.eax);  // 00571FC2 push eax
        Push(c, 0xAF656855u);  // 00571FC3 push 0xAF656855
        c.ecx = c.esi;  // 00571FC8 mov ecx, esi
        CallAt(c, 0x00458E10, 0x00571FCF);  // 00571FCA call 0x00458E10
    }
    c.ebx = R32(c.eax);  // 00571FCF mov ebx, [eax]
    Push(c, 0x4u);  // 00571FD1 push 0x04
    CallAt(c, R32(0x92222Cu), 0x00571FD9);  // 00571FD3 call [0x0092222C]
    c.esi = c.eax;  // 00571FD9 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00571FDB add esp, 0x04
    c.esi = c.esi + 0x4u;  // 00571FDE add esi, 0x04
    c.edi = 0u;  // 00571FE1 xor edi, edi
loc_00571FE3:
    Push(c, 0x0u);  // 00571FE3 push 0x00
    Push(c, c.ebx);  // 00571FE5 push ebx
    CallAt(c, R32(0x922580u), 0x00571FEC);  // 00571FE6 call [0x00922580]
    Push(c, 0x3E4CCCCDu);  // 00571FEC push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00571FF6);  // 00571FF1 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00571FF6 add esp, 0x0C
    c.edi = c.edi + 1u;  // 00571FF9 inc edi
    if (int32_t(c.edi) <= int32_t(c.esi)) goto loc_00571FE3;  // 00571FFC jle 0x00571FE3
    Push(c, 0x3F800000u);  // 00571FFE push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00572009);  // 00572003 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00572009 fadd [0x0083EB24]
    FstpF(c, c.esp);  // 0057200F fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00572017);  // 00572012 call 0x0011E4F0
    Push(c, 0x5u);  // 00572017 push 0x05
    c.edi = 0u;  // 00572019 xor edi, edi
    CallAt(c, R32(0x92222Cu), 0x00572021);  // 0057201B call [0x0092222C]
    c.esi = c.eax;  // 00572021 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00572023 add esp, 0x08
    c.esi = c.esi + 0x3u;  // 00572026 add esi, 0x03
    goto loc_00571FE3;  // 00572029 jmp 0x00571FE3
}

// BroLvl_liberator_LiberatorsAscend_WaitFramesLoop_578530 (00578530): a piece of BroLvl_liberator_LiberatorsAscend (+0x440); the texts oob; calls Scr_EndOnString, Scr_WaitFrames, Scr_AddThreadImport; the script interface's 0x92236C; a loop
void BroLvl_liberator_LiberatorsAscend_WaitFramesLoop_578530(X86Context& c) {
    c.eax = R32(0x921E54u);  // 00578530 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00578537 jz 0x0057853E
        c.eax = c.eax + 0x4u;  // 00578539 add eax, 0x04
        goto loc_00578540;  // 0057853C jmp 0x00578540
    }
    c.eax = 0u;  // 0057853E xor eax, eax
loc_00578540:
    c.eax = R32(c.eax);  // 00578540 mov eax, [eax]
    Push(c, 0x8055BCu);  // 00578542 push 0x8055BC
    Push(c, c.ecx);  // 00578547 push ecx
    c.ecx = c.esp;  // 00578548 mov ecx, esp
    W32(c.ecx, c.eax);  // 0057854A mov [ecx], eax
    CallAt(c, 0x0011D930, 0x00578551);  // 0057854C call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00578551 add esp, 0x08
    goto loc_00578560;  // 00578554 jmp 0x00578560
loc_00578560:
    c.eax = R32(0x921E54u);  // 00578560 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA14u)));  // 00578565 mov cl, byte ptr [eax+0xA14]
    if ((c.ecx & 0xFF) != 0) {  // 0057856D jz 0x00578579
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8A4u)));  // 0057856F mov cl, byte ptr [eax+0x8A4]
        if ((c.ecx & 0xFF) != 0) goto loc_00578585;  // 00578577 jnz 0x00578585
    }
    Push(c, 0x0u);  // 00578579 push 0x00
    CallAt(c, 0x0011E540, 0x00578580);  // 0057857B call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00578580 add esp, 0x04
    goto loc_00578560;  // 00578583 jmp 0x00578560
loc_00578585:
    Push(c, 0x1u);  // 00578585 push 0x01
    CallAt(c, R32(0x92236Cu), 0x0057858D);  // 00578587 call [0x0092236C]
    c.eax = R32(0x921E54u);  // 0057858D mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA14u)));  // 00578592 mov cl, byte ptr [eax+0xA14]
    c.esp = c.esp + 0x4u;  // 00578598 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_005785C3;  // 0057859D jz 0x005785C3
loc_005785A0:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8A4u)));  // 005785A0 mov cl, byte ptr [eax+0x8A4]
    if ((c.ecx & 0xFF) == 0) goto loc_005785C3;  // 005785A8 jz 0x005785C3
    Push(c, 0x0u);  // 005785AA push 0x00
    CallAt(c, 0x0011E540, 0x005785B1);  // 005785AC call 0x0011E540
    c.eax = R32(0x921E54u);  // 005785B1 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA14u)));  // 005785B6 mov cl, byte ptr [eax+0xA14]
    c.esp = c.esp + 0x4u;  // 005785BC add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_005785A0;  // 005785C1 jnz 0x005785A0
loc_005785C3:
    Push(c, 0x0u);  // 005785C3 push 0x00
    CallAt(c, R32(0x92236Cu), 0x005785CB);  // 005785C5 call [0x0092236C]
    c.eax = R32(0x921E54u);  // 005785CB mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005785D0 add esp, 0x04
    if (c.eax != 0) {  // 005785D5 jz 0x005785DC
        c.eax = c.eax + 0x4u;  // 005785D7 add eax, 0x04
        goto loc_005785DE;  // 005785DA jmp 0x005785DE
    }
    c.eax = 0u;  // 005785DC xor eax, eax
loc_005785DE:
    c.edx = R32(c.eax);  // 005785DE mov edx, [eax]
    Push(c, c.ecx);  // 005785E0 push ecx
    c.ecx = c.esp;  // 005785E1 mov ecx, esp
    Push(c, 0x578530u);  // 005785E3 push 0x578530
    Push(c, 0x0u);  // 005785E8 push 0x00
    Push(c, 0x0u);  // 005785EA push 0x00
    Push(c, 0x0u);  // 005785EC push 0x00
    Push(c, 0x0u);  // 005785EE push 0x00
    W32(c.ecx, c.edx);  // 005785F0 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x005785F7);  // 005785F2 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005785F7 add esp, 0x18
    return Ret(c);  // 005785FA ret
}

// BroLvl_liberator_Wait_597C30 (00597C30): calls Scr_Wait, Scr_WaitTill, DynArray_Resize, BroLvl_liberator_PlayDialogArray
void BroLvl_liberator_Wait_597C30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00597C30 push ebx
    Push(c, c.esi);  // 00597C31 push esi
    Push(c, c.edi);  // 00597C32 push edi
    Push(c, 0x41700000u);  // 00597C33 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x00597C3D);  // 00597C38 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 00597C3D mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00597C42 add esp, 0x04
    if (c.eax != 0) {  // 00597C47 jz 0x00597C4E
        c.ecx = c.eax + 0x4u;  // 00597C49 lea ecx, [eax+0x04]
        goto loc_00597C50;  // 00597C4C jmp 0x00597C50
    }
    c.ecx = 0u;  // 00597C4E xor ecx, ecx
loc_00597C50:
    c.eax = 0x39EF83D7u;  // 00597C50 mov eax, 0x39EF83D7
    Push(c, c.eax);  // 00597C55 push eax
    Push(c, c.ecx);  // 00597C56 push ecx
    c.ecx = R32(c.ecx);  // 00597C57 mov ecx, [ecx]
    c.eax = c.esp;  // 00597C59 mov eax, esp
    W32(c.eax, c.ecx);  // 00597C5B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00597C62);  // 00597C5D call 0x0011E570
    Push(c, 0x3F800000u);  // 00597C62 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00597C6C);  // 00597C67 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 00597C6C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 00597C72 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 00597C78 add esi, 0xC94
    c.esp = c.esp + 0xCu;  // 00597C7E add esp, 0x0C
    ua = c.eax; ub = 0x1u;
    c.edi = 0x3u;  // 00597C84 mov edi, 0x03
    c.ebx = 0x2u;  // 00597C89 mov ebx, 0x02
    if (ua <= ub) {  // 00597C8E jnbe 0x00597C9A
        Push(c, 0x5u);  // 00597C90 push 0x05
        Push(c, c.ebx);  // 00597C92 push ebx
        c.ecx = c.esi;  // 00597C93 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00597C9A);  // 00597C95 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00597C9A mov esi, [esi]
    Push(c, c.ecx);  // 00597C9C push ecx
    c.eax = c.esp;  // 00597C9D mov eax, esp
    Push(c, c.edi);  // 00597C9F push edi
    c.esi = c.esi + 0x4u;  // 00597CA0 add esi, 0x04
    c.esi = R32(c.esi);  // 00597CA3 mov esi, [esi]
    Push(c, c.ebx);  // 00597CA5 push ebx
    W8(c.eax, uint8_t(0x1u));  // 00597CA6 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 00597CA9 push ecx
    c.eax = c.esp;  // 00597CAA mov eax, esp
    W32(c.eax, c.esi);  // 00597CAC mov [eax], esi
    CallAt(c, 0x00593690, 0x00597CB3);  // 00597CAE call 0x00593690
    c.esp = c.esp + 0x10u;  // 00597CB3 add esp, 0x10
    c.edi = Pop(c);  // 00597CB6 pop edi
    c.esi = Pop(c);  // 00597CB7 pop esi
    c.ebx = Pop(c);  // 00597CB8 pop ebx
    return Ret(c);  // 00597CB9 ret
}

// BroLvl_liberator_WaitLoop_59A530 (0059A530): calls Scr_Wait, DynArray_Resize, BroLvl_liberator_PlayDialogArray; the script interface's 0x922230; a loop
void BroLvl_liberator_WaitLoop_59A530(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    Push(c, c.ebx);  // 0059A530 push ebx
    Push(c, c.esi);  // 0059A531 push esi
    Push(c, c.edi);  // 0059A532 push edi
    Push(c, 0x42700000u);  // 0059A533 push 0x42700000
    CallAt(c, 0x0011E4F0, 0x0059A53D);  // 0059A538 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 0059A53D mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0x98Cu);  // 0059A542 mov esi, [eax+0x98C]
    c.esp = c.esp + 0x4u;  // 0059A548 add esp, 0x04
    goto loc_0059A550;  // 0059A54B jmp 0x0059A550
loc_0059A550:
    c.ecx = R32(0x921E54u);  // 0059A550 mov ecx, [0x00921E54]
    if (c.esi != R32(c.ecx + 0x98Cu)) goto loc_0059A57D;  // 0059A55C jnz 0x0059A57D
    c.edi = c.edi;  // 0059A55E mov edi, edi
loc_0059A560:
    Push(c, 0x3F000000u);  // 0059A560 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0059A56A);  // 0059A565 call 0x0011E4F0
    c.edx = R32(0x921E54u);  // 0059A56A mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0x98Cu);  // 0059A570 mov eax, [edx+0x98C]
    c.esp = c.esp + 0x4u;  // 0059A576 add esp, 0x04
    if (c.esi == c.eax) goto loc_0059A560;  // 0059A57B jz 0x0059A560
loc_0059A57D:
    Push(c, 0x3F800000u);  // 0059A57D push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0059A588);  // 0059A582 call [0x00922230]
    x87_push(c, double(F(0x83EC18u)));  // 0059A588 fld [0x0083EC18]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0059A58E fxch st1
    c.esp = c.esp + 0x4u;  // 0059A590 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0059A593 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0059A595 fstp st0
    if (!(da >= db)) goto loc_0059A550;  // 0059A597 jb 0x0059A550
    c.esi = R32(0x921E54u);  // 0059A599 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059A59F mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059A5A5 add esi, 0xC94
    ua = c.eax;
    c.edi = 0x30u;  // 0059A5AD mov edi, 0x30
    c.ebx = 0x4u;  // 0059A5B2 mov ebx, 0x04
    if (int32_t(ua) == 0) {  // 0059A5B7 jnbe 0x0059A5C3
        Push(c, c.ebx);  // 0059A5B9 push ebx
        Push(c, 0x1u);  // 0059A5BA push 0x01
        c.ecx = c.esi;  // 0059A5BC mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059A5C3);  // 0059A5BE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059A5C3 mov esi, [esi]
    c.eax = R32(c.esi);  // 0059A5C5 mov eax, [esi]
    Push(c, c.ecx);  // 0059A5C7 push ecx
    c.ecx = c.esp;  // 0059A5C8 mov ecx, esp
    Push(c, c.edi);  // 0059A5CA push edi
    Push(c, c.ebx);  // 0059A5CB push ebx
    W8(c.ecx, uint8_t(0x1u));  // 0059A5CC mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 0059A5CF push ecx
    c.ecx = c.esp;  // 0059A5D0 mov ecx, esp
    W32(c.ecx, c.eax);  // 0059A5D2 mov [ecx], eax
    CallAt(c, 0x00593690, 0x0059A5D9);  // 0059A5D4 call 0x00593690
    c.esp = c.esp + 0x10u;  // 0059A5D9 add esp, 0x10
    c.edi = Pop(c);  // 0059A5DC pop edi
    c.esi = Pop(c);  // 0059A5DD pop esi
    c.ebx = Pop(c);  // 0059A5DE pop ebx
    return Ret(c);  // 0059A5DF ret
}

// BroLvl_liberator_SetupBomberParts_WaitTill_5A9930 (005A9930): a piece of BroLvl_liberator_SetupBomberParts (+0x6FC0); calls Scr_WaitTill, ScrField_7827B39E_LIBEATOR, Scr_StartThread_ent_f_b_KASSRINE_5656F0; the script interface's 0x9221A4
void BroLvl_liberator_SetupBomberParts_WaitTill_5A9930(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 005A9930 push ecx
    Push(c, c.esi);  // 005A9931 push esi
    c.esi = R32(c.esp + 0x10u);  // 005A9932 mov esi, [esp+0x10]
    c.eax = 0x3664BA5u;  // 005A9936 mov eax, 0x3664BA5
    Push(c, c.eax);  // 005A993B push eax
    Push(c, c.ecx);  // 005A993C push ecx
    c.eax = c.esp;  // 005A993D mov eax, esp
    W32(c.eax, c.esi);  // 005A993F mov [eax], esi
    CallAt(c, 0x0011E570, 0x005A9946);  // 005A9941 call 0x0011E570
    c.ecx = R32(0x921E54u);  // 005A9946 mov ecx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xDC0u)));  // 005A994C mov al, byte ptr [ecx+0xDC0]
    c.esp = c.esp + 0x8u;  // 005A9952 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_005A99C4;  // 005A9957 jnz 0x005A99C4
    Push(c, c.ecx);  // 005A9959 push ecx
    c.eax = c.esp;  // 005A995A mov eax, esp
    W8(c.ecx + 0xDC0u, uint8_t(0x1u));  // 005A995C mov byte ptr [ecx+0xDC0], 0x01
    W32(c.eax, c.esi);  // 005A9963 mov [eax], esi
    CallAt(c, 0x0056A930, 0x005A996A);  // 005A9965 call 0x0056A930
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 005A996A mov al, byte ptr [eax]
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005A996C mov cl, byte ptr [0x00922ED0]
    c.esp = c.esp + 0x4u;  // 005A9972 add esp, 0x04
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    W8(c.esp + 0x4u, uint8_t((c.eax & 0xFF)));  // 005A9977 mov byte ptr [esp+0x04], al
    if (ua == ub) {  // 005A997B jnz 0x005A9982
        W8(c.esp + 0x4u, uint8_t(0x0u));  // 005A997D mov byte ptr [esp+0x04], 0x00
    }
    c.eax = R32(0x921E54u);  // 005A9982 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005A9989 jz 0x005A9990
        c.ecx = c.eax + 0x4u;  // 005A998B lea ecx, [eax+0x04]
        goto loc_005A9992;  // 005A998E jmp 0x005A9992
    }
    c.ecx = 0u;  // 005A9990 xor ecx, ecx
loc_005A9992:
    c.eax = c.esp + 0x4u;  // 005A9992 lea eax, [esp+0x04]
    Push(c, c.eax);  // 005A9996 push eax
    c.edx = c.esp + 0x14u;  // 005A9997 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005A999B push edx
    Push(c, c.ecx);  // 005A999C push ecx
    c.ecx = R32(c.ecx);  // 005A999D mov ecx, [ecx]
    c.eax = c.esp;  // 005A999F mov eax, esp
    Push(c, 0x59D6E0u);  // 005A99A1 push 0x59D6E0
    Push(c, 0x0u);  // 005A99A6 push 0x00
    Push(c, 0x0u);  // 005A99A8 push 0x00
    Push(c, 0x0u);  // 005A99AA push 0x00
    Push(c, 0x0u);  // 005A99AC push 0x00
    W32(c.eax, c.ecx);  // 005A99AE mov [eax], ecx
    CallAt(c, 0x005656F0, 0x005A99B5);  // 005A99B0 call 0x005656F0
    Push(c, 0x67D29A7u);  // 005A99B5 push 0x67D29A7
    Push(c, c.esi);  // 005A99BA push esi
    CallAt(c, R32(0x9221A4u), 0x005A99C1);  // 005A99BB call [0x009221A4]
    c.esp = c.esp + 0x28u;  // 005A99C1 add esp, 0x28
loc_005A99C4:
    c.esi = Pop(c);  // 005A99C4 pop esi
    c.ecx = Pop(c);  // 005A99C5 pop ecx
    return Ret(c);  // 005A99C6 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005681A0) { decomp::BroLvl_liberator_WaitFramesLoop_5681A0(ctx); }
DECOMP_FUNC(00568A10) { decomp::BroLvl_liberator_WaitFramesLoop_568A10(ctx); }
DECOMP_FUNC(0056A470) { decomp::BroLvl_liberator_WaitTillLoop_56A470(ctx); }
DECOMP_FUNC(0056A510) { decomp::BroLvl_liberator_WaitTillLoop_56A510(ctx); }
DECOMP_FUNC(0056CCA0) { decomp::BroLvl_liberator_CheckNoLock_WaitFramesLoop_56CCA0(ctx); }
DECOMP_FUNC(0056EB70) { decomp::BroLvl_liberator_WaitTill_56EB70(ctx); }
DECOMP_FUNC(00571F60) { decomp::BroLvl_liberator_CreateFw190WingTurrets_WaitLoop_571F60(ctx); }
DECOMP_FUNC(00578530) { decomp::BroLvl_liberator_LiberatorsAscend_WaitFramesLoop_578530(ctx); }
DECOMP_FUNC(00597C30) { decomp::BroLvl_liberator_Wait_597C30(ctx); }
DECOMP_FUNC(0059A530) { decomp::BroLvl_liberator_WaitLoop_59A530(ctx); }
DECOMP_FUNC(005A9930) { decomp::BroLvl_liberator_SetupBomberParts_WaitTill_5A9930(ctx); }
