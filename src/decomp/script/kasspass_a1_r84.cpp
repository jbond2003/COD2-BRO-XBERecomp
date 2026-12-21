// script / KASSPASS mission section, agent 1 round 84: kasspass level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasserine_pass_JeepToEndNode_WaitTillLoop_4F8445 (004F8445): a piece of BroLvl_kasserine_pass_JeepToEndNode (+0xBB5); the texts active, KASSERINE_PASS_OBJ_USE_PANZERSCHRECK_, _OF_3, done, e6_escort_engineers_to_minefield, e7_defend_engineers_objective, e8_regroup_objective, e8_recapture_waypoints, e8_recapture_waypoints_set_two, m2a1_, KASSERINE_PASS_OBJ_RECAPTURE_ARTILLERY_, e9_sdk_charge_glow, e9_sdk, e9_regroup_objective; calls ScriptString_FromText, ScrString_AppendInt, ScriptString_ConcatText, Scr_HashScriptString, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x922B20, 0x9222B4, 0x9222D0, 0x9222BC, 0x922928, 0x92216C, 0x9222B8, 0x9221C4, 0x9221A4, 0x922564; a loop
void BroLvl_kasserine_pass_JeepToEndNode_WaitTillLoop_4F8445(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp;  // 004F8445 lea esp, [esp]
    c.esp = c.esp;  // 004F844C lea esp, [esp]
loc_004F8450:
    Push(c, 0x83AECCu);  // 004F8450 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8455 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F845E);  // 004F8459 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F845E mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x930u);  // 004F8463 mov ecx, [eax+0x930]
    Push(c, c.ecx);  // 004F8469 push ecx
    c.edx = c.esp + 0x20u;  // 004F846A lea edx, [esp+0x20]
    Push(c, 0x8006D4u);  // 004F846E push 0x8006D4
    Push(c, c.edx);  // 004F8473 push edx
    W32(c.esp + 0x64u, 0x16u);  // 004F8474 mov dword ptr [esp+0x64], 0x16
    CallAt(c, 0x0011A7D0, 0x004F8481);  // 004F847C call 0x0011A7D0
    Push(c, 0x8006CCu);  // 004F8481 push 0x8006CC
    Push(c, c.eax);  // 004F8486 push eax
    c.eax = c.esp + 0x34u;  // 004F8487 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004F848B push eax
    W8(c.esp + 0x70u, uint8_t(0x17u));  // 004F848C mov byte ptr [esp+0x70], 0x17
    CallAt(c, 0x0011EEC0, 0x004F8496);  // 004F8491 call 0x0011EEC0
    c.edi = c.eax;  // 004F8496 mov edi, eax
    c.ecx = R32(c.esp + 0x28u);  // 004F8498 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 004F849C push ecx
    c.edx = c.esp + 0x60u;  // 004F849D lea edx, [esp+0x60]
    Push(c, c.edx);  // 004F84A1 push edx
    W8(c.esp + 0x78u, uint8_t(0x18u));  // 004F84A2 mov byte ptr [esp+0x78], 0x18
    CallAt(c, R32(0x922B20u), 0x004F84AD);  // 004F84A7 call [0x00922B20]
    c.ebp = R32(c.eax);  // 004F84AD mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 004F84AF mov ebx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F84B2 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 004F84B5 lea ecx, [esp+0x48]
    Push(c, c.edi);  // 004F84B9 push edi
    Push(c, c.ecx);  // 004F84BA push ecx
    W32(c.esp + 0x68u, c.eax);  // 004F84BB mov [esp+0x68], eax
    CallAt(c, 0x0011D8B0, 0x004F84C4);  // 004F84BF call 0x0011D8B0
    c.edx = R32(0x921DBCu);  // 004F84C4 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F84CA mov ecx, [edx+0x9E4]
    c.edx = R32(c.esp + 0x68u);  // 004F84D0 mov edx, [esp+0x68]
    c.eax = R32(c.eax);  // 004F84D4 mov eax, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 004F84D6 mov [esp+0x5C], edx
    c.edx = c.esp + 0x54u;  // 004F84DA lea edx, [esp+0x54]
    Push(c, c.edx);  // 004F84DE push edx
    Push(c, c.eax);  // 004F84DF push eax
    c.eax = c.esp + 0x44u;  // 004F84E0 lea eax, [esp+0x44]
    Push(c, c.eax);  // 004F84E4 push eax
    Push(c, c.ecx);  // 004F84E5 push ecx
    W32(c.esp + 0x64u, c.ebp);  // 004F84E6 mov [esp+0x64], ebp
    W32(c.esp + 0x68u, c.ebx);  // 004F84EA mov [esp+0x68], ebx
    CallAt(c, R32(0x9222B4u), 0x004F84F4);  // 004F84EE call [0x009222B4]
    c.esp = c.esp + 0x38u;  // 004F84F4 add esp, 0x38
    c.ecx = c.esp + 0x20u;  // 004F84F7 lea ecx, [esp+0x20]
    W8(c.esp + 0x58u, uint8_t(0x17u));  // 004F84FB mov byte ptr [esp+0x58], 0x17
    CallAt(c, 0x0011D640, 0x004F8505);  // 004F8500 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004F8505 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0x16u));  // 004F8509 mov byte ptr [esp+0x58], 0x16
    CallAt(c, 0x0011D640, 0x004F8513);  // 004F850E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004F8513 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8517 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8520);  // 004F851B call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F8520 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8526 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F852C push eax
    CallAt(c, R32(0x9222D0u), 0x004F8533);  // 004F852D call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8533 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8538 add esp, 0x04
    if (c.eax != 0) {  // 004F853D jz 0x004F8544
        c.ecx = c.eax + 0x4u;  // 004F853F lea ecx, [eax+0x04]
        goto loc_004F8546;  // 004F8542 jmp 0x004F8546
    }
    c.ecx = 0u;  // 004F8544 xor ecx, ecx
loc_004F8546:
    c.edx = R32(c.esp + 0x18u);  // 004F8546 mov edx, [esp+0x18]
    Push(c, c.edx);  // 004F854A push edx
    Push(c, c.ecx);  // 004F854B push ecx
    c.ecx = R32(c.ecx);  // 004F854C mov ecx, [ecx]
    c.eax = c.esp;  // 004F854E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004F8550 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 004F8554 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F855B);  // 004F8556 call 0x0011E570
    c.edx = R32(0x921DBCu);  // 004F855B mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x930u);  // 004F8561 mov eax, [edx+0x930]
    c.ecx = 0u;  // 004F8567 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 004F8569 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004F856E setnle cl
    c.eax = c.ecx;  // 004F8571 mov eax, ecx
    if (c.eax != 0) goto loc_004F8450;  // 004F8575 jnz 0x004F8450
    Push(c, 0x83AECCu);  // 004F857B push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8580 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8589);  // 004F8584 call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 004F8589 mov edx, [esp+0x10]
    Push(c, c.edx);  // 004F858D push edx
    c.eax = c.esp + 0x48u;  // 004F858E lea eax, [esp+0x48]
    Push(c, c.eax);  // 004F8592 push eax
    W32(c.esp + 0x60u, 0x19u);  // 004F8593 mov dword ptr [esp+0x60], 0x19
    CallAt(c, R32(0x922B20u), 0x004F85A1);  // 004F859B call [0x00922B20]
    c.edx = R32(c.eax);  // 004F85A1 mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F85A3 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F85A9 mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x34u, c.edx);  // 004F85AF mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F85B3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F85B6 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F85B9 mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F85BD lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F85C1 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F85C2 mov [esp+0x40], eax
    Push(c, 0x822AE122u);  // 004F85C6 push 0x822AE122
    c.eax = c.esp + 0x24u;  // 004F85CB lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F85CF push eax
    Push(c, c.ecx);  // 004F85D0 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F85D7);  // 004F85D1 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F85D7 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F85DA lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F85DE mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F85E7);  // 004F85E2 call 0x0011D640
    Push(c, 0x83AE34u);  // 004F85E7 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F85EC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F85F5);  // 004F85F0 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 004F85F5 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F85FB mov eax, [ecx+0x9E4]
    c.edx = c.esp + 0x14u;  // 004F8601 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004F8605 push edx
    Push(c, c.eax);  // 004F8606 push eax
    W32(c.esp + 0x60u, 0x1Au);  // 004F8607 mov dword ptr [esp+0x60], 0x1A
    CallAt(c, R32(0x9222BCu), 0x004F8615);  // 004F860F call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F8615 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F8618 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F861C mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8625);  // 004F8620 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F8625 mov eax, [0x00921DBC]
    W32(c.eax + 0x9E4u, R32(c.eax + 0x9E4u) + 1u);  // 004F862A inc [eax+0x9E4]
    Push(c, 0x83AECCu);  // 004F8630 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8635 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F863E);  // 004F8639 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F863E mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x8BCu);  // 004F8643 mov ecx, [eax+0x8BC]
    Push(c, c.ecx);  // 004F8649 push ecx
    c.edx = c.esp + 0x48u;  // 004F864A lea edx, [esp+0x48]
    Push(c, c.edx);  // 004F864E push edx
    W32(c.esp + 0x60u, 0x1Bu);  // 004F864F mov dword ptr [esp+0x60], 0x1B
    CallAt(c, R32(0x922B20u), 0x004F865D);  // 004F8657 call [0x00922B20]
    c.edx = R32(c.eax);  // 004F865D mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F865F mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F8665 mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x34u, c.edx);  // 004F866B mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F866F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F8672 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8675 mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8679 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F867D push edx
    W32(c.esp + 0x40u, c.eax);  // 004F867E mov [esp+0x40], eax
    Push(c, 0x71DA05EEu);  // 004F8682 push 0x71DA05EE
    c.eax = c.esp + 0x24u;  // 004F8687 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F868B push eax
    Push(c, c.ecx);  // 004F868C push ecx
    CallAt(c, R32(0x9222B4u), 0x004F8693);  // 004F868D call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F8693 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8696 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F869A mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F86A3);  // 004F869E call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F86A3 mov eax, [0x00921DBC]
    c.edi = R32(c.eax + 0x8BCu);  // 004F86A8 mov edi, [eax+0x8BC]
    c.ebx = c.eax + 0x9E4u;  // 004F86AE lea ebx, [eax+0x9E4]
    Push(c, 0x14u);  // 004F86B4 push 0x14
    CallAt(c, R32(0x922928u), 0x004F86BC);  // 004F86B6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004F86BC add esp, 0x04
    if (c.eax != 0) {  // 004F86C1 jz 0x004F86E1
        W32(c.eax, 0x7FFC08u);  // 004F86C3 mov dword ptr [eax], 0x7FFC08
        W32(c.eax + 0x4u, 0x4EB340u);  // 004F86C9 mov dword ptr [eax+0x04], 0x4EB340
        W32(c.eax + 0x8u, c.edi);  // 004F86D0 mov [eax+0x08], edi
        c.ecx = R32(c.ebx);  // 004F86D3 mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 004F86D5 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x2CB1EFF7u);  // 004F86D8 mov dword ptr [eax+0x10], 0x2CB1EFF7
        goto loc_004F86E3;  // 004F86DF jmp 0x004F86E3
    }
    c.eax = 0u;  // 004F86E1 xor eax, eax
loc_004F86E3:
    Push(c, 0x0u);  // 004F86E3 push 0x00
    Push(c, c.eax);  // 004F86E5 push eax
    Push(c, c.edi);  // 004F86E6 push edi
    Push(c, 0x0u);  // 004F86E7 push 0x00
    Push(c, 0x0u);  // 004F86E9 push 0x00
    Push(c, 0x0u);  // 004F86EB push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F86F3);  // 004F86ED call [0x0092216C]
    c.edx = R32(0x921DBCu);  // 004F86F3 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E4u);  // 004F86F9 mov eax, [edx+0x9E4]
    Push(c, c.eax);  // 004F86FF push eax
    CallAt(c, R32(0x9222D0u), 0x004F8706);  // 004F8700 call [0x009222D0]
    c.ecx = R32(0x921DBCu);  // 004F8706 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x1Cu;  // 004F870C add esp, 0x1C
    if (c.ecx != 0) {  // 004F8711 jz 0x004F8718
        c.ecx = c.ecx + 0x4u;  // 004F8713 add ecx, 0x04
        goto loc_004F871A;  // 004F8716 jmp 0x004F871A
    }
    c.ecx = 0u;  // 004F8718 xor ecx, ecx
loc_004F871A:
    c.eax = 0x2CB1EFF7u;  // 004F871A mov eax, 0x2CB1EFF7
    Push(c, c.eax);  // 004F871F push eax
    Push(c, c.ecx);  // 004F8720 push ecx
    c.ecx = R32(c.ecx);  // 004F8721 mov ecx, [ecx]
    c.eax = c.esp;  // 004F8723 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F8725 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 004F8729 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F8730);  // 004F872B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F8730 add esp, 0x08
    Push(c, 0x83AE34u);  // 004F8733 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F8738 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8741);  // 004F873C call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F8741 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E4u);  // 004F8747 mov eax, [edx+0x9E4]
    c.ecx = c.esp + 0x14u;  // 004F874D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F8751 push ecx
    Push(c, c.eax);  // 004F8752 push eax
    W32(c.esp + 0x60u, 0x1Cu);  // 004F8753 mov dword ptr [esp+0x60], 0x1C
    CallAt(c, R32(0x9222BCu), 0x004F8761);  // 004F875B call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F8761 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F8764 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8768 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8771);  // 004F876C call 0x0011D640
    Push(c, 0x2u);  // 004F8771 push 0x02
    CallAt(c, R32(0x9222B8u), 0x004F8779);  // 004F8773 call [0x009222B8]
    Push(c, 0x3u);  // 004F8779 push 0x03
    CallAt(c, R32(0x9222B8u), 0x004F8781);  // 004F877B call [0x009222B8]
    c.edx = R32(0x921DBCu);  // 004F8781 mov edx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F8787 add esp, 0x08
    c.ebx = 0x1u;  // 004F878A mov ebx, 0x01
    Push(c, 0x8006A8u);  // 004F878F push 0x8006A8
    c.ecx = c.esp + 0x18u;  // 004F8794 lea ecx, [esp+0x18]
    W32(c.edx + 0x9E4u, c.ebx);  // 004F8798 mov [edx+0x9E4], ebx
    CallAt(c, 0x0011EB50, 0x004F87A3);  // 004F879E call 0x0011EB50
    Push(c, 0x0u);  // 004F87A3 push 0x00
    Push(c, 0x0u);  // 004F87A5 push 0x00
    Push(c, 0x0u);  // 004F87A7 push 0x00
    c.eax = c.esp + 0x20u;  // 004F87A9 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F87AD push 0xD786B4C
    Push(c, c.eax);  // 004F87B2 push eax
    W32(c.esp + 0x6Cu, 0x1Du);  // 004F87B3 mov dword ptr [esp+0x6C], 0x1D
    CallAt(c, R32(0x9221C4u), 0x004F87C1);  // 004F87BB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F87C1 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F87C4 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F87C8 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F87CA mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F87D3);  // 004F87CE call 0x0011D640
    Push(c, 0x83AECCu);  // 004F87D3 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F87D8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F87E1);  // 004F87DC call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 004F87E1 lea ecx, [esp+0x44]
    Push(c, c.edi);  // 004F87E5 push edi
    Push(c, c.ecx);  // 004F87E6 push ecx
    W32(c.esp + 0x60u, 0x1Eu);  // 004F87E7 mov dword ptr [esp+0x60], 0x1E
    CallAt(c, R32(0x922B20u), 0x004F87F5);  // 004F87EF call [0x00922B20]
    c.edx = R32(0x921DBCu);  // 004F87F5 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F87FB mov ecx, [edx+0x9E4]
    c.edx = R32(c.eax);  // 004F8801 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004F8803 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8807 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F880A mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F880D mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8811 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8815 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8816 mov [esp+0x40], eax
    Push(c, 0xCBA38D53u);  // 004F881A push 0xCBA38D53
    c.eax = c.esp + 0x24u;  // 004F881F lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8823 push eax
    Push(c, c.ecx);  // 004F8824 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F882B);  // 004F8825 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F882B add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F882E lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8832 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F883B);  // 004F8836 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F883B mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8841 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F8847 push eax
    CallAt(c, R32(0x9222D0u), 0x004F884E);  // 004F8848 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F884E mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8853 add esp, 0x04
    if (c.eax != 0) {  // 004F8858 jz 0x004F885F
        c.ecx = c.eax + 0x4u;  // 004F885A lea ecx, [eax+0x04]
        goto loc_004F8861;  // 004F885D jmp 0x004F8861
    }
    c.ecx = 0u;  // 004F885F xor ecx, ecx
loc_004F8861:
    c.edx = R32(c.ecx);  // 004F8861 mov edx, [ecx]
    c.eax = 0xBBC5A2Bu;  // 004F8863 mov eax, 0xBBC5A2B
    Push(c, c.eax);  // 004F8868 push eax
    Push(c, c.ecx);  // 004F8869 push ecx
    c.eax = c.esp;  // 004F886A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F886C mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F8870 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F8877);  // 004F8872 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F8877 add esp, 0x08
    Push(c, 0x83AE34u);  // 004F887A push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F887F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8888);  // 004F8883 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F8888 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x9E4u);  // 004F888D mov eax, [eax+0x9E4]
    c.ecx = c.esp + 0x14u;  // 004F8893 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F8897 push ecx
    Push(c, c.eax);  // 004F8898 push eax
    W32(c.esp + 0x60u, 0x1Fu);  // 004F8899 mov dword ptr [esp+0x60], 0x1F
    CallAt(c, R32(0x9222BCu), 0x004F88A7);  // 004F88A1 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F88A7 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F88AA lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F88AE mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F88B7);  // 004F88B2 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F88B7 mov eax, [0x00921DBC]
    c.ebp = R32(c.eax + 0x9E4u);  // 004F88BC mov ebp, [eax+0x9E4]
    c.ebp = c.ebp + 1u;  // 004F88C2 inc ebp
    Push(c, 0x8006A8u);  // 004F88C3 push 0x8006A8
    c.ecx = c.esp + 0x18u;  // 004F88C8 lea ecx, [esp+0x18]
    W32(c.eax + 0x9E4u, c.ebp);  // 004F88CC mov [eax+0x9E4], ebp
    CallAt(c, 0x0011EB50, 0x004F88D7);  // 004F88D2 call 0x0011EB50
    Push(c, 0x0u);  // 004F88D7 push 0x00
    Push(c, 0x0u);  // 004F88D9 push 0x00
    Push(c, 0x0u);  // 004F88DB push 0x00
    c.edx = c.esp + 0x20u;  // 004F88DD lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F88E1 push 0xD786B4C
    Push(c, c.edx);  // 004F88E6 push edx
    W32(c.esp + 0x6Cu, 0x20u);  // 004F88E7 mov dword ptr [esp+0x6C], 0x20
    CallAt(c, R32(0x9221C4u), 0x004F88F5);  // 004F88EF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F88F5 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F88F8 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F88FC mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F88FE mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8907);  // 004F8902 call 0x0011D640
    Push(c, 0x83AECCu);  // 004F8907 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F890C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8915);  // 004F8910 call 0x0011EB50
    c.eax = c.esp + 0x44u;  // 004F8915 lea eax, [esp+0x44]
    Push(c, c.edi);  // 004F8919 push edi
    Push(c, c.eax);  // 004F891A push eax
    W32(c.esp + 0x60u, 0x21u);  // 004F891B mov dword ptr [esp+0x60], 0x21
    CallAt(c, R32(0x922B20u), 0x004F8929);  // 004F8923 call [0x00922B20]
    c.edx = R32(c.eax);  // 004F8929 mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F892B mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F8931 mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x34u, c.edx);  // 004F8937 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F893B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F893E mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8941 mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8945 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8949 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F894A mov [esp+0x40], eax
    Push(c, 0x1AD93FCEu);  // 004F894E push 0x1AD93FCE
    c.eax = c.esp + 0x24u;  // 004F8953 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8957 push eax
    Push(c, c.ecx);  // 004F8958 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F895F);  // 004F8959 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F895F add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8962 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8966 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F896F);  // 004F896A call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F896F mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8975 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F897B push eax
    CallAt(c, R32(0x9222D0u), 0x004F8982);  // 004F897C call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8982 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8987 add esp, 0x04
    if (c.eax != 0) {  // 004F898C jz 0x004F8993
        c.ecx = c.eax + 0x4u;  // 004F898E lea ecx, [eax+0x04]
        goto loc_004F8995;  // 004F8991 jmp 0x004F8995
    }
    c.ecx = 0u;  // 004F8993 xor ecx, ecx
loc_004F8995:
    c.edx = R32(c.ecx);  // 004F8995 mov edx, [ecx]
    c.eax = 0x160DDA44u;  // 004F8997 mov eax, 0x160DDA44
    Push(c, c.eax);  // 004F899C push eax
    Push(c, c.ecx);  // 004F899D push ecx
    c.eax = c.esp;  // 004F899E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F89A0 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F89A4 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F89AB);  // 004F89A6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F89AB add esp, 0x08
    Push(c, 0x8006A8u);  // 004F89AE push 0x8006A8
    c.ecx = c.esp + 0x18u;  // 004F89B3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F89BC);  // 004F89B7 call 0x0011EB50
    Push(c, 0x0u);  // 004F89BC push 0x00
    Push(c, 0x0u);  // 004F89BE push 0x00
    Push(c, 0x0u);  // 004F89C0 push 0x00
    c.eax = c.esp + 0x20u;  // 004F89C2 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F89C6 push 0xD786B4C
    Push(c, c.eax);  // 004F89CB push eax
    W32(c.esp + 0x6Cu, 0x22u);  // 004F89CC mov dword ptr [esp+0x6C], 0x22
    CallAt(c, R32(0x9221C4u), 0x004F89DA);  // 004F89D4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F89DA add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F89DD lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F89E1 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F89E3 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F89EC);  // 004F89E7 call 0x0011D640
    Push(c, 0x83AECCu);  // 004F89EC push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F89F1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F89FA);  // 004F89F5 call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 004F89FA lea ecx, [esp+0x44]
    Push(c, c.edi);  // 004F89FE push edi
    Push(c, c.ecx);  // 004F89FF push ecx
    W32(c.esp + 0x60u, 0x23u);  // 004F8A00 mov dword ptr [esp+0x60], 0x23
    CallAt(c, R32(0x922B20u), 0x004F8A0E);  // 004F8A08 call [0x00922B20]
    c.edx = R32(0x921DBCu);  // 004F8A0E mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F8A14 mov ecx, [edx+0x9E4]
    c.edx = R32(c.eax);  // 004F8A1A mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004F8A1C mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8A20 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F8A23 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8A26 mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8A2A lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8A2E push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8A2F mov [esp+0x40], eax
    Push(c, 0x18D93FCEu);  // 004F8A33 push 0x18D93FCE
    c.eax = c.esp + 0x24u;  // 004F8A38 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8A3C push eax
    Push(c, c.ecx);  // 004F8A3D push ecx
    CallAt(c, R32(0x9222B4u), 0x004F8A44);  // 004F8A3E call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F8A44 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8A47 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8A4B mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8A54);  // 004F8A4F call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F8A54 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8A5A mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F8A60 push eax
    CallAt(c, R32(0x9222D0u), 0x004F8A67);  // 004F8A61 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8A67 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8A6C add esp, 0x04
    if (c.eax != 0) {  // 004F8A71 jz 0x004F8A78
        c.ecx = c.eax + 0x4u;  // 004F8A73 lea ecx, [eax+0x04]
        goto loc_004F8A7A;  // 004F8A76 jmp 0x004F8A7A
    }
    c.ecx = 0u;  // 004F8A78 xor ecx, ecx
loc_004F8A7A:
    c.edx = R32(c.ecx);  // 004F8A7A mov edx, [ecx]
    c.eax = 0x160DDA44u;  // 004F8A7C mov eax, 0x160DDA44
    Push(c, c.eax);  // 004F8A81 push eax
    Push(c, c.ecx);  // 004F8A82 push ecx
    c.eax = c.esp;  // 004F8A83 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F8A85 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F8A89 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F8A90);  // 004F8A8B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F8A90 add esp, 0x08
    Push(c, 0x8006A8u);  // 004F8A93 push 0x8006A8
    c.ecx = c.esp + 0x18u;  // 004F8A98 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8AA1);  // 004F8A9C call 0x0011EB50
    Push(c, 0x0u);  // 004F8AA1 push 0x00
    Push(c, 0x0u);  // 004F8AA3 push 0x00
    Push(c, 0x0u);  // 004F8AA5 push 0x00
    c.eax = c.esp + 0x20u;  // 004F8AA7 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F8AAB push 0xD786B4C
    Push(c, c.eax);  // 004F8AB0 push eax
    W32(c.esp + 0x6Cu, 0x24u);  // 004F8AB1 mov dword ptr [esp+0x6C], 0x24
    CallAt(c, R32(0x9221C4u), 0x004F8ABF);  // 004F8AB9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F8ABF add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F8AC2 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F8AC6 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F8AC8 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8AD1);  // 004F8ACC call 0x0011D640
    Push(c, 0x83AECCu);  // 004F8AD1 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8AD6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8ADF);  // 004F8ADA call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 004F8ADF lea ecx, [esp+0x44]
    Push(c, c.edi);  // 004F8AE3 push edi
    Push(c, c.ecx);  // 004F8AE4 push ecx
    W32(c.esp + 0x60u, 0x25u);  // 004F8AE5 mov dword ptr [esp+0x60], 0x25
    CallAt(c, R32(0x922B20u), 0x004F8AF3);  // 004F8AED call [0x00922B20]
    c.edx = R32(0x921DBCu);  // 004F8AF3 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F8AF9 mov ecx, [edx+0x9E4]
    c.edx = R32(c.eax);  // 004F8AFF mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004F8B01 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8B05 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F8B08 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8B0B mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8B0F lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8B13 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8B14 mov [esp+0x40], eax
    Push(c, 0x1ED93FCEu);  // 004F8B18 push 0x1ED93FCE
    c.eax = c.esp + 0x24u;  // 004F8B1D lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8B21 push eax
    Push(c, c.ecx);  // 004F8B22 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F8B29);  // 004F8B23 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F8B29 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8B2C lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8B30 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8B39);  // 004F8B34 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F8B39 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8B3F mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F8B45 push eax
    CallAt(c, R32(0x9222D0u), 0x004F8B4C);  // 004F8B46 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8B4C mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8B51 add esp, 0x04
    if (c.eax != 0) {  // 004F8B56 jz 0x004F8B5D
        c.ecx = c.eax + 0x4u;  // 004F8B58 lea ecx, [eax+0x04]
        goto loc_004F8B5F;  // 004F8B5B jmp 0x004F8B5F
    }
    c.ecx = 0u;  // 004F8B5D xor ecx, ecx
loc_004F8B5F:
    c.edx = R32(c.ecx);  // 004F8B5F mov edx, [ecx]
    c.eax = 0x160DDA44u;  // 004F8B61 mov eax, 0x160DDA44
    Push(c, c.eax);  // 004F8B66 push eax
    Push(c, c.ecx);  // 004F8B67 push ecx
    c.eax = c.esp;  // 004F8B68 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F8B6A mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F8B6E mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F8B75);  // 004F8B70 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F8B75 add esp, 0x08
    Push(c, 0x83AECCu);  // 004F8B78 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8B7D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8B86);  // 004F8B81 call 0x0011EB50
    c.eax = c.esp + 0x44u;  // 004F8B86 lea eax, [esp+0x44]
    Push(c, c.edi);  // 004F8B8A push edi
    Push(c, c.eax);  // 004F8B8B push eax
    W32(c.esp + 0x60u, 0x26u);  // 004F8B8C mov dword ptr [esp+0x60], 0x26
    CallAt(c, R32(0x922B20u), 0x004F8B9A);  // 004F8B94 call [0x00922B20]
    c.edx = R32(c.eax);  // 004F8B9A mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F8B9C mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F8BA2 mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x34u, c.edx);  // 004F8BA8 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8BAC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F8BAF mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8BB2 mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8BB6 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8BBA push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8BBB mov [esp+0x40], eax
    Push(c, 0x1CD93FCEu);  // 004F8BBF push 0x1CD93FCE
    c.eax = c.esp + 0x24u;  // 004F8BC4 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8BC8 push eax
    Push(c, c.ecx);  // 004F8BC9 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F8BD0);  // 004F8BCA call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F8BD0 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8BD3 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8BD7 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8BE0);  // 004F8BDB call 0x0011D640
    Push(c, 0x83AE34u);  // 004F8BE0 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F8BE5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8BEE);  // 004F8BE9 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 004F8BEE mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8BF4 mov eax, [ecx+0x9E4]
    c.edx = c.esp + 0x14u;  // 004F8BFA lea edx, [esp+0x14]
    Push(c, c.edx);  // 004F8BFE push edx
    Push(c, c.eax);  // 004F8BFF push eax
    W32(c.esp + 0x60u, 0x27u);  // 004F8C00 mov dword ptr [esp+0x60], 0x27
    CallAt(c, R32(0x9222BCu), 0x004F8C0E);  // 004F8C08 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F8C0E add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F8C11 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8C15 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8C1E);  // 004F8C19 call 0x0011D640
    Push(c, 0x2u);  // 004F8C1E push 0x02
    CallAt(c, R32(0x9222B8u), 0x004F8C26);  // 004F8C20 call [0x009222B8]
    c.eax = R32(0x921DBCu);  // 004F8C26 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8C2B add esp, 0x04
    Push(c, 0x800688u);  // 004F8C2E push 0x800688
    c.ecx = c.esp + 0x18u;  // 004F8C33 lea ecx, [esp+0x18]
    W32(c.eax + 0x9E4u, c.ebx);  // 004F8C37 mov [eax+0x9E4], ebx
    CallAt(c, 0x0011EB50, 0x004F8C42);  // 004F8C3D call 0x0011EB50
    Push(c, 0x0u);  // 004F8C42 push 0x00
    Push(c, 0x0u);  // 004F8C44 push 0x00
    Push(c, 0x0u);  // 004F8C46 push 0x00
    c.ecx = c.esp + 0x20u;  // 004F8C48 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F8C4C push 0xD786B4C
    Push(c, c.ecx);  // 004F8C51 push ecx
    W32(c.esp + 0x6Cu, 0x28u);  // 004F8C52 mov dword ptr [esp+0x6C], 0x28
    CallAt(c, R32(0x9221C4u), 0x004F8C60);  // 004F8C5A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F8C60 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F8C63 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F8C67 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F8C69 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8C72);  // 004F8C6D call 0x0011D640
    Push(c, 0x83AECCu);  // 004F8C72 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8C77 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8C80);  // 004F8C7B call 0x0011EB50
    W32(c.esp + 0x58u, 0x29u);  // 004F8C80 mov dword ptr [esp+0x58], 0x29
    Push(c, c.edi);  // 004F8C88 push edi
    c.edx = c.esp + 0x48u;  // 004F8C89 lea edx, [esp+0x48]
    Push(c, c.edx);  // 004F8C8D push edx
    CallAt(c, R32(0x922B20u), 0x004F8C94);  // 004F8C8E call [0x00922B20]
    c.edx = R32(c.eax);  // 004F8C94 mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F8C96 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F8C9C mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x34u, c.edx);  // 004F8CA2 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8CA6 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F8CA9 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8CAC mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8CB0 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8CB4 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8CB5 mov [esp+0x40], eax
    Push(c, 0x65E380D9u);  // 004F8CB9 push 0x65E380D9
    c.eax = c.esp + 0x24u;  // 004F8CBE lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8CC2 push eax
    Push(c, c.ecx);  // 004F8CC3 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F8CCA);  // 004F8CC4 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F8CCA add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8CCD lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8CD1 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8CDA);  // 004F8CD5 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F8CDA mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8CE0 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F8CE6 push eax
    CallAt(c, R32(0x9222D0u), 0x004F8CED);  // 004F8CE7 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8CED mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8CF2 add esp, 0x04
    if (c.eax != 0) {  // 004F8CF7 jz 0x004F8CFE
        c.ecx = c.eax + 0x4u;  // 004F8CF9 lea ecx, [eax+0x04]
        goto loc_004F8D00;  // 004F8CFC jmp 0x004F8D00
    }
    c.ecx = 0u;  // 004F8CFE xor ecx, ecx
loc_004F8D00:
    c.edx = R32(c.ecx);  // 004F8D00 mov edx, [ecx]
    c.eax = 0xE5ED8267u;  // 004F8D02 mov eax, 0xE5ED8267
    Push(c, c.eax);  // 004F8D07 push eax
    Push(c, c.ecx);  // 004F8D08 push ecx
    c.eax = c.esp;  // 004F8D09 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F8D0B mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F8D0F mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F8D16);  // 004F8D11 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F8D16 add esp, 0x08
    Push(c, 0x83AE34u);  // 004F8D19 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F8D1E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8D27);  // 004F8D22 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F8D27 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x9E4u);  // 004F8D2C mov eax, [eax+0x9E4]
    c.ecx = c.esp + 0x14u;  // 004F8D32 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F8D36 push ecx
    Push(c, c.eax);  // 004F8D37 push eax
    W32(c.esp + 0x60u, 0x2Au);  // 004F8D38 mov dword ptr [esp+0x60], 0x2A
    CallAt(c, R32(0x9222BCu), 0x004F8D46);  // 004F8D40 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F8D46 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F8D49 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8D4D mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8D56);  // 004F8D51 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 004F8D56 mov edx, [0x00921DBC]
    Push(c, 0x800670u);  // 004F8D5C push 0x800670
    c.ecx = c.esp + 0x18u;  // 004F8D61 lea ecx, [esp+0x18]
    W32(c.edx + 0x9E4u, c.ebx);  // 004F8D65 mov [edx+0x9E4], ebx
    CallAt(c, 0x0011EB50, 0x004F8D70);  // 004F8D6B call 0x0011EB50
    Push(c, 0x0u);  // 004F8D70 push 0x00
    Push(c, 0x0u);  // 004F8D72 push 0x00
    Push(c, 0x0u);  // 004F8D74 push 0x00
    c.eax = c.esp + 0x20u;  // 004F8D76 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F8D7A push 0xD786B4C
    Push(c, c.eax);  // 004F8D7F push eax
    W32(c.esp + 0x6Cu, 0x2Bu);  // 004F8D80 mov dword ptr [esp+0x6C], 0x2B
    CallAt(c, R32(0x9221C4u), 0x004F8D8E);  // 004F8D88 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F8D8E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F8D91 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F8D95 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F8D97 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8DA0);  // 004F8D9B call 0x0011D640
    Push(c, 0x83AECCu);  // 004F8DA0 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8DA5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8DAE);  // 004F8DA9 call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 004F8DAE lea ecx, [esp+0x44]
    Push(c, c.edi);  // 004F8DB2 push edi
    Push(c, c.ecx);  // 004F8DB3 push ecx
    W32(c.esp + 0x60u, 0x2Cu);  // 004F8DB4 mov dword ptr [esp+0x60], 0x2C
    CallAt(c, R32(0x922B20u), 0x004F8DC2);  // 004F8DBC call [0x00922B20]
    c.edx = R32(0x921DBCu);  // 004F8DC2 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F8DC8 mov ecx, [edx+0x9E4]
    c.edx = R32(c.eax);  // 004F8DCE mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004F8DD0 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8DD4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F8DD7 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8DDA mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8DDE lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8DE2 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8DE3 mov [esp+0x40], eax
    Push(c, 0xC76EDC4Eu);  // 004F8DE7 push 0xC76EDC4E
    c.eax = c.esp + 0x24u;  // 004F8DEC lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8DF0 push eax
    Push(c, c.ecx);  // 004F8DF1 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F8DF8);  // 004F8DF2 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F8DF8 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8DFB lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8DFF mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8E08);  // 004F8E03 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F8E08 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8E0E mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F8E14 push eax
    CallAt(c, R32(0x9222D0u), 0x004F8E1B);  // 004F8E15 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8E1B mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8E20 add esp, 0x04
    if (c.eax != 0) {  // 004F8E25 jz 0x004F8E2C
        c.ecx = c.eax + 0x4u;  // 004F8E27 lea ecx, [eax+0x04]
        goto loc_004F8E2E;  // 004F8E2A jmp 0x004F8E2E
    }
    c.ecx = 0u;  // 004F8E2C xor ecx, ecx
loc_004F8E2E:
    c.edx = R32(c.ecx);  // 004F8E2E mov edx, [ecx]
    c.eax = 0x22CB3DF5u;  // 004F8E30 mov eax, 0x22CB3DF5
    Push(c, c.eax);  // 004F8E35 push eax
    Push(c, c.ecx);  // 004F8E36 push ecx
    c.eax = c.esp;  // 004F8E37 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F8E39 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F8E3D mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F8E44);  // 004F8E3F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F8E44 add esp, 0x08
    Push(c, 0x83AE34u);  // 004F8E47 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F8E4C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8E55);  // 004F8E50 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F8E55 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x9E4u);  // 004F8E5A mov eax, [eax+0x9E4]
    c.ecx = c.esp + 0x14u;  // 004F8E60 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F8E64 push ecx
    Push(c, c.eax);  // 004F8E65 push eax
    W32(c.esp + 0x60u, 0x2Du);  // 004F8E66 mov dword ptr [esp+0x60], 0x2D
    CallAt(c, R32(0x9222BCu), 0x004F8E74);  // 004F8E6E call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F8E74 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F8E77 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8E7B mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8E84);  // 004F8E7F call 0x0011D640
    c.edx = R32(0x921DBCu);  // 004F8E84 mov edx, [0x00921DBC]
    Push(c, 0x800658u);  // 004F8E8A push 0x800658
    c.ecx = c.esp + 0x18u;  // 004F8E8F lea ecx, [esp+0x18]
    W32(c.edx + 0x9E4u, c.ebx);  // 004F8E93 mov [edx+0x9E4], ebx
    CallAt(c, 0x0011EB50, 0x004F8E9E);  // 004F8E99 call 0x0011EB50
    Push(c, 0x0u);  // 004F8E9E push 0x00
    Push(c, 0x0u);  // 004F8EA0 push 0x00
    Push(c, 0x0u);  // 004F8EA2 push 0x00
    c.eax = c.esp + 0x20u;  // 004F8EA4 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F8EA8 push 0xD786B4C
    Push(c, c.eax);  // 004F8EAD push eax
    W32(c.esp + 0x6Cu, 0x2Eu);  // 004F8EAE mov dword ptr [esp+0x6C], 0x2E
    CallAt(c, R32(0x9221C4u), 0x004F8EBC);  // 004F8EB6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F8EBC add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F8EBF lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F8EC3 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F8EC5 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8ECE);  // 004F8EC9 call 0x0011D640
    Push(c, 0x83AECCu);  // 004F8ECE push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8ED3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8EDC);  // 004F8ED7 call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 004F8EDC lea ecx, [esp+0x44]
    Push(c, c.edi);  // 004F8EE0 push edi
    Push(c, c.ecx);  // 004F8EE1 push ecx
    W32(c.esp + 0x60u, 0x2Fu);  // 004F8EE2 mov dword ptr [esp+0x60], 0x2F
    CallAt(c, R32(0x922B20u), 0x004F8EF0);  // 004F8EEA call [0x00922B20]
    c.edx = R32(0x921DBCu);  // 004F8EF0 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F8EF6 mov ecx, [edx+0x9E4]
    c.edx = R32(c.eax);  // 004F8EFC mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004F8EFE mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8F02 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F8F05 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8F08 mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8F0C lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8F10 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8F11 mov [esp+0x40], eax
    Push(c, 0xF2A22FB7u);  // 004F8F15 push 0xF2A22FB7
    c.eax = c.esp + 0x24u;  // 004F8F1A lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8F1E push eax
    Push(c, c.ecx);  // 004F8F1F push ecx
    CallAt(c, R32(0x9222B4u), 0x004F8F26);  // 004F8F20 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F8F26 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8F29 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8F2D mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8F36);  // 004F8F31 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F8F36 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8F3C mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F8F42 push eax
    CallAt(c, R32(0x9222D0u), 0x004F8F49);  // 004F8F43 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8F49 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8F4E add esp, 0x04
    if (c.eax != 0) {  // 004F8F53 jz 0x004F8F5A
        c.eax = c.eax + 0x4u;  // 004F8F55 add eax, 0x04
        goto loc_004F8F5C;  // 004F8F58 jmp 0x004F8F5C
    }
    c.eax = 0u;  // 004F8F5A xor eax, eax
loc_004F8F5C:
    c.ebx = R32(c.eax);  // 004F8F5C mov ebx, [eax]
    Push(c, 0x10u);  // 004F8F5E push 0x10
    CallAt(c, R32(0x922928u), 0x004F8F66);  // 004F8F60 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004F8F66 add esp, 0x04
    if (c.eax != 0) {  // 004F8F6B jz 0x004F8F82
        W32(c.eax, 0x7F4A28u);  // 004F8F6D mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4F29E0u);  // 004F8F73 mov dword ptr [eax+0x04], 0x4F29E0
        W32(c.eax + 0x8u, c.ebx);  // 004F8F7A mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edi);  // 004F8F7D mov [eax+0x0C], edi
        goto loc_004F8F84;  // 004F8F80 jmp 0x004F8F84
    }
    c.eax = 0u;  // 004F8F82 xor eax, eax
loc_004F8F84:
    Push(c, 0x0u);  // 004F8F84 push 0x00
    Push(c, c.eax);  // 004F8F86 push eax
    Push(c, c.ebx);  // 004F8F87 push ebx
    Push(c, 0x0u);  // 004F8F88 push 0x00
    Push(c, 0x0u);  // 004F8F8A push 0x00
    Push(c, 0x0u);  // 004F8F8C push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F8F94);  // 004F8F8E call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 004F8F94 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 004F8F99 add esp, 0x18
    if (c.eax != 0) {  // 004F8F9E jz 0x004F8FA5
        c.ecx = c.eax + 0x4u;  // 004F8FA0 lea ecx, [eax+0x04]
        goto loc_004F8FA7;  // 004F8FA3 jmp 0x004F8FA7
    }
    c.ecx = 0u;  // 004F8FA5 xor ecx, ecx
loc_004F8FA7:
    c.edx = R32(c.ecx);  // 004F8FA7 mov edx, [ecx]
    c.eax = 0x605D2365u;  // 004F8FA9 mov eax, 0x605D2365
    Push(c, c.eax);  // 004F8FAE push eax
    Push(c, c.ecx);  // 004F8FAF push ecx
    c.eax = c.esp;  // 004F8FB0 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F8FB2 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F8FB6 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F8FBD);  // 004F8FB8 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F8FBD mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F8FC2 add esp, 0x08
    if (c.eax != 0) {  // 004F8FC7 jz 0x004F8FCE
        c.eax = c.eax + 0x4u;  // 004F8FC9 add eax, 0x04
        goto loc_004F8FD0;  // 004F8FCC jmp 0x004F8FD0
    }
    c.eax = 0u;  // 004F8FCE xor eax, eax
loc_004F8FD0:
    c.eax = R32(c.eax);  // 004F8FD0 mov eax, [eax]
    Push(c, 0xD08EA204u);  // 004F8FD2 push 0xD08EA204
    Push(c, c.eax);  // 004F8FD7 push eax
    CallAt(c, R32(0x9221A4u), 0x004F8FDE);  // 004F8FD8 call [0x009221A4]
    Push(c, 0x0u);  // 004F8FDE push 0x00
    CallAt(c, 0x0011E4F0, 0x004F8FE5);  // 004F8FE0 call 0x0011E4F0
    Push(c, 0x0u);  // 004F8FE5 push 0x00
    CallAt(c, 0x0011E4F0, 0x004F8FEC);  // 004F8FE7 call 0x0011E4F0
    Push(c, 0x0u);  // 004F8FEC push 0x00
    CallAt(c, 0x0011E4F0, 0x004F8FF3);  // 004F8FEE call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004F8FF3 add esp, 0x14
    Push(c, 0x800638u);  // 004F8FF6 push 0x800638
    c.ecx = c.esp + 0x18u;  // 004F8FFB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F9004);  // 004F8FFF call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F9004 mov eax, [0x00921DBC]
    ua = c.eax;
    W32(c.esp + 0x58u, 0x30u);  // 004F900B mov dword ptr [esp+0x58], 0x30
    if (ua != 0) {  // 004F9013 jz 0x004F901A
        c.ebx = c.eax + 0x4u;  // 004F9015 lea ebx, [eax+0x04]
        goto loc_004F901C;  // 004F9018 jmp 0x004F901C
    }
    c.ebx = 0u;  // 004F901A xor ebx, ebx
loc_004F901C:
    Push(c, 0x0u);  // 004F901C push 0x00
    Push(c, 0x0u);  // 004F901E push 0x00
    Push(c, 0x0u);  // 004F9020 push 0x00
    c.eax = c.esp + 0x20u;  // 004F9022 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F9026 push 0xD786B4C
    Push(c, c.eax);  // 004F902B push eax
    CallAt(c, R32(0x9221C4u), 0x004F9032);  // 004F902C call [0x009221C4]
    c.ebx = R32(c.ebx);  // 004F9032 mov ebx, [ebx]
    Push(c, 0x10u);  // 004F9034 push 0x10
    c.ebp = c.eax;  // 004F9036 mov ebp, eax
    CallAt(c, R32(0x922928u), 0x004F903E);  // 004F9038 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 004F903E add esp, 0x18
    if (c.eax != 0) {  // 004F9043 jz 0x004F905A
        W32(c.eax, 0x7F4A28u);  // 004F9045 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4F29E0u);  // 004F904B mov dword ptr [eax+0x04], 0x4F29E0
        W32(c.eax + 0x8u, c.ebx);  // 004F9052 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebp);  // 004F9055 mov [eax+0x0C], ebp
        goto loc_004F905C;  // 004F9058 jmp 0x004F905C
    }
    c.eax = 0u;  // 004F905A xor eax, eax
loc_004F905C:
    Push(c, 0x0u);  // 004F905C push 0x00
    Push(c, c.eax);  // 004F905E push eax
    Push(c, c.ebx);  // 004F905F push ebx
    Push(c, 0x0u);  // 004F9060 push 0x00
    Push(c, 0x0u);  // 004F9062 push 0x00
    Push(c, 0x0u);  // 004F9064 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F906C);  // 004F9066 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004F906C add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F906F lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F9073 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F907C);  // 004F9077 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F907C mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F9083 jz 0x004F908A
        c.ecx = c.eax + 0x4u;  // 004F9085 lea ecx, [eax+0x04]
        goto loc_004F908C;  // 004F9088 jmp 0x004F908C
    }
    c.ecx = 0u;  // 004F908A xor ecx, ecx
