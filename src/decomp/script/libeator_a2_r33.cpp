// script / LIBEATOR mission section, agent 2 round 33: libeator level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_libeator_WaitTill_Unlink (00567490): calls Scr_WaitTill, the script interface's GScr_Unlink, the script interface's GScr_Delete, a tail jump to the script interface's GScr_LinkTo
void BroLvl_libeator_WaitTill_Unlink(X86Context& c) {
    c.eax = 0xD38C9EE3u;  // 00567490 mov eax, 0xD38C9EE3
    Push(c, c.eax);  // 00567495 push eax
    Push(c, c.ecx);  // 00567496 push ecx
    c.ecx = R32(0x921E54u);  // 00567497 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0x8ACu);  // 0056749D mov edx, [ecx+0x8AC]
    c.eax = c.esp;  // 005674A3 mov eax, esp
    W32(c.eax, c.edx);  // 005674A5 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005674AC);  // 005674A7 call 0x0011E570
    c.eax = R32(0x921E54u);  // 005674AC mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8ACu);  // 005674B1 mov ecx, [eax+0x8AC]
    Push(c, c.ecx);  // 005674B7 push ecx
    CallAt(c, R32(0x92250Cu), 0x005674BE);  // 005674B8 call [0x0092250C]
    c.edx = R32(c.esp + 0x14u);  // 005674BE mov edx, [esp+0x14]
    Push(c, c.edx);  // 005674C2 push edx
    CallAt(c, R32(0x922540u), 0x005674C9);  // 005674C3 call [0x00922540]
    c.eax = R32(0x921E54u);  // 005674C9 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005674CE mov ecx, [eax+0xA20]
    c.edx = R32(c.eax + 0x8ACu);  // 005674D4 mov edx, [eax+0x8AC]
    c.esp = c.esp + 0x10u;  // 005674DA add esp, 0x10
    W32(c.esp + 0x8u, c.ecx);  // 005674DD mov [esp+0x08], ecx
    W32(c.esp + 0x4u, c.edx);  // 005674E1 mov [esp+0x04], edx
    return Jump(c, R32(0x9224FCu));  // 005674E5 jmp [0x009224FC]
}

// BroLvl_libeator_GetEntArray_Wait_enemy (00567510): calls Scr_GetEntArray ("enemy"), Scr_Wait; in an SEH frame, its script strings released
void BroLvl_libeator_GetEntArray_Wait_enemy(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00567510 push 0xFFFFFFFF
    Push(c, 0x34C02Cu);  // 00567512 push 0x34C02C
    c.eax = R32(c.fs_base);  // 00567517 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056751D push eax
    W32(c.fs_base, c.esp);  // 0056751E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00567525 push ecx
    c.eax = R32(0x921E54u);  // 00567526 mov eax, [0x00921E54]
    Push(c, c.esi);  // 0056752B push esi
    W32(c.eax + 0xC5Cu, 0x0u);  // 0056752C mov dword ptr [eax+0xC5C], 0x00
    c.esi = 0x2D36ED4Eu;  // 00567536 mov esi, 0x2D36ED4E
    goto loc_00567540;  // 0056753B jmp 0x00567540
loc_00567540:
    Push(c, 0x82DCBCu);  // 00567540 push 0x82DCBC
    c.ecx = c.esp + 0x8u;  // 00567545 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0056754E);  // 00567549 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 0056754E mov ecx, [0x00921E54]
    Push(c, 0x0u);  // 00567554 push 0x00
    c.ecx = c.ecx + 0xA94u;  // 00567556 add ecx, 0xA94
    Push(c, c.ecx);  // 0056755C push ecx
    c.edx = c.esp + 0xCu;  // 0056755D lea edx, [esp+0x0C]
    Push(c, c.esi);  // 00567561 push esi
    Push(c, c.edx);  // 00567562 push edx
    W32(c.esp + 0x20u, 0x0u);  // 00567563 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011F5D0, 0x00567570);  // 0056756B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00567570 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00567573 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00567577 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00567584);  // 0056757F call 0x0011D640
    Push(c, 0x40E00000u);  // 00567584 push 0x40E00000
    CallAt(c, 0x0011E4F0, 0x0056758E);  // 00567589 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0056758E add esp, 0x04
    goto loc_00567540;  // 00567591 jmp 0x00567540
}

