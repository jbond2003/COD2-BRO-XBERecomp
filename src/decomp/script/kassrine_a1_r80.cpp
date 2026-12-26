// script / KASSRINE mission section, agent 1 round 80: kassrine level script functions (one per code shape; the functions of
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

// BroLvl_kasserine_WaitNotifyLoop_53B4E0 (0053B4E0): calls ScrWait_NotifyName, DynArray_Resize, ScrField_script_killspawner_IsDefined, ScrField_script_killspawner, ScrField_F928FA88_KASSRINE, Scr_Free, ScriptString_Release; the script interface's 0x9223D8, 0x922540, 0x9221A4; a loop; an SEH frame
void BroLvl_kasserine_WaitNotifyLoop_53B4E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0053B4E0 push 0xFFFFFFFF
    Push(c, 0x349F6Cu);  // 0053B4E2 push 0x349F6C
    c.eax = R32(c.fs_base);  // 0053B4E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053B4ED push eax
    W32(c.fs_base, c.esp);  // 0053B4EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0053B4F5 sub esp, 0x14
    Push(c, c.ebx);  // 0053B4F8 push ebx
    Push(c, c.ebp);  // 0053B4F9 push ebp
    Push(c, c.esi);  // 0053B4FA push esi
    Push(c, c.edi);  // 0053B4FB push edi
    c.eax = R32(0x921E04u);  // 0053B4FC mov eax, [0x00921E04]
    c.ebx = 0u;  // 0053B501 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x2Cu, c.ebx);  // 0053B505 mov [esp+0x2C], ebx
    if (ua != ub) {  // 0053B509 jz 0x0053B510
        c.eax = c.eax + 0x4u;  // 0053B50B add eax, 0x04
        goto loc_0053B512;  // 0053B50E jmp 0x0053B512
    }
    c.eax = 0u;  // 0053B510 xor eax, eax
loc_0053B512:
    c.ecx = R32(c.eax);  // 0053B512 mov ecx, [eax]
    c.eax = R32(c.esp + 0x3Cu);  // 0053B514 mov eax, [esp+0x3C]
    if (c.eax != c.ebx) {  // 0053B51A jz 0x0053B521
        c.eax = c.eax + 0x6u;  // 0053B51C add eax, 0x06
        goto loc_0053B523;  // 0053B51F jmp 0x0053B523
    }
    c.eax = 0u;  // 0053B521 xor eax, eax
loc_0053B523:
    Push(c, c.eax);  // 0053B523 push eax
    Push(c, c.ecx);  // 0053B524 push ecx
    c.eax = c.esp;  // 0053B525 mov eax, esp
    W32(c.eax, c.ecx);  // 0053B527 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0053B52E);  // 0053B529 call 0x0011E750
    W32(c.esp + 0x20u, c.ebx);  // 0053B52E mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0053B532 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0053B536 mov [esp+0x28], ebx
    c.eax = c.esp + 0x20u;  // 0053B53A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0053B53E push eax
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 0053B53F mov byte ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9223D8u), 0x0053B54A);  // 0053B544 call [0x009223D8]
    c.ecx = R32(c.esp + 0x2Cu);  // 0053B54A mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0053B54E xor eax, eax
    c.esp = c.esp + 0xCu;  // 0053B550 add esp, 0x0C
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0053B555 setnle al
    if (c.eax == c.ebx) goto loc_0053B73F;  // 0053B55A jz 0x0053B73F
    c.edi = 0u;  // 0053B560 xor edi, edi
    c.esi = 0x1u;  // 0053B562 mov esi, 0x01
loc_0053B567:
    c.ebp = c.esi - 0x1u;  // 0053B567 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0053B56C jnb 0x0053B577
        c.ecx = R32(c.esp + 0x18u);  // 0053B56E mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0053B572 lea eax, [edi+ecx*1]
        goto loc_0053B58B;  // 0053B575 jmp 0x0053B58B
    }
    c.edx = c.esi + 0x3u;  // 0053B577 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0053B57A push edx
    Push(c, c.esi);  // 0053B57B push esi
    c.ecx = c.esp + 0x20u;  // 0053B57C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0053B585);  // 0053B580 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0053B585 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0053B589 add eax, edi
loc_0053B58B:
    c.edx = R32(c.eax);  // 0053B58B mov edx, [eax]
    Push(c, c.ecx);  // 0053B58D push ecx
    c.ecx = c.esp;  // 0053B58E mov ecx, esp
    c.eax = c.esp + 0x15u;  // 0053B590 lea eax, [esp+0x15]
    W32(c.esp + 0x18u, c.esp);  // 0053B594 mov [esp+0x18], esp
    Push(c, c.eax);  // 0053B598 push eax
    W32(c.ecx, c.edx);  // 0053B599 mov [ecx], edx
    CallAt(c, 0x00190A40, 0x0053B5A0);  // 0053B59B call 0x00190A40
    c.eax = R32(c.esp + 0x28u);  // 0053B5A0 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0053B5A4 add esp, 0x08
    if (c.ebp < c.eax) {  // 0053B5A9 jnb 0x0053B5B4
        c.ecx = R32(c.esp + 0x18u);  // 0053B5AB mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0053B5AF lea eax, [edi+ecx*1]
        goto loc_0053B5C8;  // 0053B5B2 jmp 0x0053B5C8
    }
    c.edx = c.esi + 0x3u;  // 0053B5B4 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0053B5B7 push edx
    Push(c, c.esi);  // 0053B5B8 push esi
    c.ecx = c.esp + 0x20u;  // 0053B5B9 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0053B5C2);  // 0053B5BD call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0053B5C2 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0053B5C6 add eax, edi
loc_0053B5C8:
    c.edx = R32(c.eax);  // 0053B5C8 mov edx, [eax]
    Push(c, c.ecx);  // 0053B5CA push ecx
    c.ecx = c.esp;  // 0053B5CB mov ecx, esp
    c.eax = c.esp + 0x16u;  // 0053B5CD lea eax, [esp+0x16]
    W32(c.esp + 0x18u, c.esp);  // 0053B5D1 mov [esp+0x18], esp
    Push(c, c.eax);  // 0053B5D5 push eax
    W32(c.ecx, c.edx);  // 0053B5D6 mov [ecx], edx
    CallAt(c, 0x00190A40, 0x0053B5DD);  // 0053B5D8 call 0x00190A40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0053B5DD mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0053B5DF add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_0053B6EA;  // 0053B5E4 jz 0x0053B6EA
    if (c.ebp < R32(c.esp + 0x20u)) {  // 0053B5EE jnb 0x0053B5F9
        c.ecx = R32(c.esp + 0x18u);  // 0053B5F0 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0053B5F4 lea eax, [edi+ecx*1]
        goto loc_0053B60D;  // 0053B5F7 jmp 0x0053B60D
    }
    c.edx = c.esi + 0x3u;  // 0053B5F9 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0053B5FC push edx
    Push(c, c.esi);  // 0053B5FD push esi
    c.ecx = c.esp + 0x20u;  // 0053B5FE lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0053B607);  // 0053B602 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0053B607 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0053B60B add eax, edi
loc_0053B60D:
    c.edx = R32(c.eax);  // 0053B60D mov edx, [eax]
    Push(c, c.ecx);  // 0053B60F push ecx
    c.ecx = c.esp;  // 0053B610 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0053B612 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0053B616 mov [ecx], edx
    CallAt(c, 0x00190A00, 0x0053B61D);  // 0053B618 call 0x00190A00
    c.ecx = R32(c.esp + 0x3Cu);  // 0053B61D mov ecx, [esp+0x3C]
    c.edx = R32(c.eax);  // 0053B621 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 0053B623 add esp, 0x04
    if (c.ecx != c.edx) goto loc_0053B6EA;  // 0053B628 jnz 0x0053B6EA
    ua = uint32_t(R8(c.esp + 0x40u)); ub = (c.ebx & 0xFF);
    c.eax = R32(c.esp + 0x20u);  // 0053B632 mov eax, [esp+0x20]
    if (ua != ub) {  // 0053B636 jz 0x0053B67A
        if (c.ebp < c.eax) {  // 0053B63A jnb 0x0053B654
            c.edx = R32(c.esp + 0x18u);  // 0053B63C mov edx, [esp+0x18]
            c.eax = c.edi + c.edx * 1;  // 0053B640 lea eax, [edi+edx*1]
            c.eax = R32(c.eax);  // 0053B643 mov eax, [eax]
            Push(c, c.eax);  // 0053B645 push eax
            CallAt(c, R32(0x922540u), 0x0053B64C);  // 0053B646 call [0x00922540]
            c.esp = c.esp + 0x4u;  // 0053B64C add esp, 0x04
            goto loc_0053B725;  // 0053B64F jmp 0x0053B725
        }
        c.eax = c.esi + 0x3u;  // 0053B654 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0053B657 push eax
        Push(c, c.esi);  // 0053B658 push esi
        c.ecx = c.esp + 0x20u;  // 0053B659 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x0053B662);  // 0053B65D call 0x00015A90
        c.ecx = R32(c.esp + 0x18u);  // 0053B662 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0053B666 lea eax, [edi+ecx*1]
        c.eax = R32(c.eax);  // 0053B669 mov eax, [eax]
        Push(c, c.eax);  // 0053B66B push eax
        CallAt(c, R32(0x922540u), 0x0053B672);  // 0053B66C call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0053B672 add esp, 0x04
        goto loc_0053B725;  // 0053B675 jmp 0x0053B725
    }
    if (c.ebp < c.eax) {  // 0053B67C jnb 0x0053B687
        c.edx = R32(c.esp + 0x18u);  // 0053B67E mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 0053B682 lea eax, [edi+edx*1]
        goto loc_0053B69C;  // 0053B685 jmp 0x0053B69C
    }
    c.eax = c.esi + 0x3u;  // 0053B687 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0053B68A push eax
    Push(c, c.esi);  // 0053B68B push esi
    c.ecx = c.esp + 0x20u;  // 0053B68C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0053B695);  // 0053B690 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 0053B695 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 0053B699 lea eax, [edi+ecx*1]
loc_0053B69C:
    c.eax = R32(c.eax);  // 0053B69C mov eax, [eax]
    Push(c, 0x603369C3u);  // 0053B69E push 0x603369C3
    Push(c, c.eax);  // 0053B6A3 push eax
    CallAt(c, R32(0x9221A4u), 0x0053B6AA);  // 0053B6A4 call [0x009221A4]
    c.eax = R32(c.esp + 0x28u);  // 0053B6AA mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0053B6AE add esp, 0x08
    if (c.ebp < c.eax) {  // 0053B6B3 jnb 0x0053B6BE
        c.edx = R32(c.esp + 0x18u);  // 0053B6B5 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 0053B6B9 lea eax, [edi+edx*1]
        goto loc_0053B6D3;  // 0053B6BC jmp 0x0053B6D3
    }
    c.eax = c.esi + 0x3u;  // 0053B6BE lea eax, [esi+0x03]
    Push(c, c.eax);  // 0053B6C1 push eax
    Push(c, c.esi);  // 0053B6C2 push esi
    c.ecx = c.esp + 0x20u;  // 0053B6C3 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0053B6CC);  // 0053B6C7 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 0053B6CC mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 0053B6D0 lea eax, [edi+ecx*1]