loc_004F908C:
    c.eax = 0x2E381F14u;  // 004F908C mov eax, 0x2E381F14
    Push(c, c.eax);  // 004F9091 push eax
    Push(c, c.ecx);  // 004F9092 push ecx
    c.ecx = R32(c.ecx);  // 004F9093 mov ecx, [ecx]
    c.eax = c.esp;  // 004F9095 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F9097 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 004F909B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F90A2);  // 004F909D call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F90A2 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F90A7 add esp, 0x08
    if (c.eax != 0) {  // 004F90AC jz 0x004F90B3
        c.eax = c.eax + 0x4u;  // 004F90AE add eax, 0x04
        goto loc_004F90B5;  // 004F90B1 jmp 0x004F90B5
    }
    c.eax = 0u;  // 004F90B3 xor eax, eax
loc_004F90B5:
    c.eax = R32(c.eax);  // 004F90B5 mov eax, [eax]
    Push(c, 0xD08EA204u);  // 004F90B7 push 0xD08EA204
    Push(c, c.eax);  // 004F90BC push eax
    CallAt(c, R32(0x9221A4u), 0x004F90C3);  // 004F90BD call [0x009221A4]
    Push(c, 0x0u);  // 004F90C3 push 0x00
    CallAt(c, 0x0011E4F0, 0x004F90CA);  // 004F90C5 call 0x0011E4F0
    Push(c, 0x0u);  // 004F90CA push 0x00
    CallAt(c, 0x0011E4F0, 0x004F90D1);  // 004F90CC call 0x0011E4F0
    Push(c, 0x0u);  // 004F90D1 push 0x00
    CallAt(c, 0x0011E4F0, 0x004F90D8);  // 004F90D3 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 004F90D8 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9D0u);  // 004F90DE mov ecx, [edx+0x9D0]
    c.eax = 0u;  // 004F90E4 xor eax, eax
    c.esp = c.esp + 0x14u;  // 004F90E6 add esp, 0x14
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 004F90EB setnle al
    if (c.eax == 0) goto loc_004F9267;  // 004F90F0 jz 0x004F9267