// BroLvl_libeator_EndOn_HudSetTextByHash (00568810): calls the script interface's Scr_EndOn, the script interface's GScr_HudSetTextByHash, Scr_Wait, the script interface's GScr_HudSetTextByHash, Scr_Wait, the script interface's GScr_HudSetTextByHash, Scr_Wait, the script interface's GScr_HudSetTextByHash, Scr_Wait, a tail jump to the script interface's GScr_HudSetTextByHash
void BroLvl_libeator_EndOn_HudSetTextByHash(X86Context& c) {
    c.eax = R32(0x921E54u);  // 00568810 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00568817 jz 0x0056881E
        c.eax = c.eax + 0x4u;  // 00568819 add eax, 0x04
        goto loc_00568820;  // 0056881C jmp 0x00568820
    }
    c.eax = 0u;  // 0056881E xor eax, eax
loc_00568820:
    c.eax = R32(c.eax);  // 00568820 mov eax, [eax]
    Push(c, 0xA264707Fu);  // 00568822 push 0xA264707F
    Push(c, c.eax);  // 00568827 push eax
    CallAt(c, R32(0x922188u), 0x0056882E);  // 00568828 call [0x00922188]
    Push(c, 0x2BF17A00u);  // 0056882E push 0x2BF17A00
    CallAt(c, R32(0x922364u), 0x00568839);  // 00568833 call [0x00922364]
    Push(c, 0x40800000u);  // 00568839 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00568843);  // 0056883E call 0x0011E4F0
    Push(c, 0x2BF17A01u);  // 00568843 push 0x2BF17A01
    CallAt(c, R32(0x922364u), 0x0056884E);  // 00568848 call [0x00922364]
    Push(c, 0x40800000u);  // 0056884E push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00568858);  // 00568853 call 0x0011E4F0
    Push(c, 0x2BF17A02u);  // 00568858 push 0x2BF17A02
    CallAt(c, R32(0x922364u), 0x00568863);  // 0056885D call [0x00922364]
    Push(c, 0x40800000u);  // 00568863 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0056886D);  // 00568868 call 0x0011E4F0
    Push(c, 0x2BF17A03u);  // 0056886D push 0x2BF17A03
    CallAt(c, R32(0x922364u), 0x00568878);  // 00568872 call [0x00922364]
    Push(c, 0x40800000u);  // 00568878 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00568882);  // 0056887D call 0x0011E4F0
    c.esp = c.esp + 0x28u;  // 00568882 add esp, 0x28
    W32(c.esp + 0x4u, 0xC5E8077Du);  // 00568885 mov dword ptr [esp+0x04], 0xC5E8077D
    return Jump(c, R32(0x922364u));  // 0056888D jmp [0x00922364]
}

// BroLvl_libeator_WaitFrames_QueueNotify (005689D0): calls Scr_WaitFrames, the script interface's Scr_QueueNotify (notify hash 0xCE9B4905)
void BroLvl_libeator_WaitFrames_QueueNotify(X86Context& c) {
    c.eax = R32(0x921E54u);  // 005689D0 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8E0u);  // 005689D5 mov ecx, [eax+0x8E0]
    if (int32_t(c.ecx) <= int32_t(0x3u)) goto loc_005689FA;  // 005689DE jle 0x005689FA
loc_005689E0:
    Push(c, 0x0u);  // 005689E0 push 0x00
    CallAt(c, 0x0011E540, 0x005689E7);  // 005689E2 call 0x0011E540
    c.eax = R32(0x921E54u);  // 005689E7 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8E0u);  // 005689EC mov ecx, [eax+0x8E0]
    c.esp = c.esp + 0x4u;  // 005689F2 add esp, 0x04
    if (int32_t(c.ecx) > int32_t(0x3u)) goto loc_005689E0;  // 005689F8 jnle 0x005689E0
loc_005689FA:
    c.eax = R32(c.eax + 0x4u);  // 005689FA mov eax, [eax+0x04]
    Push(c, 0xCE9B4905u);  // 005689FD push 0xCE9B4905
    Push(c, c.eax);  // 00568A02 push eax
    CallAt(c, R32(0x9221A4u), 0x00568A09);  // 00568A03 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00568A09 add esp, 0x08
    return Ret(c);  // 00568A0C ret
}