loc_0053B6D3:
    c.edx = R32(c.eax);  // 0053B6D3 mov edx, [eax]
    Push(c, c.ecx);  // 0053B6D5 push ecx
    c.ecx = c.esp;  // 0053B6D6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0053B6D8 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0053B6DC mov [ecx], edx
    CallAt(c, 0x00537730, 0x0053B6E3);  // 0053B6DE call 0x00537730
    c.esp = c.esp + 0x4u;  // 0053B6E3 add esp, 0x04
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0053B6E6 mov byte ptr [eax], bl
    goto loc_0053B725;  // 0053B6E8 jmp 0x0053B725
loc_0053B6EA:
    if (c.ebp < R32(c.esp + 0x20u)) {  // 0053B6EE jnb 0x0053B6F8
        c.eax = R32(c.esp + 0x18u);  // 0053B6F0 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 0053B6F4 add eax, edi
        goto loc_0053B70D;  // 0053B6F6 jmp 0x0053B70D
    }
    c.ecx = c.esi + 0x3u;  // 0053B6F8 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0053B6FB push ecx
    Push(c, c.esi);  // 0053B6FC push esi
    c.ecx = c.esp + 0x20u;  // 0053B6FD lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0053B706);  // 0053B701 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0053B706 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 0053B70A lea eax, [edi+edx*1]
loc_0053B70D:
    c.eax = R32(c.eax);  // 0053B70D mov eax, [eax]
    Push(c, c.ecx);  // 0053B70F push ecx
    c.ecx = c.esp;  // 0053B710 mov ecx, esp
    W32(c.ecx, c.eax);  // 0053B712 mov [ecx], eax
    c.ecx = c.esp + 0x17u;  // 0053B714 lea ecx, [esp+0x17]
    W32(c.esp + 0x18u, c.esp);  // 0053B718 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0053B71C push ecx
    CallAt(c, 0x00190A40, 0x0053B722);  // 0053B71D call 0x00190A40
    c.esp = c.esp + 0x8u;  // 0053B722 add esp, 0x08
loc_0053B725:
    c.ecx = R32(c.esp + 0x20u);  // 0053B725 mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 0053B729 inc esi
    c.eax = 0u;  // 0053B72A xor eax, eax
    c.edi = c.edi + 0x4u;  // 0053B72C add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0053B72F lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0053B734 setl al
    if (c.eax != c.ebx) goto loc_0053B567;  // 0053B739 jnz 0x0053B567
loc_0053B73F:
    c.eax = R32(c.esp + 0x18u);  // 0053B73F mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0053B745 mov byte ptr [esp+0x2C], bl
    if (ua != ub) {  // 0053B749 jz 0x0053B754
        Push(c, c.eax);  // 0053B74B push eax
        CallAt(c, 0x002F5E10, 0x0053B751);  // 0053B74C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0053B751 add esp, 0x04
    }
    c.ecx = c.esp + 0x3Cu;  // 0053B754 lea ecx, [esp+0x3C]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0053B758 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053B765);  // 0053B760 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 0053B765 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0053B769 pop edi
    c.esi = Pop(c);  // 0053B76A pop esi
    c.ebp = Pop(c);  // 0053B76B pop ebp
    W32(c.fs_base, c.ecx);  // 0053B76C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0053B773 pop ebx
    c.esp = c.esp + 0x20u;  // 0053B774 add esp, 0x20
    return Ret(c);  // 0053B777 ret
}

// BroLvl_kasserine_Ev03FirstHouseRoofy_WaitTillLoop_540F60 (00540F60): the texts ev03_first_house_cleared, axis, roofy; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, DynArray_Resize, ScrHandle_GetString2C28, ScriptString_Equals, Scr_Free; the script interface's 0x9221C4, 0x9223D0, 0x922540; a loop; an SEH frame
void BroLvl_kasserine_Ev03FirstHouseRoofy_WaitTillLoop_540F60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00540F60 push 0xFFFFFFFF
    Push(c, 0x34A602u);  // 00540F62 push 0x34A602
    c.eax = R32(c.fs_base);  // 00540F67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00540F6D push eax
    W32(c.fs_base, c.esp);  // 00540F6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00540F75 sub esp, 0x20
    Push(c, c.ebx);  // 00540F78 push ebx
    Push(c, c.ebp);  // 00540F79 push ebp
    Push(c, c.esi);  // 00540F7A push esi
    Push(c, c.edi);  // 00540F7B push edi
    c.eax = 0xE2A210CFu;  // 00540F7C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00540F81 push eax
    Push(c, c.ecx);  // 00540F82 push ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00540F83 mov ecx, [esp+0x4C]
    c.eax = c.esp;  // 00540F87 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00540F89 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00540F8D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00540F94);  // 00540F8F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00540F94 add esp, 0x08
    Push(c, 0x8038A8u);  // 00540F97 push 0x8038A8
    c.ecx = c.esp + 0x48u;  // 00540F9C lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x00540FA5);  // 00540FA0 call 0x0011EB50
    c.ebx = 0u;  // 00540FA5 xor ebx, ebx
    Push(c, c.ebx);  // 00540FA7 push ebx
    Push(c, c.ebx);  // 00540FA8 push ebx
    Push(c, c.ebx);  // 00540FA9 push ebx
    c.edx = c.esp + 0x50u;  // 00540FAA lea edx, [esp+0x50]
    Push(c, 0xD786B4Cu);  // 00540FAE push 0xD786B4C
    Push(c, c.edx);  // 00540FB3 push edx
    W32(c.esp + 0x4Cu, c.ebx);  // 00540FB4 mov [esp+0x4C], ebx
    CallAt(c, R32(0x9221C4u), 0x00540FBE);  // 00540FB8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00540FBE add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 00540FC1 lea ecx, [esp+0x44]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00540FC5 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00540FD2);  // 00540FCD call 0x0011D640
    W32(c.esp + 0x18u, c.ebx);  // 00540FD2 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00540FD6 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00540FDA mov [esp+0x20], ebx
    c.esi = 0x1u;  // 00540FDE mov esi, 0x01
    Push(c, 0x83208Cu);  // 00540FE3 push 0x83208C
    c.ecx = c.esp + 0x48u;  // 00540FE8 lea ecx, [esp+0x48]
    W32(c.esp + 0x3Cu, c.esi);  // 00540FEC mov [esp+0x3C], esi
    CallAt(c, 0x0011EB50, 0x00540FF5);  // 00540FF0 call 0x0011EB50
    c.eax = c.esp + 0x44u;  // 00540FF5 lea eax, [esp+0x44]
    Push(c, c.eax);  // 00540FF9 push eax
    c.ecx = c.esp + 0x1Cu;  // 00540FFA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00540FFE push ecx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00540FFF mov byte ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9223D0u), 0x0054100A);  // 00541004 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0054100A add esp, 0x08
    c.ecx = c.esp + 0x44u;  // 0054100D lea ecx, [esp+0x44]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00541011 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x0054101B);  // 00541016 call 0x0011D640
    c.edi = 0u;  // 0054101B xor edi, edi
    c.ebp = 0u;  // 0054101D xor ebp, ebp
    W32(c.esp + 0x24u, c.edi);  // 0054101F mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.ebx);  // 00541023 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebp);  // 00541027 mov [esp+0x2C], ebp
    c.eax = R32(c.esp + 0x20u);  // 0054102B mov eax, [esp+0x20]
    c.ecx = 0u;  // 0054102F xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00541033 setnle cl
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00541036 mov byte ptr [esp+0x38], 0x03
    if (c.ecx == c.ebx) goto loc_00541148;  // 0054103D jz 0x00541148
loc_00541043:
    c.ecx = c.esi - 0x1u;  // 00541043 lea ecx, [esi-0x01]
    if (c.ecx < c.eax) {  // 00541048 jnb 0x00541053
        c.edx = R32(c.esp + 0x18u);  // 0054104A mov edx, [esp+0x18]
        c.ecx = c.edi + c.edx * 1;  // 0054104E lea ecx, [edi+edx*1]
        goto loc_00541067;  // 00541051 jmp 0x00541067
    }
    c.eax = c.esi + 0x3u;  // 00541053 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00541056 push eax
    Push(c, c.esi);  // 00541057 push esi
    c.ecx = c.esp + 0x20u;  // 00541058 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00541061);  // 0054105C call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 00541061 mov ecx, [esp+0x18]
    c.ecx = c.ecx + c.edi;  // 00541065 add ecx, edi
loc_00541067:
    c.edx = c.esp + 0x44u;  // 00541067 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0054106B push edx
    CallAt(c, 0x0011A0D0, 0x00541071);  // 0054106C call 0x0011A0D0
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x44u;  // 00541073 lea ecx, [esp+0x44]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00541077 setnz bl
    CallAt(c, 0x0011D640, 0x0054107F);  // 0054107A call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00541128;  // 00541081 jz 0x00541128
    c.ecx = R32(c.esp + 0x20u);  // 00541087 mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 0054108B lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00541090 jnb 0x0054109B
        c.eax = R32(c.esp + 0x18u);  // 00541092 mov eax, [esp+0x18]
        c.ecx = c.edi + c.eax * 1;  // 00541096 lea ecx, [edi+eax*1]
        goto loc_005410B0;  // 00541099 jmp 0x005410B0
    }
    c.ecx = c.esi + 0x3u;  // 0054109B lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0054109E push ecx
    Push(c, c.esi);  // 0054109F push esi
    c.ecx = c.esp + 0x20u;  // 005410A0 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005410A9);  // 005410A4 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005410A9 mov edx, [esp+0x18]
    c.ecx = c.edi + c.edx * 1;  // 005410AD lea ecx, [edi+edx*1]
loc_005410B0:
    c.eax = c.esp + 0x10u;  // 005410B0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005410B4 push eax
    CallAt(c, 0x0011A0D0, 0x005410BA);  // 005410B5 call 0x0011A0D0
    Push(c, 0x8038E0u);  // 005410BA push 0x8038E0
    Push(c, c.eax);  // 005410BF push eax
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 005410C0 mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D7C0, 0x005410CA);  // 005410C5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005410CA add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005410CD lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005410D1 mov bl, al
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 005410D3 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x005410DD);  // 005410D8 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00541128;  // 005410DF jz 0x00541128
    c.ecx = R32(c.esp + 0x20u);  // 005410E1 mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 005410E5 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 005410EA jnb 0x005410F5
        c.ecx = R32(c.esp + 0x18u);  // 005410EC mov ecx, [esp+0x18]
        c.ebx = c.edi + c.ecx * 1;  // 005410F0 lea ebx, [edi+ecx*1]
        goto loc_0054110A;  // 005410F3 jmp 0x0054110A
    }
    c.edx = c.esi + 0x3u;  // 005410F5 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005410F8 push edx
    Push(c, c.esi);  // 005410F9 push esi
    c.ecx = c.esp + 0x20u;  // 005410FA lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00541103);  // 005410FE call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00541103 mov eax, [esp+0x18]
    c.ebx = c.edi + c.eax * 1;  // 00541107 lea ebx, [edi+eax*1]
loc_0054110A:
    c.ecx = c.ebp + 0x4u;  // 0054110A lea ecx, [ebp+0x04]
    Push(c, c.ecx);  // 0054110D push ecx
    c.edx = c.ebp + 0x1u;  // 0054110E lea edx, [ebp+0x01]
    Push(c, c.edx);  // 00541111 push edx
    c.ecx = c.esp + 0x2Cu;  // 00541112 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0054111B);  // 00541116 call 0x00015A90
    c.eax = R32(c.ebx);  // 0054111B mov eax, [ebx]
    c.ecx = R32(c.esp + 0x24u);  // 0054111D mov ecx, [esp+0x24]
    W32(c.ecx + c.ebp * 4, c.eax);  // 00541121 mov [ecx+ebp*4], eax
    c.ebp = R32(c.esp + 0x2Cu);  // 00541124 mov ebp, [esp+0x2C]