loc_004F90F6:
    c.eax = 0x3u;  // 004F90F6 mov eax, 0x03
    c.eax = c.eax - c.ecx;  // 004F90FB sub eax, ecx
    Push(c, c.eax);  // 004F90FD push eax
    c.eax = c.esp + 0x24u;  // 004F90FE lea eax, [esp+0x24]
    Push(c, 0x800630u);  // 004F9102 push 0x800630
    Push(c, c.eax);  // 004F9107 push eax
    CallAt(c, 0x0011A7D0, 0x004F910D);  // 004F9108 call 0x0011A7D0
    Push(c, 0x0u);  // 004F910D push 0x00
    Push(c, 0x0u);  // 004F910F push 0x00
    Push(c, 0x0u);  // 004F9111 push 0x00
    Push(c, 0xD786B4Cu);  // 004F9113 push 0xD786B4C
    Push(c, c.eax);  // 004F9118 push eax
    W32(c.esp + 0x78u, 0x31u);  // 004F9119 mov dword ptr [esp+0x78], 0x31
    CallAt(c, R32(0x9221C4u), 0x004F9127);  // 004F9121 call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 004F9127 add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 004F912A lea ecx, [esp+0x20]
    c.edi = c.eax;  // 004F912E mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F9130 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F9139);  // 004F9134 call 0x0011D640
    Push(c, 0x83AECCu);  // 004F9139 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F913E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F9147);  // 004F9142 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 004F9147 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9D0u);  // 004F914D mov edx, [ecx+0x9D0]
    Push(c, c.edx);  // 004F9153 push edx
    c.eax = c.esp + 0x14u;  // 004F9154 lea eax, [esp+0x14]
    Push(c, 0x800608u);  // 004F9158 push 0x800608
    Push(c, c.eax);  // 004F915D push eax
    W32(c.esp + 0x64u, 0x32u);  // 004F915E mov dword ptr [esp+0x64], 0x32
    CallAt(c, 0x0011A7D0, 0x004F916B);  // 004F9166 call 0x0011A7D0
    Push(c, 0x8006CCu);  // 004F916B push 0x8006CC
    Push(c, c.eax);  // 004F9170 push eax
    c.ecx = c.esp + 0x30u;  // 004F9171 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004F9175 push ecx
    W8(c.esp + 0x70u, uint8_t(0x33u));  // 004F9176 mov byte ptr [esp+0x70], 0x33
    CallAt(c, 0x0011EEC0, 0x004F9180);  // 004F917B call 0x0011EEC0
    c.ebp = c.eax;  // 004F9180 mov ebp, eax
    c.edx = c.esp + 0x5Cu;  // 004F9182 lea edx, [esp+0x5C]
    Push(c, c.edi);  // 004F9186 push edi
    Push(c, c.edx);  // 004F9187 push edx
    W8(c.esp + 0x78u, uint8_t(0x34u));  // 004F9188 mov byte ptr [esp+0x78], 0x34
    CallAt(c, R32(0x922B20u), 0x004F9193);  // 004F918D call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 004F9193 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 004F9196 mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 004F9199 mov ebx, [eax]
    c.eax = c.esp + 0x48u;  // 004F919B lea eax, [esp+0x48]
    Push(c, c.ebp);  // 004F919F push ebp
    Push(c, c.eax);  // 004F91A0 push eax
    W32(c.esp + 0x58u, c.ecx);  // 004F91A1 mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 004F91A5 mov [esp+0x5C], edx
    CallAt(c, 0x0011D8B0, 0x004F91AE);  // 004F91A9 call 0x0011D8B0
    c.edx = R32(c.esp + 0x58u);  // 004F91AE mov edx, [esp+0x58]
    c.eax = R32(c.eax);  // 004F91B2 mov eax, [eax]
    c.ecx = R32(0x921DBCu);  // 004F91B4 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F91BA mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x64u, c.edx);  // 004F91C0 mov [esp+0x64], edx
    c.edx = R32(c.esp + 0x5Cu);  // 004F91C4 mov edx, [esp+0x5C]
    W32(c.esp + 0x68u, c.edx);  // 004F91C8 mov [esp+0x68], edx
    c.edx = c.esp + 0x60u;  // 004F91CC lea edx, [esp+0x60]
    Push(c, c.edx);  // 004F91D0 push edx
    Push(c, c.eax);  // 004F91D1 push eax
    c.eax = c.esp + 0x44u;  // 004F91D2 lea eax, [esp+0x44]
    Push(c, c.eax);  // 004F91D6 push eax
    Push(c, c.ecx);  // 004F91D7 push ecx
    W32(c.esp + 0x70u, c.ebx);  // 004F91D8 mov [esp+0x70], ebx
    CallAt(c, R32(0x9222B4u), 0x004F91E2);  // 004F91DC call [0x009222B4]
    c.esp = c.esp + 0x38u;  // 004F91E2 add esp, 0x38
    c.ecx = c.esp + 0x1Cu;  // 004F91E5 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0x33u));  // 004F91E9 mov byte ptr [esp+0x58], 0x33
    CallAt(c, 0x0011D640, 0x004F91F3);  // 004F91EE call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004F91F3 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t(0x32u));  // 004F91F7 mov byte ptr [esp+0x58], 0x32
    CallAt(c, 0x0011D640, 0x004F9201);  // 004F91FC call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004F9201 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F9205 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F920E);  // 004F9209 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F920E mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F9214 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F921A push eax
    CallAt(c, R32(0x9222D0u), 0x004F9221);  // 004F921B call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F9221 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F9226 add esp, 0x04
    if (c.eax != 0) {  // 004F922B jz 0x004F9232
        c.ecx = c.eax + 0x4u;  // 004F922D lea ecx, [eax+0x04]
        goto loc_004F9234;  // 004F9230 jmp 0x004F9234
    }
    c.ecx = 0u;  // 004F9232 xor ecx, ecx