// BroLvl_libeator_Wait_QueueNotify_568FF0 (00568FF0): calls Scr_Wait, the script interface's Scr_QueueNotify (2 times) (notify hashes 0x40200000, 0x1455B627) (the same code as BroLvl_prologue_Wait_QueueNotify, 0x0041E700, of PROLOGUE)
void BroLvl_libeator_Wait_QueueNotify_568FF0(X86Context& c) {
    Push(c, 0x40200000u);  // 00568FF0 push 0x40200000
    CallAt(c, 0x0011E4F0, 0x00568FFA);  // 00568FF5 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 00568FFA mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00568FFF add esp, 0x04
    if (c.eax != 0) {  // 00569004 jz 0x0056901B
        c.eax = c.eax + 0x4u;  // 00569006 add eax, 0x04
        c.eax = R32(c.eax);  // 00569009 mov eax, [eax]
        Push(c, 0x1455B627u);  // 0056900B push 0x1455B627
        Push(c, c.eax);  // 00569010 push eax
        CallAt(c, R32(0x9221A4u), 0x00569017);  // 00569011 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00569017 add esp, 0x08
        return Ret(c);  // 0056901A ret
    }
    c.eax = 0u;  // 0056901B xor eax, eax
    c.eax = R32(c.eax);  // 0056901D mov eax, [eax]
    Push(c, 0x1455B627u);  // 0056901F push 0x1455B627
    Push(c, c.eax);  // 00569024 push eax
    CallAt(c, R32(0x9221A4u), 0x0056902B);  // 00569025 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0056902B add esp, 0x08
    return Ret(c);  // 0056902E ret
}

// BroLvl_libeator_WaitTill (005699E0): calls Scr_WaitTill
void BroLvl_libeator_WaitTill(X86Context& c) {
    c.eax = R32(0x921E54u);  // 005699E0 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005699E7 jz 0x005699EE
        c.ecx = c.eax + 0x4u;  // 005699E9 lea ecx, [eax+0x04]
        goto loc_005699F0;  // 005699EC jmp 0x005699F0
    }
    c.ecx = 0u;  // 005699EE xor ecx, ecx
loc_005699F0:
    c.eax = 0xCC86F5F8u;  // 005699F0 mov eax, 0xCC86F5F8
    Push(c, c.eax);  // 005699F5 push eax
    Push(c, c.ecx);  // 005699F6 push ecx
    c.ecx = R32(c.ecx);  // 005699F7 mov ecx, [ecx]
    c.eax = c.esp;  // 005699F9 mov eax, esp
    W32(c.eax, c.ecx);  // 005699FB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00569A02);  // 005699FD call 0x0011E570
    c.eax = R32(0x921E54u);  // 00569A02 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x9D8u);  // 00569A07 mov ecx, [eax+0x9D8]
    c.esp = c.esp + 0x8u;  // 00569A0D add esp, 0x08
    c.ecx = c.ecx + 1u;  // 00569A10 inc ecx
    W32(c.eax + 0x9D8u, c.ecx);  // 00569A11 mov [eax+0x9D8], ecx
    return Ret(c);  // 00569A17 ret
}

// BroLvl_libeator_WaitTill_FreeSound (00569C80): calls Scr_WaitTill, the script interface's GScr_FreeSound
void BroLvl_libeator_WaitTill_FreeSound(X86Context& c) {
    c.eax = R32(0x921E54u);  // 00569C80 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00569C87 jz 0x00569C8E
        c.eax = c.eax + 0x4u;  // 00569C89 add eax, 0x04
        goto loc_00569C90;  // 00569C8C jmp 0x00569C90
    }
    c.eax = 0u;  // 00569C8E xor eax, eax
loc_00569C90:
    c.eax = R32(c.eax);  // 00569C90 mov eax, [eax]
    c.ecx = 0x25C2CCF0u;  // 00569C92 mov ecx, 0x25C2CCF0
    Push(c, c.ecx);  // 00569C97 push ecx
    Push(c, c.ecx);  // 00569C98 push ecx
    c.ecx = c.esp;  // 00569C99 mov ecx, esp
    W32(c.ecx, c.eax);  // 00569C9B mov [ecx], eax
    CallAt(c, 0x0011E570, 0x00569CA2);  // 00569C9D call 0x0011E570
    c.ecx = R32(c.esp + 0x10u);  // 00569CA2 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00569CA6 push ecx
    CallAt(c, R32(0x9221F4u), 0x00569CAD);  // 00569CA7 call [0x009221F4]
    c.esp = c.esp + 0xCu;  // 00569CAD add esp, 0x0C
    return Ret(c);  // 00569CB0 ret
}