loc_00541128:
    c.eax = R32(c.esp + 0x20u);  // 00541128 mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 0054112C inc esi
    c.ecx = 0u;  // 0054112D xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 0054112F add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00541132 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 00541137 setl cl
    c.ebx = 0u;  // 0054113A xor ebx, ebx
    if (c.ecx != 0) goto loc_00541043;  // 0054113E jnz 0x00541043
    c.edi = R32(c.esp + 0x24u);  // 00541144 mov edi, [esp+0x24]
loc_00541148:
    c.eax = 0u;  // 00541148 xor eax, eax
    c.esi = 0u;  // 0054114A xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 0054114E setnle al
    if (c.eax == c.ebx) goto loc_00541194;  // 00541153 jz 0x00541194
loc_00541155:
    if (c.esi < c.ebp) {  // 00541157 jnb 0x0054115E
        c.eax = c.edi + c.esi * 4;  // 00541159 lea eax, [edi+esi*4]
        goto loc_0054117C;  // 0054115C jmp 0x0054117C
    }
    c.eax = c.esi + 0x1u;  // 0054115E lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00541161 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00541164 push ecx
    Push(c, c.eax);  // 00541165 push eax
    c.ecx = c.esp + 0x2Cu;  // 00541166 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0054116F);  // 0054116A call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0054116F mov edx, [esp+0x24]
    c.ebp = R32(c.esp + 0x2Cu);  // 00541173 mov ebp, [esp+0x2C]
    c.eax = c.edx + c.esi * 4;  // 00541177 lea eax, [edx+esi*4]
    c.edi = c.edx;  // 0054117A mov edi, edx
loc_0054117C:
    c.eax = R32(c.eax);  // 0054117C mov eax, [eax]
    Push(c, c.eax);  // 0054117E push eax
    CallAt(c, R32(0x922540u), 0x00541185);  // 0054117F call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00541185 add esp, 0x04
    c.esi = c.esi + 1u;  // 00541188 inc esi
    c.eax = 0u;  // 00541189 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 0054118D setl al
    if (c.eax != c.ebx) goto loc_00541155;  // 00541192 jnz 0x00541155
loc_00541194:
    ua = c.edi; ub = c.ebx;
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00541196 mov byte ptr [esp+0x38], 0x01
    if (ua != ub) {  // 0054119B jz 0x005411A6
        Push(c, c.edi);  // 0054119D push edi
        CallAt(c, 0x002F5E10, 0x005411A3);  // 0054119E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005411A3 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 005411A6 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005411AC mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 005411B4 jz 0x005411BF
        Push(c, c.eax);  // 005411B6 push eax
        CallAt(c, 0x002F5E10, 0x005411BC);  // 005411B7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005411BC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 005411BF mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005411C3 pop edi
    c.esi = Pop(c);  // 005411C4 pop esi
    c.ebp = Pop(c);  // 005411C5 pop ebp
    W32(c.fs_base, c.ecx);  // 005411C6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005411CD pop ebx
    c.esp = c.esp + 0x2Cu;  // 005411CE add esp, 0x2C
    return Ret(c);  // 005411D1 ret
}

// BroLvl_kasserine_Event6TankTargetBeforeExit_Wait_543430 (00543430): the texts ev06_tank_target_before_first_exit00, bldg_exp_b, Building_explo; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, BroLvl_kasserine_WaitFramesLoop_5397B0, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x9221C4, 0x922928, 0x92216C, 0x922BA0, 0x922290, 0x922B20, 0x922444, 0x9221E0, 0x9221DC; an SEH frame
void BroLvl_kasserine_Event6TankTargetBeforeExit_Wait_543430(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00543430 push 0xFFFFFFFF
    Push(c, 0x34A82Cu);  // 00543432 push 0x34A82C
    c.eax = R32(c.fs_base);  // 00543437 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054343D push eax
    W32(c.fs_base, c.esp);  // 0054343E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00543445 sub esp, 0x28
    Push(c, c.esi);  // 00543448 push esi
    Push(c, c.edi);  // 00543449 push edi
    Push(c, 0x3FCCCCCDu);  // 0054344A push 0x3FCCCCCD
    CallAt(c, 0x0011E4F0, 0x00543454);  // 0054344F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00543454 add esp, 0x04
    Push(c, 0x803B20u);  // 00543457 push 0x803B20
    c.ecx = c.esp + 0xCu;  // 0054345C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00543465);  // 00543460 call 0x0011EB50
    Push(c, 0x0u);  // 00543465 push 0x00
    Push(c, 0x0u);  // 00543467 push 0x00
    Push(c, 0x0u);  // 00543469 push 0x00
    c.eax = c.esp + 0x14u;  // 0054346B lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0054346F push 0xD786B4C
    Push(c, c.eax);  // 00543474 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 00543475 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00543483);  // 0054347D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00543483 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00543486 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0054348A mov esi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0054348C mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00543499);  // 00543494 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 00543499 mov ecx, [0x00921E04]
    c.edi = R32(c.ecx + 0x924u);  // 0054349F mov edi, [ecx+0x924]
    Push(c, 0x14u);  // 005434A5 push 0x14
    CallAt(c, R32(0x922928u), 0x005434AD);  // 005434A7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005434AD add esp, 0x04
    if (c.eax != 0) {  // 005434B2 jz 0x005434CD
        W32(c.eax, 0x802434u);  // 005434B4 mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, 0x539570u);  // 005434BA mov dword ptr [eax+0x04], 0x539570
        W32(c.eax + 0x8u, c.edi);  // 005434C1 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005434C4 mov [eax+0x0C], esi
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 005434C7 mov byte ptr [eax+0x10], 0x00
        goto loc_005434CF;  // 005434CB jmp 0x005434CF
    }
    c.eax = 0u;  // 005434CD xor eax, eax
loc_005434CF:
    Push(c, 0x0u);  // 005434CF push 0x00
    Push(c, c.eax);  // 005434D1 push eax
    Push(c, c.edi);  // 005434D2 push edi
    Push(c, 0x0u);  // 005434D3 push 0x00
    Push(c, 0x0u);  // 005434D5 push 0x00
    Push(c, 0x0u);  // 005434D7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005434DF);  // 005434D9 call [0x0092216C]
    c.edx = R32(0x921E04u);  // 005434DF mov edx, [0x00921E04]
    c.ecx = R32(c.edx + 0x924u);  // 005434E5 mov ecx, [edx+0x924]
    c.esp = c.esp + 0x14u;  // 005434EB add esp, 0x14
    c.eax = c.esp;  // 005434EE mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005434F0 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 005434F4 mov [eax], ecx
    CallAt(c, 0x005397B0, 0x005434FB);  // 005434F6 call 0x005397B0
    c.edx = R32(0x921E04u);  // 005434FB mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x924u);  // 00543501 mov eax, [edx+0x924]
    Push(c, c.eax);  // 00543507 push eax
    CallAt(c, 0x0011DB20, 0x0054350D);  // 00543508 call 0x0011DB20
    c.edi = c.eax;  // 0054350D mov edi, eax
    c.esp = c.esp + 0x8u;  // 0054350F add esp, 0x08
    if (c.edi == 0) {  // 00543514 jnz 0x0054351B
        c.edi = 0x922E94u;  // 00543516 mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 0054351B push 0x744FCCC2
    c.ecx = c.edi;  // 00543520 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00543527);  // 00543522 call 0x0011DB70
    if (c.eax == 0) {  // 00543529 jnz 0x00543545
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0054352B mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 00543530 mov byte ptr [esp+0x08], al
        c.ecx = R32(c.esp + 0x8u);  // 00543534 mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 00543538 push ecx
        Push(c, 0x744FCCC2u);  // 00543539 push 0x744FCCC2
        c.ecx = c.edi;  // 0054353E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00543545);  // 00543540 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0054374E;  // 00543548 jnz 0x0054374E
    c.edx = c.esp + 0x24u;  // 0054354E lea edx, [esp+0x24]
    Push(c, c.esi);  // 00543552 push esi
    Push(c, c.edx);  // 00543553 push edx
    CallAt(c, R32(0x922BA0u), 0x0054355A);  // 00543554 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0054355A mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0054355C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x20u, c.ecx);  // 00543564 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00543568 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0054356B mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0054356F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x20u;  // 00543572 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00543576 push ecx
    c.edx = c.esp + 0x18u;  // 00543577 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0054357B push edx
    W32(c.esp + 0x30u, c.eax);  // 0054357C mov [esp+0x30], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00543580 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00543586 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0054358C movss [esp+0x24], xmm0
    CallAt(c, R32(0x922290u), 0x00543598);  // 00543592 call [0x00922290]
    c.eax = c.esp + 0x34u;  // 00543598 lea eax, [esp+0x34]
    Push(c, c.esi);  // 0054359C push esi
    Push(c, c.eax);  // 0054359D push eax
    CallAt(c, R32(0x922B20u), 0x005435A4);  // 0054359E call [0x00922B20]
    c.ecx = R32(c.eax);  // 005435A4 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 005435A6 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 005435AA mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 005435AD push 0x450CA000
    c.ecx = c.esp + 0x34u;  // 005435B2 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005435B6 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 005435B7 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 005435BB mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 005435BE push 0x40000000
    Push(c, 0x3EB851ECu);  // 005435C3 push 0x3EB851EC
    W32(c.esp + 0x48u, c.eax);  // 005435C8 mov [esp+0x48], eax
    CallAt(c, R32(0x922444u), 0x005435D2);  // 005435CC call [0x00922444]
    c.esp = c.esp + 0x28u;  // 005435D2 add esp, 0x28
    Push(c, 0x802C78u);  // 005435D5 push 0x802C78
    c.ecx = c.esp + 0xCu;  // 005435DA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005435E3);  // 005435DE call 0x0011EB50
    c.edx = R32(c.esp + 0xCu);  // 005435E3 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x10u);  // 005435E7 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 005435EB mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 005435EF push 0x00
    W32(c.esp + 0x1Cu, c.edx);  // 005435F1 mov [esp+0x1C], edx
    Push(c, 0x0u);  // 005435F5 push 0x00
    c.edx = c.esp + 0x20u;  // 005435F7 lea edx, [esp+0x20]
    W32(c.esp + 0x24u, c.eax);  // 005435FB mov [esp+0x24], eax
    Push(c, c.edx);  // 005435FF push edx
    c.eax = c.esp + 0x14u;  // 00543600 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00543604 push eax
    Push(c, c.esi);  // 00543605 push esi
    W32(c.esp + 0x4Cu, 0x1u);  // 00543606 mov dword ptr [esp+0x4C], 0x01
    W32(c.esp + 0x34u, c.ecx);  // 0054360E mov [esp+0x34], ecx
    CallAt(c, R32(0x9221E0u), 0x00543618);  // 00543612 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 00543618 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0054361B lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0054361F mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0054362C);  // 00543627 call 0x0011D640
    Push(c, 0x802C68u);  // 0054362C push 0x802C68
    c.ecx = c.esp + 0xCu;  // 00543631 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0054363A);  // 00543635 call 0x0011EB50
    Push(c, 0x0u);  // 0054363A push 0x00
    Push(c, 0x0u);  // 0054363C push 0x00
    Push(c, 0x0u);  // 0054363E push 0x00
    c.ecx = c.esp + 0x14u;  // 00543640 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00543644 push ecx
    Push(c, c.esi);  // 00543645 push esi
    W32(c.esp + 0x4Cu, 0x2u);  // 00543646 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221DCu), 0x00543654);  // 0054364E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00543654 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00543657 lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0054365B mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00543668);  // 00543663 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00543668 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0054366F jz 0x00543676
        c.eax = c.eax + 0x4u;  // 00543671 add eax, 0x04
        goto loc_00543678;  // 00543674 jmp 0x00543678
    }
    c.eax = 0u;  // 00543676 xor eax, eax
loc_00543678:
    c.esi = R32(c.eax);  // 00543678 mov esi, [eax]
    Push(c, 0x10u);  // 0054367A push 0x10
    CallAt(c, R32(0x922928u), 0x00543682);  // 0054367C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00543682 add esp, 0x04
    ua = c.eax;
    c.edi = 0x1A9BF0u;  // 00543687 mov edi, 0x1A9BF0
    if (ua != 0) {  // 0054368C jz 0x005436A3
        W32(c.eax, 0x7F4A1Cu);  // 0054368E mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00543694 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00543697 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x8Cu);  // 0054369A mov dword ptr [eax+0x0C], 0x8C
        goto loc_005436A5;  // 005436A1 jmp 0x005436A5
    }
    c.eax = 0u;  // 005436A3 xor eax, eax
loc_005436A5:
    Push(c, 0x0u);  // 005436A5 push 0x00
    Push(c, c.eax);  // 005436A7 push eax
    Push(c, c.esi);  // 005436A8 push esi
    Push(c, 0x0u);  // 005436A9 push 0x00
    Push(c, 0x0u);  // 005436AB push 0x00
    Push(c, 0x0u);  // 005436AD push 0x00
    CallAt(c, R32(0x92216Cu), 0x005436B5);  // 005436AF call [0x0092216C]
    c.eax = R32(0x921E04u);  // 005436B5 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 005436BA add esp, 0x18
    if (c.eax != 0) {  // 005436BF jz 0x005436C6
        c.eax = c.eax + 0x4u;  // 005436C1 add eax, 0x04
        goto loc_005436C8;  // 005436C4 jmp 0x005436C8
    }
    c.eax = 0u;  // 005436C6 xor eax, eax
loc_005436C8:
    c.esi = R32(c.eax);  // 005436C8 mov esi, [eax]
    Push(c, 0x10u);  // 005436CA push 0x10
    CallAt(c, R32(0x922928u), 0x005436D2);  // 005436CC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005436D2 add esp, 0x04
    if (c.eax != 0) {  // 005436D7 jz 0x005436EE
        W32(c.eax, 0x7F4A1Cu);  // 005436D9 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 005436DF mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005436E2 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x8Du);  // 005436E5 mov dword ptr [eax+0x0C], 0x8D
        goto loc_005436F0;  // 005436EC jmp 0x005436F0
    }
    c.eax = 0u;  // 005436EE xor eax, eax
loc_005436F0:
    Push(c, 0x0u);  // 005436F0 push 0x00
    Push(c, c.eax);  // 005436F2 push eax
    Push(c, c.esi);  // 005436F3 push esi
    Push(c, 0x0u);  // 005436F4 push 0x00
    Push(c, 0x0u);  // 005436F6 push 0x00
    Push(c, 0x0u);  // 005436F8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00543700);  // 005436FA call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00543700 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00543705 add esp, 0x18
    if (c.eax != 0) {  // 0054370A jz 0x00543711
        c.eax = c.eax + 0x4u;  // 0054370C add eax, 0x04
        goto loc_00543713;  // 0054370F jmp 0x00543713
    }
    c.eax = 0u;  // 00543711 xor eax, eax
loc_00543713:
    c.esi = R32(c.eax);  // 00543713 mov esi, [eax]
    Push(c, 0x10u);  // 00543715 push 0x10
    CallAt(c, R32(0x922928u), 0x0054371D);  // 00543717 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054371D add esp, 0x04
    if (c.eax != 0) {  // 00543722 jz 0x00543739
        W32(c.eax, 0x7F4A1Cu);  // 00543724 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0054372A mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0054372D mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x8Eu);  // 00543730 mov dword ptr [eax+0x0C], 0x8E
        goto loc_0054373B;  // 00543737 jmp 0x0054373B
    }
    c.eax = 0u;  // 00543739 xor eax, eax
loc_0054373B:
    Push(c, 0x0u);  // 0054373B push 0x00
    Push(c, c.eax);  // 0054373D push eax
    Push(c, c.esi);  // 0054373E push esi
    Push(c, 0x0u);  // 0054373F push 0x00
    Push(c, 0x0u);  // 00543741 push 0x00
    Push(c, 0x0u);  // 00543743 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054374B);  // 00543745 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054374B add esp, 0x18
loc_0054374E:
    c.ecx = R32(c.esp + 0x30u);  // 0054374E mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00543752 pop edi
    W32(c.fs_base, c.ecx);  // 00543753 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0054375A pop esi
    c.esp = c.esp + 0x34u;  // 0054375B add esp, 0x34
    return Ret(c);  // 0054375E ret
}

// BroLvl_kasserine_Ev06PinchedGermans_WaitTillLoop_544FD0 (00544FD0): the texts ev06_pinched_germans, script_origin; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrField_ai_size, Scr_WaitTill, Scr_Free; the script interface's 0x92221C, 0x9222F0, 0x922928, 0x92216C, 0x922540; a loop; an SEH frame
void BroLvl_kasserine_Ev06PinchedGermans_WaitTillLoop_544FD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00544FD0 push 0xFFFFFFFF
    Push(c, 0x34A99Cu);  // 00544FD2 push 0x34A99C
    c.eax = R32(c.fs_base);  // 00544FD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00544FDD push eax
    W32(c.fs_base, c.esp);  // 00544FDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00544FE5 sub esp, 0x28
    Push(c, c.ebx);  // 00544FE8 push ebx
    Push(c, c.ebp);  // 00544FE9 push ebp
    c.ebp = 0u;  // 00544FEA xor ebp, ebp
    Push(c, c.esi);  // 00544FEC push esi
    Push(c, c.edi);  // 00544FED push edi
    W32(c.esp + 0x14u, c.ebp);  // 00544FEE mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 00544FF2 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00544FF6 mov [esp+0x1C], ebp
    c.ebx = 0u;  // 00544FFA xor ebx, ebx
    W32(c.esp + 0x40u, c.ebp);  // 00544FFC mov [esp+0x40], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00545000 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 00545004 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebx);  // 00545008 mov [esp+0x28], ebx
    Push(c, 0x803CE8u);  // 0054500C push 0x803CE8
    c.ecx = c.esp + 0x14u;  // 00545011 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00545015 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EB50, 0x0054501F);  // 0054501A call 0x0011EB50
    Push(c, c.ebp);  // 0054501F push ebp
    c.ecx = c.esp + 0x18u;  // 00545020 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00545024 push ecx
    c.eax = 0x2D36ED4Eu;  // 00545025 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0054502A push eax
    c.edx = c.esp + 0x1Cu;  // 0054502B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0054502F push edx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00545030 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011F5D0, 0x0054503A);  // 00545035 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0054503A add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0054503D lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00545041 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0054504B);  // 00545046 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0054504B mov ecx, [esp+0x1C]
    c.eax = 0u;  // 0054504F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00545053 setnle al
    if (c.eax == c.ebp) goto loc_005450F8;  // 00545058 jz 0x005450F8
    c.edi = 0u;  // 0054505E xor edi, edi
    c.esi = 0x1u;  // 00545060 mov esi, 0x01
loc_00545065:
    c.ebp = c.esi - 0x1u;  // 00545065 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0054506A jnb 0x00545074
        c.eax = R32(c.esp + 0x14u);  // 0054506C mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00545070 add eax, edi
        goto loc_00545089;  // 00545072 jmp 0x00545089
    }
    c.ecx = c.esi + 0x3u;  // 00545074 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00545077 push ecx
    Push(c, c.esi);  // 00545078 push esi
    c.ecx = c.esp + 0x1Cu;  // 00545079 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00545082);  // 0054507D call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00545082 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00545086 lea eax, [edi+edx*1]