loc_004F9234:
    c.edx = R32(c.ecx);  // 004F9234 mov edx, [ecx]
    c.eax = 0x629D3737u;  // 004F9236 mov eax, 0x629D3737
    Push(c, c.eax);  // 004F923B push eax
    Push(c, c.ecx);  // 004F923C push ecx
    c.eax = c.esp;  // 004F923D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004F923F mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 004F9243 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F924A);  // 004F9245 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F924A mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9D0u);  // 004F924F mov ecx, [eax+0x9D0]
    c.eax = 0u;  // 004F9255 xor eax, eax
    c.esp = c.esp + 0x8u;  // 004F9257 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 004F925C setnle al
    if (c.eax != 0) goto loc_004F90F6;  // 004F9261 jnz 0x004F90F6
loc_004F9267:
    Push(c, 0x83AECCu);  // 004F9267 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F926C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F9275);  // 004F9270 call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 004F9275 lea ecx, [esp+0x44]
    Push(c, c.edi);  // 004F9279 push edi
    Push(c, c.ecx);  // 004F927A push ecx
    W32(c.esp + 0x60u, 0x35u);  // 004F927B mov dword ptr [esp+0x60], 0x35
    CallAt(c, R32(0x922B20u), 0x004F9289);  // 004F9283 call [0x00922B20]
    c.edx = R32(0x921DBCu);  // 004F9289 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F928F mov ecx, [edx+0x9E4]
    c.edx = R32(c.eax);  // 004F9295 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 004F9297 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 004F929B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F929E mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 004F92A1 mov [esp+0x44], edx
    c.edx = c.esp + 0x40u;  // 004F92A5 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004F92A9 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 004F92AA mov [esp+0x4C], eax
    Push(c, 0xF4A22FB7u);  // 004F92AE push 0xF4A22FB7
    c.eax = c.esp + 0x24u;  // 004F92B3 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F92B7 push eax
    Push(c, c.ecx);  // 004F92B8 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F92BF);  // 004F92B9 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F92BF add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F92C2 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F92C6 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F92CF);  // 004F92CA call 0x0011D640
    Push(c, 0x83AE34u);  // 004F92CF push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F92D4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F92DD);  // 004F92D8 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 004F92DD mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F92E3 mov eax, [ecx+0x9E4]
    c.edx = c.esp + 0x14u;  // 004F92E9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004F92ED push edx
    Push(c, c.eax);  // 004F92EE push eax
    W32(c.esp + 0x60u, 0x36u);  // 004F92EF mov dword ptr [esp+0x60], 0x36
    CallAt(c, R32(0x9222BCu), 0x004F92FD);  // 004F92F7 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F92FD add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F9300 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F9304 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F930D);  // 004F9308 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F930D mov eax, [0x00921DBC]
    c.ebx = 0x1u;  // 004F9312 mov ebx, 0x01
    Push(c, 0x8005F4u);  // 004F9317 push 0x8005F4
    c.ecx = c.esp + 0x18u;  // 004F931C lea ecx, [esp+0x18]
    W32(c.eax + 0x9E4u, c.ebx);  // 004F9320 mov [eax+0x9E4], ebx
    CallAt(c, 0x0011EB50, 0x004F932B);  // 004F9326 call 0x0011EB50
    Push(c, 0x0u);  // 004F932B push 0x00
    Push(c, 0x0u);  // 004F932D push 0x00
    Push(c, 0x0u);  // 004F932F push 0x00
    c.ecx = c.esp + 0x20u;  // 004F9331 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F9335 push 0xD786B4C
    Push(c, c.ecx);  // 004F933A push ecx
    W32(c.esp + 0x6Cu, 0x37u);  // 004F933B mov dword ptr [esp+0x6C], 0x37
    CallAt(c, R32(0x9221C4u), 0x004F9349);  // 004F9343 call [0x009221C4]
    Push(c, c.eax);  // 004F9349 push eax
    CallAt(c, R32(0x922564u), 0x004F9350);  // 004F934A call [0x00922564]
    c.esp = c.esp + 0x18u;  // 004F9350 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F9353 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F9357 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F9360);  // 004F935B call 0x0011D640
    Push(c, 0x8005ECu);  // 004F9360 push 0x8005EC
    c.ecx = c.esp + 0x18u;  // 004F9365 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F936E);  // 004F9369 call 0x0011EB50
    Push(c, 0x0u);  // 004F936E push 0x00
    Push(c, 0x0u);  // 004F9370 push 0x00
    Push(c, 0x0u);  // 004F9372 push 0x00
    c.edx = c.esp + 0x20u;  // 004F9374 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F9378 push 0xD786B4C
    Push(c, c.edx);  // 004F937D push edx
    W32(c.esp + 0x6Cu, 0x38u);  // 004F937E mov dword ptr [esp+0x6C], 0x38
    CallAt(c, R32(0x9221C4u), 0x004F938C);  // 004F9386 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F938C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F938F lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F9393 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F9395 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F939E);  // 004F9399 call 0x0011D640
    Push(c, 0x83AECCu);  // 004F939E push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F93A3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F93AC);  // 004F93A7 call 0x0011EB50
    c.eax = c.esp + 0x44u;  // 004F93AC lea eax, [esp+0x44]
    Push(c, c.edi);  // 004F93B0 push edi
    Push(c, c.eax);  // 004F93B1 push eax
    W32(c.esp + 0x60u, 0x39u);  // 004F93B2 mov dword ptr [esp+0x60], 0x39
    CallAt(c, R32(0x922B20u), 0x004F93C0);  // 004F93BA call [0x00922B20]
    c.edx = R32(c.eax);  // 004F93C0 mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F93C2 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F93C8 mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x40u, c.edx);  // 004F93CE mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 004F93D2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F93D5 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 004F93D8 mov [esp+0x44], edx
    c.edx = c.esp + 0x40u;  // 004F93DC lea edx, [esp+0x40]
    Push(c, c.edx);  // 004F93E0 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 004F93E1 mov [esp+0x4C], eax
    Push(c, 0xEE73D736u);  // 004F93E5 push 0xEE73D736
    c.eax = c.esp + 0x24u;  // 004F93EA lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F93EE push eax
    Push(c, c.ecx);  // 004F93EF push ecx
    CallAt(c, R32(0x9222B4u), 0x004F93F6);  // 004F93F0 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F93F6 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F93F9 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F93FD mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F9406);  // 004F9401 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F9406 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F940C mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F9412 push eax
    CallAt(c, R32(0x9222D0u), 0x004F9419);  // 004F9413 call [0x009222D0]
    c.edx = R32(0x921DBCu);  // 004F9419 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9CCu);  // 004F941F mov eax, [edx+0x9CC]
    c.esp = c.esp + 0x4u;  // 004F9425 add esp, 0x04
    if (c.eax == 0) goto loc_004F944C;  // 004F942A jz 0x004F944C
    c.esp = c.esp;  // 004F942C lea esp, [esp]
loc_004F9430:
    Push(c, 0x3F000000u);  // 004F9430 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004F943A);  // 004F9435 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004F943A mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9CCu);  // 004F943F mov ecx, [eax+0x9CC]
    c.esp = c.esp + 0x4u;  // 004F9445 add esp, 0x04
    if (c.ecx != 0) goto loc_004F9430;  // 004F944A jnz 0x004F9430
loc_004F944C:
    Push(c, 0x83AE34u);  // 004F944C push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F9451 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F945A);  // 004F9455 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 004F945A mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F9460 mov eax, [ecx+0x9E4]
    c.edx = c.esp + 0x14u;  // 004F9466 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004F946A push edx
    Push(c, c.eax);  // 004F946B push eax
    W32(c.esp + 0x60u, 0x3Au);  // 004F946C mov dword ptr [esp+0x60], 0x3A
    CallAt(c, R32(0x9222BCu), 0x004F947A);  // 004F9474 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F947A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F947D lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F9481 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F948A);  // 004F9485 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F948A mov eax, [0x00921DBC]
    Push(c, 0x8005D4u);  // 004F948F push 0x8005D4
    c.ecx = c.esp + 0x18u;  // 004F9494 lea ecx, [esp+0x18]
    W32(c.eax + 0x9E4u, c.ebx);  // 004F9498 mov [eax+0x9E4], ebx
    CallAt(c, 0x0011EB50, 0x004F94A3);  // 004F949E call 0x0011EB50
    Push(c, 0x0u);  // 004F94A3 push 0x00
    Push(c, 0x0u);  // 004F94A5 push 0x00
    Push(c, 0x0u);  // 004F94A7 push 0x00
    c.ecx = c.esp + 0x20u;  // 004F94A9 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F94AD push 0xD786B4C
    Push(c, c.ecx);  // 004F94B2 push ecx
    W32(c.esp + 0x6Cu, 0x3Bu);  // 004F94B3 mov dword ptr [esp+0x6C], 0x3B
    CallAt(c, R32(0x9221C4u), 0x004F94C1);  // 004F94BB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F94C1 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F94C4 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F94C8 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F94CA mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F94D3);  // 004F94CE call 0x0011D640
    Push(c, 0x83AECCu);  // 004F94D3 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F94D8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F94E1);  // 004F94DC call 0x0011EB50
    c.edx = c.esp + 0x44u;  // 004F94E1 lea edx, [esp+0x44]
    Push(c, c.edi);  // 004F94E5 push edi
    Push(c, c.edx);  // 004F94E6 push edx
    W32(c.esp + 0x60u, 0x3Cu);  // 004F94E7 mov dword ptr [esp+0x60], 0x3C
    CallAt(c, R32(0x922B20u), 0x004F94F5);  // 004F94EF call [0x00922B20]
    c.edx = R32(c.eax);  // 004F94F5 mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F94F7 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F94FD mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x40u, c.edx);  // 004F9503 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 004F9507 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F950A mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 004F950D mov [esp+0x44], edx
    c.edx = c.esp + 0x40u;  // 004F9511 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004F9515 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 004F9516 mov [esp+0x4C], eax
    Push(c, 0xF73248FEu);  // 004F951A push 0xF73248FE
    c.eax = c.esp + 0x24u;  // 004F951F lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F9523 push eax
    Push(c, c.ecx);  // 004F9524 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F952B);  // 004F9525 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F952B add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F952E lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F9532 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F953B);  // 004F9536 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F953B mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F9541 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F9547 push eax
    CallAt(c, R32(0x9222D0u), 0x004F954E);  // 004F9548 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F954E mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F9553 add esp, 0x04
    if (c.eax != 0) {  // 004F9558 jz 0x004F955F
        c.ecx = c.eax + 0x4u;  // 004F955A lea ecx, [eax+0x04]
        goto loc_004F9561;  // 004F955D jmp 0x004F9561
    }
    c.ecx = 0u;  // 004F955F xor ecx, ecx
loc_004F9561:
    c.edx = R32(c.ecx);  // 004F9561 mov edx, [ecx]
    c.eax = 0x22CB3DF5u;  // 004F9563 mov eax, 0x22CB3DF5
    Push(c, c.eax);  // 004F9568 push eax
    Push(c, c.ecx);  // 004F9569 push ecx
    c.eax = c.esp;  // 004F956A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F956C mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F9570 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F9577);  // 004F9572 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F9577 add esp, 0x08
    Push(c, 0x83AE34u);  // 004F957A push 0x83AE34
    c.ecx = c.esp + 0x1Cu;  // 004F957F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004F9588);  // 004F9583 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F9588 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x9E4u);  // 004F958D mov eax, [eax+0x9E4]
    c.ecx = c.esp + 0x18u;  // 004F9593 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004F9597 push ecx
    Push(c, c.eax);  // 004F9598 push eax
    W32(c.esp + 0x60u, 0x3Du);  // 004F9599 mov dword ptr [esp+0x60], 0x3D
    CallAt(c, R32(0x9222BCu), 0x004F95A7);  // 004F95A1 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F95A7 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004F95AA lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.esi);  // 004F95AE mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F95B7);  // 004F95B2 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 004F95B7 mov edx, [0x00921DBC]
    c.ecx = R32(c.esp + 0x50u);  // 004F95BD mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 004F95C1 pop edi
    c.esi = Pop(c);  // 004F95C2 pop esi
    W32(c.edx + 0x9E4u, c.ebx);  // 004F95C3 mov [edx+0x9E4], ebx
    c.ebp = Pop(c);  // 004F95C9 pop ebp
    W32(c.fs_base, c.ecx);  // 004F95CA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004F95D1 pop ebx
    c.esp = c.esp + 0x4Cu;  // 004F95D2 add esp, 0x4C
    return Ret(c);  // 004F95D5 ret
}