// BroLvl_libeator_WaitTill_QueueNotify (0056A280): calls Scr_WaitTill, the script interface's Scr_QueueNotify (2 times) (notify hashes 0x39EF83D7, 0x7BAF21CE); sets to 1 the byte +0xB90 of an object it holds (the level object for a notify)
void BroLvl_libeator_WaitTill_QueueNotify(X86Context& c) {
    c.eax = 0xE6F61FF2u;  // 0056A280 mov eax, 0xE6F61FF2
    Push(c, c.eax);  // 0056A285 push eax
    Push(c, c.ecx);  // 0056A286 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0056A287 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0056A28B mov eax, esp
    W32(c.eax, c.ecx);  // 0056A28D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0056A294);  // 0056A28F call 0x0011E570
    c.eax = R32(0x921E54u);  // 0056A294 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB90u)));  // 0056A299 mov cl, byte ptr [eax+0xB90]
    c.esp = c.esp + 0x8u;  // 0056A29F add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0056A2A4 jnz 0x0056A2CA
        W8(c.eax + 0xB90u, uint8_t(0x1u));  // 0056A2A6 mov byte ptr [eax+0xB90], 0x01
        c.edx = R32(0x921E54u);  // 0056A2AD mov edx, [0x00921E54]
        c.eax = R32(c.edx + 0x4u);  // 0056A2B3 mov eax, [edx+0x04]
        Push(c, 0x39EF83D7u);  // 0056A2B6 push 0x39EF83D7
        Push(c, c.eax);  // 0056A2BB push eax
        CallAt(c, R32(0x9221A4u), 0x0056A2C2);  // 0056A2BC call [0x009221A4]
        c.eax = R32(0x921E54u);  // 0056A2C2 mov eax, [0x00921E54]
        c.esp = c.esp + 0x8u;  // 0056A2C7 add esp, 0x08
    }
    W32(c.eax + 0x8E0u, R32(c.eax + 0x8E0u) - 1u);  // 0056A2CA dec [eax+0x8E0]
    c.eax = R32(0x921E54u);  // 0056A2D0 mov eax, [0x00921E54]
    if (int32_t(R32(c.eax + 0x8E0u)) < int32_t(0x3u)) {  // 0056A2DC jnl 0x0056A2F0
        c.ecx = R32(c.eax + 0x4u);  // 0056A2DE mov ecx, [eax+0x04]
        Push(c, 0x7BAF21CEu);  // 0056A2E1 push 0x7BAF21CE
        Push(c, c.ecx);  // 0056A2E6 push ecx
        CallAt(c, R32(0x9221A4u), 0x0056A2ED);  // 0056A2E7 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0056A2ED add esp, 0x08
    }
    return Ret(c);  // 0056A2F0 ret
}

// BroLvl_libeator_WaitFrames (0056A660): calls Scr_WaitFrames; sets to 1 the bytes +0xB80, +0xB80 of an object it holds (the level object for a notify)
void BroLvl_libeator_WaitFrames(X86Context& c) {
    c.eax = R32(0x921E54u);  // 0056A660 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x890u);  // 0056A665 mov ecx, [eax+0x890]
    Push(c, c.ecx);  // 0056A66B push ecx
    CallAt(c, R32(0x922214u), 0x0056A672);  // 0056A66C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056A672 add esp, 0x04
    if (c.eax == 0) goto loc_0056A6AF;  // 0056A677 jz 0x0056A6AF
    c.esp = c.esp;  // 0056A679 lea esp, [esp]
loc_0056A680:
    Push(c, 0x0u);  // 0056A680 push 0x00
    CallAt(c, 0x0011E540, 0x0056A687);  // 0056A682 call 0x0011E540
    c.edx = R32(0x921E54u);  // 0056A687 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0x890u);  // 0056A68D mov eax, [edx+0x890]
    Push(c, c.eax);  // 0056A693 push eax
    CallAt(c, R32(0x922214u), 0x0056A69A);  // 0056A694 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 0056A69A add esp, 0x08
    if (c.eax != 0) goto loc_0056A680;  // 0056A69F jnz 0x0056A680
    c.ecx = R32(0x921E54u);  // 0056A6A1 mov ecx, [0x00921E54]
    W8(c.ecx + 0xB80u, uint8_t(0x1u));  // 0056A6A7 mov byte ptr [ecx+0xB80], 0x01
    return Ret(c);  // 0056A6AE ret
loc_0056A6AF:
    c.edx = R32(0x921E54u);  // 0056A6AF mov edx, [0x00921E54]
    W8(c.edx + 0xB80u, uint8_t(0x1u));  // 0056A6B5 mov byte ptr [edx+0xB80], 0x01
    return Ret(c);  // 0056A6BC ret
}