loc_00545089:
    c.eax = R32(c.eax);  // 00545089 mov eax, [eax]
    Push(c, c.eax);  // 0054508B push eax
    CallAt(c, R32(0x92221Cu), 0x00545092);  // 0054508C call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 00545092 add esp, 0x04
    if (c.eax == 0) goto loc_005450DC;  // 00545097 jz 0x005450DC
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 0054509D jnb 0x005450A8
        c.eax = R32(c.esp + 0x14u);  // 0054509F mov eax, [esp+0x14]
        c.ebp = c.edi + c.eax * 1;  // 005450A3 lea ebp, [edi+eax*1]
        goto loc_005450BD;  // 005450A6 jmp 0x005450BD
    }
    c.ecx = c.esi + 0x3u;  // 005450A8 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005450AB push ecx
    Push(c, c.esi);  // 005450AC push esi
    c.ecx = c.esp + 0x1Cu;  // 005450AD lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005450B6);  // 005450B1 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005450B6 mov edx, [esp+0x14]
    c.ebp = c.edi + c.edx * 1;  // 005450BA lea ebp, [edi+edx*1]
loc_005450BD:
    c.eax = c.ebx + 0x4u;  // 005450BD lea eax, [ebx+0x04]
    Push(c, c.eax);  // 005450C0 push eax
    c.ecx = c.ebx + 0x1u;  // 005450C1 lea ecx, [ebx+0x01]
    Push(c, c.ecx);  // 005450C4 push ecx
    c.ecx = c.esp + 0x28u;  // 005450C5 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005450CE);  // 005450C9 call 0x00015A90
    c.edx = R32(c.ebp);  // 005450CE mov edx, [ebp]
    c.eax = R32(c.esp + 0x20u);  // 005450D1 mov eax, [esp+0x20]
    W32(c.eax + c.ebx * 4, c.edx);  // 005450D5 mov [eax+ebx*4], edx
    c.ebx = R32(c.esp + 0x28u);  // 005450D8 mov ebx, [esp+0x28]
loc_005450DC:
    c.ecx = R32(c.esp + 0x1Cu);  // 005450DC mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 005450E0 inc esi
    c.eax = 0u;  // 005450E1 xor eax, eax
    c.edi = c.edi + 0x4u;  // 005450E3 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005450E6 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005450EB setl al
    if (c.eax != 0) goto loc_00545065;  // 005450F0 jnz 0x00545065
    c.ebp = 0u;  // 005450F6 xor ebp, ebp
loc_005450F8:
    Push(c, 0x83AB88u);  // 005450F8 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 005450FD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00545106);  // 00545101 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00545106 xorps xmm0, xmm0
    Push(c, c.ebp);  // 00545109 push ebp
    c.eax = c.esp + 0x30u;  // 0054510A lea eax, [esp+0x30]
    Push(c, c.eax);  // 0054510E push eax
    c.ecx = c.esp + 0x18u;  // 0054510F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00545113 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 00545114 mov byte ptr [esp+0x4C], 0x03
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00545119 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0054511F movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00545125 movss [esp+0x40], xmm0
    CallAt(c, R32(0x9222F0u), 0x00545131);  // 0054512B call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00545131 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00545134 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00545138 mov edi, eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0054513A mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x00545144);  // 0054513F call 0x0011D640
    Push(c, c.ecx);  // 00545144 push ecx
    c.eax = c.esp;  // 00545145 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00545147 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0054514B mov [eax], edi
    CallAt(c, 0x00196B20, 0x00545152);  // 0054514D call 0x00196B20
    W32(c.eax, c.ebx);  // 00545152 mov [eax], ebx
    c.eax = 0u;  // 00545154 xor eax, eax
    c.esp = c.esp + 0x4u;  // 00545156 add esp, 0x04
    c.esi = 0u;  // 00545159 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.ebp)) ? 1u : 0u);  // 0054515D setnle al
    if (c.eax == c.ebp) goto loc_005451CF;  // 00545162 jz 0x005451CF