// BroLvl_kasserine_pass_Event8HawkinsJeep_WaitNotify_51E910 (0051E910): the texts hawkins1, finished spawning, targetname, e8_hawkins_jeep_start, willyjeep_nogun, jeep1, v_willysjeep_ng_desert, KPA_Jeep_HawkNKelly, tag_driver, tag_passenger, tag_passenger2, animroot, kelly, obryant, denley, event7, sound_reference_left_event8, sound_reference_right_event8, KPA_E07_L, KPA_E07_R, pvt_kelly_exit_goal, pvt_obryant_exit_goal, event_8_gooo; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScrField_hasweapon, BroScr_PutGunInHand, BroLvl_kasserine_pass_SetCharacterModelsLod0, Scr_Wait, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_kasspass_CheckWeaponFlash, Scr_StartThread_ent_str_f_f_KASSPASS_52C9B0, ScriptString_Copy, BroLvl_kasserine_pass_Scr_CallThread_ent_ent_str_pathnode_KASSPASS_WaitFrames_52CFD0, BroScr_GetNodeRadius, Scr_WaitFrames, BroLvl_kasserine_pass_SetCharacterModels_Wait_4EE860, BroLvl_kasserine_pass_SaveEvent2StuartsPos, BroScr_GetFriendlyChainNode; the script interface's 0x9221C4, 0x922520, 0x92255C, 0x9221D0, 0x922AF8, 0x922AF0, 0x9222FC, 0x9221E4, 0x922928, 0x92216C, 0x92287C, 0x922880, 0x922C44, 0x922A30, 0x922570, 0x9228B0, 0x9221CC, 0x922DF4, 0x922688, 0x9221EC, 0x922A34, 0x922168, 0x92218C, 0x9221A4, 0x92268C, 0x922618; an SEH frame
void BroLvl_kasserine_pass_Event8HawkinsJeep_WaitNotify_51E910(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0051E910 push 0xFFFFFFFF
    Push(c, 0x34881Eu);  // 0051E912 push 0x34881E
    c.eax = R32(c.fs_base);  // 0051E917 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051E91D push eax
    W32(c.fs_base, c.esp);  // 0051E91E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 0051E925 sub esp, 0x60
    Push(c, c.ebx);  // 0051E928 push ebx
    Push(c, c.ebp);  // 0051E929 push ebp
    Push(c, c.esi);  // 0051E92A push esi
    Push(c, c.edi);  // 0051E92B push edi
    c.esi = c.esi | 0xFFFFFFFFu;  // 0051E92C or esi, 0xFFFFFFFF
    Push(c, 0x801CC4u);  // 0051E92F push 0x801CC4
    c.ecx = c.esp + 0x20u;  // 0051E934 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.esi);  // 0051E938 mov [esp+0x18], esi
    CallAt(c, 0x0011EB50, 0x0051E941);  // 0051E93C call 0x0011EB50
    c.ebx = 0u;  // 0051E941 xor ebx, ebx
    Push(c, c.ebx);  // 0051E943 push ebx
    Push(c, c.ebx);  // 0051E944 push ebx
    Push(c, c.ebx);  // 0051E945 push ebx
    c.eax = c.esp + 0x28u;  // 0051E946 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0051E94A push 0xD786B4C
    Push(c, c.eax);  // 0051E94F push eax
    W32(c.esp + 0x8Cu, c.ebx);  // 0051E950 mov [esp+0x8C], ebx
    CallAt(c, R32(0x9221C4u), 0x0051E95D);  // 0051E957 call [0x009221C4]
    Push(c, c.ebx);  // 0051E95D push ebx
    Push(c, c.eax);  // 0051E95E push eax
    CallAt(c, R32(0x922520u), 0x0051E965);  // 0051E95F call [0x00922520]
    c.ecx = R32(0x921DBCu);  // 0051E965 mov ecx, [0x00921DBC]
    W32(c.ecx + 0x880u, c.eax);  // 0051E96B mov [ecx+0x880], eax
    c.esp = c.esp + 0x1Cu;  // 0051E971 add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 0051E974 lea ecx, [esp+0x1C]
    W32(c.esp + 0x78u, c.esi);  // 0051E978 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051E981);  // 0051E97C call 0x0011D640
    c.edx = R32(0x921DBCu);  // 0051E981 mov edx, [0x00921DBC]
    Push(c, 0x7F6000u);  // 0051E987 push 0x7F6000
    Push(c, c.ecx);  // 0051E98C push ecx
    c.ecx = R32(c.edx + 0x880u);  // 0051E98D mov ecx, [edx+0x880]
    c.eax = c.esp;  // 0051E993 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0051E995 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 0051E999 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0051E9A0);  // 0051E99B call 0x0011E750
    c.edx = R32(0x921DBCu);  // 0051E9A0 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E8u);  // 0051E9A6 mov ecx, [edx+0x9E8]
    c.esp = c.esp + 0x4u;  // 0051E9AC add esp, 0x04
    c.eax = c.esp;  // 0051E9AF mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0051E9B1 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0051E9B5 mov [eax], ecx
    CallAt(c, 0x001951F0, 0x0051E9BC);  // 0051E9B7 call 0x001951F0
    W32(c.eax, c.ebx);  // 0051E9BC mov [eax], ebx
    c.edx = R32(0x921DBCu);  // 0051E9BE mov edx, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 0051E9C4 add esp, 0x04
    c.eax = 0x36B1A5u;  // 0051E9C7 mov eax, 0x36B1A5
    Push(c, c.eax);  // 0051E9CC push eax
    Push(c, c.ecx);  // 0051E9CD push ecx
    c.ecx = R32(c.edx + 0x880u);  // 0051E9CE mov ecx, [edx+0x880]
    c.eax = c.esp;  // 0051E9D4 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0051E9D6 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 0051E9DA mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x0051E9E1);  // 0051E9DC call 0x001AD3F0
    c.edx = R32(0x921DBCu);  // 0051E9E1 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x880u);  // 0051E9E7 mov eax, [edx+0x880]
    Push(c, c.ebx);  // 0051E9ED push ebx
    Push(c, c.eax);  // 0051E9EE push eax
    CallAt(c, R32(0x92255Cu), 0x0051E9F5);  // 0051E9EF call [0x0092255C]
    c.esp = c.esp + 0x10u;  // 0051E9F5 add esp, 0x10
    CallAt(c, 0x004EE5A0, 0x0051E9FD);  // 0051E9F8 call 0x004EE5A0
    Push(c, 0x82DDA8u);  // 0051E9FD push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0051EA02 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0051EA0B);  // 0051EA06 call 0x0011EB50
    Push(c, 0x801DACu);  // 0051EA0B push 0x801DAC
    c.ecx = c.esp + 0x20u;  // 0051EA10 lea ecx, [esp+0x20]
    W32(c.esp + 0x7Cu, 0x1u);  // 0051EA14 mov dword ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011EB50, 0x0051EA21);  // 0051EA1C call 0x0011EB50
    Push(c, c.ebx);  // 0051EA21 push ebx
    Push(c, c.ebx);  // 0051EA22 push ebx
    c.eax = c.esp + 0x28u;  // 0051EA23 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0051EA27 push eax
    c.ecx = c.esp + 0x28u;  // 0051EA28 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0051EA2C push ecx
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 0051EA2D mov byte ptr [esp+0x88], 0x02
    CallAt(c, R32(0x9221D0u), 0x0051EA3B);  // 0051EA35 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0051EA3B add esp, 0x10
    W32(c.esp + 0x14u, c.eax);  // 0051EA3E mov [esp+0x14], eax
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0051EA42 mov byte ptr [esp+0x78], 0x01
    c.ecx = c.esp + 0x1Cu;  // 0051EA47 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x0051EA50);  // 0051EA4B call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0051EA50 lea ecx, [esp+0x20]
    W32(c.esp + 0x78u, c.esi);  // 0051EA54 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051EA5D);  // 0051EA58 call 0x0011D640
    Push(c, 0x800910u);  // 0051EA5D push 0x800910
    c.ecx = c.esp + 0x28u;  // 0051EA62 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051EA6B);  // 0051EA66 call 0x0011EB50
    Push(c, 0x800908u);  // 0051EA6B push 0x800908
    c.ecx = c.esp + 0x20u;  // 0051EA70 lea ecx, [esp+0x20]
    W32(c.esp + 0x7Cu, 0x3u);  // 0051EA74 mov dword ptr [esp+0x7C], 0x03
    CallAt(c, 0x0011EB50, 0x0051EA81);  // 0051EA7C call 0x0011EB50
    Push(c, 0x8008F0u);  // 0051EA81 push 0x8008F0
    c.ecx = c.esp + 0x24u;  // 0051EA86 lea ecx, [esp+0x24]
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 0051EA8A mov byte ptr [esp+0x7C], 0x04
    CallAt(c, 0x0011EB50, 0x0051EA94);  // 0051EA8F call 0x0011EB50
    c.edx = R32(c.esp + 0x14u);  // 0051EA94 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0051EA98 push edx
    c.eax = c.esp + 0x5Cu;  // 0051EA99 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0051EA9D push eax
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 0051EA9E mov byte ptr [esp+0x80], 0x05
    CallAt(c, R32(0x922AF8u), 0x0051EAAC);  // 0051EAA6 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 0051EAAC mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 0051EAAE mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051EAB2 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 0051EAB5 mov ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, c.edx);  // 0051EAB9 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 0051EABD mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0051EAC0 push ecx
    c.edx = c.esp + 0x70u;  // 0051EAC1 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0051EAC5 push edx
    W32(c.esp + 0x58u, c.eax);  // 0051EAC6 mov [esp+0x58], eax
    CallAt(c, R32(0x922AF0u), 0x0051EAD0);  // 0051EACA call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0051EAD0 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0051EAD2 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051EAD6 mov edx, [eax+0x04]
    Push(c, c.ebx);  // 0051EAD9 push ebx
    W32(c.esp + 0x64u, c.edx);  // 0051EADA mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 0051EADE mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 0051EAE1 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0051EAE5 push ecx
    c.edx = c.esp + 0x64u;  // 0051EAE6 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0051EAEA push edx
    W32(c.esp + 0x70u, c.eax);  // 0051EAEB mov [esp+0x70], eax
    c.eax = c.esp + 0x40u;  // 0051EAEF lea eax, [esp+0x40]
    Push(c, c.eax);  // 0051EAF3 push eax
    c.ecx = c.esp + 0x3Cu;  // 0051EAF4 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0051EAF8 push ecx
    c.edx = c.esp + 0x44u;  // 0051EAF9 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0051EAFD push edx
    CallAt(c, R32(0x9222FCu), 0x0051EB04);  // 0051EAFE call [0x009222FC]
    c.ecx = R32(0x921DBCu);  // 0051EB04 mov ecx, [0x00921DBC]
    W32(c.ecx + 0x898u, c.eax);  // 0051EB0A mov [ecx+0x898], eax
    c.esp = c.esp + 0x28u;  // 0051EB10 add esp, 0x28
    c.ecx = c.esp + 0x20u;  // 0051EB13 lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 0051EB17 mov byte ptr [esp+0x78], 0x04
    CallAt(c, 0x0011D640, 0x0051EB21);  // 0051EB1C call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0051EB21 lea ecx, [esp+0x1C]
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 0051EB25 mov byte ptr [esp+0x78], 0x03
    CallAt(c, 0x0011D640, 0x0051EB2F);  // 0051EB2A call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0051EB2F lea ecx, [esp+0x24]
    W32(c.esp + 0x78u, c.esi);  // 0051EB33 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051EB3C);  // 0051EB37 call 0x0011D640
    Push(c, c.ebx);  // 0051EB3C push ebx
    CallAt(c, 0x0011E4F0, 0x0051EB42);  // 0051EB3D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0051EB42 add esp, 0x04
    Push(c, 0x801D98u);  // 0051EB45 push 0x801D98
    c.ecx = c.esp + 0x28u;  // 0051EB4A lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051EB53);  // 0051EB4E call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 0051EB53 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x898u);  // 0051EB59 mov eax, [edx+0x898]
    Push(c, c.ebx);  // 0051EB5F push ebx
    Push(c, c.ebx);  // 0051EB60 push ebx
    Push(c, 0xAC6B7235u);  // 0051EB61 push 0xAC6B7235
    c.ecx = c.esp + 0x30u;  // 0051EB66 lea ecx, [esp+0x30]
    W32(c.esp + 0x84u, 0x6u);  // 0051EB6A mov dword ptr [esp+0x84], 0x06
    Push(c, c.ecx);  // 0051EB75 push ecx
    Push(c, c.eax);  // 0051EB76 push eax
    CallAt(c, R32(0x9221E4u), 0x0051EB7D);  // 0051EB77 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0051EB7D add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0051EB80 lea ecx, [esp+0x24]
    c.ebp = c.eax;  // 0051EB84 mov ebp, eax
    W32(c.esp + 0x78u, c.esi);  // 0051EB86 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051EB8F);  // 0051EB8A call 0x0011D640
    c.edx = R32(0x921DBCu);  // 0051EB8F mov edx, [0x00921DBC]
    c.eax = 0xAC6B7235u;  // 0051EB95 mov eax, 0xAC6B7235
    Push(c, c.eax);  // 0051EB9A push eax
    Push(c, c.ecx);  // 0051EB9B push ecx
    c.ecx = R32(c.edx + 0x898u);  // 0051EB9C mov ecx, [edx+0x898]
    c.eax = c.esp;  // 0051EBA2 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0051EBA4 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 0051EBA8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0051EBAF);  // 0051EBAA call 0x0011E570
    c.edx = R32(0x921DBCu);  // 0051EBAF mov edx, [0x00921DBC]
    c.edi = R32(c.edx + 0x898u);  // 0051EBB5 mov edi, [edx+0x898]
    Push(c, 0xCu);  // 0051EBBB push 0x0C
    CallAt(c, R32(0x922928u), 0x0051EBC3);  // 0051EBBD call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0051EBC3 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0051EBC8 jz 0x0051EBDC
        W32(c.eax, 0x7F5BA0u);  // 0051EBCA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x153ED0u);  // 0051EBD0 mov dword ptr [eax+0x04], 0x153ED0
        W32(c.eax + 0x8u, c.edi);  // 0051EBD7 mov [eax+0x08], edi
        goto loc_0051EBDE;  // 0051EBDA jmp 0x0051EBDE
    }
    c.eax = 0u;  // 0051EBDC xor eax, eax