// ScrField_h003768b8_LIBEATOR_2 (0056EF10): calls Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound
void ScrField_h003768b8_LIBEATOR_2(X86Context& c) {
    Push(c, c.esi);  // 0056EF10 push esi
    c.esi = R32(c.esp + 0xCu);  // 0056EF11 mov esi, [esp+0x0C]
    c.eax = 0xD8D2AA25u;  // 0056EF15 mov eax, 0xD8D2AA25
    Push(c, c.eax);  // 0056EF1A push eax
    Push(c, c.ecx);  // 0056EF1B push ecx
    c.eax = c.esp;  // 0056EF1C mov eax, esp
    W32(c.eax, c.esi);  // 0056EF1E mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056EF25);  // 0056EF20 call 0x0011E570
    Push(c, c.esi);  // 0056EF25 push esi
    CallAt(c, 0x0011DB20, 0x0056EF2B);  // 0056EF26 call 0x0011DB20
    c.esi = c.eax;  // 0056EF2B mov esi, eax
    c.esp = c.esp + 0xCu;  // 0056EF2D add esp, 0x0C
    if (c.esi == 0) {  // 0056EF32 jnz 0x0056EF39
        c.esi = 0x922E94u;  // 0056EF34 mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0056EF39 push 0x3768B8
    c.ecx = c.esi;  // 0056EF3E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056EF45);  // 0056EF40 call 0x0011DB70
    if (c.eax == 0) {  // 0056EF47 jnz 0x0056EF5B
        c.eax = R32(0x922EC0u);  // 0056EF49 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056EF4E push eax
        Push(c, 0x3768B8u);  // 0056EF4F push 0x3768B8
        c.ecx = c.esi;  // 0056EF54 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056EF5B);  // 0056EF56 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0056EF5B mov eax, [eax]
    Push(c, c.eax);  // 0056EF5D push eax
    CallAt(c, R32(0x9221F4u), 0x0056EF64);  // 0056EF5E call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 0056EF64 add esp, 0x04
    c.esi = Pop(c);  // 0056EF67 pop esi
    return Ret(c);  // 0056EF68 ret
}

// BroLvl_libeator_Notify9573C605 (005754D0): calls 0x56BCB0, the script interface's Scr_QueueNotify (2 times) (notify hash 0x9573C605)
void BroLvl_libeator_Notify9573C605(X86Context& c) {
    Push(c, c.ecx);  // 005754D0 push ecx
    c.ecx = R32(0x921E54u);  // 005754D1 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xBA4u);  // 005754D7 mov edx, [ecx+0xBA4]
    c.eax = c.esp;  // 005754DD mov eax, esp
    W32(c.eax, c.edx);  // 005754DF mov [eax], edx
    CallAt(c, 0x0056BCB0, 0x005754E6);  // 005754E1 call 0x0056BCB0
    c.eax = R32(0x921E54u);  // 005754E6 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005754EB add esp, 0x04
    if (c.eax != 0) {  // 005754F0 jz 0x005754F7
        c.eax = c.eax + 0x4u;  // 005754F2 add eax, 0x04
        goto loc_005754F9;  // 005754F5 jmp 0x005754F9
    }
    c.eax = 0u;  // 005754F7 xor eax, eax
loc_005754F9:
    c.eax = R32(c.eax);  // 005754F9 mov eax, [eax]
    Push(c, 0x9573C605u);  // 005754FB push 0x9573C605
    Push(c, c.eax);  // 00575500 push eax
    CallAt(c, R32(0x9221A4u), 0x00575507);  // 00575501 call [0x009221A4]
    c.ecx = R32(0x921E54u);  // 00575507 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xBA4u);  // 0057550D mov edx, [ecx+0xBA4]
    Push(c, 0x6D65A05u);  // 00575513 push 0x6D65A05
    Push(c, c.edx);  // 00575518 push edx
    CallAt(c, R32(0x9221A4u), 0x0057551F);  // 00575519 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0057551F add esp, 0x10
    return Ret(c);  // 00575522 ret
}

// BroLvl_libeator_WaitTill_SetKeyFieldsFromDefaults (0057C960): calls Scr_WaitTill, BroLvl_liberator_SetKeyFieldsFromDefaults
void BroLvl_libeator_WaitTill_SetKeyFieldsFromDefaults(X86Context& c) {
    Push(c, c.esi);  // 0057C960 push esi
    c.esi = R32(c.esp + 0xCu);  // 0057C961 mov esi, [esp+0x0C]
    c.eax = 0x6730AE8u;  // 0057C965 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0057C96A push eax
    Push(c, c.ecx);  // 0057C96B push ecx
    c.eax = c.esp;  // 0057C96C mov eax, esp
    W32(c.eax, c.esi);  // 0057C96E mov [eax], esi
    CallAt(c, 0x0011E570, 0x0057C975);  // 0057C970 call 0x0011E570
    c.eax = R32(0x921E54u);  // 0057C975 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0057C97A add esp, 0x08
    if (c.eax != 0) {  // 0057C97F jz 0x0057C986
        c.ecx = c.eax + 0x4u;  // 0057C981 lea ecx, [eax+0x04]
        goto loc_0057C988;  // 0057C984 jmp 0x0057C988
    }
    c.ecx = 0u;  // 0057C986 xor ecx, ecx
loc_0057C988:
    Push(c, c.ecx);  // 0057C988 push ecx
    c.eax = c.esp;  // 0057C989 mov eax, esp
    W32(c.eax, c.esi);  // 0057C98B mov [eax], esi
    Push(c, c.ecx);  // 0057C98D push ecx
    c.ecx = R32(c.ecx);  // 0057C98E mov ecx, [ecx]
    c.eax = c.esp;  // 0057C990 mov eax, esp
    W32(c.eax, c.ecx);  // 0057C992 mov [eax], ecx
    CallAt(c, 0x00570E40, 0x0057C999);  // 0057C994 call 0x00570E40
    c.esp = c.esp + 0x8u;  // 0057C999 add esp, 0x08
    c.esi = Pop(c);  // 0057C99C pop esi
    return Ret(c);  // 0057C99D ret
}

// BroLvl_libeator_NotifyD8D2AA25 (0057CBD0): calls the script interface's Scr_QueueNotify, the script interface's Scr_RandomInt, Scr_Wait, Scr_StartThreadFunctor1 (notify hash 0xD8D2AA25)
void BroLvl_libeator_NotifyD8D2AA25(X86Context& c) {
    Push(c, c.esi);  // 0057CBD0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0057CBD1 mov esi, [esp+0x08]
    Push(c, 0xD8D2AA25u);  // 0057CBD5 push 0xD8D2AA25
    Push(c, c.esi);  // 0057CBDA push esi
    CallAt(c, R32(0x9221A4u), 0x0057CBE1);  // 0057CBDB call [0x009221A4]
    Push(c, 0x4u);  // 0057CBE1 push 0x04
    CallAt(c, R32(0x92222Cu), 0x0057CBE9);  // 0057CBE3 call [0x0092222C]
    c.eax = c.eax + 1u;  // 0057CBE9 inc eax
    c.esp = c.esp + 0x8u;  // 0057CBEA add esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0057CBED cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0057CBF1 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0057CBFB);  // 0057CBF6 call 0x0011E4F0
    c.eax = c.esp;  // 0057CBFB mov eax, esp
    Push(c, 0x572540u);  // 0057CBFD push 0x572540
    Push(c, 0x0u);  // 0057CC02 push 0x00
    Push(c, 0x0u);  // 0057CC04 push 0x00
    Push(c, 0x0u);  // 0057CC06 push 0x00
    Push(c, 0x0u);  // 0057CC08 push 0x00
    W32(c.eax, c.esi);  // 0057CC0A mov [eax], esi
    CallAt(c, 0x0011A910, 0x0057CC11);  // 0057CC0C call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0057CC11 add esp, 0x18
    c.esi = Pop(c);  // 0057CC14 pop esi
    return Ret(c);  // 0057CC15 ret
}

// BroLvl_libeator_WaitTill_StartThreadFunctor1 (005821B0): calls Scr_WaitTill, Scr_StartThreadFunctor1; sets to 1 the byte +0xB34 of an object it holds (the level object for a notify)
void BroLvl_libeator_WaitTill_StartThreadFunctor1(X86Context& c) {
    c.eax = R32(0x921E54u);  // 005821B0 mov eax, [0x00921E54]
    W8(c.eax + 0xB34u, uint8_t(0x0u));  // 005821B5 mov byte ptr [eax+0xB34], 0x00
    c.eax = R32(0x921E54u);  // 005821BC mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005821C3 jz 0x005821CA
        c.ecx = c.eax + 0x4u;  // 005821C5 lea ecx, [eax+0x04]
        goto loc_005821CC;  // 005821C8 jmp 0x005821CC
    }
    c.ecx = 0u;  // 005821CA xor ecx, ecx
loc_005821CC:
    c.eax = 0x8C18FB0Fu;  // 005821CC mov eax, 0x8C18FB0F
    Push(c, c.eax);  // 005821D1 push eax
    Push(c, c.ecx);  // 005821D2 push ecx
    c.ecx = R32(c.ecx);  // 005821D3 mov ecx, [ecx]
    c.eax = c.esp;  // 005821D5 mov eax, esp
    W32(c.eax, c.ecx);  // 005821D7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005821DE);  // 005821D9 call 0x0011E570
    c.edx = R32(0x921E54u);  // 005821DE mov edx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005821E4 add esp, 0x04
    c.eax = c.esp;  // 005821E7 mov eax, esp
    Push(c, 0x576550u);  // 005821E9 push 0x576550
    Push(c, 0x0u);  // 005821EE push 0x00
    W8(c.edx + 0xB34u, uint8_t(0x1u));  // 005821F0 mov byte ptr [edx+0xB34], 0x01
    c.ecx = R32(0x921E54u);  // 005821F7 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xBDCu);  // 005821FD mov edx, [ecx+0xBDC]
    Push(c, 0x0u);  // 00582203 push 0x00
    Push(c, 0x0u);  // 00582205 push 0x00
    Push(c, 0x0u);  // 00582207 push 0x00
    W32(c.eax, c.edx);  // 00582209 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00582210);  // 0058220B call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00582210 add esp, 0x18
    return Ret(c);  // 00582213 ret
}

// BroLvl_libeator_Wait_DynArray_Resize (00598E20): calls Scr_Wait, DynArray_Resize, BroLvl_liberator_PlayDialogArray
void BroLvl_libeator_Wait_DynArray_Resize(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00598E20 push ebx
    Push(c, c.esi);  // 00598E21 push esi
    Push(c, c.edi);  // 00598E22 push edi
    Push(c, 0x3F800000u);  // 00598E23 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00598E2D);  // 00598E28 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 00598E2D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 00598E33 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 00598E39 add esi, 0xC94
    c.esp = c.esp + 0x4u;  // 00598E3F add esp, 0x04
    ua = c.eax;
    c.edi = 0x14u;  // 00598E44 mov edi, 0x14
    c.ebx = 0x3u;  // 00598E49 mov ebx, 0x03
    if (int32_t(ua) == 0) {  // 00598E4E jnbe 0x00598E5B
        Push(c, 0x4u);  // 00598E50 push 0x04
        Push(c, 0x1u);  // 00598E52 push 0x01
        c.ecx = c.esi;  // 00598E54 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00598E5B);  // 00598E56 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00598E5B mov esi, [esi]
    c.eax = R32(c.esi);  // 00598E5D mov eax, [esi]
    Push(c, c.ecx);  // 00598E5F push ecx
    c.ecx = c.esp;  // 00598E60 mov ecx, esp
    Push(c, c.edi);  // 00598E62 push edi
    Push(c, c.ebx);  // 00598E63 push ebx
    W8(c.ecx, uint8_t(0x1u));  // 00598E64 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 00598E67 push ecx
    c.ecx = c.esp;  // 00598E68 mov ecx, esp
    W32(c.ecx, c.eax);  // 00598E6A mov [ecx], eax
    CallAt(c, 0x00593690, 0x00598E71);  // 00598E6C call 0x00593690
    c.esp = c.esp + 0x10u;  // 00598E71 add esp, 0x10
    c.edi = Pop(c);  // 00598E74 pop edi
    c.esi = Pop(c);  // 00598E75 pop esi
    c.ebx = Pop(c);  // 00598E76 pop ebx
    return Ret(c);  // 00598E77 ret
}

// BroLvl_libeator_StartThread_ent_vec_PROLOGUE_WaitFrames (005AB760): calls Scr_StartThread_ent_vec_PROLOGUE, Scr_WaitFrames, the script interface's Scr_QueueNotify, the script interface's GScr_Delete (notify hash 0xE6F61FF2)
void BroLvl_libeator_StartThread_ent_vec_PROLOGUE_WaitFrames(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E54u);  // 005AB760 mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.esi);  // 005AB767 push esi
    if (ua != 0) {  // 005AB768 jz 0x005AB76F
        c.ecx = c.eax + 0x4u;  // 005AB76A lea ecx, [eax+0x04]
        goto loc_005AB771;  // 005AB76D jmp 0x005AB771
    }
    c.ecx = 0u;  // 005AB76F xor ecx, ecx
loc_005AB771:
    c.eax = c.esp + 0xCu;  // 005AB771 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005AB775 push eax
    Push(c, c.ecx);  // 005AB776 push ecx
    c.ecx = R32(c.ecx);  // 005AB777 mov ecx, [ecx]
    c.eax = c.esp;  // 005AB779 mov eax, esp
    Push(c, 0x5A00A0u);  // 005AB77B push 0x5A00A0
    Push(c, 0x0u);  // 005AB780 push 0x00
    Push(c, 0x0u);  // 005AB782 push 0x00
    Push(c, 0x0u);  // 005AB784 push 0x00
    Push(c, 0x0u);  // 005AB786 push 0x00
    W32(c.eax, c.ecx);  // 005AB788 mov [eax], ecx
    CallAt(c, 0x0045A540, 0x005AB78F);  // 005AB78A call 0x0045A540
    Push(c, 0x0u);  // 005AB78F push 0x00
    CallAt(c, 0x0011E540, 0x005AB796);  // 005AB791 call 0x0011E540
    c.esi = R32(c.esp + 0x28u);  // 005AB796 mov esi, [esp+0x28]
    Push(c, 0xE6F61FF2u);  // 005AB79A push 0xE6F61FF2
    Push(c, c.esi);  // 005AB79F push esi
    CallAt(c, R32(0x9221A4u), 0x005AB7A6);  // 005AB7A0 call [0x009221A4]
    Push(c, c.esi);  // 005AB7A6 push esi
    CallAt(c, R32(0x922540u), 0x005AB7AD);  // 005AB7A7 call [0x00922540]
    c.esp = c.esp + 0x2Cu;  // 005AB7AD add esp, 0x2C
    c.esi = Pop(c);  // 005AB7B0 pop esi
    return Ret(c);  // 005AB7B1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00567490) { decomp::BroLvl_libeator_WaitTill_Unlink(ctx); }
DECOMP_FUNC(00567510) { decomp::BroLvl_libeator_GetEntArray_Wait_enemy(ctx); }
DECOMP_FUNC(00568810) { decomp::BroLvl_libeator_EndOn_HudSetTextByHash(ctx); }
DECOMP_FUNC(005689D0) { decomp::BroLvl_libeator_WaitFrames_QueueNotify(ctx); }
DECOMP_FUNC(00568FF0) { decomp::BroLvl_libeator_Wait_QueueNotify_568FF0(ctx); }
DECOMP_FUNC(005699E0) { decomp::BroLvl_libeator_WaitTill(ctx); }
DECOMP_FUNC(00569C80) { decomp::BroLvl_libeator_WaitTill_FreeSound(ctx); }
DECOMP_FUNC(0056A280) { decomp::BroLvl_libeator_WaitTill_QueueNotify(ctx); }
DECOMP_FUNC(0056A660) { decomp::BroLvl_libeator_WaitFrames(ctx); }
DECOMP_FUNC(0056EF10) { decomp::ScrField_h003768b8_LIBEATOR_2(ctx); }
DECOMP_FUNC(005754D0) { decomp::BroLvl_libeator_Notify9573C605(ctx); }
DECOMP_FUNC(0057C960) { decomp::BroLvl_libeator_WaitTill_SetKeyFieldsFromDefaults(ctx); }
DECOMP_FUNC(0057CBD0) { decomp::BroLvl_libeator_NotifyD8D2AA25(ctx); }
DECOMP_FUNC(005821B0) { decomp::BroLvl_libeator_WaitTill_StartThreadFunctor1(ctx); }
DECOMP_FUNC(00598E20) { decomp::BroLvl_libeator_Wait_DynArray_Resize(ctx); }
DECOMP_FUNC(005AB760) { decomp::BroLvl_libeator_StartThread_ent_vec_PROLOGUE_WaitFrames(ctx); }