loc_00545164:
    if (c.esi >= c.ebx) {  // 00545166 jb 0x0054517D
        c.eax = c.esi + 0x1u;  // 00545168 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0054516B lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0054516E push ecx
        Push(c, c.eax);  // 0054516F push eax
        c.ecx = c.esp + 0x28u;  // 00545170 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00545179);  // 00545174 call 0x00015A90
        c.ebx = R32(c.esp + 0x28u);  // 00545179 mov ebx, [esp+0x28]
    }
    c.edx = R32(c.esp + 0x20u);  // 0054517D mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 00545181 lea eax, [edx+esi*4]
    Push(c, 0x10u);  // 00545184 push 0x10
    W32(c.esp + 0x14u, c.eax);  // 00545186 mov [esp+0x14], eax
    CallAt(c, R32(0x922928u), 0x00545190);  // 0054518A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00545190 add esp, 0x04
    if (c.eax != c.ebp) {  // 00545195 jz 0x005451B2
        c.ecx = R32(c.esp + 0x10u);  // 00545197 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4A28u);  // 0054519B mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x535F50u);  // 005451A1 mov dword ptr [eax+0x04], 0x535F50
        W32(c.eax + 0x8u, c.edi);  // 005451A8 mov [eax+0x08], edi
        c.edx = R32(c.ecx);  // 005451AB mov edx, [ecx]
        W32(c.eax + 0xCu, c.edx);  // 005451AD mov [eax+0x0C], edx
        goto loc_005451B4;  // 005451B0 jmp 0x005451B4
    }
    c.eax = 0u;  // 005451B2 xor eax, eax
loc_005451B4:
    Push(c, c.ebp);  // 005451B4 push ebp
    Push(c, c.eax);  // 005451B5 push eax
    Push(c, c.edi);  // 005451B6 push edi
    Push(c, c.ebp);  // 005451B7 push ebp
    Push(c, c.ebp);  // 005451B8 push ebp
    Push(c, c.ebp);  // 005451B9 push ebp
    CallAt(c, R32(0x92216Cu), 0x005451C0);  // 005451BA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005451C0 add esp, 0x18
    c.esi = c.esi + 1u;  // 005451C3 inc esi
    c.eax = 0u;  // 005451C4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 005451C8 setl al
    if (c.eax != c.ebp) goto loc_00545164;  // 005451CD jnz 0x00545164
loc_005451CF:
    c.eax = 0xDDC0D6B6u;  // 005451CF mov eax, 0xDDC0D6B6
    Push(c, c.eax);  // 005451D4 push eax
    Push(c, c.ecx);  // 005451D5 push ecx
    c.eax = c.esp;  // 005451D6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005451D8 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 005451DC mov [eax], edi
    CallAt(c, 0x0011E570, 0x005451E3);  // 005451DE call 0x0011E570
    c.eax = R32(0x921E04u);  // 005451E3 mov eax, [0x00921E04]
    Push(c, c.edi);  // 005451E8 push edi
    W8(c.eax + 0x8E8u, uint8_t(0x1u));  // 005451E9 mov byte ptr [eax+0x8E8], 0x01
    CallAt(c, R32(0x922540u), 0x005451F6);  // 005451F0 call [0x00922540]
    c.eax = R32(c.esp + 0x2Cu);  // 005451F6 mov eax, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 005451FA add esp, 0x0C
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 005451FF mov byte ptr [esp+0x40], 0x00
    if (ua != ub) {  // 00545204 jz 0x0054520F
        Push(c, c.eax);  // 00545206 push eax
        CallAt(c, 0x002F5E10, 0x0054520C);  // 00545207 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054520C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x14u);  // 0054520F mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00545215 mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 0054521D jz 0x00545228
        Push(c, c.eax);  // 0054521F push eax
        CallAt(c, 0x002F5E10, 0x00545225);  // 00545220 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00545225 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 00545228 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0054522C pop edi
    c.esi = Pop(c);  // 0054522D pop esi
    c.ebp = Pop(c);  // 0054522E pop ebp
    W32(c.fs_base, c.ecx);  // 0054522F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00545236 pop ebx
    c.esp = c.esp + 0x34u;  // 00545237 add esp, 0x34
    return Ret(c);  // 0054523A ret
}

// BroLvl_kasserine_WaitLoop_546A00 (00546A00): the texts axis; calls DynArray_Resize, Scr_Free, ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x922530, 0x9223D0, 0x922220, 0x922210; a loop; an SEH frame
void BroLvl_kasserine_WaitLoop_546A00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00546A00 push 0xFFFFFFFF
    Push(c, 0x34AA8Au);  // 00546A02 push 0x34AA8A
    c.eax = R32(c.fs_base);  // 00546A07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00546A0D push eax
    W32(c.fs_base, c.esp);  // 00546A0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00546A15 sub esp, 0x1C
    Push(c, c.ebx);  // 00546A18 push ebx
    Push(c, c.ebp);  // 00546A19 push ebp
    c.ebp = 0u;  // 00546A1A xor ebp, ebp
    Push(c, c.esi);  // 00546A1C push esi
    Push(c, c.edi);  // 00546A1D push edi
    W32(c.esp + 0x20u, c.ebp);  // 00546A1E mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 00546A22 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00546A26 mov [esp+0x28], ebp
    W32(c.esp + 0x34u, c.ebp);  // 00546A2A mov [esp+0x34], ebp
    W32(c.esp + 0x14u, c.ebp);  // 00546A2E mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 00546A32 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00546A36 mov [esp+0x1C], ebp
    c.eax = R32(0x921E04u);  // 00546A3A mov eax, [0x00921E04]
    c.ecx = R32(c.esp + 0x3Cu);  // 00546A3F mov ecx, [esp+0x3C]
    c.eax = R32(c.eax + 0x7F8u);  // 00546A43 mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 00546A49 push ecx
    Push(c, c.eax);  // 00546A4A push eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00546A4B mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x922530u), 0x00546A56);  // 00546A50 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00546A56 add esp, 0x08
    c.eax = (c.eax & 0xFF);  // 00546A59 movzx eax, al
    Push(c, 0x4u);  // 00546A5C push 0x04
    ua = c.eax; ub = c.ebp;
    Push(c, 0x1u);  // 00546A60 push 0x01
    c.ecx = c.esp + 0x28u;  // 00546A62 lea ecx, [esp+0x28]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00546A66 setnz bl
    CallAt(c, 0x00015A90, 0x00546A6E);  // 00546A69 call 0x00015A90
    c.edx = R32(0x921E04u);  // 00546A6E mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x7F8u);  // 00546A74 mov eax, [edx+0x7F8]
    c.ecx = R32(c.esp + 0x20u);  // 00546A7A mov ecx, [esp+0x20]
    W32(c.ecx, c.eax);  // 00546A7E mov [ecx], eax