loc_0051EBDE:
    Push(c, c.ebx);  // 0051EBDE push ebx
    Push(c, c.eax);  // 0051EBDF push eax
    Push(c, c.edi);  // 0051EBE0 push edi
    Push(c, c.ebx);  // 0051EBE1 push ebx
    Push(c, c.ebx);  // 0051EBE2 push ebx
    Push(c, c.ebx);  // 0051EBE3 push ebx
    CallAt(c, R32(0x92216Cu), 0x0051EBEA);  // 0051EBE4 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0051EBEA mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 0051EBEF mov eax, [eax+0x880]
    Push(c, c.eax);  // 0051EBF5 push eax
    CallAt(c, 0x0011DB20, 0x0051EBFB);  // 0051EBF6 call 0x0011DB20
    c.edi = c.eax;  // 0051EBFB mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 0051EBFD add esp, 0x1C
    if (c.edi == c.ebx) {  // 0051EC02 jnz 0x0051EC09
        c.edi = 0x922E94u;  // 0051EC04 mov edi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 0051EC09 push 0x65A4B507
    c.ecx = c.edi;  // 0051EC0E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051EC15);  // 0051EC10 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051EC17 jnz 0x0051EC2B
        c.eax = R32(0x922EB4u);  // 0051EC19 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051EC1E push eax
        Push(c, 0x65A4B507u);  // 0051EC1F push 0x65A4B507
        c.ecx = c.edi;  // 0051EC24 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051EC2B);  // 0051EC26 call 0x0011EA10
    }
    W32(c.eax, 0xB1319281u);  // 0051EC2B mov dword ptr [eax], 0xB1319281
    c.ecx = R32(0x921DBCu);  // 0051EC31 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x840u);  // 0051EC37 mov eax, [ecx+0x840]
    Push(c, c.eax);  // 0051EC3D push eax
    CallAt(c, 0x0011DB20, 0x0051EC43);  // 0051EC3E call 0x0011DB20
    c.edi = c.eax;  // 0051EC43 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051EC45 add esp, 0x04
    if (c.edi == c.ebx) {  // 0051EC4A jnz 0x0051EC51
        c.edi = 0x922E94u;  // 0051EC4C mov edi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 0051EC51 push 0x65A4B507
    c.ecx = c.edi;  // 0051EC56 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051EC5D);  // 0051EC58 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051EC5F jnz 0x0051EC73
        c.eax = R32(0x922EB4u);  // 0051EC61 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051EC66 push eax
        Push(c, 0x65A4B507u);  // 0051EC67 push 0x65A4B507
        c.ecx = c.edi;  // 0051EC6C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051EC73);  // 0051EC6E call 0x0011EA10
    }
    W32(c.eax, 0x434F5CD4u);  // 0051EC73 mov dword ptr [eax], 0x434F5CD4
    c.edx = R32(0x921DBCu);  // 0051EC79 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E8u);  // 0051EC7F mov eax, [edx+0x9E8]
    Push(c, c.eax);  // 0051EC85 push eax
    CallAt(c, 0x0011DB20, 0x0051EC8B);  // 0051EC86 call 0x0011DB20
    c.edi = c.eax;  // 0051EC8B mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051EC8D add esp, 0x04
    if (c.edi == c.ebx) {  // 0051EC92 jnz 0x0051EC99
        c.edi = 0x922E94u;  // 0051EC94 mov edi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 0051EC99 push 0x65A4B507
    c.ecx = c.edi;  // 0051EC9E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051ECA5);  // 0051ECA0 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051ECA7 jnz 0x0051ECBB
        c.eax = R32(0x922EB4u);  // 0051ECA9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051ECAE push eax
        Push(c, 0x65A4B507u);  // 0051ECAF push 0x65A4B507
        c.ecx = c.edi;  // 0051ECB4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051ECBB);  // 0051ECB6 call 0x0011EA10
    }
    W32(c.eax, 0x69EB9ABAu);  // 0051ECBB mov dword ptr [eax], 0x69EB9ABA
    c.eax = R32(0x921DBCu);  // 0051ECC1 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x898u);  // 0051ECC6 mov eax, [eax+0x898]
    Push(c, c.eax);  // 0051ECCC push eax
    CallAt(c, 0x0011DB20, 0x0051ECD2);  // 0051ECCD call 0x0011DB20
    c.edi = c.eax;  // 0051ECD2 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051ECD4 add esp, 0x04
    if (c.edi == c.ebx) {  // 0051ECD9 jnz 0x0051ECE0
        c.edi = 0x922E94u;  // 0051ECDB mov edi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0051ECE0 push 0xF895A04C
    c.ecx = c.edi;  // 0051ECE5 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051ECEC);  // 0051ECE7 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051ECEE jnz 0x0051ED02
        c.eax = R32(0x922EB4u);  // 0051ECF0 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051ECF5 push eax
        Push(c, 0xF895A04Cu);  // 0051ECF6 push 0xF895A04C
        c.ecx = c.edi;  // 0051ECFB mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051ED02);  // 0051ECFD call 0x0011EA10
    }
    Push(c, c.ecx);  // 0051ED02 push ecx
    c.ecx = c.esp;  // 0051ED03 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0051ED05 mov [esp+0x38], esp
    Push(c, 0x7F5C28u);  // 0051ED09 push 0x7F5C28
    W32(c.eax, 0xE2AAA9BEu);  // 0051ED0E mov dword ptr [eax], 0xE2AAA9BE
    CallAt(c, 0x0011EB50, 0x0051ED19);  // 0051ED14 call 0x0011EB50
    Push(c, c.ecx);  // 0051ED19 push ecx
    c.ecx = R32(0x921DBCu);  // 0051ED1A mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x898u);  // 0051ED20 mov edx, [ecx+0x898]
    c.eax = c.esp;  // 0051ED26 mov eax, esp
    W32(c.eax, c.edx);  // 0051ED28 mov [eax], edx
    W32(c.esp + 0x3Cu, c.esp);  // 0051ED2A mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0051ED2E push ecx
    c.ecx = R32(0x921DBCu);  // 0051ED2F mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 0051ED35 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 0051ED3B mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0051ED3D mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 0051ED41 mov [eax], edx
    CallAt(c, 0x004EB0E0, 0x0051ED48);  // 0051ED43 call 0x004EB0E0
    c.esp = c.esp + 0x8u;  // 0051ED48 add esp, 0x08
    c.ecx = c.esp;  // 0051ED4B mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0051ED4D mov [esp+0x38], esp
    Push(c, 0x7F5C18u);  // 0051ED51 push 0x7F5C18
    CallAt(c, 0x0011EB50, 0x0051ED5B);  // 0051ED56 call 0x0011EB50
    Push(c, c.ecx);  // 0051ED5B push ecx
    c.ecx = R32(0x921DBCu);  // 0051ED5C mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x898u);  // 0051ED62 mov edx, [ecx+0x898]
    c.eax = c.esp;  // 0051ED68 mov eax, esp
    W32(c.eax, c.edx);  // 0051ED6A mov [eax], edx
    W32(c.esp + 0x3Cu, c.esp);  // 0051ED6C mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0051ED70 push ecx
    c.ecx = R32(0x921DBCu);  // 0051ED71 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x840u);  // 0051ED77 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0051ED7D mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0051ED7F mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 0051ED83 mov [eax], edx
    CallAt(c, 0x004EB0E0, 0x0051ED8A);  // 0051ED85 call 0x004EB0E0
    c.esp = c.esp + 0x8u;  // 0051ED8A add esp, 0x08
    c.ecx = c.esp;  // 0051ED8D mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0051ED8F mov [esp+0x38], esp
    Push(c, 0x7F5C08u);  // 0051ED93 push 0x7F5C08
    CallAt(c, 0x0011EB50, 0x0051ED9D);  // 0051ED98 call 0x0011EB50
    Push(c, c.ecx);  // 0051ED9D push ecx
    c.ecx = R32(0x921DBCu);  // 0051ED9E mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x898u);  // 0051EDA4 mov edx, [ecx+0x898]
    c.eax = c.esp;  // 0051EDAA mov eax, esp
    W32(c.eax, c.edx);  // 0051EDAC mov [eax], edx
    W32(c.esp + 0x3Cu, c.esp);  // 0051EDAE mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0051EDB2 push ecx
    c.ecx = R32(0x921DBCu);  // 0051EDB3 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9E8u);  // 0051EDB9 mov edx, [ecx+0x9E8]
    c.eax = c.esp;  // 0051EDBF mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0051EDC1 mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 0051EDC5 mov [eax], edx
    CallAt(c, 0x004EB0E0, 0x0051EDCC);  // 0051EDC7 call 0x004EB0E0
    c.ecx = R32(0x921DBCu);  // 0051EDCC mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9E8u);  // 0051EDD2 mov edx, [ecx+0x9E8]
    c.esp = c.esp + 0x8u;  // 0051EDD8 add esp, 0x08
    c.eax = c.esp;  // 0051EDDB mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0051EDDD mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 0051EDE1 mov [eax], edx
    CallAt(c, 0x001951F0, 0x0051EDE8);  // 0051EDE3 call 0x001951F0
    W32(c.eax, 0x1u);  // 0051EDE8 mov dword ptr [eax], 0x01
    c.esp = c.esp + 0x4u;  // 0051EDEE add esp, 0x04
    c.eax = 0x7151174u;  // 0051EDF1 mov eax, 0x7151174
    Push(c, c.eax);  // 0051EDF6 push eax
    Push(c, c.ecx);  // 0051EDF7 push ecx
    c.ecx = R32(0x921DBCu);  // 0051EDF8 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9E8u);  // 0051EDFE mov edx, [ecx+0x9E8]
    c.eax = c.esp;  // 0051EE04 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0051EE06 mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 0051EE0A mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x0051EE11);  // 0051EE0C call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 0051EE11 add esp, 0x08
    Push(c, 0x7F5C28u);  // 0051EE14 push 0x7F5C28
    c.ecx = c.esp + 0x28u;  // 0051EE19 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051EE22);  // 0051EE1D call 0x0011EB50
    W32(c.esp + 0x78u, 0x7u);  // 0051EE22 mov dword ptr [esp+0x78], 0x07
    W8(c.esp + 0x13u, uint8_t((c.ebx & 0xFF)));  // 0051EE2A mov byte ptr [esp+0x13], bl
    c.ecx = c.esp + 0x13u;  // 0051EE2E lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 0051EE32 push ecx
    Push(c, c.eax);  // 0051EE33 push eax
    c.eax = R32(0x921DBCu);  // 0051EE34 mov eax, [0x00921DBC]
    c.edx = c.eax + 0x898u;  // 0051EE39 lea edx, [eax+0x898]
    c.eax = R32(c.eax + 0x880u);  // 0051EE3F mov eax, [eax+0x880]
    Push(c, c.edx);  // 0051EE45 push edx
    Push(c, c.ecx);  // 0051EE46 push ecx
    c.ecx = c.esp;  // 0051EE47 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 0051EE49 mov [esp+0x44], esp
    Push(c, 0x51CD30u);  // 0051EE4D push 0x51CD30
    Push(c, c.ebx);  // 0051EE52 push ebx
    Push(c, c.ebx);  // 0051EE53 push ebx
    Push(c, c.ebx);  // 0051EE54 push ebx
    Push(c, c.ebx);  // 0051EE55 push ebx
    W32(c.ecx, c.eax);  // 0051EE56 mov [ecx], eax
    CallAt(c, 0x0052C9B0, 0x0051EE5D);  // 0051EE58 call 0x0052C9B0
    c.esp = c.esp + 0x24u;  // 0051EE5D add esp, 0x24
    c.ecx = c.esp + 0x24u;  // 0051EE60 lea ecx, [esp+0x24]
    W32(c.esp + 0x78u, c.esi);  // 0051EE64 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051EE6D);  // 0051EE68 call 0x0011D640
    Push(c, 0x7F5C18u);  // 0051EE6D push 0x7F5C18
    c.ecx = c.esp + 0x28u;  // 0051EE72 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051EE7B);  // 0051EE76 call 0x0011EB50
    c.ecx = c.esp + 0x13u;  // 0051EE7B lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 0051EE7F push ecx
    Push(c, c.eax);  // 0051EE80 push eax
    c.eax = R32(0x921DBCu);  // 0051EE81 mov eax, [0x00921DBC]
    c.edx = c.eax + 0x898u;  // 0051EE86 lea edx, [eax+0x898]
    c.eax = R32(c.eax + 0x840u);  // 0051EE8C mov eax, [eax+0x840]
    Push(c, c.edx);  // 0051EE92 push edx
    Push(c, c.ecx);  // 0051EE93 push ecx
    c.ecx = c.esp;  // 0051EE94 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 0051EE96 mov [esp+0x44], esp
    Push(c, 0x51CD30u);  // 0051EE9A push 0x51CD30
    Push(c, c.ebx);  // 0051EE9F push ebx
    Push(c, c.ebx);  // 0051EEA0 push ebx
    Push(c, c.ebx);  // 0051EEA1 push ebx
    Push(c, c.ebx);  // 0051EEA2 push ebx
    W32(c.esp + 0x9Cu, 0x8u);  // 0051EEA3 mov dword ptr [esp+0x9C], 0x08
    W8(c.esp + 0x37u, uint8_t((c.ebx & 0xFF)));  // 0051EEAE mov byte ptr [esp+0x37], bl
    W32(c.ecx, c.eax);  // 0051EEB2 mov [ecx], eax
    CallAt(c, 0x0052C9B0, 0x0051EEB9);  // 0051EEB4 call 0x0052C9B0
    c.esp = c.esp + 0x24u;  // 0051EEB9 add esp, 0x24
    c.ecx = c.esp + 0x24u;  // 0051EEBC lea ecx, [esp+0x24]
    W32(c.esp + 0x78u, c.esi);  // 0051EEC0 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051EEC9);  // 0051EEC4 call 0x0011D640
    Push(c, 0x7F5C08u);  // 0051EEC9 push 0x7F5C08
    c.ecx = c.esp + 0x28u;  // 0051EECE lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051EED7);  // 0051EED2 call 0x0011EB50
    c.ecx = c.esp + 0x13u;  // 0051EED7 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 0051EEDB push ecx
    Push(c, c.eax);  // 0051EEDC push eax
    c.eax = R32(0x921DBCu);  // 0051EEDD mov eax, [0x00921DBC]
    c.edx = c.eax + 0x898u;  // 0051EEE2 lea edx, [eax+0x898]
    c.eax = R32(c.eax + 0x9E8u);  // 0051EEE8 mov eax, [eax+0x9E8]
    Push(c, c.edx);  // 0051EEEE push edx
    Push(c, c.ecx);  // 0051EEEF push ecx
    c.ecx = c.esp;  // 0051EEF0 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 0051EEF2 mov [esp+0x44], esp
    Push(c, 0x51CD30u);  // 0051EEF6 push 0x51CD30
    Push(c, c.ebx);  // 0051EEFB push ebx
    Push(c, c.ebx);  // 0051EEFC push ebx
    Push(c, c.ebx);  // 0051EEFD push ebx
    Push(c, c.ebx);  // 0051EEFE push ebx
    W32(c.esp + 0x9Cu, 0x9u);  // 0051EEFF mov dword ptr [esp+0x9C], 0x09
    W8(c.esp + 0x37u, uint8_t((c.ebx & 0xFF)));  // 0051EF0A mov byte ptr [esp+0x37], bl
    W32(c.ecx, c.eax);  // 0051EF0E mov [ecx], eax
    CallAt(c, 0x0052C9B0, 0x0051EF15);  // 0051EF10 call 0x0052C9B0
    c.esp = c.esp + 0x24u;  // 0051EF15 add esp, 0x24
    c.ecx = c.esp + 0x24u;  // 0051EF18 lea ecx, [esp+0x24]
    W32(c.esp + 0x78u, c.esi);  // 0051EF1C mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051EF25);  // 0051EF20 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 0051EF25 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x898u);  // 0051EF2B mov eax, [ecx+0x898]
    c.edx = c.esp + 0x14u;  // 0051EF31 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051EF35 push edx
    Push(c, c.eax);  // 0051EF36 push eax
    CallAt(c, R32(0x92287Cu), 0x0051EF3D);  // 0051EF37 call [0x0092287C]
    Push(c, 0x3F800000u);  // 0051EF3D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0051EF47);  // 0051EF42 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 0051EF47 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x898u);  // 0051EF4C mov eax, [eax+0x898]
    Push(c, c.eax);  // 0051EF52 push eax
    CallAt(c, R32(0x922880u), 0x0051EF59);  // 0051EF53 call [0x00922880]
    c.ecx = R32(0x921DBCu);  // 0051EF59 mov ecx, [0x00921DBC]
    c.edi = R32(c.ecx + 0x898u);  // 0051EF5F mov edi, [ecx+0x898]
    Push(c, 0x10u);  // 0051EF65 push 0x10
    CallAt(c, R32(0x922928u), 0x0051EF6D);  // 0051EF67 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0051EF6D add esp, 0x14
    if (c.eax != c.ebx) {  // 0051EF72 jz 0x0051EF89
        W32(c.eax, 0x7F4A1Cu);  // 0051EF74 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4F2350u);  // 0051EF7A mov dword ptr [eax+0x04], 0x4F2350
        W32(c.eax + 0x8u, c.edi);  // 0051EF81 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 0051EF84 mov [eax+0x0C], ebp
        goto loc_0051EF8B;  // 0051EF87 jmp 0x0051EF8B
    }
    c.eax = 0u;  // 0051EF89 xor eax, eax
loc_0051EF8B:
    Push(c, c.ebx);  // 0051EF8B push ebx
    Push(c, c.eax);  // 0051EF8C push eax
    Push(c, c.edi);  // 0051EF8D push edi
    Push(c, c.ebx);  // 0051EF8E push ebx
    Push(c, c.ebx);  // 0051EF8F push ebx
    Push(c, c.ebx);  // 0051EF90 push ebx
    CallAt(c, R32(0x92216Cu), 0x0051EF97);  // 0051EF91 call [0x0092216C]
    Push(c, c.ebx);  // 0051EF97 push ebx
    CallAt(c, 0x0011E4F0, 0x0051EF9D);  // 0051EF98 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0051EF9D add esp, 0x1C
    Push(c, 0x801D8Cu);  // 0051EFA0 push 0x801D8C
    c.ecx = c.esp + 0x28u;  // 0051EFA5 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051EFAE);  // 0051EFA9 call 0x0011EB50
    c.edi = R32(0x921DBCu);  // 0051EFAE mov edi, [0x00921DBC]
    Push(c, c.ecx);  // 0051EFB4 push ecx
    c.edx = c.esp + 0x28u;  // 0051EFB5 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 0051EFB9 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0051EFBB mov [esp+0x38], esp
    Push(c, c.edx);  // 0051EFBF push edx
    W32(c.esp + 0x80u, 0xAu);  // 0051EFC0 mov dword ptr [esp+0x80], 0x0A
    c.edi = c.edi + 0x880u;  // 0051EFCB add edi, 0x880
    CallAt(c, 0x0011D5E0, 0x0051EFD6);  // 0051EFD1 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0051EFD6 mov eax, [edi]
    Push(c, c.eax);  // 0051EFD8 push eax
    CallAt(c, R32(0x922C44u), 0x0051EFDF);  // 0051EFD9 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0051EFDF add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0051EFE2 lea ecx, [esp+0x24]
    W32(c.esp + 0x78u, c.esi);  // 0051EFE6 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051EFEF);  // 0051EFEA call 0x0011D640
    Push(c, 0x7F6024u);  // 0051EFEF push 0x7F6024
    c.ecx = c.esp + 0x28u;  // 0051EFF4 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051EFFD);  // 0051EFF8 call 0x0011EB50
    c.edi = R32(0x921DBCu);  // 0051EFFD mov edi, [0x00921DBC]
    Push(c, c.ecx);  // 0051F003 push ecx
    c.edx = c.esp + 0x28u;  // 0051F004 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 0051F008 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0051F00A mov [esp+0x38], esp
    Push(c, c.edx);  // 0051F00E push edx
    W32(c.esp + 0x80u, 0xBu);  // 0051F00F mov dword ptr [esp+0x80], 0x0B
    c.edi = c.edi + 0x840u;  // 0051F01A add edi, 0x840
    CallAt(c, 0x0011D5E0, 0x0051F025);  // 0051F020 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0051F025 mov eax, [edi]
    Push(c, c.eax);  // 0051F027 push eax
    CallAt(c, R32(0x922C44u), 0x0051F02E);  // 0051F028 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0051F02E add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0051F031 lea ecx, [esp+0x24]
    W32(c.esp + 0x78u, c.esi);  // 0051F035 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051F03E);  // 0051F039 call 0x0011D640
    Push(c, 0x801060u);  // 0051F03E push 0x801060
    c.ecx = c.esp + 0x28u;  // 0051F043 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051F04C);  // 0051F047 call 0x0011EB50
    c.edi = R32(0x921DBCu);  // 0051F04C mov edi, [0x00921DBC]
    Push(c, c.ecx);  // 0051F052 push ecx
    c.edx = c.esp + 0x28u;  // 0051F053 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 0051F057 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0051F059 mov [esp+0x38], esp
    Push(c, c.edx);  // 0051F05D push edx
    W32(c.esp + 0x80u, 0xCu);  // 0051F05E mov dword ptr [esp+0x80], 0x0C
    c.edi = c.edi + 0x9E8u;  // 0051F069 add edi, 0x9E8
    CallAt(c, 0x0011D5E0, 0x0051F074);  // 0051F06F call 0x0011D5E0
    c.eax = R32(c.edi);  // 0051F074 mov eax, [edi]
    Push(c, c.eax);  // 0051F076 push eax
    CallAt(c, R32(0x922C44u), 0x0051F07D);  // 0051F077 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0051F07D add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0051F080 lea ecx, [esp+0x24]
    W32(c.esp + 0x78u, c.esi);  // 0051F084 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051F08D);  // 0051F088 call 0x0011D640
    Push(c, 0x7F96C0u);  // 0051F08D push 0x7F96C0
    c.ecx = c.esp + 0x28u;  // 0051F092 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051F09B);  // 0051F096 call 0x0011EB50
    c.edi = R32(0x921DBCu);  // 0051F09B mov edi, [0x00921DBC]
    Push(c, c.ecx);  // 0051F0A1 push ecx
    W32(c.esp + 0x7Cu, 0xDu);  // 0051F0A2 mov dword ptr [esp+0x7C], 0x0D
    c.edi = c.edi + 0x974u;  // 0051F0AA add edi, 0x974
    c.ecx = c.esp;  // 0051F0B0 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0051F0B2 mov [esp+0x38], esp
    c.edx = c.esp + 0x28u;  // 0051F0B6 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0051F0BA push edx
    CallAt(c, 0x0011D5E0, 0x0051F0C0);  // 0051F0BB call 0x0011D5E0
    c.eax = R32(c.edi);  // 0051F0C0 mov eax, [edi]
    Push(c, c.eax);  // 0051F0C2 push eax
    CallAt(c, R32(0x922C44u), 0x0051F0C9);  // 0051F0C3 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0051F0C9 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0051F0CC lea ecx, [esp+0x24]
    W32(c.esp + 0x78u, c.esi);  // 0051F0D0 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051F0D9);  // 0051F0D4 call 0x0011D640
    Push(c, 0x7FAF88u);  // 0051F0D9 push 0x7FAF88
    c.ecx = c.esp + 0x28u;  // 0051F0DE lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051F0E7);  // 0051F0E2 call 0x0011EB50
    c.eax = R32(c.esp + 0x24u);  // 0051F0E7 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x78u, 0xEu);  // 0051F0ED mov dword ptr [esp+0x78], 0x0E
    if (ua != ub) {  // 0051F0F5 jz 0x0051F0FC
        c.eax = c.eax + 0x6u;  // 0051F0F7 add eax, 0x06
        goto loc_0051F0FE;  // 0051F0FA jmp 0x0051F0FE
    }
    c.eax = 0u;  // 0051F0FC xor eax, eax
loc_0051F0FE:
    Push(c, 0x1u);  // 0051F0FE push 0x01
    Push(c, 0x3F000000u);  // 0051F100 push 0x3F000000
    Push(c, 0x3F000000u);  // 0051F105 push 0x3F000000
    Push(c, 0x5B1AF321u);  // 0051F10A push 0x5B1AF321
    Push(c, c.eax);  // 0051F10F push eax
    CallAt(c, R32(0x922A30u), 0x0051F116);  // 0051F110 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 0051F116 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0051F119 lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.eax);  // 0051F11D mov [esp+0x34], eax
    W32(c.esp + 0x78u, c.esi);  // 0051F121 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051F12A);  // 0051F125 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 0051F12A mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 0051F131 jz 0x0051F138
        c.ecx = c.eax + 0x4u;  // 0051F133 lea ecx, [eax+0x04]
        goto loc_0051F13A;  // 0051F136 jmp 0x0051F13A
    }
    c.ecx = 0u;  // 0051F138 xor ecx, ecx
loc_0051F13A:
    c.eax = 0x5B1AF321u;  // 0051F13A mov eax, 0x5B1AF321
    Push(c, c.eax);  // 0051F13F push eax
    Push(c, c.ecx);  // 0051F140 push ecx
    c.ecx = R32(c.ecx);  // 0051F141 mov ecx, [ecx]
    c.eax = c.esp;  // 0051F143 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0051F145 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0051F149 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0051F150);  // 0051F14B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0051F150 add esp, 0x08
    Push(c, 0x801D70u);  // 0051F153 push 0x801D70
    c.ecx = c.esp + 0x28u;  // 0051F158 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051F161);  // 0051F15C call 0x0011EB50
    Push(c, c.ebx);  // 0051F161 push ebx
    Push(c, c.ebx);  // 0051F162 push ebx
    Push(c, c.ebx);  // 0051F163 push ebx
    c.edx = c.esp + 0x30u;  // 0051F164 lea edx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 0051F168 push 0xD786B4C
    Push(c, c.edx);  // 0051F16D push edx
    W32(c.esp + 0x8Cu, 0xFu);  // 0051F16E mov dword ptr [esp+0x8C], 0x0F
    CallAt(c, R32(0x9221C4u), 0x0051F17F);  // 0051F179 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0051F17F add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0051F182 lea ecx, [esp+0x24]
    c.edi = c.eax;  // 0051F186 mov edi, eax
    W32(c.esp + 0x78u, c.esi);  // 0051F188 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051F191);  // 0051F18C call 0x0011D640
    Push(c, 0x801D50u);  // 0051F191 push 0x801D50
    c.ecx = c.esp + 0x28u;  // 0051F196 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051F19F);  // 0051F19A call 0x0011EB50
    Push(c, c.ebx);  // 0051F19F push ebx
    Push(c, c.ebx);  // 0051F1A0 push ebx
    Push(c, c.ebx);  // 0051F1A1 push ebx
    c.eax = c.esp + 0x30u;  // 0051F1A2 lea eax, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 0051F1A6 push 0xD786B4C
    Push(c, c.eax);  // 0051F1AB push eax
    W32(c.esp + 0x8Cu, 0x10u);  // 0051F1AC mov dword ptr [esp+0x8C], 0x10
    CallAt(c, R32(0x9221C4u), 0x0051F1BD);  // 0051F1B7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0051F1BD add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0051F1C0 lea ecx, [esp+0x24]
    c.ebp = c.eax;  // 0051F1C4 mov ebp, eax
    W32(c.esp + 0x78u, c.esi);  // 0051F1C6 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051F1CF);  // 0051F1CA call 0x0011D640
    Push(c, 0x801D44u);  // 0051F1CF push 0x801D44
    c.ecx = c.esp + 0x28u;  // 0051F1D4 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051F1DD);  // 0051F1D8 call 0x0011EB50
    Push(c, c.ebx);  // 0051F1DD push ebx
    Push(c, c.ebx);  // 0051F1DE push ebx
    Push(c, 0xAC6B7235u);  // 0051F1DF push 0xAC6B7235
    c.ecx = c.esp + 0x30u;  // 0051F1E4 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0051F1E8 push ecx
    Push(c, c.edi);  // 0051F1E9 push edi
    W32(c.esp + 0x8Cu, 0x11u);  // 0051F1EA mov dword ptr [esp+0x8C], 0x11
    CallAt(c, R32(0x9221E4u), 0x0051F1FB);  // 0051F1F5 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0051F1FB add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0051F1FE lea ecx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.eax);  // 0051F202 mov [esp+0x2C], eax
    W32(c.esp + 0x78u, c.esi);  // 0051F206 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051F20F);  // 0051F20A call 0x0011D640
    c.eax = 0xAC6B7235u;  // 0051F20F mov eax, 0xAC6B7235
    Push(c, c.eax);  // 0051F214 push eax
    Push(c, c.ecx);  // 0051F215 push ecx
    c.eax = c.esp;  // 0051F216 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0051F218 mov [esp+0x38], esp
    W32(c.eax, c.edi);  // 0051F21C mov [eax], edi
    CallAt(c, 0x0011E570, 0x0051F223);  // 0051F21E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0051F223 add esp, 0x08
    Push(c, 0x801D38u);  // 0051F226 push 0x801D38
    c.ecx = c.esp + 0x28u;  // 0051F22B lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0051F234);  // 0051F22F call 0x0011EB50
    Push(c, c.ebx);  // 0051F234 push ebx
    Push(c, c.ebx);  // 0051F235 push ebx
    Push(c, 0xAC6B7236u);  // 0051F236 push 0xAC6B7236
    c.edx = c.esp + 0x30u;  // 0051F23B lea edx, [esp+0x30]
    Push(c, c.edx);  // 0051F23F push edx
    Push(c, c.ebp);  // 0051F240 push ebp
    W32(c.esp + 0x8Cu, 0x12u);  // 0051F241 mov dword ptr [esp+0x8C], 0x12
    CallAt(c, R32(0x9221E4u), 0x0051F252);  // 0051F24C call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0051F252 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0051F255 lea ecx, [esp+0x24]
    W32(c.esp + 0x30u, c.eax);  // 0051F259 mov [esp+0x30], eax
    W32(c.esp + 0x78u, c.esi);  // 0051F25D mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051F266);  // 0051F261 call 0x0011D640
    c.eax = 0xAC6B7236u;  // 0051F266 mov eax, 0xAC6B7236
    Push(c, c.eax);  // 0051F26B push eax
    Push(c, c.ecx);  // 0051F26C push ecx
    c.eax = c.esp;  // 0051F26D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0051F26F mov [esp+0x30], esp
    W32(c.eax, c.ebp);  // 0051F273 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0051F27A);  // 0051F275 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0051F27A add esp, 0x08
    c.eax = 0x485DE552u;  // 0051F27D mov eax, 0x485DE552
    Push(c, c.eax);  // 0051F282 push eax
    Push(c, c.ecx);  // 0051F283 push ecx
    c.ecx = R32(0x921DBCu);  // 0051F284 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x898u);  // 0051F28A mov edx, [ecx+0x898]
    c.eax = c.esp;  // 0051F290 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0051F292 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 0051F296 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0051F29D);  // 0051F298 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 0051F29D mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x898u);  // 0051F2A2 mov eax, [eax+0x898]
    Push(c, c.eax);  // 0051F2A8 push eax
    CallAt(c, R32(0x922570u), 0x0051F2AF);  // 0051F2A9 call [0x00922570]
    c.ecx = R32(0x921DBCu);  // 0051F2AF mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x898u);  // 0051F2B5 mov eax, [ecx+0x898]
    Push(c, c.eax);  // 0051F2BB push eax
    CallAt(c, R32(0x9228B0u), 0x0051F2C2);  // 0051F2BC call [0x009228B0]
    c.edx = R32(0x921DBCu);  // 0051F2C2 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x898u);  // 0051F2C8 mov eax, [edx+0x898]
    Push(c, c.eax);  // 0051F2CE push eax
    CallAt(c, 0x0011DB20, 0x0051F2D4);  // 0051F2CF call 0x0011DB20
    c.edi = c.eax;  // 0051F2D4 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0051F2D6 add esp, 0x14
    if (c.edi == c.ebx) {  // 0051F2DB jnz 0x0051F2E2
        c.edi = 0x922E94u;  // 0051F2DD mov edi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0051F2E2 push 0xF895A04C
    c.ecx = c.edi;  // 0051F2E7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051F2EE);  // 0051F2E9 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051F2F0 jnz 0x0051F304
        c.eax = R32(0x922EB4u);  // 0051F2F2 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051F2F7 push eax
        Push(c, 0xF895A04Cu);  // 0051F2F8 push 0xF895A04C
        c.ecx = c.edi;  // 0051F2FD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051F304);  // 0051F2FF call 0x0011EA10
    }
    Push(c, 0x82DDA8u);  // 0051F304 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0051F309 lea ecx, [esp+0x20]
    W32(c.eax, 0x351DE5u);  // 0051F30D mov dword ptr [eax], 0x351DE5
    CallAt(c, 0x0011EB50, 0x0051F318);  // 0051F313 call 0x0011EB50
    Push(c, 0x801524u);  // 0051F318 push 0x801524
    c.ecx = c.esp + 0x24u;  // 0051F31D lea ecx, [esp+0x24]
    W32(c.esp + 0x7Cu, 0x13u);  // 0051F321 mov dword ptr [esp+0x7C], 0x13
    CallAt(c, 0x0011EB50, 0x0051F32E);  // 0051F329 call 0x0011EB50
    Push(c, 0x7F5C18u);  // 0051F32E push 0x7F5C18
    c.ecx = c.esp + 0x2Cu;  // 0051F333 lea ecx, [esp+0x2C]
    W8(c.esp + 0x7Cu, uint8_t(0x14u));  // 0051F337 mov byte ptr [esp+0x7C], 0x14
    CallAt(c, 0x0011EB50, 0x0051F341);  // 0051F33C call 0x0011EB50
    c.edi = c.eax;  // 0051F341 mov edi, eax
    Push(c, c.ebx);  // 0051F343 push ebx
    Push(c, c.ebx);  // 0051F344 push ebx
    c.eax = c.esp + 0x24u;  // 0051F345 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0051F349 push eax
    c.ecx = c.esp + 0x2Cu;  // 0051F34A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0051F34E push ecx
    W8(c.esp + 0x88u, uint8_t(0x15u));  // 0051F34F mov byte ptr [esp+0x88], 0x15
    CallAt(c, R32(0x9221CCu), 0x0051F35D);  // 0051F357 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0051F35D add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x24u, c.eax);  // 0051F362 mov [esp+0x24], eax
    if (ua == ub) {  // 0051F366 jnz 0x0051F36C
        W32(c.esp + 0x24u, c.ebx);  // 0051F368 mov [esp+0x24], ebx
    }
    c.eax = R32(0x921DBCu);  // 0051F36C mov eax, [0x00921DBC]
    c.edx = c.esp + 0x24u;  // 0051F371 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0051F375 push edx
    c.edx = R32(c.eax + 0x840u);  // 0051F376 mov edx, [eax+0x840]
    Push(c, c.edi);  // 0051F37C push edi
    c.ecx = c.eax + 0x898u;  // 0051F37D lea ecx, [eax+0x898]
    Push(c, c.ecx);  // 0051F383 push ecx
    Push(c, c.ecx);  // 0051F384 push ecx
    c.ecx = c.esp;  // 0051F385 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0051F387 mov [esp+0x4C], esp
    Push(c, 0x51CB00u);  // 0051F38B push 0x51CB00
    Push(c, c.ebx);  // 0051F390 push ebx
    Push(c, c.ebx);  // 0051F391 push ebx
    Push(c, c.ebx);  // 0051F392 push ebx
    Push(c, c.ebx);  // 0051F393 push ebx
    W32(c.ecx, c.edx);  // 0051F394 mov [ecx], edx
    CallAt(c, 0x0052CFD0, 0x0051F39B);  // 0051F396 call 0x0052CFD0
    c.esp = c.esp + 0x24u;  // 0051F39B add esp, 0x24
    c.ecx = c.esp + 0x28u;  // 0051F39E lea ecx, [esp+0x28]
    W8(c.esp + 0x78u, uint8_t(0x14u));  // 0051F3A2 mov byte ptr [esp+0x78], 0x14
    CallAt(c, 0x0011D640, 0x0051F3AC);  // 0051F3A7 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0051F3AC lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0x13u));  // 0051F3B0 mov byte ptr [esp+0x78], 0x13
    CallAt(c, 0x0011D640, 0x0051F3BA);  // 0051F3B5 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0051F3BA lea ecx, [esp+0x1C]
    W32(c.esp + 0x78u, c.esi);  // 0051F3BE mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051F3C7);  // 0051F3C2 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0051F3C7 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0051F3CC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0051F3D5);  // 0051F3D0 call 0x0011EB50
    Push(c, 0x80150Cu);  // 0051F3D5 push 0x80150C
    c.ecx = c.esp + 0x24u;  // 0051F3DA lea ecx, [esp+0x24]
    W32(c.esp + 0x7Cu, 0x16u);  // 0051F3DE mov dword ptr [esp+0x7C], 0x16
    CallAt(c, 0x0011EB50, 0x0051F3EB);  // 0051F3E6 call 0x0011EB50
    Push(c, 0x7F5C08u);  // 0051F3EB push 0x7F5C08
    c.ecx = c.esp + 0x2Cu;  // 0051F3F0 lea ecx, [esp+0x2C]
    W8(c.esp + 0x7Cu, uint8_t(0x17u));  // 0051F3F4 mov byte ptr [esp+0x7C], 0x17
    CallAt(c, 0x0011EB50, 0x0051F3FE);  // 0051F3F9 call 0x0011EB50
    c.edi = c.eax;  // 0051F3FE mov edi, eax
    Push(c, c.ebx);  // 0051F400 push ebx
    Push(c, c.ebx);  // 0051F401 push ebx
    c.eax = c.esp + 0x24u;  // 0051F402 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0051F406 push eax
    c.ecx = c.esp + 0x2Cu;  // 0051F407 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0051F40B push ecx
    W8(c.esp + 0x88u, uint8_t(0x18u));  // 0051F40C mov byte ptr [esp+0x88], 0x18
    CallAt(c, R32(0x9221CCu), 0x0051F41A);  // 0051F414 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0051F41A add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x24u, c.eax);  // 0051F41F mov [esp+0x24], eax
    if (ua == ub) {  // 0051F423 jnz 0x0051F429
        W32(c.esp + 0x24u, c.ebx);  // 0051F425 mov [esp+0x24], ebx
    }
    c.eax = R32(0x921DBCu);  // 0051F429 mov eax, [0x00921DBC]
    c.edx = c.esp + 0x24u;  // 0051F42E lea edx, [esp+0x24]
    Push(c, c.edx);  // 0051F432 push edx
    c.edx = R32(c.eax + 0x9E8u);  // 0051F433 mov edx, [eax+0x9E8]
    Push(c, c.edi);  // 0051F439 push edi
    c.ecx = c.eax + 0x898u;  // 0051F43A lea ecx, [eax+0x898]
    Push(c, c.ecx);  // 0051F440 push ecx
    Push(c, c.ecx);  // 0051F441 push ecx
    c.ecx = c.esp;  // 0051F442 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0051F444 mov [esp+0x4C], esp
    Push(c, 0x51CB00u);  // 0051F448 push 0x51CB00
    Push(c, c.ebx);  // 0051F44D push ebx
    Push(c, c.ebx);  // 0051F44E push ebx
    Push(c, c.ebx);  // 0051F44F push ebx
    Push(c, c.ebx);  // 0051F450 push ebx
    W32(c.ecx, c.edx);  // 0051F451 mov [ecx], edx
    CallAt(c, 0x0052CFD0, 0x0051F458);  // 0051F453 call 0x0052CFD0
    c.esp = c.esp + 0x24u;  // 0051F458 add esp, 0x24
    c.ecx = c.esp + 0x28u;  // 0051F45B lea ecx, [esp+0x28]
    W8(c.esp + 0x78u, uint8_t(0x17u));  // 0051F45F mov byte ptr [esp+0x78], 0x17
    CallAt(c, 0x0011D640, 0x0051F469);  // 0051F464 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0051F469 lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0x16u));  // 0051F46D mov byte ptr [esp+0x78], 0x16
    CallAt(c, 0x0011D640, 0x0051F477);  // 0051F472 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0051F477 lea ecx, [esp+0x1C]
    W32(c.esp + 0x78u, c.esi);  // 0051F47B mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051F484);  // 0051F47F call 0x0011D640
    c.eax = 0x5DD27CC2u;  // 0051F484 mov eax, 0x5DD27CC2
    Push(c, c.eax);  // 0051F489 push eax
    Push(c, c.ecx);  // 0051F48A push ecx
    c.ecx = R32(0x921DBCu);  // 0051F48B mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x840u);  // 0051F491 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0051F497 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0051F499 mov [esp+0x44], esp
    W32(c.eax, c.edx);  // 0051F49D mov [eax], edx
    CallAt(c, 0x0011E570, 0x0051F4A4);  // 0051F49F call 0x0011E570
    c.eax = R32(0x921DBCu);  // 0051F4A4 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x840u);  // 0051F4A9 mov ecx, [eax+0x840]
    Push(c, 0x41800000u);  // 0051F4AF push 0x41800000
    Push(c, c.ecx);  // 0051F4B4 push ecx
    CallAt(c, R32(0x922DF4u), 0x0051F4BB);  // 0051F4B5 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 0051F4BB add esp, 0x10
    Push(c, 0x82DDA8u);  // 0051F4BE push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0051F4C3 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0051F4CC);  // 0051F4C7 call 0x0011EB50
    Push(c, 0x801524u);  // 0051F4CC push 0x801524
    c.ecx = c.esp + 0x28u;  // 0051F4D1 lea ecx, [esp+0x28]
    W32(c.esp + 0x7Cu, 0x19u);  // 0051F4D5 mov dword ptr [esp+0x7C], 0x19
    CallAt(c, 0x0011EB50, 0x0051F4E2);  // 0051F4DD call 0x0011EB50
    Push(c, c.ebx);  // 0051F4E2 push ebx
    Push(c, c.ebx);  // 0051F4E3 push ebx
    c.edx = c.esp + 0x28u;  // 0051F4E4 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0051F4E8 push edx
    c.eax = c.esp + 0x30u;  // 0051F4E9 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0051F4ED push eax
    W8(c.esp + 0x88u, uint8_t(0x1Au));  // 0051F4EE mov byte ptr [esp+0x88], 0x1A
    CallAt(c, R32(0x9221CCu), 0x0051F4FC);  // 0051F4F6 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0051F4FC add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0051F501 mov [esp+0x18], eax
    if (ua == ub) {  // 0051F505 jnz 0x0051F50B
        W32(c.esp + 0x18u, c.ebx);  // 0051F507 mov [esp+0x18], ebx
    }
    c.ecx = c.esp + 0x24u;  // 0051F50B lea ecx, [esp+0x24]
    W8(c.esp + 0x78u, uint8_t(0x19u));  // 0051F50F mov byte ptr [esp+0x78], 0x19
    CallAt(c, 0x0011D640, 0x0051F519);  // 0051F514 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0051F519 lea ecx, [esp+0x20]
    W32(c.esp + 0x78u, c.esi);  // 0051F51D mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x0051F526);  // 0051F521 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0051F526 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 0051F52A push ecx
    c.edx = c.esp + 0x40u;  // 0051F52B lea edx, [esp+0x40]
    Push(c, c.edx);  // 0051F52F push edx
    CallAt(c, 0x0018B1E0, 0x0051F535);  // 0051F530 call 0x0018B1E0
    LoadSS(c, 0, R32(0x83EBB8u));  // 0051F535 movss xmm0, dword ptr [0x0083EBB8]
    W32(c.eax, c.xmm[0].u[0]);  // 0051F53D movss [eax], xmm0
    c.eax = R32(0x921DBCu);  // 0051F541 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x840u);  // 0051F546 mov eax, [eax+0x840]
    c.ecx = c.esp + 0x20u;  // 0051F54C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0051F550 push ecx
    Push(c, c.eax);  // 0051F551 push eax
    CallAt(c, R32(0x922688u), 0x0051F558);  // 0051F552 call [0x00922688]
    c.edx = R32(0x921DBCu);  // 0051F558 mov edx, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 0051F55E add esp, 0x10
    c.eax = 0x32304Cu;  // 0051F561 mov eax, 0x32304C
    Push(c, c.eax);  // 0051F566 push eax
    Push(c, c.ecx);  // 0051F567 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 0051F568 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 0051F56E mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0051F570 mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 0051F574 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0051F57B);  // 0051F576 call 0x0011E570
    Push(c, 0x40000000u);  // 0051F57B push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0051F585);  // 0051F580 call 0x0011E4F0
    c.edx = R32(c.esp + 0x38u);  // 0051F585 mov edx, [esp+0x38]
    Push(c, c.edx);  // 0051F589 push edx
    CallAt(c, R32(0x9221ECu), 0x0051F590);  // 0051F58A call [0x009221EC]
    c.eax = R32(c.esp + 0x40u);  // 0051F590 mov eax, [esp+0x40]
    Push(c, c.eax);  // 0051F594 push eax
    CallAt(c, R32(0x9221ECu), 0x0051F59B);  // 0051F595 call [0x009221EC]
    c.ecx = R32(c.esp + 0x48u);  // 0051F59B mov ecx, [esp+0x48]
    Push(c, c.ebx);  // 0051F59F push ebx
    Push(c, 0xF95C2FCFu);  // 0051F5A0 push 0xF95C2FCF
    Push(c, c.ecx);  // 0051F5A5 push ecx
    CallAt(c, R32(0x922A34u), 0x0051F5AC);  // 0051F5A6 call [0x00922A34]
    c.edx = R32(0x921DBCu);  // 0051F5AC mov edx, [0x00921DBC]
    c.esi = R32(c.edx + 0x880u);  // 0051F5B2 mov esi, [edx+0x880]
    Push(c, 0xCu);  // 0051F5B8 push 0x0C
    CallAt(c, R32(0x922928u), 0x0051F5C0);  // 0051F5BA call [0x00922928]
    c.esp = c.esp + 0x24u;  // 0051F5C0 add esp, 0x24
    if (c.eax != c.ebx) {  // 0051F5C5 jz 0x0051F5D9
        W32(c.eax, 0x7F5BA0u);  // 0051F5C7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5045D0u);  // 0051F5CD mov dword ptr [eax+0x04], 0x5045D0
        W32(c.eax + 0x8u, c.esi);  // 0051F5D4 mov [eax+0x08], esi
        goto loc_0051F5DB;  // 0051F5D7 jmp 0x0051F5DB
    }
    c.eax = 0u;  // 0051F5D9 xor eax, eax