loc_00546A80:
    c.esi = R32(c.esp + 0x28u);  // 00546A80 mov esi, [esp+0x28]
    if (c.esi != c.ebp) goto loc_00546AD4;  // 00546A86 jnz 0x00546AD4
    if ((c.ebx & 0xFF) == 0) goto loc_00546ADB;  // 00546A8A jz 0x00546ADB
    c.eax = R32(c.esp + 0x14u);  // 00546A8C mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 00546A92 mov byte ptr [esp+0x34], 0x00
    if (ua != ub) {  // 00546A97 jz 0x00546AA2
        Push(c, c.eax);  // 00546A99 push eax
        CallAt(c, 0x002F5E10, 0x00546A9F);  // 00546A9A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00546A9F add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 00546AA2 mov eax, [esp+0x20]
    c.edi = Pop(c);  // 00546AA6 pop edi
    c.esi = Pop(c);  // 00546AA7 pop esi
    ua = c.eax; ub = c.ebp;
    c.ebp = Pop(c);  // 00546AAA pop ebp
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00546AAB mov dword ptr [esp+0x28], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00546AB3 pop ebx
    if (ua != ub) {  // 00546AB4 jz 0x00546ABF
        Push(c, c.eax);  // 00546AB6 push eax
        CallAt(c, 0x002F5E10, 0x00546ABC);  // 00546AB7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00546ABC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00546ABF mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00546AC3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00546ACA add esp, 0x28
    return Ret(c);  // 00546ACD ret
loc_00546AD0:
    if (c.esi == c.ebp) goto loc_00546AD7;  // 00546AD2 jz 0x00546AD7
loc_00546AD4:
    c.esi = c.esi - 1u;  // 00546AD4 dec esi
    if (c.esi != 0) goto loc_00546AD0;  // 00546AD5 jnz 0x00546AD0
loc_00546AD7:
    W32(c.esp + 0x28u, c.esi);  // 00546AD7 mov [esp+0x28], esi
loc_00546ADB:
    Push(c, 0x83208Cu);  // 00546ADB push 0x83208C
    c.ecx = c.esp + 0x14u;  // 00546AE0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00546AE9);  // 00546AE4 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00546AE9 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00546AED push edx
    c.eax = c.esp + 0x18u;  // 00546AEE lea eax, [esp+0x18]
    Push(c, c.eax);  // 00546AF2 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 00546AF3 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9223D0u), 0x00546AFE);  // 00546AF8 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00546AFE add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00546B01 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00546B05 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x00546B0F);  // 00546B0A call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 00546B0F mov eax, [esp+0x1C]
    if (int32_t(c.eax) <= int32_t(c.ebp)) goto loc_00546C23;  // 00546B15 jle 0x00546C23
    c.edi = 0u;  // 00546B1B xor edi, edi
    c.esi = 0x1u;  // 00546B1D mov esi, 0x01
loc_00546B22:
    c.ebx = c.esi - 0x1u;  // 00546B22 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 00546B27 jnb 0x00546B32
        c.ecx = R32(c.esp + 0x14u);  // 00546B29 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00546B2D lea eax, [edi+ecx*1]
        goto loc_00546B46;  // 00546B30 jmp 0x00546B46
    }
    c.edx = c.esi + 0x3u;  // 00546B32 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00546B35 push edx
    Push(c, c.esi);  // 00546B36 push esi
    c.ecx = c.esp + 0x1Cu;  // 00546B37 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00546B40);  // 00546B3B call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00546B40 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 00546B44 add eax, edi
loc_00546B46:
    c.ecx = R32(c.esp + 0x3Cu);  // 00546B46 mov ecx, [esp+0x3C]
    c.eax = R32(c.eax);  // 00546B4A mov eax, [eax]
    Push(c, c.ecx);  // 00546B4C push ecx
    Push(c, c.eax);  // 00546B4D push eax
    CallAt(c, R32(0x922530u), 0x00546B54);  // 00546B4E call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00546B54 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00546C0C;  // 00546B59 jz 0x00546C0C
    if (c.ebx < R32(c.esp + 0x1Cu)) {  // 00546B63 jnb 0x00546B6E
        c.edx = R32(c.esp + 0x14u);  // 00546B65 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 00546B69 lea eax, [edi+edx*1]
        goto loc_00546B83;  // 00546B6C jmp 0x00546B83
    }
    c.eax = c.esi + 0x3u;  // 00546B6E lea eax, [esi+0x03]
    Push(c, c.eax);  // 00546B71 push eax
    Push(c, c.esi);  // 00546B72 push esi
    c.ecx = c.esp + 0x1Cu;  // 00546B73 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00546B7C);  // 00546B77 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00546B7C mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00546B80 lea eax, [edi+ecx*1]
loc_00546B83:
    c.eax = R32(c.eax);  // 00546B83 mov eax, [eax]
    Push(c, c.eax);  // 00546B85 push eax
    CallAt(c, R32(0x922220u), 0x00546B8C);  // 00546B86 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 00546B8C add esp, 0x04
    if (c.eax == 0) goto loc_00546C0C;  // 00546B91 jz 0x00546C0C
    if (c.ebx < R32(c.esp + 0x1Cu)) {  // 00546B97 jnb 0x00546BA2
        c.edx = R32(c.esp + 0x14u);  // 00546B99 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 00546B9D lea eax, [edi+edx*1]
        goto loc_00546BB7;  // 00546BA0 jmp 0x00546BB7
    }
    c.eax = c.esi + 0x3u;  // 00546BA2 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00546BA5 push eax
    Push(c, c.esi);  // 00546BA6 push esi
    c.ecx = c.esp + 0x1Cu;  // 00546BA7 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00546BB0);  // 00546BAB call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00546BB0 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00546BB4 lea eax, [edi+ecx*1]
loc_00546BB7:
    c.eax = R32(c.eax);  // 00546BB7 mov eax, [eax]
    Push(c, c.eax);  // 00546BB9 push eax
    CallAt(c, R32(0x922210u), 0x00546BC0);  // 00546BBA call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00546BC0 add esp, 0x04
    if (c.eax == 0) goto loc_00546C0C;  // 00546BC5 jz 0x00546C0C
    if (c.ebx < R32(c.esp + 0x1Cu)) {  // 00546BCB jnb 0x00546BD6
        c.edx = R32(c.esp + 0x14u);  // 00546BCD mov edx, [esp+0x14]
        c.ebp = c.edi + c.edx * 1;  // 00546BD1 lea ebp, [edi+edx*1]
        goto loc_00546BEB;  // 00546BD4 jmp 0x00546BEB
    }
    c.eax = c.esi + 0x3u;  // 00546BD6 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00546BD9 push eax
    Push(c, c.esi);  // 00546BDA push esi
    c.ecx = c.esp + 0x1Cu;  // 00546BDB lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00546BE4);  // 00546BDF call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00546BE4 mov ecx, [esp+0x14]
    c.ebp = c.edi + c.ecx * 1;  // 00546BE8 lea ebp, [edi+ecx*1]
loc_00546BEB:
    c.ebx = R32(c.esp + 0x28u);  // 00546BEB mov ebx, [esp+0x28]
    c.edx = c.ebx + 0x4u;  // 00546BEF lea edx, [ebx+0x04]
    Push(c, c.edx);  // 00546BF2 push edx
    c.eax = c.ebx + 0x1u;  // 00546BF3 lea eax, [ebx+0x01]
    Push(c, c.eax);  // 00546BF6 push eax
    c.ecx = c.esp + 0x28u;  // 00546BF7 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00546C00);  // 00546BFB call 0x00015A90
    c.ecx = R32(c.ebp);  // 00546C00 mov ecx, [ebp]
    c.edx = R32(c.esp + 0x20u);  // 00546C03 mov edx, [esp+0x20]
    W32(c.edx + c.ebx * 4, c.ecx);  // 00546C07 mov [edx+ebx*4], ecx
    c.ebp = 0u;  // 00546C0A xor ebp, ebp
loc_00546C0C:
    c.eax = R32(c.esp + 0x1Cu);  // 00546C0C mov eax, [esp+0x1C]
    c.esi = c.esi + 1u;  // 00546C10 inc esi
    c.ecx = c.esi - 0x1u;  // 00546C11 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00546C14 add edi, 0x04
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_00546B22;  // 00546C19 jl 0x00546B22
    c.esi = R32(c.esp + 0x28u);  // 00546C1F mov esi, [esp+0x28]
loc_00546C23:
    c.edx = R32(0x921E04u);  // 00546C23 mov edx, [0x00921E04]
    c.ecx = R32(c.esp + 0x3Cu);  // 00546C29 mov ecx, [esp+0x3C]
    c.eax = R32(c.edx + 0x7F8u);  // 00546C2D mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 00546C33 push ecx
    Push(c, c.eax);  // 00546C34 push eax
    CallAt(c, R32(0x922530u), 0x00546C3B);  // 00546C35 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00546C3B add esp, 0x08
    ua = c.esi; ub = c.ebp;
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00546C40 mov bl, al
    if (ua == ub) {  // 00546C42 jnz 0x00546C4C
        if ((c.ebx & 0xFF) != 0) goto loc_00546A80;  // 00546C46 jnz 0x00546A80
    }
    Push(c, 0x3F000000u);  // 00546C4C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00546C56);  // 00546C51 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00546C56 add esp, 0x04
    goto loc_00546A80;  // 00546C59 jmp 0x00546A80
}

// BroLvl_kasserine_JumpOff_WaitTill_550560 (00550560): the texts stop magic bullet shield, jump_off; calls Scr_WaitTill, Scr_Wait, ScrField_hasweapon, BroScr_PutGunInHand, Scr_HashName, ScrField_Slot_B6ABDC5E, ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, ScriptString_Release, Scr_WaitTillArgs; the script interface's 0x9221A4, 0x922230, 0x922210, 0x92250C, 0x92261C, 0x922620, 0x9224C0, 0x922928, 0x92216C, 0x922D14, 0x922E0C; an SEH frame
void BroLvl_kasserine_JumpOff_WaitTill_550560(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00550560 push 0xFFFFFFFF
    Push(c, 0x34B102u);  // 00550562 push 0x34B102
    c.eax = R32(c.fs_base);  // 00550567 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0055056D push eax
    W32(c.fs_base, c.esp);  // 0055056E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00550575 sub esp, 0x28
    Push(c, c.ebx);  // 00550578 push ebx
    Push(c, c.esi);  // 00550579 push esi
    Push(c, c.edi);  // 0055057A push edi
    c.edi = R32(c.esp + 0x4Cu);  // 0055057B mov edi, [esp+0x4C]
    c.eax = 0x834EF0C2u;  // 0055057F mov eax, 0x834EF0C2
    Push(c, c.eax);  // 00550584 push eax
    Push(c, c.ecx);  // 00550585 push ecx
    c.eax = c.esp;  // 00550586 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00550588 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0055058C mov [eax], edi
    CallAt(c, 0x0011E570, 0x00550593);  // 0055058E call 0x0011E570
    c.esi = R32(c.esp + 0x4Cu);  // 00550593 mov esi, [esp+0x4C]
    Push(c, 0x25C145F6u);  // 00550597 push 0x25C145F6
    Push(c, c.esi);  // 0055059C push esi
    CallAt(c, R32(0x9221A4u), 0x005505A3);  // 0055059D call [0x009221A4]
    c.ebx = R32(c.esp + 0x58u);  // 005505A3 mov ebx, [esp+0x58]
    c.esp = c.esp + 0x10u;  // 005505A7 add esp, 0x10
    if (c.ebx == 0x2u) goto loc_005505D0;  // 005505AD jz 0x005505D0
    if (c.ebx == 0x4u) goto loc_005505D0;  // 005505B2 jz 0x005505D0
    Push(c, 0x40000000u);  // 005505B4 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005505BF);  // 005505B9 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x7BD0C8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005505BF fadd [0x007BD0C8]
    FstpF(c, c.esp);  // 005505C5 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005505CD);  // 005505C8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005505CD add esp, 0x04
loc_005505D0:
    Push(c, c.esi);  // 005505D0 push esi
    CallAt(c, R32(0x922210u), 0x005505D7);  // 005505D1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005505D7 add esp, 0x04
    if (c.eax == 0) goto loc_0055085F;  // 005505DC jz 0x0055085F
    Push(c, c.ecx);  // 005505E2 push ecx
    c.eax = c.esp;  // 005505E3 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 005505E5 mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 005505E9 mov [eax], esi
    CallAt(c, 0x001951F0, 0x005505F0);  // 005505EB call 0x001951F0
    W32(c.eax, 0x1u);  // 005505F0 mov dword ptr [eax], 0x01
    c.esp = c.esp + 0x4u;  // 005505F6 add esp, 0x04
    c.eax = 0x7151174u;  // 005505F9 mov eax, 0x7151174
    Push(c, c.eax);  // 005505FE push eax
    Push(c, c.ecx);  // 005505FF push ecx
    c.eax = c.esp;  // 00550600 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00550602 mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 00550606 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x0055060D);  // 00550608 call 0x001AD3F0
    c.eax = c.esp + 0x54u;  // 0055060D lea eax, [esp+0x54]
    Push(c, 0x7F64F4u);  // 00550611 push 0x7F64F4
    Push(c, c.eax);  // 00550616 push eax
    CallAt(c, 0x0011D890, 0x0055061C);  // 00550617 call 0x0011D890
    c.eax = R32(c.eax);  // 0055061C mov eax, [eax]
    Push(c, c.eax);  // 0055061E push eax
    Push(c, c.esi);  // 0055061F push esi
    CallAt(c, R32(0x9221A4u), 0x00550626);  // 00550620 call [0x009221A4]
    Push(c, c.esi);  // 00550626 push esi
    CallAt(c, R32(0x92250Cu), 0x0055062D);  // 00550627 call [0x0092250C]
    c.esp = c.esp + 0x18u;  // 0055062D add esp, 0x18
    c.eax = c.esp;  // 00550630 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 00550632 mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 00550636 mov [eax], esi
    CallAt(c, 0x0012AD40, 0x0055063D);  // 00550638 call 0x0012AD40
    LoadSS(c, 0, R32(0x922EB8u));  // 0055063D movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 00550645 push eax
    c.ecx = c.esp + 0x18u;  // 00550646 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0055064A push ecx
    Push(c, c.edi);  // 0055064B push edi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0055064C movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00550652 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00550658 movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x00550664);  // 0055065E call [0x0092261C]
    c.eax = R32(c.esp + 0x24u);  // 00550664 mov eax, [esp+0x24]
    c.edx = R32(c.esp + 0x20u);  // 00550668 mov edx, [esp+0x20]
    c.ecx = R32(c.esp + 0x28u);  // 0055066C mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 00550670 add esp, 0x0C
    W32(c.esp + 0x30u, c.eax);  // 00550673 mov [esp+0x30], eax
    c.eax = c.esp;  // 00550677 mov eax, esp
    W32(c.esp + 0x2Cu, c.edx);  // 00550679 mov [esp+0x2C], edx
    W32(c.esp + 0x34u, c.ecx);  // 0055067D mov [esp+0x34], ecx
    W32(c.esp + 0x50u, c.esp);  // 00550681 mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 00550685 mov [eax], esi
    CallAt(c, 0x0012AD40, 0x0055068C);  // 00550687 call 0x0012AD40
    LoadSS(c, 0, R32(0x922EB8u));  // 0055068C movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 00550694 push eax
    c.edx = c.esp + 0x18u;  // 00550695 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00550699 push edx
    Push(c, c.edi);  // 0055069A push edi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0055069B movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005506A1 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005506A7 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922620u), 0x005506B3);  // 005506AD call [0x00922620]
    c.eax = R32(c.esp + 0x20u);  // 005506B3 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 005506B7 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 005506BB mov edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.eax);  // 005506BF mov [esp+0x2C], eax
    c.esp = c.esp + 0x10u;  // 005506C3 add esp, 0x10
    c.eax = c.esp + 0x4Cu;  // 005506C6 lea eax, [esp+0x4C]
    W32(c.esp + 0x20u, c.ecx);  // 005506CA mov [esp+0x20], ecx
    Push(c, c.eax);  // 005506CE push eax
    c.ecx = c.esp + 0x48u;  // 005506CF lea ecx, [esp+0x48]
    W32(c.esp + 0x28u, c.edx);  // 005506D3 mov [esp+0x28], edx
    CallAt(c, 0x0011A170, 0x005506DC);  // 005506D7 call 0x0011A170
    c.edi = c.eax;  // 005506DC mov edi, eax
    c.ecx = c.esp + 0x48u;  // 005506DE lea ecx, [esp+0x48]
    Push(c, 0x804378u);  // 005506E2 push 0x804378
    Push(c, c.ecx);  // 005506E7 push ecx
    W32(c.esp + 0x44u, 0x0u);  // 005506E8 mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D890, 0x005506F5);  // 005506F0 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 005506F5 add esp, 0x08
    Push(c, c.eax);  // 005506F8 push eax
    Push(c, c.edi);  // 005506F9 push edi
    c.edx = c.esp + 0x14u;  // 005506FA lea edx, [esp+0x14]
    Push(c, c.edx);  // 005506FE push edx
    CallAt(c, 0x0011D8B0, 0x00550704);  // 005506FF call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 00550704 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055070A add esp, 0x08
    Push(c, c.eax);  // 0055070D push eax
    c.ecx = c.ecx + 0x19Cu;  // 0055070E add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00550719);  // 00550714 call 0x004641E0
    c.ecx = c.eax;  // 00550719 mov ecx, eax
    CallAt(c, 0x00461030, 0x00550720);  // 0055071B call 0x00461030
    c.eax = R32(c.eax);  // 00550720 mov eax, [eax]
    Push(c, c.eax);  // 00550722 push eax
    c.eax = c.esp + 0x20u;  // 00550723 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00550727 push eax
    c.ecx = c.esp + 0x30u;  // 00550728 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0055072C push ecx
    Push(c, 0xCE00786Eu);  // 0055072D push 0xCE00786E
    Push(c, c.esi);  // 00550732 push esi
    CallAt(c, R32(0x9224C0u), 0x00550739);  // 00550733 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 00550739 add esp, 0x14
    c.ecx = c.esp + 0x4Cu;  // 0055073C lea ecx, [esp+0x4C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00550740 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0055074D);  // 00550748 call 0x0011D640
    Push(c, c.ecx);  // 0055074D push ecx
    c.eax = c.esp;  // 0055074E mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 00550750 mov [esp+0x50], esp
    Push(c, c.ecx);  // 00550754 push ecx
    W32(c.eax, 0x0u);  // 00550755 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0055075B mov eax, esp
    W32(c.eax, 0x0u);  // 0055075D mov dword ptr [eax], 0x00
    W32(c.esp + 0x54u, c.esp);  // 00550763 mov [esp+0x54], esp
    c.eax = 0x199A4u;  // 00550767 mov eax, 0x199A4
    Push(c, c.eax);  // 0055076C push eax
    c.ecx = 0xCE00786Eu;  // 0055076D mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 00550772 push ecx
    Push(c, c.ecx);  // 00550773 push ecx
    c.eax = c.esp;  // 00550774 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 00550776 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 0055077A mov [eax], esi
    CallAt(c, 0x0011E650, 0x00550781);  // 0055077C call 0x0011E650
    Push(c, 0x8B10F44Du);  // 00550781 push 0x8B10F44D
    Push(c, c.esi);  // 00550786 push esi
    CallAt(c, R32(0x9221A4u), 0x0055078D);  // 00550787 call [0x009221A4]
    Push(c, 0x10u);  // 0055078D push 0x10
    CallAt(c, R32(0x922928u), 0x00550795);  // 0055078F call [0x00922928]
    c.esp = c.esp + 0x20u;  // 00550795 add esp, 0x20
    if (c.eax != 0) {  // 0055079A jz 0x005507B1
        W32(c.eax, 0x7F4A1Cu);  // 0055079C mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x532DE0u);  // 005507A2 mov dword ptr [eax+0x04], 0x532DE0
        W32(c.eax + 0x8u, c.esi);  // 005507A9 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 005507AC mov [eax+0x0C], ebx
        goto loc_005507B3;  // 005507AF jmp 0x005507B3
    }
    c.eax = 0u;  // 005507B1 xor eax, eax
loc_005507B3:
    Push(c, 0x0u);  // 005507B3 push 0x00
    Push(c, c.eax);  // 005507B5 push eax
    Push(c, c.esi);  // 005507B6 push esi
    Push(c, 0x0u);  // 005507B7 push 0x00
    Push(c, 0x0u);  // 005507B9 push 0x00
    Push(c, 0x0u);  // 005507BB push 0x00
    CallAt(c, R32(0x92216Cu), 0x005507C3);  // 005507BD call [0x0092216C]
    c.edx = R32(0x921E04u);  // 005507C3 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8C0u);  // 005507C9 mov eax, [edx+0x8C0]
    c.esp = c.esp + 0x18u;  // 005507CF add esp, 0x18
    if (c.eax != 0x2u) goto loc_00550840;  // 005507D5 jnz 0x00550840
    Push(c, 0xCu);  // 005507D7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005507DF);  // 005507D9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005507DF add esp, 0x04
    if (c.eax != 0) {  // 005507E4 jz 0x005507F8
        W32(c.eax, 0x7F5BA0u);  // 005507E6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x549FD0u);  // 005507EC mov dword ptr [eax+0x04], 0x549FD0
        W32(c.eax + 0x8u, c.esi);  // 005507F3 mov [eax+0x08], esi
        goto loc_005507FA;  // 005507F6 jmp 0x005507FA
    }
    c.eax = 0u;  // 005507F8 xor eax, eax
loc_005507FA:
    Push(c, 0x0u);  // 005507FA push 0x00
    Push(c, c.eax);  // 005507FC push eax
    Push(c, c.esi);  // 005507FD push esi
    Push(c, 0x0u);  // 005507FE push 0x00
    Push(c, 0x0u);  // 00550800 push 0x00
    Push(c, 0x0u);  // 00550802 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055080A);  // 00550804 call [0x0092216C]
    Push(c, 0xCu);  // 0055080A push 0x0C
    CallAt(c, R32(0x922928u), 0x00550812);  // 0055080C call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00550812 add esp, 0x1C
    if (c.eax != 0) {  // 00550817 jz 0x0055082B
        W32(c.eax, 0x7F5BA0u);  // 00550819 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x534240u);  // 0055081F mov dword ptr [eax+0x04], 0x534240
        W32(c.eax + 0x8u, c.esi);  // 00550826 mov [eax+0x08], esi
        goto loc_0055082D;  // 00550829 jmp 0x0055082D
    }
    c.eax = 0u;  // 0055082B xor eax, eax
loc_0055082D:
    Push(c, 0x0u);  // 0055082D push 0x00
    Push(c, c.eax);  // 0055082F push eax
    Push(c, c.esi);  // 00550830 push esi
    Push(c, 0x0u);  // 00550831 push 0x00
    Push(c, 0x0u);  // 00550833 push 0x00
    Push(c, 0x0u);  // 00550835 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055083D);  // 00550837 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055083D add esp, 0x18
loc_00550840:
    Push(c, 0x3F000000u);  // 00550840 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0055084A);  // 00550845 call 0x0011E4F0
    Push(c, 0x0u);  // 0055084A push 0x00
    Push(c, c.esi);  // 0055084C push esi
    CallAt(c, R32(0x922D14u), 0x00550853);  // 0055084D call [0x00922D14]
    Push(c, 0x0u);  // 00550853 push 0x00
    Push(c, c.esi);  // 00550855 push esi
    CallAt(c, R32(0x922E0Cu), 0x0055085C);  // 00550856 call [0x00922E0C]
    c.esp = c.esp + 0x14u;  // 0055085C add esp, 0x14
loc_0055085F:
    c.ecx = R32(c.esp + 0x34u);  // 0055085F mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 00550863 pop edi
    c.esi = Pop(c);  // 00550864 pop esi
    W32(c.fs_base, c.ecx);  // 00550865 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0055086C pop ebx
    c.esp = c.esp + 0x34u;  // 0055086D add esp, 0x34
    return Ret(c);  // 00550870 ret
}