loc_0051F5DB:
    Push(c, c.ebx);  // 0051F5DB push ebx
    Push(c, c.eax);  // 0051F5DC push eax
    Push(c, c.esi);  // 0051F5DD push esi
    Push(c, c.ebx);  // 0051F5DE push ebx
    Push(c, c.ebx);  // 0051F5DF push ebx
    Push(c, c.ebx);  // 0051F5E0 push ebx
    CallAt(c, R32(0x922168u), 0x0051F5E7);  // 0051F5E1 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0051F5E7 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x0051F5F0);  // 0051F5EA call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0051F5F2 jz 0x0051F5FD
        Push(c, c.ebx);  // 0051F5F4 push ebx
        CallAt(c, 0x0011E540, 0x0051F5FA);  // 0051F5F5 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0051F5FA add esp, 0x04
    }
    c.eax = R32(0x921DBCu);  // 0051F5FD mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 0051F604 jz 0x0051F60B
        c.ecx = c.eax + 0x4u;  // 0051F606 lea ecx, [eax+0x04]
        goto loc_0051F60D;  // 0051F609 jmp 0x0051F60D
    }
    c.ecx = 0u;  // 0051F60B xor ecx, ecx
loc_0051F60D:
    c.eax = 0xF95C2FCFu;  // 0051F60D mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 0051F612 push eax
    Push(c, c.ecx);  // 0051F613 push ecx
    c.ecx = R32(c.ecx);  // 0051F614 mov ecx, [ecx]
    c.eax = c.esp;  // 0051F616 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0051F618 mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 0051F61C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0051F623);  // 0051F61E call 0x0011E570
    c.eax = R32(0x921DBCu);  // 0051F623 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0051F628 add esp, 0x08
    if (c.eax != c.ebx) {  // 0051F62D jz 0x0051F634
        c.eax = c.eax + 0x4u;  // 0051F62F add eax, 0x04
        goto loc_0051F636;  // 0051F632 jmp 0x0051F636
    }
    c.eax = 0u;  // 0051F634 xor eax, eax
loc_0051F636:
    c.edx = R32(c.eax);  // 0051F636 mov edx, [eax]
    Push(c, 0x6660B184u);  // 0051F638 push 0x6660B184
    Push(c, c.edx);  // 0051F63D push edx
    CallAt(c, R32(0x9221A4u), 0x0051F644);  // 0051F63E call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 0051F644 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0051F649 add esp, 0x08
    if (c.eax != c.ebx) {  // 0051F64E jz 0x0051F655
        c.eax = c.eax + 0x4u;  // 0051F650 add eax, 0x04
        goto loc_0051F657;  // 0051F653 jmp 0x0051F657
    }
    c.eax = 0u;  // 0051F655 xor eax, eax
loc_0051F657:
    c.eax = R32(c.eax);  // 0051F657 mov eax, [eax]
    Push(c, 0x22CB3DF5u);  // 0051F659 push 0x22CB3DF5
    Push(c, c.eax);  // 0051F65E push eax
    CallAt(c, R32(0x9221A4u), 0x0051F665);  // 0051F65F call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 0051F665 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0051F66A add esp, 0x08
    if (c.eax != c.ebx) {  // 0051F66F jz 0x0051F676
        c.eax = c.eax + 0x4u;  // 0051F671 add eax, 0x04
        goto loc_0051F678;  // 0051F674 jmp 0x0051F678
    }
    c.eax = 0u;  // 0051F676 xor eax, eax
loc_0051F678:
    c.esi = R32(c.eax);  // 0051F678 mov esi, [eax]
    Push(c, 0xCu);  // 0051F67A push 0x0C
    CallAt(c, R32(0x922928u), 0x0051F682);  // 0051F67C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051F682 add esp, 0x04
    if (c.eax != c.ebx) {  // 0051F687 jz 0x0051F69B
        W32(c.eax, 0x7F5BA0u);  // 0051F689 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5044D0u);  // 0051F68F mov dword ptr [eax+0x04], 0x5044D0
        W32(c.eax + 0x8u, c.esi);  // 0051F696 mov [eax+0x08], esi
        goto loc_0051F69D;  // 0051F699 jmp 0x0051F69D
    }
    c.eax = 0u;  // 0051F69B xor eax, eax
loc_0051F69D:
    Push(c, c.ebx);  // 0051F69D push ebx
    Push(c, c.eax);  // 0051F69E push eax
    Push(c, c.esi);  // 0051F69F push esi
    Push(c, c.ebx);  // 0051F6A0 push ebx
    Push(c, c.ebx);  // 0051F6A1 push ebx
    Push(c, c.ebx);  // 0051F6A2 push ebx
    CallAt(c, R32(0x92216Cu), 0x0051F6A9);  // 0051F6A3 call [0x0092216C]
    CallAt(c, 0x004EE860, 0x0051F6AE);  // 0051F6A9 call 0x004EE860
    Push(c, 0x3F800000u);  // 0051F6AE push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0051F6B8);  // 0051F6B3 call 0x0011E4F0
    c.ecx = R32(0x921DD0u);  // 0051F6B8 mov ecx, [0x00921DD0]
    c.edx = R32(0x921DBCu);  // 0051F6BE mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x840u);  // 0051F6C4 mov eax, [edx+0x840]
    Push(c, c.ecx);  // 0051F6CA push ecx
    Push(c, c.eax);  // 0051F6CB push eax
    CallAt(c, R32(0x92268Cu), 0x0051F6D2);  // 0051F6CC call [0x0092268C]
    c.ecx = R32(0x921DD0u);  // 0051F6D2 mov ecx, [0x00921DD0]
    c.edx = R32(0x921DBCu);  // 0051F6D8 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x974u);  // 0051F6DE mov eax, [edx+0x974]
    Push(c, c.ecx);  // 0051F6E4 push ecx
    Push(c, c.eax);  // 0051F6E5 push eax
    CallAt(c, R32(0x92268Cu), 0x0051F6EC);  // 0051F6E6 call [0x0092268C]
    c.ecx = R32(0x921DD0u);  // 0051F6EC mov ecx, [0x00921DD0]
    c.edx = R32(0x921DBCu);  // 0051F6F2 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E8u);  // 0051F6F8 mov eax, [edx+0x9E8]
    Push(c, c.ecx);  // 0051F6FE push ecx
    Push(c, c.eax);  // 0051F6FF push eax
    CallAt(c, R32(0x92268Cu), 0x0051F706);  // 0051F700 call [0x0092268C]
    CallAt(c, 0x005054F0, 0x0051F70B);  // 0051F706 call 0x005054F0
    c.esp = c.esp + 0x30u;  // 0051F70B add esp, 0x30
    c.ecx = c.esp;  // 0051F70E mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0051F710 mov [esp+0x40], esp
    Push(c, 0x801D28u);  // 0051F714 push 0x801D28
    CallAt(c, 0x0011EB50, 0x0051F71E);  // 0051F719 call 0x0011EB50
    c.ecx = c.esp + 0x3Cu;  // 0051F71E lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0051F722 push ecx
    CallAt(c, 0x001AA3B0, 0x0051F728);  // 0051F723 call 0x001AA3B0
    c.eax = R32(0x921DD0u);  // 0051F728 mov eax, [0x00921DD0]
    c.edx = c.esp + 0x40u;  // 0051F72D lea edx, [esp+0x40]
    Push(c, c.edx);  // 0051F731 push edx
    Push(c, c.eax);  // 0051F732 push eax
    CallAt(c, R32(0x922618u), 0x0051F739);  // 0051F733 call [0x00922618]
    c.ecx = R32(c.esp + 0x80u);  // 0051F739 mov ecx, [esp+0x80]
    c.esp = c.esp + 0x10u;  // 0051F740 add esp, 0x10
    c.edi = Pop(c);  // 0051F743 pop edi
    c.esi = Pop(c);  // 0051F744 pop esi
    c.ebp = Pop(c);  // 0051F745 pop ebp
    W32(c.fs_base, c.ecx);  // 0051F746 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0051F74D pop ebx
    c.esp = c.esp + 0x6Cu;  // 0051F74E add esp, 0x6C
    return Ret(c);  // 0051F751 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004F8445) { decomp::BroLvl_kasserine_pass_JeepToEndNode_WaitTillLoop_4F8445(ctx); }
DECOMP_FUNC(0051E910) { decomp::BroLvl_kasserine_pass_Event8HawkinsJeep_WaitNotify_51E910(ctx); }