// BroLvl_kasserine_Ev06SquadAndTanks_WaitLoop_558BED (00558BED): a piece of BroLvl_kasserine_Ev06SquadAndTanks (+0xB1D); the texts ev06_running_away_enemy_spawn01, KAS_E06_MXBG_TankChase; calls DynArray_Resize, BroScr_TriggerOn, ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_StartThread_ent_str_f_ORAN_4B0950, Scr_Free; the script interface's 0x9221C4, 0x922928, 0x92216C; a loop
void BroLvl_kasserine_Ev06SquadAndTanks_WaitLoop_558BED(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 00558BED lea ecx, [ecx]
loc_00558BF0:
    if (c.edi < c.ecx) {  // 00558BF2 jnb 0x00558BFD
        c.eax = R32(c.esp + 0x28u);  // 00558BF4 mov eax, [esp+0x28]
        c.eax = c.eax + c.edi * 4;  // 00558BF8 lea eax, [eax+edi*4]
        goto loc_00558C15;  // 00558BFB jmp 0x00558C15
    }
    c.eax = c.edi + 0x1u;  // 00558BFD lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00558C00 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00558C03 push ecx
    Push(c, c.eax);  // 00558C04 push eax
    c.ecx = c.esp + 0x30u;  // 00558C05 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00558C0E);  // 00558C09 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 00558C0E mov edx, [esp+0x28]
    c.eax = c.edx + c.edi * 4;  // 00558C12 lea eax, [edx+edi*4]
loc_00558C15:
    c.eax = R32(c.eax);  // 00558C15 mov eax, [eax]
    Push(c, c.ecx);  // 00558C17 push ecx
    c.ecx = c.esp;  // 00558C18 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00558C1A mov [esp+0x28], esp
    W32(c.ecx, c.eax);  // 00558C1E mov [ecx], eax
    CallAt(c, 0x0019B940, 0x00558C25);  // 00558C20 call 0x0019B940
    c.ecx = R32(c.esp + 0x34u);  // 00558C25 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00558C29 add esp, 0x04
    c.edi = c.edi + 1u;  // 00558C2C inc edi
    c.eax = 0u;  // 00558C2D xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 00558C31 setl al
    if (c.eax != c.ebx) goto loc_00558BF0;  // 00558C36 jnz 0x00558BF0
    Push(c, 0x80469Cu);  // 00558C38 push 0x80469C
    c.ecx = c.esp + 0x1Cu;  // 00558C3D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00558C46);  // 00558C41 call 0x0011EB50
    Push(c, c.ebx);  // 00558C46 push ebx
    Push(c, c.ebx);  // 00558C47 push ebx
    Push(c, c.ebx);  // 00558C48 push ebx
    c.ecx = c.esp + 0x24u;  // 00558C49 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00558C4D push 0xD786B4C
    Push(c, c.ecx);  // 00558C52 push ecx
    W8(c.esp + 0x74u, uint8_t(0x14u));  // 00558C53 mov byte ptr [esp+0x74], 0x14
    CallAt(c, R32(0x9221C4u), 0x00558C5E);  // 00558C58 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00558C5E add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00558C61 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00558C65 mov edi, eax
    W8(c.esp + 0x60u, uint8_t(0x12u));  // 00558C67 mov byte ptr [esp+0x60], 0x12
    CallAt(c, 0x0011D640, 0x00558C71);  // 00558C6C call 0x0011D640
    Push(c, 0xCu);  // 00558C71 push 0x0C
    CallAt(c, R32(0x922928u), 0x00558C79);  // 00558C73 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00558C79 add esp, 0x04
    if (c.eax != c.ebx) {  // 00558C7E jz 0x00558C92
        W32(c.eax, 0x7F5BA0u);  // 00558C80 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B4E40u);  // 00558C86 mov dword ptr [eax+0x04], 0x1B4E40
        W32(c.eax + 0x8u, c.edi);  // 00558C8D mov [eax+0x08], edi
        goto loc_00558C94;  // 00558C90 jmp 0x00558C94
    }
    c.eax = 0u;  // 00558C92 xor eax, eax
loc_00558C94:
    Push(c, c.ebx);  // 00558C94 push ebx
    Push(c, c.eax);  // 00558C95 push eax
    Push(c, c.edi);  // 00558C96 push edi
    Push(c, c.ebx);  // 00558C97 push ebx
    Push(c, c.ebx);  // 00558C98 push ebx
    Push(c, c.ebx);  // 00558C99 push ebx
    CallAt(c, R32(0x92216Cu), 0x00558CA0);  // 00558C9A call [0x0092216C]
    c.edx = R32(0x921E04u);  // 00558CA0 mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x860u);  // 00558CA6 mov edi, [edx+0x860]
    Push(c, 0xCu);  // 00558CAC push 0x0C
    CallAt(c, R32(0x922928u), 0x00558CB4);  // 00558CAE call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00558CB4 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    c.ebp = 0x539AA0u;  // 00558CB9 mov ebp, 0x539AA0
    if (ua != ub) {  // 00558CBE jz 0x00558CCE
        W32(c.eax, 0x7F5BA0u);  // 00558CC0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00558CC6 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 00558CC9 mov [eax+0x08], edi
        goto loc_00558CD0;  // 00558CCC jmp 0x00558CD0
    }
    c.eax = 0u;  // 00558CCE xor eax, eax
loc_00558CD0:
    Push(c, c.ebx);  // 00558CD0 push ebx
    Push(c, c.eax);  // 00558CD1 push eax
    Push(c, c.edi);  // 00558CD2 push edi
    Push(c, c.ebx);  // 00558CD3 push ebx
    Push(c, c.ebx);  // 00558CD4 push ebx
    Push(c, c.ebx);  // 00558CD5 push ebx
    CallAt(c, R32(0x92216Cu), 0x00558CDC);  // 00558CD6 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00558CDC mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x934u);  // 00558CE1 mov edi, [eax+0x934]
    Push(c, 0xCu);  // 00558CE7 push 0x0C
    CallAt(c, R32(0x922928u), 0x00558CEF);  // 00558CE9 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00558CEF add esp, 0x1C
    if (c.eax != c.ebx) {  // 00558CF4 jz 0x00558D04
        W32(c.eax, 0x7F5BA0u);  // 00558CF6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00558CFC mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 00558CFF mov [eax+0x08], edi
        goto loc_00558D06;  // 00558D02 jmp 0x00558D06
    }
    c.eax = 0u;  // 00558D04 xor eax, eax
loc_00558D06:
    Push(c, c.ebx);  // 00558D06 push ebx
    Push(c, c.eax);  // 00558D07 push eax
    Push(c, c.edi);  // 00558D08 push edi
    Push(c, c.ebx);  // 00558D09 push ebx
    Push(c, c.ebx);  // 00558D0A push ebx
    Push(c, c.ebx);  // 00558D0B push ebx
    CallAt(c, R32(0x92216Cu), 0x00558D12);  // 00558D0C call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 00558D12 mov ecx, [0x00921E04]
    c.edi = R32(c.ecx + 0x890u);  // 00558D18 mov edi, [ecx+0x890]
    Push(c, 0xCu);  // 00558D1E push 0x0C
    CallAt(c, R32(0x922928u), 0x00558D26);  // 00558D20 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00558D26 add esp, 0x1C
    if (c.eax != c.ebx) {  // 00558D2B jz 0x00558D3B
        W32(c.eax, 0x7F5BA0u);  // 00558D2D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00558D33 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 00558D36 mov [eax+0x08], edi
        goto loc_00558D3D;  // 00558D39 jmp 0x00558D3D
    }
    c.eax = 0u;  // 00558D3B xor eax, eax
loc_00558D3D:
    Push(c, c.ebx);  // 00558D3D push ebx
    Push(c, c.eax);  // 00558D3E push eax
    Push(c, c.edi);  // 00558D3F push edi
    Push(c, c.ebx);  // 00558D40 push ebx
    Push(c, c.ebx);  // 00558D41 push ebx
    Push(c, c.ebx);  // 00558D42 push ebx
    CallAt(c, R32(0x92216Cu), 0x00558D49);  // 00558D43 call [0x0092216C]
    c.edx = R32(0x921E04u);  // 00558D49 mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x848u);  // 00558D4F mov edi, [edx+0x848]
    Push(c, 0xCu);  // 00558D55 push 0x0C
    CallAt(c, R32(0x922928u), 0x00558D5D);  // 00558D57 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00558D5D add esp, 0x1C
    if (c.eax != c.ebx) {  // 00558D62 jz 0x00558D72
        W32(c.eax, 0x7F5BA0u);  // 00558D64 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00558D6A mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 00558D6D mov [eax+0x08], edi
        goto loc_00558D74;  // 00558D70 jmp 0x00558D74
    }
    c.eax = 0u;  // 00558D72 xor eax, eax
loc_00558D74:
    Push(c, c.ebx);  // 00558D74 push ebx
    Push(c, c.eax);  // 00558D75 push eax
    Push(c, c.edi);  // 00558D76 push edi
    Push(c, c.ebx);  // 00558D77 push ebx
    Push(c, c.ebx);  // 00558D78 push ebx
    Push(c, c.ebx);  // 00558D79 push ebx
    CallAt(c, R32(0x92216Cu), 0x00558D80);  // 00558D7A call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00558D80 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00558D85 add esp, 0x18
    if (c.eax != c.ebx) {  // 00558D8A jz 0x00558D91
        c.eax = c.eax + 0x4u;  // 00558D8C add eax, 0x04
        goto loc_00558D93;  // 00558D8F jmp 0x00558D93
    }
    c.eax = 0u;  // 00558D91 xor eax, eax
loc_00558D93:
    c.edi = R32(c.eax);  // 00558D93 mov edi, [eax]
    Push(c, 0xCu);  // 00558D95 push 0x0C
    CallAt(c, R32(0x922928u), 0x00558D9D);  // 00558D97 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00558D9D add esp, 0x04
    if (c.eax != c.ebx) {  // 00558DA2 jz 0x00558DB6
        W32(c.eax, 0x7F5BA0u);  // 00558DA4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x555EA0u);  // 00558DAA mov dword ptr [eax+0x04], 0x555EA0
        W32(c.eax + 0x8u, c.edi);  // 00558DB1 mov [eax+0x08], edi
        goto loc_00558DB8;  // 00558DB4 jmp 0x00558DB8
    }
    c.eax = 0u;  // 00558DB6 xor eax, eax
loc_00558DB8:
    Push(c, c.ebx);  // 00558DB8 push ebx
    Push(c, c.eax);  // 00558DB9 push eax
    Push(c, c.edi);  // 00558DBA push edi
    Push(c, c.ebx);  // 00558DBB push ebx
    Push(c, c.ebx);  // 00558DBC push ebx
    Push(c, c.ebx);  // 00558DBD push ebx
    CallAt(c, R32(0x92216Cu), 0x00558DC4);  // 00558DBE call [0x0092216C]
    Push(c, 0x40800000u);  // 00558DC4 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00558DCE);  // 00558DC9 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00558DCE mov eax, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 00558DD3 add esp, 0x1C
    if (c.eax != c.ebx) {  // 00558DD8 jz 0x00558DDF
        c.edi = c.eax + 0x4u;  // 00558DDA lea edi, [eax+0x04]
        goto loc_00558DE1;  // 00558DDD jmp 0x00558DE1
    }
    c.edi = 0u;  // 00558DDF xor edi, edi
loc_00558DE1:
    Push(c, 0x802C4Cu);  // 00558DE1 push 0x802C4C
    c.ecx = c.esp + 0x28u;  // 00558DE6 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00558DEF);  // 00558DEA call 0x0011EB50
    c.edx = R32(c.edi);  // 00558DEF mov edx, [edi]
    c.ecx = c.esp + 0x18u;  // 00558DF1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00558DF5 push ecx
    Push(c, c.eax);  // 00558DF6 push eax
    Push(c, c.ecx);  // 00558DF7 push ecx
    c.eax = c.esp;  // 00558DF8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00558DFA mov [esp+0x20], esp
    Push(c, 0x5335F0u);  // 00558DFE push 0x5335F0
    Push(c, c.ebx);  // 00558E03 push ebx
    Push(c, c.ebx);  // 00558E04 push ebx
    Push(c, c.ebx);  // 00558E05 push ebx
    Push(c, c.ebx);  // 00558E06 push ebx
    W8(c.esp + 0x80u, uint8_t(0x15u));  // 00558E07 mov byte ptr [esp+0x80], 0x15
    W32(c.esp + 0x38u, 0x99u);  // 00558E0F mov dword ptr [esp+0x38], 0x99
    W32(c.eax, c.edx);  // 00558E17 mov [eax], edx
    CallAt(c, 0x004B0950, 0x00558E1E);  // 00558E19 call 0x004B0950
    c.esp = c.esp + 0x20u;  // 00558E1E add esp, 0x20
    c.ecx = c.esp + 0x24u;  // 00558E21 lea ecx, [esp+0x24]
    W8(c.esp + 0x60u, uint8_t(0x12u));  // 00558E25 mov byte ptr [esp+0x60], 0x12
    CallAt(c, 0x0011D640, 0x00558E2F);  // 00558E2A call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 00558E2F mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x60u, c.esi);  // 00558E35 mov [esp+0x60], esi
    if (ua != ub) {  // 00558E39 jz 0x00558E44
        Push(c, c.eax);  // 00558E3B push eax
        CallAt(c, 0x002F5E10, 0x00558E41);  // 00558E3C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00558E41 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x58u);  // 00558E44 mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 00558E48 pop edi
    c.esi = Pop(c);  // 00558E49 pop esi
    c.ebp = Pop(c);  // 00558E4A pop ebp
    W32(c.fs_base, c.ecx);  // 00558E4B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00558E52 pop ebx
    c.esp = c.esp + 0x54u;  // 00558E53 add esp, 0x54
    return Ret(c);  // 00558E56 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0053B4E0) { decomp::BroLvl_kasserine_WaitNotifyLoop_53B4E0(ctx); }
DECOMP_FUNC(00540F60) { decomp::BroLvl_kasserine_Ev03FirstHouseRoofy_WaitTillLoop_540F60(ctx); }
DECOMP_FUNC(00543430) { decomp::BroLvl_kasserine_Event6TankTargetBeforeExit_Wait_543430(ctx); }
DECOMP_FUNC(00544FD0) { decomp::BroLvl_kasserine_Ev06PinchedGermans_WaitTillLoop_544FD0(ctx); }
DECOMP_FUNC(00546A00) { decomp::BroLvl_kasserine_WaitLoop_546A00(ctx); }
DECOMP_FUNC(00550560) { decomp::BroLvl_kasserine_JumpOff_WaitTill_550560(ctx); }
DECOMP_FUNC(00558BED) { decomp::BroLvl_kasserine_Ev06SquadAndTanks_WaitLoop_558BED(ctx); }
